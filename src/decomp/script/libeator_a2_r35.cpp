// script / LIBEATOR mission section, agent 2 round 35: libeator level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_libeator_GetOrigin_Spawn_script_origin (005671B0): calls the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_PlaySound ("Fighter_Explode"), Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_libeator_GetOrigin_Spawn_script_origin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005671B0 push 0xFFFFFFFF
    Push(c, 0x34C000u);  // 005671B2 push 0x34C000
    c.eax = R32(c.fs_base);  // 005671B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005671BD push eax
    W32(c.fs_base, c.esp);  // 005671BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005671C5 sub esp, 0x20
    c.eax = R32(c.esp + 0x34u);  // 005671C8 mov eax, [esp+0x34]
    Push(c, c.esi);  // 005671CC push esi
    Push(c, c.eax);  // 005671CD push eax
    c.ecx = c.esp + 0x1Cu;  // 005671CE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005671D2 push ecx
    CallAt(c, R32(0x922B20u), 0x005671D9);  // 005671D3 call [0x00922B20]
    c.edx = R32(c.eax);  // 005671D9 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 005671DB mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 005671DF mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 005671E2 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 005671E6 mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 005671E9 add esp, 0x08
    Push(c, 0x83AB88u);  // 005671EC push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 005671F1 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edx);  // 005671F5 mov [esp+0x18], edx
    CallAt(c, 0x0011EB50, 0x005671FE);  // 005671F9 call 0x0011EB50
    Push(c, 0x0u);  // 005671FE push 0x00
    c.eax = c.esp + 0x10u;  // 00567200 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00567204 push eax
    c.ecx = c.esp + 0xCu;  // 00567205 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00567209 push ecx
    W32(c.esp + 0x38u, 0x0u);  // 0056720A mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9222F0u), 0x00567218);  // 00567212 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00567218 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 0056721B lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0056721F mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00567221 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056722E);  // 00567229 call 0x0011D640
    Push(c, 0x805400u);  // 0056722E push 0x805400
    c.ecx = c.esp + 0xCu;  // 00567233 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0056723C);  // 00567237 call 0x0011EB50
    Push(c, 0x0u);  // 0056723C push 0x00
    Push(c, 0x0u);  // 0056723E push 0x00
    Push(c, 0x0u);  // 00567240 push 0x00
    c.edx = c.esp + 0x14u;  // 00567242 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00567246 push edx
    Push(c, c.esi);  // 00567247 push esi
    W32(c.esp + 0x40u, 0x1u);  // 00567248 mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221DCu), 0x00567256);  // 00567250 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00567256 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00567259 lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0056725D mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056726A);  // 00567265 call 0x0011D640
    Push(c, 0x3F800000u);  // 0056726A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00567274);  // 0056726F call 0x0011E4F0
    Push(c, c.esi);  // 00567274 push esi
    CallAt(c, R32(0x922540u), 0x0056727B);  // 00567275 call [0x00922540]
    c.ecx = R32(c.esp + 0x2Cu);  // 0056727B mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0056727F add esp, 0x08
    c.esi = Pop(c);  // 00567282 pop esi
    W32(c.fs_base, c.ecx);  // 00567283 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 0056728A add esp, 0x2C
    return Ret(c);  // 0056728D ret
}

// BroLvl_libeator_GetAngles_Turret_SetRightArc (005680D0): calls the script interface's ScrEnt_GetAngles, the script interface's Turret_SetRightArc, the script interface's Turret_SetLeftArcNeg, Scr_WaitFrames, the script interface's Scr_QueueNotify (2 times) (notify hash 0x61744BD6)
void BroLvl_libeator_GetAngles_Turret_SetRightArc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;  // 005680D0 sub esp, 0x18
    c.eax = R32(0x921E54u);  // 005680D3 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8E8u);  // 005680D8 mov ecx, [eax+0x8E8]
    Push(c, c.esi);  // 005680DE push esi
    Push(c, c.ecx);  // 005680DF push ecx
    c.edx = c.esp + 0x14u;  // 005680E0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005680E4 push edx
    CallAt(c, R32(0x922BA0u), 0x005680EB);  // 005680E5 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005680EB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005680ED mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005680F0 mov eax, [eax+0x08]
    W32(c.esp + 0xCu, c.ecx);  // 005680F3 mov [esp+0x0C], ecx
    c.esi = uint32_t(sse_cvtt(F(c.esp + 0xCu)));  // 005680F7 cvttss2si esi, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 005680FD add esp, 0x08
    ua = c.esi; ub = 0x5Au;
    W32(c.esp + 0x8u, c.edx);  // 00568103 mov [esp+0x08], edx
    W32(c.esp + 0xCu, c.eax);  // 00568107 mov [esp+0x0C], eax
    if (int32_t(ua) >= int32_t(ub)) goto loc_0056815F;  // 0056810B jnl 0x0056815F
    Push(c, c.edi);  // 0056810D push edi
    c.edi = c.esi;  // 0056810E mov edi, esi
    c.edi = 0u - c.edi;  // 00568110 neg edi
loc_00568112:
    Push(c, c.ecx);  // 00568112 push ecx
    c.ecx = R32(0x921E54u);  // 00568113 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0x8E8u);  // 00568119 mov edx, [ecx+0x8E8]
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 0056811F cvtsi2ss xmm0, esi
    W32(c.esp, c.xmm[0].u[0]);  // 00568123 movss [esp], xmm0
    Push(c, c.edx);  // 00568128 push edx
    CallAt(c, R32(0x922668u), 0x0056812F);  // 00568129 call [0x00922668]
    c.eax = R32(0x921E54u);  // 0056812F mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8E8u);  // 00568134 mov ecx, [eax+0x8E8]
    c.esp = c.esp + 0x4u;  // 0056813A add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0056813D cvtsi2ss xmm0, edi
    W32(c.esp, c.xmm[0].u[0]);  // 00568141 movss [esp], xmm0
    Push(c, c.ecx);  // 00568146 push ecx
    CallAt(c, R32(0x922664u), 0x0056814D);  // 00568147 call [0x00922664]
    Push(c, 0x0u);  // 0056814D push 0x00
    CallAt(c, 0x0011E540, 0x00568154);  // 0056814F call 0x0011E540
    c.esp = c.esp + 0xCu;  // 00568154 add esp, 0x0C
    c.esi = c.esi + 1u;  // 00568157 inc esi
    c.edi = c.edi - 1u;  // 00568158 dec edi
    if (int32_t(c.esi) < int32_t(0x5Au)) goto loc_00568112;  // 0056815C jl 0x00568112
    c.edi = Pop(c);  // 0056815E pop edi
