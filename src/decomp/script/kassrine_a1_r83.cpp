// script / KASSRINE mission section, agent 1 round 83: kassrine level script functions (one per code shape; the functions of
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

// BroLvl_kasserine_HidingFromTank_WaitTillLoop_5479F9 (005479F9): a piece of BroLvl_kasserine_HidingFromTank (+0xAE9); the texts bldg_exp_a, Building_explo, KASSERINE_HIDING_FROM_TANK; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, CRT_ftol2, Scr_WaitTill, ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x922B20, 0x9228C8, 0x92226C, 0x922414, 0x922890, 0x9221A4, 0x922928, 0x9228A4, 0x92216C, 0x9228D4, 0x922B24, 0x9221DC, 0x922C30, 0x922558, 0x922444, 0x922238, 0x922BA0, 0x922290, 0x922438; a loop
void BroLvl_kasserine_HidingFromTank_WaitTillLoop_5479F9(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    goto loc_005479F9;
loc_005471A0:
    Push(c, c.esi);  // 005471A0 push esi
    CallAt(c, 0x0011DB20, 0x005471A6);  // 005471A1 call 0x0011DB20
    c.edi = c.eax;  // 005471A6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005471A8 add esp, 0x04
    if (c.edi == 0) {  // 005471AD jnz 0x005471B4
        c.edi = 0x922E94u;  // 005471AF mov edi, 0x922E94
    }
    Push(c, 0x4A61E3FBu);  // 005471B4 push 0x4A61E3FB
    c.ecx = c.edi;  // 005471B9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005471C0);  // 005471BB call 0x0011DB70
    if (c.eax == 0) {  // 005471C2 jnz 0x005471E5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005471C4 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0xBCu, uint8_t((c.ecx & 0xFF)));  // 005471CA mov byte ptr [esp+0xBC], cl
        c.edx = R32(c.esp + 0xBCu);  // 005471D1 mov edx, [esp+0xBC]
        Push(c, c.edx);  // 005471D8 push edx
        Push(c, 0x4A61E3FBu);  // 005471D9 push 0x4A61E3FB
        c.ecx = c.edi;  // 005471DE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005471E5);  // 005471E0 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 005471E8 jz 0x00547233
        c.eax = R32(0x921E04u);  // 005471EA mov eax, [0x00921E04]
        c.ecx = R32(c.eax + 0x7F8u);  // 005471EF mov ecx, [eax+0x7F8]
        Push(c, c.ecx);  // 005471F5 push ecx
        c.edx = c.esp + 0x23Cu;  // 005471F6 lea edx, [esp+0x23C]
        Push(c, c.edx);  // 005471FD push edx
        CallAt(c, R32(0x922B20u), 0x00547204);  // 005471FE call [0x00922B20]
        c.ecx = R32(c.eax);  // 00547204 mov ecx, [eax]
        W32(c.esp + 0x198u, c.ecx);  // 00547206 mov [esp+0x198], ecx
        c.edx = R32(c.eax + 0x4u);  // 0054720D mov edx, [eax+0x04]
        c.ecx = c.esp + 0x198u;  // 00547210 lea ecx, [esp+0x198]
        W32(c.esp + 0x19Cu, c.edx);  // 00547217 mov [esp+0x19C], edx
        c.eax = R32(c.eax + 0x8u);  // 0054721E mov eax, [eax+0x08]
        Push(c, c.ecx);  // 00547221 push ecx
        Push(c, c.esi);  // 00547222 push esi
        W32(c.esp + 0x1A8u, c.eax);  // 00547223 mov [esp+0x1A8], eax
        CallAt(c, R32(0x9228C8u), 0x00547230);  // 0054722A call [0x009228C8]
        c.esp = c.esp + 0x10u;  // 00547230 add esp, 0x10
    }
    c.edx = R32(0x921E04u);  // 00547233 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x7F8u);  // 00547239 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0054723F push eax
    c.ecx = c.esp + 0x290u;  // 00547240 lea ecx, [esp+0x290]
    Push(c, c.ecx);  // 00547247 push ecx
    CallAt(c, R32(0x922B20u), 0x0054724E);  // 00547248 call [0x00922B20]
    c.edx = R32(c.eax);  // 0054724E mov edx, [eax]
    W32(c.esp + 0x120u, c.edx);  // 00547250 mov [esp+0x120], edx
    c.ecx = R32(c.eax + 0x4u);  // 00547257 mov ecx, [eax+0x04]
    W32(c.esp + 0x124u, c.ecx);  // 0054725A mov [esp+0x124], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547261 mov edx, [eax+0x08]
    c.eax = c.esp + 0x288u;  // 00547264 lea eax, [esp+0x288]
    Push(c, c.esi);  // 0054726B push esi
    Push(c, c.eax);  // 0054726C push eax
    W32(c.esp + 0x130u, c.edx);  // 0054726D mov [esp+0x130], edx
    CallAt(c, R32(0x922B20u), 0x0054727A);  // 00547274 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0054727A mov ecx, [eax]
    W32(c.esp + 0x17Cu, c.ecx);  // 0054727C mov [esp+0x17C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00547283 mov edx, [eax+0x04]
    W32(c.esp + 0x180u, c.edx);  // 00547286 mov [esp+0x180], edx
    c.eax = R32(c.eax + 0x8u);  // 0054728D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x128u;  // 00547290 lea ecx, [esp+0x128]
    Push(c, c.ecx);  // 00547297 push ecx
    c.edx = c.esp + 0x180u;  // 00547298 lea edx, [esp+0x180]
    Push(c, c.edx);  // 0054729F push edx
    W32(c.esp + 0x18Cu, c.eax);  // 005472A0 mov [esp+0x18C], eax
    CallAt(c, R32(0x92226Cu), 0x005472AD);  // 005472A7 call [0x0092226C]
    CallAt(c, 0x001F0BF4, 0x005472B2);  // 005472AD call 0x001F0BF4
    c.ebx = c.eax;  // 005472B2 mov ebx, eax
    Push(c, c.esi);  // 005472B4 push esi
    W32(c.esp + 0x28u, c.ebx);  // 005472B5 mov [esp+0x28], ebx
    CallAt(c, 0x0011DB20, 0x005472BE);  // 005472B9 call 0x0011DB20
    c.edi = c.eax;  // 005472BE mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 005472C0 add esp, 0x1C
    if (c.edi == 0) {  // 005472C5 jnz 0x005472CC
        c.edi = 0x922E94u;  // 005472C7 mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 005472CC push 0x744FCCC2
    c.ecx = c.edi;  // 005472D1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005472D8);  // 005472D3 call 0x0011DB70
    if (c.eax == 0) {  // 005472DA jnz 0x005472FC
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005472DC mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xACu, uint8_t((c.eax & 0xFF)));  // 005472E1 mov byte ptr [esp+0xAC], al
        c.ecx = R32(c.esp + 0xACu);  // 005472E8 mov ecx, [esp+0xAC]
        Push(c, c.ecx);  // 005472EF push ecx
        Push(c, 0x744FCCC2u);  // 005472F0 push 0x744FCCC2
        c.ecx = c.edi;  // 005472F5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005472FC);  // 005472F7 call 0x0011EA10
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005472FC mov cl, byte ptr [eax]
    c.eax = 0u;  // 005472FE xor eax, eax
    if ((c.ecx & 0xFF) == 0) goto loc_005475BC;  // 00547302 jz 0x005475BC
    c.edx = R32(c.esp + 0xCu);  // 00547308 mov edx, [esp+0x0C]
    SetLow8(c.ebx, 0u);  // 0054730C xor bl, bl
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(0x15F900u)) ? 1u : 0u);  // 00547314 setnle al
    if (c.eax != 0) {  // 00547319 jz 0x00547365
        Push(c, c.esi);  // 0054731B push esi
        CallAt(c, 0x0011DB20, 0x00547321);  // 0054731C call 0x0011DB20
        c.edi = c.eax;  // 00547321 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00547323 add esp, 0x04
        if (c.edi == 0) {  // 00547328 jnz 0x0054732F
            c.edi = 0x922E94u;  // 0054732A mov edi, 0x922E94
        }
        Push(c, 0x744FCCC2u);  // 0054732F push 0x744FCCC2
        c.ecx = c.edi;  // 00547334 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0054733B);  // 00547336 call 0x0011DB70
        if (c.eax == 0) {  // 0054733D jnz 0x00547360
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0054733F mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0xDCu, uint8_t((c.edx & 0xFF)));  // 00547345 mov byte ptr [esp+0xDC], dl
            c.eax = R32(c.esp + 0xDCu);  // 0054734C mov eax, [esp+0xDC]
            Push(c, c.eax);  // 00547353 push eax
            Push(c, 0x744FCCC2u);  // 00547354 push 0x744FCCC2
            c.ecx = c.edi;  // 00547359 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00547360);  // 0054735B call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x0u));  // 00547360 mov byte ptr [eax], 0x00
        SetLow8(c.ebx, 0x1u);  // 00547363 mov bl, 0x01
    }
    c.ecx = R32(c.esp + 0x48u);  // 00547365 mov ecx, [esp+0x48]
    Push(c, c.ecx);  // 00547369 push ecx
    c.edx = c.esp + 0x1DCu;  // 0054736A lea edx, [esp+0x1DC]
    Push(c, c.edx);  // 00547371 push edx
    CallAt(c, R32(0x922B20u), 0x00547378);  // 00547372 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547378 mov ecx, [eax]
    W32(c.esp + 0x1B0u, c.ecx);  // 0054737A mov [esp+0x1B0], ecx
    c.edx = R32(c.eax + 0x4u);  // 00547381 mov edx, [eax+0x04]
    Push(c, c.esi);  // 00547384 push esi
    W32(c.esp + 0x1B8u, c.edx);  // 00547385 mov [esp+0x1B8], edx
    c.eax = R32(c.eax + 0x8u);  // 0054738C mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0054738F push 0x00
    c.ecx = c.esp + 0x1B8u;  // 00547391 lea ecx, [esp+0x1B8]
    Push(c, c.ecx);  // 00547398 push ecx
    c.edx = c.esp + 0x64u;  // 00547399 lea edx, [esp+0x64]
    W32(c.esp + 0x1C4u, c.eax);  // 0054739D mov [esp+0x1C4], eax
    Push(c, c.edx);  // 005473A4 push edx
    c.eax = c.esp + 0x10Cu;  // 005473A5 lea eax, [esp+0x10C]
    Push(c, c.eax);  // 005473AC push eax
    CallAt(c, R32(0x922414u), 0x005473B3);  // 005473AD call [0x00922414]
    LoadSS(c, 0, R32(0x83EB20u));  // 005473B3 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x1Cu;  // 005473BB add esp, 0x1C
    if (!(c.xmm[0].f[0] > F(c.esp + 0xF4u))) {  // 005473C6 jnbe 0x005473CC
        if ((c.ebx & 0xFF) == 0) goto loc_00547442;  // 005473CA jz 0x00547442
    }
    c.ecx = R32(c.esp + 0x28u);  // 005473CC mov ecx, [esp+0x28]
    ua = c.ecx; ub = R32(0x922EC0u);
    Push(c, 0x40A00000u);  // 005473D6 push 0x40A00000
    if (ua != ub) {  // 005473DB jz 0x005473EC
        { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 005473DD fild [esp+0x2C]
        FstpF(c, c.esp + 0x14u);  // 005473E1 fstp [esp+0x14]
        c.edx = R32(c.esp + 0x14u);  // 005473E5 mov edx, [esp+0x14]
        Push(c, c.edx);  // 005473E9 push edx
        goto loc_005473F1;  // 005473EA jmp 0x005473F1
    }
    Push(c, 0x40A00000u);  // 005473EC push 0x40A00000
loc_005473F1:
    Push(c, c.esi);  // 005473F1 push esi
    CallAt(c, R32(0x922890u), 0x005473F8);  // 005473F2 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 005473F8 add esp, 0x0C
    Push(c, c.esi);  // 005473FB push esi
    CallAt(c, 0x0011DB20, 0x00547401);  // 005473FC call 0x0011DB20
    c.edi = c.eax;  // 00547401 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00547403 add esp, 0x04
    if (c.edi == 0) {  // 00547408 jnz 0x0054740F
        c.edi = 0x922E94u;  // 0054740A mov edi, 0x922E94
    }
    Push(c, 0x5597AE36u);  // 0054740F push 0x5597AE36
    c.ecx = c.edi;  // 00547414 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0054741B);  // 00547416 call 0x0011DB70
    if (c.eax == 0) {  // 0054741D jnz 0x0054743F
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0054741F mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xECu, uint8_t((c.eax & 0xFF)));  // 00547424 mov byte ptr [esp+0xEC], al
        c.ecx = R32(c.esp + 0xECu);  // 0054742B mov ecx, [esp+0xEC]
        Push(c, c.ecx);  // 00547432 push ecx
        Push(c, 0x5597AE36u);  // 00547433 push 0x5597AE36
        c.ecx = c.edi;  // 00547438 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0054743F);  // 0054743A call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0054743F mov byte ptr [eax], 0x00
loc_00547442:
    c.ebx = R32(c.esp + 0xCu);  // 00547442 mov ebx, [esp+0x0C]
loc_00547446:
    Push(c, c.esi);  // 00547446 push esi
    CallAt(c, 0x0011DB20, 0x0054744C);  // 00547447 call 0x0011DB20
    c.edi = c.eax;  // 0054744C mov edi, eax
    c.esp = c.esp + 0x4u;  // 0054744E add esp, 0x04
    if (c.edi == 0) {  // 00547453 jnz 0x0054745A
        c.edi = 0x922E94u;  // 00547455 mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 0054745A push 0x744FCCC2
    c.ecx = c.edi;  // 0054745F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00547466);  // 00547461 call 0x0011DB70
    if (c.eax == 0) {  // 00547468 jnz 0x0054748A
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0054746A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCCu, uint8_t((c.eax & 0xFF)));  // 0054746F mov byte ptr [esp+0xCC], al
        c.ecx = R32(c.esp + 0xCCu);  // 00547476 mov ecx, [esp+0xCC]
        Push(c, c.ecx);  // 0054747D push ecx
        Push(c, 0x744FCCC2u);  // 0054747E push 0x744FCCC2
        c.ecx = c.edi;  // 00547483 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0054748A);  // 00547485 call 0x0011EA10
    }
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    c.edx = R32(0x921E04u);  // 0054748D mov edx, [0x00921E04]
    if (ua == ub) goto loc_005479A1;  // 00547493 jz 0x005479A1
    c.eax = R32(c.edx + 0x7F8u);  // 00547499 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0054749F push eax
    c.ecx = c.esp + 0x1B8u;  // 005474A0 lea ecx, [esp+0x1B8]
    Push(c, c.ecx);  // 005474A7 push ecx
    CallAt(c, R32(0x922B20u), 0x005474AE);  // 005474A8 call [0x00922B20]
    c.edx = R32(c.eax);  // 005474AE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005474B0 mov ecx, [eax+0x04]
    W32(c.esp + 0x80u, c.edx);  // 005474B3 mov [esp+0x80], edx
    c.edx = R32(c.eax + 0x8u);  // 005474BA mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x80u));  // 005474BD movss xmm2, dword ptr [esp+0x80]
    W32(c.esp + 0x88u, c.edx);  // 005474C6 mov [esp+0x88], edx
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 005474CD movss xmm0, dword ptr [esp+0x88]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 005474D6 addss xmm0, [0x0083EB3C]
    W32(c.esp + 0x84u, c.ecx);  // 005474DE mov [esp+0x84], ecx
    LoadSS(c, 1, R32(c.esp + 0x84u));  // 005474E5 movss xmm1, dword ptr [esp+0x84]
    W32(c.esp + 0x8Cu, c.xmm[2].u[0]);  // 005474EE movss [esp+0x8C], xmm2
    c.eax = R32(c.esp + 0x8Cu);  // 005474F7 mov eax, [esp+0x8C]
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 005474FE movss [esp+0x90], xmm1
    c.ecx = R32(c.esp + 0x90u);  // 00547507 mov ecx, [esp+0x90]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0054750E movss [esp+0x94], xmm0
    c.edx = R32(c.esp + 0x94u);  // 00547517 mov edx, [esp+0x94]
    Push(c, 0x744FCCC2u);  // 0054751E push 0x744FCCC2
    Push(c, c.esi);  // 00547523 push esi
    W32(c.esp + 0x60u, c.eax);  // 00547524 mov [esp+0x60], eax
    W32(c.esp + 0x64u, c.ecx);  // 00547528 mov [esp+0x64], ecx
    W32(c.esp + 0x68u, c.edx);  // 0054752C mov [esp+0x68], edx
    CallAt(c, R32(0x9221A4u), 0x00547536);  // 00547530 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00547536 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0054753B mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00547541 push ecx
    c.edx = c.esp + 0x204u;  // 00547542 lea edx, [esp+0x204]
    Push(c, c.edx);  // 00547549 push edx
    CallAt(c, R32(0x922B20u), 0x00547550);  // 0054754A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547550 mov ecx, [eax]
    W32(c.esp + 0x154u, c.ecx);  // 00547552 mov [esp+0x154], ecx
    c.edx = R32(c.eax + 0x4u);  // 00547559 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x154u;  // 0054755C lea ecx, [esp+0x154]
    W32(c.esp + 0x158u, c.edx);  // 00547563 mov [esp+0x158], edx
    c.eax = R32(c.eax + 0x8u);  // 0054756A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0054756D push ecx
    Push(c, c.esi);  // 0054756E push esi
    W32(c.esp + 0x164u, c.eax);  // 0054756F mov [esp+0x164], eax
    CallAt(c, R32(0x9228C8u), 0x0054757C);  // 00547576 call [0x009228C8]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0054757C movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x10u);  // 00547584 push 0x10
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 00547586 movss [esp+0x98], xmm0
    CallAt(c, R32(0x922928u), 0x00547595);  // 0054758F call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00547595 add esp, 0x24
    if (c.eax == 0) goto loc_005476DE;  // 0054759A jz 0x005476DE
    c.edx = R32(c.esp + 0x74u);  // 005475A0 mov edx, [esp+0x74]
    W32(c.eax, 0x7F4A70u);  // 005475A4 mov dword ptr [eax], 0x7F4A70
    W32(c.eax + 0x4u, 0x53BA70u);  // 005475AA mov dword ptr [eax+0x04], 0x53BA70
    W32(c.eax + 0x8u, c.esi);  // 005475B1 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.edx);  // 005475B4 mov [eax+0x0C], edx
    goto loc_005476E0;  // 005475B7 jmp 0x005476E0
loc_005475BC:
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0xC5C10u)) ? 1u : 0u);  // 005475C2 setl al
    if (c.eax == 0) goto loc_00547446;  // 005475C7 jz 0x00547446
    Push(c, c.esi);  // 005475CD push esi
    CallAt(c, 0x0011DB20, 0x005475D3);  // 005475CE call 0x0011DB20
    c.edi = c.eax;  // 005475D3 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005475D5 add esp, 0x04
    if (c.edi == 0) {  // 005475DA jnz 0x005475E1
        c.edi = 0x922E94u;  // 005475DC mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 005475E1 push 0x744FCCC2
    c.ecx = c.edi;  // 005475E6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005475ED);  // 005475E8 call 0x0011DB70
    if (c.eax == 0) {  // 005475EF jnz 0x00547612
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005475F1 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0xE0u, uint8_t((c.edx & 0xFF)));  // 005475F7 mov byte ptr [esp+0xE0], dl
        c.eax = R32(c.esp + 0xE0u);  // 005475FE mov eax, [esp+0xE0]
        Push(c, c.eax);  // 00547605 push eax
        Push(c, 0x744FCCC2u);  // 00547606 push 0x744FCCC2
        c.ecx = c.edi;  // 0054760B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00547612);  // 0054760D call 0x0011EA10
    }
    Push(c, c.esi);  // 00547612 push esi
    W8(c.eax, uint8_t(0x1u));  // 00547613 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x0054761B);  // 00547616 call 0x0011DB20
    c.edi = c.eax;  // 0054761B mov edi, eax
    c.esp = c.esp + 0x4u;  // 0054761D add esp, 0x04
    if (c.edi == 0) {  // 00547622 jnz 0x00547629
        c.edi = 0x922E94u;  // 00547624 mov edi, 0x922E94
    }
    Push(c, 0x62B73B4Du);  // 00547629 push 0x62B73B4D
    c.ecx = c.edi;  // 0054762E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00547635);  // 00547630 call 0x0011DB70
    if (c.eax == 0) {  // 00547637 jnz 0x0054765A
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00547639 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0xE8u, uint8_t((c.ecx & 0xFF)));  // 0054763F mov byte ptr [esp+0xE8], cl
        c.edx = R32(c.esp + 0xE8u);  // 00547646 mov edx, [esp+0xE8]
        Push(c, c.edx);  // 0054764D push edx
        Push(c, 0x62B73B4Du);  // 0054764E push 0x62B73B4D
        c.ecx = c.edi;  // 00547653 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0054765A);  // 00547655 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0054765A mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x2ACu);  // 0054765D mov eax, [esp+0x2AC]
    Push(c, 0xEB04625Eu);  // 00547664 push 0xEB04625E
    Push(c, c.eax);  // 00547669 push eax
    CallAt(c, R32(0x9221A4u), 0x00547670);  // 0054766A call [0x009221A4]
    Push(c, c.esi);  // 00547670 push esi
    CallAt(c, R32(0x9228A4u), 0x00547677);  // 00547671 call [0x009228A4]
    CallAt(c, 0x001F0BF4, 0x0054767C);  // 00547677 call 0x001F0BF4
    Push(c, c.esi);  // 0054767C push esi
    W32(c.esp + 0x38u, c.eax);  // 0054767D mov [esp+0x38], eax
    CallAt(c, 0x0011DB20, 0x00547686);  // 00547681 call 0x0011DB20
    c.edi = c.eax;  // 00547686 mov edi, eax
    c.esp = c.esp + 0x10u;  // 00547688 add esp, 0x10
    if (c.edi == 0) {  // 0054768D jnz 0x00547694
        c.edi = 0x922E94u;  // 0054768F mov edi, 0x922E94
    }
    Push(c, 0x5597AE36u);  // 00547694 push 0x5597AE36
    c.ecx = c.edi;  // 00547699 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005476A0);  // 0054769B call 0x0011DB70
    if (c.eax == 0) {  // 005476A2 jnz 0x005476C5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005476A4 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0xF0u, uint8_t((c.ecx & 0xFF)));  // 005476AA mov byte ptr [esp+0xF0], cl
        c.edx = R32(c.esp + 0xF0u);  // 005476B1 mov edx, [esp+0xF0]
        Push(c, c.edx);  // 005476B8 push edx
        Push(c, 0x5597AE36u);  // 005476B9 push 0x5597AE36
        c.ecx = c.edi;  // 005476BE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005476C5);  // 005476C0 call 0x0011EA10
    }
    Push(c, 0x41C80000u);  // 005476C5 push 0x41C80000
    Push(c, 0x0u);  // 005476CA push 0x00
    Push(c, c.esi);  // 005476CC push esi
    W8(c.eax, uint8_t(0x1u));  // 005476CD mov byte ptr [eax], 0x01
    CallAt(c, R32(0x922890u), 0x005476D6);  // 005476D0 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 005476D6 add esp, 0x0C
    goto loc_00547446;  // 005476D9 jmp 0x00547446
