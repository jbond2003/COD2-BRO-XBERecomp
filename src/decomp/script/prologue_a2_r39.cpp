// script / PROLOGUE mission section, agent 2 round 39: prologue level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_prologue_EndOn_ScrSentient_GetFloat_18_targetname (0041D4A0): calls the script interface's Scr_EndOn, the script interface's ScrSentient_GetFloat_18, the script interface's ScrActor_GetFloat_7e4, the script interface's ScrActor_GetInt_1308, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetInt_7e8, the script interface's ScrSentient_SetInt_30, the script interface's Actor_SetAllowedStances, the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, ScrCall_ScrPathNode_GetTarget, ScrCall_ScrPathNode_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's Scr_QueueNotify, the script interface's Actor_SetAllowedStances, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetInt_7e8, the script interface's ScrSentient_SetInt_30 (notify hashes 0xFFFFFFFF, 0x40800000, 0x447A0000, 0xC1165808, 0xA3CD54E8); sets to 1 the byte +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_EndOn_ScrSentient_GetFloat_18_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0041D4A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0041D4A6 push 0xFFFFFFFF
    Push(c, 0x33B272u);  // 0041D4A8 push 0x33B272
    Push(c, c.eax);  // 0041D4AD push eax
    c.eax = R32(0x921CBCu);  // 0041D4AE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 0041D4B3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0041D4BA sub esp, 0x1C
    ua = c.eax;
    Push(c, c.ebx);  // 0041D4BF push ebx
    Push(c, c.esi);  // 0041D4C0 push esi
    if (ua != 0) {  // 0041D4C1 jz 0x0041D4C8
        c.eax = c.eax + 0x4u;  // 0041D4C3 add eax, 0x04
        goto loc_0041D4CA;  // 0041D4C6 jmp 0x0041D4CA
    }
    c.eax = 0u;  // 0041D4C8 xor eax, eax
loc_0041D4CA:
    c.eax = R32(c.eax);  // 0041D4CA mov eax, [eax]
    Push(c, 0x6C01671u);  // 0041D4CC push 0x6C01671
    Push(c, c.eax);  // 0041D4D1 push eax
    CallAt(c, R32(0x922188u), 0x0041D4D8);  // 0041D4D2 call [0x00922188]
    c.esi = R32(c.esp + 0x3Cu);  // 0041D4D8 mov esi, [esp+0x3C]
    Push(c, c.esi);  // 0041D4DC push esi
    CallAt(c, R32(0x922DF0u), 0x0041D4E3);  // 0041D4DD call [0x00922DF0]
    FstpF(c, c.esp + 0x20u);  // 0041D4E3 fstp [esp+0x20]
    Push(c, c.esi);  // 0041D4E7 push esi
    CallAt(c, R32(0x922D08u), 0x0041D4EE);  // 0041D4E8 call [0x00922D08]
    FstpF(c, c.esp + 0x28u);  // 0041D4EE fstp [esp+0x28]
    Push(c, c.esi);  // 0041D4F2 push esi
    CallAt(c, R32(0x922D20u), 0x0041D4F9);  // 0041D4F3 call [0x00922D20]
    Push(c, 0x40800000u);  // 0041D4F9 push 0x40800000
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0041D4FE cvtsi2ss xmm0, eax
    Push(c, c.esi);  // 0041D502 push esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0041D503 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922DF4u), 0x0041D50F);  // 0041D509 call [0x00922DF4]
    Push(c, 0x447A0000u);  // 0041D50F push 0x447A0000
    Push(c, c.esi);  // 0041D514 push esi
    CallAt(c, R32(0x922D0Cu), 0x0041D51B);  // 0041D515 call [0x00922D0C]
    Push(c, 0x0u);  // 0041D51B push 0x00
    Push(c, c.esi);  // 0041D51D push esi
    CallAt(c, R32(0x922D24u), 0x0041D524);  // 0041D51E call [0x00922D24]
    Push(c, 0x1u);  // 0041D524 push 0x01
    Push(c, c.esi);  // 0041D526 push esi
    CallAt(c, R32(0x922D14u), 0x0041D52D);  // 0041D527 call [0x00922D14]
    Push(c, 0x1u);  // 0041D52D push 0x01
    Push(c, c.esi);  // 0041D52F push esi
    CallAt(c, R32(0x922E0Cu), 0x0041D536);  // 0041D530 call [0x00922E0C]
    Push(c, 0xC1165808u);  // 0041D536 push 0xC1165808
    Push(c, 0xC1165808u);  // 0041D53B push 0xC1165808
    Push(c, 0xC1165808u);  // 0041D540 push 0xC1165808
    Push(c, c.esi);  // 0041D545 push esi
    CallAt(c, R32(0x922710u), 0x0041D54C);  // 0041D546 call [0x00922710]
    c.esp = c.esp + 0x4Cu;  // 0041D54C add esp, 0x4C
loc_0041D550:
    c.eax = R32(c.esp + 0x38u);  // 0041D550 mov eax, [esp+0x38]
    if (c.eax == 0) goto loc_0041D617;  // 0041D556 jz 0x0041D617
    if (c.eax == 0xFFFFFFFFu) goto loc_0041D617;  // 0041D55F jz 0x0041D617
    c.eax = c.esp + 0x38u;  // 0041D565 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0041D569 push eax
    Push(c, c.esi);  // 0041D56A push esi
    CallAt(c, R32(0x922688u), 0x0041D571);  // 0041D56B call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0041D571 add esp, 0x08
    c.eax = 0x32304Cu;  // 0041D574 mov eax, 0x32304C
    Push(c, c.eax);  // 0041D579 push eax
    Push(c, c.ecx);  // 0041D57A push ecx
    c.eax = c.esp;  // 0041D57B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0041D57D mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0041D581 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0041D588);  // 0041D583 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0041D588 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0041D58B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0041D58F push ecx
    c.ecx = c.esp + 0x3Cu;  // 0041D590 lea ecx, [esp+0x3C]
    CallAt(c, 0x00119A80, 0x0041D599);  // 0041D594 call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 0041D59C lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0041D5A0 setnz bl
    CallAt(c, 0x0011D640, 0x0041D5A8);  // 0041D5A3 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0041D550;  // 0041D5AA jz 0x0041D550
    Push(c, 0x82DDA8u);  // 0041D5AC push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0041D5B1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0041D5BA);  // 0041D5B5 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0041D5BA lea edx, [esp+0x10]
    Push(c, c.edx);  // 0041D5BE push edx
    c.ecx = c.esp + 0x3Cu;  // 0041D5BF lea ecx, [esp+0x3C]
    W32(c.esp + 0x30u, 0x0u);  // 0041D5C3 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x00119A80, 0x0041D5D0);  // 0041D5CB call 0x00119A80
    Push(c, 0x0u);  // 0041D5D0 push 0x00
    Push(c, 0x0u);  // 0041D5D2 push 0x00
    c.ecx = c.esp + 0x10u;  // 0041D5D4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0041D5D8 push ecx
    Push(c, c.eax);  // 0041D5D9 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0041D5DA mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221CCu), 0x0041D5E5);  // 0041D5DF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0041D5E5 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 0041D5EB jnz 0x0041D5EF
        c.eax = 0u;  // 0041D5ED xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 0041D5EF lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.eax);  // 0041D5F3 mov [esp+0x38], eax
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0041D5F7 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0041D601);  // 0041D5FC call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0041D601 lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0041D605 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041D612);  // 0041D60D call 0x0011D640
    goto loc_0041D550;  // 0041D612 jmp 0x0041D550
loc_0041D617:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 0041D617 mov al, byte ptr [esp+0x3C]
    if ((c.eax & 0xFF) == 0) goto loc_0041D640;  // 0041D61D jz 0x0041D640
    c.eax = R32(0x921CBCu);  // 0041D61F mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0041D626 jz 0x0041D62D
        c.eax = c.eax + 0x4u;  // 0041D628 add eax, 0x04
        goto loc_0041D62F;  // 0041D62B jmp 0x0041D62F
    }
    c.eax = 0u;  // 0041D62D xor eax, eax
loc_0041D62F:
    c.edx = R32(c.eax);  // 0041D62F mov edx, [eax]
    Push(c, 0xA3CD54E8u);  // 0041D631 push 0xA3CD54E8
    Push(c, c.edx);  // 0041D636 push edx
    CallAt(c, R32(0x9221A4u), 0x0041D63D);  // 0041D637 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0041D63D add esp, 0x08
loc_0041D640:
    Push(c, 0x738B1A5u);  // 0041D640 push 0x738B1A5
    Push(c, 0xC1165808u);  // 0041D645 push 0xC1165808
    Push(c, 0x70B89A4u);  // 0041D64A push 0x70B89A4
    Push(c, c.esi);  // 0041D64F push esi
    CallAt(c, R32(0x922710u), 0x0041D656);  // 0041D650 call [0x00922710]
    c.eax = R32(c.esp + 0x24u);  // 0041D656 mov eax, [esp+0x24]
    Push(c, c.eax);  // 0041D65A push eax
    Push(c, c.esi);  // 0041D65B push esi
    CallAt(c, R32(0x922DF4u), 0x0041D662);  // 0041D65C call [0x00922DF4]
    c.ecx = R32(c.esp + 0x30u);  // 0041D662 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 0041D666 push ecx
    Push(c, c.esi);  // 0041D667 push esi
    CallAt(c, R32(0x922D0Cu), 0x0041D66E);  // 0041D668 call [0x00922D0C]
    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x3Cu)));  // 0041D66E cvttss2si edx, [esp+0x3C]
    Push(c, c.edx);  // 0041D674 push edx
    Push(c, c.esi);  // 0041D675 push esi
    CallAt(c, R32(0x922D24u), 0x0041D67C);  // 0041D676 call [0x00922D24]
    Push(c, 0x0u);  // 0041D67C push 0x00
    Push(c, c.esi);  // 0041D67E push esi
    CallAt(c, R32(0x922D14u), 0x0041D685);  // 0041D67F call [0x00922D14]
    Push(c, 0x0u);  // 0041D685 push 0x00
    Push(c, c.esi);  // 0041D687 push esi
    CallAt(c, R32(0x922E0Cu), 0x0041D68E);  // 0041D688 call [0x00922E0C]
    c.ecx = R32(c.esp + 0x5Cu);  // 0041D68E mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x38u;  // 0041D692 add esp, 0x38
    c.esi = Pop(c);  // 0041D695 pop esi
    W32(c.fs_base, c.ecx);  // 0041D696 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0041D69D pop ebx
    c.esp = c.esp + 0x28u;  // 0041D69E add esp, 0x28
    return Ret(c);  // 0041D6A1 ret
}

// BroLvl_prologue_h4a3b5a6c_PlaySound_tankMove (00420850): calls ScrField_h4a3b5a6c ("tankMove"), the script interface's GScr_PlaySound, the script interface's Scr_EndOn (2 times), the script interface's 0x170E0, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, ScrField_h4a3b5a6c, the script interface's GScr_FreeSound, Scr_Wait, ScrField_h4a3b5a6c ("tankMove"), the script interface's GScr_PlaySound, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_prologue_h4a3b5a6c_PlaySound_tankMove(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00420850 push 0xFFFFFFFF
    Push(c, 0x33B580u);  // 00420852 push 0x33B580
    c.eax = R32(c.fs_base);  // 00420857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042085D push eax
    W32(c.fs_base, c.esp);  // 0042085E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 00420865 sub esp, 0x50
    Push(c, c.ebx);  // 00420868 push ebx
    Push(c, c.ebp);  // 00420869 push ebp
    Push(c, c.esi);  // 0042086A push esi
    Push(c, c.edi);  // 0042086B push edi
    Push(c, 0x7F51D0u);  // 0042086C push 0x7F51D0
    c.ecx = c.esp + 0x14u;  // 00420871 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0042087A);  // 00420875 call 0x0011EB50
    c.esi = R32(c.esp + 0x70u);  // 0042087A mov esi, [esp+0x70]
    Push(c, c.ecx);  // 0042087E push ecx
    c.eax = c.esp;  // 0042087F mov eax, esp
    W32(c.esp + 0x6Cu, 0x0u);  // 00420881 mov dword ptr [esp+0x6C], 0x00
    W32(c.esp + 0x18u, c.esp);  // 00420889 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0042088D mov [eax], esi
    CallAt(c, 0x00193E30, 0x00420894);  // 0042088F call 0x00193E30
    Push(c, 0x0u);  // 00420894 push 0x00
    Push(c, 0x0u);  // 00420896 push 0x00
    c.edi = c.eax;  // 00420898 mov edi, eax
    Push(c, 0x0u);  // 0042089A push 0x00
    c.eax = c.esp + 0x20u;  // 0042089C lea eax, [esp+0x20]
    Push(c, c.eax);  // 004208A0 push eax
    Push(c, c.esi);  // 004208A1 push esi
    CallAt(c, R32(0x9221DCu), 0x004208A8);  // 004208A2 call [0x009221DC]
    c.esp = c.esp + 0x18u;  // 004208A8 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 004208AB lea ecx, [esp+0x10]
    W32(c.edi, c.eax);  // 004208AF mov [edi], eax
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 004208B1 mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004208BE);  // 004208B9 call 0x0011D640
    Push(c, 0x6730AE8u);  // 004208BE push 0x6730AE8
    Push(c, c.esi);  // 004208C3 push esi
    SetLow8(c.ebx, 0x1u);  // 004208C4 mov bl, 0x01
    CallAt(c, R32(0x922188u), 0x004208CC);  // 004208C6 call [0x00922188]
    Push(c, 0x22A5E972u);  // 004208CC push 0x22A5E972
    Push(c, c.esi);  // 004208D1 push esi
    CallAt(c, R32(0x922188u), 0x004208D8);  // 004208D2 call [0x00922188]
    c.ebp = R32(c.esp + 0x84u);  // 004208D8 mov ebp, [esp+0x84]
    c.esp = c.esp + 0x10u;  // 004208DF add esp, 0x10
loc_004208E2:
    Push(c, c.esi);  // 004208E2 push esi
    CallAt(c, R32(0x922B38u), 0x004208E9);  // 004208E3 call [0x00922B38]
    x87_push(c, double(F(0x83EBA8u)));  // 004208E9 fld [0x0083EBA8]
    c.esp = c.esp + 0x4u;  // 004208EF add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004208F2 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004208F4 fstp st0
    if (da > db) {  // 004208F6 jbe 0x004208FF
        c.eax = 0x1u;  // 004208F8 mov eax, 0x01
        goto loc_00420901;  // 004208FD jmp 0x00420901
    }
    c.eax = 0u;  // 004208FF xor eax, eax
loc_00420901:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00420901 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0042090C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00420997;  // 00420910 jp 0x00420997
    c.ecx = R32(0x921CD0u);  // 00420916 mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 0042091C push ecx
    c.edx = c.esp + 0x40u;  // 0042091D lea edx, [esp+0x40]
    Push(c, c.edx);  // 00420921 push edx
    CallAt(c, R32(0x922B20u), 0x00420928);  // 00420922 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00420928 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 0042092A mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0042092E mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00420931 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00420935 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x50u;  // 00420938 lea ecx, [esp+0x50]
    Push(c, c.esi);  // 0042093C push esi
    Push(c, c.ecx);  // 0042093D push ecx
    W32(c.esp + 0x30u, c.eax);  // 0042093E mov [esp+0x30], eax
    CallAt(c, R32(0x922B20u), 0x00420948);  // 00420942 call [0x00922B20]
    c.edx = R32(c.eax);  // 00420948 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 0042094A mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0042094E mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 00420951 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 00420955 mov edx, [eax+0x08]
    c.eax = c.esp + 0x28u;  // 00420958 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0042095C push eax
    c.ecx = c.esp + 0x38u;  // 0042095D lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00420961 push ecx
    W32(c.esp + 0x44u, c.edx);  // 00420962 mov [esp+0x44], edx
    CallAt(c, R32(0x92226Cu), 0x0042096C);  // 00420966 call [0x0092226C]
    x87_push(c, double(F(0x7F51CCu)));  // 0042096C fld [0x007F51CC]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00420972 fxch st1
    c.esp = c.esp + 0x18u;  // 00420974 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00420977 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00420979 fstp st0
    if (da > db) {  // 0042097B jbe 0x00420984
        c.eax = 0x1u;  // 0042097D mov eax, 0x01
        goto loc_00420986;  // 00420982 jmp 0x00420986
    }
    c.eax = 0u;  // 00420984 xor eax, eax
loc_00420986:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00420986 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00420991 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004209C2;  // 00420995 jnp 0x004209C2
loc_00420997:
    Push(c, c.ecx);  // 00420997 push ecx
    c.eax = c.esp;  // 00420998 mov eax, esp
    SetLow8(c.ebx, 0u);  // 0042099A xor bl, bl
    W32(c.esp + 0x78u, c.esp);  // 0042099C mov [esp+0x78], esp
    W32(c.eax, c.esi);  // 004209A0 mov [eax], esi
    CallAt(c, 0x00193E30, 0x004209A7);  // 004209A2 call 0x00193E30
    c.edx = R32(c.eax);  // 004209A7 mov edx, [eax]
    Push(c, c.edx);  // 004209A9 push edx
    CallAt(c, R32(0x9221F4u), 0x004209B0);  // 004209AA call [0x009221F4]
    Push(c, 0x3E800000u);  // 004209B0 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x004209BA);  // 004209B5 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004209BA add esp, 0x0C
    goto loc_004208E2;  // 004209BD jmp 0x004208E2
