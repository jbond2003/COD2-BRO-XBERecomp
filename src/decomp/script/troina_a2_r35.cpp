// script / TROINA mission section, agent 2 round 35: troina level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_troina_GetOrigin_ForceShoot (006651B0): calls the script interface's ScrEnt_GetOrigin, BroScr_ForceShoot; in an SEH frame, its script strings released
void BroLvl_troina_GetOrigin_ForceShoot(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006651B0 push 0xFFFFFFFF
    Push(c, 0x358DB8u);  // 006651B2 push 0x358DB8
    c.eax = R32(c.fs_base);  // 006651B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006651BD push eax
    W32(c.fs_base, c.esp);  // 006651BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006651C5 sub esp, 0x18
    Push(c, c.ecx);  // 006651C8 push ecx
    c.eax = c.esp;  // 006651C9 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 006651CB mov [esp+0x04], esp
    Push(c, c.ecx);  // 006651CF push ecx
    W32(c.eax, 0x1u);  // 006651D0 mov dword ptr [eax], 0x01
    c.ecx = R32(0x922E84u);  // 006651D6 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 006651DC mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006651DE mov [esp+0x08], esp
    Push(c, c.ecx);  // 006651E2 push ecx
    W32(c.eax, c.ecx);  // 006651E3 mov [eax], ecx
    W32(c.esp + 0xCu, c.esp);  // 006651E5 mov [esp+0x0C], esp
    c.eax = c.esp;  // 006651E9 mov eax, esp
    Push(c, c.ecx);  // 006651EB push ecx
    c.ecx = c.esp;  // 006651EC mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006651EE mov [esp+0x10], esp
    Push(c, 0x922E90u);  // 006651F2 push 0x922E90
    W32(c.eax, 0x0u);  // 006651F7 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011D5E0, 0x00665202);  // 006651FD call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EAF4u));  // 00665202 movss xmm0, dword ptr [0x0083EAF4]
    c.edx = R32(c.esp + 0x3Cu);  // 0066520A mov edx, [esp+0x3C]
    Push(c, c.ecx);  // 0066520E push ecx
    c.eax = c.esp;  // 0066520F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00665211 mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00665215 movss [eax], xmm0
    Push(c, c.edx);  // 00665219 push edx
    c.eax = c.esp + 0x24u;  // 0066521A lea eax, [esp+0x24]
    Push(c, c.eax);  // 0066521E push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 0066521F mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x922B20u), 0x0066522D);  // 00665227 call [0x00922B20]
    c.edx = R32(c.eax);  // 0066522D mov edx, [eax]
    Push(c, c.ecx);  // 0066522F push ecx
    c.ecx = c.esp;  // 00665230 mov ecx, esp
    W32(c.ecx, c.edx);  // 00665232 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00665234 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00665237 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0066523A mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0066523D push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0066523E mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x4Cu);  // 00665241 mov ecx, [esp+0x4C]
    c.eax = c.esp;  // 00665245 mov eax, esp
    c.edx = c.esp + 0x2Cu;  // 00665247 lea edx, [esp+0x2C]
    W32(c.esp + 0x28u, c.esp);  // 0066524B mov [esp+0x28], esp
    Push(c, c.edx);  // 0066524F push edx
    W32(c.eax, c.ecx);  // 00665250 mov [eax], ecx
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00665252 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x001D5410, 0x0066525F);  // 0066525A call 0x001D5410
    c.ecx = R32(c.esp + 0x40u);  // 0066525F mov ecx, [esp+0x40]
    W32(c.fs_base, c.ecx);  // 00665263 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x4Cu;  // 0066526A add esp, 0x4C
    return Ret(c);  // 0066526D ret
}

