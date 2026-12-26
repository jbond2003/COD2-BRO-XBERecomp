// script / ORAN mission section, agent 2 round 41: oran level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_oran_Event3WindowExplode (00472090): calls the script interface's ScrActor_GetFloat_130c, the script interface's ScrActor_SetFloat_130c, the script interface's GScr_GetEntArray ("event3_window_exlode_"), the script interface's GScr_GetEntArray ("barrack_grenade_"), the script interface's ScrEnt_GetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_Wait, the script interface's GScr_GetEntArray ("grenade_damage_"), Scr_WaitTill, the script interface's GScr_GetEntArray ("window_barracks_"), the script interface's GScr_GetEntArray ("window_explode_"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorNormalize, the script interface's GScr_DoDamage, Scr_WaitFrames, the script interface's Ent_PlaySoundWithNotify ("glass_shatter"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrActor_SetFloat_130c; threads of BroScr_TryThrowGrenadeRightHandCall_2; in an SEH frame, its script strings released
void BroLvl_oran_Event3WindowExplode(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00472090 push 0xFFFFFFFF
    Push(c, 0x33FDEBu);  // 00472092 push 0x33FDEB
    c.eax = R32(c.fs_base);  // 00472097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047209D push eax
    W32(c.fs_base, c.esp);  // 0047209E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 004720A5 sub esp, 0x60
    Push(c, c.ebx);  // 004720A8 push ebx
    Push(c, c.ebp);  // 004720A9 push ebp
    Push(c, c.esi);  // 004720AA push esi
    Push(c, c.edi);  // 004720AB push edi
    c.edi = R32(c.esp + 0x80u);  // 004720AC mov edi, [esp+0x80]
    Push(c, c.edi);  // 004720B3 push edi
    CallAt(c, R32(0x922D50u), 0x004720BA);  // 004720B4 call [0x00922D50]
    FstpF(c, c.esp + 0x1Cu);  // 004720BA fstp [esp+0x1C]
    Push(c, 0x0u);  // 004720BE push 0x00
    Push(c, c.edi);  // 004720C0 push edi
    CallAt(c, R32(0x922D54u), 0x004720C7);  // 004720C1 call [0x00922D54]
    c.esi = R32(c.esp + 0x90u);  // 004720C7 mov esi, [esp+0x90]
    Push(c, c.esi);  // 004720CE push esi
    c.eax = c.esp + 0x90u;  // 004720CF lea eax, [esp+0x90]
    Push(c, 0x7F9A14u);  // 004720D6 push 0x7F9A14
    Push(c, c.eax);  // 004720DB push eax
    CallAt(c, 0x0011A7D0, 0x004720E1);  // 004720DC call 0x0011A7D0
    Push(c, 0x0u);  // 004720E1 push 0x00
    Push(c, 0x0u);  // 004720E3 push 0x00
    Push(c, 0x0u);  // 004720E5 push 0x00
    Push(c, 0xD786B4Cu);  // 004720E7 push 0xD786B4C
    Push(c, c.eax);  // 004720EC push eax
    W32(c.esp + 0xA4u, 0x0u);  // 004720ED mov dword ptr [esp+0xA4], 0x00
    CallAt(c, R32(0x9221C4u), 0x004720FE);  // 004720F8 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 004720FE or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x2Cu;  // 00472101 add esp, 0x2C
    c.ecx = c.esp + 0x80u;  // 00472104 lea ecx, [esp+0x80]
    W32(c.esp + 0x14u, c.eax);  // 0047210B mov [esp+0x14], eax
    W32(c.esp + 0x78u, c.ebx);  // 0047210F mov [esp+0x78], ebx
    CallAt(c, 0x0011D640, 0x00472118);  // 00472113 call 0x0011D640
    Push(c, c.esi);  // 00472118 push esi
    c.ecx = c.esp + 0x84u;  // 00472119 lea ecx, [esp+0x84]
    Push(c, 0x7F9A00u);  // 00472120 push 0x7F9A00
    Push(c, c.ecx);  // 00472125 push ecx
    CallAt(c, 0x0011A7D0, 0x0047212B);  // 00472126 call 0x0011A7D0
    Push(c, 0x0u);  // 0047212B push 0x00
    Push(c, 0x0u);  // 0047212D push 0x00
    Push(c, 0x0u);  // 0047212F push 0x00
    Push(c, 0xD786B4Cu);  // 00472131 push 0xD786B4C
    Push(c, c.eax);  // 00472136 push eax
    W32(c.esp + 0x98u, 0x1u);  // 00472137 mov dword ptr [esp+0x98], 0x01
    CallAt(c, R32(0x9221C4u), 0x00472148);  // 00472142 call [0x009221C4]
    Push(c, c.eax);  // 00472148 push eax
    c.edx = c.esp + 0x58u;  // 00472149 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0047214D push edx
    CallAt(c, R32(0x922B20u), 0x00472154);  // 0047214E call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 00472154 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 00472157 mov edx, [eax+0x08]
    c.ebp = R32(c.eax);  // 0047215A mov ebp, [eax]
    Push(c, 0x18u);  // 0047215C push 0x18
    W32(c.esp + 0x58u, c.ecx);  // 0047215E mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 00472162 mov [esp+0x5C], edx
    CallAt(c, R32(0x922928u), 0x0047216C);  // 00472166 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 0047216C add esp, 0x2C
    if (c.eax != 0) {  // 00472171 jz 0x00472198
        c.edx = R32(c.esp + 0x2Cu);  // 00472173 mov edx, [esp+0x2C]
        c.ecx = c.eax + 0xCu;  // 00472177 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 0047217A mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x148C90u);  // 00472180 mov dword ptr [eax+0x04], 0x148C90
        W32(c.eax + 0x8u, c.edi);  // 00472187 mov [eax+0x08], edi
        W32(c.ecx, c.ebp);  // 0047218A mov [ecx], ebp
        W32(c.ecx + 0x4u, c.edx);  // 0047218C mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x30u);  // 0047218F mov edx, [esp+0x30]
        W32(c.ecx + 0x8u, c.edx);  // 00472193 mov [ecx+0x08], edx
        goto loc_0047219A;  // 00472196 jmp 0x0047219A
    }
    c.eax = 0u;  // 00472198 xor eax, eax
loc_0047219A:
    Push(c, 0x0u);  // 0047219A push 0x00
    Push(c, c.eax);  // 0047219C push eax
    Push(c, c.edi);  // 0047219D push edi
    Push(c, 0x0u);  // 0047219E push 0x00
    Push(c, 0x0u);  // 004721A0 push 0x00
    Push(c, 0x0u);  // 004721A2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004721AA);  // 004721A4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004721AA add esp, 0x18
    c.ecx = c.esp + 0x80u;  // 004721AD lea ecx, [esp+0x80]
    W32(c.esp + 0x78u, c.ebx);  // 004721B4 mov [esp+0x78], ebx
    CallAt(c, 0x0011D640, 0x004721BD);  // 004721B8 call 0x0011D640
    c.eax = 0x3D8CF578u;  // 004721BD mov eax, 0x3D8CF578
    Push(c, c.eax);  // 004721C2 push eax
    Push(c, c.ecx);  // 004721C3 push ecx
    c.eax = c.esp;  // 004721C4 mov eax, esp
    W32(c.esp + 0x88u, c.esp);  // 004721C6 mov [esp+0x88], esp
    W32(c.eax, c.edi);  // 004721CD mov [eax], edi
    CallAt(c, 0x0011E570, 0x004721D4);  // 004721CF call 0x0011E570
    Push(c, 0x3F000000u);  // 004721D4 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004721DE);  // 004721D9 call 0x0011E4F0
    Push(c, c.esi);  // 004721DE push esi
    c.eax = c.esp + 0x90u;  // 004721DF lea eax, [esp+0x90]
    Push(c, 0x7F99F0u);  // 004721E6 push 0x7F99F0
    Push(c, c.eax);  // 004721EB push eax
    CallAt(c, 0x0011A7D0, 0x004721F1);  // 004721EC call 0x0011A7D0
    c.esp = c.esp + 0x18u;  // 004721F1 add esp, 0x18
    c.ecx = 0xE2A210CFu;  // 004721F4 mov ecx, 0xE2A210CF
    Push(c, c.ecx);  // 004721F9 push ecx
    Push(c, c.ecx);  // 004721FA push ecx
    W32(c.esp + 0x18u, c.esp);  // 004721FB mov [esp+0x18], esp
    c.ebp = c.esp;  // 004721FF mov ebp, esp
    Push(c, 0x0u);  // 00472201 push 0x00
    Push(c, 0x0u);  // 00472203 push 0x00
    Push(c, 0x0u);  // 00472205 push 0x00
    Push(c, 0xD786B4Cu);  // 00472207 push 0xD786B4C
    Push(c, c.eax);  // 0047220C push eax
    W32(c.esp + 0x94u, 0x2u);  // 0047220D mov dword ptr [esp+0x94], 0x02
    CallAt(c, R32(0x9221C4u), 0x0047221E);  // 00472218 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0047221E add esp, 0x14
    W32(c.ebp, c.eax);  // 00472221 mov [ebp], eax
    CallAt(c, 0x0011E570, 0x00472229);  // 00472224 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00472229 add esp, 0x08
    c.ecx = c.esp + 0x80u;  // 0047222C lea ecx, [esp+0x80]
    W32(c.esp + 0x78u, c.ebx);  // 00472233 mov [esp+0x78], ebx
    CallAt(c, 0x0011D640, 0x0047223C);  // 00472237 call 0x0011D640
    Push(c, c.esi);  // 0047223C push esi
    c.ecx = c.esp + 0x84u;  // 0047223D lea ecx, [esp+0x84]
    Push(c, 0x7F99DCu);  // 00472244 push 0x7F99DC
    Push(c, c.ecx);  // 00472249 push ecx
    CallAt(c, 0x0011A7D0, 0x0047224F);  // 0047224A call 0x0011A7D0
    Push(c, 0x0u);  // 0047224F push 0x00
    Push(c, 0x0u);  // 00472251 push 0x00
    Push(c, 0x0u);  // 00472253 push 0x00
    Push(c, 0xD786B4Cu);  // 00472255 push 0xD786B4C
    Push(c, c.eax);  // 0047225A push eax
    W32(c.esp + 0x98u, 0x3u);  // 0047225B mov dword ptr [esp+0x98], 0x03
    CallAt(c, R32(0x9221C4u), 0x0047226C);  // 00472266 call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 0047226C add esp, 0x20
    c.ecx = c.esp + 0x80u;  // 0047226F lea ecx, [esp+0x80]
    c.ebp = c.eax;  // 00472276 mov ebp, eax
    W32(c.esp + 0x78u, c.ebx);  // 00472278 mov [esp+0x78], ebx
    CallAt(c, 0x0011D640, 0x00472281);  // 0047227C call 0x0011D640
    Push(c, c.ebp);  // 00472281 push ebp
    CallAt(c, R32(0x922214u), 0x00472288);  // 00472282 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00472288 add esp, 0x04
    if (c.eax != 0) {  // 0047228D jz 0x00472454
        Push(c, c.esi);  // 00472293 push esi
        c.edx = c.esp + 0x84u;  // 00472294 lea edx, [esp+0x84]
        Push(c, 0x7F99CCu);  // 0047229B push 0x7F99CC
        Push(c, c.edx);  // 004722A0 push edx
        CallAt(c, 0x0011A7D0, 0x004722A6);  // 004722A1 call 0x0011A7D0
        Push(c, 0x0u);  // 004722A6 push 0x00
        Push(c, 0x0u);  // 004722A8 push 0x00
        Push(c, 0x0u);  // 004722AA push 0x00
        Push(c, 0xD786B4Cu);  // 004722AC push 0xD786B4C
        Push(c, c.eax);  // 004722B1 push eax
        W32(c.esp + 0x98u, 0x4u);  // 004722B2 mov dword ptr [esp+0x98], 0x04
        CallAt(c, R32(0x9221C4u), 0x004722C3);  // 004722BD call [0x009221C4]
        c.esi = c.eax;  // 004722C3 mov esi, eax
        c.esp = c.esp + 0x20u;  // 004722C5 add esp, 0x20
        c.ecx = c.esp + 0x80u;  // 004722C8 lea ecx, [esp+0x80]
        W32(c.esp + 0x10u, c.esi);  // 004722CF mov [esp+0x10], esi
        W32(c.esp + 0x78u, c.ebx);  // 004722D3 mov [esp+0x78], ebx
        CallAt(c, 0x0011D640, 0x004722DC);  // 004722D7 call 0x0011D640
        c.eax = c.esp + 0x80u;  // 004722DC lea eax, [esp+0x80]
        Push(c, c.eax);  // 004722E3 push eax
        c.ecx = c.esp + 0x14u;  // 004722E4 lea ecx, [esp+0x14]
        CallAt(c, 0x00119E50, 0x004722ED);  // 004722E8 call 0x00119E50
        Push(c, 0x0u);  // 004722ED push 0x00
        Push(c, 0x0u);  // 004722EF push 0x00
        Push(c, 0x0u);  // 004722F1 push 0x00
        Push(c, 0xD786B4Cu);  // 004722F3 push 0xD786B4C
        Push(c, c.eax);  // 004722F8 push eax
        W32(c.esp + 0x8Cu, 0x5u);  // 004722F9 mov dword ptr [esp+0x8C], 0x05
        CallAt(c, R32(0x9221C4u), 0x0047230A);  // 00472304 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0047230A add esp, 0x14
        c.ecx = c.esp + 0x80u;  // 0047230D lea ecx, [esp+0x80]
        W32(c.esp + 0x10u, c.eax);  // 00472314 mov [esp+0x10], eax
        W32(c.esp + 0x78u, c.ebx);  // 00472318 mov [esp+0x78], ebx
        CallAt(c, 0x0011D640, 0x00472321);  // 0047231C call 0x0011D640
        c.ecx = c.esp + 0x4Cu;  // 00472321 lea ecx, [esp+0x4C]
        Push(c, c.esi);  // 00472325 push esi
        Push(c, c.ecx);  // 00472326 push ecx
        CallAt(c, R32(0x922B20u), 0x0047232D);  // 00472327 call [0x00922B20]
        c.edx = R32(c.eax);  // 0047232D mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 0047232F mov ecx, [eax+0x04]
        W32(c.esp + 0x30u, c.edx);  // 00472332 mov [esp+0x30], edx
        c.edx = R32(c.eax + 0x8u);  // 00472336 mov edx, [eax+0x08]
        c.eax = R32(c.esp + 0x18u);  // 00472339 mov eax, [esp+0x18]
        W32(c.esp + 0x34u, c.ecx);  // 0047233D mov [esp+0x34], ecx
        Push(c, c.eax);  // 00472341 push eax
        c.ecx = c.esp + 0x64u;  // 00472342 lea ecx, [esp+0x64]
        Push(c, c.ecx);  // 00472346 push ecx
        W32(c.esp + 0x40u, c.edx);  // 00472347 mov [esp+0x40], edx
        CallAt(c, R32(0x922B20u), 0x00472351);  // 0047234B call [0x00922B20]
        c.edx = R32(c.eax);  // 00472351 mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 00472353 mov ecx, [eax+0x04]
        W32(c.esp + 0x2Cu, c.edx);  // 00472356 mov [esp+0x2C], edx
        c.edx = R32(c.eax + 0x8u);  // 0047235A mov edx, [eax+0x08]
        LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 0047235D movss xmm2, dword ptr [esp+0x2C]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x38u);  // 00472363 subss xmm2, [esp+0x38]
        W32(c.esp + 0x30u, c.ecx);  // 00472369 mov [esp+0x30], ecx
        LoadSS(c, 1, R32(c.esp + 0x30u));  // 0047236D movss xmm1, dword ptr [esp+0x30]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x3Cu);  // 00472373 subss xmm1, [esp+0x3C]
        W32(c.esp + 0x34u, c.edx);  // 00472379 mov [esp+0x34], edx
        LoadSS(c, 0, R32(c.esp + 0x34u));  // 0047237D movss xmm0, dword ptr [esp+0x34]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 00472383 subss xmm0, [esp+0x40]
        c.eax = c.esp + 0x44u;  // 00472389 lea eax, [esp+0x44]
        Push(c, c.eax);  // 0047238D push eax
        c.ecx = c.esp + 0x30u;  // 0047238E lea ecx, [esp+0x30]
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00472392 movss [esp+0x50], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 00472398 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.ecx);  // 004723A0 push ecx
        W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 004723A1 movss [esp+0x4C], xmm2
        W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 004723A7 movss [esp+0x50], xmm1
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004723AD movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004723B3 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004723B9 movss [esp+0x3C], xmm0
        CallAt(c, R32(0x922280u), 0x004723C5);  // 004723BF call [0x00922280]
        c.xmm[0] = X86Xmm{};  // 004723C5 xorps xmm0, xmm0
        c.edx = c.esp + 0x4Cu;  // 004723C8 lea edx, [esp+0x4C]
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004723CC movss [esp+0x4C], xmm0
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004723D2 movss [esp+0x50], xmm0
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004723D8 movss [esp+0x54], xmm0
        Push(c, c.edx);  // 004723DE push edx
        Push(c, 0x447A0000u);  // 004723DF push 0x447A0000
        Push(c, c.ebp);  // 004723E4 push ebp
        CallAt(c, R32(0x922558u), 0x004723EB);  // 004723E5 call [0x00922558]
        Push(c, 0x0u);  // 004723EB push 0x00
        CallAt(c, 0x0011E540, 0x004723F2);  // 004723ED call 0x0011E540
        c.esp = c.esp + 0x28u;  // 004723F2 add esp, 0x28
        Push(c, 0x7F99BCu);  // 004723F5 push 0x7F99BC
        c.ecx = c.esp + 0x84u;  // 004723FA lea ecx, [esp+0x84]
        CallAt(c, 0x0011EB50, 0x00472406);  // 00472401 call 0x0011EB50
        c.eax = R32(c.esp + 0x1Cu);  // 00472406 mov eax, [esp+0x1C]
        c.ecx = R32(c.esp + 0x20u);  // 0047240A mov ecx, [esp+0x20]
        c.edx = R32(c.esp + 0x24u);  // 0047240E mov edx, [esp+0x24]
        Push(c, 0x0u);  // 00472412 push 0x00
        W32(c.esp + 0x38u, c.eax);  // 00472414 mov [esp+0x38], eax
        Push(c, 0x0u);  // 00472418 push 0x00
        c.eax = c.esp + 0x3Cu;  // 0047241A lea eax, [esp+0x3C]
        W32(c.esp + 0x40u, c.ecx);  // 0047241E mov [esp+0x40], ecx
        Push(c, c.eax);  // 00472422 push eax
        c.ecx = c.esp + 0x8Cu;  // 00472423 lea ecx, [esp+0x8C]
        Push(c, c.ecx);  // 0047242A push ecx
        Push(c, c.esi);  // 0047242B push esi
        W32(c.esp + 0x8Cu, 0x6u);  // 0047242C mov dword ptr [esp+0x8C], 0x06
        W32(c.esp + 0x50u, c.edx);  // 00472437 mov [esp+0x50], edx
        CallAt(c, R32(0x9221E0u), 0x00472441);  // 0047243B call [0x009221E0]
        c.esp = c.esp + 0x14u;  // 00472441 add esp, 0x14
        c.ecx = c.esp + 0x80u;  // 00472444 lea ecx, [esp+0x80]
        W32(c.esp + 0x78u, c.ebx);  // 0047244B mov [esp+0x78], ebx
        CallAt(c, 0x0011D640, 0x00472454);  // 0047244F call 0x0011D640
    }
    c.edx = R32(c.esp + 0x14u);  // 00472454 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00472458 push edx
    c.eax = c.esp + 0x68u;  // 00472459 lea eax, [esp+0x68]
    Push(c, c.eax);  // 0047245D push eax
    CallAt(c, R32(0x922B20u), 0x00472464);  // 0047245E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00472464 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 00472466 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047246A mov edx, [eax+0x04]
    Push(c, 0x44480000u);  // 0047246D push 0x44480000
    c.ecx = c.esp + 0x4Cu;  // 00472472 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00472476 push ecx
    W32(c.esp + 0x54u, c.edx);  // 00472477 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 0047247B mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 0047247E push 0x40400000
    Push(c, 0x3E4CCCCDu);  // 00472483 push 0x3E4CCCCD
    W32(c.esp + 0x60u, c.eax);  // 00472488 mov [esp+0x60], eax
    CallAt(c, R32(0x922444u), 0x00472492);  // 0047248C call [0x00922444]
    c.edx = R32(c.esp + 0x30u);  // 00472492 mov edx, [esp+0x30]
    Push(c, c.edx);  // 00472496 push edx
    Push(c, c.edi);  // 00472497 push edi
    CallAt(c, R32(0x922D54u), 0x0047249E);  // 00472498 call [0x00922D54]
    c.ecx = R32(c.esp + 0x90u);  // 0047249E mov ecx, [esp+0x90]
    c.esp = c.esp + 0x20u;  // 004724A5 add esp, 0x20
    c.edi = Pop(c);  // 004724A8 pop edi
    c.esi = Pop(c);  // 004724A9 pop esi
    c.ebp = Pop(c);  // 004724AA pop ebp
    W32(c.fs_base, c.ecx);  // 004724AB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004724B2 pop ebx
    c.esp = c.esp + 0x6Cu;  // 004724B3 add esp, 0x6C
    return Ret(c);  // 004724B6 ret
}