loc_004209C2:
    if ((c.ebx & 0xFF) == 0) {  // 004209C4 jnz 0x00420A19
        Push(c, 0x7F51D0u);  // 004209C6 push 0x7F51D0
        c.ecx = c.esp + 0x74u;  // 004209CB lea ecx, [esp+0x74]
        SetLow8(c.ebx, 0x1u);  // 004209CF mov bl, 0x01
        CallAt(c, 0x0011EB50, 0x004209D6);  // 004209D1 call 0x0011EB50
        Push(c, c.ecx);  // 004209D6 push ecx
        c.eax = c.esp;  // 004209D7 mov eax, esp
        W32(c.esp + 0x6Cu, 0x1u);  // 004209D9 mov dword ptr [esp+0x6C], 0x01
        W32(c.esp + 0x78u, c.esp);  // 004209E1 mov [esp+0x78], esp
        W32(c.eax, c.esi);  // 004209E5 mov [eax], esi
        CallAt(c, 0x00193E30, 0x004209EC);  // 004209E7 call 0x00193E30
        Push(c, 0x0u);  // 004209EC push 0x00
        Push(c, 0x0u);  // 004209EE push 0x00
        c.edi = c.eax;  // 004209F0 mov edi, eax
        Push(c, 0x0u);  // 004209F2 push 0x00
        c.eax = c.esp + 0x80u;  // 004209F4 lea eax, [esp+0x80]
        Push(c, c.eax);  // 004209FB push eax
        Push(c, c.esi);  // 004209FC push esi
        CallAt(c, R32(0x9221DCu), 0x00420A03);  // 004209FD call [0x009221DC]
        c.esp = c.esp + 0x18u;  // 00420A03 add esp, 0x18
        c.ecx = c.esp + 0x70u;  // 00420A06 lea ecx, [esp+0x70]
        W32(c.edi, c.eax);  // 00420A0A mov [edi], eax
        W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 00420A0C mov dword ptr [esp+0x68], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00420A19);  // 00420A14 call 0x0011D640
    }
    c.ecx = c.esp + 0x54u;  // 00420A19 lea ecx, [esp+0x54]
    Push(c, c.esi);  // 00420A1D push esi
    Push(c, c.ecx);  // 00420A1E push ecx
    CallAt(c, R32(0x922B20u), 0x00420A25);  // 00420A1F call [0x00922B20]
    c.edx = R32(c.eax);  // 00420A25 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00420A27 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00420A2B mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00420A2E mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00420A32 mov edx, [eax+0x08]
    Push(c, 0x44000000u);  // 00420A35 push 0x44000000
    c.eax = c.esp + 0x3Cu;  // 00420A3A lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00420A3E push eax
    Push(c, 0x3E800000u);  // 00420A3F push 0x3E800000
    Push(c, c.ebp);  // 00420A44 push ebp
    W32(c.esp + 0x50u, c.edx);  // 00420A45 mov [esp+0x50], edx
    CallAt(c, R32(0x922444u), 0x00420A4F);  // 00420A49 call [0x00922444]
    Push(c, 0x3E4CCCCDu);  // 00420A4F push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00420A59);  // 00420A54 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00420A59 add esp, 0x1C
    goto loc_004208E2;  // 00420A5C jmp 0x004208E2
}

// BroLvl_prologue_ScrIface_Jump9E8_ScriptKeyTable_Find_script_origin (00424680): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_PlaySound ("stuka_impact_dirt"), the script interface's GScr_DoDamage, Scr_WaitTill, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_WaitFrames, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_prologue_ScrIface_Jump9E8_ScriptKeyTable_Find_script_origin(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00424680 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00424686 push 0xFFFFFFFF
    Push(c, 0x33B733u);  // 00424688 push 0x33B733
    Push(c, c.eax);  // 0042468D push eax
    W32(c.fs_base, c.esp);  // 0042468E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00424695 sub esp, 0x10
    Push(c, c.ebx);  // 00424698 push ebx
    Push(c, c.ebp);  // 00424699 push ebp
    c.ebp = R32(c.esp + 0x28u);  // 0042469A mov ebp, [esp+0x28]
    Push(c, c.esi);  // 0042469E push esi
    Push(c, c.edi);  // 0042469F push edi
    Push(c, c.ebp);  // 004246A0 push ebp
    SetLow8(c.ebx, 0u);  // 004246A1 xor bl, bl
    c.edi = 0u;  // 004246A3 xor edi, edi
    CallAt(c, 0x0011DB20, 0x004246AA);  // 004246A5 call 0x0011DB20
    c.esi = c.eax;  // 004246AA mov esi, eax
    c.esp = c.esp + 0x4u;  // 004246AC add esp, 0x04
    if (c.esi == 0) {  // 004246B1 jnz 0x004246B8
        c.esi = 0x922E94u;  // 004246B3 mov esi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 004246B8 push 0x408E5187
    c.ecx = c.esi;  // 004246BD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004246C4);  // 004246BF call 0x0011DB70
    if (c.eax == 0) {  // 004246C6 jnz 0x004246DA
        c.eax = R32(0x922EC0u);  // 004246C8 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004246CD push eax
        Push(c, 0x408E5187u);  // 004246CE push 0x408E5187
        c.ecx = c.esi;  // 004246D3 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004246DA);  // 004246D5 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 004246DA mov eax, [eax]
    c.ecx = 0u;  // 004246DC xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0xFu)) ? 1u : 0u);  // 004246E1 setl cl
    c.eax = c.ecx;  // 004246E4 mov eax, ecx
    if (c.eax != 0) {  // 004246E8 jz 0x004247A6
        Push(c, c.ebp);  // 004246EE push ebp
        CallAt(c, 0x0011DB20, 0x004246F4);  // 004246EF call 0x0011DB20
        c.esi = c.eax;  // 004246F4 mov esi, eax
        c.esp = c.esp + 0x4u;  // 004246F6 add esp, 0x04
        if (c.esi == 0) {  // 004246FB jnz 0x00424702
            c.esi = 0x922E94u;  // 004246FD mov esi, 0x922E94
        }
        Push(c, 0x408E5187u);  // 00424702 push 0x408E5187
        c.ecx = c.esi;  // 00424707 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0042470E);  // 00424709 call 0x0011DB70
        if (c.eax == 0) {  // 00424710 jnz 0x00424724
            c.eax = R32(0x922EC0u);  // 00424712 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00424717 push eax
            Push(c, 0x408E5187u);  // 00424718 push 0x408E5187
            c.ecx = c.esi;  // 0042471D mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00424724);  // 0042471F call 0x0011EA10
        }
        c.edx = R32(c.eax);  // 00424724 mov edx, [eax]
        c.edx = c.edx + 1u;  // 00424726 inc edx
        Push(c, 0x83AB88u);  // 00424727 push 0x83AB88
        c.ecx = c.esp + 0x14u;  // 0042472C lea ecx, [esp+0x14]
        W32(c.eax, c.edx);  // 00424730 mov [eax], edx
        c.ebx = 0x1u;  // 00424732 mov ebx, 0x01
        CallAt(c, 0x0011EB50, 0x0042473C);  // 00424737 call 0x0011EB50
        Push(c, 0x0u);  // 0042473C push 0x00
        c.edx = c.esp + 0x38u;  // 0042473E lea edx, [esp+0x38]
        Push(c, c.edx);  // 00424742 push edx
        c.eax = c.esp + 0x18u;  // 00424743 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00424747 push eax
        W32(c.esp + 0x34u, 0x0u);  // 00424748 mov dword ptr [esp+0x34], 0x00
        CallAt(c, R32(0x9222F0u), 0x00424756);  // 00424750 call [0x009222F0]
        c.esi = c.esi | 0xFFFFFFFFu;  // 00424756 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0xCu;  // 00424759 add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 0042475C lea ecx, [esp+0x10]
        c.edi = c.eax;  // 00424760 mov edi, eax
        W32(c.esp + 0x28u, c.esi);  // 00424762 mov [esp+0x28], esi
        CallAt(c, 0x0011D640, 0x0042476B);  // 00424766 call 0x0011D640
        Push(c, 0x7F5228u);  // 0042476B push 0x7F5228
        c.ecx = c.esp + 0x14u;  // 00424770 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00424779);  // 00424774 call 0x0011EB50
        Push(c, 0x0u);  // 00424779 push 0x00
        Push(c, 0x0u);  // 0042477B push 0x00
        Push(c, 0x75C3B1BCu);  // 0042477D push 0x75C3B1BC
        c.ecx = c.esp + 0x1Cu;  // 00424782 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00424786 push ecx
        Push(c, c.edi);  // 00424787 push edi
        W32(c.esp + 0x3Cu, c.ebx);  // 00424788 mov [esp+0x3C], ebx
        CallAt(c, R32(0x9221DCu), 0x00424792);  // 0042478C call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00424792 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 00424795 lea ecx, [esp+0x10]
        W32(c.esp + 0x28u, c.esi);  // 00424799 mov [esp+0x28], esi
        CallAt(c, 0x0011D640, 0x004247A2);  // 0042479D call 0x0011D640
        c.ebp = R32(c.esp + 0x30u);  // 004247A2 mov ebp, [esp+0x30]
    }
    c.ecx = R32(c.esp + 0x40u);  // 004247A6 mov ecx, [esp+0x40]
    c.eax = 0u;  // 004247AA xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(0x40u)) ? 1u : 0u);  // 004247AF setl al
    if (c.eax != 0) {  // 004247B4 jz 0x0042481C
        c.edx = 0x64u;  // 004247B6 mov edx, 0x64
        c.edx = c.edx - c.ecx;  // 004247BB sub edx, ecx
        c.xmm[0].f[0] = float(int32_t(c.edx));  // 004247BD cvtsi2ss xmm0, edx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 004247C1 mulss xmm0, [0x0083EB24]
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 004247C9 cvttss2si eax, xmm0
        LoadSS(c, 0, R32(0x7F5CE0u));  // 004247CD movss xmm0, dword ptr [0x007F5CE0]
        W32(c.esp + 0x40u, c.eax);  // 004247D5 mov [esp+0x40], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004247D9 fild [esp+0x40]
        c.eax = R32(0x921CD0u);  // 004247DD mov eax, [0x00921CD0]
        c.ecx = c.esp + 0x14u;  // 004247E2 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004247E6 push ecx
        FstpF(c, c.esp + 0x44u);  // 004247E7 fstp [esp+0x44]
        c.edx = R32(c.esp + 0x44u);  // 004247EB mov edx, [esp+0x44]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004247EF movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x7F5CDCu));  // 004247F5 movss xmm0, dword ptr [0x007F5CDC]
        Push(c, c.edx);  // 004247FD push edx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004247FE movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(0x83F158u));  // 00424804 movss xmm0, dword ptr [0x0083F158]
        Push(c, c.eax);  // 0042480C push eax
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0042480D movss [esp+0x28], xmm0
        CallAt(c, R32(0x922558u), 0x00424819);  // 00424813 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 00424819 add esp, 0x0C
    }
    if ((c.ebx & 0xFF) != 0) {  // 0042481E jz 0x0042488A
        c.eax = 0x75C3B1BCu;  // 00424820 mov eax, 0x75C3B1BC
        Push(c, c.eax);  // 00424825 push eax
        Push(c, c.ecx);  // 00424826 push ecx
        c.eax = c.esp;  // 00424827 mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 00424829 mov [esp+0x48], esp
        W32(c.eax, c.edi);  // 0042482D mov [eax], edi
        CallAt(c, 0x0011E570, 0x00424834);  // 0042482F call 0x0011E570
        Push(c, 0x3E800000u);  // 00424834 push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x0042483E);  // 00424839 call 0x0011E4F0
        Push(c, c.ebp);  // 0042483E push ebp
        CallAt(c, 0x0011DB20, 0x00424844);  // 0042483F call 0x0011DB20
        c.esi = c.eax;  // 00424844 mov esi, eax
        c.esp = c.esp + 0x10u;  // 00424846 add esp, 0x10
        if (c.esi == 0) {  // 0042484B jnz 0x00424852
            c.esi = 0x922E94u;  // 0042484D mov esi, 0x922E94
        }
        Push(c, 0x408E5187u);  // 00424852 push 0x408E5187
        c.ecx = c.esi;  // 00424857 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0042485E);  // 00424859 call 0x0011DB70
        if (c.eax == 0) {  // 00424860 jnz 0x00424874
            c.eax = R32(0x922EC0u);  // 00424862 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00424867 push eax
            Push(c, 0x408E5187u);  // 00424868 push 0x408E5187
            c.ecx = c.esi;  // 0042486D mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00424874);  // 0042486F call 0x0011EA10
        }
        c.ebx = R32(c.eax);  // 00424874 mov ebx, [eax]
        c.ebx = c.ebx - 1u;  // 00424876 dec ebx
        Push(c, 0x0u);  // 00424877 push 0x00
        W32(c.eax, c.ebx);  // 00424879 mov [eax], ebx
        CallAt(c, 0x0011E540, 0x00424880);  // 0042487B call 0x0011E540
        Push(c, c.edi);  // 00424880 push edi
        CallAt(c, R32(0x922540u), 0x00424887);  // 00424881 call [0x00922540]
        c.esp = c.esp + 0x8u;  // 00424887 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x20u);  // 0042488A mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0042488E pop edi
    c.esi = Pop(c);  // 0042488F pop esi
    c.ebp = Pop(c);  // 00424890 pop ebp
    W32(c.fs_base, c.ecx);  // 00424891 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00424898 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00424899 add esp, 0x1C
    return Ret(c);  // 0042489C ret
}

// BroLvl_prologue_Event1DozerBlade (004269C0): calls the script interface's GScr_DisconnectPaths, ScrField_h4a3b5a6c_IsDefined, ScrField_h4a3b5a6c, the script interface's GScr_FreeSound, ScrField_stuka_wing_IsDefined_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Delete, Scr_WaitFrames, ScrCall_ScrEnt_GetTargetname, Scr_HashScriptString, the script interface's GScr_GetEntArray ("event1_dozer_blade"), the script interface's GScr_Delete, Scr_Wait, the script interface's GScr_Delete, the script interface's ScrEnt_GetHealth, ScrCall_ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, BroScr_DeleteUndroppedBombs, Scr_HashName ("prologue::Vehicle_TankDeath"), the script interface's GScr_GetEntVar, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_prologue_Event1DozerBlade(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004269C0 push 0xFFFFFFFF
    Push(c, 0x33B82Du);  // 004269C2 push 0x33B82D
    c.eax = R32(c.fs_base);  // 004269C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004269CD push eax
    W32(c.fs_base, c.esp);  // 004269CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004269D5 sub esp, 0x18
    Push(c, c.esi);  // 004269D8 push esi
    Push(c, c.edi);  // 004269D9 push edi
    c.edi = R32(c.esp + 0x30u);  // 004269DA mov edi, [esp+0x30]
    Push(c, c.edi);  // 004269DE push edi
    CallAt(c, R32(0x922570u), 0x004269E5);  // 004269DF call [0x00922570]
    c.eax = c.esp;  // 004269E5 mov eax, esp
    W32(c.eax, c.edi);  // 004269E7 mov [eax], edi
    c.eax = c.esp + 0xFu;  // 004269E9 lea eax, [esp+0x0F]
    W32(c.esp + 0x10u, c.esp);  // 004269ED mov [esp+0x10], esp
    Push(c, c.eax);  // 004269F1 push eax
    CallAt(c, 0x00193E70, 0x004269F7);  // 004269F2 call 0x00193E70
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 004269F7 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004269F9 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004269FE jz 0x00426A1A
        Push(c, c.ecx);  // 00426A00 push ecx
        c.eax = c.esp;  // 00426A01 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 00426A03 mov [esp+0x10], esp
        W32(c.eax, c.edi);  // 00426A07 mov [eax], edi
        CallAt(c, 0x00193E30, 0x00426A0E);  // 00426A09 call 0x00193E30
        c.eax = R32(c.eax);  // 00426A0E mov eax, [eax]
        Push(c, c.eax);  // 00426A10 push eax
        CallAt(c, R32(0x9221F4u), 0x00426A17);  // 00426A11 call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 00426A17 add esp, 0x08
    }
    Push(c, c.ecx);  // 00426A1A push ecx
    c.eax = c.esp;  // 00426A1B mov eax, esp
    c.esi = c.esp + 0xFu;  // 00426A1D lea esi, [esp+0x0F]
    W32(c.esp + 0x10u, c.esp);  // 00426A21 mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 00426A25 mov [eax], edi
    CallAt(c, 0x00422C90, 0x00426A2C);  // 00426A27 call 0x00422C90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00426A2C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00426A2E add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00426A33 jz 0x00426A79
        Push(c, c.edi);  // 00426A35 push edi
        CallAt(c, 0x0011DB20, 0x00426A3B);  // 00426A36 call 0x0011DB20
        c.esi = c.eax;  // 00426A3B mov esi, eax
        c.esp = c.esp + 0x4u;  // 00426A3D add esp, 0x04
        if (c.esi == 0) {  // 00426A42 jnz 0x00426A49
            c.esi = 0x922E94u;  // 00426A44 mov esi, 0x922E94
        }
        Push(c, 0x7C43E15u);  // 00426A49 push 0x7C43E15
        c.ecx = c.esi;  // 00426A4E mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00426A55);  // 00426A50 call 0x0011DB70
        if (c.eax == 0) {  // 00426A57 jnz 0x00426A66
            Push(c, c.eax);  // 00426A59 push eax
            Push(c, 0x7C43E15u);  // 00426A5A push 0x7C43E15
            c.ecx = c.esi;  // 00426A5F mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00426A66);  // 00426A61 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00426A66 mov eax, [eax]
        Push(c, c.eax);  // 00426A68 push eax
        CallAt(c, R32(0x922540u), 0x00426A6F);  // 00426A69 call [0x00922540]
        Push(c, 0x0u);  // 00426A6F push 0x00
        CallAt(c, 0x0011E540, 0x00426A76);  // 00426A71 call 0x0011E540
        c.esp = c.esp + 0x8u;  // 00426A76 add esp, 0x08
    }
    c.ecx = c.esp + 0xCu;  // 00426A79 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00426A7D push ecx
    c.ecx = c.esp + 0x34u;  // 00426A7E lea ecx, [esp+0x34]
    CallAt(c, 0x00119EF0, 0x00426A87);  // 00426A82 call 0x00119EF0
    Push(c, c.eax);  // 00426A87 push eax
    c.edx = c.esp + 0x14u;  // 00426A88 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00426A8C push edx
    W32(c.esp + 0x30u, 0x2u);  // 00426A8D mov dword ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D8B0, 0x00426A9A);  // 00426A95 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 00426A9A add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00426A9D lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00426AA1 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00426AAE);  // 00426AA9 call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 00426AAE mov eax, [esp+0x10]
    if (c.eax == 0xCB22A97Eu) {  // 00426AB7 jnz 0x00426B07
        Push(c, 0x7F5E38u);  // 00426AB9 push 0x7F5E38
        c.ecx = c.esp + 0x34u;  // 00426ABE lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x00426AC7);  // 00426AC2 call 0x0011EB50
        Push(c, 0x0u);  // 00426AC7 push 0x00
        Push(c, 0x0u);  // 00426AC9 push 0x00
        Push(c, 0x0u);  // 00426ACB push 0x00
        c.eax = c.esp + 0x3Cu;  // 00426ACD lea eax, [esp+0x3C]
        Push(c, 0xD786B4Cu);  // 00426AD1 push 0xD786B4C
        Push(c, c.eax);  // 00426AD6 push eax
        W32(c.esp + 0x3Cu, 0x3u);  // 00426AD7 mov dword ptr [esp+0x3C], 0x03
        CallAt(c, R32(0x9221C4u), 0x00426AE5);  // 00426ADF call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 00426AE5 add esp, 0x14
        c.ecx = c.esp + 0x30u;  // 00426AE8 lea ecx, [esp+0x30]
        c.esi = c.eax;  // 00426AEC mov esi, eax
        W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00426AEE mov dword ptr [esp+0x28], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00426AFB);  // 00426AF6 call 0x0011D640
        Push(c, c.esi);  // 00426AFB push esi
        CallAt(c, R32(0x922540u), 0x00426B02);  // 00426AFC call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00426B02 add esp, 0x04
        goto loc_00426B78;  // 00426B05 jmp 0x00426B78
    }
    if (c.eax == 0xABC10CD9u) {  // 00426B0C jnz 0x00426B24
        Push(c, 0x40A00000u);  // 00426B0E push 0x40A00000
        CallAt(c, 0x0011E4F0, 0x00426B18);  // 00426B13 call 0x0011E4F0
        Push(c, c.edi);  // 00426B18 push edi
        CallAt(c, R32(0x922540u), 0x00426B1F);  // 00426B19 call [0x00922540]
        c.esp = c.esp + 0x8u;  // 00426B1F add esp, 0x08
        goto loc_00426B78;  // 00426B22 jmp 0x00426B78
    }
    if (c.eax != 0xABC12CD9u) goto loc_00426B78;  // 00426B29 jnz 0x00426B78
    c.ecx = R32(0x921CBCu);  // 00426B2B mov ecx, [0x00921CBC]
    if (R32(c.ecx + 0x844u) != 0x4E43DFD6u) goto loc_00426B78;  // 00426B3B jnz 0x00426B78
    Push(c, c.edi);  // 00426B3D push edi
    CallAt(c, R32(0x922B90u), 0x00426B44);  // 00426B3E call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00426B44 add esp, 0x04
    c.edx = c.esp + 0x14u;  // 00426B47 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00426B4B push edx
    c.ecx = c.esp + 0x34u;  // 00426B4C lea ecx, [esp+0x34]
    c.esi = c.eax;  // 00426B50 mov esi, eax
    CallAt(c, 0x00119DA0, 0x00426B57);  // 00426B52 call 0x00119DA0
    Push(c, 0x3F800000u);  // 00426B57 push 0x3F800000
    Push(c, c.ecx);  // 00426B5C push ecx
    c.esi = c.esi + 0x64u;  // 00426B5D add esi, 0x64
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00426B60 cvtsi2ss xmm0, esi
    W32(c.esp, c.xmm[0].u[0]);  // 00426B64 movss [esp], xmm0
    Push(c, 0x43480000u);  // 00426B69 push 0x43480000
    Push(c, c.eax);  // 00426B6E push eax
    CallAt(c, R32(0x922428u), 0x00426B75);  // 00426B6F call [0x00922428]
    c.esp = c.esp + 0x10u;  // 00426B75 add esp, 0x10
