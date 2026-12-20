// script / BUCHHOLZ mission section, agent 1 round 79: buchholz level script functions (one per code shape; the functions of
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

// BroLvl_buchholz_WaitLoop_769810 (00769810): calls Scr_BeginThread_ent_ent_BUCHHOLZ, BroLvl_buchholz_DirectionBetween, ScrField_AA24D8BA_BUCHHOLZ, Scr_Wait; the script interface's 0x922188, 0x922B20, 0x922268, 0x922890; a loop; no return of its own (runs on or jumps on)
void BroLvl_buchholz_WaitLoop_769810(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x58u;  // 00769810 sub esp, 0x58
    Push(c, c.ebx);  // 00769813 push ebx
    Push(c, c.ebp);  // 00769814 push ebp
    Push(c, c.esi);  // 00769815 push esi
    c.esi = R32(c.esp + 0x68u);  // 00769816 mov esi, [esp+0x68]
    Push(c, c.edi);  // 0076981A push edi
    Push(c, 0x6730AE8u);  // 0076981B push 0x6730AE8
    Push(c, c.esi);  // 00769820 push esi
    CallAt(c, R32(0x922188u), 0x00769827);  // 00769821 call [0x00922188]
    c.eax = R32(c.esp + 0x78u);  // 00769827 mov eax, [esp+0x78]
    Push(c, 0x6730AE8u);  // 0076982B push 0x6730AE8
    Push(c, c.eax);  // 00769830 push eax
    CallAt(c, R32(0x922188u), 0x00769837);  // 00769831 call [0x00922188]
    Push(c, 0xB1280D1Fu);  // 00769837 push 0xB1280D1F
    Push(c, c.esi);  // 0076983C push esi
    CallAt(c, R32(0x922188u), 0x00769843);  // 0076983D call [0x00922188]
    c.esp = c.esp + 0x18u;  // 00769843 add esp, 0x18
    c.ecx = c.esp + 0x70u;  // 00769846 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0076984A push ecx
    Push(c, c.ecx);  // 0076984B push ecx
    c.eax = c.esp;  // 0076984C mov eax, esp
    W32(c.eax, c.esi);  // 0076984E mov [eax], esi
    Push(c, 0x7649F0u);  // 00769850 push 0x7649F0
    c.eax = 0x7315A05u;  // 00769855 mov eax, 0x7315A05
    Push(c, c.eax);  // 0076985A push eax
    Push(c, c.ecx);  // 0076985B push ecx
    c.eax = c.esp;  // 0076985C mov eax, esp
    Push(c, 0x0u);  // 0076985E push 0x00
    Push(c, 0x0u);  // 00769860 push 0x00
    Push(c, 0x0u);  // 00769862 push 0x00
    W32(c.eax, c.esi);  // 00769864 mov [eax], esi
    CallAt(c, 0x0078A980, 0x0076986B);  // 00769866 call 0x0078A980
    Push(c, 0x7315A05u);  // 0076986B push 0x7315A05
    Push(c, c.esi);  // 00769870 push esi
    CallAt(c, R32(0x922188u), 0x00769877);  // 00769871 call [0x00922188]
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x9Cu)));  // 00769877 mov bl, byte ptr [esp+0x9C]
    c.esp = c.esp + 0x28u;  // 0076987E add esp, 0x28
loc_00769881:
    c.edx = R32(c.esp + 0x70u);  // 00769881 mov edx, [esp+0x70]
    Push(c, c.edx);  // 00769885 push edx
    c.eax = c.esp + 0x3Cu;  // 00769886 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0076988A push eax
    CallAt(c, R32(0x922B20u), 0x00769891);  // 0076988B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00769891 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00769893 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00769897 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0076989A mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0076989E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x4Cu;  // 007698A1 lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 007698A5 push esi
    Push(c, c.ecx);  // 007698A6 push ecx
    W32(c.esp + 0x38u, c.eax);  // 007698A7 mov [esp+0x38], eax
    CallAt(c, R32(0x922B20u), 0x007698B1);  // 007698AB call [0x00922B20]
    c.edx = R32(c.eax);  // 007698B1 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 007698B3 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 007698B7 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 007698BA mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 007698BE mov edx, [eax+0x08]
    c.eax = c.esp + 0x30u;  // 007698C1 lea eax, [esp+0x30]
    Push(c, c.eax);  // 007698C5 push eax
    c.ecx = c.esp + 0x40u;  // 007698C6 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 007698CA push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 007698CB mov [esp+0x4C], edx
    CallAt(c, R32(0x922268u), 0x007698D5);  // 007698CF call [0x00922268]
    c.esp = c.esp + 0x18u;  // 007698D5 add esp, 0x18
    ua = (c.ebx & 0xFF);
    FstpF(c, c.esp + 0x10u);  // 007698DA fstp [esp+0x10]
    c.ebp = R32(c.esp + 0x10u);  // 007698DE mov ebp, [esp+0x10]
    if (ua != 0) goto loc_00769915;  // 007698E2 jnz 0x00769915
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC828u)));  // 007698E4 cvtsi2ss xmm0, [0x008CC828]
    W32(c.esp + 0x14u, c.ebp);  // 007698EC mov [esp+0x14], ebp
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 007698F5 jbe 0x007698FE
        c.eax = 0x1u;  // 007698F7 mov eax, 0x01
        goto loc_00769900;  // 007698FC jmp 0x00769900
    }
    c.eax = 0u;  // 007698FE xor eax, eax