// BroLvl_troina_ScrSentient_SetFloat_18_GetNode_targetname (006672B0): calls the script interface's ScrSentient_SetFloat_18, the script interface's GScr_GetNode ("targetname", "event5_bonus_node"), the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), Scr_Wait, the script interface's GScr_Delete; sets to 1 the byte +0x28 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_ScrSentient_SetFloat_18_GetNode_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006672B0 push 0xFFFFFFFF
    Push(c, 0x358F60u);  // 006672B2 push 0x358F60
    c.eax = R32(c.fs_base);  // 006672B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006672BD push eax
    W32(c.fs_base, c.esp);  // 006672BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006672C5 sub esp, 0x0C
    Push(c, c.esi);  // 006672C8 push esi
    c.esi = R32(c.esp + 0x20u);  // 006672C9 mov esi, [esp+0x20]
    Push(c, 0x40400000u);  // 006672CD push 0x40400000
    Push(c, c.esi);  // 006672D2 push esi
    CallAt(c, R32(0x922DF4u), 0x006672D9);  // 006672D3 call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 006672D9 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006672DC push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 006672E1 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006672EA);  // 006672E5 call 0x0011EB50
    Push(c, 0x813BC0u);  // 006672EA push 0x813BC0
    c.ecx = c.esp + 0x24u;  // 006672EF lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0x0u);  // 006672F3 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x00667300);  // 006672FB call 0x0011EB50
    Push(c, 0x0u);  // 00667300 push 0x00
    Push(c, 0x0u);  // 00667302 push 0x00
    c.eax = c.esp + 0xCu;  // 00667304 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00667308 push eax
    c.ecx = c.esp + 0x2Cu;  // 00667309 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0066730D push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0066730E mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221CCu), 0x00667319);  // 00667313 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00667319 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x8u, c.eax);  // 0066731F mov [esp+0x08], eax
    if (ua == ub) {  // 00667323 jnz 0x0066732D
        W32(c.esp + 0x8u, 0x0u);  // 00667325 mov dword ptr [esp+0x08], 0x00
    }
    c.ecx = c.esp + 0x20u;  // 0066732D lea ecx, [esp+0x20]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00667331 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x0066733B);  // 00667336 call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 0066733B lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0066733F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066734C);  // 00667347 call 0x0011D640
    c.edx = c.esp + 0x8u;  // 0066734C lea edx, [esp+0x08]
    Push(c, c.edx);  // 00667350 push edx
    Push(c, c.esi);  // 00667351 push esi
    CallAt(c, R32(0x922688u), 0x00667358);  // 00667352 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00667358 add esp, 0x08
    Push(c, 0x83AD18u);  // 0066735B push 0x83AD18
    Push(c, c.ecx);  // 00667360 push ecx
    c.eax = c.esp;  // 00667361 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00667363 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00667367 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0066736E);  // 00667369 call 0x0011E750
    Push(c, 0x40400000u);  // 0066736E push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00667378);  // 00667373 call 0x0011E4F0
    Push(c, c.esi);  // 00667378 push esi
    CallAt(c, R32(0x922540u), 0x0066737F);  // 00667379 call [0x00922540]
    c.ecx = R32(c.esp + 0x20u);  // 0066737F mov ecx, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 00667383 add esp, 0x10
    W32(c.fs_base, c.ecx);  // 00667386 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0066738D pop esi
    c.esp = c.esp + 0x18u;  // 0066738E add esp, 0x18
    return Ret(c);  // 00667391 ret
}