loc_00426B78:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 00426B78 mov al, byte ptr [esp+0x34]
    if ((c.eax & 0xFF) != 0) {  // 00426B7E jz 0x00426BB6
        Push(c, c.ecx);  // 00426B80 push ecx
        c.eax = c.esp;  // 00426B81 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 00426B83 mov [esp+0x34], esp
        W32(c.eax, c.edi);  // 00426B87 mov [eax], edi
        CallAt(c, 0x0014B780, 0x00426B8E);  // 00426B89 call 0x0014B780
        c.eax = c.esp + 0x38u;  // 00426B8E lea eax, [esp+0x38]
        Push(c, 0x7F5148u);  // 00426B92 push 0x7F5148
        Push(c, c.eax);  // 00426B97 push eax
        CallAt(c, 0x0011D890, 0x00426B9D);  // 00426B98 call 0x0011D890
        c.eax = R32(c.eax);  // 00426B9D mov eax, [eax]
        Push(c, c.eax);  // 00426B9F push eax
        Push(c, 0x6730AE8u);  // 00426BA0 push 0x6730AE8
        Push(c, c.edi);  // 00426BA5 push edi
        CallAt(c, R32(0x9221C0u), 0x00426BAC);  // 00426BA6 call [0x009221C0]
        Push(c, c.edi);  // 00426BAC push edi
        CallAt(c, R32(0x922540u), 0x00426BB3);  // 00426BAD call [0x00922540]
        c.esp = c.esp + 0x1Cu;  // 00426BB3 add esp, 0x1C
    }
    c.ecx = R32(c.esp + 0x20u);  // 00426BB6 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00426BBA pop edi
    W32(c.fs_base, c.ecx);  // 00426BBB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00426BC2 pop esi
    c.esp = c.esp + 0x24u;  // 00426BC3 add esp, 0x24
    return Ret(c);  // 00426BC6 ret
}

// BroLvl_prologue_Event4TigerLines (0042D800): calls Scr_Wait, Scr_StartThread_ent_str_PROLOGUE, Scr_WaitTill (2 times), Scr_Wait, Scr_StartThread_ent_str_PROLOGUE ("Pro_E04L04_KEL_WATCHITTha"), Scr_WaitTill, Scr_Wait, Scr_StartThread_ent_str_PROLOGUE ("Pro_E04L05_KEL_MaybeWeCan"), Scr_WaitTill, Scr_Wait, Scr_StartThread_ent_str_PROLOGUE, Scr_WaitTill, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_prologue_Event4TigerLines(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0042D800 push 0xFFFFFFFF
    Push(c, 0x33BE36u);  // 0042D802 push 0x33BE36
    c.eax = R32(c.fs_base);  // 0042D807 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042D80D push eax
    W32(c.fs_base, c.esp);  // 0042D80E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0042D815 sub esp, 0x0C
    Push(c, c.esi);  // 0042D818 push esi
    Push(c, 0x3FC00000u);  // 0042D819 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0042D823);  // 0042D81E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0042D823 add esp, 0x04
    Push(c, 0x7F6364u);  // 0042D826 push 0x7F6364
    c.ecx = c.esp + 0x8u;  // 0042D82B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0042D834);  // 0042D82F call 0x0011EB50
    Push(c, c.eax);  // 0042D834 push eax
    Push(c, c.ecx);  // 0042D835 push ecx
    c.ecx = R32(0x921CBCu);  // 0042D836 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 0042D83C mov edx, [ecx+0x848]
    c.eax = c.esp;  // 0042D842 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042D844 mov [esp+0x14], esp
    Push(c, 0x425640u);  // 0042D848 push 0x425640
    Push(c, 0x0u);  // 0042D84D push 0x00
    Push(c, 0x0u);  // 0042D84F push 0x00
    Push(c, 0x0u);  // 0042D851 push 0x00
    Push(c, 0x0u);  // 0042D853 push 0x00
    W32(c.esp + 0x34u, 0x0u);  // 0042D855 mov dword ptr [esp+0x34], 0x00
    W32(c.eax, c.edx);  // 0042D85D mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0042D864);  // 0042D85F call 0x0045A7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0042D864 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 0042D867 add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 0042D86A lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 0042D86E mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0042D877);  // 0042D872 call 0x0011D640
    c.eax = 0xFACA5D86u;  // 0042D877 mov eax, 0xFACA5D86
    Push(c, c.eax);  // 0042D87C push eax
    Push(c, c.ecx);  // 0042D87D push ecx
    c.ecx = R32(0x921CBCu);  // 0042D87E mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 0042D884 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 0042D88A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042D88C mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0042D890 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0042D897);  // 0042D892 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0042D897 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0042D89C add esp, 0x08
    if (c.eax != 0) {  // 0042D8A1 jz 0x0042D8A8
        c.ecx = c.eax + 0x4u;  // 0042D8A3 lea ecx, [eax+0x04]
        goto loc_0042D8AA;  // 0042D8A6 jmp 0x0042D8AA
    }
    c.ecx = 0u;  // 0042D8A8 xor ecx, ecx
loc_0042D8AA:
    c.eax = 0xF19B8DDAu;  // 0042D8AA mov eax, 0xF19B8DDA
    Push(c, c.eax);  // 0042D8AF push eax
    Push(c, c.ecx);  // 0042D8B0 push ecx
    c.ecx = R32(c.ecx);  // 0042D8B1 mov ecx, [ecx]
    c.eax = c.esp;  // 0042D8B3 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042D8B5 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0042D8B9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0042D8C0);  // 0042D8BB call 0x0011E570
    Push(c, 0x40400000u);  // 0042D8C0 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0042D8CA);  // 0042D8C5 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0042D8CA add esp, 0x0C
    Push(c, 0x7F6348u);  // 0042D8CD push 0x7F6348
    c.ecx = c.esp + 0x8u;  // 0042D8D2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0042D8DB);  // 0042D8D6 call 0x0011EB50
    c.edx = R32(0x921CBCu);  // 0042D8DB mov edx, [0x00921CBC]
    Push(c, c.eax);  // 0042D8E1 push eax
    Push(c, c.ecx);  // 0042D8E2 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 0042D8E3 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 0042D8E9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042D8EB mov [esp+0x14], esp
    Push(c, 0x425640u);  // 0042D8EF push 0x425640
    Push(c, 0x0u);  // 0042D8F4 push 0x00
    Push(c, 0x0u);  // 0042D8F6 push 0x00
    Push(c, 0x0u);  // 0042D8F8 push 0x00
    Push(c, 0x0u);  // 0042D8FA push 0x00
    W32(c.esp + 0x34u, 0x1u);  // 0042D8FC mov dword ptr [esp+0x34], 0x01
    W32(c.eax, c.ecx);  // 0042D904 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0042D90B);  // 0042D906 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0042D90B add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 0042D90E lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 0042D912 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0042D91B);  // 0042D916 call 0x0011D640
    c.edx = R32(0x921CBCu);  // 0042D91B mov edx, [0x00921CBC]
    c.eax = 0xFACA5D86u;  // 0042D921 mov eax, 0xFACA5D86
    Push(c, c.eax);  // 0042D926 push eax
    Push(c, c.ecx);  // 0042D927 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 0042D928 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 0042D92E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042D930 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0042D934 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0042D93B);  // 0042D936 call 0x0011E570
    Push(c, 0x40A00000u);  // 0042D93B push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0042D945);  // 0042D940 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0042D945 add esp, 0x0C
    Push(c, 0x7F632Cu);  // 0042D948 push 0x7F632C
    c.ecx = c.esp + 0x8u;  // 0042D94D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0042D956);  // 0042D951 call 0x0011EB50
    c.edx = R32(0x921CBCu);  // 0042D956 mov edx, [0x00921CBC]
    Push(c, c.eax);  // 0042D95C push eax
    Push(c, c.ecx);  // 0042D95D push ecx
    c.ecx = R32(c.edx + 0x840u);  // 0042D95E mov ecx, [edx+0x840]
    c.eax = c.esp;  // 0042D964 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042D966 mov [esp+0x14], esp
    Push(c, 0x425640u);  // 0042D96A push 0x425640
    Push(c, 0x0u);  // 0042D96F push 0x00
    Push(c, 0x0u);  // 0042D971 push 0x00
    Push(c, 0x0u);  // 0042D973 push 0x00
    Push(c, 0x0u);  // 0042D975 push 0x00
    W32(c.esp + 0x34u, 0x2u);  // 0042D977 mov dword ptr [esp+0x34], 0x02
    W32(c.eax, c.ecx);  // 0042D97F mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0042D986);  // 0042D981 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0042D986 add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 0042D989 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 0042D98D mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0042D996);  // 0042D991 call 0x0011D640
    c.edx = R32(0x921CBCu);  // 0042D996 mov edx, [0x00921CBC]
    c.eax = 0xFACA5D86u;  // 0042D99C mov eax, 0xFACA5D86
    Push(c, c.eax);  // 0042D9A1 push eax
    Push(c, c.ecx);  // 0042D9A2 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 0042D9A3 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 0042D9A9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042D9AB mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0042D9AF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0042D9B6);  // 0042D9B1 call 0x0011E570
    Push(c, 0x40800000u);  // 0042D9B6 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0042D9C0);  // 0042D9BB call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0042D9C0 add esp, 0x0C
    Push(c, 0x7F6310u);  // 0042D9C3 push 0x7F6310
    c.ecx = c.esp + 0xCu;  // 0042D9C8 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0042D9D1);  // 0042D9CC call 0x0011EB50
    c.edx = R32(0x921CBCu);  // 0042D9D1 mov edx, [0x00921CBC]
    Push(c, c.eax);  // 0042D9D7 push eax
    Push(c, c.ecx);  // 0042D9D8 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 0042D9D9 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 0042D9DF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042D9E1 mov [esp+0x14], esp
    Push(c, 0x425640u);  // 0042D9E5 push 0x425640
    Push(c, 0x0u);  // 0042D9EA push 0x00
    Push(c, 0x0u);  // 0042D9EC push 0x00
    Push(c, 0x0u);  // 0042D9EE push 0x00
    Push(c, 0x0u);  // 0042D9F0 push 0x00
    W32(c.esp + 0x34u, 0x3u);  // 0042D9F2 mov dword ptr [esp+0x34], 0x03
    W32(c.eax, c.ecx);  // 0042D9FA mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0042DA01);  // 0042D9FC call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0042DA01 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 0042DA04 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 0042DA08 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0042DA11);  // 0042DA0C call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0042DA11 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0042DA18 jz 0x0042DA1F
        c.eax = c.eax + 0x4u;  // 0042DA1A add eax, 0x04
        goto loc_0042DA21;  // 0042DA1D jmp 0x0042DA21
    }
    c.eax = 0u;  // 0042DA1F xor eax, eax
loc_0042DA21:
    c.edx = R32(c.eax);  // 0042DA21 mov edx, [eax]
    c.ecx = 0xE0E566AFu;  // 0042DA23 mov ecx, 0xE0E566AF
    Push(c, c.ecx);  // 0042DA28 push ecx
    Push(c, c.ecx);  // 0042DA29 push ecx
    c.ecx = c.esp;  // 0042DA2A mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0042DA2C mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 0042DA30 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x0042DA37);  // 0042DA32 call 0x0011E570
    Push(c, 0x40000000u);  // 0042DA37 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0042DA41);  // 0042DA3C call 0x0011E4F0
    c.ecx = R32(c.esp + 0x1Cu);  // 0042DA41 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 0042DA45 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 0042DA48 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0042DA4F pop esi
    c.esp = c.esp + 0x18u;  // 0042DA50 add esp, 0x18
    return Ret(c);  // 0042DA53 ret
}

