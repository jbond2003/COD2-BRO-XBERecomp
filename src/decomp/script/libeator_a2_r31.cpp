// script / LIBEATOR mission section, agent 2 round 31: libeator level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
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

// BroLvl_liberator_FighterSmokeTrail (0056F110): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, BroLvl_libeator_EntFlag1CC429BB, ScrField_1CC429BB_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_D8D2AA25_LIBEATOR, ScrField_1CC429BB_LIBEATOR, ScrField_C51BB6D1_LIBEATOR, ScrIface_GetVec3_61C ("tag_tankspawn"), ScrCall_GScr_Spawn ("script_origin"), ScrCall_ScrEnt_GetAngles, ScrObj_SetVec3_BA4, ScrIface_Jump4FC, the script interface's Scr_RandomInt ("smk_trail_fighter_pushed_a_lc"), ScrIface_GetVec3_61C ("tag_engine"), ScrCall_GScr_Spawn ("script_origin"), ScrCall_ScrEnt_GetAngles, ScrObj_SetVec3_BA4, ScrIface_Jump4FC, Scr_StartThread_ent_i_f_LIBEATOR ("smk_trail_fighter_pushed_b_lc"), ScrField_06ED1733_LIBEATOR, Scr_StartThread_ent_i_f_LIBEATOR ("smk_trail_fighter_pushed_b_lc"), ScrField_06ED1732_LIBEATOR, Scr_StartThread_ent_i_f_LIBEATOR ("smk_trail_fighter_pushed_b_lc"), ScrField_06ED1731_LIBEATOR, ScrCall_ScrEnt_GetOrigin ("script_origin"), ScrCall_GScr_Spawn, ScrCall_ScrEnt_GetAngles, ScrObj_SetVec3_BA4, ScrIface_Jump4FC, Scr_StartThread_ent_i_f_LIBEATOR ("smk_trail_fighter_pushed_b_lc"), ScrField_003768B8_LIBEATOR, Scr_StartThread_ent_ent_ent_PROLOGUE (2 times); in an SEH frame, its script strings released
void BroLvl_liberator_FighterSmokeTrail(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0056F110 push 0xFFFFFFFF
    Push(c, 0x34C386u);  // 0056F112 push 0x34C386
    c.eax = R32(c.fs_base);  // 0056F117 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056F11D push eax
    W32(c.fs_base, c.esp);  // 0056F11E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xA0u;  // 0056F125 sub esp, 0xA0
    LoadSS(c, 0, R32(0x922EB8u));  // 0056F12B movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebp);  // 0056F133 push ebp
    Push(c, c.esi);  // 0056F134 push esi
    Push(c, c.edi);  // 0056F135 push edi
    c.edi = R32(c.esp + 0xBCu);  // 0056F136 mov edi, [esp+0xBC]
    c.ebp = 0u;  // 0056F13D xor ebp, ebp
    Push(c, c.edi);  // 0056F13F push edi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0056F140 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0056F146 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0056F14C movss [esp+0x24], xmm0
    W32(c.esp + 0x14u, c.ebp);  // 0056F152 mov [esp+0x14], ebp
    CallAt(c, 0x0011DB20, 0x0056F15B);  // 0056F156 call 0x0011DB20
    c.esi = c.eax;  // 0056F15B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056F15D add esp, 0x04
    if (c.esi == c.ebp) {  // 0056F162 jnz 0x0056F169
        c.esi = 0x922E94u;  // 0056F164 mov esi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 0056F169 push 0xA6289AC2
    c.ecx = c.esi;  // 0056F16E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056F175);  // 0056F170 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0056F177 jnz 0x0056F186
        Push(c, c.ebp);  // 0056F179 push ebp
        Push(c, 0xA6289AC2u);  // 0056F17A push 0xA6289AC2
        c.ecx = c.esi;  // 0056F17F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056F186);  // 0056F181 call 0x0011EA10
    }
    Push(c, c.ecx);  // 0056F186 push ecx
    c.eax = c.esp;  // 0056F187 mov eax, esp
    c.esi = c.esp + 0x1Bu;  // 0056F189 lea esi, [esp+0x1B]
    W32(c.esp + 0x10u, c.esp);  // 0056F18D mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0056F191 mov [eax], edi
    CallAt(c, 0x0056BA90, 0x0056F198);  // 0056F193 call 0x0056BA90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056F198 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056F19A add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 0056F19F jnz 0x0056F1B5
        Push(c, c.ecx);  // 0056F1A1 push ecx
        c.eax = c.esp;  // 0056F1A2 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0056F1A4 mov [esp+0x10], esp
        W32(c.eax, c.edi);  // 0056F1A8 mov [eax], edi
        CallAt(c, 0x0056BA40, 0x0056F1AF);  // 0056F1AA call 0x0056BA40
        c.esp = c.esp + 0x4u;  // 0056F1AF add esp, 0x04
        W8(c.eax, uint8_t(0x0u));  // 0056F1B2 mov byte ptr [eax], 0x00
    }
    Push(c, c.edi);  // 0056F1B5 push edi
    CallAt(c, 0x0011DB20, 0x0056F1BB);  // 0056F1B6 call 0x0011DB20
    c.esi = c.eax;  // 0056F1BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056F1BD add esp, 0x04
    if (c.esi == c.ebp) {  // 0056F1C2 jnz 0x0056F1C9
        c.esi = 0x922E94u;  // 0056F1C4 mov esi, 0x922E94
    }
    Push(c, 0x1CC429BBu);  // 0056F1C9 push 0x1CC429BB
    c.ecx = c.esi;  // 0056F1CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056F1D5);  // 0056F1D0 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0056F1D7 jnz 0x0056F1F3
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0056F1D9 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 0056F1DE mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 0056F1E2 mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0056F1E6 push ecx
        Push(c, 0x1CC429BBu);  // 0056F1E7 push 0x1CC429BB
        c.ecx = c.esi;  // 0056F1EC mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056F1F3);  // 0056F1EE call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x1u) goto loc_0056F64A;  // 0056F1F6 jz 0x0056F64A
    Push(c, c.ecx);  // 0056F1FC push ecx
    c.eax = c.esp;  // 0056F1FD mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0056F1FF mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0056F203 mov [eax], edi
    CallAt(c, 0x0056B7B0, 0x0056F20A);  // 0056F205 call 0x0056B7B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056F20A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056F20C add esp, 0x04
    if ((c.ecx & 0xFF) == 0x1u) goto loc_0056F64A;  // 0056F212 jz 0x0056F64A
    Push(c, c.ecx);  // 0056F218 push ecx
    c.eax = c.esp;  // 0056F219 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0056F21B mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0056F21F mov [eax], edi
    CallAt(c, 0x0056BA40, 0x0056F226);  // 0056F221 call 0x0056BA40
    W8(c.eax, uint8_t(0x1u));  // 0056F226 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0056F229 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0056F22B mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 0056F22F mov [eax], edi
    CallAt(c, 0x0056AED0, 0x0056F236);  // 0056F231 call 0x0056AED0
    c.eax = R32(c.eax);  // 0056F236 mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 0056F238 add esp, 0x04
    if (c.eax > 0x3u) goto loc_0056F5D0;  // 0056F23E jnbe 0x0056F5D0
    switch (R32(c.eax * 4 + 0x56F664u)) {  // 0056F244 jmp [eax*4+0x56F664]
    case 0x56F24Bu: goto loc_0056F24B;
    case 0x56F33Cu: goto loc_0056F33C;
    case 0x56F4DCu: goto loc_0056F4DC;
    default: return Jump(c, R32(c.eax * 4 + 0x56F664u));
    }
loc_0056F24B:
    Push(c, 0x80577Cu);  // 0056F24B push 0x80577C
    c.ecx = c.esp + 0x28u;  // 0056F250 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0056F259);  // 0056F254 call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 0056F259 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0056F25D push edx
    c.eax = c.esp + 0xC0u;  // 0056F25E lea eax, [esp+0xC0]
    Push(c, c.eax);  // 0056F265 push eax
    c.ecx = c.esp + 0x6Cu;  // 0056F266 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0056F26A push ecx
    W32(c.esp + 0xC0u, c.ebp);  // 0056F26B mov [esp+0xC0], ebp
    CallAt(c, 0x0011A4A0, 0x0056F277);  // 0056F272 call 0x0011A4A0
    c.edx = R32(c.eax);  // 0056F277 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 0056F279 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0056F27D mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0056F280 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 0056F284 mov edx, [eax+0x08]
    c.esp = c.esp + 0xCu;  // 0056F287 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 0056F28A lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.edx);  // 0056F28E mov [esp+0x20], edx
    W32(c.esp + 0xB4u, 0xFFFFFFFFu);  // 0056F292 mov dword ptr [esp+0xB4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056F2A2);  // 0056F29D call 0x0011D640
    Push(c, 0x83AB88u);  // 0056F2A2 push 0x83AB88
    c.ecx = c.esp + 0x30u;  // 0056F2A7 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0056F2B0);  // 0056F2AB call 0x0011EB50
    Push(c, c.ebp);  // 0056F2B0 push ebp
    c.ecx = c.esp + 0x1Cu;  // 0056F2B1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0056F2B5 push ecx
    Push(c, c.eax);  // 0056F2B6 push eax
    c.edx = c.esp + 0x58u;  // 0056F2B7 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0056F2BB push edx
    W32(c.esp + 0xC4u, 0x1u);  // 0056F2BC mov dword ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011A390, 0x0056F2CC);  // 0056F2C7 call 0x0011A390
    c.esi = R32(c.eax);  // 0056F2CC mov esi, [eax]
    c.esp = c.esp + 0x10u;  // 0056F2CE add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 0056F2D1 lea ecx, [esp+0x2C]
    W32(c.esp + 0x10u, c.esi);  // 0056F2D5 mov [esp+0x10], esi
    W32(c.esp + 0xB4u, 0xFFFFFFFFu);  // 0056F2D9 mov dword ptr [esp+0xB4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056F2E9);  // 0056F2E4 call 0x0011D640
    c.eax = c.esp + 0x7Cu;  // 0056F2E9 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 0056F2ED push eax
    c.ecx = c.esp + 0xC0u;  // 0056F2EE lea ecx, [esp+0xC0]
    CallAt(c, 0x00119FF0, 0x0056F2FA);  // 0056F2F5 call 0x00119FF0
    Push(c, c.eax);  // 0056F2FA push eax
    c.ecx = c.esp + 0x14u;  // 0056F2FB lea ecx, [esp+0x14]
    CallAt(c, 0x00119FC0, 0x0056F304);  // 0056F2FF call 0x00119FC0
    c.ecx = c.esp + 0xBCu;  // 0056F304 lea ecx, [esp+0xBC]
    Push(c, c.ecx);  // 0056F30B push ecx
    c.edx = c.esp + 0x14u;  // 0056F30C lea edx, [esp+0x14]
    Push(c, c.edx);  // 0056F310 push edx
    CallAt(c, 0x0011A3E0, 0x0056F316);  // 0056F311 call 0x0011A3E0
    c.esp = c.esp + 0x4u;  // 0056F316 add esp, 0x04
    c.ecx = c.esp;  // 0056F319 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0056F31B mov [esp+0x10], esp
    Push(c, 0x80575Cu);  // 0056F31F push 0x80575C
    CallAt(c, 0x0011EB50, 0x0056F329);  // 0056F324 call 0x0011EB50
    Push(c, c.ecx);  // 0056F329 push ecx
    c.eax = c.esp;  // 0056F32A mov eax, esp
    W32(c.eax, c.esi);  // 0056F32C mov [eax], esi
    c.eax = c.esp + 0x60u;  // 0056F32E lea eax, [esp+0x60]
    W32(c.esp + 0x14u, c.esp);  // 0056F332 mov [esp+0x14], esp
    Push(c, c.eax);  // 0056F336 push eax
    goto loc_0056F5B2;  // 0056F337 jmp 0x0056F5B2
loc_0056F33C:
    Push(c, 0x3u);  // 0056F33C push 0x03
    CallAt(c, R32(0x92222Cu), 0x0056F344);  // 0056F33E call [0x0092222C]
    c.esi = c.eax;  // 0056F344 mov esi, eax
    c.esi = c.esi + 1u;  // 0056F346 inc esi
    Push(c, c.esi);  // 0056F347 push esi
    c.edx = c.esp + 0x38u;  // 0056F348 lea edx, [esp+0x38]
    Push(c, 0x7FCF20u);  // 0056F34C push 0x7FCF20
    Push(c, c.edx);  // 0056F351 push edx
    CallAt(c, 0x0011A7D0, 0x0056F357);  // 0056F352 call 0x0011A7D0
    Push(c, c.eax);  // 0056F357 push eax
    c.eax = c.esp + 0xD0u;  // 0056F358 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 0056F35F push eax
    c.ecx = c.esp + 0xACu;  // 0056F360 lea ecx, [esp+0xAC]
    Push(c, c.ecx);  // 0056F367 push ecx
    W32(c.esp + 0xD0u, 0x2u);  // 0056F368 mov dword ptr [esp+0xD0], 0x02
    CallAt(c, 0x0011A4A0, 0x0056F378);  // 0056F373 call 0x0011A4A0
    c.edx = R32(c.eax);  // 0056F378 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 0056F37A mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0056F37E mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0056F381 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 0056F385 mov edx, [eax+0x08]
    c.esp = c.esp + 0x1Cu;  // 0056F388 add esp, 0x1C
    c.ecx = c.esp + 0x30u;  // 0056F38B lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, c.edx);  // 0056F38F mov [esp+0x20], edx
    W32(c.esp + 0xB4u, 0xFFFFFFFFu);  // 0056F393 mov dword ptr [esp+0xB4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056F3A3);  // 0056F39E call 0x0011D640
    Push(c, 0x83AB88u);  // 0056F3A3 push 0x83AB88
    c.ecx = c.esp + 0x38u;  // 0056F3A8 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0056F3B1);  // 0056F3AC call 0x0011EB50
    Push(c, c.ebp);  // 0056F3B1 push ebp
    c.ecx = c.esp + 0x1Cu;  // 0056F3B2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0056F3B6 push ecx
    Push(c, c.eax);  // 0056F3B7 push eax
    c.edx = c.esp + 0x54u;  // 0056F3B8 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0056F3BC push edx
    W32(c.esp + 0xC4u, 0x3u);  // 0056F3BD mov dword ptr [esp+0xC4], 0x03
    CallAt(c, 0x0011A390, 0x0056F3CD);  // 0056F3C8 call 0x0011A390
    c.ebp = R32(c.eax);  // 0056F3CD mov ebp, [eax]
    c.esp = c.esp + 0x10u;  // 0056F3CF add esp, 0x10
    c.ecx = c.esp + 0x34u;  // 0056F3D2 lea ecx, [esp+0x34]
    W32(c.esp + 0x10u, c.ebp);  // 0056F3D6 mov [esp+0x10], ebp
    W32(c.esp + 0xB4u, 0xFFFFFFFFu);  // 0056F3DA mov dword ptr [esp+0xB4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056F3EA);  // 0056F3E5 call 0x0011D640
    c.eax = c.esp + 0x70u;  // 0056F3EA lea eax, [esp+0x70]
    Push(c, c.eax);  // 0056F3EE push eax
    c.ecx = c.esp + 0xC0u;  // 0056F3EF lea ecx, [esp+0xC0]
    CallAt(c, 0x00119FF0, 0x0056F3FB);  // 0056F3F6 call 0x00119FF0
    Push(c, c.eax);  // 0056F3FB push eax
    c.ecx = c.esp + 0x14u;  // 0056F3FC lea ecx, [esp+0x14]
    CallAt(c, 0x00119FC0, 0x0056F405);  // 0056F400 call 0x00119FC0
    c.ecx = c.esp + 0xBCu;  // 0056F405 lea ecx, [esp+0xBC]
    Push(c, c.ecx);  // 0056F40C push ecx
    c.edx = c.esp + 0x14u;  // 0056F40D lea edx, [esp+0x14]
    Push(c, c.edx);  // 0056F411 push edx
    CallAt(c, 0x0011A3E0, 0x0056F417);  // 0056F412 call 0x0011A3E0
    c.esp = c.esp + 0x8u;  // 0056F417 add esp, 0x08
    c.esi = c.esi - 1u;  // 0056F41A dec esi
    if (c.esi != 0) {  // 0056F41B jz 0x0056F4A1
        c.esi = c.esi - 1u;  // 0056F421 dec esi
        if (c.esi != 0) {  // 0056F422 jz 0x0056F466
            c.esi = c.esi - 1u;  // 0056F424 dec esi
            if (c.esi != 0) goto loc_0056F5D0;  // 0056F425 jnz 0x0056F5D0
            Push(c, c.ecx);  // 0056F42B push ecx
            c.ecx = c.esp;  // 0056F42C mov ecx, esp
            W32(c.esp + 0x10u, c.esp);  // 0056F42E mov [esp+0x10], esp
            Push(c, 0x80573Cu);  // 0056F432 push 0x80573C
            CallAt(c, 0x0011EB50, 0x0056F43C);  // 0056F437 call 0x0011EB50
            Push(c, c.ecx);  // 0056F43C push ecx
            c.eax = c.esp;  // 0056F43D mov eax, esp
            W32(c.eax, c.ebp);  // 0056F43F mov [eax], ebp
            c.eax = c.esp + 0x4Cu;  // 0056F441 lea eax, [esp+0x4C]
            W32(c.esp + 0x14u, c.esp);  // 0056F445 mov [esp+0x14], esp
            Push(c, c.eax);  // 0056F449 push eax
            CallAt(c, 0x0056F060, 0x0056F44F);  // 0056F44A call 0x0056F060
            c.esp = c.esp + 0x8u;  // 0056F44F add esp, 0x08
            c.esi = c.eax;  // 0056F452 mov esi, eax
            c.eax = c.esp;  // 0056F454 mov eax, esp
            W32(c.esp + 0x10u, c.esp);  // 0056F456 mov [esp+0x10], esp
            W32(c.eax, c.edi);  // 0056F45A mov [eax], edi
            CallAt(c, 0x0056B110, 0x0056F461);  // 0056F45C call 0x0056B110
            goto loc_0056F5C9;  // 0056F461 jmp 0x0056F5C9
        }
        Push(c, c.ecx);  // 0056F466 push ecx
        c.ecx = c.esp;  // 0056F467 mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 0056F469 mov [esp+0x10], esp
        Push(c, 0x80573Cu);  // 0056F46D push 0x80573C
        CallAt(c, 0x0011EB50, 0x0056F477);  // 0056F472 call 0x0011EB50
        Push(c, c.ecx);  // 0056F477 push ecx
        c.eax = c.esp;  // 0056F478 mov eax, esp
        c.edx = c.esp + 0x68u;  // 0056F47A lea edx, [esp+0x68]
        W32(c.esp + 0x14u, c.esp);  // 0056F47E mov [esp+0x14], esp
        Push(c, c.edx);  // 0056F482 push edx
        W32(c.eax, c.ebp);  // 0056F483 mov [eax], ebp
        CallAt(c, 0x0056F060, 0x0056F48A);  // 0056F485 call 0x0056F060
        c.esp = c.esp + 0x8u;  // 0056F48A add esp, 0x08
        c.esi = c.eax;  // 0056F48D mov esi, eax
        c.eax = c.esp;  // 0056F48F mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0056F491 mov [esp+0x10], esp
        W32(c.eax, c.edi);  // 0056F495 mov [eax], edi
        CallAt(c, 0x0056AA70, 0x0056F49C);  // 0056F497 call 0x0056AA70
        goto loc_0056F5C9;  // 0056F49C jmp 0x0056F5C9
    }
    Push(c, c.ecx);  // 0056F4A1 push ecx
    c.ecx = c.esp;  // 0056F4A2 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0056F4A4 mov [esp+0x10], esp
    Push(c, 0x80573Cu);  // 0056F4A8 push 0x80573C
    CallAt(c, 0x0011EB50, 0x0056F4B2);  // 0056F4AD call 0x0011EB50
    Push(c, c.ecx);  // 0056F4B2 push ecx
    c.eax = c.esp;  // 0056F4B3 mov eax, esp
    c.edx = c.esp + 0x5Cu;  // 0056F4B5 lea edx, [esp+0x5C]
    W32(c.esp + 0x14u, c.esp);  // 0056F4B9 mov [esp+0x14], esp
    Push(c, c.edx);  // 0056F4BD push edx
    W32(c.eax, c.ebp);  // 0056F4BE mov [eax], ebp
    CallAt(c, 0x0056F060, 0x0056F4C5);  // 0056F4C0 call 0x0056F060
    c.esp = c.esp + 0x8u;  // 0056F4C5 add esp, 0x08
    c.esi = c.eax;  // 0056F4C8 mov esi, eax
    c.eax = c.esp;  // 0056F4CA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0056F4CC mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0056F4D0 mov [eax], edi
    CallAt(c, 0x0056A980, 0x0056F4D7);  // 0056F4D2 call 0x0056A980
    goto loc_0056F5C9;  // 0056F4D7 jmp 0x0056F5C9