loc_005476DE:
    c.eax = 0u;  // 005476DE xor eax, eax
loc_005476E0:
    Push(c, 0x0u);  // 005476E0 push 0x00
    Push(c, c.eax);  // 005476E2 push eax
    Push(c, c.esi);  // 005476E3 push esi
    Push(c, 0x0u);  // 005476E4 push 0x00
    Push(c, 0x0u);  // 005476E6 push 0x00
    Push(c, 0x0u);  // 005476E8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005476F0);  // 005476EA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005476F0 add esp, 0x18
    c.eax = 0x9D0B017Du;  // 005476F3 mov eax, 0x9D0B017D
    Push(c, c.eax);  // 005476F8 push eax
    Push(c, c.ecx);  // 005476F9 push ecx
    c.eax = c.esp;  // 005476FA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005476FC mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00547700 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00547707);  // 00547702 call 0x0011E570
    Push(c, c.esi);  // 00547707 push esi
    CallAt(c, R32(0x9228D4u), 0x0054770E);  // 00547708 call [0x009228D4]
    c.eax = R32(c.esp + 0x54u);  // 0054770E mov eax, [esp+0x54]
    Push(c, c.eax);  // 00547712 push eax
    c.ecx = c.esp + 0x278u;  // 00547713 lea ecx, [esp+0x278]
    Push(c, c.ecx);  // 0054771A push ecx
    CallAt(c, R32(0x922B20u), 0x00547721);  // 0054771B call [0x00922B20]
    c.edx = R32(c.eax);  // 00547721 mov edx, [eax]
    W32(c.esp + 0x1B0u, c.edx);  // 00547723 mov [esp+0x1B0], edx
    c.ecx = R32(c.eax + 0x4u);  // 0054772A mov ecx, [eax+0x04]
    Push(c, c.esi);  // 0054772D push esi
    W32(c.esp + 0x1B8u, c.ecx);  // 0054772E mov [esp+0x1B8], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547735 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00547738 push 0x00
    c.eax = c.esp + 0x1B8u;  // 0054773A lea eax, [esp+0x1B8]
    Push(c, c.eax);  // 00547741 push eax
    c.ecx = c.esp + 0x70u;  // 00547742 lea ecx, [esp+0x70]
    W32(c.esp + 0x1C4u, c.edx);  // 00547746 mov [esp+0x1C4], edx
    Push(c, c.ecx);  // 0054774D push ecx
    c.edx = c.esp + 0x118u;  // 0054774E lea edx, [esp+0x118]
    Push(c, c.edx);  // 00547755 push edx
    CallAt(c, R32(0x922414u), 0x0054775C);  // 00547756 call [0x00922414]
    LoadSS(c, 0, R32(c.esp + 0x11Cu));  // 0054775C movss xmm0, dword ptr [esp+0x11C]
    c.esp = c.esp + 0x28u;  // 00547765 add esp, 0x28
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 0054776F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00547773 jp 0x0054789D
        c.eax = R32(0x921E04u);  // 00547779 mov eax, [0x00921E04]
        c.ecx = R32(c.eax + 0x7F8u);  // 0054777E mov ecx, [eax+0x7F8]
        Push(c, c.ecx);  // 00547784 push ecx
        c.edx = c.esp + 0x20Cu;  // 00547785 lea edx, [esp+0x20C]
        Push(c, c.edx);  // 0054778C push edx
        CallAt(c, R32(0x922B20u), 0x00547793);  // 0054778D call [0x00922B20]
        c.edx = R32(c.eax);  // 00547793 mov edx, [eax]
        c.edi = R32(c.esp + 0x4Cu);  // 00547795 mov edi, [esp+0x4C]
        Push(c, c.ecx);  // 00547799 push ecx
        c.ecx = c.esp;  // 0054779A mov ecx, esp
        W32(c.ecx, c.edx);  // 0054779C mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 0054779E mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 005477A1 mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 005477A4 mov [ecx+0x04], edx
        Push(c, c.edi);  // 005477A7 push edi
        W32(c.ecx + 0x8u, c.eax);  // 005477A8 mov [ecx+0x08], eax
        CallAt(c, R32(0x922B24u), 0x005477B1);  // 005477AB call [0x00922B24]
        c.esp = c.esp + 0x10u;  // 005477B1 add esp, 0x10
        Push(c, 0x803B98u);  // 005477B4 push 0x803B98
        c.ecx = c.esp + 0x50u;  // 005477B9 lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x005477C2);  // 005477BD call 0x0011EB50
        Push(c, 0x0u);  // 005477C2 push 0x00
        Push(c, 0x0u);  // 005477C4 push 0x00
        Push(c, 0x0u);  // 005477C6 push 0x00
        c.ecx = c.esp + 0x58u;  // 005477C8 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 005477CC push ecx
        Push(c, c.edi);  // 005477CD push edi
        W8(c.esp + 0x2B4u, uint8_t(0x4u));  // 005477CE mov byte ptr [esp+0x2B4], 0x04
        CallAt(c, R32(0x9221DCu), 0x005477DC);  // 005477D6 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 005477DC add esp, 0x14
        c.ecx = c.esp + 0x4Cu;  // 005477DF lea ecx, [esp+0x4C]
        W8(c.esp + 0x2A0u, uint8_t(0x2u));  // 005477E3 mov byte ptr [esp+0x2A0], 0x02
        CallAt(c, 0x0011D640, 0x005477F0);  // 005477EB call 0x0011D640
        Push(c, 0x802C68u);  // 005477F0 push 0x802C68
        c.ecx = c.esp + 0x18u;  // 005477F5 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x005477FE);  // 005477F9 call 0x0011EB50
        Push(c, 0x0u);  // 005477FE push 0x00
        Push(c, 0x0u);  // 00547800 push 0x00
        Push(c, 0x0u);  // 00547802 push 0x00
        c.edx = c.esp + 0x20u;  // 00547804 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00547808 push edx
        Push(c, c.edi);  // 00547809 push edi
        W8(c.esp + 0x2B4u, uint8_t(0x5u));  // 0054780A mov byte ptr [esp+0x2B4], 0x05
        CallAt(c, R32(0x9221DCu), 0x00547818);  // 00547812 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00547818 add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 0054781B lea ecx, [esp+0x14]
        W8(c.esp + 0x2A0u, uint8_t(0x2u));  // 0054781F mov byte ptr [esp+0x2A0], 0x02
        CallAt(c, 0x0011D640, 0x0054782C);  // 00547827 call 0x0011D640
        Push(c, 0x3E99999Au);  // 0054782C push 0x3E99999A
        CallAt(c, 0x0011E4F0, 0x00547836);  // 00547831 call 0x0011E4F0
        c.xmm[0] = X86Xmm{};  // 00547836 xorps xmm0, xmm0
        c.eax = R32(0x921E04u);  // 00547839 mov eax, [0x00921E04]
        W32(c.esp + 0x158u, c.xmm[0].u[0]);  // 0054783E movss [esp+0x158], xmm0
        W32(c.esp + 0x15Cu, c.xmm[0].u[0]);  // 00547847 movss [esp+0x15C], xmm0
        W32(c.esp + 0x160u, c.xmm[0].u[0]);  // 00547850 movss [esp+0x160], xmm0
        c.ecx = R32(c.eax + 0x7F8u);  // 00547859 mov ecx, [eax+0x7F8]
        Push(c, c.ecx);  // 0054785F push ecx
        CallAt(c, R32(0x922C30u), 0x00547866);  // 00547860 call [0x00922C30]
        c.edx = R32(0x921E04u);  // 00547866 mov edx, [0x00921E04]
        W32(c.esp + 0x18u, c.eax);  // 0054786C mov [esp+0x18], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00547870 fild [esp+0x18]
        c.eax = R32(c.edx + 0x7F8u);  // 00547874 mov eax, [edx+0x7F8]
        c.ecx = c.esp + 0x15Cu;  // 0054787A lea ecx, [esp+0x15C]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00547881 fmul [0x0083EB24]
        Push(c, c.ecx);  // 00547887 push ecx
        FstpF(c, c.esp + 0x1Cu);  // 00547888 fstp [esp+0x1C]
        c.edx = R32(c.esp + 0x1Cu);  // 0054788C mov edx, [esp+0x1C]
        Push(c, c.edx);  // 00547890 push edx
        Push(c, c.eax);  // 00547891 push eax
        CallAt(c, R32(0x922558u), 0x00547898);  // 00547892 call [0x00922558]
        c.esp = c.esp + 0x14u;  // 00547898 add esp, 0x14
        goto loc_005478A1;  // 0054789B jmp 0x005478A1
    }
    c.edi = R32(c.esp + 0x44u);  // 0054789D mov edi, [esp+0x44]
loc_005478A1:
    c.eax = c.esp + 0x250u;  // 005478A1 lea eax, [esp+0x250]
    Push(c, c.edi);  // 005478A8 push edi
    Push(c, c.eax);  // 005478A9 push eax
    CallAt(c, R32(0x922B20u), 0x005478B0);  // 005478AA call [0x00922B20]
    c.ecx = R32(c.eax);  // 005478B0 mov ecx, [eax]
    W32(c.esp + 0x18Cu, c.ecx);  // 005478B2 mov [esp+0x18C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005478B9 mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 005478BC push 0x450CA000
    c.ecx = c.esp + 0x190u;  // 005478C1 lea ecx, [esp+0x190]
    Push(c, c.ecx);  // 005478C8 push ecx
    W32(c.esp + 0x198u, c.edx);  // 005478C9 mov [esp+0x198], edx
    c.eax = R32(c.eax + 0x8u);  // 005478D0 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 005478D3 push 0x40000000
    Push(c, 0x3EB851ECu);  // 005478D8 push 0x3EB851EC
    W32(c.esp + 0x1A4u, c.eax);  // 005478DD mov [esp+0x1A4], eax
    CallAt(c, R32(0x922444u), 0x005478EA);  // 005478E4 call [0x00922444]
    c.xmm[0] = X86Xmm{};  // 005478EA xorps xmm0, xmm0
    c.esp = c.esp + 0x18u;  // 005478ED add esp, 0x18
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005478F0 movss [esp+0x18], xmm0
    goto loc_00547900;  // 005478F6 jmp 0x00547900
loc_00547900:
    c.edx = R32(c.esp + 0x18u);  // 00547900 mov edx, [esp+0x18]
    LoadSS(c, 0, R32(0x83EAF8u));  // 00547904 movss xmm0, dword ptr [0x0083EAF8]
    W32(c.esp + 0x10u, c.edx);  // 0054790C mov [esp+0x10], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 00547915 jbe 0x0054791E
        c.eax = 0x1u;  // 00547917 mov eax, 0x01
        goto loc_00547920;  // 0054791C jmp 0x00547920
    }
    c.eax = 0u;  // 0054791E xor eax, eax
loc_00547920:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00547920 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0054792B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00547B79;  // 0054792F jnp 0x00547B79
    c.eax = R32(0x921E04u);  // 00547935 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0054793A mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00547940 push ecx
    c.edx = c.esp + 0x224u;  // 00547941 lea edx, [esp+0x224]
    Push(c, c.edx);  // 00547948 push edx
    CallAt(c, R32(0x922B20u), 0x0054794F);  // 00547949 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0054794F mov ecx, [eax]
    W32(c.esp + 0x12Cu, c.ecx);  // 00547951 mov [esp+0x12C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00547958 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x12Cu;  // 0054795B lea ecx, [esp+0x12C]
    W32(c.esp + 0x130u, c.edx);  // 00547962 mov [esp+0x130], edx
    c.eax = R32(c.eax + 0x8u);  // 00547969 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0054796C push ecx
    Push(c, c.esi);  // 0054796D push esi
    W32(c.esp + 0x13Cu, c.eax);  // 0054796E mov [esp+0x13C], eax
    CallAt(c, R32(0x9228C8u), 0x0054797B);  // 00547975 call [0x009228C8]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0054797B movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 00547981 addss xmm0, [0x0083EB24]
    Push(c, 0x3F000000u);  // 00547989 push 0x3F000000
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0054798E movss [esp+0x2C], xmm0
    CallAt(c, 0x0011E4F0, 0x00547999);  // 00547994 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00547999 add esp, 0x14
    goto loc_00547900;  // 0054799C jmp 0x00547900
loc_005479A1:
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x96Cu)));  // 005479A1 mov al, byte ptr [edx+0x96C]
    if ((c.eax & 0xFF) == 0) goto loc_00547B79;  // 005479A9 jz 0x00547B79
    c.eax = 0u;  // 005479AF xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x371590u)) ? 1u : 0u);  // 005479B7 setl al
    if (c.eax == 0) goto loc_00547B79;  // 005479BC jz 0x00547B79
    Push(c, c.esi);  // 005479C2 push esi
    CallAt(c, R32(0x9228D4u), 0x005479C9);  // 005479C3 call [0x009228D4]
    c.xmm[0] = X86Xmm{};  // 005479C9 xorps xmm0, xmm0
    Push(c, 0x40C00000u);  // 005479CC push 0x40C00000
    Push(c, 0x40600000u);  // 005479D1 push 0x40600000
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005479D6 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922238u), 0x005479E2);  // 005479DC call [0x00922238]
    FstpF(c, c.esp + 0x9Cu);  // 005479E2 fstp [esp+0x9C]
    c.eax = R32(c.esp + 0x9Cu);  // 005479E9 mov eax, [esp+0x9C]
    c.esp = c.esp + 0xCu;  // 005479F0 add esp, 0x0C
    W32(c.esp + 0x10u, c.eax);  // 005479F3 mov [esp+0x10], eax
    goto loc_00547A00;  // 005479F7 jmp 0x00547A00
loc_005479F9:
    c.esp = c.esp;  // 005479F9 lea esp, [esp]
loc_00547A00:
    c.ecx = R32(c.esp + 0x18u);  // 00547A00 mov ecx, [esp+0x18]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00547A04 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0xCu, c.ecx);  // 00547A0A mov [esp+0x0C], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0xCu)) {  // 00547A13 jbe 0x00547A1C
        c.eax = 0x1u;  // 00547A15 mov eax, 0x01
        goto loc_00547A1E;  // 00547A1A jmp 0x00547A1E
    }
    c.eax = 0u;  // 00547A1C xor eax, eax