// BroLvl_prologue_Wait_GetEntArray_event5_aftermath_fx (0042EA10): calls Scr_Wait, Scr_GetEntArray ("event5_aftermath_fx"), DynArray_Resize (2 times), ScrField_hce29c482, DynArray_Resize (2 times), ScrField_script_fxid, DynArray_Resize, the script interface's GScr_PlaySound, the script interface's Scr_RandomFloat, Scr_Wait, Scr_Free (2 times); sets to 1 the byte +0x48 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_Wait_GetEntArray_event5_aftermath_fx(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0042EA10 push 0xFFFFFFFF
    Push(c, 0x33BF22u);  // 0042EA12 push 0x33BF22
    c.eax = R32(c.fs_base);  // 0042EA17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042EA1D push eax
    W32(c.fs_base, c.esp);  // 0042EA1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0042EA25 sub esp, 0x20
    Push(c, c.ebx);  // 0042EA28 push ebx
    Push(c, c.ebp);  // 0042EA29 push ebp
    Push(c, c.esi);  // 0042EA2A push esi
    Push(c, c.edi);  // 0042EA2B push edi
    Push(c, 0x40400000u);  // 0042EA2C push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0042EA36);  // 0042EA31 call 0x0011E4F0
    c.ebp = 0u;  // 0042EA36 xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 0042EA38 add esp, 0x04
    W32(c.esp + 0x24u, c.ebp);  // 0042EA3B mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 0042EA3F mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0042EA43 mov [esp+0x2C], ebp
    Push(c, 0x7F64C4u);  // 0042EA47 push 0x7F64C4
    c.ecx = c.esp + 0x14u;  // 0042EA4C lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 0042EA50 mov [esp+0x3C], ebp
    CallAt(c, 0x0011EB50, 0x0042EA59);  // 0042EA54 call 0x0011EB50
    Push(c, c.ebp);  // 0042EA59 push ebp
    c.ecx = c.esp + 0x28u;  // 0042EA5A lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0042EA5E push ecx
    c.eax = 0xD786B4Cu;  // 0042EA5F mov eax, 0xD786B4C
    Push(c, c.eax);  // 0042EA64 push eax
    c.edx = c.esp + 0x1Cu;  // 0042EA65 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0042EA69 push edx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0042EA6A mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011F5D0, 0x0042EA74);  // 0042EA6F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0042EA74 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0042EA77 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0042EA7B mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x0042EA85);  // 0042EA80 call 0x0011D640
    W32(c.esp + 0x18u, c.ebp);  // 0042EA85 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0042EA89 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 0042EA8D mov [esp+0x20], ebp
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 0042EA91 mov byte ptr [esp+0x38], 0x02
    c.esi = 0x1u;  // 0042EA96 mov esi, 0x01
    goto loc_0042EAA0;  // 0042EA9B jmp 0x0042EAA0
loc_0042EAA0:
    c.eax = R32(c.esp + 0x2Cu);  // 0042EAA0 mov eax, [esp+0x2C]
    c.edi = c.esi - 0x1u;  // 0042EAA4 lea edi, [esi-0x01]
    if (c.edi < c.eax) {  // 0042EAA9 jnb 0x0042EAB3
        c.eax = R32(c.esp + 0x24u);  // 0042EAAB mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 0042EAAF add eax, ebp
        goto loc_0042EAC8;  // 0042EAB1 jmp 0x0042EAC8
    }
    c.ecx = c.esi + 0x3u;  // 0042EAB3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042EAB6 push ecx
    Push(c, c.esi);  // 0042EAB7 push esi
    c.ecx = c.esp + 0x2Cu;  // 0042EAB8 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0042EAC1);  // 0042EABC call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0042EAC1 mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 0042EAC5 lea eax, [edx+ebp*1]
loc_0042EAC8:
    ua = c.edi; ub = R32(c.esp + 0x2Cu);
    c.ebx = c.eax;  // 0042EACC mov ebx, eax
    if (ua >= ub) {  // 0042EACE jb 0x0042EAE5
        c.eax = c.esi + 0x3u;  // 0042EAD0 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0042EAD3 push eax
        Push(c, c.esi);  // 0042EAD4 push esi
        c.ecx = c.esp + 0x2Cu;  // 0042EAD5 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0042EADE);  // 0042EAD9 call 0x00015A90
        c.ecx = R32(c.esp + 0x24u);  // 0042EADE mov ecx, [esp+0x24]
        c.eax = c.ecx + c.ebp * 1;  // 0042EAE2 lea eax, [ecx+ebp*1]
    }
    c.edx = R32(c.eax);  // 0042EAE5 mov edx, [eax]
    Push(c, c.ecx);  // 0042EAE7 push ecx
    c.ecx = c.esp;  // 0042EAE8 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0042EAEA mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0042EAEE mov [ecx], edx
    CallAt(c, 0x0018F890, 0x0042EAF5);  // 0042EAF0 call 0x0018F890
    c.eax = R32(c.eax);  // 0042EAF5 mov eax, [eax]
    c.edi = c.eax - 0x1u;  // 0042EAF7 lea edi, [eax-0x01]
    c.eax = R32(c.esp + 0x24u);  // 0042EAFA mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0042EAFE add esp, 0x04
    if (c.edi >= c.eax) {  // 0042EB03 jb 0x0042EB16
        c.ecx = c.edi + 0x4u;  // 0042EB05 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0042EB08 push ecx
        c.edx = c.edi + 0x1u;  // 0042EB09 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0042EB0C push edx
        c.ecx = c.esp + 0x20u;  // 0042EB0D lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x0042EB16);  // 0042EB11 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 0042EB16 mov eax, [esp+0x18]
    c.ecx = R32(c.ebx);  // 0042EB1A mov ecx, [ebx]
    c.eax = c.eax + c.edi * 4;  // 0042EB1C lea eax, [eax+edi*4]
    c.esi = c.esi + 1u;  // 0042EB1F inc esi
    W32(c.eax, c.ecx);  // 0042EB20 mov [eax], ecx
    c.eax = 0u;  // 0042EB22 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0042EB24 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0042EB27 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(0x4u)) ? 1u : 0u);  // 0042EB2D setl al
    if (c.eax != 0) goto loc_0042EAA0;  // 0042EB32 jnz 0x0042EAA0
    c.edi = 0u;  // 0042EB38 xor edi, edi
    c.esi = 0x1u;  // 0042EB3A mov esi, 0x01
loc_0042EB40:
    c.ecx = R32(c.esp + 0x20u);  // 0042EB40 mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 0042EB44 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 0042EB49 jnb 0x0042EB54
        c.eax = R32(c.esp + 0x18u);  // 0042EB4B mov eax, [esp+0x18]
        c.ebp = c.edi + c.eax * 1;  // 0042EB4F lea ebp, [edi+eax*1]
        goto loc_0042EB69;  // 0042EB52 jmp 0x0042EB69
    }
    c.ecx = c.esi + 0x3u;  // 0042EB54 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042EB57 push ecx
    Push(c, c.esi);  // 0042EB58 push esi
    c.ecx = c.esp + 0x20u;  // 0042EB59 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0042EB62);  // 0042EB5D call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0042EB62 mov edx, [esp+0x18]
    c.ebp = c.edi + c.edx * 1;  // 0042EB66 lea ebp, [edi+edx*1]
loc_0042EB69:
    Push(c, c.ecx);  // 0042EB69 push ecx
    c.eax = c.ebp;  // 0042EB6A mov eax, ebp
    c.eax = R32(c.eax);  // 0042EB6C mov eax, [eax]
    c.ecx = c.esp;  // 0042EB6E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0042EB70 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 0042EB74 mov [ecx], eax
    CallAt(c, 0x00197520, 0x0042EB7B);  // 0042EB76 call 0x00197520
    c.ecx = R32(c.esp + 0x24u);  // 0042EB7B mov ecx, [esp+0x24]
    c.ebx = c.eax;  // 0042EB7F mov ebx, eax
    c.eax = c.esi - 0x1u;  // 0042EB81 lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 0042EB84 add esp, 0x04
    if (c.eax >= c.ecx) {  // 0042EB89 jb 0x0042EBA0
        c.ecx = c.esi + 0x3u;  // 0042EB8B lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0042EB8E push ecx
        Push(c, c.esi);  // 0042EB8F push esi
        c.ecx = c.esp + 0x20u;  // 0042EB90 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x0042EB99);  // 0042EB94 call 0x00015A90
        c.edx = R32(c.esp + 0x18u);  // 0042EB99 mov edx, [esp+0x18]
        c.ebp = c.edi + c.edx * 1;  // 0042EB9D lea ebp, [edi+edx*1]
    }
    c.eax = R32(c.ebp);  // 0042EBA0 mov eax, [ebp]
    Push(c, 0x0u);  // 0042EBA3 push 0x00
    Push(c, 0x0u);  // 0042EBA5 push 0x00
    Push(c, 0x0u);  // 0042EBA7 push 0x00
    Push(c, c.ebx);  // 0042EBA9 push ebx
    Push(c, c.eax);  // 0042EBAA push eax
    CallAt(c, R32(0x9221DCu), 0x0042EBB1);  // 0042EBAB call [0x009221DC]
    Push(c, 0x40000000u);  // 0042EBB1 push 0x40000000
    CallAt(c, R32(0x922230u), 0x0042EBBC);  // 0042EBB6 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0042EBBC fadd [0x0083EB20]
    c.esp = c.esp + 0x14u;  // 0042EBC2 add esp, 0x14
    FstpF(c, c.esp);  // 0042EBC5 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0042EBCD);  // 0042EBC8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0042EBCD add esp, 0x04
    c.esi = c.esi + 1u;  // 0042EBD0 inc esi
    c.ecx = 0u;  // 0042EBD1 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0042EBD3 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0042EBD6 add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 0042EBDC setl cl
    c.eax = c.ecx;  // 0042EBDF mov eax, ecx
    if (c.eax != 0) goto loc_0042EB40;  // 0042EBE3 jnz 0x0042EB40
    c.eax = R32(c.esp + 0x18u);  // 0042EBE9 mov eax, [esp+0x18]
    ua = c.eax;
    W8(c.esp + 0x38u, uint8_t((c.ecx & 0xFF)));  // 0042EBEF mov byte ptr [esp+0x38], cl
    if (ua != 0) {  // 0042EBF3 jz 0x0042EBFE
        Push(c, c.eax);  // 0042EBF5 push eax
        CallAt(c, 0x002F5E10, 0x0042EBFB);  // 0042EBF6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042EBFB add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 0042EBFE mov eax, [esp+0x24]
    ua = c.eax;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0042EC04 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != 0) {  // 0042EC0C jz 0x0042EC17
        Push(c, c.eax);  // 0042EC0E push eax
        CallAt(c, 0x002F5E10, 0x0042EC14);  // 0042EC0F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042EC14 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 0042EC17 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0042EC1B pop edi
    c.esi = Pop(c);  // 0042EC1C pop esi
    c.ebp = Pop(c);  // 0042EC1D pop ebp
    W32(c.fs_base, c.ecx);  // 0042EC1E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042EC25 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0042EC26 add esp, 0x2C
    return Ret(c);  // 0042EC29 ret
}

// BroLvl_prologue_Event4BazookaTeam (00435A50): calls Scr_GetEntArray ("event4_bazooka_team"), DynArray_Resize, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetInt_7e8, the script interface's ScrSentient_SetInt_30, the script interface's Ent_Set29C, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_StartThread_ent_str_PROLOGUE ("PRO_E04L03_BLO_GetOuttaTh"), Scr_WaitTill, Scr_Free; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); threads of BroLvl_prologue_RagdollFromBones; in an SEH frame, its script strings released
void BroLvl_prologue_Event4BazookaTeam(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00435A50 push 0xFFFFFFFF
    Push(c, 0x33C616u);  // 00435A52 push 0x33C616
    c.eax = R32(c.fs_base);  // 00435A57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00435A5D push eax
    W32(c.fs_base, c.esp);  // 00435A5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00435A65 sub esp, 0x14
    Push(c, c.ebx);  // 00435A68 push ebx
    c.ebx = 0u;  // 00435A69 xor ebx, ebx
    Push(c, c.esi);  // 00435A6B push esi
    Push(c, c.edi);  // 00435A6C push edi
    W32(c.esp + 0x14u, c.ebx);  // 00435A6D mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00435A71 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00435A75 mov [esp+0x1C], ebx
    Push(c, 0x7F6988u);  // 00435A79 push 0x7F6988
    c.ecx = c.esp + 0x10u;  // 00435A7E lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebx);  // 00435A82 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00435A8B);  // 00435A86 call 0x0011EB50
    Push(c, c.ebx);  // 00435A8B push ebx
    c.ecx = c.esp + 0x18u;  // 00435A8C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00435A90 push ecx
    c.eax = 0x2D36ED4Eu;  // 00435A91 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00435A96 push eax
    c.edx = c.esp + 0x18u;  // 00435A97 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00435A9B push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00435A9C mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x00435AA6);  // 00435AA1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00435AA6 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00435AA9 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00435AAD mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00435AB6);  // 00435AB1 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 00435AB6 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 00435ABA xor eax, eax
    c.edi = 0u;  // 00435ABC xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00435AC0 setnle al
    if (c.eax == c.ebx) goto loc_00435B83;  // 00435AC5 jz 0x00435B83
    goto loc_00435AD0;  // 00435ACB jmp 0x00435AD0
loc_00435AD0:
    if (c.edi < c.ecx) {  // 00435AD2 jnb 0x00435ADD
        c.eax = R32(c.esp + 0x14u);  // 00435AD4 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi * 4;  // 00435AD8 lea eax, [eax+edi*4]
        goto loc_00435AF5;  // 00435ADB jmp 0x00435AF5
    }
    c.eax = c.edi + 0x1u;  // 00435ADD lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00435AE0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00435AE3 push ecx
    Push(c, c.eax);  // 00435AE4 push eax
    c.ecx = c.esp + 0x1Cu;  // 00435AE5 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00435AEE);  // 00435AE9 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00435AEE mov edx, [esp+0x14]
    c.eax = c.edx + c.edi * 4;  // 00435AF2 lea eax, [edx+edi*4]
loc_00435AF5:
    c.eax = R32(c.eax);  // 00435AF5 mov eax, [eax]
    Push(c, c.ebx);  // 00435AF7 push ebx
    Push(c, c.eax);  // 00435AF8 push eax
    CallAt(c, R32(0x922520u), 0x00435AFF);  // 00435AF9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00435AFF add esp, 0x08
    Push(c, 0x7F6000u);  // 00435B02 push 0x7F6000
    Push(c, c.ecx);  // 00435B07 push ecx
    c.esi = c.eax;  // 00435B08 mov esi, eax
    c.eax = c.esp;  // 00435B0A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00435B0C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00435B10 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00435B17);  // 00435B12 call 0x0011E750
    Push(c, 0x41A00000u);  // 00435B17 push 0x41A00000
    Push(c, c.esi);  // 00435B1C push esi
    CallAt(c, R32(0x922DF4u), 0x00435B23);  // 00435B1D call [0x00922DF4]
    Push(c, 0x1u);  // 00435B23 push 0x01
    Push(c, c.esi);  // 00435B25 push esi
    CallAt(c, R32(0x922D14u), 0x00435B2C);  // 00435B26 call [0x00922D14]
    Push(c, 0x1u);  // 00435B2C push 0x01
    Push(c, c.esi);  // 00435B2E push esi
    CallAt(c, R32(0x922E0Cu), 0x00435B35);  // 00435B2F call [0x00922E0C]
    Push(c, c.ebx);  // 00435B35 push ebx
    Push(c, c.esi);  // 00435B36 push esi
    CallAt(c, R32(0x92255Cu), 0x00435B3D);  // 00435B37 call [0x0092255C]
    Push(c, 0xCu);  // 00435B3D push 0x0C
    CallAt(c, R32(0x922928u), 0x00435B45);  // 00435B3F call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 00435B45 add esp, 0x2C
    if (c.eax != c.ebx) {  // 00435B4A jz 0x00435B5E
        W32(c.eax, 0x7F5BA0u);  // 00435B4C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x42DD40u);  // 00435B52 mov dword ptr [eax+0x04], 0x42DD40
        W32(c.eax + 0x8u, c.esi);  // 00435B59 mov [eax+0x08], esi
        goto loc_00435B60;  // 00435B5C jmp 0x00435B60
    }
    c.eax = 0u;  // 00435B5E xor eax, eax
loc_00435B60:
    Push(c, c.ebx);  // 00435B60 push ebx
    Push(c, c.eax);  // 00435B61 push eax
    Push(c, c.esi);  // 00435B62 push esi
    Push(c, c.ebx);  // 00435B63 push ebx
    Push(c, c.ebx);  // 00435B64 push ebx
    Push(c, c.ebx);  // 00435B65 push ebx
    CallAt(c, R32(0x92216Cu), 0x00435B6C);  // 00435B66 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 00435B6C mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00435B70 add esp, 0x18
    c.edi = c.edi + 1u;  // 00435B73 inc edi
    c.eax = 0u;  // 00435B74 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 00435B78 setl al
    if (c.eax != c.ebx) goto loc_00435AD0;  // 00435B7D jnz 0x00435AD0
loc_00435B83:
    Push(c, 0x40800000u);  // 00435B83 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00435B8D);  // 00435B88 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00435B8D add esp, 0x04
    Push(c, 0x7F696Cu);  // 00435B90 push 0x7F696C
    c.ecx = c.esp + 0x10u;  // 00435B95 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00435B9E);  // 00435B99 call 0x0011EB50
    Push(c, c.eax);  // 00435B9E push eax
    Push(c, c.ecx);  // 00435B9F push ecx
    c.ecx = R32(0x921CBCu);  // 00435BA0 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 00435BA6 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00435BAC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00435BAE mov [esp+0x18], esp
    Push(c, 0x425640u);  // 00435BB2 push 0x425640
    Push(c, c.ebx);  // 00435BB7 push ebx
    Push(c, c.ebx);  // 00435BB8 push ebx
    Push(c, c.ebx);  // 00435BB9 push ebx
    Push(c, c.ebx);  // 00435BBA push ebx
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00435BBB mov byte ptr [esp+0x44], 0x02
    W32(c.eax, c.edx);  // 00435BC0 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00435BC7);  // 00435BC2 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00435BC7 add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 00435BCA lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00435BCE mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00435BD7);  // 00435BD2 call 0x0011D640
    c.eax = 0xFACA5D86u;  // 00435BD7 mov eax, 0xFACA5D86
    Push(c, c.eax);  // 00435BDC push eax
    Push(c, c.ecx);  // 00435BDD push ecx
    c.ecx = R32(0x921CBCu);  // 00435BDE mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 00435BE4 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00435BEA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00435BEC mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00435BF0 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00435BF7);  // 00435BF2 call 0x0011E570
    c.eax = R32(c.esp + 0x1Cu);  // 00435BF7 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 00435BFB add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00435C00 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 00435C08 jz 0x00435C13
        Push(c, c.eax);  // 00435C0A push eax
        CallAt(c, 0x002F5E10, 0x00435C10);  // 00435C0B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00435C10 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 00435C13 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00435C17 pop edi
    c.esi = Pop(c);  // 00435C18 pop esi
    W32(c.fs_base, c.ecx);  // 00435C19 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00435C20 pop ebx
    c.esp = c.esp + 0x20u;  // 00435C21 add esp, 0x20
    return Ret(c);  // 00435C24 ret
}