// BroLvl_troina_GetEntArray_PlayLoopSound_ev4_arty_sound_6678A0 (006678A0): calls the script interface's GScr_GetEntArray ("flak_fire_explode"), the script interface's GScr_PlayLoopSound ("building_explo"), Scr_WaitTill, the script interface's GScr_StopSound; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_GetEntArray_PlayLoopSound_ev4_arty_sound, 0x0060DCD0, of PIANLUPO)
void BroLvl_troina_GetEntArray_PlayLoopSound_ev4_arty_sound_6678A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006678A0 push 0xFFFFFFFF
    Push(c, 0x358FB6u);  // 006678A2 push 0x358FB6
    c.eax = R32(c.fs_base);  // 006678A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006678AD push eax
    W32(c.fs_base, c.esp);  // 006678AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006678B5 sub esp, 0x08
    Push(c, c.esi);  // 006678B8 push esi
    Push(c, c.edi);  // 006678B9 push edi
    Push(c, 0x813BD4u);  // 006678BA push 0x813BD4
    c.ecx = c.esp + 0xCu;  // 006678BF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006678C8);  // 006678C3 call 0x0011EB50
    Push(c, 0x0u);  // 006678C8 push 0x00
    Push(c, 0x0u);  // 006678CA push 0x00
    Push(c, 0x0u);  // 006678CC push 0x00
    c.eax = c.esp + 0x14u;  // 006678CE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006678D2 push 0xD786B4C
    Push(c, c.eax);  // 006678D7 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006678D8 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006678E6);  // 006678E0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006678E6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006678E9 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006678ED mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006678EF mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006678FC);  // 006678F7 call 0x0011D640
    Push(c, 0x7FD504u);  // 006678FC push 0x7FD504
    c.ecx = c.esp + 0x10u;  // 00667901 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0066790A);  // 00667905 call 0x0011EB50
    Push(c, 0x0u);  // 0066790A push 0x00
    Push(c, 0x0u);  // 0066790C push 0x00
    Push(c, 0x25635B90u);  // 0066790E push 0x25635B90
    c.ecx = c.esp + 0x18u;  // 00667913 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00667917 push ecx
    Push(c, c.esi);  // 00667918 push esi
    W32(c.esp + 0x2Cu, 0x1u);  // 00667919 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221E4u), 0x00667927);  // 00667921 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00667927 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0066792A lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0066792E mov edi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00667930 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066793D);  // 00667938 call 0x0011D640
    c.eax = 0x25635B90u;  // 0066793D mov eax, 0x25635B90
    Push(c, c.eax);  // 00667942 push eax
    Push(c, c.ecx);  // 00667943 push ecx
    c.eax = c.esp;  // 00667944 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00667946 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0066794A mov [eax], esi
    CallAt(c, 0x0011E570, 0x00667951);  // 0066794C call 0x0011E570
    Push(c, c.edi);  // 00667951 push edi
    CallAt(c, R32(0x9221ECu), 0x00667958);  // 00667952 call [0x009221EC]
    c.ecx = R32(c.esp + 0x1Cu);  // 00667958 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 0066795C add esp, 0x0C
    c.edi = Pop(c);  // 0066795F pop edi
    W32(c.fs_base, c.ecx);  // 00667960 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00667967 pop esi
    c.esp = c.esp + 0x14u;  // 00667968 add esp, 0x14
    return Ret(c);  // 0066796B ret
}

// BroLvl_troina_EndOn_RandomFloatRange (0066B7B0): calls the script interface's Scr_EndOn, the script interface's Scr_RandomFloatRange, Scr_StartThread_ent_vec_f_KASSPASS, the script interface's Scr_RandomFloatRange, Scr_Wait
void BroLvl_troina_EndOn_RandomFloatRange(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F4Cu);  // 0066B7B0 mov eax, [0x00921F4C]
    c.esp = c.esp - 0xCu;  // 0066B7B5 sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 0066B7BA push esi
    if (ua != 0) {  // 0066B7BB jz 0x0066B7C2
        c.eax = c.eax + 0x4u;  // 0066B7BD add eax, 0x04
        goto loc_0066B7C4;  // 0066B7C0 jmp 0x0066B7C4
    }
    c.eax = 0u;  // 0066B7C2 xor eax, eax
loc_0066B7C4:
    c.eax = R32(c.eax);  // 0066B7C4 mov eax, [eax]
    Push(c, 0x42540B79u);  // 0066B7C6 push 0x42540B79
    Push(c, c.eax);  // 0066B7CB push eax
    CallAt(c, R32(0x922188u), 0x0066B7D2);  // 0066B7CC call [0x00922188]
    LoadSS(c, 0, R32(0x813D6Cu));  // 0066B7D2 movss xmm0, dword ptr [0x00813D6C]
    c.esi = R32(c.esp + 0x1Cu);  // 0066B7DA mov esi, [esp+0x1C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0066B7DE movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x813D68u));  // 0066B7E4 movss xmm0, dword ptr [0x00813D68]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0066B7EC movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x813D64u));  // 0066B7F2 movss xmm0, dword ptr [0x00813D64]
    c.esp = c.esp + 0x8u;  // 0066B7FA add esp, 0x08
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0066B7FD movss [esp+0x0C], xmm0
    goto loc_0066B810;  // 0066B803 jmp 0x0066B810
