// script / PROLOGUE mission section, agent 2 round 43: prologue level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_prologue_EndOn_ScrIface_Jump9E8_tag_driver (00423240): calls the script interface's Scr_EndOn (2 times), ScrIface_Jump9E8 ("tag_driver", "tag_passenger", "tag_passenger2"), ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, Scr_WaitFrames; in an SEH frame, its script strings released
void BroLvl_prologue_EndOn_ScrIface_Jump9E8_tag_driver(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00423240 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00423246 push 0xFFFFFFFF
    Push(c, 0x33B699u);  // 00423248 push 0x33B699
    Push(c, c.eax);  // 0042324D push eax
    W32(c.fs_base, c.esp);  // 0042324E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x16Cu;  // 00423255 sub esp, 0x16C
    Push(c, c.ebx);  // 0042325B push ebx
    Push(c, c.ebp);  // 0042325C push ebp
    Push(c, c.esi);  // 0042325D push esi
    c.esi = R32(c.esp + 0x18Cu);  // 0042325E mov esi, [esp+0x18C]
    Push(c, c.edi);  // 00423265 push edi
    Push(c, 0x485DE552u);  // 00423266 push 0x485DE552
    Push(c, c.esi);  // 0042326B push esi
    CallAt(c, R32(0x922188u), 0x00423272);  // 0042326C call [0x00922188]
    c.eax = R32(0x921CBCu);  // 00423272 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00423277 add esp, 0x08
    if (c.eax != 0) {  // 0042327C jz 0x00423283
        c.eax = c.eax + 0x4u;  // 0042327E add eax, 0x04
        goto loc_00423285;  // 00423281 jmp 0x00423285
    }
    c.eax = 0u;  // 00423283 xor eax, eax
loc_00423285:
    c.eax = R32(c.eax);  // 00423285 mov eax, [eax]
    Push(c, 0x4D5785FDu);  // 00423287 push 0x4D5785FD
    Push(c, c.eax);  // 0042328C push eax
    CallAt(c, R32(0x922188u), 0x00423293);  // 0042328D call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00423293 add esp, 0x08
    Push(c, 0x0u);  // 00423296 push 0x00
    c.ecx = c.esp + 0x14u;  // 00423298 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x004232A1);  // 0042329C call 0x0011D5D0
    c.eax = R32(c.esp + 0x194u);  // 004232A1 mov eax, [esp+0x194]
    ua = c.eax; ub = 0xF1BB6FDu;
    W32(c.esp + 0x184u, 0x0u);  // 004232AD mov dword ptr [esp+0x184], 0x00
    c.ecx = c.esp + 0x10u;  // 004232B8 lea ecx, [esp+0x10]
    if (ua == ub) {  // 004232BC jnz 0x004232FC
        Push(c, 0x7F5C28u);  // 004232BE push 0x7F5C28
        CallAt(c, 0x0011DD20, 0x004232C8);  // 004232C3 call 0x0011DD20
        c.ecx = R32(0x8C5914u);  // 004232C8 mov ecx, [0x008C5914]
        c.eax = R32(0x8C5920u);  // 004232CE mov eax, [0x008C5920]
        c.edx = R32(0x8C5944u);  // 004232D3 mov edx, [0x008C5944]
        c.ebp = R32(0x8C58FCu);  // 004232D9 mov ebp, [0x008C58FC]
        W32(c.esp + 0x1Cu, c.ecx);  // 004232DF mov [esp+0x1C], ecx
        c.ecx = R32(0x8C5950u);  // 004232E3 mov ecx, [0x008C5950]
        W32(c.esp + 0x28u, c.eax);  // 004232E9 mov [esp+0x28], eax
        c.eax = R32(0x8C5938u);  // 004232ED mov eax, [0x008C5938]
        W32(c.esp + 0x24u, c.edx);  // 004232F2 mov [esp+0x24], edx
        W32(c.esp + 0x18u, c.ecx);  // 004232F6 mov [esp+0x18], ecx
        goto loc_00423371;  // 004232FA jmp 0x00423371
    }
    if (c.eax == 0x517103C1u) {  // 00423301 jnz 0x00423345
        Push(c, 0x7F5C18u);  // 00423303 push 0x7F5C18
        CallAt(c, 0x0011DD20, 0x0042330D);  // 00423308 call 0x0011DD20
        c.edx = R32(0x8C59A4u);  // 0042330D mov edx, [0x008C59A4]
        c.eax = R32(0x8C5998u);  // 00423313 mov eax, [0x008C5998]
        c.ecx = R32(0x8C59C8u);  // 00423318 mov ecx, [0x008C59C8]
        c.ebp = R32(0x8C5980u);  // 0042331E mov ebp, [0x008C5980]
        W32(c.esp + 0x28u, c.edx);  // 00423324 mov [esp+0x28], edx
        c.edx = R32(0x8C59BCu);  // 00423328 mov edx, [0x008C59BC]
        W32(c.esp + 0x1Cu, c.eax);  // 0042332E mov [esp+0x1C], eax
        c.eax = R32(0x8C59D4u);  // 00423332 mov eax, [0x008C59D4]
        W32(c.esp + 0x24u, c.ecx);  // 00423337 mov [esp+0x24], ecx
        W32(c.esp + 0x20u, c.edx);  // 0042333B mov [esp+0x20], edx
        W32(c.esp + 0x18u, c.eax);  // 0042333F mov [esp+0x18], eax
        goto loc_00423375;  // 00423343 jmp 0x00423375
    }
    if (c.eax != 0x2E207818u) goto loc_00423B22;  // 0042334A jnz 0x00423B22
    Push(c, 0x7F5C08u);  // 00423350 push 0x7F5C08
    CallAt(c, 0x0011DD20, 0x0042335A);  // 00423355 call 0x0011DD20
    c.eax = R32(0x8C5968u);  // 0042335A mov eax, [0x008C5968]
    c.ebp = c.eax;  // 0042335F mov ebp, eax
    W32(c.esp + 0x28u, c.eax);  // 00423361 mov [esp+0x28], eax
    W32(c.esp + 0x1Cu, c.eax);  // 00423365 mov [esp+0x1C], eax
    W32(c.esp + 0x24u, c.eax);  // 00423369 mov [esp+0x24], eax
    W32(c.esp + 0x18u, c.eax);  // 0042336D mov [esp+0x18], eax
loc_00423371:
    W32(c.esp + 0x20u, c.eax);  // 00423371 mov [esp+0x20], eax
loc_00423375:
    c.edi = R32(c.esp + 0x18Cu);  // 00423375 mov edi, [esp+0x18C]
    c.esp = c.esp;  // 0042337C lea esp, [esp]
loc_00423380:
    Push(c, c.esi);  // 00423380 push esi
    CallAt(c, 0x0011DB20, 0x00423386);  // 00423381 call 0x0011DB20
    c.ebx = c.eax;  // 00423386 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00423388 add esp, 0x04
    if (c.ebx == 0) {  // 0042338D jnz 0x00423394
        c.ebx = 0x922E94u;  // 0042338F mov ebx, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00423394 push 0xF895A04C
    c.ecx = c.ebx;  // 00423399 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x004233A0);  // 0042339B call 0x0011DB70
    if (c.eax == 0) {  // 004233A2 jnz 0x004233B6
        c.eax = R32(0x922EB4u);  // 004233A4 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 004233A9 push eax
        Push(c, 0xF895A04Cu);  // 004233AA push 0xF895A04C
        c.ecx = c.ebx;  // 004233AF mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x004233B6);  // 004233B1 call 0x0011EA10
    }
    if (R32(c.eax) != 0xE2AAA9BEu) goto loc_004234E9;  // 004233BC jnz 0x004234E9
loc_004233C2:
    Push(c, c.esi);  // 004233C2 push esi
    CallAt(c, 0x0011DB20, 0x004233C8);  // 004233C3 call 0x0011DB20
    c.ebx = c.eax;  // 004233C8 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 004233CA add esp, 0x04
    if (c.ebx == 0) {  // 004233CF jnz 0x004233D6
        c.ebx = 0x922E94u;  // 004233D1 mov ebx, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 004233D6 push 0xF895A04C
    c.ecx = c.ebx;  // 004233DB mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x004233E2);  // 004233DD call 0x0011DB70
    if (c.eax == 0) {  // 004233E4 jnz 0x004233F8
        c.eax = R32(0x922EB4u);  // 004233E6 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 004233EB push eax
        Push(c, 0xF895A04Cu);  // 004233EC push 0xF895A04C
        c.ecx = c.ebx;  // 004233F1 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x004233F8);  // 004233F3 call 0x0011EA10
    }
    if (R32(c.eax) != 0xE2AAA9BEu) goto loc_00423380;  // 004233FE jnz 0x00423380
    LoadSS(c, 0, R32(0x922EB8u));  // 00423400 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x10u;  // 00423408 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0042340C push ecx
    c.edx = c.esp + 0x84u;  // 0042340D lea edx, [esp+0x84]
    Push(c, c.edx);  // 00423414 push edx
    Push(c, c.esi);  // 00423415 push esi
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 00423416 movss [esp+0x8C], xmm0
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0042341F movss [esp+0x90], xmm0
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00423428 movss [esp+0x94], xmm0
    CallAt(c, R32(0x922620u), 0x00423437);  // 00423431 call [0x00922620]
    c.eax = R32(c.esp + 0x8Cu);  // 00423437 mov eax, [esp+0x8C]
    c.ecx = R32(c.esp + 0x90u);  // 0042343E mov ecx, [esp+0x90]
    LoadSS(c, 0, R32(0x922EB8u));  // 00423445 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x94u);  // 0042344D mov edx, [esp+0x94]
    W32(c.esp + 0xE0u, c.eax);  // 00423454 mov [esp+0xE0], eax
    c.eax = c.esp + 0x1Cu;  // 0042345B lea eax, [esp+0x1C]
    W32(c.esp + 0xE4u, c.ecx);  // 0042345F mov [esp+0xE4], ecx
    Push(c, c.eax);  // 00423466 push eax
    c.ecx = c.esp + 0x54u;  // 00423467 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0042346B push ecx
    Push(c, c.esi);  // 0042346C push esi
    W32(c.esp + 0xF4u, c.edx);  // 0042346D mov [esp+0xF4], edx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00423474 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0042347A movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00423480 movss [esp+0x64], xmm0
    CallAt(c, R32(0x92261Cu), 0x0042348C);  // 00423486 call [0x0092261C]
    c.edx = R32(c.esp + 0x5Cu);  // 0042348C mov edx, [esp+0x5C]
    c.eax = R32(c.esp + 0x60u);  // 00423490 mov eax, [esp+0x60]
    c.ecx = R32(c.esp + 0x64u);  // 00423494 mov ecx, [esp+0x64]
    Push(c, c.ebp);  // 00423498 push ebp
    W32(c.esp + 0x108u, c.edx);  // 00423499 mov [esp+0x108], edx
    c.edx = c.esp + 0xF0u;  // 004234A0 lea edx, [esp+0xF0]
    Push(c, c.edx);  // 004234A7 push edx
    W32(c.esp + 0x110u, c.eax);  // 004234A8 mov [esp+0x110], eax
    c.eax = c.esp + 0x10Cu;  // 004234AF lea eax, [esp+0x10C]
    Push(c, c.eax);  // 004234B6 push eax
    Push(c, 0x54E3B2B6u);  // 004234B7 push 0x54E3B2B6
    Push(c, c.edi);  // 004234BC push edi
    W32(c.esp + 0x120u, c.ecx);  // 004234BD mov [esp+0x120], ecx
    CallAt(c, R32(0x9224C0u), 0x004234CA);  // 004234C4 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 004234CA add esp, 0x2C
    c.eax = 0x54E3B2B6u;  // 004234CD mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004234D2 push eax
    Push(c, c.ecx);  // 004234D3 push ecx
    c.eax = c.esp;  // 004234D4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004234D6 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 004234DA mov [eax], edi
    CallAt(c, 0x0011E570, 0x004234E1);  // 004234DC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004234E1 add esp, 0x08
    goto loc_004233C2;  // 004234E4 jmp 0x004233C2
loc_004234E9:
    Push(c, c.esi);  // 004234E9 push esi
    CallAt(c, 0x0011DB20, 0x004234EF);  // 004234EA call 0x0011DB20
    c.ebx = c.eax;  // 004234EF mov ebx, eax
    c.esp = c.esp + 0x4u;  // 004234F1 add esp, 0x04
    if (c.ebx == 0) {  // 004234F6 jnz 0x004234FD
        c.ebx = 0x922E94u;  // 004234F8 mov ebx, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 004234FD push 0xF895A04C
    c.ecx = c.ebx;  // 00423502 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00423509);  // 00423504 call 0x0011DB70
    if (c.eax == 0) {  // 0042350B jnz 0x0042351F
        c.eax = R32(0x922EB4u);  // 0042350D mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00423512 push eax
        Push(c, 0xF895A04Cu);  // 00423513 push 0xF895A04C
        c.ecx = c.ebx;  // 00423518 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0042351F);  // 0042351A call 0x0011EA10
    }
    if (R32(c.eax) != 0x6DCBB51Fu) goto loc_004237E9;  // 00423525 jnz 0x004237E9
    LoadSS(c, 0, R32(0x922EB8u));  // 0042352B movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x10u;  // 00423533 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00423537 push ecx
    c.edx = c.esp + 0x90u;  // 00423538 lea edx, [esp+0x90]
    Push(c, c.edx);  // 0042353F push edx
    Push(c, c.esi);  // 00423540 push esi
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 00423541 movss [esp+0x98], xmm0
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 0042354A movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 00423553 movss [esp+0xA0], xmm0
    CallAt(c, R32(0x922620u), 0x00423562);  // 0042355C call [0x00922620]
    c.eax = R32(c.esp + 0x98u);  // 00423562 mov eax, [esp+0x98]
    c.ecx = R32(c.esp + 0x9Cu);  // 00423569 mov ecx, [esp+0x9C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00423570 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0xA0u);  // 00423578 mov edx, [esp+0xA0]
    W32(c.esp + 0x140u, c.eax);  // 0042357F mov [esp+0x140], eax
    c.eax = c.esp + 0x1Cu;  // 00423586 lea eax, [esp+0x1C]
    W32(c.esp + 0x144u, c.ecx);  // 0042358A mov [esp+0x144], ecx
    Push(c, c.eax);  // 00423591 push eax
    c.ecx = c.esp + 0x6Cu;  // 00423592 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00423596 push ecx
    Push(c, c.esi);  // 00423597 push esi
    W32(c.esp + 0x154u, c.edx);  // 00423598 mov [esp+0x154], edx
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0042359F movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 004235A5 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004235AB movss [esp+0x7C], xmm0
    CallAt(c, R32(0x92261Cu), 0x004235B7);  // 004235B1 call [0x0092261C]
    c.edx = R32(c.esp + 0x74u);  // 004235B7 mov edx, [esp+0x74]
    c.eax = R32(c.esp + 0x78u);  // 004235BB mov eax, [esp+0x78]
    c.ecx = R32(c.esp + 0x7Cu);  // 004235BF mov ecx, [esp+0x7C]
    W32(c.esp + 0x11Cu, c.edx);  // 004235C3 mov [esp+0x11C], edx
    c.edx = R32(c.esp + 0x40u);  // 004235CA mov edx, [esp+0x40]
    W32(c.esp + 0x120u, c.eax);  // 004235CE mov [esp+0x120], eax
    Push(c, c.edx);  // 004235D5 push edx
    c.eax = c.esp + 0x150u;  // 004235D6 lea eax, [esp+0x150]
    W32(c.esp + 0x128u, c.ecx);  // 004235DD mov [esp+0x128], ecx
    Push(c, c.eax);  // 004235E4 push eax
    c.ecx = c.esp + 0x124u;  // 004235E5 lea ecx, [esp+0x124]
    Push(c, c.ecx);  // 004235EC push ecx
loc_004235ED:
    Push(c, 0x54E3B2B6u);  // 004235ED push 0x54E3B2B6
    Push(c, c.edi);  // 004235F2 push edi
    CallAt(c, R32(0x9224C0u), 0x004235F9);  // 004235F3 call [0x009224C0]
    c.eax = 0x54E3B2B6u;  // 004235F9 mov eax, 0x54E3B2B6
    c.esp = c.esp + 0x2Cu;  // 004235FE add esp, 0x2C
    Push(c, c.eax);  // 00423601 push eax
    Push(c, c.ecx);  // 00423602 push ecx
    c.eax = c.esp;  // 00423603 mov eax, esp
    W32(c.eax, c.edi);  // 00423605 mov [eax], edi
    W32(c.esp + 0x1Cu, c.esp);  // 00423607 mov [esp+0x1C], esp
    CallAt(c, 0x0011E570, 0x00423610);  // 0042360B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00423610 add esp, 0x08
    Push(c, c.esi);  // 00423613 push esi
    CallAt(c, 0x0011DB20, 0x00423619);  // 00423614 call 0x0011DB20
    c.ebx = c.eax;  // 00423619 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0042361B add esp, 0x04
    if (c.ebx == 0) {  // 00423620 jnz 0x00423627
        c.ebx = 0x922E94u;  // 00423622 mov ebx, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00423627 push 0xF895A04C
    c.ecx = c.ebx;  // 0042362C mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00423633);  // 0042362E call 0x0011DB70
    if (c.eax == 0) {  // 00423635 jnz 0x00423649
        c.eax = R32(0x922EB4u);  // 00423637 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0042363C push eax
        Push(c, 0xF895A04Cu);  // 0042363D push 0xF895A04C
        c.ecx = c.ebx;  // 00423642 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x00423649);  // 00423644 call 0x0011EA10
    }
    ua = R32(c.eax); ub = 0x6DCBB51Fu;
    LoadSS(c, 0, R32(0x922EB8u));  // 0042364F movss xmm0, dword ptr [0x00922EB8]
    if (ua == ub) {  // 00423657 jnz 0x00423731
        c.edx = c.esp + 0x10u;  // 0042365D lea edx, [esp+0x10]
        Push(c, c.edx);  // 00423661 push edx
        c.eax = c.esp + 0xC0u;  // 00423662 lea eax, [esp+0xC0]
        Push(c, c.eax);  // 00423669 push eax
        Push(c, c.esi);  // 0042366A push esi
        W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 0042366B movss [esp+0xC8], xmm0
        W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 00423674 movss [esp+0xCC], xmm0
        W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 0042367D movss [esp+0xD0], xmm0
        CallAt(c, R32(0x922620u), 0x0042368C);  // 00423686 call [0x00922620]
        c.ecx = R32(c.esp + 0xC8u);  // 0042368C mov ecx, [esp+0xC8]
        c.edx = R32(c.esp + 0xCCu);  // 00423693 mov edx, [esp+0xCC]
        LoadSS(c, 0, R32(0x922EB8u));  // 0042369A movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0xD0u);  // 004236A2 mov eax, [esp+0xD0]
        W32(c.esp + 0x170u, c.ecx);  // 004236A9 mov [esp+0x170], ecx
        c.ecx = c.esp + 0x1Cu;  // 004236B0 lea ecx, [esp+0x1C]
        W32(c.esp + 0x174u, c.edx);  // 004236B4 mov [esp+0x174], edx
        Push(c, c.ecx);  // 004236BB push ecx
        c.edx = c.esp + 0x84u;  // 004236BC lea edx, [esp+0x84]
        Push(c, c.edx);  // 004236C3 push edx
        Push(c, c.esi);  // 004236C4 push esi
        W32(c.esp + 0x184u, c.eax);  // 004236C5 mov [esp+0x184], eax
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004236CC movss [esp+0x8C], xmm0
        W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 004236D5 movss [esp+0x90], xmm0
        W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 004236DE movss [esp+0x94], xmm0
        CallAt(c, R32(0x92261Cu), 0x004236ED);  // 004236E7 call [0x0092261C]
        c.eax = R32(c.esp + 0x8Cu);  // 004236ED mov eax, [esp+0x8C]
        c.ecx = R32(c.esp + 0x90u);  // 004236F4 mov ecx, [esp+0x90]
        c.edx = R32(c.esp + 0x94u);  // 004236FB mov edx, [esp+0x94]
        W32(c.esp + 0x134u, c.eax);  // 00423702 mov [esp+0x134], eax
        c.eax = R32(c.esp + 0x34u);  // 00423709 mov eax, [esp+0x34]
        W32(c.esp + 0x138u, c.ecx);  // 0042370D mov [esp+0x138], ecx
        Push(c, c.eax);  // 00423714 push eax
        c.ecx = c.esp + 0x180u;  // 00423715 lea ecx, [esp+0x180]
        W32(c.esp + 0x140u, c.edx);  // 0042371C mov [esp+0x140], edx
        Push(c, c.ecx);  // 00423723 push ecx
        c.edx = c.esp + 0x13Cu;  // 00423724 lea edx, [esp+0x13C]
        Push(c, c.edx);  // 0042372B push edx
        goto loc_004235ED;  // 0042372C jmp 0x004235ED
    }
    c.eax = c.esp + 0x10u;  // 00423731 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00423735 push eax
    c.ecx = c.esp + 0xA8u;  // 00423736 lea ecx, [esp+0xA8]
    Push(c, c.ecx);  // 0042373D push ecx
    Push(c, c.esi);  // 0042373E push esi
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 0042373F movss [esp+0xB0], xmm0
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 00423748 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 00423751 movss [esp+0xB8], xmm0
    CallAt(c, R32(0x922620u), 0x00423760);  // 0042375A call [0x00922620]
    c.edx = R32(c.esp + 0xB0u);  // 00423760 mov edx, [esp+0xB0]
    c.eax = R32(c.esp + 0xB4u);  // 00423767 mov eax, [esp+0xB4]
    LoadSS(c, 0, R32(0x922EB8u));  // 0042376E movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0xB8u);  // 00423776 mov ecx, [esp+0xB8]
    W32(c.esp + 0x158u, c.edx);  // 0042377D mov [esp+0x158], edx
    c.edx = c.esp + 0x1Cu;  // 00423784 lea edx, [esp+0x1C]
    W32(c.esp + 0x15Cu, c.eax);  // 00423788 mov [esp+0x15C], eax
    Push(c, c.edx);  // 0042378F push edx
    c.eax = c.esp + 0x48u;  // 00423790 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00423794 push eax
    Push(c, c.esi);  // 00423795 push esi
    W32(c.esp + 0x16Cu, c.ecx);  // 00423796 mov [esp+0x16C], ecx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0042379D movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004237A3 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004237A9 movss [esp+0x58], xmm0
    CallAt(c, R32(0x92261Cu), 0x004237B5);  // 004237AF call [0x0092261C]
    c.edx = R32(c.esp + 0x54u);  // 004237B5 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 004237B9 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x50u);  // 004237BD mov ecx, [esp+0x50]
    W32(c.esp + 0xFCu, c.edx);  // 004237C1 mov [esp+0xFC], edx
    W32(c.esp + 0x100u, c.eax);  // 004237C8 mov [esp+0x100], eax
    W32(c.esp + 0xF8u, c.ecx);  // 004237CF mov [esp+0xF8], ecx
    c.edx = c.esp + 0x164u;  // 004237D6 lea edx, [esp+0x164]
    c.eax = c.esp + 0xF8u;  // 004237DD lea eax, [esp+0xF8]
    goto loc_00423AE1;  // 004237E4 jmp 0x00423AE1
loc_004237E9:
    Push(c, c.esi);  // 004237E9 push esi
    CallAt(c, 0x0011DB20, 0x004237EF);  // 004237EA call 0x0011DB20
    c.ebx = c.eax;  // 004237EF mov ebx, eax
    c.esp = c.esp + 0x4u;  // 004237F1 add esp, 0x04
    if (c.ebx == 0) {  // 004237F6 jnz 0x004237FD
        c.ebx = 0x922E94u;  // 004237F8 mov ebx, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 004237FD push 0xF895A04C
    c.ecx = c.ebx;  // 00423802 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00423809);  // 00423804 call 0x0011DB70
    if (c.eax == 0) {  // 0042380B jnz 0x0042381F
        c.eax = R32(0x922EB4u);  // 0042380D mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00423812 push eax
        Push(c, 0xF895A04Cu);  // 00423813 push 0xF895A04C
        c.ecx = c.ebx;  // 00423818 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0042381F);  // 0042381A call 0x0011EA10
    }
    if (R32(c.eax) != 0xEDC5F00Cu) goto loc_00423B13;  // 00423825 jnz 0x00423B13
    LoadSS(c, 0, R32(0x922EB8u));  // 0042382B movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x10u;  // 00423833 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00423837 push ecx
    c.edx = c.esp + 0x54u;  // 00423838 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0042383C push edx
    Push(c, c.esi);  // 0042383D push esi
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0042383E movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00423844 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0042384A movss [esp+0x64], xmm0
    CallAt(c, R32(0x922620u), 0x00423856);  // 00423850 call [0x00922620]
    c.eax = R32(c.esp + 0x5Cu);  // 00423856 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 0042385A mov ecx, [esp+0x60]
    LoadSS(c, 0, R32(0x922EB8u));  // 0042385E movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x64u);  // 00423866 mov edx, [esp+0x64]
    W32(c.esp + 0x104u, c.eax);  // 0042386A mov [esp+0x104], eax
    c.eax = c.esp + 0x1Cu;  // 00423871 lea eax, [esp+0x1C]
    W32(c.esp + 0x108u, c.ecx);  // 00423875 mov [esp+0x108], ecx
    Push(c, c.eax);  // 0042387C push eax
    c.ecx = c.esp + 0x78u;  // 0042387D lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 00423881 push ecx
    Push(c, c.esi);  // 00423882 push esi
    W32(c.esp + 0x118u, c.edx);  // 00423883 mov [esp+0x118], edx
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0042388A movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00423893 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0042389C movss [esp+0x88], xmm0
    CallAt(c, R32(0x92261Cu), 0x004238AB);  // 004238A5 call [0x0092261C]
    c.edx = R32(c.esp + 0x80u);  // 004238AB mov edx, [esp+0x80]
    c.eax = R32(c.esp + 0x84u);  // 004238B2 mov eax, [esp+0x84]
    c.ecx = R32(c.esp + 0x88u);  // 004238B9 mov ecx, [esp+0x88]
    W32(c.esp + 0x128u, c.edx);  // 004238C0 mov [esp+0x128], edx
    c.edx = R32(c.esp + 0x3Cu);  // 004238C7 mov edx, [esp+0x3C]
    W32(c.esp + 0x12Cu, c.eax);  // 004238CB mov [esp+0x12C], eax
    Push(c, c.edx);  // 004238D2 push edx
    c.eax = c.esp + 0x114u;  // 004238D3 lea eax, [esp+0x114]
    W32(c.esp + 0x134u, c.ecx);  // 004238DA mov [esp+0x134], ecx
    Push(c, c.eax);  // 004238E1 push eax
    c.ecx = c.esp + 0x130u;  // 004238E2 lea ecx, [esp+0x130]
    Push(c, c.ecx);  // 004238E9 push ecx
loc_004238EA:
    Push(c, 0x54E3B2B6u);  // 004238EA push 0x54E3B2B6
    Push(c, c.edi);  // 004238EF push edi
    CallAt(c, R32(0x9224C0u), 0x004238F6);  // 004238F0 call [0x009224C0]
    c.eax = 0x54E3B2B6u;  // 004238F6 mov eax, 0x54E3B2B6
    c.esp = c.esp + 0x2Cu;  // 004238FB add esp, 0x2C
    Push(c, c.eax);  // 004238FE push eax
    Push(c, c.ecx);  // 004238FF push ecx
    c.eax = c.esp;  // 00423900 mov eax, esp
    W32(c.eax, c.edi);  // 00423902 mov [eax], edi
    W32(c.esp + 0x1Cu, c.esp);  // 00423904 mov [esp+0x1C], esp
    CallAt(c, 0x0011E570, 0x0042390D);  // 00423908 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0042390D add esp, 0x08
    Push(c, c.esi);  // 00423910 push esi
    CallAt(c, 0x0011DB20, 0x00423916);  // 00423911 call 0x0011DB20
    c.ebx = c.eax;  // 00423916 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00423918 add esp, 0x04
    if (c.ebx == 0) {  // 0042391D jnz 0x00423924
        c.ebx = 0x922E94u;  // 0042391F mov ebx, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00423924 push 0xF895A04C
    c.ecx = c.ebx;  // 00423929 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00423930);  // 0042392B call 0x0011DB70
    if (c.eax == 0) {  // 00423932 jnz 0x00423946
        c.eax = R32(0x922EB4u);  // 00423934 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00423939 push eax
        Push(c, 0xF895A04Cu);  // 0042393A push 0xF895A04C
        c.ecx = c.ebx;  // 0042393F mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x00423946);  // 00423941 call 0x0011EA10
    }
    ua = R32(c.eax); ub = 0xEDC5F00Cu;
    LoadSS(c, 0, R32(0x922EB8u));  // 0042394C movss xmm0, dword ptr [0x00922EB8]
    if (ua == ub) {  // 00423954 jnz 0x00423A19
        c.edx = c.esp + 0x10u;  // 0042395A lea edx, [esp+0x10]
        Push(c, c.edx);  // 0042395E push edx
        c.eax = c.esp + 0x30u;  // 0042395F lea eax, [esp+0x30]
        Push(c, c.eax);  // 00423963 push eax
        Push(c, c.esi);  // 00423964 push esi
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00423965 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042396B movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00423971 movss [esp+0x40], xmm0
        CallAt(c, R32(0x922620u), 0x0042397D);  // 00423977 call [0x00922620]
        c.ecx = R32(c.esp + 0x38u);  // 0042397D mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x3Cu);  // 00423981 mov edx, [esp+0x3C]
        LoadSS(c, 0, R32(0x922EB8u));  // 00423985 movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0x40u);  // 0042398D mov eax, [esp+0x40]
        W32(c.esp + 0x134u, c.ecx);  // 00423991 mov [esp+0x134], ecx
        c.ecx = c.esp + 0x1Cu;  // 00423998 lea ecx, [esp+0x1C]
        W32(c.esp + 0x138u, c.edx);  // 0042399C mov [esp+0x138], edx
        Push(c, c.ecx);  // 004239A3 push ecx
        c.edx = c.esp + 0xA8u;  // 004239A4 lea edx, [esp+0xA8]
        Push(c, c.edx);  // 004239AB push edx
        Push(c, c.esi);  // 004239AC push esi
        W32(c.esp + 0x148u, c.eax);  // 004239AD mov [esp+0x148], eax
        W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 004239B4 movss [esp+0xB0], xmm0
        W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 004239BD movss [esp+0xB4], xmm0
        W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004239C6 movss [esp+0xB8], xmm0
        CallAt(c, R32(0x92261Cu), 0x004239D5);  // 004239CF call [0x0092261C]
        c.eax = R32(c.esp + 0xB0u);  // 004239D5 mov eax, [esp+0xB0]
        c.ecx = R32(c.esp + 0xB4u);  // 004239DC mov ecx, [esp+0xB4]
        c.edx = R32(c.esp + 0xB8u);  // 004239E3 mov edx, [esp+0xB8]
        W32(c.esp + 0x158u, c.eax);  // 004239EA mov [esp+0x158], eax
        c.eax = R32(c.esp + 0x38u);  // 004239F1 mov eax, [esp+0x38]
        W32(c.esp + 0x15Cu, c.ecx);  // 004239F5 mov [esp+0x15C], ecx
        Push(c, c.eax);  // 004239FC push eax
        c.ecx = c.esp + 0x144u;  // 004239FD lea ecx, [esp+0x144]
        W32(c.esp + 0x164u, c.edx);  // 00423A04 mov [esp+0x164], edx
        Push(c, c.ecx);  // 00423A0B push ecx
        c.edx = c.esp + 0x160u;  // 00423A0C lea edx, [esp+0x160]
        Push(c, c.edx);  // 00423A13 push edx
        goto loc_004238EA;  // 00423A14 jmp 0x004238EA
    }
    c.eax = c.esp + 0x10u;  // 00423A19 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00423A1D push eax
    c.ecx = c.esp + 0xB4u;  // 00423A1E lea ecx, [esp+0xB4]
    Push(c, c.ecx);  // 00423A25 push ecx
    Push(c, c.esi);  // 00423A26 push esi
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 00423A27 movss [esp+0xBC], xmm0
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 00423A30 movss [esp+0xC0], xmm0
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 00423A39 movss [esp+0xC4], xmm0
    CallAt(c, R32(0x922620u), 0x00423A48);  // 00423A42 call [0x00922620]
    c.edx = R32(c.esp + 0xBCu);  // 00423A48 mov edx, [esp+0xBC]
    c.eax = R32(c.esp + 0xC0u);  // 00423A4F mov eax, [esp+0xC0]
    LoadSS(c, 0, R32(0x922EB8u));  // 00423A56 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0xC4u);  // 00423A5E mov ecx, [esp+0xC4]
    W32(c.esp + 0x164u, c.edx);  // 00423A65 mov [esp+0x164], edx
    c.edx = c.esp + 0x1Cu;  // 00423A6C lea edx, [esp+0x1C]
    W32(c.esp + 0x168u, c.eax);  // 00423A70 mov [esp+0x168], eax
    Push(c, c.edx);  // 00423A77 push edx
    c.eax = c.esp + 0xD8u;  // 00423A78 lea eax, [esp+0xD8]
    Push(c, c.eax);  // 00423A7F push eax
    Push(c, c.esi);  // 00423A80 push esi
    W32(c.esp + 0x178u, c.ecx);  // 00423A81 mov [esp+0x178], ecx
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 00423A88 movss [esp+0xE0], xmm0
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 00423A91 movss [esp+0xE4], xmm0
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 00423A9A movss [esp+0xE8], xmm0
    CallAt(c, R32(0x92261Cu), 0x00423AA9);  // 00423AA3 call [0x0092261C]
    c.edx = R32(c.esp + 0xE4u);  // 00423AA9 mov edx, [esp+0xE4]
    c.eax = R32(c.esp + 0xE8u);  // 00423AB0 mov eax, [esp+0xE8]
    c.ecx = R32(c.esp + 0xE0u);  // 00423AB7 mov ecx, [esp+0xE0]
    W32(c.esp + 0x18Cu, c.edx);  // 00423ABE mov [esp+0x18C], edx
    W32(c.esp + 0x190u, c.eax);  // 00423AC5 mov [esp+0x190], eax
    W32(c.esp + 0x188u, c.ecx);  // 00423ACC mov [esp+0x188], ecx
    c.edx = c.esp + 0x170u;  // 00423AD3 lea edx, [esp+0x170]
    c.eax = c.esp + 0x188u;  // 00423ADA lea eax, [esp+0x188]
loc_00423AE1:
    c.ecx = R32(c.esp + 0x30u);  // 00423AE1 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00423AE5 push ecx
    Push(c, c.edx);  // 00423AE6 push edx
    Push(c, c.eax);  // 00423AE7 push eax
    Push(c, 0x54E3B2B6u);  // 00423AE8 push 0x54E3B2B6
    Push(c, c.edi);  // 00423AED push edi
    CallAt(c, R32(0x9224C0u), 0x00423AF4);  // 00423AEE call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00423AF4 add esp, 0x2C
    c.eax = 0x54E3B2B6u;  // 00423AF7 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00423AFC push eax
    Push(c, c.ecx);  // 00423AFD push ecx
    c.eax = c.esp;  // 00423AFE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00423B00 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00423B04 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00423B0B);  // 00423B06 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00423B0B add esp, 0x08
    goto loc_00423380;  // 00423B0E jmp 0x00423380
loc_00423B13:
    Push(c, 0x5u);  // 00423B13 push 0x05
    CallAt(c, 0x0011E540, 0x00423B1A);  // 00423B15 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00423B1A add esp, 0x04
    goto loc_00423380;  // 00423B1D jmp 0x00423380
loc_00423B22:
    W32(c.esp + 0x184u, 0xFFFFFFFFu);  // 00423B22 mov dword ptr [esp+0x184], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00423B32);  // 00423B2D call 0x0011D640
    c.ecx = R32(c.esp + 0x17Cu);  // 00423B32 mov ecx, [esp+0x17C]
    c.edi = Pop(c);  // 00423B39 pop edi
    c.esi = Pop(c);  // 00423B3A pop esi
    c.ebp = Pop(c);  // 00423B3B pop ebp
    W32(c.fs_base, c.ecx);  // 00423B3C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00423B43 pop ebx
    c.esp = c.esp + 0x178u;  // 00423B44 add esp, 0x178
    return Ret(c);  // 00423B4A ret
}

// BroLvl_prologue_GetEntArray_EndOn_event3_panzer1 (0042C870): calls the script interface's GScr_GetEntArray ("event3_panzer1"), the script interface's Scr_EndOn, the script interface's ScrEnt_GetAngles, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, ScrField_script_burst_min, ScrField_script_burst_max, ScrField_script_delay_min, ScrField_script_delay_max, ScrField_script_burst_min, ScrField_script_burst_max, ScrField_script_burst_min, ScrField_script_burst_max, ScrField_script_delay_min, ScrField_script_delay_max, ScrField_script_burst_min, ScrField_script_burst_max, ScrField_script_delay_min, ScrField_script_delay_max, ScrField_script_burst_max, ScrField_script_burst_min, the script interface's GScr_GetTime, the script interface's Scr_RandomFloatRange, the script interface's GScr_GetTime, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_RandomInt (3 times), the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin, the script interface's Scr_RandomInt, the script interface's Scr_AnglesToForward, the script interface's Scr_RandomInt, the script interface's ScrEnt_GetOrigin, the script interface's Scr_RandomInt (2 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin, the script interface's GScr_LocationalTraceSurface, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetOrigin, the script interface's Scr_SpawnTracer, the script interface's GScr_PlaySound, Scr_WaitExact, ScrField_script_delay_max, ScrField_script_delay_min, the script interface's Scr_RandomFloatRange, Scr_Wait; sets to 1 the byte +0x164 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_GetEntArray_EndOn_event3_panzer1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0042C870 push 0xFFFFFFFF
    Push(c, 0x33BD9Eu);  // 0042C872 push 0x33BD9E
    c.eax = R32(c.fs_base);  // 0042C877 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042C87D push eax
    W32(c.fs_base, c.esp);  // 0042C87E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14Cu;  // 0042C885 sub esp, 0x14C
    Push(c, c.ebx);  // 0042C88B push ebx
    Push(c, c.ebp);  // 0042C88C push ebp
    Push(c, c.esi);  // 0042C88D push esi
    Push(c, c.edi);  // 0042C88E push edi
    Push(c, 0x7F4EA8u);  // 0042C88F push 0x7F4EA8
    c.ecx = c.esp + 0x24u;  // 0042C894 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0042C89D);  // 0042C898 call 0x0011EB50
    c.ebx = 0u;  // 0042C89D xor ebx, ebx
    Push(c, c.ebx);  // 0042C89F push ebx
    Push(c, c.ebx);  // 0042C8A0 push ebx
    Push(c, c.ebx);  // 0042C8A1 push ebx
    c.eax = c.esp + 0x2Cu;  // 0042C8A2 lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0042C8A6 push 0xD786B4C
    Push(c, c.eax);  // 0042C8AB push eax
    W32(c.esp + 0x178u, c.ebx);  // 0042C8AC mov [esp+0x178], ebx
    CallAt(c, R32(0x9221C4u), 0x0042C8B9);  // 0042C8B3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0042C8B9 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 0042C8BC lea ecx, [esp+0x20]
    W32(c.esp + 0x164u, 0xFFFFFFFFu);  // 0042C8C0 mov dword ptr [esp+0x164], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042C8D0);  // 0042C8CB call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0042C8D0 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 0042C8D7 jz 0x0042C8DE
        c.eax = c.eax + 0x4u;  // 0042C8D9 add eax, 0x04
        goto loc_0042C8E0;  // 0042C8DC jmp 0x0042C8E0
    }
    c.eax = 0u;  // 0042C8DE xor eax, eax
loc_0042C8E0:
    c.eax = R32(c.eax);  // 0042C8E0 mov eax, [eax]
    Push(c, 0x8D4BAC3u);  // 0042C8E2 push 0x8D4BAC3
    Push(c, c.eax);  // 0042C8E7 push eax
    CallAt(c, R32(0x922188u), 0x0042C8EE);  // 0042C8E8 call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 0042C8EE movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 0042C8F6 add esp, 0x08
    Push(c, c.ebx);  // 0042C8F9 push ebx
    c.ecx = c.esp + 0xD8u;  // 0042C8FA lea ecx, [esp+0xD8]
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0042C901 movss [esp+0xBC], xmm0
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 0042C90A movss [esp+0xC0], xmm0
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 0042C913 movss [esp+0xC4], xmm0
    W32(c.esp + 0xC8u, c.ebx);  // 0042C91C mov [esp+0xC8], ebx
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 0042C923 movss [esp+0xCC], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 0042C92C movss [esp+0xD0], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 0042C935 movss [esp+0xD4], xmm0
    CallAt(c, 0x0011D5D0, 0x0042C943);  // 0042C93E call 0x0011D5D0
    c.esi = R32(c.esp + 0x16Cu);  // 0042C943 mov esi, [esp+0x16C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0042C94A movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x108u;  // 0042C952 lea ecx, [esp+0x108]
    Push(c, c.esi);  // 0042C959 push esi
    Push(c, c.ecx);  // 0042C95A push ecx
    W32(c.esp + 0x16Cu, 0x1u);  // 0042C95B mov dword ptr [esp+0x16C], 0x01
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0042C966 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0042C96C movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0042C972 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922BA0u), 0x0042C97E);  // 0042C978 call [0x00922BA0]
    Push(c, c.esi);  // 0042C97E push esi
    CallAt(c, 0x0011DB20, 0x0042C984);  // 0042C97F call 0x0011DB20
    c.edi = c.eax;  // 0042C984 mov edi, eax
    c.esp = c.esp + 0xCu;  // 0042C986 add esp, 0x0C
    if (c.edi == c.ebx) {  // 0042C98B jnz 0x0042C992
        c.edi = 0x922E94u;  // 0042C98D mov edi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 0042C992 push 0x408E5187
    c.ecx = c.edi;  // 0042C997 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0042C99E);  // 0042C999 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0042C9A0 jnz 0x0042C9B4
        c.eax = R32(0x922EC0u);  // 0042C9A2 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0042C9A7 push eax
        Push(c, 0x408E5187u);  // 0042C9A8 push 0x408E5187
        c.ecx = c.edi;  // 0042C9AD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0042C9B4);  // 0042C9AF call 0x0011EA10
    }
    W32(c.eax, c.ebx);  // 0042C9B4 mov [eax], ebx
loc_0042C9B6:
    Push(c, c.esi);  // 0042C9B6 push esi
    CallAt(c, 0x0011DB20, 0x0042C9BC);  // 0042C9B7 call 0x0011DB20
    c.edi = c.eax;  // 0042C9BC mov edi, eax
    c.esp = c.esp + 0x4u;  // 0042C9BE add esp, 0x04
    if (c.edi == 0) {  // 0042C9C3 jnz 0x0042C9CA
        c.edi = 0x922E94u;  // 0042C9C5 mov edi, 0x922E94
    }
    Push(c, 0xDBC2AA3Cu);  // 0042C9CA push 0xDBC2AA3C
    c.ecx = c.edi;  // 0042C9CF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0042C9D6);  // 0042C9D1 call 0x0011DB70
    if (c.eax == 0) {  // 0042C9D8 jnz 0x0042C9F5
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0042C9DA mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.edx & 0xFF)));  // 0042C9E0 mov byte ptr [esp+0x20], dl
        c.eax = R32(c.esp + 0x20u);  // 0042C9E4 mov eax, [esp+0x20]
        Push(c, c.eax);  // 0042C9E8 push eax
        Push(c, 0xDBC2AA3Cu);  // 0042C9E9 push 0xDBC2AA3C
        c.ecx = c.edi;  // 0042C9EE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0042C9F5);  // 0042C9F0 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 0042C9F8 jnz 0x0042CA09
        Push(c, 0x3E800000u);  // 0042C9FA push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x0042CA04);  // 0042C9FF call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0042CA04 add esp, 0x04
        goto loc_0042C9B6;  // 0042CA07 jmp 0x0042C9B6
    }
    if (c.ebx == 0) {  // 0042CA0B jnz 0x0042CA78
        Push(c, c.ecx);  // 0042CA0D push ecx
        c.eax = c.esp;  // 0042CA0E mov eax, esp
        c.ebx = 0x1u;  // 0042CA10 mov ebx, 0x01
        W32(c.esp + 0x14u, c.esp);  // 0042CA15 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0042CA19 mov [eax], esi
        CallAt(c, 0x00194630, 0x0042CA20);  // 0042CA1B call 0x00194630
        LoadSS(c, 0, R32(0x83EBA8u));  // 0042CA20 movss xmm0, dword ptr [0x0083EBA8]
        W32(c.eax, c.xmm[0].u[0]);  // 0042CA28 movss [eax], xmm0
        c.eax = c.esp;  // 0042CA2C mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0042CA2E mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0042CA32 mov [eax], esi
        CallAt(c, 0x00193310, 0x0042CA39);  // 0042CA34 call 0x00193310
        LoadSS(c, 0, R32(0x83EC9Cu));  // 0042CA39 movss xmm0, dword ptr [0x0083EC9C]
        W32(c.eax, c.xmm[0].u[0]);  // 0042CA41 movss [eax], xmm0
        c.eax = c.esp;  // 0042CA45 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0042CA47 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0042CA4B mov [eax], esi
        CallAt(c, 0x001904F0, 0x0042CA52);  // 0042CA4D call 0x001904F0
        LoadSS(c, 0, R32(0x83EC24u));  // 0042CA52 movss xmm0, dword ptr [0x0083EC24]
        W32(c.eax, c.xmm[0].u[0]);  // 0042CA5A movss [eax], xmm0
        c.eax = c.esp;  // 0042CA5E mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0042CA60 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0042CA64 mov [eax], esi
        CallAt(c, 0x0018FB10, 0x0042CA6B);  // 0042CA66 call 0x0018FB10
        LoadSS(c, 0, R32(0x83EB24u));  // 0042CA6B movss xmm0, dword ptr [0x0083EB24]
        goto loc_0042CB88;  // 0042CA73 jmp 0x0042CB88
    }
    if (c.ebx == 0x1u) {  // 0042CA7B jnz 0x0042CAB3
        Push(c, c.ecx);  // 0042CA7D push ecx
        c.eax = c.esp;  // 0042CA7E mov eax, esp
        c.ebx = 0x2u;  // 0042CA80 mov ebx, 0x02
        W32(c.esp + 0x14u, c.esp);  // 0042CA85 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0042CA89 mov [eax], esi
        CallAt(c, 0x00194630, 0x0042CA90);  // 0042CA8B call 0x00194630
        LoadSS(c, 0, R32(0x83EC24u));  // 0042CA90 movss xmm0, dword ptr [0x0083EC24]
        W32(c.eax, c.xmm[0].u[0]);  // 0042CA98 movss [eax], xmm0
        c.eax = c.esp;  // 0042CA9C mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0042CA9E mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0042CAA2 mov [eax], esi
        CallAt(c, 0x00193310, 0x0042CAA9);  // 0042CAA4 call 0x00193310
        LoadSS(c, 0, R32(0x83EB24u));  // 0042CAA9 movss xmm0, dword ptr [0x0083EB24]
        goto loc_0042CAEC;  // 0042CAB1 jmp 0x0042CAEC
    }
    if (c.ebx != 0x2u) goto loc_0042CB20;  // 0042CAB6 jnz 0x0042CB20
    Push(c, c.ecx);  // 0042CAB8 push ecx
    c.eax = c.esp;  // 0042CAB9 mov eax, esp
    c.ebx = 0x3u;  // 0042CABB mov ebx, 0x03
    W32(c.esp + 0x14u, c.esp);  // 0042CAC0 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0042CAC4 mov [eax], esi
    CallAt(c, 0x00194630, 0x0042CACB);  // 0042CAC6 call 0x00194630
    LoadSS(c, 0, R32(0x83EB24u));  // 0042CACB movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax, c.xmm[0].u[0]);  // 0042CAD3 movss [eax], xmm0
    c.eax = c.esp;  // 0042CAD7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042CAD9 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0042CADD mov [eax], esi
    CallAt(c, 0x00193310, 0x0042CAE4);  // 0042CADF call 0x00193310
    LoadSS(c, 0, R32(0x83EB20u));  // 0042CAE4 movss xmm0, dword ptr [0x0083EB20]
loc_0042CAEC:
    W32(c.eax, c.xmm[0].u[0]);  // 0042CAEC movss [eax], xmm0
    c.eax = c.esp;  // 0042CAF0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042CAF2 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0042CAF6 mov [eax], esi
    CallAt(c, 0x001904F0, 0x0042CAFD);  // 0042CAF8 call 0x001904F0
    LoadSS(c, 0, R32(0x83EB24u));  // 0042CAFD movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax, c.xmm[0].u[0]);  // 0042CB05 movss [eax], xmm0
    c.eax = c.esp;  // 0042CB09 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042CB0B mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0042CB0F mov [eax], esi
    CallAt(c, 0x0018FB10, 0x0042CB16);  // 0042CB11 call 0x0018FB10
    LoadSS(c, 0, R32(0x83EB20u));  // 0042CB16 movss xmm0, dword ptr [0x0083EB20]
    goto loc_0042CB88;  // 0042CB1E jmp 0x0042CB88
loc_0042CB20:
    if (c.ebx != 0x3u) goto loc_0042CB8F;  // 0042CB23 jnz 0x0042CB8F
    Push(c, c.ecx);  // 0042CB25 push ecx
    c.eax = c.esp;  // 0042CB26 mov eax, esp
    c.ebx = 0u;  // 0042CB28 xor ebx, ebx
    W32(c.esp + 0x14u, c.esp);  // 0042CB2A mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0042CB2E mov [eax], esi
    CallAt(c, 0x00194630, 0x0042CB35);  // 0042CB30 call 0x00194630
    LoadSS(c, 0, R32(0x83EB24u));  // 0042CB35 movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax, c.xmm[0].u[0]);  // 0042CB3D movss [eax], xmm0
    c.eax = c.esp;  // 0042CB41 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042CB43 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0042CB47 mov [eax], esi
    CallAt(c, 0x00193310, 0x0042CB4E);  // 0042CB49 call 0x00193310
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0042CB4E movss xmm0, dword ptr [0x0083EC9C]
    W32(c.eax, c.xmm[0].u[0]);  // 0042CB56 movss [eax], xmm0
    c.eax = c.esp;  // 0042CB5A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042CB5C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0042CB60 mov [eax], esi
    CallAt(c, 0x001904F0, 0x0042CB67);  // 0042CB62 call 0x001904F0
    LoadSS(c, 0, R32(0x83EB24u));  // 0042CB67 movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax, c.xmm[0].u[0]);  // 0042CB6F movss [eax], xmm0
    c.eax = c.esp;  // 0042CB73 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042CB75 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0042CB79 mov [eax], esi
    CallAt(c, 0x0018FB10, 0x0042CB80);  // 0042CB7B call 0x0018FB10
    LoadSS(c, 0, R32(0x83EBA8u));  // 0042CB80 movss xmm0, dword ptr [0x0083EBA8]
loc_0042CB88:
    c.esp = c.esp + 0x4u;  // 0042CB88 add esp, 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 0042CB8B movss [eax], xmm0
loc_0042CB8F:
    Push(c, c.ecx);  // 0042CB8F push ecx
    c.eax = c.esp;  // 0042CB90 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042CB92 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0042CB96 mov [eax], esi
    CallAt(c, 0x00193310, 0x0042CB9D);  // 0042CB98 call 0x00193310
    c.ecx = R32(c.eax);  // 0042CB9D mov ecx, [eax]
    c.eax = c.esp;  // 0042CB9F mov eax, esp
    W32(c.esp + 0x9Cu, c.ecx);  // 0042CBA1 mov [esp+0x9C], ecx
    W32(c.esp + 0x14u, c.esp);  // 0042CBA8 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0042CBAC mov [eax], esi
    CallAt(c, 0x00194630, 0x0042CBB3);  // 0042CBAE call 0x00194630
    c.edx = R32(c.eax);  // 0042CBB3 mov edx, [eax]
    W32(c.esp + 0xA4u, c.edx);  // 0042CBB5 mov [esp+0xA4], edx
    CallAt(c, R32(0x9223C4u), 0x0042CBC2);  // 0042CBBC call [0x009223C4]
    c.ecx = R32(c.esp + 0xA4u);  // 0042CBC2 mov ecx, [esp+0xA4]
    W32(c.esp + 0x14u, c.eax);  // 0042CBC9 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x9Cu);  // 0042CBCD mov eax, [esp+0x9C]
    Push(c, c.eax);  // 0042CBD4 push eax
    Push(c, c.ecx);  // 0042CBD5 push ecx
    CallAt(c, R32(0x922238u), 0x0042CBDC);  // 0042CBD6 call [0x00922238]
    { uint32_t ea = (uint32_t)(0x83EB9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0042CBDC fmul [0x0083EB9C]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0042CBE2 fild [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 0042CBE6 add esp, 0x0C
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 0042CBE9 fadd st0, st1
    FstpF(c, c.esp + 0xACu);  // 0042CBEB fstp [esp+0xAC]
    c.edx = R32(c.esp + 0xACu);  // 0042CBF2 mov edx, [esp+0xAC]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0042CBF9 fstp st0
    W32(c.esp + 0x10u, c.edx);  // 0042CBFB mov [esp+0x10], edx
loc_0042CC00:
    CallAt(c, R32(0x9223C4u), 0x0042CC06);  // 0042CC00 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0042CC06 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0042CC0C cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0042CC13 jbe 0x0042CC1C
        c.eax = 0x1u;  // 0042CC15 mov eax, 0x01
        goto loc_0042CC1E;  // 0042CC1A jmp 0x0042CC1E
    }
    c.eax = 0u;  // 0042CC1C xor eax, eax
loc_0042CC1E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0042CC1E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0042CC29 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0042D146;  // 0042CC2D jnp 0x0042D146
    Push(c, c.esi);  // 0042CC33 push esi
    c.ebp = 0x3E8u;  // 0042CC34 mov ebp, 0x3E8
    CallAt(c, 0x0011DB20, 0x0042CC3E);  // 0042CC39 call 0x0011DB20
    c.edi = c.eax;  // 0042CC3E mov edi, eax
    c.esp = c.esp + 0x4u;  // 0042CC40 add esp, 0x04
    if (c.edi == 0) {  // 0042CC45 jnz 0x0042CC4C
        c.edi = 0x922E94u;  // 0042CC47 mov edi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 0042CC4C push 0xD60D0AE
    c.ecx = c.edi;  // 0042CC51 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0042CC58);  // 0042CC53 call 0x0011DB70
    if (c.eax == 0) {  // 0042CC5A jnz 0x0042CC69
        Push(c, c.eax);  // 0042CC5C push eax
        Push(c, 0xD60D0AEu);  // 0042CC5D push 0xD60D0AE
        c.ecx = c.edi;  // 0042CC62 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0042CC69);  // 0042CC64 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0042CC69 mov eax, [eax]
    if (c.eax == R32(0x921CD0u)) {  // 0042CC71 jnz 0x0042CF2A
        Push(c, 0x64u);  // 0042CC77 push 0x64
        CallAt(c, R32(0x92222Cu), 0x0042CC7F);  // 0042CC79 call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 0042CC7F add esp, 0x04
        if (int32_t(c.eax) < int32_t(0x50u)) {  // 0042CC85 jnl 0x0042CDE2
            Push(c, 0x64u);  // 0042CC8B push 0x64
            CallAt(c, R32(0x92222Cu), 0x0042CC93);  // 0042CC8D call [0x0092222C]
            Push(c, 0x168u);  // 0042CC93 push 0x168
            c.ebp = c.eax;  // 0042CC98 mov ebp, eax
            CallAt(c, R32(0x92222Cu), 0x0042CCA0);  // 0042CC9A call [0x0092222C]
            c.xmm[1] = X86Xmm{};  // 0042CCA0 xorps xmm1, xmm1
            c.xmm[0].f[0] = float(int32_t(c.eax));  // 0042CCA3 cvtsi2ss xmm0, eax
            c.eax = c.esp + 0xE0u;  // 0042CCA7 lea eax, [esp+0xE0]
            Push(c, c.eax);  // 0042CCAE push eax
            c.ecx = c.esp + 0x34u;  // 0042CCAF lea ecx, [esp+0x34]
            W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 0042CCB3 movss [esp+0xE8], xmm0
            LoadSS(c, 0, R32(0x922EB8u));  // 0042CCBC movss xmm0, dword ptr [0x00922EB8]
            Push(c, c.ecx);  // 0042CCC4 push ecx
            W32(c.esp + 0xE8u, c.xmm[1].u[0]);  // 0042CCC5 movss [esp+0xE8], xmm1
            W32(c.esp + 0xF0u, c.xmm[1].u[0]);  // 0042CCCE movss [esp+0xF0], xmm1
            W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042CCD7 movss [esp+0x38], xmm0
            W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042CCDD movss [esp+0x3C], xmm0
            W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0042CCE3 movss [esp+0x40], xmm0
            CallAt(c, R32(0x922290u), 0x0042CCEF);  // 0042CCE9 call [0x00922290]
            c.ecx = R32(c.esp + 0x40u);  // 0042CCEF mov ecx, [esp+0x40]
            c.edx = R32(c.esp + 0x38u);  // 0042CCF3 mov edx, [esp+0x38]
            c.eax = R32(c.esp + 0x3Cu);  // 0042CCF7 mov eax, [esp+0x3C]
            c.xmm[0].f[0] = float(int32_t(c.ebp));  // 0042CCFB cvtsi2ss xmm0, ebp
            W32(c.esp + 0x24u, c.edx);  // 0042CCFF mov [esp+0x24], edx
            c.edx = R32(0x921CD0u);  // 0042CD03 mov edx, [0x00921CD0]
            W32(c.esp + 0x2Cu, c.ecx);  // 0042CD09 mov [esp+0x2C], ecx
            LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0042CD0D movss xmm1, dword ptr [esp+0x2C]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0042CD13 mulss xmm1, xmm0
            W32(c.esp + 0x28u, c.eax);  // 0042CD17 mov [esp+0x28], eax
            W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 0042CD1B movss [esp+0x88], xmm1
            LoadSS(c, 1, R32(c.esp + 0x28u));  // 0042CD24 movss xmm1, dword ptr [esp+0x28]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0042CD2A mulss xmm1, xmm0
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0042CD2E mulss xmm0, [esp+0x24]
            Push(c, c.edx);  // 0042CD34 push edx
            c.eax = c.esp + 0x164u;  // 0042CD35 lea eax, [esp+0x164]
            Push(c, c.eax);  // 0042CD3C push eax
            W32(c.esp + 0xB4u, c.xmm[1].u[0]);  // 0042CD3D movss [esp+0xB4], xmm1
            W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 0042CD46 movss [esp+0x138], xmm0
            CallAt(c, R32(0x922B20u), 0x0042CD55);  // 0042CD4F call [0x00922B20]
            c.ecx = R32(c.eax);  // 0042CD55 mov ecx, [eax]
            c.edx = R32(c.eax + 0x4u);  // 0042CD57 mov edx, [eax+0x04]
            c.eax = R32(c.eax + 0x8u);  // 0042CD5A mov eax, [eax+0x08]
            W32(c.esp + 0x60u, c.eax);  // 0042CD5D mov [esp+0x60], eax
            LoadSS(c, 0, R32(c.esp + 0x60u));  // 0042CD61 movss xmm0, dword ptr [esp+0x60]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x90u));  // 0042CD67 addss xmm0, [esp+0x90]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 0042CD70 addss xmm0, [0x007E5BF0]
            W32(c.esp + 0x58u, c.ecx);  // 0042CD78 mov [esp+0x58], ecx
            LoadSS(c, 2, R32(c.esp + 0x58u));  // 0042CD7C movss xmm2, dword ptr [esp+0x58]
            c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x138u));  // 0042CD82 addss xmm2, [esp+0x138]
            W32(c.esp + 0x5Cu, c.edx);  // 0042CD8B mov [esp+0x5C], edx
            LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 0042CD8F movss xmm1, dword ptr [esp+0x5C]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0xB4u));  // 0042CD95 addss xmm1, [esp+0xB4]
            W32(c.esp + 0x94u, c.xmm[2].u[0]);  // 0042CD9E movss [esp+0x94], xmm2
            c.ecx = R32(c.esp + 0x94u);  // 0042CDA7 mov ecx, [esp+0x94]
            W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 0042CDAE movss [esp+0x98], xmm1
            c.edx = R32(c.esp + 0x98u);  // 0042CDB7 mov edx, [esp+0x98]
            W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 0042CDBE movss [esp+0x9C], xmm0
            c.eax = R32(c.esp + 0x9Cu);  // 0042CDC7 mov eax, [esp+0x9C]
            c.esp = c.esp + 0x18u;  // 0042CDCE add esp, 0x18
            W32(c.esp + 0x14u, c.ecx);  // 0042CDD1 mov [esp+0x14], ecx
            W32(c.esp + 0x18u, c.edx);  // 0042CDD5 mov [esp+0x18], edx
            W32(c.esp + 0x1Cu, c.eax);  // 0042CDD9 mov [esp+0x1C], eax
            goto loc_0042D005;  // 0042CDDD jmp 0x0042D005
        }
        Push(c, 0x168u);  // 0042CDE2 push 0x168
        CallAt(c, R32(0x92222Cu), 0x0042CDED);  // 0042CDE7 call [0x0092222C]
        c.xmm[1] = X86Xmm{};  // 0042CDED xorps xmm1, xmm1
        c.ecx = c.esp + 0xF4u;  // 0042CDF0 lea ecx, [esp+0xF4]
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0042CDF7 cvtsi2ss xmm0, eax
        Push(c, c.ecx);  // 0042CDFB push ecx
        c.edx = c.esp + 0x3Cu;  // 0042CDFC lea edx, [esp+0x3C]
        W32(c.esp + 0xFCu, c.xmm[0].u[0]);  // 0042CE00 movss [esp+0xFC], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0042CE09 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.edx);  // 0042CE11 push edx
        W32(c.esp + 0xFCu, c.xmm[1].u[0]);  // 0042CE12 movss [esp+0xFC], xmm1
        W32(c.esp + 0x104u, c.xmm[1].u[0]);  // 0042CE1B movss [esp+0x104], xmm1
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0042CE24 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0042CE2A movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0042CE30 movss [esp+0x48], xmm0
        CallAt(c, R32(0x922290u), 0x0042CE3C);  // 0042CE36 call [0x00922290]
        c.eax = R32(c.esp + 0x40u);  // 0042CE3C mov eax, [esp+0x40]
        c.ecx = R32(c.esp + 0x44u);  // 0042CE40 mov ecx, [esp+0x44]
        c.edx = R32(c.esp + 0x48u);  // 0042CE44 mov edx, [esp+0x48]
        Push(c, 0x12Cu);  // 0042CE48 push 0x12C
        W32(c.esp + 0x24u, c.eax);  // 0042CE4D mov [esp+0x24], eax
        W32(c.esp + 0x28u, c.ecx);  // 0042CE51 mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 0042CE55 mov [esp+0x2C], edx
        CallAt(c, R32(0x92222Cu), 0x0042CE5F);  // 0042CE59 call [0x0092222C]
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0042CE5F movss xmm1, dword ptr [esp+0x2C]
        c.eax = c.eax + 0x64u;  // 0042CE65 add eax, 0x64
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0042CE68 cvtsi2ss xmm0, eax
        c.eax = R32(0x921CD0u);  // 0042CE6C mov eax, [0x00921CD0]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0042CE71 mulss xmm1, xmm0
        W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0042CE75 movss [esp+0x74], xmm1
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 0042CE7B movss xmm1, dword ptr [esp+0x28]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0042CE81 mulss xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0042CE85 mulss xmm0, [esp+0x24]
        Push(c, c.eax);  // 0042CE8B push eax
        c.ecx = c.esp + 0x140u;  // 0042CE8C lea ecx, [esp+0x140]
        Push(c, c.ecx);  // 0042CE93 push ecx
        W32(c.esp + 0xC0u, c.xmm[1].u[0]);  // 0042CE94 movss [esp+0xC0], xmm1
        W32(c.esp + 0x12Cu, c.xmm[0].u[0]);  // 0042CE9D movss [esp+0x12C], xmm0
        CallAt(c, R32(0x922B20u), 0x0042CEAC);  // 0042CEA6 call [0x00922B20]
        c.edx = R32(c.eax);  // 0042CEAC mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 0042CEAE mov ecx, [eax+0x04]
        W32(c.esp + 0xA4u, c.edx);  // 0042CEB1 mov [esp+0xA4], edx
        c.edx = R32(c.eax + 0x8u);  // 0042CEB8 mov edx, [eax+0x08]
        LoadSS(c, 2, R32(c.esp + 0xA4u));  // 0042CEBB movss xmm2, dword ptr [esp+0xA4]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x12Cu));  // 0042CEC4 addss xmm2, [esp+0x12C]
        W32(c.esp + 0xACu, c.edx);  // 0042CECD mov [esp+0xAC], edx
        LoadSS(c, 0, R32(c.esp + 0xACu));  // 0042CED4 movss xmm0, dword ptr [esp+0xAC]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x7Cu));  // 0042CEDD addss xmm0, [esp+0x7C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 0042CEE3 addss xmm0, [0x007E5BF0]
        W32(c.esp + 0xA8u, c.ecx);  // 0042CEEB mov [esp+0xA8], ecx
        LoadSS(c, 1, R32(c.esp + 0xA8u));  // 0042CEF2 movss xmm1, dword ptr [esp+0xA8]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0xC0u));  // 0042CEFB addss xmm1, [esp+0xC0]
        W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 0042CF04 movss [esp+0x64], xmm2
        c.eax = R32(c.esp + 0x64u);  // 0042CF0A mov eax, [esp+0x64]
        W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 0042CF0E movss [esp+0x68], xmm1
        c.ecx = R32(c.esp + 0x68u);  // 0042CF14 mov ecx, [esp+0x68]
        W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0042CF18 movss [esp+0x6C], xmm0
        c.edx = R32(c.esp + 0x6Cu);  // 0042CF1E mov edx, [esp+0x6C]
        c.esp = c.esp + 0x18u;  // 0042CF22 add esp, 0x18
        goto loc_0042CFF9;  // 0042CF25 jmp 0x0042CFF9
    }
    Push(c, 0x14u);  // 0042CF2A push 0x14
    CallAt(c, R32(0x92222Cu), 0x0042CF32);  // 0042CF2C call [0x0092222C]
    Push(c, 0x14u);  // 0042CF32 push 0x14
    c.edi = c.eax;  // 0042CF34 mov edi, eax
    CallAt(c, R32(0x92222Cu), 0x0042CF3C);  // 0042CF36 call [0x0092222C]
    c.eax = c.eax - 0xAu;  // 0042CF3C sub eax, 0x0A
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0042CF3F cvtsi2ss xmm0, eax
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0042CF43 movss [esp+0x7C], xmm0
    c.edi = c.edi + 0xFFFFFFF6u;  // 0042CF49 add edi, 0xFFFFFFF6
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0042CF4C cvtsi2ss xmm0, edi
    Push(c, c.esi);  // 0042CF50 push esi
    W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 0042CF51 movss [esp+0x114], xmm0
    CallAt(c, 0x0011DB20, 0x0042CF5F);  // 0042CF5A call 0x0011DB20
    c.edi = c.eax;  // 0042CF5F mov edi, eax
    c.esp = c.esp + 0xCu;  // 0042CF61 add esp, 0x0C
    if (c.edi == 0) {  // 0042CF66 jnz 0x0042CF6D
        c.edi = 0x922E94u;  // 0042CF68 mov edi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 0042CF6D push 0xD60D0AE
    c.ecx = c.edi;  // 0042CF72 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0042CF79);  // 0042CF74 call 0x0011DB70
    if (c.eax == 0) {  // 0042CF7B jnz 0x0042CF8A
        Push(c, c.eax);  // 0042CF7D push eax
        Push(c, 0xD60D0AEu);  // 0042CF7E push 0xD60D0AE
        c.ecx = c.edi;  // 0042CF83 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0042CF8A);  // 0042CF85 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0042CF8A mov eax, [eax]
    Push(c, c.eax);  // 0042CF8C push eax
    c.ecx = c.esp + 0x148u;  // 0042CF8D lea ecx, [esp+0x148]
    Push(c, c.ecx);  // 0042CF94 push ecx
    CallAt(c, R32(0x922B20u), 0x0042CF9B);  // 0042CF95 call [0x00922B20]
    c.edx = R32(c.eax);  // 0042CF9B mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0042CF9D mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0042CFA0 mov [esp+0x60], edx
    c.edx = R32(c.eax + 0x8u);  // 0042CFA4 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x60u));  // 0042CFA7 movss xmm2, dword ptr [esp+0x60]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x110u));  // 0042CFAD addss xmm2, [esp+0x110]
    W32(c.esp + 0x64u, c.ecx);  // 0042CFB6 mov [esp+0x64], ecx
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 0042CFBA movss xmm1, dword ptr [esp+0x64]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x7Cu));  // 0042CFC0 addss xmm1, [esp+0x7C]
    W32(c.esp + 0x68u, c.edx);  // 0042CFC6 mov [esp+0x68], edx
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 0042CFCA movss xmm0, dword ptr [esp+0x68]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 0042CFD0 addss xmm0, [0x007E5BF0]
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 0042CFD8 movss [esp+0x70], xmm2
    c.eax = R32(c.esp + 0x70u);  // 0042CFDE mov eax, [esp+0x70]
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0042CFE2 movss [esp+0x74], xmm1
    c.ecx = R32(c.esp + 0x74u);  // 0042CFE8 mov ecx, [esp+0x74]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0042CFEC movss [esp+0x78], xmm0
    c.edx = R32(c.esp + 0x78u);  // 0042CFF2 mov edx, [esp+0x78]
    c.esp = c.esp + 0x8u;  // 0042CFF6 add esp, 0x08
loc_0042CFF9:
    W32(c.esp + 0x14u, c.eax);  // 0042CFF9 mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.ecx);  // 0042CFFD mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 0042D001 mov [esp+0x1C], edx
loc_0042D005:
    c.eax = R32(0x922E84u);  // 0042D005 mov eax, [0x00922E84]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0042D00A movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EF08u);  // 0042D010 subss xmm0, [0x0083EF08]
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0042D018 movss xmm1, dword ptr [esp+0x18]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0042D01E movss xmm2, dword ptr [esp+0x14]
    Push(c, c.eax);  // 0042D024 push eax
    Push(c, 0x0u);  // 0042D025 push 0x00
    c.ecx = c.esp + 0x104u;  // 0042D027 lea ecx, [esp+0x104]
    Push(c, c.ecx);  // 0042D02E push ecx
    c.edx = c.esp + 0x20u;  // 0042D02F lea edx, [esp+0x20]
    Push(c, c.edx);  // 0042D033 push edx
    c.eax = c.esp + 0xC4u;  // 0042D034 lea eax, [esp+0xC4]
    Push(c, c.eax);  // 0042D03B push eax
    W32(c.esp + 0x110u, c.xmm[2].u[0]);  // 0042D03C movss [esp+0x110], xmm2
    W32(c.esp + 0x114u, c.xmm[1].u[0]);  // 0042D045 movss [esp+0x114], xmm1
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 0042D04E movss [esp+0x118], xmm0
    CallAt(c, R32(0x922414u), 0x0042D05D);  // 0042D057 call [0x00922414]
    Push(c, 0x1Cu);  // 0042D05D push 0x1C
    CallAt(c, R32(0x922928u), 0x0042D065);  // 0042D05F call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0042D065 add esp, 0x18
    if (c.eax != 0) {  // 0042D06A jz 0x0042D0A1
        W32(c.eax, 0x7F4B84u);  // 0042D06C mov dword ptr [eax], 0x7F4B84
        W32(c.eax + 0x4u, 0x424680u);  // 0042D072 mov dword ptr [eax+0x04], 0x424680
        W32(c.eax + 0x8u, c.esi);  // 0042D079 mov [eax+0x08], esi
        c.edx = R32(c.esp + 0xB8u);  // 0042D07C mov edx, [esp+0xB8]
        c.ecx = c.eax + 0xCu;  // 0042D083 lea ecx, [eax+0x0C]
        W32(c.ecx, c.edx);  // 0042D086 mov [ecx], edx
        c.edx = R32(c.esp + 0xBCu);  // 0042D088 mov edx, [esp+0xBC]
        W32(c.ecx + 0x4u, c.edx);  // 0042D08F mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0xC0u);  // 0042D092 mov edx, [esp+0xC0]
        W32(c.ecx + 0x8u, c.edx);  // 0042D099 mov [ecx+0x08], edx
        W32(c.eax + 0x18u, c.ebp);  // 0042D09C mov [eax+0x18], ebp
        goto loc_0042D0A3;  // 0042D09F jmp 0x0042D0A3
    }
    c.eax = 0u;  // 0042D0A1 xor eax, eax
loc_0042D0A3:
    Push(c, 0x0u);  // 0042D0A3 push 0x00
    Push(c, c.eax);  // 0042D0A5 push eax
    Push(c, c.esi);  // 0042D0A6 push esi
    Push(c, 0x0u);  // 0042D0A7 push 0x00
    Push(c, 0x0u);  // 0042D0A9 push 0x00
    Push(c, 0x0u);  // 0042D0AB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042D0B3);  // 0042D0AD call [0x0092216C]
    c.eax = c.esp + 0x150u;  // 0042D0B3 lea eax, [esp+0x150]
    Push(c, c.esi);  // 0042D0BA push esi
    Push(c, c.eax);  // 0042D0BB push eax
    CallAt(c, R32(0x922B20u), 0x0042D0C2);  // 0042D0BC call [0x00922B20]
    c.ecx = R32(c.eax);  // 0042D0C2 mov ecx, [eax]
    W32(c.esp + 0x104u, c.ecx);  // 0042D0C4 mov [esp+0x104], ecx
    c.edx = R32(c.eax + 0x4u);  // 0042D0CB mov edx, [eax+0x04]
    W32(c.esp + 0x108u, c.edx);  // 0042D0CE mov [esp+0x108], edx
    c.eax = R32(c.eax + 0x8u);  // 0042D0D5 mov eax, [eax+0x08]
    c.ecx = c.esp + 0xD8u;  // 0042D0D8 lea ecx, [esp+0xD8]
    Push(c, c.ecx);  // 0042D0DF push ecx
    c.edx = c.esp + 0x108u;  // 0042D0E0 lea edx, [esp+0x108]
    Push(c, c.edx);  // 0042D0E7 push edx
    W32(c.esp + 0x114u, c.eax);  // 0042D0E8 mov [esp+0x114], eax
    CallAt(c, R32(0x922454u), 0x0042D0F5);  // 0042D0EF call [0x00922454]
    c.esp = c.esp + 0x28u;  // 0042D0F5 add esp, 0x28
    Push(c, 0x7F6260u);  // 0042D0F8 push 0x7F6260
    c.ecx = c.esp + 0x28u;  // 0042D0FD lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0042D106);  // 0042D101 call 0x0011EB50
    Push(c, 0x0u);  // 0042D106 push 0x00
    Push(c, 0x0u);  // 0042D108 push 0x00
    Push(c, 0x0u);  // 0042D10A push 0x00
    c.eax = c.esp + 0x30u;  // 0042D10C lea eax, [esp+0x30]
    Push(c, c.eax);  // 0042D110 push eax
    Push(c, c.esi);  // 0042D111 push esi
    W8(c.esp + 0x178u, uint8_t(0x2u));  // 0042D112 mov byte ptr [esp+0x178], 0x02
    CallAt(c, R32(0x9221DCu), 0x0042D120);  // 0042D11A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0042D120 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0042D123 lea ecx, [esp+0x24]
    W8(c.esp + 0x164u, uint8_t(0x1u));  // 0042D127 mov byte ptr [esp+0x164], 0x01
    CallAt(c, 0x0011D640, 0x0042D134);  // 0042D12F call 0x0011D640
    Push(c, 0x3DF5C28Fu);  // 0042D134 push 0x3DF5C28F
    CallAt(c, 0x0011E4B0, 0x0042D13E);  // 0042D139 call 0x0011E4B0
    c.esp = c.esp + 0x4u;  // 0042D13E add esp, 0x04
    goto loc_0042CC00;  // 0042D141 jmp 0x0042CC00
loc_0042D146:
    Push(c, c.ecx);  // 0042D146 push ecx
    c.eax = c.esp;  // 0042D147 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0042D149 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0042D14D mov [eax], esi
    CallAt(c, 0x0018FB10, 0x0042D154);  // 0042D14F call 0x0018FB10
    c.ecx = R32(c.eax);  // 0042D154 mov ecx, [eax]
    c.eax = c.esp;  // 0042D156 mov eax, esp
    W32(c.esp + 0xB4u, c.ecx);  // 0042D158 mov [esp+0xB4], ecx
    W32(c.esp + 0x14u, c.esp);  // 0042D15F mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0042D163 mov [eax], esi
    CallAt(c, 0x001904F0, 0x0042D16A);  // 0042D165 call 0x001904F0
    c.edx = R32(c.eax);  // 0042D16A mov edx, [eax]
    c.eax = R32(c.esp + 0xB4u);  // 0042D16C mov eax, [esp+0xB4]
    Push(c, c.eax);  // 0042D173 push eax
    c.ecx = c.edx;  // 0042D174 mov ecx, edx
    Push(c, c.ecx);  // 0042D176 push ecx
    W32(c.esp + 0xB0u, c.edx);  // 0042D177 mov [esp+0xB0], edx
    CallAt(c, R32(0x922238u), 0x0042D184);  // 0042D17E call [0x00922238]
    FstpF(c, c.esp + 0x94u);  // 0042D184 fstp [esp+0x94]
    c.edx = R32(c.esp + 0x94u);  // 0042D18B mov edx, [esp+0x94]
    Push(c, c.edx);  // 0042D192 push edx
    CallAt(c, 0x0011E4F0, 0x0042D198);  // 0042D193 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 0042D198 add esp, 0x10
    goto loc_0042C9B6;  // 0042D19B jmp 0x0042C9B6
}

// BroLvl_prologue_Md1044Scene (0043F490): calls the script interface's GScr_IsAlive, the script interface's ScrSentient_SetInt_30, the script interface's Ent_Set29C, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("md_1044"), the script interface's Scr_GetTurretTarget, the script interface's Ent_UseBy, BroLvl_prologue_PlayerAllowByMode, the script interface's Client_GetStance, Scr_Wait ("prone", "crouch"), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, BroScr_MortarThinkWithDefaults, Scr_Wait, the script interface's GScr_SetCvar ("g_gravity"), the script interface's ScrEnt_GetOrigin, the script interface's Client_ViewKick, the script interface's GScr_ShellShock ("default"), the script interface's GScr_PlayerTakeAllWeapons, the script interface's GScr_GetCvarInt ("g_gravity"), the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's GScr_MoverMoveGravity, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroScr_LetterboxFadeOn, BroLvl_prologue_Event4Scene; in an SEH frame, its script strings released
void BroLvl_prologue_Md1044Scene(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0043F490 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0043F496 push 0xFFFFFFFF
    Push(c, 0x33CA07u);  // 0043F498 push 0x33CA07
    Push(c, c.eax);  // 0043F49D push eax
    c.eax = R32(0x921CD0u);  // 0043F49E mov eax, [0x00921CD0]
    W32(c.fs_base, c.esp);  // 0043F4A3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 0043F4AA sub esp, 0x44
    Push(c, c.ebx);  // 0043F4AD push ebx
    Push(c, c.ebp);  // 0043F4AE push ebp
    Push(c, c.esi);  // 0043F4AF push esi
    Push(c, c.edi);  // 0043F4B0 push edi
    Push(c, c.eax);  // 0043F4B1 push eax
    CallAt(c, R32(0x922210u), 0x0043F4B8);  // 0043F4B2 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0043F4B8 add esp, 0x04
    if (c.eax == 0) goto loc_0043FB2D;  // 0043F4BD jz 0x0043FB2D
    c.ecx = R32(0x921CD0u);  // 0043F4C3 mov ecx, [0x00921CD0]
    c.ebx = 0x1u;  // 0043F4C9 mov ebx, 0x01
    Push(c, c.ebx);  // 0043F4CE push ebx
    Push(c, c.ecx);  // 0043F4CF push ecx
    CallAt(c, R32(0x922E0Cu), 0x0043F4D6);  // 0043F4D0 call [0x00922E0C]
    c.edx = R32(0x921CD0u);  // 0043F4D6 mov edx, [0x00921CD0]
    Push(c, 0x0u);  // 0043F4DC push 0x00
    Push(c, c.edx);  // 0043F4DE push edx
    CallAt(c, R32(0x92255Cu), 0x0043F4E5);  // 0043F4DF call [0x0092255C]
    c.eax = R32(0x921CBCu);  // 0043F4E5 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0043F4EA add esp, 0x10
    if (c.eax != 0) {  // 0043F4EF jz 0x0043F4F6
        c.eax = c.eax + 0x4u;  // 0043F4F1 add eax, 0x04
        goto loc_0043F4F8;  // 0043F4F4 jmp 0x0043F4F8
    }
    c.eax = 0u;  // 0043F4F6 xor eax, eax
loc_0043F4F8:
    LoadSS(c, 0, R32(0x83EC24u));  // 0043F4F8 movss xmm0, dword ptr [0x0083EC24]
    c.esi = R32(c.eax);  // 0043F500 mov esi, [eax]
    Push(c, 0x14u);  // 0043F502 push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0043F504 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x0043F510);  // 0043F50A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0043F510 add esp, 0x04
    if (c.eax != 0) {  // 0043F515 jz 0x0043F533
        c.ecx = R32(c.esp + 0x14u);  // 0043F517 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4BE4u);  // 0043F51B mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 0043F521 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 0043F528 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0043F52B mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0043F52E mov byte ptr [eax+0x10], bl
        goto loc_0043F535;  // 0043F531 jmp 0x0043F535
    }
    c.eax = 0u;  // 0043F533 xor eax, eax
loc_0043F535:
    Push(c, 0x0u);  // 0043F535 push 0x00
    Push(c, c.eax);  // 0043F537 push eax
    Push(c, c.esi);  // 0043F538 push esi
    Push(c, 0x0u);  // 0043F539 push 0x00
    Push(c, 0x0u);  // 0043F53B push 0x00
    Push(c, 0x0u);  // 0043F53D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0043F545);  // 0043F53F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0043F545 add esp, 0x18
    Push(c, 0x7F7694u);  // 0043F548 push 0x7F7694
    c.ecx = c.esp + 0x18u;  // 0043F54D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0043F556);  // 0043F551 call 0x0011EB50
    Push(c, 0x0u);  // 0043F556 push 0x00
    Push(c, 0x0u);  // 0043F558 push 0x00
    Push(c, 0x0u);  // 0043F55A push 0x00
    c.edx = c.esp + 0x20u;  // 0043F55C lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0043F560 push 0xD786B4C
    Push(c, c.edx);  // 0043F565 push edx
    W32(c.esp + 0x70u, 0x0u);  // 0043F566 mov dword ptr [esp+0x70], 0x00
    CallAt(c, R32(0x9221C4u), 0x0043F574);  // 0043F56E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0043F574 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0043F577 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0043F57B mov esi, eax
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 0043F57D mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0043F58A);  // 0043F585 call 0x0011D640
    Push(c, c.esi);  // 0043F58A push esi
    CallAt(c, R32(0x922588u), 0x0043F591);  // 0043F58B call [0x00922588]
    c.ecx = R32(0x921CD0u);  // 0043F591 mov ecx, [0x00921CD0]
    c.esp = c.esp + 0x4u;  // 0043F597 add esp, 0x04
    if (c.eax == c.ecx) {  // 0043F59C jnz 0x0043F5A9
        Push(c, c.ecx);  // 0043F59E push ecx
        Push(c, c.esi);  // 0043F59F push esi
        CallAt(c, R32(0x92252Cu), 0x0043F5A6);  // 0043F5A0 call [0x0092252C]
        c.esp = c.esp + 0x8u;  // 0043F5A6 add esp, 0x08
    }
    c.eax = R32(0x921CBCu);  // 0043F5A9 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0043F5B0 jz 0x0043F5B7
        c.ecx = c.eax + 0x4u;  // 0043F5B2 lea ecx, [eax+0x04]
        goto loc_0043F5B9;  // 0043F5B5 jmp 0x0043F5B9
    }
    c.ecx = 0u;  // 0043F5B7 xor ecx, ecx
loc_0043F5B9:
    c.eax = 0x70B89A4u;  // 0043F5B9 mov eax, 0x70B89A4
    Push(c, c.eax);  // 0043F5BE push eax
    Push(c, c.ecx);  // 0043F5BF push ecx
    c.ecx = R32(c.ecx);  // 0043F5C0 mov ecx, [ecx]
    c.eax = c.esp;  // 0043F5C2 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0043F5C4 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0043F5C8 mov [eax], ecx
    CallAt(c, 0x0041F1A0, 0x0043F5CF);  // 0043F5CA call 0x0041F1A0
    c.esp = c.esp + 0x8u;  // 0043F5CF add esp, 0x08
    Push(c, 0x0u);  // 0043F5D2 push 0x00
    c.ecx = c.esp + 0x14u;  // 0043F5D4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x0043F5DD);  // 0043F5D8 call 0x0011D5D0
    c.eax = R32(0x921CD0u);  // 0043F5DD mov eax, [0x00921CD0]
    c.edx = c.esp + 0x10u;  // 0043F5E2 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0043F5E6 push edx
    Push(c, c.eax);  // 0043F5E7 push eax
    W32(c.esp + 0x64u, c.ebx);  // 0043F5E8 mov [esp+0x64], ebx
    CallAt(c, R32(0x922600u), 0x0043F5F2);  // 0043F5EC call [0x00922600]
    c.ecx = c.esp + 0x18u;  // 0043F5F2 lea ecx, [esp+0x18]
    Push(c, 0x8367FCu);  // 0043F5F6 push 0x8367FC
    Push(c, c.ecx);  // 0043F5FB push ecx
    CallAt(c, 0x0011D7C0, 0x0043F601);  // 0043F5FC call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0043F601 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 0043F606 jz 0x0043F60F
        Push(c, 0x3F800000u);  // 0043F608 push 0x3F800000
        goto loc_0043F62A;  // 0043F60D jmp 0x0043F62A
    }
    c.edx = c.esp + 0x10u;  // 0043F60F lea edx, [esp+0x10]
    Push(c, 0x83AE7Cu);  // 0043F613 push 0x83AE7C
    Push(c, c.edx);  // 0043F618 push edx
    CallAt(c, 0x0011D7C0, 0x0043F61E);  // 0043F619 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0043F61E add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0043F632;  // 0043F623 jz 0x0043F632
    Push(c, 0x3F000000u);  // 0043F625 push 0x3F000000
loc_0043F62A:
    CallAt(c, 0x0011E4F0, 0x0043F62F);  // 0043F62A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0043F62F add esp, 0x04
loc_0043F632:
    LoadSS(c, 0, R32(0x7F7690u));  // 0043F632 movss xmm0, dword ptr [0x007F7690]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0043F63A movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7F768Cu));  // 0043F640 movss xmm0, dword ptr [0x007F768C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0043F648 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7F7688u));  // 0043F64E movss xmm0, dword ptr [0x007F7688]
    Push(c, 0x83AB88u);  // 0043F656 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0043F65B lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0043F65F movss [esp+0x30], xmm0
    CallAt(c, 0x0011EB50, 0x0043F66A);  // 0043F665 call 0x0011EB50
    c.eax = R32(0x921CD0u);  // 0043F66A mov eax, [0x00921CD0]
    Push(c, c.eax);  // 0043F66F push eax
    c.ecx = c.esp + 0x4Cu;  // 0043F670 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0043F674 push ecx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 0043F675 mov byte ptr [esp+0x64], 0x02
    CallAt(c, R32(0x922B20u), 0x0043F680);  // 0043F67A call [0x00922B20]
    c.edx = R32(c.eax);  // 0043F680 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0043F682 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0043F686 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0043F689 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0043F68D mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0043F690 push 0x00
    c.eax = c.esp + 0x3Cu;  // 0043F692 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0043F696 push eax
    c.ecx = c.esp + 0x24u;  // 0043F697 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0043F69B push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0043F69C mov [esp+0x4C], edx
    CallAt(c, R32(0x9222F0u), 0x0043F6A6);  // 0043F6A0 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0043F6A6 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0043F6A9 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 0043F6AD mov ebp, eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0043F6AF mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0043F6B8);  // 0043F6B3 call 0x0011D640
    c.edx = R32(0x921CD0u);  // 0043F6B8 mov edx, [0x00921CD0]
    Push(c, c.ebp);  // 0043F6BE push ebp
    Push(c, c.edx);  // 0043F6BF push edx
    CallAt(c, R32(0x9224FCu), 0x0043F6C6);  // 0043F6C0 call [0x009224FC]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0043F6C6 movss xmm0, dword ptr [0x0083EBA8]
    c.esp = c.esp + 0x8u;  // 0043F6CE add esp, 0x08
    Push(c, 0x83AB88u);  // 0043F6D1 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0043F6D6 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0043F6DA movss [esp+0x24], xmm0
    CallAt(c, 0x0011EB50, 0x0043F6E5);  // 0043F6E0 call 0x0011EB50
    c.eax = R32(0x921CD0u);  // 0043F6E5 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 0043F6EA push eax
    c.ecx = c.esp + 0x4Cu;  // 0043F6EB lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0043F6EF push ecx
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 0043F6F0 mov byte ptr [esp+0x64], 0x03
    CallAt(c, R32(0x922B20u), 0x0043F6FB);  // 0043F6F5 call [0x00922B20]
    c.edx = R32(c.eax);  // 0043F6FB mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0043F6FD mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0043F701 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0043F704 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0043F708 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0043F70B push 0x00
    c.eax = c.esp + 0x3Cu;  // 0043F70D lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0043F711 push eax
    c.ecx = c.esp + 0x24u;  // 0043F712 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0043F716 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0043F717 mov [esp+0x4C], edx
    CallAt(c, R32(0x9222F0u), 0x0043F721);  // 0043F71B call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0043F721 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0043F724 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0043F728 mov esi, eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0043F72A mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0043F733);  // 0043F72E call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0043F733 xorps xmm0, xmm0
    c.eax = 0xD4F7F8B4u;  // 0043F736 mov eax, 0xD4F7F8B4
    Push(c, c.eax);  // 0043F73B push eax
    c.eax = R32(0x922EA4u);  // 0043F73C mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0043F741 push eax
    Push(c, c.eax);  // 0043F742 push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0043F743 movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 0043F749 mov edx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0043F74D movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7F7684u));  // 0043F753 movss xmm0, dword ptr [0x007F7684]
    Push(c, c.eax);  // 0043F75B push eax
    c.eax = R32(c.esp + 0x28u);  // 0043F75C mov eax, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0043F760 movss [esp+0x2C], xmm0
    Push(c, c.edx);  // 0043F766 push edx
    c.ecx = R32(c.esp + 0x30u);  // 0043F767 mov ecx, [esp+0x30]
    Push(c, c.eax);  // 0043F76B push eax
    Push(c, c.ecx);  // 0043F76C push ecx
    Push(c, c.ecx);  // 0043F76D push ecx
    c.eax = c.esp;  // 0043F76E mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0043F770 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0043F774 mov [eax], esi
    CallAt(c, 0x0016FA40, 0x0043F77B);  // 0043F776 call 0x0016FA40
    Push(c, 0x3E800000u);  // 0043F77B push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0043F785);  // 0043F780 call 0x0011E4F0
    Push(c, 0x7F7680u);  // 0043F785 push 0x7F7680
    Push(c, 0x83365Cu);  // 0043F78A push 0x83365C
    CallAt(c, R32(0x9222E4u), 0x0043F795);  // 0043F78F call [0x009222E4]
    c.edx = R32(0x921CD0u);  // 0043F795 mov edx, [0x00921CD0]
    Push(c, c.edx);  // 0043F79B push edx
    c.eax = c.esp + 0x78u;  // 0043F79C lea eax, [esp+0x78]
    Push(c, c.eax);  // 0043F7A0 push eax
    CallAt(c, R32(0x922B20u), 0x0043F7A7);  // 0043F7A1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0043F7A7 mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 0043F7A9 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 0043F7AD mov edx, [eax+0x04]
    c.ecx = c.esp + 0x64u;  // 0043F7B0 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0043F7B4 push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 0043F7B5 mov [esp+0x6C], edx
    c.edx = R32(0x921CD0u);  // 0043F7B9 mov edx, [0x00921CD0]
    c.eax = R32(c.eax + 0x8u);  // 0043F7BF mov eax, [eax+0x08]
    Push(c, 0x7Fu);  // 0043F7C2 push 0x7F
    Push(c, c.edx);  // 0043F7C4 push edx
    W32(c.esp + 0x78u, c.eax);  // 0043F7C5 mov [esp+0x78], eax
    CallAt(c, R32(0x92262Cu), 0x0043F7CF);  // 0043F7C9 call [0x0092262C]
    c.esp = c.esp + 0x40u;  // 0043F7CF add esp, 0x40
    Push(c, 0x831F70u);  // 0043F7D2 push 0x831F70
    c.ecx = c.esp + 0x18u;  // 0043F7D7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0043F7E0);  // 0043F7DB call 0x0011EB50
    c.ecx = R32(0x921CD0u);  // 0043F7E0 mov ecx, [0x00921CD0]
    Push(c, 0x40000000u);  // 0043F7E6 push 0x40000000
    c.eax = c.esp + 0x18u;  // 0043F7EB lea eax, [esp+0x18]
    Push(c, c.eax);  // 0043F7EF push eax
    Push(c, c.ecx);  // 0043F7F0 push ecx
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 0043F7F1 mov byte ptr [esp+0x68], 0x04
    CallAt(c, R32(0x922624u), 0x0043F7FC);  // 0043F7F6 call [0x00922624]
    c.esp = c.esp + 0xCu;  // 0043F7FC add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0043F7FF lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0043F803 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0043F80C);  // 0043F807 call 0x0011D640
    c.edx = R32(0x921CD0u);  // 0043F80C mov edx, [0x00921CD0]
    Push(c, c.edx);  // 0043F812 push edx
    CallAt(c, R32(0x9227D0u), 0x0043F819);  // 0043F813 call [0x009227D0]
    Push(c, 0x83365Cu);  // 0043F819 push 0x83365C
    CallAt(c, R32(0x9222DCu), 0x0043F824);  // 0043F81E call [0x009222DC]
    c.eax = 0u - c.eax;  // 0043F824 neg eax
    c.edi = c.eax;  // 0043F826 mov edi, eax
    c.eax = R32(0x921CD0u);  // 0043F828 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 0043F82D push eax
    c.ecx = c.esp + 0x54u;  // 0043F82E lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0043F832 push ecx
    CallAt(c, R32(0x922B20u), 0x0043F839);  // 0043F833 call [0x00922B20]
    c.edx = R32(c.eax);  // 0043F839 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 0043F83B mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 0043F83F mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0043F842 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 0043F846 mov edx, [eax+0x08]
    c.eax = c.esp + 0x34u;  // 0043F849 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0043F84D push eax
    c.ecx = c.esp + 0x44u;  // 0043F84E lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0043F852 push ecx
    W32(c.esp + 0x50u, c.edx);  // 0043F853 mov [esp+0x50], edx
    CallAt(c, R32(0x922268u), 0x0043F85D);  // 0043F857 call [0x00922268]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0043F85D fstp st0
    c.edx = R32(0x921CD0u);  // 0043F85F mov edx, [0x00921CD0]
    Push(c, c.edx);  // 0043F865 push edx
    c.eax = c.esp + 0x64u;  // 0043F866 lea eax, [esp+0x64]
    Push(c, c.eax);  // 0043F86A push eax
    CallAt(c, R32(0x922B20u), 0x0043F871);  // 0043F86B call [0x00922B20]
    c.ecx = R32(c.eax);  // 0043F871 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0043F873 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0043F876 mov eax, [eax+0x08]
    c.esp = c.esp + 0x20u;  // 0043F879 add esp, 0x20
    W32(c.esp + 0x30u, c.ecx);  // 0043F87C mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 0043F880 mov [esp+0x34], edx
    c.esi = R32(c.esp + 0x20u);  // 0043F884 mov esi, [esp+0x20]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0043F888 movss xmm0, dword ptr [esp+0x2C]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0043F88E movss xmm1, dword ptr [esp+0x28]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 0043F894 movss xmm2, dword ptr [esp+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 0043F89A subss xmm1, [esp+0x34]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 0043F8A0 subss xmm2, [esp+0x30]
    W32(c.esp + 0x20u, c.esi);  // 0043F8A6 mov [esp+0x20], esi
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 0043F8AA movss xmm3, dword ptr [esp+0x20]
    W32(c.esp + 0x1Cu, c.esi);  // 0043F8B0 mov [esp+0x1C], esi
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x1Cu));  // 0043F8B4 mulss xmm3, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 0043F8BA movss [esp+0x20], xmm3
    LoadSS(c, 3, R32(0x83EB24u));  // 0043F8C0 movss xmm3, dword ptr [0x0083EB24]
    c.ecx = R32(c.esp + 0x20u);  // 0043F8C8 mov ecx, [esp+0x20]
    c.xmm[4].f[0] = float(int32_t(c.edi));  // 0043F8CC cvtsi2ss xmm4, edi
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0043F8D0 mulss xmm4, xmm3
    W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 0043F8D4 movss [esp+0x1C], xmm4
    c.edx = R32(c.esp + 0x1Cu);  // 0043F8DA mov edx, [esp+0x1C]
    W32(c.esp + 0x38u, c.eax);  // 0043F8DE mov [esp+0x38], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 0043F8E2 subss xmm0, [esp+0x38]
    c.eax = R32(0x921CBCu);  // 0043F8E8 mov eax, [0x00921CBC]
    ua = c.eax;
    W32(c.esp + 0x20u, c.ecx);  // 0043F8EF mov [esp+0x20], ecx
    LoadSS(c, 4, R32(c.esp + 0x20u));  // 0043F8F3 movss xmm4, dword ptr [esp+0x20]
    W32(c.esp + 0x1Cu, c.edx);  // 0043F8F9 mov [esp+0x1C], edx
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x1Cu));  // 0043F8FD mulss xmm4, [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 0043F903 subss xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0043F907 mulss xmm0, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0043F90B mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0043F90F mulss xmm2, xmm3
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 0043F913 movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0043F919 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0043F91F movss [esp+0x44], xmm0
    if (ua != 0) {  // 0043F925 jz 0x0043F92C
        c.eax = c.eax + 0x4u;  // 0043F927 add eax, 0x04
        goto loc_0043F92E;  // 0043F92A jmp 0x0043F92E
    }
    c.eax = 0u;  // 0043F92C xor eax, eax
loc_0043F92E:
    LoadSS(c, 0, R32(0x83EBF8u));  // 0043F92E movss xmm0, dword ptr [0x0083EBF8]
    c.edi = R32(c.eax);  // 0043F936 mov edi, [eax]
    W32(c.esp + 0x20u, c.esi);  // 0043F938 mov [esp+0x20], esi
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0043F93C movss xmm1, dword ptr [esp+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0043F942 mulss xmm1, xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0043F946 movss [esp+0x18], xmm1
    W32(c.esp + 0x20u, c.esi);  // 0043F94C mov [esp+0x20], esi
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0043F950 movss xmm1, dword ptr [esp+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0043F956 mulss xmm1, xmm3
    Push(c, 0x18u);  // 0043F95A push 0x18
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0043F95C movss [esp+0x20], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0043F962 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922928u), 0x0043F96E);  // 0043F968 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0043F96E add esp, 0x04
    ua = c.eax;
    c.ebx = 0x41F2A0u;  // 0043F973 mov ebx, 0x41F2A0
    if (ua != 0) {  // 0043F978 jz 0x0043F99D
        c.ecx = R32(c.esp + 0x20u);  // 0043F97A mov ecx, [esp+0x20]
        c.edx = R32(c.esp + 0x1Cu);  // 0043F97E mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4BF0u);  // 0043F982 mov dword ptr [eax], 0x7F4BF0
        W32(c.eax + 0x4u, c.ebx);  // 0043F988 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 0043F98B mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0043F98E mov [eax+0x0C], ecx
        c.ecx = R32(c.esp + 0x18u);  // 0043F991 mov ecx, [esp+0x18]
        W32(c.eax + 0x10u, c.edx);  // 0043F995 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 0043F998 mov [eax+0x14], ecx
        goto loc_0043F99F;  // 0043F99B jmp 0x0043F99F
    }
    c.eax = 0u;  // 0043F99D xor eax, eax
loc_0043F99F:
    Push(c, 0x0u);  // 0043F99F push 0x00
    Push(c, c.eax);  // 0043F9A1 push eax
    Push(c, c.edi);  // 0043F9A2 push edi
    Push(c, 0x0u);  // 0043F9A3 push 0x00
    Push(c, 0x0u);  // 0043F9A5 push 0x00
    Push(c, 0x0u);  // 0043F9A7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0043F9AF);  // 0043F9A9 call [0x0092216C]
    Push(c, 0x0u);  // 0043F9AF push 0x00
    CallAt(c, 0x0011E540, 0x0043F9B6);  // 0043F9B1 call 0x0011E540
    Push(c, 0x40000000u);  // 0043F9B6 push 0x40000000
    c.edx = c.esp + 0x5Cu;  // 0043F9BB lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0043F9BF push edx
    Push(c, c.ebp);  // 0043F9C0 push ebp
    CallAt(c, R32(0x9227A4u), 0x0043F9C7);  // 0043F9C1 call [0x009227A4]
    c.eax = R32(0x921CBCu);  // 0043F9C7 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x28u;  // 0043F9CC add esp, 0x28
    if (c.eax != 0) {  // 0043F9D1 jz 0x0043F9D8
        c.eax = c.eax + 0x4u;  // 0043F9D3 add eax, 0x04
        goto loc_0043F9DA;  // 0043F9D6 jmp 0x0043F9DA
    }
    c.eax = 0u;  // 0043F9D8 xor eax, eax
loc_0043F9DA:
    c.edi = R32(c.eax);  // 0043F9DA mov edi, [eax]
    Push(c, 0x14u);  // 0043F9DC push 0x14
    CallAt(c, R32(0x922928u), 0x0043F9E4);  // 0043F9DE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0043F9E4 add esp, 0x04
    if (c.eax != 0) {  // 0043F9E9 jz 0x0043FA03
        W32(c.eax, 0x7F4BFCu);  // 0043F9EB mov dword ptr [eax], 0x7F4BFC
        W32(c.eax + 0x4u, 0x41EF60u);  // 0043F9F1 mov dword ptr [eax+0x04], 0x41EF60
        W32(c.eax + 0x8u, c.edi);  // 0043F9F8 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0043F9FB mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 0043F9FE mov [eax+0x10], ebp
        goto loc_0043FA05;  // 0043FA01 jmp 0x0043FA05
    }
    c.eax = 0u;  // 0043FA03 xor eax, eax
loc_0043FA05:
    Push(c, 0x0u);  // 0043FA05 push 0x00
    Push(c, c.eax);  // 0043FA07 push eax
    Push(c, c.edi);  // 0043FA08 push edi
    Push(c, 0x0u);  // 0043FA09 push 0x00
    Push(c, 0x0u);  // 0043FA0B push 0x00
    Push(c, 0x0u);  // 0043FA0D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0043FA15);  // 0043FA0F call [0x0092216C]
    W32(c.esp + 0x38u, c.esi);  // 0043FA15 mov [esp+0x38], esi
    x87_push(c, double(F(c.esp + 0x38u)));  // 0043FA19 fld [esp+0x38]
    { uint32_t ea = (uint32_t)(0x83EC24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0043FA1D fmul [0x0083EC24]
    FstpF(c, c.esp + 0x38u);  // 0043FA23 fstp [esp+0x38]
    c.eax = R32(c.esp + 0x38u);  // 0043FA27 mov eax, [esp+0x38]
    Push(c, c.eax);  // 0043FA2B push eax
    CallAt(c, 0x0011E4F0, 0x0043FA31);  // 0043FA2C call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 0043FA31 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x1Cu;  // 0043FA36 add esp, 0x1C
    if (c.eax != 0) {  // 0043FA3B jz 0x0043FA42
        c.eax = c.eax + 0x4u;  // 0043FA3D add eax, 0x04
        goto loc_0043FA44;  // 0043FA40 jmp 0x0043FA44
    }
    c.eax = 0u;  // 0043FA42 xor eax, eax
loc_0043FA44:
    c.edi = R32(c.eax);  // 0043FA44 mov edi, [eax]
    W32(c.esp + 0x20u, c.esi);  // 0043FA46 mov [esp+0x20], esi
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0043FA4A movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBF8u));  // 0043FA50 mulss xmm0, [0x0083EBF8]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0043FA58 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0043FA5E movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x18u);  // 0043FA66 push 0x18
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0043FA68 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922928u), 0x0043FA74);  // 0043FA6E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0043FA74 add esp, 0x04
    if (c.eax != 0) {  // 0043FA79 jz 0x0043FAA0
        c.ecx = R32(c.esp + 0x20u);  // 0043FA7B mov ecx, [esp+0x20]
        c.edx = R32(c.esp + 0x1Cu);  // 0043FA7F mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4BF0u);  // 0043FA83 mov dword ptr [eax], 0x7F4BF0
        W32(c.eax + 0x4u, c.ebx);  // 0043FA89 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 0043FA8C mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0043FA8F mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 0043FA92 mov [eax+0x10], edx
        c.ecx = R32(0x922EA4u);  // 0043FA95 mov ecx, [0x00922EA4]
        W32(c.eax + 0x14u, c.ecx);  // 0043FA9B mov [eax+0x14], ecx
        goto loc_0043FAA2;  // 0043FA9E jmp 0x0043FAA2
    }
    c.eax = 0u;  // 0043FAA0 xor eax, eax
loc_0043FAA2:
    Push(c, 0x0u);  // 0043FAA2 push 0x00
    Push(c, c.eax);  // 0043FAA4 push eax
    Push(c, c.edi);  // 0043FAA5 push edi
    Push(c, 0x0u);  // 0043FAA6 push 0x00
    Push(c, 0x0u);  // 0043FAA8 push 0x00
    Push(c, 0x0u);  // 0043FAAA push 0x00
    CallAt(c, R32(0x92216Cu), 0x0043FAB2);  // 0043FAAC call [0x0092216C]
    W32(c.esp + 0x38u, c.esi);  // 0043FAB2 mov [esp+0x38], esi
    x87_push(c, double(F(c.esp + 0x38u)));  // 0043FAB6 fld [esp+0x38]
    { uint32_t ea = (uint32_t)(0x83EB58u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0043FABA fmul [0x0083EB58]
    FstpF(c, c.esp + 0x38u);  // 0043FAC0 fstp [esp+0x38]
    c.edx = R32(c.esp + 0x38u);  // 0043FAC4 mov edx, [esp+0x38]
    Push(c, c.edx);  // 0043FAC8 push edx
    CallAt(c, 0x0011E4F0, 0x0043FACE);  // 0043FAC9 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 0043FACE mov eax, [0x00921CBC]
    c.esp = c.esp + 0x1Cu;  // 0043FAD3 add esp, 0x1C
    if (c.eax != 0) {  // 0043FAD8 jz 0x0043FADF
        c.eax = c.eax + 0x4u;  // 0043FADA add eax, 0x04
        goto loc_0043FAE1;  // 0043FADD jmp 0x0043FAE1
    }
    c.eax = 0u;  // 0043FADF xor eax, eax
loc_0043FAE1:
    c.esi = R32(c.eax);  // 0043FAE1 mov esi, [eax]
    Push(c, 0x10u);  // 0043FAE3 push 0x10
    CallAt(c, R32(0x922928u), 0x0043FAEB);  // 0043FAE5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0043FAEB add esp, 0x04
    if (c.eax != 0) {  // 0043FAF0 jz 0x0043FB07
        W32(c.eax, 0x7F4A28u);  // 0043FAF2 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x436A40u);  // 0043FAF8 mov dword ptr [eax+0x04], 0x436A40
        W32(c.eax + 0x8u, c.esi);  // 0043FAFF mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0043FB02 mov [eax+0x0C], ebp
        goto loc_0043FB09;  // 0043FB05 jmp 0x0043FB09
    }
    c.eax = 0u;  // 0043FB07 xor eax, eax
loc_0043FB09:
    Push(c, 0x0u);  // 0043FB09 push 0x00
    Push(c, c.eax);  // 0043FB0B push eax
    Push(c, c.esi);  // 0043FB0C push esi
    Push(c, 0x0u);  // 0043FB0D push 0x00
    Push(c, 0x0u);  // 0043FB0F push 0x00
    Push(c, 0x0u);  // 0043FB11 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0043FB19);  // 0043FB13 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0043FB19 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0043FB1C lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 0043FB20 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0043FB2D);  // 0043FB28 call 0x0011D640
loc_0043FB2D:
    c.ecx = R32(c.esp + 0x54u);  // 0043FB2D mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 0043FB31 pop edi
    c.esi = Pop(c);  // 0043FB32 pop esi
    c.ebp = Pop(c);  // 0043FB33 pop ebp
    W32(c.fs_base, c.ecx);  // 0043FB34 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0043FB3B pop ebx
    c.esp = c.esp + 0x50u;  // 0043FB3C add esp, 0x50
    return Ret(c);  // 0043FB3F ret
}

// BroLvl_prologue_Event1Panzer1 (00441880): calls Scr_GetEntArray ("event1_panzer1_allies"), DynArray_Resize ("event1_panzer1_allies"), the script interface's Scr_StalingradSpawn, the script interface's GScr_GetEntArray ("event1_panzer1_invisible_dude"), the script interface's GScr_ForceSpawn, BroScr_WaitFinishedSpawning, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event1_panzer1_trigger"), Scr_WaitTill, BroLvl_prologue_ClearDeathCallbacksAndDelete, BroLvl_prologue_SpawnVehicleDrone ("event1_panzer1_path"), the script interface's ScrEnt_SetTargetname ("event1_panzer1"), Scr_StartThread_ent_str_PROLOGUE ("event1_panzer1_dudes"), BroLvl_prologue_SpawnVehicleDrone ("event1_sherman3a_path"), the script interface's ScrEnt_SetTargetname ("sherman3a"), ScrField_Default_1E46F957, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("event1_sherman_targets"), PtrVector_Assign_PROLOGUE_45C270, BroLvl_prologue_AddToKeyArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "md_550"), the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, BroLvl_prologue_SpawnVehicleDrone ("event1_panzer_killer_path"), the script interface's GScr_GetVehicleNode ("targetname", "md_605"), the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, the script interface's GScr_Vehicle_SetSpeed, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_WaitTill, the script interface's ScrEnt_SetHealth, the script interface's ScrEnt_GetHealth, the script interface's GScr_Vehicle_FireWeapon, Scr_Wait, the script interface's ScrEnt_GetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_SetSpeedMode2, Scr_Free (2 times); sets to 1 the bytes +0x5C, +0x1C, +0x18 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_Event1Panzer1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00441880 push 0xFFFFFFFF
    Push(c, 0x33CAB5u);  // 00441882 push 0x33CAB5
    c.eax = R32(c.fs_base);  // 00441887 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0044188D push eax
    W32(c.fs_base, c.esp);  // 0044188E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00441895 sub esp, 0x38
    Push(c, c.ebx);  // 00441898 push ebx
    c.ebx = 0u;  // 00441899 xor ebx, ebx
    Push(c, c.esi);  // 0044189B push esi
    Push(c, c.edi);  // 0044189C push edi
    W32(c.esp + 0x20u, c.ebx);  // 0044189D mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 004418A1 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 004418A5 mov [esp+0x28], ebx
    Push(c, 0x7F774Cu);  // 004418A9 push 0x7F774C
    c.ecx = c.esp + 0x18u;  // 004418AE lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 004418B2 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x004418BB);  // 004418B6 call 0x0011EB50
    Push(c, c.ebx);  // 004418BB push ebx
    c.ecx = c.esp + 0x24u;  // 004418BC lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004418C0 push ecx
    c.eax = 0xD786B4Cu;  // 004418C1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004418C6 push eax
    c.edx = c.esp + 0x20u;  // 004418C7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004418CB push edx
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 004418CC mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011F5D0, 0x004418D6);  // 004418D1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004418D6 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004418D9 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004418DD mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004418E6);  // 004418E1 call 0x0011D640
    c.edx = R32(c.esp + 0x28u);  // 004418E6 mov edx, [esp+0x28]
    c.eax = 0u;  // 004418EA xor eax, eax
    c.esi = 0u;  // 004418EC xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 004418F0 setnle al
    if (c.eax == c.ebx) goto loc_00441969;  // 004418F5 jz 0x00441969
    goto loc_00441900;  // 004418F7 jmp 0x00441900
loc_00441900:
    Push(c, 0x7F774Cu);  // 00441900 push 0x7F774C
    c.ecx = c.esp + 0x18u;  // 00441905 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0044190E);  // 00441909 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x28u);
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 00441912 mov byte ptr [esp+0x4C], 0x02
    if (ua < ub) {  // 00441917 jnb 0x00441922
        c.eax = R32(c.esp + 0x20u);  // 00441919 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 0044191D lea eax, [eax+esi*4]
        goto loc_0044193A;  // 00441920 jmp 0x0044193A
    }
    c.eax = c.esi + 0x1u;  // 00441922 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00441925 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00441928 push ecx
    Push(c, c.eax);  // 00441929 push eax
    c.ecx = c.esp + 0x28u;  // 0044192A lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00441933);  // 0044192E call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 00441933 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 00441937 lea eax, [edx+esi*4]
loc_0044193A:
    c.eax = R32(c.eax);  // 0044193A mov eax, [eax]
    Push(c, c.ebx);  // 0044193C push ebx
    c.ecx = c.esp + 0x18u;  // 0044193D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00441941 push ecx
    Push(c, c.eax);  // 00441942 push eax
    CallAt(c, R32(0x92251Cu), 0x00441949);  // 00441943 call [0x0092251C]
    c.esp = c.esp + 0xCu;  // 00441949 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0044194C lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00441950 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00441959);  // 00441954 call 0x0011D640
    c.edx = R32(c.esp + 0x28u);  // 00441959 mov edx, [esp+0x28]
    c.esi = c.esi + 1u;  // 0044195D inc esi
    c.eax = 0u;  // 0044195E xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00441962 setl al
    if (c.eax != c.ebx) goto loc_00441900;  // 00441967 jnz 0x00441900
loc_00441969:
    Push(c, 0x7F772Cu);  // 00441969 push 0x7F772C
    c.ecx = c.esp + 0x18u;  // 0044196E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00441977);  // 00441972 call 0x0011EB50
    Push(c, c.ebx);  // 00441977 push ebx
    Push(c, c.ebx);  // 00441978 push ebx
    Push(c, c.ebx);  // 00441979 push ebx
    c.edx = c.esp + 0x20u;  // 0044197A lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0044197E push 0xD786B4C
    Push(c, c.edx);  // 00441983 push edx
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 00441984 mov byte ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221C4u), 0x0044198F);  // 00441989 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0044198F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00441992 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00441996 mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00441998 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004419A1);  // 0044199C call 0x0011D640
    Push(c, c.ebx);  // 004419A1 push ebx
    Push(c, c.esi);  // 004419A2 push esi
    CallAt(c, R32(0x922520u), 0x004419A9);  // 004419A3 call [0x00922520]
    c.esi = c.eax;  // 004419A9 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004419AB add esp, 0x04
    c.eax = c.esp;  // 004419AE mov eax, esp
    W32(c.eax, c.esi);  // 004419B0 mov [eax], esi
    c.eax = c.esp + 0x13u;  // 004419B2 lea eax, [esp+0x13]
    W32(c.esp + 0x20u, c.esp);  // 004419B6 mov [esp+0x20], esp
    Push(c, c.eax);  // 004419BA push eax
    CallAt(c, 0x0019CE50, 0x004419C0);  // 004419BB call 0x0019CE50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004419C0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004419C2 add esp, 0x08
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_00441A02;  // 004419C7 jnz 0x00441A02
    Push(c, 0x10u);  // 004419C9 push 0x10
    CallAt(c, R32(0x922928u), 0x004419D1);  // 004419CB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004419D1 add esp, 0x04
    if (c.eax != c.ebx) {  // 004419D6 jz 0x004419F1
        W32(c.eax, 0x7F4A1Cu);  // 004419D8 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4263F0u);  // 004419DE mov dword ptr [eax+0x04], 0x4263F0
        W32(c.eax + 0x8u, c.esi);  // 004419E5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xF4240u);  // 004419E8 mov dword ptr [eax+0x0C], 0xF4240
        goto loc_004419F3;  // 004419EF jmp 0x004419F3
    }
    c.eax = 0u;  // 004419F1 xor eax, eax
loc_004419F3:
    Push(c, c.ebx);  // 004419F3 push ebx
    Push(c, c.eax);  // 004419F4 push eax
    Push(c, c.esi);  // 004419F5 push esi
    Push(c, c.ebx);  // 004419F6 push ebx
    Push(c, c.ebx);  // 004419F7 push ebx
    Push(c, c.ebx);  // 004419F8 push ebx
    CallAt(c, R32(0x92216Cu), 0x004419FF);  // 004419F9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004419FF add esp, 0x18
loc_00441A02:
    Push(c, 0x7F7714u);  // 00441A02 push 0x7F7714
    c.ecx = c.esp + 0x18u;  // 00441A07 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00441A10);  // 00441A0B call 0x0011EB50
    Push(c, c.ebx);  // 00441A10 push ebx
    Push(c, c.ebx);  // 00441A11 push ebx
    Push(c, c.ebx);  // 00441A12 push ebx
    c.ecx = c.esp + 0x20u;  // 00441A13 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00441A17 push 0xD786B4C
    Push(c, c.ecx);  // 00441A1C push ecx
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 00441A1D mov byte ptr [esp+0x60], 0x04
    CallAt(c, R32(0x9221C4u), 0x00441A28);  // 00441A22 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00441A28 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00441A2B lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00441A2F mov edi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00441A31 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00441A3A);  // 00441A35 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00441A3A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00441A3F push eax
    Push(c, c.ecx);  // 00441A40 push ecx
    c.eax = c.esp;  // 00441A41 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00441A43 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 00441A47 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00441A4E);  // 00441A49 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00441A4E add esp, 0x04
    c.eax = c.esp;  // 00441A51 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00441A53 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00441A57 mov [eax], esi
    CallAt(c, 0x004205B0, 0x00441A5E);  // 00441A59 call 0x004205B0
    c.eax = R32(0x921CBCu);  // 00441A5E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 00441A63 add esp, 0x04
    if (c.eax != c.ebx) {  // 00441A68 jz 0x00441A6F
        c.esi = c.eax + 0x4u;  // 00441A6A lea esi, [eax+0x04]
        goto loc_00441A71;  // 00441A6D jmp 0x00441A71
    }
    c.esi = 0u;  // 00441A6F xor esi, esi
loc_00441A71:
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00441A71 mov byte ptr [esp+0x18], bl
    c.edx = R32(c.esp + 0x18u);  // 00441A75 mov edx, [esp+0x18]
    Push(c, c.edx);  // 00441A79 push edx
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00441A7A mov byte ptr [esp+0x1C], bl
    c.eax = R32(c.esp + 0x1Cu);  // 00441A7E mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00441A82 push eax
    Push(c, c.ecx);  // 00441A83 push ecx
    c.ecx = c.esp;  // 00441A84 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00441A86 mov [esp+0x28], esp
    Push(c, 0x7F7700u);  // 00441A8A push 0x7F7700
    CallAt(c, 0x0011EB50, 0x00441A94);  // 00441A8F call 0x0011EB50
    c.eax = 0x9B9346CEu;  // 00441A94 mov eax, 0x9B9346CE
    Push(c, c.eax);  // 00441A99 push eax
    Push(c, c.ecx);  // 00441A9A push ecx
    c.ecx = R32(c.esi);  // 00441A9B mov ecx, [esi]
    c.eax = c.esp;  // 00441A9D mov eax, esp
    c.edx = c.esp + 0x2Cu;  // 00441A9F lea edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.esp);  // 00441AA3 mov [esp+0x30], esp
    Push(c, c.edx);  // 00441AA7 push edx
    W32(c.eax, c.ecx);  // 00441AA8 mov [eax], ecx
    CallAt(c, 0x0041A2F0, 0x00441AAF);  // 00441AAA call 0x0041A2F0
    c.esp = c.esp + 0x18u;  // 00441AAF add esp, 0x18
    Push(c, 0x7F759Cu);  // 00441AB2 push 0x7F759C
    c.ecx = c.esp + 0x18u;  // 00441AB7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00441AC0);  // 00441ABB call 0x0011EB50
    Push(c, c.ecx);  // 00441AC0 push ecx
    c.eax = c.esp + 0x18u;  // 00441AC1 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 00441AC5 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00441AC7 mov [esp+0x20], esp
    Push(c, c.eax);  // 00441ACB push eax
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 00441ACC mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011D5E0, 0x00441AD6);  // 00441AD1 call 0x0011D5E0
    c.edi = R32(c.esp + 0x1Cu);  // 00441AD6 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 00441ADA push edi
    CallAt(c, R32(0x922B54u), 0x00441AE1);  // 00441ADB call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00441AE1 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00441AE4 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00441AE8 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00441AF1);  // 00441AEC call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00441AF1 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00441AF8 jz 0x00441AFF
        c.esi = c.eax + 0x4u;  // 00441AFA lea esi, [eax+0x04]
        goto loc_00441B01;  // 00441AFD jmp 0x00441B01
    }
    c.esi = 0u;  // 00441AFF xor esi, esi
loc_00441B01:
    Push(c, 0x7F730Cu);  // 00441B01 push 0x7F730C
    c.ecx = c.esp + 0x1Cu;  // 00441B06 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00441B0F);  // 00441B0A call 0x0011EB50
    Push(c, c.eax);  // 00441B0F push eax
    Push(c, c.ecx);  // 00441B10 push ecx
    c.ecx = R32(c.esi);  // 00441B11 mov ecx, [esi]
    c.eax = c.esp;  // 00441B13 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00441B15 mov [esp+0x24], esp
    Push(c, 0x43FB40u);  // 00441B19 push 0x43FB40
    Push(c, c.ebx);  // 00441B1E push ebx
    Push(c, c.ebx);  // 00441B1F push ebx
    Push(c, c.ebx);  // 00441B20 push ebx
    Push(c, c.ebx);  // 00441B21 push ebx
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 00441B22 mov byte ptr [esp+0x68], 0x06
    W32(c.eax, c.ecx);  // 00441B27 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00441B2E);  // 00441B29 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00441B2E add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 00441B31 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00441B35 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00441B3E);  // 00441B39 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00441B3E mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00441B45 jz 0x00441B4C
        c.esi = c.eax + 0x4u;  // 00441B47 lea esi, [eax+0x04]
        goto loc_00441B4E;  // 00441B4A jmp 0x00441B4E
    }
    c.esi = 0u;  // 00441B4C xor esi, esi
loc_00441B4E:
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00441B4E mov byte ptr [esp+0x18], bl
    c.edx = R32(c.esp + 0x18u);  // 00441B52 mov edx, [esp+0x18]
    Push(c, c.edx);  // 00441B56 push edx
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00441B57 mov byte ptr [esp+0x1C], 0x01
    c.eax = R32(c.esp + 0x1Cu);  // 00441B5C mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00441B60 push eax
    Push(c, c.ecx);  // 00441B61 push ecx
    c.ecx = c.esp;  // 00441B62 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00441B64 mov [esp+0x28], esp
    Push(c, 0x7F76E8u);  // 00441B68 push 0x7F76E8
    CallAt(c, 0x0011EB50, 0x00441B72);  // 00441B6D call 0x0011EB50
    c.eax = 0x1668B852u;  // 00441B72 mov eax, 0x1668B852
    Push(c, c.eax);  // 00441B77 push eax
    Push(c, c.ecx);  // 00441B78 push ecx
    c.ecx = R32(c.esi);  // 00441B79 mov ecx, [esi]
    c.eax = c.esp;  // 00441B7B mov eax, esp
    c.edx = c.esp + 0x2Cu;  // 00441B7D lea edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.esp);  // 00441B81 mov [esp+0x30], esp
    Push(c, c.edx);  // 00441B85 push edx
    W32(c.eax, c.ecx);  // 00441B86 mov [eax], ecx
    CallAt(c, 0x0041A2F0, 0x00441B8D);  // 00441B88 call 0x0041A2F0
    c.esp = c.esp + 0x18u;  // 00441B8D add esp, 0x18
    Push(c, 0x7F51DCu);  // 00441B90 push 0x7F51DC
    c.ecx = c.esp + 0x18u;  // 00441B95 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00441B9E);  // 00441B99 call 0x0011EB50
    Push(c, c.ecx);  // 00441B9E push ecx
    c.eax = c.esp + 0x18u;  // 00441B9F lea eax, [esp+0x18]
    c.ecx = c.esp;  // 00441BA3 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00441BA5 mov [esp+0x20], esp
    Push(c, c.eax);  // 00441BA9 push eax
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 00441BAA mov byte ptr [esp+0x54], 0x07
    CallAt(c, 0x0011D5E0, 0x00441BB4);  // 00441BAF call 0x0011D5E0
    c.esi = R32(c.esp + 0x1Cu);  // 00441BB4 mov esi, [esp+0x1C]
    Push(c, c.esi);  // 00441BB8 push esi
    CallAt(c, R32(0x922B54u), 0x00441BBF);  // 00441BB9 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00441BBF add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00441BC2 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00441BC6 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00441BCF);  // 00441BCA call 0x0011D640
    Push(c, c.ecx);  // 00441BCF push ecx
    c.eax = c.esp;  // 00441BD0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00441BD2 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00441BD6 mov [eax], esi
    CallAt(c, 0x0012DBE0, 0x00441BDD);  // 00441BD8 call 0x0012DBE0
    Push(c, 0xCu);  // 00441BDD push 0x0C
    W8(c.eax, uint8_t(0x1u));  // 00441BDF mov byte ptr [eax], 0x01
    CallAt(c, R32(0x922928u), 0x00441BE8);  // 00441BE2 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00441BE8 add esp, 0x08
    if (c.eax != c.ebx) {  // 00441BED jz 0x00441C01
        W32(c.eax, 0x7F5BA0u);  // 00441BEF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41CD70u);  // 00441BF5 mov dword ptr [eax+0x04], 0x41CD70
        W32(c.eax + 0x8u, c.esi);  // 00441BFC mov [eax+0x08], esi
        goto loc_00441C03;  // 00441BFF jmp 0x00441C03
    }
    c.eax = 0u;  // 00441C01 xor eax, eax
loc_00441C03:
    Push(c, c.eax);  // 00441C03 push eax
    Push(c, 0x6730AE8u);  // 00441C04 push 0x6730AE8
    Push(c, c.esi);  // 00441C09 push esi
    Push(c, c.esi);  // 00441C0A push esi
    Push(c, c.ebx);  // 00441C0B push ebx
    Push(c, c.ebx);  // 00441C0C push ebx
    Push(c, c.ebx);  // 00441C0D push ebx
    CallAt(c, R32(0x922170u), 0x00441C14);  // 00441C0E call [0x00922170]
    Push(c, 0xCu);  // 00441C14 push 0x0C
    CallAt(c, R32(0x922928u), 0x00441C1C);  // 00441C16 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 00441C1C add esp, 0x20
    if (c.eax != c.ebx) {  // 00441C21 jz 0x00441C35
        W32(c.eax, 0x7F5BA0u);  // 00441C23 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4297B0u);  // 00441C29 mov dword ptr [eax+0x04], 0x4297B0
        W32(c.eax + 0x8u, c.esi);  // 00441C30 mov [eax+0x08], esi
        goto loc_00441C37;  // 00441C33 jmp 0x00441C37
    }
    c.eax = 0u;  // 00441C35 xor eax, eax
loc_00441C37:
    Push(c, c.ebx);  // 00441C37 push ebx
    Push(c, c.eax);  // 00441C38 push eax
    Push(c, c.esi);  // 00441C39 push esi
    Push(c, c.ebx);  // 00441C3A push ebx
    Push(c, c.ebx);  // 00441C3B push ebx
    Push(c, c.ebx);  // 00441C3C push ebx
    CallAt(c, R32(0x92216Cu), 0x00441C43);  // 00441C3D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00441C43 add esp, 0x18
    W32(c.esp + 0x2Cu, c.ebx);  // 00441C46 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00441C4A mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00441C4E mov [esp+0x34], ebx
    Push(c, 0x7F76D0u);  // 00441C52 push 0x7F76D0
    c.ecx = c.esp + 0x18u;  // 00441C57 lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 00441C5B mov byte ptr [esp+0x50], 0x08
    CallAt(c, 0x0011EB50, 0x00441C65);  // 00441C60 call 0x0011EB50
    Push(c, c.ebx);  // 00441C65 push ebx
    c.ecx = c.esp + 0x30u;  // 00441C66 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00441C6A push ecx
    c.eax = 0xD786B4Cu;  // 00441C6B mov eax, 0xD786B4C
    Push(c, c.eax);  // 00441C70 push eax
    c.edx = c.esp + 0x20u;  // 00441C71 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00441C75 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 00441C76 mov byte ptr [esp+0x5C], 0x09
    CallAt(c, 0x0011F5D0, 0x00441C80);  // 00441C7B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00441C80 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00441C83 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 00441C87 mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011D640, 0x00441C91);  // 00441C8C call 0x0011D640
    c.esp = c.esp - 0xCu;  // 00441C91 sub esp, 0x0C
    c.ecx = c.esp;  // 00441C94 mov ecx, esp
    c.eax = c.esp + 0x38u;  // 00441C96 lea eax, [esp+0x38]
    W32(c.esp + 0x28u, c.esp);  // 00441C9A mov [esp+0x28], esp
    Push(c, c.eax);  // 00441C9E push eax
    W32(c.ecx, c.ebx);  // 00441C9F mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00441CA1 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00441CA4 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00441CAC);  // 00441CA7 call 0x0045C270
    Push(c, c.ecx);  // 00441CAC push ecx
    c.eax = c.esp;  // 00441CAD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00441CAF mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00441CB3 mov [eax], esi
    CallAt(c, 0x0043FBD0, 0x00441CBA);  // 00441CB5 call 0x0043FBD0
    LoadSS(c, 0, R32(0x83ECE8u));  // 00441CBA movss xmm0, dword ptr [0x0083ECE8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00441CC2 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00441CC8 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x14u);  // 00441CD0 push 0x14
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00441CD2 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x00441CDE);  // 00441CD8 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00441CDE add esp, 0x14
    if (c.eax != c.ebx) {  // 00441CE3 jz 0x00441D05
        c.ecx = R32(c.esp + 0x18u);  // 00441CE5 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x14u);  // 00441CE9 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A64u);  // 00441CED mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x43D4F0u);  // 00441CF3 mov dword ptr [eax+0x04], 0x43D4F0
        W32(c.eax + 0x8u, c.esi);  // 00441CFA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00441CFD mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00441D00 mov [eax+0x10], edx
        goto loc_00441D07;  // 00441D03 jmp 0x00441D07
    }
    c.eax = 0u;  // 00441D05 xor eax, eax
loc_00441D07:
    Push(c, c.ebx);  // 00441D07 push ebx
    Push(c, c.eax);  // 00441D08 push eax
    Push(c, c.esi);  // 00441D09 push esi
    Push(c, c.ebx);  // 00441D0A push ebx
    Push(c, c.ebx);  // 00441D0B push ebx
    Push(c, c.ebx);  // 00441D0C push ebx
    CallAt(c, R32(0x92216Cu), 0x00441D13);  // 00441D0D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00441D13 add esp, 0x18
    Push(c, 0x82DDA8u);  // 00441D16 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00441D1B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00441D24);  // 00441D1F call 0x0011EB50
    Push(c, 0x7F76C8u);  // 00441D24 push 0x7F76C8
    c.ecx = c.esp + 0x18u;  // 00441D29 lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0xAu));  // 00441D2D mov byte ptr [esp+0x50], 0x0A
    CallAt(c, 0x0011EB50, 0x00441D37);  // 00441D32 call 0x0011EB50
    Push(c, c.ebx);  // 00441D37 push ebx
    Push(c, c.ebx);  // 00441D38 push ebx
    c.eax = c.esp + 0x20u;  // 00441D39 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00441D3D push eax
    c.ecx = c.esp + 0x20u;  // 00441D3E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00441D42 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0xBu));  // 00441D43 mov byte ptr [esp+0x5C], 0x0B
    CallAt(c, R32(0x9221D0u), 0x00441D4E);  // 00441D48 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00441D4E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00441D51 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 00441D55 mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0xAu));  // 00441D59 mov byte ptr [esp+0x4C], 0x0A
    CallAt(c, 0x0011D640, 0x00441D63);  // 00441D5E call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00441D63 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 00441D67 mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011D640, 0x00441D71);  // 00441D6C call 0x0011D640
    c.edx = c.esp + 0x10u;  // 00441D71 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00441D75 push edx
    Push(c, c.edi);  // 00441D76 push edi
    CallAt(c, R32(0x922888u), 0x00441D7D);  // 00441D77 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 00441D7D add esp, 0x08
    c.eax = 0x1EAC1477u;  // 00441D80 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 00441D85 push eax
    Push(c, c.ecx);  // 00441D86 push ecx
    c.eax = c.esp;  // 00441D87 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00441D89 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 00441D8D mov [eax], edi
    CallAt(c, 0x0011E570, 0x00441D94);  // 00441D8F call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00441D94 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00441D99 add esp, 0x08
    if (c.eax != c.ebx) {  // 00441D9E jz 0x00441DA5
        c.esi = c.eax + 0x4u;  // 00441DA0 lea esi, [eax+0x04]
        goto loc_00441DA7;  // 00441DA3 jmp 0x00441DA7
    }
    c.esi = 0u;  // 00441DA5 xor esi, esi
loc_00441DA7:
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 00441DA7 mov byte ptr [esp+0x18], 0x01
    c.eax = R32(c.esp + 0x18u);  // 00441DAC mov eax, [esp+0x18]
    Push(c, c.eax);  // 00441DB0 push eax
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00441DB1 mov byte ptr [esp+0x1C], bl
    c.ecx = R32(c.esp + 0x1Cu);  // 00441DB5 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00441DB9 push ecx
    Push(c, c.ecx);  // 00441DBA push ecx
    c.ecx = c.esp;  // 00441DBB mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00441DBD mov [esp+0x28], esp
    Push(c, 0x7F76ACu);  // 00441DC1 push 0x7F76AC
    CallAt(c, 0x0011EB50, 0x00441DCB);  // 00441DC6 call 0x0011EB50
    c.edx = R32(c.esi);  // 00441DCB mov edx, [esi]
    c.eax = 0x1668B852u;  // 00441DCD mov eax, 0x1668B852
    Push(c, c.eax);  // 00441DD2 push eax
    Push(c, c.ecx);  // 00441DD3 push ecx
    c.eax = c.esp;  // 00441DD4 mov eax, esp
    W32(c.eax, c.edx);  // 00441DD6 mov [eax], edx
    c.eax = c.esp + 0x30u;  // 00441DD8 lea eax, [esp+0x30]
    W32(c.esp + 0x30u, c.esp);  // 00441DDC mov [esp+0x30], esp
    Push(c, c.eax);  // 00441DE0 push eax
    CallAt(c, 0x0041A2F0, 0x00441DE6);  // 00441DE1 call 0x0041A2F0
    c.esp = c.esp + 0x18u;  // 00441DE6 add esp, 0x18
    Push(c, 0x82DDA8u);  // 00441DE9 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00441DEE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00441DF7);  // 00441DF2 call 0x0011EB50
    Push(c, 0x7F76A4u);  // 00441DF7 push 0x7F76A4
    c.ecx = c.esp + 0x1Cu;  // 00441DFC lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 00441E00 mov byte ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011EB50, 0x00441E0A);  // 00441E05 call 0x0011EB50
    Push(c, c.ebx);  // 00441E0A push ebx
    Push(c, c.ebx);  // 00441E0B push ebx
    c.ecx = c.esp + 0x1Cu;  // 00441E0C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00441E10 push ecx
    c.edx = c.esp + 0x24u;  // 00441E11 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00441E15 push edx
    W8(c.esp + 0x5Cu, uint8_t(0xDu));  // 00441E16 mov byte ptr [esp+0x5C], 0x0D
    CallAt(c, R32(0x9221D0u), 0x00441E21);  // 00441E1B call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00441E21 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00441E24 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 00441E28 mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0xCu));  // 00441E2C mov byte ptr [esp+0x4C], 0x0C
    CallAt(c, 0x0011D640, 0x00441E36);  // 00441E31 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00441E36 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 00441E3A mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011D640, 0x00441E44);  // 00441E3F call 0x0011D640
    c.esi = R32(c.esp + 0x1Cu);  // 00441E44 mov esi, [esp+0x1C]
    c.eax = c.esp + 0x10u;  // 00441E48 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00441E4C push eax
    Push(c, c.esi);  // 00441E4D push esi
    CallAt(c, R32(0x922888u), 0x00441E54);  // 00441E4E call [0x00922888]
    c.esp = c.esp + 0x8u;  // 00441E54 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 00441E57 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 00441E5C push eax
    Push(c, c.ecx);  // 00441E5D push ecx
    c.eax = c.esp;  // 00441E5E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00441E60 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00441E64 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00441E6B);  // 00441E66 call 0x0011E570
    Push(c, 0x40A00000u);  // 00441E6B push 0x40A00000
    Push(c, c.ebx);  // 00441E70 push ebx
    Push(c, c.esi);  // 00441E71 push esi
    CallAt(c, R32(0x922890u), 0x00441E78);  // 00441E72 call [0x00922890]
    c.xmm[0] = X86Xmm{};  // 00441E78 xorps xmm0, xmm0
    c.ecx = c.esp + 0x4Cu;  // 00441E7B lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00441E7F push ecx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00441E80 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00441E86 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 00441E8C movss xmm0, dword ptr [0x007E5BF0]
    Push(c, c.edi);  // 00441E94 push edi
    Push(c, c.esi);  // 00441E95 push esi
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00441E96 movss [esp+0x60], xmm0
    CallAt(c, R32(0x9228CCu), 0x00441EA2);  // 00441E9C call [0x009228CC]
    c.esp = c.esp + 0x20u;  // 00441EA2 add esp, 0x20
    c.eax = 0x3D70A110u;  // 00441EA5 mov eax, 0x3D70A110
    Push(c, c.eax);  // 00441EAA push eax
    Push(c, c.ecx);  // 00441EAB push ecx
    c.eax = c.esp;  // 00441EAC mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00441EAE mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00441EB2 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00441EB9);  // 00441EB4 call 0x0011E570
    Push(c, 0x64u);  // 00441EB9 push 0x64
    Push(c, c.edi);  // 00441EBB push edi
    CallAt(c, R32(0x922B94u), 0x00441EC2);  // 00441EBC call [0x00922B94]
    Push(c, c.edi);  // 00441EC2 push edi
    CallAt(c, R32(0x922B90u), 0x00441EC9);  // 00441EC3 call [0x00922B90]
    c.edx = 0u;  // 00441EC9 xor edx, edx
    c.esp = c.esp + 0x14u;  // 00441ECB add esp, 0x14
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00441ED0 setnle dl
    c.eax = c.edx;  // 00441ED3 mov eax, edx
    if (c.eax == c.ebx) goto loc_00441F08;  // 00441ED7 jz 0x00441F08
    c.esp = c.esp;  // 00441ED9 lea esp, [esp]
loc_00441EE0:
    Push(c, c.esi);  // 00441EE0 push esi
    CallAt(c, R32(0x9228D4u), 0x00441EE7);  // 00441EE1 call [0x009228D4]
    Push(c, 0x40400000u);  // 00441EE7 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00441EF1);  // 00441EEC call 0x0011E4F0
    Push(c, c.edi);  // 00441EF1 push edi
    CallAt(c, R32(0x922B90u), 0x00441EF8);  // 00441EF2 call [0x00922B90]
    c.ecx = 0u;  // 00441EF8 xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 00441EFA add esp, 0x0C
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00441EFF setnle cl
    c.eax = c.ecx;  // 00441F02 mov eax, ecx
    if (c.eax != c.ebx) goto loc_00441EE0;  // 00441F06 jnz 0x00441EE0
loc_00441F08:
    Push(c, 0xCu);  // 00441F08 push 0x0C
    CallAt(c, R32(0x922928u), 0x00441F10);  // 00441F0A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00441F10 add esp, 0x04
    if (c.eax != c.ebx) {  // 00441F15 jz 0x00441F29
        W32(c.eax, 0x7F5BA0u);  // 00441F17 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41ABA0u);  // 00441F1D mov dword ptr [eax+0x04], 0x41ABA0
        W32(c.eax + 0x8u, c.esi);  // 00441F24 mov [eax+0x08], esi
        goto loc_00441F2B;  // 00441F27 jmp 0x00441F2B
    }
    c.eax = 0u;  // 00441F29 xor eax, eax
loc_00441F2B:
    Push(c, c.ebx);  // 00441F2B push ebx
    Push(c, c.eax);  // 00441F2C push eax
    Push(c, c.esi);  // 00441F2D push esi
    Push(c, c.ebx);  // 00441F2E push ebx
    Push(c, c.ebx);  // 00441F2F push ebx
    Push(c, c.ebx);  // 00441F30 push ebx
    CallAt(c, R32(0x92216Cu), 0x00441F37);  // 00441F31 call [0x0092216C]
    Push(c, 0x41200000u);  // 00441F37 push 0x41200000
    Push(c, c.esi);  // 00441F3C push esi
    CallAt(c, R32(0x922894u), 0x00441F43);  // 00441F3D call [0x00922894]
    c.eax = R32(c.esp + 0x4Cu);  // 00441F43 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x20u;  // 00441F47 add esp, 0x20
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00441F4C mov byte ptr [esp+0x4C], bl
    if (ua != ub) {  // 00441F50 jz 0x00441F5B
        Push(c, c.eax);  // 00441F52 push eax
        CallAt(c, 0x002F5E10, 0x00441F58);  // 00441F53 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00441F58 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 00441F5B mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00441F61 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 00441F69 jz 0x00441F74
        Push(c, c.eax);  // 00441F6B push eax
        CallAt(c, 0x002F5E10, 0x00441F71);  // 00441F6C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00441F71 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 00441F74 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 00441F78 pop edi
    c.esi = Pop(c);  // 00441F79 pop esi
    W32(c.fs_base, c.ecx);  // 00441F7A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00441F81 pop ebx
    c.esp = c.esp + 0x44u;  // 00441F82 add esp, 0x44
    return Ret(c);  // 00441F85 ret
}

// BroLvl_prologue_DynArray_Resize_StalingradSpawn_event1_panzer1_allies (004418F9): calls DynArray_Resize ("event1_panzer1_allies"), the script interface's Scr_StalingradSpawn, the script interface's GScr_GetEntArray ("event1_panzer1_invisible_dude"), the script interface's GScr_ForceSpawn, BroScr_WaitFinishedSpawning, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event1_panzer1_trigger"), Scr_WaitTill, BroLvl_prologue_ClearDeathCallbacksAndDelete, BroLvl_prologue_SpawnVehicleDrone ("event1_panzer1_path"), the script interface's ScrEnt_SetTargetname ("event1_panzer1"), Scr_StartThread_ent_str_PROLOGUE ("event1_panzer1_dudes"), BroLvl_prologue_SpawnVehicleDrone ("event1_sherman3a_path"), the script interface's ScrEnt_SetTargetname ("sherman3a"), ScrField_Default_1E46F957, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("event1_sherman_targets"), PtrVector_Assign_PROLOGUE_45C270, BroLvl_prologue_AddToKeyArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "md_550"), the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, BroLvl_prologue_SpawnVehicleDrone ("event1_panzer_killer_path"), the script interface's GScr_GetVehicleNode ("targetname", "md_605"), the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, the script interface's GScr_Vehicle_SetSpeed, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_WaitTill, the script interface's ScrEnt_SetHealth, the script interface's ScrEnt_GetHealth, the script interface's GScr_Vehicle_FireWeapon, Scr_Wait, the script interface's ScrEnt_GetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_SetSpeedMode2, Scr_Free (2 times); sets to 1 the bytes +0x1C, +0x18 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_DynArray_Resize_StalingradSpawn_event1_panzer1_allies(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 004418F9 lea esp, [esp]
loc_00441900:
    Push(c, 0x7F774Cu);  // 00441900 push 0x7F774C
    c.ecx = c.esp + 0x18u;  // 00441905 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0044190E);  // 00441909 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x28u);
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 00441912 mov byte ptr [esp+0x4C], 0x02
    if (ua < ub) {  // 00441917 jnb 0x00441922
        c.eax = R32(c.esp + 0x20u);  // 00441919 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 0044191D lea eax, [eax+esi*4]
        goto loc_0044193A;  // 00441920 jmp 0x0044193A
    }
    c.eax = c.esi + 0x1u;  // 00441922 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00441925 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00441928 push ecx
    Push(c, c.eax);  // 00441929 push eax
    c.ecx = c.esp + 0x28u;  // 0044192A lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00441933);  // 0044192E call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 00441933 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 00441937 lea eax, [edx+esi*4]
loc_0044193A:
    c.eax = R32(c.eax);  // 0044193A mov eax, [eax]
    Push(c, c.ebx);  // 0044193C push ebx
    c.ecx = c.esp + 0x18u;  // 0044193D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00441941 push ecx
    Push(c, c.eax);  // 00441942 push eax
    CallAt(c, R32(0x92251Cu), 0x00441949);  // 00441943 call [0x0092251C]
    c.esp = c.esp + 0xCu;  // 00441949 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0044194C lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00441950 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00441959);  // 00441954 call 0x0011D640
    c.edx = R32(c.esp + 0x28u);  // 00441959 mov edx, [esp+0x28]
    c.esi = c.esi + 1u;  // 0044195D inc esi
    c.eax = 0u;  // 0044195E xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00441962 setl al
    if (c.eax != c.ebx) goto loc_00441900;  // 00441967 jnz 0x00441900
    Push(c, 0x7F772Cu);  // 00441969 push 0x7F772C
    c.ecx = c.esp + 0x18u;  // 0044196E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00441977);  // 00441972 call 0x0011EB50
    Push(c, c.ebx);  // 00441977 push ebx
    Push(c, c.ebx);  // 00441978 push ebx
    Push(c, c.ebx);  // 00441979 push ebx
    c.edx = c.esp + 0x20u;  // 0044197A lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0044197E push 0xD786B4C
    Push(c, c.edx);  // 00441983 push edx
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 00441984 mov byte ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221C4u), 0x0044198F);  // 00441989 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0044198F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00441992 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00441996 mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00441998 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004419A1);  // 0044199C call 0x0011D640
    Push(c, c.ebx);  // 004419A1 push ebx
    Push(c, c.esi);  // 004419A2 push esi
    CallAt(c, R32(0x922520u), 0x004419A9);  // 004419A3 call [0x00922520]
    c.esi = c.eax;  // 004419A9 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004419AB add esp, 0x04
    c.eax = c.esp;  // 004419AE mov eax, esp
    W32(c.eax, c.esi);  // 004419B0 mov [eax], esi
    c.eax = c.esp + 0x13u;  // 004419B2 lea eax, [esp+0x13]
    W32(c.esp + 0x20u, c.esp);  // 004419B6 mov [esp+0x20], esp
    Push(c, c.eax);  // 004419BA push eax
    CallAt(c, 0x0019CE50, 0x004419C0);  // 004419BB call 0x0019CE50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004419C0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004419C2 add esp, 0x08
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_00441A02;  // 004419C7 jnz 0x00441A02
    Push(c, 0x10u);  // 004419C9 push 0x10
    CallAt(c, R32(0x922928u), 0x004419D1);  // 004419CB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004419D1 add esp, 0x04
    if (c.eax != c.ebx) {  // 004419D6 jz 0x004419F1
        W32(c.eax, 0x7F4A1Cu);  // 004419D8 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4263F0u);  // 004419DE mov dword ptr [eax+0x04], 0x4263F0
        W32(c.eax + 0x8u, c.esi);  // 004419E5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xF4240u);  // 004419E8 mov dword ptr [eax+0x0C], 0xF4240
        goto loc_004419F3;  // 004419EF jmp 0x004419F3
    }
    c.eax = 0u;  // 004419F1 xor eax, eax
loc_004419F3:
    Push(c, c.ebx);  // 004419F3 push ebx
    Push(c, c.eax);  // 004419F4 push eax
    Push(c, c.esi);  // 004419F5 push esi
    Push(c, c.ebx);  // 004419F6 push ebx
    Push(c, c.ebx);  // 004419F7 push ebx
    Push(c, c.ebx);  // 004419F8 push ebx
    CallAt(c, R32(0x92216Cu), 0x004419FF);  // 004419F9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004419FF add esp, 0x18
loc_00441A02:
    Push(c, 0x7F7714u);  // 00441A02 push 0x7F7714
    c.ecx = c.esp + 0x18u;  // 00441A07 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00441A10);  // 00441A0B call 0x0011EB50
    Push(c, c.ebx);  // 00441A10 push ebx
    Push(c, c.ebx);  // 00441A11 push ebx
    Push(c, c.ebx);  // 00441A12 push ebx
    c.ecx = c.esp + 0x20u;  // 00441A13 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00441A17 push 0xD786B4C
    Push(c, c.ecx);  // 00441A1C push ecx
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 00441A1D mov byte ptr [esp+0x60], 0x04
    CallAt(c, R32(0x9221C4u), 0x00441A28);  // 00441A22 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00441A28 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00441A2B lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00441A2F mov edi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00441A31 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00441A3A);  // 00441A35 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00441A3A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00441A3F push eax
    Push(c, c.ecx);  // 00441A40 push ecx
    c.eax = c.esp;  // 00441A41 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00441A43 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 00441A47 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00441A4E);  // 00441A49 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00441A4E add esp, 0x04
    c.eax = c.esp;  // 00441A51 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00441A53 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00441A57 mov [eax], esi
    CallAt(c, 0x004205B0, 0x00441A5E);  // 00441A59 call 0x004205B0
    c.eax = R32(0x921CBCu);  // 00441A5E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 00441A63 add esp, 0x04
    if (c.eax != c.ebx) {  // 00441A68 jz 0x00441A6F
        c.esi = c.eax + 0x4u;  // 00441A6A lea esi, [eax+0x04]
        goto loc_00441A71;  // 00441A6D jmp 0x00441A71
    }
    c.esi = 0u;  // 00441A6F xor esi, esi
loc_00441A71:
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00441A71 mov byte ptr [esp+0x18], bl
    c.edx = R32(c.esp + 0x18u);  // 00441A75 mov edx, [esp+0x18]
    Push(c, c.edx);  // 00441A79 push edx
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00441A7A mov byte ptr [esp+0x1C], bl
    c.eax = R32(c.esp + 0x1Cu);  // 00441A7E mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00441A82 push eax
    Push(c, c.ecx);  // 00441A83 push ecx
    c.ecx = c.esp;  // 00441A84 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00441A86 mov [esp+0x28], esp
    Push(c, 0x7F7700u);  // 00441A8A push 0x7F7700
    CallAt(c, 0x0011EB50, 0x00441A94);  // 00441A8F call 0x0011EB50
    c.eax = 0x9B9346CEu;  // 00441A94 mov eax, 0x9B9346CE
    Push(c, c.eax);  // 00441A99 push eax
    Push(c, c.ecx);  // 00441A9A push ecx
    c.ecx = R32(c.esi);  // 00441A9B mov ecx, [esi]
    c.eax = c.esp;  // 00441A9D mov eax, esp
    c.edx = c.esp + 0x2Cu;  // 00441A9F lea edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.esp);  // 00441AA3 mov [esp+0x30], esp
    Push(c, c.edx);  // 00441AA7 push edx
    W32(c.eax, c.ecx);  // 00441AA8 mov [eax], ecx
    CallAt(c, 0x0041A2F0, 0x00441AAF);  // 00441AAA call 0x0041A2F0
    c.esp = c.esp + 0x18u;  // 00441AAF add esp, 0x18
    Push(c, 0x7F759Cu);  // 00441AB2 push 0x7F759C
    c.ecx = c.esp + 0x18u;  // 00441AB7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00441AC0);  // 00441ABB call 0x0011EB50
    Push(c, c.ecx);  // 00441AC0 push ecx
    c.eax = c.esp + 0x18u;  // 00441AC1 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 00441AC5 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00441AC7 mov [esp+0x20], esp
    Push(c, c.eax);  // 00441ACB push eax
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 00441ACC mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011D5E0, 0x00441AD6);  // 00441AD1 call 0x0011D5E0
    c.edi = R32(c.esp + 0x1Cu);  // 00441AD6 mov edi, [esp+0x1C]
    Push(c, c.edi);  // 00441ADA push edi
    CallAt(c, R32(0x922B54u), 0x00441AE1);  // 00441ADB call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00441AE1 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00441AE4 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00441AE8 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00441AF1);  // 00441AEC call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00441AF1 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00441AF8 jz 0x00441AFF
        c.esi = c.eax + 0x4u;  // 00441AFA lea esi, [eax+0x04]
        goto loc_00441B01;  // 00441AFD jmp 0x00441B01
    }
    c.esi = 0u;  // 00441AFF xor esi, esi
loc_00441B01:
    Push(c, 0x7F730Cu);  // 00441B01 push 0x7F730C
    c.ecx = c.esp + 0x1Cu;  // 00441B06 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00441B0F);  // 00441B0A call 0x0011EB50
    Push(c, c.eax);  // 00441B0F push eax
    Push(c, c.ecx);  // 00441B10 push ecx
    c.ecx = R32(c.esi);  // 00441B11 mov ecx, [esi]
    c.eax = c.esp;  // 00441B13 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00441B15 mov [esp+0x24], esp
    Push(c, 0x43FB40u);  // 00441B19 push 0x43FB40
    Push(c, c.ebx);  // 00441B1E push ebx
    Push(c, c.ebx);  // 00441B1F push ebx
    Push(c, c.ebx);  // 00441B20 push ebx
    Push(c, c.ebx);  // 00441B21 push ebx
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 00441B22 mov byte ptr [esp+0x68], 0x06
    W32(c.eax, c.ecx);  // 00441B27 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00441B2E);  // 00441B29 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00441B2E add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 00441B31 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00441B35 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00441B3E);  // 00441B39 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00441B3E mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00441B45 jz 0x00441B4C
        c.esi = c.eax + 0x4u;  // 00441B47 lea esi, [eax+0x04]
        goto loc_00441B4E;  // 00441B4A jmp 0x00441B4E
    }
    c.esi = 0u;  // 00441B4C xor esi, esi
loc_00441B4E:
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00441B4E mov byte ptr [esp+0x18], bl
    c.edx = R32(c.esp + 0x18u);  // 00441B52 mov edx, [esp+0x18]
    Push(c, c.edx);  // 00441B56 push edx
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00441B57 mov byte ptr [esp+0x1C], 0x01
    c.eax = R32(c.esp + 0x1Cu);  // 00441B5C mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00441B60 push eax
    Push(c, c.ecx);  // 00441B61 push ecx
    c.ecx = c.esp;  // 00441B62 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00441B64 mov [esp+0x28], esp
    Push(c, 0x7F76E8u);  // 00441B68 push 0x7F76E8
    CallAt(c, 0x0011EB50, 0x00441B72);  // 00441B6D call 0x0011EB50
    c.eax = 0x1668B852u;  // 00441B72 mov eax, 0x1668B852
    Push(c, c.eax);  // 00441B77 push eax
    Push(c, c.ecx);  // 00441B78 push ecx
    c.ecx = R32(c.esi);  // 00441B79 mov ecx, [esi]
    c.eax = c.esp;  // 00441B7B mov eax, esp
    c.edx = c.esp + 0x2Cu;  // 00441B7D lea edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.esp);  // 00441B81 mov [esp+0x30], esp
    Push(c, c.edx);  // 00441B85 push edx
    W32(c.eax, c.ecx);  // 00441B86 mov [eax], ecx
    CallAt(c, 0x0041A2F0, 0x00441B8D);  // 00441B88 call 0x0041A2F0
    c.esp = c.esp + 0x18u;  // 00441B8D add esp, 0x18
    Push(c, 0x7F51DCu);  // 00441B90 push 0x7F51DC
    c.ecx = c.esp + 0x18u;  // 00441B95 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00441B9E);  // 00441B99 call 0x0011EB50
    Push(c, c.ecx);  // 00441B9E push ecx
    c.eax = c.esp + 0x18u;  // 00441B9F lea eax, [esp+0x18]
    c.ecx = c.esp;  // 00441BA3 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00441BA5 mov [esp+0x20], esp
    Push(c, c.eax);  // 00441BA9 push eax
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 00441BAA mov byte ptr [esp+0x54], 0x07
    CallAt(c, 0x0011D5E0, 0x00441BB4);  // 00441BAF call 0x0011D5E0
    c.esi = R32(c.esp + 0x1Cu);  // 00441BB4 mov esi, [esp+0x1C]
    Push(c, c.esi);  // 00441BB8 push esi
    CallAt(c, R32(0x922B54u), 0x00441BBF);  // 00441BB9 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00441BBF add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00441BC2 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00441BC6 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00441BCF);  // 00441BCA call 0x0011D640
    Push(c, c.ecx);  // 00441BCF push ecx
    c.eax = c.esp;  // 00441BD0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00441BD2 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00441BD6 mov [eax], esi
    CallAt(c, 0x0012DBE0, 0x00441BDD);  // 00441BD8 call 0x0012DBE0
    Push(c, 0xCu);  // 00441BDD push 0x0C
    W8(c.eax, uint8_t(0x1u));  // 00441BDF mov byte ptr [eax], 0x01
    CallAt(c, R32(0x922928u), 0x00441BE8);  // 00441BE2 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00441BE8 add esp, 0x08
    if (c.eax != c.ebx) {  // 00441BED jz 0x00441C01
        W32(c.eax, 0x7F5BA0u);  // 00441BEF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41CD70u);  // 00441BF5 mov dword ptr [eax+0x04], 0x41CD70
        W32(c.eax + 0x8u, c.esi);  // 00441BFC mov [eax+0x08], esi
        goto loc_00441C03;  // 00441BFF jmp 0x00441C03
    }
    c.eax = 0u;  // 00441C01 xor eax, eax
loc_00441C03:
    Push(c, c.eax);  // 00441C03 push eax
    Push(c, 0x6730AE8u);  // 00441C04 push 0x6730AE8
    Push(c, c.esi);  // 00441C09 push esi
    Push(c, c.esi);  // 00441C0A push esi
    Push(c, c.ebx);  // 00441C0B push ebx
    Push(c, c.ebx);  // 00441C0C push ebx
    Push(c, c.ebx);  // 00441C0D push ebx
    CallAt(c, R32(0x922170u), 0x00441C14);  // 00441C0E call [0x00922170]
    Push(c, 0xCu);  // 00441C14 push 0x0C
    CallAt(c, R32(0x922928u), 0x00441C1C);  // 00441C16 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 00441C1C add esp, 0x20
    if (c.eax != c.ebx) {  // 00441C21 jz 0x00441C35
        W32(c.eax, 0x7F5BA0u);  // 00441C23 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4297B0u);  // 00441C29 mov dword ptr [eax+0x04], 0x4297B0
        W32(c.eax + 0x8u, c.esi);  // 00441C30 mov [eax+0x08], esi
        goto loc_00441C37;  // 00441C33 jmp 0x00441C37
    }
    c.eax = 0u;  // 00441C35 xor eax, eax
loc_00441C37:
    Push(c, c.ebx);  // 00441C37 push ebx
    Push(c, c.eax);  // 00441C38 push eax
    Push(c, c.esi);  // 00441C39 push esi
    Push(c, c.ebx);  // 00441C3A push ebx
    Push(c, c.ebx);  // 00441C3B push ebx
    Push(c, c.ebx);  // 00441C3C push ebx
    CallAt(c, R32(0x92216Cu), 0x00441C43);  // 00441C3D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00441C43 add esp, 0x18
    W32(c.esp + 0x2Cu, c.ebx);  // 00441C46 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00441C4A mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00441C4E mov [esp+0x34], ebx
    Push(c, 0x7F76D0u);  // 00441C52 push 0x7F76D0
    c.ecx = c.esp + 0x18u;  // 00441C57 lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 00441C5B mov byte ptr [esp+0x50], 0x08
    CallAt(c, 0x0011EB50, 0x00441C65);  // 00441C60 call 0x0011EB50
    Push(c, c.ebx);  // 00441C65 push ebx
    c.ecx = c.esp + 0x30u;  // 00441C66 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00441C6A push ecx
    c.eax = 0xD786B4Cu;  // 00441C6B mov eax, 0xD786B4C
    Push(c, c.eax);  // 00441C70 push eax
    c.edx = c.esp + 0x20u;  // 00441C71 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00441C75 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 00441C76 mov byte ptr [esp+0x5C], 0x09
    CallAt(c, 0x0011F5D0, 0x00441C80);  // 00441C7B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00441C80 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00441C83 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 00441C87 mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011D640, 0x00441C91);  // 00441C8C call 0x0011D640
    c.esp = c.esp - 0xCu;  // 00441C91 sub esp, 0x0C
    c.ecx = c.esp;  // 00441C94 mov ecx, esp
    c.eax = c.esp + 0x38u;  // 00441C96 lea eax, [esp+0x38]
    W32(c.esp + 0x28u, c.esp);  // 00441C9A mov [esp+0x28], esp
    Push(c, c.eax);  // 00441C9E push eax
    W32(c.ecx, c.ebx);  // 00441C9F mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00441CA1 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00441CA4 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00441CAC);  // 00441CA7 call 0x0045C270
    Push(c, c.ecx);  // 00441CAC push ecx
    c.eax = c.esp;  // 00441CAD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00441CAF mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00441CB3 mov [eax], esi
    CallAt(c, 0x0043FBD0, 0x00441CBA);  // 00441CB5 call 0x0043FBD0
    LoadSS(c, 0, R32(0x83ECE8u));  // 00441CBA movss xmm0, dword ptr [0x0083ECE8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00441CC2 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00441CC8 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x14u);  // 00441CD0 push 0x14
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00441CD2 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x00441CDE);  // 00441CD8 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00441CDE add esp, 0x14
    if (c.eax != c.ebx) {  // 00441CE3 jz 0x00441D05
        c.ecx = R32(c.esp + 0x18u);  // 00441CE5 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x14u);  // 00441CE9 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A64u);  // 00441CED mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x43D4F0u);  // 00441CF3 mov dword ptr [eax+0x04], 0x43D4F0
        W32(c.eax + 0x8u, c.esi);  // 00441CFA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00441CFD mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00441D00 mov [eax+0x10], edx
        goto loc_00441D07;  // 00441D03 jmp 0x00441D07
    }
    c.eax = 0u;  // 00441D05 xor eax, eax
loc_00441D07:
    Push(c, c.ebx);  // 00441D07 push ebx
    Push(c, c.eax);  // 00441D08 push eax
    Push(c, c.esi);  // 00441D09 push esi
    Push(c, c.ebx);  // 00441D0A push ebx
    Push(c, c.ebx);  // 00441D0B push ebx
    Push(c, c.ebx);  // 00441D0C push ebx
    CallAt(c, R32(0x92216Cu), 0x00441D13);  // 00441D0D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00441D13 add esp, 0x18
    Push(c, 0x82DDA8u);  // 00441D16 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00441D1B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00441D24);  // 00441D1F call 0x0011EB50
    Push(c, 0x7F76C8u);  // 00441D24 push 0x7F76C8
    c.ecx = c.esp + 0x18u;  // 00441D29 lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0xAu));  // 00441D2D mov byte ptr [esp+0x50], 0x0A
    CallAt(c, 0x0011EB50, 0x00441D37);  // 00441D32 call 0x0011EB50
    Push(c, c.ebx);  // 00441D37 push ebx
    Push(c, c.ebx);  // 00441D38 push ebx
    c.eax = c.esp + 0x20u;  // 00441D39 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00441D3D push eax
    c.ecx = c.esp + 0x20u;  // 00441D3E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00441D42 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0xBu));  // 00441D43 mov byte ptr [esp+0x5C], 0x0B
    CallAt(c, R32(0x9221D0u), 0x00441D4E);  // 00441D48 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00441D4E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00441D51 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 00441D55 mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0xAu));  // 00441D59 mov byte ptr [esp+0x4C], 0x0A
    CallAt(c, 0x0011D640, 0x00441D63);  // 00441D5E call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00441D63 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 00441D67 mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011D640, 0x00441D71);  // 00441D6C call 0x0011D640
    c.edx = c.esp + 0x10u;  // 00441D71 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00441D75 push edx
    Push(c, c.edi);  // 00441D76 push edi
    CallAt(c, R32(0x922888u), 0x00441D7D);  // 00441D77 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 00441D7D add esp, 0x08
    c.eax = 0x1EAC1477u;  // 00441D80 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 00441D85 push eax
    Push(c, c.ecx);  // 00441D86 push ecx
    c.eax = c.esp;  // 00441D87 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00441D89 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 00441D8D mov [eax], edi
    CallAt(c, 0x0011E570, 0x00441D94);  // 00441D8F call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00441D94 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00441D99 add esp, 0x08
    if (c.eax != c.ebx) {  // 00441D9E jz 0x00441DA5
        c.esi = c.eax + 0x4u;  // 00441DA0 lea esi, [eax+0x04]
        goto loc_00441DA7;  // 00441DA3 jmp 0x00441DA7
    }
    c.esi = 0u;  // 00441DA5 xor esi, esi
loc_00441DA7:
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 00441DA7 mov byte ptr [esp+0x18], 0x01
    c.eax = R32(c.esp + 0x18u);  // 00441DAC mov eax, [esp+0x18]
    Push(c, c.eax);  // 00441DB0 push eax
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00441DB1 mov byte ptr [esp+0x1C], bl
    c.ecx = R32(c.esp + 0x1Cu);  // 00441DB5 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00441DB9 push ecx
    Push(c, c.ecx);  // 00441DBA push ecx
    c.ecx = c.esp;  // 00441DBB mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00441DBD mov [esp+0x28], esp
    Push(c, 0x7F76ACu);  // 00441DC1 push 0x7F76AC
    CallAt(c, 0x0011EB50, 0x00441DCB);  // 00441DC6 call 0x0011EB50
    c.edx = R32(c.esi);  // 00441DCB mov edx, [esi]
    c.eax = 0x1668B852u;  // 00441DCD mov eax, 0x1668B852
    Push(c, c.eax);  // 00441DD2 push eax
    Push(c, c.ecx);  // 00441DD3 push ecx
    c.eax = c.esp;  // 00441DD4 mov eax, esp
    W32(c.eax, c.edx);  // 00441DD6 mov [eax], edx
    c.eax = c.esp + 0x30u;  // 00441DD8 lea eax, [esp+0x30]
    W32(c.esp + 0x30u, c.esp);  // 00441DDC mov [esp+0x30], esp
    Push(c, c.eax);  // 00441DE0 push eax
    CallAt(c, 0x0041A2F0, 0x00441DE6);  // 00441DE1 call 0x0041A2F0
    c.esp = c.esp + 0x18u;  // 00441DE6 add esp, 0x18
    Push(c, 0x82DDA8u);  // 00441DE9 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00441DEE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00441DF7);  // 00441DF2 call 0x0011EB50
    Push(c, 0x7F76A4u);  // 00441DF7 push 0x7F76A4
    c.ecx = c.esp + 0x1Cu;  // 00441DFC lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 00441E00 mov byte ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011EB50, 0x00441E0A);  // 00441E05 call 0x0011EB50
    Push(c, c.ebx);  // 00441E0A push ebx
    Push(c, c.ebx);  // 00441E0B push ebx
    c.ecx = c.esp + 0x1Cu;  // 00441E0C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00441E10 push ecx
    c.edx = c.esp + 0x24u;  // 00441E11 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00441E15 push edx
    W8(c.esp + 0x5Cu, uint8_t(0xDu));  // 00441E16 mov byte ptr [esp+0x5C], 0x0D
    CallAt(c, R32(0x9221D0u), 0x00441E21);  // 00441E1B call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00441E21 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00441E24 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 00441E28 mov [esp+0x10], eax
    W8(c.esp + 0x4Cu, uint8_t(0xCu));  // 00441E2C mov byte ptr [esp+0x4C], 0x0C
    CallAt(c, 0x0011D640, 0x00441E36);  // 00441E31 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00441E36 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 00441E3A mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011D640, 0x00441E44);  // 00441E3F call 0x0011D640
    c.esi = R32(c.esp + 0x1Cu);  // 00441E44 mov esi, [esp+0x1C]
    c.eax = c.esp + 0x10u;  // 00441E48 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00441E4C push eax
    Push(c, c.esi);  // 00441E4D push esi
    CallAt(c, R32(0x922888u), 0x00441E54);  // 00441E4E call [0x00922888]
    c.esp = c.esp + 0x8u;  // 00441E54 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 00441E57 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 00441E5C push eax
    Push(c, c.ecx);  // 00441E5D push ecx
    c.eax = c.esp;  // 00441E5E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00441E60 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00441E64 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00441E6B);  // 00441E66 call 0x0011E570
    Push(c, 0x40A00000u);  // 00441E6B push 0x40A00000
    Push(c, c.ebx);  // 00441E70 push ebx
    Push(c, c.esi);  // 00441E71 push esi
    CallAt(c, R32(0x922890u), 0x00441E78);  // 00441E72 call [0x00922890]
    c.xmm[0] = X86Xmm{};  // 00441E78 xorps xmm0, xmm0
    c.ecx = c.esp + 0x4Cu;  // 00441E7B lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00441E7F push ecx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00441E80 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00441E86 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 00441E8C movss xmm0, dword ptr [0x007E5BF0]
    Push(c, c.edi);  // 00441E94 push edi
    Push(c, c.esi);  // 00441E95 push esi
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00441E96 movss [esp+0x60], xmm0
    CallAt(c, R32(0x9228CCu), 0x00441EA2);  // 00441E9C call [0x009228CC]
    c.esp = c.esp + 0x20u;  // 00441EA2 add esp, 0x20
    c.eax = 0x3D70A110u;  // 00441EA5 mov eax, 0x3D70A110
    Push(c, c.eax);  // 00441EAA push eax
    Push(c, c.ecx);  // 00441EAB push ecx
    c.eax = c.esp;  // 00441EAC mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00441EAE mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00441EB2 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00441EB9);  // 00441EB4 call 0x0011E570
    Push(c, 0x64u);  // 00441EB9 push 0x64
    Push(c, c.edi);  // 00441EBB push edi
    CallAt(c, R32(0x922B94u), 0x00441EC2);  // 00441EBC call [0x00922B94]
    Push(c, c.edi);  // 00441EC2 push edi
    CallAt(c, R32(0x922B90u), 0x00441EC9);  // 00441EC3 call [0x00922B90]
    c.edx = 0u;  // 00441EC9 xor edx, edx
    c.esp = c.esp + 0x14u;  // 00441ECB add esp, 0x14
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00441ED0 setnle dl
    c.eax = c.edx;  // 00441ED3 mov eax, edx
    if (c.eax == c.ebx) goto loc_00441F08;  // 00441ED7 jz 0x00441F08
    c.esp = c.esp;  // 00441ED9 lea esp, [esp]
loc_00441EE0:
    Push(c, c.esi);  // 00441EE0 push esi
    CallAt(c, R32(0x9228D4u), 0x00441EE7);  // 00441EE1 call [0x009228D4]
    Push(c, 0x40400000u);  // 00441EE7 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00441EF1);  // 00441EEC call 0x0011E4F0
    Push(c, c.edi);  // 00441EF1 push edi
    CallAt(c, R32(0x922B90u), 0x00441EF8);  // 00441EF2 call [0x00922B90]
    c.ecx = 0u;  // 00441EF8 xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 00441EFA add esp, 0x0C
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00441EFF setnle cl
    c.eax = c.ecx;  // 00441F02 mov eax, ecx
    if (c.eax != c.ebx) goto loc_00441EE0;  // 00441F06 jnz 0x00441EE0
loc_00441F08:
    Push(c, 0xCu);  // 00441F08 push 0x0C
    CallAt(c, R32(0x922928u), 0x00441F10);  // 00441F0A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00441F10 add esp, 0x04
    if (c.eax != c.ebx) {  // 00441F15 jz 0x00441F29
        W32(c.eax, 0x7F5BA0u);  // 00441F17 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41ABA0u);  // 00441F1D mov dword ptr [eax+0x04], 0x41ABA0
        W32(c.eax + 0x8u, c.esi);  // 00441F24 mov [eax+0x08], esi
        goto loc_00441F2B;  // 00441F27 jmp 0x00441F2B
    }
    c.eax = 0u;  // 00441F29 xor eax, eax
loc_00441F2B:
    Push(c, c.ebx);  // 00441F2B push ebx
    Push(c, c.eax);  // 00441F2C push eax
    Push(c, c.esi);  // 00441F2D push esi
    Push(c, c.ebx);  // 00441F2E push ebx
    Push(c, c.ebx);  // 00441F2F push ebx
    Push(c, c.ebx);  // 00441F30 push ebx
    CallAt(c, R32(0x92216Cu), 0x00441F37);  // 00441F31 call [0x0092216C]
    Push(c, 0x41200000u);  // 00441F37 push 0x41200000
    Push(c, c.esi);  // 00441F3C push esi
    CallAt(c, R32(0x922894u), 0x00441F43);  // 00441F3D call [0x00922894]
    c.eax = R32(c.esp + 0x4Cu);  // 00441F43 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x20u;  // 00441F47 add esp, 0x20
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00441F4C mov byte ptr [esp+0x4C], bl
    if (ua != ub) {  // 00441F50 jz 0x00441F5B
        Push(c, c.eax);  // 00441F52 push eax
        CallAt(c, 0x002F5E10, 0x00441F58);  // 00441F53 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00441F58 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 00441F5B mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00441F61 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 00441F69 jz 0x00441F74
        Push(c, c.eax);  // 00441F6B push eax
        CallAt(c, 0x002F5E10, 0x00441F71);  // 00441F6C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00441F71 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 00441F74 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 00441F78 pop edi
    c.esi = Pop(c);  // 00441F79 pop esi
    W32(c.fs_base, c.ecx);  // 00441F7A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00441F81 pop ebx
    c.esp = c.esp + 0x44u;  // 00441F82 add esp, 0x44
    return Ret(c);  // 00441F85 ret
}

// BroLvl_prologue_Event3TankInBuilding (004424C0): calls the script interface's GScr_GetVehicleNode ("targetname", "event3_tank_in_building"), the script interface's GScr_SpawnVehicle ("PanzerIV", "event3_panzer1", "v_panzeriv"), ScrField_script_offtime, ScrField_vehicletype ("PanzerIV"), the script interface's ScrEnt_SetHealth, Scr_CallThread_ent_str_PROLOGUE ("no_turret"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, Scr_GetEntArray ("event3_panzer1_targets"), PtrVector_Assign_PROLOGUE_45C270, BroLvl_prologue_AddToKeyArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_EndOn, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_GetTagOrigin ("tag_gunhull", "script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_SetModel ("v_gunturret"), the script interface's GScr_LinkTo, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, ScrField_script_offtime, the script interface's ScrEnt_GetOrigin (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScrIface_Jump9E8, ScriptKeyTable_Find; sets to 1 the bytes +0x74, +0x70, +0x24 of an object it holds (the level object for a notify); threads of BroScr_TankInit; in an SEH frame, its script strings released
void BroLvl_prologue_Event3TankInBuilding(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 004424C0 push 0xFFFFFFFF
    Push(c, 0x33CB6Bu);  // 004424C2 push 0x33CB6B
    c.eax = R32(c.fs_base);  // 004424C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004424CD push eax
    W32(c.fs_base, c.esp);  // 004424CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 004424D5 sub esp, 0x58
    Push(c, c.ebx);  // 004424D8 push ebx
    Push(c, c.ebp);  // 004424D9 push ebp
    c.ebx = 0u;  // 004424DA xor ebx, ebx
    Push(c, c.esi);  // 004424DC push esi
    Push(c, c.edi);  // 004424DD push edi
    W32(c.esp + 0x38u, c.ebx);  // 004424DE mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 004424E2 mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 004424E6 mov [esp+0x40], ebx
    Push(c, 0x82DDA8u);  // 004424EA push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004424EF lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.ebx);  // 004424F3 mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x004424FC);  // 004424F7 call 0x0011EB50
    Push(c, 0x7F7838u);  // 004424FC push 0x7F7838
    c.ecx = c.esp + 0x14u;  // 00442501 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 00442505 mov byte ptr [esp+0x74], 0x01
    CallAt(c, 0x0011EB50, 0x0044250F);  // 0044250A call 0x0011EB50
    Push(c, c.ebx);  // 0044250F push ebx
    Push(c, c.ebx);  // 00442510 push ebx
    c.eax = c.esp + 0x1Cu;  // 00442511 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00442515 push eax
    c.ecx = c.esp + 0x1Cu;  // 00442516 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0044251A push ecx
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 0044251B mov byte ptr [esp+0x80], 0x02
    CallAt(c, R32(0x9221D0u), 0x00442529);  // 00442523 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00442529 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0044252C lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 00442530 mov [esp+0x1C], eax
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00442534 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x0044253E);  // 00442539 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0044253E lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00442542 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0044254B);  // 00442546 call 0x0011D640
    Push(c, 0x7F6638u);  // 0044254B push 0x7F6638
    c.ecx = c.esp + 0x1Cu;  // 00442550 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00442559);  // 00442554 call 0x0011EB50
    Push(c, 0x7F4EA8u);  // 00442559 push 0x7F4EA8
    c.ecx = c.esp + 0x14u;  // 0044255E lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 00442562 mov byte ptr [esp+0x74], 0x03
    CallAt(c, 0x0011EB50, 0x0044256C);  // 00442567 call 0x0011EB50
    Push(c, 0x7F782Cu);  // 0044256C push 0x7F782C
    c.ecx = c.esp + 0x18u;  // 00442571 lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x4u));  // 00442575 mov byte ptr [esp+0x74], 0x04
    CallAt(c, 0x0011EB50, 0x0044257F);  // 0044257A call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0044257F xorps xmm0, xmm0
    Push(c, c.ebx);  // 00442582 push ebx
    c.edx = c.esp + 0x30u;  // 00442583 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00442587 push edx
    c.eax = c.esp + 0x4Cu;  // 00442588 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0044258C push eax
    c.ecx = c.esp + 0x24u;  // 0044258D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00442591 push ecx
    c.edx = c.esp + 0x20u;  // 00442592 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00442596 push edx
    c.eax = c.esp + 0x28u;  // 00442597 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0044259B push eax
    W8(c.esp + 0x88u, uint8_t(0x5u));  // 0044259C mov byte ptr [esp+0x88], 0x05
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004425A4 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004425AA movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004425B0 movss [esp+0x4C], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004425B6 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004425BC movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004425C2 movss [esp+0x64], xmm0
    CallAt(c, R32(0x9222FCu), 0x004425CE);  // 004425C8 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 004425CE add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004425D1 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004425D5 mov esi, eax
    W8(c.esp + 0x70u, uint8_t(0x4u));  // 004425D7 mov byte ptr [esp+0x70], 0x04
    CallAt(c, 0x0011D640, 0x004425E1);  // 004425DC call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004425E1 lea ecx, [esp+0x10]
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 004425E5 mov byte ptr [esp+0x70], 0x03
    CallAt(c, 0x0011D640, 0x004425EF);  // 004425EA call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004425EF lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004425F3 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004425FC);  // 004425F7 call 0x0011D640
    Push(c, c.ecx);  // 004425FC push ecx
    c.eax = c.esp;  // 004425FD mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004425FF mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00442603 mov [eax], esi
    CallAt(c, 0x001968C0, 0x0044260A);  // 00442605 call 0x001968C0
    c.esp = c.esp + 0x4u;  // 0044260A add esp, 0x04
    Push(c, 0x7F6638u);  // 0044260D push 0x7F6638
    Push(c, c.ecx);  // 00442612 push ecx
    W32(c.eax, c.ebx);  // 00442613 mov [eax], ebx
    c.eax = c.esp;  // 00442615 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00442617 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 0044261B mov [eax], esi
    CallAt(c, 0x0018EC80, 0x00442622);  // 0044261D call 0x0018EC80
    c.esp = c.esp + 0x4u;  // 00442622 add esp, 0x04
    c.ecx = c.eax;  // 00442625 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044262C);  // 00442627 call 0x0011DD20
    Push(c, 0x1869Fu);  // 0044262C push 0x1869F
    Push(c, c.esi);  // 00442631 push esi
    CallAt(c, R32(0x922B94u), 0x00442638);  // 00442632 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00442638 add esp, 0x08
    Push(c, 0x7F7820u);  // 0044263B push 0x7F7820
    c.ecx = c.esp + 0x1Cu;  // 00442640 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00442649);  // 00442644 call 0x0011EB50
    Push(c, c.eax);  // 00442649 push eax
    Push(c, c.ecx);  // 0044264A push ecx
    c.eax = c.esp;  // 0044264B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0044264D mov [esp+0x2C], esp
    Push(c, 0x166FF0u);  // 00442651 push 0x166FF0
    Push(c, c.ebx);  // 00442656 push ebx
    Push(c, c.ebx);  // 00442657 push ebx
    Push(c, c.ebx);  // 00442658 push ebx
    Push(c, c.ebx);  // 00442659 push ebx
    W8(c.esp + 0x8Cu, uint8_t(0x6u));  // 0044265A mov byte ptr [esp+0x8C], 0x06
    W32(c.eax, c.esi);  // 00442662 mov [eax], esi
    CallAt(c, 0x0045B2B0, 0x00442669);  // 00442664 call 0x0045B2B0
    c.esp = c.esp + 0x1Cu;  // 00442669 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 0044266C lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00442670 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00442679);  // 00442674 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00442679 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0044267D push ecx
    Push(c, c.esi);  // 0044267E push esi
    CallAt(c, R32(0x92287Cu), 0x00442685);  // 0044267F call [0x0092287C]
    Push(c, c.esi);  // 00442685 push esi
    CallAt(c, R32(0x922880u), 0x0044268C);  // 00442686 call [0x00922880]
    c.esp = c.esp + 0xCu;  // 0044268C add esp, 0x0C
    Push(c, 0x7F7808u);  // 0044268F push 0x7F7808
    c.ecx = c.esp + 0x1Cu;  // 00442694 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0044269D);  // 00442698 call 0x0011EB50
    Push(c, c.ebx);  // 0044269D push ebx
    c.edx = c.esp + 0x3Cu;  // 0044269E lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004426A2 push edx
    c.eax = 0xD786B4Cu;  // 004426A3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004426A8 push eax
    c.eax = c.esp + 0x24u;  // 004426A9 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004426AD push eax
    W8(c.esp + 0x80u, uint8_t(0x7u));  // 004426AE mov byte ptr [esp+0x80], 0x07
    CallAt(c, 0x0011F5D0, 0x004426BB);  // 004426B6 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004426BB add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004426BE lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004426C2 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004426CB);  // 004426C6 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 004426CB sub esp, 0x0C
    c.ecx = c.esp;  // 004426CE mov ecx, esp
    c.edx = c.esp + 0x44u;  // 004426D0 lea edx, [esp+0x44]
    W32(c.esp + 0x30u, c.esp);  // 004426D4 mov [esp+0x30], esp
    Push(c, c.edx);  // 004426D8 push edx
    W32(c.ecx, c.ebx);  // 004426D9 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004426DB mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004426DE mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004426E6);  // 004426E1 call 0x0045C270
    Push(c, c.ecx);  // 004426E6 push ecx
    c.eax = c.esp;  // 004426E7 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004426E9 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004426ED mov [eax], esi
    CallAt(c, 0x0043FBD0, 0x004426F4);  // 004426EF call 0x0043FBD0
    LoadSS(c, 0, R32(0x83EEF8u));  // 004426F4 movss xmm0, dword ptr [0x0083EEF8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004426FC movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00442702 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0044270A movss [esp+0x28], xmm0
    Push(c, 0x14u);  // 00442710 push 0x14
    CallAt(c, R32(0x922928u), 0x00442718);  // 00442712 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00442718 add esp, 0x14
    if (c.eax != c.ebx) {  // 0044271D jz 0x0044273F
        c.ecx = R32(c.esp + 0x18u);  // 0044271F mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x14u);  // 00442723 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A64u);  // 00442727 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x43D4F0u);  // 0044272D mov dword ptr [eax+0x04], 0x43D4F0
        W32(c.eax + 0x8u, c.esi);  // 00442734 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00442737 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 0044273A mov [eax+0x10], edx
        goto loc_00442741;  // 0044273D jmp 0x00442741
    }
    c.eax = 0u;  // 0044273F xor eax, eax
loc_00442741:
    Push(c, c.ebx);  // 00442741 push ebx
    Push(c, c.eax);  // 00442742 push eax
    Push(c, c.esi);  // 00442743 push esi
    Push(c, c.ebx);  // 00442744 push ebx
    Push(c, c.ebx);  // 00442745 push ebx
    Push(c, c.ebx);  // 00442746 push ebx
    CallAt(c, R32(0x92216Cu), 0x0044274D);  // 00442747 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0044274D mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00442752 add esp, 0x18
    if (c.eax != c.ebx) {  // 00442757 jz 0x0044275E
        c.eax = c.eax + 0x4u;  // 00442759 add eax, 0x04
        goto loc_00442760;  // 0044275C jmp 0x00442760
    }
    c.eax = 0u;  // 0044275E xor eax, eax
loc_00442760:
    c.eax = R32(c.eax);  // 00442760 mov eax, [eax]
    Push(c, 0x8D4BAC3u);  // 00442762 push 0x8D4BAC3
    Push(c, c.eax);  // 00442767 push eax
    CallAt(c, R32(0x922188u), 0x0044276E);  // 00442768 call [0x00922188]
    c.eax = R32(0x921CBCu);  // 0044276E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00442773 add esp, 0x08
    if (c.eax != c.ebx) {  // 00442778 jz 0x0044277F
        c.eax = c.eax + 0x4u;  // 0044277A add eax, 0x04
        goto loc_00442781;  // 0044277D jmp 0x00442781
    }
    c.eax = 0u;  // 0044277F xor eax, eax
loc_00442781:
    c.edi = R32(c.eax);  // 00442781 mov edi, [eax]
    Push(c, 0xCu);  // 00442783 push 0x0C
    CallAt(c, R32(0x922928u), 0x0044278B);  // 00442785 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044278B add esp, 0x04
    if (c.eax != c.ebx) {  // 00442790 jz 0x004427A4
        W32(c.eax, 0x7F5BA0u);  // 00442792 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x42D1A0u);  // 00442798 mov dword ptr [eax+0x04], 0x42D1A0
        W32(c.eax + 0x8u, c.edi);  // 0044279F mov [eax+0x08], edi
        goto loc_004427A6;  // 004427A2 jmp 0x004427A6
    }
    c.eax = 0u;  // 004427A4 xor eax, eax
loc_004427A6:
    Push(c, c.ebx);  // 004427A6 push ebx
    Push(c, c.eax);  // 004427A7 push eax
    Push(c, c.edi);  // 004427A8 push edi
    Push(c, c.ebx);  // 004427A9 push ebx
    Push(c, c.ebx);  // 004427AA push ebx
    Push(c, c.ebx);  // 004427AB push ebx
    CallAt(c, R32(0x92216Cu), 0x004427B2);  // 004427AC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004427B2 add esp, 0x18
    Push(c, 0x83AB88u);  // 004427B5 push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 004427BA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004427C3);  // 004427BE call 0x0011EB50
    LoadSS(c, 0, R32(0x7F7804u));  // 004427C3 movss xmm0, dword ptr [0x007F7804]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004427CB movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7800u));  // 004427D1 movss xmm0, dword ptr [0x007F7800]
    Push(c, c.ebx);  // 004427D9 push ebx
    c.eax = c.esp + 0x48u;  // 004427DA lea eax, [esp+0x48]
    Push(c, c.eax);  // 004427DE push eax
    c.ecx = c.esp + 0x20u;  // 004427DF lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004427E3 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x83EF04u));  // 004427E9 movss xmm0, dword ptr [0x0083EF04]
    Push(c, c.ecx);  // 004427F1 push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x8u));  // 004427F2 mov byte ptr [esp+0x7C], 0x08
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004427F7 movss [esp+0x58], xmm0
    CallAt(c, R32(0x9222F0u), 0x00442803);  // 004427FD call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00442803 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 00442806 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0044280A mov [esp+0x10], eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0044280E mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00442817);  // 00442812 call 0x0011D640
    Push(c, 0x7F77F4u);  // 00442817 push 0x7F77F4
    c.ecx = c.esp + 0x18u;  // 0044281C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00442825);  // 00442820 call 0x0011EB50
    Push(c, 0x83AB98u);  // 00442825 push 0x83AB98
    c.ecx = c.esp + 0x1Cu;  // 0044282A lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x9u));  // 0044282E mov byte ptr [esp+0x74], 0x09
    CallAt(c, 0x0011EB50, 0x00442838);  // 00442833 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00442838 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x14u;  // 00442840 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00442844 push edx
    c.eax = c.esp + 0x30u;  // 00442845 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00442849 push eax
    Push(c, c.esi);  // 0044284A push esi
    W8(c.esp + 0x7Cu, uint8_t(0xAu));  // 0044284B mov byte ptr [esp+0x7C], 0x0A
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00442850 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00442856 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0044285C movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x00442868);  // 00442862 call [0x0092261C]
    c.ecx = R32(c.esp + 0x38u);  // 00442868 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 0044286C mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 00442870 mov eax, [esp+0x40]
    W32(c.esp + 0x50u, c.ecx);  // 00442874 mov [esp+0x50], ecx
    Push(c, c.ebx);  // 00442878 push ebx
    c.ecx = c.esp + 0x54u;  // 00442879 lea ecx, [esp+0x54]
    W32(c.esp + 0x58u, c.edx);  // 0044287D mov [esp+0x58], edx
    Push(c, c.ecx);  // 00442881 push ecx
    c.edx = c.esp + 0x2Cu;  // 00442882 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00442886 push edx
    W32(c.esp + 0x64u, c.eax);  // 00442887 mov [esp+0x64], eax
    CallAt(c, R32(0x9222F0u), 0x00442891);  // 0044288B call [0x009222F0]
    c.esp = c.esp + 0x18u;  // 00442891 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 00442894 lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 00442898 mov ebp, eax
    W8(c.esp + 0x70u, uint8_t(0x9u));  // 0044289A mov byte ptr [esp+0x70], 0x09
    CallAt(c, 0x0011D640, 0x004428A4);  // 0044289F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004428A4 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 004428A8 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x004428B1);  // 004428AC call 0x0011D640
    c.eax = c.esp + 0x44u;  // 004428B1 lea eax, [esp+0x44]
    Push(c, c.esi);  // 004428B5 push esi
    Push(c, c.eax);  // 004428B6 push eax
    CallAt(c, R32(0x922BA0u), 0x004428BD);  // 004428B7 call [0x00922BA0]
    c.edx = R32(c.eax);  // 004428BD mov edx, [eax]
    Push(c, c.ecx);  // 004428BF push ecx
    c.ecx = c.esp;  // 004428C0 mov ecx, esp
    W32(c.ecx, c.edx);  // 004428C2 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 004428C4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004428C7 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 004428CA mov [ecx+0x04], edx
    Push(c, c.ebp);  // 004428CD push ebp
    W32(c.ecx + 0x8u, c.eax);  // 004428CE mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x004428D7);  // 004428D1 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 004428D7 add esp, 0x10
    Push(c, 0x7F77E8u);  // 004428DA push 0x7F77E8
    c.ecx = c.esp + 0x1Cu;  // 004428DF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004428E8);  // 004428E3 call 0x0011EB50
    Push(c, c.ebx);  // 004428E8 push ebx
    c.ecx = c.esp + 0x1Cu;  // 004428E9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004428ED push ecx
    Push(c, c.ebp);  // 004428EE push ebp
    W8(c.esp + 0x7Cu, uint8_t(0xBu));  // 004428EF mov byte ptr [esp+0x7C], 0x0B
    CallAt(c, R32(0x922548u), 0x004428FA);  // 004428F4 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004428FA add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 004428FD lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00442901 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0044290A);  // 00442905 call 0x0011D640
    Push(c, c.esi);  // 0044290A push esi
    Push(c, c.ebp);  // 0044290B push ebp
    CallAt(c, R32(0x9224FCu), 0x00442912);  // 0044290C call [0x009224FC]
    Push(c, c.ebp);  // 00442912 push ebp
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00442913 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011DB20, 0x0044291D);  // 00442918 call 0x0011DB20
    c.edi = c.eax;  // 0044291D mov edi, eax
    c.esp = c.esp + 0xCu;  // 0044291F add esp, 0x0C
    if (c.edi == c.ebx) {  // 00442924 jnz 0x0044292B
        c.edi = 0x922E94u;  // 00442926 mov edi, 0x922E94
    }
    Push(c, 0xDBC2AA3Cu);  // 0044292B push 0xDBC2AA3C
    c.ecx = c.edi;  // 00442930 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00442937);  // 00442932 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_00442956;  // 00442939 jnz 0x00442956
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0044293B mov dl, byte ptr [0x00922ED0]
    W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 00442941 mov byte ptr [esp+0x14], dl
    c.eax = R32(c.esp + 0x14u);  // 00442945 mov eax, [esp+0x14]
    Push(c, c.eax);  // 00442949 push eax
loc_0044294A:
    c.ecx = c.edi;  // 0044294A mov ecx, edi
    Push(c, 0xDBC2AA3Cu);  // 0044294C push 0xDBC2AA3C
    CallAt(c, 0x0011EA10, 0x00442956);  // 00442951 call 0x0011EA10
loc_00442956:
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00442956 mov byte ptr [eax], bl
    goto loc_00442960;  // 00442958 jmp 0x00442960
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

// BroLvl_prologue_ZoneTransitions (0044A8D0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_prologue_SpawnGroup ("event1_ai"), BroLvl_prologue_SpawnGroup ("event1_jeep2"), BroLvl_prologue_FindZone_WaitOnObject ("prologue_zone02"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_prologue_TriggerByTargetname ("event3_chain1"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_distant_buidling"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), BroLvl_prologue_FindZone_WaitOnObject ("prologue_zone06"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_prologue_Event2To4Flow; in an SEH frame, its script strings released
void BroLvl_prologue_ZoneTransitions(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0044A8D0 push ebp
    c.ebp = c.esp;  // 0044A8D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0044A8D3 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 0044A8D6 push 0xFFFFFFFF
    Push(c, 0x33D18Cu);  // 0044A8D8 push 0x33D18C
    c.eax = R32(c.fs_base);  // 0044A8DD mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0044A8E3 push eax
    W32(c.fs_base, c.esp);  // 0044A8E4 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0044A8EB sub esp, 0x18
    c.eax = R32(0x921CBCu);  // 0044A8EE mov eax, [0x00921CBC]
    Push(c, c.ebx);  // 0044A8F3 push ebx
    c.ebx = 0u;  // 0044A8F4 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0044A8F8 push esi
    Push(c, c.edi);  // 0044A8F9 push edi
    if (ua != ub) {  // 0044A8FA jz 0x0044A901
        c.eax = c.eax + 0x4u;  // 0044A8FC add eax, 0x04
        goto loc_0044A903;  // 0044A8FF jmp 0x0044A903
    }
    c.eax = 0u;  // 0044A901 xor eax, eax
loc_0044A903:
    LoadSS(c, 0, R32(0x83EB98u));  // 0044A903 movss xmm0, dword ptr [0x0083EB98]
    c.esi = R32(c.eax);  // 0044A90B mov esi, [eax]
    Push(c, 0x10u);  // 0044A90D push 0x10
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0044A90F movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x0044A91B);  // 0044A915 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044A91B add esp, 0x04
    if (c.eax != c.ebx) {  // 0044A920 jz 0x0044A93B
        c.ecx = R32(c.esp + 0x10u);  // 0044A922 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4A70u);  // 0044A926 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x41A690u);  // 0044A92C mov dword ptr [eax+0x04], 0x41A690
        W32(c.eax + 0x8u, c.esi);  // 0044A933 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0044A936 mov [eax+0x0C], ecx
        goto loc_0044A93D;  // 0044A939 jmp 0x0044A93D
    }
    c.eax = 0u;  // 0044A93B xor eax, eax
loc_0044A93D:
    Push(c, c.ebx);  // 0044A93D push ebx
    Push(c, c.eax);  // 0044A93E push eax
    Push(c, c.esi);  // 0044A93F push esi
    Push(c, c.ebx);  // 0044A940 push ebx
    Push(c, c.ebx);  // 0044A941 push ebx
    Push(c, c.ebx);  // 0044A942 push ebx
    CallAt(c, R32(0x92216Cu), 0x0044A949);  // 0044A943 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0044A949 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0044A94E add esp, 0x18
    if (c.eax != c.ebx) {  // 0044A953 jz 0x0044A95A
        c.esi = c.eax + 0x4u;  // 0044A955 lea esi, [eax+0x04]
        goto loc_0044A95C;  // 0044A958 jmp 0x0044A95C
    }
    c.esi = 0u;  // 0044A95A xor esi, esi
loc_0044A95C:
    Push(c, c.ecx);  // 0044A95C push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0044A95D mov [esp+0x1C], esp
    c.eax = c.esp;  // 0044A961 mov eax, esp
    Push(c, c.ecx);  // 0044A963 push ecx
    c.ecx = c.esp;  // 0044A964 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0044A966 mov [esp+0x20], esp
    Push(c, 0x7F6070u);  // 0044A96A push 0x7F6070
    W8(c.eax, uint8_t(0x1u));  // 0044A96F mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0044A977);  // 0044A972 call 0x0011EB50
    Push(c, c.ecx);  // 0044A977 push ecx
    c.ecx = c.esp;  // 0044A978 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044A97A mov [esp+0x1C], esp
    Push(c, c.ebx);  // 0044A97E push ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 0044A97F mov [esp+0x3C], ebx
    CallAt(c, 0x0011D5D0, 0x0044A988);  // 0044A983 call 0x0011D5D0
    c.edx = R32(c.esi);  // 0044A988 mov edx, [esi]
    Push(c, c.ecx);  // 0044A98A push ecx
    c.eax = c.esp;  // 0044A98B mov eax, esp
    c.edi = c.edi | 0xFFFFFFFFu;  // 0044A98D or edi, 0xFFFFFFFF
    W32(c.esp + 0x28u, c.esp);  // 0044A990 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0044A994 mov [eax], edx
    W32(c.esp + 0x3Cu, c.edi);  // 0044A996 mov [esp+0x3C], edi
    CallAt(c, 0x0042FD40, 0x0044A99F);  // 0044A99A call 0x0042FD40
    c.eax = R32(0x921CBCu);  // 0044A99F mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0044A9A4 add esp, 0x10
    if (c.eax != c.ebx) {  // 0044A9A9 jz 0x0044A9B0
        c.esi = c.eax + 0x4u;  // 0044A9AB lea esi, [eax+0x04]
        goto loc_0044A9B2;  // 0044A9AE jmp 0x0044A9B2
    }
    c.esi = 0u;  // 0044A9B0 xor esi, esi
loc_0044A9B2:
    Push(c, c.ecx);  // 0044A9B2 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0044A9B3 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0044A9B7 mov eax, esp
    Push(c, c.ecx);  // 0044A9B9 push ecx
    c.ecx = c.esp;  // 0044A9BA mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0044A9BC mov [esp+0x20], esp
    Push(c, 0x7F6678u);  // 0044A9C0 push 0x7F6678
    W8(c.eax, uint8_t(0x1u));  // 0044A9C5 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0044A9CD);  // 0044A9C8 call 0x0011EB50
    Push(c, c.ecx);  // 0044A9CD push ecx
    c.ecx = c.esp;  // 0044A9CE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044A9D0 mov [esp+0x1C], esp
    Push(c, c.ebx);  // 0044A9D4 push ebx
    W32(c.esp + 0x3Cu, 0x1u);  // 0044A9D5 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D5D0, 0x0044A9E2);  // 0044A9DD call 0x0011D5D0
    Push(c, c.ecx);  // 0044A9E2 push ecx
    c.ecx = R32(c.esi);  // 0044A9E3 mov ecx, [esi]
    c.eax = c.esp;  // 0044A9E5 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0044A9E7 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0044A9EB mov [eax], ecx
    W32(c.esp + 0x3Cu, c.edi);  // 0044A9ED mov [esp+0x3C], edi
    CallAt(c, 0x0042FD40, 0x0044A9F6);  // 0044A9F1 call 0x0042FD40
    c.eax = R32(0x921CBCu);  // 0044A9F6 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0044A9FB add esp, 0x10
    if (c.eax != c.ebx) {  // 0044AA00 jz 0x0044AA07
        c.esi = c.eax + 0x4u;  // 0044AA02 lea esi, [eax+0x04]
        goto loc_0044AA09;  // 0044AA05 jmp 0x0044AA09
    }
    c.esi = 0u;  // 0044AA07 xor esi, esi
loc_0044AA09:
    Push(c, c.ecx);  // 0044AA09 push ecx
    c.ecx = c.esp;  // 0044AA0A mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044AA0C mov [esp+0x1C], esp
    Push(c, 0x7F808Cu);  // 0044AA10 push 0x7F808C
    CallAt(c, 0x0011EB50, 0x0044AA1A);  // 0044AA15 call 0x0011EB50
    c.edx = R32(c.esi);  // 0044AA1A mov edx, [esi]
    Push(c, c.ecx);  // 0044AA1C push ecx
    c.eax = c.esp;  // 0044AA1D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044AA1F mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0044AA23 mov [eax], edx
    CallAt(c, 0x00421760, 0x0044AA2A);  // 0044AA25 call 0x00421760
    c.eax = R32(0x921CBCu);  // 0044AA2A mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044AA2F add esp, 0x08
    if (c.eax != c.ebx) {  // 0044AA34 jz 0x0044AA3B
        c.eax = c.eax + 0x4u;  // 0044AA36 add eax, 0x04
        goto loc_0044AA3D;  // 0044AA39 jmp 0x0044AA3D
    }
    c.eax = 0u;  // 0044AA3B xor eax, eax
loc_0044AA3D:
    c.esi = R32(c.eax);  // 0044AA3D mov esi, [eax]
    Push(c, 0x10u);  // 0044AA3F push 0x10
    CallAt(c, R32(0x922928u), 0x0044AA47);  // 0044AA41 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044AA47 add esp, 0x04
    if (c.eax != c.ebx) {  // 0044AA4C jz 0x0044AA67
        W32(c.eax, 0x7F4A1Cu);  // 0044AA4E mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4216B0u);  // 0044AA54 mov dword ptr [eax+0x04], 0x4216B0
        W32(c.eax + 0x8u, c.esi);  // 0044AA5B mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x7u);  // 0044AA5E mov dword ptr [eax+0x0C], 0x07
        goto loc_0044AA69;  // 0044AA65 jmp 0x0044AA69
    }
    c.eax = 0u;  // 0044AA67 xor eax, eax
loc_0044AA69:
    Push(c, c.ebx);  // 0044AA69 push ebx
    Push(c, c.eax);  // 0044AA6A push eax
    Push(c, c.esi);  // 0044AA6B push esi
    Push(c, c.ebx);  // 0044AA6C push ebx
    Push(c, c.ebx);  // 0044AA6D push ebx
    Push(c, c.ebx);  // 0044AA6E push ebx
    CallAt(c, R32(0x92216Cu), 0x0044AA75);  // 0044AA6F call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0044AA75 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0044AA7A add esp, 0x18
    if (c.eax != c.ebx) {  // 0044AA7F jz 0x0044AA86
        c.esi = c.eax + 0x4u;  // 0044AA81 lea esi, [eax+0x04]
        goto loc_0044AA88;  // 0044AA84 jmp 0x0044AA88
    }
    c.esi = 0u;  // 0044AA86 xor esi, esi
loc_0044AA88:
    Push(c, c.ecx);  // 0044AA88 push ecx
    c.ecx = c.esp;  // 0044AA89 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044AA8B mov [esp+0x1C], esp
    Push(c, 0x7F8050u);  // 0044AA8F push 0x7F8050
    CallAt(c, 0x0011EB50, 0x0044AA99);  // 0044AA94 call 0x0011EB50
    Push(c, c.ecx);  // 0044AA99 push ecx
    c.ecx = R32(c.esi);  // 0044AA9A mov ecx, [esi]
    c.eax = c.esp;  // 0044AA9C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044AA9E mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0044AAA2 mov [eax], ecx
    CallAt(c, 0x00431600, 0x0044AAA9);  // 0044AAA4 call 0x00431600
    c.esi = R32(0x921CBCu);  // 0044AAA9 mov esi, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044AAAF add esp, 0x08
    c.edx = c.esp + 0x10u;  // 0044AAB2 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0044AAB6 push edx
    c.eax = c.esp + 0x1Cu;  // 0044AAB7 lea eax, [esp+0x1C]
    c.esi = c.esi + 0x2E8u;  // 0044AABB add esi, 0x2E8
    c.edi = 0xD4F7F8B4u;  // 0044AAC1 mov edi, 0xD4F7F8B4
    Push(c, c.eax);  // 0044AAC6 push eax
    c.ecx = c.esi;  // 0044AAC7 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 0044AAC9 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x0044AAD2);  // 0044AACD call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0044AAD2 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x18u);  // 0044AAD5 mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 0044AADB jnz 0x0044AAFE
        c.ecx = R32(0x922EC0u);  // 0044AADD mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 0044AAE3 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0044AAE7 push edx
        c.eax = c.esp + 0x14u;  // 0044AAE8 lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 0044AAEC mov [esp+0x20], ecx
        Push(c, c.eax);  // 0044AAF0 push eax
        c.ecx = c.esi;  // 0044AAF1 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0044AAF3 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x0044AAFC);  // 0044AAF7 call 0x004608A0
        c.eax = R32(c.eax);  // 0044AAFC mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 0044AAFE mov [eax+0x0C], ebx
    c.esi = R32(0x921CBCu);  // 0044AB01 mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x18u;  // 0044AB07 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0044AB0B push ecx
    c.edx = c.esp + 0x14u;  // 0044AB0C lea edx, [esp+0x14]
    c.esi = c.esi + 0x208u;  // 0044AB10 add esi, 0x208
    Push(c, c.edx);  // 0044AB16 push edx
    c.ecx = c.esi;  // 0044AB17 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 0044AB19 mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x0044AB22);  // 0044AB1D call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0044AB22 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0044AB25 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0044AB2B jnz 0x0044AB4D
        c.eax = R32(0x922EC0u);  // 0044AB2D mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 0044AB32 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0044AB36 push ecx
        c.edx = c.esp + 0x14u;  // 0044AB37 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0044AB3B push edx
        c.ecx = c.esi;  // 0044AB3C mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0044AB3E mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 0044AB42 mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x0044AB4B);  // 0044AB46 call 0x004608A0
        c.eax = R32(c.eax);  // 0044AB4B mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x2u);  // 0044AB4D mov dword ptr [eax+0x0C], 0x02
    c.esi = R32(0x921CBCu);  // 0044AB54 mov esi, [0x00921CBC]
    c.eax = c.esp + 0x18u;  // 0044AB5A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0044AB5E push eax
    c.ecx = c.esp + 0x14u;  // 0044AB5F lea ecx, [esp+0x14]
    c.esi = c.esi + 0x71Cu;  // 0044AB63 add esi, 0x71C
    Push(c, c.ecx);  // 0044AB69 push ecx
    c.ecx = c.esi;  // 0044AB6A mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 0044AB6C mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x0044AB75);  // 0044AB70 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0044AB75 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0044AB78 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0044AB7E jnz 0x0044ABA1
        c.edx = R32(0x922EC0u);  // 0044AB80 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 0044AB86 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0044AB8A push eax
        c.ecx = c.esp + 0x14u;  // 0044AB8B lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0044AB8F push ecx
        c.ecx = c.esi;  // 0044AB90 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0044AB92 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 0044AB96 mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x0044AB9F);  // 0044AB9A call 0x004608A0
        c.eax = R32(c.eax);  // 0044AB9F mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 0044ABA1 mov [eax+0x0C], ebx
    c.ecx = R32(0x921CBCu);  // 0044ABA4 mov ecx, [0x00921CBC]
    Push(c, 0x7F7C7Cu);  // 0044ABAA push 0x7F7C7C
    c.edx = c.esp + 0x1Cu;  // 0044ABAF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0044ABB3 push edx
    c.ecx = c.ecx + 0x488u;  // 0044ABB4 add ecx, 0x488
    W32(c.esp + 0x20u, c.edi);  // 0044ABBA mov [esp+0x20], edi
    CallAt(c, 0x00461120, 0x0044ABC3);  // 0044ABBE call 0x00461120
    c.ecx = c.eax;  // 0044ABC3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044ABCA);  // 0044ABC5 call 0x0011DD20
    c.esi = R32(0x921CBCu);  // 0044ABCA mov esi, [0x00921CBC]
    c.eax = c.esp + 0x18u;  // 0044ABD0 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0044ABD4 push eax
    c.ecx = c.esp + 0x14u;  // 0044ABD5 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 0044ABD9 add esi, 0x2E8
    Push(c, c.ecx);  // 0044ABDF push ecx
    c.edi = 0x6BE56F34u;  // 0044ABE0 mov edi, 0x6BE56F34
    c.ecx = c.esi;  // 0044ABE5 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 0044ABE7 mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x0044ABF0);  // 0044ABEB call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0044ABF0 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0044ABF3 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0044ABF9 jnz 0x0044AC1C
        c.edx = R32(0x922EC0u);  // 0044ABFB mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 0044AC01 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0044AC05 push eax
        c.ecx = c.esp + 0x14u;  // 0044AC06 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0044AC0A push ecx
        c.ecx = c.esi;  // 0044AC0B mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0044AC0D mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 0044AC11 mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x0044AC1A);  // 0044AC15 call 0x004608A0
        c.eax = R32(c.eax);  // 0044AC1A mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 0044AC1C mov dword ptr [eax+0x0C], 0x05
    c.esi = R32(0x921CBCu);  // 0044AC23 mov esi, [0x00921CBC]
    c.edx = c.esp + 0x18u;  // 0044AC29 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0044AC2D push edx
    c.eax = c.esp + 0x14u;  // 0044AC2E lea eax, [esp+0x14]
    c.esi = c.esi + 0x208u;  // 0044AC32 add esi, 0x208
    Push(c, c.eax);  // 0044AC38 push eax
    c.ecx = c.esi;  // 0044AC39 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 0044AC3B mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x0044AC44);  // 0044AC3F call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0044AC44 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0044AC47 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0044AC4D jnz 0x0044AC70
        c.ecx = R32(0x922EC0u);  // 0044AC4F mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 0044AC55 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0044AC59 push edx
        c.eax = c.esp + 0x14u;  // 0044AC5A lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 0044AC5E mov [esp+0x20], ecx
        Push(c, c.eax);  // 0044AC62 push eax
        c.ecx = c.esi;  // 0044AC63 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0044AC65 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x0044AC6E);  // 0044AC69 call 0x004608A0
        c.eax = R32(c.eax);  // 0044AC6E mov eax, [eax]
    }
    Push(c, 0x7F7D50u);  // 0044AC70 push 0x7F7D50
    c.ecx = c.esp + 0x1Cu;  // 0044AC75 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0044AC79 push ecx
    W32(c.eax + 0xCu, 0xAu);  // 0044AC7A mov dword ptr [eax+0x0C], 0x0A
    c.ecx = R32(0x921CBCu);  // 0044AC81 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x488u;  // 0044AC87 add ecx, 0x488
    W32(c.esp + 0x20u, c.edi);  // 0044AC8D mov [esp+0x20], edi
    CallAt(c, 0x00461120, 0x0044AC96);  // 0044AC91 call 0x00461120
    c.ecx = c.eax;  // 0044AC96 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044AC9D);  // 0044AC98 call 0x0011DD20
    c.esi = R32(0x921CBCu);  // 0044AC9D mov esi, [0x00921CBC]
    c.edx = c.esp + 0x18u;  // 0044ACA3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0044ACA7 push edx
    c.eax = c.esp + 0x14u;  // 0044ACA8 lea eax, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 0044ACAC add esi, 0x2E8
    c.edi = 0x6C6A45C5u;  // 0044ACB2 mov edi, 0x6C6A45C5
    Push(c, c.eax);  // 0044ACB7 push eax
    c.ecx = c.esi;  // 0044ACB8 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 0044ACBA mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x0044ACC3);  // 0044ACBE call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0044ACC3 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0044ACC6 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0044ACCC jnz 0x0044ACEF
        c.ecx = R32(0x922EC0u);  // 0044ACCE mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 0044ACD4 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0044ACD8 push edx
        c.eax = c.esp + 0x14u;  // 0044ACD9 lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 0044ACDD mov [esp+0x20], ecx
        Push(c, c.eax);  // 0044ACE1 push eax
        c.ecx = c.esi;  // 0044ACE2 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0044ACE4 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x0044ACED);  // 0044ACE8 call 0x004608A0
        c.eax = R32(c.eax);  // 0044ACED mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 0044ACEF mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x921CBCu);  // 0044ACF6 mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x18u;  // 0044ACFC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0044AD00 push ecx
    c.edx = c.esp + 0x14u;  // 0044AD01 lea edx, [esp+0x14]
    c.esi = c.esi + 0x208u;  // 0044AD05 add esi, 0x208
    Push(c, c.edx);  // 0044AD0B push edx
    c.ecx = c.esi;  // 0044AD0C mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 0044AD0E mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x0044AD17);  // 0044AD12 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0044AD17 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0044AD1A mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0044AD20 jnz 0x0044AD42
        c.eax = R32(0x922EC0u);  // 0044AD22 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 0044AD27 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0044AD2B push ecx
        c.edx = c.esp + 0x14u;  // 0044AD2C lea edx, [esp+0x14]
        Push(c, c.edx);  // 0044AD30 push edx
        c.ecx = c.esi;  // 0044AD31 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0044AD33 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 0044AD37 mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x0044AD40);  // 0044AD3B call 0x004608A0
        c.eax = R32(c.eax);  // 0044AD40 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x8u);  // 0044AD42 mov dword ptr [eax+0x0C], 0x08
    c.esi = R32(0x921CBCu);  // 0044AD49 mov esi, [0x00921CBC]
    c.eax = c.esp + 0x18u;  // 0044AD4F lea eax, [esp+0x18]
    Push(c, c.eax);  // 0044AD53 push eax
    c.ecx = c.esp + 0x14u;  // 0044AD54 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x71Cu;  // 0044AD58 add esi, 0x71C
    Push(c, c.ecx);  // 0044AD5E push ecx
    c.ecx = c.esi;  // 0044AD5F mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 0044AD61 mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x0044AD6A);  // 0044AD65 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0044AD6A mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0044AD6D mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0044AD73 jnz 0x0044AD96
        c.edx = R32(0x922EC0u);  // 0044AD75 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 0044AD7B lea eax, [esp+0x18]
        Push(c, c.eax);  // 0044AD7F push eax
        c.ecx = c.esp + 0x14u;  // 0044AD80 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0044AD84 push ecx
        c.ecx = c.esi;  // 0044AD85 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0044AD87 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 0044AD8B mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x0044AD94);  // 0044AD8F call 0x004608A0
        c.eax = R32(c.eax);  // 0044AD94 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 0044AD96 mov [eax+0x0C], ebx
    c.ecx = R32(0x921CBCu);  // 0044AD99 mov ecx, [0x00921CBC]
    Push(c, 0x7F7C7Cu);  // 0044AD9F push 0x7F7C7C
    c.edx = c.esp + 0x1Cu;  // 0044ADA4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0044ADA8 push edx
    c.ecx = c.ecx + 0x488u;  // 0044ADA9 add ecx, 0x488
    W32(c.esp + 0x20u, c.edi);  // 0044ADAF mov [esp+0x20], edi
    CallAt(c, 0x00461120, 0x0044ADB8);  // 0044ADB3 call 0x00461120
    c.ecx = c.eax;  // 0044ADB8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044ADBF);  // 0044ADBA call 0x0011DD20
    c.eax = R32(0x921CBCu);  // 0044ADBF mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 0044ADC6 jz 0x0044ADCD
        c.esi = c.eax + 0x4u;  // 0044ADC8 lea esi, [eax+0x04]
        goto loc_0044ADCF;  // 0044ADCB jmp 0x0044ADCF
    }
    c.esi = 0u;  // 0044ADCD xor esi, esi
loc_0044ADCF:
    Push(c, c.ecx);  // 0044ADCF push ecx
    c.ecx = c.esp;  // 0044ADD0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044ADD2 mov [esp+0x1C], esp
    Push(c, 0x7F807Cu);  // 0044ADD6 push 0x7F807C
    CallAt(c, 0x0011EB50, 0x0044ADE0);  // 0044ADDB call 0x0011EB50
    Push(c, c.ecx);  // 0044ADE0 push ecx
    c.ecx = R32(c.esi);  // 0044ADE1 mov ecx, [esi]
    c.eax = c.esp;  // 0044ADE3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044ADE5 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0044ADE9 mov [eax], ecx
    CallAt(c, 0x00421760, 0x0044ADF0);  // 0044ADEB call 0x00421760
    c.edx = R32(0x921CBCu);  // 0044ADF0 mov edx, [0x00921CBC]
    W8(c.edx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 0044ADF6 mov byte ptr [edx+0x260], bl
    c.eax = R32(0x921CBCu);  // 0044ADFC mov eax, [0x00921CBC]
    c.esi = R32(c.eax + 0x4u);  // 0044AE01 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 0044AE04 push 0x0C
    CallAt(c, R32(0x922928u), 0x0044AE0C);  // 0044AE06 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0044AE0C add esp, 0x0C
    if (c.eax != c.ebx) {  // 0044AE11 jz 0x0044AE25
        W32(c.eax, 0x7F5BA0u);  // 0044AE13 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x449F80u);  // 0044AE19 mov dword ptr [eax+0x04], 0x449F80
        W32(c.eax + 0x8u, c.esi);  // 0044AE20 mov [eax+0x08], esi
        goto loc_0044AE27;  // 0044AE23 jmp 0x0044AE27
    }
    c.eax = 0u;  // 0044AE25 xor eax, eax
loc_0044AE27:
    Push(c, c.ebx);  // 0044AE27 push ebx
    Push(c, c.eax);  // 0044AE28 push eax
    Push(c, c.esi);  // 0044AE29 push esi
    Push(c, c.ebx);  // 0044AE2A push ebx
    Push(c, c.ebx);  // 0044AE2B push ebx
    Push(c, c.ebx);  // 0044AE2C push ebx
    CallAt(c, R32(0x92216Cu), 0x0044AE33);  // 0044AE2D call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 0044AE33 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 0044AE37 add esp, 0x18
    c.edi = Pop(c);  // 0044AE3A pop edi
    c.esi = Pop(c);  // 0044AE3B pop esi
    W32(c.fs_base, c.ecx);  // 0044AE3C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0044AE43 pop ebx
    c.esp = c.ebp;  // 0044AE44 mov esp, ebp
    c.ebp = Pop(c);  // 0044AE46 pop ebp
    return Ret(c);  // 0044AE47 ret
}

// BroLvl_prologue_Intro (00453450): calls the script interface's GScr_GetEntArray (2 times), the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's G_CreateCodNote ("briefing"), Scr_WaitTill (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_StopSound (2 times), the script interface's G_StartCodNote, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event1_aa_1"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("event1_drones1b"), Scr_Wait, the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("event1_drones1b"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("event1_drones"), Scr_Wait, the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0xFFFFFFFF, 0xAC6B7235, 0xAC6B7236, 0x3F000000, 0x5B1AF321, 0xF95C2FCF, 0x3F800000, 0x80A98702, 0x40400000, 0x5BCEFC19); threads of BroLvl_prologue_Event1Jeep1, BroScr_NotifyEntsByTargetname, BroLvl_prologue_Event1StukaFlyby, BroScr_DronePathsStartAllCall_6; in an SEH frame, its script strings released
void BroLvl_prologue_Intro(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00453450 push 0xFFFFFFFF
    Push(c, 0x33D98Cu);  // 00453452 push 0x33D98C
    c.eax = R32(c.fs_base);  // 00453457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045345D push eax
    W32(c.fs_base, c.esp);  // 0045345E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00453465 sub esp, 0x24
    c.eax = R32(0x921CBCu);  // 00453468 mov eax, [0x00921CBC]
    Push(c, c.ebx);  // 0045346D push ebx
    Push(c, c.ebp);  // 0045346E push ebp
    Push(c, c.esi);  // 0045346F push esi
    Push(c, c.edi);  // 00453470 push edi
    c.ebx = 0x1u;  // 00453471 mov ebx, 0x01
    Push(c, 0x7F885Cu);  // 00453476 push 0x7F885C
    c.ecx = c.esp + 0x18u;  // 0045347B lea ecx, [esp+0x18]
    W8(c.eax + 0x260u, uint8_t((c.ebx & 0xFF)));  // 0045347F mov byte ptr [eax+0x260], bl
    CallAt(c, 0x0011EB50, 0x0045348A);  // 00453485 call 0x0011EB50
    c.ebp = 0u;  // 0045348A xor ebp, ebp
    Push(c, c.ebp);  // 0045348C push ebp
    Push(c, c.ebp);  // 0045348D push ebp
    Push(c, c.ebp);  // 0045348E push ebp
    c.ecx = c.esp + 0x20u;  // 0045348F lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00453493 push 0xD786B4C
    Push(c, c.ecx);  // 00453498 push ecx
    W32(c.esp + 0x50u, c.ebp);  // 00453499 mov [esp+0x50], ebp
    CallAt(c, R32(0x9221C4u), 0x004534A3);  // 0045349D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004534A3 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004534A6 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004534AA mov esi, eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004534AC mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004534B9);  // 004534B4 call 0x0011D640
    Push(c, 0x7F8848u);  // 004534B9 push 0x7F8848
    c.ecx = c.esp + 0x18u;  // 004534BE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004534C7);  // 004534C2 call 0x0011EB50
    Push(c, c.ebp);  // 004534C7 push ebp
    Push(c, c.ebp);  // 004534C8 push ebp
    Push(c, c.ebp);  // 004534C9 push ebp
    c.edx = c.esp + 0x20u;  // 004534CA lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004534CE push 0xD786B4C
    Push(c, c.edx);  // 004534D3 push edx
    W32(c.esp + 0x50u, c.ebx);  // 004534D4 mov [esp+0x50], ebx
    CallAt(c, R32(0x9221C4u), 0x004534DE);  // 004534D8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004534DE add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004534E1 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004534E5 mov edi, eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004534E7 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004534F4);  // 004534EF call 0x0011D640
    Push(c, 0x7F8834u);  // 004534F4 push 0x7F8834
    c.ecx = c.esp + 0x18u;  // 004534F9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00453502);  // 004534FD call 0x0011EB50
    Push(c, c.ebp);  // 00453502 push ebp
    Push(c, c.ebp);  // 00453503 push ebp
    Push(c, 0xAC6B7235u);  // 00453504 push 0xAC6B7235
    c.eax = c.esp + 0x20u;  // 00453509 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0045350D push eax
    Push(c, c.esi);  // 0045350E push esi
    W32(c.esp + 0x50u, 0x2u);  // 0045350F mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221E4u), 0x0045351D);  // 00453517 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0045351D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00453520 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 00453524 mov [esp+0x18], eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00453528 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00453535);  // 00453530 call 0x0011D640
    c.eax = 0xAC6B7235u;  // 00453535 mov eax, 0xAC6B7235
    Push(c, c.eax);  // 0045353A push eax
    Push(c, c.ecx);  // 0045353B push ecx
    c.eax = c.esp;  // 0045353C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0045353E mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00453542 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00453549);  // 00453544 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00453549 add esp, 0x08
    Push(c, 0x7F881Cu);  // 0045354C push 0x7F881C
    c.ecx = c.esp + 0x18u;  // 00453551 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0045355A);  // 00453555 call 0x0011EB50
    Push(c, c.ebp);  // 0045355A push ebp
    Push(c, c.ebp);  // 0045355B push ebp
    Push(c, 0xAC6B7236u);  // 0045355C push 0xAC6B7236
    c.ecx = c.esp + 0x20u;  // 00453561 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00453565 push ecx
    Push(c, c.edi);  // 00453566 push edi
    W32(c.esp + 0x50u, 0x3u);  // 00453567 mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221E4u), 0x00453575);  // 0045356F call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00453575 add esp, 0x14
    W32(c.esp + 0x1Cu, c.eax);  // 00453578 mov [esp+0x1C], eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 0045357C or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 0045357F lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 00453583 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0045358C);  // 00453587 call 0x0011D640
    c.eax = 0xAC6B7236u;  // 0045358C mov eax, 0xAC6B7236
    Push(c, c.eax);  // 00453591 push eax
    Push(c, c.ecx);  // 00453592 push ecx
    c.eax = c.esp;  // 00453593 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00453595 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00453599 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004535A0);  // 0045359B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004535A0 add esp, 0x08
    Push(c, 0x839930u);  // 004535A3 push 0x839930
    c.ecx = c.esp + 0x18u;  // 004535A8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004535B1);  // 004535AC call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 004535B1 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x3Cu, 0x4u);  // 004535B7 mov dword ptr [esp+0x3C], 0x04
    if (ua != ub) {  // 004535BF jz 0x004535C6
        c.eax = c.eax + 0x6u;  // 004535C1 add eax, 0x06
        goto loc_004535C8;  // 004535C4 jmp 0x004535C8
    }
    c.eax = 0u;  // 004535C6 xor eax, eax
loc_004535C8:
    Push(c, c.ebx);  // 004535C8 push ebx
    Push(c, 0x3F000000u);  // 004535C9 push 0x3F000000
    Push(c, c.ebp);  // 004535CE push ebp
    Push(c, 0x5B1AF321u);  // 004535CF push 0x5B1AF321
    Push(c, c.eax);  // 004535D4 push eax
    CallAt(c, R32(0x922A30u), 0x004535DB);  // 004535D5 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 004535DB add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004535DE lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004535E2 mov edi, eax
    W32(c.esp + 0x3Cu, c.esi);  // 004535E4 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x004535ED);  // 004535E8 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 004535ED mov eax, [0x00921CBC]
    if (c.eax != c.ebp) {  // 004535F4 jz 0x004535FB
        c.ecx = c.eax + 0x4u;  // 004535F6 lea ecx, [eax+0x04]
        goto loc_004535FD;  // 004535F9 jmp 0x004535FD
    }
    c.ecx = 0u;  // 004535FB xor ecx, ecx
loc_004535FD:
    c.edx = R32(c.ecx);  // 004535FD mov edx, [ecx]
    c.eax = 0x5B1AF321u;  // 004535FF mov eax, 0x5B1AF321
    Push(c, c.eax);  // 00453604 push eax
    Push(c, c.ecx);  // 00453605 push ecx
    c.eax = c.esp;  // 00453606 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00453608 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0045360C mov [eax], edx
    CallAt(c, 0x0011E570, 0x00453613);  // 0045360E call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00453613 mov eax, [0x00921CBC]
    W8(c.eax + 0x260u, uint8_t(0x0u));  // 00453618 mov byte ptr [eax+0x260], 0x00
    c.eax = R32(0x921CBCu);  // 0045361F mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00453624 add esp, 0x08
    if (c.eax != c.ebp) {  // 00453629 jz 0x00453630
        c.ecx = c.eax + 0x4u;  // 0045362B lea ecx, [eax+0x04]
        goto loc_00453632;  // 0045362E jmp 0x00453632
    }
    c.ecx = 0u;  // 00453630 xor ecx, ecx
loc_00453632:
    c.eax = 0x5DA71CC2u;  // 00453632 mov eax, 0x5DA71CC2
    Push(c, c.eax);  // 00453637 push eax
    Push(c, c.ecx);  // 00453638 push ecx
    c.ecx = R32(c.ecx);  // 00453639 mov ecx, [ecx]
    c.eax = c.esp;  // 0045363B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045363D mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00453641 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00453648);  // 00453643 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00453648 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0045364D add esp, 0x08
    if (c.eax != c.ebp) {  // 00453652 jz 0x00453659
        c.eax = c.eax + 0x4u;  // 00453654 add eax, 0x04
        goto loc_0045365B;  // 00453657 jmp 0x0045365B
    }
    c.eax = 0u;  // 00453659 xor eax, eax
loc_0045365B:
    LoadSS(c, 0, R32(0x83EB20u));  // 0045365B movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00453663 mov esi, [eax]
    Push(c, 0x14u);  // 00453665 push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00453667 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x00453673);  // 0045366D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00453673 add esp, 0x04
    if (c.eax != c.ebp) {  // 00453678 jz 0x0045369A
        c.edx = R32(c.esp + 0x14u);  // 0045367A mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A58u);  // 0045367E mov dword ptr [eax], 0x7F4A58
        W32(c.eax + 0x4u, 0x42FBD0u);  // 00453684 mov dword ptr [eax+0x04], 0x42FBD0
        W32(c.eax + 0x8u, c.esi);  // 0045368B mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x4ABD5EBu);  // 0045368E mov dword ptr [eax+0x0C], 0x4ABD5EB
        W32(c.eax + 0x10u, c.edx);  // 00453695 mov [eax+0x10], edx
        goto loc_0045369C;  // 00453698 jmp 0x0045369C
    }
    c.eax = 0u;  // 0045369A xor eax, eax
loc_0045369C:
    Push(c, c.ebp);  // 0045369C push ebp
    Push(c, c.eax);  // 0045369D push eax
    Push(c, c.esi);  // 0045369E push esi
    Push(c, c.ebp);  // 0045369F push ebp
    Push(c, c.ebp);  // 004536A0 push ebp
    Push(c, c.ebp);  // 004536A1 push ebp
    CallAt(c, R32(0x92216Cu), 0x004536A8);  // 004536A2 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 004536A8 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 004536AD add esp, 0x18
    if (c.eax != c.ebp) {  // 004536B2 jz 0x004536B9
        c.eax = c.eax + 0x4u;  // 004536B4 add eax, 0x04
        goto loc_004536BB;  // 004536B7 jmp 0x004536BB
    }
    c.eax = 0u;  // 004536B9 xor eax, eax
loc_004536BB:
    c.esi = R32(c.eax);  // 004536BB mov esi, [eax]
    Push(c, 0xCu);  // 004536BD push 0x0C
    CallAt(c, R32(0x922928u), 0x004536C5);  // 004536BF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004536C5 add esp, 0x04
    if (c.eax != c.ebp) {  // 004536CA jz 0x004536DE
        W32(c.eax, 0x7F5BA0u);  // 004536CC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4513B0u);  // 004536D2 mov dword ptr [eax+0x04], 0x4513B0
        W32(c.eax + 0x8u, c.esi);  // 004536D9 mov [eax+0x08], esi
        goto loc_004536E0;  // 004536DC jmp 0x004536E0
    }
    c.eax = 0u;  // 004536DE xor eax, eax
loc_004536E0:
    Push(c, c.ebp);  // 004536E0 push ebp
    Push(c, c.eax);  // 004536E1 push eax
    Push(c, c.esi);  // 004536E2 push esi
    Push(c, c.ebp);  // 004536E3 push ebp
    Push(c, c.ebp);  // 004536E4 push ebp
    Push(c, c.ebp);  // 004536E5 push ebp
    CallAt(c, R32(0x92216Cu), 0x004536EC);  // 004536E6 call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 004536EC mov eax, [esp+0x30]
    Push(c, c.eax);  // 004536F0 push eax
    CallAt(c, R32(0x9221ECu), 0x004536F7);  // 004536F1 call [0x009221EC]
    c.ecx = R32(c.esp + 0x38u);  // 004536F7 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 004536FB push ecx
    CallAt(c, R32(0x9221ECu), 0x00453702);  // 004536FC call [0x009221EC]
    Push(c, c.ebp);  // 00453702 push ebp
    Push(c, 0xF95C2FCFu);  // 00453703 push 0xF95C2FCF
    Push(c, c.edi);  // 00453708 push edi
    CallAt(c, R32(0x922A34u), 0x0045370F);  // 00453709 call [0x00922A34]
    c.edx = R32(0x921CBCu);  // 0045370F mov edx, [0x00921CBC]
    c.esp = c.esp + 0x2Cu;  // 00453715 add esp, 0x2C
    c.eax = 0x90080032u;  // 00453718 mov eax, 0x90080032
    Push(c, c.eax);  // 0045371D push eax
    Push(c, c.ecx);  // 0045371E push ecx
    c.ecx = R32(c.edx + 0x88Cu);  // 0045371F mov ecx, [edx+0x88C]
    c.eax = c.esp;  // 00453725 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00453727 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0045372B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00453732);  // 0045372D call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00453732 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00453737 add esp, 0x08
    if (c.eax != c.ebp) {  // 0045373C jz 0x00453743
        c.eax = c.eax + 0x4u;  // 0045373E add eax, 0x04
        goto loc_00453745;  // 00453741 jmp 0x00453745
    }
    c.eax = 0u;  // 00453743 xor eax, eax
loc_00453745:
    c.esi = R32(c.eax);  // 00453745 mov esi, [eax]
    Push(c, 0xCu);  // 00453747 push 0x0C
    CallAt(c, R32(0x922928u), 0x0045374F);  // 00453749 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045374F add esp, 0x04
    if (c.eax != c.ebp) {  // 00453754 jz 0x00453768
        W32(c.eax, 0x7F5BA0u);  // 00453756 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x451BA0u);  // 0045375C mov dword ptr [eax+0x04], 0x451BA0
        W32(c.eax + 0x8u, c.esi);  // 00453763 mov [eax+0x08], esi
        goto loc_0045376A;  // 00453766 jmp 0x0045376A
    }
    c.eax = 0u;  // 00453768 xor eax, eax
loc_0045376A:
    Push(c, c.ebp);  // 0045376A push ebp
    Push(c, c.eax);  // 0045376B push eax
    Push(c, c.esi);  // 0045376C push esi
    Push(c, c.ebp);  // 0045376D push ebp
    Push(c, c.ebp);  // 0045376E push ebp
    Push(c, c.ebp);  // 0045376F push ebp
    CallAt(c, R32(0x92216Cu), 0x00453776);  // 00453770 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00453776 add esp, 0x18
    Push(c, 0x7F65D8u);  // 00453779 push 0x7F65D8
    c.ecx = c.esp + 0x18u;  // 0045377E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00453787);  // 00453782 call 0x0011EB50
    Push(c, c.ebp);  // 00453787 push ebp
    Push(c, c.ebp);  // 00453788 push ebp
    Push(c, c.ebp);  // 00453789 push ebp
    c.edx = c.esp + 0x20u;  // 0045378A lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0045378E push 0xD786B4C
    Push(c, c.edx);  // 00453793 push edx
    W32(c.esp + 0x50u, 0x5u);  // 00453794 mov dword ptr [esp+0x50], 0x05
    CallAt(c, R32(0x9221C4u), 0x004537A2);  // 0045379C call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004537A2 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004537A5 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004537A8 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004537AC mov esi, eax
    W32(c.esp + 0x3Cu, c.edi);  // 004537AE mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x004537B7);  // 004537B2 call 0x0011D640
    c.eax = 0x6730AE8u;  // 004537B7 mov eax, 0x6730AE8
    Push(c, c.eax);  // 004537BC push eax
    Push(c, c.ecx);  // 004537BD push ecx
    c.eax = c.esp;  // 004537BE mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004537C0 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004537C4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004537CB);  // 004537C6 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 004537CB mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004537D0 add esp, 0x08
    if (c.eax != c.ebp) {  // 004537D5 jz 0x004537DC
        c.esi = c.eax + 0x4u;  // 004537D7 lea esi, [eax+0x04]
        goto loc_004537DE;  // 004537DA jmp 0x004537DE
    }
    c.esi = 0u;  // 004537DC xor esi, esi
loc_004537DE:
    Push(c, 0x7F72A4u);  // 004537DE push 0x7F72A4
    c.ecx = c.esp + 0x20u;  // 004537E3 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004537EC);  // 004537E7 call 0x0011EB50
    Push(c, c.eax);  // 004537EC push eax
    Push(c, c.ecx);  // 004537ED push ecx
    c.ecx = R32(c.esi);  // 004537EE mov ecx, [esi]
    c.eax = c.esp;  // 004537F0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004537F2 mov [esp+0x20], esp
    Push(c, 0x135ED0u);  // 004537F6 push 0x135ED0
    Push(c, c.ebp);  // 004537FB push ebp
    Push(c, c.ebp);  // 004537FC push ebp
    Push(c, c.ebp);  // 004537FD push ebp
    Push(c, c.ebp);  // 004537FE push ebp
    W32(c.esp + 0x58u, 0x6u);  // 004537FF mov dword ptr [esp+0x58], 0x06
    W32(c.eax, c.ecx);  // 00453807 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0045380E);  // 00453809 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0045380E add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 00453811 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.edi);  // 00453815 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0045381E);  // 00453819 call 0x0011D640
    Push(c, 0x3F800000u);  // 0045381E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00453828);  // 00453823 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00453828 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 0045382D add esp, 0x04
    if (c.eax != c.ebp) {  // 00453832 jz 0x00453839
        c.eax = c.eax + 0x4u;  // 00453834 add eax, 0x04
        goto loc_0045383B;  // 00453837 jmp 0x0045383B
    }
    c.eax = 0u;  // 00453839 xor eax, eax
loc_0045383B:
    c.eax = R32(c.eax);  // 0045383B mov eax, [eax]
    Push(c, 0x80A98702u);  // 0045383D push 0x80A98702
    Push(c, c.eax);  // 00453842 push eax
    CallAt(c, R32(0x9221A4u), 0x00453849);  // 00453843 call [0x009221A4]
    c.edx = R32(0x921CBCu);  // 00453849 mov edx, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0045384F add esp, 0x08
    c.eax = 0x90088032u;  // 00453852 mov eax, 0x90088032
    Push(c, c.eax);  // 00453857 push eax
    Push(c, c.ecx);  // 00453858 push ecx
    c.ecx = R32(c.edx + 0x88Cu);  // 00453859 mov ecx, [edx+0x88C]
    c.eax = c.esp;  // 0045385F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00453861 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00453865 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0045386C);  // 00453867 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0045386C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00453871 add esp, 0x08
    if (c.eax != c.ebp) {  // 00453876 jz 0x0045387D
        c.eax = c.eax + 0x4u;  // 00453878 add eax, 0x04
        goto loc_0045387F;  // 0045387B jmp 0x0045387F
    }
    c.eax = 0u;  // 0045387D xor eax, eax
loc_0045387F:
    c.esi = R32(c.eax);  // 0045387F mov esi, [eax]
    Push(c, 0xCu);  // 00453881 push 0x0C
    CallAt(c, R32(0x922928u), 0x00453889);  // 00453883 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00453889 add esp, 0x04
    if (c.eax != c.ebp) {  // 0045388E jz 0x004538A2
        W32(c.eax, 0x7F5BA0u);  // 00453890 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x451DC0u);  // 00453896 mov dword ptr [eax+0x04], 0x451DC0
        W32(c.eax + 0x8u, c.esi);  // 0045389D mov [eax+0x08], esi
        goto loc_004538A4;  // 004538A0 jmp 0x004538A4
    }
    c.eax = 0u;  // 004538A2 xor eax, eax
loc_004538A4:
    Push(c, c.ebp);  // 004538A4 push ebp
    Push(c, c.eax);  // 004538A5 push eax
    Push(c, c.esi);  // 004538A6 push esi
    Push(c, c.ebp);  // 004538A7 push ebp
    Push(c, c.ebp);  // 004538A8 push ebp
    Push(c, c.ebp);  // 004538A9 push ebp
    CallAt(c, R32(0x92216Cu), 0x004538B0);  // 004538AA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004538B0 add esp, 0x18
    W32(c.esp + 0x28u, c.ebp);  // 004538B3 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 004538B7 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 004538BB mov [esp+0x30], ebp
    c.ebx = 0x7u;  // 004538BF mov ebx, 0x07
    Push(c, 0x7F72A4u);  // 004538C4 push 0x7F72A4
    c.ecx = c.esp + 0x18u;  // 004538C9 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.ebx);  // 004538CD mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x004538D6);  // 004538D1 call 0x0011EB50
    Push(c, c.ebp);  // 004538D6 push ebp
    c.edx = c.esp + 0x2Cu;  // 004538D7 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004538DB push edx
    c.eax = 0xD786B4Cu;  // 004538DC mov eax, 0xD786B4C
    Push(c, c.eax);  // 004538E1 push eax
    c.eax = c.esp + 0x20u;  // 004538E2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004538E6 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 004538E7 mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011F5D0, 0x004538F1);  // 004538EC call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004538F1 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004538F4 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004538F8 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00453901);  // 004538FC call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00453901 mov eax, [0x00921CBC]
    if (c.eax != c.ebp) {  // 00453908 jz 0x0045390F
        c.esi = c.eax + 0x4u;  // 0045390A lea esi, [eax+0x04]
        goto loc_00453911;  // 0045390D jmp 0x00453911
    }
    c.esi = 0u;  // 0045390F xor esi, esi
loc_00453911:
    Push(c, 0x7F6644u);  // 00453911 push 0x7F6644
    c.ecx = c.esp + 0x24u;  // 00453916 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0045391F);  // 0045391A call 0x0011EB50
    LoadSS(c, 0, R32(0x83EAF4u));  // 0045391F movss xmm0, dword ptr [0x0083EAF4]
    c.ecx = c.esp + 0x13u;  // 00453927 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 0045392B push ecx
    c.edx = c.esp + 0x20u;  // 0045392C lea edx, [esp+0x20]
    Push(c, c.edx);  // 00453930 push edx
    c.ecx = c.esp + 0x20u;  // 00453931 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00453935 push ecx
    c.edx = c.esp + 0x20u;  // 00453936 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0045393A push edx
    Push(c, c.eax);  // 0045393B push eax
    c.eax = c.esp + 0x3Cu;  // 0045393C lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00453940 push eax
    Push(c, c.ecx);  // 00453941 push ecx
    c.ecx = R32(c.esi);  // 00453942 mov ecx, [esi]
    c.eax = c.esp;  // 00453944 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00453946 mov [esp+0x40], esp
    Push(c, 0x173710u);  // 0045394A push 0x173710
    Push(c, c.ebp);  // 0045394F push ebp
    Push(c, c.ebp);  // 00453950 push ebp
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00453951 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00453957 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ebp);  // 0045395F push ebp
    Push(c, c.ebp);  // 00453960 push ebp
    W8(c.esp + 0x6Cu, uint8_t(0x9u));  // 00453961 mov byte ptr [esp+0x6C], 0x09
    W8(c.esp + 0x43u, uint8_t(0x0u));  // 00453966 mov byte ptr [esp+0x43], 0x00
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0045396B movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, 0x2u);  // 00453971 mov dword ptr [esp+0x44], 0x02
    W32(c.eax, c.ecx);  // 00453979 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00453980);  // 0045397B call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00453980 add esp, 0x30
    c.ecx = c.esp + 0x20u;  // 00453983 lea ecx, [esp+0x20]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00453987 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00453990);  // 0045398B call 0x0011D640
    Push(c, 0x40400000u);  // 00453990 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0045399A);  // 00453995 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 0045399A mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 0045399F add esp, 0x04
    if (c.eax != c.ebp) {  // 004539A4 jz 0x004539AB
        c.eax = c.eax + 0x4u;  // 004539A6 add eax, 0x04
        goto loc_004539AD;  // 004539A9 jmp 0x004539AD
    }
    c.eax = 0u;  // 004539AB xor eax, eax
loc_004539AD:
    c.eax = R32(c.eax);  // 004539AD mov eax, [eax]
    Push(c, 0x5BCEFC19u);  // 004539AF push 0x5BCEFC19
    Push(c, c.eax);  // 004539B4 push eax
    CallAt(c, R32(0x9221A4u), 0x004539BB);  // 004539B5 call [0x009221A4]
    c.eax = R32(c.esp + 0x30u);  // 004539BB mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 004539BF add esp, 0x08
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x3Cu, c.edi);  // 004539C4 mov [esp+0x3C], edi
    if (ua != ub) {  // 004539C8 jz 0x004539D3
        Push(c, c.eax);  // 004539CA push eax
        CallAt(c, 0x002F5E10, 0x004539D0);  // 004539CB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004539D0 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 004539D3 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 004539D7 pop edi
    c.esi = Pop(c);  // 004539D8 pop esi
    c.ebp = Pop(c);  // 004539D9 pop ebp
    W32(c.fs_base, c.ecx);  // 004539DA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004539E1 pop ebx
    c.esp = c.esp + 0x30u;  // 004539E2 add esp, 0x30
    return Ret(c);  // 004539E5 ret
}

// BroLvl_prologue_Event1StukaCrash (004539F0): calls the script interface's GScr_GetEntArray ("event1_stuka_crash"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("event1_drones2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("event1_drones3e"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("event1_drones"), the script interface's GScr_GetEntArray ("event1_sherman_attack"), Scr_WaitTill, BroLvl_prologue_SpawnVehicleDrone ("event1_sherman5_path"), Scr_GetEntArray ("event1_sherman_targets"), PtrVector_Assign_PROLOGUE_45C270, BroLvl_prologue_AddToKeyArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_prologue_SpawnVehicleDrone ("event1_sherman6_path"), Scr_GetEntArray ("event1_sherman_targets"), PtrVector_Assign_PROLOGUE_45C270, BroLvl_prologue_AddToKeyArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event1_sherman3a_start"), Scr_WaitTill, Scr_Wait, Scr_StartThread_ent_str_PROLOGUE ("event1_barn_dude"), Scr_Free (2 times); sets to 1 the bytes +0x18, +0x1C, +0x18, +0x1C of an object it holds (the level object for a notify); threads of BroScr_InitShrimps, BroScr_DronePathsStartAllStaggeredCall; in an SEH frame, its script strings released
void BroLvl_prologue_Event1StukaCrash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004539F0 push 0xFFFFFFFF
    Push(c, 0x33D9EEu);  // 004539F2 push 0x33D9EE
    c.eax = R32(c.fs_base);  // 004539F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004539FD push eax
    W32(c.fs_base, c.esp);  // 004539FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00453A05 sub esp, 0x30
    Push(c, c.ebx);  // 00453A08 push ebx
    Push(c, c.esi);  // 00453A09 push esi
    Push(c, 0x7F88A0u);  // 00453A0A push 0x7F88A0
    c.ecx = c.esp + 0x10u;  // 00453A0F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00453A18);  // 00453A13 call 0x0011EB50
    c.ebx = 0u;  // 00453A18 xor ebx, ebx
    Push(c, c.ebx);  // 00453A1A push ebx
    Push(c, c.ebx);  // 00453A1B push ebx
    Push(c, c.ebx);  // 00453A1C push ebx
    c.eax = c.esp + 0x18u;  // 00453A1D lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00453A21 push 0xD786B4C
    Push(c, c.eax);  // 00453A26 push eax
    W32(c.esp + 0x54u, c.ebx);  // 00453A27 mov [esp+0x54], ebx
    CallAt(c, R32(0x9221C4u), 0x00453A31);  // 00453A2B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00453A31 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00453A34 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00453A38 mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00453A3A mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00453A47);  // 00453A42 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00453A47 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00453A4C push eax
    Push(c, c.ecx);  // 00453A4D push ecx
    c.eax = c.esp;  // 00453A4E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00453A50 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00453A54 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00453A5B);  // 00453A56 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00453A5B mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00453A60 add esp, 0x08
    if (c.eax != c.ebx) {  // 00453A65 jz 0x00453A6C
        c.esi = c.eax + 0x4u;  // 00453A67 lea esi, [eax+0x04]
        goto loc_00453A6E;  // 00453A6A jmp 0x00453A6E
    }
    c.esi = 0u;  // 00453A6C xor esi, esi
loc_00453A6E:
    Push(c, 0x7F753Cu);  // 00453A6E push 0x7F753C
    c.ecx = c.esp + 0x10u;  // 00453A73 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00453A7C);  // 00453A77 call 0x0011EB50
    Push(c, c.eax);  // 00453A7C push eax
    Push(c, c.ecx);  // 00453A7D push ecx
    c.ecx = R32(c.esi);  // 00453A7E mov ecx, [esi]
    c.eax = c.esp;  // 00453A80 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00453A82 mov [esp+0x1C], esp
    Push(c, 0x13DDF0u);  // 00453A86 push 0x13DDF0
    Push(c, c.ebx);  // 00453A8B push ebx
    Push(c, c.ebx);  // 00453A8C push ebx
    Push(c, c.ebx);  // 00453A8D push ebx
    Push(c, c.ebx);  // 00453A8E push ebx
    W32(c.esp + 0x5Cu, 0x1u);  // 00453A8F mov dword ptr [esp+0x5C], 0x01
    W32(c.eax, c.ecx);  // 00453A97 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00453A9E);  // 00453A99 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00453A9E add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 00453AA1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00453AA5 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00453AB2);  // 00453AAD call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00453AB2 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00453AB9 jz 0x00453AC0
        c.eax = c.eax + 0x4u;  // 00453ABB add eax, 0x04
        goto loc_00453AC2;  // 00453ABE jmp 0x00453AC2
    }
    c.eax = 0u;  // 00453AC0 xor eax, eax
loc_00453AC2:
    c.esi = R32(c.eax);  // 00453AC2 mov esi, [eax]
    Push(c, 0xCu);  // 00453AC4 push 0x0C
    CallAt(c, R32(0x922928u), 0x00453ACC);  // 00453AC6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00453ACC add esp, 0x04
    if (c.eax != c.ebx) {  // 00453AD1 jz 0x00453AE5
        W32(c.eax, 0x7F5BA0u);  // 00453AD3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x450BD0u);  // 00453AD9 mov dword ptr [eax+0x04], 0x450BD0
        W32(c.eax + 0x8u, c.esi);  // 00453AE0 mov [eax+0x08], esi
        goto loc_00453AE7;  // 00453AE3 jmp 0x00453AE7
    }
    c.eax = 0u;  // 00453AE5 xor eax, eax
loc_00453AE7:
    Push(c, c.ebx);  // 00453AE7 push ebx
    Push(c, c.eax);  // 00453AE8 push eax
    Push(c, c.esi);  // 00453AE9 push esi
    Push(c, c.ebx);  // 00453AEA push ebx
    Push(c, c.ebx);  // 00453AEB push ebx
    Push(c, c.ebx);  // 00453AEC push ebx
    CallAt(c, R32(0x92216Cu), 0x00453AF3);  // 00453AED call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00453AF3 add esp, 0x18
    W32(c.esp + 0x2Cu, c.ebx);  // 00453AF6 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00453AFA mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00453AFE mov [esp+0x34], ebx
    Push(c, 0x7F734Cu);  // 00453B02 push 0x7F734C
    c.ecx = c.esp + 0x10u;  // 00453B07 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0x2u);  // 00453B0B mov dword ptr [esp+0x44], 0x02
    CallAt(c, 0x0011EB50, 0x00453B18);  // 00453B13 call 0x0011EB50
    Push(c, c.ebx);  // 00453B18 push ebx
    c.edx = c.esp + 0x30u;  // 00453B19 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00453B1D push edx
    c.eax = 0xD786B4Cu;  // 00453B1E mov eax, 0xD786B4C
    Push(c, c.eax);  // 00453B23 push eax
    c.eax = c.esp + 0x18u;  // 00453B24 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00453B28 push eax
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 00453B29 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011F5D0, 0x00453B33);  // 00453B2E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00453B33 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00453B36 lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00453B3A mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D640, 0x00453B44);  // 00453B3F call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00453B44 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00453B4B jz 0x00453B52
        c.esi = c.eax + 0x4u;  // 00453B4D lea esi, [eax+0x04]
        goto loc_00453B54;  // 00453B50 jmp 0x00453B54
    }
    c.esi = 0u;  // 00453B52 xor esi, esi
loc_00453B54:
    Push(c, 0x7F6644u);  // 00453B54 push 0x7F6644
    c.ecx = c.esp + 0x1Cu;  // 00453B59 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00453B62);  // 00453B5D call 0x0011EB50
    LoadSS(c, 0, R32(0x83F1F8u));  // 00453B62 movss xmm0, dword ptr [0x0083F1F8]
    c.ecx = c.esp + 0xBu;  // 00453B6A lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 00453B6E push ecx
    c.edx = c.esp + 0x10u;  // 00453B6F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00453B73 push edx
    c.ecx = c.esp + 0x18u;  // 00453B74 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00453B78 push ecx
    c.edx = c.esp + 0x20u;  // 00453B79 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00453B7D push edx
    Push(c, c.eax);  // 00453B7E push eax
    c.eax = c.esp + 0x40u;  // 00453B7F lea eax, [esp+0x40]
    Push(c, c.eax);  // 00453B83 push eax
    Push(c, c.ecx);  // 00453B84 push ecx
    c.ecx = R32(c.esi);  // 00453B85 mov ecx, [esi]
    c.eax = c.esp;  // 00453B87 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00453B89 mov [esp+0x38], esp
    Push(c, 0x1737E0u);  // 00453B8D push 0x1737E0
    Push(c, c.ebx);  // 00453B92 push ebx
    Push(c, c.ebx);  // 00453B93 push ebx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00453B94 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00453B9A movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebx);  // 00453BA2 push ebx
    Push(c, c.ebx);  // 00453BA3 push ebx
    W8(c.esp + 0x70u, uint8_t(0x4u));  // 00453BA4 mov byte ptr [esp+0x70], 0x04
    W8(c.esp + 0x3Bu, uint8_t((c.ebx & 0xFF)));  // 00453BA9 mov byte ptr [esp+0x3B], bl
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00453BAD movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.ebx);  // 00453BB3 mov [esp+0x44], ebx
    W32(c.eax, c.ecx);  // 00453BB7 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00453BBE);  // 00453BB9 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00453BBE add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 00453BC1 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00453BC5 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D640, 0x00453BCF);  // 00453BCA call 0x0011D640
    Push(c, 0x7F72F4u);  // 00453BCF push 0x7F72F4
    c.ecx = c.esp + 0x10u;  // 00453BD4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00453BDD);  // 00453BD8 call 0x0011EB50
    Push(c, c.ebx);  // 00453BDD push ebx
    Push(c, c.ebx);  // 00453BDE push ebx
    Push(c, c.ebx);  // 00453BDF push ebx
    c.edx = c.esp + 0x18u;  // 00453BE0 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00453BE4 push 0xD786B4C
    Push(c, c.edx);  // 00453BE9 push edx
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 00453BEA mov byte ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9221C4u), 0x00453BF5);  // 00453BEF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00453BF5 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00453BF8 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00453BFC mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00453BFE mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D640, 0x00453C08);  // 00453C03 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00453C08 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00453C0D push eax
    Push(c, c.ecx);  // 00453C0E push ecx
    c.eax = c.esp;  // 00453C0F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00453C11 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00453C15 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00453C1C);  // 00453C17 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00453C1C add esp, 0x08
    W32(c.esp + 0x20u, c.ebx);  // 00453C1F mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00453C23 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00453C27 mov [esp+0x28], ebx
    c.eax = R32(0x921CBCu);  // 00453C2B mov eax, [0x00921CBC]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 00453C32 mov byte ptr [esp+0x40], 0x06
    if (ua != ub) {  // 00453C37 jz 0x00453C3E
        c.esi = c.eax + 0x4u;  // 00453C39 lea esi, [eax+0x04]
        goto loc_00453C40;  // 00453C3C jmp 0x00453C40
    }
    c.esi = 0u;  // 00453C3E xor esi, esi
loc_00453C40:
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 00453C40 mov byte ptr [esp+0x18], 0x01
    c.eax = R32(c.esp + 0x18u);  // 00453C45 mov eax, [esp+0x18]
    Push(c, c.eax);  // 00453C49 push eax
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00453C4A mov byte ptr [esp+0x1C], 0x01
    c.ecx = R32(c.esp + 0x1Cu);  // 00453C4F mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00453C53 push ecx
    Push(c, c.ecx);  // 00453C54 push ecx
    c.ecx = c.esp;  // 00453C55 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00453C57 mov [esp+0x28], esp
    Push(c, 0x7F8888u);  // 00453C5B push 0x7F8888
    CallAt(c, 0x0011EB50, 0x00453C65);  // 00453C60 call 0x0011EB50
    c.edx = R32(c.esi);  // 00453C65 mov edx, [esi]
    c.eax = 0x1668B852u;  // 00453C67 mov eax, 0x1668B852
    Push(c, c.eax);  // 00453C6C push eax
    Push(c, c.ecx);  // 00453C6D push ecx
    c.eax = c.esp;  // 00453C6E mov eax, esp
    W32(c.eax, c.edx);  // 00453C70 mov [eax], edx
    c.eax = c.esp + 0x2Cu;  // 00453C72 lea eax, [esp+0x2C]
    W32(c.esp + 0x30u, c.esp);  // 00453C76 mov [esp+0x30], esp
    Push(c, c.eax);  // 00453C7A push eax
    CallAt(c, 0x0041A2F0, 0x00453C80);  // 00453C7B call 0x0041A2F0
    c.esi = R32(c.eax);  // 00453C80 mov esi, [eax]
    c.esp = c.esp + 0x18u;  // 00453C82 add esp, 0x18
    Push(c, 0x7F76D0u);  // 00453C85 push 0x7F76D0
    c.ecx = c.esp + 0x10u;  // 00453C8A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00453C93);  // 00453C8E call 0x0011EB50
    Push(c, c.ebx);  // 00453C93 push ebx
    c.ecx = c.esp + 0x24u;  // 00453C94 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00453C98 push ecx
    c.eax = 0xD786B4Cu;  // 00453C99 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00453C9E push eax
    c.edx = c.esp + 0x18u;  // 00453C9F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00453CA3 push edx
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 00453CA4 mov byte ptr [esp+0x50], 0x07
    CallAt(c, 0x0011F5D0, 0x00453CAE);  // 00453CA9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00453CAE add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00453CB1 lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 00453CB5 mov byte ptr [esp+0x40], 0x06
    CallAt(c, 0x0011D640, 0x00453CBF);  // 00453CBA call 0x0011D640
    c.esp = c.esp - 0xCu;  // 00453CBF sub esp, 0x0C
    c.ecx = c.esp;  // 00453CC2 mov ecx, esp
    c.eax = c.esp + 0x2Cu;  // 00453CC4 lea eax, [esp+0x2C]
    W32(c.esp + 0x28u, c.esp);  // 00453CC8 mov [esp+0x28], esp
    Push(c, c.eax);  // 00453CCC push eax
    W32(c.ecx, c.ebx);  // 00453CCD mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00453CCF mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00453CD2 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00453CDA);  // 00453CD5 call 0x0045C270
    Push(c, c.ecx);  // 00453CDA push ecx
    c.eax = c.esp;  // 00453CDB mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00453CDD mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00453CE1 mov [eax], esi
    CallAt(c, 0x0043FBD0, 0x00453CE8);  // 00453CE3 call 0x0043FBD0
    LoadSS(c, 0, R32(0x83ECE8u));  // 00453CE8 movss xmm0, dword ptr [0x0083ECE8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00453CF0 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00453CF6 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x14u);  // 00453CFE push 0x14
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00453D00 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x00453D0C);  // 00453D06 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00453D0C add esp, 0x14
    if (c.eax != c.ebx) {  // 00453D11 jz 0x00453D33
        c.ecx = R32(c.esp + 0x18u);  // 00453D13 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x14u);  // 00453D17 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A64u);  // 00453D1B mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x43D4F0u);  // 00453D21 mov dword ptr [eax+0x04], 0x43D4F0
        W32(c.eax + 0x8u, c.esi);  // 00453D28 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00453D2B mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00453D2E mov [eax+0x10], edx
        goto loc_00453D35;  // 00453D31 jmp 0x00453D35
    }
    c.eax = 0u;  // 00453D33 xor eax, eax
loc_00453D35:
    Push(c, c.ebx);  // 00453D35 push ebx
    Push(c, c.eax);  // 00453D36 push eax
    Push(c, c.esi);  // 00453D37 push esi
    Push(c, c.ebx);  // 00453D38 push ebx
    Push(c, c.ebx);  // 00453D39 push ebx
    Push(c, c.ebx);  // 00453D3A push ebx
    CallAt(c, R32(0x92216Cu), 0x00453D41);  // 00453D3B call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00453D41 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00453D46 add esp, 0x18
    if (c.eax != c.ebx) {  // 00453D4B jz 0x00453D52
        c.esi = c.eax + 0x4u;  // 00453D4D lea esi, [eax+0x04]
        goto loc_00453D54;  // 00453D50 jmp 0x00453D54
    }
    c.esi = 0u;  // 00453D52 xor esi, esi
loc_00453D54:
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 00453D54 mov byte ptr [esp+0x18], 0x01
    c.eax = R32(c.esp + 0x18u);  // 00453D59 mov eax, [esp+0x18]
    Push(c, c.eax);  // 00453D5D push eax
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00453D5E mov byte ptr [esp+0x1C], 0x01
    c.ecx = R32(c.esp + 0x1Cu);  // 00453D63 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00453D67 push ecx
    Push(c, c.ecx);  // 00453D68 push ecx
    c.ecx = c.esp;  // 00453D69 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00453D6B mov [esp+0x28], esp
    Push(c, 0x7F8870u);  // 00453D6F push 0x7F8870
    CallAt(c, 0x0011EB50, 0x00453D79);  // 00453D74 call 0x0011EB50
    c.edx = R32(c.esi);  // 00453D79 mov edx, [esi]
    c.eax = 0x1668B852u;  // 00453D7B mov eax, 0x1668B852
    Push(c, c.eax);  // 00453D80 push eax
    Push(c, c.ecx);  // 00453D81 push ecx
    c.eax = c.esp;  // 00453D82 mov eax, esp
    W32(c.eax, c.edx);  // 00453D84 mov [eax], edx
    c.eax = c.esp + 0x2Cu;  // 00453D86 lea eax, [esp+0x2C]
    W32(c.esp + 0x30u, c.esp);  // 00453D8A mov [esp+0x30], esp
    Push(c, c.eax);  // 00453D8E push eax
    CallAt(c, 0x0041A2F0, 0x00453D94);  // 00453D8F call 0x0041A2F0
    c.esi = R32(c.eax);  // 00453D94 mov esi, [eax]
    c.esp = c.esp + 0x18u;  // 00453D96 add esp, 0x18
    Push(c, 0x7F76D0u);  // 00453D99 push 0x7F76D0
    c.ecx = c.esp + 0x10u;  // 00453D9E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00453DA7);  // 00453DA2 call 0x0011EB50
    Push(c, c.ebx);  // 00453DA7 push ebx
    c.ecx = c.esp + 0x24u;  // 00453DA8 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00453DAC push ecx
    c.eax = 0xD786B4Cu;  // 00453DAD mov eax, 0xD786B4C
    Push(c, c.eax);  // 00453DB2 push eax
    c.edx = c.esp + 0x18u;  // 00453DB3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00453DB7 push edx
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 00453DB8 mov byte ptr [esp+0x50], 0x08
    CallAt(c, 0x0011F5D0, 0x00453DC2);  // 00453DBD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00453DC2 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00453DC5 lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 00453DC9 mov byte ptr [esp+0x40], 0x06
    CallAt(c, 0x0011D640, 0x00453DD3);  // 00453DCE call 0x0011D640
    c.esp = c.esp - 0xCu;  // 00453DD3 sub esp, 0x0C
    c.ecx = c.esp;  // 00453DD6 mov ecx, esp
    c.eax = c.esp + 0x2Cu;  // 00453DD8 lea eax, [esp+0x2C]
    W32(c.esp + 0x28u, c.esp);  // 00453DDC mov [esp+0x28], esp
    Push(c, c.eax);  // 00453DE0 push eax
    W32(c.ecx, c.ebx);  // 00453DE1 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00453DE3 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00453DE6 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00453DEE);  // 00453DE9 call 0x0045C270
    Push(c, c.ecx);  // 00453DEE push ecx
    c.eax = c.esp;  // 00453DEF mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00453DF1 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00453DF5 mov [eax], esi
    CallAt(c, 0x0043FBD0, 0x00453DFC);  // 00453DF7 call 0x0043FBD0
    LoadSS(c, 0, R32(0x83ECE8u));  // 00453DFC movss xmm0, dword ptr [0x0083ECE8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00453E04 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00453E0A movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x14u);  // 00453E12 push 0x14
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00453E14 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x00453E20);  // 00453E1A call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00453E20 add esp, 0x14
    if (c.eax != c.ebx) {  // 00453E25 jz 0x00453E47
        c.ecx = R32(c.esp + 0x18u);  // 00453E27 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x14u);  // 00453E2B mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A64u);  // 00453E2F mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x43D4F0u);  // 00453E35 mov dword ptr [eax+0x04], 0x43D4F0
        W32(c.eax + 0x8u, c.esi);  // 00453E3C mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00453E3F mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00453E42 mov [eax+0x10], edx
        goto loc_00453E49;  // 00453E45 jmp 0x00453E49
    }
    c.eax = 0u;  // 00453E47 xor eax, eax
loc_00453E49:
    Push(c, c.ebx);  // 00453E49 push ebx
    Push(c, c.eax);  // 00453E4A push eax
    Push(c, c.esi);  // 00453E4B push esi
    Push(c, c.ebx);  // 00453E4C push ebx
    Push(c, c.ebx);  // 00453E4D push ebx
    Push(c, c.ebx);  // 00453E4E push ebx
    CallAt(c, R32(0x92216Cu), 0x00453E55);  // 00453E4F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00453E55 add esp, 0x18
    Push(c, 0x7F72C4u);  // 00453E58 push 0x7F72C4
    c.ecx = c.esp + 0x10u;  // 00453E5D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00453E66);  // 00453E61 call 0x0011EB50
    Push(c, c.ebx);  // 00453E66 push ebx
    Push(c, c.ebx);  // 00453E67 push ebx
    Push(c, c.ebx);  // 00453E68 push ebx
    c.eax = c.esp + 0x18u;  // 00453E69 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00453E6D push 0xD786B4C
    Push(c, c.eax);  // 00453E72 push eax
    W8(c.esp + 0x54u, uint8_t(0x9u));  // 00453E73 mov byte ptr [esp+0x54], 0x09
    CallAt(c, R32(0x9221C4u), 0x00453E7E);  // 00453E78 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00453E7E add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00453E81 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00453E85 mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 00453E87 mov byte ptr [esp+0x40], 0x06
    CallAt(c, 0x0011D640, 0x00453E91);  // 00453E8C call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00453E91 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00453E96 push eax
    Push(c, c.ecx);  // 00453E97 push ecx
    c.eax = c.esp;  // 00453E98 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00453E9A mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00453E9E mov [eax], esi
    CallAt(c, 0x0011E570, 0x00453EA5);  // 00453EA0 call 0x0011E570
    Push(c, 0x3F800000u);  // 00453EA5 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00453EAF);  // 00453EAA call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00453EAF mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 00453EB4 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00453EB9 jz 0x00453EC0
        c.esi = c.eax + 0x4u;  // 00453EBB lea esi, [eax+0x04]
        goto loc_00453EC2;  // 00453EBE jmp 0x00453EC2
    }
    c.esi = 0u;  // 00453EC0 xor esi, esi
loc_00453EC2:
    Push(c, 0x7F7324u);  // 00453EC2 push 0x7F7324
    c.ecx = c.esp + 0x1Cu;  // 00453EC7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00453ED0);  // 00453ECB call 0x0011EB50
    Push(c, c.eax);  // 00453ED0 push eax
    Push(c, c.ecx);  // 00453ED1 push ecx
    c.ecx = R32(c.esi);  // 00453ED2 mov ecx, [esi]
    c.eax = c.esp;  // 00453ED4 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00453ED6 mov [esp+0x24], esp
    Push(c, 0x43FB40u);  // 00453EDA push 0x43FB40
    Push(c, c.ebx);  // 00453EDF push ebx
    Push(c, c.ebx);  // 00453EE0 push ebx
    Push(c, c.ebx);  // 00453EE1 push ebx
    Push(c, c.ebx);  // 00453EE2 push ebx
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 00453EE3 mov byte ptr [esp+0x5C], 0x0A
    W32(c.eax, c.ecx);  // 00453EE8 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00453EEF);  // 00453EEA call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00453EEF add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 00453EF2 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 00453EF6 mov byte ptr [esp+0x40], 0x06
    CallAt(c, 0x0011D640, 0x00453F00);  // 00453EFB call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 00453F00 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00453F06 mov byte ptr [esp+0x40], 0x02
    if (ua != ub) {  // 00453F0B jz 0x00453F16
        Push(c, c.eax);  // 00453F0D push eax
        CallAt(c, 0x002F5E10, 0x00453F13);  // 00453F0E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00453F13 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 00453F16 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00453F1C mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 00453F24 jz 0x00453F2F
        Push(c, c.eax);  // 00453F26 push eax
        CallAt(c, 0x002F5E10, 0x00453F2C);  // 00453F27 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00453F2C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 00453F2F mov ecx, [esp+0x38]
    c.esi = Pop(c);  // 00453F33 pop esi
    W32(c.fs_base, c.ecx);  // 00453F34 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00453F3B pop ebx
    c.esp = c.esp + 0x3Cu;  // 00453F3C add esp, 0x3C
    return Ret(c);  // 00453F3F ret
}

// BroLvl_prologue_Unlink_StartThread_ent_str_str_f_f_b_PROLOGUE_event1_drones (00453F40): calls the script interface's GScr_Unlink, Scr_StartThread_ent_str_str_f_f_b_PROLOGUE ("event1_drones", "event1_drones3f"), Scr_StartThread_ent_str_PROLOGUE ("event1_drones4"), BroLvl_prologue_FriendlyChainThink, BroLvl_prologue_PlayerAllowByMode, the script interface's GScr_PlayerGiveWeapon ("thompson"), the script interface's GScr_PlayerGiveWeapon ("m1garand"), the script interface's GScr_PlayerGiveWeapon ("fraggrenade"), the script interface's GScr_PlayerSwitchToWeapon ("thompson"), BroScr_LetterboxFade, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_prologue_Iface320WithText ("after_intro"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_PROLOGUE ("event1_drones2"), Scr_StartThread_ent_str_str_f_f_b_PROLOGUE ("event1_drones", "event1_drones2a"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x58 of an object it holds (the level object for a notify); threads of BroScr_SpawnEventDronesCall_4, BroScr_SpawnEventDronesCall_1, BroLvl_prologue_Event1Jeeps, BroScr_DroneDeathThink, BroLvl_prologue_Event1StukaCrash; in an SEH frame, its script strings released
void BroLvl_prologue_Unlink_StartThread_ent_str_str_f_f_b_PROLOGUE_event1_drones(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00453F40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00453F46 push 0xFFFFFFFF
    Push(c, 0x33DA48u);  // 00453F48 push 0x33DA48
    Push(c, c.eax);  // 00453F4D push eax
    c.eax = R32(c.esp + 0x14u);  // 00453F4E mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 00453F52 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00453F59 sub esp, 0x18
    Push(c, c.ebp);  // 00453F5C push ebp
    Push(c, c.esi);  // 00453F5D push esi
    Push(c, c.edi);  // 00453F5E push edi
    Push(c, c.eax);  // 00453F5F push eax
    CallAt(c, R32(0x922214u), 0x00453F66);  // 00453F60 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00453F66 add esp, 0x04
    if (c.eax != 0) {  // 00453F6B jz 0x00453F7D
        c.ecx = R32(0x921CD0u);  // 00453F6D mov ecx, [0x00921CD0]
        Push(c, c.ecx);  // 00453F73 push ecx
        CallAt(c, R32(0x92250Cu), 0x00453F7A);  // 00453F74 call [0x0092250C]
        c.esp = c.esp + 0x4u;  // 00453F7A add esp, 0x04
    }
    c.edi = R32(0x921CBCu);  // 00453F7D mov edi, [0x00921CBC]
    if (c.edi != 0) {  // 00453F85 jz 0x00453F8C
        c.edi = c.edi + 0x4u;  // 00453F87 add edi, 0x04
        goto loc_00453F8E;  // 00453F8A jmp 0x00453F8E
    }
    c.edi = 0u;  // 00453F8C xor edi, edi
loc_00453F8E:
    Push(c, 0x7F6644u);  // 00453F8E push 0x7F6644
    c.ecx = c.esp + 0x20u;  // 00453F93 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00453F9C);  // 00453F97 call 0x0011EB50
    c.esi = c.eax;  // 00453F9C mov esi, eax
    Push(c, 0x7F74DCu);  // 00453F9E push 0x7F74DC
    c.ecx = c.esp + 0x1Cu;  // 00453FA3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, 0x0u);  // 00453FA7 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011EB50, 0x00453FB4);  // 00453FAF call 0x0011EB50
    LoadSS(c, 0, R32(0x83F1F8u));  // 00453FB4 movss xmm0, dword ptr [0x0083F1F8]
    c.edx = c.esp + 0xFu;  // 00453FBC lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00453FC0 push edx
    c.ecx = c.esp + 0x14u;  // 00453FC1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00453FC5 push ecx
    c.edx = c.esp + 0x1Cu;  // 00453FC6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00453FCA push edx
    Push(c, c.esi);  // 00453FCB push esi
    Push(c, c.eax);  // 00453FCC push eax
    Push(c, c.ecx);  // 00453FCD push ecx
    c.ecx = R32(c.edi);  // 00453FCE mov ecx, [edi]
    c.eax = c.esp;  // 00453FD0 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00453FD2 mov [esp+0x38], esp
    Push(c, 0x1751B0u);  // 00453FD6 push 0x1751B0
    Push(c, 0x0u);  // 00453FDB push 0x00
    Push(c, 0x0u);  // 00453FDD push 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00453FDF movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 00453FE5 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, 0x0u);  // 00453FED push 0x00
    Push(c, 0x0u);  // 00453FEF push 0x00
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00453FF1 mov byte ptr [esp+0x58], 0x01
    W8(c.esp + 0x3Bu, uint8_t(0x0u));  // 00453FF6 mov byte ptr [esp+0x3B], 0x00
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00453FFB movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 00454001 mov [eax], ecx
    CallAt(c, 0x0045A720, 0x00454008);  // 00454003 call 0x0045A720
    c.esp = c.esp + 0x2Cu;  // 00454008 add esp, 0x2C
    c.ecx = c.esp + 0x18u;  // 0045400B lea ecx, [esp+0x18]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0045400F mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00454019);  // 00454014 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00454019 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x1Cu;  // 0045401C lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.ebp);  // 00454020 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x00454029);  // 00454024 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00454029 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00454030 jz 0x00454037
        c.esi = c.eax + 0x4u;  // 00454032 lea esi, [eax+0x04]
        goto loc_00454039;  // 00454035 jmp 0x00454039
    }
    c.esi = 0u;  // 00454037 xor esi, esi
loc_00454039:
    Push(c, 0x7F74CCu);  // 00454039 push 0x7F74CC
    c.ecx = c.esp + 0x20u;  // 0045403E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00454047);  // 00454042 call 0x0011EB50
    c.edx = R32(c.esi);  // 00454047 mov edx, [esi]
    Push(c, c.eax);  // 00454049 push eax
    Push(c, c.ecx);  // 0045404A push ecx
    c.eax = c.esp;  // 0045404B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0045404D mov [esp+0x28], esp
    Push(c, 0x174F60u);  // 00454051 push 0x174F60
    Push(c, 0x0u);  // 00454056 push 0x00
    Push(c, 0x0u);  // 00454058 push 0x00
    Push(c, 0x0u);  // 0045405A push 0x00
    Push(c, 0x0u);  // 0045405C push 0x00
    W32(c.esp + 0x48u, 0x2u);  // 0045405E mov dword ptr [esp+0x48], 0x02
    W32(c.eax, c.edx);  // 00454066 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0045406D);  // 00454068 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0045406D add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 00454070 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.ebp);  // 00454074 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0045407D);  // 00454078 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0045407D mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00454084 jz 0x0045408B
        c.ecx = c.eax + 0x4u;  // 00454086 lea ecx, [eax+0x04]
        goto loc_0045408D;  // 00454089 jmp 0x0045408D
    }
    c.ecx = 0u;  // 0045408B xor ecx, ecx
loc_0045408D:
    LoadSS(c, 0, R32(0x83EB20u));  // 0045408D movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 00454095 push ecx
    c.eax = c.esp;  // 00454096 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00454098 mov [esp+0x24], esp
    Push(c, c.ecx);  // 0045409C push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0045409D movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 004540A1 mov ecx, [ecx]
    c.eax = c.esp;  // 004540A3 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004540A5 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 004540A9 mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x004540B0);  // 004540AB call 0x0041BE80
    c.ecx = R32(0x921CBCu);  // 004540B0 mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004540B6 add esp, 0x08
    if (c.ecx != 0) {  // 004540BB jz 0x004540C2
        c.ecx = c.ecx + 0x4u;  // 004540BD add ecx, 0x04
        goto loc_004540C4;  // 004540C0 jmp 0x004540C4
    }
    c.ecx = 0u;  // 004540C2 xor ecx, ecx
loc_004540C4:
    c.edx = R32(c.ecx);  // 004540C4 mov edx, [ecx]
    c.eax = 0x189ECu;  // 004540C6 mov eax, 0x189EC
    Push(c, c.eax);  // 004540CB push eax
    Push(c, c.ecx);  // 004540CC push ecx
    c.eax = c.esp;  // 004540CD mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004540CF mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 004540D3 mov [eax], edx
    CallAt(c, 0x0041F1A0, 0x004540DA);  // 004540D5 call 0x0041F1A0
    c.esp = c.esp + 0x8u;  // 004540DA add esp, 0x08
    Push(c, 0x7F88CCu);  // 004540DD push 0x7F88CC
    c.ecx = c.esp + 0x14u;  // 004540E2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004540EB);  // 004540E6 call 0x0011EB50
    c.ecx = R32(0x921CD0u);  // 004540EB mov ecx, [0x00921CD0]
    c.eax = c.esp + 0x10u;  // 004540F1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004540F5 push eax
    Push(c, c.ecx);  // 004540F6 push ecx
    W32(c.esp + 0x34u, 0x3u);  // 004540F7 mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9227C4u), 0x00454105);  // 004540FF call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 00454105 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00454108 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 0045410C mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x00454115);  // 00454110 call 0x0011D640
    Push(c, 0x7F88C0u);  // 00454115 push 0x7F88C0
    c.ecx = c.esp + 0x14u;  // 0045411A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00454123);  // 0045411E call 0x0011EB50
    c.eax = R32(0x921CD0u);  // 00454123 mov eax, [0x00921CD0]
    c.edx = c.esp + 0x10u;  // 00454128 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0045412C push edx
    Push(c, c.eax);  // 0045412D push eax
    W32(c.esp + 0x34u, 0x4u);  // 0045412E mov dword ptr [esp+0x34], 0x04
    CallAt(c, R32(0x9227C4u), 0x0045413C);  // 00454136 call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 0045413C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0045413F lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 00454143 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0045414C);  // 00454147 call 0x0011D640
    Push(c, 0x839978u);  // 0045414C push 0x839978
    c.ecx = c.esp + 0x14u;  // 00454151 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0045415A);  // 00454155 call 0x0011EB50
    c.edx = R32(0x921CD0u);  // 0045415A mov edx, [0x00921CD0]
    c.ecx = c.esp + 0x10u;  // 00454160 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00454164 push ecx
    Push(c, c.edx);  // 00454165 push edx
    W32(c.esp + 0x34u, 0x5u);  // 00454166 mov dword ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9227C4u), 0x00454174);  // 0045416E call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 00454174 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00454177 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 0045417B mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x00454184);  // 0045417F call 0x0011D640
    Push(c, 0x7F88CCu);  // 00454184 push 0x7F88CC
    c.ecx = c.esp + 0x14u;  // 00454189 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00454192);  // 0045418D call 0x0011EB50
    c.ecx = R32(0x921CD0u);  // 00454192 mov ecx, [0x00921CD0]
    c.eax = c.esp + 0x10u;  // 00454198 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0045419C push eax
    Push(c, c.ecx);  // 0045419D push ecx
    W32(c.esp + 0x34u, 0x6u);  // 0045419E mov dword ptr [esp+0x34], 0x06
    CallAt(c, R32(0x9227E0u), 0x004541AC);  // 004541A6 call [0x009227E0]
    c.esp = c.esp + 0x8u;  // 004541AC add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004541AF lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 004541B3 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x004541BC);  // 004541B7 call 0x0011D640
    c.ecx = R32(0x921CBCu);  // 004541BC mov ecx, [0x00921CBC]
    if (c.ecx != 0) {  // 004541C4 jz 0x004541CB
        c.ecx = c.ecx + 0x4u;  // 004541C6 add ecx, 0x04
        goto loc_004541CD;  // 004541C9 jmp 0x004541CD
    }
    c.ecx = 0u;  // 004541CB xor ecx, ecx
loc_004541CD:
    LoadSS(c, 0, R32(0x83EC24u));  // 004541CD movss xmm0, dword ptr [0x0083EC24]
    Push(c, c.ecx);  // 004541D5 push ecx
    c.eax = c.esp;  // 004541D6 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 004541D8 mov byte ptr [eax], 0x00
    W32(c.esp + 0x24u, c.esp);  // 004541DB mov [esp+0x24], esp
    Push(c, c.ecx);  // 004541DF push ecx
    c.eax = c.esp;  // 004541E0 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 004541E2 mov byte ptr [eax], 0x00
    W32(c.esp + 0x28u, c.esp);  // 004541E5 mov [esp+0x28], esp
    Push(c, c.ecx);  // 004541E9 push ecx
    c.eax = c.esp;  // 004541EA mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004541EC mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 004541F0 movss [eax], xmm0
    c.edx = R32(c.ecx);  // 004541F4 mov edx, [ecx]
    Push(c, c.ecx);  // 004541F6 push ecx
    c.eax = c.esp;  // 004541F7 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004541F9 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004541FD mov [eax], edx
    CallAt(c, 0x00141890, 0x00454204);  // 004541FF call 0x00141890
    c.eax = R32(0x921CBCu);  // 00454204 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 00454209 add esp, 0x10
    if (c.eax != 0) {  // 0045420E jz 0x00454215
        c.eax = c.eax + 0x4u;  // 00454210 add eax, 0x04
        goto loc_00454217;  // 00454213 jmp 0x00454217
    }
    c.eax = 0u;  // 00454215 xor eax, eax
loc_00454217:
    LoadSS(c, 0, R32(0x83EB20u));  // 00454217 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 0045421F mov esi, [eax]
    Push(c, 0x14u);  // 00454221 push 0x14
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00454223 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922928u), 0x0045422F);  // 00454229 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045422F add esp, 0x04
    ua = c.eax;
    c.edi = 0x42FBD0u;  // 00454234 mov edi, 0x42FBD0
    if (ua != 0) {  // 00454239 jz 0x00454257
        c.ecx = R32(c.esp + 0x1Cu);  // 0045423B mov ecx, [esp+0x1C]
        W32(c.eax, 0x7F4A58u);  // 0045423F mov dword ptr [eax], 0x7F4A58
        W32(c.eax + 0x4u, c.edi);  // 00454245 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00454248 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x8178D59Au);  // 0045424B mov dword ptr [eax+0x0C], 0x8178D59A
        W32(c.eax + 0x10u, c.ecx);  // 00454252 mov [eax+0x10], ecx
        goto loc_00454259;  // 00454255 jmp 0x00454259
    }
    c.eax = 0u;  // 00454257 xor eax, eax
loc_00454259:
    Push(c, 0x0u);  // 00454259 push 0x00
    Push(c, c.eax);  // 0045425B push eax
    Push(c, c.esi);  // 0045425C push esi
    Push(c, 0x0u);  // 0045425D push 0x00
    Push(c, 0x0u);  // 0045425F push 0x00
    Push(c, 0x0u);  // 00454261 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00454269);  // 00454263 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00454269 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0045426E add esp, 0x18
    if (c.eax != 0) {  // 00454273 jz 0x0045427A
        c.eax = c.eax + 0x4u;  // 00454275 add eax, 0x04
        goto loc_0045427C;  // 00454278 jmp 0x0045427C
    }
    c.eax = 0u;  // 0045427A xor eax, eax
loc_0045427C:
    LoadSS(c, 0, R32(0x83EB98u));  // 0045427C movss xmm0, dword ptr [0x0083EB98]
    c.esi = R32(c.eax);  // 00454284 mov esi, [eax]
    Push(c, 0x14u);  // 00454286 push 0x14
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00454288 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922928u), 0x00454294);  // 0045428E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00454294 add esp, 0x04
    if (c.eax != 0) {  // 00454299 jz 0x004542B7
        c.edx = R32(c.esp + 0x1Cu);  // 0045429B mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A58u);  // 0045429F mov dword ptr [eax], 0x7F4A58
        W32(c.eax + 0x4u, c.edi);  // 004542A5 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004542A8 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x6E28ADC5u);  // 004542AB mov dword ptr [eax+0x0C], 0x6E28ADC5
        W32(c.eax + 0x10u, c.edx);  // 004542B2 mov [eax+0x10], edx
        goto loc_004542B9;  // 004542B5 jmp 0x004542B9
    }
    c.eax = 0u;  // 004542B7 xor eax, eax
loc_004542B9:
    Push(c, 0x0u);  // 004542B9 push 0x00
    Push(c, c.eax);  // 004542BB push eax
    Push(c, c.esi);  // 004542BC push esi
    Push(c, 0x0u);  // 004542BD push 0x00
    Push(c, 0x0u);  // 004542BF push 0x00
    Push(c, 0x0u);  // 004542C1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004542C9);  // 004542C3 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 004542C9 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x844u);  // 004542CE mov ecx, [eax+0x844]
    c.esp = c.esp + 0x18u;  // 004542D4 add esp, 0x18
    if (c.ecx == 0x392E691Bu) goto loc_00454353;  // 004542DD jz 0x00454353
    Push(c, c.ecx);  // 004542DF push ecx
    c.ecx = c.esp;  // 004542E0 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004542E2 mov [esp+0x24], esp
    Push(c, 0x7F88B4u);  // 004542E6 push 0x7F88B4
    c.esi = c.eax + 0x4u;  // 004542EB lea esi, [eax+0x04]
    CallAt(c, 0x0011EB50, 0x004542F3);  // 004542EE call 0x0011EB50
    Push(c, c.ecx);  // 004542F3 push ecx
    c.ecx = R32(c.esi);  // 004542F4 mov ecx, [esi]
    c.eax = c.esp;  // 004542F6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004542F8 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 004542FC mov [eax], ecx
    CallAt(c, 0x0041A700, 0x00454303);  // 004542FE call 0x0041A700
    c.eax = R32(0x921CBCu);  // 00454303 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00454308 add esp, 0x08
    if (c.eax != 0) {  // 0045430D jz 0x00454314
        c.eax = c.eax + 0x4u;  // 0045430F add eax, 0x04
        goto loc_00454316;  // 00454312 jmp 0x00454316
    }
    c.eax = 0u;  // 00454314 xor eax, eax
loc_00454316:
    c.esi = R32(c.eax);  // 00454316 mov esi, [eax]
    Push(c, 0xCu);  // 00454318 push 0x0C
    CallAt(c, R32(0x922928u), 0x00454320);  // 0045431A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00454320 add esp, 0x04
    if (c.eax != 0) {  // 00454325 jz 0x00454339
        W32(c.eax, 0x7F5BA0u);  // 00454327 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x433130u);  // 0045432D mov dword ptr [eax+0x04], 0x433130
        W32(c.eax + 0x8u, c.esi);  // 00454334 mov [eax+0x08], esi
        goto loc_0045433B;  // 00454337 jmp 0x0045433B
    }
    c.eax = 0u;  // 00454339 xor eax, eax
loc_0045433B:
    Push(c, 0x0u);  // 0045433B push 0x00
    Push(c, c.eax);  // 0045433D push eax
    Push(c, c.esi);  // 0045433E push esi
    Push(c, 0x0u);  // 0045433F push 0x00
    Push(c, 0x0u);  // 00454341 push 0x00
    Push(c, 0x0u);  // 00454343 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0045434B);  // 00454345 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0045434B mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00454350 add esp, 0x18
loc_00454353:
    if (c.eax != 0) {  // 00454355 jz 0x0045435C
        c.esi = c.eax + 0x4u;  // 00454357 lea esi, [eax+0x04]
        goto loc_0045435E;  // 0045435A jmp 0x0045435E
    }
    c.esi = 0u;  // 0045435C xor esi, esi
loc_0045435E:
    Push(c, 0x7F753Cu);  // 0045435E push 0x7F753C
    c.ecx = c.esp + 0x20u;  // 00454363 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0045436C);  // 00454367 call 0x0011EB50
    c.edx = R32(c.esi);  // 0045436C mov edx, [esi]
    Push(c, c.eax);  // 0045436E push eax
    Push(c, c.ecx);  // 0045436F push ecx
    c.eax = c.esp;  // 00454370 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00454372 mov [esp+0x28], esp
    Push(c, 0x171970u);  // 00454376 push 0x171970
    Push(c, 0x0u);  // 0045437B push 0x00
    Push(c, 0x0u);  // 0045437D push 0x00
    Push(c, 0x0u);  // 0045437F push 0x00
    Push(c, 0x0u);  // 00454381 push 0x00
    W32(c.esp + 0x48u, 0x7u);  // 00454383 mov dword ptr [esp+0x48], 0x07
    W32(c.eax, c.edx);  // 0045438B mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00454392);  // 0045438D call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00454392 add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 00454395 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.ebp);  // 00454399 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x004543A2);  // 0045439D call 0x0011D640
    c.edi = R32(0x921CBCu);  // 004543A2 mov edi, [0x00921CBC]
    if (c.edi != 0) {  // 004543AA jz 0x004543B1
        c.edi = c.edi + 0x4u;  // 004543AC add edi, 0x04
        goto loc_004543B3;  // 004543AF jmp 0x004543B3
    }
    c.edi = 0u;  // 004543B1 xor edi, edi
loc_004543B3:
    Push(c, 0x7F6644u);  // 004543B3 push 0x7F6644
    c.ecx = c.esp + 0x14u;  // 004543B8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004543C1);  // 004543BC call 0x0011EB50
    c.esi = c.eax;  // 004543C1 mov esi, eax
    Push(c, 0x7F752Cu);  // 004543C3 push 0x7F752C
    c.ecx = c.esp + 0x18u;  // 004543C8 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0x8u);  // 004543CC mov dword ptr [esp+0x30], 0x08
    CallAt(c, 0x0011EB50, 0x004543D9);  // 004543D4 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB98u));  // 004543D9 movss xmm0, dword ptr [0x0083EB98]
    c.ecx = c.esp + 0xFu;  // 004543E1 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 004543E5 push ecx
    c.edx = c.esp + 0x20u;  // 004543E6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004543EA push edx
    c.edx = R32(c.edi);  // 004543EB mov edx, [edi]
    c.ecx = c.esp + 0x20u;  // 004543ED lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004543F1 push ecx
    Push(c, c.esi);  // 004543F2 push esi
    Push(c, c.eax);  // 004543F3 push eax
    Push(c, c.ecx);  // 004543F4 push ecx
    c.eax = c.esp;  // 004543F5 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 004543F7 mov [esp+0x38], esp
    Push(c, 0x1751B0u);  // 004543FB push 0x1751B0
    Push(c, 0x0u);  // 00454400 push 0x00
    Push(c, 0x0u);  // 00454402 push 0x00
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00454404 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 0045440A movss xmm0, dword ptr [0x0083ECE8]
    Push(c, 0x0u);  // 00454412 push 0x00
    Push(c, 0x0u);  // 00454414 push 0x00
    W8(c.esp + 0x58u, uint8_t(0x9u));  // 00454416 mov byte ptr [esp+0x58], 0x09
    W8(c.esp + 0x3Bu, uint8_t(0x0u));  // 0045441B mov byte ptr [esp+0x3B], 0x00
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00454420 movss [esp+0x44], xmm0
    W32(c.eax, c.edx);  // 00454426 mov [eax], edx
    CallAt(c, 0x0045A720, 0x0045442D);  // 00454428 call 0x0045A720
    c.esp = c.esp + 0x2Cu;  // 0045442D add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 00454430 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x8u));  // 00454434 mov byte ptr [esp+0x2C], 0x08
    CallAt(c, 0x0011D640, 0x0045443E);  // 00454439 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0045443E lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 00454442 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0045444B);  // 00454446 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0045444B mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00454452 jz 0x00454459
        c.eax = c.eax + 0x4u;  // 00454454 add eax, 0x04
        goto loc_0045445B;  // 00454457 jmp 0x0045445B
    }
    c.eax = 0u;  // 00454459 xor eax, eax
loc_0045445B:
    c.esi = R32(c.eax);  // 0045445B mov esi, [eax]
    Push(c, 0xCu);  // 0045445D push 0x0C
    CallAt(c, R32(0x922928u), 0x00454465);  // 0045445F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00454465 add esp, 0x04
    if (c.eax != 0) {  // 0045446A jz 0x0045447E
        W32(c.eax, 0x7F5BA0u);  // 0045446C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4539F0u);  // 00454472 mov dword ptr [eax+0x04], 0x4539F0
        W32(c.eax + 0x8u, c.esi);  // 00454479 mov [eax+0x08], esi
        goto loc_00454480;  // 0045447C jmp 0x00454480
    }
    c.eax = 0u;  // 0045447E xor eax, eax
loc_00454480:
    Push(c, 0x0u);  // 00454480 push 0x00
    Push(c, c.eax);  // 00454482 push eax
    Push(c, c.esi);  // 00454483 push esi
    Push(c, 0x0u);  // 00454484 push 0x00
    Push(c, 0x0u);  // 00454486 push 0x00
    Push(c, 0x0u);  // 00454488 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00454490);  // 0045448A call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 00454490 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 00454494 add esp, 0x18
    c.edi = Pop(c);  // 00454497 pop edi
    c.esi = Pop(c);  // 00454498 pop esi
    W32(c.fs_base, c.ecx);  // 00454499 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 004544A0 pop ebp
    c.esp = c.esp + 0x24u;  // 004544A1 add esp, 0x24
    return Ret(c);  // 004544A4 ret
}

// BroLvl_prologue_Start_Event1Drones_Etc (004571B0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlayerTakeAllWeapons, BroLvl_prologue_FindZone_WaitOnObject ("prologue_zone01"), the script interface's GScr_LoadZoneSync, BroLvl_prologue_Event1JeepAndAA, the script interface's GScr_GetEntArray ("event1_aa_1"), the script interface's ScrEnt_SetHealth, Scr_WaitFrames, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_WaitFrames, the script interface's GScr_GetEntArray ("event1_aa_2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_prologue_SpawnGroup_437A90 ("event1_jeep2"), BroLvl_prologue_SpawnGroup ("event1_jeep2"), BroLvl_prologue_Event1Jeep1, BroLvl_prologue_TriggerByTargetname ("event1_chain1"), Scr_Wait, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_prologue_Event1Drones, BroLvl_prologue_Event1Shermans, BroLvl_prologue_Event1Dozer, BroLvl_prologue_Event1Truck, BroLvl_prologue_StukaDeath, BroLvl_prologue_Event1Mortars; in an SEH frame, its script strings released
void BroLvl_prologue_Start_Event1Drones_Etc(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004571B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004571B6 push 0xFFFFFFFF
    Push(c, 0x33DC1Au);  // 004571B8 push 0x33DC1A
    Push(c, c.eax);  // 004571BD push eax
    c.eax = R32(0x921CBCu);  // 004571BE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 004571C3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004571CA sub esp, 0x20
    ua = c.eax;
    Push(c, c.esi);  // 004571CF push esi
    if (ua != 0) {  // 004571D0 jz 0x004571D7
        c.eax = c.eax + 0x4u;  // 004571D2 add eax, 0x04
        goto loc_004571D9;  // 004571D5 jmp 0x004571D9
    }
    c.eax = 0u;  // 004571D7 xor eax, eax
loc_004571D9:
    LoadSS(c, 0, R32(0x83EB98u));  // 004571D9 movss xmm0, dword ptr [0x0083EB98]
    c.esi = R32(c.eax);  // 004571E1 mov esi, [eax]
    Push(c, 0x10u);  // 004571E3 push 0x10
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 004571E5 movss [esp+0x08], xmm0
    CallAt(c, R32(0x922928u), 0x004571F1);  // 004571EB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004571F1 add esp, 0x04
    if (c.eax != 0) {  // 004571F6 jz 0x00457211
        c.ecx = R32(c.esp + 0x4u);  // 004571F8 mov ecx, [esp+0x04]
        W32(c.eax, 0x7F4A70u);  // 004571FC mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x41A690u);  // 00457202 mov dword ptr [eax+0x04], 0x41A690
        W32(c.eax + 0x8u, c.esi);  // 00457209 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0045720C mov [eax+0x0C], ecx
        goto loc_00457213;  // 0045720F jmp 0x00457213
    }
    c.eax = 0u;  // 00457211 xor eax, eax
loc_00457213:
    Push(c, 0x0u);  // 00457213 push 0x00
    Push(c, c.eax);  // 00457215 push eax
    Push(c, c.esi);  // 00457216 push esi
    Push(c, 0x0u);  // 00457217 push 0x00
    Push(c, 0x0u);  // 00457219 push 0x00
    Push(c, 0x0u);  // 0045721B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457223);  // 0045721D call [0x0092216C]
    c.edx = R32(0x921CD0u);  // 00457223 mov edx, [0x00921CD0]
    Push(c, c.edx);  // 00457229 push edx
    CallAt(c, R32(0x9227D0u), 0x00457230);  // 0045722A call [0x009227D0]
    c.eax = R32(0x921CBCu);  // 00457230 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x1Cu;  // 00457235 add esp, 0x1C
    if (c.eax != 0) {  // 0045723A jz 0x00457241
        c.esi = c.eax + 0x4u;  // 0045723C lea esi, [eax+0x04]
        goto loc_00457243;  // 0045723F jmp 0x00457243
    }
    c.esi = 0u;  // 00457241 xor esi, esi
loc_00457243:
    Push(c, c.ecx);  // 00457243 push ecx
    c.ecx = c.esp;  // 00457244 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00457246 mov [esp+0x0C], esp
    Push(c, 0x7F66E8u);  // 0045724A push 0x7F66E8
    CallAt(c, 0x0011EB50, 0x00457254);  // 0045724F call 0x0011EB50
    Push(c, c.ecx);  // 00457254 push ecx
    c.ecx = R32(c.esi);  // 00457255 mov ecx, [esi]
    c.eax = c.esp;  // 00457257 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00457259 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0045725D mov [eax], ecx
    CallAt(c, 0x00421760, 0x00457264);  // 0045725F call 0x00421760
    c.edx = R32(0x921CBCu);  // 00457264 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x894u);  // 0045726A mov eax, [edx+0x894]
    Push(c, c.eax);  // 00457270 push eax
    CallAt(c, R32(0x9224ACu), 0x00457277);  // 00457271 call [0x009224AC]
    c.esp = c.esp + 0xCu;  // 00457277 add esp, 0x0C
    CallAt(c, 0x00432200, 0x0045727F);  // 0045727A call 0x00432200
    Push(c, 0x7F65D8u);  // 0045727F push 0x7F65D8
    c.ecx = c.esp + 0x8u;  // 00457284 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0045728D);  // 00457288 call 0x0011EB50
    Push(c, 0x0u);  // 0045728D push 0x00
    Push(c, 0x0u);  // 0045728F push 0x00
    Push(c, 0x0u);  // 00457291 push 0x00
    c.eax = c.esp + 0x10u;  // 00457293 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00457297 push 0xD786B4C
    Push(c, c.eax);  // 0045729C push eax
    W32(c.esp + 0x40u, 0x0u);  // 0045729D mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x004572AB);  // 004572A5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004572AB add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004572AE lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004572B2 mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004572B4 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004572C1);  // 004572BC call 0x0011D640
    Push(c, 0x64u);  // 004572C1 push 0x64
    Push(c, c.esi);  // 004572C3 push esi
    CallAt(c, R32(0x922B94u), 0x004572CA);  // 004572C4 call [0x00922B94]
    Push(c, 0x0u);  // 004572CA push 0x00
    CallAt(c, 0x0011E540, 0x004572D1);  // 004572CC call 0x0011E540
    c.ecx = c.esp + 0x24u;  // 004572D1 lea ecx, [esp+0x24]
    Push(c, c.esi);  // 004572D5 push esi
    Push(c, c.ecx);  // 004572D6 push ecx
    CallAt(c, R32(0x922B20u), 0x004572DD);  // 004572D7 call [0x00922B20]
    c.edx = R32(c.eax);  // 004572DD mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 004572DF mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 004572E3 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 004572E6 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 004572EA mov edx, [eax+0x08]
    Push(c, c.esi);  // 004572ED push esi
    W32(c.esp + 0x2Cu, c.edx);  // 004572EE mov [esp+0x2C], edx
    CallAt(c, R32(0x922B90u), 0x004572F8);  // 004572F2 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 004572F8 add eax, 0x32
    W32(c.esp + 0x1Cu, c.eax);  // 004572FB mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004572FF fild [esp+0x1C]
    c.eax = c.esp + 0x24u;  // 00457303 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00457307 push eax
    FstpF(c, c.esp + 0x20u);  // 00457308 fstp [esp+0x20]
    c.ecx = R32(c.esp + 0x20u);  // 0045730C mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 00457310 push ecx
    Push(c, c.esi);  // 00457311 push esi
    CallAt(c, R32(0x922558u), 0x00457318);  // 00457312 call [0x00922558]
    Push(c, 0x0u);  // 00457318 push 0x00
    CallAt(c, 0x0011E540, 0x0045731F);  // 0045731A call 0x0011E540
    c.esp = c.esp + 0x28u;  // 0045731F add esp, 0x28
    Push(c, 0x7F65C0u);  // 00457322 push 0x7F65C0
    c.ecx = c.esp + 0x8u;  // 00457327 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00457330);  // 0045732B call 0x0011EB50
    Push(c, 0x0u);  // 00457330 push 0x00
    Push(c, 0x0u);  // 00457332 push 0x00
    Push(c, 0x0u);  // 00457334 push 0x00
    c.edx = c.esp + 0x10u;  // 00457336 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0045733A push 0xD786B4C
    Push(c, c.edx);  // 0045733F push edx
    W32(c.esp + 0x40u, 0x1u);  // 00457340 mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221C4u), 0x0045734E);  // 00457348 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0045734E add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00457351 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00457355 mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00457357 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00457364);  // 0045735F call 0x0011D640
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00457364 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0045736C movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00457372 movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x18u);  // 0045737A push 0x18
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0045737C movss [esp+0x08], xmm0
    CallAt(c, R32(0x922928u), 0x00457388);  // 00457382 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00457388 add esp, 0x04
    if (c.eax != 0) {  // 0045738D jz 0x004573B6
        c.ecx = R32(c.esp + 0x4u);  // 0045738F mov ecx, [esp+0x04]
        c.edx = R32(c.esp + 0x8u);  // 00457393 mov edx, [esp+0x08]
        W32(c.eax, 0x7F4A04u);  // 00457397 mov dword ptr [eax], 0x7F4A04
        W32(c.eax + 0x4u, 0x430370u);  // 0045739D mov dword ptr [eax+0x04], 0x430370
        W32(c.eax + 0x8u, c.esi);  // 004573A4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x3E8u);  // 004573A7 mov dword ptr [eax+0x0C], 0x3E8
        W32(c.eax + 0x10u, c.ecx);  // 004573AE mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edx);  // 004573B1 mov [eax+0x14], edx
        goto loc_004573B8;  // 004573B4 jmp 0x004573B8
    }
    c.eax = 0u;  // 004573B6 xor eax, eax
loc_004573B8:
    Push(c, 0x0u);  // 004573B8 push 0x00
    Push(c, c.eax);  // 004573BA push eax
    Push(c, c.esi);  // 004573BB push esi
    Push(c, 0x0u);  // 004573BC push 0x00
    Push(c, 0x0u);  // 004573BE push 0x00
    Push(c, 0x0u);  // 004573C0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004573C8);  // 004573C2 call [0x0092216C]
    Push(c, 0x0u);  // 004573C8 push 0x00
    CallAt(c, 0x0011E540, 0x004573CF);  // 004573CA call 0x0011E540
    c.eax = R32(0x921CBCu);  // 004573CF mov eax, [0x00921CBC]
    c.esp = c.esp + 0x1Cu;  // 004573D4 add esp, 0x1C
    if (c.eax != 0) {  // 004573D9 jz 0x004573E0
        c.eax = c.eax + 0x4u;  // 004573DB add eax, 0x04
        goto loc_004573E2;  // 004573DE jmp 0x004573E2
    }
    c.eax = 0u;  // 004573E0 xor eax, eax
loc_004573E2:
    c.esi = R32(c.eax);  // 004573E2 mov esi, [eax]
    Push(c, 0xCu);  // 004573E4 push 0x0C
    CallAt(c, R32(0x922928u), 0x004573EC);  // 004573E6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004573EC add esp, 0x04
    if (c.eax != 0) {  // 004573F1 jz 0x00457405
        W32(c.eax, 0x7F5BA0u);  // 004573F3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4566A0u);  // 004573F9 mov dword ptr [eax+0x04], 0x4566A0
        W32(c.eax + 0x8u, c.esi);  // 00457400 mov [eax+0x08], esi
        goto loc_00457407;  // 00457403 jmp 0x00457407
    }
    c.eax = 0u;  // 00457405 xor eax, eax
loc_00457407:
    Push(c, 0x0u);  // 00457407 push 0x00
    Push(c, c.eax);  // 00457409 push eax
    Push(c, c.esi);  // 0045740A push esi
    Push(c, 0x0u);  // 0045740B push 0x00
    Push(c, 0x0u);  // 0045740D push 0x00
    Push(c, 0x0u);  // 0045740F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457417);  // 00457411 call [0x0092216C]
    Push(c, 0x0u);  // 00457417 push 0x00
    CallAt(c, 0x0011E540, 0x0045741E);  // 00457419 call 0x0011E540
    c.eax = R32(0x921CBCu);  // 0045741E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x1Cu;  // 00457423 add esp, 0x1C
    if (c.eax != 0) {  // 00457428 jz 0x0045742F
        c.eax = c.eax + 0x4u;  // 0045742A add eax, 0x04
        goto loc_00457431;  // 0045742D jmp 0x00457431
    }
    c.eax = 0u;  // 0045742F xor eax, eax
loc_00457431:
    c.esi = R32(c.eax);  // 00457431 mov esi, [eax]
    Push(c, 0xCu);  // 00457433 push 0x0C
    CallAt(c, R32(0x922928u), 0x0045743B);  // 00457435 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045743B add esp, 0x04
    if (c.eax != 0) {  // 00457440 jz 0x00457454
        W32(c.eax, 0x7F5BA0u);  // 00457442 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x44DA60u);  // 00457448 mov dword ptr [eax+0x04], 0x44DA60
        W32(c.eax + 0x8u, c.esi);  // 0045744F mov [eax+0x08], esi
        goto loc_00457456;  // 00457452 jmp 0x00457456
    }
    c.eax = 0u;  // 00457454 xor eax, eax
loc_00457456:
    Push(c, 0x0u);  // 00457456 push 0x00
    Push(c, c.eax);  // 00457458 push eax
    Push(c, c.esi);  // 00457459 push esi
    Push(c, 0x0u);  // 0045745A push 0x00
    Push(c, 0x0u);  // 0045745C push 0x00
    Push(c, 0x0u);  // 0045745E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457466);  // 00457460 call [0x0092216C]
    Push(c, 0x0u);  // 00457466 push 0x00
    CallAt(c, 0x0011E540, 0x0045746D);  // 00457468 call 0x0011E540
    c.eax = R32(0x921CBCu);  // 0045746D mov eax, [0x00921CBC]
    c.esp = c.esp + 0x1Cu;  // 00457472 add esp, 0x1C
    if (c.eax != 0) {  // 00457477 jz 0x0045747E
        c.eax = c.eax + 0x4u;  // 00457479 add eax, 0x04
        goto loc_00457480;  // 0045747C jmp 0x00457480
    }
    c.eax = 0u;  // 0045747E xor eax, eax
loc_00457480:
    c.esi = R32(c.eax);  // 00457480 mov esi, [eax]
    Push(c, 0xCu);  // 00457482 push 0x0C
    CallAt(c, R32(0x922928u), 0x0045748A);  // 00457484 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045748A add esp, 0x04
    if (c.eax != 0) {  // 0045748F jz 0x004574A3
        W32(c.eax, 0x7F5BA0u);  // 00457491 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x44D390u);  // 00457497 mov dword ptr [eax+0x04], 0x44D390
        W32(c.eax + 0x8u, c.esi);  // 0045749E mov [eax+0x08], esi
        goto loc_004574A5;  // 004574A1 jmp 0x004574A5
    }
    c.eax = 0u;  // 004574A3 xor eax, eax
loc_004574A5:
    Push(c, 0x0u);  // 004574A5 push 0x00
    Push(c, c.eax);  // 004574A7 push eax
    Push(c, c.esi);  // 004574A8 push esi
    Push(c, 0x0u);  // 004574A9 push 0x00
    Push(c, 0x0u);  // 004574AB push 0x00
    Push(c, 0x0u);  // 004574AD push 0x00
    CallAt(c, R32(0x92216Cu), 0x004574B5);  // 004574AF call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 004574B5 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 004574BA add esp, 0x18
    if (c.eax != 0) {  // 004574BF jz 0x004574C6
        c.eax = c.eax + 0x4u;  // 004574C1 add eax, 0x04
        goto loc_004574C8;  // 004574C4 jmp 0x004574C8
    }
    c.eax = 0u;  // 004574C6 xor eax, eax
loc_004574C8:
    c.esi = R32(c.eax);  // 004574C8 mov esi, [eax]
    Push(c, 0xCu);  // 004574CA push 0x0C
    CallAt(c, R32(0x922928u), 0x004574D2);  // 004574CC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004574D2 add esp, 0x04
    if (c.eax != 0) {  // 004574D7 jz 0x004574EB
        W32(c.eax, 0x7F5BA0u);  // 004574D9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x450700u);  // 004574DF mov dword ptr [eax+0x04], 0x450700
        W32(c.eax + 0x8u, c.esi);  // 004574E6 mov [eax+0x08], esi
        goto loc_004574ED;  // 004574E9 jmp 0x004574ED
    }
    c.eax = 0u;  // 004574EB xor eax, eax
loc_004574ED:
    Push(c, 0x0u);  // 004574ED push 0x00
    Push(c, c.eax);  // 004574EF push eax
    Push(c, c.esi);  // 004574F0 push esi
    Push(c, 0x0u);  // 004574F1 push 0x00
    Push(c, 0x0u);  // 004574F3 push 0x00
    Push(c, 0x0u);  // 004574F5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004574FD);  // 004574F7 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 004574FD mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00457502 add esp, 0x18
    if (c.eax != 0) {  // 00457507 jz 0x0045750E
        c.eax = c.eax + 0x4u;  // 00457509 add eax, 0x04
        goto loc_00457510;  // 0045750C jmp 0x00457510
    }
    c.eax = 0u;  // 0045750E xor eax, eax
loc_00457510:
    c.esi = R32(c.eax);  // 00457510 mov esi, [eax]
    Push(c, 0xCu);  // 00457512 push 0x0C
    CallAt(c, R32(0x922928u), 0x0045751A);  // 00457514 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045751A add esp, 0x04
    if (c.eax != 0) {  // 0045751F jz 0x00457533
        W32(c.eax, 0x7F5BA0u);  // 00457521 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x432EC0u);  // 00457527 mov dword ptr [eax+0x04], 0x432EC0
        W32(c.eax + 0x8u, c.esi);  // 0045752E mov [eax+0x08], esi
        goto loc_00457535;  // 00457531 jmp 0x00457535
    }
    c.eax = 0u;  // 00457533 xor eax, eax
loc_00457535:
    Push(c, 0x0u);  // 00457535 push 0x00
    Push(c, c.eax);  // 00457537 push eax
    Push(c, c.esi);  // 00457538 push esi
    Push(c, 0x0u);  // 00457539 push 0x00
    Push(c, 0x0u);  // 0045753B push 0x00
    Push(c, 0x0u);  // 0045753D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457545);  // 0045753F call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00457545 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0045754A add esp, 0x18
    if (c.eax != 0) {  // 0045754F jz 0x00457556
        c.esi = c.eax + 0x4u;  // 00457551 lea esi, [eax+0x04]
        goto loc_00457558;  // 00457554 jmp 0x00457558
    }
    c.esi = 0u;  // 00457556 xor esi, esi
loc_00457558:
    Push(c, c.ecx);  // 00457558 push ecx
    c.ecx = c.esp;  // 00457559 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0045755B mov [esp+0x0C], esp
    Push(c, 0x7F6678u);  // 0045755F push 0x7F6678
    CallAt(c, 0x0011EB50, 0x00457569);  // 00457564 call 0x0011EB50
    Push(c, c.ecx);  // 00457569 push ecx
    c.ecx = R32(c.esi);  // 0045756A mov ecx, [esi]
    c.eax = c.esp;  // 0045756C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0045756E mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00457572 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x00457579);  // 00457574 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 00457579 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0045757E add esp, 0x08
    if (c.eax != 0) {  // 00457583 jz 0x0045758A
        c.esi = c.eax + 0x4u;  // 00457585 lea esi, [eax+0x04]
        goto loc_0045758C;  // 00457588 jmp 0x0045758C
    }
    c.esi = 0u;  // 0045758A xor esi, esi
loc_0045758C:
    Push(c, c.ecx);  // 0045758C push ecx
    W32(c.esp + 0xCu, c.esp);  // 0045758D mov [esp+0x0C], esp
    c.eax = c.esp;  // 00457591 mov eax, esp
    Push(c, c.ecx);  // 00457593 push ecx
    c.ecx = c.esp;  // 00457594 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00457596 mov [esp+0x10], esp
    Push(c, 0x7F6678u);  // 0045759A push 0x7F6678
    W8(c.eax, uint8_t(0x1u));  // 0045759F mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004575A7);  // 004575A2 call 0x0011EB50
    Push(c, c.ecx);  // 004575A7 push ecx
    c.ecx = c.esp;  // 004575A8 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004575AA mov [esp+0x10], esp
    Push(c, 0x0u);  // 004575AE push 0x00
    W32(c.esp + 0x3Cu, 0x2u);  // 004575B0 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D5D0, 0x004575BD);  // 004575B8 call 0x0011D5D0
    c.edx = R32(c.esi);  // 004575BD mov edx, [esi]
    Push(c, c.ecx);  // 004575BF push ecx
    c.eax = c.esp;  // 004575C0 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004575C2 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 004575C6 mov [eax], edx
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004575C8 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0042FD40, 0x004575D5);  // 004575D0 call 0x0042FD40
    c.eax = R32(0x921CBCu);  // 004575D5 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 004575DA add esp, 0x10
    if (c.eax != 0) {  // 004575DF jz 0x004575E6
        c.ecx = c.eax + 0x4u;  // 004575E1 lea ecx, [eax+0x04]
        goto loc_004575E8;  // 004575E4 jmp 0x004575E8
    }
    c.ecx = 0u;  // 004575E6 xor ecx, ecx
loc_004575E8:
    Push(c, c.ecx);  // 004575E8 push ecx
    c.ecx = R32(c.ecx);  // 004575E9 mov ecx, [ecx]
    c.eax = c.esp;  // 004575EB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004575ED mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004575F1 mov [eax], ecx
    CallAt(c, 0x004513B0, 0x004575F8);  // 004575F3 call 0x004513B0
    c.eax = R32(0x921CBCu);  // 004575F8 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 004575FD add esp, 0x04
    if (c.eax != 0) {  // 00457602 jz 0x00457609
        c.esi = c.eax + 0x4u;  // 00457604 lea esi, [eax+0x04]
        goto loc_0045760B;  // 00457607 jmp 0x0045760B
    }
    c.esi = 0u;  // 00457609 xor esi, esi
loc_0045760B:
    Push(c, c.ecx);  // 0045760B push ecx
    c.ecx = c.esp;  // 0045760C mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0045760E mov [esp+0x0C], esp
    Push(c, 0x7F86ECu);  // 00457612 push 0x7F86EC
    CallAt(c, 0x0011EB50, 0x0045761C);  // 00457617 call 0x0011EB50
    c.edx = R32(c.esi);  // 0045761C mov edx, [esi]
    Push(c, c.ecx);  // 0045761E push ecx
    c.eax = c.esp;  // 0045761F mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00457621 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00457625 mov [eax], edx
    CallAt(c, 0x00431600, 0x0045762C);  // 00457627 call 0x00431600
    Push(c, 0x3F333333u);  // 0045762C push 0x3F333333
    CallAt(c, 0x0011E4F0, 0x00457636);  // 00457631 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00457636 mov eax, [0x00921CBC]
    W8(c.eax + 0x260u, uint8_t(0x0u));  // 0045763B mov byte ptr [eax+0x260], 0x00
    c.eax = R32(0x921CBCu);  // 00457642 mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 00457647 add esp, 0x0C
    if (c.eax != 0) {  // 0045764C jz 0x00457653
        c.ecx = c.eax + 0x4u;  // 0045764E lea ecx, [eax+0x04]
        goto loc_00457655;  // 00457651 jmp 0x00457655
    }
    c.ecx = 0u;  // 00457653 xor ecx, ecx
loc_00457655:
    c.eax = 0xD06E3679u;  // 00457655 mov eax, 0xD06E3679
    Push(c, c.eax);  // 0045765A push eax
    Push(c, c.ecx);  // 0045765B push ecx
    c.ecx = R32(c.ecx);  // 0045765C mov ecx, [ecx]
    c.eax = c.esp;  // 0045765E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00457660 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00457664 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0045766B);  // 00457666 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0045766B mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00457670 add esp, 0x08
    if (c.eax != 0) {  // 00457675 jz 0x0045767C
        c.eax = c.eax + 0x4u;  // 00457677 add eax, 0x04
        goto loc_0045767E;  // 0045767A jmp 0x0045767E
    }
    c.eax = 0u;  // 0045767C xor eax, eax
loc_0045767E:
    c.esi = R32(c.eax);  // 0045767E mov esi, [eax]
    Push(c, 0x10u);  // 00457680 push 0x10
    CallAt(c, R32(0x922928u), 0x00457688);  // 00457682 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00457688 add esp, 0x04
    if (c.eax != 0) {  // 0045768D jz 0x004576A8
        W32(c.eax, 0x7F4A28u);  // 0045768F mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x453F40u);  // 00457695 mov dword ptr [eax+0x04], 0x453F40
        W32(c.eax + 0x8u, c.esi);  // 0045769C mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x0u);  // 0045769F mov dword ptr [eax+0x0C], 0x00
        goto loc_004576AA;  // 004576A6 jmp 0x004576AA
    }
    c.eax = 0u;  // 004576A8 xor eax, eax
loc_004576AA:
    Push(c, 0x0u);  // 004576AA push 0x00
    Push(c, c.eax);  // 004576AC push eax
    Push(c, c.esi);  // 004576AD push esi
    Push(c, 0x0u);  // 004576AE push 0x00
    Push(c, 0x0u);  // 004576B0 push 0x00
    Push(c, 0x0u);  // 004576B2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004576BA);  // 004576B4 call [0x0092216C]
    Push(c, 0x0u);  // 004576BA push 0x00
    CallAt(c, 0x0011E540, 0x004576C1);  // 004576BC call 0x0011E540
    c.eax = R32(0x921CBCu);  // 004576C1 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x1Cu;  // 004576C6 add esp, 0x1C
    if (c.eax != 0) {  // 004576CB jz 0x004576D2
        c.eax = c.eax + 0x4u;  // 004576CD add eax, 0x04
        goto loc_004576D4;  // 004576D0 jmp 0x004576D4
    }
    c.eax = 0u;  // 004576D2 xor eax, eax
loc_004576D4:
    c.esi = R32(c.eax);  // 004576D4 mov esi, [eax]
    Push(c, 0xCu);  // 004576D6 push 0x0C
    CallAt(c, R32(0x922928u), 0x004576DE);  // 004576D8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004576DE add esp, 0x04
    if (c.eax != 0) {  // 004576E3 jz 0x004576F7
        W32(c.eax, 0x7F5BA0u);  // 004576E5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x445C60u);  // 004576EB mov dword ptr [eax+0x04], 0x445C60
        W32(c.eax + 0x8u, c.esi);  // 004576F2 mov [eax+0x08], esi
        goto loc_004576F9;  // 004576F5 jmp 0x004576F9
    }
    c.eax = 0u;  // 004576F7 xor eax, eax
loc_004576F9:
    Push(c, 0x0u);  // 004576F9 push 0x00
    Push(c, c.eax);  // 004576FB push eax
    Push(c, c.esi);  // 004576FC push esi
    Push(c, 0x0u);  // 004576FD push 0x00
    Push(c, 0x0u);  // 004576FF push 0x00
    Push(c, 0x0u);  // 00457701 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00457709);  // 00457703 call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 00457709 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 0045770D add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00457710 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00457717 pop esi
    c.esp = c.esp + 0x2Cu;  // 00457718 add esp, 0x2C
    return Ret(c);  // 0045771B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00423240) { decomp::BroLvl_prologue_EndOn_ScrIface_Jump9E8_tag_driver(ctx); }
DECOMP_FUNC(0042C870) { decomp::BroLvl_prologue_GetEntArray_EndOn_event3_panzer1(ctx); }
DECOMP_FUNC(0043F490) { decomp::BroLvl_prologue_Md1044Scene(ctx); }
DECOMP_FUNC(00441880) { decomp::BroLvl_prologue_Event1Panzer1(ctx); }
DECOMP_FUNC(004418F9) { decomp::BroLvl_prologue_DynArray_Resize_StalingradSpawn_event1_panzer1_allies(ctx); }
DECOMP_FUNC(004424C0) { decomp::BroLvl_prologue_Event3TankInBuilding(ctx); }
DECOMP_FUNC(0044A8D0) { decomp::BroLvl_prologue_ZoneTransitions(ctx); }
DECOMP_FUNC(00453450) { decomp::BroLvl_prologue_Intro(ctx); }
DECOMP_FUNC(004539F0) { decomp::BroLvl_prologue_Event1StukaCrash(ctx); }
DECOMP_FUNC(00453F40) { decomp::BroLvl_prologue_Unlink_StartThread_ent_str_str_f_f_b_PROLOGUE_event1_drones(ctx); }
DECOMP_FUNC(004571B0) { decomp::BroLvl_prologue_Start_Event1Drones_Etc(ctx); }