// BroLvl_prologue_GetOrigin_GetTime (0043781A): calls the script interface's ScrEnt_GetOrigin (2 times), the script interface's GScr_GetTime, Scr_StartThread_ent_hash_i_PROLOGUE, Scr_StartThread_ent_vec_vec_PROLOGUE, Scr_StartThread_ent_hash_i_PROLOGUE, the script interface's GScr_GetTime, the script interface's Scr_RandomInt, Scr_Wait, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_7e8, the script interface's ScrActor_SetInt_7ec, the script interface's ScrActor_SetFloat_82c, the script interface's GScr_SetGoalEntity
void BroLvl_prologue_GetOrigin_GetTime(X86Context& c) {
    float fa = 0, fb = 0;
    c.ebx = c.ebx;  // 0043781A lea ebx, [ebx]
loc_00437820:
    c.eax = R32(0x921CD0u);  // 00437820 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00437825 push eax
    c.ecx = c.esp + 0x50u;  // 00437826 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0043782A push ecx
    CallAt(c, R32(0x922B20u), 0x00437831);  // 0043782B call [0x00922B20]
    c.edx = R32(c.eax);  // 00437831 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00437833 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00437836 mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x8u);  // 0043783A mov edx, [eax+0x08]
    c.eax = R32(0x921CD0u);  // 0043783D mov eax, [0x00921CD0]
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00437842 movss xmm0, dword ptr [esp+0x3C]
    W32(c.esp + 0x40u, c.ecx);  // 00437848 mov [esp+0x40], ecx
    Push(c, c.eax);  // 0043784C push eax
    c.ecx = c.esp + 0x64u;  // 0043784D lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00437851 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00437852 mov [esp+0x4C], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00437856 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922B20u), 0x00437862);  // 0043785C call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 00437862 mov ecx, [eax+0x04]
    c.edx = R32(c.eax);  // 00437865 mov edx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 00437867 mov [esp+0x54], ecx
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0043786B movss xmm0, dword ptr [esp+0x54]
    c.ecx = R32(c.esp + 0x24u);  // 00437871 mov ecx, [esp+0x24]
    W32(c.esp + 0x50u, c.edx);  // 00437875 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 00437879 mov edx, [eax+0x08]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0043787C movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00437882 movss xmm0, dword ptr [esp+0x28]
    c.esp = c.esp + 0x10u;  // 00437888 add esp, 0x10
    W32(c.esp + 0x1Cu, c.ecx);  // 0043788B mov [esp+0x1C], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x1Cu);
    W32(c.esp + 0x48u, c.edx);  // 00437894 mov [esp+0x48], edx
    if (fa > fb) {  // 00437898 jbe 0x004378A1
        c.eax = 0x1u;  // 0043789A mov eax, 0x01
        goto loc_004378A3;  // 0043789F jmp 0x004378A3
    }
    c.eax = 0u;  // 004378A1 xor eax, eax
loc_004378A3:
    c.xmm[0] = X86Xmm{};  // 004378A3 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 004378A6 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004378AD lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0043794C;  // 004378B1 jnp 0x0043794C
    c.eax = R32(c.esp + 0x20u);  // 004378B7 mov eax, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 004378BB mov edx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.eax);  // 004378BF mov [esp+0x1C], eax
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 004378C3 movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x28u, c.edx);  // 004378C9 mov [esp+0x28], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x28u)) {  // 004378D2 jbe 0x004378DB
        c.eax = 0x1u;  // 004378D4 mov eax, 0x01
        goto loc_004378DD;  // 004378D9 jmp 0x004378DD
    }
    c.eax = 0u;  // 004378DB xor eax, eax
loc_004378DD:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 004378DD cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004378E4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0043794C;  // 004378E8 jnp 0x0043794C
    c.eax = R32(c.esp + 0x2Cu);  // 004378EA mov eax, [esp+0x2C]
    W32(c.esp + 0x28u, c.ecx);  // 004378EE mov [esp+0x28], ecx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 004378F2 movss xmm1, dword ptr [esp+0x28]
    W32(c.esp + 0x1Cu, c.eax);  // 004378F8 mov [esp+0x1C], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x1Cu)) {  // 00437901 jbe 0x0043790A
        c.eax = 0x1u;  // 00437903 mov eax, 0x01
        goto loc_0043790C;  // 00437908 jmp 0x0043790C
    }
    c.eax = 0u;  // 0043790A xor eax, eax
loc_0043790C:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0043790C cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00437913 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0043794C;  // 00437917 jnp 0x0043794C
    c.ecx = R32(c.esp + 0x30u);  // 00437919 mov ecx, [esp+0x30]
    W32(c.esp + 0x28u, c.edx);  // 0043791D mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00437921 movss xmm1, dword ptr [esp+0x28]
    W32(c.esp + 0x1Cu, c.ecx);  // 00437927 mov [esp+0x1C], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x1Cu)) {  // 00437930 jbe 0x00437939
        c.eax = 0x1u;  // 00437932 mov eax, 0x01
        goto loc_0043793B;  // 00437937 jmp 0x0043793B
    }
    c.eax = 0u;  // 00437939 xor eax, eax
loc_0043793B:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0043793B cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00437942 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00437A1D;  // 00437946 jp 0x00437A1D
loc_0043794C:
    CallAt(c, R32(0x9223C4u), 0x00437952);  // 0043794C call [0x009223C4]
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_00437A0B;  // 00437954 jl 0x00437A0B
    Push(c, c.edi);  // 0043795A push edi
    CallAt(c, R32(0x922214u), 0x00437961);  // 0043795B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00437961 add esp, 0x04
    if (c.eax != 0) {  // 00437966 jz 0x004379B3
        Push(c, 0x922EBCu);  // 00437968 push 0x922EBC
        c.edx = c.esp + 0x2Cu;  // 0043796D lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00437971 push edx
        Push(c, c.ecx);  // 00437972 push ecx
        c.eax = c.esp;  // 00437973 mov eax, esp
        Push(c, 0x427BD0u);  // 00437975 push 0x427BD0
        Push(c, 0x0u);  // 0043797A push 0x00
        Push(c, 0x0u);  // 0043797C push 0x00
        Push(c, 0x0u);  // 0043797E push 0x00
        Push(c, 0x0u);  // 00437980 push 0x00
        W32(c.esp + 0x48u, c.ebp);  // 00437982 mov [esp+0x48], ebp
        W32(c.eax, c.edi);  // 00437986 mov [eax], edi
        CallAt(c, 0x0045B350, 0x0043798D);  // 00437988 call 0x0045B350
        c.esp = c.esp + 0x20u;  // 0043798D add esp, 0x20
        c.eax = c.esp + 0x7Cu;  // 00437990 lea eax, [esp+0x7C]
        Push(c, c.eax);  // 00437994 push eax
        c.ecx = c.esp + 0x74u;  // 00437995 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 00437999 push ecx
        Push(c, c.ecx);  // 0043799A push ecx
        c.eax = c.esp;  // 0043799B mov eax, esp
        Push(c, 0x41FDD0u);  // 0043799D push 0x41FDD0
        Push(c, 0x0u);  // 004379A2 push 0x00
        Push(c, 0x0u);  // 004379A4 push 0x00
        Push(c, 0x0u);  // 004379A6 push 0x00
        Push(c, 0x0u);  // 004379A8 push 0x00
        W32(c.eax, c.edi);  // 004379AA mov [eax], edi
        CallAt(c, 0x0045B700, 0x004379B1);  // 004379AC call 0x0045B700
        goto loc_004379EA;  // 004379B1 jmp 0x004379EA
    }
    c.eax = R32(0x921CBCu);  // 004379B3 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 004379BA jz 0x004379C1
        c.ecx = c.eax + 0x4u;  // 004379BC lea ecx, [eax+0x04]
        goto loc_004379C3;  // 004379BF jmp 0x004379C3
    }
    c.ecx = 0u;  // 004379C1 xor ecx, ecx
loc_004379C3:
    Push(c, 0x922EBCu);  // 004379C3 push 0x922EBC
    c.edx = c.esp + 0x2Cu;  // 004379C8 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004379CC push edx
    Push(c, c.ecx);  // 004379CD push ecx
    c.ecx = R32(c.ecx);  // 004379CE mov ecx, [ecx]
    c.eax = c.esp;  // 004379D0 mov eax, esp
    Push(c, 0x431E90u);  // 004379D2 push 0x431E90
    Push(c, 0x0u);  // 004379D7 push 0x00
    Push(c, 0x0u);  // 004379D9 push 0x00
    Push(c, 0x0u);  // 004379DB push 0x00
    Push(c, 0x0u);  // 004379DD push 0x00
    W32(c.esp + 0x48u, c.ebp);  // 004379DF mov [esp+0x48], ebp
    W32(c.eax, c.ecx);  // 004379E3 mov [eax], ecx
    CallAt(c, 0x0045B350, 0x004379EA);  // 004379E5 call 0x0045B350
loc_004379EA:
    c.esp = c.esp + 0x20u;  // 004379EA add esp, 0x20
    CallAt(c, R32(0x9223C4u), 0x004379F3);  // 004379ED call [0x009223C4]
    Push(c, 0xBB8u);  // 004379F3 push 0xBB8
    c.esi = c.eax + 0x1B58u;  // 004379F8 lea esi, [eax+0x1B58]
    CallAt(c, R32(0x92222Cu), 0x00437A04);  // 004379FE call [0x0092222C]
    c.ebx = c.eax;  // 00437A04 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00437A06 add esp, 0x04
    c.ebx = c.ebx + c.esi;  // 00437A09 add ebx, esi
loc_00437A0B:
    Push(c, 0x3F000000u);  // 00437A0B push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00437A15);  // 00437A10 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00437A15 add esp, 0x04
    goto loc_00437820;  // 00437A18 jmp 0x00437820
loc_00437A1D:
    Push(c, c.edi);  // 00437A1D push edi
    CallAt(c, R32(0x922214u), 0x00437A24);  // 00437A1E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00437A24 add esp, 0x04
    if (c.eax != 0) {  // 00437A29 jz 0x00437A62
        Push(c, 0x0u);  // 00437A2B push 0x00
        Push(c, c.edi);  // 00437A2D push edi
        CallAt(c, R32(0x922E0Cu), 0x00437A34);  // 00437A2E call [0x00922E0C]
        Push(c, 0x0u);  // 00437A34 push 0x00
        Push(c, c.edi);  // 00437A36 push edi
        CallAt(c, R32(0x922D14u), 0x00437A3D);  // 00437A37 call [0x00922D14]
        Push(c, 0x1u);  // 00437A3D push 0x01
        Push(c, c.edi);  // 00437A3F push edi
        CallAt(c, R32(0x922D1Cu), 0x00437A46);  // 00437A40 call [0x00922D1C]
        c.edx = R32(c.esp + 0x28u);  // 00437A46 mov edx, [esp+0x28]
        Push(c, c.edx);  // 00437A4A push edx
        Push(c, c.edi);  // 00437A4B push edi
        CallAt(c, R32(0x922C8Cu), 0x00437A52);  // 00437A4C call [0x00922C8C]
        c.eax = R32(0x921CD0u);  // 00437A52 mov eax, [0x00921CD0]
        Push(c, c.eax);  // 00437A57 push eax
        Push(c, c.edi);  // 00437A58 push edi
        CallAt(c, R32(0x92268Cu), 0x00437A5F);  // 00437A59 call [0x0092268C]
        c.esp = c.esp + 0x28u;  // 00437A5F add esp, 0x28
    }
    c.edi = Pop(c);  // 00437A62 pop edi
    c.esi = Pop(c);  // 00437A63 pop esi
    c.ebp = Pop(c);  // 00437A64 pop ebp
    c.ebx = Pop(c);  // 00437A65 pop ebx
    c.esp = c.esp + 0x54u;  // 00437A66 add esp, 0x54
    return Ret(c);  // 00437A69 ret
}