loc_0066B810:
    Push(c, 0x40200000u);  // 0066B810 push 0x40200000
    Push(c, 0x3F800000u);  // 0066B815 push 0x3F800000
    CallAt(c, R32(0x922238u), 0x0066B820);  // 0066B81A call [0x00922238]
    c.esp = c.esp + 0x8u;  // 0066B820 add esp, 0x08
    c.eax = c.esp + 0x14u;  // 0066B823 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0066B827 push eax
    c.ecx = c.esp + 0x8u;  // 0066B828 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0066B82C push ecx
    Push(c, c.ecx);  // 0066B82D push ecx
    c.eax = c.esp;  // 0066B82E mov eax, esp
    Push(c, 0x665270u);  // 0066B830 push 0x665270
    Push(c, 0x0u);  // 0066B835 push 0x00
    Push(c, 0x0u);  // 0066B837 push 0x00
    Push(c, 0x0u);  // 0066B839 push 0x00
    FstpF(c, c.esp + 0x30u);  // 0066B83B fstp [esp+0x30]
    Push(c, 0x0u);  // 0066B83F push 0x00
    W32(c.eax, c.esi);  // 0066B841 mov [eax], esi
    CallAt(c, 0x0052D160, 0x0066B848);  // 0066B843 call 0x0052D160
    Push(c, 0x40C00000u);  // 0066B848 push 0x40C00000
    Push(c, 0x40400000u);  // 0066B84D push 0x40400000
    CallAt(c, R32(0x922238u), 0x0066B858);  // 0066B852 call [0x00922238]
    FstpF(c, c.esp + 0x3Cu);  // 0066B858 fstp [esp+0x3C]
    c.edx = R32(c.esp + 0x3Cu);  // 0066B85C mov edx, [esp+0x3C]
    Push(c, c.edx);  // 0066B860 push edx
    CallAt(c, 0x0011E4F0, 0x0066B866);  // 0066B861 call 0x0011E4F0
    c.esp = c.esp + 0x2Cu;  // 0066B866 add esp, 0x2C
    goto loc_0066B810;  // 0066B869 jmp 0x0066B810
}