loc_00547A1E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00547A1E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00547A29 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00547B79;  // 00547A2D jnp 0x00547B79
    Push(c, c.esi);  // 00547A33 push esi
    CallAt(c, 0x0011DB20, 0x00547A39);  // 00547A34 call 0x0011DB20
    c.edi = c.eax;  // 00547A39 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00547A3B add esp, 0x04
    if (c.edi == 0) {  // 00547A40 jnz 0x00547A47
        c.edi = 0x922E94u;  // 00547A42 mov edi, 0x922E94
    }
    Push(c, 0x4A61E3FBu);  // 00547A47 push 0x4A61E3FB
    c.ecx = c.edi;  // 00547A4C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00547A53);  // 00547A4E call 0x0011DB70
    if (c.eax == 0) {  // 00547A55 jnz 0x00547A78
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00547A57 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0xE4u, uint8_t((c.edx & 0xFF)));  // 00547A5D mov byte ptr [esp+0xE4], dl
        c.eax = R32(c.esp + 0xE4u);  // 00547A64 mov eax, [esp+0xE4]
        Push(c, c.eax);  // 00547A6B push eax
        Push(c, 0x4A61E3FBu);  // 00547A6C push 0x4A61E3FB
        c.ecx = c.edi;  // 00547A71 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00547A78);  // 00547A73 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00547B79;  // 00547A7B jz 0x00547B79
    c.ecx = R32(0x921E04u);  // 00547A81 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x7F8u);  // 00547A87 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 00547A8D push edx
    c.eax = c.esp + 0x1C4u;  // 00547A8E lea eax, [esp+0x1C4]
    Push(c, c.eax);  // 00547A95 push eax
    CallAt(c, R32(0x922B20u), 0x00547A9C);  // 00547A96 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547A9C mov ecx, [eax]
    W32(c.esp + 0x138u, c.ecx);  // 00547A9E mov [esp+0x138], ecx
    c.edx = R32(c.eax + 0x4u);  // 00547AA5 mov edx, [eax+0x04]
    W32(c.esp + 0x13Cu, c.edx);  // 00547AA8 mov [esp+0x13C], edx
    c.eax = R32(c.eax + 0x8u);  // 00547AAF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1D4u;  // 00547AB2 lea ecx, [esp+0x1D4]
    Push(c, c.esi);  // 00547AB9 push esi
    Push(c, c.ecx);  // 00547ABA push ecx
    W32(c.esp + 0x148u, c.eax);  // 00547ABB mov [esp+0x148], eax
    CallAt(c, R32(0x922B20u), 0x00547AC8);  // 00547AC2 call [0x00922B20]
    c.edx = R32(c.eax);  // 00547AC8 mov edx, [eax]
    W32(c.esp + 0x158u, c.edx);  // 00547ACA mov [esp+0x158], edx
    c.ecx = R32(c.eax + 0x4u);  // 00547AD1 mov ecx, [eax+0x04]
    W32(c.esp + 0x15Cu, c.ecx);  // 00547AD4 mov [esp+0x15C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547ADB mov edx, [eax+0x08]
    c.eax = c.esp + 0x140u;  // 00547ADE lea eax, [esp+0x140]
    Push(c, c.eax);  // 00547AE5 push eax
    c.ecx = c.esp + 0x15Cu;  // 00547AE6 lea ecx, [esp+0x15C]
    Push(c, c.ecx);  // 00547AED push ecx
    W32(c.esp + 0x168u, c.edx);  // 00547AEE mov [esp+0x168], edx
    CallAt(c, R32(0x92226Cu), 0x00547AFB);  // 00547AF5 call [0x0092226C]
    x87_push(c, double(F(0x803D70u)));  // 00547AFB fld [0x00803D70]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00547B01 fxch st1
    c.esp = c.esp + 0x18u;  // 00547B03 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00547B06 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00547B08 fstp st0
    if (!(da > db)) goto loc_00547B79;  // 00547B0A jbe 0x00547B79
    c.edx = R32(0x921E04u);  // 00547B0C mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x7F8u);  // 00547B12 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00547B18 push eax
    c.ecx = c.esp + 0x1E8u;  // 00547B19 lea ecx, [esp+0x1E8]
    Push(c, c.ecx);  // 00547B20 push ecx
    CallAt(c, R32(0x922B20u), 0x00547B27);  // 00547B21 call [0x00922B20]
    c.edx = R32(c.eax);  // 00547B27 mov edx, [eax]
    W32(c.esp + 0x168u, c.edx);  // 00547B29 mov [esp+0x168], edx
    c.ecx = R32(c.eax + 0x4u);  // 00547B30 mov ecx, [eax+0x04]
    W32(c.esp + 0x16Cu, c.ecx);  // 00547B33 mov [esp+0x16C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547B3A mov edx, [eax+0x08]
    c.eax = c.esp + 0x168u;  // 00547B3D lea eax, [esp+0x168]
    Push(c, c.eax);  // 00547B44 push eax
    Push(c, c.esi);  // 00547B45 push esi
    W32(c.esp + 0x178u, c.edx);  // 00547B46 mov [esp+0x178], edx
    CallAt(c, R32(0x9228C8u), 0x00547B53);  // 00547B4D call [0x009228C8]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00547B53 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 00547B59 addss xmm0, [0x0083EB24]
    Push(c, 0x3F000000u);  // 00547B61 push 0x3F000000
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00547B66 movss [esp+0x2C], xmm0
    CallAt(c, 0x0011E4F0, 0x00547B71);  // 00547B6C call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00547B71 add esp, 0x14
    goto loc_00547A00;  // 00547B74 jmp 0x00547A00
loc_00547B79:
    c.eax = 0u;  // 00547B79 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x1DE840u)) ? 1u : 0u);  // 00547B81 setl al
    if (c.eax == 0) goto loc_00547E70;  // 00547B86 jz 0x00547E70
    c.ecx = c.esp + 0x1FCu;  // 00547B8C lea ecx, [esp+0x1FC]
    Push(c, c.esi);  // 00547B93 push esi
    Push(c, c.ecx);  // 00547B94 push ecx
    CallAt(c, R32(0x922BA0u), 0x00547B9B);  // 00547B95 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00547B9B mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00547B9D movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x180u, c.edx);  // 00547BA5 mov [esp+0x180], edx
    c.ecx = R32(c.eax + 0x4u);  // 00547BAC mov ecx, [eax+0x04]
    W32(c.esp + 0x184u, c.ecx);  // 00547BAF mov [esp+0x184], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547BB6 mov edx, [eax+0x08]
    c.eax = c.esp + 0x180u;  // 00547BB9 lea eax, [esp+0x180]
    Push(c, c.eax);  // 00547BC0 push eax
    c.ecx = c.esp + 0x74u;  // 00547BC1 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 00547BC5 push ecx
    W32(c.esp + 0x190u, c.edx);  // 00547BC6 mov [esp+0x190], edx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00547BCD movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00547BD3 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00547BD9 movss [esp+0x80], xmm0
    CallAt(c, R32(0x922290u), 0x00547BE8);  // 00547BE2 call [0x00922290]
    c.edx = R32(c.esp + 0x78u);  // 00547BE8 mov edx, [esp+0x78]
    c.eax = R32(c.esp + 0x7Cu);  // 00547BEC mov eax, [esp+0x7C]
    c.ecx = R32(c.esp + 0x80u);  // 00547BF0 mov ecx, [esp+0x80]
    W32(c.esp + 0x3Cu, c.edx);  // 00547BF7 mov [esp+0x3C], edx
    c.edx = c.esp + 0x224u;  // 00547BFB lea edx, [esp+0x224]
    Push(c, c.esi);  // 00547C02 push esi
    Push(c, c.edx);  // 00547C03 push edx
    W32(c.esp + 0x48u, c.eax);  // 00547C04 mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.ecx);  // 00547C08 mov [esp+0x4C], ecx
    CallAt(c, R32(0x922B20u), 0x00547C12);  // 00547C0C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547C12 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00547C14 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00547C17 mov eax, [eax+0x08]
    W32(c.esp + 0xC8u, c.ecx);  // 00547C1A mov [esp+0xC8], ecx
    c.ecx = R32(0x921E04u);  // 00547C21 mov ecx, [0x00921E04]
    W32(c.esp + 0xCCu, c.edx);  // 00547C27 mov [esp+0xCC], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 00547C2E mov edx, [ecx+0x7F8]
    W32(c.esp + 0xD0u, c.eax);  // 00547C34 mov [esp+0xD0], eax
    Push(c, c.edx);  // 00547C3B push edx
    c.eax = c.esp + 0x248u;  // 00547C3C lea eax, [esp+0x248]
    Push(c, c.eax);  // 00547C43 push eax
    CallAt(c, R32(0x922B20u), 0x00547C4A);  // 00547C44 call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 00547C4A mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 00547C4D mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 00547C4F mov eax, [eax+0x08]
    LoadSS(c, 3, R32(c.esp + 0x50u));  // 00547C52 movss xmm3, dword ptr [esp+0x50]
    W32(c.esp + 0xC4u, c.edx);  // 00547C58 mov [esp+0xC4], edx
    LoadSS(c, 2, R32(c.esp + 0xC4u));  // 00547C5F movss xmm2, dword ptr [esp+0xC4]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0xD4u);  // 00547C68 subss xmm2, [esp+0xD4]
    W32(c.esp + 0xC0u, c.ecx);  // 00547C71 mov [esp+0xC0], ecx
    LoadSS(c, 0, R32(c.esp + 0xC0u));  // 00547C78 movss xmm0, dword ptr [esp+0xC0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xD0u);  // 00547C81 subss xmm0, [esp+0xD0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4Cu));  // 00547C8A mulss xmm0, [esp+0x4C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00547C90 mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 00547C94 movss xmm2, dword ptr [esp+0x54]
    W32(c.esp + 0xC8u, c.eax);  // 00547C9A mov [esp+0xC8], eax
    LoadSS(c, 1, R32(c.esp + 0xC8u));  // 00547CA1 movss xmm1, dword ptr [esp+0xC8]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xD8u);  // 00547CAA subss xmm1, [esp+0xD8]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00547CB3 mulss xmm2, xmm1
    c.xmm[1] = X86Xmm{};  // 00547CB7 xorps xmm1, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00547CBA addss xmm0, xmm3
    c.esp = c.esp + 0x20u;  // 00547CBE add esp, 0x20
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00547CC1 addss xmm0, xmm2
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00547CC8 jbe 0x00547CD1
        c.eax = 0x1u;  // 00547CCA mov eax, 0x01
        goto loc_00547CD3;  // 00547CCF jmp 0x00547CD3
    }
    c.eax = 0u;  // 00547CD1 xor eax, eax
loc_00547CD3:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00547CD3 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00547CDA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00547E70;  // 00547CDE jnp 0x00547E70
    Push(c, 0x40000000u);  // 00547CE4 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00547CEE);  // 00547CE9 call 0x0011E4F0
    c.ecx = c.esp + 0x248u;  // 00547CEE lea ecx, [esp+0x248]
    Push(c, c.esi);  // 00547CF5 push esi
    Push(c, c.ecx);  // 00547CF6 push ecx
    CallAt(c, R32(0x922BA0u), 0x00547CFD);  // 00547CF7 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00547CFD mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00547CFF movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0xA0u, c.edx);  // 00547D07 mov [esp+0xA0], edx
    c.ecx = R32(c.eax + 0x4u);  // 00547D0E mov ecx, [eax+0x04]
    W32(c.esp + 0xA4u, c.ecx);  // 00547D11 mov [esp+0xA4], ecx
    c.edx = R32(c.eax + 0x8u);  // 00547D18 mov edx, [eax+0x08]
    c.eax = c.esp + 0xA0u;  // 00547D1B lea eax, [esp+0xA0]
    Push(c, c.eax);  // 00547D22 push eax
    c.ecx = c.esp + 0x6Cu;  // 00547D23 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00547D27 push ecx
    W32(c.esp + 0xB0u, c.edx);  // 00547D28 mov [esp+0xB0], edx
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00547D2F movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00547D35 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00547D3B movss [esp+0x78], xmm0
    CallAt(c, R32(0x922290u), 0x00547D47);  // 00547D41 call [0x00922290]
    c.edx = R32(c.esp + 0x70u);  // 00547D47 mov edx, [esp+0x70]
    c.eax = R32(c.esp + 0x74u);  // 00547D4B mov eax, [esp+0x74]
    c.ecx = R32(c.esp + 0x78u);  // 00547D4F mov ecx, [esp+0x78]
    W32(c.esp + 0x40u, c.edx);  // 00547D53 mov [esp+0x40], edx
    c.edx = c.esp + 0x270u;  // 00547D57 lea edx, [esp+0x270]
    Push(c, c.esi);  // 00547D5E push esi
    Push(c, c.edx);  // 00547D5F push edx
    W32(c.esp + 0x4Cu, c.eax);  // 00547D60 mov [esp+0x4C], eax
    W32(c.esp + 0x50u, c.ecx);  // 00547D64 mov [esp+0x50], ecx
    CallAt(c, R32(0x922B20u), 0x00547D6E);  // 00547D68 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547D6E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00547D70 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00547D73 mov eax, [eax+0x08]
    W32(c.esp + 0xECu, c.ecx);  // 00547D76 mov [esp+0xEC], ecx
    c.ecx = R32(0x921E04u);  // 00547D7D mov ecx, [0x00921E04]
    W32(c.esp + 0xF0u, c.edx);  // 00547D83 mov [esp+0xF0], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 00547D8A mov edx, [ecx+0x7F8]
    W32(c.esp + 0xF4u, c.eax);  // 00547D90 mov [esp+0xF4], eax
    Push(c, c.edx);  // 00547D97 push edx
    c.eax = c.esp + 0x294u;  // 00547D98 lea eax, [esp+0x294]
    Push(c, c.eax);  // 00547D9F push eax
    CallAt(c, R32(0x922B20u), 0x00547DA6);  // 00547DA0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00547DA6 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00547DA8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00547DAB mov eax, [eax+0x08]
    W32(c.esp + 0xE4u, c.ecx);  // 00547DAE mov [esp+0xE4], ecx
    LoadSS(c, 2, R32(c.esp + 0xE4u));  // 00547DB5 movss xmm2, dword ptr [esp+0xE4]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0xF4u);  // 00547DBE subss xmm2, [esp+0xF4]
    W32(c.esp + 0xECu, c.eax);  // 00547DC7 mov [esp+0xEC], eax
    LoadSS(c, 0, R32(c.esp + 0xECu));  // 00547DCE movss xmm0, dword ptr [esp+0xEC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xFCu);  // 00547DD7 subss xmm0, [esp+0xFC]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00547DE0 movss [esp+0x64], xmm0
    c.eax = R32(c.esp + 0x64u);  // 00547DE6 mov eax, [esp+0x64]
    W32(c.esp + 0xE8u, c.edx);  // 00547DEA mov [esp+0xE8], edx
    LoadSS(c, 1, R32(c.esp + 0xE8u));  // 00547DF1 movss xmm1, dword ptr [esp+0xE8]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xF8u);  // 00547DFA subss xmm1, [esp+0xF8]
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 00547E03 movss [esp+0x60], xmm1
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 00547E09 movss xmm1, dword ptr [esp+0x58]
    c.edx = R32(c.esp + 0x60u);  // 00547E0F mov edx, [esp+0x60]
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 00547E13 movss [esp+0x5C], xmm2
    c.ecx = R32(c.esp + 0x5Cu);  // 00547E19 mov ecx, [esp+0x5C]
    W32(c.esp + 0x40u, c.ecx);  // 00547E1D mov [esp+0x40], ecx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00547E21 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x50u));  // 00547E27 mulss xmm0, [esp+0x50]
    W32(c.esp + 0x48u, c.eax);  // 00547E2D mov [esp+0x48], eax
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x48u));  // 00547E31 mulss xmm1, [esp+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00547E37 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 00547E3B movss xmm1, dword ptr [esp+0x54]
    W32(c.esp + 0x44u, c.edx);  // 00547E41 mov [esp+0x44], edx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x44u));  // 00547E45 mulss xmm1, [esp+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00547E4B addss xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 00547E4F xorps xmm1, xmm1
    c.esp = c.esp + 0x24u;  // 00547E52 add esp, 0x24
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00547E58 jbe 0x00547E61
        c.eax = 0x1u;  // 00547E5A mov eax, 0x01
        goto loc_00547E63;  // 00547E5F jmp 0x00547E63
    }
    c.eax = 0u;  // 00547E61 xor eax, eax
loc_00547E63:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00547E63 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00547E6A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00547E82;  // 00547E6E jp 0x00547E82
loc_00547E70:
    Push(c, 0x3DCCCCCDu);  // 00547E70 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00547E7A);  // 00547E75 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00547E7A add esp, 0x04
    goto loc_005471A0;  // 00547E7D jmp 0x005471A0
loc_00547E82:
    Push(c, 0x803D54u);  // 00547E82 push 0x803D54
    c.ecx = c.esp + 0x18u;  // 00547E87 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00547E90);  // 00547E8B call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00547E90 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00547E94 push ecx
    W8(c.esp + 0x2A4u, uint8_t(0x6u));  // 00547E95 mov byte ptr [esp+0x2A4], 0x06
    CallAt(c, R32(0x922438u), 0x00547EA3);  // 00547E9D call [0x00922438]
    c.esp = c.esp + 0x4u;  // 00547EA3 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 00547EA6 lea ecx, [esp+0x14]
    W8(c.esp + 0x2A0u, uint8_t(0x2u));  // 00547EAA mov byte ptr [esp+0x2A0], 0x02
    CallAt(c, 0x0011D640, 0x00547EB7);  // 00547EB2 call 0x0011D640
    c.ecx = c.esp + 0x114u;  // 00547EB7 lea ecx, [esp+0x114]
    W32(c.esp + 0x2A0u, 0xFFFFFFFFu);  // 00547EBE mov dword ptr [esp+0x2A0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00547ECE);  // 00547EC9 call 0x0011D640
    c.ecx = R32(c.esp + 0x298u);  // 00547ECE mov ecx, [esp+0x298]
    c.edi = Pop(c);  // 00547ED5 pop edi
    c.esi = Pop(c);  // 00547ED6 pop esi
    W32(c.fs_base, c.ecx);  // 00547ED7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00547EDE pop ebx
    c.esp = c.esp + 0x298u;  // 00547EDF add esp, 0x298
    return Ret(c);  // 00547EE5 ret
}

