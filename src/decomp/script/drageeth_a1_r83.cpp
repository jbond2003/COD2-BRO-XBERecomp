// script / DRAGEETH mission section, agent 1 round 83: drageeth level script functions (one per code shape; the functions of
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

// BroLvl_drageeth_Wait_79CF00 (0079CF00): a piece of FUN_0079cd80 (+0x180); the texts script_model, v_p47, dragons_teeth_vehicle, ARPL_P47_Crash, script_origin, artillery_generic, flak_generic, p47_fire_trail, p47_crash, plane_explode_ground_a, p47_bridgefire, bridge_underfire; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTillArgs, Scr_Wait, ScriptString_Copy, Mission_StartThread13D650; the script interface's 0x9221A4, 0x9222F4, 0x922548, 0x922560, 0x9225F0, 0x922BA0, 0x922B20, 0x9224C0, 0x9221DC, 0x9222F0, 0x922928, 0x92216C, 0x922444, 0x922268, 0x922BA4, 0x9221F4, 0x922540; an SEH frame
void BroLvl_drageeth_Wait_79CF00(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 0079CF00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0079CF06 push 0xFFFFFFFF
    Push(c, 0x36AAEAu);  // 0079CF08 push 0x36AAEA
    Push(c, c.eax);  // 0079CF0D push eax
    c.eax = R32(0x9220D8u);  // 0079CF0E mov eax, [0x009220D8]
    W32(c.fs_base, c.esp);  // 0079CF13 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0079CF1A sub esp, 0x3C
    ua = c.eax;
    Push(c, c.ebx);  // 0079CF1F push ebx
    Push(c, c.ebp);  // 0079CF20 push ebp
    Push(c, c.esi);  // 0079CF21 push esi
    Push(c, c.edi);  // 0079CF22 push edi
    c.edi = R32(0x8CC9C4u);  // 0079CF23 mov edi, [0x008CC9C4]
    if (ua != 0) {  // 0079CF29 jz 0x0079CF30
        c.eax = c.eax + 0x4u;  // 0079CF2B add eax, 0x04
        goto loc_0079CF32;  // 0079CF2E jmp 0x0079CF32
    }
    c.eax = 0u;  // 0079CF30 xor eax, eax
loc_0079CF32:
    c.eax = R32(c.eax);  // 0079CF32 mov eax, [eax]
    Push(c, 0xD92E4532u);  // 0079CF34 push 0xD92E4532
    Push(c, c.eax);  // 0079CF39 push eax
    CallAt(c, R32(0x9221A4u), 0x0079CF40);  // 0079CF3A call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0079CF40 add esp, 0x08
    Push(c, 0x83AB98u);  // 0079CF43 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0079CF48 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079CF51);  // 0079CF4C call 0x0011EB50
    LoadSS(c, 0, R32(0x823074u));  // 0079CF51 movss xmm0, dword ptr [0x00823074]
    Push(c, 0x0u);  // 0079CF59 push 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0079CF5B movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x823070u));  // 0079CF61 movss xmm0, dword ptr [0x00823070]
    Push(c, 0x2u);  // 0079CF69 push 0x02
    c.eax = c.esp + 0x24u;  // 0079CF6B lea eax, [esp+0x24]
    Push(c, c.eax);  // 0079CF6F push eax
    c.ecx = c.esp + 0x1Cu;  // 0079CF70 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0079CF74 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x82306Cu));  // 0079CF7A movss xmm0, dword ptr [0x0082306C]
    Push(c, c.ecx);  // 0079CF82 push ecx
    W32(c.esp + 0x64u, 0x0u);  // 0079CF83 mov dword ptr [esp+0x64], 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0079CF8B movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F4u), 0x0079CF97);  // 0079CF91 call [0x009222F4]
    c.edx = R32(0x9220D8u);  // 0079CF97 mov edx, [0x009220D8]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0079CF9D or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0079CFA0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0079CFA3 lea ecx, [esp+0x10]
    W32(c.edx + 0x8A8u, c.eax);  // 0079CFA7 mov [edx+0x8A8], eax
    W32(c.esp + 0x54u, c.esi);  // 0079CFAD mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079CFB6);  // 0079CFB1 call 0x0011D640
    Push(c, 0x7F82ACu);  // 0079CFB6 push 0x7F82AC
    c.ecx = c.esp + 0x14u;  // 0079CFBB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079CFC4);  // 0079CFBF call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079CFC4 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x8A8u);  // 0079CFC9 mov eax, [eax+0x8A8]
    Push(c, 0x0u);  // 0079CFCF push 0x00
    c.ecx = c.esp + 0x14u;  // 0079CFD1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0079CFD5 push ecx
    Push(c, c.eax);  // 0079CFD6 push eax
    W32(c.esp + 0x60u, 0x1u);  // 0079CFD7 mov dword ptr [esp+0x60], 0x01
    CallAt(c, R32(0x922548u), 0x0079CFE5);  // 0079CFDF call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0079CFE5 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0079CFE8 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0079CFEC mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079CFF5);  // 0079CFF0 call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079CFF5 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8A8u);  // 0079CFFB mov eax, [edx+0x8A8]
    Push(c, 0x1u);  // 0079D001 push 0x01
    Push(c, c.eax);  // 0079D003 push eax
    CallAt(c, R32(0x922560u), 0x0079D00A);  // 0079D004 call [0x00922560]
    c.esp = c.esp + 0x8u;  // 0079D00A add esp, 0x08
    Push(c, 0x8221CCu);  // 0079D00D push 0x8221CC
    c.ecx = c.esp + 0x14u;  // 0079D012 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079D01B);  // 0079D016 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079D01B mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x8A8u);  // 0079D020 mov eax, [eax+0x8A8]
    c.ecx = c.esp + 0x10u;  // 0079D026 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0079D02A push ecx
    Push(c, c.eax);  // 0079D02B push eax
    W32(c.esp + 0x5Cu, 0x2u);  // 0079D02C mov dword ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9225F0u), 0x0079D03A);  // 0079D034 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0079D03A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0079D03D lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0079D041 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D04A);  // 0079D045 call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079D04A mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8A8u);  // 0079D050 mov eax, [edx+0x8A8]
    Push(c, c.eax);  // 0079D056 push eax
    c.ecx = c.esp + 0x38u;  // 0079D057 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0079D05B push ecx
    CallAt(c, R32(0x922BA0u), 0x0079D062);  // 0079D05C call [0x00922BA0]
    c.edx = R32(c.eax);  // 0079D062 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 0079D064 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0079D068 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0079D06B mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 0079D06F mov edx, [eax+0x08]
    c.eax = R32(0x9220D8u);  // 0079D072 mov eax, [0x009220D8]
    W32(c.esp + 0x2Cu, c.edx);  // 0079D077 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x8A8u);  // 0079D07B mov ecx, [eax+0x8A8]
    Push(c, c.ecx);  // 0079D081 push ecx
    c.edx = c.esp + 0x4Cu;  // 0079D082 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0079D086 push edx
    CallAt(c, R32(0x922B20u), 0x0079D08D);  // 0079D087 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0079D08D mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0079D08F mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0079D093 mov edx, [eax+0x04]
    c.ecx = R32(0x9220D8u);  // 0079D096 mov ecx, [0x009220D8]
    W32(c.esp + 0x3Cu, c.edx);  // 0079D09C mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0079D0A0 mov eax, [eax+0x08]
    Push(c, c.edi);  // 0079D0A3 push edi
    W32(c.esp + 0x44u, c.eax);  // 0079D0A4 mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0x8A8u);  // 0079D0A8 mov eax, [ecx+0x8A8]
    c.edx = c.esp + 0x30u;  // 0079D0AE lea edx, [esp+0x30]
    Push(c, c.edx);  // 0079D0B2 push edx
    c.ecx = c.esp + 0x40u;  // 0079D0B3 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0079D0B7 push ecx
    Push(c, 0x6B413551u);  // 0079D0B8 push 0x6B413551
    Push(c, c.eax);  // 0079D0BD push eax
    CallAt(c, R32(0x9224C0u), 0x0079D0C4);  // 0079D0BE call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0079D0C4 add esp, 0x24
    Push(c, 0x82305Cu);  // 0079D0C7 push 0x82305C
    c.ecx = c.esp + 0x14u;  // 0079D0CC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079D0D5);  // 0079D0D0 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079D0D5 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8A8u);  // 0079D0DB mov eax, [edx+0x8A8]
    Push(c, 0x0u);  // 0079D0E1 push 0x00
    Push(c, 0x0u);  // 0079D0E3 push 0x00
    Push(c, 0x0u);  // 0079D0E5 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0079D0E7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0079D0EB push ecx
    Push(c, c.eax);  // 0079D0EC push eax
    W32(c.esp + 0x68u, 0x3u);  // 0079D0ED mov dword ptr [esp+0x68], 0x03
    CallAt(c, R32(0x9221DCu), 0x0079D0FB);  // 0079D0F5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079D0FB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079D0FE lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0079D102 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D10B);  // 0079D106 call 0x0011D640
    Push(c, c.ecx);  // 0079D10B push ecx
    c.eax = c.esp;  // 0079D10C mov eax, esp
    W32(c.eax, 0x0u);  // 0079D10E mov dword ptr [eax], 0x00
    W32(c.esp + 0x1Cu, c.esp);  // 0079D114 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0079D118 push ecx
    c.eax = c.esp;  // 0079D119 mov eax, esp
    W32(c.eax, 0x0u);  // 0079D11B mov dword ptr [eax], 0x00
    c.edx = R32(0x9220D8u);  // 0079D121 mov edx, [0x009220D8]
    W32(c.esp + 0x20u, c.esp);  // 0079D127 mov [esp+0x20], esp
    c.eax = 0x14F7EBE9u;  // 0079D12B mov eax, 0x14F7EBE9
    Push(c, c.eax);  // 0079D130 push eax
    c.ecx = 0x6B413551u;  // 0079D131 mov ecx, 0x6B413551
    Push(c, c.ecx);  // 0079D136 push ecx
    Push(c, c.ecx);  // 0079D137 push ecx
    c.ecx = R32(c.edx + 0x8A8u);  // 0079D138 mov ecx, [edx+0x8A8]
    c.eax = c.esp;  // 0079D13E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0079D140 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0079D144 mov [eax], ecx
    CallAt(c, 0x0011E650, 0x0079D14B);  // 0079D146 call 0x0011E650
    c.esp = c.esp + 0x14u;  // 0079D14B add esp, 0x14
    Push(c, 0x83AB88u);  // 0079D14E push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0079D153 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079D15C);  // 0079D157 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079D15C mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8A8u);  // 0079D162 mov eax, [edx+0x8A8]
    Push(c, c.eax);  // 0079D168 push eax
    c.ecx = c.esp + 0x44u;  // 0079D169 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0079D16D push ecx
    W32(c.esp + 0x5Cu, 0x4u);  // 0079D16E mov dword ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x922B20u), 0x0079D17C);  // 0079D176 call [0x00922B20]
    c.edx = R32(c.eax);  // 0079D17C mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0079D17E mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0079D182 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0079D185 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0079D189 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0079D18C push 0x00
    c.eax = c.esp + 0x34u;  // 0079D18E lea eax, [esp+0x34]
    Push(c, c.eax);  // 0079D192 push eax
    c.ecx = c.esp + 0x20u;  // 0079D193 lea ecx, [esp+0x20]
    W32(c.esp + 0x40u, c.edx);  // 0079D197 mov [esp+0x40], edx
    Push(c, c.ecx);  // 0079D19B push ecx
    CallAt(c, R32(0x9222F0u), 0x0079D1A2);  // 0079D19C call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0079D1A2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079D1A5 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0079D1A9 mov ebp, eax
    W32(c.esp + 0x54u, c.esi);  // 0079D1AB mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D1B4);  // 0079D1AF call 0x0011D640
    Push(c, 0x7F50F0u);  // 0079D1B4 push 0x7F50F0
    c.ecx = c.esp + 0x14u;  // 0079D1B9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079D1C2);  // 0079D1BD call 0x0011EB50
    Push(c, 0x0u);  // 0079D1C2 push 0x00
    Push(c, 0x0u);  // 0079D1C4 push 0x00
    Push(c, 0x0u);  // 0079D1C6 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0079D1C8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0079D1CC push edx
    Push(c, c.ebp);  // 0079D1CD push ebp
    W32(c.esp + 0x68u, 0x5u);  // 0079D1CE mov dword ptr [esp+0x68], 0x05
    CallAt(c, R32(0x9221DCu), 0x0079D1DC);  // 0079D1D6 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079D1DC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079D1DF lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0079D1E3 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D1EC);  // 0079D1E7 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079D1EC mov eax, [0x009220D8]
    if (c.eax != 0) {  // 0079D1F3 jz 0x0079D1FA
        c.eax = c.eax + 0x4u;  // 0079D1F5 add eax, 0x04
        goto loc_0079D1FC;  // 0079D1F8 jmp 0x0079D1FC
    }
    c.eax = 0u;  // 0079D1FA xor eax, eax
loc_0079D1FC:
    c.edi = R32(c.eax);  // 0079D1FC mov edi, [eax]
    Push(c, 0xCu);  // 0079D1FE push 0x0C
    CallAt(c, R32(0x922928u), 0x0079D206);  // 0079D200 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079D206 add esp, 0x04
    if (c.eax != 0) {  // 0079D20B jz 0x0079D21F
        W32(c.eax, 0x7F5BA0u);  // 0079D20D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79AED0u);  // 0079D213 mov dword ptr [eax+0x04], 0x79AED0
        W32(c.eax + 0x8u, c.edi);  // 0079D21A mov [eax+0x08], edi
        goto loc_0079D221;  // 0079D21D jmp 0x0079D221
    }
    c.eax = 0u;  // 0079D21F xor eax, eax
loc_0079D221:
    Push(c, 0x0u);  // 0079D221 push 0x00
    Push(c, c.eax);  // 0079D223 push eax
    Push(c, c.edi);  // 0079D224 push edi
    Push(c, 0x0u);  // 0079D225 push 0x00
    Push(c, 0x0u);  // 0079D227 push 0x00
    Push(c, 0x0u);  // 0079D229 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079D231);  // 0079D22B call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0079D231 add esp, 0x14
    c.eax = c.esp;  // 0079D234 mov eax, esp
    W32(c.eax, 0x0u);  // 0079D236 mov dword ptr [eax], 0x00
    W32(c.esp + 0x1Cu, c.esp);  // 0079D23C mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0079D240 push ecx
    c.eax = c.esp;  // 0079D241 mov eax, esp
    W32(c.eax, 0x0u);  // 0079D243 mov dword ptr [eax], 0x00
    W32(c.esp + 0x20u, c.esp);  // 0079D249 mov [esp+0x20], esp
    c.eax = 0x3A7B66ABu;  // 0079D24D mov eax, 0x3A7B66AB
    Push(c, c.eax);  // 0079D252 push eax
    c.ecx = 0x6B413551u;  // 0079D253 mov ecx, 0x6B413551
    Push(c, c.ecx);  // 0079D258 push ecx
    Push(c, c.ecx);  // 0079D259 push ecx
    c.ecx = R32(0x9220D8u);  // 0079D25A mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x8A8u);  // 0079D260 mov edx, [ecx+0x8A8]
    c.eax = c.esp;  // 0079D266 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0079D268 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0079D26C mov [eax], edx
    CallAt(c, 0x0011E650, 0x0079D273);  // 0079D26E call 0x0011E650
    c.esp = c.esp + 0x14u;  // 0079D273 add esp, 0x14
    Push(c, 0x83AB88u);  // 0079D276 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0079D27B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079D284);  // 0079D27F call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079D284 mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x8A8u);  // 0079D289 mov ecx, [eax+0x8A8]
    Push(c, c.ecx);  // 0079D28F push ecx
    c.edx = c.esp + 0x44u;  // 0079D290 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0079D294 push edx
    W32(c.esp + 0x5Cu, 0x6u);  // 0079D295 mov dword ptr [esp+0x5C], 0x06
    CallAt(c, R32(0x922B20u), 0x0079D2A3);  // 0079D29D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0079D2A3 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0079D2A5 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0079D2A9 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0079D2AC mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0079D2B0 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0079D2B3 push 0x00
    c.ecx = c.esp + 0x34u;  // 0079D2B5 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0079D2B9 push ecx
    c.edx = c.esp + 0x20u;  // 0079D2BA lea edx, [esp+0x20]
    Push(c, c.edx);  // 0079D2BE push edx
    W32(c.esp + 0x44u, c.eax);  // 0079D2BF mov [esp+0x44], eax
    CallAt(c, R32(0x9222F0u), 0x0079D2C9);  // 0079D2C3 call [0x009222F0]
    c.edi = c.eax;  // 0079D2C9 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0079D2CB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079D2CE lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.edi);  // 0079D2D2 mov [esp+0x18], edi
    W32(c.esp + 0x54u, c.esi);  // 0079D2D6 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D2DF);  // 0079D2DA call 0x0011D640
    Push(c, 0x80A530u);  // 0079D2DF push 0x80A530
    c.ecx = c.esp + 0x14u;  // 0079D2E4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079D2ED);  // 0079D2E8 call 0x0011EB50
    Push(c, 0x0u);  // 0079D2ED push 0x00
    Push(c, 0x0u);  // 0079D2EF push 0x00
    Push(c, 0x0u);  // 0079D2F1 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0079D2F3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0079D2F7 push eax
    Push(c, c.edi);  // 0079D2F8 push edi
    W32(c.esp + 0x68u, 0x7u);  // 0079D2F9 mov dword ptr [esp+0x68], 0x07
    CallAt(c, R32(0x9221DCu), 0x0079D307);  // 0079D301 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079D307 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079D30A lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0079D30E mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D317);  // 0079D312 call 0x0011D640
    Push(c, 0x3F000000u);  // 0079D317 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0079D321);  // 0079D31C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0079D321 add esp, 0x04
    Push(c, 0x82304Cu);  // 0079D324 push 0x82304C
    c.ecx = c.esp + 0x14u;  // 0079D329 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079D332);  // 0079D32D call 0x0011EB50
    c.ecx = R32(0x9220D8u);  // 0079D332 mov ecx, [0x009220D8]
    W32(c.esp + 0x54u, 0x8u);  // 0079D338 mov dword ptr [esp+0x54], 0x08
    c.eax = R32(c.ecx + 0x8A8u);  // 0079D340 mov eax, [ecx+0x8A8]
    Push(c, 0x0u);  // 0079D346 push 0x00
    Push(c, 0x0u);  // 0079D348 push 0x00
    Push(c, 0x0u);  // 0079D34A push 0x00
    c.edx = c.esp + 0x1Cu;  // 0079D34C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0079D350 push edx
    Push(c, c.eax);  // 0079D351 push eax
    CallAt(c, R32(0x9221DCu), 0x0079D358);  // 0079D352 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079D358 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079D35B lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0079D35F mov ebx, eax
    W32(c.esp + 0x54u, c.esi);  // 0079D361 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D36A);  // 0079D365 call 0x0011D640
    Push(c, c.ecx);  // 0079D36A push ecx
    c.eax = c.esp;  // 0079D36B mov eax, esp
    W32(c.eax, 0x0u);  // 0079D36D mov dword ptr [eax], 0x00
    W32(c.esp + 0x14u, c.esp);  // 0079D373 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0079D377 push ecx
    c.eax = c.esp;  // 0079D378 mov eax, esp
    W32(c.eax, 0x0u);  // 0079D37A mov dword ptr [eax], 0x00
    W32(c.esp + 0x18u, c.esp);  // 0079D380 mov [esp+0x18], esp
    c.eax = 0xBD135264u;  // 0079D384 mov eax, 0xBD135264
    Push(c, c.eax);  // 0079D389 push eax
    c.ecx = 0x6B413551u;  // 0079D38A mov ecx, 0x6B413551
    Push(c, c.ecx);  // 0079D38F push ecx
    Push(c, c.ecx);  // 0079D390 push ecx
    c.ecx = R32(0x9220D8u);  // 0079D391 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x8A8u);  // 0079D397 mov edx, [ecx+0x8A8]
    c.eax = c.esp;  // 0079D39D mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0079D39F mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0079D3A3 mov [eax], edx
    CallAt(c, 0x0011E650, 0x0079D3AA);  // 0079D3A5 call 0x0011E650
    c.eax = R32(0x9220D8u);  // 0079D3AA mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0079D3AF add esp, 0x14
    if (c.eax != 0) {  // 0079D3B4 jz 0x0079D3BB
        c.eax = c.eax + 0x4u;  // 0079D3B6 add eax, 0x04
        goto loc_0079D3BD;  // 0079D3B9 jmp 0x0079D3BD
    }
    c.eax = 0u;  // 0079D3BB xor eax, eax
loc_0079D3BD:
    c.eax = R32(c.eax);  // 0079D3BD mov eax, [eax]
    Push(c, 0x290F02Au);  // 0079D3BF push 0x290F02A
    Push(c, c.eax);  // 0079D3C4 push eax
    CallAt(c, R32(0x9221A4u), 0x0079D3CB);  // 0079D3C5 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 0079D3CB push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0079D3D5);  // 0079D3D0 call 0x0011E4F0
    c.eax = R32(0x9220ECu);  // 0079D3D5 mov eax, [0x009220EC]
    Push(c, c.eax);  // 0079D3DA push eax
    c.ecx = c.esp + 0x50u;  // 0079D3DB lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0079D3DF push ecx
    CallAt(c, R32(0x922B20u), 0x0079D3E6);  // 0079D3E0 call [0x00922B20]
    c.edx = R32(c.eax);  // 0079D3E6 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0079D3E8 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0079D3EC mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0079D3EF mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 0079D3F3 mov edx, [eax+0x08]
    Push(c, 0x44BB8000u);  // 0079D3F6 push 0x44BB8000
    c.eax = c.esp + 0x40u;  // 0079D3FB lea eax, [esp+0x40]
    Push(c, c.eax);  // 0079D3FF push eax
    Push(c, 0x40200000u);  // 0079D400 push 0x40200000
    Push(c, 0x3ECCCCCDu);  // 0079D405 push 0x3ECCCCCD
    W32(c.esp + 0x54u, c.edx);  // 0079D40A mov [esp+0x54], edx
    CallAt(c, R32(0x922444u), 0x0079D414);  // 0079D40E call [0x00922444]
    c.ecx = R32(0x9220ECu);  // 0079D414 mov ecx, [0x009220EC]
    Push(c, c.ecx);  // 0079D41A push ecx
    c.edx = c.esp + 0x68u;  // 0079D41B lea edx, [esp+0x68]
    Push(c, c.edx);  // 0079D41F push edx
    CallAt(c, R32(0x922B20u), 0x0079D426);  // 0079D420 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0079D426 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 0079D428 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 0079D42C mov edx, [eax+0x04]
    c.ecx = R32(0x9220D8u);  // 0079D42F mov ecx, [0x009220D8]
    W32(c.esp + 0x58u, c.edx);  // 0079D435 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 0079D439 mov eax, [eax+0x08]
    W32(c.esp + 0x5Cu, c.eax);  // 0079D43C mov [esp+0x5C], eax
    c.edx = R32(c.ecx + 0x8A8u);  // 0079D440 mov edx, [ecx+0x8A8]
    Push(c, c.edx);  // 0079D446 push edx
    c.eax = c.esp + 0x64u;  // 0079D447 lea eax, [esp+0x64]
    Push(c, c.eax);  // 0079D44B push eax
    CallAt(c, R32(0x922B20u), 0x0079D452);  // 0079D44C call [0x00922B20]
    c.ecx = R32(c.eax);  // 0079D452 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 0079D454 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 0079D458 mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 0079D45B mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 0079D45F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x5Cu;  // 0079D462 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0079D466 push ecx
    c.edx = c.esp + 0x54u;  // 0079D467 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0079D46B push edx
    W32(c.esp + 0x60u, c.eax);  // 0079D46C mov [esp+0x60], eax
    CallAt(c, R32(0x922268u), 0x0079D476);  // 0079D470 call [0x00922268]
    x87_push(c, double(F(0x83EDB0u)));  // 0079D476 fld [0x0083EDB0]
    c.esp = c.esp + 0x3Cu;  // 0079D47C add esp, 0x3C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0079D47F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0079D481 fstp st0
    if (da > db) {  // 0079D483 jbe 0x0079D48C
        c.eax = 0x1u;  // 0079D485 mov eax, 0x01
        goto loc_0079D48E;  // 0079D48A jmp 0x0079D48E
    }
    c.eax = 0u;  // 0079D48C xor eax, eax
loc_0079D48E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0079D48E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0079D499 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0079D49D jnp 0x0079D508
        Push(c, c.ecx);  // 0079D49F push ecx
        c.ecx = c.esp;  // 0079D4A0 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0079D4A2 mov [esp+0x14], esp
        Push(c, 0x922E90u);  // 0079D4A6 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x0079D4B0);  // 0079D4AB call 0x0011D5E0
        Push(c, c.ecx);  // 0079D4B0 push ecx
        c.eax = c.esp;  // 0079D4B1 mov eax, esp
        W32(c.eax, 0x0u);  // 0079D4B3 mov dword ptr [eax], 0x00
        W32(c.esp + 0x18u, c.esp);  // 0079D4B9 mov [esp+0x18], esp
        Push(c, c.ecx);  // 0079D4BD push ecx
        c.eax = c.esp;  // 0079D4BE mov eax, esp
        W32(c.eax, 0x0u);  // 0079D4C0 mov dword ptr [eax], 0x00
        W32(c.esp + 0x1Cu, c.esp);  // 0079D4C6 mov [esp+0x1C], esp
        Push(c, c.ecx);  // 0079D4CA push ecx
        c.eax = c.esp;  // 0079D4CB mov eax, esp
        W32(c.eax, 0x1u);  // 0079D4CD mov dword ptr [eax], 0x01
        W32(c.esp + 0x20u, c.esp);  // 0079D4D3 mov [esp+0x20], esp
        Push(c, c.ecx);  // 0079D4D7 push ecx
        c.eax = c.esp;  // 0079D4D8 mov eax, esp
        W32(c.eax, 0x1u);  // 0079D4DA mov dword ptr [eax], 0x01
        W32(c.esp + 0x24u, c.esp);  // 0079D4E0 mov [esp+0x24], esp
        Push(c, c.ecx);  // 0079D4E4 push ecx
        c.eax = c.esp;  // 0079D4E5 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0079D4E7 mov [esp+0x28], esp
        Push(c, c.ecx);  // 0079D4EB push ecx
        W32(c.eax, 0x5u);  // 0079D4EC mov dword ptr [eax], 0x05
        c.ecx = R32(0x9220ECu);  // 0079D4F2 mov ecx, [0x009220EC]
        c.eax = c.esp;  // 0079D4F8 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0079D4FA mov [esp+0x2C], esp
        W32(c.eax, c.ecx);  // 0079D4FE mov [eax], ecx
        CallAt(c, 0x00145000, 0x0079D505);  // 0079D500 call 0x00145000
        c.esp = c.esp + 0x1Cu;  // 0079D505 add esp, 0x1C
    }
    Push(c, 0x83AB88u);  // 0079D508 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0079D50D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079D516);  // 0079D511 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079D516 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8A8u);  // 0079D51C mov eax, [edx+0x8A8]
    Push(c, c.eax);  // 0079D522 push eax
    c.ecx = c.esp + 0x44u;  // 0079D523 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0079D527 push ecx
    W32(c.esp + 0x5Cu, 0x9u);  // 0079D528 mov dword ptr [esp+0x5C], 0x09
    CallAt(c, R32(0x922B20u), 0x0079D536);  // 0079D530 call [0x00922B20]
    c.edx = R32(c.eax);  // 0079D536 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0079D538 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0079D53C mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0079D53F mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0079D543 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0079D546 push 0x00
    c.eax = c.esp + 0x34u;  // 0079D548 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0079D54C push eax
    c.ecx = c.esp + 0x20u;  // 0079D54D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0079D551 push ecx
    W32(c.esp + 0x44u, c.edx);  // 0079D552 mov [esp+0x44], edx
    CallAt(c, R32(0x9222F0u), 0x0079D55C);  // 0079D556 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0079D55C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079D55F lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0079D563 mov edi, eax
    W32(c.esp + 0x54u, c.esi);  // 0079D565 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D56E);  // 0079D569 call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079D56E mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8A8u);  // 0079D574 mov eax, [edx+0x8A8]
    Push(c, c.eax);  // 0079D57A push eax
    c.ecx = c.esp + 0x44u;  // 0079D57B lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0079D57F push ecx
    CallAt(c, R32(0x922BA0u), 0x0079D586);  // 0079D580 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0079D586 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0079D588 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0079D58B mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 0079D58F mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 0079D592 movss xmm2, dword ptr [esp+0x24]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x83EFC8u);  // 0079D598 subss xmm2, [0x0083EFC8]
    Push(c, c.ecx);  // 0079D5A0 push ecx
    W32(c.esp + 0x2Cu, c.ecx);  // 0079D5A1 mov [esp+0x2C], ecx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0079D5A5 movss xmm1, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 0079D5AB mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0079D5AF movss xmm0, dword ptr [esp+0x30]
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0079D5B5 movss [esp+0x28], xmm2
    c.ecx = R32(c.esp + 0x28u);  // 0079D5BB mov ecx, [esp+0x28]
    c.eax = c.esp;  // 0079D5BF mov eax, esp
    W32(c.eax, c.ecx);  // 0079D5C1 mov [eax], ecx
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0079D5C3 movss [esp+0x2C], xmm1
    c.edx = R32(c.esp + 0x2Cu);  // 0079D5C9 mov edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0079D5CD movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 0079D5D3 mov ecx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 0079D5D7 mov [eax+0x04], edx
    Push(c, c.edi);  // 0079D5DA push edi
    W32(c.eax + 0x8u, c.ecx);  // 0079D5DB mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x0079D5E4);  // 0079D5DE call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0079D5E4 add esp, 0x10
    Push(c, 0x7F50F0u);  // 0079D5E7 push 0x7F50F0
    c.ecx = c.esp + 0x14u;  // 0079D5EC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079D5F5);  // 0079D5F0 call 0x0011EB50
    Push(c, 0x0u);  // 0079D5F5 push 0x00
    Push(c, 0x0u);  // 0079D5F7 push 0x00
    Push(c, 0x0u);  // 0079D5F9 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0079D5FB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0079D5FF push edx
    Push(c, c.edi);  // 0079D600 push edi
    W32(c.esp + 0x68u, 0xAu);  // 0079D601 mov dword ptr [esp+0x68], 0x0A
    CallAt(c, R32(0x9221DCu), 0x0079D60F);  // 0079D609 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079D60F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079D612 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0079D616 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D61F);  // 0079D61A call 0x0011D640
    Push(c, 0x823040u);  // 0079D61F push 0x823040
    c.ecx = c.esp + 0x14u;  // 0079D624 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079D62D);  // 0079D628 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079D62D mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x8A8u);  // 0079D632 mov eax, [eax+0x8A8]
    W32(c.esp + 0x54u, 0xBu);  // 0079D638 mov dword ptr [esp+0x54], 0x0B
    Push(c, 0x0u);  // 0079D640 push 0x00
    Push(c, 0x0u);  // 0079D642 push 0x00
    Push(c, 0x0u);  // 0079D644 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0079D646 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0079D64A push ecx
    Push(c, c.eax);  // 0079D64B push eax
    CallAt(c, R32(0x9221DCu), 0x0079D652);  // 0079D64C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079D652 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079D655 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0079D659 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D662);  // 0079D65D call 0x0011D640
    Push(c, c.ebx);  // 0079D662 push ebx
    CallAt(c, R32(0x9221F4u), 0x0079D669);  // 0079D663 call [0x009221F4]
    c.eax = c.esp;  // 0079D669 mov eax, esp
    W32(c.eax, 0x0u);  // 0079D66B mov dword ptr [eax], 0x00
    W32(c.esp + 0x14u, c.esp);  // 0079D671 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0079D675 push ecx
    c.eax = c.esp;  // 0079D676 mov eax, esp
    W32(c.eax, 0x0u);  // 0079D678 mov dword ptr [eax], 0x00
    c.edx = R32(0x9220D8u);  // 0079D67E mov edx, [0x009220D8]
    W32(c.esp + 0x18u, c.esp);  // 0079D684 mov [esp+0x18], esp
    c.eax = 0x14F582FCu;  // 0079D688 mov eax, 0x14F582FC
    Push(c, c.eax);  // 0079D68D push eax
    c.ecx = 0x6B413551u;  // 0079D68E mov ecx, 0x6B413551
    Push(c, c.ecx);  // 0079D693 push ecx
    Push(c, c.ecx);  // 0079D694 push ecx
    c.ecx = R32(c.edx + 0x8A8u);  // 0079D695 mov ecx, [edx+0x8A8]
    c.eax = c.esp;  // 0079D69B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0079D69D mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0079D6A1 mov [eax], ecx
    CallAt(c, 0x0011E650, 0x0079D6A8);  // 0079D6A3 call 0x0011E650
    c.esp = c.esp + 0x14u;  // 0079D6A8 add esp, 0x14
    Push(c, 0x7F5DF4u);  // 0079D6AB push 0x7F5DF4
    c.ecx = c.esp + 0x14u;  // 0079D6B0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079D6B9);  // 0079D6B4 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079D6B9 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8A8u);  // 0079D6BF mov eax, [edx+0x8A8]
    Push(c, 0x0u);  // 0079D6C5 push 0x00
    Push(c, 0x0u);  // 0079D6C7 push 0x00
    Push(c, 0x0u);  // 0079D6C9 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0079D6CB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0079D6CF push ecx
    Push(c, c.eax);  // 0079D6D0 push eax
    W32(c.esp + 0x68u, 0xCu);  // 0079D6D1 mov dword ptr [esp+0x68], 0x0C
    CallAt(c, R32(0x9221DCu), 0x0079D6DF);  // 0079D6D9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079D6DF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079D6E2 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0079D6E6 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D6EF);  // 0079D6EA call 0x0011D640
    c.edx = R32(0x9220ECu);  // 0079D6EF mov edx, [0x009220EC]
    Push(c, c.edx);  // 0079D6F5 push edx
    c.eax = c.esp + 0x44u;  // 0079D6F6 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0079D6FA push eax
    CallAt(c, R32(0x922B20u), 0x0079D701);  // 0079D6FB call [0x00922B20]
    c.ecx = R32(c.eax);  // 0079D701 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0079D703 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0079D707 mov edx, [eax+0x04]
    Push(c, 0x44BB8000u);  // 0079D70A push 0x44BB8000
    c.ecx = c.esp + 0x34u;  // 0079D70F lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0079D713 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0079D714 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0079D718 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 0079D71B push 0x40000000
    Push(c, 0x3E99999Au);  // 0079D720 push 0x3E99999A
    W32(c.esp + 0x48u, c.eax);  // 0079D725 mov [esp+0x48], eax
    CallAt(c, R32(0x922444u), 0x0079D72F);  // 0079D729 call [0x00922444]
    c.edx = R32(0x9220D8u);  // 0079D72F mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8A8u);  // 0079D735 mov eax, [edx+0x8A8]
    Push(c, c.eax);  // 0079D73B push eax
    CallAt(c, R32(0x922540u), 0x0079D742);  // 0079D73C call [0x00922540]
    c.esp = c.esp + 0x1Cu;  // 0079D742 add esp, 0x1C
    Push(c, 0x83AB98u);  // 0079D745 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0079D74A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079D753);  // 0079D74E call 0x0011EB50
    LoadSS(c, 0, R32(0x82303Cu));  // 0079D753 movss xmm0, dword ptr [0x0082303C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0079D75B movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x823038u));  // 0079D761 movss xmm0, dword ptr [0x00823038]
    W32(c.esp + 0x54u, 0xDu);  // 0079D769 mov dword ptr [esp+0x54], 0x0D
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0079D771 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x823034u));  // 0079D777 movss xmm0, dword ptr [0x00823034]
    Push(c, 0x0u);  // 0079D77F push 0x00
    Push(c, 0x2u);  // 0079D781 push 0x02
    c.eax = c.esp + 0x30u;  // 0079D783 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0079D787 push eax
    c.ecx = c.esp + 0x1Cu;  // 0079D788 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0079D78C push ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0079D78D movss [esp+0x40], xmm0
    CallAt(c, R32(0x9222F4u), 0x0079D799);  // 0079D793 call [0x009222F4]
    c.edx = R32(0x9220D8u);  // 0079D799 mov edx, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 0079D79F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0079D7A2 lea ecx, [esp+0x10]
    W32(c.edx + 0x8A8u, c.eax);  // 0079D7A6 mov [edx+0x8A8], eax
    W32(c.esp + 0x54u, c.esi);  // 0079D7AC mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D7B5);  // 0079D7B0 call 0x0011D640
    Push(c, 0x823040u);  // 0079D7B5 push 0x823040
    c.ecx = c.esp + 0x14u;  // 0079D7BA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079D7C3);  // 0079D7BE call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079D7C3 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x8A8u);  // 0079D7C8 mov eax, [eax+0x8A8]
    Push(c, 0x0u);  // 0079D7CE push 0x00
    c.ecx = c.esp + 0x14u;  // 0079D7D0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0079D7D4 push ecx
    Push(c, c.eax);  // 0079D7D5 push eax
    W32(c.esp + 0x60u, 0xEu);  // 0079D7D6 mov dword ptr [esp+0x60], 0x0E
    CallAt(c, R32(0x922548u), 0x0079D7E4);  // 0079D7DE call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0079D7E4 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0079D7E7 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0079D7EB mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D7F4);  // 0079D7EF call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0079D7F4 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x823030u));  // 0079D7F7 movss xmm1, dword ptr [0x00823030]
    c.esp = c.esp - 0xCu;  // 0079D7FF sub esp, 0x0C
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0079D802 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 0079D808 mov eax, [esp+0x28]
    c.edx = c.esp;  // 0079D80C mov edx, esp
    W32(c.edx, c.eax);  // 0079D80E mov [edx], eax
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0079D810 movss [esp+0x2C], xmm1
    c.ecx = R32(c.esp + 0x2Cu);  // 0079D816 mov ecx, [esp+0x2C]
    W32(c.edx + 0x4u, c.ecx);  // 0079D81A mov [edx+0x04], ecx
    c.ecx = R32(0x9220D8u);  // 0079D81D mov ecx, [0x009220D8]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0079D823 movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 0079D829 mov eax, [esp+0x30]
    W32(c.edx + 0x8u, c.eax);  // 0079D82D mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x8A8u);  // 0079D830 mov edx, [ecx+0x8A8]
    Push(c, c.edx);  // 0079D836 push edx
    CallAt(c, R32(0x922BA4u), 0x0079D83D);  // 0079D837 call [0x00922BA4]
    Push(c, 0x3E4CCCCDu);  // 0079D83D push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0079D847);  // 0079D842 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0079D847 add esp, 0x14
    Push(c, 0x823020u);  // 0079D84A push 0x823020
    c.ecx = c.esp + 0x14u;  // 0079D84F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079D858);  // 0079D853 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079D858 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x8A8u);  // 0079D85D mov eax, [eax+0x8A8]
    Push(c, 0x0u);  // 0079D863 push 0x00
    Push(c, 0x0u);  // 0079D865 push 0x00
    Push(c, 0x0u);  // 0079D867 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0079D869 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0079D86D push ecx
    Push(c, c.eax);  // 0079D86E push eax
    W32(c.esp + 0x68u, 0xFu);  // 0079D86F mov dword ptr [esp+0x68], 0x0F
    CallAt(c, R32(0x9221DCu), 0x0079D87D);  // 0079D877 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079D87D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079D880 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0079D884 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D88D);  // 0079D888 call 0x0011D640
    Push(c, 0x83AB88u);  // 0079D88D push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0079D892 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079D89B);  // 0079D896 call 0x0011EB50
    LoadSS(c, 0, R32(0x82301Cu));  // 0079D89B movss xmm0, dword ptr [0x0082301C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0079D8A3 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x823018u));  // 0079D8A9 movss xmm0, dword ptr [0x00823018]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0079D8B1 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7FF450u));  // 0079D8B7 movss xmm0, dword ptr [0x007FF450]
    W32(c.esp + 0x54u, 0x10u);  // 0079D8BF mov dword ptr [esp+0x54], 0x10
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0079D8C7 movss [esp+0x30], xmm0
    Push(c, 0x0u);  // 0079D8CD push 0x00
    c.edx = c.esp + 0x2Cu;  // 0079D8CF lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0079D8D3 push edx
    c.eax = c.esp + 0x18u;  // 0079D8D4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079D8D8 push eax
    CallAt(c, R32(0x9222F0u), 0x0079D8DF);  // 0079D8D9 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0079D8DF add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0079D8E2 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0079D8E6 mov ebx, eax
    W32(c.esp + 0x54u, c.esi);  // 0079D8E8 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D8F1);  // 0079D8EC call 0x0011D640
    Push(c, 0x823004u);  // 0079D8F1 push 0x823004
    c.ecx = c.esp + 0x18u;  // 0079D8F6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0079D8FF);  // 0079D8FA call 0x0011EB50
    Push(c, 0x0u);  // 0079D8FF push 0x00
    Push(c, 0x0u);  // 0079D901 push 0x00
    Push(c, 0x0u);  // 0079D903 push 0x00
    c.ecx = c.esp + 0x20u;  // 0079D905 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0079D909 push ecx
    Push(c, c.ebx);  // 0079D90A push ebx
    W32(c.esp + 0x68u, 0x11u);  // 0079D90B mov dword ptr [esp+0x68], 0x11
    CallAt(c, R32(0x9221DCu), 0x0079D919);  // 0079D913 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079D919 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0079D91C lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.esi);  // 0079D920 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0079D929);  // 0079D924 call 0x0011D640
    Push(c, c.ecx);  // 0079D929 push ecx
    c.eax = c.esp;  // 0079D92A mov eax, esp
    W32(c.eax, 0x0u);  // 0079D92C mov dword ptr [eax], 0x00
    W32(c.esp + 0x14u, c.esp);  // 0079D932 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0079D936 push ecx
    c.eax = c.esp;  // 0079D937 mov eax, esp
    W32(c.eax, 0x0u);  // 0079D939 mov dword ptr [eax], 0x00
    c.edx = R32(0x9220D8u);  // 0079D93F mov edx, [0x009220D8]
    W32(c.esp + 0x18u, c.esp);  // 0079D945 mov [esp+0x18], esp
    c.eax = 0x199A4u;  // 0079D949 mov eax, 0x199A4
    Push(c, c.eax);  // 0079D94E push eax
    c.ecx = 0x6B413551u;  // 0079D94F mov ecx, 0x6B413551
    Push(c, c.ecx);  // 0079D954 push ecx
    Push(c, c.ecx);  // 0079D955 push ecx
    c.ecx = R32(c.edx + 0x8A8u);  // 0079D956 mov ecx, [edx+0x8A8]
    c.eax = c.esp;  // 0079D95C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0079D95E mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0079D962 mov [eax], ecx
    CallAt(c, 0x0011E650, 0x0079D969);  // 0079D964 call 0x0011E650
    Push(c, c.ebp);  // 0079D969 push ebp
    CallAt(c, R32(0x922540u), 0x0079D970);  // 0079D96A call [0x00922540]
    c.edx = R32(c.esp + 0x30u);  // 0079D970 mov edx, [esp+0x30]
    Push(c, c.edx);  // 0079D974 push edx
    CallAt(c, R32(0x922540u), 0x0079D97B);  // 0079D975 call [0x00922540]
    Push(c, c.edi);  // 0079D97B push edi
    CallAt(c, R32(0x922540u), 0x0079D982);  // 0079D97C call [0x00922540]
    c.ecx = R32(c.esp + 0x6Cu);  // 0079D982 mov ecx, [esp+0x6C]
    c.esp = c.esp + 0x20u;  // 0079D986 add esp, 0x20
    c.edi = Pop(c);  // 0079D989 pop edi
    c.esi = Pop(c);  // 0079D98A pop esi
    c.ebp = Pop(c);  // 0079D98B pop ebp
    W32(c.fs_base, c.ecx);  // 0079D98C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0079D993 pop ebx
    c.esp = c.esp + 0x48u;  // 0079D994 add esp, 0x48
    return Ret(c);  // 0079D997 ret
}