loc_0056815F:
    c.eax = R32(0x921E54u);  // 0056815F mov eax, [0x00921E54]
    ua = c.eax;
    c.esi = Pop(c);  // 00568166 pop esi
    if (ua != 0) {  // 00568167 jz 0x0056817F
        c.edx = R32(c.eax + 0x4u);  // 00568169 mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 0056816C add eax, 0x04
        Push(c, 0x61744BD6u);  // 0056816F push 0x61744BD6
        Push(c, c.edx);  // 00568174 push edx
        CallAt(c, R32(0x9221A4u), 0x0056817B);  // 00568175 call [0x009221A4]
        c.esp = c.esp + 0x20u;  // 0056817B add esp, 0x20
        return Ret(c);  // 0056817E ret
    }
    c.eax = 0u;  // 0056817F xor eax, eax
    c.edx = R32(c.eax);  // 00568181 mov edx, [eax]
    Push(c, 0x61744BD6u);  // 00568183 push 0x61744BD6
    Push(c, c.edx);  // 00568188 push edx
    CallAt(c, R32(0x9221A4u), 0x0056818F);  // 00568189 call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0056818F add esp, 0x20
    return Ret(c);  // 00568192 ret
}

// BroLvl_libeator_EndOn_GetAngles (00569620): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetAngles (3 times), the script interface's Player_Call24EBF0, Scr_WaitFrames
void BroLvl_libeator_EndOn_GetAngles(X86Context& c) {
    c.eax = R32(0x921E54u);  // 00569620 mov eax, [0x00921E54]
    c.esp = c.esp - 0x54u;  // 00569625 sub esp, 0x54
    if (c.eax != 0) {  // 0056962A jz 0x00569631
        c.eax = c.eax + 0x4u;  // 0056962C add eax, 0x04
        goto loc_00569633;  // 0056962F jmp 0x00569633
    }
    c.eax = 0u;  // 00569631 xor eax, eax
loc_00569633:
    c.eax = R32(c.eax);  // 00569633 mov eax, [eax]
    Push(c, 0xC8C84A20u);  // 00569635 push 0xC8C84A20
    Push(c, c.eax);  // 0056963A push eax
    CallAt(c, R32(0x922188u), 0x00569641);  // 0056963B call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00569641 add esp, 0x08
loc_00569644:
    c.eax = R32(0x921E68u);  // 00569644 mov eax, [0x00921E68]
    Push(c, c.eax);  // 00569649 push eax
    c.ecx = c.esp + 0x34u;  // 0056964A lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0056964E push ecx
    CallAt(c, R32(0x922BA0u), 0x00569655);  // 0056964F call [0x00922BA0]
    c.edx = R32(c.eax);  // 00569655 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00569657 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0056965A mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 0056965E mov edx, [eax+0x08]
    c.eax = R32(0x921E68u);  // 00569661 mov eax, [0x00921E68]
    W32(c.esp + 0x24u, c.ecx);  // 00569666 mov [esp+0x24], ecx
    Push(c, c.eax);  // 0056966A push eax
    c.ecx = c.esp + 0x48u;  // 0056966B lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0056966F push ecx
    W32(c.esp + 0x30u, c.edx);  // 00569670 mov [esp+0x30], edx
    CallAt(c, R32(0x922BA0u), 0x0056967A);  // 00569674 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0056967A mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056967C mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 0056967F mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x8u);  // 00569683 mov edx, [eax+0x08]
    c.eax = R32(0x921E54u);  // 00569686 mov eax, [0x00921E54]
    W32(c.esp + 0x20u, c.ecx);  // 0056968B mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0xCD4u);  // 0056968F mov ecx, [eax+0xCD4]
    W32(c.esp + 0x24u, c.edx);  // 00569695 mov [esp+0x24], edx
    Push(c, c.ecx);  // 00569699 push ecx
    c.edx = c.esp + 0x5Cu;  // 0056969A lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0056969E push edx
    CallAt(c, R32(0x922BA0u), 0x005696A5);  // 0056969F call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005696A5 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005696A7 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005696AA mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 005696AD mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 005696B1 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7F5CFCu));  // 005696B7 addss xmm0, [0x007F5CFC]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005696BF movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 005696C5 movss xmm0, dword ptr [esp+0x28]
    c.ecx = c.esp + 0x3Cu;  // 005696CB lea ecx, [esp+0x3C]
    W32(c.esp + 0x1Cu, c.edx);  // 005696CF mov [esp+0x1C], edx
    c.edx = R32(0x921E68u);  // 005696D3 mov edx, [0x00921E68]
    Push(c, c.ecx);  // 005696D9 push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005696DA movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 005696E0 movss xmm0, dword ptr [esp+0x3C]
    Push(c, c.edx);  // 005696E6 push edx
    W32(c.esp + 0x28u, c.eax);  // 005696E7 mov [esp+0x28], eax
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005696EB movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9227FCu), 0x005696F7);  // 005696F1 call [0x009227FC]
    Push(c, 0x0u);  // 005696F7 push 0x00
    CallAt(c, 0x0011E540, 0x005696FE);  // 005696F9 call 0x0011E540
    c.esp = c.esp + 0x24u;  // 005696FE add esp, 0x24
    goto loc_00569644;  // 00569701 jmp 0x00569644
}