// BroLvl_oran_DynArray_Resize_ScrSentient_SetFloat_18_targetname (00477DB0): calls DynArray_Resize (3 times), the script interface's ScrSentient_SetFloat_18, the script interface's GScr_GetNode ("targetname", "node_event3_grenade_"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's Scr_QueueNotify, Scr_WaitTill, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, Scr_Wait, BroLvl_oran_Call_474FA0, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x40800000, 0x40400000, 0x385EA131, 0x41800000, 0x40200000, 0x3F800000, 0x8FFAD6E7); sets to 1 the byte +0x3C of an object it holds (the level object for a notify); threads of BroLvl_oran_Event3WindowExplode; in an SEH frame, its script strings released
void BroLvl_oran_DynArray_Resize_ScrSentient_SetFloat_18_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00477DB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00477DB6 push 0xFFFFFFFF
    Push(c, 0x3403D0u);  // 00477DB8 push 0x3403D0
    Push(c, c.eax);  // 00477DBD push eax
    W32(c.fs_base, c.esp);  // 00477DBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00477DC5 sub esp, 0x0C
    Push(c, c.ebp);  // 00477DC8 push ebp
    Push(c, c.esi);  // 00477DC9 push esi
    c.esi = R32(0x921D04u);  // 00477DCA mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8E0u);  // 00477DD0 mov eax, [esi+0x8E0]
    c.esi = c.esi + 0x8D8u;  // 00477DD6 add esi, 0x8D8
    ua = c.eax;
    Push(c, c.edi);  // 00477DDE push edi
    if (int32_t(ua) == 0) {  // 00477DDF jnbe 0x00477DEC
        Push(c, 0x4u);  // 00477DE1 push 0x04
        Push(c, 0x1u);  // 00477DE3 push 0x01
        c.ecx = c.esi;  // 00477DE5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00477DEC);  // 00477DE7 call 0x00015A90
    }
    c.eax = R32(0x921D04u);  // 00477DEC mov eax, [0x00921D04]
    c.esi = R32(c.esi);  // 00477DF1 mov esi, [esi]
    c.ecx = R32(c.eax + 0x85Cu);  // 00477DF3 mov ecx, [eax+0x85C]
    W32(c.esi, c.ecx);  // 00477DF9 mov [esi], ecx
    c.esi = R32(0x921D04u);  // 00477DFB mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8E0u);  // 00477E01 mov eax, [esi+0x8E0]
    c.esi = c.esi + 0x8D8u;  // 00477E07 add esi, 0x8D8
    if (c.eax <= 0x1u) {  // 00477E10 jnbe 0x00477E1D
        Push(c, 0x5u);  // 00477E12 push 0x05
        Push(c, 0x2u);  // 00477E14 push 0x02
        c.ecx = c.esi;  // 00477E16 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00477E1D);  // 00477E18 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00477E1D mov eax, [esi]
    c.edx = R32(0x921D04u);  // 00477E1F mov edx, [0x00921D04]
    c.ecx = R32(c.edx + 0x948u);  // 00477E25 mov ecx, [edx+0x948]
    c.eax = c.eax + 0x4u;  // 00477E2B add eax, 0x04
    W32(c.eax, c.ecx);  // 00477E2E mov [eax], ecx
    c.esi = 0u;  // 00477E30 xor esi, esi
loc_00477E32:
    c.edi = R32(0x921D04u);  // 00477E32 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8E0u);  // 00477E38 mov eax, [edi+0x8E0]
    c.edi = c.edi + 0x8D8u;  // 00477E3E add edi, 0x8D8
    if (c.esi >= c.eax) {  // 00477E46 jb 0x00477E57
        c.edx = c.esi + 0x4u;  // 00477E48 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00477E4B push edx
        c.eax = c.esi + 0x1u;  // 00477E4C lea eax, [esi+0x01]
        Push(c, c.eax);  // 00477E4F push eax
        c.ecx = c.edi;  // 00477E50 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00477E57);  // 00477E52 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00477E57 mov eax, [edi]
    c.ebp = c.esi * 4;  // 00477E59 lea ebp, [esi*4]
    c.ecx = R32(c.eax + c.ebp * 1);  // 00477E60 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00477E63 add eax, ebp
    Push(c, 0x40800000u);  // 00477E65 push 0x40800000
    Push(c, c.ecx);  // 00477E6A push ecx
    CallAt(c, R32(0x922DF4u), 0x00477E71);  // 00477E6B call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 00477E71 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00477E74 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00477E79 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00477E82);  // 00477E7D call 0x0011EB50
    Push(c, c.esi);  // 00477E82 push esi
    c.edx = c.esp + 0x18u;  // 00477E83 lea edx, [esp+0x18]
    Push(c, 0x7F9E04u);  // 00477E87 push 0x7F9E04
    c.edi = 0u;  // 00477E8C xor edi, edi
    Push(c, c.edx);  // 00477E8E push edx
    W32(c.esp + 0x2Cu, c.edi);  // 00477E8F mov [esp+0x2C], edi
    CallAt(c, 0x0011A7D0, 0x00477E98);  // 00477E93 call 0x0011A7D0
    Push(c, c.edi);  // 00477E98 push edi
    Push(c, c.edi);  // 00477E99 push edi
    c.ecx = c.esp + 0x24u;  // 00477E9A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00477E9E push ecx
    Push(c, c.eax);  // 00477E9F push eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00477EA0 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221CCu), 0x00477EAB);  // 00477EA5 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 00477EAB add esp, 0x1C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 00477EB1 mov [esp+0x0C], eax
    if (ua == ub) {  // 00477EB5 jnz 0x00477EBB
        W32(c.esp + 0xCu, c.edi);  // 00477EB7 mov [esp+0x0C], edi
    }
    c.edi = R32(0x921D04u);  // 00477EBB mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8E0u);  // 00477EC1 mov eax, [edi+0x8E0]
    c.edi = c.edi + 0x8D8u;  // 00477EC7 add edi, 0x8D8
    if (c.esi >= c.eax) {  // 00477ECF jb 0x00477EE0
        c.edx = c.esi + 0x4u;  // 00477ED1 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00477ED4 push edx
        c.eax = c.esi + 0x1u;  // 00477ED5 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00477ED8 push eax
        c.ecx = c.edi;  // 00477ED9 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00477EE0);  // 00477EDB call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00477EE0 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 00477EE2 add eax, ebp
    c.eax = R32(c.eax);  // 00477EE4 mov eax, [eax]
    c.ecx = c.esp + 0xCu;  // 00477EE6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00477EEA push ecx
    Push(c, c.eax);  // 00477EEB push eax
    CallAt(c, R32(0x922688u), 0x00477EF2);  // 00477EEC call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00477EF2 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00477EF5 lea ecx, [esp+0x14]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00477EF9 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00477F03);  // 00477EFE call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00477F03 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00477F07 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00477F14);  // 00477F0F call 0x0011D640
    Push(c, 0x40400000u);  // 00477F14 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00477F1E);  // 00477F19 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00477F1E add esp, 0x04
    c.esi = c.esi + 1u;  // 00477F21 inc esi
    c.eax = 0u;  // 00477F22 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x2u)) ? 1u : 0u);  // 00477F27 setl al
    if (c.eax != 0) goto loc_00477E32;  // 00477F2C jnz 0x00477E32
    c.eax = R32(0x921D04u);  // 00477F32 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00477F39 jz 0x00477F40
        c.eax = c.eax + 0x4u;  // 00477F3B add eax, 0x04
        goto loc_00477F42;  // 00477F3E jmp 0x00477F42
    }
    c.eax = 0u;  // 00477F40 xor eax, eax
loc_00477F42:
    c.eax = R32(c.eax);  // 00477F42 mov eax, [eax]
    Push(c, 0x385EA131u);  // 00477F44 push 0x385EA131
    Push(c, c.eax);  // 00477F49 push eax
    CallAt(c, R32(0x9221A4u), 0x00477F50);  // 00477F4A call [0x009221A4]
    c.eax = R32(0x921D04u);  // 00477F50 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00477F55 add esp, 0x08
    if (c.eax != 0) {  // 00477F5A jz 0x00477F61
        c.ecx = c.eax + 0x4u;  // 00477F5C lea ecx, [eax+0x04]
        goto loc_00477F63;  // 00477F5F jmp 0x00477F63
    }
    c.ecx = 0u;  // 00477F61 xor ecx, ecx
loc_00477F63:
    c.edx = R32(c.ecx);  // 00477F63 mov edx, [ecx]
    c.eax = 0x3A9320F0u;  // 00477F65 mov eax, 0x3A9320F0
    Push(c, c.eax);  // 00477F6A push eax
    Push(c, c.ecx);  // 00477F6B push ecx
    c.eax = c.esp;  // 00477F6C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00477F6E mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00477F72 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00477F79);  // 00477F74 call 0x0011E570
    c.esi = R32(0x921D04u);  // 00477F79 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8E0u);  // 00477F7F mov eax, [esi+0x8E0]
    c.esi = c.esi + 0x8D8u;  // 00477F85 add esi, 0x8D8
    c.esp = c.esp + 0x8u;  // 00477F8B add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 00477F90 jnbe 0x00477F9D
        Push(c, 0x4u);  // 00477F92 push 0x04
        Push(c, 0x1u);  // 00477F94 push 0x01
        c.ecx = c.esi;  // 00477F96 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00477F9D);  // 00477F98 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00477F9D mov esi, [esi]
    c.eax = R32(c.esi);  // 00477F9F mov eax, [esi]
    Push(c, 0x41800000u);  // 00477FA1 push 0x41800000
    Push(c, c.eax);  // 00477FA6 push eax
    CallAt(c, R32(0x922DF4u), 0x00477FAD);  // 00477FA7 call [0x00922DF4]
    c.esi = R32(0x921D04u);  // 00477FAD mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8E0u);  // 00477FB3 mov eax, [esi+0x8E0]
    c.esi = c.esi + 0x8D8u;  // 00477FB9 add esi, 0x8D8
    c.esp = c.esp + 0x8u;  // 00477FBF add esp, 0x08
    if (c.eax <= 0x1u) {  // 00477FC5 jnbe 0x00477FD2
        Push(c, 0x5u);  // 00477FC7 push 0x05
        Push(c, 0x2u);  // 00477FC9 push 0x02
        c.ecx = c.esi;  // 00477FCB mov ecx, esi
        CallAt(c, 0x00015A90, 0x00477FD2);  // 00477FCD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00477FD2 mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 00477FD4 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00477FD7 add eax, 0x04
    Push(c, 0x41800000u);  // 00477FDA push 0x41800000
    Push(c, c.ecx);  // 00477FDF push ecx
    CallAt(c, R32(0x922DF4u), 0x00477FE6);  // 00477FE0 call [0x00922DF4]
    Push(c, 0x40200000u);  // 00477FE6 push 0x40200000
    CallAt(c, 0x0011E4F0, 0x00477FF0);  // 00477FEB call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00477FF0 add esp, 0x08
    c.ecx = c.esp;  // 00477FF3 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00477FF5 mov [esp+0x18], esp
    Push(c, 0x7F9DECu);  // 00477FF9 push 0x7F9DEC
    CallAt(c, 0x0011EB50, 0x00478003);  // 00477FFE call 0x0011EB50
    c.edx = R32(0x921D04u);  // 00478003 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 00478009 push ecx
    c.ecx = R32(c.edx + 0x948u);  // 0047800A mov ecx, [edx+0x948]
    c.eax = c.esp;  // 00478010 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00478012 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00478016 mov [eax], ecx
    CallAt(c, 0x00474FA0, 0x0047801D);  // 00478018 call 0x00474FA0
    c.esi = R32(0x921D04u);  // 0047801D mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8E0u);  // 00478023 mov eax, [esi+0x8E0]
    c.esi = c.esi + 0x8D8u;  // 00478029 add esi, 0x8D8
    c.esp = c.esp + 0x8u;  // 0047802F add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 00478034 jnbe 0x00478041
        Push(c, 0x4u);  // 00478036 push 0x04
        Push(c, 0x1u);  // 00478038 push 0x01
        c.ecx = c.esi;  // 0047803A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00478041);  // 0047803C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00478041 mov esi, [esi]
    c.esi = R32(c.esi);  // 00478043 mov esi, [esi]
    Push(c, 0x10u);  // 00478045 push 0x10
    CallAt(c, R32(0x922928u), 0x0047804D);  // 00478047 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0047804D add esp, 0x04
    ua = c.eax;
    c.edi = 0x472090u;  // 00478052 mov edi, 0x472090
    if (ua != 0) {  // 00478057 jz 0x0047806E
        W32(c.eax, 0x7F4A1Cu);  // 00478059 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0047805F mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00478062 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x0u);  // 00478065 mov dword ptr [eax+0x0C], 0x00
        goto loc_00478070;  // 0047806C jmp 0x00478070
    }
    c.eax = 0u;  // 0047806E xor eax, eax
loc_00478070:
    Push(c, 0x0u);  // 00478070 push 0x00
    Push(c, c.eax);  // 00478072 push eax
    Push(c, c.esi);  // 00478073 push esi
    Push(c, 0x0u);  // 00478074 push 0x00
    Push(c, 0x0u);  // 00478076 push 0x00
    Push(c, 0x0u);  // 00478078 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00478080);  // 0047807A call [0x0092216C]
    Push(c, 0x3F800000u);  // 00478080 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0047808A);  // 00478085 call 0x0011E4F0
    c.esi = R32(0x921D04u);  // 0047808A mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8E0u);  // 00478090 mov eax, [esi+0x8E0]
    c.esi = c.esi + 0x8D8u;  // 00478096 add esi, 0x8D8
    c.esp = c.esp + 0x1Cu;  // 0047809C add esp, 0x1C
    if (c.eax <= 0x1u) {  // 004780A2 jnbe 0x004780AF
        Push(c, 0x5u);  // 004780A4 push 0x05
        Push(c, 0x2u);  // 004780A6 push 0x02
        c.ecx = c.esi;  // 004780A8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004780AF);  // 004780AA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004780AF mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 004780B1 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004780B4 add eax, 0x04
    Push(c, 0x10u);  // 004780B7 push 0x10
    CallAt(c, R32(0x922928u), 0x004780BF);  // 004780B9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004780BF add esp, 0x04
    if (c.eax != 0) {  // 004780C4 jz 0x004780DB
        W32(c.eax, 0x7F4A1Cu);  // 004780C6 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 004780CC mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004780CF mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 004780D2 mov dword ptr [eax+0x0C], 0x01
        goto loc_004780DD;  // 004780D9 jmp 0x004780DD
    }
    c.eax = 0u;  // 004780DB xor eax, eax
loc_004780DD:
    Push(c, 0x0u);  // 004780DD push 0x00
    Push(c, c.eax);  // 004780DF push eax
    Push(c, c.esi);  // 004780E0 push esi
    Push(c, 0x0u);  // 004780E1 push 0x00
    Push(c, 0x0u);  // 004780E3 push 0x00
    Push(c, 0x0u);  // 004780E5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004780ED);  // 004780E7 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004780ED mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004780F2 add esp, 0x18
    if (c.eax != 0) {  // 004780F7 jz 0x004780FE
        c.eax = c.eax + 0x4u;  // 004780F9 add eax, 0x04
        goto loc_00478100;  // 004780FC jmp 0x00478100
    }
    c.eax = 0u;  // 004780FE xor eax, eax
loc_00478100:
    c.edx = R32(c.eax);  // 00478100 mov edx, [eax]
    Push(c, 0x8FFAD6E7u);  // 00478102 push 0x8FFAD6E7
    Push(c, c.edx);  // 00478107 push edx
    CallAt(c, R32(0x9221A4u), 0x0047810E);  // 00478108 call [0x009221A4]
    c.ecx = R32(c.esp + 0x20u);  // 0047810E mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00478112 add esp, 0x08
    c.edi = Pop(c);  // 00478115 pop edi
    c.esi = Pop(c);  // 00478116 pop esi
    W32(c.fs_base, c.ecx);  // 00478117 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0047811E pop ebp
    c.esp = c.esp + 0x18u;  // 0047811F add esp, 0x18
    return Ret(c);  // 00478122 ret
}

// BroLvl_oran_Event4GarageRun (00478FC0): calls Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event4_garage_run_2_4"), the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event4_garage_run_2_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event4_garage_run_2_2"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, BroLvl_oran_Call_474FA0 ("ORA_E04L12_HAW_ComeOnCome"), Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event4_garage_run_2_5"), the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event4_garage_run_2_1"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_GetNode ("targetname", "node_event4_garage_run_2_3"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, BroLvl_oran_Call_474FA0 ("ORA_E04L16_HAW_KeepMoving"); sets to 1 the byte +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_Event4GarageRun(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00478FC0 push 0xFFFFFFFF
    Push(c, 0x340524u);  // 00478FC2 push 0x340524
    c.eax = R32(c.fs_base);  // 00478FC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00478FCD push eax
    W32(c.fs_base, c.esp);  // 00478FCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00478FD5 sub esp, 0x18
    Push(c, c.ebp);  // 00478FD8 push ebp
    Push(c, c.esi);  // 00478FD9 push esi
    Push(c, c.edi);  // 00478FDA push edi
    Push(c, 0x40400000u);  // 00478FDB push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00478FE5);  // 00478FE0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00478FE5 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00478FE8 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00478FED lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00478FF6);  // 00478FF1 call 0x0011EB50
    c.ebp = 0u;  // 00478FF6 xor ebp, ebp
    Push(c, 0x7FA12Cu);  // 00478FF8 push 0x7FA12C
    c.ecx = c.esp + 0x14u;  // 00478FFD lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebp);  // 00479001 mov [esp+0x30], ebp
    CallAt(c, 0x0011EB50, 0x0047900A);  // 00479005 call 0x0011EB50
    Push(c, c.ebp);  // 0047900A push ebp
    Push(c, c.ebp);  // 0047900B push ebp
    c.eax = c.esp + 0x1Cu;  // 0047900C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00479010 push eax
    c.ecx = c.esp + 0x1Cu;  // 00479011 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00479015 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00479016 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221CCu), 0x00479021);  // 0047901B call [0x009221CC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00479021 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00479024 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0xCu, c.eax);  // 00479029 mov [esp+0x0C], eax
    if (ua == ub) {  // 0047902D jnz 0x00479033
        W32(c.esp + 0xCu, c.ebp);  // 0047902F mov [esp+0x0C], ebp
    }
    c.edx = R32(0x921D04u);  // 00479033 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x85Cu);  // 00479039 mov eax, [edx+0x85C]
    c.ecx = c.esp + 0xCu;  // 0047903F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00479043 push ecx
    Push(c, c.eax);  // 00479044 push eax
    CallAt(c, R32(0x922688u), 0x0047904B);  // 00479045 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0047904B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0047904E lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00479052 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0047905C);  // 00479057 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0047905C lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.edi);  // 00479060 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00479069);  // 00479064 call 0x0011D640
    Push(c, 0x3F800000u);  // 00479069 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00479073);  // 0047906E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00479073 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00479076 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0047907B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00479084);  // 0047907F call 0x0011EB50
    Push(c, 0x7FA110u);  // 00479084 push 0x7FA110
    c.ecx = c.esp + 0x14u;  // 00479089 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0x2u);  // 0047908D mov dword ptr [esp+0x30], 0x02
    CallAt(c, 0x0011EB50, 0x0047909A);  // 00479095 call 0x0011EB50
    Push(c, c.ebp);  // 0047909A push ebp
    Push(c, c.ebp);  // 0047909B push ebp
    c.edx = c.esp + 0x14u;  // 0047909C lea edx, [esp+0x14]
    Push(c, c.edx);  // 004790A0 push edx
    c.eax = c.esp + 0x1Cu;  // 004790A1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004790A5 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 004790A6 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221CCu), 0x004790B1);  // 004790AB call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004790B1 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 004790B6 mov [esp+0x14], eax
    if (ua == ub) {  // 004790BA jnz 0x004790C0
        W32(c.esp + 0x14u, c.ebp);  // 004790BC mov [esp+0x14], ebp
    }
    c.esi = R32(0x921D04u);  // 004790C0 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004790C6 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004790CC add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004790D4 jnbe 0x004790E1
        Push(c, 0x4u);  // 004790D6 push 0x04
        Push(c, 0x1u);  // 004790D8 push 0x01
        c.ecx = c.esi;  // 004790DA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004790E1);  // 004790DC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004790E1 mov esi, [esi]
    c.eax = R32(c.esi);  // 004790E3 mov eax, [esi]
    c.ecx = c.esp + 0x14u;  // 004790E5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004790E9 push ecx
    Push(c, c.eax);  // 004790EA push eax
    CallAt(c, R32(0x922688u), 0x004790F1);  // 004790EB call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004790F1 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004790F4 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 004790F8 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D640, 0x00479102);  // 004790FD call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00479102 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 00479106 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0047910F);  // 0047910A call 0x0011D640
    Push(c, 0x3F800000u);  // 0047910F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00479119);  // 00479114 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00479119 add esp, 0x04
    Push(c, 0x82DDA8u);  // 0047911C push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00479121 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0047912A);  // 00479125 call 0x0011EB50
    Push(c, 0x7FA0F4u);  // 0047912A push 0x7FA0F4
    c.ecx = c.esp + 0x14u;  // 0047912F lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0x4u);  // 00479133 mov dword ptr [esp+0x30], 0x04
    CallAt(c, 0x0011EB50, 0x00479140);  // 0047913B call 0x0011EB50
    Push(c, c.ebp);  // 00479140 push ebp
    Push(c, c.ebp);  // 00479141 push ebp
    c.edx = c.esp + 0x14u;  // 00479142 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00479146 push edx
    c.eax = c.esp + 0x1Cu;  // 00479147 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0047914B push eax
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 0047914C mov byte ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221CCu), 0x00479157);  // 00479151 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00479157 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 0047915C mov [esp+0x14], eax
    if (ua == ub) {  // 00479160 jnz 0x00479166
        W32(c.esp + 0x14u, c.ebp);  // 00479162 mov [esp+0x14], ebp
    }
    c.esi = R32(0x921D04u);  // 00479166 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0047916C mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00479172 add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 0047917B jnbe 0x00479188
        Push(c, 0x6u);  // 0047917D push 0x06
        Push(c, 0x3u);  // 0047917F push 0x03
        c.ecx = c.esi;  // 00479181 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00479188);  // 00479183 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00479188 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 0047918A add eax, 0x08
    c.eax = R32(c.eax);  // 0047918D mov eax, [eax]
    c.ecx = c.esp + 0x14u;  // 0047918F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00479193 push ecx
    Push(c, c.eax);  // 00479194 push eax
    CallAt(c, R32(0x922688u), 0x0047919B);  // 00479195 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0047919B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0047919E lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 004791A2 mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D640, 0x004791AC);  // 004791A7 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004791AC lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 004791B0 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x004791B9);  // 004791B4 call 0x0011D640
    Push(c, c.ecx);  // 004791B9 push ecx
    c.ecx = c.esp;  // 004791BA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004791BC mov [esp+0x18], esp
    Push(c, 0x7FA0D8u);  // 004791C0 push 0x7FA0D8
    CallAt(c, 0x0011EB50, 0x004791CA);  // 004791C5 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 004791CA mov edx, [0x00921D04]
    Push(c, c.ecx);  // 004791D0 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 004791D1 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 004791D7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004791D9 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004791DD mov [eax], ecx
    CallAt(c, 0x00474FA0, 0x004791E4);  // 004791DF call 0x00474FA0
    Push(c, 0x40400000u);  // 004791E4 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004791EE);  // 004791E9 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004791EE add esp, 0x0C
    Push(c, 0x82DDA8u);  // 004791F1 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004791F6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004791FF);  // 004791FA call 0x0011EB50
    Push(c, 0x7FA0BCu);  // 004791FF push 0x7FA0BC
    c.ecx = c.esp + 0x14u;  // 00479204 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0x6u);  // 00479208 mov dword ptr [esp+0x30], 0x06
    CallAt(c, 0x0011EB50, 0x00479215);  // 00479210 call 0x0011EB50
    Push(c, c.ebp);  // 00479215 push ebp
    Push(c, c.ebp);  // 00479216 push ebp
    c.edx = c.esp + 0x14u;  // 00479217 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0047921B push edx
    c.eax = c.esp + 0x1Cu;  // 0047921C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00479220 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 00479221 mov byte ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9221CCu), 0x0047922C);  // 00479226 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0047922C add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 00479231 mov [esp+0x14], eax
    if (ua == ub) {  // 00479235 jnz 0x0047923B
        W32(c.esp + 0x14u, c.ebp);  // 00479237 mov [esp+0x14], ebp
    }
    c.ecx = R32(0x921D04u);  // 0047923B mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x948u);  // 00479241 mov eax, [ecx+0x948]
    c.edx = c.esp + 0x14u;  // 00479247 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0047924B push edx
    Push(c, c.eax);  // 0047924C push eax
    CallAt(c, R32(0x922688u), 0x00479253);  // 0047924D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00479253 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00479256 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x6u));  // 0047925A mov byte ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011D640, 0x00479264);  // 0047925F call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00479264 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 00479268 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x00479271);  // 0047926C call 0x0011D640
    Push(c, 0x3F800000u);  // 00479271 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0047927B);  // 00479276 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0047927B add esp, 0x04
    Push(c, 0x82DDA8u);  // 0047927E push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00479283 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0047928C);  // 00479287 call 0x0011EB50
    Push(c, 0x7FA0A0u);  // 0047928C push 0x7FA0A0
    c.ecx = c.esp + 0x14u;  // 00479291 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0x8u);  // 00479295 mov dword ptr [esp+0x30], 0x08
    CallAt(c, 0x0011EB50, 0x004792A2);  // 0047929D call 0x0011EB50
    Push(c, c.ebp);  // 004792A2 push ebp
    Push(c, c.ebp);  // 004792A3 push ebp
    c.eax = c.esp + 0x14u;  // 004792A4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004792A8 push eax
    c.ecx = c.esp + 0x1Cu;  // 004792A9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004792AD push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x9u));  // 004792AE mov byte ptr [esp+0x3C], 0x09
    CallAt(c, R32(0x9221CCu), 0x004792B9);  // 004792B3 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004792B9 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 004792BE mov [esp+0x14], eax
    if (ua == ub) {  // 004792C2 jnz 0x004792C8
        W32(c.esp + 0x14u, c.ebp);  // 004792C4 mov [esp+0x14], ebp
    }
    c.esi = R32(0x921D04u);  // 004792C8 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004792CE mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004792D4 add esi, 0x8C8
    if (c.eax <= 0x1u) {  // 004792DD jnbe 0x004792EA
        Push(c, 0x5u);  // 004792DF push 0x05
        Push(c, 0x2u);  // 004792E1 push 0x02
        c.ecx = c.esi;  // 004792E3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004792EA);  // 004792E5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004792EA mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004792EC add eax, 0x04
    c.eax = R32(c.eax);  // 004792EF mov eax, [eax]
    c.edx = c.esp + 0x14u;  // 004792F1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004792F5 push edx
    Push(c, c.eax);  // 004792F6 push eax
    CallAt(c, R32(0x922688u), 0x004792FD);  // 004792F7 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004792FD add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00479300 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x8u));  // 00479304 mov byte ptr [esp+0x2C], 0x08
    CallAt(c, 0x0011D640, 0x0047930E);  // 00479309 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0047930E lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 00479312 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0047931B);  // 00479316 call 0x0011D640
    Push(c, 0x3F800000u);  // 0047931B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00479325);  // 00479320 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00479325 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00479328 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0047932D lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00479336);  // 00479331 call 0x0011EB50
    Push(c, 0x7FA084u);  // 00479336 push 0x7FA084
    c.ecx = c.esp + 0x20u;  // 0047933B lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, 0xAu);  // 0047933F mov dword ptr [esp+0x30], 0x0A
    CallAt(c, 0x0011EB50, 0x0047934C);  // 00479347 call 0x0011EB50
    Push(c, c.ebp);  // 0047934C push ebp
    Push(c, c.ebp);  // 0047934D push ebp
    c.eax = c.esp + 0x28u;  // 0047934E lea eax, [esp+0x28]
    Push(c, c.eax);  // 00479352 push eax
    c.ecx = c.esp + 0x28u;  // 00479353 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00479357 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0xBu));  // 00479358 mov byte ptr [esp+0x3C], 0x0B
    CallAt(c, R32(0x9221CCu), 0x00479363);  // 0047935D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00479363 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 00479368 mov [esp+0x18], eax
    if (ua == ub) {  // 0047936C jnz 0x00479372
        W32(c.esp + 0x18u, c.ebp);  // 0047936E mov [esp+0x18], ebp
    }
    c.esi = R32(0x921D04u);  // 00479372 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00479378 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0047937E add esi, 0x8C8
    if (c.eax <= 0x3u) {  // 00479387 jnbe 0x00479394
        Push(c, 0x7u);  // 00479389 push 0x07
        Push(c, 0x4u);  // 0047938B push 0x04
        c.ecx = c.esi;  // 0047938D mov ecx, esi
        CallAt(c, 0x00015A90, 0x00479394);  // 0047938F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00479394 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 00479396 add eax, 0x0C
    c.eax = R32(c.eax);  // 00479399 mov eax, [eax]
    c.edx = c.esp + 0x18u;  // 0047939B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0047939F push edx
    Push(c, c.eax);  // 004793A0 push eax
    CallAt(c, R32(0x922688u), 0x004793A7);  // 004793A1 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004793A7 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004793AA lea ecx, [esp+0x1C]
    W8(c.esp + 0x2Cu, uint8_t(0xAu));  // 004793AE mov byte ptr [esp+0x2C], 0x0A
    CallAt(c, 0x0011D640, 0x004793B8);  // 004793B3 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 004793B8 lea ecx, [esp+0x20]
    W32(c.esp + 0x2Cu, c.edi);  // 004793BC mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x004793C5);  // 004793C0 call 0x0011D640
    Push(c, c.ecx);  // 004793C5 push ecx
    c.ecx = c.esp;  // 004793C6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004793C8 mov [esp+0x18], esp
    Push(c, 0x7FA068u);  // 004793CC push 0x7FA068
    CallAt(c, 0x0011EB50, 0x004793D6);  // 004793D1 call 0x0011EB50
    Push(c, c.ecx);  // 004793D6 push ecx
    c.ecx = R32(0x921D04u);  // 004793D7 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 004793DD mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 004793E3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004793E5 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 004793E9 mov [eax], edx
    CallAt(c, 0x00474FA0, 0x004793F0);  // 004793EB call 0x00474FA0
    c.ecx = R32(c.esp + 0x2Cu);  // 004793F0 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 004793F4 add esp, 0x08
    c.edi = Pop(c);  // 004793F7 pop edi
    c.esi = Pop(c);  // 004793F8 pop esi
    W32(c.fs_base, c.ecx);  // 004793F9 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00479400 pop ebp
    c.esp = c.esp + 0x24u;  // 00479401 add esp, 0x24
    return Ret(c);  // 00479404 ret
}

// BroLvl_oran_Event2TowerPanzerGuy (0047F3A0): calls the script interface's GScr_GetEntArray ("event2_panzer_guy"), the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetHealth, the script interface's ScrEnt_SetTargetname ("tower_panzerguy"), the script interface's GScr_GetEntArray ("event2_panzerfaust_launch"), the script interface's GScr_GetEntArray ("event2_panzerfaust_end"), Scr_WaitTill, BroLvl_oran_FindVehicleByTargetname ("convoy0"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_WaitTill, the script interface's ScrEnt_SetHealth, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorToAngles, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_FindZone ("oran_weapons", "w_ge_panzerschrek_world"), the script interface's GScr_SetModel, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's GScr_PlaySound ("trail_bazooka"), Scr_Wait, the script interface's GScr_Delete, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage; in an SEH frame, its script strings released
void BroLvl_oran_Event2TowerPanzerGuy(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0047F3A0 push 0xFFFFFFFF
    Push(c, 0x340AAAu);  // 0047F3A2 push 0x340AAA
    c.eax = R32(c.fs_base);  // 0047F3A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047F3AD push eax
    W32(c.fs_base, c.esp);  // 0047F3AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 0047F3B5 sub esp, 0x54
    Push(c, c.ebx);  // 0047F3B8 push ebx
    Push(c, c.ebp);  // 0047F3B9 push ebp
    Push(c, c.esi);  // 0047F3BA push esi
    Push(c, c.edi);  // 0047F3BB push edi
    Push(c, 0x7FA510u);  // 0047F3BC push 0x7FA510
    c.ecx = c.esp + 0x14u;  // 0047F3C1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047F3CA);  // 0047F3C5 call 0x0011EB50
    Push(c, 0x0u);  // 0047F3CA push 0x00
    Push(c, 0x0u);  // 0047F3CC push 0x00
    Push(c, 0x0u);  // 0047F3CE push 0x00
    c.eax = c.esp + 0x1Cu;  // 0047F3D0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0047F3D4 push 0xD786B4C
    Push(c, c.eax);  // 0047F3D9 push eax
    W32(c.esp + 0x80u, 0x0u);  // 0047F3DA mov dword ptr [esp+0x80], 0x00
    CallAt(c, R32(0x9221C4u), 0x0047F3EB);  // 0047F3E5 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0047F3EB or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0047F3EE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047F3F1 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0047F3F5 mov esi, eax
    W32(c.esp + 0x6Cu, c.ebp);  // 0047F3F7 mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x0047F400);  // 0047F3FB call 0x0011D640
    Push(c, 0x0u);  // 0047F400 push 0x00
    Push(c, c.esi);  // 0047F402 push esi
    CallAt(c, R32(0x922520u), 0x0047F409);  // 0047F403 call [0x00922520]
    c.esi = c.eax;  // 0047F409 mov esi, eax
    Push(c, 0x989680u);  // 0047F40B push 0x989680
    Push(c, c.esi);  // 0047F410 push esi
    CallAt(c, R32(0x922B94u), 0x0047F417);  // 0047F411 call [0x00922B94]
    c.esp = c.esp + 0x10u;  // 0047F417 add esp, 0x10
    Push(c, 0x7FA500u);  // 0047F41A push 0x7FA500
    c.ecx = c.esp + 0x14u;  // 0047F41F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047F428);  // 0047F423 call 0x0011EB50
    Push(c, c.ecx);  // 0047F428 push ecx
    c.edx = c.esp + 0x14u;  // 0047F429 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0047F42D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0047F42F mov [esp+0x1C], esp
    Push(c, c.edx);  // 0047F433 push edx
    W32(c.esp + 0x74u, 0x1u);  // 0047F434 mov dword ptr [esp+0x74], 0x01
    CallAt(c, 0x0011D5E0, 0x0047F441);  // 0047F43C call 0x0011D5E0
    Push(c, c.esi);  // 0047F441 push esi
    CallAt(c, R32(0x922B54u), 0x0047F448);  // 0047F442 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0047F448 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0047F44B lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.ebp);  // 0047F44F mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x0047F458);  // 0047F453 call 0x0011D640
    Push(c, 0x7FA4E4u);  // 0047F458 push 0x7FA4E4
    c.ecx = c.esp + 0x14u;  // 0047F45D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047F466);  // 0047F461 call 0x0011EB50
    Push(c, 0x0u);  // 0047F466 push 0x00
    Push(c, 0x0u);  // 0047F468 push 0x00
    Push(c, 0x0u);  // 0047F46A push 0x00
    c.eax = c.esp + 0x1Cu;  // 0047F46C lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0047F470 push 0xD786B4C
    Push(c, c.eax);  // 0047F475 push eax
    W32(c.esp + 0x80u, 0x2u);  // 0047F476 mov dword ptr [esp+0x80], 0x02
    CallAt(c, R32(0x9221C4u), 0x0047F487);  // 0047F481 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0047F487 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047F48A lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0047F48E mov ebx, eax
    W32(c.esp + 0x6Cu, c.ebp);  // 0047F490 mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x0047F499);  // 0047F494 call 0x0011D640
    Push(c, 0x7FA4CCu);  // 0047F499 push 0x7FA4CC
    c.ecx = c.esp + 0x14u;  // 0047F49E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047F4A7);  // 0047F4A2 call 0x0011EB50
    Push(c, 0x0u);  // 0047F4A7 push 0x00
    Push(c, 0x0u);  // 0047F4A9 push 0x00
    Push(c, 0x0u);  // 0047F4AB push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0047F4AD lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0047F4B1 push 0xD786B4C
    Push(c, c.ecx);  // 0047F4B6 push ecx
    W32(c.esp + 0x80u, 0x3u);  // 0047F4B7 mov dword ptr [esp+0x80], 0x03
    CallAt(c, R32(0x9221C4u), 0x0047F4C8);  // 0047F4C2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0047F4C8 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047F4CB lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 0047F4CF mov [esp+0x18], eax
    W32(c.esp + 0x6Cu, c.ebp);  // 0047F4D3 mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x0047F4DC);  // 0047F4D7 call 0x0011D640
    c.eax = 0x32304Cu;  // 0047F4DC mov eax, 0x32304C
    Push(c, c.eax);  // 0047F4E1 push eax
    Push(c, c.ecx);  // 0047F4E2 push ecx
    c.eax = c.esp;  // 0047F4E3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0047F4E5 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0047F4E9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0047F4F0);  // 0047F4EB call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0047F4F0 add esp, 0x04
    c.ecx = c.esp;  // 0047F4F3 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0047F4F5 mov [esp+0x18], esp
    Push(c, 0x7FA4C4u);  // 0047F4F9 push 0x7FA4C4
    CallAt(c, 0x0011EB50, 0x0047F503);  // 0047F4FE call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 0047F503 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0047F507 push edx
    CallAt(c, 0x0047CCC0, 0x0047F50D);  // 0047F508 call 0x0047CCC0
    c.edi = R32(c.esp + 0x1Cu);  // 0047F50D mov edi, [esp+0x1C]
    Push(c, c.edi);  // 0047F511 push edi
    CallAt(c, 0x0011DB20, 0x0047F517);  // 0047F512 call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 0047F517 add esp, 0x0C
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 0047F51C mov [esp+0x10], eax
    if (ua == 0) {  // 0047F520 jnz 0x0047F52E
        W32(c.esp + 0x10u, 0x922E94u);  // 0047F522 mov dword ptr [esp+0x10], 0x922E94
        c.eax = R32(c.esp + 0x10u);  // 0047F52A mov eax, [esp+0x10]
    }
    Push(c, 0x6E4EE086u);  // 0047F52E push 0x6E4EE086
    c.ecx = c.eax;  // 0047F533 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0047F53A);  // 0047F535 call 0x0011DB70
    if (c.eax == 0) {  // 0047F53C jnz 0x0047F55A
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0047F53E mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 0047F543 mov byte ptr [esp+0x14], al
        c.ecx = R32(c.esp + 0x14u);  // 0047F547 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 0047F54B push ecx
        c.ecx = R32(c.esp + 0x14u);  // 0047F54C mov ecx, [esp+0x14]
        Push(c, 0x6E4EE086u);  // 0047F550 push 0x6E4EE086
        CallAt(c, 0x0011EA10, 0x0047F55A);  // 0047F555 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 0047F55A mov byte ptr [eax], 0x01
    c.eax = 0x286726F0u;  // 0047F55D mov eax, 0x286726F0
    Push(c, c.eax);  // 0047F562 push eax
    Push(c, c.ecx);  // 0047F563 push ecx
    c.eax = c.esp;  // 0047F564 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0047F566 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0047F56A mov [eax], edi
    CallAt(c, 0x0011E570, 0x0047F571);  // 0047F56C call 0x0011E570
    Push(c, 0x64u);  // 0047F571 push 0x64
    Push(c, c.esi);  // 0047F573 push esi
    CallAt(c, R32(0x922B94u), 0x0047F57A);  // 0047F574 call [0x00922B94]
    c.edx = c.esp + 0x5Cu;  // 0047F57A lea edx, [esp+0x5C]
    Push(c, c.ebx);  // 0047F57E push ebx
    Push(c, c.edx);  // 0047F57F push edx
    CallAt(c, R32(0x922B20u), 0x0047F586);  // 0047F580 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0047F586 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0047F588 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0047F58B mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.ecx);  // 0047F58E mov [esp+0x40], ecx
    c.ecx = R32(c.esp + 0x30u);  // 0047F592 mov ecx, [esp+0x30]
    W32(c.esp + 0x44u, c.edx);  // 0047F596 mov [esp+0x44], edx
    Push(c, c.ecx);  // 0047F59A push ecx
    c.edx = c.esp + 0x74u;  // 0047F59B lea edx, [esp+0x74]
    Push(c, c.edx);  // 0047F59F push edx
    W32(c.esp + 0x50u, c.eax);  // 0047F5A0 mov [esp+0x50], eax
    CallAt(c, R32(0x922B20u), 0x0047F5AA);  // 0047F5A4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0047F5AA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0047F5AC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0047F5AF mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 0047F5B2 mov [esp+0x3C], ecx
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 0047F5B6 movss xmm2, dword ptr [esp+0x3C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x48u);  // 0047F5BC subss xmm2, [esp+0x48]
    W32(c.esp + 0x40u, c.edx);  // 0047F5C2 mov [esp+0x40], edx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 0047F5C6 movss xmm1, dword ptr [esp+0x40]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x4Cu);  // 0047F5CC subss xmm1, [esp+0x4C]
    W32(c.esp + 0x44u, c.eax);  // 0047F5D2 mov [esp+0x44], eax
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0047F5D6 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x50u);  // 0047F5DC subss xmm0, [esp+0x50]
    c.ecx = c.esp + 0x54u;  // 0047F5E2 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0047F5E6 push ecx
    c.edx = c.esp + 0x40u;  // 0047F5E7 lea edx, [esp+0x40]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0047F5EB movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0047F5F1 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 0047F5F9 push edx
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 0047F5FA movss [esp+0x5C], xmm2
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 0047F600 movss [esp+0x60], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0047F606 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0047F60C movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0047F612 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922284u), 0x0047F61E);  // 0047F618 call [0x00922284]
    c.eax = R32(c.esp + 0x44u);  // 0047F61E mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0047F622 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 0047F626 mov edx, [esp+0x4C]
    W32(c.esp + 0x50u, c.eax);  // 0047F62A mov [esp+0x50], eax
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 0047F62E movss xmm2, dword ptr [esp+0x50]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EB64u));  // 0047F634 addss xmm2, [0x0083EB64]
    W32(c.esp + 0x54u, c.ecx);  // 0047F63C mov [esp+0x54], ecx
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0047F640 movss xmm1, dword ptr [esp+0x54]
    c.esp = c.esp + 0x28u;  // 0047F646 add esp, 0x28
    W32(c.esp + 0x30u, c.edx);  // 0047F649 mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0047F64D movss xmm0, dword ptr [esp+0x30]
    Push(c, 0x83AB98u);  // 0047F653 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0047F658 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0047F65C movss [esp+0x2C], xmm2
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0047F662 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0047F668 movss [esp+0x34], xmm0
    CallAt(c, 0x0011EB50, 0x0047F673);  // 0047F66E call 0x0011EB50
    c.eax = c.esp + 0x58u;  // 0047F673 lea eax, [esp+0x58]
    Push(c, c.ebx);  // 0047F677 push ebx
    Push(c, c.eax);  // 0047F678 push eax
    W32(c.esp + 0x74u, 0x4u);  // 0047F679 mov dword ptr [esp+0x74], 0x04
    CallAt(c, R32(0x922B20u), 0x0047F687);  // 0047F681 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0047F687 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0047F689 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047F68D mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0047F690 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0047F694 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 0047F697 mov [esp+0x44], eax
    Push(c, 0x0u);  // 0047F69B push 0x00
    c.ecx = c.esp + 0x40u;  // 0047F69D lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0047F6A1 push ecx
    c.edx = c.esp + 0x20u;  // 0047F6A2 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0047F6A6 push edx
    CallAt(c, R32(0x9222F0u), 0x0047F6AD);  // 0047F6A7 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0047F6AD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047F6B0 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0047F6B4 mov esi, eax
    W32(c.esp + 0x6Cu, c.ebp);  // 0047F6B6 mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x0047F6BF);  // 0047F6BA call 0x0011D640
    Push(c, 0x7FA4B4u);  // 0047F6BF push 0x7FA4B4
    c.ecx = c.esp + 0x18u;  // 0047F6C4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0047F6CD);  // 0047F6C8 call 0x0011EB50
    c.ebx = 0x5u;  // 0047F6CD mov ebx, 0x05
    Push(c, 0x7FA49Cu);  // 0047F6D2 push 0x7FA49C
    c.ecx = c.esp + 0x14u;  // 0047F6D7 lea ecx, [esp+0x14]
    W32(c.esp + 0x70u, c.ebx);  // 0047F6DB mov [esp+0x70], ebx
    CallAt(c, 0x0011EB50, 0x0047F6E4);  // 0047F6DF call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0047F6E4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0047F6E8 push eax
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 0047F6E9 mov byte ptr [esp+0x70], 0x06
    CallAt(c, R32(0x922494u), 0x0047F6F4);  // 0047F6EE call [0x00922494]
    Push(c, c.eax);  // 0047F6F4 push eax
    c.ecx = c.esp + 0x18u;  // 0047F6F5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0047F6F9 push ecx
    Push(c, c.esi);  // 0047F6FA push esi
    CallAt(c, R32(0x922548u), 0x0047F701);  // 0047F6FB call [0x00922548]
    c.esp = c.esp + 0x10u;  // 0047F701 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0047F704 lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 0047F708 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x0047F711);  // 0047F70C call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0047F711 lea ecx, [esp+0x14]
    W32(c.esp + 0x6Cu, c.ebp);  // 0047F715 mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x0047F71E);  // 0047F719 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 0047F71E mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 0047F722 mov ecx, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 0047F726 sub esp, 0x0C
    c.edx = c.esp;  // 0047F729 mov edx, esp
    W32(c.edx, c.eax);  // 0047F72B mov [edx], eax
    c.eax = R32(c.esp + 0x3Cu);  // 0047F72D mov eax, [esp+0x3C]
    W32(c.edx + 0x4u, c.ecx);  // 0047F731 mov [edx+0x04], ecx
    Push(c, c.esi);  // 0047F734 push esi
    W32(c.edx + 0x8u, c.eax);  // 0047F735 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0047F73E);  // 0047F738 call [0x00922BA4]
    c.ecx = R32(c.esp + 0x28u);  // 0047F73E mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 0047F742 push ecx
    c.edx = c.esp + 0x6Cu;  // 0047F743 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0047F747 push edx
    CallAt(c, R32(0x922B20u), 0x0047F74E);  // 0047F748 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0047F74E mov ecx, [eax]
    Push(c, 0x0u);  // 0047F750 push 0x00
    W32(c.esp + 0x50u, c.ecx);  // 0047F752 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047F756 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 0047F759 push 0x00
    Push(c, 0x3F800000u);  // 0047F75B push 0x3F800000
    c.ecx = c.esp + 0x58u;  // 0047F760 lea ecx, [esp+0x58]
    W32(c.esp + 0x5Cu, c.edx);  // 0047F764 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 0047F768 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0047F76B push ecx
    Push(c, c.esi);  // 0047F76C push esi
    W32(c.esp + 0x68u, c.eax);  // 0047F76D mov [esp+0x68], eax
    CallAt(c, R32(0x922794u), 0x0047F777);  // 0047F771 call [0x00922794]
    c.esp = c.esp + 0x2Cu;  // 0047F777 add esp, 0x2C
    Push(c, 0x7FA48Cu);  // 0047F77A push 0x7FA48C
    c.ecx = c.esp + 0x1Cu;  // 0047F77F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0047F788);  // 0047F783 call 0x0011EB50
    Push(c, 0x0u);  // 0047F788 push 0x00
    Push(c, 0x0u);  // 0047F78A push 0x00
    Push(c, 0x0u);  // 0047F78C push 0x00
    c.edx = c.esp + 0x24u;  // 0047F78E lea edx, [esp+0x24]
    Push(c, c.edx);  // 0047F792 push edx
    Push(c, c.esi);  // 0047F793 push esi
    W32(c.esp + 0x80u, 0x7u);  // 0047F794 mov dword ptr [esp+0x80], 0x07
    CallAt(c, R32(0x9221DCu), 0x0047F7A5);  // 0047F79F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0047F7A5 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0047F7A8 lea ecx, [esp+0x18]
    W32(c.esp + 0x6Cu, c.ebp);  // 0047F7AC mov [esp+0x6C], ebp
    CallAt(c, 0x0011D640, 0x0047F7B5);  // 0047F7B0 call 0x0011D640
    Push(c, 0x3F800000u);  // 0047F7B5 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0047F7BF);  // 0047F7BA call 0x0011E4F0
    Push(c, c.esi);  // 0047F7BF push esi
    CallAt(c, R32(0x922540u), 0x0047F7C6);  // 0047F7C0 call [0x00922540]
    c.xmm[0] = X86Xmm{};  // 0047F7C6 xorps xmm0, xmm0
    Push(c, c.edi);  // 0047F7C9 push edi
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0047F7CA movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0047F7D0 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0047F7D6 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922B90u), 0x0047F7E2);  // 0047F7DC call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 0047F7E2 add esp, 0x0C
    c.ecx = c.esp + 0x40u;  // 0047F7E5 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0047F7E9 push ecx
    c.eax = c.eax + 0x3E8u;  // 0047F7EA add eax, 0x3E8
    Push(c, c.ecx);  // 0047F7EF push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0047F7F0 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0047F7F4 movss [esp], xmm0
    Push(c, c.edi);  // 0047F7F9 push edi
    CallAt(c, R32(0x922558u), 0x0047F800);  // 0047F7FA call [0x00922558]
    c.ecx = R32(c.esp + 0x70u);  // 0047F800 mov ecx, [esp+0x70]
    c.esp = c.esp + 0xCu;  // 0047F804 add esp, 0x0C
    c.edi = Pop(c);  // 0047F807 pop edi
    c.esi = Pop(c);  // 0047F808 pop esi
    c.ebp = Pop(c);  // 0047F809 pop ebp
    W32(c.fs_base, c.ecx);  // 0047F80A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047F811 pop ebx
    c.esp = c.esp + 0x60u;  // 0047F812 add esp, 0x60
    return Ret(c);  // 0047F815 ret
}