// BroLvl_drageeth_WaitNotify_79E0B0 (0079E0B0): the texts Event13_objective, active, objective_13_complete, done, Event14_objective, objective_14_complete, script_origin, objective_14a_complete, Event15a_objective, objective_15a_complete, Event15_objective, objective_15_complete, Event16_objective, objective_16_complete, p47_bridge_org, objective_17_complete, event18_V2_1_bomb, objective_18_complete, objective_19_complete; calls ScriptString_FromText, BroLvl_drageeth_GetEntArrayFirst, ScriptString_Release, ScrWait_NotifyName; the script interface's 0x922B20, 0x9222B4, 0x9222D0, 0x9222BC, 0x9222F0, 0x922928, 0x92216C; an SEH frame
void BroLvl_drageeth_WaitNotify_79E0B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079E0B0 push 0xFFFFFFFF
    Push(c, 0x36AB9Eu);  // 0079E0B2 push 0x36AB9E
    c.eax = R32(c.fs_base);  // 0079E0B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079E0BD push eax
    W32(c.fs_base, c.esp);  // 0079E0BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0079E0C5 sub esp, 0x24
    c.eax = R32(0x9220D8u);  // 0079E0C8 mov eax, [0x009220D8]
    Push(c, c.esi);  // 0079E0CD push esi
    Push(c, c.edi);  // 0079E0CE push edi
    Push(c, c.ecx);  // 0079E0CF push ecx
    c.ecx = c.esp;  // 0079E0D0 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079E0D2 mov [esp+0x14], esp
    c.edi = 0x1u;  // 0079E0D6 mov edi, 0x01
    Push(c, 0x823180u);  // 0079E0DB push 0x823180
    W32(c.eax + 0x850u, c.edi);  // 0079E0E0 mov [eax+0x850], edi
    CallAt(c, 0x0011EB50, 0x0079E0EB);  // 0079E0E6 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0079E0EB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0079E0EF push ecx
    CallAt(c, 0x007942F0, 0x0079E0F5);  // 0079E0F0 call 0x007942F0
    c.esp = c.esp + 0x8u;  // 0079E0F5 add esp, 0x08
    Push(c, 0x83AECCu);  // 0079E0F8 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 0079E0FD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E106);  // 0079E101 call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 0079E106 mov edx, [esp+0x10]
    Push(c, c.edx);  // 0079E10A push edx
    c.eax = c.esp + 0x24u;  // 0079E10B lea eax, [esp+0x24]
    Push(c, c.eax);  // 0079E10F push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 0079E110 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x922B20u), 0x0079E11E);  // 0079E118 call [0x00922B20]
    c.edx = R32(c.eax);  // 0079E11E mov edx, [eax]
    c.ecx = R32(0x9220D8u);  // 0079E120 mov ecx, [0x009220D8]
    c.ecx = R32(c.ecx + 0x850u);  // 0079E126 mov ecx, [ecx+0x850]
    W32(c.esp + 0x1Cu, c.edx);  // 0079E12C mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 0079E130 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0079E133 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.edx);  // 0079E136 mov [esp+0x20], edx
    c.edx = c.esp + 0x1Cu;  // 0079E13A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0079E13E push edx
    W32(c.esp + 0x28u, c.eax);  // 0079E13F mov [esp+0x28], eax
    Push(c, 0x20850F88u);  // 0079E143 push 0x20850F88
    c.eax = c.esp + 0x18u;  // 0079E148 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079E14C push eax
    Push(c, c.ecx);  // 0079E14D push ecx
    CallAt(c, R32(0x9222B4u), 0x0079E154);  // 0079E14E call [0x009222B4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0079E154 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 0079E157 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0079E15A lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079E15E mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E167);  // 0079E162 call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 0079E167 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x850u);  // 0079E16D mov eax, [ecx+0x850]
    Push(c, c.eax);  // 0079E173 push eax
    CallAt(c, R32(0x9222D0u), 0x0079E17A);  // 0079E174 call [0x009222D0]
    c.eax = R32(0x9220D8u);  // 0079E17A mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 0079E17F add esp, 0x04
    if (c.eax != 0) {  // 0079E184 jz 0x0079E18B
        c.ecx = c.eax + 0x4u;  // 0079E186 lea ecx, [eax+0x04]
        goto loc_0079E18D;  // 0079E189 jmp 0x0079E18D
    }
    c.ecx = 0u;  // 0079E18B xor ecx, ecx