// BroLvl_libeator_WaitTillArgsNoFlag_003768B8_IsDefined_LIBEATOR (0056CC00): calls Scr_WaitTillArgsNoFlag, ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, the script interface's GScr_Delete
void BroLvl_libeator_WaitTillArgsNoFlag_003768B8_IsDefined_LIBEATOR(X86Context& c) {
    Push(c, c.esi);  // 0056CC00 push esi
    Push(c, c.edi);  // 0056CC01 push edi
    Push(c, c.ecx);  // 0056CC02 push ecx
    c.eax = c.esp;  // 0056CC03 mov eax, esp
    Push(c, c.ecx);  // 0056CC05 push ecx
    W32(c.eax, 0x0u);  // 0056CC06 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0056CC0C mov eax, esp
    W32(c.eax, 0x0u);  // 0056CC0E mov dword ptr [eax], 0x00
    c.eax = 0x2706291Fu;  // 0056CC14 mov eax, 0x2706291F
    Push(c, c.eax);  // 0056CC19 push eax
    c.ecx = 0x6730AE8u;  // 0056CC1A mov ecx, 0x6730AE8
    Push(c, c.ecx);  // 0056CC1F push ecx
    Push(c, c.ecx);  // 0056CC20 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0056CC21 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 0056CC25 mov eax, esp
    W32(c.eax, c.ecx);  // 0056CC27 mov [eax], ecx
    CallAt(c, 0x0011E6D0, 0x0056CC2E);  // 0056CC29 call 0x0011E6D0
    c.edi = R32(c.esp + 0x28u);  // 0056CC2E mov edi, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 0056CC32 add esp, 0x10
    c.eax = c.esp;  // 0056CC35 mov eax, esp
    c.esi = c.esp + 0x14u;  // 0056CC37 lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 0056CC3B mov [eax], edi
    CallAt(c, 0x0056AE40, 0x0056CC42);  // 0056CC3D call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056CC42 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056CC44 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0056CC49 jz 0x0056CC8D
        Push(c, c.edi);  // 0056CC4B push edi
        CallAt(c, 0x0011DB20, 0x0056CC51);  // 0056CC4C call 0x0011DB20
        c.esi = c.eax;  // 0056CC51 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056CC53 add esp, 0x04
        if (c.esi == 0) {  // 0056CC58 jnz 0x0056CC5F
            c.esi = 0x922E94u;  // 0056CC5A mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 0056CC5F push 0x3768B8
        c.ecx = c.esi;  // 0056CC64 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056CC6B);  // 0056CC66 call 0x0011DB70
        if (c.eax == 0) {  // 0056CC6D jnz 0x0056CC81
            c.eax = R32(0x922EC0u);  // 0056CC6F mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056CC74 push eax
            Push(c, 0x3768B8u);  // 0056CC75 push 0x3768B8
            c.ecx = c.esi;  // 0056CC7A mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056CC81);  // 0056CC7C call 0x0011EA10
        }
        c.edx = R32(c.eax);  // 0056CC81 mov edx, [eax]
        Push(c, c.edx);  // 0056CC83 push edx
        CallAt(c, R32(0x9221F4u), 0x0056CC8A);  // 0056CC84 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056CC8A add esp, 0x04
    }
    Push(c, c.edi);  // 0056CC8D push edi
    CallAt(c, R32(0x922540u), 0x0056CC94);  // 0056CC8E call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0056CC94 add esp, 0x04
    c.edi = Pop(c);  // 0056CC97 pop edi
    c.esi = Pop(c);  // 0056CC98 pop esi
    return Ret(c);  // 0056CC99 ret
}

// BroLvl_libeator_WaitTill_SetHudMode_cl_disable_ads (0056E120): calls Scr_WaitTill, the script interface's GScr_SetHudMode, the script interface's Ent_ClearFlag400, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's GScr_SetModel, the script interface's Turret_SetTopArc, the script interface's Turret_SetBottomArc, the script interface's Turret_SetLeftArcNeg, the script interface's Turret_SetRightArc, the script interface's GScr_SetCvar ("cl_disable_ads")
void BroLvl_libeator_WaitTill_SetHudMode_cl_disable_ads(X86Context& c) {
    c.eax = R32(0x921E54u);  // 0056E120 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0056E127 jz 0x0056E12E
        c.ecx = c.eax + 0x4u;  // 0056E129 lea ecx, [eax+0x04]
        goto loc_0056E130;  // 0056E12C jmp 0x0056E130
    }
    c.ecx = 0u;  // 0056E12E xor ecx, ecx
loc_0056E130:
    c.eax = 0xF0CF45DDu;  // 0056E130 mov eax, 0xF0CF45DD
    Push(c, c.eax);  // 0056E135 push eax
    Push(c, c.ecx);  // 0056E136 push ecx
    c.ecx = R32(c.ecx);  // 0056E137 mov ecx, [ecx]
    c.eax = c.esp;  // 0056E139 mov eax, esp
    W32(c.eax, c.ecx);  // 0056E13B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0056E142);  // 0056E13D call 0x0011E570
    Push(c, 0x2u);  // 0056E142 push 0x02
    CallAt(c, R32(0x922360u), 0x0056E14A);  // 0056E144 call [0x00922360]
    c.edx = R32(0x921E54u);  // 0056E14A mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD4u);  // 0056E150 mov eax, [edx+0xCD4]
    Push(c, c.eax);  // 0056E156 push eax
    CallAt(c, R32(0x922564u), 0x0056E15D);  // 0056E157 call [0x00922564]
    c.ecx = R32(0x921E54u);  // 0056E15D mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCD4u);  // 0056E163 mov eax, [ecx+0xCD4]
    Push(c, c.eax);  // 0056E169 push eax
    CallAt(c, 0x0011DB20, 0x0056E16F);  // 0056E16A call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 0056E16F add esp, 0x14
    if (c.eax == 0) {  // 0056E174 jnz 0x0056E17B
        c.eax = 0x922E94u;  // 0056E176 mov eax, 0x922E94
    }
    Push(c, 0xCE67DD8u);  // 0056E17B push 0xCE67DD8
    c.ecx = c.eax;  // 0056E180 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0056E187);  // 0056E182 call 0x00458DA0
    c.edx = R32(0x921E54u);  // 0056E187 mov edx, [0x00921E54]
    Push(c, 0x0u);  // 0056E18D push 0x00
    Push(c, c.eax);  // 0056E18F push eax
    c.eax = R32(c.edx + 0xCD4u);  // 0056E190 mov eax, [edx+0xCD4]
    Push(c, c.eax);  // 0056E196 push eax
    CallAt(c, R32(0x922548u), 0x0056E19D);  // 0056E197 call [0x00922548]
    c.ecx = R32(0x921E54u);  // 0056E19D mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xCD4u);  // 0056E1A3 mov edx, [ecx+0xCD4]
    Push(c, 0x42A00000u);  // 0056E1A9 push 0x42A00000
    Push(c, c.edx);  // 0056E1AE push edx
    CallAt(c, R32(0x922660u), 0x0056E1B5);  // 0056E1AF call [0x00922660]
    c.eax = R32(0x921E54u);  // 0056E1B5 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xCD4u);  // 0056E1BA mov ecx, [eax+0xCD4]
    Push(c, 0x42A00000u);  // 0056E1C0 push 0x42A00000
    Push(c, c.ecx);  // 0056E1C5 push ecx
    CallAt(c, R32(0x92265Cu), 0x0056E1CC);  // 0056E1C6 call [0x0092265C]
    c.edx = R32(0x921E54u);  // 0056E1CC mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD4u);  // 0056E1D2 mov eax, [edx+0xCD4]
    Push(c, 0xC1200000u);  // 0056E1D8 push 0xC1200000
    Push(c, c.eax);  // 0056E1DD push eax
    CallAt(c, R32(0x922664u), 0x0056E1E4);  // 0056E1DE call [0x00922664]
    c.ecx = R32(0x921E54u);  // 0056E1E4 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xCD4u);  // 0056E1EA mov edx, [ecx+0xCD4]
    Push(c, 0x42F00000u);  // 0056E1F0 push 0x42F00000
    Push(c, c.edx);  // 0056E1F5 push edx
    CallAt(c, R32(0x922668u), 0x0056E1FC);  // 0056E1F6 call [0x00922668]
    Push(c, 0x82E098u);  // 0056E1FC push 0x82E098
    Push(c, 0x834394u);  // 0056E201 push 0x834394
    CallAt(c, R32(0x9222E4u), 0x0056E20C);  // 0056E206 call [0x009222E4]
    c.esp = c.esp + 0x34u;  // 0056E20C add esp, 0x34
    return Ret(c);  // 0056E20F ret
}