loc_0056F4DC:
    Push(c, 0x83AB88u);  // 0056F4DC push 0x83AB88
    c.ecx = c.esp + 0x2Cu;  // 0056F4E1 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0056F4EA);  // 0056F4E5 call 0x0011EB50
    c.esi = c.eax;  // 0056F4EA mov esi, eax
    c.edx = c.esp + 0x88u;  // 0056F4EC lea edx, [esp+0x88]
    Push(c, c.edx);  // 0056F4F3 push edx
    c.ecx = c.esp + 0xC0u;  // 0056F4F4 lea ecx, [esp+0xC0]
    W32(c.esp + 0xB8u, 0x4u);  // 0056F4FB mov dword ptr [esp+0xB8], 0x04
    CallAt(c, 0x00119DA0, 0x0056F50B);  // 0056F506 call 0x00119DA0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0056F50B movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0056F510 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 0056F515 movss xmm2, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC84u));  // 0056F519 addss xmm0, [0x0083EC84]
    Push(c, c.ebp);  // 0056F521 push ebp
    c.eax = c.esp + 0x3Cu;  // 0056F522 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0056F526 push eax
    c.ecx = c.esp + 0x64u;  // 0056F527 lea ecx, [esp+0x64]
    Push(c, c.esi);  // 0056F52B push esi
    Push(c, c.ecx);  // 0056F52C push ecx
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 0056F52D movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0056F533 movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0056F539 movss [esp+0x50], xmm0
    CallAt(c, 0x0011A390, 0x0056F544);  // 0056F53F call 0x0011A390
    c.esi = R32(c.eax);  // 0056F544 mov esi, [eax]
    c.esp = c.esp + 0x10u;  // 0056F546 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 0056F549 lea ecx, [esp+0x28]
    W32(c.esp + 0x10u, c.esi);  // 0056F54D mov [esp+0x10], esi
    W32(c.esp + 0xB4u, 0xFFFFFFFFu);  // 0056F551 mov dword ptr [esp+0xB4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056F561);  // 0056F55C call 0x0011D640
    c.edx = c.esp + 0xA0u;  // 0056F561 lea edx, [esp+0xA0]
    Push(c, c.edx);  // 0056F568 push edx
    c.ecx = c.esp + 0xC0u;  // 0056F569 lea ecx, [esp+0xC0]
    CallAt(c, 0x00119FF0, 0x0056F575);  // 0056F570 call 0x00119FF0
    Push(c, c.eax);  // 0056F575 push eax
    c.ecx = c.esp + 0x14u;  // 0056F576 lea ecx, [esp+0x14]
    CallAt(c, 0x00119FC0, 0x0056F57F);  // 0056F57A call 0x00119FC0
    c.eax = c.esp + 0xBCu;  // 0056F57F lea eax, [esp+0xBC]
    Push(c, c.eax);  // 0056F586 push eax
    c.ecx = c.esp + 0x14u;  // 0056F587 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0056F58B push ecx
    CallAt(c, 0x0011A3E0, 0x0056F591);  // 0056F58C call 0x0011A3E0
    c.esp = c.esp + 0x4u;  // 0056F591 add esp, 0x04
    c.ecx = c.esp;  // 0056F594 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0056F596 mov [esp+0x10], esp
    Push(c, 0x80573Cu);  // 0056F59A push 0x80573C
    CallAt(c, 0x0011EB50, 0x0056F5A4);  // 0056F59F call 0x0011EB50
    Push(c, c.ecx);  // 0056F5A4 push ecx
    c.eax = c.esp;  // 0056F5A5 mov eax, esp
    c.edx = c.esp + 0x58u;  // 0056F5A7 lea edx, [esp+0x58]
    W32(c.esp + 0x14u, c.esp);  // 0056F5AB mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0056F5AF mov [eax], esi
    Push(c, c.edx);  // 0056F5B1 push edx
loc_0056F5B2:
    CallAt(c, 0x0056F060, 0x0056F5B7);  // 0056F5B2 call 0x0056F060
    c.esp = c.esp + 0x8u;  // 0056F5B7 add esp, 0x08
    c.esi = c.eax;  // 0056F5BA mov esi, eax
    c.eax = c.esp;  // 0056F5BC mov eax, esp
    W32(c.eax, c.edi);  // 0056F5BE mov [eax], edi
    W32(c.esp + 0x10u, c.esp);  // 0056F5C0 mov [esp+0x10], esp
    CallAt(c, 0x0056AE00, 0x0056F5C9);  // 0056F5C4 call 0x0056AE00
loc_0056F5C9:
    c.ecx = R32(c.esi);  // 0056F5C9 mov ecx, [esi]
    c.esp = c.esp + 0x4u;  // 0056F5CB add esp, 0x04
    W32(c.eax, c.ecx);  // 0056F5CE mov [eax], ecx
loc_0056F5D0:
    c.eax = R32(0x921E54u);  // 0056F5D0 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0056F5D7 jz 0x0056F5DE
        c.ecx = c.eax + 0x4u;  // 0056F5D9 lea ecx, [eax+0x04]
        goto loc_0056F5E0;  // 0056F5DC jmp 0x0056F5E0
    }
    c.ecx = 0u;  // 0056F5DE xor ecx, ecx
loc_0056F5E0:
    c.edx = c.esp + 0x10u;  // 0056F5E0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0056F5E4 push edx
    c.eax = c.esp + 0xC0u;  // 0056F5E5 lea eax, [esp+0xC0]
    Push(c, c.eax);  // 0056F5EC push eax
    Push(c, c.ecx);  // 0056F5ED push ecx
    c.ecx = R32(c.ecx);  // 0056F5EE mov ecx, [ecx]
    c.eax = c.esp;  // 0056F5F0 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0056F5F2 mov [esp+0x18], esp
    Push(c, 0x56EF70u);  // 0056F5F6 push 0x56EF70
    Push(c, 0x0u);  // 0056F5FB push 0x00
    Push(c, 0x0u);  // 0056F5FD push 0x00
    Push(c, 0x0u);  // 0056F5FF push 0x00
    Push(c, 0x0u);  // 0056F601 push 0x00
    W32(c.eax, c.ecx);  // 0056F603 mov [eax], ecx
    CallAt(c, 0x0045A620, 0x0056F60A);  // 0056F605 call 0x0045A620
    c.eax = R32(0x921E54u);  // 0056F60A mov eax, [0x00921E54]
    c.esp = c.esp + 0x20u;  // 0056F60F add esp, 0x20
    if (c.eax != 0) {  // 0056F614 jz 0x0056F61B
        c.eax = c.eax + 0x4u;  // 0056F616 add eax, 0x04
        goto loc_0056F61D;  // 0056F619 jmp 0x0056F61D
    }
    c.eax = 0u;  // 0056F61B xor eax, eax
loc_0056F61D:
    c.edx = c.esp + 0x10u;  // 0056F61D lea edx, [esp+0x10]
    Push(c, c.edx);  // 0056F621 push edx
    c.edx = R32(c.eax);  // 0056F622 mov edx, [eax]
    c.ecx = c.esp + 0xC0u;  // 0056F624 lea ecx, [esp+0xC0]
    Push(c, c.ecx);  // 0056F62B push ecx
    Push(c, c.ecx);  // 0056F62C push ecx
    c.ecx = c.esp;  // 0056F62D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0056F62F mov [esp+0x18], esp
    Push(c, 0x56EC50u);  // 0056F633 push 0x56EC50
    Push(c, 0x0u);  // 0056F638 push 0x00
    Push(c, 0x0u);  // 0056F63A push 0x00
    Push(c, 0x0u);  // 0056F63C push 0x00
    Push(c, 0x0u);  // 0056F63E push 0x00
    W32(c.ecx, c.edx);  // 0056F640 mov [ecx], edx
    CallAt(c, 0x0045A620, 0x0056F647);  // 0056F642 call 0x0045A620
    c.esp = c.esp + 0x20u;  // 0056F647 add esp, 0x20
loc_0056F64A:
    c.ecx = R32(c.esp + 0xACu);  // 0056F64A mov ecx, [esp+0xAC]
    c.edi = Pop(c);  // 0056F651 pop edi
    c.esi = Pop(c);  // 0056F652 pop esi
    W32(c.fs_base, c.ecx);  // 0056F653 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0056F65A pop ebp
    c.esp = c.esp + 0xACu;  // 0056F65B add esp, 0xAC
    return Ret(c);  // 0056F661 ret
}

