// script / PIANLUPO mission section, agent 2 round 44: pianlupo level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_pianlupo_ScrSentient_SetFloat_18_GetNode_targetname (00604870): calls the script interface's ScrSentient_SetFloat_18, the script interface's GScr_GetNode ("targetname", "ev8_bunker1_goal1"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), the script interface's GScr_GetEntArray ("ev8_bunker1_mg"), the script interface's Scr_ActorUseTurret, Scr_WaitTill, the script interface's Scr_ActorStopUseTurret, the script interface's GScr_GetNode ("targetname", "ev8_bunker1_goal2"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("ev8_bunker1_mg"), the script interface's GScr_SetEntFlag400, the script interface's GScr_GetEntArray ("ev8_bunker1_mg_pod"), the script interface's GScr_SetEntFlag400, the script interface's GScr_GetEntArray ("ev8_bunker1_mg"), the script interface's Scr_GetTurretTarget, the script interface's GScr_GetEntArray ("ev8_bunker1_mg"), the script interface's Ent_UseBy, the script interface's GScr_GetEntArray ("ev8_bunker1_mg"), the script interface's GScr_Turret_MakeUnusable, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "ev8_bunker1_goal3"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "ev8_bunker1_goal4", "targetname", "ev8_bunker2_goal1"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), the script interface's GScr_GetEntArray ("ev8_bunker2_mg"), the script interface's Scr_ActorUseTurret, Scr_WaitTill, the script interface's Scr_ActorStopUseTurret, the script interface's GScr_GetNode ("targetname", "ev8_bunker2_goal2"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("ev8_bunker2_mg"), the script interface's GScr_SetEntFlag400, the script interface's GScr_GetEntArray ("ev8_bunker2_mg_pod"), the script interface's GScr_SetEntFlag400, the script interface's GScr_GetEntArray ("ev8_bunker2_mg"), the script interface's Scr_GetTurretTarget, the script interface's GScr_GetEntArray ("ev8_bunker2_mg"), the script interface's Ent_UseBy, the script interface's GScr_GetEntArray ("ev8_bunker2_mg"), the script interface's GScr_Turret_MakeUnusable, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "ev8_bunker2_goal3"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "ev8_bunker2_goal4"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "ev8_bunker3_goal1"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), the script interface's GScr_GetEntArray ("ev8_bunker3_mg"), the script interface's Scr_ActorUseTurret, Scr_WaitTill, the script interface's Scr_ActorStopUseTurret, the script interface's GScr_GetNode ("targetname", "ev8_bunker3_goal2"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("ev8_bunker3_mg"), the script interface's GScr_SetEntFlag400, the script interface's GScr_GetEntArray ("ev8_bunker3_mg_pod"), the script interface's GScr_SetEntFlag400, the script interface's GScr_GetEntArray ("ev8_bunker3_mg"), the script interface's Scr_GetTurretTarget, the script interface's GScr_GetEntArray ("ev8_bunker3_mg"), the script interface's Ent_UseBy, the script interface's GScr_GetEntArray ("ev8_bunker3_mg"), the script interface's GScr_Turret_MakeUnusable, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "ev8_bunker3_goal3"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "ev8_bunker3_goal4"), the script interface's GScr_SetGoalPosFromNode; sets to 1 the byte +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_ScrSentient_SetFloat_18_GetNode_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00604870 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00604876 push 0xFFFFFFFF
    Push(c, 0x3532A8u);  // 00604878 push 0x3532A8
    Push(c, c.eax);  // 0060487D push eax
    W32(c.fs_base, c.esp);  // 0060487E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00604885 sub esp, 0x14
    Push(c, c.ebx);  // 00604888 push ebx
    Push(c, c.ebp);  // 00604889 push ebp
    Push(c, c.esi);  // 0060488A push esi
    Push(c, c.edi);  // 0060488B push edi
    c.edi = R32(c.esp + 0x34u);  // 0060488C mov edi, [esp+0x34]
    Push(c, 0x40800000u);  // 00604890 push 0x40800000
    Push(c, c.edi);  // 00604895 push edi
    CallAt(c, R32(0x922DF4u), 0x0060489C);  // 00604896 call [0x00922DF4]
    c.eax = R32(c.esp + 0x40u);  // 0060489C mov eax, [esp+0x40]
    c.esp = c.esp + 0x8u;  // 006048A0 add esp, 0x08
    if (c.eax != 0x1u) goto loc_00604C67;  // 006048A6 jnz 0x00604C67
    Push(c, 0x82DDA8u);  // 006048AC push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006048B1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006048BA);  // 006048B5 call 0x0011EB50
    c.ebp = 0u;  // 006048BA xor ebp, ebp
    Push(c, 0x80E06Cu);  // 006048BC push 0x80E06C
    c.ecx = c.esp + 0x14u;  // 006048C1 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebp);  // 006048C5 mov [esp+0x30], ebp
    CallAt(c, 0x0011EB50, 0x006048CE);  // 006048C9 call 0x0011EB50
    Push(c, c.ebp);  // 006048CE push ebp
    Push(c, c.ebp);  // 006048CF push ebp
    c.eax = c.esp + 0x1Cu;  // 006048D0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006048D4 push eax
    c.ecx = c.esp + 0x1Cu;  // 006048D5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006048D9 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 006048DA mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221CCu), 0x006048E5);  // 006048DF call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006048E5 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006048E8 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, c.eax);  // 006048ED mov [esp+0x38], eax
    if (ua == ub) {  // 006048F1 jnz 0x006048F7
        W32(c.esp + 0x38u, c.ebp);  // 006048F3 mov [esp+0x38], ebp
    }
    c.edx = c.esp + 0x38u;  // 006048F7 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006048FB push edx
    Push(c, c.edi);  // 006048FC push edi
    CallAt(c, R32(0x922688u), 0x00604903);  // 006048FD call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00604903 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00604906 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0060490A mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00604914);  // 0060490F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00604914 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.esi);  // 00604918 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604921);  // 0060491C call 0x0011D640
    Push(c, 0x83AD18u);  // 00604921 push 0x83AD18
    Push(c, c.ecx);  // 00604926 push ecx
    c.eax = c.esp;  // 00604927 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00604929 mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 0060492D mov [eax], edi
    CallAt(c, 0x0011E750, 0x00604934);  // 0060492F call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00604934 add esp, 0x08
    Push(c, 0x80E05Cu);  // 00604937 push 0x80E05C
    c.ecx = c.esp + 0x3Cu;  // 0060493C lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00604945);  // 00604940 call 0x0011EB50
    Push(c, c.ebp);  // 00604945 push ebp
    Push(c, c.ebp);  // 00604946 push ebp
    Push(c, c.ebp);  // 00604947 push ebp
    c.eax = c.esp + 0x44u;  // 00604948 lea eax, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 0060494C push 0xD786B4C
    Push(c, c.eax);  // 00604951 push eax
    W32(c.esp + 0x40u, 0x2u);  // 00604952 mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221C4u), 0x00604960);  // 0060495A call [0x009221C4]
    Push(c, c.eax);  // 00604960 push eax
    Push(c, c.edi);  // 00604961 push edi
    CallAt(c, R32(0x92272Cu), 0x00604968);  // 00604962 call [0x0092272C]
    c.esp = c.esp + 0x1Cu;  // 00604968 add esp, 0x1C
    c.ecx = c.esp + 0x38u;  // 0060496B lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.esi);  // 0060496F mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604978);  // 00604973 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00604978 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0060497F jz 0x00604986
        c.ecx = c.eax + 0x4u;  // 00604981 lea ecx, [eax+0x04]
        goto loc_00604988;  // 00604984 jmp 0x00604988
    }
    c.ecx = 0u;  // 00604986 xor ecx, ecx
loc_00604988:
    c.eax = 0x47D18FCDu;  // 00604988 mov eax, 0x47D18FCD
    Push(c, c.eax);  // 0060498D push eax
    Push(c, c.ecx);  // 0060498E push ecx
    c.ecx = R32(c.ecx);  // 0060498F mov ecx, [ecx]
    c.eax = c.esp;  // 00604991 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00604993 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 00604997 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0060499E);  // 00604999 call 0x0011E570
    Push(c, c.edi);  // 0060499E push edi
    CallAt(c, R32(0x922730u), 0x006049A5);  // 0060499F call [0x00922730]
    c.esp = c.esp + 0xCu;  // 006049A5 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 006049A8 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006049AD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006049B6);  // 006049B1 call 0x0011EB50
    c.ebx = 0x3u;  // 006049B6 mov ebx, 0x03
    Push(c, 0x80E048u);  // 006049BB push 0x80E048
    c.ecx = c.esp + 0x18u;  // 006049C0 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 006049C4 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x006049CD);  // 006049C8 call 0x0011EB50
    Push(c, c.ebp);  // 006049CD push ebp
    Push(c, c.ebp);  // 006049CE push ebp
    c.edx = c.esp + 0x18u;  // 006049CF lea edx, [esp+0x18]
    Push(c, c.edx);  // 006049D3 push edx
    c.eax = c.esp + 0x20u;  // 006049D4 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006049D8 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 006049D9 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9221CCu), 0x006049E4);  // 006049DE call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006049E4 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, c.eax);  // 006049E9 mov [esp+0x38], eax
    if (ua == ub) {  // 006049ED jnz 0x006049F3
        W32(c.esp + 0x38u, c.ebp);  // 006049EF mov [esp+0x38], ebp
    }
    c.ecx = c.esp + 0x38u;  // 006049F3 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006049F7 push ecx
    Push(c, c.edi);  // 006049F8 push edi
    CallAt(c, R32(0x922688u), 0x006049FF);  // 006049F9 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006049FF add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00604A02 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00604A06 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00604A0F);  // 00604A0A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00604A0F lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 00604A13 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604A1C);  // 00604A17 call 0x0011D640
    Push(c, 0x80E05Cu);  // 00604A1C push 0x80E05C
    c.ecx = c.esp + 0x3Cu;  // 00604A21 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00604A2A);  // 00604A25 call 0x0011EB50
    Push(c, c.ebp);  // 00604A2A push ebp
    Push(c, c.ebp);  // 00604A2B push ebp
    Push(c, c.ebp);  // 00604A2C push ebp
    c.edx = c.esp + 0x44u;  // 00604A2D lea edx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 00604A31 push 0xD786B4C
    Push(c, c.edx);  // 00604A36 push edx
    W32(c.esp + 0x40u, 0x5u);  // 00604A37 mov dword ptr [esp+0x40], 0x05
    CallAt(c, R32(0x9221C4u), 0x00604A45);  // 00604A3F call [0x009221C4]
    Push(c, c.eax);  // 00604A45 push eax
    CallAt(c, R32(0x922568u), 0x00604A4C);  // 00604A46 call [0x00922568]
    c.esp = c.esp + 0x18u;  // 00604A4C add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 00604A4F lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.esi);  // 00604A53 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604A5C);  // 00604A57 call 0x0011D640
    Push(c, 0x80E034u);  // 00604A5C push 0x80E034
    c.ecx = c.esp + 0x3Cu;  // 00604A61 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00604A6A);  // 00604A65 call 0x0011EB50
    Push(c, c.ebp);  // 00604A6A push ebp
    Push(c, c.ebp);  // 00604A6B push ebp
    Push(c, c.ebp);  // 00604A6C push ebp
    c.eax = c.esp + 0x44u;  // 00604A6D lea eax, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 00604A71 push 0xD786B4C
    Push(c, c.eax);  // 00604A76 push eax
    W32(c.esp + 0x40u, 0x6u);  // 00604A77 mov dword ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9221C4u), 0x00604A85);  // 00604A7F call [0x009221C4]
    Push(c, c.eax);  // 00604A85 push eax
    CallAt(c, R32(0x922568u), 0x00604A8C);  // 00604A86 call [0x00922568]
    c.esp = c.esp + 0x18u;  // 00604A8C add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 00604A8F lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.esi);  // 00604A93 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604A9C);  // 00604A97 call 0x0011D640
    Push(c, 0x80E05Cu);  // 00604A9C push 0x80E05C
    c.ecx = c.esp + 0x3Cu;  // 00604AA1 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00604AAA);  // 00604AA5 call 0x0011EB50
    Push(c, c.ebp);  // 00604AAA push ebp
    Push(c, c.ebp);  // 00604AAB push ebp
    Push(c, c.ebp);  // 00604AAC push ebp
    c.ecx = c.esp + 0x44u;  // 00604AAD lea ecx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 00604AB1 push 0xD786B4C
    Push(c, c.ecx);  // 00604AB6 push ecx
    W32(c.esp + 0x40u, 0x7u);  // 00604AB7 mov dword ptr [esp+0x40], 0x07
    CallAt(c, R32(0x9221C4u), 0x00604AC5);  // 00604ABF call [0x009221C4]
    Push(c, c.eax);  // 00604AC5 push eax
    CallAt(c, R32(0x922588u), 0x00604ACC);  // 00604AC6 call [0x00922588]
    c.ecx = R32(0x921F18u);  // 00604ACC mov ecx, [0x00921F18]
    c.esp = c.esp + 0x18u;  // 00604AD2 add esp, 0x18
    ua = c.eax; ub = c.ecx;
    c.ecx = c.esp + 0x38u;  // 00604AD7 lea ecx, [esp+0x38]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 00604ADB setz bl
    W32(c.esp + 0x2Cu, c.esi);  // 00604ADE mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604AE7);  // 00604AE2 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00604AE9 jz 0x00604B32
        Push(c, 0x80E05Cu);  // 00604AEB push 0x80E05C
        c.ecx = c.esp + 0x3Cu;  // 00604AF0 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x00604AF9);  // 00604AF4 call 0x0011EB50
        Push(c, c.ebp);  // 00604AF9 push ebp
        Push(c, c.ebp);  // 00604AFA push ebp
        Push(c, c.ebp);  // 00604AFB push ebp
        c.edx = c.esp + 0x44u;  // 00604AFC lea edx, [esp+0x44]
        Push(c, 0xD786B4Cu);  // 00604B00 push 0xD786B4C
        Push(c, c.edx);  // 00604B05 push edx
        W32(c.esp + 0x40u, 0x8u);  // 00604B06 mov dword ptr [esp+0x40], 0x08
        CallAt(c, R32(0x9221C4u), 0x00604B14);  // 00604B0E call [0x009221C4]
        c.ecx = R32(0x921F18u);  // 00604B14 mov ecx, [0x00921F18]
        Push(c, c.ecx);  // 00604B1A push ecx
        Push(c, c.eax);  // 00604B1B push eax
        CallAt(c, R32(0x92252Cu), 0x00604B22);  // 00604B1C call [0x0092252C]
        c.esp = c.esp + 0x1Cu;  // 00604B22 add esp, 0x1C
        c.ecx = c.esp + 0x38u;  // 00604B25 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 00604B29 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x00604B32);  // 00604B2D call 0x0011D640
    }
    Push(c, 0x80E05Cu);  // 00604B32 push 0x80E05C
    c.ecx = c.esp + 0x3Cu;  // 00604B37 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00604B40);  // 00604B3B call 0x0011EB50
    Push(c, c.ebp);  // 00604B40 push ebp
    Push(c, c.ebp);  // 00604B41 push ebp
    Push(c, c.ebp);  // 00604B42 push ebp
    c.edx = c.esp + 0x44u;  // 00604B43 lea edx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 00604B47 push 0xD786B4C
    Push(c, c.edx);  // 00604B4C push edx
    W32(c.esp + 0x40u, 0x9u);  // 00604B4D mov dword ptr [esp+0x40], 0x09
    CallAt(c, R32(0x9221C4u), 0x00604B5B);  // 00604B55 call [0x009221C4]
    Push(c, c.eax);  // 00604B5B push eax
    CallAt(c, R32(0x9225A0u), 0x00604B62);  // 00604B5C call [0x009225A0]
    c.esp = c.esp + 0x18u;  // 00604B62 add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 00604B65 lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.esi);  // 00604B69 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604B72);  // 00604B6D call 0x0011D640
    c.eax = R32(0x921F04u);  // 00604B72 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00604B79 jz 0x00604B80
        c.ecx = c.eax + 0x4u;  // 00604B7B lea ecx, [eax+0x04]
        goto loc_00604B82;  // 00604B7E jmp 0x00604B82
    }
    c.ecx = 0u;  // 00604B80 xor ecx, ecx
loc_00604B82:
    c.eax = 0x47D18FCEu;  // 00604B82 mov eax, 0x47D18FCE
    Push(c, c.eax);  // 00604B87 push eax
    Push(c, c.ecx);  // 00604B88 push ecx
    c.ecx = R32(c.ecx);  // 00604B89 mov ecx, [ecx]
    c.eax = c.esp;  // 00604B8B mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00604B8D mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 00604B91 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00604B98);  // 00604B93 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00604B98 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00604B9B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00604BA0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00604BA9);  // 00604BA4 call 0x0011EB50
    c.ebx = 0xAu;  // 00604BA9 mov ebx, 0x0A
    Push(c, 0x80E020u);  // 00604BAE push 0x80E020
    c.ecx = c.esp + 0x18u;  // 00604BB3 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 00604BB7 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x00604BC0);  // 00604BBB call 0x0011EB50
    Push(c, c.ebp);  // 00604BC0 push ebp
    Push(c, c.ebp);  // 00604BC1 push ebp
    c.edx = c.esp + 0x18u;  // 00604BC2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00604BC6 push edx
    c.eax = c.esp + 0x20u;  // 00604BC7 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00604BCB push eax
    W8(c.esp + 0x3Cu, uint8_t(0xBu));  // 00604BCC mov byte ptr [esp+0x3C], 0x0B
    CallAt(c, R32(0x9221CCu), 0x00604BD7);  // 00604BD1 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00604BD7 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, c.eax);  // 00604BDC mov [esp+0x38], eax
    if (ua == ub) {  // 00604BE0 jnz 0x00604BE6
        W32(c.esp + 0x38u, c.ebp);  // 00604BE2 mov [esp+0x38], ebp
    }
    c.ecx = c.esp + 0x38u;  // 00604BE6 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00604BEA push ecx
    Push(c, c.edi);  // 00604BEB push edi
    CallAt(c, R32(0x922688u), 0x00604BF2);  // 00604BEC call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00604BF2 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00604BF5 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00604BF9 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00604C02);  // 00604BFD call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00604C02 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 00604C06 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604C0F);  // 00604C0A call 0x0011D640
    c.eax = R32(0x921F04u);  // 00604C0F mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00604C16 jz 0x00604C1D
        c.ecx = c.eax + 0x4u;  // 00604C18 lea ecx, [eax+0x04]
        goto loc_00604C1F;  // 00604C1B jmp 0x00604C1F
    }
    c.ecx = 0u;  // 00604C1D xor ecx, ecx
loc_00604C1F:
    c.edx = R32(c.ecx);  // 00604C1F mov edx, [ecx]
    c.eax = 0x47D18FCFu;  // 00604C21 mov eax, 0x47D18FCF
    Push(c, c.eax);  // 00604C26 push eax
    Push(c, c.ecx);  // 00604C27 push ecx
    c.eax = c.esp;  // 00604C28 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00604C2A mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 00604C2E mov [eax], edx
    CallAt(c, 0x0011E570, 0x00604C35);  // 00604C30 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00604C35 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00604C38 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00604C3D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00604C46);  // 00604C41 call 0x0011EB50
    c.ebx = 0xCu;  // 00604C46 mov ebx, 0x0C
    Push(c, 0x80E00Cu);  // 00604C4B push 0x80E00C
    c.ecx = c.esp + 0x18u;  // 00604C50 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 00604C54 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x00604C5D);  // 00604C58 call 0x0011EB50
    W8(c.esp + 0x2Cu, uint8_t(0xDu));  // 00604C5D mov byte ptr [esp+0x2C], 0x0D
    goto loc_0060502A;  // 00604C62 jmp 0x0060502A
loc_00604C67:
    if (c.eax != 0x2u) goto loc_00605070;  // 00604C6A jnz 0x00605070
    Push(c, 0x82DDA8u);  // 00604C70 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00604C75 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00604C7E);  // 00604C79 call 0x0011EB50
    c.ebx = 0xEu;  // 00604C7E mov ebx, 0x0E
    Push(c, 0x80DFF8u);  // 00604C83 push 0x80DFF8
    c.ecx = c.esp + 0x18u;  // 00604C88 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 00604C8C mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x00604C95);  // 00604C90 call 0x0011EB50
    c.ebp = 0u;  // 00604C95 xor ebp, ebp
    Push(c, c.ebp);  // 00604C97 push ebp
    Push(c, c.ebp);  // 00604C98 push ebp
    c.eax = c.esp + 0x18u;  // 00604C99 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00604C9D push eax
    c.ecx = c.esp + 0x20u;  // 00604C9E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00604CA2 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0xFu));  // 00604CA3 mov byte ptr [esp+0x3C], 0x0F
    CallAt(c, R32(0x9221CCu), 0x00604CAE);  // 00604CA8 call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00604CAE or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00604CB1 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, c.eax);  // 00604CB6 mov [esp+0x38], eax
    if (ua == ub) {  // 00604CBA jnz 0x00604CC0
        W32(c.esp + 0x38u, c.ebp);  // 00604CBC mov [esp+0x38], ebp
    }
    c.edx = c.esp + 0x38u;  // 00604CC0 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00604CC4 push edx
    Push(c, c.edi);  // 00604CC5 push edi
    CallAt(c, R32(0x922688u), 0x00604CCC);  // 00604CC6 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00604CCC add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00604CCF lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00604CD3 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00604CDC);  // 00604CD7 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00604CDC lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 00604CE0 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604CE9);  // 00604CE4 call 0x0011D640
    Push(c, 0x83AD18u);  // 00604CE9 push 0x83AD18
    Push(c, c.ecx);  // 00604CEE push ecx
    c.eax = c.esp;  // 00604CEF mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00604CF1 mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 00604CF5 mov [eax], edi
    CallAt(c, 0x0011E750, 0x00604CFC);  // 00604CF7 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00604CFC add esp, 0x08
    Push(c, 0x80DFE8u);  // 00604CFF push 0x80DFE8
    c.ecx = c.esp + 0x3Cu;  // 00604D04 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00604D0D);  // 00604D08 call 0x0011EB50
    Push(c, c.ebp);  // 00604D0D push ebp
    Push(c, c.ebp);  // 00604D0E push ebp
    Push(c, c.ebp);  // 00604D0F push ebp
    c.eax = c.esp + 0x44u;  // 00604D10 lea eax, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 00604D14 push 0xD786B4C
    Push(c, c.eax);  // 00604D19 push eax
    W32(c.esp + 0x40u, 0x10u);  // 00604D1A mov dword ptr [esp+0x40], 0x10
    CallAt(c, R32(0x9221C4u), 0x00604D28);  // 00604D22 call [0x009221C4]
    Push(c, c.eax);  // 00604D28 push eax
    Push(c, c.edi);  // 00604D29 push edi
    CallAt(c, R32(0x92272Cu), 0x00604D30);  // 00604D2A call [0x0092272C]
    c.esp = c.esp + 0x1Cu;  // 00604D30 add esp, 0x1C
    c.ecx = c.esp + 0x38u;  // 00604D33 lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.esi);  // 00604D37 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604D40);  // 00604D3B call 0x0011D640
    c.eax = R32(0x921F04u);  // 00604D40 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00604D47 jz 0x00604D4E
        c.ecx = c.eax + 0x4u;  // 00604D49 lea ecx, [eax+0x04]
        goto loc_00604D50;  // 00604D4C jmp 0x00604D50
    }
    c.ecx = 0u;  // 00604D4E xor ecx, ecx
loc_00604D50:
    c.eax = 0x47D18FD5u;  // 00604D50 mov eax, 0x47D18FD5
    Push(c, c.eax);  // 00604D55 push eax
    Push(c, c.ecx);  // 00604D56 push ecx
    c.ecx = R32(c.ecx);  // 00604D57 mov ecx, [ecx]
    c.eax = c.esp;  // 00604D59 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00604D5B mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 00604D5F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00604D66);  // 00604D61 call 0x0011E570
    Push(c, c.edi);  // 00604D66 push edi
    CallAt(c, R32(0x922730u), 0x00604D6D);  // 00604D67 call [0x00922730]
    c.esp = c.esp + 0xCu;  // 00604D6D add esp, 0x0C
    Push(c, 0x82DDA8u);  // 00604D70 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00604D75 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00604D7E);  // 00604D79 call 0x0011EB50
    c.ebx = 0x11u;  // 00604D7E mov ebx, 0x11
    Push(c, 0x80DFD4u);  // 00604D83 push 0x80DFD4
    c.ecx = c.esp + 0x18u;  // 00604D88 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 00604D8C mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x00604D95);  // 00604D90 call 0x0011EB50
    Push(c, c.ebp);  // 00604D95 push ebp
    Push(c, c.ebp);  // 00604D96 push ebp
    c.edx = c.esp + 0x18u;  // 00604D97 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00604D9B push edx
    c.eax = c.esp + 0x20u;  // 00604D9C lea eax, [esp+0x20]
    Push(c, c.eax);  // 00604DA0 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x12u));  // 00604DA1 mov byte ptr [esp+0x3C], 0x12
    CallAt(c, R32(0x9221CCu), 0x00604DAC);  // 00604DA6 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00604DAC add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, c.eax);  // 00604DB1 mov [esp+0x38], eax
    if (ua == ub) {  // 00604DB5 jnz 0x00604DBB
        W32(c.esp + 0x38u, c.ebp);  // 00604DB7 mov [esp+0x38], ebp
    }
    c.ecx = c.esp + 0x38u;  // 00604DBB lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00604DBF push ecx
    Push(c, c.edi);  // 00604DC0 push edi
    CallAt(c, R32(0x922688u), 0x00604DC7);  // 00604DC1 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00604DC7 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00604DCA lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00604DCE mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00604DD7);  // 00604DD2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00604DD7 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 00604DDB mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604DE4);  // 00604DDF call 0x0011D640
    Push(c, 0x80DFE8u);  // 00604DE4 push 0x80DFE8
    c.ecx = c.esp + 0x3Cu;  // 00604DE9 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00604DF2);  // 00604DED call 0x0011EB50
    Push(c, c.ebp);  // 00604DF2 push ebp
    Push(c, c.ebp);  // 00604DF3 push ebp
    Push(c, c.ebp);  // 00604DF4 push ebp
    c.edx = c.esp + 0x44u;  // 00604DF5 lea edx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 00604DF9 push 0xD786B4C
    Push(c, c.edx);  // 00604DFE push edx
    W32(c.esp + 0x40u, 0x13u);  // 00604DFF mov dword ptr [esp+0x40], 0x13
    CallAt(c, R32(0x9221C4u), 0x00604E0D);  // 00604E07 call [0x009221C4]
    Push(c, c.eax);  // 00604E0D push eax
    CallAt(c, R32(0x922568u), 0x00604E14);  // 00604E0E call [0x00922568]
    c.esp = c.esp + 0x18u;  // 00604E14 add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 00604E17 lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.esi);  // 00604E1B mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604E24);  // 00604E1F call 0x0011D640
    Push(c, 0x80DFC0u);  // 00604E24 push 0x80DFC0
    c.ecx = c.esp + 0x3Cu;  // 00604E29 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00604E32);  // 00604E2D call 0x0011EB50
    Push(c, c.ebp);  // 00604E32 push ebp
    Push(c, c.ebp);  // 00604E33 push ebp
    Push(c, c.ebp);  // 00604E34 push ebp
    c.eax = c.esp + 0x44u;  // 00604E35 lea eax, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 00604E39 push 0xD786B4C
    Push(c, c.eax);  // 00604E3E push eax
    W32(c.esp + 0x40u, 0x14u);  // 00604E3F mov dword ptr [esp+0x40], 0x14
    CallAt(c, R32(0x9221C4u), 0x00604E4D);  // 00604E47 call [0x009221C4]
    Push(c, c.eax);  // 00604E4D push eax
    CallAt(c, R32(0x922568u), 0x00604E54);  // 00604E4E call [0x00922568]
    c.esp = c.esp + 0x18u;  // 00604E54 add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 00604E57 lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.esi);  // 00604E5B mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604E64);  // 00604E5F call 0x0011D640
    Push(c, 0x80DFE8u);  // 00604E64 push 0x80DFE8
    c.ecx = c.esp + 0x3Cu;  // 00604E69 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00604E72);  // 00604E6D call 0x0011EB50
    Push(c, c.ebp);  // 00604E72 push ebp
    Push(c, c.ebp);  // 00604E73 push ebp
    Push(c, c.ebp);  // 00604E74 push ebp
    c.ecx = c.esp + 0x44u;  // 00604E75 lea ecx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 00604E79 push 0xD786B4C
    Push(c, c.ecx);  // 00604E7E push ecx
    W32(c.esp + 0x40u, 0x15u);  // 00604E7F mov dword ptr [esp+0x40], 0x15
    CallAt(c, R32(0x9221C4u), 0x00604E8D);  // 00604E87 call [0x009221C4]
    Push(c, c.eax);  // 00604E8D push eax
    CallAt(c, R32(0x922588u), 0x00604E94);  // 00604E8E call [0x00922588]
    c.ecx = R32(0x921F18u);  // 00604E94 mov ecx, [0x00921F18]
    c.esp = c.esp + 0x18u;  // 00604E9A add esp, 0x18
    ua = c.eax; ub = c.ecx;
    c.ecx = c.esp + 0x38u;  // 00604E9F lea ecx, [esp+0x38]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 00604EA3 setz bl
    W32(c.esp + 0x2Cu, c.esi);  // 00604EA6 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604EAF);  // 00604EAA call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00604EB1 jz 0x00604EFA
        Push(c, 0x80DFE8u);  // 00604EB3 push 0x80DFE8
        c.ecx = c.esp + 0x3Cu;  // 00604EB8 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x00604EC1);  // 00604EBC call 0x0011EB50
        Push(c, c.ebp);  // 00604EC1 push ebp
        Push(c, c.ebp);  // 00604EC2 push ebp
        Push(c, c.ebp);  // 00604EC3 push ebp
        c.edx = c.esp + 0x44u;  // 00604EC4 lea edx, [esp+0x44]
        Push(c, 0xD786B4Cu);  // 00604EC8 push 0xD786B4C
        Push(c, c.edx);  // 00604ECD push edx
        W32(c.esp + 0x40u, 0x16u);  // 00604ECE mov dword ptr [esp+0x40], 0x16
        CallAt(c, R32(0x9221C4u), 0x00604EDC);  // 00604ED6 call [0x009221C4]
        c.ecx = R32(0x921F18u);  // 00604EDC mov ecx, [0x00921F18]
        Push(c, c.ecx);  // 00604EE2 push ecx
        Push(c, c.eax);  // 00604EE3 push eax
        CallAt(c, R32(0x92252Cu), 0x00604EEA);  // 00604EE4 call [0x0092252C]
        c.esp = c.esp + 0x1Cu;  // 00604EEA add esp, 0x1C
        c.ecx = c.esp + 0x38u;  // 00604EED lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 00604EF1 mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x00604EFA);  // 00604EF5 call 0x0011D640
    }
    Push(c, 0x80DFE8u);  // 00604EFA push 0x80DFE8
    c.ecx = c.esp + 0x3Cu;  // 00604EFF lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00604F08);  // 00604F03 call 0x0011EB50
    Push(c, c.ebp);  // 00604F08 push ebp
    Push(c, c.ebp);  // 00604F09 push ebp
    Push(c, c.ebp);  // 00604F0A push ebp
    c.edx = c.esp + 0x44u;  // 00604F0B lea edx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 00604F0F push 0xD786B4C
    Push(c, c.edx);  // 00604F14 push edx
    W32(c.esp + 0x40u, 0x17u);  // 00604F15 mov dword ptr [esp+0x40], 0x17
    CallAt(c, R32(0x9221C4u), 0x00604F23);  // 00604F1D call [0x009221C4]
    Push(c, c.eax);  // 00604F23 push eax
    CallAt(c, R32(0x9225A0u), 0x00604F2A);  // 00604F24 call [0x009225A0]
    c.esp = c.esp + 0x18u;  // 00604F2A add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 00604F2D lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.esi);  // 00604F31 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604F3A);  // 00604F35 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00604F3A mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00604F41 jz 0x00604F48
        c.ecx = c.eax + 0x4u;  // 00604F43 lea ecx, [eax+0x04]
        goto loc_00604F4A;  // 00604F46 jmp 0x00604F4A
    }
    c.ecx = 0u;  // 00604F48 xor ecx, ecx
loc_00604F4A:
    c.eax = 0x47D18FD6u;  // 00604F4A mov eax, 0x47D18FD6
    Push(c, c.eax);  // 00604F4F push eax
    Push(c, c.ecx);  // 00604F50 push ecx
    c.ecx = R32(c.ecx);  // 00604F51 mov ecx, [ecx]
    c.eax = c.esp;  // 00604F53 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00604F55 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 00604F59 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00604F60);  // 00604F5B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00604F60 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00604F63 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00604F68 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00604F71);  // 00604F6C call 0x0011EB50
    c.ebx = 0x18u;  // 00604F71 mov ebx, 0x18
    Push(c, 0x80DFACu);  // 00604F76 push 0x80DFAC
    c.ecx = c.esp + 0x18u;  // 00604F7B lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 00604F7F mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x00604F88);  // 00604F83 call 0x0011EB50
    Push(c, c.ebp);  // 00604F88 push ebp
    Push(c, c.ebp);  // 00604F89 push ebp
    c.edx = c.esp + 0x18u;  // 00604F8A lea edx, [esp+0x18]
    Push(c, c.edx);  // 00604F8E push edx
    c.eax = c.esp + 0x20u;  // 00604F8F lea eax, [esp+0x20]
    Push(c, c.eax);  // 00604F93 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x19u));  // 00604F94 mov byte ptr [esp+0x3C], 0x19
    CallAt(c, R32(0x9221CCu), 0x00604F9F);  // 00604F99 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00604F9F add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, c.eax);  // 00604FA4 mov [esp+0x38], eax
    if (ua == ub) {  // 00604FA8 jnz 0x00604FAE
        W32(c.esp + 0x38u, c.ebp);  // 00604FAA mov [esp+0x38], ebp
    }
    c.ecx = c.esp + 0x38u;  // 00604FAE lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00604FB2 push ecx
    Push(c, c.edi);  // 00604FB3 push edi
    CallAt(c, R32(0x922688u), 0x00604FBA);  // 00604FB4 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00604FBA add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00604FBD lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00604FC1 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00604FCA);  // 00604FC5 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00604FCA lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 00604FCE mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00604FD7);  // 00604FD2 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00604FD7 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00604FDE jz 0x00604FE5
        c.ecx = c.eax + 0x4u;  // 00604FE0 lea ecx, [eax+0x04]
        goto loc_00604FE7;  // 00604FE3 jmp 0x00604FE7
    }
    c.ecx = 0u;  // 00604FE5 xor ecx, ecx
loc_00604FE7:
    c.edx = R32(c.ecx);  // 00604FE7 mov edx, [ecx]
    c.eax = 0x47D18FD7u;  // 00604FE9 mov eax, 0x47D18FD7
    Push(c, c.eax);  // 00604FEE push eax
    Push(c, c.ecx);  // 00604FEF push ecx
    c.eax = c.esp;  // 00604FF0 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00604FF2 mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 00604FF6 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00604FFD);  // 00604FF8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00604FFD add esp, 0x08
    Push(c, 0x82DDA8u);  // 00605000 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00605005 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060500E);  // 00605009 call 0x0011EB50
    c.ebx = 0x1Au;  // 0060500E mov ebx, 0x1A
    Push(c, 0x80DF98u);  // 00605013 push 0x80DF98
    c.ecx = c.esp + 0x18u;  // 00605018 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 0060501C mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x00605025);  // 00605020 call 0x0011EB50
    W8(c.esp + 0x2Cu, uint8_t(0x1Bu));  // 00605025 mov byte ptr [esp+0x2C], 0x1B
loc_0060502A:
    Push(c, c.ebp);  // 0060502A push ebp
    c.eax = c.esp + 0x14u;  // 0060502B lea eax, [esp+0x14]
    Push(c, c.ebp);  // 0060502F push ebp
    c.ecx = c.esp + 0x1Cu;  // 00605030 lea ecx, [esp+0x1C]
    Push(c, c.eax);  // 00605034 push eax
    Push(c, c.ecx);  // 00605035 push ecx
    CallAt(c, R32(0x9221CCu), 0x0060503C);  // 00605036 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0060503C add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, c.eax);  // 00605041 mov [esp+0x38], eax
    if (ua == ub) {  // 00605045 jnz 0x0060504B
        W32(c.esp + 0x38u, c.ebp);  // 00605047 mov [esp+0x38], ebp
    }
    c.edx = c.esp + 0x38u;  // 0060504B lea edx, [esp+0x38]
    Push(c, c.edx);  // 0060504F push edx
    Push(c, c.edi);  // 00605050 push edi
    CallAt(c, R32(0x922688u), 0x00605057);  // 00605051 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00605057 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0060505A lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0060505E mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00605067);  // 00605062 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00605067 lea ecx, [esp+0x10]
    goto loc_00605474;  // 0060506B jmp 0x00605474
loc_00605070:
    if (c.eax != 0x3u) goto loc_0060547D;  // 00605073 jnz 0x0060547D
    Push(c, 0x82DDA8u);  // 00605079 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0060507E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00605087);  // 00605082 call 0x0011EB50
    c.ebx = 0x1Cu;  // 00605087 mov ebx, 0x1C
    Push(c, 0x80DF84u);  // 0060508C push 0x80DF84
    c.ecx = c.esp + 0x18u;  // 00605091 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 00605095 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0060509E);  // 00605099 call 0x0011EB50
    c.ebp = 0u;  // 0060509E xor ebp, ebp
    Push(c, c.ebp);  // 006050A0 push ebp
    Push(c, c.ebp);  // 006050A1 push ebp
    c.eax = c.esp + 0x18u;  // 006050A2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006050A6 push eax
    c.ecx = c.esp + 0x20u;  // 006050A7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006050AB push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1Du));  // 006050AC mov byte ptr [esp+0x3C], 0x1D
    CallAt(c, R32(0x9221CCu), 0x006050B7);  // 006050B1 call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006050B7 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006050BA add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, c.eax);  // 006050BF mov [esp+0x38], eax
    if (ua == ub) {  // 006050C3 jnz 0x006050C9
        W32(c.esp + 0x38u, c.ebp);  // 006050C5 mov [esp+0x38], ebp
    }
    c.edx = c.esp + 0x38u;  // 006050C9 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006050CD push edx
    Push(c, c.edi);  // 006050CE push edi
    CallAt(c, R32(0x922688u), 0x006050D5);  // 006050CF call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006050D5 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006050D8 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006050DC mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006050E5);  // 006050E0 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006050E5 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 006050E9 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006050F2);  // 006050ED call 0x0011D640
    Push(c, 0x83AD18u);  // 006050F2 push 0x83AD18
    Push(c, c.ecx);  // 006050F7 push ecx
    c.eax = c.esp;  // 006050F8 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006050FA mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 006050FE mov [eax], edi
    CallAt(c, 0x0011E750, 0x00605105);  // 00605100 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00605105 add esp, 0x08
    Push(c, 0x80DF74u);  // 00605108 push 0x80DF74
    c.ecx = c.esp + 0x3Cu;  // 0060510D lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00605116);  // 00605111 call 0x0011EB50
    Push(c, c.ebp);  // 00605116 push ebp
    Push(c, c.ebp);  // 00605117 push ebp
    Push(c, c.ebp);  // 00605118 push ebp
    c.eax = c.esp + 0x44u;  // 00605119 lea eax, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 0060511D push 0xD786B4C
    Push(c, c.eax);  // 00605122 push eax
    W32(c.esp + 0x40u, 0x1Eu);  // 00605123 mov dword ptr [esp+0x40], 0x1E
    CallAt(c, R32(0x9221C4u), 0x00605131);  // 0060512B call [0x009221C4]
    Push(c, c.eax);  // 00605131 push eax
    Push(c, c.edi);  // 00605132 push edi
    CallAt(c, R32(0x92272Cu), 0x00605139);  // 00605133 call [0x0092272C]
    c.esp = c.esp + 0x1Cu;  // 00605139 add esp, 0x1C
    c.ecx = c.esp + 0x38u;  // 0060513C lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.esi);  // 00605140 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00605149);  // 00605144 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00605149 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00605150 jz 0x00605157
        c.ecx = c.eax + 0x4u;  // 00605152 lea ecx, [eax+0x04]
        goto loc_00605159;  // 00605155 jmp 0x00605159
    }
    c.ecx = 0u;  // 00605157 xor ecx, ecx
loc_00605159:
    c.eax = 0x47D18FDDu;  // 00605159 mov eax, 0x47D18FDD
    Push(c, c.eax);  // 0060515E push eax
    Push(c, c.ecx);  // 0060515F push ecx
    c.ecx = R32(c.ecx);  // 00605160 mov ecx, [ecx]
    c.eax = c.esp;  // 00605162 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00605164 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 00605168 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0060516F);  // 0060516A call 0x0011E570
    Push(c, c.edi);  // 0060516F push edi
    CallAt(c, R32(0x922730u), 0x00605176);  // 00605170 call [0x00922730]
    c.esp = c.esp + 0xCu;  // 00605176 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 00605179 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0060517E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00605187);  // 00605182 call 0x0011EB50
    c.ebx = 0x1Fu;  // 00605187 mov ebx, 0x1F
    Push(c, 0x80DF60u);  // 0060518C push 0x80DF60
    c.ecx = c.esp + 0x18u;  // 00605191 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 00605195 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0060519E);  // 00605199 call 0x0011EB50
    Push(c, c.ebp);  // 0060519E push ebp
    Push(c, c.ebp);  // 0060519F push ebp
    c.edx = c.esp + 0x18u;  // 006051A0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006051A4 push edx
    c.eax = c.esp + 0x20u;  // 006051A5 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006051A9 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x20u));  // 006051AA mov byte ptr [esp+0x3C], 0x20
    CallAt(c, R32(0x9221CCu), 0x006051B5);  // 006051AF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006051B5 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, c.eax);  // 006051BA mov [esp+0x38], eax
    if (ua == ub) {  // 006051BE jnz 0x006051C4
        W32(c.esp + 0x38u, c.ebp);  // 006051C0 mov [esp+0x38], ebp
    }
    c.ecx = c.esp + 0x38u;  // 006051C4 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006051C8 push ecx
    Push(c, c.edi);  // 006051C9 push edi
    CallAt(c, R32(0x922688u), 0x006051D0);  // 006051CA call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006051D0 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006051D3 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006051D7 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006051E0);  // 006051DB call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006051E0 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 006051E4 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006051ED);  // 006051E8 call 0x0011D640
    Push(c, 0x80DF74u);  // 006051ED push 0x80DF74
    c.ecx = c.esp + 0x3Cu;  // 006051F2 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x006051FB);  // 006051F6 call 0x0011EB50
    Push(c, c.ebp);  // 006051FB push ebp
    Push(c, c.ebp);  // 006051FC push ebp
    Push(c, c.ebp);  // 006051FD push ebp
    c.edx = c.esp + 0x44u;  // 006051FE lea edx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 00605202 push 0xD786B4C
    Push(c, c.edx);  // 00605207 push edx
    W32(c.esp + 0x40u, 0x21u);  // 00605208 mov dword ptr [esp+0x40], 0x21
    CallAt(c, R32(0x9221C4u), 0x00605216);  // 00605210 call [0x009221C4]
    Push(c, c.eax);  // 00605216 push eax
    CallAt(c, R32(0x922568u), 0x0060521D);  // 00605217 call [0x00922568]
    c.esp = c.esp + 0x18u;  // 0060521D add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 00605220 lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.esi);  // 00605224 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0060522D);  // 00605228 call 0x0011D640
    Push(c, 0x80DF4Cu);  // 0060522D push 0x80DF4C
    c.ecx = c.esp + 0x3Cu;  // 00605232 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0060523B);  // 00605236 call 0x0011EB50
    Push(c, c.ebp);  // 0060523B push ebp
    Push(c, c.ebp);  // 0060523C push ebp
    Push(c, c.ebp);  // 0060523D push ebp
    c.eax = c.esp + 0x44u;  // 0060523E lea eax, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 00605242 push 0xD786B4C
    Push(c, c.eax);  // 00605247 push eax
    W32(c.esp + 0x40u, 0x22u);  // 00605248 mov dword ptr [esp+0x40], 0x22
    CallAt(c, R32(0x9221C4u), 0x00605256);  // 00605250 call [0x009221C4]
    Push(c, c.eax);  // 00605256 push eax
    CallAt(c, R32(0x922568u), 0x0060525D);  // 00605257 call [0x00922568]
    c.esp = c.esp + 0x18u;  // 0060525D add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 00605260 lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.esi);  // 00605264 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0060526D);  // 00605268 call 0x0011D640
    Push(c, 0x80DF74u);  // 0060526D push 0x80DF74
    c.ecx = c.esp + 0x3Cu;  // 00605272 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0060527B);  // 00605276 call 0x0011EB50
    Push(c, c.ebp);  // 0060527B push ebp
    Push(c, c.ebp);  // 0060527C push ebp
    Push(c, c.ebp);  // 0060527D push ebp
    c.ecx = c.esp + 0x44u;  // 0060527E lea ecx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 00605282 push 0xD786B4C
    Push(c, c.ecx);  // 00605287 push ecx
    W32(c.esp + 0x40u, 0x23u);  // 00605288 mov dword ptr [esp+0x40], 0x23
    CallAt(c, R32(0x9221C4u), 0x00605296);  // 00605290 call [0x009221C4]
    Push(c, c.eax);  // 00605296 push eax
    CallAt(c, R32(0x922588u), 0x0060529D);  // 00605297 call [0x00922588]
    c.ecx = R32(0x921F18u);  // 0060529D mov ecx, [0x00921F18]
    c.esp = c.esp + 0x18u;  // 006052A3 add esp, 0x18
    ua = c.eax; ub = c.ecx;
    c.ecx = c.esp + 0x38u;  // 006052A8 lea ecx, [esp+0x38]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 006052AC setz bl
    W32(c.esp + 0x2Cu, c.esi);  // 006052AF mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006052B8);  // 006052B3 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006052BA jz 0x00605303
        Push(c, 0x80DF74u);  // 006052BC push 0x80DF74
        c.ecx = c.esp + 0x3Cu;  // 006052C1 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x006052CA);  // 006052C5 call 0x0011EB50
        Push(c, c.ebp);  // 006052CA push ebp
        Push(c, c.ebp);  // 006052CB push ebp
        Push(c, c.ebp);  // 006052CC push ebp
        c.edx = c.esp + 0x44u;  // 006052CD lea edx, [esp+0x44]
        Push(c, 0xD786B4Cu);  // 006052D1 push 0xD786B4C
        Push(c, c.edx);  // 006052D6 push edx
        W32(c.esp + 0x40u, 0x24u);  // 006052D7 mov dword ptr [esp+0x40], 0x24
        CallAt(c, R32(0x9221C4u), 0x006052E5);  // 006052DF call [0x009221C4]
        c.ecx = R32(0x921F18u);  // 006052E5 mov ecx, [0x00921F18]
        Push(c, c.ecx);  // 006052EB push ecx
        Push(c, c.eax);  // 006052EC push eax
        CallAt(c, R32(0x92252Cu), 0x006052F3);  // 006052ED call [0x0092252C]
        c.esp = c.esp + 0x1Cu;  // 006052F3 add esp, 0x1C
        c.ecx = c.esp + 0x38u;  // 006052F6 lea ecx, [esp+0x38]
        W32(c.esp + 0x2Cu, c.esi);  // 006052FA mov [esp+0x2C], esi
        CallAt(c, 0x0011D640, 0x00605303);  // 006052FE call 0x0011D640
    }
    Push(c, 0x80DF74u);  // 00605303 push 0x80DF74
    c.ecx = c.esp + 0x3Cu;  // 00605308 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00605311);  // 0060530C call 0x0011EB50
    Push(c, c.ebp);  // 00605311 push ebp
    Push(c, c.ebp);  // 00605312 push ebp
    Push(c, c.ebp);  // 00605313 push ebp
    c.edx = c.esp + 0x44u;  // 00605314 lea edx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 00605318 push 0xD786B4C
    Push(c, c.edx);  // 0060531D push edx
    W32(c.esp + 0x40u, 0x25u);  // 0060531E mov dword ptr [esp+0x40], 0x25
    CallAt(c, R32(0x9221C4u), 0x0060532C);  // 00605326 call [0x009221C4]
    Push(c, c.eax);  // 0060532C push eax
    CallAt(c, R32(0x9225A0u), 0x00605333);  // 0060532D call [0x009225A0]
    c.esp = c.esp + 0x18u;  // 00605333 add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 00605336 lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.esi);  // 0060533A mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00605343);  // 0060533E call 0x0011D640
    c.eax = R32(0x921F04u);  // 00605343 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0060534A jz 0x00605351
        c.ecx = c.eax + 0x4u;  // 0060534C lea ecx, [eax+0x04]
        goto loc_00605353;  // 0060534F jmp 0x00605353
    }
    c.ecx = 0u;  // 00605351 xor ecx, ecx
loc_00605353:
    c.eax = 0x47D18FDEu;  // 00605353 mov eax, 0x47D18FDE
    Push(c, c.eax);  // 00605358 push eax
    Push(c, c.ecx);  // 00605359 push ecx
    c.ecx = R32(c.ecx);  // 0060535A mov ecx, [ecx]
    c.eax = c.esp;  // 0060535C mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0060535E mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 00605362 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00605369);  // 00605364 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00605369 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0060536C push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00605371 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060537A);  // 00605375 call 0x0011EB50
    c.ebx = 0x26u;  // 0060537A mov ebx, 0x26
    Push(c, 0x80DF38u);  // 0060537F push 0x80DF38
    c.ecx = c.esp + 0x18u;  // 00605384 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 00605388 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x00605391);  // 0060538C call 0x0011EB50
    Push(c, c.ebp);  // 00605391 push ebp
    Push(c, c.ebp);  // 00605392 push ebp
    c.edx = c.esp + 0x18u;  // 00605393 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00605397 push edx
    c.eax = c.esp + 0x20u;  // 00605398 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0060539C push eax
    W8(c.esp + 0x3Cu, uint8_t(0x27u));  // 0060539D mov byte ptr [esp+0x3C], 0x27
    CallAt(c, R32(0x9221CCu), 0x006053A8);  // 006053A2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006053A8 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, c.eax);  // 006053AD mov [esp+0x38], eax
    if (ua == ub) {  // 006053B1 jnz 0x006053B7
        W32(c.esp + 0x38u, c.ebp);  // 006053B3 mov [esp+0x38], ebp
    }
    c.ecx = c.esp + 0x38u;  // 006053B7 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006053BB push ecx
    Push(c, c.edi);  // 006053BC push edi
    CallAt(c, R32(0x922688u), 0x006053C3);  // 006053BD call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006053C3 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006053C6 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006053CA mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006053D3);  // 006053CE call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006053D3 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 006053D7 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006053E0);  // 006053DB call 0x0011D640
    c.eax = R32(0x921F04u);  // 006053E0 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 006053E7 jz 0x006053EE
        c.ecx = c.eax + 0x4u;  // 006053E9 lea ecx, [eax+0x04]
        goto loc_006053F0;  // 006053EC jmp 0x006053F0
    }
    c.ecx = 0u;  // 006053EE xor ecx, ecx
loc_006053F0:
    c.edx = R32(c.ecx);  // 006053F0 mov edx, [ecx]
    c.eax = 0x47D18FDFu;  // 006053F2 mov eax, 0x47D18FDF
    Push(c, c.eax);  // 006053F7 push eax
    Push(c, c.ecx);  // 006053F8 push ecx
    c.eax = c.esp;  // 006053F9 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006053FB mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 006053FF mov [eax], edx
    CallAt(c, 0x0011E570, 0x00605406);  // 00605401 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00605406 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00605409 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0060540E lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00605417);  // 00605412 call 0x0011EB50
    c.ebx = 0x28u;  // 00605417 mov ebx, 0x28
    Push(c, 0x80DF24u);  // 0060541C push 0x80DF24
    c.ecx = c.esp + 0x20u;  // 00605421 lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.ebx);  // 00605425 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0060542E);  // 00605429 call 0x0011EB50
    Push(c, c.ebp);  // 0060542E push ebp
    Push(c, c.ebp);  // 0060542F push ebp
    c.eax = c.esp + 0x28u;  // 00605430 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00605434 push eax
    c.ecx = c.esp + 0x28u;  // 00605435 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00605439 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x29u));  // 0060543A mov byte ptr [esp+0x3C], 0x29
    CallAt(c, R32(0x9221CCu), 0x00605445);  // 0060543F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00605445 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0060544A mov [esp+0x18], eax
    if (ua == ub) {  // 0060544E jnz 0x00605454
        W32(c.esp + 0x18u, c.ebp);  // 00605450 mov [esp+0x18], ebp
    }
    c.edx = c.esp + 0x18u;  // 00605454 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00605458 push edx
    Push(c, c.edi);  // 00605459 push edi
    CallAt(c, R32(0x922688u), 0x00605460);  // 0060545A call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00605460 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00605463 lea ecx, [esp+0x1C]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00605467 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00605470);  // 0060546B call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00605470 lea ecx, [esp+0x20]
loc_00605474:
    W32(c.esp + 0x2Cu, c.esi);  // 00605474 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0060547D);  // 00605478 call 0x0011D640
loc_0060547D:
    c.ecx = R32(c.esp + 0x24u);  // 0060547D mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00605481 pop edi
    c.esi = Pop(c);  // 00605482 pop esi
    c.ebp = Pop(c);  // 00605483 pop ebp
    W32(c.fs_base, c.ecx);  // 00605484 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0060548B pop ebx
    c.esp = c.esp + 0x20u;  // 0060548C add esp, 0x20
    return Ret(c);  // 0060548F ret
}

// BroLvl_pianlupo_GetNode_SetGoalPosFromNode_targetname (00605D20): calls the script interface's GScr_GetNode ("targetname", "ev6_naval_goal1"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("ev6_navmed_move2", "trigger"), ScrWait_NotifyName, the script interface's GScr_GetNode ("targetname", "ev6_naval_goal2"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("ev6_navmed_move3", "trigger"), ScrWait_NotifyName, the script interface's GScr_GetNode ("targetname", "ev6_naval_goal3"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("naval guy move up 4"), the script interface's GScr_GetNode ("targetname", "ev6_naval_goal4"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("naval guy move up 5"), the script interface's GScr_GetNode ("targetname", "ev6_naval_goal5"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("ev6_nav_move6", "trigger"), ScrWait_NotifyName, the script interface's GScr_GetNode ("targetname", "ev6_naval_goal6"), the script interface's GScr_SetGoalPosFromNode, Scr_HashName ("player past 6b"), the script interface's Scr_QueueNotify, ScrWait_NotifyName ("naval guy move up 7"), the script interface's GScr_GetNode ("targetname", "ev6_naval_goal7"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("naval guy move up 8"), the script interface's GScr_GetNode ("targetname", "ev6_naval_goal8"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("ev6_nav_move9", "trigger"), ScrWait_NotifyName, the script interface's GScr_GetNode ("targetname", "ev6_naval_goal9"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_PlaySoundWithNotify ("PIA_E07L09_HAW_KeepMoving"), ScrWait_NotifyName ("naval guy move up 9b"), the script interface's GScr_GetNode ("targetname", "ev8_naval_goal9b"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("naval guy move up 10"), the script interface's GScr_GetNode ("targetname", "ev8_naval_goal10"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("naval guy move up 11"), the script interface's GScr_GetNode ("targetname", "ev8_naval_goal11"), the script interface's GScr_SetGoalPosFromNode (notify hash 0xFFFFFFFF); sets to 1 the byte +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_GetNode_SetGoalPosFromNode_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00605D20 push 0xFFFFFFFF
    Push(c, 0x3533FAu);  // 00605D22 push 0x3533FA
    c.eax = R32(c.fs_base);  // 00605D27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00605D2D push eax
    W32(c.fs_base, c.esp);  // 00605D2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00605D35 sub esp, 0x18
    Push(c, c.ebx);  // 00605D38 push ebx
    Push(c, c.ebp);  // 00605D39 push ebp
    Push(c, c.esi);  // 00605D3A push esi
    Push(c, c.edi);  // 00605D3B push edi
    Push(c, 0x82DDA8u);  // 00605D3C push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00605D41 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00605D4A);  // 00605D45 call 0x0011EB50
    c.ebp = 0u;  // 00605D4A xor ebp, ebp
    Push(c, 0x80E2B4u);  // 00605D4C push 0x80E2B4
    c.ecx = c.esp + 0x18u;  // 00605D51 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebp);  // 00605D55 mov [esp+0x34], ebp
    CallAt(c, 0x0011EB50, 0x00605D5E);  // 00605D59 call 0x0011EB50
    Push(c, c.ebp);  // 00605D5E push ebp
    Push(c, c.ebp);  // 00605D5F push ebp
    c.eax = c.esp + 0x20u;  // 00605D60 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00605D64 push eax
    c.ecx = c.esp + 0x20u;  // 00605D65 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00605D69 push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00605D6A mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221CCu), 0x00605D75);  // 00605D6F call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00605D75 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00605D78 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 00605D7D mov [esp+0x10], eax
    if (ua == ub) {  // 00605D81 jnz 0x00605D87
        W32(c.esp + 0x10u, c.ebp);  // 00605D83 mov [esp+0x10], ebp
    }
    c.edx = R32(0x921F04u);  // 00605D87 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00605D8D mov eax, [edx+0x95C]
    c.ecx = c.esp + 0x10u;  // 00605D93 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00605D97 push ecx
    Push(c, c.eax);  // 00605D98 push eax
    CallAt(c, R32(0x922688u), 0x00605D9F);  // 00605D99 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00605D9F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00605DA2 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00605DA6 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x00605DB0);  // 00605DAB call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00605DB0 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.esi);  // 00605DB4 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00605DBD);  // 00605DB8 call 0x0011D640
    Push(c, 0x80E2A0u);  // 00605DBD push 0x80E2A0
    c.ecx = c.esp + 0x1Cu;  // 00605DC2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00605DCB);  // 00605DC6 call 0x0011EB50
    Push(c, 0x83AA58u);  // 00605DCB push 0x83AA58
    Push(c, c.ecx);  // 00605DD0 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00605DD1 mov [esp+0x1C], esp
    c.edi = c.esp;  // 00605DD5 mov edi, esp
    Push(c, c.ebp);  // 00605DD7 push ebp
    Push(c, c.ebp);  // 00605DD8 push ebp
    Push(c, c.ebp);  // 00605DD9 push ebp
    c.edx = c.esp + 0x2Cu;  // 00605DDA lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 00605DDE push 0xD786B4C
    Push(c, c.edx);  // 00605DE3 push edx
    W32(c.esp + 0x4Cu, 0x2u);  // 00605DE4 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221C4u), 0x00605DF2);  // 00605DEC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00605DF2 add esp, 0x14
    W32(c.edi, c.eax);  // 00605DF5 mov [edi], eax
    CallAt(c, 0x0011E750, 0x00605DFC);  // 00605DF7 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00605DFC add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00605DFF lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.esi);  // 00605E03 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00605E0C);  // 00605E07 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00605E0C push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00605E11 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00605E1A);  // 00605E15 call 0x0011EB50
    c.ebx = 0x3u;  // 00605E1A mov ebx, 0x03
    Push(c, 0x80E290u);  // 00605E1F push 0x80E290
    c.ecx = c.esp + 0x18u;  // 00605E24 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00605E28 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00605E31);  // 00605E2C call 0x0011EB50
    Push(c, c.ebp);  // 00605E31 push ebp
    Push(c, c.ebp);  // 00605E32 push ebp
    c.eax = c.esp + 0x18u;  // 00605E33 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00605E37 push eax
    c.ecx = c.esp + 0x20u;  // 00605E38 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00605E3C push ecx
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 00605E3D mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221CCu), 0x00605E48);  // 00605E42 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00605E48 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00605E4D mov [esp+0x18], eax
    if (ua == ub) {  // 00605E51 jnz 0x00605E57
        W32(c.esp + 0x18u, c.ebp);  // 00605E53 mov [esp+0x18], ebp
    }
    c.edx = R32(0x921F04u);  // 00605E57 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00605E5D mov eax, [edx+0x95C]
    c.ecx = c.esp + 0x18u;  // 00605E63 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00605E67 push ecx
    Push(c, c.eax);  // 00605E68 push eax
    CallAt(c, R32(0x922688u), 0x00605E6F);  // 00605E69 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00605E6F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00605E72 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00605E76 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00605E7F);  // 00605E7A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00605E7F lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 00605E83 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00605E8C);  // 00605E87 call 0x0011D640
    Push(c, 0x80E27Cu);  // 00605E8C push 0x80E27C
    c.ecx = c.esp + 0x1Cu;  // 00605E91 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00605E9A);  // 00605E95 call 0x0011EB50
    Push(c, 0x83AA58u);  // 00605E9A push 0x83AA58
    Push(c, c.ecx);  // 00605E9F push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00605EA0 mov [esp+0x1C], esp
    c.edi = c.esp;  // 00605EA4 mov edi, esp
    Push(c, c.ebp);  // 00605EA6 push ebp
    Push(c, c.ebp);  // 00605EA7 push ebp
    Push(c, c.ebp);  // 00605EA8 push ebp
    c.edx = c.esp + 0x2Cu;  // 00605EA9 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 00605EAD push 0xD786B4C
    Push(c, c.edx);  // 00605EB2 push edx
    W32(c.esp + 0x4Cu, 0x5u);  // 00605EB3 mov dword ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x9221C4u), 0x00605EC1);  // 00605EBB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00605EC1 add esp, 0x14
    W32(c.edi, c.eax);  // 00605EC4 mov [edi], eax
    CallAt(c, 0x0011E750, 0x00605ECB);  // 00605EC6 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00605ECB add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00605ECE lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.esi);  // 00605ED2 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00605EDB);  // 00605ED6 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00605EDB push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00605EE0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00605EE9);  // 00605EE4 call 0x0011EB50
    c.ebx = 0x6u;  // 00605EE9 mov ebx, 0x06
    Push(c, 0x80E26Cu);  // 00605EEE push 0x80E26C
    c.ecx = c.esp + 0x18u;  // 00605EF3 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00605EF7 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00605F00);  // 00605EFB call 0x0011EB50
    Push(c, c.ebp);  // 00605F00 push ebp
    Push(c, c.ebp);  // 00605F01 push ebp
    c.eax = c.esp + 0x18u;  // 00605F02 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00605F06 push eax
    c.ecx = c.esp + 0x20u;  // 00605F07 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00605F0B push ecx
    W8(c.esp + 0x40u, uint8_t(0x7u));  // 00605F0C mov byte ptr [esp+0x40], 0x07
    CallAt(c, R32(0x9221CCu), 0x00605F17);  // 00605F11 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00605F17 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00605F1C mov [esp+0x18], eax
    if (ua == ub) {  // 00605F20 jnz 0x00605F26
        W32(c.esp + 0x18u, c.ebp);  // 00605F22 mov [esp+0x18], ebp
    }
    c.edx = R32(0x921F04u);  // 00605F26 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00605F2C mov eax, [edx+0x95C]
    c.ecx = c.esp + 0x18u;  // 00605F32 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00605F36 push ecx
    Push(c, c.eax);  // 00605F37 push eax
    CallAt(c, R32(0x922688u), 0x00605F3E);  // 00605F38 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00605F3E add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00605F41 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00605F45 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00605F4E);  // 00605F49 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00605F4E lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 00605F52 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00605F5B);  // 00605F56 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 00605F5B mov ecx, [0x00921F04]
    if (c.ecx != c.ebp) {  // 00605F63 jz 0x00605F6A
        c.ecx = c.ecx + 0x4u;  // 00605F65 add ecx, 0x04
        goto loc_00605F6C;  // 00605F68 jmp 0x00605F6C
    }
    c.ecx = 0u;  // 00605F6A xor ecx, ecx
loc_00605F6C:
    c.edx = R32(c.ecx);  // 00605F6C mov edx, [ecx]
    Push(c, 0x80E258u);  // 00605F6E push 0x80E258
    Push(c, c.ecx);  // 00605F73 push ecx
    c.eax = c.esp;  // 00605F74 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00605F76 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00605F7A mov [eax], edx
    CallAt(c, 0x0011E750, 0x00605F81);  // 00605F7C call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00605F81 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00605F84 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00605F89 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00605F92);  // 00605F8D call 0x0011EB50
    c.ebx = 0x8u;  // 00605F92 mov ebx, 0x08
    Push(c, 0x80E248u);  // 00605F97 push 0x80E248
    c.ecx = c.esp + 0x18u;  // 00605F9C lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00605FA0 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00605FA9);  // 00605FA4 call 0x0011EB50
    Push(c, c.ebp);  // 00605FA9 push ebp
    Push(c, c.ebp);  // 00605FAA push ebp
    c.eax = c.esp + 0x18u;  // 00605FAB lea eax, [esp+0x18]
    Push(c, c.eax);  // 00605FAF push eax
    c.ecx = c.esp + 0x20u;  // 00605FB0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00605FB4 push ecx
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 00605FB5 mov byte ptr [esp+0x40], 0x09
    CallAt(c, R32(0x9221CCu), 0x00605FC0);  // 00605FBA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00605FC0 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00605FC5 mov [esp+0x18], eax
    if (ua == ub) {  // 00605FC9 jnz 0x00605FCF
        W32(c.esp + 0x18u, c.ebp);  // 00605FCB mov [esp+0x18], ebp
    }
    c.edx = R32(0x921F04u);  // 00605FCF mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00605FD5 mov eax, [edx+0x95C]
    c.ecx = c.esp + 0x18u;  // 00605FDB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00605FDF push ecx
    Push(c, c.eax);  // 00605FE0 push eax
    CallAt(c, R32(0x922688u), 0x00605FE7);  // 00605FE1 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00605FE7 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00605FEA lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00605FEE mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00605FF7);  // 00605FF2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00605FF7 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 00605FFB mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00606004);  // 00605FFF call 0x0011D640
    c.ecx = R32(0x921F04u);  // 00606004 mov ecx, [0x00921F04]
    if (c.ecx != c.ebp) {  // 0060600C jz 0x00606013
        c.ecx = c.ecx + 0x4u;  // 0060600E add ecx, 0x04
        goto loc_00606015;  // 00606011 jmp 0x00606015
    }
    c.ecx = 0u;  // 00606013 xor ecx, ecx
loc_00606015:
    c.edx = R32(c.ecx);  // 00606015 mov edx, [ecx]
    Push(c, 0x80E234u);  // 00606017 push 0x80E234
    Push(c, c.ecx);  // 0060601C push ecx
    c.eax = c.esp;  // 0060601D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0060601F mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00606023 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0060602A);  // 00606025 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060602A add esp, 0x08
    Push(c, 0x82DDA8u);  // 0060602D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00606032 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060603B);  // 00606036 call 0x0011EB50
    c.ebx = 0xAu;  // 0060603B mov ebx, 0x0A
    Push(c, 0x80E224u);  // 00606040 push 0x80E224
    c.ecx = c.esp + 0x18u;  // 00606045 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00606049 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00606052);  // 0060604D call 0x0011EB50
    Push(c, c.ebp);  // 00606052 push ebp
    Push(c, c.ebp);  // 00606053 push ebp
    c.eax = c.esp + 0x18u;  // 00606054 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00606058 push eax
    c.ecx = c.esp + 0x20u;  // 00606059 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0060605D push ecx
    W8(c.esp + 0x40u, uint8_t(0xBu));  // 0060605E mov byte ptr [esp+0x40], 0x0B
    CallAt(c, R32(0x9221CCu), 0x00606069);  // 00606063 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00606069 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0060606E mov [esp+0x18], eax
    if (ua == ub) {  // 00606072 jnz 0x00606078
        W32(c.esp + 0x18u, c.ebp);  // 00606074 mov [esp+0x18], ebp
    }
    c.edx = R32(0x921F04u);  // 00606078 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 0060607E mov eax, [edx+0x95C]
    c.ecx = c.esp + 0x18u;  // 00606084 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00606088 push ecx
    Push(c, c.eax);  // 00606089 push eax
    CallAt(c, R32(0x922688u), 0x00606090);  // 0060608A call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00606090 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00606093 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00606097 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x006060A0);  // 0060609B call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006060A0 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 006060A4 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x006060AD);  // 006060A8 call 0x0011D640
    Push(c, 0x80E214u);  // 006060AD push 0x80E214
    c.ecx = c.esp + 0x1Cu;  // 006060B2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006060BB);  // 006060B6 call 0x0011EB50
    Push(c, 0x83AA58u);  // 006060BB push 0x83AA58
    Push(c, c.ecx);  // 006060C0 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 006060C1 mov [esp+0x1C], esp
    c.edi = c.esp;  // 006060C5 mov edi, esp
    Push(c, c.ebp);  // 006060C7 push ebp
    Push(c, c.ebp);  // 006060C8 push ebp
    Push(c, c.ebp);  // 006060C9 push ebp
    c.edx = c.esp + 0x2Cu;  // 006060CA lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 006060CE push 0xD786B4C
    Push(c, c.edx);  // 006060D3 push edx
    W32(c.esp + 0x4Cu, 0xCu);  // 006060D4 mov dword ptr [esp+0x4C], 0x0C
    CallAt(c, R32(0x9221C4u), 0x006060E2);  // 006060DC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006060E2 add esp, 0x14
    W32(c.edi, c.eax);  // 006060E5 mov [edi], eax
    CallAt(c, 0x0011E750, 0x006060EC);  // 006060E7 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006060EC add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006060EF lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.esi);  // 006060F3 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x006060FC);  // 006060F7 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006060FC push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00606101 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060610A);  // 00606105 call 0x0011EB50
    c.ebx = 0xDu;  // 0060610A mov ebx, 0x0D
    Push(c, 0x80E204u);  // 0060610F push 0x80E204
    c.ecx = c.esp + 0x18u;  // 00606114 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00606118 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00606121);  // 0060611C call 0x0011EB50
    Push(c, c.ebp);  // 00606121 push ebp
    Push(c, c.ebp);  // 00606122 push ebp
    c.eax = c.esp + 0x18u;  // 00606123 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00606127 push eax
    c.ecx = c.esp + 0x20u;  // 00606128 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0060612C push ecx
    W8(c.esp + 0x40u, uint8_t(0xEu));  // 0060612D mov byte ptr [esp+0x40], 0x0E
    CallAt(c, R32(0x9221CCu), 0x00606138);  // 00606132 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00606138 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0060613D mov [esp+0x18], eax
    if (ua == ub) {  // 00606141 jnz 0x00606147
        W32(c.esp + 0x18u, c.ebp);  // 00606143 mov [esp+0x18], ebp
    }
    c.edx = R32(0x921F04u);  // 00606147 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 0060614D mov eax, [edx+0x95C]
    c.ecx = c.esp + 0x18u;  // 00606153 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00606157 push ecx
    Push(c, c.eax);  // 00606158 push eax
    CallAt(c, R32(0x922688u), 0x0060615F);  // 00606159 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0060615F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00606162 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00606166 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0060616F);  // 0060616A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0060616F lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 00606173 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0060617C);  // 00606177 call 0x0011D640
    c.edi = R32(0x921F04u);  // 0060617C mov edi, [0x00921F04]
    if (c.edi != c.ebp) {  // 00606184 jz 0x0060618B
        c.edi = c.edi + 0x4u;  // 00606186 add edi, 0x04
        goto loc_0060618D;  // 00606189 jmp 0x0060618D
    }
    c.edi = 0u;  // 0060618B xor edi, edi
loc_0060618D:
    c.edx = c.esp + 0x18u;  // 0060618D lea edx, [esp+0x18]
    Push(c, 0x80E1F4u);  // 00606191 push 0x80E1F4
    Push(c, c.edx);  // 00606196 push edx
    CallAt(c, 0x0011D890, 0x0060619C);  // 00606197 call 0x0011D890
    c.eax = R32(c.eax);  // 0060619C mov eax, [eax]
    c.ecx = R32(c.edi);  // 0060619E mov ecx, [edi]
    Push(c, c.eax);  // 006061A0 push eax
    Push(c, c.ecx);  // 006061A1 push ecx
    CallAt(c, R32(0x9221A4u), 0x006061A8);  // 006061A2 call [0x009221A4]
    c.ecx = R32(0x921F04u);  // 006061A8 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 006061AE add esp, 0x10
    if (c.ecx != c.ebp) {  // 006061B3 jz 0x006061BA
        c.ecx = c.ecx + 0x4u;  // 006061B5 add ecx, 0x04
        goto loc_006061BC;  // 006061B8 jmp 0x006061BC
    }
    c.ecx = 0u;  // 006061BA xor ecx, ecx
loc_006061BC:
    Push(c, 0x80E1E0u);  // 006061BC push 0x80E1E0
    Push(c, c.ecx);  // 006061C1 push ecx
    c.ecx = R32(c.ecx);  // 006061C2 mov ecx, [ecx]
    c.eax = c.esp;  // 006061C4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006061C6 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006061CA mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006061D1);  // 006061CC call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006061D1 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006061D4 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006061D9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006061E2);  // 006061DD call 0x0011EB50
    c.ebx = 0xFu;  // 006061E2 mov ebx, 0x0F
    Push(c, 0x80E1D0u);  // 006061E7 push 0x80E1D0
    c.ecx = c.esp + 0x18u;  // 006061EC lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 006061F0 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x006061F9);  // 006061F4 call 0x0011EB50
    Push(c, c.ebp);  // 006061F9 push ebp
    Push(c, c.ebp);  // 006061FA push ebp
    c.edx = c.esp + 0x18u;  // 006061FB lea edx, [esp+0x18]
    Push(c, c.edx);  // 006061FF push edx
    c.eax = c.esp + 0x20u;  // 00606200 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00606204 push eax
    W8(c.esp + 0x40u, uint8_t(0x10u));  // 00606205 mov byte ptr [esp+0x40], 0x10
    CallAt(c, R32(0x9221CCu), 0x00606210);  // 0060620A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00606210 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00606215 mov [esp+0x18], eax
    if (ua == ub) {  // 00606219 jnz 0x0060621F
        W32(c.esp + 0x18u, c.ebp);  // 0060621B mov [esp+0x18], ebp
    }
    c.ecx = R32(0x921F04u);  // 0060621F mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x95Cu);  // 00606225 mov eax, [ecx+0x95C]
    c.edx = c.esp + 0x18u;  // 0060622B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0060622F push edx
    Push(c, c.eax);  // 00606230 push eax
    CallAt(c, R32(0x922688u), 0x00606237);  // 00606231 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00606237 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0060623A lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0060623E mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00606247);  // 00606242 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00606247 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 0060624B mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00606254);  // 0060624F call 0x0011D640
    c.ecx = R32(0x921F04u);  // 00606254 mov ecx, [0x00921F04]
    if (c.ecx != c.ebp) {  // 0060625C jz 0x00606263
        c.ecx = c.ecx + 0x4u;  // 0060625E add ecx, 0x04
        goto loc_00606265;  // 00606261 jmp 0x00606265
    }
    c.ecx = 0u;  // 00606263 xor ecx, ecx
loc_00606265:
    Push(c, 0x80E1BCu);  // 00606265 push 0x80E1BC
    Push(c, c.ecx);  // 0060626A push ecx
    c.ecx = R32(c.ecx);  // 0060626B mov ecx, [ecx]
    c.eax = c.esp;  // 0060626D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0060626F mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00606273 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0060627A);  // 00606275 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060627A add esp, 0x08
    Push(c, 0x82DDA8u);  // 0060627D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00606282 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060628B);  // 00606286 call 0x0011EB50
    c.ebx = 0x11u;  // 0060628B mov ebx, 0x11
    Push(c, 0x80E1ACu);  // 00606290 push 0x80E1AC
    c.ecx = c.esp + 0x18u;  // 00606295 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00606299 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x006062A2);  // 0060629D call 0x0011EB50
    Push(c, c.ebp);  // 006062A2 push ebp
    Push(c, c.ebp);  // 006062A3 push ebp
    c.edx = c.esp + 0x18u;  // 006062A4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006062A8 push edx
    c.eax = c.esp + 0x20u;  // 006062A9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006062AD push eax
    W8(c.esp + 0x40u, uint8_t(0x12u));  // 006062AE mov byte ptr [esp+0x40], 0x12
    CallAt(c, R32(0x9221CCu), 0x006062B9);  // 006062B3 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006062B9 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 006062BE mov [esp+0x18], eax
    if (ua == ub) {  // 006062C2 jnz 0x006062C8
        W32(c.esp + 0x18u, c.ebp);  // 006062C4 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x921F04u);  // 006062C8 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x95Cu);  // 006062CE mov eax, [ecx+0x95C]
    c.edx = c.esp + 0x18u;  // 006062D4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006062D8 push edx
    Push(c, c.eax);  // 006062D9 push eax
    CallAt(c, R32(0x922688u), 0x006062E0);  // 006062DA call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006062E0 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006062E3 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 006062E7 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x006062F0);  // 006062EB call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006062F0 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 006062F4 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x006062FD);  // 006062F8 call 0x0011D640
    Push(c, 0x80E19Cu);  // 006062FD push 0x80E19C
    c.ecx = c.esp + 0x1Cu;  // 00606302 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0060630B);  // 00606306 call 0x0011EB50
    Push(c, 0x83AA58u);  // 0060630B push 0x83AA58
    Push(c, c.ecx);  // 00606310 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00606311 mov [esp+0x1C], esp
    c.edi = c.esp;  // 00606315 mov edi, esp
    Push(c, c.ebp);  // 00606317 push ebp
    Push(c, c.ebp);  // 00606318 push ebp
    Push(c, c.ebp);  // 00606319 push ebp
    c.eax = c.esp + 0x2Cu;  // 0060631A lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0060631E push 0xD786B4C
    Push(c, c.eax);  // 00606323 push eax
    W32(c.esp + 0x4Cu, 0x13u);  // 00606324 mov dword ptr [esp+0x4C], 0x13
    CallAt(c, R32(0x9221C4u), 0x00606332);  // 0060632C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00606332 add esp, 0x14
    W32(c.edi, c.eax);  // 00606335 mov [edi], eax
    CallAt(c, 0x0011E750, 0x0060633C);  // 00606337 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060633C add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0060633F lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.esi);  // 00606343 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0060634C);  // 00606347 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0060634C push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00606351 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060635A);  // 00606355 call 0x0011EB50
    c.ebx = 0x14u;  // 0060635A mov ebx, 0x14
    Push(c, 0x80E18Cu);  // 0060635F push 0x80E18C
    c.ecx = c.esp + 0x18u;  // 00606364 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00606368 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00606371);  // 0060636C call 0x0011EB50
    Push(c, c.ebp);  // 00606371 push ebp
    Push(c, c.ebp);  // 00606372 push ebp
    c.ecx = c.esp + 0x18u;  // 00606373 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00606377 push ecx
    c.edx = c.esp + 0x20u;  // 00606378 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0060637C push edx
    W8(c.esp + 0x40u, uint8_t(0x15u));  // 0060637D mov byte ptr [esp+0x40], 0x15
    CallAt(c, R32(0x9221CCu), 0x00606388);  // 00606382 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00606388 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0060638D mov [esp+0x18], eax
    if (ua == ub) {  // 00606391 jnz 0x00606397
        W32(c.esp + 0x18u, c.ebp);  // 00606393 mov [esp+0x18], ebp
    }
    c.eax = R32(0x921F04u);  // 00606397 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x95Cu);  // 0060639C mov eax, [eax+0x95C]
    c.ecx = c.esp + 0x18u;  // 006063A2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006063A6 push ecx
    Push(c, c.eax);  // 006063A7 push eax
    CallAt(c, R32(0x922688u), 0x006063AE);  // 006063A8 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006063AE add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006063B1 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 006063B5 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x006063BE);  // 006063B9 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006063BE lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 006063C2 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x006063CB);  // 006063C6 call 0x0011D640
    Push(c, 0x80E170u);  // 006063CB push 0x80E170
    c.ecx = c.esp + 0x1Cu;  // 006063D0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006063D9);  // 006063D4 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006063D9 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 006063DF mov eax, [edx+0x880]
    Push(c, c.ebp);  // 006063E5 push ebp
    Push(c, c.ebp);  // 006063E6 push ebp
    c.ecx = c.esp + 0x20u;  // 006063E7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006063EB push ecx
    Push(c, c.eax);  // 006063EC push eax
    W32(c.esp + 0x40u, 0x16u);  // 006063ED mov dword ptr [esp+0x40], 0x16
    CallAt(c, R32(0x92220Cu), 0x006063FB);  // 006063F5 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006063FB add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006063FE lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.esi);  // 00606402 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0060640B);  // 00606406 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0060640B mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00606412 jz 0x00606419
        c.ecx = c.eax + 0x4u;  // 00606414 lea ecx, [eax+0x04]
        goto loc_0060641B;  // 00606417 jmp 0x0060641B
    }
    c.ecx = 0u;  // 00606419 xor ecx, ecx
loc_0060641B:
    c.edx = R32(c.ecx);  // 0060641B mov edx, [ecx]
    Push(c, 0x80E158u);  // 0060641D push 0x80E158
    Push(c, c.ecx);  // 00606422 push ecx
    c.eax = c.esp;  // 00606423 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00606425 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00606429 mov [eax], edx
    CallAt(c, 0x0011E750, 0x00606430);  // 0060642B call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00606430 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00606433 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00606438 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00606441);  // 0060643C call 0x0011EB50
    c.ebx = 0x17u;  // 00606441 mov ebx, 0x17
    Push(c, 0x80E144u);  // 00606446 push 0x80E144
    c.ecx = c.esp + 0x18u;  // 0060644B lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0060644F mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00606458);  // 00606453 call 0x0011EB50
    Push(c, c.ebp);  // 00606458 push ebp
    Push(c, c.ebp);  // 00606459 push ebp
    c.eax = c.esp + 0x18u;  // 0060645A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0060645E push eax
    c.ecx = c.esp + 0x20u;  // 0060645F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00606463 push ecx
    W8(c.esp + 0x40u, uint8_t(0x18u));  // 00606464 mov byte ptr [esp+0x40], 0x18
    CallAt(c, R32(0x9221CCu), 0x0060646F);  // 00606469 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0060646F add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00606474 mov [esp+0x18], eax
    if (ua == ub) {  // 00606478 jnz 0x0060647E
        W32(c.esp + 0x18u, c.ebp);  // 0060647A mov [esp+0x18], ebp
    }
    c.edx = R32(0x921F04u);  // 0060647E mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00606484 mov eax, [edx+0x95C]
    c.ecx = c.esp + 0x18u;  // 0060648A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0060648E push ecx
    Push(c, c.eax);  // 0060648F push eax
    CallAt(c, R32(0x922688u), 0x00606496);  // 00606490 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00606496 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00606499 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0060649D mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x006064A6);  // 006064A1 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006064A6 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 006064AA mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x006064B3);  // 006064AE call 0x0011D640
    c.ecx = R32(0x921F04u);  // 006064B3 mov ecx, [0x00921F04]
    if (c.ecx != c.ebp) {  // 006064BB jz 0x006064C2
        c.ecx = c.ecx + 0x4u;  // 006064BD add ecx, 0x04
        goto loc_006064C4;  // 006064C0 jmp 0x006064C4
    }
    c.ecx = 0u;  // 006064C2 xor ecx, ecx
loc_006064C4:
    c.edx = R32(c.ecx);  // 006064C4 mov edx, [ecx]
    Push(c, 0x80E12Cu);  // 006064C6 push 0x80E12C
    Push(c, c.ecx);  // 006064CB push ecx
    c.eax = c.esp;  // 006064CC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006064CE mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 006064D2 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006064D9);  // 006064D4 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006064D9 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006064DC push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006064E1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006064EA);  // 006064E5 call 0x0011EB50
    c.ebx = 0x19u;  // 006064EA mov ebx, 0x19
    Push(c, 0x80E118u);  // 006064EF push 0x80E118
    c.ecx = c.esp + 0x18u;  // 006064F4 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 006064F8 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00606501);  // 006064FC call 0x0011EB50
    Push(c, c.ebp);  // 00606501 push ebp
    Push(c, c.ebp);  // 00606502 push ebp
    c.eax = c.esp + 0x18u;  // 00606503 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00606507 push eax
    c.ecx = c.esp + 0x20u;  // 00606508 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0060650C push ecx
    W8(c.esp + 0x40u, uint8_t(0x1Au));  // 0060650D mov byte ptr [esp+0x40], 0x1A
    CallAt(c, R32(0x9221CCu), 0x00606518);  // 00606512 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00606518 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0060651D mov [esp+0x18], eax
    if (ua == ub) {  // 00606521 jnz 0x00606527
        W32(c.esp + 0x18u, c.ebp);  // 00606523 mov [esp+0x18], ebp
    }
    c.edx = R32(0x921F04u);  // 00606527 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 0060652D mov eax, [edx+0x95C]
    c.ecx = c.esp + 0x18u;  // 00606533 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00606537 push ecx
    Push(c, c.eax);  // 00606538 push eax
    CallAt(c, R32(0x922688u), 0x0060653F);  // 00606539 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0060653F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00606542 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00606546 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0060654F);  // 0060654A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0060654F lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 00606553 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0060655C);  // 00606557 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 0060655C mov ecx, [0x00921F04]
    if (c.ecx != c.ebp) {  // 00606564 jz 0x0060656B
        c.ecx = c.ecx + 0x4u;  // 00606566 add ecx, 0x04
        goto loc_0060656D;  // 00606569 jmp 0x0060656D
    }
    c.ecx = 0u;  // 0060656B xor ecx, ecx
loc_0060656D:
    c.edx = R32(c.ecx);  // 0060656D mov edx, [ecx]
    Push(c, 0x80E100u);  // 0060656F push 0x80E100
    Push(c, c.ecx);  // 00606574 push ecx
    c.eax = c.esp;  // 00606575 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00606577 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0060657B mov [eax], edx
    CallAt(c, 0x0011E750, 0x00606582);  // 0060657D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00606582 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00606585 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 0060658A lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00606593);  // 0060658E call 0x0011EB50
    c.ebx = 0x1Bu;  // 00606593 mov ebx, 0x1B
    Push(c, 0x80E0ECu);  // 00606598 push 0x80E0EC
    c.ecx = c.esp + 0x24u;  // 0060659D lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.ebx);  // 006065A1 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x006065AA);  // 006065A5 call 0x0011EB50
    Push(c, c.ebp);  // 006065AA push ebp
    Push(c, c.ebp);  // 006065AB push ebp
    c.eax = c.esp + 0x2Cu;  // 006065AC lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006065B0 push eax
    c.ecx = c.esp + 0x2Cu;  // 006065B1 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006065B5 push ecx
    W8(c.esp + 0x40u, uint8_t(0x1Cu));  // 006065B6 mov byte ptr [esp+0x40], 0x1C
    CallAt(c, R32(0x9221CCu), 0x006065C1);  // 006065BB call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006065C1 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x1Cu, c.eax);  // 006065C6 mov [esp+0x1C], eax
    if (ua == ub) {  // 006065CA jnz 0x006065D0
        W32(c.esp + 0x1Cu, c.ebp);  // 006065CC mov [esp+0x1C], ebp
    }
    c.edx = R32(0x921F04u);  // 006065D0 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 006065D6 mov eax, [edx+0x95C]
    c.ecx = c.esp + 0x1Cu;  // 006065DC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006065E0 push ecx
    Push(c, c.eax);  // 006065E1 push eax
    CallAt(c, R32(0x922688u), 0x006065E8);  // 006065E2 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006065E8 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 006065EB lea ecx, [esp+0x20]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 006065EF mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x006065F8);  // 006065F3 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 006065F8 lea ecx, [esp+0x24]
    W32(c.esp + 0x30u, c.esi);  // 006065FC mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00606605);  // 00606600 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 00606605 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 00606609 pop edi
    c.esi = Pop(c);  // 0060660A pop esi
    c.ebp = Pop(c);  // 0060660B pop ebp
    W32(c.fs_base, c.ecx);  // 0060660C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00606613 pop ebx
    c.esp = c.esp + 0x24u;  // 00606614 add esp, 0x24
    return Ret(c);  // 00606617 ret
}

// BroLvl_pianlupo_ScrIface_Jump9E8_ScriptKeyTable_GetString_PanzerIV_ev8_1 (00617200): calls ScrIface_Jump9E8 ("PanzerIV_ev8_1"), ScriptKeyTable_GetString, the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddWithPosition, the script interface's Scr_SetObjectiveState ("current"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done"), ScrIface_Jump9E8 ("PanzerIV_ev8_2"), ScriptKeyTable_GetString, the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddWithPosition, the script interface's Scr_SetObjectiveState ("current"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done"), ScrIface_Jump9E8 ("PanzerIV_ev8_3"), ScriptKeyTable_GetString, ScrCall_ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddWithPosition, the script interface's Scr_SetObjectiveState ("current"), Scr_StartThread_ent_i_PROLOGUE, Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done"), ScrIface_Jump9E8 ("PanzerIV_ev8_4"), ScriptKeyTable_GetString, ScrCall_ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddWithPosition, the script interface's Scr_SetObjectiveState ("current"), Scr_StartThread_ent_i_PROLOGUE, Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done"), BroLvl_pianlupo_GetEntKey8DC89B75 ("PanzerIV_ev8_5"), ScrCall_ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddWithPosition, the script interface's Scr_SetObjectiveState ("current"), Scr_StartThread_ent_i_PROLOGUE, Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done"), BroLvl_pianlupo_GetEntKey8DC89B75 ("PanzerIV_ev8_6"), ScrCall_ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddWithPosition, the script interface's Scr_SetObjectiveState ("current"), Scr_StartThread_ent_i_PROLOGUE, Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done"), BroLvl_pianlupo_GetEntKey8DC89B75 ("PanzerIV_ev8_7"), ScrCall_ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddWithPosition, the script interface's Scr_SetObjectiveState ("current"), Scr_StartThread_ent_i_PROLOGUE, Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done"), BroLvl_pianlupo_GetEntKey8DC89B75 ("PanzerIV_ev8_8"), ScrCall_ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddWithPosition, the script interface's Scr_SetObjectiveState ("current"), Scr_StartThread_ent_i_PROLOGUE, Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done"); sets to 1 the byte +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_ScrIface_Jump9E8_ScriptKeyTable_GetString_PanzerIV_ev8_1(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00617200 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00617206 push 0xFFFFFFFF
    Push(c, 0x3545EEu);  // 00617208 push 0x3545EE
    Push(c, c.eax);  // 0061720D push eax
    W32(c.fs_base, c.esp);  // 0061720E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00617215 sub esp, 0x24
    Push(c, c.ebx);  // 00617218 push ebx
    Push(c, c.esi);  // 00617219 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 0061721A mov esi, [esp+0x3C]
    Push(c, c.edi);  // 0061721E push edi
    Push(c, 0x80F7C0u);  // 0061721F push 0x80F7C0
    Push(c, c.esi);  // 00617224 push esi
    CallAt(c, 0x0011DB20, 0x0061722A);  // 00617225 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0061722A add esp, 0x04
    if (c.eax == 0) {  // 0061722F jnz 0x00617236
        c.eax = 0x922E94u;  // 00617231 mov eax, 0x922E94
    }
    Push(c, 0x8DC89B75u);  // 00617236 push 0x8DC89B75
    c.ecx = c.eax;  // 0061723B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00617242);  // 0061723D call 0x00458DA0
    Push(c, c.eax);  // 00617242 push eax
    CallAt(c, 0x0011D7C0, 0x00617248);  // 00617243 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00617248 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00617381;  // 0061724D jz 0x00617381
    Push(c, 0x82DFEBu);  // 00617253 push 0x82DFEB
    c.ecx = c.esp + 0x10u;  // 00617258 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00617261);  // 0061725C call 0x0011EB50
    Push(c, 0x83AECCu);  // 00617261 push 0x83AECC
    c.ecx = c.esp + 0x44u;  // 00617266 lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, 0x0u);  // 0061726A mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011EB50, 0x00617277);  // 00617272 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 00617277 lea eax, [esp+0x24]
    Push(c, c.esi);  // 0061727B push esi
    Push(c, c.eax);  // 0061727C push eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0061727D mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x922B20u), 0x00617288);  // 00617282 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00617288 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0061728A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0061728D mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 00617290 mov [esp+0x20], ecx
    c.ecx = c.esp + 0x20u;  // 00617294 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00617298 push ecx
    W32(c.esp + 0x28u, c.edx);  // 00617299 mov [esp+0x28], edx
    c.edx = c.esp + 0x18u;  // 0061729D lea edx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.eax);  // 006172A1 mov [esp+0x2C], eax
    Push(c, c.edx);  // 006172A5 push edx
    c.eax = c.esp + 0x50u;  // 006172A6 lea eax, [esp+0x50]
    Push(c, c.eax);  // 006172AA push eax
    c.ebx = 0x3u;  // 006172AB mov ebx, 0x03
    Push(c, c.ebx);  // 006172B0 push ebx
    CallAt(c, R32(0x9222ACu), 0x006172B7);  // 006172B1 call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 006172B7 add esp, 0x18
    c.ecx = c.esp + 0x40u;  // 006172BA lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 006172BE mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x006172C8);  // 006172C3 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 006172C8 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 006172CB lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 006172CF mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x006172D8);  // 006172D3 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 006172D8 push 0x83AE6C
    c.ecx = c.esp + 0x44u;  // 006172DD lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006172E6);  // 006172E1 call 0x0011EB50
    c.ecx = c.esp + 0x40u;  // 006172E6 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006172EA push ecx
    Push(c, c.ebx);  // 006172EB push ebx
    W32(c.esp + 0x40u, 0x2u);  // 006172EC mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9222BCu), 0x006172FA);  // 006172F4 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006172FA add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 006172FD lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.edi);  // 00617301 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0061730A);  // 00617305 call 0x0011D640
    Push(c, 0x10u);  // 0061730A push 0x10
    CallAt(c, R32(0x922928u), 0x00617312);  // 0061730C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00617312 add esp, 0x04
    if (c.eax != 0) {  // 00617317 jz 0x0061732E
        W32(c.eax, 0x7F4A1Cu);  // 00617319 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x606D30u);  // 0061731F mov dword ptr [eax+0x04], 0x606D30
        W32(c.eax + 0x8u, c.esi);  // 00617326 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 00617329 mov [eax+0x0C], ebx
        goto loc_00617330;  // 0061732C jmp 0x00617330
    }
    c.eax = 0u;  // 0061732E xor eax, eax
loc_00617330:
    Push(c, 0x0u);  // 00617330 push 0x00
    Push(c, c.eax);  // 00617332 push eax
    Push(c, c.esi);  // 00617333 push esi
    Push(c, 0x0u);  // 00617334 push 0x00
    Push(c, 0x0u);  // 00617336 push 0x00
    Push(c, 0x0u);  // 00617338 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00617340);  // 0061733A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00617340 add esp, 0x18
    c.eax = 0x6730AE8u;  // 00617343 mov eax, 0x6730AE8
    Push(c, c.eax);  // 00617348 push eax
    Push(c, c.ecx);  // 00617349 push ecx
    c.eax = c.esp;  // 0061734A mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0061734C mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00617350 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00617357);  // 00617352 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00617357 add esp, 0x08
    Push(c, 0x83AE34u);  // 0061735A push 0x83AE34
    c.ecx = c.esp + 0x44u;  // 0061735F lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x00617368);  // 00617363 call 0x0011EB50
    c.edx = c.esp + 0x40u;  // 00617368 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0061736C push edx
    Push(c, c.ebx);  // 0061736D push ebx
    W32(c.esp + 0x40u, c.ebx);  // 0061736E mov [esp+0x40], ebx
    CallAt(c, R32(0x9222BCu), 0x00617378);  // 00617372 call [0x009222BC]
    c.ecx = c.esp + 0x48u;  // 00617378 lea ecx, [esp+0x48]
    goto loc_00617CB7;  // 0061737C jmp 0x00617CB7
loc_00617381:
    Push(c, 0x80F7B0u);  // 00617381 push 0x80F7B0
    Push(c, c.esi);  // 00617386 push esi
    CallAt(c, 0x0011DB20, 0x0061738C);  // 00617387 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0061738C add esp, 0x04
    if (c.eax == 0) {  // 00617391 jnz 0x00617398
        c.eax = 0x922E94u;  // 00617393 mov eax, 0x922E94
    }
    Push(c, 0x8DC89B75u);  // 00617398 push 0x8DC89B75
    c.ecx = c.eax;  // 0061739D mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006173A4);  // 0061739F call 0x00458DA0
    Push(c, c.eax);  // 006173A4 push eax
    CallAt(c, 0x0011D7C0, 0x006173AA);  // 006173A5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006173AA add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006174E2;  // 006173AF jz 0x006174E2
    Push(c, 0x82DFEBu);  // 006173B5 push 0x82DFEB
    c.ecx = c.esp + 0x10u;  // 006173BA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006173C3);  // 006173BE call 0x0011EB50
    c.ebx = 0x4u;  // 006173C3 mov ebx, 0x04
    Push(c, 0x83AECCu);  // 006173C8 push 0x83AECC
    c.ecx = c.esp + 0x44u;  // 006173CD lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.ebx);  // 006173D1 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x006173DA);  // 006173D5 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 006173DA lea eax, [esp+0x24]
    Push(c, c.esi);  // 006173DE push esi
    Push(c, c.eax);  // 006173DF push eax
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 006173E0 mov byte ptr [esp+0x40], 0x05
    CallAt(c, R32(0x922B20u), 0x006173EB);  // 006173E5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006173EB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006173ED mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006173F0 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 006173F3 mov [esp+0x20], ecx
    c.ecx = c.esp + 0x20u;  // 006173F7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006173FB push ecx
    W32(c.esp + 0x28u, c.edx);  // 006173FC mov [esp+0x28], edx
    c.edx = c.esp + 0x18u;  // 00617400 lea edx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.eax);  // 00617404 mov [esp+0x2C], eax
    Push(c, c.edx);  // 00617408 push edx
    c.eax = c.esp + 0x50u;  // 00617409 lea eax, [esp+0x50]
    Push(c, c.eax);  // 0061740D push eax
    Push(c, c.ebx);  // 0061740E push ebx
    CallAt(c, R32(0x9222ACu), 0x00617415);  // 0061740F call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 00617415 add esp, 0x18
    c.ecx = c.esp + 0x40u;  // 00617418 lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0061741C mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00617425);  // 00617420 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 00617425 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 00617428 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 0061742C mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00617435);  // 00617430 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 00617435 push 0x83AE6C
    c.ecx = c.esp + 0x44u;  // 0061743A lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x00617443);  // 0061743E call 0x0011EB50
    c.ecx = c.esp + 0x40u;  // 00617443 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00617447 push ecx
    Push(c, c.ebx);  // 00617448 push ebx
    W32(c.esp + 0x40u, 0x6u);  // 00617449 mov dword ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9222BCu), 0x00617457);  // 00617451 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00617457 add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 0061745A lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.edi);  // 0061745E mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00617467);  // 00617462 call 0x0011D640
    Push(c, 0x10u);  // 00617467 push 0x10
    CallAt(c, R32(0x922928u), 0x0061746F);  // 00617469 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061746F add esp, 0x04
    if (c.eax != 0) {  // 00617474 jz 0x0061748B
        W32(c.eax, 0x7F4A1Cu);  // 00617476 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x606D30u);  // 0061747C mov dword ptr [eax+0x04], 0x606D30
        W32(c.eax + 0x8u, c.esi);  // 00617483 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 00617486 mov [eax+0x0C], ebx
        goto loc_0061748D;  // 00617489 jmp 0x0061748D
    }
    c.eax = 0u;  // 0061748B xor eax, eax
loc_0061748D:
    Push(c, 0x0u);  // 0061748D push 0x00
    Push(c, c.eax);  // 0061748F push eax
    Push(c, c.esi);  // 00617490 push esi
    Push(c, 0x0u);  // 00617491 push 0x00
    Push(c, 0x0u);  // 00617493 push 0x00
    Push(c, 0x0u);  // 00617495 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061749D);  // 00617497 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0061749D add esp, 0x18
    c.eax = 0x6730AE8u;  // 006174A0 mov eax, 0x6730AE8
    Push(c, c.eax);  // 006174A5 push eax
    Push(c, c.ecx);  // 006174A6 push ecx
    c.eax = c.esp;  // 006174A7 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006174A9 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006174AD mov [eax], esi
    CallAt(c, 0x0011E570, 0x006174B4);  // 006174AF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006174B4 add esp, 0x08
    Push(c, 0x83AE34u);  // 006174B7 push 0x83AE34
    c.ecx = c.esp + 0x44u;  // 006174BC lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006174C5);  // 006174C0 call 0x0011EB50
    c.edx = c.esp + 0x40u;  // 006174C5 lea edx, [esp+0x40]
    Push(c, c.edx);  // 006174C9 push edx
    Push(c, c.ebx);  // 006174CA push ebx
    W32(c.esp + 0x40u, 0x7u);  // 006174CB mov dword ptr [esp+0x40], 0x07
    CallAt(c, R32(0x9222BCu), 0x006174D9);  // 006174D3 call [0x009222BC]
    c.ecx = c.esp + 0x48u;  // 006174D9 lea ecx, [esp+0x48]
    goto loc_00617CB7;  // 006174DD jmp 0x00617CB7
loc_006174E2:
    Push(c, 0x80F7A0u);  // 006174E2 push 0x80F7A0
    Push(c, c.esi);  // 006174E7 push esi
    CallAt(c, 0x0011DB20, 0x006174ED);  // 006174E8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006174ED add esp, 0x04
    if (c.eax == 0) {  // 006174F2 jnz 0x006174F9
        c.eax = 0x922E94u;  // 006174F4 mov eax, 0x922E94
    }
    Push(c, 0x8DC89B75u);  // 006174F9 push 0x8DC89B75
    c.ecx = c.eax;  // 006174FE mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00617505);  // 00617500 call 0x00458DA0
    Push(c, c.eax);  // 00617505 push eax
    CallAt(c, 0x0011D7C0, 0x0061750B);  // 00617506 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061750B add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00617510 jz 0x0061763A
        Push(c, 0x82DFEBu);  // 00617516 push 0x82DFEB
        c.ecx = c.esp + 0x14u;  // 0061751B lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00617524);  // 0061751F call 0x0011EB50
        c.ebx = 0x8u;  // 00617524 mov ebx, 0x08
        Push(c, 0x83AECCu);  // 00617529 push 0x83AECC
        c.ecx = c.esp + 0x10u;  // 0061752E lea ecx, [esp+0x10]
        W32(c.esp + 0x3Cu, c.ebx);  // 00617532 mov [esp+0x3C], ebx
        CallAt(c, 0x0011EB50, 0x0061753B);  // 00617536 call 0x0011EB50
        c.eax = c.esp + 0x24u;  // 0061753B lea eax, [esp+0x24]
        Push(c, c.eax);  // 0061753F push eax
        c.ecx = c.esp + 0x44u;  // 00617540 lea ecx, [esp+0x44]
        W8(c.esp + 0x3Cu, uint8_t(0x9u));  // 00617544 mov byte ptr [esp+0x3C], 0x09
        CallAt(c, 0x00119DA0, 0x0061754E);  // 00617549 call 0x00119DA0
        c.ecx = R32(c.eax);  // 0061754E mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 00617550 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 00617553 mov eax, [eax+0x08]
        W32(c.esp + 0x18u, c.ecx);  // 00617556 mov [esp+0x18], ecx
        c.ecx = c.esp + 0x18u;  // 0061755A lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0061755E push ecx
        W32(c.esp + 0x20u, c.edx);  // 0061755F mov [esp+0x20], edx
        c.edx = c.esp + 0x14u;  // 00617563 lea edx, [esp+0x14]
        W32(c.esp + 0x24u, c.eax);  // 00617567 mov [esp+0x24], eax
        Push(c, c.edx);  // 0061756B push edx
        c.eax = c.esp + 0x14u;  // 0061756C lea eax, [esp+0x14]
        Push(c, c.eax);  // 00617570 push eax
        Push(c, 0x5u);  // 00617571 push 0x05
        CallAt(c, R32(0x9222ACu), 0x00617579);  // 00617573 call [0x009222AC]
        c.esp = c.esp + 0x10u;  // 00617579 add esp, 0x10
        c.ecx = c.esp + 0xCu;  // 0061757C lea ecx, [esp+0x0C]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00617580 mov byte ptr [esp+0x38], bl
        CallAt(c, 0x0011D640, 0x00617589);  // 00617584 call 0x0011D640
        c.edi = c.edi | 0xFFFFFFFFu;  // 00617589 or edi, 0xFFFFFFFF
        c.ecx = c.esp + 0x10u;  // 0061758C lea ecx, [esp+0x10]
        W32(c.esp + 0x38u, c.edi);  // 00617590 mov [esp+0x38], edi
        CallAt(c, 0x0011D640, 0x00617599);  // 00617594 call 0x0011D640
        Push(c, 0x83AE6Cu);  // 00617599 push 0x83AE6C
        c.ecx = c.esp + 0x44u;  // 0061759E lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x006175A7);  // 006175A2 call 0x0011EB50
        c.ecx = c.esp + 0x40u;  // 006175A7 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 006175AB push ecx
        Push(c, 0x5u);  // 006175AC push 0x05
        W32(c.esp + 0x40u, 0xAu);  // 006175AE mov dword ptr [esp+0x40], 0x0A
        CallAt(c, R32(0x9222BCu), 0x006175BC);  // 006175B6 call [0x009222BC]
        c.esp = c.esp + 0x8u;  // 006175BC add esp, 0x08
        c.ecx = c.esp + 0x40u;  // 006175BF lea ecx, [esp+0x40]
        W32(c.esp + 0x38u, c.edi);  // 006175C3 mov [esp+0x38], edi
        CallAt(c, 0x0011D640, 0x006175CC);  // 006175C7 call 0x0011D640
        c.edx = c.esp + 0x40u;  // 006175CC lea edx, [esp+0x40]
        Push(c, c.edx);  // 006175D0 push edx
        Push(c, c.ecx);  // 006175D1 push ecx
        c.eax = c.esp;  // 006175D2 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 006175D4 mov [esp+0x18], esp
        Push(c, 0x606D30u);  // 006175D8 push 0x606D30
        Push(c, 0x0u);  // 006175DD push 0x00
        Push(c, 0x0u);  // 006175DF push 0x00
        Push(c, 0x0u);  // 006175E1 push 0x00
        Push(c, 0x0u);  // 006175E3 push 0x00
        W32(c.esp + 0x5Cu, 0x5u);  // 006175E5 mov dword ptr [esp+0x5C], 0x05
        W32(c.eax, c.esi);  // 006175ED mov [eax], esi
        CallAt(c, 0x0045A680, 0x006175F4);  // 006175EF call 0x0045A680
        c.esp = c.esp + 0x1Cu;  // 006175F4 add esp, 0x1C
        c.eax = 0x6730AE8u;  // 006175F7 mov eax, 0x6730AE8
        Push(c, c.eax);  // 006175FC push eax
        Push(c, c.ecx);  // 006175FD push ecx
        c.eax = c.esp;  // 006175FE mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 00617600 mov [esp+0x48], esp
        W32(c.eax, c.esi);  // 00617604 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0061760B);  // 00617606 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0061760B add esp, 0x08
        Push(c, 0x83AE34u);  // 0061760E push 0x83AE34
        c.ecx = c.esp + 0x44u;  // 00617613 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x0061761C);  // 00617617 call 0x0011EB50
        c.eax = c.esp + 0x40u;  // 0061761C lea eax, [esp+0x40]
        Push(c, c.eax);  // 00617620 push eax
        Push(c, 0x5u);  // 00617621 push 0x05
        W32(c.esp + 0x40u, 0xBu);  // 00617623 mov dword ptr [esp+0x40], 0x0B
        CallAt(c, R32(0x9222BCu), 0x00617631);  // 0061762B call [0x009222BC]
        c.ecx = c.esp + 0x48u;  // 00617631 lea ecx, [esp+0x48]
        goto loc_00617CB7;  // 00617635 jmp 0x00617CB7
    }
    Push(c, 0x80F790u);  // 0061763A push 0x80F790
    Push(c, c.esi);  // 0061763F push esi
    CallAt(c, 0x0011DB20, 0x00617645);  // 00617640 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00617645 add esp, 0x04
    if (c.eax == 0) {  // 0061764A jnz 0x00617651
        c.eax = 0x922E94u;  // 0061764C mov eax, 0x922E94
    }
    Push(c, 0x8DC89B75u);  // 00617651 push 0x8DC89B75
    c.ecx = c.eax;  // 00617656 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0061765D);  // 00617658 call 0x00458DA0
    Push(c, c.eax);  // 0061765D push eax
    CallAt(c, 0x0011D7C0, 0x00617663);  // 0061765E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00617663 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00617668 jz 0x00617792
        Push(c, 0x82DFEBu);  // 0061766E push 0x82DFEB
        c.ecx = c.esp + 0x10u;  // 00617673 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0061767C);  // 00617677 call 0x0011EB50
        c.ebx = 0xCu;  // 0061767C mov ebx, 0x0C
        Push(c, 0x83AECCu);  // 00617681 push 0x83AECC
        c.ecx = c.esp + 0x14u;  // 00617686 lea ecx, [esp+0x14]
        W32(c.esp + 0x3Cu, c.ebx);  // 0061768A mov [esp+0x3C], ebx
        CallAt(c, 0x0011EB50, 0x00617693);  // 0061768E call 0x0011EB50
        c.ecx = c.esp + 0x24u;  // 00617693 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00617697 push ecx
        c.ecx = c.esp + 0x44u;  // 00617698 lea ecx, [esp+0x44]
        W8(c.esp + 0x3Cu, uint8_t(0xDu));  // 0061769C mov byte ptr [esp+0x3C], 0x0D
        CallAt(c, 0x00119DA0, 0x006176A6);  // 006176A1 call 0x00119DA0
        c.edx = R32(c.eax);  // 006176A6 mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 006176A8 mov ecx, [eax+0x04]
        W32(c.esp + 0x18u, c.edx);  // 006176AB mov [esp+0x18], edx
        c.edx = R32(c.eax + 0x8u);  // 006176AF mov edx, [eax+0x08]
        c.eax = c.esp + 0x18u;  // 006176B2 lea eax, [esp+0x18]
        Push(c, c.eax);  // 006176B6 push eax
        W32(c.esp + 0x20u, c.ecx);  // 006176B7 mov [esp+0x20], ecx
        c.ecx = c.esp + 0x10u;  // 006176BB lea ecx, [esp+0x10]
        W32(c.esp + 0x24u, c.edx);  // 006176BF mov [esp+0x24], edx
        Push(c, c.ecx);  // 006176C3 push ecx
        c.edx = c.esp + 0x18u;  // 006176C4 lea edx, [esp+0x18]
        Push(c, c.edx);  // 006176C8 push edx
        Push(c, 0x6u);  // 006176C9 push 0x06
        CallAt(c, R32(0x9222ACu), 0x006176D1);  // 006176CB call [0x009222AC]
        c.esp = c.esp + 0x10u;  // 006176D1 add esp, 0x10
        c.ecx = c.esp + 0x10u;  // 006176D4 lea ecx, [esp+0x10]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006176D8 mov byte ptr [esp+0x38], bl
        CallAt(c, 0x0011D640, 0x006176E1);  // 006176DC call 0x0011D640
        c.edi = c.edi | 0xFFFFFFFFu;  // 006176E1 or edi, 0xFFFFFFFF
        c.ecx = c.esp + 0xCu;  // 006176E4 lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.edi);  // 006176E8 mov [esp+0x38], edi
        CallAt(c, 0x0011D640, 0x006176F1);  // 006176EC call 0x0011D640
        Push(c, 0x83AE6Cu);  // 006176F1 push 0x83AE6C
        c.ecx = c.esp + 0x44u;  // 006176F6 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x006176FF);  // 006176FA call 0x0011EB50
        c.eax = c.esp + 0x40u;  // 006176FF lea eax, [esp+0x40]
        Push(c, c.eax);  // 00617703 push eax
        Push(c, 0x6u);  // 00617704 push 0x06
        W32(c.esp + 0x40u, 0xEu);  // 00617706 mov dword ptr [esp+0x40], 0x0E
        CallAt(c, R32(0x9222BCu), 0x00617714);  // 0061770E call [0x009222BC]
        c.esp = c.esp + 0x8u;  // 00617714 add esp, 0x08
        c.ecx = c.esp + 0x40u;  // 00617717 lea ecx, [esp+0x40]
        W32(c.esp + 0x38u, c.edi);  // 0061771B mov [esp+0x38], edi
        CallAt(c, 0x0011D640, 0x00617724);  // 0061771F call 0x0011D640
        c.ecx = c.esp + 0x40u;  // 00617724 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 00617728 push ecx
        Push(c, c.ecx);  // 00617729 push ecx
        c.eax = c.esp;  // 0061772A mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0061772C mov [esp+0x18], esp
        Push(c, 0x606D30u);  // 00617730 push 0x606D30
        Push(c, 0x0u);  // 00617735 push 0x00
        Push(c, 0x0u);  // 00617737 push 0x00
        Push(c, 0x0u);  // 00617739 push 0x00
        Push(c, 0x0u);  // 0061773B push 0x00
        W32(c.esp + 0x5Cu, 0x6u);  // 0061773D mov dword ptr [esp+0x5C], 0x06
        W32(c.eax, c.esi);  // 00617745 mov [eax], esi
        CallAt(c, 0x0045A680, 0x0061774C);  // 00617747 call 0x0045A680
        c.esp = c.esp + 0x1Cu;  // 0061774C add esp, 0x1C
        c.eax = 0x6730AE8u;  // 0061774F mov eax, 0x6730AE8
        Push(c, c.eax);  // 00617754 push eax
        Push(c, c.ecx);  // 00617755 push ecx
        c.eax = c.esp;  // 00617756 mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 00617758 mov [esp+0x48], esp
        W32(c.eax, c.esi);  // 0061775C mov [eax], esi
        CallAt(c, 0x0011E570, 0x00617763);  // 0061775E call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00617763 add esp, 0x08
        Push(c, 0x83AE34u);  // 00617766 push 0x83AE34
        c.ecx = c.esp + 0x44u;  // 0061776B lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x00617774);  // 0061776F call 0x0011EB50
        c.edx = c.esp + 0x40u;  // 00617774 lea edx, [esp+0x40]
        Push(c, c.edx);  // 00617778 push edx
        Push(c, 0x6u);  // 00617779 push 0x06
        W32(c.esp + 0x40u, 0xFu);  // 0061777B mov dword ptr [esp+0x40], 0x0F
        CallAt(c, R32(0x9222BCu), 0x00617789);  // 00617783 call [0x009222BC]
        c.ecx = c.esp + 0x48u;  // 00617789 lea ecx, [esp+0x48]
        goto loc_00617CB7;  // 0061778D jmp 0x00617CB7
    }
    Push(c, 0x80F780u);  // 00617792 push 0x80F780
    Push(c, c.ecx);  // 00617797 push ecx
    c.eax = c.esp;  // 00617798 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0061779A mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0061779E mov [eax], esi
    CallAt(c, 0x00612200, 0x006177A5);  // 006177A0 call 0x00612200
    c.esp = c.esp + 0x4u;  // 006177A5 add esp, 0x04
    Push(c, c.eax);  // 006177A8 push eax
    CallAt(c, 0x0011D7C0, 0x006177AE);  // 006177A9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006177AE add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006177B3 jz 0x006178DD
        Push(c, 0x82DFEBu);  // 006177B9 push 0x82DFEB
        c.ecx = c.esp + 0x10u;  // 006177BE lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006177C7);  // 006177C2 call 0x0011EB50
        c.ebx = 0x10u;  // 006177C7 mov ebx, 0x10
        Push(c, 0x83AECCu);  // 006177CC push 0x83AECC
        c.ecx = c.esp + 0x14u;  // 006177D1 lea ecx, [esp+0x14]
        W32(c.esp + 0x3Cu, c.ebx);  // 006177D5 mov [esp+0x3C], ebx
        CallAt(c, 0x0011EB50, 0x006177DE);  // 006177D9 call 0x0011EB50
        c.eax = c.esp + 0x24u;  // 006177DE lea eax, [esp+0x24]
        Push(c, c.eax);  // 006177E2 push eax
        c.ecx = c.esp + 0x44u;  // 006177E3 lea ecx, [esp+0x44]
        W8(c.esp + 0x3Cu, uint8_t(0x11u));  // 006177E7 mov byte ptr [esp+0x3C], 0x11
        CallAt(c, 0x00119DA0, 0x006177F1);  // 006177EC call 0x00119DA0
        c.ecx = R32(c.eax);  // 006177F1 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 006177F3 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 006177F6 mov eax, [eax+0x08]
        W32(c.esp + 0x18u, c.ecx);  // 006177F9 mov [esp+0x18], ecx
        c.ecx = c.esp + 0x18u;  // 006177FD lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00617801 push ecx
        W32(c.esp + 0x20u, c.edx);  // 00617802 mov [esp+0x20], edx
        c.edx = c.esp + 0x10u;  // 00617806 lea edx, [esp+0x10]
        W32(c.esp + 0x24u, c.eax);  // 0061780A mov [esp+0x24], eax
        Push(c, c.edx);  // 0061780E push edx
        c.eax = c.esp + 0x18u;  // 0061780F lea eax, [esp+0x18]
        Push(c, c.eax);  // 00617813 push eax
        Push(c, 0x7u);  // 00617814 push 0x07
        CallAt(c, R32(0x9222ACu), 0x0061781C);  // 00617816 call [0x009222AC]
        c.esp = c.esp + 0x10u;  // 0061781C add esp, 0x10
        c.ecx = c.esp + 0x10u;  // 0061781F lea ecx, [esp+0x10]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00617823 mov byte ptr [esp+0x38], bl
        CallAt(c, 0x0011D640, 0x0061782C);  // 00617827 call 0x0011D640
        c.edi = c.edi | 0xFFFFFFFFu;  // 0061782C or edi, 0xFFFFFFFF
        c.ecx = c.esp + 0xCu;  // 0061782F lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.edi);  // 00617833 mov [esp+0x38], edi
        CallAt(c, 0x0011D640, 0x0061783C);  // 00617837 call 0x0011D640
        Push(c, 0x83AE6Cu);  // 0061783C push 0x83AE6C
        c.ecx = c.esp + 0x44u;  // 00617841 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x0061784A);  // 00617845 call 0x0011EB50
        c.ecx = c.esp + 0x40u;  // 0061784A lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 0061784E push ecx
        Push(c, 0x7u);  // 0061784F push 0x07
        W32(c.esp + 0x40u, 0x12u);  // 00617851 mov dword ptr [esp+0x40], 0x12
        CallAt(c, R32(0x9222BCu), 0x0061785F);  // 00617859 call [0x009222BC]
        c.esp = c.esp + 0x8u;  // 0061785F add esp, 0x08
        c.ecx = c.esp + 0x40u;  // 00617862 lea ecx, [esp+0x40]
        W32(c.esp + 0x38u, c.edi);  // 00617866 mov [esp+0x38], edi
        CallAt(c, 0x0011D640, 0x0061786F);  // 0061786A call 0x0011D640
        c.edx = c.esp + 0x40u;  // 0061786F lea edx, [esp+0x40]
        Push(c, c.edx);  // 00617873 push edx
        Push(c, c.ecx);  // 00617874 push ecx
        c.eax = c.esp;  // 00617875 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00617877 mov [esp+0x18], esp
        Push(c, 0x606D30u);  // 0061787B push 0x606D30
        Push(c, 0x0u);  // 00617880 push 0x00
        Push(c, 0x0u);  // 00617882 push 0x00
        Push(c, 0x0u);  // 00617884 push 0x00
        Push(c, 0x0u);  // 00617886 push 0x00
        W32(c.esp + 0x5Cu, 0x7u);  // 00617888 mov dword ptr [esp+0x5C], 0x07
        W32(c.eax, c.esi);  // 00617890 mov [eax], esi
        CallAt(c, 0x0045A680, 0x00617897);  // 00617892 call 0x0045A680
        c.esp = c.esp + 0x1Cu;  // 00617897 add esp, 0x1C
        c.eax = 0x6730AE8u;  // 0061789A mov eax, 0x6730AE8
        Push(c, c.eax);  // 0061789F push eax
        Push(c, c.ecx);  // 006178A0 push ecx
        c.eax = c.esp;  // 006178A1 mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 006178A3 mov [esp+0x48], esp
        W32(c.eax, c.esi);  // 006178A7 mov [eax], esi
        CallAt(c, 0x0011E570, 0x006178AE);  // 006178A9 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006178AE add esp, 0x08
        Push(c, 0x83AE34u);  // 006178B1 push 0x83AE34
        c.ecx = c.esp + 0x44u;  // 006178B6 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x006178BF);  // 006178BA call 0x0011EB50
        c.eax = c.esp + 0x40u;  // 006178BF lea eax, [esp+0x40]
        Push(c, c.eax);  // 006178C3 push eax
        Push(c, 0x7u);  // 006178C4 push 0x07
        W32(c.esp + 0x40u, 0x13u);  // 006178C6 mov dword ptr [esp+0x40], 0x13
        CallAt(c, R32(0x9222BCu), 0x006178D4);  // 006178CE call [0x009222BC]
        c.ecx = c.esp + 0x48u;  // 006178D4 lea ecx, [esp+0x48]
        goto loc_00617CB7;  // 006178D8 jmp 0x00617CB7
    }
    Push(c, 0x80F770u);  // 006178DD push 0x80F770
    Push(c, c.ecx);  // 006178E2 push ecx
    c.eax = c.esp;  // 006178E3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006178E5 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006178E9 mov [eax], esi
    CallAt(c, 0x00612200, 0x006178F0);  // 006178EB call 0x00612200
    c.esp = c.esp + 0x4u;  // 006178F0 add esp, 0x04
    Push(c, c.eax);  // 006178F3 push eax
    CallAt(c, 0x0011D7C0, 0x006178F9);  // 006178F4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006178F9 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006178FE jz 0x00617A26
        Push(c, 0x82DFEBu);  // 00617904 push 0x82DFEB
        c.ecx = c.esp + 0x10u;  // 00617909 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00617912);  // 0061790D call 0x0011EB50
        Push(c, 0x83AECCu);  // 00617912 push 0x83AECC
        c.ecx = c.esp + 0x14u;  // 00617917 lea ecx, [esp+0x14]
        W32(c.esp + 0x3Cu, 0x14u);  // 0061791B mov dword ptr [esp+0x3C], 0x14
        CallAt(c, 0x0011EB50, 0x00617928);  // 00617923 call 0x0011EB50
        c.ecx = c.esp + 0x24u;  // 00617928 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0061792C push ecx
        c.ecx = c.esp + 0x44u;  // 0061792D lea ecx, [esp+0x44]
        W8(c.esp + 0x3Cu, uint8_t(0x15u));  // 00617931 mov byte ptr [esp+0x3C], 0x15
        CallAt(c, 0x00119DA0, 0x0061793B);  // 00617936 call 0x00119DA0
        c.edx = R32(c.eax);  // 0061793B mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 0061793D mov ecx, [eax+0x04]
        W32(c.esp + 0x18u, c.edx);  // 00617940 mov [esp+0x18], edx
        c.edx = R32(c.eax + 0x8u);  // 00617944 mov edx, [eax+0x08]
        c.eax = c.esp + 0x18u;  // 00617947 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0061794B push eax
        W32(c.esp + 0x20u, c.ecx);  // 0061794C mov [esp+0x20], ecx
        c.ecx = c.esp + 0x10u;  // 00617950 lea ecx, [esp+0x10]
        W32(c.esp + 0x24u, c.edx);  // 00617954 mov [esp+0x24], edx
        Push(c, c.ecx);  // 00617958 push ecx
        c.edx = c.esp + 0x18u;  // 00617959 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0061795D push edx
        c.ebx = 0x8u;  // 0061795E mov ebx, 0x08
        Push(c, c.ebx);  // 00617963 push ebx
        CallAt(c, R32(0x9222ACu), 0x0061796A);  // 00617964 call [0x009222AC]
        c.esp = c.esp + 0x10u;  // 0061796A add esp, 0x10
        c.ecx = c.esp + 0x10u;  // 0061796D lea ecx, [esp+0x10]
        W8(c.esp + 0x38u, uint8_t(0x14u));  // 00617971 mov byte ptr [esp+0x38], 0x14
        CallAt(c, 0x0011D640, 0x0061797B);  // 00617976 call 0x0011D640
        c.edi = c.edi | 0xFFFFFFFFu;  // 0061797B or edi, 0xFFFFFFFF
        c.ecx = c.esp + 0xCu;  // 0061797E lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.edi);  // 00617982 mov [esp+0x38], edi
        CallAt(c, 0x0011D640, 0x0061798B);  // 00617986 call 0x0011D640
        Push(c, 0x83AE6Cu);  // 0061798B push 0x83AE6C
        c.ecx = c.esp + 0x44u;  // 00617990 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x00617999);  // 00617994 call 0x0011EB50
        c.eax = c.esp + 0x40u;  // 00617999 lea eax, [esp+0x40]
        Push(c, c.eax);  // 0061799D push eax
        Push(c, c.ebx);  // 0061799E push ebx
        W32(c.esp + 0x40u, 0x16u);  // 0061799F mov dword ptr [esp+0x40], 0x16
        CallAt(c, R32(0x9222BCu), 0x006179AD);  // 006179A7 call [0x009222BC]
        c.esp = c.esp + 0x8u;  // 006179AD add esp, 0x08
        c.ecx = c.esp + 0x40u;  // 006179B0 lea ecx, [esp+0x40]
        W32(c.esp + 0x38u, c.edi);  // 006179B4 mov [esp+0x38], edi
        CallAt(c, 0x0011D640, 0x006179BD);  // 006179B8 call 0x0011D640
        c.ecx = c.esp + 0x40u;  // 006179BD lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 006179C1 push ecx
        Push(c, c.ecx);  // 006179C2 push ecx
        c.eax = c.esp;  // 006179C3 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 006179C5 mov [esp+0x18], esp
        Push(c, 0x606D30u);  // 006179C9 push 0x606D30
        Push(c, 0x0u);  // 006179CE push 0x00
        Push(c, 0x0u);  // 006179D0 push 0x00
        Push(c, 0x0u);  // 006179D2 push 0x00
        Push(c, 0x0u);  // 006179D4 push 0x00
        W32(c.esp + 0x5Cu, c.ebx);  // 006179D6 mov [esp+0x5C], ebx
        W32(c.eax, c.esi);  // 006179DA mov [eax], esi
        CallAt(c, 0x0045A680, 0x006179E1);  // 006179DC call 0x0045A680
        c.esp = c.esp + 0x1Cu;  // 006179E1 add esp, 0x1C
        c.eax = 0x6730AE8u;  // 006179E4 mov eax, 0x6730AE8
        Push(c, c.eax);  // 006179E9 push eax
        Push(c, c.ecx);  // 006179EA push ecx
        c.eax = c.esp;  // 006179EB mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 006179ED mov [esp+0x48], esp
        W32(c.eax, c.esi);  // 006179F1 mov [eax], esi
        CallAt(c, 0x0011E570, 0x006179F8);  // 006179F3 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006179F8 add esp, 0x08
        Push(c, 0x83AE34u);  // 006179FB push 0x83AE34
        c.ecx = c.esp + 0x44u;  // 00617A00 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x00617A09);  // 00617A04 call 0x0011EB50
        c.edx = c.esp + 0x40u;  // 00617A09 lea edx, [esp+0x40]
        Push(c, c.edx);  // 00617A0D push edx
        Push(c, c.ebx);  // 00617A0E push ebx
        W32(c.esp + 0x40u, 0x17u);  // 00617A0F mov dword ptr [esp+0x40], 0x17
        CallAt(c, R32(0x9222BCu), 0x00617A1D);  // 00617A17 call [0x009222BC]
        c.ecx = c.esp + 0x48u;  // 00617A1D lea ecx, [esp+0x48]
        goto loc_00617CB7;  // 00617A21 jmp 0x00617CB7
    }
    Push(c, 0x80F760u);  // 00617A26 push 0x80F760
    Push(c, c.ecx);  // 00617A2B push ecx
    c.eax = c.esp;  // 00617A2C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00617A2E mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00617A32 mov [eax], esi
    CallAt(c, 0x00612200, 0x00617A39);  // 00617A34 call 0x00612200
    c.esp = c.esp + 0x4u;  // 00617A39 add esp, 0x04
    Push(c, c.eax);  // 00617A3C push eax
    CallAt(c, 0x0011D7C0, 0x00617A42);  // 00617A3D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00617A42 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00617A47 jz 0x00617B71
        Push(c, 0x82DFEBu);  // 00617A4D push 0x82DFEB
        c.ecx = c.esp + 0x10u;  // 00617A52 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00617A5B);  // 00617A56 call 0x0011EB50
        c.ebx = 0x18u;  // 00617A5B mov ebx, 0x18
        Push(c, 0x83AECCu);  // 00617A60 push 0x83AECC
        c.ecx = c.esp + 0x14u;  // 00617A65 lea ecx, [esp+0x14]
        W32(c.esp + 0x3Cu, c.ebx);  // 00617A69 mov [esp+0x3C], ebx
        CallAt(c, 0x0011EB50, 0x00617A72);  // 00617A6D call 0x0011EB50
        c.eax = c.esp + 0x24u;  // 00617A72 lea eax, [esp+0x24]
        Push(c, c.eax);  // 00617A76 push eax
        c.ecx = c.esp + 0x44u;  // 00617A77 lea ecx, [esp+0x44]
        W8(c.esp + 0x3Cu, uint8_t(0x19u));  // 00617A7B mov byte ptr [esp+0x3C], 0x19
        CallAt(c, 0x00119DA0, 0x00617A85);  // 00617A80 call 0x00119DA0
        c.ecx = R32(c.eax);  // 00617A85 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 00617A87 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 00617A8A mov eax, [eax+0x08]
        W32(c.esp + 0x18u, c.ecx);  // 00617A8D mov [esp+0x18], ecx
        c.ecx = c.esp + 0x18u;  // 00617A91 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00617A95 push ecx
        W32(c.esp + 0x20u, c.edx);  // 00617A96 mov [esp+0x20], edx
        c.edx = c.esp + 0x10u;  // 00617A9A lea edx, [esp+0x10]
        W32(c.esp + 0x24u, c.eax);  // 00617A9E mov [esp+0x24], eax
        Push(c, c.edx);  // 00617AA2 push edx
        c.eax = c.esp + 0x18u;  // 00617AA3 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00617AA7 push eax
        Push(c, 0x9u);  // 00617AA8 push 0x09
        CallAt(c, R32(0x9222ACu), 0x00617AB0);  // 00617AAA call [0x009222AC]
        c.esp = c.esp + 0x10u;  // 00617AB0 add esp, 0x10
        c.ecx = c.esp + 0x10u;  // 00617AB3 lea ecx, [esp+0x10]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00617AB7 mov byte ptr [esp+0x38], bl
        CallAt(c, 0x0011D640, 0x00617AC0);  // 00617ABB call 0x0011D640
        c.edi = c.edi | 0xFFFFFFFFu;  // 00617AC0 or edi, 0xFFFFFFFF
        c.ecx = c.esp + 0xCu;  // 00617AC3 lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.edi);  // 00617AC7 mov [esp+0x38], edi
        CallAt(c, 0x0011D640, 0x00617AD0);  // 00617ACB call 0x0011D640
        Push(c, 0x83AE6Cu);  // 00617AD0 push 0x83AE6C
        c.ecx = c.esp + 0x44u;  // 00617AD5 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x00617ADE);  // 00617AD9 call 0x0011EB50
        c.ecx = c.esp + 0x40u;  // 00617ADE lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 00617AE2 push ecx
        Push(c, 0x9u);  // 00617AE3 push 0x09
        W32(c.esp + 0x40u, 0x1Au);  // 00617AE5 mov dword ptr [esp+0x40], 0x1A
        CallAt(c, R32(0x9222BCu), 0x00617AF3);  // 00617AED call [0x009222BC]
        c.esp = c.esp + 0x8u;  // 00617AF3 add esp, 0x08
        c.ecx = c.esp + 0x40u;  // 00617AF6 lea ecx, [esp+0x40]
        W32(c.esp + 0x38u, c.edi);  // 00617AFA mov [esp+0x38], edi
        CallAt(c, 0x0011D640, 0x00617B03);  // 00617AFE call 0x0011D640
        c.edx = c.esp + 0x40u;  // 00617B03 lea edx, [esp+0x40]
        Push(c, c.edx);  // 00617B07 push edx
        Push(c, c.ecx);  // 00617B08 push ecx
        c.eax = c.esp;  // 00617B09 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00617B0B mov [esp+0x18], esp
        Push(c, 0x606D30u);  // 00617B0F push 0x606D30
        Push(c, 0x0u);  // 00617B14 push 0x00
        Push(c, 0x0u);  // 00617B16 push 0x00
        Push(c, 0x0u);  // 00617B18 push 0x00
        Push(c, 0x0u);  // 00617B1A push 0x00
        W32(c.esp + 0x5Cu, 0x9u);  // 00617B1C mov dword ptr [esp+0x5C], 0x09
        W32(c.eax, c.esi);  // 00617B24 mov [eax], esi
        CallAt(c, 0x0045A680, 0x00617B2B);  // 00617B26 call 0x0045A680
        c.esp = c.esp + 0x1Cu;  // 00617B2B add esp, 0x1C
        c.eax = 0x6730AE8u;  // 00617B2E mov eax, 0x6730AE8
        Push(c, c.eax);  // 00617B33 push eax
        Push(c, c.ecx);  // 00617B34 push ecx
        c.eax = c.esp;  // 00617B35 mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 00617B37 mov [esp+0x48], esp
        W32(c.eax, c.esi);  // 00617B3B mov [eax], esi
        CallAt(c, 0x0011E570, 0x00617B42);  // 00617B3D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00617B42 add esp, 0x08
        Push(c, 0x83AE34u);  // 00617B45 push 0x83AE34
        c.ecx = c.esp + 0x44u;  // 00617B4A lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x00617B53);  // 00617B4E call 0x0011EB50
        c.eax = c.esp + 0x40u;  // 00617B53 lea eax, [esp+0x40]
        Push(c, c.eax);  // 00617B57 push eax
        Push(c, 0x9u);  // 00617B58 push 0x09
        W32(c.esp + 0x40u, 0x1Bu);  // 00617B5A mov dword ptr [esp+0x40], 0x1B
        CallAt(c, R32(0x9222BCu), 0x00617B68);  // 00617B62 call [0x009222BC]
        c.ecx = c.esp + 0x48u;  // 00617B68 lea ecx, [esp+0x48]
        goto loc_00617CB7;  // 00617B6C jmp 0x00617CB7
    }
    Push(c, 0x80F750u);  // 00617B71 push 0x80F750
    Push(c, c.ecx);  // 00617B76 push ecx
    c.eax = c.esp;  // 00617B77 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00617B79 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00617B7D mov [eax], esi
    CallAt(c, 0x00612200, 0x00617B84);  // 00617B7F call 0x00612200
    c.esp = c.esp + 0x4u;  // 00617B84 add esp, 0x04
    Push(c, c.eax);  // 00617B87 push eax
    CallAt(c, 0x0011D7C0, 0x00617B8D);  // 00617B88 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00617B8D add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00617CC3;  // 00617B92 jz 0x00617CC3
    Push(c, 0x82DFEBu);  // 00617B98 push 0x82DFEB
    c.ecx = c.esp + 0x10u;  // 00617B9D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00617BA6);  // 00617BA1 call 0x0011EB50
    c.ebx = 0x1Cu;  // 00617BA6 mov ebx, 0x1C
    Push(c, 0x83AECCu);  // 00617BAB push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00617BB0 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebx);  // 00617BB4 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x00617BBD);  // 00617BB8 call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 00617BBD lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00617BC1 push ecx
    c.ecx = c.esp + 0x44u;  // 00617BC2 lea ecx, [esp+0x44]
    W8(c.esp + 0x3Cu, uint8_t(0x1Du));  // 00617BC6 mov byte ptr [esp+0x3C], 0x1D
    CallAt(c, 0x00119DA0, 0x00617BD0);  // 00617BCB call 0x00119DA0
    c.edx = R32(c.eax);  // 00617BD0 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00617BD2 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 00617BD5 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x8u);  // 00617BD9 mov edx, [eax+0x08]
    c.eax = c.esp + 0x18u;  // 00617BDC lea eax, [esp+0x18]
    Push(c, c.eax);  // 00617BE0 push eax
    W32(c.esp + 0x20u, c.ecx);  // 00617BE1 mov [esp+0x20], ecx
    c.ecx = c.esp + 0x10u;  // 00617BE5 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edx);  // 00617BE9 mov [esp+0x24], edx
    Push(c, c.ecx);  // 00617BED push ecx
    c.edx = c.esp + 0x18u;  // 00617BEE lea edx, [esp+0x18]
    Push(c, c.edx);  // 00617BF2 push edx
    Push(c, 0xAu);  // 00617BF3 push 0x0A
    CallAt(c, R32(0x9222ACu), 0x00617BFB);  // 00617BF5 call [0x009222AC]
    c.esp = c.esp + 0x10u;  // 00617BFB add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00617BFE lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00617C02 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00617C0B);  // 00617C06 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 00617C0B or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 00617C0E lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 00617C12 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00617C1B);  // 00617C16 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 00617C1B push 0x83AE6C
    c.ecx = c.esp + 0x44u;  // 00617C20 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x00617C29);  // 00617C24 call 0x0011EB50
    c.eax = c.esp + 0x40u;  // 00617C29 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00617C2D push eax
    Push(c, 0xAu);  // 00617C2E push 0x0A
    W32(c.esp + 0x40u, 0x1Eu);  // 00617C30 mov dword ptr [esp+0x40], 0x1E
    CallAt(c, R32(0x9222BCu), 0x00617C3E);  // 00617C38 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00617C3E add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 00617C41 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.edi);  // 00617C45 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00617C4E);  // 00617C49 call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 00617C4E lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00617C52 push ecx
    Push(c, c.ecx);  // 00617C53 push ecx
    c.eax = c.esp;  // 00617C54 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00617C56 mov [esp+0x18], esp
    Push(c, 0x606D30u);  // 00617C5A push 0x606D30
    Push(c, 0x0u);  // 00617C5F push 0x00
    Push(c, 0x0u);  // 00617C61 push 0x00
    Push(c, 0x0u);  // 00617C63 push 0x00
    Push(c, 0x0u);  // 00617C65 push 0x00
    W32(c.esp + 0x5Cu, 0xAu);  // 00617C67 mov dword ptr [esp+0x5C], 0x0A
    W32(c.eax, c.esi);  // 00617C6F mov [eax], esi
    CallAt(c, 0x0045A680, 0x00617C76);  // 00617C71 call 0x0045A680
    c.esp = c.esp + 0x1Cu;  // 00617C76 add esp, 0x1C
    c.eax = 0x6730AE8u;  // 00617C79 mov eax, 0x6730AE8
    Push(c, c.eax);  // 00617C7E push eax
    Push(c, c.ecx);  // 00617C7F push ecx
    c.eax = c.esp;  // 00617C80 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00617C82 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00617C86 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00617C8D);  // 00617C88 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00617C8D add esp, 0x08
    Push(c, 0x83AE34u);  // 00617C90 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 00617C95 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00617C9E);  // 00617C99 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00617C9E lea edx, [esp+0x14]
    Push(c, c.edx);  // 00617CA2 push edx
    Push(c, 0xAu);  // 00617CA3 push 0x0A
    W32(c.esp + 0x40u, 0x1Fu);  // 00617CA5 mov dword ptr [esp+0x40], 0x1F
    CallAt(c, R32(0x9222BCu), 0x00617CB3);  // 00617CAD call [0x009222BC]
    c.ecx = c.esp + 0x1Cu;  // 00617CB3 lea ecx, [esp+0x1C]
loc_00617CB7:
    c.esp = c.esp + 0x8u;  // 00617CB7 add esp, 0x08
    W32(c.esp + 0x38u, c.edi);  // 00617CBA mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00617CC3);  // 00617CBE call 0x0011D640
loc_00617CC3:
    c.ecx = R32(c.esp + 0x30u);  // 00617CC3 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00617CC7 pop edi
    c.esi = Pop(c);  // 00617CC8 pop esi
    W32(c.fs_base, c.ecx);  // 00617CC9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00617CD0 pop ebx
    c.esp = c.esp + 0x30u;  // 00617CD1 add esp, 0x30
    return Ret(c);  // 00617CD4 ret
}

// BroLvl_pianlupo_SkipToEvent8 (0061A7F0): calls BroScr_MusicStopThenPlay, the script interface's GScr_SetCvar ("r_zfar"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev8_skipto_playerstart"), the script interface's Scr_QueueNotify, Scr_WaitFrames (2 times), the script interface's ScrEnt_GetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, BroLvl_piano_lupo_SpawnMangin_WaitNotify_612FA0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_navmed_move2"), the script interface's Ent_UseBy, Scr_Wait, the script interface's GScr_GetEntArray ("ev6_navmed_move3"), the script interface's Ent_UseBy, Scr_Wait, Scr_HashName ("naval guy move up 4"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("naval guy move up 5"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_GetEntArray ("ev6_nav_move6"), the script interface's Ent_UseBy, Scr_Wait, Scr_HashName ("naval guy move up 7"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("naval guy move up 8"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_GetEntArray ("ev6_nav_move9"), the script interface's Ent_UseBy, Scr_Wait (2 times), the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev8_skipto_start1"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev8_skipto_start2"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev8_skipto_start3"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev8_skipto_start4"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev8_skipto_start4"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport (notify hashes 0xFFFFFFFF, 0x1955BF52, 0xD52CC6B7, 0x5DC0477D, 0xFC720CDE, 0x930FA551, 0x3DCCCCCD, 0x3F800000); threads of BroScr_LetterboxFadeOn; in an SEH frame, its script strings released
void BroLvl_pianlupo_SkipToEvent8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0061A7F0 push 0xFFFFFFFF
    Push(c, 0x354952u);  // 0061A7F2 push 0x354952
    c.eax = R32(c.fs_base);  // 0061A7F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061A7FD push eax
    W32(c.fs_base, c.esp);  // 0061A7FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 0061A805 sub esp, 0x64
    Push(c, c.ebx);  // 0061A808 push ebx
    Push(c, c.ebp);  // 0061A809 push ebp
    Push(c, c.esi);  // 0061A80A push esi
    Push(c, c.edi);  // 0061A80B push edi
    Push(c, 0x80F378u);  // 0061A80C push 0x80F378
    c.ecx = c.esp + 0x14u;  // 0061A811 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061A81A);  // 0061A815 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0061A81A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0061A81E push eax
    W32(c.esp + 0x80u, 0x0u);  // 0061A81F mov dword ptr [esp+0x80], 0x00
    CallAt(c, 0x00182650, 0x0061A82F);  // 0061A82A call 0x00182650
    c.edi = c.edi | 0xFFFFFFFFu;  // 0061A82F or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0061A832 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0061A835 lea ecx, [esp+0x10]
    W32(c.esp + 0x7Cu, c.edi);  // 0061A839 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x0061A842);  // 0061A83D call 0x0011D640
    c.ecx = R32(0x921F04u);  // 0061A842 mov ecx, [0x00921F04]
    Push(c, 0x839704u);  // 0061A848 push 0x839704
    Push(c, 0x83C34Cu);  // 0061A84D push 0x83C34C
    W8(c.ecx + 0x8F0u, uint8_t(0x0u));  // 0061A852 mov byte ptr [ecx+0x8F0], 0x00
    CallAt(c, R32(0x9222E4u), 0x0061A85F);  // 0061A859 call [0x009222E4]
    c.eax = R32(0x921F04u);  // 0061A85F mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0061A864 add esp, 0x08
    if (c.eax != 0) {  // 0061A869 jz 0x0061A870
        c.eax = c.eax + 0x4u;  // 0061A86B add eax, 0x04
        goto loc_0061A872;  // 0061A86E jmp 0x0061A872
    }
    c.eax = 0u;  // 0061A870 xor eax, eax
loc_0061A872:
    LoadSS(c, 0, R32(0x83EB20u));  // 0061A872 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 0061A87A mov esi, [eax]
    Push(c, 0x14u);  // 0061A87C push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0061A87E movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x0061A88A);  // 0061A884 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061A88A add esp, 0x04
    if (c.eax != 0) {  // 0061A88F jz 0x0061A8AE
        c.edx = R32(c.esp + 0x10u);  // 0061A891 mov edx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 0061A895 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 0061A89B mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 0061A8A2 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 0061A8A5 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0061A8A8 mov byte ptr [eax+0x10], 0x00
        goto loc_0061A8B0;  // 0061A8AC jmp 0x0061A8B0
    }
    c.eax = 0u;  // 0061A8AE xor eax, eax
loc_0061A8B0:
    Push(c, 0x0u);  // 0061A8B0 push 0x00
    Push(c, c.eax);  // 0061A8B2 push eax
    Push(c, c.esi);  // 0061A8B3 push esi
    Push(c, 0x0u);  // 0061A8B4 push 0x00
    Push(c, 0x0u);  // 0061A8B6 push 0x00
    Push(c, 0x0u);  // 0061A8B8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061A8C0);  // 0061A8BA call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0061A8C0 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0061A8C5 add esp, 0x18
    if (c.eax != 0) {  // 0061A8CA jz 0x0061A8D1
        c.eax = c.eax + 0x4u;  // 0061A8CC add eax, 0x04
        goto loc_0061A8D3;  // 0061A8CF jmp 0x0061A8D3
    }
    c.eax = 0u;  // 0061A8D1 xor eax, eax
loc_0061A8D3:
    c.eax = R32(c.eax);  // 0061A8D3 mov eax, [eax]
    Push(c, 0x1955BF52u);  // 0061A8D5 push 0x1955BF52
    Push(c, c.eax);  // 0061A8DA push eax
    CallAt(c, R32(0x9221A4u), 0x0061A8E1);  // 0061A8DB call [0x009221A4]
    Push(c, 0x0u);  // 0061A8E1 push 0x00
    CallAt(c, 0x0011E540, 0x0061A8E8);  // 0061A8E3 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0061A8E8 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0061A8ED add esp, 0x0C
    if (c.eax != 0) {  // 0061A8F2 jz 0x0061A8F9
        c.eax = c.eax + 0x4u;  // 0061A8F4 add eax, 0x04
        goto loc_0061A8FB;  // 0061A8F7 jmp 0x0061A8FB
    }
    c.eax = 0u;  // 0061A8F9 xor eax, eax
loc_0061A8FB:
    c.eax = R32(c.eax);  // 0061A8FB mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0061A8FD push 0xD52CC6B7
    Push(c, c.eax);  // 0061A902 push eax
    CallAt(c, R32(0x9221A4u), 0x0061A909);  // 0061A903 call [0x009221A4]
    Push(c, 0x0u);  // 0061A909 push 0x00
    CallAt(c, 0x0011E540, 0x0061A910);  // 0061A90B call 0x0011E540
    c.eax = R32(0x921F04u);  // 0061A910 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0061A915 add esp, 0x0C
    if (c.eax != 0) {  // 0061A91A jz 0x0061A921
        c.eax = c.eax + 0x4u;  // 0061A91C add eax, 0x04
        goto loc_0061A923;  // 0061A91F jmp 0x0061A923
    }
    c.eax = 0u;  // 0061A921 xor eax, eax
loc_0061A923:
    c.eax = R32(c.eax);  // 0061A923 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0061A925 push 0xD52CC6B7
    Push(c, c.eax);  // 0061A92A push eax
    CallAt(c, R32(0x9221A4u), 0x0061A931);  // 0061A92B call [0x009221A4]
    Push(c, 0x0u);  // 0061A931 push 0x00
    CallAt(c, 0x0011E540, 0x0061A938);  // 0061A933 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0061A938 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0061A93D add esp, 0x0C
    if (c.eax != 0) {  // 0061A942 jz 0x0061A949
        c.eax = c.eax + 0x4u;  // 0061A944 add eax, 0x04
        goto loc_0061A94B;  // 0061A947 jmp 0x0061A94B
    }
    c.eax = 0u;  // 0061A949 xor eax, eax
loc_0061A94B:
    c.eax = R32(c.eax);  // 0061A94B mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0061A94D push 0xD52CC6B7
    Push(c, c.eax);  // 0061A952 push eax
    CallAt(c, R32(0x9221A4u), 0x0061A959);  // 0061A953 call [0x009221A4]
    Push(c, 0x0u);  // 0061A959 push 0x00
    CallAt(c, 0x0011E540, 0x0061A960);  // 0061A95B call 0x0011E540
    c.eax = R32(0x921F04u);  // 0061A960 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0061A965 add esp, 0x0C
    if (c.eax != 0) {  // 0061A96A jz 0x0061A971
        c.eax = c.eax + 0x4u;  // 0061A96C add eax, 0x04
        goto loc_0061A973;  // 0061A96F jmp 0x0061A973
    }
    c.eax = 0u;  // 0061A971 xor eax, eax
loc_0061A973:
    c.eax = R32(c.eax);  // 0061A973 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0061A975 push 0xD52CC6B7
    Push(c, c.eax);  // 0061A97A push eax
    CallAt(c, R32(0x9221A4u), 0x0061A981);  // 0061A97B call [0x009221A4]
    Push(c, 0x0u);  // 0061A981 push 0x00
    CallAt(c, 0x0011E540, 0x0061A988);  // 0061A983 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0061A988 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0061A98D add esp, 0x0C
    if (c.eax != 0) {  // 0061A992 jz 0x0061A999
        c.eax = c.eax + 0x4u;  // 0061A994 add eax, 0x04
        goto loc_0061A99B;  // 0061A997 jmp 0x0061A99B
    }
    c.eax = 0u;  // 0061A999 xor eax, eax
loc_0061A99B:
    c.eax = R32(c.eax);  // 0061A99B mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 0061A99D push 0x5DC0477D
    Push(c, c.eax);  // 0061A9A2 push eax
    CallAt(c, R32(0x9221A4u), 0x0061A9A9);  // 0061A9A3 call [0x009221A4]
    Push(c, 0x0u);  // 0061A9A9 push 0x00
    CallAt(c, 0x0011E540, 0x0061A9B0);  // 0061A9AB call 0x0011E540
    c.eax = R32(0x921F04u);  // 0061A9B0 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0061A9B5 add esp, 0x0C
    if (c.eax != 0) {  // 0061A9BA jz 0x0061A9C1
        c.eax = c.eax + 0x4u;  // 0061A9BC add eax, 0x04
        goto loc_0061A9C3;  // 0061A9BF jmp 0x0061A9C3
    }
    c.eax = 0u;  // 0061A9C1 xor eax, eax
loc_0061A9C3:
    c.eax = R32(c.eax);  // 0061A9C3 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0061A9C5 push 0xD52CC6B7
    Push(c, c.eax);  // 0061A9CA push eax
    CallAt(c, R32(0x9221A4u), 0x0061A9D1);  // 0061A9CB call [0x009221A4]
    Push(c, 0x0u);  // 0061A9D1 push 0x00
    CallAt(c, 0x0011E540, 0x0061A9D8);  // 0061A9D3 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0061A9D8 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0061A9DD add esp, 0x0C
    if (c.eax != 0) {  // 0061A9E2 jz 0x0061A9E9
        c.eax = c.eax + 0x4u;  // 0061A9E4 add eax, 0x04
        goto loc_0061A9EB;  // 0061A9E7 jmp 0x0061A9EB
    }
    c.eax = 0u;  // 0061A9E9 xor eax, eax
loc_0061A9EB:
    c.eax = R32(c.eax);  // 0061A9EB mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 0061A9ED push 0x5DC0477D
    Push(c, c.eax);  // 0061A9F2 push eax
    CallAt(c, R32(0x9221A4u), 0x0061A9F9);  // 0061A9F3 call [0x009221A4]
    Push(c, 0x0u);  // 0061A9F9 push 0x00
    CallAt(c, 0x0011E540, 0x0061AA00);  // 0061A9FB call 0x0011E540
    c.eax = R32(0x921F04u);  // 0061AA00 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0061AA05 add esp, 0x0C
    if (c.eax != 0) {  // 0061AA0A jz 0x0061AA11
        c.eax = c.eax + 0x4u;  // 0061AA0C add eax, 0x04
        goto loc_0061AA13;  // 0061AA0F jmp 0x0061AA13
    }
    c.eax = 0u;  // 0061AA11 xor eax, eax
loc_0061AA13:
    c.eax = R32(c.eax);  // 0061AA13 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0061AA15 push 0xD52CC6B7
    Push(c, c.eax);  // 0061AA1A push eax
    CallAt(c, R32(0x9221A4u), 0x0061AA21);  // 0061AA1B call [0x009221A4]
    Push(c, 0x0u);  // 0061AA21 push 0x00
    CallAt(c, 0x0011E540, 0x0061AA28);  // 0061AA23 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0061AA28 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0061AA2D add esp, 0x0C
    if (c.eax != 0) {  // 0061AA32 jz 0x0061AA39
        c.eax = c.eax + 0x4u;  // 0061AA34 add eax, 0x04
        goto loc_0061AA3B;  // 0061AA37 jmp 0x0061AA3B
    }
    c.eax = 0u;  // 0061AA39 xor eax, eax
loc_0061AA3B:
    c.eax = R32(c.eax);  // 0061AA3B mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 0061AA3D push 0x5DC0477D
    Push(c, c.eax);  // 0061AA42 push eax
    CallAt(c, R32(0x9221A4u), 0x0061AA49);  // 0061AA43 call [0x009221A4]
    Push(c, 0x0u);  // 0061AA49 push 0x00
    CallAt(c, 0x0011E540, 0x0061AA50);  // 0061AA4B call 0x0011E540
    c.eax = R32(0x921F04u);  // 0061AA50 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0061AA55 add esp, 0x0C
    if (c.eax != 0) {  // 0061AA5A jz 0x0061AA61
        c.eax = c.eax + 0x4u;  // 0061AA5C add eax, 0x04
        goto loc_0061AA63;  // 0061AA5F jmp 0x0061AA63
    }
    c.eax = 0u;  // 0061AA61 xor eax, eax
loc_0061AA63:
    c.eax = R32(c.eax);  // 0061AA63 mov eax, [eax]
    Push(c, 0xFC720CDEu);  // 0061AA65 push 0xFC720CDE
    Push(c, c.eax);  // 0061AA6A push eax
    CallAt(c, R32(0x9221A4u), 0x0061AA71);  // 0061AA6B call [0x009221A4]
    Push(c, 0x0u);  // 0061AA71 push 0x00
    CallAt(c, 0x0011E540, 0x0061AA78);  // 0061AA73 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0061AA78 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0061AA7D add esp, 0x0C
    if (c.eax != 0) {  // 0061AA82 jz 0x0061AA89
        c.eax = c.eax + 0x4u;  // 0061AA84 add eax, 0x04
        goto loc_0061AA8B;  // 0061AA87 jmp 0x0061AA8B
    }
    c.eax = 0u;  // 0061AA89 xor eax, eax
loc_0061AA8B:
    c.eax = R32(c.eax);  // 0061AA8B mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0061AA8D push 0xD52CC6B7
    Push(c, c.eax);  // 0061AA92 push eax
    CallAt(c, R32(0x9221A4u), 0x0061AA99);  // 0061AA93 call [0x009221A4]
    Push(c, 0x0u);  // 0061AA99 push 0x00
    CallAt(c, 0x0011E540, 0x0061AAA0);  // 0061AA9B call 0x0011E540
    c.eax = R32(0x921F04u);  // 0061AAA0 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0061AAA5 add esp, 0x0C
    if (c.eax != 0) {  // 0061AAAA jz 0x0061AAB1
        c.eax = c.eax + 0x4u;  // 0061AAAC add eax, 0x04
        goto loc_0061AAB3;  // 0061AAAF jmp 0x0061AAB3
    }
    c.eax = 0u;  // 0061AAB1 xor eax, eax
loc_0061AAB3:
    c.eax = R32(c.eax);  // 0061AAB3 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 0061AAB5 push 0x5DC0477D
    Push(c, c.eax);  // 0061AABA push eax
    CallAt(c, R32(0x9221A4u), 0x0061AAC1);  // 0061AABB call [0x009221A4]
    Push(c, 0x0u);  // 0061AAC1 push 0x00
    CallAt(c, 0x0011E540, 0x0061AAC8);  // 0061AAC3 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0061AAC8 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0061AACD add esp, 0x0C
    if (c.eax != 0) {  // 0061AAD2 jz 0x0061AAD9
        c.eax = c.eax + 0x4u;  // 0061AAD4 add eax, 0x04
        goto loc_0061AADB;  // 0061AAD7 jmp 0x0061AADB
    }
    c.eax = 0u;  // 0061AAD9 xor eax, eax
loc_0061AADB:
    c.eax = R32(c.eax);  // 0061AADB mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0061AADD push 0xD52CC6B7
    Push(c, c.eax);  // 0061AAE2 push eax
    CallAt(c, R32(0x9221A4u), 0x0061AAE9);  // 0061AAE3 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0061AAE9 add esp, 0x08
    Push(c, 0x80FA9Cu);  // 0061AAEC push 0x80FA9C
    c.ecx = c.esp + 0x14u;  // 0061AAF1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061AAFA);  // 0061AAF5 call 0x0011EB50
    Push(c, 0x0u);  // 0061AAFA push 0x00
    Push(c, 0x0u);  // 0061AAFC push 0x00
    Push(c, 0x0u);  // 0061AAFE push 0x00
    c.eax = c.esp + 0x1Cu;  // 0061AB00 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0061AB04 push 0xD786B4C
    Push(c, c.eax);  // 0061AB09 push eax
    W32(c.esp + 0x90u, 0x1u);  // 0061AB0A mov dword ptr [esp+0x90], 0x01
    CallAt(c, R32(0x9221C4u), 0x0061AB1B);  // 0061AB15 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061AB1B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0061AB1E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0061AB22 mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 0061AB24 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x0061AB2D);  // 0061AB28 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061AB2D mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0061AB34 jz 0x0061AB3B
        c.eax = c.eax + 0x4u;  // 0061AB36 add eax, 0x04
        goto loc_0061AB3D;  // 0061AB39 jmp 0x0061AB3D
    }
    c.eax = 0u;  // 0061AB3B xor eax, eax
loc_0061AB3D:
    c.eax = R32(c.eax);  // 0061AB3D mov eax, [eax]
    Push(c, 0x930FA551u);  // 0061AB3F push 0x930FA551
    Push(c, c.eax);  // 0061AB44 push eax
    CallAt(c, R32(0x9221A4u), 0x0061AB4B);  // 0061AB45 call [0x009221A4]
    Push(c, 0x0u);  // 0061AB4B push 0x00
    CallAt(c, 0x0011E540, 0x0061AB52);  // 0061AB4D call 0x0011E540
    Push(c, 0x0u);  // 0061AB52 push 0x00
    CallAt(c, 0x0011E540, 0x0061AB59);  // 0061AB54 call 0x0011E540
    c.ecx = c.esp + 0x24u;  // 0061AB59 lea ecx, [esp+0x24]
    Push(c, c.esi);  // 0061AB5D push esi
    Push(c, c.ecx);  // 0061AB5E push ecx
    CallAt(c, R32(0x922B20u), 0x0061AB65);  // 0061AB5F call [0x00922B20]
    c.edx = R32(c.eax + 0x8u);  // 0061AB65 mov edx, [eax+0x08]
    c.ebp = R32(c.eax);  // 0061AB68 mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 0061AB6A mov ebx, [eax+0x04]
    c.eax = R32(0x921F04u);  // 0061AB6D mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x7F8u);  // 0061AB72 mov esi, [eax+0x7F8]
    Push(c, 0x18u);  // 0061AB78 push 0x18
    W32(c.esp + 0x44u, c.edx);  // 0061AB7A mov [esp+0x44], edx
    CallAt(c, R32(0x922928u), 0x0061AB84);  // 0061AB7E call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0061AB84 add esp, 0x1C
    if (c.eax != 0) {  // 0061AB89 jz 0x0061ABAC
        c.edx = R32(c.esp + 0x28u);  // 0061AB8B mov edx, [esp+0x28]
        c.ecx = c.eax + 0xCu;  // 0061AB8F lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 0061AB92 mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x606710u);  // 0061AB98 mov dword ptr [eax+0x04], 0x606710
        W32(c.eax + 0x8u, c.esi);  // 0061AB9F mov [eax+0x08], esi
        W32(c.ecx, c.ebp);  // 0061ABA2 mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebx);  // 0061ABA4 mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.edx);  // 0061ABA7 mov [ecx+0x08], edx
        goto loc_0061ABAE;  // 0061ABAA jmp 0x0061ABAE
    }
    c.eax = 0u;  // 0061ABAC xor eax, eax
loc_0061ABAE:
    Push(c, 0x0u);  // 0061ABAE push 0x00
    Push(c, c.eax);  // 0061ABB0 push eax
    Push(c, c.esi);  // 0061ABB1 push esi
    Push(c, 0x0u);  // 0061ABB2 push 0x00
    Push(c, 0x0u);  // 0061ABB4 push 0x00
    Push(c, 0x0u);  // 0061ABB6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061ABBE);  // 0061ABB8 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0061ABBE mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0061ABC3 add esp, 0x18
    if (c.eax != 0) {  // 0061ABC8 jz 0x0061ABCF
        c.ecx = c.eax + 0x4u;  // 0061ABCA lea ecx, [eax+0x04]
        goto loc_0061ABD1;  // 0061ABCD jmp 0x0061ABD1
    }
    c.ecx = 0u;  // 0061ABCF xor ecx, ecx
loc_0061ABD1:
    c.eax = 0x15A0EF0u;  // 0061ABD1 mov eax, 0x15A0EF0
    Push(c, c.eax);  // 0061ABD6 push eax
    Push(c, c.ecx);  // 0061ABD7 push ecx
    c.ecx = R32(c.ecx);  // 0061ABD8 mov ecx, [ecx]
    c.eax = c.esp;  // 0061ABDA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0061ABDC mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0061ABE0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0061ABE7);  // 0061ABE2 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0061ABE7 add esp, 0x04
    c.ecx = c.esp;  // 0061ABEA mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0061ABEC mov [esp+0x14], esp
    Push(c, 0x80F338u);  // 0061ABF0 push 0x80F338
    CallAt(c, 0x0011EB50, 0x0061ABFA);  // 0061ABF5 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0061ABFA lea edx, [esp+0x14]
    Push(c, c.edx);  // 0061ABFE push edx
    CallAt(c, 0x001AA3B0, 0x0061AC04);  // 0061ABFF call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 0061AC04 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 0061AC0A mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 0061AC10 push eax
    Push(c, c.ecx);  // 0061AC11 push ecx
    CallAt(c, R32(0x922618u), 0x0061AC18);  // 0061AC12 call [0x00922618]
    c.eax = R32(0x921F04u);  // 0061AC18 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0061AC1D add esp, 0x10
    if (c.eax != 0) {  // 0061AC22 jz 0x0061AC29
        c.ecx = c.eax + 0x4u;  // 0061AC24 lea ecx, [eax+0x04]
        goto loc_0061AC2B;  // 0061AC27 jmp 0x0061AC2B
    }
    c.ecx = 0u;  // 0061AC29 xor ecx, ecx
loc_0061AC2B:
    c.edx = R32(c.ecx);  // 0061AC2B mov edx, [ecx]
    Push(c, c.ecx);  // 0061AC2D push ecx
    c.eax = c.esp;  // 0061AC2E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0061AC30 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0061AC34 mov [eax], edx
    CallAt(c, 0x00612FA0, 0x0061AC3B);  // 0061AC36 call 0x00612FA0
    c.eax = R32(0x921F04u);  // 0061AC3B mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0061AC40 add esp, 0x04
    if (c.eax != 0) {  // 0061AC45 jz 0x0061AC4C
        c.eax = c.eax + 0x4u;  // 0061AC47 add eax, 0x04
        goto loc_0061AC4E;  // 0061AC4A jmp 0x0061AC4E
    }
    c.eax = 0u;  // 0061AC4C xor eax, eax
loc_0061AC4E:
    c.esi = R32(c.eax);  // 0061AC4E mov esi, [eax]
    Push(c, 0xCu);  // 0061AC50 push 0x0C
    CallAt(c, R32(0x922928u), 0x0061AC58);  // 0061AC52 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061AC58 add esp, 0x04
    if (c.eax != 0) {  // 0061AC5D jz 0x0061AC71
        W32(c.eax, 0x7F5BA0u);  // 0061AC5F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x605D20u);  // 0061AC65 mov dword ptr [eax+0x04], 0x605D20
        W32(c.eax + 0x8u, c.esi);  // 0061AC6C mov [eax+0x08], esi
        goto loc_0061AC73;  // 0061AC6F jmp 0x0061AC73
    }
    c.eax = 0u;  // 0061AC71 xor eax, eax
loc_0061AC73:
    Push(c, 0x0u);  // 0061AC73 push 0x00
    Push(c, c.eax);  // 0061AC75 push eax
    Push(c, c.esi);  // 0061AC76 push esi
    Push(c, 0x0u);  // 0061AC77 push 0x00
    Push(c, 0x0u);  // 0061AC79 push 0x00
    Push(c, 0x0u);  // 0061AC7B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061AC83);  // 0061AC7D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0061AC83 add esp, 0x18
    Push(c, 0x80E2A0u);  // 0061AC86 push 0x80E2A0
    c.ecx = c.esp + 0x14u;  // 0061AC8B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061AC94);  // 0061AC8F call 0x0011EB50
    Push(c, 0x0u);  // 0061AC94 push 0x00
    Push(c, 0x0u);  // 0061AC96 push 0x00
    Push(c, 0x0u);  // 0061AC98 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0061AC9A lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0061AC9E push 0xD786B4C
    Push(c, c.eax);  // 0061ACA3 push eax
    W32(c.esp + 0x90u, 0x2u);  // 0061ACA4 mov dword ptr [esp+0x90], 0x02
    CallAt(c, R32(0x9221C4u), 0x0061ACB5);  // 0061ACAF call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 0061ACB5 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 0061ACBB mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 0061ACC1 push ecx
    Push(c, c.eax);  // 0061ACC2 push eax
    CallAt(c, R32(0x92252Cu), 0x0061ACC9);  // 0061ACC3 call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 0061ACC9 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 0061ACCC lea ecx, [esp+0x10]
    W32(c.esp + 0x7Cu, c.edi);  // 0061ACD0 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x0061ACD9);  // 0061ACD4 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 0061ACD9 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0061ACE3);  // 0061ACDE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0061ACE3 add esp, 0x04
    Push(c, 0x80E27Cu);  // 0061ACE6 push 0x80E27C
    c.ecx = c.esp + 0x14u;  // 0061ACEB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061ACF4);  // 0061ACEF call 0x0011EB50
    Push(c, 0x0u);  // 0061ACF4 push 0x00
    Push(c, 0x0u);  // 0061ACF6 push 0x00
    Push(c, 0x0u);  // 0061ACF8 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0061ACFA lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0061ACFE push 0xD786B4C
    Push(c, c.edx);  // 0061AD03 push edx
    W32(c.esp + 0x90u, 0x3u);  // 0061AD04 mov dword ptr [esp+0x90], 0x03
    CallAt(c, R32(0x9221C4u), 0x0061AD15);  // 0061AD0F call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 0061AD15 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 0061AD1B mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 0061AD21 push ecx
    Push(c, c.eax);  // 0061AD22 push eax
    CallAt(c, R32(0x92252Cu), 0x0061AD29);  // 0061AD23 call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 0061AD29 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 0061AD2C lea ecx, [esp+0x10]
    W32(c.esp + 0x7Cu, c.edi);  // 0061AD30 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x0061AD39);  // 0061AD34 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 0061AD39 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0061AD43);  // 0061AD3E call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0061AD43 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0061AD48 add esp, 0x04
    if (c.eax != 0) {  // 0061AD4D jz 0x0061AD54
        c.esi = c.eax + 0x4u;  // 0061AD4F lea esi, [eax+0x04]
        goto loc_0061AD56;  // 0061AD52 jmp 0x0061AD56
    }
    c.esi = 0u;  // 0061AD54 xor esi, esi
loc_0061AD56:
    c.edx = c.esp + 0x10u;  // 0061AD56 lea edx, [esp+0x10]
    Push(c, 0x80E258u);  // 0061AD5A push 0x80E258
    Push(c, c.edx);  // 0061AD5F push edx
    CallAt(c, 0x0011D890, 0x0061AD65);  // 0061AD60 call 0x0011D890
    c.eax = R32(c.eax);  // 0061AD65 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0061AD67 mov ecx, [esi]
    Push(c, c.eax);  // 0061AD69 push eax
    Push(c, c.ecx);  // 0061AD6A push ecx
    CallAt(c, R32(0x9221A4u), 0x0061AD71);  // 0061AD6B call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 0061AD71 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0061AD7B);  // 0061AD76 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0061AD7B mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 0061AD80 add esp, 0x14
    if (c.eax != 0) {  // 0061AD85 jz 0x0061AD8C
        c.esi = c.eax + 0x4u;  // 0061AD87 lea esi, [eax+0x04]
        goto loc_0061AD8E;  // 0061AD8A jmp 0x0061AD8E
    }
    c.esi = 0u;  // 0061AD8C xor esi, esi
loc_0061AD8E:
    c.eax = c.esp + 0x10u;  // 0061AD8E lea eax, [esp+0x10]
    Push(c, 0x80E234u);  // 0061AD92 push 0x80E234
    Push(c, c.eax);  // 0061AD97 push eax
    CallAt(c, 0x0011D890, 0x0061AD9D);  // 0061AD98 call 0x0011D890
    c.eax = R32(c.eax);  // 0061AD9D mov eax, [eax]
    c.ecx = R32(c.esi);  // 0061AD9F mov ecx, [esi]
    Push(c, c.eax);  // 0061ADA1 push eax
    Push(c, c.ecx);  // 0061ADA2 push ecx
    CallAt(c, R32(0x9221A4u), 0x0061ADA9);  // 0061ADA3 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 0061ADA9 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0061ADB3);  // 0061ADAE call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0061ADB3 add esp, 0x14
    Push(c, 0x80E214u);  // 0061ADB6 push 0x80E214
    c.ecx = c.esp + 0x14u;  // 0061ADBB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061ADC4);  // 0061ADBF call 0x0011EB50
    Push(c, 0x0u);  // 0061ADC4 push 0x00
    Push(c, 0x0u);  // 0061ADC6 push 0x00
    Push(c, 0x0u);  // 0061ADC8 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0061ADCA lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0061ADCE push 0xD786B4C
    Push(c, c.ecx);  // 0061ADD3 push ecx
    W32(c.esp + 0x90u, 0x4u);  // 0061ADD4 mov dword ptr [esp+0x90], 0x04
    CallAt(c, R32(0x9221C4u), 0x0061ADE5);  // 0061ADDF call [0x009221C4]
    c.edx = R32(0x921F04u);  // 0061ADE5 mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x7F8u);  // 0061ADEB mov ecx, [edx+0x7F8]
    Push(c, c.ecx);  // 0061ADF1 push ecx
    Push(c, c.eax);  // 0061ADF2 push eax
    CallAt(c, R32(0x92252Cu), 0x0061ADF9);  // 0061ADF3 call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 0061ADF9 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 0061ADFC lea ecx, [esp+0x10]
    W32(c.esp + 0x7Cu, c.edi);  // 0061AE00 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x0061AE09);  // 0061AE04 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 0061AE09 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0061AE13);  // 0061AE0E call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0061AE13 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0061AE18 add esp, 0x04
    if (c.eax != 0) {  // 0061AE1D jz 0x0061AE24
        c.esi = c.eax + 0x4u;  // 0061AE1F lea esi, [eax+0x04]
        goto loc_0061AE26;  // 0061AE22 jmp 0x0061AE26
    }
    c.esi = 0u;  // 0061AE24 xor esi, esi
loc_0061AE26:
    c.eax = c.esp + 0x10u;  // 0061AE26 lea eax, [esp+0x10]
    Push(c, 0x80E1E0u);  // 0061AE2A push 0x80E1E0
    Push(c, c.eax);  // 0061AE2F push eax
    CallAt(c, 0x0011D890, 0x0061AE35);  // 0061AE30 call 0x0011D890
    c.eax = R32(c.eax);  // 0061AE35 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0061AE37 mov ecx, [esi]
    Push(c, c.eax);  // 0061AE39 push eax
    Push(c, c.ecx);  // 0061AE3A push ecx
    CallAt(c, R32(0x9221A4u), 0x0061AE41);  // 0061AE3B call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 0061AE41 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0061AE4B);  // 0061AE46 call 0x0011E4F0
    c.esi = R32(0x921F04u);  // 0061AE4B mov esi, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 0061AE51 add esp, 0x14
    if (c.esi != 0) {  // 0061AE56 jz 0x0061AE5D
        c.esi = c.esi + 0x4u;  // 0061AE58 add esi, 0x04
        goto loc_0061AE5F;  // 0061AE5B jmp 0x0061AE5F
    }
    c.esi = 0u;  // 0061AE5D xor esi, esi
loc_0061AE5F:
    c.ecx = c.esp + 0x10u;  // 0061AE5F lea ecx, [esp+0x10]
    Push(c, 0x80E1BCu);  // 0061AE63 push 0x80E1BC
    Push(c, c.ecx);  // 0061AE68 push ecx
    CallAt(c, 0x0011D890, 0x0061AE6E);  // 0061AE69 call 0x0011D890
    c.eax = R32(c.eax);  // 0061AE6E mov eax, [eax]
    c.ecx = R32(c.esi);  // 0061AE70 mov ecx, [esi]
    Push(c, c.eax);  // 0061AE72 push eax
    Push(c, c.ecx);  // 0061AE73 push ecx
    CallAt(c, R32(0x9221A4u), 0x0061AE7A);  // 0061AE74 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 0061AE7A push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0061AE84);  // 0061AE7F call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0061AE84 add esp, 0x14
    Push(c, 0x80E19Cu);  // 0061AE87 push 0x80E19C
    c.ecx = c.esp + 0x14u;  // 0061AE8C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061AE95);  // 0061AE90 call 0x0011EB50
    Push(c, 0x0u);  // 0061AE95 push 0x00
    Push(c, 0x0u);  // 0061AE97 push 0x00
    Push(c, 0x0u);  // 0061AE99 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0061AE9B lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0061AE9F push 0xD786B4C
    Push(c, c.edx);  // 0061AEA4 push edx
    W32(c.esp + 0x90u, 0x5u);  // 0061AEA5 mov dword ptr [esp+0x90], 0x05
    CallAt(c, R32(0x9221C4u), 0x0061AEB6);  // 0061AEB0 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 0061AEB6 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 0061AEBC mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 0061AEC2 push ecx
    Push(c, c.eax);  // 0061AEC3 push eax
    CallAt(c, R32(0x92252Cu), 0x0061AECA);  // 0061AEC4 call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 0061AECA add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 0061AECD lea ecx, [esp+0x10]
    W32(c.esp + 0x7Cu, c.edi);  // 0061AED1 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x0061AEDA);  // 0061AED5 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 0061AEDA push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0061AEE4);  // 0061AEDF call 0x0011E4F0
    Push(c, 0x3F800000u);  // 0061AEE4 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0061AEEE);  // 0061AEE9 call 0x0011E4F0
    c.edx = R32(0x921F04u);  // 0061AEEE mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0061AEF4 mov eax, [edx+0x880]
    Push(c, c.eax);  // 0061AEFA push eax
    CallAt(c, R32(0x92250Cu), 0x0061AF01);  // 0061AEFB call [0x0092250C]
    c.esp = c.esp + 0xCu;  // 0061AF01 add esp, 0x0C
    Push(c, 0x80FA88u);  // 0061AF04 push 0x80FA88
    c.ecx = c.esp + 0x14u;  // 0061AF09 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061AF12);  // 0061AF0D call 0x0011EB50
    Push(c, 0x0u);  // 0061AF12 push 0x00
    Push(c, 0x0u);  // 0061AF14 push 0x00
    Push(c, 0x0u);  // 0061AF16 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0061AF18 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0061AF1C push 0xD786B4C
    Push(c, c.eax);  // 0061AF21 push eax
    W32(c.esp + 0x90u, 0x6u);  // 0061AF22 mov dword ptr [esp+0x90], 0x06
    CallAt(c, R32(0x9221C4u), 0x0061AF33);  // 0061AF2D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061AF33 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0061AF36 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0061AF3A mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 0061AF3C mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x0061AF45);  // 0061AF40 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061AF45 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0061AF4A mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 0061AF50 mov eax, [eax+0x880]
    Push(c, c.ecx);  // 0061AF56 push ecx
    Push(c, c.eax);  // 0061AF57 push eax
    CallAt(c, R32(0x92268Cu), 0x0061AF5E);  // 0061AF58 call [0x0092268C]
    c.ecx = c.esp + 0x4Cu;  // 0061AF5E lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 0061AF62 push esi
    Push(c, c.ecx);  // 0061AF63 push ecx
    CallAt(c, R32(0x922BA0u), 0x0061AF6A);  // 0061AF64 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0061AF6A mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 0061AF6C mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061AF70 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0061AF73 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061AF77 mov edx, [eax+0x08]
    c.eax = c.esp + 0x60u;  // 0061AF7A lea eax, [esp+0x60]
    Push(c, c.esi);  // 0061AF7E push esi
    Push(c, c.eax);  // 0061AF7F push eax
    W32(c.esp + 0x34u, c.edx);  // 0061AF80 mov [esp+0x34], edx
    CallAt(c, R32(0x922B20u), 0x0061AF8A);  // 0061AF84 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061AF8A mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0061AF8C mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061AF90 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0061AF93 mov ecx, [0x00921F04]
    W32(c.esp + 0x3Cu, c.edx);  // 0061AF99 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0061AF9D mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0061AFA0 push 0x01
    W32(c.esp + 0x44u, c.eax);  // 0061AFA2 mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0x880u);  // 0061AFA6 mov eax, [ecx+0x880]
    c.edx = c.esp + 0x30u;  // 0061AFAC lea edx, [esp+0x30]
    Push(c, c.edx);  // 0061AFB0 push edx
    c.ecx = c.esp + 0x40u;  // 0061AFB1 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0061AFB5 push ecx
    Push(c, c.eax);  // 0061AFB6 push eax
    CallAt(c, R32(0x9226F8u), 0x0061AFBD);  // 0061AFB7 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 0061AFBD mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0061AFC3 mov eax, [edx+0x854]
    Push(c, c.eax);  // 0061AFC9 push eax
    CallAt(c, R32(0x92250Cu), 0x0061AFD0);  // 0061AFCA call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 0061AFD0 add esp, 0x2C
    Push(c, 0x80FA74u);  // 0061AFD3 push 0x80FA74
    c.ecx = c.esp + 0x14u;  // 0061AFD8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061AFE1);  // 0061AFDC call 0x0011EB50
    Push(c, 0x0u);  // 0061AFE1 push 0x00
    Push(c, 0x0u);  // 0061AFE3 push 0x00
    Push(c, 0x0u);  // 0061AFE5 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0061AFE7 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0061AFEB push 0xD786B4C
    Push(c, c.eax);  // 0061AFF0 push eax
    W32(c.esp + 0x90u, 0x7u);  // 0061AFF1 mov dword ptr [esp+0x90], 0x07
    CallAt(c, R32(0x9221C4u), 0x0061B002);  // 0061AFFC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061B002 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0061B005 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0061B009 mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 0061B00B mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x0061B014);  // 0061B00F call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061B014 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0061B019 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x854u);  // 0061B01F mov eax, [eax+0x854]
    Push(c, c.ecx);  // 0061B025 push ecx
    Push(c, c.eax);  // 0061B026 push eax
    CallAt(c, R32(0x92268Cu), 0x0061B02D);  // 0061B027 call [0x0092268C]
    c.ecx = c.esp + 0x58u;  // 0061B02D lea ecx, [esp+0x58]
    Push(c, c.esi);  // 0061B031 push esi
    Push(c, c.ecx);  // 0061B032 push ecx
    CallAt(c, R32(0x922BA0u), 0x0061B039);  // 0061B033 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0061B039 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0061B03B mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061B03F mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0061B042 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061B046 mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 0061B049 lea eax, [esp+0x54]
    Push(c, c.esi);  // 0061B04D push esi
    Push(c, c.eax);  // 0061B04E push eax
    W32(c.esp + 0x40u, c.edx);  // 0061B04F mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x0061B059);  // 0061B053 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061B059 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0061B05B mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061B05F mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0061B062 mov ecx, [0x00921F04]
    W32(c.esp + 0x30u, c.edx);  // 0061B068 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0061B06C mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0061B06F push 0x01
    W32(c.esp + 0x38u, c.eax);  // 0061B071 mov [esp+0x38], eax
    c.eax = R32(c.ecx + 0x854u);  // 0061B075 mov eax, [ecx+0x854]
    c.edx = c.esp + 0x3Cu;  // 0061B07B lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0061B07F push edx
    c.ecx = c.esp + 0x34u;  // 0061B080 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0061B084 push ecx
    Push(c, c.eax);  // 0061B085 push eax
    CallAt(c, R32(0x9226F8u), 0x0061B08C);  // 0061B086 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 0061B08C mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 0061B092 mov eax, [edx+0x960]
    Push(c, c.eax);  // 0061B098 push eax
    CallAt(c, R32(0x92250Cu), 0x0061B09F);  // 0061B099 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 0061B09F add esp, 0x2C
    Push(c, 0x80FA60u);  // 0061B0A2 push 0x80FA60
    c.ecx = c.esp + 0x14u;  // 0061B0A7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061B0B0);  // 0061B0AB call 0x0011EB50
    W32(c.esp + 0x7Cu, 0x8u);  // 0061B0B0 mov dword ptr [esp+0x7C], 0x08
    Push(c, 0x0u);  // 0061B0B8 push 0x00
    Push(c, 0x0u);  // 0061B0BA push 0x00
    Push(c, 0x0u);  // 0061B0BC push 0x00
    c.eax = c.esp + 0x1Cu;  // 0061B0BE lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0061B0C2 push 0xD786B4C
    Push(c, c.eax);  // 0061B0C7 push eax
    CallAt(c, R32(0x9221C4u), 0x0061B0CE);  // 0061B0C8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061B0CE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0061B0D1 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0061B0D5 mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 0061B0D7 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x0061B0E0);  // 0061B0DB call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061B0E0 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0061B0E5 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x960u);  // 0061B0EB mov eax, [eax+0x960]
    Push(c, c.ecx);  // 0061B0F1 push ecx
    Push(c, c.eax);  // 0061B0F2 push eax
    CallAt(c, R32(0x92268Cu), 0x0061B0F9);  // 0061B0F3 call [0x0092268C]
    c.ecx = c.esp + 0x58u;  // 0061B0F9 lea ecx, [esp+0x58]
    Push(c, c.esi);  // 0061B0FD push esi
    Push(c, c.ecx);  // 0061B0FE push ecx
    CallAt(c, R32(0x922BA0u), 0x0061B105);  // 0061B0FF call [0x00922BA0]
    c.edx = R32(c.eax);  // 0061B105 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0061B107 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061B10B mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0061B10E mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061B112 mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 0061B115 lea eax, [esp+0x54]
    Push(c, c.esi);  // 0061B119 push esi
    Push(c, c.eax);  // 0061B11A push eax
    W32(c.esp + 0x40u, c.edx);  // 0061B11B mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x0061B125);  // 0061B11F call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061B125 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0061B127 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061B12B mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0061B12E mov ecx, [0x00921F04]
    W32(c.esp + 0x30u, c.edx);  // 0061B134 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0061B138 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0061B13B push 0x01
    W32(c.esp + 0x38u, c.eax);  // 0061B13D mov [esp+0x38], eax
    c.eax = R32(c.ecx + 0x960u);  // 0061B141 mov eax, [ecx+0x960]
    c.edx = c.esp + 0x3Cu;  // 0061B147 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0061B14B push edx
    c.ecx = c.esp + 0x34u;  // 0061B14C lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0061B150 push ecx
    Push(c, c.eax);  // 0061B151 push eax
    CallAt(c, R32(0x9226F8u), 0x0061B158);  // 0061B152 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 0061B158 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 0061B15E mov eax, [edx+0x95C]
    Push(c, c.eax);  // 0061B164 push eax
    CallAt(c, R32(0x92250Cu), 0x0061B16B);  // 0061B165 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 0061B16B add esp, 0x2C
    Push(c, 0x80FA4Cu);  // 0061B16E push 0x80FA4C
    c.ecx = c.esp + 0x14u;  // 0061B173 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061B17C);  // 0061B177 call 0x0011EB50
    Push(c, 0x0u);  // 0061B17C push 0x00
    Push(c, 0x0u);  // 0061B17E push 0x00
    Push(c, 0x0u);  // 0061B180 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0061B182 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0061B186 push 0xD786B4C
    Push(c, c.eax);  // 0061B18B push eax
    W32(c.esp + 0x90u, 0x9u);  // 0061B18C mov dword ptr [esp+0x90], 0x09
    CallAt(c, R32(0x9221C4u), 0x0061B19D);  // 0061B197 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061B19D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0061B1A0 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0061B1A4 mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 0061B1A6 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x0061B1AF);  // 0061B1AA call 0x0011D640
    c.ecx = c.esp + 0x50u;  // 0061B1AF lea ecx, [esp+0x50]
    Push(c, c.esi);  // 0061B1B3 push esi
    Push(c, c.ecx);  // 0061B1B4 push ecx
    CallAt(c, R32(0x922BA0u), 0x0061B1BB);  // 0061B1B5 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0061B1BB mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0061B1BD mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061B1C1 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0061B1C4 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061B1C8 mov edx, [eax+0x08]
    Push(c, c.esi);  // 0061B1CB push esi
    c.eax = c.esp + 0x50u;  // 0061B1CC lea eax, [esp+0x50]
    W32(c.esp + 0x34u, c.edx);  // 0061B1D0 mov [esp+0x34], edx
    Push(c, c.eax);  // 0061B1D4 push eax
    CallAt(c, R32(0x922B20u), 0x0061B1DB);  // 0061B1D5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061B1DB mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0061B1DD mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061B1E1 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0061B1E4 mov ecx, [0x00921F04]
    W32(c.esp + 0x28u, c.edx);  // 0061B1EA mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0061B1EE mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0061B1F1 push 0x01
    W32(c.esp + 0x30u, c.eax);  // 0061B1F3 mov [esp+0x30], eax
    c.eax = R32(c.ecx + 0x95Cu);  // 0061B1F7 mov eax, [ecx+0x95C]
    c.edx = c.esp + 0x34u;  // 0061B1FD lea edx, [esp+0x34]
    Push(c, c.edx);  // 0061B201 push edx
    c.ecx = c.esp + 0x2Cu;  // 0061B202 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0061B206 push ecx
    Push(c, c.eax);  // 0061B207 push eax
    CallAt(c, R32(0x9226F8u), 0x0061B20E);  // 0061B208 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 0061B20E mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 0061B214 mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 0061B21A push eax
    CallAt(c, R32(0x92250Cu), 0x0061B221);  // 0061B21B call [0x0092250C]
    c.esp = c.esp + 0x24u;  // 0061B221 add esp, 0x24
    Push(c, 0x80FA4Cu);  // 0061B224 push 0x80FA4C
    c.ecx = c.esp + 0x14u;  // 0061B229 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061B232);  // 0061B22D call 0x0011EB50
    Push(c, 0x0u);  // 0061B232 push 0x00
    Push(c, 0x0u);  // 0061B234 push 0x00
    Push(c, 0x0u);  // 0061B236 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0061B238 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0061B23C push 0xD786B4C
    Push(c, c.eax);  // 0061B241 push eax
    W32(c.esp + 0x90u, 0xAu);  // 0061B242 mov dword ptr [esp+0x90], 0x0A
    CallAt(c, R32(0x9221C4u), 0x0061B253);  // 0061B24D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061B253 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0061B256 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0061B25A mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 0061B25C mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x0061B265);  // 0061B260 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061B265 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0061B26A mov ecx, [eax+0x7F8]
    c.edx = R32(c.eax + 0x8B8u);  // 0061B270 mov edx, [eax+0x8B8]
    Push(c, c.ecx);  // 0061B276 push ecx
    Push(c, c.edx);  // 0061B277 push edx
    CallAt(c, R32(0x92268Cu), 0x0061B27E);  // 0061B278 call [0x0092268C]
    c.eax = c.esp + 0x64u;  // 0061B27E lea eax, [esp+0x64]
    Push(c, c.esi);  // 0061B282 push esi
    Push(c, c.eax);  // 0061B283 push eax
    CallAt(c, R32(0x922BA0u), 0x0061B28A);  // 0061B284 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0061B28A mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0061B28C mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061B290 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0061B293 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0061B297 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x78u;  // 0061B29A lea ecx, [esp+0x78]
    Push(c, c.esi);  // 0061B29E push esi
    Push(c, c.ecx);  // 0061B29F push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 0061B2A0 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x0061B2AA);  // 0061B2A4 call [0x00922B20]
    c.edx = R32(c.eax);  // 0061B2AA mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 0061B2AC mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061B2B0 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0061B2B3 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061B2B7 mov edx, [eax+0x08]
    Push(c, 0x1u);  // 0061B2BA push 0x01
    W32(c.esp + 0x5Cu, c.edx);  // 0061B2BC mov [esp+0x5C], edx
    c.edx = R32(0x921F04u);  // 0061B2C0 mov edx, [0x00921F04]
    c.eax = c.esp + 0x48u;  // 0061B2C6 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0061B2CA push eax
    c.eax = R32(c.edx + 0x8B8u);  // 0061B2CB mov eax, [edx+0x8B8]
    c.ecx = c.esp + 0x58u;  // 0061B2D1 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0061B2D5 push ecx
    Push(c, c.eax);  // 0061B2D6 push eax
    CallAt(c, R32(0x9226F8u), 0x0061B2DD);  // 0061B2D7 call [0x009226F8]
    c.ecx = R32(c.esp + 0x9Cu);  // 0061B2DD mov ecx, [esp+0x9C]
    c.esp = c.esp + 0x28u;  // 0061B2E4 add esp, 0x28
    c.edi = Pop(c);  // 0061B2E7 pop edi
    c.esi = Pop(c);  // 0061B2E8 pop esi
    c.ebp = Pop(c);  // 0061B2E9 pop ebp
    W32(c.fs_base, c.ecx);  // 0061B2EA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061B2F1 pop ebx
    c.esp = c.esp + 0x70u;  // 0061B2F2 add esp, 0x70
    return Ret(c);  // 0061B2F5 ret
}

// BroLvl_pianlupo_Ev3FenceKick_2 (0061D170): calls the script interface's GScr_GetNode ("targetname", "ev3_fence1_kick_node"), the script interface's ScrEnt_GetOrigin, the script interface's ScrPathNode_GetOrigin, the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin, the script interface's ScrPathNode_GetOrigin, the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin, the script interface's ScrPathNode_GetOrigin, the script interface's Scr_Distance, the script interface's ScrSentient_GetFloat_18, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_03_KeepMoving"), ScrWait_NotifyName ("goal"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_SetGoalEntity, the script interface's ScrSentient_SetFloat_18, the script interface's ScrSentient_GetFloat_18, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_SetGoalEntity, the script interface's ScrSentient_SetFloat_18, the script interface's ScrSentient_GetFloat_18, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), ScrObj_GetVec3_AC0, ScrObj_GetVec3_AB8, the script interface's GScr_AnimScriptedNoNotify, Scr_StartThreadFunctor1, Scr_WaitTill, the script interface's GScr_SetGoalEntity, the script interface's ScrSentient_SetFloat_18, Scr_StartThreadFunctor1, Scr_HashName ("gate kick done"), the script interface's Scr_QueueNotify, the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_MVT_05_MoveIn"), Scr_Wait, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_SetGoalEntity, Scr_Wait, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_SetGoalEntity, Scr_Wait, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_SetGoalEntity (notify hashes 0xFFFFFFFF, 0x40800000, 0x54E3B2B6, 0x40A00000); sets to 1 the bytes +0xA0, +0x18, +0x20, +0x1C of an object it holds (the level object for a notify); threads of BroLvl_piano_lupo_Ev3FenceKick; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev3FenceKick_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 0061D170 push 0xFFFFFFFF
    Push(c, 0x354B41u);  // 0061D172 push 0x354B41
    c.eax = R32(c.fs_base);  // 0061D177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061D17D push eax
    W32(c.fs_base, c.esp);  // 0061D17E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x7Cu;  // 0061D185 sub esp, 0x7C
    Push(c, c.ebx);  // 0061D188 push ebx
    Push(c, c.esi);  // 0061D189 push esi
    Push(c, c.edi);  // 0061D18A push edi
    Push(c, 0x82DDA8u);  // 0061D18B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0061D190 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061D199);  // 0061D194 call 0x0011EB50
    c.ebx = 0u;  // 0061D199 xor ebx, ebx
    Push(c, 0x8101C4u);  // 0061D19B push 0x8101C4
    c.ecx = c.esp + 0x14u;  // 0061D1A0 lea ecx, [esp+0x14]
    W32(c.esp + 0x94u, c.ebx);  // 0061D1A4 mov [esp+0x94], ebx
    CallAt(c, 0x0011EB50, 0x0061D1B0);  // 0061D1AB call 0x0011EB50
    Push(c, c.ebx);  // 0061D1B0 push ebx
    Push(c, c.ebx);  // 0061D1B1 push ebx
    c.eax = c.esp + 0x1Cu;  // 0061D1B2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0061D1B6 push eax
    c.ecx = c.esp + 0x1Cu;  // 0061D1B7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0061D1BB push ecx
    W8(c.esp + 0xA0u, uint8_t(0x1u));  // 0061D1BC mov byte ptr [esp+0xA0], 0x01
    CallAt(c, R32(0x9221CCu), 0x0061D1CA);  // 0061D1C4 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061D1CA add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 0061D1D0 mov [esp+0x0C], eax
    if (ua == ub) {  // 0061D1D4 jnz 0x0061D1DA
        W32(c.esp + 0xCu, c.ebx);  // 0061D1D6 mov [esp+0x0C], ebx
    }
    c.ecx = c.esp + 0x10u;  // 0061D1DA lea ecx, [esp+0x10]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 0061D1DE mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011D640, 0x0061D1EA);  // 0061D1E5 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0061D1EA lea ecx, [esp+0x14]
    W32(c.esp + 0x90u, 0xFFFFFFFFu);  // 0061D1EE mov dword ptr [esp+0x90], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061D1FE);  // 0061D1F9 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0061D1FE mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0061D204 mov eax, [edx+0x880]
    Push(c, c.eax);  // 0061D20A push eax
    c.ecx = c.esp + 0x5Cu;  // 0061D20B lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0061D20F push ecx
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0061D210 mov byte ptr [esp+0x20], bl
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0061D214 mov byte ptr [esp+0x28], bl
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0061D218 mov byte ptr [esp+0x24], bl
    CallAt(c, R32(0x922B20u), 0x0061D222);  // 0061D21C call [0x00922B20]
    c.edx = R32(c.eax);  // 0061D222 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0061D224 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061D228 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0061D22B mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061D22F mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0061D232 mov eax, [esp+0x14]
    Push(c, c.eax);  // 0061D236 push eax
    c.ecx = c.esp + 0x70u;  // 0061D237 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0061D23B push ecx
    W32(c.esp + 0x40u, c.edx);  // 0061D23C mov [esp+0x40], edx
    CallAt(c, R32(0x922AB8u), 0x0061D246);  // 0061D240 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0061D246 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0061D248 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061D24C mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0061D24F mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061D253 mov edx, [eax+0x08]
    c.eax = c.esp + 0x38u;  // 0061D256 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0061D25A push eax
    c.ecx = c.esp + 0x48u;  // 0061D25B lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0061D25F push ecx
    W32(c.esp + 0x54u, c.edx);  // 0061D260 mov [esp+0x54], edx
    CallAt(c, R32(0x922268u), 0x0061D26A);  // 0061D264 call [0x00922268]
    c.edx = R32(0x921F04u);  // 0061D26A mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0061D270 mov eax, [edx+0x854]
    Push(c, c.eax);  // 0061D276 push eax
    c.ecx = c.esp + 0x80u;  // 0061D277 lea ecx, [esp+0x80]
    FstpF(c, c.esp + 0x30u);  // 0061D27E fstp [esp+0x30]
    Push(c, c.ecx);  // 0061D282 push ecx
    CallAt(c, R32(0x922B20u), 0x0061D289);  // 0061D283 call [0x00922B20]
    c.edx = R32(c.eax);  // 0061D289 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 0061D28B mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061D28F mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0061D292 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061D296 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 0061D299 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 0061D29D push eax
    c.ecx = c.esp + 0x7Cu;  // 0061D29E lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0061D2A2 push ecx
    W32(c.esp + 0x64u, c.edx);  // 0061D2A3 mov [esp+0x64], edx
    CallAt(c, R32(0x922AB8u), 0x0061D2AD);  // 0061D2A7 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0061D2AD mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 0061D2AF mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061D2B3 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0061D2B6 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061D2BA mov edx, [eax+0x08]
    c.eax = c.esp + 0x5Cu;  // 0061D2BD lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0061D2C1 push eax
    c.ecx = c.esp + 0x54u;  // 0061D2C2 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0061D2C6 push ecx
    W32(c.esp + 0x60u, c.edx);  // 0061D2C7 mov [esp+0x60], edx
    CallAt(c, R32(0x922268u), 0x0061D2D1);  // 0061D2CB call [0x00922268]
    c.edx = R32(0x921F04u);  // 0061D2D1 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 0061D2D7 mov eax, [edx+0x960]
    Push(c, c.eax);  // 0061D2DD push eax
    c.ecx = c.esp + 0x98u;  // 0061D2DE lea ecx, [esp+0x98]
    FstpF(c, c.esp + 0x44u);  // 0061D2E5 fstp [esp+0x44]
    Push(c, c.ecx);  // 0061D2E9 push ecx
    CallAt(c, R32(0x922B20u), 0x0061D2F0);  // 0061D2EA call [0x00922B20]
    c.edx = R32(c.eax);  // 0061D2F0 mov edx, [eax]
    W32(c.esp + 0x6Cu, c.edx);  // 0061D2F2 mov [esp+0x6C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061D2F6 mov ecx, [eax+0x04]
    W32(c.esp + 0x70u, c.ecx);  // 0061D2F9 mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061D2FD mov edx, [eax+0x08]
    W32(c.esp + 0x74u, c.edx);  // 0061D300 mov [esp+0x74], edx
    c.eax = R32(c.esp + 0x44u);  // 0061D304 mov eax, [esp+0x44]
    Push(c, c.eax);  // 0061D308 push eax
    c.ecx = c.esp + 0x94u;  // 0061D309 lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 0061D310 push ecx
    CallAt(c, R32(0x922AB8u), 0x0061D317);  // 0061D311 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0061D317 mov edx, [eax]
    W32(c.esp + 0x68u, c.edx);  // 0061D319 mov [esp+0x68], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061D31D mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.ecx);  // 0061D320 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061D324 mov edx, [eax+0x08]
    c.esp = c.esp + 0x40u;  // 0061D327 add esp, 0x40
    c.eax = c.esp + 0x34u;  // 0061D32A lea eax, [esp+0x34]
    Push(c, c.eax);  // 0061D32E push eax
    c.ecx = c.esp + 0x2Cu;  // 0061D32F lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0061D333 push ecx
    W32(c.esp + 0x38u, c.edx);  // 0061D334 mov [esp+0x38], edx
    CallAt(c, R32(0x922268u), 0x0061D33E);  // 0061D338 call [0x00922268]
    c.ecx = R32(c.esp + 0x1Cu);  // 0061D33E mov ecx, [esp+0x1C]
    LoadSS(c, 2, R32(0x7F7BF8u));  // 0061D342 movss xmm2, dword ptr [0x007F7BF8]
    W32(c.esp + 0x1Cu, c.ecx);  // 0061D34A mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0061D34E movss xmm0, dword ptr [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 0061D354 add esp, 0x08
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    FstpF(c, c.esp + 0x24u);  // 0061D35A fstp [esp+0x24]
    if (fa > fb) {  // 0061D35E jbe 0x0061D367
        c.eax = 0x1u;  // 0061D360 mov eax, 0x01
        goto loc_0061D369;  // 0061D365 jmp 0x0061D369
    }
    c.eax = 0u;  // 0061D367 xor eax, eax
loc_0061D369:
    c.xmm[0] = X86Xmm{};  // 0061D369 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0061D36C cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0061D373 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0061D377 jnp 0x0061D37E
        W8(c.esp + 0x18u, uint8_t(0x1u));  // 0061D379 mov byte ptr [esp+0x18], 0x01
    }
    c.esi = R32(c.esp + 0x10u);  // 0061D37E mov esi, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 0061D382 mov [esp+0x14], esi
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0061D386 movss xmm1, dword ptr [esp+0x14]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 0061D38F jbe 0x0061D398
        c.eax = 0x1u;  // 0061D391 mov eax, 0x01
        goto loc_0061D39A;  // 0061D396 jmp 0x0061D39A
    }
    c.eax = 0u;  // 0061D398 xor eax, eax
loc_0061D39A:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0061D39A cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0061D3A1 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0061D3A5 jnp 0x0061D3AC
        W8(c.esp + 0x20u, uint8_t(0x1u));  // 0061D3A7 mov byte ptr [esp+0x20], 0x01
    }
    c.edx = R32(c.esp + 0x24u);  // 0061D3AC mov edx, [esp+0x24]
    W32(c.esp + 0x24u, c.edx);  // 0061D3B0 mov [esp+0x24], edx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0061D3B4 movss xmm1, dword ptr [esp+0x24]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 0061D3BD jbe 0x0061D3C6
        c.eax = 0x1u;  // 0061D3BF mov eax, 0x01
        goto loc_0061D3C8;  // 0061D3C4 jmp 0x0061D3C8
    }
    c.eax = 0u;  // 0061D3C6 xor eax, eax
loc_0061D3C8:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0061D3C8 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0061D3CF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0061D3D3 jnp 0x0061D3DA
        W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0061D3D5 mov byte ptr [esp+0x1C], 0x01
    }
    LoadSS(c, 2, R32(0x83F27Cu));  // 0061D3DA movss xmm2, dword ptr [0x0083F27C]
    W32(c.esp + 0x24u, c.ecx);  // 0061D3E2 mov [esp+0x24], ecx
    if (c.xmm[2].f[0] > F(c.esp + 0x24u)) {  // 0061D3EB jbe 0x0061D3F4
        c.eax = 0x1u;  // 0061D3ED mov eax, 0x01
        goto loc_0061D3F6;  // 0061D3F2 jmp 0x0061D3F6
    }
    c.eax = 0u;  // 0061D3F4 xor eax, eax
loc_0061D3F6:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0061D3F6 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0061D3FD lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0061D5BD;  // 0061D401 jnp 0x0061D5BD
    c.edx = R32(0x921F04u);  // 0061D407 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0061D40D mov eax, [edx+0x880]
    Push(c, c.eax);  // 0061D413 push eax
    CallAt(c, R32(0x922DF0u), 0x0061D41A);  // 0061D414 call [0x00922DF0]
    FstpF(c, c.esp + 0x14u);  // 0061D41A fstp [esp+0x14]
    c.ecx = R32(0x921F04u);  // 0061D41E mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x880u);  // 0061D424 mov edx, [ecx+0x880]
    Push(c, 0x40800000u);  // 0061D42A push 0x40800000
    Push(c, c.edx);  // 0061D42F push edx
    CallAt(c, R32(0x922DF4u), 0x0061D436);  // 0061D430 call [0x00922DF4]
    c.eax = R32(0x921F04u);  // 0061D436 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0061D43B mov eax, [eax+0x880]
    c.ecx = c.esp + 0x18u;  // 0061D441 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0061D445 push ecx
    Push(c, c.eax);  // 0061D446 push eax
    CallAt(c, R32(0x922688u), 0x0061D44D);  // 0061D447 call [0x00922688]
    c.esp = c.esp + 0x14u;  // 0061D44D add esp, 0x14
    Push(c, 0x80AAECu);  // 0061D450 push 0x80AAEC
    c.ecx = c.esp + 0x18u;  // 0061D455 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061D45E);  // 0061D459 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0061D45E mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0061D464 mov eax, [edx+0x880]
    Push(c, c.ebx);  // 0061D46A push ebx
    Push(c, c.ebx);  // 0061D46B push ebx
    c.ecx = c.esp + 0x1Cu;  // 0061D46C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0061D470 push ecx
    Push(c, c.eax);  // 0061D471 push eax
    W32(c.esp + 0xA0u, 0x2u);  // 0061D472 mov dword ptr [esp+0xA0], 0x02
    CallAt(c, R32(0x92220Cu), 0x0061D483);  // 0061D47D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0061D483 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0061D486 lea ecx, [esp+0x14]
    W32(c.esp + 0x90u, 0xFFFFFFFFu);  // 0061D48A mov dword ptr [esp+0x90], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061D49A);  // 0061D495 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0061D49A mov edx, [0x00921F04]
    Push(c, 0x83AD18u);  // 0061D4A0 push 0x83AD18
    Push(c, c.ecx);  // 0061D4A5 push ecx
    c.ecx = R32(c.edx + 0x880u);  // 0061D4A6 mov ecx, [edx+0x880]
    c.eax = c.esp;  // 0061D4AC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0061D4AE mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0061D4B2 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0061D4B9);  // 0061D4B4 call 0x0011E750
    c.edx = R32(c.esp + 0x14u);  // 0061D4B9 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0061D4BD push edx
    c.eax = c.esp + 0x70u;  // 0061D4BE lea eax, [esp+0x70]
    Push(c, c.eax);  // 0061D4C2 push eax
    CallAt(c, R32(0x922AC0u), 0x0061D4C9);  // 0061D4C3 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0061D4C9 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0061D4CB mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061D4CF mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 0061D4D2 mov ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edx);  // 0061D4D6 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0061D4DA mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0061D4DD push ecx
    c.edx = c.esp + 0x6Cu;  // 0061D4DE lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0061D4E2 push edx
    W32(c.esp + 0x54u, c.eax);  // 0061D4E3 mov [esp+0x54], eax
    CallAt(c, R32(0x922AB8u), 0x0061D4ED);  // 0061D4E7 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0061D4ED mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0061D4EF mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061D4F3 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0061D4F6 mov ecx, [0x00921F04]
    W32(c.esp + 0x44u, c.edx);  // 0061D4FC mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0061D500 mov eax, [eax+0x08]
    c.edx = R32(0x8C9F44u);  // 0061D503 mov edx, [0x008C9F44]
    Push(c, c.edx);  // 0061D509 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 0061D50A mov [esp+0x4C], eax
    c.eax = R32(c.ecx + 0x880u);  // 0061D50E mov eax, [ecx+0x880]
    c.ecx = c.esp + 0x50u;  // 0061D514 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0061D518 push ecx
    c.edx = c.esp + 0x48u;  // 0061D519 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0061D51D push edx
    Push(c, 0x54E3B2B6u);  // 0061D51E push 0x54E3B2B6
    Push(c, c.eax);  // 0061D523 push eax
    CallAt(c, R32(0x9224C0u), 0x0061D52A);  // 0061D524 call [0x009224C0]
    c.eax = R32(0x921F04u);  // 0061D52A mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x880u);  // 0061D52F mov esi, [eax+0x880]
    Push(c, 0xCu);  // 0061D535 push 0x0C
    CallAt(c, R32(0x922928u), 0x0061D53D);  // 0061D537 call [0x00922928]
    c.esp = c.esp + 0x30u;  // 0061D53D add esp, 0x30
    if (c.eax != c.ebx) {  // 0061D542 jz 0x0061D556
        W32(c.eax, 0x7F5BA0u);  // 0061D544 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60B7A0u);  // 0061D54A mov dword ptr [eax+0x04], 0x60B7A0
        W32(c.eax + 0x8u, c.esi);  // 0061D551 mov [eax+0x08], esi
        goto loc_0061D558;  // 0061D554 jmp 0x0061D558
    }
    c.eax = 0u;  // 0061D556 xor eax, eax
loc_0061D558:
    Push(c, c.ebx);  // 0061D558 push ebx
    Push(c, c.eax);  // 0061D559 push eax
    Push(c, c.esi);  // 0061D55A push esi
    Push(c, c.ebx);  // 0061D55B push ebx
    Push(c, c.ebx);  // 0061D55C push ebx
    Push(c, c.ebx);  // 0061D55D push ebx
    CallAt(c, R32(0x92216Cu), 0x0061D564);  // 0061D55E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0061D564 add esp, 0x18
    c.eax = 0x54E3B2B6u;  // 0061D567 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0061D56C push eax
    Push(c, c.ecx);  // 0061D56D push ecx
    c.ecx = R32(0x921F04u);  // 0061D56E mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x880u);  // 0061D574 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 0061D57A mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0061D57C mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0061D580 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0061D587);  // 0061D582 call 0x0011E570
    c.eax = R32(0x921F04u);  // 0061D587 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0061D58C mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 0061D592 mov eax, [eax+0x880]
    Push(c, c.ecx);  // 0061D598 push ecx
    Push(c, c.eax);  // 0061D599 push eax
    CallAt(c, R32(0x92268Cu), 0x0061D5A0);  // 0061D59A call [0x0092268C]
    c.eax = R32(c.esp + 0x20u);  // 0061D5A0 mov eax, [esp+0x20]
    c.ecx = R32(0x921F04u);  // 0061D5A4 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x880u);  // 0061D5AA mov edx, [ecx+0x880]
    Push(c, c.eax);  // 0061D5B0 push eax
    Push(c, c.edx);  // 0061D5B1 push edx
    CallAt(c, R32(0x922DF4u), 0x0061D5B8);  // 0061D5B2 call [0x00922DF4]
    goto loc_0061D8BC;  // 0061D5B8 jmp 0x0061D8BC
loc_0061D5BD:
    W32(c.esp + 0x24u, c.esi);  // 0061D5BD mov [esp+0x24], esi
    if (c.xmm[2].f[0] > F(c.esp + 0x24u)) {  // 0061D5C6 jbe 0x0061D5CF
        c.eax = 0x1u;  // 0061D5C8 mov eax, 0x01
        goto loc_0061D5D1;  // 0061D5CD jmp 0x0061D5D1
    }
    c.eax = 0u;  // 0061D5CF xor eax, eax
loc_0061D5D1:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0061D5D1 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0061D5D8 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0061D74E;  // 0061D5DC jnp 0x0061D74E
    c.eax = R32(0x921F04u);  // 0061D5E2 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x854u);  // 0061D5E7 mov ecx, [eax+0x854]
    Push(c, c.ecx);  // 0061D5ED push ecx
    CallAt(c, R32(0x922DF0u), 0x0061D5F4);  // 0061D5EE call [0x00922DF0]
    FstpF(c, c.esp + 0x14u);  // 0061D5F4 fstp [esp+0x14]
    c.edx = R32(0x921F04u);  // 0061D5F8 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0061D5FE mov eax, [edx+0x854]
    Push(c, 0x40800000u);  // 0061D604 push 0x40800000
    Push(c, c.eax);  // 0061D609 push eax
    CallAt(c, R32(0x922DF4u), 0x0061D610);  // 0061D60A call [0x00922DF4]
    c.ecx = R32(0x921F04u);  // 0061D610 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x854u);  // 0061D616 mov eax, [ecx+0x854]
    c.edx = c.esp + 0x18u;  // 0061D61C lea edx, [esp+0x18]
    Push(c, c.edx);  // 0061D620 push edx
    Push(c, c.eax);  // 0061D621 push eax
    CallAt(c, R32(0x922688u), 0x0061D628);  // 0061D622 call [0x00922688]
    c.esp = c.esp + 0x14u;  // 0061D628 add esp, 0x14
    Push(c, 0x83AD18u);  // 0061D62B push 0x83AD18
    Push(c, c.ecx);  // 0061D630 push ecx
    c.ecx = R32(0x921F04u);  // 0061D631 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x854u);  // 0061D637 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 0061D63D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0061D63F mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0061D643 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0061D64A);  // 0061D645 call 0x0011E750
    c.eax = R32(c.esp + 0x14u);  // 0061D64A mov eax, [esp+0x14]
    Push(c, c.eax);  // 0061D64E push eax
    c.ecx = c.esp + 0x70u;  // 0061D64F lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0061D653 push ecx
    CallAt(c, R32(0x922AC0u), 0x0061D65A);  // 0061D654 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0061D65A mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0061D65C mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061D660 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0061D663 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061D667 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 0061D66A mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0061D66E push eax
    c.ecx = c.esp + 0x6Cu;  // 0061D66F lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0061D673 push ecx
    W32(c.esp + 0x54u, c.edx);  // 0061D674 mov [esp+0x54], edx
    CallAt(c, R32(0x922AB8u), 0x0061D67E);  // 0061D678 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0061D67E mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 0061D680 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061D684 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0061D687 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061D68B mov edx, [eax+0x08]
    c.ecx = R32(0x8C9F44u);  // 0061D68E mov ecx, [0x008C9F44]
    c.eax = R32(0x921F04u);  // 0061D694 mov eax, [0x00921F04]
    Push(c, c.ecx);  // 0061D699 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0061D69A mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x854u);  // 0061D69E mov eax, [eax+0x854]
    c.edx = c.esp + 0x50u;  // 0061D6A4 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0061D6A8 push edx
    c.ecx = c.esp + 0x48u;  // 0061D6A9 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0061D6AD push ecx
    Push(c, 0x54E3B2B6u);  // 0061D6AE push 0x54E3B2B6
    Push(c, c.eax);  // 0061D6B3 push eax
    CallAt(c, R32(0x9224C0u), 0x0061D6BA);  // 0061D6B4 call [0x009224C0]
    c.edx = R32(0x921F04u);  // 0061D6BA mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x854u);  // 0061D6C0 mov esi, [edx+0x854]
    Push(c, 0xCu);  // 0061D6C6 push 0x0C
    CallAt(c, R32(0x922928u), 0x0061D6CE);  // 0061D6C8 call [0x00922928]
    c.esp = c.esp + 0x30u;  // 0061D6CE add esp, 0x30
    if (c.eax != c.ebx) {  // 0061D6D3 jz 0x0061D6E7
        W32(c.eax, 0x7F5BA0u);  // 0061D6D5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60B7A0u);  // 0061D6DB mov dword ptr [eax+0x04], 0x60B7A0
        W32(c.eax + 0x8u, c.esi);  // 0061D6E2 mov [eax+0x08], esi
        goto loc_0061D6E9;  // 0061D6E5 jmp 0x0061D6E9
    }
    c.eax = 0u;  // 0061D6E7 xor eax, eax
loc_0061D6E9:
    Push(c, c.ebx);  // 0061D6E9 push ebx
    Push(c, c.eax);  // 0061D6EA push eax
    Push(c, c.esi);  // 0061D6EB push esi
    Push(c, c.ebx);  // 0061D6EC push ebx
    Push(c, c.ebx);  // 0061D6ED push ebx
    Push(c, c.ebx);  // 0061D6EE push ebx
    CallAt(c, R32(0x92216Cu), 0x0061D6F5);  // 0061D6EF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0061D6F5 add esp, 0x18
    c.eax = 0x54E3B2B6u;  // 0061D6F8 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0061D6FD push eax
    Push(c, c.ecx);  // 0061D6FE push ecx
    c.ecx = R32(0x921F04u);  // 0061D6FF mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x854u);  // 0061D705 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 0061D70B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0061D70D mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0061D711 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0061D718);  // 0061D713 call 0x0011E570
    c.eax = R32(0x921F04u);  // 0061D718 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0061D71D mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x854u);  // 0061D723 mov eax, [eax+0x854]
    Push(c, c.ecx);  // 0061D729 push ecx
    Push(c, c.eax);  // 0061D72A push eax
    CallAt(c, R32(0x92268Cu), 0x0061D731);  // 0061D72B call [0x0092268C]
    c.eax = R32(c.esp + 0x20u);  // 0061D731 mov eax, [esp+0x20]
    c.ecx = R32(0x921F04u);  // 0061D735 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x854u);  // 0061D73B mov edx, [ecx+0x854]
    Push(c, c.eax);  // 0061D741 push eax
    Push(c, c.edx);  // 0061D742 push edx
    CallAt(c, R32(0x922DF4u), 0x0061D749);  // 0061D743 call [0x00922DF4]
    goto loc_0061D8BC;  // 0061D749 jmp 0x0061D8BC
loc_0061D74E:
    W32(c.esp + 0x24u, c.edx);  // 0061D74E mov [esp+0x24], edx
    if (c.xmm[2].f[0] > F(c.esp + 0x24u)) {  // 0061D757 jbe 0x0061D760
        c.eax = 0x1u;  // 0061D759 mov eax, 0x01
        goto loc_0061D762;  // 0061D75E jmp 0x0061D762
    }
    c.eax = 0u;  // 0061D760 xor eax, eax
loc_0061D762:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0061D762 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0061D769 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = R32(0x921F04u);  // 0061D76D mov eax, [0x00921F04]
    if (EvenParity(ua & ub)) {  // 0061D772 jnp 0x0061D898
        c.ecx = R32(c.eax + 0x960u);  // 0061D778 mov ecx, [eax+0x960]
        Push(c, c.ecx);  // 0061D77E push ecx
        CallAt(c, R32(0x922DF0u), 0x0061D785);  // 0061D77F call [0x00922DF0]
        FstpF(c, c.esp + 0x14u);  // 0061D785 fstp [esp+0x14]
        c.edx = R32(0x921F04u);  // 0061D789 mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x960u);  // 0061D78F mov eax, [edx+0x960]
        Push(c, 0x40800000u);  // 0061D795 push 0x40800000
        Push(c, c.eax);  // 0061D79A push eax
        CallAt(c, R32(0x922DF4u), 0x0061D7A1);  // 0061D79B call [0x00922DF4]
        c.ecx = R32(0x921F04u);  // 0061D7A1 mov ecx, [0x00921F04]
        c.eax = R32(c.ecx + 0x960u);  // 0061D7A7 mov eax, [ecx+0x960]
        c.edx = c.esp + 0x18u;  // 0061D7AD lea edx, [esp+0x18]
        Push(c, c.edx);  // 0061D7B1 push edx
        Push(c, c.eax);  // 0061D7B2 push eax
        CallAt(c, R32(0x922688u), 0x0061D7B9);  // 0061D7B3 call [0x00922688]
        c.esp = c.esp + 0x14u;  // 0061D7B9 add esp, 0x14
        Push(c, 0x83AD18u);  // 0061D7BC push 0x83AD18
        Push(c, c.ecx);  // 0061D7C1 push ecx
        c.ecx = R32(0x921F04u);  // 0061D7C2 mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x960u);  // 0061D7C8 mov edx, [ecx+0x960]
        c.eax = c.esp;  // 0061D7CE mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0061D7D0 mov [esp+0x2C], esp
        W32(c.eax, c.edx);  // 0061D7D4 mov [eax], edx
        CallAt(c, 0x0011E750, 0x0061D7DB);  // 0061D7D6 call 0x0011E750
        c.esi = R32(0x8C9F44u);  // 0061D7DB mov esi, [0x008C9F44]
        c.esp = c.esp + 0x8u;  // 0061D7E1 add esp, 0x08
        c.eax = c.esp + 0x64u;  // 0061D7E4 lea eax, [esp+0x64]
        Push(c, c.eax);  // 0061D7E8 push eax
        c.ecx = c.esp + 0x10u;  // 0061D7E9 lea ecx, [esp+0x10]
        CallAt(c, 0x00119B30, 0x0061D7F2);  // 0061D7ED call 0x00119B30
        c.ecx = c.esp + 0x58u;  // 0061D7F2 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0061D7F6 push ecx
        c.ecx = c.esp + 0x10u;  // 0061D7F7 lea ecx, [esp+0x10]
        c.edi = c.eax;  // 0061D7FB mov edi, eax
        CallAt(c, 0x00119AF0, 0x0061D802);  // 0061D7FD call 0x00119AF0
        c.edx = R32(0x921F04u);  // 0061D802 mov edx, [0x00921F04]
        c.ecx = R32(c.edx + 0x960u);  // 0061D808 mov ecx, [edx+0x960]
        Push(c, c.esi);  // 0061D80E push esi
        Push(c, c.edi);  // 0061D80F push edi
        Push(c, c.eax);  // 0061D810 push eax
        Push(c, 0x54E3B2B6u);  // 0061D811 push 0x54E3B2B6
        Push(c, c.ecx);  // 0061D816 push ecx
        CallAt(c, R32(0x9224C0u), 0x0061D81D);  // 0061D817 call [0x009224C0]
        c.ecx = R32(0x921F04u);  // 0061D81D mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x960u);  // 0061D823 mov edx, [ecx+0x960]
        c.esp = c.esp + 0x10u;  // 0061D829 add esp, 0x10
        c.eax = c.esp;  // 0061D82C mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0061D82E mov [esp+0x28], esp
        Push(c, 0x60B7A0u);  // 0061D832 push 0x60B7A0
        Push(c, c.ebx);  // 0061D837 push ebx
        Push(c, c.ebx);  // 0061D838 push ebx
        Push(c, c.ebx);  // 0061D839 push ebx
        Push(c, c.ebx);  // 0061D83A push ebx
        W32(c.eax, c.edx);  // 0061D83B mov [eax], edx
        CallAt(c, 0x0011A910, 0x0061D842);  // 0061D83D call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0061D842 add esp, 0x18
        c.eax = 0x54E3B2B6u;  // 0061D845 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 0061D84A push eax
        Push(c, c.ecx);  // 0061D84B push ecx
        c.ecx = R32(0x921F04u);  // 0061D84C mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x960u);  // 0061D852 mov edx, [ecx+0x960]
        c.eax = c.esp;  // 0061D858 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0061D85A mov [esp+0x2C], esp
        W32(c.eax, c.edx);  // 0061D85E mov [eax], edx
        CallAt(c, 0x0011E570, 0x0061D865);  // 0061D860 call 0x0011E570
        c.eax = R32(0x921F04u);  // 0061D865 mov eax, [0x00921F04]
        c.ecx = R32(c.eax + 0x7F8u);  // 0061D86A mov ecx, [eax+0x7F8]
        c.eax = R32(c.eax + 0x960u);  // 0061D870 mov eax, [eax+0x960]
        Push(c, c.ecx);  // 0061D876 push ecx
        Push(c, c.eax);  // 0061D877 push eax
        CallAt(c, R32(0x92268Cu), 0x0061D87E);  // 0061D878 call [0x0092268C]
        c.eax = R32(c.esp + 0x20u);  // 0061D87E mov eax, [esp+0x20]
        c.ecx = R32(0x921F04u);  // 0061D882 mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x960u);  // 0061D888 mov edx, [ecx+0x960]
        Push(c, c.eax);  // 0061D88E push eax
        Push(c, c.edx);  // 0061D88F push edx
        CallAt(c, R32(0x922DF4u), 0x0061D896);  // 0061D890 call [0x00922DF4]
        goto loc_0061D8BC;  // 0061D896 jmp 0x0061D8BC
    }
    if (c.eax != c.ebx) {  // 0061D89A jz 0x0061D8A1
        c.eax = c.eax + 0x4u;  // 0061D89C add eax, 0x04
        goto loc_0061D8A3;  // 0061D89F jmp 0x0061D8A3
    }
    c.eax = 0u;  // 0061D8A1 xor eax, eax
loc_0061D8A3:
    c.eax = R32(c.eax);  // 0061D8A3 mov eax, [eax]
    Push(c, c.ecx);  // 0061D8A5 push ecx
    c.ecx = c.esp;  // 0061D8A6 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0061D8A8 mov [esp+0x28], esp
    Push(c, 0x60B7A0u);  // 0061D8AC push 0x60B7A0
    Push(c, c.ebx);  // 0061D8B1 push ebx
    Push(c, c.ebx);  // 0061D8B2 push ebx
    Push(c, c.ebx);  // 0061D8B3 push ebx
    Push(c, c.ebx);  // 0061D8B4 push ebx
    W32(c.ecx, c.eax);  // 0061D8B5 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0061D8BC);  // 0061D8B7 call 0x0011A910
loc_0061D8BC:
    c.eax = R32(0x921F04u);  // 0061D8BC mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0061D8C1 add esp, 0x18
    if (c.eax != c.ebx) {  // 0061D8C6 jz 0x0061D8CD
        c.esi = c.eax + 0x4u;  // 0061D8C8 lea esi, [eax+0x04]
        goto loc_0061D8CF;  // 0061D8CB jmp 0x0061D8CF
    }
    c.esi = 0u;  // 0061D8CD xor esi, esi
loc_0061D8CF:
    c.ecx = c.esp + 0x24u;  // 0061D8CF lea ecx, [esp+0x24]
    Push(c, 0x80E728u);  // 0061D8D3 push 0x80E728
    Push(c, c.ecx);  // 0061D8D8 push ecx
    CallAt(c, 0x0011D890, 0x0061D8DE);  // 0061D8D9 call 0x0011D890
    c.eax = R32(c.eax);  // 0061D8DE mov eax, [eax]
    c.ecx = R32(c.esi);  // 0061D8E0 mov ecx, [esi]
    Push(c, c.eax);  // 0061D8E2 push eax
    Push(c, c.ecx);  // 0061D8E3 push ecx
    CallAt(c, R32(0x9221A4u), 0x0061D8EA);  // 0061D8E4 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0061D8EA add esp, 0x10
    Push(c, 0x7F58FCu);  // 0061D8ED push 0x7F58FC
    c.ecx = c.esp + 0x18u;  // 0061D8F2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061D8FB);  // 0061D8F6 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0061D8FB mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0061D901 mov eax, [edx+0x880]
    Push(c, c.ebx);  // 0061D907 push ebx
    Push(c, c.ebx);  // 0061D908 push ebx
    c.ecx = c.esp + 0x1Cu;  // 0061D909 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0061D90D push ecx
    Push(c, c.eax);  // 0061D90E push eax
    W32(c.esp + 0xA0u, 0x3u);  // 0061D90F mov dword ptr [esp+0xA0], 0x03
    CallAt(c, R32(0x92220Cu), 0x0061D920);  // 0061D91A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0061D920 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0061D923 lea ecx, [esp+0x14]
    W32(c.esp + 0x90u, 0xFFFFFFFFu);  // 0061D927 mov dword ptr [esp+0x90], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061D937);  // 0061D932 call 0x0011D640
    if (uint32_t(R8(c.esp + 0x18u)) != (c.ebx & 0xFF)) {  // 0061D93B jz 0x0061D9CD
        Push(c, 0x40A00000u);  // 0061D941 push 0x40A00000
        CallAt(c, 0x0011E4F0, 0x0061D94B);  // 0061D946 call 0x0011E4F0
        c.edx = R32(c.esp + 0x10u);  // 0061D94B mov edx, [esp+0x10]
        Push(c, c.edx);  // 0061D94F push edx
        c.eax = c.esp + 0x6Cu;  // 0061D950 lea eax, [esp+0x6C]
        Push(c, c.eax);  // 0061D954 push eax
        CallAt(c, R32(0x922AC0u), 0x0061D95B);  // 0061D955 call [0x00922AC0]
        c.ecx = R32(c.eax);  // 0061D95B mov ecx, [eax]
        W32(c.esp + 0x40u, c.ecx);  // 0061D95D mov [esp+0x40], ecx
        c.edx = R32(c.eax + 0x4u);  // 0061D961 mov edx, [eax+0x04]
        c.ecx = R32(c.esp + 0x18u);  // 0061D964 mov ecx, [esp+0x18]
        W32(c.esp + 0x44u, c.edx);  // 0061D968 mov [esp+0x44], edx
        c.eax = R32(c.eax + 0x8u);  // 0061D96C mov eax, [eax+0x08]
        Push(c, c.ecx);  // 0061D96F push ecx
        c.edx = c.esp + 0x68u;  // 0061D970 lea edx, [esp+0x68]
        Push(c, c.edx);  // 0061D974 push edx
        W32(c.esp + 0x50u, c.eax);  // 0061D975 mov [esp+0x50], eax
        CallAt(c, R32(0x922AB8u), 0x0061D97F);  // 0061D979 call [0x00922AB8]
        c.ecx = R32(c.eax);  // 0061D97F mov ecx, [eax]
        W32(c.esp + 0x3Cu, c.ecx);  // 0061D981 mov [esp+0x3C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0061D985 mov edx, [eax+0x04]
        W32(c.esp + 0x40u, c.edx);  // 0061D988 mov [esp+0x40], edx
        c.eax = R32(c.eax + 0x8u);  // 0061D98C mov eax, [eax+0x08]
        Push(c, 0x1u);  // 0061D98F push 0x01
        W32(c.esp + 0x48u, c.eax);  // 0061D991 mov [esp+0x48], eax
        c.eax = R32(0x921F04u);  // 0061D995 mov eax, [0x00921F04]
        c.ecx = c.esp + 0x4Cu;  // 0061D99A lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 0061D99E push ecx
        c.ecx = R32(c.eax + 0x880u);  // 0061D99F mov ecx, [eax+0x880]
        c.edx = c.esp + 0x44u;  // 0061D9A5 lea edx, [esp+0x44]
        Push(c, c.edx);  // 0061D9A9 push edx
        Push(c, c.ecx);  // 0061D9AA push ecx
        CallAt(c, R32(0x9226F8u), 0x0061D9B1);  // 0061D9AB call [0x009226F8]
        c.eax = R32(0x921F04u);  // 0061D9B1 mov eax, [0x00921F04]
        c.edx = R32(c.eax + 0x7F8u);  // 0061D9B6 mov edx, [eax+0x7F8]
        c.eax = R32(c.eax + 0x880u);  // 0061D9BC mov eax, [eax+0x880]
        Push(c, c.edx);  // 0061D9C2 push edx
        Push(c, c.eax);  // 0061D9C3 push eax
        CallAt(c, R32(0x92268Cu), 0x0061D9CA);  // 0061D9C4 call [0x0092268C]
        c.esp = c.esp + 0x2Cu;  // 0061D9CA add esp, 0x2C
    }
    if (uint32_t(R8(c.esp + 0x1Cu)) != (c.ebx & 0xFF)) {  // 0061D9D1 jz 0x0061DA63
        Push(c, 0x40A00000u);  // 0061D9D7 push 0x40A00000
        CallAt(c, 0x0011E4F0, 0x0061D9E1);  // 0061D9DC call 0x0011E4F0
        c.ecx = R32(c.esp + 0x10u);  // 0061D9E1 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 0061D9E5 push ecx
        c.edx = c.esp + 0x6Cu;  // 0061D9E6 lea edx, [esp+0x6C]
        Push(c, c.edx);  // 0061D9EA push edx
        CallAt(c, R32(0x922AC0u), 0x0061D9F1);  // 0061D9EB call [0x00922AC0]
        c.ecx = R32(c.eax);  // 0061D9F1 mov ecx, [eax]
        W32(c.esp + 0x40u, c.ecx);  // 0061D9F3 mov [esp+0x40], ecx
        c.edx = R32(c.eax + 0x4u);  // 0061D9F7 mov edx, [eax+0x04]
        c.ecx = R32(c.esp + 0x18u);  // 0061D9FA mov ecx, [esp+0x18]
        W32(c.esp + 0x44u, c.edx);  // 0061D9FE mov [esp+0x44], edx
        c.eax = R32(c.eax + 0x8u);  // 0061DA02 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 0061DA05 push ecx
        c.edx = c.esp + 0x68u;  // 0061DA06 lea edx, [esp+0x68]
        Push(c, c.edx);  // 0061DA0A push edx
        W32(c.esp + 0x50u, c.eax);  // 0061DA0B mov [esp+0x50], eax
        CallAt(c, R32(0x922AB8u), 0x0061DA15);  // 0061DA0F call [0x00922AB8]
        c.ecx = R32(c.eax);  // 0061DA15 mov ecx, [eax]
        W32(c.esp + 0x3Cu, c.ecx);  // 0061DA17 mov [esp+0x3C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0061DA1B mov edx, [eax+0x04]
        W32(c.esp + 0x40u, c.edx);  // 0061DA1E mov [esp+0x40], edx
        c.eax = R32(c.eax + 0x8u);  // 0061DA22 mov eax, [eax+0x08]
        Push(c, 0x1u);  // 0061DA25 push 0x01
        W32(c.esp + 0x48u, c.eax);  // 0061DA27 mov [esp+0x48], eax
        c.eax = R32(0x921F04u);  // 0061DA2B mov eax, [0x00921F04]
        c.ecx = c.esp + 0x4Cu;  // 0061DA30 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 0061DA34 push ecx
        c.ecx = R32(c.eax + 0x960u);  // 0061DA35 mov ecx, [eax+0x960]
        c.edx = c.esp + 0x44u;  // 0061DA3B lea edx, [esp+0x44]
        Push(c, c.edx);  // 0061DA3F push edx
        Push(c, c.ecx);  // 0061DA40 push ecx
        CallAt(c, R32(0x9226F8u), 0x0061DA47);  // 0061DA41 call [0x009226F8]
        c.eax = R32(0x921F04u);  // 0061DA47 mov eax, [0x00921F04]
        c.edx = R32(c.eax + 0x7F8u);  // 0061DA4C mov edx, [eax+0x7F8]
        c.eax = R32(c.eax + 0x960u);  // 0061DA52 mov eax, [eax+0x960]
        Push(c, c.edx);  // 0061DA58 push edx
        Push(c, c.eax);  // 0061DA59 push eax
        CallAt(c, R32(0x92268Cu), 0x0061DA60);  // 0061DA5A call [0x0092268C]
        c.esp = c.esp + 0x2Cu;  // 0061DA60 add esp, 0x2C
    }
    if (uint32_t(R8(c.esp + 0x20u)) != (c.ebx & 0xFF)) {  // 0061DA67 jz 0x0061DAFC
        Push(c, 0x40A00000u);  // 0061DA6D push 0x40A00000
        CallAt(c, 0x0011E4F0, 0x0061DA77);  // 0061DA72 call 0x0011E4F0
        c.ecx = R32(c.esp + 0x10u);  // 0061DA77 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 0061DA7B push ecx
        c.edx = c.esp + 0x78u;  // 0061DA7C lea edx, [esp+0x78]
        Push(c, c.edx);  // 0061DA80 push edx
        CallAt(c, R32(0x922AC0u), 0x0061DA87);  // 0061DA81 call [0x00922AC0]
        c.ecx = R32(c.eax);  // 0061DA87 mov ecx, [eax]
        W32(c.esp + 0x4Cu, c.ecx);  // 0061DA89 mov [esp+0x4C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0061DA8D mov edx, [eax+0x04]
        c.ecx = R32(c.esp + 0x18u);  // 0061DA90 mov ecx, [esp+0x18]
        W32(c.esp + 0x50u, c.edx);  // 0061DA94 mov [esp+0x50], edx
        c.eax = R32(c.eax + 0x8u);  // 0061DA98 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 0061DA9B push ecx
        c.edx = c.esp + 0x8Cu;  // 0061DA9C lea edx, [esp+0x8C]
        Push(c, c.edx);  // 0061DAA3 push edx
        W32(c.esp + 0x5Cu, c.eax);  // 0061DAA4 mov [esp+0x5C], eax
        CallAt(c, R32(0x922AB8u), 0x0061DAAE);  // 0061DAA8 call [0x00922AB8]
        c.ecx = R32(c.eax);  // 0061DAAE mov ecx, [eax]
        W32(c.esp + 0x60u, c.ecx);  // 0061DAB0 mov [esp+0x60], ecx
        c.edx = R32(c.eax + 0x4u);  // 0061DAB4 mov edx, [eax+0x04]
        W32(c.esp + 0x64u, c.edx);  // 0061DAB7 mov [esp+0x64], edx
        c.eax = R32(c.eax + 0x8u);  // 0061DABB mov eax, [eax+0x08]
        Push(c, 0x1u);  // 0061DABE push 0x01
        W32(c.esp + 0x6Cu, c.eax);  // 0061DAC0 mov [esp+0x6C], eax
        c.eax = R32(0x921F04u);  // 0061DAC4 mov eax, [0x00921F04]
        c.ecx = c.esp + 0x58u;  // 0061DAC9 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0061DACD push ecx
        c.ecx = R32(c.eax + 0x854u);  // 0061DACE mov ecx, [eax+0x854]
        c.edx = c.esp + 0x68u;  // 0061DAD4 lea edx, [esp+0x68]
        Push(c, c.edx);  // 0061DAD8 push edx
        Push(c, c.ecx);  // 0061DAD9 push ecx
        CallAt(c, R32(0x9226F8u), 0x0061DAE0);  // 0061DADA call [0x009226F8]
        c.eax = R32(0x921F04u);  // 0061DAE0 mov eax, [0x00921F04]
        c.edx = R32(c.eax + 0x7F8u);  // 0061DAE5 mov edx, [eax+0x7F8]
        c.eax = R32(c.eax + 0x854u);  // 0061DAEB mov eax, [eax+0x854]
        Push(c, c.edx);  // 0061DAF1 push edx
        Push(c, c.eax);  // 0061DAF2 push eax
        CallAt(c, R32(0x92268Cu), 0x0061DAF9);  // 0061DAF3 call [0x0092268C]
        c.esp = c.esp + 0x2Cu;  // 0061DAF9 add esp, 0x2C
    }
    c.ecx = R32(c.esp + 0x88u);  // 0061DAFC mov ecx, [esp+0x88]
    c.edi = Pop(c);  // 0061DB03 pop edi
    c.esi = Pop(c);  // 0061DB04 pop esi
    W32(c.fs_base, c.ecx);  // 0061DB05 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061DB0C pop ebx
    c.esp = c.esp + 0x88u;  // 0061DB0D add esp, 0x88
    return Ret(c);  // 0061DB13 ret
}

// BroLvl_pianlupo_Ev3FenceKick_2_61DB20 (0061DB20): calls the script interface's GScr_GetNode ("targetname", "JM1_openit"), the script interface's ScrEnt_GetOrigin, the script interface's ScrPathNode_GetOrigin, the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin, the script interface's ScrPathNode_GetOrigin, the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin, the script interface's ScrPathNode_GetOrigin, the script interface's Scr_Distance, the script interface's ScrSentient_GetFloat_18, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_03_KeepMoving"), ScrWait_NotifyName ("goal"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_SetGoalEntity, the script interface's ScrSentient_SetFloat_18, the script interface's ScrSentient_GetFloat_18, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_SetGoalEntity, the script interface's ScrSentient_SetFloat_18, the script interface's ScrSentient_GetFloat_18, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), ScrObj_GetVec3_AC0, ScrObj_GetVec3_AB8, the script interface's GScr_AnimScriptedNoNotify, Scr_StartThreadFunctor1, Scr_WaitTill, the script interface's GScr_SetGoalEntity, the script interface's ScrSentient_SetFloat_18, Scr_StartThreadFunctor1, Scr_HashName ("gate kick done"), the script interface's Scr_QueueNotify, the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_MVT_05_MoveIn"), Scr_Wait, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_SetGoalEntity, Scr_Wait, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_SetGoalEntity, Scr_Wait, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_SetGoalEntity (notify hashes 0xFFFFFFFF, 0x40800000, 0x54E3B2B6, 0x40A00000); sets to 1 the bytes +0xA0, +0x18, +0x20, +0x1C of an object it holds (the level object for a notify); threads of BroLvl_piano_lupo_FenceKick; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_Ev3FenceKick_2, 0x0061D170, of PIANLUPO)
void BroLvl_pianlupo_Ev3FenceKick_2_61DB20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 0061DB20 push 0xFFFFFFFF
    Push(c, 0x354B6Eu);  // 0061DB22 push 0x354B6E
    c.eax = R32(c.fs_base);  // 0061DB27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061DB2D push eax
    W32(c.fs_base, c.esp);  // 0061DB2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x7Cu;  // 0061DB35 sub esp, 0x7C
    Push(c, c.ebx);  // 0061DB38 push ebx
    Push(c, c.esi);  // 0061DB39 push esi
    Push(c, c.edi);  // 0061DB3A push edi
    Push(c, 0x82DDA8u);  // 0061DB3B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0061DB40 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061DB49);  // 0061DB44 call 0x0011EB50
    c.ebx = 0u;  // 0061DB49 xor ebx, ebx
    Push(c, 0x8101DCu);  // 0061DB4B push 0x8101DC
    c.ecx = c.esp + 0x14u;  // 0061DB50 lea ecx, [esp+0x14]
    W32(c.esp + 0x94u, c.ebx);  // 0061DB54 mov [esp+0x94], ebx
    CallAt(c, 0x0011EB50, 0x0061DB60);  // 0061DB5B call 0x0011EB50
    Push(c, c.ebx);  // 0061DB60 push ebx
    Push(c, c.ebx);  // 0061DB61 push ebx
    c.eax = c.esp + 0x1Cu;  // 0061DB62 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0061DB66 push eax
    c.ecx = c.esp + 0x1Cu;  // 0061DB67 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0061DB6B push ecx
    W8(c.esp + 0xA0u, uint8_t(0x1u));  // 0061DB6C mov byte ptr [esp+0xA0], 0x01
    CallAt(c, R32(0x9221CCu), 0x0061DB7A);  // 0061DB74 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061DB7A add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 0061DB80 mov [esp+0x0C], eax
    if (ua == ub) {  // 0061DB84 jnz 0x0061DB8A
        W32(c.esp + 0xCu, c.ebx);  // 0061DB86 mov [esp+0x0C], ebx
    }
    c.ecx = c.esp + 0x10u;  // 0061DB8A lea ecx, [esp+0x10]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 0061DB8E mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011D640, 0x0061DB9A);  // 0061DB95 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0061DB9A lea ecx, [esp+0x14]
    W32(c.esp + 0x90u, 0xFFFFFFFFu);  // 0061DB9E mov dword ptr [esp+0x90], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061DBAE);  // 0061DBA9 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0061DBAE mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0061DBB4 mov eax, [edx+0x880]
    Push(c, c.eax);  // 0061DBBA push eax
    c.ecx = c.esp + 0x5Cu;  // 0061DBBB lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0061DBBF push ecx
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0061DBC0 mov byte ptr [esp+0x20], bl
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0061DBC4 mov byte ptr [esp+0x28], bl
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0061DBC8 mov byte ptr [esp+0x24], bl
    CallAt(c, R32(0x922B20u), 0x0061DBD2);  // 0061DBCC call [0x00922B20]
    c.edx = R32(c.eax);  // 0061DBD2 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0061DBD4 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061DBD8 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0061DBDB mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061DBDF mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0061DBE2 mov eax, [esp+0x14]
    Push(c, c.eax);  // 0061DBE6 push eax
    c.ecx = c.esp + 0x70u;  // 0061DBE7 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0061DBEB push ecx
    W32(c.esp + 0x40u, c.edx);  // 0061DBEC mov [esp+0x40], edx
    CallAt(c, R32(0x922AB8u), 0x0061DBF6);  // 0061DBF0 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0061DBF6 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0061DBF8 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061DBFC mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0061DBFF mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061DC03 mov edx, [eax+0x08]
    c.eax = c.esp + 0x38u;  // 0061DC06 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0061DC0A push eax
    c.ecx = c.esp + 0x48u;  // 0061DC0B lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0061DC0F push ecx
    W32(c.esp + 0x54u, c.edx);  // 0061DC10 mov [esp+0x54], edx
    CallAt(c, R32(0x922268u), 0x0061DC1A);  // 0061DC14 call [0x00922268]
    c.edx = R32(0x921F04u);  // 0061DC1A mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0061DC20 mov eax, [edx+0x854]
    Push(c, c.eax);  // 0061DC26 push eax
    c.ecx = c.esp + 0x80u;  // 0061DC27 lea ecx, [esp+0x80]
    FstpF(c, c.esp + 0x30u);  // 0061DC2E fstp [esp+0x30]
    Push(c, c.ecx);  // 0061DC32 push ecx
    CallAt(c, R32(0x922B20u), 0x0061DC39);  // 0061DC33 call [0x00922B20]
    c.edx = R32(c.eax);  // 0061DC39 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 0061DC3B mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061DC3F mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0061DC42 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061DC46 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 0061DC49 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 0061DC4D push eax
    c.ecx = c.esp + 0x7Cu;  // 0061DC4E lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0061DC52 push ecx
    W32(c.esp + 0x64u, c.edx);  // 0061DC53 mov [esp+0x64], edx
    CallAt(c, R32(0x922AB8u), 0x0061DC5D);  // 0061DC57 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0061DC5D mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 0061DC5F mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061DC63 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0061DC66 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061DC6A mov edx, [eax+0x08]
    c.eax = c.esp + 0x5Cu;  // 0061DC6D lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0061DC71 push eax
    c.ecx = c.esp + 0x54u;  // 0061DC72 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0061DC76 push ecx
    W32(c.esp + 0x60u, c.edx);  // 0061DC77 mov [esp+0x60], edx
    CallAt(c, R32(0x922268u), 0x0061DC81);  // 0061DC7B call [0x00922268]
    c.edx = R32(0x921F04u);  // 0061DC81 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 0061DC87 mov eax, [edx+0x960]
    Push(c, c.eax);  // 0061DC8D push eax
    c.ecx = c.esp + 0x98u;  // 0061DC8E lea ecx, [esp+0x98]
    FstpF(c, c.esp + 0x44u);  // 0061DC95 fstp [esp+0x44]
    Push(c, c.ecx);  // 0061DC99 push ecx
    CallAt(c, R32(0x922B20u), 0x0061DCA0);  // 0061DC9A call [0x00922B20]
    c.edx = R32(c.eax);  // 0061DCA0 mov edx, [eax]
    W32(c.esp + 0x6Cu, c.edx);  // 0061DCA2 mov [esp+0x6C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061DCA6 mov ecx, [eax+0x04]
    W32(c.esp + 0x70u, c.ecx);  // 0061DCA9 mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061DCAD mov edx, [eax+0x08]
    W32(c.esp + 0x74u, c.edx);  // 0061DCB0 mov [esp+0x74], edx
    c.eax = R32(c.esp + 0x44u);  // 0061DCB4 mov eax, [esp+0x44]
    Push(c, c.eax);  // 0061DCB8 push eax
    c.ecx = c.esp + 0x94u;  // 0061DCB9 lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 0061DCC0 push ecx
    CallAt(c, R32(0x922AB8u), 0x0061DCC7);  // 0061DCC1 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0061DCC7 mov edx, [eax]
    W32(c.esp + 0x68u, c.edx);  // 0061DCC9 mov [esp+0x68], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061DCCD mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.ecx);  // 0061DCD0 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061DCD4 mov edx, [eax+0x08]
    c.esp = c.esp + 0x40u;  // 0061DCD7 add esp, 0x40
    c.eax = c.esp + 0x34u;  // 0061DCDA lea eax, [esp+0x34]
    Push(c, c.eax);  // 0061DCDE push eax
    c.ecx = c.esp + 0x2Cu;  // 0061DCDF lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0061DCE3 push ecx
    W32(c.esp + 0x38u, c.edx);  // 0061DCE4 mov [esp+0x38], edx
    CallAt(c, R32(0x922268u), 0x0061DCEE);  // 0061DCE8 call [0x00922268]
    c.ecx = R32(c.esp + 0x1Cu);  // 0061DCEE mov ecx, [esp+0x1C]
    LoadSS(c, 2, R32(0x7F7BF8u));  // 0061DCF2 movss xmm2, dword ptr [0x007F7BF8]
    W32(c.esp + 0x1Cu, c.ecx);  // 0061DCFA mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0061DCFE movss xmm0, dword ptr [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 0061DD04 add esp, 0x08
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    FstpF(c, c.esp + 0x24u);  // 0061DD0A fstp [esp+0x24]
    if (fa > fb) {  // 0061DD0E jbe 0x0061DD17
        c.eax = 0x1u;  // 0061DD10 mov eax, 0x01
        goto loc_0061DD19;  // 0061DD15 jmp 0x0061DD19
    }
    c.eax = 0u;  // 0061DD17 xor eax, eax
loc_0061DD19:
    c.xmm[0] = X86Xmm{};  // 0061DD19 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0061DD1C cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0061DD23 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0061DD27 jnp 0x0061DD2E
        W8(c.esp + 0x18u, uint8_t(0x1u));  // 0061DD29 mov byte ptr [esp+0x18], 0x01
    }
    c.esi = R32(c.esp + 0x10u);  // 0061DD2E mov esi, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 0061DD32 mov [esp+0x14], esi
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0061DD36 movss xmm1, dword ptr [esp+0x14]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 0061DD3F jbe 0x0061DD48
        c.eax = 0x1u;  // 0061DD41 mov eax, 0x01
        goto loc_0061DD4A;  // 0061DD46 jmp 0x0061DD4A
    }
    c.eax = 0u;  // 0061DD48 xor eax, eax
loc_0061DD4A:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0061DD4A cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0061DD51 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0061DD55 jnp 0x0061DD5C
        W8(c.esp + 0x20u, uint8_t(0x1u));  // 0061DD57 mov byte ptr [esp+0x20], 0x01
    }
    c.edx = R32(c.esp + 0x24u);  // 0061DD5C mov edx, [esp+0x24]
    W32(c.esp + 0x24u, c.edx);  // 0061DD60 mov [esp+0x24], edx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0061DD64 movss xmm1, dword ptr [esp+0x24]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 0061DD6D jbe 0x0061DD76
        c.eax = 0x1u;  // 0061DD6F mov eax, 0x01
        goto loc_0061DD78;  // 0061DD74 jmp 0x0061DD78
    }
    c.eax = 0u;  // 0061DD76 xor eax, eax
loc_0061DD78:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0061DD78 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0061DD7F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0061DD83 jnp 0x0061DD8A
        W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0061DD85 mov byte ptr [esp+0x1C], 0x01
    }
    LoadSS(c, 2, R32(0x83F27Cu));  // 0061DD8A movss xmm2, dword ptr [0x0083F27C]
    W32(c.esp + 0x24u, c.ecx);  // 0061DD92 mov [esp+0x24], ecx
    if (c.xmm[2].f[0] > F(c.esp + 0x24u)) {  // 0061DD9B jbe 0x0061DDA4
        c.eax = 0x1u;  // 0061DD9D mov eax, 0x01
        goto loc_0061DDA6;  // 0061DDA2 jmp 0x0061DDA6
    }
    c.eax = 0u;  // 0061DDA4 xor eax, eax
loc_0061DDA6:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0061DDA6 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0061DDAD lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0061DF6D;  // 0061DDB1 jnp 0x0061DF6D
    c.edx = R32(0x921F04u);  // 0061DDB7 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0061DDBD mov eax, [edx+0x880]
    Push(c, c.eax);  // 0061DDC3 push eax
    CallAt(c, R32(0x922DF0u), 0x0061DDCA);  // 0061DDC4 call [0x00922DF0]
    FstpF(c, c.esp + 0x14u);  // 0061DDCA fstp [esp+0x14]
    c.ecx = R32(0x921F04u);  // 0061DDCE mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x880u);  // 0061DDD4 mov edx, [ecx+0x880]
    Push(c, 0x40800000u);  // 0061DDDA push 0x40800000
    Push(c, c.edx);  // 0061DDDF push edx
    CallAt(c, R32(0x922DF4u), 0x0061DDE6);  // 0061DDE0 call [0x00922DF4]
    c.eax = R32(0x921F04u);  // 0061DDE6 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0061DDEB mov eax, [eax+0x880]
    c.ecx = c.esp + 0x18u;  // 0061DDF1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0061DDF5 push ecx
    Push(c, c.eax);  // 0061DDF6 push eax
    CallAt(c, R32(0x922688u), 0x0061DDFD);  // 0061DDF7 call [0x00922688]
    c.esp = c.esp + 0x14u;  // 0061DDFD add esp, 0x14
    Push(c, 0x80AAECu);  // 0061DE00 push 0x80AAEC
    c.ecx = c.esp + 0x18u;  // 0061DE05 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061DE0E);  // 0061DE09 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0061DE0E mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0061DE14 mov eax, [edx+0x880]
    Push(c, c.ebx);  // 0061DE1A push ebx
    Push(c, c.ebx);  // 0061DE1B push ebx
    c.ecx = c.esp + 0x1Cu;  // 0061DE1C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0061DE20 push ecx
    Push(c, c.eax);  // 0061DE21 push eax
    W32(c.esp + 0xA0u, 0x2u);  // 0061DE22 mov dword ptr [esp+0xA0], 0x02
    CallAt(c, R32(0x92220Cu), 0x0061DE33);  // 0061DE2D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0061DE33 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0061DE36 lea ecx, [esp+0x14]
    W32(c.esp + 0x90u, 0xFFFFFFFFu);  // 0061DE3A mov dword ptr [esp+0x90], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061DE4A);  // 0061DE45 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0061DE4A mov edx, [0x00921F04]
    Push(c, 0x83AD18u);  // 0061DE50 push 0x83AD18
    Push(c, c.ecx);  // 0061DE55 push ecx
    c.ecx = R32(c.edx + 0x880u);  // 0061DE56 mov ecx, [edx+0x880]
    c.eax = c.esp;  // 0061DE5C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0061DE5E mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0061DE62 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0061DE69);  // 0061DE64 call 0x0011E750
    c.edx = R32(c.esp + 0x14u);  // 0061DE69 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0061DE6D push edx
    c.eax = c.esp + 0x70u;  // 0061DE6E lea eax, [esp+0x70]
    Push(c, c.eax);  // 0061DE72 push eax
    CallAt(c, R32(0x922AC0u), 0x0061DE79);  // 0061DE73 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0061DE79 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0061DE7B mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061DE7F mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 0061DE82 mov ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edx);  // 0061DE86 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0061DE8A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0061DE8D push ecx
    c.edx = c.esp + 0x6Cu;  // 0061DE8E lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0061DE92 push edx
    W32(c.esp + 0x54u, c.eax);  // 0061DE93 mov [esp+0x54], eax
    CallAt(c, R32(0x922AB8u), 0x0061DE9D);  // 0061DE97 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0061DE9D mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0061DE9F mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061DEA3 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0061DEA6 mov ecx, [0x00921F04]
    W32(c.esp + 0x44u, c.edx);  // 0061DEAC mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0061DEB0 mov eax, [eax+0x08]
    c.edx = R32(0x8C9F44u);  // 0061DEB3 mov edx, [0x008C9F44]
    Push(c, c.edx);  // 0061DEB9 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 0061DEBA mov [esp+0x4C], eax
    c.eax = R32(c.ecx + 0x880u);  // 0061DEBE mov eax, [ecx+0x880]
    c.ecx = c.esp + 0x50u;  // 0061DEC4 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0061DEC8 push ecx
    c.edx = c.esp + 0x48u;  // 0061DEC9 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0061DECD push edx
    Push(c, 0x54E3B2B6u);  // 0061DECE push 0x54E3B2B6
    Push(c, c.eax);  // 0061DED3 push eax
    CallAt(c, R32(0x9224C0u), 0x0061DEDA);  // 0061DED4 call [0x009224C0]
    c.eax = R32(0x921F04u);  // 0061DEDA mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x880u);  // 0061DEDF mov esi, [eax+0x880]
    Push(c, 0xCu);  // 0061DEE5 push 0x0C
    CallAt(c, R32(0x922928u), 0x0061DEED);  // 0061DEE7 call [0x00922928]
    c.esp = c.esp + 0x30u;  // 0061DEED add esp, 0x30
    if (c.eax != c.ebx) {  // 0061DEF2 jz 0x0061DF06
        W32(c.eax, 0x7F5BA0u);  // 0061DEF4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60B920u);  // 0061DEFA mov dword ptr [eax+0x04], 0x60B920
        W32(c.eax + 0x8u, c.esi);  // 0061DF01 mov [eax+0x08], esi
        goto loc_0061DF08;  // 0061DF04 jmp 0x0061DF08
    }
    c.eax = 0u;  // 0061DF06 xor eax, eax
loc_0061DF08:
    Push(c, c.ebx);  // 0061DF08 push ebx
    Push(c, c.eax);  // 0061DF09 push eax
    Push(c, c.esi);  // 0061DF0A push esi
    Push(c, c.ebx);  // 0061DF0B push ebx
    Push(c, c.ebx);  // 0061DF0C push ebx
    Push(c, c.ebx);  // 0061DF0D push ebx
    CallAt(c, R32(0x92216Cu), 0x0061DF14);  // 0061DF0E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0061DF14 add esp, 0x18
    c.eax = 0x54E3B2B6u;  // 0061DF17 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0061DF1C push eax
    Push(c, c.ecx);  // 0061DF1D push ecx
    c.ecx = R32(0x921F04u);  // 0061DF1E mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x880u);  // 0061DF24 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 0061DF2A mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0061DF2C mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0061DF30 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0061DF37);  // 0061DF32 call 0x0011E570
    c.eax = R32(0x921F04u);  // 0061DF37 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0061DF3C mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 0061DF42 mov eax, [eax+0x880]
    Push(c, c.ecx);  // 0061DF48 push ecx
    Push(c, c.eax);  // 0061DF49 push eax
    CallAt(c, R32(0x92268Cu), 0x0061DF50);  // 0061DF4A call [0x0092268C]
    c.eax = R32(c.esp + 0x20u);  // 0061DF50 mov eax, [esp+0x20]
    c.ecx = R32(0x921F04u);  // 0061DF54 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x880u);  // 0061DF5A mov edx, [ecx+0x880]
    Push(c, c.eax);  // 0061DF60 push eax
    Push(c, c.edx);  // 0061DF61 push edx
    CallAt(c, R32(0x922DF4u), 0x0061DF68);  // 0061DF62 call [0x00922DF4]
    goto loc_0061E26C;  // 0061DF68 jmp 0x0061E26C
loc_0061DF6D:
    W32(c.esp + 0x24u, c.esi);  // 0061DF6D mov [esp+0x24], esi
    if (c.xmm[2].f[0] > F(c.esp + 0x24u)) {  // 0061DF76 jbe 0x0061DF7F
        c.eax = 0x1u;  // 0061DF78 mov eax, 0x01
        goto loc_0061DF81;  // 0061DF7D jmp 0x0061DF81
    }
    c.eax = 0u;  // 0061DF7F xor eax, eax
loc_0061DF81:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0061DF81 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0061DF88 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0061E0FE;  // 0061DF8C jnp 0x0061E0FE
    c.eax = R32(0x921F04u);  // 0061DF92 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x854u);  // 0061DF97 mov ecx, [eax+0x854]
    Push(c, c.ecx);  // 0061DF9D push ecx
    CallAt(c, R32(0x922DF0u), 0x0061DFA4);  // 0061DF9E call [0x00922DF0]
    FstpF(c, c.esp + 0x14u);  // 0061DFA4 fstp [esp+0x14]
    c.edx = R32(0x921F04u);  // 0061DFA8 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0061DFAE mov eax, [edx+0x854]
    Push(c, 0x40800000u);  // 0061DFB4 push 0x40800000
    Push(c, c.eax);  // 0061DFB9 push eax
    CallAt(c, R32(0x922DF4u), 0x0061DFC0);  // 0061DFBA call [0x00922DF4]
    c.ecx = R32(0x921F04u);  // 0061DFC0 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x854u);  // 0061DFC6 mov eax, [ecx+0x854]
    c.edx = c.esp + 0x18u;  // 0061DFCC lea edx, [esp+0x18]
    Push(c, c.edx);  // 0061DFD0 push edx
    Push(c, c.eax);  // 0061DFD1 push eax
    CallAt(c, R32(0x922688u), 0x0061DFD8);  // 0061DFD2 call [0x00922688]
    c.esp = c.esp + 0x14u;  // 0061DFD8 add esp, 0x14
    Push(c, 0x83AD18u);  // 0061DFDB push 0x83AD18
    Push(c, c.ecx);  // 0061DFE0 push ecx
    c.ecx = R32(0x921F04u);  // 0061DFE1 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x854u);  // 0061DFE7 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 0061DFED mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0061DFEF mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0061DFF3 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0061DFFA);  // 0061DFF5 call 0x0011E750
    c.eax = R32(c.esp + 0x14u);  // 0061DFFA mov eax, [esp+0x14]
    Push(c, c.eax);  // 0061DFFE push eax
    c.ecx = c.esp + 0x70u;  // 0061DFFF lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0061E003 push ecx
    CallAt(c, R32(0x922AC0u), 0x0061E00A);  // 0061E004 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0061E00A mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0061E00C mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061E010 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0061E013 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061E017 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 0061E01A mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0061E01E push eax
    c.ecx = c.esp + 0x6Cu;  // 0061E01F lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0061E023 push ecx
    W32(c.esp + 0x54u, c.edx);  // 0061E024 mov [esp+0x54], edx
    CallAt(c, R32(0x922AB8u), 0x0061E02E);  // 0061E028 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0061E02E mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 0061E030 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061E034 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0061E037 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061E03B mov edx, [eax+0x08]
    c.ecx = R32(0x8C9F44u);  // 0061E03E mov ecx, [0x008C9F44]
    c.eax = R32(0x921F04u);  // 0061E044 mov eax, [0x00921F04]
    Push(c, c.ecx);  // 0061E049 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0061E04A mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x854u);  // 0061E04E mov eax, [eax+0x854]
    c.edx = c.esp + 0x50u;  // 0061E054 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0061E058 push edx
    c.ecx = c.esp + 0x48u;  // 0061E059 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0061E05D push ecx
    Push(c, 0x54E3B2B6u);  // 0061E05E push 0x54E3B2B6
    Push(c, c.eax);  // 0061E063 push eax
    CallAt(c, R32(0x9224C0u), 0x0061E06A);  // 0061E064 call [0x009224C0]
    c.edx = R32(0x921F04u);  // 0061E06A mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x854u);  // 0061E070 mov esi, [edx+0x854]
    Push(c, 0xCu);  // 0061E076 push 0x0C
    CallAt(c, R32(0x922928u), 0x0061E07E);  // 0061E078 call [0x00922928]
    c.esp = c.esp + 0x30u;  // 0061E07E add esp, 0x30
    if (c.eax != c.ebx) {  // 0061E083 jz 0x0061E097
        W32(c.eax, 0x7F5BA0u);  // 0061E085 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60B920u);  // 0061E08B mov dword ptr [eax+0x04], 0x60B920
        W32(c.eax + 0x8u, c.esi);  // 0061E092 mov [eax+0x08], esi
        goto loc_0061E099;  // 0061E095 jmp 0x0061E099
    }
    c.eax = 0u;  // 0061E097 xor eax, eax
loc_0061E099:
    Push(c, c.ebx);  // 0061E099 push ebx
    Push(c, c.eax);  // 0061E09A push eax
    Push(c, c.esi);  // 0061E09B push esi
    Push(c, c.ebx);  // 0061E09C push ebx
    Push(c, c.ebx);  // 0061E09D push ebx
    Push(c, c.ebx);  // 0061E09E push ebx
    CallAt(c, R32(0x92216Cu), 0x0061E0A5);  // 0061E09F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0061E0A5 add esp, 0x18
    c.eax = 0x54E3B2B6u;  // 0061E0A8 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0061E0AD push eax
    Push(c, c.ecx);  // 0061E0AE push ecx
    c.ecx = R32(0x921F04u);  // 0061E0AF mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x854u);  // 0061E0B5 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 0061E0BB mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0061E0BD mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0061E0C1 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0061E0C8);  // 0061E0C3 call 0x0011E570
    c.eax = R32(0x921F04u);  // 0061E0C8 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0061E0CD mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x854u);  // 0061E0D3 mov eax, [eax+0x854]
    Push(c, c.ecx);  // 0061E0D9 push ecx
    Push(c, c.eax);  // 0061E0DA push eax
    CallAt(c, R32(0x92268Cu), 0x0061E0E1);  // 0061E0DB call [0x0092268C]
    c.eax = R32(c.esp + 0x20u);  // 0061E0E1 mov eax, [esp+0x20]
    c.ecx = R32(0x921F04u);  // 0061E0E5 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x854u);  // 0061E0EB mov edx, [ecx+0x854]
    Push(c, c.eax);  // 0061E0F1 push eax
    Push(c, c.edx);  // 0061E0F2 push edx
    CallAt(c, R32(0x922DF4u), 0x0061E0F9);  // 0061E0F3 call [0x00922DF4]
    goto loc_0061E26C;  // 0061E0F9 jmp 0x0061E26C
loc_0061E0FE:
    W32(c.esp + 0x24u, c.edx);  // 0061E0FE mov [esp+0x24], edx
    if (c.xmm[2].f[0] > F(c.esp + 0x24u)) {  // 0061E107 jbe 0x0061E110
        c.eax = 0x1u;  // 0061E109 mov eax, 0x01
        goto loc_0061E112;  // 0061E10E jmp 0x0061E112
    }
    c.eax = 0u;  // 0061E110 xor eax, eax
loc_0061E112:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0061E112 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0061E119 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = R32(0x921F04u);  // 0061E11D mov eax, [0x00921F04]
    if (EvenParity(ua & ub)) {  // 0061E122 jnp 0x0061E248
        c.ecx = R32(c.eax + 0x960u);  // 0061E128 mov ecx, [eax+0x960]
        Push(c, c.ecx);  // 0061E12E push ecx
        CallAt(c, R32(0x922DF0u), 0x0061E135);  // 0061E12F call [0x00922DF0]
        FstpF(c, c.esp + 0x14u);  // 0061E135 fstp [esp+0x14]
        c.edx = R32(0x921F04u);  // 0061E139 mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x960u);  // 0061E13F mov eax, [edx+0x960]
        Push(c, 0x40800000u);  // 0061E145 push 0x40800000
        Push(c, c.eax);  // 0061E14A push eax
        CallAt(c, R32(0x922DF4u), 0x0061E151);  // 0061E14B call [0x00922DF4]
        c.ecx = R32(0x921F04u);  // 0061E151 mov ecx, [0x00921F04]
        c.eax = R32(c.ecx + 0x960u);  // 0061E157 mov eax, [ecx+0x960]
        c.edx = c.esp + 0x18u;  // 0061E15D lea edx, [esp+0x18]
        Push(c, c.edx);  // 0061E161 push edx
        Push(c, c.eax);  // 0061E162 push eax
        CallAt(c, R32(0x922688u), 0x0061E169);  // 0061E163 call [0x00922688]
        c.esp = c.esp + 0x14u;  // 0061E169 add esp, 0x14
        Push(c, 0x83AD18u);  // 0061E16C push 0x83AD18
        Push(c, c.ecx);  // 0061E171 push ecx
        c.ecx = R32(0x921F04u);  // 0061E172 mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x960u);  // 0061E178 mov edx, [ecx+0x960]
        c.eax = c.esp;  // 0061E17E mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0061E180 mov [esp+0x2C], esp
        W32(c.eax, c.edx);  // 0061E184 mov [eax], edx
        CallAt(c, 0x0011E750, 0x0061E18B);  // 0061E186 call 0x0011E750
        c.esi = R32(0x8C9F44u);  // 0061E18B mov esi, [0x008C9F44]
        c.esp = c.esp + 0x8u;  // 0061E191 add esp, 0x08
        c.eax = c.esp + 0x64u;  // 0061E194 lea eax, [esp+0x64]
        Push(c, c.eax);  // 0061E198 push eax
        c.ecx = c.esp + 0x10u;  // 0061E199 lea ecx, [esp+0x10]
        CallAt(c, 0x00119B30, 0x0061E1A2);  // 0061E19D call 0x00119B30
        c.ecx = c.esp + 0x58u;  // 0061E1A2 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0061E1A6 push ecx
        c.ecx = c.esp + 0x10u;  // 0061E1A7 lea ecx, [esp+0x10]
        c.edi = c.eax;  // 0061E1AB mov edi, eax
        CallAt(c, 0x00119AF0, 0x0061E1B2);  // 0061E1AD call 0x00119AF0
        c.edx = R32(0x921F04u);  // 0061E1B2 mov edx, [0x00921F04]
        c.ecx = R32(c.edx + 0x960u);  // 0061E1B8 mov ecx, [edx+0x960]
        Push(c, c.esi);  // 0061E1BE push esi
        Push(c, c.edi);  // 0061E1BF push edi
        Push(c, c.eax);  // 0061E1C0 push eax
        Push(c, 0x54E3B2B6u);  // 0061E1C1 push 0x54E3B2B6
        Push(c, c.ecx);  // 0061E1C6 push ecx
        CallAt(c, R32(0x9224C0u), 0x0061E1CD);  // 0061E1C7 call [0x009224C0]
        c.ecx = R32(0x921F04u);  // 0061E1CD mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x960u);  // 0061E1D3 mov edx, [ecx+0x960]
        c.esp = c.esp + 0x10u;  // 0061E1D9 add esp, 0x10
        c.eax = c.esp;  // 0061E1DC mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0061E1DE mov [esp+0x28], esp
        Push(c, 0x60B920u);  // 0061E1E2 push 0x60B920
        Push(c, c.ebx);  // 0061E1E7 push ebx
        Push(c, c.ebx);  // 0061E1E8 push ebx
        Push(c, c.ebx);  // 0061E1E9 push ebx
        Push(c, c.ebx);  // 0061E1EA push ebx
        W32(c.eax, c.edx);  // 0061E1EB mov [eax], edx
        CallAt(c, 0x0011A910, 0x0061E1F2);  // 0061E1ED call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0061E1F2 add esp, 0x18
        c.eax = 0x54E3B2B6u;  // 0061E1F5 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 0061E1FA push eax
        Push(c, c.ecx);  // 0061E1FB push ecx
        c.ecx = R32(0x921F04u);  // 0061E1FC mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x960u);  // 0061E202 mov edx, [ecx+0x960]
        c.eax = c.esp;  // 0061E208 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0061E20A mov [esp+0x2C], esp
        W32(c.eax, c.edx);  // 0061E20E mov [eax], edx
        CallAt(c, 0x0011E570, 0x0061E215);  // 0061E210 call 0x0011E570
        c.eax = R32(0x921F04u);  // 0061E215 mov eax, [0x00921F04]
        c.ecx = R32(c.eax + 0x7F8u);  // 0061E21A mov ecx, [eax+0x7F8]
        c.eax = R32(c.eax + 0x960u);  // 0061E220 mov eax, [eax+0x960]
        Push(c, c.ecx);  // 0061E226 push ecx
        Push(c, c.eax);  // 0061E227 push eax
        CallAt(c, R32(0x92268Cu), 0x0061E22E);  // 0061E228 call [0x0092268C]
        c.eax = R32(c.esp + 0x20u);  // 0061E22E mov eax, [esp+0x20]
        c.ecx = R32(0x921F04u);  // 0061E232 mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x960u);  // 0061E238 mov edx, [ecx+0x960]
        Push(c, c.eax);  // 0061E23E push eax
        Push(c, c.edx);  // 0061E23F push edx
        CallAt(c, R32(0x922DF4u), 0x0061E246);  // 0061E240 call [0x00922DF4]
        goto loc_0061E26C;  // 0061E246 jmp 0x0061E26C
    }
    if (c.eax != c.ebx) {  // 0061E24A jz 0x0061E251
        c.eax = c.eax + 0x4u;  // 0061E24C add eax, 0x04
        goto loc_0061E253;  // 0061E24F jmp 0x0061E253
    }
    c.eax = 0u;  // 0061E251 xor eax, eax
loc_0061E253:
    c.eax = R32(c.eax);  // 0061E253 mov eax, [eax]
    Push(c, c.ecx);  // 0061E255 push ecx
    c.ecx = c.esp;  // 0061E256 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0061E258 mov [esp+0x28], esp
    Push(c, 0x60B920u);  // 0061E25C push 0x60B920
    Push(c, c.ebx);  // 0061E261 push ebx
    Push(c, c.ebx);  // 0061E262 push ebx
    Push(c, c.ebx);  // 0061E263 push ebx
    Push(c, c.ebx);  // 0061E264 push ebx
    W32(c.ecx, c.eax);  // 0061E265 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0061E26C);  // 0061E267 call 0x0011A910
loc_0061E26C:
    c.eax = R32(0x921F04u);  // 0061E26C mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0061E271 add esp, 0x18
    if (c.eax != c.ebx) {  // 0061E276 jz 0x0061E27D
        c.esi = c.eax + 0x4u;  // 0061E278 lea esi, [eax+0x04]
        goto loc_0061E27F;  // 0061E27B jmp 0x0061E27F
    }
    c.esi = 0u;  // 0061E27D xor esi, esi
loc_0061E27F:
    c.ecx = c.esp + 0x24u;  // 0061E27F lea ecx, [esp+0x24]
    Push(c, 0x80E728u);  // 0061E283 push 0x80E728
    Push(c, c.ecx);  // 0061E288 push ecx
    CallAt(c, 0x0011D890, 0x0061E28E);  // 0061E289 call 0x0011D890
    c.eax = R32(c.eax);  // 0061E28E mov eax, [eax]
    c.ecx = R32(c.esi);  // 0061E290 mov ecx, [esi]
    Push(c, c.eax);  // 0061E292 push eax
    Push(c, c.ecx);  // 0061E293 push ecx
    CallAt(c, R32(0x9221A4u), 0x0061E29A);  // 0061E294 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0061E29A add esp, 0x10
    Push(c, 0x7F58FCu);  // 0061E29D push 0x7F58FC
    c.ecx = c.esp + 0x18u;  // 0061E2A2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061E2AB);  // 0061E2A6 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0061E2AB mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0061E2B1 mov eax, [edx+0x880]
    Push(c, c.ebx);  // 0061E2B7 push ebx
    Push(c, c.ebx);  // 0061E2B8 push ebx
    c.ecx = c.esp + 0x1Cu;  // 0061E2B9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0061E2BD push ecx
    Push(c, c.eax);  // 0061E2BE push eax
    W32(c.esp + 0xA0u, 0x3u);  // 0061E2BF mov dword ptr [esp+0xA0], 0x03
    CallAt(c, R32(0x92220Cu), 0x0061E2D0);  // 0061E2CA call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0061E2D0 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0061E2D3 lea ecx, [esp+0x14]
    W32(c.esp + 0x90u, 0xFFFFFFFFu);  // 0061E2D7 mov dword ptr [esp+0x90], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061E2E7);  // 0061E2E2 call 0x0011D640
    if (uint32_t(R8(c.esp + 0x18u)) != (c.ebx & 0xFF)) {  // 0061E2EB jz 0x0061E37D
        Push(c, 0x40A00000u);  // 0061E2F1 push 0x40A00000
        CallAt(c, 0x0011E4F0, 0x0061E2FB);  // 0061E2F6 call 0x0011E4F0
        c.edx = R32(c.esp + 0x10u);  // 0061E2FB mov edx, [esp+0x10]
        Push(c, c.edx);  // 0061E2FF push edx
        c.eax = c.esp + 0x6Cu;  // 0061E300 lea eax, [esp+0x6C]
        Push(c, c.eax);  // 0061E304 push eax
        CallAt(c, R32(0x922AC0u), 0x0061E30B);  // 0061E305 call [0x00922AC0]
        c.ecx = R32(c.eax);  // 0061E30B mov ecx, [eax]
        W32(c.esp + 0x40u, c.ecx);  // 0061E30D mov [esp+0x40], ecx
        c.edx = R32(c.eax + 0x4u);  // 0061E311 mov edx, [eax+0x04]
        c.ecx = R32(c.esp + 0x18u);  // 0061E314 mov ecx, [esp+0x18]
        W32(c.esp + 0x44u, c.edx);  // 0061E318 mov [esp+0x44], edx
        c.eax = R32(c.eax + 0x8u);  // 0061E31C mov eax, [eax+0x08]
        Push(c, c.ecx);  // 0061E31F push ecx
        c.edx = c.esp + 0x68u;  // 0061E320 lea edx, [esp+0x68]
        Push(c, c.edx);  // 0061E324 push edx
        W32(c.esp + 0x50u, c.eax);  // 0061E325 mov [esp+0x50], eax
        CallAt(c, R32(0x922AB8u), 0x0061E32F);  // 0061E329 call [0x00922AB8]
        c.ecx = R32(c.eax);  // 0061E32F mov ecx, [eax]
        W32(c.esp + 0x3Cu, c.ecx);  // 0061E331 mov [esp+0x3C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0061E335 mov edx, [eax+0x04]
        W32(c.esp + 0x40u, c.edx);  // 0061E338 mov [esp+0x40], edx
        c.eax = R32(c.eax + 0x8u);  // 0061E33C mov eax, [eax+0x08]
        Push(c, 0x1u);  // 0061E33F push 0x01
        W32(c.esp + 0x48u, c.eax);  // 0061E341 mov [esp+0x48], eax
        c.eax = R32(0x921F04u);  // 0061E345 mov eax, [0x00921F04]
        c.ecx = c.esp + 0x4Cu;  // 0061E34A lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 0061E34E push ecx
        c.ecx = R32(c.eax + 0x880u);  // 0061E34F mov ecx, [eax+0x880]
        c.edx = c.esp + 0x44u;  // 0061E355 lea edx, [esp+0x44]
        Push(c, c.edx);  // 0061E359 push edx
        Push(c, c.ecx);  // 0061E35A push ecx
        CallAt(c, R32(0x9226F8u), 0x0061E361);  // 0061E35B call [0x009226F8]
        c.eax = R32(0x921F04u);  // 0061E361 mov eax, [0x00921F04]
        c.edx = R32(c.eax + 0x7F8u);  // 0061E366 mov edx, [eax+0x7F8]
        c.eax = R32(c.eax + 0x880u);  // 0061E36C mov eax, [eax+0x880]
        Push(c, c.edx);  // 0061E372 push edx
        Push(c, c.eax);  // 0061E373 push eax
        CallAt(c, R32(0x92268Cu), 0x0061E37A);  // 0061E374 call [0x0092268C]
        c.esp = c.esp + 0x2Cu;  // 0061E37A add esp, 0x2C
    }
    if (uint32_t(R8(c.esp + 0x1Cu)) != (c.ebx & 0xFF)) {  // 0061E381 jz 0x0061E413
        Push(c, 0x40A00000u);  // 0061E387 push 0x40A00000
        CallAt(c, 0x0011E4F0, 0x0061E391);  // 0061E38C call 0x0011E4F0
        c.ecx = R32(c.esp + 0x10u);  // 0061E391 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 0061E395 push ecx
        c.edx = c.esp + 0x6Cu;  // 0061E396 lea edx, [esp+0x6C]
        Push(c, c.edx);  // 0061E39A push edx
        CallAt(c, R32(0x922AC0u), 0x0061E3A1);  // 0061E39B call [0x00922AC0]
        c.ecx = R32(c.eax);  // 0061E3A1 mov ecx, [eax]
        W32(c.esp + 0x40u, c.ecx);  // 0061E3A3 mov [esp+0x40], ecx
        c.edx = R32(c.eax + 0x4u);  // 0061E3A7 mov edx, [eax+0x04]
        c.ecx = R32(c.esp + 0x18u);  // 0061E3AA mov ecx, [esp+0x18]
        W32(c.esp + 0x44u, c.edx);  // 0061E3AE mov [esp+0x44], edx
        c.eax = R32(c.eax + 0x8u);  // 0061E3B2 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 0061E3B5 push ecx
        c.edx = c.esp + 0x68u;  // 0061E3B6 lea edx, [esp+0x68]
        Push(c, c.edx);  // 0061E3BA push edx
        W32(c.esp + 0x50u, c.eax);  // 0061E3BB mov [esp+0x50], eax
        CallAt(c, R32(0x922AB8u), 0x0061E3C5);  // 0061E3BF call [0x00922AB8]
        c.ecx = R32(c.eax);  // 0061E3C5 mov ecx, [eax]
        W32(c.esp + 0x3Cu, c.ecx);  // 0061E3C7 mov [esp+0x3C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0061E3CB mov edx, [eax+0x04]
        W32(c.esp + 0x40u, c.edx);  // 0061E3CE mov [esp+0x40], edx
        c.eax = R32(c.eax + 0x8u);  // 0061E3D2 mov eax, [eax+0x08]
        Push(c, 0x1u);  // 0061E3D5 push 0x01
        W32(c.esp + 0x48u, c.eax);  // 0061E3D7 mov [esp+0x48], eax
        c.eax = R32(0x921F04u);  // 0061E3DB mov eax, [0x00921F04]
        c.ecx = c.esp + 0x4Cu;  // 0061E3E0 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 0061E3E4 push ecx
        c.ecx = R32(c.eax + 0x960u);  // 0061E3E5 mov ecx, [eax+0x960]
        c.edx = c.esp + 0x44u;  // 0061E3EB lea edx, [esp+0x44]
        Push(c, c.edx);  // 0061E3EF push edx
        Push(c, c.ecx);  // 0061E3F0 push ecx
        CallAt(c, R32(0x9226F8u), 0x0061E3F7);  // 0061E3F1 call [0x009226F8]
        c.eax = R32(0x921F04u);  // 0061E3F7 mov eax, [0x00921F04]
        c.edx = R32(c.eax + 0x7F8u);  // 0061E3FC mov edx, [eax+0x7F8]
        c.eax = R32(c.eax + 0x960u);  // 0061E402 mov eax, [eax+0x960]
        Push(c, c.edx);  // 0061E408 push edx
        Push(c, c.eax);  // 0061E409 push eax
        CallAt(c, R32(0x92268Cu), 0x0061E410);  // 0061E40A call [0x0092268C]
        c.esp = c.esp + 0x2Cu;  // 0061E410 add esp, 0x2C
    }
    if (uint32_t(R8(c.esp + 0x20u)) != (c.ebx & 0xFF)) {  // 0061E417 jz 0x0061E4AC
        Push(c, 0x40A00000u);  // 0061E41D push 0x40A00000
        CallAt(c, 0x0011E4F0, 0x0061E427);  // 0061E422 call 0x0011E4F0
        c.ecx = R32(c.esp + 0x10u);  // 0061E427 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 0061E42B push ecx
        c.edx = c.esp + 0x78u;  // 0061E42C lea edx, [esp+0x78]
        Push(c, c.edx);  // 0061E430 push edx
        CallAt(c, R32(0x922AC0u), 0x0061E437);  // 0061E431 call [0x00922AC0]
        c.ecx = R32(c.eax);  // 0061E437 mov ecx, [eax]
        W32(c.esp + 0x4Cu, c.ecx);  // 0061E439 mov [esp+0x4C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0061E43D mov edx, [eax+0x04]
        c.ecx = R32(c.esp + 0x18u);  // 0061E440 mov ecx, [esp+0x18]
        W32(c.esp + 0x50u, c.edx);  // 0061E444 mov [esp+0x50], edx
        c.eax = R32(c.eax + 0x8u);  // 0061E448 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 0061E44B push ecx
        c.edx = c.esp + 0x8Cu;  // 0061E44C lea edx, [esp+0x8C]
        Push(c, c.edx);  // 0061E453 push edx
        W32(c.esp + 0x5Cu, c.eax);  // 0061E454 mov [esp+0x5C], eax
        CallAt(c, R32(0x922AB8u), 0x0061E45E);  // 0061E458 call [0x00922AB8]
        c.ecx = R32(c.eax);  // 0061E45E mov ecx, [eax]
        W32(c.esp + 0x60u, c.ecx);  // 0061E460 mov [esp+0x60], ecx
        c.edx = R32(c.eax + 0x4u);  // 0061E464 mov edx, [eax+0x04]
        W32(c.esp + 0x64u, c.edx);  // 0061E467 mov [esp+0x64], edx
        c.eax = R32(c.eax + 0x8u);  // 0061E46B mov eax, [eax+0x08]
        Push(c, 0x1u);  // 0061E46E push 0x01
        W32(c.esp + 0x6Cu, c.eax);  // 0061E470 mov [esp+0x6C], eax
        c.eax = R32(0x921F04u);  // 0061E474 mov eax, [0x00921F04]
        c.ecx = c.esp + 0x58u;  // 0061E479 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0061E47D push ecx
        c.ecx = R32(c.eax + 0x854u);  // 0061E47E mov ecx, [eax+0x854]
        c.edx = c.esp + 0x68u;  // 0061E484 lea edx, [esp+0x68]
        Push(c, c.edx);  // 0061E488 push edx
        Push(c, c.ecx);  // 0061E489 push ecx
        CallAt(c, R32(0x9226F8u), 0x0061E490);  // 0061E48A call [0x009226F8]
        c.eax = R32(0x921F04u);  // 0061E490 mov eax, [0x00921F04]
        c.edx = R32(c.eax + 0x7F8u);  // 0061E495 mov edx, [eax+0x7F8]
        c.eax = R32(c.eax + 0x854u);  // 0061E49B mov eax, [eax+0x854]
        Push(c, c.edx);  // 0061E4A1 push edx
        Push(c, c.eax);  // 0061E4A2 push eax
        CallAt(c, R32(0x92268Cu), 0x0061E4A9);  // 0061E4A3 call [0x0092268C]
        c.esp = c.esp + 0x2Cu;  // 0061E4A9 add esp, 0x2C
    }
    c.ecx = R32(c.esp + 0x88u);  // 0061E4AC mov ecx, [esp+0x88]
    c.edi = Pop(c);  // 0061E4B3 pop edi
    c.esi = Pop(c);  // 0061E4B4 pop esi
    W32(c.fs_base, c.ecx);  // 0061E4B5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061E4BC pop ebx
    c.esp = c.esp + 0x88u;  // 0061E4BD add esp, 0x88
    return Ret(c);  // 0061E4C3 ret
}

// BroLvl_pianlupo_Ev4BridgeRunners (0061ED10): calls the script interface's Scr_EndOn, the script interface's ScrActor_SetInt_7e8, the script interface's Ent_SetSightFlags, the script interface's Ent_Set29C, Scr_WaitTill ("runner1"), the script interface's GScr_GetNode ("targetname", "ev4_bridge_spawners_goal1"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill ("runner2"), the script interface's GScr_GetNode ("targetname", "ev4_bridge_spawners_goal2"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill ("runner3"), the script interface's GScr_GetNode ("targetname", "ev4_bridge_spawners_goal3"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill ("runner4"), ScrIface_Call1CC ("targetname", "ev4_bridge_spawners_goal4"), the script interface's GScr_SetGoalPosFromNode, the script interface's ScrActor_SetInt_7e8, the script interface's Ent_SetSightFlags, ScrField_run_combatanim ("walker1"), BroLvl_pianlupo_SetKeyField_BEE60_61A7B0, ScrField_h93348a05, BroLvl_pianlupo_SetKeyField_BEE60_61A730, ScrField_h93348a05, ScrField_run_combatanim, Scr_StartThread_ent_str_PROLOGUE, Scr_WaitTill, ScrIface_Call1CC ("targetname", "ev4_bridge_spawners_goal1"), the script interface's GScr_SetGoalPosFromNode, BroLvl_pianlupo_SetKeyField_BEE60_61A7B0, ScrField_run_combatanim, BroLvl_pianlupo_SetKeyField_BEE60_61A730, ScrField_h93348a05, ScrObj_SetHandle_D14, the script interface's Ent_SetSightFlags, the script interface's Ent_Set29C, ScrField_run_combatanim ("walker2"), BroLvl_pianlupo_SetKeyField_BEE60_61A7B0, ScrField_h93348a05, BroLvl_pianlupo_SetKeyField_BEE60_61A730, ScrField_h93348a05, ScrField_run_combatanim, Scr_StartThread_ent_str_PROLOGUE, Scr_WaitTill, ScrIface_Call1CC ("targetname", "ev4_bridge_spawners_goal2"), the script interface's GScr_SetGoalPosFromNode, Scr_StartThreadFunctor1, BroLvl_pianlupo_SetKeyField_BEE60_61A7B0, ScrField_run_combatanim, BroLvl_pianlupo_SetKeyField_BEE60_61A730, ScrField_h93348a05, ScrObj_SetHandle_D14, the script interface's Ent_SetSightFlags, the script interface's Ent_Set29C, Scr_StartThread_ent_i_PROLOGUE ("kubel1"), Scr_StartThreadFunctor1, Scr_WaitTill, Scr_StartThread_ent_i_PROLOGUE ("kubel2"), Scr_StartThreadFunctor1, Scr_WaitTill, the script interface's Scr_QueueNotify, ScrIface_Call1CC ("targetname", "ev4_bridge_spawners_goal2"), the script interface's GScr_SetGoalPosFromNode, ScrObj_SetHandle_D14, the script interface's Ent_SetSightFlags, Scr_StartThreadFunctor1, the script interface's Ent_Set29C (notify hashes 0xFFFFFFFF, 0xC47369F0); sets to 1 the bytes +0x28, +0x24 of an object it holds (the level object for a notify); threads of BroLvl_piano_lupo_Ev4Walkers; in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev4BridgeRunners(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0061ED10 push 0xFFFFFFFF
    Push(c, 0x354CB8u);  // 0061ED12 push 0x354CB8
    c.eax = R32(c.fs_base);  // 0061ED17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061ED1D push eax
    W32(c.fs_base, c.esp);  // 0061ED1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0061ED25 sub esp, 0x0C
    Push(c, c.ebx);  // 0061ED28 push ebx
    Push(c, c.ebp);  // 0061ED29 push ebp
    Push(c, c.esi);  // 0061ED2A push esi
    Push(c, c.edi);  // 0061ED2B push edi
    c.esi = R32(c.esp + 0x2Cu);  // 0061ED2C mov esi, [esp+0x2C]
    Push(c, 0x6730AE8u);  // 0061ED30 push 0x6730AE8
    c.ebx = 0u;  // 0061ED35 xor ebx, ebx
    Push(c, c.esi);  // 0061ED37 push esi
    W32(c.esp + 0x2Cu, c.ebx);  // 0061ED38 mov [esp+0x2C], ebx
    CallAt(c, R32(0x922188u), 0x0061ED42);  // 0061ED3C call [0x00922188]
    Push(c, 0x1u);  // 0061ED42 push 0x01
    Push(c, c.esi);  // 0061ED44 push esi
    CallAt(c, R32(0x922D14u), 0x0061ED4B);  // 0061ED45 call [0x00922D14]
    Push(c, 0x1u);  // 0061ED4B push 0x01
    Push(c, 0x1u);  // 0061ED4D push 0x01
    Push(c, 0x1u);  // 0061ED4F push 0x01
    Push(c, c.esi);  // 0061ED51 push esi
    CallAt(c, R32(0x9223A0u), 0x0061ED58);  // 0061ED52 call [0x009223A0]
    Push(c, c.ebx);  // 0061ED58 push ebx
    Push(c, c.esi);  // 0061ED59 push esi
    CallAt(c, R32(0x92255Cu), 0x0061ED60);  // 0061ED5A call [0x0092255C]
    c.eax = c.esp + 0x58u;  // 0061ED60 lea eax, [esp+0x58]
    Push(c, 0x8102FCu);  // 0061ED64 push 0x8102FC
    Push(c, c.eax);  // 0061ED69 push eax
    CallAt(c, 0x0011D7C0, 0x0061ED6F);  // 0061ED6A call 0x0011D7C0
    c.esp = c.esp + 0x30u;  // 0061ED6F add esp, 0x30
    if ((c.eax & 0xFF) == 0) goto loc_0061EE08;  // 0061ED74 jz 0x0061EE08
    c.eax = R32(0x921F04u);  // 0061ED7A mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 0061ED81 jz 0x0061ED88
        c.ecx = c.eax + 0x4u;  // 0061ED83 lea ecx, [eax+0x04]
        goto loc_0061ED8A;  // 0061ED86 jmp 0x0061ED8A
    }
    c.ecx = 0u;  // 0061ED88 xor ecx, ecx
loc_0061ED8A:
    c.eax = 0xCE166F92u;  // 0061ED8A mov eax, 0xCE166F92
    Push(c, c.eax);  // 0061ED8F push eax
    Push(c, c.ecx);  // 0061ED90 push ecx
    c.ecx = R32(c.ecx);  // 0061ED91 mov ecx, [ecx]
    c.eax = c.esp;  // 0061ED93 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0061ED95 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0061ED99 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0061EDA0);  // 0061ED9B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0061EDA0 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0061EDA3 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0061EDA8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061EDB1);  // 0061EDAC call 0x0011EB50
    Push(c, 0x8102E0u);  // 0061EDB1 push 0x8102E0
    c.ecx = c.esp + 0x14u;  // 0061EDB6 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0061EDBA mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011EB50, 0x0061EDC4);  // 0061EDBF call 0x0011EB50
    Push(c, c.ebx);  // 0061EDC4 push ebx
    Push(c, c.ebx);  // 0061EDC5 push ebx
    c.edx = c.esp + 0x1Cu;  // 0061EDC6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0061EDCA push edx
    c.eax = c.esp + 0x1Cu;  // 0061EDCB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0061EDCF push eax
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 0061EDD0 mov byte ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221CCu), 0x0061EDDB);  // 0061EDD5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061EDDB add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x2Cu, c.eax);  // 0061EDE1 mov [esp+0x2C], eax
    if (ua == ub) {  // 0061EDE5 jnz 0x0061EDEB
        W32(c.esp + 0x2Cu, c.ebx);  // 0061EDE7 mov [esp+0x2C], ebx
    }
    c.ecx = c.esp + 0x2Cu;  // 0061EDEB lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0061EDEF push ecx
    Push(c, c.esi);  // 0061EDF0 push esi
    CallAt(c, R32(0x922688u), 0x0061EDF7);  // 0061EDF1 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0061EDF7 add esp, 0x08
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0061EDFA mov byte ptr [esp+0x24], 0x01
    c.ecx = c.esp + 0x10u;  // 0061EDFF lea ecx, [esp+0x10]
    goto loc_0061EFFB;  // 0061EE03 jmp 0x0061EFFB
loc_0061EE08:
    c.edx = c.esp + 0x30u;  // 0061EE08 lea edx, [esp+0x30]
    Push(c, 0x8102D8u);  // 0061EE0C push 0x8102D8
    Push(c, c.edx);  // 0061EE11 push edx
    CallAt(c, 0x0011D7C0, 0x0061EE17);  // 0061EE12 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061EE17 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0061EEB9;  // 0061EE1C jz 0x0061EEB9
    c.eax = R32(0x921F04u);  // 0061EE22 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 0061EE29 jz 0x0061EE30
        c.ecx = c.eax + 0x4u;  // 0061EE2B lea ecx, [eax+0x04]
        goto loc_0061EE32;  // 0061EE2E jmp 0x0061EE32
    }
    c.ecx = 0u;  // 0061EE30 xor ecx, ecx
loc_0061EE32:
    c.eax = 0xCE166F92u;  // 0061EE32 mov eax, 0xCE166F92
    Push(c, c.eax);  // 0061EE37 push eax
    Push(c, c.ecx);  // 0061EE38 push ecx
    c.ecx = R32(c.ecx);  // 0061EE39 mov ecx, [ecx]
    c.eax = c.esp;  // 0061EE3B mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0061EE3D mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0061EE41 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0061EE48);  // 0061EE43 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0061EE48 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0061EE4B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0061EE50 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061EE59);  // 0061EE54 call 0x0011EB50
    Push(c, 0x8102BCu);  // 0061EE59 push 0x8102BC
    c.ecx = c.esp + 0x18u;  // 0061EE5E lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 0061EE62 mov byte ptr [esp+0x28], 0x03
    CallAt(c, 0x0011EB50, 0x0061EE6C);  // 0061EE67 call 0x0011EB50
    Push(c, c.ebx);  // 0061EE6C push ebx
    Push(c, c.ebx);  // 0061EE6D push ebx
    c.edx = c.esp + 0x18u;  // 0061EE6E lea edx, [esp+0x18]
    Push(c, c.edx);  // 0061EE72 push edx
    c.eax = c.esp + 0x20u;  // 0061EE73 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0061EE77 push eax
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 0061EE78 mov byte ptr [esp+0x34], 0x04
    CallAt(c, R32(0x9221CCu), 0x0061EE83);  // 0061EE7D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061EE83 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x2Cu, c.eax);  // 0061EE89 mov [esp+0x2C], eax
    if (ua == ub) {  // 0061EE8D jnz 0x0061EE93
        W32(c.esp + 0x2Cu, c.ebx);  // 0061EE8F mov [esp+0x2C], ebx
    }
    c.ecx = c.esp + 0x2Cu;  // 0061EE93 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0061EE97 push ecx
    Push(c, c.esi);  // 0061EE98 push esi
    CallAt(c, R32(0x922688u), 0x0061EE9F);  // 0061EE99 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0061EE9F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0061EEA2 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x3u));  // 0061EEA6 mov byte ptr [esp+0x24], 0x03
    CallAt(c, 0x0011D640, 0x0061EEB0);  // 0061EEAB call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0061EEB0 lea ecx, [esp+0x10]
    goto loc_0061F004;  // 0061EEB4 jmp 0x0061F004
loc_0061EEB9:
    c.edx = c.esp + 0x30u;  // 0061EEB9 lea edx, [esp+0x30]
    Push(c, 0x8102B4u);  // 0061EEBD push 0x8102B4
    Push(c, c.edx);  // 0061EEC2 push edx
    CallAt(c, 0x0011D7C0, 0x0061EEC8);  // 0061EEC3 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061EEC8 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0061EF6A;  // 0061EECD jz 0x0061EF6A
    c.eax = R32(0x921F04u);  // 0061EED3 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 0061EEDA jz 0x0061EEE1
        c.ecx = c.eax + 0x4u;  // 0061EEDC lea ecx, [eax+0x04]
        goto loc_0061EEE3;  // 0061EEDF jmp 0x0061EEE3
    }
    c.ecx = 0u;  // 0061EEE1 xor ecx, ecx
loc_0061EEE3:
    c.eax = 0xCE166F92u;  // 0061EEE3 mov eax, 0xCE166F92
    Push(c, c.eax);  // 0061EEE8 push eax
    Push(c, c.ecx);  // 0061EEE9 push ecx
    c.ecx = R32(c.ecx);  // 0061EEEA mov ecx, [ecx]
    c.eax = c.esp;  // 0061EEEC mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0061EEEE mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0061EEF2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0061EEF9);  // 0061EEF4 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0061EEF9 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0061EEFC push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0061EF01 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061EF0A);  // 0061EF05 call 0x0011EB50
    Push(c, 0x810298u);  // 0061EF0A push 0x810298
    c.ecx = c.esp + 0x18u;  // 0061EF0F lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t(0x5u));  // 0061EF13 mov byte ptr [esp+0x28], 0x05
    CallAt(c, 0x0011EB50, 0x0061EF1D);  // 0061EF18 call 0x0011EB50
    Push(c, c.ebx);  // 0061EF1D push ebx
    Push(c, c.ebx);  // 0061EF1E push ebx
    c.edx = c.esp + 0x18u;  // 0061EF1F lea edx, [esp+0x18]
    Push(c, c.edx);  // 0061EF23 push edx
    c.eax = c.esp + 0x20u;  // 0061EF24 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0061EF28 push eax
    W8(c.esp + 0x34u, uint8_t(0x6u));  // 0061EF29 mov byte ptr [esp+0x34], 0x06
    CallAt(c, R32(0x9221CCu), 0x0061EF34);  // 0061EF2E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061EF34 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x2Cu, c.eax);  // 0061EF3A mov [esp+0x2C], eax
    if (ua == ub) {  // 0061EF3E jnz 0x0061EF44
        W32(c.esp + 0x2Cu, c.ebx);  // 0061EF40 mov [esp+0x2C], ebx
    }
    c.ecx = c.esp + 0x2Cu;  // 0061EF44 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0061EF48 push ecx
    Push(c, c.esi);  // 0061EF49 push esi
    CallAt(c, R32(0x922688u), 0x0061EF50);  // 0061EF4A call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0061EF50 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0061EF53 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x5u));  // 0061EF57 mov byte ptr [esp+0x24], 0x05
    CallAt(c, 0x0011D640, 0x0061EF61);  // 0061EF5C call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0061EF61 lea ecx, [esp+0x10]
    goto loc_0061F004;  // 0061EF65 jmp 0x0061F004
loc_0061EF6A:
    c.edx = c.esp + 0x30u;  // 0061EF6A lea edx, [esp+0x30]
    Push(c, 0x810290u);  // 0061EF6E push 0x810290
    Push(c, c.edx);  // 0061EF73 push edx
    CallAt(c, 0x0011D7C0, 0x0061EF79);  // 0061EF74 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061EF79 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0061F024;  // 0061EF7E jz 0x0061F024
    c.eax = R32(0x921F04u);  // 0061EF84 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 0061EF8B jz 0x0061EF92
        c.ecx = c.eax + 0x4u;  // 0061EF8D lea ecx, [eax+0x04]
        goto loc_0061EF94;  // 0061EF90 jmp 0x0061EF94
    }
    c.ecx = 0u;  // 0061EF92 xor ecx, ecx
loc_0061EF94:
    c.eax = 0xCE166F92u;  // 0061EF94 mov eax, 0xCE166F92
    Push(c, c.eax);  // 0061EF99 push eax
    Push(c, c.ecx);  // 0061EF9A push ecx
    c.ecx = R32(c.ecx);  // 0061EF9B mov ecx, [ecx]
    c.eax = c.esp;  // 0061EF9D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0061EF9F mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0061EFA3 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0061EFAA);  // 0061EFA5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0061EFAA add esp, 0x08
    Push(c, 0x82DDA8u);  // 0061EFAD push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0061EFB2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061EFBB);  // 0061EFB6 call 0x0011EB50
    Push(c, 0x810274u);  // 0061EFBB push 0x810274
    c.ecx = c.esp + 0x30u;  // 0061EFC0 lea ecx, [esp+0x30]
    W8(c.esp + 0x28u, uint8_t(0x7u));  // 0061EFC4 mov byte ptr [esp+0x28], 0x07
    CallAt(c, 0x0011EB50, 0x0061EFCE);  // 0061EFC9 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0061EFCE lea edx, [esp+0x14]
    Push(c, c.edx);  // 0061EFD2 push edx
    c.eax = c.esp + 0x30u;  // 0061EFD3 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0061EFD7 push eax
    c.ecx = c.esp + 0x18u;  // 0061EFD8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0061EFDC push ecx
    W8(c.esp + 0x30u, uint8_t(0x8u));  // 0061EFDD mov byte ptr [esp+0x30], 0x08
    CallAt(c, 0x0011A310, 0x0061EFE7);  // 0061EFE2 call 0x0011A310
    Push(c, c.eax);  // 0061EFE7 push eax
    Push(c, c.esi);  // 0061EFE8 push esi
    CallAt(c, R32(0x922688u), 0x0061EFEF);  // 0061EFE9 call [0x00922688]
    c.esp = c.esp + 0x14u;  // 0061EFEF add esp, 0x14
    W8(c.esp + 0x24u, uint8_t(0x7u));  // 0061EFF2 mov byte ptr [esp+0x24], 0x07
    c.ecx = c.esp + 0x2Cu;  // 0061EFF7 lea ecx, [esp+0x2C]
loc_0061EFFB:
    CallAt(c, 0x0011D640, 0x0061F000);  // 0061EFFB call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0061F000 lea ecx, [esp+0x14]
loc_0061F004:
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0061F004 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0061F00D);  // 0061F008 call 0x0011D640
    Push(c, c.ebx);  // 0061F00D push ebx
    Push(c, c.esi);  // 0061F00E push esi
    CallAt(c, R32(0x922D14u), 0x0061F015);  // 0061F00F call [0x00922D14]
    Push(c, c.ebx);  // 0061F015 push ebx
    Push(c, c.ebx);  // 0061F016 push ebx
    Push(c, c.ebx);  // 0061F017 push ebx
    Push(c, c.esi);  // 0061F018 push esi
    CallAt(c, R32(0x9223A0u), 0x0061F01F);  // 0061F019 call [0x009223A0]
    goto loc_0061F5D0;  // 0061F01F jmp 0x0061F5D0
loc_0061F024:
    c.edx = c.esp + 0x30u;  // 0061F024 lea edx, [esp+0x30]
    Push(c, 0x80E788u);  // 0061F028 push 0x80E788
    Push(c, c.edx);  // 0061F02D push edx
    CallAt(c, 0x0011D7C0, 0x0061F033);  // 0061F02E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061F033 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0061F1C1;  // 0061F038 jz 0x0061F1C1
    c.edi = R32(0x8CA070u);  // 0061F03E mov edi, [0x008CA070]
    Push(c, c.ecx);  // 0061F044 push ecx
    c.eax = c.esp;  // 0061F045 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0061F047 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0061F04B mov [eax], esi
    CallAt(c, 0x001A4400, 0x0061F052);  // 0061F04D call 0x001A4400
    c.ebp = c.eax;  // 0061F052 mov ebp, eax
    c.eax = c.esp;  // 0061F054 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0061F056 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0061F05A mov [eax], esi
    CallAt(c, 0x0061A7B0, 0x0061F061);  // 0061F05C call 0x0061A7B0
    c.ecx = R32(c.ebp);  // 0061F061 mov ecx, [ebp]
    W32(c.eax, c.ecx);  // 0061F064 mov [eax], ecx
    c.eax = c.esp;  // 0061F066 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0061F068 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0061F06C mov [eax], esi
    CallAt(c, 0x001A4010, 0x0061F073);  // 0061F06E call 0x001A4010
    c.ebp = c.eax;  // 0061F073 mov ebp, eax
    c.eax = c.esp;  // 0061F075 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0061F077 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0061F07B mov [eax], esi
    CallAt(c, 0x0061A730, 0x0061F082);  // 0061F07D call 0x0061A730
    c.edx = R32(c.ebp);  // 0061F082 mov edx, [ebp]
    W32(c.eax, c.edx);  // 0061F085 mov [eax], edx
    c.eax = c.esp;  // 0061F087 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0061F089 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0061F08D mov [eax], esi
    CallAt(c, 0x001A4010, 0x0061F094);  // 0061F08F call 0x001A4010
    W32(c.eax, c.edi);  // 0061F094 mov [eax], edi
    c.eax = c.esp;  // 0061F096 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0061F098 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0061F09C mov [eax], esi
    CallAt(c, 0x001A4400, 0x0061F0A3);  // 0061F09E call 0x001A4400
    c.esp = c.esp + 0x4u;  // 0061F0A3 add esp, 0x04
    W32(c.eax, c.edi);  // 0061F0A6 mov [eax], edi
    c.eax = c.esp + 0x30u;  // 0061F0A8 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0061F0AC push eax
    Push(c, c.ecx);  // 0061F0AD push ecx
    c.eax = c.esp;  // 0061F0AE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F0B0 mov [esp+0x1C], esp
    Push(c, 0x60BE20u);  // 0061F0B4 push 0x60BE20
    Push(c, c.ebx);  // 0061F0B9 push ebx
    Push(c, c.ebx);  // 0061F0BA push ebx
    Push(c, c.ebx);  // 0061F0BB push ebx
    Push(c, c.ebx);  // 0061F0BC push ebx
    W32(c.eax, c.esi);  // 0061F0BD mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x0061F0C4);  // 0061F0BF call 0x0045A7C0
    c.eax = R32(0x921F04u);  // 0061F0C4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 0061F0C9 add esp, 0x1C
    if (c.eax != c.ebx) {  // 0061F0CE jz 0x0061F0D5
        c.ecx = c.eax + 0x4u;  // 0061F0D0 lea ecx, [eax+0x04]
        goto loc_0061F0D7;  // 0061F0D3 jmp 0x0061F0D7
    }
    c.ecx = 0u;  // 0061F0D5 xor ecx, ecx
loc_0061F0D7:
    c.eax = 0xCE166F92u;  // 0061F0D7 mov eax, 0xCE166F92
    Push(c, c.eax);  // 0061F0DC push eax
    Push(c, c.ecx);  // 0061F0DD push ecx
    c.ecx = R32(c.ecx);  // 0061F0DE mov ecx, [ecx]
    c.eax = c.esp;  // 0061F0E0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F0E2 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0061F0E6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0061F0ED);  // 0061F0E8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0061F0ED add esp, 0x08
    Push(c, 0x82DDA8u);  // 0061F0F0 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0061F0F5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061F0FE);  // 0061F0F9 call 0x0011EB50
    Push(c, 0x8102E0u);  // 0061F0FE push 0x8102E0
    c.ecx = c.esp + 0x18u;  // 0061F103 lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t(0x9u));  // 0061F107 mov byte ptr [esp+0x28], 0x09
    CallAt(c, 0x0011EB50, 0x0061F111);  // 0061F10C call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0061F111 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0061F115 push edx
    c.eax = c.esp + 0x18u;  // 0061F116 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0061F11A push eax
    c.ecx = c.esp + 0x20u;  // 0061F11B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0061F11F push ecx
    W8(c.esp + 0x30u, uint8_t(0xAu));  // 0061F120 mov byte ptr [esp+0x30], 0x0A
    CallAt(c, 0x0011A310, 0x0061F12A);  // 0061F125 call 0x0011A310
    Push(c, c.eax);  // 0061F12A push eax
    Push(c, c.esi);  // 0061F12B push esi
    CallAt(c, R32(0x922688u), 0x0061F132);  // 0061F12C call [0x00922688]
    c.esp = c.esp + 0x14u;  // 0061F132 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0061F135 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x9u));  // 0061F139 mov byte ptr [esp+0x24], 0x09
    CallAt(c, 0x0011D640, 0x0061F143);  // 0061F13E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0061F143 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0061F147 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0061F150);  // 0061F14B call 0x0011D640
    Push(c, c.ecx);  // 0061F150 push ecx
    c.eax = c.esp;  // 0061F151 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F153 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061F157 mov [eax], esi
    CallAt(c, 0x0061A7B0, 0x0061F15E);  // 0061F159 call 0x0061A7B0
    c.edi = c.eax;  // 0061F15E mov edi, eax
    c.eax = c.esp;  // 0061F160 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F162 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061F166 mov [eax], esi
    CallAt(c, 0x001A4400, 0x0061F16D);  // 0061F168 call 0x001A4400
    c.edx = R32(c.edi);  // 0061F16D mov edx, [edi]
    W32(c.eax, c.edx);  // 0061F16F mov [eax], edx
    c.eax = c.esp;  // 0061F171 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F173 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061F177 mov [eax], esi
    CallAt(c, 0x0061A730, 0x0061F17E);  // 0061F179 call 0x0061A730
    c.edi = c.eax;  // 0061F17E mov edi, eax
    c.eax = c.esp;  // 0061F180 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F182 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061F186 mov [eax], esi
    CallAt(c, 0x001A4010, 0x0061F18D);  // 0061F188 call 0x001A4010
    c.ecx = R32(c.edi);  // 0061F18D mov ecx, [edi]
    c.esp = c.esp + 0x4u;  // 0061F18F add esp, 0x04
    c.edx = c.esp + 0x14u;  // 0061F192 lea edx, [esp+0x14]
    W32(c.eax, c.ecx);  // 0061F196 mov [eax], ecx
    Push(c, c.edx);  // 0061F198 push edx
    c.ecx = c.esp + 0x30u;  // 0061F199 lea ecx, [esp+0x30]
    W32(c.esp + 0x18u, c.ebx);  // 0061F19D mov [esp+0x18], ebx
    CallAt(c, 0x0011A200, 0x0061F1A6);  // 0061F1A1 call 0x0011A200
    Push(c, c.ebx);  // 0061F1A6 push ebx
    Push(c, c.ebx);  // 0061F1A7 push ebx
    Push(c, c.ebx);  // 0061F1A8 push ebx
    Push(c, c.esi);  // 0061F1A9 push esi
    CallAt(c, R32(0x9223A0u), 0x0061F1B0);  // 0061F1AA call [0x009223A0]
    Push(c, 0x1u);  // 0061F1B0 push 0x01
    Push(c, c.esi);  // 0061F1B2 push esi
    CallAt(c, R32(0x92255Cu), 0x0061F1B9);  // 0061F1B3 call [0x0092255C]
    c.esp = c.esp + 0x18u;  // 0061F1B9 add esp, 0x18
    goto loc_0061F5DC;  // 0061F1BC jmp 0x0061F5DC
loc_0061F1C1:
    c.eax = c.esp + 0x30u;  // 0061F1C1 lea eax, [esp+0x30]
    Push(c, 0x80E760u);  // 0061F1C5 push 0x80E760
    Push(c, c.eax);  // 0061F1CA push eax
    CallAt(c, 0x0011D7C0, 0x0061F1D0);  // 0061F1CB call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061F1D0 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0061F389;  // 0061F1D5 jz 0x0061F389
    c.edi = R32(0x8CA064u);  // 0061F1DB mov edi, [0x008CA064]
    Push(c, c.ecx);  // 0061F1E1 push ecx
    c.eax = c.esp;  // 0061F1E2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F1E4 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061F1E8 mov [eax], esi
    CallAt(c, 0x001A4400, 0x0061F1EF);  // 0061F1EA call 0x001A4400
    c.ebp = c.eax;  // 0061F1EF mov ebp, eax
    c.eax = c.esp;  // 0061F1F1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F1F3 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061F1F7 mov [eax], esi
    CallAt(c, 0x0061A7B0, 0x0061F1FE);  // 0061F1F9 call 0x0061A7B0
    c.ecx = R32(c.ebp);  // 0061F1FE mov ecx, [ebp]
    W32(c.eax, c.ecx);  // 0061F201 mov [eax], ecx
    c.eax = c.esp;  // 0061F203 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F205 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061F209 mov [eax], esi
    CallAt(c, 0x001A4010, 0x0061F210);  // 0061F20B call 0x001A4010
    c.ebp = c.eax;  // 0061F210 mov ebp, eax
    c.eax = c.esp;  // 0061F212 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F214 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061F218 mov [eax], esi
    CallAt(c, 0x0061A730, 0x0061F21F);  // 0061F21A call 0x0061A730
    c.edx = R32(c.ebp);  // 0061F21F mov edx, [ebp]
    W32(c.eax, c.edx);  // 0061F222 mov [eax], edx
    c.eax = c.esp;  // 0061F224 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F226 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061F22A mov [eax], esi
    CallAt(c, 0x001A4010, 0x0061F231);  // 0061F22C call 0x001A4010
    W32(c.eax, c.edi);  // 0061F231 mov [eax], edi
    c.eax = c.esp;  // 0061F233 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F235 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061F239 mov [eax], esi
    CallAt(c, 0x001A4400, 0x0061F240);  // 0061F23B call 0x001A4400
    c.esp = c.esp + 0x4u;  // 0061F240 add esp, 0x04
    W32(c.eax, c.edi);  // 0061F243 mov [eax], edi
    c.eax = c.esp + 0x30u;  // 0061F245 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0061F249 push eax
    Push(c, c.ecx);  // 0061F24A push ecx
    c.eax = c.esp;  // 0061F24B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0061F24D mov [esp+0x20], esp
    Push(c, 0x60BE20u);  // 0061F251 push 0x60BE20
    Push(c, c.ebx);  // 0061F256 push ebx
    Push(c, c.ebx);  // 0061F257 push ebx
    Push(c, c.ebx);  // 0061F258 push ebx
    Push(c, c.ebx);  // 0061F259 push ebx
    W32(c.eax, c.esi);  // 0061F25A mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x0061F261);  // 0061F25C call 0x0045A7C0
    c.eax = R32(0x921F04u);  // 0061F261 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 0061F266 add esp, 0x1C
    if (c.eax != c.ebx) {  // 0061F26B jz 0x0061F272
        c.ecx = c.eax + 0x4u;  // 0061F26D lea ecx, [eax+0x04]
        goto loc_0061F274;  // 0061F270 jmp 0x0061F274
    }
    c.ecx = 0u;  // 0061F272 xor ecx, ecx
loc_0061F274:
    c.eax = 0xCE166F92u;  // 0061F274 mov eax, 0xCE166F92
    Push(c, c.eax);  // 0061F279 push eax
    Push(c, c.ecx);  // 0061F27A push ecx
    c.ecx = R32(c.ecx);  // 0061F27B mov ecx, [ecx]
    c.eax = c.esp;  // 0061F27D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0061F27F mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0061F283 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0061F28A);  // 0061F285 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0061F28A add esp, 0x08
    Push(c, 0x82DDA8u);  // 0061F28D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0061F292 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061F29B);  // 0061F296 call 0x0011EB50
    Push(c, 0x8102BCu);  // 0061F29B push 0x8102BC
    c.ecx = c.esp + 0x18u;  // 0061F2A0 lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t(0xBu));  // 0061F2A4 mov byte ptr [esp+0x28], 0x0B
    CallAt(c, 0x0011EB50, 0x0061F2AE);  // 0061F2A9 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0061F2AE lea edx, [esp+0x10]
    Push(c, c.edx);  // 0061F2B2 push edx
    c.eax = c.esp + 0x18u;  // 0061F2B3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0061F2B7 push eax
    c.ecx = c.esp + 0x20u;  // 0061F2B8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0061F2BC push ecx
    W8(c.esp + 0x30u, uint8_t(0xCu));  // 0061F2BD mov byte ptr [esp+0x30], 0x0C
    CallAt(c, 0x0011A310, 0x0061F2C7);  // 0061F2C2 call 0x0011A310
    Push(c, c.eax);  // 0061F2C7 push eax
    Push(c, c.esi);  // 0061F2C8 push esi
    CallAt(c, R32(0x922688u), 0x0061F2CF);  // 0061F2C9 call [0x00922688]
    c.esp = c.esp + 0x14u;  // 0061F2CF add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0061F2D2 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0xBu));  // 0061F2D6 mov byte ptr [esp+0x24], 0x0B
    CallAt(c, 0x0011D640, 0x0061F2E0);  // 0061F2DB call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0061F2E0 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0061F2E4 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0061F2ED);  // 0061F2E8 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061F2ED mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 0061F2F4 jz 0x0061F2FB
        c.ecx = c.eax + 0x4u;  // 0061F2F6 lea ecx, [eax+0x04]
        goto loc_0061F2FD;  // 0061F2F9 jmp 0x0061F2FD
    }
    c.ecx = 0u;  // 0061F2FB xor ecx, ecx
loc_0061F2FD:
    c.edx = R32(c.ecx);  // 0061F2FD mov edx, [ecx]
    Push(c, c.ecx);  // 0061F2FF push ecx
    c.eax = c.esp;  // 0061F300 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F302 mov [esp+0x1C], esp
    Push(c, 0x60BDA0u);  // 0061F306 push 0x60BDA0
    Push(c, c.ebx);  // 0061F30B push ebx
    Push(c, c.ebx);  // 0061F30C push ebx
    Push(c, c.ebx);  // 0061F30D push ebx
    Push(c, c.ebx);  // 0061F30E push ebx
    W32(c.eax, c.edx);  // 0061F30F mov [eax], edx
    CallAt(c, 0x0011A910, 0x0061F316);  // 0061F311 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 0061F316 add esp, 0x14
    c.eax = c.esp;  // 0061F319 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F31B mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061F31F mov [eax], esi
    CallAt(c, 0x0061A7B0, 0x0061F326);  // 0061F321 call 0x0061A7B0
    c.edi = c.eax;  // 0061F326 mov edi, eax
    c.eax = c.esp;  // 0061F328 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F32A mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061F32E mov [eax], esi
    CallAt(c, 0x001A4400, 0x0061F335);  // 0061F330 call 0x001A4400
    c.ecx = R32(c.edi);  // 0061F335 mov ecx, [edi]
    W32(c.eax, c.ecx);  // 0061F337 mov [eax], ecx
    c.eax = c.esp;  // 0061F339 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F33B mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061F33F mov [eax], esi
    CallAt(c, 0x0061A730, 0x0061F346);  // 0061F341 call 0x0061A730
    c.edi = c.eax;  // 0061F346 mov edi, eax
    c.eax = c.esp;  // 0061F348 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F34A mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0061F34E mov [eax], esi
    CallAt(c, 0x001A4010, 0x0061F355);  // 0061F350 call 0x001A4010
    c.edx = R32(c.edi);  // 0061F355 mov edx, [edi]
    W32(c.eax, c.edx);  // 0061F357 mov [eax], edx
    c.esp = c.esp + 0x4u;  // 0061F359 add esp, 0x04
    c.eax = c.esp + 0x14u;  // 0061F35C lea eax, [esp+0x14]
    Push(c, c.eax);  // 0061F360 push eax
    c.ecx = c.esp + 0x30u;  // 0061F361 lea ecx, [esp+0x30]
    W32(c.esp + 0x18u, c.ebx);  // 0061F365 mov [esp+0x18], ebx
    CallAt(c, 0x0011A200, 0x0061F36E);  // 0061F369 call 0x0011A200
    Push(c, c.ebx);  // 0061F36E push ebx
    Push(c, c.ebx);  // 0061F36F push ebx
    Push(c, c.ebx);  // 0061F370 push ebx
    Push(c, c.esi);  // 0061F371 push esi
    CallAt(c, R32(0x9223A0u), 0x0061F378);  // 0061F372 call [0x009223A0]
    Push(c, 0x1u);  // 0061F378 push 0x01
    Push(c, c.esi);  // 0061F37A push esi
    CallAt(c, R32(0x92255Cu), 0x0061F381);  // 0061F37B call [0x0092255C]
    c.esp = c.esp + 0x18u;  // 0061F381 add esp, 0x18
    goto loc_0061F5DC;  // 0061F384 jmp 0x0061F5DC
loc_0061F389:
    c.ecx = c.esp + 0x30u;  // 0061F389 lea ecx, [esp+0x30]
    Push(c, 0x81026Cu);  // 0061F38D push 0x81026C
    Push(c, c.ecx);  // 0061F392 push ecx
    CallAt(c, 0x0011D7C0, 0x0061F398);  // 0061F393 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061F398 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0061F497;  // 0061F39D jz 0x0061F497
    c.edx = c.esp + 0x14u;  // 0061F3A3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0061F3A7 push edx
    Push(c, c.ecx);  // 0061F3A8 push ecx
    c.eax = c.esp;  // 0061F3A9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0061F3AB mov [esp+0x20], esp
    Push(c, 0x60BBE0u);  // 0061F3AF push 0x60BBE0
    Push(c, c.ebx);  // 0061F3B4 push ebx
    Push(c, c.ebx);  // 0061F3B5 push ebx
    Push(c, c.ebx);  // 0061F3B6 push ebx
    Push(c, c.ebx);  // 0061F3B7 push ebx
    W32(c.esp + 0x30u, 0x1u);  // 0061F3B8 mov dword ptr [esp+0x30], 0x01
    W32(c.eax, c.esi);  // 0061F3C0 mov [eax], esi
    CallAt(c, 0x0045A680, 0x0061F3C7);  // 0061F3C2 call 0x0045A680
    c.esp = c.esp + 0x18u;  // 0061F3C7 add esp, 0x18
    c.eax = c.esp;  // 0061F3CA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F3CC mov [esp+0x1C], esp
    Push(c, 0x606FF0u);  // 0061F3D0 push 0x606FF0
    Push(c, c.ebx);  // 0061F3D5 push ebx
    Push(c, c.ebx);  // 0061F3D6 push ebx
    Push(c, c.ebx);  // 0061F3D7 push ebx
    Push(c, c.ebx);  // 0061F3D8 push ebx
    W32(c.eax, c.esi);  // 0061F3D9 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0061F3E0);  // 0061F3DB call 0x0011A910
    c.eax = R32(0x921F04u);  // 0061F3E0 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0061F3E5 add esp, 0x18
    if (c.eax != c.ebx) {  // 0061F3EA jz 0x0061F3F1
        c.ecx = c.eax + 0x4u;  // 0061F3EC lea ecx, [eax+0x04]
        goto loc_0061F3F3;  // 0061F3EF jmp 0x0061F3F3
    }
    c.ecx = 0u;  // 0061F3F1 xor ecx, ecx
loc_0061F3F3:
    c.eax = 0xCE166F92u;  // 0061F3F3 mov eax, 0xCE166F92
    Push(c, c.eax);  // 0061F3F8 push eax
    Push(c, c.ecx);  // 0061F3F9 push ecx
    c.ecx = R32(c.ecx);  // 0061F3FA mov ecx, [ecx]
    c.eax = c.esp;  // 0061F3FC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0061F3FE mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0061F402 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0061F409);  // 0061F404 call 0x0011E570
    c.eax = R32(0x921F04u);  // 0061F409 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0061F40E add esp, 0x08
    {  // 0061F411 cmp eax, ebx: the flags the next entry (0x61F413, a piece of this function) reads
        const uint32_t a = c.eax, b = c.ebx, r = a - b;
        c.cf = a < b, c.of = ((a ^ b) & (a ^ r)) >> 31 & 1, c.zf = r == 0, c.sf = r >> 31 & 1, c.pf = EvenParity(r & 0xFF);
    }
    return Jump(c, 0x0061F413);  // runs on into 0x61F413
loc_0061F497:
    c.eax = c.esp + 0x30u;  // 0061F497 lea eax, [esp+0x30]
    Push(c, 0x810264u);  // 0061F49B push 0x810264
    Push(c, c.eax);  // 0061F4A0 push eax
    CallAt(c, 0x0011D7C0, 0x0061F4A6);  // 0061F4A1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061F4A6 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0061F5DC;  // 0061F4AB jz 0x0061F5DC
    c.ecx = c.esp + 0x14u;  // 0061F4B1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0061F4B5 push ecx
    Push(c, c.ecx);  // 0061F4B6 push ecx
    c.eax = c.esp;  // 0061F4B7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0061F4B9 mov [esp+0x20], esp
    Push(c, 0x60BBE0u);  // 0061F4BD push 0x60BBE0
    Push(c, c.ebx);  // 0061F4C2 push ebx
    Push(c, c.ebx);  // 0061F4C3 push ebx
    Push(c, c.ebx);  // 0061F4C4 push ebx
    Push(c, c.ebx);  // 0061F4C5 push ebx
    W32(c.esp + 0x30u, 0x2u);  // 0061F4C6 mov dword ptr [esp+0x30], 0x02
    W32(c.eax, c.esi);  // 0061F4CE mov [eax], esi
    CallAt(c, 0x0045A680, 0x0061F4D5);  // 0061F4D0 call 0x0045A680
    c.esp = c.esp + 0x18u;  // 0061F4D5 add esp, 0x18
    c.eax = c.esp;  // 0061F4D8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0061F4DA mov [esp+0x1C], esp
    Push(c, 0x606FF0u);  // 0061F4DE push 0x606FF0
    Push(c, c.ebx);  // 0061F4E3 push ebx
    Push(c, c.ebx);  // 0061F4E4 push ebx
    Push(c, c.ebx);  // 0061F4E5 push ebx
    Push(c, c.ebx);  // 0061F4E6 push ebx
    W32(c.eax, c.esi);  // 0061F4E7 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0061F4EE);  // 0061F4E9 call 0x0011A910
    c.eax = R32(0x921F04u);  // 0061F4EE mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0061F4F3 add esp, 0x18
    if (c.eax != c.ebx) {  // 0061F4F8 jz 0x0061F4FF
        c.ecx = c.eax + 0x4u;  // 0061F4FA lea ecx, [eax+0x04]
        goto loc_0061F501;  // 0061F4FD jmp 0x0061F501
    }
    c.ecx = 0u;  // 0061F4FF xor ecx, ecx
loc_0061F501:
    c.edx = R32(c.ecx);  // 0061F501 mov edx, [ecx]
    c.eax = 0xCE166F92u;  // 0061F503 mov eax, 0xCE166F92
    Push(c, c.eax);  // 0061F508 push eax
    Push(c, c.ecx);  // 0061F509 push ecx
    c.eax = c.esp;  // 0061F50A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0061F50C mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0061F510 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0061F517);  // 0061F512 call 0x0011E570
    c.eax = R32(0x921F04u);  // 0061F517 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0061F51C add esp, 0x08
    if (c.eax != c.ebx) {  // 0061F521 jz 0x0061F528
        c.eax = c.eax + 0x4u;  // 0061F523 add eax, 0x04
        goto loc_0061F52A;  // 0061F526 jmp 0x0061F52A
    }
    c.eax = 0u;  // 0061F528 xor eax, eax
loc_0061F52A:
    c.eax = R32(c.eax);  // 0061F52A mov eax, [eax]
    Push(c, 0xC47369F0u);  // 0061F52C push 0xC47369F0
    Push(c, c.eax);  // 0061F531 push eax
    CallAt(c, R32(0x9221A4u), 0x0061F538);  // 0061F532 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0061F538 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0061F53B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0061F540 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061F549);  // 0061F544 call 0x0011EB50
    Push(c, 0x8102BCu);  // 0061F549 push 0x8102BC
    c.ecx = c.esp + 0x18u;  // 0061F54E lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t(0xFu));  // 0061F552 mov byte ptr [esp+0x28], 0x0F
    CallAt(c, 0x0011EB50, 0x0061F55C);  // 0061F557 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0061F55C lea eax, [esp+0x10]
    Push(c, c.eax);  // 0061F560 push eax
    c.ecx = c.esp + 0x18u;  // 0061F561 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0061F565 push ecx
    c.edx = c.esp + 0x20u;  // 0061F566 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0061F56A push edx
    W8(c.esp + 0x30u, uint8_t(0x10u));  // 0061F56B mov byte ptr [esp+0x30], 0x10
    CallAt(c, 0x0011A310, 0x0061F575);  // 0061F570 call 0x0011A310
    Push(c, c.eax);  // 0061F575 push eax
    Push(c, c.esi);  // 0061F576 push esi
    CallAt(c, R32(0x922688u), 0x0061F57D);  // 0061F577 call [0x00922688]
    c.esp = c.esp + 0x14u;  // 0061F57D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0061F580 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0xFu));  // 0061F584 mov byte ptr [esp+0x24], 0x0F
    CallAt(c, 0x0011D640, 0x0061F58E);  // 0061F589 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0061F58E lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0061F592 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0061F59B);  // 0061F596 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 0061F59B lea eax, [esp+0x14]
    Push(c, c.eax);  // 0061F59F push eax
    c.ecx = c.esp + 0x30u;  // 0061F5A0 lea ecx, [esp+0x30]
    W32(c.esp + 0x18u, c.ebx);  // 0061F5A4 mov [esp+0x18], ebx
    CallAt(c, 0x0011A200, 0x0061F5AD);  // 0061F5A8 call 0x0011A200
    Push(c, c.ebx);  // 0061F5AD push ebx
    Push(c, c.ebx);  // 0061F5AE push ebx
    Push(c, c.ebx);  // 0061F5AF push ebx
    Push(c, c.esi);  // 0061F5B0 push esi
    CallAt(c, R32(0x9223A0u), 0x0061F5B7);  // 0061F5B1 call [0x009223A0]
    c.esp = c.esp + 0xCu;  // 0061F5B7 add esp, 0x0C
    c.eax = c.esp;  // 0061F5BA mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0061F5BC mov [esp+0x30], esp
    Push(c, 0x6070B0u);  // 0061F5C0 push 0x6070B0
    Push(c, c.ebx);  // 0061F5C5 push ebx
    Push(c, c.ebx);  // 0061F5C6 push ebx
    Push(c, c.ebx);  // 0061F5C7 push ebx
    Push(c, c.ebx);  // 0061F5C8 push ebx
    W32(c.eax, c.esi);  // 0061F5C9 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0061F5D0);  // 0061F5CB call 0x0011A910
loc_0061F5D0:
    Push(c, 0x1u);  // 0061F5D0 push 0x01
    Push(c, c.esi);  // 0061F5D2 push esi
    CallAt(c, R32(0x92255Cu), 0x0061F5D9);  // 0061F5D3 call [0x0092255C]
    c.esp = c.esp + 0x20u;  // 0061F5D9 add esp, 0x20
loc_0061F5DC:
    c.ecx = c.esp + 0x30u;  // 0061F5DC lea ecx, [esp+0x30]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0061F5E0 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061F5ED);  // 0061F5E8 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0061F5ED mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0061F5F1 pop edi
    c.esi = Pop(c);  // 0061F5F2 pop esi
    c.ebp = Pop(c);  // 0061F5F3 pop ebp
    W32(c.fs_base, c.ecx);  // 0061F5F4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061F5FB pop ebx
    c.esp = c.esp + 0x18u;  // 0061F5FC add esp, 0x18
    return Ret(c);  // 0061F5FF ret
}

// BroLvl_pianlupo_WaitTill_PlayLoopSound_Piano_Stuka_Crash (006289B0): calls Scr_WaitTill, the script interface's GScr_PlayLoopSound ("Piano_Stuka_Crash"), BroLvl_pianlupo_DynArray_ReserveString_PROLOGUE_FindZone, the script interface's GScr_SpawnVehicle ("Stuka", "Stuka", "stuka_flying"), the script interface's GScr_GetVehicleNode ("targetname", "ev3_plane_crash"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_PlaySound ("smk_trail_thick_lg_black_loop"), Scr_Wait, the script interface's GScr_PlaySound ("Piano_Stuka_Die"), Scr_Wait, the script interface's GScr_StopSound, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's GScr_FreeSound, the script interface's GScr_GetEntArray ("ev3_crash_slide1"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, the script interface's Ent_PlaySoundWithNotify ("artillery_dirt"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, Scr_Wait, the script interface's GScr_GetEntArray ("ev3_crash_slide2"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, the script interface's Ent_PlaySoundWithNotify ("artillery_dirt"), Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's GScr_GetEntArray ("ev3_crash_slide3"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, the script interface's Ent_PlaySoundWithNotify ("artillery_dirt"), Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's GScr_GetEntArray ("ev3_crash_slide4"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, the script interface's Ent_PlaySoundWithNotify ("artillery_dirt"), Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's GScr_GetEntArray ("ev3_crash_slide5"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, the script interface's Ent_PlaySoundWithNotify ("artillery_dirt"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_Delete; sets to 1 the byte +0x84 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_WaitTill_PlayLoopSound_Piano_Stuka_Crash(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006289B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006289B6 push 0xFFFFFFFF
    Push(c, 0x3556EFu);  // 006289B8 push 0x3556EF
    Push(c, c.eax);  // 006289BD push eax
    c.eax = R32(0x921F04u);  // 006289BE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 006289C3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 006289CA sub esp, 0x6C
    ua = c.eax;
    Push(c, c.ebx);  // 006289CF push ebx
    Push(c, c.ebp);  // 006289D0 push ebp
    Push(c, c.esi);  // 006289D1 push esi
    Push(c, c.edi);  // 006289D2 push edi
    if (ua != 0) {  // 006289D3 jz 0x006289DA
        c.ecx = c.eax + 0x4u;  // 006289D5 lea ecx, [eax+0x04]
        goto loc_006289DC;  // 006289D8 jmp 0x006289DC
    }
    c.ecx = 0u;  // 006289DA xor ecx, ecx
loc_006289DC:
    c.eax = 0x246530C2u;  // 006289DC mov eax, 0x246530C2
    Push(c, c.eax);  // 006289E1 push eax
    Push(c, c.ecx);  // 006289E2 push ecx
    c.ecx = R32(c.ecx);  // 006289E3 mov ecx, [ecx]
    c.eax = c.esp;  // 006289E5 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006289E7 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006289EB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006289F2);  // 006289ED call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006289F2 add esp, 0x08
    Push(c, 0x810B2Cu);  // 006289F5 push 0x810B2C
    c.ecx = c.esp + 0x14u;  // 006289FA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00628A03);  // 006289FE call 0x0011EB50
    c.eax = R32(c.esp + 0x8Cu);  // 00628A03 mov eax, [esp+0x8C]
    Push(c, 0x0u);  // 00628A0A push 0x00
    Push(c, 0x0u);  // 00628A0C push 0x00
    Push(c, 0x0u);  // 00628A0E push 0x00
    c.edx = c.esp + 0x1Cu;  // 00628A10 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00628A14 push edx
    Push(c, c.eax);  // 00628A15 push eax
    W32(c.esp + 0x98u, 0x0u);  // 00628A16 mov dword ptr [esp+0x98], 0x00
    CallAt(c, R32(0x9221E4u), 0x00628A27);  // 00628A21 call [0x009221E4]
    c.ecx = R32(0x921F04u);  // 00628A27 mov ecx, [0x00921F04]
    W32(c.ecx + 0x940u, c.eax);  // 00628A2D mov [ecx+0x940], eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 00628A33 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00628A36 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00628A39 lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, c.edi);  // 00628A3D mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x00628A49);  // 00628A44 call 0x0011D640
    Push(c, c.ecx);  // 00628A49 push ecx
    c.eax = c.esp;  // 00628A4A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00628A4C mov [esp+0x1C], esp
    W32(c.eax, 0x1u);  // 00628A50 mov dword ptr [eax], 0x01
    CallAt(c, 0x00627AB0, 0x00628A5B);  // 00628A56 call 0x00627AB0
    c.esp = c.esp + 0x4u;  // 00628A5B add esp, 0x04
    Push(c, 0x7F60D0u);  // 00628A5E push 0x7F60D0
    c.ecx = c.esp + 0x1Cu;  // 00628A63 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00628A6C);  // 00628A67 call 0x0011EB50
    Push(c, 0x7F60D0u);  // 00628A6C push 0x7F60D0
    c.ecx = c.esp + 0x18u;  // 00628A71 lea ecx, [esp+0x18]
    W32(c.esp + 0x88u, 0x1u);  // 00628A75 mov dword ptr [esp+0x88], 0x01
    CallAt(c, 0x0011EB50, 0x00628A85);  // 00628A80 call 0x0011EB50
    SetLow8(c.ebx, 0x2u);  // 00628A85 mov bl, 0x02
    Push(c, 0x7F8DB8u);  // 00628A87 push 0x7F8DB8
    c.ecx = c.esp + 0x14u;  // 00628A8C lea ecx, [esp+0x14]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 00628A90 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x00628A9C);  // 00628A97 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00628A9C xorps xmm0, xmm0
    c.edx = R32(0x921F04u);  // 00628A9F mov edx, [0x00921F04]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00628AA5 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00628AAB movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00628AB1 movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00628AB7 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00628ABD movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00628AC3 movss [esp+0x30], xmm0
    c.eax = R32(c.edx + 0x844u);  // 00628AC9 mov eax, [edx+0x844]
    Push(c, c.eax);  // 00628ACF push eax
    c.eax = c.esp + 0x38u;  // 00628AD0 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00628AD4 push eax
    c.ecx = c.esp + 0x30u;  // 00628AD5 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00628AD9 push ecx
    c.edx = c.esp + 0x24u;  // 00628ADA lea edx, [esp+0x24]
    Push(c, c.edx);  // 00628ADE push edx
    c.eax = c.esp + 0x24u;  // 00628ADF lea eax, [esp+0x24]
    Push(c, c.eax);  // 00628AE3 push eax
    c.ecx = c.esp + 0x24u;  // 00628AE4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00628AE8 push ecx
    W8(c.esp + 0x9Cu, uint8_t(0x3u));  // 00628AE9 mov byte ptr [esp+0x9C], 0x03
    CallAt(c, R32(0x9222FCu), 0x00628AF7);  // 00628AF1 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 00628AF7 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00628AFA lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00628AFE mov esi, eax
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 00628B00 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x00628B0C);  // 00628B07 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00628B0C lea ecx, [esp+0x14]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 00628B10 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x00628B1D);  // 00628B18 call 0x0011D640
    W32(c.esp + 0x84u, c.edi);  // 00628B1D mov [esp+0x84], edi
    c.ecx = c.esp + 0x18u;  // 00628B24 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x00628B2D);  // 00628B28 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00628B2D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00628B32 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00628B3B);  // 00628B36 call 0x0011EB50
    c.ebx = 0x4u;  // 00628B3B mov ebx, 0x04
    Push(c, 0x810B1Cu);  // 00628B40 push 0x810B1C
    c.ecx = c.esp + 0x1Cu;  // 00628B45 lea ecx, [esp+0x1C]
    W32(c.esp + 0x88u, c.ebx);  // 00628B49 mov [esp+0x88], ebx
    CallAt(c, 0x0011EB50, 0x00628B55);  // 00628B50 call 0x0011EB50
    Push(c, 0x0u);  // 00628B55 push 0x00
    Push(c, 0x0u);  // 00628B57 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00628B59 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00628B5D push edx
    c.eax = c.esp + 0x24u;  // 00628B5E lea eax, [esp+0x24]
    Push(c, c.eax);  // 00628B62 push eax
    W8(c.esp + 0x94u, uint8_t(0x5u));  // 00628B63 mov byte ptr [esp+0x94], 0x05
    CallAt(c, R32(0x9221D0u), 0x00628B71);  // 00628B6B call [0x009221D0]
    c.ecx = c.esp + 0x20u;  // 00628B71 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00628B75 push ecx
    Push(c, c.esi);  // 00628B76 push esi
    W32(c.esp + 0x28u, c.eax);  // 00628B77 mov [esp+0x28], eax
    CallAt(c, R32(0x92287Cu), 0x00628B81);  // 00628B7B call [0x0092287C]
    c.esp = c.esp + 0x18u;  // 00628B81 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 00628B84 lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 00628B88 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x00628B94);  // 00628B8F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00628B94 lea ecx, [esp+0x14]
    W32(c.esp + 0x84u, c.edi);  // 00628B98 mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x00628BA4);  // 00628B9F call 0x0011D640
    Push(c, c.esi);  // 00628BA4 push esi
    CallAt(c, R32(0x922880u), 0x00628BAB);  // 00628BA5 call [0x00922880]
    c.esp = c.esp + 0x4u;  // 00628BAB add esp, 0x04
    Push(c, 0x80E334u);  // 00628BAE push 0x80E334
    c.ecx = c.esp + 0x1Cu;  // 00628BB3 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00628BBC);  // 00628BB7 call 0x0011EB50
    Push(c, 0x0u);  // 00628BBC push 0x00
    Push(c, 0x0u);  // 00628BBE push 0x00
    Push(c, 0x0u);  // 00628BC0 push 0x00
    c.edx = c.esp + 0x24u;  // 00628BC2 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00628BC6 push edx
    Push(c, c.esi);  // 00628BC7 push esi
    W32(c.esp + 0x98u, 0x6u);  // 00628BC8 mov dword ptr [esp+0x98], 0x06
    CallAt(c, R32(0x9221DCu), 0x00628BD9);  // 00628BD3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00628BD9 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00628BDC lea ecx, [esp+0x18]
    c.ebx = c.eax;  // 00628BE0 mov ebx, eax
    W32(c.esp + 0x84u, c.edi);  // 00628BE2 mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x00628BEE);  // 00628BE9 call 0x0011D640
    Push(c, 0x3FA66666u);  // 00628BEE push 0x3FA66666
    CallAt(c, 0x0011E4F0, 0x00628BF8);  // 00628BF3 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00628BF8 add esp, 0x04
    Push(c, 0x810B0Cu);  // 00628BFB push 0x810B0C
    c.ecx = c.esp + 0x1Cu;  // 00628C00 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00628C09);  // 00628C04 call 0x0011EB50
    Push(c, 0x0u);  // 00628C09 push 0x00
    Push(c, 0x0u);  // 00628C0B push 0x00
    Push(c, 0x0u);  // 00628C0D push 0x00
    c.eax = c.esp + 0x24u;  // 00628C0F lea eax, [esp+0x24]
    Push(c, c.eax);  // 00628C13 push eax
    Push(c, c.esi);  // 00628C14 push esi
    W32(c.esp + 0x98u, 0x7u);  // 00628C15 mov dword ptr [esp+0x98], 0x07
    CallAt(c, R32(0x9221DCu), 0x00628C26);  // 00628C20 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00628C26 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00628C29 lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, c.edi);  // 00628C2D mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x00628C39);  // 00628C34 call 0x0011D640
    Push(c, 0x40E66666u);  // 00628C39 push 0x40E66666
    CallAt(c, 0x0011E4F0, 0x00628C43);  // 00628C3E call 0x0011E4F0
    c.ecx = R32(0x921F04u);  // 00628C43 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x940u);  // 00628C49 mov eax, [ecx+0x940]
    Push(c, c.eax);  // 00628C4F push eax
    CallAt(c, R32(0x9221ECu), 0x00628C56);  // 00628C50 call [0x009221EC]
    c.edx = R32(0x921F04u);  // 00628C56 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x7F8u);  // 00628C5C mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00628C62 push eax
    c.ecx = c.esp + 0x4Cu;  // 00628C63 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00628C67 push ecx
    CallAt(c, R32(0x922B20u), 0x00628C6E);  // 00628C68 call [0x00922B20]
    c.edx = R32(c.eax);  // 00628C6E mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 00628C70 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 00628C74 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 00628C77 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 00628C7B mov edx, [eax+0x08]
    Push(c, 0x447A0000u);  // 00628C7E push 0x447A0000
    c.eax = c.esp + 0x48u;  // 00628C83 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00628C87 push eax
    Push(c, 0x40200000u);  // 00628C88 push 0x40200000
    Push(c, 0x3ECCCCCDu);  // 00628C8D push 0x3ECCCCCD
    W32(c.esp + 0x5Cu, c.edx);  // 00628C92 mov [esp+0x5C], edx
    CallAt(c, R32(0x922444u), 0x00628C9C);  // 00628C96 call [0x00922444]
    Push(c, c.ebx);  // 00628C9C push ebx
    CallAt(c, R32(0x9221F4u), 0x00628CA3);  // 00628C9D call [0x009221F4]
    c.esp = c.esp + 0x24u;  // 00628CA3 add esp, 0x24
    Push(c, 0x810AF8u);  // 00628CA6 push 0x810AF8
    c.ecx = c.esp + 0x1Cu;  // 00628CAB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00628CB4);  // 00628CAF call 0x0011EB50
    Push(c, 0x0u);  // 00628CB4 push 0x00
    Push(c, 0x0u);  // 00628CB6 push 0x00
    Push(c, 0x0u);  // 00628CB8 push 0x00
    c.ecx = c.esp + 0x24u;  // 00628CBA lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00628CBE push 0xD786B4C
    Push(c, c.ecx);  // 00628CC3 push ecx
    W32(c.esp + 0x98u, 0x8u);  // 00628CC4 mov dword ptr [esp+0x98], 0x08
    CallAt(c, R32(0x9221C4u), 0x00628CD5);  // 00628CCF call [0x009221C4]
    c.ebx = c.eax;  // 00628CD5 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 00628CD7 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00628CDA lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.ebx);  // 00628CDE mov [esp+0x14], ebx
    W32(c.esp + 0x84u, c.edi);  // 00628CE2 mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x00628CEE);  // 00628CE9 call 0x0011D640
    c.edx = c.esp + 0x18u;  // 00628CEE lea edx, [esp+0x18]
    Push(c, c.edx);  // 00628CF2 push edx
    c.ecx = c.esp + 0x18u;  // 00628CF3 lea ecx, [esp+0x18]
    CallAt(c, 0x00119E50, 0x00628CFC);  // 00628CF7 call 0x00119E50
    Push(c, 0x0u);  // 00628CFC push 0x00
    Push(c, 0x0u);  // 00628CFE push 0x00
    Push(c, 0x0u);  // 00628D00 push 0x00
    Push(c, 0xD786B4Cu);  // 00628D02 push 0xD786B4C
    Push(c, c.eax);  // 00628D07 push eax
    W32(c.esp + 0x98u, 0x9u);  // 00628D08 mov dword ptr [esp+0x98], 0x09
    CallAt(c, R32(0x9221C4u), 0x00628D19);  // 00628D13 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00628D19 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00628D1C lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 00628D20 mov ebp, eax
    W32(c.esp + 0x84u, c.edi);  // 00628D22 mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x00628D2E);  // 00628D29 call 0x0011D640
    c.eax = c.esp + 0x58u;  // 00628D2E lea eax, [esp+0x58]
    Push(c, c.ebx);  // 00628D32 push ebx
    Push(c, c.eax);  // 00628D33 push eax
    CallAt(c, R32(0x922B20u), 0x00628D3A);  // 00628D34 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00628D3A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00628D3C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00628D3F mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 00628D42 mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x6Cu;  // 00628D46 lea ecx, [esp+0x6C]
    Push(c, c.ebp);  // 00628D4A push ebp
    Push(c, c.ecx);  // 00628D4B push ecx
    W32(c.esp + 0x48u, c.edx);  // 00628D4C mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 00628D50 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x00628D5A);  // 00628D54 call [0x00922B20]
    c.edx = R32(c.eax);  // 00628D5A mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00628D5C mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 00628D5F mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 00628D63 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 00628D66 movss xmm2, dword ptr [esp+0x38]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x44u);  // 00628D6C subss xmm2, [esp+0x44]
    W32(c.esp + 0x3Cu, c.ecx);  // 00628D72 mov [esp+0x3C], ecx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 00628D76 movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x48u);  // 00628D7C subss xmm1, [esp+0x48]
    W32(c.esp + 0x40u, c.edx);  // 00628D82 mov [esp+0x40], edx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00628D86 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4Cu);  // 00628D8C subss xmm0, [esp+0x4C]
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 00628D92 movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00628D98 movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00628D9E movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00628DA4 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x50u;  // 00628DAC lea eax, [esp+0x50]
    Push(c, c.eax);  // 00628DB0 push eax
    c.ecx = c.esp + 0x3Cu;  // 00628DB1 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00628DB5 push ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00628DB6 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00628DBC movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00628DC2 movss [esp+0x48], xmm0
    CallAt(c, R32(0x922284u), 0x00628DCE);  // 00628DC8 call [0x00922284]
    c.edx = R32(c.esp + 0x40u);  // 00628DCE mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00628DD2 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00628DD6 mov ecx, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 00628DDA movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.edx);  // 00628DE2 mov [esp+0x34], edx
    c.edx = c.esp + 0x34u;  // 00628DE6 lea edx, [esp+0x34]
    W32(c.esp + 0x38u, c.eax);  // 00628DEA mov [esp+0x38], eax
    Push(c, c.edx);  // 00628DEE push edx
    c.eax = c.esp + 0x44u;  // 00628DEF lea eax, [esp+0x44]
    Push(c, c.eax);  // 00628DF3 push eax
    W32(c.esp + 0x44u, c.ecx);  // 00628DF4 mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00628DF8 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00628DFE movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00628E04 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922290u), 0x00628E10);  // 00628E0A call [0x00922290]
    c.esp = c.esp + 0x20u;  // 00628E10 add esp, 0x20
    Push(c, 0x7F7C7Cu);  // 00628E13 push 0x7F7C7C
    c.ecx = c.esp + 0x1Cu;  // 00628E18 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00628E21);  // 00628E1C call 0x0011EB50
    c.ecx = R32(c.esp + 0x28u);  // 00628E21 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 00628E25 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 00628E29 mov eax, [esp+0x30]
    Push(c, 0x0u);  // 00628E2D push 0x00
    W32(c.esp + 0x44u, c.ecx);  // 00628E2F mov [esp+0x44], ecx
    Push(c, 0x0u);  // 00628E33 push 0x00
    c.ecx = c.esp + 0x48u;  // 00628E35 lea ecx, [esp+0x48]
    W32(c.esp + 0x4Cu, c.edx);  // 00628E39 mov [esp+0x4C], edx
    Push(c, c.ecx);  // 00628E3D push ecx
    c.edx = c.esp + 0x24u;  // 00628E3E lea edx, [esp+0x24]
    Push(c, c.edx);  // 00628E42 push edx
    Push(c, c.ebx);  // 00628E43 push ebx
    W32(c.esp + 0x98u, 0xAu);  // 00628E44 mov dword ptr [esp+0x98], 0x0A
    W32(c.esp + 0x5Cu, c.eax);  // 00628E4F mov [esp+0x5C], eax
    CallAt(c, R32(0x9221E0u), 0x00628E59);  // 00628E53 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 00628E59 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00628E5C lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, c.edi);  // 00628E60 mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x00628E6C);  // 00628E67 call 0x0011D640
    c.eax = c.esp + 0x64u;  // 00628E6C lea eax, [esp+0x64]
    Push(c, c.esi);  // 00628E70 push esi
    Push(c, c.eax);  // 00628E71 push eax
    CallAt(c, R32(0x922B20u), 0x00628E78);  // 00628E72 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00628E78 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00628E7A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00628E7D mov eax, [eax+0x08]
    Push(c, 0x44480000u);  // 00628E80 push 0x44480000
    W32(c.esp + 0x40u, c.ecx);  // 00628E85 mov [esp+0x40], ecx
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 00628E89 movss xmm2, dword ptr [esp+0x40]
    Push(c, 0x447A0000u);  // 00628E8F push 0x447A0000
    W32(c.esp + 0x4Cu, c.eax);  // 00628E94 mov [esp+0x4C], eax
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00628E98 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBE8u));  // 00628E9E addss xmm0, [0x0083EBE8]
    c.ecx = c.esp + 0x50u;  // 00628EA6 lea ecx, [esp+0x50]
    W32(c.esp + 0x48u, c.edx);  // 00628EAA mov [esp+0x48], edx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00628EAE movss xmm1, dword ptr [esp+0x48]
    Push(c, 0x442F0000u);  // 00628EB4 push 0x442F0000
    Push(c, c.ecx);  // 00628EB9 push ecx
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 00628EBA movss [esp+0x58], xmm2
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00628EC0 movss [esp+0x5C], xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00628EC6 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922428u), 0x00628ED2);  // 00628ECC call [0x00922428]
    Push(c, 0x3E4CCCCDu);  // 00628ED2 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00628EDC);  // 00628ED7 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00628EDC add esp, 0x1C
    Push(c, 0x810AE4u);  // 00628EDF push 0x810AE4
    c.ecx = c.esp + 0x1Cu;  // 00628EE4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00628EED);  // 00628EE8 call 0x0011EB50
    Push(c, 0x0u);  // 00628EED push 0x00
    W32(c.esp + 0x88u, 0xBu);  // 00628EEF mov dword ptr [esp+0x88], 0x0B
    Push(c, 0x0u);  // 00628EFA push 0x00
    Push(c, 0x0u);  // 00628EFC push 0x00
    c.edx = c.esp + 0x24u;  // 00628EFE lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00628F02 push 0xD786B4C
    Push(c, c.edx);  // 00628F07 push edx
    CallAt(c, R32(0x9221C4u), 0x00628F0E);  // 00628F08 call [0x009221C4]
    c.ebx = c.eax;  // 00628F0E mov ebx, eax
    c.esp = c.esp + 0x14u;  // 00628F10 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00628F13 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.ebx);  // 00628F17 mov [esp+0x14], ebx
    W32(c.esp + 0x84u, c.edi);  // 00628F1B mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x00628F27);  // 00628F22 call 0x0011D640
    c.eax = c.esp + 0x18u;  // 00628F27 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00628F2B push eax
    c.ecx = c.esp + 0x18u;  // 00628F2C lea ecx, [esp+0x18]
    CallAt(c, 0x00119E50, 0x00628F35);  // 00628F30 call 0x00119E50
    Push(c, 0x0u);  // 00628F35 push 0x00
    Push(c, 0x0u);  // 00628F37 push 0x00
    Push(c, 0x0u);  // 00628F39 push 0x00
    Push(c, 0xD786B4Cu);  // 00628F3B push 0xD786B4C
    Push(c, c.eax);  // 00628F40 push eax
    W32(c.esp + 0x98u, 0xCu);  // 00628F41 mov dword ptr [esp+0x98], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00628F52);  // 00628F4C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00628F52 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00628F55 lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 00628F59 mov ebp, eax
    W32(c.esp + 0x84u, c.edi);  // 00628F5B mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x00628F67);  // 00628F62 call 0x0011D640
    c.ecx = c.esp + 0x64u;  // 00628F67 lea ecx, [esp+0x64]
    Push(c, c.ebx);  // 00628F6B push ebx
    Push(c, c.ecx);  // 00628F6C push ecx
    CallAt(c, R32(0x922B20u), 0x00628F73);  // 00628F6D call [0x00922B20]
    c.edx = R32(c.eax);  // 00628F73 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00628F75 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00628F78 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 00628F7C mov edx, [eax+0x08]
    c.eax = c.esp + 0x60u;  // 00628F7F lea eax, [esp+0x60]
    Push(c, c.ebp);  // 00628F83 push ebp
    Push(c, c.eax);  // 00628F84 push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 00628F85 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 00628F89 mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x00628F93);  // 00628F8D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00628F93 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00628F95 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00628F98 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.ecx);  // 00628F9B mov [esp+0x44], ecx
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 00628F9F movss xmm2, dword ptr [esp+0x44]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x38u);  // 00628FA5 subss xmm2, [esp+0x38]
    W32(c.esp + 0x48u, c.edx);  // 00628FAB mov [esp+0x48], edx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00628FAF movss xmm1, dword ptr [esp+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x3Cu);  // 00628FB5 subss xmm1, [esp+0x3C]
    W32(c.esp + 0x4Cu, c.eax);  // 00628FBB mov [esp+0x4C], eax
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00628FBF movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 00628FC5 subss xmm0, [esp+0x40]
    c.ecx = c.esp + 0x50u;  // 00628FCB lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00628FCF push ecx
    c.edx = c.esp + 0x3Cu;  // 00628FD0 lea edx, [esp+0x3C]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00628FD4 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00628FDA movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00628FE2 push edx
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 00628FE3 movss [esp+0x58], xmm2
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00628FE9 movss [esp+0x5C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00628FEF movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00628FF5 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00628FFB movss [esp+0x48], xmm0
    CallAt(c, R32(0x922284u), 0x00629007);  // 00629001 call [0x00922284]
    c.eax = R32(c.esp + 0x40u);  // 00629007 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0062900B mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0062900F mov edx, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 00629013 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.eax);  // 0062901B mov [esp+0x34], eax
    c.eax = c.esp + 0x34u;  // 0062901F lea eax, [esp+0x34]
    W32(c.esp + 0x38u, c.ecx);  // 00629023 mov [esp+0x38], ecx
    Push(c, c.eax);  // 00629027 push eax
    c.ecx = c.esp + 0x44u;  // 00629028 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0062902C push ecx
    W32(c.esp + 0x44u, c.edx);  // 0062902D mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00629031 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00629037 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0062903D movss [esp+0x50], xmm0
    CallAt(c, R32(0x922290u), 0x00629049);  // 00629043 call [0x00922290]
    c.esp = c.esp + 0x20u;  // 00629049 add esp, 0x20
    Push(c, 0x7F7C7Cu);  // 0062904C push 0x7F7C7C
    c.ecx = c.esp + 0x1Cu;  // 00629051 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0062905A);  // 00629055 call 0x0011EB50
    c.edx = R32(c.esp + 0x28u);  // 0062905A mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0062905E mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 00629062 mov ecx, [esp+0x30]
    Push(c, 0x0u);  // 00629066 push 0x00
    W32(c.esp + 0x44u, c.edx);  // 00629068 mov [esp+0x44], edx
    Push(c, 0x0u);  // 0062906C push 0x00
    c.edx = c.esp + 0x48u;  // 0062906E lea edx, [esp+0x48]
    W32(c.esp + 0x4Cu, c.eax);  // 00629072 mov [esp+0x4C], eax
    Push(c, c.edx);  // 00629076 push edx
    c.eax = c.esp + 0x24u;  // 00629077 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0062907B push eax
    Push(c, c.ebx);  // 0062907C push ebx
    W32(c.esp + 0x98u, 0xDu);  // 0062907D mov dword ptr [esp+0x98], 0x0D
    W32(c.esp + 0x5Cu, c.ecx);  // 00629088 mov [esp+0x5C], ecx
    CallAt(c, R32(0x9221E0u), 0x00629092);  // 0062908C call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 00629092 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00629095 lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, c.edi);  // 00629099 mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x006290A5);  // 006290A0 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 006290A5 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x006290AF);  // 006290AA call 0x0011E4F0
    c.ecx = c.esp + 0x68u;  // 006290AF lea ecx, [esp+0x68]
    Push(c, c.esi);  // 006290B3 push esi
    Push(c, c.ecx);  // 006290B4 push ecx
    CallAt(c, R32(0x922B20u), 0x006290BB);  // 006290B5 call [0x00922B20]
    c.edx = R32(c.eax);  // 006290BB mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006290BD mov ecx, [eax+0x04]
    Push(c, 0x44480000u);  // 006290C0 push 0x44480000
    W32(c.esp + 0x44u, c.edx);  // 006290C5 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 006290C9 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 006290CC movss xmm2, dword ptr [esp+0x44]
    Push(c, 0x447A0000u);  // 006290D2 push 0x447A0000
    W32(c.esp + 0x50u, c.edx);  // 006290D7 mov [esp+0x50], edx
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 006290DB movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBE8u));  // 006290E1 addss xmm0, [0x0083EBE8]
    c.eax = c.esp + 0x54u;  // 006290E9 lea eax, [esp+0x54]
    W32(c.esp + 0x4Cu, c.ecx);  // 006290ED mov [esp+0x4C], ecx
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 006290F1 movss xmm1, dword ptr [esp+0x4C]
    Push(c, 0x442F0000u);  // 006290F7 push 0x442F0000
    Push(c, c.eax);  // 006290FC push eax
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 006290FD movss [esp+0x5C], xmm2
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 00629103 movss [esp+0x60], xmm1
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00629109 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922428u), 0x00629115);  // 0062910F call [0x00922428]
    c.esp = c.esp + 0x1Cu;  // 00629115 add esp, 0x1C
    Push(c, 0x810AD0u);  // 00629118 push 0x810AD0
    c.ecx = c.esp + 0x1Cu;  // 0062911D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00629126);  // 00629121 call 0x0011EB50
    Push(c, 0x0u);  // 00629126 push 0x00
    Push(c, 0x0u);  // 00629128 push 0x00
    Push(c, 0x0u);  // 0062912A push 0x00
    c.ecx = c.esp + 0x24u;  // 0062912C lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00629130 push 0xD786B4C
    Push(c, c.ecx);  // 00629135 push ecx
    W32(c.esp + 0x98u, 0xEu);  // 00629136 mov dword ptr [esp+0x98], 0x0E
    CallAt(c, R32(0x9221C4u), 0x00629147);  // 00629141 call [0x009221C4]
    c.ebx = c.eax;  // 00629147 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 00629149 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0062914C lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.ebx);  // 00629150 mov [esp+0x14], ebx
    W32(c.esp + 0x84u, c.edi);  // 00629154 mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x00629160);  // 0062915B call 0x0011D640
    c.edx = c.esp + 0x18u;  // 00629160 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00629164 push edx
    c.ecx = c.esp + 0x18u;  // 00629165 lea ecx, [esp+0x18]
    CallAt(c, 0x00119E50, 0x0062916E);  // 00629169 call 0x00119E50
    Push(c, 0x0u);  // 0062916E push 0x00
    Push(c, 0x0u);  // 00629170 push 0x00
    Push(c, 0x0u);  // 00629172 push 0x00
    Push(c, 0xD786B4Cu);  // 00629174 push 0xD786B4C
    Push(c, c.eax);  // 00629179 push eax
    W32(c.esp + 0x98u, 0xFu);  // 0062917A mov dword ptr [esp+0x98], 0x0F
    CallAt(c, R32(0x9221C4u), 0x0062918B);  // 00629185 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062918B add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0062918E lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 00629192 mov ebp, eax
    W32(c.esp + 0x84u, c.edi);  // 00629194 mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x006291A0);  // 0062919B call 0x0011D640
    c.eax = c.esp + 0x64u;  // 006291A0 lea eax, [esp+0x64]
    Push(c, c.ebx);  // 006291A4 push ebx
    Push(c, c.eax);  // 006291A5 push eax
    CallAt(c, R32(0x922B20u), 0x006291AC);  // 006291A6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006291AC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006291AE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006291B1 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 006291B4 mov [esp+0x30], ecx
    c.ecx = c.esp + 0x60u;  // 006291B8 lea ecx, [esp+0x60]
    Push(c, c.ebp);  // 006291BC push ebp
    Push(c, c.ecx);  // 006291BD push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 006291BE mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.eax);  // 006291C2 mov [esp+0x40], eax
    CallAt(c, R32(0x922B20u), 0x006291CC);  // 006291C6 call [0x00922B20]
    c.edx = R32(c.eax);  // 006291CC mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006291CE mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 006291D1 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 006291D5 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 006291D8 movss xmm2, dword ptr [esp+0x44]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x38u);  // 006291DE subss xmm2, [esp+0x38]
    W32(c.esp + 0x48u, c.ecx);  // 006291E4 mov [esp+0x48], ecx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 006291E8 movss xmm1, dword ptr [esp+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x3Cu);  // 006291EE subss xmm1, [esp+0x3C]
    W32(c.esp + 0x4Cu, c.edx);  // 006291F4 mov [esp+0x4C], edx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 006291F8 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 006291FE subss xmm0, [esp+0x40]
    c.eax = c.esp + 0x50u;  // 00629204 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00629208 push eax
    c.ecx = c.esp + 0x3Cu;  // 00629209 lea ecx, [esp+0x3C]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0062920D movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00629213 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 0062921B push ecx
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 0062921C movss [esp+0x58], xmm2
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00629222 movss [esp+0x5C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00629228 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0062922E movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00629234 movss [esp+0x48], xmm0
    CallAt(c, R32(0x922284u), 0x00629240);  // 0062923A call [0x00922284]
    c.edx = R32(c.esp + 0x40u);  // 00629240 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00629244 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00629248 mov ecx, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 0062924C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.edx);  // 00629254 mov [esp+0x34], edx
    c.edx = c.esp + 0x34u;  // 00629258 lea edx, [esp+0x34]
    W32(c.esp + 0x38u, c.eax);  // 0062925C mov [esp+0x38], eax
    Push(c, c.edx);  // 00629260 push edx
    c.eax = c.esp + 0x44u;  // 00629261 lea eax, [esp+0x44]
    Push(c, c.eax);  // 00629265 push eax
    W32(c.esp + 0x44u, c.ecx);  // 00629266 mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0062926A movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00629270 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00629276 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922290u), 0x00629282);  // 0062927C call [0x00922290]
    c.esp = c.esp + 0x20u;  // 00629282 add esp, 0x20
    Push(c, 0x7F7C7Cu);  // 00629285 push 0x7F7C7C
    c.ecx = c.esp + 0x1Cu;  // 0062928A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00629293);  // 0062928E call 0x0011EB50
    c.ecx = R32(c.esp + 0x28u);  // 00629293 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 00629297 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 0062929B mov eax, [esp+0x30]
    Push(c, 0x0u);  // 0062929F push 0x00
    W32(c.esp + 0x44u, c.ecx);  // 006292A1 mov [esp+0x44], ecx
    Push(c, 0x0u);  // 006292A5 push 0x00
    c.ecx = c.esp + 0x48u;  // 006292A7 lea ecx, [esp+0x48]
    W32(c.esp + 0x4Cu, c.edx);  // 006292AB mov [esp+0x4C], edx
    Push(c, c.ecx);  // 006292AF push ecx
    c.edx = c.esp + 0x24u;  // 006292B0 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006292B4 push edx
    Push(c, c.ebx);  // 006292B5 push ebx
    W32(c.esp + 0x98u, 0x10u);  // 006292B6 mov dword ptr [esp+0x98], 0x10
    W32(c.esp + 0x5Cu, c.eax);  // 006292C1 mov [esp+0x5C], eax
    CallAt(c, R32(0x9221E0u), 0x006292CB);  // 006292C5 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 006292CB add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006292CE lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, c.edi);  // 006292D2 mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x006292DE);  // 006292D9 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 006292DE push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x006292E8);  // 006292E3 call 0x0011E4F0
    c.eax = c.esp + 0x68u;  // 006292E8 lea eax, [esp+0x68]
    Push(c, c.esi);  // 006292EC push esi
    Push(c, c.eax);  // 006292ED push eax
    CallAt(c, R32(0x922B20u), 0x006292F4);  // 006292EE call [0x00922B20]
    c.ecx = R32(c.eax);  // 006292F4 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006292F6 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006292F9 mov eax, [eax+0x08]
    Push(c, 0x44480000u);  // 006292FC push 0x44480000
    W32(c.esp + 0x44u, c.ecx);  // 00629301 mov [esp+0x44], ecx
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 00629305 movss xmm2, dword ptr [esp+0x44]
    Push(c, 0x447A0000u);  // 0062930B push 0x447A0000
    W32(c.esp + 0x50u, c.eax);  // 00629310 mov [esp+0x50], eax
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00629314 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBE8u));  // 0062931A addss xmm0, [0x0083EBE8]
    c.ecx = c.esp + 0x54u;  // 00629322 lea ecx, [esp+0x54]
    W32(c.esp + 0x4Cu, c.edx);  // 00629326 mov [esp+0x4C], edx
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 0062932A movss xmm1, dword ptr [esp+0x4C]
    Push(c, 0x442F0000u);  // 00629330 push 0x442F0000
    Push(c, c.ecx);  // 00629335 push ecx
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 00629336 movss [esp+0x5C], xmm2
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 0062933C movss [esp+0x60], xmm1
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00629342 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922428u), 0x0062934E);  // 00629348 call [0x00922428]
    c.esp = c.esp + 0x1Cu;  // 0062934E add esp, 0x1C
    Push(c, 0x810ABCu);  // 00629351 push 0x810ABC
    c.ecx = c.esp + 0x1Cu;  // 00629356 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0062935F);  // 0062935A call 0x0011EB50
    Push(c, 0x0u);  // 0062935F push 0x00
    Push(c, 0x0u);  // 00629361 push 0x00
    Push(c, 0x0u);  // 00629363 push 0x00
    c.edx = c.esp + 0x24u;  // 00629365 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00629369 push 0xD786B4C
    Push(c, c.edx);  // 0062936E push edx
    W32(c.esp + 0x98u, 0x11u);  // 0062936F mov dword ptr [esp+0x98], 0x11
    CallAt(c, R32(0x9221C4u), 0x00629380);  // 0062937A call [0x009221C4]
    c.ebx = c.eax;  // 00629380 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 00629382 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00629385 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.ebx);  // 00629389 mov [esp+0x14], ebx
    W32(c.esp + 0x84u, c.edi);  // 0062938D mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x00629399);  // 00629394 call 0x0011D640
    c.eax = c.esp + 0x18u;  // 00629399 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0062939D push eax
    c.ecx = c.esp + 0x18u;  // 0062939E lea ecx, [esp+0x18]
    CallAt(c, 0x00119E50, 0x006293A7);  // 006293A2 call 0x00119E50
    Push(c, 0x0u);  // 006293A7 push 0x00
    Push(c, 0x0u);  // 006293A9 push 0x00
    Push(c, 0x0u);  // 006293AB push 0x00
    Push(c, 0xD786B4Cu);  // 006293AD push 0xD786B4C
    Push(c, c.eax);  // 006293B2 push eax
    W32(c.esp + 0x98u, 0x12u);  // 006293B3 mov dword ptr [esp+0x98], 0x12
    CallAt(c, R32(0x9221C4u), 0x006293C4);  // 006293BE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006293C4 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006293C7 lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 006293CB mov ebp, eax
    W32(c.esp + 0x84u, c.edi);  // 006293CD mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x006293D9);  // 006293D4 call 0x0011D640
    c.ecx = c.esp + 0x64u;  // 006293D9 lea ecx, [esp+0x64]
    Push(c, c.ebx);  // 006293DD push ebx
    Push(c, c.ecx);  // 006293DE push ecx
    CallAt(c, R32(0x922B20u), 0x006293E5);  // 006293DF call [0x00922B20]
    c.edx = R32(c.eax);  // 006293E5 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006293E7 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 006293EA mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 006293EE mov edx, [eax+0x08]
    c.eax = c.esp + 0x60u;  // 006293F1 lea eax, [esp+0x60]
    Push(c, c.ebp);  // 006293F5 push ebp
    Push(c, c.eax);  // 006293F6 push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 006293F7 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 006293FB mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x00629405);  // 006293FF call [0x00922B20]
    c.ecx = R32(c.eax);  // 00629405 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00629407 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0062940A mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.ecx);  // 0062940D mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 00629411 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 00629415 mov [esp+0x4C], eax
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00629419 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 0062941F subss xmm0, [esp+0x40]
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00629425 movss xmm1, dword ptr [esp+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x3Cu);  // 0062942B subss xmm1, [esp+0x3C]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 00629431 movss xmm2, dword ptr [esp+0x44]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x38u);  // 00629437 subss xmm2, [esp+0x38]
    c.ecx = c.esp + 0x50u;  // 0062943D lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00629441 push ecx
    c.edx = c.esp + 0x3Cu;  // 00629442 lea edx, [esp+0x3C]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00629446 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0062944C movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00629454 push edx
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 00629455 movss [esp+0x58], xmm2
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 0062945B movss [esp+0x5C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00629461 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00629467 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0062946D movss [esp+0x48], xmm0
    CallAt(c, R32(0x922284u), 0x00629479);  // 00629473 call [0x00922284]
    c.eax = R32(c.esp + 0x40u);  // 00629479 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0062947D mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 00629481 mov edx, [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 00629485 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.eax);  // 0062948D mov [esp+0x34], eax
    c.eax = c.esp + 0x34u;  // 00629491 lea eax, [esp+0x34]
    W32(c.esp + 0x38u, c.ecx);  // 00629495 mov [esp+0x38], ecx
    Push(c, c.eax);  // 00629499 push eax
    c.ecx = c.esp + 0x44u;  // 0062949A lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0062949E push ecx
    W32(c.esp + 0x44u, c.edx);  // 0062949F mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006294A3 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006294A9 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006294AF movss [esp+0x50], xmm0
    CallAt(c, R32(0x922290u), 0x006294BB);  // 006294B5 call [0x00922290]
    c.esp = c.esp + 0x20u;  // 006294BB add esp, 0x20
    Push(c, 0x7F7C7Cu);  // 006294BE push 0x7F7C7C
    c.ecx = c.esp + 0x1Cu;  // 006294C3 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006294CC);  // 006294C7 call 0x0011EB50
    c.edx = R32(c.esp + 0x28u);  // 006294CC mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 006294D0 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 006294D4 mov ecx, [esp+0x30]
    Push(c, 0x0u);  // 006294D8 push 0x00
    W32(c.esp + 0x44u, c.edx);  // 006294DA mov [esp+0x44], edx
    Push(c, 0x0u);  // 006294DE push 0x00
    c.edx = c.esp + 0x48u;  // 006294E0 lea edx, [esp+0x48]
    W32(c.esp + 0x4Cu, c.eax);  // 006294E4 mov [esp+0x4C], eax
    Push(c, c.edx);  // 006294E8 push edx
    c.eax = c.esp + 0x24u;  // 006294E9 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006294ED push eax
    Push(c, c.ebx);  // 006294EE push ebx
    W32(c.esp + 0x98u, 0x13u);  // 006294EF mov dword ptr [esp+0x98], 0x13
    W32(c.esp + 0x5Cu, c.ecx);  // 006294FA mov [esp+0x5C], ecx
    CallAt(c, R32(0x9221E0u), 0x00629504);  // 006294FE call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 00629504 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00629507 lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, c.edi);  // 0062950B mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x00629517);  // 00629512 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 00629517 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00629521);  // 0062951C call 0x0011E4F0
    c.ecx = c.esp + 0x68u;  // 00629521 lea ecx, [esp+0x68]
    Push(c, c.esi);  // 00629525 push esi
    Push(c, c.ecx);  // 00629526 push ecx
    CallAt(c, R32(0x922B20u), 0x0062952D);  // 00629527 call [0x00922B20]
    c.edx = R32(c.eax);  // 0062952D mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0062952F mov ecx, [eax+0x04]
    Push(c, 0x44480000u);  // 00629532 push 0x44480000
    W32(c.esp + 0x44u, c.edx);  // 00629537 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 0062953B mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 0062953E movss xmm2, dword ptr [esp+0x44]
    Push(c, 0x447A0000u);  // 00629544 push 0x447A0000
    W32(c.esp + 0x50u, c.edx);  // 00629549 mov [esp+0x50], edx
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0062954D movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBE8u));  // 00629553 addss xmm0, [0x0083EBE8]
    W32(c.esp + 0x4Cu, c.ecx);  // 0062955B mov [esp+0x4C], ecx
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 0062955F movss xmm1, dword ptr [esp+0x4C]
    Push(c, 0x442F0000u);  // 00629565 push 0x442F0000
    c.eax = c.esp + 0x58u;  // 0062956A lea eax, [esp+0x58]
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 0062956E movss [esp+0x58], xmm2
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00629574 movss [esp+0x5C], xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0062957A movss [esp+0x60], xmm0
    Push(c, c.eax);  // 00629580 push eax
    CallAt(c, R32(0x922428u), 0x00629587);  // 00629581 call [0x00922428]
    c.esp = c.esp + 0x1Cu;  // 00629587 add esp, 0x1C
    Push(c, 0x810AA8u);  // 0062958A push 0x810AA8
    c.ecx = c.esp + 0x1Cu;  // 0062958F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00629598);  // 00629593 call 0x0011EB50
    Push(c, 0x0u);  // 00629598 push 0x00
    Push(c, 0x0u);  // 0062959A push 0x00
    Push(c, 0x0u);  // 0062959C push 0x00
    c.ecx = c.esp + 0x24u;  // 0062959E lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006295A2 push 0xD786B4C
    Push(c, c.ecx);  // 006295A7 push ecx
    W32(c.esp + 0x98u, 0x14u);  // 006295A8 mov dword ptr [esp+0x98], 0x14
    CallAt(c, R32(0x9221C4u), 0x006295B9);  // 006295B3 call [0x009221C4]
    c.ebx = c.eax;  // 006295B9 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 006295BB add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006295BE lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.ebx);  // 006295C2 mov [esp+0x14], ebx
    W32(c.esp + 0x84u, c.edi);  // 006295C6 mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x006295D2);  // 006295CD call 0x0011D640
    c.edx = c.esp + 0x18u;  // 006295D2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006295D6 push edx
    c.ecx = c.esp + 0x18u;  // 006295D7 lea ecx, [esp+0x18]
    CallAt(c, 0x00119E50, 0x006295E0);  // 006295DB call 0x00119E50
    Push(c, 0x0u);  // 006295E0 push 0x00
    Push(c, 0x0u);  // 006295E2 push 0x00
    Push(c, 0x0u);  // 006295E4 push 0x00
    Push(c, 0xD786B4Cu);  // 006295E6 push 0xD786B4C
    Push(c, c.eax);  // 006295EB push eax
    W32(c.esp + 0x98u, 0x15u);  // 006295EC mov dword ptr [esp+0x98], 0x15
    CallAt(c, R32(0x9221C4u), 0x006295FD);  // 006295F7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006295FD add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00629600 lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 00629604 mov ebp, eax
    W32(c.esp + 0x84u, c.edi);  // 00629606 mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x00629612);  // 0062960D call 0x0011D640
    c.eax = c.esp + 0x64u;  // 00629612 lea eax, [esp+0x64]
    Push(c, c.ebx);  // 00629616 push ebx
    Push(c, c.eax);  // 00629617 push eax
    CallAt(c, R32(0x922B20u), 0x0062961E);  // 00629618 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0062961E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00629620 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00629623 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 00629626 mov [esp+0x30], ecx
    c.ecx = c.esp + 0x60u;  // 0062962A lea ecx, [esp+0x60]
    Push(c, c.ebp);  // 0062962E push ebp
    Push(c, c.ecx);  // 0062962F push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00629630 mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.eax);  // 00629634 mov [esp+0x40], eax
    CallAt(c, R32(0x922B20u), 0x0062963E);  // 00629638 call [0x00922B20]
    c.edx = R32(c.eax);  // 0062963E mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00629640 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00629643 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 00629647 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 0062964A movss xmm2, dword ptr [esp+0x44]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x38u);  // 00629650 subss xmm2, [esp+0x38]
    W32(c.esp + 0x48u, c.ecx);  // 00629656 mov [esp+0x48], ecx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0062965A movss xmm1, dword ptr [esp+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x3Cu);  // 00629660 subss xmm1, [esp+0x3C]
    W32(c.esp + 0x4Cu, c.edx);  // 00629666 mov [esp+0x4C], edx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0062966A movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 00629670 subss xmm0, [esp+0x40]
    c.eax = c.esp + 0x50u;  // 00629676 lea eax, [esp+0x50]
    Push(c, c.eax);  // 0062967A push eax
    c.ecx = c.esp + 0x3Cu;  // 0062967B lea ecx, [esp+0x3C]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0062967F movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00629685 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 0062968D push ecx
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 0062968E movss [esp+0x58], xmm2
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00629694 movss [esp+0x5C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0062969A movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006296A0 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006296A6 movss [esp+0x48], xmm0
    CallAt(c, R32(0x922284u), 0x006296B2);  // 006296AC call [0x00922284]
    c.edx = R32(c.esp + 0x40u);  // 006296B2 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 006296B6 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 006296BA mov ecx, [esp+0x48]
    W32(c.esp + 0x34u, c.edx);  // 006296BE mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 006296C2 mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.ecx);  // 006296C6 mov [esp+0x3C], ecx
    LoadSS(c, 0, R32(0x922EB8u));  // 006296CA movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x34u;  // 006296D2 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006296D6 push edx
    c.eax = c.esp + 0x44u;  // 006296D7 lea eax, [esp+0x44]
    Push(c, c.eax);  // 006296DB push eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006296DC movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006296E2 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006296E8 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922290u), 0x006296F4);  // 006296EE call [0x00922290]
    c.esp = c.esp + 0x20u;  // 006296F4 add esp, 0x20
    Push(c, 0x7F7C7Cu);  // 006296F7 push 0x7F7C7C
    c.ecx = c.esp + 0x1Cu;  // 006296FC lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00629705);  // 00629700 call 0x0011EB50
    c.ecx = R32(c.esp + 0x28u);  // 00629705 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 00629709 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 0062970D mov eax, [esp+0x30]
    Push(c, 0x0u);  // 00629711 push 0x00
    W32(c.esp + 0x44u, c.ecx);  // 00629713 mov [esp+0x44], ecx
    Push(c, 0x0u);  // 00629717 push 0x00
    c.ecx = c.esp + 0x48u;  // 00629719 lea ecx, [esp+0x48]
    W32(c.esp + 0x4Cu, c.edx);  // 0062971D mov [esp+0x4C], edx
    Push(c, c.ecx);  // 00629721 push ecx
    c.edx = c.esp + 0x24u;  // 00629722 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00629726 push edx
    Push(c, c.ebx);  // 00629727 push ebx
    W32(c.esp + 0x98u, 0x16u);  // 00629728 mov dword ptr [esp+0x98], 0x16
    W32(c.esp + 0x5Cu, c.eax);  // 00629733 mov [esp+0x5C], eax
    CallAt(c, R32(0x9221E0u), 0x0062973D);  // 00629737 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 0062973D add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00629740 lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, c.edi);  // 00629744 mov [esp+0x84], edi
    CallAt(c, 0x0011D640, 0x00629750);  // 0062974B call 0x0011D640
    c.eax = c.esp + 0x64u;  // 00629750 lea eax, [esp+0x64]
    Push(c, c.esi);  // 00629754 push esi
    Push(c, c.eax);  // 00629755 push eax
    CallAt(c, R32(0x922B20u), 0x0062975C);  // 00629756 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0062975C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0062975E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00629761 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 00629764 mov [esp+0x3C], ecx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00629768 movss xmm0, dword ptr [esp+0x3C]
    Push(c, 0x44480000u);  // 0062976E push 0x44480000
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00629773 movss [esp+0x4C], xmm0
    W32(c.esp + 0x44u, c.edx);  // 00629779 mov [esp+0x44], edx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0062977D movss xmm0, dword ptr [esp+0x44]
    Push(c, 0x447A0000u);  // 00629783 push 0x447A0000
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00629788 movss [esp+0x54], xmm0
    W32(c.esp + 0x4Cu, c.eax);  // 0062978E mov [esp+0x4C], eax
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00629792 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBE8u));  // 00629798 addss xmm0, [0x0083EBE8]
    c.ecx = c.esp + 0x50u;  // 006297A0 lea ecx, [esp+0x50]
    Push(c, 0x447A0000u);  // 006297A4 push 0x447A0000
    Push(c, c.ecx);  // 006297A9 push ecx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006297AA movss [esp+0x60], xmm0
    CallAt(c, R32(0x922428u), 0x006297B6);  // 006297B0 call [0x00922428]
    c.edx = R32(0x921F04u);  // 006297B6 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x7F8u);  // 006297BC mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 006297C2 push eax
    c.ecx = c.esp + 0x8Cu;  // 006297C3 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 006297CA push ecx
    CallAt(c, R32(0x922B20u), 0x006297D1);  // 006297CB call [0x00922B20]
    c.edx = R32(c.eax);  // 006297D1 mov edx, [eax]
    W32(c.esp + 0x6Cu, c.edx);  // 006297D3 mov [esp+0x6C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006297D7 mov ecx, [eax+0x04]
    W32(c.esp + 0x70u, c.ecx);  // 006297DA mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x8u);  // 006297DE mov edx, [eax+0x08]
    Push(c, 0x447A0000u);  // 006297E1 push 0x447A0000
    c.eax = c.esp + 0x70u;  // 006297E6 lea eax, [esp+0x70]
    Push(c, c.eax);  // 006297EA push eax
    Push(c, 0x3FC00000u);  // 006297EB push 0x3FC00000
    Push(c, 0x3F000000u);  // 006297F0 push 0x3F000000
    W32(c.esp + 0x84u, c.edx);  // 006297F5 mov [esp+0x84], edx
    CallAt(c, R32(0x922444u), 0x00629802);  // 006297FC call [0x00922444]
    Push(c, 0x3F800000u);  // 00629802 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0062980C);  // 00629807 call 0x0011E4F0
    Push(c, c.esi);  // 0062980C push esi
    CallAt(c, R32(0x922540u), 0x00629813);  // 0062980D call [0x00922540]
    c.ecx = R32(c.esp + 0xB4u);  // 00629813 mov ecx, [esp+0xB4]
    c.esp = c.esp + 0x38u;  // 0062981A add esp, 0x38
    W32(c.fs_base, c.ecx);  // 0062981D mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00629824 pop edi
    c.esi = Pop(c);  // 00629825 pop esi
    c.ebp = Pop(c);  // 00629826 pop ebp
    c.ebx = Pop(c);  // 00629827 pop ebx
    c.esp = c.esp + 0x78u;  // 00629828 add esp, 0x78
    return Ret(c);  // 0062982B ret
}

// BroLvl_pianlupo_SpawnPassengers (0062B210): calls Scr_GetEntArray, DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), ScrWait_NotifyName ("finished spawning"), DynArray_Resize ("hano_passenger"), the script interface's ScrEnt_SetAnimname, DynArray_Resize, the script interface's ScrActor_SetFloat_7e4, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, DynArray_Resize, the script interface's Actor_SetAllowedStances, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, ScrCall_ScrEnt_GetTarget, DynArray_Resize ("targetname"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetNode, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrPathNode_GetTarget, DynArray_Resize ("targetname"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrPathNode_GetTarget, the script interface's GScr_GetNode, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize (2 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrField_Slot_B6ABDC5E ("tag_passenger1"), DynArray_Resize, ScrField_Slot_B6ABDC5E ("tag_passenger2"), DynArray_Resize, ScrField_Slot_B6ABDC5E ("tag_passenger3"), DynArray_Resize, ScrField_Slot_B6ABDC5E ("tag_passenger4"), DynArray_Resize, ScrField_Slot_B6ABDC5E ("tag_passenger5"), DynArray_Resize (2 times), ScrField_Slot_B6ABDC5E ("tag_passenger6"), DynArray_Resize (2 times), ScrField_Slot_B6ABDC5E, DynArray_Resize, the script interface's GScr_LinkToTagWithOffset, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (2 times); sets to 1 the byte +0x6C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_SpawnPassengers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0062B210 push 0xFFFFFFFF
    Push(c, 0x355923u);  // 0062B212 push 0x355923
    c.eax = R32(c.fs_base);  // 0062B217 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062B21D push eax
    W32(c.fs_base, c.esp);  // 0062B21E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 0062B225 sub esp, 0x54
    Push(c, c.ebx);  // 0062B228 push ebx
    Push(c, c.ebp);  // 0062B229 push ebp
    Push(c, c.esi);  // 0062B22A push esi
    Push(c, c.edi);  // 0062B22B push edi
    c.ebx = 0u;  // 0062B22C xor ebx, ebx
    W32(c.esp + 0x6Cu, c.ebx);  // 0062B22E mov [esp+0x6C], ebx
    W32(c.esp + 0x34u, c.ebx);  // 0062B232 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0062B236 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 0062B23A mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 0062B23E mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 0062B242 mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.ebx);  // 0062B246 mov [esp+0x48], ebx
    Push(c, c.ebx);  // 0062B24A push ebx
    c.ecx = c.esp + 0x44u;  // 0062B24B lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0062B24F push ecx
    c.eax = 0xD786B4Cu;  // 0062B250 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0062B255 push eax
    c.edx = c.esp + 0x84u;  // 0062B256 lea edx, [esp+0x84]
    Push(c, c.edx);  // 0062B25D push edx
    W8(c.esp + 0x7Cu, uint8_t(0x2u));  // 0062B25E mov byte ptr [esp+0x7C], 0x02
    CallAt(c, 0x0011F5D0, 0x0062B268);  // 0062B263 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x58u);  // 0062B268 mov ecx, [esp+0x58]
    c.eax = 0u;  // 0062B26C xor eax, eax
    c.esp = c.esp + 0x10u;  // 0062B26E add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0062B273 setnle al
    if (c.eax == c.ebx) goto loc_0062B76D;  // 0062B278 jz 0x0062B76D
    c.edi = 0x1u;  // 0062B27E mov edi, 0x01
loc_0062B283:
    c.esi = c.edi - 0x1u;  // 0062B283 lea esi, [edi-0x01]
    if (c.esi < c.ecx) {  // 0062B288 jnb 0x0062B292
        c.eax = R32(c.esp + 0x40u);  // 0062B28A mov eax, [esp+0x40]
        c.eax = c.eax + c.ebx;  // 0062B28E add eax, ebx
        goto loc_0062B2A7;  // 0062B290 jmp 0x0062B2A7
    }
    c.ecx = c.edi + 0x3u;  // 0062B292 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0062B295 push ecx
    Push(c, c.edi);  // 0062B296 push edi
    c.ecx = c.esp + 0x48u;  // 0062B297 lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x0062B2A0);  // 0062B29B call 0x00015A90
    c.edx = R32(c.esp + 0x40u);  // 0062B2A0 mov edx, [esp+0x40]
    c.eax = c.ebx + c.edx * 1;  // 0062B2A4 lea eax, [ebx+edx*1]
loc_0062B2A7:
    c.eax = R32(c.eax);  // 0062B2A7 mov eax, [eax]
    Push(c, 0x0u);  // 0062B2A9 push 0x00
    Push(c, c.eax);  // 0062B2AB push eax
    CallAt(c, R32(0x922520u), 0x0062B2B2);  // 0062B2AC call [0x00922520]
    c.ebp = c.eax;  // 0062B2B2 mov ebp, eax
    c.eax = R32(c.esp + 0x44u);  // 0062B2B4 mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 0062B2B8 add esp, 0x08
    if (c.esi < c.eax) {  // 0062B2BD jnb 0x0062B2C8
        c.eax = R32(c.esp + 0x34u);  // 0062B2BF mov eax, [esp+0x34]
        c.esi = c.ebx + c.eax * 1;  // 0062B2C3 lea esi, [ebx+eax*1]
        goto loc_0062B2DD;  // 0062B2C6 jmp 0x0062B2DD
    }
    c.ecx = c.edi + 0x3u;  // 0062B2C8 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0062B2CB push ecx
    Push(c, c.edi);  // 0062B2CC push edi
    c.ecx = c.esp + 0x3Cu;  // 0062B2CD lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x0062B2D6);  // 0062B2D1 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 0062B2D6 mov edx, [esp+0x34]
    c.esi = c.ebx + c.edx * 1;  // 0062B2DA lea esi, [ebx+edx*1]
loc_0062B2DD:
    c.eax = c.esi;  // 0062B2DD mov eax, esi
    W32(c.eax, c.ebp);  // 0062B2DF mov [eax], ebp
    c.eax = R32(c.esp + 0x3Cu);  // 0062B2E1 mov eax, [esp+0x3C]
    c.ebp = c.edi - 0x1u;  // 0062B2E5 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 0062B2EA jb 0x0062B301
        c.eax = c.edi + 0x3u;  // 0062B2EC lea eax, [edi+0x03]
        Push(c, c.eax);  // 0062B2EF push eax
        Push(c, c.edi);  // 0062B2F0 push edi
        c.ecx = c.esp + 0x3Cu;  // 0062B2F1 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B2FA);  // 0062B2F5 call 0x00015A90
        c.ecx = R32(c.esp + 0x34u);  // 0062B2FA mov ecx, [esp+0x34]
        c.esi = c.ebx + c.ecx * 1;  // 0062B2FE lea esi, [ebx+ecx*1]
    }
    Push(c, 0x7F6000u);  // 0062B301 push 0x7F6000
    Push(c, c.ecx);  // 0062B306 push ecx
    c.eax = c.esi;  // 0062B307 mov eax, esi
    c.edx = R32(c.eax);  // 0062B309 mov edx, [eax]
    c.ecx = c.esp;  // 0062B30B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0062B30D mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0062B311 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x0062B318);  // 0062B313 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0062B318 add esp, 0x08
    Push(c, 0x80C334u);  // 0062B31B push 0x80C334
    c.ecx = c.esp + 0x18u;  // 0062B320 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0062B329);  // 0062B324 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x3Cu);
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 0062B32D mov byte ptr [esp+0x6C], 0x03
    if (ua >= ub) {  // 0062B332 jb 0x0062B349
        c.eax = c.edi + 0x3u;  // 0062B334 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0062B337 push eax
        Push(c, c.edi);  // 0062B338 push edi
        c.ecx = c.esp + 0x3Cu;  // 0062B339 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B342);  // 0062B33D call 0x00015A90
        c.ecx = R32(c.esp + 0x34u);  // 0062B342 mov ecx, [esp+0x34]
        c.esi = c.ebx + c.ecx * 1;  // 0062B346 lea esi, [ebx+ecx*1]
    }
    Push(c, c.ecx);  // 0062B349 push ecx
    c.edx = c.esp + 0x18u;  // 0062B34A lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0062B34E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0062B350 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0062B354 push edx
    CallAt(c, 0x0011D5E0, 0x0062B35A);  // 0062B355 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0062B35A mov eax, [esi]
    Push(c, c.eax);  // 0062B35C push eax
    CallAt(c, R32(0x922C44u), 0x0062B363);  // 0062B35D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0062B363 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0062B366 lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 0062B36A mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011D640, 0x0062B374);  // 0062B36F call 0x0011D640
    if (c.ebp >= R32(c.esp + 0x3Cu)) {  // 0062B378 jb 0x0062B38F
        c.ecx = c.edi + 0x3u;  // 0062B37A lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 0062B37D push ecx
        Push(c, c.edi);  // 0062B37E push edi
        c.ecx = c.esp + 0x3Cu;  // 0062B37F lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B388);  // 0062B383 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 0062B388 mov edx, [esp+0x34]
        c.esi = c.ebx + c.edx * 1;  // 0062B38C lea esi, [ebx+edx*1]
    }
    c.eax = c.esi;  // 0062B38F mov eax, esi
    c.eax = R32(c.eax);  // 0062B391 mov eax, [eax]
    Push(c, 0x461C4000u);  // 0062B393 push 0x461C4000
    Push(c, c.eax);  // 0062B398 push eax
    CallAt(c, R32(0x922D0Cu), 0x0062B39F);  // 0062B399 call [0x00922D0C]
    c.eax = R32(c.esp + 0x44u);  // 0062B39F mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 0062B3A3 add esp, 0x08
    if (c.ebp >= c.eax) {  // 0062B3A8 jb 0x0062B3BF
        c.ecx = c.edi + 0x3u;  // 0062B3AA lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 0062B3AD push ecx
        Push(c, c.edi);  // 0062B3AE push edi
        c.ecx = c.esp + 0x3Cu;  // 0062B3AF lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B3B8);  // 0062B3B3 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 0062B3B8 mov edx, [esp+0x34]
        c.esi = c.ebx + c.edx * 1;  // 0062B3BC lea esi, [ebx+edx*1]
    }
    c.eax = c.esi;  // 0062B3BF mov eax, esi
    c.eax = R32(c.eax);  // 0062B3C1 mov eax, [eax]
    Push(c, 0x40800000u);  // 0062B3C3 push 0x40800000
    Push(c, c.eax);  // 0062B3C8 push eax
    CallAt(c, R32(0x922DF4u), 0x0062B3CF);  // 0062B3C9 call [0x00922DF4]
    c.eax = R32(c.esp + 0x44u);  // 0062B3CF mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 0062B3D3 add esp, 0x08
    if (c.ebp >= c.eax) {  // 0062B3D8 jb 0x0062B3EF
        c.ecx = c.edi + 0x3u;  // 0062B3DA lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 0062B3DD push ecx
        Push(c, c.edi);  // 0062B3DE push edi
        c.ecx = c.esp + 0x3Cu;  // 0062B3DF lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B3E8);  // 0062B3E3 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 0062B3E8 mov edx, [esp+0x34]
        c.esi = c.ebx + c.edx * 1;  // 0062B3EC lea esi, [ebx+edx*1]
    }
    c.eax = c.esi;  // 0062B3EF mov eax, esi
    c.eax = R32(c.eax);  // 0062B3F1 mov eax, [eax]
    Push(c, 0x1u);  // 0062B3F3 push 0x01
    Push(c, c.eax);  // 0062B3F5 push eax
    CallAt(c, R32(0x922D14u), 0x0062B3FC);  // 0062B3F6 call [0x00922D14]
    c.eax = R32(c.esp + 0x44u);  // 0062B3FC mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 0062B400 add esp, 0x08
    if (c.ebp >= c.eax) {  // 0062B405 jb 0x0062B41C
        c.ecx = c.edi + 0x3u;  // 0062B407 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 0062B40A push ecx
        Push(c, c.edi);  // 0062B40B push edi
        c.ecx = c.esp + 0x3Cu;  // 0062B40C lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B415);  // 0062B410 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 0062B415 mov edx, [esp+0x34]
        c.esi = c.ebx + c.edx * 1;  // 0062B419 lea esi, [ebx+edx*1]
    }
    Push(c, 0x70B89A4u);  // 0062B41C push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0062B421 push 0x70B89A4
    c.eax = c.esi;  // 0062B426 mov eax, esi
    c.eax = R32(c.eax);  // 0062B428 mov eax, [eax]
    Push(c, 0x70B89A4u);  // 0062B42A push 0x70B89A4
    Push(c, c.eax);  // 0062B42F push eax
    CallAt(c, R32(0x922710u), 0x0062B436);  // 0062B430 call [0x00922710]
    c.eax = R32(c.esp + 0x4Cu);  // 0062B436 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x10u;  // 0062B43A add esp, 0x10
    if (c.ebp >= c.eax) {  // 0062B43F jb 0x0062B456
        c.eax = c.edi + 0x3u;  // 0062B441 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0062B444 push eax
        Push(c, c.edi);  // 0062B445 push edi
        c.ecx = c.esp + 0x3Cu;  // 0062B446 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B44F);  // 0062B44A call 0x00015A90
        c.ecx = R32(c.esp + 0x34u);  // 0062B44F mov ecx, [esp+0x34]
        c.esi = c.ebx + c.ecx * 1;  // 0062B453 lea esi, [ebx+ecx*1]
    }
    c.eax = c.esi;  // 0062B456 mov eax, esi
    c.ebp = R32(c.eax);  // 0062B458 mov ebp, [eax]
    Push(c, 0x10u);  // 0062B45A push 0x10
    CallAt(c, R32(0x922928u), 0x0062B462);  // 0062B45C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062B462 add esp, 0x04
    if (c.eax != 0) {  // 0062B467 jz 0x0062B482
        c.edx = R32(c.esp + 0x74u);  // 0062B469 mov edx, [esp+0x74]
        W32(c.eax, 0x7F4A28u);  // 0062B46D mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x613C40u);  // 0062B473 mov dword ptr [eax+0x04], 0x613C40
        W32(c.eax + 0x8u, c.ebp);  // 0062B47A mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.edx);  // 0062B47D mov [eax+0x0C], edx
        goto loc_0062B484;  // 0062B480 jmp 0x0062B484
    }
    c.eax = 0u;  // 0062B482 xor eax, eax
loc_0062B484:
    Push(c, 0x0u);  // 0062B484 push 0x00
    Push(c, c.eax);  // 0062B486 push eax
    Push(c, c.ebp);  // 0062B487 push ebp
    Push(c, 0x0u);  // 0062B488 push 0x00
    Push(c, 0x0u);  // 0062B48A push 0x00
    Push(c, 0x0u);  // 0062B48C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062B494);  // 0062B48E call [0x0092216C]
    c.ecx = R32(c.esp + 0x60u);  // 0062B494 mov ecx, [esp+0x60]
    c.eax = c.edi - 0x1u;  // 0062B498 lea eax, [edi-0x01]
    c.esp = c.esp + 0x18u;  // 0062B49B add esp, 0x18
    if (c.eax < c.ecx) {  // 0062B4A0 jnb 0x0062B4AB
        c.eax = R32(c.esp + 0x40u);  // 0062B4A2 mov eax, [esp+0x40]
        c.ecx = c.ebx + c.eax * 1;  // 0062B4A6 lea ecx, [ebx+eax*1]
        goto loc_0062B4C0;  // 0062B4A9 jmp 0x0062B4C0
    }
    c.ecx = c.edi + 0x3u;  // 0062B4AB lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0062B4AE push ecx
    Push(c, c.edi);  // 0062B4AF push edi
    c.ecx = c.esp + 0x48u;  // 0062B4B0 lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x0062B4B9);  // 0062B4B4 call 0x00015A90
    c.edx = R32(c.esp + 0x40u);  // 0062B4B9 mov edx, [esp+0x40]
    c.ecx = c.ebx + c.edx * 1;  // 0062B4BD lea ecx, [ebx+edx*1]
loc_0062B4C0:
    c.eax = c.esp + 0x24u;  // 0062B4C0 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0062B4C4 push eax
    CallAt(c, 0x00119E50, 0x0062B4CA);  // 0062B4C5 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x24u;  // 0062B4CD lea ecx, [esp+0x24]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 0062B4D1 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x0062B4DB);  // 0062B4D6 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0062B4DB mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_0062B74B;  // 0062B4E1 jz 0x0062B74B
    Push(c, 0x82DDA8u);  // 0062B4E7 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0062B4EC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0062B4F5);  // 0062B4F0 call 0x0011EB50
    c.eax = R32(c.esp + 0x48u);  // 0062B4F5 mov eax, [esp+0x48]
    c.ebp = c.edi - 0x1u;  // 0062B4F9 lea ebp, [edi-0x01]
    ua = c.ebp; ub = c.eax;
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 0062B4FE mov byte ptr [esp+0x6C], 0x04
    if (ua < ub) {  // 0062B503 jnb 0x0062B50D
        c.ecx = R32(c.esp + 0x40u);  // 0062B505 mov ecx, [esp+0x40]
        c.ecx = c.ecx + c.ebx;  // 0062B509 add ecx, ebx
        goto loc_0062B522;  // 0062B50B jmp 0x0062B522
    }
    c.edx = c.edi + 0x3u;  // 0062B50D lea edx, [edi+0x03]
    Push(c, c.edx);  // 0062B510 push edx
    Push(c, c.edi);  // 0062B511 push edi
    c.ecx = c.esp + 0x48u;  // 0062B512 lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x0062B51B);  // 0062B516 call 0x00015A90
    c.eax = R32(c.esp + 0x40u);  // 0062B51B mov eax, [esp+0x40]
    c.ecx = c.ebx + c.eax * 1;  // 0062B51F lea ecx, [ebx+eax*1]
loc_0062B522:
    c.edx = c.esp + 0x28u;  // 0062B522 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0062B526 push edx
    CallAt(c, 0x00119E50, 0x0062B52C);  // 0062B527 call 0x00119E50
    Push(c, 0x0u);  // 0062B52C push 0x00
    Push(c, 0x0u);  // 0062B52E push 0x00
    c.ecx = c.esp + 0x24u;  // 0062B530 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0062B534 push ecx
    Push(c, c.eax);  // 0062B535 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 0062B536 mov byte ptr [esp+0x7C], 0x05
    CallAt(c, R32(0x9221CCu), 0x0062B541);  // 0062B53B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0062B541 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 0062B547 mov [esp+0x18], eax
    if (ua == ub) {  // 0062B54B jnz 0x0062B555
        W32(c.esp + 0x18u, 0x0u);  // 0062B54D mov dword ptr [esp+0x18], 0x00
    }
    if (c.ebp >= R32(c.esp + 0x3Cu)) {  // 0062B559 jb 0x0062B570
        c.edx = c.edi + 0x3u;  // 0062B55B lea edx, [edi+0x03]
        Push(c, c.edx);  // 0062B55E push edx
        Push(c, c.edi);  // 0062B55F push edi
        c.ecx = c.esp + 0x3Cu;  // 0062B560 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B569);  // 0062B564 call 0x00015A90
        c.eax = R32(c.esp + 0x34u);  // 0062B569 mov eax, [esp+0x34]
        c.esi = c.ebx + c.eax * 1;  // 0062B56D lea esi, [ebx+eax*1]
    }
    c.eax = c.esi;  // 0062B570 mov eax, esi
    c.eax = R32(c.eax);  // 0062B572 mov eax, [eax]
    Push(c, c.eax);  // 0062B574 push eax
    CallAt(c, 0x0011DB20, 0x0062B57A);  // 0062B575 call 0x0011DB20
    c.ebp = c.eax;  // 0062B57A mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0062B57C add esp, 0x04
    if (c.ebp == 0) {  // 0062B581 jnz 0x0062B588
        c.ebp = 0x922E94u;  // 0062B583 mov ebp, 0x922E94
    }
    Push(c, 0x4F6B3C6u);  // 0062B588 push 0x4F6B3C6
    c.ecx = c.ebp;  // 0062B58D mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0062B594);  // 0062B58F call 0x0011DB70
    if (c.eax == 0) {  // 0062B596 jnz 0x0062B5A5
        Push(c, c.eax);  // 0062B598 push eax
        Push(c, 0x4F6B3C6u);  // 0062B599 push 0x4F6B3C6
        c.ecx = c.ebp;  // 0062B59E mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0062B5A5);  // 0062B5A0 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x18u);  // 0062B5A5 mov ecx, [esp+0x18]
    W32(c.eax, c.ecx);  // 0062B5A9 mov [eax], ecx
    c.ecx = c.esp + 0x28u;  // 0062B5AB lea ecx, [esp+0x28]
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 0062B5AF mov byte ptr [esp+0x6C], 0x04
    CallAt(c, 0x0011D640, 0x0062B5B9);  // 0062B5B4 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0062B5B9 lea ecx, [esp+0x1C]
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 0062B5BD mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011D640, 0x0062B5C7);  // 0062B5C2 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 0062B5C7 mov ecx, [esp+0x3C]
    c.eax = c.edi - 0x1u;  // 0062B5CB lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0062B5D0 jb 0x0062B5E7
        c.edx = c.edi + 0x3u;  // 0062B5D2 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0062B5D5 push edx
        Push(c, c.edi);  // 0062B5D6 push edi
        c.ecx = c.esp + 0x3Cu;  // 0062B5D7 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B5E0);  // 0062B5DB call 0x00015A90
        c.eax = R32(c.esp + 0x34u);  // 0062B5E0 mov eax, [esp+0x34]
        c.esi = c.ebx + c.eax * 1;  // 0062B5E4 lea esi, [ebx+eax*1]
    }
    c.ecx = c.esp + 0x2Cu;  // 0062B5E7 lea ecx, [esp+0x2C]
    c.eax = c.esi;  // 0062B5EB mov eax, esi
    c.eax = R32(c.eax);  // 0062B5ED mov eax, [eax]
    Push(c, c.ecx);  // 0062B5EF push ecx
    Push(c, c.eax);  // 0062B5F0 push eax
    CallAt(c, 0x0011DB20, 0x0062B5F6);  // 0062B5F1 call 0x0011DB20
    c.ebp = c.eax;  // 0062B5F6 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0062B5F8 add esp, 0x04
    if (c.ebp == 0) {  // 0062B5FD jnz 0x0062B604
        c.ebp = 0x922E94u;  // 0062B5FF mov ebp, 0x922E94
    }
    Push(c, 0x4F6B3C6u);  // 0062B604 push 0x4F6B3C6
    c.ecx = c.ebp;  // 0062B609 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0062B610);  // 0062B60B call 0x0011DB70
    if (c.eax == 0) {  // 0062B612 jnz 0x0062B621
        Push(c, c.eax);  // 0062B614 push eax
        Push(c, 0x4F6B3C6u);  // 0062B615 push 0x4F6B3C6
        c.ecx = c.ebp;  // 0062B61A mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0062B621);  // 0062B61C call 0x0011EA10
    }
    c.ecx = c.eax;  // 0062B621 mov ecx, eax
    CallAt(c, 0x00119A80, 0x0062B628);  // 0062B623 call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x2Cu;  // 0062B62B lea ecx, [esp+0x2C]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 0062B62F setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x0062B639);  // 0062B634 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0062B639 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_0062B74B;  // 0062B63F jz 0x0062B74B
    Push(c, 0x82DDA8u);  // 0062B645 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0062B64A lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0062B653);  // 0062B64E call 0x0011EB50
    c.ecx = R32(c.esp + 0x3Cu);  // 0062B653 mov ecx, [esp+0x3C]
    c.eax = c.edi - 0x1u;  // 0062B657 lea eax, [edi-0x01]
    ua = c.eax; ub = c.ecx;
    W8(c.esp + 0x6Cu, uint8_t(0x6u));  // 0062B65C mov byte ptr [esp+0x6C], 0x06
    if (ua >= ub) {  // 0062B661 jb 0x0062B678
        c.edx = c.edi + 0x3u;  // 0062B663 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0062B666 push edx
        Push(c, c.edi);  // 0062B667 push edi
        c.ecx = c.esp + 0x3Cu;  // 0062B668 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B671);  // 0062B66C call 0x00015A90
        c.eax = R32(c.esp + 0x34u);  // 0062B671 mov eax, [esp+0x34]
        c.esi = c.ebx + c.eax * 1;  // 0062B675 lea esi, [ebx+eax*1]
    }
    c.ecx = c.esp + 0x30u;  // 0062B678 lea ecx, [esp+0x30]
    c.eax = c.esi;  // 0062B67C mov eax, esi
    c.eax = R32(c.eax);  // 0062B67E mov eax, [eax]
    Push(c, c.ecx);  // 0062B680 push ecx
    Push(c, c.eax);  // 0062B681 push eax
    CallAt(c, 0x0011DB20, 0x0062B687);  // 0062B682 call 0x0011DB20
    c.ebp = c.eax;  // 0062B687 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0062B689 add esp, 0x04
    if (c.ebp == 0) {  // 0062B68E jnz 0x0062B695
        c.ebp = 0x922E94u;  // 0062B690 mov ebp, 0x922E94
    }
    Push(c, 0x4F6B3C6u);  // 0062B695 push 0x4F6B3C6
    c.ecx = c.ebp;  // 0062B69A mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0062B6A1);  // 0062B69C call 0x0011DB70
    if (c.eax == 0) {  // 0062B6A3 jnz 0x0062B6B2
        Push(c, c.eax);  // 0062B6A5 push eax
        Push(c, 0x4F6B3C6u);  // 0062B6A6 push 0x4F6B3C6
        c.ecx = c.ebp;  // 0062B6AB mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0062B6B2);  // 0062B6AD call 0x0011EA10
    }
    c.ecx = c.eax;  // 0062B6B2 mov ecx, eax
    CallAt(c, 0x00119A80, 0x0062B6B9);  // 0062B6B4 call 0x00119A80
    Push(c, 0x0u);  // 0062B6B9 push 0x00
    Push(c, 0x0u);  // 0062B6BB push 0x00
    c.edx = c.esp + 0x28u;  // 0062B6BD lea edx, [esp+0x28]
    Push(c, c.edx);  // 0062B6C1 push edx
    Push(c, c.eax);  // 0062B6C2 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 0062B6C3 mov byte ptr [esp+0x7C], 0x07
    CallAt(c, R32(0x9221CCu), 0x0062B6CE);  // 0062B6C8 call [0x009221CC]
    c.ebp = c.eax;  // 0062B6CE mov ebp, eax
    c.esp = c.esp + 0x10u;  // 0062B6D0 add esp, 0x10
    if (c.ebp == 0xFFFFFFFFu) {  // 0062B6D6 jnz 0x0062B6DA
        c.ebp = 0u;  // 0062B6D8 xor ebp, ebp
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 0062B6DA mov ecx, [esp+0x3C]
    c.eax = c.edi - 0x1u;  // 0062B6DE lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0062B6E3 jb 0x0062B6FA
        c.eax = c.edi + 0x3u;  // 0062B6E5 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0062B6E8 push eax
        Push(c, c.edi);  // 0062B6E9 push edi
        c.ecx = c.esp + 0x3Cu;  // 0062B6EA lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B6F3);  // 0062B6EE call 0x00015A90
        c.ecx = R32(c.esp + 0x34u);  // 0062B6F3 mov ecx, [esp+0x34]
        c.esi = c.ebx + c.ecx * 1;  // 0062B6F7 lea esi, [ebx+ecx*1]
    }
    c.esi = R32(c.esi);  // 0062B6FA mov esi, [esi]
    Push(c, c.esi);  // 0062B6FC push esi
    CallAt(c, 0x0011DB20, 0x0062B702);  // 0062B6FD call 0x0011DB20
    c.esi = c.eax;  // 0062B702 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0062B704 add esp, 0x04
    if (c.esi == 0) {  // 0062B709 jnz 0x0062B710
        c.esi = 0x922E94u;  // 0062B70B mov esi, 0x922E94
    }
    Push(c, 0xCF5A61C0u);  // 0062B710 push 0xCF5A61C0
    c.ecx = c.esi;  // 0062B715 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0062B71C);  // 0062B717 call 0x0011DB70
    if (c.eax == 0) {  // 0062B71E jnz 0x0062B72D
        Push(c, c.eax);  // 0062B720 push eax
        Push(c, 0xCF5A61C0u);  // 0062B721 push 0xCF5A61C0
        c.ecx = c.esi;  // 0062B726 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0062B72D);  // 0062B728 call 0x0011EA10
    }
    c.ecx = c.esp + 0x30u;  // 0062B72D lea ecx, [esp+0x30]
    W32(c.eax, c.ebp);  // 0062B731 mov [eax], ebp
    W8(c.esp + 0x6Cu, uint8_t(0x6u));  // 0062B733 mov byte ptr [esp+0x6C], 0x06
    CallAt(c, 0x0011D640, 0x0062B73D);  // 0062B738 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0062B73D lea ecx, [esp+0x20]
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 0062B741 mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011D640, 0x0062B74B);  // 0062B746 call 0x0011D640
loc_0062B74B:
    c.ecx = R32(c.esp + 0x48u);  // 0062B74B mov ecx, [esp+0x48]
    c.edi = c.edi + 1u;  // 0062B74F inc edi
    c.eax = 0u;  // 0062B750 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 0062B752 add ebx, 0x04
    c.edx = c.edi - 0x1u;  // 0062B755 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0062B75A setl al
    if (c.eax != 0) goto loc_0062B283;  // 0062B75F jnz 0x0062B283
    c.eax = R32(c.esp + 0x3Cu);  // 0062B765 mov eax, [esp+0x3C]
    if (int32_t(c.eax) != 0) goto loc_0062B77A;  // 0062B76B jnbe 0x0062B77A
loc_0062B76D:
    Push(c, 0x4u);  // 0062B76D push 0x04
    Push(c, 0x1u);  // 0062B76F push 0x01
    c.ecx = c.esp + 0x3Cu;  // 0062B771 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x0062B77A);  // 0062B775 call 0x00015A90
loc_0062B77A:
    c.esi = R32(c.esp + 0x34u);  // 0062B77A mov esi, [esp+0x34]
    c.eax = R32(c.esi);  // 0062B77E mov eax, [esi]
    Push(c, c.eax);  // 0062B780 push eax
    CallAt(c, 0x0011DB20, 0x0062B786);  // 0062B781 call 0x0011DB20
    c.edi = c.eax;  // 0062B786 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062B788 add esp, 0x04
    if (c.edi == 0) {  // 0062B78D jnz 0x0062B794
        c.edi = 0x922E94u;  // 0062B78F mov edi, 0x922E94
    }
    Push(c, 0x2CD7FBD6u);  // 0062B794 push 0x2CD7FBD6
    c.ecx = c.edi;  // 0062B799 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062B7A0);  // 0062B79B call 0x0011DB70
    if (c.eax == 0) {  // 0062B7A2 jnz 0x0062B7B1
        Push(c, c.eax);  // 0062B7A4 push eax
        Push(c, 0x2CD7FBD6u);  // 0062B7A5 push 0x2CD7FBD6
        c.ecx = c.edi;  // 0062B7AA mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062B7B1);  // 0062B7AC call 0x0011EA10
    }
    c.ecx = R32(0x8C9E48u);  // 0062B7B1 mov ecx, [0x008C9E48]
    W32(c.eax, c.ecx);  // 0062B7B7 mov [eax], ecx
    if (R32(c.esp + 0x3Cu) <= 0x1u) {  // 0062B7BE jnbe 0x0062B7D1
        Push(c, 0x5u);  // 0062B7C0 push 0x05
        Push(c, 0x2u);  // 0062B7C2 push 0x02
        c.ecx = c.esp + 0x3Cu;  // 0062B7C4 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B7CD);  // 0062B7C8 call 0x00015A90
        c.esi = R32(c.esp + 0x34u);  // 0062B7CD mov esi, [esp+0x34]
    }
    c.eax = R32(c.esi + 0x4u);  // 0062B7D1 mov eax, [esi+0x04]
    Push(c, c.eax);  // 0062B7D4 push eax
    CallAt(c, 0x0011DB20, 0x0062B7DA);  // 0062B7D5 call 0x0011DB20
    c.edi = c.eax;  // 0062B7DA mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062B7DC add esp, 0x04
    if (c.edi == 0) {  // 0062B7E1 jnz 0x0062B7E8
        c.edi = 0x922E94u;  // 0062B7E3 mov edi, 0x922E94
    }
    Push(c, 0x2CD7FBD6u);  // 0062B7E8 push 0x2CD7FBD6
    c.ecx = c.edi;  // 0062B7ED mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062B7F4);  // 0062B7EF call 0x0011DB70
    if (c.eax == 0) {  // 0062B7F6 jnz 0x0062B805
        Push(c, c.eax);  // 0062B7F8 push eax
        Push(c, 0x2CD7FBD6u);  // 0062B7F9 push 0x2CD7FBD6
        c.ecx = c.edi;  // 0062B7FE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062B805);  // 0062B800 call 0x0011EA10
    }
    c.edx = R32(0x8C9E54u);  // 0062B805 mov edx, [0x008C9E54]
    W32(c.eax, c.edx);  // 0062B80B mov [eax], edx
    if (R32(c.esp + 0x3Cu) <= 0x2u) {  // 0062B812 jnbe 0x0062B825
        Push(c, 0x6u);  // 0062B814 push 0x06
        Push(c, 0x3u);  // 0062B816 push 0x03
        c.ecx = c.esp + 0x3Cu;  // 0062B818 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B821);  // 0062B81C call 0x00015A90
        c.esi = R32(c.esp + 0x34u);  // 0062B821 mov esi, [esp+0x34]
    }
    c.eax = R32(c.esi + 0x8u);  // 0062B825 mov eax, [esi+0x08]
    Push(c, c.eax);  // 0062B828 push eax
    CallAt(c, 0x0011DB20, 0x0062B82E);  // 0062B829 call 0x0011DB20
    c.edi = c.eax;  // 0062B82E mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062B830 add esp, 0x04
    if (c.edi == 0) {  // 0062B835 jnz 0x0062B83C
        c.edi = 0x922E94u;  // 0062B837 mov edi, 0x922E94
    }
    Push(c, 0x2CD7FBD6u);  // 0062B83C push 0x2CD7FBD6
    c.ecx = c.edi;  // 0062B841 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062B848);  // 0062B843 call 0x0011DB70
    if (c.eax == 0) {  // 0062B84A jnz 0x0062B859
        Push(c, c.eax);  // 0062B84C push eax
        Push(c, 0x2CD7FBD6u);  // 0062B84D push 0x2CD7FBD6
        c.ecx = c.edi;  // 0062B852 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062B859);  // 0062B854 call 0x0011EA10
    }
    c.ecx = R32(0x8C9E60u);  // 0062B859 mov ecx, [0x008C9E60]
    W32(c.eax, c.ecx);  // 0062B85F mov [eax], ecx
    c.eax = R32(c.esp + 0x3Cu);  // 0062B861 mov eax, [esp+0x3C]
    c.ebp = 0x3u;  // 0062B865 mov ebp, 0x03
    if (c.eax <= c.ebp) {  // 0062B86C jnbe 0x0062B87F
        Push(c, 0x7u);  // 0062B86E push 0x07
        Push(c, 0x4u);  // 0062B870 push 0x04
        c.ecx = c.esp + 0x3Cu;  // 0062B872 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B87B);  // 0062B876 call 0x00015A90
        c.esi = R32(c.esp + 0x34u);  // 0062B87B mov esi, [esp+0x34]
    }
    c.eax = R32(c.esi + 0xCu);  // 0062B87F mov eax, [esi+0x0C]
    Push(c, c.eax);  // 0062B882 push eax
    CallAt(c, 0x0011DB20, 0x0062B888);  // 0062B883 call 0x0011DB20
    c.edi = c.eax;  // 0062B888 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062B88A add esp, 0x04
    if (c.edi == 0) {  // 0062B88F jnz 0x0062B896
        c.edi = 0x922E94u;  // 0062B891 mov edi, 0x922E94
    }
    Push(c, 0x2CD7FBD6u);  // 0062B896 push 0x2CD7FBD6
    c.ecx = c.edi;  // 0062B89B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062B8A2);  // 0062B89D call 0x0011DB70
    if (c.eax == 0) {  // 0062B8A4 jnz 0x0062B8B3
        Push(c, c.eax);  // 0062B8A6 push eax
        Push(c, 0x2CD7FBD6u);  // 0062B8A7 push 0x2CD7FBD6
        c.ecx = c.edi;  // 0062B8AC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062B8B3);  // 0062B8AE call 0x0011EA10
    }
    c.edx = R32(0x8C9E6Cu);  // 0062B8B3 mov edx, [0x008C9E6C]
    W32(c.eax, c.edx);  // 0062B8B9 mov [eax], edx
    c.eax = R32(c.esp + 0x3Cu);  // 0062B8BB mov eax, [esp+0x3C]
    c.ebx = 0x4u;  // 0062B8BF mov ebx, 0x04
    if (c.eax <= c.ebx) {  // 0062B8C6 jnbe 0x0062B8D9
        Push(c, 0x8u);  // 0062B8C8 push 0x08
        Push(c, 0x5u);  // 0062B8CA push 0x05
        c.ecx = c.esp + 0x3Cu;  // 0062B8CC lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B8D5);  // 0062B8D0 call 0x00015A90
        c.esi = R32(c.esp + 0x34u);  // 0062B8D5 mov esi, [esp+0x34]
    }
    c.eax = R32(c.esi + 0x10u);  // 0062B8D9 mov eax, [esi+0x10]
    Push(c, c.eax);  // 0062B8DC push eax
    CallAt(c, 0x0011DB20, 0x0062B8E2);  // 0062B8DD call 0x0011DB20
    c.edi = c.eax;  // 0062B8E2 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062B8E4 add esp, 0x04
    if (c.edi == 0) {  // 0062B8E9 jnz 0x0062B8F0
        c.edi = 0x922E94u;  // 0062B8EB mov edi, 0x922E94
    }
    Push(c, 0x2CD7FBD6u);  // 0062B8F0 push 0x2CD7FBD6
    c.ecx = c.edi;  // 0062B8F5 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062B8FC);  // 0062B8F7 call 0x0011DB70
    if (c.eax == 0) {  // 0062B8FE jnz 0x0062B90D
        Push(c, c.eax);  // 0062B900 push eax
        Push(c, 0x2CD7FBD6u);  // 0062B901 push 0x2CD7FBD6
        c.ecx = c.edi;  // 0062B906 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062B90D);  // 0062B908 call 0x0011EA10
    }
    c.ecx = R32(0x8C9E78u);  // 0062B90D mov ecx, [0x008C9E78]
    W32(c.eax, c.ecx);  // 0062B913 mov [eax], ecx
    if (R32(c.esp + 0x3Cu) <= 0x5u) {  // 0062B91A jnbe 0x0062B92D
        Push(c, 0x9u);  // 0062B91C push 0x09
        Push(c, 0x6u);  // 0062B91E push 0x06
        c.ecx = c.esp + 0x3Cu;  // 0062B920 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B929);  // 0062B924 call 0x00015A90
        c.esi = R32(c.esp + 0x34u);  // 0062B929 mov esi, [esp+0x34]
    }
    c.edi = c.esi + 0x14u;  // 0062B92D lea edi, [esi+0x14]
    c.eax = c.edi;  // 0062B930 mov eax, edi
    c.edx = R32(c.eax);  // 0062B932 mov edx, [eax]
    Push(c, c.edx);  // 0062B934 push edx
    CallAt(c, R32(0x922214u), 0x0062B93B);  // 0062B935 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0062B93B add esp, 0x04
    if (c.eax != 0) {  // 0062B940 jz 0x0062B998
        if (R32(c.esp + 0x3Cu) <= 0x5u) {  // 0062B947 jnbe 0x0062B95D
            Push(c, 0x9u);  // 0062B949 push 0x09
            Push(c, 0x6u);  // 0062B94B push 0x06
            c.ecx = c.esp + 0x3Cu;  // 0062B94D lea ecx, [esp+0x3C]
            CallAt(c, 0x00015A90, 0x0062B956);  // 0062B951 call 0x00015A90
            c.esi = R32(c.esp + 0x34u);  // 0062B956 mov esi, [esp+0x34]
            c.edi = c.esi + 0x14u;  // 0062B95A lea edi, [esi+0x14]
        }
        c.edi = R32(c.edi);  // 0062B95D mov edi, [edi]
        Push(c, c.edi);  // 0062B95F push edi
        CallAt(c, 0x0011DB20, 0x0062B965);  // 0062B960 call 0x0011DB20
        c.edi = c.eax;  // 0062B965 mov edi, eax
        c.esp = c.esp + 0x4u;  // 0062B967 add esp, 0x04
        if (c.edi == 0) {  // 0062B96C jnz 0x0062B973
            c.edi = 0x922E94u;  // 0062B96E mov edi, 0x922E94
        }
        Push(c, 0x2CD7FBD6u);  // 0062B973 push 0x2CD7FBD6
        c.ecx = c.edi;  // 0062B978 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0062B97F);  // 0062B97A call 0x0011DB70
        if (c.eax == 0) {  // 0062B981 jnz 0x0062B990
            Push(c, c.eax);  // 0062B983 push eax
            Push(c, 0x2CD7FBD6u);  // 0062B984 push 0x2CD7FBD6
            c.ecx = c.edi;  // 0062B989 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x0062B990);  // 0062B98B call 0x0011EA10
        }
        c.ecx = R32(0x8C9E84u);  // 0062B990 mov ecx, [0x008C9E84]
        W32(c.eax, c.ecx);  // 0062B996 mov [eax], ecx
    }
    c.eax = R32(c.esp + 0x3Cu);  // 0062B998 mov eax, [esp+0x3C]
    if (int32_t(c.eax) == 0) {  // 0062B99E jnbe 0x0062B9B0
        Push(c, c.ebx);  // 0062B9A0 push ebx
        Push(c, 0x1u);  // 0062B9A1 push 0x01
        c.ecx = c.esp + 0x3Cu;  // 0062B9A3 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B9AC);  // 0062B9A7 call 0x00015A90
        c.esi = R32(c.esp + 0x34u);  // 0062B9AC mov esi, [esp+0x34]
    }
    c.edx = R32(c.esi);  // 0062B9B0 mov edx, [esi]
    Push(c, 0x7FC0BCu);  // 0062B9B2 push 0x7FC0BC
    Push(c, c.ecx);  // 0062B9B7 push ecx
    c.eax = c.esp;  // 0062B9B8 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0062B9BA mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 0062B9BE mov [eax], edx
    CallAt(c, 0x0012AD40, 0x0062B9C5);  // 0062B9C0 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 0062B9C5 add esp, 0x04
    c.ecx = c.eax;  // 0062B9C8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0062B9CF);  // 0062B9CA call 0x0011DD20
    if (R32(c.esp + 0x3Cu) <= 0x1u) {  // 0062B9D4 jnbe 0x0062B9E7
        Push(c, 0x5u);  // 0062B9D6 push 0x05
        Push(c, 0x2u);  // 0062B9D8 push 0x02
        c.ecx = c.esp + 0x3Cu;  // 0062B9DA lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062B9E3);  // 0062B9DE call 0x00015A90
        c.esi = R32(c.esp + 0x34u);  // 0062B9E3 mov esi, [esp+0x34]
    }
    Push(c, 0x7F5C08u);  // 0062B9E7 push 0x7F5C08
    Push(c, c.ecx);  // 0062B9EC push ecx
    c.ecx = R32(c.esi + 0x4u);  // 0062B9ED mov ecx, [esi+0x04]
    c.eax = c.esp;  // 0062B9F0 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0062B9F2 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0062B9F6 mov [eax], ecx
    CallAt(c, 0x0012AD40, 0x0062B9FD);  // 0062B9F8 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 0062B9FD add esp, 0x04
    c.ecx = c.eax;  // 0062BA00 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0062BA07);  // 0062BA02 call 0x0011DD20
    if (R32(c.esp + 0x3Cu) <= 0x2u) {  // 0062BA0C jnbe 0x0062BA1E
        Push(c, 0x6u);  // 0062BA0E push 0x06
        Push(c, c.ebp);  // 0062BA10 push ebp
        c.ecx = c.esp + 0x3Cu;  // 0062BA11 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062BA1A);  // 0062BA15 call 0x00015A90
        c.esi = R32(c.esp + 0x34u);  // 0062BA1A mov esi, [esp+0x34]
    }
    c.edx = R32(c.esi + 0x8u);  // 0062BA1E mov edx, [esi+0x08]
    Push(c, 0x7FC094u);  // 0062BA21 push 0x7FC094
    Push(c, c.ecx);  // 0062BA26 push ecx
    c.eax = c.esp;  // 0062BA27 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0062BA29 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 0062BA2D mov [eax], edx
    CallAt(c, 0x0012AD40, 0x0062BA34);  // 0062BA2F call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 0062BA34 add esp, 0x04
    c.ecx = c.eax;  // 0062BA37 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0062BA3E);  // 0062BA39 call 0x0011DD20
    if (R32(c.esp + 0x3Cu) <= c.ebp) {  // 0062BA42 jnbe 0x0062BA54
        Push(c, 0x7u);  // 0062BA44 push 0x07
        Push(c, c.ebx);  // 0062BA46 push ebx
        c.ecx = c.esp + 0x3Cu;  // 0062BA47 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062BA50);  // 0062BA4B call 0x00015A90
        c.esi = R32(c.esp + 0x34u);  // 0062BA50 mov esi, [esp+0x34]
    }
    Push(c, 0x7F5BF8u);  // 0062BA54 push 0x7F5BF8
    Push(c, c.ecx);  // 0062BA59 push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0062BA5A mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0062BA5D mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0062BA5F mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0062BA63 mov [eax], ecx
    CallAt(c, 0x0012AD40, 0x0062BA6A);  // 0062BA65 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 0062BA6A add esp, 0x04
    c.ecx = c.eax;  // 0062BA6D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0062BA74);  // 0062BA6F call 0x0011DD20
    if (R32(c.esp + 0x3Cu) <= c.ebx) {  // 0062BA78 jnbe 0x0062BA8B
        Push(c, 0x8u);  // 0062BA7A push 0x08
        Push(c, 0x5u);  // 0062BA7C push 0x05
        c.ecx = c.esp + 0x3Cu;  // 0062BA7E lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062BA87);  // 0062BA82 call 0x00015A90
        c.esi = R32(c.esp + 0x34u);  // 0062BA87 mov esi, [esp+0x34]
    }
    c.edx = R32(c.esi + 0x10u);  // 0062BA8B mov edx, [esi+0x10]
    Push(c, 0x7F5BE8u);  // 0062BA8E push 0x7F5BE8
    Push(c, c.ecx);  // 0062BA93 push ecx
    c.eax = c.esp;  // 0062BA94 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0062BA96 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 0062BA9A mov [eax], edx
    CallAt(c, 0x0012AD40, 0x0062BAA1);  // 0062BA9C call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 0062BAA1 add esp, 0x04
    c.ecx = c.eax;  // 0062BAA4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0062BAAB);  // 0062BAA6 call 0x0011DD20
    c.eax = R32(c.esp + 0x3Cu);  // 0062BAAB mov eax, [esp+0x3C]
    c.edi = 0x5u;  // 0062BAAF mov edi, 0x05
    if (c.eax <= c.edi) {  // 0062BAB6 jnbe 0x0062BAC9
        Push(c, 0x9u);  // 0062BAB8 push 0x09
        Push(c, 0x6u);  // 0062BABA push 0x06
        c.ecx = c.esp + 0x3Cu;  // 0062BABC lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062BAC5);  // 0062BAC0 call 0x00015A90
        c.esi = R32(c.esp + 0x34u);  // 0062BAC5 mov esi, [esp+0x34]
    }
    c.esi = c.esi + 0x14u;  // 0062BAC9 add esi, 0x14
    c.eax = c.esi;  // 0062BACC mov eax, esi
    c.eax = R32(c.eax);  // 0062BACE mov eax, [eax]
    Push(c, c.eax);  // 0062BAD0 push eax
    CallAt(c, R32(0x922214u), 0x0062BAD7);  // 0062BAD1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0062BAD7 add esp, 0x04
    if (c.eax != 0) {  // 0062BADC jz 0x0062BB17
        if (R32(c.esp + 0x3Cu) <= c.edi) {  // 0062BAE2 jnbe 0x0062BAF8
            Push(c, 0x9u);  // 0062BAE4 push 0x09
            Push(c, 0x6u);  // 0062BAE6 push 0x06
            c.ecx = c.esp + 0x3Cu;  // 0062BAE8 lea ecx, [esp+0x3C]
            CallAt(c, 0x00015A90, 0x0062BAF1);  // 0062BAEC call 0x00015A90
            c.esi = R32(c.esp + 0x34u);  // 0062BAF1 mov esi, [esp+0x34]
            c.esi = c.esi + 0x14u;  // 0062BAF5 add esi, 0x14
        }
        Push(c, 0x7F5BD8u);  // 0062BAF8 push 0x7F5BD8
        Push(c, c.ecx);  // 0062BAFD push ecx
        c.ecx = R32(c.esi);  // 0062BAFE mov ecx, [esi]
        c.eax = c.esp;  // 0062BB00 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 0062BB02 mov [esp+0x38], esp
        W32(c.eax, c.ecx);  // 0062BB06 mov [eax], ecx
        CallAt(c, 0x0012AD40, 0x0062BB0D);  // 0062BB08 call 0x0012AD40
        c.esp = c.esp + 0x4u;  // 0062BB0D add esp, 0x04
        c.ecx = c.eax;  // 0062BB10 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x0062BB17);  // 0062BB12 call 0x0011DD20
    }
    c.edx = R32(c.esp + 0x3Cu);  // 0062BB17 mov edx, [esp+0x3C]
    c.eax = 0u;  // 0062BB1B xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0062BB1F setnle al
    if (c.eax == 0) goto loc_0062BC8C;  // 0062BB24 jz 0x0062BC8C
    c.ebp = 0u;  // 0062BB2A xor ebp, ebp
    c.edi = 0x1u;  // 0062BB2C mov edi, 0x01
    c.ebx = c.edx;  // 0062BB31 mov ebx, edx
loc_0062BB33:
    c.eax = c.edi - 0x1u;  // 0062BB33 lea eax, [edi-0x01]
    if (c.eax < c.ebx) {  // 0062BB38 jnb 0x0062BB43
        c.edx = R32(c.esp + 0x34u);  // 0062BB3A mov edx, [esp+0x34]
        c.esi = c.edx + c.ebp * 1;  // 0062BB3E lea esi, [edx+ebp*1]
        goto loc_0062BB5C;  // 0062BB41 jmp 0x0062BB5C
    }
    c.eax = c.edi + 0x3u;  // 0062BB43 lea eax, [edi+0x03]
    Push(c, c.eax);  // 0062BB46 push eax
    Push(c, c.edi);  // 0062BB47 push edi
    c.ecx = c.esp + 0x3Cu;  // 0062BB48 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x0062BB51);  // 0062BB4C call 0x00015A90
    c.ecx = R32(c.esp + 0x34u);  // 0062BB51 mov ecx, [esp+0x34]
    c.ebx = R32(c.esp + 0x3Cu);  // 0062BB55 mov ebx, [esp+0x3C]
    c.esi = c.ecx + c.ebp * 1;  // 0062BB59 lea esi, [ecx+ebp*1]
loc_0062BB5C:
    c.edx = R32(c.esi);  // 0062BB5C mov edx, [esi]
    Push(c, c.edx);  // 0062BB5E push edx
    CallAt(c, R32(0x922214u), 0x0062BB65);  // 0062BB5F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0062BB65 add esp, 0x04
    if (c.eax == 0) goto loc_0062BC76;  // 0062BB6A jz 0x0062BC76
    c.xmm[0] = X86Xmm{};  // 0062BB70 xorps xmm0, xmm0
    c.eax = c.edi - 0x1u;  // 0062BB73 lea eax, [edi-0x01]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0062BB78 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0062BB7E movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0062BB84 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0062BB8A movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0062BB90 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0062BB96 movss [esp+0x60], xmm0
    if (ua >= ub) {  // 0062BB9C jb 0x0062BBB7
        c.eax = c.edi + 0x3u;  // 0062BB9E lea eax, [edi+0x03]
        Push(c, c.eax);  // 0062BBA1 push eax
        Push(c, c.edi);  // 0062BBA2 push edi
        c.ecx = c.esp + 0x3Cu;  // 0062BBA3 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062BBAC);  // 0062BBA7 call 0x00015A90
        c.ecx = R32(c.esp + 0x34u);  // 0062BBAC mov ecx, [esp+0x34]
        c.ebx = R32(c.esp + 0x3Cu);  // 0062BBB0 mov ebx, [esp+0x3C]
        c.esi = c.ecx + c.ebp * 1;  // 0062BBB4 lea esi, [ecx+ebp*1]
    }
    Push(c, c.ecx);  // 0062BBB7 push ecx
    c.eax = c.esi;  // 0062BBB8 mov eax, esi
    c.edx = R32(c.eax);  // 0062BBBA mov edx, [eax]
    c.ecx = c.esp;  // 0062BBBC mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0062BBBE mov [esp+0x34], esp
    W32(c.ecx, c.edx);  // 0062BBC2 mov [ecx], edx
    CallAt(c, 0x0012AD40, 0x0062BBC9);  // 0062BBC4 call 0x0012AD40
    W32(c.esp + 0x34u, c.eax);  // 0062BBC9 mov [esp+0x34], eax
    c.eax = c.edi - 0x1u;  // 0062BBCD lea eax, [edi-0x01]
    c.esp = c.esp + 0x4u;  // 0062BBD0 add esp, 0x04
    if (c.eax >= c.ebx) {  // 0062BBD5 jb 0x0062BBF0
        c.eax = c.edi + 0x3u;  // 0062BBD7 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0062BBDA push eax
        Push(c, c.edi);  // 0062BBDB push edi
        c.ecx = c.esp + 0x3Cu;  // 0062BBDC lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062BBE5);  // 0062BBE0 call 0x00015A90
        c.ecx = R32(c.esp + 0x34u);  // 0062BBE5 mov ecx, [esp+0x34]
        c.ebx = R32(c.esp + 0x3Cu);  // 0062BBE9 mov ebx, [esp+0x3C]
        c.esi = c.ecx + c.ebp * 1;  // 0062BBED lea esi, [ecx+ebp*1]
    }
    Push(c, 0x0u);  // 0062BBF0 push 0x00
    c.edx = c.esp + 0x50u;  // 0062BBF2 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0062BBF6 push edx
    c.edx = R32(c.esp + 0x38u);  // 0062BBF7 mov edx, [esp+0x38]
    c.ecx = c.esp + 0x60u;  // 0062BBFB lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0062BBFF push ecx
    c.ecx = R32(c.esp + 0x80u);  // 0062BC00 mov ecx, [esp+0x80]
    Push(c, c.edx);  // 0062BC07 push edx
    c.eax = c.esi;  // 0062BC08 mov eax, esi
    c.eax = R32(c.eax);  // 0062BC0A mov eax, [eax]
    Push(c, c.ecx);  // 0062BC0C push ecx
    Push(c, c.eax);  // 0062BC0D push eax
    CallAt(c, R32(0x9224F4u), 0x0062BC14);  // 0062BC0E call [0x009224F4]
    c.eax = c.edi - 0x1u;  // 0062BC14 lea eax, [edi-0x01]
    c.esp = c.esp + 0x18u;  // 0062BC17 add esp, 0x18
    if (c.eax >= c.ebx) {  // 0062BC1C jb 0x0062BC37
        c.edx = c.edi + 0x3u;  // 0062BC1E lea edx, [edi+0x03]
        Push(c, c.edx);  // 0062BC21 push edx
        Push(c, c.edi);  // 0062BC22 push edi
        c.ecx = c.esp + 0x3Cu;  // 0062BC23 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0062BC2C);  // 0062BC27 call 0x00015A90
        c.eax = R32(c.esp + 0x34u);  // 0062BC2C mov eax, [esp+0x34]
        c.ebx = R32(c.esp + 0x3Cu);  // 0062BC30 mov ebx, [esp+0x3C]
        c.esi = c.eax + c.ebp * 1;  // 0062BC34 lea esi, [eax+ebp*1]
    }
    c.esi = R32(c.esi);  // 0062BC37 mov esi, [esi]
    Push(c, 0x10u);  // 0062BC39 push 0x10
    CallAt(c, R32(0x922928u), 0x0062BC41);  // 0062BC3B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062BC41 add esp, 0x04
    if (c.eax != 0) {  // 0062BC46 jz 0x0062BC61
        c.ecx = R32(c.esp + 0x74u);  // 0062BC48 mov ecx, [esp+0x74]
        W32(c.eax, 0x7F4A28u);  // 0062BC4C mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x620B90u);  // 0062BC52 mov dword ptr [eax+0x04], 0x620B90
        W32(c.eax + 0x8u, c.esi);  // 0062BC59 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0062BC5C mov [eax+0x0C], ecx
        goto loc_0062BC63;  // 0062BC5F jmp 0x0062BC63
    }
    c.eax = 0u;  // 0062BC61 xor eax, eax
loc_0062BC63:
    Push(c, 0x0u);  // 0062BC63 push 0x00
    Push(c, c.eax);  // 0062BC65 push eax
    Push(c, c.esi);  // 0062BC66 push esi
    Push(c, 0x0u);  // 0062BC67 push 0x00
    Push(c, 0x0u);  // 0062BC69 push 0x00
    Push(c, 0x0u);  // 0062BC6B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062BC73);  // 0062BC6D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062BC73 add esp, 0x18
loc_0062BC76:
    c.edi = c.edi + 1u;  // 0062BC76 inc edi
    c.eax = 0u;  // 0062BC77 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0062BC79 add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 0062BC7C lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebx)) ? 1u : 0u);  // 0062BC81 setl al
    if (c.eax != 0) goto loc_0062BB33;  // 0062BC86 jnz 0x0062BB33
loc_0062BC8C:
    c.eax = R32(c.esp + 0x40u);  // 0062BC8C mov eax, [esp+0x40]
    ua = c.eax;
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 0062BC92 mov byte ptr [esp+0x6C], 0x01
    if (ua != 0) {  // 0062BC97 jz 0x0062BCA2
        Push(c, c.eax);  // 0062BC99 push eax
        CallAt(c, 0x002F5E10, 0x0062BC9F);  // 0062BC9A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062BC9F add esp, 0x04
    }
    c.eax = R32(c.esp + 0x34u);  // 0062BCA2 mov eax, [esp+0x34]
    ua = c.eax;
    W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 0062BCA8 mov byte ptr [esp+0x6C], 0x00
    if (ua != 0) {  // 0062BCAD jz 0x0062BCB8
        Push(c, c.eax);  // 0062BCAF push eax
        CallAt(c, 0x002F5E10, 0x0062BCB5);  // 0062BCB0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062BCB5 add esp, 0x04
    }
    c.ecx = c.esp + 0x78u;  // 0062BCB8 lea ecx, [esp+0x78]
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0062BCBC mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062BCC9);  // 0062BCC4 call 0x0011D640
    c.ecx = R32(c.esp + 0x64u);  // 0062BCC9 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 0062BCCD pop edi
    c.esi = Pop(c);  // 0062BCCE pop esi
    c.ebp = Pop(c);  // 0062BCCF pop ebp
    W32(c.fs_base, c.ecx);  // 0062BCD0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062BCD7 pop ebx
    c.esp = c.esp + 0x60u;  // 0062BCD8 add esp, 0x60
    return Ret(c);  // 0062BCDB ret
}

// BroLvl_pianlupo_Event8EndEnemyGoals (0062E140): calls Scr_GetNodeArray ("targetname", "ev8_end_enemy_goals1"), Scr_GetNodeArray ("targetname", "ev8_end_enemy_goals2"), Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("final_1_end", "final_mid1"), Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("final_1_end", "final_mid2"), Scr_HashName ("final_1_end"), the script interface's Scr_QueueNotify, the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("final_2_end", "final_left1"), Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("final_2_end", "final_left2"), Scr_HashName ("final_2_end"), the script interface's Scr_QueueNotify, the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("final_3_end", "final_right1"), Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("final_3_end", "final_right2"), Scr_HashName ("final_3_end"), the script interface's Scr_QueueNotify, the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("final_4_end", "final_mid1"), Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("final_4_end", "final_mid2"), Scr_WaitTill, Scr_HashName ("final_4_end"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_Free (notify hashes 0xFFFFFFFF, 0x40000000, 0x3F000000); sets to 1 the bytes +0x935, +0xE0 of an object it holds (the level object for a notify); threads of BroScr_SquadManagerSpawnSquad; in an SEH frame, its script strings released
void BroLvl_pianlupo_Event8EndEnemyGoals(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0062E140 push 0xFFFFFFFF
    Push(c, 0x355C31u);  // 0062E142 push 0x355C31
    c.eax = R32(c.fs_base);  // 0062E147 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062E14D push eax
    W32(c.fs_base, c.esp);  // 0062E14E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xBCu;  // 0062E155 sub esp, 0xBC
    c.eax = R32(0x921F04u);  // 0062E15B mov eax, [0x00921F04]
    Push(c, c.ebx);  // 0062E160 push ebx
    Push(c, c.ebp);  // 0062E161 push ebp
    Push(c, c.esi);  // 0062E162 push esi
    Push(c, c.edi);  // 0062E163 push edi
    Push(c, 0x82DDA8u);  // 0062E164 push 0x82DDA8
    c.ecx = c.esp + 0x30u;  // 0062E169 lea ecx, [esp+0x30]
    W8(c.eax + 0x935u, uint8_t(0x1u));  // 0062E16D mov byte ptr [eax+0x935], 0x01
    CallAt(c, 0x0011EB50, 0x0062E179);  // 0062E174 call 0x0011EB50
    c.edi = 0u;  // 0062E179 xor edi, edi
    Push(c, 0x811090u);  // 0062E17B push 0x811090
    c.ecx = c.esp + 0x1Cu;  // 0062E180 lea ecx, [esp+0x1C]
    W32(c.esp + 0xD8u, c.edi);  // 0062E184 mov [esp+0xD8], edi
    CallAt(c, 0x0011EB50, 0x0062E190);  // 0062E18B call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 0062E190 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x924u;  // 0062E196 add ecx, 0x924
    Push(c, c.ecx);  // 0062E19C push ecx
    c.edx = c.esp + 0x30u;  // 0062E19D lea edx, [esp+0x30]
    Push(c, c.edx);  // 0062E1A1 push edx
    c.eax = c.esp + 0x20u;  // 0062E1A2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0062E1A6 push eax
    W8(c.esp + 0xE0u, uint8_t(0x1u));  // 0062E1A7 mov byte ptr [esp+0xE0], 0x01
    CallAt(c, 0x0011F1B0, 0x0062E1B4);  // 0062E1AF call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 0062E1B4 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0062E1B7 lea ecx, [esp+0x18]
    W8(c.esp + 0xD4u, uint8_t(0x0u));  // 0062E1BB mov byte ptr [esp+0xD4], 0x00
    CallAt(c, 0x0011D640, 0x0062E1C8);  // 0062E1C3 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0062E1C8 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x2Cu;  // 0062E1CB lea ecx, [esp+0x2C]
    W32(c.esp + 0xD4u, c.ebp);  // 0062E1CF mov [esp+0xD4], ebp
    CallAt(c, 0x0011D640, 0x0062E1DB);  // 0062E1D6 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 0062E1DB mov ecx, [0x00921F04]
    W32(c.ecx + 0x8BCu, c.edi);  // 0062E1E1 mov [ecx+0x8BC], edi
    Push(c, 0x82DDA8u);  // 0062E1E7 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0062E1EC lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0062E1F5);  // 0062E1F0 call 0x0011EB50
    Push(c, 0x811078u);  // 0062E1F5 push 0x811078
    c.ecx = c.esp + 0x30u;  // 0062E1FA lea ecx, [esp+0x30]
    W32(c.esp + 0xD8u, 0x2u);  // 0062E1FE mov dword ptr [esp+0xD8], 0x02
    CallAt(c, 0x0011EB50, 0x0062E20E);  // 0062E209 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0062E20E mov edx, [0x00921F04]
    c.edx = c.edx + 0x898u;  // 0062E214 add edx, 0x898
    Push(c, c.edx);  // 0062E21A push edx
    c.eax = c.esp + 0x1Cu;  // 0062E21B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0062E21F push eax
    c.ecx = c.esp + 0x34u;  // 0062E220 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0062E224 push ecx
    W8(c.esp + 0xE0u, uint8_t(0x3u));  // 0062E225 mov byte ptr [esp+0xE0], 0x03
    CallAt(c, 0x0011F1B0, 0x0062E232);  // 0062E22D call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 0062E232 add esp, 0x0C
    c.ecx = c.esp + 0x2Cu;  // 0062E235 lea ecx, [esp+0x2C]
    W8(c.esp + 0xD4u, uint8_t(0x2u));  // 0062E239 mov byte ptr [esp+0xD4], 0x02
    CallAt(c, 0x0011D640, 0x0062E246);  // 0062E241 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0062E246 lea ecx, [esp+0x18]
    W32(c.esp + 0xD4u, c.ebp);  // 0062E24A mov [esp+0xD4], ebp
    CallAt(c, 0x0011D640, 0x0062E256);  // 0062E251 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0062E256 mov edx, [0x00921F04]
    W32(c.edx + 0x954u, c.edi);  // 0062E25C mov [edx+0x954], edi
    c.edx = 0u;  // 0062E262 xor edx, edx
    W32(c.esp + 0x1Cu, c.edx);  // 0062E264 mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.edi);  // 0062E268 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 0062E26C mov [esp+0x24], edi
    c.eax = R32(0x921F04u);  // 0062E270 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x9ACu);  // 0062E275 mov ecx, [eax+0x9AC]
    c.ebx = 0x4u;  // 0062E27B mov ebx, 0x04
    c.esi = 0u;  // 0062E280 xor esi, esi
    ua = c.ecx; ub = c.edi;
    W32(c.esp + 0xD4u, c.ebx);  // 0062E284 mov [esp+0xD4], ebx
    W32(c.esp + 0x18u, 0x623890u);  // 0062E28B mov dword ptr [esp+0x18], 0x623890
    if (ua == ub) goto loc_0062ED0D;  // 0062E293 jz 0x0062ED0D
    c.esp = c.esp;  // 0062E299 lea esp, [esp]
loc_0062E2A0:
    if (c.ecx != 0x1u) goto loc_0062E424;  // 0062E2A3 jnz 0x0062E424
    if (c.esi == c.ecx) goto loc_0062E424;  // 0062E2AB jz 0x0062E424
    Push(c, 0x81106Cu);  // 0062E2B1 push 0x81106C
    c.ecx = c.esp + 0x84u;  // 0062E2B6 lea ecx, [esp+0x84]
    c.esi = c.eax + 0x4u;  // 0062E2BD lea esi, [eax+0x04]
    CallAt(c, 0x0011EB50, 0x0062E2C5);  // 0062E2C0 call 0x0011EB50
    c.edi = c.eax;  // 0062E2C5 mov edi, eax
    Push(c, 0x811060u);  // 0062E2C7 push 0x811060
    c.ecx = c.esp + 0x74u;  // 0062E2CC lea ecx, [esp+0x74]
    W8(c.esp + 0xD8u, uint8_t(0x5u));  // 0062E2D0 mov byte ptr [esp+0xD8], 0x05
    CallAt(c, 0x0011EB50, 0x0062E2DD);  // 0062E2D8 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0062E2DD movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x18u;  // 0062E2E5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0062E2E9 push ecx
    c.edx = c.esp + 0x80u;  // 0062E2EA lea edx, [esp+0x80]
    Push(c, c.edx);  // 0062E2F1 push edx
    Push(c, c.edi);  // 0062E2F2 push edi
    c.ecx = c.esp + 0x20u;  // 0062E2F3 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0062E2F7 push ecx
    c.edx = c.esp + 0x20u;  // 0062E2F8 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0062E2FC push edx
    Push(c, c.eax);  // 0062E2FD push eax
    Push(c, c.ecx);  // 0062E2FE push ecx
    c.ecx = R32(c.esi);  // 0062E2FF mov ecx, [esi]
    c.eax = c.esp;  // 0062E301 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0062E303 mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 0062E307 push 0x14C5A0
    Push(c, 0x0u);  // 0062E30C push 0x00
    Push(c, 0x0u);  // 0062E30E push 0x00
    Push(c, 0x0u);  // 0062E310 push 0x00
    c.ebp = 0x3u;  // 0062E312 mov ebp, 0x03
    Push(c, 0x0u);  // 0062E317 push 0x00
    W8(c.esp + 0x104u, uint8_t(0x6u));  // 0062E319 mov byte ptr [esp+0x104], 0x06
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 0062E321 movss [esp+0xAC], xmm0
    W32(c.esp + 0x44u, c.ebp);  // 0062E32A mov [esp+0x44], ebp
    W32(c.esp + 0x40u, 0x1u);  // 0062E32E mov dword ptr [esp+0x40], 0x01
    W32(c.eax, c.ecx);  // 0062E336 mov [eax], ecx
    CallAt(c, 0x00660320, 0x0062E33D);  // 0062E338 call 0x00660320
    c.esp = c.esp + 0x30u;  // 0062E33D add esp, 0x30
    c.ecx = c.esp + 0x70u;  // 0062E340 lea ecx, [esp+0x70]
    W8(c.esp + 0xD4u, uint8_t(0x5u));  // 0062E344 mov byte ptr [esp+0xD4], 0x05
    CallAt(c, 0x0011D640, 0x0062E351);  // 0062E34C call 0x0011D640
    c.ecx = c.esp + 0x80u;  // 0062E351 lea ecx, [esp+0x80]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 0062E358 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x0062E364);  // 0062E35F call 0x0011D640
    c.eax = R32(0x921F04u);  // 0062E364 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0062E36B jz 0x0062E372
        c.edi = c.eax + 0x4u;  // 0062E36D lea edi, [eax+0x04]
        goto loc_0062E374;  // 0062E370 jmp 0x0062E374
    }
    c.edi = 0u;  // 0062E372 xor edi, edi
loc_0062E374:
    Push(c, 0x81106Cu);  // 0062E374 push 0x81106C
    c.ecx = c.esp + 0x98u;  // 0062E379 lea ecx, [esp+0x98]
    CallAt(c, 0x0011EB50, 0x0062E385);  // 0062E380 call 0x0011EB50
    c.esi = c.eax;  // 0062E385 mov esi, eax
    Push(c, 0x811054u);  // 0062E387 push 0x811054
    c.ecx = c.esp + 0x48u;  // 0062E38C lea ecx, [esp+0x48]
    W8(c.esp + 0xD8u, uint8_t(0x7u));  // 0062E390 mov byte ptr [esp+0xD8], 0x07
    CallAt(c, 0x0011EB50, 0x0062E39D);  // 0062E398 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0062E39D movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x18u;  // 0062E3A5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0062E3A9 push edx
    c.ecx = c.esp + 0x90u;  // 0062E3AA lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 0062E3B1 push ecx
    Push(c, c.esi);  // 0062E3B2 push esi
    c.edx = c.esp + 0x1Cu;  // 0062E3B3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0062E3B7 push edx
    c.edx = R32(c.edi);  // 0062E3B8 mov edx, [edi]
    c.ecx = c.esp + 0x24u;  // 0062E3BA lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0062E3BE push ecx
    Push(c, c.eax);  // 0062E3BF push eax
    Push(c, c.ecx);  // 0062E3C0 push ecx
    c.eax = c.esp;  // 0062E3C1 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0062E3C3 mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 0062E3C7 push 0x14C5A0
    Push(c, 0x0u);  // 0062E3CC push 0x00
    Push(c, 0x0u);  // 0062E3CE push 0x00
    Push(c, 0x0u);  // 0062E3D0 push 0x00
    Push(c, 0x0u);  // 0062E3D2 push 0x00
    W8(c.esp + 0x104u, uint8_t(0x8u));  // 0062E3D4 mov byte ptr [esp+0x104], 0x08
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0062E3DC movss [esp+0xBC], xmm0
    W32(c.esp + 0x40u, c.ebp);  // 0062E3E5 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, 0x1u);  // 0062E3E9 mov dword ptr [esp+0x44], 0x01
    W32(c.eax, c.edx);  // 0062E3F1 mov [eax], edx
    CallAt(c, 0x00660320, 0x0062E3F8);  // 0062E3F3 call 0x00660320
    c.esp = c.esp + 0x30u;  // 0062E3F8 add esp, 0x30
    c.ecx = c.esp + 0x44u;  // 0062E3FB lea ecx, [esp+0x44]
    W8(c.esp + 0xD4u, uint8_t(0x7u));  // 0062E3FF mov byte ptr [esp+0xD4], 0x07
    CallAt(c, 0x0011D640, 0x0062E40C);  // 0062E407 call 0x0011D640
    c.ecx = c.esp + 0x94u;  // 0062E40C lea ecx, [esp+0x94]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 0062E413 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x0062E41F);  // 0062E41A call 0x0011D640
    goto loc_0062ECD9;  // 0062E41F jmp 0x0062ECD9
loc_0062E424:
    if (c.ecx != 0x2u) goto loc_0062E6FC;  // 0062E427 jnz 0x0062E6FC
    if (c.esi == c.ecx) goto loc_0062E6FC;  // 0062E42F jz 0x0062E6FC
    c.esi = c.eax + 0x4u;  // 0062E435 lea esi, [eax+0x04]
    c.eax = c.esp + 0xBCu;  // 0062E438 lea eax, [esp+0xBC]
    Push(c, 0x81106Cu);  // 0062E43F push 0x81106C
    Push(c, c.eax);  // 0062E444 push eax
    CallAt(c, 0x0011D890, 0x0062E44A);  // 0062E445 call 0x0011D890
    c.eax = R32(c.eax);  // 0062E44A mov eax, [eax]
    c.esi = R32(c.esi);  // 0062E44C mov esi, [esi]
    Push(c, c.eax);  // 0062E44E push eax
    Push(c, c.esi);  // 0062E44F push esi
    CallAt(c, R32(0x9221A4u), 0x0062E456);  // 0062E450 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0062E456 add esp, 0x10
    Push(c, 0x83208Cu);  // 0062E459 push 0x83208C
    c.ecx = c.esp + 0x30u;  // 0062E45E lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0062E467);  // 0062E462 call 0x0011EB50
    c.ecx = c.esp + 0x2Cu;  // 0062E467 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0062E46B push ecx
    c.edx = c.esp + 0x20u;  // 0062E46C lea edx, [esp+0x20]
    Push(c, c.edx);  // 0062E470 push edx
    W8(c.esp + 0xDCu, uint8_t(0x9u));  // 0062E471 mov byte ptr [esp+0xDC], 0x09
    CallAt(c, R32(0x9223D0u), 0x0062E47F);  // 0062E479 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0062E47F add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0062E482 lea ecx, [esp+0x2C]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 0062E486 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x0062E492);  // 0062E48D call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 0062E492 mov ecx, [esp+0x24]
    c.eax = 0u;  // 0062E496 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0062E49A setnle al
    if (c.eax == c.edi) goto loc_0062E582;  // 0062E49F jz 0x0062E582
    c.esi = 0x1u;  // 0062E4A5 mov esi, 0x01
    c.ebx = c.ebx;  // 0062E4AA lea ebx, [ebx]
loc_0062E4B0:
    c.xmm[0] = X86Xmm{};  // 0062E4B0 xorps xmm0, xmm0
    c.ebp = c.esi - 0x1u;  // 0062E4B3 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.ecx;
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 0062E4B8 movss [esp+0xA4], xmm0
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 0062E4C1 movss [esp+0xA8], xmm0
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 0062E4CA movss [esp+0xAC], xmm0
    if (ua < ub) {  // 0062E4D3 jnb 0x0062E4DD
        c.eax = R32(c.esp + 0x1Cu);  // 0062E4D5 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0062E4D9 add eax, edi
        goto loc_0062E4F2;  // 0062E4DB jmp 0x0062E4F2
    }
    c.ecx = c.esi + 0x3u;  // 0062E4DD lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0062E4E0 push ecx
    Push(c, c.esi);  // 0062E4E1 push esi
    c.ecx = c.esp + 0x24u;  // 0062E4E2 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0062E4EB);  // 0062E4E6 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 0062E4EB mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0062E4EF lea eax, [edi+edx*1]
loc_0062E4F2:
    c.eax = R32(c.eax);  // 0062E4F2 mov eax, [eax]
    Push(c, c.eax);  // 0062E4F4 push eax
    CallAt(c, R32(0x922B90u), 0x0062E4FB);  // 0062E4F5 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0062E4FB add eax, 0x32
    W32(c.esp + 0x14u, c.eax);  // 0062E4FE mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x28u);  // 0062E502 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0062E506 add esp, 0x04
    if (c.ebp < c.eax) {  // 0062E50B jnb 0x0062E516
        c.ecx = R32(c.esp + 0x1Cu);  // 0062E50D mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 0062E511 lea eax, [edi+ecx*1]
        goto loc_0062E52A;  // 0062E514 jmp 0x0062E52A
    }
    c.edx = c.esi + 0x3u;  // 0062E516 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0062E519 push edx
    Push(c, c.esi);  // 0062E51A push esi
    c.ecx = c.esp + 0x24u;  // 0062E51B lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0062E524);  // 0062E51F call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 0062E524 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 0062E528 add eax, edi
loc_0062E52A:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0062E52A fild [esp+0x10]
    c.eax = R32(c.eax);  // 0062E52E mov eax, [eax]
    c.ecx = c.esp + 0xA4u;  // 0062E530 lea ecx, [esp+0xA4]
    Push(c, c.ecx);  // 0062E537 push ecx
    FstpF(c, c.esp + 0x14u);  // 0062E538 fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 0062E53C mov edx, [esp+0x14]
    Push(c, c.edx);  // 0062E540 push edx
    Push(c, c.eax);  // 0062E541 push eax
    CallAt(c, R32(0x922558u), 0x0062E548);  // 0062E542 call [0x00922558]
    Push(c, 0x40000000u);  // 0062E548 push 0x40000000
    Push(c, 0x3F000000u);  // 0062E54D push 0x3F000000
    CallAt(c, R32(0x922238u), 0x0062E558);  // 0062E552 call [0x00922238]
    FstpF(c, c.esp + 0x10u);  // 0062E558 fstp [esp+0x10]
    c.esp = c.esp + 0x10u;  // 0062E55C add esp, 0x10
    CallAt(c, 0x0011E4F0, 0x0062E564);  // 0062E55F call 0x0011E4F0
    c.ecx = R32(c.esp + 0x28u);  // 0062E564 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0062E568 add esp, 0x04
    c.esi = c.esi + 1u;  // 0062E56B inc esi
    c.edx = 0u;  // 0062E56C xor edx, edx
    c.eax = c.esi - 0x1u;  // 0062E56E lea eax, [esi-0x01]
    c.edi = c.edi + c.ebx;  // 0062E571 add edi, ebx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0062E575 setl dl
    c.eax = c.edx;  // 0062E578 mov eax, edx
    if (c.eax != 0) goto loc_0062E4B0;  // 0062E57C jnz 0x0062E4B0
loc_0062E582:
    c.eax = R32(0x921F04u);  // 0062E582 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0062E589 jz 0x0062E590
        c.edi = c.eax + 0x4u;  // 0062E58B lea edi, [eax+0x04]
        goto loc_0062E592;  // 0062E58E jmp 0x0062E592
    }
    c.edi = 0u;  // 0062E590 xor edi, edi
loc_0062E592:
    Push(c, 0x811048u);  // 0062E592 push 0x811048
    c.ecx = c.esp + 0x58u;  // 0062E597 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x0062E5A0);  // 0062E59B call 0x0011EB50
    c.esi = c.eax;  // 0062E5A0 mov esi, eax
    Push(c, 0x81103Cu);  // 0062E5A2 push 0x81103C
    c.ecx = c.esp + 0x88u;  // 0062E5A7 lea ecx, [esp+0x88]
    W8(c.esp + 0xD8u, uint8_t(0xAu));  // 0062E5AE mov byte ptr [esp+0xD8], 0x0A
    CallAt(c, 0x0011EB50, 0x0062E5BB);  // 0062E5B6 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0062E5BB movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x18u;  // 0062E5C3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0062E5C7 push ecx
    c.edx = c.esp + 0x50u;  // 0062E5C8 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0062E5CC push edx
    Push(c, c.esi);  // 0062E5CD push esi
    c.ecx = c.esp + 0x1Cu;  // 0062E5CE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0062E5D2 push ecx
    c.edx = c.esp + 0x24u;  // 0062E5D3 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0062E5D7 push edx
    Push(c, c.eax);  // 0062E5D8 push eax
    Push(c, c.ecx);  // 0062E5D9 push ecx
    c.ecx = R32(c.edi);  // 0062E5DA mov ecx, [edi]
    c.eax = c.esp;  // 0062E5DC mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0062E5DE mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 0062E5E2 push 0x14C5A0
    Push(c, 0x0u);  // 0062E5E7 push 0x00
    Push(c, 0x0u);  // 0062E5E9 push 0x00
    Push(c, 0x0u);  // 0062E5EB push 0x00
    c.ebp = 0x3u;  // 0062E5ED mov ebp, 0x03
    Push(c, 0x0u);  // 0062E5F2 push 0x00
    W8(c.esp + 0x104u, uint8_t(0xBu));  // 0062E5F4 mov byte ptr [esp+0x104], 0x0B
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0062E5FC movss [esp+0x7C], xmm0
    W32(c.esp + 0x40u, c.ebp);  // 0062E602 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, 0x1u);  // 0062E606 mov dword ptr [esp+0x44], 0x01
    W32(c.eax, c.ecx);  // 0062E60E mov [eax], ecx
    CallAt(c, 0x00660320, 0x0062E615);  // 0062E610 call 0x00660320
    c.esp = c.esp + 0x30u;  // 0062E615 add esp, 0x30
    c.ecx = c.esp + 0x84u;  // 0062E618 lea ecx, [esp+0x84]
    W8(c.esp + 0xD4u, uint8_t(0xAu));  // 0062E61F mov byte ptr [esp+0xD4], 0x0A
    CallAt(c, 0x0011D640, 0x0062E62C);  // 0062E627 call 0x0011D640
    c.ecx = c.esp + 0x54u;  // 0062E62C lea ecx, [esp+0x54]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 0062E630 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x0062E63C);  // 0062E637 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0062E63C mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0062E643 jz 0x0062E64A
        c.edi = c.eax + 0x4u;  // 0062E645 lea edi, [eax+0x04]
        goto loc_0062E64C;  // 0062E648 jmp 0x0062E64C
    }
    c.edi = 0u;  // 0062E64A xor edi, edi
loc_0062E64C:
    Push(c, 0x811048u);  // 0062E64C push 0x811048
    c.ecx = c.esp + 0x8Cu;  // 0062E651 lea ecx, [esp+0x8C]
    CallAt(c, 0x0011EB50, 0x0062E65D);  // 0062E658 call 0x0011EB50
    c.esi = c.eax;  // 0062E65D mov esi, eax
    Push(c, 0x811030u);  // 0062E65F push 0x811030
    c.ecx = c.esp + 0x60u;  // 0062E664 lea ecx, [esp+0x60]
    W8(c.esp + 0xD8u, uint8_t(0xCu));  // 0062E668 mov byte ptr [esp+0xD8], 0x0C
    CallAt(c, 0x0011EB50, 0x0062E675);  // 0062E670 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0062E675 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x18u;  // 0062E67D lea edx, [esp+0x18]
    Push(c, c.edx);  // 0062E681 push edx
    c.ecx = c.esp + 0x94u;  // 0062E682 lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 0062E689 push ecx
    Push(c, c.esi);  // 0062E68A push esi
    c.edx = c.esp + 0x1Cu;  // 0062E68B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0062E68F push edx
    c.edx = R32(c.edi);  // 0062E690 mov edx, [edi]
    c.ecx = c.esp + 0x24u;  // 0062E692 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0062E696 push ecx
    Push(c, c.eax);  // 0062E697 push eax
    Push(c, c.ecx);  // 0062E698 push ecx
    c.eax = c.esp;  // 0062E699 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0062E69B mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 0062E69F push 0x14C5A0
    Push(c, 0x0u);  // 0062E6A4 push 0x00
    Push(c, 0x0u);  // 0062E6A6 push 0x00
    Push(c, 0x0u);  // 0062E6A8 push 0x00
    Push(c, 0x0u);  // 0062E6AA push 0x00
    W8(c.esp + 0x104u, uint8_t(0xDu));  // 0062E6AC mov byte ptr [esp+0x104], 0x0D
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 0062E6B4 movss [esp+0xC0], xmm0
    W32(c.esp + 0x40u, c.ebp);  // 0062E6BD mov [esp+0x40], ebp
    W32(c.esp + 0x44u, 0x1u);  // 0062E6C1 mov dword ptr [esp+0x44], 0x01
    W32(c.eax, c.edx);  // 0062E6C9 mov [eax], edx
    CallAt(c, 0x00660320, 0x0062E6D0);  // 0062E6CB call 0x00660320
    c.esp = c.esp + 0x30u;  // 0062E6D0 add esp, 0x30
    c.ecx = c.esp + 0x5Cu;  // 0062E6D3 lea ecx, [esp+0x5C]
    W8(c.esp + 0xD4u, uint8_t(0xCu));  // 0062E6D7 mov byte ptr [esp+0xD4], 0x0C
    CallAt(c, 0x0011D640, 0x0062E6E4);  // 0062E6DF call 0x0011D640
    c.ecx = c.esp + 0x88u;  // 0062E6E4 lea ecx, [esp+0x88]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 0062E6EB mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x0062E6F7);  // 0062E6F2 call 0x0011D640
    goto loc_0062ECD9;  // 0062E6F7 jmp 0x0062ECD9
loc_0062E6FC:
    if (c.ecx != 0x3u) goto loc_0062E9C2;  // 0062E6FF jnz 0x0062E9C2
    if (c.esi == c.ecx) goto loc_0062E9C2;  // 0062E707 jz 0x0062E9C2
    c.esi = c.eax + 0x4u;  // 0062E70D lea esi, [eax+0x04]
    c.eax = c.esp + 0xC8u;  // 0062E710 lea eax, [esp+0xC8]
    Push(c, 0x811048u);  // 0062E717 push 0x811048
    Push(c, c.eax);  // 0062E71C push eax
    CallAt(c, 0x0011D890, 0x0062E722);  // 0062E71D call 0x0011D890
    c.eax = R32(c.eax);  // 0062E722 mov eax, [eax]
    c.esi = R32(c.esi);  // 0062E724 mov esi, [esi]
    Push(c, c.eax);  // 0062E726 push eax
    Push(c, c.esi);  // 0062E727 push esi
    CallAt(c, R32(0x9221A4u), 0x0062E72E);  // 0062E728 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0062E72E add esp, 0x10
    Push(c, 0x83208Cu);  // 0062E731 push 0x83208C
    c.ecx = c.esp + 0x38u;  // 0062E736 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0062E73F);  // 0062E73A call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 0062E73F lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0062E743 push ecx
    c.edx = c.esp + 0x20u;  // 0062E744 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0062E748 push edx
    W8(c.esp + 0xDCu, uint8_t(0xEu));  // 0062E749 mov byte ptr [esp+0xDC], 0x0E
    CallAt(c, R32(0x9223D0u), 0x0062E757);  // 0062E751 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0062E757 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 0062E75A lea ecx, [esp+0x34]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 0062E75E mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x0062E76A);  // 0062E765 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 0062E76A mov ecx, [esp+0x24]
    c.eax = 0u;  // 0062E76E xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0062E772 setnle al
    if (c.eax == c.edi) goto loc_0062E854;  // 0062E777 jz 0x0062E854
    c.esi = 0x1u;  // 0062E77D mov esi, 0x01
loc_0062E782:
    c.xmm[0] = X86Xmm{};  // 0062E782 xorps xmm0, xmm0
    c.ebp = c.esi - 0x1u;  // 0062E785 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.ecx;
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 0062E78A movss [esp+0xB0], xmm0
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 0062E793 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 0062E79C movss [esp+0xB8], xmm0
    if (ua < ub) {  // 0062E7A5 jnb 0x0062E7AF
        c.eax = R32(c.esp + 0x1Cu);  // 0062E7A7 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0062E7AB add eax, edi
        goto loc_0062E7C4;  // 0062E7AD jmp 0x0062E7C4
    }
    c.ecx = c.esi + 0x3u;  // 0062E7AF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0062E7B2 push ecx
    Push(c, c.esi);  // 0062E7B3 push esi
    c.ecx = c.esp + 0x24u;  // 0062E7B4 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0062E7BD);  // 0062E7B8 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 0062E7BD mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0062E7C1 lea eax, [edi+edx*1]
loc_0062E7C4:
    c.eax = R32(c.eax);  // 0062E7C4 mov eax, [eax]
    Push(c, c.eax);  // 0062E7C6 push eax
    CallAt(c, R32(0x922B90u), 0x0062E7CD);  // 0062E7C7 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0062E7CD add eax, 0x32
    W32(c.esp + 0x14u, c.eax);  // 0062E7D0 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x28u);  // 0062E7D4 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0062E7D8 add esp, 0x04
    if (c.ebp < c.eax) {  // 0062E7DD jnb 0x0062E7E8
        c.ecx = R32(c.esp + 0x1Cu);  // 0062E7DF mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 0062E7E3 lea eax, [edi+ecx*1]
        goto loc_0062E7FC;  // 0062E7E6 jmp 0x0062E7FC
    }
    c.edx = c.esi + 0x3u;  // 0062E7E8 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0062E7EB push edx
    Push(c, c.esi);  // 0062E7EC push esi
    c.ecx = c.esp + 0x24u;  // 0062E7ED lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0062E7F6);  // 0062E7F1 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 0062E7F6 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 0062E7FA add eax, edi
loc_0062E7FC:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0062E7FC fild [esp+0x10]
    c.eax = R32(c.eax);  // 0062E800 mov eax, [eax]
    c.ecx = c.esp + 0xB0u;  // 0062E802 lea ecx, [esp+0xB0]
    Push(c, c.ecx);  // 0062E809 push ecx
    FstpF(c, c.esp + 0x14u);  // 0062E80A fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 0062E80E mov edx, [esp+0x14]
    Push(c, c.edx);  // 0062E812 push edx
    Push(c, c.eax);  // 0062E813 push eax
    CallAt(c, R32(0x922558u), 0x0062E81A);  // 0062E814 call [0x00922558]
    Push(c, 0x40000000u);  // 0062E81A push 0x40000000
    Push(c, 0x3F000000u);  // 0062E81F push 0x3F000000
    CallAt(c, R32(0x922238u), 0x0062E82A);  // 0062E824 call [0x00922238]
    FstpF(c, c.esp + 0x10u);  // 0062E82A fstp [esp+0x10]
    c.esp = c.esp + 0x10u;  // 0062E82E add esp, 0x10
    CallAt(c, 0x0011E4F0, 0x0062E836);  // 0062E831 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x28u);  // 0062E836 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0062E83A add esp, 0x04
    c.esi = c.esi + 1u;  // 0062E83D inc esi
    c.edx = 0u;  // 0062E83E xor edx, edx
    c.eax = c.esi - 0x1u;  // 0062E840 lea eax, [esi-0x01]
    c.edi = c.edi + c.ebx;  // 0062E843 add edi, ebx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0062E847 setl dl
    c.eax = c.edx;  // 0062E84A mov eax, edx
    if (c.eax != 0) goto loc_0062E782;  // 0062E84E jnz 0x0062E782
loc_0062E854:
    c.eax = R32(0x921F04u);  // 0062E854 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0062E85B jz 0x0062E862
        c.edi = c.eax + 0x4u;  // 0062E85D lea edi, [eax+0x04]
        goto loc_0062E864;  // 0062E860 jmp 0x0062E864
    }
    c.edi = 0u;  // 0062E862 xor edi, edi
loc_0062E864:
    Push(c, 0x811024u);  // 0062E864 push 0x811024
    c.ecx = c.esp + 0x70u;  // 0062E869 lea ecx, [esp+0x70]
    CallAt(c, 0x0011EB50, 0x0062E872);  // 0062E86D call 0x0011EB50
    c.esi = c.eax;  // 0062E872 mov esi, eax
    Push(c, 0x811014u);  // 0062E874 push 0x811014
    c.ecx = c.esp + 0x3Cu;  // 0062E879 lea ecx, [esp+0x3C]
    W8(c.esp + 0xD8u, uint8_t(0xFu));  // 0062E87D mov byte ptr [esp+0xD8], 0x0F
    CallAt(c, 0x0011EB50, 0x0062E88A);  // 0062E885 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0062E88A movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x18u;  // 0062E892 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0062E896 push ecx
    c.edx = c.esp + 0x68u;  // 0062E897 lea edx, [esp+0x68]
    Push(c, c.edx);  // 0062E89B push edx
    Push(c, c.esi);  // 0062E89C push esi
    c.ecx = c.esp + 0x1Cu;  // 0062E89D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0062E8A1 push ecx
    c.edx = c.esp + 0x24u;  // 0062E8A2 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0062E8A6 push edx
    Push(c, c.eax);  // 0062E8A7 push eax
    Push(c, c.ecx);  // 0062E8A8 push ecx
    c.ecx = R32(c.edi);  // 0062E8A9 mov ecx, [edi]
    c.eax = c.esp;  // 0062E8AB mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0062E8AD mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 0062E8B1 push 0x14C5A0
    Push(c, 0x0u);  // 0062E8B6 push 0x00
    Push(c, 0x0u);  // 0062E8B8 push 0x00
    Push(c, 0x0u);  // 0062E8BA push 0x00
    c.ebp = 0x2u;  // 0062E8BC mov ebp, 0x02
    Push(c, 0x0u);  // 0062E8C1 push 0x00
    W8(c.esp + 0x104u, uint8_t(0x10u));  // 0062E8C3 mov byte ptr [esp+0x104], 0x10
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0062E8CB movss [esp+0x94], xmm0
    W32(c.esp + 0x40u, 0x3u);  // 0062E8D4 mov dword ptr [esp+0x40], 0x03
    W32(c.esp + 0x44u, c.ebp);  // 0062E8DC mov [esp+0x44], ebp
    W32(c.eax, c.ecx);  // 0062E8E0 mov [eax], ecx
    CallAt(c, 0x00660320, 0x0062E8E7);  // 0062E8E2 call 0x00660320
    c.esp = c.esp + 0x30u;  // 0062E8E7 add esp, 0x30
    c.ecx = c.esp + 0x38u;  // 0062E8EA lea ecx, [esp+0x38]
    W8(c.esp + 0xD4u, uint8_t(0xFu));  // 0062E8EE mov byte ptr [esp+0xD4], 0x0F
    CallAt(c, 0x0011D640, 0x0062E8FB);  // 0062E8F6 call 0x0011D640
    c.ecx = c.esp + 0x6Cu;  // 0062E8FB lea ecx, [esp+0x6C]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 0062E8FF mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x0062E90B);  // 0062E906 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0062E90B mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0062E912 jz 0x0062E919
        c.edi = c.eax + 0x4u;  // 0062E914 lea edi, [eax+0x04]
        goto loc_0062E91B;  // 0062E917 jmp 0x0062E91B
    }
    c.edi = 0u;  // 0062E919 xor edi, edi
loc_0062E91B:
    Push(c, 0x811024u);  // 0062E91B push 0x811024
    c.ecx = c.esp + 0x40u;  // 0062E920 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x0062E929);  // 0062E924 call 0x0011EB50
    c.esi = c.eax;  // 0062E929 mov esi, eax
    Push(c, 0x811004u);  // 0062E92B push 0x811004
    c.ecx = c.esp + 0x78u;  // 0062E930 lea ecx, [esp+0x78]
    W8(c.esp + 0xD8u, uint8_t(0x11u));  // 0062E934 mov byte ptr [esp+0xD8], 0x11
    CallAt(c, 0x0011EB50, 0x0062E941);  // 0062E93C call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0062E941 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x18u;  // 0062E949 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0062E94D push edx
    c.ecx = c.esp + 0x7Cu;  // 0062E94E lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0062E952 push ecx
    Push(c, c.esi);  // 0062E953 push esi
    c.edx = c.esp + 0x1Cu;  // 0062E954 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0062E958 push edx
    c.edx = R32(c.edi);  // 0062E959 mov edx, [edi]
    c.ecx = c.esp + 0x24u;  // 0062E95B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0062E95F push ecx
    Push(c, c.eax);  // 0062E960 push eax
    Push(c, c.ecx);  // 0062E961 push ecx
    c.eax = c.esp;  // 0062E962 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0062E964 mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 0062E968 push 0x14C5A0
    Push(c, 0x0u);  // 0062E96D push 0x00
    Push(c, 0x0u);  // 0062E96F push 0x00
    Push(c, 0x0u);  // 0062E971 push 0x00
    Push(c, 0x0u);  // 0062E973 push 0x00
    W8(c.esp + 0x104u, uint8_t(0x12u));  // 0062E975 mov byte ptr [esp+0x104], 0x12
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 0062E97D movss [esp+0xA8], xmm0
    W32(c.esp + 0x40u, 0x3u);  // 0062E986 mov dword ptr [esp+0x40], 0x03
    W32(c.esp + 0x44u, c.ebp);  // 0062E98E mov [esp+0x44], ebp
    W32(c.eax, c.edx);  // 0062E992 mov [eax], edx
    CallAt(c, 0x00660320, 0x0062E999);  // 0062E994 call 0x00660320
    c.esp = c.esp + 0x30u;  // 0062E999 add esp, 0x30
    c.ecx = c.esp + 0x74u;  // 0062E99C lea ecx, [esp+0x74]
    W8(c.esp + 0xD4u, uint8_t(0x11u));  // 0062E9A0 mov byte ptr [esp+0xD4], 0x11
    CallAt(c, 0x0011D640, 0x0062E9AD);  // 0062E9A8 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 0062E9AD lea ecx, [esp+0x3C]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 0062E9B1 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x0062E9BD);  // 0062E9B8 call 0x0011D640
    goto loc_0062ECD9;  // 0062E9BD jmp 0x0062ECD9
loc_0062E9C2:
    if (c.ecx != c.ebx) goto loc_0062ECDE;  // 0062E9C4 jnz 0x0062ECDE
    if (c.esi == c.ebx) goto loc_0062ECDE;  // 0062E9CC jz 0x0062ECDE
    c.esi = c.eax + 0x4u;  // 0062E9D2 lea esi, [eax+0x04]
    c.eax = c.esp + 0xC4u;  // 0062E9D5 lea eax, [esp+0xC4]
    Push(c, 0x811024u);  // 0062E9DC push 0x811024
    Push(c, c.eax);  // 0062E9E1 push eax
    CallAt(c, 0x0011D890, 0x0062E9E7);  // 0062E9E2 call 0x0011D890
    c.eax = R32(c.eax);  // 0062E9E7 mov eax, [eax]
    c.esi = R32(c.esi);  // 0062E9E9 mov esi, [esi]
    Push(c, c.eax);  // 0062E9EB push eax
    Push(c, c.esi);  // 0062E9EC push esi
    CallAt(c, R32(0x9221A4u), 0x0062E9F3);  // 0062E9ED call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0062E9F3 add esp, 0x10
    Push(c, 0x83208Cu);  // 0062E9F6 push 0x83208C
    c.ecx = c.esp + 0x34u;  // 0062E9FB lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0062EA04);  // 0062E9FF call 0x0011EB50
    c.ecx = c.esp + 0x30u;  // 0062EA04 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0062EA08 push ecx
    c.edx = c.esp + 0x20u;  // 0062EA09 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0062EA0D push edx
    W8(c.esp + 0xDCu, uint8_t(0x13u));  // 0062EA0E mov byte ptr [esp+0xDC], 0x13
    CallAt(c, R32(0x9223D0u), 0x0062EA1C);  // 0062EA16 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0062EA1C add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 0062EA1F lea ecx, [esp+0x30]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 0062EA23 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x0062EA2F);  // 0062EA2A call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 0062EA2F mov ecx, [esp+0x24]
    c.eax = 0u;  // 0062EA33 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0062EA37 setnle al
    if (c.eax == c.edi) goto loc_0062EB19;  // 0062EA3C jz 0x0062EB19
    c.esi = 0x1u;  // 0062EA42 mov esi, 0x01
loc_0062EA47:
    c.xmm[0] = X86Xmm{};  // 0062EA47 xorps xmm0, xmm0
    c.ebp = c.esi - 0x1u;  // 0062EA4A lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.ecx;
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0062EA4F movss [esp+0x98], xmm0
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 0062EA58 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 0062EA61 movss [esp+0xA0], xmm0
    if (ua < ub) {  // 0062EA6A jnb 0x0062EA74
        c.eax = R32(c.esp + 0x1Cu);  // 0062EA6C mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0062EA70 add eax, edi
        goto loc_0062EA89;  // 0062EA72 jmp 0x0062EA89
    }
    c.ecx = c.esi + 0x3u;  // 0062EA74 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0062EA77 push ecx
    Push(c, c.esi);  // 0062EA78 push esi
    c.ecx = c.esp + 0x24u;  // 0062EA79 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0062EA82);  // 0062EA7D call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 0062EA82 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0062EA86 lea eax, [edi+edx*1]
loc_0062EA89:
    c.eax = R32(c.eax);  // 0062EA89 mov eax, [eax]
    Push(c, c.eax);  // 0062EA8B push eax
    CallAt(c, R32(0x922B90u), 0x0062EA92);  // 0062EA8C call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0062EA92 add eax, 0x32
    W32(c.esp + 0x14u, c.eax);  // 0062EA95 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x28u);  // 0062EA99 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0062EA9D add esp, 0x04
    if (c.ebp < c.eax) {  // 0062EAA2 jnb 0x0062EAAD
        c.ecx = R32(c.esp + 0x1Cu);  // 0062EAA4 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 0062EAA8 lea eax, [edi+ecx*1]
        goto loc_0062EAC1;  // 0062EAAB jmp 0x0062EAC1
    }
    c.edx = c.esi + 0x3u;  // 0062EAAD lea edx, [esi+0x03]
    Push(c, c.edx);  // 0062EAB0 push edx
    Push(c, c.esi);  // 0062EAB1 push esi
    c.ecx = c.esp + 0x24u;  // 0062EAB2 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0062EABB);  // 0062EAB6 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 0062EABB mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 0062EABF add eax, edi
loc_0062EAC1:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0062EAC1 fild [esp+0x10]
    c.eax = R32(c.eax);  // 0062EAC5 mov eax, [eax]
    c.ecx = c.esp + 0x98u;  // 0062EAC7 lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 0062EACE push ecx
    FstpF(c, c.esp + 0x14u);  // 0062EACF fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 0062EAD3 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0062EAD7 push edx
    Push(c, c.eax);  // 0062EAD8 push eax
    CallAt(c, R32(0x922558u), 0x0062EADF);  // 0062EAD9 call [0x00922558]
    Push(c, 0x40000000u);  // 0062EADF push 0x40000000
    Push(c, 0x3F000000u);  // 0062EAE4 push 0x3F000000
    CallAt(c, R32(0x922238u), 0x0062EAEF);  // 0062EAE9 call [0x00922238]
    FstpF(c, c.esp + 0x10u);  // 0062EAEF fstp [esp+0x10]
    c.esp = c.esp + 0x10u;  // 0062EAF3 add esp, 0x10
    CallAt(c, 0x0011E4F0, 0x0062EAFB);  // 0062EAF6 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x28u);  // 0062EAFB mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0062EAFF add esp, 0x04
    c.esi = c.esi + 1u;  // 0062EB02 inc esi
    c.edx = 0u;  // 0062EB03 xor edx, edx
    c.eax = c.esi - 0x1u;  // 0062EB05 lea eax, [esi-0x01]
    c.edi = c.edi + c.ebx;  // 0062EB08 add edi, ebx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0062EB0C setl dl
    c.eax = c.edx;  // 0062EB0F mov eax, edx
    if (c.eax != 0) goto loc_0062EA47;  // 0062EB13 jnz 0x0062EA47
loc_0062EB19:
    c.eax = R32(0x921F04u);  // 0062EB19 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0062EB20 jz 0x0062EB27
        c.edi = c.eax + 0x4u;  // 0062EB22 lea edi, [eax+0x04]
        goto loc_0062EB29;  // 0062EB25 jmp 0x0062EB29
    }
    c.edi = 0u;  // 0062EB27 xor edi, edi
loc_0062EB29:
    Push(c, 0x810FF8u);  // 0062EB29 push 0x810FF8
    c.ecx = c.esp + 0x54u;  // 0062EB2E lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x0062EB37);  // 0062EB32 call 0x0011EB50
    c.esi = c.eax;  // 0062EB37 mov esi, eax
    Push(c, 0x811060u);  // 0062EB39 push 0x811060
    c.ecx = c.esp + 0x4Cu;  // 0062EB3E lea ecx, [esp+0x4C]
    W8(c.esp + 0xD8u, uint8_t(0x14u));  // 0062EB42 mov byte ptr [esp+0xD8], 0x14
    CallAt(c, 0x0011EB50, 0x0062EB4F);  // 0062EB4A call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0062EB4F movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x18u;  // 0062EB57 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0062EB5B push ecx
    c.edx = c.esp + 0x44u;  // 0062EB5C lea edx, [esp+0x44]
    Push(c, c.edx);  // 0062EB60 push edx
    Push(c, c.esi);  // 0062EB61 push esi
    c.ecx = c.esp + 0x1Cu;  // 0062EB62 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0062EB66 push ecx
    c.edx = c.esp + 0x24u;  // 0062EB67 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0062EB6B push edx
    Push(c, c.eax);  // 0062EB6C push eax
    Push(c, c.ecx);  // 0062EB6D push ecx
    c.ecx = R32(c.edi);  // 0062EB6E mov ecx, [edi]
    c.eax = c.esp;  // 0062EB70 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0062EB72 mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 0062EB76 push 0x14C5A0
    Push(c, 0x0u);  // 0062EB7B push 0x00
    Push(c, 0x0u);  // 0062EB7D push 0x00
    Push(c, 0x0u);  // 0062EB7F push 0x00
    c.ebp = 0x3u;  // 0062EB81 mov ebp, 0x03
    Push(c, 0x0u);  // 0062EB86 push 0x00
    W8(c.esp + 0x104u, uint8_t(0x15u));  // 0062EB88 mov byte ptr [esp+0x104], 0x15
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0062EB90 movss [esp+0x70], xmm0
    W32(c.esp + 0x40u, c.ebp);  // 0062EB96 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, 0x2u);  // 0062EB9A mov dword ptr [esp+0x44], 0x02
    W32(c.eax, c.ecx);  // 0062EBA2 mov [eax], ecx
    CallAt(c, 0x00660320, 0x0062EBA9);  // 0062EBA4 call 0x00660320
    c.esp = c.esp + 0x30u;  // 0062EBA9 add esp, 0x30
    c.ecx = c.esp + 0x48u;  // 0062EBAC lea ecx, [esp+0x48]
    W8(c.esp + 0xD4u, uint8_t(0x14u));  // 0062EBB0 mov byte ptr [esp+0xD4], 0x14
    CallAt(c, 0x0011D640, 0x0062EBBD);  // 0062EBB8 call 0x0011D640
    c.ecx = c.esp + 0x50u;  // 0062EBBD lea ecx, [esp+0x50]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 0062EBC1 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x0062EBCD);  // 0062EBC8 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0062EBCD mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0062EBD4 jz 0x0062EBDB
        c.edi = c.eax + 0x4u;  // 0062EBD6 lea edi, [eax+0x04]
        goto loc_0062EBDD;  // 0062EBD9 jmp 0x0062EBDD
    }
    c.edi = 0u;  // 0062EBDB xor edi, edi
loc_0062EBDD:
    Push(c, 0x810FF8u);  // 0062EBDD push 0x810FF8
    c.ecx = c.esp + 0x6Cu;  // 0062EBE2 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x0062EBEB);  // 0062EBE6 call 0x0011EB50
    c.esi = c.eax;  // 0062EBEB mov esi, eax
    Push(c, 0x811054u);  // 0062EBED push 0x811054
    c.ecx = c.esp + 0x64u;  // 0062EBF2 lea ecx, [esp+0x64]
    W8(c.esp + 0xD8u, uint8_t(0x16u));  // 0062EBF6 mov byte ptr [esp+0xD8], 0x16
    CallAt(c, 0x0011EB50, 0x0062EC03);  // 0062EBFE call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBA8u));  // 0062EC03 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x18u;  // 0062EC0B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0062EC0F push edx
    c.ecx = c.esp + 0x5Cu;  // 0062EC10 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0062EC14 push ecx
    Push(c, c.esi);  // 0062EC15 push esi
    c.edx = c.esp + 0x1Cu;  // 0062EC16 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0062EC1A push edx
    c.edx = R32(c.edi);  // 0062EC1B mov edx, [edi]
    c.ecx = c.esp + 0x24u;  // 0062EC1D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0062EC21 push ecx
    Push(c, c.eax);  // 0062EC22 push eax
    Push(c, c.ecx);  // 0062EC23 push ecx
    c.eax = c.esp;  // 0062EC24 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0062EC26 mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 0062EC2A push 0x14C5A0
    Push(c, 0x0u);  // 0062EC2F push 0x00
    Push(c, 0x0u);  // 0062EC31 push 0x00
    Push(c, 0x0u);  // 0062EC33 push 0x00
    Push(c, 0x0u);  // 0062EC35 push 0x00
    W8(c.esp + 0x104u, uint8_t(0x17u));  // 0062EC37 mov byte ptr [esp+0x104], 0x17
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0062EC3F movss [esp+0x88], xmm0
    W32(c.esp + 0x40u, c.ebp);  // 0062EC48 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, 0x2u);  // 0062EC4C mov dword ptr [esp+0x44], 0x02
    W32(c.eax, c.edx);  // 0062EC54 mov [eax], edx
    CallAt(c, 0x00660320, 0x0062EC5B);  // 0062EC56 call 0x00660320
    c.esp = c.esp + 0x30u;  // 0062EC5B add esp, 0x30
    c.ecx = c.esp + 0x60u;  // 0062EC5E lea ecx, [esp+0x60]
    W8(c.esp + 0xD4u, uint8_t(0x16u));  // 0062EC62 mov byte ptr [esp+0xD4], 0x16
    CallAt(c, 0x0011D640, 0x0062EC6F);  // 0062EC6A call 0x0011D640
    c.ecx = c.esp + 0x68u;  // 0062EC6F lea ecx, [esp+0x68]
    W8(c.esp + 0xD4u, uint8_t((c.ebx & 0xFF)));  // 0062EC73 mov byte ptr [esp+0xD4], bl
    CallAt(c, 0x0011D640, 0x0062EC7F);  // 0062EC7A call 0x0011D640
    c.eax = R32(0x921F04u);  // 0062EC7F mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0062EC86 jz 0x0062EC8D
        c.ecx = c.eax + 0x4u;  // 0062EC88 lea ecx, [eax+0x04]
        goto loc_0062EC8F;  // 0062EC8B jmp 0x0062EC8F
    }
    c.ecx = 0u;  // 0062EC8D xor ecx, ecx
loc_0062EC8F:
    c.eax = 0xCE166F92u;  // 0062EC8F mov eax, 0xCE166F92
    Push(c, c.eax);  // 0062EC94 push eax
    Push(c, c.ecx);  // 0062EC95 push ecx
    c.ecx = R32(c.ecx);  // 0062EC96 mov ecx, [ecx]
    c.eax = c.esp;  // 0062EC98 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0062EC9A mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0062EC9E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0062ECA5);  // 0062ECA0 call 0x0011E570
    c.eax = R32(0x921F04u);  // 0062ECA5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0062ECAA add esp, 0x08
    if (c.eax != 0) {  // 0062ECAF jz 0x0062ECB6
        c.esi = c.eax + 0x4u;  // 0062ECB1 lea esi, [eax+0x04]
        goto loc_0062ECB8;  // 0062ECB4 jmp 0x0062ECB8
    }
    c.esi = 0u;  // 0062ECB6 xor esi, esi
loc_0062ECB8:
    c.edx = c.esp + 0xC0u;  // 0062ECB8 lea edx, [esp+0xC0]
    Push(c, 0x810FF8u);  // 0062ECBF push 0x810FF8
    Push(c, c.edx);  // 0062ECC4 push edx
    CallAt(c, 0x0011D890, 0x0062ECCA);  // 0062ECC5 call 0x0011D890
    c.eax = R32(c.eax);  // 0062ECCA mov eax, [eax]
    c.ecx = R32(c.esi);  // 0062ECCC mov ecx, [esi]
    Push(c, c.eax);  // 0062ECCE push eax
    Push(c, c.ecx);  // 0062ECCF push ecx
    CallAt(c, R32(0x9221A4u), 0x0062ECD6);  // 0062ECD0 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0062ECD6 add esp, 0x10
loc_0062ECD9:
    c.eax = R32(0x921F04u);  // 0062ECD9 mov eax, [0x00921F04]
loc_0062ECDE:
    c.esi = R32(c.eax + 0x9ACu);  // 0062ECDE mov esi, [eax+0x9AC]
    Push(c, 0x40000000u);  // 0062ECE4 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0062ECEE);  // 0062ECE9 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0062ECEE mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x9ACu);  // 0062ECF3 mov ecx, [eax+0x9AC]
    c.edi = 0u;  // 0062ECF9 xor edi, edi
    c.esp = c.esp + 0x4u;  // 0062ECFB add esp, 0x04
    if (c.ecx != c.edi) goto loc_0062E2A0;  // 0062ED00 jnz 0x0062E2A0
    c.edx = R32(c.esp + 0x1Cu);  // 0062ED06 mov edx, [esp+0x1C]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0062ED0A or ebp, 0xFFFFFFFF
loc_0062ED0D:
    ua = c.edx; ub = c.edi;
    W32(c.esp + 0xD4u, c.ebp);  // 0062ED0F mov [esp+0xD4], ebp
    if (ua != ub) {  // 0062ED16 jz 0x0062ED21
        Push(c, c.edx);  // 0062ED18 push edx
        CallAt(c, 0x002F5E10, 0x0062ED1E);  // 0062ED19 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062ED1E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCCu);  // 0062ED21 mov ecx, [esp+0xCC]
    c.edi = Pop(c);  // 0062ED28 pop edi
    c.esi = Pop(c);  // 0062ED29 pop esi
    c.ebp = Pop(c);  // 0062ED2A pop ebp
    W32(c.fs_base, c.ecx);  // 0062ED2B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062ED32 pop ebx
    c.esp = c.esp + 0xC8u;  // 0062ED33 add esp, 0xC8
    return Ret(c);  // 0062ED39 ret
}

// BroLvl_pianlupo_EndOn_GetEntArray_ev2_how1 (006370E0): calls the script interface's Scr_EndOn, the script interface's GScr_GetEntArray ("ev2_how1"), the script interface's ScrEnt_SetHealth, DynArray_PushBack, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Vehicle_SetTurretTargetVec, the script interface's GScr_GetEntArray ("ev2_how2"), the script interface's ScrEnt_SetHealth, DynArray_PushBack, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Vehicle_SetTurretTargetVec, the script interface's GScr_GetEntArray ("ev2_how3"), the script interface's ScrEnt_SetHealth, DynArray_PushBack, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Vehicle_SetTurretTargetVec, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev2_wave3_damtrig1"), Scr_WaitTill, the script interface's GScr_PlaySound ("artillery_dirt"), ScrField_0B086F30_PIANLUPO, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_Call2FE3B0ByName, the script interface's GScr_HudSetTextByHash, Scr_Wait, Scr_WaitTill, Scr_Wait, Scr_WaitTill, the script interface's GScr_PlaySound ("artillery_dirt"), ScrField_0B086F30_PIANLUPO, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThreadFunctor1, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThreadFunctor1, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThreadFunctor1, the script interface's Scr_Call2FE3B0ByName, the script interface's GScr_HudSetTextByHash, Scr_Wait, Scr_WaitTill, the script interface's GScr_PlaySound ("artillery_dirt"), ScrField_0B086F30_PIANLUPO, BroLvl_pianlupo_GetEntKey17930C9C, BroLvl_prologue_DynArray_At_Resize, Scr_StartThreadFunctor1, BroLvl_pianlupo_GetEntKey17930C9C, BroLvl_prologue_DynArray_At_Resize, Scr_StartThreadFunctor1, BroLvl_pianlupo_GetEntKey17930C9C, BroLvl_prologue_DynArray_At_Resize, Scr_StartThreadFunctor1, the script interface's Scr_Call2FE3B0ByName, the script interface's GScr_HudSetTextByHash, Scr_Wait, the script interface's GScr_GetCvarInt ("cant_lose"), the script interface's GScr_MissionFailed; threads of BroLvl_piano_lupo_HowitzerCrews; in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOn_GetEntArray_ev2_how1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006370E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006370E6 push 0xFFFFFFFF
    Push(c, 0x356445u);  // 006370E8 push 0x356445
    Push(c, c.eax);  // 006370ED push eax
    c.eax = R32(0x921F04u);  // 006370EE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 006370F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 006370FA sub esp, 0x30
    ua = c.eax;
    Push(c, c.ebx);  // 006370FF push ebx
    Push(c, c.ebp);  // 00637100 push ebp
    Push(c, c.esi);  // 00637101 push esi
    Push(c, c.edi);  // 00637102 push edi
    if (ua != 0) {  // 00637103 jz 0x0063710A
        c.eax = c.eax + 0x4u;  // 00637105 add eax, 0x04
        goto loc_0063710C;  // 00637108 jmp 0x0063710C
    }
    c.eax = 0u;  // 0063710A xor eax, eax
loc_0063710C:
    c.eax = R32(c.eax);  // 0063710C mov eax, [eax]
    Push(c, 0x4CEAB38Du);  // 0063710E push 0x4CEAB38D
    Push(c, c.eax);  // 00637113 push eax
    CallAt(c, R32(0x922188u), 0x0063711A);  // 00637114 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0063711A add esp, 0x08
    Push(c, 0x81173Cu);  // 0063711D push 0x81173C
    c.ecx = c.esp + 0x14u;  // 00637122 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063712B);  // 00637126 call 0x0011EB50
    Push(c, 0x0u);  // 0063712B push 0x00
    Push(c, 0x0u);  // 0063712D push 0x00
    Push(c, 0x0u);  // 0063712F push 0x00
    c.eax = c.esp + 0x1Cu;  // 00637131 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00637135 push 0xD786B4C
    Push(c, c.eax);  // 0063713A push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 0063713B mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00637149);  // 00637143 call [0x009221C4]
    c.ebp = c.eax;  // 00637149 mov ebp, eax
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0063714B or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0063714E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00637151 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.ebp);  // 00637155 mov [esp+0x18], ebp
    W32(c.esp + 0x48u, c.ebx);  // 00637159 mov [esp+0x48], ebx
    CallAt(c, 0x0011D640, 0x00637162);  // 0063715D call 0x0011D640
    Push(c, 0x2710u);  // 00637162 push 0x2710
    Push(c, c.ebp);  // 00637167 push ebp
    CallAt(c, R32(0x922B94u), 0x0063716E);  // 00637168 call [0x00922B94]
    c.ecx = R32(0x921F04u);  // 0063716E mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00637174 add esp, 0x08
    c.edx = c.esp + 0x18u;  // 00637177 lea edx, [esp+0x18]
    c.ecx = c.ecx + 0x874u;  // 0063717B add ecx, 0x874
    Push(c, c.edx);  // 00637181 push edx
    CallAt(c, 0x00015B50, 0x00637187);  // 00637182 call 0x00015B50
    Push(c, 0x3E4CCCCDu);  // 00637187 push 0x3E4CCCCD
    CallAt(c, R32(0x922230u), 0x00637192);  // 0063718C call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00637192 fadd [0x0083EBF8]
    FstpF(c, c.esp);  // 00637198 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x006371A0);  // 0063719B call 0x0011E4F0
    Push(c, 0x10u);  // 006371A0 push 0x10
    CallAt(c, R32(0x922928u), 0x006371A8);  // 006371A2 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 006371A8 add esp, 0x08
    if (c.eax != 0) {  // 006371AD jz 0x006371C8
        W32(c.eax, 0x7F4A1Cu);  // 006371AF mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x633250u);  // 006371B5 mov dword ptr [eax+0x04], 0x633250
        W32(c.eax + 0x8u, c.ebp);  // 006371BC mov [eax+0x08], ebp
        W32(c.eax + 0xCu, 0x1u);  // 006371BF mov dword ptr [eax+0x0C], 0x01
        goto loc_006371CA;  // 006371C6 jmp 0x006371CA
    }
    c.eax = 0u;  // 006371C8 xor eax, eax
loc_006371CA:
    Push(c, 0x0u);  // 006371CA push 0x00
    Push(c, c.eax);  // 006371CC push eax
    Push(c, c.ebp);  // 006371CD push ebp
    Push(c, 0x0u);  // 006371CE push 0x00
    Push(c, 0x0u);  // 006371D0 push 0x00
    Push(c, 0x0u);  // 006371D2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006371DA);  // 006371D4 call [0x0092216C]
    c.eax = c.esp + 0x4Cu;  // 006371DA lea eax, [esp+0x4C]
    Push(c, c.ebp);  // 006371DE push ebp
    Push(c, c.eax);  // 006371DF push eax
    CallAt(c, R32(0x922B20u), 0x006371E6);  // 006371E0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006371E6 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006371E8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006371EB mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 006371EE mov [esp+0x3C], ecx
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 006371F2 movss xmm2, dword ptr [esp+0x3C]
    c.ecx = c.esp + 0x48u;  // 006371F8 lea ecx, [esp+0x48]
    W32(c.esp + 0x44u, c.eax);  // 006371FC mov [esp+0x44], eax
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00637200 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F05Cu));  // 00637206 addss xmm0, [0x0083F05C]
    Push(c, c.ecx);  // 0063720E push ecx
    W32(c.esp + 0x44u, c.edx);  // 0063720F mov [esp+0x44], edx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 00637213 movss xmm1, dword ptr [esp+0x44]
    Push(c, c.ebp);  // 00637219 push ebp
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 0063721A movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00637220 movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00637226 movss [esp+0x58], xmm0
    CallAt(c, R32(0x9228C8u), 0x00637232);  // 0063722C call [0x009228C8]
    c.esp = c.esp + 0x28u;  // 00637232 add esp, 0x28
    Push(c, 0x811730u);  // 00637235 push 0x811730
    c.ecx = c.esp + 0x14u;  // 0063723A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00637243);  // 0063723E call 0x0011EB50
    Push(c, 0x0u);  // 00637243 push 0x00
    Push(c, 0x0u);  // 00637245 push 0x00
    Push(c, 0x0u);  // 00637247 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00637249 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063724D push 0xD786B4C
    Push(c, c.edx);  // 00637252 push edx
    W32(c.esp + 0x5Cu, 0x1u);  // 00637253 mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00637261);  // 0063725B call [0x009221C4]
    c.edi = c.eax;  // 00637261 mov edi, eax
    c.esp = c.esp + 0x14u;  // 00637263 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00637266 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.edi);  // 0063726A mov [esp+0x18], edi
    W32(c.esp + 0x48u, c.ebx);  // 0063726E mov [esp+0x48], ebx
    CallAt(c, 0x0011D640, 0x00637277);  // 00637272 call 0x0011D640
    Push(c, 0x2710u);  // 00637277 push 0x2710
    Push(c, c.edi);  // 0063727C push edi
    CallAt(c, R32(0x922B94u), 0x00637283);  // 0063727D call [0x00922B94]
    c.ecx = R32(0x921F04u);  // 00637283 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00637289 add esp, 0x08
    c.eax = c.esp + 0x18u;  // 0063728C lea eax, [esp+0x18]
    c.ecx = c.ecx + 0x874u;  // 00637290 add ecx, 0x874
    Push(c, c.eax);  // 00637296 push eax
    CallAt(c, 0x00015B50, 0x0063729C);  // 00637297 call 0x00015B50
    Push(c, 0x3E4CCCCDu);  // 0063729C push 0x3E4CCCCD
    CallAt(c, R32(0x922230u), 0x006372A7);  // 006372A1 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006372A7 fadd [0x0083EBF8]
    FstpF(c, c.esp);  // 006372AD fstp [esp]
    CallAt(c, 0x0011E4F0, 0x006372B5);  // 006372B0 call 0x0011E4F0
    Push(c, 0x10u);  // 006372B5 push 0x10
    CallAt(c, R32(0x922928u), 0x006372BD);  // 006372B7 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 006372BD add esp, 0x08
    if (c.eax != 0) {  // 006372C2 jz 0x006372DD
        W32(c.eax, 0x7F4A1Cu);  // 006372C4 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x633250u);  // 006372CA mov dword ptr [eax+0x04], 0x633250
        W32(c.eax + 0x8u, c.edi);  // 006372D1 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x2u);  // 006372D4 mov dword ptr [eax+0x0C], 0x02
        goto loc_006372DF;  // 006372DB jmp 0x006372DF
    }
    c.eax = 0u;  // 006372DD xor eax, eax
loc_006372DF:
    Push(c, 0x0u);  // 006372DF push 0x00
    Push(c, c.eax);  // 006372E1 push eax
    Push(c, c.edi);  // 006372E2 push edi
    Push(c, 0x0u);  // 006372E3 push 0x00
    Push(c, 0x0u);  // 006372E5 push 0x00
    Push(c, 0x0u);  // 006372E7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006372EF);  // 006372E9 call [0x0092216C]
    c.ecx = c.esp + 0x4Cu;  // 006372EF lea ecx, [esp+0x4C]
    Push(c, c.edi);  // 006372F3 push edi
    Push(c, c.ecx);  // 006372F4 push ecx
    CallAt(c, R32(0x922B20u), 0x006372FB);  // 006372F5 call [0x00922B20]
    c.edx = R32(c.eax);  // 006372FB mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006372FD mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00637300 mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x8u);  // 00637304 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 00637307 movss xmm2, dword ptr [esp+0x3C]
    c.eax = c.esp + 0x48u;  // 0063730D lea eax, [esp+0x48]
    W32(c.esp + 0x44u, c.edx);  // 00637311 mov [esp+0x44], edx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00637315 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F05Cu));  // 0063731B addss xmm0, [0x0083F05C]
    Push(c, c.eax);  // 00637323 push eax
    W32(c.esp + 0x44u, c.ecx);  // 00637324 mov [esp+0x44], ecx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 00637328 movss xmm1, dword ptr [esp+0x44]
    Push(c, c.edi);  // 0063732E push edi
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 0063732F movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00637335 movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0063733B movss [esp+0x58], xmm0
    CallAt(c, R32(0x9228C8u), 0x00637347);  // 00637341 call [0x009228C8]
    c.esp = c.esp + 0x28u;  // 00637347 add esp, 0x28
    Push(c, 0x811724u);  // 0063734A push 0x811724
    c.ecx = c.esp + 0x14u;  // 0063734F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00637358);  // 00637353 call 0x0011EB50
    Push(c, 0x0u);  // 00637358 push 0x00
    Push(c, 0x0u);  // 0063735A push 0x00
    Push(c, 0x0u);  // 0063735C push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063735E lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00637362 push 0xD786B4C
    Push(c, c.ecx);  // 00637367 push ecx
    W32(c.esp + 0x5Cu, 0x2u);  // 00637368 mov dword ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221C4u), 0x00637376);  // 00637370 call [0x009221C4]
    c.esi = c.eax;  // 00637376 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00637378 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063737B lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.esi);  // 0063737F mov [esp+0x18], esi
    W32(c.esp + 0x48u, c.ebx);  // 00637383 mov [esp+0x48], ebx
    CallAt(c, 0x0011D640, 0x0063738C);  // 00637387 call 0x0011D640
    Push(c, 0x2710u);  // 0063738C push 0x2710
    Push(c, c.esi);  // 00637391 push esi
    CallAt(c, R32(0x922B94u), 0x00637398);  // 00637392 call [0x00922B94]
    c.ecx = R32(0x921F04u);  // 00637398 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063739E add esp, 0x08
    c.edx = c.esp + 0x18u;  // 006373A1 lea edx, [esp+0x18]
    c.ecx = c.ecx + 0x874u;  // 006373A5 add ecx, 0x874
    Push(c, c.edx);  // 006373AB push edx
    CallAt(c, 0x00015B50, 0x006373B1);  // 006373AC call 0x00015B50
    Push(c, 0x3E4CCCCDu);  // 006373B1 push 0x3E4CCCCD
    CallAt(c, R32(0x922230u), 0x006373BC);  // 006373B6 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006373BC fadd [0x0083EBF8]
    FstpF(c, c.esp);  // 006373C2 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x006373CA);  // 006373C5 call 0x0011E4F0
    c.eax = c.esp + 0x38u;  // 006373CA lea eax, [esp+0x38]
    Push(c, c.esi);  // 006373CE push esi
    Push(c, c.eax);  // 006373CF push eax
    CallAt(c, R32(0x922B20u), 0x006373D6);  // 006373D0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006373D6 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006373D8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006373DB mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 006373DE mov [esp+0x28], ecx
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 006373E2 movss xmm2, dword ptr [esp+0x28]
    W32(c.esp + 0x30u, c.eax);  // 006373E8 mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 006373EC movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F05Cu));  // 006373F2 addss xmm0, [0x0083F05C]
    W32(c.esp + 0x2Cu, c.edx);  // 006373FA mov [esp+0x2C], edx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 006373FE movss xmm1, dword ptr [esp+0x2C]
    c.ecx = c.esp + 0x34u;  // 00637404 lea ecx, [esp+0x34]
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 00637408 movss [esp+0x34], xmm2
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 0063740E movss [esp+0x38], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00637414 movss [esp+0x3C], xmm0
    Push(c, c.ecx);  // 0063741A push ecx
    Push(c, c.esi);  // 0063741B push esi
    CallAt(c, R32(0x9228C8u), 0x00637422);  // 0063741C call [0x009228C8]
    Push(c, 0x10u);  // 00637422 push 0x10
    CallAt(c, R32(0x922928u), 0x0063742A);  // 00637424 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0063742A add esp, 0x18
    if (c.eax != 0) {  // 0063742F jz 0x0063744A
        W32(c.eax, 0x7F4A1Cu);  // 00637431 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x633250u);  // 00637437 mov dword ptr [eax+0x04], 0x633250
        W32(c.eax + 0x8u, c.esi);  // 0063743E mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x3u);  // 00637441 mov dword ptr [eax+0x0C], 0x03
        goto loc_0063744C;  // 00637448 jmp 0x0063744C
    }
    c.eax = 0u;  // 0063744A xor eax, eax
loc_0063744C:
    Push(c, 0x0u);  // 0063744C push 0x00
    Push(c, c.eax);  // 0063744E push eax
    Push(c, c.esi);  // 0063744F push esi
    Push(c, 0x0u);  // 00637450 push 0x00
    Push(c, 0x0u);  // 00637452 push 0x00
    Push(c, 0x0u);  // 00637454 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063745C);  // 00637456 call [0x0092216C]
    Push(c, 0xCu);  // 0063745C push 0x0C
    CallAt(c, R32(0x922928u), 0x00637464);  // 0063745E call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00637464 add esp, 0x1C
    ua = c.eax;
    c.ebx = 0x607710u;  // 00637469 mov ebx, 0x607710
    if (ua != 0) {  // 0063746E jz 0x0063747E
        W32(c.eax, 0x7F5BA0u);  // 00637470 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 00637476 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ebp);  // 00637479 mov [eax+0x08], ebp
        goto loc_00637480;  // 0063747C jmp 0x00637480
    }
    c.eax = 0u;  // 0063747E xor eax, eax
loc_00637480:
    Push(c, 0x0u);  // 00637480 push 0x00
    Push(c, c.eax);  // 00637482 push eax
    Push(c, c.ebp);  // 00637483 push ebp
    Push(c, 0x0u);  // 00637484 push 0x00
    Push(c, 0x0u);  // 00637486 push 0x00
    Push(c, 0x0u);  // 00637488 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00637490);  // 0063748A call [0x0092216C]
    Push(c, 0xCu);  // 00637490 push 0x0C
    CallAt(c, R32(0x922928u), 0x00637498);  // 00637492 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00637498 add esp, 0x1C
    if (c.eax != 0) {  // 0063749D jz 0x006374AD
        W32(c.eax, 0x7F5BA0u);  // 0063749F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 006374A5 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 006374A8 mov [eax+0x08], edi
        goto loc_006374AF;  // 006374AB jmp 0x006374AF
    }
    c.eax = 0u;  // 006374AD xor eax, eax
loc_006374AF:
    Push(c, 0x0u);  // 006374AF push 0x00
    Push(c, c.eax);  // 006374B1 push eax
    Push(c, c.edi);  // 006374B2 push edi
    Push(c, 0x0u);  // 006374B3 push 0x00
    Push(c, 0x0u);  // 006374B5 push 0x00
    Push(c, 0x0u);  // 006374B7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006374BF);  // 006374B9 call [0x0092216C]
    Push(c, 0xCu);  // 006374BF push 0x0C
    CallAt(c, R32(0x922928u), 0x006374C7);  // 006374C1 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006374C7 add esp, 0x1C
    if (c.eax != 0) {  // 006374CC jz 0x006374DC
        W32(c.eax, 0x7F5BA0u);  // 006374CE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 006374D4 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 006374D7 mov [eax+0x08], esi
        goto loc_006374DE;  // 006374DA jmp 0x006374DE
    }
    c.eax = 0u;  // 006374DC xor eax, eax
loc_006374DE:
    Push(c, 0x0u);  // 006374DE push 0x00
    Push(c, c.eax);  // 006374E0 push eax
    Push(c, c.esi);  // 006374E1 push esi
    Push(c, 0x0u);  // 006374E2 push 0x00
    Push(c, 0x0u);  // 006374E4 push 0x00
    Push(c, 0x0u);  // 006374E6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006374EE);  // 006374E8 call [0x0092216C]
    c.edx = R32(0x921F04u);  // 006374EE mov edx, [0x00921F04]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x83Cu)));  // 006374F4 mov al, byte ptr [edx+0x83C]
    c.esp = c.esp + 0x18u;  // 006374FA add esp, 0x18
    if (((c.eax & 0xFF) & 0x4u) != 0) goto loc_00637A73;  // 006374FF jnz 0x00637A73
    Push(c, 0x811710u);  // 00637505 push 0x811710
    c.ecx = c.esp + 0x14u;  // 0063750A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00637513);  // 0063750E call 0x0011EB50
    Push(c, 0x0u);  // 00637513 push 0x00
    Push(c, 0x0u);  // 00637515 push 0x00
    Push(c, 0x0u);  // 00637517 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00637519 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063751D push 0xD786B4C
    Push(c, c.eax);  // 00637522 push eax
    W32(c.esp + 0x5Cu, 0x3u);  // 00637523 mov dword ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221C4u), 0x00637531);  // 0063752B call [0x009221C4]
    c.ebx = c.eax;  // 00637531 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 00637533 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00637536 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.ebx);  // 0063753A mov [esp+0x18], ebx
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0063753E mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0063754B);  // 00637546 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0063754B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00637550 push eax
    Push(c, c.ecx);  // 00637551 push ecx
    c.eax = c.esp;  // 00637552 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00637554 mov [esp+0x18], esp
    W32(c.eax, c.ebx);  // 00637558 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x0063755F);  // 0063755A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0063755F add esp, 0x08
    Push(c, 0x7F7C7Cu);  // 00637562 push 0x7F7C7C
    c.ecx = c.esp + 0x14u;  // 00637567 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00637570);  // 0063756B call 0x0011EB50
    Push(c, 0x0u);  // 00637570 push 0x00
    Push(c, 0x0u);  // 00637572 push 0x00
    Push(c, 0x0u);  // 00637574 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00637576 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0063757A push ecx
    Push(c, c.edi);  // 0063757B push edi
    W32(c.esp + 0x5Cu, 0x4u);  // 0063757C mov dword ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x9221DCu), 0x0063758A);  // 00637584 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0063758A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063758D lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00637591 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0063759E);  // 00637599 call 0x0011D640
    Push(c, c.ecx);  // 0063759E push ecx
    c.eax = c.esp;  // 0063759F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006375A1 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 006375A5 mov [eax], edi
    CallAt(c, 0x006122C0, 0x006375AC);  // 006375A7 call 0x006122C0
    Push(c, c.edi);  // 006375AC push edi
    W8(c.eax, uint8_t(0x0u));  // 006375AD mov byte ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x006375B5);  // 006375B0 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 006375B5 add esp, 0x08
    if (c.eax == 0) {  // 006375BA jnz 0x006375C1
        c.eax = 0x922E94u;  // 006375BC mov eax, 0x922E94
    }
    Push(c, 0x17930C9Cu);  // 006375C1 push 0x17930C9C
    c.ecx = c.eax;  // 006375C6 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006375CD);  // 006375C8 call 0x0045CD50
    c.ebx = c.eax;  // 006375CD mov ebx, eax
    c.eax = R32(c.ebx + 0x8u);  // 006375CF mov eax, [ebx+0x08]
    if (int32_t(c.eax) == 0) {  // 006375D4 jnbe 0x006375E1
        Push(c, 0x4u);  // 006375D6 push 0x04
        Push(c, 0x1u);  // 006375D8 push 0x01
        c.ecx = c.ebx;  // 006375DA mov ecx, ebx
        CallAt(c, 0x00015A90, 0x006375E1);  // 006375DC call 0x00015A90
    }
    c.ebx = R32(c.ebx);  // 006375E1 mov ebx, [ebx]
    c.ebx = R32(c.ebx);  // 006375E3 mov ebx, [ebx]
    Push(c, 0xCu);  // 006375E5 push 0x0C
    CallAt(c, R32(0x922928u), 0x006375ED);  // 006375E7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006375ED add esp, 0x04
    if (c.eax != 0) {  // 006375F2 jz 0x00637606
        W32(c.eax, 0x7F5BA0u);  // 006375F4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x607700u);  // 006375FA mov dword ptr [eax+0x04], 0x607700
        W32(c.eax + 0x8u, c.ebx);  // 00637601 mov [eax+0x08], ebx
        goto loc_00637608;  // 00637604 jmp 0x00637608
    }
    c.eax = 0u;  // 00637606 xor eax, eax
loc_00637608:
    Push(c, 0x0u);  // 00637608 push 0x00
    Push(c, c.eax);  // 0063760A push eax
    Push(c, c.ebx);  // 0063760B push ebx
    Push(c, 0x0u);  // 0063760C push 0x00
    Push(c, 0x0u);  // 0063760E push 0x00
    Push(c, 0x0u);  // 00637610 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00637618);  // 00637612 call [0x0092216C]
    Push(c, c.edi);  // 00637618 push edi
    CallAt(c, 0x0011DB20, 0x0063761E);  // 00637619 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 0063761E add esp, 0x1C
    if (c.eax == 0) {  // 00637623 jnz 0x0063762A
        c.eax = 0x922E94u;  // 00637625 mov eax, 0x922E94
    }
    Push(c, 0x17930C9Cu);  // 0063762A push 0x17930C9C
    c.ecx = c.eax;  // 0063762F mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00637636);  // 00637631 call 0x0045CD50
    c.ebx = c.eax;  // 00637636 mov ebx, eax
    if (R32(c.ebx + 0x8u) <= 0x1u) {  // 0063763C jnbe 0x00637649
        Push(c, 0x5u);  // 0063763E push 0x05
        Push(c, 0x2u);  // 00637640 push 0x02
        c.ecx = c.ebx;  // 00637642 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00637649);  // 00637644 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00637649 mov eax, [ebx]
    c.ebx = R32(c.eax + 0x4u);  // 0063764B mov ebx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0063764E add eax, 0x04
    Push(c, 0xCu);  // 00637651 push 0x0C
    CallAt(c, R32(0x922928u), 0x00637659);  // 00637653 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00637659 add esp, 0x04
    if (c.eax != 0) {  // 0063765E jz 0x00637672
        W32(c.eax, 0x7F5BA0u);  // 00637660 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x607700u);  // 00637666 mov dword ptr [eax+0x04], 0x607700
        W32(c.eax + 0x8u, c.ebx);  // 0063766D mov [eax+0x08], ebx
        goto loc_00637674;  // 00637670 jmp 0x00637674
    }
    c.eax = 0u;  // 00637672 xor eax, eax
loc_00637674:
    Push(c, 0x0u);  // 00637674 push 0x00
    Push(c, c.eax);  // 00637676 push eax
    Push(c, c.ebx);  // 00637677 push ebx
    Push(c, 0x0u);  // 00637678 push 0x00
    Push(c, 0x0u);  // 0063767A push 0x00
    Push(c, 0x0u);  // 0063767C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00637684);  // 0063767E call [0x0092216C]
    Push(c, c.edi);  // 00637684 push edi
    CallAt(c, 0x0011DB20, 0x0063768A);  // 00637685 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 0063768A add esp, 0x1C
    if (c.eax == 0) {  // 0063768F jnz 0x00637696
        c.eax = 0x922E94u;  // 00637691 mov eax, 0x922E94
    }
    Push(c, 0x17930C9Cu);  // 00637696 push 0x17930C9C
    c.ecx = c.eax;  // 0063769B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006376A2);  // 0063769D call 0x0045CD50
    c.edi = c.eax;  // 006376A2 mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x2u) {  // 006376A8 jnbe 0x006376B5
        Push(c, 0x6u);  // 006376AA push 0x06
        Push(c, 0x3u);  // 006376AC push 0x03
        c.ecx = c.edi;  // 006376AE mov ecx, edi
        CallAt(c, 0x00015A90, 0x006376B5);  // 006376B0 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 006376B5 mov eax, [edi]
    c.edi = R32(c.eax + 0x8u);  // 006376B7 mov edi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 006376BA add eax, 0x08
    Push(c, 0xCu);  // 006376BD push 0x0C
    CallAt(c, R32(0x922928u), 0x006376C5);  // 006376BF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006376C5 add esp, 0x04
    if (c.eax != 0) {  // 006376CA jz 0x006376DE
        W32(c.eax, 0x7F5BA0u);  // 006376CC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x607700u);  // 006376D2 mov dword ptr [eax+0x04], 0x607700
        W32(c.eax + 0x8u, c.edi);  // 006376D9 mov [eax+0x08], edi
        goto loc_006376E0;  // 006376DC jmp 0x006376E0
    }
    c.eax = 0u;  // 006376DE xor eax, eax
loc_006376E0:
    Push(c, 0x0u);  // 006376E0 push 0x00
    Push(c, c.eax);  // 006376E2 push eax
    Push(c, c.edi);  // 006376E3 push edi
    Push(c, 0x0u);  // 006376E4 push 0x00
    Push(c, 0x0u);  // 006376E6 push 0x00
    Push(c, 0x0u);  // 006376E8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006376F0);  // 006376EA call [0x0092216C]
    Push(c, 0x0u);  // 006376F0 push 0x00
    Push(c, 0xFD719617u);  // 006376F2 push 0xFD719617
    Push(c, 0x2u);  // 006376F7 push 0x02
    CallAt(c, R32(0x9222C4u), 0x006376FF);  // 006376F9 call [0x009222C4]
    Push(c, 0x615189CDu);  // 006376FF push 0x615189CD
    CallAt(c, R32(0x922364u), 0x0063770A);  // 00637704 call [0x00922364]
    Push(c, 0x40A00000u);  // 0063770A push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00637714);  // 0063770F call 0x0011E4F0
    c.edx = R32(0x921F04u);  // 00637714 mov edx, [0x00921F04]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x83Cu)));  // 0063771A mov al, byte ptr [edx+0x83C]
    c.esp = c.esp + 0x2Cu;  // 00637720 add esp, 0x2C
    if (((c.eax & 0xFF) & 0x4u) != 0) goto loc_00637A73;  // 00637725 jnz 0x00637A73
    c.ebx = R32(c.esp + 0x18u);  // 0063772B mov ebx, [esp+0x18]
    c.eax = 0xE2A210CFu;  // 0063772F mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00637734 push eax
    Push(c, c.ecx);  // 00637735 push ecx
    c.eax = c.esp;  // 00637736 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00637738 mov [esp+0x18], esp
    W32(c.eax, c.ebx);  // 0063773C mov [eax], ebx
    CallAt(c, 0x0011E570, 0x00637743);  // 0063773E call 0x0011E570
    Push(c, 0x40A00000u);  // 00637743 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0063774D);  // 00637748 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0063774D mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x83Cu)));  // 00637752 mov cl, byte ptr [eax+0x83C]
    c.esp = c.esp + 0xCu;  // 00637758 add esp, 0x0C
    if (((c.ecx & 0xFF) & 0x4u) != 0) goto loc_00637A73;  // 0063775E jnz 0x00637A73
    c.eax = 0xE2A210CFu;  // 00637764 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00637769 push eax
    Push(c, c.ecx);  // 0063776A push ecx
    c.eax = c.esp;  // 0063776B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0063776D mov [esp+0x20], esp
    W32(c.eax, c.ebx);  // 00637771 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x00637778);  // 00637773 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00637778 add esp, 0x08
    Push(c, 0x7F7C7Cu);  // 0063777B push 0x7F7C7C
    c.ecx = c.esp + 0x14u;  // 00637780 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00637789);  // 00637784 call 0x0011EB50
    Push(c, 0x0u);  // 00637789 push 0x00
    Push(c, 0x0u);  // 0063778B push 0x00
    Push(c, 0x0u);  // 0063778D push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0063778F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00637793 push ecx
    Push(c, c.ebp);  // 00637794 push ebp
    W32(c.esp + 0x5Cu, 0x5u);  // 00637795 mov dword ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9221DCu), 0x006377A3);  // 0063779D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006377A3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006377A6 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 006377AA mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006377B7);  // 006377B2 call 0x0011D640
    Push(c, c.ecx);  // 006377B7 push ecx
    c.eax = c.esp;  // 006377B8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006377BA mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 006377BE mov [eax], ebp
    CallAt(c, 0x006122C0, 0x006377C5);  // 006377C0 call 0x006122C0
    Push(c, c.ebp);  // 006377C5 push ebp
    W8(c.eax, uint8_t(0x0u));  // 006377C6 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x006377CE);  // 006377C9 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 006377CE add esp, 0x08
    if (c.eax == 0) {  // 006377D3 jnz 0x006377DA
        c.eax = 0x922E94u;  // 006377D5 mov eax, 0x922E94
    }
    Push(c, 0x17930C9Cu);  // 006377DA push 0x17930C9C
    c.ecx = c.eax;  // 006377DF mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006377E6);  // 006377E1 call 0x0045CD50
    c.edi = c.eax;  // 006377E6 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 006377E8 mov eax, [edi+0x08]
    if (int32_t(c.eax) == 0) {  // 006377ED jnbe 0x006377FA
        Push(c, 0x4u);  // 006377EF push 0x04
        Push(c, 0x1u);  // 006377F1 push 0x01
        c.ecx = c.edi;  // 006377F3 mov ecx, edi
        CallAt(c, 0x00015A90, 0x006377FA);  // 006377F5 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 006377FA mov edi, [edi]
    c.edx = R32(c.edi);  // 006377FC mov edx, [edi]
    Push(c, c.ecx);  // 006377FE push ecx
    c.eax = c.esp;  // 006377FF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00637801 mov [esp+0x1C], esp
    Push(c, 0x607700u);  // 00637805 push 0x607700
    Push(c, 0x0u);  // 0063780A push 0x00
    Push(c, 0x0u);  // 0063780C push 0x00
    Push(c, 0x0u);  // 0063780E push 0x00
    Push(c, 0x0u);  // 00637810 push 0x00
    W32(c.eax, c.edx);  // 00637812 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00637819);  // 00637814 call 0x0011A910
    Push(c, c.ebp);  // 00637819 push ebp
    CallAt(c, 0x0011DB20, 0x0063781F);  // 0063781A call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 0063781F add esp, 0x1C
    if (c.eax == 0) {  // 00637824 jnz 0x0063782B
        c.eax = 0x922E94u;  // 00637826 mov eax, 0x922E94
    }
    Push(c, 0x17930C9Cu);  // 0063782B push 0x17930C9C
    c.ecx = c.eax;  // 00637830 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00637837);  // 00637832 call 0x0045CD50
    c.edi = c.eax;  // 00637837 mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x1u) {  // 0063783D jnbe 0x0063784A
        Push(c, 0x5u);  // 0063783F push 0x05
        Push(c, 0x2u);  // 00637841 push 0x02
        c.ecx = c.edi;  // 00637843 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0063784A);  // 00637845 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0063784A mov eax, [edi]
    Push(c, c.ecx);  // 0063784C push ecx
    c.ecx = c.esp;  // 0063784D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0063784F mov [esp+0x1C], esp
    Push(c, 0x607700u);  // 00637853 push 0x607700
    Push(c, 0x0u);  // 00637858 push 0x00
    Push(c, 0x0u);  // 0063785A push 0x00
    c.eax = c.eax + 0x4u;  // 0063785C add eax, 0x04
    c.eax = R32(c.eax);  // 0063785F mov eax, [eax]
    Push(c, 0x0u);  // 00637861 push 0x00
    Push(c, 0x0u);  // 00637863 push 0x00
    W32(c.ecx, c.eax);  // 00637865 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0063786C);  // 00637867 call 0x0011A910
    Push(c, c.ebp);  // 0063786C push ebp
    CallAt(c, 0x0011DB20, 0x00637872);  // 0063786D call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 00637872 add esp, 0x1C
    if (c.eax == 0) {  // 00637877 jnz 0x0063787E
        c.eax = 0x922E94u;  // 00637879 mov eax, 0x922E94
    }
    Push(c, 0x17930C9Cu);  // 0063787E push 0x17930C9C
    c.ecx = c.eax;  // 00637883 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0063788A);  // 00637885 call 0x0045CD50
    c.edi = c.eax;  // 0063788A mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x2u) {  // 00637890 jnbe 0x0063789D
        Push(c, 0x6u);  // 00637892 push 0x06
        Push(c, 0x3u);  // 00637894 push 0x03
        c.ecx = c.edi;  // 00637896 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0063789D);  // 00637898 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0063789D mov eax, [edi]
    c.edx = R32(c.eax + 0x8u);  // 0063789F mov edx, [eax+0x08]
    Push(c, c.ecx);  // 006378A2 push ecx
    c.ecx = c.esp;  // 006378A3 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006378A5 mov [esp+0x1C], esp
    Push(c, 0x607700u);  // 006378A9 push 0x607700
    Push(c, 0x0u);  // 006378AE push 0x00
    Push(c, 0x0u);  // 006378B0 push 0x00
    c.eax = c.eax + 0x8u;  // 006378B2 add eax, 0x08
    Push(c, 0x0u);  // 006378B5 push 0x00
    Push(c, 0x0u);  // 006378B7 push 0x00
    W32(c.ecx, c.edx);  // 006378B9 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x006378C0);  // 006378BB call 0x0011A910
    Push(c, 0x0u);  // 006378C0 push 0x00
    Push(c, 0xFD719618u);  // 006378C2 push 0xFD719618
    Push(c, 0x2u);  // 006378C7 push 0x02
    CallAt(c, R32(0x9222C4u), 0x006378CF);  // 006378C9 call [0x009222C4]
    Push(c, 0x61A189CDu);  // 006378CF push 0x61A189CD
    CallAt(c, R32(0x922364u), 0x006378DA);  // 006378D4 call [0x00922364]
    Push(c, 0x40A00000u);  // 006378DA push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006378E4);  // 006378DF call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 006378E4 mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x83Cu)));  // 006378E9 mov cl, byte ptr [eax+0x83C]
    c.esp = c.esp + 0x2Cu;  // 006378EF add esp, 0x2C
    if (((c.ecx & 0xFF) & 0x4u) != 0) goto loc_00637A73;  // 006378F5 jnz 0x00637A73
    c.eax = 0xE2A210CFu;  // 006378FB mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00637900 push eax
    Push(c, c.ecx);  // 00637901 push ecx
    c.eax = c.esp;  // 00637902 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00637904 mov [esp+0x20], esp
    W32(c.eax, c.ebx);  // 00637908 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x0063790F);  // 0063790A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0063790F add esp, 0x08
    Push(c, 0x7F7C7Cu);  // 00637912 push 0x7F7C7C
    c.ecx = c.esp + 0x14u;  // 00637917 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00637920);  // 0063791B call 0x0011EB50
    Push(c, 0x0u);  // 00637920 push 0x00
    Push(c, 0x0u);  // 00637922 push 0x00
    Push(c, 0x0u);  // 00637924 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00637926 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0063792A push ecx
    Push(c, c.esi);  // 0063792B push esi
    W32(c.esp + 0x5Cu, 0x6u);  // 0063792C mov dword ptr [esp+0x5C], 0x06
    CallAt(c, R32(0x9221DCu), 0x0063793A);  // 00637934 call [0x009221DC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0063793A or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0063793D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00637940 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 00637944 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x0063794D);  // 00637948 call 0x0011D640
    Push(c, c.ecx);  // 0063794D push ecx
    c.eax = c.esp;  // 0063794E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00637950 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00637954 mov [eax], esi
    CallAt(c, 0x006122C0, 0x0063795B);  // 00637956 call 0x006122C0
    c.esp = c.esp + 0x4u;  // 0063795B add esp, 0x04
    Push(c, 0x0u);  // 0063795E push 0x00
    Push(c, c.ecx);  // 00637960 push ecx
    W8(c.eax, uint8_t(0x0u));  // 00637961 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 00637964 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00637966 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0063796A mov [eax], esi
    CallAt(c, 0x0062FC80, 0x00637971);  // 0063796C call 0x0062FC80
    c.esp = c.esp + 0x4u;  // 00637971 add esp, 0x04
    c.ecx = c.eax;  // 00637974 mov ecx, eax
    CallAt(c, 0x0045CB70, 0x0063797B);  // 00637976 call 0x0045CB70
    c.edx = R32(c.eax);  // 0063797B mov edx, [eax]
    Push(c, c.ecx);  // 0063797D push ecx
    c.ecx = c.esp;  // 0063797E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00637980 mov [esp+0x1C], esp
    Push(c, 0x607700u);  // 00637984 push 0x607700
    Push(c, 0x0u);  // 00637989 push 0x00
    Push(c, 0x0u);  // 0063798B push 0x00
    Push(c, 0x0u);  // 0063798D push 0x00
    Push(c, 0x0u);  // 0063798F push 0x00
    W32(c.ecx, c.edx);  // 00637991 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00637998);  // 00637993 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00637998 add esp, 0x18
    Push(c, 0x1u);  // 0063799B push 0x01
    Push(c, c.ecx);  // 0063799D push ecx
    c.eax = c.esp;  // 0063799E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006379A0 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006379A4 mov [eax], esi
    CallAt(c, 0x0062FC80, 0x006379AB);  // 006379A6 call 0x0062FC80
    c.esp = c.esp + 0x4u;  // 006379AB add esp, 0x04
    c.ecx = c.eax;  // 006379AE mov ecx, eax
    CallAt(c, 0x0045CB70, 0x006379B5);  // 006379B0 call 0x0045CB70
    c.eax = R32(c.eax);  // 006379B5 mov eax, [eax]
    Push(c, c.ecx);  // 006379B7 push ecx
    c.ecx = c.esp;  // 006379B8 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006379BA mov [esp+0x1C], esp
    Push(c, 0x607700u);  // 006379BE push 0x607700
    Push(c, 0x0u);  // 006379C3 push 0x00
    Push(c, 0x0u);  // 006379C5 push 0x00
    Push(c, 0x0u);  // 006379C7 push 0x00
    Push(c, 0x0u);  // 006379C9 push 0x00
    W32(c.ecx, c.eax);  // 006379CB mov [ecx], eax
    CallAt(c, 0x0011A910, 0x006379D2);  // 006379CD call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006379D2 add esp, 0x18
    Push(c, 0x2u);  // 006379D5 push 0x02
    Push(c, c.ecx);  // 006379D7 push ecx
    c.eax = c.esp;  // 006379D8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006379DA mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006379DE mov [eax], esi
    CallAt(c, 0x0062FC80, 0x006379E5);  // 006379E0 call 0x0062FC80
    c.esp = c.esp + 0x4u;  // 006379E5 add esp, 0x04
    c.ecx = c.eax;  // 006379E8 mov ecx, eax
    CallAt(c, 0x0045CB70, 0x006379EF);  // 006379EA call 0x0045CB70
    c.edx = R32(c.eax);  // 006379EF mov edx, [eax]
    Push(c, c.ecx);  // 006379F1 push ecx
    c.ecx = c.esp;  // 006379F2 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006379F4 mov [esp+0x1C], esp
    Push(c, 0x607700u);  // 006379F8 push 0x607700
    Push(c, 0x0u);  // 006379FD push 0x00
    Push(c, 0x0u);  // 006379FF push 0x00
    Push(c, 0x0u);  // 00637A01 push 0x00
    Push(c, 0x0u);  // 00637A03 push 0x00
    W32(c.ecx, c.edx);  // 00637A05 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00637A0C);  // 00637A07 call 0x0011A910
    Push(c, 0x0u);  // 00637A0C push 0x00
    Push(c, 0xFD719619u);  // 00637A0E push 0xFD719619
    Push(c, 0x2u);  // 00637A13 push 0x02
    CallAt(c, R32(0x9222C4u), 0x00637A1B);  // 00637A15 call [0x009222C4]
    Push(c, 0x61B189CDu);  // 00637A1B push 0x61B189CD
    CallAt(c, R32(0x922364u), 0x00637A26);  // 00637A20 call [0x00922364]
    Push(c, 0x40A00000u);  // 00637A26 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00637A30);  // 00637A2B call 0x0011E4F0
    Push(c, 0x81118Cu);  // 00637A30 push 0x81118C
    CallAt(c, R32(0x9222DCu), 0x00637A3B);  // 00637A35 call [0x009222DC]
    c.esp = c.esp + 0x30u;  // 00637A3B add esp, 0x30
    if (c.eax != 0) goto loc_00637A73;  // 00637A40 jnz 0x00637A73
    Push(c, 0x8116F8u);  // 00637A42 push 0x8116F8
    c.ecx = c.esp + 0x18u;  // 00637A47 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00637A50);  // 00637A4B call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00637A50 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00637A54 push eax
    W32(c.esp + 0x4Cu, 0x7u);  // 00637A55 mov dword ptr [esp+0x4C], 0x07
    CallAt(c, R32(0x922438u), 0x00637A63);  // 00637A5D call [0x00922438]
    c.esp = c.esp + 0x4u;  // 00637A63 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 00637A66 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edi);  // 00637A6A mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x00637A73);  // 00637A6E call 0x0011D640
loc_00637A73:
    c.ecx = R32(c.esp + 0x40u);  // 00637A73 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 00637A77 pop edi
    c.esi = Pop(c);  // 00637A78 pop esi
    c.ebp = Pop(c);  // 00637A79 pop ebp
    W32(c.fs_base, c.ecx);  // 00637A7A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00637A81 pop ebx
    c.esp = c.esp + 0x3Cu;  // 00637A82 add esp, 0x3C
    return Ret(c);  // 00637A85 ret
}

// BroLvl_pianlupo_SkipToEvent6Battle (00641AF0): calls BroScr_MusicStopThenPlay, the script interface's GScr_SetCvar ("r_zfar"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_battle_skipto_playerstart"), the script interface's ScrEnt_GetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, BroLvl_piano_lupo_SpawnMangin_WaitNotify_612FA0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_navmed_move2"), the script interface's Ent_UseBy, Scr_Wait, the script interface's GScr_GetEntArray ("ev6_navmed_move3"), the script interface's Ent_UseBy, Scr_Wait, Scr_HashName ("naval guy move up 4"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("naval guy move up 5"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_GetEntArray ("ev6_nav_move6"), the script interface's Ent_UseBy, Scr_Wait, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev6_battle_skipto_start1"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev6_battle_skipto_start2"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev6_battle_skipto_start3"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev6_battle_skipto_start4"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev6_battle_skipto_start5"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport (notify hashes 0xFFFFFFFF, 0x3DCCCCCD, 0x3F800000); threads of BroScr_LetterboxFadeOn, BroLvl_piano_lupo_Event6BunkerChunks, BroLvl_piano_lupo_Event6BunkerRagdolls; in an SEH frame, its script strings released
void BroLvl_pianlupo_SkipToEvent6Battle(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00641AF0 push 0xFFFFFFFF
    Push(c, 0x357187u);  // 00641AF2 push 0x357187
    c.eax = R32(c.fs_base);  // 00641AF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00641AFD push eax
    W32(c.fs_base, c.esp);  // 00641AFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 00641B05 sub esp, 0x64
    Push(c, c.ebx);  // 00641B08 push ebx
    Push(c, c.ebp);  // 00641B09 push ebp
    Push(c, c.esi);  // 00641B0A push esi
    Push(c, c.edi);  // 00641B0B push edi
    Push(c, 0x80DE50u);  // 00641B0C push 0x80DE50
    c.ecx = c.esp + 0x14u;  // 00641B11 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00641B1A);  // 00641B15 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00641B1A lea eax, [esp+0x10]
    c.ebx = 0u;  // 00641B1E xor ebx, ebx
    Push(c, c.eax);  // 00641B20 push eax
    W32(c.esp + 0x80u, c.ebx);  // 00641B21 mov [esp+0x80], ebx
    CallAt(c, 0x00182650, 0x00641B2D);  // 00641B28 call 0x00182650
    c.edi = c.edi | 0xFFFFFFFFu;  // 00641B2D or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00641B30 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00641B33 lea ecx, [esp+0x10]
    W32(c.esp + 0x7Cu, c.edi);  // 00641B37 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00641B40);  // 00641B3B call 0x0011D640
    Push(c, 0x83C354u);  // 00641B40 push 0x83C354
    Push(c, 0x83C34Cu);  // 00641B45 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x00641B50);  // 00641B4A call [0x009222E4]
    c.ecx = R32(0x921F04u);  // 00641B50 mov ecx, [0x00921F04]
    W32(c.ecx + 0x938u, c.ebx);  // 00641B56 mov [ecx+0x938], ebx
    c.edx = R32(0x921F04u);  // 00641B5C mov edx, [0x00921F04]
    W32(c.edx + 0x85Cu, c.ebx);  // 00641B62 mov [edx+0x85C], ebx
    c.eax = R32(0x921F04u);  // 00641B68 mov eax, [0x00921F04]
    W32(c.eax + 0x91Cu, c.ebx);  // 00641B6D mov [eax+0x91C], ebx
    c.eax = R32(0x921F04u);  // 00641B73 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00641B78 add esp, 0x08
    if (c.eax != c.ebx) {  // 00641B7D jz 0x00641B84
        c.eax = c.eax + 0x4u;  // 00641B7F add eax, 0x04
        goto loc_00641B86;  // 00641B82 jmp 0x00641B86
    }
    c.eax = 0u;  // 00641B84 xor eax, eax
loc_00641B86:
    LoadSS(c, 0, R32(0x83EB20u));  // 00641B86 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00641B8E mov esi, [eax]
    Push(c, 0x14u);  // 00641B90 push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00641B92 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x00641B9E);  // 00641B98 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00641B9E add esp, 0x04
    if (c.eax != c.ebx) {  // 00641BA3 jz 0x00641BC2
        c.ecx = R32(c.esp + 0x10u);  // 00641BA5 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 00641BA9 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00641BAF mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00641BB6 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00641BB9 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00641BBC mov byte ptr [eax+0x10], 0x00
        goto loc_00641BC4;  // 00641BC0 jmp 0x00641BC4
    }
    c.eax = 0u;  // 00641BC2 xor eax, eax
loc_00641BC4:
    Push(c, c.ebx);  // 00641BC4 push ebx
    Push(c, c.eax);  // 00641BC5 push eax
    Push(c, c.esi);  // 00641BC6 push esi
    Push(c, c.ebx);  // 00641BC7 push ebx
    Push(c, c.ebx);  // 00641BC8 push ebx
    Push(c, c.ebx);  // 00641BC9 push ebx
    CallAt(c, R32(0x92216Cu), 0x00641BD0);  // 00641BCA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00641BD0 add esp, 0x18
    Push(c, 0x8122C4u);  // 00641BD3 push 0x8122C4
    c.ecx = c.esp + 0x14u;  // 00641BD8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00641BE1);  // 00641BDC call 0x0011EB50
    Push(c, c.ebx);  // 00641BE1 push ebx
    Push(c, c.ebx);  // 00641BE2 push ebx
    Push(c, c.ebx);  // 00641BE3 push ebx
    c.edx = c.esp + 0x1Cu;  // 00641BE4 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00641BE8 push 0xD786B4C
    Push(c, c.edx);  // 00641BED push edx
    W32(c.esp + 0x90u, 0x1u);  // 00641BEE mov dword ptr [esp+0x90], 0x01
    CallAt(c, R32(0x9221C4u), 0x00641BFF);  // 00641BF9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00641BFF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00641C02 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00641C06 mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 00641C08 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00641C11);  // 00641C0C call 0x0011D640
    c.eax = c.esp + 0x14u;  // 00641C11 lea eax, [esp+0x14]
    Push(c, c.esi);  // 00641C15 push esi
    Push(c, c.eax);  // 00641C16 push eax
    CallAt(c, R32(0x922B20u), 0x00641C1D);  // 00641C17 call [0x00922B20]
    c.ecx = R32(c.eax + 0x8u);  // 00641C1D mov ecx, [eax+0x08]
    c.edx = R32(0x921F04u);  // 00641C20 mov edx, [0x00921F04]
    c.ebp = R32(c.eax);  // 00641C26 mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 00641C28 mov ebx, [eax+0x04]
    c.esi = R32(c.edx + 0x7F8u);  // 00641C2B mov esi, [edx+0x7F8]
    Push(c, 0x18u);  // 00641C31 push 0x18
    W32(c.esp + 0x34u, c.ecx);  // 00641C33 mov [esp+0x34], ecx
    CallAt(c, R32(0x922928u), 0x00641C3D);  // 00641C37 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00641C3D add esp, 0x0C
    if (c.eax != 0) {  // 00641C42 jz 0x00641C65
        c.edx = R32(c.esp + 0x28u);  // 00641C44 mov edx, [esp+0x28]
        c.ecx = c.eax + 0xCu;  // 00641C48 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 00641C4B mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x606710u);  // 00641C51 mov dword ptr [eax+0x04], 0x606710
        W32(c.eax + 0x8u, c.esi);  // 00641C58 mov [eax+0x08], esi
        W32(c.ecx, c.ebp);  // 00641C5B mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebx);  // 00641C5D mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.edx);  // 00641C60 mov [ecx+0x08], edx
        goto loc_00641C67;  // 00641C63 jmp 0x00641C67
    }
    c.eax = 0u;  // 00641C65 xor eax, eax
loc_00641C67:
    Push(c, 0x0u);  // 00641C67 push 0x00
    Push(c, c.eax);  // 00641C69 push eax
    Push(c, c.esi);  // 00641C6A push esi
    Push(c, 0x0u);  // 00641C6B push 0x00
    Push(c, 0x0u);  // 00641C6D push 0x00
    Push(c, 0x0u);  // 00641C6F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00641C77);  // 00641C71 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00641C77 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00641C7C add esp, 0x18
    if (c.eax != 0) {  // 00641C81 jz 0x00641C88
        c.ecx = c.eax + 0x4u;  // 00641C83 lea ecx, [eax+0x04]
        goto loc_00641C8A;  // 00641C86 jmp 0x00641C8A
    }
    c.ecx = 0u;  // 00641C88 xor ecx, ecx
loc_00641C8A:
    c.eax = 0x15A0EF0u;  // 00641C8A mov eax, 0x15A0EF0
    Push(c, c.eax);  // 00641C8F push eax
    Push(c, c.ecx);  // 00641C90 push ecx
    c.ecx = R32(c.ecx);  // 00641C91 mov ecx, [ecx]
    c.eax = c.esp;  // 00641C93 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00641C95 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00641C99 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00641CA0);  // 00641C9B call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00641CA0 add esp, 0x04
    c.ecx = c.esp;  // 00641CA3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00641CA5 mov [esp+0x14], esp
    Push(c, 0x8122C0u);  // 00641CA9 push 0x8122C0
    CallAt(c, 0x0011EB50, 0x00641CB3);  // 00641CAE call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00641CB3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00641CB7 push edx
    CallAt(c, 0x001AA3B0, 0x00641CBD);  // 00641CB8 call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 00641CBD mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00641CC3 mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 00641CC9 push eax
    Push(c, c.ecx);  // 00641CCA push ecx
    CallAt(c, R32(0x922618u), 0x00641CD1);  // 00641CCB call [0x00922618]
    c.eax = R32(0x921F04u);  // 00641CD1 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00641CD6 add esp, 0x10
    if (c.eax != 0) {  // 00641CDB jz 0x00641CE2
        c.ecx = c.eax + 0x4u;  // 00641CDD lea ecx, [eax+0x04]
        goto loc_00641CE4;  // 00641CE0 jmp 0x00641CE4
    }
    c.ecx = 0u;  // 00641CE2 xor ecx, ecx
loc_00641CE4:
    c.edx = R32(c.ecx);  // 00641CE4 mov edx, [ecx]
    Push(c, c.ecx);  // 00641CE6 push ecx
    c.eax = c.esp;  // 00641CE7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00641CE9 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00641CED mov [eax], edx
    CallAt(c, 0x00612FA0, 0x00641CF4);  // 00641CEF call 0x00612FA0
    c.eax = R32(0x921F04u);  // 00641CF4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00641CF9 add esp, 0x04
    if (c.eax != 0) {  // 00641CFE jz 0x00641D05
        c.eax = c.eax + 0x4u;  // 00641D00 add eax, 0x04
        goto loc_00641D07;  // 00641D03 jmp 0x00641D07
    }
    c.eax = 0u;  // 00641D05 xor eax, eax
loc_00641D07:
    c.esi = R32(c.eax);  // 00641D07 mov esi, [eax]
    Push(c, 0xCu);  // 00641D09 push 0x0C
    CallAt(c, R32(0x922928u), 0x00641D11);  // 00641D0B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00641D11 add esp, 0x04
    if (c.eax != 0) {  // 00641D16 jz 0x00641D2A
        W32(c.eax, 0x7F5BA0u);  // 00641D18 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x605D20u);  // 00641D1E mov dword ptr [eax+0x04], 0x605D20
        W32(c.eax + 0x8u, c.esi);  // 00641D25 mov [eax+0x08], esi
        goto loc_00641D2C;  // 00641D28 jmp 0x00641D2C
    }
    c.eax = 0u;  // 00641D2A xor eax, eax
loc_00641D2C:
    Push(c, 0x0u);  // 00641D2C push 0x00
    Push(c, c.eax);  // 00641D2E push eax
    Push(c, c.esi);  // 00641D2F push esi
    Push(c, 0x0u);  // 00641D30 push 0x00
    Push(c, 0x0u);  // 00641D32 push 0x00
    Push(c, 0x0u);  // 00641D34 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00641D3C);  // 00641D36 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00641D3C mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00641D41 add esp, 0x18
    if (c.eax != 0) {  // 00641D46 jz 0x00641D4D
        c.eax = c.eax + 0x4u;  // 00641D48 add eax, 0x04
        goto loc_00641D4F;  // 00641D4B jmp 0x00641D4F
    }
    c.eax = 0u;  // 00641D4D xor eax, eax
loc_00641D4F:
    c.esi = R32(c.eax);  // 00641D4F mov esi, [eax]
    Push(c, 0xCu);  // 00641D51 push 0x0C
    CallAt(c, R32(0x922928u), 0x00641D59);  // 00641D53 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00641D59 add esp, 0x04
    if (c.eax != 0) {  // 00641D5E jz 0x00641D72
        W32(c.eax, 0x7F5BA0u);  // 00641D60 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6414B0u);  // 00641D66 mov dword ptr [eax+0x04], 0x6414B0
        W32(c.eax + 0x8u, c.esi);  // 00641D6D mov [eax+0x08], esi
        goto loc_00641D74;  // 00641D70 jmp 0x00641D74
    }
    c.eax = 0u;  // 00641D72 xor eax, eax
loc_00641D74:
    Push(c, 0x0u);  // 00641D74 push 0x00
    Push(c, c.eax);  // 00641D76 push eax
    Push(c, c.esi);  // 00641D77 push esi
    Push(c, 0x0u);  // 00641D78 push 0x00
    Push(c, 0x0u);  // 00641D7A push 0x00
    Push(c, 0x0u);  // 00641D7C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00641D84);  // 00641D7E call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00641D84 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00641D89 add esp, 0x18
    if (c.eax != 0) {  // 00641D8E jz 0x00641D95
        c.eax = c.eax + 0x4u;  // 00641D90 add eax, 0x04
        goto loc_00641D97;  // 00641D93 jmp 0x00641D97
    }
    c.eax = 0u;  // 00641D95 xor eax, eax
loc_00641D97:
    c.esi = R32(c.eax);  // 00641D97 mov esi, [eax]
    Push(c, 0xCu);  // 00641D99 push 0x0C
    CallAt(c, R32(0x922928u), 0x00641DA1);  // 00641D9B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00641DA1 add esp, 0x04
    if (c.eax != 0) {  // 00641DA6 jz 0x00641DBA
        W32(c.eax, 0x7F5BA0u);  // 00641DA8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x633130u);  // 00641DAE mov dword ptr [eax+0x04], 0x633130
        W32(c.eax + 0x8u, c.esi);  // 00641DB5 mov [eax+0x08], esi
        goto loc_00641DBC;  // 00641DB8 jmp 0x00641DBC
    }
    c.eax = 0u;  // 00641DBA xor eax, eax
loc_00641DBC:
    Push(c, 0x0u);  // 00641DBC push 0x00
    Push(c, c.eax);  // 00641DBE push eax
    Push(c, c.esi);  // 00641DBF push esi
    Push(c, 0x0u);  // 00641DC0 push 0x00
    Push(c, 0x0u);  // 00641DC2 push 0x00
    Push(c, 0x0u);  // 00641DC4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00641DCC);  // 00641DC6 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00641DCC mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00641DD1 add esp, 0x18
    if (c.eax != 0) {  // 00641DD6 jz 0x00641DDD
        c.eax = c.eax + 0x4u;  // 00641DD8 add eax, 0x04
        goto loc_00641DDF;  // 00641DDB jmp 0x00641DDF
    }
    c.eax = 0u;  // 00641DDD xor eax, eax
loc_00641DDF:
    c.esi = R32(c.eax);  // 00641DDF mov esi, [eax]
    Push(c, 0xCu);  // 00641DE1 push 0x0C
    CallAt(c, R32(0x922928u), 0x00641DE9);  // 00641DE3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00641DE9 add esp, 0x04
    if (c.eax != 0) {  // 00641DEE jz 0x00641E02
        W32(c.eax, 0x7F5BA0u);  // 00641DF0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62CD60u);  // 00641DF6 mov dword ptr [eax+0x04], 0x62CD60
        W32(c.eax + 0x8u, c.esi);  // 00641DFD mov [eax+0x08], esi
        goto loc_00641E04;  // 00641E00 jmp 0x00641E04
    }
    c.eax = 0u;  // 00641E02 xor eax, eax
loc_00641E04:
    Push(c, 0x0u);  // 00641E04 push 0x00
    Push(c, c.eax);  // 00641E06 push eax
    Push(c, c.esi);  // 00641E07 push esi
    Push(c, 0x0u);  // 00641E08 push 0x00
    Push(c, 0x0u);  // 00641E0A push 0x00
    Push(c, 0x0u);  // 00641E0C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00641E14);  // 00641E0E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00641E14 add esp, 0x18
    Push(c, 0x80E2A0u);  // 00641E17 push 0x80E2A0
    c.ecx = c.esp + 0x14u;  // 00641E1C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00641E25);  // 00641E20 call 0x0011EB50
    Push(c, 0x0u);  // 00641E25 push 0x00
    Push(c, 0x0u);  // 00641E27 push 0x00
    Push(c, 0x0u);  // 00641E29 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00641E2B lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00641E2F push 0xD786B4C
    Push(c, c.eax);  // 00641E34 push eax
    W32(c.esp + 0x90u, 0x2u);  // 00641E35 mov dword ptr [esp+0x90], 0x02
    CallAt(c, R32(0x9221C4u), 0x00641E46);  // 00641E40 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00641E46 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00641E4C mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00641E52 push ecx
    Push(c, c.eax);  // 00641E53 push eax
    CallAt(c, R32(0x92252Cu), 0x00641E5A);  // 00641E54 call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00641E5A add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00641E5D lea ecx, [esp+0x10]
    W32(c.esp + 0x7Cu, c.edi);  // 00641E61 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00641E6A);  // 00641E65 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00641E6A push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00641E74);  // 00641E6F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00641E74 add esp, 0x04
    Push(c, 0x80E27Cu);  // 00641E77 push 0x80E27C
    c.ecx = c.esp + 0x14u;  // 00641E7C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00641E85);  // 00641E80 call 0x0011EB50
    Push(c, 0x0u);  // 00641E85 push 0x00
    Push(c, 0x0u);  // 00641E87 push 0x00
    Push(c, 0x0u);  // 00641E89 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00641E8B lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00641E8F push 0xD786B4C
    Push(c, c.edx);  // 00641E94 push edx
    W32(c.esp + 0x90u, 0x3u);  // 00641E95 mov dword ptr [esp+0x90], 0x03
    CallAt(c, R32(0x9221C4u), 0x00641EA6);  // 00641EA0 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00641EA6 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00641EAC mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00641EB2 push ecx
    Push(c, c.eax);  // 00641EB3 push eax
    CallAt(c, R32(0x92252Cu), 0x00641EBA);  // 00641EB4 call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00641EBA add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00641EBD lea ecx, [esp+0x10]
    W32(c.esp + 0x7Cu, c.edi);  // 00641EC1 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00641ECA);  // 00641EC5 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00641ECA push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00641ED4);  // 00641ECF call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00641ED4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00641ED9 add esp, 0x04
    if (c.eax != 0) {  // 00641EDE jz 0x00641EE5
        c.esi = c.eax + 0x4u;  // 00641EE0 lea esi, [eax+0x04]
        goto loc_00641EE7;  // 00641EE3 jmp 0x00641EE7
    }
    c.esi = 0u;  // 00641EE5 xor esi, esi
loc_00641EE7:
    c.edx = c.esp + 0x10u;  // 00641EE7 lea edx, [esp+0x10]
    Push(c, 0x80E258u);  // 00641EEB push 0x80E258
    Push(c, c.edx);  // 00641EF0 push edx
    CallAt(c, 0x0011D890, 0x00641EF6);  // 00641EF1 call 0x0011D890
    c.eax = R32(c.eax);  // 00641EF6 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00641EF8 mov ecx, [esi]
    Push(c, c.eax);  // 00641EFA push eax
    Push(c, c.ecx);  // 00641EFB push ecx
    CallAt(c, R32(0x9221A4u), 0x00641F02);  // 00641EFC call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00641F02 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00641F0C);  // 00641F07 call 0x0011E4F0
    c.esi = R32(0x921F04u);  // 00641F0C mov esi, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 00641F12 add esp, 0x14
    if (c.esi != 0) {  // 00641F17 jz 0x00641F1E
        c.esi = c.esi + 0x4u;  // 00641F19 add esi, 0x04
        goto loc_00641F20;  // 00641F1C jmp 0x00641F20
    }
    c.esi = 0u;  // 00641F1E xor esi, esi
loc_00641F20:
    c.eax = c.esp + 0x10u;  // 00641F20 lea eax, [esp+0x10]
    Push(c, 0x80E234u);  // 00641F24 push 0x80E234
    Push(c, c.eax);  // 00641F29 push eax
    CallAt(c, 0x0011D890, 0x00641F2F);  // 00641F2A call 0x0011D890
    c.eax = R32(c.eax);  // 00641F2F mov eax, [eax]
    c.ecx = R32(c.esi);  // 00641F31 mov ecx, [esi]
    Push(c, c.eax);  // 00641F33 push eax
    Push(c, c.ecx);  // 00641F34 push ecx
    CallAt(c, R32(0x9221A4u), 0x00641F3B);  // 00641F35 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00641F3B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00641F45);  // 00641F40 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00641F45 add esp, 0x14
    Push(c, 0x80E214u);  // 00641F48 push 0x80E214
    c.ecx = c.esp + 0x14u;  // 00641F4D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00641F56);  // 00641F51 call 0x0011EB50
    Push(c, 0x0u);  // 00641F56 push 0x00
    Push(c, 0x0u);  // 00641F58 push 0x00
    Push(c, 0x0u);  // 00641F5A push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00641F5C lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00641F60 push 0xD786B4C
    Push(c, c.ecx);  // 00641F65 push ecx
    W32(c.esp + 0x90u, 0x4u);  // 00641F66 mov dword ptr [esp+0x90], 0x04
    CallAt(c, R32(0x9221C4u), 0x00641F77);  // 00641F71 call [0x009221C4]
    c.edx = R32(0x921F04u);  // 00641F77 mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x7F8u);  // 00641F7D mov ecx, [edx+0x7F8]
    Push(c, c.ecx);  // 00641F83 push ecx
    Push(c, c.eax);  // 00641F84 push eax
    CallAt(c, R32(0x92252Cu), 0x00641F8B);  // 00641F85 call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00641F8B add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00641F8E lea ecx, [esp+0x10]
    W32(c.esp + 0x7Cu, c.edi);  // 00641F92 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00641F9B);  // 00641F96 call 0x0011D640
    Push(c, 0x3F800000u);  // 00641F9B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00641FA5);  // 00641FA0 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00641FA5 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 00641FAA mov eax, [eax+0x880]
    Push(c, c.eax);  // 00641FB0 push eax
    CallAt(c, R32(0x92250Cu), 0x00641FB7);  // 00641FB1 call [0x0092250C]
    c.esp = c.esp + 0x8u;  // 00641FB7 add esp, 0x08
    Push(c, 0x80EE3Cu);  // 00641FBA push 0x80EE3C
    c.ecx = c.esp + 0x14u;  // 00641FBF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00641FC8);  // 00641FC3 call 0x0011EB50
    Push(c, 0x0u);  // 00641FC8 push 0x00
    Push(c, 0x0u);  // 00641FCA push 0x00
    Push(c, 0x0u);  // 00641FCC push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00641FCE lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00641FD2 push 0xD786B4C
    Push(c, c.ecx);  // 00641FD7 push ecx
    W32(c.esp + 0x90u, 0x5u);  // 00641FD8 mov dword ptr [esp+0x90], 0x05
    CallAt(c, R32(0x9221C4u), 0x00641FE9);  // 00641FE3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00641FE9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00641FEC lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00641FF0 mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 00641FF2 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00641FFB);  // 00641FF6 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00641FFB mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00642000 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 00642006 mov eax, [eax+0x880]
    Push(c, c.ecx);  // 0064200C push ecx
    Push(c, c.eax);  // 0064200D push eax
    CallAt(c, R32(0x92268Cu), 0x00642014);  // 0064200E call [0x0092268C]
    c.edx = c.esp + 0x4Cu;  // 00642014 lea edx, [esp+0x4C]
    Push(c, c.esi);  // 00642018 push esi
    Push(c, c.edx);  // 00642019 push edx
    CallAt(c, R32(0x922BA0u), 0x00642020);  // 0064201A call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00642020 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00642022 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00642026 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00642029 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0064202D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x60u;  // 00642030 lea ecx, [esp+0x60]
    Push(c, c.esi);  // 00642034 push esi
    Push(c, c.ecx);  // 00642035 push ecx
    W32(c.esp + 0x34u, c.eax);  // 00642036 mov [esp+0x34], eax
    CallAt(c, R32(0x922B20u), 0x00642040);  // 0064203A call [0x00922B20]
    c.edx = R32(c.eax);  // 00642040 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00642042 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00642046 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00642049 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064204D mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 00642050 mov eax, [0x00921F04]
    Push(c, 0x1u);  // 00642055 push 0x01
    W32(c.esp + 0x44u, c.edx);  // 00642057 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x880u);  // 0064205B mov eax, [eax+0x880]
    c.ecx = c.esp + 0x30u;  // 00642061 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00642065 push ecx
    c.edx = c.esp + 0x40u;  // 00642066 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0064206A push edx
    Push(c, c.eax);  // 0064206B push eax
    CallAt(c, R32(0x9226F8u), 0x00642072);  // 0064206C call [0x009226F8]
    c.eax = R32(0x921F04u);  // 00642072 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x854u);  // 00642077 mov eax, [eax+0x854]
    Push(c, c.eax);  // 0064207D push eax
    CallAt(c, R32(0x92250Cu), 0x00642084);  // 0064207E call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 00642084 add esp, 0x2C
    Push(c, 0x80EE20u);  // 00642087 push 0x80EE20
    c.ecx = c.esp + 0x14u;  // 0064208C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00642095);  // 00642090 call 0x0011EB50
    Push(c, 0x0u);  // 00642095 push 0x00
    Push(c, 0x0u);  // 00642097 push 0x00
    Push(c, 0x0u);  // 00642099 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0064209B lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064209F push 0xD786B4C
    Push(c, c.ecx);  // 006420A4 push ecx
    W32(c.esp + 0x90u, 0x6u);  // 006420A5 mov dword ptr [esp+0x90], 0x06
    CallAt(c, R32(0x9221C4u), 0x006420B6);  // 006420B0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006420B6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006420B9 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006420BD mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 006420BF mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x006420C8);  // 006420C3 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006420C8 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 006420CD mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x854u);  // 006420D3 mov eax, [eax+0x854]
    Push(c, c.ecx);  // 006420D9 push ecx
    Push(c, c.eax);  // 006420DA push eax
    CallAt(c, R32(0x92268Cu), 0x006420E1);  // 006420DB call [0x0092268C]
    c.edx = c.esp + 0x58u;  // 006420E1 lea edx, [esp+0x58]
    Push(c, c.esi);  // 006420E5 push esi
    Push(c, c.edx);  // 006420E6 push edx
    CallAt(c, R32(0x922BA0u), 0x006420ED);  // 006420E7 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006420ED mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 006420EF mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 006420F3 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 006420F6 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 006420FA mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 006420FD lea ecx, [esp+0x54]
    Push(c, c.esi);  // 00642101 push esi
    Push(c, c.ecx);  // 00642102 push ecx
    W32(c.esp + 0x40u, c.eax);  // 00642103 mov [esp+0x40], eax
    CallAt(c, R32(0x922B20u), 0x0064210D);  // 00642107 call [0x00922B20]
    c.edx = R32(c.eax);  // 0064210D mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0064210F mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00642113 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 00642116 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064211A mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 0064211D mov eax, [0x00921F04]
    Push(c, 0x1u);  // 00642122 push 0x01
    W32(c.esp + 0x38u, c.edx);  // 00642124 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x854u);  // 00642128 mov eax, [eax+0x854]
    c.ecx = c.esp + 0x3Cu;  // 0064212E lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00642132 push ecx
    c.edx = c.esp + 0x34u;  // 00642133 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00642137 push edx
    Push(c, c.eax);  // 00642138 push eax
    CallAt(c, R32(0x9226F8u), 0x0064213F);  // 00642139 call [0x009226F8]
    c.eax = R32(0x921F04u);  // 0064213F mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x960u);  // 00642144 mov eax, [eax+0x960]
    Push(c, c.eax);  // 0064214A push eax
    CallAt(c, R32(0x92250Cu), 0x00642151);  // 0064214B call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 00642151 add esp, 0x2C
    Push(c, 0x80EE04u);  // 00642154 push 0x80EE04
    c.ecx = c.esp + 0x14u;  // 00642159 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00642162);  // 0064215D call 0x0011EB50
    Push(c, 0x0u);  // 00642162 push 0x00
    Push(c, 0x0u);  // 00642164 push 0x00
    W32(c.esp + 0x84u, 0x7u);  // 00642166 mov dword ptr [esp+0x84], 0x07
    Push(c, 0x0u);  // 00642171 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00642173 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00642177 push 0xD786B4C
    Push(c, c.ecx);  // 0064217C push ecx
    CallAt(c, R32(0x9221C4u), 0x00642183);  // 0064217D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00642183 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00642186 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0064218A mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 0064218C mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00642195);  // 00642190 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00642195 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0064219A mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x960u);  // 006421A0 mov eax, [eax+0x960]
    Push(c, c.ecx);  // 006421A6 push ecx
    Push(c, c.eax);  // 006421A7 push eax
    CallAt(c, R32(0x92268Cu), 0x006421AE);  // 006421A8 call [0x0092268C]
    c.edx = c.esp + 0x58u;  // 006421AE lea edx, [esp+0x58]
    Push(c, c.esi);  // 006421B2 push esi
    Push(c, c.edx);  // 006421B3 push edx
    CallAt(c, R32(0x922BA0u), 0x006421BA);  // 006421B4 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006421BA mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 006421BC mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 006421C0 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 006421C3 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 006421C7 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 006421CA lea ecx, [esp+0x54]
    Push(c, c.esi);  // 006421CE push esi
    Push(c, c.ecx);  // 006421CF push ecx
    W32(c.esp + 0x40u, c.eax);  // 006421D0 mov [esp+0x40], eax
    CallAt(c, R32(0x922B20u), 0x006421DA);  // 006421D4 call [0x00922B20]
    c.edx = R32(c.eax);  // 006421DA mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 006421DC mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006421E0 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 006421E3 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 006421E7 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 006421EA mov eax, [0x00921F04]
    Push(c, 0x1u);  // 006421EF push 0x01
    W32(c.esp + 0x38u, c.edx);  // 006421F1 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x960u);  // 006421F5 mov eax, [eax+0x960]
    c.ecx = c.esp + 0x3Cu;  // 006421FB lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006421FF push ecx
    c.edx = c.esp + 0x34u;  // 00642200 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00642204 push edx
    Push(c, c.eax);  // 00642205 push eax
    CallAt(c, R32(0x9226F8u), 0x0064220C);  // 00642206 call [0x009226F8]
    c.eax = R32(0x921F04u);  // 0064220C mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x8B8u);  // 00642211 mov eax, [eax+0x8B8]
    Push(c, c.eax);  // 00642217 push eax
    CallAt(c, R32(0x92250Cu), 0x0064221E);  // 00642218 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 0064221E add esp, 0x2C
    Push(c, 0x80EDE8u);  // 00642221 push 0x80EDE8
    c.ecx = c.esp + 0x14u;  // 00642226 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064222F);  // 0064222A call 0x0011EB50
    Push(c, 0x0u);  // 0064222F push 0x00
    Push(c, 0x0u);  // 00642231 push 0x00
    Push(c, 0x0u);  // 00642233 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00642235 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00642239 push 0xD786B4C
    Push(c, c.ecx);  // 0064223E push ecx
    W32(c.esp + 0x90u, 0x8u);  // 0064223F mov dword ptr [esp+0x90], 0x08
    CallAt(c, R32(0x9221C4u), 0x00642250);  // 0064224A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00642250 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00642253 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00642257 mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 00642259 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00642262);  // 0064225D call 0x0011D640
    c.eax = R32(0x921F04u);  // 00642262 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00642267 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x8B8u);  // 0064226D mov eax, [eax+0x8B8]
    Push(c, c.ecx);  // 00642273 push ecx
    Push(c, c.eax);  // 00642274 push eax
    CallAt(c, R32(0x92268Cu), 0x0064227B);  // 00642275 call [0x0092268C]
    c.edx = c.esp + 0x58u;  // 0064227B lea edx, [esp+0x58]
    Push(c, c.esi);  // 0064227F push esi
    Push(c, c.edx);  // 00642280 push edx
    CallAt(c, R32(0x922BA0u), 0x00642287);  // 00642281 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00642287 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 00642289 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064228D mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00642290 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00642294 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 00642297 lea ecx, [esp+0x54]
    Push(c, c.esi);  // 0064229B push esi
    Push(c, c.ecx);  // 0064229C push ecx
    W32(c.esp + 0x40u, c.eax);  // 0064229D mov [esp+0x40], eax
    CallAt(c, R32(0x922B20u), 0x006422A7);  // 006422A1 call [0x00922B20]
    c.edx = R32(c.eax);  // 006422A7 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 006422A9 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006422AD mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 006422B0 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 006422B4 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 006422B7 mov eax, [0x00921F04]
    Push(c, 0x1u);  // 006422BC push 0x01
    W32(c.esp + 0x38u, c.edx);  // 006422BE mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8B8u);  // 006422C2 mov eax, [eax+0x8B8]
    c.ecx = c.esp + 0x3Cu;  // 006422C8 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006422CC push ecx
    c.edx = c.esp + 0x34u;  // 006422CD lea edx, [esp+0x34]
    Push(c, c.edx);  // 006422D1 push edx
    Push(c, c.eax);  // 006422D2 push eax
    CallAt(c, R32(0x9226F8u), 0x006422D9);  // 006422D3 call [0x009226F8]
    c.eax = R32(0x921F04u);  // 006422D9 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x95Cu);  // 006422DE mov eax, [eax+0x95C]
    Push(c, c.eax);  // 006422E4 push eax
    CallAt(c, R32(0x92250Cu), 0x006422EB);  // 006422E5 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 006422EB add esp, 0x2C
    Push(c, 0x80EDCCu);  // 006422EE push 0x80EDCC
    c.ecx = c.esp + 0x14u;  // 006422F3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006422FC);  // 006422F7 call 0x0011EB50
    Push(c, 0x0u);  // 006422FC push 0x00
    Push(c, 0x0u);  // 006422FE push 0x00
    Push(c, 0x0u);  // 00642300 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00642302 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00642306 push 0xD786B4C
    Push(c, c.ecx);  // 0064230B push ecx
    W32(c.esp + 0x90u, 0x9u);  // 0064230C mov dword ptr [esp+0x90], 0x09
    CallAt(c, R32(0x9221C4u), 0x0064231D);  // 00642317 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064231D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00642320 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00642324 mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 00642326 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x0064232F);  // 0064232A call 0x0011D640
    c.edx = c.esp + 0x5Cu;  // 0064232F lea edx, [esp+0x5C]
    Push(c, c.esi);  // 00642333 push esi
    Push(c, c.edx);  // 00642334 push edx
    CallAt(c, R32(0x922BA0u), 0x0064233B);  // 00642335 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0064233B mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0064233D mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00642341 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 00642344 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00642348 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x70u;  // 0064234B lea ecx, [esp+0x70]
    Push(c, c.esi);  // 0064234F push esi
    Push(c, c.ecx);  // 00642350 push ecx
    W32(c.esp + 0x44u, c.eax);  // 00642351 mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x0064235B);  // 00642355 call [0x00922B20]
    c.edx = R32(c.eax);  // 0064235B mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0064235D mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 00642361 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 00642364 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00642368 mov edx, [eax+0x08]
    Push(c, 0x1u);  // 0064236B push 0x01
    W32(c.esp + 0x54u, c.edx);  // 0064236D mov [esp+0x54], edx
    c.edx = R32(0x921F04u);  // 00642371 mov edx, [0x00921F04]
    c.eax = c.esp + 0x40u;  // 00642377 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0064237B push eax
    c.eax = R32(c.edx + 0x95Cu);  // 0064237C mov eax, [edx+0x95C]
    c.ecx = c.esp + 0x50u;  // 00642382 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00642386 push ecx
    Push(c, c.eax);  // 00642387 push eax
    CallAt(c, R32(0x9226F8u), 0x0064238E);  // 00642388 call [0x009226F8]
    c.ecx = R32(c.esp + 0x94u);  // 0064238E mov ecx, [esp+0x94]
    c.esp = c.esp + 0x20u;  // 00642395 add esp, 0x20
    c.edi = Pop(c);  // 00642398 pop edi
    c.esi = Pop(c);  // 00642399 pop esi
    c.ebp = Pop(c);  // 0064239A pop ebp
    W32(c.fs_base, c.ecx);  // 0064239B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006423A2 pop ebx
    c.esp = c.esp + 0x70u;  // 006423A3 add esp, 0x70
    return Ret(c);  // 006423A6 ret
}

// BroLvl_pianlupo_SkipToEvent5 (00646350): calls BroScr_MusicStopThenPlay, the script interface's GScr_SetCvar ("r_zfar"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev5_skipto_playerstart"), the script interface's ScrEnt_GetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev5_skipto_start1"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev5_skipto_start2"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev5_skipto_start3"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev5_skipto_start4"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetEntArray ("ev5_drone_spawn"), the script interface's Ent_UseBy, Scr_WaitFrames (notify hashes 0xFFFFFFFF, 0x1955BF52, 0xD52CC6B7, 0x5DC0477D, 0x3E99999A); sets to 1 the byte +0x260 of an object it holds (the level object for a notify); threads of BroScr_LetterboxFadeOn, BroLvl_piano_lupo_Event5DroneSpawn; in an SEH frame, its script strings released
void BroLvl_pianlupo_SkipToEvent5(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00646350 push 0xFFFFFFFF
    Push(c, 0x3574D5u);  // 00646352 push 0x3574D5
    c.eax = R32(c.fs_base);  // 00646357 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064635D push eax
    W32(c.fs_base, c.esp);  // 0064635E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00646365 sub esp, 0x38
    c.eax = R32(0x921F04u);  // 00646368 mov eax, [0x00921F04]
    Push(c, c.ebx);  // 0064636D push ebx
    Push(c, c.ebp);  // 0064636E push ebp
    Push(c, c.esi);  // 0064636F push esi
    Push(c, c.edi);  // 00646370 push edi
    Push(c, 0x80DE50u);  // 00646371 push 0x80DE50
    c.ecx = c.esp + 0x14u;  // 00646376 lea ecx, [esp+0x14]
    W8(c.eax + 0x260u, uint8_t(0x1u));  // 0064637A mov byte ptr [eax+0x260], 0x01
    CallAt(c, 0x0011EB50, 0x00646386);  // 00646381 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00646386 lea ecx, [esp+0x10]
    c.ebx = 0u;  // 0064638A xor ebx, ebx
    Push(c, c.ecx);  // 0064638C push ecx
    W32(c.esp + 0x54u, c.ebx);  // 0064638D mov [esp+0x54], ebx
    CallAt(c, 0x00182650, 0x00646396);  // 00646391 call 0x00182650
    c.edi = c.edi | 0xFFFFFFFFu;  // 00646396 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00646399 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0064639C lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 006463A0 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x006463A9);  // 006463A4 call 0x0011D640
    Push(c, 0x83C354u);  // 006463A9 push 0x83C354
    Push(c, 0x83C34Cu);  // 006463AE push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x006463B9);  // 006463B3 call [0x009222E4]
    c.edx = R32(0x921F04u);  // 006463B9 mov edx, [0x00921F04]
    W8(c.edx + 0x8F0u, uint8_t((c.ebx & 0xFF)));  // 006463BF mov byte ptr [edx+0x8F0], bl
    c.eax = R32(0x921F04u);  // 006463C5 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, 0x3u);  // 006463CA mov dword ptr [eax+0x864], 0x03
    c.ecx = R32(0x921F04u);  // 006463D4 mov ecx, [0x00921F04]
    W32(c.ecx + 0x938u, c.ebx);  // 006463DA mov [ecx+0x938], ebx
    c.edx = R32(0x921F04u);  // 006463E0 mov edx, [0x00921F04]
    W32(c.edx + 0x85Cu, c.ebx);  // 006463E6 mov [edx+0x85C], ebx
    c.eax = R32(0x921F04u);  // 006463EC mov eax, [0x00921F04]
    W32(c.eax + 0x91Cu, c.ebx);  // 006463F1 mov [eax+0x91C], ebx
    c.eax = R32(0x921F04u);  // 006463F7 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006463FC add esp, 0x08
    if (c.eax != c.ebx) {  // 00646401 jz 0x00646408
        c.eax = c.eax + 0x4u;  // 00646403 add eax, 0x04
        goto loc_0064640A;  // 00646406 jmp 0x0064640A
    }
    c.eax = 0u;  // 00646408 xor eax, eax
loc_0064640A:
    LoadSS(c, 0, R32(0x83EB20u));  // 0064640A movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00646412 mov esi, [eax]
    Push(c, 0x14u);  // 00646414 push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00646416 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x00646422);  // 0064641C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00646422 add esp, 0x04
    if (c.eax != c.ebx) {  // 00646427 jz 0x00646446
        c.ecx = R32(c.esp + 0x10u);  // 00646429 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 0064642D mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00646433 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 0064643A mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0064643D mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00646440 mov byte ptr [eax+0x10], 0x00
        goto loc_00646448;  // 00646444 jmp 0x00646448
    }
    c.eax = 0u;  // 00646446 xor eax, eax
loc_00646448:
    Push(c, c.ebx);  // 00646448 push ebx
    Push(c, c.eax);  // 00646449 push eax
    Push(c, c.esi);  // 0064644A push esi
    Push(c, c.ebx);  // 0064644B push ebx
    Push(c, c.ebx);  // 0064644C push ebx
    Push(c, c.ebx);  // 0064644D push ebx
    CallAt(c, R32(0x92216Cu), 0x00646454);  // 0064644E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00646454 add esp, 0x18
    Push(c, 0x81271Cu);  // 00646457 push 0x81271C
    c.ecx = c.esp + 0x14u;  // 0064645C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00646465);  // 00646460 call 0x0011EB50
    Push(c, c.ebx);  // 00646465 push ebx
    Push(c, c.ebx);  // 00646466 push ebx
    Push(c, c.ebx);  // 00646467 push ebx
    c.edx = c.esp + 0x1Cu;  // 00646468 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064646C push 0xD786B4C
    Push(c, c.edx);  // 00646471 push edx
    W32(c.esp + 0x64u, 0x1u);  // 00646472 mov dword ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221C4u), 0x00646480);  // 0064647A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00646480 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00646483 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00646487 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 00646489 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00646492);  // 0064648D call 0x0011D640
    c.eax = c.esp + 0x18u;  // 00646492 lea eax, [esp+0x18]
    Push(c, c.esi);  // 00646496 push esi
    Push(c, c.eax);  // 00646497 push eax
    CallAt(c, R32(0x922B20u), 0x0064649E);  // 00646498 call [0x00922B20]
    c.ecx = R32(c.eax + 0x8u);  // 0064649E mov ecx, [eax+0x08]
    c.edx = R32(0x921F04u);  // 006464A1 mov edx, [0x00921F04]
    c.ebp = R32(c.eax);  // 006464A7 mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 006464A9 mov ebx, [eax+0x04]
    c.esi = R32(c.edx + 0x7F8u);  // 006464AC mov esi, [edx+0x7F8]
    Push(c, 0x18u);  // 006464B2 push 0x18
    W32(c.esp + 0x38u, c.ecx);  // 006464B4 mov [esp+0x38], ecx
    CallAt(c, R32(0x922928u), 0x006464BE);  // 006464B8 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 006464BE add esp, 0x0C
    if (c.eax != 0) {  // 006464C3 jz 0x006464E6
        c.edx = R32(c.esp + 0x2Cu);  // 006464C5 mov edx, [esp+0x2C]
        c.ecx = c.eax + 0xCu;  // 006464C9 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 006464CC mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x606710u);  // 006464D2 mov dword ptr [eax+0x04], 0x606710
        W32(c.eax + 0x8u, c.esi);  // 006464D9 mov [eax+0x08], esi
        W32(c.ecx, c.ebp);  // 006464DC mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebx);  // 006464DE mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.edx);  // 006464E1 mov [ecx+0x08], edx
        goto loc_006464E8;  // 006464E4 jmp 0x006464E8
    }
    c.eax = 0u;  // 006464E6 xor eax, eax
loc_006464E8:
    Push(c, 0x0u);  // 006464E8 push 0x00
    Push(c, c.eax);  // 006464EA push eax
    Push(c, c.esi);  // 006464EB push esi
    Push(c, 0x0u);  // 006464EC push 0x00
    Push(c, 0x0u);  // 006464EE push 0x00
    Push(c, 0x0u);  // 006464F0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006464F8);  // 006464F2 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006464F8 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006464FD add esp, 0x18
    if (c.eax != 0) {  // 00646502 jz 0x00646509
        c.ecx = c.eax + 0x4u;  // 00646504 lea ecx, [eax+0x04]
        goto loc_0064650B;  // 00646507 jmp 0x0064650B
    }
    c.ecx = 0u;  // 00646509 xor ecx, ecx
loc_0064650B:
    c.eax = 0x15A0EF0u;  // 0064650B mov eax, 0x15A0EF0
    Push(c, c.eax);  // 00646510 push eax
    Push(c, c.ecx);  // 00646511 push ecx
    c.ecx = R32(c.ecx);  // 00646512 mov ecx, [ecx]
    c.eax = c.esp;  // 00646514 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00646516 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0064651A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00646521);  // 0064651C call 0x0011E570
    c.eax = R32(0x921F04u);  // 00646521 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00646526 add esp, 0x08
    if (c.eax != 0) {  // 0064652B jz 0x00646532
        c.eax = c.eax + 0x4u;  // 0064652D add eax, 0x04
        goto loc_00646534;  // 00646530 jmp 0x00646534
    }
    c.eax = 0u;  // 00646532 xor eax, eax
loc_00646534:
    c.eax = R32(c.eax);  // 00646534 mov eax, [eax]
    Push(c, 0x1955BF52u);  // 00646536 push 0x1955BF52
    Push(c, c.eax);  // 0064653B push eax
    CallAt(c, R32(0x9221A4u), 0x00646542);  // 0064653C call [0x009221A4]
    Push(c, 0x0u);  // 00646542 push 0x00
    CallAt(c, 0x0011E540, 0x00646549);  // 00646544 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00646549 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0064654E add esp, 0x0C
    if (c.eax != 0) {  // 00646553 jz 0x0064655A
        c.eax = c.eax + 0x4u;  // 00646555 add eax, 0x04
        goto loc_0064655C;  // 00646558 jmp 0x0064655C
    }
    c.eax = 0u;  // 0064655A xor eax, eax
loc_0064655C:
    c.eax = R32(c.eax);  // 0064655C mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0064655E push 0xD52CC6B7
    Push(c, c.eax);  // 00646563 push eax
    CallAt(c, R32(0x9221A4u), 0x0064656A);  // 00646564 call [0x009221A4]
    Push(c, 0x0u);  // 0064656A push 0x00
    CallAt(c, 0x0011E540, 0x00646571);  // 0064656C call 0x0011E540
    c.eax = R32(0x921F04u);  // 00646571 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00646576 add esp, 0x0C
    if (c.eax != 0) {  // 0064657B jz 0x00646582
        c.eax = c.eax + 0x4u;  // 0064657D add eax, 0x04
        goto loc_00646584;  // 00646580 jmp 0x00646584
    }
    c.eax = 0u;  // 00646582 xor eax, eax
loc_00646584:
    c.eax = R32(c.eax);  // 00646584 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00646586 push 0xD52CC6B7
    Push(c, c.eax);  // 0064658B push eax
    CallAt(c, R32(0x9221A4u), 0x00646592);  // 0064658C call [0x009221A4]
    Push(c, 0x0u);  // 00646592 push 0x00
    CallAt(c, 0x0011E540, 0x00646599);  // 00646594 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00646599 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0064659E add esp, 0x0C
    if (c.eax != 0) {  // 006465A3 jz 0x006465AA
        c.eax = c.eax + 0x4u;  // 006465A5 add eax, 0x04
        goto loc_006465AC;  // 006465A8 jmp 0x006465AC
    }
    c.eax = 0u;  // 006465AA xor eax, eax
loc_006465AC:
    c.eax = R32(c.eax);  // 006465AC mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 006465AE push 0xD52CC6B7
    Push(c, c.eax);  // 006465B3 push eax
    CallAt(c, R32(0x9221A4u), 0x006465BA);  // 006465B4 call [0x009221A4]
    Push(c, 0x0u);  // 006465BA push 0x00
    CallAt(c, 0x0011E540, 0x006465C1);  // 006465BC call 0x0011E540
    c.eax = R32(0x921F04u);  // 006465C1 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006465C6 add esp, 0x0C
    if (c.eax != 0) {  // 006465CB jz 0x006465D2
        c.eax = c.eax + 0x4u;  // 006465CD add eax, 0x04
        goto loc_006465D4;  // 006465D0 jmp 0x006465D4
    }
    c.eax = 0u;  // 006465D2 xor eax, eax
loc_006465D4:
    c.eax = R32(c.eax);  // 006465D4 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 006465D6 push 0xD52CC6B7
    Push(c, c.eax);  // 006465DB push eax
    CallAt(c, R32(0x9221A4u), 0x006465E2);  // 006465DC call [0x009221A4]
    Push(c, 0x0u);  // 006465E2 push 0x00
    CallAt(c, 0x0011E540, 0x006465E9);  // 006465E4 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006465E9 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006465EE add esp, 0x0C
    if (c.eax != 0) {  // 006465F3 jz 0x006465FA
        c.eax = c.eax + 0x4u;  // 006465F5 add eax, 0x04
        goto loc_006465FC;  // 006465F8 jmp 0x006465FC
    }
    c.eax = 0u;  // 006465FA xor eax, eax
loc_006465FC:
    c.eax = R32(c.eax);  // 006465FC mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 006465FE push 0x5DC0477D
    Push(c, c.eax);  // 00646603 push eax
    CallAt(c, R32(0x9221A4u), 0x0064660A);  // 00646604 call [0x009221A4]
    Push(c, 0x0u);  // 0064660A push 0x00
    CallAt(c, 0x0011E540, 0x00646611);  // 0064660C call 0x0011E540
    c.eax = R32(0x921F04u);  // 00646611 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00646616 add esp, 0x0C
    if (c.eax != 0) {  // 0064661B jz 0x00646622
        c.eax = c.eax + 0x4u;  // 0064661D add eax, 0x04
        goto loc_00646624;  // 00646620 jmp 0x00646624
    }
    c.eax = 0u;  // 00646622 xor eax, eax
loc_00646624:
    c.eax = R32(c.eax);  // 00646624 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00646626 push 0xD52CC6B7
    Push(c, c.eax);  // 0064662B push eax
    CallAt(c, R32(0x9221A4u), 0x00646632);  // 0064662C call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00646632 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00646637 add esp, 0x08
    if (c.eax != 0) {  // 0064663C jz 0x00646643
        c.eax = c.eax + 0x4u;  // 0064663E add eax, 0x04
        goto loc_00646645;  // 00646641 jmp 0x00646645
    }
    c.eax = 0u;  // 00646643 xor eax, eax
loc_00646645:
    c.esi = R32(c.eax);  // 00646645 mov esi, [eax]
    Push(c, 0xCu);  // 00646647 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064664F);  // 00646649 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064664F add esp, 0x04
    if (c.eax != 0) {  // 00646654 jz 0x00646668
        W32(c.eax, 0x7F5BA0u);  // 00646656 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x63B9D0u);  // 0064665C mov dword ptr [eax+0x04], 0x63B9D0
        W32(c.eax + 0x8u, c.esi);  // 00646663 mov [eax+0x08], esi
        goto loc_0064666A;  // 00646666 jmp 0x0064666A
    }
    c.eax = 0u;  // 00646668 xor eax, eax
loc_0064666A:
    Push(c, 0x0u);  // 0064666A push 0x00
    Push(c, c.eax);  // 0064666C push eax
    Push(c, c.esi);  // 0064666D push esi
    Push(c, 0x0u);  // 0064666E push 0x00
    Push(c, 0x0u);  // 00646670 push 0x00
    Push(c, 0x0u);  // 00646672 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064667A);  // 00646674 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064667A mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064667F add esp, 0x18
    if (c.eax != 0) {  // 00646684 jz 0x0064668B
        c.eax = c.eax + 0x4u;  // 00646686 add eax, 0x04
        goto loc_0064668D;  // 00646689 jmp 0x0064668D
    }
    c.eax = 0u;  // 0064668B xor eax, eax
loc_0064668D:
    c.esi = R32(c.eax);  // 0064668D mov esi, [eax]
    Push(c, 0xCu);  // 0064668F push 0x0C
    CallAt(c, R32(0x922928u), 0x00646697);  // 00646691 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00646697 add esp, 0x04
    if (c.eax != 0) {  // 0064669C jz 0x006466B0
        W32(c.eax, 0x7F5BA0u);  // 0064669E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6443D0u);  // 006466A4 mov dword ptr [eax+0x04], 0x6443D0
        W32(c.eax + 0x8u, c.esi);  // 006466AB mov [eax+0x08], esi
        goto loc_006466B2;  // 006466AE jmp 0x006466B2
    }
    c.eax = 0u;  // 006466B0 xor eax, eax
loc_006466B2:
    Push(c, 0x0u);  // 006466B2 push 0x00
    Push(c, c.eax);  // 006466B4 push eax
    Push(c, c.esi);  // 006466B5 push esi
    Push(c, 0x0u);  // 006466B6 push 0x00
    Push(c, 0x0u);  // 006466B8 push 0x00
    Push(c, 0x0u);  // 006466BA push 0x00
    CallAt(c, R32(0x92216Cu), 0x006466C2);  // 006466BC call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006466C2 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006466C7 add esp, 0x18
    if (c.eax != 0) {  // 006466CC jz 0x006466D3
        c.eax = c.eax + 0x4u;  // 006466CE add eax, 0x04
        goto loc_006466D5;  // 006466D1 jmp 0x006466D5
    }
    c.eax = 0u;  // 006466D3 xor eax, eax
loc_006466D5:
    c.esi = R32(c.eax);  // 006466D5 mov esi, [eax]
    Push(c, 0xCu);  // 006466D7 push 0x0C
    CallAt(c, R32(0x922928u), 0x006466DF);  // 006466D9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006466DF add esp, 0x04
    if (c.eax != 0) {  // 006466E4 jz 0x006466F8
        W32(c.eax, 0x7F5BA0u);  // 006466E6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x644400u);  // 006466EC mov dword ptr [eax+0x04], 0x644400
        W32(c.eax + 0x8u, c.esi);  // 006466F3 mov [eax+0x08], esi
        goto loc_006466FA;  // 006466F6 jmp 0x006466FA
    }
    c.eax = 0u;  // 006466F8 xor eax, eax
loc_006466FA:
    Push(c, 0x0u);  // 006466FA push 0x00
    Push(c, c.eax);  // 006466FC push eax
    Push(c, c.esi);  // 006466FD push esi
    Push(c, 0x0u);  // 006466FE push 0x00
    Push(c, 0x0u);  // 00646700 push 0x00
    Push(c, 0x0u);  // 00646702 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064670A);  // 00646704 call [0x0092216C]
    Push(c, 0x0u);  // 0064670A push 0x00
    CallAt(c, 0x0011E540, 0x00646711);  // 0064670C call 0x0011E540
    c.edx = R32(0x921F04u);  // 00646711 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 00646717 mov eax, [edx+0x880]
    Push(c, c.eax);  // 0064671D push eax
    CallAt(c, R32(0x92250Cu), 0x00646724);  // 0064671E call [0x0092250C]
    c.esp = c.esp + 0x20u;  // 00646724 add esp, 0x20
    Push(c, 0x812708u);  // 00646727 push 0x812708
    c.ecx = c.esp + 0x14u;  // 0064672C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00646735);  // 00646730 call 0x0011EB50
    Push(c, 0x0u);  // 00646735 push 0x00
    Push(c, 0x0u);  // 00646737 push 0x00
    Push(c, 0x0u);  // 00646739 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0064673B lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064673F push 0xD786B4C
    Push(c, c.eax);  // 00646744 push eax
    W32(c.esp + 0x64u, 0x2u);  // 00646745 mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221C4u), 0x00646753);  // 0064674D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00646753 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00646756 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0064675A mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 0064675C mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00646765);  // 00646760 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00646765 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0064676A mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 00646770 mov eax, [eax+0x880]
    Push(c, c.ecx);  // 00646776 push ecx
    Push(c, c.eax);  // 00646777 push eax
    CallAt(c, R32(0x92268Cu), 0x0064677E);  // 00646778 call [0x0092268C]
    c.ecx = c.esp + 0x38u;  // 0064677E lea ecx, [esp+0x38]
    Push(c, c.esi);  // 00646782 push esi
    Push(c, c.ecx);  // 00646783 push ecx
    CallAt(c, R32(0x922BA0u), 0x0064678A);  // 00646784 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0064678A mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0064678C mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00646790 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00646793 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00646797 mov edx, [eax+0x08]
    c.eax = c.esp + 0x4Cu;  // 0064679A lea eax, [esp+0x4C]
    Push(c, c.esi);  // 0064679E push esi
    Push(c, c.eax);  // 0064679F push eax
    W32(c.esp + 0x38u, c.edx);  // 006467A0 mov [esp+0x38], edx
    CallAt(c, R32(0x922B20u), 0x006467AA);  // 006467A4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006467AA mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 006467AC mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006467B0 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 006467B3 mov ecx, [0x00921F04]
    W32(c.esp + 0x40u, c.edx);  // 006467B9 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 006467BD mov eax, [eax+0x08]
    Push(c, 0x1u);  // 006467C0 push 0x01
    W32(c.esp + 0x48u, c.eax);  // 006467C2 mov [esp+0x48], eax
    c.eax = R32(c.ecx + 0x880u);  // 006467C6 mov eax, [ecx+0x880]
    c.edx = c.esp + 0x34u;  // 006467CC lea edx, [esp+0x34]
    Push(c, c.edx);  // 006467D0 push edx
    c.ecx = c.esp + 0x44u;  // 006467D1 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006467D5 push ecx
    Push(c, c.eax);  // 006467D6 push eax
    CallAt(c, R32(0x9226F8u), 0x006467DD);  // 006467D7 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 006467DD mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 006467E3 mov eax, [edx+0x854]
    Push(c, c.eax);  // 006467E9 push eax
    CallAt(c, R32(0x92250Cu), 0x006467F0);  // 006467EA call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 006467F0 add esp, 0x2C
    Push(c, 0x8126F4u);  // 006467F3 push 0x8126F4
    c.ecx = c.esp + 0x14u;  // 006467F8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00646801);  // 006467FC call 0x0011EB50
    Push(c, 0x0u);  // 00646801 push 0x00
    Push(c, 0x0u);  // 00646803 push 0x00
    Push(c, 0x0u);  // 00646805 push 0x00
    W32(c.esp + 0x5Cu, 0x3u);  // 00646807 mov dword ptr [esp+0x5C], 0x03
    Push(c, 0xD786B4Cu);  // 0064680F push 0xD786B4C
    c.eax = c.esp + 0x20u;  // 00646814 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00646818 push eax
    CallAt(c, R32(0x9221C4u), 0x0064681F);  // 00646819 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064681F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00646822 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00646826 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 00646828 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00646831);  // 0064682C call 0x0011D640
    c.eax = R32(0x921F04u);  // 00646831 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00646836 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x854u);  // 0064683C mov eax, [eax+0x854]
    Push(c, c.ecx);  // 00646842 push ecx
    Push(c, c.eax);  // 00646843 push eax
    CallAt(c, R32(0x92268Cu), 0x0064684A);  // 00646844 call [0x0092268C]
    c.ecx = c.esp + 0x44u;  // 0064684A lea ecx, [esp+0x44]
    Push(c, c.esi);  // 0064684E push esi
    Push(c, c.ecx);  // 0064684F push ecx
    CallAt(c, R32(0x922BA0u), 0x00646856);  // 00646850 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00646856 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 00646858 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0064685C mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0064685F mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 00646863 mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 00646866 lea eax, [esp+0x40]
    Push(c, c.esi);  // 0064686A push esi
    Push(c, c.eax);  // 0064686B push eax
    W32(c.esp + 0x44u, c.edx);  // 0064686C mov [esp+0x44], edx
    CallAt(c, R32(0x922B20u), 0x00646876);  // 00646870 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00646876 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 00646878 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064687C mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0064687F mov ecx, [0x00921F04]
    W32(c.esp + 0x34u, c.edx);  // 00646885 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00646889 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0064688C push 0x01
    W32(c.esp + 0x3Cu, c.eax);  // 0064688E mov [esp+0x3C], eax
    c.eax = R32(c.ecx + 0x854u);  // 00646892 mov eax, [ecx+0x854]
    c.edx = c.esp + 0x40u;  // 00646898 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0064689C push edx
    c.ecx = c.esp + 0x38u;  // 0064689D lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006468A1 push ecx
    Push(c, c.eax);  // 006468A2 push eax
    CallAt(c, R32(0x9226F8u), 0x006468A9);  // 006468A3 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 006468A9 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 006468AF mov eax, [edx+0x960]
    Push(c, c.eax);  // 006468B5 push eax
    CallAt(c, R32(0x92250Cu), 0x006468BC);  // 006468B6 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 006468BC add esp, 0x2C
    Push(c, 0x8126E0u);  // 006468BF push 0x8126E0
    c.ecx = c.esp + 0x14u;  // 006468C4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006468CD);  // 006468C8 call 0x0011EB50
    Push(c, 0x0u);  // 006468CD push 0x00
    Push(c, 0x0u);  // 006468CF push 0x00
    Push(c, 0x0u);  // 006468D1 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006468D3 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006468D7 push 0xD786B4C
    Push(c, c.eax);  // 006468DC push eax
    W32(c.esp + 0x64u, 0x4u);  // 006468DD mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221C4u), 0x006468EB);  // 006468E5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006468EB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006468EE lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006468F2 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 006468F4 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x006468FD);  // 006468F8 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006468FD mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00646902 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x960u);  // 00646908 mov eax, [eax+0x960]
    Push(c, c.ecx);  // 0064690E push ecx
    Push(c, c.eax);  // 0064690F push eax
    CallAt(c, R32(0x92268Cu), 0x00646916);  // 00646910 call [0x0092268C]
    c.ecx = c.esp + 0x44u;  // 00646916 lea ecx, [esp+0x44]
    Push(c, c.esi);  // 0064691A push esi
    Push(c, c.ecx);  // 0064691B push ecx
    CallAt(c, R32(0x922BA0u), 0x00646922);  // 0064691C call [0x00922BA0]
    c.edx = R32(c.eax);  // 00646922 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 00646924 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 00646928 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0064692B mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064692F mov edx, [eax+0x08]
    W32(c.esp + 0x3Cu, c.edx);  // 00646932 mov [esp+0x3C], edx
    Push(c, c.esi);  // 00646936 push esi
    c.eax = c.esp + 0x44u;  // 00646937 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0064693B push eax
    CallAt(c, R32(0x922B20u), 0x00646942);  // 0064693C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00646942 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 00646944 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 00646948 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0064694B mov ecx, [0x00921F04]
    W32(c.esp + 0x34u, c.edx);  // 00646951 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00646955 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00646958 push 0x01
    W32(c.esp + 0x3Cu, c.eax);  // 0064695A mov [esp+0x3C], eax
    c.eax = R32(c.ecx + 0x960u);  // 0064695E mov eax, [ecx+0x960]
    c.edx = c.esp + 0x40u;  // 00646964 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00646968 push edx
    c.ecx = c.esp + 0x38u;  // 00646969 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0064696D push ecx
    Push(c, c.eax);  // 0064696E push eax
    CallAt(c, R32(0x9226F8u), 0x00646975);  // 0064696F call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00646975 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 0064697B mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 00646981 push eax
    CallAt(c, R32(0x92250Cu), 0x00646988);  // 00646982 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 00646988 add esp, 0x2C
    Push(c, 0x8126CCu);  // 0064698B push 0x8126CC
    c.ecx = c.esp + 0x14u;  // 00646990 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00646999);  // 00646994 call 0x0011EB50
    Push(c, 0x0u);  // 00646999 push 0x00
    Push(c, 0x0u);  // 0064699B push 0x00
    Push(c, 0x0u);  // 0064699D push 0x00
    c.eax = c.esp + 0x1Cu;  // 0064699F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006469A3 push 0xD786B4C
    Push(c, c.eax);  // 006469A8 push eax
    W32(c.esp + 0x64u, 0x5u);  // 006469A9 mov dword ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221C4u), 0x006469B7);  // 006469B1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006469B7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006469BA lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006469BE mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 006469C0 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x006469C9);  // 006469C4 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006469C9 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 006469CE mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x8B8u);  // 006469D4 mov eax, [eax+0x8B8]
    Push(c, c.ecx);  // 006469DA push ecx
    Push(c, c.eax);  // 006469DB push eax
    CallAt(c, R32(0x92268Cu), 0x006469E2);  // 006469DC call [0x0092268C]
    c.ecx = c.esp + 0x44u;  // 006469E2 lea ecx, [esp+0x44]
    Push(c, c.esi);  // 006469E6 push esi
    Push(c, c.ecx);  // 006469E7 push ecx
    CallAt(c, R32(0x922BA0u), 0x006469EE);  // 006469E8 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006469EE mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 006469F0 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 006469F4 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 006469F7 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 006469FB mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 006469FE lea eax, [esp+0x40]
    Push(c, c.esi);  // 00646A02 push esi
    Push(c, c.eax);  // 00646A03 push eax
    W32(c.esp + 0x44u, c.edx);  // 00646A04 mov [esp+0x44], edx
    CallAt(c, R32(0x922B20u), 0x00646A0E);  // 00646A08 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00646A0E mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 00646A10 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 00646A14 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00646A17 mov ecx, [0x00921F04]
    W32(c.esp + 0x34u, c.edx);  // 00646A1D mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00646A21 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00646A24 push 0x01
    W32(c.esp + 0x3Cu, c.eax);  // 00646A26 mov [esp+0x3C], eax
    c.eax = R32(c.ecx + 0x8B8u);  // 00646A2A mov eax, [ecx+0x8B8]
    c.edx = c.esp + 0x40u;  // 00646A30 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00646A34 push edx
    c.ecx = c.esp + 0x38u;  // 00646A35 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00646A39 push ecx
    Push(c, c.eax);  // 00646A3A push eax
    CallAt(c, R32(0x9226F8u), 0x00646A41);  // 00646A3B call [0x009226F8]
    c.eax = R32(0x921F04u);  // 00646A41 mov eax, [0x00921F04]
    c.esp = c.esp + 0x28u;  // 00646A46 add esp, 0x28
    if (c.eax != 0) {  // 00646A4B jz 0x00646A52
        c.eax = c.eax + 0x4u;  // 00646A4D add eax, 0x04
        goto loc_00646A54;  // 00646A50 jmp 0x00646A54
    }
    c.eax = 0u;  // 00646A52 xor eax, eax
loc_00646A54:
    c.esi = R32(c.eax);  // 00646A54 mov esi, [eax]
    Push(c, 0xCu);  // 00646A56 push 0x0C
    CallAt(c, R32(0x922928u), 0x00646A5E);  // 00646A58 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00646A5E add esp, 0x04
    if (c.eax != 0) {  // 00646A63 jz 0x00646A77
        W32(c.eax, 0x7F5BA0u);  // 00646A65 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6360E0u);  // 00646A6B mov dword ptr [eax+0x04], 0x6360E0
        W32(c.eax + 0x8u, c.esi);  // 00646A72 mov [eax+0x08], esi
        goto loc_00646A79;  // 00646A75 jmp 0x00646A79
    }
    c.eax = 0u;  // 00646A77 xor eax, eax
loc_00646A79:
    Push(c, 0x0u);  // 00646A79 push 0x00
    Push(c, c.eax);  // 00646A7B push eax
    Push(c, c.esi);  // 00646A7C push esi
    Push(c, 0x0u);  // 00646A7D push 0x00
    Push(c, 0x0u);  // 00646A7F push 0x00
    Push(c, 0x0u);  // 00646A81 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00646A89);  // 00646A83 call [0x0092216C]
    Push(c, 0x3E99999Au);  // 00646A89 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x00646A93);  // 00646A8E call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00646A93 add esp, 0x1C
    Push(c, 0x811614u);  // 00646A96 push 0x811614
    c.ecx = c.esp + 0x18u;  // 00646A9B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00646AA4);  // 00646A9F call 0x0011EB50
    Push(c, 0x0u);  // 00646AA4 push 0x00
    Push(c, 0x0u);  // 00646AA6 push 0x00
    Push(c, 0x0u);  // 00646AA8 push 0x00
    c.edx = c.esp + 0x20u;  // 00646AAA lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00646AAE push 0xD786B4C
    Push(c, c.edx);  // 00646AB3 push edx
    W32(c.esp + 0x64u, 0x6u);  // 00646AB4 mov dword ptr [esp+0x64], 0x06
    CallAt(c, R32(0x9221C4u), 0x00646AC2);  // 00646ABC call [0x009221C4]
    c.ecx = R32(0x921F18u);  // 00646AC2 mov ecx, [0x00921F18]
    Push(c, c.ecx);  // 00646AC8 push ecx
    Push(c, c.eax);  // 00646AC9 push eax
    CallAt(c, R32(0x92252Cu), 0x00646AD0);  // 00646ACA call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00646AD0 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 00646AD3 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.edi);  // 00646AD7 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00646AE0);  // 00646ADB call 0x0011D640
    c.edx = R32(0x921F04u);  // 00646AE0 mov edx, [0x00921F04]
    Push(c, 0x0u);  // 00646AE6 push 0x00
    W8(c.edx + 0x260u, uint8_t(0x0u));  // 00646AE8 mov byte ptr [edx+0x260], 0x00
    CallAt(c, 0x0011E540, 0x00646AF4);  // 00646AEF call 0x0011E540
    c.ecx = R32(c.esp + 0x4Cu);  // 00646AF4 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x4u;  // 00646AF8 add esp, 0x04
    c.edi = Pop(c);  // 00646AFB pop edi
    c.esi = Pop(c);  // 00646AFC pop esi
    c.ebp = Pop(c);  // 00646AFD pop ebp
    W32(c.fs_base, c.ecx);  // 00646AFE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00646B05 pop ebx
    c.esp = c.esp + 0x44u;  // 00646B06 add esp, 0x44
    return Ret(c);  // 00646B09 ret
}

// BroLvl_pianlupo_Start_lupo_BinocularArtillery (00648F50): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName, PtrVector_Assign_PROLOGUE_45C270, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's ScrIface_Alloc, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, ScrCall_ScrEnt_GetTarget, DynArray_Resize, ScrCall_ScrEnt_GetTarget, Scr_GetEntArray, DynArray_Resize, ScrObj_GetString_B18, DynArray_Resize ("trigger_multiple"), DynArray_Resize, ScrObj_GetString_B18, DynArray_Resize ("script_origin"), DynArray_Resize (2 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, PtrVector_Assign_PROLOGUE_45C270, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, PtrVector_Assign_PROLOGUE_45C270, Scr_Free (4 times); sets to 1 the byte +0x70 of an object it holds (the level object for a notify); threads of BroLvl_piano_lupo_BinocularArtillery; in an SEH frame, its script strings released
void BroLvl_pianlupo_Start_lupo_BinocularArtillery(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00648F50 push 0xFFFFFFFF
    Push(c, 0x3576B5u);  // 00648F52 push 0x3576B5
    c.eax = R32(c.fs_base);  // 00648F57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00648F5D push eax
    W32(c.fs_base, c.esp);  // 00648F5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00648F65 sub esp, 0x58
    Push(c, c.ebx);  // 00648F68 push ebx
    Push(c, c.ebp);  // 00648F69 push ebp
    Push(c, c.esi);  // 00648F6A push esi
    Push(c, c.edi);  // 00648F6B push edi
    c.eax = R32(0x921F04u);  // 00648F6C mov eax, [0x00921F04]
    W8(c.eax + 0x884u, uint8_t(0x0u));  // 00648F71 mov byte ptr [eax+0x884], 0x00
    c.ecx = R32(0x921F04u);  // 00648F78 mov ecx, [0x00921F04]
    W8(c.ecx + 0x8E8u, uint8_t(0x0u));  // 00648F7E mov byte ptr [ecx+0x8E8], 0x00
    c.eax = R32(0x921F04u);  // 00648F85 mov eax, [0x00921F04]
    c.edi = 0u;  // 00648F8A xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x70u, 0x2u);  // 00648F8E mov dword ptr [esp+0x70], 0x02
    if (ua != ub) {  // 00648F96 jz 0x00648F9D
        c.eax = c.eax + 0x4u;  // 00648F98 add eax, 0x04
        goto loc_00648F9F;  // 00648F9B jmp 0x00648F9F
    }
    c.eax = 0u;  // 00648F9D xor eax, eax
loc_00648F9F:
    c.esi = R32(c.eax);  // 00648F9F mov esi, [eax]
    Push(c, 0xCu);  // 00648FA1 push 0x0C
    CallAt(c, R32(0x922928u), 0x00648FA9);  // 00648FA3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00648FA9 add esp, 0x04
    if (c.eax != c.edi) {  // 00648FAE jz 0x00648FC2
        W32(c.eax, 0x7F5BA0u);  // 00648FB0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6085D0u);  // 00648FB6 mov dword ptr [eax+0x04], 0x6085D0
        W32(c.eax + 0x8u, c.esi);  // 00648FBD mov [eax+0x08], esi
        goto loc_00648FC4;  // 00648FC0 jmp 0x00648FC4
    }
    c.eax = 0u;  // 00648FC2 xor eax, eax
loc_00648FC4:
    Push(c, c.edi);  // 00648FC4 push edi
    Push(c, c.eax);  // 00648FC5 push eax
    Push(c, c.esi);  // 00648FC6 push esi
    Push(c, c.edi);  // 00648FC7 push edi
    Push(c, c.edi);  // 00648FC8 push edi
    Push(c, c.edi);  // 00648FC9 push edi
    CallAt(c, R32(0x92216Cu), 0x00648FD0);  // 00648FCA call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00648FD0 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00648FD5 add esp, 0x18
    if (c.eax != c.edi) {  // 00648FDA jz 0x00648FE1
        c.eax = c.eax + 0x4u;  // 00648FDC add eax, 0x04
        goto loc_00648FE3;  // 00648FDF jmp 0x00648FE3
    }
    c.eax = 0u;  // 00648FE1 xor eax, eax
loc_00648FE3:
    c.esi = R32(c.eax);  // 00648FE3 mov esi, [eax]
    Push(c, 0xCu);  // 00648FE5 push 0x0C
    CallAt(c, R32(0x922928u), 0x00648FED);  // 00648FE7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00648FED add esp, 0x04
    if (c.eax != c.edi) {  // 00648FF2 jz 0x00649006
        W32(c.eax, 0x7F5BA0u);  // 00648FF4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x611F10u);  // 00648FFA mov dword ptr [eax+0x04], 0x611F10
        W32(c.eax + 0x8u, c.esi);  // 00649001 mov [eax+0x08], esi
        goto loc_00649008;  // 00649004 jmp 0x00649008
    }
    c.eax = 0u;  // 00649006 xor eax, eax
loc_00649008:
    Push(c, c.edi);  // 00649008 push edi
    Push(c, c.eax);  // 00649009 push eax
    Push(c, c.esi);  // 0064900A push esi
    Push(c, c.edi);  // 0064900B push edi
    Push(c, c.edi);  // 0064900C push edi
    Push(c, c.edi);  // 0064900D push edi
    CallAt(c, R32(0x92216Cu), 0x00649014);  // 0064900E call [0x0092216C]
    c.ecx = R32(c.esp + 0xA0u);  // 00649014 mov ecx, [esp+0xA0]
    c.esp = c.esp + 0x18u;  // 0064901B add esp, 0x18
    if (c.ecx == c.edi) goto loc_00649045;  // 00649020 jz 0x00649045
    c.eax = R32(0x921F04u);  // 00649022 mov eax, [0x00921F04]
    if (c.eax != c.edi) {  // 00649029 jz 0x00649030
        c.eax = c.eax + 0x4u;  // 0064902B add eax, 0x04
        goto loc_00649032;  // 0064902E jmp 0x00649032
    }
    c.eax = 0u;  // 00649030 xor eax, eax
loc_00649032:
    c.eax = R32(c.eax);  // 00649032 mov eax, [eax]
    c.ecx = c.ecx + 0x6u;  // 00649034 add ecx, 0x06
    Push(c, c.ecx);  // 00649037 push ecx
    Push(c, c.ecx);  // 00649038 push ecx
    c.ecx = c.esp;  // 00649039 mov ecx, esp
    W32(c.ecx, c.eax);  // 0064903B mov [ecx], eax
    CallAt(c, 0x0011E750, 0x00649042);  // 0064903D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00649042 add esp, 0x08
loc_00649045:
    W32(c.esp + 0x2Cu, c.edi);  // 00649045 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 00649049 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 0064904D mov [esp+0x34], edi
    c.ecx = 0u;  // 00649051 xor ecx, ecx
    W32(c.esp + 0x38u, c.ecx);  // 00649053 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edi);  // 00649057 mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 0064905B mov [esp+0x40], edi
    c.edx = R32(0x921F04u);  // 0064905F mov edx, [0x00921F04]
    c.eax = R32(c.esp + 0x98u);  // 00649065 mov eax, [esp+0x98]
    W32(c.edx + 0x870u, c.edi);  // 0064906C mov [edx+0x870], edi
    ua = c.eax; ub = R32(0x922EC0u);
    W32(c.esp + 0x14u, c.edi);  // 00649078 mov [esp+0x14], edi
    if (ua == ub) {  // 0064907C jnz 0x0064908F
        c.eax = R32(0x921F04u);  // 0064907E mov eax, [0x00921F04]
        W32(c.eax + 0x9B4u, 0x1u);  // 00649083 mov dword ptr [eax+0x9B4], 0x01
        goto loc_0064909B;  // 0064908D jmp 0x0064909B
    }
    c.edx = R32(0x921F04u);  // 0064908F mov edx, [0x00921F04]
    W32(c.edx + 0x9B4u, c.eax);  // 00649095 mov [edx+0x9B4], eax
loc_0064909B:
    c.esi = R32(c.esp + 0x84u);  // 0064909B mov esi, [esp+0x84]
    c.eax = 0u;  // 006490A2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.edi)) ? 1u : 0u);  // 006490A6 setnle al
    if (c.eax == c.edi) goto loc_006496DC;  // 006490AB jz 0x006496DC
    W32(c.esp + 0x44u, c.edi);  // 006490B1 mov [esp+0x44], edi
    W32(c.esp + 0x48u, c.edi);  // 006490B5 mov [esp+0x48], edi
    W32(c.esp + 0x4Cu, c.edi);  // 006490B9 mov [esp+0x4C], edi
    W32(c.esp + 0x98u, c.edi);  // 006490BD mov [esp+0x98], edi
    c.edi = 0x4u;  // 006490C4 mov edi, 0x04
    W32(c.esp + 0x18u, c.edi);  // 006490C9 mov [esp+0x18], edi
    c.ecx = c.ecx;  // 006490CD lea ecx, [ecx]
loc_006490D0:
    c.eax = c.esp + 0x44u;  // 006490D0 lea eax, [esp+0x44]
    Push(c, c.eax);  // 006490D4 push eax
    c.ecx = c.esp + 0x3Cu;  // 006490D5 lea ecx, [esp+0x3C]
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 006490D9 mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0045C270, 0x006490E3);  // 006490DE call 0x0045C270
    c.ecx = R32(c.esp + 0x84u);  // 006490E3 mov ecx, [esp+0x84]
    c.eax = c.edi - 0x4u;  // 006490EA lea eax, [edi-0x04]
    ua = c.eax; ub = c.ecx;
    W8(c.esp + 0x70u, uint8_t(0x4u));  // 006490EF mov byte ptr [esp+0x70], 0x04
    if (ua < ub) {  // 006490F4 jnb 0x00649106
        c.ebx = R32(c.esp + 0x98u);  // 006490F6 mov ebx, [esp+0x98]
        c.ecx = R32(c.esp + 0x7Cu);  // 006490FD mov ecx, [esp+0x7C]
        c.ebp = c.ebx + c.ecx * 1;  // 00649101 lea ebp, [ebx+ecx*1]
        goto loc_00649125;  // 00649104 jmp 0x00649125
    }
    Push(c, c.edi);  // 00649106 push edi
    c.edx = c.edi - 0x3u;  // 00649107 lea edx, [edi-0x03]
    Push(c, c.edx);  // 0064910A push edx
    c.ecx = c.esp + 0x84u;  // 0064910B lea ecx, [esp+0x84]
    CallAt(c, 0x00015A90, 0x00649117);  // 00649112 call 0x00015A90
    c.ebx = R32(c.esp + 0x98u);  // 00649117 mov ebx, [esp+0x98]
    c.eax = R32(c.esp + 0x7Cu);  // 0064911E mov eax, [esp+0x7C]
    c.ebp = c.ebx + c.eax * 1;  // 00649122 lea ebp, [ebx+eax*1]
loc_00649125:
    c.eax = R32(c.ebp);  // 00649125 mov eax, [ebp]
    Push(c, c.eax);  // 00649128 push eax
    W32(c.esp + 0x14u, c.ebp);  // 00649129 mov [esp+0x14], ebp
    CallAt(c, 0x0011DB20, 0x00649132);  // 0064912D call 0x0011DB20
    c.esi = c.eax;  // 00649132 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00649134 add esp, 0x04
    if (c.esi == 0) {  // 00649139 jnz 0x00649140
        c.esi = 0x922E94u;  // 0064913B mov esi, 0x922E94
    }
    Push(c, 0x3B40C4u);  // 00649140 push 0x3B40C4
    c.ecx = c.esi;  // 00649145 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0064914C);  // 00649147 call 0x0011DB70
    if (c.eax == 0) {  // 0064914E jnz 0x00649162
        c.eax = R32(0x922EC0u);  // 00649150 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00649155 push eax
        Push(c, 0x3B40C4u);  // 00649156 push 0x3B40C4
        c.ecx = c.esi;  // 0064915B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00649162);  // 0064915D call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x84u);  // 00649162 mov ecx, [esp+0x84]
    W32(c.eax, 0x0u);  // 00649169 mov dword ptr [eax], 0x00
    c.eax = c.edi - 0x4u;  // 0064916F lea eax, [edi-0x04]
    if (c.eax >= c.ecx) {  // 00649174 jb 0x00649192
        Push(c, c.edi);  // 00649176 push edi
        c.ecx = c.edi - 0x3u;  // 00649177 lea ecx, [edi-0x03]
        Push(c, c.ecx);  // 0064917A push ecx
        c.ecx = c.esp + 0x84u;  // 0064917B lea ecx, [esp+0x84]
        CallAt(c, 0x00015A90, 0x00649187);  // 00649182 call 0x00015A90
        c.edx = R32(c.esp + 0x7Cu);  // 00649187 mov edx, [esp+0x7C]
        c.ebp = c.ebx + c.edx * 1;  // 0064918B lea ebp, [ebx+edx*1]
        W32(c.esp + 0x10u, c.ebp);  // 0064918E mov [esp+0x10], ebp
    }
    c.eax = R32(c.ebp);  // 00649192 mov eax, [ebp]
    Push(c, c.eax);  // 00649195 push eax
    CallAt(c, 0x0011DB20, 0x0064919B);  // 00649196 call 0x0011DB20
    c.esi = c.eax;  // 0064919B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0064919D add esp, 0x04
    if (c.esi == 0) {  // 006491A2 jnz 0x006491A9
        c.esi = 0x922E94u;  // 006491A4 mov esi, 0x922E94
    }
    Push(c, 0x28E36D6u);  // 006491A9 push 0x28E36D6
    c.ecx = c.esi;  // 006491AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006491B5);  // 006491B0 call 0x0011DB70
    if (c.eax == 0) {  // 006491B7 jnz 0x006491CB
        c.eax = R32(0x922EC0u);  // 006491B9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006491BE push eax
        Push(c, 0x28E36D6u);  // 006491BF push 0x28E36D6
        c.ecx = c.esi;  // 006491C4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006491CB);  // 006491C6 call 0x0011EA10
    }
    c.ecx = c.edi - 0x1u;  // 006491CB lea ecx, [edi-0x01]
    W32(c.eax, c.ecx);  // 006491CE mov [eax], ecx
    c.eax = R32(c.esp + 0xA0u);  // 006491D0 mov eax, [esp+0xA0]
    if (c.eax == 0x1u) {  // 006491DA jnz 0x0064922A
        c.ecx = R32(c.esp + 0x84u);  // 006491DC mov ecx, [esp+0x84]
        c.eax = c.edi - 0x4u;  // 006491E3 lea eax, [edi-0x04]
        if (c.eax >= c.ecx) {  // 006491E8 jb 0x00649206
            Push(c, c.edi);  // 006491EA push edi
            c.edx = c.edi - 0x3u;  // 006491EB lea edx, [edi-0x03]
            Push(c, c.edx);  // 006491EE push edx
            c.ecx = c.esp + 0x84u;  // 006491EF lea ecx, [esp+0x84]
            CallAt(c, 0x00015A90, 0x006491FB);  // 006491F6 call 0x00015A90
            c.eax = R32(c.esp + 0x7Cu);  // 006491FB mov eax, [esp+0x7C]
            c.ebp = c.ebx + c.eax * 1;  // 006491FF lea ebp, [ebx+eax*1]
            W32(c.esp + 0x10u, c.ebp);  // 00649202 mov [esp+0x10], ebp
        }
        c.esi = R32(c.ebp);  // 00649206 mov esi, [ebp]
        Push(c, 0xCu);  // 00649209 push 0x0C
        CallAt(c, R32(0x922928u), 0x00649211);  // 0064920B call [0x00922928]
        c.esp = c.esp + 0x4u;  // 00649211 add esp, 0x04
        if (c.eax == 0) goto loc_0064927D;  // 00649216 jz 0x0064927D
        W32(c.eax, 0x7F5BA0u);  // 00649218 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x619BF0u);  // 0064921E mov dword ptr [eax+0x04], 0x619BF0
        W32(c.eax + 0x8u, c.esi);  // 00649225 mov [eax+0x08], esi
        goto loc_0064927F;  // 00649228 jmp 0x0064927F
    }
    if (c.eax != 0x2u) goto loc_00649292;  // 0064922D jnz 0x00649292
    c.ecx = R32(c.esp + 0x84u);  // 0064922F mov ecx, [esp+0x84]
    c.eax = c.edi - 0x4u;  // 00649236 lea eax, [edi-0x04]
    if (c.eax >= c.ecx) {  // 0064923B jb 0x00649259
        Push(c, c.edi);  // 0064923D push edi
        c.ecx = c.edi - 0x3u;  // 0064923E lea ecx, [edi-0x03]
        Push(c, c.ecx);  // 00649241 push ecx
        c.ecx = c.esp + 0x84u;  // 00649242 lea ecx, [esp+0x84]
        CallAt(c, 0x00015A90, 0x0064924E);  // 00649249 call 0x00015A90
        c.edx = R32(c.esp + 0x7Cu);  // 0064924E mov edx, [esp+0x7C]
        c.ebp = c.ebx + c.edx * 1;  // 00649252 lea ebp, [ebx+edx*1]
        W32(c.esp + 0x10u, c.ebp);  // 00649255 mov [esp+0x10], ebp
    }
    c.esi = R32(c.ebp);  // 00649259 mov esi, [ebp]
    Push(c, 0xCu);  // 0064925C push 0x0C
    CallAt(c, R32(0x922928u), 0x00649264);  // 0064925E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00649264 add esp, 0x04
    if (c.eax == 0) goto loc_0064927D;  // 00649269 jz 0x0064927D
    W32(c.eax, 0x7F5BA0u);  // 0064926B mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x61A010u);  // 00649271 mov dword ptr [eax+0x04], 0x61A010
    W32(c.eax + 0x8u, c.esi);  // 00649278 mov [eax+0x08], esi
    goto loc_0064927F;  // 0064927B jmp 0x0064927F
loc_0064927D:
    c.eax = 0u;  // 0064927D xor eax, eax
loc_0064927F:
    Push(c, 0x0u);  // 0064927F push 0x00
    Push(c, c.eax);  // 00649281 push eax
    Push(c, c.esi);  // 00649282 push esi
    Push(c, 0x0u);  // 00649283 push 0x00
    Push(c, 0x0u);  // 00649285 push 0x00
    Push(c, 0x0u);  // 00649287 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064928F);  // 00649289 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064928F add esp, 0x18
loc_00649292:
    c.ecx = R32(c.esp + 0x84u);  // 00649292 mov ecx, [esp+0x84]
    c.eax = c.edi - 0x4u;  // 00649299 lea eax, [edi-0x04]
    if (c.eax >= c.ecx) {  // 0064929E jb 0x006492BC
        Push(c, c.edi);  // 006492A0 push edi
        c.eax = c.edi - 0x3u;  // 006492A1 lea eax, [edi-0x03]
        Push(c, c.eax);  // 006492A4 push eax
        c.ecx = c.esp + 0x84u;  // 006492A5 lea ecx, [esp+0x84]
        CallAt(c, 0x00015A90, 0x006492B1);  // 006492AC call 0x00015A90
        c.ecx = R32(c.esp + 0x7Cu);  // 006492B1 mov ecx, [esp+0x7C]
        c.ebp = c.ebx + c.ecx * 1;  // 006492B5 lea ebp, [ebx+ecx*1]
        W32(c.esp + 0x10u, c.ebp);  // 006492B8 mov [esp+0x10], ebp
    }
    c.edx = c.esp + 0x1Cu;  // 006492BC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006492C0 push edx
    c.ecx = c.ebp;  // 006492C1 mov ecx, ebp
    CallAt(c, 0x00119E50, 0x006492C8);  // 006492C3 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x1Cu;  // 006492CB lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006492CF setnz bl
    CallAt(c, 0x0011D640, 0x006492D7);  // 006492D2 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006495A2;  // 006492D9 jz 0x006495A2
    c.ecx = R32(c.esp + 0x84u);  // 006492DF mov ecx, [esp+0x84]
    c.eax = c.edi - 0x4u;  // 006492E6 lea eax, [edi-0x04]
    if (c.eax >= c.ecx) {  // 006492EB jb 0x00649310
        Push(c, c.edi);  // 006492ED push edi
        c.eax = c.edi - 0x3u;  // 006492EE lea eax, [edi-0x03]
        Push(c, c.eax);  // 006492F1 push eax
        c.ecx = c.esp + 0x84u;  // 006492F2 lea ecx, [esp+0x84]
        CallAt(c, 0x00015A90, 0x006492FE);  // 006492F9 call 0x00015A90
        c.ecx = R32(c.esp + 0x7Cu);  // 006492FE mov ecx, [esp+0x7C]
        c.edx = R32(c.esp + 0x98u);  // 00649302 mov edx, [esp+0x98]
        c.ebp = c.edx + c.ecx * 1;  // 00649309 lea ebp, [edx+ecx*1]
        W32(c.esp + 0x10u, c.ebp);  // 0064930C mov [esp+0x10], ebp
    }
    c.eax = c.esp + 0x20u;  // 00649310 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00649314 push eax
    c.ecx = c.ebp;  // 00649315 mov ecx, ebp
    CallAt(c, 0x00119E50, 0x0064931C);  // 00649317 call 0x00119E50
    Push(c, 0x0u);  // 0064931C push 0x00
    c.edx = c.esp + 0x30u;  // 0064931E lea edx, [esp+0x30]
    Push(c, c.edx);  // 00649322 push edx
    c.ecx = 0xD786B4Cu;  // 00649323 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 00649328 push ecx
    Push(c, c.eax);  // 00649329 push eax
    W8(c.esp + 0x80u, uint8_t(0x6u));  // 0064932A mov byte ptr [esp+0x80], 0x06
    CallAt(c, 0x0011F5D0, 0x00649337);  // 00649332 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00649337 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 0064933A lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t(0x4u));  // 0064933E mov byte ptr [esp+0x70], 0x04
    CallAt(c, 0x0011D640, 0x00649348);  // 00649343 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 00649348 mov ecx, [esp+0x34]
    c.eax = 0u;  // 0064934C xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00649350 setnle al
    if (c.eax == 0) goto loc_006494B0;  // 00649355 jz 0x006494B0
    c.edi = 0u;  // 0064935B xor edi, edi
    c.esi = 0x1u;  // 0064935D mov esi, 0x01
loc_00649362:
    c.eax = c.esi - 0x1u;  // 00649362 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00649367 jnb 0x00649372
        c.eax = R32(c.esp + 0x2Cu);  // 00649369 mov eax, [esp+0x2C]
        c.ecx = c.edi + c.eax * 1;  // 0064936D lea ecx, [edi+eax*1]
        goto loc_00649387;  // 00649370 jmp 0x00649387
    }
    c.ecx = c.esi + 0x3u;  // 00649372 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00649375 push ecx
    Push(c, c.esi);  // 00649376 push esi
    c.ecx = c.esp + 0x34u;  // 00649377 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00649380);  // 0064937B call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 00649380 mov edx, [esp+0x2C]
    c.ecx = c.edi + c.edx * 1;  // 00649384 lea ecx, [edi+edx*1]
loc_00649387:
    c.eax = c.esp + 0x24u;  // 00649387 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0064938B push eax
    CallAt(c, 0x00119D00, 0x00649391);  // 0064938C call 0x00119D00
    Push(c, 0x832270u);  // 00649391 push 0x832270
    Push(c, c.eax);  // 00649396 push eax
    W8(c.esp + 0x78u, uint8_t(0x7u));  // 00649397 mov byte ptr [esp+0x78], 0x07
    CallAt(c, 0x0011D7C0, 0x006493A1);  // 0064939C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006493A1 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 006493A4 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006493A8 mov bl, al
    W8(c.esp + 0x70u, uint8_t(0x4u));  // 006493AA mov byte ptr [esp+0x70], 0x04
    CallAt(c, 0x0011D640, 0x006493B4);  // 006493AF call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = R32(c.esp + 0x34u);  // 006493B6 mov ecx, [esp+0x34]
    c.eax = c.esi - 0x1u;  // 006493BA lea eax, [esi-0x01]
    if (ua != 0) {  // 006493BD jz 0x006493F5
        if (c.eax < c.ecx) {  // 006493C1 jnb 0x006493D5
            c.ecx = R32(c.esp + 0x2Cu);  // 006493C3 mov ecx, [esp+0x2C]
            c.eax = c.edi + c.ecx * 1;  // 006493C7 lea eax, [edi+ecx*1]
            c.ecx = R32(c.eax);  // 006493CA mov ecx, [eax]
            W32(c.esp + 0x14u, c.ecx);  // 006493CC mov [esp+0x14], ecx
            goto loc_00649492;  // 006493D0 jmp 0x00649492
        }
        c.edx = c.esi + 0x3u;  // 006493D5 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006493D8 push edx
        Push(c, c.esi);  // 006493D9 push esi
        c.ecx = c.esp + 0x34u;  // 006493DA lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x006493E3);  // 006493DE call 0x00015A90
        c.eax = R32(c.esp + 0x2Cu);  // 006493E3 mov eax, [esp+0x2C]
        c.ecx = R32(c.eax + c.edi * 1);  // 006493E7 mov ecx, [eax+edi*1]
        c.eax = c.eax + c.edi;  // 006493EA add eax, edi
        W32(c.esp + 0x14u, c.ecx);  // 006493EC mov [esp+0x14], ecx
        goto loc_00649492;  // 006493F0 jmp 0x00649492
    }
    if (c.eax < c.ecx) {  // 006493F7 jnb 0x00649402
        c.edx = R32(c.esp + 0x2Cu);  // 006493F9 mov edx, [esp+0x2C]
        c.ecx = c.edi + c.edx * 1;  // 006493FD lea ecx, [edi+edx*1]
        goto loc_00649416;  // 00649400 jmp 0x00649416
    }
    c.eax = c.esi + 0x3u;  // 00649402 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00649405 push eax
    Push(c, c.esi);  // 00649406 push esi
    c.ecx = c.esp + 0x34u;  // 00649407 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00649410);  // 0064940B call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00649410 mov ecx, [esp+0x2C]
    c.ecx = c.ecx + c.edi;  // 00649414 add ecx, edi
loc_00649416:
    c.edx = c.esp + 0x28u;  // 00649416 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0064941A push edx
    CallAt(c, 0x00119D00, 0x00649420);  // 0064941B call 0x00119D00
    Push(c, 0x83AB88u);  // 00649420 push 0x83AB88
    Push(c, c.eax);  // 00649425 push eax
    W8(c.esp + 0x78u, uint8_t(0x8u));  // 00649426 mov byte ptr [esp+0x78], 0x08
    CallAt(c, 0x0011D7C0, 0x00649430);  // 0064942B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00649430 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 00649433 lea ecx, [esp+0x28]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00649437 mov bl, al
    W8(c.esp + 0x70u, uint8_t(0x4u));  // 00649439 mov byte ptr [esp+0x70], 0x04
    CallAt(c, 0x0011D640, 0x00649443);  // 0064943E call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00649492;  // 00649445 jz 0x00649492
    c.ecx = R32(c.esp + 0x34u);  // 00649447 mov ecx, [esp+0x34]
    c.eax = c.esi - 0x1u;  // 0064944B lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00649450 jnb 0x0064945B
        c.eax = R32(c.esp + 0x2Cu);  // 00649452 mov eax, [esp+0x2C]
        c.ebx = c.edi + c.eax * 1;  // 00649456 lea ebx, [edi+eax*1]
        goto loc_00649470;  // 00649459 jmp 0x00649470
    }
    c.ecx = c.esi + 0x3u;  // 0064945B lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0064945E push ecx
    Push(c, c.esi);  // 0064945F push esi
    c.ecx = c.esp + 0x34u;  // 00649460 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00649469);  // 00649464 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 00649469 mov edx, [esp+0x2C]
    c.ebx = c.edi + c.edx * 1;  // 0064946D lea ebx, [edi+edx*1]
loc_00649470:
    c.eax = R32(c.esp + 0x40u);  // 00649470 mov eax, [esp+0x40]
    c.ecx = c.eax + 0x4u;  // 00649474 lea ecx, [eax+0x04]
    c.ebp = c.eax;  // 00649477 mov ebp, eax
    Push(c, c.ecx);  // 00649479 push ecx
    c.eax = c.eax + 1u;  // 0064947A inc eax
    Push(c, c.eax);  // 0064947B push eax
    c.ecx = c.esp + 0x40u;  // 0064947C lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00649485);  // 00649480 call 0x00015A90
    c.edx = R32(c.ebx);  // 00649485 mov edx, [ebx]
    c.eax = R32(c.esp + 0x38u);  // 00649487 mov eax, [esp+0x38]
    W32(c.eax + c.ebp * 4, c.edx);  // 0064948B mov [eax+ebp*4], edx
    c.ebp = R32(c.esp + 0x10u);  // 0064948E mov ebp, [esp+0x10]
loc_00649492:
    c.ecx = R32(c.esp + 0x34u);  // 00649492 mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 00649496 inc esi
    c.eax = 0u;  // 00649497 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00649499 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0064949C lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006494A1 setl al
    if (c.eax != 0) goto loc_00649362;  // 006494A6 jnz 0x00649362
    c.edi = R32(c.esp + 0x18u);  // 006494AC mov edi, [esp+0x18]
loc_006494B0:
    c.ecx = R32(c.esp + 0x84u);  // 006494B0 mov ecx, [esp+0x84]
    c.eax = c.edi - 0x4u;  // 006494B7 lea eax, [edi-0x04]
    if (c.eax >= c.ecx) {  // 006494BC jb 0x006494DD
        Push(c, c.edi);  // 006494BE push edi
        c.eax = c.edi - 0x3u;  // 006494BF lea eax, [edi-0x03]
        Push(c, c.eax);  // 006494C2 push eax
        c.ecx = c.esp + 0x84u;  // 006494C3 lea ecx, [esp+0x84]
        CallAt(c, 0x00015A90, 0x006494CF);  // 006494CA call 0x00015A90
        c.ecx = R32(c.esp + 0x7Cu);  // 006494CF mov ecx, [esp+0x7C]
        c.edx = R32(c.esp + 0x98u);  // 006494D3 mov edx, [esp+0x98]
        c.ebp = c.edx + c.ecx * 1;  // 006494DA lea ebp, [edx+ecx*1]
    }
    c.eax = c.esp + 0x38u;  // 006494DD lea eax, [esp+0x38]
    Push(c, c.eax);  // 006494E1 push eax
    c.eax = R32(c.ebp);  // 006494E2 mov eax, [ebp]
    Push(c, c.eax);  // 006494E5 push eax
    CallAt(c, 0x0011DB20, 0x006494EB);  // 006494E6 call 0x0011DB20
    c.esi = c.eax;  // 006494EB mov esi, eax
    c.ebx = 0u;  // 006494ED xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 006494EF add esp, 0x04
    if (c.esi == c.ebx) {  // 006494F4 jnz 0x006494FB
        c.esi = 0x922E94u;  // 006494F6 mov esi, 0x922E94
    }
    Push(c, 0x828396C6u);  // 006494FB push 0x828396C6
    c.ecx = c.esi;  // 00649500 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00649507);  // 00649502 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00649509 jnz 0x00649532
        W32(c.esp + 0x54u, c.ebx);  // 0064950B mov [esp+0x54], ebx
        W32(c.esp + 0x58u, c.ebx);  // 0064950F mov [esp+0x58], ebx
        W32(c.esp + 0x5Cu, c.ebx);  // 00649513 mov [esp+0x5C], ebx
        c.ecx = c.esp + 0x54u;  // 00649517 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 0064951B push ecx
        Push(c, 0x828396C6u);  // 0064951C push 0x828396C6
        c.ecx = c.esi;  // 00649521 mov ecx, esi
        W8(c.esp + 0x7Cu, uint8_t(0x9u));  // 00649523 mov byte ptr [esp+0x7C], 0x09
        CallAt(c, 0x0045CC80, 0x0064952D);  // 00649528 call 0x0045CC80
        W8(c.esp + 0x74u, uint8_t(0x4u));  // 0064952D mov byte ptr [esp+0x74], 0x04
    }
    c.ecx = R32(c.eax);  // 00649532 mov ecx, [eax]
    CallAt(c, 0x0045C270, 0x00649539);  // 00649534 call 0x0045C270
    c.ecx = R32(c.esp + 0x84u);  // 00649539 mov ecx, [esp+0x84]
    c.eax = c.edi - 0x4u;  // 00649540 lea eax, [edi-0x04]
    if (c.eax >= c.ecx) {  // 00649545 jb 0x00649566
        Push(c, c.edi);  // 00649547 push edi
        c.edx = c.edi - 0x3u;  // 00649548 lea edx, [edi-0x03]
        Push(c, c.edx);  // 0064954B push edx
        c.ecx = c.esp + 0x84u;  // 0064954C lea ecx, [esp+0x84]
        CallAt(c, 0x00015A90, 0x00649558);  // 00649553 call 0x00015A90
        c.eax = R32(c.esp + 0x98u);  // 00649558 mov eax, [esp+0x98]
        c.ecx = R32(c.esp + 0x7Cu);  // 0064955F mov ecx, [esp+0x7C]
        c.ebp = c.eax + c.ecx * 1;  // 00649563 lea ebp, [eax+ecx*1]
    }
    c.esi = R32(c.ebp);  // 00649566 mov esi, [ebp]
    Push(c, 0x10u);  // 00649569 push 0x10
    CallAt(c, R32(0x922928u), 0x00649571);  // 0064956B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00649571 add esp, 0x04
    if (c.eax != c.ebx) {  // 00649576 jz 0x00649591
        c.edx = R32(c.esp + 0x14u);  // 00649578 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A28u);  // 0064957C mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x6487A0u);  // 00649582 mov dword ptr [eax+0x04], 0x6487A0
        W32(c.eax + 0x8u, c.esi);  // 00649589 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 0064958C mov [eax+0x0C], edx
        goto loc_00649593;  // 0064958F jmp 0x00649593
    }
    c.eax = 0u;  // 00649591 xor eax, eax
loc_00649593:
    Push(c, c.ebx);  // 00649593 push ebx
    Push(c, c.eax);  // 00649594 push eax
    Push(c, c.esi);  // 00649595 push esi
    Push(c, c.ebx);  // 00649596 push ebx
    Push(c, c.ebx);  // 00649597 push ebx
    Push(c, c.ebx);  // 00649598 push ebx
    CallAt(c, R32(0x92216Cu), 0x0064959F);  // 00649599 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064959F add esp, 0x18
loc_006495A2:
    c.ecx = R32(c.esp + 0x84u);  // 006495A2 mov ecx, [esp+0x84]
    c.eax = c.edi - 0x4u;  // 006495A9 lea eax, [edi-0x04]
    if (c.eax >= c.ecx) {  // 006495AE jb 0x006495CF
        Push(c, c.edi);  // 006495B0 push edi
        c.eax = c.edi - 0x3u;  // 006495B1 lea eax, [edi-0x03]
        Push(c, c.eax);  // 006495B4 push eax
        c.ecx = c.esp + 0x84u;  // 006495B5 lea ecx, [esp+0x84]
        CallAt(c, 0x00015A90, 0x006495C1);  // 006495BC call 0x00015A90
        c.ecx = R32(c.esp + 0x98u);  // 006495C1 mov ecx, [esp+0x98]
        c.edx = R32(c.esp + 0x7Cu);  // 006495C8 mov edx, [esp+0x7C]
        c.ebp = c.ecx + c.edx * 1;  // 006495CC lea ebp, [ecx+edx*1]
    }
    c.eax = R32(c.ebp);  // 006495CF mov eax, [ebp]
    Push(c, c.eax);  // 006495D2 push eax
    CallAt(c, 0x0011DB20, 0x006495D8);  // 006495D3 call 0x0011DB20
    c.esi = c.eax;  // 006495D8 mov esi, eax
    c.ebx = 0u;  // 006495DA xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 006495DC add esp, 0x04
    if (c.esi == c.ebx) {  // 006495E1 jnz 0x006495E8
        c.esi = 0x922E94u;  // 006495E3 mov esi, 0x922E94
    }
    Push(c, 0x8D3BA799u);  // 006495E8 push 0x8D3BA799
    c.ecx = c.esi;  // 006495ED mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006495F4);  // 006495EF call 0x0011DB70
    if (c.eax == c.ebx) {  // 006495F6 jnz 0x0064960A
        c.eax = R32(0x922EC0u);  // 006495F8 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006495FD push eax
        Push(c, 0x8D3BA799u);  // 006495FE push 0x8D3BA799
        c.ecx = c.esi;  // 00649603 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0064960A);  // 00649605 call 0x0011EA10
    }
    W32(c.eax, 0x1u);  // 0064960A mov dword ptr [eax], 0x01
    if (R32(c.esp + 0x90u) != c.ebx) {  // 00649617 jz 0x006496A7
        c.ecx = R32(c.esp + 0x84u);  // 0064961D mov ecx, [esp+0x84]
        c.eax = c.edi - 0x4u;  // 00649624 lea eax, [edi-0x04]
        if (c.eax >= c.ecx) {  // 00649629 jb 0x0064964A
            Push(c, c.edi);  // 0064962B push edi
            c.eax = c.edi - 0x3u;  // 0064962C lea eax, [edi-0x03]
            Push(c, c.eax);  // 0064962F push eax
            c.ecx = c.esp + 0x84u;  // 00649630 lea ecx, [esp+0x84]
            CallAt(c, 0x00015A90, 0x0064963C);  // 00649637 call 0x00015A90
            c.ecx = R32(c.esp + 0x7Cu);  // 0064963C mov ecx, [esp+0x7C]
            c.edx = R32(c.esp + 0x98u);  // 00649640 mov edx, [esp+0x98]
            c.ebp = c.edx + c.ecx * 1;  // 00649647 lea ebp, [edx+ecx*1]
        }
        c.ebp = R32(c.ebp);  // 0064964A mov ebp, [ebp]
        c.eax = c.esp + 0x8Cu;  // 0064964D lea eax, [esp+0x8C]
        Push(c, c.eax);  // 00649654 push eax
        Push(c, c.ebp);  // 00649655 push ebp
        CallAt(c, 0x0011DB20, 0x0064965B);  // 00649656 call 0x0011DB20
        c.esi = c.eax;  // 0064965B mov esi, eax
        c.esp = c.esp + 0x4u;  // 0064965D add esp, 0x04
        if (c.esi == c.ebx) {  // 00649662 jnz 0x00649669
            c.esi = 0x922E94u;  // 00649664 mov esi, 0x922E94
        }
        Push(c, 0x6C6AD902u);  // 00649669 push 0x6C6AD902
        c.ecx = c.esi;  // 0064966E mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00649675);  // 00649670 call 0x0011DB70
        if (c.eax == c.ebx) {  // 00649677 jnz 0x006496A0
            W32(c.esp + 0x60u, c.ebx);  // 00649679 mov [esp+0x60], ebx
            W32(c.esp + 0x64u, c.ebx);  // 0064967D mov [esp+0x64], ebx
            W32(c.esp + 0x68u, c.ebx);  // 00649681 mov [esp+0x68], ebx
            c.ecx = c.esp + 0x60u;  // 00649685 lea ecx, [esp+0x60]
            Push(c, c.ecx);  // 00649689 push ecx
            Push(c, 0x6C6AD902u);  // 0064968A push 0x6C6AD902
            c.ecx = c.esi;  // 0064968F mov ecx, esi
            W8(c.esp + 0x7Cu, uint8_t(0xAu));  // 00649691 mov byte ptr [esp+0x7C], 0x0A
            CallAt(c, 0x0045CC80, 0x0064969B);  // 00649696 call 0x0045CC80
            W8(c.esp + 0x74u, uint8_t(0x4u));  // 0064969B mov byte ptr [esp+0x74], 0x04
        }
        c.ecx = R32(c.eax);  // 006496A0 mov ecx, [eax]
        CallAt(c, 0x0045C270, 0x006496A7);  // 006496A2 call 0x0045C270
    }
    c.ebp = R32(c.esp + 0x98u);  // 006496A7 mov ebp, [esp+0x98]
    c.esi = R32(c.esp + 0x84u);  // 006496AE mov esi, [esp+0x84]
    c.edi = c.edi + 1u;  // 006496B5 inc edi
    c.ebp = c.ebp + 0x4u;  // 006496B6 add ebp, 0x04
    c.eax = 0u;  // 006496B9 xor eax, eax
    c.edx = c.edi - 0x4u;  // 006496BB lea edx, [edi-0x04]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.esi)) ? 1u : 0u);  // 006496C0 setl al
    W32(c.esp + 0x18u, c.edi);  // 006496C3 mov [esp+0x18], edi
    W32(c.esp + 0x98u, c.ebp);  // 006496C7 mov [esp+0x98], ebp
    if (c.eax != c.ebx) goto loc_006490D0;  // 006496D0 jnz 0x006490D0
    c.ecx = R32(c.esp + 0x38u);  // 006496D6 mov ecx, [esp+0x38]
    c.edi = 0u;  // 006496DA xor edi, edi
loc_006496DC:
    ua = c.ecx; ub = c.edi;
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 006496DE mov byte ptr [esp+0x70], 0x03
    if (ua != ub) {  // 006496E3 jz 0x006496EE
        Push(c, c.ecx);  // 006496E5 push ecx
        CallAt(c, 0x002F5E10, 0x006496EB);  // 006496E6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006496EB add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006496EE mov eax, [esp+0x2C]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 006496F4 mov byte ptr [esp+0x70], 0x02
    if (ua != ub) {  // 006496F9 jz 0x00649704
        Push(c, c.eax);  // 006496FB push eax
        CallAt(c, 0x002F5E10, 0x00649701);  // 006496FC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00649701 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x7Cu);  // 00649704 mov eax, [esp+0x7C]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 0064970A mov byte ptr [esp+0x70], 0x01
    if (ua != ub) {  // 0064970F jz 0x0064971A
        Push(c, c.eax);  // 00649711 push eax
        CallAt(c, 0x002F5E10, 0x00649717);  // 00649712 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00649717 add esp, 0x04
    }
    c.ecx = c.esp + 0x88u;  // 0064971A lea ecx, [esp+0x88]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 00649721 mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x0064972B);  // 00649726 call 0x0011D640
    c.eax = R32(c.esp + 0x8Cu);  // 0064972B mov eax, [esp+0x8C]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 00649734 mov dword ptr [esp+0x70], 0xFFFFFFFF
    if (ua != ub) {  // 0064973C jz 0x00649747
        Push(c, c.eax);  // 0064973E push eax
        CallAt(c, 0x002F5E10, 0x00649744);  // 0064973F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00649744 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x68u);  // 00649747 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 0064974B pop edi
    c.esi = Pop(c);  // 0064974C pop esi
    c.ebp = Pop(c);  // 0064974D pop ebp
    W32(c.fs_base, c.ecx);  // 0064974E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00649755 pop ebx
    c.esp = c.esp + 0x64u;  // 00649756 add esp, 0x64
    return Ret(c);  // 00649759 ret
}

// BroLvl_pianlupo_Event8End (0064A9A0): calls the script interface's GScr_GetEntArray ("ev8_bunker_trig2", "trigger"), ScrWait_NotifyName, the script interface's Scr_QueueNotify, the script interface's GScr_PlaySoundWithNotify ("PIA_E08L22_MAN_TheBoiseAn"), the script interface's GScr_GetEntArray ("ev8_end", "trigger"), ScrWait_NotifyName, the script interface's Scr_QueueNotify, the script interface's GScr_SetCvar ("cl_disable_ads"), Scr_Wait, the script interface's GScr_PlayerTakeAllWeapons, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's GScr_GetEntArray ("ev8_end_igc_point"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev8_front_door"), the script interface's Ent_RotateYaw, the script interface's GScr_GetEntArray ("ev8_front_door"), the script interface's GScr_DisconnectPaths, Scr_GetEntArray ("end_artillery"), Scr_StartThread_ent_arrent_str_arr_i_i_i_PIANLUPO, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_str_PROLOGUE ("primary", "binoculars"), the script interface's GScr_SetCvar ("cl_disable_ads"), the script interface's ScrSentient_SetInt_30, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("artillery event over"), the script interface's Scr_QueueNotify (2 times), Scr_HashName ("final_1_end"), the script interface's Scr_QueueNotify, Scr_HashName ("final_2_end"), the script interface's Scr_QueueNotify, Scr_HashName ("final_3_end"), the script interface's Scr_QueueNotify, Scr_HashName ("final_4_end"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's Level_EndMission ("troina"), Scr_Free (notify hashes 0xFFFFFFFF, 0x60B1C519, 0xE337FBDA, 0x3F000000, 0x3DCCCCCD, 0x3FC00000, 0xAA9E101B, 0xD52CC6B7, 0x42B40000, 0x40800000, 0xEC0FCFFB, 0xFC720CDE, 0x41B00000); in an SEH frame, its script strings released
void BroLvl_pianlupo_Event8End(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0064A9A0 push 0xFFFFFFFF
    Push(c, 0x357871u);  // 0064A9A2 push 0x357871
    c.eax = R32(c.fs_base);  // 0064A9A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064A9AD push eax
    W32(c.fs_base, c.esp);  // 0064A9AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0064A9B5 sub esp, 0x40
    Push(c, c.ebx);  // 0064A9B8 push ebx
    Push(c, c.ebp);  // 0064A9B9 push ebp
    Push(c, c.esi);  // 0064A9BA push esi
    Push(c, c.edi);  // 0064A9BB push edi
    Push(c, 0x80F4F4u);  // 0064A9BC push 0x80F4F4
    c.ecx = c.esp + 0x14u;  // 0064A9C1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064A9CA);  // 0064A9C5 call 0x0011EB50
    Push(c, 0x83AA58u);  // 0064A9CA push 0x83AA58
    Push(c, c.ecx);  // 0064A9CF push ecx
    c.ebp = 0u;  // 0064A9D0 xor ebp, ebp
    W32(c.esp + 0x20u, c.esp);  // 0064A9D2 mov [esp+0x20], esp
    c.esi = c.esp;  // 0064A9D6 mov esi, esp
    Push(c, c.ebp);  // 0064A9D8 push ebp
    Push(c, c.ebp);  // 0064A9D9 push ebp
    Push(c, c.ebp);  // 0064A9DA push ebp
    c.eax = c.esp + 0x24u;  // 0064A9DB lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0064A9DF push 0xD786B4C
    Push(c, c.eax);  // 0064A9E4 push eax
    W32(c.esp + 0x74u, c.ebp);  // 0064A9E5 mov [esp+0x74], ebp
    CallAt(c, R32(0x9221C4u), 0x0064A9EF);  // 0064A9E9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064A9EF add esp, 0x14
    W32(c.esi, c.eax);  // 0064A9F2 mov [esi], eax
    CallAt(c, 0x0011E750, 0x0064A9F9);  // 0064A9F4 call 0x0011E750
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0064A9F9 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0064A9FC add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0064A9FF lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebx);  // 0064AA03 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x0064AA0C);  // 0064AA07 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064AA0C mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0064AA13 jz 0x0064AA1A
        c.eax = c.eax + 0x4u;  // 0064AA15 add eax, 0x04
        goto loc_0064AA1C;  // 0064AA18 jmp 0x0064AA1C
    }
    c.eax = 0u;  // 0064AA1A xor eax, eax
loc_0064AA1C:
    c.eax = R32(c.eax);  // 0064AA1C mov eax, [eax]
    Push(c, 0x60B1C519u);  // 0064AA1E push 0x60B1C519
    Push(c, c.eax);  // 0064AA23 push eax
    CallAt(c, R32(0x9221A4u), 0x0064AA2A);  // 0064AA24 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0064AA2A add esp, 0x08
    Push(c, 0x812A0Cu);  // 0064AA2D push 0x812A0C
    c.ecx = c.esp + 0x14u;  // 0064AA32 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064AA3B);  // 0064AA36 call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 0064AA3B mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x95Cu);  // 0064AA41 mov eax, [ecx+0x95C]
    Push(c, c.ebp);  // 0064AA47 push ebp
    Push(c, c.ebp);  // 0064AA48 push ebp
    c.edx = c.esp + 0x18u;  // 0064AA49 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0064AA4D push edx
    Push(c, c.eax);  // 0064AA4E push eax
    W32(c.esp + 0x68u, 0x1u);  // 0064AA4F mov dword ptr [esp+0x68], 0x01
    CallAt(c, R32(0x92220Cu), 0x0064AA5D);  // 0064AA57 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064AA5D add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0064AA60 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebx);  // 0064AA64 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x0064AA6D);  // 0064AA68 call 0x0011D640
    Push(c, 0x812A04u);  // 0064AA6D push 0x812A04
    c.ecx = c.esp + 0x14u;  // 0064AA72 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064AA7B);  // 0064AA76 call 0x0011EB50
    Push(c, 0x83AA58u);  // 0064AA7B push 0x83AA58
    Push(c, c.ecx);  // 0064AA80 push ecx
    W32(c.esp + 0x20u, c.esp);  // 0064AA81 mov [esp+0x20], esp
    c.esi = c.esp;  // 0064AA85 mov esi, esp
    Push(c, c.ebp);  // 0064AA87 push ebp
    Push(c, c.ebp);  // 0064AA88 push ebp
    Push(c, c.ebp);  // 0064AA89 push ebp
    c.eax = c.esp + 0x24u;  // 0064AA8A lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0064AA8E push 0xD786B4C
    Push(c, c.eax);  // 0064AA93 push eax
    W32(c.esp + 0x74u, 0x2u);  // 0064AA94 mov dword ptr [esp+0x74], 0x02
    CallAt(c, R32(0x9221C4u), 0x0064AAA2);  // 0064AA9C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064AAA2 add esp, 0x14
    W32(c.esi, c.eax);  // 0064AAA5 mov [esi], eax
    CallAt(c, 0x0011E750, 0x0064AAAC);  // 0064AAA7 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0064AAAC add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0064AAAF lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebx);  // 0064AAB3 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x0064AABC);  // 0064AAB7 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064AABC mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0064AAC3 jz 0x0064AACA
        c.eax = c.eax + 0x4u;  // 0064AAC5 add eax, 0x04
        goto loc_0064AACC;  // 0064AAC8 jmp 0x0064AACC
    }
    c.eax = 0u;  // 0064AACA xor eax, eax
loc_0064AACC:
    c.eax = R32(c.eax);  // 0064AACC mov eax, [eax]
    Push(c, 0xE337FBDAu);  // 0064AACE push 0xE337FBDA
    Push(c, c.eax);  // 0064AAD3 push eax
    CallAt(c, R32(0x9221A4u), 0x0064AADA);  // 0064AAD4 call [0x009221A4]
    Push(c, 0x82E058u);  // 0064AADA push 0x82E058
    Push(c, 0x834394u);  // 0064AADF push 0x834394
    CallAt(c, R32(0x9222E4u), 0x0064AAEA);  // 0064AAE4 call [0x009222E4]
    Push(c, 0x3F000000u);  // 0064AAEA push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0064AAF4);  // 0064AAEF call 0x0011E4F0
    c.ecx = R32(0x921F18u);  // 0064AAF4 mov ecx, [0x00921F18]
    Push(c, c.ecx);  // 0064AAFA push ecx
    CallAt(c, R32(0x9227D0u), 0x0064AB01);  // 0064AAFB call [0x009227D0]
    c.esp = c.esp + 0x18u;  // 0064AB01 add esp, 0x18
    Push(c, 0x83AB88u);  // 0064AB04 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0064AB09 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064AB12);  // 0064AB0D call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0064AB12 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x7F8u);  // 0064AB18 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0064AB1E push eax
    c.ecx = c.esp + 0x3Cu;  // 0064AB1F lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0064AB23 push ecx
    W32(c.esp + 0x60u, 0x3u);  // 0064AB24 mov dword ptr [esp+0x60], 0x03
    CallAt(c, R32(0x922B20u), 0x0064AB32);  // 0064AB2C call [0x00922B20]
    c.edx = R32(c.eax);  // 0064AB32 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0064AB34 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0064AB38 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0064AB3B mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064AB3F mov edx, [eax+0x08]
    Push(c, c.ebp);  // 0064AB42 push ebp
    c.eax = c.esp + 0x2Cu;  // 0064AB43 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0064AB47 push eax
    c.ecx = c.esp + 0x20u;  // 0064AB48 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0064AB4C push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0064AB4D mov [esp+0x3C], edx
    CallAt(c, R32(0x9222F0u), 0x0064AB57);  // 0064AB51 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0064AB57 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0064AB5A lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0064AB5E mov esi, eax
    W32(c.esp + 0x58u, c.ebx);  // 0064AB60 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x0064AB69);  // 0064AB64 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0064AB69 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x7F8u);  // 0064AB6F mov eax, [edx+0x7F8]
    Push(c, c.esi);  // 0064AB75 push esi
    Push(c, c.eax);  // 0064AB76 push eax
    CallAt(c, R32(0x9224FCu), 0x0064AB7D);  // 0064AB77 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 0064AB7D add esp, 0x08
    Push(c, 0x8129F0u);  // 0064AB80 push 0x8129F0
    c.ecx = c.esp + 0x14u;  // 0064AB85 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064AB8E);  // 0064AB89 call 0x0011EB50
    Push(c, c.ebp);  // 0064AB8E push ebp
    Push(c, c.ebp);  // 0064AB8F push ebp
    Push(c, c.ebp);  // 0064AB90 push ebp
    c.eax = c.esp + 0x1Cu;  // 0064AB91 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064AB95 push 0xD786B4C
    Push(c, c.eax);  // 0064AB9A push eax
    W32(c.esp + 0x6Cu, 0x4u);  // 0064AB9B mov dword ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x9221C4u), 0x0064ABA9);  // 0064ABA3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064ABA9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0064ABAC lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0064ABB0 mov edi, eax
    W32(c.esp + 0x58u, c.ebx);  // 0064ABB2 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x0064ABBB);  // 0064ABB6 call 0x0011D640
    c.ecx = c.esp + 0x44u;  // 0064ABBB lea ecx, [esp+0x44]
    Push(c, c.edi);  // 0064ABBF push edi
    Push(c, c.ecx);  // 0064ABC0 push ecx
    CallAt(c, R32(0x922B20u), 0x0064ABC7);  // 0064ABC1 call [0x00922B20]
    c.edx = R32(c.eax);  // 0064ABC7 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0064ABC9 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0064ABCC mov [esp+0x28], edx
    c.edx = R32(c.eax + 0x8u);  // 0064ABD0 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 0064ABD3 movss xmm2, dword ptr [esp+0x28]
    W32(c.esp + 0x30u, c.edx);  // 0064ABD9 mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0064ABDD movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB5Cu);  // 0064ABE3 subss xmm0, [0x0083EB5C]
    W32(c.esp + 0x2Cu, c.ecx);  // 0064ABEB mov [esp+0x2C], ecx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0064ABEF movss xmm1, dword ptr [esp+0x2C]
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0064ABF5 movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0064ABFB movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0064AC01 movss [esp+0x48], xmm0
    Push(c, 0x3DCCCCCDu);  // 0064AC07 push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 0064AC0C push 0x3DCCCCCD
    Push(c, 0x3FC00000u);  // 0064AC11 push 0x3FC00000
    c.eax = c.esp + 0x4Cu;  // 0064AC16 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0064AC1A push eax
    Push(c, c.esi);  // 0064AC1B push esi
    CallAt(c, R32(0x922794u), 0x0064AC22);  // 0064AC1C call [0x00922794]
    c.eax = R32(0x921F04u);  // 0064AC22 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 0064AC27 add esp, 0x1C
    if (c.eax != c.ebp) {  // 0064AC2C jz 0x0064AC33
        c.eax = c.eax + 0x4u;  // 0064AC2E add eax, 0x04
        goto loc_0064AC35;  // 0064AC31 jmp 0x0064AC35
    }
    c.eax = 0u;  // 0064AC33 xor eax, eax
loc_0064AC35:
    c.eax = R32(c.eax);  // 0064AC35 mov eax, [eax]
    Push(c, 0xAA9E101Bu);  // 0064AC37 push 0xAA9E101B
    Push(c, c.eax);  // 0064AC3C push eax
    CallAt(c, R32(0x9221A4u), 0x0064AC43);  // 0064AC3D call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064AC43 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064AC48 add esp, 0x08
    if (c.eax != c.ebp) {  // 0064AC4D jz 0x0064AC54
        c.eax = c.eax + 0x4u;  // 0064AC4F add eax, 0x04
        goto loc_0064AC56;  // 0064AC52 jmp 0x0064AC56
    }
    c.eax = 0u;  // 0064AC54 xor eax, eax
loc_0064AC56:
    c.esi = R32(c.eax);  // 0064AC56 mov esi, [eax]
    Push(c, 0xCu);  // 0064AC58 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064AC60);  // 0064AC5A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064AC60 add esp, 0x04
    if (c.eax != c.ebp) {  // 0064AC65 jz 0x0064AC79
        W32(c.eax, 0x7F5BA0u);  // 0064AC67 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x604710u);  // 0064AC6D mov dword ptr [eax+0x04], 0x604710
        W32(c.eax + 0x8u, c.esi);  // 0064AC74 mov [eax+0x08], esi
        goto loc_0064AC7B;  // 0064AC77 jmp 0x0064AC7B
    }
    c.eax = 0u;  // 0064AC79 xor eax, eax
loc_0064AC7B:
    Push(c, c.ebp);  // 0064AC7B push ebp
    Push(c, c.eax);  // 0064AC7C push eax
    Push(c, c.esi);  // 0064AC7D push esi
    Push(c, c.ebp);  // 0064AC7E push ebp
    Push(c, c.ebp);  // 0064AC7F push ebp
    Push(c, c.ebp);  // 0064AC80 push ebp
    CallAt(c, R32(0x92216Cu), 0x0064AC87);  // 0064AC81 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064AC87 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064AC8C add esp, 0x18
    if (c.eax != c.ebp) {  // 0064AC91 jz 0x0064AC98
        c.eax = c.eax + 0x4u;  // 0064AC93 add eax, 0x04
        goto loc_0064AC9A;  // 0064AC96 jmp 0x0064AC9A
    }
    c.eax = 0u;  // 0064AC98 xor eax, eax
loc_0064AC9A:
    c.eax = R32(c.eax);  // 0064AC9A mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0064AC9C push 0xD52CC6B7
    Push(c, c.eax);  // 0064ACA1 push eax
    CallAt(c, R32(0x9221A4u), 0x0064ACA8);  // 0064ACA2 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0064ACA8 add esp, 0x08
    Push(c, 0x8129E0u);  // 0064ACAB push 0x8129E0
    c.ecx = c.esp + 0x14u;  // 0064ACB0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064ACB9);  // 0064ACB4 call 0x0011EB50
    Push(c, c.ebp);  // 0064ACB9 push ebp
    Push(c, c.ebp);  // 0064ACBA push ebp
    Push(c, c.ebp);  // 0064ACBB push ebp
    c.ecx = c.esp + 0x1Cu;  // 0064ACBC lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064ACC0 push 0xD786B4C
    Push(c, c.ecx);  // 0064ACC5 push ecx
    W32(c.esp + 0x6Cu, 0x5u);  // 0064ACC6 mov dword ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x9221C4u), 0x0064ACD4);  // 0064ACCE call [0x009221C4]
    Push(c, 0x3DCCCCCDu);  // 0064ACD4 push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 0064ACD9 push 0x3DCCCCCD
    Push(c, 0x3F000000u);  // 0064ACDE push 0x3F000000
    Push(c, 0x42B40000u);  // 0064ACE3 push 0x42B40000
    Push(c, c.eax);  // 0064ACE8 push eax
    CallAt(c, R32(0x9227B0u), 0x0064ACEF);  // 0064ACE9 call [0x009227B0]
    c.esp = c.esp + 0x28u;  // 0064ACEF add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0064ACF2 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebx);  // 0064ACF6 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x0064ACFF);  // 0064ACFA call 0x0011D640
    Push(c, 0x8129E0u);  // 0064ACFF push 0x8129E0
    c.ecx = c.esp + 0x14u;  // 0064AD04 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064AD0D);  // 0064AD08 call 0x0011EB50
    Push(c, c.ebp);  // 0064AD0D push ebp
    Push(c, c.ebp);  // 0064AD0E push ebp
    Push(c, c.ebp);  // 0064AD0F push ebp
    c.edx = c.esp + 0x1Cu;  // 0064AD10 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0064AD14 push 0xD786B4C
    Push(c, c.edx);  // 0064AD19 push edx
    W32(c.esp + 0x6Cu, 0x6u);  // 0064AD1A mov dword ptr [esp+0x6C], 0x06
    CallAt(c, R32(0x9221C4u), 0x0064AD28);  // 0064AD22 call [0x009221C4]
    Push(c, c.eax);  // 0064AD28 push eax
    CallAt(c, R32(0x922570u), 0x0064AD2F);  // 0064AD29 call [0x00922570]
    c.esp = c.esp + 0x18u;  // 0064AD2F add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0064AD32 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebx);  // 0064AD36 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x0064AD3F);  // 0064AD3A call 0x0011D640
    W32(c.esp + 0x2Cu, c.ebp);  // 0064AD3F mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 0064AD43 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 0064AD47 mov [esp+0x34], ebp
    Push(c, 0x8129D0u);  // 0064AD4B push 0x8129D0
    c.ecx = c.esp + 0x14u;  // 0064AD50 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, 0x7u);  // 0064AD54 mov dword ptr [esp+0x5C], 0x07
    CallAt(c, 0x0011EB50, 0x0064AD61);  // 0064AD5C call 0x0011EB50
    Push(c, c.ebp);  // 0064AD61 push ebp
    c.ecx = c.esp + 0x30u;  // 0064AD62 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0064AD66 push ecx
    c.eax = 0xD786B4Cu;  // 0064AD67 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0064AD6C push eax
    c.edx = c.esp + 0x1Cu;  // 0064AD6D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0064AD71 push edx
    W8(c.esp + 0x68u, uint8_t(0x8u));  // 0064AD72 mov byte ptr [esp+0x68], 0x08
    CallAt(c, 0x0011F5D0, 0x0064AD7C);  // 0064AD77 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0064AD7C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0064AD7F lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 0064AD83 mov byte ptr [esp+0x58], 0x07
    CallAt(c, 0x0011D640, 0x0064AD8D);  // 0064AD88 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064AD8D mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0064AD94 jz 0x0064AD9B
        c.ecx = c.eax + 0x4u;  // 0064AD96 lea ecx, [eax+0x04]
        goto loc_0064AD9D;  // 0064AD99 jmp 0x0064AD9D
    }
    c.ecx = 0u;  // 0064AD9B xor ecx, ecx
loc_0064AD9D:
    W32(c.esp + 0x38u, c.ebp);  // 0064AD9D mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 0064ADA1 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 0064ADA5 mov [esp+0x40], ebp
    c.eax = c.esp + 0x14u;  // 0064ADA9 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0064ADAD push eax
    c.edx = c.esp + 0x14u;  // 0064ADAE lea edx, [esp+0x14]
    Push(c, c.edx);  // 0064ADB2 push edx
    c.eax = c.esp + 0x20u;  // 0064ADB3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0064ADB7 push eax
    c.edx = c.esp + 0x44u;  // 0064ADB8 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0064ADBC push edx
    Push(c, 0x922E90u);  // 0064ADBD push 0x922E90
    c.eax = c.esp + 0x40u;  // 0064ADC2 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0064ADC6 push eax
    Push(c, c.ecx);  // 0064ADC7 push ecx
    c.ecx = R32(c.ecx);  // 0064ADC8 mov ecx, [ecx]
    c.eax = c.esp;  // 0064ADCA mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0064ADCC mov [esp+0x38], esp
    Push(c, 0x648F50u);  // 0064ADD0 push 0x648F50
    Push(c, c.ebp);  // 0064ADD5 push ebp
    Push(c, c.ebp);  // 0064ADD6 push ebp
    Push(c, c.ebp);  // 0064ADD7 push ebp
    Push(c, c.ebp);  // 0064ADD8 push ebp
    W8(c.esp + 0x88u, uint8_t(0x9u));  // 0064ADD9 mov byte ptr [esp+0x88], 0x09
    W32(c.esp + 0x44u, 0x2u);  // 0064ADE1 mov dword ptr [esp+0x44], 0x02
    W32(c.esp + 0x40u, 0x1u);  // 0064ADE9 mov dword ptr [esp+0x40], 0x01
    W32(c.esp + 0x48u, 0x3u);  // 0064ADF1 mov dword ptr [esp+0x48], 0x03
    W32(c.eax, c.ecx);  // 0064ADF9 mov [eax], ecx
    CallAt(c, 0x00660F00, 0x0064AE00);  // 0064ADFB call 0x00660F00
    c.eax = R32(0x921F04u);  // 0064AE00 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 0064AE05 add esp, 0x30
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 0064AE0A mov byte ptr [esp+0x58], 0x07
    if (ua != ub) {  // 0064AE0F jz 0x0064AE16
        c.eax = c.eax + 0x4u;  // 0064AE11 add eax, 0x04
        goto loc_0064AE18;  // 0064AE14 jmp 0x0064AE18
    }
    c.eax = 0u;  // 0064AE16 xor eax, eax
loc_0064AE18:
    c.esi = R32(c.eax);  // 0064AE18 mov esi, [eax]
    Push(c, 0xCu);  // 0064AE1A push 0x0C
    CallAt(c, R32(0x922928u), 0x0064AE22);  // 0064AE1C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064AE22 add esp, 0x04
    if (c.eax != c.ebp) {  // 0064AE27 jz 0x0064AE3B
        W32(c.eax, 0x7F5BA0u);  // 0064AE29 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x607B10u);  // 0064AE2F mov dword ptr [eax+0x04], 0x607B10
        W32(c.eax + 0x8u, c.esi);  // 0064AE36 mov [eax+0x08], esi
        goto loc_0064AE3D;  // 0064AE39 jmp 0x0064AE3D
    }
    c.eax = 0u;  // 0064AE3B xor eax, eax
loc_0064AE3D:
    Push(c, c.ebp);  // 0064AE3D push ebp
    Push(c, c.eax);  // 0064AE3E push eax
    Push(c, c.esi);  // 0064AE3F push esi
    Push(c, c.ebp);  // 0064AE40 push ebp
    Push(c, c.ebp);  // 0064AE41 push ebp
    Push(c, c.ebp);  // 0064AE42 push ebp
    CallAt(c, R32(0x92216Cu), 0x0064AE49);  // 0064AE43 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064AE49 add esp, 0x18
    Push(c, 0x836830u);  // 0064AE4C push 0x836830
    c.ecx = c.esp + 0x18u;  // 0064AE51 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0064AE5A);  // 0064AE55 call 0x0011EB50
    c.esi = c.eax;  // 0064AE5A mov esi, eax
    SetLow8(c.ebx, 0xAu);  // 0064AE5C mov bl, 0x0A
    Push(c, 0x810C74u);  // 0064AE5E push 0x810C74
    c.ecx = c.esp + 0x1Cu;  // 0064AE63 lea ecx, [esp+0x1C]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0064AE67 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011EB50, 0x0064AE70);  // 0064AE6B call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0064AE70 mov edx, [0x00921F04]
    Push(c, c.esi);  // 0064AE76 push esi
    Push(c, c.eax);  // 0064AE77 push eax
    Push(c, c.ecx);  // 0064AE78 push ecx
    c.ecx = R32(c.edx + 0x7F8u);  // 0064AE79 mov ecx, [edx+0x7F8]
    c.eax = c.esp;  // 0064AE7F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0064AE81 mov [esp+0x28], esp
    Push(c, 0x607540u);  // 0064AE85 push 0x607540
    Push(c, c.ebp);  // 0064AE8A push ebp
    Push(c, c.ebp);  // 0064AE8B push ebp
    Push(c, c.ebp);  // 0064AE8C push ebp
    Push(c, c.ebp);  // 0064AE8D push ebp
    W8(c.esp + 0x78u, uint8_t(0xBu));  // 0064AE8E mov byte ptr [esp+0x78], 0x0B
    W32(c.eax, c.ecx);  // 0064AE93 mov [eax], ecx
    CallAt(c, 0x0045AFF0, 0x0064AE9A);  // 0064AE95 call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 0064AE9A add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 0064AE9D lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 0064AEA1 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x0064AEAA);  // 0064AEA5 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0064AEAA lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 0064AEAE mov byte ptr [esp+0x58], 0x07
    CallAt(c, 0x0011D640, 0x0064AEB8);  // 0064AEB3 call 0x0011D640
    Push(c, 0x82E098u);  // 0064AEB8 push 0x82E098
    Push(c, 0x834394u);  // 0064AEBD push 0x834394
    CallAt(c, R32(0x9222E4u), 0x0064AEC8);  // 0064AEC2 call [0x009222E4]
    c.edx = R32(0x921F18u);  // 0064AEC8 mov edx, [0x00921F18]
    Push(c, 0x1u);  // 0064AECE push 0x01
    Push(c, c.edx);  // 0064AED0 push edx
    CallAt(c, R32(0x922E0Cu), 0x0064AED7);  // 0064AED1 call [0x00922E0C]
    c.eax = R32(0x921F04u);  // 0064AED7 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0064AEDC add esp, 0x10
    if (c.eax != c.ebp) {  // 0064AEE1 jz 0x0064AEE8
        c.eax = c.eax + 0x4u;  // 0064AEE3 add eax, 0x04
        goto loc_0064AEEA;  // 0064AEE6 jmp 0x0064AEEA
    }
    c.eax = 0u;  // 0064AEE8 xor eax, eax
loc_0064AEEA:
    c.esi = R32(c.eax);  // 0064AEEA mov esi, [eax]
    Push(c, 0xCu);  // 0064AEEC push 0x0C
    CallAt(c, R32(0x922928u), 0x0064AEF4);  // 0064AEEE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064AEF4 add esp, 0x04
    if (c.eax != c.ebp) {  // 0064AEF9 jz 0x0064AF0D
        W32(c.eax, 0x7F5BA0u);  // 0064AEFB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x616770u);  // 0064AF01 mov dword ptr [eax+0x04], 0x616770
        W32(c.eax + 0x8u, c.esi);  // 0064AF08 mov [eax+0x08], esi
        goto loc_0064AF0F;  // 0064AF0B jmp 0x0064AF0F
    }
    c.eax = 0u;  // 0064AF0D xor eax, eax
loc_0064AF0F:
    Push(c, c.ebp);  // 0064AF0F push ebp
    Push(c, c.eax);  // 0064AF10 push eax
    Push(c, c.esi);  // 0064AF11 push esi
    Push(c, c.ebp);  // 0064AF12 push ebp
    Push(c, c.ebp);  // 0064AF13 push ebp
    Push(c, c.ebp);  // 0064AF14 push ebp
    CallAt(c, R32(0x92216Cu), 0x0064AF1B);  // 0064AF15 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064AF1B mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064AF20 add esp, 0x18
    if (c.eax != c.ebp) {  // 0064AF25 jz 0x0064AF2C
        c.ecx = c.eax + 0x4u;  // 0064AF27 lea ecx, [eax+0x04]
        goto loc_0064AF2E;  // 0064AF2A jmp 0x0064AF2E
    }
    c.ecx = 0u;  // 0064AF2C xor ecx, ecx
loc_0064AF2E:
    c.eax = 0xCE166F92u;  // 0064AF2E mov eax, 0xCE166F92
    Push(c, c.eax);  // 0064AF33 push eax
    Push(c, c.ecx);  // 0064AF34 push ecx
    c.ecx = R32(c.ecx);  // 0064AF35 mov ecx, [ecx]
    c.eax = c.esp;  // 0064AF37 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0064AF39 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0064AF3D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0064AF44);  // 0064AF3F call 0x0011E570
    Push(c, 0x40800000u);  // 0064AF44 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0064AF4E);  // 0064AF49 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0064AF4E mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0064AF53 add esp, 0x0C
    if (c.eax != c.ebp) {  // 0064AF58 jz 0x0064AF5F
        c.eax = c.eax + 0x4u;  // 0064AF5A add eax, 0x04
        goto loc_0064AF61;  // 0064AF5D jmp 0x0064AF61
    }
    c.eax = 0u;  // 0064AF5F xor eax, eax
loc_0064AF61:
    c.esi = R32(c.eax);  // 0064AF61 mov esi, [eax]
    Push(c, 0xCu);  // 0064AF63 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064AF6B);  // 0064AF65 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064AF6B add esp, 0x04
    if (c.eax != c.ebp) {  // 0064AF70 jz 0x0064AF84
        W32(c.eax, 0x7F5BA0u);  // 0064AF72 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x622B60u);  // 0064AF78 mov dword ptr [eax+0x04], 0x622B60
        W32(c.eax + 0x8u, c.esi);  // 0064AF7F mov [eax+0x08], esi
        goto loc_0064AF86;  // 0064AF82 jmp 0x0064AF86
    }
    c.eax = 0u;  // 0064AF84 xor eax, eax
loc_0064AF86:
    Push(c, c.ebp);  // 0064AF86 push ebp
    Push(c, c.eax);  // 0064AF87 push eax
    Push(c, c.esi);  // 0064AF88 push esi
    Push(c, c.ebp);  // 0064AF89 push ebp
    Push(c, c.ebp);  // 0064AF8A push ebp
    Push(c, c.ebp);  // 0064AF8B push ebp
    CallAt(c, R32(0x92216Cu), 0x0064AF92);  // 0064AF8C call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064AF92 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064AF97 add esp, 0x18
    if (c.eax != c.ebp) {  // 0064AF9C jz 0x0064AFA3
        c.ecx = c.eax + 0x4u;  // 0064AF9E lea ecx, [eax+0x04]
        goto loc_0064AFA5;  // 0064AFA1 jmp 0x0064AFA5
    }
    c.ecx = 0u;  // 0064AFA3 xor ecx, ecx
loc_0064AFA5:
    c.edx = R32(c.ecx);  // 0064AFA5 mov edx, [ecx]
    Push(c, 0x80E3B4u);  // 0064AFA7 push 0x80E3B4
    Push(c, c.ecx);  // 0064AFAC push ecx
    c.eax = c.esp;  // 0064AFAD mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0064AFAF mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0064AFB3 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0064AFBA);  // 0064AFB5 call 0x0011E750
    c.eax = R32(0x921F04u);  // 0064AFBA mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064AFBF add esp, 0x08
    if (c.eax != c.ebp) {  // 0064AFC4 jz 0x0064AFCB
        c.eax = c.eax + 0x4u;  // 0064AFC6 add eax, 0x04
        goto loc_0064AFCD;  // 0064AFC9 jmp 0x0064AFCD
    }
    c.eax = 0u;  // 0064AFCB xor eax, eax
loc_0064AFCD:
    c.eax = R32(c.eax);  // 0064AFCD mov eax, [eax]
    Push(c, 0xEC0FCFFBu);  // 0064AFCF push 0xEC0FCFFB
    Push(c, c.eax);  // 0064AFD4 push eax
    CallAt(c, R32(0x9221A4u), 0x0064AFDB);  // 0064AFD5 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064AFDB mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064AFE0 add esp, 0x08
    if (c.eax != c.ebp) {  // 0064AFE5 jz 0x0064AFEC
        c.eax = c.eax + 0x4u;  // 0064AFE7 add eax, 0x04
        goto loc_0064AFEE;  // 0064AFEA jmp 0x0064AFEE
    }
    c.eax = 0u;  // 0064AFEC xor eax, eax
loc_0064AFEE:
    c.eax = R32(c.eax);  // 0064AFEE mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0064AFF0 push 0xD52CC6B7
    Push(c, c.eax);  // 0064AFF5 push eax
    CallAt(c, R32(0x9221A4u), 0x0064AFFC);  // 0064AFF6 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064AFFC mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064B001 add esp, 0x08
    if (c.eax != c.ebp) {  // 0064B006 jz 0x0064B00D
        c.esi = c.eax + 0x4u;  // 0064B008 lea esi, [eax+0x04]
        goto loc_0064B00F;  // 0064B00B jmp 0x0064B00F
    }
    c.esi = 0u;  // 0064B00D xor esi, esi
loc_0064B00F:
    c.eax = c.esp + 0x1Cu;  // 0064B00F lea eax, [esp+0x1C]
    Push(c, 0x81106Cu);  // 0064B013 push 0x81106C
    Push(c, c.eax);  // 0064B018 push eax
    CallAt(c, 0x0011D890, 0x0064B01E);  // 0064B019 call 0x0011D890
    c.eax = R32(c.eax);  // 0064B01E mov eax, [eax]
    c.ecx = R32(c.esi);  // 0064B020 mov ecx, [esi]
    Push(c, c.eax);  // 0064B022 push eax
    Push(c, c.ecx);  // 0064B023 push ecx
    CallAt(c, R32(0x9221A4u), 0x0064B02A);  // 0064B024 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064B02A mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0064B02F add esp, 0x10
    if (c.eax != c.ebp) {  // 0064B034 jz 0x0064B03B
        c.esi = c.eax + 0x4u;  // 0064B036 lea esi, [eax+0x04]
        goto loc_0064B03D;  // 0064B039 jmp 0x0064B03D
    }
    c.esi = 0u;  // 0064B03B xor esi, esi
loc_0064B03D:
    c.ecx = c.esp + 0x1Cu;  // 0064B03D lea ecx, [esp+0x1C]
    Push(c, 0x811048u);  // 0064B041 push 0x811048
    Push(c, c.ecx);  // 0064B046 push ecx
    CallAt(c, 0x0011D890, 0x0064B04C);  // 0064B047 call 0x0011D890
    c.eax = R32(c.eax);  // 0064B04C mov eax, [eax]
    c.ecx = R32(c.esi);  // 0064B04E mov ecx, [esi]
    Push(c, c.eax);  // 0064B050 push eax
    Push(c, c.ecx);  // 0064B051 push ecx
    CallAt(c, R32(0x9221A4u), 0x0064B058);  // 0064B052 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064B058 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0064B05D add esp, 0x10
    if (c.eax != c.ebp) {  // 0064B062 jz 0x0064B069
        c.esi = c.eax + 0x4u;  // 0064B064 lea esi, [eax+0x04]
        goto loc_0064B06B;  // 0064B067 jmp 0x0064B06B
    }
    c.esi = 0u;  // 0064B069 xor esi, esi
loc_0064B06B:
    c.edx = c.esp + 0x1Cu;  // 0064B06B lea edx, [esp+0x1C]
    Push(c, 0x811024u);  // 0064B06F push 0x811024
    Push(c, c.edx);  // 0064B074 push edx
    CallAt(c, 0x0011D890, 0x0064B07A);  // 0064B075 call 0x0011D890
    c.eax = R32(c.eax);  // 0064B07A mov eax, [eax]
    c.ecx = R32(c.esi);  // 0064B07C mov ecx, [esi]
    Push(c, c.eax);  // 0064B07E push eax
    Push(c, c.ecx);  // 0064B07F push ecx
    CallAt(c, R32(0x9221A4u), 0x0064B086);  // 0064B080 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064B086 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0064B08B add esp, 0x10
    if (c.eax != c.ebp) {  // 0064B090 jz 0x0064B097
        c.esi = c.eax + 0x4u;  // 0064B092 lea esi, [eax+0x04]
        goto loc_0064B099;  // 0064B095 jmp 0x0064B099
    }
    c.esi = 0u;  // 0064B097 xor esi, esi
loc_0064B099:
    c.eax = c.esp + 0x1Cu;  // 0064B099 lea eax, [esp+0x1C]
    Push(c, 0x810FF8u);  // 0064B09D push 0x810FF8
    Push(c, c.eax);  // 0064B0A2 push eax
    CallAt(c, 0x0011D890, 0x0064B0A8);  // 0064B0A3 call 0x0011D890
    c.eax = R32(c.eax);  // 0064B0A8 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0064B0AA mov ecx, [esi]
    Push(c, c.eax);  // 0064B0AC push eax
    Push(c, c.ecx);  // 0064B0AD push ecx
    CallAt(c, R32(0x9221A4u), 0x0064B0B4);  // 0064B0AE call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064B0B4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0064B0B9 add esp, 0x10
    if (c.eax != c.ebp) {  // 0064B0BE jz 0x0064B0C5
        c.eax = c.eax + 0x4u;  // 0064B0C0 add eax, 0x04
        goto loc_0064B0C7;  // 0064B0C3 jmp 0x0064B0C7
    }
    c.eax = 0u;  // 0064B0C5 xor eax, eax
loc_0064B0C7:
    c.esi = R32(c.eax);  // 0064B0C7 mov esi, [eax]
    Push(c, 0xCu);  // 0064B0C9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064B0D1);  // 0064B0CB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064B0D1 add esp, 0x04
    if (c.eax != c.ebp) {  // 0064B0D6 jz 0x0064B0EA
        W32(c.eax, 0x7F5BA0u);  // 0064B0D8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x622CC0u);  // 0064B0DE mov dword ptr [eax+0x04], 0x622CC0
        W32(c.eax + 0x8u, c.esi);  // 0064B0E5 mov [eax+0x08], esi
        goto loc_0064B0EC;  // 0064B0E8 jmp 0x0064B0EC
    }
    c.eax = 0u;  // 0064B0EA xor eax, eax
loc_0064B0EC:
    Push(c, c.ebp);  // 0064B0EC push ebp
    Push(c, c.eax);  // 0064B0ED push eax
    Push(c, c.esi);  // 0064B0EE push esi
    Push(c, c.ebp);  // 0064B0EF push ebp
    Push(c, c.ebp);  // 0064B0F0 push ebp
    Push(c, c.ebp);  // 0064B0F1 push ebp
    CallAt(c, R32(0x92216Cu), 0x0064B0F8);  // 0064B0F2 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064B0F8 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064B0FD add esp, 0x18
    if (c.eax != c.ebp) {  // 0064B102 jz 0x0064B109
        c.eax = c.eax + 0x4u;  // 0064B104 add eax, 0x04
        goto loc_0064B10B;  // 0064B107 jmp 0x0064B10B
    }
    c.eax = 0u;  // 0064B109 xor eax, eax
loc_0064B10B:
    c.eax = R32(c.eax);  // 0064B10B mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0064B10D push 0xD52CC6B7
    Push(c, c.eax);  // 0064B112 push eax
    CallAt(c, R32(0x9221A4u), 0x0064B119);  // 0064B113 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064B119 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064B11E add esp, 0x08
    if (c.eax != c.ebp) {  // 0064B123 jz 0x0064B12A
        c.eax = c.eax + 0x4u;  // 0064B125 add eax, 0x04
        goto loc_0064B12C;  // 0064B128 jmp 0x0064B12C
    }
    c.eax = 0u;  // 0064B12A xor eax, eax
loc_0064B12C:
    c.eax = R32(c.eax);  // 0064B12C mov eax, [eax]
    Push(c, 0xFC720CDEu);  // 0064B12E push 0xFC720CDE
    Push(c, c.eax);  // 0064B133 push eax
    CallAt(c, R32(0x9221A4u), 0x0064B13A);  // 0064B134 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064B13A mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064B13F add esp, 0x08
    if (c.eax != c.ebp) {  // 0064B144 jz 0x0064B14B
        c.eax = c.eax + 0x4u;  // 0064B146 add eax, 0x04
        goto loc_0064B14D;  // 0064B149 jmp 0x0064B14D
    }
    c.eax = 0u;  // 0064B14B xor eax, eax
loc_0064B14D:
    c.esi = R32(c.eax);  // 0064B14D mov esi, [eax]
    Push(c, 0xCu);  // 0064B14F push 0x0C
    CallAt(c, R32(0x922928u), 0x0064B157);  // 0064B151 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064B157 add esp, 0x04
    if (c.eax != c.ebp) {  // 0064B15C jz 0x0064B170
        W32(c.eax, 0x7F5BA0u);  // 0064B15E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x616C00u);  // 0064B164 mov dword ptr [eax+0x04], 0x616C00
        W32(c.eax + 0x8u, c.esi);  // 0064B16B mov [eax+0x08], esi
        goto loc_0064B172;  // 0064B16E jmp 0x0064B172
    }
    c.eax = 0u;  // 0064B170 xor eax, eax
loc_0064B172:
    Push(c, c.ebp);  // 0064B172 push ebp
    Push(c, c.eax);  // 0064B173 push eax
    Push(c, c.esi);  // 0064B174 push esi
    Push(c, c.ebp);  // 0064B175 push ebp
    Push(c, c.ebp);  // 0064B176 push ebp
    Push(c, c.ebp);  // 0064B177 push ebp
    CallAt(c, R32(0x92216Cu), 0x0064B17E);  // 0064B178 call [0x0092216C]
    Push(c, 0x41B00000u);  // 0064B17E push 0x41B00000
    CallAt(c, 0x0011E4F0, 0x0064B188);  // 0064B183 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0064B188 add esp, 0x1C
    Push(c, 0x82BC20u);  // 0064B18B push 0x82BC20
    c.ecx = c.esp + 0x18u;  // 0064B190 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0064B199);  // 0064B194 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0064B199 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064B19D push ecx
    W8(c.esp + 0x5Cu, uint8_t(0xCu));  // 0064B19E mov byte ptr [esp+0x5C], 0x0C
    CallAt(c, R32(0x922434u), 0x0064B1A9);  // 0064B1A3 call [0x00922434]
    c.esp = c.esp + 0x4u;  // 0064B1A9 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0064B1AC lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 0064B1B0 mov byte ptr [esp+0x58], 0x07
    CallAt(c, 0x0011D640, 0x0064B1BA);  // 0064B1B5 call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 0064B1BA mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0064B1C0 mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua != ub) {  // 0064B1C8 jz 0x0064B1D3
        Push(c, c.eax);  // 0064B1CA push eax
        CallAt(c, 0x002F5E10, 0x0064B1D0);  // 0064B1CB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0064B1D0 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 0064B1D3 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 0064B1D7 pop edi
    c.esi = Pop(c);  // 0064B1D8 pop esi
    c.ebp = Pop(c);  // 0064B1D9 pop ebp
    W32(c.fs_base, c.ecx);  // 0064B1DA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0064B1E1 pop ebx
    c.esp = c.esp + 0x4Cu;  // 0064B1E2 add esp, 0x4C
    return Ret(c);  // 0064B1E5 ret
}

// BroLvl_pianlupo_EndOnString_hc17829fb_IsDefined_PIANLUPO_jeep_ride_over (0064FAE0): calls Scr_EndOnString ("jeep ride over"), Scr_EndOnString ("jeep crash"), ScrField_hc17829fb_IsDefined_PIANLUPO, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_TerminateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_GetCurrentThreadHandle, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_passenger", "tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_passenger", "tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_passenger", "tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_passenger", "tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_passenger", "tag_passenger"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the bytes +0xB4, +0xB0 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOnString_hc17829fb_IsDefined_PIANLUPO_jeep_ride_over(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0064FAE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0064FAE6 push 0xFFFFFFFF
    Push(c, 0x357DADu);  // 0064FAE8 push 0x357DAD
    Push(c, c.eax);  // 0064FAED push eax
    c.eax = R32(0x921F04u);  // 0064FAEE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0064FAF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x98u;  // 0064FAFA sub esp, 0x98
    ua = c.eax;
    Push(c, c.ebx);  // 0064FB02 push ebx
    Push(c, c.ebp);  // 0064FB03 push ebp
    Push(c, c.esi);  // 0064FB04 push esi
    Push(c, c.edi);  // 0064FB05 push edi
    if (ua != 0) {  // 0064FB06 jz 0x0064FB0D
        c.ecx = c.eax + 0x4u;  // 0064FB08 lea ecx, [eax+0x04]
        goto loc_0064FB0F;  // 0064FB0B jmp 0x0064FB0F
    }
    c.ecx = 0u;  // 0064FB0D xor ecx, ecx
loc_0064FB0F:
    Push(c, 0x810118u);  // 0064FB0F push 0x810118
    Push(c, c.ecx);  // 0064FB14 push ecx
    c.ecx = R32(c.ecx);  // 0064FB15 mov ecx, [ecx]
    c.eax = c.esp;  // 0064FB17 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0064FB19 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0064FB1D mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0064FB24);  // 0064FB1F call 0x0011D930
    c.eax = R32(0x921F04u);  // 0064FB24 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064FB29 add esp, 0x08
    if (c.eax != 0) {  // 0064FB2E jz 0x0064FB35
        c.ecx = c.eax + 0x4u;  // 0064FB30 lea ecx, [eax+0x04]
        goto loc_0064FB37;  // 0064FB33 jmp 0x0064FB37
    }
    c.ecx = 0u;  // 0064FB35 xor ecx, ecx
loc_0064FB37:
    c.edx = R32(c.ecx);  // 0064FB37 mov edx, [ecx]
    Push(c, 0x812CA0u);  // 0064FB39 push 0x812CA0
    Push(c, c.ecx);  // 0064FB3E push ecx
    c.eax = c.esp;  // 0064FB3F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0064FB41 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0064FB45 mov [eax], edx
    CallAt(c, 0x0011D930, 0x0064FB4C);  // 0064FB47 call 0x0011D930
    c.edi = R32(c.esp + 0xC0u);  // 0064FB4C mov edi, [esp+0xC0]
    c.esp = c.esp + 0x4u;  // 0064FB53 add esp, 0x04
    c.eax = c.esp;  // 0064FB56 mov eax, esp
    c.esi = c.esp + 0x6Bu;  // 0064FB58 lea esi, [esp+0x6B]
    W32(c.esp + 0x14u, c.esp);  // 0064FB5C mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0064FB60 mov [eax], edi
    CallAt(c, 0x00612390, 0x0064FB67);  // 0064FB62 call 0x00612390
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0064FB67 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0064FB69 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 0064FB6E jz 0x0064FBAD
        Push(c, c.edi);  // 0064FB70 push edi
        CallAt(c, 0x0011DB20, 0x0064FB76);  // 0064FB71 call 0x0011DB20
        c.esi = c.eax;  // 0064FB76 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0064FB78 add esp, 0x04
        if (c.esi == 0) {  // 0064FB7D jnz 0x0064FB84
            c.esi = 0x922E94u;  // 0064FB7F mov esi, 0x922E94
        }
        Push(c, 0xC17829FBu);  // 0064FB84 push 0xC17829FB
        c.ecx = c.esi;  // 0064FB89 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0064FB90);  // 0064FB8B call 0x0011DB70
        if (c.eax == 0) {  // 0064FB92 jnz 0x0064FBA1
            Push(c, c.eax);  // 0064FB94 push eax
            Push(c, 0xC17829FBu);  // 0064FB95 push 0xC17829FB
            c.ecx = c.esi;  // 0064FB9A mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0064FBA1);  // 0064FB9C call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0064FBA1 mov eax, [eax]
        Push(c, c.eax);  // 0064FBA3 push eax
        CallAt(c, R32(0x9221A0u), 0x0064FBAA);  // 0064FBA4 call [0x009221A0]
        c.esp = c.esp + 0x4u;  // 0064FBAA add esp, 0x04
    }
    Push(c, c.edi);  // 0064FBAD push edi
    CallAt(c, 0x0011DB20, 0x0064FBB3);  // 0064FBAE call 0x0011DB20
    c.ebp = c.eax;  // 0064FBB3 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0064FBB5 add esp, 0x04
    if (c.ebp == 0) {  // 0064FBBA jnz 0x0064FBC1
        c.ebp = 0x922E94u;  // 0064FBBC mov ebp, 0x922E94
    }
    Push(c, 0xC17829FBu);  // 0064FBC1 push 0xC17829FB
    c.ecx = c.ebp;  // 0064FBC6 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0064FBCD);  // 0064FBC8 call 0x0011DB70
    c.esi = c.eax;  // 0064FBCD mov esi, eax
    if (c.esi == 0) {  // 0064FBD1 jnz 0x0064FBE2
        Push(c, c.eax);  // 0064FBD3 push eax
        Push(c, 0xC17829FBu);  // 0064FBD4 push 0xC17829FB
        c.ecx = c.ebp;  // 0064FBD9 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0064FBE0);  // 0064FBDB call 0x0011EA10
        c.esi = c.eax;  // 0064FBE0 mov esi, eax
    }
    CallAt(c, R32(0x92219Cu), 0x0064FBE8);  // 0064FBE2 call [0x0092219C]
    Push(c, c.edi);  // 0064FBE8 push edi
    W32(c.esi, c.eax);  // 0064FBE9 mov [esi], eax
    CallAt(c, 0x0011DB20, 0x0064FBF0);  // 0064FBEB call 0x0011DB20
    c.esi = c.eax;  // 0064FBF0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0064FBF2 add esp, 0x04
    if (c.esi == 0) {  // 0064FBF7 jnz 0x0064FBFE
        c.esi = 0x922E94u;  // 0064FBF9 mov esi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0064FBFE push 0xF895A04C
    c.ecx = c.esi;  // 0064FC03 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0064FC0A);  // 0064FC05 call 0x0011DB70
    if (c.eax == 0) {  // 0064FC0C jnz 0x0064FC20
        c.eax = R32(0x922EC0u);  // 0064FC0E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0064FC13 push eax
        Push(c, 0xF895A04Cu);  // 0064FC14 push 0xF895A04C
        c.ecx = c.esi;  // 0064FC19 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0064FC20);  // 0064FC1B call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0xC0u);  // 0064FC20 mov ecx, [esp+0xC0]
    c.esi = R32(c.esp + 0xBCu);  // 0064FC27 mov esi, [esp+0xBC]
    W32(c.eax, c.ecx);  // 0064FC2E mov [eax], ecx
loc_0064FC30:
    Push(c, c.edi);  // 0064FC30 push edi
    CallAt(c, 0x0011DB20, 0x0064FC36);  // 0064FC31 call 0x0011DB20
    c.ebp = c.eax;  // 0064FC36 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0064FC38 add esp, 0x04
    if (c.ebp == 0) {  // 0064FC3D jnz 0x0064FC44
        c.ebp = 0x922E94u;  // 0064FC3F mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0064FC44 push 0xF895A04C
    c.ecx = c.ebp;  // 0064FC49 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0064FC50);  // 0064FC4B call 0x0011DB70
    if (c.eax == 0) {  // 0064FC52 jnz 0x0064FC66
        c.eax = R32(0x922EC0u);  // 0064FC54 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0064FC59 push eax
        Push(c, 0xF895A04Cu);  // 0064FC5A push 0xF895A04C
        c.ecx = c.ebp;  // 0064FC5F mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0064FC66);  // 0064FC61 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) {  // 0064FC69 jnz 0x0064FE19
        Push(c, 0x7F5C18u);  // 0064FC6F push 0x7F5C18
        c.ecx = c.esp + 0x1Cu;  // 0064FC74 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0064FC7D);  // 0064FC78 call 0x0011EB50
        Push(c, 0x7F5C18u);  // 0064FC7D push 0x7F5C18
        c.ecx = c.esp + 0x18u;  // 0064FC82 lea ecx, [esp+0x18]
        W32(c.esp + 0xB4u, 0x0u);  // 0064FC86 mov dword ptr [esp+0xB4], 0x00
        CallAt(c, 0x0011EB50, 0x0064FC96);  // 0064FC91 call 0x0011EB50
        c.edx = c.esp + 0x38u;  // 0064FC96 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0064FC9A push edx
        c.ecx = c.esp + 0xBCu;  // 0064FC9B lea ecx, [esp+0xBC]
        W8(c.esp + 0xB4u, uint8_t(0x1u));  // 0064FCA2 mov byte ptr [esp+0xB4], 0x01
        CallAt(c, 0x0011A170, 0x0064FCAF);  // 0064FCAA call 0x0011A170
        Push(c, c.eax);  // 0064FCAF push eax
        c.eax = c.esp + 0x14u;  // 0064FCB0 lea eax, [esp+0x14]
        c.ebx = 0x94CFE0D8u;  // 0064FCB4 mov ebx, 0x94CFE0D8
        Push(c, c.eax);  // 0064FCB9 push eax
        W8(c.esp + 0xB8u, uint8_t(0x2u));  // 0064FCBA mov byte ptr [esp+0xB8], 0x02
        W32(c.esp + 0x68u, c.ebx);  // 0064FCC2 mov [esp+0x68], ebx
        CallAt(c, 0x0011D8B0, 0x0064FCCB);  // 0064FCC6 call 0x0011D8B0
        c.ecx = R32(0x921F04u);  // 0064FCCB mov ecx, [0x00921F04]
        c.esp = c.esp + 0x8u;  // 0064FCD1 add esp, 0x08
        Push(c, c.eax);  // 0064FCD4 push eax
        c.ecx = c.ecx + 0x19Cu;  // 0064FCD5 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0064FCE0);  // 0064FCDB call 0x004641E0
        c.ecx = c.esp + 0x60u;  // 0064FCE0 lea ecx, [esp+0x60]
        Push(c, c.ecx);  // 0064FCE4 push ecx
        c.ebp = c.eax;  // 0064FCE5 mov ebp, eax
        c.edx = c.esp + 0x20u;  // 0064FCE7 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0064FCEB push edx
        c.ecx = c.ebp;  // 0064FCEC mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x0064FCF3);  // 0064FCEE call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 0064FCF3 mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x1Cu);  // 0064FCF6 mov eax, [esp+0x1C]
        if (c.eax == c.ecx) {  // 0064FCFC jnz 0x0064FD24
            c.eax = c.esp + 0x3Cu;  // 0064FCFE lea eax, [esp+0x3C]
            Push(c, c.eax);  // 0064FD02 push eax
            c.ecx = c.esp + 0x88u;  // 0064FD03 lea ecx, [esp+0x88]
            Push(c, c.ecx);  // 0064FD0A push ecx
            c.ecx = c.ebp;  // 0064FD0B mov ecx, ebp
            W32(c.esp + 0x44u, c.ebx);  // 0064FD0D mov [esp+0x44], ebx
            W32(c.esp + 0x48u, 0x0u);  // 0064FD11 mov dword ptr [esp+0x48], 0x00
            CallAt(c, 0x004608A0, 0x0064FD1E);  // 0064FD19 call 0x004608A0
            c.eax = R32(c.eax);  // 0064FD1E mov eax, [eax]
            W32(c.esp + 0x1Cu, c.eax);  // 0064FD20 mov [esp+0x1C], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 0064FD24 mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 0064FD27 movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x18u;  // 0064FD2F lea edx, [esp+0x18]
        Push(c, c.edx);  // 0064FD33 push edx
        c.eax = c.esp + 0x30u;  // 0064FD34 lea eax, [esp+0x30]
        Push(c, c.eax);  // 0064FD38 push eax
        Push(c, c.esi);  // 0064FD39 push esi
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0064FD3A movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0064FD40 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0064FD46 movss [esp+0x40], xmm0
        CallAt(c, R32(0x922620u), 0x0064FD52);  // 0064FD4C call [0x00922620]
        c.ecx = R32(c.esp + 0x38u);  // 0064FD52 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x3Cu);  // 0064FD56 mov edx, [esp+0x3C]
        LoadSS(c, 0, R32(0x922EB8u));  // 0064FD5A movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(c.esp + 0x40u);  // 0064FD62 mov eax, [esp+0x40]
        W32(c.esp + 0x5Cu, c.ecx);  // 0064FD66 mov [esp+0x5C], ecx
        c.ecx = c.esp + 0x20u;  // 0064FD6A lea ecx, [esp+0x20]
        W32(c.esp + 0x60u, c.edx);  // 0064FD6E mov [esp+0x60], edx
        Push(c, c.ecx);  // 0064FD72 push ecx
        c.edx = c.esp + 0x30u;  // 0064FD73 lea edx, [esp+0x30]
        Push(c, c.edx);  // 0064FD77 push edx
        Push(c, c.esi);  // 0064FD78 push esi
        W32(c.esp + 0x70u, c.eax);  // 0064FD79 mov [esp+0x70], eax
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0064FD7D movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0064FD83 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0064FD89 movss [esp+0x40], xmm0
        CallAt(c, R32(0x92261Cu), 0x0064FD95);  // 0064FD8F call [0x0092261C]
        c.eax = R32(c.esp + 0x38u);  // 0064FD95 mov eax, [esp+0x38]
        c.ecx = R32(c.esp + 0x3Cu);  // 0064FD99 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x40u);  // 0064FD9D mov edx, [esp+0x40]
        Push(c, c.ebp);  // 0064FDA1 push ebp
        W32(c.esp + 0x60u, c.eax);  // 0064FDA2 mov [esp+0x60], eax
        c.eax = c.esp + 0x6Cu;  // 0064FDA6 lea eax, [esp+0x6C]
        Push(c, c.eax);  // 0064FDAA push eax
        W32(c.esp + 0x68u, c.ecx);  // 0064FDAB mov [esp+0x68], ecx
        c.ecx = c.esp + 0x64u;  // 0064FDAF lea ecx, [esp+0x64]
        Push(c, c.ecx);  // 0064FDB3 push ecx
        Push(c, 0x54E3B2B6u);  // 0064FDB4 push 0x54E3B2B6
        Push(c, c.edi);  // 0064FDB9 push edi
        W32(c.esp + 0x78u, c.edx);  // 0064FDBA mov [esp+0x78], edx
        CallAt(c, R32(0x9224C0u), 0x0064FDC4);  // 0064FDBE call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 0064FDC4 add esp, 0x2C
        c.ecx = c.esp + 0x38u;  // 0064FDC7 lea ecx, [esp+0x38]
        W8(c.esp + 0xB0u, uint8_t(0x1u));  // 0064FDCB mov byte ptr [esp+0xB0], 0x01
        CallAt(c, 0x0011D640, 0x0064FDD8);  // 0064FDD3 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 0064FDD8 lea ecx, [esp+0x14]
        W8(c.esp + 0xB0u, uint8_t(0x0u));  // 0064FDDC mov byte ptr [esp+0xB0], 0x00
        CallAt(c, 0x0011D640, 0x0064FDE9);  // 0064FDE4 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 0064FDE9 lea ecx, [esp+0x18]
        W32(c.esp + 0xB0u, 0xFFFFFFFFu);  // 0064FDED mov dword ptr [esp+0xB0], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0064FDFD);  // 0064FDF8 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 0064FDFD mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 0064FE02 push eax
        Push(c, c.ecx);  // 0064FE03 push ecx
        c.eax = c.esp;  // 0064FE04 mov eax, esp
        W32(c.esp + 0x64u, c.esp);  // 0064FE06 mov [esp+0x64], esp
        W32(c.eax, c.edi);  // 0064FE0A mov [eax], edi
        CallAt(c, 0x0011E570, 0x0064FE11);  // 0064FE0C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0064FE11 add esp, 0x08
        goto loc_0064FC30;  // 0064FE14 jmp 0x0064FC30
    }
    c.ebx = 0x3u;  // 0064FE19 mov ebx, 0x03
    c.edi = c.edi;  // 0064FE1E mov edi, edi
loc_0064FE20:
    Push(c, c.edi);  // 0064FE20 push edi
    CallAt(c, 0x0011DB20, 0x0064FE26);  // 0064FE21 call 0x0011DB20
    c.ebp = c.eax;  // 0064FE26 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0064FE28 add esp, 0x04
    if (c.ebp == 0) {  // 0064FE2D jnz 0x0064FE34
        c.ebp = 0x922E94u;  // 0064FE2F mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0064FE34 push 0xF895A04C
    c.ecx = c.ebp;  // 0064FE39 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0064FE40);  // 0064FE3B call 0x0011DB70
    if (c.eax == 0) {  // 0064FE42 jnz 0x0064FE56
        c.eax = R32(0x922EC0u);  // 0064FE44 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0064FE49 push eax
        Push(c, 0xF895A04Cu);  // 0064FE4A push 0xF895A04C
        c.ecx = c.ebp;  // 0064FE4F mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0064FE56);  // 0064FE51 call 0x0011EA10
    }
    if (R32(c.eax) == 0x1u) goto loc_0064FED4;  // 0064FE59 jz 0x0064FED4
    Push(c, c.edi);  // 0064FE5B push edi
    CallAt(c, 0x0011DB20, 0x0064FE61);  // 0064FE5C call 0x0011DB20
    c.ebp = c.eax;  // 0064FE61 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0064FE63 add esp, 0x04
    if (c.ebp == 0) {  // 0064FE68 jnz 0x0064FE6F
        c.ebp = 0x922E94u;  // 0064FE6A mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0064FE6F push 0xF895A04C
    c.ecx = c.ebp;  // 0064FE74 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0064FE7B);  // 0064FE76 call 0x0011DB70
    if (c.eax == 0) {  // 0064FE7D jnz 0x0064FE91
        c.eax = R32(0x922EC0u);  // 0064FE7F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0064FE84 push eax
        Push(c, 0xF895A04Cu);  // 0064FE85 push 0xF895A04C
        c.ecx = c.ebp;  // 0064FE8A mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0064FE91);  // 0064FE8C call 0x0011EA10
    }
    if (R32(c.eax) == 0x2u) goto loc_0064FED4;  // 0064FE94 jz 0x0064FED4
    Push(c, c.edi);  // 0064FE96 push edi
    CallAt(c, 0x0011DB20, 0x0064FE9C);  // 0064FE97 call 0x0011DB20
    c.ebp = c.eax;  // 0064FE9C mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0064FE9E add esp, 0x04
    if (c.ebp == 0) {  // 0064FEA3 jnz 0x0064FEAA
        c.ebp = 0x922E94u;  // 0064FEA5 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0064FEAA push 0xF895A04C
    c.ecx = c.ebp;  // 0064FEAF mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0064FEB6);  // 0064FEB1 call 0x0011DB70
    if (c.eax == 0) {  // 0064FEB8 jnz 0x0064FECC
        c.eax = R32(0x922EC0u);  // 0064FEBA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0064FEBF push eax
        Push(c, 0xF895A04Cu);  // 0064FEC0 push 0xF895A04C
        c.ecx = c.ebp;  // 0064FEC5 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0064FECC);  // 0064FEC7 call 0x0011EA10
    }
    if (R32(c.eax) != c.ebx) goto loc_0065007F;  // 0064FECE jnz 0x0065007F
loc_0064FED4:
    Push(c, 0x7F5C18u);  // 0064FED4 push 0x7F5C18
    c.ecx = c.esp + 0x20u;  // 0064FED9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0064FEE2);  // 0064FEDD call 0x0011EB50
    Push(c, 0x7F5C18u);  // 0064FEE2 push 0x7F5C18
    c.ecx = c.esp + 0x18u;  // 0064FEE7 lea ecx, [esp+0x18]
    W32(c.esp + 0xB4u, c.ebx);  // 0064FEEB mov [esp+0xB4], ebx
    CallAt(c, 0x0011EB50, 0x0064FEF7);  // 0064FEF2 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0064FEF7 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0064FEFB push edx
    c.ecx = c.esp + 0xBCu;  // 0064FEFC lea ecx, [esp+0xBC]
    W8(c.esp + 0xB4u, uint8_t(0x4u));  // 0064FF03 mov byte ptr [esp+0xB4], 0x04
    CallAt(c, 0x0011A170, 0x0064FF10);  // 0064FF0B call 0x0011A170
    Push(c, c.eax);  // 0064FF10 push eax
    c.eax = c.esp + 0x60u;  // 0064FF11 lea eax, [esp+0x60]
    Push(c, c.eax);  // 0064FF15 push eax
    W8(c.esp + 0xB8u, uint8_t(0x5u));  // 0064FF16 mov byte ptr [esp+0xB8], 0x05
    W32(c.esp + 0x40u, 0x94CFE0D8u);  // 0064FF1E mov dword ptr [esp+0x40], 0x94CFE0D8
    CallAt(c, 0x0011D8B0, 0x0064FF2B);  // 0064FF26 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0064FF2B mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064FF31 add esp, 0x08
    Push(c, c.eax);  // 0064FF34 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0064FF35 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064FF40);  // 0064FF3B call 0x004641E0
    c.ecx = c.esp + 0x38u;  // 0064FF40 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0064FF44 push ecx
    c.ebp = c.eax;  // 0064FF45 mov ebp, eax
    c.edx = c.esp + 0x1Cu;  // 0064FF47 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0064FF4B push edx
    c.ecx = c.ebp;  // 0064FF4C mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0064FF53);  // 0064FF4E call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0064FF53 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x18u);  // 0064FF56 mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 0064FF5C jnz 0x0064FF88
        c.eax = c.esp + 0x3Cu;  // 0064FF5E lea eax, [esp+0x3C]
        Push(c, c.eax);  // 0064FF62 push eax
        c.ecx = c.esp + 0x88u;  // 0064FF63 lea ecx, [esp+0x88]
        Push(c, c.ecx);  // 0064FF6A push ecx
        c.ecx = c.ebp;  // 0064FF6B mov ecx, ebp
        W32(c.esp + 0x44u, 0x94CFE0D8u);  // 0064FF6D mov dword ptr [esp+0x44], 0x94CFE0D8
        W32(c.esp + 0x48u, 0x0u);  // 0064FF75 mov dword ptr [esp+0x48], 0x00
        CallAt(c, 0x004608A0, 0x0064FF82);  // 0064FF7D call 0x004608A0
        c.eax = R32(c.eax);  // 0064FF82 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 0064FF84 mov [esp+0x18], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 0064FF88 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0064FF8B movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x1Cu;  // 0064FF93 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0064FF97 push edx
    c.eax = c.esp + 0x24u;  // 0064FF98 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0064FF9C push eax
    Push(c, c.esi);  // 0064FF9D push esi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0064FF9E movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0064FFA4 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0064FFAA movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x0064FFB6);  // 0064FFB0 call [0x00922620]
    c.ecx = R32(c.esp + 0x2Cu);  // 0064FFB6 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 0064FFBA mov edx, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 0064FFBE movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x34u);  // 0064FFC6 mov eax, [esp+0x34]
    W32(c.esp + 0x50u, c.ecx);  // 0064FFCA mov [esp+0x50], ecx
    c.ecx = c.esp + 0x20u;  // 0064FFCE lea ecx, [esp+0x20]
    W32(c.esp + 0x54u, c.edx);  // 0064FFD2 mov [esp+0x54], edx
    Push(c, c.ecx);  // 0064FFD6 push ecx
    c.edx = c.esp + 0x3Cu;  // 0064FFD7 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0064FFDB push edx
    Push(c, c.esi);  // 0064FFDC push esi
    W32(c.esp + 0x64u, c.eax);  // 0064FFDD mov [esp+0x64], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0064FFE1 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0064FFE7 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0064FFED movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0064FFF9);  // 0064FFF3 call [0x0092261C]
    c.eax = R32(c.esp + 0x44u);  // 0064FFF9 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0064FFFD mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 00650001 mov edx, [esp+0x4C]
    Push(c, c.ebp);  // 00650005 push ebp
    W32(c.esp + 0x6Cu, c.eax);  // 00650006 mov [esp+0x6C], eax
    c.eax = c.esp + 0x60u;  // 0065000A lea eax, [esp+0x60]
    Push(c, c.eax);  // 0065000E push eax
    W32(c.esp + 0x74u, c.ecx);  // 0065000F mov [esp+0x74], ecx
    c.ecx = c.esp + 0x70u;  // 00650013 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00650017 push ecx
    Push(c, 0x54E3B2B6u);  // 00650018 push 0x54E3B2B6
    Push(c, c.edi);  // 0065001D push edi
    W32(c.esp + 0x84u, c.edx);  // 0065001E mov [esp+0x84], edx
    CallAt(c, R32(0x9224C0u), 0x0065002B);  // 00650025 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0065002B add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 0065002E lea ecx, [esp+0x10]
    W8(c.esp + 0xB0u, uint8_t(0x4u));  // 00650032 mov byte ptr [esp+0xB0], 0x04
    CallAt(c, 0x0011D640, 0x0065003F);  // 0065003A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0065003F lea ecx, [esp+0x14]
    W8(c.esp + 0xB0u, uint8_t((c.ebx & 0xFF)));  // 00650043 mov byte ptr [esp+0xB0], bl
    CallAt(c, 0x0011D640, 0x0065004F);  // 0065004A call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0065004F lea ecx, [esp+0x1C]
    W32(c.esp + 0xB0u, 0xFFFFFFFFu);  // 00650053 mov dword ptr [esp+0xB0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00650063);  // 0065005E call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00650063 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00650068 push eax
    Push(c, c.ecx);  // 00650069 push ecx
    c.eax = c.esp;  // 0065006A mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0065006C mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 00650070 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00650077);  // 00650072 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00650077 add esp, 0x08
    goto loc_0064FE20;  // 0065007A jmp 0x0064FE20
loc_0065007F:
    SetLow8(c.ebx, 0x7u);  // 0065007F mov bl, 0x07
loc_00650081:
    Push(c, c.edi);  // 00650081 push edi
    CallAt(c, 0x0011DB20, 0x00650087);  // 00650082 call 0x0011DB20
    c.ebp = c.eax;  // 00650087 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00650089 add esp, 0x04
    if (c.ebp == 0) {  // 0065008E jnz 0x00650095
        c.ebp = 0x922E94u;  // 00650090 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00650095 push 0xF895A04C
    c.ecx = c.ebp;  // 0065009A mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x006500A1);  // 0065009C call 0x0011DB70
    if (c.eax == 0) {  // 006500A3 jnz 0x006500B7
        c.eax = R32(0x922EC0u);  // 006500A5 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006500AA push eax
        Push(c, 0xF895A04Cu);  // 006500AB push 0xF895A04C
        c.ecx = c.ebp;  // 006500B0 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x006500B7);  // 006500B2 call 0x0011EA10
    }
    if (R32(c.eax) != 0x11u) goto loc_006502B4;  // 006500BA jnz 0x006502B4
    Push(c, 0x7F5C18u);  // 006500C0 push 0x7F5C18
    c.ecx = c.esp + 0x20u;  // 006500C5 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006500CE);  // 006500C9 call 0x0011EB50
    Push(c, 0x7F5C18u);  // 006500CE push 0x7F5C18
    c.ecx = c.esp + 0x18u;  // 006500D3 lea ecx, [esp+0x18]
    W32(c.esp + 0xB4u, 0x6u);  // 006500D7 mov dword ptr [esp+0xB4], 0x06
    CallAt(c, 0x0011EB50, 0x006500E7);  // 006500E2 call 0x0011EB50
    c.edx = c.esp + 0x38u;  // 006500E7 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006500EB push edx
    c.ecx = c.esp + 0xBCu;  // 006500EC lea ecx, [esp+0xBC]
    W8(c.esp + 0xB4u, uint8_t((c.ebx & 0xFF)));  // 006500F3 mov byte ptr [esp+0xB4], bl
    CallAt(c, 0x0011A170, 0x006500FF);  // 006500FA call 0x0011A170
    Push(c, c.eax);  // 006500FF push eax
    c.eax = c.esp + 0x60u;  // 00650100 lea eax, [esp+0x60]
    Push(c, c.eax);  // 00650104 push eax
    W8(c.esp + 0xB8u, uint8_t(0x8u));  // 00650105 mov byte ptr [esp+0xB8], 0x08
    W32(c.esp + 0x18u, 0xA9C00901u);  // 0065010D mov dword ptr [esp+0x18], 0xA9C00901
    CallAt(c, 0x0011D8B0, 0x0065011A);  // 00650115 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0065011A mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00650120 add esp, 0x08
    Push(c, c.eax);  // 00650123 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00650124 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0065012F);  // 0065012A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0065012F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00650133 push ecx
    c.ebp = c.eax;  // 00650134 mov ebp, eax
    c.edx = c.esp + 0x1Cu;  // 00650136 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065013A push edx
    c.ecx = c.ebp;  // 0065013B mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x00650142);  // 0065013D call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 00650142 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x18u);  // 00650145 mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 0065014B jnz 0x00650177
        c.eax = c.esp + 0x3Cu;  // 0065014D lea eax, [esp+0x3C]
        Push(c, c.eax);  // 00650151 push eax
        c.ecx = c.esp + 0x88u;  // 00650152 lea ecx, [esp+0x88]
        Push(c, c.ecx);  // 00650159 push ecx
        c.ecx = c.ebp;  // 0065015A mov ecx, ebp
        W32(c.esp + 0x44u, 0xA9C00901u);  // 0065015C mov dword ptr [esp+0x44], 0xA9C00901
        W32(c.esp + 0x48u, 0x0u);  // 00650164 mov dword ptr [esp+0x48], 0x00
        CallAt(c, 0x004608A0, 0x00650171);  // 0065016C call 0x004608A0
        c.eax = R32(c.eax);  // 00650171 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 00650173 mov [esp+0x18], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 00650177 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0065017A movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x1Cu;  // 00650182 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00650186 push edx
    c.eax = c.esp + 0x24u;  // 00650187 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0065018B push eax
    Push(c, c.esi);  // 0065018C push esi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0065018D movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00650193 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00650199 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x006501A5);  // 0065019F call [0x00922620]
    c.ecx = R32(c.esp + 0x2Cu);  // 006501A5 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 006501A9 mov edx, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 006501AD movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x34u);  // 006501B5 mov eax, [esp+0x34]
    W32(c.esp + 0x50u, c.ecx);  // 006501B9 mov [esp+0x50], ecx
    c.ecx = c.esp + 0x20u;  // 006501BD lea ecx, [esp+0x20]
    W32(c.esp + 0x54u, c.edx);  // 006501C1 mov [esp+0x54], edx
    Push(c, c.ecx);  // 006501C5 push ecx
    c.edx = c.esp + 0x3Cu;  // 006501C6 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006501CA push edx
    Push(c, c.esi);  // 006501CB push esi
    W32(c.esp + 0x64u, c.eax);  // 006501CC mov [esp+0x64], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006501D0 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006501D6 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006501DC movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x006501E8);  // 006501E2 call [0x0092261C]
    c.eax = R32(c.esp + 0x44u);  // 006501E8 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 006501EC mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 006501F0 mov edx, [esp+0x4C]
    Push(c, c.ebp);  // 006501F4 push ebp
    W32(c.esp + 0x6Cu, c.eax);  // 006501F5 mov [esp+0x6C], eax
    c.eax = c.esp + 0x60u;  // 006501F9 lea eax, [esp+0x60]
    Push(c, c.eax);  // 006501FD push eax
    W32(c.esp + 0x74u, c.ecx);  // 006501FE mov [esp+0x74], ecx
    c.ecx = c.esp + 0x70u;  // 00650202 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00650206 push ecx
    Push(c, 0x54E3B2B6u);  // 00650207 push 0x54E3B2B6
    Push(c, c.edi);  // 0065020C push edi
    W32(c.esp + 0x84u, c.edx);  // 0065020D mov [esp+0x84], edx
    CallAt(c, R32(0x9224C0u), 0x0065021A);  // 00650214 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0065021A add esp, 0x2C
    c.ecx = c.esp + 0x38u;  // 0065021D lea ecx, [esp+0x38]
    W8(c.esp + 0xB0u, uint8_t((c.ebx & 0xFF)));  // 00650221 mov byte ptr [esp+0xB0], bl
    CallAt(c, 0x0011D640, 0x0065022D);  // 00650228 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0065022D lea ecx, [esp+0x14]
    W8(c.esp + 0xB0u, uint8_t(0x6u));  // 00650231 mov byte ptr [esp+0xB0], 0x06
    CallAt(c, 0x0011D640, 0x0065023E);  // 00650239 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0065023E lea ecx, [esp+0x1C]
    W32(c.esp + 0xB0u, 0xFFFFFFFFu);  // 00650242 mov dword ptr [esp+0xB0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00650252);  // 0065024D call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00650252 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00650257 push eax
    Push(c, c.ecx);  // 00650258 push ecx
    c.eax = c.esp;  // 00650259 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0065025B mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0065025F mov [eax], edi
    CallAt(c, 0x0011E570, 0x00650266);  // 00650261 call 0x0011E570
    c.ebp = R32(0x922EC0u);  // 00650266 mov ebp, [0x00922EC0]
    Push(c, 0x18u);  // 0065026C push 0x18
    CallAt(c, R32(0x922928u), 0x00650274);  // 0065026E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00650274 add esp, 0x0C
    if (c.eax != 0) {  // 00650279 jz 0x0065029A
        W32(c.eax, 0x7FFBE4u);  // 0065027B mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x64FAE0u);  // 00650281 mov dword ptr [eax+0x04], 0x64FAE0
        W32(c.eax + 0x8u, c.edi);  // 00650288 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0065028B mov [eax+0x0C], esi
        W32(c.eax + 0x10u, 0x1u);  // 0065028E mov dword ptr [eax+0x10], 0x01
        W32(c.eax + 0x14u, c.ebp);  // 00650295 mov [eax+0x14], ebp
        goto loc_0065029C;  // 00650298 jmp 0x0065029C
    }
    c.eax = 0u;  // 0065029A xor eax, eax
loc_0065029C:
    Push(c, 0x0u);  // 0065029C push 0x00
    Push(c, c.eax);  // 0065029E push eax
    Push(c, c.edi);  // 0065029F push edi
    Push(c, 0x0u);  // 006502A0 push 0x00
    Push(c, 0x0u);  // 006502A2 push 0x00
    Push(c, 0x0u);  // 006502A4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006502AC);  // 006502A6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006502AC add esp, 0x18
    goto loc_00650081;  // 006502AF jmp 0x00650081
loc_006502B4:
    SetLow8(c.ebx, 0xAu);  // 006502B4 mov bl, 0x0A
loc_006502B6:
    Push(c, c.edi);  // 006502B6 push edi
    CallAt(c, 0x0011DB20, 0x006502BC);  // 006502B7 call 0x0011DB20
    c.ebp = c.eax;  // 006502BC mov ebp, eax
    c.esp = c.esp + 0x4u;  // 006502BE add esp, 0x04
    if (c.ebp == 0) {  // 006502C3 jnz 0x006502CA
        c.ebp = 0x922E94u;  // 006502C5 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 006502CA push 0xF895A04C
    c.ecx = c.ebp;  // 006502CF mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x006502D6);  // 006502D1 call 0x0011DB70
    if (c.eax == 0) {  // 006502D8 jnz 0x006502EC
        c.eax = R32(0x922EC0u);  // 006502DA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006502DF push eax
        Push(c, 0xF895A04Cu);  // 006502E0 push 0xF895A04C
        c.ecx = c.ebp;  // 006502E5 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x006502EC);  // 006502E7 call 0x0011EA10
    }
    if (R32(c.eax) != 0x12u) goto loc_006504E9;  // 006502EF jnz 0x006504E9
    Push(c, 0x7F5C18u);  // 006502F5 push 0x7F5C18
    c.ecx = c.esp + 0x20u;  // 006502FA lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00650303);  // 006502FE call 0x0011EB50
    Push(c, 0x7F5C18u);  // 00650303 push 0x7F5C18
    c.ecx = c.esp + 0x18u;  // 00650308 lea ecx, [esp+0x18]
    W32(c.esp + 0xB4u, 0x9u);  // 0065030C mov dword ptr [esp+0xB4], 0x09
    CallAt(c, 0x0011EB50, 0x0065031C);  // 00650317 call 0x0011EB50
    c.edx = c.esp + 0x38u;  // 0065031C lea edx, [esp+0x38]
    Push(c, c.edx);  // 00650320 push edx
    c.ecx = c.esp + 0xBCu;  // 00650321 lea ecx, [esp+0xBC]
    W8(c.esp + 0xB4u, uint8_t((c.ebx & 0xFF)));  // 00650328 mov byte ptr [esp+0xB4], bl
    CallAt(c, 0x0011A170, 0x00650334);  // 0065032F call 0x0011A170
    Push(c, c.eax);  // 00650334 push eax
    c.eax = c.esp + 0x60u;  // 00650335 lea eax, [esp+0x60]
    Push(c, c.eax);  // 00650339 push eax
    W8(c.esp + 0xB8u, uint8_t(0xBu));  // 0065033A mov byte ptr [esp+0xB8], 0x0B
    W32(c.esp + 0x18u, 0xAD4E0189u);  // 00650342 mov dword ptr [esp+0x18], 0xAD4E0189
    CallAt(c, 0x0011D8B0, 0x0065034F);  // 0065034A call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 0065034F mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00650355 add esp, 0x08
    Push(c, c.eax);  // 00650358 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00650359 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00650364);  // 0065035F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00650364 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00650368 push ecx
    c.ebp = c.eax;  // 00650369 mov ebp, eax
    c.edx = c.esp + 0x1Cu;  // 0065036B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065036F push edx
    c.ecx = c.ebp;  // 00650370 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x00650377);  // 00650372 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 00650377 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x18u);  // 0065037A mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 00650380 jnz 0x006503AC
        c.eax = c.esp + 0x3Cu;  // 00650382 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 00650386 push eax
        c.ecx = c.esp + 0x88u;  // 00650387 lea ecx, [esp+0x88]
        Push(c, c.ecx);  // 0065038E push ecx
        c.ecx = c.ebp;  // 0065038F mov ecx, ebp
        W32(c.esp + 0x44u, 0xAD4E0189u);  // 00650391 mov dword ptr [esp+0x44], 0xAD4E0189
        W32(c.esp + 0x48u, 0x0u);  // 00650399 mov dword ptr [esp+0x48], 0x00
        CallAt(c, 0x004608A0, 0x006503A6);  // 006503A1 call 0x004608A0
        c.eax = R32(c.eax);  // 006503A6 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 006503A8 mov [esp+0x18], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 006503AC mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 006503AF movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x1Cu;  // 006503B7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006503BB push edx
    c.eax = c.esp + 0x24u;  // 006503BC lea eax, [esp+0x24]
    Push(c, c.eax);  // 006503C0 push eax
    Push(c, c.esi);  // 006503C1 push esi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006503C2 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006503C8 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006503CE movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x006503DA);  // 006503D4 call [0x00922620]
    c.ecx = R32(c.esp + 0x2Cu);  // 006503DA mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 006503DE mov edx, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 006503E2 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x34u);  // 006503EA mov eax, [esp+0x34]
    W32(c.esp + 0x50u, c.ecx);  // 006503EE mov [esp+0x50], ecx
    c.ecx = c.esp + 0x20u;  // 006503F2 lea ecx, [esp+0x20]
    W32(c.esp + 0x54u, c.edx);  // 006503F6 mov [esp+0x54], edx
    Push(c, c.ecx);  // 006503FA push ecx
    c.edx = c.esp + 0x3Cu;  // 006503FB lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006503FF push edx
    Push(c, c.esi);  // 00650400 push esi
    W32(c.esp + 0x64u, c.eax);  // 00650401 mov [esp+0x64], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00650405 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0065040B movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00650411 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0065041D);  // 00650417 call [0x0092261C]
    c.eax = R32(c.esp + 0x44u);  // 0065041D mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00650421 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 00650425 mov edx, [esp+0x4C]
    Push(c, c.ebp);  // 00650429 push ebp
    W32(c.esp + 0x6Cu, c.eax);  // 0065042A mov [esp+0x6C], eax
    c.eax = c.esp + 0x60u;  // 0065042E lea eax, [esp+0x60]
    Push(c, c.eax);  // 00650432 push eax
    W32(c.esp + 0x74u, c.ecx);  // 00650433 mov [esp+0x74], ecx
    c.ecx = c.esp + 0x70u;  // 00650437 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0065043B push ecx
    Push(c, 0x54E3B2B6u);  // 0065043C push 0x54E3B2B6
    Push(c, c.edi);  // 00650441 push edi
    W32(c.esp + 0x84u, c.edx);  // 00650442 mov [esp+0x84], edx
    CallAt(c, R32(0x9224C0u), 0x0065044F);  // 00650449 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0065044F add esp, 0x2C
    c.ecx = c.esp + 0x38u;  // 00650452 lea ecx, [esp+0x38]
    W8(c.esp + 0xB0u, uint8_t((c.ebx & 0xFF)));  // 00650456 mov byte ptr [esp+0xB0], bl
    CallAt(c, 0x0011D640, 0x00650462);  // 0065045D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00650462 lea ecx, [esp+0x14]
    W8(c.esp + 0xB0u, uint8_t(0x9u));  // 00650466 mov byte ptr [esp+0xB0], 0x09
    CallAt(c, 0x0011D640, 0x00650473);  // 0065046E call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00650473 lea ecx, [esp+0x1C]
    W32(c.esp + 0xB0u, 0xFFFFFFFFu);  // 00650477 mov dword ptr [esp+0xB0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00650487);  // 00650482 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00650487 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0065048C push eax
    Push(c, c.ecx);  // 0065048D push ecx
    c.eax = c.esp;  // 0065048E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00650490 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 00650494 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0065049B);  // 00650496 call 0x0011E570
    c.ebp = R32(0x922EC0u);  // 0065049B mov ebp, [0x00922EC0]
    Push(c, 0x18u);  // 006504A1 push 0x18
    CallAt(c, R32(0x922928u), 0x006504A9);  // 006504A3 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 006504A9 add esp, 0x0C
    if (c.eax != 0) {  // 006504AE jz 0x006504CF
        W32(c.eax, 0x7FFBE4u);  // 006504B0 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x64FAE0u);  // 006504B6 mov dword ptr [eax+0x04], 0x64FAE0
        W32(c.eax + 0x8u, c.edi);  // 006504BD mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 006504C0 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, 0x1u);  // 006504C3 mov dword ptr [eax+0x10], 0x01
        W32(c.eax + 0x14u, c.ebp);  // 006504CA mov [eax+0x14], ebp
        goto loc_006504D1;  // 006504CD jmp 0x006504D1
    }
    c.eax = 0u;  // 006504CF xor eax, eax
loc_006504D1:
    Push(c, 0x0u);  // 006504D1 push 0x00
    Push(c, c.eax);  // 006504D3 push eax
    Push(c, c.edi);  // 006504D4 push edi
    Push(c, 0x0u);  // 006504D5 push 0x00
    Push(c, 0x0u);  // 006504D7 push 0x00
    Push(c, 0x0u);  // 006504D9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006504E1);  // 006504DB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006504E1 add esp, 0x18
    goto loc_006502B6;  // 006504E4 jmp 0x006502B6
loc_006504E9:
    Push(c, c.edi);  // 006504E9 push edi
    CallAt(c, 0x0011DB20, 0x006504EF);  // 006504EA call 0x0011DB20
    c.ebp = c.eax;  // 006504EF mov ebp, eax
    c.esp = c.esp + 0x4u;  // 006504F1 add esp, 0x04
    if (c.ebp == 0) {  // 006504F6 jnz 0x006504FD
        c.ebp = 0x922E94u;  // 006504F8 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 006504FD push 0xF895A04C
    c.ecx = c.ebp;  // 00650502 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00650509);  // 00650504 call 0x0011DB70
    if (c.eax == 0) {  // 0065050B jnz 0x0065051F
        c.eax = R32(0x922EC0u);  // 0065050D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00650512 push eax
        Push(c, 0xF895A04Cu);  // 00650513 push 0xF895A04C
        c.ecx = c.ebp;  // 00650518 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0065051F);  // 0065051A call 0x0011EA10
    }
    if (R32(c.eax) == 0x13u) {  // 00650522 jnz 0x006506D5
        Push(c, 0x7F5C18u);  // 00650528 push 0x7F5C18
        c.ecx = c.esp + 0x64u;  // 0065052D lea ecx, [esp+0x64]
        CallAt(c, 0x0011EB50, 0x00650536);  // 00650531 call 0x0011EB50
        Push(c, 0x7F5C18u);  // 00650536 push 0x7F5C18
        c.ecx = c.esp + 0x6Cu;  // 0065053B lea ecx, [esp+0x6C]
        W32(c.esp + 0xB4u, 0xCu);  // 0065053F mov dword ptr [esp+0xB4], 0x0C
        CallAt(c, 0x0011EB50, 0x0065054F);  // 0065054A call 0x0011EB50
        c.edx = c.esp + 0x8Cu;  // 0065054F lea edx, [esp+0x8C]
        SetLow8(c.ebx, 0xDu);  // 00650556 mov bl, 0x0D
        Push(c, c.edx);  // 00650558 push edx
        c.ecx = c.esp + 0xBCu;  // 00650559 lea ecx, [esp+0xBC]
        W8(c.esp + 0xB4u, uint8_t((c.ebx & 0xFF)));  // 00650560 mov byte ptr [esp+0xB4], bl
        CallAt(c, 0x0011A170, 0x0065056C);  // 00650567 call 0x0011A170
        c.ecx = c.esp + 0x10u;  // 0065056C lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00650570 push ecx
        Push(c, c.eax);  // 00650571 push eax
        c.edx = c.esp + 0x44u;  // 00650572 lea edx, [esp+0x44]
        Push(c, c.edx);  // 00650576 push edx
        W8(c.esp + 0xBCu, uint8_t(0xEu));  // 00650577 mov byte ptr [esp+0xBC], 0x0E
        W32(c.esp + 0x1Cu, 0x42E56607u);  // 0065057F mov dword ptr [esp+0x1C], 0x42E56607
        CallAt(c, 0x0011D8B0, 0x0065058C);  // 00650587 call 0x0011D8B0
        c.ecx = R32(0x921F04u);  // 0065058C mov ecx, [0x00921F04]
        c.esp = c.esp + 0x8u;  // 00650592 add esp, 0x08
        Push(c, c.eax);  // 00650595 push eax
        c.ecx = c.ecx + 0x19Cu;  // 00650596 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x006505A1);  // 0065059C call 0x004641E0
        c.ecx = c.eax;  // 006505A1 mov ecx, eax
        CallAt(c, 0x00461030, 0x006505A8);  // 006505A3 call 0x00461030
        c.ebp = R32(c.eax);  // 006505A8 mov ebp, [eax]
        LoadSS(c, 0, R32(0x922EB8u));  // 006505AA movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x60u;  // 006505B2 lea eax, [esp+0x60]
        Push(c, c.eax);  // 006505B6 push eax
        c.ecx = c.esp + 0x7Cu;  // 006505B7 lea ecx, [esp+0x7C]
        Push(c, c.ecx);  // 006505BB push ecx
        Push(c, c.esi);  // 006505BC push esi
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 006505BD movss [esp+0x84], xmm0
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 006505C6 movss [esp+0x88], xmm0
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 006505CF movss [esp+0x8C], xmm0
        CallAt(c, R32(0x922620u), 0x006505DE);  // 006505D8 call [0x00922620]
        c.edx = R32(c.esp + 0x84u);  // 006505DE mov edx, [esp+0x84]
        c.eax = R32(c.esp + 0x88u);  // 006505E5 mov eax, [esp+0x88]
        LoadSS(c, 0, R32(0x922EB8u));  // 006505EC movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x8Cu);  // 006505F4 mov ecx, [esp+0x8C]
        W32(c.esp + 0x9Cu, c.edx);  // 006505FB mov [esp+0x9C], edx
        c.edx = c.esp + 0x74u;  // 00650602 lea edx, [esp+0x74]
        W32(c.esp + 0xA0u, c.eax);  // 00650606 mov [esp+0xA0], eax
        Push(c, c.edx);  // 0065060D push edx
        c.eax = c.esp + 0x7Cu;  // 0065060E lea eax, [esp+0x7C]
        Push(c, c.eax);  // 00650612 push eax
        Push(c, c.esi);  // 00650613 push esi
        W32(c.esp + 0xB0u, c.ecx);  // 00650614 mov [esp+0xB0], ecx
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0065061B movss [esp+0x84], xmm0
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 00650624 movss [esp+0x88], xmm0
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0065062D movss [esp+0x8C], xmm0
        CallAt(c, R32(0x92261Cu), 0x0065063C);  // 00650636 call [0x0092261C]
        c.ecx = R32(c.esp + 0x84u);  // 0065063C mov ecx, [esp+0x84]
        c.edx = R32(c.esp + 0x88u);  // 00650643 mov edx, [esp+0x88]
        c.eax = R32(c.esp + 0x8Cu);  // 0065064A mov eax, [esp+0x8C]
        Push(c, c.ebp);  // 00650651 push ebp
        W32(c.esp + 0xB8u, c.ecx);  // 00650652 mov [esp+0xB8], ecx
        c.ecx = c.esp + 0xACu;  // 00650659 lea ecx, [esp+0xAC]
        Push(c, c.ecx);  // 00650660 push ecx
        W32(c.esp + 0xC0u, c.edx);  // 00650661 mov [esp+0xC0], edx
        c.edx = c.esp + 0xBCu;  // 00650668 lea edx, [esp+0xBC]
        Push(c, c.edx);  // 0065066F push edx
        Push(c, 0x54E3B2B6u);  // 00650670 push 0x54E3B2B6
        Push(c, c.edi);  // 00650675 push edi
        W32(c.esp + 0xD0u, c.eax);  // 00650676 mov [esp+0xD0], eax
        CallAt(c, R32(0x9224C0u), 0x00650683);  // 0065067D call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 00650683 add esp, 0x2C
        c.ecx = c.esp + 0x8Cu;  // 00650686 lea ecx, [esp+0x8C]
        W8(c.esp + 0xB0u, uint8_t((c.ebx & 0xFF)));  // 0065068D mov byte ptr [esp+0xB0], bl
        CallAt(c, 0x0011D640, 0x00650699);  // 00650694 call 0x0011D640
        c.ecx = c.esp + 0x68u;  // 00650699 lea ecx, [esp+0x68]
        W8(c.esp + 0xB0u, uint8_t(0xCu));  // 0065069D mov byte ptr [esp+0xB0], 0x0C
        CallAt(c, 0x0011D640, 0x006506AA);  // 006506A5 call 0x0011D640
        W32(c.esp + 0xB0u, 0xFFFFFFFFu);  // 006506AA mov dword ptr [esp+0xB0], 0xFFFFFFFF
        c.ecx = c.esp + 0x60u;  // 006506B5 lea ecx, [esp+0x60]
        CallAt(c, 0x0011D640, 0x006506BE);  // 006506B9 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 006506BE mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 006506C3 push eax
        Push(c, c.ecx);  // 006506C4 push ecx
        c.eax = c.esp;  // 006506C5 mov eax, esp
        W32(c.esp + 0x64u, c.esp);  // 006506C7 mov [esp+0x64], esp
        W32(c.eax, c.edi);  // 006506CB mov [eax], edi
        CallAt(c, 0x0011E570, 0x006506D2);  // 006506CD call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006506D2 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0xA8u);  // 006506D5 mov ecx, [esp+0xA8]
    c.edi = Pop(c);  // 006506DC pop edi
    c.esi = Pop(c);  // 006506DD pop esi
    c.ebp = Pop(c);  // 006506DE pop ebp
    W32(c.fs_base, c.ecx);  // 006506DF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006506E6 pop ebx
    c.esp = c.esp + 0xA4u;  // 006506E7 add esp, 0xA4
    return Ret(c);  // 006506ED ret
}

// BroLvl_pianlupo_EndOnString_ScrIface_Jump9E8_jeep_ride_over (006506F0): calls Scr_EndOnString ("jeep ride over"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_TerminateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_GetCurrentThreadHandle, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_passenger2", "tag_passenger2"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_passenger2", "tag_passenger2"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_passenger2", "tag_passenger2"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_passenger2", "tag_passenger2"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname ("tag_passenger2", "tag_passenger2"), Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the bytes +0xB0, +0xAC of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOnString_ScrIface_Jump9E8_jeep_ride_over(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006506F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006506F6 push 0xFFFFFFFF
    Push(c, 0x357E4Au);  // 006506F8 push 0x357E4A
    Push(c, c.eax);  // 006506FD push eax
    c.eax = R32(0x921F04u);  // 006506FE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 00650703 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x94u;  // 0065070A sub esp, 0x94
    ua = c.eax;
    Push(c, c.ebx);  // 00650712 push ebx
    Push(c, c.ebp);  // 00650713 push ebp
    Push(c, c.esi);  // 00650714 push esi
    Push(c, c.edi);  // 00650715 push edi
    if (ua != 0) {  // 00650716 jz 0x0065071D
        c.ecx = c.eax + 0x4u;  // 00650718 lea ecx, [eax+0x04]
        goto loc_0065071F;  // 0065071B jmp 0x0065071F
    }
    c.ecx = 0u;  // 0065071D xor ecx, ecx
loc_0065071F:
    Push(c, 0x810118u);  // 0065071F push 0x810118
    Push(c, c.ecx);  // 00650724 push ecx
    c.ecx = R32(c.ecx);  // 00650725 mov ecx, [ecx]
    c.eax = c.esp;  // 00650727 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00650729 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0065072D mov [eax], ecx
    CallAt(c, 0x0011D930, 0x00650734);  // 0065072F call 0x0011D930
    c.esi = R32(c.esp + 0xBCu);  // 00650734 mov esi, [esp+0xBC]
    Push(c, c.esi);  // 0065073B push esi
    CallAt(c, 0x0011DB20, 0x00650741);  // 0065073C call 0x0011DB20
    c.edi = c.eax;  // 00650741 mov edi, eax
    c.esp = c.esp + 0xCu;  // 00650743 add esp, 0x0C
    if (c.edi == 0) {  // 00650748 jnz 0x0065074F
        c.edi = 0x922E94u;  // 0065074A mov edi, 0x922E94
    }
    Push(c, 0xC17829FBu);  // 0065074F push 0xC17829FB
    c.ecx = c.edi;  // 00650754 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0065075B);  // 00650756 call 0x0011DB70
    if (c.eax == 0) {  // 0065075D jnz 0x0065076C
        Push(c, c.eax);  // 0065075F push eax
        Push(c, 0xC17829FBu);  // 00650760 push 0xC17829FB
        c.ecx = c.edi;  // 00650765 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0065076C);  // 00650767 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0065076C mov eax, [eax]
    Push(c, c.eax);  // 0065076E push eax
    CallAt(c, R32(0x9221A0u), 0x00650775);  // 0065076F call [0x009221A0]
    Push(c, c.esi);  // 00650775 push esi
    CallAt(c, 0x0011DB20, 0x0065077B);  // 00650776 call 0x0011DB20
    c.edi = c.eax;  // 0065077B mov edi, eax
    c.esp = c.esp + 0x8u;  // 0065077D add esp, 0x08
    if (c.edi == 0) {  // 00650782 jnz 0x00650789
        c.edi = 0x922E94u;  // 00650784 mov edi, 0x922E94
    }
    Push(c, 0xC17829FBu);  // 00650789 push 0xC17829FB
    c.ecx = c.edi;  // 0065078E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00650795);  // 00650790 call 0x0011DB70
    c.ebp = c.eax;  // 00650795 mov ebp, eax
    if (c.ebp == 0) {  // 00650799 jnz 0x006507AA
        Push(c, c.eax);  // 0065079B push eax
        Push(c, 0xC17829FBu);  // 0065079C push 0xC17829FB
        c.ecx = c.edi;  // 006507A1 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006507A8);  // 006507A3 call 0x0011EA10
        c.ebp = c.eax;  // 006507A8 mov ebp, eax
    }
    CallAt(c, R32(0x92219Cu), 0x006507B0);  // 006507AA call [0x0092219C]
    Push(c, c.esi);  // 006507B0 push esi
    W32(c.ebp, c.eax);  // 006507B1 mov [ebp], eax
    CallAt(c, 0x0011DB20, 0x006507B9);  // 006507B4 call 0x0011DB20
    c.edi = c.eax;  // 006507B9 mov edi, eax
    c.esp = c.esp + 0x4u;  // 006507BB add esp, 0x04
    if (c.edi == 0) {  // 006507C0 jnz 0x006507C7
        c.edi = 0x922E94u;  // 006507C2 mov edi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 006507C7 push 0xF895A04C
    c.ecx = c.edi;  // 006507CC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006507D3);  // 006507CE call 0x0011DB70
    if (c.eax == 0) {  // 006507D5 jnz 0x006507E9
        c.eax = R32(0x922EC0u);  // 006507D7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006507DC push eax
        Push(c, 0xF895A04Cu);  // 006507DD push 0xF895A04C
        c.ecx = c.edi;  // 006507E2 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006507E9);  // 006507E4 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0xBCu);  // 006507E9 mov edx, [esp+0xBC]
    c.edi = R32(c.esp + 0xB8u);  // 006507F0 mov edi, [esp+0xB8]
    W32(c.eax, c.edx);  // 006507F7 mov [eax], edx
    c.esp = c.esp;  // 006507F9 lea esp, [esp]
loc_00650800:
    Push(c, c.esi);  // 00650800 push esi
    CallAt(c, 0x0011DB20, 0x00650806);  // 00650801 call 0x0011DB20
    c.ebp = c.eax;  // 00650806 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00650808 add esp, 0x04
    if (c.ebp == 0) {  // 0065080D jnz 0x00650814
        c.ebp = 0x922E94u;  // 0065080F mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00650814 push 0xF895A04C
    c.ecx = c.ebp;  // 00650819 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00650820);  // 0065081B call 0x0011DB70
    if (c.eax == 0) {  // 00650822 jnz 0x00650836
        c.eax = R32(0x922EC0u);  // 00650824 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00650829 push eax
        Push(c, 0xF895A04Cu);  // 0065082A push 0xF895A04C
        c.ecx = c.ebp;  // 0065082F mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00650836);  // 00650831 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) {  // 00650839 jnz 0x006509EC
        Push(c, 0x7F5C08u);  // 0065083F push 0x7F5C08
        c.ecx = c.esp + 0x14u;  // 00650844 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0065084D);  // 00650848 call 0x0011EB50
        Push(c, 0x7F5C08u);  // 0065084D push 0x7F5C08
        c.ecx = c.esp + 0x18u;  // 00650852 lea ecx, [esp+0x18]
        W32(c.esp + 0xB0u, 0x0u);  // 00650856 mov dword ptr [esp+0xB0], 0x00
        CallAt(c, 0x0011EB50, 0x00650866);  // 00650861 call 0x0011EB50
        c.eax = c.esp + 0x38u;  // 00650866 lea eax, [esp+0x38]
        Push(c, c.eax);  // 0065086A push eax
        c.ecx = c.esp + 0xB8u;  // 0065086B lea ecx, [esp+0xB8]
        W8(c.esp + 0xB0u, uint8_t(0x1u));  // 00650872 mov byte ptr [esp+0xB0], 0x01
        CallAt(c, 0x0011A170, 0x0065087F);  // 0065087A call 0x0011A170
        Push(c, c.eax);  // 0065087F push eax
        c.ecx = c.esp + 0x20u;  // 00650880 lea ecx, [esp+0x20]
        c.ebx = 0x66022405u;  // 00650884 mov ebx, 0x66022405
        Push(c, c.ecx);  // 00650889 push ecx
        W8(c.esp + 0xB4u, uint8_t(0x2u));  // 0065088A mov byte ptr [esp+0xB4], 0x02
        W32(c.esp + 0x64u, c.ebx);  // 00650892 mov [esp+0x64], ebx
        CallAt(c, 0x0011D8B0, 0x0065089B);  // 00650896 call 0x0011D8B0
        c.ecx = R32(0x921F04u);  // 0065089B mov ecx, [0x00921F04]
        c.esp = c.esp + 0x8u;  // 006508A1 add esp, 0x08
        Push(c, c.eax);  // 006508A4 push eax
        c.ecx = c.ecx + 0x19Cu;  // 006508A5 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x006508B0);  // 006508AB call 0x004641E0
        c.ebp = c.eax;  // 006508B0 mov ebp, eax
        c.edx = c.esp + 0x5Cu;  // 006508B2 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 006508B6 push edx
        c.eax = c.esp + 0x1Cu;  // 006508B7 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 006508BB push eax
        c.ecx = c.ebp;  // 006508BC mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x006508C3);  // 006508BE call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 006508C3 mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x18u);  // 006508C6 mov eax, [esp+0x18]
        if (c.eax == c.ecx) {  // 006508CC jnz 0x006508F4
            c.ecx = c.esp + 0x3Cu;  // 006508CE lea ecx, [esp+0x3C]
            Push(c, c.ecx);  // 006508D2 push ecx
            c.edx = c.esp + 0x84u;  // 006508D3 lea edx, [esp+0x84]
            Push(c, c.edx);  // 006508DA push edx
            c.ecx = c.ebp;  // 006508DB mov ecx, ebp
            W32(c.esp + 0x44u, c.ebx);  // 006508DD mov [esp+0x44], ebx
            W32(c.esp + 0x48u, 0x0u);  // 006508E1 mov dword ptr [esp+0x48], 0x00
            CallAt(c, 0x004608A0, 0x006508EE);  // 006508E9 call 0x004608A0
            c.eax = R32(c.eax);  // 006508EE mov eax, [eax]
            W32(c.esp + 0x18u, c.eax);  // 006508F0 mov [esp+0x18], eax
        }
        c.ebp = R32(c.eax + 0xCu);  // 006508F4 mov ebp, [eax+0x0C]
        LoadSS(c, 0, R32(0x922EB8u));  // 006508F7 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x10u;  // 006508FF lea eax, [esp+0x10]
        Push(c, c.eax);  // 00650903 push eax
        c.ecx = c.esp + 0x30u;  // 00650904 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00650908 push ecx
        Push(c, c.edi);  // 00650909 push edi
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0065090A movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00650910 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00650916 movss [esp+0x40], xmm0
        CallAt(c, R32(0x922620u), 0x00650922);  // 0065091C call [0x00922620]
        c.edx = R32(c.esp + 0x38u);  // 00650922 mov edx, [esp+0x38]
        c.eax = R32(c.esp + 0x3Cu);  // 00650926 mov eax, [esp+0x3C]
        LoadSS(c, 0, R32(0x922EB8u));  // 0065092A movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x40u);  // 00650932 mov ecx, [esp+0x40]
        W32(c.esp + 0x50u, c.edx);  // 00650936 mov [esp+0x50], edx
        c.edx = c.esp + 0x20u;  // 0065093A lea edx, [esp+0x20]
        W32(c.esp + 0x54u, c.eax);  // 0065093E mov [esp+0x54], eax
        Push(c, c.edx);  // 00650942 push edx
        c.eax = c.esp + 0x30u;  // 00650943 lea eax, [esp+0x30]
        Push(c, c.eax);  // 00650947 push eax
        Push(c, c.edi);  // 00650948 push edi
        W32(c.esp + 0x64u, c.ecx);  // 00650949 mov [esp+0x64], ecx
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0065094D movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00650953 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00650959 movss [esp+0x40], xmm0
        CallAt(c, R32(0x92261Cu), 0x00650965);  // 0065095F call [0x0092261C]
        c.ecx = R32(c.esp + 0x38u);  // 00650965 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x3Cu);  // 00650969 mov edx, [esp+0x3C]
        c.eax = R32(c.esp + 0x40u);  // 0065096D mov eax, [esp+0x40]
        Push(c, c.ebp);  // 00650971 push ebp
        W32(c.esp + 0x6Cu, c.ecx);  // 00650972 mov [esp+0x6C], ecx
        c.ecx = c.esp + 0x60u;  // 00650976 lea ecx, [esp+0x60]
        Push(c, c.ecx);  // 0065097A push ecx
        W32(c.esp + 0x74u, c.edx);  // 0065097B mov [esp+0x74], edx
        c.edx = c.esp + 0x70u;  // 0065097F lea edx, [esp+0x70]
        Push(c, c.edx);  // 00650983 push edx
        Push(c, 0x54E3B2B6u);  // 00650984 push 0x54E3B2B6
        Push(c, c.esi);  // 00650989 push esi
        W32(c.esp + 0x84u, c.eax);  // 0065098A mov [esp+0x84], eax
        CallAt(c, R32(0x9224C0u), 0x00650997);  // 00650991 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 00650997 add esp, 0x2C
        c.ecx = c.esp + 0x38u;  // 0065099A lea ecx, [esp+0x38]
        W8(c.esp + 0xACu, uint8_t(0x1u));  // 0065099E mov byte ptr [esp+0xAC], 0x01
        CallAt(c, 0x0011D640, 0x006509AB);  // 006509A6 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 006509AB lea ecx, [esp+0x14]
        W8(c.esp + 0xACu, uint8_t(0x0u));  // 006509AF mov byte ptr [esp+0xAC], 0x00
        CallAt(c, 0x0011D640, 0x006509BC);  // 006509B7 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 006509BC lea ecx, [esp+0x10]
        W32(c.esp + 0xACu, 0xFFFFFFFFu);  // 006509C0 mov dword ptr [esp+0xAC], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006509D0);  // 006509CB call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 006509D0 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 006509D5 push eax
        Push(c, c.ecx);  // 006509D6 push ecx
        c.eax = c.esp;  // 006509D7 mov eax, esp
        W32(c.esp + 0x68u, c.esp);  // 006509D9 mov [esp+0x68], esp
        W32(c.eax, c.esi);  // 006509DD mov [eax], esi
        CallAt(c, 0x0011E570, 0x006509E4);  // 006509DF call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006509E4 add esp, 0x08
        goto loc_00650800;  // 006509E7 jmp 0x00650800
    }
    c.ebx = 0x3u;  // 006509EC mov ebx, 0x03
loc_006509F1:
    Push(c, c.esi);  // 006509F1 push esi
    CallAt(c, 0x0011DB20, 0x006509F7);  // 006509F2 call 0x0011DB20
    c.ebp = c.eax;  // 006509F7 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 006509F9 add esp, 0x04
    if (c.ebp == 0) {  // 006509FE jnz 0x00650A05
        c.ebp = 0x922E94u;  // 00650A00 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00650A05 push 0xF895A04C
    c.ecx = c.ebp;  // 00650A0A mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00650A11);  // 00650A0C call 0x0011DB70
    if (c.eax == 0) {  // 00650A13 jnz 0x00650A27
        c.eax = R32(0x922EC0u);  // 00650A15 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00650A1A push eax
        Push(c, 0xF895A04Cu);  // 00650A1B push 0xF895A04C
        c.ecx = c.ebp;  // 00650A20 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00650A27);  // 00650A22 call 0x0011EA10
    }
    if (R32(c.eax) == 0x1u) goto loc_00650AA5;  // 00650A2A jz 0x00650AA5
    Push(c, c.esi);  // 00650A2C push esi
    CallAt(c, 0x0011DB20, 0x00650A32);  // 00650A2D call 0x0011DB20
    c.ebp = c.eax;  // 00650A32 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00650A34 add esp, 0x04
    if (c.ebp == 0) {  // 00650A39 jnz 0x00650A40
        c.ebp = 0x922E94u;  // 00650A3B mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00650A40 push 0xF895A04C
    c.ecx = c.ebp;  // 00650A45 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00650A4C);  // 00650A47 call 0x0011DB70
    if (c.eax == 0) {  // 00650A4E jnz 0x00650A62
        c.eax = R32(0x922EC0u);  // 00650A50 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00650A55 push eax
        Push(c, 0xF895A04Cu);  // 00650A56 push 0xF895A04C
        c.ecx = c.ebp;  // 00650A5B mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00650A62);  // 00650A5D call 0x0011EA10
    }
    if (R32(c.eax) == 0x2u) goto loc_00650AA5;  // 00650A65 jz 0x00650AA5
    Push(c, c.esi);  // 00650A67 push esi
    CallAt(c, 0x0011DB20, 0x00650A6D);  // 00650A68 call 0x0011DB20
    c.ebp = c.eax;  // 00650A6D mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00650A6F add esp, 0x04
    if (c.ebp == 0) {  // 00650A74 jnz 0x00650A7B
        c.ebp = 0x922E94u;  // 00650A76 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00650A7B push 0xF895A04C
    c.ecx = c.ebp;  // 00650A80 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00650A87);  // 00650A82 call 0x0011DB70
    if (c.eax == 0) {  // 00650A89 jnz 0x00650A9D
        c.eax = R32(0x922EC0u);  // 00650A8B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00650A90 push eax
        Push(c, 0xF895A04Cu);  // 00650A91 push 0xF895A04C
        c.ecx = c.ebp;  // 00650A96 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00650A9D);  // 00650A98 call 0x0011EA10
    }
    if (R32(c.eax) != c.ebx) goto loc_00650C4D;  // 00650A9F jnz 0x00650C4D
loc_00650AA5:
    Push(c, 0x7F5C08u);  // 00650AA5 push 0x7F5C08
    c.ecx = c.esp + 0x1Cu;  // 00650AAA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00650AB3);  // 00650AAE call 0x0011EB50
    Push(c, 0x7F5C08u);  // 00650AB3 push 0x7F5C08
    c.ecx = c.esp + 0x18u;  // 00650AB8 lea ecx, [esp+0x18]
    W32(c.esp + 0xB0u, c.ebx);  // 00650ABC mov [esp+0xB0], ebx
    CallAt(c, 0x0011EB50, 0x00650AC8);  // 00650AC3 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00650AC8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00650ACC push eax
    c.ecx = c.esp + 0xB8u;  // 00650ACD lea ecx, [esp+0xB8]
    W8(c.esp + 0xB0u, uint8_t(0x4u));  // 00650AD4 mov byte ptr [esp+0xB0], 0x04
    CallAt(c, 0x0011A170, 0x00650AE1);  // 00650ADC call 0x0011A170
    Push(c, c.eax);  // 00650AE1 push eax
    c.ecx = c.esp + 0x64u;  // 00650AE2 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00650AE6 push ecx
    W8(c.esp + 0xB4u, uint8_t(0x5u));  // 00650AE7 mov byte ptr [esp+0xB4], 0x05
    W32(c.esp + 0x40u, 0x66022405u);  // 00650AEF mov dword ptr [esp+0x40], 0x66022405
    CallAt(c, 0x0011D8B0, 0x00650AFC);  // 00650AF7 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 00650AFC mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00650B02 add esp, 0x08
    Push(c, c.eax);  // 00650B05 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00650B06 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00650B11);  // 00650B0C call 0x004641E0
    c.ebp = c.eax;  // 00650B11 mov ebp, eax
    c.edx = c.esp + 0x38u;  // 00650B13 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00650B17 push edx
    c.eax = c.esp + 0x14u;  // 00650B18 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00650B1C push eax
    c.ecx = c.ebp;  // 00650B1D mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x00650B24);  // 00650B1F call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 00650B24 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00650B27 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00650B2D jnz 0x00650B59
        c.ecx = c.esp + 0x3Cu;  // 00650B2F lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 00650B33 push ecx
        c.edx = c.esp + 0x84u;  // 00650B34 lea edx, [esp+0x84]
        Push(c, c.edx);  // 00650B3B push edx
        c.ecx = c.ebp;  // 00650B3C mov ecx, ebp
        W32(c.esp + 0x44u, 0x66022405u);  // 00650B3E mov dword ptr [esp+0x44], 0x66022405
        W32(c.esp + 0x48u, 0x0u);  // 00650B46 mov dword ptr [esp+0x48], 0x00
        CallAt(c, 0x004608A0, 0x00650B53);  // 00650B4E call 0x004608A0
        c.eax = R32(c.eax);  // 00650B53 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 00650B55 mov [esp+0x10], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 00650B59 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00650B5C movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 00650B64 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00650B68 push eax
    c.ecx = c.esp + 0x24u;  // 00650B69 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00650B6D push ecx
    Push(c, c.edi);  // 00650B6E push edi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00650B6F movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00650B75 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00650B7B movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x00650B87);  // 00650B81 call [0x00922620]
    c.edx = R32(c.esp + 0x2Cu);  // 00650B87 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 00650B8B mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 00650B8F movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x34u);  // 00650B97 mov ecx, [esp+0x34]
    W32(c.esp + 0x5Cu, c.edx);  // 00650B9B mov [esp+0x5C], edx
    c.edx = c.esp + 0x20u;  // 00650B9F lea edx, [esp+0x20]
    W32(c.esp + 0x60u, c.eax);  // 00650BA3 mov [esp+0x60], eax
    Push(c, c.edx);  // 00650BA7 push edx
    c.eax = c.esp + 0x3Cu;  // 00650BA8 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00650BAC push eax
    Push(c, c.edi);  // 00650BAD push edi
    W32(c.esp + 0x70u, c.ecx);  // 00650BAE mov [esp+0x70], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00650BB2 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00650BB8 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00650BBE movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00650BCA);  // 00650BC4 call [0x0092261C]
    c.ecx = R32(c.esp + 0x44u);  // 00650BCA mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 00650BCE mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 00650BD2 mov eax, [esp+0x4C]
    Push(c, c.ebp);  // 00650BD6 push ebp
    W32(c.esp + 0x60u, c.ecx);  // 00650BD7 mov [esp+0x60], ecx
    c.ecx = c.esp + 0x6Cu;  // 00650BDB lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00650BDF push ecx
    W32(c.esp + 0x68u, c.edx);  // 00650BE0 mov [esp+0x68], edx
    c.edx = c.esp + 0x64u;  // 00650BE4 lea edx, [esp+0x64]
    Push(c, c.edx);  // 00650BE8 push edx
    Push(c, 0x54E3B2B6u);  // 00650BE9 push 0x54E3B2B6
    Push(c, c.esi);  // 00650BEE push esi
    W32(c.esp + 0x78u, c.eax);  // 00650BEF mov [esp+0x78], eax
    CallAt(c, R32(0x9224C0u), 0x00650BF9);  // 00650BF3 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00650BF9 add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 00650BFC lea ecx, [esp+0x1C]
    W8(c.esp + 0xACu, uint8_t(0x4u));  // 00650C00 mov byte ptr [esp+0xAC], 0x04
    CallAt(c, 0x0011D640, 0x00650C0D);  // 00650C08 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00650C0D lea ecx, [esp+0x14]
    W8(c.esp + 0xACu, uint8_t((c.ebx & 0xFF)));  // 00650C11 mov byte ptr [esp+0xAC], bl
    CallAt(c, 0x0011D640, 0x00650C1D);  // 00650C18 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00650C1D lea ecx, [esp+0x18]
    W32(c.esp + 0xACu, 0xFFFFFFFFu);  // 00650C21 mov dword ptr [esp+0xAC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00650C31);  // 00650C2C call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00650C31 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00650C36 push eax
    Push(c, c.ecx);  // 00650C37 push ecx
    c.eax = c.esp;  // 00650C38 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00650C3A mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 00650C3E mov [eax], esi
    CallAt(c, 0x0011E570, 0x00650C45);  // 00650C40 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00650C45 add esp, 0x08
    goto loc_006509F1;  // 00650C48 jmp 0x006509F1
loc_00650C4D:
    SetLow8(c.ebx, 0x7u);  // 00650C4D mov bl, 0x07
loc_00650C50:
    Push(c, c.esi);  // 00650C50 push esi
    CallAt(c, 0x0011DB20, 0x00650C56);  // 00650C51 call 0x0011DB20
    c.ebp = c.eax;  // 00650C56 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00650C58 add esp, 0x04
    if (c.ebp == 0) {  // 00650C5D jnz 0x00650C64
        c.ebp = 0x922E94u;  // 00650C5F mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00650C64 push 0xF895A04C
    c.ecx = c.ebp;  // 00650C69 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00650C70);  // 00650C6B call 0x0011DB70
    if (c.eax == 0) {  // 00650C72 jnz 0x00650C86
        c.eax = R32(0x922EC0u);  // 00650C74 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00650C79 push eax
        Push(c, 0xF895A04Cu);  // 00650C7A push 0xF895A04C
        c.ecx = c.ebp;  // 00650C7F mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00650C86);  // 00650C81 call 0x0011EA10
    }
    if (R32(c.eax) != 0x11u) goto loc_00650E80;  // 00650C89 jnz 0x00650E80
    Push(c, 0x7F5C08u);  // 00650C8F push 0x7F5C08
    c.ecx = c.esp + 0x1Cu;  // 00650C94 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00650C9D);  // 00650C98 call 0x0011EB50
    Push(c, 0x7F5C08u);  // 00650C9D push 0x7F5C08
    c.ecx = c.esp + 0x18u;  // 00650CA2 lea ecx, [esp+0x18]
    W32(c.esp + 0xB0u, 0x6u);  // 00650CA6 mov dword ptr [esp+0xB0], 0x06
    CallAt(c, 0x0011EB50, 0x00650CB6);  // 00650CB1 call 0x0011EB50
    c.eax = c.esp + 0x38u;  // 00650CB6 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00650CBA push eax
    c.ecx = c.esp + 0xB8u;  // 00650CBB lea ecx, [esp+0xB8]
    W8(c.esp + 0xB0u, uint8_t((c.ebx & 0xFF)));  // 00650CC2 mov byte ptr [esp+0xB0], bl
    CallAt(c, 0x0011A170, 0x00650CCE);  // 00650CC9 call 0x0011A170
    Push(c, c.eax);  // 00650CCE push eax
    c.ecx = c.esp + 0x64u;  // 00650CCF lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00650CD3 push ecx
    W8(c.esp + 0xB4u, uint8_t(0x8u));  // 00650CD4 mov byte ptr [esp+0xB4], 0x08
    W32(c.esp + 0x24u, 0x207BEC9Au);  // 00650CDC mov dword ptr [esp+0x24], 0x207BEC9A
    CallAt(c, 0x0011D8B0, 0x00650CE9);  // 00650CE4 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 00650CE9 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00650CEF add esp, 0x08
    Push(c, c.eax);  // 00650CF2 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00650CF3 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00650CFE);  // 00650CF9 call 0x004641E0
    c.ebp = c.eax;  // 00650CFE mov ebp, eax
    c.edx = c.esp + 0x1Cu;  // 00650D00 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00650D04 push edx
    c.eax = c.esp + 0x14u;  // 00650D05 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00650D09 push eax
    c.ecx = c.ebp;  // 00650D0A mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x00650D11);  // 00650D0C call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 00650D11 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00650D14 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00650D1A jnz 0x00650D46
        c.ecx = c.esp + 0x3Cu;  // 00650D1C lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 00650D20 push ecx
        c.edx = c.esp + 0x84u;  // 00650D21 lea edx, [esp+0x84]
        Push(c, c.edx);  // 00650D28 push edx
        c.ecx = c.ebp;  // 00650D29 mov ecx, ebp
        W32(c.esp + 0x44u, 0x207BEC9Au);  // 00650D2B mov dword ptr [esp+0x44], 0x207BEC9A
        W32(c.esp + 0x48u, 0x0u);  // 00650D33 mov dword ptr [esp+0x48], 0x00
        CallAt(c, 0x004608A0, 0x00650D40);  // 00650D3B call 0x004608A0
        c.eax = R32(c.eax);  // 00650D40 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 00650D42 mov [esp+0x10], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 00650D46 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00650D49 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 00650D51 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00650D55 push eax
    c.ecx = c.esp + 0x24u;  // 00650D56 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00650D5A push ecx
    Push(c, c.edi);  // 00650D5B push edi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00650D5C movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00650D62 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00650D68 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x00650D74);  // 00650D6E call [0x00922620]
    c.edx = R32(c.esp + 0x2Cu);  // 00650D74 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 00650D78 mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 00650D7C movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x34u);  // 00650D84 mov ecx, [esp+0x34]
    W32(c.esp + 0x5Cu, c.edx);  // 00650D88 mov [esp+0x5C], edx
    c.edx = c.esp + 0x20u;  // 00650D8C lea edx, [esp+0x20]
    W32(c.esp + 0x60u, c.eax);  // 00650D90 mov [esp+0x60], eax
    Push(c, c.edx);  // 00650D94 push edx
    c.eax = c.esp + 0x3Cu;  // 00650D95 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00650D99 push eax
    Push(c, c.edi);  // 00650D9A push edi
    W32(c.esp + 0x70u, c.ecx);  // 00650D9B mov [esp+0x70], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00650D9F movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00650DA5 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00650DAB movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00650DB7);  // 00650DB1 call [0x0092261C]
    c.ecx = R32(c.esp + 0x44u);  // 00650DB7 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 00650DBB mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 00650DBF mov eax, [esp+0x4C]
    Push(c, c.ebp);  // 00650DC3 push ebp
    W32(c.esp + 0x60u, c.ecx);  // 00650DC4 mov [esp+0x60], ecx
    c.ecx = c.esp + 0x6Cu;  // 00650DC8 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00650DCC push ecx
    W32(c.esp + 0x68u, c.edx);  // 00650DCD mov [esp+0x68], edx
    c.edx = c.esp + 0x64u;  // 00650DD1 lea edx, [esp+0x64]
    Push(c, c.edx);  // 00650DD5 push edx
    Push(c, 0x54E3B2B6u);  // 00650DD6 push 0x54E3B2B6
    Push(c, c.esi);  // 00650DDB push esi
    W32(c.esp + 0x78u, c.eax);  // 00650DDC mov [esp+0x78], eax
    CallAt(c, R32(0x9224C0u), 0x00650DE6);  // 00650DE0 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00650DE6 add esp, 0x2C
    c.ecx = c.esp + 0x38u;  // 00650DE9 lea ecx, [esp+0x38]
    W8(c.esp + 0xACu, uint8_t((c.ebx & 0xFF)));  // 00650DED mov byte ptr [esp+0xAC], bl
    CallAt(c, 0x0011D640, 0x00650DF9);  // 00650DF4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00650DF9 lea ecx, [esp+0x14]
    W8(c.esp + 0xACu, uint8_t(0x6u));  // 00650DFD mov byte ptr [esp+0xAC], 0x06
    CallAt(c, 0x0011D640, 0x00650E0A);  // 00650E05 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00650E0A lea ecx, [esp+0x18]
    W32(c.esp + 0xACu, 0xFFFFFFFFu);  // 00650E0E mov dword ptr [esp+0xAC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00650E1E);  // 00650E19 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00650E1E mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00650E23 push eax
    Push(c, c.ecx);  // 00650E24 push ecx
    c.eax = c.esp;  // 00650E25 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00650E27 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00650E2B mov [eax], esi
    CallAt(c, 0x0011E570, 0x00650E32);  // 00650E2D call 0x0011E570
    c.ebp = R32(0x922EC0u);  // 00650E32 mov ebp, [0x00922EC0]
    Push(c, 0x18u);  // 00650E38 push 0x18
    CallAt(c, R32(0x922928u), 0x00650E40);  // 00650E3A call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00650E40 add esp, 0x0C
    if (c.eax != 0) {  // 00650E45 jz 0x00650E66
        W32(c.eax, 0x7FFBE4u);  // 00650E47 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x64FAE0u);  // 00650E4D mov dword ptr [eax+0x04], 0x64FAE0
        W32(c.eax + 0x8u, c.esi);  // 00650E54 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00650E57 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x1u);  // 00650E5A mov dword ptr [eax+0x10], 0x01
        W32(c.eax + 0x14u, c.ebp);  // 00650E61 mov [eax+0x14], ebp
        goto loc_00650E68;  // 00650E64 jmp 0x00650E68
    }
    c.eax = 0u;  // 00650E66 xor eax, eax
loc_00650E68:
    Push(c, 0x0u);  // 00650E68 push 0x00
    Push(c, c.eax);  // 00650E6A push eax
    Push(c, c.esi);  // 00650E6B push esi
    Push(c, 0x0u);  // 00650E6C push 0x00
    Push(c, 0x0u);  // 00650E6E push 0x00
    Push(c, 0x0u);  // 00650E70 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00650E78);  // 00650E72 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00650E78 add esp, 0x18
    goto loc_00650C50;  // 00650E7B jmp 0x00650C50
loc_00650E80:
    SetLow8(c.ebx, 0xAu);  // 00650E80 mov bl, 0x0A
loc_00650E82:
    Push(c, c.esi);  // 00650E82 push esi
    CallAt(c, 0x0011DB20, 0x00650E88);  // 00650E83 call 0x0011DB20
    c.ebp = c.eax;  // 00650E88 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00650E8A add esp, 0x04
    if (c.ebp == 0) {  // 00650E8F jnz 0x00650E96
        c.ebp = 0x922E94u;  // 00650E91 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 00650E96 push 0xF895A04C
    c.ecx = c.ebp;  // 00650E9B mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00650EA2);  // 00650E9D call 0x0011DB70
    if (c.eax == 0) {  // 00650EA4 jnz 0x00650EB8
        c.eax = R32(0x922EC0u);  // 00650EA6 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00650EAB push eax
        Push(c, 0xF895A04Cu);  // 00650EAC push 0xF895A04C
        c.ecx = c.ebp;  // 00650EB1 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00650EB8);  // 00650EB3 call 0x0011EA10
    }
    if (R32(c.eax) != 0x12u) goto loc_006510B2;  // 00650EBB jnz 0x006510B2
    Push(c, 0x7F5C08u);  // 00650EC1 push 0x7F5C08
    c.ecx = c.esp + 0x1Cu;  // 00650EC6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00650ECF);  // 00650ECA call 0x0011EB50
    Push(c, 0x7F5C08u);  // 00650ECF push 0x7F5C08
    c.ecx = c.esp + 0x18u;  // 00650ED4 lea ecx, [esp+0x18]
    W32(c.esp + 0xB0u, 0x9u);  // 00650ED8 mov dword ptr [esp+0xB0], 0x09
    CallAt(c, 0x0011EB50, 0x00650EE8);  // 00650EE3 call 0x0011EB50
    c.eax = c.esp + 0x38u;  // 00650EE8 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00650EEC push eax
    c.ecx = c.esp + 0xB8u;  // 00650EED lea ecx, [esp+0xB8]
    W8(c.esp + 0xB0u, uint8_t((c.ebx & 0xFF)));  // 00650EF4 mov byte ptr [esp+0xB0], bl
    CallAt(c, 0x0011A170, 0x00650F00);  // 00650EFB call 0x0011A170
    Push(c, c.eax);  // 00650F00 push eax
    c.ecx = c.esp + 0x64u;  // 00650F01 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00650F05 push ecx
    W8(c.esp + 0xB4u, uint8_t(0xBu));  // 00650F06 mov byte ptr [esp+0xB4], 0x0B
    W32(c.esp + 0x24u, 0x7103DEA5u);  // 00650F0E mov dword ptr [esp+0x24], 0x7103DEA5
    CallAt(c, 0x0011D8B0, 0x00650F1B);  // 00650F16 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 00650F1B mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00650F21 add esp, 0x08
    Push(c, c.eax);  // 00650F24 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00650F25 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00650F30);  // 00650F2B call 0x004641E0
    c.ebp = c.eax;  // 00650F30 mov ebp, eax
    c.edx = c.esp + 0x1Cu;  // 00650F32 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00650F36 push edx
    c.eax = c.esp + 0x14u;  // 00650F37 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00650F3B push eax
    c.ecx = c.ebp;  // 00650F3C mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x00650F43);  // 00650F3E call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 00650F43 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00650F46 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00650F4C jnz 0x00650F78
        c.ecx = c.esp + 0x3Cu;  // 00650F4E lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 00650F52 push ecx
        c.edx = c.esp + 0x84u;  // 00650F53 lea edx, [esp+0x84]
        Push(c, c.edx);  // 00650F5A push edx
        c.ecx = c.ebp;  // 00650F5B mov ecx, ebp
        W32(c.esp + 0x44u, 0x7103DEA5u);  // 00650F5D mov dword ptr [esp+0x44], 0x7103DEA5
        W32(c.esp + 0x48u, 0x0u);  // 00650F65 mov dword ptr [esp+0x48], 0x00
        CallAt(c, 0x004608A0, 0x00650F72);  // 00650F6D call 0x004608A0
        c.eax = R32(c.eax);  // 00650F72 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 00650F74 mov [esp+0x10], eax
    }
    c.ebp = R32(c.eax + 0xCu);  // 00650F78 mov ebp, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00650F7B movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 00650F83 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00650F87 push eax
    c.ecx = c.esp + 0x24u;  // 00650F88 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00650F8C push ecx
    Push(c, c.edi);  // 00650F8D push edi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00650F8E movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00650F94 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00650F9A movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x00650FA6);  // 00650FA0 call [0x00922620]
    c.edx = R32(c.esp + 0x2Cu);  // 00650FA6 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 00650FAA mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 00650FAE movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x34u);  // 00650FB6 mov ecx, [esp+0x34]
    W32(c.esp + 0x5Cu, c.edx);  // 00650FBA mov [esp+0x5C], edx
    c.edx = c.esp + 0x20u;  // 00650FBE lea edx, [esp+0x20]
    W32(c.esp + 0x60u, c.eax);  // 00650FC2 mov [esp+0x60], eax
    Push(c, c.edx);  // 00650FC6 push edx
    c.eax = c.esp + 0x3Cu;  // 00650FC7 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00650FCB push eax
    Push(c, c.edi);  // 00650FCC push edi
    W32(c.esp + 0x70u, c.ecx);  // 00650FCD mov [esp+0x70], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00650FD1 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00650FD7 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00650FDD movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00650FE9);  // 00650FE3 call [0x0092261C]
    c.ecx = R32(c.esp + 0x44u);  // 00650FE9 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 00650FED mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 00650FF1 mov eax, [esp+0x4C]
    Push(c, c.ebp);  // 00650FF5 push ebp
    W32(c.esp + 0x60u, c.ecx);  // 00650FF6 mov [esp+0x60], ecx
    c.ecx = c.esp + 0x6Cu;  // 00650FFA lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00650FFE push ecx
    W32(c.esp + 0x68u, c.edx);  // 00650FFF mov [esp+0x68], edx
    c.edx = c.esp + 0x64u;  // 00651003 lea edx, [esp+0x64]
    Push(c, c.edx);  // 00651007 push edx
    Push(c, 0x54E3B2B6u);  // 00651008 push 0x54E3B2B6
    Push(c, c.esi);  // 0065100D push esi
    W32(c.esp + 0x78u, c.eax);  // 0065100E mov [esp+0x78], eax
    CallAt(c, R32(0x9224C0u), 0x00651018);  // 00651012 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00651018 add esp, 0x2C
    c.ecx = c.esp + 0x38u;  // 0065101B lea ecx, [esp+0x38]
    W8(c.esp + 0xACu, uint8_t((c.ebx & 0xFF)));  // 0065101F mov byte ptr [esp+0xAC], bl
    CallAt(c, 0x0011D640, 0x0065102B);  // 00651026 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0065102B lea ecx, [esp+0x14]
    W8(c.esp + 0xACu, uint8_t(0x9u));  // 0065102F mov byte ptr [esp+0xAC], 0x09
    CallAt(c, 0x0011D640, 0x0065103C);  // 00651037 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0065103C lea ecx, [esp+0x18]
    W32(c.esp + 0xACu, 0xFFFFFFFFu);  // 00651040 mov dword ptr [esp+0xAC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00651050);  // 0065104B call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00651050 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00651055 push eax
    Push(c, c.ecx);  // 00651056 push ecx
    c.eax = c.esp;  // 00651057 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00651059 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0065105D mov [eax], esi
    CallAt(c, 0x0011E570, 0x00651064);  // 0065105F call 0x0011E570
    c.ebp = R32(0x922EC0u);  // 00651064 mov ebp, [0x00922EC0]
    Push(c, 0x18u);  // 0065106A push 0x18
    CallAt(c, R32(0x922928u), 0x00651072);  // 0065106C call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00651072 add esp, 0x0C
    if (c.eax != 0) {  // 00651077 jz 0x00651098
        W32(c.eax, 0x7FFBE4u);  // 00651079 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x64FAE0u);  // 0065107F mov dword ptr [eax+0x04], 0x64FAE0
        W32(c.eax + 0x8u, c.esi);  // 00651086 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00651089 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x1u);  // 0065108C mov dword ptr [eax+0x10], 0x01
        W32(c.eax + 0x14u, c.ebp);  // 00651093 mov [eax+0x14], ebp
        goto loc_0065109A;  // 00651096 jmp 0x0065109A
    }
    c.eax = 0u;  // 00651098 xor eax, eax
loc_0065109A:
    Push(c, 0x0u);  // 0065109A push 0x00
    Push(c, c.eax);  // 0065109C push eax
    Push(c, c.esi);  // 0065109D push esi
    Push(c, 0x0u);  // 0065109E push 0x00
    Push(c, 0x0u);  // 006510A0 push 0x00
    Push(c, 0x0u);  // 006510A2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006510AA);  // 006510A4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006510AA add esp, 0x18
    goto loc_00650E82;  // 006510AD jmp 0x00650E82
loc_006510B2:
    Push(c, c.esi);  // 006510B2 push esi
    CallAt(c, 0x0011DB20, 0x006510B8);  // 006510B3 call 0x0011DB20
    c.ebp = c.eax;  // 006510B8 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 006510BA add esp, 0x04
    if (c.ebp == 0) {  // 006510BF jnz 0x006510C6
        c.ebp = 0x922E94u;  // 006510C1 mov ebp, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 006510C6 push 0xF895A04C
    c.ecx = c.ebp;  // 006510CB mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x006510D2);  // 006510CD call 0x0011DB70
    if (c.eax == 0) {  // 006510D4 jnz 0x006510E8
        c.eax = R32(0x922EC0u);  // 006510D6 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006510DB push eax
        Push(c, 0xF895A04Cu);  // 006510DC push 0xF895A04C
        c.ecx = c.ebp;  // 006510E1 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x006510E8);  // 006510E3 call 0x0011EA10
    }
    if (R32(c.eax) == 0x13u) {  // 006510EB jnz 0x0065128F
        Push(c, 0x7F5C08u);  // 006510F1 push 0x7F5C08
        c.ecx = c.esp + 0x60u;  // 006510F6 lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x006510FF);  // 006510FA call 0x0011EB50
        Push(c, 0x7F5C08u);  // 006510FF push 0x7F5C08
        c.ecx = c.esp + 0x68u;  // 00651104 lea ecx, [esp+0x68]
        W32(c.esp + 0xB0u, 0xCu);  // 00651108 mov dword ptr [esp+0xB0], 0x0C
        CallAt(c, 0x0011EB50, 0x00651118);  // 00651113 call 0x0011EB50
        c.eax = c.esp + 0x88u;  // 00651118 lea eax, [esp+0x88]
        SetLow8(c.ebx, 0xDu);  // 0065111F mov bl, 0x0D
        Push(c, c.eax);  // 00651121 push eax
        c.ecx = c.esp + 0xB8u;  // 00651122 lea ecx, [esp+0xB8]
        W8(c.esp + 0xB0u, uint8_t((c.ebx & 0xFF)));  // 00651129 mov byte ptr [esp+0xB0], bl
        CallAt(c, 0x0011A170, 0x00651135);  // 00651130 call 0x0011A170
        c.ecx = c.esp + 0x1Cu;  // 00651135 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00651139 push ecx
        Push(c, c.eax);  // 0065113A push eax
        c.edx = c.esp + 0x44u;  // 0065113B lea edx, [esp+0x44]
        Push(c, c.edx);  // 0065113F push edx
        W8(c.esp + 0xB8u, uint8_t(0xEu));  // 00651140 mov byte ptr [esp+0xB8], 0x0E
        W32(c.esp + 0x28u, 0xAD730821u);  // 00651148 mov dword ptr [esp+0x28], 0xAD730821
        CallAt(c, 0x0011D8B0, 0x00651155);  // 00651150 call 0x0011D8B0
        c.ecx = R32(0x921F04u);  // 00651155 mov ecx, [0x00921F04]
        c.esp = c.esp + 0x8u;  // 0065115B add esp, 0x08
        Push(c, c.eax);  // 0065115E push eax
        c.ecx = c.ecx + 0x19Cu;  // 0065115F add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0065116A);  // 00651165 call 0x004641E0
        c.ecx = c.eax;  // 0065116A mov ecx, eax
        CallAt(c, 0x00461030, 0x00651171);  // 0065116C call 0x00461030
        c.ebp = R32(c.eax);  // 00651171 mov ebp, [eax]
        LoadSS(c, 0, R32(0x922EB8u));  // 00651173 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x5Cu;  // 0065117B lea eax, [esp+0x5C]
        Push(c, c.eax);  // 0065117F push eax
        c.ecx = c.esp + 0x6Cu;  // 00651180 lea ecx, [esp+0x6C]
        Push(c, c.ecx);  // 00651184 push ecx
        Push(c, c.edi);  // 00651185 push edi
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00651186 movss [esp+0x74], xmm0
        W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0065118C movss [esp+0x78], xmm0
        W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00651192 movss [esp+0x7C], xmm0
        CallAt(c, R32(0x922620u), 0x0065119E);  // 00651198 call [0x00922620]
        c.edx = R32(c.esp + 0x74u);  // 0065119E mov edx, [esp+0x74]
        c.eax = R32(c.esp + 0x78u);  // 006511A2 mov eax, [esp+0x78]
        LoadSS(c, 0, R32(0x922EB8u));  // 006511A6 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x7Cu);  // 006511AE mov ecx, [esp+0x7C]
        W32(c.esp + 0x98u, c.edx);  // 006511B2 mov [esp+0x98], edx
        c.edx = c.esp + 0x70u;  // 006511B9 lea edx, [esp+0x70]
        W32(c.esp + 0x9Cu, c.eax);  // 006511BD mov [esp+0x9C], eax
        Push(c, c.edx);  // 006511C4 push edx
        c.eax = c.esp + 0x84u;  // 006511C5 lea eax, [esp+0x84]
        Push(c, c.eax);  // 006511CC push eax
        Push(c, c.edi);  // 006511CD push edi
        W32(c.esp + 0xACu, c.ecx);  // 006511CE mov [esp+0xAC], ecx
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 006511D5 movss [esp+0x8C], xmm0
        W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 006511DE movss [esp+0x90], xmm0
        W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 006511E7 movss [esp+0x94], xmm0
        CallAt(c, R32(0x92261Cu), 0x006511F6);  // 006511F0 call [0x0092261C]
        c.ecx = R32(c.esp + 0x8Cu);  // 006511F6 mov ecx, [esp+0x8C]
        c.edx = R32(c.esp + 0x90u);  // 006511FD mov edx, [esp+0x90]
        c.eax = R32(c.esp + 0x94u);  // 00651204 mov eax, [esp+0x94]
        Push(c, c.ebp);  // 0065120B push ebp
        W32(c.esp + 0xB4u, c.ecx);  // 0065120C mov [esp+0xB4], ecx
        c.ecx = c.esp + 0xA8u;  // 00651213 lea ecx, [esp+0xA8]
        Push(c, c.ecx);  // 0065121A push ecx
        W32(c.esp + 0xBCu, c.edx);  // 0065121B mov [esp+0xBC], edx
        c.edx = c.esp + 0xB8u;  // 00651222 lea edx, [esp+0xB8]
        Push(c, c.edx);  // 00651229 push edx
        Push(c, 0x54E3B2B6u);  // 0065122A push 0x54E3B2B6
        Push(c, c.esi);  // 0065122F push esi
        W32(c.esp + 0xCCu, c.eax);  // 00651230 mov [esp+0xCC], eax
        CallAt(c, R32(0x9224C0u), 0x0065123D);  // 00651237 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 0065123D add esp, 0x2C
        c.ecx = c.esp + 0x88u;  // 00651240 lea ecx, [esp+0x88]
        W8(c.esp + 0xACu, uint8_t((c.ebx & 0xFF)));  // 00651247 mov byte ptr [esp+0xAC], bl
        CallAt(c, 0x0011D640, 0x00651253);  // 0065124E call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 00651253 lea ecx, [esp+0x64]
        W8(c.esp + 0xACu, uint8_t(0xCu));  // 00651257 mov byte ptr [esp+0xAC], 0x0C
        CallAt(c, 0x0011D640, 0x00651264);  // 0065125F call 0x0011D640
        W32(c.esp + 0xACu, 0xFFFFFFFFu);  // 00651264 mov dword ptr [esp+0xAC], 0xFFFFFFFF
        c.ecx = c.esp + 0x5Cu;  // 0065126F lea ecx, [esp+0x5C]
        CallAt(c, 0x0011D640, 0x00651278);  // 00651273 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 00651278 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 0065127D push eax
        Push(c, c.ecx);  // 0065127E push ecx
        c.eax = c.esp;  // 0065127F mov eax, esp
        W32(c.esp + 0x68u, c.esp);  // 00651281 mov [esp+0x68], esp
        W32(c.eax, c.esi);  // 00651285 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0065128C);  // 00651287 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0065128C add esp, 0x08
    }
    c.ecx = R32(c.esp + 0xA4u);  // 0065128F mov ecx, [esp+0xA4]
    c.edi = Pop(c);  // 00651296 pop edi
    c.esi = Pop(c);  // 00651297 pop esi
    c.ebp = Pop(c);  // 00651298 pop ebp
    W32(c.fs_base, c.ecx);  // 00651299 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006512A0 pop ebx
    c.esp = c.esp + 0xA0u;  // 006512A1 add esp, 0xA0
    return Ret(c);  // 006512A7 ret
}

// BroLvl_pianlupo_SkipToEvent6 (00653D50): calls BroScr_MusicStopThenPlay, the script interface's GScr_SetCvar ("r_zfar"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_skipto_playerstart"), the script interface's ScrEnt_GetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_piano_lupo_SpawnMangin_WaitNotify_612FA0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("capt_james"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_navmed_move2"), the script interface's Ent_UseBy, Scr_Wait, the script interface's GScr_GetEntArray ("ev6_navmed_move3"), the script interface's Ent_UseBy, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, Scr_Wait, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev6_skipto_start1"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev6_skipto_start2"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev6_skipto_start3"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev6_skipto_start4"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev6_skipto_start5"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "ev6_naval_goal3"), the script interface's GScr_SetGoalPosFromNode (notify hashes 0xFFFFFFFF, 0x1955BF52, 0xD52CC6B7, 0x5DC0477D, 0x3DCCCCCD); threads of BroScr_LetterboxFadeOn, BroLvl_piano_lupo_Event6WoundedSets, BroLvl_piano_lupo_Event6CampAi; in an SEH frame, its script strings released
void BroLvl_pianlupo_SkipToEvent6(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00653D50 push 0xFFFFFFFF
    Push(c, 0x357F58u);  // 00653D52 push 0x357F58
    c.eax = R32(c.fs_base);  // 00653D57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00653D5D push eax
    W32(c.fs_base, c.esp);  // 00653D5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00653D65 sub esp, 0x40
    Push(c, c.ebx);  // 00653D68 push ebx
    Push(c, c.ebp);  // 00653D69 push ebp
    Push(c, c.esi);  // 00653D6A push esi
    Push(c, c.edi);  // 00653D6B push edi
    Push(c, 0x80DE50u);  // 00653D6C push 0x80DE50
    c.ecx = c.esp + 0x14u;  // 00653D71 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00653D7A);  // 00653D75 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00653D7A lea eax, [esp+0x10]
    Push(c, c.eax);  // 00653D7E push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 00653D7F mov dword ptr [esp+0x5C], 0x00
    CallAt(c, 0x00182650, 0x00653D8C);  // 00653D87 call 0x00182650
    c.edi = c.edi | 0xFFFFFFFFu;  // 00653D8C or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00653D8F add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00653D92 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.edi);  // 00653D96 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x00653D9F);  // 00653D9A call 0x0011D640
    Push(c, 0x83C354u);  // 00653D9F push 0x83C354
    Push(c, 0x83C34Cu);  // 00653DA4 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x00653DAF);  // 00653DA9 call [0x009222E4]
    c.ecx = R32(0x921F04u);  // 00653DAF mov ecx, [0x00921F04]
    W8(c.ecx + 0x8F0u, uint8_t(0x0u));  // 00653DB5 mov byte ptr [ecx+0x8F0], 0x00
    c.edx = R32(0x921F04u);  // 00653DBC mov edx, [0x00921F04]
    W32(c.edx + 0x864u, 0x5u);  // 00653DC2 mov dword ptr [edx+0x864], 0x05
    c.eax = R32(0x921F04u);  // 00653DCC mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00653DD1 add esp, 0x08
    if (c.eax != 0) {  // 00653DD6 jz 0x00653DDD
        c.eax = c.eax + 0x4u;  // 00653DD8 add eax, 0x04
        goto loc_00653DDF;  // 00653DDB jmp 0x00653DDF
    }
    c.eax = 0u;  // 00653DDD xor eax, eax
loc_00653DDF:
    LoadSS(c, 0, R32(0x83EB20u));  // 00653DDF movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00653DE7 mov esi, [eax]
    Push(c, 0x14u);  // 00653DE9 push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00653DEB movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x00653DF7);  // 00653DF1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00653DF7 add esp, 0x04
    ua = c.eax;
    c.ebx = 0x148CE0u;  // 00653DFC mov ebx, 0x148CE0
    if (ua != 0) {  // 00653E01 jz 0x00653E1C
        c.ecx = R32(c.esp + 0x10u);  // 00653E03 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 00653E07 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, c.ebx);  // 00653E0D mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 00653E10 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00653E13 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00653E16 mov byte ptr [eax+0x10], 0x00
        goto loc_00653E1E;  // 00653E1A jmp 0x00653E1E
    }
    c.eax = 0u;  // 00653E1C xor eax, eax
loc_00653E1E:
    Push(c, 0x0u);  // 00653E1E push 0x00
    Push(c, c.eax);  // 00653E20 push eax
    Push(c, c.esi);  // 00653E21 push esi
    Push(c, 0x0u);  // 00653E22 push 0x00
    Push(c, 0x0u);  // 00653E24 push 0x00
    Push(c, 0x0u);  // 00653E26 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00653E2E);  // 00653E28 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00653E2E mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00653E33 add esp, 0x18
    if (c.eax != 0) {  // 00653E38 jz 0x00653E3F
        c.eax = c.eax + 0x4u;  // 00653E3A add eax, 0x04
        goto loc_00653E41;  // 00653E3D jmp 0x00653E41
    }
    c.eax = 0u;  // 00653E3F xor eax, eax
loc_00653E41:
    c.eax = R32(c.eax);  // 00653E41 mov eax, [eax]
    Push(c, 0x1955BF52u);  // 00653E43 push 0x1955BF52
    Push(c, c.eax);  // 00653E48 push eax
    CallAt(c, R32(0x9221A4u), 0x00653E4F);  // 00653E49 call [0x009221A4]
    Push(c, 0x0u);  // 00653E4F push 0x00
    CallAt(c, 0x0011E540, 0x00653E56);  // 00653E51 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00653E56 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00653E5B add esp, 0x0C
    if (c.eax != 0) {  // 00653E60 jz 0x00653E67
        c.eax = c.eax + 0x4u;  // 00653E62 add eax, 0x04
        goto loc_00653E69;  // 00653E65 jmp 0x00653E69
    }
    c.eax = 0u;  // 00653E67 xor eax, eax
loc_00653E69:
    c.eax = R32(c.eax);  // 00653E69 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00653E6B push 0xD52CC6B7
    Push(c, c.eax);  // 00653E70 push eax
    CallAt(c, R32(0x9221A4u), 0x00653E77);  // 00653E71 call [0x009221A4]
    Push(c, 0x0u);  // 00653E77 push 0x00
    CallAt(c, 0x0011E540, 0x00653E7E);  // 00653E79 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00653E7E mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00653E83 add esp, 0x0C
    if (c.eax != 0) {  // 00653E88 jz 0x00653E8F
        c.eax = c.eax + 0x4u;  // 00653E8A add eax, 0x04
        goto loc_00653E91;  // 00653E8D jmp 0x00653E91
    }
    c.eax = 0u;  // 00653E8F xor eax, eax
loc_00653E91:
    c.eax = R32(c.eax);  // 00653E91 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00653E93 push 0xD52CC6B7
    Push(c, c.eax);  // 00653E98 push eax
    CallAt(c, R32(0x9221A4u), 0x00653E9F);  // 00653E99 call [0x009221A4]
    Push(c, 0x0u);  // 00653E9F push 0x00
    CallAt(c, 0x0011E540, 0x00653EA6);  // 00653EA1 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00653EA6 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00653EAB add esp, 0x0C
    if (c.eax != 0) {  // 00653EB0 jz 0x00653EB7
        c.eax = c.eax + 0x4u;  // 00653EB2 add eax, 0x04
        goto loc_00653EB9;  // 00653EB5 jmp 0x00653EB9
    }
    c.eax = 0u;  // 00653EB7 xor eax, eax
loc_00653EB9:
    c.eax = R32(c.eax);  // 00653EB9 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00653EBB push 0xD52CC6B7
    Push(c, c.eax);  // 00653EC0 push eax
    CallAt(c, R32(0x9221A4u), 0x00653EC7);  // 00653EC1 call [0x009221A4]
    Push(c, 0x0u);  // 00653EC7 push 0x00
    CallAt(c, 0x0011E540, 0x00653ECE);  // 00653EC9 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00653ECE mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00653ED3 add esp, 0x0C
    if (c.eax != 0) {  // 00653ED8 jz 0x00653EDF
        c.eax = c.eax + 0x4u;  // 00653EDA add eax, 0x04
        goto loc_00653EE1;  // 00653EDD jmp 0x00653EE1
    }
    c.eax = 0u;  // 00653EDF xor eax, eax
loc_00653EE1:
    c.eax = R32(c.eax);  // 00653EE1 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00653EE3 push 0xD52CC6B7
    Push(c, c.eax);  // 00653EE8 push eax
    CallAt(c, R32(0x9221A4u), 0x00653EEF);  // 00653EE9 call [0x009221A4]
    Push(c, 0x0u);  // 00653EEF push 0x00
    CallAt(c, 0x0011E540, 0x00653EF6);  // 00653EF1 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00653EF6 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00653EFB add esp, 0x0C
    if (c.eax != 0) {  // 00653F00 jz 0x00653F07
        c.eax = c.eax + 0x4u;  // 00653F02 add eax, 0x04
        goto loc_00653F09;  // 00653F05 jmp 0x00653F09
    }
    c.eax = 0u;  // 00653F07 xor eax, eax
loc_00653F09:
    c.eax = R32(c.eax);  // 00653F09 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 00653F0B push 0x5DC0477D
    Push(c, c.eax);  // 00653F10 push eax
    CallAt(c, R32(0x9221A4u), 0x00653F17);  // 00653F11 call [0x009221A4]
    Push(c, 0x0u);  // 00653F17 push 0x00
    CallAt(c, 0x0011E540, 0x00653F1E);  // 00653F19 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00653F1E mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00653F23 add esp, 0x0C
    if (c.eax != 0) {  // 00653F28 jz 0x00653F2F
        c.eax = c.eax + 0x4u;  // 00653F2A add eax, 0x04
        goto loc_00653F31;  // 00653F2D jmp 0x00653F31
    }
    c.eax = 0u;  // 00653F2F xor eax, eax
loc_00653F31:
    c.eax = R32(c.eax);  // 00653F31 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00653F33 push 0xD52CC6B7
    Push(c, c.eax);  // 00653F38 push eax
    CallAt(c, R32(0x9221A4u), 0x00653F3F);  // 00653F39 call [0x009221A4]
    Push(c, 0x0u);  // 00653F3F push 0x00
    CallAt(c, 0x0011E540, 0x00653F46);  // 00653F41 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00653F46 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00653F4B add esp, 0x0C
    if (c.eax != 0) {  // 00653F50 jz 0x00653F57
        c.eax = c.eax + 0x4u;  // 00653F52 add eax, 0x04
        goto loc_00653F59;  // 00653F55 jmp 0x00653F59
    }
    c.eax = 0u;  // 00653F57 xor eax, eax
loc_00653F59:
    c.eax = R32(c.eax);  // 00653F59 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 00653F5B push 0x5DC0477D
    Push(c, c.eax);  // 00653F60 push eax
    CallAt(c, R32(0x9221A4u), 0x00653F67);  // 00653F61 call [0x009221A4]
    Push(c, 0x0u);  // 00653F67 push 0x00
    CallAt(c, 0x0011E540, 0x00653F6E);  // 00653F69 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00653F6E mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00653F73 add esp, 0x0C
    if (c.eax != 0) {  // 00653F78 jz 0x00653F7F
        c.eax = c.eax + 0x4u;  // 00653F7A add eax, 0x04
        goto loc_00653F81;  // 00653F7D jmp 0x00653F81
    }
    c.eax = 0u;  // 00653F7F xor eax, eax
loc_00653F81:
    c.eax = R32(c.eax);  // 00653F81 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00653F83 push 0xD52CC6B7
    Push(c, c.eax);  // 00653F88 push eax
    CallAt(c, R32(0x9221A4u), 0x00653F8F);  // 00653F89 call [0x009221A4]
    Push(c, 0x0u);  // 00653F8F push 0x00
    CallAt(c, 0x0011E540, 0x00653F96);  // 00653F91 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00653F96 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00653F9B add esp, 0x0C
    if (c.eax != 0) {  // 00653FA0 jz 0x00653FA7
        c.eax = c.eax + 0x4u;  // 00653FA2 add eax, 0x04
        goto loc_00653FA9;  // 00653FA5 jmp 0x00653FA9
    }
    c.eax = 0u;  // 00653FA7 xor eax, eax
loc_00653FA9:
    c.eax = R32(c.eax);  // 00653FA9 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 00653FAB push 0x5DC0477D
    Push(c, c.eax);  // 00653FB0 push eax
    CallAt(c, R32(0x9221A4u), 0x00653FB7);  // 00653FB1 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00653FB7 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00653FBC add esp, 0x08
    if (c.eax != 0) {  // 00653FC1 jz 0x00653FC8
        c.eax = c.eax + 0x4u;  // 00653FC3 add eax, 0x04
        goto loc_00653FCA;  // 00653FC6 jmp 0x00653FCA
    }
    c.eax = 0u;  // 00653FC8 xor eax, eax
loc_00653FCA:
    LoadSS(c, 0, R32(0x83EB20u));  // 00653FCA movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00653FD2 mov esi, [eax]
    Push(c, 0x14u);  // 00653FD4 push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00653FD6 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x00653FE2);  // 00653FDC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00653FE2 add esp, 0x04
    if (c.eax != 0) {  // 00653FE7 jz 0x00654002
        c.edx = R32(c.esp + 0x10u);  // 00653FE9 mov edx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 00653FED mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, c.ebx);  // 00653FF3 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 00653FF6 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 00653FF9 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00653FFC mov byte ptr [eax+0x10], 0x00
        goto loc_00654004;  // 00654000 jmp 0x00654004
    }
    c.eax = 0u;  // 00654002 xor eax, eax
loc_00654004:
    Push(c, 0x0u);  // 00654004 push 0x00
    Push(c, c.eax);  // 00654006 push eax
    Push(c, c.esi);  // 00654007 push esi
    Push(c, 0x0u);  // 00654008 push 0x00
    Push(c, 0x0u);  // 0065400A push 0x00
    Push(c, 0x0u);  // 0065400C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00654014);  // 0065400E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00654014 add esp, 0x18
    Push(c, 0x812D28u);  // 00654017 push 0x812D28
    c.ecx = c.esp + 0x14u;  // 0065401C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00654025);  // 00654020 call 0x0011EB50
    Push(c, 0x0u);  // 00654025 push 0x00
    Push(c, 0x0u);  // 00654027 push 0x00
    Push(c, 0x0u);  // 00654029 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0065402B lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065402F push 0xD786B4C
    Push(c, c.eax);  // 00654034 push eax
    W32(c.esp + 0x6Cu, 0x1u);  // 00654035 mov dword ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00654043);  // 0065403D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00654043 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00654046 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0065404A mov esi, eax
    W32(c.esp + 0x58u, c.edi);  // 0065404C mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x00654055);  // 00654050 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00654055 lea ecx, [esp+0x20]
    Push(c, c.esi);  // 00654059 push esi
    Push(c, c.ecx);  // 0065405A push ecx
    CallAt(c, R32(0x922B20u), 0x00654061);  // 0065405B call [0x00922B20]
    c.edx = R32(c.eax + 0x8u);  // 00654061 mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 00654064 mov ebx, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 00654066 mov ebp, [eax+0x04]
    c.eax = R32(0x921F04u);  // 00654069 mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x7F8u);  // 0065406E mov esi, [eax+0x7F8]
    Push(c, 0x18u);  // 00654074 push 0x18
    W32(c.esp + 0x40u, c.edx);  // 00654076 mov [esp+0x40], edx
    CallAt(c, R32(0x922928u), 0x00654080);  // 0065407A call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00654080 add esp, 0x0C
    if (c.eax != 0) {  // 00654085 jz 0x006540A8
        c.edx = R32(c.esp + 0x34u);  // 00654087 mov edx, [esp+0x34]
        c.ecx = c.eax + 0xCu;  // 0065408B lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 0065408E mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x606710u);  // 00654094 mov dword ptr [eax+0x04], 0x606710
        W32(c.eax + 0x8u, c.esi);  // 0065409B mov [eax+0x08], esi
        W32(c.ecx, c.ebx);  // 0065409E mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebp);  // 006540A0 mov [ecx+0x04], ebp
        W32(c.ecx + 0x8u, c.edx);  // 006540A3 mov [ecx+0x08], edx
        goto loc_006540AA;  // 006540A6 jmp 0x006540AA
    }
    c.eax = 0u;  // 006540A8 xor eax, eax
loc_006540AA:
    Push(c, 0x0u);  // 006540AA push 0x00
    Push(c, c.eax);  // 006540AC push eax
    Push(c, c.esi);  // 006540AD push esi
    Push(c, 0x0u);  // 006540AE push 0x00
    Push(c, 0x0u);  // 006540B0 push 0x00
    Push(c, 0x0u);  // 006540B2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006540BA);  // 006540B4 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006540BA mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006540BF add esp, 0x18
    if (c.eax != 0) {  // 006540C4 jz 0x006540CB
        c.ecx = c.eax + 0x4u;  // 006540C6 lea ecx, [eax+0x04]
        goto loc_006540CD;  // 006540C9 jmp 0x006540CD
    }
    c.ecx = 0u;  // 006540CB xor ecx, ecx
loc_006540CD:
    c.eax = 0x15A0EF0u;  // 006540CD mov eax, 0x15A0EF0
    Push(c, c.eax);  // 006540D2 push eax
    Push(c, c.ecx);  // 006540D3 push ecx
    c.ecx = R32(c.ecx);  // 006540D4 mov ecx, [ecx]
    c.eax = c.esp;  // 006540D6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006540D8 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006540DC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006540E3);  // 006540DE call 0x0011E570
    c.eax = R32(0x921F04u);  // 006540E3 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006540E8 add esp, 0x08
    if (c.eax != 0) {  // 006540ED jz 0x006540F4
        c.eax = c.eax + 0x4u;  // 006540EF add eax, 0x04
        goto loc_006540F6;  // 006540F2 jmp 0x006540F6
    }
    c.eax = 0u;  // 006540F4 xor eax, eax
loc_006540F6:
    c.esi = R32(c.eax);  // 006540F6 mov esi, [eax]
    Push(c, 0xCu);  // 006540F8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00654100);  // 006540FA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00654100 add esp, 0x04
    if (c.eax != 0) {  // 00654105 jz 0x00654119
        W32(c.eax, 0x7F5BA0u);  // 00654107 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x64D510u);  // 0065410D mov dword ptr [eax+0x04], 0x64D510
        W32(c.eax + 0x8u, c.esi);  // 00654114 mov [eax+0x08], esi
        goto loc_0065411B;  // 00654117 jmp 0x0065411B
    }
    c.eax = 0u;  // 00654119 xor eax, eax
loc_0065411B:
    Push(c, 0x0u);  // 0065411B push 0x00
    Push(c, c.eax);  // 0065411D push eax
    Push(c, c.esi);  // 0065411E push esi
    Push(c, 0x0u);  // 0065411F push 0x00
    Push(c, 0x0u);  // 00654121 push 0x00
    Push(c, 0x0u);  // 00654123 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065412B);  // 00654125 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065412B mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00654130 add esp, 0x18
    if (c.eax != 0) {  // 00654135 jz 0x0065413C
        c.eax = c.eax + 0x4u;  // 00654137 add eax, 0x04
        goto loc_0065413E;  // 0065413A jmp 0x0065413E
    }
    c.eax = 0u;  // 0065413C xor eax, eax
loc_0065413E:
    c.esi = R32(c.eax);  // 0065413E mov esi, [eax]
    Push(c, 0xCu);  // 00654140 push 0x0C
    CallAt(c, R32(0x922928u), 0x00654148);  // 00654142 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00654148 add esp, 0x04
    if (c.eax != 0) {  // 0065414D jz 0x00654161
        W32(c.eax, 0x7F5BA0u);  // 0065414F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62C100u);  // 00654155 mov dword ptr [eax+0x04], 0x62C100
        W32(c.eax + 0x8u, c.esi);  // 0065415C mov [eax+0x08], esi
        goto loc_00654163;  // 0065415F jmp 0x00654163
    }
    c.eax = 0u;  // 00654161 xor eax, eax
loc_00654163:
    Push(c, 0x0u);  // 00654163 push 0x00
    Push(c, c.eax);  // 00654165 push eax
    Push(c, c.esi);  // 00654166 push esi
    Push(c, 0x0u);  // 00654167 push 0x00
    Push(c, 0x0u);  // 00654169 push 0x00
    Push(c, 0x0u);  // 0065416B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00654173);  // 0065416D call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00654173 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00654178 add esp, 0x18
    if (c.eax != 0) {  // 0065417D jz 0x00654184
        c.ecx = c.eax + 0x4u;  // 0065417F lea ecx, [eax+0x04]
        goto loc_00654186;  // 00654182 jmp 0x00654186
    }
    c.ecx = 0u;  // 00654184 xor ecx, ecx
loc_00654186:
    c.edx = R32(c.ecx);  // 00654186 mov edx, [ecx]
    Push(c, c.ecx);  // 00654188 push ecx
    c.eax = c.esp;  // 00654189 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0065418B mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0065418F mov [eax], edx
    CallAt(c, 0x00612FA0, 0x00654196);  // 00654191 call 0x00612FA0
    c.eax = R32(0x921F04u);  // 00654196 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0065419B add esp, 0x04
    if (c.eax != 0) {  // 006541A0 jz 0x006541A7
        c.eax = c.eax + 0x4u;  // 006541A2 add eax, 0x04
        goto loc_006541A9;  // 006541A5 jmp 0x006541A9
    }
    c.eax = 0u;  // 006541A7 xor eax, eax
loc_006541A9:
    c.esi = R32(c.eax);  // 006541A9 mov esi, [eax]
    Push(c, 0xCu);  // 006541AB push 0x0C
    CallAt(c, R32(0x922928u), 0x006541B3);  // 006541AD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006541B3 add esp, 0x04
    if (c.eax != 0) {  // 006541B8 jz 0x006541CC
        W32(c.eax, 0x7F5BA0u);  // 006541BA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x605D20u);  // 006541C0 mov dword ptr [eax+0x04], 0x605D20
        W32(c.eax + 0x8u, c.esi);  // 006541C7 mov [eax+0x08], esi
        goto loc_006541CE;  // 006541CA jmp 0x006541CE
    }
    c.eax = 0u;  // 006541CC xor eax, eax
loc_006541CE:
    Push(c, 0x0u);  // 006541CE push 0x00
    Push(c, c.eax);  // 006541D0 push eax
    Push(c, c.esi);  // 006541D1 push esi
    Push(c, 0x0u);  // 006541D2 push 0x00
    Push(c, 0x0u);  // 006541D4 push 0x00
    Push(c, 0x0u);  // 006541D6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006541DE);  // 006541D8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006541DE add esp, 0x18
    Push(c, 0x810E60u);  // 006541E1 push 0x810E60
    c.ecx = c.esp + 0x14u;  // 006541E6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006541EF);  // 006541EA call 0x0011EB50
    Push(c, 0x0u);  // 006541EF push 0x00
    Push(c, 0x0u);  // 006541F1 push 0x00
    Push(c, 0x0u);  // 006541F3 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006541F5 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006541F9 push 0xD786B4C
    Push(c, c.eax);  // 006541FE push eax
    W32(c.esp + 0x6Cu, 0x2u);  // 006541FF mov dword ptr [esp+0x6C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0065420D);  // 00654207 call [0x009221C4]
    Push(c, 0xCu);  // 0065420D push 0x0C
    c.esi = c.eax;  // 0065420F mov esi, eax
    CallAt(c, R32(0x922928u), 0x00654217);  // 00654211 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00654217 add esp, 0x18
    if (c.eax != 0) {  // 0065421C jz 0x00654230
        W32(c.eax, 0x7F5BA0u);  // 0065421E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6108E0u);  // 00654224 mov dword ptr [eax+0x04], 0x6108E0
        W32(c.eax + 0x8u, c.esi);  // 0065422B mov [eax+0x08], esi
        goto loc_00654232;  // 0065422E jmp 0x00654232
    }
    c.eax = 0u;  // 00654230 xor eax, eax
loc_00654232:
    Push(c, 0x0u);  // 00654232 push 0x00
    Push(c, c.eax);  // 00654234 push eax
    Push(c, c.esi);  // 00654235 push esi
    Push(c, 0x0u);  // 00654236 push 0x00
    Push(c, 0x0u);  // 00654238 push 0x00
    Push(c, 0x0u);  // 0065423A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00654242);  // 0065423C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00654242 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00654245 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.edi);  // 00654249 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x00654252);  // 0065424D call 0x0011D640
    Push(c, 0x80E2A0u);  // 00654252 push 0x80E2A0
    c.ecx = c.esp + 0x14u;  // 00654257 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00654260);  // 0065425B call 0x0011EB50
    Push(c, 0x0u);  // 00654260 push 0x00
    Push(c, 0x0u);  // 00654262 push 0x00
    Push(c, 0x0u);  // 00654264 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00654266 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065426A push 0xD786B4C
    Push(c, c.ecx);  // 0065426F push ecx
    W32(c.esp + 0x6Cu, 0x3u);  // 00654270 mov dword ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x9221C4u), 0x0065427E);  // 00654278 call [0x009221C4]
    c.edx = R32(0x921F04u);  // 0065427E mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x7F8u);  // 00654284 mov ecx, [edx+0x7F8]
    Push(c, c.ecx);  // 0065428A push ecx
    Push(c, c.eax);  // 0065428B push eax
    CallAt(c, R32(0x92252Cu), 0x00654292);  // 0065428C call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00654292 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00654295 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.edi);  // 00654299 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x006542A2);  // 0065429D call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 006542A2 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006542AC);  // 006542A7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006542AC add esp, 0x04
    Push(c, 0x80E27Cu);  // 006542AF push 0x80E27C
    c.ecx = c.esp + 0x14u;  // 006542B4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006542BD);  // 006542B8 call 0x0011EB50
    Push(c, 0x0u);  // 006542BD push 0x00
    Push(c, 0x0u);  // 006542BF push 0x00
    Push(c, 0x0u);  // 006542C1 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006542C3 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006542C7 push 0xD786B4C
    Push(c, c.eax);  // 006542CC push eax
    W32(c.esp + 0x6Cu, 0x4u);  // 006542CD mov dword ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x9221C4u), 0x006542DB);  // 006542D5 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 006542DB mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 006542E1 mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 006542E7 push ecx
    Push(c, c.eax);  // 006542E8 push eax
    CallAt(c, R32(0x92252Cu), 0x006542EF);  // 006542E9 call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 006542EF add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 006542F2 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.edi);  // 006542F6 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x006542FF);  // 006542FA call 0x0011D640
    Push(c, c.ecx);  // 006542FF push ecx
    c.ecx = c.esp;  // 00654300 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00654302 mov [esp+0x14], esp
    Push(c, 0x807728u);  // 00654306 push 0x807728
    CallAt(c, 0x0011EB50, 0x00654310);  // 0065430B call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00654310 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00654314 push edx
    CallAt(c, 0x001AA3B0, 0x0065431A);  // 00654315 call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 0065431A mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00654320 mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 00654326 push eax
    Push(c, c.ecx);  // 00654327 push ecx
    CallAt(c, R32(0x922618u), 0x0065432E);  // 00654328 call [0x00922618]
    Push(c, 0x3DCCCCCDu);  // 0065432E push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00654338);  // 00654333 call 0x0011E4F0
    c.edx = R32(0x921F04u);  // 00654338 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0065433E mov eax, [edx+0x880]
    Push(c, c.eax);  // 00654344 push eax
    CallAt(c, R32(0x92250Cu), 0x0065434B);  // 00654345 call [0x0092250C]
    c.esp = c.esp + 0x18u;  // 0065434B add esp, 0x18
    Push(c, 0x812D14u);  // 0065434E push 0x812D14
    c.ecx = c.esp + 0x14u;  // 00654353 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065435C);  // 00654357 call 0x0011EB50
    W32(c.esp + 0x58u, 0x5u);  // 0065435C mov dword ptr [esp+0x58], 0x05
    Push(c, 0x0u);  // 00654364 push 0x00
    Push(c, 0x0u);  // 00654366 push 0x00
    Push(c, 0x0u);  // 00654368 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0065436A lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065436E push 0xD786B4C
    Push(c, c.eax);  // 00654373 push eax
    CallAt(c, R32(0x9221C4u), 0x0065437A);  // 00654374 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0065437A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0065437D lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00654381 mov esi, eax
    W32(c.esp + 0x58u, c.edi);  // 00654383 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x0065438C);  // 00654387 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0065438C mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00654391 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 00654397 mov eax, [eax+0x880]
    Push(c, c.ecx);  // 0065439D push ecx
    Push(c, c.eax);  // 0065439E push eax
    CallAt(c, R32(0x92268Cu), 0x006543A5);  // 0065439F call [0x0092268C]
    c.ecx = c.esp + 0x40u;  // 006543A5 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 006543A9 push esi
    Push(c, c.ecx);  // 006543AA push ecx
    CallAt(c, R32(0x922BA0u), 0x006543B1);  // 006543AB call [0x00922BA0]
    c.edx = R32(c.eax);  // 006543B1 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 006543B3 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 006543B7 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 006543BA mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 006543BE mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 006543C1 lea eax, [esp+0x54]
    Push(c, c.esi);  // 006543C5 push esi
    Push(c, c.eax);  // 006543C6 push eax
    W32(c.esp + 0x40u, c.edx);  // 006543C7 mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x006543D1);  // 006543CB call [0x00922B20]
    c.ecx = R32(c.eax);  // 006543D1 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 006543D3 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 006543D7 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 006543DA mov ecx, [0x00921F04]
    W32(c.esp + 0x48u, c.edx);  // 006543E0 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006543E4 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 006543E7 push 0x01
    W32(c.esp + 0x50u, c.eax);  // 006543E9 mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x880u);  // 006543ED mov eax, [ecx+0x880]
    c.edx = c.esp + 0x3Cu;  // 006543F3 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006543F7 push edx
    c.ecx = c.esp + 0x4Cu;  // 006543F8 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006543FC push ecx
    Push(c, c.eax);  // 006543FD push eax
    CallAt(c, R32(0x9226F8u), 0x00654404);  // 006543FE call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00654404 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0065440A mov eax, [edx+0x854]
    Push(c, c.eax);  // 00654410 push eax
    CallAt(c, R32(0x92250Cu), 0x00654417);  // 00654411 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 00654417 add esp, 0x2C
    Push(c, 0x812D00u);  // 0065441A push 0x812D00
    c.ecx = c.esp + 0x14u;  // 0065441F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00654428);  // 00654423 call 0x0011EB50
    Push(c, 0x0u);  // 00654428 push 0x00
    Push(c, 0x0u);  // 0065442A push 0x00
    Push(c, 0x0u);  // 0065442C push 0x00
    c.eax = c.esp + 0x1Cu;  // 0065442E lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00654432 push 0xD786B4C
    Push(c, c.eax);  // 00654437 push eax
    W32(c.esp + 0x6Cu, 0x6u);  // 00654438 mov dword ptr [esp+0x6C], 0x06
    CallAt(c, R32(0x9221C4u), 0x00654446);  // 00654440 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00654446 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00654449 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0065444D mov esi, eax
    W32(c.esp + 0x58u, c.edi);  // 0065444F mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x00654458);  // 00654453 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00654458 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0065445D mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x854u);  // 00654463 mov eax, [eax+0x854]
    Push(c, c.ecx);  // 00654469 push ecx
    Push(c, c.eax);  // 0065446A push eax
    CallAt(c, R32(0x92268Cu), 0x00654471);  // 0065446B call [0x0092268C]
    c.ecx = c.esp + 0x4Cu;  // 00654471 lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 00654475 push esi
    Push(c, c.ecx);  // 00654476 push ecx
    CallAt(c, R32(0x922BA0u), 0x0065447D);  // 00654477 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0065447D mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0065447F mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00654483 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00654486 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 0065448A mov edx, [eax+0x08]
    c.eax = c.esp + 0x48u;  // 0065448D lea eax, [esp+0x48]
    Push(c, c.esi);  // 00654491 push esi
    Push(c, c.eax);  // 00654492 push eax
    W32(c.esp + 0x4Cu, c.edx);  // 00654493 mov [esp+0x4C], edx
    CallAt(c, R32(0x922B20u), 0x0065449D);  // 00654497 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0065449D mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0065449F mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 006544A3 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 006544A6 mov ecx, [0x00921F04]
    W32(c.esp + 0x3Cu, c.edx);  // 006544AC mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 006544B0 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 006544B3 push 0x01
    W32(c.esp + 0x44u, c.eax);  // 006544B5 mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0x854u);  // 006544B9 mov eax, [ecx+0x854]
    c.edx = c.esp + 0x48u;  // 006544BF lea edx, [esp+0x48]
    Push(c, c.edx);  // 006544C3 push edx
    c.ecx = c.esp + 0x40u;  // 006544C4 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006544C8 push ecx
    Push(c, c.eax);  // 006544C9 push eax
    CallAt(c, R32(0x9226F8u), 0x006544D0);  // 006544CA call [0x009226F8]
    c.edx = R32(0x921F04u);  // 006544D0 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 006544D6 mov eax, [edx+0x960]
    Push(c, c.eax);  // 006544DC push eax
    CallAt(c, R32(0x92250Cu), 0x006544E3);  // 006544DD call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 006544E3 add esp, 0x2C
    Push(c, 0x812CECu);  // 006544E6 push 0x812CEC
    c.ecx = c.esp + 0x14u;  // 006544EB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006544F4);  // 006544EF call 0x0011EB50
    Push(c, 0x0u);  // 006544F4 push 0x00
    Push(c, 0x0u);  // 006544F6 push 0x00
    Push(c, 0x0u);  // 006544F8 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006544FA lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006544FE push 0xD786B4C
    Push(c, c.eax);  // 00654503 push eax
    W32(c.esp + 0x6Cu, 0x7u);  // 00654504 mov dword ptr [esp+0x6C], 0x07
    CallAt(c, R32(0x9221C4u), 0x00654512);  // 0065450C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00654512 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00654515 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00654519 mov esi, eax
    W32(c.esp + 0x58u, c.edi);  // 0065451B mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x00654524);  // 0065451F call 0x0011D640
    c.eax = R32(0x921F04u);  // 00654524 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00654529 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x960u);  // 0065452F mov eax, [eax+0x960]
    Push(c, c.ecx);  // 00654535 push ecx
    Push(c, c.eax);  // 00654536 push eax
    CallAt(c, R32(0x92268Cu), 0x0065453D);  // 00654537 call [0x0092268C]
    c.ecx = c.esp + 0x4Cu;  // 0065453D lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 00654541 push esi
    Push(c, c.ecx);  // 00654542 push ecx
    CallAt(c, R32(0x922BA0u), 0x00654549);  // 00654543 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00654549 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0065454B mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0065454F mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00654552 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00654556 mov edx, [eax+0x08]
    c.eax = c.esp + 0x48u;  // 00654559 lea eax, [esp+0x48]
    Push(c, c.esi);  // 0065455D push esi
    Push(c, c.eax);  // 0065455E push eax
    W32(c.esp + 0x4Cu, c.edx);  // 0065455F mov [esp+0x4C], edx
    CallAt(c, R32(0x922B20u), 0x00654569);  // 00654563 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00654569 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0065456B mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0065456F mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00654572 mov ecx, [0x00921F04]
    W32(c.esp + 0x3Cu, c.edx);  // 00654578 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0065457C mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0065457F push 0x01
    W32(c.esp + 0x44u, c.eax);  // 00654581 mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0x960u);  // 00654585 mov eax, [ecx+0x960]
    c.edx = c.esp + 0x48u;  // 0065458B lea edx, [esp+0x48]
    Push(c, c.edx);  // 0065458F push edx
    c.ecx = c.esp + 0x40u;  // 00654590 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00654594 push ecx
    Push(c, c.eax);  // 00654595 push eax
    CallAt(c, R32(0x9226F8u), 0x0065459C);  // 00654596 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 0065459C mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 006545A2 mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 006545A8 push eax
    CallAt(c, R32(0x92250Cu), 0x006545AF);  // 006545A9 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 006545AF add esp, 0x2C
    Push(c, 0x812CD8u);  // 006545B2 push 0x812CD8
    c.ecx = c.esp + 0x14u;  // 006545B7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006545C0);  // 006545BB call 0x0011EB50
    Push(c, 0x0u);  // 006545C0 push 0x00
    Push(c, 0x0u);  // 006545C2 push 0x00
    Push(c, 0x0u);  // 006545C4 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006545C6 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006545CA push 0xD786B4C
    Push(c, c.eax);  // 006545CF push eax
    W32(c.esp + 0x6Cu, 0x8u);  // 006545D0 mov dword ptr [esp+0x6C], 0x08
    CallAt(c, R32(0x9221C4u), 0x006545DE);  // 006545D8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006545DE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006545E1 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006545E5 mov esi, eax
    W32(c.esp + 0x58u, c.edi);  // 006545E7 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x006545F0);  // 006545EB call 0x0011D640
    c.eax = R32(0x921F04u);  // 006545F0 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 006545F5 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x8B8u);  // 006545FB mov eax, [eax+0x8B8]
    Push(c, c.ecx);  // 00654601 push ecx
    Push(c, c.eax);  // 00654602 push eax
    CallAt(c, R32(0x92268Cu), 0x00654609);  // 00654603 call [0x0092268C]
    c.ecx = c.esp + 0x4Cu;  // 00654609 lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 0065460D push esi
    Push(c, c.ecx);  // 0065460E push ecx
    CallAt(c, R32(0x922BA0u), 0x00654615);  // 0065460F call [0x00922BA0]
    c.edx = R32(c.eax);  // 00654615 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 00654617 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0065461B mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0065461E mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00654622 mov edx, [eax+0x08]
    c.eax = c.esp + 0x48u;  // 00654625 lea eax, [esp+0x48]
    Push(c, c.esi);  // 00654629 push esi
    Push(c, c.eax);  // 0065462A push eax
    W32(c.esp + 0x4Cu, c.edx);  // 0065462B mov [esp+0x4C], edx
    CallAt(c, R32(0x922B20u), 0x00654635);  // 0065462F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00654635 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00654637 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0065463B mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0065463E mov ecx, [0x00921F04]
    W32(c.esp + 0x3Cu, c.edx);  // 00654644 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 00654648 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0065464B push 0x01
    W32(c.esp + 0x44u, c.eax);  // 0065464D mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0x8B8u);  // 00654651 mov eax, [ecx+0x8B8]
    c.edx = c.esp + 0x48u;  // 00654657 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0065465B push edx
    c.ecx = c.esp + 0x40u;  // 0065465C lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00654660 push ecx
    Push(c, c.eax);  // 00654661 push eax
    CallAt(c, R32(0x9226F8u), 0x00654668);  // 00654662 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00654668 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 0065466E mov eax, [edx+0x95C]
    Push(c, c.eax);  // 00654674 push eax
    CallAt(c, R32(0x92250Cu), 0x0065467B);  // 00654675 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 0065467B add esp, 0x2C
    Push(c, 0x812CC4u);  // 0065467E push 0x812CC4
    c.ecx = c.esp + 0x14u;  // 00654683 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065468C);  // 00654687 call 0x0011EB50
    Push(c, 0x0u);  // 0065468C push 0x00
    Push(c, 0x0u);  // 0065468E push 0x00
    Push(c, 0x0u);  // 00654690 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00654692 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00654696 push 0xD786B4C
    Push(c, c.eax);  // 0065469B push eax
    W32(c.esp + 0x6Cu, 0x9u);  // 0065469C mov dword ptr [esp+0x6C], 0x09
    CallAt(c, R32(0x9221C4u), 0x006546AA);  // 006546A4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006546AA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006546AD lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006546B1 mov esi, eax
    W32(c.esp + 0x58u, c.edi);  // 006546B3 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x006546BC);  // 006546B7 call 0x0011D640
    Push(c, c.esi);  // 006546BC push esi
    c.ecx = c.esp + 0x48u;  // 006546BD lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006546C1 push ecx
    CallAt(c, R32(0x922BA0u), 0x006546C8);  // 006546C2 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006546C8 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 006546CA mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 006546CE mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 006546D1 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 006546D5 mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 006546D8 lea eax, [esp+0x40]
    Push(c, c.esi);  // 006546DC push esi
    Push(c, c.eax);  // 006546DD push eax
    W32(c.esp + 0x44u, c.edx);  // 006546DE mov [esp+0x44], edx
    CallAt(c, R32(0x922B20u), 0x006546E8);  // 006546E2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006546E8 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 006546EA mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 006546EE mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 006546F1 mov ecx, [0x00921F04]
    W32(c.esp + 0x34u, c.edx);  // 006546F7 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 006546FB mov eax, [eax+0x08]
    Push(c, 0x1u);  // 006546FE push 0x01
    W32(c.esp + 0x3Cu, c.eax);  // 00654700 mov [esp+0x3C], eax
    c.eax = R32(c.ecx + 0x95Cu);  // 00654704 mov eax, [ecx+0x95C]
    c.edx = c.esp + 0x40u;  // 0065470A lea edx, [esp+0x40]
    Push(c, c.edx);  // 0065470E push edx
    c.ecx = c.esp + 0x38u;  // 0065470F lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00654713 push ecx
    Push(c, c.eax);  // 00654714 push eax
    CallAt(c, R32(0x9226F8u), 0x0065471B);  // 00654715 call [0x009226F8]
    c.esp = c.esp + 0x20u;  // 0065471B add esp, 0x20
    Push(c, 0x82DDA8u);  // 0065471E push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00654723 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0065472C);  // 00654727 call 0x0011EB50
    c.ebx = 0xAu;  // 0065472C mov ebx, 0x0A
    Push(c, 0x80E26Cu);  // 00654731 push 0x80E26C
    c.ecx = c.esp + 0x18u;  // 00654736 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.ebx);  // 0065473A mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x00654743);  // 0065473E call 0x0011EB50
    Push(c, 0x0u);  // 00654743 push 0x00
    Push(c, 0x0u);  // 00654745 push 0x00
    c.edx = c.esp + 0x20u;  // 00654747 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0065474B push edx
    c.eax = c.esp + 0x20u;  // 0065474C lea eax, [esp+0x20]
    Push(c, c.eax);  // 00654750 push eax
    W8(c.esp + 0x68u, uint8_t(0xBu));  // 00654751 mov byte ptr [esp+0x68], 0x0B
    CallAt(c, R32(0x9221CCu), 0x0065475C);  // 00654756 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0065475C add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, c.eax);  // 00654761 mov [esp+0x1C], eax
    if (ua == ub) {  // 00654765 jnz 0x0065476F
        W32(c.esp + 0x1Cu, 0x0u);  // 00654767 mov dword ptr [esp+0x1C], 0x00
    }
    c.ecx = c.esp + 0x14u;  // 0065476F lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00654773 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x0065477C);  // 00654777 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0065477C lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.edi);  // 00654780 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x00654789);  // 00654784 call 0x0011D640
    c.edx = R32(0x921F04u);  // 00654789 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 0065478F mov eax, [edx+0x95C]
    c.ecx = c.esp + 0x1Cu;  // 00654795 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00654799 push ecx
    Push(c, c.eax);  // 0065479A push eax
    CallAt(c, R32(0x922688u), 0x006547A1);  // 0065479B call [0x00922688]
    c.ecx = R32(c.esp + 0x58u);  // 006547A1 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 006547A5 add esp, 0x08
    c.edi = Pop(c);  // 006547A8 pop edi
    c.esi = Pop(c);  // 006547A9 pop esi
    c.ebp = Pop(c);  // 006547AA pop ebp
    W32(c.fs_base, c.ecx);  // 006547AB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006547B2 pop ebx
    c.esp = c.esp + 0x4Cu;  // 006547B3 add esp, 0x4C
    return Ret(c);  // 006547B6 ret
}

// Bro_pianlupo__event8_radio_room (0065A9E0): calls the script interface's GScr_GetEntArray ("ev8_bunker_trig1"), Scr_HashName ("piano_lupo::event8_radio_room"), the script interface's GScr_GetEntVar, the script interface's GScr_SetCvar ("r_zfar"), the script interface's Scr_QueueNotify (2 times), Scr_HashName ("naval guy move up 11"), the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "ev8_bunker_goal1"), the script interface's GScr_SetGoalPosFromNode, BroLvl_piano_lupo_Event8BunkerGoals_WaitLoop_616130, the script interface's GScr_GetEntArray ("ev8_bunker_trig2"), Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev8_front_door"), the script interface's Ent_RotateYaw, the script interface's GScr_GetEntArray ("ev8_front_door"), the script interface's GScr_ConnectPaths, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "ev8_naval_goal11"), the script interface's GScr_GetNode ("targetname", "ev8_bunker_goal1"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySoundWithNotify ("PIA_E08L02_HAW_AlrightMan"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("PIA_E08L03_MAN_RadiosBrok"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("PIA_E08L04_HAW_HowAboutTh"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("PIA_E08L05_MAN_IThinkSoGo"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("PIA_E08L06_HAW_GetDownThe"), Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev8_bunker_trig1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xE2A210CF, 0x5DC0477D, 0x276E5B64, 0xE337FBDA, 0x3DCCCCCD, 0x3F000000, 0xC2B40000, 0xC54429A9, 0xA47B3577, 0xDC26914E, 0xD43E19BD, 0xD52CC6B7); threads of BroLvl_piano_lupo_Ev8LeaveMainBunker; in an SEH frame, its script strings released
void Bro_pianlupo__event8_radio_room(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0065A9E0 push 0xFFFFFFFF
    Push(c, 0x3584F4u);  // 0065A9E2 push 0x3584F4
    c.eax = R32(c.fs_base);  // 0065A9E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065A9ED push eax
    W32(c.fs_base, c.esp);  // 0065A9EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0065A9F5 sub esp, 0x40
    Push(c, c.ebx);  // 0065A9F8 push ebx
    Push(c, c.ebp);  // 0065A9F9 push ebp
    Push(c, c.esi);  // 0065A9FA push esi
    Push(c, c.edi);  // 0065A9FB push edi
    Push(c, 0x812E30u);  // 0065A9FC push 0x812E30
    c.ecx = c.esp + 0x14u;  // 0065AA01 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065AA0A);  // 0065AA05 call 0x0011EB50
    c.ebp = 0u;  // 0065AA0A xor ebp, ebp
    Push(c, c.ebp);  // 0065AA0C push ebp
    Push(c, c.ebp);  // 0065AA0D push ebp
    Push(c, c.ebp);  // 0065AA0E push ebp
    c.eax = c.esp + 0x1Cu;  // 0065AA0F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065AA13 push 0xD786B4C
    Push(c, c.eax);  // 0065AA18 push eax
    W32(c.esp + 0x6Cu, c.ebp);  // 0065AA19 mov [esp+0x6C], ebp
    CallAt(c, R32(0x9221C4u), 0x0065AA23);  // 0065AA1D call [0x009221C4]
    c.ecx = c.esp + 0x30u;  // 0065AA23 lea ecx, [esp+0x30]
    Push(c, 0x812E10u);  // 0065AA27 push 0x812E10
    Push(c, c.ecx);  // 0065AA2C push ecx
    c.esi = c.eax;  // 0065AA2D mov esi, eax
    CallAt(c, 0x0011D890, 0x0065AA34);  // 0065AA2F call 0x0011D890
    c.eax = R32(c.eax);  // 0065AA34 mov eax, [eax]
    Push(c, c.eax);  // 0065AA36 push eax
    Push(c, 0xE2A210CFu);  // 0065AA37 push 0xE2A210CF
    Push(c, c.esi);  // 0065AA3C push esi
    CallAt(c, R32(0x9221C0u), 0x0065AA43);  // 0065AA3D call [0x009221C0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0065AA43 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 0065AA46 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0065AA49 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.edi);  // 0065AA4D mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x0065AA56);  // 0065AA51 call 0x0011D640
    Push(c, 0x839704u);  // 0065AA56 push 0x839704
    Push(c, 0x83C34Cu);  // 0065AA5B push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x0065AA66);  // 0065AA60 call [0x009222E4]
    c.eax = R32(0x921F04u);  // 0065AA66 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0065AA6B add esp, 0x08
    if (c.eax != c.ebp) {  // 0065AA70 jz 0x0065AA77
        c.eax = c.eax + 0x4u;  // 0065AA72 add eax, 0x04
        goto loc_0065AA79;  // 0065AA75 jmp 0x0065AA79
    }
    c.eax = 0u;  // 0065AA77 xor eax, eax
loc_0065AA79:
    c.eax = R32(c.eax);  // 0065AA79 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 0065AA7B push 0x5DC0477D
    Push(c, c.eax);  // 0065AA80 push eax
    CallAt(c, R32(0x9221A4u), 0x0065AA87);  // 0065AA81 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0065AA87 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0065AA8C add esp, 0x08
    if (c.eax != c.ebp) {  // 0065AA91 jz 0x0065AA98
        c.eax = c.eax + 0x4u;  // 0065AA93 add eax, 0x04
        goto loc_0065AA9A;  // 0065AA96 jmp 0x0065AA9A
    }
    c.eax = 0u;  // 0065AA98 xor eax, eax
loc_0065AA9A:
    c.eax = R32(c.eax);  // 0065AA9A mov eax, [eax]
    Push(c, 0x276E5B64u);  // 0065AA9C push 0x276E5B64
    Push(c, c.eax);  // 0065AAA1 push eax
    CallAt(c, R32(0x9221A4u), 0x0065AAA8);  // 0065AAA2 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0065AAA8 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0065AAAD add esp, 0x08
    if (c.eax != c.ebp) {  // 0065AAB2 jz 0x0065AAB9
        c.esi = c.eax + 0x4u;  // 0065AAB4 lea esi, [eax+0x04]
        goto loc_0065AABB;  // 0065AAB7 jmp 0x0065AABB
    }
    c.esi = 0u;  // 0065AAB9 xor esi, esi
loc_0065AABB:
    c.edx = c.esp + 0x1Cu;  // 0065AABB lea edx, [esp+0x1C]
    Push(c, 0x80E100u);  // 0065AABF push 0x80E100
    Push(c, c.edx);  // 0065AAC4 push edx
    CallAt(c, 0x0011D890, 0x0065AACA);  // 0065AAC5 call 0x0011D890
    c.eax = R32(c.eax);  // 0065AACA mov eax, [eax]
    c.ecx = R32(c.esi);  // 0065AACC mov ecx, [esi]
    Push(c, c.eax);  // 0065AACE push eax
    Push(c, c.ecx);  // 0065AACF push ecx
    CallAt(c, R32(0x9221A4u), 0x0065AAD6);  // 0065AAD0 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0065AAD6 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0065AAD9 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0065AADE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0065AAE7);  // 0065AAE2 call 0x0011EB50
    c.ebx = 0x1u;  // 0065AAE7 mov ebx, 0x01
    Push(c, 0x80F618u);  // 0065AAEC push 0x80F618
    c.ecx = c.esp + 0x18u;  // 0065AAF1 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.ebx);  // 0065AAF5 mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x0065AAFE);  // 0065AAF9 call 0x0011EB50
    Push(c, c.ebp);  // 0065AAFE push ebp
    Push(c, c.ebp);  // 0065AAFF push ebp
    c.eax = c.esp + 0x24u;  // 0065AB00 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0065AB04 push eax
    c.ecx = c.esp + 0x20u;  // 0065AB05 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0065AB09 push ecx
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 0065AB0A mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221CCu), 0x0065AB15);  // 0065AB0F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0065AB15 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 0065AB1A mov [esp+0x10], eax
    if (ua == ub) {  // 0065AB1E jnz 0x0065AB24
        W32(c.esp + 0x10u, c.ebp);  // 0065AB20 mov [esp+0x10], ebp
    }
    c.edx = R32(0x921F04u);  // 0065AB24 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0065AB2A mov eax, [edx+0x880]
    c.ecx = c.esp + 0x10u;  // 0065AB30 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0065AB34 push ecx
    Push(c, c.eax);  // 0065AB35 push eax
    CallAt(c, R32(0x922688u), 0x0065AB3C);  // 0065AB36 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0065AB3C add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0065AB3F lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 0065AB43 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x0065AB4C);  // 0065AB47 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0065AB4C lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.edi);  // 0065AB50 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x0065AB59);  // 0065AB54 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0065AB59 mov edx, [0x00921F04]
    W32(c.edx + 0x91Cu, c.ebp);  // 0065AB5F mov [edx+0x91C], ebp
    c.eax = R32(0x921F04u);  // 0065AB65 mov eax, [0x00921F04]
    W32(c.eax + 0x998u, c.ebp);  // 0065AB6A mov [eax+0x998], ebp
    c.eax = R32(0x921F04u);  // 0065AB70 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0065AB77 jz 0x0065AB7E
        c.ecx = c.eax + 0x4u;  // 0065AB79 lea ecx, [eax+0x04]
        goto loc_0065AB80;  // 0065AB7C jmp 0x0065AB80
    }
    c.ecx = 0u;  // 0065AB7E xor ecx, ecx
loc_0065AB80:
    Push(c, c.ecx);  // 0065AB80 push ecx
    c.ecx = R32(c.ecx);  // 0065AB81 mov ecx, [ecx]
    c.eax = c.esp;  // 0065AB83 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0065AB85 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0065AB89 mov [eax], ecx
    CallAt(c, 0x00616130, 0x0065AB90);  // 0065AB8B call 0x00616130
    c.esp = c.esp + 0x4u;  // 0065AB90 add esp, 0x04
    Push(c, 0x80F4F4u);  // 0065AB93 push 0x80F4F4
    c.ecx = c.esp + 0x20u;  // 0065AB98 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0065ABA1);  // 0065AB9C call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0065ABA1 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0065ABA6 push eax
    Push(c, c.ecx);  // 0065ABA7 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0065ABA8 mov [esp+0x1C], esp
    c.esi = c.esp;  // 0065ABAC mov esi, esp
    Push(c, c.ebp);  // 0065ABAE push ebp
    Push(c, c.ebp);  // 0065ABAF push ebp
    Push(c, c.ebp);  // 0065ABB0 push ebp
    c.edx = c.esp + 0x30u;  // 0065ABB1 lea edx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 0065ABB5 push 0xD786B4C
    Push(c, c.edx);  // 0065ABBA push edx
    W32(c.esp + 0x74u, 0x3u);  // 0065ABBB mov dword ptr [esp+0x74], 0x03
    CallAt(c, R32(0x9221C4u), 0x0065ABC9);  // 0065ABC3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0065ABC9 add esp, 0x14
    W32(c.esi, c.eax);  // 0065ABCC mov [esi], eax
    CallAt(c, 0x0011E570, 0x0065ABD3);  // 0065ABCE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0065ABD3 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0065ABD6 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.edi);  // 0065ABDA mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x0065ABE3);  // 0065ABDE call 0x0011D640
    c.eax = R32(0x921F04u);  // 0065ABE3 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0065ABEA jz 0x0065ABF1
        c.eax = c.eax + 0x4u;  // 0065ABEC add eax, 0x04
        goto loc_0065ABF3;  // 0065ABEF jmp 0x0065ABF3
    }
    c.eax = 0u;  // 0065ABF1 xor eax, eax
loc_0065ABF3:
    c.eax = R32(c.eax);  // 0065ABF3 mov eax, [eax]
    Push(c, 0xE337FBDAu);  // 0065ABF5 push 0xE337FBDA
    Push(c, c.eax);  // 0065ABFA push eax
    CallAt(c, R32(0x9221A4u), 0x0065AC01);  // 0065ABFB call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0065AC01 add esp, 0x08
    Push(c, 0x8129E0u);  // 0065AC04 push 0x8129E0
    c.ecx = c.esp + 0x20u;  // 0065AC09 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0065AC12);  // 0065AC0D call 0x0011EB50
    Push(c, c.ebp);  // 0065AC12 push ebp
    Push(c, c.ebp);  // 0065AC13 push ebp
    Push(c, c.ebp);  // 0065AC14 push ebp
    c.eax = c.esp + 0x28u;  // 0065AC15 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0065AC19 push 0xD786B4C
    Push(c, c.eax);  // 0065AC1E push eax
    W32(c.esp + 0x6Cu, 0x4u);  // 0065AC1F mov dword ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x9221C4u), 0x0065AC2D);  // 0065AC27 call [0x009221C4]
    Push(c, 0x3DCCCCCDu);  // 0065AC2D push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 0065AC32 push 0x3DCCCCCD
    Push(c, 0x3F000000u);  // 0065AC37 push 0x3F000000
    Push(c, 0xC2B40000u);  // 0065AC3C push 0xC2B40000
    Push(c, c.eax);  // 0065AC41 push eax
    CallAt(c, R32(0x9227B0u), 0x0065AC48);  // 0065AC42 call [0x009227B0]
    c.esp = c.esp + 0x28u;  // 0065AC48 add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 0065AC4B lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.edi);  // 0065AC4F mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x0065AC58);  // 0065AC53 call 0x0011D640
    Push(c, 0x8129E0u);  // 0065AC58 push 0x8129E0
    c.ecx = c.esp + 0x20u;  // 0065AC5D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0065AC66);  // 0065AC61 call 0x0011EB50
    Push(c, c.ebp);  // 0065AC66 push ebp
    Push(c, c.ebp);  // 0065AC67 push ebp
    Push(c, c.ebp);  // 0065AC68 push ebp
    c.ecx = c.esp + 0x28u;  // 0065AC69 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0065AC6D push 0xD786B4C
    Push(c, c.ecx);  // 0065AC72 push ecx
    W32(c.esp + 0x6Cu, 0x5u);  // 0065AC73 mov dword ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x9221C4u), 0x0065AC81);  // 0065AC7B call [0x009221C4]
    Push(c, c.eax);  // 0065AC81 push eax
    CallAt(c, R32(0x922574u), 0x0065AC88);  // 0065AC82 call [0x00922574]
    c.esp = c.esp + 0x18u;  // 0065AC88 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 0065AC8B lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.edi);  // 0065AC8F mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x0065AC98);  // 0065AC93 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0065AC98 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0065AC9F jz 0x0065ACA6
        c.eax = c.eax + 0x4u;  // 0065ACA1 add eax, 0x04
        goto loc_0065ACA8;  // 0065ACA4 jmp 0x0065ACA8
    }
    c.eax = 0u;  // 0065ACA6 xor eax, eax
loc_0065ACA8:
    c.esi = R32(c.eax);  // 0065ACA8 mov esi, [eax]
    Push(c, 0xCu);  // 0065ACAA push 0x0C
    CallAt(c, R32(0x922928u), 0x0065ACB2);  // 0065ACAC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065ACB2 add esp, 0x04
    if (c.eax != c.ebp) {  // 0065ACB7 jz 0x0065ACCB
        W32(c.eax, 0x7F5BA0u);  // 0065ACB9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6599B0u);  // 0065ACBF mov dword ptr [eax+0x04], 0x6599B0
        W32(c.eax + 0x8u, c.esi);  // 0065ACC6 mov [eax+0x08], esi
        goto loc_0065ACCD;  // 0065ACC9 jmp 0x0065ACCD
    }
    c.eax = 0u;  // 0065ACCB xor eax, eax
loc_0065ACCD:
    Push(c, c.ebp);  // 0065ACCD push ebp
    Push(c, c.eax);  // 0065ACCE push eax
    Push(c, c.esi);  // 0065ACCF push esi
    Push(c, c.ebp);  // 0065ACD0 push ebp
    Push(c, c.ebp);  // 0065ACD1 push ebp
    Push(c, c.ebp);  // 0065ACD2 push ebp
    CallAt(c, R32(0x92216Cu), 0x0065ACD9);  // 0065ACD3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0065ACD9 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0065ACDC push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0065ACE1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0065ACEA);  // 0065ACE5 call 0x0011EB50
    Push(c, 0x80E0ECu);  // 0065ACEA push 0x80E0EC
    c.ecx = c.esp + 0x20u;  // 0065ACEF lea ecx, [esp+0x20]
    W32(c.esp + 0x5Cu, 0x6u);  // 0065ACF3 mov dword ptr [esp+0x5C], 0x06
    CallAt(c, 0x0011EB50, 0x0065AD00);  // 0065ACFB call 0x0011EB50
    Push(c, c.ebp);  // 0065AD00 push ebp
    Push(c, c.ebp);  // 0065AD01 push ebp
    c.edx = c.esp + 0x1Cu;  // 0065AD02 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065AD06 push edx
    c.eax = c.esp + 0x28u;  // 0065AD07 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0065AD0B push eax
    W8(c.esp + 0x68u, uint8_t(0x7u));  // 0065AD0C mov byte ptr [esp+0x68], 0x07
    CallAt(c, R32(0x9221CCu), 0x0065AD17);  // 0065AD11 call [0x009221CC]
    c.ebx = c.eax;  // 0065AD17 mov ebx, eax
    c.esp = c.esp + 0x10u;  // 0065AD19 add esp, 0x10
    zf = c.ebx == c.edi;  // 0065AD1C cmp ebx, edi
    c.ecx = c.esp + 0x1Cu;  // 0065AD1E lea ecx, [esp+0x1C]
    if (zf) c.ebx = c.ebp;  // 0065AD22 cmovz ebx, ebp
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 0065AD25 mov byte ptr [esp+0x58], 0x06
    CallAt(c, 0x0011D640, 0x0065AD2F);  // 0065AD2A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0065AD2F lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.edi);  // 0065AD33 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x0065AD3C);  // 0065AD37 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0065AD3C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0065AD41 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0065AD4A);  // 0065AD45 call 0x0011EB50
    Push(c, 0x80F618u);  // 0065AD4A push 0x80F618
    c.ecx = c.esp + 0x20u;  // 0065AD4F lea ecx, [esp+0x20]
    W32(c.esp + 0x5Cu, 0x8u);  // 0065AD53 mov dword ptr [esp+0x5C], 0x08
    CallAt(c, 0x0011EB50, 0x0065AD60);  // 0065AD5B call 0x0011EB50
    Push(c, c.ebp);  // 0065AD60 push ebp
    Push(c, c.ebp);  // 0065AD61 push ebp
    c.ecx = c.esp + 0x1Cu;  // 0065AD62 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0065AD66 push ecx
    c.edx = c.esp + 0x28u;  // 0065AD67 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0065AD6B push edx
    W8(c.esp + 0x68u, uint8_t(0x9u));  // 0065AD6C mov byte ptr [esp+0x68], 0x09
    CallAt(c, R32(0x9221CCu), 0x0065AD77);  // 0065AD71 call [0x009221CC]
    c.esi = c.eax;  // 0065AD77 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0065AD79 add esp, 0x10
    zf = c.esi == c.edi;  // 0065AD7C cmp esi, edi
    c.ecx = c.esp + 0x1Cu;  // 0065AD7E lea ecx, [esp+0x1C]
    if (zf) c.esi = c.ebp;  // 0065AD82 cmovz esi, ebp
    W8(c.esp + 0x58u, uint8_t(0x8u));  // 0065AD85 mov byte ptr [esp+0x58], 0x08
    CallAt(c, 0x0011D640, 0x0065AD8F);  // 0065AD8A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0065AD8F lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.edi);  // 0065AD93 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x0065AD9C);  // 0065AD97 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 0065AD9C mov ecx, [0x00921F04]
    c.eax = c.esp + 0x1Cu;  // 0065ADA2 lea eax, [esp+0x1C]
    c.ebp = 0x7111D4Fu;  // 0065ADA6 mov ebp, 0x7111D4F
    Push(c, c.eax);  // 0065ADAB push eax
    c.ecx = c.ecx + 0x19Cu;  // 0065ADAC add ecx, 0x19C
    W32(c.esp + 0x18u, c.ebp);  // 0065ADB2 mov [esp+0x18], ebp
    W32(c.esp + 0x20u, 0xC54429A9u);  // 0065ADB6 mov dword ptr [esp+0x20], 0xC54429A9
    CallAt(c, 0x004641E0, 0x0065ADC3);  // 0065ADBE call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 0065ADC3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0065ADC7 push ecx
    c.edi = c.eax;  // 0065ADC8 mov edi, eax
    c.edx = c.esp + 0x2Cu;  // 0065ADCA lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0065ADCE push edx
    c.ecx = c.edi;  // 0065ADCF mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0065ADD6);  // 0065ADD1 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0065ADD6 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x28u);  // 0065ADD9 mov eax, [esp+0x28]
    if (c.eax == c.ecx) {  // 0065ADDF jnz 0x0065AE00
        c.eax = c.esp + 0x1Cu;  // 0065ADE1 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0065ADE5 push eax
        c.ecx = c.esp + 0x18u;  // 0065ADE6 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0065ADEA push ecx
        c.ecx = c.edi;  // 0065ADEB mov ecx, edi
        W32(c.esp + 0x24u, c.ebp);  // 0065ADED mov [esp+0x24], ebp
        W32(c.esp + 0x28u, 0x0u);  // 0065ADF1 mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x004608A0, 0x0065ADFE);  // 0065ADF9 call 0x004608A0
        c.eax = R32(c.eax);  // 0065ADFE mov eax, [eax]
    }
    c.edi = R32(c.eax + 0xCu);  // 0065AE00 mov edi, [eax+0x0C]
    c.edx = c.esp + 0x1Cu;  // 0065AE03 lea edx, [esp+0x1C]
    Push(c, c.esi);  // 0065AE07 push esi
    Push(c, c.edx);  // 0065AE08 push edx
    CallAt(c, R32(0x922AC0u), 0x0065AE0F);  // 0065AE09 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0065AE0F mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0065AE11 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0065AE15 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0065AE18 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0065AE1C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x4Cu;  // 0065AE1F lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 0065AE23 push esi
    Push(c, c.ecx);  // 0065AE24 push ecx
    W32(c.esp + 0x44u, c.eax);  // 0065AE25 mov [esp+0x44], eax
    CallAt(c, R32(0x922AB8u), 0x0065AE2F);  // 0065AE29 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0065AE2F mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0065AE31 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0065AE35 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 0065AE38 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0065AE3C mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 0065AE3F mov eax, [0x00921F04]
    Push(c, c.edi);  // 0065AE44 push edi
    W32(c.esp + 0x54u, c.edx);  // 0065AE45 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x880u);  // 0065AE49 mov eax, [eax+0x880]
    c.ecx = c.esp + 0x40u;  // 0065AE4F lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0065AE53 push ecx
    c.edx = c.esp + 0x50u;  // 0065AE54 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0065AE58 push edx
    Push(c, 0xA47B3577u);  // 0065AE59 push 0xA47B3577
    Push(c, c.eax);  // 0065AE5E push eax
    CallAt(c, R32(0x9224C0u), 0x0065AE65);  // 0065AE5F call [0x009224C0]
    c.ecx = R32(0x921F04u);  // 0065AE65 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 0065AE6B add esp, 0x24
    c.eax = c.esp + 0x1Cu;  // 0065AE6E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0065AE72 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0065AE73 add ecx, 0x19C
    W32(c.esp + 0x18u, c.ebp);  // 0065AE79 mov [esp+0x18], ebp
    W32(c.esp + 0x20u, 0xDC26914Eu);  // 0065AE7D mov dword ptr [esp+0x20], 0xDC26914E
    CallAt(c, 0x004641E0, 0x0065AE8A);  // 0065AE85 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 0065AE8A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0065AE8E push ecx
    c.esi = c.eax;  // 0065AE8F mov esi, eax
    c.edx = c.esp + 0x2Cu;  // 0065AE91 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0065AE95 push edx
    c.ecx = c.esi;  // 0065AE96 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0065AE9D);  // 0065AE98 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0065AE9D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x28u);  // 0065AEA0 mov eax, [esp+0x28]
    if (c.eax == c.ecx) {  // 0065AEA6 jnz 0x0065AEC7
        c.eax = c.esp + 0x1Cu;  // 0065AEA8 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0065AEAC push eax
        c.ecx = c.esp + 0x18u;  // 0065AEAD lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0065AEB1 push ecx
        c.ecx = c.esi;  // 0065AEB2 mov ecx, esi
        W32(c.esp + 0x24u, c.ebp);  // 0065AEB4 mov [esp+0x24], ebp
        W32(c.esp + 0x28u, 0x0u);  // 0065AEB8 mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x004608A0, 0x0065AEC5);  // 0065AEC0 call 0x004608A0
        c.eax = R32(c.eax);  // 0065AEC5 mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 0065AEC7 mov esi, [eax+0x0C]
    c.edx = c.esp + 0x44u;  // 0065AECA lea edx, [esp+0x44]
    Push(c, c.ebx);  // 0065AECE push ebx
    Push(c, c.edx);  // 0065AECF push edx
    CallAt(c, R32(0x922AC0u), 0x0065AED6);  // 0065AED0 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0065AED6 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0065AED8 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0065AEDC mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0065AEDF mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0065AEE3 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 0065AEE6 lea ecx, [esp+0x24]
    Push(c, c.ebx);  // 0065AEEA push ebx
    Push(c, c.ecx);  // 0065AEEB push ecx
    W32(c.esp + 0x50u, c.eax);  // 0065AEEC mov [esp+0x50], eax
    CallAt(c, R32(0x922AB8u), 0x0065AEF6);  // 0065AEF0 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0065AEF6 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0065AEF8 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0065AEFC mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0065AEFF mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 0065AF03 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 0065AF06 mov eax, [0x00921F04]
    Push(c, c.esi);  // 0065AF0B push esi
    W32(c.esp + 0x48u, c.edx);  // 0065AF0C mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x95Cu);  // 0065AF10 mov eax, [eax+0x95C]
    c.ecx = c.esp + 0x4Cu;  // 0065AF16 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0065AF1A push ecx
    c.edx = c.esp + 0x44u;  // 0065AF1B lea edx, [esp+0x44]
    Push(c, c.edx);  // 0065AF1F push edx
    Push(c, 0xA47B3577u);  // 0065AF20 push 0xA47B3577
    Push(c, c.eax);  // 0065AF25 push eax
    CallAt(c, R32(0x9224C0u), 0x0065AF2C);  // 0065AF26 call [0x009224C0]
    c.eax = R32(0x921F04u);  // 0065AF2C mov eax, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 0065AF31 add esp, 0x24
    if (c.eax != 0) {  // 0065AF36 jz 0x0065AF3D
        c.eax = c.eax + 0x4u;  // 0065AF38 add eax, 0x04
        goto loc_0065AF3F;  // 0065AF3B jmp 0x0065AF3F
    }
    c.eax = 0u;  // 0065AF3D xor eax, eax
loc_0065AF3F:
    c.esi = R32(c.eax);  // 0065AF3F mov esi, [eax]
    Push(c, 0x10u);  // 0065AF41 push 0x10
    CallAt(c, R32(0x922928u), 0x0065AF49);  // 0065AF43 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065AF49 add esp, 0x04
    if (c.eax != 0) {  // 0065AF4E jz 0x0065AF65
        W32(c.eax, 0x7F4AACu);  // 0065AF50 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x64EB10u);  // 0065AF56 mov dword ptr [eax+0x04], 0x64EB10
        W32(c.eax + 0x8u, c.esi);  // 0065AF5D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0065AF60 mov [eax+0x0C], ebx
        goto loc_0065AF67;  // 0065AF63 jmp 0x0065AF67
    }
    c.eax = 0u;  // 0065AF65 xor eax, eax
loc_0065AF67:
    Push(c, 0x0u);  // 0065AF67 push 0x00
    Push(c, c.eax);  // 0065AF69 push eax
    Push(c, c.esi);  // 0065AF6A push esi
    Push(c, 0x0u);  // 0065AF6B push 0x00
    Push(c, 0x0u);  // 0065AF6D push 0x00
    Push(c, 0x0u);  // 0065AF6F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065AF77);  // 0065AF71 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0065AF77 add esp, 0x18
    Push(c, 0x813278u);  // 0065AF7A push 0x813278
    c.ecx = c.esp + 0x20u;  // 0065AF7F lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0065AF88);  // 0065AF83 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0065AF88 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0065AF8D mov eax, [eax+0x880]
    Push(c, 0x0u);  // 0065AF93 push 0x00
    Push(c, 0xD43E19BDu);  // 0065AF95 push 0xD43E19BD
    c.ecx = c.esp + 0x24u;  // 0065AF9A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0065AF9E push ecx
    Push(c, c.eax);  // 0065AF9F push eax
    W32(c.esp + 0x68u, 0xAu);  // 0065AFA0 mov dword ptr [esp+0x68], 0x0A
    CallAt(c, R32(0x92220Cu), 0x0065AFAE);  // 0065AFA8 call [0x0092220C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0065AFAE or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0065AFB1 add esp, 0x10
    ua = c.eax; ub = c.edi;
    c.ecx = c.esp + 0x1Cu;  // 0065AFB6 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0065AFBA setnz bl
    W32(c.esp + 0x58u, c.edi);  // 0065AFBD mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x0065AFC6);  // 0065AFC1 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065AFC8 jz 0x0065AFED
        c.edx = R32(0x921F04u);  // 0065AFCA mov edx, [0x00921F04]
        c.eax = 0xD43E19BDu;  // 0065AFD0 mov eax, 0xD43E19BD
        Push(c, c.eax);  // 0065AFD5 push eax
        Push(c, c.ecx);  // 0065AFD6 push ecx
        c.ecx = R32(c.edx + 0x880u);  // 0065AFD7 mov ecx, [edx+0x880]
        c.eax = c.esp;  // 0065AFDD mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0065AFDF mov [esp+0x24], esp
        W32(c.eax, c.ecx);  // 0065AFE3 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0065AFEA);  // 0065AFE5 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0065AFEA add esp, 0x08
    }
    Push(c, 0x81325Cu);  // 0065AFED push 0x81325C
    c.ecx = c.esp + 0x20u;  // 0065AFF2 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0065AFFB);  // 0065AFF6 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0065AFFB mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 0065B001 mov eax, [edx+0x95C]
    Push(c, 0x0u);  // 0065B007 push 0x00
    Push(c, 0xD43E19BDu);  // 0065B009 push 0xD43E19BD
    c.ecx = c.esp + 0x24u;  // 0065B00E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0065B012 push ecx
    Push(c, c.eax);  // 0065B013 push eax
    W32(c.esp + 0x68u, 0xBu);  // 0065B014 mov dword ptr [esp+0x68], 0x0B
    CallAt(c, R32(0x92220Cu), 0x0065B022);  // 0065B01C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0065B022 add esp, 0x10
    ua = c.eax; ub = c.edi;
    c.ecx = c.esp + 0x1Cu;  // 0065B027 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0065B02B setnz bl
    W32(c.esp + 0x58u, c.edi);  // 0065B02E mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x0065B037);  // 0065B032 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065B039 jz 0x0065B05E
        c.edx = R32(0x921F04u);  // 0065B03B mov edx, [0x00921F04]
        c.eax = 0xD43E19BDu;  // 0065B041 mov eax, 0xD43E19BD
        Push(c, c.eax);  // 0065B046 push eax
        Push(c, c.ecx);  // 0065B047 push ecx
        c.ecx = R32(c.edx + 0x95Cu);  // 0065B048 mov ecx, [edx+0x95C]
        c.eax = c.esp;  // 0065B04E mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0065B050 mov [esp+0x24], esp
        W32(c.eax, c.ecx);  // 0065B054 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0065B05B);  // 0065B056 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0065B05B add esp, 0x08
    }
    Push(c, 0x813240u);  // 0065B05E push 0x813240
    c.ecx = c.esp + 0x20u;  // 0065B063 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0065B06C);  // 0065B067 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0065B06C mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0065B072 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 0065B078 push 0x00
    Push(c, 0xD43E19BDu);  // 0065B07A push 0xD43E19BD
    c.ecx = c.esp + 0x24u;  // 0065B07F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0065B083 push ecx
    Push(c, c.eax);  // 0065B084 push eax
    W32(c.esp + 0x68u, 0xCu);  // 0065B085 mov dword ptr [esp+0x68], 0x0C
    CallAt(c, R32(0x92220Cu), 0x0065B093);  // 0065B08D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0065B093 add esp, 0x10
    ua = c.eax; ub = c.edi;
    c.ecx = c.esp + 0x1Cu;  // 0065B098 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0065B09C setnz bl
    W32(c.esp + 0x58u, c.edi);  // 0065B09F mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x0065B0A8);  // 0065B0A3 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065B0AA jz 0x0065B0CF
        c.edx = R32(0x921F04u);  // 0065B0AC mov edx, [0x00921F04]
        c.eax = 0xD43E19BDu;  // 0065B0B2 mov eax, 0xD43E19BD
        Push(c, c.eax);  // 0065B0B7 push eax
        Push(c, c.ecx);  // 0065B0B8 push ecx
        c.ecx = R32(c.edx + 0x880u);  // 0065B0B9 mov ecx, [edx+0x880]
        c.eax = c.esp;  // 0065B0BF mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0065B0C1 mov [esp+0x24], esp
        W32(c.eax, c.ecx);  // 0065B0C5 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0065B0CC);  // 0065B0C7 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0065B0CC add esp, 0x08
    }
    Push(c, 0x813224u);  // 0065B0CF push 0x813224
    c.ecx = c.esp + 0x20u;  // 0065B0D4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0065B0DD);  // 0065B0D8 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0065B0DD mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 0065B0E3 mov eax, [edx+0x95C]
    Push(c, 0x0u);  // 0065B0E9 push 0x00
    Push(c, 0xD43E19BDu);  // 0065B0EB push 0xD43E19BD
    c.ecx = c.esp + 0x24u;  // 0065B0F0 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0065B0F4 push ecx
    Push(c, c.eax);  // 0065B0F5 push eax
    W32(c.esp + 0x68u, 0xDu);  // 0065B0F6 mov dword ptr [esp+0x68], 0x0D
    CallAt(c, R32(0x92220Cu), 0x0065B104);  // 0065B0FE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0065B104 add esp, 0x10
    ua = c.eax; ub = c.edi;
    c.ecx = c.esp + 0x1Cu;  // 0065B109 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0065B10D setnz bl
    W32(c.esp + 0x58u, c.edi);  // 0065B110 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x0065B119);  // 0065B114 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065B11B jz 0x0065B140
        c.edx = R32(0x921F04u);  // 0065B11D mov edx, [0x00921F04]
        c.eax = 0xD43E19BDu;  // 0065B123 mov eax, 0xD43E19BD
        Push(c, c.eax);  // 0065B128 push eax
        Push(c, c.ecx);  // 0065B129 push ecx
        c.ecx = R32(c.edx + 0x95Cu);  // 0065B12A mov ecx, [edx+0x95C]
        c.eax = c.esp;  // 0065B130 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0065B132 mov [esp+0x24], esp
        W32(c.eax, c.ecx);  // 0065B136 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0065B13D);  // 0065B138 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0065B13D add esp, 0x08
    }
    Push(c, 0x813208u);  // 0065B140 push 0x813208
    c.ecx = c.esp + 0x20u;  // 0065B145 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0065B14E);  // 0065B149 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0065B14E mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0065B154 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 0065B15A push 0x00
    Push(c, 0xD43E19BDu);  // 0065B15C push 0xD43E19BD
    c.ecx = c.esp + 0x24u;  // 0065B161 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0065B165 push ecx
    Push(c, c.eax);  // 0065B166 push eax
    W32(c.esp + 0x68u, 0xEu);  // 0065B167 mov dword ptr [esp+0x68], 0x0E
    CallAt(c, R32(0x92220Cu), 0x0065B175);  // 0065B16F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0065B175 add esp, 0x10
    ua = c.eax; ub = c.edi;
    c.ecx = c.esp + 0x1Cu;  // 0065B17A lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0065B17E setnz bl
    W32(c.esp + 0x58u, c.edi);  // 0065B181 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x0065B18A);  // 0065B185 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065B18C jz 0x0065B1B1
        c.edx = R32(0x921F04u);  // 0065B18E mov edx, [0x00921F04]
        c.eax = 0xD43E19BDu;  // 0065B194 mov eax, 0xD43E19BD
        Push(c, c.eax);  // 0065B199 push eax
        Push(c, c.ecx);  // 0065B19A push ecx
        c.ecx = R32(c.edx + 0x880u);  // 0065B19B mov ecx, [edx+0x880]
        c.eax = c.esp;  // 0065B1A1 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0065B1A3 mov [esp+0x24], esp
        W32(c.eax, c.ecx);  // 0065B1A7 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0065B1AE);  // 0065B1A9 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0065B1AE add esp, 0x08
    }
    c.eax = R32(0x921F04u);  // 0065B1B1 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0065B1B8 jz 0x0065B1BF
        c.eax = c.eax + 0x4u;  // 0065B1BA add eax, 0x04
        goto loc_0065B1C1;  // 0065B1BD jmp 0x0065B1C1
    }
    c.eax = 0u;  // 0065B1BF xor eax, eax
loc_0065B1C1:
    c.eax = R32(c.eax);  // 0065B1C1 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0065B1C3 push 0xD52CC6B7
    Push(c, c.eax);  // 0065B1C8 push eax
    CallAt(c, R32(0x9221A4u), 0x0065B1CF);  // 0065B1C9 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0065B1CF add esp, 0x08
    Push(c, 0x812E30u);  // 0065B1D2 push 0x812E30
    c.ecx = c.esp + 0x2Cu;  // 0065B1D7 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0065B1E0);  // 0065B1DB call 0x0011EB50
    Push(c, 0x0u);  // 0065B1E0 push 0x00
    Push(c, 0x0u);  // 0065B1E2 push 0x00
    Push(c, 0x0u);  // 0065B1E4 push 0x00
    c.edx = c.esp + 0x34u;  // 0065B1E6 lea edx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 0065B1EA push 0xD786B4C
    Push(c, c.edx);  // 0065B1EF push edx
    W32(c.esp + 0x6Cu, 0xFu);  // 0065B1F0 mov dword ptr [esp+0x6C], 0x0F
    CallAt(c, R32(0x9221C4u), 0x0065B1FE);  // 0065B1F8 call [0x009221C4]
    Push(c, 0xCu);  // 0065B1FE push 0x0C
    c.esi = c.eax;  // 0065B200 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0065B208);  // 0065B202 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0065B208 add esp, 0x18
    if (c.eax != 0) {  // 0065B20D jz 0x0065B221
        W32(c.eax, 0x7F5BA0u);  // 0065B20F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0065B215 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 0065B21C mov [eax+0x08], esi
        goto loc_0065B223;  // 0065B21F jmp 0x0065B223
    }
    c.eax = 0u;  // 0065B221 xor eax, eax
loc_0065B223:
    Push(c, 0x0u);  // 0065B223 push 0x00
    Push(c, c.eax);  // 0065B225 push eax
    Push(c, c.esi);  // 0065B226 push esi
    Push(c, 0x0u);  // 0065B227 push 0x00
    Push(c, 0x0u);  // 0065B229 push 0x00
    Push(c, 0x0u);  // 0065B22B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065B233);  // 0065B22D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0065B233 add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 0065B236 lea ecx, [esp+0x28]
    W32(c.esp + 0x58u, c.edi);  // 0065B23A mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x0065B243);  // 0065B23E call 0x0011D640
    c.ecx = R32(c.esp + 0x50u);  // 0065B243 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 0065B247 pop edi
    c.esi = Pop(c);  // 0065B248 pop esi
    c.ebp = Pop(c);  // 0065B249 pop ebp
    W32(c.fs_base, c.ecx);  // 0065B24A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0065B251 pop ebx
    c.esp = c.esp + 0x4Cu;  // 0065B252 add esp, 0x4C
    return Ret(c);  // 0065B255 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00604870) { decomp::BroLvl_pianlupo_ScrSentient_SetFloat_18_GetNode_targetname(ctx); }
DECOMP_FUNC(00605D20) { decomp::BroLvl_pianlupo_GetNode_SetGoalPosFromNode_targetname(ctx); }
DECOMP_FUNC(00617200) { decomp::BroLvl_pianlupo_ScrIface_Jump9E8_ScriptKeyTable_GetString_PanzerIV_ev8_1(ctx); }
DECOMP_FUNC(0061A7F0) { decomp::BroLvl_pianlupo_SkipToEvent8(ctx); }
DECOMP_FUNC(0061D170) { decomp::BroLvl_pianlupo_Ev3FenceKick_2(ctx); }
DECOMP_FUNC(0061DB20) { decomp::BroLvl_pianlupo_Ev3FenceKick_2_61DB20(ctx); }
DECOMP_FUNC(0061ED10) { decomp::BroLvl_pianlupo_Ev4BridgeRunners(ctx); }
DECOMP_FUNC(006289B0) { decomp::BroLvl_pianlupo_WaitTill_PlayLoopSound_Piano_Stuka_Crash(ctx); }
DECOMP_FUNC(0062B210) { decomp::BroLvl_pianlupo_SpawnPassengers(ctx); }
DECOMP_FUNC(0062E140) { decomp::BroLvl_pianlupo_Event8EndEnemyGoals(ctx); }
DECOMP_FUNC(006370E0) { decomp::BroLvl_pianlupo_EndOn_GetEntArray_ev2_how1(ctx); }
DECOMP_FUNC(00641AF0) { decomp::BroLvl_pianlupo_SkipToEvent6Battle(ctx); }
DECOMP_FUNC(00646350) { decomp::BroLvl_pianlupo_SkipToEvent5(ctx); }
DECOMP_FUNC(00648F50) { decomp::BroLvl_pianlupo_Start_lupo_BinocularArtillery(ctx); }
DECOMP_FUNC(0064A9A0) { decomp::BroLvl_pianlupo_Event8End(ctx); }
DECOMP_FUNC(0064FAE0) { decomp::BroLvl_pianlupo_EndOnString_hc17829fb_IsDefined_PIANLUPO_jeep_ride_over(ctx); }
DECOMP_FUNC(006506F0) { decomp::BroLvl_pianlupo_EndOnString_ScrIface_Jump9E8_jeep_ride_over(ctx); }
DECOMP_FUNC(00653D50) { decomp::BroLvl_pianlupo_SkipToEvent6(ctx); }
DECOMP_FUNC(0065A9E0) { decomp::Bro_pianlupo__event8_radio_room(ctx); }