// BroLvl_libeator_EndOn_fire_sound_IsDefined_LIBEATOR_No_abrapstr_defined (0056E2A0): calls the script interface's Scr_EndOn (3 times), ScrField_fire_sound_IsDefined_LIBEATOR, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("No abrapstr defined"), ScrIface_Jump9E8, ScriptKeyTable_GetString, Scr_WaitFrames; in an SEH frame, its script strings released
void BroLvl_libeator_EndOn_fire_sound_IsDefined_LIBEATOR_No_abrapstr_defined(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0056E2A0 push 0xFFFFFFFF
    Push(c, 0x34C2E3u);  // 0056E2A2 push 0x34C2E3
    c.eax = R32(c.fs_base);  // 0056E2A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056E2AD push eax
    W32(c.fs_base, c.esp);  // 0056E2AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0056E2B5 push ecx
    Push(c, c.esi);  // 0056E2B6 push esi
    Push(c, c.edi);  // 0056E2B7 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0056E2B8 mov edi, [esp+0x1C]
    Push(c, 0x6730AE8u);  // 0056E2BC push 0x6730AE8
    Push(c, c.edi);  // 0056E2C1 push edi
    CallAt(c, R32(0x922188u), 0x0056E2C8);  // 0056E2C2 call [0x00922188]
    Push(c, 0x485DE552u);  // 0056E2C8 push 0x485DE552
    Push(c, c.edi);  // 0056E2CD push edi
    CallAt(c, R32(0x922188u), 0x0056E2D4);  // 0056E2CE call [0x00922188]
    Push(c, 0x8C6E48C1u);  // 0056E2D4 push 0x8C6E48C1
    Push(c, c.edi);  // 0056E2D9 push edi
    CallAt(c, R32(0x922188u), 0x0056E2E0);  // 0056E2DA call [0x00922188]
    c.esp = c.esp + 0x14u;  // 0056E2E0 add esp, 0x14
    c.eax = c.esp;  // 0056E2E3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0056E2E5 mov [esp+0x20], esp
    c.esi = c.esp + 0x20u;  // 0056E2E9 lea esi, [esp+0x20]
    W32(c.eax, c.edi);  // 0056E2ED mov [eax], edi
    CallAt(c, 0x0056BB60, 0x0056E2F4);  // 0056E2EF call 0x0056BB60
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0056E2F4 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056E2F6 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 0056E2FB jnz 0x0056E31B
        Push(c, 0x8056E8u);  // 0056E2FD push 0x8056E8
        CallAt(c, 0x005B45B0, 0x0056E307);  // 0056E302 call 0x005B45B0
        c.ecx = R32(c.esp + 0x10u);  // 0056E307 mov ecx, [esp+0x10]
        c.esp = c.esp + 0x4u;  // 0056E30B add esp, 0x04
        c.edi = Pop(c);  // 0056E30E pop edi
        W32(c.fs_base, c.ecx);  // 0056E30F mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 0056E316 pop esi
        c.esp = c.esp + 0x10u;  // 0056E317 add esp, 0x10
        return Ret(c);  // 0056E31A ret
    }
    Push(c, c.edi);  // 0056E31B push edi
    CallAt(c, 0x0011DB20, 0x0056E321);  // 0056E31C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0056E321 add esp, 0x04
    if (c.eax == 0) {  // 0056E326 jnz 0x0056E32D
        c.eax = 0x922E94u;  // 0056E328 mov eax, 0x922E94
    }
    Push(c, 0x6229C1E2u);  // 0056E32D push 0x6229C1E2
    c.ecx = c.eax;  // 0056E332 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0056E339);  // 0056E334 call 0x00458DA0
    Push(c, c.eax);  // 0056E339 push eax
    c.ecx = c.esp + 0xCu;  // 0056E33A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5E0, 0x0056E343);  // 0056E33E call 0x0011D5E0
    W32(c.esp + 0x14u, 0x0u);  // 0056E343 mov dword ptr [esp+0x14], 0x00
    goto loc_0056E350;  // 0056E34B jmp 0x0056E350
loc_0056E350:
    Push(c, 0x0u);  // 0056E350 push 0x00
    CallAt(c, 0x0011E540, 0x0056E357);  // 0056E352 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0056E357 add esp, 0x04
    goto loc_0056E350;  // 0056E35A jmp 0x0056E350
}

// BroLvl_libeator_StartThreadFunctor1_WaitTill (00576E40): calls Scr_StartThreadFunctor1, Scr_WaitTill, the script interface's Scr_QueueNotify (2 times) (notify hash 0xCE9B4905)
void BroLvl_libeator_StartThreadFunctor1_WaitTill(X86Context& c) {
    c.eax = R32(0x921E54u);  // 00576E40 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00576E47 jz 0x00576E4E
        c.ecx = c.eax + 0x4u;  // 00576E49 lea ecx, [eax+0x04]
        goto loc_00576E50;  // 00576E4C jmp 0x00576E50
    }
    c.ecx = 0u;  // 00576E4E xor ecx, ecx