// BroLvl_troina_SetGoalNodeIfAlive_ScrWait_NotifyName_goal (0066CA10): calls BroLvl_troina_SetGoalNodeIfAlive, ScrWait_NotifyName ("goal"), Scr_HashScriptString, the script interface's Scr_QueueNotify (notify hash 0xFFFFFFFF); in an SEH frame, its script strings released
void BroLvl_troina_SetGoalNodeIfAlive_ScrWait_NotifyName_goal(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0066CA10 push 0xFFFFFFFF
    Push(c, 0x35948Eu);  // 0066CA12 push 0x35948E
    c.eax = R32(c.fs_base);  // 0066CA17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066CA1D push eax
    W32(c.fs_base, c.esp);  // 0066CA1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0066CA25 push ecx
    Push(c, c.esi);  // 0066CA26 push esi
    Push(c, c.ecx);  // 0066CA27 push ecx
    c.eax = c.esp + 0x20u;  // 0066CA28 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 0066CA2C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0066CA2E mov [esp+0x08], esp
    Push(c, c.eax);  // 0066CA32 push eax
    W32(c.esp + 0x18u, 0x1u);  // 0066CA33 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0066CA40);  // 0066CA3B call 0x0011D5E0
    c.esi = R32(c.esp + 0x1Cu);  // 0066CA40 mov esi, [esp+0x1C]
    Push(c, c.ecx);  // 0066CA44 push ecx
    c.eax = c.esp;  // 0066CA45 mov eax, esp
    c.ecx = c.esp + 0x20u;  // 0066CA47 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, c.esp);  // 0066CA4B mov [esp+0x0C], esp
    Push(c, c.ecx);  // 0066CA4F push ecx
    W32(c.eax, c.esi);  // 0066CA50 mov [eax], esi
    CallAt(c, 0x00669390, 0x0066CA57);  // 0066CA52 call 0x00669390
    c.esp = c.esp + 0xCu;  // 0066CA57 add esp, 0x0C
    Push(c, 0x83AD18u);  // 0066CA5A push 0x83AD18
    Push(c, c.ecx);  // 0066CA5F push ecx
    c.eax = c.esp;  // 0066CA60 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0066CA62 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0066CA66 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0066CA6D);  // 0066CA68 call 0x0011E750
    c.eax = R32(0x921F4Cu);  // 0066CA6D mov eax, [0x00921F4C]
    c.esi = R32(c.eax + 0x92Cu);  // 0066CA72 mov esi, [eax+0x92C]
    c.esp = c.esp + 0x8u;  // 0066CA78 add esp, 0x08
    c.esi = c.esi - 1u;  // 0066CA7B dec esi
    W32(c.eax + 0x92Cu, c.esi);  // 0066CA7C mov [eax+0x92C], esi
    c.ecx = R32(0x921F4Cu);  // 0066CA82 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x92Cu);  // 0066CA88 mov eax, [ecx+0x92C]
    if (int32_t(c.eax) <= 0) {  // 0066CA90 jnle 0x0066CAB3
        c.edx = c.esp + 0x20u;  // 0066CA92 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0066CA96 push edx
        c.eax = c.esp + 0x1Cu;  // 0066CA97 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0066CA9B push eax
        c.esi = c.ecx + 0x4u;  // 0066CA9C lea esi, [ecx+0x04]
        CallAt(c, 0x0011D8B0, 0x0066CAA4);  // 0066CA9F call 0x0011D8B0
        c.eax = R32(c.eax);  // 0066CAA4 mov eax, [eax]
        c.esi = R32(c.esi);  // 0066CAA6 mov esi, [esi]
        Push(c, c.eax);  // 0066CAA8 push eax
        Push(c, c.esi);  // 0066CAA9 push esi
        CallAt(c, R32(0x9221A4u), 0x0066CAB0);  // 0066CAAA call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 0066CAB0 add esp, 0x10
    }
    c.ecx = c.esp + 0x1Cu;  // 0066CAB3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0066CAB7 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0066CAC1);  // 0066CABC call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0066CAC1 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0066CAC5 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066CAD2);  // 0066CACD call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0066CAD2 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0066CAD6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0066CADD pop esi
    c.esp = c.esp + 0x10u;  // 0066CADE add esp, 0x10
    return Ret(c);  // 0066CAE1 ret
}