// BroLvl_libeator_FighterGunsSmokeTrail (00570460): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, BroLvl_libeator_EntFlag1CC429BB, ScrField_1CC429BB_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_1CC429BB_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, ScrIface_GetVec3_61C ("tag_gunLeft"), the script interface's GScr_Spawn ("script_origin"), ScrField_Default_EF6522F9, the script interface's GScr_Delete, ScrIface_GetVec3_61C ("tag_gunRight"), the script interface's GScr_Spawn ("script_origin"), ScrField_Default_EEAD8089, the script interface's GScr_Delete, ScrCall_ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_LinkTo, Scr_StartThread_ent_i_f_LIBEATOR ("smk_trail_fighter_pushed_a_lc"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_libeator_FighterGunsSmokeTrail(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00570460 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00570466 push 0xFFFFFFFF
    Push(c, 0x34C416u);  // 00570468 push 0x34C416
    Push(c, c.eax);  // 0057046D push eax
    W32(c.fs_base, c.esp);  // 0057046E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00570475 sub esp, 0x58
    Push(c, c.ebx);  // 00570478 push ebx
    Push(c, c.ebp);  // 00570479 push ebp
    Push(c, c.esi);  // 0057047A push esi
    Push(c, c.edi);  // 0057047B push edi
    c.edi = R32(c.esp + 0x78u);  // 0057047C mov edi, [esp+0x78]
    Push(c, c.edi);  // 00570480 push edi
    CallAt(c, 0x0011DB20, 0x00570486);  // 00570481 call 0x0011DB20
    c.esi = c.eax;  // 00570486 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00570488 add esp, 0x04
    if (c.esi == 0) {  // 0057048D jnz 0x00570494
        c.esi = 0x922E94u;  // 0057048F mov esi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 00570494 push 0xA6289AC2
    c.ecx = c.esi;  // 00570499 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005704A0);  // 0057049B call 0x0011DB70
    if (c.eax == 0) {  // 005704A2 jnz 0x005704B1
        Push(c, c.eax);  // 005704A4 push eax
        Push(c, 0xA6289AC2u);  // 005704A5 push 0xA6289AC2
        c.ecx = c.esi;  // 005704AA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005704B1);  // 005704AC call 0x0011EA10
    }
    Push(c, c.ecx);  // 005704B1 push ecx
    c.eax = c.esp;  // 005704B2 mov eax, esp
    c.esi = c.esp + 0x17u;  // 005704B4 lea esi, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 005704B8 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 005704BC mov [eax], edi
    CallAt(c, 0x0056BA90, 0x005704C3);  // 005704BE call 0x0056BA90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005704C3 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005704C5 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 005704CA jnz 0x005704E0
        Push(c, c.ecx);  // 005704CC push ecx
        c.eax = c.esp;  // 005704CD mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 005704CF mov [esp+0x2C], esp
        W32(c.eax, c.edi);  // 005704D3 mov [eax], edi
        CallAt(c, 0x0056BA40, 0x005704DA);  // 005704D5 call 0x0056BA40
        c.esp = c.esp + 0x4u;  // 005704DA add esp, 0x04
        W8(c.eax, uint8_t(0x0u));  // 005704DD mov byte ptr [eax], 0x00
    }
    Push(c, c.edi);  // 005704E0 push edi
    CallAt(c, 0x0011DB20, 0x005704E6);  // 005704E1 call 0x0011DB20
    c.esi = c.eax;  // 005704E6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005704E8 add esp, 0x04
    if (c.esi == 0) {  // 005704ED jnz 0x005704F4
        c.esi = 0x922E94u;  // 005704EF mov esi, 0x922E94
    }
    Push(c, 0x1CC429BBu);  // 005704F4 push 0x1CC429BB
    c.ecx = c.esi;  // 005704F9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00570500);  // 005704FB call 0x0011DB70
    if (c.eax == 0) {  // 00570502 jnz 0x0057051E
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00570504 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 00570509 mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 0057050D mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 00570511 push ecx
        Push(c, 0x1CC429BBu);  // 00570512 push 0x1CC429BB
        c.ecx = c.esi;  // 00570517 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057051E);  // 00570519 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x1u) goto loc_00570894;  // 00570521 jz 0x00570894
    Push(c, c.ecx);  // 00570527 push ecx
    c.eax = c.esp;  // 00570528 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0057052A mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 0057052E mov [eax], edi
    CallAt(c, 0x0056BA40, 0x00570535);  // 00570530 call 0x0056BA40
    W8(c.eax, uint8_t(0x1u));  // 00570535 mov byte ptr [eax], 0x01
    LoadSS(c, 0, R32(0x922EB8u));  // 00570538 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 00570540 push edi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00570541 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00570547 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0057054D movss [esp+0x3C], xmm0
    c.esi = 0u;  // 00570553 xor esi, esi
    CallAt(c, 0x0011DB20, 0x0057055A);  // 00570555 call 0x0011DB20
    c.ebx = c.eax;  // 0057055A mov ebx, eax
    c.esp = c.esp + 0x8u;  // 0057055C add esp, 0x08
    if (c.ebx == 0) {  // 00570561 jnz 0x00570568
        c.ebx = 0x922E94u;  // 00570563 mov ebx, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 00570568 push 0xC51BB6D1
    c.ecx = c.ebx;  // 0057056D mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00570574);  // 0057056F call 0x0011DB70
    if (c.eax == 0) {  // 00570576 jnz 0x0057058A
        c.eax = R32(0x922EC0u);  // 00570578 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0057057D push eax
        Push(c, 0xC51BB6D1u);  // 0057057E push 0xC51BB6D1
        c.ecx = c.ebx;  // 00570583 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0057058A);  // 00570585 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0057058A mov eax, [eax]
    if (c.eax > 0x3u) goto loc_00570764;  // 0057058F jnbe 0x00570764
    switch (R32(c.eax * 4 + 0x5708A8u)) {  // 00570595 jmp [eax*4+0x5708A8]
    case 0x57059Cu: goto loc_0057059C;
    case 0x5705D5u: goto loc_005705D5;
    case 0x57067Bu: goto loc_0057067B;
    case 0x57071Eu: goto loc_0057071E;
    default: return Jump(c, R32(c.eax * 4 + 0x5708A8u));
    }
loc_0057059C:
    Push(c, 0x83AB88u);  // 0057059C push 0x83AB88
    c.ecx = c.esp + 0x20u;  // 005705A1 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005705AA);  // 005705A5 call 0x0011EB50
    c.esi = c.eax;  // 005705AA mov esi, eax
    c.edx = c.esp + 0x38u;  // 005705AC lea edx, [esp+0x38]
    Push(c, c.edx);  // 005705B0 push edx
    c.ecx = c.esp + 0x7Cu;  // 005705B1 lea ecx, [esp+0x7C]
    W32(c.esp + 0x74u, 0x0u);  // 005705B5 mov dword ptr [esp+0x74], 0x00
    CallAt(c, 0x00119DA0, 0x005705C2);  // 005705BD call 0x00119DA0
    Push(c, 0x0u);  // 005705C2 push 0x00
    Push(c, c.eax);  // 005705C4 push eax
    Push(c, c.esi);  // 005705C5 push esi
    CallAt(c, R32(0x9222F0u), 0x005705CC);  // 005705C6 call [0x009222F0]
    c.ecx = c.esp + 0x28u;  // 005705CC lea ecx, [esp+0x28]
    goto loc_00570752;  // 005705D0 jmp 0x00570752
loc_005705D5:
    Push(c, 0x8057D4u);  // 005705D5 push 0x8057D4
    c.ecx = c.esp + 0x18u;  // 005705DA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005705E3);  // 005705DE call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 005705E3 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005705E7 push eax
    c.ecx = c.esp + 0x7Cu;  // 005705E8 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 005705EC push ecx
    c.edx = c.esp + 0x4Cu;  // 005705ED lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005705F1 push edx
    W32(c.esp + 0x7Cu, 0x1u);  // 005705F2 mov dword ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011A4A0, 0x005705FF);  // 005705FA call 0x0011A4A0
    c.ecx = R32(c.eax);  // 005705FF mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00570601 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00570605 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00570608 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0057060C mov eax, [eax+0x08]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0057060F or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00570612 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00570615 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.eax);  // 00570619 mov [esp+0x34], eax
    W32(c.esp + 0x70u, c.ebx);  // 0057061D mov [esp+0x70], ebx
    CallAt(c, 0x0011D640, 0x00570626);  // 00570621 call 0x0011D640
    Push(c, 0x83AB88u);  // 00570626 push 0x83AB88
    c.ecx = c.esp + 0x24u;  // 0057062B lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00570634);  // 0057062F call 0x0011EB50
    Push(c, 0x0u);  // 00570634 push 0x00
    c.ecx = c.esp + 0x30u;  // 00570636 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0057063A push ecx
    Push(c, c.eax);  // 0057063B push eax
    W32(c.esp + 0x7Cu, 0x2u);  // 0057063C mov dword ptr [esp+0x7C], 0x02
    CallAt(c, R32(0x9222F0u), 0x0057064A);  // 00570644 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0057064A add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 0057064D lea ecx, [esp+0x20]
    c.esi = c.eax;  // 00570651 mov esi, eax
    W32(c.esp + 0x70u, c.ebx);  // 00570653 mov [esp+0x70], ebx
    CallAt(c, 0x0011D640, 0x0057065C);  // 00570657 call 0x0011D640
    Push(c, c.ecx);  // 0057065C push ecx
    c.eax = c.esp;  // 0057065D mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 0057065F mov [esp+0x7C], esp
    W32(c.eax, c.edi);  // 00570663 mov [eax], edi
    CallAt(c, 0x0012E160, 0x0057066A);  // 00570665 call 0x0012E160
    c.eax = R32(c.eax);  // 0057066A mov eax, [eax]
    Push(c, c.eax);  // 0057066C push eax
    CallAt(c, R32(0x922540u), 0x00570673);  // 0057066D call [0x00922540]
    c.esp = c.esp + 0x8u;  // 00570673 add esp, 0x08
    goto loc_00570764;  // 00570676 jmp 0x00570764
loc_0057067B:
    Push(c, 0x8057C4u);  // 0057067B push 0x8057C4
    c.ecx = c.esp + 0x1Cu;  // 00570680 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00570689);  // 00570684 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 00570689 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0057068D push edx
    c.eax = c.esp + 0x7Cu;  // 0057068E lea eax, [esp+0x7C]
    Push(c, c.eax);  // 00570692 push eax
    c.ecx = c.esp + 0x58u;  // 00570693 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00570697 push ecx
    W32(c.esp + 0x7Cu, 0x3u);  // 00570698 mov dword ptr [esp+0x7C], 0x03
    CallAt(c, 0x0011A4A0, 0x005706A5);  // 005706A0 call 0x0011A4A0
    c.edx = R32(c.eax);  // 005706A5 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 005706A7 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 005706AB mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 005706AE mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005706B2 mov edx, [eax+0x08]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005706B5 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 005706B8 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 005706BB lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.edx);  // 005706BF mov [esp+0x34], edx
    W32(c.esp + 0x70u, c.ebx);  // 005706C3 mov [esp+0x70], ebx
    CallAt(c, 0x0011D640, 0x005706CC);  // 005706C7 call 0x0011D640
    Push(c, 0x83AB88u);  // 005706CC push 0x83AB88
    c.ecx = c.esp + 0x28u;  // 005706D1 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005706DA);  // 005706D5 call 0x0011EB50
    Push(c, 0x0u);  // 005706DA push 0x00
    c.ecx = c.esp + 0x30u;  // 005706DC lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005706E0 push ecx
    Push(c, c.eax);  // 005706E1 push eax
    W32(c.esp + 0x7Cu, 0x4u);  // 005706E2 mov dword ptr [esp+0x7C], 0x04
    CallAt(c, R32(0x9222F0u), 0x005706F0);  // 005706EA call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005706F0 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 005706F3 lea ecx, [esp+0x24]
    c.esi = c.eax;  // 005706F7 mov esi, eax
    W32(c.esp + 0x70u, c.ebx);  // 005706F9 mov [esp+0x70], ebx
    CallAt(c, 0x0011D640, 0x00570702);  // 005706FD call 0x0011D640
    Push(c, c.ecx);  // 00570702 push ecx
    c.eax = c.esp;  // 00570703 mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 00570705 mov [esp+0x7C], esp
    W32(c.eax, c.edi);  // 00570709 mov [eax], edi
    CallAt(c, 0x0012ED10, 0x00570710);  // 0057070B call 0x0012ED10
    c.eax = R32(c.eax);  // 00570710 mov eax, [eax]
    Push(c, c.eax);  // 00570712 push eax
    CallAt(c, R32(0x922540u), 0x00570719);  // 00570713 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 00570719 add esp, 0x08
    goto loc_00570764;  // 0057071C jmp 0x00570764
loc_0057071E:
    Push(c, 0x83AB88u);  // 0057071E push 0x83AB88
    c.ecx = c.esp + 0x2Cu;  // 00570723 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0057072C);  // 00570727 call 0x0011EB50
    c.esi = c.eax;  // 0057072C mov esi, eax
    c.edx = c.esp + 0x5Cu;  // 0057072E lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00570732 push edx
    c.ecx = c.esp + 0x7Cu;  // 00570733 lea ecx, [esp+0x7C]
    W32(c.esp + 0x74u, 0x5u);  // 00570737 mov dword ptr [esp+0x74], 0x05
    CallAt(c, 0x00119DA0, 0x00570744);  // 0057073F call 0x00119DA0
    Push(c, 0x0u);  // 00570744 push 0x00
    Push(c, c.eax);  // 00570746 push eax
    Push(c, c.esi);  // 00570747 push esi
    CallAt(c, R32(0x9222F0u), 0x0057074E);  // 00570748 call [0x009222F0]
    c.ecx = c.esp + 0x34u;  // 0057074E lea ecx, [esp+0x34]
loc_00570752:
    c.esp = c.esp + 0xCu;  // 00570752 add esp, 0x0C
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 00570755 mov dword ptr [esp+0x70], 0xFFFFFFFF
    c.esi = c.eax;  // 0057075D mov esi, eax
    CallAt(c, 0x0011D640, 0x00570764);  // 0057075F call 0x0011D640
loc_00570764:
    c.eax = c.esp + 0x5Cu;  // 00570764 lea eax, [esp+0x5C]
    Push(c, c.edi);  // 00570768 push edi
    Push(c, c.eax);  // 00570769 push eax
    CallAt(c, R32(0x922BA0u), 0x00570770);  // 0057076A call [0x00922BA0]
    c.edx = R32(c.eax);  // 00570770 mov edx, [eax]
    Push(c, c.ecx);  // 00570772 push ecx
    c.ecx = c.esp;  // 00570773 mov ecx, esp
    W32(c.ecx, c.edx);  // 00570775 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00570777 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0057077A mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0057077D mov [ecx+0x04], edx
    Push(c, c.esi);  // 00570780 push esi
    W32(c.ecx + 0x8u, c.eax);  // 00570781 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0057078A);  // 00570784 call [0x00922BA4]
    Push(c, c.edi);  // 0057078A push edi
    Push(c, c.esi);  // 0057078B push esi
    CallAt(c, R32(0x9224FCu), 0x00570792);  // 0057078C call [0x009224FC]
    c.esp = c.esp + 0x14u;  // 00570792 add esp, 0x14
    c.ecx = c.esp;  // 00570795 mov ecx, esp
    W32(c.esp + 0x7Cu, c.esp);  // 00570797 mov [esp+0x7C], esp
    Push(c, 0x80575Cu);  // 0057079B push 0x80575C
    CallAt(c, 0x0011EB50, 0x005707A5);  // 005707A0 call 0x0011EB50
    Push(c, c.ecx);  // 005707A5 push ecx
    c.eax = c.esp;  // 005707A6 mov eax, esp
    c.ecx = c.esp + 0x30u;  // 005707A8 lea ecx, [esp+0x30]
    W32(c.esp + 0x80u, c.esp);  // 005707AC mov [esp+0x80], esp
    Push(c, c.ecx);  // 005707B3 push ecx
    W32(c.eax, c.esi);  // 005707B4 mov [eax], esi
    CallAt(c, 0x0056F060, 0x005707BB);  // 005707B6 call 0x0056F060
    Push(c, c.edi);  // 005707BB push edi
    c.ebp = c.eax;  // 005707BC mov ebp, eax
    CallAt(c, 0x0011DB20, 0x005707C3);  // 005707BE call 0x0011DB20
    c.ebx = c.eax;  // 005707C3 mov ebx, eax
    c.esp = c.esp + 0x10u;  // 005707C5 add esp, 0x10
    if (c.ebx == 0) {  // 005707CA jnz 0x005707D1
        c.ebx = 0x922E94u;  // 005707CC mov ebx, 0x922E94
    }
    Push(c, 0x3768B8u);  // 005707D1 push 0x3768B8
    c.ecx = c.ebx;  // 005707D6 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x005707DD);  // 005707D8 call 0x0011DB70
    if (c.eax == 0) {  // 005707DF jnz 0x005707F3
        c.eax = R32(0x922EC0u);  // 005707E1 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005707E6 push eax
        Push(c, 0x3768B8u);  // 005707E7 push 0x3768B8
        c.ecx = c.ebx;  // 005707EC mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x005707F3);  // 005707EE call 0x0011EA10
    }
    c.edx = R32(c.ebp);  // 005707F3 mov edx, [ebp]
    W32(c.eax, c.edx);  // 005707F6 mov [eax], edx
    c.eax = R32(0x921E54u);  // 005707F8 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005707FF jz 0x00570806
        c.eax = c.eax + 0x4u;  // 00570801 add eax, 0x04
        goto loc_00570808;  // 00570804 jmp 0x00570808
    }
    c.eax = 0u;  // 00570806 xor eax, eax
loc_00570808:
    c.ebx = R32(c.eax);  // 00570808 mov ebx, [eax]
    Push(c, 0x14u);  // 0057080A push 0x14
    CallAt(c, R32(0x922928u), 0x00570812);  // 0057080C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00570812 add esp, 0x04
    if (c.eax != 0) {  // 00570817 jz 0x00570831
        W32(c.eax, 0x7F4A10u);  // 00570819 mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x56EF70u);  // 0057081F mov dword ptr [eax+0x04], 0x56EF70
        W32(c.eax + 0x8u, c.ebx);  // 00570826 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edi);  // 00570829 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.esi);  // 0057082C mov [eax+0x10], esi
        goto loc_00570833;  // 0057082F jmp 0x00570833
    }
    c.eax = 0u;  // 00570831 xor eax, eax
loc_00570833:
    Push(c, 0x0u);  // 00570833 push 0x00
    Push(c, c.eax);  // 00570835 push eax
    Push(c, c.ebx);  // 00570836 push ebx
    Push(c, 0x0u);  // 00570837 push 0x00
    Push(c, 0x0u);  // 00570839 push 0x00
    Push(c, 0x0u);  // 0057083B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00570843);  // 0057083D call [0x0092216C]
    c.eax = R32(0x921E54u);  // 00570843 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 00570848 add esp, 0x18
    if (c.eax != 0) {  // 0057084D jz 0x00570854
        c.eax = c.eax + 0x4u;  // 0057084F add eax, 0x04
        goto loc_00570856;  // 00570852 jmp 0x00570856
    }
    c.eax = 0u;  // 00570854 xor eax, eax
loc_00570856:
    c.ebx = R32(c.eax);  // 00570856 mov ebx, [eax]
    Push(c, 0x14u);  // 00570858 push 0x14
    CallAt(c, R32(0x922928u), 0x00570860);  // 0057085A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00570860 add esp, 0x04
    if (c.eax != 0) {  // 00570865 jz 0x0057087F
        W32(c.eax, 0x7F4A10u);  // 00570867 mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x56EC50u);  // 0057086D mov dword ptr [eax+0x04], 0x56EC50
        W32(c.eax + 0x8u, c.ebx);  // 00570874 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edi);  // 00570877 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.esi);  // 0057087A mov [eax+0x10], esi
        goto loc_00570881;  // 0057087D jmp 0x00570881
    }
    c.eax = 0u;  // 0057087F xor eax, eax
loc_00570881:
    Push(c, 0x0u);  // 00570881 push 0x00
    Push(c, c.eax);  // 00570883 push eax
    Push(c, c.ebx);  // 00570884 push ebx
    Push(c, 0x0u);  // 00570885 push 0x00
    Push(c, 0x0u);  // 00570887 push 0x00
    Push(c, 0x0u);  // 00570889 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00570891);  // 0057088B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00570891 add esp, 0x18
loc_00570894:
    c.ecx = R32(c.esp + 0x68u);  // 00570894 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 00570898 pop edi
    c.esi = Pop(c);  // 00570899 pop esi
    c.ebp = Pop(c);  // 0057089A pop ebp
    W32(c.fs_base, c.ecx);  // 0057089B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005708A2 pop ebx
    c.esp = c.esp + 0x64u;  // 005708A3 add esp, 0x64
    return Ret(c);  // 005708A6 ret
}

// BroLvl_liberator_CreateMe109WingTurrets (00570940): calls ScrField_IsSet_EF6522F9, ScrField_IsSet_EEAD8089, ScrField_06FA29A7_LIBEATOR ("tag_gunLeft"), ScrIface_GetVec3_61C, ScrField_06FA29A7_LIBEATOR, ScrCall_ScrEnt_GetOrigin, ScrCall_SendGameMessageBoldCStr_LIBEATOR (2 times), the script interface's ScrEnt_GetAngles, the script interface's Scr_SpawnItem ("me109_wing_turret", "misc_turret"), the script interface's GScr_Turret_SetMode, the script interface's GScr_SetModel, ScrField_06FA29A7_LIBEATOR ("tag_gunLeft"), the script interface's Ent_AttachToTagChecked, ScrCall_ScrEnt_GetTargetname, the script interface's ScrEnt_SetTargetname ("_leftturret"), ScrField_Default_EF6522F9, ScrField_071A29A7_LIBEATOR ("tag_gunRight"), ScrIface_GetVec3_61C, ScrField_071A29A7_LIBEATOR, ScrCall_ScrEnt_GetOrigin, ScrCall_SendGameMessageBoldCStr_LIBEATOR (2 times), ScrField_071A29A7_LIBEATOR, the script interface's ScrEnt_GetAngles, the script interface's Scr_SpawnItem ("me109_wing_turret_nosound", "misc_turret"), the script interface's GScr_Turret_SetMode, the script interface's GScr_SetModel, the script interface's GScr_LinkTo, ScrCall_ScrEnt_GetTargetname, the script interface's ScrEnt_SetTargetname ("_rightturret"), ScrField_Default_EEAD8089; in an SEH frame, its script strings released
void BroLvl_liberator_CreateMe109WingTurrets(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00570940 push 0xFFFFFFFF
    Push(c, 0x34C478u);  // 00570942 push 0x34C478
    c.eax = R32(c.fs_base);  // 00570947 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0057094D push eax
    W32(c.fs_base, c.esp);  // 0057094E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00570955 sub esp, 0x3C
    LoadSS(c, 0, R32(0x922EB8u));  // 00570958 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 00570960 push ebx
    Push(c, c.ebp);  // 00570961 push ebp
    Push(c, c.esi);  // 00570962 push esi
    c.esi = R32(c.esp + 0x58u);  // 00570963 mov esi, [esp+0x58]
    Push(c, c.edi);  // 00570967 push edi
    Push(c, c.ecx);  // 00570968 push ecx
    c.eax = c.esp;  // 00570969 mov eax, esp
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0057096B movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00570971 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00570977 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0057097D movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00570983 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00570989 movss [esp+0x40], xmm0
    W32(c.eax, c.esi);  // 0057098F mov [eax], esi
    c.eax = c.esp + 0x17u;  // 00570991 lea eax, [esp+0x17]
    W32(c.esp + 0x1Cu, c.esp);  // 00570995 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00570999 push eax
    CallAt(c, 0x0012E1B0, 0x0057099F);  // 0057099A call 0x0012E1B0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0057099F mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 005709A1 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00570E29;  // 005709A6 jnz 0x00570E29
    Push(c, c.ecx);  // 005709AC push ecx
    c.eax = c.esp;  // 005709AD mov eax, esp
    c.ecx = c.esp + 0x17u;  // 005709AF lea ecx, [esp+0x17]
    W32(c.esp + 0x1Cu, c.esp);  // 005709B3 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005709B7 push ecx
    W32(c.eax, c.esi);  // 005709B8 mov [eax], esi
    CallAt(c, 0x0012ED60, 0x005709BF);  // 005709BA call 0x0012ED60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005709BF mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 005709C1 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_00570E29;  // 005709C6 jnz 0x00570E29
    Push(c, 0x8057D4u);  // 005709CC push 0x8057D4
    c.ecx = c.esp + 0x18u;  // 005709D1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005709DA);  // 005709D5 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 005709DA lea edx, [esp+0x14]
    Push(c, c.edx);  // 005709DE push edx
    Push(c, c.ecx);  // 005709DF push ecx
    c.eax = c.esp;  // 005709E0 mov eax, esp
    W32(c.esp + 0x5Cu, 0x0u);  // 005709E2 mov dword ptr [esp+0x5C], 0x00
    W32(c.esp + 0x20u, c.esp);  // 005709EA mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005709EE mov [eax], esi
    CallAt(c, 0x0056B580, 0x005709F5);  // 005709F0 call 0x0056B580
    c.esp = c.esp + 0x4u;  // 005709F5 add esp, 0x04
    Push(c, c.eax);  // 005709F8 push eax
    c.eax = c.esp + 0x48u;  // 005709F9 lea eax, [esp+0x48]
    Push(c, c.eax);  // 005709FD push eax
    CallAt(c, 0x0011A4A0, 0x00570A03);  // 005709FE call 0x0011A4A0
    c.ecx = R32(c.eax);  // 00570A03 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00570A05 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00570A09 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 00570A0C mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00570A10 mov eax, [eax+0x08]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00570A13 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00570A16 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00570A19 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.eax);  // 00570A1D mov [esp+0x30], eax
    W32(c.esp + 0x54u, c.ebp);  // 00570A21 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00570A2A);  // 00570A25 call 0x0011D640
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00570A2A movss xmm1, dword ptr [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 00570A30 movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00570A3B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00570AA7;  // 00570A3F jp 0x00570AA7
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00570A41 movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00570A4A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00570AA7;  // 00570A4E jp 0x00570AA7
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00570A50 movss xmm1, dword ptr [esp+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00570A59 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00570AA7;  // 00570A5D jp 0x00570AA7
    c.ecx = c.esp + 0x40u;  // 00570A5F lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00570A63 push ecx
    Push(c, c.ecx);  // 00570A64 push ecx
    c.eax = c.esp;  // 00570A65 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00570A67 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00570A6B mov [eax], esi
    CallAt(c, 0x0056B580, 0x00570A72);  // 00570A6D call 0x0056B580
    c.esp = c.esp + 0x4u;  // 00570A72 add esp, 0x04
    c.ecx = c.eax;  // 00570A75 mov ecx, eax
    CallAt(c, 0x00119DA0, 0x00570A7C);  // 00570A77 call 0x00119DA0
    c.edx = R32(c.eax);  // 00570A7C mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00570A7E mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00570A82 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00570A85 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00570A89 mov edx, [eax+0x08]
    Push(c, 0x805864u);  // 00570A8C push 0x805864
    W32(c.esp + 0x34u, c.edx);  // 00570A91 mov [esp+0x34], edx
    CallAt(c, 0x005B45B0, 0x00570A9A);  // 00570A95 call 0x005B45B0
    Push(c, 0x80584Cu);  // 00570A9A push 0x80584C
    CallAt(c, 0x005B45B0, 0x00570AA4);  // 00570A9F call 0x005B45B0
    c.esp = c.esp + 0x8u;  // 00570AA4 add esp, 0x08
loc_00570AA7:
    c.eax = R32(0x921E54u);  // 00570AA7 mov eax, [0x00921E54]
    W32(c.eax + 0xB8Cu, R32(c.eax + 0xB8Cu) + 1u);  // 00570AAC inc [eax+0xB8C]
    c.eax = c.esp + 0x40u;  // 00570AB2 lea eax, [esp+0x40]
    Push(c, c.esi);  // 00570AB6 push esi
    Push(c, c.eax);  // 00570AB7 push eax
    CallAt(c, R32(0x922BA0u), 0x00570ABE);  // 00570AB8 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00570ABE mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00570AC0 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00570AC4 mov edx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 00570AC7 add esp, 0x08
    W32(c.esp + 0x38u, c.edx);  // 00570ACA mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00570ACE mov eax, [eax+0x08]
    Push(c, 0x805838u);  // 00570AD1 push 0x805838
    c.ecx = c.esp + 0x18u;  // 00570AD6 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.eax);  // 00570ADA mov [esp+0x40], eax
    CallAt(c, 0x0011EB50, 0x00570AE3);  // 00570ADE call 0x0011EB50
    c.ebx = 0x1u;  // 00570AE3 mov ebx, 0x01
    Push(c, 0x839E8Cu);  // 00570AE8 push 0x839E8C
    c.ecx = c.esp + 0x1Cu;  // 00570AED lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.ebx);  // 00570AF1 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x00570AFA);  // 00570AF5 call 0x0011EB50
    Push(c, 0x0u);  // 00570AFA push 0x00
    c.ecx = c.esp + 0x38u;  // 00570AFC lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00570B00 push ecx
    c.edx = c.esp + 0x1Cu;  // 00570B01 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00570B05 push edx
    c.ecx = c.esp + 0x34u;  // 00570B06 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00570B0A push ecx
    Push(c, c.eax);  // 00570B0B push eax
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00570B0C mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x922304u), 0x00570B17);  // 00570B11 call [0x00922304]
    c.esp = c.esp + 0x14u;  // 00570B17 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00570B1A lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00570B1E mov edi, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00570B20 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00570B29);  // 00570B24 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00570B29 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 00570B2D mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00570B36);  // 00570B31 call 0x0011D640
    Push(c, 0x78DA62F2u);  // 00570B36 push 0x78DA62F2
    Push(c, c.edi);  // 00570B3B push edi
    CallAt(c, R32(0x922584u), 0x00570B42);  // 00570B3C call [0x00922584]
    c.eax = R32(0x921E54u);  // 00570B42 mov eax, [0x00921E54]
    c.eax = c.eax + 0x88Cu;  // 00570B47 add eax, 0x88C
    Push(c, 0x0u);  // 00570B4C push 0x00
    Push(c, c.eax);  // 00570B4E push eax
    Push(c, c.edi);  // 00570B4F push edi
    CallAt(c, R32(0x922548u), 0x00570B56);  // 00570B50 call [0x00922548]
    c.esp = c.esp + 0x14u;  // 00570B56 add esp, 0x14
    Push(c, 0x8057D4u);  // 00570B59 push 0x8057D4
    c.ecx = c.esp + 0x18u;  // 00570B5E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00570B67);  // 00570B62 call 0x0011EB50
    Push(c, c.ecx);  // 00570B67 push ecx
    c.eax = c.esp;  // 00570B68 mov eax, esp
    W32(c.esp + 0x58u, 0x3u);  // 00570B6A mov dword ptr [esp+0x58], 0x03
    W32(c.esp + 0x1Cu, c.esp);  // 00570B72 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00570B76 mov [eax], esi
    CallAt(c, 0x0056B580, 0x00570B7D);  // 00570B78 call 0x0056B580
    c.eax = R32(c.eax);  // 00570B7D mov eax, [eax]
    c.edx = c.esp + 0x18u;  // 00570B7F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00570B83 push edx
    Push(c, c.eax);  // 00570B84 push eax
    Push(c, c.edi);  // 00570B85 push edi
    CallAt(c, R32(0x9224F8u), 0x00570B8C);  // 00570B86 call [0x009224F8]
    c.esp = c.esp + 0x10u;  // 00570B8C add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00570B8F lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 00570B93 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00570B9C);  // 00570B97 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 00570B9C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00570BA0 push eax
    c.ecx = c.esp + 0x60u;  // 00570BA1 lea ecx, [esp+0x60]
    CallAt(c, 0x00119EF0, 0x00570BAA);  // 00570BA5 call 0x00119EF0
    c.ebx = 0x4u;  // 00570BAA mov ebx, 0x04
    W32(c.esp + 0x54u, c.ebx);  // 00570BAF mov [esp+0x54], ebx
    Push(c, 0x80582Cu);  // 00570BB3 push 0x80582C
    Push(c, c.eax);  // 00570BB8 push eax
    c.ecx = c.esp + 0x20u;  // 00570BB9 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00570BBD push ecx
    CallAt(c, 0x0011EEC0, 0x00570BC3);  // 00570BBE call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 00570BC3 add esp, 0x08
    c.ecx = c.esp;  // 00570BC6 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00570BC8 mov [esp+0x28], esp
    Push(c, c.eax);  // 00570BCC push eax
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 00570BCD mov byte ptr [esp+0x5C], 0x05
    CallAt(c, 0x0011D5E0, 0x00570BD7);  // 00570BD2 call 0x0011D5E0
    Push(c, c.edi);  // 00570BD7 push edi
    CallAt(c, R32(0x922B54u), 0x00570BDE);  // 00570BD8 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00570BDE add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00570BE1 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00570BE5 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00570BEE);  // 00570BE9 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00570BEE lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 00570BF2 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00570BFB);  // 00570BF6 call 0x0011D640
    Push(c, c.ecx);  // 00570BFB push ecx
    c.eax = c.esp;  // 00570BFC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00570BFE mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00570C02 mov [eax], esi
    CallAt(c, 0x0012E160, 0x00570C09);  // 00570C04 call 0x0012E160
    c.esp = c.esp + 0x4u;  // 00570C09 add esp, 0x04
    Push(c, 0x8057C4u);  // 00570C0C push 0x8057C4
    c.ecx = c.esp + 0x18u;  // 00570C11 lea ecx, [esp+0x18]
    W32(c.eax, c.edi);  // 00570C15 mov [eax], edi
    CallAt(c, 0x0011EB50, 0x00570C1C);  // 00570C17 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00570C1C lea edx, [esp+0x14]
    Push(c, c.edx);  // 00570C20 push edx
    Push(c, c.ecx);  // 00570C21 push ecx
    c.eax = c.esp;  // 00570C22 mov eax, esp
    W32(c.esp + 0x5Cu, 0x6u);  // 00570C24 mov dword ptr [esp+0x5C], 0x06
    W32(c.esp + 0x2Cu, c.esp);  // 00570C2C mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00570C30 mov [eax], esi
    CallAt(c, 0x0056AA20, 0x00570C37);  // 00570C32 call 0x0056AA20
    c.esp = c.esp + 0x4u;  // 00570C37 add esp, 0x04
    Push(c, c.eax);  // 00570C3A push eax
    c.eax = c.esp + 0x48u;  // 00570C3B lea eax, [esp+0x48]
    Push(c, c.eax);  // 00570C3F push eax
    CallAt(c, 0x0011A4A0, 0x00570C45);  // 00570C40 call 0x0011A4A0
    c.ecx = R32(c.eax);  // 00570C45 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00570C47 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00570C4B mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 00570C4E mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00570C52 mov eax, [eax+0x08]
    c.esp = c.esp + 0xCu;  // 00570C55 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00570C58 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.eax);  // 00570C5C mov [esp+0x30], eax
    W32(c.esp + 0x54u, c.ebp);  // 00570C60 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00570C69);  // 00570C64 call 0x0011D640
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00570C69 movss xmm1, dword ptr [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 00570C6F movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00570C7A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00570CE6;  // 00570C7E jp 0x00570CE6
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00570C80 movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00570C89 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00570CE6;  // 00570C8D jp 0x00570CE6
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00570C8F movss xmm1, dword ptr [esp+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00570C98 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00570CE6;  // 00570C9C jp 0x00570CE6
    c.ecx = c.esp + 0x40u;  // 00570C9E lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00570CA2 push ecx
    Push(c, c.ecx);  // 00570CA3 push ecx
    c.eax = c.esp;  // 00570CA4 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00570CA6 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00570CAA mov [eax], esi
    CallAt(c, 0x0056AA20, 0x00570CB1);  // 00570CAC call 0x0056AA20
    c.esp = c.esp + 0x4u;  // 00570CB1 add esp, 0x04
    c.ecx = c.eax;  // 00570CB4 mov ecx, eax
    CallAt(c, 0x00119DA0, 0x00570CBB);  // 00570CB6 call 0x00119DA0
    c.edx = R32(c.eax);  // 00570CBB mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00570CBD mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00570CC1 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00570CC4 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00570CC8 mov edx, [eax+0x08]
    Push(c, 0x80580Cu);  // 00570CCB push 0x80580C
    W32(c.esp + 0x34u, c.edx);  // 00570CD0 mov [esp+0x34], edx
    CallAt(c, 0x005B45B0, 0x00570CD9);  // 00570CD4 call 0x005B45B0
    Push(c, 0x80584Cu);  // 00570CD9 push 0x80584C
    CallAt(c, 0x005B45B0, 0x00570CE3);  // 00570CDE call 0x005B45B0
    c.esp = c.esp + 0x8u;  // 00570CE3 add esp, 0x08
loc_00570CE6:
    c.eax = R32(0x921E54u);  // 00570CE6 mov eax, [0x00921E54]
    c.edi = R32(c.eax + 0xB8Cu);  // 00570CEB mov edi, [eax+0xB8C]
    Push(c, c.ecx);  // 00570CF1 push ecx
    c.edi = c.edi + 1u;  // 00570CF2 inc edi
    W32(c.eax + 0xB8Cu, c.edi);  // 00570CF3 mov [eax+0xB8C], edi
    c.eax = c.esp;  // 00570CF9 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00570CFB mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00570CFF mov [eax], esi
    CallAt(c, 0x0056AA20, 0x00570D06);  // 00570D01 call 0x0056AA20
    c.eax = R32(c.eax);  // 00570D06 mov eax, [eax]
    Push(c, c.eax);  // 00570D08 push eax
    c.ecx = c.esp + 0x48u;  // 00570D09 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00570D0D push ecx
    CallAt(c, R32(0x922BA0u), 0x00570D14);  // 00570D0E call [0x00922BA0]
    c.edx = R32(c.eax);  // 00570D14 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 00570D16 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 00570D1A mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00570D1D mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 00570D21 mov edx, [eax+0x08]
    c.esp = c.esp + 0xCu;  // 00570D24 add esp, 0x0C
    Push(c, 0x8057F0u);  // 00570D27 push 0x8057F0
    c.ecx = c.esp + 0x18u;  // 00570D2C lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.edx);  // 00570D30 mov [esp+0x40], edx
    CallAt(c, 0x0011EB50, 0x00570D39);  // 00570D34 call 0x0011EB50
    c.ebx = 0x7u;  // 00570D39 mov ebx, 0x07
    Push(c, 0x839E8Cu);  // 00570D3E push 0x839E8C
    c.ecx = c.esp + 0x1Cu;  // 00570D43 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.ebx);  // 00570D47 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x00570D50);  // 00570D4B call 0x0011EB50
    Push(c, 0x0u);  // 00570D50 push 0x00
    c.ecx = c.esp + 0x38u;  // 00570D52 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00570D56 push ecx
    c.edx = c.esp + 0x1Cu;  // 00570D57 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00570D5B push edx
    c.ecx = c.esp + 0x34u;  // 00570D5C lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00570D60 push ecx
    Push(c, c.eax);  // 00570D61 push eax
    W8(c.esp + 0x68u, uint8_t(0x8u));  // 00570D62 mov byte ptr [esp+0x68], 0x08
    CallAt(c, R32(0x922304u), 0x00570D6D);  // 00570D67 call [0x00922304]
    c.esp = c.esp + 0x14u;  // 00570D6D add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00570D70 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00570D74 mov edi, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00570D76 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00570D7F);  // 00570D7A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00570D7F lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 00570D83 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00570D8C);  // 00570D87 call 0x0011D640
    Push(c, 0x78DA62F2u);  // 00570D8C push 0x78DA62F2
    Push(c, c.edi);  // 00570D91 push edi
    CallAt(c, R32(0x922584u), 0x00570D98);  // 00570D92 call [0x00922584]
    c.eax = R32(0x921E54u);  // 00570D98 mov eax, [0x00921E54]
    c.eax = c.eax + 0x88Cu;  // 00570D9D add eax, 0x88C
    Push(c, 0x0u);  // 00570DA2 push 0x00
    Push(c, c.eax);  // 00570DA4 push eax
    Push(c, c.edi);  // 00570DA5 push edi
    CallAt(c, R32(0x922548u), 0x00570DAC);  // 00570DA6 call [0x00922548]
    Push(c, c.esi);  // 00570DAC push esi
    Push(c, c.edi);  // 00570DAD push edi
    CallAt(c, R32(0x9224FCu), 0x00570DB4);  // 00570DAE call [0x009224FC]
    c.esp = c.esp + 0x1Cu;  // 00570DB4 add esp, 0x1C
    c.edx = c.esp + 0x20u;  // 00570DB7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00570DBB push edx
    c.ecx = c.esp + 0x60u;  // 00570DBC lea ecx, [esp+0x60]
    CallAt(c, 0x00119EF0, 0x00570DC5);  // 00570DC0 call 0x00119EF0
    Push(c, 0x8057E0u);  // 00570DC5 push 0x8057E0
    Push(c, c.eax);  // 00570DCA push eax
    c.eax = c.esp + 0x24u;  // 00570DCB lea eax, [esp+0x24]
    c.ebx = 0x9u;  // 00570DCF mov ebx, 0x09
    Push(c, c.eax);  // 00570DD4 push eax
    W32(c.esp + 0x60u, c.ebx);  // 00570DD5 mov [esp+0x60], ebx
    CallAt(c, 0x0011EEC0, 0x00570DDE);  // 00570DD9 call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 00570DDE add esp, 0x08
    c.ecx = c.esp;  // 00570DE1 mov ecx, esp
    W32(c.esp + 0x60u, c.esp);  // 00570DE3 mov [esp+0x60], esp
    Push(c, c.eax);  // 00570DE7 push eax
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 00570DE8 mov byte ptr [esp+0x5C], 0x0A
    CallAt(c, 0x0011D5E0, 0x00570DF2);  // 00570DED call 0x0011D5E0
    Push(c, c.edi);  // 00570DF2 push edi
    CallAt(c, R32(0x922B54u), 0x00570DF9);  // 00570DF3 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00570DF9 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00570DFC lea ecx, [esp+0x1C]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00570E00 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00570E09);  // 00570E04 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00570E09 lea ecx, [esp+0x20]
    W32(c.esp + 0x54u, c.ebp);  // 00570E0D mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x00570E16);  // 00570E11 call 0x0011D640
    Push(c, c.ecx);  // 00570E16 push ecx
    c.eax = c.esp;  // 00570E17 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 00570E19 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 00570E1D mov [eax], esi
    CallAt(c, 0x0012ED10, 0x00570E24);  // 00570E1F call 0x0012ED10
    c.esp = c.esp + 0x4u;  // 00570E24 add esp, 0x04
    W32(c.eax, c.edi);  // 00570E27 mov [eax], edi
loc_00570E29:
    c.ecx = R32(c.esp + 0x4Cu);  // 00570E29 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 00570E2D pop edi
    c.esi = Pop(c);  // 00570E2E pop esi
    c.ebp = Pop(c);  // 00570E2F pop ebp
    W32(c.fs_base, c.ecx);  // 00570E30 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00570E37 pop ebx
    c.esp = c.esp + 0x48u;  // 00570E38 add esp, 0x48
    return Ret(c);  // 00570E3B ret
}

// BroLvl_libeator_SetKeyTableEntries (005711A0): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetTargetname, BroLvl_liberator_SetKeyFieldsFromDefaults, ScrField_003768B8_IsDefined_LIBEATOR, ScrField_003768B8_LIBEATOR, the script interface's GScr_FreeSound, ScrField_003768B8_IsDefined_LIBEATOR, ScrField_003768B8_LIBEATOR, the script interface's GScr_FreeSound, ScrField_003768B8_IsDefined_LIBEATOR, ScrField_003768B8_LIBEATOR, the script interface's GScr_FreeSound, ScrField_003768B8_IsDefined_LIBEATOR, ScrField_003768B8_LIBEATOR, the script interface's GScr_FreeSound, ScrField_06ED1731_IsDefined_LIBEATOR, ScrField_06ED1731_LIBEATOR, the script interface's GScr_FreeSound, ScrField_06ED1732_IsDefined_LIBEATOR, ScrField_06ED1732_LIBEATOR, the script interface's GScr_FreeSound, ScrField_06ED1733_IsDefined_LIBEATOR, ScrField_06ED1733_LIBEATOR, the script interface's GScr_FreeSound, ScrField_003768B8_IsDefined_LIBEATOR, ScrField_003768B8_LIBEATOR, the script interface's GScr_FreeSound, ScrField_06ED1731_IsDefined_LIBEATOR, ScrField_06ED1731_LIBEATOR, the script interface's GScr_FreeSound, ScrField_06ED1732_IsDefined_LIBEATOR, ScrField_06ED1732_LIBEATOR, the script interface's GScr_FreeSound, ScrField_06ED1733_IsDefined_LIBEATOR, ScrField_06ED1733_LIBEATOR, the script interface's GScr_FreeSound, ScrField_003768B8_IsDefined_LIBEATOR, ScrField_003768B8_LIBEATOR, the script interface's GScr_FreeSound, the script interface's GScr_Delete (5 times); in an SEH frame, its script strings released
void BroLvl_libeator_SetKeyTableEntries(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005711A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005711A6 push 0xFFFFFFFF
    Push(c, 0x34C4A4u);  // 005711A8 push 0x34C4A4
    Push(c, c.eax);  // 005711AD push eax
    W32(c.fs_base, c.esp);  // 005711AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005711B5 sub esp, 0x18
    Push(c, c.ebx);  // 005711B8 push ebx
    Push(c, c.ebp);  // 005711B9 push ebp
    c.ebp = R32(c.esp + 0x34u);  // 005711BA mov ebp, [esp+0x34]
    Push(c, c.esi);  // 005711BE push esi
    Push(c, c.edi);  // 005711BF push edi
    Push(c, c.ebp);  // 005711C0 push ebp
    CallAt(c, R32(0x922214u), 0x005711C7);  // 005711C1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005711C7 add esp, 0x04
    if (c.eax == 0) goto loc_005715D9;  // 005711CC jz 0x005715D9
    Push(c, c.ebp);  // 005711D2 push ebp
    CallAt(c, 0x0011DB20, 0x005711D8);  // 005711D3 call 0x0011DB20
    c.esi = c.eax;  // 005711D8 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005711DA add esp, 0x04
    if (c.esi == 0) {  // 005711DF jnz 0x005711E6
        c.esi = 0x922E94u;  // 005711E1 mov esi, 0x922E94
    }
    Push(c, 0x36B205u);  // 005711E6 push 0x36B205
    c.ecx = c.esi;  // 005711EB mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005711F2);  // 005711ED call 0x0011DB70
    if (c.eax == 0) {  // 005711F4 jnz 0x00571203
        Push(c, c.eax);  // 005711F6 push eax
        Push(c, 0x36B205u);  // 005711F7 push 0x36B205
        c.ecx = c.esi;  // 005711FC mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00571203);  // 005711FE call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00571203 mov eax, [eax]
    Push(c, c.ebp);  // 00571205 push ebp
    W32(c.esp + 0x1Cu, c.eax);  // 00571206 mov [esp+0x1C], eax
    CallAt(c, 0x0011DB20, 0x0057120F);  // 0057120A call 0x0011DB20
    c.esi = c.eax;  // 0057120F mov esi, eax
    c.esp = c.esp + 0x4u;  // 00571211 add esp, 0x04
    if (c.esi == 0) {  // 00571216 jnz 0x0057121D
        c.esi = 0x922E94u;  // 00571218 mov esi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 0057121D push 0x6FA29A7
    c.ecx = c.esi;  // 00571222 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00571229);  // 00571224 call 0x0011DB70
    if (c.eax == 0) {  // 0057122B jnz 0x0057123A
        Push(c, c.eax);  // 0057122D push eax
        Push(c, 0x6FA29A7u);  // 0057122E push 0x6FA29A7
        c.ecx = c.esi;  // 00571233 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057123A);  // 00571235 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0057123A mov ecx, [eax]
    Push(c, c.ebp);  // 0057123C push ebp
    W32(c.esp + 0x28u, c.ecx);  // 0057123D mov [esp+0x28], ecx
    CallAt(c, 0x0011DB20, 0x00571246);  // 00571241 call 0x0011DB20
    c.esi = c.eax;  // 00571246 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00571248 add esp, 0x04
    if (c.esi == 0) {  // 0057124D jnz 0x00571254
        c.esi = 0x922E94u;  // 0057124F mov esi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 00571254 push 0x71A29A7
    c.ecx = c.esi;  // 00571259 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00571260);  // 0057125B call 0x0011DB70
    if (c.eax == 0) {  // 00571262 jnz 0x00571271
        Push(c, c.eax);  // 00571264 push eax
        Push(c, 0x71A29A7u);  // 00571265 push 0x71A29A7
        c.ecx = c.esi;  // 0057126A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00571271);  // 0057126C call 0x0011EA10
    }
    c.edi = R32(c.eax);  // 00571271 mov edi, [eax]
    Push(c, c.ebp);  // 00571273 push ebp
    CallAt(c, 0x0011DB20, 0x00571279);  // 00571274 call 0x0011DB20
    c.esi = c.eax;  // 00571279 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0057127B add esp, 0x04
    if (c.esi == 0) {  // 00571280 jnz 0x00571287
        c.esi = 0x922E94u;  // 00571282 mov esi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 00571287 push 0x3B894C
    c.ecx = c.esi;  // 0057128C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00571293);  // 0057128E call 0x0011DB70
    if (c.eax == 0) {  // 00571295 jnz 0x005712A4
        Push(c, c.eax);  // 00571297 push eax
        Push(c, 0x3B894Cu);  // 00571298 push 0x3B894C
        c.ecx = c.esi;  // 0057129D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005712A4);  // 0057129F call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 005712A4 mov edx, [eax]
    c.eax = c.esp + 0x20u;  // 005712A6 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005712AA push eax
    c.ecx = c.esp + 0x20u;  // 005712AB lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.edx);  // 005712AF mov [esp+0x18], edx
    W32(c.esp + 0x20u, c.ebp);  // 005712B3 mov [esp+0x20], ebp
    CallAt(c, 0x00119EF0, 0x005712BC);  // 005712B7 call 0x00119EF0
    Push(c, 0x805884u);  // 005712BC push 0x805884
    Push(c, c.eax);  // 005712C1 push eax
    W32(c.esp + 0x38u, 0x0u);  // 005712C2 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D7C0, 0x005712CF);  // 005712CA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005712CF add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 005712D2 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005712D6 mov bl, al
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 005712D8 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005712E5);  // 005712E0 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) {  // 005712E7 jnz 0x005712F4
        c.eax = R32(0x921E54u);  // 005712E9 mov eax, [0x00921E54]
        W32(c.eax + 0xAB0u, R32(c.eax + 0xAB0u) - 1u);  // 005712EE dec [eax+0xAB0]
    }
    c.eax = R32(0x921E54u);  // 005712F4 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005712FB jz 0x00571302
        c.ecx = c.eax + 0x4u;  // 005712FD lea ecx, [eax+0x04]
        goto loc_00571304;  // 00571300 jmp 0x00571304
    }
    c.ecx = 0u;  // 00571302 xor ecx, ecx
loc_00571304:
    Push(c, c.ecx);  // 00571304 push ecx
    c.eax = c.esp;  // 00571305 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00571307 mov [esp+0x24], esp
    Push(c, c.ecx);  // 0057130B push ecx
    W32(c.eax, c.ebp);  // 0057130C mov [eax], ebp
    c.ecx = R32(c.ecx);  // 0057130E mov ecx, [ecx]
    c.eax = c.esp;  // 00571310 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00571312 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00571316 mov [eax], ecx
    CallAt(c, 0x00570E40, 0x0057131D);  // 00571318 call 0x00570E40
    c.esp = c.esp + 0x4u;  // 0057131D add esp, 0x04
    c.eax = c.esp;  // 00571320 mov eax, esp
    c.esi = c.esp + 0x16u;  // 00571322 lea esi, [esp+0x16]
    W32(c.esp + 0x24u, c.esp);  // 00571326 mov [esp+0x24], esp
    W32(c.eax, c.ebp);  // 0057132A mov [eax], ebp
    CallAt(c, 0x0056AE40, 0x00571331);  // 0057132C call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00571331 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00571333 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00571338 jz 0x00571354
        Push(c, c.ecx);  // 0057133A push ecx
        c.eax = c.esp;  // 0057133B mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0057133D mov [esp+0x24], esp
        W32(c.eax, c.ebp);  // 00571341 mov [eax], ebp
        CallAt(c, 0x0056AE00, 0x00571348);  // 00571343 call 0x0056AE00
        c.edx = R32(c.eax);  // 00571348 mov edx, [eax]
        Push(c, c.edx);  // 0057134A push edx
        CallAt(c, R32(0x9221F4u), 0x00571351);  // 0057134B call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 00571351 add esp, 0x08
    }
    Push(c, c.ecx);  // 00571354 push ecx
    c.eax = c.esp;  // 00571355 mov eax, esp
    c.esi = c.esp + 0x16u;  // 00571357 lea esi, [esp+0x16]
    W32(c.esp + 0x24u, c.esp);  // 0057135B mov [esp+0x24], esp
    W32(c.eax, c.ebp);  // 0057135F mov [eax], ebp
    CallAt(c, 0x0056AE40, 0x00571366);  // 00571361 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00571366 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00571368 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0057136D jz 0x00571389
        Push(c, c.ecx);  // 0057136F push ecx
        c.eax = c.esp;  // 00571370 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00571372 mov [esp+0x24], esp
        W32(c.eax, c.ebp);  // 00571376 mov [eax], ebp
        CallAt(c, 0x0056AE00, 0x0057137D);  // 00571378 call 0x0056AE00
        c.eax = R32(c.eax);  // 0057137D mov eax, [eax]
        Push(c, c.eax);  // 0057137F push eax
        CallAt(c, R32(0x9221F4u), 0x00571386);  // 00571380 call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 00571386 add esp, 0x08
    }
    c.ebx = R32(c.esp + 0x18u);  // 00571389 mov ebx, [esp+0x18]
    Push(c, c.ecx);  // 0057138D push ecx
    c.eax = c.esp;  // 0057138E mov eax, esp
    c.esi = c.esp + 0x16u;  // 00571390 lea esi, [esp+0x16]
    W32(c.esp + 0x24u, c.esp);  // 00571394 mov [esp+0x24], esp
    W32(c.eax, c.ebx);  // 00571398 mov [eax], ebx
    CallAt(c, 0x0056AE40, 0x0057139F);  // 0057139A call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057139F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005713A1 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 005713A6 jz 0x005713C2
        Push(c, c.ecx);  // 005713A8 push ecx
        c.eax = c.esp;  // 005713A9 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 005713AB mov [esp+0x24], esp
        W32(c.eax, c.ebx);  // 005713AF mov [eax], ebx
        CallAt(c, 0x0056AE00, 0x005713B6);  // 005713B1 call 0x0056AE00
        c.ecx = R32(c.eax);  // 005713B6 mov ecx, [eax]
        Push(c, c.ecx);  // 005713B8 push ecx
        CallAt(c, R32(0x9221F4u), 0x005713BF);  // 005713B9 call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 005713BF add esp, 0x08
    }
    c.ebx = R32(c.esp + 0x24u);  // 005713C2 mov ebx, [esp+0x24]
    Push(c, c.ecx);  // 005713C6 push ecx
    c.eax = c.esp;  // 005713C7 mov eax, esp
    c.esi = c.esp + 0x16u;  // 005713C9 lea esi, [esp+0x16]
    W32(c.esp + 0x24u, c.esp);  // 005713CD mov [esp+0x24], esp
    W32(c.eax, c.ebx);  // 005713D1 mov [eax], ebx
    CallAt(c, 0x0056AE40, 0x005713D8);  // 005713D3 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005713D8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005713DA add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 005713DF jz 0x005713FB
        Push(c, c.ecx);  // 005713E1 push ecx
        c.eax = c.esp;  // 005713E2 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 005713E4 mov [esp+0x28], esp
        W32(c.eax, c.ebx);  // 005713E8 mov [eax], ebx
        CallAt(c, 0x0056AE00, 0x005713EF);  // 005713EA call 0x0056AE00
        c.edx = R32(c.eax);  // 005713EF mov edx, [eax]
        Push(c, c.edx);  // 005713F1 push edx
        CallAt(c, R32(0x9221F4u), 0x005713F8);  // 005713F2 call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 005713F8 add esp, 0x08
    }
    Push(c, c.ecx);  // 005713FB push ecx
    c.eax = c.esp;  // 005713FC mov eax, esp
    c.esi = c.esp + 0x16u;  // 005713FE lea esi, [esp+0x16]
    W32(c.esp + 0x28u, c.esp);  // 00571402 mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 00571406 mov [eax], ebx
    CallAt(c, 0x0056A9C0, 0x0057140D);  // 00571408 call 0x0056A9C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057140D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0057140F add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00571414 jz 0x00571430
        Push(c, c.ecx);  // 00571416 push ecx
        c.eax = c.esp;  // 00571417 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00571419 mov [esp+0x28], esp
        W32(c.eax, c.ebx);  // 0057141D mov [eax], ebx
        CallAt(c, 0x0056A980, 0x00571424);  // 0057141F call 0x0056A980
        c.eax = R32(c.eax);  // 00571424 mov eax, [eax]
        Push(c, c.eax);  // 00571426 push eax
        CallAt(c, R32(0x9221F4u), 0x0057142D);  // 00571427 call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 0057142D add esp, 0x08
    }
    Push(c, c.ecx);  // 00571430 push ecx
    c.eax = c.esp;  // 00571431 mov eax, esp
    c.esi = c.esp + 0x16u;  // 00571433 lea esi, [esp+0x16]
    W32(c.esp + 0x28u, c.esp);  // 00571437 mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 0057143B mov [eax], ebx
    CallAt(c, 0x0056AAB0, 0x00571442);  // 0057143D call 0x0056AAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00571442 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00571444 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00571449 jz 0x00571465
        Push(c, c.ecx);  // 0057144B push ecx
        c.eax = c.esp;  // 0057144C mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0057144E mov [esp+0x28], esp
        W32(c.eax, c.ebx);  // 00571452 mov [eax], ebx
        CallAt(c, 0x0056AA70, 0x00571459);  // 00571454 call 0x0056AA70
        c.ecx = R32(c.eax);  // 00571459 mov ecx, [eax]
        Push(c, c.ecx);  // 0057145B push ecx
        CallAt(c, R32(0x9221F4u), 0x00571462);  // 0057145C call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 00571462 add esp, 0x08
    }
    Push(c, c.ecx);  // 00571465 push ecx
    c.eax = c.esp;  // 00571466 mov eax, esp
    c.esi = c.esp + 0x16u;  // 00571468 lea esi, [esp+0x16]
    W32(c.esp + 0x28u, c.esp);  // 0057146C mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 00571470 mov [eax], ebx
    CallAt(c, 0x0056B150, 0x00571477);  // 00571472 call 0x0056B150
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00571477 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00571479 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0057147E jz 0x0057149A
        Push(c, c.ecx);  // 00571480 push ecx
        c.eax = c.esp;  // 00571481 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00571483 mov [esp+0x28], esp
        W32(c.eax, c.ebx);  // 00571487 mov [eax], ebx
        CallAt(c, 0x0056B110, 0x0057148E);  // 00571489 call 0x0056B110
        c.edx = R32(c.eax);  // 0057148E mov edx, [eax]
        Push(c, c.edx);  // 00571490 push edx
        CallAt(c, R32(0x9221F4u), 0x00571497);  // 00571491 call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 00571497 add esp, 0x08
    }
    Push(c, c.ecx);  // 0057149A push ecx
    c.eax = c.esp;  // 0057149B mov eax, esp
    c.esi = c.esp + 0x16u;  // 0057149D lea esi, [esp+0x16]
    W32(c.esp + 0x28u, c.esp);  // 005714A1 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 005714A5 mov [eax], edi
    CallAt(c, 0x0056AE40, 0x005714AC);  // 005714A7 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005714AC mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005714AE add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 005714B3 jz 0x005714CF
        Push(c, c.ecx);  // 005714B5 push ecx
        c.eax = c.esp;  // 005714B6 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 005714B8 mov [esp+0x28], esp
        W32(c.eax, c.edi);  // 005714BC mov [eax], edi
        CallAt(c, 0x0056AE00, 0x005714C3);  // 005714BE call 0x0056AE00
        c.eax = R32(c.eax);  // 005714C3 mov eax, [eax]
        Push(c, c.eax);  // 005714C5 push eax
        CallAt(c, R32(0x9221F4u), 0x005714CC);  // 005714C6 call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 005714CC add esp, 0x08
    }
    Push(c, c.ecx);  // 005714CF push ecx
    c.eax = c.esp;  // 005714D0 mov eax, esp
    c.esi = c.esp + 0x16u;  // 005714D2 lea esi, [esp+0x16]
    W32(c.esp + 0x28u, c.esp);  // 005714D6 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 005714DA mov [eax], edi
    CallAt(c, 0x0056A9C0, 0x005714E1);  // 005714DC call 0x0056A9C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005714E1 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005714E3 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 005714E8 jz 0x00571504
        Push(c, c.ecx);  // 005714EA push ecx
        c.eax = c.esp;  // 005714EB mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 005714ED mov [esp+0x28], esp
        W32(c.eax, c.edi);  // 005714F1 mov [eax], edi
        CallAt(c, 0x0056A980, 0x005714F8);  // 005714F3 call 0x0056A980
        c.ecx = R32(c.eax);  // 005714F8 mov ecx, [eax]
        Push(c, c.ecx);  // 005714FA push ecx
        CallAt(c, R32(0x9221F4u), 0x00571501);  // 005714FB call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 00571501 add esp, 0x08
    }
    Push(c, c.ecx);  // 00571504 push ecx
    c.eax = c.esp;  // 00571505 mov eax, esp
    c.esi = c.esp + 0x16u;  // 00571507 lea esi, [esp+0x16]
    W32(c.esp + 0x28u, c.esp);  // 0057150B mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0057150F mov [eax], edi
    CallAt(c, 0x0056AAB0, 0x00571516);  // 00571511 call 0x0056AAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00571516 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00571518 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0057151D jz 0x00571539
        Push(c, c.ecx);  // 0057151F push ecx
        c.eax = c.esp;  // 00571520 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00571522 mov [esp+0x28], esp
        W32(c.eax, c.edi);  // 00571526 mov [eax], edi
        CallAt(c, 0x0056AA70, 0x0057152D);  // 00571528 call 0x0056AA70
        c.edx = R32(c.eax);  // 0057152D mov edx, [eax]
        Push(c, c.edx);  // 0057152F push edx
        CallAt(c, R32(0x9221F4u), 0x00571536);  // 00571530 call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 00571536 add esp, 0x08
    }
    Push(c, c.ecx);  // 00571539 push ecx
    c.eax = c.esp;  // 0057153A mov eax, esp
    c.esi = c.esp + 0x16u;  // 0057153C lea esi, [esp+0x16]
    W32(c.esp + 0x28u, c.esp);  // 00571540 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 00571544 mov [eax], edi
    CallAt(c, 0x0056B150, 0x0057154B);  // 00571546 call 0x0056B150
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057154B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0057154D add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00571552 jz 0x0057156E
        Push(c, c.ecx);  // 00571554 push ecx
        c.eax = c.esp;  // 00571555 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00571557 mov [esp+0x28], esp
        W32(c.eax, c.edi);  // 0057155B mov [eax], edi
        CallAt(c, 0x0056B110, 0x00571562);  // 0057155D call 0x0056B110
        c.eax = R32(c.eax);  // 00571562 mov eax, [eax]
        Push(c, c.eax);  // 00571564 push eax
        CallAt(c, R32(0x9221F4u), 0x0057156B);  // 00571565 call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 0057156B add esp, 0x08
    }
    Push(c, c.ecx);  // 0057156E push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0057156F mov ecx, [esp+0x18]
    c.eax = c.esp;  // 00571573 mov eax, esp
    c.esi = c.esp + 0x17u;  // 00571575 lea esi, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 00571579 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0057157D mov [eax], ecx
    CallAt(c, 0x0056AE40, 0x00571584);  // 0057157F call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00571584 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00571586 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0057158B jz 0x005715AB
        c.edx = R32(c.esp + 0x14u);  // 0057158D mov edx, [esp+0x14]
        Push(c, c.ecx);  // 00571591 push ecx
        c.eax = c.esp;  // 00571592 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00571594 mov [esp+0x28], esp
        W32(c.eax, c.edx);  // 00571598 mov [eax], edx
        CallAt(c, 0x0056AE00, 0x0057159F);  // 0057159A call 0x0056AE00
        c.eax = R32(c.eax);  // 0057159F mov eax, [eax]
        Push(c, c.eax);  // 005715A1 push eax
        CallAt(c, R32(0x9221F4u), 0x005715A8);  // 005715A2 call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 005715A8 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x18u);  // 005715AB mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 005715AF push ecx
    CallAt(c, R32(0x922540u), 0x005715B6);  // 005715B0 call [0x00922540]
    Push(c, c.ebx);  // 005715B6 push ebx
    CallAt(c, R32(0x922540u), 0x005715BD);  // 005715B7 call [0x00922540]
    Push(c, c.edi);  // 005715BD push edi
    CallAt(c, R32(0x922540u), 0x005715C4);  // 005715BE call [0x00922540]
    c.edx = R32(c.esp + 0x20u);  // 005715C4 mov edx, [esp+0x20]
    Push(c, c.edx);  // 005715C8 push edx
    CallAt(c, R32(0x922540u), 0x005715CF);  // 005715C9 call [0x00922540]
    Push(c, c.ebp);  // 005715CF push ebp
    CallAt(c, R32(0x922540u), 0x005715D6);  // 005715D0 call [0x00922540]
    c.esp = c.esp + 0x14u;  // 005715D6 add esp, 0x14