loc_00576E50:
    Push(c, c.ecx);  // 00576E50 push ecx
    c.ecx = R32(c.ecx);  // 00576E51 mov ecx, [ecx]
    c.eax = c.esp;  // 00576E53 mov eax, esp
    Push(c, 0x5689D0u);  // 00576E55 push 0x5689D0
    Push(c, 0x0u);  // 00576E5A push 0x00
    Push(c, 0x0u);  // 00576E5C push 0x00
    Push(c, 0x0u);  // 00576E5E push 0x00
    Push(c, 0x0u);  // 00576E60 push 0x00
    W32(c.eax, c.ecx);  // 00576E62 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00576E69);  // 00576E64 call 0x0011A910
    c.eax = R32(0x921E54u);  // 00576E69 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 00576E6E add esp, 0x18
    if (c.eax != 0) {  // 00576E73 jz 0x00576E7A
        c.ecx = c.eax + 0x4u;  // 00576E75 lea ecx, [eax+0x04]
        goto loc_00576E7C;  // 00576E78 jmp 0x00576E7C
    }
    c.ecx = 0u;  // 00576E7A xor ecx, ecx
loc_00576E7C:
    c.edx = R32(c.ecx);  // 00576E7C mov edx, [ecx]
    c.eax = 0xB2DF0E48u;  // 00576E7E mov eax, 0xB2DF0E48
    Push(c, c.eax);  // 00576E83 push eax
    Push(c, c.ecx);  // 00576E84 push ecx
    c.eax = c.esp;  // 00576E85 mov eax, esp
    W32(c.eax, c.edx);  // 00576E87 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00576E8E);  // 00576E89 call 0x0011E570
    c.eax = R32(0x921E54u);  // 00576E8E mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00576E93 add esp, 0x08
    if (c.eax != 0) {  // 00576E98 jz 0x00576EAF
        c.eax = c.eax + 0x4u;  // 00576E9A add eax, 0x04
        c.eax = R32(c.eax);  // 00576E9D mov eax, [eax]
        Push(c, 0xCE9B4905u);  // 00576E9F push 0xCE9B4905
        Push(c, c.eax);  // 00576EA4 push eax
        CallAt(c, R32(0x9221A4u), 0x00576EAB);  // 00576EA5 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00576EAB add esp, 0x08
        return Ret(c);  // 00576EAE ret
    }
    c.eax = 0u;  // 00576EAF xor eax, eax
    c.eax = R32(c.eax);  // 00576EB1 mov eax, [eax]
    Push(c, 0xCE9B4905u);  // 00576EB3 push 0xCE9B4905
    Push(c, c.eax);  // 00576EB8 push eax
    CallAt(c, R32(0x9221A4u), 0x00576EBF);  // 00576EB9 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00576EBF add esp, 0x08
    return Ret(c);  // 00576EC2 ret
}

// BroLvl_libeator_EndOn_WaitTillOutputEnt_LIBEATOR (005772C0): calls the script interface's Scr_EndOn (2 times), Scr_WaitTillOutputEnt_LIBEATOR, the script interface's GScr_Vehicle_SetSpeed, Scr_Wait, the script interface's Scr_QueueNotify, Scr_Wait (notify hashes 0x485DE552, 0x44FA0000, 0x3E800000, 0xB2DF0E48)
void BroLvl_libeator_EndOn_WaitTillOutputEnt_LIBEATOR(X86Context& c) {
    Push(c, c.ecx);  // 005772C0 push ecx
    c.eax = R32(0x922EC0u);  // 005772C1 mov eax, [0x00922EC0]
    Push(c, c.esi);  // 005772C6 push esi
    c.esi = R32(c.esp + 0xCu);  // 005772C7 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 005772CB push edi
    Push(c, 0x6730AE8u);  // 005772CC push 0x6730AE8
    Push(c, c.esi);  // 005772D1 push esi
    W32(c.esp + 0x10u, c.eax);  // 005772D2 mov [esp+0x10], eax
    CallAt(c, R32(0x922188u), 0x005772DC);  // 005772D6 call [0x00922188]
    Push(c, 0x485DE552u);  // 005772DC push 0x485DE552
    Push(c, c.esi);  // 005772E1 push esi
    CallAt(c, R32(0x922188u), 0x005772E8);  // 005772E2 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 005772E8 add esp, 0x10
    c.edi = 0xAB47D9CAu;  // 005772EB mov edi, 0xAB47D9CA
loc_005772F0:
    c.ecx = c.esp + 0x8u;  // 005772F0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005772F4 push ecx
    Push(c, c.edi);  // 005772F5 push edi
    Push(c, c.ecx);  // 005772F6 push ecx
    c.eax = c.esp;  // 005772F7 mov eax, esp
    W32(c.eax, c.esi);  // 005772F9 mov [eax], esi
    CallAt(c, 0x005B4DA0, 0x00577300);  // 005772FB call 0x005B4DA0
    c.eax = R32(c.esp + 0x14u);  // 00577300 mov eax, [esp+0x14]
    c.esp = c.esp + 0xCu;  // 00577304 add esp, 0x0C
    c.eax = c.eax - 1u;  // 00577307 dec eax
    if (c.eax > 0x3u) goto loc_00577374;  // 0057730B jnbe 0x00577374
    switch (R32(c.eax * 4 + 0x577388u)) {  // 0057730D jmp [eax*4+0x577388]
    case 0x577314u: goto loc_00577314;
    case 0x577324u: goto loc_00577324;
    case 0x577333u: goto loc_00577333;
    case 0x577365u: goto loc_00577365;
    default: return Jump(c, R32(c.eax * 4 + 0x577388u));
    }
loc_00577314:
    c.edx = R32(0x921E54u);  // 00577314 mov edx, [0x00921E54]
    c.xmm[0].f[0] = float(int32_t(R32(c.edx + 0x8A8u)));  // 0057731A cvtsi2ss xmm0, [edx+0x8A8]
    goto loc_00577341;  // 00577322 jmp 0x00577341
loc_00577324:
    c.eax = R32(0x921E54u);  // 00577324 mov eax, [0x00921E54]
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0xBACu)));  // 00577329 cvtsi2ss xmm0, [eax+0xBAC]
    goto loc_00577341;  // 00577331 jmp 0x00577341
loc_00577333:
    c.ecx = R32(0x921E54u);  // 00577333 mov ecx, [0x00921E54]
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0x874u)));  // 00577339 cvtsi2ss xmm0, [ecx+0x874]
loc_00577341:
    Push(c, 0x44FA0000u);  // 00577341 push 0x44FA0000
    Push(c, c.ecx);  // 00577346 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00577347 movss [esp], xmm0
    Push(c, c.esi);  // 0057734C push esi
    CallAt(c, R32(0x922890u), 0x00577353);  // 0057734D call [0x00922890]
    c.esp = c.esp + 0xCu;  // 00577353 add esp, 0x0C
    Push(c, 0x3E800000u);  // 00577356 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00577360);  // 0057735B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00577360 add esp, 0x04
    goto loc_005772F0;  // 00577363 jmp 0x005772F0
