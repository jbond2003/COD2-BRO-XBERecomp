// script / LIBEATOR mission section, agent 1 round 81: libeator level script functions (one per code shape; the functions of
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

// BroLvl_liberator_ShipsSailOff_WaitFramesLoop_56CEA0 (0056CEA0): the texts zerstorer, tanker1, tanker2, SHIPS SAILED OFF; calls Scr_WaitFrames, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2B50, ScriptString_Equals, ScriptString_Release, ScrCall_SendGameMessageBoldCStr_LIBEATOR; the script interface's 0x922188, 0x9223C8, 0x922B20, 0x922B24, 0x9221A4; a loop; an SEH frame
void BroLvl_liberator_ShipsSailOff_WaitFramesLoop_56CEA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 0056CEA0 push 0xFFFFFFFF
    Push(c, 0x34C26Bu);  // 0056CEA2 push 0x34C26B
    c.eax = R32(c.fs_base);  // 0056CEA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056CEAD push eax
    W32(c.fs_base, c.esp);  // 0056CEAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xB0u;  // 0056CEB5 sub esp, 0xB0
    Push(c, c.ebx);  // 0056CEBB push ebx
    c.ebx = 0u;  // 0056CEBC xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 0056CEBE mov [esp+0x08], ebx
    c.eax = R32(0x921E54u);  // 0056CEC2 mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.esi);  // 0056CEC9 push esi
    Push(c, c.edi);  // 0056CECA push edi
    if (ua != 0) {  // 0056CECB jz 0x0056CED2
        c.eax = c.eax + 0x4u;  // 0056CECD add eax, 0x04
        goto loc_0056CED4;  // 0056CED0 jmp 0x0056CED4
    }
    c.eax = 0u;  // 0056CED2 xor eax, eax
loc_0056CED4:
    c.eax = R32(c.eax);  // 0056CED4 mov eax, [eax]
    Push(c, 0x1455B627u);  // 0056CED6 push 0x1455B627
    Push(c, c.eax);  // 0056CEDB push eax
    CallAt(c, R32(0x922188u), 0x0056CEE2);  // 0056CEDC call [0x00922188]
    c.edi = R32(c.esp + 0xD4u);  // 0056CEE2 mov edi, [esp+0xD4]
    Push(c, 0x6730AE8u);  // 0056CEE9 push 0x6730AE8
    Push(c, c.edi);  // 0056CEEE push edi
    CallAt(c, R32(0x922188u), 0x0056CEF5);  // 0056CEEF call [0x00922188]
    Push(c, 0x14D429BBu);  // 0056CEF5 push 0x14D429BB
    Push(c, c.edi);  // 0056CEFA push edi
    CallAt(c, R32(0x922188u), 0x0056CF01);  // 0056CEFB call [0x00922188]
    c.esp = c.esp + 0x18u;  // 0056CF01 add esp, 0x18