loc_00769900:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00769900 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0076990B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00769A4D;  // 0076990F jp 0x00769A4D
loc_00769915:
    c.edx = R32(0x922078u);  // 00769915 mov edx, [0x00922078]
    c.xmm[0] = X86Xmm{};  // 0076991B xorps xmm0, xmm0
    c.edi = R32(c.edx + 0x6ECu);  // 0076991E mov edi, [edx+0x6EC]
    c.eax = c.esp + 0x50u;  // 00769924 lea eax, [esp+0x50]
    Push(c, c.esi);  // 00769928 push esi
    Push(c, c.eax);  // 00769929 push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0076992A movss [esp+0x20], xmm0
    CallAt(c, R32(0x922B20u), 0x00769936);  // 00769930 call [0x00922B20]
    c.ecx = R32(c.esp + 0x20u);  // 00769936 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0076993A add esp, 0x08
    Push(c, c.ecx);  // 0076993D push ecx
    c.ecx = R32(c.eax);  // 0076993E mov ecx, [eax]
    c.esp = c.esp - 0xCu;  // 00769940 sub esp, 0x0C
    c.edx = c.esp;  // 00769943 mov edx, esp
    W32(c.edx, c.ecx);  // 00769945 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00769947 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0076994A mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0076994D mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00769950 push ecx
    W32(c.edx + 0x8u, c.eax);  // 00769951 mov [edx+0x08], eax
    c.eax = c.esp;  // 00769954 mov eax, esp
    c.ecx = c.esp + 0x80u;  // 00769956 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 0076995D push ecx
    W32(c.eax, c.edi);  // 0076995E mov [eax], edi
    CallAt(c, 0x00762650, 0x00769965);  // 00769960 call 0x00762650
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x84u)));  // 00769965 mov al, byte ptr [esp+0x84]
    c.esp = c.esp + 0x18u;  // 0076996C add esp, 0x18
    if ((c.eax & 0xFF) != 0) goto loc_00769A4D;  // 00769971 jnz 0x00769A4D
    if ((c.ebx & 0xFF) == 0) goto loc_00769A69;  // 00769979 jz 0x00769A69
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC82Cu)));  // 0076997F cvtsi2ss xmm0, [0x008CC82C]
    W32(c.esp + 0x14u, c.ebp);  // 00769987 mov [esp+0x14], ebp
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0076998B movss xmm1, dword ptr [esp+0x14]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00769994 jbe 0x0076999D
        c.eax = 0x1u;  // 00769996 mov eax, 0x01
        goto loc_0076999F;  // 0076999B jmp 0x0076999F
    }
    c.eax = 0u;  // 0076999D xor eax, eax
loc_0076999F:
    c.xmm[1] = X86Xmm{};  // 0076999F xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007699A2 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 007699A9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00769A69;  // 007699AD jnp 0x00769A69
    c.edx = R32(0x922078u);  // 007699B3 mov edx, [0x00922078]
    c.edi = R32(c.edx + 0x6ECu);  // 007699B9 mov edi, [edx+0x6EC]
    c.eax = c.esp + 0x5Cu;  // 007699BF lea eax, [esp+0x5C]
    Push(c, c.esi);  // 007699C3 push esi
    Push(c, c.eax);  // 007699C4 push eax
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 007699C5 movss [esp+0x24], xmm1
    CallAt(c, R32(0x922B20u), 0x007699D1);  // 007699CB call [0x00922B20]
    c.ecx = R32(c.esp + 0x24u);  // 007699D1 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 007699D5 add esp, 0x08
    Push(c, c.ecx);  // 007699D8 push ecx
    c.ecx = R32(c.eax);  // 007699D9 mov ecx, [eax]
    c.esp = c.esp - 0xCu;  // 007699DB sub esp, 0x0C
    c.edx = c.esp;  // 007699DE mov edx, esp
    W32(c.edx, c.ecx);  // 007699E0 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 007699E2 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007699E5 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 007699E8 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 007699EB push ecx
    W32(c.edx + 0x8u, c.eax);  // 007699EC mov [edx+0x08], eax
    c.eax = c.esp;  // 007699EF mov eax, esp
    c.ecx = c.esp + 0x88u;  // 007699F1 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 007699F8 push ecx
    W32(c.eax, c.edi);  // 007699F9 mov [eax], edi
    CallAt(c, 0x00762650, 0x00769A00);  // 007699FB call 0x00762650
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8Cu)));  // 00769A00 mov al, byte ptr [esp+0x8C]
    c.esp = c.esp + 0x18u;  // 00769A07 add esp, 0x18
    if ((c.eax & 0xFF) != 0) goto loc_00769A69;  // 00769A0C jnz 0x00769A69
    Push(c, c.ecx);  // 00769A0E push ecx
    c.eax = c.esp;  // 00769A0F mov eax, esp
    W32(c.eax, c.esi);  // 00769A11 mov [eax], esi
    CallAt(c, 0x00763A20, 0x00769A18);  // 00769A13 call 0x00763A20
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC820u)));  // 00769A18 cvtsi2ss xmm0, [0x008CC820]
    W32(c.esp, c.xmm[0].u[0]);  // 00769A20 movss [esp], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 00769A25 cvtsi2ss xmm0, [eax]
    Push(c, c.ecx);  // 00769A29 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00769A2A movss [esp], xmm0
    Push(c, c.esi);  // 00769A2F push esi
    CallAt(c, R32(0x922890u), 0x00769A36);  // 00769A30 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 00769A36 add esp, 0x0C
    Push(c, 0x3F000000u);  // 00769A39 push 0x3F000000
    SetLow8(c.ebx, 0u);  // 00769A3E xor bl, bl
    CallAt(c, 0x0011E4F0, 0x00769A45);  // 00769A40 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00769A45 add esp, 0x04
    goto loc_00769881;  // 00769A48 jmp 0x00769881
loc_00769A4D:
    c.xmm[0].f[0] = float(int32_t(R32(0x8CC824u)));  // 00769A4D cvtsi2ss xmm0, [0x008CC824]
    Push(c, c.ecx);  // 00769A55 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00769A56 movss [esp], xmm0
    Push(c, 0x0u);  // 00769A5B push 0x00
    Push(c, c.esi);  // 00769A5D push esi
    CallAt(c, R32(0x922890u), 0x00769A64);  // 00769A5E call [0x00922890]
    c.esp = c.esp + 0xCu;  // 00769A64 add esp, 0x0C
    SetLow8(c.ebx, 0x1u);  // 00769A67 mov bl, 0x01