loc_00577365:
    Push(c, 0xB2DF0E48u);  // 00577365 push 0xB2DF0E48
    Push(c, c.esi);  // 0057736A push esi
    CallAt(c, R32(0x9221A4u), 0x00577371);  // 0057736B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00577371 add esp, 0x08
loc_00577374:
    Push(c, 0x3E800000u);  // 00577374 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0057737E);  // 00577379 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0057737E add esp, 0x04
    goto loc_005772F0;  // 00577381 jmp 0x005772F0
}

// BroLvl_libeator_WaitFrames_HudApi_SetMeterVisible (00578556): calls Scr_WaitFrames, the script interface's HudApi_SetMeterVisible, Scr_WaitFrames, the script interface's HudApi_SetMeterVisible, Scr_StartThreadFunctor1
void BroLvl_libeator_WaitFrames_HudApi_SetMeterVisible(X86Context& c) {
    c.esp = c.esp;  // 00578556 lea esp, [esp]
    c.ecx = c.ecx;  // 0057855D lea ecx, [ecx]
loc_00578560:
    c.eax = R32(0x921E54u);  // 00578560 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA14u)));  // 00578565 mov cl, byte ptr [eax+0xA14]
    if ((c.ecx & 0xFF) != 0) {  // 0057856D jz 0x00578579
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8A4u)));  // 0057856F mov cl, byte ptr [eax+0x8A4]
        if ((c.ecx & 0xFF) != 0) goto loc_00578585;  // 00578577 jnz 0x00578585
    }
    Push(c, 0x0u);  // 00578579 push 0x00
    CallAt(c, 0x0011E540, 0x00578580);  // 0057857B call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00578580 add esp, 0x04
    goto loc_00578560;  // 00578583 jmp 0x00578560
loc_00578585:
    Push(c, 0x1u);  // 00578585 push 0x01
    CallAt(c, R32(0x92236Cu), 0x0057858D);  // 00578587 call [0x0092236C]
    c.eax = R32(0x921E54u);  // 0057858D mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA14u)));  // 00578592 mov cl, byte ptr [eax+0xA14]
    c.esp = c.esp + 0x4u;  // 00578598 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_005785C3;  // 0057859D jz 0x005785C3
loc_005785A0:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8A4u)));  // 005785A0 mov cl, byte ptr [eax+0x8A4]
    if ((c.ecx & 0xFF) == 0) goto loc_005785C3;  // 005785A8 jz 0x005785C3
    Push(c, 0x0u);  // 005785AA push 0x00
    CallAt(c, 0x0011E540, 0x005785B1);  // 005785AC call 0x0011E540
    c.eax = R32(0x921E54u);  // 005785B1 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA14u)));  // 005785B6 mov cl, byte ptr [eax+0xA14]
    c.esp = c.esp + 0x4u;  // 005785BC add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_005785A0;  // 005785C1 jnz 0x005785A0
loc_005785C3:
    Push(c, 0x0u);  // 005785C3 push 0x00
    CallAt(c, R32(0x92236Cu), 0x005785CB);  // 005785C5 call [0x0092236C]
    c.eax = R32(0x921E54u);  // 005785CB mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005785D0 add esp, 0x04
    if (c.eax != 0) {  // 005785D5 jz 0x005785DC
        c.eax = c.eax + 0x4u;  // 005785D7 add eax, 0x04
        goto loc_005785DE;  // 005785DA jmp 0x005785DE
    }
    c.eax = 0u;  // 005785DC xor eax, eax
loc_005785DE:
    c.edx = R32(c.eax);  // 005785DE mov edx, [eax]
    Push(c, c.ecx);  // 005785E0 push ecx
    c.ecx = c.esp;  // 005785E1 mov ecx, esp
    Push(c, 0x578530u);  // 005785E3 push 0x578530
    Push(c, 0x0u);  // 005785E8 push 0x00
    Push(c, 0x0u);  // 005785EA push 0x00
    Push(c, 0x0u);  // 005785EC push 0x00
    Push(c, 0x0u);  // 005785EE push 0x00
    W32(c.ecx, c.edx);  // 005785F0 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x005785F7);  // 005785F2 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005785F7 add esp, 0x18
    return Ret(c);  // 005785FA ret
}

// BroLvl_libeator_WaitTill_ScrIface_Jump9E8 (0057C8D0): calls Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, BroLvl_liberator_SetKeyFieldsFromDefaults
void BroLvl_libeator_WaitTill_ScrIface_Jump9E8(X86Context& c) {
    Push(c, c.esi);  // 0057C8D0 push esi
    Push(c, c.edi);  // 0057C8D1 push edi
    c.edi = R32(c.esp + 0x10u);  // 0057C8D2 mov edi, [esp+0x10]
    c.eax = 0xB6A4530u;  // 0057C8D6 mov eax, 0xB6A4530
    Push(c, c.eax);  // 0057C8DB push eax
    Push(c, c.ecx);  // 0057C8DC push ecx
    c.eax = c.esp;  // 0057C8DD mov eax, esp
    W32(c.eax, c.edi);  // 0057C8DF mov [eax], edi
    CallAt(c, 0x0011E570, 0x0057C8E6);  // 0057C8E1 call 0x0011E570
    c.eax = R32(0x921E54u);  // 0057C8E6 mov eax, [0x00921E54]
    c.esi = R32(c.eax + 0x990u);  // 0057C8EB mov esi, [eax+0x990]
    c.esi = c.esi - 1u;  // 0057C8F1 dec esi
    Push(c, c.edi);  // 0057C8F2 push edi
    W32(c.eax + 0x990u, c.esi);  // 0057C8F3 mov [eax+0x990], esi
    CallAt(c, 0x0011DB20, 0x0057C8FE);  // 0057C8F9 call 0x0011DB20
    c.esi = c.eax;  // 0057C8FE mov esi, eax
    c.esp = c.esp + 0xCu;  // 0057C900 add esp, 0x0C
    if (c.esi == 0) {  // 0057C905 jnz 0x0057C90C
        c.esi = 0x922E94u;  // 0057C907 mov esi, 0x922E94
    }
    Push(c, 0xCAA8A9A7u);  // 0057C90C push 0xCAA8A9A7
    c.ecx = c.esi;  // 0057C911 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057C918);  // 0057C913 call 0x0011DB70
    if (c.eax == 0) {  // 0057C91A jnz 0x0057C936
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0057C91C mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0057C921 mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 0057C925 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 0057C929 push ecx
        Push(c, 0xCAA8A9A7u);  // 0057C92A push 0xCAA8A9A7
        c.ecx = c.esi;  // 0057C92F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057C936);  // 0057C931 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0057C936 mov byte ptr [eax], 0x00
    c.eax = R32(0x921E54u);  // 0057C939 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0057C940 jz 0x0057C947
        c.ecx = c.eax + 0x4u;  // 0057C942 lea ecx, [eax+0x04]
        goto loc_0057C949;  // 0057C945 jmp 0x0057C949
    }
    c.ecx = 0u;  // 0057C947 xor ecx, ecx
loc_0057C949:
    Push(c, c.ecx);  // 0057C949 push ecx
    c.eax = c.esp;  // 0057C94A mov eax, esp
    W32(c.eax, c.edi);  // 0057C94C mov [eax], edi
    c.edx = R32(c.ecx);  // 0057C94E mov edx, [ecx]
    Push(c, c.ecx);  // 0057C950 push ecx
    c.eax = c.esp;  // 0057C951 mov eax, esp
    W32(c.eax, c.edx);  // 0057C953 mov [eax], edx
    CallAt(c, 0x00570E40, 0x0057C95A);  // 0057C955 call 0x00570E40
    c.esp = c.esp + 0x8u;  // 0057C95A add esp, 0x08
    c.edi = Pop(c);  // 0057C95D pop edi
    c.esi = Pop(c);  // 0057C95E pop esi
    return Ret(c);  // 0057C95F ret
}