// BroLvl_prologue_Event1Jeep1Mount (00441F90): calls the script interface's GScr_GetTagAngles ("tag_driver"), the script interface's GScr_GetTagOrigin, the script interface's GScr_GetTagAngles ("tag_passenger"), the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_Unlink, the script interface's ScrSentient_SetFloat_18, ScrField_hasweapon, BroScr_PutGunInHand, BroLvl_prologue_GetNode_ScrSentient_GetFloat_18_targetname ("event1_jeep1_driver_spot1"), BroLvl_prologue_IfaceC44Event1Driver, BroLvl_prologue_JeepPassengerDrones; in an SEH frame, its script strings released
void BroLvl_prologue_Event1Jeep1Mount(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00441F90 push 0xFFFFFFFF
    Push(c, 0x33CAC7u);  // 00441F92 push 0x33CAC7
    c.eax = R32(c.fs_base);  // 00441F97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00441F9D push eax
    W32(c.fs_base, c.esp);  // 00441F9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00441FA5 sub esp, 0x34
    Push(c, c.esi);  // 00441FA8 push esi
    Push(c, c.edi);  // 00441FA9 push edi
    Push(c, 0x0u);  // 00441FAA push 0x00
    c.ecx = c.esp + 0xCu;  // 00441FAC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x00441FB5);  // 00441FB0 call 0x0011D5D0
    c.edi = R32(c.esp + 0x54u);  // 00441FB5 mov edi, [esp+0x54]
    ua = c.edi; ub = 0xF1BB6FDu;
    W32(c.esp + 0x44u, 0x0u);  // 00441FBF mov dword ptr [esp+0x44], 0x00
    c.ecx = c.esp + 0x8u;  // 00441FC7 lea ecx, [esp+0x08]
    if (ua == ub) {  // 00441FCB jnz 0x0044207B
        Push(c, 0x7F5C28u);  // 00441FD1 push 0x7F5C28
        CallAt(c, 0x0011DD20, 0x00441FDB);  // 00441FD6 call 0x0011DD20
        LoadSS(c, 0, R32(0x922EB8u));  // 00441FDB movss xmm0, dword ptr [0x00922EB8]
        c.esi = R32(c.esp + 0x50u);  // 00441FE3 mov esi, [esp+0x50]
        c.eax = c.esp + 0x8u;  // 00441FE7 lea eax, [esp+0x08]
        Push(c, c.eax);  // 00441FEB push eax
        c.ecx = c.esp + 0x10u;  // 00441FEC lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00441FF0 push ecx
        Push(c, c.esi);  // 00441FF1 push esi
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00441FF2 movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00441FF8 movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00441FFE movss [esp+0x20], xmm0
        CallAt(c, R32(0x922620u), 0x0044200A);  // 00442004 call [0x00922620]
        c.edx = R32(c.esp + 0x18u);  // 0044200A mov edx, [esp+0x18]
        c.eax = R32(c.esp + 0x1Cu);  // 0044200E mov eax, [esp+0x1C]
        LoadSS(c, 0, R32(0x922EB8u));  // 00442012 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x20u);  // 0044201A mov ecx, [esp+0x20]
        W32(c.esp + 0x30u, c.edx);  // 0044201E mov [esp+0x30], edx
        c.edx = c.esp + 0x14u;  // 00442022 lea edx, [esp+0x14]
        W32(c.esp + 0x34u, c.eax);  // 00442026 mov [esp+0x34], eax
        Push(c, c.edx);  // 0044202A push edx
        c.eax = c.esp + 0x28u;  // 0044202B lea eax, [esp+0x28]
        Push(c, c.eax);  // 0044202F push eax
        Push(c, c.esi);  // 00442030 push esi
        W32(c.esp + 0x44u, c.ecx);  // 00442031 mov [esp+0x44], ecx
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00442035 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044203B movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00442041 movss [esp+0x38], xmm0
        CallAt(c, R32(0x92261Cu), 0x0044204D);  // 00442047 call [0x0092261C]
        c.ecx = R32(c.esp + 0x30u);  // 0044204D mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x34u);  // 00442051 mov edx, [esp+0x34]
        c.eax = R32(c.esp + 0x38u);  // 00442055 mov eax, [esp+0x38]
        W32(c.esp + 0x48u, c.ecx);  // 00442059 mov [esp+0x48], ecx
        c.ecx = R32(0x8C5908u);  // 0044205D mov ecx, [0x008C5908]
        W32(c.esp + 0x4Cu, c.edx);  // 00442063 mov [esp+0x4C], edx
        Push(c, c.ecx);  // 00442067 push ecx
        c.edx = c.esp + 0x40u;  // 00442068 lea edx, [esp+0x40]
        W32(c.esp + 0x54u, c.eax);  // 0044206C mov [esp+0x54], eax
        Push(c, c.edx);  // 00442070 push edx
        c.eax = c.esp + 0x50u;  // 00442071 lea eax, [esp+0x50]
        Push(c, c.eax);  // 00442075 push eax
        goto loc_00442120;  // 00442076 jmp 0x00442120
    }
    Push(c, 0x7F5C18u);  // 0044207B push 0x7F5C18
    CallAt(c, 0x0011DD20, 0x00442085);  // 00442080 call 0x0011DD20
    LoadSS(c, 0, R32(0x922EB8u));  // 00442085 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x50u);  // 0044208D mov esi, [esp+0x50]
    c.ecx = c.esp + 0x8u;  // 00442091 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00442095 push ecx
    c.edx = c.esp + 0x1Cu;  // 00442096 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0044209A push edx
    Push(c, c.esi);  // 0044209B push esi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0044209C movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004420A2 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004420A8 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x004420B4);  // 004420AE call [0x00922620]
    c.eax = R32(c.esp + 0x24u);  // 004420B4 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 004420B8 mov ecx, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 004420BC movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x2Cu);  // 004420C4 mov edx, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.eax);  // 004420C8 mov [esp+0x3C], eax
    c.eax = c.esp + 0x14u;  // 004420CC lea eax, [esp+0x14]
    W32(c.esp + 0x40u, c.ecx);  // 004420D0 mov [esp+0x40], ecx
    Push(c, c.eax);  // 004420D4 push eax
    c.ecx = c.esp + 0x1Cu;  // 004420D5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004420D9 push ecx
    Push(c, c.esi);  // 004420DA push esi
    W32(c.esp + 0x50u, c.edx);  // 004420DB mov [esp+0x50], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004420DF movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004420E5 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004420EB movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x004420F7);  // 004420F1 call [0x0092261C]
    c.edx = R32(c.esp + 0x24u);  // 004420F7 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 004420FB mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 004420FF mov ecx, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.edx);  // 00442103 mov [esp+0x3C], edx
    c.edx = R32(0x8C598Cu);  // 00442107 mov edx, [0x008C598C]
    W32(c.esp + 0x40u, c.eax);  // 0044210D mov [esp+0x40], eax
    Push(c, c.edx);  // 00442111 push edx
    c.eax = c.esp + 0x4Cu;  // 00442112 lea eax, [esp+0x4C]
    W32(c.esp + 0x48u, c.ecx);  // 00442116 mov [esp+0x48], ecx
    Push(c, c.eax);  // 0044211A push eax
    c.ecx = c.esp + 0x44u;  // 0044211B lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0044211F push ecx
loc_00442120:
    c.esi = R32(c.esp + 0x70u);  // 00442120 mov esi, [esp+0x70]
    Push(c, 0x54E3B2B6u);  // 00442124 push 0x54E3B2B6
    Push(c, c.esi);  // 00442129 push esi
    CallAt(c, R32(0x9224C0u), 0x00442130);  // 0044212A call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00442130 add esp, 0x2C
    c.eax = 0x54E3B2B6u;  // 00442133 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00442138 push eax
    Push(c, c.ecx);  // 00442139 push ecx
    c.eax = c.esp;  // 0044213A mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0044213C mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 00442140 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00442147);  // 00442142 call 0x0011E570
    Push(c, c.esi);  // 00442147 push esi
    CallAt(c, R32(0x92250Cu), 0x0044214E);  // 00442148 call [0x0092250C]
    c.esp = c.esp + 0xCu;  // 0044214E add esp, 0x0C
    if (c.edi == 0xF1BB6FDu) {  // 00442157 jnz 0x004421C5
        Push(c, 0x41800000u);  // 00442159 push 0x41800000
        Push(c, c.esi);  // 0044215E push esi
        CallAt(c, R32(0x922DF4u), 0x00442165);  // 0044215F call [0x00922DF4]
        c.esp = c.esp + 0x4u;  // 00442165 add esp, 0x04
        c.eax = c.esp;  // 00442168 mov eax, esp
        W32(c.esp + 0x50u, c.esp);  // 0044216A mov [esp+0x50], esp
        W32(c.eax, c.esi);  // 0044216E mov [eax], esi
        CallAt(c, 0x001951F0, 0x00442175);  // 00442170 call 0x001951F0
        W32(c.eax, 0x1u);  // 00442175 mov dword ptr [eax], 0x01
        c.esp = c.esp + 0x4u;  // 0044217B add esp, 0x04
        c.eax = 0x7151174u;  // 0044217E mov eax, 0x7151174
        Push(c, c.eax);  // 00442183 push eax
        Push(c, c.ecx);  // 00442184 push ecx
        c.eax = c.esp;  // 00442185 mov eax, esp
        W32(c.esp + 0x54u, c.esp);  // 00442187 mov [esp+0x54], esp
        W32(c.eax, c.esi);  // 0044218B mov [eax], esi
        CallAt(c, 0x001AD3F0, 0x00442192);  // 0044218D call 0x001AD3F0
        c.esp = c.esp + 0x4u;  // 00442192 add esp, 0x04
        c.ecx = c.esp;  // 00442195 mov ecx, esp
        W32(c.esp + 0x50u, c.esp);  // 00442197 mov [esp+0x50], esp
        Push(c, 0x7F7764u);  // 0044219B push 0x7F7764
        CallAt(c, 0x0011EB50, 0x004421A5);  // 004421A0 call 0x0011EB50
        Push(c, c.ecx);  // 004421A5 push ecx
        c.eax = c.esp;  // 004421A6 mov eax, esp
        W32(c.esp + 0x54u, c.esp);  // 004421A8 mov [esp+0x54], esp
        W32(c.eax, c.esi);  // 004421AC mov [eax], esi
        CallAt(c, 0x0041FA70, 0x004421B3);  // 004421AE call 0x0041FA70
        c.esp = c.esp + 0x4u;  // 004421B3 add esp, 0x04
        c.eax = c.esp;  // 004421B6 mov eax, esp
        W32(c.esp + 0x50u, c.esp);  // 004421B8 mov [esp+0x50], esp
        W32(c.eax, c.esi);  // 004421BC mov [eax], esi
        CallAt(c, 0x0041CF10, 0x004421C3);  // 004421BE call 0x0041CF10
        goto loc_004421D3;  // 004421C3 jmp 0x004421D3
    }
    Push(c, c.ecx);  // 004421C5 push ecx
    c.eax = c.esp;  // 004421C6 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 004421C8 mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 004421CC mov [eax], esi
    CallAt(c, 0x0043DA10, 0x004421D3);  // 004421CE call 0x0043DA10
loc_004421D3:
    c.esp = c.esp + 0x4u;  // 004421D3 add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 004421D6 lea ecx, [esp+0x08]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 004421DA mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004421E7);  // 004421E2 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 004421E7 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 004421EB pop edi
    W32(c.fs_base, c.ecx);  // 004421EC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004421F3 pop esi
    c.esp = c.esp + 0x40u;  // 004421F4 add esp, 0x40
    return Ret(c);  // 004421F7 ret
}

// BroLvl_prologue_ScriptKeyTable_Set_Wait (0044295A): calls ScriptKeyTable_Set, Scr_Wait, ScrField_script_offtime, the script interface's ScrEnt_GetOrigin (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, a tail jump to 0x44294A, ScrIface_Jump9E8, ScriptKeyTable_Find, a tail jump to 0x44294A
void BroLvl_prologue_ScriptKeyTable_Set_Wait(X86Context& c) {
    float fa = 0, fb = 0;
    goto loc_0044295A;
loc_0044294A:
    c.ecx = c.edi;  // 0044294A mov ecx, edi
    Push(c, 0xDBC2AA3Cu);  // 0044294C push 0xDBC2AA3C
    CallAt(c, 0x0011EA10, 0x00442956);  // 00442951 call 0x0011EA10
loc_00442956:
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00442956 mov byte ptr [eax], bl
    goto loc_00442960;  // 00442958 jmp 0x00442960
loc_0044295A:
    c.ebx = c.ebx;  // 0044295A lea ebx, [ebx]
loc_00442960:
    Push(c, 0x3F000000u);  // 00442960 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0044296A);  // 00442965 call 0x0011E4F0
    c.eax = c.esp;  // 0044296A mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0044296C mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00442970 mov [eax], esi
    CallAt(c, 0x001968C0, 0x00442977);  // 00442972 call 0x001968C0
    c.ecx = R32(c.eax);  // 00442977 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00442979 add esp, 0x04
    if (int32_t(c.ecx) >= int32_t(0x1u)) goto loc_00442B16;  // 0044297F jnl 0x00442B16
    c.ecx = R32(0x921CD0u);  // 00442985 mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 0044298B push ecx
    c.edx = c.esp + 0x54u;  // 0044298C lea edx, [esp+0x54]
    Push(c, c.edx);  // 00442990 push edx
    CallAt(c, R32(0x922B20u), 0x00442997);  // 00442991 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00442997 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00442999 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0044299C mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x7F77E4u));  // 0044299F movss xmm0, dword ptr [0x007F77E4]
    c.esp = c.esp + 0x8u;  // 004429A7 add esp, 0x08
    W32(c.esp + 0x44u, c.ecx);  // 004429AA mov [esp+0x44], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x44u);
    W32(c.esp + 0x48u, c.edx);  // 004429B3 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 004429B7 mov [esp+0x4C], eax
    if (!(fa > fb)) goto loc_00442ADA;  // 004429BB jbe 0x00442ADA
    c.ecx = R32(0x921CD0u);  // 004429C1 mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 004429C7 push ecx
    c.edx = c.esp + 0x60u;  // 004429C8 lea edx, [esp+0x60]
    Push(c, c.edx);  // 004429CC push edx
    CallAt(c, R32(0x922B20u), 0x004429D3);  // 004429CD call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 004429D3 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 004429D6 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 004429D8 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x7E5BF0u));  // 004429DB movss xmm0, dword ptr [0x007E5BF0]
    c.esp = c.esp + 0x8u;  // 004429E3 add esp, 0x08
    W32(c.esp + 0x30u, c.edx);  // 004429E6 mov [esp+0x30], edx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x30u);
    W32(c.esp + 0x2Cu, c.ecx);  // 004429EF mov [esp+0x2C], ecx
    W32(c.esp + 0x34u, c.eax);  // 004429F3 mov [esp+0x34], eax
    if (!(fa > fb)) goto loc_00442ADA;  // 004429F7 jbe 0x00442ADA
    if (uint32_t(R8(c.esp + 0x18u)) == (c.ebx & 0xFF)) goto loc_00442A93;  // 00442A01 jz 0x00442A93
    Push(c, 0xCu);  // 00442A07 push 0x0C
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00442A09 mov byte ptr [esp+0x1C], bl
    CallAt(c, R32(0x922928u), 0x00442A13);  // 00442A0D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00442A13 add esp, 0x04
    if (c.eax != c.ebx) {  // 00442A18 jz 0x00442A30
        c.ecx = R32(c.esp + 0x10u);  // 00442A1A mov ecx, [esp+0x10]
        W32(c.eax, 0x7F5BA0u);  // 00442A1E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41D950u);  // 00442A24 mov dword ptr [eax+0x04], 0x41D950
        W32(c.eax + 0x8u, c.ecx);  // 00442A2B mov [eax+0x08], ecx
        goto loc_00442A32;  // 00442A2E jmp 0x00442A32
    }
    c.eax = 0u;  // 00442A30 xor eax, eax
loc_00442A32:
    c.edx = R32(c.esp + 0x10u);  // 00442A32 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 00442A36 push ebx
    Push(c, c.eax);  // 00442A37 push eax
    Push(c, c.edx);  // 00442A38 push edx
    Push(c, c.ebx);  // 00442A39 push ebx
    Push(c, c.ebx);  // 00442A3A push ebx
    Push(c, c.ebx);  // 00442A3B push ebx
    CallAt(c, R32(0x92216Cu), 0x00442A42);  // 00442A3C call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00442A42 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00442A47 add esp, 0x18
    if (c.eax != c.ebx) {  // 00442A4C jz 0x00442A53
        c.eax = c.eax + 0x4u;  // 00442A4E add eax, 0x04
        goto loc_00442A55;  // 00442A51 jmp 0x00442A55
    }
    c.eax = 0u;  // 00442A53 xor eax, eax
loc_00442A55:
    c.edi = R32(c.eax);  // 00442A55 mov edi, [eax]
    Push(c, 0x14u);  // 00442A57 push 0x14
    CallAt(c, R32(0x922928u), 0x00442A5F);  // 00442A59 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00442A5F add esp, 0x04
    if (c.eax != c.ebx) {  // 00442A64 jz 0x00442A82
        c.ecx = R32(c.esp + 0x10u);  // 00442A66 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4A10u);  // 00442A6A mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x434380u);  // 00442A70 mov dword ptr [eax+0x04], 0x434380
        W32(c.eax + 0x8u, c.edi);  // 00442A77 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 00442A7A mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.ecx);  // 00442A7D mov [eax+0x10], ecx
        goto loc_00442A84;  // 00442A80 jmp 0x00442A84
    }
    c.eax = 0u;  // 00442A82 xor eax, eax
loc_00442A84:
    Push(c, c.ebx);  // 00442A84 push ebx
    Push(c, c.eax);  // 00442A85 push eax
    Push(c, c.edi);  // 00442A86 push edi
    Push(c, c.ebx);  // 00442A87 push ebx
    Push(c, c.ebx);  // 00442A88 push ebx
    Push(c, c.ebx);  // 00442A89 push ebx
    CallAt(c, R32(0x92216Cu), 0x00442A90);  // 00442A8A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00442A90 add esp, 0x18
loc_00442A93:
    Push(c, c.ebp);  // 00442A93 push ebp
    CallAt(c, 0x0011DB20, 0x00442A99);  // 00442A94 call 0x0011DB20
    c.edi = c.eax;  // 00442A99 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00442A9B add esp, 0x04
    if (c.edi == c.ebx) {  // 00442AA0 jnz 0x00442AA7
        c.edi = 0x922E94u;  // 00442AA2 mov edi, 0x922E94
    }
    Push(c, 0xDBC2AA3Cu);  // 00442AA7 push 0xDBC2AA3C
    c.ecx = c.edi;  // 00442AAC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00442AB3);  // 00442AAE call 0x0011DB70
    if (c.eax == c.ebx) {  // 00442AB5 jnz 0x00442AD2
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00442AB7 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 00442ABD mov byte ptr [esp+0x14], dl
        c.eax = R32(c.esp + 0x14u);  // 00442AC1 mov eax, [esp+0x14]
        Push(c, c.eax);  // 00442AC5 push eax
        Push(c, 0xDBC2AA3Cu);  // 00442AC6 push 0xDBC2AA3C
        c.ecx = c.edi;  // 00442ACB mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00442AD2);  // 00442ACD call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 00442AD2 mov byte ptr [eax], 0x01
    goto loc_00442960;  // 00442AD5 jmp 0x00442960
loc_00442ADA:
    Push(c, c.ebp);  // 00442ADA push ebp
    CallAt(c, 0x0011DB20, 0x00442AE0);  // 00442ADB call 0x0011DB20
    c.edi = c.eax;  // 00442AE0 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00442AE2 add esp, 0x04
    if (c.edi == c.ebx) {  // 00442AE7 jnz 0x00442AEE
        c.edi = 0x922E94u;  // 00442AE9 mov edi, 0x922E94
    }
    Push(c, 0xDBC2AA3Cu);  // 00442AEE push 0xDBC2AA3C
    c.ecx = c.edi;  // 00442AF3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00442AFA);  // 00442AF5 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_00442956;  // 00442AFC jnz 0x00442956
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00442B02 mov cl, byte ptr [0x00922ED0]
    W8(c.esp + 0x20u, uint8_t((c.ecx & 0xFF)));  // 00442B08 mov byte ptr [esp+0x20], cl
    c.edx = R32(c.esp + 0x20u);  // 00442B0C mov edx, [esp+0x20]
    Push(c, c.edx);  // 00442B10 push edx
    goto loc_0044294A;  // 00442B11 jmp 0x0044294A
loc_00442B16:
    Push(c, c.ebp);  // 00442B16 push ebp
    CallAt(c, 0x0011DB20, 0x00442B1C);  // 00442B17 call 0x0011DB20
    c.edi = c.eax;  // 00442B1C mov edi, eax
    c.esp = c.esp + 0x4u;  // 00442B1E add esp, 0x04
    if (c.edi == c.ebx) {  // 00442B23 jnz 0x00442B2A
        c.edi = 0x922E94u;  // 00442B25 mov edi, 0x922E94
    }
    Push(c, 0xDBC2AA3Cu);  // 00442B2A push 0xDBC2AA3C
    c.ecx = c.edi;  // 00442B2F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00442B36);  // 00442B31 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_00442956;  // 00442B38 jnz 0x00442956
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00442B3E mov al, byte ptr [0x00922ED0]
    W8(c.esp + 0x24u, uint8_t((c.eax & 0xFF)));  // 00442B43 mov byte ptr [esp+0x24], al
    c.ecx = R32(c.esp + 0x24u);  // 00442B47 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 00442B4B push ecx
    goto loc_0044294A;  // 00442B4C jmp 0x0044294A
}

// BroLvl_prologue_RandomInt_GetVehicleNode_targetname (00443DF0): calls the script interface's Scr_RandomInt, the script interface's GScr_GetVehicleNode ("targetname", "event4_ambient_vehicle_path1"), the script interface's GScr_GetVehicleNode ("targetname", "event4_ambient_vehicle_path2"), the script interface's GScr_Vehicle_AttachPath, the script interface's ScrEnt_SetHealth, Scr_StartThread_ent_str_PROLOGUE ("no_turret"), the script interface's GScr_Vehicle_StartPath, Scr_GetEntArray ("event4_sherman1_ambient_background_targets"), PtrVector_Assign_PROLOGUE_45C270, BroLvl_prologue_AddToKeyArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTillTimeout, the script interface's GScr_Delete, Scr_Free; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); threads of BroScr_TankInit_2; in an SEH frame, its script strings released
void BroLvl_prologue_RandomInt_GetVehicleNode_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00443DF0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00443DF6 push 0xFFFFFFFF
    Push(c, 0x33CD13u);  // 00443DF8 push 0x33CD13
    Push(c, c.eax);  // 00443DFD push eax
    W32(c.fs_base, c.esp);  // 00443DFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00443E05 sub esp, 0x14
    Push(c, c.ebx);  // 00443E08 push ebx
    Push(c, c.esi);  // 00443E09 push esi
    Push(c, 0x2u);  // 00443E0A push 0x02
    CallAt(c, R32(0x92222Cu), 0x00443E12);  // 00443E0C call [0x0092222C]
    c.esi = R32(c.esp + 0x30u);  // 00443E12 mov esi, [esp+0x30]
    c.ebx = 0u;  // 00443E16 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 00443E18 add esp, 0x04
    if (c.eax == c.ebx) {  // 00443E1D jnz 0x00443E5C
        Push(c, 0x82DDA8u);  // 00443E1F push 0x82DDA8
        c.ecx = c.esp + 0xCu;  // 00443E24 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x00443E2D);  // 00443E28 call 0x0011EB50
        Push(c, 0x7F50ACu);  // 00443E2D push 0x7F50AC
        c.ecx = c.esp + 0x30u;  // 00443E32 lea ecx, [esp+0x30]
        W32(c.esp + 0x28u, c.ebx);  // 00443E36 mov [esp+0x28], ebx
        CallAt(c, 0x0011EB50, 0x00443E3F);  // 00443E3A call 0x0011EB50
        Push(c, c.ebx);  // 00443E3F push ebx
        Push(c, c.ebx);  // 00443E40 push ebx
        c.eax = c.esp + 0x10u;  // 00443E41 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00443E45 push eax
        c.ecx = c.esp + 0x38u;  // 00443E46 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 00443E4A push ecx
        W8(c.esp + 0x34u, uint8_t(0x1u));  // 00443E4B mov byte ptr [esp+0x34], 0x01
        CallAt(c, R32(0x9221D0u), 0x00443E56);  // 00443E50 call [0x009221D0]
        W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00443E56 mov byte ptr [esp+0x34], bl
        goto loc_00443EA1;  // 00443E5A jmp 0x00443EA1
    }
    if (c.eax != 0x1u) goto loc_00443ED1;  // 00443E5F jnz 0x00443ED1
    Push(c, 0x82DDA8u);  // 00443E61 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00443E66 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00443E6F);  // 00443E6A call 0x0011EB50
    Push(c, 0x7F508Cu);  // 00443E6F push 0x7F508C
    c.ecx = c.esp + 0x30u;  // 00443E74 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0x2u);  // 00443E78 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011EB50, 0x00443E85);  // 00443E80 call 0x0011EB50
    Push(c, c.ebx);  // 00443E85 push ebx
    Push(c, c.ebx);  // 00443E86 push ebx
    c.eax = c.esp + 0x10u;  // 00443E87 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00443E8B push eax
    c.ecx = c.esp + 0x38u;  // 00443E8C lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00443E90 push ecx
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 00443E91 mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221D0u), 0x00443E9C);  // 00443E96 call [0x009221D0]
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00443E9C mov byte ptr [esp+0x34], 0x02
loc_00443EA1:
    c.ecx = c.esp + 0x3Cu;  // 00443EA1 lea ecx, [esp+0x3C]
    c.esp = c.esp + 0x10u;  // 00443EA5 add esp, 0x10
    W32(c.esp + 0xCu, c.eax);  // 00443EA8 mov [esp+0x0C], eax
    CallAt(c, 0x0011D640, 0x00443EB1);  // 00443EAC call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00443EB1 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00443EB5 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00443EC2);  // 00443EBD call 0x0011D640
    c.edx = c.esp + 0xCu;  // 00443EC2 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00443EC6 push edx
    Push(c, c.esi);  // 00443EC7 push esi
    CallAt(c, R32(0x92287Cu), 0x00443ECE);  // 00443EC8 call [0x0092287C]
    c.esp = c.esp + 0x8u;  // 00443ECE add esp, 0x08