loc_00769A69:
    Push(c, 0x3F000000u);  // 00769A69 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00769A73);  // 00769A6E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00769A73 add esp, 0x04
    goto loc_00769881;  // 00769A76 jmp 0x00769881
}

// BroLvl_buchholz_Ev3HouseCrash_WaitTillLoop_774538 (00774538): a piece of BroLvl_buchholz_Ev3HouseCrash (+0x98); the texts buchholz_building, ev3_house_player_clip, ev3_player_kill_under_house_trigger, BUC_House_crash; calls ScriptString_FromText, DynArray_Resize, ScriptString_Release, BroLvl_buchholz_GetEntArrayFirst, BroScr_TriggerOff, Scr_WaitTill, PtrVector_Assign_PROLOGUE_45C270, BroLvl_buchholz_HouseCrashPlayerClip, Scr_Free; the script interface's 0x9225F0, 0x922568, 0x9221E4, 0x9221A4; a loop
void BroLvl_buchholz_Ev3HouseCrash_WaitTillLoop_774538(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00774538 lea esp, [esp]
loc_00774540:
    Push(c, 0x82053Cu);  // 00774540 push 0x82053C
    c.ecx = c.esp + 0x14u;  // 00774545 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0077454E);  // 00774549 call 0x0011EB50
    c.eax = R32(c.esp + 0x20u);  // 0077454E mov eax, [esp+0x20]
    c.ebp = c.esi - 0x1u;  // 00774552 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.eax;
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00774557 mov byte ptr [esp+0x2C], 0x02
    if (ua < ub) {  // 0077455C jnb 0x00774566
        c.eax = R32(c.esp + 0x18u);  // 0077455E mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 00774562 add eax, edi
        goto loc_0077457B;  // 00774564 jmp 0x0077457B
    }
    c.ecx = c.esi + 0x3u;  // 00774566 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00774569 push ecx
    Push(c, c.esi);  // 0077456A push esi
    c.ecx = c.esp + 0x20u;  // 0077456B lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00774574);  // 0077456F call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00774574 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00774578 lea eax, [edi+edx*1]
loc_0077457B:
    c.eax = R32(c.eax);  // 0077457B mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 0077457D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00774581 push ecx
    Push(c, c.eax);  // 00774582 push eax
    CallAt(c, R32(0x9225F0u), 0x00774589);  // 00774583 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00774589 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0077458C lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00774590 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x0077459A);  // 00774595 call 0x0011D640
    if (c.ebp < R32(c.esp + 0x20u)) {  // 0077459E jnb 0x007745A9
        c.edx = R32(c.esp + 0x18u);  // 007745A0 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 007745A4 lea eax, [edi+edx*1]
        goto loc_007745BE;  // 007745A7 jmp 0x007745BE
    }
    c.eax = c.esi + 0x3u;  // 007745A9 lea eax, [esi+0x03]
    Push(c, c.eax);  // 007745AC push eax
    Push(c, c.esi);  // 007745AD push esi
    c.ecx = c.esp + 0x20u;  // 007745AE lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x007745B7);  // 007745B2 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 007745B7 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 007745BB lea eax, [edi+ecx*1]
loc_007745BE:
    c.eax = R32(c.eax);  // 007745BE mov eax, [eax]
    Push(c, c.eax);  // 007745C0 push eax
    CallAt(c, R32(0x922568u), 0x007745C7);  // 007745C1 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 007745C7 add esp, 0x04
    c.esi = c.esi + 1u;  // 007745CA inc esi
    c.eax = 0u;  // 007745CB xor eax, eax
    c.edi = c.edi + 0x4u;  // 007745CD add edi, 0x04
    c.edx = c.esi - 0x1u;  // 007745D0 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebx)) ? 1u : 0u);  // 007745D5 setl al
    if (c.eax != 0) goto loc_00774540;  // 007745DA jnz 0x00774540
    c.ebp = 0u;  // 007745E0 xor ebp, ebp
    Push(c, c.ecx);  // 007745E2 push ecx
    c.ecx = c.esp;  // 007745E3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007745E5 mov [esp+0x14], esp
    Push(c, 0x820F84u);  // 007745E9 push 0x820F84
    CallAt(c, 0x0011EB50, 0x007745F3);  // 007745EE call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 007745F3 lea eax, [esp+0x14]
    Push(c, c.eax);  // 007745F7 push eax
    CallAt(c, 0x00764E40, 0x007745FD);  // 007745F8 call 0x00764E40
    c.ecx = R32(c.esp + 0x18u);  // 007745FD mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00774601 add esp, 0x04
    c.eax = c.esp;  // 00774604 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00774606 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0077460A mov [eax], ecx
    CallAt(c, 0x0019B830, 0x00774611);  // 0077460C call 0x0019B830
    c.ecx = c.esp;  // 00774611 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00774613 mov [esp+0x18], esp
    Push(c, 0x820ACCu);  // 00774617 push 0x820ACC
    CallAt(c, 0x0011EB50, 0x00774621);  // 0077461C call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00774621 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00774625 push edx
    CallAt(c, 0x00764E40, 0x0077462B);  // 00774626 call 0x00764E40
    c.ecx = R32(c.esp + 0x18u);  // 0077462B mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0077462F add esp, 0x04
    c.eax = c.esp;  // 00774632 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00774634 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00774638 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x0077463F);  // 0077463A call 0x0019B830
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 0077463F mov al, byte ptr [esp+0x3C]
    c.esi = R32(0x922EC0u);  // 00774643 mov esi, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 00774649 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 0077464E jz 0x007746D6
        Push(c, 0x820FACu);  // 00774654 push 0x820FAC
        c.ecx = c.esp + 0x3Cu;  // 00774659 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x00774662);  // 0077465D call 0x0011EB50
        ua = R32(c.esp + 0x20u); ub = c.ebp;
        W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 00774666 mov byte ptr [esp+0x2C], 0x03
        if (ua <= ub) {  // 0077466B jnbe 0x0077467A
            Push(c, 0x4u);  // 0077466D push 0x04
            Push(c, 0x1u);  // 0077466F push 0x01
            c.ecx = c.esp + 0x20u;  // 00774671 lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x0077467A);  // 00774675 call 0x00015A90
        }
        c.edx = R32(c.esp + 0x18u);  // 0077467A mov edx, [esp+0x18]
        c.eax = R32(c.edx);  // 0077467E mov eax, [edx]
        Push(c, c.ebp);  // 00774680 push ebp
        Push(c, c.ebp);  // 00774681 push ebp
        Push(c, 0x25635B90u);  // 00774682 push 0x25635B90
        c.ecx = c.esp + 0x44u;  // 00774687 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 0077468B push ecx
        Push(c, c.eax);  // 0077468C push eax
        CallAt(c, R32(0x9221E4u), 0x00774693);  // 0077468D call [0x009221E4]
        c.esp = c.esp + 0x14u;  // 00774693 add esp, 0x14
        c.ecx = c.esp + 0x38u;  // 00774696 lea ecx, [esp+0x38]
        c.esi = c.eax;  // 0077469A mov esi, eax
        W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0077469C mov byte ptr [esp+0x2C], 0x01
        CallAt(c, 0x0011D640, 0x007746A6);  // 007746A1 call 0x0011D640
        ua = R32(c.esp + 0x20u); ub = c.ebp;
        c.edi = 0x25635B90u;  // 007746AA mov edi, 0x25635B90
        if (ua <= ub) {  // 007746AF jnbe 0x007746BE
            Push(c, 0x4u);  // 007746B1 push 0x04
            Push(c, 0x1u);  // 007746B3 push 0x01
            c.ecx = c.esp + 0x20u;  // 007746B5 lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x007746BE);  // 007746B9 call 0x00015A90
        }
        c.edx = R32(c.esp + 0x18u);  // 007746BE mov edx, [esp+0x18]
        Push(c, c.edi);  // 007746C2 push edi
        Push(c, c.ecx);  // 007746C3 push ecx
        c.ecx = R32(c.edx);  // 007746C4 mov ecx, [edx]
        c.eax = c.esp;  // 007746C6 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 007746C8 mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 007746CC mov [eax], ecx
        CallAt(c, 0x0011E570, 0x007746D3);  // 007746CE call 0x0011E570
        c.esp = c.esp + 0x8u;  // 007746D3 add esp, 0x08
    }
    c.eax = R32(0x922078u);  // 007746D6 mov eax, [0x00922078]
    if (c.eax != c.ebp) {  // 007746DD jz 0x007746E4
        c.eax = c.eax + 0x4u;  // 007746DF add eax, 0x04
        goto loc_007746E6;  // 007746E2 jmp 0x007746E6
    }
    c.eax = 0u;  // 007746E4 xor eax, eax