loc_0079E18D:
    c.edx = R32(c.ecx);  // 0079E18D mov edx, [ecx]
    Push(c, 0x82281Cu);  // 0079E18F push 0x82281C
    Push(c, c.ecx);  // 0079E194 push ecx
    c.eax = c.esp;  // 0079E195 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079E197 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079E19B mov [eax], edx
    CallAt(c, 0x0011E750, 0x0079E1A2);  // 0079E19D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0079E1A2 add esp, 0x08
    Push(c, 0x83AE34u);  // 0079E1A5 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0079E1AA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E1B3);  // 0079E1AE call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079E1B3 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x850u);  // 0079E1B8 mov eax, [eax+0x850]
    c.ecx = c.esp + 0x8u;  // 0079E1BE lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079E1C2 push ecx
    Push(c, c.eax);  // 0079E1C3 push eax
    W32(c.esp + 0x3Cu, c.edi);  // 0079E1C4 mov [esp+0x3C], edi
    CallAt(c, R32(0x9222BCu), 0x0079E1CE);  // 0079E1C8 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0079E1CE add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0079E1D1 lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079E1D5 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E1DE);  // 0079E1D9 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079E1DE mov eax, [0x009220D8]
    c.edx = R32(c.eax + 0x850u);  // 0079E1E3 mov edx, [eax+0x850]
    Push(c, c.ecx);  // 0079E1E9 push ecx
    c.edx = c.edx + 1u;  // 0079E1EA inc edx
    c.ecx = c.esp;  // 0079E1EB mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079E1ED mov [esp+0x14], esp
    Push(c, 0x82316Cu);  // 0079E1F1 push 0x82316C
    W32(c.eax + 0x850u, c.edx);  // 0079E1F6 mov [eax+0x850], edx
    CallAt(c, 0x0011EB50, 0x0079E201);  // 0079E1FC call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0079E201 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0079E205 push edx
    CallAt(c, 0x007942F0, 0x0079E20B);  // 0079E206 call 0x007942F0
    c.esp = c.esp + 0x8u;  // 0079E20B add esp, 0x08
    Push(c, 0x83AECCu);  // 0079E20E push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 0079E213 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E21C);  // 0079E217 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0079E21C mov eax, [esp+0x10]
    Push(c, c.eax);  // 0079E220 push eax
    c.ecx = c.esp + 0x24u;  // 0079E221 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0079E225 push ecx
    W32(c.esp + 0x3Cu, 0x2u);  // 0079E226 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x922B20u), 0x0079E234);  // 0079E22E call [0x00922B20]
    c.edx = R32(0x9220D8u);  // 0079E234 mov edx, [0x009220D8]
    c.ecx = R32(c.edx + 0x850u);  // 0079E23A mov ecx, [edx+0x850]
    c.edx = R32(c.eax);  // 0079E240 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0079E242 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 0079E246 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0079E249 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.edx);  // 0079E24C mov [esp+0x20], edx
    c.edx = c.esp + 0x1Cu;  // 0079E250 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0079E254 push edx
    W32(c.esp + 0x28u, c.eax);  // 0079E255 mov [esp+0x28], eax
    Push(c, 0x20850F89u);  // 0079E259 push 0x20850F89
    c.eax = c.esp + 0x18u;  // 0079E25E lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079E262 push eax
    Push(c, c.ecx);  // 0079E263 push ecx
    CallAt(c, R32(0x9222B4u), 0x0079E26A);  // 0079E264 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 0079E26A add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0079E26D lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079E271 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E27A);  // 0079E275 call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 0079E27A mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x850u);  // 0079E280 mov eax, [ecx+0x850]
    Push(c, c.eax);  // 0079E286 push eax
    CallAt(c, R32(0x9222D0u), 0x0079E28D);  // 0079E287 call [0x009222D0]
    c.eax = R32(0x9220D8u);  // 0079E28D mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 0079E292 add esp, 0x04
    if (c.eax != 0) {  // 0079E297 jz 0x0079E29E
        c.ecx = c.eax + 0x4u;  // 0079E299 lea ecx, [eax+0x04]
        goto loc_0079E2A0;  // 0079E29C jmp 0x0079E2A0
    }
    c.ecx = 0u;  // 0079E29E xor ecx, ecx
loc_0079E2A0:
    c.edx = R32(c.ecx);  // 0079E2A0 mov edx, [ecx]
    Push(c, 0x823090u);  // 0079E2A2 push 0x823090
    Push(c, c.ecx);  // 0079E2A7 push ecx
    c.eax = c.esp;  // 0079E2A8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079E2AA mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079E2AE mov [eax], edx
    CallAt(c, 0x0011E750, 0x0079E2B5);  // 0079E2B0 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0079E2B5 add esp, 0x08
    Push(c, 0x83AE34u);  // 0079E2B8 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0079E2BD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E2C6);  // 0079E2C1 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079E2C6 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x850u);  // 0079E2CB mov eax, [eax+0x850]
    c.ecx = c.esp + 0x8u;  // 0079E2D1 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079E2D5 push ecx
    Push(c, c.eax);  // 0079E2D6 push eax
    W32(c.esp + 0x3Cu, 0x3u);  // 0079E2D7 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9222BCu), 0x0079E2E5);  // 0079E2DF call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0079E2E5 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0079E2E8 lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079E2EC mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E2F5);  // 0079E2F0 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079E2F5 mov eax, [0x009220D8]
    c.edi = R32(c.eax + 0x850u);  // 0079E2FA mov edi, [eax+0x850]
    c.edi = c.edi + 1u;  // 0079E300 inc edi
    Push(c, 0x83AB88u);  // 0079E301 push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 0079E306 lea ecx, [esp+0x0C]
    W32(c.eax + 0x850u, c.edi);  // 0079E30A mov [eax+0x850], edi
    CallAt(c, 0x0011EB50, 0x0079E315);  // 0079E310 call 0x0011EB50
    LoadSS(c, 0, R32(0x823168u));  // 0079E315 movss xmm0, dword ptr [0x00823168]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0079E31D movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x823164u));  // 0079E323 movss xmm0, dword ptr [0x00823164]
    Push(c, 0x0u);  // 0079E32B push 0x00
    c.edx = c.esp + 0x18u;  // 0079E32D lea edx, [esp+0x18]
    Push(c, c.edx);  // 0079E331 push edx
    c.eax = c.esp + 0x10u;  // 0079E332 lea eax, [esp+0x10]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0079E336 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x823160u));  // 0079E33C movss xmm0, dword ptr [0x00823160]
    Push(c, c.eax);  // 0079E344 push eax
    W32(c.esp + 0x40u, 0x4u);  // 0079E345 mov dword ptr [esp+0x40], 0x04
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0079E34D movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222F0u), 0x0079E359);  // 0079E353 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0079E359 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 0079E35C lea ecx, [esp+0x08]
    c.edi = c.eax;  // 0079E360 mov edi, eax
    W32(c.esp + 0x34u, c.esi);  // 0079E362 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E36B);  // 0079E366 call 0x0011D640
    Push(c, 0x83AECCu);  // 0079E36B push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 0079E370 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E379);  // 0079E374 call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 0079E379 lea ecx, [esp+0x20]
    Push(c, c.edi);  // 0079E37D push edi
    Push(c, c.ecx);  // 0079E37E push ecx
    W32(c.esp + 0x3Cu, 0x5u);  // 0079E37F mov dword ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x922B20u), 0x0079E38D);  // 0079E387 call [0x00922B20]
    c.edx = R32(0x9220D8u);  // 0079E38D mov edx, [0x009220D8]
    c.ecx = R32(c.edx + 0x850u);  // 0079E393 mov ecx, [edx+0x850]
    c.edx = R32(c.eax);  // 0079E399 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0079E39B mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 0079E39F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0079E3A2 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.edx);  // 0079E3A5 mov [esp+0x20], edx
    c.edx = c.esp + 0x1Cu;  // 0079E3A9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0079E3AD push edx
    W32(c.esp + 0x28u, c.eax);  // 0079E3AE mov [esp+0x28], eax
    Push(c, 0x10A1F115u);  // 0079E3B2 push 0x10A1F115
    c.eax = c.esp + 0x18u;  // 0079E3B7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079E3BB push eax
    Push(c, c.ecx);  // 0079E3BC push ecx
    CallAt(c, R32(0x9222B4u), 0x0079E3C3);  // 0079E3BD call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 0079E3C3 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0079E3C6 lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079E3CA mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E3D3);  // 0079E3CE call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 0079E3D3 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x850u);  // 0079E3D9 mov eax, [ecx+0x850]
    Push(c, c.eax);  // 0079E3DF push eax
    CallAt(c, R32(0x9222D0u), 0x0079E3E6);  // 0079E3E0 call [0x009222D0]
    c.eax = R32(0x9220D8u);  // 0079E3E6 mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 0079E3EB add esp, 0x04
    if (c.eax != 0) {  // 0079E3F0 jz 0x0079E3F7
        c.ecx = c.eax + 0x4u;  // 0079E3F2 lea ecx, [eax+0x04]
        goto loc_0079E3F9;  // 0079E3F5 jmp 0x0079E3F9
    }
    c.ecx = 0u;  // 0079E3F7 xor ecx, ecx
loc_0079E3F9:
    c.edx = R32(c.ecx);  // 0079E3F9 mov edx, [ecx]
    Push(c, 0x823078u);  // 0079E3FB push 0x823078
    Push(c, c.ecx);  // 0079E400 push ecx
    c.eax = c.esp;  // 0079E401 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079E403 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079E407 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0079E40E);  // 0079E409 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0079E40E add esp, 0x08
    Push(c, 0x83AE34u);  // 0079E411 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0079E416 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E41F);  // 0079E41A call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079E41F mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x850u);  // 0079E424 mov eax, [eax+0x850]
    c.ecx = c.esp + 0x8u;  // 0079E42A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079E42E push ecx
    Push(c, c.eax);  // 0079E42F push eax
    W32(c.esp + 0x3Cu, 0x6u);  // 0079E430 mov dword ptr [esp+0x3C], 0x06
    CallAt(c, R32(0x9222BCu), 0x0079E43E);  // 0079E438 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0079E43E add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0079E441 lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079E445 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E44E);  // 0079E449 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079E44E mov eax, [0x009220D8]
    c.edx = R32(c.eax + 0x850u);  // 0079E453 mov edx, [eax+0x850]
    Push(c, c.ecx);  // 0079E459 push ecx
    c.edx = c.edx + 1u;  // 0079E45A inc edx
    c.ecx = c.esp;  // 0079E45B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079E45D mov [esp+0x14], esp
    Push(c, 0x82314Cu);  // 0079E461 push 0x82314C
    W32(c.eax + 0x850u, c.edx);  // 0079E466 mov [eax+0x850], edx
    CallAt(c, 0x0011EB50, 0x0079E471);  // 0079E46C call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0079E471 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0079E475 push edx
    CallAt(c, 0x007942F0, 0x0079E47B);  // 0079E476 call 0x007942F0
    c.esp = c.esp + 0x8u;  // 0079E47B add esp, 0x08
    Push(c, 0x83AECCu);  // 0079E47E push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 0079E483 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E48C);  // 0079E487 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0079E48C mov eax, [esp+0x10]
    Push(c, c.eax);  // 0079E490 push eax
    c.ecx = c.esp + 0x24u;  // 0079E491 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0079E495 push ecx
    W32(c.esp + 0x3Cu, 0x7u);  // 0079E496 mov dword ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x922B20u), 0x0079E4A4);  // 0079E49E call [0x00922B20]
    c.edx = R32(0x9220D8u);  // 0079E4A4 mov edx, [0x009220D8]
    c.ecx = R32(c.edx + 0x850u);  // 0079E4AA mov ecx, [edx+0x850]
    c.edx = R32(c.eax);  // 0079E4B0 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0079E4B2 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 0079E4B6 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0079E4B9 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.edx);  // 0079E4BC mov [esp+0x20], edx
    c.edx = c.esp + 0x1Cu;  // 0079E4C0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0079E4C4 push edx
    W32(c.esp + 0x28u, c.eax);  // 0079E4C5 mov [esp+0x28], eax
    Push(c, 0x20850F8Au);  // 0079E4C9 push 0x20850F8A
    c.eax = c.esp + 0x18u;  // 0079E4CE lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079E4D2 push eax
    Push(c, c.ecx);  // 0079E4D3 push ecx
    CallAt(c, R32(0x9222B4u), 0x0079E4DA);  // 0079E4D4 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 0079E4DA add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0079E4DD lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079E4E1 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E4EA);  // 0079E4E5 call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 0079E4EA mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x850u);  // 0079E4F0 mov eax, [ecx+0x850]
    Push(c, c.eax);  // 0079E4F6 push eax
    CallAt(c, R32(0x9222D0u), 0x0079E4FD);  // 0079E4F7 call [0x009222D0]
    c.eax = R32(0x9220D8u);  // 0079E4FD mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 0079E502 add esp, 0x04
    if (c.eax != 0) {  // 0079E507 jz 0x0079E50E
        c.ecx = c.eax + 0x4u;  // 0079E509 lea ecx, [eax+0x04]
        goto loc_0079E510;  // 0079E50C jmp 0x0079E510
    }
    c.ecx = 0u;  // 0079E50E xor ecx, ecx
loc_0079E510:
    c.edx = R32(c.ecx);  // 0079E510 mov edx, [ecx]
    Push(c, 0x822214u);  // 0079E512 push 0x822214
    Push(c, c.ecx);  // 0079E517 push ecx
    c.eax = c.esp;  // 0079E518 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079E51A mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079E51E mov [eax], edx
    CallAt(c, 0x0011E750, 0x0079E525);  // 0079E520 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0079E525 add esp, 0x08
    Push(c, 0x83AE34u);  // 0079E528 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0079E52D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E536);  // 0079E531 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079E536 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x850u);  // 0079E53B mov eax, [eax+0x850]
    c.ecx = c.esp + 0x8u;  // 0079E541 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079E545 push ecx
    Push(c, c.eax);  // 0079E546 push eax
    W32(c.esp + 0x3Cu, 0x8u);  // 0079E547 mov dword ptr [esp+0x3C], 0x08
    CallAt(c, R32(0x9222BCu), 0x0079E555);  // 0079E54F call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0079E555 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0079E558 lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079E55C mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E565);  // 0079E560 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079E565 mov eax, [0x009220D8]
    c.edx = R32(c.eax + 0x850u);  // 0079E56A mov edx, [eax+0x850]
    Push(c, c.ecx);  // 0079E570 push ecx
    c.edx = c.edx + 1u;  // 0079E571 inc edx
    c.ecx = c.esp;  // 0079E572 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079E574 mov [esp+0x14], esp
    Push(c, 0x823138u);  // 0079E578 push 0x823138
    W32(c.eax + 0x850u, c.edx);  // 0079E57D mov [eax+0x850], edx
    CallAt(c, 0x0011EB50, 0x0079E588);  // 0079E583 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0079E588 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0079E58C push edx
    CallAt(c, 0x007942F0, 0x0079E592);  // 0079E58D call 0x007942F0
    c.esp = c.esp + 0x8u;  // 0079E592 add esp, 0x08
    Push(c, 0x83AECCu);  // 0079E595 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 0079E59A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E5A3);  // 0079E59E call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0079E5A3 mov eax, [esp+0x10]
    Push(c, c.eax);  // 0079E5A7 push eax
    c.ecx = c.esp + 0x24u;  // 0079E5A8 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0079E5AC push ecx
    W32(c.esp + 0x3Cu, 0x9u);  // 0079E5AD mov dword ptr [esp+0x3C], 0x09
    CallAt(c, R32(0x922B20u), 0x0079E5BB);  // 0079E5B5 call [0x00922B20]
    c.edx = R32(0x9220D8u);  // 0079E5BB mov edx, [0x009220D8]
    c.ecx = R32(c.edx + 0x850u);  // 0079E5C1 mov ecx, [edx+0x850]
    c.edx = R32(c.eax);  // 0079E5C7 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0079E5C9 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 0079E5CD mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0079E5D0 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.edx);  // 0079E5D3 mov [esp+0x20], edx
    c.edx = c.esp + 0x1Cu;  // 0079E5D7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0079E5DB push edx
    W32(c.esp + 0x28u, c.eax);  // 0079E5DC mov [esp+0x28], eax
    Push(c, 0x20850F8Bu);  // 0079E5E0 push 0x20850F8B
    c.eax = c.esp + 0x18u;  // 0079E5E5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079E5E9 push eax
    Push(c, c.ecx);  // 0079E5EA push ecx
    CallAt(c, R32(0x9222B4u), 0x0079E5F1);  // 0079E5EB call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 0079E5F1 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0079E5F4 lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079E5F8 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E601);  // 0079E5FC call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 0079E601 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x850u);  // 0079E607 mov eax, [ecx+0x850]
    Push(c, c.eax);  // 0079E60D push eax
    CallAt(c, R32(0x9222D0u), 0x0079E614);  // 0079E60E call [0x009222D0]
    c.eax = R32(0x9220D8u);  // 0079E614 mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 0079E619 add esp, 0x04
    if (c.eax != 0) {  // 0079E61E jz 0x0079E625
        c.ecx = c.eax + 0x4u;  // 0079E620 lea ecx, [eax+0x04]
        goto loc_0079E627;  // 0079E623 jmp 0x0079E627
    }
    c.ecx = 0u;  // 0079E625 xor ecx, ecx
loc_0079E627:
    c.edx = R32(c.ecx);  // 0079E627 mov edx, [ecx]
    Push(c, 0x82222Cu);  // 0079E629 push 0x82222C
    Push(c, c.ecx);  // 0079E62E push ecx
    c.eax = c.esp;  // 0079E62F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079E631 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079E635 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0079E63C);  // 0079E637 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0079E63C add esp, 0x08
    Push(c, 0x83AE34u);  // 0079E63F push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0079E644 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E64D);  // 0079E648 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079E64D mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x850u);  // 0079E652 mov eax, [eax+0x850]
    c.ecx = c.esp + 0x8u;  // 0079E658 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079E65C push ecx
    Push(c, c.eax);  // 0079E65D push eax
    W32(c.esp + 0x3Cu, 0xAu);  // 0079E65E mov dword ptr [esp+0x3C], 0x0A
    CallAt(c, R32(0x9222BCu), 0x0079E66C);  // 0079E666 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0079E66C add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0079E66F lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079E673 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E67C);  // 0079E677 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079E67C mov eax, [0x009220D8]
    c.edx = R32(c.eax + 0x850u);  // 0079E681 mov edx, [eax+0x850]
    Push(c, c.ecx);  // 0079E687 push ecx
    c.edx = c.edx + 1u;  // 0079E688 inc edx
    c.ecx = c.esp;  // 0079E689 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079E68B mov [esp+0x14], esp
    Push(c, 0x823124u);  // 0079E68F push 0x823124
    W32(c.eax + 0x850u, c.edx);  // 0079E694 mov [eax+0x850], edx
    CallAt(c, 0x0011EB50, 0x0079E69F);  // 0079E69A call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0079E69F lea edx, [esp+0x14]
    Push(c, c.edx);  // 0079E6A3 push edx
    CallAt(c, 0x007942F0, 0x0079E6A9);  // 0079E6A4 call 0x007942F0
    c.esp = c.esp + 0x8u;  // 0079E6A9 add esp, 0x08
    Push(c, 0x83AECCu);  // 0079E6AC push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 0079E6B1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E6BA);  // 0079E6B5 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0079E6BA mov eax, [esp+0x10]
    Push(c, c.eax);  // 0079E6BE push eax
    c.ecx = c.esp + 0x24u;  // 0079E6BF lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0079E6C3 push ecx
    W32(c.esp + 0x3Cu, 0xBu);  // 0079E6C4 mov dword ptr [esp+0x3C], 0x0B
    CallAt(c, R32(0x922B20u), 0x0079E6D2);  // 0079E6CC call [0x00922B20]
    c.edx = R32(0x9220D8u);  // 0079E6D2 mov edx, [0x009220D8]
    c.ecx = R32(c.edx + 0x850u);  // 0079E6D8 mov ecx, [edx+0x850]
    c.edx = R32(c.eax);  // 0079E6DE mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0079E6E0 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 0079E6E4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0079E6E7 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.edx);  // 0079E6EA mov [esp+0x20], edx
    c.edx = c.esp + 0x1Cu;  // 0079E6EE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0079E6F2 push edx
    W32(c.esp + 0x28u, c.eax);  // 0079E6F3 mov [esp+0x28], eax
    Push(c, 0x20850F8Cu);  // 0079E6F7 push 0x20850F8C
    c.eax = c.esp + 0x18u;  // 0079E6FC lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079E700 push eax
    Push(c, c.ecx);  // 0079E701 push ecx
    CallAt(c, R32(0x9222B4u), 0x0079E708);  // 0079E702 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 0079E708 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0079E70B lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079E70F mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E718);  // 0079E713 call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 0079E718 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x850u);  // 0079E71E mov eax, [ecx+0x850]
    Push(c, c.eax);  // 0079E724 push eax
    CallAt(c, R32(0x9222D0u), 0x0079E72B);  // 0079E725 call [0x009222D0]
    c.eax = R32(0x9220D8u);  // 0079E72B mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 0079E730 add esp, 0x04
    if (c.eax != 0) {  // 0079E735 jz 0x0079E73C
        c.ecx = c.eax + 0x4u;  // 0079E737 lea ecx, [eax+0x04]
        goto loc_0079E73E;  // 0079E73A jmp 0x0079E73E
    }
    c.ecx = 0u;  // 0079E73C xor ecx, ecx
loc_0079E73E:
    c.edx = R32(c.ecx);  // 0079E73E mov edx, [ecx]
    Push(c, 0x8227F4u);  // 0079E740 push 0x8227F4
    Push(c, c.ecx);  // 0079E745 push ecx
    c.eax = c.esp;  // 0079E746 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079E748 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079E74C mov [eax], edx
    CallAt(c, 0x0011E750, 0x0079E753);  // 0079E74E call 0x0011E750
    c.eax = R32(0x9220D8u);  // 0079E753 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079E758 add esp, 0x08
    if (c.eax != 0) {  // 0079E75D jz 0x0079E764
        c.eax = c.eax + 0x4u;  // 0079E75F add eax, 0x04
        goto loc_0079E766;  // 0079E762 jmp 0x0079E766
    }
    c.eax = 0u;  // 0079E764 xor eax, eax