loc_00443ED1:
    Push(c, 0xBB8u);  // 00443ED1 push 0xBB8
    Push(c, c.esi);  // 00443ED6 push esi
    CallAt(c, R32(0x922B94u), 0x00443EDD);  // 00443ED7 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00443EDD add esp, 0x08
    W32(c.esp + 0x10u, c.ebx);  // 00443EE0 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00443EE4 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00443EE8 mov [esp+0x18], ebx
    Push(c, 0x7F7820u);  // 00443EEC push 0x7F7820
    c.ecx = c.esp + 0x30u;  // 00443EF1 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0x4u);  // 00443EF5 mov dword ptr [esp+0x28], 0x04
    CallAt(c, 0x0011EB50, 0x00443F02);  // 00443EFD call 0x0011EB50
    Push(c, c.eax);  // 00443F02 push eax
    Push(c, c.ecx);  // 00443F03 push ecx
    c.eax = c.esp;  // 00443F04 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00443F06 mov [esp+0x14], esp
    Push(c, 0x1673C0u);  // 00443F0A push 0x1673C0
    Push(c, c.ebx);  // 00443F0F push ebx
    Push(c, c.ebx);  // 00443F10 push ebx
    Push(c, c.ebx);  // 00443F11 push ebx
    Push(c, c.ebx);  // 00443F12 push ebx
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 00443F13 mov byte ptr [esp+0x40], 0x05
    W32(c.eax, c.esi);  // 00443F18 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x00443F1F);  // 00443F1A call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00443F1F add esp, 0x1C
    c.ecx = c.esp + 0x2Cu;  // 00443F22 lea ecx, [esp+0x2C]
    W8(c.esp + 0x24u, uint8_t(0x4u));  // 00443F26 mov byte ptr [esp+0x24], 0x04
    CallAt(c, 0x0011D640, 0x00443F30);  // 00443F2B call 0x0011D640
    Push(c, c.esi);  // 00443F30 push esi
    CallAt(c, R32(0x922880u), 0x00443F37);  // 00443F31 call [0x00922880]
    c.esp = c.esp + 0x4u;  // 00443F37 add esp, 0x04
    Push(c, 0x7F7A50u);  // 00443F3A push 0x7F7A50
    c.ecx = c.esp + 0x30u;  // 00443F3F lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x00443F48);  // 00443F43 call 0x0011EB50
    Push(c, c.ebx);  // 00443F48 push ebx
    c.ecx = c.esp + 0x14u;  // 00443F49 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00443F4D push ecx
    c.eax = 0xD786B4Cu;  // 00443F4E mov eax, 0xD786B4C
    Push(c, c.eax);  // 00443F53 push eax
    c.edx = c.esp + 0x38u;  // 00443F54 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00443F58 push edx
    W8(c.esp + 0x34u, uint8_t(0x6u));  // 00443F59 mov byte ptr [esp+0x34], 0x06
    CallAt(c, 0x0011F5D0, 0x00443F63);  // 00443F5E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00443F63 add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 00443F66 lea ecx, [esp+0x2C]
    W8(c.esp + 0x24u, uint8_t(0x4u));  // 00443F6A mov byte ptr [esp+0x24], 0x04
    CallAt(c, 0x0011D640, 0x00443F74);  // 00443F6F call 0x0011D640
    c.esp = c.esp - 0xCu;  // 00443F74 sub esp, 0x0C
    c.ecx = c.esp;  // 00443F77 mov ecx, esp
    c.eax = c.esp + 0x1Cu;  // 00443F79 lea eax, [esp+0x1C]
    W32(c.esp + 0x38u, c.esp);  // 00443F7D mov [esp+0x38], esp
    Push(c, c.eax);  // 00443F81 push eax
    W32(c.ecx, c.ebx);  // 00443F82 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00443F84 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00443F87 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00443F8F);  // 00443F8A call 0x0045C270
    Push(c, c.ecx);  // 00443F8F push ecx
    c.eax = c.esp;  // 00443F90 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00443F92 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 00443F96 mov [eax], esi
    CallAt(c, 0x0043FBD0, 0x00443F9D);  // 00443F98 call 0x0043FBD0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 00443F9D movss xmm0, dword ptr [0x007BD0C8]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00443FA5 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00443FAB movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x14u);  // 00443FB3 push 0x14
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00443FB5 movss [esp+0x40], xmm0
    CallAt(c, R32(0x922928u), 0x00443FC1);  // 00443FBB call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00443FC1 add esp, 0x14
    if (c.eax != c.ebx) {  // 00443FC6 jz 0x00443FE8
        c.ecx = R32(c.esp + 0x2Cu);  // 00443FC8 mov ecx, [esp+0x2C]
        c.edx = R32(c.esp + 0xCu);  // 00443FCC mov edx, [esp+0x0C]
        W32(c.eax, 0x7F4A64u);  // 00443FD0 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x43D4F0u);  // 00443FD6 mov dword ptr [eax+0x04], 0x43D4F0
        W32(c.eax + 0x8u, c.esi);  // 00443FDD mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00443FE0 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00443FE3 mov [eax+0x10], edx
        goto loc_00443FEA;  // 00443FE6 jmp 0x00443FEA
    }
    c.eax = 0u;  // 00443FE8 xor eax, eax
loc_00443FEA:
    Push(c, c.ebx);  // 00443FEA push ebx
    Push(c, c.eax);  // 00443FEB push eax
    Push(c, c.esi);  // 00443FEC push esi
    Push(c, c.ebx);  // 00443FED push ebx
    Push(c, c.ebx);  // 00443FEE push ebx
    Push(c, c.ebx);  // 00443FEF push ebx
    CallAt(c, R32(0x92216Cu), 0x00443FF6);  // 00443FF0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00443FF6 add esp, 0x18
    c.eax = 0x485DE552u;  // 00443FF9 mov eax, 0x485DE552
    Push(c, 0x42F00000u);  // 00443FFE push 0x42F00000
    Push(c, c.eax);  // 00444003 push eax
    Push(c, c.ecx);  // 00444004 push ecx
    c.eax = c.esp;  // 00444005 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00444007 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0044400B mov [eax], esi
    CallAt(c, 0x0011E5E0, 0x00444012);  // 0044400D call 0x0011E5E0
    Push(c, c.esi);  // 00444012 push esi
    CallAt(c, R32(0x922540u), 0x00444019);  // 00444013 call [0x00922540]
    c.eax = R32(c.esp + 0x20u);  // 00444019 mov eax, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 0044401D add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00444022 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 0044402A jz 0x00444035
        Push(c, c.eax);  // 0044402C push eax
        CallAt(c, 0x002F5E10, 0x00444032);  // 0044402D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00444032 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00444035 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 00444039 pop esi
    W32(c.fs_base, c.ecx);  // 0044403A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00444041 pop ebx
    c.esp = c.esp + 0x20u;  // 00444042 add esp, 0x20
    return Ret(c);  // 00444045 ret
}

// BroLvl_prologue_EndOn_ScrIface_Alloc_ShermanTank (00444D50): calls the script interface's Scr_EndOn, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomInt, the script interface's GScr_SpawnVehicle ("ShermanTank", "event4_sherman1_ambient_background", "v_sherman"), ScrField_vehicletype ("ShermanTank"), the script interface's ScrIface_Alloc, the script interface's GScr_SpawnVehicle ("ShermanTank", "event4_sherman1_ambient_background", "v_sherman"), the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait; sets to 1 the bytes +0x64, +0x60 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_EndOn_ScrIface_Alloc_ShermanTank(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00444D50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00444D56 push 0xFFFFFFFF
    Push(c, 0x33CDF1u);  // 00444D58 push 0x33CDF1
    Push(c, c.eax);  // 00444D5D push eax
    c.eax = R32(0x921CBCu);  // 00444D5E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 00444D63 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00444D6A sub esp, 0x48
    Push(c, c.ebx);  // 00444D6D push ebx
    Push(c, c.ebp);  // 00444D6E push ebp
    c.ebx = 0u;  // 00444D6F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 00444D73 push esi
    Push(c, c.edi);  // 00444D74 push edi
    if (ua != ub) {  // 00444D75 jz 0x00444D7C
        c.eax = c.eax + 0x4u;  // 00444D77 add eax, 0x04
        goto loc_00444D7E;  // 00444D7A jmp 0x00444D7E
    }
    c.eax = 0u;  // 00444D7C xor eax, eax
loc_00444D7E:
    c.eax = R32(c.eax);  // 00444D7E mov eax, [eax]
    Push(c, 0xDC2D6EF1u);  // 00444D80 push 0xDC2D6EF1
    Push(c, c.eax);  // 00444D85 push eax
    CallAt(c, R32(0x922188u), 0x00444D8C);  // 00444D86 call [0x00922188]
    Push(c, 0xCu);  // 00444D8C push 0x0C
    CallAt(c, R32(0x922928u), 0x00444D94);  // 00444D8E call [0x00922928]
    c.ecx = R32(c.esp + 0x74u);  // 00444D94 mov ecx, [esp+0x74]
    c.esp = c.esp + 0xCu;  // 00444D98 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00444D9D jz 0x00444DB1
        W32(c.eax, 0x7F5BA0u);  // 00444D9F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41E700u);  // 00444DA5 mov dword ptr [eax+0x04], 0x41E700
        W32(c.eax + 0x8u, c.ecx);  // 00444DAC mov [eax+0x08], ecx
        goto loc_00444DB3;  // 00444DAF jmp 0x00444DB3
    }
    c.eax = 0u;  // 00444DB1 xor eax, eax
loc_00444DB3:
    Push(c, c.ebx);  // 00444DB3 push ebx
    Push(c, c.eax);  // 00444DB4 push eax
    Push(c, c.ecx);  // 00444DB5 push ecx
    Push(c, c.ebx);  // 00444DB6 push ebx
    Push(c, c.ebx);  // 00444DB7 push ebx
    Push(c, c.ebx);  // 00444DB8 push ebx
    CallAt(c, R32(0x92216Cu), 0x00444DBF);  // 00444DB9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00444DBF add esp, 0x18
    c.edi = c.edi | 0xFFFFFFFFu;  // 00444DC2 or edi, 0xFFFFFFFF
    c.ebp = 0x443DF0u;  // 00444DC5 mov ebp, 0x443DF0
    c.ebx = c.ebx;  // 00444DCA lea ebx, [ebx]
loc_00444DD0:
    Push(c, 0x3u);  // 00444DD0 push 0x03
    CallAt(c, R32(0x92222Cu), 0x00444DD8);  // 00444DD2 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 00444DD8 add esp, 0x04
    if (c.eax != c.ebx) goto loc_00444ED0;  // 00444DDD jnz 0x00444ED0
    Push(c, 0x7F7930u);  // 00444DE3 push 0x7F7930
    c.ecx = c.esp + 0x18u;  // 00444DE8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00444DF1);  // 00444DEC call 0x0011EB50
    Push(c, 0x7F7BA4u);  // 00444DF1 push 0x7F7BA4
    c.ecx = c.esp + 0x14u;  // 00444DF6 lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, c.ebx);  // 00444DFA mov [esp+0x64], ebx
    CallAt(c, 0x0011EB50, 0x00444E03);  // 00444DFE call 0x0011EB50
    Push(c, 0x7F790Cu);  // 00444E03 push 0x7F790C
    c.ecx = c.esp + 0x6Cu;  // 00444E08 lea ecx, [esp+0x6C]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00444E0C mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011EB50, 0x00444E16);  // 00444E11 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00444E16 xorps xmm0, xmm0
    Push(c, c.ebx);  // 00444E19 push ebx
    c.eax = c.esp + 0x2Cu;  // 00444E1A lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00444E1E push eax
    c.ecx = c.esp + 0x3Cu;  // 00444E1F lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00444E23 push ecx
    c.edx = c.esp + 0x20u;  // 00444E24 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00444E28 push edx
    c.eax = c.esp + 0x20u;  // 00444E29 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00444E2D push eax
    c.ecx = c.esp + 0x7Cu;  // 00444E2E lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 00444E32 push ecx
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 00444E33 mov byte ptr [esp+0x78], 0x02
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00444E38 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00444E3E movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00444E44 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00444E4A movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00444E50 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00444E56 movss [esp+0x54], xmm0
    CallAt(c, R32(0x9222FCu), 0x00444E62);  // 00444E5C call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 00444E62 add esp, 0x18
    c.ecx = c.esp + 0x68u;  // 00444E65 lea ecx, [esp+0x68]
    c.esi = c.eax;  // 00444E69 mov esi, eax
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 00444E6B mov byte ptr [esp+0x60], 0x01
    CallAt(c, 0x0011D640, 0x00444E75);  // 00444E70 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00444E75 lea ecx, [esp+0x10]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 00444E79 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x00444E82);  // 00444E7D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00444E82 lea ecx, [esp+0x14]