loc_007746E6:
    c.eax = R32(c.eax);  // 007746E6 mov eax, [eax]
    Push(c, 0xE72ED1FEu);  // 007746E8 push 0xE72ED1FE
    Push(c, c.eax);  // 007746ED push eax
    CallAt(c, R32(0x9221A4u), 0x007746F4);  // 007746EE call [0x009221A4]
    c.eax = R32(0x922078u);  // 007746F4 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 007746F9 add esp, 0x08
    if (c.eax != c.ebp) {  // 007746FE jz 0x00774705
        c.ecx = c.eax + 0x4u;  // 00774700 lea ecx, [eax+0x04]
        goto loc_00774707;  // 00774703 jmp 0x00774707
    }
    c.ecx = 0u;  // 00774705 xor ecx, ecx
loc_00774707:
    c.edx = R32(c.ecx);  // 00774707 mov edx, [ecx]
    c.eax = 0x4675ADu;  // 00774709 mov eax, 0x4675AD
    Push(c, c.eax);  // 0077470E push eax
    Push(c, c.ecx);  // 0077470F push ecx
    c.eax = c.esp;  // 00774710 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00774712 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00774716 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0077471D);  // 00774718 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0077471D add esp, 0x08
    Push(c, c.esi);  // 00774720 push esi
    Push(c, c.ebx);  // 00774721 push ebx
    c.esp = c.esp - 0xCu;  // 00774722 sub esp, 0x0C
    c.ecx = c.esp;  // 00774725 mov ecx, esp
    c.eax = c.esp + 0x2Cu;  // 00774727 lea eax, [esp+0x2C]
    W32(c.esp + 0x28u, c.esp);  // 0077472B mov [esp+0x28], esp
    Push(c, c.eax);  // 0077472F push eax
    W32(c.ecx, c.ebp);  // 00774730 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 00774732 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 00774735 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x0077473D);  // 00774738 call 0x0045C270
    CallAt(c, 0x00773860, 0x00774742);  // 0077473D call 0x00773860
    c.eax = R32(c.esp + 0x2Cu);  // 00774742 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x14u;  // 00774746 add esp, 0x14
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0077474B mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 00774753 jz 0x0077475E
        Push(c, c.eax);  // 00774755 push eax
        CallAt(c, 0x002F5E10, 0x0077475B);  // 00774756 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077475B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 0077475E mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00774762 pop edi
    c.esi = Pop(c);  // 00774763 pop esi
    c.ebp = Pop(c);  // 00774764 pop ebp
    W32(c.fs_base, c.ecx);  // 00774765 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077476C pop ebx
    c.esp = c.esp + 0x20u;  // 0077476D add esp, 0x20
    return Ret(c);  // 00774770 ret
}