loc_005715D9:
    c.ecx = R32(c.esp + 0x28u);  // 005715D9 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005715DD pop edi
    c.esi = Pop(c);  // 005715DE pop esi
    c.ebp = Pop(c);  // 005715DF pop ebp
    W32(c.fs_base, c.ecx);  // 005715E0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005715E7 pop ebx
    c.esp = c.esp + 0x24u;  // 005715E8 add esp, 0x24
    return Ret(c);  // 005715EB ret
}

// BroLvl_liberator_CreateFighterWingTurrets (00572A80): calls ScrField_IsSet_EF6522F9, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_IsSet_EF6522F9 ("p51_wing_turret", "p38_wing_turret"), the script interface's GScr_GetTagOrigin ("tag_gunLeft"), ScrCall_ScrEnt_GetOrigin, ScrCall_SendGameMessageBoldCStr_LIBEATOR, the script interface's ScrEnt_GetAngles, the script interface's Scr_SpawnItem ("misc_turret"), the script interface's GScr_Turret_SetMode, the script interface's GScr_SetModel, the script interface's Ent_AttachToTagChecked ("tag_gunLeft"), ScrCall_ScrEnt_GetTargetname, the script interface's ScrEnt_SetTargetname ("_leftturret"), ScrField_Default_EF6522F9, ScrField_IsSet_EEAD8089, ScrIface_GetVec3_61C ("tag_gunRight"), ScrCall_ScrEnt_GetOrigin, ScrCall_SendGameMessageBoldCStr_LIBEATOR (2 times), ScrCall_ScrEnt_GetAngles, the script interface's Scr_SpawnItem ("me109_wing_turret_nosound", "misc_turret"), the script interface's GScr_Turret_SetMode, the script interface's GScr_SetModel, the script interface's Ent_AttachToTagChecked ("tag_gunRight"), ScrCall_ScrEnt_GetTargetname, the script interface's ScrEnt_SetTargetname ("_rightturret"), ScrField_Default_EEAD8089; sets to 1 the byte +0x58 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_liberator_CreateFighterWingTurrets(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00572A80 push 0xFFFFFFFF
    Push(c, 0x34C5D2u);  // 00572A82 push 0x34C5D2
    c.eax = R32(c.fs_base);  // 00572A87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00572A8D push eax
    W32(c.fs_base, c.esp);  // 00572A8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00572A95 sub esp, 0x38
    LoadSS(c, 0, R32(0x922EB8u));  // 00572A98 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 00572AA0 push ebx
    Push(c, c.esi);  // 00572AA1 push esi
    Push(c, c.edi);  // 00572AA2 push edi
    c.ebx = 0u;  // 00572AA3 xor ebx, ebx
    Push(c, c.ebx);  // 00572AA5 push ebx
    c.ecx = c.esp + 0x14u;  // 00572AA6 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00572AAA movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00572AB0 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00572AB6 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00572ABC movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00572AC2 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00572AC8 movss [esp+0x38], xmm0
    CallAt(c, 0x0011D5D0, 0x00572AD3);  // 00572ACE call 0x0011D5D0
    c.esi = R32(c.esp + 0x54u);  // 00572AD3 mov esi, [esp+0x54]
    Push(c, c.ecx);  // 00572AD7 push ecx
    c.eax = c.esp;  // 00572AD8 mov eax, esp
    W32(c.eax, c.esi);  // 00572ADA mov [eax], esi
    c.eax = c.esp + 0x13u;  // 00572ADC lea eax, [esp+0x13]
    W32(c.esp + 0x1Cu, c.esp);  // 00572AE0 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00572AE4 push eax
    W32(c.esp + 0x54u, c.ebx);  // 00572AE5 mov [esp+0x54], ebx
    CallAt(c, 0x0012E1B0, 0x00572AEE);  // 00572AE9 call 0x0012E1B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00572AEE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00572AF0 add esp, 0x08
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_00572F6A;  // 00572AF5 jnz 0x00572F6A
    Push(c, c.esi);  // 00572AFB push esi
    CallAt(c, 0x0011DB20, 0x00572B01);  // 00572AFC call 0x0011DB20
    c.edi = c.eax;  // 00572B01 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00572B03 add esp, 0x04
    if (c.edi == c.ebx) {  // 00572B08 jnz 0x00572B0F
        c.edi = 0x922E94u;  // 00572B0A mov edi, 0x922E94
    }
    Push(c, 0xD41BEA7Eu);  // 00572B0F push 0xD41BEA7E
    c.ecx = c.edi;  // 00572B14 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00572B1B);  // 00572B16 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00572B1D jnz 0x00572B31
        c.eax = R32(0x922EC0u);  // 00572B1F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00572B24 push eax
        Push(c, 0xD41BEA7Eu);  // 00572B25 push 0xD41BEA7E
        c.ecx = c.edi;  // 00572B2A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00572B31);  // 00572B2C call 0x0011EA10
    }
    ua = R32(c.eax); ub = 0x4u;
    c.ecx = c.esp + 0x10u;  // 00572B34 lea ecx, [esp+0x10]
    if (ua == ub) {  // 00572B38 jnz 0x00572B41
        Push(c, 0x80595Cu);  // 00572B3A push 0x80595C
        goto loc_00572B46;  // 00572B3F jmp 0x00572B46
    }
    Push(c, 0x80594Cu);  // 00572B41 push 0x80594C