loc_00444E86:
    W32(c.esp + 0x60u, c.edi);  // 00444E86 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00444E8F);  // 00444E8A call 0x0011D640
    Push(c, 0x7F7930u);  // 00444E8F push 0x7F7930
    Push(c, c.ecx);  // 00444E94 push ecx
    c.eax = c.esp;  // 00444E95 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00444E97 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00444E9B mov [eax], esi
    CallAt(c, 0x0018EC80, 0x00444EA2);  // 00444E9D call 0x0018EC80
    c.esp = c.esp + 0x4u;  // 00444EA2 add esp, 0x04
    c.ecx = c.eax;  // 00444EA5 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00444EAC);  // 00444EA7 call 0x0011DD20
    Push(c, 0xCu);  // 00444EAC push 0x0C
    CallAt(c, R32(0x922928u), 0x00444EB4);  // 00444EAE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00444EB4 add esp, 0x04
    if (c.eax == c.ebx) goto loc_00444F86;  // 00444EB9 jz 0x00444F86
    W32(c.eax, 0x7F5BA0u);  // 00444EBF mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, c.ebp);  // 00444EC5 mov [eax+0x04], ebp
    W32(c.eax + 0x8u, c.esi);  // 00444EC8 mov [eax+0x08], esi
    goto loc_00444F88;  // 00444ECB jmp 0x00444F88
loc_00444ED0:
    if (c.eax != 0x1u) goto loc_00444F97;  // 00444ED3 jnz 0x00444F97
    Push(c, 0x7F7930u);  // 00444ED9 push 0x7F7930
    c.ecx = c.esp + 0x24u;  // 00444EDE lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00444EE7);  // 00444EE2 call 0x0011EB50
    Push(c, 0x7F7BA4u);  // 00444EE7 push 0x7F7BA4
    c.ecx = c.esp + 0x20u;  // 00444EEC lea ecx, [esp+0x20]
    W32(c.esp + 0x64u, 0x3u);  // 00444EF0 mov dword ptr [esp+0x64], 0x03
    CallAt(c, 0x0011EB50, 0x00444EFD);  // 00444EF8 call 0x0011EB50
    Push(c, 0x7F790Cu);  // 00444EFD push 0x7F790C
    c.ecx = c.esp + 0x1Cu;  // 00444F02 lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 00444F06 mov byte ptr [esp+0x64], 0x04
    CallAt(c, 0x0011EB50, 0x00444F10);  // 00444F0B call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00444F10 xorps xmm0, xmm0
    Push(c, c.ebx);  // 00444F13 push ebx
    c.edx = c.esp + 0x44u;  // 00444F14 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00444F18 push edx
    c.eax = c.esp + 0x54u;  // 00444F19 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00444F1D push eax
    c.ecx = c.esp + 0x2Cu;  // 00444F1E lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00444F22 push ecx
    c.edx = c.esp + 0x2Cu;  // 00444F23 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00444F27 push edx
    c.eax = c.esp + 0x2Cu;  // 00444F28 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00444F2C push eax
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 00444F2D mov byte ptr [esp+0x78], 0x05
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00444F32 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00444F38 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00444F3E movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00444F44 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00444F4A movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00444F50 movss [esp+0x6C], xmm0
    CallAt(c, R32(0x9222FCu), 0x00444F5C);  // 00444F56 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 00444F5C add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 00444F5F lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00444F63 mov esi, eax
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 00444F65 mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011D640, 0x00444F6F);  // 00444F6A call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00444F6F lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 00444F73 mov byte ptr [esp+0x60], 0x03
    CallAt(c, 0x0011D640, 0x00444F7D);  // 00444F78 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00444F7D lea ecx, [esp+0x20]
    goto loc_00444E86;  // 00444F81 jmp 0x00444E86
loc_00444F86:
    c.eax = 0u;  // 00444F86 xor eax, eax
loc_00444F88:
    Push(c, c.ebx);  // 00444F88 push ebx
    Push(c, c.eax);  // 00444F89 push eax
    Push(c, c.esi);  // 00444F8A push esi
    Push(c, c.ebx);  // 00444F8B push ebx
    Push(c, c.ebx);  // 00444F8C push ebx
    Push(c, c.ebx);  // 00444F8D push ebx
    CallAt(c, R32(0x92216Cu), 0x00444F94);  // 00444F8E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00444F94 add esp, 0x18
loc_00444F97:
    Push(c, 0x40400000u);  // 00444F97 push 0x40400000
    CallAt(c, R32(0x922230u), 0x00444FA2);  // 00444F9C call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00444FA2 fadd [0x0083EB98]
    FstpF(c, c.esp);  // 00444FA8 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00444FB0);  // 00444FAB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00444FB0 add esp, 0x04
    goto loc_00444DD0;  // 00444FB3 jmp 0x00444DD0
}

// BroLvl_prologue_GetOrigin_GetTime_script_origin (004474AA): calls the script interface's ScrEnt_GetOrigin, the script interface's GScr_GetTime, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetTime, the script interface's Scr_RandomInt, the script interface's ScrEnt_GetOrigin, Scr_Wait, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_PlaySound ("artillery_dirt"), the script interface's ScrEnt_GetHealth (2 times), the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, Scr_Free; sets to 1 the byte +0xF0 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_GetOrigin_GetTime_script_origin(X86Context& c) {
    float fa = 0, fb = 0;
    c.ebx = c.ebx;  // 004474AA lea ebx, [ebx]
loc_004474B0:
    c.edx = R32(0x921CD0u);  // 004474B0 mov edx, [0x00921CD0]
    Push(c, c.edx);  // 004474B6 push edx
    c.eax = c.esp + 0x38u;  // 004474B7 lea eax, [esp+0x38]
    Push(c, c.eax);  // 004474BB push eax
    CallAt(c, R32(0x922B20u), 0x004474C2);  // 004474BC call [0x00922B20]
    c.ecx = R32(c.eax);  // 004474C2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004474C4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004474C7 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x7F7D9Cu));  // 004474CA movss xmm0, dword ptr [0x007F7D9C]
    c.esp = c.esp + 0x8u;  // 004474D2 add esp, 0x08
    W32(c.esp + 0x1Cu, c.ecx);  // 004474D5 mov [esp+0x1C], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x1Cu);
    W32(c.esp + 0x20u, c.edx);  // 004474DE mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 004474E2 mov [esp+0x24], eax
    if (!(fa > fb)) goto loc_004475A0;  // 004474E6 jbe 0x004475A0
    CallAt(c, R32(0x9223C4u), 0x004474F2);  // 004474EC call [0x009223C4]
    c.ecx = 0u;  // 004474F2 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 004474F6 setnle cl
    c.eax = c.ecx;  // 004474F9 mov eax, ecx
    if (c.eax == c.ebx) goto loc_00447569;  // 004474FD jz 0x00447569
    c.eax = R32(0x921CBCu);  // 004474FF mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00447506 jz 0x0044750D
        c.eax = c.eax + 0x4u;  // 00447508 add eax, 0x04
        goto loc_0044750F;  // 0044750B jmp 0x0044750F
    }
    c.eax = 0u;  // 0044750D xor eax, eax
loc_0044750F:
    c.esi = R32(c.eax);  // 0044750F mov esi, [eax]
    Push(c, 0x14u);  // 00447511 push 0x14
    CallAt(c, R32(0x922928u), 0x00447519);  // 00447513 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00447519 add esp, 0x04
    if (c.eax != c.ebx) {  // 0044751E jz 0x0044753E
        W32(c.eax, 0x7F4B90u);  // 00447520 mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, 0x431E90u);  // 00447526 mov dword ptr [eax+0x04], 0x431E90
        W32(c.eax + 0x8u, c.esi);  // 0044752D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00447530 mov [eax+0x0C], edi
        c.edx = R32(0x922EBCu);  // 00447533 mov edx, [0x00922EBC]
        W32(c.eax + 0x10u, c.edx);  // 00447539 mov [eax+0x10], edx
        goto loc_00447540;  // 0044753C jmp 0x00447540
    }
    c.eax = 0u;  // 0044753E xor eax, eax
loc_00447540:
    Push(c, c.ebx);  // 00447540 push ebx
    Push(c, c.eax);  // 00447541 push eax
    Push(c, c.esi);  // 00447542 push esi
    Push(c, c.ebx);  // 00447543 push ebx
    Push(c, c.ebx);  // 00447544 push ebx
    Push(c, c.ebx);  // 00447545 push ebx
    CallAt(c, R32(0x92216Cu), 0x0044754C);  // 00447546 call [0x0092216C]
    CallAt(c, R32(0x9223C4u), 0x00447552);  // 0044754C call [0x009223C4]
    Push(c, 0xBB8u);  // 00447552 push 0xBB8
    c.esi = c.eax;  // 00447557 mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x0044755F);  // 00447559 call [0x0092222C]
    c.eax = c.eax + 0xBB8u;  // 0044755F add eax, 0xBB8
    c.esp = c.esp + 0x1Cu;  // 00447564 add esp, 0x1C
    c.esi = c.esi + c.eax;  // 00447567 add esi, eax
loc_00447569:
    c.eax = R32(0x921CD0u);  // 00447569 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 0044756E push eax
    c.ecx = c.esp + 0x44u;  // 0044756F lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00447573 push ecx
    CallAt(c, R32(0x922B20u), 0x0044757A);  // 00447574 call [0x00922B20]
    c.edx = R32(c.eax);  // 0044757A mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0044757C mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x7F4EF0u));  // 0044757F movss xmm0, dword ptr [0x007F4EF0]
    W32(c.esp + 0x18u, c.edx);  // 00447587 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x8u);  // 0044758B mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0044758E add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x10u);
    W32(c.esp + 0x14u, c.ecx);  // 00447596 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 0044759A mov [esp+0x18], edx
    if (fa > fb) goto loc_004475B2;  // 0044759E jnbe 0x004475B2
loc_004475A0:
    Push(c, 0x3F000000u);  // 004475A0 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004475AA);  // 004475A5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004475AA add esp, 0x04
    goto loc_004474B0;  // 004475AD jmp 0x004474B0
loc_004475B2:
    c.eax = R32(0x921CBCu);  // 004475B2 mov eax, [0x00921CBC]
    Push(c, 0x83AB88u);  // 004475B7 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 004475BC lea ecx, [esp+0x10]
    W8(c.eax + 0xF0u, uint8_t(0x1u));  // 004475C0 mov byte ptr [eax+0xF0], 0x01
    CallAt(c, 0x0011EB50, 0x004475CC);  // 004475C7 call 0x0011EB50
    c.ecx = R32(0x921CD0u);  // 004475CC mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 004475D2 push ecx
    c.edx = c.esp + 0x44u;  // 004475D3 lea edx, [esp+0x44]
    Push(c, c.edx);  // 004475D7 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 004475D8 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x922B20u), 0x004475E3);  // 004475DD call [0x00922B20]
    c.ecx = R32(c.eax);  // 004475E3 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 004475E5 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 004475E9 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 004475EC mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 004475F0 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 004475F3 push ebx
    c.ecx = c.esp + 0x28u;  // 004475F4 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004475F8 push ecx
    c.edx = c.esp + 0x1Cu;  // 004475F9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004475FD push edx
    W32(c.esp + 0x38u, c.eax);  // 004475FE mov [esp+0x38], eax
    CallAt(c, R32(0x9222F0u), 0x00447608);  // 00447602 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00447608 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0044760B lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0044760F mov esi, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00447611 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0044761A);  // 00447615 call 0x0011D640
    Push(c, 0x7F7C7Cu);  // 0044761A push 0x7F7C7C
    c.ecx = c.esp + 0x10u;  // 0044761F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00447628);  // 00447623 call 0x0011EB50
    Push(c, c.ebx);  // 00447628 push ebx
    Push(c, c.ebx);  // 00447629 push ebx
    Push(c, c.ebx);  // 0044762A push ebx
    c.eax = c.esp + 0x18u;  // 0044762B lea eax, [esp+0x18]
    Push(c, c.eax);  // 0044762F push eax
    Push(c, c.esi);  // 00447630 push esi
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 00447631 mov byte ptr [esp+0x68], 0x03
    CallAt(c, R32(0x9221DCu), 0x0044763C);  // 00447636 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0044763C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0044763F lea ecx, [esp+0x0C]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00447643 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0044764C);  // 00447647 call 0x0011D640
    c.ecx = R32(0x921CD0u);  // 0044764C mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 00447652 push ecx
    CallAt(c, R32(0x922B90u), 0x00447659);  // 00447653 call [0x00922B90]
    c.edx = R32(0x921CD0u);  // 00447659 mov edx, [0x00921CD0]
    c.eax = c.eax + 0x64u;  // 0044765F add eax, 0x64
    Push(c, c.edx);  // 00447662 push edx
    W32(c.esp + 0x18u, c.eax);  // 00447663 mov [esp+0x18], eax
    CallAt(c, R32(0x922B90u), 0x0044766D);  // 00447667 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 0044766D add eax, 0x64
    W32(c.esp + 0x14u, c.eax);  // 00447670 mov [esp+0x14], eax
    c.eax = R32(0x921CD0u);  // 00447674 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00447679 push eax
    c.ecx = c.esp + 0x4Cu;  // 0044767A lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0044767E push ecx
    CallAt(c, R32(0x922B20u), 0x00447685);  // 0044767F call [0x00922B20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00447685 fild [esp+0x20]
    c.edx = R32(c.eax);  // 00447689 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0044768B mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0044768F mov ecx, [eax+0x04]
    FstpF(c, c.esp + 0x20u);  // 00447692 fstp [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00447696 fild [esp+0x1C]
    W32(c.esp + 0x48u, c.ecx);  // 0044769A mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0044769E mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 004476A1 mov eax, [esp+0x20]
    Push(c, c.eax);  // 004476A5 push eax
    FstpF(c, c.esp + 0x20u);  // 004476A6 fstp [esp+0x20]
    c.ecx = R32(c.esp + 0x20u);  // 004476AA mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 004476AE push ecx
    W32(c.esp + 0x54u, c.edx);  // 004476AF mov [esp+0x54], edx
    c.edx = c.esp + 0x4Cu;  // 004476B3 lea edx, [esp+0x4C]
    Push(c, 0x43800000u);  // 004476B7 push 0x43800000
    Push(c, c.edx);  // 004476BC push edx
    CallAt(c, R32(0x922428u), 0x004476C3);  // 004476BD call [0x00922428]
    c.eax = R32(c.esp + 0x48u);  // 004476C3 mov eax, [esp+0x48]
    c.esp = c.esp + 0x20u;  // 004476C7 add esp, 0x20
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 004476CA mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (c.eax != c.ebx) {  // 004476D4 jz 0x004476DF
        Push(c, c.eax);  // 004476D6 push eax
        CallAt(c, 0x002F5E10, 0x004476DC);  // 004476D7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004476DC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 004476DF mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 004476E3 pop edi
    c.esi = Pop(c);  // 004476E4 pop esi
    W32(c.fs_base, c.ecx);  // 004476E5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004476EC pop ebx
    c.esp = c.esp + 0x4Cu;  // 004476ED add esp, 0x4C
    return Ret(c);  // 004476F0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041D4A0) { decomp::BroLvl_prologue_EndOn_ScrSentient_GetFloat_18_targetname(ctx); }
DECOMP_FUNC(00420850) { decomp::BroLvl_prologue_h4a3b5a6c_PlaySound_tankMove(ctx); }
DECOMP_FUNC(00424680) { decomp::BroLvl_prologue_ScrIface_Jump9E8_ScriptKeyTable_Find_script_origin(ctx); }
DECOMP_FUNC(004269C0) { decomp::BroLvl_prologue_Event1DozerBlade(ctx); }
DECOMP_FUNC(0042D800) { decomp::BroLvl_prologue_Event4TigerLines(ctx); }
DECOMP_FUNC(0042EA10) { decomp::BroLvl_prologue_Wait_GetEntArray_event5_aftermath_fx(ctx); }
DECOMP_FUNC(00435A50) { decomp::BroLvl_prologue_Event4BazookaTeam(ctx); }
DECOMP_FUNC(0043781A) { decomp::BroLvl_prologue_GetOrigin_GetTime(ctx); }
DECOMP_FUNC(00441F90) { decomp::BroLvl_prologue_Event1Jeep1Mount(ctx); }
DECOMP_FUNC(0044295A) { decomp::BroLvl_prologue_ScriptKeyTable_Set_Wait(ctx); }
DECOMP_FUNC(00443DF0) { decomp::BroLvl_prologue_RandomInt_GetVehicleNode_targetname(ctx); }
DECOMP_FUNC(00444D50) { decomp::BroLvl_prologue_EndOn_ScrIface_Alloc_ShermanTank(ctx); }
DECOMP_FUNC(004474AA) { decomp::BroLvl_prologue_GetOrigin_GetTime_script_origin(ctx); }