// BroLvl_buchholz_WaitFrames_77AE20 (0077AE20): calls ScrIface_Jump9E8, ScriptKeyTable_GetString, Scr_HashScriptString, ScriptKeyTable_Find, KeyTable_Set, BroLvl_buchholz_HashMapFindRecord, Scr_WaitFrames, HashMap_Index_BUCHHOLZ_13, HashMap_Find_BUCHHOLZ, HashMap_Insert_BUCHHOLZ; the script interface's 0x9223A0, 0x9221AC
void BroLvl_buchholz_WaitFrames_77AE20(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0077AE20 sub esp, 0x10
    Push(c, c.ebx);  // 0077AE23 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 0077AE24 mov ebx, [esp+0x18]
    Push(c, c.esi);  // 0077AE28 push esi
    Push(c, c.ebx);  // 0077AE29 push ebx
    CallAt(c, 0x0011DB20, 0x0077AE2F);  // 0077AE2A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0077AE2F add esp, 0x04
    if (c.eax == 0) {  // 0077AE34 jnz 0x0077AE3B
        c.eax = 0x922E94u;  // 0077AE36 mov eax, 0x922E94
    }
    Push(c, 0xFE0595E6u);  // 0077AE3B push 0xFE0595E6
    c.ecx = c.eax;  // 0077AE40 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0077AE47);  // 0077AE42 call 0x00458DA0
    Push(c, c.eax);  // 0077AE47 push eax
    c.eax = c.esp + 0x20u;  // 0077AE48 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0077AE4C push eax
    CallAt(c, 0x0011D8B0, 0x0077AE52);  // 0077AE4D call 0x0011D8B0
    Push(c, c.ebx);  // 0077AE52 push ebx
    CallAt(c, 0x0011DB20, 0x0077AE58);  // 0077AE53 call 0x0011DB20
    c.esi = c.eax;  // 0077AE58 mov esi, eax
    c.esp = c.esp + 0xCu;  // 0077AE5A add esp, 0x0C
    if (c.esi == 0) {  // 0077AE5F jnz 0x0077AE66
        c.esi = 0x922E94u;  // 0077AE61 mov esi, 0x922E94
    }
    Push(c, 0xC80D9FF0u);  // 0077AE66 push 0xC80D9FF0
    c.ecx = c.esi;  // 0077AE6B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0077AE72);  // 0077AE6D call 0x0011DB70
    if (c.eax == 0) {  // 0077AE74 jnz 0x0077AE88
        c.eax = R32(0x922EC0u);  // 0077AE76 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0077AE7B push eax
        Push(c, 0xC80D9FF0u);  // 0077AE7C push 0xC80D9FF0
        c.ecx = c.esi;  // 0077AE81 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0077AE88);  // 0077AE83 call 0x0011EA10
    }
    if ((uint32_t(R8(c.eax)) & 0x20u) != 0) {  // 0077AE8B jz 0x0077AE9D
        Push(c, 0x0u);  // 0077AE8D push 0x00
        Push(c, 0x0u);  // 0077AE8F push 0x00
        Push(c, 0x0u);  // 0077AE91 push 0x00
        Push(c, c.ebx);  // 0077AE93 push ebx
        CallAt(c, R32(0x9223A0u), 0x0077AE9A);  // 0077AE94 call [0x009223A0]
        c.esp = c.esp + 0x10u;  // 0077AE9A add esp, 0x10
    }
    c.ecx = c.esp + 0x1Cu;  // 0077AE9D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077AEA1 push ecx
    c.ecx = R32(0x922078u);  // 0077AEA2 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x938u;  // 0077AEA8 add ecx, 0x938
    CallAt(c, 0x0078E420, 0x0077AEB3);  // 0077AEAE call 0x0078E420
    c.ecx = R32(0x922078u);  // 0077AEB3 mov ecx, [0x00922078]
    c.eax = R32(c.eax + 0x4u);  // 0077AEB9 mov eax, [eax+0x04]
    c.edx = c.esp + 0x1Cu;  // 0077AEBC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0077AEC0 push edx
    c.ecx = c.ecx + 0x938u;  // 0077AEC1 add ecx, 0x938
    c.esi = c.eax + 0x1u;  // 0077AEC7 lea esi, [eax+0x01]
    CallAt(c, 0x0078E420, 0x0077AECF);  // 0077AECA call 0x0078E420
    W32(c.eax + 0x4u, c.esi);  // 0077AECF mov [eax+0x04], esi
    c.ecx = R32(0x922078u);  // 0077AED2 mov ecx, [0x00922078]
    c.eax = c.esp + 0x1Cu;  // 0077AED8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0077AEDC push eax
    c.ecx = c.ecx + 0x938u;  // 0077AEDD add ecx, 0x938
    CallAt(c, 0x0078E420, 0x0077AEE8);  // 0077AEE3 call 0x0078E420
    c.esi = R32(c.eax);  // 0077AEE8 mov esi, [eax]
    c.ecx = c.esp + 0x1Cu;  // 0077AEEA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077AEEE push ecx
    c.ecx = R32(0x922078u);  // 0077AEEF mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x938u;  // 0077AEF5 add ecx, 0x938
    CallAt(c, 0x0078E420, 0x0077AF00);  // 0077AEFB call 0x0078E420
    c.ecx = R32(c.eax + 0x4u);  // 0077AF00 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0077AF03 add eax, 0x04
    if (c.ecx != c.esi) goto loc_0077AF9E;  // 0077AF08 jnz 0x0077AF9E
    c.eax = R32(0x922078u);  // 0077AF0E mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077AF15 jz 0x0077AF1C
        c.esi = c.eax + 0x4u;  // 0077AF17 lea esi, [eax+0x04]
        goto loc_0077AF1E;  // 0077AF1A jmp 0x0077AF1E
    }
    c.esi = 0u;  // 0077AF1C xor esi, esi