loc_0056CF04:
    CallAt(c, R32(0x9223C8u), 0x0056CF0A);  // 0056CF04 call [0x009223C8]
    FstpF(c, c.esp + 0x40u);  // 0056CF0A fstp [esp+0x40]
    c.eax = R32(0x921E54u);  // 0056CF0E mov eax, [0x00921E54]
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0xC6Cu)));  // 0056CF13 cvtsi2ss xmm0, [eax+0xC6C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x40u));  // 0056CF1B mulss xmm0, [esp+0x40]
    c.ecx = c.esp + 0x80u;  // 0056CF21 lea ecx, [esp+0x80]
    Push(c, c.edi);  // 0056CF28 push edi
    Push(c, c.ecx);  // 0056CF29 push ecx
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0056CF2A movss [esp+0x7C], xmm0
    CallAt(c, R32(0x922B20u), 0x0056CF36);  // 0056CF30 call [0x00922B20]
    c.edx = R32(c.eax);  // 0056CF36 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056CF38 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0056CF3B mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 0056CF3F mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 0056CF42 movss xmm2, dword ptr [esp+0x38]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x7Cu));  // 0056CF48 addss xmm2, [esp+0x7C]
    Push(c, c.ecx);  // 0056CF4E push ecx
    W32(c.esp + 0x40u, c.ecx);  // 0056CF4F mov [esp+0x40], ecx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 0056CF53 movss xmm1, dword ptr [esp+0x40]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0056CF59 movss [esp+0x20], xmm2
    c.ecx = R32(c.esp + 0x20u);  // 0056CF5F mov ecx, [esp+0x20]
    W32(c.esp + 0x44u, c.edx);  // 0056CF63 mov [esp+0x44], edx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0056CF67 movss xmm0, dword ptr [esp+0x44]
    c.eax = c.esp;  // 0056CF6D mov eax, esp
    W32(c.eax, c.ecx);  // 0056CF6F mov [eax], ecx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0056CF71 movss [esp+0x24], xmm1
    c.edx = R32(c.esp + 0x24u);  // 0056CF77 mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0056CF7B movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 0056CF81 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 0056CF85 mov [eax+0x04], edx
    Push(c, c.edi);  // 0056CF88 push edi
    W32(c.eax + 0x8u, c.ecx);  // 0056CF89 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x0056CF92);  // 0056CF8C call [0x00922B24]
    Push(c, 0x0u);  // 0056CF92 push 0x00
    CallAt(c, 0x0011E540, 0x0056CF99);  // 0056CF94 call 0x0011E540
    c.edx = c.esp + 0xB8u;  // 0056CF99 lea edx, [esp+0xB8]
    Push(c, c.edi);  // 0056CFA0 push edi
    Push(c, c.edx);  // 0056CFA1 push edx
    CallAt(c, R32(0x922B20u), 0x0056CFA8);  // 0056CFA2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056CFA8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056CFAA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056CFAD mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x80568Cu));  // 0056CFB0 movss xmm0, dword ptr [0x0080568C]
    c.esp = c.esp + 0x1Cu;  // 0056CFB8 add esp, 0x1C
    W32(c.esp + 0x68u, c.ecx);  // 0056CFBB mov [esp+0x68], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x68u);
    W32(c.esp + 0x6Cu, c.edx);  // 0056CFC4 mov [esp+0x6C], edx
    W32(c.esp + 0x70u, c.eax);  // 0056CFC8 mov [esp+0x70], eax
    if (fa > fb) {  // 0056CFCC jbe 0x0056D010
        Push(c, c.edi);  // 0056CFCE push edi
        CallAt(c, 0x0011DB20, 0x0056CFD4);  // 0056CFCF call 0x0011DB20
        c.esi = c.eax;  // 0056CFD4 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056CFD6 add esp, 0x04
        if (c.esi == 0) {  // 0056CFDB jnz 0x0056CFE2
            c.esi = 0x922E94u;  // 0056CFDD mov esi, 0x922E94
        }
        Push(c, 0xE62840C4u);  // 0056CFE2 push 0xE62840C4
        c.ecx = c.esi;  // 0056CFE7 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056CFEE);  // 0056CFE9 call 0x0011DB70
        if (c.eax == 0) {  // 0056CFF0 jnz 0x0056D00D
            SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0056CFF2 mov cl, byte ptr [0x00922ED0]
            W8(c.esp + 0x24u, uint8_t((c.ecx & 0xFF)));  // 0056CFF8 mov byte ptr [esp+0x24], cl
            c.edx = R32(c.esp + 0x24u);  // 0056CFFC mov edx, [esp+0x24]
            Push(c, c.edx);  // 0056D000 push edx
            Push(c, 0xE62840C4u);  // 0056D001 push 0xE62840C4
            c.ecx = c.esi;  // 0056D006 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056D00D);  // 0056D008 call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x1u));  // 0056D00D mov byte ptr [eax], 0x01
    }
    c.eax = R32(0x921E54u);  // 0056D010 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 0056D015 mov cl, byte ptr [eax+0xB68]
    if ((c.ecx & 0xFF) != 0) {  // 0056D01D jz 0x0056D05D
        c.ecx = c.esp + 0x3Cu;  // 0056D01F lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0056D023 push ecx
        c.ecx = c.esp + 0xD0u;  // 0056D024 lea ecx, [esp+0xD0]
        CallAt(c, 0x00119EF0, 0x0056D030);  // 0056D02B call 0x00119EF0
        Push(c, 0x805628u);  // 0056D030 push 0x805628
        Push(c, c.eax);  // 0056D035 push eax
        W32(c.esp + 0xCCu, 0x0u);  // 0056D036 mov dword ptr [esp+0xCC], 0x00
        CallAt(c, 0x0011D7C0, 0x0056D046);  // 0056D041 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0056D046 add esp, 0x08
        c.ecx = c.esp + 0x3Cu;  // 0056D049 lea ecx, [esp+0x3C]
        W32(c.esp + 0xC4u, 0xFFFFFFFFu);  // 0056D04D mov dword ptr [esp+0xC4], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0056D05D);  // 0056D058 call 0x0011D640
    }
    c.edx = c.esp + 0x8Cu;  // 0056D05D lea edx, [esp+0x8C]
    Push(c, c.edi);  // 0056D064 push edi
    Push(c, c.edx);  // 0056D065 push edx
    CallAt(c, R32(0x922B20u), 0x0056D06C);  // 0056D066 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056D06C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056D06E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056D071 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x805688u));  // 0056D074 movss xmm0, dword ptr [0x00805688]
    c.esp = c.esp + 0x8u;  // 0056D07C add esp, 0x08
    W32(c.esp + 0x44u, c.ecx);  // 0056D07F mov [esp+0x44], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x44u);
    W32(c.esp + 0x48u, c.edx);  // 0056D088 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 0056D08C mov [esp+0x4C], eax
    if (fa > fb) {  // 0056D090 jbe 0x0056D0CB
        c.ecx = c.esp + 0x28u;  // 0056D092 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0056D096 push ecx
        c.ecx = c.esp + 0xD0u;  // 0056D097 lea ecx, [esp+0xD0]
        CallAt(c, 0x00119EF0, 0x0056D0A3);  // 0056D09E call 0x00119EF0
        Push(c, 0x805628u);  // 0056D0A3 push 0x805628
        c.ebx = c.ebx | 0x1u;  // 0056D0A8 or ebx, 0x01
        Push(c, c.eax);  // 0056D0AB push eax
        W32(c.esp + 0xCCu, 0x1u);  // 0056D0AC mov dword ptr [esp+0xCC], 0x01
        W32(c.esp + 0x18u, c.ebx);  // 0056D0B7 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x0056D0C0);  // 0056D0BB call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0056D0C0 add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_0056D19F;  // 0056D0C5 jnz 0x0056D19F
    }
    c.edx = c.esp + 0x98u;  // 0056D0CB lea edx, [esp+0x98]
    Push(c, c.edi);  // 0056D0D2 push edi
    Push(c, c.edx);  // 0056D0D3 push edx
    CallAt(c, R32(0x922B20u), 0x0056D0DA);  // 0056D0D4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056D0DA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056D0DC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056D0DF mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x805684u));  // 0056D0E2 movss xmm0, dword ptr [0x00805684]
    c.esp = c.esp + 0x8u;  // 0056D0EA add esp, 0x08
    W32(c.esp + 0x50u, c.ecx);  // 0056D0ED mov [esp+0x50], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x50u);
    W32(c.esp + 0x54u, c.edx);  // 0056D0F6 mov [esp+0x54], edx
    W32(c.esp + 0x58u, c.eax);  // 0056D0FA mov [esp+0x58], eax
    if (fa > fb) {  // 0056D0FE jbe 0x0056D135
        c.ecx = c.esp + 0x20u;  // 0056D100 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0056D104 push ecx
        c.ecx = c.esp + 0xD0u;  // 0056D105 lea ecx, [esp+0xD0]
        CallAt(c, 0x00119EF0, 0x0056D111);  // 0056D10C call 0x00119EF0
        Push(c, 0x80567Cu);  // 0056D111 push 0x80567C
        c.ebx = c.ebx | 0x2u;  // 0056D116 or ebx, 0x02
        Push(c, c.eax);  // 0056D119 push eax
        W32(c.esp + 0xCCu, 0x2u);  // 0056D11A mov dword ptr [esp+0xCC], 0x02
        W32(c.esp + 0x18u, c.ebx);  // 0056D125 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x0056D12E);  // 0056D129 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0056D12E add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_0056D19F;  // 0056D133 jnz 0x0056D19F
    }
    c.edx = c.esp + 0xB0u;  // 0056D135 lea edx, [esp+0xB0]
    Push(c, c.edi);  // 0056D13C push edi
    Push(c, c.edx);  // 0056D13D push edx
    CallAt(c, R32(0x922B20u), 0x0056D144);  // 0056D13E call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056D144 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056D146 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056D149 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x805678u));  // 0056D14C movss xmm0, dword ptr [0x00805678]
    c.esp = c.esp + 0x8u;  // 0056D154 add esp, 0x08
    W32(c.esp + 0x5Cu, c.ecx);  // 0056D157 mov [esp+0x5C], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x5Cu);
    W32(c.esp + 0x60u, c.edx);  // 0056D160 mov [esp+0x60], edx
    W32(c.esp + 0x64u, c.eax);  // 0056D164 mov [esp+0x64], eax
    if (!(fa > fb)) goto loc_0056D1A6;  // 0056D168 jbe 0x0056D1A6
    c.ecx = c.esp + 0x2Cu;  // 0056D16A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0056D16E push ecx
    c.ecx = c.esp + 0xD0u;  // 0056D16F lea ecx, [esp+0xD0]
    CallAt(c, 0x00119EF0, 0x0056D17B);  // 0056D176 call 0x00119EF0
    Push(c, 0x805670u);  // 0056D17B push 0x805670
    c.ebx = c.ebx | 0x4u;  // 0056D180 or ebx, 0x04
    Push(c, c.eax);  // 0056D183 push eax
    W32(c.esp + 0xCCu, 0x3u);  // 0056D184 mov dword ptr [esp+0xCC], 0x03
    W32(c.esp + 0x18u, c.ebx);  // 0056D18F mov [esp+0x18], ebx
    CallAt(c, 0x0011D7C0, 0x0056D198);  // 0056D193 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0056D198 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0056D1A6;  // 0056D19D jz 0x0056D1A6
loc_0056D19F:
    W8(c.esp + 0xFu, uint8_t(0x1u));  // 0056D19F mov byte ptr [esp+0x0F], 0x01
    goto loc_0056D1AB;  // 0056D1A4 jmp 0x0056D1AB
loc_0056D1A6:
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 0056D1A6 mov byte ptr [esp+0x0F], 0x00
loc_0056D1AB:
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0xC4u, 0x2u);  // 0056D1AE mov dword ptr [esp+0xC4], 0x02
    if ((ua & ub) != 0) {  // 0056D1B9 jz 0x0056D1CB
        c.ebx = c.ebx & 0xFFFFFFFBu;  // 0056D1BB and ebx, 0xFFFFFFFB
        c.ecx = c.esp + 0x2Cu;  // 0056D1BE lea ecx, [esp+0x2C]
        W32(c.esp + 0x10u, c.ebx);  // 0056D1C2 mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x0056D1CB);  // 0056D1C6 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0xC4u, 0x1u);  // 0056D1CE mov dword ptr [esp+0xC4], 0x01
    if ((ua & ub) != 0) {  // 0056D1D9 jz 0x0056D1EB
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0056D1DB and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x20u;  // 0056D1DE lea ecx, [esp+0x20]
        W32(c.esp + 0x10u, c.ebx);  // 0056D1E2 mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x0056D1EB);  // 0056D1E6 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0xC4u, 0xFFFFFFFFu);  // 0056D1EE mov dword ptr [esp+0xC4], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 0056D1F9 jz 0x0056D20B
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 0056D1FB and ebx, 0xFFFFFFFE
        c.ecx = c.esp + 0x28u;  // 0056D1FE lea ecx, [esp+0x28]
        W32(c.esp + 0x10u, c.ebx);  // 0056D202 mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x0056D20B);  // 0056D206 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 0056D20B mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) == 0) goto loc_0056CF04;  // 0056D211 jz 0x0056CF04
    c.eax = R32(0x921E54u);  // 0056D217 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 0056D21C mov cl, byte ptr [eax+0xB68]
    if ((c.ecx & 0xFF) != 0) {  // 0056D224 jz 0x0056D238
        Push(c, 0x80565Cu);  // 0056D226 push 0x80565C
        CallAt(c, 0x005B45B0, 0x0056D230);  // 0056D22B call 0x005B45B0
        c.eax = R32(0x921E54u);  // 0056D230 mov eax, [0x00921E54]
        c.esp = c.esp + 0x4u;  // 0056D235 add esp, 0x04
    }
    if (c.eax != 0) {  // 0056D23A jz 0x0056D241
        c.eax = c.eax + 0x4u;  // 0056D23C add eax, 0x04
        goto loc_0056D243;  // 0056D23F jmp 0x0056D243
    }
    c.eax = 0u;  // 0056D241 xor eax, eax
loc_0056D243:
    c.edx = R32(c.eax);  // 0056D243 mov edx, [eax]
    Push(c, 0x25C2CCF0u);  // 0056D245 push 0x25C2CCF0
    Push(c, c.edx);  // 0056D24A push edx
    CallAt(c, R32(0x9221A4u), 0x0056D251);  // 0056D24B call [0x009221A4]
    c.eax = R32(0x921E54u);  // 0056D251 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0056D256 add esp, 0x08
    if (c.eax != 0) {  // 0056D25B jz 0x0056D262
        c.eax = c.eax + 0x4u;  // 0056D25D add eax, 0x04
        goto loc_0056D264;  // 0056D260 jmp 0x0056D264
    }
    c.eax = 0u;  // 0056D262 xor eax, eax
loc_0056D264:
    c.eax = R32(c.eax);  // 0056D264 mov eax, [eax]
    Push(c, 0x1455B627u);  // 0056D266 push 0x1455B627
    Push(c, c.eax);  // 0056D26B push eax
    CallAt(c, R32(0x9221A4u), 0x0056D272);  // 0056D26C call [0x009221A4]
    c.ecx = R32(c.esp + 0xC4u);  // 0056D272 mov ecx, [esp+0xC4]
    c.esp = c.esp + 0x8u;  // 0056D279 add esp, 0x08
    c.edi = Pop(c);  // 0056D27C pop edi
    c.esi = Pop(c);  // 0056D27D pop esi
    W32(c.fs_base, c.ecx);  // 0056D27E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0056D285 pop ebx
    c.esp = c.esp + 0xBCu;  // 0056D286 add esp, 0xBC
    return Ret(c);  // 0056D28C ret
}

// BroLvl_liberator_ShipsSailOff_WaitTillLoop_56D290 (0056D290): a piece of BroLvl_liberator_ShipsSailOff (+0x3F0); calls ScrField_h226a4d8b_LIBEATOR_56B8E0, Scr_WaitTill; the script interface's 0x922BA0, 0x922188, 0x922230, 0x9227A8; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_ShipsSailOff_WaitTillLoop_56D290(X86Context& c) {
    c.esp = c.esp - 0x17Cu;  // 0056D290 sub esp, 0x17C
    Push(c, c.ebx);  // 0056D296 push ebx
    Push(c, c.ebp);  // 0056D297 push ebp
    Push(c, c.esi);  // 0056D298 push esi
    c.esi = R32(c.esp + 0x18Cu);  // 0056D299 mov esi, [esp+0x18C]
    Push(c, c.edi);  // 0056D2A0 push edi
    c.eax = c.esp + 0x3Cu;  // 0056D2A1 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 0056D2A5 push esi
    Push(c, c.eax);  // 0056D2A6 push eax
    CallAt(c, R32(0x922BA0u), 0x0056D2AD);  // 0056D2A7 call [0x00922BA0]
    c.edi = R32(c.eax);  // 0056D2AD mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 0056D2AF mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 0056D2B2 mov ebp, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 0056D2B5 add esp, 0x04
    c.eax = c.esp;  // 0056D2B8 mov eax, esp
    W32(c.eax, c.esi);  // 0056D2BA mov [eax], esi
    CallAt(c, 0x0056B8E0, 0x0056D2C1);  // 0056D2BC call 0x0056B8E0
    W32(c.eax, c.edi);  // 0056D2C1 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 0056D2C3 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 0056D2C6 mov [eax+0x08], ebp
    c.eax = R32(0x921E54u);  // 0056D2C9 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0056D2CE add esp, 0x04
    if (c.eax != 0) {  // 0056D2D3 jz 0x0056D2DA
        c.eax = c.eax + 0x4u;  // 0056D2D5 add eax, 0x04
        goto loc_0056D2DC;  // 0056D2D8 jmp 0x0056D2DC
    }
    c.eax = 0u;  // 0056D2DA xor eax, eax
loc_0056D2DC:
    c.eax = R32(c.eax);  // 0056D2DC mov eax, [eax]
    Push(c, 0x1455B627u);  // 0056D2DE push 0x1455B627
    Push(c, c.eax);  // 0056D2E3 push eax
    CallAt(c, R32(0x922188u), 0x0056D2EA);  // 0056D2E4 call [0x00922188]
    Push(c, 0x14D429BBu);  // 0056D2EA push 0x14D429BB
    Push(c, c.esi);  // 0056D2EF push esi
    CallAt(c, R32(0x922188u), 0x0056D2F6);  // 0056D2F0 call [0x00922188]
    LoadSS(c, 0, R32(0x805690u));  // 0056D2F6 movss xmm0, dword ptr [0x00805690]
    c.ebp = 0xAE6D9D1Du;  // 0056D2FE mov ebp, 0xAE6D9D1D
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056D303 movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 0056D309 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 0056D30D add esp, 0x10
    c.ebx = c.ebp;  // 0056D310 mov ebx, ebp
    W32(c.esp + 0x34u, c.ecx);  // 0056D312 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.ebp);  // 0056D316 mov [esp+0x38], ebp
    c.ebx = c.ebx;  // 0056D31A lea ebx, [ebx]
loc_0056D320:
    Push(c, 0x40800000u);  // 0056D320 push 0x40800000
    CallAt(c, R32(0x922230u), 0x0056D32B);  // 0056D325 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056D32B fadd [0x0083EBA8]
    Push(c, 0x3FC00000u);  // 0056D331 push 0x3FC00000
    FstpF(c, c.esp + 0x1Cu);  // 0056D336 fstp [esp+0x1C]
    CallAt(c, R32(0x922230u), 0x0056D340);  // 0056D33A call [0x00922230]
    FstpF(c, c.esp + 0x20u);  // 0056D340 fstp [esp+0x20]
    Push(c, 0x3F000000u);  // 0056D344 push 0x3F000000
    CallAt(c, R32(0x922230u), 0x0056D34F);  // 0056D349 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EAF4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0056D34F fadd [0x0083EAF4]
    c.edx = c.esp + 0x108u;  // 0056D355 lea edx, [esp+0x108]
    Push(c, c.esi);  // 0056D35C push esi
    FstpF(c, c.esp + 0x38u);  // 0056D35D fstp [esp+0x38]
    Push(c, c.edx);  // 0056D361 push edx
    CallAt(c, R32(0x922BA0u), 0x0056D368);  // 0056D362 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056D368 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056D36A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056D36D mov eax, [eax+0x08]
    W32(c.esp + 0xE0u, c.ecx);  // 0056D370 mov [esp+0xE0], ecx
    c.ecx = R32(c.esp + 0x30u);  // 0056D377 mov ecx, [esp+0x30]
    W32(c.esp + 0xE4u, c.edx);  // 0056D37B mov [esp+0xE4], edx
    W32(c.esp + 0xE8u, c.eax);  // 0056D382 mov [esp+0xE8], eax
    LoadSS(c, 0, R32(c.esp + 0xE8u));  // 0056D389 movss xmm0, dword ptr [esp+0xE8]
    c.edx = c.esp + 0x128u;  // 0056D392 lea edx, [esp+0x128]
    W32(c.esp + 0x24u, c.ecx);  // 0056D399 mov [esp+0x24], ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0056D39D addss xmm0, [esp+0x24]
    Push(c, c.esi);  // 0056D3A3 push esi
    Push(c, c.edx);  // 0056D3A4 push edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0056D3A5 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922BA0u), 0x0056D3B1);  // 0056D3AB call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056D3B1 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056D3B3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056D3B6 mov eax, [eax+0x08]
    W32(c.esp + 0x7Cu, c.ecx);  // 0056D3B9 mov [esp+0x7C], ecx
    c.ecx = R32(c.esp + 0x34u);  // 0056D3BD mov ecx, [esp+0x34]
    W32(c.esp + 0x80u, c.edx);  // 0056D3C1 mov [esp+0x80], edx
    LoadSS(c, 0, R32(c.esp + 0x80u));  // 0056D3C8 movss xmm0, dword ptr [esp+0x80]
    c.edx = c.esp + 0x190u;  // 0056D3D1 lea edx, [esp+0x190]
    W32(c.esp + 0x2Cu, c.ecx);  // 0056D3D8 mov [esp+0x2C], ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 0056D3DC addss xmm0, [esp+0x2C]
    Push(c, c.esi);  // 0056D3E2 push esi
    Push(c, c.edx);  // 0056D3E3 push edx
    W32(c.esp + 0x8Cu, c.eax);  // 0056D3E4 mov [esp+0x8C], eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0056D3EB movss [esp+0x50], xmm0
    CallAt(c, R32(0x922BA0u), 0x0056D3F7);  // 0056D3F1 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056D3F7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056D3F9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056D3FC mov eax, [eax+0x08]
    c.edi = R32(c.esp + 0x4Cu);  // 0056D3FF mov edi, [esp+0x4C]
    Push(c, 0x3F400000u);  // 0056D403 push 0x3F400000
    W32(c.esp + 0x100u, c.ecx);  // 0056D408 mov [esp+0x100], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0056D40F mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(c.esp + 0x100u));  // 0056D413 movss xmm0, dword ptr [esp+0x100]
    Push(c, 0x0u);  // 0056D41C push 0x00
    W32(c.esp + 0x108u, c.edx);  // 0056D41E mov [esp+0x108], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 0056D425 mov [esp+0x3C], ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 0056D429 addss xmm0, [esp+0x3C]
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0056D42F movss [esp+0x98], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0056D438 movss xmm0, dword ptr [esp+0x58]
    Push(c, c.edi);  // 0056D43E push edi
    c.edx = c.esp + 0x9Cu;  // 0056D43F lea edx, [esp+0x9C]
    Push(c, c.edx);  // 0056D446 push edx
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 0056D447 movss [esp+0xA4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0056D450 movss xmm0, dword ptr [esp+0x54]
    Push(c, c.esi);  // 0056D456 push esi
    W32(c.esp + 0x118u, c.eax);  // 0056D457 mov [esp+0x118], eax
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 0056D45E movss [esp+0xAC], xmm0
    CallAt(c, R32(0x9227A8u), 0x0056D46D);  // 0056D467 call [0x009227A8]
    c.esp = c.esp + 0x38u;  // 0056D46D add esp, 0x38
    Push(c, c.ebx);  // 0056D470 push ebx
    Push(c, c.ecx);  // 0056D471 push ecx
    c.eax = c.esp;  // 0056D472 mov eax, esp
    W32(c.eax, c.esi);  // 0056D474 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056D47B);  // 0056D476 call 0x0011E570
    Push(c, c.esi);  // 0056D47B push esi
    c.eax = c.esp + 0x138u;  // 0056D47C lea eax, [esp+0x138]
    Push(c, c.eax);  // 0056D483 push eax
    CallAt(c, R32(0x922BA0u), 0x0056D48A);  // 0056D484 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056D48A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056D48C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056D48F mov eax, [eax+0x08]
    W32(c.esp + 0x100u, c.ecx);  // 0056D492 mov [esp+0x100], ecx
    c.ecx = c.esp + 0x16Cu;  // 0056D499 lea ecx, [esp+0x16C]
    Push(c, c.esi);  // 0056D4A0 push esi
    Push(c, c.ecx);  // 0056D4A1 push ecx
    W32(c.esp + 0x10Cu, c.edx);  // 0056D4A2 mov [esp+0x10C], edx
    W32(c.esp + 0x110u, c.eax);  // 0056D4A9 mov [esp+0x110], eax
    CallAt(c, R32(0x922BA0u), 0x0056D4B6);  // 0056D4B0 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056D4B6 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056D4B8 mov ecx, [eax+0x04]
    W32(c.esp + 0x9Cu, c.edx);  // 0056D4BB mov [esp+0x9C], edx
    c.edx = R32(c.eax + 0x8u);  // 0056D4C2 mov edx, [eax+0x08]
    c.eax = c.esp + 0x15Cu;  // 0056D4C5 lea eax, [esp+0x15C]
    Push(c, c.esi);  // 0056D4CC push esi
    Push(c, c.eax);  // 0056D4CD push eax
    W32(c.esp + 0xA8u, c.ecx);  // 0056D4CE mov [esp+0xA8], ecx
    W32(c.esp + 0xACu, c.edx);  // 0056D4D5 mov [esp+0xAC], edx
    CallAt(c, R32(0x922BA0u), 0x0056D4E2);  // 0056D4DC call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056D4E2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056D4E4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056D4E7 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xA8u));  // 0056D4EA movss xmm0, dword ptr [esp+0xA8]
    LoadSS(c, 1, R32(c.esp + 0x118u));  // 0056D4F3 movss xmm1, dword ptr [esp+0x118]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 0056D4FC subss xmm0, [esp+0x38]
    Push(c, 0x0u);  // 0056D502 push 0x00
    Push(c, 0x3F000000u);  // 0056D504 push 0x3F000000
    W32(c.esp + 0x10Cu, c.ecx);  // 0056D509 mov [esp+0x10C], ecx
    LoadSS(c, 2, R32(c.esp + 0x10Cu));  // 0056D510 movss xmm2, dword ptr [esp+0x10C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x3Cu);  // 0056D519 subss xmm2, [esp+0x3C]
    Push(c, c.edi);  // 0056D51F push edi
    c.ecx = c.esp + 0xC8u;  // 0056D520 lea ecx, [esp+0xC8]
    Push(c, c.ecx);  // 0056D527 push ecx
    Push(c, c.esi);  // 0056D528 push esi
    W32(c.esp + 0x11Cu, c.edx);  // 0056D529 mov [esp+0x11C], edx
    W32(c.esp + 0x120u, c.eax);  // 0056D530 mov [esp+0x120], eax
    W32(c.esp + 0xD0u, c.xmm[2].u[0]);  // 0056D537 movss [esp+0xD0], xmm2
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 0056D540 movss [esp+0xD4], xmm0
    W32(c.esp + 0xD8u, c.xmm[1].u[0]);  // 0056D549 movss [esp+0xD8], xmm1
    CallAt(c, R32(0x9227A8u), 0x0056D558);  // 0056D552 call [0x009227A8]
    c.esp = c.esp + 0x34u;  // 0056D558 add esp, 0x34
    Push(c, c.ebp);  // 0056D55B push ebp
    Push(c, c.ecx);  // 0056D55C push ecx
    c.eax = c.esp;  // 0056D55D mov eax, esp
    W32(c.eax, c.esi);  // 0056D55F mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056D566);  // 0056D561 call 0x0011E570
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0056D566 movss xmm0, dword ptr [esp+0x1C]
    LoadSS(c, 1, R32(0x83EB34u));  // 0056D56C movss xmm1, dword ptr [0x0083EB34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0056D574 mulss xmm0, xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0056D578 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0056D57E movss xmm0, dword ptr [esp+0x20]
    c.edx = c.esp + 0x110u;  // 0056D584 lea edx, [esp+0x110]
    Push(c, c.esi);  // 0056D58B push esi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0056D58C mulss xmm0, xmm1
    Push(c, c.edx);  // 0056D590 push edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0056D591 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922BA0u), 0x0056D59D);  // 0056D597 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056D59D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056D59F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056D5A2 mov eax, [eax+0x08]
    W32(c.esp + 0x58u, c.ecx);  // 0056D5A5 mov [esp+0x58], ecx
    W32(c.esp + 0x60u, c.eax);  // 0056D5A9 mov [esp+0x60], eax
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0056D5AD movss xmm0, dword ptr [esp+0x60]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 0056D5B3 addss xmm0, [esp+0x44]
    c.ecx = c.esp + 0x130u;  // 0056D5B9 lea ecx, [esp+0x130]
    Push(c, c.esi);  // 0056D5C0 push esi
    Push(c, c.ecx);  // 0056D5C1 push ecx
    W32(c.esp + 0x64u, c.edx);  // 0056D5C2 mov [esp+0x64], edx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0056D5C6 movss [esp+0x48], xmm0
    CallAt(c, R32(0x922BA0u), 0x0056D5D2);  // 0056D5CC call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056D5D2 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056D5D4 mov ecx, [eax+0x04]
    W32(c.esp + 0xCCu, c.edx);  // 0056D5D7 mov [esp+0xCC], edx
    c.edx = R32(c.eax + 0x8u);  // 0056D5DE mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x30u);  // 0056D5E1 mov eax, [esp+0x30]
    W32(c.esp + 0xD0u, c.ecx);  // 0056D5E5 mov [esp+0xD0], ecx
    W32(c.esp + 0xD4u, c.edx);  // 0056D5EC mov [esp+0xD4], edx
    W32(c.esp + 0x28u, c.eax);  // 0056D5F3 mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0xD0u));  // 0056D5F7 movss xmm0, dword ptr [esp+0xD0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 0056D600 addss xmm0, [esp+0x28]
    c.ecx = c.esp + 0x150u;  // 0056D606 lea ecx, [esp+0x150]
    Push(c, c.esi);  // 0056D60D push esi
    Push(c, c.ecx);  // 0056D60E push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0056D60F movss [esp+0x44], xmm0
    CallAt(c, R32(0x922BA0u), 0x0056D61B);  // 0056D615 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056D61B mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056D61D mov ecx, [eax+0x04]
    W32(c.esp + 0x98u, c.edx);  // 0056D620 mov [esp+0x98], edx
    c.edx = R32(c.eax + 0x8u);  // 0056D627 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x34u);  // 0056D62A mov eax, [esp+0x34]
    LoadSS(c, 0, R32(c.esp + 0x98u));  // 0056D62E movss xmm0, dword ptr [esp+0x98]
    Push(c, 0x3F400000u);  // 0056D637 push 0x3F400000
    Push(c, 0x0u);  // 0056D63C push 0x00
    W32(c.esp + 0xA4u, c.ecx);  // 0056D63E mov [esp+0xA4], ecx
    W32(c.esp + 0x38u, c.eax);  // 0056D645 mov [esp+0x38], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x38u));  // 0056D649 addss xmm0, [esp+0x38]
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 0056D64F movss [esp+0xB8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0056D658 movss xmm0, dword ptr [esp+0x4C]
    Push(c, c.edi);  // 0056D65E push edi
    c.ecx = c.esp + 0xBCu;  // 0056D65F lea ecx, [esp+0xBC]
    Push(c, c.ecx);  // 0056D666 push ecx
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 0056D667 movss [esp+0xC4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0056D670 movss xmm0, dword ptr [esp+0x60]
    Push(c, c.esi);  // 0056D676 push esi
    W32(c.esp + 0xB4u, c.edx);  // 0056D677 mov [esp+0xB4], edx
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 0056D67E movss [esp+0xCC], xmm0
    CallAt(c, R32(0x9227A8u), 0x0056D68D);  // 0056D687 call [0x009227A8]
    c.esp = c.esp + 0x34u;  // 0056D68D add esp, 0x34
    c.eax = 0xAE6D9D1Du;  // 0056D690 mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 0056D695 push eax
    Push(c, c.ecx);  // 0056D696 push ecx
    c.eax = c.esp;  // 0056D697 mov eax, esp
    W32(c.eax, c.esi);  // 0056D699 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056D6A0);  // 0056D69B call 0x0011E570
    c.edx = c.esp + 0x158u;  // 0056D6A0 lea edx, [esp+0x158]
    Push(c, c.esi);  // 0056D6A7 push esi
    Push(c, c.edx);  // 0056D6A8 push edx
    CallAt(c, R32(0x922BA0u), 0x0056D6AF);  // 0056D6A9 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056D6AF mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056D6B1 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056D6B4 mov eax, [eax+0x08]
    W32(c.esp + 0xB8u, c.ecx);  // 0056D6B7 mov [esp+0xB8], ecx
    c.ecx = c.esp + 0x178u;  // 0056D6BE lea ecx, [esp+0x178]
    Push(c, c.esi);  // 0056D6C5 push esi
    Push(c, c.ecx);  // 0056D6C6 push ecx
    W32(c.esp + 0xC4u, c.edx);  // 0056D6C7 mov [esp+0xC4], edx
    W32(c.esp + 0xC8u, c.eax);  // 0056D6CE mov [esp+0xC8], eax
    CallAt(c, R32(0x922BA0u), 0x0056D6DB);  // 0056D6D5 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056D6DB mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056D6DD mov ecx, [eax+0x04]
    W32(c.esp + 0xD8u, c.edx);  // 0056D6E0 mov [esp+0xD8], edx
    c.edx = R32(c.eax + 0x8u);  // 0056D6E7 mov edx, [eax+0x08]
    c.eax = c.esp + 0x198u;  // 0056D6EA lea eax, [esp+0x198]
    Push(c, c.esi);  // 0056D6F1 push esi
    Push(c, c.eax);  // 0056D6F2 push eax
    W32(c.esp + 0xE4u, c.ecx);  // 0056D6F3 mov [esp+0xE4], ecx
    W32(c.esp + 0xE8u, c.edx);  // 0056D6FA mov [esp+0xE8], edx
    CallAt(c, R32(0x922BA0u), 0x0056D707);  // 0056D701 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056D707 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056D709 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056D70C mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xE4u));  // 0056D70F movss xmm0, dword ptr [esp+0xE4]
    LoadSS(c, 1, R32(c.esp + 0xD0u));  // 0056D718 movss xmm1, dword ptr [esp+0xD0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 0056D721 subss xmm0, [esp+0x38]
    Push(c, 0x0u);  // 0056D727 push 0x00
    Push(c, 0x3F000000u);  // 0056D729 push 0x3F000000
    W32(c.esp + 0x7Cu, c.ecx);  // 0056D72E mov [esp+0x7C], ecx
    LoadSS(c, 2, R32(c.esp + 0x7Cu));  // 0056D732 movss xmm2, dword ptr [esp+0x7C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x3Cu);  // 0056D738 subss xmm2, [esp+0x3C]
    Push(c, c.edi);  // 0056D73E push edi
    c.ecx = c.esp + 0x68u;  // 0056D73F lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0056D743 push ecx
    Push(c, c.esi);  // 0056D744 push esi
    W32(c.esp + 0x8Cu, c.edx);  // 0056D745 mov [esp+0x8C], edx
    W32(c.esp + 0x90u, c.eax);  // 0056D74C mov [esp+0x90], eax
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 0056D753 movss [esp+0x70], xmm2
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0056D759 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 0056D75F movss [esp+0x78], xmm1
    CallAt(c, R32(0x9227A8u), 0x0056D76B);  // 0056D765 call [0x009227A8]
    c.edx = R32(c.esp + 0x6Cu);  // 0056D76B mov edx, [esp+0x6C]
    c.esp = c.esp + 0x34u;  // 0056D76F add esp, 0x34
    Push(c, c.edx);  // 0056D772 push edx
    Push(c, c.ecx);  // 0056D773 push ecx
    c.eax = c.esp;  // 0056D774 mov eax, esp
    W32(c.eax, c.esi);  // 0056D776 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056D77D);  // 0056D778 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0056D77D add esp, 0x08
    goto loc_0056D320;  // 0056D780 jmp 0x0056D320
}

// BroLvl_liberator_WaitTill_572030 (00572030): calls Scr_WaitTill, ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_prologue_KeyTable_SetFromPtr; the script interface's 0x9221B4, 0x9221F4, 0x9221A4, 0x922540
void BroLvl_liberator_WaitTill_572030(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00572030 sub esp, 0x0C
    Push(c, c.ebx);  // 00572033 push ebx
    Push(c, c.ebp);  // 00572034 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00572035 mov ebp, [esp+0x18]
    Push(c, c.esi);  // 00572039 push esi
    Push(c, c.edi);  // 0057203A push edi
    c.eax = 0x485DE552u;  // 0057203B mov eax, 0x485DE552
    Push(c, c.eax);  // 00572040 push eax
    Push(c, c.ecx);  // 00572041 push ecx
    c.eax = c.esp;  // 00572042 mov eax, esp
    W32(c.eax, c.ebp);  // 00572044 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0057204B);  // 00572046 call 0x0011E570
    c.eax = R32(0x921E54u);  // 0057204B mov eax, [0x00921E54]
    c.ebx = 0u;  // 00572050 xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 00572052 add esp, 0x08
    if (c.eax != c.ebx) {  // 00572057 jz 0x0057205E
        c.eax = c.eax + 0x4u;  // 00572059 add eax, 0x04
        goto loc_00572060;  // 0057205C jmp 0x00572060
    }
    c.eax = 0u;  // 0057205E xor eax, eax
loc_00572060:
    c.eax = R32(c.eax);  // 00572060 mov eax, [eax]
    Push(c, c.ebx);  // 00572062 push ebx
    Push(c, 0x6DCCBB42u);  // 00572063 push 0x6DCCBB42
    Push(c, c.eax);  // 00572068 push eax
    CallAt(c, R32(0x9221B4u), 0x0057206F);  // 00572069 call [0x009221B4]
    c.esp = c.esp + 0x8u;  // 0057206F add esp, 0x08
    c.eax = c.esp;  // 00572072 mov eax, esp
    c.esi = c.esp + 0x24u;  // 00572074 lea esi, [esp+0x24]
    W32(c.eax, c.ebp);  // 00572078 mov [eax], ebp
    CallAt(c, 0x0056AE40, 0x0057207F);  // 0057207A call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057207F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00572081 add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 00572086 jz 0x005720CA
        Push(c, c.ebp);  // 00572088 push ebp
        CallAt(c, 0x0011DB20, 0x0057208E);  // 00572089 call 0x0011DB20
        c.esi = c.eax;  // 0057208E mov esi, eax
        c.esp = c.esp + 0x4u;  // 00572090 add esp, 0x04
        if (c.esi == c.ebx) {  // 00572095 jnz 0x0057209C
            c.esi = 0x922E94u;  // 00572097 mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 0057209C push 0x3768B8
        c.ecx = c.esi;  // 005720A1 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005720A8);  // 005720A3 call 0x0011DB70
        if (c.eax == c.ebx) {  // 005720AA jnz 0x005720BE
            c.eax = R32(0x922EC0u);  // 005720AC mov eax, [0x00922EC0]
            Push(c, c.eax);  // 005720B1 push eax
            Push(c, 0x3768B8u);  // 005720B2 push 0x3768B8
            c.ecx = c.esi;  // 005720B7 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x005720BE);  // 005720B9 call 0x0011EA10
        }
        c.ecx = R32(c.eax);  // 005720BE mov ecx, [eax]
        Push(c, c.ecx);  // 005720C0 push ecx
        CallAt(c, R32(0x9221F4u), 0x005720C7);  // 005720C1 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 005720C7 add esp, 0x04
    }
    Push(c, c.ebp);  // 005720CA push ebp
    CallAt(c, 0x0011DB20, 0x005720D0);  // 005720CB call 0x0011DB20
    c.esi = c.eax;  // 005720D0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005720D2 add esp, 0x04
    if (c.esi == c.ebx) {  // 005720D7 jnz 0x005720DE
        c.esi = 0x922E94u;  // 005720D9 mov esi, 0x922E94
    }
    Push(c, 0x36B205u);  // 005720DE push 0x36B205
    c.ecx = c.esi;  // 005720E3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005720EA);  // 005720E5 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005720EC jnz 0x00572103
        c.edx = c.esp + 0x20u;  // 005720EE lea edx, [esp+0x20]
        Push(c, c.edx);  // 005720F2 push edx
        Push(c, 0x36B205u);  // 005720F3 push 0x36B205
        c.ecx = c.esi;  // 005720F8 mov ecx, esi
        W32(c.esp + 0x28u, c.ebx);  // 005720FA mov [esp+0x28], ebx
        CallAt(c, 0x00458E10, 0x00572103);  // 005720FE call 0x00458E10
    }
    c.eax = R32(c.eax);  // 00572103 mov eax, [eax]
    Push(c, c.ebp);  // 00572105 push ebp
    W32(c.esp + 0x14u, c.eax);  // 00572106 mov [esp+0x14], eax
    CallAt(c, 0x0011DB20, 0x0057210F);  // 0057210A call 0x0011DB20
    c.esi = c.eax;  // 0057210F mov esi, eax
    c.esp = c.esp + 0x4u;  // 00572111 add esp, 0x04
    if (c.esi == c.ebx) {  // 00572116 jnz 0x0057211D
        c.esi = 0x922E94u;  // 00572118 mov esi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 0057211D push 0x6FA29A7
    c.ecx = c.esi;  // 00572122 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00572129);  // 00572124 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0057212B jnz 0x00572142
        c.ecx = c.esp + 0x20u;  // 0057212D lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00572131 push ecx
        Push(c, 0x6FA29A7u);  // 00572132 push 0x6FA29A7
        c.ecx = c.esi;  // 00572137 mov ecx, esi
        W32(c.esp + 0x28u, c.ebx);  // 00572139 mov [esp+0x28], ebx
        CallAt(c, 0x00458E10, 0x00572142);  // 0057213D call 0x00458E10
    }
    c.edx = R32(c.eax);  // 00572142 mov edx, [eax]
    Push(c, c.ebp);  // 00572144 push ebp
    W32(c.esp + 0x18u, c.edx);  // 00572145 mov [esp+0x18], edx
    CallAt(c, 0x0011DB20, 0x0057214E);  // 00572149 call 0x0011DB20
    c.esi = c.eax;  // 0057214E mov esi, eax
    c.esp = c.esp + 0x4u;  // 00572150 add esp, 0x04
    if (c.esi == c.ebx) {  // 00572155 jnz 0x0057215C
        c.esi = 0x922E94u;  // 00572157 mov esi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 0057215C push 0x71A29A7
    c.ecx = c.esi;  // 00572161 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00572168);  // 00572163 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0057216A jnz 0x00572181
        c.eax = c.esp + 0x20u;  // 0057216C lea eax, [esp+0x20]
        Push(c, c.eax);  // 00572170 push eax
        Push(c, 0x71A29A7u);  // 00572171 push 0x71A29A7
        c.ecx = c.esi;  // 00572176 mov ecx, esi
        W32(c.esp + 0x28u, c.ebx);  // 00572178 mov [esp+0x28], ebx
        CallAt(c, 0x00458E10, 0x00572181);  // 0057217C call 0x00458E10
    }
    c.ecx = R32(c.eax);  // 00572181 mov ecx, [eax]
    Push(c, c.ebp);  // 00572183 push ebp
    W32(c.esp + 0x1Cu, c.ecx);  // 00572184 mov [esp+0x1C], ecx
    CallAt(c, 0x0011DB20, 0x0057218D);  // 00572188 call 0x0011DB20
    c.esi = c.eax;  // 0057218D mov esi, eax
    c.esp = c.esp + 0x4u;  // 0057218F add esp, 0x04
    if (c.esi == c.ebx) {  // 00572194 jnz 0x0057219B
        c.esi = 0x922E94u;  // 00572196 mov esi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 0057219B push 0x3B894C
    c.ecx = c.esi;  // 005721A0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005721A7);  // 005721A2 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005721A9 jnz 0x005721C0
        c.edx = c.esp + 0x20u;  // 005721AB lea edx, [esp+0x20]
        Push(c, c.edx);  // 005721AF push edx
        Push(c, 0x3B894Cu);  // 005721B0 push 0x3B894C
        c.ecx = c.esi;  // 005721B5 mov ecx, esi
        W32(c.esp + 0x28u, c.ebx);  // 005721B7 mov [esp+0x28], ebx
        CallAt(c, 0x00458E10, 0x005721C0);  // 005721BB call 0x00458E10
    }
    c.edi = R32(c.eax);  // 005721C0 mov edi, [eax]
    Push(c, c.ecx);  // 005721C2 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 005721C3 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 005721C7 mov eax, esp
    c.esi = c.esp + 0x24u;  // 005721C9 lea esi, [esp+0x24]
    W32(c.eax, c.ecx);  // 005721CD mov [eax], ecx
    CallAt(c, 0x0056AE40, 0x005721D4);  // 005721CF call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005721D4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005721D6 add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 005721DB jz 0x00572223
        c.edx = R32(c.esp + 0x10u);  // 005721DD mov edx, [esp+0x10]
        Push(c, c.edx);  // 005721E1 push edx
        CallAt(c, 0x0011DB20, 0x005721E7);  // 005721E2 call 0x0011DB20
        c.esi = c.eax;  // 005721E7 mov esi, eax
        c.esp = c.esp + 0x4u;  // 005721E9 add esp, 0x04
        if (c.esi == c.ebx) {  // 005721EE jnz 0x005721F5
            c.esi = 0x922E94u;  // 005721F0 mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 005721F5 push 0x3768B8
        c.ecx = c.esi;  // 005721FA mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00572201);  // 005721FC call 0x0011DB70
        if (c.eax == c.ebx) {  // 00572203 jnz 0x00572217
            c.eax = R32(0x922EC0u);  // 00572205 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0057220A push eax
            Push(c, 0x3768B8u);  // 0057220B push 0x3768B8
            c.ecx = c.esi;  // 00572210 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00572217);  // 00572212 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00572217 mov eax, [eax]
        Push(c, c.eax);  // 00572219 push eax
        CallAt(c, R32(0x9221F4u), 0x00572220);  // 0057221A call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 00572220 add esp, 0x04
    }
    Push(c, c.ecx);  // 00572223 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00572224 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 00572228 mov eax, esp
    c.esi = c.esp + 0x24u;  // 0057222A lea esi, [esp+0x24]
    W32(c.eax, c.ecx);  // 0057222E mov [eax], ecx
    CallAt(c, 0x0056AE40, 0x00572235);  // 00572230 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00572235 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00572237 add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 0057223C jz 0x00572284
        c.edx = R32(c.esp + 0x14u);  // 0057223E mov edx, [esp+0x14]
        Push(c, c.edx);  // 00572242 push edx
        CallAt(c, 0x0011DB20, 0x00572248);  // 00572243 call 0x0011DB20
        c.esi = c.eax;  // 00572248 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057224A add esp, 0x04
        if (c.esi == c.ebx) {  // 0057224F jnz 0x00572256
            c.esi = 0x922E94u;  // 00572251 mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 00572256 push 0x3768B8
        c.ecx = c.esi;  // 0057225B mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00572262);  // 0057225D call 0x0011DB70
        if (c.eax == c.ebx) {  // 00572264 jnz 0x00572278
            c.eax = R32(0x922EC0u);  // 00572266 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0057226B push eax
            Push(c, 0x3768B8u);  // 0057226C push 0x3768B8
            c.ecx = c.esi;  // 00572271 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00572278);  // 00572273 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00572278 mov eax, [eax]
        Push(c, c.eax);  // 0057227A push eax
        CallAt(c, R32(0x9221F4u), 0x00572281);  // 0057227B call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 00572281 add esp, 0x04
    }
    Push(c, c.ecx);  // 00572284 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00572285 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 00572289 mov eax, esp
    c.esi = c.esp + 0x24u;  // 0057228B lea esi, [esp+0x24]
    W32(c.eax, c.ecx);  // 0057228F mov [eax], ecx
    CallAt(c, 0x0056AE40, 0x00572296);  // 00572291 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00572296 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00572298 add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 0057229D jz 0x005722E5
        c.edx = R32(c.esp + 0x18u);  // 0057229F mov edx, [esp+0x18]
        Push(c, c.edx);  // 005722A3 push edx
        CallAt(c, 0x0011DB20, 0x005722A9);  // 005722A4 call 0x0011DB20
        c.esi = c.eax;  // 005722A9 mov esi, eax
        c.esp = c.esp + 0x4u;  // 005722AB add esp, 0x04
        if (c.esi == c.ebx) {  // 005722B0 jnz 0x005722B7
            c.esi = 0x922E94u;  // 005722B2 mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 005722B7 push 0x3768B8
        c.ecx = c.esi;  // 005722BC mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005722C3);  // 005722BE call 0x0011DB70
        if (c.eax == c.ebx) {  // 005722C5 jnz 0x005722D9
            c.eax = R32(0x922EC0u);  // 005722C7 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 005722CC push eax
            Push(c, 0x3768B8u);  // 005722CD push 0x3768B8
            c.ecx = c.esi;  // 005722D2 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x005722D9);  // 005722D4 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 005722D9 mov eax, [eax]
        Push(c, c.eax);  // 005722DB push eax
        CallAt(c, R32(0x9221F4u), 0x005722E2);  // 005722DC call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 005722E2 add esp, 0x04
    }
    Push(c, c.ecx);  // 005722E5 push ecx
    c.eax = c.esp;  // 005722E6 mov eax, esp
    c.esi = c.esp + 0x24u;  // 005722E8 lea esi, [esp+0x24]
    W32(c.eax, c.edi);  // 005722EC mov [eax], edi
    CallAt(c, 0x0056AE40, 0x005722F3);  // 005722EE call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005722F3 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005722F5 add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 005722FA jz 0x0057233E
        Push(c, c.edi);  // 005722FC push edi
        CallAt(c, 0x0011DB20, 0x00572302);  // 005722FD call 0x0011DB20
        c.esi = c.eax;  // 00572302 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00572304 add esp, 0x04
        if (c.esi == c.ebx) {  // 00572309 jnz 0x00572310
            c.esi = 0x922E94u;  // 0057230B mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 00572310 push 0x3768B8
        c.ecx = c.esi;  // 00572315 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057231C);  // 00572317 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0057231E jnz 0x00572332
            c.eax = R32(0x922EC0u);  // 00572320 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00572325 push eax
            Push(c, 0x3768B8u);  // 00572326 push 0x3768B8
            c.ecx = c.esi;  // 0057232B mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00572332);  // 0057232D call 0x0011EA10
        }
        c.ecx = R32(c.eax);  // 00572332 mov ecx, [eax]
        Push(c, c.ecx);  // 00572334 push ecx
        CallAt(c, R32(0x9221F4u), 0x0057233B);  // 00572335 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0057233B add esp, 0x04
    }
    Push(c, 0xB6A4530u);  // 0057233E push 0xB6A4530
    Push(c, c.ebp);  // 00572343 push ebp
    CallAt(c, R32(0x9221A4u), 0x0057234A);  // 00572344 call [0x009221A4]
    c.eax = R32(c.esp + 0x18u);  // 0057234A mov eax, [esp+0x18]
    c.edx = R32(0x921E54u);  // 0057234E mov edx, [0x00921E54]
    Push(c, c.eax);  // 00572354 push eax
    W8(c.edx + 0x8F8u, uint8_t((c.ebx & 0xFF)));  // 00572355 mov byte ptr [edx+0x8F8], bl
    CallAt(c, R32(0x922540u), 0x00572361);  // 0057235B call [0x00922540]
    c.ecx = R32(c.esp + 0x20u);  // 00572361 mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 00572365 push ecx
    CallAt(c, R32(0x922540u), 0x0057236C);  // 00572366 call [0x00922540]
    c.edx = R32(c.esp + 0x28u);  // 0057236C mov edx, [esp+0x28]
    Push(c, c.edx);  // 00572370 push edx
    CallAt(c, R32(0x922540u), 0x00572377);  // 00572371 call [0x00922540]
    Push(c, c.edi);  // 00572377 push edi
    CallAt(c, R32(0x922540u), 0x0057237E);  // 00572378 call [0x00922540]
    Push(c, c.ebp);  // 0057237E push ebp
    CallAt(c, R32(0x922540u), 0x00572385);  // 0057237F call [0x00922540]
    c.esp = c.esp + 0x1Cu;  // 00572385 add esp, 0x1C
    c.edi = Pop(c);  // 00572388 pop edi
    c.esi = Pop(c);  // 00572389 pop esi
    c.ebp = Pop(c);  // 0057238A pop ebp
    c.ebx = Pop(c);  // 0057238B pop ebx
    c.esp = c.esp + 0xCu;  // 0057238C add esp, 0x0C
    return Ret(c);  // 0057238F ret
}

// BroLvl_liberator_Scr_StartThread_ent_LIBEATOR_WaitFramesLoop_575770 (00575770): a piece of Scr_StartThread_ent_LIBEATOR (+0x3A0); the texts HINT_NONE; calls Scr_WaitFrames, ScriptString_FromText, ScriptString_Release, DynArray_Resize, Scr_WaitTill; the script interface's 0x922588, 0x9221A4, 0x922564, 0x92250C, 0x922BA0, 0x922BA4, 0x9224FC, 0x922568, 0x9225B4, 0x9225C0, 0x922B20, 0x9224C0, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_liberator_Scr_StartThread_ent_LIBEATOR_WaitFramesLoop_575770(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00575770 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00575776 push 0xFFFFFFFF
    Push(c, 0x34C707u);  // 00575778 push 0x34C707
    Push(c, c.eax);  // 0057577D push eax
    c.eax = R32(0x921E54u);  // 0057577E mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 00575783 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0xD7Cu);  // 0057578A mov eax, [eax+0xD7C]
    c.esp = c.esp - 0x34u;  // 00575790 sub esp, 0x34
    Push(c, c.ebx);  // 00575793 push ebx
    Push(c, c.esi);  // 00575794 push esi
    Push(c, c.edi);  // 00575795 push edi
    Push(c, c.eax);  // 00575796 push eax
    CallAt(c, R32(0x922588u), 0x0057579D);  // 00575797 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0057579D mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 005757A3 add esp, 0x04
    if (c.eax != c.ecx) goto loc_005757D7;  // 005757A8 jnz 0x005757D7
    c.ebx = c.ebx;  // 005757AA lea ebx, [ebx]
loc_005757B0:
    Push(c, 0x0u);  // 005757B0 push 0x00
    CallAt(c, 0x0011E540, 0x005757B7);  // 005757B2 call 0x0011E540
    c.ecx = R32(0x921E54u);  // 005757B7 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xD7Cu);  // 005757BD mov eax, [ecx+0xD7C]
    Push(c, c.eax);  // 005757C3 push eax
    CallAt(c, R32(0x922588u), 0x005757CA);  // 005757C4 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 005757CA mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 005757D0 add esp, 0x08
    if (c.eax == c.ecx) goto loc_005757B0;  // 005757D5 jz 0x005757B0
loc_005757D7:
    c.eax = R32(0x921E54u);  // 005757D7 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005757DE jz 0x005757E5
        c.eax = c.eax + 0x4u;  // 005757E0 add eax, 0x04
        goto loc_005757E7;  // 005757E3 jmp 0x005757E7
    }
    c.eax = 0u;  // 005757E5 xor eax, eax
loc_005757E7:
    c.eax = R32(c.eax);  // 005757E7 mov eax, [eax]
    Push(c, 0x418CF5Eu);  // 005757E9 push 0x418CF5E
    Push(c, c.eax);  // 005757EE push eax
    CallAt(c, R32(0x9221A4u), 0x005757F5);  // 005757EF call [0x009221A4]
    c.edx = R32(0x921E54u);  // 005757F5 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA7Cu);  // 005757FB mov eax, [edx+0xA7C]
    Push(c, c.eax);  // 00575801 push eax
    CallAt(c, R32(0x922564u), 0x00575808);  // 00575802 call [0x00922564]
    c.eax = R32(0x921E54u);  // 00575808 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA7Cu);  // 0057580D mov eax, [eax+0xA7C]
    Push(c, c.eax);  // 00575813 push eax
    CallAt(c, R32(0x92250Cu), 0x0057581A);  // 00575814 call [0x0092250C]
    c.ecx = R32(0x921E54u);  // 0057581A mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD7Cu);  // 00575820 mov edx, [ecx+0xD7C]
    Push(c, c.edx);  // 00575826 push edx
    c.eax = c.esp + 0x30u;  // 00575827 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0057582B push eax
    CallAt(c, R32(0x922BA0u), 0x00575832);  // 0057582C call [0x00922BA0]
    c.edx = R32(c.eax);  // 00575832 mov edx, [eax]
    c.esp = c.esp + 0xCu;  // 00575834 add esp, 0x0C
    c.ecx = c.esp;  // 00575837 mov ecx, esp
    W32(c.ecx, c.edx);  // 00575839 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0057583B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0057583E mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00575841 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00575844 mov [ecx+0x08], eax
    c.ecx = R32(0x921E54u);  // 00575847 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA7Cu);  // 0057584D mov edx, [ecx+0xA7C]
    Push(c, c.edx);  // 00575853 push edx
    CallAt(c, R32(0x922BA4u), 0x0057585A);  // 00575854 call [0x00922BA4]
    c.eax = R32(0x921E54u);  // 0057585A mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 0057585F mov ecx, [eax+0xA20]
    c.eax = R32(c.eax + 0xA7Cu);  // 00575865 mov eax, [eax+0xA7C]
    Push(c, c.ecx);  // 0057586B push ecx
    Push(c, c.eax);  // 0057586C push eax
    CallAt(c, R32(0x9224FCu), 0x00575873);  // 0057586D call [0x009224FC]
    c.eax = R32(0x921E54u);  // 00575873 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xD7Cu);  // 00575878 mov eax, [eax+0xD7C]
    Push(c, c.eax);  // 0057587E push eax
    CallAt(c, R32(0x922568u), 0x00575885);  // 0057587F call [0x00922568]
    c.esp = c.esp + 0x1Cu;  // 00575885 add esp, 0x1C
    Push(c, 0x83B134u);  // 00575888 push 0x83B134
    c.ecx = c.esp + 0x10u;  // 0057588D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00575896);  // 00575891 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00575896 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA64u);  // 0057589C mov eax, [ecx+0xA64]
    c.edx = c.esp + 0xCu;  // 005758A2 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005758A6 push edx
    Push(c, c.eax);  // 005758A7 push eax
    W32(c.esp + 0x50u, 0x0u);  // 005758A8 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9225B4u), 0x005758B6);  // 005758B0 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005758B6 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005758B9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 005758BD mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005758CA);  // 005758C5 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005758CA mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA64u);  // 005758CF mov eax, [eax+0xA64]
    Push(c, 0x2B53C51Bu);  // 005758D5 push 0x2B53C51B
    Push(c, c.eax);  // 005758DA push eax
    CallAt(c, R32(0x9225C0u), 0x005758E1);  // 005758DB call [0x009225C0]
    c.ecx = R32(0x921E54u);  // 005758E1 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA64u);  // 005758E7 mov eax, [ecx+0xA64]
    Push(c, c.eax);  // 005758ED push eax
    CallAt(c, R32(0x922568u), 0x005758F4);  // 005758EE call [0x00922568]
    c.edx = R32(0x921E54u);  // 005758F4 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA64u);  // 005758FA mov eax, [edx+0xA64]
    Push(c, 0x6D65A05u);  // 00575900 push 0x6D65A05
    Push(c, c.eax);  // 00575905 push eax
    CallAt(c, R32(0x9221A4u), 0x0057590C);  // 00575906 call [0x009221A4]
    c.esi = R32(0x921E54u);  // 0057590C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 00575912 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 00575918 add esi, 0xCFC
    c.ebx = 0x3u;  // 0057591E mov ebx, 0x03
    c.esp = c.esp + 0x14u;  // 00575923 add esp, 0x14
    if (c.eax <= c.ebx) {  // 00575928 jnbe 0x00575935
        Push(c, 0x7u);  // 0057592A push 0x07
        Push(c, 0x4u);  // 0057592C push 0x04
        c.ecx = c.esi;  // 0057592E mov ecx, esi
        CallAt(c, 0x00015A90, 0x00575935);  // 00575930 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00575935 mov esi, [esi]
    c.esi = c.esi + 0xCu;  // 00575937 add esi, 0x0C
    c.esi = R32(c.esi);  // 0057593A mov esi, [esi]
    Push(c, 0x25C145F6u);  // 0057593C push 0x25C145F6
    Push(c, c.esi);  // 00575941 push esi
    CallAt(c, R32(0x9221A4u), 0x00575948);  // 00575942 call [0x009221A4]
    c.esi = R32(0x921E54u);  // 00575948 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057594E mov eax, [esi+0xD04]
    c.edi = R32(0x8C9128u);  // 00575954 mov edi, [0x008C9128]
    c.esi = c.esi + 0xCFCu;  // 0057595A add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 00575960 add esp, 0x08
    if (c.eax <= c.ebx) {  // 00575965 jnbe 0x00575972
        Push(c, 0x7u);  // 00575967 push 0x07
        Push(c, 0x4u);  // 00575969 push 0x04
        c.ecx = c.esi;  // 0057596B mov ecx, esi
        CallAt(c, 0x00015A90, 0x00575972);  // 0057596D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00575972 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 00575974 add eax, 0x0C
    c.eax = R32(c.eax);  // 00575977 mov eax, [eax]
    Push(c, c.eax);  // 00575979 push eax
    c.ecx = c.esp + 0x2Cu;  // 0057597A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0057597E push ecx
    CallAt(c, R32(0x922BA0u), 0x00575985);  // 0057597F call [0x00922BA0]
    c.edx = R32(c.eax);  // 00575985 mov edx, [eax]
    c.esi = R32(0x921E54u);  // 00575987 mov esi, [0x00921E54]
    W32(c.esp + 0x18u, c.edx);  // 0057598D mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 00575991 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 00575994 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00575998 mov edx, [eax+0x08]
    c.esi = c.esi + 0xCFCu;  // 0057599B add esi, 0xCFC
    W32(c.esp + 0x20u, c.edx);  // 005759A1 mov [esp+0x20], edx
    c.eax = R32(c.esi + 0x8u);  // 005759A5 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 005759A8 add esp, 0x08
    if (c.eax <= c.ebx) {  // 005759AD jnbe 0x005759BA
        Push(c, 0x7u);  // 005759AF push 0x07
        Push(c, 0x4u);  // 005759B1 push 0x04
        c.ecx = c.esi;  // 005759B3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005759BA);  // 005759B5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005759BA mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005759BC add eax, 0x0C
    c.eax = R32(c.eax);  // 005759BF mov eax, [eax]
    Push(c, c.eax);  // 005759C1 push eax
    c.ecx = c.esp + 0x38u;  // 005759C2 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005759C6 push ecx
    CallAt(c, R32(0x922B20u), 0x005759CD);  // 005759C7 call [0x00922B20]
    c.edx = R32(c.eax);  // 005759CD mov edx, [eax]
    c.esi = R32(0x921E54u);  // 005759CF mov esi, [0x00921E54]
    W32(c.esp + 0x24u, c.edx);  // 005759D5 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 005759D9 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 005759DC mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 005759E0 mov edx, [eax+0x08]
    c.esi = c.esi + 0xCFCu;  // 005759E3 add esi, 0xCFC
    W32(c.esp + 0x2Cu, c.edx);  // 005759E9 mov [esp+0x2C], edx
    c.eax = R32(c.esi + 0x8u);  // 005759ED mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 005759F0 add esp, 0x08
    if (c.eax <= c.ebx) {  // 005759F5 jnbe 0x00575A02
        Push(c, 0x7u);  // 005759F7 push 0x07
        Push(c, 0x4u);  // 005759F9 push 0x04
        c.ecx = c.esi;  // 005759FB mov ecx, esi
        CallAt(c, 0x00015A90, 0x00575A02);  // 005759FD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00575A02 mov eax, [esi]
    Push(c, c.edi);  // 00575A04 push edi
    c.ecx = c.esp + 0x14u;  // 00575A05 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00575A09 push ecx
    c.edx = c.esp + 0x24u;  // 00575A0A lea edx, [esp+0x24]
    Push(c, c.edx);  // 00575A0E push edx
    c.eax = c.eax + 0xCu;  // 00575A0F add eax, 0x0C
    c.eax = R32(c.eax);  // 00575A12 mov eax, [eax]
    Push(c, 0x4C6BAA83u);  // 00575A14 push 0x4C6BAA83
    Push(c, c.eax);  // 00575A19 push eax
    CallAt(c, R32(0x9224C0u), 0x00575A20);  // 00575A1A call [0x009224C0]
    c.esi = R32(0x921E54u);  // 00575A20 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 00575A26 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 00575A2C add esi, 0xCFC
    c.esp = c.esp + 0x14u;  // 00575A32 add esp, 0x14
    ua = c.eax; ub = c.ebx;
    c.edi = 0x4C6BAA83u;  // 00575A37 mov edi, 0x4C6BAA83
    if (ua <= ub) {  // 00575A3C jnbe 0x00575A49
        Push(c, 0x7u);  // 00575A3E push 0x07
        Push(c, 0x4u);  // 00575A40 push 0x04
        c.ecx = c.esi;  // 00575A42 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00575A49);  // 00575A44 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00575A49 mov eax, [esi]
    Push(c, c.edi);  // 00575A4B push edi
    Push(c, c.ecx);  // 00575A4C push ecx
    c.eax = c.eax + 0xCu;  // 00575A4D add eax, 0x0C
    c.eax = R32(c.eax);  // 00575A50 mov eax, [eax]
    c.ecx = c.esp;  // 00575A52 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00575A54 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 00575A58 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x00575A5F);  // 00575A5A call 0x0011E570
    c.esi = R32(0x921E54u);  // 00575A5F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 00575A65 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 00575A6B add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 00575A71 add esp, 0x08
    if (c.eax <= c.ebx) {  // 00575A76 jnbe 0x00575A83
        Push(c, 0x7u);  // 00575A78 push 0x07
        Push(c, 0x4u);  // 00575A7A push 0x04
        c.ecx = c.esi;  // 00575A7C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00575A83);  // 00575A7E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00575A83 mov eax, [esi]
    c.esi = R32(c.eax + 0xCu);  // 00575A85 mov esi, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 00575A88 add eax, 0x0C
    Push(c, 0xCu);  // 00575A8B push 0x0C
    CallAt(c, R32(0x922928u), 0x00575A93);  // 00575A8D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00575A93 add esp, 0x04
    if (c.eax != 0) {  // 00575A98 jz 0x00575AAC
        W32(c.eax, 0x7F5BA0u);  // 00575A9A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A470u);  // 00575AA0 mov dword ptr [eax+0x04], 0x56A470
        W32(c.eax + 0x8u, c.esi);  // 00575AA7 mov [eax+0x08], esi
        goto loc_00575AAE;  // 00575AAA jmp 0x00575AAE
    }
    c.eax = 0u;  // 00575AAC xor eax, eax
loc_00575AAE:
    Push(c, 0x0u);  // 00575AAE push 0x00
    Push(c, c.eax);  // 00575AB0 push eax
    Push(c, c.esi);  // 00575AB1 push esi
    Push(c, 0x0u);  // 00575AB2 push 0x00
    Push(c, 0x0u);  // 00575AB4 push 0x00
    Push(c, 0x0u);  // 00575AB6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00575ABE);  // 00575AB8 call [0x0092216C]
    c.ecx = R32(c.esp + 0x58u);  // 00575ABE mov ecx, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 00575AC2 add esp, 0x18
    c.edi = Pop(c);  // 00575AC5 pop edi
    c.esi = Pop(c);  // 00575AC6 pop esi
    W32(c.fs_base, c.ecx);  // 00575AC7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00575ACE pop ebx
    c.esp = c.esp + 0x40u;  // 00575ACF add esp, 0x40
    return Ret(c);  // 00575AD2 ret
}

// BroLvl_liberator_InitBombTargets_WaitLoop_579DD0 (00579DD0): a piece of BroLvl_liberator_InitBombTargets (+0x360); the texts script_origin, flak_generic_pushed; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x922188, 0x922238, 0x92222C, 0x922B20, 0x9222F0, 0x9221DC, 0x922928, 0x92216C, 0x922230; a loop; an SEH frame
void BroLvl_liberator_InitBombTargets_WaitLoop_579DD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00579DD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00579DD6 push 0xFFFFFFFF
    Push(c, 0x34C8EAu);  // 00579DD8 push 0x34C8EA
    Push(c, c.eax);  // 00579DDD push eax
    c.eax = R32(0x921E54u);  // 00579DDE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 00579DE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x88u;  // 00579DEA sub esp, 0x88
    Push(c, c.ebx);  // 00579DF0 push ebx
    Push(c, c.ebp);  // 00579DF1 push ebp
    W32(c.eax + 0xAA8u, 0x2u);  // 00579DF2 mov dword ptr [eax+0xAA8], 0x02
    c.eax = R32(0x921E54u);  // 00579DFC mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.esi);  // 00579E03 push esi
    Push(c, c.edi);  // 00579E04 push edi
    if (ua != 0) {  // 00579E05 jz 0x00579E0C
        c.eax = c.eax + 0x4u;  // 00579E07 add eax, 0x04
        goto loc_00579E0E;  // 00579E0A jmp 0x00579E0E
    }
    c.eax = 0u;  // 00579E0C xor eax, eax
loc_00579E0E:
    c.eax = R32(c.eax);  // 00579E0E mov eax, [eax]
    Push(c, 0x25C2CCF0u);  // 00579E10 push 0x25C2CCF0
    Push(c, c.eax);  // 00579E15 push eax
    CallAt(c, R32(0x922188u), 0x00579E1C);  // 00579E16 call [0x00922188]
    c.ecx = R32(0x921E54u);  // 00579E1C mov ecx, [0x00921E54]
    W8(c.ecx + 0xC90u, uint8_t(0x1u));  // 00579E22 mov byte ptr [ecx+0xC90], 0x01
    c.edx = R32(0x921E54u);  // 00579E29 mov edx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0xC90u)));  // 00579E2F mov al, byte ptr [edx+0xC90]
    c.esp = c.esp + 0x8u;  // 00579E35 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0057A19F;  // 00579E3A jz 0x0057A19F
loc_00579E40:
    W32(c.esp + 0x18u, 0x1F4u);  // 00579E40 mov dword ptr [esp+0x18], 0x1F4
    goto loc_00579E50;  // 00579E48 jmp 0x00579E50
loc_00579E50:
    Push(c, 0x3F800000u);  // 00579E50 push 0x3F800000
    Push(c, 0xBF800000u);  // 00579E55 push 0xBF800000
    CallAt(c, R32(0x922238u), 0x00579E60);  // 00579E5A call [0x00922238]
    Push(c, 0x3F800000u);  // 00579E60 push 0x3F800000
    FstpF(c, c.esp + 0x30u);  // 00579E65 fstp [esp+0x30]
    Push(c, 0xBF800000u);  // 00579E69 push 0xBF800000
    CallAt(c, R32(0x922238u), 0x00579E74);  // 00579E6E call [0x00922238]
    Push(c, 0x40000000u);  // 00579E74 push 0x40000000
    FstpF(c, c.esp + 0x30u);  // 00579E79 fstp [esp+0x30]
    Push(c, 0xC0000000u);  // 00579E7D push 0xC0000000
    CallAt(c, R32(0x922238u), 0x00579E88);  // 00579E82 call [0x00922238]
    FstpF(c, c.esp + 0x38u);  // 00579E88 fstp [esp+0x38]
    Push(c, 0xC00u);  // 00579E8C push 0xC00
    CallAt(c, R32(0x92222Cu), 0x00579E97);  // 00579E91 call [0x0092222C]
    c.esi = c.eax;  // 00579E97 mov esi, eax
    Push(c, 0xC00u);  // 00579E99 push 0xC00
    c.esi = c.esi + 0x400u;  // 00579E9E add esi, 0x400
    CallAt(c, R32(0x92222Cu), 0x00579EAA);  // 00579EA4 call [0x0092222C]
    c.edi = c.eax;  // 00579EAA mov edi, eax
    Push(c, 0x600u);  // 00579EAC push 0x600
    c.edi = c.edi + 0x400u;  // 00579EB1 add edi, 0x400
    CallAt(c, R32(0x92222Cu), 0x00579EBD);  // 00579EB7 call [0x0092222C]
    LoadSS(c, 1, R32(0x922EACu));  // 00579EBD movss xmm1, dword ptr [0x00922EAC]
    c.ecx = c.eax;  // 00579EC5 mov ecx, eax
    c.eax = R32(c.esp + 0x48u);  // 00579EC7 mov eax, [esp+0x48]
    W32(c.esp + 0x34u, c.eax);  // 00579ECB mov [esp+0x34], eax
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00579ECF cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 00579ED3 mulss xmm0, [esp+0x34]
    c.esi = R32(0x922EC0u);  // 00579ED9 mov esi, [0x00922EC0]
    c.esp = c.esp + 0x24u;  // 00579EDF add esp, 0x24
    c.ecx = c.ecx + 0x200u;  // 00579EE2 add ecx, 0x200
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00579EEB lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ebp = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00579EEF cvttss2si ebp, xmm0
    if (!EvenParity(ua & ub)) {  // 00579EF3 jp 0x00579EF7
        c.ebp = c.esi;  // 00579EF5 mov ebp, esi
    }
    c.edx = R32(c.esp + 0x1Cu);  // 00579EF7 mov edx, [esp+0x1C]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00579EFB cvtsi2ss xmm0, edi
    W32(c.esp + 0x10u, c.edx);  // 00579EFF mov [esp+0x10], edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00579F03 mulss xmm0, [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00579F0C lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00579F10 cvttss2si edi, xmm0
    if (!EvenParity(ua & ub)) {  // 00579F14 jp 0x00579F18
        c.edi = c.esi;  // 00579F16 mov edi, esi
    }
    c.eax = R32(c.esp + 0x20u);  // 00579F18 mov eax, [esp+0x20]
    W32(c.esp + 0x10u, c.eax);  // 00579F1C mov [esp+0x10], eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00579F20 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00579F24 mulss xmm0, [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00579F2D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00579F31 jnp 0x00579F37
        c.esi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00579F33 cvttss2si esi, xmm0
    }
    c.ecx = R32(0x921E54u);  // 00579F37 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA20u);  // 00579F3D mov edx, [ecx+0xA20]
    Push(c, c.edx);  // 00579F43 push edx
    c.eax = c.esp + 0x6Cu;  // 00579F44 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 00579F48 push eax
    CallAt(c, R32(0x922B20u), 0x00579F4F);  // 00579F49 call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 00579F4F mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 00579F52 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 00579F54 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 00579F57 mov [esp+0x38], edx
    c.edx = R32(0x921E54u);  // 00579F5B mov edx, [0x00921E54]
    W32(c.esp + 0x34u, c.ecx);  // 00579F61 mov [esp+0x34], ecx
    c.ecx = uint32_t(sse_cvtt(F(c.esp + 0x34u)));  // 00579F65 cvttss2si ecx, [esp+0x34]
    W32(c.esp + 0x3Cu, c.eax);  // 00579F6B mov [esp+0x3C], eax
    c.eax = R32(c.edx + 0xA20u);  // 00579F6F mov eax, [edx+0xA20]
    c.ebp = c.ebp + c.ecx;  // 00579F75 add ebp, ecx
    Push(c, c.eax);  // 00579F77 push eax
    c.ecx = c.esp + 0x8Cu;  // 00579F78 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 00579F7F push ecx
    CallAt(c, R32(0x922B20u), 0x00579F86);  // 00579F80 call [0x00922B20]
    c.edx = R32(c.eax);  // 00579F86 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00579F88 mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 00579F8B mov [esp+0x6C], edx
    c.edx = R32(c.eax + 0x8u);  // 00579F8F mov edx, [eax+0x08]
    W32(c.esp + 0x70u, c.ecx);  // 00579F92 mov [esp+0x70], ecx
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x70u)));  // 00579F96 cvttss2si eax, [esp+0x70]
    c.edi = c.edi + c.eax;  // 00579F9C add edi, eax
    c.eax = R32(0x921E54u);  // 00579F9E mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 00579FA3 mov ecx, [eax+0xA20]
    W32(c.esp + 0x74u, c.edx);  // 00579FA9 mov [esp+0x74], edx
    Push(c, c.ecx);  // 00579FAD push ecx
    c.edx = c.esp + 0x88u;  // 00579FAE lea edx, [esp+0x88]
    Push(c, c.edx);  // 00579FB5 push edx
    CallAt(c, R32(0x922B20u), 0x00579FBC);  // 00579FB6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00579FBC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00579FBE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00579FC1 mov eax, [eax+0x08]
    W32(c.esp + 0x70u, c.eax);  // 00579FC4 mov [esp+0x70], eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x70u)));  // 00579FC8 cvttss2si eax, [esp+0x70]
    c.esp = c.esp + 0x18u;  // 00579FCE add esp, 0x18
    c.esi = c.esi + c.eax;  // 00579FD1 add esi, eax
    W32(c.esp + 0x50u, c.ecx);  // 00579FD3 mov [esp+0x50], ecx
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00579FD7 cvtsi2ss xmm0, esi
    c.xmm[1].f[0] = float(int32_t(c.edi));  // 00579FDB cvtsi2ss xmm1, edi
    c.xmm[2].f[0] = float(int32_t(c.ebp));  // 00579FDF cvtsi2ss xmm2, ebp
    Push(c, 0x83AB88u);  // 00579FE3 push 0x83AB88
    c.ecx = c.esp + 0x2Cu;  // 00579FE8 lea ecx, [esp+0x2C]
    W32(c.esp + 0x58u, c.edx);  // 00579FEC mov [esp+0x58], edx
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00579FF0 movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00579FF6 movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00579FFC movss [esp+0x50], xmm0
    CallAt(c, 0x0011EB50, 0x0057A007);  // 0057A002 call 0x0011EB50
    c.ebp = 0u;  // 0057A007 xor ebp, ebp
    Push(c, c.ebp);  // 0057A009 push ebp
    c.ecx = c.esp + 0x48u;  // 0057A00A lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0057A00E push ecx
    Push(c, c.eax);  // 0057A00F push eax
    W32(c.esp + 0xACu, c.ebp);  // 0057A010 mov [esp+0xAC], ebp
    CallAt(c, R32(0x9222F0u), 0x0057A01D);  // 0057A017 call [0x009222F0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0057A01D or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 0057A020 add esp, 0x0C
    c.ecx = c.esp + 0x28u;  // 0057A023 lea ecx, [esp+0x28]
    c.edi = c.eax;  // 0057A027 mov edi, eax
    W32(c.esp + 0xA0u, c.esi);  // 0057A029 mov [esp+0xA0], esi
    CallAt(c, 0x0011D640, 0x0057A035);  // 0057A030 call 0x0011D640
    c.edx = R32(0x921E54u);  // 0057A035 mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0xAA8u);  // 0057A03B mov ecx, [edx+0xAA8]
    LoadSS(c, 0, R32(0x83EDC8u));  // 0057A041 movss xmm0, dword ptr [0x0083EDC8]
    c.eax = 0x2u;  // 0057A049 mov eax, 0x02
    c.eax = c.eax - c.ecx;  // 0057A04E sub eax, ecx
    c.eax = c.eax + c.eax * 4;  // 0057A050 lea eax, [eax+eax*4]
    c.eax = c.eax << 1u;  // 0057A053 shl eax, 0x01
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057A055 cvtsi2ss xmm1, eax
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057A059 mulss xmm1, xmm0
    Push(c, c.ecx);  // 0057A05D push ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057A05E addss xmm1, xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 0057A062 movss [esp], xmm1
    CallAt(c, 0x0011E4F0, 0x0057A06C);  // 0057A067 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0057A06C add esp, 0x04
    Push(c, 0x805D38u);  // 0057A06F push 0x805D38
    c.ecx = c.esp + 0x18u;  // 0057A074 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0057A07D);  // 0057A078 call 0x0011EB50
    Push(c, c.ebp);  // 0057A07D push ebp
    Push(c, c.ebp);  // 0057A07E push ebp
    Push(c, c.ebp);  // 0057A07F push ebp
    c.ecx = c.esp + 0x20u;  // 0057A080 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0057A084 push ecx
    Push(c, c.edi);  // 0057A085 push edi
    W32(c.esp + 0xB4u, 0x1u);  // 0057A086 mov dword ptr [esp+0xB4], 0x01
    CallAt(c, R32(0x9221DCu), 0x0057A097);  // 0057A091 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0057A097 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0057A09A lea ecx, [esp+0x14]
    W32(c.esp + 0xA0u, c.esi);  // 0057A09E mov [esp+0xA0], esi
    CallAt(c, 0x0011D640, 0x0057A0AA);  // 0057A0A5 call 0x0011D640
    Push(c, 0x4u);  // 0057A0AA push 0x04
    CallAt(c, R32(0x92222Cu), 0x0057A0B2);  // 0057A0AC call [0x0092222C]
    c.esi = c.eax;  // 0057A0B2 mov esi, eax
    c.eax = R32(0x921E54u);  // 0057A0B4 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0057A0B9 add esp, 0x04
    c.esi = c.esi + 0x2u;  // 0057A0BC add esi, 0x02
    if (c.eax != c.ebp) {  // 0057A0C1 jz 0x0057A0C6
        c.ebp = c.eax + 0x4u;  // 0057A0C3 lea ebp, [eax+0x04]
    }
    c.edx = c.esp + 0x8Cu;  // 0057A0C6 lea edx, [esp+0x8C]
    Push(c, c.edi);  // 0057A0CD push edi
    Push(c, c.edx);  // 0057A0CE push edx
    CallAt(c, R32(0x922B20u), 0x0057A0D5);  // 0057A0CF call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 0057A0D5 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 0057A0D8 mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 0057A0DB mov ebx, [eax]
    c.ebp = R32(c.ebp);  // 0057A0DD mov ebp, [ebp]
    Push(c, 0x1Cu);  // 0057A0E0 push 0x1C
    W32(c.esp + 0x48u, c.ecx);  // 0057A0E2 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0057A0E6 mov [esp+0x4C], edx
    CallAt(c, R32(0x922928u), 0x0057A0F0);  // 0057A0EA call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0057A0F0 add esp, 0x0C
    if (c.eax != 0) {  // 0057A0F5 jz 0x0057A11F
        c.edx = R32(c.esp + 0x3Cu);  // 0057A0F7 mov edx, [esp+0x3C]
        c.ecx = c.eax + 0x10u;  // 0057A0FB lea ecx, [eax+0x10]
        W32(c.eax, 0x80543Cu);  // 0057A0FE mov dword ptr [eax], 0x80543C
        W32(c.eax + 0x4u, 0x569CE0u);  // 0057A104 mov dword ptr [eax+0x04], 0x569CE0
        W32(c.eax + 0x8u, c.ebp);  // 0057A10B mov [eax+0x08], ebp
        W32(c.ecx, c.ebx);  // 0057A10E mov [ecx], ebx
        W32(c.ecx + 0x4u, c.edx);  // 0057A110 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x40u);  // 0057A113 mov edx, [esp+0x40]
        W32(c.eax + 0xCu, c.esi);  // 0057A117 mov [eax+0x0C], esi
        W32(c.ecx + 0x8u, c.edx);  // 0057A11A mov [ecx+0x08], edx
        goto loc_0057A121;  // 0057A11D jmp 0x0057A121
    }
    c.eax = 0u;  // 0057A11F xor eax, eax
loc_0057A121:
    Push(c, 0x0u);  // 0057A121 push 0x00
    Push(c, c.eax);  // 0057A123 push eax
    Push(c, c.ebp);  // 0057A124 push ebp
    Push(c, 0x0u);  // 0057A125 push 0x00
    Push(c, 0x0u);  // 0057A127 push 0x00
    Push(c, 0x0u);  // 0057A129 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057A131);  // 0057A12B call [0x0092216C]
    Push(c, 0xCu);  // 0057A131 push 0x0C
    CallAt(c, R32(0x922928u), 0x0057A139);  // 0057A133 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0057A139 add esp, 0x1C
    if (c.eax != 0) {  // 0057A13E jz 0x0057A152
        W32(c.eax, 0x7F5BA0u);  // 0057A140 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x569CC0u);  // 0057A146 mov dword ptr [eax+0x04], 0x569CC0
        W32(c.eax + 0x8u, c.edi);  // 0057A14D mov [eax+0x08], edi
        goto loc_0057A154;  // 0057A150 jmp 0x0057A154
    }
    c.eax = 0u;  // 0057A152 xor eax, eax
loc_0057A154:
    Push(c, 0x0u);  // 0057A154 push 0x00
    Push(c, c.eax);  // 0057A156 push eax
    Push(c, c.edi);  // 0057A157 push edi
    Push(c, 0x0u);  // 0057A158 push 0x00
    Push(c, 0x0u);  // 0057A15A push 0x00
    Push(c, 0x0u);  // 0057A15C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057A164);  // 0057A15E call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 0057A164 mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 0057A168 add esp, 0x18
    c.eax = c.eax - 1u;  // 0057A16B dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0057A16C mov [esp+0x18], eax
    if (ua != 0) goto loc_00579E50;  // 0057A170 jnz 0x00579E50
    Push(c, 0x40400000u);  // 0057A176 push 0x40400000
    CallAt(c, R32(0x922230u), 0x0057A181);  // 0057A17B call [0x00922230]
    FstpF(c, c.esp);  // 0057A181 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0057A189);  // 0057A184 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 0057A189 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xC90u)));  // 0057A18E mov cl, byte ptr [eax+0xC90]
    c.esp = c.esp + 0x4u;  // 0057A194 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_00579E40;  // 0057A199 jnz 0x00579E40
loc_0057A19F:
    c.ecx = R32(c.esp + 0x98u);  // 0057A19F mov ecx, [esp+0x98]
    c.edi = Pop(c);  // 0057A1A6 pop edi
    c.esi = Pop(c);  // 0057A1A7 pop esi
    c.ebp = Pop(c);  // 0057A1A8 pop ebp
    W32(c.fs_base, c.ecx);  // 0057A1A9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0057A1B0 pop ebx
    c.esp = c.esp + 0x94u;  // 0057A1B1 add esp, 0x94
    return Ret(c);  // 0057A1B7 ret
}

// BroLvl_liberator_WaitOnObjectLoop_58D8F7 (0058D8F7): a piece of FUN_0058a060 (+0x3897); calls DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_libeator_DynArray_At_Resize, Scr_WaitOnObject, BroLvl_prologue_DynArrayString_At, BroLvl_prologue_DynArray_At_Resize, DynArray_Resize4_LIBEATOR, DynArray_ReserveString_PROLOGUE, DynArray_Resize4_PROLOGUE, BroLvl_liberator_CheckNoLock; the script interface's 0x9224A4, 0x922548, 0x9224A8, 0x922368, 0x922374, 0x922380, 0x92238C, 0x922844; a loop
void BroLvl_liberator_WaitOnObjectLoop_58D8F7(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 0058D8F7 lea esp, [esp]
    c.edi = c.edi;  // 0058D8FE mov edi, edi
loc_0058D900:
    c.ebp = R32(0x921E54u);  // 0058D900 mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0xDBCu);  // 0058D906 mov eax, [ebp+0xDBC]
    c.ebx = R32(c.esp + 0x10u);  // 0058D90C mov ebx, [esp+0x10]
    c.ebp = c.ebp + 0xDB4u;  // 0058D910 add ebp, 0xDB4
    ua = c.edi; ub = c.eax;
    c.esi = c.edi;  // 0058D918 mov esi, edi
    if (ua < ub) {  // 0058D91A jnb 0x0058D923
        c.eax = R32(c.ebp);  // 0058D91C mov eax, [ebp]
        c.eax = c.eax + c.ebx;  // 0058D91F add eax, ebx
        goto loc_0058D939;  // 0058D921 jmp 0x0058D939
    }
    c.eax = c.edi + 0x1u;  // 0058D923 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 0058D926 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0058D929 push ecx
    Push(c, c.eax);  // 0058D92A push eax
    c.ecx = c.ebp;  // 0058D92B mov ecx, ebp
    CallAt(c, 0x00015A90, 0x0058D932);  // 0058D92D call 0x00015A90
    c.eax = R32(c.ebp);  // 0058D932 mov eax, [ebp]
    c.eax = c.eax + R32(c.esp + 0x10u);  // 0058D935 add eax, [esp+0x10]
loc_0058D939:
    c.edx = R32(c.eax);  // 0058D939 mov edx, [eax]
    Push(c, c.edx);  // 0058D93B push edx
    CallAt(c, 0x0011DB20, 0x0058D941);  // 0058D93C call 0x0011DB20
    c.ebp = c.eax;  // 0058D941 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0058D943 add esp, 0x04
    if (c.ebp == 0) {  // 0058D948 jnz 0x0058D94F
        c.ebp = 0x922E94u;  // 0058D94A mov ebp, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 0058D94F push 0x890B89DE
    c.ecx = c.ebp;  // 0058D954 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0058D95B);  // 0058D956 call 0x0011DB70
    if (c.eax == 0) {  // 0058D95D jnz 0x0058D978
        c.eax = R32(0x922EC0u);  // 0058D95F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0058D964 push eax
        Push(c, 0x890B89DEu);  // 0058D965 push 0x890B89DE
        c.ecx = c.ebp;  // 0058D96A mov ecx, ebp
        W32(c.esp + 0x15Cu, c.eax);  // 0058D96C mov [esp+0x15C], eax
        CallAt(c, 0x0011EA10, 0x0058D978);  // 0058D973 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0058D978 mov eax, [eax]
    if (c.eax != 0x2u) {  // 0058D97D jz 0x0058DA15
        if (int32_t(c.eax) <= int32_t(0x2u)) goto loc_0058DB11;  // 0058D983 jle 0x0058DB11
        if (int32_t(c.eax) > int32_t(0x4u)) goto loc_0058DB11;  // 0058D98C jnle 0x0058DB11
        c.ecx = R32(0x921E54u);  // 0058D992 mov ecx, [0x00921E54]
        c.esi = c.esi + 0x18u;  // 0058D998 add esi, 0x18
        Push(c, c.esi);  // 0058D99B push esi
        c.ecx = c.ecx + 0x944u;  // 0058D99C add ecx, 0x944
        CallAt(c, 0x005B4D70, 0x0058D9A7);  // 0058D9A2 call 0x005B4D70
        c.ebp = R32(c.eax);  // 0058D9A7 mov ebp, [eax]
        if (c.ebp != 0) {  // 0058D9AB jz 0x0058D9BF
            Push(c, 0x0u);  // 0058D9AD push 0x00
            Push(c, c.ebp);  // 0058D9AF push ebp
            CallAt(c, R32(0x9224A4u), 0x0058D9B6);  // 0058D9B0 call [0x009224A4]
            Push(c, c.ebp);  // 0058D9B6 push ebp
            CallAt(c, 0x0011E780, 0x0058D9BC);  // 0058D9B7 call 0x0011E780
            c.esp = c.esp + 0xCu;  // 0058D9BC add esp, 0x0C
        }
        c.ecx = R32(0x921E54u);  // 0058D9BF mov ecx, [0x00921E54]
        Push(c, c.esi);  // 0058D9C5 push esi
        c.ecx = c.ecx + 0xD84u;  // 0058D9C6 add ecx, 0xD84
        CallAt(c, 0x0045CDB0, 0x0058D9D1);  // 0058D9CC call 0x0045CDB0
        c.ecx = R32(0x921E54u);  // 0058D9D1 mov ecx, [0x00921E54]
        Push(c, c.edi);  // 0058D9D7 push edi
        c.ecx = c.ecx + 0xDB4u;  // 0058D9D8 add ecx, 0xDB4
        c.esi = c.eax;  // 0058D9DE mov esi, eax
        CallAt(c, 0x0045CB70, 0x0058D9E5);  // 0058D9E0 call 0x0045CB70
        c.eax = R32(c.eax);  // 0058D9E5 mov eax, [eax]
        Push(c, c.ebp);  // 0058D9E7 push ebp
        Push(c, c.esi);  // 0058D9E8 push esi
        Push(c, c.eax);  // 0058D9E9 push eax
        CallAt(c, R32(0x922548u), 0x0058D9F0);  // 0058D9EA call [0x00922548]
        c.ecx = R32(0x921E54u);  // 0058D9F0 mov ecx, [0x00921E54]
        c.esp = c.esp + 0xCu;  // 0058D9F6 add esp, 0x0C
        Push(c, c.edi);  // 0058D9F9 push edi
        c.ecx = c.ecx + 0x944u;  // 0058D9FA add ecx, 0x944
        CallAt(c, 0x005B4D70, 0x0058DA05);  // 0058DA00 call 0x005B4D70
        c.eax = R32(c.eax);  // 0058DA05 mov eax, [eax]
        if (c.eax == 0) goto loc_0058DB11;  // 0058DA09 jz 0x0058DB11
        Push(c, c.eax);  // 0058DA0F push eax
        goto loc_0058DB08;  // 0058DA10 jmp 0x0058DB08
    }
    c.ebp = R32(0x921E54u);  // 0058DA15 mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0x94Cu);  // 0058DA1B mov eax, [ebp+0x94C]
    c.ebp = c.ebp + 0x944u;  // 0058DA21 add ebp, 0x944
    c.esi = c.esi + 0xDu;  // 0058DA27 add esi, 0x0D
    c.ebx = c.ebx + 0x34u;  // 0058DA2A add ebx, 0x34
    if (c.esi < c.eax) {  // 0058DA2F jnb 0x0058DA38
        c.eax = R32(c.ebp);  // 0058DA31 mov eax, [ebp]
        c.eax = c.eax + c.ebx;  // 0058DA34 add eax, ebx
        goto loc_0058DA4E;  // 0058DA36 jmp 0x0058DA4E
    }
    c.eax = c.esi + 0x4u;  // 0058DA38 lea eax, [esi+0x04]
    Push(c, c.eax);  // 0058DA3B push eax
    c.ecx = c.esi + 0x1u;  // 0058DA3C lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 0058DA3F push ecx
    c.ecx = c.ebp;  // 0058DA40 mov ecx, ebp
    CallAt(c, 0x005B4B20, 0x0058DA47);  // 0058DA42 call 0x005B4B20
    c.eax = R32(c.ebp);  // 0058DA47 mov eax, [ebp]
    c.ecx = c.ebx;  // 0058DA4A mov ecx, ebx
    c.eax = c.eax + c.ecx;  // 0058DA4C add eax, ecx
loc_0058DA4E:
    c.eax = R32(c.eax);  // 0058DA4E mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 0058DA52 mov [esp+0x14], eax
    if (ua != 0) {  // 0058DA56 jz 0x0058DA6C
        c.ebp = c.eax;  // 0058DA58 mov ebp, eax
        Push(c, 0x0u);  // 0058DA5A push 0x00
        Push(c, c.ebp);  // 0058DA5C push ebp
        CallAt(c, R32(0x9224A4u), 0x0058DA63);  // 0058DA5D call [0x009224A4]
        Push(c, c.ebp);  // 0058DA63 push ebp
        CallAt(c, 0x0011E780, 0x0058DA69);  // 0058DA64 call 0x0011E780
        c.esp = c.esp + 0xCu;  // 0058DA69 add esp, 0x0C
    }
    c.ebp = R32(0x921E54u);  // 0058DA6C mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0xD8Cu);  // 0058DA72 mov eax, [ebp+0xD8C]
    c.ebp = c.ebp + 0xD84u;  // 0058DA78 add ebp, 0xD84
    if (c.esi >= c.eax) {  // 0058DA80 jb 0x0058DA8F
        c.edx = c.esi + 0x4u;  // 0058DA82 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0058DA85 push edx
        c.esi = c.esi + 1u;  // 0058DA86 inc esi
        Push(c, c.esi);  // 0058DA87 push esi
        c.ecx = c.ebp;  // 0058DA88 mov ecx, ebp
        CallAt(c, 0x0045C2E0, 0x0058DA8F);  // 0058DA8A call 0x0045C2E0
    }
    c.esi = R32(c.ebp);  // 0058DA8F mov esi, [ebp]
    c.ebp = R32(0x921E54u);  // 0058DA92 mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0xDBCu);  // 0058DA98 mov eax, [ebp+0xDBC]
    c.ebp = c.ebp + 0xDB4u;  // 0058DA9E add ebp, 0xDB4
    c.esi = c.esi + c.ebx;  // 0058DAA4 add esi, ebx
    ua = c.edi; ub = c.eax;
    c.ebx = R32(c.esp + 0x10u);  // 0058DAA8 mov ebx, [esp+0x10]
    if (ua >= ub) {  // 0058DAAC jb 0x0058DABD
        c.eax = c.edi + 0x1u;  // 0058DAAE lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 0058DAB1 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0058DAB4 push ecx
        Push(c, c.eax);  // 0058DAB5 push eax
        c.ecx = c.ebp;  // 0058DAB6 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0058DABD);  // 0058DAB8 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0058DABD mov eax, [ebp]
    c.edx = R32(c.esp + 0x14u);  // 0058DAC0 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0058DAC4 push edx
    c.eax = c.eax + c.ebx;  // 0058DAC5 add eax, ebx
    c.eax = R32(c.eax);  // 0058DAC7 mov eax, [eax]
    Push(c, c.esi);  // 0058DAC9 push esi
    Push(c, c.eax);  // 0058DACA push eax
    CallAt(c, R32(0x922548u), 0x0058DAD1);  // 0058DACB call [0x00922548]
    c.esi = R32(0x921E54u);  // 0058DAD1 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x94Cu);  // 0058DAD7 mov eax, [esi+0x94C]
    c.ebp = R32(c.esp + 0x1Cu);  // 0058DADD mov ebp, [esp+0x1C]
    c.esi = c.esi + 0x944u;  // 0058DAE1 add esi, 0x944
    c.esp = c.esp + 0xCu;  // 0058DAE7 add esp, 0x0C
    if (c.edi >= c.eax) {  // 0058DAEC jb 0x0058DAFD
        c.eax = c.edi + 0x1u;  // 0058DAEE lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 0058DAF1 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0058DAF4 push ecx
        Push(c, c.eax);  // 0058DAF5 push eax
        c.ecx = c.esi;  // 0058DAF6 mov ecx, esi
        CallAt(c, 0x005B4B20, 0x0058DAFD);  // 0058DAF8 call 0x005B4B20
    }
    c.esi = R32(c.esi);  // 0058DAFD mov esi, [esi]
    c.esi = c.esi + c.ebp;  // 0058DAFF add esi, ebp
    c.esi = R32(c.esi);  // 0058DB01 mov esi, [esi]
    if (c.esi == 0) goto loc_0058DB11;  // 0058DB05 jz 0x0058DB11
    Push(c, c.esi);  // 0058DB07 push esi
loc_0058DB08:
    CallAt(c, R32(0x9224A8u), 0x0058DB0E);  // 0058DB08 call [0x009224A8]
    c.esp = c.esp + 0x4u;  // 0058DB0E add esp, 0x04
loc_0058DB11:
    c.esi = R32(c.esp + 0x10u);  // 0058DB11 mov esi, [esp+0x10]
    c.edi = c.edi + 1u;  // 0058DB15 inc edi
    c.esi = c.esi + 0x4u;  // 0058DB16 add esi, 0x04
    c.eax = 0u;  // 0058DB19 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0xBu)) ? 1u : 0u);  // 0058DB1E setl al
    W32(c.esp + 0x10u, c.esi);  // 0058DB21 mov [esp+0x10], esi
    if (c.eax != 0) goto loc_0058D900;  // 0058DB27 jnz 0x0058D900
    c.edx = R32(0x921E54u);  // 0058DB2D mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xD3Cu);  // 0058DB33 mov eax, [edx+0xD3C]
    Push(c, c.eax);  // 0058DB39 push eax
    CallAt(c, R32(0x922368u), 0x0058DB40);  // 0058DB3A call [0x00922368]
    c.eax = R32(0x921E54u);  // 0058DB40 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xDC4u);  // 0058DB45 mov ecx, [eax+0xDC4]
    c.edi = 0x1u;  // 0058DB4B mov edi, 0x01
    c.esp = c.esp + 0x4u;  // 0058DB50 add esp, 0x04
    if (c.ecx == c.edi) {  // 0058DB55 jnz 0x0058DB81
        c.esi = c.eax + 0x904u;  // 0058DB57 lea esi, [eax+0x904]
        c.eax = R32(c.esi + 0x8u);  // 0058DB5D mov eax, [esi+0x08]
        if (int32_t(c.eax) == 0) {  // 0058DB62 jnbe 0x0058DB6E
            Push(c, 0x4u);  // 0058DB64 push 0x04
            Push(c, c.edi);  // 0058DB66 push edi
            c.ecx = c.esi;  // 0058DB67 mov ecx, esi
            CallAt(c, 0x0045CAD0, 0x0058DB6E);  // 0058DB69 call 0x0045CAD0
        }
        c.esi = R32(c.esi);  // 0058DB6E mov esi, [esi]
        c.esi = R32(c.esi);  // 0058DB70 mov esi, [esi]
        Push(c, c.esi);  // 0058DB72 push esi
        CallAt(c, R32(0x922374u), 0x0058DB79);  // 0058DB73 call [0x00922374]
        c.eax = R32(0x921E54u);  // 0058DB79 mov eax, [0x00921E54]
        c.esp = c.esp + 0x4u;  // 0058DB7E add esp, 0x04
    }
    c.ecx = R32(c.eax + 0xB2Cu);  // 0058DB81 mov ecx, [eax+0xB2C]
    c.edx = 0u;  // 0058DB87 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0058DB8B setnle dl
    c.ecx = c.edx;  // 0058DB8E mov ecx, edx
    if (c.ecx == 0) goto loc_0058DBFF;  // 0058DB92 jz 0x0058DBFF
    c.esi = c.eax + 0x904u;  // 0058DB94 lea esi, [eax+0x904]
    if (R32(c.esi + 0x8u) <= c.edi) {  // 0058DB9D jnbe 0x0058DBAA
        Push(c, 0x5u);  // 0058DB9F push 0x05
        Push(c, 0x2u);  // 0058DBA1 push 0x02
        c.ecx = c.esi;  // 0058DBA3 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0058DBAA);  // 0058DBA5 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0058DBAA mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 0058DBAC add eax, 0x04
    c.eax = R32(c.eax);  // 0058DBAF mov eax, [eax]
    Push(c, c.eax);  // 0058DBB1 push eax
    CallAt(c, R32(0x922374u), 0x0058DBB8);  // 0058DBB2 call [0x00922374]
    c.eax = R32(0x921E54u);  // 0058DBB8 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xB2Cu);  // 0058DBBD mov ecx, [eax+0xB2C]
    c.edx = 0u;  // 0058DBC3 xor edx, edx
    c.esp = c.esp + 0x4u;  // 0058DBC5 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0058DBCA setnle dl
    c.ecx = c.edx;  // 0058DBCD mov ecx, edx
    if (c.ecx == 0) goto loc_0058DBFF;  // 0058DBD1 jz 0x0058DBFF
    c.esi = c.eax + 0x904u;  // 0058DBD3 lea esi, [eax+0x904]
    if (R32(c.esi + 0x8u) <= c.edi) {  // 0058DBDC jnbe 0x0058DBE9
        Push(c, 0x5u);  // 0058DBDE push 0x05
        Push(c, 0x2u);  // 0058DBE0 push 0x02
        c.ecx = c.esi;  // 0058DBE2 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0058DBE9);  // 0058DBE4 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0058DBE9 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 0058DBEB add eax, 0x04
    c.eax = R32(c.eax);  // 0058DBEE mov eax, [eax]
    Push(c, c.eax);  // 0058DBF0 push eax
    CallAt(c, R32(0x922374u), 0x0058DBF7);  // 0058DBF1 call [0x00922374]
    c.eax = R32(0x921E54u);  // 0058DBF7 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0058DBFC add esp, 0x04
loc_0058DBFF:
    c.eax = R32(c.eax + 0x98Cu);  // 0058DBFF mov eax, [eax+0x98C]
    Push(c, c.eax);  // 0058DC05 push eax
    CallAt(c, R32(0x922380u), 0x0058DC0C);  // 0058DC06 call [0x00922380]
    c.eax = R32(0x921E54u);  // 0058DC0C mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xBA8u);  // 0058DC11 mov ecx, [eax+0xBA8]
    c.esp = c.esp + 0x4u;  // 0058DC17 add esp, 0x04
    if (c.ecx == c.edi) {  // 0058DC1C jnz 0x0058DC2E
        c.eax = R32(c.eax + 0x98Cu);  // 0058DC1E mov eax, [eax+0x98C]
        Push(c, c.eax);  // 0058DC24 push eax
        CallAt(c, R32(0x92238Cu), 0x0058DC2B);  // 0058DC25 call [0x0092238C]
        c.esp = c.esp + 0x4u;  // 0058DC2B add esp, 0x04
    }
    c.eax = R32(0x921E68u);  // 0058DC2E mov eax, [0x00921E68]
    Push(c, 0x0u);  // 0058DC33 push 0x00
    Push(c, c.eax);  // 0058DC35 push eax
    CallAt(c, R32(0x922844u), 0x0058DC3C);  // 0058DC36 call [0x00922844]
    c.esp = c.esp + 0x4u;  // 0058DC3C add esp, 0x04
    c.eax = c.esp;  // 0058DC3F mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 0058DC41 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 0058DC44 push ecx
    c.ecx = R32(0x921E68u);  // 0058DC45 mov ecx, [0x00921E68]
    c.eax = c.esp;  // 0058DC4B mov eax, esp
    W32(c.eax, c.ecx);  // 0058DC4D mov [eax], ecx
    CallAt(c, 0x0056C7F0, 0x0058DC54);  // 0058DC4F call 0x0056C7F0
    c.esp = c.esp + 0x8u;  // 0058DC54 add esp, 0x08
    c.edi = Pop(c);  // 0058DC57 pop edi
    c.esi = Pop(c);  // 0058DC58 pop esi
    c.ebp = Pop(c);  // 0058DC59 pop ebp
    c.ebx = Pop(c);  // 0058DC5A pop ebx
    c.esp = c.esp + 0x150u;  // 0058DC5B add esp, 0x150
    return Ret(c);  // 0058DC61 ret
}

// BroLvl_liberator_Wait_5AAA80 (005AAA80): the texts ally, -=|* SPAWNING LITTLE FRIEND *|=-; calls Scr_Wait, ScriptString_FromText, BroLvl_liberator_SpawnConvoyPlanes, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_Assign, ScriptKeyTable_Find, KeyTable_Set, ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScrField_AE2893A2_IsDefined_LIBEATOR, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x9228A4, 0x922890; an SEH frame
void BroLvl_liberator_Wait_5AAA80(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005AAA80 push 0xFFFFFFFF
    Push(c, 0x34DB0Fu);  // 005AAA82 push 0x34DB0F
    c.eax = R32(c.fs_base);  // 005AAA87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005AAA8D push eax
    W32(c.fs_base, c.esp);  // 005AAA8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005AAA95 push ecx
    Push(c, c.ebx);  // 005AAA96 push ebx
    Push(c, c.ebp);  // 005AAA97 push ebp
    Push(c, c.esi);  // 005AAA98 push esi
    Push(c, c.edi);  // 005AAA99 push edi
    Push(c, 0x40A00000u);  // 005AAA9A push 0x40A00000
    W32(c.esp + 0x20u, 0x0u);  // 005AAA9F mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011E4F0, 0x005AAAAC);  // 005AAAA7 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005AAAAC mov esi, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005AAAB2 add esp, 0x04
    ua = c.esi;
    c.edi = 0x3u;  // 005AAAB7 mov edi, 0x03
    if (ua != 0) {  // 005AAABC jz 0x005AAAC3
        c.esi = c.esi + 0x4u;  // 005AAABE add esi, 0x04
        goto loc_005AAAC5;  // 005AAAC1 jmp 0x005AAAC5
    }
    c.esi = 0u;  // 005AAAC3 xor esi, esi
loc_005AAAC5:
    Push(c, c.ecx);  // 005AAAC5 push ecx
    c.ecx = c.esp;  // 005AAAC6 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005AAAC8 mov [esp+0x14], esp
    Push(c, 0x80821Cu);  // 005AAACC push 0x80821C
    CallAt(c, 0x0011EB50, 0x005AAAD6);  // 005AAAD1 call 0x0011EB50
    Push(c, c.ecx);  // 005AAAD6 push ecx
    c.eax = c.esp;  // 005AAAD7 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 005AAAD9 mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x30u);  // 005AAADC mov eax, [esp+0x30]
    W32(c.esp + 0x18u, c.esp);  // 005AAAE0 mov [esp+0x18], esp
    Push(c, c.eax);  // 005AAAE4 push eax
    Push(c, c.edi);  // 005AAAE5 push edi
    Push(c, c.ecx);  // 005AAAE6 push ecx
    c.ecx = R32(c.esi);  // 005AAAE7 mov ecx, [esi]
    c.eax = c.esp;  // 005AAAE9 mov eax, esp
    c.edx = c.esp + 0x3Cu;  // 005AAAEB lea edx, [esp+0x3C]
    W32(c.esp + 0x3Cu, c.esp);  // 005AAAEF mov [esp+0x3C], esp
    Push(c, c.edx);  // 005AAAF3 push edx
    W32(c.eax, c.ecx);  // 005AAAF4 mov [eax], ecx
    CallAt(c, 0x005A06C0, 0x005AAAFB);  // 005AAAF6 call 0x005A06C0
    c.edi = R32(c.esp + 0x40u);  // 005AAAFB mov edi, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 005AAAFF add esp, 0x18
    c.eax = c.esp + 0x2Cu;  // 005AAB02 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005AAB06 push eax
    Push(c, c.edi);  // 005AAB07 push edi
    CallAt(c, 0x0011DB20, 0x005AAB0D);  // 005AAB08 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005AAB0D add esp, 0x04
    if (c.eax == 0) {  // 005AAB12 jnz 0x005AAB19
        c.eax = 0x922E94u;  // 005AAB14 mov eax, 0x922E94
    }
    Push(c, 0x6229C1E2u);  // 005AAB19 push 0x6229C1E2
    c.ecx = c.eax;  // 005AAB1E mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005AAB25);  // 005AAB20 call 0x00458DA0
    c.ecx = c.eax;  // 005AAB25 mov ecx, eax
    CallAt(c, 0x0011D600, 0x005AAB2C);  // 005AAB27 call 0x0011D600
    Push(c, c.edi);  // 005AAB2C push edi
    CallAt(c, 0x0011DB20, 0x005AAB32);  // 005AAB2D call 0x0011DB20
    c.esi = c.eax;  // 005AAB32 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AAB34 add esp, 0x04
    if (c.esi == 0) {  // 005AAB39 jnz 0x005AAB40
        c.esi = 0x922E94u;  // 005AAB3B mov esi, 0x922E94
    }
    Push(c, 0xAE2893A2u);  // 005AAB40 push 0xAE2893A2
    c.ecx = c.esi;  // 005AAB45 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AAB4C);  // 005AAB47 call 0x0011DB70
    if (c.eax == 0) {  // 005AAB4E jnz 0x005AAB5D
        Push(c, c.eax);  // 005AAB50 push eax
        Push(c, 0xAE2893A2u);  // 005AAB51 push 0xAE2893A2
        c.ecx = c.esi;  // 005AAB56 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AAB5D);  // 005AAB58 call 0x0011EA10
    }
    c.ebp = R32(c.esp + 0x30u);  // 005AAB5D mov ebp, [esp+0x30]
    Push(c, c.ebp);  // 005AAB61 push ebp
    W32(c.eax, c.ebp);  // 005AAB62 mov [eax], ebp
    CallAt(c, 0x0011DB20, 0x005AAB69);  // 005AAB64 call 0x0011DB20
    c.esi = c.eax;  // 005AAB69 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AAB6B add esp, 0x04
    if (c.esi == 0) {  // 005AAB70 jnz 0x005AAB77
        c.esi = 0x922E94u;  // 005AAB72 mov esi, 0x922E94
    }
    Push(c, 0xC44u);  // 005AAB77 push 0xC44
    c.ecx = c.esi;  // 005AAB7C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AAB83);  // 005AAB7E call 0x0011DB70
    if (c.eax == 0) {  // 005AAB85 jnz 0x005AAB99
        c.eax = R32(0x922EC0u);  // 005AAB87 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AAB8C push eax
        Push(c, 0xC44u);  // 005AAB8D push 0xC44
        c.ecx = c.esi;  // 005AAB92 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AAB99);  // 005AAB94 call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 005AAB99 mov ebx, [eax]
    Push(c, c.edi);  // 005AAB9B push edi
    CallAt(c, 0x0011DB20, 0x005AABA1);  // 005AAB9C call 0x0011DB20
    c.esi = c.eax;  // 005AABA1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AABA3 add esp, 0x04
    if (c.esi == 0) {  // 005AABA8 jnz 0x005AABAF
        c.esi = 0x922E94u;  // 005AABAA mov esi, 0x922E94
    }
    Push(c, 0xC44u);  // 005AABAF push 0xC44
    c.ecx = c.esi;  // 005AABB4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AABBB);  // 005AABB6 call 0x0011DB70
    if (c.eax == 0) {  // 005AABBD jnz 0x005AABD1
        c.eax = R32(0x922EC0u);  // 005AABBF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AABC4 push eax
        Push(c, 0xC44u);  // 005AABC5 push 0xC44
        c.ecx = c.esi;  // 005AABCA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AABD1);  // 005AABCC call 0x0011EA10
    }
    Push(c, 0xCu);  // 005AABD1 push 0x0C
    W32(c.eax, c.ebx);  // 005AABD3 mov [eax], ebx
    CallAt(c, R32(0x922928u), 0x005AABDB);  // 005AABD5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AABDB add esp, 0x04
    if (c.eax != 0) {  // 005AABE0 jz 0x005AABF4
        W32(c.eax, 0x7F5BA0u);  // 005AABE2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57CC20u);  // 005AABE8 mov dword ptr [eax+0x04], 0x57CC20
        W32(c.eax + 0x8u, c.edi);  // 005AABEF mov [eax+0x08], edi
        goto loc_005AABF6;  // 005AABF2 jmp 0x005AABF6
    }
    c.eax = 0u;  // 005AABF4 xor eax, eax
loc_005AABF6:
    Push(c, 0x0u);  // 005AABF6 push 0x00
    Push(c, c.eax);  // 005AABF8 push eax
    Push(c, c.edi);  // 005AABF9 push edi
    Push(c, 0x0u);  // 005AABFA push 0x00
    Push(c, 0x0u);  // 005AABFC push 0x00
    Push(c, 0x0u);  // 005AABFE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AAC06);  // 005AAC00 call [0x0092216C]
    c.ecx = R32(0x921E54u);  // 005AAC06 mov ecx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xB68u)));  // 005AAC0C mov al, byte ptr [ecx+0xB68]
    c.esp = c.esp + 0x18u;  // 005AAC12 add esp, 0x18
    if ((c.eax & 0xFF) == 0) goto loc_005AAC8C;  // 005AAC17 jz 0x005AAC8C
    Push(c, 0x808290u);  // 005AAC19 push 0x808290
    CallAt(c, 0x005B45B0, 0x005AAC23);  // 005AAC1E call 0x005B45B0
    Push(c, 0xCu);  // 005AAC23 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AAC2B);  // 005AAC25 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005AAC2B add esp, 0x08
    if (c.eax != 0) {  // 005AAC30 jz 0x005AAC44
        W32(c.eax, 0x7F5BA0u);  // 005AAC32 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56E360u);  // 005AAC38 mov dword ptr [eax+0x04], 0x56E360
        W32(c.eax + 0x8u, c.edi);  // 005AAC3F mov [eax+0x08], edi
        goto loc_005AAC46;  // 005AAC42 jmp 0x005AAC46
    }
    c.eax = 0u;  // 005AAC44 xor eax, eax
loc_005AAC46:
    Push(c, 0x0u);  // 005AAC46 push 0x00
    Push(c, c.eax);  // 005AAC48 push eax
    Push(c, c.edi);  // 005AAC49 push edi
    Push(c, 0x0u);  // 005AAC4A push 0x00
    Push(c, 0x0u);  // 005AAC4C push 0x00
    Push(c, 0x0u);  // 005AAC4E push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AAC56);  // 005AAC50 call [0x0092216C]
    Push(c, 0xCu);  // 005AAC56 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AAC5E);  // 005AAC58 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005AAC5E add esp, 0x1C
    if (c.eax != 0) {  // 005AAC63 jz 0x005AAC77
        W32(c.eax, 0x7F5BA0u);  // 005AAC65 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56E2A0u);  // 005AAC6B mov dword ptr [eax+0x04], 0x56E2A0
        W32(c.eax + 0x8u, c.edi);  // 005AAC72 mov [eax+0x08], edi
        goto loc_005AAC79;  // 005AAC75 jmp 0x005AAC79
    }
    c.eax = 0u;  // 005AAC77 xor eax, eax
loc_005AAC79:
    Push(c, 0x0u);  // 005AAC79 push 0x00
    Push(c, c.eax);  // 005AAC7B push eax
    Push(c, c.edi);  // 005AAC7C push edi
    Push(c, 0x0u);  // 005AAC7D push 0x00
    Push(c, 0x0u);  // 005AAC7F push 0x00
    Push(c, 0x0u);  // 005AAC81 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AAC89);  // 005AAC83 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005AAC89 add esp, 0x18
loc_005AAC8C:
    Push(c, 0x10u);  // 005AAC8C push 0x10
    CallAt(c, R32(0x922928u), 0x005AAC94);  // 005AAC8E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AAC94 add esp, 0x04
    if (c.eax != 0) {  // 005AAC99 jz 0x005AACB0
        W32(c.eax, 0x7F4A28u);  // 005AAC9B mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5833E0u);  // 005AACA1 mov dword ptr [eax+0x04], 0x5833E0
        W32(c.eax + 0x8u, c.edi);  // 005AACA8 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 005AACAB mov [eax+0x0C], ebp
        goto loc_005AACB2;  // 005AACAE jmp 0x005AACB2
    }
    c.eax = 0u;  // 005AACB0 xor eax, eax
loc_005AACB2:
    Push(c, 0x0u);  // 005AACB2 push 0x00
    Push(c, c.eax);  // 005AACB4 push eax
    Push(c, c.edi);  // 005AACB5 push edi
    Push(c, 0x0u);  // 005AACB6 push 0x00
    Push(c, 0x0u);  // 005AACB8 push 0x00
    Push(c, 0x0u);  // 005AACBA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AACC2);  // 005AACBC call [0x0092216C]
    Push(c, 0x40A00000u);  // 005AACC2 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005AACCC);  // 005AACC7 call 0x0011E4F0
    c.edx = R32(0x921E54u);  // 005AACCC mov edx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x858u)));  // 005AACD2 mov al, byte ptr [edx+0x858]
    c.esp = c.esp + 0x1Cu;  // 005AACD8 add esp, 0x1C
    if ((c.eax & 0xFF) != 0) goto loc_005AAD35;  // 005AACDD jnz 0x005AAD35
    c.esi = R32(0x921E68u);  // 005AACDF mov esi, [0x00921E68]
    Push(c, 0x14u);  // 005AACE5 push 0x14
    CallAt(c, R32(0x922928u), 0x005AACED);  // 005AACE7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AACED add esp, 0x04
    if (c.eax != 0) {  // 005AACF2 jz 0x005AAD14
        W32(c.eax, 0x7FFB9Cu);  // 005AACF4 mov dword ptr [eax], 0x7FFB9C
        W32(c.eax + 0x4u, 0x597C00u);  // 005AACFA mov dword ptr [eax+0x04], 0x597C00
        W32(c.eax + 0x8u, c.esi);  // 005AAD01 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x6u);  // 005AAD04 mov dword ptr [eax+0x0C], 0x06
        W32(c.eax + 0x10u, 0x7u);  // 005AAD0B mov dword ptr [eax+0x10], 0x07
        goto loc_005AAD16;  // 005AAD12 jmp 0x005AAD16
    }
    c.eax = 0u;  // 005AAD14 xor eax, eax
loc_005AAD16:
    Push(c, 0x0u);  // 005AAD16 push 0x00
    Push(c, c.eax);  // 005AAD18 push eax
    Push(c, c.esi);  // 005AAD19 push esi
    Push(c, 0x0u);  // 005AAD1A push 0x00
    Push(c, 0x0u);  // 005AAD1C push 0x00
    Push(c, 0x0u);  // 005AAD1E push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AAD26);  // 005AAD20 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005AAD26 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005AAD2B add esp, 0x18
    W8(c.eax + 0x858u, uint8_t(0x1u));  // 005AAD2E mov byte ptr [eax+0x858], 0x01
loc_005AAD35:
    Push(c, c.ecx);  // 005AAD35 push ecx
    c.eax = c.esp;  // 005AAD36 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005AAD38 mov [esp+0x2C], esp
    c.esi = c.esp + 0x2Cu;  // 005AAD3C lea esi, [esp+0x2C]
    W32(c.eax, c.edi);  // 005AAD40 mov [eax], edi
    CallAt(c, 0x0056B520, 0x005AAD47);  // 005AAD42 call 0x0056B520
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005AAD47 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005AAD49 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 005AAD4E jz 0x005AADA8
        Push(c, c.edi);  // 005AAD50 push edi
        CallAt(c, 0x0011DB20, 0x005AAD56);  // 005AAD51 call 0x0011DB20
        c.esi = c.eax;  // 005AAD56 mov esi, eax
        c.esp = c.esp + 0x4u;  // 005AAD58 add esp, 0x04
        if (c.esi == 0) {  // 005AAD5D jnz 0x005AAD64
            c.esi = 0x922E94u;  // 005AAD5F mov esi, 0x922E94
        }
        Push(c, 0xAE2893A2u);  // 005AAD64 push 0xAE2893A2
        c.ecx = c.esi;  // 005AAD69 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x005AAD70);  // 005AAD6B call 0x0011DB70
        if (c.eax == 0) {  // 005AAD72 jnz 0x005AAD81
            Push(c, c.eax);  // 005AAD74 push eax
            Push(c, 0xAE2893A2u);  // 005AAD75 push 0xAE2893A2
            c.ecx = c.esi;  // 005AAD7A mov ecx, esi
            CallAt(c, 0x0011EA10, 0x005AAD81);  // 005AAD7C call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 005AAD81 mov eax, [eax]
        Push(c, c.eax);  // 005AAD83 push eax
        CallAt(c, R32(0x9228A4u), 0x005AAD8A);  // 005AAD84 call [0x009228A4]
        { uint32_t ea = (uint32_t)(0x7E5A64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005AAD8A fmul [0x007E5A64]
        Push(c, 0x447A0000u);  // 005AAD90 push 0x447A0000
        FstpF(c, c.esp + 0x30u);  // 005AAD95 fstp [esp+0x30]
        c.ecx = R32(c.esp + 0x30u);  // 005AAD99 mov ecx, [esp+0x30]
        Push(c, c.ecx);  // 005AAD9D push ecx
        Push(c, c.edi);  // 005AAD9E push edi
        CallAt(c, R32(0x922890u), 0x005AADA5);  // 005AAD9F call [0x00922890]
        c.esp = c.esp + 0x10u;  // 005AADA5 add esp, 0x10
    }
    c.ecx = c.esp + 0x2Cu;  // 005AADA8 lea ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005AADAC mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005AADB9);  // 005AADB4 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 005AADB9 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 005AADBD pop edi
    c.esi = Pop(c);  // 005AADBE pop esi
    c.ebp = Pop(c);  // 005AADBF pop ebp
    W32(c.fs_base, c.ecx);  // 005AADC0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005AADC7 pop ebx
    c.esp = c.esp + 0x10u;  // 005AADC8 add esp, 0x10
    return Ret(c);  // 005AADCB ret
}

// BroLvl_liberator_WaitLoop_5AB1A0 (005AB1A0): a piece of FUN_005aaa80 (+0x720); the texts enemy, Spawned buzz_6_, friend; calls Scr_Wait, ScriptString_FromText, DynArray_ReserveIntNeg1_PROLOGUE, BroLvl_liberator_SpawnConvoyPlanes, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_liberator_PrintAndSendMessage, Scr_StartThread_ent_str_f_f_LIBEATOR, ScriptString_Release; the script interface's 0x922188, 0x922588, 0x922928, 0x92216C, 0x92222C, 0x9221B4, 0x922230; a loop; an SEH frame
void BroLvl_liberator_WaitLoop_5AB1A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005AB1A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005AB1A6 push 0xFFFFFFFF
    Push(c, 0x34DB43u);  // 005AB1A8 push 0x34DB43
    Push(c, c.eax);  // 005AB1AD push eax
    c.eax = R32(0x921E54u);  // 005AB1AE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 005AB1B3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005AB1BA sub esp, 0x18
    ua = c.eax;
    Push(c, c.ebx);  // 005AB1BF push ebx
    Push(c, c.ebp);  // 005AB1C0 push ebp
    Push(c, c.esi);  // 005AB1C1 push esi
    Push(c, c.edi);  // 005AB1C2 push edi
    if (ua != 0) {  // 005AB1C3 jz 0x005AB1CA
        c.eax = c.eax + 0x4u;  // 005AB1C5 add eax, 0x04
        goto loc_005AB1CC;  // 005AB1C8 jmp 0x005AB1CC
    }
    c.eax = 0u;  // 005AB1CA xor eax, eax
loc_005AB1CC:
    c.eax = R32(c.eax);  // 005AB1CC mov eax, [eax]
    Push(c, 0x4A16EA34u);  // 005AB1CE push 0x4A16EA34
    Push(c, c.eax);  // 005AB1D3 push eax
    CallAt(c, R32(0x922188u), 0x005AB1DA);  // 005AB1D4 call [0x00922188]
    c.eax = R32(0x921E54u);  // 005AB1DA mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xD7Cu);  // 005AB1DF mov eax, [eax+0xD7C]
    Push(c, c.eax);  // 005AB1E5 push eax
    CallAt(c, R32(0x922588u), 0x005AB1EC);  // 005AB1E6 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 005AB1EC mov ecx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 005AB1F2 add esp, 0x0C
    if (c.eax != c.ecx) goto loc_005AB254;  // 005AB1F7 jnz 0x005AB254
    c.eax = R32(0x921E54u);  // 005AB1F9 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8F8u)));  // 005AB1FE mov cl, byte ptr [eax+0x8F8]
    if ((c.ecx & 0xFF) != 0) goto loc_005AB254;  // 005AB206 jnz 0x005AB254
    c.esi = R32(c.eax + 0x4u);  // 005AB208 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 005AB20B push 0x0C
    CallAt(c, R32(0x922928u), 0x005AB213);  // 005AB20D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AB213 add esp, 0x04
    if (c.eax != 0) {  // 005AB218 jz 0x005AB22C
        W32(c.eax, 0x7F5BA0u);  // 005AB21A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5AADD0u);  // 005AB220 mov dword ptr [eax+0x04], 0x5AADD0
        W32(c.eax + 0x8u, c.esi);  // 005AB227 mov [eax+0x08], esi
        goto loc_005AB22E;  // 005AB22A jmp 0x005AB22E
    }
    c.eax = 0u;  // 005AB22C xor eax, eax
loc_005AB22E:
    Push(c, 0x0u);  // 005AB22E push 0x00
    Push(c, c.eax);  // 005AB230 push eax
    Push(c, c.esi);  // 005AB231 push esi
    Push(c, 0x0u);  // 005AB232 push 0x00
    Push(c, 0x0u);  // 005AB234 push 0x00
    Push(c, 0x0u);  // 005AB236 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AB23E);  // 005AB238 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005AB23E add esp, 0x18
    c.ecx = R32(c.esp + 0x28u);  // 005AB241 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 005AB245 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 005AB24C pop edi
    c.esi = Pop(c);  // 005AB24D pop esi
    c.ebp = Pop(c);  // 005AB24E pop ebp
    c.ebx = Pop(c);  // 005AB24F pop ebx
    c.esp = c.esp + 0x24u;  // 005AB250 add esp, 0x24
    return Ret(c);  // 005AB253 ret
loc_005AB254:
    Push(c, 0x3u);  // 005AB254 push 0x03
    CallAt(c, R32(0x92222Cu), 0x005AB25C);  // 005AB256 call [0x0092222C]
    c.eax = c.eax + 0x3u;  // 005AB25C add eax, 0x03
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005AB25F cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 005AB263 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x005AB26D);  // 005AB268 call 0x0011E4F0
    Push(c, 0x3u);  // 005AB26D push 0x03
    CallAt(c, R32(0x92222Cu), 0x005AB275);  // 005AB26F call [0x0092222C]
    c.eax = c.eax + 0x2u;  // 005AB275 add eax, 0x02
    c.ecx = 0u;  // 005AB278 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 005AB27A add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005AB27F setnle cl
    if (c.ecx == 0) goto loc_005AB568;  // 005AB284 jz 0x005AB568
    W32(c.esp + 0x18u, c.eax);  // 005AB28A mov [esp+0x18], eax
    c.edi = c.edi;  // 005AB28E mov edi, edi
loc_005AB290:
    Push(c, 0x6u);  // 005AB290 push 0x06
    CallAt(c, R32(0x92222Cu), 0x005AB298);  // 005AB292 call [0x0092222C]
    c.ebx = c.eax;  // 005AB298 mov ebx, eax
    c.eax = R32(0x921E54u);  // 005AB29A mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005AB29F add esp, 0x04
    c.ebx = c.ebx + 1u;  // 005AB2A2 inc ebx
    c.ebp = 0u;  // 005AB2A3 xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x1Cu, c.ebx);  // 005AB2A7 mov [esp+0x1C], ebx
    if (ua != ub) {  // 005AB2AB jz 0x005AB2B2
        c.edi = c.eax + 0x4u;  // 005AB2AD lea edi, [eax+0x04]
        goto loc_005AB2B4;  // 005AB2B0 jmp 0x005AB2B4
    }
    c.edi = 0u;  // 005AB2B2 xor edi, edi
loc_005AB2B4:
    Push(c, c.ecx);  // 005AB2B4 push ecx
    c.ecx = c.esp;  // 005AB2B5 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005AB2B7 mov [esp+0x14], esp
    Push(c, 0x82DCBCu);  // 005AB2BB push 0x82DCBC
    CallAt(c, 0x0011EB50, 0x005AB2C5);  // 005AB2C0 call 0x0011EB50
    Push(c, c.ecx);  // 005AB2C5 push ecx
    c.eax = c.esp;  // 005AB2C6 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 005AB2C8 mov byte ptr [eax], 0x00
    c.esi = R32(0x921E54u);  // 005AB2CB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x988u);  // 005AB2D1 mov eax, [esi+0x988]
    c.esi = c.esi + 0x980u;  // 005AB2D7 add esi, 0x980
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x38u, c.ebp);  // 005AB2DF mov [esp+0x38], ebp
    W32(c.esp + 0x2Cu, c.esp);  // 005AB2E3 mov [esp+0x2C], esp
    if (ua >= ub) {  // 005AB2E7 jb 0x005AB2F8
        c.ecx = c.ebx + 0x4u;  // 005AB2E9 lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 005AB2EC push ecx
        c.edx = c.ebx + 0x1u;  // 005AB2ED lea edx, [ebx+0x01]
        Push(c, c.edx);  // 005AB2F0 push edx
        c.ecx = c.esi;  // 005AB2F1 mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x005AB2F8);  // 005AB2F3 call 0x0045C4A0
    }
    c.eax = R32(c.esi);  // 005AB2F8 mov eax, [esi]
    c.ecx = c.ebx * 4;  // 005AB2FA lea ecx, [ebx*4]
    c.eax = c.eax + c.ecx;  // 005AB301 add eax, ecx
    c.eax = R32(c.eax);  // 005AB303 mov eax, [eax]
    Push(c, c.eax);  // 005AB305 push eax
    Push(c, c.ecx);  // 005AB306 push ecx
    c.eax = c.esp;  // 005AB307 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005AB309 mov [esp+0x34], esp
    Push(c, c.ecx);  // 005AB30D push ecx
    W32(c.eax, 0x1u);  // 005AB30E mov dword ptr [eax], 0x01
    W32(c.esp + 0x24u, c.ecx);  // 005AB314 mov [esp+0x24], ecx
    c.ecx = R32(c.edi);  // 005AB318 mov ecx, [edi]
    c.eax = c.esp;  // 005AB31A mov eax, esp
    c.edx = c.esp + 0x28u;  // 005AB31C lea edx, [esp+0x28]
    W32(c.esp + 0x38u, c.esp);  // 005AB320 mov [esp+0x38], esp
    Push(c, c.edx);  // 005AB324 push edx
    W32(c.eax, c.ecx);  // 005AB325 mov [eax], ecx
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 005AB327 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x005A06C0, 0x005AB334);  // 005AB32F call 0x005A06C0
    c.edi = R32(c.esp + 0x2Cu);  // 005AB334 mov edi, [esp+0x2C]
    Push(c, c.edi);  // 005AB338 push edi
    CallAt(c, 0x0011DB20, 0x005AB33E);  // 005AB339 call 0x0011DB20
    c.esi = c.eax;  // 005AB33E mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 005AB340 add esp, 0x1C
    if (c.esi == c.ebp) {  // 005AB345 jnz 0x005AB34C
        c.esi = 0x922E94u;  // 005AB347 mov esi, 0x922E94
    }
    Push(c, 0xC44u);  // 005AB34C push 0xC44
    c.ecx = c.esi;  // 005AB351 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AB358);  // 005AB353 call 0x0011DB70
    if (c.eax == c.ebp) {  // 005AB35A jnz 0x005AB36E
        c.eax = R32(0x922EC0u);  // 005AB35C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AB361 push eax
        Push(c, 0xC44u);  // 005AB362 push 0xC44
        c.ecx = c.esi;  // 005AB367 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AB36E);  // 005AB369 call 0x0011EA10
    }
    W32(c.eax, 0x6u);  // 005AB36E mov dword ptr [eax], 0x06
    c.eax = R32(0x921E54u);  // 005AB374 mov eax, [0x00921E54]
    if (c.eax != c.ebp) {  // 005AB37B jz 0x005AB380
        c.ebp = c.eax + 0x4u;  // 005AB37D lea ebp, [eax+0x04]
    }
    Push(c, c.edi);  // 005AB380 push edi
    CallAt(c, 0x0011DB20, 0x005AB386);  // 005AB381 call 0x0011DB20
    c.esi = c.eax;  // 005AB386 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005AB388 add esp, 0x04
    if (c.esi == 0) {  // 005AB38D jnz 0x005AB394
        c.esi = 0x922E94u;  // 005AB38F mov esi, 0x922E94
    }
    Push(c, 0xC44u);  // 005AB394 push 0xC44
    c.ecx = c.esi;  // 005AB399 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005AB3A0);  // 005AB39B call 0x0011DB70
    if (c.eax == 0) {  // 005AB3A2 jnz 0x005AB3B6
        c.eax = R32(0x922EC0u);  // 005AB3A4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005AB3A9 push eax
        Push(c, 0xC44u);  // 005AB3AA push 0xC44
        c.ecx = c.esi;  // 005AB3AF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005AB3B6);  // 005AB3B1 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 005AB3B6 mov eax, [eax]
    c.ecx = R32(c.ebp);  // 005AB3B8 mov ecx, [ebp]
    Push(c, c.eax);  // 005AB3BB push eax
    Push(c, 0x4F7B2CCu);  // 005AB3BC push 0x4F7B2CC
    Push(c, c.ecx);  // 005AB3C1 push ecx
    CallAt(c, R32(0x9221B4u), 0x005AB3C8);  // 005AB3C2 call [0x009221B4]
    Push(c, 0xCu);  // 005AB3C8 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AB3D0);  // 005AB3CA call [0x00922928]
    c.esp = c.esp + 0x10u;  // 005AB3D0 add esp, 0x10
    if (c.eax != 0) {  // 005AB3D5 jz 0x005AB3E9
        W32(c.eax, 0x7F5BA0u);  // 005AB3D7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57CED0u);  // 005AB3DD mov dword ptr [eax+0x04], 0x57CED0
        W32(c.eax + 0x8u, c.edi);  // 005AB3E4 mov [eax+0x08], edi
        goto loc_005AB3EB;  // 005AB3E7 jmp 0x005AB3EB
    }
    c.eax = 0u;  // 005AB3E9 xor eax, eax
loc_005AB3EB:
    Push(c, 0x0u);  // 005AB3EB push 0x00
    Push(c, c.eax);  // 005AB3ED push eax
    Push(c, c.edi);  // 005AB3EE push edi
    Push(c, 0x0u);  // 005AB3EF push 0x00
    Push(c, 0x0u);  // 005AB3F1 push 0x00
    Push(c, 0x0u);  // 005AB3F3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AB3FB);  // 005AB3F5 call [0x0092216C]
    Push(c, 0xCu);  // 005AB3FB push 0x0C
    CallAt(c, R32(0x922928u), 0x005AB403);  // 005AB3FD call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005AB403 add esp, 0x1C
    if (c.eax != 0) {  // 005AB408 jz 0x005AB41C
        W32(c.eax, 0x7F5BA0u);  // 005AB40A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x588C90u);  // 005AB410 mov dword ptr [eax+0x04], 0x588C90
        W32(c.eax + 0x8u, c.edi);  // 005AB417 mov [eax+0x08], edi
        goto loc_005AB41E;  // 005AB41A jmp 0x005AB41E
    }
    c.eax = 0u;  // 005AB41C xor eax, eax
loc_005AB41E:
    Push(c, 0x0u);  // 005AB41E push 0x00
    Push(c, c.eax);  // 005AB420 push eax
    Push(c, c.edi);  // 005AB421 push edi
    Push(c, 0x0u);  // 005AB422 push 0x00
    Push(c, 0x0u);  // 005AB424 push 0x00
    Push(c, 0x0u);  // 005AB426 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AB42E);  // 005AB428 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005AB42E mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 005AB433 mov cl, byte ptr [eax+0xB68]
    c.esp = c.esp + 0x18u;  // 005AB439 add esp, 0x18
    if ((c.ecx & 0xFF) == 0) goto loc_005AB485;  // 005AB43E jz 0x005AB485
    c.ecx = c.esp + 0x1Cu;  // 005AB440 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005AB444 push ecx
    Push(c, 0x8082ECu);  // 005AB445 push 0x8082EC
    CallAt(c, 0x005B47B0, 0x005AB44F);  // 005AB44A call 0x005B47B0
    Push(c, 0xCu);  // 005AB44F push 0x0C
    CallAt(c, R32(0x922928u), 0x005AB457);  // 005AB451 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005AB457 add esp, 0x0C
    if (c.eax != 0) {  // 005AB45C jz 0x005AB470
        W32(c.eax, 0x7F5BA0u);  // 005AB45E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x569B80u);  // 005AB464 mov dword ptr [eax+0x04], 0x569B80
        W32(c.eax + 0x8u, c.edi);  // 005AB46B mov [eax+0x08], edi
        goto loc_005AB472;  // 005AB46E jmp 0x005AB472
    }
    c.eax = 0u;  // 005AB470 xor eax, eax
loc_005AB472:
    Push(c, 0x0u);  // 005AB472 push 0x00
    Push(c, c.eax);  // 005AB474 push eax
    Push(c, c.edi);  // 005AB475 push edi
    Push(c, 0x0u);  // 005AB476 push 0x00
    Push(c, 0x0u);  // 005AB478 push 0x00
    Push(c, 0x0u);  // 005AB47A push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AB482);  // 005AB47C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005AB482 add esp, 0x18
loc_005AB485:
    Push(c, 0x40E00000u);  // 005AB485 push 0x40E00000
    CallAt(c, R32(0x922230u), 0x005AB490);  // 005AB48A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x7BD0C8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005AB490 fadd [0x007BD0C8]
    FstpF(c, c.esp);  // 005AB496 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005AB49E);  // 005AB499 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005AB49E mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x900u);  // 005AB4A3 mov ecx, [eax+0x900]
    c.edx = 0u;  // 005AB4A9 xor edx, edx
    c.esp = c.esp + 0x4u;  // 005AB4AB add esp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005AB4B0 setnle dl
    c.ecx = c.edx;  // 005AB4B3 mov ecx, edx
    if (c.ecx == 0) goto loc_005AB55E;  // 005AB4B7 jz 0x005AB55E
    c.ecx = R32(c.eax + 0xAACu);  // 005AB4BD mov ecx, [eax+0xAAC]
    c.edx = 0u;  // 005AB4C3 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(0xAu)) ? 1u : 0u);  // 005AB4C8 setl dl
    c.ecx = c.edx;  // 005AB4CB mov ecx, edx
    if (c.ecx == 0) goto loc_005AB55E;  // 005AB4CF jz 0x005AB55E
    Push(c, 0x8082D0u);  // 005AB4D5 push 0x8082D0
    c.ecx = c.esp + 0x24u;  // 005AB4DA lea ecx, [esp+0x24]
    c.edi = c.eax + 0x4u;  // 005AB4DE lea edi, [eax+0x04]
    CallAt(c, 0x0011EB50, 0x005AB4E6);  // 005AB4E1 call 0x0011EB50
    c.ebp = c.eax;  // 005AB4E6 mov ebp, eax
    c.esi = R32(0x921E54u);  // 005AB4E8 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x97Cu);  // 005AB4EE mov eax, [esi+0x97C]
    c.esi = c.esi + 0x974u;  // 005AB4F4 add esi, 0x974
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x30u, 0x1u);  // 005AB4FC mov dword ptr [esp+0x30], 0x01
    if (ua >= ub) {  // 005AB504 jb 0x005AB513
        c.eax = c.ebx + 0x4u;  // 005AB506 lea eax, [ebx+0x04]
        Push(c, c.eax);  // 005AB509 push eax
        c.ebx = c.ebx + 1u;  // 005AB50A inc ebx
        Push(c, c.ebx);  // 005AB50B push ebx
        c.ecx = c.esi;  // 005AB50C mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x005AB513);  // 005AB50E call 0x0045C4A0
    }
    c.eax = R32(c.esi);  // 005AB513 mov eax, [esi]
    c.ecx = R32(c.esp + 0x10u);  // 005AB515 mov ecx, [esp+0x10]
    c.edx = R32(c.edi);  // 005AB519 mov edx, [edi]
    c.eax = c.eax + c.ecx;  // 005AB51B add eax, ecx
    c.ecx = c.esp + 0x14u;  // 005AB51D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005AB521 push ecx
    Push(c, c.ebp);  // 005AB522 push ebp
    Push(c, c.eax);  // 005AB523 push eax
    Push(c, c.ecx);  // 005AB524 push ecx
    c.eax = c.esp;  // 005AB525 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005AB527 mov [esp+0x34], esp
    Push(c, 0x5AAA80u);  // 005AB52B push 0x5AAA80
    Push(c, 0x0u);  // 005AB530 push 0x00
    Push(c, 0x0u);  // 005AB532 push 0x00
    Push(c, 0x0u);  // 005AB534 push 0x00
    Push(c, 0x0u);  // 005AB536 push 0x00
    W32(c.eax, c.edx);  // 005AB538 mov [eax], edx
    CallAt(c, 0x005B4690, 0x005AB53F);  // 005AB53A call 0x005B4690
    c.esp = c.esp + 0x24u;  // 005AB53F add esp, 0x24
    c.ecx = c.esp + 0x20u;  // 005AB542 lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 005AB546 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005AB553);  // 005AB54E call 0x0011D640
    c.eax = R32(0x921E54u);  // 005AB553 mov eax, [0x00921E54]
    W32(c.eax + 0xAACu, R32(c.eax + 0xAACu) + 1u);  // 005AB558 inc [eax+0xAAC]
loc_005AB55E:
    W32(c.esp + 0x18u, R32(c.esp + 0x18u) - 1u);  // 005AB55E dec [esp+0x18]
    if (R32(c.esp + 0x18u) != 0) goto loc_005AB290;  // 005AB562 jnz 0x005AB290
loc_005AB568:
    c.ecx = R32(c.esp + 0x28u);  // 005AB568 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005AB56C pop edi
    c.esi = Pop(c);  // 005AB56D pop esi
    c.ebp = Pop(c);  // 005AB56E pop ebp
    W32(c.fs_base, c.ecx);  // 005AB56F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005AB576 pop ebx
    c.esp = c.esp + 0x24u;  // 005AB577 add esp, 0x24
    return Ret(c);  // 005AB57A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0056CEA0) { decomp::BroLvl_liberator_ShipsSailOff_WaitFramesLoop_56CEA0(ctx); }
DECOMP_FUNC(0056D290) { decomp::BroLvl_liberator_ShipsSailOff_WaitTillLoop_56D290(ctx); }
DECOMP_FUNC(00572030) { decomp::BroLvl_liberator_WaitTill_572030(ctx); }
DECOMP_FUNC(00575770) { decomp::BroLvl_liberator_Scr_StartThread_ent_LIBEATOR_WaitFramesLoop_575770(ctx); }
DECOMP_FUNC(00579DD0) { decomp::BroLvl_liberator_InitBombTargets_WaitLoop_579DD0(ctx); }
DECOMP_FUNC(0058D8F7) { decomp::BroLvl_liberator_WaitOnObjectLoop_58D8F7(ctx); }
DECOMP_FUNC(005AAA80) { decomp::BroLvl_liberator_Wait_5AAA80(ctx); }
DECOMP_FUNC(005AB1A0) { decomp::BroLvl_liberator_WaitLoop_5AB1A0(ctx); }