// BroLvl_troina_EndOn_EntFlagD4D42A1D (0066DC40): calls the script interface's Scr_EndOn (2 times), BroLvl_troina_EntFlagD4D42A1D, ScrField_D4D42A1D_TROINA, the script interface's Scr_QueueNotify, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_WaitTill (notify hash 0xA79D83C5)
void BroLvl_troina_EndOn_EntFlagD4D42A1D(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0066DC40 sub esp, 0x0C
    Push(c, c.esi);  // 0066DC43 push esi
    Push(c, c.edi);  // 0066DC44 push edi
    c.edi = R32(c.esp + 0x18u);  // 0066DC45 mov edi, [esp+0x18]
    Push(c, 0x6730AE8u);  // 0066DC49 push 0x6730AE8
    Push(c, c.edi);  // 0066DC4E push edi
    CallAt(c, R32(0x922188u), 0x0066DC55);  // 0066DC4F call [0x00922188]
    Push(c, 0xA79D83C5u);  // 0066DC55 push 0xA79D83C5
    Push(c, c.edi);  // 0066DC5A push edi
    CallAt(c, R32(0x922188u), 0x0066DC61);  // 0066DC5B call [0x00922188]
    c.esp = c.esp + 0xCu;  // 0066DC61 add esp, 0x0C
    c.eax = c.esp;  // 0066DC64 mov eax, esp
    c.esi = c.esp + 0x1Cu;  // 0066DC66 lea esi, [esp+0x1C]
    W32(c.eax, c.edi);  // 0066DC6A mov [eax], edi
    CallAt(c, 0x00669E00, 0x0066DC71);  // 0066DC6C call 0x00669E00
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0066DC71 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0066DC73 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0066DC9C;  // 0066DC78 jz 0x0066DC9C
    Push(c, c.ecx);  // 0066DC7A push ecx
    c.eax = c.esp;  // 0066DC7B mov eax, esp
    W32(c.eax, c.edi);  // 0066DC7D mov [eax], edi
    CallAt(c, 0x00669DB0, 0x0066DC84);  // 0066DC7F call 0x00669DB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0066DC84 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0066DC86 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0066DC9C;  // 0066DC8B jz 0x0066DC9C
    Push(c, 0xA79D83C5u);  // 0066DC8D push 0xA79D83C5
    Push(c, c.edi);  // 0066DC92 push edi
    CallAt(c, R32(0x9221A4u), 0x0066DC99);  // 0066DC93 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0066DC99 add esp, 0x08
loc_0066DC9C:
    c.ecx = R32(c.esp + 0x1Cu);  // 0066DC9C mov ecx, [esp+0x1C]
    c.xmm[0] = X86Xmm{};  // 0066DCA0 xorps xmm0, xmm0
    c.eax = c.esp + 0x8u;  // 0066DCA3 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0066DCA7 push eax
    Push(c, c.ecx);  // 0066DCA8 push ecx
    Push(c, c.edi);  // 0066DCA9 push edi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0066DCAA movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0066DCB0 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0066DCB6 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x9228CCu), 0x0066DCC2);  // 0066DCBC call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 0066DCC2 add esp, 0x0C
    c.eax = 0x3D70A110u;  // 0066DCC5 mov eax, 0x3D70A110
    Push(c, c.eax);  // 0066DCCA push eax
    Push(c, c.ecx);  // 0066DCCB push ecx
    c.eax = c.esp;  // 0066DCCC mov eax, esp
    W32(c.eax, c.edi);  // 0066DCCE mov [eax], edi
    CallAt(c, 0x0011E570, 0x0066DCD5);  // 0066DCD0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0066DCD5 add esp, 0x08
    c.edi = Pop(c);  // 0066DCD8 pop edi
    c.esi = Pop(c);  // 0066DCD9 pop esi
    c.esp = c.esp + 0xCu;  // 0066DCDA add esp, 0x0C
    return Ret(c);  // 0066DCDD ret
}