loc_00572B46:
    CallAt(c, 0x0011DD20, 0x00572B4B);  // 00572B46 call 0x0011DD20
    Push(c, c.ecx);  // 00572B4B push ecx
    c.eax = c.esp;  // 00572B4C mov eax, esp
    c.ecx = c.esp + 0x13u;  // 00572B4E lea ecx, [esp+0x13]
    W32(c.esp + 0x1Cu, c.esp);  // 00572B52 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00572B56 push ecx
    W32(c.eax, c.esi);  // 00572B57 mov [eax], esi
    CallAt(c, 0x0012E1B0, 0x00572B5E);  // 00572B59 call 0x0012E1B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00572B5E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00572B60 add esp, 0x08
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_00572F6A;  // 00572B65 jnz 0x00572F6A
    Push(c, 0x8057D4u);  // 00572B6B push 0x8057D4
    c.ecx = c.esp + 0x18u;  // 00572B70 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00572B79);  // 00572B74 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00572B79 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x14u;  // 00572B81 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00572B85 push edx
    c.eax = c.esp + 0x3Cu;  // 00572B86 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00572B8A push eax
    Push(c, c.esi);  // 00572B8B push esi
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00572B8C mov byte ptr [esp+0x58], 0x01
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00572B91 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00572B97 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00572B9D movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00572BA9);  // 00572BA3 call [0x0092261C]
    c.ecx = R32(c.esp + 0x44u);  // 00572BA9 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 00572BAD mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 00572BB1 mov eax, [esp+0x4C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00572BB5 mov [esp+0x2C], ecx
    c.esp = c.esp + 0xCu;  // 00572BB9 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00572BBC lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edx);  // 00572BC0 mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 00572BC4 mov [esp+0x28], eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00572BC8 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00572BD1);  // 00572BCC call 0x0011D640
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 00572BD1 movss xmm1, dword ptr [esp+0x20]
    LoadSS(c, 0, R32(0x922EB8u));  // 00572BD7 movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00572BE2 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00572C35;  // 00572BE6 jp 0x00572C35
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 00572BE8 movss xmm1, dword ptr [esp+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00572BF1 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00572C35;  // 00572BF5 jp 0x00572C35
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00572BF7 movss xmm1, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00572C00 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00572C35;  // 00572C04 jp 0x00572C35
    c.ecx = c.esp + 0x38u;  // 00572C06 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00572C0A push ecx
    c.ecx = c.esp + 0x58u;  // 00572C0B lea ecx, [esp+0x58]
    CallAt(c, 0x00119DA0, 0x00572C14);  // 00572C0F call 0x00119DA0
    c.edx = R32(c.eax);  // 00572C14 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 00572C16 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 00572C1A mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00572C1D mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 00572C21 mov edx, [eax+0x08]
    Push(c, 0x805934u);  // 00572C24 push 0x805934
    W32(c.esp + 0x2Cu, c.edx);  // 00572C29 mov [esp+0x2C], edx
    CallAt(c, 0x005B45B0, 0x00572C32);  // 00572C2D call 0x005B45B0
    c.esp = c.esp + 0x4u;  // 00572C32 add esp, 0x04
loc_00572C35:
    c.eax = c.esp + 0x38u;  // 00572C35 lea eax, [esp+0x38]
    Push(c, c.esi);  // 00572C39 push esi
    Push(c, c.eax);  // 00572C3A push eax
    CallAt(c, R32(0x922BA0u), 0x00572C41);  // 00572C3B call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00572C41 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00572C43 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00572C47 mov edx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 00572C4A add esp, 0x08
    W32(c.esp + 0x30u, c.edx);  // 00572C4D mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00572C51 mov eax, [eax+0x08]
    Push(c, 0x839E8Cu);  // 00572C54 push 0x839E8C
    c.ecx = c.esp + 0x18u;  // 00572C59 lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.eax);  // 00572C5D mov [esp+0x38], eax
    CallAt(c, 0x0011EB50, 0x00572C66);  // 00572C61 call 0x0011EB50
    Push(c, c.ebx);  // 00572C66 push ebx
    c.ecx = c.esp + 0x30u;  // 00572C67 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00572C6B push ecx
    c.edx = c.esp + 0x18u;  // 00572C6C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00572C70 push edx
    c.ecx = c.esp + 0x2Cu;  // 00572C71 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00572C75 push ecx
    Push(c, c.eax);  // 00572C76 push eax
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 00572C77 mov byte ptr [esp+0x60], 0x02
    CallAt(c, R32(0x922304u), 0x00572C82);  // 00572C7C call [0x00922304]
    c.esp = c.esp + 0x14u;  // 00572C82 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00572C85 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00572C89 mov edi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00572C8B mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00572C94);  // 00572C8F call 0x0011D640
    Push(c, 0x78DA62F2u);  // 00572C94 push 0x78DA62F2
    Push(c, c.edi);  // 00572C99 push edi
    CallAt(c, R32(0x922584u), 0x00572CA0);  // 00572C9A call [0x00922584]
    c.eax = R32(0x921E54u);  // 00572CA0 mov eax, [0x00921E54]
    c.eax = c.eax + 0x88Cu;  // 00572CA5 add eax, 0x88C
    Push(c, c.ebx);  // 00572CAA push ebx
    Push(c, c.eax);  // 00572CAB push eax
    Push(c, c.edi);  // 00572CAC push edi
    CallAt(c, R32(0x922548u), 0x00572CB3);  // 00572CAD call [0x00922548]
    c.esp = c.esp + 0x14u;  // 00572CB3 add esp, 0x14
    Push(c, 0x8057D4u);  // 00572CB6 push 0x8057D4
    c.ecx = c.esp + 0x18u;  // 00572CBB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00572CC4);  // 00572CBF call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00572CC4 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00572CC8 push edx
    Push(c, c.esi);  // 00572CC9 push esi
    Push(c, c.edi);  // 00572CCA push edi
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 00572CCB mov byte ptr [esp+0x58], 0x03
    CallAt(c, R32(0x9224F8u), 0x00572CD6);  // 00572CD0 call [0x009224F8]
    c.esp = c.esp + 0xCu;  // 00572CD6 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00572CD9 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00572CDD mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00572CE6);  // 00572CE1 call 0x0011D640
    c.eax = c.esp + 0x18u;  // 00572CE6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00572CEA push eax
    c.ecx = c.esp + 0x58u;  // 00572CEB lea ecx, [esp+0x58]
    CallAt(c, 0x00119EF0, 0x00572CF4);  // 00572CEF call 0x00119EF0
    Push(c, 0x80582Cu);  // 00572CF4 push 0x80582C
    Push(c, c.eax);  // 00572CF9 push eax
    c.ecx = c.esp + 0x1Cu;  // 00572CFA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00572CFE push ecx
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 00572CFF mov byte ptr [esp+0x58], 0x04
    CallAt(c, 0x0011EEC0, 0x00572D09);  // 00572D04 call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 00572D09 add esp, 0x08
    c.ecx = c.esp;  // 00572D0C mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00572D0E mov [esp+0x20], esp
    Push(c, c.eax);  // 00572D12 push eax
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 00572D13 mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011D5E0, 0x00572D1D);  // 00572D18 call 0x0011D5E0
    Push(c, c.edi);  // 00572D1D push edi
    CallAt(c, R32(0x922B54u), 0x00572D24);  // 00572D1E call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00572D24 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00572D27 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 00572D2B mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D640, 0x00572D35);  // 00572D30 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00572D35 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00572D39 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00572D42);  // 00572D3D call 0x0011D640
    Push(c, c.ecx);  // 00572D42 push ecx
    c.eax = c.esp;  // 00572D43 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00572D45 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00572D49 mov [eax], esi
    CallAt(c, 0x0012E160, 0x00572D50);  // 00572D4B call 0x0012E160
    W32(c.eax, c.edi);  // 00572D50 mov [eax], edi
    c.eax = c.esp;  // 00572D52 mov eax, esp
    c.edx = c.esp + 0x13u;  // 00572D54 lea edx, [esp+0x13]
    W32(c.esp + 0x20u, c.esp);  // 00572D58 mov [esp+0x20], esp
    Push(c, c.edx);  // 00572D5C push edx
    W32(c.eax, c.esi);  // 00572D5D mov [eax], esi
    CallAt(c, 0x0012ED60, 0x00572D64);  // 00572D5F call 0x0012ED60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00572D64 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00572D66 add esp, 0x08
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_00572F6A;  // 00572D6B jnz 0x00572F6A
    Push(c, 0x8057C4u);  // 00572D71 push 0x8057C4
    c.ecx = c.esp + 0x18u;  // 00572D76 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00572D7F);  // 00572D7A call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00572D7F lea eax, [esp+0x14]
    Push(c, c.eax);  // 00572D83 push eax
    c.ecx = c.esp + 0x58u;  // 00572D84 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00572D88 push ecx
    c.edx = c.esp + 0x40u;  // 00572D89 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00572D8D push edx
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 00572D8E mov byte ptr [esp+0x58], 0x06
    CallAt(c, 0x0011A4A0, 0x00572D98);  // 00572D93 call 0x0011A4A0
    c.ecx = R32(c.eax);  // 00572D98 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00572D9A mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00572D9E mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00572DA1 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00572DA5 mov eax, [eax+0x08]
    c.esp = c.esp + 0xCu;  // 00572DA8 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00572DAB lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.eax);  // 00572DAF mov [esp+0x28], eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00572DB3 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00572DBC);  // 00572DB7 call 0x0011D640
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 00572DBC movss xmm1, dword ptr [esp+0x20]
    LoadSS(c, 0, R32(0x922EB8u));  // 00572DC2 movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00572DCD lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00572E2A;  // 00572DD1 jp 0x00572E2A
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 00572DD3 movss xmm1, dword ptr [esp+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00572DDC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00572E2A;  // 00572DE0 jp 0x00572E2A
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00572DE2 movss xmm1, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00572DEB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00572E2A;  // 00572DEF jp 0x00572E2A
    c.ecx = c.esp + 0x38u;  // 00572DF1 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00572DF5 push ecx
    c.ecx = c.esp + 0x58u;  // 00572DF6 lea ecx, [esp+0x58]
    CallAt(c, 0x00119DA0, 0x00572DFF);  // 00572DFA call 0x00119DA0
    c.edx = R32(c.eax);  // 00572DFF mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 00572E01 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 00572E05 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00572E08 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 00572E0C mov edx, [eax+0x08]
    Push(c, 0x80580Cu);  // 00572E0F push 0x80580C
    W32(c.esp + 0x2Cu, c.edx);  // 00572E14 mov [esp+0x2C], edx
    CallAt(c, 0x005B45B0, 0x00572E1D);  // 00572E18 call 0x005B45B0
    Push(c, 0x80584Cu);  // 00572E1D push 0x80584C
    CallAt(c, 0x005B45B0, 0x00572E27);  // 00572E22 call 0x005B45B0
    c.esp = c.esp + 0x8u;  // 00572E27 add esp, 0x08
loc_00572E2A:
    c.eax = c.esp + 0x38u;  // 00572E2A lea eax, [esp+0x38]
    Push(c, c.eax);  // 00572E2E push eax
    c.ecx = c.esp + 0x58u;  // 00572E2F lea ecx, [esp+0x58]
    CallAt(c, 0x00119FF0, 0x00572E38);  // 00572E33 call 0x00119FF0
    c.ecx = R32(c.eax);  // 00572E38 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00572E3A mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00572E3E mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00572E41 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00572E45 mov eax, [eax+0x08]
    Push(c, 0x8057F0u);  // 00572E48 push 0x8057F0
    c.ecx = c.esp + 0x18u;  // 00572E4D lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.eax);  // 00572E51 mov [esp+0x38], eax
    CallAt(c, 0x0011EB50, 0x00572E5A);  // 00572E55 call 0x0011EB50
    Push(c, 0x839E8Cu);  // 00572E5A push 0x839E8C
    c.ecx = c.esp + 0x1Cu;  // 00572E5F lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 00572E63 mov byte ptr [esp+0x50], 0x07
    CallAt(c, 0x0011EB50, 0x00572E6D);  // 00572E68 call 0x0011EB50
    Push(c, c.ebx);  // 00572E6D push ebx
    c.ecx = c.esp + 0x30u;  // 00572E6E lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00572E72 push ecx
    c.edx = c.esp + 0x1Cu;  // 00572E73 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00572E77 push edx
    c.ecx = c.esp + 0x2Cu;  // 00572E78 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00572E7C push ecx
    Push(c, c.eax);  // 00572E7D push eax
    W8(c.esp + 0x60u, uint8_t(0x8u));  // 00572E7E mov byte ptr [esp+0x60], 0x08
    CallAt(c, R32(0x922304u), 0x00572E89);  // 00572E83 call [0x00922304]
    c.esp = c.esp + 0x14u;  // 00572E89 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00572E8C lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00572E90 mov edi, eax
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 00572E92 mov byte ptr [esp+0x4C], 0x07
    CallAt(c, 0x0011D640, 0x00572E9C);  // 00572E97 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00572E9C lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00572EA0 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00572EA9);  // 00572EA4 call 0x0011D640
    Push(c, 0x78DA62F2u);  // 00572EA9 push 0x78DA62F2
    Push(c, c.edi);  // 00572EAE push edi
    CallAt(c, R32(0x922584u), 0x00572EB5);  // 00572EAF call [0x00922584]
    c.eax = R32(0x921E54u);  // 00572EB5 mov eax, [0x00921E54]
    c.eax = c.eax + 0x88Cu;  // 00572EBA add eax, 0x88C
    Push(c, c.ebx);  // 00572EBF push ebx
    Push(c, c.eax);  // 00572EC0 push eax
    Push(c, c.edi);  // 00572EC1 push edi
    CallAt(c, R32(0x922548u), 0x00572EC8);  // 00572EC2 call [0x00922548]
    c.esp = c.esp + 0x14u;  // 00572EC8 add esp, 0x14
    Push(c, 0x8057C4u);  // 00572ECB push 0x8057C4
    c.ecx = c.esp + 0x18u;  // 00572ED0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00572ED9);  // 00572ED4 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00572ED9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00572EDD push edx
    Push(c, c.esi);  // 00572EDE push esi
    Push(c, c.edi);  // 00572EDF push edi
    W8(c.esp + 0x58u, uint8_t(0x9u));  // 00572EE0 mov byte ptr [esp+0x58], 0x09
    CallAt(c, R32(0x9224F8u), 0x00572EEB);  // 00572EE5 call [0x009224F8]
    c.esp = c.esp + 0xCu;  // 00572EEB add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00572EEE lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00572EF2 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00572EFB);  // 00572EF6 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 00572EFB lea eax, [esp+0x14]
    Push(c, c.eax);  // 00572EFF push eax
    c.ecx = c.esp + 0x58u;  // 00572F00 lea ecx, [esp+0x58]
    CallAt(c, 0x00119EF0, 0x00572F09);  // 00572F04 call 0x00119EF0
    Push(c, 0x8057E0u);  // 00572F09 push 0x8057E0
    Push(c, c.eax);  // 00572F0E push eax
    c.ecx = c.esp + 0x20u;  // 00572F0F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00572F13 push ecx
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 00572F14 mov byte ptr [esp+0x58], 0x0A
    CallAt(c, 0x0011EEC0, 0x00572F1E);  // 00572F19 call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 00572F1E add esp, 0x08
    c.ecx = c.esp;  // 00572F21 mov ecx, esp
    W32(c.esp + 0x58u, c.esp);  // 00572F23 mov [esp+0x58], esp
    Push(c, c.eax);  // 00572F27 push eax
    W8(c.esp + 0x54u, uint8_t(0xBu));  // 00572F28 mov byte ptr [esp+0x54], 0x0B
    CallAt(c, 0x0011D5E0, 0x00572F32);  // 00572F2D call 0x0011D5E0
    Push(c, c.edi);  // 00572F32 push edi
    CallAt(c, R32(0x922B54u), 0x00572F39);  // 00572F33 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00572F39 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00572F3C lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0xAu));  // 00572F40 mov byte ptr [esp+0x4C], 0x0A
    CallAt(c, 0x0011D640, 0x00572F4A);  // 00572F45 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00572F4A lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00572F4E mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00572F57);  // 00572F52 call 0x0011D640
    Push(c, c.ecx);  // 00572F57 push ecx
    c.eax = c.esp;  // 00572F58 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 00572F5A mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 00572F5E mov [eax], esi
    CallAt(c, 0x0012ED10, 0x00572F65);  // 00572F60 call 0x0012ED10
    c.esp = c.esp + 0x4u;  // 00572F65 add esp, 0x04
    W32(c.eax, c.edi);  // 00572F68 mov [eax], edi
loc_00572F6A:
    c.ecx = c.esp + 0x10u;  // 00572F6A lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00572F6E mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00572F7B);  // 00572F76 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 00572F7B mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 00572F7F pop edi
    c.esi = Pop(c);  // 00572F80 pop esi
    W32(c.fs_base, c.ecx);  // 00572F81 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00572F88 pop ebx
    c.esp = c.esp + 0x44u;  // 00572F89 add esp, 0x44
    return Ret(c);  // 00572F8C ret
}