// BroLvl_oran_EndOn_SetCvar_cl_stanceTemp (004802C0): calls the script interface's Scr_EndOn, the script interface's GScr_SetCvar ("cl_stanceTemp"), the script interface's GScr_SetCvar ("cl_stance"), the script interface's GScr_GetCvarInt ("cl_stance"), the script interface's GScr_SetCvar ("cl_stance"), Scr_Wait, the script interface's Ent_UseBy, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's ScrEnt_SetTargetname ("turret_cover_org"), the script interface's GScr_LinkTo, the script interface's GScr_GetTagOrigin ("tag_player"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_LinkTo, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag200000, the script interface's ScrSentient_SetInt_30, the script interface's Ent_Set29C, BroLvl_oran_Wait_HudSetTextByHash, Scr_Wait (2 times), the script interface's GScr_GetTagAngles ("tag_player"), BroScr_LerpPlayerAngles_2, the script interface's Ent_UseBy, the script interface's GScr_Delete, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag200000, the script interface's ScrSentient_SetInt_30, the script interface's Ent_Set29C, Scr_Wait; sets to 1 the bytes +0x10, +0x888 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_EndOn_SetCvar_cl_stanceTemp(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004802C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004802C6 push 0xFFFFFFFF
    Push(c, 0x340B48u);  // 004802C8 push 0x340B48
    Push(c, c.eax);  // 004802CD push eax
    c.eax = R32(0x921D04u);  // 004802CE mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 004802D3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 004802DA sub esp, 0x50
    ua = c.eax;
    Push(c, c.ebx);  // 004802DF push ebx
    Push(c, c.ebp);  // 004802E0 push ebp
    Push(c, c.esi);  // 004802E1 push esi
    Push(c, c.edi);  // 004802E2 push edi
    if (ua != 0) {  // 004802E3 jz 0x004802EA
        c.eax = c.eax + 0x4u;  // 004802E5 add eax, 0x04
        goto loc_004802EC;  // 004802E8 jmp 0x004802EC
    }
    c.eax = 0u;  // 004802EA xor eax, eax
loc_004802EC:
    c.eax = R32(c.eax);  // 004802EC mov eax, [eax]
    Push(c, 0x9A0D43E2u);  // 004802EE push 0x9A0D43E2
    Push(c, c.eax);  // 004802F3 push eax
    CallAt(c, R32(0x922188u), 0x004802FA);  // 004802F4 call [0x00922188]
    Push(c, 0x82E058u);  // 004802FA push 0x82E058
    Push(c, 0x8351CCu);  // 004802FF push 0x8351CC
    CallAt(c, R32(0x9222E4u), 0x0048030A);  // 00480304 call [0x009222E4]
    Push(c, 0x82E098u);  // 0048030A push 0x82E098
    Push(c, 0x8351C0u);  // 0048030F push 0x8351C0
    CallAt(c, R32(0x9222E4u), 0x0048031A);  // 00480314 call [0x009222E4]
    c.edi = R32(c.esp + 0x8Cu);  // 0048031A mov edi, [esp+0x8C]
    SetLow8(c.ebx, 0x1u);  // 00480321 mov bl, 0x01
    c.esp = c.esp + 0x18u;  // 00480323 add esp, 0x18
    c.esi = 0u;  // 00480326 xor esi, esi
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00480328 mov byte ptr [esp+0x10], 0x00
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0048032D mov byte ptr [esp+0x20], bl
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00480331 or ebp, 0xFFFFFFFF
loc_00480334:
    Push(c, 0x8351C0u);  // 00480334 push 0x8351C0
    CallAt(c, R32(0x9222DCu), 0x0048033F);  // 00480339 call [0x009222DC]
    c.ecx = 0u;  // 0048033F xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00480341 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00480346 setnle cl
    if (c.ecx == 0) goto loc_00480578;  // 0048034B jz 0x00480578
    c.ecx = 0u;  // 00480351 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x1u)) ? 1u : 0u);  // 00480356 setnle cl
    c.eax = c.ecx;  // 00480359 mov eax, ecx
    if (c.eax != 0) {  // 0048035D jz 0x00480372
        Push(c, 0x82E058u);  // 0048035F push 0x82E058
        Push(c, 0x8351C0u);  // 00480364 push 0x8351C0
        CallAt(c, R32(0x9222E4u), 0x0048036F);  // 00480369 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 0048036F add esp, 0x08
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 00480372 mov al, byte ptr [esp+0x10]
    if ((c.eax & 0xFF) != 0) {  // 00480378 jz 0x00480389
        Push(c, 0x3E800000u);  // 0048037A push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x00480384);  // 0048037F call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00480384 add esp, 0x04
        goto loc_00480334;  // 00480387 jmp 0x00480334
    }
    c.edx = R32(0x921D1Cu);  // 00480389 mov edx, [0x00921D1C]
    Push(c, c.edx);  // 0048038F push edx
    Push(c, c.edi);  // 00480390 push edi
    CallAt(c, R32(0x92252Cu), 0x00480397);  // 00480391 call [0x0092252C]
    c.esp = c.esp + 0x8u;  // 00480397 add esp, 0x08
    Push(c, 0x83AB88u);  // 0048039A push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0048039F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004803A8);  // 004803A3 call 0x0011EB50
    c.eax = R32(0x921D1Cu);  // 004803A8 mov eax, [0x00921D1C]
    Push(c, c.eax);  // 004803AD push eax
    c.ecx = c.esp + 0x58u;  // 004803AE lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 004803B2 push ecx
    W32(c.esp + 0x70u, 0x0u);  // 004803B3 mov dword ptr [esp+0x70], 0x00
    CallAt(c, R32(0x922B20u), 0x004803C1);  // 004803BB call [0x00922B20]
    c.edx = R32(c.eax);  // 004803C1 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 004803C3 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 004803C7 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 004803CA mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 004803CE mov edx, [eax+0x08]
    Push(c, 0x0u);  // 004803D1 push 0x00
    c.eax = c.esp + 0x54u;  // 004803D3 lea eax, [esp+0x54]
    Push(c, c.eax);  // 004803D7 push eax
    c.ecx = c.esp + 0x24u;  // 004803D8 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004803DC push ecx
    W32(c.esp + 0x64u, c.edx);  // 004803DD mov [esp+0x64], edx
    CallAt(c, R32(0x9222F0u), 0x004803E7);  // 004803E1 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004803E7 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004803EA lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004803EE mov esi, eax
    W32(c.esp + 0x68u, c.ebp);  // 004803F0 mov [esp+0x68], ebp
    CallAt(c, 0x0011D640, 0x004803F9);  // 004803F4 call 0x0011D640
    Push(c, 0x7FA53Cu);  // 004803F9 push 0x7FA53C
    c.ecx = c.esp + 0x1Cu;  // 004803FE lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00480407);  // 00480402 call 0x0011EB50
    Push(c, c.ecx);  // 00480407 push ecx
    c.edx = c.esp + 0x1Cu;  // 00480408 lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 0048040C mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0048040E mov [esp+0x30], esp
    Push(c, c.edx);  // 00480412 push edx
    W32(c.esp + 0x70u, 0x1u);  // 00480413 mov dword ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D5E0, 0x00480420);  // 0048041B call 0x0011D5E0
    Push(c, c.esi);  // 00480420 push esi
    CallAt(c, R32(0x922B54u), 0x00480427);  // 00480421 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00480427 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0048042A lea ecx, [esp+0x18]
    W32(c.esp + 0x68u, c.ebp);  // 0048042E mov [esp+0x68], ebp
    CallAt(c, 0x0011D640, 0x00480437);  // 00480432 call 0x0011D640
    c.eax = R32(0x921D1Cu);  // 00480437 mov eax, [0x00921D1C]
    Push(c, c.esi);  // 0048043C push esi
    Push(c, c.eax);  // 0048043D push eax
    CallAt(c, R32(0x9224FCu), 0x00480444);  // 0048043E call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 00480444 add esp, 0x08
    Push(c, 0x838A54u);  // 00480447 push 0x838A54
    c.ecx = c.esp + 0x20u;  // 0048044C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00480455);  // 00480450 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00480455 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x1Cu;  // 0048045D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00480461 push ecx
    c.edx = c.esp + 0x34u;  // 00480462 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00480466 push edx
    Push(c, c.edi);  // 00480467 push edi
    W32(c.esp + 0x74u, 0x2u);  // 00480468 mov dword ptr [esp+0x74], 0x02
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00480470 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00480476 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0048047C movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x00480488);  // 00480482 call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 00480488 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 0048048C mov edx, [esp+0x40]
    c.eax = c.esp;  // 00480490 mov eax, esp
    W32(c.eax, c.ecx);  // 00480492 mov [eax], ecx
    c.ecx = R32(c.esp + 0x44u);  // 00480494 mov ecx, [esp+0x44]
    W32(c.eax + 0x4u, c.edx);  // 00480498 mov [eax+0x04], edx
    Push(c, c.esi);  // 0048049B push esi
    W32(c.eax + 0x8u, c.ecx);  // 0048049C mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x004804A5);  // 0048049F call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 004804A5 add esp, 0x10
    W32(c.esp + 0x68u, c.ebp);  // 004804A8 mov [esp+0x68], ebp
    c.ecx = c.esp + 0x1Cu;  // 004804AC lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x004804B5);  // 004804B0 call 0x0011D640
    Push(c, c.edi);  // 004804B5 push edi
    Push(c, c.esi);  // 004804B6 push esi
    CallAt(c, R32(0x9224FCu), 0x004804BD);  // 004804B7 call [0x009224FC]
    c.edx = R32(0x921D1Cu);  // 004804BD mov edx, [0x00921D1C]
    Push(c, 0x0u);  // 004804C3 push 0x00
    Push(c, c.edx);  // 004804C5 push edx
    CallAt(c, R32(0x922820u), 0x004804CC);  // 004804C6 call [0x00922820]
    c.eax = R32(0x921D1Cu);  // 004804CC mov eax, [0x00921D1C]
    Push(c, 0x1u);  // 004804D1 push 0x01
    Push(c, c.eax);  // 004804D3 push eax
    CallAt(c, R32(0x922824u), 0x004804DA);  // 004804D4 call [0x00922824]
    c.ecx = R32(0x921D1Cu);  // 004804DA mov ecx, [0x00921D1C]
    Push(c, 0x0u);  // 004804E0 push 0x00
    Push(c, c.ecx);  // 004804E2 push ecx
    CallAt(c, R32(0x922828u), 0x004804E9);  // 004804E3 call [0x00922828]
    c.edx = R32(0x921D1Cu);  // 004804E9 mov edx, [0x00921D1C]
    Push(c, 0x1u);  // 004804EF push 0x01
    Push(c, c.edx);  // 004804F1 push edx
    CallAt(c, R32(0x922E0Cu), 0x004804F8);  // 004804F2 call [0x00922E0C]
    c.eax = R32(0x921D1Cu);  // 004804F8 mov eax, [0x00921D1C]
    Push(c, 0x0u);  // 004804FD push 0x00
    Push(c, c.eax);  // 004804FF push eax
    CallAt(c, R32(0x92255Cu), 0x00480506);  // 00480500 call [0x0092255C]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x50u)));  // 00480506 mov al, byte ptr [esp+0x50]
    c.ecx = R32(0x921D04u);  // 0048050A mov ecx, [0x00921D04]
    c.esp = c.esp + 0x30u;  // 00480510 add esp, 0x30
    SetLow8(c.ebx, 0u);  // 00480513 xor bl, bl
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 00480517 mov byte ptr [esp+0x10], 0x01
    W8(c.ecx + 0x888u, uint8_t(0x1u));  // 0048051C mov byte ptr [ecx+0x888], 0x01
    if (ua == 0) goto loc_004806A3;  // 00480523 jz 0x004806A3
    c.eax = R32(0x921D04u);  // 00480529 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00480530 jz 0x00480537
        c.eax = c.eax + 0x4u;  // 00480532 add eax, 0x04
        goto loc_00480539;  // 00480535 jmp 0x00480539
    }
    c.eax = 0u;  // 00480537 xor eax, eax
loc_00480539:
    LoadSS(c, 0, R32(0x922EACu));  // 00480539 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(c.eax);  // 00480541 mov eax, [eax]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00480543 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 00480549 mov edx, [esp+0x28]
    c.ecx = 0x82D1B891u;  // 0048054D mov ecx, 0x82D1B891
    Push(c, c.edx);  // 00480552 push edx
    Push(c, c.ecx);  // 00480553 push ecx
    Push(c, c.ecx);  // 00480554 push ecx
    c.ecx = c.esp;  // 00480555 mov ecx, esp
    W32(c.ecx, c.eax);  // 00480557 mov [ecx], eax
    CallAt(c, 0x00474790, 0x0048055E);  // 00480559 call 0x00474790
    c.esp = c.esp + 0xCu;  // 0048055E add esp, 0x0C
    Push(c, 0x3E800000u);  // 00480561 push 0x3E800000
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 00480566 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011E4F0, 0x00480570);  // 0048056B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00480570 add esp, 0x04
    goto loc_00480334;  // 00480573 jmp 0x00480334
loc_00480578:
    if (c.eax != 0) goto loc_004806A3;  // 0048057A jnz 0x004806A3
    if ((c.ebx & 0xFF) != 0) {  // 00480582 jz 0x00480596
        Push(c, 0x3E800000u);  // 00480584 push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x0048058E);  // 00480589 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0048058E add esp, 0x04
        goto loc_00480334;  // 00480591 jmp 0x00480334
    }
    Push(c, 0x838A54u);  // 00480596 push 0x838A54
    c.ecx = c.esp + 0x28u;  // 0048059B lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004805A4);  // 0048059F call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC24u));  // 004805A4 movss xmm0, dword ptr [0x0083EC24]
    Push(c, c.ecx);  // 004805AC push ecx
    c.eax = c.esp;  // 004805AD mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004805AF mov [esp+0x30], esp
    Push(c, c.ecx);  // 004805B3 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004805B4 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004805B7 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 004805B9 movss [eax], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004805BD movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.esp);  // 004805C5 mov [esp+0x34], esp
    c.eax = c.esp + 0x2Cu;  // 004805C9 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004805CD push eax
    c.ecx = c.esp + 0x48u;  // 004805CE lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 004805D2 push ecx
    Push(c, c.edi);  // 004805D3 push edi
    W32(c.esp + 0x7Cu, 0x3u);  // 004805D4 mov dword ptr [esp+0x7C], 0x03
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004805DC movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004805E2 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004805E8 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922620u), 0x004805F4);  // 004805EE call [0x00922620]
    c.eax = R32(c.esp + 0x50u);  // 004805F4 mov eax, [esp+0x50]
    c.ecx = R32(c.esp + 0x54u);  // 004805F8 mov ecx, [esp+0x54]
    c.edx = c.esp;  // 004805FC mov edx, esp
    W32(c.edx, c.eax);  // 004805FE mov [edx], eax
    c.eax = R32(c.esp + 0x58u);  // 00480600 mov eax, [esp+0x58]
    W32(c.edx + 0x4u, c.ecx);  // 00480604 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00480607 push ecx
    c.ecx = R32(0x921D1Cu);  // 00480608 mov ecx, [0x00921D1C]
    W32(c.edx + 0x8u, c.eax);  // 0048060E mov [edx+0x08], eax
    c.eax = c.esp;  // 00480611 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00480613 mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 00480617 mov [eax], ecx
    CallAt(c, 0x00123900, 0x0048061E);  // 00480619 call 0x00123900
    c.esp = c.esp + 0x18u;  // 0048061E add esp, 0x18
    c.ecx = c.esp + 0x24u;  // 00480621 lea ecx, [esp+0x24]
    W32(c.esp + 0x68u, c.ebp);  // 00480625 mov [esp+0x68], ebp
    CallAt(c, 0x0011D640, 0x0048062E);  // 00480629 call 0x0011D640
    c.edx = R32(0x921D1Cu);  // 0048062E mov edx, [0x00921D1C]
    Push(c, c.edx);  // 00480634 push edx
    Push(c, c.edi);  // 00480635 push edi
    CallAt(c, R32(0x92252Cu), 0x0048063C);  // 00480636 call [0x0092252C]
    Push(c, c.esi);  // 0048063C push esi
    CallAt(c, R32(0x922540u), 0x00480643);  // 0048063D call [0x00922540]
    c.eax = R32(0x921D1Cu);  // 00480643 mov eax, [0x00921D1C]
    Push(c, 0x1u);  // 00480648 push 0x01
    Push(c, c.eax);  // 0048064A push eax
    CallAt(c, R32(0x922820u), 0x00480651);  // 0048064B call [0x00922820]
    c.ecx = R32(0x921D1Cu);  // 00480651 mov ecx, [0x00921D1C]
    Push(c, 0x1u);  // 00480657 push 0x01
    Push(c, c.ecx);  // 00480659 push ecx
    CallAt(c, R32(0x922824u), 0x00480660);  // 0048065A call [0x00922824]
    c.edx = R32(0x921D1Cu);  // 00480660 mov edx, [0x00921D1C]
    Push(c, 0x1u);  // 00480666 push 0x01
    Push(c, c.edx);  // 00480668 push edx
    CallAt(c, R32(0x922828u), 0x0048066F);  // 00480669 call [0x00922828]
    c.eax = R32(0x921D1Cu);  // 0048066F mov eax, [0x00921D1C]
    Push(c, 0x0u);  // 00480674 push 0x00
    Push(c, c.eax);  // 00480676 push eax
    CallAt(c, R32(0x922E0Cu), 0x0048067D);  // 00480677 call [0x00922E0C]
    c.ecx = R32(0x921D1Cu);  // 0048067D mov ecx, [0x00921D1C]
    Push(c, 0x1u);  // 00480683 push 0x01
    Push(c, c.ecx);  // 00480685 push ecx
    CallAt(c, R32(0x92255Cu), 0x0048068C);  // 00480686 call [0x0092255C]
    c.edx = R32(0x921D04u);  // 0048068C mov edx, [0x00921D04]
    c.esp = c.esp + 0x34u;  // 00480692 add esp, 0x34
    SetLow8(c.ebx, 0x1u);  // 00480695 mov bl, 0x01
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00480697 mov byte ptr [esp+0x10], 0x00
    W8(c.edx + 0x888u, uint8_t(0x0u));  // 0048069C mov byte ptr [edx+0x888], 0x00
loc_004806A3:
    Push(c, 0x3E800000u);  // 004806A3 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x004806AD);  // 004806A8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004806AD add esp, 0x04
    goto loc_00480334;  // 004806B0 jmp 0x00480334
}

// BroLvl_oran_GuardTowerDestroy (004847B0): calls the script interface's GScr_FindZone ("oran_zone03"), Scr_WaitOnObject, Scr_GetEntArray ("guard_tower_destroyed"), DynArray_Resize, the script interface's GScr_SetEntFlag400, the script interface's GScr_GetEntArray ("guard_tower_good"), the script interface's G_CreateCodNote ("tower_X"), Scr_WaitTill (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_oran_FindVehicleByTargetname ("convoy0"), the script interface's GScr_GetEntArray ("event2_tower_target"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_Delete, DynArray_Resize, the script interface's Ent_ClearFlag400, the script interface's GScr_PlaySound ("tower_explode"), the script interface's G_StartCodNote, Scr_WaitTill, Scr_Free; sets to 1 the bytes +0x30, +0x30, +0x30, +0x30, +0x30 of an object it holds (the level object for a notify); threads of BroLvl_oran_Event2TowerLines; in an SEH frame, its script strings released
void BroLvl_oran_GuardTowerDestroy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004847B0 push 0xFFFFFFFF
    Push(c, 0x340F7Eu);  // 004847B2 push 0x340F7E
    c.eax = R32(c.fs_base);  // 004847B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004847BD push eax
    W32(c.fs_base, c.esp);  // 004847BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004847C5 sub esp, 0x18
    Push(c, c.ebx);  // 004847C8 push ebx
    Push(c, c.ebp);  // 004847C9 push ebp
    Push(c, c.esi);  // 004847CA push esi
    Push(c, c.edi);  // 004847CB push edi
    Push(c, 0x7F9604u);  // 004847CC push 0x7F9604
    c.ecx = c.esp + 0x14u;  // 004847D1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004847DA);  // 004847D5 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004847DA lea eax, [esp+0x10]
    c.ebp = 0u;  // 004847DE xor ebp, ebp
    Push(c, c.eax);  // 004847E0 push eax
    W32(c.esp + 0x34u, c.ebp);  // 004847E1 mov [esp+0x34], ebp
    CallAt(c, R32(0x922494u), 0x004847EB);  // 004847E5 call [0x00922494]
    Push(c, c.eax);  // 004847EB push eax
    CallAt(c, 0x0011E780, 0x004847F1);  // 004847EC call 0x0011E780
    c.esp = c.esp + 0x8u;  // 004847F1 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004847F4 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004847F8 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00484805);  // 00484800 call 0x0011D640
    W32(c.esp + 0x1Cu, c.ebp);  // 00484805 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00484809 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 0048480D mov [esp+0x24], ebp
    Push(c, 0x7FAA04u);  // 00484811 push 0x7FAA04
    c.ecx = c.esp + 0x14u;  // 00484816 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, 0x1u);  // 0048481A mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0011EB50, 0x00484827);  // 00484822 call 0x0011EB50
    Push(c, c.ebp);  // 00484827 push ebp
    c.ecx = c.esp + 0x20u;  // 00484828 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0048482C push ecx
    c.eax = 0xD786B4Cu;  // 0048482D mov eax, 0xD786B4C
    Push(c, c.eax);  // 00484832 push eax
    c.edx = c.esp + 0x1Cu;  // 00484833 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00484837 push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00484838 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011F5D0, 0x00484842);  // 0048483D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00484842 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00484845 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00484849 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x00484853);  // 0048484E call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00484853 mov eax, [esp+0x24]
    c.ecx = 0u;  // 00484857 xor ecx, ecx
    c.esi = 0u;  // 00484859 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0048485D setnle cl
    if (c.ecx == c.ebp) goto loc_004848A5;  // 00484862 jz 0x004848A5