// Bro_troina_flakgun__GuyPain_67CBE0 (0067CBE0): calls ScrField_0032BC4B_IsDefined_TROINA, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, BroLvl_troina_SetKeyFieldAndNotify, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, 0x679940 (the same code as Bro_tunisia_flakgun__GuyPain, 0x004CEC40, of TUNISIA)
void Bro_troina_flakgun__GuyPain_67CBE0(X86Context& c) {
    Push(c, c.esi);  // 0067CBE0 push esi
    Push(c, c.edi);  // 0067CBE1 push edi
    c.edi = R32(c.esp + 0xCu);  // 0067CBE2 mov edi, [esp+0x0C]
    Push(c, c.ecx);  // 0067CBE6 push ecx
    c.eax = c.esp;  // 0067CBE7 mov eax, esp
    c.esi = c.esp + 0x10u;  // 0067CBE9 lea esi, [esp+0x10]
    W32(c.eax, c.edi);  // 0067CBED mov [eax], edi
    CallAt(c, 0x0066A030, 0x0067CBF4);  // 0067CBEF call 0x0066A030
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0067CBF4 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0067CBF6 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 0067CBFB jz 0x0067CC8E
        Push(c, c.edi);  // 0067CC01 push edi
        CallAt(c, 0x0011DB20, 0x0067CC07);  // 0067CC02 call 0x0011DB20
        c.esi = c.eax;  // 0067CC07 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0067CC09 add esp, 0x04
        if (c.esi == 0) {  // 0067CC0E jnz 0x0067CC15
            c.esi = 0x922E94u;  // 0067CC10 mov esi, 0x922E94
        }
        Push(c, 0x32BC4Bu);  // 0067CC15 push 0x32BC4B
        c.ecx = c.esi;  // 0067CC1A mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0067CC21);  // 0067CC1C call 0x0011DB70
        if (c.eax == 0) {  // 0067CC23 jnz 0x0067CC3A
            W32(c.esp + 0xCu, c.eax);  // 0067CC25 mov [esp+0x0C], eax
            c.eax = c.esp + 0xCu;  // 0067CC29 lea eax, [esp+0x0C]
            Push(c, c.eax);  // 0067CC2D push eax
            Push(c, 0x32BC4Bu);  // 0067CC2E push 0x32BC4B
            c.ecx = c.esi;  // 0067CC33 mov ecx, esi
            CallAt(c, 0x00458E10, 0x0067CC3A);  // 0067CC35 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 0067CC3A mov edx, [eax]
        Push(c, c.ecx);  // 0067CC3C push ecx
        c.ecx = c.esp;  // 0067CC3D mov ecx, esp
        W32(c.ecx, c.edx);  // 0067CC3F mov [ecx], edx
        CallAt(c, 0x0066DA60, 0x0067CC46);  // 0067CC41 call 0x0066DA60
        Push(c, c.edi);  // 0067CC46 push edi
        CallAt(c, 0x0011DB20, 0x0067CC4C);  // 0067CC47 call 0x0011DB20
        c.esi = c.eax;  // 0067CC4C mov esi, eax
        c.esp = c.esp + 0x8u;  // 0067CC4E add esp, 0x08
        if (c.esi == 0) {  // 0067CC53 jnz 0x0067CC5A
            c.esi = 0x922E94u;  // 0067CC55 mov esi, 0x922E94
        }
        Push(c, 0x32BC4Bu);  // 0067CC5A push 0x32BC4B
        c.ecx = c.esi;  // 0067CC5F mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0067CC66);  // 0067CC61 call 0x0011DB70
        if (c.eax == 0) {  // 0067CC68 jnz 0x0067CC7F
            W32(c.esp + 0xCu, c.eax);  // 0067CC6A mov [esp+0x0C], eax
            c.eax = c.esp + 0xCu;  // 0067CC6E lea eax, [esp+0x0C]
            Push(c, c.eax);  // 0067CC72 push eax
            Push(c, 0x32BC4Bu);  // 0067CC73 push 0x32BC4B
            c.ecx = c.esi;  // 0067CC78 mov ecx, esi
            CallAt(c, 0x00458E10, 0x0067CC7F);  // 0067CC7A call 0x00458E10
        }
        c.edx = R32(c.eax);  // 0067CC7F mov edx, [eax]
        Push(c, c.ecx);  // 0067CC81 push ecx
        c.ecx = c.esp;  // 0067CC82 mov ecx, esp
        W32(c.ecx, c.edx);  // 0067CC84 mov [ecx], edx
        CallAt(c, 0x00679940, 0x0067CC8B);  // 0067CC86 call 0x00679940
        c.esp = c.esp + 0x4u;  // 0067CC8B add esp, 0x04
    }
    c.edi = Pop(c);  // 0067CC8E pop edi
    c.esi = Pop(c);  // 0067CC8F pop esi
    return Ret(c);  // 0067CC90 ret
}