// BroLvl_libeator_EndOn_StartThreadFunctor1 (0057CB00): calls the script interface's Scr_EndOn (3 times), Scr_StartThreadFunctor1, ScrField_Default_EEAD8089, ScrField_Default_EF6522F9, the script interface's Scr_RandomInt, the script interface's Scr_TurretFire (2 times), Scr_Wait, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomInt
void BroLvl_libeator_EndOn_StartThreadFunctor1(X86Context& c) {
    Push(c, c.ebx);  // 0057CB00 push ebx
    Push(c, c.ebp);  // 0057CB01 push ebp
    Push(c, c.esi);  // 0057CB02 push esi
    c.esi = R32(c.esp + 0x10u);  // 0057CB03 mov esi, [esp+0x10]
    Push(c, c.edi);  // 0057CB07 push edi
    Push(c, 0xB6A4530u);  // 0057CB08 push 0xB6A4530
    Push(c, c.esi);  // 0057CB0D push esi
    CallAt(c, R32(0x922188u), 0x0057CB14);  // 0057CB0E call [0x00922188]
    Push(c, 0x6730AE8u);  // 0057CB14 push 0x6730AE8
    Push(c, c.esi);  // 0057CB19 push esi
    CallAt(c, R32(0x922188u), 0x0057CB20);  // 0057CB1A call [0x00922188]
    Push(c, 0xC7309F8u);  // 0057CB20 push 0xC7309F8
    Push(c, c.esi);  // 0057CB25 push esi
    CallAt(c, R32(0x922188u), 0x0057CB2C);  // 0057CB26 call [0x00922188]
    c.esp = c.esp + 0x14u;  // 0057CB2C add esp, 0x14
    c.eax = c.esp;  // 0057CB2F mov eax, esp
    Push(c, 0x571F60u);  // 0057CB31 push 0x571F60
    Push(c, 0x0u);  // 0057CB36 push 0x00
    Push(c, 0x0u);  // 0057CB38 push 0x00
    Push(c, 0x0u);  // 0057CB3A push 0x00
    Push(c, 0x0u);  // 0057CB3C push 0x00
    W32(c.eax, c.esi);  // 0057CB3E mov [eax], esi
    CallAt(c, 0x0011A910, 0x0057CB45);  // 0057CB40 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 0057CB45 add esp, 0x14
    c.eax = c.esp;  // 0057CB48 mov eax, esp
    W32(c.eax, c.esi);  // 0057CB4A mov [eax], esi
    CallAt(c, 0x0012ED10, 0x0057CB51);  // 0057CB4C call 0x0012ED10
    c.ebx = R32(c.eax);  // 0057CB51 mov ebx, [eax]
    c.eax = c.esp;  // 0057CB53 mov eax, esp
    W32(c.eax, c.esi);  // 0057CB55 mov [eax], esi
    CallAt(c, 0x0012E160, 0x0057CB5C);  // 0057CB57 call 0x0012E160
    c.ebp = R32(c.eax);  // 0057CB5C mov ebp, [eax]
    Push(c, 0x5u);  // 0057CB5E push 0x05
    CallAt(c, R32(0x92222Cu), 0x0057CB66);  // 0057CB60 call [0x0092222C]
    c.esi = c.eax;  // 0057CB66 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0057CB68 add esp, 0x08
    c.esi = c.esi + 0x3u;  // 0057CB6B add esi, 0x03
    c.edi = 0u;  // 0057CB6E xor edi, edi
loc_0057CB70:
    Push(c, 0x0u);  // 0057CB70 push 0x00
    Push(c, c.ebx);  // 0057CB72 push ebx
    CallAt(c, R32(0x922580u), 0x0057CB79);  // 0057CB73 call [0x00922580]
    Push(c, 0x0u);  // 0057CB79 push 0x00
    Push(c, c.ebp);  // 0057CB7B push ebp
    CallAt(c, R32(0x922580u), 0x0057CB82);  // 0057CB7C call [0x00922580]
    Push(c, 0x3E19999Au);  // 0057CB82 push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x0057CB8C);  // 0057CB87 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0057CB8C add esp, 0x14
    c.edi = c.edi + 1u;  // 0057CB8F inc edi
    if (int32_t(c.edi) <= int32_t(c.esi)) goto loc_0057CB70;  // 0057CB92 jle 0x0057CB70
    Push(c, 0x3F000000u);  // 0057CB94 push 0x3F000000
    CallAt(c, R32(0x922230u), 0x0057CB9F);  // 0057CB99 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057CB9F fadd [0x0083EC24]
    FstpF(c, c.esp);  // 0057CBA5 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0057CBAD);  // 0057CBA8 call 0x0011E4F0
    Push(c, 0x5u);  // 0057CBAD push 0x05
    c.edi = 0u;  // 0057CBAF xor edi, edi
    CallAt(c, R32(0x92222Cu), 0x0057CBB7);  // 0057CBB1 call [0x0092222C]
    c.esi = c.eax;  // 0057CBB7 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0057CBB9 add esp, 0x08
    c.esi = c.esi + 0x3u;  // 0057CBBC add esi, 0x03
    goto loc_0057CB70;  // 0057CBBF jmp 0x0057CB70
}