loc_00484864:
    if (c.esi < c.eax) {  // 00484866 jnb 0x00484871
        c.eax = R32(c.esp + 0x1Cu);  // 00484868 mov eax, [esp+0x1C]
        c.eax = c.eax + c.esi * 4;  // 0048486C lea eax, [eax+esi*4]
        goto loc_00484889;  // 0048486F jmp 0x00484889
    }
    c.eax = c.esi + 0x1u;  // 00484871 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00484874 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00484877 push ecx
    Push(c, c.eax);  // 00484878 push eax
    c.ecx = c.esp + 0x24u;  // 00484879 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00484882);  // 0048487D call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00484882 mov edx, [esp+0x1C]
    c.eax = c.edx + c.esi * 4;  // 00484886 lea eax, [edx+esi*4]
loc_00484889:
    c.eax = R32(c.eax);  // 00484889 mov eax, [eax]
    Push(c, c.eax);  // 0048488B push eax
    CallAt(c, R32(0x922568u), 0x00484892);  // 0048488C call [0x00922568]
    c.eax = R32(c.esp + 0x28u);  // 00484892 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00484896 add esp, 0x04
    c.esi = c.esi + 1u;  // 00484899 inc esi
    c.ecx = 0u;  // 0048489A xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0048489E setl cl
    if (c.ecx != c.ebp) goto loc_00484864;  // 004848A3 jnz 0x00484864
loc_004848A5:
    Push(c, 0x7FA9F0u);  // 004848A5 push 0x7FA9F0
    c.ecx = c.esp + 0x14u;  // 004848AA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004848B3);  // 004848AE call 0x0011EB50
    Push(c, c.ebp);  // 004848B3 push ebp
    Push(c, c.ebp);  // 004848B4 push ebp
    Push(c, c.ebp);  // 004848B5 push ebp
    c.eax = c.esp + 0x1Cu;  // 004848B6 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004848BA push 0xD786B4C
    Push(c, c.eax);  // 004848BF push eax
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 004848C0 mov byte ptr [esp+0x44], 0x03
    CallAt(c, R32(0x9221C4u), 0x004848CB);  // 004848C5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004848CB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004848CE lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 004848D2 mov ebx, eax
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004848D4 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x004848DE);  // 004848D9 call 0x0011D640
    Push(c, 0x7FA9E8u);  // 004848DE push 0x7FA9E8
    c.ecx = c.esp + 0x14u;  // 004848E3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004848EC);  // 004848E7 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 004848EC mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x30u, uint8_t(0x4u));  // 004848F2 mov byte ptr [esp+0x30], 0x04
    if (ua != ub) {  // 004848F7 jz 0x004848FE
        c.eax = c.eax + 0x6u;  // 004848F9 add eax, 0x06
        goto loc_00484900;  // 004848FC jmp 0x00484900
    }
    c.eax = 0u;  // 004848FE xor eax, eax
loc_00484900:
    Push(c, c.ebp);  // 00484900 push ebp
    Push(c, c.ebp);  // 00484901 push ebp
    Push(c, c.ebp);  // 00484902 push ebp
    Push(c, 0x479FFE2Fu);  // 00484903 push 0x479FFE2F
    Push(c, c.eax);  // 00484908 push eax
    CallAt(c, R32(0x922A30u), 0x0048490F);  // 00484909 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 0048490F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00484912 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00484916 mov [esp+0x18], eax
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0048491A mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x00484924);  // 0048491F call 0x0011D640
    c.eax = R32(0x921D04u);  // 00484924 mov eax, [0x00921D04]
    if (c.eax != c.ebp) {  // 0048492B jz 0x00484932
        c.ecx = c.eax + 0x4u;  // 0048492D lea ecx, [eax+0x04]
        goto loc_00484934;  // 00484930 jmp 0x00484934
    }
    c.ecx = 0u;  // 00484932 xor ecx, ecx
loc_00484934:
    c.eax = 0x479FFE2Fu;  // 00484934 mov eax, 0x479FFE2F
    Push(c, c.eax);  // 00484939 push eax
    Push(c, c.ecx);  // 0048493A push ecx
    c.ecx = R32(c.ecx);  // 0048493B mov ecx, [ecx]
    c.eax = c.esp;  // 0048493D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048493F mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00484943 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0048494A);  // 00484945 call 0x0011E570
    c.eax = R32(0x921D04u);  // 0048494A mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0048494F add esp, 0x08
    if (c.eax != c.ebp) {  // 00484954 jz 0x0048495B
        c.ecx = c.eax + 0x4u;  // 00484956 lea ecx, [eax+0x04]
        goto loc_0048495D;  // 00484959 jmp 0x0048495D
    }
    c.ecx = 0u;  // 0048495B xor ecx, ecx
loc_0048495D:
    c.edx = R32(c.ecx);  // 0048495D mov edx, [ecx]
    c.eax = 0x89CBC466u;  // 0048495F mov eax, 0x89CBC466
    Push(c, c.eax);  // 00484964 push eax
    Push(c, c.ecx);  // 00484965 push ecx
    c.eax = c.esp;  // 00484966 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00484968 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0048496C mov [eax], edx
    CallAt(c, 0x0011E570, 0x00484973);  // 0048496E call 0x0011E570
    c.eax = R32(0x921D04u);  // 00484973 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00484978 add esp, 0x08
    if (c.eax != c.ebp) {  // 0048497D jz 0x00484984
        c.eax = c.eax + 0x4u;  // 0048497F add eax, 0x04
        goto loc_00484986;  // 00484982 jmp 0x00484986
    }
    c.eax = 0u;  // 00484984 xor eax, eax
loc_00484986:
    c.esi = R32(c.eax);  // 00484986 mov esi, [eax]
    Push(c, 0xCu);  // 00484988 push 0x0C
    CallAt(c, R32(0x922928u), 0x00484990);  // 0048498A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00484990 add esp, 0x04
    if (c.eax != c.ebp) {  // 00484995 jz 0x004849A9
        W32(c.eax, 0x7F5BA0u);  // 00484997 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x480850u);  // 0048499D mov dword ptr [eax+0x04], 0x480850
        W32(c.eax + 0x8u, c.esi);  // 004849A4 mov [eax+0x08], esi
        goto loc_004849AB;  // 004849A7 jmp 0x004849AB
    }
    c.eax = 0u;  // 004849A9 xor eax, eax
loc_004849AB:
    Push(c, c.ebp);  // 004849AB push ebp
    Push(c, c.eax);  // 004849AC push eax
    Push(c, c.esi);  // 004849AD push esi
    Push(c, c.ebp);  // 004849AE push ebp
    Push(c, c.ebp);  // 004849AF push ebp
    Push(c, c.ebp);  // 004849B0 push ebp
    CallAt(c, R32(0x92216Cu), 0x004849B7);  // 004849B1 call [0x0092216C]
    Push(c, 0x40000000u);  // 004849B7 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004849C1);  // 004849BC call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 004849C1 add esp, 0x18
    c.ecx = c.esp;  // 004849C4 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004849C6 mov [esp+0x18], esp
    Push(c, 0x7FA4C4u);  // 004849CA push 0x7FA4C4
    CallAt(c, 0x0011EB50, 0x004849D4);  // 004849CF call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 004849D4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004849D8 push eax
    CallAt(c, 0x0047CCC0, 0x004849DE);  // 004849D9 call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 004849DE add esp, 0x08
    Push(c, 0x7FA9D4u);  // 004849E1 push 0x7FA9D4
    c.ecx = c.esp + 0x14u;  // 004849E6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004849EF);  // 004849EA call 0x0011EB50
    Push(c, c.ebp);  // 004849EF push ebp
    Push(c, c.ebp);  // 004849F0 push ebp
    Push(c, c.ebp);  // 004849F1 push ebp
    c.ecx = c.esp + 0x1Cu;  // 004849F2 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004849F6 push 0xD786B4C
    Push(c, c.ecx);  // 004849FB push ecx
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 004849FC mov byte ptr [esp+0x44], 0x05
    CallAt(c, R32(0x9221C4u), 0x00484A07);  // 00484A01 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00484A07 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00484A0A lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00484A0E mov edi, eax
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00484A10 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x00484A1A);  // 00484A15 call 0x0011D640
    Push(c, 0x18u);  // 00484A1A push 0x18
    CallAt(c, R32(0x922928u), 0x00484A22);  // 00484A1C call [0x00922928]
    c.esi = R32(c.esp + 0x18u);  // 00484A22 mov esi, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00484A26 add esp, 0x04
    if (c.eax != c.ebp) {  // 00484A2B jz 0x00484A54
        W32(c.eax, 0x7F4A4Cu);  // 00484A2D mov dword ptr [eax], 0x7F4A4C
        W32(c.eax + 0x4u, 0x46C200u);  // 00484A33 mov dword ptr [eax+0x04], 0x46C200
        W32(c.eax + 0x8u, c.esi);  // 00484A3A mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00484A3D mov [eax+0x0C], edi
        c.edx = R32(0x922EA4u);  // 00484A40 mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 00484A46 mov [eax+0x10], edx
        c.ecx = R32(0x922EA4u);  // 00484A49 mov ecx, [0x00922EA4]
        W32(c.eax + 0x14u, c.ecx);  // 00484A4F mov [eax+0x14], ecx
        goto loc_00484A56;  // 00484A52 jmp 0x00484A56
    }
    c.eax = 0u;  // 00484A54 xor eax, eax
loc_00484A56:
    Push(c, c.ebp);  // 00484A56 push ebp
    Push(c, c.eax);  // 00484A57 push eax
    Push(c, c.esi);  // 00484A58 push esi
    Push(c, c.ebp);  // 00484A59 push ebp
    Push(c, c.ebp);  // 00484A5A push ebp
    Push(c, c.ebp);  // 00484A5B push ebp
    CallAt(c, R32(0x92216Cu), 0x00484A62);  // 00484A5C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00484A62 add esp, 0x18
    c.eax = 0x6CA860CFu;  // 00484A65 mov eax, 0x6CA860CF
    Push(c, c.eax);  // 00484A6A push eax
    Push(c, c.ecx);  // 00484A6B push ecx
    c.eax = c.esp;  // 00484A6C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00484A6E mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00484A72 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00484A79);  // 00484A74 call 0x0011E570
    Push(c, c.ebx);  // 00484A79 push ebx
    CallAt(c, R32(0x922540u), 0x00484A80);  // 00484A7A call [0x00922540]
    c.eax = R32(c.esp + 0x30u);  // 00484A80 mov eax, [esp+0x30]
    c.ecx = 0u;  // 00484A84 xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 00484A86 add esp, 0x0C
    c.esi = 0u;  // 00484A89 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00484A8D setnle cl
    if (c.ecx == c.ebp) goto loc_00484ACC;  // 00484A92 jz 0x00484ACC
loc_00484A94:
    if (c.esi >= c.eax) {  // 00484A96 jb 0x00484AA9
        c.eax = c.esi + 0x1u;  // 00484A98 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00484A9B lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00484A9E push ecx
        Push(c, c.eax);  // 00484A9F push eax
        c.ecx = c.esp + 0x24u;  // 00484AA0 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00484AA9);  // 00484AA4 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x1Cu);  // 00484AA9 mov edx, [esp+0x1C]
    c.eax = c.edx + c.esi * 4;  // 00484AAD lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00484AB0 mov eax, [eax]
    Push(c, c.eax);  // 00484AB2 push eax
    CallAt(c, R32(0x922564u), 0x00484AB9);  // 00484AB3 call [0x00922564]
    c.eax = R32(c.esp + 0x28u);  // 00484AB9 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00484ABD add esp, 0x04
    c.esi = c.esi + 1u;  // 00484AC0 inc esi
    c.ecx = 0u;  // 00484AC1 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00484AC5 setl cl
    if (c.ecx != c.ebp) goto loc_00484A94;  // 00484ACA jnz 0x00484A94
loc_00484ACC:
    Push(c, 0x7FA9C4u);  // 00484ACC push 0x7FA9C4
    c.ecx = c.esp + 0x18u;  // 00484AD1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00484ADA);  // 00484AD5 call 0x0011EB50
    c.ecx = R32(0x921D1Cu);  // 00484ADA mov ecx, [0x00921D1C]
    Push(c, c.ebp);  // 00484AE0 push ebp
    Push(c, c.ebp);  // 00484AE1 push ebp
    Push(c, c.ebp);  // 00484AE2 push ebp
    c.eax = c.esp + 0x20u;  // 00484AE3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00484AE7 push eax
    Push(c, c.ecx);  // 00484AE8 push ecx
    W8(c.esp + 0x44u, uint8_t(0x6u));  // 00484AE9 mov byte ptr [esp+0x44], 0x06
    CallAt(c, R32(0x9221DCu), 0x00484AF4);  // 00484AEE call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00484AF4 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00484AF7 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00484AFB mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x00484B05);  // 00484B00 call 0x0011D640
    c.edx = R32(c.esp + 0x18u);  // 00484B05 mov edx, [esp+0x18]
    Push(c, c.ebp);  // 00484B09 push ebp
    Push(c, 0xBADB0E8Cu);  // 00484B0A push 0xBADB0E8C
    Push(c, c.edx);  // 00484B0F push edx
    CallAt(c, R32(0x922A34u), 0x00484B16);  // 00484B10 call [0x00922A34]
    c.eax = R32(0x921D04u);  // 00484B16 mov eax, [0x00921D04]
    c.esp = c.esp + 0xCu;  // 00484B1B add esp, 0x0C
    if (c.eax != c.ebp) {  // 00484B20 jz 0x00484B27
        c.ecx = c.eax + 0x4u;  // 00484B22 lea ecx, [eax+0x04]
        goto loc_00484B29;  // 00484B25 jmp 0x00484B29
    }
    c.ecx = 0u;  // 00484B27 xor ecx, ecx
loc_00484B29:
    c.eax = 0xBADB0E8Cu;  // 00484B29 mov eax, 0xBADB0E8C
    Push(c, c.eax);  // 00484B2E push eax
    Push(c, c.ecx);  // 00484B2F push ecx
    c.ecx = R32(c.ecx);  // 00484B30 mov ecx, [ecx]
    c.eax = c.esp;  // 00484B32 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00484B34 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00484B38 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00484B3F);  // 00484B3A call 0x0011E570
    c.eax = R32(c.esp + 0x24u);  // 00484B3F mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00484B43 add esp, 0x08
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00484B48 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 00484B50 jz 0x00484B5B
        Push(c, c.eax);  // 00484B52 push eax
        CallAt(c, 0x002F5E10, 0x00484B58);  // 00484B53 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00484B58 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 00484B5B mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 00484B5F pop edi
    c.esi = Pop(c);  // 00484B60 pop esi
    c.ebp = Pop(c);  // 00484B61 pop ebp
    W32(c.fs_base, c.ecx);  // 00484B62 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00484B69 pop ebx
    c.esp = c.esp + 0x24u;  // 00484B6A add esp, 0x24
    return Ret(c);  // 00484B6D ret
}

// BroLvl_oran_EndOn_HashScriptString_event3_table_enemy (00484C30): calls the script interface's Scr_EndOn, Scr_HashScriptString, the script interface's Scr_EndOn, the script interface's GScr_GetEntArray ("event3_table_enemy_"), the script interface's GScr_GetNode ("targetname", "node_event3_table_enemy_"), the script interface's GScr_GetNode ("targetname", "event3_table_enemy_", "_cover"), Scr_HashScriptString, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_SetSightFlags, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_SetGoalPosFromNode; in an SEH frame, its script strings released
void BroLvl_oran_EndOn_HashScriptString_event3_table_enemy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00484C30 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00484C36 push 0xFFFFFFFF
    Push(c, 0x340FDAu);  // 00484C38 push 0x340FDA
    Push(c, c.eax);  // 00484C3D push eax
    c.eax = R32(0x921D04u);  // 00484C3E mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 00484C43 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00484C4A sub esp, 0x20
    ua = c.eax;
    Push(c, c.ebx);  // 00484C4F push ebx
    Push(c, c.esi);  // 00484C50 push esi
    Push(c, c.edi);  // 00484C51 push edi
    if (ua != 0) {  // 00484C52 jz 0x00484C59
        c.eax = c.eax + 0x4u;  // 00484C54 add eax, 0x04
        goto loc_00484C5B;  // 00484C57 jmp 0x00484C5B
    }
    c.eax = 0u;  // 00484C59 xor eax, eax
loc_00484C5B:
    c.eax = R32(c.eax);  // 00484C5B mov eax, [eax]
    Push(c, 0xE92ADFF1u);  // 00484C5D push 0xE92ADFF1
    Push(c, c.eax);  // 00484C62 push eax
    CallAt(c, R32(0x922188u), 0x00484C69);  // 00484C63 call [0x00922188]
    c.esi = R32(c.esp + 0x48u);  // 00484C69 mov esi, [esp+0x48]
    Push(c, c.esi);  // 00484C6D push esi
    c.eax = c.esp + 0x20u;  // 00484C6E lea eax, [esp+0x20]
    Push(c, 0x7FAA80u);  // 00484C72 push 0x7FAA80
    Push(c, c.eax);  // 00484C77 push eax
    CallAt(c, 0x0011A7D0, 0x00484C7D);  // 00484C78 call 0x0011A7D0
    Push(c, c.eax);  // 00484C7D push eax
    c.ecx = c.esp + 0x34u;  // 00484C7E lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00484C82 push ecx
    W32(c.esp + 0x50u, 0x0u);  // 00484C83 mov dword ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D8B0, 0x00484C90);  // 00484C8B call 0x0011D8B0
    c.edi = c.edi | 0xFFFFFFFFu;  // 00484C90 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 00484C93 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 00484C96 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.edi);  // 00484C9A mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x00484CA3);  // 00484C9E call 0x0011D640
    c.edx = R32(c.esp + 0x1Cu);  // 00484CA3 mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x3Cu);  // 00484CA7 mov eax, [esp+0x3C]
    Push(c, c.edx);  // 00484CAB push edx
    Push(c, c.eax);  // 00484CAC push eax
    CallAt(c, R32(0x922188u), 0x00484CB3);  // 00484CAD call [0x00922188]
    Push(c, c.esi);  // 00484CB3 push esi
    c.ecx = c.esp + 0x20u;  // 00484CB4 lea ecx, [esp+0x20]
    Push(c, 0x7FAA6Cu);  // 00484CB8 push 0x7FAA6C
    Push(c, c.ecx);  // 00484CBD push ecx
    CallAt(c, 0x0011A7D0, 0x00484CC3);  // 00484CBE call 0x0011A7D0
    Push(c, 0x0u);  // 00484CC3 push 0x00
    Push(c, 0x0u);  // 00484CC5 push 0x00
    Push(c, 0x0u);  // 00484CC7 push 0x00
    Push(c, 0xD786B4Cu);  // 00484CC9 push 0xD786B4C
    Push(c, c.eax);  // 00484CCE push eax
    W32(c.esp + 0x5Cu, 0x1u);  // 00484CCF mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00484CDD);  // 00484CD7 call [0x009221C4]
    c.esp = c.esp + 0x28u;  // 00484CDD add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 00484CE0 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.eax);  // 00484CE4 mov [esp+0x28], eax
    W32(c.esp + 0x34u, c.edi);  // 00484CE8 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x00484CF1);  // 00484CEC call 0x0011D640
    Push(c, 0x82DDA8u);  // 00484CF1 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00484CF6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00484CFF);  // 00484CFA call 0x0011EB50
    Push(c, c.esi);  // 00484CFF push esi
    c.edx = c.esp + 0x24u;  // 00484D00 lea edx, [esp+0x24]
    Push(c, 0x7FAA50u);  // 00484D04 push 0x7FAA50
    c.ebx = 0x2u;  // 00484D09 mov ebx, 0x02
    Push(c, c.edx);  // 00484D0E push edx
    W32(c.esp + 0x40u, c.ebx);  // 00484D0F mov [esp+0x40], ebx
    CallAt(c, 0x0011A7D0, 0x00484D18);  // 00484D13 call 0x0011A7D0
    Push(c, 0x0u);  // 00484D18 push 0x00
    Push(c, 0x0u);  // 00484D1A push 0x00
    c.ecx = c.esp + 0x24u;  // 00484D1C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00484D20 push ecx
    Push(c, c.eax);  // 00484D21 push eax
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 00484D22 mov byte ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221CCu), 0x00484D2D);  // 00484D27 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 00484D2D add esp, 0x1C
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 00484D32 mov [esp+0x14], eax
    if (ua == ub) {  // 00484D36 jnz 0x00484D40
        W32(c.esp + 0x14u, 0x0u);  // 00484D38 mov dword ptr [esp+0x14], 0x00
    }
    c.ecx = c.esp + 0x20u;  // 00484D40 lea ecx, [esp+0x20]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00484D44 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00484D4D);  // 00484D48 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00484D4D lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.edi);  // 00484D51 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x00484D5A);  // 00484D55 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00484D5A push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00484D5F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00484D68);  // 00484D63 call 0x0011EB50
    Push(c, c.esi);  // 00484D68 push esi
    c.edx = c.esp + 0x28u;  // 00484D69 lea edx, [esp+0x28]
    Push(c, 0x7FAA6Cu);  // 00484D6D push 0x7FAA6C
    Push(c, c.edx);  // 00484D72 push edx
    W32(c.esp + 0x40u, 0x4u);  // 00484D73 mov dword ptr [esp+0x40], 0x04
    CallAt(c, 0x0011A7D0, 0x00484D80);  // 00484D7B call 0x0011A7D0
    Push(c, 0x7FAA48u);  // 00484D80 push 0x7FAA48
    Push(c, c.eax);  // 00484D85 push eax
    c.eax = c.esp + 0x34u;  // 00484D86 lea eax, [esp+0x34]
    SetLow8(c.ebx, 0x5u);  // 00484D8A mov bl, 0x05
    Push(c, c.eax);  // 00484D8C push eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00484D8D mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011EEC0, 0x00484D96);  // 00484D91 call 0x0011EEC0
    Push(c, 0x0u);  // 00484D96 push 0x00
    Push(c, 0x0u);  // 00484D98 push 0x00
    c.ecx = c.esp + 0x30u;  // 00484D9A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00484D9E push ecx
    Push(c, c.eax);  // 00484D9F push eax
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 00484DA0 mov byte ptr [esp+0x5C], 0x06
    CallAt(c, R32(0x9221CCu), 0x00484DAB);  // 00484DA5 call [0x009221CC]
    c.esp = c.esp + 0x28u;  // 00484DAB add esp, 0x28
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 00484DB0 mov [esp+0x18], eax
    if (ua == ub) {  // 00484DB4 jnz 0x00484DBE
        W32(c.esp + 0x18u, 0x0u);  // 00484DB6 mov dword ptr [esp+0x18], 0x00
    }
    c.ecx = c.esp + 0x20u;  // 00484DBE lea ecx, [esp+0x20]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00484DC2 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00484DCB);  // 00484DC6 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00484DCB lea ecx, [esp+0x24]
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 00484DCF mov byte ptr [esp+0x34], 0x04
    CallAt(c, 0x0011D640, 0x00484DD9);  // 00484DD4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00484DD9 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.edi);  // 00484DDD mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x00484DE6);  // 00484DE1 call 0x0011D640
    Push(c, c.esi);  // 00484DE6 push esi
    c.edx = c.esp + 0x28u;  // 00484DE7 lea edx, [esp+0x28]
    Push(c, 0x7FAA3Cu);  // 00484DEB push 0x7FAA3C
    Push(c, c.edx);  // 00484DF0 push edx
    CallAt(c, 0x0011A7D0, 0x00484DF6);  // 00484DF1 call 0x0011A7D0
    Push(c, c.eax);  // 00484DF6 push eax
    c.eax = c.esp + 0x1Cu;  // 00484DF7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00484DFB push eax
    W32(c.esp + 0x48u, 0x7u);  // 00484DFC mov dword ptr [esp+0x48], 0x07
    CallAt(c, 0x0011D8B0, 0x00484E09);  // 00484E04 call 0x0011D8B0
    c.esp = c.esp + 0x14u;  // 00484E09 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 00484E0C lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.edi);  // 00484E10 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x00484E19);  // 00484E14 call 0x0011D640
    c.ebx = 0x483440u;  // 00484E19 mov ebx, 0x483440
    c.edi = c.edi;  // 00484E1E mov edi, edi
loc_00484E20:
    c.edi = R32(c.esp + 0x28u);  // 00484E20 mov edi, [esp+0x28]
    Push(c, c.edi);  // 00484E24 push edi
    CallAt(c, 0x0011DB20, 0x00484E2A);  // 00484E25 call 0x0011DB20
    c.esi = c.eax;  // 00484E2A mov esi, eax
    c.esp = c.esp + 0x4u;  // 00484E2C add esp, 0x04
    if (c.esi == 0) {  // 00484E31 jnz 0x00484E38
        c.esi = 0x922E94u;  // 00484E33 mov esi, 0x922E94
    }
    Push(c, 0xB9F3D493u);  // 00484E38 push 0xB9F3D493
    c.ecx = c.esi;  // 00484E3D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00484E44);  // 00484E3F call 0x0011DB70
    if (c.eax == 0) {  // 00484E46 jnz 0x00484E63
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00484E48 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x24u, uint8_t((c.ecx & 0xFF)));  // 00484E4E mov byte ptr [esp+0x24], cl
        c.edx = R32(c.esp + 0x24u);  // 00484E52 mov edx, [esp+0x24]
        Push(c, c.edx);  // 00484E56 push edx
        Push(c, 0xB9F3D493u);  // 00484E57 push 0xB9F3D493
        c.ecx = c.esi;  // 00484E5C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00484E63);  // 00484E5E call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00484F64;  // 00484E66 jnz 0x00484F64
    c.eax = R32(c.esp + 0x3Cu);  // 00484E6C mov eax, [esp+0x3C]
    Push(c, 0x0u);  // 00484E70 push 0x00
    Push(c, c.eax);  // 00484E72 push eax
    CallAt(c, R32(0x922520u), 0x00484E79);  // 00484E73 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00484E79 add esp, 0x08
    Push(c, 0x7F6000u);  // 00484E7C push 0x7F6000
    Push(c, c.ecx);  // 00484E81 push ecx
    c.esi = c.eax;  // 00484E82 mov esi, eax
    c.eax = c.esp;  // 00484E84 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00484E86 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00484E8A mov [eax], esi
    CallAt(c, 0x0011E750, 0x00484E91);  // 00484E8C call 0x0011E750
    Push(c, 0x0u);  // 00484E91 push 0x00
    Push(c, 0x1u);  // 00484E93 push 0x01
    Push(c, 0x1u);  // 00484E95 push 0x01
    Push(c, c.esi);  // 00484E97 push esi
    CallAt(c, R32(0x9223A0u), 0x00484E9E);  // 00484E98 call [0x009223A0]
    Push(c, 0x1Cu);  // 00484E9E push 0x1C
    CallAt(c, R32(0x922928u), 0x00484EA6);  // 00484EA0 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00484EA6 add esp, 0x1C
    if (c.eax != 0) {  // 00484EAB jz 0x00484ED0
        c.ecx = R32(c.esp + 0x14u);  // 00484EAD mov ecx, [esp+0x14]
        W32(c.eax, 0x7F8F4Cu);  // 00484EB1 mov dword ptr [eax], 0x7F8F4C
        W32(c.eax + 0x4u, c.ebx);  // 00484EB7 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 00484EBA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00484EBD mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edi);  // 00484EC0 mov [eax+0x10], edi
        W8(c.eax + 0x14u, uint8_t(0x0u));  // 00484EC3 mov byte ptr [eax+0x14], 0x00
        c.edx = R32(c.esp + 0xCu);  // 00484EC7 mov edx, [esp+0x0C]
        W32(c.eax + 0x18u, c.edx);  // 00484ECB mov [eax+0x18], edx
        goto loc_00484ED2;  // 00484ECE jmp 0x00484ED2
    }
    c.eax = 0u;  // 00484ED0 xor eax, eax
loc_00484ED2:
    Push(c, 0x0u);  // 00484ED2 push 0x00
    Push(c, c.eax);  // 00484ED4 push eax
    Push(c, c.esi);  // 00484ED5 push esi
    Push(c, 0x0u);  // 00484ED6 push 0x00
    Push(c, 0x0u);  // 00484ED8 push 0x00
    Push(c, 0x0u);  // 00484EDA push 0x00
    CallAt(c, R32(0x92216Cu), 0x00484EE2);  // 00484EDC call [0x0092216C]
    c.eax = R32(0x921D04u);  // 00484EE2 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 00484EE7 add esp, 0x18
    if (c.eax != 0) {  // 00484EEC jz 0x00484EF3
        c.eax = c.eax + 0x4u;  // 00484EEE add eax, 0x04
        goto loc_00484EF5;  // 00484EF1 jmp 0x00484EF5
    }
    c.eax = 0u;  // 00484EF3 xor eax, eax
loc_00484EF5:
    c.edi = R32(c.eax);  // 00484EF5 mov edi, [eax]
    Push(c, 0x14u);  // 00484EF7 push 0x14
    CallAt(c, R32(0x922928u), 0x00484EFF);  // 00484EF9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00484EFF add esp, 0x04
    if (c.eax != 0) {  // 00484F04 jz 0x00484F22
        W32(c.eax, 0x7F4A88u);  // 00484F06 mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x46D360u);  // 00484F0C mov dword ptr [eax+0x04], 0x46D360
        W32(c.eax + 0x8u, c.edi);  // 00484F13 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00484F16 mov [eax+0x0C], esi
        c.ecx = R32(c.esp + 0xCu);  // 00484F19 mov ecx, [esp+0x0C]
        W32(c.eax + 0x10u, c.ecx);  // 00484F1D mov [eax+0x10], ecx
        goto loc_00484F24;  // 00484F20 jmp 0x00484F24
    }
    c.eax = 0u;  // 00484F22 xor eax, eax
loc_00484F24:
    Push(c, 0x0u);  // 00484F24 push 0x00
    Push(c, c.eax);  // 00484F26 push eax
    Push(c, c.edi);  // 00484F27 push edi
    Push(c, 0x0u);  // 00484F28 push 0x00
    Push(c, 0x0u);  // 00484F2A push 0x00
    Push(c, 0x0u);  // 00484F2C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00484F34);  // 00484F2E call [0x0092216C]
    c.eax = R32(0x921D04u);  // 00484F34 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 00484F39 add esp, 0x18
    if (c.eax != 0) {  // 00484F3E jz 0x00484F45
        c.eax = c.eax + 0x4u;  // 00484F40 add eax, 0x04
        goto loc_00484F47;  // 00484F43 jmp 0x00484F47
    }
    c.eax = 0u;  // 00484F45 xor eax, eax