// BroLvl_kasserine_WaitNotifyLoop_548740 (00548740): a piece of FUN_00548590 (+0x1B0); the texts pvt_kelly, finished spawning, pvt_bloomfield, ev03_create_buddies, sgt_hawkins, pvt_denley_for_ev03, ev03_medic, ev03_wounded_at_start, wounded_soldier, ev03_medic_and_wounded_node, ev03_medic_hes_dead_jim, kass_woundedA_short; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_Wait, Scr_WaitTill, BroLvl_kasserine_SpawnDroneModel, ScriptString_Copy, DynArray_Resize, Scr_HashName, Scr_StartThread_ent_arrent_hash_vec_vec_b_str_KASSRINE, Scr_Free; the script interface's 0x922214, 0x9221C4, 0x922520, 0x92255C, 0x922CAC, 0x922CA4, 0x922D24, 0x9221A4, 0x922B20, 0x9224A8, 0x922540, 0x92254C, 0x922B90, 0x922928, 0x92216C, 0x922C44, 0x922BA0; a loop; an SEH frame
void BroLvl_kasserine_WaitNotifyLoop_548740(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 00548740 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00548746 push 0xFFFFFFFF
    Push(c, 0x34AC17u);  // 00548748 push 0x34AC17
    Push(c, c.eax);  // 0054874D push eax
    c.eax = R32(0x921E04u);  // 0054874E mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 00548753 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x88Cu);  // 0054875A mov ecx, [eax+0x88C]
    c.esp = c.esp - 0x5Cu;  // 00548760 sub esp, 0x5C
    Push(c, c.ebx);  // 00548763 push ebx
    c.eax = c.eax + 0x88Cu;  // 00548764 add eax, 0x88C
    Push(c, c.ebp);  // 00548769 push ebp
    c.ebx = 0u;  // 0054876A xor ebx, ebx
    ua = c.ecx; ub = c.ebx;
    Push(c, c.esi);  // 0054876E push esi
    Push(c, c.edi);  // 0054876F push edi
    if (ua == ub) goto loc_0054877F;  // 00548770 jz 0x0054877F
loc_00548772:
    c.ecx = R32(c.eax);  // 00548772 mov ecx, [eax]
    if (c.ecx != c.ebx) {  // 00548776 jz 0x0054877B
        c.ecx = c.ecx - 1u;  // 00548778 dec ecx
        W32(c.eax, c.ecx);  // 00548779 mov [eax], ecx
    }
    if (R32(c.eax) != c.ebx) goto loc_00548772;  // 0054877D jnz 0x00548772
loc_0054877F:
    c.eax = R32(0x921E04u);  // 0054877F mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x848u);  // 00548784 mov ecx, [eax+0x848]
    Push(c, c.ecx);  // 0054878A push ecx
    CallAt(c, R32(0x922214u), 0x00548791);  // 0054878B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00548791 add esp, 0x04
    c.edi = c.edi | 0xFFFFFFFFu;  // 00548794 or edi, 0xFFFFFFFF
    if (c.eax == 0) {  // 00548799 jnz 0x00548828
        Push(c, 0x803768u);  // 0054879F push 0x803768
        c.ecx = c.esp + 0x18u;  // 005487A4 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x005487AD);  // 005487A8 call 0x0011EB50
        Push(c, c.ebx);  // 005487AD push ebx
        Push(c, c.ebx);  // 005487AE push ebx
        Push(c, c.ebx);  // 005487AF push ebx
        c.edx = c.esp + 0x20u;  // 005487B0 lea edx, [esp+0x20]
        Push(c, 0xD786B4Cu);  // 005487B4 push 0xD786B4C
        Push(c, c.edx);  // 005487B9 push edx
        W32(c.esp + 0x88u, c.ebx);  // 005487BA mov [esp+0x88], ebx
        CallAt(c, R32(0x9221C4u), 0x005487C7);  // 005487C1 call [0x009221C4]
        c.ecx = R32(0x921E04u);  // 005487C7 mov ecx, [0x00921E04]
        W32(c.ecx + 0x848u, c.eax);  // 005487CD mov [ecx+0x848], eax
        c.esp = c.esp + 0x14u;  // 005487D3 add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 005487D6 lea ecx, [esp+0x14]
        W32(c.esp + 0x74u, c.edi);  // 005487DA mov [esp+0x74], edi
        CallAt(c, 0x0011D640, 0x005487E3);  // 005487DE call 0x0011D640
        c.edx = R32(0x921E04u);  // 005487E3 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x848u);  // 005487E9 mov eax, [edx+0x848]
        Push(c, c.ebx);  // 005487EF push ebx
        Push(c, c.eax);  // 005487F0 push eax
        CallAt(c, R32(0x922520u), 0x005487F7);  // 005487F1 call [0x00922520]
        c.ecx = R32(0x921E04u);  // 005487F7 mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 005487FD add esp, 0x08
        W32(c.ecx + 0x848u, c.eax);  // 00548800 mov [ecx+0x848], eax
        c.edx = R32(0x921E04u);  // 00548806 mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 0054880C push 0x7F6000
        Push(c, c.ecx);  // 00548811 push ecx
        c.ecx = R32(c.edx + 0x848u);  // 00548812 mov ecx, [edx+0x848]
        c.eax = c.esp;  // 00548818 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0054881A mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 0054881E mov [eax], ecx
        CallAt(c, 0x0011E750, 0x00548825);  // 00548820 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00548825 add esp, 0x08
    }
    c.edx = R32(0x921E04u);  // 00548828 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 0054882E mov eax, [edx+0x860]
    Push(c, c.eax);  // 00548834 push eax
    CallAt(c, R32(0x922214u), 0x0054883B);  // 00548835 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0054883B add esp, 0x04
    if (c.eax == 0) {  // 00548840 jnz 0x005488D2
        Push(c, 0x802BD0u);  // 00548846 push 0x802BD0
        c.ecx = c.esp + 0x18u;  // 0054884B lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x00548854);  // 0054884F call 0x0011EB50
        Push(c, c.ebx);  // 00548854 push ebx
        Push(c, c.ebx);  // 00548855 push ebx
        Push(c, c.ebx);  // 00548856 push ebx
        c.ecx = c.esp + 0x20u;  // 00548857 lea ecx, [esp+0x20]
        Push(c, 0xD786B4Cu);  // 0054885B push 0xD786B4C
        Push(c, c.ecx);  // 00548860 push ecx
        W32(c.esp + 0x88u, 0x1u);  // 00548861 mov dword ptr [esp+0x88], 0x01
        CallAt(c, R32(0x9221C4u), 0x00548872);  // 0054886C call [0x009221C4]
        c.edx = R32(0x921E04u);  // 00548872 mov edx, [0x00921E04]
        c.esp = c.esp + 0x14u;  // 00548878 add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 0054887B lea ecx, [esp+0x14]
        W32(c.edx + 0x860u, c.eax);  // 0054887F mov [edx+0x860], eax
        W32(c.esp + 0x74u, c.edi);  // 00548885 mov [esp+0x74], edi
        CallAt(c, 0x0011D640, 0x0054888E);  // 00548889 call 0x0011D640
        c.eax = R32(0x921E04u);  // 0054888E mov eax, [0x00921E04]
        c.eax = R32(c.eax + 0x860u);  // 00548893 mov eax, [eax+0x860]
        Push(c, c.ebx);  // 00548899 push ebx
        Push(c, c.eax);  // 0054889A push eax
        CallAt(c, R32(0x922520u), 0x005488A1);  // 0054889B call [0x00922520]
        c.ecx = R32(0x921E04u);  // 005488A1 mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 005488A7 add esp, 0x08
        W32(c.ecx + 0x860u, c.eax);  // 005488AA mov [ecx+0x860], eax
        c.edx = R32(0x921E04u);  // 005488B0 mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 005488B6 push 0x7F6000
        Push(c, c.ecx);  // 005488BB push ecx
        c.ecx = R32(c.edx + 0x860u);  // 005488BC mov ecx, [edx+0x860]
        c.eax = c.esp;  // 005488C2 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 005488C4 mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 005488C8 mov [eax], ecx
        CallAt(c, 0x0011E750, 0x005488CF);  // 005488CA call 0x0011E750
        c.esp = c.esp + 0x8u;  // 005488CF add esp, 0x08
    }
    c.edx = R32(0x921E04u);  // 005488D2 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 005488D8 mov eax, [edx+0x848]
    Push(c, c.ebx);  // 005488DE push ebx
    Push(c, c.eax);  // 005488DF push eax
    CallAt(c, R32(0x92255Cu), 0x005488E6);  // 005488E0 call [0x0092255C]
    c.eax = R32(0x921E04u);  // 005488E6 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x860u);  // 005488EB mov eax, [eax+0x860]
    Push(c, c.ebx);  // 005488F1 push ebx
    Push(c, c.eax);  // 005488F2 push eax
    CallAt(c, R32(0x92255Cu), 0x005488F9);  // 005488F3 call [0x0092255C]
    c.ecx = R32(0x921E04u);  // 005488F9 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x848u);  // 005488FF mov edx, [ecx+0x848]
    Push(c, 0x2u);  // 00548905 push 0x02
    Push(c, c.edx);  // 00548907 push edx
    CallAt(c, R32(0x922CACu), 0x0054890E);  // 00548908 call [0x00922CAC]
    c.eax = R32(0x921E04u);  // 0054890E mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x848u);  // 00548913 mov ecx, [eax+0x848]
    Push(c, 0x2u);  // 00548919 push 0x02
    Push(c, c.ecx);  // 0054891B push ecx
    CallAt(c, R32(0x922CA4u), 0x00548922);  // 0054891C call [0x00922CA4]
    c.edx = R32(0x921E04u);  // 00548922 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 00548928 mov eax, [edx+0x860]
    Push(c, 0x1u);  // 0054892E push 0x01
    Push(c, c.eax);  // 00548930 push eax
    CallAt(c, R32(0x922CACu), 0x00548937);  // 00548931 call [0x00922CAC]
    c.ecx = R32(0x921E04u);  // 00548937 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 0054893D mov edx, [ecx+0x860]
    Push(c, 0x1u);  // 00548943 push 0x01
    Push(c, c.edx);  // 00548945 push edx
    CallAt(c, R32(0x922CA4u), 0x0054894C);  // 00548946 call [0x00922CA4]
    c.eax = R32(0x921E04u);  // 0054894C mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x860u);  // 00548951 mov ecx, [eax+0x860]
    Push(c, c.ebx);  // 00548957 push ebx
    Push(c, c.ecx);  // 00548958 push ecx
    CallAt(c, R32(0x922D24u), 0x0054895F);  // 00548959 call [0x00922D24]
    c.edx = R32(0x921E04u);  // 0054895F mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 00548965 mov eax, [edx+0x848]
    Push(c, c.ebx);  // 0054896B push ebx
    Push(c, c.eax);  // 0054896C push eax
    CallAt(c, R32(0x922D24u), 0x00548973);  // 0054896D call [0x00922D24]
    c.eax = R32(0x921E04u);  // 00548973 mov eax, [0x00921E04]
    c.esp = c.esp + 0x40u;  // 00548978 add esp, 0x40
    if (c.eax != c.ebx) {  // 0054897D jz 0x00548984
        c.eax = c.eax + 0x4u;  // 0054897F add eax, 0x04
        goto loc_00548986;  // 00548982 jmp 0x00548986
    }
    c.eax = 0u;  // 00548984 xor eax, eax
loc_00548986:
    c.eax = R32(c.eax);  // 00548986 mov eax, [eax]
    Push(c, 0x5BD86D7Cu);  // 00548988 push 0x5BD86D7C
    Push(c, c.eax);  // 0054898D push eax
    CallAt(c, R32(0x9221A4u), 0x00548994);  // 0054898E call [0x009221A4]
    c.esi = R32(0x921E04u);  // 00548994 mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x87Cu);  // 0054899A mov eax, [esi+0x87C]
    c.ecx = 0u;  // 005489A0 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 005489A2 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2u)) ? 1u : 0u);  // 005489A8 setl cl
    c.eax = c.ecx;  // 005489AB mov eax, ecx
    if (c.eax == c.ebx) goto loc_00548A65;  // 005489AF jz 0x00548A65
    c.esi = R32(c.esi + 0x89Cu);  // 005489B5 mov esi, [esi+0x89C]
    c.eax = 0u;  // 005489BB xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x3u)) ? 1u : 0u);  // 005489C0 setl al
    if (c.eax == c.ebx) goto loc_00548A65;  // 005489C5 jz 0x00548A65
    goto loc_005489D0;  // 005489CB jmp 0x005489D0
loc_005489D0:
    c.edx = R32(0x921E18u);  // 005489D0 mov edx, [0x00921E18]
    Push(c, c.edx);  // 005489D6 push edx
    c.eax = c.esp + 0x40u;  // 005489D7 lea eax, [esp+0x40]
    Push(c, c.eax);  // 005489DB push eax
    CallAt(c, R32(0x922B20u), 0x005489E2);  // 005489DC call [0x00922B20]
    c.ecx = R32(c.eax);  // 005489E2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005489E4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005489E7 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x803E4Cu));  // 005489EA movss xmm0, dword ptr [0x00803E4C]
    c.esp = c.esp + 0x8u;  // 005489F2 add esp, 0x08
    W32(c.esp + 0x24u, c.ecx);  // 005489F5 mov [esp+0x24], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x24u);
    W32(c.esp + 0x28u, c.edx);  // 005489FE mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 00548A02 mov [esp+0x2C], eax
    if (fa > fb) goto loc_00548A4F;  // 00548A06 jnbe 0x00548A4F
    c.ecx = R32(0x921E18u);  // 00548A08 mov ecx, [0x00921E18]
    Push(c, c.ecx);  // 00548A0E push ecx
    c.edx = c.esp + 0x4Cu;  // 00548A0F lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00548A13 push edx
    CallAt(c, R32(0x922B20u), 0x00548A1A);  // 00548A14 call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 00548A1A mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 00548A1D mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 00548A1F mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x803E48u));  // 00548A22 movss xmm0, dword ptr [0x00803E48]
    c.esp = c.esp + 0x8u;  // 00548A2A add esp, 0x08
    W32(c.esp + 0x34u, c.edx);  // 00548A2D mov [esp+0x34], edx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x34u);
    W32(c.esp + 0x30u, c.ecx);  // 00548A36 mov [esp+0x30], ecx
    W32(c.esp + 0x38u, c.eax);  // 00548A3A mov [esp+0x38], eax
    if (fa > fb) goto loc_00548A4F;  // 00548A3E jnbe 0x00548A4F
    Push(c, 0x3E800000u);  // 00548A40 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00548A4A);  // 00548A45 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00548A4A add esp, 0x04
    goto loc_005489D0;  // 00548A4D jmp 0x005489D0
loc_00548A4F:
    c.ecx = R32(0x921E04u);  // 00548A4F mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x900u);  // 00548A55 mov eax, [ecx+0x900]
    Push(c, c.eax);  // 00548A5B push eax
    CallAt(c, R32(0x9224A8u), 0x00548A62);  // 00548A5C call [0x009224A8]
    c.esp = c.esp + 0x4u;  // 00548A62 add esp, 0x04
loc_00548A65:
    Push(c, 0x803E34u);  // 00548A65 push 0x803E34
    c.ecx = c.esp + 0x18u;  // 00548A6A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548A73);  // 00548A6E call 0x0011EB50
    Push(c, c.ebx);  // 00548A73 push ebx
    Push(c, c.ebx);  // 00548A74 push ebx
    Push(c, c.ebx);  // 00548A75 push ebx
    c.edx = c.esp + 0x20u;  // 00548A76 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00548A7A push 0xD786B4C
    Push(c, c.edx);  // 00548A7F push edx
    W32(c.esp + 0x88u, 0x2u);  // 00548A80 mov dword ptr [esp+0x88], 0x02
    CallAt(c, R32(0x9221C4u), 0x00548A91);  // 00548A8B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00548A91 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00548A94 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00548A98 mov esi, eax
    W32(c.esp + 0x74u, c.edi);  // 00548A9A mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00548AA3);  // 00548A9E call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00548AA3 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00548AA8 push eax
    Push(c, c.ecx);  // 00548AA9 push ecx
    c.eax = c.esp;  // 00548AAA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00548AAC mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00548AB0 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00548AB7);  // 00548AB2 call 0x0011E570
    c.eax = R32(0x921E04u);  // 00548AB7 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8D8u);  // 00548ABC mov eax, [eax+0x8D8]
    Push(c, c.eax);  // 00548AC2 push eax
    CallAt(c, R32(0x922540u), 0x00548AC9);  // 00548AC3 call [0x00922540]
    c.ecx = R32(0x921E04u);  // 00548AC9 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x990u);  // 00548ACF mov eax, [ecx+0x990]
    Push(c, c.eax);  // 00548AD5 push eax
    CallAt(c, R32(0x922540u), 0x00548ADC);  // 00548AD6 call [0x00922540]
    c.edx = R32(0x921E04u);  // 00548ADC mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8E0u);  // 00548AE2 mov eax, [edx+0x8E0]
    Push(c, c.eax);  // 00548AE8 push eax
    CallAt(c, R32(0x922540u), 0x00548AEF);  // 00548AE9 call [0x00922540]
    c.eax = R32(0x921E04u);  // 00548AEF mov eax, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00548AF4 add esp, 0x14
    if (c.eax != c.ebx) {  // 00548AF9 jz 0x00548B00
        c.eax = c.eax + 0x4u;  // 00548AFB add eax, 0x04
        goto loc_00548B02;  // 00548AFE jmp 0x00548B02
    }
    c.eax = 0u;  // 00548B00 xor eax, eax
loc_00548B02:
    c.eax = R32(c.eax);  // 00548B02 mov eax, [eax]
    Push(c, 0x57A1ECB3u);  // 00548B04 push 0x57A1ECB3
    Push(c, c.eax);  // 00548B09 push eax
    CallAt(c, R32(0x9221A4u), 0x00548B10);  // 00548B0A call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00548B10 add esp, 0x08
    Push(c, 0x803E28u);  // 00548B13 push 0x803E28
    c.ecx = c.esp + 0x18u;  // 00548B18 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548B21);  // 00548B1C call 0x0011EB50
    Push(c, c.ebx);  // 00548B21 push ebx
    Push(c, c.ebx);  // 00548B22 push ebx
    Push(c, c.ebx);  // 00548B23 push ebx
    c.eax = c.esp + 0x20u;  // 00548B24 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00548B28 push 0xD786B4C
    Push(c, c.eax);  // 00548B2D push eax
    W32(c.esp + 0x88u, 0x3u);  // 00548B2E mov dword ptr [esp+0x88], 0x03
    CallAt(c, R32(0x9221C4u), 0x00548B3F);  // 00548B39 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 00548B3F mov ecx, [0x00921E04]
    W32(c.ecx + 0x890u, c.eax);  // 00548B45 mov [ecx+0x890], eax
    c.esp = c.esp + 0x14u;  // 00548B4B add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00548B4E lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, c.edi);  // 00548B52 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00548B5B);  // 00548B56 call 0x0011D640
    c.edx = R32(0x921E04u);  // 00548B5B mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00548B61 mov eax, [edx+0x890]
    Push(c, c.ebx);  // 00548B67 push ebx
    Push(c, c.eax);  // 00548B68 push eax
    CallAt(c, R32(0x922520u), 0x00548B6F);  // 00548B69 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 00548B6F mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00548B75 add esp, 0x08
    W32(c.ecx + 0x890u, c.eax);  // 00548B78 mov [ecx+0x890], eax
    c.edx = R32(0x921E04u);  // 00548B7E mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 00548B84 push 0x7F6000
    Push(c, c.ecx);  // 00548B89 push ecx
    c.ecx = R32(c.edx + 0x890u);  // 00548B8A mov ecx, [edx+0x890]
    c.eax = c.esp;  // 00548B90 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00548B92 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00548B96 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00548B9D);  // 00548B98 call 0x0011E750
    c.edx = R32(0x921E04u);  // 00548B9D mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00548BA3 mov eax, [edx+0x890]
    Push(c, c.ebx);  // 00548BA9 push ebx
    Push(c, c.eax);  // 00548BAA push eax
    CallAt(c, R32(0x92255Cu), 0x00548BB1);  // 00548BAB call [0x0092255C]
    c.eax = R32(0x921E04u);  // 00548BB1 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 00548BB6 mov ecx, [eax+0x890]
    Push(c, c.ebx);  // 00548BBC push ebx
    Push(c, c.ecx);  // 00548BBD push ecx
    CallAt(c, R32(0x922CACu), 0x00548BC4);  // 00548BBE call [0x00922CAC]
    c.edx = R32(0x921E04u);  // 00548BC4 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00548BCA mov eax, [edx+0x890]
    Push(c, c.edi);  // 00548BD0 push edi
    Push(c, c.eax);  // 00548BD1 push eax
    CallAt(c, R32(0x922CA4u), 0x00548BD8);  // 00548BD2 call [0x00922CA4]
    c.eax = R32(0x921E04u);  // 00548BD8 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x88Cu);  // 00548BDD mov ecx, [eax+0x88C]
    c.eax = c.eax + 0x88Cu;  // 00548BE3 add eax, 0x88C
    c.esp = c.esp + 0x20u;  // 00548BE8 add esp, 0x20
    if (c.ecx == c.ebx) goto loc_00548BFD;  // 00548BED jz 0x00548BFD
loc_00548BF0:
    c.ecx = R32(c.eax);  // 00548BF0 mov ecx, [eax]
    if (c.ecx != c.ebx) {  // 00548BF4 jz 0x00548BF9
        c.ecx = c.ecx - 1u;  // 00548BF6 dec ecx
        W32(c.eax, c.ecx);  // 00548BF7 mov [eax], ecx
    }
    if (R32(c.eax) != c.ebx) goto loc_00548BF0;  // 00548BFB jnz 0x00548BF0
loc_00548BFD:
    Push(c, 0x802BBCu);  // 00548BFD push 0x802BBC
    c.ecx = c.esp + 0x18u;  // 00548C02 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548C0B);  // 00548C06 call 0x0011EB50
    Push(c, c.ebx);  // 00548C0B push ebx
    Push(c, c.ebx);  // 00548C0C push ebx
    Push(c, c.ebx);  // 00548C0D push ebx
    c.ecx = c.esp + 0x20u;  // 00548C0E lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00548C12 push 0xD786B4C
    Push(c, c.ecx);  // 00548C17 push ecx
    W32(c.esp + 0x88u, 0x4u);  // 00548C18 mov dword ptr [esp+0x88], 0x04
    CallAt(c, R32(0x9221C4u), 0x00548C29);  // 00548C23 call [0x009221C4]
    c.edx = R32(0x921E04u);  // 00548C29 mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00548C2F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00548C32 lea ecx, [esp+0x14]
    W32(c.edx + 0x934u, c.eax);  // 00548C36 mov [edx+0x934], eax
    W32(c.esp + 0x74u, c.edi);  // 00548C3C mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00548C45);  // 00548C40 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00548C45 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x934u);  // 00548C4A mov eax, [eax+0x934]
    Push(c, c.ebx);  // 00548C50 push ebx
    Push(c, c.eax);  // 00548C51 push eax
    CallAt(c, R32(0x922520u), 0x00548C58);  // 00548C52 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 00548C58 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00548C5E add esp, 0x08
    W32(c.ecx + 0x934u, c.eax);  // 00548C61 mov [ecx+0x934], eax
    c.edx = R32(0x921E04u);  // 00548C67 mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 00548C6D push 0x7F6000
    Push(c, c.ecx);  // 00548C72 push ecx
    c.ecx = R32(c.edx + 0x934u);  // 00548C73 mov ecx, [edx+0x934]
    c.eax = c.esp;  // 00548C79 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00548C7B mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00548C7F mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00548C86);  // 00548C81 call 0x0011E750
    c.edx = R32(0x921E04u);  // 00548C86 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 00548C8C mov eax, [edx+0x934]
    Push(c, c.ebx);  // 00548C92 push ebx
    Push(c, c.eax);  // 00548C93 push eax
    CallAt(c, R32(0x922CACu), 0x00548C9A);  // 00548C94 call [0x00922CAC]
    c.ecx = R32(0x921E04u);  // 00548C9A mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 00548CA0 mov edx, [ecx+0x934]
    Push(c, 0xFFFFFFFEu);  // 00548CA6 push 0xFFFFFFFE
    Push(c, c.edx);  // 00548CA8 push edx
    CallAt(c, R32(0x922CA4u), 0x00548CAF);  // 00548CA9 call [0x00922CA4]
    c.eax = R32(0x921E04u);  // 00548CAF mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x934u);  // 00548CB4 mov eax, [eax+0x934]
    Push(c, c.ebx);  // 00548CBA push ebx
    Push(c, c.eax);  // 00548CBB push eax
    CallAt(c, R32(0x92255Cu), 0x00548CC2);  // 00548CBC call [0x0092255C]
    c.esp = c.esp + 0x20u;  // 00548CC2 add esp, 0x20
    Push(c, 0x803E1Cu);  // 00548CC5 push 0x803E1C
    c.ecx = c.esp + 0x18u;  // 00548CCA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548CD3);  // 00548CCE call 0x0011EB50
    Push(c, c.ebx);  // 00548CD3 push ebx
    Push(c, c.ebx);  // 00548CD4 push ebx
    Push(c, c.ebx);  // 00548CD5 push ebx
    c.ecx = c.esp + 0x20u;  // 00548CD6 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00548CDA push 0xD786B4C
    Push(c, c.ecx);  // 00548CDF push ecx
    W32(c.esp + 0x88u, 0x5u);  // 00548CE0 mov dword ptr [esp+0x88], 0x05
    CallAt(c, R32(0x9221C4u), 0x00548CF1);  // 00548CEB call [0x009221C4]
    c.edx = R32(0x921E04u);  // 00548CF1 mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00548CF7 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00548CFA lea ecx, [esp+0x14]
    W32(c.edx + 0x994u, c.eax);  // 00548CFE mov [edx+0x994], eax
    W32(c.esp + 0x74u, c.edi);  // 00548D04 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00548D0D);  // 00548D08 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00548D0D mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x994u);  // 00548D12 mov eax, [eax+0x994]
    Push(c, c.ebx);  // 00548D18 push ebx
    Push(c, c.eax);  // 00548D19 push eax
    CallAt(c, R32(0x922520u), 0x00548D20);  // 00548D1A call [0x00922520]
    c.ecx = R32(0x921E04u);  // 00548D20 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00548D26 add esp, 0x08
    Push(c, 0x7F6000u);  // 00548D29 push 0x7F6000
    Push(c, c.ecx);  // 00548D2E push ecx
    W32(c.ecx + 0x994u, c.eax);  // 00548D2F mov [ecx+0x994], eax
    c.edx = R32(0x921E04u);  // 00548D35 mov edx, [0x00921E04]
    W32(c.esp + 0x1Cu, c.esp);  // 00548D3B mov [esp+0x1C], esp
    c.eax = c.esp;  // 00548D3F mov eax, esp
    c.ecx = R32(c.edx + 0x994u);  // 00548D41 mov ecx, [edx+0x994]
    W32(c.eax, c.ecx);  // 00548D47 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00548D4E);  // 00548D49 call 0x0011E750
    c.edx = R32(0x921E04u);  // 00548D4E mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x994u);  // 00548D54 mov eax, [edx+0x994]
    Push(c, c.ebx);  // 00548D5A push ebx
    Push(c, c.eax);  // 00548D5B push eax
    CallAt(c, R32(0x92254Cu), 0x00548D62);  // 00548D5C call [0x0092254C]
    c.eax = R32(0x921E04u);  // 00548D62 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x994u);  // 00548D67 mov ecx, [eax+0x994]
    Push(c, c.ecx);  // 00548D6D push ecx
    CallAt(c, R32(0x922B90u), 0x00548D74);  // 00548D6E call [0x00922B90]
    c.edx = R32(0x921E04u);  // 00548D74 mov edx, [0x00921E04]
    LoadSS(c, 0, R32(0x83EB20u));  // 00548D7A movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.edx + 0x994u);  // 00548D82 mov esi, [edx+0x994]
    Push(c, 0x1Cu);  // 00548D88 push 0x1C
    c.ebp = c.eax;  // 00548D8A mov ebp, eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00548D8C movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x00548D98);  // 00548D92 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00548D98 add esp, 0x18
    if (c.eax != c.ebx) {  // 00548D9D jz 0x00548DC9
        c.ecx = R32(c.esp + 0x14u);  // 00548D9F mov ecx, [esp+0x14]
        W32(c.eax, 0x7F49F8u);  // 00548DA3 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 00548DA9 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 00548DB0 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2710u);  // 00548DB3 mov dword ptr [eax+0x0C], 0x2710
        W32(c.eax + 0x10u, c.ecx);  // 00548DBA mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ebp);  // 00548DBD mov [eax+0x14], ebp
        W32(c.eax + 0x18u, 0x1u);  // 00548DC0 mov dword ptr [eax+0x18], 0x01
        goto loc_00548DCB;  // 00548DC7 jmp 0x00548DCB
    }
    c.eax = 0u;  // 00548DC9 xor eax, eax
loc_00548DCB:
    Push(c, c.ebx);  // 00548DCB push ebx
    Push(c, c.eax);  // 00548DCC push eax
    Push(c, c.esi);  // 00548DCD push esi
    Push(c, c.ebx);  // 00548DCE push ebx
    Push(c, c.ebx);  // 00548DCF push ebx
    Push(c, c.ebx);  // 00548DD0 push ebx
    CallAt(c, R32(0x92216Cu), 0x00548DD7);  // 00548DD1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00548DD7 add esp, 0x18
    Push(c, 0x803E04u);  // 00548DDA push 0x803E04
    c.ecx = c.esp + 0x18u;  // 00548DDF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548DE8);  // 00548DE3 call 0x0011EB50
    Push(c, c.ebx);  // 00548DE8 push ebx
    Push(c, c.ebx);  // 00548DE9 push ebx
    Push(c, c.ebx);  // 00548DEA push ebx
    c.edx = c.esp + 0x20u;  // 00548DEB lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00548DEF push 0xD786B4C
    Push(c, c.edx);  // 00548DF4 push edx
    W32(c.esp + 0x88u, 0x6u);  // 00548DF5 mov dword ptr [esp+0x88], 0x06
    CallAt(c, R32(0x9221C4u), 0x00548E06);  // 00548E00 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 00548E06 mov ecx, [0x00921E04]
    W32(c.ecx + 0x8BCu, c.eax);  // 00548E0C mov [ecx+0x8BC], eax
    c.esp = c.esp + 0x14u;  // 00548E12 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00548E15 lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, c.edi);  // 00548E19 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00548E22);  // 00548E1D call 0x0011D640
    Push(c, c.ecx);  // 00548E22 push ecx
    c.eax = c.esp;  // 00548E23 mov eax, esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00548E25 mov byte ptr [eax], bl
    c.edx = R32(0x921E04u);  // 00548E27 mov edx, [0x00921E04]
    W32(c.esp + 0x18u, c.esp);  // 00548E2D mov [esp+0x18], esp
    Push(c, c.ecx);  // 00548E31 push ecx
    c.ecx = R32(c.edx + 0x8BCu);  // 00548E32 mov ecx, [edx+0x8BC]
    c.eax = c.esp;  // 00548E38 mov eax, esp
    c.edx = c.esp + 0x24u;  // 00548E3A lea edx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.esp);  // 00548E3E mov [esp+0x1C], esp
    Push(c, c.edx);  // 00548E42 push edx
    W32(c.eax, c.ecx);  // 00548E43 mov [eax], ecx
    CallAt(c, 0x00532520, 0x00548E4A);  // 00548E45 call 0x00532520
    c.ecx = R32(0x921E04u);  // 00548E4A mov ecx, [0x00921E04]
    c.eax = R32(c.eax);  // 00548E50 mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 00548E52 add esp, 0x0C
    W32(c.ecx + 0x8BCu, c.eax);  // 00548E55 mov [ecx+0x8BC], eax
    Push(c, 0x803E1Cu);  // 00548E5B push 0x803E1C
    c.ecx = c.esp + 0x18u;  // 00548E60 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548E69);  // 00548E64 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 00548E69 mov esi, [0x00921E04]
    Push(c, c.ecx);  // 00548E6F push ecx
    c.edx = c.esp + 0x18u;  // 00548E70 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 00548E74 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00548E76 mov [esp+0x20], esp
    Push(c, c.edx);  // 00548E7A push edx
    W32(c.esp + 0x7Cu, 0x7u);  // 00548E7B mov dword ptr [esp+0x7C], 0x07
    c.esi = c.esi + 0x994u;  // 00548E83 add esi, 0x994
    CallAt(c, 0x0011D5E0, 0x00548E8E);  // 00548E89 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00548E8E mov eax, [esi]
    Push(c, c.eax);  // 00548E90 push eax
    CallAt(c, R32(0x922C44u), 0x00548E97);  // 00548E91 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00548E97 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00548E9A lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, c.edi);  // 00548E9E mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00548EA7);  // 00548EA2 call 0x0011D640
    Push(c, 0x803DF4u);  // 00548EA7 push 0x803DF4
    c.ecx = c.esp + 0x18u;  // 00548EAC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548EB5);  // 00548EB0 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 00548EB5 mov esi, [0x00921E04]
    Push(c, c.ecx);  // 00548EBB push ecx
    c.edx = c.esp + 0x18u;  // 00548EBC lea edx, [esp+0x18]
    c.ecx = c.esp;  // 00548EC0 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00548EC2 mov [esp+0x20], esp
    Push(c, c.edx);  // 00548EC6 push edx
    W32(c.esp + 0x7Cu, 0x8u);  // 00548EC7 mov dword ptr [esp+0x7C], 0x08
    c.esi = c.esi + 0x8BCu;  // 00548ECF add esi, 0x8BC
    CallAt(c, 0x0011D5E0, 0x00548EDA);  // 00548ED5 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00548EDA mov eax, [esi]
    Push(c, c.eax);  // 00548EDC push eax
    CallAt(c, R32(0x922C44u), 0x00548EE3);  // 00548EDD call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00548EE3 add esp, 0x08
    W32(c.esp + 0x74u, c.edi);  // 00548EE6 mov [esp+0x74], edi
    c.ecx = c.esp + 0x14u;  // 00548EEA lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x00548EF3);  // 00548EEE call 0x0011D640
    W32(c.esp + 0x24u, c.ebx);  // 00548EF3 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00548EF7 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00548EFB mov [esp+0x2C], ebx
    Push(c, 0x4u);  // 00548EFF push 0x04
    Push(c, 0x1u);  // 00548F01 push 0x01
    c.ecx = c.esp + 0x2Cu;  // 00548F03 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, 0x9u);  // 00548F07 mov dword ptr [esp+0x7C], 0x09
    CallAt(c, 0x00015A90, 0x00548F14);  // 00548F0F call 0x00015A90
    c.ecx = R32(0x921E04u);  // 00548F14 mov ecx, [0x00921E04]
    ua = R32(c.esp + 0x2Cu); ub = 0x1u;
    c.edx = R32(c.ecx + 0x994u);  // 00548F1F mov edx, [ecx+0x994]
    c.esi = R32(c.esp + 0x24u);  // 00548F25 mov esi, [esp+0x24]
    W32(c.esi, c.edx);  // 00548F29 mov [esi], edx
    if (ua <= ub) {  // 00548F2B jnbe 0x00548F3E
        Push(c, 0x5u);  // 00548F2D push 0x05
        Push(c, 0x2u);  // 00548F2F push 0x02
        c.ecx = c.esp + 0x2Cu;  // 00548F31 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00548F3A);  // 00548F35 call 0x00015A90
        c.esi = R32(c.esp + 0x24u);  // 00548F3A mov esi, [esp+0x24]
    }
    c.eax = R32(0x921E04u);  // 00548F3E mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x8BCu);  // 00548F43 mov ecx, [eax+0x8BC]
    W32(c.esi + 0x4u, c.ecx);  // 00548F49 mov [esi+0x04], ecx
    Push(c, 0x803DD8u);  // 00548F4C push 0x803DD8
    c.ecx = c.esp + 0x18u;  // 00548F51 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548F5A);  // 00548F55 call 0x0011EB50
    Push(c, c.ebx);  // 00548F5A push ebx
    Push(c, c.ebx);  // 00548F5B push ebx
    Push(c, c.ebx);  // 00548F5C push ebx
    c.edx = c.esp + 0x20u;  // 00548F5D lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00548F61 push 0xD786B4C
    Push(c, c.edx);  // 00548F66 push edx
    W8(c.esp + 0x88u, uint8_t(0xAu));  // 00548F67 mov byte ptr [esp+0x88], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00548F75);  // 00548F6F call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 00548F75 mov ecx, [0x00921E04]
    W32(c.ecx + 0x8C8u, c.eax);  // 00548F7B mov [ecx+0x8C8], eax
    c.esp = c.esp + 0x14u;  // 00548F81 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00548F84 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t(0x9u));  // 00548F88 mov byte ptr [esp+0x74], 0x09
    CallAt(c, 0x0011D640, 0x00548F92);  // 00548F8D call 0x0011D640
    c.eax = R32(0x921E04u);  // 00548F92 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 00548F99 jz 0x00548FA4
        c.eax = c.eax + 0x4u;  // 00548F9B add eax, 0x04
        W32(c.esp + 0x14u, c.eax);  // 00548F9E mov [esp+0x14], eax
        goto loc_00548FA8;  // 00548FA2 jmp 0x00548FA8
    }
    W32(c.esp + 0x14u, c.ebx);  // 00548FA4 mov [esp+0x14], ebx