loc_0079E766:
    c.edi = R32(c.eax);  // 0079E766 mov edi, [eax]
    Push(c, 0xCu);  // 0079E768 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079E770);  // 0079E76A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079E770 add esp, 0x04
    if (c.eax != 0) {  // 0079E775 jz 0x0079E789
        W32(c.eax, 0x7F5BA0u);  // 0079E777 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79DE00u);  // 0079E77D mov dword ptr [eax+0x04], 0x79DE00
        W32(c.eax + 0x8u, c.edi);  // 0079E784 mov [eax+0x08], edi
        goto loc_0079E78B;  // 0079E787 jmp 0x0079E78B
    }
    c.eax = 0u;  // 0079E789 xor eax, eax
loc_0079E78B:
    Push(c, 0x0u);  // 0079E78B push 0x00
    Push(c, c.eax);  // 0079E78D push eax
    Push(c, c.edi);  // 0079E78E push edi
    Push(c, 0x0u);  // 0079E78F push 0x00
    Push(c, 0x0u);  // 0079E791 push 0x00
    Push(c, 0x0u);  // 0079E793 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079E79B);  // 0079E795 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0079E79B add esp, 0x18
    Push(c, 0x83AE34u);  // 0079E79E push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0079E7A3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E7AC);  // 0079E7A7 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079E7AC mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x850u);  // 0079E7B1 mov eax, [eax+0x850]
    c.ecx = c.esp + 0x8u;  // 0079E7B7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079E7BB push ecx
    Push(c, c.eax);  // 0079E7BC push eax
    W32(c.esp + 0x3Cu, 0xCu);  // 0079E7BD mov dword ptr [esp+0x3C], 0x0C
    CallAt(c, R32(0x9222BCu), 0x0079E7CB);  // 0079E7C5 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0079E7CB add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0079E7CE lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079E7D2 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E7DB);  // 0079E7D6 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079E7DB mov eax, [0x009220D8]
    c.edx = R32(c.eax + 0x850u);  // 0079E7E0 mov edx, [eax+0x850]
    Push(c, c.ecx);  // 0079E7E6 push ecx
    c.edx = c.edx + 1u;  // 0079E7E7 inc edx
    c.ecx = c.esp;  // 0079E7E8 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079E7EA mov [esp+0x14], esp
    Push(c, 0x822738u);  // 0079E7EE push 0x822738
    W32(c.eax + 0x850u, c.edx);  // 0079E7F3 mov [eax+0x850], edx
    CallAt(c, 0x0011EB50, 0x0079E7FE);  // 0079E7F9 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0079E7FE lea edx, [esp+0x14]
    Push(c, c.edx);  // 0079E802 push edx
    CallAt(c, 0x007942F0, 0x0079E808);  // 0079E803 call 0x007942F0
    c.esp = c.esp + 0x8u;  // 0079E808 add esp, 0x08
    Push(c, 0x83AECCu);  // 0079E80B push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 0079E810 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E819);  // 0079E814 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0079E819 mov eax, [esp+0x10]
    Push(c, c.eax);  // 0079E81D push eax
    c.ecx = c.esp + 0x24u;  // 0079E81E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0079E822 push ecx
    W32(c.esp + 0x3Cu, 0xDu);  // 0079E823 mov dword ptr [esp+0x3C], 0x0D
    CallAt(c, R32(0x922B20u), 0x0079E831);  // 0079E82B call [0x00922B20]
    c.edx = R32(0x9220D8u);  // 0079E831 mov edx, [0x009220D8]
    c.ecx = R32(c.edx + 0x850u);  // 0079E837 mov ecx, [edx+0x850]
    c.edx = R32(c.eax);  // 0079E83D mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0079E83F mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 0079E843 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0079E846 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.edx);  // 0079E849 mov [esp+0x20], edx
    c.edx = c.esp + 0x1Cu;  // 0079E84D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0079E851 push edx
    W32(c.esp + 0x28u, c.eax);  // 0079E852 mov [esp+0x28], eax
    Push(c, 0x20850F8Du);  // 0079E856 push 0x20850F8D
    c.eax = c.esp + 0x18u;  // 0079E85B lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079E85F push eax
    Push(c, c.ecx);  // 0079E860 push ecx
    CallAt(c, R32(0x9222B4u), 0x0079E867);  // 0079E861 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 0079E867 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0079E86A lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079E86E mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E877);  // 0079E872 call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 0079E877 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x850u);  // 0079E87D mov eax, [ecx+0x850]
    Push(c, c.eax);  // 0079E883 push eax
    CallAt(c, R32(0x9222D0u), 0x0079E88A);  // 0079E884 call [0x009222D0]
    c.eax = R32(0x9220D8u);  // 0079E88A mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 0079E88F add esp, 0x04
    if (c.eax != 0) {  // 0079E894 jz 0x0079E89B
        c.ecx = c.eax + 0x4u;  // 0079E896 lea ecx, [eax+0x04]
        goto loc_0079E89D;  // 0079E899 jmp 0x0079E89D
    }
    c.ecx = 0u;  // 0079E89B xor ecx, ecx
loc_0079E89D:
    c.edx = R32(c.ecx);  // 0079E89D mov edx, [ecx]
    Push(c, 0x8225DCu);  // 0079E89F push 0x8225DC
    Push(c, c.ecx);  // 0079E8A4 push ecx
    c.eax = c.esp;  // 0079E8A5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079E8A7 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079E8AB mov [eax], edx
    CallAt(c, 0x0011E750, 0x0079E8B2);  // 0079E8AD call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0079E8B2 add esp, 0x08
    Push(c, 0x83AE34u);  // 0079E8B5 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0079E8BA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E8C3);  // 0079E8BE call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079E8C3 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x850u);  // 0079E8C8 mov eax, [eax+0x850]
    c.ecx = c.esp + 0x8u;  // 0079E8CE lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079E8D2 push ecx
    Push(c, c.eax);  // 0079E8D3 push eax
    W32(c.esp + 0x3Cu, 0xEu);  // 0079E8D4 mov dword ptr [esp+0x3C], 0x0E
    CallAt(c, R32(0x9222BCu), 0x0079E8E2);  // 0079E8DC call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0079E8E2 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0079E8E5 lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079E8E9 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E8F2);  // 0079E8ED call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079E8F2 mov eax, [0x009220D8]
    c.edx = R32(c.eax + 0x850u);  // 0079E8F7 mov edx, [eax+0x850]
    Push(c, c.ecx);  // 0079E8FD push ecx
    c.edx = c.edx + 1u;  // 0079E8FE inc edx
    c.ecx = c.esp;  // 0079E8FF mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079E901 mov [esp+0x14], esp
    Push(c, 0x82275Cu);  // 0079E905 push 0x82275C
    W32(c.eax + 0x850u, c.edx);  // 0079E90A mov [eax+0x850], edx
    CallAt(c, 0x0011EB50, 0x0079E915);  // 0079E910 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0079E915 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0079E919 push edx
    CallAt(c, 0x007942F0, 0x0079E91F);  // 0079E91A call 0x007942F0
    c.esp = c.esp + 0x8u;  // 0079E91F add esp, 0x08
    Push(c, 0x83AECCu);  // 0079E922 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 0079E927 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E930);  // 0079E92B call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0079E930 mov eax, [esp+0x10]
    Push(c, c.eax);  // 0079E934 push eax
    c.ecx = c.esp + 0x24u;  // 0079E935 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0079E939 push ecx
    W32(c.esp + 0x3Cu, 0xFu);  // 0079E93A mov dword ptr [esp+0x3C], 0x0F
    CallAt(c, R32(0x922B20u), 0x0079E948);  // 0079E942 call [0x00922B20]
    c.edx = R32(0x9220D8u);  // 0079E948 mov edx, [0x009220D8]
    c.ecx = R32(c.edx + 0x850u);  // 0079E94E mov ecx, [edx+0x850]
    c.edx = R32(c.eax);  // 0079E954 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0079E956 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 0079E95A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0079E95D mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.edx);  // 0079E960 mov [esp+0x20], edx
    c.edx = c.esp + 0x1Cu;  // 0079E964 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0079E968 push edx
    W32(c.esp + 0x28u, c.eax);  // 0079E969 mov [esp+0x28], eax
    Push(c, 0x20850F8Eu);  // 0079E96D push 0x20850F8E
    c.eax = c.esp + 0x18u;  // 0079E972 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079E976 push eax
    Push(c, c.ecx);  // 0079E977 push ecx
    CallAt(c, R32(0x9222B4u), 0x0079E97E);  // 0079E978 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 0079E97E add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0079E981 lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079E985 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079E98E);  // 0079E989 call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 0079E98E mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x850u);  // 0079E994 mov eax, [ecx+0x850]
    Push(c, c.eax);  // 0079E99A push eax
    CallAt(c, R32(0x9222D0u), 0x0079E9A1);  // 0079E99B call [0x009222D0]
    c.eax = R32(0x9220D8u);  // 0079E9A1 mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 0079E9A6 add esp, 0x04
    if (c.eax != 0) {  // 0079E9AB jz 0x0079E9B2
        c.ecx = c.eax + 0x4u;  // 0079E9AD lea ecx, [eax+0x04]
        goto loc_0079E9B4;  // 0079E9B0 jmp 0x0079E9B4
    }
    c.ecx = 0u;  // 0079E9B2 xor ecx, ecx
loc_0079E9B4:
    c.edx = R32(c.ecx);  // 0079E9B4 mov edx, [ecx]
    Push(c, 0x8230F4u);  // 0079E9B6 push 0x8230F4
    Push(c, c.ecx);  // 0079E9BB push ecx
    c.eax = c.esp;  // 0079E9BC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079E9BE mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079E9C2 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0079E9C9);  // 0079E9C4 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0079E9C9 add esp, 0x08
    Push(c, 0x83AE34u);  // 0079E9CC push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0079E9D1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079E9DA);  // 0079E9D5 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079E9DA mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x850u);  // 0079E9DF mov eax, [eax+0x850]
    c.ecx = c.esp + 0x8u;  // 0079E9E5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079E9E9 push ecx
    Push(c, c.eax);  // 0079E9EA push eax
    W32(c.esp + 0x3Cu, 0x10u);  // 0079E9EB mov dword ptr [esp+0x3C], 0x10
    CallAt(c, R32(0x9222BCu), 0x0079E9F9);  // 0079E9F3 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0079E9F9 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0079E9FC lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079EA00 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079EA09);  // 0079EA04 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079EA09 mov eax, [0x009220D8]
    W32(c.eax + 0x850u, R32(c.eax + 0x850u) + 1u);  // 0079EA0E inc [eax+0x850]
    Push(c, 0x83AECCu);  // 0079EA14 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 0079EA19 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079EA22);  // 0079EA1D call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079EA22 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x914u);  // 0079EA28 mov eax, [edx+0x914]
    Push(c, c.eax);  // 0079EA2E push eax
    c.ecx = c.esp + 0x24u;  // 0079EA2F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0079EA33 push ecx
    W32(c.esp + 0x3Cu, 0x11u);  // 0079EA34 mov dword ptr [esp+0x3C], 0x11
    CallAt(c, R32(0x922B20u), 0x0079EA42);  // 0079EA3C call [0x00922B20]
    c.edx = R32(0x9220D8u);  // 0079EA42 mov edx, [0x009220D8]
    c.ecx = R32(c.edx + 0x850u);  // 0079EA48 mov ecx, [edx+0x850]
    c.edx = R32(c.eax);  // 0079EA4E mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0079EA50 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 0079EA54 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0079EA57 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.edx);  // 0079EA5A mov [esp+0x20], edx
    c.edx = c.esp + 0x1Cu;  // 0079EA5E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0079EA62 push edx
    W32(c.esp + 0x28u, c.eax);  // 0079EA63 mov [esp+0x28], eax
    Push(c, 0x20850F8Fu);  // 0079EA67 push 0x20850F8F
    c.eax = c.esp + 0x18u;  // 0079EA6C lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079EA70 push eax
    Push(c, c.ecx);  // 0079EA71 push ecx
    CallAt(c, R32(0x9222B4u), 0x0079EA78);  // 0079EA72 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 0079EA78 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0079EA7B lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.esi);  // 0079EA7F mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079EA88);  // 0079EA83 call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 0079EA88 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x850u);  // 0079EA8E mov eax, [ecx+0x850]
    Push(c, c.eax);  // 0079EA94 push eax
    CallAt(c, R32(0x9222D0u), 0x0079EA9B);  // 0079EA95 call [0x009222D0]
    c.eax = R32(0x9220D8u);  // 0079EA9B mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 0079EAA0 add esp, 0x04
    if (c.eax != 0) {  // 0079EAA5 jz 0x0079EAAC
        c.ecx = c.eax + 0x4u;  // 0079EAA7 lea ecx, [eax+0x04]
        goto loc_0079EAAE;  // 0079EAAA jmp 0x0079EAAE
    }
    c.ecx = 0u;  // 0079EAAC xor ecx, ecx
loc_0079EAAE:
    c.edx = R32(c.ecx);  // 0079EAAE mov edx, [ecx]
    Push(c, 0x82310Cu);  // 0079EAB0 push 0x82310C
    Push(c, c.ecx);  // 0079EAB5 push ecx
    c.eax = c.esp;  // 0079EAB6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079EAB8 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079EABC mov [eax], edx
    CallAt(c, 0x0011E750, 0x0079EAC3);  // 0079EABE call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0079EAC3 add esp, 0x08
    Push(c, 0x83AE34u);  // 0079EAC6 push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 0079EACB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0079EAD4);  // 0079EACF call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079EAD4 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x850u);  // 0079EAD9 mov eax, [eax+0x850]
    c.ecx = c.esp + 0xCu;  // 0079EADF lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0079EAE3 push ecx
    Push(c, c.eax);  // 0079EAE4 push eax
    W32(c.esp + 0x3Cu, 0x12u);  // 0079EAE5 mov dword ptr [esp+0x3C], 0x12
    CallAt(c, R32(0x9222BCu), 0x0079EAF3);  // 0079EAED call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0079EAF3 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0079EAF6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.esi);  // 0079EAFA mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0079EB03);  // 0079EAFE call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079EB03 mov eax, [0x009220D8]
    W32(c.eax + 0x850u, R32(c.eax + 0x850u) + 1u);  // 0079EB08 inc [eax+0x850]
    c.ecx = R32(c.esp + 0x2Cu);  // 0079EB0E mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 0079EB12 pop edi
    W32(c.fs_base, c.ecx);  // 0079EB13 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0079EB1A pop esi
    c.esp = c.esp + 0x30u;  // 0079EB1B add esp, 0x30
    return Ret(c);  // 0079EB1E ret
}

// BroLvl_drageeth_Wait_79ED20 (0079ED20): the texts objective_13_complete, objective_14_complete, objective_14a_complete, objective_15a_complete, objective_15_complete, pillbox1_doortrig, pillbox2_doortrig, FirstMortarLookat, e15_mortar_attack_stop, pillbox1_door, pillbox2_door, stop magic bullet shield, pillboxfence, DT_AI_node1, DT_AI_1, DT_AI_node2, DT_AI_2, DT_AI_node3, DT_AI_3, BG_Drag_Hot_Action, dragons_teeth_zone5; calls FUN_00797c10, Scr_HashName, Scr_Wait, ScriptString_FromText, BroLvl_drageeth_GetEntArrayFirst, BroScr_TriggerOff, BroLvl_drageeth_GetEntArrayFirst_CallThread_ent_i_i_KASSPASS, BroScr_Exploder, BroLvl_drageeth_GetNodeByTargetname, BroScr_PlayLevelMusic, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x9221A4, 0x922B94, 0x922210, 0x922B90, 0x922558, 0x922574, 0x922494, 0x9224A4; an SEH frame
void BroLvl_drageeth_Wait_79ED20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0079ED20 push 0xFFFFFFFF
    Push(c, 0x36ABD4u);  // 0079ED22 push 0x36ABD4
    c.eax = R32(c.fs_base);  // 0079ED27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079ED2D push eax
    W32(c.fs_base, c.esp);  // 0079ED2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0079ED35 sub esp, 0x28
    LoadSS(c, 0, R32(0x8231E8u));  // 0079ED38 movss xmm0, dword ptr [0x008231E8]
    c.eax = R32(0x9220D8u);  // 0079ED40 mov eax, [0x009220D8]
    LoadSS(c, 1, R32(0x83EC84u));  // 0079ED45 movss xmm1, dword ptr [0x0083EC84]
    Push(c, c.ebp);  // 0079ED4D push ebp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0079ED4E movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x8231E4u));  // 0079ED54 movss xmm0, dword ptr [0x008231E4]
    Push(c, c.esi);  // 0079ED5C push esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0079ED5D movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83EE48u));  // 0079ED63 movss xmm0, dword ptr [0x0083EE48]
    Push(c, c.edi);  // 0079ED6B push edi
    W32(c.eax + 0x938u, 0x10u);  // 0079ED6C mov dword ptr [eax+0x938], 0x10
    c.eax = R32(0x9220D8u);  // 0079ED76 mov eax, [0x009220D8]
    c.edi = 0u;  // 0079ED7B xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0079ED7F movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 0079ED85 xorps xmm0, xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0079ED88 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0079ED8E movss [esp+0x20], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0079ED94 movss [esp+0x24], xmm0
    if (ua != ub) {  // 0079ED9A jz 0x0079EDA1
        c.ecx = c.eax + 0x4u;  // 0079ED9C lea ecx, [eax+0x04]
        goto loc_0079EDA3;  // 0079ED9F jmp 0x0079EDA3
    }
    c.ecx = 0u;  // 0079EDA1 xor ecx, ecx
loc_0079EDA3:
    c.esp = c.esp - 0xCu;  // 0079EDA3 sub esp, 0x0C
    c.eax = c.esp;  // 0079EDA6 mov eax, esp
    W32(c.eax, c.edi);  // 0079EDA8 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 0079EDAA mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 0079EDAD mov [eax+0x08], edi
    W32(c.esp + 0x1Cu, c.esp);  // 0079EDB0 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0079EDB4 push ecx
    c.eax = c.esp;  // 0079EDB5 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0079EDB7 mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x2Cu);  // 0079EDBA mov eax, [esp+0x2C]
    W32(c.esp + 0x20u, c.esp);  // 0079EDBE mov [esp+0x20], esp
    c.esp = c.esp - 0xCu;  // 0079EDC2 sub esp, 0x0C
    c.edx = c.esp;  // 0079EDC5 mov edx, esp
    W32(c.edx, c.eax);  // 0079EDC7 mov [edx], eax
    c.eax = R32(c.esp + 0x3Cu);  // 0079EDC9 mov eax, [esp+0x3C]
    W32(c.edx + 0x4u, c.eax);  // 0079EDCD mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x40u);  // 0079EDD0 mov eax, [esp+0x40]
    W32(c.edx + 0x8u, c.eax);  // 0079EDD4 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x44u);  // 0079EDD7 mov eax, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 0079EDDB sub esp, 0x0C
    c.edx = c.esp;  // 0079EDDE mov edx, esp
    W32(c.edx, c.eax);  // 0079EDE0 mov [edx], eax
    c.eax = R32(c.esp + 0x54u);  // 0079EDE2 mov eax, [esp+0x54]
    W32(c.edx + 0x4u, c.eax);  // 0079EDE6 mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x58u);  // 0079EDE9 mov eax, [esp+0x58]
    Push(c, c.ecx);  // 0079EDED push ecx
    c.ecx = R32(c.ecx);  // 0079EDEE mov ecx, [ecx]
    W32(c.edx + 0x8u, c.eax);  // 0079EDF0 mov [edx+0x08], eax
    c.eax = c.esp;  // 0079EDF3 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0079EDF5 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 0079EDF9 mov [eax], ecx
    CallAt(c, 0x00797C10, 0x0079EE00);  // 0079EDFB call 0x00797C10
    c.eax = R32(0x9220D8u);  // 0079EE00 mov eax, [0x009220D8]
    c.esp = c.esp + 0x2Cu;  // 0079EE05 add esp, 0x2C
    if (c.eax != c.edi) {  // 0079EE0A jz 0x0079EE11
        c.eax = c.eax + 0x4u;  // 0079EE0C add eax, 0x04
        goto loc_0079EE13;  // 0079EE0F jmp 0x0079EE13
    }
    c.eax = 0u;  // 0079EE11 xor eax, eax
loc_0079EE13:
    c.esi = R32(c.eax);  // 0079EE13 mov esi, [eax]
    Push(c, 0xCu);  // 0079EE15 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079EE1D);  // 0079EE17 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079EE1D add esp, 0x04
    if (c.eax != c.edi) {  // 0079EE22 jz 0x0079EE36
        W32(c.eax, 0x7F5BA0u);  // 0079EE24 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79E0B0u);  // 0079EE2A mov dword ptr [eax+0x04], 0x79E0B0
        W32(c.eax + 0x8u, c.esi);  // 0079EE31 mov [eax+0x08], esi
        goto loc_0079EE38;  // 0079EE34 jmp 0x0079EE38
    }
    c.eax = 0u;  // 0079EE36 xor eax, eax
loc_0079EE38:
    Push(c, c.edi);  // 0079EE38 push edi
    Push(c, c.eax);  // 0079EE39 push eax
    Push(c, c.esi);  // 0079EE3A push esi
    Push(c, c.edi);  // 0079EE3B push edi
    Push(c, c.edi);  // 0079EE3C push edi
    Push(c, c.edi);  // 0079EE3D push edi
    CallAt(c, R32(0x92216Cu), 0x0079EE44);  // 0079EE3E call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079EE44 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079EE49 add esp, 0x18
    if (c.eax != c.edi) {  // 0079EE4E jz 0x0079EE55
        c.esi = c.eax + 0x4u;  // 0079EE50 lea esi, [eax+0x04]
        goto loc_0079EE57;  // 0079EE53 jmp 0x0079EE57
    }
    c.esi = 0u;  // 0079EE55 xor esi, esi
loc_0079EE57:
    c.edx = c.esp + 0x10u;  // 0079EE57 lea edx, [esp+0x10]
    Push(c, 0x82281Cu);  // 0079EE5B push 0x82281C
    Push(c, c.edx);  // 0079EE60 push edx
    CallAt(c, 0x0011D890, 0x0079EE66);  // 0079EE61 call 0x0011D890
    c.eax = R32(c.eax);  // 0079EE66 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0079EE68 mov ecx, [esi]
    Push(c, c.eax);  // 0079EE6A push eax
    Push(c, c.ecx);  // 0079EE6B push ecx
    CallAt(c, R32(0x9221A4u), 0x0079EE72);  // 0079EE6C call [0x009221A4]
    Push(c, 0x3E800000u);  // 0079EE72 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0079EE7C);  // 0079EE77 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 0079EE7C mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0079EE81 add esp, 0x14
    if (c.eax != c.edi) {  // 0079EE86 jz 0x0079EE8D
        c.esi = c.eax + 0x4u;  // 0079EE88 lea esi, [eax+0x04]
        goto loc_0079EE8F;  // 0079EE8B jmp 0x0079EE8F
    }
    c.esi = 0u;  // 0079EE8D xor esi, esi