loc_00484F47:
    c.edx = R32(c.esp + 0xCu);  // 00484F47 mov edx, [esp+0x0C]
    c.eax = R32(c.eax);  // 00484F4B mov eax, [eax]
    Push(c, c.edx);  // 00484F4D push edx
    Push(c, c.ecx);  // 00484F4E push ecx
    c.ecx = c.esp;  // 00484F4F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00484F51 mov [esp+0x28], esp
    W32(c.ecx, c.eax);  // 00484F55 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x00484F5C);  // 00484F57 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00484F5C add esp, 0x08
    goto loc_00484E20;  // 00484F5F jmp 0x00484E20
loc_00484F64:
    c.edx = R32(c.esp + 0x3Cu);  // 00484F64 mov edx, [esp+0x3C]
    c.ecx = c.esp + 0x18u;  // 00484F68 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00484F6C push ecx
    Push(c, c.edx);  // 00484F6D push edx
    CallAt(c, R32(0x922688u), 0x00484F74);  // 00484F6E call [0x00922688]
    c.ecx = R32(c.esp + 0x34u);  // 00484F74 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00484F78 add esp, 0x08
    c.edi = Pop(c);  // 00484F7B pop edi
    c.esi = Pop(c);  // 00484F7C pop esi
    W32(c.fs_base, c.ecx);  // 00484F7D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00484F84 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00484F85 add esp, 0x2C
    return Ret(c);  // 00484F88 ret
}

// BroLvl_oran_Event4PlaneBuzzSpawn (00490000): calls Scr_Wait, the script interface's GScr_GetVehicleNode ("targetname", "event4_spit_buzz"), the script interface's GScr_GetVehicleNode ("targetname", "event4_stuka_buzz"), BroLvl_oran_Call48E320_A ("spitfire"), BroLvl_oran_Call48E320_A ("stuka"), the script interface's GScr_GetEntArray ("trigger_event4_plane_buzz_cover"), Scr_WaitTill, Scr_Wait, the script interface's GScr_GetEntArray ("event4_buzz_target"), the script interface's GScr_FindZone ("oran_Vehicles", "stuka_d"), the script interface's GScr_SetModel, the script interface's GScr_PlaySound ("Vehicle_Explode"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage; sets to 1 the byte +0x60 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_Event4PlaneBuzzSpawn(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00490000 push 0xFFFFFFFF
    Push(c, 0x341827u);  // 00490002 push 0x341827
    c.eax = R32(c.fs_base);  // 00490007 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0049000D push eax
    W32(c.fs_base, c.esp);  // 0049000E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00490015 sub esp, 0x38
    Push(c, c.ebx);  // 00490018 push ebx
    Push(c, c.ebp);  // 00490019 push ebp
    Push(c, c.esi);  // 0049001A push esi
    Push(c, c.edi);  // 0049001B push edi
    Push(c, 0x3F800000u);  // 0049001C push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00490026);  // 00490021 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00490026 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00490029 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0049002E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00490037);  // 00490032 call 0x0011EB50
    Push(c, 0x7FADCCu);  // 00490037 push 0x7FADCC
    c.ecx = c.esp + 0x14u;  // 0049003C lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0x0u);  // 00490040 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011EB50, 0x0049004D);  // 00490048 call 0x0011EB50
    Push(c, 0x0u);  // 0049004D push 0x00
    Push(c, 0x0u);  // 0049004F push 0x00
    c.eax = c.esp + 0x1Cu;  // 00490051 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00490055 push eax
    c.ecx = c.esp + 0x1Cu;  // 00490056 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049005A push ecx
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 0049005B mov byte ptr [esp+0x60], 0x01
    CallAt(c, R32(0x9221D0u), 0x00490066);  // 00490060 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00490066 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00490069 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0049006D mov esi, eax
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 0049006F mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x00490079);  // 00490074 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 00490079 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 0049007C lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.edi);  // 00490080 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00490089);  // 00490084 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00490089 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0049008E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00490097);  // 00490092 call 0x0011EB50
    c.ebx = 0x2u;  // 00490097 mov ebx, 0x02
    Push(c, 0x7FADB8u);  // 0049009C push 0x7FADB8
    c.ecx = c.esp + 0x18u;  // 004900A1 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebx);  // 004900A5 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x004900AE);  // 004900A9 call 0x0011EB50
    Push(c, 0x0u);  // 004900AE push 0x00
    Push(c, 0x0u);  // 004900B0 push 0x00
    c.edx = c.esp + 0x18u;  // 004900B2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004900B6 push edx
    c.eax = c.esp + 0x20u;  // 004900B7 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004900BB push eax
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 004900BC mov byte ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221D0u), 0x004900C7);  // 004900C1 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004900C7 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004900CA lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 004900CE mov ebp, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004900D0 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004900D9);  // 004900D4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004900D9 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 004900DD mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x004900E6);  // 004900E1 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004900E6 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004900ED jz 0x004900F4
        c.ebx = c.eax + 0x4u;  // 004900EF lea ebx, [eax+0x04]
        goto loc_004900F6;  // 004900F2 jmp 0x004900F6
    }
    c.ebx = 0u;  // 004900F4 xor ebx, ebx
loc_004900F6:
    Push(c, c.ecx);  // 004900F6 push ecx
    c.eax = c.esp;  // 004900F7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004900F9 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004900FD push ecx
    W8(c.eax, uint8_t(0x1u));  // 004900FE mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 00490101 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00490103 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00490107 push ecx
    W32(c.esp + 0x20u, c.esp);  // 00490108 mov [esp+0x20], esp
    W32(c.eax, 0x0u);  // 0049010C mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00490112 mov eax, esp
    Push(c, c.esi);  // 00490114 push esi
    Push(c, c.ecx);  // 00490115 push ecx
    c.ecx = c.esp;  // 00490116 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00490118 mov [esp+0x28], esp
    Push(c, 0x7F9158u);  // 0049011C push 0x7F9158
    W8(c.eax, uint8_t(0x1u));  // 00490121 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00490129);  // 00490124 call 0x0011EB50
    Push(c, c.ecx);  // 00490129 push ecx
    c.ecx = R32(c.ebx);  // 0049012A mov ecx, [ebx]
    c.eax = c.esp;  // 0049012C mov eax, esp
    c.edx = c.esp + 0x2Cu;  // 0049012E lea edx, [esp+0x2C]
    W32(c.esp + 0x2Cu, c.esp);  // 00490132 mov [esp+0x2C], esp
    Push(c, c.edx);  // 00490136 push edx
    W32(c.eax, c.ecx);  // 00490137 mov [eax], ecx
    CallAt(c, 0x0048ECA0, 0x0049013E);  // 00490139 call 0x0048ECA0
    c.esi = R32(0x921D04u);  // 0049013E mov esi, [0x00921D04]
    c.esp = c.esp + 0x1Cu;  // 00490144 add esp, 0x1C
    if (c.esi != 0) {  // 00490149 jz 0x00490150
        c.esi = c.esi + 0x4u;  // 0049014B add esi, 0x04
        goto loc_00490152;  // 0049014E jmp 0x00490152
    }
    c.esi = 0u;  // 00490150 xor esi, esi
loc_00490152:
    Push(c, c.ecx);  // 00490152 push ecx
    c.eax = c.esp;  // 00490153 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00490155 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00490159 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0049015A mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0049015D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0049015F mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00490163 push ecx
    W32(c.esp + 0x20u, c.esp);  // 00490164 mov [esp+0x20], esp
    W32(c.eax, 0x0u);  // 00490168 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0049016E mov eax, esp
    Push(c, c.ebp);  // 00490170 push ebp
    Push(c, c.ecx);  // 00490171 push ecx
    c.ecx = c.esp;  // 00490172 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00490174 mov [esp+0x28], esp
    Push(c, 0x7F4970u);  // 00490178 push 0x7F4970
    W8(c.eax, uint8_t(0x1u));  // 0049017D mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00490185);  // 00490180 call 0x0011EB50
    Push(c, c.ecx);  // 00490185 push ecx
    c.ecx = R32(c.esi);  // 00490186 mov ecx, [esi]
    c.eax = c.esp;  // 00490188 mov eax, esp
    c.edx = c.esp + 0x2Cu;  // 0049018A lea edx, [esp+0x2C]
    W32(c.esp + 0x2Cu, c.esp);  // 0049018E mov [esp+0x2C], esp
    Push(c, c.edx);  // 00490192 push edx
    W32(c.eax, c.ecx);  // 00490193 mov [eax], ecx
    CallAt(c, 0x0048ECA0, 0x0049019A);  // 00490195 call 0x0048ECA0
    c.esp = c.esp + 0x1Cu;  // 0049019A add esp, 0x1C
    Push(c, 0x7FAD98u);  // 0049019D push 0x7FAD98
    c.ecx = c.esp + 0x18u;  // 004901A2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004901AB);  // 004901A6 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004901AB mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004901B0 push eax
    Push(c, c.ecx);  // 004901B1 push ecx
    W32(c.esp + 0x18u, c.esp);  // 004901B2 mov [esp+0x18], esp
    c.esi = c.esp;  // 004901B6 mov esi, esp
    Push(c, 0x0u);  // 004901B8 push 0x00
    Push(c, 0x0u);  // 004901BA push 0x00
    Push(c, 0x0u);  // 004901BC push 0x00
    c.eax = c.esp + 0x28u;  // 004901BE lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004901C2 push 0xD786B4C
    Push(c, c.eax);  // 004901C7 push eax
    W32(c.esp + 0x6Cu, 0x4u);  // 004901C8 mov dword ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x9221C4u), 0x004901D6);  // 004901D0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004901D6 add esp, 0x14
    W32(c.esi, c.eax);  // 004901D9 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004901E0);  // 004901DB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004901E0 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004901E3 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.edi);  // 004901E7 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x004901F0);  // 004901EB call 0x0011D640
    Push(c, 0x40000000u);  // 004901F0 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004901FA);  // 004901F5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004901FA add esp, 0x04
    Push(c, 0x7FACB4u);  // 004901FD push 0x7FACB4
    c.ecx = c.esp + 0x18u;  // 00490202 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0049020B);  // 00490206 call 0x0011EB50
    Push(c, 0x0u);  // 0049020B push 0x00
    Push(c, 0x0u);  // 0049020D push 0x00
    Push(c, 0x0u);  // 0049020F push 0x00
    c.ecx = c.esp + 0x20u;  // 00490211 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00490215 push 0xD786B4C
    Push(c, c.ecx);  // 0049021A push ecx
    W32(c.esp + 0x64u, 0x5u);  // 0049021B mov dword ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221C4u), 0x00490229);  // 00490223 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00490229 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0049022C lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00490230 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 00490232 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0049023B);  // 00490236 call 0x0011D640
    Push(c, 0x7F8DA8u);  // 0049023B push 0x7F8DA8
    c.ecx = c.esp + 0x14u;  // 00490240 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00490249);  // 00490244 call 0x0011EB50
    c.ebx = 0x6u;  // 00490249 mov ebx, 0x06
    Push(c, 0x7FA5E8u);  // 0049024E push 0x7FA5E8
    c.ecx = c.esp + 0x18u;  // 00490253 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebx);  // 00490257 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x00490260);  // 0049025B call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00490260 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00490264 push edx
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 00490265 mov byte ptr [esp+0x54], 0x07
    CallAt(c, R32(0x922494u), 0x00490270);  // 0049026A call [0x00922494]
    Push(c, c.eax);  // 00490270 push eax
    c.eax = c.esp + 0x1Cu;  // 00490271 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00490275 push eax
    Push(c, c.esi);  // 00490276 push esi
    CallAt(c, R32(0x922548u), 0x0049027D);  // 00490277 call [0x00922548]
    c.esp = c.esp + 0x10u;  // 0049027D add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00490280 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00490284 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x0049028D);  // 00490288 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0049028D lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 00490291 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0049029A);  // 00490295 call 0x0011D640
    Push(c, 0x7F8DECu);  // 0049029A push 0x7F8DEC
    c.ecx = c.esp + 0x18u;  // 0049029F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004902A8);  // 004902A3 call 0x0011EB50
    Push(c, 0x0u);  // 004902A8 push 0x00
    Push(c, 0x0u);  // 004902AA push 0x00
    Push(c, 0x0u);  // 004902AC push 0x00
    c.ecx = c.esp + 0x20u;  // 004902AE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004902B2 push ecx
    Push(c, c.esi);  // 004902B3 push esi
    W32(c.esp + 0x64u, 0x8u);  // 004902B4 mov dword ptr [esp+0x64], 0x08
    CallAt(c, R32(0x9221DCu), 0x004902C2);  // 004902BC call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004902C2 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004902C5 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.edi);  // 004902C9 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x004902D2);  // 004902CD call 0x0011D640
    c.edx = c.esp + 0x30u;  // 004902D2 lea edx, [esp+0x30]
    Push(c, c.esi);  // 004902D6 push esi
    Push(c, c.edx);  // 004902D7 push edx
    CallAt(c, R32(0x922B20u), 0x004902DE);  // 004902D8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004902DE mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 004902E0 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 004902E4 mov edx, [eax+0x04]
    Push(c, 0x47435000u);  // 004902E7 push 0x47435000
    c.ecx = c.esp + 0x24u;  // 004902EC lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004902F0 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 004902F1 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 004902F5 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 004902F8 push 0x40400000
    Push(c, 0x3E800000u);  // 004902FD push 0x3E800000
    W32(c.esp + 0x38u, c.eax);  // 00490302 mov [esp+0x38], eax
    CallAt(c, R32(0x922444u), 0x0049030C);  // 00490306 call [0x00922444]
    c.edx = c.esp + 0x54u;  // 0049030C lea edx, [esp+0x54]
    Push(c, c.esi);  // 00490310 push esi
    Push(c, c.edx);  // 00490311 push edx
    CallAt(c, R32(0x922B20u), 0x00490318);  // 00490312 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00490318 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0049031A mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049031E mov edx, [eax+0x04]
    Push(c, 0x42C80000u);  // 00490321 push 0x42C80000
    Push(c, 0x43480000u);  // 00490326 push 0x43480000
    W32(c.esp + 0x50u, c.edx);  // 0049032B mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0049032F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x4Cu;  // 00490332 lea ecx, [esp+0x4C]
    Push(c, 0x43750000u);  // 00490336 push 0x43750000
    Push(c, c.ecx);  // 0049033B push ecx
    W32(c.esp + 0x5Cu, c.eax);  // 0049033C mov [esp+0x5C], eax
    CallAt(c, R32(0x922428u), 0x00490346);  // 00490340 call [0x00922428]
    c.ecx = R32(c.esp + 0x78u);  // 00490346 mov ecx, [esp+0x78]
    c.esp = c.esp + 0x30u;  // 0049034A add esp, 0x30
    c.edi = Pop(c);  // 0049034D pop edi
    c.esi = Pop(c);  // 0049034E pop esi
    c.ebp = Pop(c);  // 0049034F pop ebp
    W32(c.fs_base, c.ecx);  // 00490350 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00490357 pop ebx
    c.esp = c.esp + 0x44u;  // 00490358 add esp, 0x44
    return Ret(c);  // 0049035B ret
}