loc_0077AF1E:
    Push(c, c.ebx);  // 0077AF1E push ebx
    CallAt(c, 0x0011DB20, 0x0077AF24);  // 0077AF1F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0077AF24 add esp, 0x04
    if (c.eax == 0) {  // 0077AF29 jnz 0x0077AF30
        c.eax = 0x922E94u;  // 0077AF2B mov eax, 0x922E94
    }
    Push(c, 0xFE0595E6u);  // 0077AF30 push 0xFE0595E6
    c.ecx = c.eax;  // 0077AF35 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0077AF3C);  // 0077AF37 call 0x00458DA0
    c.edx = R32(c.esi);  // 0077AF3C mov edx, [esi]
    Push(c, c.eax);  // 0077AF3E push eax
    Push(c, 0xA5CEA129u);  // 0077AF3F push 0xA5CEA129
    Push(c, c.edx);  // 0077AF44 push edx
    CallAt(c, R32(0x9221ACu), 0x0077AF4B);  // 0077AF45 call [0x009221AC]
    Push(c, 0x0u);  // 0077AF4B push 0x00
    CallAt(c, 0x0011E540, 0x0077AF52);  // 0077AF4D call 0x0011E540
    c.esp = c.esp + 0x10u;  // 0077AF52 add esp, 0x10
    c.eax = c.esp + 0x8u;  // 0077AF55 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0077AF59 push eax
    c.ecx = c.esp + 0x20u;  // 0077AF5A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0077AF5E push ecx
    c.ecx = R32(0x922078u);  // 0077AF5F mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x938u;  // 0077AF65 add ecx, 0x938
    W32(c.esp + 0x10u, 0xA5CEA129u);  // 0077AF6B mov dword ptr [esp+0x10], 0xA5CEA129
    CallAt(c, 0x0078E420, 0x0077AF78);  // 0077AF73 call 0x0078E420
    c.ecx = c.eax;  // 0077AF78 mov ecx, eax
    c.ecx = c.ecx + 0x34u;  // 0077AF7A add ecx, 0x34
    CallAt(c, 0x0078D300, 0x0077AF82);  // 0077AF7D call 0x0078D300
    c.eax = R32(c.eax);  // 0077AF82 mov eax, [eax]
    if (c.eax == 0) goto loc_0077AF9E;  // 0077AF86 jz 0x0077AF9E
    Push(c, c.ecx);  // 0077AF88 push ecx
    c.ecx = c.esp;  // 0077AF89 mov ecx, esp
    c.edx = c.esp + 0x14u;  // 0077AF8B lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077AF8F push edx
    W32(c.ecx, c.ebx);  // 0077AF90 mov [ecx], ebx
    CallAt(c, c.eax, 0x0077AF94);  // 0077AF92 call eax
    Push(c, 0x0u);  // 0077AF94 push 0x00
    CallAt(c, 0x0011E540, 0x0077AF9B);  // 0077AF96 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 0077AF9B add esp, 0x0C
loc_0077AF9E:
    c.eax = R32(0x922078u);  // 0077AF9E mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077AFA5 jz 0x0077AFAC
        c.esi = c.eax + 0x4u;  // 0077AFA7 lea esi, [eax+0x04]
        goto loc_0077AFAE;  // 0077AFAA jmp 0x0077AFAE
    }
    c.esi = 0u;  // 0077AFAC xor esi, esi
loc_0077AFAE:
    Push(c, c.ebx);  // 0077AFAE push ebx
    CallAt(c, 0x0011DB20, 0x0077AFB4);  // 0077AFAF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0077AFB4 add esp, 0x04
    if (c.eax == 0) {  // 0077AFB9 jnz 0x0077AFC0
        c.eax = 0x922E94u;  // 0077AFBB mov eax, 0x922E94
    }
    Push(c, 0xFE0595E6u);  // 0077AFC0 push 0xFE0595E6
    c.ecx = c.eax;  // 0077AFC5 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0077AFCC);  // 0077AFC7 call 0x00458DA0
    Push(c, c.eax);  // 0077AFCC push eax
    c.eax = R32(c.esi);  // 0077AFCD mov eax, [esi]
    Push(c, 0x4FC2332Fu);  // 0077AFCF push 0x4FC2332F
    Push(c, c.eax);  // 0077AFD4 push eax
    CallAt(c, R32(0x9221ACu), 0x0077AFDB);  // 0077AFD5 call [0x009221AC]
    c.esp = c.esp + 0xCu;  // 0077AFDB add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 0077AFDE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077AFE2 push ecx
    c.ecx = R32(0x922078u);  // 0077AFE3 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x938u;  // 0077AFE9 add ecx, 0x938
    W32(c.esp + 0xCu, 0x4FC2332Fu);  // 0077AFEF mov dword ptr [esp+0x0C], 0x4FC2332F
    CallAt(c, 0x0078E420, 0x0077AFFC);  // 0077AFF7 call 0x0078E420
    c.esi = c.eax;  // 0077AFFC mov esi, eax
    c.edx = c.esp + 0x8u;  // 0077AFFE lea edx, [esp+0x08]
    Push(c, c.edx);  // 0077B002 push edx
    c.eax = c.esp + 0x14u;  // 0077B003 lea eax, [esp+0x14]
    c.esi = c.esi + 0xCu;  // 0077B007 add esi, 0x0C
    Push(c, c.eax);  // 0077B00A push eax
    c.ecx = c.esi;  // 0077B00B mov ecx, esi
    CallAt(c, 0x0078B600, 0x0077B012);  // 0077B00D call 0x0078B600
    c.eax = R32(c.esp + 0x10u);  // 0077B012 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0077B019 jnz 0x0077B03E
        c.ecx = c.esp + 0x10u;  // 0077B01B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0077B01F push ecx
        c.edx = c.esp + 0xCu;  // 0077B020 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0077B024 push edx
        c.ecx = c.esi;  // 0077B025 mov ecx, esi
        W32(c.esp + 0x18u, 0x4FC2332Fu);  // 0077B027 mov dword ptr [esp+0x18], 0x4FC2332F
        W32(c.esp + 0x1Cu, 0x0u);  // 0077B02F mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x0078CBA0, 0x0077B03C);  // 0077B037 call 0x0078CBA0
        c.eax = R32(c.eax);  // 0077B03C mov eax, [eax]
    }
    c.eax = R32(c.eax + 0xCu);  // 0077B03E mov eax, [eax+0x0C]
    if (c.eax != 0) {  // 0077B043 jz 0x0077B056
        Push(c, c.ecx);  // 0077B045 push ecx
        c.ecx = c.esp;  // 0077B046 mov ecx, esp
        W32(c.ecx, c.ebx);  // 0077B048 mov [ecx], ebx
        CallAt(c, c.eax, 0x0077B04C);  // 0077B04A call eax
        Push(c, 0x0u);  // 0077B04C push 0x00
        CallAt(c, 0x0011E540, 0x0077B053);  // 0077B04E call 0x0011E540
        c.esp = c.esp + 0x8u;  // 0077B053 add esp, 0x08
    }
    c.esi = Pop(c);  // 0077B056 pop esi
    c.ebx = Pop(c);  // 0077B057 pop ebx
    c.esp = c.esp + 0x10u;  // 0077B058 add esp, 0x10
    return Ret(c);  // 0077B05B ret
}