loc_0079EE8F:
    c.eax = c.esp + 0x10u;  // 0079EE8F lea eax, [esp+0x10]
    Push(c, 0x823090u);  // 0079EE93 push 0x823090
    Push(c, c.eax);  // 0079EE98 push eax
    CallAt(c, 0x0011D890, 0x0079EE9E);  // 0079EE99 call 0x0011D890
    c.eax = R32(c.eax);  // 0079EE9E mov eax, [eax]
    c.ecx = R32(c.esi);  // 0079EEA0 mov ecx, [esi]
    Push(c, c.eax);  // 0079EEA2 push eax
    Push(c, c.ecx);  // 0079EEA3 push ecx
    CallAt(c, R32(0x9221A4u), 0x0079EEAA);  // 0079EEA4 call [0x009221A4]
    Push(c, 0x3E800000u);  // 0079EEAA push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0079EEB4);  // 0079EEAF call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 0079EEB4 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0079EEB9 add esp, 0x14
    if (c.eax != c.edi) {  // 0079EEBE jz 0x0079EEC5
        c.esi = c.eax + 0x4u;  // 0079EEC0 lea esi, [eax+0x04]
        goto loc_0079EEC7;  // 0079EEC3 jmp 0x0079EEC7
    }
    c.esi = 0u;  // 0079EEC5 xor esi, esi
loc_0079EEC7:
    c.ecx = c.esp + 0x10u;  // 0079EEC7 lea ecx, [esp+0x10]
    Push(c, 0x823078u);  // 0079EECB push 0x823078
    Push(c, c.ecx);  // 0079EED0 push ecx
    CallAt(c, 0x0011D890, 0x0079EED6);  // 0079EED1 call 0x0011D890
    c.eax = R32(c.eax);  // 0079EED6 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0079EED8 mov ecx, [esi]
    Push(c, c.eax);  // 0079EEDA push eax
    Push(c, c.ecx);  // 0079EEDB push ecx
    CallAt(c, R32(0x9221A4u), 0x0079EEE2);  // 0079EEDC call [0x009221A4]
    Push(c, 0x3E800000u);  // 0079EEE2 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0079EEEC);  // 0079EEE7 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 0079EEEC mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0079EEF1 add esp, 0x14
    if (c.eax != c.edi) {  // 0079EEF6 jz 0x0079EEFD
        c.esi = c.eax + 0x4u;  // 0079EEF8 lea esi, [eax+0x04]
        goto loc_0079EEFF;  // 0079EEFB jmp 0x0079EEFF
    }
    c.esi = 0u;  // 0079EEFD xor esi, esi
loc_0079EEFF:
    c.edx = c.esp + 0x10u;  // 0079EEFF lea edx, [esp+0x10]
    Push(c, 0x822214u);  // 0079EF03 push 0x822214
    Push(c, c.edx);  // 0079EF08 push edx
    CallAt(c, 0x0011D890, 0x0079EF0E);  // 0079EF09 call 0x0011D890
    c.eax = R32(c.eax);  // 0079EF0E mov eax, [eax]
    c.ecx = R32(c.esi);  // 0079EF10 mov ecx, [esi]
    Push(c, c.eax);  // 0079EF12 push eax
    Push(c, c.ecx);  // 0079EF13 push ecx
    CallAt(c, R32(0x9221A4u), 0x0079EF1A);  // 0079EF14 call [0x009221A4]
    Push(c, 0x3E800000u);  // 0079EF1A push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0079EF24);  // 0079EF1F call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 0079EF24 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0079EF29 add esp, 0x14
    if (c.eax != c.edi) {  // 0079EF2E jz 0x0079EF35
        c.esi = c.eax + 0x4u;  // 0079EF30 lea esi, [eax+0x04]
        goto loc_0079EF37;  // 0079EF33 jmp 0x0079EF37
    }
    c.esi = 0u;  // 0079EF35 xor esi, esi
loc_0079EF37:
    c.eax = c.esp + 0x10u;  // 0079EF37 lea eax, [esp+0x10]
    Push(c, 0x82222Cu);  // 0079EF3B push 0x82222C
    Push(c, c.eax);  // 0079EF40 push eax
    CallAt(c, 0x0011D890, 0x0079EF46);  // 0079EF41 call 0x0011D890
    c.eax = R32(c.eax);  // 0079EF46 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0079EF48 mov ecx, [esi]
    Push(c, c.eax);  // 0079EF4A push eax
    Push(c, c.ecx);  // 0079EF4B push ecx
    CallAt(c, R32(0x9221A4u), 0x0079EF52);  // 0079EF4C call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0079EF52 add esp, 0x0C
    c.ecx = c.esp;  // 0079EF55 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079EF57 mov [esp+0x14], esp
    Push(c, 0x822E8Cu);  // 0079EF5B push 0x822E8C
    CallAt(c, 0x0011EB50, 0x0079EF65);  // 0079EF60 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0079EF65 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0079EF69 push ecx
    CallAt(c, 0x007942F0, 0x0079EF6F);  // 0079EF6A call 0x007942F0
    c.edx = R32(c.esp + 0x18u);  // 0079EF6F mov edx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0079EF73 add esp, 0x04
    c.eax = c.esp;  // 0079EF76 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079EF78 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079EF7C mov [eax], edx
    CallAt(c, 0x0019B830, 0x0079EF83);  // 0079EF7E call 0x0019B830
    c.ecx = c.esp;  // 0079EF83 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0079EF85 mov [esp+0x18], esp
    Push(c, 0x822604u);  // 0079EF89 push 0x822604
    CallAt(c, 0x0011EB50, 0x0079EF93);  // 0079EF8E call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0079EF93 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0079EF97 push eax
    CallAt(c, 0x007942F0, 0x0079EF9D);  // 0079EF98 call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 0079EF9D mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0079EFA1 add esp, 0x04
    c.eax = c.esp;  // 0079EFA4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079EFA6 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0079EFAA mov [eax], ecx
    CallAt(c, 0x0019B830, 0x0079EFB1);  // 0079EFAC call 0x0019B830
    c.ecx = c.esp;  // 0079EFB1 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0079EFB3 mov [esp+0x18], esp
    Push(c, 0x822E78u);  // 0079EFB7 push 0x822E78
    CallAt(c, 0x0011EB50, 0x0079EFC1);  // 0079EFBC call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0079EFC1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0079EFC5 push edx
    CallAt(c, 0x007942F0, 0x0079EFCB);  // 0079EFC6 call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 0079EFCB mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0079EFCF add esp, 0x04
    c.eax = c.esp;  // 0079EFD2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079EFD4 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0079EFD8 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x0079EFDF);  // 0079EFDA call 0x0019B830
    c.ecx = c.esp;  // 0079EFDF mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0079EFE1 mov [esp+0x18], esp
    Push(c, 0x822E60u);  // 0079EFE5 push 0x822E60
    CallAt(c, 0x0011EB50, 0x0079EFEF);  // 0079EFEA call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0079EFEF lea edx, [esp+0x14]
    Push(c, c.edx);  // 0079EFF3 push edx
    CallAt(c, 0x007942F0, 0x0079EFF9);  // 0079EFF4 call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 0079EFF9 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0079EFFD add esp, 0x04
    c.eax = c.esp;  // 0079F000 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079F002 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0079F006 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x0079F00D);  // 0079F008 call 0x0019B830
    W32(c.esp + 0x18u, c.esp);  // 0079F00D mov [esp+0x18], esp
    c.eax = c.esp;  // 0079F011 mov eax, esp
    Push(c, c.ecx);  // 0079F013 push ecx
    c.ecx = c.esp;  // 0079F014 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0079F016 mov [esp+0x1C], esp
    Push(c, 0x822D88u);  // 0079F01A push 0x822D88
    W32(c.eax, 0x1u);  // 0079F01F mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0079F02A);  // 0079F025 call 0x0011EB50
    CallAt(c, 0x007950B0, 0x0079F02F);  // 0079F02A call 0x007950B0
    c.esp = c.esp + 0x4u;  // 0079F02F add esp, 0x04
    W32(c.esp + 0x18u, c.esp);  // 0079F032 mov [esp+0x18], esp
    c.eax = c.esp;  // 0079F036 mov eax, esp
    Push(c, c.ecx);  // 0079F038 push ecx
    c.ecx = c.esp;  // 0079F039 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0079F03B mov [esp+0x1C], esp
    Push(c, 0x822D78u);  // 0079F03F push 0x822D78
    W32(c.eax, 0x1u);  // 0079F044 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0079F04F);  // 0079F04A call 0x0011EB50
    CallAt(c, 0x007950B0, 0x0079F054);  // 0079F04F call 0x007950B0
    c.edx = R32(0x9220D8u);  // 0079F054 mov edx, [0x009220D8]
    W32(c.edx + 0x910u, 0x1u);  // 0079F05A mov dword ptr [edx+0x910], 0x01
    c.esi = R32(0x9220D8u);  // 0079F064 mov esi, [0x009220D8]
    c.eax = c.esp + 0x1Cu;  // 0079F06A lea eax, [esp+0x1C]
    Push(c, 0x7F64F4u);  // 0079F06E push 0x7F64F4
    Push(c, c.eax);  // 0079F073 push eax
    c.esi = c.esi + 0x854u;  // 0079F074 add esi, 0x854
    CallAt(c, 0x0011D890, 0x0079F07F);  // 0079F07A call 0x0011D890
    c.eax = R32(c.eax);  // 0079F07F mov eax, [eax]
    c.esi = R32(c.esi);  // 0079F081 mov esi, [esi]
    Push(c, c.eax);  // 0079F083 push eax
    Push(c, c.esi);  // 0079F084 push esi
    CallAt(c, R32(0x9221A4u), 0x0079F08B);  // 0079F085 call [0x009221A4]
    c.ecx = R32(0x9220D8u);  // 0079F08B mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x854u);  // 0079F091 mov edx, [ecx+0x854]
    Push(c, 0x1u);  // 0079F097 push 0x01
    Push(c, c.edx);  // 0079F099 push edx
    CallAt(c, R32(0x922B94u), 0x0079F0A0);  // 0079F09A call [0x00922B94]
    c.eax = R32(0x9220D8u);  // 0079F0A0 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x854u);  // 0079F0A5 mov eax, [eax+0x854]
    Push(c, c.eax);  // 0079F0AB push eax
    CallAt(c, R32(0x922210u), 0x0079F0B2);  // 0079F0AC call [0x00922210]
    c.esp = c.esp + 0x24u;  // 0079F0B2 add esp, 0x24
    if (c.eax != 0) {  // 0079F0B7 jz 0x0079F114
        LoadSS(c, 0, R32(0x922EB8u));  // 0079F0B9 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(0x9220D8u);  // 0079F0C1 mov ecx, [0x009220D8]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0079F0C7 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0079F0CD movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0079F0D3 movss [esp+0x30], xmm0
        c.edx = R32(c.ecx + 0x854u);  // 0079F0D9 mov edx, [ecx+0x854]
        Push(c, c.edx);  // 0079F0DF push edx
        CallAt(c, R32(0x922B90u), 0x0079F0E6);  // 0079F0E0 call [0x00922B90]
        c.eax = c.eax + 0x64u;  // 0079F0E6 add eax, 0x64
        W32(c.esp + 0x14u, c.eax);  // 0079F0E9 mov [esp+0x14], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0079F0ED fild [esp+0x14]
        c.eax = R32(0x9220D8u);  // 0079F0F1 mov eax, [0x009220D8]
        c.eax = R32(c.eax + 0x854u);  // 0079F0F6 mov eax, [eax+0x854]
        c.ecx = c.esp + 0x2Cu;  // 0079F0FC lea ecx, [esp+0x2C]
        FstpF(c, c.esp + 0x14u);  // 0079F100 fstp [esp+0x14]
        c.edx = R32(c.esp + 0x14u);  // 0079F104 mov edx, [esp+0x14]
        Push(c, c.ecx);  // 0079F108 push ecx
        Push(c, c.edx);  // 0079F109 push edx
        Push(c, c.eax);  // 0079F10A push eax
        CallAt(c, R32(0x922558u), 0x0079F111);  // 0079F10B call [0x00922558]
        c.esp = c.esp + 0x10u;  // 0079F111 add esp, 0x10
    }
    Push(c, c.ecx);  // 0079F114 push ecx
    c.ecx = c.esp;  // 0079F115 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0079F117 mov [esp+0x18], esp
    Push(c, 0x822618u);  // 0079F11B push 0x822618
    CallAt(c, 0x0011EB50, 0x0079F125);  // 0079F120 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0079F125 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0079F129 push eax
    CallAt(c, 0x007942F0, 0x0079F12F);  // 0079F12A call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 0079F12F mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 0079F133 push ecx
    CallAt(c, R32(0x922574u), 0x0079F13A);  // 0079F134 call [0x00922574]
    c.eax = R32(0x9220D8u);  // 0079F13A mov eax, [0x009220D8]
    c.esp = c.esp + 0xCu;  // 0079F13F add esp, 0x0C
    if (c.eax != c.edi) {  // 0079F144 jz 0x0079F14B
        c.ecx = c.eax + 0x4u;  // 0079F146 lea ecx, [eax+0x04]
        goto loc_0079F14D;  // 0079F149 jmp 0x0079F14D
    }
    c.ecx = 0u;  // 0079F14B xor ecx, ecx
loc_0079F14D:
    Push(c, c.ecx);  // 0079F14D push ecx
    c.eax = c.esp;  // 0079F14E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079F150 mov [esp+0x18], esp
    W32(c.eax, 0x1u);  // 0079F154 mov dword ptr [eax], 0x01
    c.edx = R32(c.ecx);  // 0079F15A mov edx, [ecx]
    Push(c, c.ecx);  // 0079F15C push ecx
    c.eax = c.esp;  // 0079F15D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0079F15F mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0079F163 mov [eax], edx
    CallAt(c, 0x001A9BF0, 0x0079F16A);  // 0079F165 call 0x001A9BF0
    c.eax = R32(0x9220D8u);  // 0079F16A mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079F16F add esp, 0x08
    if (c.eax != c.edi) {  // 0079F174 jz 0x0079F17B
        c.eax = c.eax + 0x4u;  // 0079F176 add eax, 0x04
        goto loc_0079F17D;  // 0079F179 jmp 0x0079F17D
    }
    c.eax = 0u;  // 0079F17B xor eax, eax
loc_0079F17D:
    c.esi = R32(c.eax);  // 0079F17D mov esi, [eax]
    Push(c, 0xCu);  // 0079F17F push 0x0C
    CallAt(c, R32(0x922928u), 0x0079F187);  // 0079F181 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079F187 add esp, 0x04
    if (c.eax != c.edi) {  // 0079F18C jz 0x0079F1A0
        W32(c.eax, 0x7F5BA0u);  // 0079F18E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x798810u);  // 0079F194 mov dword ptr [eax+0x04], 0x798810
        W32(c.eax + 0x8u, c.esi);  // 0079F19B mov [eax+0x08], esi
        goto loc_0079F1A2;  // 0079F19E jmp 0x0079F1A2
    }
    c.eax = 0u;  // 0079F1A0 xor eax, eax
loc_0079F1A2:
    Push(c, c.edi);  // 0079F1A2 push edi
    Push(c, c.eax);  // 0079F1A3 push eax
    Push(c, c.esi);  // 0079F1A4 push esi
    Push(c, c.edi);  // 0079F1A5 push edi
    Push(c, c.edi);  // 0079F1A6 push edi
    Push(c, c.edi);  // 0079F1A7 push edi
    CallAt(c, R32(0x92216Cu), 0x0079F1AE);  // 0079F1A8 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079F1AE mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079F1B3 add esp, 0x18
    if (c.eax != c.edi) {  // 0079F1B8 jz 0x0079F1BF
        c.esi = c.eax + 0x4u;  // 0079F1BA lea esi, [eax+0x04]
        goto loc_0079F1C1;  // 0079F1BD jmp 0x0079F1C1
    }
    c.esi = 0u;  // 0079F1BF xor esi, esi
loc_0079F1C1:
    Push(c, c.ecx);  // 0079F1C1 push ecx
    c.ecx = c.esp;  // 0079F1C2 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0079F1C4 mov [esp+0x18], esp
    Push(c, 0x8231D8u);  // 0079F1C8 push 0x8231D8
    CallAt(c, 0x0011EB50, 0x0079F1D2);  // 0079F1CD call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 0079F1D2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079F1D6 push eax
    CallAt(c, 0x00794360, 0x0079F1DC);  // 0079F1D7 call 0x00794360
    c.esp = c.esp + 0x4u;  // 0079F1DC add esp, 0x04
    c.ecx = c.esp;  // 0079F1DF mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079F1E1 mov [esp+0x14], esp
    Push(c, 0x8231D0u);  // 0079F1E5 push 0x8231D0
    c.edi = c.eax;  // 0079F1EA mov edi, eax
    CallAt(c, 0x0011EB50, 0x0079F1F1);  // 0079F1EC call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 0079F1F1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0079F1F5 push ecx
    CallAt(c, 0x007942F0, 0x0079F1FB);  // 0079F1F6 call 0x007942F0
    c.esi = R32(c.esi);  // 0079F1FB mov esi, [esi]
    Push(c, 0x14u);  // 0079F1FD push 0x14
    c.ebp = c.eax;  // 0079F1FF mov ebp, eax
    CallAt(c, R32(0x922928u), 0x0079F207);  // 0079F201 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0079F207 add esp, 0x0C
    if (c.eax != 0) {  // 0079F20C jz 0x0079F22B
        W32(c.eax, 0x81A3A8u);  // 0079F20E mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x792C90u);  // 0079F214 mov dword ptr [eax+0x04], 0x792C90
        W32(c.eax + 0x8u, c.esi);  // 0079F21B mov [eax+0x08], esi
        c.edx = R32(c.ebp);  // 0079F21E mov edx, [ebp]
        W32(c.eax + 0xCu, c.edx);  // 0079F221 mov [eax+0x0C], edx
        c.ecx = R32(c.edi);  // 0079F224 mov ecx, [edi]
        W32(c.eax + 0x10u, c.ecx);  // 0079F226 mov [eax+0x10], ecx
        goto loc_0079F22D;  // 0079F229 jmp 0x0079F22D
    }
    c.eax = 0u;  // 0079F22B xor eax, eax
loc_0079F22D:
    Push(c, 0x0u);  // 0079F22D push 0x00
    Push(c, c.eax);  // 0079F22F push eax
    Push(c, c.esi);  // 0079F230 push esi
    Push(c, 0x0u);  // 0079F231 push 0x00
    Push(c, 0x0u);  // 0079F233 push 0x00
    Push(c, 0x0u);  // 0079F235 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079F23D);  // 0079F237 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079F23D mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079F242 add esp, 0x18
    if (c.eax != 0) {  // 0079F247 jz 0x0079F24E
        c.esi = c.eax + 0x4u;  // 0079F249 lea esi, [eax+0x04]
        goto loc_0079F250;  // 0079F24C jmp 0x0079F250
    }
    c.esi = 0u;  // 0079F24E xor esi, esi
loc_0079F250:
    Push(c, c.ecx);  // 0079F250 push ecx
    c.ecx = c.esp;  // 0079F251 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0079F253 mov [esp+0x1C], esp
    Push(c, 0x8231C4u);  // 0079F257 push 0x8231C4
    CallAt(c, 0x0011EB50, 0x0079F261);  // 0079F25C call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 0079F261 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0079F265 push edx
    CallAt(c, 0x00794360, 0x0079F26B);  // 0079F266 call 0x00794360
    c.esp = c.esp + 0x4u;  // 0079F26B add esp, 0x04
    c.ecx = c.esp;  // 0079F26E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0079F270 mov [esp+0x18], esp
    Push(c, 0x8231BCu);  // 0079F274 push 0x8231BC
    c.edi = c.eax;  // 0079F279 mov edi, eax
    CallAt(c, 0x0011EB50, 0x0079F280);  // 0079F27B call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0079F280 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0079F284 push eax
    CallAt(c, 0x007942F0, 0x0079F28A);  // 0079F285 call 0x007942F0
    c.esi = R32(c.esi);  // 0079F28A mov esi, [esi]
    Push(c, 0x14u);  // 0079F28C push 0x14
    c.ebp = c.eax;  // 0079F28E mov ebp, eax
    CallAt(c, R32(0x922928u), 0x0079F296);  // 0079F290 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0079F296 add esp, 0x0C
    if (c.eax != 0) {  // 0079F29B jz 0x0079F2BA
        W32(c.eax, 0x81A3A8u);  // 0079F29D mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x792C90u);  // 0079F2A3 mov dword ptr [eax+0x04], 0x792C90
        W32(c.eax + 0x8u, c.esi);  // 0079F2AA mov [eax+0x08], esi
        c.ecx = R32(c.ebp);  // 0079F2AD mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 0079F2B0 mov [eax+0x0C], ecx
        c.edx = R32(c.edi);  // 0079F2B3 mov edx, [edi]
        W32(c.eax + 0x10u, c.edx);  // 0079F2B5 mov [eax+0x10], edx
        goto loc_0079F2BC;  // 0079F2B8 jmp 0x0079F2BC
    }
    c.eax = 0u;  // 0079F2BA xor eax, eax
loc_0079F2BC:
    Push(c, 0x0u);  // 0079F2BC push 0x00
    Push(c, c.eax);  // 0079F2BE push eax
    Push(c, c.esi);  // 0079F2BF push esi
    Push(c, 0x0u);  // 0079F2C0 push 0x00
    Push(c, 0x0u);  // 0079F2C2 push 0x00
    Push(c, 0x0u);  // 0079F2C4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079F2CC);  // 0079F2C6 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079F2CC mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079F2D1 add esp, 0x18
    if (c.eax != 0) {  // 0079F2D6 jz 0x0079F2DD
        c.esi = c.eax + 0x4u;  // 0079F2D8 lea esi, [eax+0x04]
        goto loc_0079F2DF;  // 0079F2DB jmp 0x0079F2DF
    }
    c.esi = 0u;  // 0079F2DD xor esi, esi
loc_0079F2DF:
    Push(c, c.ecx);  // 0079F2DF push ecx
    c.ecx = c.esp;  // 0079F2E0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0079F2E2 mov [esp+0x1C], esp
    Push(c, 0x8231B0u);  // 0079F2E6 push 0x8231B0
    CallAt(c, 0x0011EB50, 0x0079F2F0);  // 0079F2EB call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0079F2F0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0079F2F4 push eax
    CallAt(c, 0x00794360, 0x0079F2FA);  // 0079F2F5 call 0x00794360
    c.esp = c.esp + 0x4u;  // 0079F2FA add esp, 0x04
    c.ecx = c.esp;  // 0079F2FD mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0079F2FF mov [esp+0x18], esp
    Push(c, 0x8231A8u);  // 0079F303 push 0x8231A8
    c.edi = c.eax;  // 0079F308 mov edi, eax
    CallAt(c, 0x0011EB50, 0x0079F30F);  // 0079F30A call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0079F30F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0079F313 push ecx
    CallAt(c, 0x007942F0, 0x0079F319);  // 0079F314 call 0x007942F0
    c.esi = R32(c.esi);  // 0079F319 mov esi, [esi]
    Push(c, 0x14u);  // 0079F31B push 0x14
    c.ebp = c.eax;  // 0079F31D mov ebp, eax
    CallAt(c, R32(0x922928u), 0x0079F325);  // 0079F31F call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0079F325 add esp, 0x0C
    if (c.eax != 0) {  // 0079F32A jz 0x0079F349
        W32(c.eax, 0x81A3A8u);  // 0079F32C mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x792C90u);  // 0079F332 mov dword ptr [eax+0x04], 0x792C90
        W32(c.eax + 0x8u, c.esi);  // 0079F339 mov [eax+0x08], esi
        c.edx = R32(c.ebp);  // 0079F33C mov edx, [ebp]
        W32(c.eax + 0xCu, c.edx);  // 0079F33F mov [eax+0x0C], edx
        c.ecx = R32(c.edi);  // 0079F342 mov ecx, [edi]
        W32(c.eax + 0x10u, c.ecx);  // 0079F344 mov [eax+0x10], ecx
        goto loc_0079F34B;  // 0079F347 jmp 0x0079F34B
    }
    c.eax = 0u;  // 0079F349 xor eax, eax