// BroLvl_libeator_BombImpactDebugPrint (005A00A0): calls DynArray_Resize (2 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize4_PROLOGUE (2 times), the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScrCall_ScrEnt_GetTargetname, BroLvl_liberator_SendMessageB ("^5name: "), BroLvl_liberator_PrintAndSendMessage ("^5dist: "), BroLvl_liberator_PrintAndSendMessage ("^3_dth: "), BroLvl_liberator_PrintAndSendMessage ("^3_dmg: "), the script interface's ScrIface_Alloc, BroLvl_liberator_BombTargetDamaged, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_PlaySound ("impact_bomb_ground"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_liberator_BombTargetDestroyed; in an SEH frame, its script strings released
void BroLvl_libeator_BombImpactDebugPrint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 005A00A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005A00A6 push 0xFFFFFFFF
    Push(c, 0x34D220u);  // 005A00A8 push 0x34D220
    Push(c, c.eax);  // 005A00AD push eax
    W32(c.fs_base, c.esp);  // 005A00AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 005A00B5 sub esp, 0x50
    Push(c, c.ebx);  // 005A00B8 push ebx
    Push(c, c.ebp);  // 005A00B9 push ebp
    Push(c, c.esi);  // 005A00BA push esi
    c.esi = R32(0x921E54u);  // 005A00BB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005A00C1 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005A00C7 add esi, 0xDE8
    ua = c.eax; ub = 0x1u;
    Push(c, c.edi);  // 005A00D0 push edi
    if (ua <= ub) {  // 005A00D1 jnbe 0x005A00DE
        Push(c, 0x5u);  // 005A00D3 push 0x05
        Push(c, 0x2u);  // 005A00D5 push 0x02
        c.ecx = c.esi;  // 005A00D7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A00DE);  // 005A00D9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A00DE mov eax, [esi]
    c.edi = R32(0x921E54u);  // 005A00E0 mov edi, [0x00921E54]
    c.eax = c.eax + 0x4u;  // 005A00E6 add eax, 0x04
    c.eax = R32(c.eax);  // 005A00E9 mov eax, [eax]
    W32(c.esp + 0x10u, c.eax);  // 005A00EB mov [esp+0x10], eax
    c.eax = R32(c.edi + 0xDF0u);  // 005A00EF mov eax, [edi+0xDF0]
    c.ecx = 0u;  // 005A00F5 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x2u)) ? 1u : 0u);  // 005A00FA setnle cl
    c.eax = c.ecx;  // 005A00FD mov eax, ecx
    if (c.eax == 0) goto loc_005A0301;  // 005A0101 jz 0x005A0301
    c.ebx = 0x8u;  // 005A0107 mov ebx, 0x08
    c.esi = 0x3u;  // 005A010C mov esi, 0x03
loc_005A0111:
    c.eax = R32(c.edi + 0xDF0u);  // 005A0111 mov eax, [edi+0xDF0]
    c.edi = c.edi + 0xDE8u;  // 005A0117 add edi, 0xDE8
    c.ebp = c.esi - 0x1u;  // 005A011D lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 005A0122 jb 0x005A0130
        c.edx = c.esi + 0x3u;  // 005A0124 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005A0127 push edx
        Push(c, c.esi);  // 005A0128 push esi
        c.ecx = c.edi;  // 005A0129 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A0130);  // 005A012B call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A0130 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 005A0132 add eax, ebx
    c.eax = R32(c.eax);  // 005A0134 mov eax, [eax]
    Push(c, c.eax);  // 005A0136 push eax
    CallAt(c, 0x0011DB20, 0x005A013C);  // 005A0137 call 0x0011DB20
    c.edi = c.eax;  // 005A013C mov edi, eax
    c.esp = c.esp + 0x4u;  // 005A013E add esp, 0x04
    if (c.edi == 0) {  // 005A0143 jnz 0x005A014A
        c.edi = 0x922E94u;  // 005A0145 mov edi, 0x922E94
    }
    Push(c, 0xE62840C4u);  // 005A014A push 0xE62840C4
    c.ecx = c.edi;  // 005A014F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005A0156);  // 005A0151 call 0x0011DB70
    if (c.eax == 0) {  // 005A0158 jnz 0x005A0174
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005A015A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 005A015F mov byte ptr [esp+0x14], al
        c.ecx = R32(c.esp + 0x14u);  // 005A0163 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 005A0167 push ecx
        Push(c, 0xE62840C4u);  // 005A0168 push 0xE62840C4
        c.ecx = c.edi;  // 005A016D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005A0174);  // 005A016F call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_005A02DD;  // 005A0177 jnz 0x005A02DD
    c.edi = R32(0x921E54u);  // 005A017D mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDF0u);  // 005A0183 mov eax, [edi+0xDF0]
    c.edi = c.edi + 0xDE8u;  // 005A0189 add edi, 0xDE8
    if (c.ebp >= c.eax) {  // 005A0191 jb 0x005A019F
        c.edx = c.esi + 0x3u;  // 005A0193 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005A0196 push edx
        Push(c, c.esi);  // 005A0197 push esi
        c.ecx = c.edi;  // 005A0198 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A019F);  // 005A019A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A019F mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 005A01A1 add eax, ebx
    c.eax = R32(c.eax);  // 005A01A3 mov eax, [eax]
    Push(c, c.eax);  // 005A01A5 push eax
    CallAt(c, 0x0011DB20, 0x005A01AB);  // 005A01A6 call 0x0011DB20
    c.edi = c.eax;  // 005A01AB mov edi, eax
    c.esp = c.esp + 0x4u;  // 005A01AD add esp, 0x04
    if (c.edi == 0) {  // 005A01B2 jnz 0x005A01B9
        c.edi = 0x922E94u;  // 005A01B4 mov edi, 0x922E94
    }
    Push(c, 0xD8D2AA25u);  // 005A01B9 push 0xD8D2AA25
    c.ecx = c.edi;  // 005A01BE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005A01C5);  // 005A01C0 call 0x0011DB70
    if (c.eax == 0) {  // 005A01C7 jnz 0x005A01E3
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005A01C9 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 005A01CE mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 005A01D2 mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 005A01D6 push ecx
        Push(c, 0xD8D2AA25u);  // 005A01D7 push 0xD8D2AA25
        c.ecx = c.edi;  // 005A01DC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005A01E3);  // 005A01DE call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_005A02DD;  // 005A01E6 jnz 0x005A02DD
    c.edi = R32(0x921E54u);  // 005A01EC mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDF0u);  // 005A01F2 mov eax, [edi+0xDF0]
    c.edi = c.edi + 0xDE8u;  // 005A01F8 add edi, 0xDE8
    if (c.ebp >= c.eax) {  // 005A0200 jb 0x005A020E
        c.edx = c.esi + 0x3u;  // 005A0202 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005A0205 push edx
        Push(c, c.esi);  // 005A0206 push esi
        c.ecx = c.edi;  // 005A0207 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A020E);  // 005A0209 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A020E mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 005A0210 add eax, ebx
    c.eax = R32(c.eax);  // 005A0212 mov eax, [eax]
    Push(c, c.eax);  // 005A0214 push eax
    c.ecx = c.esp + 0x4Cu;  // 005A0215 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005A0219 push ecx
    CallAt(c, R32(0x922B20u), 0x005A0220);  // 005A021A call [0x00922B20]
    c.edx = R32(c.eax);  // 005A0220 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 005A0222 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005A0226 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 005A0229 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 005A022D mov edx, [eax+0x08]
    c.eax = c.esp + 0x7Cu;  // 005A0230 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 005A0234 push eax
    c.ecx = c.esp + 0x30u;  // 005A0235 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005A0239 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 005A023A mov [esp+0x3C], edx
    CallAt(c, R32(0x922268u), 0x005A0244);  // 005A023E call [0x00922268]
    c.edx = R32(c.esp + 0x20u);  // 005A0244 mov edx, [esp+0x20]
    Push(c, c.edx);  // 005A0248 push edx
    c.eax = c.esp + 0x68u;  // 005A0249 lea eax, [esp+0x68]
    FstpF(c, c.esp + 0x30u);  // 005A024D fstp [esp+0x30]
    Push(c, c.eax);  // 005A0251 push eax
    CallAt(c, R32(0x922B20u), 0x005A0258);  // 005A0252 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005A0258 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 005A025A mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 005A025E mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 005A0261 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 005A0265 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x8Cu;  // 005A0268 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 005A026F push ecx
    c.edx = c.esp + 0x4Cu;  // 005A0270 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005A0274 push edx
    W32(c.esp + 0x58u, c.eax);  // 005A0275 mov [esp+0x58], eax
    CallAt(c, R32(0x922268u), 0x005A027F);  // 005A0279 call [0x00922268]
    c.eax = R32(c.esp + 0x3Cu);  // 005A027F mov eax, [esp+0x3C]
    W32(c.esp + 0x40u, c.eax);  // 005A0283 mov [esp+0x40], eax
    x87_push(c, double(F(c.esp + 0x40u)));  // 005A0287 fld [esp+0x40]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005A028B fxch st1
    c.esp = c.esp + 0x20u;  // 005A028D add esp, 0x20
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005A0290 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005A0292 fstp st0
    if (da > db) {  // 005A0294 jbe 0x005A029D
        c.eax = 0x1u;  // 005A0296 mov eax, 0x01
        goto loc_005A029F;  // 005A029B jmp 0x005A029F
    }
    c.eax = 0u;  // 005A029D xor eax, eax
loc_005A029F:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005A029F cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005A02AA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005A02DD;  // 005A02AE jnp 0x005A02DD
    c.edi = R32(0x921E54u);  // 005A02B0 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDF0u);  // 005A02B6 mov eax, [edi+0xDF0]
    c.edi = c.edi + 0xDE8u;  // 005A02BC add edi, 0xDE8
    if (c.ebp >= c.eax) {  // 005A02C4 jb 0x005A02D2
        c.ecx = c.esi + 0x3u;  // 005A02C6 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005A02C9 push ecx
        Push(c, c.esi);  // 005A02CA push esi
        c.ecx = c.edi;  // 005A02CB mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A02D2);  // 005A02CD call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A02D2 mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 005A02D4 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005A02D7 add eax, ebx
    W32(c.esp + 0x10u, c.edx);  // 005A02D9 mov [esp+0x10], edx
loc_005A02DD:
    c.edi = R32(0x921E54u);  // 005A02DD mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDF0u);  // 005A02E3 mov eax, [edi+0xDF0]
    c.esi = c.esi + 1u;  // 005A02E9 inc esi
    c.edx = 0u;  // 005A02EA xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 005A02EC add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 005A02EF lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005A02F4 setl dl
    c.eax = c.edx;  // 005A02F7 mov eax, edx
    if (c.eax != 0) goto loc_005A0111;  // 005A02FB jnz 0x005A0111
loc_005A0301:
    c.eax = R32(c.esp + 0x10u);  // 005A0301 mov eax, [esp+0x10]
    Push(c, c.eax);  // 005A0305 push eax
    CallAt(c, 0x0011DB20, 0x005A030B);  // 005A0306 call 0x0011DB20
    c.esi = c.eax;  // 005A030B mov esi, eax
    c.esp = c.esp + 0x4u;  // 005A030D add esp, 0x04
    if (c.esi == 0) {  // 005A0312 jnz 0x005A0319
        c.esi = 0x922E94u;  // 005A0314 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 005A0319 push 0xC51BB6D1
    c.ecx = c.esi;  // 005A031E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005A0325);  // 005A0320 call 0x0011DB70
    if (c.eax == 0) {  // 005A0327 jnz 0x005A033B
        c.eax = R32(0x922EC0u);  // 005A0329 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005A032E push eax
        Push(c, 0xC51BB6D1u);  // 005A032F push 0xC51BB6D1
        c.ecx = c.esi;  // 005A0334 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005A033B);  // 005A0336 call 0x0011EA10
    }
    c.ebx = R32(0x921E54u);  // 005A033B mov ebx, [0x00921E54]
    c.esi = R32(c.eax);  // 005A0341 mov esi, [eax]
    c.eax = R32(c.ebx + 0xA10u);  // 005A0343 mov eax, [ebx+0xA10]
    c.ebx = c.ebx + 0xA08u;  // 005A0349 add ebx, 0xA08
    if (c.esi >= c.eax) {  // 005A0351 jb 0x005A0362
        c.ecx = c.esi + 0x4u;  // 005A0353 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005A0356 push ecx
        c.edx = c.esi + 0x1u;  // 005A0357 lea edx, [esi+0x01]
        Push(c, c.edx);  // 005A035A push edx
        c.ecx = c.ebx;  // 005A035B mov ecx, ebx
        CallAt(c, 0x0045CAD0, 0x005A0362);  // 005A035D call 0x0045CAD0
    }
    c.eax = R32(c.ebx);  // 005A0362 mov eax, [ebx]
    c.ebx = R32(0x921E54u);  // 005A0364 mov ebx, [0x00921E54]
    c.edi = c.esi * 4;  // 005A036A lea edi, [esi*4]
    c.ebp = R32(c.eax + c.edi * 1);  // 005A0371 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 005A0374 add eax, edi
    c.eax = R32(c.ebx + 0xA10u);  // 005A0376 mov eax, [ebx+0xA10]
    c.ebx = c.ebx + 0xA08u;  // 005A037C add ebx, 0xA08
    c.ebp = c.ebp << 2u;  // 005A0382 shl ebp, 0x02
    if (c.esi >= c.eax) {  // 005A0387 jb 0x005A0396
        c.eax = c.esi + 0x4u;  // 005A0389 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005A038C push eax
        c.esi = c.esi + 1u;  // 005A038D inc esi
        Push(c, c.esi);  // 005A038E push esi
        c.ecx = c.ebx;  // 005A038F mov ecx, ebx
        CallAt(c, 0x0045CAD0, 0x005A0396);  // 005A0391 call 0x0045CAD0
    }
    c.eax = R32(c.ebx);  // 005A0396 mov eax, [ebx]
    c.ebx = R32(c.esp + 0x10u);  // 005A0398 mov ebx, [esp+0x10]
    c.ecx = R32(0x921E54u);  // 005A039C mov ecx, [0x00921E54]
    c.eax = c.eax + c.edi;  // 005A03A2 add eax, edi
    c.eax = R32(c.eax);  // 005A03A4 mov eax, [eax]
    c.edi = R32(c.ecx + 0xCD0u);  // 005A03A6 mov edi, [ecx+0xCD0]
    c.edx = c.esp + 0x54u;  // 005A03AC lea edx, [esp+0x54]
    c.esi = c.eax + c.eax * 2;  // 005A03B0 lea esi, [eax+eax*2]
    Push(c, c.ebx);  // 005A03B3 push ebx
    Push(c, c.edx);  // 005A03B4 push edx
    c.esi = c.esi << 1u;  // 005A03B5 shl esi, 0x01
    CallAt(c, R32(0x922B20u), 0x005A03BD);  // 005A03B7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005A03BD mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005A03BF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005A03C2 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 005A03C5 mov [esp+0x2C], ecx
    c.ecx = c.esp + 0x50u;  // 005A03C9 lea ecx, [esp+0x50]
    Push(c, c.ebx);  // 005A03CD push ebx
    Push(c, c.ecx);  // 005A03CE push ecx
    W32(c.esp + 0x38u, c.edx);  // 005A03CF mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 005A03D3 mov [esp+0x3C], eax
    CallAt(c, R32(0x922B20u), 0x005A03DD);  // 005A03D7 call [0x00922B20]
    c.edx = R32(c.eax);  // 005A03DD mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005A03DF mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 005A03E2 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 005A03E6 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 005A03E9 movss xmm0, dword ptr [esp+0x40]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005A03EF movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 005A03F5 movss xmm0, dword ptr [esp+0x38]
    c.eax = c.esp + 0x84u;  // 005A03FB lea eax, [esp+0x84]
    W32(c.esp + 0x44u, c.ecx);  // 005A0402 mov [esp+0x44], ecx
    Push(c, c.eax);  // 005A0406 push eax
    c.ecx = c.esp + 0x50u;  // 005A0407 lea ecx, [esp+0x50]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005A040B movss [esp+0x54], xmm0
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 005A0411 cvtsi2ss xmm0, edi
    Push(c, c.ecx);  // 005A0415 push ecx
    W32(c.esp + 0x50u, c.edx);  // 005A0416 mov [esp+0x50], edx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005A041A movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922268u), 0x005A0426);  // 005A0420 call [0x00922268]
    FstpF(c, c.esp + 0x2Cu);  // 005A0426 fstp [esp+0x2C]
    Push(c, 0xCu);  // 005A042A push 0x0C
    CallAt(c, R32(0x922928u), 0x005A0432);  // 005A042C call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005A0432 add esp, 0x1C
    if (c.eax != 0) {  // 005A0437 jz 0x005A044B
        W32(c.eax, 0x7F5BA0u);  // 005A0439 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5670B0u);  // 005A043F mov dword ptr [eax+0x04], 0x5670B0
        W32(c.eax + 0x8u, c.ebx);  // 005A0446 mov [eax+0x08], ebx
        goto loc_005A044D;  // 005A0449 jmp 0x005A044D
    }
    c.eax = 0u;  // 005A044B xor eax, eax
loc_005A044D:
    Push(c, 0x0u);  // 005A044D push 0x00
    Push(c, c.eax);  // 005A044F push eax
    Push(c, c.ebx);  // 005A0450 push ebx
    Push(c, 0x0u);  // 005A0451 push 0x00
    Push(c, 0x0u);  // 005A0453 push 0x00
    Push(c, 0x0u);  // 005A0455 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A045D);  // 005A0457 call [0x0092216C]
    c.ecx = R32(0x921E54u);  // 005A045D mov ecx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xB68u)));  // 005A0463 mov al, byte ptr [ecx+0xB68]
    c.esp = c.esp + 0x18u;  // 005A0469 add esp, 0x18
    c.edi = c.edi | 0xFFFFFFFFu;  // 005A046C or edi, 0xFFFFFFFF
    if ((c.eax & 0xFF) != 0) {  // 005A0471 jz 0x005A04FD
        Push(c, 0x82DFEBu);  // 005A0477 push 0x82DFEB
        CallAt(c, 0x005B45B0, 0x005A0481);  // 005A047C call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 005A0481 add esp, 0x04
        c.edx = c.esp + 0x20u;  // 005A0484 lea edx, [esp+0x20]
        Push(c, c.edx);  // 005A0488 push edx
        c.ecx = c.esp + 0x14u;  // 005A0489 lea ecx, [esp+0x14]
        CallAt(c, 0x00119EF0, 0x005A0492);  // 005A048D call 0x00119EF0
        Push(c, c.eax);  // 005A0492 push eax
        Push(c, 0x8076C0u);  // 005A0493 push 0x8076C0
        W32(c.esp + 0x70u, 0x0u);  // 005A0498 mov dword ptr [esp+0x70], 0x00
        CallAt(c, 0x005B4720, 0x005A04A5);  // 005A04A0 call 0x005B4720
        c.esp = c.esp + 0x8u;  // 005A04A5 add esp, 0x08
        c.ecx = c.esp + 0x20u;  // 005A04A8 lea ecx, [esp+0x20]
        W32(c.esp + 0x68u, c.edi);  // 005A04AC mov [esp+0x68], edi
        CallAt(c, 0x0011D640, 0x005A04B5);  // 005A04B0 call 0x0011D640
        c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 005A04B5 cvttss2si eax, [esp+0x14]
        c.ecx = c.esp + 0x20u;  // 005A04BB lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 005A04BF push ecx
        Push(c, 0x8076B4u);  // 005A04C0 push 0x8076B4
        W32(c.esp + 0x28u, c.eax);  // 005A04C5 mov [esp+0x28], eax
        CallAt(c, 0x005B47B0, 0x005A04CE);  // 005A04C9 call 0x005B47B0
        c.edx = c.esp + 0x28u;  // 005A04CE lea edx, [esp+0x28]
        Push(c, c.edx);  // 005A04D2 push edx
        Push(c, 0x8076A8u);  // 005A04D3 push 0x8076A8
        W32(c.esp + 0x30u, c.ebp);  // 005A04D8 mov [esp+0x30], ebp
        CallAt(c, 0x005B47B0, 0x005A04E1);  // 005A04DC call 0x005B47B0
        c.eax = c.esp + 0x30u;  // 005A04E1 lea eax, [esp+0x30]
        Push(c, c.eax);  // 005A04E5 push eax
        Push(c, 0x80769Cu);  // 005A04E6 push 0x80769C
        W32(c.esp + 0x38u, c.esi);  // 005A04EB mov [esp+0x38], esi
        CallAt(c, 0x005B47B0, 0x005A04F4);  // 005A04EF call 0x005B47B0
        c.ecx = R32(0x921E54u);  // 005A04F4 mov ecx, [0x00921E54]
        c.esp = c.esp + 0x18u;  // 005A04FA add esp, 0x18
    }
    c.edx = R32(c.esp + 0x14u);  // 005A04FD mov edx, [esp+0x14]
    W32(c.esp + 0x20u, c.edx);  // 005A0501 mov [esp+0x20], edx
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 005A0505 cvtsi2ss xmm0, ebp
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 005A050E jbe 0x005A0517
        c.eax = 0x1u;  // 005A0510 mov eax, 0x01
        goto loc_005A0519;  // 005A0515 jmp 0x005A0519
    }
    c.eax = 0u;  // 005A0517 xor eax, eax
loc_005A0519:
    c.xmm[1] = X86Xmm{};  // 005A0519 xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005A051C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 005A0523 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005A0578;  // 005A0527 jnp 0x005A0578
    if (c.ecx != 0) {  // 005A052B jz 0x005A0532
        c.eax = c.ecx + 0x4u;  // 005A052D lea eax, [ecx+0x04]
        goto loc_005A0534;  // 005A0530 jmp 0x005A0534
    }
    c.eax = 0u;  // 005A0532 xor eax, eax
loc_005A0534:
    c.esi = R32(c.eax);  // 005A0534 mov esi, [eax]
    Push(c, 0x1Cu);  // 005A0536 push 0x1C
    CallAt(c, R32(0x922928u), 0x005A053E);  // 005A0538 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A053E add esp, 0x04
    if (c.eax == 0) goto loc_005A0689;  // 005A0543 jz 0x005A0689
    W32(c.eax, 0x805454u);  // 005A0549 mov dword ptr [eax], 0x805454
    W32(c.eax + 0x4u, 0x59C140u);  // 005A054F mov dword ptr [eax+0x04], 0x59C140
    W32(c.eax + 0x8u, c.esi);  // 005A0556 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.ebx);  // 005A0559 mov [eax+0x0C], ebx
    c.edx = R32(c.esp + 0x74u);  // 005A055C mov edx, [esp+0x74]
    c.ecx = c.eax + 0x10u;  // 005A0560 lea ecx, [eax+0x10]
    W32(c.ecx, c.edx);  // 005A0563 mov [ecx], edx
    c.edx = R32(c.esp + 0x78u);  // 005A0565 mov edx, [esp+0x78]
    W32(c.ecx + 0x4u, c.edx);  // 005A0569 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x7Cu);  // 005A056C mov edx, [esp+0x7C]
    W32(c.ecx + 0x8u, c.edx);  // 005A0570 mov [ecx+0x08], edx
    goto loc_005A068B;  // 005A0573 jmp 0x005A068B
loc_005A0578:
    W32(c.esp + 0x20u, c.edx);  // 005A0578 mov [esp+0x20], edx
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 005A057C cvtsi2ss xmm0, esi
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 005A0585 jbe 0x005A058E
        c.eax = 0x1u;  // 005A0587 mov eax, 0x01
        goto loc_005A0590;  // 005A058C jmp 0x005A0590
    }
    c.eax = 0u;  // 005A058E xor eax, eax
loc_005A0590:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005A0590 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 005A0597 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005A05F6;  // 005A059B jnp 0x005A05F6
    if (c.ecx != 0) {  // 005A059F jz 0x005A05A6
        c.ecx = c.ecx + 0x4u;  // 005A05A1 add ecx, 0x04
        goto loc_005A05A8;  // 005A05A4 jmp 0x005A05A8
    }
    c.ecx = 0u;  // 005A05A6 xor ecx, ecx
loc_005A05A8:
    c.edx = R32(c.esp + 0x74u);  // 005A05A8 mov edx, [esp+0x74]
    c.esp = c.esp - 0xCu;  // 005A05AC sub esp, 0x0C
    c.eax = c.esp;  // 005A05AF mov eax, esp
    W32(c.eax, c.edx);  // 005A05B1 mov [eax], edx
    c.edx = R32(c.esp + 0x84u);  // 005A05B3 mov edx, [esp+0x84]
    W32(c.eax + 0x4u, c.edx);  // 005A05BA mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x88u);  // 005A05BD mov edx, [esp+0x88]
    Push(c, c.ecx);  // 005A05C4 push ecx
    W32(c.eax + 0x8u, c.edx);  // 005A05C5 mov [eax+0x08], edx
    c.eax = c.esp;  // 005A05C8 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005A05CA mov [esp+0x30], esp
    Push(c, c.ecx);  // 005A05CE push ecx
    W32(c.eax, c.ebx);  // 005A05CF mov [eax], ebx
    c.ecx = R32(c.ecx);  // 005A05D1 mov ecx, [ecx]
    c.eax = c.esp;  // 005A05D3 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005A05D5 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 005A05D9 mov [eax], ecx
    CallAt(c, 0x0059C580, 0x005A05E0);  // 005A05DB call 0x0059C580
    c.esp = c.esp + 0x14u;  // 005A05E0 add esp, 0x14
    c.ecx = R32(c.esp + 0x60u);  // 005A05E3 mov ecx, [esp+0x60]
    W32(c.fs_base, c.ecx);  // 005A05E7 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 005A05EE pop edi
    c.esi = Pop(c);  // 005A05EF pop esi
    c.ebp = Pop(c);  // 005A05F0 pop ebp
    c.ebx = Pop(c);  // 005A05F1 pop ebx
    c.esp = c.esp + 0x5Cu;  // 005A05F2 add esp, 0x5C
    return Ret(c);  // 005A05F5 ret
loc_005A05F6:
    Push(c, 0x83AB88u);  // 005A05F6 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 005A05FB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005A0604);  // 005A05FF call 0x0011EB50
    Push(c, 0x0u);  // 005A0604 push 0x00
    c.edx = c.esp + 0x78u;  // 005A0606 lea edx, [esp+0x78]
    Push(c, c.edx);  // 005A060A push edx
    c.eax = c.esp + 0x1Cu;  // 005A060B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005A060F push eax
    W32(c.esp + 0x74u, 0x1u);  // 005A0610 mov dword ptr [esp+0x74], 0x01
    CallAt(c, R32(0x9222F0u), 0x005A061E);  // 005A0618 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005A061E add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005A0621 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 005A0625 mov esi, eax
    W32(c.esp + 0x68u, c.edi);  // 005A0627 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005A0630);  // 005A062B call 0x0011D640
    Push(c, 0x8075DCu);  // 005A0630 push 0x8075DC
    c.ecx = c.esp + 0x18u;  // 005A0635 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005A063E);  // 005A0639 call 0x0011EB50
    Push(c, 0x0u);  // 005A063E push 0x00
    Push(c, 0x0u);  // 005A0640 push 0x00
    Push(c, 0x0u);  // 005A0642 push 0x00
    c.ecx = c.esp + 0x20u;  // 005A0644 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005A0648 push ecx
    Push(c, c.esi);  // 005A0649 push esi
    W32(c.esp + 0x7Cu, 0x2u);  // 005A064A mov dword ptr [esp+0x7C], 0x02
    CallAt(c, R32(0x9221DCu), 0x005A0658);  // 005A0652 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005A0658 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005A065B lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005A065F mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005A0668);  // 005A0663 call 0x0011D640
    Push(c, 0xCu);  // 005A0668 push 0x0C
    CallAt(c, R32(0x922928u), 0x005A0670);  // 005A066A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A0670 add esp, 0x04
    if (c.eax == 0) goto loc_005A0689;  // 005A0675 jz 0x005A0689
    W32(c.eax, 0x7F5BA0u);  // 005A0677 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x569CC0u);  // 005A067D mov dword ptr [eax+0x04], 0x569CC0
    W32(c.eax + 0x8u, c.esi);  // 005A0684 mov [eax+0x08], esi
    goto loc_005A068B;  // 005A0687 jmp 0x005A068B
loc_005A0689:
    c.eax = 0u;  // 005A0689 xor eax, eax
loc_005A068B:
    Push(c, 0x0u);  // 005A068B push 0x00
    Push(c, c.eax);  // 005A068D push eax
    Push(c, c.esi);  // 005A068E push esi
    Push(c, 0x0u);  // 005A068F push 0x00
    Push(c, 0x0u);  // 005A0691 push 0x00
    Push(c, 0x0u);  // 005A0693 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A069B);  // 005A0695 call [0x0092216C]
    c.ecx = R32(c.esp + 0x78u);  // 005A069B mov ecx, [esp+0x78]
    c.esp = c.esp + 0x18u;  // 005A069F add esp, 0x18
    c.edi = Pop(c);  // 005A06A2 pop edi
    c.esi = Pop(c);  // 005A06A3 pop esi
    c.ebp = Pop(c);  // 005A06A4 pop ebp
    W32(c.fs_base, c.ecx);  // 005A06A5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005A06AC pop ebx
    c.esp = c.esp + 0x5Cu;  // 005A06AD add esp, 0x5C
    return Ret(c);  // 005A06B0 ret
}

// BroLvl_libeator_SpawnConvoyVehicles (005AA129): calls the script interface's GScr_GetVehicleNode ("targetname", "convoy_start_"), DynArray_ReserveIntNeg1_PROLOGUE, DynArray_ReserveIntNeg1_PROLOGUE ("enemy"), BroLvl_liberator_SpawnConvoyPlanes, DynArray_ReserveIntNeg1_PROLOGUE ("enemy_notarget"), BroLvl_liberator_SpawnConvoyPlanes, the script interface's Ent_SetInList, the script interface's GScr_SetEntFlag400, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_SetEntFlag400, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_SetEntFlag400, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_SetEntFlag400, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_SetEntFlag400, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_SetEntFlag400, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrString_FromIntB ("convoy_"), the script interface's ScrEnt_SetTargetname, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets to 1 the bytes +0x58, +0x4C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_libeator_SpawnConvoyVehicles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 005AA129 lea esp, [esp]
loc_005AA130:
    Push(c, 0x82DDA8u);  // 005AA130 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005AA135 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005AA13E);  // 005AA139 call 0x0011EB50
    Push(c, c.ebp);  // 005AA13E push ebp
    c.eax = c.esp + 0x20u;  // 005AA13F lea eax, [esp+0x20]
    Push(c, 0x80825Cu);  // 005AA143 push 0x80825C
    Push(c, c.eax);  // 005AA148 push eax
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 005AA149 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011A7D0, 0x005AA153);  // 005AA14E call 0x0011A7D0
    Push(c, c.ebx);  // 005AA153 push ebx
    Push(c, c.ebx);  // 005AA154 push ebx
    c.ecx = c.esp + 0x28u;  // 005AA155 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005AA159 push ecx
    Push(c, c.eax);  // 005AA15A push eax
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 005AA15B mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221D0u), 0x005AA166);  // 005AA160 call [0x009221D0]
    c.edi = c.eax;  // 005AA166 mov edi, eax
    c.eax = R32(c.esp + 0x5Cu);  // 005AA168 mov eax, [esp+0x5C]
    c.esp = c.esp + 0x1Cu;  // 005AA16C add esp, 0x1C
    if (c.ebp >= c.eax) {  // 005AA171 jb 0x005AA184
        c.eax = c.ebp + 0x4u;  // 005AA173 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 005AA176 push eax
        c.ecx = c.ebp + 0x1u;  // 005AA177 lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 005AA17A push ecx
        c.ecx = c.esp + 0x40u;  // 005AA17B lea ecx, [esp+0x40]
        CallAt(c, 0x0045C4A0, 0x005AA184);  // 005AA17F call 0x0045C4A0
    }
    c.edx = R32(c.esp + 0x38u);  // 005AA184 mov edx, [esp+0x38]
    c.esi = c.edx + c.ebp * 4;  // 005AA188 lea esi, [edx+ebp*4]
    c.eax = c.esi;  // 005AA18B mov eax, esi
    c.ecx = c.esp + 0x1Cu;  // 005AA18D lea ecx, [esp+0x1C]
    W32(c.eax, c.edi);  // 005AA191 mov [eax], edi
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005AA193 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x005AA19D);  // 005AA198 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005AA19D lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005AA1A1 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x005AA1AA);  // 005AA1A5 call 0x0011D640
    ua = c.ebp; ub = 0xCu;
    c.eax = R32(0x921E54u);  // 005AA1AD mov eax, [0x00921E54]
    if (ua == ub) goto loc_005AA22B;  // 005AA1B2 jz 0x005AA22B
    if (c.eax != c.ebx) {  // 005AA1B6 jz 0x005AA1BD
        c.edi = c.eax + 0x4u;  // 005AA1B8 lea edi, [eax+0x04]
        goto loc_005AA1BF;  // 005AA1BB jmp 0x005AA1BF
    }
    c.edi = 0u;  // 005AA1BD xor edi, edi