// BroLvl_oran_SoldierOpenDoorQuiet (00490C40): calls ScrCall_ScrEnt_GetAnimname, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's ScrEnt_SetAnimname ("soldier"), BroLvl_oran_RunWithOneEntryArray, BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270, BroLvl_oran_RunWithOneEntryArray, Scr_StartThread_ent_str_f_f_ORAN, Scr_HashName ("open"), Scr_HashName ("single_anim"), Scr_WaitTillArgs, the script interface's Scr_QueueNotify, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's ScrEnt_SetAnimname, the script interface's Ent_RotateYaw, ScrCall_ScrEnt_GetTargetname, Scr_HashScriptString, PtrMap_Index_ORAN (2 times), the script interface's Ent_RotateYaw, ScrCall_ScrEnt_GetTargetname, Scr_HashScriptString, PtrMap_Index_ORAN (2 times), ScrWait_NotifyName ("rotatedone"), the script interface's GScr_ConnectPaths (2 times), ScrWait_NotifyName ("rotatedone") (2 times), the script interface's GScr_ConnectPaths (notify hashes 0xFFFFFFFF, 0x555635D6, 0x21C62BAD, 0x18AEB843, 0x3F800000); in an SEH frame, its script strings released
void BroLvl_oran_SoldierOpenDoorQuiet(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00490C40 push 0xFFFFFFFF
    Push(c, 0x3418DDu);  // 00490C42 push 0x3418DD
    c.eax = R32(c.fs_base);  // 00490C47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00490C4D push eax
    W32(c.fs_base, c.esp);  // 00490C4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00490C55 sub esp, 0x0C
    Push(c, c.ebx);  // 00490C58 push ebx
    Push(c, c.ebp);  // 00490C59 push ebp
    Push(c, c.esi);  // 00490C5A push esi
    Push(c, c.edi);  // 00490C5B push edi
    c.eax = c.esp + 0x10u;  // 00490C5C lea eax, [esp+0x10]
    Push(c, c.eax);  // 00490C60 push eax
    c.ecx = c.esp + 0x30u;  // 00490C61 lea ecx, [esp+0x30]
    CallAt(c, 0x0011A170, 0x00490C6A);  // 00490C65 call 0x0011A170
    c.esi = R32(c.esp + 0x2Cu);  // 00490C6A mov esi, [esp+0x2C]
    Push(c, c.eax);  // 00490C6E push eax
    Push(c, c.esi);  // 00490C6F push esi
    W32(c.esp + 0x2Cu, 0x0u);  // 00490C70 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011DB20, 0x00490C7D);  // 00490C78 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00490C7D add esp, 0x04
    if (c.eax == 0) {  // 00490C82 jnz 0x00490C89
        c.eax = 0x922E94u;  // 00490C84 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 00490C89 push 0x555635D6
    c.ecx = c.eax;  // 00490C8E mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00490C95);  // 00490C90 call 0x00458DA0
    c.ecx = c.eax;  // 00490C95 mov ecx, eax
    CallAt(c, 0x0011D600, 0x00490C9C);  // 00490C97 call 0x0011D600
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00490C9C or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 00490C9F lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 00490CA3 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x00490CAC);  // 00490CA7 call 0x0011D640
    Push(c, 0x7FA40Cu);  // 00490CAC push 0x7FA40C
    c.ecx = c.esp + 0x30u;  // 00490CB1 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x00490CBA);  // 00490CB5 call 0x0011EB50
    Push(c, c.ecx);  // 00490CBA push ecx
    c.edx = c.esp + 0x30u;  // 00490CBB lea edx, [esp+0x30]
    c.ecx = c.esp;  // 00490CBF mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00490CC1 mov [esp+0x14], esp
    Push(c, c.edx);  // 00490CC5 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 00490CC6 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D5E0, 0x00490CD3);  // 00490CCE call 0x0011D5E0
    Push(c, c.esi);  // 00490CD3 push esi
    CallAt(c, R32(0x922C44u), 0x00490CDA);  // 00490CD4 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00490CDA add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 00490CDD lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, c.ebx);  // 00490CE1 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x00490CEA);  // 00490CE5 call 0x0011D640
    Push(c, c.ecx);  // 00490CEA push ecx
    c.eax = c.esp;  // 00490CEB mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00490CED mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 00490CF1 mov [eax], esi
    CallAt(c, 0x00473870, 0x00490CF8);  // 00490CF3 call 0x00473870
    c.eax = R32(c.esp + 0x34u);  // 00490CF8 mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00490CFC add esp, 0x04
    Push(c, c.eax);  // 00490CFF push eax
    Push(c, c.ecx);  // 00490D00 push ecx
    c.ecx = c.esp;  // 00490D01 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00490D03 mov [esp+0x34], esp
    Push(c, 0x922E90u);  // 00490D07 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00490D11);  // 00490D0C call 0x0011D5E0
    c.eax = 0x21C62BADu;  // 00490D11 mov eax, 0x21C62BAD
    Push(c, c.eax);  // 00490D16 push eax
    Push(c, c.ecx);  // 00490D17 push ecx
    c.eax = c.esp;  // 00490D18 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00490D1A mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 00490D1E mov [eax], esi
    CallAt(c, 0x004735D0, 0x00490D25);  // 00490D20 call 0x004735D0
    c.esp = c.esp + 0xCu;  // 00490D25 add esp, 0x0C
    c.eax = c.esp;  // 00490D28 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00490D2A mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 00490D2E mov [eax], esi
    CallAt(c, 0x00473900, 0x00490D35);  // 00490D30 call 0x00473900
    c.esp = c.esp + 0x4u;  // 00490D35 add esp, 0x04
    c.ecx = c.esp + 0x30u;  // 00490D38 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00490D3C push ecx
    Push(c, 0x922E90u);  // 00490D3D push 0x922E90
    c.edx = c.esp + 0x34u;  // 00490D42 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00490D46 push edx
    Push(c, c.ecx);  // 00490D47 push ecx
    c.eax = c.esp;  // 00490D48 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00490D4A mov [esp+0x20], esp
    Push(c, 0x473500u);  // 00490D4E push 0x473500
    Push(c, 0x0u);  // 00490D53 push 0x00
    Push(c, 0x0u);  // 00490D55 push 0x00
    Push(c, 0x0u);  // 00490D57 push 0x00
    Push(c, 0x0u);  // 00490D59 push 0x00
    W32(c.esp + 0x50u, 0x21C62BADu);  // 00490D5B mov dword ptr [esp+0x50], 0x21C62BAD
    W32(c.eax, c.esi);  // 00490D63 mov [eax], esi
    CallAt(c, 0x004B05C0, 0x00490D6A);  // 00490D65 call 0x004B05C0
    c.esp = c.esp + 0x20u;  // 00490D6A add esp, 0x20
    c.eax = c.esp;  // 00490D6D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00490D6F mov [esp+0x30], esp
    Push(c, c.ecx);  // 00490D73 push ecx
    W32(c.eax, 0x0u);  // 00490D74 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00490D7A mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00490D7C mov [esp+0x34], esp
    W32(c.eax, 0x0u);  // 00490D80 mov dword ptr [eax], 0x00
    c.eax = c.esp + 0x18u;  // 00490D86 lea eax, [esp+0x18]
    Push(c, 0x834430u);  // 00490D8A push 0x834430
    Push(c, c.eax);  // 00490D8F push eax
    CallAt(c, 0x0011D890, 0x00490D95);  // 00490D90 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 00490D95 add esp, 0x08
    c.ecx = R32(c.eax);  // 00490D98 mov ecx, [eax]
    Push(c, c.ecx);  // 00490D9A push ecx
    c.edx = c.esp + 0x24u;  // 00490D9B lea edx, [esp+0x24]
    Push(c, 0x83CE88u);  // 00490D9F push 0x83CE88
    Push(c, c.edx);  // 00490DA4 push edx
    CallAt(c, 0x0011D890, 0x00490DAA);  // 00490DA5 call 0x0011D890
    c.eax = R32(c.eax);  // 00490DAA mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 00490DAC add esp, 0x08
    Push(c, c.eax);  // 00490DAF push eax
    Push(c, c.ecx);  // 00490DB0 push ecx
    c.eax = c.esp;  // 00490DB1 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00490DB3 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 00490DB7 mov [eax], esi
    CallAt(c, 0x0011E650, 0x00490DBE);  // 00490DB9 call 0x0011E650
    c.eax = R32(0x921D04u);  // 00490DBE mov eax, [0x00921D04]
    c.esp = c.esp + 0x14u;  // 00490DC3 add esp, 0x14
    if (c.eax != 0) {  // 00490DC8 jz 0x00490DCF
        c.eax = c.eax + 0x4u;  // 00490DCA add eax, 0x04
        goto loc_00490DD1;  // 00490DCD jmp 0x00490DD1
    }
    c.eax = 0u;  // 00490DCF xor eax, eax
loc_00490DD1:
    c.eax = R32(c.eax);  // 00490DD1 mov eax, [eax]
    Push(c, 0x18AEB843u);  // 00490DD3 push 0x18AEB843
    Push(c, c.eax);  // 00490DD8 push eax
    CallAt(c, R32(0x9221A4u), 0x00490DDF);  // 00490DD9 call [0x009221A4]
    Push(c, c.esi);  // 00490DDF push esi
    CallAt(c, 0x0011DB20, 0x00490DE5);  // 00490DE0 call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 00490DE5 add esp, 0x0C
    if (c.eax == 0) {  // 00490DEA jnz 0x00490DF1
        c.eax = 0x922E94u;  // 00490DEC mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 00490DF1 push 0x555635D6
    c.ecx = c.eax;  // 00490DF6 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00490DFD);  // 00490DF8 call 0x00458DA0
    Push(c, c.ecx);  // 00490DFD push ecx
    c.ecx = c.esp;  // 00490DFE mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00490E00 mov [esp+0x30], esp
    Push(c, c.eax);  // 00490E04 push eax
    CallAt(c, 0x0011D5E0, 0x00490E0A);  // 00490E05 call 0x0011D5E0
    Push(c, c.esi);  // 00490E0A push esi
    CallAt(c, R32(0x922C44u), 0x00490E11);  // 00490E0B call [0x00922C44]
    c.esi = R32(c.esp + 0x44u);  // 00490E11 mov esi, [esp+0x44]
    Push(c, c.esi);  // 00490E15 push esi
    CallAt(c, R32(0x922214u), 0x00490E1C);  // 00490E16 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00490E1C add esp, 0x0C
    if (c.eax != 0) {  // 00490E21 jz 0x00490E9E
        c.edi = R32(c.esp + 0x40u);  // 00490E23 mov edi, [esp+0x40]
        Push(c, 0x0u);  // 00490E27 push 0x00
        Push(c, 0x0u);  // 00490E29 push 0x00
        Push(c, 0x3F800000u);  // 00490E2B push 0x3F800000
        Push(c, c.edi);  // 00490E30 push edi
        Push(c, c.esi);  // 00490E31 push esi
        CallAt(c, R32(0x9227B0u), 0x00490E38);  // 00490E32 call [0x009227B0]
        c.esp = c.esp + 0x14u;  // 00490E38 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 00490E3B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00490E3F push ecx
        c.ecx = c.esp + 0x40u;  // 00490E40 lea ecx, [esp+0x40]
        CallAt(c, 0x00119EF0, 0x00490E49);  // 00490E44 call 0x00119EF0
        Push(c, c.eax);  // 00490E49 push eax
        c.edx = c.esp + 0x30u;  // 00490E4A lea edx, [esp+0x30]
        Push(c, c.edx);  // 00490E4E push edx
        W32(c.esp + 0x2Cu, 0x2u);  // 00490E4F mov dword ptr [esp+0x2C], 0x02
        CallAt(c, 0x0011D8B0, 0x00490E5C);  // 00490E57 call 0x0011D8B0
        c.esp = c.esp + 0x8u;  // 00490E5C add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 00490E5F lea ecx, [esp+0x10]
        W32(c.esp + 0x24u, c.ebx);  // 00490E63 mov [esp+0x24], ebx
        CallAt(c, 0x0011D640, 0x00490E6C);  // 00490E67 call 0x0011D640
        c.ecx = R32(0x921D04u);  // 00490E6C mov ecx, [0x00921D04]
        c.eax = c.esp + 0x2Cu;  // 00490E72 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 00490E76 push eax
        c.ecx = c.ecx + 0x860u;  // 00490E77 add ecx, 0x860
        CallAt(c, 0x004B2B20, 0x00490E82);  // 00490E7D call 0x004B2B20
        c.ecx = c.esp + 0x2Cu;  // 00490E82 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 00490E86 push ecx
        W8(c.eax, uint8_t(0x1u));  // 00490E87 mov byte ptr [eax], 0x01
        c.ecx = R32(0x921D04u);  // 00490E8A mov ecx, [0x00921D04]
        c.ecx = c.ecx + 0x860u;  // 00490E90 add ecx, 0x860
        CallAt(c, 0x004B2B20, 0x00490E9B);  // 00490E96 call 0x004B2B20
        W32(c.eax + 0x4u, c.edi);  // 00490E9B mov [eax+0x04], edi
    }
    c.ebp = R32(c.esp + 0x34u);  // 00490E9E mov ebp, [esp+0x34]
    Push(c, c.ebp);  // 00490EA2 push ebp
    CallAt(c, R32(0x922214u), 0x00490EA9);  // 00490EA3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00490EA9 add esp, 0x04
    if (c.eax != 0) {  // 00490EAE jz 0x00490F2B
        c.edi = R32(c.esp + 0x38u);  // 00490EB0 mov edi, [esp+0x38]
        Push(c, 0x0u);  // 00490EB4 push 0x00
        Push(c, 0x0u);  // 00490EB6 push 0x00
        Push(c, 0x3F800000u);  // 00490EB8 push 0x3F800000
        Push(c, c.edi);  // 00490EBD push edi
        Push(c, c.ebp);  // 00490EBE push ebp
        CallAt(c, R32(0x9227B0u), 0x00490EC5);  // 00490EBF call [0x009227B0]
        c.esp = c.esp + 0x14u;  // 00490EC5 add esp, 0x14
        c.edx = c.esp + 0x14u;  // 00490EC8 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00490ECC push edx
        c.ecx = c.esp + 0x38u;  // 00490ECD lea ecx, [esp+0x38]
        CallAt(c, 0x00119EF0, 0x00490ED6);  // 00490ED1 call 0x00119EF0
        Push(c, c.eax);  // 00490ED6 push eax
        c.eax = c.esp + 0x34u;  // 00490ED7 lea eax, [esp+0x34]
        Push(c, c.eax);  // 00490EDB push eax
        W32(c.esp + 0x2Cu, 0x3u);  // 00490EDC mov dword ptr [esp+0x2C], 0x03
        CallAt(c, 0x0011D8B0, 0x00490EE9);  // 00490EE4 call 0x0011D8B0
        c.esp = c.esp + 0x8u;  // 00490EE9 add esp, 0x08
        c.ecx = c.esp + 0x14u;  // 00490EEC lea ecx, [esp+0x14]
        W32(c.esp + 0x24u, c.ebx);  // 00490EF0 mov [esp+0x24], ebx
        CallAt(c, 0x0011D640, 0x00490EF9);  // 00490EF4 call 0x0011D640
        c.ecx = c.esp + 0x30u;  // 00490EF9 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00490EFD push ecx
        c.ecx = R32(0x921D04u);  // 00490EFE mov ecx, [0x00921D04]
        c.ecx = c.ecx + 0x860u;  // 00490F04 add ecx, 0x860
        CallAt(c, 0x004B2B20, 0x00490F0F);  // 00490F0A call 0x004B2B20
        W8(c.eax, uint8_t(0x1u));  // 00490F0F mov byte ptr [eax], 0x01
        c.ecx = R32(0x921D04u);  // 00490F12 mov ecx, [0x00921D04]
        c.edx = c.esp + 0x30u;  // 00490F18 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00490F1C push edx
        c.ecx = c.ecx + 0x860u;  // 00490F1D add ecx, 0x860
        CallAt(c, 0x004B2B20, 0x00490F28);  // 00490F23 call 0x004B2B20
        W32(c.eax + 0x4u, c.edi);  // 00490F28 mov [eax+0x04], edi
    }
    Push(c, c.esi);  // 00490F2B push esi
    CallAt(c, R32(0x922214u), 0x00490F32);  // 00490F2C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00490F32 add esp, 0x04
    if (c.eax == 0) goto loc_00490F7E;  // 00490F37 jz 0x00490F7E
    Push(c, c.ebp);  // 00490F39 push ebp
    CallAt(c, R32(0x922214u), 0x00490F40);  // 00490F3A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00490F40 add esp, 0x04
    if (c.eax == 0) goto loc_00490F7E;  // 00490F45 jz 0x00490F7E
    Push(c, 0x83ABC8u);  // 00490F47 push 0x83ABC8
    Push(c, c.ecx);  // 00490F4C push ecx
    c.eax = c.esp;  // 00490F4D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00490F4F mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 00490F53 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00490F5A);  // 00490F55 call 0x0011E750
    Push(c, c.ebp);  // 00490F5A push ebp
    CallAt(c, R32(0x922574u), 0x00490F61);  // 00490F5B call [0x00922574]
    Push(c, c.esi);  // 00490F61 push esi
    CallAt(c, R32(0x922574u), 0x00490F68);  // 00490F62 call [0x00922574]
    c.esp = c.esp + 0x10u;  // 00490F68 add esp, 0x10
    c.ecx = R32(c.esp + 0x1Cu);  // 00490F6B mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00490F6F mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00490F76 pop edi
    c.esi = Pop(c);  // 00490F77 pop esi
    c.ebp = Pop(c);  // 00490F78 pop ebp
    c.ebx = Pop(c);  // 00490F79 pop ebx
    c.esp = c.esp + 0x18u;  // 00490F7A add esp, 0x18
    return Ret(c);  // 00490F7D ret
loc_00490F7E:
    Push(c, c.esi);  // 00490F7E push esi
    CallAt(c, R32(0x922214u), 0x00490F85);  // 00490F7F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00490F85 add esp, 0x04
    if (c.eax != 0) {  // 00490F8A jz 0x00490FA2
        Push(c, 0x83ABC8u);  // 00490F8C push 0x83ABC8
        Push(c, c.ecx);  // 00490F91 push ecx
        c.eax = c.esp;  // 00490F92 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 00490F94 mov [esp+0x34], esp
        W32(c.eax, c.esi);  // 00490F98 mov [eax], esi
        CallAt(c, 0x0011E750, 0x00490F9F);  // 00490F9A call 0x0011E750
        Push(c, c.esi);  // 00490F9F push esi
        goto loc_00490FC4;  // 00490FA0 jmp 0x00490FC4
    }
    Push(c, c.ebp);  // 00490FA2 push ebp
    CallAt(c, R32(0x922214u), 0x00490FA9);  // 00490FA3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00490FA9 add esp, 0x04
    if (c.eax == 0) goto loc_00490FCD;  // 00490FAE jz 0x00490FCD
    Push(c, 0x83ABC8u);  // 00490FB0 push 0x83ABC8
    Push(c, c.ecx);  // 00490FB5 push ecx
    c.eax = c.esp;  // 00490FB6 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00490FB8 mov [esp+0x34], esp
    W32(c.eax, c.ebp);  // 00490FBC mov [eax], ebp
    CallAt(c, 0x0011E750, 0x00490FC3);  // 00490FBE call 0x0011E750
    Push(c, c.ebp);  // 00490FC3 push ebp
loc_00490FC4:
    CallAt(c, R32(0x922574u), 0x00490FCA);  // 00490FC4 call [0x00922574]
    c.esp = c.esp + 0xCu;  // 00490FCA add esp, 0x0C
loc_00490FCD:
    c.ecx = R32(c.esp + 0x1Cu);  // 00490FCD mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 00490FD1 pop edi
    c.esi = Pop(c);  // 00490FD2 pop esi
    c.ebp = Pop(c);  // 00490FD3 pop ebp
    W32(c.fs_base, c.ecx);  // 00490FD4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00490FDB pop ebx
    c.esp = c.esp + 0x18u;  // 00490FDC add esp, 0x18
    return Ret(c);  // 00490FDF ret
}

// BroLvl_oran_Event4PlaneBuzz (0049C690): calls the script interface's GScr_GetEntArray ("trigger_event4_plane_buzz_cover"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("SQD_KEL_INA_02_Incoming"), DynArray_Resize, Scr_StartThread_ent_str_f_f_ORAN_4B0C40 ("ORA_E04LAC_RED_Fighters"), the script interface's GScr_GetEntArray ("trigger_event4_plane_buzz_dive"), the script interface's GScr_IsTouching, the script interface's Scr_RandomInt, the script interface's Scr_RandomFloatRange, Scr_Wait, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_oran_Event4PlaneBuzz(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0049C690 push 0xFFFFFFFF
    Push(c, 0x341EF1u);  // 0049C692 push 0x341EF1
    c.eax = R32(c.fs_base);  // 0049C697 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0049C69D push eax
    W32(c.fs_base, c.esp);  // 0049C69E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 0049C6A5 sub esp, 0x6C
    Push(c, c.ebx);  // 0049C6A8 push ebx
    Push(c, c.ebp);  // 0049C6A9 push ebp
    Push(c, c.esi);  // 0049C6AA push esi
    Push(c, c.edi);  // 0049C6AB push edi
    Push(c, 0x7FAD98u);  // 0049C6AC push 0x7FAD98
    c.ecx = c.esp + 0x14u;  // 0049C6B1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0049C6BA);  // 0049C6B5 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0049C6BA mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0049C6BF push eax
    Push(c, c.ecx);  // 0049C6C0 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0049C6C1 mov [esp+0x1C], esp
    c.esi = c.esp;  // 0049C6C5 mov esi, esp
    Push(c, 0x0u);  // 0049C6C7 push 0x00
    Push(c, 0x0u);  // 0049C6C9 push 0x00
    Push(c, 0x0u);  // 0049C6CB push 0x00
    c.eax = c.esp + 0x24u;  // 0049C6CD lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0049C6D1 push 0xD786B4C
    Push(c, c.eax);  // 0049C6D6 push eax
    W32(c.esp + 0xA0u, 0x0u);  // 0049C6D7 mov dword ptr [esp+0xA0], 0x00
    CallAt(c, R32(0x9221C4u), 0x0049C6E8);  // 0049C6E2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0049C6E8 add esp, 0x14
    W32(c.esi, c.eax);  // 0049C6EB mov [esi], eax
    CallAt(c, 0x0011E570, 0x0049C6F2);  // 0049C6ED call 0x0011E570
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0049C6F2 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0049C6F5 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0049C6F8 lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, c.ebp);  // 0049C6FC mov [esp+0x84], ebp
    CallAt(c, 0x0011D640, 0x0049C708);  // 0049C703 call 0x0011D640
    c.ecx = R32(0x921D04u);  // 0049C708 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x84Cu);  // 0049C70E mov eax, [ecx+0x84C]
    c.esi = R32(c.esp + 0x8Cu);  // 0049C714 mov esi, [esp+0x8C]
    if (c.esi == c.eax) {  // 0049C71D jnz 0x0049C766
        Push(c, 0x7FB878u);  // 0049C71F push 0x7FB878
        c.ecx = c.esp + 0x90u;  // 0049C724 lea ecx, [esp+0x90]
        CallAt(c, 0x0011EB50, 0x0049C730);  // 0049C72B call 0x0011EB50
        Push(c, c.eax);  // 0049C730 push eax
        Push(c, c.ecx);  // 0049C731 push ecx
        c.eax = c.esp;  // 0049C732 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0049C734 mov [esp+0x1C], esp
        Push(c, 0x474FA0u);  // 0049C738 push 0x474FA0
        Push(c, 0x0u);  // 0049C73D push 0x00
        Push(c, 0x0u);  // 0049C73F push 0x00
        Push(c, 0x0u);  // 0049C741 push 0x00
        Push(c, 0x0u);  // 0049C743 push 0x00
        W32(c.esp + 0xA0u, 0x1u);  // 0049C745 mov dword ptr [esp+0xA0], 0x01
        W32(c.eax, c.esi);  // 0049C750 mov [eax], esi
        CallAt(c, 0x0045A7C0, 0x0049C757);  // 0049C752 call 0x0045A7C0
        c.esp = c.esp + 0x1Cu;  // 0049C757 add esp, 0x1C
        c.ecx = c.esp + 0x8Cu;  // 0049C75A lea ecx, [esp+0x8C]
        goto loc_0049C7F2;  // 0049C761 jmp 0x0049C7F2
    }
    c.eax = R32(c.ecx + 0x8D0u);  // 0049C766 mov eax, [ecx+0x8D0]
    c.edi = c.ecx + 0x8C8u;  // 0049C76C lea edi, [ecx+0x8C8]
    c.ebx = 0x2u;  // 0049C772 mov ebx, 0x02
    if (c.eax <= c.ebx) {  // 0049C779 jnbe 0x0049C786
        Push(c, 0x6u);  // 0049C77B push 0x06
        Push(c, 0x3u);  // 0049C77D push 0x03
        c.ecx = c.edi;  // 0049C77F mov ecx, edi
        CallAt(c, 0x00015A90, 0x0049C786);  // 0049C781 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0049C786 mov eax, [edi]
    c.ecx = R32(c.eax + 0x8u);  // 0049C788 mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 0049C78B add eax, 0x08
    if (c.esi != c.ecx) goto loc_0049C7FE;  // 0049C790 jnz 0x0049C7FE
    Push(c, 0x7FB860u);  // 0049C792 push 0x7FB860
    c.ecx = c.esp + 0x18u;  // 0049C797 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0049C7A0);  // 0049C79B call 0x0011EB50
    c.ecx = R32(0x922EB4u);  // 0049C7A0 mov ecx, [0x00922EB4]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0049C7A6 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x8Cu;  // 0049C7AE lea edx, [esp+0x8C]
    Push(c, c.edx);  // 0049C7B5 push edx
    W32(c.esp + 0x14u, c.ecx);  // 0049C7B6 mov [esp+0x14], ecx
    c.ecx = c.esp + 0x14u;  // 0049C7BA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0049C7BE push ecx
    Push(c, c.eax);  // 0049C7BF push eax
    Push(c, c.ecx);  // 0049C7C0 push ecx
    c.eax = c.esp;  // 0049C7C1 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0049C7C3 mov [esp+0x28], esp
    Push(c, 0x46B170u);  // 0049C7C7 push 0x46B170
    Push(c, 0x0u);  // 0049C7CC push 0x00
    Push(c, 0x0u);  // 0049C7CE push 0x00
    Push(c, 0x0u);  // 0049C7D0 push 0x00
    Push(c, 0x0u);  // 0049C7D2 push 0x00
    W32(c.esp + 0xA8u, c.ebx);  // 0049C7D4 mov [esp+0xA8], ebx
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 0049C7DB movss [esp+0xB0], xmm0
    W32(c.eax, c.esi);  // 0049C7E4 mov [eax], esi
    CallAt(c, 0x004B0C40, 0x0049C7EB);  // 0049C7E6 call 0x004B0C40
    c.esp = c.esp + 0x24u;  // 0049C7EB add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0049C7EE lea ecx, [esp+0x14]
loc_0049C7F2:
    W32(c.esp + 0x84u, c.ebp);  // 0049C7F2 mov [esp+0x84], ebp
    CallAt(c, 0x0011D640, 0x0049C7FE);  // 0049C7F9 call 0x0011D640
loc_0049C7FE:
    Push(c, 0x7FB840u);  // 0049C7FE push 0x7FB840
    c.ecx = c.esp + 0x90u;  // 0049C803 lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x0049C80F);  // 0049C80A call 0x0011EB50
    Push(c, 0x0u);  // 0049C80F push 0x00
    Push(c, 0x0u);  // 0049C811 push 0x00
    Push(c, 0x0u);  // 0049C813 push 0x00
    c.edx = c.esp + 0x98u;  // 0049C815 lea edx, [esp+0x98]
    Push(c, 0xD786B4Cu);  // 0049C81C push 0xD786B4C
    Push(c, c.edx);  // 0049C821 push edx
    W32(c.esp + 0x98u, 0x3u);  // 0049C822 mov dword ptr [esp+0x98], 0x03
    CallAt(c, R32(0x9221C4u), 0x0049C833);  // 0049C82D call [0x009221C4]
    Push(c, c.eax);  // 0049C833 push eax
    Push(c, c.esi);  // 0049C834 push esi
    CallAt(c, R32(0x922530u), 0x0049C83B);  // 0049C835 call [0x00922530]
    c.esp = c.esp + 0x1Cu;  // 0049C83B add esp, 0x1C
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0049C83E mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 0049C840 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // 0049C842 sbb bl, bl (the carry of neg bl: it was not 0)
    c.ecx = c.esp + 0x8Cu;  // 0049C844 lea ecx, [esp+0x8C]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 0049C84B inc bl
    W32(c.esp + 0x84u, c.ebp);  // 0049C84D mov [esp+0x84], ebp
    CallAt(c, 0x0011D640, 0x0049C859);  // 0049C854 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0049CAA1;  // 0049C85B jnz 0x0049CAA1
    Push(c, 0x64u);  // 0049C861 push 0x64
    CallAt(c, R32(0x92222Cu), 0x0049C869);  // 0049C863 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0049C869 add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x1Eu)) goto loc_0049CAA1;  // 0049C86F jl 0x0049CAA1
    Push(c, 0x3F800000u);  // 0049C875 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 0049C87A push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x0049C885);  // 0049C87F call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 0049C885 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 0049C889 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x0049C891);  // 0049C88C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0049C891 add esp, 0x04
    c.eax = c.esp + 0x8Cu;  // 0049C894 lea eax, [esp+0x8C]
    Push(c, c.eax);  // 0049C89B push eax
    c.ecx = c.esp + 0x18u;  // 0049C89C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0049C8A0 push ecx
    c.ecx = R32(0x921D04u);  // 0049C8A1 mov ecx, [0x00921D04]
    c.ebx = 0x18F3A8CEu;  // 0049C8A7 mov ebx, 0x18F3A8CE
    c.ecx = c.ecx + 0x19Cu;  // 0049C8AC add ecx, 0x19C
    W32(c.esp + 0x94u, 0xDA056640u);  // 0049C8B2 mov dword ptr [esp+0x94], 0xDA056640
    W32(c.esp + 0x1Cu, c.ebx);  // 0049C8BD mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0049C8C6);  // 0049C8C1 call 0x004641E0
    c.ecx = c.eax;  // 0049C8C6 mov ecx, eax
    CallAt(c, 0x00461030, 0x0049C8CD);  // 0049C8C8 call 0x00461030
    c.edi = R32(c.eax);  // 0049C8CD mov edi, [eax]
    c.edx = c.esp + 0x4Cu;  // 0049C8CF lea edx, [esp+0x4C]
    Push(c, c.esi);  // 0049C8D3 push esi
    Push(c, c.edx);  // 0049C8D4 push edx
    CallAt(c, R32(0x922BA0u), 0x0049C8DB);  // 0049C8D5 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0049C8DB mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0049C8DD mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049C8E1 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0049C8E4 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0049C8E8 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x60u;  // 0049C8EB lea ecx, [esp+0x60]
    Push(c, c.esi);  // 0049C8EF push esi
    Push(c, c.ecx);  // 0049C8F0 push ecx
    W32(c.esp + 0x34u, c.eax);  // 0049C8F1 mov [esp+0x34], eax
    CallAt(c, R32(0x922B20u), 0x0049C8FB);  // 0049C8F5 call [0x00922B20]
    c.edx = R32(c.eax);  // 0049C8FB mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0049C8FD mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049C901 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0049C904 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049C908 mov edx, [eax+0x08]
    Push(c, c.edi);  // 0049C90B push edi
    c.eax = c.esp + 0x30u;  // 0049C90C lea eax, [esp+0x30]
    Push(c, c.eax);  // 0049C910 push eax
    c.ecx = c.esp + 0x40u;  // 0049C911 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0049C915 push ecx
    Push(c, 0x54E3B2B6u);  // 0049C916 push 0x54E3B2B6
    Push(c, c.esi);  // 0049C91B push esi
    W32(c.esp + 0x54u, c.edx);  // 0049C91C mov [esp+0x54], edx
    CallAt(c, R32(0x9224C0u), 0x0049C926);  // 0049C920 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0049C926 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0049C929 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049C92E push eax
    Push(c, c.ecx);  // 0049C92F push ecx
    c.eax = c.esp;  // 0049C930 mov eax, esp
    W32(c.esp + 0x94u, c.esp);  // 0049C932 mov [esp+0x94], esp
    W32(c.eax, c.esi);  // 0049C939 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0049C940);  // 0049C93B call 0x0011E570
    c.ecx = R32(0x921D04u);  // 0049C940 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049C946 add esp, 0x08
    c.edx = c.esp + 0x8Cu;  // 0049C949 lea edx, [esp+0x8C]
    Push(c, c.edx);  // 0049C950 push edx
    c.eax = c.esp + 0x18u;  // 0049C951 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049C955 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049C956 add ecx, 0x19C
    W32(c.esp + 0x94u, 0xF80ABE7Bu);  // 0049C95C mov dword ptr [esp+0x94], 0xF80ABE7B
    W32(c.esp + 0x1Cu, c.ebx);  // 0049C967 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0049C970);  // 0049C96B call 0x004641E0
    c.ecx = c.eax;  // 0049C970 mov ecx, eax
    CallAt(c, 0x00461030, 0x0049C977);  // 0049C972 call 0x00461030
    c.edi = R32(c.eax);  // 0049C977 mov edi, [eax]
    c.ecx = c.esp + 0x58u;  // 0049C979 lea ecx, [esp+0x58]
    Push(c, c.esi);  // 0049C97D push esi
    Push(c, c.ecx);  // 0049C97E push ecx
    CallAt(c, R32(0x922BA0u), 0x0049C985);  // 0049C97F call [0x00922BA0]
    c.edx = R32(c.eax);  // 0049C985 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0049C987 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049C98B mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0049C98E mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049C992 mov edx, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 0049C995 mov [esp+0x38], edx
    Push(c, c.esi);  // 0049C999 push esi
    c.eax = c.esp + 0x58u;  // 0049C99A lea eax, [esp+0x58]
    Push(c, c.eax);  // 0049C99E push eax
    CallAt(c, R32(0x922B20u), 0x0049C9A5);  // 0049C99F call [0x00922B20]
    c.ecx = R32(c.eax);  // 0049C9A5 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0049C9A7 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049C9AB mov edx, [eax+0x04]
    Push(c, c.edi);  // 0049C9AE push edi
    W32(c.esp + 0x34u, c.edx);  // 0049C9AF mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0049C9B3 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 0049C9B6 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0049C9BA push ecx
    c.edx = c.esp + 0x34u;  // 0049C9BB lea edx, [esp+0x34]
    Push(c, c.edx);  // 0049C9BF push edx
    Push(c, 0x54E3B2B6u);  // 0049C9C0 push 0x54E3B2B6
    Push(c, c.esi);  // 0049C9C5 push esi
    W32(c.esp + 0x48u, c.eax);  // 0049C9C6 mov [esp+0x48], eax
    CallAt(c, R32(0x9224C0u), 0x0049C9D0);  // 0049C9CA call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0049C9D0 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0049C9D3 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049C9D8 push eax
    Push(c, c.ecx);  // 0049C9D9 push ecx
    c.eax = c.esp;  // 0049C9DA mov eax, esp
    W32(c.esp + 0x94u, c.esp);  // 0049C9DC mov [esp+0x94], esp
    W32(c.eax, c.esi);  // 0049C9E3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0049C9EA);  // 0049C9E5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049C9EA add esp, 0x08
    c.eax = c.esp + 0x8Cu;  // 0049C9ED lea eax, [esp+0x8C]
    Push(c, c.eax);  // 0049C9F4 push eax
    c.ecx = c.esp + 0x18u;  // 0049C9F5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0049C9F9 push ecx
    c.ecx = R32(0x921D04u);  // 0049C9FA mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x19Cu;  // 0049CA00 add ecx, 0x19C
    W32(c.esp + 0x94u, 0x4FC8CD50u);  // 0049CA06 mov dword ptr [esp+0x94], 0x4FC8CD50
    W32(c.esp + 0x1Cu, c.ebx);  // 0049CA11 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0049CA1A);  // 0049CA15 call 0x004641E0
    c.ecx = c.eax;  // 0049CA1A mov ecx, eax
    CallAt(c, 0x00461030, 0x0049CA21);  // 0049CA1C call 0x00461030
    c.edi = R32(c.eax);  // 0049CA21 mov edi, [eax]
    c.edx = c.esp + 0x64u;  // 0049CA23 lea edx, [esp+0x64]
    Push(c, c.esi);  // 0049CA27 push esi
    Push(c, c.edx);  // 0049CA28 push edx
    CallAt(c, R32(0x922BA0u), 0x0049CA2F);  // 0049CA29 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0049CA2F mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0049CA31 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049CA35 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0049CA38 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0049CA3C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x78u;  // 0049CA3F lea ecx, [esp+0x78]
    Push(c, c.esi);  // 0049CA43 push esi
    Push(c, c.ecx);  // 0049CA44 push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 0049CA45 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x0049CA4F);  // 0049CA49 call [0x00922B20]
    c.edx = R32(c.eax);  // 0049CA4F mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 0049CA51 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049CA55 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0049CA58 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049CA5C mov edx, [eax+0x08]
    Push(c, c.edi);  // 0049CA5F push edi
    c.eax = c.esp + 0x48u;  // 0049CA60 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0049CA64 push eax
    c.ecx = c.esp + 0x58u;  // 0049CA65 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0049CA69 push ecx
    Push(c, 0x54E3B2B6u);  // 0049CA6A push 0x54E3B2B6
    Push(c, c.esi);  // 0049CA6F push esi
    W32(c.esp + 0x6Cu, c.edx);  // 0049CA70 mov [esp+0x6C], edx
    CallAt(c, R32(0x9224C0u), 0x0049CA7A);  // 0049CA74 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0049CA7A add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0049CA7D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049CA82 push eax
    Push(c, c.ecx);  // 0049CA83 push ecx
    c.eax = c.esp;  // 0049CA84 mov eax, esp
    W32(c.esp + 0x94u, c.esp);  // 0049CA86 mov [esp+0x94], esp
    W32(c.eax, c.esi);  // 0049CA8D mov [eax], esi
    CallAt(c, 0x0011E570, 0x0049CA94);  // 0049CA8F call 0x0011E570
    Push(c, 0x3F800000u);  // 0049CA94 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0049CA9E);  // 0049CA99 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0049CA9E add esp, 0x0C
loc_0049CAA1:
    c.ecx = R32(c.esp + 0x7Cu);  // 0049CAA1 mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 0049CAA5 pop edi
    c.esi = Pop(c);  // 0049CAA6 pop esi
    c.ebp = Pop(c);  // 0049CAA7 pop ebp
    W32(c.fs_base, c.ecx);  // 0049CAA8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0049CAAF pop ebx
    c.esp = c.esp + 0x78u;  // 0049CAB0 add esp, 0x78
    return Ret(c);  // 0049CAB3 ret
}

// Bro_oran_event3__Out_Of_Convoy_2 (004A4BD0): calls BroLvl_oran_SpawnSquadMember_473990 ("red_shirt"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_oran_SetEntFlag400_Slot_E2A39A33_tag_passenger, BroLvl_oran_SpawnSquadMember_473990 ("red_shirt"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_oran_SetEntFlag400_Slot_E2A39A33_tag_passenger, BroLvl_oran_UnloadPassenger (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, DynArray_Resize (5 times), the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("spawner_convoy") (notify hashes 0xFFFFFFFF, 0x3E78F0A0); threads of BroScr_MagicBulletShieldDefault, BroLvl_oran_Event3OutsideRedNode; in an SEH frame, its script strings released
void Bro_oran_event3__Out_Of_Convoy_2(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004A4BD0 push 0xFFFFFFFF
    Push(c, 0x342671u);  // 004A4BD2 push 0x342671
    c.eax = R32(c.fs_base);  // 004A4BD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A4BDD push eax
    W32(c.fs_base, c.esp);  // 004A4BDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004A4BE5 push ecx
    Push(c, c.ebx);  // 004A4BE6 push ebx
    Push(c, c.ebp);  // 004A4BE7 push ebp
    Push(c, c.esi);  // 004A4BE8 push esi
    Push(c, c.edi);  // 004A4BE9 push edi
    Push(c, c.ecx);  // 004A4BEA push ecx
    c.ecx = c.esp;  // 004A4BEB mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004A4BED mov [esp+0x14], esp
    Push(c, 0x7F9690u);  // 004A4BF1 push 0x7F9690
    CallAt(c, 0x0011EB50, 0x004A4BFB);  // 004A4BF6 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 004A4BFB lea eax, [esp+0x14]
    Push(c, c.eax);  // 004A4BFF push eax
    CallAt(c, 0x00473990, 0x004A4C05);  // 004A4C00 call 0x00473990
    Push(c, 0xCu);  // 004A4C05 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A4C0D);  // 004A4C07 call [0x00922928]
    c.ebp = R32(c.esp + 0x1Cu);  // 004A4C0D mov ebp, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 004A4C11 add esp, 0x0C
    ua = c.eax;
    c.edi = 0x1A95A0u;  // 004A4C16 mov edi, 0x1A95A0
    if (ua != 0) {  // 004A4C1B jz 0x004A4C2B
        W32(c.eax, 0x7F5BA0u);  // 004A4C1D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 004A4C23 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.ebp);  // 004A4C26 mov [eax+0x08], ebp
        goto loc_004A4C2D;  // 004A4C29 jmp 0x004A4C2D
    }
    c.eax = 0u;  // 004A4C2B xor eax, eax
loc_004A4C2D:
    Push(c, 0x0u);  // 004A4C2D push 0x00
    Push(c, c.eax);  // 004A4C2F push eax
    Push(c, c.ebp);  // 004A4C30 push ebp
    Push(c, 0x0u);  // 004A4C31 push 0x00
    Push(c, 0x0u);  // 004A4C33 push 0x00
    Push(c, 0x0u);  // 004A4C35 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A4C3D);  // 004A4C37 call [0x0092216C]
    c.esi = R32(c.esp + 0x3Cu);  // 004A4C3D mov esi, [esp+0x3C]
    c.esp = c.esp + 0x14u;  // 004A4C41 add esp, 0x14
    c.eax = c.esp;  // 004A4C44 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004A4C46 mov [esp+0x14], esp
    W32(c.eax, 0x2u);  // 004A4C4A mov dword ptr [eax], 0x02
    Push(c, c.ecx);  // 004A4C50 push ecx
    c.eax = c.esp;  // 004A4C51 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A4C53 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004A4C57 push ecx
    W32(c.eax, c.ebp);  // 004A4C58 mov [eax], ebp
    c.eax = c.esp;  // 004A4C5A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A4C5C mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004A4C60 mov [eax], esi
    CallAt(c, 0x004A30D0, 0x004A4C67);  // 004A4C62 call 0x004A30D0
    c.esp = c.esp + 0x8u;  // 004A4C67 add esp, 0x08
    c.ecx = c.esp;  // 004A4C6A mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004A4C6C mov [esp+0x14], esp
    Push(c, 0x7F9690u);  // 004A4C70 push 0x7F9690
    CallAt(c, 0x0011EB50, 0x004A4C7A);  // 004A4C75 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 004A4C7A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004A4C7E push ecx
    CallAt(c, 0x00473990, 0x004A4C84);  // 004A4C7F call 0x00473990
    Push(c, 0xCu);  // 004A4C84 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A4C8C);  // 004A4C86 call [0x00922928]
    c.ebx = R32(c.esp + 0x1Cu);  // 004A4C8C mov ebx, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 004A4C90 add esp, 0x0C
    if (c.eax != 0) {  // 004A4C95 jz 0x004A4CA5
        W32(c.eax, 0x7F5BA0u);  // 004A4C97 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 004A4C9D mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.ebx);  // 004A4CA0 mov [eax+0x08], ebx
        goto loc_004A4CA7;  // 004A4CA3 jmp 0x004A4CA7
    }
    c.eax = 0u;  // 004A4CA5 xor eax, eax
loc_004A4CA7:
    Push(c, 0x0u);  // 004A4CA7 push 0x00
    Push(c, c.eax);  // 004A4CA9 push eax
    Push(c, c.ebx);  // 004A4CAA push ebx
    Push(c, 0x0u);  // 004A4CAB push 0x00
    Push(c, 0x0u);  // 004A4CAD push 0x00
    Push(c, 0x0u);  // 004A4CAF push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A4CB7);  // 004A4CB1 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 004A4CB7 add esp, 0x14
    c.eax = c.esp;  // 004A4CBA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004A4CBC mov [esp+0x14], esp
    W32(c.eax, 0x3u);  // 004A4CC0 mov dword ptr [eax], 0x03
    Push(c, c.ecx);  // 004A4CC6 push ecx
    c.eax = c.esp;  // 004A4CC7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A4CC9 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004A4CCD push ecx
    W32(c.eax, c.ebx);  // 004A4CCE mov [eax], ebx
    c.eax = c.esp;  // 004A4CD0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A4CD2 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004A4CD6 mov [eax], esi
    CallAt(c, 0x004A30D0, 0x004A4CDD);  // 004A4CD8 call 0x004A30D0
    c.esp = c.esp + 0x8u;  // 004A4CDD add esp, 0x08
    c.eax = c.esp;  // 004A4CE0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004A4CE2 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004A4CE6 push ecx
    W32(c.eax, 0x2u);  // 004A4CE7 mov dword ptr [eax], 0x02
    c.eax = c.esp;  // 004A4CED mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A4CEF mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004A4CF3 mov [eax], esi
    CallAt(c, 0x0047ACE0, 0x004A4CFA);  // 004A4CF5 call 0x0047ACE0
    c.esp = c.esp + 0x4u;  // 004A4CFA add esp, 0x04
    c.eax = c.esp;  // 004A4CFD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004A4CFF mov [esp+0x14], esp
    Push(c, c.ecx);  // 004A4D03 push ecx
    W32(c.eax, 0x3u);  // 004A4D04 mov dword ptr [eax], 0x03
    c.eax = c.esp;  // 004A4D0A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A4D0C mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004A4D10 mov [eax], esi
    CallAt(c, 0x0047ACE0, 0x004A4D17);  // 004A4D12 call 0x0047ACE0
    Push(c, 0x10u);  // 004A4D17 push 0x10
    CallAt(c, R32(0x922928u), 0x004A4D1F);  // 004A4D19 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004A4D1F add esp, 0x0C
    ua = c.eax;
    c.esi = 0x46D230u;  // 004A4D24 mov esi, 0x46D230
    if (ua != 0) {  // 004A4D29 jz 0x004A4D40
        W32(c.eax, 0x7F4A1Cu);  // 004A4D2B mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.esi);  // 004A4D31 mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.ebp);  // 004A4D34 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, 0x0u);  // 004A4D37 mov dword ptr [eax+0x0C], 0x00
        goto loc_004A4D42;  // 004A4D3E jmp 0x004A4D42
    }
    c.eax = 0u;  // 004A4D40 xor eax, eax
loc_004A4D42:
    Push(c, 0x0u);  // 004A4D42 push 0x00
    Push(c, c.eax);  // 004A4D44 push eax
    Push(c, c.ebp);  // 004A4D45 push ebp
    Push(c, 0x0u);  // 004A4D46 push 0x00
    Push(c, 0x0u);  // 004A4D48 push 0x00
    Push(c, 0x0u);  // 004A4D4A push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A4D52);  // 004A4D4C call [0x0092216C]
    Push(c, 0x10u);  // 004A4D52 push 0x10
    CallAt(c, R32(0x922928u), 0x004A4D5A);  // 004A4D54 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004A4D5A add esp, 0x1C
    if (c.eax != 0) {  // 004A4D5F jz 0x004A4D76
        W32(c.eax, 0x7F4A1Cu);  // 004A4D61 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.esi);  // 004A4D67 mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.ebx);  // 004A4D6A mov [eax+0x08], ebx
        W32(c.eax + 0xCu, 0x1u);  // 004A4D6D mov dword ptr [eax+0x0C], 0x01
        goto loc_004A4D78;  // 004A4D74 jmp 0x004A4D78
    }
    c.eax = 0u;  // 004A4D76 xor eax, eax
loc_004A4D78:
    Push(c, 0x0u);  // 004A4D78 push 0x00
    Push(c, c.eax);  // 004A4D7A push eax
    Push(c, c.ebx);  // 004A4D7B push ebx
    Push(c, 0x0u);  // 004A4D7C push 0x00
    Push(c, 0x0u);  // 004A4D7E push 0x00
    Push(c, 0x0u);  // 004A4D80 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A4D88);  // 004A4D82 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A4D88 add esp, 0x18
    c.esi = 0u;  // 004A4D8B xor esi, esi
    c.edi = 0x34ACF0BEu;  // 004A4D8D mov edi, 0x34ACF0BE
loc_004A4D92:
    c.eax = R32(0x921D04u);  // 004A4D92 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004A4D99 jz 0x004A4DA0
        c.ecx = c.eax + 0x4u;  // 004A4D9B lea ecx, [eax+0x04]
        goto loc_004A4DA2;  // 004A4D9E jmp 0x004A4DA2
    }
    c.ecx = 0u;  // 004A4DA0 xor ecx, ecx