// BroLvl_libeator_EndOn_WaitTill (0058DFE0): calls the script interface's Scr_EndOn, Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's Ent_UseBy, Scr_StartThreadFunctor1 (2 times) (notify hash 0xC4AADE2B)
void BroLvl_libeator_EndOn_WaitTill(X86Context& c) {
    c.eax = R32(0x921E54u);  // 0058DFE0 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xBA4u);  // 0058DFE5 mov eax, [eax+0xBA4]
    Push(c, 0x6D65A05u);  // 0058DFEB push 0x6D65A05
    Push(c, c.eax);  // 0058DFF0 push eax
    CallAt(c, R32(0x922188u), 0x0058DFF7);  // 0058DFF1 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0058DFF7 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 0058DFFA mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0058DFFF push eax
    Push(c, c.ecx);  // 0058E000 push ecx
    c.ecx = R32(0x921E54u);  // 0058E001 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA6Cu);  // 0058E007 mov edx, [ecx+0xA6C]
    c.eax = c.esp;  // 0058E00D mov eax, esp
    W32(c.eax, c.edx);  // 0058E00F mov [eax], edx
    CallAt(c, 0x0011E570, 0x0058E016);  // 0058E011 call 0x0011E570
    c.eax = R32(0x921E54u);  // 0058E016 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0058E01B add esp, 0x08
    if (c.eax != 0) {  // 0058E020 jz 0x0058E027
        c.eax = c.eax + 0x4u;  // 0058E022 add eax, 0x04
        goto loc_0058E029;  // 0058E025 jmp 0x0058E029
    }
    c.eax = 0u;  // 0058E027 xor eax, eax
loc_0058E029:
    c.eax = R32(c.eax);  // 0058E029 mov eax, [eax]
    Push(c, 0xC4AADE2Bu);  // 0058E02B push 0xC4AADE2B
    Push(c, c.eax);  // 0058E030 push eax
    CallAt(c, R32(0x9221A4u), 0x0058E037);  // 0058E031 call [0x009221A4]
    c.ecx = R32(0x921E68u);  // 0058E037 mov ecx, [0x00921E68]
    c.edx = R32(0x921E54u);  // 0058E03D mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBA4u);  // 0058E043 mov eax, [edx+0xBA4]
    Push(c, c.ecx);  // 0058E049 push ecx
    Push(c, c.eax);  // 0058E04A push eax
    CallAt(c, R32(0x92252Cu), 0x0058E051);  // 0058E04B call [0x0092252C]
    c.ecx = R32(0x921E54u);  // 0058E051 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xBA4u);  // 0058E057 mov edx, [ecx+0xBA4]
    c.esp = c.esp + 0xCu;  // 0058E05D add esp, 0x0C
    c.eax = c.esp;  // 0058E060 mov eax, esp
    Push(c, 0x582220u);  // 0058E062 push 0x582220
    Push(c, 0x0u);  // 0058E067 push 0x00
    Push(c, 0x0u);  // 0058E069 push 0x00
    Push(c, 0x0u);  // 0058E06B push 0x00
    Push(c, 0x0u);  // 0058E06D push 0x00
    W32(c.eax, c.edx);  // 0058E06F mov [eax], edx
    CallAt(c, 0x0011A910, 0x0058E076);  // 0058E071 call 0x0011A910
    c.eax = R32(0x921E54u);  // 0058E076 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0058E07B add esp, 0x18
    if (c.eax != 0) {  // 0058E080 jz 0x0058E087
        c.eax = c.eax + 0x4u;  // 0058E082 add eax, 0x04
        goto loc_0058E089;  // 0058E085 jmp 0x0058E089
    }
    c.eax = 0u;  // 0058E087 xor eax, eax
loc_0058E089:
    c.eax = R32(c.eax);  // 0058E089 mov eax, [eax]
    Push(c, c.ecx);  // 0058E08B push ecx
    c.ecx = c.esp;  // 0058E08C mov ecx, esp
    Push(c, 0x58DFE0u);  // 0058E08E push 0x58DFE0
    Push(c, 0x0u);  // 0058E093 push 0x00
    Push(c, 0x0u);  // 0058E095 push 0x00
    Push(c, 0x0u);  // 0058E097 push 0x00
    Push(c, 0x0u);  // 0058E099 push 0x00
    W32(c.ecx, c.eax);  // 0058E09B mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0058E0A2);  // 0058E09D call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0058E0A2 add esp, 0x18
    return Ret(c);  // 0058E0A5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005671B0) { decomp::BroLvl_libeator_GetOrigin_Spawn_script_origin(ctx); }
DECOMP_FUNC(005680D0) { decomp::BroLvl_libeator_GetAngles_Turret_SetRightArc(ctx); }
DECOMP_FUNC(00569620) { decomp::BroLvl_libeator_EndOn_GetAngles(ctx); }
DECOMP_FUNC(0056CC00) { decomp::BroLvl_libeator_WaitTillArgsNoFlag_003768B8_IsDefined_LIBEATOR(ctx); }
DECOMP_FUNC(0056E120) { decomp::BroLvl_libeator_WaitTill_SetHudMode_cl_disable_ads(ctx); }
DECOMP_FUNC(0056E2A0) { decomp::BroLvl_libeator_EndOn_fire_sound_IsDefined_LIBEATOR_No_abrapstr_defined(ctx); }
DECOMP_FUNC(00576E40) { decomp::BroLvl_libeator_StartThreadFunctor1_WaitTill(ctx); }
DECOMP_FUNC(005772C0) { decomp::BroLvl_libeator_EndOn_WaitTillOutputEnt_LIBEATOR(ctx); }
DECOMP_FUNC(00578556) { decomp::BroLvl_libeator_WaitFrames_HudApi_SetMeterVisible(ctx); }
DECOMP_FUNC(0057C8D0) { decomp::BroLvl_libeator_WaitTill_ScrIface_Jump9E8(ctx); }
DECOMP_FUNC(0057CB00) { decomp::BroLvl_libeator_EndOn_StartThreadFunctor1(ctx); }
DECOMP_FUNC(0058DFE0) { decomp::BroLvl_libeator_EndOn_WaitTill(ctx); }