loc_00548FA8:
    Push(c, 0x803DC0u);  // 00548FA8 push 0x803DC0
    c.ecx = c.esp + 0x1Cu;  // 00548FAD lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00548FB6);  // 00548FB1 call 0x0011EB50
    c.ebp = c.eax;  // 00548FB6 mov ebp, eax
    c.edx = R32(0x921E04u);  // 00548FB8 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8C8u);  // 00548FBE mov eax, [edx+0x8C8]
    Push(c, c.eax);  // 00548FC4 push eax
    c.ecx = c.esp + 0x58u;  // 00548FC5 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00548FC9 push ecx
    W8(c.esp + 0x7Cu, uint8_t(0xBu));  // 00548FCA mov byte ptr [esp+0x7C], 0x0B
    W8(c.esp + 0x1Bu, uint8_t((c.ebx & 0xFF)));  // 00548FCF mov byte ptr [esp+0x1B], bl
    CallAt(c, R32(0x922BA0u), 0x00548FD9);  // 00548FD3 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00548FD9 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00548FDB mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 00548FDE mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 00548FE2 mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 00548FE5 mov eax, [0x00921E04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00548FEA mov [esp+0x3C], ecx
    c.ecx = R32(c.eax + 0x8C8u);  // 00548FEE mov ecx, [eax+0x8C8]
    W32(c.esp + 0x40u, c.edx);  // 00548FF4 mov [esp+0x40], edx
    Push(c, c.ecx);  // 00548FF8 push ecx
    c.edx = c.esp + 0x6Cu;  // 00548FF9 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 00548FFD push edx
    CallAt(c, R32(0x922B20u), 0x00549004);  // 00548FFE call [0x00922B20]
    c.ecx = R32(c.eax);  // 00549004 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00549006 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00549009 mov eax, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 0054900C add esp, 0x10
    Push(c, c.ebp);  // 0054900F push ebp
    W32(c.esp + 0x40u, c.ecx);  // 00549010 mov [esp+0x40], ecx
    c.ecx = c.esp + 0x17u;  // 00549014 lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 00549018 push ecx
    W32(c.esp + 0x48u, c.edx);  // 00549019 mov [esp+0x48], edx
    c.edx = c.esp + 0x38u;  // 0054901D lea edx, [esp+0x38]
    Push(c, c.edx);  // 00549021 push edx
    W32(c.esp + 0x50u, c.eax);  // 00549022 mov [esp+0x50], eax
    c.eax = c.esp + 0x48u;  // 00549026 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0054902A push eax
    c.ecx = c.esp + 0x30u;  // 0054902B lea ecx, [esp+0x30]
    Push(c, 0x803DACu);  // 0054902F push 0x803DAC
    Push(c, c.ecx);  // 00549034 push ecx
    CallAt(c, 0x0011D890, 0x0054903A);  // 00549035 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 0054903A add esp, 0x08
    Push(c, c.eax);  // 0054903D push eax
    c.edx = c.esp + 0x38u;  // 0054903E lea edx, [esp+0x38]
    Push(c, c.edx);  // 00549042 push edx
    Push(c, c.ecx);  // 00549043 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 00549044 mov ecx, [esp+0x30]
    c.edx = R32(c.ecx);  // 00549048 mov edx, [ecx]
    c.eax = c.esp;  // 0054904A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0054904C mov [esp+0x38], esp
    Push(c, 0x53B920u);  // 00549050 push 0x53B920
    Push(c, c.ebx);  // 00549055 push ebx
    Push(c, c.ebx);  // 00549056 push ebx
    Push(c, c.ebx);  // 00549057 push ebx
    Push(c, c.ebx);  // 00549058 push ebx
    W32(c.eax, c.edx);  // 00549059 mov [eax], edx
    CallAt(c, 0x00565D30, 0x00549060);  // 0054905B call 0x00565D30
    c.esp = c.esp + 0x30u;  // 00549060 add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 00549063 lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x9u));  // 00549067 mov byte ptr [esp+0x74], 0x09
    CallAt(c, 0x0011D640, 0x00549071);  // 0054906C call 0x0011D640
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x74u, c.edi);  // 00549073 mov [esp+0x74], edi
    if (ua != ub) {  // 00549077 jz 0x00549082
        Push(c, c.esi);  // 00549079 push esi
        CallAt(c, 0x002F5E10, 0x0054907F);  // 0054907A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054907F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 00549082 mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 00549086 pop edi
    c.esi = Pop(c);  // 00549087 pop esi
    c.ebp = Pop(c);  // 00549088 pop ebp
    W32(c.fs_base, c.ecx);  // 00549089 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00549090 pop ebx
    c.esp = c.esp + 0x68u;  // 00549091 add esp, 0x68
    return Ret(c);  // 00549094 ret
}