loc_005AA1BF:
    Push(c, c.ecx);  // 005AA1BF push ecx
    c.ecx = c.esp;  // 005AA1C0 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005AA1C2 mov [esp+0x2C], esp
    Push(c, 0x82DCBCu);  // 005AA1C6 push 0x82DCBC
    CallAt(c, 0x0011EB50, 0x005AA1D0);  // 005AA1CB call 0x0011EB50
    Push(c, c.ecx);  // 005AA1D0 push ecx
    c.eax = c.esp;  // 005AA1D1 mov eax, esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 005AA1D3 mov byte ptr [eax], bl
    ua = c.ebp; ub = R32(c.esp + 0x48u);
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 005AA1D9 mov byte ptr [esp+0x54], 0x03
    W32(c.esp + 0x34u, c.esp);  // 005AA1DE mov [esp+0x34], esp
    if (ua >= ub) {  // 005AA1E2 jb 0x005AA1FC
        c.eax = c.ebp + 0x4u;  // 005AA1E4 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 005AA1E7 push eax
        c.ecx = c.ebp + 0x1u;  // 005AA1E8 lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 005AA1EB push ecx
        c.ecx = c.esp + 0x48u;  // 005AA1EC lea ecx, [esp+0x48]
        CallAt(c, 0x0045C4A0, 0x005AA1F5);  // 005AA1F0 call 0x0045C4A0
        c.edx = R32(c.esp + 0x40u);  // 005AA1F5 mov edx, [esp+0x40]
        c.esi = c.edx + c.ebp * 4;  // 005AA1F9 lea esi, [edx+ebp*4]
    }
    c.eax = R32(c.esi);  // 005AA1FC mov eax, [esi]
    Push(c, c.eax);  // 005AA1FE push eax
    Push(c, c.ecx);  // 005AA1FF push ecx
    c.eax = c.esp;  // 005AA200 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005AA202 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 005AA206 push ecx
    W32(c.eax, c.ebx);  // 005AA207 mov [eax], ebx
    c.ecx = R32(c.edi);  // 005AA209 mov ecx, [edi]
    c.eax = c.esp;  // 005AA20B mov eax, esp
    c.edx = c.esp + 0x44u;  // 005AA20D lea edx, [esp+0x44]
    W32(c.esp + 0x40u, c.esp);  // 005AA211 mov [esp+0x40], esp
    Push(c, c.edx);  // 005AA215 push edx
    W32(c.eax, c.ecx);  // 005AA216 mov [eax], ecx
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 005AA218 mov byte ptr [esp+0x64], bl
    CallAt(c, 0x005A06C0, 0x005AA221);  // 005AA21C call 0x005A06C0
    c.esi = R32(c.eax);  // 005AA221 mov esi, [eax]
    c.esp = c.esp + 0x18u;  // 005AA223 add esp, 0x18
    goto loc_005AA3CC;  // 005AA226 jmp 0x005AA3CC