loc_004A4DA2:
    c.edx = R32(c.ecx);  // 004A4DA2 mov edx, [ecx]
    Push(c, c.edi);  // 004A4DA4 push edi
    Push(c, c.ecx);  // 004A4DA5 push ecx
    c.eax = c.esp;  // 004A4DA6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A4DA8 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 004A4DAC mov [eax], edx
    CallAt(c, 0x0011E570, 0x004A4DB3);  // 004A4DAE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A4DB3 add esp, 0x08
    c.esi = c.esi + 1u;  // 004A4DB6 inc esi
    c.eax = 0u;  // 004A4DB7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x2u)) ? 1u : 0u);  // 004A4DBC setl al
    if (c.eax != 0) goto loc_004A4D92;  // 004A4DC1 jnz 0x004A4D92
    c.ecx = R32(0x921D04u);  // 004A4DC3 mov ecx, [0x00921D04]
    Push(c, c.eax);  // 004A4DC9 push eax
    c.ecx = c.ecx + 0x8C8u;  // 004A4DCA add ecx, 0x8C8
    Push(c, c.eax);  // 004A4DD0 push eax
    CallAt(c, 0x00015A90, 0x004A4DD6);  // 004A4DD1 call 0x00015A90
    c.esi = R32(0x921D04u);  // 004A4DD6 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A4DDC mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A4DE2 add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004A4DEA jnbe 0x004A4DF7
        Push(c, 0x4u);  // 004A4DEC push 0x04
        Push(c, 0x1u);  // 004A4DEE push 0x01
        c.ecx = c.esi;  // 004A4DF0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A4DF7);  // 004A4DF2 call 0x00015A90
    }
    c.eax = R32(0x921D04u);  // 004A4DF7 mov eax, [0x00921D04]
    c.esi = R32(c.esi);  // 004A4DFC mov esi, [esi]
    c.ecx = R32(c.eax + 0x850u);  // 004A4DFE mov ecx, [eax+0x850]
    W32(c.esi, c.ecx);  // 004A4E04 mov [esi], ecx
    c.esi = R32(0x921D04u);  // 004A4E06 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A4E0C mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A4E12 add esi, 0x8C8
    if (c.eax <= 0x1u) {  // 004A4E1B jnbe 0x004A4E28
        Push(c, 0x5u);  // 004A4E1D push 0x05
        Push(c, 0x2u);  // 004A4E1F push 0x02
        c.ecx = c.esi;  // 004A4E21 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A4E28);  // 004A4E23 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A4E28 mov eax, [esi]
    c.edx = R32(0x921D04u);  // 004A4E2A mov edx, [0x00921D04]
    c.ecx = R32(c.edx + 0x84Cu);  // 004A4E30 mov ecx, [edx+0x84C]
    c.eax = c.eax + 0x4u;  // 004A4E36 add eax, 0x04
    W32(c.eax, c.ecx);  // 004A4E39 mov [eax], ecx
    c.esi = R32(0x921D04u);  // 004A4E3B mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A4E41 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A4E47 add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 004A4E50 jnbe 0x004A4E5D
        Push(c, 0x6u);  // 004A4E52 push 0x06
        Push(c, 0x3u);  // 004A4E54 push 0x03
        c.ecx = c.esi;  // 004A4E56 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A4E5D);  // 004A4E58 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A4E5D mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004A4E5F add eax, 0x08
    W32(c.eax, c.ebp);  // 004A4E62 mov [eax], ebp
    c.esi = R32(0x921D04u);  // 004A4E64 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A4E6A mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A4E70 add esi, 0x8C8
    if (c.eax <= 0x3u) {  // 004A4E79 jnbe 0x004A4E86
        Push(c, 0x7u);  // 004A4E7B push 0x07
        Push(c, 0x4u);  // 004A4E7D push 0x04
        c.ecx = c.esi;  // 004A4E7F mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A4E86);  // 004A4E81 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A4E86 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004A4E88 add eax, 0x0C
    W32(c.eax, c.ebx);  // 004A4E8B mov [eax], ebx
    c.eax = R32(0x921D04u);  // 004A4E8D mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004A4E94 jz 0x004A4E9B
        c.eax = c.eax + 0x4u;  // 004A4E96 add eax, 0x04
        goto loc_004A4E9D;  // 004A4E99 jmp 0x004A4E9D
    }
    c.eax = 0u;  // 004A4E9B xor eax, eax
loc_004A4E9D:
    c.eax = R32(c.eax);  // 004A4E9D mov eax, [eax]
    Push(c, 0x3E78F0A0u);  // 004A4E9F push 0x3E78F0A0
    Push(c, c.eax);  // 004A4EA4 push eax
    CallAt(c, R32(0x9221A4u), 0x004A4EAB);  // 004A4EA5 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004A4EAB add esp, 0x08
    Push(c, 0x7FC39Cu);  // 004A4EAE push 0x7FC39C
    c.ecx = c.esp + 0x28u;  // 004A4EB3 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004A4EBC);  // 004A4EB7 call 0x0011EB50
    Push(c, 0x0u);  // 004A4EBC push 0x00
    Push(c, 0x0u);  // 004A4EBE push 0x00
    Push(c, 0x0u);  // 004A4EC0 push 0x00
    c.edx = c.esp + 0x30u;  // 004A4EC2 lea edx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 004A4EC6 push 0xD786B4C
    Push(c, c.edx);  // 004A4ECB push edx
    W32(c.esp + 0x30u, 0x0u);  // 004A4ECC mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x004A4EDA);  // 004A4ED4 call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 004A4EDA mov ecx, [0x00921D04]
    W32(c.ecx + 0x94Cu, c.eax);  // 004A4EE0 mov [ecx+0x94C], eax
    c.esp = c.esp + 0x14u;  // 004A4EE6 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 004A4EE9 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004A4EED mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004A4EFA);  // 004A4EF5 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004A4EFA mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 004A4EFE pop edi
    c.esi = Pop(c);  // 004A4EFF pop esi
    c.ebp = Pop(c);  // 004A4F00 pop ebp
    W32(c.fs_base, c.ecx);  // 004A4F01 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A4F08 pop ebx
    c.esp = c.esp + 0x10u;  // 004A4F09 add esp, 0x10
    return Ret(c);  // 004A4F0C ret
}

// BroLvl_oran_IntroCutscene (004ACE50): calls the script interface's GScr_FindZone ("oran_Cutscene"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, BroLvl_oran_SpawnConvoy, BroLvl_oran_SetCutsceneModels, BroLvl_oran_IntroConvoyDrones, BroLvl_oran_Convoy1Gunner, the script interface's Scr_QueueNotify, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_ORAN, HashMap_Insert_ORAN, Mission_Call141890 (notify hashes 0xFFFFFFFF, 0x9A07505F); in an SEH frame, its script strings released
void BroLvl_oran_IntroCutscene(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004ACE50 push 0xFFFFFFFF
    Push(c, 0x342E1Cu);  // 004ACE52 push 0x342E1C
    c.eax = R32(c.fs_base);  // 004ACE57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004ACE5D push eax
    W32(c.fs_base, c.esp);  // 004ACE5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004ACE65 sub esp, 0x20
    Push(c, c.esi);  // 004ACE68 push esi
    Push(c, c.edi);  // 004ACE69 push edi
    Push(c, 0x7F9000u);  // 004ACE6A push 0x7F9000
    c.ecx = c.esp + 0xCu;  // 004ACE6F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004ACE78);  // 004ACE73 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 004ACE78 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004ACE7C push eax
    W32(c.esp + 0x34u, 0x0u);  // 004ACE7D mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922494u), 0x004ACE8B);  // 004ACE85 call [0x00922494]
    c.esi = c.eax;  // 004ACE8B mov esi, eax
    Push(c, 0x0u);  // 004ACE8D push 0x00
    Push(c, c.esi);  // 004ACE8F push esi
    CallAt(c, R32(0x9224A4u), 0x004ACE96);  // 004ACE90 call [0x009224A4]
    Push(c, c.esi);  // 004ACE96 push esi
    CallAt(c, 0x0011E780, 0x004ACE9C);  // 004ACE97 call 0x0011E780
    c.esp = c.esp + 0x10u;  // 004ACE9C add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004ACE9F lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004ACEA3 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004ACEB0);  // 004ACEAB call 0x0011D640
    c.ecx = R32(0x921D04u);  // 004ACEB0 mov ecx, [0x00921D04]
    c.esi = R32(c.ecx + 0x988u);  // 004ACEB6 mov esi, [ecx+0x988]
    Push(c, 0x0u);  // 004ACEBC push 0x00
    Push(c, c.esi);  // 004ACEBE push esi
    CallAt(c, R32(0x9224A4u), 0x004ACEC5);  // 004ACEBF call [0x009224A4]
    Push(c, c.esi);  // 004ACEC5 push esi
    CallAt(c, 0x0011E780, 0x004ACECB);  // 004ACEC6 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 004ACECB add esp, 0x0C
    CallAt(c, 0x004A9390, 0x004ACED3);  // 004ACECE call 0x004A9390
    CallAt(c, 0x00476320, 0x004ACED8);  // 004ACED3 call 0x00476320
    CallAt(c, 0x004A97A0, 0x004ACEDD);  // 004ACED8 call 0x004A97A0
    CallAt(c, 0x004A9BB0, 0x004ACEE2);  // 004ACEDD call 0x004A9BB0
    c.eax = R32(0x921D04u);  // 004ACEE2 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004ACEE9 jz 0x004ACEF0
        c.eax = c.eax + 0x4u;  // 004ACEEB add eax, 0x04
        goto loc_004ACEF2;  // 004ACEEE jmp 0x004ACEF2
    }
    c.eax = 0u;  // 004ACEF0 xor eax, eax
loc_004ACEF2:
    c.eax = R32(c.eax);  // 004ACEF2 mov eax, [eax]
    Push(c, 0x9A07505Fu);  // 004ACEF4 push 0x9A07505F
    Push(c, c.eax);  // 004ACEF9 push eax
    CallAt(c, R32(0x9221A4u), 0x004ACF00);  // 004ACEFA call [0x009221A4]
    c.ecx = R32(0x921D04u);  // 004ACF00 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004ACF06 add esp, 0x08
    Push(c, 0x7F7C7Cu);  // 004ACF09 push 0x7F7C7C
    c.edx = c.esp + 0xCu;  // 004ACF0E lea edx, [esp+0x0C]
    c.esi = 0xD4F7F8B4u;  // 004ACF12 mov esi, 0xD4F7F8B4
    Push(c, c.edx);  // 004ACF17 push edx
    c.ecx = c.ecx + 0x488u;  // 004ACF18 add ecx, 0x488
    W32(c.esp + 0x10u, c.esi);  // 004ACF1E mov [esp+0x10], esi
    CallAt(c, 0x00461120, 0x004ACF27);  // 004ACF22 call 0x00461120
    c.ecx = c.eax;  // 004ACF27 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004ACF2E);  // 004ACF29 call 0x0011DD20
    c.edi = R32(0x921D04u);  // 004ACF2E mov edi, [0x00921D04]
    c.eax = c.esp + 0x8u;  // 004ACF34 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004ACF38 push eax
    c.ecx = c.esp + 0x14u;  // 004ACF39 lea ecx, [esp+0x14]
    c.edi = c.edi + 0x2E8u;  // 004ACF3D add edi, 0x2E8
    Push(c, c.ecx);  // 004ACF43 push ecx
    c.ecx = c.edi;  // 004ACF44 mov ecx, edi
    W32(c.esp + 0x10u, c.esi);  // 004ACF46 mov [esp+0x10], esi
    CallAt(c, 0x0045E6D0, 0x004ACF4F);  // 004ACF4A call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 004ACF4F mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 004ACF52 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 004ACF58 jnz 0x004ACF7B
        c.edx = R32(0x922EC0u);  // 004ACF5A mov edx, [0x00922EC0]
        c.eax = c.esp + 0x10u;  // 004ACF60 lea eax, [esp+0x10]
        Push(c, c.eax);  // 004ACF64 push eax
        c.ecx = c.esp + 0xCu;  // 004ACF65 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004ACF69 push ecx
        c.ecx = c.edi;  // 004ACF6A mov ecx, edi
        W32(c.esp + 0x18u, c.esi);  // 004ACF6C mov [esp+0x18], esi
        W32(c.esp + 0x1Cu, c.edx);  // 004ACF70 mov [esp+0x1C], edx
        CallAt(c, 0x004608A0, 0x004ACF79);  // 004ACF74 call 0x004608A0
        c.eax = R32(c.eax);  // 004ACF79 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 004ACF7B mov dword ptr [eax+0x0C], 0x03
    c.edi = R32(0x921D04u);  // 004ACF82 mov edi, [0x00921D04]
    c.edx = c.esp + 0x10u;  // 004ACF88 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004ACF8C push edx
    c.eax = c.esp + 0xCu;  // 004ACF8D lea eax, [esp+0x0C]
    c.edi = c.edi + 0x208u;  // 004ACF91 add edi, 0x208
    Push(c, c.eax);  // 004ACF97 push eax
    c.ecx = c.edi;  // 004ACF98 mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 004ACF9A mov [esp+0x18], esi
    CallAt(c, 0x0045E6D0, 0x004ACFA3);  // 004ACF9E call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 004ACFA3 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x8u);  // 004ACFA6 mov eax, [esp+0x08]
    if (c.eax == c.ecx) {  // 004ACFAC jnz 0x004ACFCF
        c.ecx = R32(0x922EC0u);  // 004ACFAE mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x10u;  // 004ACFB4 lea edx, [esp+0x10]
        Push(c, c.edx);  // 004ACFB8 push edx
        c.eax = c.esp + 0xCu;  // 004ACFB9 lea eax, [esp+0x0C]
        W32(c.esp + 0x18u, c.ecx);  // 004ACFBD mov [esp+0x18], ecx
        Push(c, c.eax);  // 004ACFC1 push eax
        c.ecx = c.edi;  // 004ACFC2 mov ecx, edi
        W32(c.esp + 0x18u, c.esi);  // 004ACFC4 mov [esp+0x18], esi
        CallAt(c, 0x004608A0, 0x004ACFCD);  // 004ACFC8 call 0x004608A0
        c.eax = R32(c.eax);  // 004ACFCD mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x6u);  // 004ACFCF mov dword ptr [eax+0x0C], 0x06
    c.edi = R32(0x921D04u);  // 004ACFD6 mov edi, [0x00921D04]
    c.ecx = c.esp + 0x10u;  // 004ACFDC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004ACFE0 push ecx
    c.edx = c.esp + 0xCu;  // 004ACFE1 lea edx, [esp+0x0C]
    c.edi = c.edi + 0x51Cu;  // 004ACFE5 add edi, 0x51C
    Push(c, c.edx);  // 004ACFEB push edx
    c.ecx = c.edi;  // 004ACFEC mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 004ACFEE mov [esp+0x18], esi
    CallAt(c, 0x004B19E0, 0x004ACFF7);  // 004ACFF2 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 004ACFF7 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x8u);  // 004ACFFA mov eax, [esp+0x08]
    if (c.eax == c.ecx) {  // 004AD000 jnz 0x004AD02F
        LoadSS(c, 0, R32(0x922EACu));  // 004AD002 movss xmm0, dword ptr [0x00922EAC]
        c.ecx = c.esp + 0x8u;  // 004AD00A lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 004AD00E push ecx
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004AD00F movss [esp+0x14], xmm0
        c.eax = R32(c.esp + 0x14u);  // 004AD015 mov eax, [esp+0x14]
        c.edx = c.esp + 0x1Cu;  // 004AD019 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004AD01D push edx
        c.ecx = c.edi;  // 004AD01E mov ecx, edi
        W32(c.esp + 0x10u, c.esi);  // 004AD020 mov [esp+0x10], esi
        W32(c.esp + 0x14u, c.eax);  // 004AD024 mov [esp+0x14], eax
        CallAt(c, 0x004B2620, 0x004AD02D);  // 004AD028 call 0x004B2620
        c.eax = R32(c.eax);  // 004AD02D mov eax, [eax]
    }
    LoadSS(c, 0, R32(0x83ECC8u));  // 004AD02F movss xmm0, dword ptr [0x0083ECC8]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 004AD037 movss [eax+0x0C], xmm0
    c.edi = R32(0x921D04u);  // 004AD03C mov edi, [0x00921D04]
    c.eax = c.esp + 0x10u;  // 004AD042 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004AD046 push eax
    c.ecx = c.esp + 0xCu;  // 004AD047 lea ecx, [esp+0x0C]
    c.edi = c.edi + 0x65Cu;  // 004AD04B add edi, 0x65C
    Push(c, c.ecx);  // 004AD051 push ecx
    c.ecx = c.edi;  // 004AD052 mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 004AD054 mov [esp+0x18], esi
    CallAt(c, 0x004B19E0, 0x004AD05D);  // 004AD058 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 004AD05D mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x8u);  // 004AD060 mov eax, [esp+0x08]
    if (c.eax == c.ecx) {  // 004AD066 jnz 0x004AD095
        LoadSS(c, 0, R32(0x922EACu));  // 004AD068 movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x8u;  // 004AD070 lea eax, [esp+0x08]
        Push(c, c.eax);  // 004AD074 push eax
        c.ecx = c.esp + 0x1Cu;  // 004AD075 lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004AD079 movss [esp+0x14], xmm0
        c.edx = R32(c.esp + 0x14u);  // 004AD07F mov edx, [esp+0x14]
        Push(c, c.ecx);  // 004AD083 push ecx
        c.ecx = c.edi;  // 004AD084 mov ecx, edi
        W32(c.esp + 0x10u, c.esi);  // 004AD086 mov [esp+0x10], esi
        W32(c.esp + 0x14u, c.edx);  // 004AD08A mov [esp+0x14], edx
        CallAt(c, 0x004B2620, 0x004AD093);  // 004AD08E call 0x004B2620
        c.eax = R32(c.eax);  // 004AD093 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 004AD095 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 004AD098 movss [eax+0x0C], xmm0
    c.edi = R32(0x921D04u);  // 004AD09D mov edi, [0x00921D04]
    c.edx = c.esp + 0x10u;  // 004AD0A3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004AD0A7 push edx
    c.eax = c.esp + 0xCu;  // 004AD0A8 lea eax, [esp+0x0C]
    c.edi = c.edi + 0x690u;  // 004AD0AC add edi, 0x690
    Push(c, c.eax);  // 004AD0B2 push eax
    c.ecx = c.edi;  // 004AD0B3 mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 004AD0B5 mov [esp+0x18], esi
    CallAt(c, 0x004B19E0, 0x004AD0BE);  // 004AD0B9 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 004AD0BE mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x8u);  // 004AD0C1 mov eax, [esp+0x08]
    if (c.eax == c.ecx) {  // 004AD0C7 jnz 0x004AD0F6
        LoadSS(c, 0, R32(0x922EACu));  // 004AD0C9 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004AD0D1 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 004AD0D7 mov ecx, [esp+0x10]
        c.edx = c.esp + 0x8u;  // 004AD0DB lea edx, [esp+0x08]
        Push(c, c.edx);  // 004AD0DF push edx
        c.eax = c.esp + 0x1Cu;  // 004AD0E0 lea eax, [esp+0x1C]
        W32(c.esp + 0x10u, c.ecx);  // 004AD0E4 mov [esp+0x10], ecx
        Push(c, c.eax);  // 004AD0E8 push eax
        c.ecx = c.edi;  // 004AD0E9 mov ecx, edi
        W32(c.esp + 0x10u, c.esi);  // 004AD0EB mov [esp+0x10], esi
        CallAt(c, 0x004B2620, 0x004AD0F4);  // 004AD0EF call 0x004B2620
        c.eax = R32(c.eax);  // 004AD0F4 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 004AD0F6 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 004AD0F9 movss [eax+0x0C], xmm0
    c.edi = R32(0x921D04u);  // 004AD0FE mov edi, [0x00921D04]
    c.ecx = c.esp + 0x10u;  // 004AD104 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004AD108 push ecx
    c.edx = c.esp + 0xCu;  // 004AD109 lea edx, [esp+0x0C]
    c.edi = c.edi + 0x7A0u;  // 004AD10D add edi, 0x7A0
    Push(c, c.edx);  // 004AD113 push edx
    c.ecx = c.edi;  // 004AD114 mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 004AD116 mov [esp+0x18], esi
    CallAt(c, 0x004B19E0, 0x004AD11F);  // 004AD11A call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 004AD11F mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x8u);  // 004AD122 mov eax, [esp+0x08]
    if (c.eax == c.ecx) {  // 004AD128 jnz 0x004AD157
        LoadSS(c, 0, R32(0x922EACu));  // 004AD12A movss xmm0, dword ptr [0x00922EAC]
        c.ecx = c.esp + 0x8u;  // 004AD132 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 004AD136 push ecx
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004AD137 movss [esp+0x14], xmm0
        c.eax = R32(c.esp + 0x14u);  // 004AD13D mov eax, [esp+0x14]
        c.edx = c.esp + 0x24u;  // 004AD141 lea edx, [esp+0x24]
        Push(c, c.edx);  // 004AD145 push edx
        c.ecx = c.edi;  // 004AD146 mov ecx, edi
        W32(c.esp + 0x10u, c.esi);  // 004AD148 mov [esp+0x10], esi
        W32(c.esp + 0x14u, c.eax);  // 004AD14C mov [esp+0x14], eax
        CallAt(c, 0x004B2620, 0x004AD155);  // 004AD150 call 0x004B2620
        c.eax = R32(c.eax);  // 004AD155 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 004AD157 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 004AD15A movss [eax+0x0C], xmm0
    c.eax = R32(0x921D04u);  // 004AD15F mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004AD166 jz 0x004AD16D
        c.ecx = c.eax + 0x4u;  // 004AD168 lea ecx, [eax+0x04]
        goto loc_004AD16F;  // 004AD16B jmp 0x004AD16F
    }
    c.ecx = 0u;  // 004AD16D xor ecx, ecx
loc_004AD16F:
    Push(c, c.ecx);  // 004AD16F push ecx
    c.eax = c.esp;  // 004AD170 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004AD172 mov byte ptr [eax], 0x01
    W32(c.esp + 0x14u, c.esp);  // 004AD175 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004AD179 push ecx
    c.eax = c.esp;  // 004AD17A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004AD17C mov [esp+0x18], esp
    Push(c, c.ecx);  // 004AD180 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 004AD181 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 004AD185 mov ecx, [ecx]
    c.eax = c.esp;  // 004AD187 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AD189 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004AD18D mov [eax], ecx
    CallAt(c, 0x00148CE0, 0x004AD194);  // 004AD18F call 0x00148CE0
    c.edx = R32(0x921D04u);  // 004AD194 mov edx, [0x00921D04]
    c.ecx = R32(c.esp + 0x34u);  // 004AD19A mov ecx, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 004AD19E add esp, 0x0C
    c.edi = Pop(c);  // 004AD1A1 pop edi
    W32(c.edx + 0x318u, 0x4801A0u);  // 004AD1A2 mov dword ptr [edx+0x318], 0x4801A0
    W32(c.fs_base, c.ecx);  // 004AD1AC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004AD1B3 pop esi
    c.esp = c.esp + 0x2Cu;  // 004AD1B4 add esp, 0x2C
    return Ret(c);  // 004AD1B7 ret
}

// BroLvl_oran_WaitTill_GetNode_targetname (004AD1C0): calls Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "node_event4_garage_run_door_cover_hawkins"), the script interface's GScr_SetGoalPosFromNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_oran_FindAndCall47CDE0 ("event4_convoy_leave_hanger_2", "convoy2"), BroLvl_oran_NamedEntCall922880 ("convoy2"), BroLvl_oran_FindAndCall47CDE0 ("event4_convoy_leave_hanger_3_0", "convoy3"), BroLvl_oran_NamedEntCall922880 ("convoy3"), Scr_WaitTill, Scr_Wait, BroLvl_oran_FindVehicleByTargetname ("convoy3"), ScrIface_Jump9E8, ScriptKeyTable_Set, BroLvl_oran_FindAndCall47CDE0 ("event4_convoy_leave_hanger_3_1", "convoy3"), BroLvl_oran_NamedEntCall922880 ("convoy3"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the bytes +0x2C, +0x10 of an object it holds (the level object for a notify); threads of BroLvl_oran_Event4PlaneStrafe, BroLvl_oran_Event4ConvoyLeaveHangarFlak, BroLvl_oran_Event4MgKillzone; in an SEH frame, its script strings released
void BroLvl_oran_WaitTill_GetNode_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004AD1C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004AD1C6 push 0xFFFFFFFF
    Push(c, 0x342E4Eu);  // 004AD1C8 push 0x342E4E
    Push(c, c.eax);  // 004AD1CD push eax
    c.eax = R32(0x921D04u);  // 004AD1CE mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 004AD1D3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004AD1DA sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 004AD1DF push esi
    Push(c, c.edi);  // 004AD1E0 push edi
    if (ua != 0) {  // 004AD1E1 jz 0x004AD1E8
        c.ecx = c.eax + 0x4u;  // 004AD1E3 lea ecx, [eax+0x04]
        goto loc_004AD1EA;  // 004AD1E6 jmp 0x004AD1EA
    }
    c.ecx = 0u;  // 004AD1E8 xor ecx, ecx
loc_004AD1EA:
    c.eax = 0x55D4C9A7u;  // 004AD1EA mov eax, 0x55D4C9A7
    Push(c, c.eax);  // 004AD1EF push eax
    Push(c, c.ecx);  // 004AD1F0 push ecx
    c.ecx = R32(c.ecx);  // 004AD1F1 mov ecx, [ecx]
    c.eax = c.esp;  // 004AD1F3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004AD1F5 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 004AD1F9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004AD200);  // 004AD1FB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004AD200 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004AD203 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004AD208 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AD211);  // 004AD20C call 0x0011EB50
    Push(c, 0x7FCBFCu);  // 004AD211 push 0x7FCBFC
    c.ecx = c.esp + 0x10u;  // 004AD216 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0x0u);  // 004AD21A mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x004AD227);  // 004AD222 call 0x0011EB50
    Push(c, 0x0u);  // 004AD227 push 0x00
    Push(c, 0x0u);  // 004AD229 push 0x00
    c.edx = c.esp + 0x18u;  // 004AD22B lea edx, [esp+0x18]
    Push(c, c.edx);  // 004AD22F push edx
    c.eax = c.esp + 0x18u;  // 004AD230 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004AD234 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 004AD235 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221CCu), 0x004AD240);  // 004AD23A call [0x009221CC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004AD240 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 004AD243 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x8u, c.eax);  // 004AD248 mov [esp+0x08], eax
    if (ua == ub) {  // 004AD24C jnz 0x004AD256
        W32(c.esp + 0x8u, 0x0u);  // 004AD24E mov dword ptr [esp+0x08], 0x00
    }
    c.ecx = R32(0x921D04u);  // 004AD256 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x85Cu);  // 004AD25C mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x8u;  // 004AD262 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004AD266 push edx
    Push(c, c.eax);  // 004AD267 push eax
    CallAt(c, R32(0x922688u), 0x004AD26E);  // 004AD268 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004AD26E add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 004AD271 lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 004AD275 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x004AD27F);  // 004AD27A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004AD27F lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.edi);  // 004AD283 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x004AD28C);  // 004AD287 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004AD28C mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004AD293 jz 0x004AD29A
        c.eax = c.eax + 0x4u;  // 004AD295 add eax, 0x04
        goto loc_004AD29C;  // 004AD298 jmp 0x004AD29C
    }
    c.eax = 0u;  // 004AD29A xor eax, eax
loc_004AD29C:
    c.esi = R32(c.eax);  // 004AD29C mov esi, [eax]
    Push(c, 0xCu);  // 004AD29E push 0x0C
    CallAt(c, R32(0x922928u), 0x004AD2A6);  // 004AD2A0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AD2A6 add esp, 0x04
    if (c.eax != 0) {  // 004AD2AB jz 0x004AD2BF
        W32(c.eax, 0x7F5BA0u);  // 004AD2AD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4AAB60u);  // 004AD2B3 mov dword ptr [eax+0x04], 0x4AAB60
        W32(c.eax + 0x8u, c.esi);  // 004AD2BA mov [eax+0x08], esi
        goto loc_004AD2C1;  // 004AD2BD jmp 0x004AD2C1
    }
    c.eax = 0u;  // 004AD2BF xor eax, eax
loc_004AD2C1:
    Push(c, 0x0u);  // 004AD2C1 push 0x00
    Push(c, c.eax);  // 004AD2C3 push eax
    Push(c, c.esi);  // 004AD2C4 push esi
    Push(c, 0x0u);  // 004AD2C5 push 0x00
    Push(c, 0x0u);  // 004AD2C7 push 0x00
    Push(c, 0x0u);  // 004AD2C9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AD2D1);  // 004AD2CB call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004AD2D1 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004AD2D6 add esp, 0x18
    if (c.eax != 0) {  // 004AD2DB jz 0x004AD2E2
        c.eax = c.eax + 0x4u;  // 004AD2DD add eax, 0x04
        goto loc_004AD2E4;  // 004AD2E0 jmp 0x004AD2E4
    }
    c.eax = 0u;  // 004AD2E2 xor eax, eax
loc_004AD2E4:
    c.esi = R32(c.eax);  // 004AD2E4 mov esi, [eax]
    Push(c, 0xCu);  // 004AD2E6 push 0x0C
    CallAt(c, R32(0x922928u), 0x004AD2EE);  // 004AD2E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AD2EE add esp, 0x04
    if (c.eax != 0) {  // 004AD2F3 jz 0x004AD307
        W32(c.eax, 0x7F5BA0u);  // 004AD2F5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x480F10u);  // 004AD2FB mov dword ptr [eax+0x04], 0x480F10
        W32(c.eax + 0x8u, c.esi);  // 004AD302 mov [eax+0x08], esi
        goto loc_004AD309;  // 004AD305 jmp 0x004AD309
    }
    c.eax = 0u;  // 004AD307 xor eax, eax
loc_004AD309:
    Push(c, 0x0u);  // 004AD309 push 0x00
    Push(c, c.eax);  // 004AD30B push eax
    Push(c, c.esi);  // 004AD30C push esi
    Push(c, 0x0u);  // 004AD30D push 0x00
    Push(c, 0x0u);  // 004AD30F push 0x00
    Push(c, 0x0u);  // 004AD311 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AD319);  // 004AD313 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 004AD319 add esp, 0x14
    c.ecx = c.esp;  // 004AD31C mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004AD31E mov [esp+0x14], esp
    Push(c, 0x7FCBDCu);  // 004AD322 push 0x7FCBDC
    CallAt(c, 0x0011EB50, 0x004AD32C);  // 004AD327 call 0x0011EB50
    Push(c, c.ecx);  // 004AD32C push ecx
    c.ecx = c.esp;  // 004AD32D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004AD32F mov [esp+0x14], esp
    Push(c, 0x7FA264u);  // 004AD333 push 0x7FA264
    W32(c.esp + 0x28u, 0x2u);  // 004AD338 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011EB50, 0x004AD345);  // 004AD340 call 0x0011EB50
    W32(c.esp + 0x24u, c.edi);  // 004AD345 mov [esp+0x24], edi
    CallAt(c, 0x00481F50, 0x004AD34E);  // 004AD349 call 0x00481F50
    c.esp = c.esp + 0x4u;  // 004AD34E add esp, 0x04
    c.ecx = c.esp;  // 004AD351 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004AD353 mov [esp+0x14], esp
    Push(c, 0x7FA264u);  // 004AD357 push 0x7FA264
    CallAt(c, 0x0011EB50, 0x004AD361);  // 004AD35C call 0x0011EB50
    CallAt(c, 0x0047CF60, 0x004AD366);  // 004AD361 call 0x0047CF60
    c.ecx = c.esp;  // 004AD366 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004AD368 mov [esp+0x14], esp
    Push(c, 0x7FCBBCu);  // 004AD36C push 0x7FCBBC
    CallAt(c, 0x0011EB50, 0x004AD376);  // 004AD371 call 0x0011EB50
    Push(c, c.ecx);  // 004AD376 push ecx
    c.ecx = c.esp;  // 004AD377 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004AD379 mov [esp+0x14], esp
    Push(c, 0x7FA63Cu);  // 004AD37D push 0x7FA63C
    W32(c.esp + 0x28u, 0x3u);  // 004AD382 mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0011EB50, 0x004AD38F);  // 004AD38A call 0x0011EB50
    W32(c.esp + 0x24u, c.edi);  // 004AD38F mov [esp+0x24], edi
    CallAt(c, 0x00481F50, 0x004AD398);  // 004AD393 call 0x00481F50
    c.esp = c.esp + 0x4u;  // 004AD398 add esp, 0x04
    c.ecx = c.esp;  // 004AD39B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004AD39D mov [esp+0x14], esp
    Push(c, 0x7FA63Cu);  // 004AD3A1 push 0x7FA63C
    CallAt(c, 0x0011EB50, 0x004AD3AB);  // 004AD3A6 call 0x0011EB50
    CallAt(c, 0x0047CF60, 0x004AD3B0);  // 004AD3AB call 0x0047CF60
    c.eax = R32(0x921D04u);  // 004AD3B0 mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 004AD3B5 add esp, 0x04
    if (c.eax != 0) {  // 004AD3BA jz 0x004AD3C1
        c.ecx = c.eax + 0x4u;  // 004AD3BC lea ecx, [eax+0x04]
        goto loc_004AD3C3;  // 004AD3BF jmp 0x004AD3C3
    }
    c.ecx = 0u;  // 004AD3C1 xor ecx, ecx
loc_004AD3C3:
    c.eax = 0x49719C50u;  // 004AD3C3 mov eax, 0x49719C50
    Push(c, c.eax);  // 004AD3C8 push eax
    Push(c, c.ecx);  // 004AD3C9 push ecx
    c.ecx = R32(c.ecx);  // 004AD3CA mov ecx, [ecx]
    c.eax = c.esp;  // 004AD3CC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004AD3CE mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 004AD3D2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004AD3D9);  // 004AD3D4 call 0x0011E570
    Push(c, 0x40A00000u);  // 004AD3D9 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004AD3E3);  // 004AD3DE call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004AD3E3 add esp, 0x08
    c.ecx = c.esp;  // 004AD3E6 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004AD3E8 mov [esp+0x14], esp
    Push(c, 0x7FA63Cu);  // 004AD3EC push 0x7FA63C
    CallAt(c, 0x0011EB50, 0x004AD3F6);  // 004AD3F1 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 004AD3F6 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004AD3FA push edx
    CallAt(c, 0x0047CCC0, 0x004AD400);  // 004AD3FB call 0x0047CCC0
    c.eax = R32(c.eax);  // 004AD400 mov eax, [eax]
    Push(c, c.eax);  // 004AD402 push eax
    CallAt(c, 0x0011DB20, 0x004AD408);  // 004AD403 call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 004AD408 add esp, 0x0C
    if (c.eax == 0) {  // 004AD40D jnz 0x004AD414
        c.eax = 0x922E94u;  // 004AD40F mov eax, 0x922E94
    }
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 004AD414 mov byte ptr [esp+0x10], 0x01
    c.ecx = R32(c.esp + 0x10u);  // 004AD419 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 004AD41D push ecx
    Push(c, 0x6E4EE086u);  // 004AD41E push 0x6E4EE086
    c.ecx = c.eax;  // 004AD423 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x004AD42A);  // 004AD425 call 0x0011EA10
    Push(c, c.ecx);  // 004AD42A push ecx
    c.ecx = c.esp;  // 004AD42B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004AD42D mov [esp+0x14], esp
    Push(c, 0x7FCB9Cu);  // 004AD431 push 0x7FCB9C
    CallAt(c, 0x0011EB50, 0x004AD43B);  // 004AD436 call 0x0011EB50
    Push(c, c.ecx);  // 004AD43B push ecx
    c.ecx = c.esp;  // 004AD43C mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004AD43E mov [esp+0x14], esp
    Push(c, 0x7FA63Cu);  // 004AD442 push 0x7FA63C
    W32(c.esp + 0x28u, 0x4u);  // 004AD447 mov dword ptr [esp+0x28], 0x04
    CallAt(c, 0x0011EB50, 0x004AD454);  // 004AD44F call 0x0011EB50
    W32(c.esp + 0x24u, c.edi);  // 004AD454 mov [esp+0x24], edi
    CallAt(c, 0x00481F50, 0x004AD45D);  // 004AD458 call 0x00481F50
    c.esp = c.esp + 0x4u;  // 004AD45D add esp, 0x04
    c.ecx = c.esp;  // 004AD460 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004AD462 mov [esp+0x14], esp
    Push(c, 0x7FA63Cu);  // 004AD466 push 0x7FA63C
    CallAt(c, 0x0011EB50, 0x004AD470);  // 004AD46B call 0x0011EB50
    CallAt(c, 0x0047CF60, 0x004AD475);  // 004AD470 call 0x0047CF60
    c.eax = R32(0x921D04u);  // 004AD475 mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 004AD47A add esp, 0x04
    if (c.eax != 0) {  // 004AD47F jz 0x004AD486
        c.ecx = c.eax + 0x4u;  // 004AD481 lea ecx, [eax+0x04]
        goto loc_004AD488;  // 004AD484 jmp 0x004AD488
    }
    c.ecx = 0u;  // 004AD486 xor ecx, ecx
loc_004AD488:
    c.edx = R32(c.ecx);  // 004AD488 mov edx, [ecx]
    c.eax = 0x4B719C50u;  // 004AD48A mov eax, 0x4B719C50
    Push(c, c.eax);  // 004AD48F push eax
    Push(c, c.ecx);  // 004AD490 push ecx
    c.eax = c.esp;  // 004AD491 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004AD493 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 004AD497 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004AD49E);  // 004AD499 call 0x0011E570
    c.eax = R32(0x921D04u);  // 004AD49E mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004AD4A3 add esp, 0x08
    if (c.eax != 0) {  // 004AD4A8 jz 0x004AD4AF
        c.eax = c.eax + 0x4u;  // 004AD4AA add eax, 0x04
        goto loc_004AD4B1;  // 004AD4AD jmp 0x004AD4B1
    }
    c.eax = 0u;  // 004AD4AF xor eax, eax
loc_004AD4B1:
    c.esi = R32(c.eax);  // 004AD4B1 mov esi, [eax]
    Push(c, 0xCu);  // 004AD4B3 push 0x0C
    CallAt(c, R32(0x922928u), 0x004AD4BB);  // 004AD4B5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AD4BB add esp, 0x04
    if (c.eax != 0) {  // 004AD4C0 jz 0x004AD4D4
        W32(c.eax, 0x7F5BA0u);  // 004AD4C2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4812D0u);  // 004AD4C8 mov dword ptr [eax+0x04], 0x4812D0
        W32(c.eax + 0x8u, c.esi);  // 004AD4CF mov [eax+0x08], esi
        goto loc_004AD4D6;  // 004AD4D2 jmp 0x004AD4D6
    }
    c.eax = 0u;  // 004AD4D4 xor eax, eax
loc_004AD4D6:
    Push(c, 0x0u);  // 004AD4D6 push 0x00
    Push(c, c.eax);  // 004AD4D8 push eax
    Push(c, c.esi);  // 004AD4D9 push esi
    Push(c, 0x0u);  // 004AD4DA push 0x00
    Push(c, 0x0u);  // 004AD4DC push 0x00
    Push(c, 0x0u);  // 004AD4DE push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AD4E6);  // 004AD4E0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 004AD4E6 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 004AD4EA add esp, 0x18
    c.edi = Pop(c);  // 004AD4ED pop edi
    W32(c.fs_base, c.ecx);  // 004AD4EE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004AD4F5 pop esi
    c.esp = c.esp + 0x18u;  // 004AD4F6 add esp, 0x18
    return Ret(c);  // 004AD4F9 ret
}