// BroLvl_troina_QueueNotify_Start_Checkpoint3_Etc_TRO_ADDL10_HAW_Keepmovin (00689FF0): calls the script interface's Scr_QueueNotify, BroLvl_troina_Start_Checkpoint3_Etc, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("TRO_ADDL10_HAW_Keepmovin") (notify hashes 0xFFFFFFFF, 0x4BEBA305, 0x40000000, 0x3A873F32); in an SEH frame, its script strings released
void BroLvl_troina_QueueNotify_Start_Checkpoint3_Etc_TRO_ADDL10_HAW_Keepmovin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00689FF0 push 0xFFFFFFFF
    Push(c, 0x35AFFFu);  // 00689FF2 push 0x35AFFF
    c.eax = R32(c.fs_base);  // 00689FF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00689FFD push eax
    W32(c.fs_base, c.esp);  // 00689FFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0068A005 push ecx
    c.eax = R32(0x921F4Cu);  // 0068A006 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0068A00D jz 0x0068A014
        c.eax = c.eax + 0x4u;  // 0068A00F add eax, 0x04
        goto loc_0068A016;  // 0068A012 jmp 0x0068A016
    }
    c.eax = 0u;  // 0068A014 xor eax, eax
loc_0068A016:
    c.eax = R32(c.eax);  // 0068A016 mov eax, [eax]
    Push(c, 0x4BEBA305u);  // 0068A018 push 0x4BEBA305
    Push(c, c.eax);  // 0068A01D push eax
    CallAt(c, R32(0x9221A4u), 0x0068A024);  // 0068A01E call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0068A024 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068A029 add esp, 0x08
    if (c.eax != 0) {  // 0068A02E jz 0x0068A035
        c.ecx = c.eax + 0x4u;  // 0068A030 lea ecx, [eax+0x04]
        goto loc_0068A037;  // 0068A033 jmp 0x0068A037
    }
    c.ecx = 0u;  // 0068A035 xor ecx, ecx
loc_0068A037:
    Push(c, c.ecx);  // 0068A037 push ecx
    c.ecx = R32(c.ecx);  // 0068A038 mov ecx, [ecx]
    c.eax = c.esp;  // 0068A03A mov eax, esp
    W32(c.eax, c.ecx);  // 0068A03C mov [eax], ecx
    CallAt(c, 0x00689EC0, 0x0068A043);  // 0068A03E call 0x00689EC0
    Push(c, 0x40000000u);  // 0068A043 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0068A04D);  // 0068A048 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0068A04D add esp, 0x08
    Push(c, 0x815700u);  // 0068A050 push 0x815700
    c.ecx = c.esp + 0x4u;  // 0068A055 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0068A05E);  // 0068A059 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0068A05E mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0068A064 mov eax, [edx+0x8E8]
    Push(c, 0x0u);  // 0068A06A push 0x00
    Push(c, 0x3A873F32u);  // 0068A06C push 0x3A873F32
    c.ecx = c.esp + 0x8u;  // 0068A071 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0068A075 push ecx
    Push(c, c.eax);  // 0068A076 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 0068A077 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x92220Cu), 0x0068A085);  // 0068A07F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0068A085 add esp, 0x10
    c.ecx = c.esp;  // 0068A088 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0068A08B mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0068A098);  // 0068A093 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0068A098 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0068A09C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0068A0A3 add esp, 0x10
    return Ret(c);  // 0068A0A6 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006651B0) { decomp::BroLvl_troina_GetOrigin_ForceShoot(ctx); }
DECOMP_FUNC(006672B0) { decomp::BroLvl_troina_ScrSentient_SetFloat_18_GetNode_targetname(ctx); }
DECOMP_FUNC(006678A0) { decomp::BroLvl_troina_GetEntArray_PlayLoopSound_ev4_arty_sound_6678A0(ctx); }
DECOMP_FUNC(0066B7B0) { decomp::BroLvl_troina_EndOn_RandomFloatRange(ctx); }
DECOMP_FUNC(0066CA10) { decomp::BroLvl_troina_SetGoalNodeIfAlive_ScrWait_NotifyName_goal(ctx); }
DECOMP_FUNC(0066DC40) { decomp::BroLvl_troina_EndOn_EntFlagD4D42A1D(ctx); }
DECOMP_FUNC(0067CBE0) { decomp::Bro_troina_flakgun__GuyPain_67CBE0(ctx); }
DECOMP_FUNC(00689FF0) { decomp::BroLvl_troina_QueueNotify_Start_Checkpoint3_Etc_TRO_ADDL10_HAW_Keepmovin(ctx); }