// BroLvl_buchholz_WaitTillLoop_779060 (00779060): calls ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_GetString, Scr_WaitTill; the script interface's 0x922188, 0x92222C, 0x922620, 0x92261C, 0x9224C0; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_tunisia_WaitTillLoop_4DBE60, 0x004DBE60, of TUNISIA)
void BroLvl_buchholz_WaitTillLoop_779060(X86Context& c) {
    c.esp = c.esp - 0x58u;  // 00779060 sub esp, 0x58
    Push(c, c.ebx);  // 00779063 push ebx
    Push(c, c.ebp);  // 00779064 push ebp
    Push(c, c.esi);  // 00779065 push esi
    c.esi = R32(c.esp + 0x68u);  // 00779066 mov esi, [esp+0x68]
    Push(c, c.edi);  // 0077906A push edi
    Push(c, 0x6730AE8u);  // 0077906B push 0x6730AE8
    Push(c, c.esi);  // 00779070 push esi
    CallAt(c, R32(0x922188u), 0x00779077);  // 00779071 call [0x00922188]
    c.eax = R32(c.esp + 0x78u);  // 00779077 mov eax, [esp+0x78]
    Push(c, 0xA79D83C5u);  // 0077907B push 0xA79D83C5
    Push(c, c.eax);  // 00779080 push eax
    CallAt(c, R32(0x922188u), 0x00779087);  // 00779081 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 00779087 add esp, 0x10
    c.ebx = c.ebx;  // 0077908A lea ebx, [ebx]
loc_00779090:
    Push(c, 0x64u);  // 00779090 push 0x64
    CallAt(c, R32(0x92222Cu), 0x00779098);  // 00779092 call [0x0092222C]
    c.ecx = 0u;  // 00779098 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) <= int32_t(0x5Fu)) ? 1u : 0u);  // 0077909D setle cl
    Push(c, c.esi);  // 007790A0 push esi
    c.ecx = c.ecx - 1u;  // 007790A1 dec ecx
    c.ecx = c.ecx & 0xEF103E23u;  // 007790A2 and ecx, 0xEF103E23
    c.ecx = c.ecx + 0x351DE5u;  // 007790A8 add ecx, 0x351DE5
    c.ebp = c.ecx;  // 007790AE mov ebp, ecx
    W32(c.esp + 0x18u, c.ebp);  // 007790B0 mov [esp+0x18], ebp
    CallAt(c, 0x0011DB20, 0x007790B9);  // 007790B4 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 007790B9 add esp, 0x08
    if (c.eax == 0) {  // 007790BE jnz 0x007790C5
        c.eax = 0x922E94u;  // 007790C0 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 007790C5 push 0xCBA2ABE2
    c.ecx = c.eax;  // 007790CA mov ecx, eax
    CallAt(c, 0x004E9B30, 0x007790D1);  // 007790CC call 0x004E9B30
    c.edi = c.eax;  // 007790D1 mov edi, eax
    c.edx = c.esp + 0x10u;  // 007790D3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 007790D7 push edx
    c.eax = c.esp + 0x70u;  // 007790D8 lea eax, [esp+0x70]
    Push(c, c.eax);  // 007790DC push eax
    c.ecx = c.edi;  // 007790DD mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x007790E4);  // 007790DF call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 007790E4 mov eax, [edi+0x08]
    c.ebx = R32(c.esp + 0x6Cu);  // 007790E7 mov ebx, [esp+0x6C]
    if (c.ebx == c.eax) {  // 007790ED jnz 0x00779112
        c.ecx = c.esp + 0x18u;  // 007790EF lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 007790F3 push ecx
        c.edx = c.esp + 0x2Cu;  // 007790F4 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 007790F8 push edx
        c.ecx = c.edi;  // 007790F9 mov ecx, edi
        W32(c.esp + 0x20u, c.ebp);  // 007790FB mov [esp+0x20], ebp
        W32(c.esp + 0x24u, 0x0u);  // 007790FF mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x0077910C);  // 00779107 call 0x004608A0
        c.ebx = R32(c.eax);  // 0077910C mov ebx, [eax]
        W32(c.esp + 0x6Cu, c.ebx);  // 0077910E mov [esp+0x6C], ebx
    }
    Push(c, c.esi);  // 00779112 push esi
    CallAt(c, 0x0011DB20, 0x00779118);  // 00779113 call 0x0011DB20
    c.edi = c.eax;  // 00779118 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0077911A add esp, 0x04
    if (c.edi == 0) {  // 0077911F jnz 0x00779126
        c.edi = 0x922E94u;  // 00779121 mov edi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 00779126 push 0x9AF3E4C4
    c.ecx = c.edi;  // 0077912B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00779132);  // 0077912D call 0x0011DB70
    if (c.eax == 0) {  // 00779134 jnz 0x00779143
        Push(c, c.eax);  // 00779136 push eax
        Push(c, 0x9AF3E4C4u);  // 00779137 push 0x9AF3E4C4
        c.ecx = c.edi;  // 0077913C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00779143);  // 0077913E call 0x0011EA10
    }
    c.ecx = R32(c.ebx + 0xCu);  // 00779143 mov ecx, [ebx+0x0C]
    Push(c, c.esi);  // 00779146 push esi
    W32(c.eax, c.ecx);  // 00779147 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x0077914E);  // 00779149 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0077914E add esp, 0x04
    if (c.eax == 0) {  // 00779153 jnz 0x0077915A
        c.eax = 0x922E94u;  // 00779155 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 0077915A push 0x1B231515
    c.ecx = c.eax;  // 0077915F mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00779166);  // 00779161 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 00779166 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x70u);  // 0077916E mov edi, [esp+0x70]
    Push(c, c.eax);  // 00779172 push eax
    c.edx = c.esp + 0x3Cu;  // 00779173 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00779177 push edx
    Push(c, c.edi);  // 00779178 push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00779179 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0077917F movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00779185 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x00779191);  // 0077918B call [0x00922620]
    c.eax = R32(c.esp + 0x44u);  // 00779191 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00779195 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 00779199 mov edx, [esp+0x4C]
    Push(c, c.esi);  // 0077919D push esi
    W32(c.esp + 0x60u, c.eax);  // 0077919E mov [esp+0x60], eax
    W32(c.esp + 0x64u, c.ecx);  // 007791A2 mov [esp+0x64], ecx
    W32(c.esp + 0x68u, c.edx);  // 007791A6 mov [esp+0x68], edx
    CallAt(c, 0x0011DB20, 0x007791AF);  // 007791AA call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 007791AF add esp, 0x10
    if (c.eax == 0) {  // 007791B4 jnz 0x007791BB
        c.eax = 0x922E94u;  // 007791B6 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 007791BB push 0x1B231515
    c.ecx = c.eax;  // 007791C0 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x007791C7);  // 007791C2 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 007791C7 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 007791CF push eax
    c.eax = c.esp + 0x48u;  // 007791D0 lea eax, [esp+0x48]
    Push(c, c.eax);  // 007791D4 push eax
    Push(c, c.edi);  // 007791D5 push edi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 007791D6 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 007791DC movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 007791E2 movss [esp+0x58], xmm0
    CallAt(c, R32(0x92261Cu), 0x007791EE);  // 007791E8 call [0x0092261C]
    c.ecx = R32(c.esp + 0x50u);  // 007791EE mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 007791F2 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 007791F6 mov eax, [esp+0x58]
    Push(c, c.esi);  // 007791FA push esi
    W32(c.esp + 0x6Cu, c.ecx);  // 007791FB mov [esp+0x6C], ecx
    W32(c.esp + 0x70u, c.edx);  // 007791FF mov [esp+0x70], edx
    W32(c.esp + 0x74u, c.eax);  // 00779203 mov [esp+0x74], eax
    CallAt(c, 0x0011DB20, 0x0077920C);  // 00779207 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 0077920C add esp, 0x10
    if (c.eax == 0) {  // 00779211 jnz 0x00779218
        c.eax = 0x922E94u;  // 00779213 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00779218 push 0xCBA2ABE2
    c.ecx = c.eax;  // 0077921D mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00779224);  // 0077921F call 0x004E9B30
    c.ecx = c.esp + 0x10u;  // 00779224 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00779228 push ecx
    c.edi = c.eax;  // 00779229 mov edi, eax
    c.edx = c.esp + 0x18u;  // 0077922B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0077922F push edx
    c.ecx = c.edi;  // 00779230 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00779237);  // 00779232 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00779237 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0077923A mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 00779240 jnz 0x00779265
        c.eax = c.esp + 0x20u;  // 00779242 lea eax, [esp+0x20]
        Push(c, c.eax);  // 00779246 push eax
        c.ecx = c.esp + 0x34u;  // 00779247 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0077924B push ecx
        c.ecx = c.edi;  // 0077924C mov ecx, edi
        W32(c.esp + 0x28u, c.ebp);  // 0077924E mov [esp+0x28], ebp
        W32(c.esp + 0x2Cu, 0x0u);  // 00779252 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x0077925F);  // 0077925A call 0x004608A0
        c.eax = R32(c.eax);  // 0077925F mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 00779261 mov [esp+0x14], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 00779265 mov eax, [eax+0x0C]
    Push(c, c.eax);  // 00779268 push eax
    c.edx = c.esp + 0x54u;  // 00779269 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0077926D push edx
    c.eax = c.esp + 0x64u;  // 0077926E lea eax, [esp+0x64]
    Push(c, c.eax);  // 00779272 push eax
    Push(c, 0x54E3B2B6u);  // 00779273 push 0x54E3B2B6
    Push(c, c.esi);  // 00779278 push esi
    CallAt(c, R32(0x9224C0u), 0x0077927F);  // 00779279 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 0077927F add esp, 0x14
    c.eax = 0x54E3B2B6u;  // 00779282 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00779287 push eax
    Push(c, c.ecx);  // 00779288 push ecx
    c.eax = c.esp;  // 00779289 mov eax, esp
    W32(c.eax, c.esi);  // 0077928B mov [eax], esi
    CallAt(c, 0x0011E570, 0x00779292);  // 0077928D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00779292 add esp, 0x08
    goto loc_00779090;  // 00779295 jmp 0x00779090
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00769810) { decomp::BroLvl_buchholz_WaitLoop_769810(ctx); }
DECOMP_FUNC(00774538) { decomp::BroLvl_buchholz_Ev3HouseCrash_WaitTillLoop_774538(ctx); }
DECOMP_FUNC(0077AE20) { decomp::BroLvl_buchholz_WaitFrames_77AE20(ctx); }
DECOMP_FUNC(00779060) { decomp::BroLvl_buchholz_WaitTillLoop_779060(ctx); }