loc_0079F34B:
    Push(c, 0x0u);  // 0079F34B push 0x00
    Push(c, c.eax);  // 0079F34D push eax
    Push(c, c.esi);  // 0079F34E push esi
    Push(c, 0x0u);  // 0079F34F push 0x00
    Push(c, 0x0u);  // 0079F351 push 0x00
    Push(c, 0x0u);  // 0079F353 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079F35B);  // 0079F355 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0079F35B add esp, 0x14
    c.ecx = c.esp;  // 0079F35E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0079F360 mov [esp+0x1C], esp
    Push(c, 0x8224E0u);  // 0079F364 push 0x8224E0
    CallAt(c, 0x0011EB50, 0x0079F36E);  // 0079F369 call 0x0011EB50
    CallAt(c, 0x00182670, 0x0079F373);  // 0079F36E call 0x00182670
    c.esp = c.esp + 0x4u;  // 0079F373 add esp, 0x04
    Push(c, 0x8226CCu);  // 0079F376 push 0x8226CC
    c.ecx = c.esp + 0x10u;  // 0079F37B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0079F384);  // 0079F37F call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0079F384 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0079F388 push edx
    W32(c.esp + 0x40u, 0x0u);  // 0079F389 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x922494u), 0x0079F397);  // 0079F391 call [0x00922494]
    Push(c, 0xBF800000u);  // 0079F397 push 0xBF800000
    Push(c, c.eax);  // 0079F39C push eax
    CallAt(c, R32(0x9224A4u), 0x0079F3A3);  // 0079F39D call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0079F3A3 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0079F3A6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0079F3AA mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079F3B7);  // 0079F3B2 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 0079F3B7 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0079F3BB pop edi
    c.esi = Pop(c);  // 0079F3BC pop esi
    W32(c.fs_base, c.ecx);  // 0079F3BD mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0079F3C4 pop ebp
    c.esp = c.esp + 0x34u;  // 0079F3C5 add esp, 0x34
    return Ret(c);  // 0079F3C8 ret
}

// BroLvl_drageeth_WaitOnObject_7A3FF0 (007A3FF0): the texts dragons_teeth_zone5, stop magic bullet shield, objective_13_complete, objective_14_complete, objective_14a_complete, objective_15a_complete, objective_15_complete, objective_16_complete, ShutDownDT, bunker2_doortrig, bunker1trig, bunker2trig, bunker3trig, bunker4trig, bunker5trig, bunker6trig, bunker7trig, bunker8trig, bunker9trig, bunker1_door, bunker2_door, BG_Drag_Snow_int2, r_znear, final_IGC_trig; calls FUN_00797c10, ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, Scr_HashName, Scr_Wait, BroLvl_drageeth_GetEntArrayFirst, BroScr_TriggerOff, BroScr_Exploder, BroLvl_drageeth_GetEntArrayFirst_CallThread_ent_i_i_KASSPASS, BroScr_PlayLevelMusic; the script interface's 0x922494, 0x922928, 0x92216C, 0x9221A4, 0x922B94, 0x922210, 0x922B90, 0x922558, 0x9222E4, 0x922A08, 0x922A10; an SEH frame
void BroLvl_drageeth_WaitOnObject_7A3FF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007A3FF0 push 0xFFFFFFFF
    Push(c, 0x36AD3Eu);  // 007A3FF2 push 0x36AD3E
    c.eax = R32(c.fs_base);  // 007A3FF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A3FFD push eax
    W32(c.fs_base, c.esp);  // 007A3FFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 007A4005 sub esp, 0x30
    LoadSS(c, 0, R32(0x823318u));  // 007A4008 movss xmm0, dword ptr [0x00823318]
    c.eax = R32(0x9220D8u);  // 007A4010 mov eax, [0x009220D8]
    LoadSS(c, 1, R32(0x83EC84u));  // 007A4015 movss xmm1, dword ptr [0x0083EC84]
    Push(c, c.ebx);  // 007A401D push ebx
    Push(c, c.ebp);  // 007A401E push ebp
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007A401F movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x823314u));  // 007A4025 movss xmm0, dword ptr [0x00823314]
    Push(c, c.esi);  // 007A402D push esi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007A402E movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x823310u));  // 007A4034 movss xmm0, dword ptr [0x00823310]
    Push(c, c.edi);  // 007A403C push edi
    W32(c.eax + 0x938u, 0x11u);  // 007A403D mov dword ptr [eax+0x938], 0x11
    c.eax = R32(0x9220D8u);  // 007A4047 mov eax, [0x009220D8]
    c.edi = 0u;  // 007A404C xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007A4050 movss [esp+0x24], xmm0
    c.xmm[0] = X86Xmm{};  // 007A4056 xorps xmm0, xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007A4059 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 007A405F movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 007A4065 movss [esp+0x30], xmm0
    if (ua != ub) {  // 007A406B jz 0x007A4072
        c.ecx = c.eax + 0x4u;  // 007A406D lea ecx, [eax+0x04]
        goto loc_007A4074;  // 007A4070 jmp 0x007A4074
    }
    c.ecx = 0u;  // 007A4072 xor ecx, ecx
loc_007A4074:
    c.ebx = R32(c.esp + 0x28u);  // 007A4074 mov ebx, [esp+0x28]
    c.ebp = R32(c.esp + 0x2Cu);  // 007A4078 mov ebp, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 007A407C sub esp, 0x0C
    c.eax = c.esp;  // 007A407F mov eax, esp
    W32(c.eax, c.edi);  // 007A4081 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 007A4083 mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 007A4086 mov [eax+0x08], edi
    c.edx = 0u;  // 007A4089 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 007A408B mov dl, byte ptr [0x00922ED0]
    W32(c.esp + 0x1Cu, c.esp);  // 007A4091 mov [esp+0x1C], esp
    Push(c, c.edx);  // 007A4095 push edx
    c.edx = R32(c.esp + 0x40u);  // 007A4096 mov edx, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 007A409A sub esp, 0x0C
    c.eax = c.esp;  // 007A409D mov eax, esp
    W32(c.eax, c.ebx);  // 007A409F mov [eax], ebx
    W32(c.eax + 0x4u, c.ebp);  // 007A40A1 mov [eax+0x04], ebp
    W32(c.eax + 0x8u, c.edx);  // 007A40A4 mov [eax+0x08], edx
    c.edx = R32(c.esp + 0x38u);  // 007A40A7 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 007A40AB sub esp, 0x0C
    c.eax = c.esp;  // 007A40AE mov eax, esp
    W32(c.eax, c.edx);  // 007A40B0 mov [eax], edx
    c.edx = R32(c.esp + 0x48u);  // 007A40B2 mov edx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 007A40B6 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x4Cu);  // 007A40B9 mov edx, [esp+0x4C]
    Push(c, c.ecx);  // 007A40BD push ecx
    c.ecx = R32(c.ecx);  // 007A40BE mov ecx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 007A40C0 mov [eax+0x08], edx
    c.eax = c.esp;  // 007A40C3 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 007A40C5 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 007A40C9 mov [eax], ecx
    CallAt(c, 0x00797C10, 0x007A40D0);  // 007A40CB call 0x00797C10
    c.edx = R32(0x9220D8u);  // 007A40D0 mov edx, [0x009220D8]
    c.esp = c.esp + 0x2Cu;  // 007A40D6 add esp, 0x2C
    Push(c, 0x8226CCu);  // 007A40D9 push 0x8226CC
    c.ecx = c.esp + 0x14u;  // 007A40DE lea ecx, [esp+0x14]
    W32(c.edx + 0x944u, 0x1u);  // 007A40E2 mov dword ptr [edx+0x944], 0x01
    CallAt(c, 0x0011EB50, 0x007A40F1);  // 007A40EC call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 007A40F1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A40F5 push eax
    W32(c.esp + 0x4Cu, c.edi);  // 007A40F6 mov [esp+0x4C], edi
    CallAt(c, R32(0x922494u), 0x007A4100);  // 007A40FA call [0x00922494]
    c.esp = c.esp + 0x4u;  // 007A4100 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 007A4103 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 007A4107 mov esi, eax
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 007A4109 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A4116);  // 007A4111 call 0x0011D640
    Push(c, c.esi);  // 007A4116 push esi
    CallAt(c, 0x0011E780, 0x007A411C);  // 007A4117 call 0x0011E780
    c.eax = R32(0x9220D8u);  // 007A411C mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 007A4121 add esp, 0x04
    if (c.eax != c.edi) {  // 007A4126 jz 0x007A412D
        c.eax = c.eax + 0x4u;  // 007A4128 add eax, 0x04
        goto loc_007A412F;  // 007A412B jmp 0x007A412F
    }
    c.eax = 0u;  // 007A412D xor eax, eax
loc_007A412F:
    c.esi = R32(c.eax);  // 007A412F mov esi, [eax]
    Push(c, 0xCu);  // 007A4131 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A4139);  // 007A4133 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A4139 add esp, 0x04
    if (c.eax != c.edi) {  // 007A413E jz 0x007A4152
        W32(c.eax, 0x7F5BA0u);  // 007A4140 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7A3D10u);  // 007A4146 mov dword ptr [eax+0x04], 0x7A3D10
        W32(c.eax + 0x8u, c.esi);  // 007A414D mov [eax+0x08], esi
        goto loc_007A4154;  // 007A4150 jmp 0x007A4154
    }
    c.eax = 0u;  // 007A4152 xor eax, eax
loc_007A4154:
    Push(c, c.edi);  // 007A4154 push edi
    Push(c, c.eax);  // 007A4155 push eax
    Push(c, c.esi);  // 007A4156 push esi
    Push(c, c.edi);  // 007A4157 push edi
    Push(c, c.edi);  // 007A4158 push edi
    Push(c, c.edi);  // 007A4159 push edi
    CallAt(c, R32(0x92216Cu), 0x007A4160);  // 007A415A call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A4160 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A4165 add esp, 0x18
    if (c.eax != c.edi) {  // 007A416A jz 0x007A4171
        c.eax = c.eax + 0x4u;  // 007A416C add eax, 0x04
        goto loc_007A4173;  // 007A416F jmp 0x007A4173
    }
    c.eax = 0u;  // 007A4171 xor eax, eax
loc_007A4173:
    c.esi = R32(c.eax);  // 007A4173 mov esi, [eax]
    Push(c, 0xCu);  // 007A4175 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A417D);  // 007A4177 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A417D add esp, 0x04
    if (c.eax != c.edi) {  // 007A4182 jz 0x007A4196
        W32(c.eax, 0x7F5BA0u);  // 007A4184 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79DE00u);  // 007A418A mov dword ptr [eax+0x04], 0x79DE00
        W32(c.eax + 0x8u, c.esi);  // 007A4191 mov [eax+0x08], esi
        goto loc_007A4198;  // 007A4194 jmp 0x007A4198
    }
    c.eax = 0u;  // 007A4196 xor eax, eax
loc_007A4198:
    Push(c, c.edi);  // 007A4198 push edi
    Push(c, c.eax);  // 007A4199 push eax
    Push(c, c.esi);  // 007A419A push esi
    Push(c, c.edi);  // 007A419B push edi
    Push(c, c.edi);  // 007A419C push edi
    Push(c, c.edi);  // 007A419D push edi
    CallAt(c, R32(0x92216Cu), 0x007A41A4);  // 007A419E call [0x0092216C]
    c.ecx = R32(0x9220D8u);  // 007A41A4 mov ecx, [0x009220D8]
    W32(c.ecx + 0x910u, 0x1u);  // 007A41AA mov dword ptr [ecx+0x910], 0x01
    c.esi = R32(0x9220D8u);  // 007A41B4 mov esi, [0x009220D8]
    c.edx = c.esp + 0x28u;  // 007A41BA lea edx, [esp+0x28]
    Push(c, 0x7F64F4u);  // 007A41BE push 0x7F64F4
    Push(c, c.edx);  // 007A41C3 push edx
    c.esi = c.esi + 0x854u;  // 007A41C4 add esi, 0x854
    CallAt(c, 0x0011D890, 0x007A41CF);  // 007A41CA call 0x0011D890
    c.eax = R32(c.eax);  // 007A41CF mov eax, [eax]
    c.esi = R32(c.esi);  // 007A41D1 mov esi, [esi]
    Push(c, c.eax);  // 007A41D3 push eax
    Push(c, c.esi);  // 007A41D4 push esi
    CallAt(c, R32(0x9221A4u), 0x007A41DB);  // 007A41D5 call [0x009221A4]
    c.eax = R32(0x9220D8u);  // 007A41DB mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x854u);  // 007A41E0 mov ecx, [eax+0x854]
    Push(c, 0x1u);  // 007A41E6 push 0x01
    Push(c, c.ecx);  // 007A41E8 push ecx
    CallAt(c, R32(0x922B94u), 0x007A41EF);  // 007A41E9 call [0x00922B94]
    c.edx = R32(0x9220D8u);  // 007A41EF mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x854u);  // 007A41F5 mov eax, [edx+0x854]
    Push(c, c.eax);  // 007A41FB push eax
    CallAt(c, R32(0x922210u), 0x007A4202);  // 007A41FC call [0x00922210]
    c.esp = c.esp + 0x34u;  // 007A4202 add esp, 0x34
    if (c.eax != 0) {  // 007A4207 jz 0x007A4264
        LoadSS(c, 0, R32(0x922EB8u));  // 007A4209 movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(0x9220D8u);  // 007A4211 mov eax, [0x009220D8]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 007A4216 movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007A421C movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007A4222 movss [esp+0x3C], xmm0
        c.ecx = R32(c.eax + 0x854u);  // 007A4228 mov ecx, [eax+0x854]
        Push(c, c.ecx);  // 007A422E push ecx
        CallAt(c, R32(0x922B90u), 0x007A4235);  // 007A422F call [0x00922B90]
        c.edx = R32(0x9220D8u);  // 007A4235 mov edx, [0x009220D8]
        c.eax = c.eax + 0x64u;  // 007A423B add eax, 0x64
        W32(c.esp + 0x14u, c.eax);  // 007A423E mov [esp+0x14], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 007A4242 fild [esp+0x14]
        c.eax = R32(c.edx + 0x854u);  // 007A4246 mov eax, [edx+0x854]
        c.ecx = c.esp + 0x38u;  // 007A424C lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 007A4250 push ecx
        FstpF(c, c.esp + 0x18u);  // 007A4251 fstp [esp+0x18]
        c.edx = R32(c.esp + 0x18u);  // 007A4255 mov edx, [esp+0x18]
        Push(c, c.edx);  // 007A4259 push edx
        Push(c, c.eax);  // 007A425A push eax
        CallAt(c, R32(0x922558u), 0x007A4261);  // 007A425B call [0x00922558]
        c.esp = c.esp + 0x10u;  // 007A4261 add esp, 0x10
    }
    c.eax = R32(0x9220D8u);  // 007A4264 mov eax, [0x009220D8]
    if (c.eax != c.edi) {  // 007A426B jz 0x007A4272
        c.ecx = c.eax + 0x4u;  // 007A426D lea ecx, [eax+0x04]
        goto loc_007A4274;  // 007A4270 jmp 0x007A4274
    }
    c.ecx = 0u;  // 007A4272 xor ecx, ecx
loc_007A4274:
    c.esp = c.esp - 0xCu;  // 007A4274 sub esp, 0x0C
    c.eax = c.esp;  // 007A4277 mov eax, esp
    W32(c.eax, c.edi);  // 007A4279 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 007A427B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 007A427E mov [eax+0x08], edi
    c.eax = 0u;  // 007A4281 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 007A4283 mov al, byte ptr [0x00922ED0]
    W32(c.esp + 0x1Cu, c.esp);  // 007A4288 mov [esp+0x1C], esp
    Push(c, c.eax);  // 007A428C push eax
    c.eax = R32(c.esp + 0x40u);  // 007A428D mov eax, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 007A4291 sub esp, 0x0C
    c.edx = c.esp;  // 007A4294 mov edx, esp
    W32(c.edx, c.ebx);  // 007A4296 mov [edx], ebx
    W32(c.edx + 0x4u, c.ebp);  // 007A4298 mov [edx+0x04], ebp
    W32(c.edx + 0x8u, c.eax);  // 007A429B mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x38u);  // 007A429E mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 007A42A2 sub esp, 0x0C
    c.edx = c.esp;  // 007A42A5 mov edx, esp
    W32(c.edx, c.eax);  // 007A42A7 mov [edx], eax
    c.eax = R32(c.esp + 0x48u);  // 007A42A9 mov eax, [esp+0x48]
    W32(c.edx + 0x4u, c.eax);  // 007A42AD mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x4Cu);  // 007A42B0 mov eax, [esp+0x4C]
    Push(c, c.ecx);  // 007A42B4 push ecx
    c.ecx = R32(c.ecx);  // 007A42B5 mov ecx, [ecx]
    W32(c.edx + 0x8u, c.eax);  // 007A42B7 mov [edx+0x08], eax
    c.eax = c.esp;  // 007A42BA mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 007A42BC mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 007A42C0 mov [eax], ecx
    CallAt(c, 0x00797C10, 0x007A42C7);  // 007A42C2 call 0x00797C10
    c.eax = R32(0x9220D8u);  // 007A42C7 mov eax, [0x009220D8]
    c.esp = c.esp + 0x2Cu;  // 007A42CC add esp, 0x2C
    if (c.eax != c.edi) {  // 007A42D1 jz 0x007A42D8
        c.eax = c.eax + 0x4u;  // 007A42D3 add eax, 0x04
        goto loc_007A42DA;  // 007A42D6 jmp 0x007A42DA
    }
    c.eax = 0u;  // 007A42D8 xor eax, eax
loc_007A42DA:
    c.esi = R32(c.eax);  // 007A42DA mov esi, [eax]
    Push(c, 0xCu);  // 007A42DC push 0x0C
    CallAt(c, R32(0x922928u), 0x007A42E4);  // 007A42DE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A42E4 add esp, 0x04
    if (c.eax != c.edi) {  // 007A42E9 jz 0x007A42FD
        W32(c.eax, 0x7F5BA0u);  // 007A42EB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79E0B0u);  // 007A42F1 mov dword ptr [eax+0x04], 0x79E0B0
        W32(c.eax + 0x8u, c.esi);  // 007A42F8 mov [eax+0x08], esi
        goto loc_007A42FF;  // 007A42FB jmp 0x007A42FF
    }
    c.eax = 0u;  // 007A42FD xor eax, eax
loc_007A42FF:
    Push(c, c.edi);  // 007A42FF push edi
    Push(c, c.eax);  // 007A4300 push eax
    Push(c, c.esi);  // 007A4301 push esi
    Push(c, c.edi);  // 007A4302 push edi
    Push(c, c.edi);  // 007A4303 push edi
    Push(c, c.edi);  // 007A4304 push edi
    CallAt(c, R32(0x92216Cu), 0x007A430B);  // 007A4305 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A430B mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A4310 add esp, 0x18
    if (c.eax != c.edi) {  // 007A4315 jz 0x007A431C
        c.esi = c.eax + 0x4u;  // 007A4317 lea esi, [eax+0x04]
        goto loc_007A431E;  // 007A431A jmp 0x007A431E
    }
    c.esi = 0u;  // 007A431C xor esi, esi
loc_007A431E:
    c.edx = c.esp + 0x10u;  // 007A431E lea edx, [esp+0x10]
    Push(c, 0x82281Cu);  // 007A4322 push 0x82281C
    Push(c, c.edx);  // 007A4327 push edx
    CallAt(c, 0x0011D890, 0x007A432D);  // 007A4328 call 0x0011D890
    c.eax = R32(c.eax);  // 007A432D mov eax, [eax]
    c.ecx = R32(c.esi);  // 007A432F mov ecx, [esi]
    Push(c, c.eax);  // 007A4331 push eax
    Push(c, c.ecx);  // 007A4332 push ecx
    CallAt(c, R32(0x9221A4u), 0x007A4339);  // 007A4333 call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A4339 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A4343);  // 007A433E call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A4343 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A4348 add esp, 0x14
    if (c.eax != c.edi) {  // 007A434D jz 0x007A4354
        c.esi = c.eax + 0x4u;  // 007A434F lea esi, [eax+0x04]
        goto loc_007A4356;  // 007A4352 jmp 0x007A4356
    }
    c.esi = 0u;  // 007A4354 xor esi, esi
loc_007A4356:
    c.eax = c.esp + 0x10u;  // 007A4356 lea eax, [esp+0x10]
    Push(c, 0x823090u);  // 007A435A push 0x823090
    Push(c, c.eax);  // 007A435F push eax
    CallAt(c, 0x0011D890, 0x007A4365);  // 007A4360 call 0x0011D890
    c.eax = R32(c.eax);  // 007A4365 mov eax, [eax]
    c.ecx = R32(c.esi);  // 007A4367 mov ecx, [esi]
    Push(c, c.eax);  // 007A4369 push eax
    Push(c, c.ecx);  // 007A436A push ecx
    CallAt(c, R32(0x9221A4u), 0x007A4371);  // 007A436B call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A4371 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A437B);  // 007A4376 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A437B mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A4380 add esp, 0x14
    if (c.eax != c.edi) {  // 007A4385 jz 0x007A438C
        c.esi = c.eax + 0x4u;  // 007A4387 lea esi, [eax+0x04]
        goto loc_007A438E;  // 007A438A jmp 0x007A438E
    }
    c.esi = 0u;  // 007A438C xor esi, esi
loc_007A438E:
    c.ecx = c.esp + 0x10u;  // 007A438E lea ecx, [esp+0x10]
    Push(c, 0x823078u);  // 007A4392 push 0x823078
    Push(c, c.ecx);  // 007A4397 push ecx
    CallAt(c, 0x0011D890, 0x007A439D);  // 007A4398 call 0x0011D890
    c.eax = R32(c.eax);  // 007A439D mov eax, [eax]
    c.ecx = R32(c.esi);  // 007A439F mov ecx, [esi]
    Push(c, c.eax);  // 007A43A1 push eax
    Push(c, c.ecx);  // 007A43A2 push ecx
    CallAt(c, R32(0x9221A4u), 0x007A43A9);  // 007A43A3 call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A43A9 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A43B3);  // 007A43AE call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A43B3 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A43B8 add esp, 0x14
    if (c.eax != c.edi) {  // 007A43BD jz 0x007A43C4
        c.esi = c.eax + 0x4u;  // 007A43BF lea esi, [eax+0x04]
        goto loc_007A43C6;  // 007A43C2 jmp 0x007A43C6
    }
    c.esi = 0u;  // 007A43C4 xor esi, esi