// BroLvl_oran_HandleSkipto (004AD500): calls ScrCall_GScr_GetCvar ("checkpoint") (2 times), ScrCall_GScr_GetCvar ("barracks_start", "checkpoint"), ScrCall_GScr_GetCvar ("hangers_start", "checkpoint"), ScrCall_GScr_GetCvar ("hangers_half", "checkpoint"), ScrCall_GScr_GetCvar ("supply_depot", "checkpoint"), ScrCall_GScr_GetCvar ("flakvierling", "skipto"), ScrCall_GScr_GetCvar ("skip1", "skipto"), ScrCall_GScr_GetCvar ("skip2", "skipto"), ScrCall_GScr_GetCvar ("skip3", "skipto"), ScrCall_GScr_GetCvar ("skip4", "skipto"), the script interface's GScr_RestorePlayerLoadout ("skip5"), BroLvl_oran_PlayerStrings, BroLvl_oran_CheckpointBarracks, BroLvl_oran_CheckpointHangars, BroLvl_oran_Hangar3Squad, BroLvl_oran_CheckpointEvent5, BroLvl_oran_CheckpointControlTower, Scr_WaitTill; sets to 1 the bytes +0x260, +0x30, +0x9A8, +0x9A8, +0x9A8, +0x9A8, +0x9A8 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_HandleSkipto(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004AD500 push 0xFFFFFFFF
    Push(c, 0x342EB0u);  // 004AD502 push 0x342EB0
    c.eax = R32(c.fs_base);  // 004AD507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004AD50D push eax
    W32(c.fs_base, c.esp);  // 004AD50E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004AD515 sub esp, 0x0C
    c.eax = R32(0x921D04u);  // 004AD518 mov eax, [0x00921D04]
    LoadSS(c, 0, R32(0x83EB20u));  // 004AD51D movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax + 0x5ACu, c.xmm[0].u[0]);  // 004AD525 movss [eax+0x5AC], xmm0
    c.ecx = R32(0x921D04u);  // 004AD52D mov ecx, [0x00921D04]
    Push(c, c.ebx);  // 004AD533 push ebx
    W8(c.ecx + 0x260u, uint8_t(0x1u));  // 004AD534 mov byte ptr [ecx+0x260], 0x01
    c.edx = R32(0x921D04u);  // 004AD53B mov edx, [0x00921D04]
    c.eax = c.esp + 0x4u;  // 004AD541 lea eax, [esp+0x04]
    Push(c, 0x8353B8u);  // 004AD545 push 0x8353B8
    Push(c, c.eax);  // 004AD54A push eax
    W32(c.edx + 0x95Cu, 0x0u);  // 004AD54B mov dword ptr [edx+0x95C], 0x00
    CallAt(c, 0x0011A6B0, 0x004AD55A);  // 004AD555 call 0x0011A6B0
    c.ecx = c.esp + 0x10u;  // 004AD55A lea ecx, [esp+0x10]
    Push(c, 0x8353B8u);  // 004AD55E push 0x8353B8
    Push(c, c.ecx);  // 004AD563 push ecx
    W32(c.esp + 0x28u, 0x0u);  // 004AD564 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011A6B0, 0x004AD571);  // 004AD56C call 0x0011A6B0
    Push(c, 0x7FC7E4u);  // 004AD571 push 0x7FC7E4
    Push(c, c.eax);  // 004AD576 push eax
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004AD577 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D7C0, 0x004AD581);  // 004AD57C call 0x0011D7C0
    c.esp = c.esp + 0x18u;  // 004AD581 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 004AD584 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AD588 mov bl, al
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004AD58A mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004AD594);  // 004AD58F call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004AD596 jz 0x004AD5B4
        c.edx = R32(0x921D04u);  // 004AD598 mov edx, [0x00921D04]
        W8(c.edx + 0x9A8u, uint8_t(0x1u));  // 004AD59E mov byte ptr [edx+0x9A8], 0x01
        c.eax = R32(0x921D04u);  // 004AD5A5 mov eax, [0x00921D04]
        W32(c.eax + 0x95Cu, 0x1u);  // 004AD5AA mov dword ptr [eax+0x95C], 0x01
    }
    c.ecx = c.esp + 0x8u;  // 004AD5B4 lea ecx, [esp+0x08]
    Push(c, 0x8353B8u);  // 004AD5B8 push 0x8353B8
    Push(c, c.ecx);  // 004AD5BD push ecx
    CallAt(c, 0x0011A6B0, 0x004AD5C3);  // 004AD5BE call 0x0011A6B0
    Push(c, 0x7FB7D8u);  // 004AD5C3 push 0x7FB7D8
    Push(c, c.eax);  // 004AD5C8 push eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 004AD5C9 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D7C0, 0x004AD5D3);  // 004AD5CE call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 004AD5D3 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004AD5D6 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AD5DA mov bl, al
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004AD5DC mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004AD5E6);  // 004AD5E1 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004AD5E8 jz 0x004AD606
        c.edx = R32(0x921D04u);  // 004AD5EA mov edx, [0x00921D04]
        W8(c.edx + 0x9A8u, uint8_t(0x1u));  // 004AD5F0 mov byte ptr [edx+0x9A8], 0x01
        c.eax = R32(0x921D04u);  // 004AD5F7 mov eax, [0x00921D04]
        W32(c.eax + 0x95Cu, 0x2u);  // 004AD5FC mov dword ptr [eax+0x95C], 0x02
    }
    c.ecx = c.esp + 0x8u;  // 004AD606 lea ecx, [esp+0x08]
    Push(c, 0x8353B8u);  // 004AD60A push 0x8353B8
    Push(c, c.ecx);  // 004AD60F push ecx
    CallAt(c, 0x0011A6B0, 0x004AD615);  // 004AD610 call 0x0011A6B0
    Push(c, 0x7FACA4u);  // 004AD615 push 0x7FACA4
    Push(c, c.eax);  // 004AD61A push eax
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 004AD61B mov byte ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D7C0, 0x004AD625);  // 004AD620 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 004AD625 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004AD628 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AD62C mov bl, al
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004AD62E mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004AD638);  // 004AD633 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004AD63A jz 0x004AD658
        c.edx = R32(0x921D04u);  // 004AD63C mov edx, [0x00921D04]
        W8(c.edx + 0x9A8u, uint8_t(0x1u));  // 004AD642 mov byte ptr [edx+0x9A8], 0x01
        c.eax = R32(0x921D04u);  // 004AD649 mov eax, [0x00921D04]
        W32(c.eax + 0x95Cu, 0x3u);  // 004AD64E mov dword ptr [eax+0x95C], 0x03
    }
    c.ecx = c.esp + 0x8u;  // 004AD658 lea ecx, [esp+0x08]
    Push(c, 0x8353B8u);  // 004AD65C push 0x8353B8
    Push(c, c.ecx);  // 004AD661 push ecx
    CallAt(c, 0x0011A6B0, 0x004AD667);  // 004AD662 call 0x0011A6B0
    Push(c, 0x7FC970u);  // 004AD667 push 0x7FC970
    Push(c, c.eax);  // 004AD66C push eax
    W8(c.esp + 0x28u, uint8_t(0x4u));  // 004AD66D mov byte ptr [esp+0x28], 0x04
    CallAt(c, 0x0011D7C0, 0x004AD677);  // 004AD672 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 004AD677 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004AD67A lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AD67E mov bl, al
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004AD680 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004AD68A);  // 004AD685 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004AD68C jz 0x004AD6AA
        c.edx = R32(0x921D04u);  // 004AD68E mov edx, [0x00921D04]
        W8(c.edx + 0x9A8u, uint8_t(0x1u));  // 004AD694 mov byte ptr [edx+0x9A8], 0x01
        c.eax = R32(0x921D04u);  // 004AD69B mov eax, [0x00921D04]
        W32(c.eax + 0x95Cu, 0x4u);  // 004AD6A0 mov dword ptr [eax+0x95C], 0x04
    }
    c.ecx = c.esp + 0x8u;  // 004AD6AA lea ecx, [esp+0x08]
    Push(c, 0x8353B8u);  // 004AD6AE push 0x8353B8
    Push(c, c.ecx);  // 004AD6B3 push ecx
    CallAt(c, 0x0011A6B0, 0x004AD6B9);  // 004AD6B4 call 0x0011A6B0
    Push(c, 0x7F49C4u);  // 004AD6B9 push 0x7F49C4
    Push(c, c.eax);  // 004AD6BE push eax
    W8(c.esp + 0x28u, uint8_t(0x5u));  // 004AD6BF mov byte ptr [esp+0x28], 0x05
    CallAt(c, 0x0011D7C0, 0x004AD6C9);  // 004AD6C4 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 004AD6C9 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004AD6CC lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AD6D0 mov bl, al
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004AD6D2 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004AD6DC);  // 004AD6D7 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004AD6DE jz 0x004AD6FC
        c.edx = R32(0x921D04u);  // 004AD6E0 mov edx, [0x00921D04]
        W8(c.edx + 0x9A8u, uint8_t(0x1u));  // 004AD6E6 mov byte ptr [edx+0x9A8], 0x01
        c.eax = R32(0x921D04u);  // 004AD6ED mov eax, [0x00921D04]
        W32(c.eax + 0x95Cu, 0x5u);  // 004AD6F2 mov dword ptr [eax+0x95C], 0x05
    }
    c.ecx = R32(0x921D04u);  // 004AD6FC mov ecx, [0x00921D04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x9A8u)));  // 004AD702 mov al, byte ptr [ecx+0x9A8]
    if ((c.eax & 0xFF) != 0) goto loc_004AD86C;  // 004AD70A jnz 0x004AD86C
    c.edx = c.esp + 0x8u;  // 004AD710 lea edx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 004AD714 push 0x7F4CCC
    Push(c, c.edx);  // 004AD719 push edx
    CallAt(c, 0x0011A6B0, 0x004AD71F);  // 004AD71A call 0x0011A6B0
    Push(c, 0x7FCC38u);  // 004AD71F push 0x7FCC38
    Push(c, c.eax);  // 004AD724 push eax
    W8(c.esp + 0x28u, uint8_t(0x6u));  // 004AD725 mov byte ptr [esp+0x28], 0x06
    CallAt(c, 0x0011D7C0, 0x004AD72F);  // 004AD72A call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 004AD72F add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004AD732 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AD736 mov bl, al
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004AD738 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004AD742);  // 004AD73D call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004AD744 jz 0x004AD755
        c.eax = R32(0x921D04u);  // 004AD746 mov eax, [0x00921D04]
        W32(c.eax + 0x95Cu, 0x1u);  // 004AD74B mov dword ptr [eax+0x95C], 0x01
    }
    c.ecx = c.esp + 0x8u;  // 004AD755 lea ecx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 004AD759 push 0x7F4CCC
    Push(c, c.ecx);  // 004AD75E push ecx
    CallAt(c, 0x0011A6B0, 0x004AD764);  // 004AD75F call 0x0011A6B0
    Push(c, 0x7FCC30u);  // 004AD764 push 0x7FCC30
    Push(c, c.eax);  // 004AD769 push eax
    W8(c.esp + 0x28u, uint8_t(0x7u));  // 004AD76A mov byte ptr [esp+0x28], 0x07
    CallAt(c, 0x0011D7C0, 0x004AD774);  // 004AD76F call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 004AD774 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004AD777 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AD77B mov bl, al
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004AD77D mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004AD787);  // 004AD782 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004AD789 jz 0x004AD79B
        c.edx = R32(0x921D04u);  // 004AD78B mov edx, [0x00921D04]
        W32(c.edx + 0x95Cu, 0x2u);  // 004AD791 mov dword ptr [edx+0x95C], 0x02
    }
    c.eax = c.esp + 0x8u;  // 004AD79B lea eax, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 004AD79F push 0x7F4CCC
    Push(c, c.eax);  // 004AD7A4 push eax
    CallAt(c, 0x0011A6B0, 0x004AD7AA);  // 004AD7A5 call 0x0011A6B0
    Push(c, 0x7FB5D4u);  // 004AD7AA push 0x7FB5D4
    Push(c, c.eax);  // 004AD7AF push eax
    W8(c.esp + 0x28u, uint8_t(0x8u));  // 004AD7B0 mov byte ptr [esp+0x28], 0x08
    CallAt(c, 0x0011D7C0, 0x004AD7BA);  // 004AD7B5 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 004AD7BA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004AD7BD lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AD7C1 mov bl, al
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004AD7C3 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004AD7CD);  // 004AD7C8 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004AD7CF jz 0x004AD7E1
        c.ecx = R32(0x921D04u);  // 004AD7D1 mov ecx, [0x00921D04]
        W32(c.ecx + 0x95Cu, 0x3u);  // 004AD7D7 mov dword ptr [ecx+0x95C], 0x03
    }
    c.edx = c.esp + 0x8u;  // 004AD7E1 lea edx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 004AD7E5 push 0x7F4CCC
    Push(c, c.edx);  // 004AD7EA push edx
    CallAt(c, 0x0011A6B0, 0x004AD7F0);  // 004AD7EB call 0x0011A6B0
    Push(c, 0x7FCC28u);  // 004AD7F0 push 0x7FCC28
    Push(c, c.eax);  // 004AD7F5 push eax
    W8(c.esp + 0x28u, uint8_t(0x9u));  // 004AD7F6 mov byte ptr [esp+0x28], 0x09
    CallAt(c, 0x0011D7C0, 0x004AD800);  // 004AD7FB call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 004AD800 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004AD803 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AD807 mov bl, al
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004AD809 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004AD813);  // 004AD80E call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004AD815 jz 0x004AD826
        c.eax = R32(0x921D04u);  // 004AD817 mov eax, [0x00921D04]
        W32(c.eax + 0x95Cu, 0x4u);  // 004AD81C mov dword ptr [eax+0x95C], 0x04
    }
    c.ecx = c.esp + 0x8u;  // 004AD826 lea ecx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 004AD82A push 0x7F4CCC
    Push(c, c.ecx);  // 004AD82F push ecx
    CallAt(c, 0x0011A6B0, 0x004AD835);  // 004AD830 call 0x0011A6B0
    Push(c, 0x7F9B14u);  // 004AD835 push 0x7F9B14
    Push(c, c.eax);  // 004AD83A push eax
    W8(c.esp + 0x28u, uint8_t(0xAu));  // 004AD83B mov byte ptr [esp+0x28], 0x0A
    CallAt(c, 0x0011D7C0, 0x004AD845);  // 004AD840 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 004AD845 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004AD848 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AD84C mov bl, al
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004AD84E mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004AD858);  // 004AD853 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004AD86C;  // 004AD85A jz 0x004AD86C
    c.edx = R32(0x921D04u);  // 004AD85C mov edx, [0x00921D04]
    W32(c.edx + 0x95Cu, 0x5u);  // 004AD862 mov dword ptr [edx+0x95C], 0x05
loc_004AD86C:
    c.eax = R32(0x921D04u);  // 004AD86C mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x95Cu);  // 004AD871 mov ecx, [eax+0x95C]
    if (c.ecx == 0) goto loc_004AD911;  // 004AD879 jz 0x004AD911
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9A8u)));  // 004AD87F mov cl, byte ptr [eax+0x9A8]
    if ((c.ecx & 0xFF) != 0) {  // 004AD887 jz 0x004AD891
        CallAt(c, R32(0x922324u), 0x004AD88F);  // 004AD889 call [0x00922324]
        goto loc_004AD896;  // 004AD88F jmp 0x004AD896
    }
    CallAt(c, 0x0046A930, 0x004AD896);  // 004AD891 call 0x0046A930
loc_004AD896:
    c.eax = R32(0x921D04u);  // 004AD896 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x95Cu);  // 004AD89B mov eax, [eax+0x95C]
    if (c.eax == 0x1u) {  // 004AD8A4 jnz 0x004AD8AD
        CallAt(c, 0x004AB870, 0x004AD8AB);  // 004AD8A6 call 0x004AB870
        goto loc_004AD8DB;  // 004AD8AB jmp 0x004AD8DB
    }
    if (c.eax == 0x2u) {  // 004AD8B0 jnz 0x004AD8B9
        CallAt(c, 0x004A7180, 0x004AD8B7);  // 004AD8B2 call 0x004A7180
        goto loc_004AD8DB;  // 004AD8B7 jmp 0x004AD8DB
    }
    if (c.eax == 0x3u) {  // 004AD8BC jnz 0x004AD8C5
        CallAt(c, 0x0048ED30, 0x004AD8C3);  // 004AD8BE call 0x0048ED30
        goto loc_004AD8DB;  // 004AD8C3 jmp 0x004AD8DB
    }
    if (c.eax == 0x4u) {  // 004AD8C8 jnz 0x004AD8D1
        CallAt(c, 0x004A7B90, 0x004AD8CF);  // 004AD8CA call 0x004A7B90
        goto loc_004AD8DB;  // 004AD8CF jmp 0x004AD8DB
    }
    if (c.eax != 0x5u) goto loc_004AD8DB;  // 004AD8D4 jnz 0x004AD8DB
    CallAt(c, 0x004A89F0, 0x004AD8DB);  // 004AD8D6 call 0x004A89F0
loc_004AD8DB:
    c.ecx = R32(0x921D04u);  // 004AD8DB mov ecx, [0x00921D04]
    W8(c.ecx + 0x260u, uint8_t(0x0u));  // 004AD8E1 mov byte ptr [ecx+0x260], 0x00
    c.eax = R32(0x921D04u);  // 004AD8E8 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004AD8EF jz 0x004AD8F6
        c.eax = c.eax + 0x4u;  // 004AD8F1 add eax, 0x04
        goto loc_004AD8F8;  // 004AD8F4 jmp 0x004AD8F8
    }
    c.eax = 0u;  // 004AD8F6 xor eax, eax
loc_004AD8F8:
    c.edx = R32(c.eax);  // 004AD8F8 mov edx, [eax]
    c.ecx = 0xD06E3679u;  // 004AD8FA mov ecx, 0xD06E3679
    Push(c, c.ecx);  // 004AD8FF push ecx
    Push(c, c.ecx);  // 004AD900 push ecx
    c.ecx = c.esp;  // 004AD901 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004AD903 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 004AD907 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x004AD90E);  // 004AD909 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004AD90E add esp, 0x08
loc_004AD911:
    c.ecx = c.esp + 0x4u;  // 004AD911 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004AD915 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004AD922);  // 004AD91D call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 004AD922 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004AD926 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004AD92D pop ebx
    c.esp = c.esp + 0x18u;  // 004AD92E add esp, 0x18
    return Ret(c);  // 004AD931 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00472090) { decomp::BroLvl_oran_Event3WindowExplode(ctx); }
DECOMP_FUNC(00477DB0) { decomp::BroLvl_oran_DynArray_Resize_ScrSentient_SetFloat_18_targetname(ctx); }
DECOMP_FUNC(00478FC0) { decomp::BroLvl_oran_Event4GarageRun(ctx); }
DECOMP_FUNC(0047F3A0) { decomp::BroLvl_oran_Event2TowerPanzerGuy(ctx); }
DECOMP_FUNC(004802C0) { decomp::BroLvl_oran_EndOn_SetCvar_cl_stanceTemp(ctx); }
DECOMP_FUNC(004847B0) { decomp::BroLvl_oran_GuardTowerDestroy(ctx); }
DECOMP_FUNC(00484C30) { decomp::BroLvl_oran_EndOn_HashScriptString_event3_table_enemy(ctx); }
DECOMP_FUNC(00490000) { decomp::BroLvl_oran_Event4PlaneBuzzSpawn(ctx); }
DECOMP_FUNC(00490C40) { decomp::BroLvl_oran_SoldierOpenDoorQuiet(ctx); }
DECOMP_FUNC(0049C690) { decomp::BroLvl_oran_Event4PlaneBuzz(ctx); }
DECOMP_FUNC(004A4BD0) { decomp::Bro_oran_event3__Out_Of_Convoy_2(ctx); }
DECOMP_FUNC(004ACE50) { decomp::BroLvl_oran_IntroCutscene(ctx); }
DECOMP_FUNC(004AD1C0) { decomp::BroLvl_oran_WaitTill_GetNode_targetname(ctx); }
DECOMP_FUNC(004AD500) { decomp::BroLvl_oran_HandleSkipto(ctx); }