// BroLvl_kasserine_Ev06SquadAndTanks_WaitNotifyLoop_5580D0 (005580D0): the texts 4200, pvt_bloomfield_for_ev06, finished spawning, pvt_denley_for_ev06, sgt_hawkins_for_ev06, pvt_kelly_for_ev06, kasserine_panzer, kasserine_hanomag, event6, targetname, ev06_panzer_path0_00_middle, ev06_panzer_path1_00_middle, panzeriv, ev06_panzer00, v_panzeriv, ev06_destroy_first_exit_target, bldg_exp_a, Building_explo, first_exit_rubble_clip, ev06_stuff_that_turns_off, ev06_running_away_enemy_spawn01, KAS_E06_MXBG_TankChase; calls ScriptString_FromText, BroScr_GetFriendlyChainNode, ScriptString_Release, ScrWait_NotifyName, Scr_WaitOnObject, Scr_WaitTill, BroLvl_kasserine_TankInitField629AFC27, BroScr_TriggerOn, Scr_GetArgStrings, DynArray_Resize, Scr_Wait, Scr_StartThread_ent_str_f_ORAN_4B0950, Scr_Free; the script interface's 0x922618, 0x9221C4, 0x922520, 0x9226F8, 0x92255C, 0x922CAC, 0x922CA4, 0x922D24, 0x92268C, 0x9221A4, 0x922494, 0x9224A4, 0x922A30, 0x9221D0, 0x922AF0, 0x9222FC, 0x92287C, 0x922928, 0x92216C, 0x922BA0, 0x922290, 0x922B20, 0x922444, 0x9221E0, 0x9221DC, 0x922A34, 0x922570; a loop; an SEH frame
void BroLvl_kasserine_Ev06SquadAndTanks_WaitNotifyLoop_5580D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005580D0 push 0xFFFFFFFF
    Push(c, 0x34B593u);  // 005580D2 push 0x34B593
    c.eax = R32(c.fs_base);  // 005580D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005580DD push eax
    W32(c.fs_base, c.esp);  // 005580DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 005580E5 sub esp, 0x48
    Push(c, c.ebx);  // 005580E8 push ebx
    Push(c, c.ebp);  // 005580E9 push ebp
    Push(c, c.esi);  // 005580EA push esi
    Push(c, c.edi);  // 005580EB push edi
    Push(c, c.ecx);  // 005580EC push ecx
    c.ecx = c.esp;  // 005580ED mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005580EF mov [esp+0x24], esp
    Push(c, 0x804694u);  // 005580F3 push 0x804694
    CallAt(c, 0x0011EB50, 0x005580FD);  // 005580F8 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 005580FD lea eax, [esp+0x24]
    Push(c, c.eax);  // 00558101 push eax
    CallAt(c, 0x001AA3B0, 0x00558107);  // 00558102 call 0x001AA3B0
    c.ecx = R32(0x921E04u);  // 00558107 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x7F8u);  // 0055810D mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0x28u;  // 00558113 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00558117 push edx
    Push(c, c.eax);  // 00558118 push eax
    CallAt(c, R32(0x922618u), 0x0055811F);  // 00558119 call [0x00922618]
    c.esp = c.esp + 0x10u;  // 0055811F add esp, 0x10
    Push(c, 0x802A30u);  // 00558122 push 0x802A30
    c.ecx = c.esp + 0x14u;  // 00558127 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00558130);  // 0055812B call 0x0011EB50
    c.ebx = 0u;  // 00558130 xor ebx, ebx
    Push(c, c.ebx);  // 00558132 push ebx
    Push(c, c.ebx);  // 00558133 push ebx
    Push(c, c.ebx);  // 00558134 push ebx
    c.eax = c.esp + 0x1Cu;  // 00558135 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00558139 push 0xD786B4C
    Push(c, c.eax);  // 0055813E push eax
    W32(c.esp + 0x74u, c.ebx);  // 0055813F mov [esp+0x74], ebx
    CallAt(c, R32(0x9221C4u), 0x00558149);  // 00558143 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 00558149 mov ecx, [0x00921E04]
    W32(c.ecx + 0x860u, c.eax);  // 0055814F mov [ecx+0x860], eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 00558155 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00558158 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0055815B lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 0055815F mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00558168);  // 00558163 call 0x0011D640
    c.edx = R32(0x921E04u);  // 00558168 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 0055816E mov eax, [edx+0x860]
    Push(c, c.ebx);  // 00558174 push ebx
    Push(c, c.eax);  // 00558175 push eax
    CallAt(c, R32(0x922520u), 0x0055817C);  // 00558176 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 0055817C mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00558182 add esp, 0x08
    W32(c.ecx + 0x860u, c.eax);  // 00558185 mov [ecx+0x860], eax
    c.edx = R32(0x921E04u);  // 0055818B mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 00558191 push 0x7F6000
    Push(c, c.ecx);  // 00558196 push ecx
    c.ecx = R32(c.edx + 0x860u);  // 00558197 mov ecx, [edx+0x860]
    c.eax = c.esp;  // 0055819D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0055819F mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005581A3 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005581AA);  // 005581A5 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005581AA add esp, 0x08
    Push(c, 0x802A1Cu);  // 005581AD push 0x802A1C
    c.ecx = c.esp + 0x14u;  // 005581B2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005581BB);  // 005581B6 call 0x0011EB50
    Push(c, c.ebx);  // 005581BB push ebx
    Push(c, c.ebx);  // 005581BC push ebx
    Push(c, c.ebx);  // 005581BD push ebx
    c.edx = c.esp + 0x1Cu;  // 005581BE lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005581C2 push 0xD786B4C
    Push(c, c.edx);  // 005581C7 push edx
    W32(c.esp + 0x74u, 0x1u);  // 005581C8 mov dword ptr [esp+0x74], 0x01
    CallAt(c, R32(0x9221C4u), 0x005581D6);  // 005581D0 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 005581D6 mov ecx, [0x00921E04]
    W32(c.ecx + 0x934u, c.eax);  // 005581DC mov [ecx+0x934], eax
    c.esp = c.esp + 0x14u;  // 005581E2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005581E5 lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 005581E9 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x005581F2);  // 005581ED call 0x0011D640
    c.edx = R32(0x921E04u);  // 005581F2 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 005581F8 mov eax, [edx+0x934]
    Push(c, c.ebx);  // 005581FE push ebx
    Push(c, c.eax);  // 005581FF push eax
    CallAt(c, R32(0x922520u), 0x00558206);  // 00558200 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 00558206 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055820C add esp, 0x08
    W32(c.ecx + 0x934u, c.eax);  // 0055820F mov [ecx+0x934], eax
    c.edx = R32(0x921E04u);  // 00558215 mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 0055821B push 0x7F6000
    Push(c, c.ecx);  // 00558220 push ecx
    c.ecx = R32(c.edx + 0x934u);  // 00558221 mov ecx, [edx+0x934]
    c.eax = c.esp;  // 00558227 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00558229 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0055822D mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00558234);  // 0055822F call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00558234 add esp, 0x08
    Push(c, 0x802A04u);  // 00558237 push 0x802A04
    c.ecx = c.esp + 0x14u;  // 0055823C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00558245);  // 00558240 call 0x0011EB50
    Push(c, c.ebx);  // 00558245 push ebx
    Push(c, c.ebx);  // 00558246 push ebx
    Push(c, c.ebx);  // 00558247 push ebx
    c.edx = c.esp + 0x1Cu;  // 00558248 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0055824C push 0xD786B4C
    Push(c, c.edx);  // 00558251 push edx
    W32(c.esp + 0x74u, 0x2u);  // 00558252 mov dword ptr [esp+0x74], 0x02
    CallAt(c, R32(0x9221C4u), 0x00558260);  // 0055825A call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 00558260 mov ecx, [0x00921E04]
    W32(c.ecx + 0x890u, c.eax);  // 00558266 mov [ecx+0x890], eax
    c.esp = c.esp + 0x14u;  // 0055826C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0055826F lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 00558273 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0055827C);  // 00558277 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0055827C mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00558282 mov eax, [edx+0x890]
    Push(c, c.ebx);  // 00558288 push ebx
    Push(c, c.eax);  // 00558289 push eax
    CallAt(c, R32(0x922520u), 0x00558290);  // 0055828A call [0x00922520]
    c.ecx = R32(0x921E04u);  // 00558290 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00558296 add esp, 0x08
    W32(c.ecx + 0x890u, c.eax);  // 00558299 mov [ecx+0x890], eax
    c.edx = R32(0x921E04u);  // 0055829F mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 005582A5 push 0x7F6000
    Push(c, c.ecx);  // 005582AA push ecx
    c.ecx = R32(c.edx + 0x890u);  // 005582AB mov ecx, [edx+0x890]
    c.eax = c.esp;  // 005582B1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005582B3 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005582B7 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005582BE);  // 005582B9 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005582BE add esp, 0x08
    Push(c, 0x8029F0u);  // 005582C1 push 0x8029F0
    c.ecx = c.esp + 0x14u;  // 005582C6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005582CF);  // 005582CA call 0x0011EB50
    Push(c, c.ebx);  // 005582CF push ebx
    Push(c, c.ebx);  // 005582D0 push ebx
    Push(c, c.ebx);  // 005582D1 push ebx
    c.edx = c.esp + 0x1Cu;  // 005582D2 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005582D6 push 0xD786B4C
    Push(c, c.edx);  // 005582DB push edx
    W32(c.esp + 0x74u, 0x3u);  // 005582DC mov dword ptr [esp+0x74], 0x03
    CallAt(c, R32(0x9221C4u), 0x005582EA);  // 005582E4 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 005582EA mov ecx, [0x00921E04]
    W32(c.ecx + 0x848u, c.eax);  // 005582F0 mov [ecx+0x848], eax
    c.esp = c.esp + 0x14u;  // 005582F6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005582F9 lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 005582FD mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00558306);  // 00558301 call 0x0011D640
    c.edx = R32(0x921E04u);  // 00558306 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 0055830C mov eax, [edx+0x848]
    Push(c, c.ebx);  // 00558312 push ebx
    Push(c, c.eax);  // 00558313 push eax
    CallAt(c, R32(0x922520u), 0x0055831A);  // 00558314 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 0055831A mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00558320 add esp, 0x08
    W32(c.ecx + 0x848u, c.eax);  // 00558323 mov [ecx+0x848], eax
    c.edx = R32(0x921E04u);  // 00558329 mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 0055832F push 0x7F6000
    Push(c, c.ecx);  // 00558334 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 00558335 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 0055833B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0055833D mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00558341 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00558348);  // 00558343 call 0x0011E750
    c.xmm[0] = X86Xmm{};  // 00558348 xorps xmm0, xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0055834B movss [esp+0x3C], xmm0
    c.edx = R32(0x921E04u);  // 00558351 mov edx, [0x00921E04]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00558357 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0055835D movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x8047A4u));  // 00558363 movss xmm0, dword ptr [0x008047A4]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0055836B movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x8047A0u));  // 00558371 movss xmm0, dword ptr [0x008047A0]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00558379 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x7F7688u));  // 0055837F movss xmm0, dword ptr [0x007F7688]
    Push(c, 0x1u);  // 00558387 push 0x01
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00558389 movss [esp+0x54], xmm0
    c.eax = R32(c.edx + 0x860u);  // 0055838F mov eax, [edx+0x860]
    c.ecx = c.esp + 0x40u;  // 00558395 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00558399 push ecx
    c.edx = c.esp + 0x50u;  // 0055839A lea edx, [esp+0x50]
    Push(c, c.edx);  // 0055839E push edx
    Push(c, c.eax);  // 0055839F push eax
    CallAt(c, R32(0x9226F8u), 0x005583A6);  // 005583A0 call [0x009226F8]
    c.xmm[0] = X86Xmm{};  // 005583A6 xorps xmm0, xmm0
    c.eax = R32(0x921E04u);  // 005583A9 mov eax, [0x00921E04]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005583AE movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005583B4 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005583BA movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x80479Cu));  // 005583C0 movss xmm0, dword ptr [0x0080479C]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005583C8 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x804798u));  // 005583CE movss xmm0, dword ptr [0x00804798]
    Push(c, 0x1u);  // 005583D6 push 0x01
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005583D8 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x7FF7FCu));  // 005583DE movss xmm0, dword ptr [0x007FF7FC]
    c.ecx = c.esp + 0x5Cu;  // 005583E6 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 005583EA push ecx
    c.edx = c.esp + 0x54u;  // 005583EB lea edx, [esp+0x54]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005583EF movss [esp+0x5C], xmm0
    c.eax = R32(c.eax + 0x934u);  // 005583F5 mov eax, [eax+0x934]
    Push(c, c.edx);  // 005583FB push edx
    Push(c, c.eax);  // 005583FC push eax
    CallAt(c, R32(0x9226F8u), 0x00558403);  // 005583FD call [0x009226F8]
    c.xmm[0] = X86Xmm{};  // 00558403 xorps xmm0, xmm0
    c.eax = R32(0x921E04u);  // 00558406 mov eax, [0x00921E04]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0055840B movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00558411 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00558417 movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(0x80479Cu));  // 0055841D movss xmm0, dword ptr [0x0080479C]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00558425 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x7F7D14u));  // 0055842B movss xmm0, dword ptr [0x007F7D14]
    Push(c, 0x1u);  // 00558433 push 0x01
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00558435 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(0x7FCDC0u));  // 0055843B movss xmm0, dword ptr [0x007FCDC0]
    c.ecx = c.esp + 0x6Cu;  // 00558443 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00558447 push ecx
    c.edx = c.esp + 0x64u;  // 00558448 lea edx, [esp+0x64]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0055844C movss [esp+0x6C], xmm0
    c.eax = R32(c.eax + 0x890u);  // 00558452 mov eax, [eax+0x890]
    Push(c, c.edx);  // 00558458 push edx
    Push(c, c.eax);  // 00558459 push eax
    CallAt(c, R32(0x9226F8u), 0x00558460);  // 0055845A call [0x009226F8]
    c.xmm[0] = X86Xmm{};  // 00558460 xorps xmm0, xmm0
    c.eax = R32(0x921E04u);  // 00558463 mov eax, [0x00921E04]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00558468 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0055846E movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00558474 movss [esp+0x80], xmm0
    LoadSS(c, 0, R32(0x804794u));  // 0055847D movss xmm0, dword ptr [0x00804794]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00558485 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(0x804790u));  // 0055848B movss xmm0, dword ptr [0x00804790]
    Push(c, 0x1u);  // 00558493 push 0x01
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00558495 movss [esp+0x74], xmm0
    LoadSS(c, 0, R32(0x83F0D8u));  // 0055849B movss xmm0, dword ptr [0x0083F0D8]
    c.ecx = c.esp + 0x7Cu;  // 005584A3 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 005584A7 push ecx
    c.edx = c.esp + 0x74u;  // 005584A8 lea edx, [esp+0x74]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 005584AC movss [esp+0x7C], xmm0
    c.eax = R32(c.eax + 0x848u);  // 005584B2 mov eax, [eax+0x848]
    Push(c, c.edx);  // 005584B8 push edx
    Push(c, c.eax);  // 005584B9 push eax
    CallAt(c, R32(0x9226F8u), 0x005584C0);  // 005584BA call [0x009226F8]
    c.eax = R32(0x921E04u);  // 005584C0 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x860u);  // 005584C5 mov eax, [eax+0x860]
    c.esp = c.esp + 0x48u;  // 005584CB add esp, 0x48
    Push(c, c.ebx);  // 005584CE push ebx
    Push(c, c.eax);  // 005584CF push eax
    CallAt(c, R32(0x92255Cu), 0x005584D6);  // 005584D0 call [0x0092255C]
    c.ecx = R32(0x921E04u);  // 005584D6 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x934u);  // 005584DC mov eax, [ecx+0x934]
    Push(c, c.ebx);  // 005584E2 push ebx
    Push(c, c.eax);  // 005584E3 push eax
    CallAt(c, R32(0x92255Cu), 0x005584EA);  // 005584E4 call [0x0092255C]
    c.edx = R32(0x921E04u);  // 005584EA mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 005584F0 mov eax, [edx+0x890]
    Push(c, c.ebx);  // 005584F6 push ebx
    Push(c, c.eax);  // 005584F7 push eax
    CallAt(c, R32(0x92255Cu), 0x005584FE);  // 005584F8 call [0x0092255C]
    c.eax = R32(0x921E04u);  // 005584FE mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x848u);  // 00558503 mov eax, [eax+0x848]
    Push(c, c.ebx);  // 00558509 push ebx
    Push(c, c.eax);  // 0055850A push eax
    CallAt(c, R32(0x92255Cu), 0x00558511);  // 0055850B call [0x0092255C]
    c.ecx = R32(0x921E04u);  // 00558511 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 00558517 mov edx, [ecx+0x860]
    Push(c, c.ebx);  // 0055851D push ebx
    Push(c, c.edx);  // 0055851E push edx
    CallAt(c, R32(0x922CACu), 0x00558525);  // 0055851F call [0x00922CAC]
    c.eax = R32(0x921E04u);  // 00558525 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x860u);  // 0055852A mov ecx, [eax+0x860]
    Push(c, c.esi);  // 00558530 push esi
    Push(c, c.ecx);  // 00558531 push ecx
    CallAt(c, R32(0x922CA4u), 0x00558538);  // 00558532 call [0x00922CA4]
    c.edx = R32(0x921E04u);  // 00558538 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 0055853E mov eax, [edx+0x934]
    Push(c, c.ebx);  // 00558544 push ebx
    Push(c, c.eax);  // 00558545 push eax
    CallAt(c, R32(0x922CACu), 0x0055854C);  // 00558546 call [0x00922CAC]
    c.ecx = R32(0x921E04u);  // 0055854C mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 00558552 mov edx, [ecx+0x934]
    Push(c, 0xFFFFFFFEu);  // 00558558 push 0xFFFFFFFE
    Push(c, c.edx);  // 0055855A push edx
    CallAt(c, R32(0x922CA4u), 0x00558561);  // 0055855B call [0x00922CA4]
    c.eax = R32(0x921E04u);  // 00558561 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 00558566 mov ecx, [eax+0x890]
    c.esp = c.esp + 0x40u;  // 0055856C add esp, 0x40
    Push(c, c.ebx);  // 0055856F push ebx
    Push(c, c.ecx);  // 00558570 push ecx
    CallAt(c, R32(0x922CACu), 0x00558577);  // 00558571 call [0x00922CAC]
    c.edx = R32(0x921E04u);  // 00558577 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 0055857D mov eax, [edx+0x890]
    Push(c, c.esi);  // 00558583 push esi
    Push(c, c.eax);  // 00558584 push eax
    CallAt(c, R32(0x922CA4u), 0x0055858B);  // 00558585 call [0x00922CA4]
    c.ecx = R32(0x921E04u);  // 0055858B mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x848u);  // 00558591 mov edx, [ecx+0x848]
    Push(c, c.ebx);  // 00558597 push ebx
    Push(c, c.edx);  // 00558598 push edx
    CallAt(c, R32(0x922CACu), 0x0055859F);  // 00558599 call [0x00922CAC]
    c.eax = R32(0x921E04u);  // 0055859F mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x848u);  // 005585A4 mov ecx, [eax+0x848]
    Push(c, 0xFFFFFFFEu);  // 005585AA push 0xFFFFFFFE
    Push(c, c.ecx);  // 005585AC push ecx
    CallAt(c, R32(0x922CA4u), 0x005585B3);  // 005585AD call [0x00922CA4]
    c.edx = R32(0x921E04u);  // 005585B3 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 005585B9 mov eax, [edx+0x860]
    Push(c, c.ebx);  // 005585BF push ebx
    Push(c, c.eax);  // 005585C0 push eax
    CallAt(c, R32(0x922D24u), 0x005585C7);  // 005585C1 call [0x00922D24]
    c.ecx = R32(0x921E04u);  // 005585C7 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 005585CD mov edx, [ecx+0x934]
    Push(c, c.ebx);  // 005585D3 push ebx
    Push(c, c.edx);  // 005585D4 push edx
    CallAt(c, R32(0x922D24u), 0x005585DB);  // 005585D5 call [0x00922D24]
    c.eax = R32(0x921E04u);  // 005585DB mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 005585E0 mov ecx, [eax+0x890]
    Push(c, c.ebx);  // 005585E6 push ebx
    Push(c, c.ecx);  // 005585E7 push ecx
    CallAt(c, R32(0x922D24u), 0x005585EE);  // 005585E8 call [0x00922D24]
    c.edx = R32(0x921E04u);  // 005585EE mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 005585F4 mov eax, [edx+0x848]
    Push(c, c.ebx);  // 005585FA push ebx
    Push(c, c.eax);  // 005585FB push eax
    CallAt(c, R32(0x922D24u), 0x00558602);  // 005585FC call [0x00922D24]
    c.eax = R32(0x921E04u);  // 00558602 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00558607 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x860u);  // 0055860D mov eax, [eax+0x860]
    c.esp = c.esp + 0x40u;  // 00558613 add esp, 0x40
    Push(c, c.ecx);  // 00558616 push ecx
    Push(c, c.eax);  // 00558617 push eax
    CallAt(c, R32(0x92268Cu), 0x0055861E);  // 00558618 call [0x0092268C]
    c.eax = R32(0x921E04u);  // 0055861E mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00558623 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x934u);  // 00558629 mov eax, [eax+0x934]
    Push(c, c.ecx);  // 0055862F push ecx
    Push(c, c.eax);  // 00558630 push eax
    CallAt(c, R32(0x92268Cu), 0x00558637);  // 00558631 call [0x0092268C]
    c.eax = R32(0x921E04u);  // 00558637 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0055863C mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x890u);  // 00558642 mov eax, [eax+0x890]
    Push(c, c.ecx);  // 00558648 push ecx
    Push(c, c.eax);  // 00558649 push eax
    CallAt(c, R32(0x92268Cu), 0x00558650);  // 0055864A call [0x0092268C]
    c.eax = R32(0x921E04u);  // 00558650 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00558655 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x848u);  // 0055865B mov eax, [eax+0x848]
    Push(c, c.ecx);  // 00558661 push ecx
    Push(c, c.eax);  // 00558662 push eax
    CallAt(c, R32(0x92268Cu), 0x00558669);  // 00558663 call [0x0092268C]
    c.eax = R32(0x921E04u);  // 00558669 mov eax, [0x00921E04]
    c.esp = c.esp + 0x20u;  // 0055866E add esp, 0x20
    if (c.eax != c.ebx) {  // 00558673 jz 0x0055867A
        c.eax = c.eax + 0x4u;  // 00558675 add eax, 0x04
        goto loc_0055867C;  // 00558678 jmp 0x0055867C
    }
    c.eax = 0u;  // 0055867A xor eax, eax