loc_007A43C6:
    c.edx = c.esp + 0x10u;  // 007A43C6 lea edx, [esp+0x10]
    Push(c, 0x822214u);  // 007A43CA push 0x822214
    Push(c, c.edx);  // 007A43CF push edx
    CallAt(c, 0x0011D890, 0x007A43D5);  // 007A43D0 call 0x0011D890
    c.eax = R32(c.eax);  // 007A43D5 mov eax, [eax]
    c.ecx = R32(c.esi);  // 007A43D7 mov ecx, [esi]
    Push(c, c.eax);  // 007A43D9 push eax
    Push(c, c.ecx);  // 007A43DA push ecx
    CallAt(c, R32(0x9221A4u), 0x007A43E1);  // 007A43DB call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A43E1 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A43EB);  // 007A43E6 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A43EB mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A43F0 add esp, 0x14
    if (c.eax != c.edi) {  // 007A43F5 jz 0x007A43FC
        c.esi = c.eax + 0x4u;  // 007A43F7 lea esi, [eax+0x04]
        goto loc_007A43FE;  // 007A43FA jmp 0x007A43FE
    }
    c.esi = 0u;  // 007A43FC xor esi, esi
loc_007A43FE:
    c.eax = c.esp + 0x10u;  // 007A43FE lea eax, [esp+0x10]
    Push(c, 0x82222Cu);  // 007A4402 push 0x82222C
    Push(c, c.eax);  // 007A4407 push eax
    CallAt(c, 0x0011D890, 0x007A440D);  // 007A4408 call 0x0011D890
    c.eax = R32(c.eax);  // 007A440D mov eax, [eax]
    c.ecx = R32(c.esi);  // 007A440F mov ecx, [esi]
    Push(c, c.eax);  // 007A4411 push eax
    Push(c, c.ecx);  // 007A4412 push ecx
    CallAt(c, R32(0x9221A4u), 0x007A4419);  // 007A4413 call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A4419 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A4423);  // 007A441E call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A4423 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A4428 add esp, 0x14
    if (c.eax != c.edi) {  // 007A442D jz 0x007A4434
        c.esi = c.eax + 0x4u;  // 007A442F lea esi, [eax+0x04]
        goto loc_007A4436;  // 007A4432 jmp 0x007A4436
    }
    c.esi = 0u;  // 007A4434 xor esi, esi
loc_007A4436:
    c.ecx = c.esp + 0x14u;  // 007A4436 lea ecx, [esp+0x14]
    Push(c, 0x8227F4u);  // 007A443A push 0x8227F4
    Push(c, c.ecx);  // 007A443F push ecx
    CallAt(c, 0x0011D890, 0x007A4445);  // 007A4440 call 0x0011D890
    c.eax = R32(c.eax);  // 007A4445 mov eax, [eax]
    c.ecx = R32(c.esi);  // 007A4447 mov ecx, [esi]
    Push(c, c.eax);  // 007A4449 push eax
    Push(c, c.ecx);  // 007A444A push ecx
    CallAt(c, R32(0x9221A4u), 0x007A4451);  // 007A444B call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 007A4451 add esp, 0x0C
    c.ecx = c.esp;  // 007A4454 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007A4456 mov [esp+0x14], esp
    Push(c, 0x823304u);  // 007A445A push 0x823304
    CallAt(c, 0x0011EB50, 0x007A4464);  // 007A445F call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007A4464 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A4468 push edx
    CallAt(c, 0x007942F0, 0x007A446E);  // 007A4469 call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A446E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A4472 add esp, 0x04
    c.eax = c.esp;  // 007A4475 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A4477 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007A447B mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A4482);  // 007A447D call 0x0019B830
    c.ecx = c.esp;  // 007A4482 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A4484 mov [esp+0x1C], esp
    Push(c, 0x8232F0u);  // 007A4488 push 0x8232F0
    CallAt(c, 0x0011EB50, 0x007A4492);  // 007A448D call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007A4492 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A4496 push edx
    CallAt(c, 0x007942F0, 0x007A449C);  // 007A4497 call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A449C mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A44A0 add esp, 0x04
    c.eax = c.esp;  // 007A44A3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A44A5 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007A44A9 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A44B0);  // 007A44AB call 0x0019B830
    c.ecx = c.esp;  // 007A44B0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A44B2 mov [esp+0x1C], esp
    Push(c, 0x8232E4u);  // 007A44B6 push 0x8232E4
    CallAt(c, 0x0011EB50, 0x007A44C0);  // 007A44BB call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007A44C0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A44C4 push edx
    CallAt(c, 0x007942F0, 0x007A44CA);  // 007A44C5 call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A44CA mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A44CE add esp, 0x04
    c.eax = c.esp;  // 007A44D1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A44D3 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007A44D7 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A44DE);  // 007A44D9 call 0x0019B830
    c.ecx = c.esp;  // 007A44DE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A44E0 mov [esp+0x1C], esp
    Push(c, 0x8232D8u);  // 007A44E4 push 0x8232D8
    CallAt(c, 0x0011EB50, 0x007A44EE);  // 007A44E9 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007A44EE lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A44F2 push edx
    CallAt(c, 0x007942F0, 0x007A44F8);  // 007A44F3 call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A44F8 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A44FC add esp, 0x04
    c.eax = c.esp;  // 007A44FF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A4501 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007A4505 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A450C);  // 007A4507 call 0x0019B830
    c.ecx = c.esp;  // 007A450C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A450E mov [esp+0x1C], esp
    Push(c, 0x8232CCu);  // 007A4512 push 0x8232CC
    CallAt(c, 0x0011EB50, 0x007A451C);  // 007A4517 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007A451C lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A4520 push edx
    CallAt(c, 0x007942F0, 0x007A4526);  // 007A4521 call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A4526 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A452A add esp, 0x04
    c.eax = c.esp;  // 007A452D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A452F mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007A4533 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A453A);  // 007A4535 call 0x0019B830
    c.ecx = c.esp;  // 007A453A mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A453C mov [esp+0x1C], esp
    Push(c, 0x8232C0u);  // 007A4540 push 0x8232C0
    CallAt(c, 0x0011EB50, 0x007A454A);  // 007A4545 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007A454A lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A454E push edx
    CallAt(c, 0x007942F0, 0x007A4554);  // 007A454F call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A4554 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A4558 add esp, 0x04
    c.eax = c.esp;  // 007A455B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A455D mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007A4561 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A4568);  // 007A4563 call 0x0019B830
    c.ecx = c.esp;  // 007A4568 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A456A mov [esp+0x1C], esp
    Push(c, 0x8232B4u);  // 007A456E push 0x8232B4
    CallAt(c, 0x0011EB50, 0x007A4578);  // 007A4573 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007A4578 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A457C push edx
    CallAt(c, 0x007942F0, 0x007A4582);  // 007A457D call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A4582 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A4586 add esp, 0x04
    c.eax = c.esp;  // 007A4589 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A458B mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007A458F mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A4596);  // 007A4591 call 0x0019B830
    c.ecx = c.esp;  // 007A4596 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A4598 mov [esp+0x1C], esp
    Push(c, 0x8232A8u);  // 007A459C push 0x8232A8
    CallAt(c, 0x0011EB50, 0x007A45A6);  // 007A45A1 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007A45A6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A45AA push edx
    CallAt(c, 0x007942F0, 0x007A45B0);  // 007A45AB call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A45B0 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A45B4 add esp, 0x04
    c.eax = c.esp;  // 007A45B7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A45B9 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007A45BD mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A45C4);  // 007A45BF call 0x0019B830
    c.ecx = c.esp;  // 007A45C4 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A45C6 mov [esp+0x1C], esp
    Push(c, 0x82329Cu);  // 007A45CA push 0x82329C
    CallAt(c, 0x0011EB50, 0x007A45D4);  // 007A45CF call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007A45D4 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A45D8 push edx
    CallAt(c, 0x007942F0, 0x007A45DE);  // 007A45D9 call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A45DE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A45E2 add esp, 0x04
    c.eax = c.esp;  // 007A45E5 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A45E7 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007A45EB mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A45F2);  // 007A45ED call 0x0019B830
    c.ecx = c.esp;  // 007A45F2 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A45F4 mov [esp+0x1C], esp
    Push(c, 0x823290u);  // 007A45F8 push 0x823290
    CallAt(c, 0x0011EB50, 0x007A4602);  // 007A45FD call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007A4602 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A4606 push edx
    CallAt(c, 0x007942F0, 0x007A460C);  // 007A4607 call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A460C mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A4610 add esp, 0x04
    c.eax = c.esp;  // 007A4613 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A4615 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007A4619 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A4620);  // 007A461B call 0x0019B830
    c.ecx = c.esp;  // 007A4620 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A4622 mov [esp+0x1C], esp
    Push(c, 0x823284u);  // 007A4626 push 0x823284
    CallAt(c, 0x0011EB50, 0x007A4630);  // 007A462B call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007A4630 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A4634 push edx
    CallAt(c, 0x007942F0, 0x007A463A);  // 007A4635 call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A463A mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A463E add esp, 0x04
    c.eax = c.esp;  // 007A4641 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A4643 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007A4647 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A464E);  // 007A4649 call 0x0019B830
    c.eax = R32(0x9220D8u);  // 007A464E mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 007A4653 add esp, 0x04
    if (c.eax != c.edi) {  // 007A4658 jz 0x007A465D
        c.edi = c.eax + 0x4u;  // 007A465A lea edi, [eax+0x04]
    }
    Push(c, c.ecx);  // 007A465D push ecx
    c.eax = c.esp;  // 007A465E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A4660 mov [esp+0x1C], esp
    W32(c.eax, 0x3u);  // 007A4664 mov dword ptr [eax], 0x03
    c.edx = R32(c.edi);  // 007A466A mov edx, [edi]
    Push(c, c.ecx);  // 007A466C push ecx
    c.eax = c.esp;  // 007A466D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007A466F mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 007A4673 mov [eax], edx
    CallAt(c, 0x001A9BF0, 0x007A467A);  // 007A4675 call 0x001A9BF0
    c.esp = c.esp + 0x4u;  // 007A467A add esp, 0x04
    W32(c.esp + 0x1Cu, c.esp);  // 007A467D mov [esp+0x1C], esp
    c.eax = c.esp;  // 007A4681 mov eax, esp
    Push(c, c.ecx);  // 007A4683 push ecx
    c.ecx = c.esp;  // 007A4684 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 007A4686 mov [esp+0x20], esp
    Push(c, 0x822F08u);  // 007A468A push 0x822F08
    W32(c.eax, 0x1u);  // 007A468F mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x007A469A);  // 007A4695 call 0x0011EB50
    CallAt(c, 0x007950B0, 0x007A469F);  // 007A469A call 0x007950B0
    c.esp = c.esp + 0x4u;  // 007A469F add esp, 0x04
    W32(c.esp + 0x1Cu, c.esp);  // 007A46A2 mov [esp+0x1C], esp
    c.eax = c.esp;  // 007A46A6 mov eax, esp
    Push(c, c.ecx);  // 007A46A8 push ecx
    c.ecx = c.esp;  // 007A46A9 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 007A46AB mov [esp+0x20], esp
    Push(c, 0x8226E0u);  // 007A46AF push 0x8226E0
    W32(c.eax, 0x1u);  // 007A46B4 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x007A46BF);  // 007A46BA call 0x0011EB50
    CallAt(c, 0x007950B0, 0x007A46C4);  // 007A46BF call 0x007950B0
    c.esp = c.esp + 0x4u;  // 007A46C4 add esp, 0x04
    c.ecx = c.esp;  // 007A46C7 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A46C9 mov [esp+0x1C], esp
    Push(c, 0x822484u);  // 007A46CD push 0x822484
    CallAt(c, 0x0011EB50, 0x007A46D7);  // 007A46D2 call 0x0011EB50
    CallAt(c, 0x00182670, 0x007A46DC);  // 007A46D7 call 0x00182670
    Push(c, 0x823280u);  // 007A46DC push 0x823280
    Push(c, 0x83C35Cu);  // 007A46E1 push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x007A46EC);  // 007A46E6 call [0x009222E4]
    Push(c, 0x45FD2000u);  // 007A46EC push 0x45FD2000
    Push(c, 0x44480000u);  // 007A46F1 push 0x44480000
    CallAt(c, R32(0x922A08u), 0x007A46FC);  // 007A46F6 call [0x00922A08]
    Push(c, 0x3F0F9DB2u);  // 007A46FC push 0x3F0F9DB2
    Push(c, 0x3F0D9168u);  // 007A4701 push 0x3F0D9168
    Push(c, 0x3F0872B0u);  // 007A4706 push 0x3F0872B0
    CallAt(c, R32(0x922A10u), 0x007A4711);  // 007A470B call [0x00922A10]
    c.esp = c.esp + 0x1Cu;  // 007A4711 add esp, 0x1C
    c.ecx = c.esp;  // 007A4714 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A4716 mov [esp+0x1C], esp
    Push(c, 0x8227A4u);  // 007A471A push 0x8227A4
    CallAt(c, 0x0011EB50, 0x007A4724);  // 007A471F call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 007A4724 lea eax, [esp+0x14]
    Push(c, c.eax);  // 007A4728 push eax
    CallAt(c, 0x007942F0, 0x007A472E);  // 007A4729 call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A472E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A4732 add esp, 0x04
    c.eax = c.esp;  // 007A4735 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A4737 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007A473B mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A4742);  // 007A473D call 0x0019B830
    c.ecx = R32(c.esp + 0x44u);  // 007A4742 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 007A4746 add esp, 0x04
    c.edi = Pop(c);  // 007A4749 pop edi
    c.esi = Pop(c);  // 007A474A pop esi
    c.ebp = Pop(c);  // 007A474B pop ebp
    W32(c.fs_base, c.ecx);  // 007A474C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007A4753 pop ebx
    c.esp = c.esp + 0x3Cu;  // 007A4754 add esp, 0x3C
    return Ret(c);  // 007A4757 ret
}

// BroLvl_drageeth_teeth_PillboxDoorsAndChains_Wait_7A5F40 (007A5F40): a piece of BroLvl_dragons_teeth_PillboxDoorsAndChains (+0xAA0); the texts objective_13_complete, objective_14_complete, objective_14a_complete, pillbox1_doortrig, pillbox2_doortrig, FirstMortarLookat, pillbox1_door, pillbox2_door, pillboxfence, DT_AI_node1, DT_AI_1, DT_AI_node2, DT_AI_2, DT_AI_node3, DT_AI_3, BG_Drag_Hot_Action, dragons_teeth_zone5; calls FUN_00797c10, Scr_HashName, Scr_Wait, ScriptString_FromText, BroLvl_drageeth_GetEntArrayFirst, BroScr_TriggerOff, BroLvl_drageeth_GetEntArrayFirst_CallThread_ent_i_i_KASSPASS, BroScr_PutGunInHand, BroScr_Exploder, BroLvl_drageeth_GetNodeByTargetname, BroScr_PlayLevelMusic, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x9221A4, 0x922210, 0x922574, 0x922494, 0x9224A4; an SEH frame
void BroLvl_drageeth_teeth_PillboxDoorsAndChains_Wait_7A5F40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 007A5F40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007A5F46 push 0xFFFFFFFF
    Push(c, 0x36ADEAu);  // 007A5F48 push 0x36ADEA
    Push(c, c.eax);  // 007A5F4D push eax
    c.eax = R32(0x9220D8u);  // 007A5F4E mov eax, [0x009220D8]
    W32(c.fs_base, c.esp);  // 007A5F53 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 007A5F5A sub esp, 0x28
    Push(c, c.ebp);  // 007A5F5D push ebp
    Push(c, c.esi);  // 007A5F5E push esi
    Push(c, c.edi);  // 007A5F5F push edi
    W32(c.eax + 0x938u, 0xFu);  // 007A5F60 mov dword ptr [eax+0x938], 0x0F
    c.eax = R32(0x9220D8u);  // 007A5F6A mov eax, [0x009220D8]
    c.edi = 0u;  // 007A5F6F xor edi, edi
    if (c.eax != c.edi) {  // 007A5F73 jz 0x007A5F7A
        c.eax = c.eax + 0x4u;  // 007A5F75 add eax, 0x04
        goto loc_007A5F7C;  // 007A5F78 jmp 0x007A5F7C
    }
    c.eax = 0u;  // 007A5F7A xor eax, eax
loc_007A5F7C:
    c.esi = R32(c.eax);  // 007A5F7C mov esi, [eax]
    Push(c, 0xCu);  // 007A5F7E push 0x0C
    CallAt(c, R32(0x922928u), 0x007A5F86);  // 007A5F80 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A5F86 add esp, 0x04
    if (c.eax != c.edi) {  // 007A5F8B jz 0x007A5F9F
        W32(c.eax, 0x7F5BA0u);  // 007A5F8D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7958D0u);  // 007A5F93 mov dword ptr [eax+0x04], 0x7958D0
        W32(c.eax + 0x8u, c.esi);  // 007A5F9A mov [eax+0x08], esi
        goto loc_007A5FA1;  // 007A5F9D jmp 0x007A5FA1
    }
    c.eax = 0u;  // 007A5F9F xor eax, eax
loc_007A5FA1:
    Push(c, c.edi);  // 007A5FA1 push edi
    Push(c, c.eax);  // 007A5FA2 push eax
    Push(c, c.esi);  // 007A5FA3 push esi
    Push(c, c.edi);  // 007A5FA4 push edi
    Push(c, c.edi);  // 007A5FA5 push edi
    Push(c, c.edi);  // 007A5FA6 push edi
    CallAt(c, R32(0x92216Cu), 0x007A5FAD);  // 007A5FA7 call [0x0092216C]
    LoadSS(c, 0, R32(0x823400u));  // 007A5FAD movss xmm0, dword ptr [0x00823400]
    c.eax = R32(0x9220D8u);  // 007A5FB5 mov eax, [0x009220D8]
    LoadSS(c, 1, R32(0x83EC84u));  // 007A5FBA movss xmm1, dword ptr [0x0083EC84]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 007A5FC2 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x8233FCu));  // 007A5FC8 movss xmm0, dword ptr [0x008233FC]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 007A5FD0 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x822638u));  // 007A5FD6 movss xmm0, dword ptr [0x00822638]
    c.esp = c.esp + 0x18u;  // 007A5FDE add esp, 0x18
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 007A5FE3 movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 007A5FE9 xorps xmm0, xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007A5FEC movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 007A5FF2 movss [esp+0x20], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007A5FF8 movss [esp+0x24], xmm0
    if (ua != ub) {  // 007A5FFE jz 0x007A6005
        c.ecx = c.eax + 0x4u;  // 007A6000 lea ecx, [eax+0x04]
        goto loc_007A6007;  // 007A6003 jmp 0x007A6007
    }
    c.ecx = 0u;  // 007A6005 xor ecx, ecx
loc_007A6007:
    c.esp = c.esp - 0xCu;  // 007A6007 sub esp, 0x0C
    c.eax = c.esp;  // 007A600A mov eax, esp
    W32(c.eax, c.edi);  // 007A600C mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 007A600E mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 007A6011 mov [eax+0x08], edi
    W32(c.esp + 0x1Cu, c.esp);  // 007A6014 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 007A6018 push ecx
    c.eax = c.esp;  // 007A6019 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 007A601B mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x2Cu);  // 007A601E mov eax, [esp+0x2C]
    W32(c.esp + 0x20u, c.esp);  // 007A6022 mov [esp+0x20], esp
    c.esp = c.esp - 0xCu;  // 007A6026 sub esp, 0x0C
    c.edx = c.esp;  // 007A6029 mov edx, esp
    W32(c.edx, c.eax);  // 007A602B mov [edx], eax
    c.eax = R32(c.esp + 0x3Cu);  // 007A602D mov eax, [esp+0x3C]
    W32(c.edx + 0x4u, c.eax);  // 007A6031 mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x40u);  // 007A6034 mov eax, [esp+0x40]
    W32(c.edx + 0x8u, c.eax);  // 007A6038 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x44u);  // 007A603B mov eax, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 007A603F sub esp, 0x0C
    c.edx = c.esp;  // 007A6042 mov edx, esp
    W32(c.edx, c.eax);  // 007A6044 mov [edx], eax
    c.eax = R32(c.esp + 0x54u);  // 007A6046 mov eax, [esp+0x54]
    W32(c.edx + 0x4u, c.eax);  // 007A604A mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x58u);  // 007A604D mov eax, [esp+0x58]
    Push(c, c.ecx);  // 007A6051 push ecx
    c.ecx = R32(c.ecx);  // 007A6052 mov ecx, [ecx]
    W32(c.edx + 0x8u, c.eax);  // 007A6054 mov [edx+0x08], eax
    c.eax = c.esp;  // 007A6057 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 007A6059 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 007A605D mov [eax], ecx
    CallAt(c, 0x00797C10, 0x007A6064);  // 007A605F call 0x00797C10
    c.eax = R32(0x9220D8u);  // 007A6064 mov eax, [0x009220D8]
    c.esp = c.esp + 0x2Cu;  // 007A6069 add esp, 0x2C
    if (c.eax != c.edi) {  // 007A606E jz 0x007A6075
        c.eax = c.eax + 0x4u;  // 007A6070 add eax, 0x04
        goto loc_007A6077;  // 007A6073 jmp 0x007A6077
    }
    c.eax = 0u;  // 007A6075 xor eax, eax
loc_007A6077:
    c.esi = R32(c.eax);  // 007A6077 mov esi, [eax]
    Push(c, 0xCu);  // 007A6079 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A6081);  // 007A607B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A6081 add esp, 0x04
    if (c.eax != c.edi) {  // 007A6086 jz 0x007A609A
        W32(c.eax, 0x7F5BA0u);  // 007A6088 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79E0B0u);  // 007A608E mov dword ptr [eax+0x04], 0x79E0B0
        W32(c.eax + 0x8u, c.esi);  // 007A6095 mov [eax+0x08], esi
        goto loc_007A609C;  // 007A6098 jmp 0x007A609C
    }
    c.eax = 0u;  // 007A609A xor eax, eax
loc_007A609C:
    Push(c, c.edi);  // 007A609C push edi
    Push(c, c.eax);  // 007A609D push eax
    Push(c, c.esi);  // 007A609E push esi
    Push(c, c.edi);  // 007A609F push edi
    Push(c, c.edi);  // 007A60A0 push edi
    Push(c, c.edi);  // 007A60A1 push edi
    CallAt(c, R32(0x92216Cu), 0x007A60A8);  // 007A60A2 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A60A8 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A60AD add esp, 0x18
    if (c.eax != c.edi) {  // 007A60B2 jz 0x007A60B9
        c.esi = c.eax + 0x4u;  // 007A60B4 lea esi, [eax+0x04]
        goto loc_007A60BB;  // 007A60B7 jmp 0x007A60BB
    }
    c.esi = 0u;  // 007A60B9 xor esi, esi
loc_007A60BB:
    c.edx = c.esp + 0x10u;  // 007A60BB lea edx, [esp+0x10]
    Push(c, 0x82281Cu);  // 007A60BF push 0x82281C
    Push(c, c.edx);  // 007A60C4 push edx
    CallAt(c, 0x0011D890, 0x007A60CA);  // 007A60C5 call 0x0011D890
    c.eax = R32(c.eax);  // 007A60CA mov eax, [eax]
    c.ecx = R32(c.esi);  // 007A60CC mov ecx, [esi]
    Push(c, c.eax);  // 007A60CE push eax
    Push(c, c.ecx);  // 007A60CF push ecx
    CallAt(c, R32(0x9221A4u), 0x007A60D6);  // 007A60D0 call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A60D6 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A60E0);  // 007A60DB call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A60E0 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A60E5 add esp, 0x14
    if (c.eax != c.edi) {  // 007A60EA jz 0x007A60F1
        c.esi = c.eax + 0x4u;  // 007A60EC lea esi, [eax+0x04]
        goto loc_007A60F3;  // 007A60EF jmp 0x007A60F3
    }
    c.esi = 0u;  // 007A60F1 xor esi, esi