loc_005AA22B:
    if (c.eax != c.ebx) {  // 005AA22D jz 0x005AA234
        c.esi = c.eax + 0x4u;  // 005AA22F lea esi, [eax+0x04]
        goto loc_005AA236;  // 005AA232 jmp 0x005AA236
    }
    c.esi = 0u;  // 005AA234 xor esi, esi
loc_005AA236:
    Push(c, c.ecx);  // 005AA236 push ecx
    c.ecx = c.esp;  // 005AA237 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 005AA239 mov [esp+0x30], esp
    Push(c, 0x80823Cu);  // 005AA23D push 0x80823C
    CallAt(c, 0x0011EB50, 0x005AA247);  // 005AA242 call 0x0011EB50
    Push(c, c.ecx);  // 005AA247 push ecx
    c.eax = c.esp;  // 005AA248 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 005AA24A mov byte ptr [eax], 0x01
    ua = R32(c.esp + 0x48u); ub = 0xCu;
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 005AA252 mov byte ptr [esp+0x54], 0x04
    W32(c.esp + 0x30u, c.esp);  // 005AA257 mov [esp+0x30], esp
    if (ua <= ub) {  // 005AA25B jnbe 0x005AA26A
        Push(c, 0x10u);  // 005AA25D push 0x10
        Push(c, 0xDu);  // 005AA25F push 0x0D
        c.ecx = c.esp + 0x48u;  // 005AA261 lea ecx, [esp+0x48]
        CallAt(c, 0x0045C4A0, 0x005AA26A);  // 005AA265 call 0x0045C4A0
    }
    c.eax = R32(c.esp + 0x40u);  // 005AA26A mov eax, [esp+0x40]
    c.eax = c.eax + 0x30u;  // 005AA26E add eax, 0x30
    c.eax = R32(c.eax);  // 005AA271 mov eax, [eax]
    Push(c, c.eax);  // 005AA273 push eax
    Push(c, c.ecx);  // 005AA274 push ecx
    c.eax = c.esp;  // 005AA275 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005AA277 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 005AA27B push ecx
    W32(c.eax, c.ebx);  // 005AA27C mov [eax], ebx
    c.ecx = R32(c.esi);  // 005AA27E mov ecx, [esi]
    c.eax = c.esp;  // 005AA280 mov eax, esp
    c.edx = c.esp + 0x48u;  // 005AA282 lea edx, [esp+0x48]
    W32(c.esp + 0x40u, c.esp);  // 005AA286 mov [esp+0x40], esp
    Push(c, c.edx);  // 005AA28A push edx
    W32(c.eax, c.ecx);  // 005AA28B mov [eax], ecx
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 005AA28D mov byte ptr [esp+0x64], bl
    CallAt(c, 0x005A06C0, 0x005AA296);  // 005AA291 call 0x005A06C0
    c.esi = R32(c.eax);  // 005AA296 mov esi, [eax]
    Push(c, c.ebx);  // 005AA298 push ebx
    Push(c, c.esi);  // 005AA299 push esi
    CallAt(c, R32(0x922560u), 0x005AA2A0);  // 005AA29A call [0x00922560]
    Push(c, c.esi);  // 005AA2A0 push esi
    CallAt(c, R32(0x922568u), 0x005AA2A7);  // 005AA2A1 call [0x00922568]
    Push(c, c.esi);  // 005AA2A7 push esi
    CallAt(c, 0x0011DB20, 0x005AA2AD);  // 005AA2A8 call 0x0011DB20
    c.edi = c.eax;  // 005AA2AD mov edi, eax
    c.esp = c.esp + 0x28u;  // 005AA2AF add esp, 0x28
    if (c.edi == c.ebx) {  // 005AA2B4 jnz 0x005AA2BB
        c.edi = 0x922E94u;  // 005AA2B6 mov edi, 0x922E94
    }
    Push(c, 0x36B205u);  // 005AA2BB push 0x36B205
    c.ecx = c.edi;  // 005AA2C0 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AA2C7);  // 005AA2C2 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AA2C9 jnz 0x005AA2D8
        Push(c, c.ebx);  // 005AA2CB push ebx
        Push(c, 0x36B205u);  // 005AA2CC push 0x36B205
        c.ecx = c.edi;  // 005AA2D1 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AA2D8);  // 005AA2D3 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 005AA2D8 mov eax, [eax]
    Push(c, c.eax);  // 005AA2DA push eax
    CallAt(c, R32(0x922568u), 0x005AA2E1);  // 005AA2DB call [0x00922568]
    Push(c, c.esi);  // 005AA2E1 push esi
    CallAt(c, 0x0011DB20, 0x005AA2E7);  // 005AA2E2 call 0x0011DB20
    c.edi = c.eax;  // 005AA2E7 mov edi, eax
    c.esp = c.esp + 0x8u;  // 005AA2E9 add esp, 0x08
    if (c.edi == c.ebx) {  // 005AA2EE jnz 0x005AA2F5
        c.edi = 0x922E94u;  // 005AA2F0 mov edi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 005AA2F5 push 0x6FA29A7
    c.ecx = c.edi;  // 005AA2FA mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AA301);  // 005AA2FC call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AA303 jnz 0x005AA312
        Push(c, c.ebx);  // 005AA305 push ebx
        Push(c, 0x6FA29A7u);  // 005AA306 push 0x6FA29A7
        c.ecx = c.edi;  // 005AA30B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AA312);  // 005AA30D call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 005AA312 mov eax, [eax]
    Push(c, c.eax);  // 005AA314 push eax
    CallAt(c, R32(0x922568u), 0x005AA31B);  // 005AA315 call [0x00922568]
    Push(c, c.esi);  // 005AA31B push esi
    CallAt(c, 0x0011DB20, 0x005AA321);  // 005AA31C call 0x0011DB20
    c.edi = c.eax;  // 005AA321 mov edi, eax
    c.esp = c.esp + 0x8u;  // 005AA323 add esp, 0x08
    if (c.edi == c.ebx) {  // 005AA328 jnz 0x005AA32F
        c.edi = 0x922E94u;  // 005AA32A mov edi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 005AA32F push 0x71A29A7
    c.ecx = c.edi;  // 005AA334 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AA33B);  // 005AA336 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AA33D jnz 0x005AA34C
        Push(c, c.ebx);  // 005AA33F push ebx
        Push(c, 0x71A29A7u);  // 005AA340 push 0x71A29A7
        c.ecx = c.edi;  // 005AA345 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AA34C);  // 005AA347 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 005AA34C mov eax, [eax]
    Push(c, c.eax);  // 005AA34E push eax
    CallAt(c, R32(0x922568u), 0x005AA355);  // 005AA34F call [0x00922568]
    Push(c, c.esi);  // 005AA355 push esi
    CallAt(c, 0x0011DB20, 0x005AA35B);  // 005AA356 call 0x0011DB20
    c.edi = c.eax;  // 005AA35B mov edi, eax
    c.esp = c.esp + 0x8u;  // 005AA35D add esp, 0x08
    if (c.edi == c.ebx) {  // 005AA362 jnz 0x005AA369
        c.edi = 0x922E94u;  // 005AA364 mov edi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 005AA369 push 0x3B894C
    c.ecx = c.edi;  // 005AA36E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AA375);  // 005AA370 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AA377 jnz 0x005AA386
        Push(c, c.ebx);  // 005AA379 push ebx
        Push(c, 0x3B894Cu);  // 005AA37A push 0x3B894C
        c.ecx = c.edi;  // 005AA37F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AA386);  // 005AA381 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 005AA386 mov eax, [eax]
    Push(c, c.eax);  // 005AA388 push eax
    CallAt(c, R32(0x922568u), 0x005AA38F);  // 005AA389 call [0x00922568]
    Push(c, c.esi);  // 005AA38F push esi
    CallAt(c, 0x0011DB20, 0x005AA395);  // 005AA390 call 0x0011DB20
    c.edi = c.eax;  // 005AA395 mov edi, eax
    c.esp = c.esp + 0x8u;  // 005AA397 add esp, 0x08
    if (c.edi == c.ebx) {  // 005AA39C jnz 0x005AA3A3
        c.edi = 0x922E94u;  // 005AA39E mov edi, 0x922E94
    }
    Push(c, 0xAF656855u);  // 005AA3A3 push 0xAF656855
    c.ecx = c.edi;  // 005AA3A8 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005AA3AF);  // 005AA3AA call 0x0011DB70
    if (c.eax == c.ebx) {  // 005AA3B1 jnz 0x005AA3C0
        Push(c, c.ebx);  // 005AA3B3 push ebx
        Push(c, 0xAF656855u);  // 005AA3B4 push 0xAF656855
        c.ecx = c.edi;  // 005AA3B9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005AA3C0);  // 005AA3BB call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 005AA3C0 mov eax, [eax]
    Push(c, c.eax);  // 005AA3C2 push eax
    CallAt(c, R32(0x922568u), 0x005AA3C9);  // 005AA3C3 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 005AA3C9 add esp, 0x04
loc_005AA3CC:
    c.eax = R32(0x921E54u);  // 005AA3CC mov eax, [0x00921E54]
    if (c.eax != c.ebx) {  // 005AA3D3 jz 0x005AA3DA
        c.eax = c.eax + 0x4u;  // 005AA3D5 add eax, 0x04
        goto loc_005AA3DC;  // 005AA3D8 jmp 0x005AA3DC
    }
    c.eax = 0u;  // 005AA3DA xor eax, eax
loc_005AA3DC:
    c.edi = R32(c.eax);  // 005AA3DC mov edi, [eax]
    Push(c, 0x10u);  // 005AA3DE push 0x10
    CallAt(c, R32(0x922928u), 0x005AA3E6);  // 005AA3E0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AA3E6 add esp, 0x04
    if (c.eax != c.ebx) {  // 005AA3EB jz 0x005AA402
        W32(c.eax, 0x7F4A28u);  // 005AA3ED mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x568E60u);  // 005AA3F3 mov dword ptr [eax+0x04], 0x568E60
        W32(c.eax + 0x8u, c.edi);  // 005AA3FA mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005AA3FD mov [eax+0x0C], esi
        goto loc_005AA404;  // 005AA400 jmp 0x005AA404
    }
    c.eax = 0u;  // 005AA402 xor eax, eax
loc_005AA404:
    Push(c, c.ebx);  // 005AA404 push ebx
    Push(c, c.eax);  // 005AA405 push eax
    Push(c, c.edi);  // 005AA406 push edi
    Push(c, c.ebx);  // 005AA407 push ebx
    Push(c, c.ebx);  // 005AA408 push ebx
    Push(c, c.ebx);  // 005AA409 push ebx
    CallAt(c, R32(0x92216Cu), 0x005AA410);  // 005AA40A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005AA410 add esp, 0x18
    Push(c, 0x808254u);  // 005AA413 push 0x808254
    c.ecx = c.esp + 0x1Cu;  // 005AA418 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005AA421);  // 005AA41C call 0x0011EB50
    Push(c, c.ebp);  // 005AA421 push ebp
    c.ecx = c.esp + 0x28u;  // 005AA422 lea ecx, [esp+0x28]
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 005AA426 mov byte ptr [esp+0x50], 0x05
    CallAt(c, 0x0011DF90, 0x005AA430);  // 005AA42B call 0x0011DF90
    Push(c, c.eax);  // 005AA430 push eax
    c.eax = c.esp + 0x1Cu;  // 005AA431 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005AA435 push eax
    c.ecx = c.esp + 0x28u;  // 005AA436 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005AA43A push ecx
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 005AA43B mov byte ptr [esp+0x58], 0x06
    CallAt(c, 0x0011E340, 0x005AA445);  // 005AA440 call 0x0011E340
    c.esp = c.esp + 0x8u;  // 005AA445 add esp, 0x08
    c.ecx = c.esp;  // 005AA448 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 005AA44A mov [esp+0x30], esp
    Push(c, c.eax);  // 005AA44E push eax
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 005AA44F mov byte ptr [esp+0x54], 0x07
    CallAt(c, 0x0011D5E0, 0x005AA459);  // 005AA454 call 0x0011D5E0
    Push(c, c.esi);  // 005AA459 push esi
    CallAt(c, R32(0x922B54u), 0x005AA460);  // 005AA45A call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005AA460 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 005AA463 lea ecx, [esp+0x20]
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 005AA467 mov byte ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011D640, 0x005AA471);  // 005AA46C call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 005AA471 lea ecx, [esp+0x24]
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 005AA475 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011D640, 0x005AA47F);  // 005AA47A call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005AA47F lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005AA483 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x005AA48C);  // 005AA487 call 0x0011D640
    if (c.ebp == 0x1u) goto loc_005AA4A4;  // 005AA48F jz 0x005AA4A4
    if (c.ebp == 0x2u) goto loc_005AA4A4;  // 005AA494 jz 0x005AA4A4
    if (c.ebp == 0x5u) goto loc_005AA4A4;  // 005AA499 jz 0x005AA4A4
    if (c.ebp != 0x9u) goto loc_005AA52F;  // 005AA49E jnz 0x005AA52F
loc_005AA4A4:
    Push(c, 0x10u);  // 005AA4A4 push 0x10
    CallAt(c, R32(0x922928u), 0x005AA4AC);  // 005AA4A6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AA4AC add esp, 0x04
    if (c.eax != c.ebx) {  // 005AA4B1 jz 0x005AA4CC
        c.edx = R32(c.esp + 0x10u);  // 005AA4B3 mov edx, [esp+0x10]
        W32(c.eax, 0x7F4A1Cu);  // 005AA4B7 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x568EC0u);  // 005AA4BD mov dword ptr [eax+0x04], 0x568EC0
        W32(c.eax + 0x8u, c.esi);  // 005AA4C4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 005AA4C7 mov [eax+0x0C], edx
        goto loc_005AA4CE;  // 005AA4CA jmp 0x005AA4CE
    }
    c.eax = 0u;  // 005AA4CC xor eax, eax
loc_005AA4CE:
    Push(c, c.ebx);  // 005AA4CE push ebx
    Push(c, c.eax);  // 005AA4CF push eax
    Push(c, c.esi);  // 005AA4D0 push esi
    Push(c, c.ebx);  // 005AA4D1 push ebx
    Push(c, c.ebx);  // 005AA4D2 push ebx
    Push(c, c.ebx);  // 005AA4D3 push ebx
    CallAt(c, R32(0x92216Cu), 0x005AA4DA);  // 005AA4D4 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005AA4DA mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 005AA4DF mov cl, byte ptr [eax+0xB68]
    c.esp = c.esp + 0x18u;  // 005AA4E5 add esp, 0x18
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_005AA52B;  // 005AA4EA jz 0x005AA52B
    c.edi = R32(c.eax + 0x4u);  // 005AA4EC mov edi, [eax+0x04]
    Push(c, 0x14u);  // 005AA4EF push 0x14
    CallAt(c, R32(0x922928u), 0x005AA4F7);  // 005AA4F1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AA4F7 add esp, 0x04
    if (c.eax != c.ebx) {  // 005AA4FC jz 0x005AA51A
        c.ecx = R32(c.esp + 0x10u);  // 005AA4FE mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4AF4u);  // 005AA502 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, 0x568E50u);  // 005AA508 mov dword ptr [eax+0x04], 0x568E50
        W32(c.eax + 0x8u, c.edi);  // 005AA50F mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005AA512 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ecx);  // 005AA515 mov [eax+0x10], ecx
        goto loc_005AA51C;  // 005AA518 jmp 0x005AA51C
    }
    c.eax = 0u;  // 005AA51A xor eax, eax
loc_005AA51C:
    Push(c, c.ebx);  // 005AA51C push ebx
    Push(c, c.eax);  // 005AA51D push eax
    Push(c, c.edi);  // 005AA51E push edi
    Push(c, c.ebx);  // 005AA51F push ebx
    Push(c, c.ebx);  // 005AA520 push ebx
    Push(c, c.ebx);  // 005AA521 push ebx
    CallAt(c, R32(0x92216Cu), 0x005AA528);  // 005AA522 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005AA528 add esp, 0x18
loc_005AA52B:
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 005AA52B inc [esp+0x10]
loc_005AA52F:
    c.ebp = c.ebp + 1u;  // 005AA52F inc ebp
    c.eax = 0u;  // 005AA530 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(0xDu)) ? 1u : 0u);  // 005AA535 setl al
    if (c.eax != c.ebx) goto loc_005AA130;  // 005AA53A jnz 0x005AA130
    c.eax = R32(c.esp + 0x38u);  // 005AA540 mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 005AA546 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 005AA54E jz 0x005AA559
        Push(c, c.eax);  // 005AA550 push eax
        CallAt(c, 0x002F5E10, 0x005AA556);  // 005AA551 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005AA556 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 005AA559 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 005AA55D pop edi
    c.esi = Pop(c);  // 005AA55E pop esi
    c.ebp = Pop(c);  // 005AA55F pop ebp
    W32(c.fs_base, c.ecx);  // 005AA560 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005AA567 pop ebx
    c.esp = c.esp + 0x40u;  // 005AA568 add esp, 0x40
    return Ret(c);  // 005AA56B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0056F110) { decomp::BroLvl_liberator_FighterSmokeTrail(ctx); }
DECOMP_FUNC(00570460) { decomp::BroLvl_libeator_FighterGunsSmokeTrail(ctx); }
DECOMP_FUNC(00570940) { decomp::BroLvl_liberator_CreateMe109WingTurrets(ctx); }
DECOMP_FUNC(005711A0) { decomp::BroLvl_libeator_SetKeyTableEntries(ctx); }
DECOMP_FUNC(00572A80) { decomp::BroLvl_liberator_CreateFighterWingTurrets(ctx); }
DECOMP_FUNC(005A00A0) { decomp::BroLvl_libeator_BombImpactDebugPrint(ctx); }
DECOMP_FUNC(005AA129) { decomp::BroLvl_libeator_SpawnConvoyVehicles(ctx); }