loc_0055867C:
    c.eax = R32(c.eax);  // 0055867C mov eax, [eax]
    Push(c, 0x5BD86D7Cu);  // 0055867E push 0x5BD86D7C
    Push(c, c.eax);  // 00558683 push eax
    CallAt(c, R32(0x9221A4u), 0x0055868A);  // 00558684 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0055868A add esp, 0x08
    Push(c, 0x8028E8u);  // 0055868D push 0x8028E8
    c.ecx = c.esp + 0x14u;  // 00558692 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0055869B);  // 00558696 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0055869B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0055869F push ecx
    W32(c.esp + 0x64u, 0x4u);  // 005586A0 mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x922494u), 0x005586AE);  // 005586A8 call [0x00922494]
    c.edx = R32(0x921E04u);  // 005586AE mov edx, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 005586B4 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005586B7 lea ecx, [esp+0x10]
    W32(c.edx + 0x854u, c.eax);  // 005586BB mov [edx+0x854], eax
    W32(c.esp + 0x60u, c.esi);  // 005586C1 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x005586CA);  // 005586C5 call 0x0011D640
    c.eax = R32(0x921E04u);  // 005586CA mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x854u);  // 005586CF mov edi, [eax+0x854]
    Push(c, c.ebx);  // 005586D5 push ebx
    Push(c, c.edi);  // 005586D6 push edi
    CallAt(c, R32(0x9224A4u), 0x005586DD);  // 005586D7 call [0x009224A4]
    Push(c, c.edi);  // 005586DD push edi
    CallAt(c, 0x0011E780, 0x005586E3);  // 005586DE call 0x0011E780
    c.esp = c.esp + 0xCu;  // 005586E3 add esp, 0x0C
    Push(c, 0x8028D4u);  // 005586E6 push 0x8028D4
    c.ecx = c.esp + 0x14u;  // 005586EB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005586F4);  // 005586EF call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 005586F4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005586F8 push ecx
    W32(c.esp + 0x64u, 0x5u);  // 005586F9 mov dword ptr [esp+0x64], 0x05
    CallAt(c, R32(0x922494u), 0x00558707);  // 00558701 call [0x00922494]
    c.edx = R32(0x921E04u);  // 00558707 mov edx, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 0055870D add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00558710 lea ecx, [esp+0x10]
    W32(c.edx + 0x900u, c.eax);  // 00558714 mov [edx+0x900], eax
    W32(c.esp + 0x60u, c.esi);  // 0055871A mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00558723);  // 0055871E call 0x0011D640
    c.eax = R32(0x921E04u);  // 00558723 mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x900u);  // 00558728 mov edi, [eax+0x900]
    Push(c, c.ebx);  // 0055872E push ebx
    Push(c, c.edi);  // 0055872F push edi
    CallAt(c, R32(0x9224A4u), 0x00558736);  // 00558730 call [0x009224A4]
    Push(c, c.edi);  // 00558736 push edi
    CallAt(c, 0x0011E780, 0x0055873C);  // 00558737 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0055873C add esp, 0x0C
    Push(c, 0x7FCF40u);  // 0055873F push 0x7FCF40
    c.ecx = c.esp + 0x14u;  // 00558744 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0055874D);  // 00558748 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0055874D mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x60u, 0x6u);  // 00558753 mov dword ptr [esp+0x60], 0x06
    if (ua != ub) {  // 0055875B jz 0x00558762
        c.eax = c.eax + 0x6u;  // 0055875D add eax, 0x06
        goto loc_00558764;  // 00558760 jmp 0x00558764
    }
    c.eax = 0u;  // 00558762 xor eax, eax
loc_00558764:
    Push(c, 0x1u);  // 00558764 push 0x01
    Push(c, c.ebx);  // 00558766 push ebx
    Push(c, c.ebx);  // 00558767 push ebx
    Push(c, 0x5B1AF321u);  // 00558768 push 0x5B1AF321
    Push(c, c.eax);  // 0055876D push eax
    CallAt(c, R32(0x922A30u), 0x00558774);  // 0055876E call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 00558774 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00558777 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0055877B mov ebp, eax
    W32(c.esp + 0x60u, c.esi);  // 0055877D mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00558786);  // 00558781 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00558786 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0055878D jz 0x00558794
        c.ecx = c.eax + 0x4u;  // 0055878F lea ecx, [eax+0x04]
        goto loc_00558796;  // 00558792 jmp 0x00558796
    }
    c.ecx = 0u;  // 00558794 xor ecx, ecx
loc_00558796:
    c.eax = 0x5B1AF321u;  // 00558796 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 0055879B push eax
    Push(c, c.ecx);  // 0055879C push ecx
    c.ecx = R32(c.ecx);  // 0055879D mov ecx, [ecx]
    c.eax = c.esp;  // 0055879F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005587A1 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005587A5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005587AC);  // 005587A7 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005587AC add esp, 0x08
    Push(c, 0x82DDA8u);  // 005587AF push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005587B4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005587BD);  // 005587B8 call 0x0011EB50
    Push(c, 0x804774u);  // 005587BD push 0x804774
    c.ecx = c.esp + 0x14u;  // 005587C2 lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, 0x7u);  // 005587C6 mov dword ptr [esp+0x64], 0x07
    CallAt(c, 0x0011EB50, 0x005587D3);  // 005587CE call 0x0011EB50
    Push(c, c.ebx);  // 005587D3 push ebx
    Push(c, c.ebx);  // 005587D4 push ebx
    c.edx = c.esp + 0x1Cu;  // 005587D5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005587D9 push edx
    c.eax = c.esp + 0x1Cu;  // 005587DA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005587DE push eax
    W8(c.esp + 0x70u, uint8_t(0x8u));  // 005587DF mov byte ptr [esp+0x70], 0x08
    CallAt(c, R32(0x9221D0u), 0x005587EA);  // 005587E4 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005587EA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005587ED lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 005587F1 mov [esp+0x1C], eax
    W8(c.esp + 0x60u, uint8_t(0x7u));  // 005587F5 mov byte ptr [esp+0x60], 0x07
    CallAt(c, 0x0011D640, 0x005587FF);  // 005587FA call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005587FF lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.esi);  // 00558803 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0055880C);  // 00558807 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0055880C push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00558811 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0055881A);  // 00558815 call 0x0011EB50
    Push(c, 0x804758u);  // 0055881A push 0x804758
    c.ecx = c.esp + 0x18u;  // 0055881F lea ecx, [esp+0x18]
    W32(c.esp + 0x64u, 0x9u);  // 00558823 mov dword ptr [esp+0x64], 0x09
    CallAt(c, 0x0011EB50, 0x00558830);  // 0055882B call 0x0011EB50
    Push(c, c.ebx);  // 00558830 push ebx
    Push(c, c.ebx);  // 00558831 push ebx
    c.ecx = c.esp + 0x18u;  // 00558832 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00558836 push ecx
    c.edx = c.esp + 0x20u;  // 00558837 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0055883B push edx
    W8(c.esp + 0x70u, uint8_t(0xAu));  // 0055883C mov byte ptr [esp+0x70], 0x0A
    CallAt(c, R32(0x9221D0u), 0x00558847);  // 00558841 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00558847 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0055884A lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t(0x9u));  // 0055884E mov byte ptr [esp+0x60], 0x09
    CallAt(c, 0x0011D640, 0x00558858);  // 00558853 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00558858 lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 0055885C mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00558865);  // 00558860 call 0x0011D640
    Push(c, 0x7F755Cu);  // 00558865 push 0x7F755C
    c.ecx = c.esp + 0x1Cu;  // 0055886A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00558873);  // 0055886E call 0x0011EB50
    Push(c, 0x803FECu);  // 00558873 push 0x803FEC
    c.ecx = c.esp + 0x14u;  // 00558878 lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, 0xBu);  // 0055887C mov dword ptr [esp+0x64], 0x0B
    CallAt(c, 0x0011EB50, 0x00558889);  // 00558884 call 0x0011EB50
    Push(c, 0x7F782Cu);  // 00558889 push 0x7F782C
    c.ecx = c.esp + 0x18u;  // 0055888E lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0xCu));  // 00558892 mov byte ptr [esp+0x64], 0x0C
    CallAt(c, 0x0011EB50, 0x0055889C);  // 00558897 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0055889C xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 0055889F mov eax, [esp+0x1C]
    LoadSS(c, 1, R32(0x83EF1Cu));  // 005588A3 movss xmm1, dword ptr [0x0083EF1C]
    W8(c.esp + 0x60u, uint8_t(0xDu));  // 005588AB mov byte ptr [esp+0x60], 0x0D
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005588B0 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 005588B6 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005588BC movss [esp+0x48], xmm0
    Push(c, c.eax);  // 005588C2 push eax
    c.ecx = c.esp + 0x50u;  // 005588C3 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005588C7 push ecx
    CallAt(c, R32(0x922AF0u), 0x005588CE);  // 005588C8 call [0x00922AF0]
    c.edx = R32(c.eax);  // 005588CE mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 005588D0 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005588D4 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 005588D7 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 005588DB mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 005588DE mov eax, [0x00921E04]
    W32(c.esp + 0x44u, c.edx);  // 005588E3 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x854u);  // 005588E7 mov eax, [eax+0x854]
    Push(c, c.eax);  // 005588ED push eax
    c.ecx = c.esp + 0x4Cu;  // 005588EE lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005588F2 push ecx
    c.edx = c.esp + 0x44u;  // 005588F3 lea edx, [esp+0x44]
    Push(c, c.edx);  // 005588F7 push edx
    c.eax = c.esp + 0x2Cu;  // 005588F8 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005588FC push eax
    c.ecx = c.esp + 0x28u;  // 005588FD lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00558901 push ecx
    c.edx = c.esp + 0x30u;  // 00558902 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00558906 push edx
    CallAt(c, R32(0x9222FCu), 0x0055890D);  // 00558907 call [0x009222FC]
    c.ecx = R32(0x921E04u);  // 0055890D mov ecx, [0x00921E04]
    W32(c.ecx + 0x924u, c.eax);  // 00558913 mov [ecx+0x924], eax
    c.esp = c.esp + 0x20u;  // 00558919 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 0055891C lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t(0xCu));  // 00558920 mov byte ptr [esp+0x60], 0x0C
    CallAt(c, 0x0011D640, 0x0055892A);  // 00558925 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0055892A lea ecx, [esp+0x10]
    W8(c.esp + 0x60u, uint8_t(0xBu));  // 0055892E mov byte ptr [esp+0x60], 0x0B
    CallAt(c, 0x0011D640, 0x00558938);  // 00558933 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00558938 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.esi);  // 0055893C mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00558945);  // 00558940 call 0x0011D640
    LoadSS(c, 0, R32(0x83EB98u));  // 00558945 movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ecx);  // 0055894D push ecx
    c.eax = c.esp;  // 0055894E mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00558950 movss [eax], xmm0
    W32(c.esp + 0x1Cu, c.esp);  // 00558954 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00558958 push ecx
    c.eax = c.esp;  // 00558959 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 0055895B mov byte ptr [eax], 0x01
    c.edx = R32(0x921E04u);  // 0055895E mov edx, [0x00921E04]
    W32(c.esp + 0x20u, c.esp);  // 00558964 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00558968 push ecx
    c.ecx = R32(c.edx + 0x924u);  // 00558969 mov ecx, [edx+0x924]
    c.eax = c.esp;  // 0055896F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00558971 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00558975 mov [eax], ecx
    CallAt(c, 0x00549E00, 0x0055897C);  // 00558977 call 0x00549E00
    c.edx = R32(0x921E04u);  // 0055897C mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x924u);  // 00558982 mov eax, [edx+0x924]
    c.ecx = c.esp + 0x28u;  // 00558988 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0055898C push ecx
    Push(c, c.eax);  // 0055898D push eax
    CallAt(c, R32(0x92287Cu), 0x00558994);  // 0055898E call [0x0092287C]
    c.edx = R32(0x921E04u);  // 00558994 mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x924u);  // 0055899A mov edi, [edx+0x924]
    Push(c, 0x10u);  // 005589A0 push 0x10
    CallAt(c, R32(0x922928u), 0x005589A8);  // 005589A2 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 005589A8 add esp, 0x18
    if (c.eax != c.ebx) {  // 005589AD jz 0x005589C4
        W32(c.eax, 0x7F4A1Cu);  // 005589AF mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x539820u);  // 005589B5 mov dword ptr [eax+0x04], 0x539820
        W32(c.eax + 0x8u, c.edi);  // 005589BC mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 005589BF mov [eax+0x0C], ebx
        goto loc_005589C6;  // 005589C2 jmp 0x005589C6
    }
    c.eax = 0u;  // 005589C4 xor eax, eax