loc_007A60F3:
    c.eax = c.esp + 0x10u;  // 007A60F3 lea eax, [esp+0x10]
    Push(c, 0x823090u);  // 007A60F7 push 0x823090
    Push(c, c.eax);  // 007A60FC push eax
    CallAt(c, 0x0011D890, 0x007A6102);  // 007A60FD call 0x0011D890
    c.eax = R32(c.eax);  // 007A6102 mov eax, [eax]
    c.ecx = R32(c.esi);  // 007A6104 mov ecx, [esi]
    Push(c, c.eax);  // 007A6106 push eax
    Push(c, c.ecx);  // 007A6107 push ecx
    CallAt(c, R32(0x9221A4u), 0x007A610E);  // 007A6108 call [0x009221A4]
    Push(c, 0x3E800000u);  // 007A610E push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007A6118);  // 007A6113 call 0x0011E4F0
    c.eax = R32(0x9220D8u);  // 007A6118 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A611D add esp, 0x14
    if (c.eax != c.edi) {  // 007A6122 jz 0x007A6129
        c.esi = c.eax + 0x4u;  // 007A6124 lea esi, [eax+0x04]
        goto loc_007A612B;  // 007A6127 jmp 0x007A612B
    }
    c.esi = 0u;  // 007A6129 xor esi, esi
loc_007A612B:
    c.ecx = c.esp + 0x10u;  // 007A612B lea ecx, [esp+0x10]
    Push(c, 0x823078u);  // 007A612F push 0x823078
    Push(c, c.ecx);  // 007A6134 push ecx
    CallAt(c, 0x0011D890, 0x007A613A);  // 007A6135 call 0x0011D890
    c.eax = R32(c.eax);  // 007A613A mov eax, [eax]
    c.ecx = R32(c.esi);  // 007A613C mov ecx, [esi]
    Push(c, c.eax);  // 007A613E push eax
    Push(c, c.ecx);  // 007A613F push ecx
    CallAt(c, R32(0x9221A4u), 0x007A6146);  // 007A6140 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 007A6146 add esp, 0x0C
    c.ecx = c.esp;  // 007A6149 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007A614B mov [esp+0x14], esp
    Push(c, 0x822E8Cu);  // 007A614F push 0x822E8C
    CallAt(c, 0x0011EB50, 0x007A6159);  // 007A6154 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007A6159 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A615D push edx
    CallAt(c, 0x007942F0, 0x007A6163);  // 007A615E call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A6163 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A6167 add esp, 0x04
    c.eax = c.esp;  // 007A616A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007A616C mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 007A6170 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A6177);  // 007A6172 call 0x0019B830
    c.ecx = c.esp;  // 007A6177 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007A6179 mov [esp+0x18], esp
    Push(c, 0x822604u);  // 007A617D push 0x822604
    CallAt(c, 0x0011EB50, 0x007A6187);  // 007A6182 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007A6187 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A618B push edx
    CallAt(c, 0x007942F0, 0x007A6191);  // 007A618C call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A6191 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A6195 add esp, 0x04
    c.eax = c.esp;  // 007A6198 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007A619A mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 007A619E mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A61A5);  // 007A61A0 call 0x0019B830
    c.ecx = c.esp;  // 007A61A5 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007A61A7 mov [esp+0x18], esp
    Push(c, 0x822E78u);  // 007A61AB push 0x822E78
    CallAt(c, 0x0011EB50, 0x007A61B5);  // 007A61B0 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007A61B5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A61B9 push edx
    CallAt(c, 0x007942F0, 0x007A61BF);  // 007A61BA call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A61BF mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A61C3 add esp, 0x04
    c.eax = c.esp;  // 007A61C6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007A61C8 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 007A61CC mov [eax], ecx
    CallAt(c, 0x0019B830, 0x007A61D3);  // 007A61CE call 0x0019B830
    W32(c.esp + 0x18u, c.esp);  // 007A61D3 mov [esp+0x18], esp
    c.eax = c.esp;  // 007A61D7 mov eax, esp
    Push(c, c.ecx);  // 007A61D9 push ecx
    c.ecx = c.esp;  // 007A61DA mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A61DC mov [esp+0x1C], esp
    Push(c, 0x822D88u);  // 007A61E0 push 0x822D88
    W32(c.eax, 0x1u);  // 007A61E5 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x007A61F0);  // 007A61EB call 0x0011EB50
    CallAt(c, 0x007950B0, 0x007A61F5);  // 007A61F0 call 0x007950B0
    c.esp = c.esp + 0x4u;  // 007A61F5 add esp, 0x04
    W32(c.esp + 0x18u, c.esp);  // 007A61F8 mov [esp+0x18], esp
    c.eax = c.esp;  // 007A61FC mov eax, esp
    Push(c, c.ecx);  // 007A61FE push ecx
    c.ecx = c.esp;  // 007A61FF mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A6201 mov [esp+0x1C], esp
    Push(c, 0x822D78u);  // 007A6205 push 0x822D78
    W32(c.eax, 0x1u);  // 007A620A mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x007A6215);  // 007A6210 call 0x0011EB50
    CallAt(c, 0x007950B0, 0x007A621A);  // 007A6215 call 0x007950B0
    c.edx = R32(0x9220D8u);  // 007A621A mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x854u);  // 007A6220 mov eax, [edx+0x854]
    Push(c, c.eax);  // 007A6226 push eax
    CallAt(c, R32(0x922210u), 0x007A622D);  // 007A6227 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 007A622D add esp, 0x0C
    if (c.eax != 0) {  // 007A6232 jz 0x007A6257
        c.eax = 0x36B1A5u;  // 007A6234 mov eax, 0x36B1A5
        Push(c, c.eax);  // 007A6239 push eax
        Push(c, c.ecx);  // 007A623A push ecx
        c.ecx = R32(0x9220D8u);  // 007A623B mov ecx, [0x009220D8]
        c.edx = R32(c.ecx + 0x854u);  // 007A6241 mov edx, [ecx+0x854]
        c.eax = c.esp;  // 007A6247 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 007A6249 mov [esp+0x1C], esp
        W32(c.eax, c.edx);  // 007A624D mov [eax], edx
        CallAt(c, 0x001AD3F0, 0x007A6254);  // 007A624F call 0x001AD3F0
        c.esp = c.esp + 0x8u;  // 007A6254 add esp, 0x08
    }
    c.eax = R32(0x9220D8u);  // 007A6257 mov eax, [0x009220D8]
    if (c.eax != c.edi) {  // 007A625E jz 0x007A6265
        c.eax = c.eax + 0x4u;  // 007A6260 add eax, 0x04
        goto loc_007A6267;  // 007A6263 jmp 0x007A6267
    }
    c.eax = 0u;  // 007A6265 xor eax, eax
loc_007A6267:
    c.esi = R32(c.eax);  // 007A6267 mov esi, [eax]
    Push(c, 0xCu);  // 007A6269 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A6271);  // 007A626B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A6271 add esp, 0x04
    if (c.eax != c.edi) {  // 007A6276 jz 0x007A628A
        W32(c.eax, 0x7F5BA0u);  // 007A6278 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7A4AB0u);  // 007A627E mov dword ptr [eax+0x04], 0x7A4AB0
        W32(c.eax + 0x8u, c.esi);  // 007A6285 mov [eax+0x08], esi
        goto loc_007A628C;  // 007A6288 jmp 0x007A628C
    }
    c.eax = 0u;  // 007A628A xor eax, eax
loc_007A628C:
    Push(c, c.edi);  // 007A628C push edi
    Push(c, c.eax);  // 007A628D push eax
    Push(c, c.esi);  // 007A628E push esi
    Push(c, c.edi);  // 007A628F push edi
    Push(c, c.edi);  // 007A6290 push edi
    Push(c, c.edi);  // 007A6291 push edi
    CallAt(c, R32(0x92216Cu), 0x007A6298);  // 007A6292 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 007A6298 add esp, 0x14
    c.ecx = c.esp;  // 007A629B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007A629D mov [esp+0x18], esp
    Push(c, 0x822618u);  // 007A62A1 push 0x822618
    CallAt(c, 0x0011EB50, 0x007A62AB);  // 007A62A6 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 007A62AB lea eax, [esp+0x14]
    Push(c, c.eax);  // 007A62AF push eax
    CallAt(c, 0x007942F0, 0x007A62B5);  // 007A62B0 call 0x007942F0
    c.ecx = R32(c.esp + 0x18u);  // 007A62B5 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 007A62B9 push ecx
    CallAt(c, R32(0x922574u), 0x007A62C0);  // 007A62BA call [0x00922574]
    c.eax = R32(0x9220D8u);  // 007A62C0 mov eax, [0x009220D8]
    c.esp = c.esp + 0xCu;  // 007A62C5 add esp, 0x0C
    if (c.eax != c.edi) {  // 007A62CA jz 0x007A62D1
        c.ecx = c.eax + 0x4u;  // 007A62CC lea ecx, [eax+0x04]
        goto loc_007A62D3;  // 007A62CF jmp 0x007A62D3
    }
    c.ecx = 0u;  // 007A62D1 xor ecx, ecx
loc_007A62D3:
    Push(c, c.ecx);  // 007A62D3 push ecx
    c.eax = c.esp;  // 007A62D4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007A62D6 mov [esp+0x18], esp
    W32(c.eax, 0x1u);  // 007A62DA mov dword ptr [eax], 0x01
    c.edx = R32(c.ecx);  // 007A62E0 mov edx, [ecx]
    Push(c, c.ecx);  // 007A62E2 push ecx
    c.eax = c.esp;  // 007A62E3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A62E5 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 007A62E9 mov [eax], edx
    CallAt(c, 0x001A9BF0, 0x007A62F0);  // 007A62EB call 0x001A9BF0
    c.eax = R32(0x9220D8u);  // 007A62F0 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007A62F5 add esp, 0x08
    if (c.eax != c.edi) {  // 007A62FA jz 0x007A6301
        c.eax = c.eax + 0x4u;  // 007A62FC add eax, 0x04
        goto loc_007A6303;  // 007A62FF jmp 0x007A6303
    }
    c.eax = 0u;  // 007A6301 xor eax, eax
loc_007A6303:
    c.esi = R32(c.eax);  // 007A6303 mov esi, [eax]
    Push(c, 0xCu);  // 007A6305 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A630D);  // 007A6307 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A630D add esp, 0x04
    if (c.eax != c.edi) {  // 007A6312 jz 0x007A6326
        W32(c.eax, 0x7F5BA0u);  // 007A6314 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79F4C0u);  // 007A631A mov dword ptr [eax+0x04], 0x79F4C0
        W32(c.eax + 0x8u, c.esi);  // 007A6321 mov [eax+0x08], esi
        goto loc_007A6328;  // 007A6324 jmp 0x007A6328
    }
    c.eax = 0u;  // 007A6326 xor eax, eax
loc_007A6328:
    Push(c, c.edi);  // 007A6328 push edi
    Push(c, c.eax);  // 007A6329 push eax
    Push(c, c.esi);  // 007A632A push esi
    Push(c, c.edi);  // 007A632B push edi
    Push(c, c.edi);  // 007A632C push edi
    Push(c, c.edi);  // 007A632D push edi
    CallAt(c, R32(0x92216Cu), 0x007A6334);  // 007A632E call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A6334 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A6339 add esp, 0x18
    if (c.eax != c.edi) {  // 007A633E jz 0x007A6345
        c.eax = c.eax + 0x4u;  // 007A6340 add eax, 0x04
        goto loc_007A6347;  // 007A6343 jmp 0x007A6347
    }
    c.eax = 0u;  // 007A6345 xor eax, eax
loc_007A6347:
    c.esi = R32(c.eax);  // 007A6347 mov esi, [eax]
    Push(c, 0xCu);  // 007A6349 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A6351);  // 007A634B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A6351 add esp, 0x04
    if (c.eax != c.edi) {  // 007A6356 jz 0x007A636A
        W32(c.eax, 0x7F5BA0u);  // 007A6358 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x798810u);  // 007A635E mov dword ptr [eax+0x04], 0x798810
        W32(c.eax + 0x8u, c.esi);  // 007A6365 mov [eax+0x08], esi
        goto loc_007A636C;  // 007A6368 jmp 0x007A636C
    }
    c.eax = 0u;  // 007A636A xor eax, eax
loc_007A636C:
    Push(c, c.edi);  // 007A636C push edi
    Push(c, c.eax);  // 007A636D push eax
    Push(c, c.esi);  // 007A636E push esi
    Push(c, c.edi);  // 007A636F push edi
    Push(c, c.edi);  // 007A6370 push edi
    Push(c, c.edi);  // 007A6371 push edi
    CallAt(c, R32(0x92216Cu), 0x007A6378);  // 007A6372 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A6378 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A637D add esp, 0x18
    if (c.eax != c.edi) {  // 007A6382 jz 0x007A6389
        c.esi = c.eax + 0x4u;  // 007A6384 lea esi, [eax+0x04]
        goto loc_007A638B;  // 007A6387 jmp 0x007A638B
    }
    c.esi = 0u;  // 007A6389 xor esi, esi
loc_007A638B:
    Push(c, c.ecx);  // 007A638B push ecx
    c.ecx = c.esp;  // 007A638C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007A638E mov [esp+0x18], esp
    Push(c, 0x8231D8u);  // 007A6392 push 0x8231D8
    CallAt(c, 0x0011EB50, 0x007A639C);  // 007A6397 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 007A639C lea eax, [esp+0x18]
    Push(c, c.eax);  // 007A63A0 push eax
    CallAt(c, 0x00794360, 0x007A63A6);  // 007A63A1 call 0x00794360
    c.esp = c.esp + 0x4u;  // 007A63A6 add esp, 0x04
    c.ecx = c.esp;  // 007A63A9 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007A63AB mov [esp+0x14], esp
    Push(c, 0x8231D0u);  // 007A63AF push 0x8231D0
    c.edi = c.eax;  // 007A63B4 mov edi, eax
    CallAt(c, 0x0011EB50, 0x007A63BB);  // 007A63B6 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 007A63BB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007A63BF push ecx
    CallAt(c, 0x007942F0, 0x007A63C5);  // 007A63C0 call 0x007942F0
    c.esi = R32(c.esi);  // 007A63C5 mov esi, [esi]
    Push(c, 0x14u);  // 007A63C7 push 0x14
    c.ebp = c.eax;  // 007A63C9 mov ebp, eax
    CallAt(c, R32(0x922928u), 0x007A63D1);  // 007A63CB call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007A63D1 add esp, 0x0C
    if (c.eax != 0) {  // 007A63D6 jz 0x007A63F5
        W32(c.eax, 0x81A3A8u);  // 007A63D8 mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x792C90u);  // 007A63DE mov dword ptr [eax+0x04], 0x792C90
        W32(c.eax + 0x8u, c.esi);  // 007A63E5 mov [eax+0x08], esi
        c.edx = R32(c.ebp);  // 007A63E8 mov edx, [ebp]
        W32(c.eax + 0xCu, c.edx);  // 007A63EB mov [eax+0x0C], edx
        c.ecx = R32(c.edi);  // 007A63EE mov ecx, [edi]
        W32(c.eax + 0x10u, c.ecx);  // 007A63F0 mov [eax+0x10], ecx
        goto loc_007A63F7;  // 007A63F3 jmp 0x007A63F7
    }
    c.eax = 0u;  // 007A63F5 xor eax, eax
loc_007A63F7:
    Push(c, 0x0u);  // 007A63F7 push 0x00
    Push(c, c.eax);  // 007A63F9 push eax
    Push(c, c.esi);  // 007A63FA push esi
    Push(c, 0x0u);  // 007A63FB push 0x00
    Push(c, 0x0u);  // 007A63FD push 0x00
    Push(c, 0x0u);  // 007A63FF push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A6407);  // 007A6401 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A6407 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A640C add esp, 0x18
    if (c.eax != 0) {  // 007A6411 jz 0x007A6418
        c.esi = c.eax + 0x4u;  // 007A6413 lea esi, [eax+0x04]
        goto loc_007A641A;  // 007A6416 jmp 0x007A641A
    }
    c.esi = 0u;  // 007A6418 xor esi, esi
loc_007A641A:
    Push(c, c.ecx);  // 007A641A push ecx
    c.ecx = c.esp;  // 007A641B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A641D mov [esp+0x1C], esp
    Push(c, 0x8231C4u);  // 007A6421 push 0x8231C4
    CallAt(c, 0x0011EB50, 0x007A642B);  // 007A6426 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 007A642B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007A642F push edx
    CallAt(c, 0x00794360, 0x007A6435);  // 007A6430 call 0x00794360
    c.esp = c.esp + 0x4u;  // 007A6435 add esp, 0x04
    c.ecx = c.esp;  // 007A6438 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007A643A mov [esp+0x18], esp
    Push(c, 0x8231BCu);  // 007A643E push 0x8231BC
    c.edi = c.eax;  // 007A6443 mov edi, eax
    CallAt(c, 0x0011EB50, 0x007A644A);  // 007A6445 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 007A644A lea eax, [esp+0x14]
    Push(c, c.eax);  // 007A644E push eax
    CallAt(c, 0x007942F0, 0x007A6454);  // 007A644F call 0x007942F0
    c.esi = R32(c.esi);  // 007A6454 mov esi, [esi]
    Push(c, 0x14u);  // 007A6456 push 0x14
    c.ebp = c.eax;  // 007A6458 mov ebp, eax
    CallAt(c, R32(0x922928u), 0x007A6460);  // 007A645A call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007A6460 add esp, 0x0C
    if (c.eax != 0) {  // 007A6465 jz 0x007A6484
        W32(c.eax, 0x81A3A8u);  // 007A6467 mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x792C90u);  // 007A646D mov dword ptr [eax+0x04], 0x792C90
        W32(c.eax + 0x8u, c.esi);  // 007A6474 mov [eax+0x08], esi
        c.ecx = R32(c.ebp);  // 007A6477 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 007A647A mov [eax+0x0C], ecx
        c.edx = R32(c.edi);  // 007A647D mov edx, [edi]
        W32(c.eax + 0x10u, c.edx);  // 007A647F mov [eax+0x10], edx
        goto loc_007A6486;  // 007A6482 jmp 0x007A6486
    }
    c.eax = 0u;  // 007A6484 xor eax, eax
loc_007A6486:
    Push(c, 0x0u);  // 007A6486 push 0x00
    Push(c, c.eax);  // 007A6488 push eax
    Push(c, c.esi);  // 007A6489 push esi
    Push(c, 0x0u);  // 007A648A push 0x00
    Push(c, 0x0u);  // 007A648C push 0x00
    Push(c, 0x0u);  // 007A648E push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A6496);  // 007A6490 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A6496 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A649B add esp, 0x18
    if (c.eax != 0) {  // 007A64A0 jz 0x007A64A7
        c.esi = c.eax + 0x4u;  // 007A64A2 lea esi, [eax+0x04]
        goto loc_007A64A9;  // 007A64A5 jmp 0x007A64A9
    }
    c.esi = 0u;  // 007A64A7 xor esi, esi
loc_007A64A9:
    Push(c, c.ecx);  // 007A64A9 push ecx
    c.ecx = c.esp;  // 007A64AA mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A64AC mov [esp+0x1C], esp
    Push(c, 0x8231B0u);  // 007A64B0 push 0x8231B0
    CallAt(c, 0x0011EB50, 0x007A64BA);  // 007A64B5 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 007A64BA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007A64BE push eax
    CallAt(c, 0x00794360, 0x007A64C4);  // 007A64BF call 0x00794360
    c.esp = c.esp + 0x4u;  // 007A64C4 add esp, 0x04
    c.ecx = c.esp;  // 007A64C7 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007A64C9 mov [esp+0x18], esp
    Push(c, 0x8231A8u);  // 007A64CD push 0x8231A8
    c.edi = c.eax;  // 007A64D2 mov edi, eax
    CallAt(c, 0x0011EB50, 0x007A64D9);  // 007A64D4 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 007A64D9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007A64DD push ecx
    CallAt(c, 0x007942F0, 0x007A64E3);  // 007A64DE call 0x007942F0
    c.esi = R32(c.esi);  // 007A64E3 mov esi, [esi]
    Push(c, 0x14u);  // 007A64E5 push 0x14
    c.ebp = c.eax;  // 007A64E7 mov ebp, eax
    CallAt(c, R32(0x922928u), 0x007A64EF);  // 007A64E9 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007A64EF add esp, 0x0C
    if (c.eax != 0) {  // 007A64F4 jz 0x007A6513
        W32(c.eax, 0x81A3A8u);  // 007A64F6 mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x792C90u);  // 007A64FC mov dword ptr [eax+0x04], 0x792C90
        W32(c.eax + 0x8u, c.esi);  // 007A6503 mov [eax+0x08], esi
        c.edx = R32(c.ebp);  // 007A6506 mov edx, [ebp]
        W32(c.eax + 0xCu, c.edx);  // 007A6509 mov [eax+0x0C], edx
        c.ecx = R32(c.edi);  // 007A650C mov ecx, [edi]
        W32(c.eax + 0x10u, c.ecx);  // 007A650E mov [eax+0x10], ecx
        goto loc_007A6515;  // 007A6511 jmp 0x007A6515
    }
    c.eax = 0u;  // 007A6513 xor eax, eax
loc_007A6515:
    Push(c, 0x0u);  // 007A6515 push 0x00
    Push(c, c.eax);  // 007A6517 push eax
    Push(c, c.esi);  // 007A6518 push esi
    Push(c, 0x0u);  // 007A6519 push 0x00
    Push(c, 0x0u);  // 007A651B push 0x00
    Push(c, 0x0u);  // 007A651D push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A6525);  // 007A651F call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 007A6525 add esp, 0x14
    c.ecx = c.esp;  // 007A6528 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A652A mov [esp+0x1C], esp
    Push(c, 0x8224E0u);  // 007A652E push 0x8224E0
    CallAt(c, 0x0011EB50, 0x007A6538);  // 007A6533 call 0x0011EB50
    CallAt(c, 0x00182670, 0x007A653D);  // 007A6538 call 0x00182670
    c.esp = c.esp + 0x4u;  // 007A653D add esp, 0x04
    Push(c, 0x8226CCu);  // 007A6540 push 0x8226CC
    c.ecx = c.esp + 0x10u;  // 007A6545 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007A654E);  // 007A6549 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 007A654E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007A6552 push edx
    W32(c.esp + 0x40u, 0x0u);  // 007A6553 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x922494u), 0x007A6561);  // 007A655B call [0x00922494]
    Push(c, 0xBF800000u);  // 007A6561 push 0xBF800000
    Push(c, c.eax);  // 007A6566 push eax
    CallAt(c, R32(0x9224A4u), 0x007A656D);  // 007A6567 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 007A656D add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 007A6570 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 007A6574 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A6581);  // 007A657C call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 007A6581 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 007A6585 pop edi
    c.esi = Pop(c);  // 007A6586 pop esi
    W32(c.fs_base, c.ecx);  // 007A6587 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 007A658E pop ebp
    c.esp = c.esp + 0x34u;  // 007A658F add esp, 0x34
    return Ret(c);  // 007A6592 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0079CF00) { decomp::BroLvl_drageeth_Wait_79CF00(ctx); }
DECOMP_FUNC(0079E0B0) { decomp::BroLvl_drageeth_WaitNotify_79E0B0(ctx); }
DECOMP_FUNC(0079ED20) { decomp::BroLvl_drageeth_Wait_79ED20(ctx); }
DECOMP_FUNC(007A3FF0) { decomp::BroLvl_drageeth_WaitOnObject_7A3FF0(ctx); }
DECOMP_FUNC(007A5F40) { decomp::BroLvl_drageeth_teeth_PillboxDoorsAndChains_Wait_7A5F40(ctx); }