loc_005589C6:
    Push(c, c.ebx);  // 005589C6 push ebx
    Push(c, c.eax);  // 005589C7 push eax
    Push(c, c.edi);  // 005589C8 push edi
    Push(c, c.ebx);  // 005589C9 push ebx
    Push(c, c.ebx);  // 005589CA push ebx
    Push(c, c.ebx);  // 005589CB push ebx
    CallAt(c, R32(0x92216Cu), 0x005589D2);  // 005589CC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005589D2 add esp, 0x18
    Push(c, 0x803B60u);  // 005589D5 push 0x803B60
    c.ecx = c.esp + 0x1Cu;  // 005589DA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005589E3);  // 005589DE call 0x0011EB50
    Push(c, c.ebx);  // 005589E3 push ebx
    Push(c, c.ebx);  // 005589E4 push ebx
    Push(c, c.ebx);  // 005589E5 push ebx
    c.eax = c.esp + 0x24u;  // 005589E6 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005589EA push 0xD786B4C
    Push(c, c.eax);  // 005589EF push eax
    W32(c.esp + 0x74u, 0xEu);  // 005589F0 mov dword ptr [esp+0x74], 0x0E
    CallAt(c, R32(0x9221C4u), 0x005589FE);  // 005589F8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005589FE add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00558A01 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00558A05 mov edi, eax
    W32(c.esp + 0x60u, c.esi);  // 00558A07 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00558A10);  // 00558A0B call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 00558A10 lea ecx, [esp+0x4C]
    Push(c, c.edi);  // 00558A14 push edi
    Push(c, c.ecx);  // 00558A15 push ecx
    CallAt(c, R32(0x922BA0u), 0x00558A1C);  // 00558A16 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00558A1C mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00558A1E movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x48u, c.edx);  // 00558A26 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 00558A2A mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 00558A2D mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00558A31 mov edx, [eax+0x08]
    c.eax = c.esp + 0x48u;  // 00558A34 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00558A38 push eax
    c.ecx = c.esp + 0x40u;  // 00558A39 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00558A3D push ecx
    W32(c.esp + 0x58u, c.edx);  // 00558A3E mov [esp+0x58], edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00558A42 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00558A48 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00558A4E movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922290u), 0x00558A5A);  // 00558A54 call [0x00922290]
    c.edx = c.esp + 0x5Cu;  // 00558A5A lea edx, [esp+0x5C]
    Push(c, c.edi);  // 00558A5E push edi
    Push(c, c.edx);  // 00558A5F push edx
    CallAt(c, R32(0x922B20u), 0x00558A66);  // 00558A60 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00558A66 mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 00558A68 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 00558A6C mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 00558A6F push 0x450CA000
    c.ecx = c.esp + 0x5Cu;  // 00558A74 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00558A78 push ecx
    W32(c.esp + 0x64u, c.edx);  // 00558A79 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 00558A7D mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 00558A80 push 0x40000000
    Push(c, 0x3EB851ECu);  // 00558A85 push 0x3EB851EC
    W32(c.esp + 0x70u, c.eax);  // 00558A8A mov [esp+0x70], eax
    CallAt(c, R32(0x922444u), 0x00558A94);  // 00558A8E call [0x00922444]
    c.esp = c.esp + 0x28u;  // 00558A94 add esp, 0x28
    Push(c, 0x803B98u);  // 00558A97 push 0x803B98
    c.ecx = c.esp + 0x1Cu;  // 00558A9C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00558AA5);  // 00558AA0 call 0x0011EB50
    c.edx = R32(c.esp + 0x34u);  // 00558AA5 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 00558AA9 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 00558AAD mov ecx, [esp+0x3C]
    Push(c, c.ebx);  // 00558AB1 push ebx
    W32(c.esp + 0x44u, c.edx);  // 00558AB2 mov [esp+0x44], edx
    Push(c, c.ebx);  // 00558AB6 push ebx
    c.edx = c.esp + 0x48u;  // 00558AB7 lea edx, [esp+0x48]
    W32(c.esp + 0x4Cu, c.eax);  // 00558ABB mov [esp+0x4C], eax
    Push(c, c.edx);  // 00558ABF push edx
    c.eax = c.esp + 0x24u;  // 00558AC0 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00558AC4 push eax
    Push(c, c.edi);  // 00558AC5 push edi
    W32(c.esp + 0x74u, 0xFu);  // 00558AC6 mov dword ptr [esp+0x74], 0x0F
    W32(c.esp + 0x5Cu, c.ecx);  // 00558ACE mov [esp+0x5C], ecx
    CallAt(c, R32(0x9221E0u), 0x00558AD8);  // 00558AD2 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 00558AD8 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00558ADB lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.esi);  // 00558ADF mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00558AE8);  // 00558AE3 call 0x0011D640
    Push(c, 0x802C68u);  // 00558AE8 push 0x802C68
    c.ecx = c.esp + 0x1Cu;  // 00558AED lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00558AF6);  // 00558AF1 call 0x0011EB50
    Push(c, c.ebx);  // 00558AF6 push ebx
    Push(c, c.ebx);  // 00558AF7 push ebx
    Push(c, c.ebx);  // 00558AF8 push ebx
    c.ecx = c.esp + 0x24u;  // 00558AF9 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00558AFD push ecx
    Push(c, c.edi);  // 00558AFE push edi
    W32(c.esp + 0x74u, 0x10u);  // 00558AFF mov dword ptr [esp+0x74], 0x10
    CallAt(c, R32(0x9221DCu), 0x00558B0D);  // 00558B07 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00558B0D add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00558B10 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.esi);  // 00558B14 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00558B1D);  // 00558B18 call 0x0011D640
    Push(c, c.ebx);  // 00558B1D push ebx
    Push(c, 0xF95C2FCFu);  // 00558B1E push 0xF95C2FCF
    Push(c, c.ebp);  // 00558B23 push ebp
    CallAt(c, R32(0x922A34u), 0x00558B2A);  // 00558B24 call [0x00922A34]
    c.edx = R32(0x921E04u);  // 00558B2A mov edx, [0x00921E04]
    c.esp = c.esp + 0xCu;  // 00558B30 add esp, 0x0C
    Push(c, 0x803B48u);  // 00558B33 push 0x803B48
    c.ecx = c.esp + 0x1Cu;  // 00558B38 lea ecx, [esp+0x1C]
    W8(c.edx + 0x930u, uint8_t((c.ebx & 0xFF)));  // 00558B3C mov byte ptr [edx+0x930], bl
    CallAt(c, 0x0011EB50, 0x00558B47);  // 00558B42 call 0x0011EB50
    Push(c, c.ebx);  // 00558B47 push ebx
    Push(c, c.ebx);  // 00558B48 push ebx
    Push(c, c.ebx);  // 00558B49 push ebx
    c.eax = c.esp + 0x24u;  // 00558B4A lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00558B4E push 0xD786B4C
    Push(c, c.eax);  // 00558B53 push eax
    W32(c.esp + 0x74u, 0x11u);  // 00558B54 mov dword ptr [esp+0x74], 0x11
    CallAt(c, R32(0x9221C4u), 0x00558B62);  // 00558B5C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00558B62 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00558B65 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00558B69 mov edi, eax
    W32(c.esp + 0x60u, c.esi);  // 00558B6B mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00558B74);  // 00558B6F call 0x0011D640
    Push(c, c.ecx);  // 00558B74 push ecx
    c.eax = c.esp;  // 00558B75 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00558B77 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00558B7B mov [eax], edi
    CallAt(c, 0x0019B940, 0x00558B82);  // 00558B7D call 0x0019B940
    Push(c, c.edi);  // 00558B82 push edi
    CallAt(c, R32(0x922570u), 0x00558B89);  // 00558B83 call [0x00922570]
    c.esp = c.esp + 0x8u;  // 00558B89 add esp, 0x08
    W32(c.esp + 0x28u, c.ebx);  // 00558B8C mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00558B90 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00558B94 mov [esp+0x30], ebx
    Push(c, 0x8046BCu);  // 00558B98 push 0x8046BC
    c.ecx = c.esp + 0x1Cu;  // 00558B9D lea ecx, [esp+0x1C]
    W32(c.esp + 0x64u, 0x12u);  // 00558BA1 mov dword ptr [esp+0x64], 0x12
    CallAt(c, 0x0011EB50, 0x00558BAE);  // 00558BA9 call 0x0011EB50
    Push(c, c.ebx);  // 00558BAE push ebx
    c.ecx = c.esp + 0x2Cu;  // 00558BAF lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00558BB3 push ecx
    c.eax = 0x2D36ED4Eu;  // 00558BB4 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00558BB9 push eax
    c.edx = c.esp + 0x24u;  // 00558BBA lea edx, [esp+0x24]
    Push(c, c.edx);  // 00558BBE push edx
    W8(c.esp + 0x70u, uint8_t(0x13u));  // 00558BBF mov byte ptr [esp+0x70], 0x13
    CallAt(c, 0x0011F5D0, 0x00558BC9);  // 00558BC4 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00558BC9 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00558BCC lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0x12u));  // 00558BD0 mov byte ptr [esp+0x60], 0x12
    CallAt(c, 0x0011D640, 0x00558BDA);  // 00558BD5 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 00558BDA mov ecx, [esp+0x30]
    c.eax = 0u;  // 00558BDE xor eax, eax
    c.edi = 0u;  // 00558BE0 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00558BE4 setnle al
    if (c.eax == c.ebx) goto loc_00558C38;  // 00558BE9 jz 0x00558C38
    goto loc_00558BF0;  // 00558BEB jmp 0x00558BF0
loc_00558BF0:
    if (c.edi < c.ecx) {  // 00558BF2 jnb 0x00558BFD
        c.eax = R32(c.esp + 0x28u);  // 00558BF4 mov eax, [esp+0x28]
        c.eax = c.eax + c.edi * 4;  // 00558BF8 lea eax, [eax+edi*4]
        goto loc_00558C15;  // 00558BFB jmp 0x00558C15
    }
    c.eax = c.edi + 0x1u;  // 00558BFD lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00558C00 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00558C03 push ecx
    Push(c, c.eax);  // 00558C04 push eax
    c.ecx = c.esp + 0x30u;  // 00558C05 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00558C0E);  // 00558C09 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 00558C0E mov edx, [esp+0x28]
    c.eax = c.edx + c.edi * 4;  // 00558C12 lea eax, [edx+edi*4]
loc_00558C15:
    c.eax = R32(c.eax);  // 00558C15 mov eax, [eax]
    Push(c, c.ecx);  // 00558C17 push ecx
    c.ecx = c.esp;  // 00558C18 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00558C1A mov [esp+0x28], esp
    W32(c.ecx, c.eax);  // 00558C1E mov [ecx], eax
    CallAt(c, 0x0019B940, 0x00558C25);  // 00558C20 call 0x0019B940
    c.ecx = R32(c.esp + 0x34u);  // 00558C25 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00558C29 add esp, 0x04
    c.edi = c.edi + 1u;  // 00558C2C inc edi
    c.eax = 0u;  // 00558C2D xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 00558C31 setl al
    if (c.eax != c.ebx) goto loc_00558BF0;  // 00558C36 jnz 0x00558BF0
loc_00558C38:
    Push(c, 0x80469Cu);  // 00558C38 push 0x80469C
    c.ecx = c.esp + 0x1Cu;  // 00558C3D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00558C46);  // 00558C41 call 0x0011EB50
    Push(c, c.ebx);  // 00558C46 push ebx
    Push(c, c.ebx);  // 00558C47 push ebx
    Push(c, c.ebx);  // 00558C48 push ebx
    c.ecx = c.esp + 0x24u;  // 00558C49 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00558C4D push 0xD786B4C
    Push(c, c.ecx);  // 00558C52 push ecx
    W8(c.esp + 0x74u, uint8_t(0x14u));  // 00558C53 mov byte ptr [esp+0x74], 0x14
    CallAt(c, R32(0x9221C4u), 0x00558C5E);  // 00558C58 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00558C5E add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00558C61 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00558C65 mov edi, eax
    W8(c.esp + 0x60u, uint8_t(0x12u));  // 00558C67 mov byte ptr [esp+0x60], 0x12
    CallAt(c, 0x0011D640, 0x00558C71);  // 00558C6C call 0x0011D640
    Push(c, 0xCu);  // 00558C71 push 0x0C
    CallAt(c, R32(0x922928u), 0x00558C79);  // 00558C73 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00558C79 add esp, 0x04
    if (c.eax != c.ebx) {  // 00558C7E jz 0x00558C92
        W32(c.eax, 0x7F5BA0u);  // 00558C80 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B4E40u);  // 00558C86 mov dword ptr [eax+0x04], 0x1B4E40
        W32(c.eax + 0x8u, c.edi);  // 00558C8D mov [eax+0x08], edi
        goto loc_00558C94;  // 00558C90 jmp 0x00558C94
    }
    c.eax = 0u;  // 00558C92 xor eax, eax
loc_00558C94:
    Push(c, c.ebx);  // 00558C94 push ebx
    Push(c, c.eax);  // 00558C95 push eax
    Push(c, c.edi);  // 00558C96 push edi
    Push(c, c.ebx);  // 00558C97 push ebx
    Push(c, c.ebx);  // 00558C98 push ebx
    Push(c, c.ebx);  // 00558C99 push ebx
    CallAt(c, R32(0x92216Cu), 0x00558CA0);  // 00558C9A call [0x0092216C]
    c.edx = R32(0x921E04u);  // 00558CA0 mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x860u);  // 00558CA6 mov edi, [edx+0x860]
    Push(c, 0xCu);  // 00558CAC push 0x0C
    CallAt(c, R32(0x922928u), 0x00558CB4);  // 00558CAE call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00558CB4 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    c.ebp = 0x539AA0u;  // 00558CB9 mov ebp, 0x539AA0
    if (ua != ub) {  // 00558CBE jz 0x00558CCE
        W32(c.eax, 0x7F5BA0u);  // 00558CC0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00558CC6 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 00558CC9 mov [eax+0x08], edi
        goto loc_00558CD0;  // 00558CCC jmp 0x00558CD0
    }
    c.eax = 0u;  // 00558CCE xor eax, eax
loc_00558CD0:
    Push(c, c.ebx);  // 00558CD0 push ebx
    Push(c, c.eax);  // 00558CD1 push eax
    Push(c, c.edi);  // 00558CD2 push edi
    Push(c, c.ebx);  // 00558CD3 push ebx
    Push(c, c.ebx);  // 00558CD4 push ebx
    Push(c, c.ebx);  // 00558CD5 push ebx
    CallAt(c, R32(0x92216Cu), 0x00558CDC);  // 00558CD6 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00558CDC mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x934u);  // 00558CE1 mov edi, [eax+0x934]
    Push(c, 0xCu);  // 00558CE7 push 0x0C
    CallAt(c, R32(0x922928u), 0x00558CEF);  // 00558CE9 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00558CEF add esp, 0x1C
    if (c.eax != c.ebx) {  // 00558CF4 jz 0x00558D04
        W32(c.eax, 0x7F5BA0u);  // 00558CF6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00558CFC mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 00558CFF mov [eax+0x08], edi
        goto loc_00558D06;  // 00558D02 jmp 0x00558D06
    }
    c.eax = 0u;  // 00558D04 xor eax, eax
loc_00558D06:
    Push(c, c.ebx);  // 00558D06 push ebx
    Push(c, c.eax);  // 00558D07 push eax
    Push(c, c.edi);  // 00558D08 push edi
    Push(c, c.ebx);  // 00558D09 push ebx
    Push(c, c.ebx);  // 00558D0A push ebx
    Push(c, c.ebx);  // 00558D0B push ebx
    CallAt(c, R32(0x92216Cu), 0x00558D12);  // 00558D0C call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 00558D12 mov ecx, [0x00921E04]
    c.edi = R32(c.ecx + 0x890u);  // 00558D18 mov edi, [ecx+0x890]
    Push(c, 0xCu);  // 00558D1E push 0x0C
    CallAt(c, R32(0x922928u), 0x00558D26);  // 00558D20 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00558D26 add esp, 0x1C
    if (c.eax != c.ebx) {  // 00558D2B jz 0x00558D3B
        W32(c.eax, 0x7F5BA0u);  // 00558D2D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00558D33 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 00558D36 mov [eax+0x08], edi
        goto loc_00558D3D;  // 00558D39 jmp 0x00558D3D
    }
    c.eax = 0u;  // 00558D3B xor eax, eax
loc_00558D3D:
    Push(c, c.ebx);  // 00558D3D push ebx
    Push(c, c.eax);  // 00558D3E push eax
    Push(c, c.edi);  // 00558D3F push edi
    Push(c, c.ebx);  // 00558D40 push ebx
    Push(c, c.ebx);  // 00558D41 push ebx
    Push(c, c.ebx);  // 00558D42 push ebx
    CallAt(c, R32(0x92216Cu), 0x00558D49);  // 00558D43 call [0x0092216C]
    c.edx = R32(0x921E04u);  // 00558D49 mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x848u);  // 00558D4F mov edi, [edx+0x848]
    Push(c, 0xCu);  // 00558D55 push 0x0C
    CallAt(c, R32(0x922928u), 0x00558D5D);  // 00558D57 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00558D5D add esp, 0x1C
    if (c.eax != c.ebx) {  // 00558D62 jz 0x00558D72
        W32(c.eax, 0x7F5BA0u);  // 00558D64 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00558D6A mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 00558D6D mov [eax+0x08], edi
        goto loc_00558D74;  // 00558D70 jmp 0x00558D74
    }
    c.eax = 0u;  // 00558D72 xor eax, eax
loc_00558D74:
    Push(c, c.ebx);  // 00558D74 push ebx
    Push(c, c.eax);  // 00558D75 push eax
    Push(c, c.edi);  // 00558D76 push edi
    Push(c, c.ebx);  // 00558D77 push ebx
    Push(c, c.ebx);  // 00558D78 push ebx
    Push(c, c.ebx);  // 00558D79 push ebx
    CallAt(c, R32(0x92216Cu), 0x00558D80);  // 00558D7A call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00558D80 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00558D85 add esp, 0x18
    if (c.eax != c.ebx) {  // 00558D8A jz 0x00558D91
        c.eax = c.eax + 0x4u;  // 00558D8C add eax, 0x04
        goto loc_00558D93;  // 00558D8F jmp 0x00558D93
    }
    c.eax = 0u;  // 00558D91 xor eax, eax
loc_00558D93:
    c.edi = R32(c.eax);  // 00558D93 mov edi, [eax]
    Push(c, 0xCu);  // 00558D95 push 0x0C
    CallAt(c, R32(0x922928u), 0x00558D9D);  // 00558D97 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00558D9D add esp, 0x04
    if (c.eax != c.ebx) {  // 00558DA2 jz 0x00558DB6
        W32(c.eax, 0x7F5BA0u);  // 00558DA4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x555EA0u);  // 00558DAA mov dword ptr [eax+0x04], 0x555EA0
        W32(c.eax + 0x8u, c.edi);  // 00558DB1 mov [eax+0x08], edi
        goto loc_00558DB8;  // 00558DB4 jmp 0x00558DB8
    }
    c.eax = 0u;  // 00558DB6 xor eax, eax
loc_00558DB8:
    Push(c, c.ebx);  // 00558DB8 push ebx
    Push(c, c.eax);  // 00558DB9 push eax
    Push(c, c.edi);  // 00558DBA push edi
    Push(c, c.ebx);  // 00558DBB push ebx
    Push(c, c.ebx);  // 00558DBC push ebx
    Push(c, c.ebx);  // 00558DBD push ebx
    CallAt(c, R32(0x92216Cu), 0x00558DC4);  // 00558DBE call [0x0092216C]
    Push(c, 0x40800000u);  // 00558DC4 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00558DCE);  // 00558DC9 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00558DCE mov eax, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 00558DD3 add esp, 0x1C
    if (c.eax != c.ebx) {  // 00558DD8 jz 0x00558DDF
        c.edi = c.eax + 0x4u;  // 00558DDA lea edi, [eax+0x04]
        goto loc_00558DE1;  // 00558DDD jmp 0x00558DE1
    }
    c.edi = 0u;  // 00558DDF xor edi, edi
loc_00558DE1:
    Push(c, 0x802C4Cu);  // 00558DE1 push 0x802C4C
    c.ecx = c.esp + 0x28u;  // 00558DE6 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00558DEF);  // 00558DEA call 0x0011EB50
    c.edx = R32(c.edi);  // 00558DEF mov edx, [edi]
    c.ecx = c.esp + 0x18u;  // 00558DF1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00558DF5 push ecx
    Push(c, c.eax);  // 00558DF6 push eax
    Push(c, c.ecx);  // 00558DF7 push ecx
    c.eax = c.esp;  // 00558DF8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00558DFA mov [esp+0x20], esp
    Push(c, 0x5335F0u);  // 00558DFE push 0x5335F0
    Push(c, c.ebx);  // 00558E03 push ebx
    Push(c, c.ebx);  // 00558E04 push ebx
    Push(c, c.ebx);  // 00558E05 push ebx
    Push(c, c.ebx);  // 00558E06 push ebx
    W8(c.esp + 0x80u, uint8_t(0x15u));  // 00558E07 mov byte ptr [esp+0x80], 0x15
    W32(c.esp + 0x38u, 0x99u);  // 00558E0F mov dword ptr [esp+0x38], 0x99
    W32(c.eax, c.edx);  // 00558E17 mov [eax], edx
    CallAt(c, 0x004B0950, 0x00558E1E);  // 00558E19 call 0x004B0950
    c.esp = c.esp + 0x20u;  // 00558E1E add esp, 0x20
    c.ecx = c.esp + 0x24u;  // 00558E21 lea ecx, [esp+0x24]
    W8(c.esp + 0x60u, uint8_t(0x12u));  // 00558E25 mov byte ptr [esp+0x60], 0x12
    CallAt(c, 0x0011D640, 0x00558E2F);  // 00558E2A call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 00558E2F mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x60u, c.esi);  // 00558E35 mov [esp+0x60], esi
    if (ua != ub) {  // 00558E39 jz 0x00558E44
        Push(c, c.eax);  // 00558E3B push eax
        CallAt(c, 0x002F5E10, 0x00558E41);  // 00558E3C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00558E41 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x58u);  // 00558E44 mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 00558E48 pop edi
    c.esi = Pop(c);  // 00558E49 pop esi
    c.ebp = Pop(c);  // 00558E4A pop ebp
    W32(c.fs_base, c.ecx);  // 00558E4B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00558E52 pop ebx
    c.esp = c.esp + 0x54u;  // 00558E53 add esp, 0x54
    return Ret(c);  // 00558E56 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005479F9) { decomp::BroLvl_kasserine_HidingFromTank_WaitTillLoop_5479F9(ctx); }
DECOMP_FUNC(00548740) { decomp::BroLvl_kasserine_WaitNotifyLoop_548740(ctx); }
DECOMP_FUNC(005580D0) { decomp::BroLvl_kasserine_Ev06SquadAndTanks_WaitNotifyLoop_5580D0(ctx); }
