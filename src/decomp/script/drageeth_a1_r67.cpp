// script / DRAGEETH mission section, agent 1 round 67: drageeth functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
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

// BroLvl_drageeth_Event3MgHideTrigger (007A2F60): the event3_mg_hidetrigger entities read (Scr_GetArgStrings) and a thread started on each (0x922928, 0x92216C) (the same code as BroLvl_prologue_Event3MgHideTrigger, 0x0042D1A0, of PROLOGUE)
void BroLvl_drageeth_Event3MgHideTrigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007A2F60 push 0xFFFFFFFF
    Push(c, 0x36AC90u);  // 007A2F62 push 0x36AC90
    c.eax = R32(c.fs_base);  // 007A2F67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A2F6D push eax
    W32(c.fs_base, c.esp);  // 007A2F6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 007A2F75 sub esp, 0x10
    Push(c, c.ebx);  // 007A2F78 push ebx
    c.ebx = 0u;  // 007A2F79 xor ebx, ebx
    Push(c, c.esi);  // 007A2F7B push esi
    W32(c.esp + 0xCu, c.ebx);  // 007A2F7C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 007A2F80 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 007A2F84 mov [esp+0x14], ebx
    Push(c, 0x8128DCu);  // 007A2F88 push 0x8128DC
    c.ecx = c.esp + 0xCu;  // 007A2F8D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 007A2F91 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x007A2F9A);  // 007A2F95 call 0x0011EB50
    Push(c, c.ebx);  // 007A2F9A push ebx
    c.ecx = c.esp + 0x10u;  // 007A2F9B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007A2F9F push ecx
    c.eax = 0xD786B4Cu;  // 007A2FA0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 007A2FA5 push eax
    c.edx = c.esp + 0x14u;  // 007A2FA6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A2FAA push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 007A2FAB mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x007A2FB5);  // 007A2FB0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 007A2FB5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 007A2FB8 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 007A2FBC mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x007A2FC5);  // 007A2FC0 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 007A2FC5 mov ecx, [esp+0x14]
    c.eax = 0u;  // 007A2FC9 xor eax, eax
    c.esi = 0u;  // 007A2FCB xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 007A2FCF setnle al
    if (c.eax == c.ebx) goto loc_007A3041;  // 007A2FD4 jz 0x007A3041
    Push(c, c.edi);  // 007A2FD6 push edi
loc_007A2FD7:
    if (c.esi < c.ecx) {  // 007A2FD9 jnb 0x007A2FE4
        c.eax = R32(c.esp + 0x10u);  // 007A2FDB mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 007A2FDF lea eax, [eax+esi*4]
        goto loc_007A2FFC;  // 007A2FE2 jmp 0x007A2FFC
    }
    c.eax = c.esi + 0x1u;  // 007A2FE4 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 007A2FE7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 007A2FEA push ecx
    Push(c, c.eax);  // 007A2FEB push eax
    c.ecx = c.esp + 0x18u;  // 007A2FEC lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x007A2FF5);  // 007A2FF0 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 007A2FF5 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 007A2FF9 lea eax, [edx+esi*4]
loc_007A2FFC:
    c.edi = R32(c.eax);  // 007A2FFC mov edi, [eax]
    Push(c, 0xCu);  // 007A2FFE push 0x0C
    CallAt(c, R32(0x922928u), 0x007A3006);  // 007A3000 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A3006 add esp, 0x04
    if (c.eax != c.ebx) {  // 007A300B jz 0x007A301F
        W32(c.eax, 0x7F5BA0u);  // 007A300D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7A1D80u);  // 007A3013 mov dword ptr [eax+0x04], 0x7A1D80
        W32(c.eax + 0x8u, c.edi);  // 007A301A mov [eax+0x08], edi
        goto loc_007A3021;  // 007A301D jmp 0x007A3021
    }
    c.eax = 0u;  // 007A301F xor eax, eax
loc_007A3021:
    Push(c, c.ebx);  // 007A3021 push ebx
    Push(c, c.eax);  // 007A3022 push eax
    Push(c, c.edi);  // 007A3023 push edi
    Push(c, c.ebx);  // 007A3024 push ebx
    Push(c, c.ebx);  // 007A3025 push ebx
    Push(c, c.ebx);  // 007A3026 push ebx
    CallAt(c, R32(0x92216Cu), 0x007A302D);  // 007A3027 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 007A302D mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 007A3031 add esp, 0x18
    c.esi = c.esi + 1u;  // 007A3034 inc esi
    c.eax = 0u;  // 007A3035 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 007A3039 setl al
    if (c.eax != c.ebx) goto loc_007A2FD7;  // 007A303E jnz 0x007A2FD7
    c.edi = Pop(c);  // 007A3040 pop edi
loc_007A3041:
    c.eax = R32(c.esp + 0xCu);  // 007A3041 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 007A3045 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 007A3048 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 007A3050 pop ebx
    if (ua != ub) {  // 007A3051 jz 0x007A305C
        Push(c, c.eax);  // 007A3053 push eax
        CallAt(c, 0x002F5E10, 0x007A3059);  // 007A3054 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007A3059 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 007A305C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 007A3060 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 007A3067 add esp, 0x1C
    return Ret(c);  // 007A306A ret
}

// BroLvl_drageeth_FlakGunCrew (007A3070): the texts tunisia_flakgun::GuyDeath, tunisia_flakgun::GuyPain; calls ScrHandle_GetString2B48, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, Scr_HashName, ScrField_0032BC4B_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, BroScr_PutGunInHand, Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThread_ent_ent_PROLOGUE, Scr_Free; the script interface's 0x922214, 0x922520, 0x9221BC, 0x922E0C, 0x922D94, 0x922C8C, 0x922D14; a loop; an SEH frame (the same code as BroLvl_tunisia_FlakGunCrew, 0x004DC0A0, of TUNISIA)
void BroLvl_drageeth_FlakGunCrew(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 007A3070 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007A3076 push 0xFFFFFFFF
    Push(c, 0x36ACAAu);  // 007A3078 push 0x36ACAA
    Push(c, c.eax);  // 007A307D push eax
    W32(c.fs_base, c.esp);  // 007A307E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 007A3085 sub esp, 0x1C
    Push(c, c.ebx);  // 007A3088 push ebx
    Push(c, c.ebp);  // 007A3089 push ebp
    c.ebp = R32(c.esp + 0x34u);  // 007A308A mov ebp, [esp+0x34]
    Push(c, c.esi);  // 007A308E push esi
    Push(c, c.edi);  // 007A308F push edi
    Push(c, c.ebp);  // 007A3090 push ebp
    CallAt(c, R32(0x922214u), 0x007A3097);  // 007A3091 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007A3097 add esp, 0x04
    if (c.eax == 0) goto loc_007A32DD;  // 007A309C jz 0x007A32DD
    c.eax = c.esp + 0x10u;  // 007A30A2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A30A6 push eax
    c.ecx = c.esp + 0x40u;  // 007A30A7 lea ecx, [esp+0x40]
    CallAt(c, 0x00119E50, 0x007A30B0);  // 007A30AB call 0x00119E50
    c.ecx = R32(c.eax);  // 007A30B0 mov ecx, [eax]
    c.esi = 0u;  // 007A30B2 xor esi, esi
    ua = c.ecx; ub = c.esi;
    c.ecx = c.esp + 0x10u;  // 007A30B6 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 007A30BA setz bl
    CallAt(c, 0x0011D640, 0x007A30C2);  // 007A30BD call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_007A32DD;  // 007A30C4 jnz 0x007A32DD
    W32(c.esp + 0x20u, c.esi);  // 007A30CA mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 007A30CE mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 007A30D2 mov [esp+0x28], esi
    c.ecx = c.esp + 0x10u;  // 007A30D6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007A30DA push ecx
    c.ecx = c.esp + 0x40u;  // 007A30DB lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.esi);  // 007A30DF mov [esp+0x38], esi
    CallAt(c, 0x00119E50, 0x007A30E8);  // 007A30E3 call 0x00119E50
    Push(c, c.esi);  // 007A30E8 push esi
    c.edx = c.esp + 0x24u;  // 007A30E9 lea edx, [esp+0x24]
    Push(c, c.edx);  // 007A30ED push edx
    c.ecx = 0xD786B4Cu;  // 007A30EE mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 007A30F3 push ecx
    Push(c, c.eax);  // 007A30F4 push eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 007A30F5 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x007A30FF);  // 007A30FA call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 007A30FF add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 007A3102 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 007A3106 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x007A310F);  // 007A310A call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 007A310F mov ecx, [esp+0x28]
    c.edi = 0u;  // 007A3113 xor edi, edi
    c.eax = 0u;  // 007A3115 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 007A3119 setnle al
    W32(c.esp + 0x10u, c.edi);  // 007A311C mov [esp+0x10], edi
    if (c.eax == c.esi) goto loc_007A32C4;  // 007A3122 jz 0x007A32C4
loc_007A3128:
    c.eax = 0u;  // 007A3128 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(0x2u)) ? 1u : 0u);  // 007A312D setnle al
    if (c.eax != c.esi) goto loc_007A32AA;  // 007A3132 jnz 0x007A32AA
    if (c.edi >= c.ecx) {  // 007A313A jb 0x007A314D
        c.ecx = c.edi + 0x4u;  // 007A313C lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 007A313F push ecx
        c.edx = c.edi + 0x1u;  // 007A3140 lea edx, [edi+0x01]
        Push(c, c.edx);  // 007A3143 push edx
        c.ecx = c.esp + 0x28u;  // 007A3144 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x007A314D);  // 007A3148 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x20u);  // 007A314D mov eax, [esp+0x20]
    c.ebx = c.edi * 4;  // 007A3151 lea ebx, [edi*4]
    c.eax = c.eax + c.ebx;  // 007A3158 add eax, ebx
    c.eax = R32(c.eax);  // 007A315A mov eax, [eax]
    Push(c, c.esi);  // 007A315C push esi
    Push(c, c.eax);  // 007A315D push eax
    CallAt(c, R32(0x922520u), 0x007A3164);  // 007A315E call [0x00922520]
    c.esi = c.eax;  // 007A3164 mov esi, eax
    Push(c, c.esi);  // 007A3166 push esi
    CallAt(c, R32(0x922214u), 0x007A316D);  // 007A3167 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 007A316D add esp, 0x0C
    if (c.eax == 0) goto loc_007A32AA;  // 007A3172 jz 0x007A32AA
    c.eax = R32(c.esp + 0x40u);  // 007A3178 mov eax, [esp+0x40]
    if (c.eax != R32(0x922EB4u)) {  // 007A3182 jz 0x007A3194
        Push(c, c.eax);  // 007A3184 push eax
        Push(c, 0x6730AE8u);  // 007A3185 push 0x6730AE8
        Push(c, c.esi);  // 007A318A push esi
        CallAt(c, R32(0x9221BCu), 0x007A3191);  // 007A318B call [0x009221BC]
        c.esp = c.esp + 0xCu;  // 007A3191 add esp, 0x0C
    }
    c.ecx = c.esp + 0x14u;  // 007A3194 lea ecx, [esp+0x14]
    Push(c, 0x82324Cu);  // 007A3198 push 0x82324C
    Push(c, c.ecx);  // 007A319D push ecx
    CallAt(c, 0x0011D890, 0x007A31A3);  // 007A319E call 0x0011D890
    c.eax = R32(c.eax);  // 007A31A3 mov eax, [eax]
    Push(c, c.eax);  // 007A31A5 push eax
    Push(c, 0x6730AE8u);  // 007A31A6 push 0x6730AE8
    Push(c, c.esi);  // 007A31AB push esi
    CallAt(c, R32(0x9221BCu), 0x007A31B2);  // 007A31AC call [0x009221BC]
    c.edx = c.esp + 0x2Cu;  // 007A31B2 lea edx, [esp+0x2C]
    Push(c, 0x82322Cu);  // 007A31B6 push 0x82322C
    Push(c, c.edx);  // 007A31BB push edx
    CallAt(c, 0x0011D890, 0x007A31C1);  // 007A31BC call 0x0011D890
    c.eax = R32(c.eax);  // 007A31C1 mov eax, [eax]
    Push(c, c.eax);  // 007A31C3 push eax
    Push(c, 0xCE270885u);  // 007A31C4 push 0xCE270885
    Push(c, c.esi);  // 007A31C9 push esi
    CallAt(c, R32(0x9221BCu), 0x007A31D0);  // 007A31CA call [0x009221BC]
    c.esp = c.esp + 0x24u;  // 007A31D0 add esp, 0x24
    c.eax = c.esp;  // 007A31D3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007A31D5 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 007A31D9 mov [eax], esi
    CallAt(c, 0x007928A0, 0x007A31E0);  // 007A31DB call 0x007928A0
    Push(c, 0x1u);  // 007A31E0 push 0x01
    Push(c, c.esi);  // 007A31E2 push esi
    W32(c.eax, c.ebp);  // 007A31E3 mov [eax], ebp
    CallAt(c, R32(0x922E0Cu), 0x007A31EB);  // 007A31E5 call [0x00922E0C]
    Push(c, 0x0u);  // 007A31EB push 0x00
    Push(c, c.esi);  // 007A31ED push esi
    CallAt(c, R32(0x922D94u), 0x007A31F4);  // 007A31EE call [0x00922D94]
    Push(c, 0x47800000u);  // 007A31F4 push 0x47800000
    Push(c, c.esi);  // 007A31F9 push esi
    CallAt(c, R32(0x922C8Cu), 0x007A3200);  // 007A31FA call [0x00922C8C]
    Push(c, 0x1u);  // 007A3200 push 0x01
    Push(c, c.esi);  // 007A3202 push esi
    CallAt(c, R32(0x922D14u), 0x007A3209);  // 007A3203 call [0x00922D14]
    Push(c, c.ebp);  // 007A3209 push ebp
    CallAt(c, 0x0011DB20, 0x007A320F);  // 007A320A call 0x0011DB20
    c.esp = c.esp + 0x28u;  // 007A320F add esp, 0x28
    if (c.eax == 0) {  // 007A3214 jnz 0x007A321B
        c.eax = 0x922E94u;  // 007A3216 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 007A321B push 0x5E241A2A
    c.ecx = c.eax;  // 007A3220 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007A3227);  // 007A3222 call 0x0045CD50
    c.ebp = c.eax;  // 007A3227 mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 007A322C jb 0x007A323D
        c.eax = c.edi + 0x4u;  // 007A322E lea eax, [edi+0x04]
        Push(c, c.eax);  // 007A3231 push eax
        c.ecx = c.edi + 0x1u;  // 007A3232 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 007A3235 push ecx
        c.ecx = c.ebp;  // 007A3236 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x007A323D);  // 007A3238 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 007A323D mov eax, [ebp]
    c.eax = c.eax + c.ebx;  // 007A3240 add eax, ebx
    W32(c.eax, c.esi);  // 007A3242 mov [eax], esi
    c.eax = 0x36B1A5u;  // 007A3244 mov eax, 0x36B1A5
    Push(c, c.eax);  // 007A3249 push eax
    Push(c, c.ecx);  // 007A324A push ecx
    c.eax = c.esp;  // 007A324B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007A324D mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 007A3251 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x007A3258);  // 007A3253 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 007A3258 add esp, 0x08
    c.edx = c.esp + 0x10u;  // 007A325B lea edx, [esp+0x10]
    Push(c, c.edx);  // 007A325F push edx
    c.eax = c.esp + 0x40u;  // 007A3260 lea eax, [esp+0x40]
    Push(c, c.eax);  // 007A3264 push eax
    Push(c, c.ecx);  // 007A3265 push ecx
    c.eax = c.esp;  // 007A3266 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 007A3268 mov [esp+0x28], esp
    Push(c, 0x7A2520u);  // 007A326C push 0x7A2520
    Push(c, 0x0u);  // 007A3271 push 0x00
    Push(c, 0x0u);  // 007A3273 push 0x00
    Push(c, 0x0u);  // 007A3275 push 0x00
    Push(c, 0x0u);  // 007A3277 push 0x00
    W32(c.eax, c.esi);  // 007A3279 mov [eax], esi
    CallAt(c, 0x0045AD90, 0x007A3280);  // 007A327B call 0x0045AD90
    c.esp = c.esp + 0x20u;  // 007A3280 add esp, 0x20
    c.ecx = c.esp + 0x3Cu;  // 007A3283 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 007A3287 push ecx
    Push(c, c.ecx);  // 007A3288 push ecx
    c.eax = c.esp;  // 007A3289 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007A328B mov [esp+0x24], esp
    Push(c, 0x7A2D20u);  // 007A328F push 0x7A2D20
    Push(c, 0x0u);  // 007A3294 push 0x00
    Push(c, 0x0u);  // 007A3296 push 0x00
    Push(c, 0x0u);  // 007A3298 push 0x00
    Push(c, 0x0u);  // 007A329A push 0x00
    W32(c.eax, c.esi);  // 007A329C mov [eax], esi
    CallAt(c, 0x0045A6D0, 0x007A32A3);  // 007A329E call 0x0045A6D0
    c.ebp = R32(c.esp + 0x58u);  // 007A32A3 mov ebp, [esp+0x58]
    c.esp = c.esp + 0x1Cu;  // 007A32A7 add esp, 0x1C
loc_007A32AA:
    c.ecx = R32(c.esp + 0x28u);  // 007A32AA mov ecx, [esp+0x28]
    c.edi = c.edi + 1u;  // 007A32AE inc edi
    c.eax = 0u;  // 007A32AF xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 007A32B3 setl al
    c.esi = 0u;  // 007A32B6 xor esi, esi
    W32(c.esp + 0x10u, c.edi);  // 007A32B8 mov [esp+0x10], edi
    if (c.eax != c.esi) goto loc_007A3128;  // 007A32BE jnz 0x007A3128
loc_007A32C4:
    c.eax = R32(c.esp + 0x20u);  // 007A32C4 mov eax, [esp+0x20]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 007A32CA mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua == ub) goto loc_007A32DD;  // 007A32D2 jz 0x007A32DD
    Push(c, c.eax);  // 007A32D4 push eax
    CallAt(c, 0x002F5E10, 0x007A32DA);  // 007A32D5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 007A32DA add esp, 0x04
loc_007A32DD:
    c.ecx = R32(c.esp + 0x2Cu);  // 007A32DD mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 007A32E1 pop edi
    c.esi = Pop(c);  // 007A32E2 pop esi
    c.ebp = Pop(c);  // 007A32E3 pop ebp
    W32(c.fs_base, c.ecx);  // 007A32E4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007A32EB pop ebx
    c.esp = c.esp + 0x28u;  // 007A32EC add esp, 0x28
    return Ret(c);  // 007A32EF ret
}

// BroLvl_drageeth_FlakGunCrew_Threads (007A32F0): a piece of BroLvl_tunisia_FlakGunCrew (+0x280); the crew threads of BroLvl_tunisia_FlakGunCrew; calls ScrField_5E241A2A_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThread_ent_ent_hash_PROLOGUE; a loop (the same code as BroLvl_tunisia_FlakGunCrew_Threads, 0x004DC320, of TUNISIA)
void BroLvl_drageeth_FlakGunCrew_Threads(X86Context& c) {
    Push(c, c.ecx);  // 007A32F0 push ecx
    Push(c, c.ebx);  // 007A32F1 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 007A32F2 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 007A32F6 push esi
    Push(c, c.edi);  // 007A32F7 push edi
    Push(c, c.ecx);  // 007A32F8 push ecx
    c.eax = c.esp;  // 007A32F9 mov eax, esp
    c.esi = c.esp + 0x13u;  // 007A32FB lea esi, [esp+0x13]
    W32(c.eax, c.ebx);  // 007A32FF mov [eax], ebx
    CallAt(c, 0x00798020, 0x007A3306);  // 007A3301 call 0x00798020
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 007A3306 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 007A3308 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_007A33AF;  // 007A330D jz 0x007A33AF
    c.esi = 0u;  // 007A3313 xor esi, esi
loc_007A3315:
    Push(c, c.ebx);  // 007A3315 push ebx
    CallAt(c, 0x0011DB20, 0x007A331B);  // 007A3316 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A331B add esp, 0x04
    if (c.eax == 0) {  // 007A3320 jnz 0x007A3327
        c.eax = 0x922E94u;  // 007A3322 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 007A3327 push 0x5E241A2A
    c.ecx = c.eax;  // 007A332C mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007A3333);  // 007A332E call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 007A3333 mov eax, [eax+0x08]
    c.ecx = 0u;  // 007A3336 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 007A333A setl cl
    c.eax = c.ecx;  // 007A333D mov eax, ecx
    if (c.eax == 0) goto loc_007A33AF;  // 007A3341 jz 0x007A33AF
    c.edx = c.esp + 0x18u;  // 007A3343 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007A3347 push edx
    c.eax = c.esp + 0x18u;  // 007A3348 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007A334C push eax
    Push(c, c.ebx);  // 007A334D push ebx
    CallAt(c, 0x0011DB20, 0x007A3353);  // 007A334E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A3353 add esp, 0x04
    if (c.eax == 0) {  // 007A3358 jnz 0x007A335F
        c.eax = 0x922E94u;  // 007A335A mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 007A335F push 0x5E241A2A
    c.ecx = c.eax;  // 007A3364 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007A336B);  // 007A3366 call 0x0045CD50
    c.edi = c.eax;  // 007A336B mov edi, eax
    if (c.esi < R32(c.edi + 0x8u)) {  // 007A3370 jnb 0x007A3379
        c.ecx = R32(c.edi);  // 007A3372 mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 007A3374 lea eax, [ecx+esi*4]
        goto loc_007A338D;  // 007A3377 jmp 0x007A338D
    }
    c.eax = c.esi + 0x1u;  // 007A3379 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 007A337C lea edx, [eax+0x03]
    Push(c, c.edx);  // 007A337F push edx
    Push(c, c.eax);  // 007A3380 push eax
    c.ecx = c.edi;  // 007A3381 mov ecx, edi
    CallAt(c, 0x00015A90, 0x007A3388);  // 007A3383 call 0x00015A90
    c.eax = R32(c.edi);  // 007A3388 mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 007A338A lea eax, [eax+esi*4]
loc_007A338D:
    c.edx = R32(c.eax);  // 007A338D mov edx, [eax]
    Push(c, c.ecx);  // 007A338F push ecx
    c.ecx = c.esp;  // 007A3390 mov ecx, esp
    Push(c, 0x7A2A90u);  // 007A3392 push 0x7A2A90
    Push(c, 0x0u);  // 007A3397 push 0x00
    Push(c, 0x0u);  // 007A3399 push 0x00
    Push(c, 0x0u);  // 007A339B push 0x00
    Push(c, 0x0u);  // 007A339D push 0x00
    W32(c.ecx, c.edx);  // 007A339F mov [ecx], edx
    CallAt(c, 0x0045A9D0, 0x007A33A6);  // 007A33A1 call 0x0045A9D0
    c.esp = c.esp + 0x20u;  // 007A33A6 add esp, 0x20
    c.esi = c.esi + 1u;  // 007A33A9 inc esi
    goto loc_007A3315;  // 007A33AA jmp 0x007A3315
loc_007A33AF:
    c.edi = Pop(c);  // 007A33AF pop edi
    c.esi = Pop(c);  // 007A33B0 pop esi
    c.ebx = Pop(c);  // 007A33B1 pop ebx
    c.ecx = Pop(c);  // 007A33B2 pop ecx
    return Ret(c);  // 007A33B3 ret
}

// BroLvl_drageeth_SpawnPlanesEnd (007A6A90): a piece of FUN_005085a0 (+0x2F0); ends on kasserine_pass_ev1::SpawnPlanes (0x9221C0) and a thread import; the texts kasserine_pass_ev1::SpawnPlanes; calls Scr_HashName, Scr_AddThreadImport; the script interface's 0x9221C0 (the same code as BroLvl_kasspass_SpawnPlanesEnd, 0x00508890, of KASSPASS)
void BroLvl_drageeth_SpawnPlanesEnd(X86Context& c) {
    Push(c, c.ecx);  // 007A6A90 push ecx
    c.eax = c.esp;  // 007A6A91 lea eax, [esp]
    Push(c, 0x823454u);  // 007A6A94 push 0x823454
    Push(c, c.eax);  // 007A6A99 push eax
    CallAt(c, 0x0011D890, 0x007A6A9F);  // 007A6A9A call 0x0011D890
    c.eax = R32(c.eax);  // 007A6A9F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 007A6AA1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 007A6AA5 push eax
    Push(c, 0xE2A210CFu);  // 007A6AA6 push 0xE2A210CF
    Push(c, c.ecx);  // 007A6AAB push ecx
    CallAt(c, R32(0x9221C0u), 0x007A6AB2);  // 007A6AAC call [0x009221C0]
    c.eax = R32(0x9220D8u);  // 007A6AB2 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 007A6AB7 add esp, 0x14
    if (c.eax != 0) {  // 007A6ABC jz 0x007A6AC3
        c.eax = c.eax + 0x4u;  // 007A6ABE add eax, 0x04
        goto loc_007A6AC5;  // 007A6AC1 jmp 0x007A6AC5
    }
    c.eax = 0u;  // 007A6AC3 xor eax, eax
loc_007A6AC5:
    c.edx = R32(c.eax);  // 007A6AC5 mov edx, [eax]
    Push(c, c.ecx);  // 007A6AC7 push ecx
    c.ecx = c.esp;  // 007A6AC8 mov ecx, esp
    Push(c, 0x7A4E40u);  // 007A6ACA push 0x7A4E40
    Push(c, 0x0u);  // 007A6ACF push 0x00
    Push(c, 0x0u);  // 007A6AD1 push 0x00
    Push(c, 0x0u);  // 007A6AD3 push 0x00
    Push(c, 0x0u);  // 007A6AD5 push 0x00
    W32(c.ecx, c.edx);  // 007A6AD7 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x007A6ADE);  // 007A6AD9 call 0x0011A910
    c.esp = c.esp + 0x1Cu;  // 007A6ADE add esp, 0x1C
    return Ret(c);  // 007A6AE1 ret
}

// BroLvl_drageeth_StartFriendlyChainThread (007A6AF0): calls 0x7A50F0, Scr_StartThreadFunctor1 (the same code as BroLvl_mons1_StartFriendlyChainThread, 0x006FAAB0, of MONS1) (the same code as BroLvl_drageeth_StartFriendlyChainThread, 0x007A6AF0, of DRAGEETH) (the same code as BroLvl_drageeth_StartFriendlyChainThread, 0x007A6AF0, of DRAGEETH)
void BroLvl_drageeth_StartFriendlyChainThread(X86Context& c) {
    CallAt(c, 0x007A50F0, 0x007A6AF5);  // 007A6AF0 call 0x007A50F0
    c.eax = R32(0x9220D8u);  // 007A6AF5 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007A6AFC jz 0x007A6B03
        c.eax = c.eax + 0x4u;  // 007A6AFE add eax, 0x04
        goto loc_007A6B05;  // 007A6B01 jmp 0x007A6B05
    }
    c.eax = 0u;  // 007A6B03 xor eax, eax
loc_007A6B05:
    c.eax = R32(c.eax);  // 007A6B05 mov eax, [eax]
    Push(c, c.ecx);  // 007A6B07 push ecx
    c.ecx = c.esp;  // 007A6B08 mov ecx, esp
    Push(c, 0x79AD50u);  // 007A6B0A push 0x79AD50
    Push(c, 0x0u);  // 007A6B0F push 0x00
    Push(c, 0x0u);  // 007A6B11 push 0x00
    Push(c, 0x0u);  // 007A6B13 push 0x00
    Push(c, 0x0u);  // 007A6B15 push 0x00
    W32(c.ecx, c.eax);  // 007A6B17 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x007A6B1E);  // 007A6B19 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007A6B1E add esp, 0x18
    return Ret(c);  // 007A6B21 ret
}

// LevelScript_drageeth_ModuleEntry (007A8AE0): the level module's entry: the engine's interface table (the second argument) called to register it, the script interface slots (0x922140) and the object callbacks set (Scr_SetObjectCallbacks), the level's functions stored in the table and the anim names (anim_main_*) registered (the same code as LevelScript_prologue_ModuleEntry, 0x004588D0, of PROLOGUE)
void LevelScript_drageeth_ModuleEntry(X86Context& c) {
    Push(c, c.esi);  // 007A8AE0 push esi
    c.esi = R32(c.esp + 0xCu);  // 007A8AE1 mov esi, [esp+0x0C]
    CallAt(c, R32(c.esi + 0x90u), 0x007A8AEB);  // 007A8AE5 call [esi+0x90]
    c.eax = R32(c.esp + 0x8u);  // 007A8AEB mov eax, [esp+0x08]
    Push(c, 0x9Cu);  // 007A8AEF push 0x9C
    W32(c.eax, 0x922140u);  // 007A8AF4 mov dword ptr [eax], 0x922140
    Push(c, 0xD1Cu);  // 007A8AFA push 0xD1C
    W8(0x922164u, uint8_t(0x0u));  // 007A8AFF mov byte ptr [0x00922164], 0x00
    CallAt(c, R32(c.esi), 0x007A8B08);  // 007A8B06 call [esi]
    Push(c, c.esi);  // 007A8B08 push esi
    W32(0x922E70u, 0x7A0200u);  // 007A8B09 mov dword ptr [0x00922E70], 0x7A0200
    CallAt(c, 0x0011F180, 0x007A8B18);  // 007A8B13 call 0x0011F180
    Push(c, c.esi);  // 007A8B18 push esi
    CallAt(c, 0x007A6FB0, 0x007A8B1E);  // 007A8B19 call 0x007A6FB0
    Push(c, 0x1DCCA0u);  // 007A8B1E push 0x1DCCA0
    Push(c, 0x83A884u);  // 007A8B23 push 0x83A884
    W32(c.esi + 0x74u, 0x78F820u);  // 007A8B28 mov dword ptr [esi+0x74], 0x78F820
    W32(c.esi + 0x58u, 0x792990u);  // 007A8B2F mov dword ptr [esi+0x58], 0x792990
    W32(c.esi + 0x5Cu, 0x78F840u);  // 007A8B36 mov dword ptr [esi+0x5C], 0x78F840
    W32(c.esi + 0x60u, 0x78F850u);  // 007A8B3D mov dword ptr [esi+0x60], 0x78F850
    W32(c.esi + 0x54u, 0x7926A0u);  // 007A8B44 mov dword ptr [esi+0x54], 0x7926A0
    W32(c.esi + 0x68u, 0x78F8F0u);  // 007A8B4B mov dword ptr [esi+0x68], 0x78F8F0
    W32(c.esi + 0x64u, 0x78F900u);  // 007A8B52 mov dword ptr [esi+0x64], 0x78F900
    W32(c.esi + 0x6Cu, 0x7929C0u);  // 007A8B59 mov dword ptr [esi+0x6C], 0x7929C0
    W32(c.esi + 0x70u, 0x78F830u);  // 007A8B60 mov dword ptr [esi+0x70], 0x78F830
    W32(c.esi + 0x88u, 0x78F910u);  // 007A8B67 mov dword ptr [esi+0x88], 0x78F910
    W32(c.esi + 0x8Cu, 0x7A72B0u);  // 007A8B71 mov dword ptr [esi+0x8C], 0x7A72B0
    W32(c.esi + 0x84u, 0x1ACC10u);  // 007A8B7B mov dword ptr [esi+0x84], 0x1ACC10
    W32(c.esi + 0x80u, 0x7A8280u);  // 007A8B85 mov dword ptr [esi+0x80], 0x7A8280
    CallAt(c, R32(c.esi + 0x94u), 0x007A8B95);  // 007A8B8F call [esi+0x94]
    Push(c, 0x1DD850u);  // 007A8B95 push 0x1DD850
    Push(c, 0x83A870u);  // 007A8B9A push 0x83A870
    CallAt(c, R32(c.esi + 0x94u), 0x007A8BA5);  // 007A8B9F call [esi+0x94]
    Push(c, 0x1DCCD0u);  // 007A8BA5 push 0x1DCCD0
    Push(c, 0x83A850u);  // 007A8BAA push 0x83A850
    CallAt(c, R32(c.esi + 0x94u), 0x007A8BB5);  // 007A8BAF call [esi+0x94]
    Push(c, 0x1DE940u);  // 007A8BB5 push 0x1DE940
    Push(c, 0x83A834u);  // 007A8BBA push 0x83A834
    CallAt(c, R32(c.esi + 0x94u), 0x007A8BC5);  // 007A8BBF call [esi+0x94]
    Push(c, 0x1D96D0u);  // 007A8BC5 push 0x1D96D0
    Push(c, 0x83A818u);  // 007A8BCA push 0x83A818
    CallAt(c, R32(c.esi + 0x94u), 0x007A8BD5);  // 007A8BCF call [esi+0x94]
    Push(c, 0x1DCCF0u);  // 007A8BD5 push 0x1DCCF0
    Push(c, 0x83A800u);  // 007A8BDA push 0x83A800
    CallAt(c, R32(c.esi + 0x94u), 0x007A8BE5);  // 007A8BDF call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 007A8BE5 add esp, 0x40
    Push(c, 0x1DD870u);  // 007A8BE8 push 0x1DD870
    Push(c, 0x83A7E8u);  // 007A8BED push 0x83A7E8
    CallAt(c, R32(c.esi + 0x94u), 0x007A8BF8);  // 007A8BF2 call [esi+0x94]
    Push(c, 0x1DE960u);  // 007A8BF8 push 0x1DE960
    Push(c, 0x83A7D0u);  // 007A8BFD push 0x83A7D0
    CallAt(c, R32(c.esi + 0x94u), 0x007A8C08);  // 007A8C02 call [esi+0x94]
    Push(c, 0x1DD890u);  // 007A8C08 push 0x1DD890
    Push(c, 0x83A7B8u);  // 007A8C0D push 0x83A7B8
    CallAt(c, R32(c.esi + 0x94u), 0x007A8C18);  // 007A8C12 call [esi+0x94]
    Push(c, 0x1DD8B0u);  // 007A8C18 push 0x1DD8B0
    Push(c, 0x83A7A0u);  // 007A8C1D push 0x83A7A0
    CallAt(c, R32(c.esi + 0x94u), 0x007A8C28);  // 007A8C22 call [esi+0x94]
    Push(c, 0x1D96F0u);  // 007A8C28 push 0x1D96F0
    Push(c, 0x83A784u);  // 007A8C2D push 0x83A784
    CallAt(c, R32(c.esi + 0x94u), 0x007A8C38);  // 007A8C32 call [esi+0x94]
    Push(c, 0x1D9710u);  // 007A8C38 push 0x1D9710
    Push(c, 0x83A768u);  // 007A8C3D push 0x83A768
    CallAt(c, R32(c.esi + 0x94u), 0x007A8C48);  // 007A8C42 call [esi+0x94]
    Push(c, 0x1D9730u);  // 007A8C48 push 0x1D9730
    Push(c, 0x83A758u);  // 007A8C4D push 0x83A758
    CallAt(c, R32(c.esi + 0x94u), 0x007A8C58);  // 007A8C52 call [esi+0x94]
    Push(c, 0x1C79E0u);  // 007A8C58 push 0x1C79E0
    Push(c, 0x83A738u);  // 007A8C5D push 0x83A738
    CallAt(c, R32(c.esi + 0x94u), 0x007A8C68);  // 007A8C62 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 007A8C68 add esp, 0x40
    Push(c, 0x1CDB10u);  // 007A8C6B push 0x1CDB10
    Push(c, 0x83A728u);  // 007A8C70 push 0x83A728
    CallAt(c, R32(c.esi + 0x94u), 0x007A8C7B);  // 007A8C75 call [esi+0x94]
    Push(c, 0x1E3DA0u);  // 007A8C7B push 0x1E3DA0
    Push(c, 0x83A714u);  // 007A8C80 push 0x83A714
    CallAt(c, R32(c.esi + 0x94u), 0x007A8C8B);  // 007A8C85 call [esi+0x94]
    Push(c, 0x1E3C60u);  // 007A8C8B push 0x1E3C60
    Push(c, 0x83A704u);  // 007A8C90 push 0x83A704
    CallAt(c, R32(c.esi + 0x94u), 0x007A8C9B);  // 007A8C95 call [esi+0x94]
    Push(c, 0x1DCD10u);  // 007A8C9B push 0x1DCD10
    Push(c, 0x83A6F4u);  // 007A8CA0 push 0x83A6F4
    CallAt(c, R32(c.esi + 0x94u), 0x007A8CAB);  // 007A8CA5 call [esi+0x94]
    Push(c, 0x1CDB30u);  // 007A8CAB push 0x1CDB30
    Push(c, 0x83A6E0u);  // 007A8CB0 push 0x83A6E0
    CallAt(c, R32(c.esi + 0x94u), 0x007A8CBB);  // 007A8CB5 call [esi+0x94]
    Push(c, 0x1C25F0u);  // 007A8CBB push 0x1C25F0
    Push(c, 0x83A6C8u);  // 007A8CC0 push 0x83A6C8
    CallAt(c, R32(c.esi + 0x94u), 0x007A8CCB);  // 007A8CC5 call [esi+0x94]
    Push(c, 0x1ACAC0u);  // 007A8CCB push 0x1ACAC0
    Push(c, 0x83A6ACu);  // 007A8CD0 push 0x83A6AC
    CallAt(c, R32(c.esi + 0x94u), 0x007A8CDB);  // 007A8CD5 call [esi+0x94]
    Push(c, 0x1C7A00u);  // 007A8CDB push 0x1C7A00
    Push(c, 0x83A69Cu);  // 007A8CE0 push 0x83A69C
    CallAt(c, R32(c.esi + 0x94u), 0x007A8CEB);  // 007A8CE5 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 007A8CEB add esp, 0x40
    Push(c, 0x1C7A40u);  // 007A8CEE push 0x1C7A40
    Push(c, 0x7F8C78u);  // 007A8CF3 push 0x7F8C78
    CallAt(c, R32(c.esi + 0x94u), 0x007A8CFE);  // 007A8CF8 call [esi+0x94]
    Push(c, 0x1C7A70u);  // 007A8CFE push 0x1C7A70
    Push(c, 0x7F8C6Cu);  // 007A8D03 push 0x7F8C6C
    CallAt(c, R32(c.esi + 0x94u), 0x007A8D0E);  // 007A8D08 call [esi+0x94]
    Push(c, 0x1C2610u);  // 007A8D0E push 0x1C2610
    Push(c, 0x7F8C5Cu);  // 007A8D13 push 0x7F8C5C
    CallAt(c, R32(c.esi + 0x94u), 0x007A8D1E);  // 007A8D18 call [esi+0x94]
    Push(c, 0x1C2640u);  // 007A8D1E push 0x1C2640
    Push(c, 0x7F8C4Cu);  // 007A8D23 push 0x7F8C4C
    CallAt(c, R32(c.esi + 0x94u), 0x007A8D2E);  // 007A8D28 call [esi+0x94]
    Push(c, 0x1C7AA0u);  // 007A8D2E push 0x1C7AA0
    Push(c, 0x7F8C3Cu);  // 007A8D33 push 0x7F8C3C
    CallAt(c, R32(c.esi + 0x94u), 0x007A8D3E);  // 007A8D38 call [esi+0x94]
    Push(c, 0x1836A0u);  // 007A8D3E push 0x1836A0
    Push(c, 0x83A5F0u);  // 007A8D43 push 0x83A5F0
    CallAt(c, R32(c.esi + 0x94u), 0x007A8D4E);  // 007A8D48 call [esi+0x94]
    Push(c, 0x1836C0u);  // 007A8D4E push 0x1836C0
    Push(c, 0x83A5C0u);  // 007A8D53 push 0x83A5C0
    CallAt(c, R32(c.esi + 0x94u), 0x007A8D5E);  // 007A8D58 call [esi+0x94]
    Push(c, 0x1836E0u);  // 007A8D5E push 0x1836E0
    Push(c, 0x83A4FCu);  // 007A8D63 push 0x83A4FC
    CallAt(c, R32(c.esi + 0x94u), 0x007A8D6E);  // 007A8D68 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 007A8D6E add esp, 0x40
    Push(c, 0x1B8D80u);  // 007A8D71 push 0x1B8D80
    Push(c, 0x7F8C30u);  // 007A8D76 push 0x7F8C30
    CallAt(c, R32(c.esi + 0x94u), 0x007A8D81);  // 007A8D7B call [esi+0x94]
    Push(c, 0x1B8D60u);  // 007A8D81 push 0x1B8D60
    Push(c, 0x7F8C24u);  // 007A8D86 push 0x7F8C24
    CallAt(c, R32(c.esi + 0x94u), 0x007A8D91);  // 007A8D8B call [esi+0x94]
    Push(c, 0x1B8C80u);  // 007A8D91 push 0x1B8C80
    Push(c, 0x7F8C18u);  // 007A8D96 push 0x7F8C18
    CallAt(c, R32(c.esi + 0x94u), 0x007A8DA1);  // 007A8D9B call [esi+0x94]
    Push(c, 0x1B8CA0u);  // 007A8DA1 push 0x1B8CA0
    Push(c, 0x7F8C08u);  // 007A8DA6 push 0x7F8C08
    CallAt(c, R32(c.esi + 0x94u), 0x007A8DB1);  // 007A8DAB call [esi+0x94]
    Push(c, 0x1B8D00u);  // 007A8DB1 push 0x1B8D00
    Push(c, 0x7F8BFCu);  // 007A8DB6 push 0x7F8BFC
    CallAt(c, R32(c.esi + 0x94u), 0x007A8DC1);  // 007A8DBB call [esi+0x94]
    Push(c, 0x1B8D00u);  // 007A8DC1 push 0x1B8D00
    Push(c, 0x7F8BECu);  // 007A8DC6 push 0x7F8BEC
    CallAt(c, R32(c.esi + 0x94u), 0x007A8DD1);  // 007A8DCB call [esi+0x94]
    Push(c, 0x1B8D20u);  // 007A8DD1 push 0x1B8D20
    Push(c, 0x7F8BDCu);  // 007A8DD6 push 0x7F8BDC
    CallAt(c, R32(c.esi + 0x94u), 0x007A8DE1);  // 007A8DDB call [esi+0x94]
    Push(c, 0x1B8D40u);  // 007A8DE1 push 0x1B8D40
    Push(c, 0x7F8BC8u);  // 007A8DE6 push 0x7F8BC8
    CallAt(c, R32(c.esi + 0x94u), 0x007A8DF1);  // 007A8DEB call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 007A8DF1 add esp, 0x40
    Push(c, 0x1B8E00u);  // 007A8DF4 push 0x1B8E00
    Push(c, 0x7F8BBCu);  // 007A8DF9 push 0x7F8BBC
    CallAt(c, R32(c.esi + 0x94u), 0x007A8E04);  // 007A8DFE call [esi+0x94]
    Push(c, 0x1B8C60u);  // 007A8E04 push 0x1B8C60
    Push(c, 0x7F8BACu);  // 007A8E09 push 0x7F8BAC
    CallAt(c, R32(c.esi + 0x94u), 0x007A8E14);  // 007A8E0E call [esi+0x94]
    Push(c, 0x1B8E80u);  // 007A8E14 push 0x1B8E80
    Push(c, 0x7F8BA0u);  // 007A8E19 push 0x7F8BA0
    CallAt(c, R32(c.esi + 0x94u), 0x007A8E24);  // 007A8E1E call [esi+0x94]
    Push(c, 0x1B8CC0u);  // 007A8E24 push 0x1B8CC0
    Push(c, 0x7F8B90u);  // 007A8E29 push 0x7F8B90
    CallAt(c, R32(c.esi + 0x94u), 0x007A8E34);  // 007A8E2E call [esi+0x94]
    Push(c, 0x1B8CE0u);  // 007A8E34 push 0x1B8CE0
    Push(c, 0x7F8B80u);  // 007A8E39 push 0x7F8B80
    CallAt(c, R32(c.esi + 0x94u), 0x007A8E44);  // 007A8E3E call [esi+0x94]
    Push(c, 0x1B8DC0u);  // 007A8E44 push 0x1B8DC0
    Push(c, 0x7F8B74u);  // 007A8E49 push 0x7F8B74
    CallAt(c, R32(c.esi + 0x94u), 0x007A8E54);  // 007A8E4E call [esi+0x94]
    Push(c, 0x1B8DE0u);  // 007A8E54 push 0x1B8DE0
    Push(c, 0x7F8B68u);  // 007A8E59 push 0x7F8B68
    CallAt(c, R32(c.esi + 0x94u), 0x007A8E64);  // 007A8E5E call [esi+0x94]
    Push(c, 0x1B8E60u);  // 007A8E64 push 0x1B8E60
    Push(c, 0x7F8B5Cu);  // 007A8E69 push 0x7F8B5C
    CallAt(c, R32(c.esi + 0x94u), 0x007A8E74);  // 007A8E6E call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 007A8E74 add esp, 0x40
    Push(c, 0x1B8E20u);  // 007A8E77 push 0x1B8E20
    Push(c, 0x7F8B54u);  // 007A8E7C push 0x7F8B54
    CallAt(c, R32(c.esi + 0x94u), 0x007A8E87);  // 007A8E81 call [esi+0x94]
    Push(c, 0x1B8DA0u);  // 007A8E87 push 0x1B8DA0
    Push(c, 0x7F8B44u);  // 007A8E8C push 0x7F8B44
    CallAt(c, R32(c.esi + 0x94u), 0x007A8E97);  // 007A8E91 call [esi+0x94]
    Push(c, 0x1B8E40u);  // 007A8E97 push 0x1B8E40
    Push(c, 0x7F8B38u);  // 007A8E9C push 0x7F8B38
    CallAt(c, R32(c.esi + 0x94u), 0x007A8EA7);  // 007A8EA1 call [esi+0x94]
    Push(c, 0x1B8EA0u);  // 007A8EA7 push 0x1B8EA0
    Push(c, 0x7F8B2Cu);  // 007A8EAC push 0x7F8B2C
    CallAt(c, R32(c.esi + 0x94u), 0x007A8EB7);  // 007A8EB1 call [esi+0x94]
    c.esp = c.esp + 0x20u;  // 007A8EB7 add esp, 0x20
    c.eax = 0x7A89A0u;  // 007A8EBA mov eax, 0x7A89A0
    c.esi = Pop(c);  // 007A8EBF pop esi
    return Ret(c);  // 007A8EC0 ret
}

// BroLvl_drageeth_SetupScriptedActor (00793AF0): calls Scr_EndOnString ("death"), BroScr_PutGunInHand, the script interface's ScrActor_SetFloat_82c, the script interface's ScrActor_SetInt_7e8, the script interface's ScrSentient_SetInt_30, the script interface's ScrEnt_SetHealth, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's GScr_Unlink, ScrCall_ScrEnt_GetTarget, ScrCall_ScrEnt_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's GScr_SetGoalPosFromNode, BroScr_IsValidHandle, BroScr_GetNodeRadius, the script interface's ScrSentient_SetFloat_18 (3 times), the script interface's ScrEnt_GetOrigin, the script interface's GScr_SetGoalPos; sets the level object's byte +0x48; in an SEH frame, its script strings released (the same code as BroLvl_troina_SetupScriptedActor, 0x0066D810, of TROINA) (the same code as BroLvl_drageeth_SetupScriptedActor, 0x00793AF0, of DRAGEETH) (the same code as BroLvl_drageeth_SetupScriptedActor, 0x00793AF0, of DRAGEETH)
void BroLvl_drageeth_SetupScriptedActor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00793AF0 push 0xFFFFFFFF
    Push(c, 0x36A055u);  // 00793AF2 push 0x36A055
    c.eax = R32(c.fs_base);  // 00793AF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00793AFD push eax
    W32(c.fs_base, c.esp);  // 00793AFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00793B05 sub esp, 0x24
    Push(c, c.ebx);  // 00793B08 push ebx
    Push(c, c.esi);  // 00793B09 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 00793B0A mov esi, [esp+0x3C]
    Push(c, c.edi);  // 00793B0E push edi
    Push(c, 0x831F60u);  // 00793B0F push 0x831F60
    Push(c, c.ecx);  // 00793B14 push ecx
    c.eax = c.esp;  // 00793B15 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00793B17 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00793B1B mov [eax], esi
    CallAt(c, 0x0011D930, 0x00793B22);  // 00793B1D call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00793B22 add esp, 0x08
    c.eax = 0x7151174u;  // 00793B25 mov eax, 0x7151174
    Push(c, c.eax);  // 00793B2A push eax
    Push(c, c.ecx);  // 00793B2B push ecx
    c.eax = c.esp;  // 00793B2C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00793B2E mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00793B32 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x00793B39);  // 00793B34 call 0x001AD3F0
    Push(c, 0x495BBA00u);  // 00793B39 push 0x495BBA00
    Push(c, c.esi);  // 00793B3E push esi
    CallAt(c, R32(0x922C8Cu), 0x00793B45);  // 00793B3F call [0x00922C8C]
    Push(c, 0x0u);  // 00793B45 push 0x00
    Push(c, c.esi);  // 00793B47 push esi
    CallAt(c, R32(0x922D14u), 0x00793B4E);  // 00793B48 call [0x00922D14]
    Push(c, 0x0u);  // 00793B4E push 0x00
    Push(c, c.esi);  // 00793B50 push esi
    CallAt(c, R32(0x922E0Cu), 0x00793B57);  // 00793B51 call [0x00922E0C]
    Push(c, 0x19u);  // 00793B57 push 0x19
    Push(c, c.esi);  // 00793B59 push esi
    CallAt(c, R32(0x922B94u), 0x00793B60);  // 00793B5A call [0x00922B94]
    Push(c, c.esi);  // 00793B60 push esi
    CallAt(c, 0x0011DB20, 0x00793B66);  // 00793B61 call 0x0011DB20
    c.edi = c.eax;  // 00793B66 mov edi, eax
    c.esp = c.esp + 0x2Cu;  // 00793B68 add esp, 0x2C
    if (c.edi == 0) {  // 00793B6D jnz 0x00793B74
        c.edi = 0x922E94u;  // 00793B6F mov edi, 0x922E94
    }
    Push(c, 0x32BC4Bu);  // 00793B74 push 0x32BC4B
    c.ecx = c.edi;  // 00793B79 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00793B80);  // 00793B7B call 0x0011DB70
    if (c.eax == 0) {  // 00793B82 jnz 0x00793B91
        Push(c, c.eax);  // 00793B84 push eax
        Push(c, 0x32BC4Bu);  // 00793B85 push 0x32BC4B
        c.ecx = c.edi;  // 00793B8A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00793B91);  // 00793B8C call 0x0011EA10
    }
    c.ecx = R32(0x922E84u);  // 00793B91 mov ecx, [0x00922E84]
    Push(c, 0x922E90u);  // 00793B97 push 0x922E90
    Push(c, c.esi);  // 00793B9C push esi
    W32(c.eax, c.ecx);  // 00793B9D mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x00793BA4);  // 00793B9F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00793BA4 add esp, 0x04
    if (c.eax == 0) {  // 00793BA9 jnz 0x00793BB0
        c.eax = 0x922E94u;  // 00793BAB mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 00793BB0 push 0x1B231515
    c.ecx = c.eax;  // 00793BB5 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00793BBC);  // 00793BB7 call 0x00458DA0
    c.ecx = c.eax;  // 00793BBC mov ecx, eax
    CallAt(c, 0x0011D600, 0x00793BC3);  // 00793BBE call 0x0011D600
    Push(c, c.esi);  // 00793BC3 push esi
    CallAt(c, R32(0x92250Cu), 0x00793BCA);  // 00793BC4 call [0x0092250C]
    c.esp = c.esp + 0x4u;  // 00793BCA add esp, 0x04
    c.edx = c.esp + 0x10u;  // 00793BCD lea edx, [esp+0x10]
    Push(c, c.edx);  // 00793BD1 push edx
    c.ecx = c.esp + 0x44u;  // 00793BD2 lea ecx, [esp+0x44]
    CallAt(c, 0x00119E50, 0x00793BDB);  // 00793BD6 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 00793BDE lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00793BE2 setnz bl
    CallAt(c, 0x0011D640, 0x00793BEA);  // 00793BE5 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00793BEC jz 0x00793CE6
        Push(c, 0x82DDA8u);  // 00793BF2 push 0x82DDA8
        c.ecx = c.esp + 0x14u;  // 00793BF7 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00793C00);  // 00793BFB call 0x0011EB50
        c.eax = c.esp + 0x14u;  // 00793C00 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00793C04 push eax
        c.ecx = c.esp + 0x44u;  // 00793C05 lea ecx, [esp+0x44]
        W32(c.esp + 0x3Cu, 0x0u);  // 00793C09 mov dword ptr [esp+0x3C], 0x00
        CallAt(c, 0x00119E50, 0x00793C16);  // 00793C11 call 0x00119E50
        Push(c, 0x0u);  // 00793C16 push 0x00
        Push(c, 0x0u);  // 00793C18 push 0x00
        c.ecx = c.esp + 0x18u;  // 00793C1A lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00793C1E push ecx
        Push(c, c.eax);  // 00793C1F push eax
        W8(c.esp + 0x48u, uint8_t(0x1u));  // 00793C20 mov byte ptr [esp+0x48], 0x01
        CallAt(c, R32(0x9221CCu), 0x00793C2B);  // 00793C25 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 00793C2B add esp, 0x10
        ua = c.eax; ub = 0xFFFFFFFFu;
        W32(c.esp + 0xCu, c.eax);  // 00793C31 mov [esp+0x0C], eax
        if (ua == ub) {  // 00793C35 jnz 0x00793C3F
            W32(c.esp + 0xCu, 0x0u);  // 00793C37 mov dword ptr [esp+0x0C], 0x00
        }
        c.ecx = c.esp + 0x14u;  // 00793C3F lea ecx, [esp+0x14]
        W8(c.esp + 0x38u, uint8_t(0x0u));  // 00793C43 mov byte ptr [esp+0x38], 0x00
        CallAt(c, 0x0011D640, 0x00793C4D);  // 00793C48 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 00793C4D lea ecx, [esp+0x10]
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00793C51 mov dword ptr [esp+0x38], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00793C5E);  // 00793C59 call 0x0011D640
        c.eax = R32(c.esp + 0xCu);  // 00793C5E mov eax, [esp+0x0C]
        if (c.eax == 0) goto loc_00793D21;  // 00793C64 jz 0x00793D21
        if (c.eax == 0xFFFFFFFFu) goto loc_00793D21;  // 00793C6D jz 0x00793D21
        c.edx = c.esp + 0xCu;  // 00793C73 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 00793C77 push edx
        Push(c, c.esi);  // 00793C78 push esi
        CallAt(c, R32(0x922688u), 0x00793C7F);  // 00793C79 call [0x00922688]
        c.eax = R32(c.esp + 0x14u);  // 00793C7F mov eax, [esp+0x14]
        Push(c, c.eax);  // 00793C83 push eax
        c.ecx = c.esp + 0x4Cu;  // 00793C84 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 00793C88 push ecx
        CallAt(c, 0x0018B200, 0x00793C8E);  // 00793C89 call 0x0018B200
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00793C8E mov cl, byte ptr [eax]
        c.esp = c.esp + 0x10u;  // 00793C90 add esp, 0x10
        if ((c.ecx & 0xFF) != 0) {  // 00793C95 jz 0x00793CC5
            c.edx = R32(c.esp + 0xCu);  // 00793C97 mov edx, [esp+0x0C]
            Push(c, c.edx);  // 00793C9B push edx
            c.eax = c.esp + 0x44u;  // 00793C9C lea eax, [esp+0x44]
            Push(c, c.eax);  // 00793CA0 push eax
            CallAt(c, 0x0018B1E0, 0x00793CA6);  // 00793CA1 call 0x0018B1E0
            c.ecx = R32(c.eax);  // 00793CA6 mov ecx, [eax]
            Push(c, c.ecx);  // 00793CA8 push ecx
            Push(c, c.esi);  // 00793CA9 push esi
            CallAt(c, R32(0x922DF4u), 0x00793CB0);  // 00793CAA call [0x00922DF4]
            c.esp = c.esp + 0x10u;  // 00793CB0 add esp, 0x10
            c.ecx = R32(c.esp + 0x30u);  // 00793CB3 mov ecx, [esp+0x30]
            W32(c.fs_base, c.ecx);  // 00793CB7 mov fs:[0x00000000], ecx
            c.edi = Pop(c);  // 00793CBE pop edi
            c.esi = Pop(c);  // 00793CBF pop esi
            c.ebx = Pop(c);  // 00793CC0 pop ebx
            c.esp = c.esp + 0x30u;  // 00793CC1 add esp, 0x30
            return Ret(c);  // 00793CC4 ret
        }
        Push(c, 0x43000000u);  // 00793CC5 push 0x43000000
        Push(c, c.esi);  // 00793CCA push esi
        CallAt(c, R32(0x922DF4u), 0x00793CD1);  // 00793CCB call [0x00922DF4]
        c.esp = c.esp + 0x8u;  // 00793CD1 add esp, 0x08
        c.ecx = R32(c.esp + 0x30u);  // 00793CD4 mov ecx, [esp+0x30]
        W32(c.fs_base, c.ecx);  // 00793CD8 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 00793CDF pop edi
        c.esi = Pop(c);  // 00793CE0 pop esi
        c.ebx = Pop(c);  // 00793CE1 pop ebx
        c.esp = c.esp + 0x30u;  // 00793CE2 add esp, 0x30
        return Ret(c);  // 00793CE5 ret
    }
    Push(c, 0x43800000u);  // 00793CE6 push 0x43800000
    Push(c, c.esi);  // 00793CEB push esi
    CallAt(c, R32(0x922DF4u), 0x00793CF2);  // 00793CEC call [0x00922DF4]
    c.edx = c.esp + 0x2Cu;  // 00793CF2 lea edx, [esp+0x2C]
    Push(c, c.esi);  // 00793CF6 push esi
    Push(c, c.edx);  // 00793CF7 push edx
    CallAt(c, R32(0x922B20u), 0x00793CFE);  // 00793CF8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00793CFE mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00793D00 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00793D04 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x28u;  // 00793D07 lea ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.edx);  // 00793D0B mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00793D0F mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00793D12 push ecx
    Push(c, c.esi);  // 00793D13 push esi
    W32(c.esp + 0x38u, c.eax);  // 00793D14 mov [esp+0x38], eax
    CallAt(c, R32(0x922684u), 0x00793D1E);  // 00793D18 call [0x00922684]
    c.esp = c.esp + 0x18u;  // 00793D1E add esp, 0x18
loc_00793D21:
    c.ecx = R32(c.esp + 0x30u);  // 00793D21 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00793D25 pop edi
    c.esi = Pop(c);  // 00793D26 pop esi
    W32(c.fs_base, c.ecx);  // 00793D27 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00793D2E pop ebx
    c.esp = c.esp + 0x30u;  // 00793D2F add esp, 0x30
    return Ret(c);  // 00793D32 ret
}

// BroLvl_drageeth_SetKeyFieldAndNotify (00793D40): a key table field set, 0x9221A4 and 0x9228D0 called; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x9221A4, 0x9228D0 (the same code as BroLvl_tunisia_SetKeyFieldAndNotify, 0x004BE820, of TUNISIA)
void BroLvl_drageeth_SetKeyFieldAndNotify(X86Context& c) {
    Push(c, c.esi);  // 00793D40 push esi
    c.esi = R32(c.esp + 0x8u);  // 00793D41 mov esi, [esp+0x08]
    Push(c, 0xA79D83C5u);  // 00793D45 push 0xA79D83C5
    Push(c, c.esi);  // 00793D4A push esi
    CallAt(c, R32(0x9221A4u), 0x00793D51);  // 00793D4B call [0x009221A4]
    Push(c, c.esi);  // 00793D51 push esi
    CallAt(c, R32(0x9228D0u), 0x00793D58);  // 00793D52 call [0x009228D0]
    Push(c, c.esi);  // 00793D58 push esi
    CallAt(c, 0x0011DB20, 0x00793D5E);  // 00793D59 call 0x0011DB20
    c.esi = c.eax;  // 00793D5E mov esi, eax
    c.esp = c.esp + 0x10u;  // 00793D60 add esp, 0x10
    if (c.esi == 0) {  // 00793D65 jnz 0x00793D6C
        c.esi = 0x922E94u;  // 00793D67 mov esi, 0x922E94
    }
    Push(c, 0xED4F70C4u);  // 00793D6C push 0xED4F70C4
    c.ecx = c.esi;  // 00793D71 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00793D78);  // 00793D73 call 0x0011DB70
    if (c.eax == 0) {  // 00793D7A jnz 0x00793D96
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00793D7C mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 00793D81 mov byte ptr [esp+0x08], al
        c.ecx = R32(c.esp + 0x8u);  // 00793D85 mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 00793D89 push ecx
        Push(c, 0xED4F70C4u);  // 00793D8A push 0xED4F70C4
        c.ecx = c.esi;  // 00793D8F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00793D96);  // 00793D91 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 00793D96 mov byte ptr [eax], 0x01
    c.esi = Pop(c);  // 00793D99 pop esi
    return Ret(c);  // 00793D9A ret
}

// BroLvl_drageeth_MuzzleFlashShot (00793DA0): random checks (0x922188), the fx at tag_flash (0x92261C) and a shot from the tag's position (0x922B20, 0x922414, 0x922268); the texts tag_flash; calls ScriptString_FromText, ScriptString_Release, ScriptString_FromRep; the script interface's 0x922188, 0x92261C, 0x922B20, 0x922414, 0x922268; an SEH frame (the same code as BroLvl_tunisia_MuzzleFlashShot, 0x004B69F0, of TUNISIA)
void BroLvl_drageeth_MuzzleFlashShot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00793DA0 push 0xFFFFFFFF
    Push(c, 0x36A077u);  // 00793DA2 push 0x36A077
    c.eax = R32(c.fs_base);  // 00793DA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00793DAD push eax
    W32(c.fs_base, c.esp);  // 00793DAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 00793DB5 sub esp, 0x60
    Push(c, c.ebx);  // 00793DB8 push ebx
    Push(c, c.esi);  // 00793DB9 push esi
    Push(c, c.edi);  // 00793DBA push edi
    c.esi = R32(c.esp + 0x80u);  // 00793DBB mov esi, [esp+0x80]
    Push(c, 0x6730AE8u);  // 00793DC2 push 0x6730AE8
    c.ebx = 0u;  // 00793DC7 xor ebx, ebx
    Push(c, c.esi);  // 00793DC9 push esi
    W32(c.esp + 0x7Cu, c.ebx);  // 00793DCA mov [esp+0x7C], ebx
    CallAt(c, R32(0x922188u), 0x00793DD4);  // 00793DCE call [0x00922188]
    Push(c, 0xA79D83C5u);  // 00793DD4 push 0xA79D83C5
    Push(c, c.esi);  // 00793DD9 push esi
    CallAt(c, R32(0x922188u), 0x00793DE0);  // 00793DDA call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 00793DE0 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x98u);  // 00793DE8 mov eax, [esp+0x98]
    c.esp = c.esp + 0x10u;  // 00793DEF add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00793DF4 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00793DFA movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00793E00 movss [esp+0x20], xmm0
    if (ua != ub) {  // 00793E06 jz 0x00793E4B
        c.eax = c.esp + 0x88u;  // 00793E08 lea eax, [esp+0x88]
        Push(c, c.eax);  // 00793E0F push eax
        c.ecx = c.esp + 0x28u;  // 00793E10 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 00793E14 push ecx
        Push(c, c.esi);  // 00793E15 push esi
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00793E16 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00793E1C movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00793E22 movss [esp+0x38], xmm0
        CallAt(c, R32(0x92261Cu), 0x00793E2E);  // 00793E28 call [0x0092261C]
        c.edx = R32(c.esp + 0x30u);  // 00793E2E mov edx, [esp+0x30]
        c.eax = R32(c.esp + 0x34u);  // 00793E32 mov eax, [esp+0x34]
        c.ecx = R32(c.esp + 0x38u);  // 00793E36 mov ecx, [esp+0x38]
        c.esp = c.esp + 0xCu;  // 00793E3A add esp, 0x0C
        W32(c.esp + 0x18u, c.edx);  // 00793E3D mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.eax);  // 00793E41 mov [esp+0x1C], eax
        W32(c.esp + 0x20u, c.ecx);  // 00793E45 mov [esp+0x20], ecx
        goto loc_00793EBD;  // 00793E49 jmp 0x00793EBD
    }
    Push(c, 0x838A28u);  // 00793E4B push 0x838A28
    c.ecx = c.esp + 0x84u;  // 00793E50 lea ecx, [esp+0x84]
    CallAt(c, 0x0011EB50, 0x00793E5C);  // 00793E57 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00793E5C movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x80u;  // 00793E64 lea edx, [esp+0x80]
    Push(c, c.edx);  // 00793E6B push edx
    c.eax = c.esp + 0x28u;  // 00793E6C lea eax, [esp+0x28]
    Push(c, c.eax);  // 00793E70 push eax
    Push(c, c.esi);  // 00793E71 push esi
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 00793E72 mov byte ptr [esp+0x80], 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00793E7A movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00793E80 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00793E86 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x00793E92);  // 00793E8C call [0x0092261C]
    c.ecx = R32(c.esp + 0x30u);  // 00793E92 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00793E96 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 00793E9A mov eax, [esp+0x38]
    W32(c.esp + 0x24u, c.ecx);  // 00793E9E mov [esp+0x24], ecx
    c.esp = c.esp + 0xCu;  // 00793EA2 add esp, 0x0C
    c.ecx = c.esp + 0x80u;  // 00793EA5 lea ecx, [esp+0x80]
    W32(c.esp + 0x1Cu, c.edx);  // 00793EAC mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.eax);  // 00793EB0 mov [esp+0x20], eax
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00793EB4 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x00793EBD);  // 00793EB8 call 0x0011D640
loc_00793EBD:
    LoadSS(c, 0, R32(0x922EB8u));  // 00793EBD movss xmm0, dword ptr [0x00922EB8]
    LoadSS(c, 1, R32(c.esp + 0x8Cu));  // 00793EC5 movss xmm1, dword ptr [esp+0x8C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00793ED1 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00793ED5 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00793EDB movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00793EE1 movss [esp+0x14], xmm0
    if (EvenParity(ua & ub)) goto loc_00793F11;  // 00793EE7 jp 0x00793F11
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 00793EE9 movss xmm1, dword ptr [esp+0x90]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00793EF5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00793F11;  // 00793EF9 jp 0x00793F11
    LoadSS(c, 1, R32(c.esp + 0x94u));  // 00793EFB movss xmm1, dword ptr [esp+0x94]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00793F07 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00793FA3;  // 00793F0B jnp 0x00793FA3
loc_00793F11:
    c.edi = R32(c.esp + 0x84u);  // 00793F11 mov edi, [esp+0x84]
    c.ecx = c.esp + 0x3Cu;  // 00793F18 lea ecx, [esp+0x3C]
    Push(c, c.edi);  // 00793F1C push edi
    Push(c, c.ecx);  // 00793F1D push ecx
    CallAt(c, R32(0x922B20u), 0x00793F24);  // 00793F1E call [0x00922B20]
    c.edx = R32(c.eax);  // 00793F24 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00793F26 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00793F29 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 00793F2D mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 00793F30 movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x94u));  // 00793F36 addss xmm2, [esp+0x94]
    W32(c.esp + 0x30u, c.ecx);  // 00793F3F mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00793F43 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x98u));  // 00793F49 addss xmm1, [esp+0x98]
    W32(c.esp + 0x34u, c.edx);  // 00793F52 mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00793F56 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x9Cu));  // 00793F5C addss xmm0, [esp+0x9C]
    W32(c.esp + 0x94u, c.xmm[2].u[0]);  // 00793F65 movss [esp+0x94], xmm2
    c.eax = R32(c.esp + 0x94u);  // 00793F6E mov eax, [esp+0x94]
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 00793F75 movss [esp+0x98], xmm1
    c.ecx = R32(c.esp + 0x98u);  // 00793F7E mov ecx, [esp+0x98]
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 00793F85 movss [esp+0x9C], xmm0
    c.edx = R32(c.esp + 0x9Cu);  // 00793F8E mov edx, [esp+0x9C]
    W32(c.esp + 0x14u, c.eax);  // 00793F95 mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.ecx);  // 00793F99 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 00793F9D mov [esp+0x1C], edx
    goto loc_00793FCD;  // 00793FA1 jmp 0x00793FCD
loc_00793FA3:
    c.edi = R32(c.esp + 0x84u);  // 00793FA3 mov edi, [esp+0x84]
    c.eax = c.esp + 0x8Cu;  // 00793FAA lea eax, [esp+0x8C]
    Push(c, c.edi);  // 00793FB1 push edi
    Push(c, c.eax);  // 00793FB2 push eax
    CallAt(c, R32(0x922B20u), 0x00793FB9);  // 00793FB3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00793FB9 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 00793FBB mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 00793FBF mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 00793FC2 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 00793FC6 mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.eax);  // 00793FC9 mov [esp+0x1C], eax
loc_00793FCD:
    LoadSS(c, 0, R32(0x922EB8u));  // 00793FCD movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 00793FD5 add esp, 0x08
    Push(c, c.ebx);  // 00793FD8 push ebx
    c.ecx = c.esp + 0x6Cu;  // 00793FD9 lea ecx, [esp+0x6C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00793FDD movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00793FE3 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00793FE9 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.ebx);  // 00793FEF mov [esp+0x5C], ebx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00793FF3 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00793FF9 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00793FFF movss [esp+0x68], xmm0
    CallAt(c, 0x0011D5D0, 0x0079400A);  // 00794005 call 0x0011D5D0
    Push(c, c.esi);  // 0079400A push esi
    Push(c, c.ebx);  // 0079400B push ebx
    c.ecx = c.esp + 0x14u;  // 0079400C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00794010 push ecx
    c.edx = c.esp + 0x24u;  // 00794011 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00794015 push edx
    c.eax = c.esp + 0x58u;  // 00794016 lea eax, [esp+0x58]
    Push(c, c.eax);  // 0079401A push eax
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 0079401B mov byte ptr [esp+0x88], 0x02
    CallAt(c, R32(0x922414u), 0x00794029);  // 00794023 call [0x00922414]
    c.ecx = R32(c.esp + 0x60u);  // 00794029 mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 0079402D mov edx, [esp+0x64]
    c.eax = R32(c.esp + 0x68u);  // 00794031 mov eax, [esp+0x68]
    W32(c.esp + 0x44u, c.ecx);  // 00794035 mov [esp+0x44], ecx
    c.ecx = c.esp + 0x50u;  // 00794039 lea ecx, [esp+0x50]
    Push(c, c.edi);  // 0079403D push edi
    Push(c, c.ecx);  // 0079403E push ecx
    W32(c.esp + 0x50u, c.edx);  // 0079403F mov [esp+0x50], edx
    W32(c.esp + 0x54u, c.eax);  // 00794043 mov [esp+0x54], eax
    CallAt(c, R32(0x922B20u), 0x0079404D);  // 00794047 call [0x00922B20]
    c.edx = R32(c.eax);  // 0079404D mov edx, [eax]
    W32(c.esp + 0xA8u, c.edx);  // 0079404F mov [esp+0xA8], edx
    c.ecx = R32(c.eax + 0x4u);  // 00794056 mov ecx, [eax+0x04]
    W32(c.esp + 0xACu, c.ecx);  // 00794059 mov [esp+0xAC], ecx
    c.edx = R32(c.eax + 0x8u);  // 00794060 mov edx, [eax+0x08]
    c.eax = c.esp + 0xA8u;  // 00794063 lea eax, [esp+0xA8]
    Push(c, c.eax);  // 0079406A push eax
    c.ecx = c.esp + 0x50u;  // 0079406B lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0079406F push ecx
    W32(c.esp + 0xB8u, c.edx);  // 00794070 mov [esp+0xB8], edx
    CallAt(c, R32(0x922268u), 0x0079407D);  // 00794077 call [0x00922268]
    x87_push(c, double(F(0x83ED04u)));  // 0079407D fld [0x0083ED04]
    c.esi = R32(c.esp + 0xA0u);  // 00794083 mov esi, [esp+0xA0]
    c.esp = c.esp + 0x24u;  // 0079408A add esp, 0x24
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0079408D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0079408F fstp st0
    c.ecx = c.esp + 0x68u;  // 00794091 lea ecx, [esp+0x68]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00794095 mov byte ptr [esp+0x74], bl
    if (da > db) {  // 00794099 jbe 0x007940A0
        W8(c.esi, uint8_t(0x1u));  // 0079409B mov byte ptr [esi], 0x01
        goto loc_007940A2;  // 0079409E jmp 0x007940A2
    }
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 007940A0 mov byte ptr [esi], bl
loc_007940A2:
    CallAt(c, 0x0011D640, 0x007940A7);  // 007940A2 call 0x0011D640
    c.ecx = c.esp + 0x88u;  // 007940A7 lea ecx, [esp+0x88]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 007940AE mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007940BB);  // 007940B6 call 0x0011D640
    c.ecx = R32(c.esp + 0x6Cu);  // 007940BB mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 007940BF pop edi
    c.eax = c.esi;  // 007940C0 mov eax, esi
    c.esi = Pop(c);  // 007940C2 pop esi
    W32(c.fs_base, c.ecx);  // 007940C3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007940CA pop ebx
    c.esp = c.esp + 0x6Cu;  // 007940CB add esp, 0x6C
    return Ret(c);  // 007940CE ret
}

// BroLvl_drageeth_GetEntArrayFirst (007942F0): calls BroLvl_buchholz_GetEntArray; in an SEH frame, its script strings released (the same code as BroLvl_buchholz_GetEntArrayFirst, 0x00764E40, of BUCHHOLZ) (the same code as BroLvl_drageeth_GetEntArrayFirst, 0x007942F0, of DRAGEETH) (the same code as BroLvl_drageeth_GetEntArrayFirst, 0x007942F0, of DRAGEETH)
void BroLvl_drageeth_GetEntArrayFirst(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007942F0 push 0xFFFFFFFF
    Push(c, 0x36A09Bu);  // 007942F2 push 0x36A09B
    c.eax = R32(c.fs_base);  // 007942F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007942FD push eax
    W32(c.fs_base, c.esp);  // 007942FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00794305 push ecx
    Push(c, c.esi);  // 00794306 push esi
    c.eax = 0xD786B4Cu;  // 00794307 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0079430C push eax
    Push(c, c.ecx);  // 0079430D push ecx
    c.eax = c.esp + 0x24u;  // 0079430E lea eax, [esp+0x24]
    c.ecx = c.esp;  // 00794312 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00794314 mov [esp+0x0C], esp
    Push(c, c.eax);  // 00794318 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 00794319 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D5E0, 0x00794326);  // 00794321 call 0x0011D5E0
    c.esi = R32(c.esp + 0x20u);  // 00794326 mov esi, [esp+0x20]
    Push(c, c.esi);  // 0079432A push esi
    CallAt(c, 0x00791420, 0x00794330);  // 0079432B call 0x00791420
    c.esp = c.esp + 0xCu;  // 00794330 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00794333 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00794337 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00794344);  // 0079433F call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00794344 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00794348 mov eax, esi
    W32(c.fs_base, c.ecx);  // 0079434A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00794351 pop esi
    c.esp = c.esp + 0x10u;  // 00794352 add esp, 0x10
    return Ret(c);  // 00794355 ret
}

// BroLvl_drageeth_GetNodeByTargetname (00794360): calls 0x791480 ("targetname"); sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_buchholz_GetNodeByTargetname, 0x00764EB0, of BUCHHOLZ) (the same code as BroLvl_drageeth_GetNodeByTargetname, 0x00794360, of DRAGEETH) (the same code as BroLvl_drageeth_GetNodeByTargetname, 0x00794360, of DRAGEETH)
void BroLvl_drageeth_GetNodeByTargetname(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00794360 push 0xFFFFFFFF
    Push(c, 0x36A0B5u);  // 00794362 push 0x36A0B5
    c.eax = R32(c.fs_base);  // 00794367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079436D push eax
    W32(c.fs_base, c.esp);  // 0079436E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00794375 sub esp, 0x08
    Push(c, c.esi);  // 00794378 push esi
    Push(c, c.ecx);  // 00794379 push ecx
    c.ecx = c.esp;  // 0079437A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0079437C mov [esp+0x08], esp
    Push(c, 0x82DDA8u);  // 00794380 push 0x82DDA8
    W32(c.esp + 0x1Cu, 0x0u);  // 00794385 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x00794392);  // 0079438D call 0x0011EB50
    Push(c, c.ecx);  // 00794392 push ecx
    c.eax = c.esp + 0x28u;  // 00794393 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 00794397 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00794399 mov [esp+0x10], esp
    Push(c, c.eax);  // 0079439D push eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0079439E mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x007943A8);  // 007943A3 call 0x0011D5E0
    c.esi = R32(c.esp + 0x24u);  // 007943A8 mov esi, [esp+0x24]
    Push(c, c.esi);  // 007943AC push esi
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 007943AD mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x00791480, 0x007943B7);  // 007943B2 call 0x00791480
    c.esp = c.esp + 0xCu;  // 007943B7 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 007943BA lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 007943BE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007943CB);  // 007943C6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 007943CB mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 007943CF mov eax, esi
    W32(c.fs_base, c.ecx);  // 007943D1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007943D8 pop esi
    c.esp = c.esp + 0x14u;  // 007943D9 add esp, 0x14
    return Ret(c);  // 007943DC ret
}

// BroLvl_drageeth_SetKeyField_BEE60 (00794EE0): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_drageeth_SetKeyField_BEE60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00794EE0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00794EE4 push esi
    Push(c, c.eax);  // 00794EE5 push eax
    CallAt(c, 0x0011DB20, 0x00794EEB);  // 00794EE6 call 0x0011DB20
    c.esi = c.eax;  // 00794EEB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00794EED add esp, 0x04
    if (c.esi == 0) {  // 00794EF2 jnz 0x00794EF9
        c.esi = 0x922E94u;  // 00794EF4 mov esi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 00794EF9 push 0x9AF3E4C4
    c.ecx = c.esi;  // 00794EFE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00794F05);  // 00794F00 call 0x0011DB70
    if (c.eax == 0) {  // 00794F07 jnz 0x00794F16
        Push(c, c.eax);  // 00794F09 push eax
        Push(c, 0x9AF3E4C4u);  // 00794F0A push 0x9AF3E4C4
        c.ecx = c.esi;  // 00794F0F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00794F16);  // 00794F11 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00794F16 pop esi
    return Ret(c);  // 00794F17 ret
}

// BroLvl_drageeth_Ev16EnemiesLoop (00796030): calls the script interface's GScr_GetAIAll, DynArray_Resize ("ev16_enemies"), ScrCall_ScrEnt_GetGroupname, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_drageeth_Ev16EnemiesLoop, 0x00795580, of DRAGEETH) (the same code as BroLvl_drageeth_Ev16EnemiesLoop, 0x00796030, of DRAGEETH) (the same code as BroLvl_drageeth_Ev16EnemiesLoop, 0x00796030, of DRAGEETH)
void BroLvl_drageeth_Ev16EnemiesLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00796030 push 0xFFFFFFFF
    Push(c, 0x36A37Eu);  // 00796032 push 0x36A37E
    c.eax = R32(c.fs_base);  // 00796037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079603D push eax
    W32(c.fs_base, c.esp);  // 0079603E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00796045 sub esp, 0x30
    Push(c, c.edi);  // 00796048 push edi
    c.edi = 0u;  // 00796049 xor edi, edi
    W32(c.esp + 0x10u, c.edi);  // 0079604B mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 0079604F mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 00796053 mov [esp+0x18], edi
    c.eax = c.esp + 0x10u;  // 00796057 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0079605B push eax
    W32(c.esp + 0x40u, c.edi);  // 0079605C mov [esp+0x40], edi
    CallAt(c, R32(0x9223D4u), 0x00796066);  // 00796060 call [0x009223D4]
    c.esp = c.esp + 0x4u;  // 00796066 add esp, 0x04
    Push(c, 0x822670u);  // 00796069 push 0x822670
    c.ecx = c.esp + 0x8u;  // 0079606E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00796077);  // 00796072 call 0x0011EB50
    W32(c.esp + 0x28u, c.edi);  // 00796077 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 0079607B mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 0079607F mov [esp+0x30], edi
    c.ecx = R32(c.esp + 0x18u);  // 00796083 mov ecx, [esp+0x18]
    c.eax = 0u;  // 00796087 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0079608B setnle al
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0079608E mov byte ptr [esp+0x3C], 0x02
    if (c.eax == c.edi) goto loc_007961E9;  // 00796095 jz 0x007961E9
    Push(c, c.ebx);  // 0079609B push ebx
    Push(c, c.ebp);  // 0079609C push ebp
    Push(c, c.esi);  // 0079609D push esi
    c.esi = 0x1u;  // 0079609E mov esi, 0x01
loc_007960A3:
    c.ebp = c.esi - 0x1u;  // 007960A3 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 007960A8 jnb 0x007960B2
        c.ecx = R32(c.esp + 0x1Cu);  // 007960AA mov ecx, [esp+0x1C]
        c.ecx = c.ecx + c.edi;  // 007960AE add ecx, edi
        goto loc_007960C7;  // 007960B0 jmp 0x007960C7
    }
    c.edx = c.esi + 0x3u;  // 007960B2 lea edx, [esi+0x03]
    Push(c, c.edx);  // 007960B5 push edx
    Push(c, c.esi);  // 007960B6 push esi
    c.ecx = c.esp + 0x24u;  // 007960B7 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x007960C0);  // 007960BB call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 007960C0 mov eax, [esp+0x1C]
    c.ecx = c.edi + c.eax * 1;  // 007960C4 lea ecx, [edi+eax*1]
loc_007960C7:
    c.edx = c.esp + 0x14u;  // 007960C7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007960CB push edx
    CallAt(c, 0x0011A030, 0x007960D1);  // 007960CC call 0x0011A030
    c.ecx = c.esp + 0x10u;  // 007960D1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007960D5 push ecx
    Push(c, c.eax);  // 007960D6 push eax
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 007960D7 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D820, 0x007960E1);  // 007960DC call 0x0011D820
    c.esp = c.esp + 0x8u;  // 007960E1 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007960E4 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007960E8 mov bl, al
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 007960EA mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x007960F4);  // 007960EF call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_007961C8;  // 007960F6 jz 0x007961C8
    if (c.ebp < R32(c.esp + 0x24u)) {  // 00796100 jnb 0x0079610B
        c.edx = R32(c.esp + 0x1Cu);  // 00796102 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 00796106 lea eax, [edi+edx*1]
        goto loc_00796120;  // 00796109 jmp 0x00796120
    }
    c.eax = c.esi + 0x3u;  // 0079610B lea eax, [esi+0x03]
    Push(c, c.eax);  // 0079610E push eax
    Push(c, c.esi);  // 0079610F push esi
    c.ecx = c.esp + 0x24u;  // 00796110 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00796119);  // 00796114 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 00796119 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 0079611D lea eax, [edi+ecx*1]
loc_00796120:
    c.eax = R32(c.eax);  // 00796120 mov eax, [eax]
    Push(c, c.eax);  // 00796122 push eax
    CallAt(c, R32(0x922210u), 0x00796129);  // 00796123 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00796129 add esp, 0x04
    if (c.eax == 0) goto loc_007961C8;  // 0079612E jz 0x007961C8
    LoadSS(c, 0, R32(0x922EB8u));  // 00796134 movss xmm0, dword ptr [0x00922EB8]
    ua = c.ebp; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00796140 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00796146 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0079614C movss [esp+0x30], xmm0
    if (ua < ub) {  // 00796152 jnb 0x0079615D
        c.edx = R32(c.esp + 0x1Cu);  // 00796154 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 00796158 lea eax, [edi+edx*1]
        goto loc_00796172;  // 0079615B jmp 0x00796172
    }
    c.eax = c.esi + 0x3u;  // 0079615D lea eax, [esi+0x03]
    Push(c, c.eax);  // 00796160 push eax
    Push(c, c.esi);  // 00796161 push esi
    c.ecx = c.esp + 0x24u;  // 00796162 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0079616B);  // 00796166 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 0079616B mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 0079616F lea eax, [edi+ecx*1]
loc_00796172:
    c.edx = R32(c.eax);  // 00796172 mov edx, [eax]
    Push(c, c.edx);  // 00796174 push edx
    CallAt(c, R32(0x922B90u), 0x0079617B);  // 00796175 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 0079617B add eax, 0x64
    W32(c.esp + 0x1Cu, c.eax);  // 0079617E mov [esp+0x1C], eax
    c.eax = R32(c.esp + 0x28u);  // 00796182 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00796186 add esp, 0x04
    if (c.ebp < c.eax) {  // 0079618B jnb 0x00796195
        c.eax = R32(c.esp + 0x1Cu);  // 0079618D mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 00796191 add eax, edi
        goto loc_007961AA;  // 00796193 jmp 0x007961AA
    }
    c.ecx = c.esi + 0x3u;  // 00796195 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00796198 push ecx
    Push(c, c.esi);  // 00796199 push esi
    c.ecx = c.esp + 0x24u;  // 0079619A lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x007961A3);  // 0079619E call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 007961A3 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 007961A7 lea eax, [edi+edx*1]
loc_007961AA:
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 007961AA fild [esp+0x18]
    c.eax = R32(c.eax);  // 007961AE mov eax, [eax]
    c.ecx = c.esp + 0x28u;  // 007961B0 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 007961B4 push ecx
    FstpF(c, c.esp + 0x1Cu);  // 007961B5 fstp [esp+0x1C]
    c.edx = R32(c.esp + 0x1Cu);  // 007961B9 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 007961BD push edx
    Push(c, c.eax);  // 007961BE push eax
    CallAt(c, R32(0x922558u), 0x007961C5);  // 007961BF call [0x00922558]
    c.esp = c.esp + 0xCu;  // 007961C5 add esp, 0x0C
loc_007961C8:
    c.ecx = R32(c.esp + 0x24u);  // 007961C8 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 007961CC inc esi
    c.edx = 0u;  // 007961CD xor edx, edx
    c.eax = c.esi - 0x1u;  // 007961CF lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 007961D2 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 007961D7 setl dl
    c.eax = c.edx;  // 007961DA mov eax, edx
    if (c.eax != 0) goto loc_007960A3;  // 007961DE jnz 0x007960A3
    c.esi = Pop(c);  // 007961E4 pop esi
    c.ebp = Pop(c);  // 007961E5 pop ebp
    c.edi = 0u;  // 007961E6 xor edi, edi
    c.ebx = Pop(c);  // 007961E8 pop ebx
loc_007961E9:
    c.ecx = c.esp + 0x4u;  // 007961E9 lea ecx, [esp+0x04]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 007961ED mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x007961F7);  // 007961F2 call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 007961F7 mov eax, [esp+0x10]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 007961FD mov dword ptr [esp+0x3C], 0xFFFFFFFF
    c.edi = Pop(c);  // 00796205 pop edi
    if (ua != ub) {  // 00796206 jz 0x00796211
        Push(c, c.eax);  // 00796208 push eax
        CallAt(c, 0x002F5E10, 0x0079620E);  // 00796209 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0079620E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00796211 mov ecx, [esp+0x30]
    W32(c.fs_base, c.ecx);  // 00796215 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 0079621C add esp, 0x3C
    return Ret(c);  // 0079621F ret
}

// BroLvl_drageeth_Ev16EnemiesLoop_796220 (00796220): calls the script interface's GScr_GetAIAll, DynArray_Resize ("ev16_enemies"), ScrCall_ScrEnt_GetGroupname, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_drageeth_Ev16EnemiesLoop, 0x00795580, of DRAGEETH) (the same code as BroLvl_drageeth_Ev16EnemiesLoop, 0x00796220, of DRAGEETH) (the same code as BroLvl_drageeth_Ev16EnemiesLoop, 0x00796030, of DRAGEETH)
void BroLvl_drageeth_Ev16EnemiesLoop_796220(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00796220 push 0xFFFFFFFF
    Push(c, 0x36A3A8u);  // 00796222 push 0x36A3A8
    c.eax = R32(c.fs_base);  // 00796227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079622D push eax
    W32(c.fs_base, c.esp);  // 0079622E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00796235 sub esp, 0x30
    Push(c, c.edi);  // 00796238 push edi
    c.edi = 0u;  // 00796239 xor edi, edi
    W32(c.esp + 0x10u, c.edi);  // 0079623B mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 0079623F mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 00796243 mov [esp+0x18], edi
    c.eax = c.esp + 0x10u;  // 00796247 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0079624B push eax
    W32(c.esp + 0x40u, c.edi);  // 0079624C mov [esp+0x40], edi
    CallAt(c, R32(0x9223D4u), 0x00796256);  // 00796250 call [0x009223D4]
    c.esp = c.esp + 0x4u;  // 00796256 add esp, 0x04
    Push(c, 0x822680u);  // 00796259 push 0x822680
    c.ecx = c.esp + 0x8u;  // 0079625E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00796267);  // 00796262 call 0x0011EB50
    W32(c.esp + 0x28u, c.edi);  // 00796267 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 0079626B mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 0079626F mov [esp+0x30], edi
    c.ecx = R32(c.esp + 0x18u);  // 00796273 mov ecx, [esp+0x18]
    c.eax = 0u;  // 00796277 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0079627B setnle al
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0079627E mov byte ptr [esp+0x3C], 0x02
    if (c.eax == c.edi) goto loc_007963D9;  // 00796285 jz 0x007963D9
    Push(c, c.ebx);  // 0079628B push ebx
    Push(c, c.ebp);  // 0079628C push ebp
    Push(c, c.esi);  // 0079628D push esi
    c.esi = 0x1u;  // 0079628E mov esi, 0x01
loc_00796293:
    c.ebp = c.esi - 0x1u;  // 00796293 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00796298 jnb 0x007962A2
        c.ecx = R32(c.esp + 0x1Cu);  // 0079629A mov ecx, [esp+0x1C]
        c.ecx = c.ecx + c.edi;  // 0079629E add ecx, edi
        goto loc_007962B7;  // 007962A0 jmp 0x007962B7
    }
    c.edx = c.esi + 0x3u;  // 007962A2 lea edx, [esi+0x03]
    Push(c, c.edx);  // 007962A5 push edx
    Push(c, c.esi);  // 007962A6 push esi
    c.ecx = c.esp + 0x24u;  // 007962A7 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x007962B0);  // 007962AB call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 007962B0 mov eax, [esp+0x1C]
    c.ecx = c.edi + c.eax * 1;  // 007962B4 lea ecx, [edi+eax*1]
loc_007962B7:
    c.edx = c.esp + 0x14u;  // 007962B7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007962BB push edx
    CallAt(c, 0x0011A030, 0x007962C1);  // 007962BC call 0x0011A030
    c.ecx = c.esp + 0x10u;  // 007962C1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007962C5 push ecx
    Push(c, c.eax);  // 007962C6 push eax
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 007962C7 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D820, 0x007962D1);  // 007962CC call 0x0011D820
    c.esp = c.esp + 0x8u;  // 007962D1 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007962D4 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007962D8 mov bl, al
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 007962DA mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x007962E4);  // 007962DF call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_007963B8;  // 007962E6 jz 0x007963B8
    if (c.ebp < R32(c.esp + 0x24u)) {  // 007962F0 jnb 0x007962FB
        c.edx = R32(c.esp + 0x1Cu);  // 007962F2 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 007962F6 lea eax, [edi+edx*1]
        goto loc_00796310;  // 007962F9 jmp 0x00796310
    }
    c.eax = c.esi + 0x3u;  // 007962FB lea eax, [esi+0x03]
    Push(c, c.eax);  // 007962FE push eax
    Push(c, c.esi);  // 007962FF push esi
    c.ecx = c.esp + 0x24u;  // 00796300 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00796309);  // 00796304 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 00796309 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 0079630D lea eax, [edi+ecx*1]
loc_00796310:
    c.eax = R32(c.eax);  // 00796310 mov eax, [eax]
    Push(c, c.eax);  // 00796312 push eax
    CallAt(c, R32(0x922210u), 0x00796319);  // 00796313 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00796319 add esp, 0x04
    if (c.eax == 0) goto loc_007963B8;  // 0079631E jz 0x007963B8
    LoadSS(c, 0, R32(0x922EB8u));  // 00796324 movss xmm0, dword ptr [0x00922EB8]
    ua = c.ebp; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00796330 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00796336 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0079633C movss [esp+0x30], xmm0
    if (ua < ub) {  // 00796342 jnb 0x0079634D
        c.edx = R32(c.esp + 0x1Cu);  // 00796344 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 00796348 lea eax, [edi+edx*1]
        goto loc_00796362;  // 0079634B jmp 0x00796362
    }
    c.eax = c.esi + 0x3u;  // 0079634D lea eax, [esi+0x03]
    Push(c, c.eax);  // 00796350 push eax
    Push(c, c.esi);  // 00796351 push esi
    c.ecx = c.esp + 0x24u;  // 00796352 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0079635B);  // 00796356 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 0079635B mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 0079635F lea eax, [edi+ecx*1]
loc_00796362:
    c.edx = R32(c.eax);  // 00796362 mov edx, [eax]
    Push(c, c.edx);  // 00796364 push edx
    CallAt(c, R32(0x922B90u), 0x0079636B);  // 00796365 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 0079636B add eax, 0x64
    W32(c.esp + 0x1Cu, c.eax);  // 0079636E mov [esp+0x1C], eax
    c.eax = R32(c.esp + 0x28u);  // 00796372 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00796376 add esp, 0x04
    if (c.ebp < c.eax) {  // 0079637B jnb 0x00796385
        c.eax = R32(c.esp + 0x1Cu);  // 0079637D mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 00796381 add eax, edi
        goto loc_0079639A;  // 00796383 jmp 0x0079639A
    }
    c.ecx = c.esi + 0x3u;  // 00796385 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00796388 push ecx
    Push(c, c.esi);  // 00796389 push esi
    c.ecx = c.esp + 0x24u;  // 0079638A lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00796393);  // 0079638E call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00796393 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 00796397 lea eax, [edi+edx*1]
loc_0079639A:
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0079639A fild [esp+0x18]
    c.eax = R32(c.eax);  // 0079639E mov eax, [eax]
    c.ecx = c.esp + 0x28u;  // 007963A0 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 007963A4 push ecx
    FstpF(c, c.esp + 0x1Cu);  // 007963A5 fstp [esp+0x1C]
    c.edx = R32(c.esp + 0x1Cu);  // 007963A9 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 007963AD push edx
    Push(c, c.eax);  // 007963AE push eax
    CallAt(c, R32(0x922558u), 0x007963B5);  // 007963AF call [0x00922558]
    c.esp = c.esp + 0xCu;  // 007963B5 add esp, 0x0C
loc_007963B8:
    c.ecx = R32(c.esp + 0x24u);  // 007963B8 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 007963BC inc esi
    c.edx = 0u;  // 007963BD xor edx, edx
    c.eax = c.esi - 0x1u;  // 007963BF lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 007963C2 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 007963C7 setl dl
    c.eax = c.edx;  // 007963CA mov eax, edx
    if (c.eax != 0) goto loc_00796293;  // 007963CE jnz 0x00796293
    c.esi = Pop(c);  // 007963D4 pop esi
    c.ebp = Pop(c);  // 007963D5 pop ebp
    c.edi = 0u;  // 007963D6 xor edi, edi
    c.ebx = Pop(c);  // 007963D8 pop ebx
loc_007963D9:
    c.ecx = c.esp + 0x4u;  // 007963D9 lea ecx, [esp+0x04]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 007963DD mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x007963E7);  // 007963E2 call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 007963E7 mov eax, [esp+0x10]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 007963ED mov dword ptr [esp+0x3C], 0xFFFFFFFF
    c.edi = Pop(c);  // 007963F5 pop edi
    if (ua != ub) {  // 007963F6 jz 0x00796401
        Push(c, c.eax);  // 007963F8 push eax
        CallAt(c, 0x002F5E10, 0x007963FE);  // 007963F9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007963FE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00796401 mov ecx, [esp+0x30]
    W32(c.fs_base, c.ecx);  // 00796405 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 0079640C add esp, 0x3C
    return Ret(c);  // 0079640F ret
}

// BroLvl_drageeth_Ev16EnemiesLoop_797770 (00797770): calls the script interface's GScr_GetAIAll, DynArray_Resize ("ev16_enemies"), ScrCall_ScrEnt_GetGroupname, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_drageeth_Ev16EnemiesLoop, 0x00795580, of DRAGEETH) (the same code as BroLvl_drageeth_Ev16EnemiesLoop, 0x00797770, of DRAGEETH) (the same code as BroLvl_drageeth_Ev16EnemiesLoop, 0x00796030, of DRAGEETH)
void BroLvl_drageeth_Ev16EnemiesLoop_797770(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00797770 push 0xFFFFFFFF
    Push(c, 0x36A498u);  // 00797772 push 0x36A498
    c.eax = R32(c.fs_base);  // 00797777 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079777D push eax
    W32(c.fs_base, c.esp);  // 0079777E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00797785 sub esp, 0x30
    Push(c, c.edi);  // 00797788 push edi
    c.edi = 0u;  // 00797789 xor edi, edi
    W32(c.esp + 0x10u, c.edi);  // 0079778B mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 0079778F mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 00797793 mov [esp+0x18], edi
    c.eax = c.esp + 0x10u;  // 00797797 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0079779B push eax
    W32(c.esp + 0x40u, c.edi);  // 0079779C mov [esp+0x40], edi
    CallAt(c, R32(0x9223D4u), 0x007977A6);  // 007977A0 call [0x009223D4]
    c.esp = c.esp + 0x4u;  // 007977A6 add esp, 0x04
    Push(c, 0x8227CCu);  // 007977A9 push 0x8227CC
    c.ecx = c.esp + 0x8u;  // 007977AE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007977B7);  // 007977B2 call 0x0011EB50
    W32(c.esp + 0x28u, c.edi);  // 007977B7 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 007977BB mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 007977BF mov [esp+0x30], edi
    c.ecx = R32(c.esp + 0x18u);  // 007977C3 mov ecx, [esp+0x18]
    c.eax = 0u;  // 007977C7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 007977CB setnle al
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 007977CE mov byte ptr [esp+0x3C], 0x02
    if (c.eax == c.edi) goto loc_00797929;  // 007977D5 jz 0x00797929
    Push(c, c.ebx);  // 007977DB push ebx
    Push(c, c.ebp);  // 007977DC push ebp
    Push(c, c.esi);  // 007977DD push esi
    c.esi = 0x1u;  // 007977DE mov esi, 0x01
loc_007977E3:
    c.ebp = c.esi - 0x1u;  // 007977E3 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 007977E8 jnb 0x007977F2
        c.ecx = R32(c.esp + 0x1Cu);  // 007977EA mov ecx, [esp+0x1C]
        c.ecx = c.ecx + c.edi;  // 007977EE add ecx, edi
        goto loc_00797807;  // 007977F0 jmp 0x00797807
    }
    c.edx = c.esi + 0x3u;  // 007977F2 lea edx, [esi+0x03]
    Push(c, c.edx);  // 007977F5 push edx
    Push(c, c.esi);  // 007977F6 push esi
    c.ecx = c.esp + 0x24u;  // 007977F7 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00797800);  // 007977FB call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00797800 mov eax, [esp+0x1C]
    c.ecx = c.edi + c.eax * 1;  // 00797804 lea ecx, [edi+eax*1]
loc_00797807:
    c.edx = c.esp + 0x14u;  // 00797807 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0079780B push edx
    CallAt(c, 0x0011A030, 0x00797811);  // 0079780C call 0x0011A030
    c.ecx = c.esp + 0x10u;  // 00797811 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00797815 push ecx
    Push(c, c.eax);  // 00797816 push eax
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 00797817 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D820, 0x00797821);  // 0079781C call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00797821 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00797824 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00797828 mov bl, al
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0079782A mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x00797834);  // 0079782F call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00797908;  // 00797836 jz 0x00797908
    if (c.ebp < R32(c.esp + 0x24u)) {  // 00797840 jnb 0x0079784B
        c.edx = R32(c.esp + 0x1Cu);  // 00797842 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 00797846 lea eax, [edi+edx*1]
        goto loc_00797860;  // 00797849 jmp 0x00797860
    }
    c.eax = c.esi + 0x3u;  // 0079784B lea eax, [esi+0x03]
    Push(c, c.eax);  // 0079784E push eax
    Push(c, c.esi);  // 0079784F push esi
    c.ecx = c.esp + 0x24u;  // 00797850 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00797859);  // 00797854 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 00797859 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 0079785D lea eax, [edi+ecx*1]
loc_00797860:
    c.eax = R32(c.eax);  // 00797860 mov eax, [eax]
    Push(c, c.eax);  // 00797862 push eax
    CallAt(c, R32(0x922210u), 0x00797869);  // 00797863 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00797869 add esp, 0x04
    if (c.eax == 0) goto loc_00797908;  // 0079786E jz 0x00797908
    LoadSS(c, 0, R32(0x922EB8u));  // 00797874 movss xmm0, dword ptr [0x00922EB8]
    ua = c.ebp; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00797880 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00797886 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0079788C movss [esp+0x30], xmm0
    if (ua < ub) {  // 00797892 jnb 0x0079789D
        c.edx = R32(c.esp + 0x1Cu);  // 00797894 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 00797898 lea eax, [edi+edx*1]
        goto loc_007978B2;  // 0079789B jmp 0x007978B2
    }
    c.eax = c.esi + 0x3u;  // 0079789D lea eax, [esi+0x03]
    Push(c, c.eax);  // 007978A0 push eax
    Push(c, c.esi);  // 007978A1 push esi
    c.ecx = c.esp + 0x24u;  // 007978A2 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x007978AB);  // 007978A6 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 007978AB mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 007978AF lea eax, [edi+ecx*1]
loc_007978B2:
    c.edx = R32(c.eax);  // 007978B2 mov edx, [eax]
    Push(c, c.edx);  // 007978B4 push edx
    CallAt(c, R32(0x922B90u), 0x007978BB);  // 007978B5 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 007978BB add eax, 0x64
    W32(c.esp + 0x1Cu, c.eax);  // 007978BE mov [esp+0x1C], eax
    c.eax = R32(c.esp + 0x28u);  // 007978C2 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 007978C6 add esp, 0x04
    if (c.ebp < c.eax) {  // 007978CB jnb 0x007978D5
        c.eax = R32(c.esp + 0x1Cu);  // 007978CD mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 007978D1 add eax, edi
        goto loc_007978EA;  // 007978D3 jmp 0x007978EA
    }
    c.ecx = c.esi + 0x3u;  // 007978D5 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 007978D8 push ecx
    Push(c, c.esi);  // 007978D9 push esi
    c.ecx = c.esp + 0x24u;  // 007978DA lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x007978E3);  // 007978DE call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 007978E3 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 007978E7 lea eax, [edi+edx*1]
loc_007978EA:
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 007978EA fild [esp+0x18]
    c.eax = R32(c.eax);  // 007978EE mov eax, [eax]
    c.ecx = c.esp + 0x28u;  // 007978F0 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 007978F4 push ecx
    FstpF(c, c.esp + 0x1Cu);  // 007978F5 fstp [esp+0x1C]
    c.edx = R32(c.esp + 0x1Cu);  // 007978F9 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 007978FD push edx
    Push(c, c.eax);  // 007978FE push eax
    CallAt(c, R32(0x922558u), 0x00797905);  // 007978FF call [0x00922558]
    c.esp = c.esp + 0xCu;  // 00797905 add esp, 0x0C
loc_00797908:
    c.ecx = R32(c.esp + 0x24u);  // 00797908 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 0079790C inc esi
    c.edx = 0u;  // 0079790D xor edx, edx
    c.eax = c.esi - 0x1u;  // 0079790F lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00797912 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00797917 setl dl
    c.eax = c.edx;  // 0079791A mov eax, edx
    if (c.eax != 0) goto loc_007977E3;  // 0079791E jnz 0x007977E3
    c.esi = Pop(c);  // 00797924 pop esi
    c.ebp = Pop(c);  // 00797925 pop ebp
    c.edi = 0u;  // 00797926 xor edi, edi
    c.ebx = Pop(c);  // 00797928 pop ebx
loc_00797929:
    c.ecx = c.esp + 0x4u;  // 00797929 lea ecx, [esp+0x04]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0079792D mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x00797937);  // 00797932 call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 00797937 mov eax, [esp+0x10]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0079793D mov dword ptr [esp+0x3C], 0xFFFFFFFF
    c.edi = Pop(c);  // 00797945 pop edi
    if (ua != ub) {  // 00797946 jz 0x00797951
        Push(c, c.eax);  // 00797948 push eax
        CallAt(c, 0x002F5E10, 0x0079794E);  // 00797949 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0079794E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00797951 mov ecx, [esp+0x30]
    W32(c.fs_base, c.ecx);  // 00797955 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 0079795C add esp, 0x3C
    return Ret(c);  // 0079795F ret
}

// BroLvl_drageeth_PrintScriptMessage (00797EA0): calls BroLvl_buchholz_PrintScriptMessage; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_buchholz_PrintScriptMessage, 0x0076B630, of BUCHHOLZ) (the same code as BroLvl_drageeth_PrintScriptMessage, 0x00797EA0, of DRAGEETH) (the same code as BroLvl_drageeth_PrintScriptMessage, 0x00797EA0, of DRAGEETH)
void BroLvl_drageeth_PrintScriptMessage(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00797EA0 push 0xFFFFFFFF
    Push(c, 0x36A53Bu);  // 00797EA2 push 0x36A53B
    c.eax = R32(c.fs_base);  // 00797EA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00797EAD push eax
    W32(c.fs_base, c.esp);  // 00797EAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00797EB5 sub esp, 0x08
    c.eax = R32(0x922EC0u);  // 00797EB8 mov eax, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 00797EBD movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.eax);  // 00797EC5 push eax
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00797EC6 movss [esp+0x04], xmm0
    c.ecx = R32(c.esp + 0x4u);  // 00797ECC mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 00797ED0 push ecx
    Push(c, c.ecx);  // 00797ED1 push ecx
    c.edx = c.esp + 0x2Cu;  // 00797ED2 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 00797ED6 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00797ED8 mov [esp+0x0C], esp
    Push(c, c.edx);  // 00797EDC push edx
    W32(c.esp + 0x20u, 0x1u);  // 00797EDD mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x00797EEA);  // 00797EE5 call 0x0011D5E0
    Push(c, c.ecx);  // 00797EEA push ecx
    c.eax = c.esp + 0x2Cu;  // 00797EEB lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 00797EEF mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00797EF1 mov [esp+0x14], esp
    Push(c, c.eax);  // 00797EF5 push eax
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 00797EF6 mov byte ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D5E0, 0x00797F00);  // 00797EFB call 0x0011D5E0
    Push(c, c.ecx);  // 00797F00 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00797F01 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 00797F05 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00797F07 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00797F0B mov [eax], ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00797F0D mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x007944E0, 0x00797F17);  // 00797F12 call 0x007944E0
    c.esp = c.esp + 0x14u;  // 00797F17 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00797F1A lea ecx, [esp+0x1C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00797F1E mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x00797F28);  // 00797F23 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00797F28 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00797F2C mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00797F39);  // 00797F34 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00797F39 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00797F3D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00797F44 add esp, 0x14
    return Ret(c);  // 00797F47 ret
}

// BroLvl_drageeth_PrintScriptMessageB (00797F50): calls BroLvl_buchholz_PrintScriptMessage; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_buchholz_PrintScriptMessageB, 0x0076B6E0, of BUCHHOLZ) (the same code as BroLvl_drageeth_PrintScriptMessageB, 0x00797F50, of DRAGEETH) (the same code as BroLvl_drageeth_PrintScriptMessageB, 0x00797F50, of DRAGEETH)
void BroLvl_drageeth_PrintScriptMessageB(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00797F50 push 0xFFFFFFFF
    Push(c, 0x36A55Du);  // 00797F52 push 0x36A55D
    c.eax = R32(c.fs_base);  // 00797F57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00797F5D push eax
    W32(c.fs_base, c.esp);  // 00797F5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00797F65 push ecx
    c.eax = R32(0x922EC0u);  // 00797F66 mov eax, [0x00922EC0]
    c.ecx = R32(c.esp + 0x20u);  // 00797F6B mov ecx, [esp+0x20]
    Push(c, c.eax);  // 00797F6F push eax
    Push(c, c.ecx);  // 00797F70 push ecx
    Push(c, c.ecx);  // 00797F71 push ecx
    c.edx = c.esp + 0x28u;  // 00797F72 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 00797F76 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00797F78 mov [esp+0x2C], esp
    Push(c, c.edx);  // 00797F7C push edx
    W32(c.esp + 0x1Cu, 0x1u);  // 00797F7D mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x00797F8A);  // 00797F85 call 0x0011D5E0
    Push(c, c.ecx);  // 00797F8A push ecx
    c.eax = c.esp + 0x28u;  // 00797F8B lea eax, [esp+0x28]
    c.ecx = c.esp;  // 00797F8F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00797F91 mov [esp+0x10], esp
    Push(c, c.eax);  // 00797F95 push eax
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 00797F96 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D5E0, 0x00797FA0);  // 00797F9B call 0x0011D5E0
    Push(c, c.ecx);  // 00797FA0 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 00797FA1 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 00797FA5 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00797FA7 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 00797FAB mov [eax], ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00797FAD mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x007944E0, 0x00797FB7);  // 00797FB2 call 0x007944E0
    c.esp = c.esp + 0x14u;  // 00797FB7 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00797FBA lea ecx, [esp+0x18]
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 00797FBE mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x00797FC8);  // 00797FC3 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00797FC8 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00797FCC mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00797FD9);  // 00797FD4 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00797FD9 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00797FDD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00797FE4 add esp, 0x10
    return Ret(c);  // 00797FE7 ret
}

// BroLvl_drageeth_ThreadImport799D00 (00799D00): a piece of BroLvl_kasserine_pass_Event7ConvoyVehicles (+0x6F0); a thread import; calls Scr_AddThreadImport (the same code as BroLvl_kasspass_ThreadImport526000, 0x00526000, of KASSPASS)
void BroLvl_drageeth_ThreadImport799D00(X86Context& c) {
    c.eax = R32(0x9220D8u);  // 00799D00 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 00799D07 jz 0x00799D0E
        c.ecx = c.eax + 0x4u;  // 00799D09 lea ecx, [eax+0x04]
        goto loc_00799D10;  // 00799D0C jmp 0x00799D10
    }
    c.ecx = 0u;  // 00799D0E xor ecx, ecx
loc_00799D10:
    Push(c, c.ecx);  // 00799D10 push ecx
    c.ecx = R32(c.ecx);  // 00799D11 mov ecx, [ecx]
    c.eax = c.esp;  // 00799D13 mov eax, esp
    Push(c, 0x7971D0u);  // 00799D15 push 0x7971D0
    Push(c, 0x0u);  // 00799D1A push 0x00
    Push(c, 0x0u);  // 00799D1C push 0x00
    Push(c, 0x0u);  // 00799D1E push 0x00
    Push(c, 0x0u);  // 00799D20 push 0x00
    W32(c.eax, c.ecx);  // 00799D22 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00799D29);  // 00799D24 call 0x0011A910
    c.eax = R32(0x9220D8u);  // 00799D29 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 00799D2E add esp, 0x18
    if (c.eax != 0) {  // 00799D33 jz 0x00799D3A
        c.ecx = c.eax + 0x4u;  // 00799D35 lea ecx, [eax+0x04]
        goto loc_00799D3C;  // 00799D38 jmp 0x00799D3C
    }
    c.ecx = 0u;  // 00799D3A xor ecx, ecx
loc_00799D3C:
    c.edx = R32(c.ecx);  // 00799D3C mov edx, [ecx]
    Push(c, c.ecx);  // 00799D3E push ecx
    c.eax = c.esp;  // 00799D3F mov eax, esp
    Push(c, 0x797280u);  // 00799D41 push 0x797280
    Push(c, 0x0u);  // 00799D46 push 0x00
    Push(c, 0x0u);  // 00799D48 push 0x00
    Push(c, 0x0u);  // 00799D4A push 0x00
    Push(c, 0x0u);  // 00799D4C push 0x00
    W32(c.eax, c.edx);  // 00799D4E mov [eax], edx
    CallAt(c, 0x0011A910, 0x00799D55);  // 00799D50 call 0x0011A910
    c.eax = R32(0x9220D8u);  // 00799D55 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 00799D5A add esp, 0x18
    if (c.eax != 0) {  // 00799D5F jz 0x00799D66
        c.eax = c.eax + 0x4u;  // 00799D61 add eax, 0x04
        goto loc_00799D68;  // 00799D64 jmp 0x00799D68
    }
    c.eax = 0u;  // 00799D66 xor eax, eax
loc_00799D68:
    c.eax = R32(c.eax);  // 00799D68 mov eax, [eax]
    Push(c, c.ecx);  // 00799D6A push ecx
    c.ecx = c.esp;  // 00799D6B mov ecx, esp
    Push(c, 0x797330u);  // 00799D6D push 0x797330
    Push(c, 0x0u);  // 00799D72 push 0x00
    Push(c, 0x0u);  // 00799D74 push 0x00
    Push(c, 0x0u);  // 00799D76 push 0x00
    Push(c, 0x0u);  // 00799D78 push 0x00
    W32(c.ecx, c.eax);  // 00799D7A mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00799D81);  // 00799D7C call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00799D81 add esp, 0x18
    return Ret(c);  // 00799D84 ret
}

// BroLvl_drageeth_FakeTarget (0079C000): the texts fake_target, script_origin; calls ScrField_2E267BEB_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C28, ScrField_2E267BEB_TUNISIA, ScriptString_Equals, ScriptString_Release, ScrObj_GetString_B18, ScriptKeyTable_GetArray, PtrArray_RemoveValue, ScrField_IsSet_484FD687, ScrVec_Call22B20, ScrField_Default_484FD687; the script interface's 0x922210, 0x922268; a loop; an SEH frame (the same code as BroLvl_tunisia_FakeTarget, 0x004CB260, of TUNISIA)
void BroLvl_drageeth_FakeTarget(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0079C000 push 0xFFFFFFFF
    Push(c, 0x36A98Bu);  // 0079C002 push 0x36A98B
    c.eax = R32(c.fs_base);  // 0079C007 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079C00D push eax
    W32(c.fs_base, c.esp);  // 0079C00E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0079C015 sub esp, 0x2C
    Push(c, c.ebx);  // 0079C018 push ebx
    Push(c, c.esi);  // 0079C019 push esi
    Push(c, c.edi);  // 0079C01A push edi
    W32(c.esp + 0x10u, 0x0u);  // 0079C01B mov dword ptr [esp+0x10], 0x00
    c.edi = R32(c.esp + 0x4Cu);  // 0079C023 mov edi, [esp+0x4C]
    Push(c, c.ecx);  // 0079C027 push ecx
    c.eax = c.esp;  // 0079C028 mov eax, esp
    c.esi = c.esp + 0x13u;  // 0079C02A lea esi, [esp+0x13]
    W32(c.esp + 0x1Cu, c.esp);  // 0079C02E mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0079C032 mov [eax], edi
    CallAt(c, 0x00794F20, 0x0079C039);  // 0079C034 call 0x00794F20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0079C039 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0079C03B add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0079C1DF;  // 0079C040 jz 0x0079C1DF
    c.eax = c.esp + 0x18u;  // 0079C046 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079C04A push eax
    Push(c, c.edi);  // 0079C04B push edi
    CallAt(c, 0x0011DB20, 0x0079C051);  // 0079C04C call 0x0011DB20
    c.esi = c.eax;  // 0079C051 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0079C053 add esp, 0x04
    if (c.esi == 0) {  // 0079C058 jnz 0x0079C05F
        c.esi = 0x922E94u;  // 0079C05A mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 0079C05F push 0x2E267BEB
    c.ecx = c.esi;  // 0079C064 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0079C06B);  // 0079C066 call 0x0011DB70
    if (c.eax == 0) {  // 0079C06D jnz 0x0079C07C
        Push(c, c.eax);  // 0079C06F push eax
        Push(c, 0x2E267BEBu);  // 0079C070 push 0x2E267BEB
        c.ecx = c.esi;  // 0079C075 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0079C07C);  // 0079C077 call 0x0011EA10
    }
    c.ecx = c.eax;  // 0079C07C mov ecx, eax
    CallAt(c, 0x0011A0D0, 0x0079C083);  // 0079C07E call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ebx = 0x1u;  // 0079C086 mov ebx, 0x01
    W32(c.esp + 0x40u, 0x0u);  // 0079C08B mov dword ptr [esp+0x40], 0x00
    W32(c.esp + 0x10u, c.ebx);  // 0079C093 mov [esp+0x10], ebx
    if (ua != ub) {  // 0079C097 jz 0x0079C0DA
        c.ecx = c.esp + 0x14u;  // 0079C099 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0079C09D push ecx
        Push(c, c.ecx);  // 0079C09E push ecx
        c.eax = c.esp;  // 0079C09F mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0079C0A1 mov [esp+0x24], esp
        W32(c.eax, c.edi);  // 0079C0A5 mov [eax], edi
        CallAt(c, 0x00792820, 0x0079C0AC);  // 0079C0A7 call 0x00792820
        c.esp = c.esp + 0x4u;  // 0079C0AC add esp, 0x04
        c.ecx = c.eax;  // 0079C0AF mov ecx, eax
        CallAt(c, 0x0011A0D0, 0x0079C0B6);  // 0079C0B1 call 0x0011A0D0
        W32(c.esp + 0x40u, c.ebx);  // 0079C0B6 mov [esp+0x40], ebx
        Push(c, 0x7F7958u);  // 0079C0BA push 0x7F7958
        c.ebx = 0x3u;  // 0079C0BF mov ebx, 0x03
        Push(c, c.eax);  // 0079C0C4 push eax
        W32(c.esp + 0x18u, c.ebx);  // 0079C0C5 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x0079C0CE);  // 0079C0C9 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0079C0CE add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 0079C0D3 mov byte ptr [esp+0x0F], 0x01
        if (ua != 0) goto loc_0079C0DF;  // 0079C0D8 jnz 0x0079C0DF
    }
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 0079C0DA mov byte ptr [esp+0x0F], 0x00
loc_0079C0DF:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x40u, 0x0u);  // 0079C0E2 mov dword ptr [esp+0x40], 0x00
    if ((ua & ub) != 0) {  // 0079C0EA jz 0x0079C0FC
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0079C0EC and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x14u;  // 0079C0EF lea ecx, [esp+0x14]
        W32(c.esp + 0x10u, c.ebx);  // 0079C0F3 mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x0079C0FC);  // 0079C0F7 call 0x0011D640
    }
    c.esi = c.esi | 0xFFFFFFFFu;  // 0079C0FC or esi, 0xFFFFFFFF
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x40u, c.esi);  // 0079C102 mov [esp+0x40], esi
    if ((ua & ub) != 0) {  // 0079C106 jz 0x0079C114
        c.ecx = c.esp + 0x18u;  // 0079C108 lea ecx, [esp+0x18]
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 0079C10C and ebx, 0xFFFFFFFE
        CallAt(c, 0x0011D640, 0x0079C114);  // 0079C10F call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 0079C114 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) goto loc_0079C26D;  // 0079C11A jnz 0x0079C26D
    c.edx = c.esp + 0x18u;  // 0079C120 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0079C124 push edx
    Push(c, c.ecx);  // 0079C125 push ecx
    c.eax = c.esp;  // 0079C126 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0079C128 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0079C12C mov [eax], edi
    CallAt(c, 0x00792820, 0x0079C133);  // 0079C12E call 0x00792820
    c.esp = c.esp + 0x4u;  // 0079C133 add esp, 0x04
    c.ecx = c.eax;  // 0079C136 mov ecx, eax
    CallAt(c, 0x00119D00, 0x0079C13D);  // 0079C138 call 0x00119D00
    Push(c, 0x83AB88u);  // 0079C13D push 0x83AB88
    c.ebx = c.ebx | 0x4u;  // 0079C142 or ebx, 0x04
    Push(c, c.eax);  // 0079C145 push eax
    W32(c.esp + 0x48u, 0x2u);  // 0079C146 mov dword ptr [esp+0x48], 0x02
    W32(c.esp + 0x18u, c.ebx);  // 0079C14E mov [esp+0x18], ebx
    CallAt(c, 0x0011D7C0, 0x0079C157);  // 0079C152 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0079C157 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0079C15C jnz 0x0079C181
        Push(c, c.ecx);  // 0079C15E push ecx
        c.eax = c.esp;  // 0079C15F mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 0079C161 mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 0079C165 mov [eax], edi
        CallAt(c, 0x00792820, 0x0079C16C);  // 0079C167 call 0x00792820
        c.eax = R32(c.eax);  // 0079C16C mov eax, [eax]
        Push(c, c.eax);  // 0079C16E push eax
        CallAt(c, R32(0x922210u), 0x0079C175);  // 0079C16F call [0x00922210]
        c.esp = c.esp + 0x8u;  // 0079C175 add esp, 0x08
        ua = c.eax;
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 0079C17A mov byte ptr [esp+0x0F], 0x01
        if (ua == 0) goto loc_0079C186;  // 0079C17F jz 0x0079C186
    }
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 0079C181 mov byte ptr [esp+0x0F], 0x00
loc_0079C186:
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x40u, c.esi);  // 0079C189 mov [esp+0x40], esi
    if ((ua & ub) != 0) {  // 0079C18D jz 0x0079C198
        c.ecx = c.esp + 0x18u;  // 0079C18F lea ecx, [esp+0x18]
        CallAt(c, 0x0011D640, 0x0079C198);  // 0079C193 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 0079C198 mov al, byte ptr [esp+0x0F]
    Push(c, c.ecx);  // 0079C19C push ecx
    ua = (c.eax & 0xFF);
    c.eax = c.esp;  // 0079C19F mov eax, esp
    W32(c.eax, c.edi);  // 0079C1A1 mov [eax], edi
    if (ua == 0) goto loc_0079C1F8;  // 0079C1A3 jz 0x0079C1F8
    W32(c.esp + 0x50u, c.esp);  // 0079C1A5 mov [esp+0x50], esp
    CallAt(c, 0x00792820, 0x0079C1AE);  // 0079C1A9 call 0x00792820
    c.eax = R32(c.eax);  // 0079C1AE mov eax, [eax]
    c.ecx = c.esp;  // 0079C1B0 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 0079C1B2 mov [esp+0x50], esp
    Push(c, c.edi);  // 0079C1B6 push edi
    W32(c.ecx, c.eax);  // 0079C1B7 mov [ecx], eax
    CallAt(c, 0x0011DB20, 0x0079C1BE);  // 0079C1B9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0079C1BE add esp, 0x04
    if (c.eax == 0) {  // 0079C1C3 jnz 0x0079C1CA
        c.eax = 0x922E94u;  // 0079C1C5 mov eax, 0x922E94
    }
    Push(c, 0xC5121AEEu);  // 0079C1CA push 0xC5121AEE
    c.ecx = c.eax;  // 0079C1CF mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0079C1D6);  // 0079C1D1 call 0x0045CD50
    Push(c, c.eax);  // 0079C1D6 push eax
    CallAt(c, 0x0019BA60, 0x0079C1DC);  // 0079C1D7 call 0x0019BA60
    c.esp = c.esp + 0x8u;  // 0079C1DC add esp, 0x08
loc_0079C1DF:
    c.eax = R32(c.esp + 0x48u);  // 0079C1DF mov eax, [esp+0x48]
    W8(c.eax, uint8_t(0x0u));  // 0079C1E3 mov byte ptr [eax], 0x00
    c.ecx = R32(c.esp + 0x38u);  // 0079C1E6 mov ecx, [esp+0x38]
    W32(c.fs_base, c.ecx);  // 0079C1EA mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0079C1F1 pop edi
    c.esi = Pop(c);  // 0079C1F2 pop esi
    c.ebx = Pop(c);  // 0079C1F3 pop ebx
    c.esp = c.esp + 0x38u;  // 0079C1F4 add esp, 0x38
    return Ret(c);  // 0079C1F7 ret
loc_0079C1F8:
    c.ecx = c.esp + 0x13u;  // 0079C1F8 lea ecx, [esp+0x13]
    W32(c.esp + 0x20u, c.esp);  // 0079C1FC mov [esp+0x20], esp
    Push(c, c.ecx);  // 0079C200 push ecx
    CallAt(c, 0x0012AB00, 0x0079C206);  // 0079C201 call 0x0012AB00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0079C206 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0079C208 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0079C26D;  // 0079C20D jz 0x0079C26D
    c.edx = c.esp + 0x20u;  // 0079C20F lea edx, [esp+0x20]
    Push(c, c.edx);  // 0079C213 push edx
    Push(c, c.ecx);  // 0079C214 push ecx
    c.eax = c.esp;  // 0079C215 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0079C217 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0079C21B mov [eax], edi
    CallAt(c, 0x00792820, 0x0079C222);  // 0079C21D call 0x00792820
    c.esi = c.eax;  // 0079C222 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0079C224 add esp, 0x04
    c.eax = c.esp + 0x30u;  // 0079C227 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0079C22B push eax
    c.ecx = c.esp + 0x54u;  // 0079C22C lea ecx, [esp+0x54]
    CallAt(c, 0x00119DA0, 0x0079C235);  // 0079C230 call 0x00119DA0
    c.ecx = c.esi;  // 0079C235 mov ecx, esi
    c.ebx = c.eax;  // 0079C237 mov ebx, eax
    CallAt(c, 0x00119DA0, 0x0079C23E);  // 0079C239 call 0x00119DA0
    Push(c, c.ebx);  // 0079C23E push ebx
    Push(c, c.eax);  // 0079C23F push eax
    CallAt(c, R32(0x922268u), 0x0079C246);  // 0079C240 call [0x00922268]
    c.esp = c.esp + 0x4u;  // 0079C246 add esp, 0x04
    c.eax = c.esp;  // 0079C249 mov eax, esp
    FstpF(c, c.esp + 0x50u);  // 0079C24B fstp [esp+0x50]
    W32(c.esp + 0x20u, c.esp);  // 0079C24F mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 0079C253 mov [eax], edi
    CallAt(c, 0x0012AAC0, 0x0079C25A);  // 0079C255 call 0x0012AAC0
    { uint32_t ea = (uint32_t)(c.eax); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0079C25A fild [eax]
    x87_push(c, double(F(c.esp + 0x50u)));  // 0079C25C fld [esp+0x50]
    c.esp = c.esp + 0x4u;  // 0079C260 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0079C263 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0079C265 fstp st0
    if (da >= db) goto loc_0079C1DF;  // 0079C267 jnb 0x0079C1DF
loc_0079C26D:
    c.eax = R32(c.esp + 0x48u);  // 0079C26D mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x38u);  // 0079C271 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0079C275 pop edi
    c.esi = Pop(c);  // 0079C276 pop esi
    W8(c.eax, uint8_t(0x1u));  // 0079C277 mov byte ptr [eax], 0x01
    W32(c.fs_base, c.ecx);  // 0079C27A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0079C281 pop ebx
    c.esp = c.esp + 0x38u;  // 0079C282 add esp, 0x38
    return Ret(c);  // 0079C285 ret
}

// BroLvl_kasserine_AnimSetNames_DRAGEETH (0078F850): a piece of FUN_00531400 (+0x190); the names of the kasserine anim sets; the texts flak88, flakvierling, flakvierling_base, generic_human, kass_gmctruck_driver, kass_m3a1_driver, kasserine_drones, mg42, panzerIV, stuka, tankdeadguys, treeburst, willyjeep; the script interface's 0x922160 (the same code as BroLvl_kasserine_AnimSetNames, 0x00531590, of KASSRINE)
void BroLvl_kasserine_AnimSetNames_DRAGEETH(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x34u;  // 0078F850 sub esp, 0x34
    c.eax = R32(c.esp + 0x38u);  // 0078F853 mov eax, [esp+0x38]
    ua = c.eax; ub = 0xDu;
    W32(c.esp, 0x8221FCu);  // 0078F85A mov dword ptr [esp], 0x8221FC
    W32(c.esp + 0x4u, 0x8221E4u);  // 0078F861 mov dword ptr [esp+0x04], 0x8221E4
    W32(c.esp + 0x8u, 0x8221CCu);  // 0078F869 mov dword ptr [esp+0x08], 0x8221CC
    W32(c.esp + 0xCu, 0x7F49D4u);  // 0078F871 mov dword ptr [esp+0x0C], 0x7F49D4
    W32(c.esp + 0x10u, 0x7F49C4u);  // 0078F879 mov dword ptr [esp+0x10], 0x7F49C4
    W32(c.esp + 0x14u, 0x7F49B0u);  // 0078F881 mov dword ptr [esp+0x14], 0x7F49B0
    W32(c.esp + 0x18u, 0x83A894u);  // 0078F889 mov dword ptr [esp+0x18], 0x83A894
    W32(c.esp + 0x1Cu, 0x7F49A8u);  // 0078F891 mov dword ptr [esp+0x1C], 0x7F49A8
    W32(c.esp + 0x20u, 0x7F499Cu);  // 0078F899 mov dword ptr [esp+0x20], 0x7F499C
    W32(c.esp + 0x24u, 0x7F4970u);  // 0078F8A1 mov dword ptr [esp+0x24], 0x7F4970
    W32(c.esp + 0x28u, 0x7F4960u);  // 0078F8A9 mov dword ptr [esp+0x28], 0x7F4960
    W32(c.esp + 0x2Cu, 0x7F4954u);  // 0078F8B1 mov dword ptr [esp+0x2C], 0x7F4954
    W32(c.esp + 0x30u, 0x7F4948u);  // 0078F8B9 mov dword ptr [esp+0x30], 0x7F4948
    if (int32_t(ua) < int32_t(ub)) {  // 0078F8C1 jnl 0x0078F8E3
        c.ecx = R32(c.esp + 0x40u);  // 0078F8C3 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + c.eax * 4);  // 0078F8C7 mov edx, [esp+eax*4]
        c.eax = R32(c.esp + 0x3Cu);  // 0078F8CA mov eax, [esp+0x3C]
        Push(c, c.ecx);  // 0078F8CE push ecx
        Push(c, c.edx);  // 0078F8CF push edx
        Push(c, c.eax);  // 0078F8D0 push eax
        CallAt(c, R32(0x922160u), 0x0078F8D7);  // 0078F8D1 call [0x00922160]
        c.esp = c.esp + 0xCu;  // 0078F8D7 add esp, 0x0C
        SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0078F8DC setnz al
        c.esp = c.esp + 0x34u;  // 0078F8DF add esp, 0x34
        return Ret(c);  // 0078F8E2 ret
    }
    SetLow8(c.eax, 0u);  // 0078F8E3 xor al, al
    c.esp = c.esp + 0x34u;  // 0078F8E5 add esp, 0x34
    return Ret(c);  // 0078F8E8 ret
}

// BroLvl_drageeth_NotifyObjective15aComplete (0078F980): calls Scr_HashName ("objective_15a_complete"), the script interface's Scr_QueueNotify (the same code as BroLvl_drageeth_NotifyObjective15aComplete, 0x0078F940, of DRAGEETH) (the same code as BroLvl_drageeth_NotifyObjective15aComplete, 0x0078F980, of DRAGEETH) (the same code as BroLvl_drageeth_NotifyObjective15aComplete, 0x0078F980, of DRAGEETH)
void BroLvl_drageeth_NotifyObjective15aComplete(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0078F980 push ecx
    c.eax = R32(0x9220D8u);  // 0078F981 mov eax, [0x009220D8]
    ua = c.eax;
    Push(c, c.esi);  // 0078F988 push esi
    if (ua != 0) {  // 0078F989 jz 0x0078F990
        c.esi = c.eax + 0x4u;  // 0078F98B lea esi, [eax+0x04]
        goto loc_0078F992;  // 0078F98E jmp 0x0078F992
    }
    c.esi = 0u;  // 0078F990 xor esi, esi
loc_0078F992:
    c.eax = c.esp + 0x4u;  // 0078F992 lea eax, [esp+0x04]
    Push(c, 0x82222Cu);  // 0078F996 push 0x82222C
    Push(c, c.eax);  // 0078F99B push eax
    CallAt(c, 0x0011D890, 0x0078F9A1);  // 0078F99C call 0x0011D890
    c.ecx = R32(c.eax);  // 0078F9A1 mov ecx, [eax]
    c.edx = R32(c.esi);  // 0078F9A3 mov edx, [esi]
    Push(c, c.ecx);  // 0078F9A5 push ecx
    Push(c, c.edx);  // 0078F9A6 push edx
    CallAt(c, R32(0x9221A4u), 0x0078F9AD);  // 0078F9A7 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0078F9AD add esp, 0x10
    c.esi = Pop(c);  // 0078F9B0 pop esi
    c.ecx = Pop(c);  // 0078F9B1 pop ecx
    return Ret(c);  // 0078F9B2 ret
}

// BroLvl_drageeth_Event3TankwaitFlak2_Notify (0078FA30): a piece of FUN_004b4f10 (+0xA0); 0x9221A4 on the level object; the script interface's 0x9221A4 (the same code as BroLvl_tunisia_Event3TankwaitFlak2_Notify, 0x004B4FB0, of TUNISIA)
void BroLvl_drageeth_Event3TankwaitFlak2_Notify(X86Context& c) {
    c.eax = R32(0x9220D8u);  // 0078FA30 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 0078FA37 jz 0x0078FA4E
        c.eax = c.eax + 0x4u;  // 0078FA39 add eax, 0x04
        c.eax = R32(c.eax);  // 0078FA3C mov eax, [eax]
        Push(c, 0x98822CD0u);  // 0078FA3E push 0x98822CD0
        Push(c, c.eax);  // 0078FA43 push eax
        CallAt(c, R32(0x9221A4u), 0x0078FA4A);  // 0078FA44 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0078FA4A add esp, 0x08
        return Ret(c);  // 0078FA4D ret
    }
    c.eax = 0u;  // 0078FA4E xor eax, eax
    c.eax = R32(c.eax);  // 0078FA50 mov eax, [eax]
    Push(c, 0x98822CD0u);  // 0078FA52 push 0x98822CD0
    Push(c, c.eax);  // 0078FA57 push eax
    CallAt(c, R32(0x9221A4u), 0x0078FA5E);  // 0078FA58 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0078FA5E add esp, 0x08
    return Ret(c);  // 0078FA61 ret
}

// Bro_omaha_depot__StaircaseGuyLowDeath_DRAGEETH (0078FB90): calls Scr_HashName ("omaha_depot::StaircaseGuyLowDeath"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (2 times) (notify hash 0x56C97D3B) (the same code as Bro_omaha_depot__StaircaseGuyLowDeath, 0x00698850, of OMAHEACH) (the same code as Bro_omaha_depot__StaircaseGuyLowDeath_OMAHEACH, 0x0078FB90, of OMAHEACH) (the same code as Bro_omaha_depot__StaircaseGuyLowDeath_OMAHEACH, 0x006988B0, of OMAHEACH)
void Bro_omaha_depot__StaircaseGuyLowDeath_DRAGEETH(X86Context& c) {
    Push(c, c.ecx);  // 0078FB90 push ecx
    c.eax = c.esp;  // 0078FB91 lea eax, [esp]
    Push(c, 0x822244u);  // 0078FB94 push 0x822244
    Push(c, c.eax);  // 0078FB99 push eax
    CallAt(c, 0x0011D890, 0x0078FB9F);  // 0078FB9A call 0x0011D890
    c.eax = R32(c.eax);  // 0078FB9F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0078FBA1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0078FBA5 push eax
    Push(c, 0xE2A210CFu);  // 0078FBA6 push 0xE2A210CF
    Push(c, c.ecx);  // 0078FBAB push ecx
    CallAt(c, R32(0x9221C0u), 0x0078FBB2);  // 0078FBAC call [0x009221C0]
    c.eax = R32(0x9220D8u);  // 0078FBB2 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0078FBB7 add esp, 0x14
    if (c.eax != 0) {  // 0078FBBC jz 0x0078FBD4
        c.edx = R32(c.eax + 0x4u);  // 0078FBBE mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 0078FBC1 add eax, 0x04
        Push(c, 0x56C97D3Bu);  // 0078FBC4 push 0x56C97D3B
        Push(c, c.edx);  // 0078FBC9 push edx
        CallAt(c, R32(0x9221A4u), 0x0078FBD0);  // 0078FBCA call [0x009221A4]
        c.esp = c.esp + 0xCu;  // 0078FBD0 add esp, 0x0C
        return Ret(c);  // 0078FBD3 ret
    }
    c.eax = 0u;  // 0078FBD4 xor eax, eax
    c.edx = R32(c.eax);  // 0078FBD6 mov edx, [eax]
    Push(c, 0x56C97D3Bu);  // 0078FBD8 push 0x56C97D3B
    Push(c, c.edx);  // 0078FBDD push edx
    CallAt(c, R32(0x9221A4u), 0x0078FBE4);  // 0078FBDE call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0078FBE4 add esp, 0x0C
    return Ret(c);  // 0078FBE7 ret
}

// Bro_omaha_depot__StaircaseGuyLowDeath_DRAGEETH_78FBF0 (0078FBF0): calls Scr_HashName ("omaha_depot::StaircaseGuyLowDeath"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (2 times) (notify hash 0xB31CACB4) (the same code as Bro_omaha_depot__StaircaseGuyLowDeath, 0x00698850, of OMAHEACH) (the same code as Bro_omaha_depot__StaircaseGuyLowDeath_OMAHEACH, 0x0078FBF0, of OMAHEACH) (the same code as Bro_omaha_depot__StaircaseGuyLowDeath_OMAHEACH, 0x006988B0, of OMAHEACH)
void Bro_omaha_depot__StaircaseGuyLowDeath_DRAGEETH_78FBF0(X86Context& c) {
    Push(c, c.ecx);  // 0078FBF0 push ecx
    c.eax = c.esp;  // 0078FBF1 lea eax, [esp]
    Push(c, 0x822268u);  // 0078FBF4 push 0x822268
    Push(c, c.eax);  // 0078FBF9 push eax
    CallAt(c, 0x0011D890, 0x0078FBFF);  // 0078FBFA call 0x0011D890
    c.eax = R32(c.eax);  // 0078FBFF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0078FC01 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0078FC05 push eax
    Push(c, 0xE2A210CFu);  // 0078FC06 push 0xE2A210CF
    Push(c, c.ecx);  // 0078FC0B push ecx
    CallAt(c, R32(0x9221C0u), 0x0078FC12);  // 0078FC0C call [0x009221C0]
    c.eax = R32(0x9220D8u);  // 0078FC12 mov eax, [0x009220D8]
    c.esp = c.esp + 0x14u;  // 0078FC17 add esp, 0x14
    if (c.eax != 0) {  // 0078FC1C jz 0x0078FC34
        c.edx = R32(c.eax + 0x4u);  // 0078FC1E mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 0078FC21 add eax, 0x04
        Push(c, 0xB31CACB4u);  // 0078FC24 push 0xB31CACB4
        Push(c, c.edx);  // 0078FC29 push edx
        CallAt(c, R32(0x9221A4u), 0x0078FC30);  // 0078FC2A call [0x009221A4]
        c.esp = c.esp + 0xCu;  // 0078FC30 add esp, 0x0C
        return Ret(c);  // 0078FC33 ret
    }
    c.eax = 0u;  // 0078FC34 xor eax, eax
    c.edx = R32(c.eax);  // 0078FC36 mov edx, [eax]
    Push(c, 0xB31CACB4u);  // 0078FC38 push 0xB31CACB4
    Push(c, c.edx);  // 0078FC3D push edx
    CallAt(c, R32(0x9221A4u), 0x0078FC44);  // 0078FC3E call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0078FC44 add esp, 0x0C
    return Ret(c);  // 0078FC47 ret
}

// BroLvl_drageeth_Event3TankwaitFlak2_Notify_78FFD0 (0078FFD0): a piece of FUN_004b4f10 (+0xA0); 0x9221A4 on the level object; the script interface's 0x9221A4 (the same code as BroLvl_tunisia_Event3TankwaitFlak2_Notify, 0x004B4FB0, of TUNISIA)
void BroLvl_drageeth_Event3TankwaitFlak2_Notify_78FFD0(X86Context& c) {
    c.eax = R32(0x9220D8u);  // 0078FFD0 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 0078FFD7 jz 0x0078FFEE
        c.eax = c.eax + 0x4u;  // 0078FFD9 add eax, 0x04
        c.eax = R32(c.eax);  // 0078FFDC mov eax, [eax]
        Push(c, 0x290F02Au);  // 0078FFDE push 0x290F02A
        Push(c, c.eax);  // 0078FFE3 push eax
        CallAt(c, R32(0x9221A4u), 0x0078FFEA);  // 0078FFE4 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0078FFEA add esp, 0x08
        return Ret(c);  // 0078FFED ret
    }
    c.eax = 0u;  // 0078FFEE xor eax, eax
    c.eax = R32(c.eax);  // 0078FFF0 mov eax, [eax]
    Push(c, 0x290F02Au);  // 0078FFF2 push 0x290F02A
    Push(c, c.eax);  // 0078FFF7 push eax
    CallAt(c, R32(0x9221A4u), 0x0078FFFE);  // 0078FFF8 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0078FFFE add esp, 0x08
    return Ret(c);  // 00790001 ret
}

// BroLvl_drageeth_GetEntArray (00791420): calls the script interface's GScr_GetEntArray; in an SEH frame, its script strings released (the same code as BroLvl_buchholz_GetEntArray, 0x00761B90, of BUCHHOLZ) (the same code as BroLvl_drageeth_GetEntArray, 0x00791420, of DRAGEETH) (the same code as BroLvl_drageeth_GetEntArray, 0x00791420, of DRAGEETH)
void BroLvl_drageeth_GetEntArray(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00791420 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00791426 push 0xFFFFFFFF
    Push(c, 0x369E19u);  // 00791428 push 0x369E19
    Push(c, c.eax);  // 0079142D push eax
    W32(c.fs_base, c.esp);  // 0079142E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00791435 push esi
    c.eax = R32(c.esp + 0x1Cu);  // 00791436 mov eax, [esp+0x1C]
    Push(c, 0x0u);  // 0079143A push 0x00
    Push(c, 0x0u);  // 0079143C push 0x00
    Push(c, 0x0u);  // 0079143E push 0x00
    Push(c, c.eax);  // 00791440 push eax
    c.ecx = c.esp + 0x28u;  // 00791441 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00791445 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 00791446 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221C4u), 0x00791454);  // 0079144E call [0x009221C4]
    c.esi = R32(c.esp + 0x28u);  // 00791454 mov esi, [esp+0x28]
    c.esp = c.esp + 0x14u;  // 00791458 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0079145B lea ecx, [esp+0x18]
    W32(c.esi, c.eax);  // 0079145F mov [esi], eax
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00791461 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079146E);  // 00791469 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0079146E mov ecx, [esp+0x04]
    c.eax = c.esi;  // 00791472 mov eax, esi
    W32(c.fs_base, c.ecx);  // 00791474 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0079147B pop esi
    c.esp = c.esp + 0xCu;  // 0079147C add esp, 0x0C
    return Ret(c);  // 0079147F ret
}

// BroLvl_drageeth_GetNode (00791480): calls the script interface's GScr_GetNode; in an SEH frame, its script strings released (the same code as BroLvl_buchholz_GetNode, 0x00761BF0, of BUCHHOLZ) (the same code as BroLvl_drageeth_GetNode, 0x00791480, of DRAGEETH) (the same code as BroLvl_drageeth_GetNode, 0x00791480, of DRAGEETH)
void BroLvl_drageeth_GetNode(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00791480 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00791486 push 0xFFFFFFFF
    Push(c, 0x369E33u);  // 00791488 push 0x369E33
    Push(c, c.eax);  // 0079148D push eax
    W32(c.fs_base, c.esp);  // 0079148E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00791495 push esi
    Push(c, 0x0u);  // 00791496 push 0x00
    Push(c, 0x0u);  // 00791498 push 0x00
    c.eax = c.esp + 0x24u;  // 0079149A lea eax, [esp+0x24]
    Push(c, c.eax);  // 0079149E push eax
    c.ecx = c.esp + 0x24u;  // 0079149F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 007914A3 push ecx
    W32(c.esp + 0x1Cu, 0x1u);  // 007914A4 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x9221CCu), 0x007914B2);  // 007914AC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007914B2 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 007914B8 jnz 0x007914BC
        c.eax = 0u;  // 007914BA xor eax, eax
    }
    c.esi = R32(c.esp + 0x14u);  // 007914BC mov esi, [esp+0x14]
    c.ecx = c.esp + 0x18u;  // 007914C0 lea ecx, [esp+0x18]
    W32(c.esi, c.eax);  // 007914C4 mov [esi], eax
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 007914C6 mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x007914D0);  // 007914CB call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 007914D0 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 007914D4 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007914E1);  // 007914DC call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 007914E1 mov ecx, [esp+0x04]
    c.eax = c.esi;  // 007914E5 mov eax, esi
    W32(c.fs_base, c.ecx);  // 007914E7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007914EE pop esi
    c.esp = c.esp + 0xCu;  // 007914EF add esp, 0x0C
    return Ret(c);  // 007914F2 ret
}

// LevelScript_kasserine_pass_AnimHandles_drageeth_e9_drones (007922A0): (key in ecx, out* in eax, value in edx) the kasspass_e9_drones anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_e9_drones, 0x004ECDC0, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_drageeth_e9_drones(X86Context& c) {
    if (c.ecx <= 0xA93D9EF3u) {  // 007922A6 jnbe 0x00792386
        if (c.ecx != 0xA93D9EF3u) {  // 007922AC jz 0x0079236B
            if (c.ecx <= 0x37F34A02u) {  // 007922B8 jnbe 0x00792321
                if (c.ecx != 0x37F34A02u) {  // 007922BA jz 0x00792306
                    if (c.ecx != 0x38B194u) {  // 007922C2 jz 0x007922EB
                        if (c.ecx != 0x189124F2u) goto loc_007923F9;  // 007922CA jnz 0x007923F9
                        if (c.eax != 0) {  // 007922D2 jz 0x007922E2
                            c.ecx = R32(0x8CC988u);  // 007922D4 mov ecx, [0x008CC988]
                            W32(c.eax, c.ecx);  // 007922DA mov [eax], ecx
                            c.eax = R32(0x8CC988u);  // 007922DC mov eax, [0x008CC988]
                            return Ret(c);  // 007922E1 ret
                        }
                        W32(0x8CC988u, c.edx);  // 007922E2 mov [0x008CC988], edx
                        c.eax = c.edx;  // 007922E8 mov eax, edx
                        return Ret(c);  // 007922EA ret
                    }
                    if (c.eax != 0) {  // 007922ED jz 0x007922FD
                        c.edx = R32(0x8CC9A0u);  // 007922EF mov edx, [0x008CC9A0]
                        W32(c.eax, c.edx);  // 007922F5 mov [eax], edx
                        c.eax = R32(0x8CC9A0u);  // 007922F7 mov eax, [0x008CC9A0]
                        return Ret(c);  // 007922FC ret
                    }
                    W32(0x8CC9A0u, c.edx);  // 007922FD mov [0x008CC9A0], edx
                    c.eax = c.edx;  // 00792303 mov eax, edx
                    return Ret(c);  // 00792305 ret
                }
                if (c.eax != 0) {  // 00792308 jz 0x00792318
                    c.ecx = R32(0x8CC970u);  // 0079230A mov ecx, [0x008CC970]
                    W32(c.eax, c.ecx);  // 00792310 mov [eax], ecx
                    c.eax = R32(0x8CC970u);  // 00792312 mov eax, [0x008CC970]
                    return Ret(c);  // 00792317 ret
                }
                W32(0x8CC970u, c.edx);  // 00792318 mov [0x008CC970], edx
                c.eax = c.edx;  // 0079231E mov eax, edx
                return Ret(c);  // 00792320 ret
            }
            if (c.ecx != 0x3821817Du) {  // 00792327 jz 0x00792350
                if (c.ecx != 0x7DE0D586u) goto loc_007923F9;  // 0079232F jnz 0x007923F9
                if (c.eax != 0) {  // 00792337 jz 0x00792347
                    c.edx = R32(0x8CC994u);  // 00792339 mov edx, [0x008CC994]
                    W32(c.eax, c.edx);  // 0079233F mov [eax], edx
                    c.eax = R32(0x8CC994u);  // 00792341 mov eax, [0x008CC994]
                    return Ret(c);  // 00792346 ret
                }
                W32(0x8CC994u, c.edx);  // 00792347 mov [0x008CC994], edx
                c.eax = c.edx;  // 0079234D mov eax, edx
                return Ret(c);  // 0079234F ret
            }
            if (c.eax != 0) {  // 00792352 jz 0x00792362
                c.ecx = R32(0x8CC97Cu);  // 00792354 mov ecx, [0x008CC97C]
                W32(c.eax, c.ecx);  // 0079235A mov [eax], ecx
                c.eax = R32(0x8CC97Cu);  // 0079235C mov eax, [0x008CC97C]
                return Ret(c);  // 00792361 ret
            }
            W32(0x8CC97Cu, c.edx);  // 00792362 mov [0x008CC97C], edx
            c.eax = c.edx;  // 00792368 mov eax, edx
            return Ret(c);  // 0079236A ret
        }
        if (c.eax != 0) {  // 0079236D jz 0x0079237D
            c.edx = R32(0x8CC94Cu);  // 0079236F mov edx, [0x008CC94C]
            W32(c.eax, c.edx);  // 00792375 mov [eax], edx
            c.eax = R32(0x8CC94Cu);  // 00792377 mov eax, [0x008CC94C]
            return Ret(c);  // 0079237C ret
        }
        W32(0x8CC94Cu, c.edx);  // 0079237D mov [0x008CC94C], edx
        c.eax = c.edx;  // 00792383 mov eax, edx
        return Ret(c);  // 00792385 ret
    }
    if (c.ecx <= 0xF2951618u) {  // 0079238C jnbe 0x007923F1
        if (c.ecx != 0xF2951618u) {  // 0079238E jz 0x007923D6
            if (c.ecx != 0xB258C6F9u) {  // 00792396 jz 0x007923BB
                if (c.ecx != 0xB57F62F1u) goto loc_007923F9;  // 0079239E jnz 0x007923F9
                if (c.eax != 0) {  // 007923A2 jz 0x007923B2
                    c.ecx = R32(0x8CC964u);  // 007923A4 mov ecx, [0x008CC964]
                    W32(c.eax, c.ecx);  // 007923AA mov [eax], ecx
                    c.eax = R32(0x8CC964u);  // 007923AC mov eax, [0x008CC964]
                    return Ret(c);  // 007923B1 ret
                }
                W32(0x8CC964u, c.edx);  // 007923B2 mov [0x008CC964], edx
                c.eax = c.edx;  // 007923B8 mov eax, edx
                return Ret(c);  // 007923BA ret
            }
            if (c.eax != 0) {  // 007923BD jz 0x007923CD
                c.edx = R32(0x8CC958u);  // 007923BF mov edx, [0x008CC958]
                W32(c.eax, c.edx);  // 007923C5 mov [eax], edx
                c.eax = R32(0x8CC958u);  // 007923C7 mov eax, [0x008CC958]
                return Ret(c);  // 007923CC ret
            }
            W32(0x8CC958u, c.edx);  // 007923CD mov [0x008CC958], edx
            c.eax = c.edx;  // 007923D3 mov eax, edx
            return Ret(c);  // 007923D5 ret
        }
        if (c.eax != 0) {  // 007923D8 jz 0x007923E8
            c.ecx = R32(0x8CC940u);  // 007923DA mov ecx, [0x008CC940]
            W32(c.eax, c.ecx);  // 007923E0 mov [eax], ecx
            c.eax = R32(0x8CC940u);  // 007923E2 mov eax, [0x008CC940]
            return Ret(c);  // 007923E7 ret
        }
        W32(0x8CC940u, c.edx);  // 007923E8 mov [0x008CC940], edx
        c.eax = c.edx;  // 007923EE mov eax, edx
        return Ret(c);  // 007923F0 ret
    }
    if (c.ecx == 0xF295161Bu) goto loc_007923FC;  // 007923F7 jz 0x007923FC
loc_007923F9:
    c.eax = 0u;  // 007923F9 xor eax, eax
    return Ret(c);  // 007923FB ret
loc_007923FC:
    if (c.eax != 0) {  // 007923FE jz 0x0079240E
        c.edx = R32(0x8CC934u);  // 00792400 mov edx, [0x008CC934]
        W32(c.eax, c.edx);  // 00792406 mov [eax], edx
        c.eax = R32(0x8CC934u);  // 00792408 mov eax, [0x008CC934]
        return Ret(c);  // 0079240D ret
    }
    W32(0x8CC934u, c.edx);  // 0079240E mov [0x008CC934], edx
    c.eax = c.edx;  // 00792414 mov eax, edx
    return Ret(c);  // 00792416 ret
}

// LevelScript_kasserine_pass_AnimHandles_drageeth_truck_loaders (00792420): (key in ecx, out* in eax, value in edx) the kasspass_truck_loaders anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_truck_loaders, 0x004EC150, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_drageeth_truck_loaders(X86Context& c) {
    if (c.ecx != 0x5EF2DE62u) {  // 00792426 jz 0x0079244E
        if (c.ecx != 0xED372616u) {  // 0079242E jz 0x00792433
            c.eax = 0u;  // 00792430 xor eax, eax
            return Ret(c);  // 00792432 ret
        }
        if (c.eax != 0) {  // 00792435 jz 0x00792445
            c.ecx = R32(0x8CC9ACu);  // 00792437 mov ecx, [0x008CC9AC]
            W32(c.eax, c.ecx);  // 0079243D mov [eax], ecx
            c.eax = R32(0x8CC9ACu);  // 0079243F mov eax, [0x008CC9AC]
            return Ret(c);  // 00792444 ret
        }
        W32(0x8CC9ACu, c.edx);  // 00792445 mov [0x008CC9AC], edx
        c.eax = c.edx;  // 0079244B mov eax, edx
        return Ret(c);  // 0079244D ret
    }
    if (c.eax != 0) {  // 00792450 jz 0x00792460
        c.edx = R32(0x8CC9B8u);  // 00792452 mov edx, [0x008CC9B8]
        W32(c.eax, c.edx);  // 00792458 mov [eax], edx
        c.eax = R32(0x8CC9B8u);  // 0079245A mov eax, [0x008CC9B8]
        return Ret(c);  // 0079245F ret
    }
    W32(0x8CC9B8u, c.edx);  // 00792460 mov [0x008CC9B8], edx
    c.eax = c.edx;  // 00792466 mov eax, edx
    return Ret(c);  // 00792468 ret
}

// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_DRAGEETH (00792470): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, 0x004ED000, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_DRAGEETH(X86Context& c) {
    if (c.ecx != 0x79DB1BA5u) {  // 00792476 jz 0x0079247B
        c.eax = 0u;  // 00792478 xor eax, eax
        return Ret(c);  // 0079247A ret
    }
    if (c.eax != 0) {  // 0079247D jz 0x0079248D
        c.ecx = R32(0x8CC9C4u);  // 0079247F mov ecx, [0x008CC9C4]
        W32(c.eax, c.ecx);  // 00792485 mov [eax], ecx
        c.eax = R32(0x8CC9C4u);  // 00792487 mov eax, [0x008CC9C4]
        return Ret(c);  // 0079248C ret
    }
    W32(0x8CC9C4u, c.edx);  // 0079248D mov [0x008CC9C4], edx
    c.eax = c.edx;  // 00792493 mov eax, edx
    return Ret(c);  // 00792495 ret
}

// BroLvl_drageeth_AnimCallByNames (007929C0): (a, b) both names hashed (Scr_HashName) and passed with 0 to BroLvl_prologue_AnimCallByType; the result made a mask (-1 when it is not 0) and anded with the first hash (the same code as BroLvl_prologue_AnimCallByNames, 0x0041BA00, of PROLOGUE)
void BroLvl_drageeth_AnimCallByNames(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 007929C0 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 007929C3 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 007929C7 push esi
    Push(c, c.eax);  // 007929C8 push eax
    c.ecx = c.esp + 0xCu;  // 007929C9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007929CD push ecx
    W32(c.esp + 0xCu, 0x0u);  // 007929CE mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D890, 0x007929DB);  // 007929D6 call 0x0011D890
    c.edx = R32(c.esp + 0x1Cu);  // 007929DB mov edx, [esp+0x1C]
    c.esi = R32(c.eax);  // 007929DF mov esi, [eax]
    Push(c, c.edx);  // 007929E1 push edx
    c.eax = c.esp + 0x14u;  // 007929E2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 007929E6 push eax
    CallAt(c, 0x0011D890, 0x007929EC);  // 007929E7 call 0x0011D890
    c.eax = R32(c.eax);  // 007929EC mov eax, [eax]
    Push(c, 0x0u);  // 007929EE push 0x00
    c.ecx = c.esp + 0x18u;  // 007929F0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007929F4 push ecx
    Push(c, c.eax);  // 007929F5 push eax
    Push(c, c.esi);  // 007929F6 push esi
    CallAt(c, 0x007925F0, 0x007929FC);  // 007929F7 call 0x007925F0
    c.ecx = R32(c.esp + 0x24u);  // 007929FC mov ecx, [esp+0x24]
    c.esp = c.esp + 0x20u;  // 00792A00 add esp, 0x20
    c.eax = 0u - c.eax;  // 00792A03 neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 00792A05 sbb eax, eax (the carry of the neg: the value was not 0)
    c.eax = c.eax & c.ecx;  // 00792A07 and eax, ecx
    c.esi = Pop(c);  // 00792A09 pop esi
    c.esp = c.esp + 0x8u;  // 00792A0A add esp, 0x08
    return Ret(c);  // 00792A0D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007A2F60) { decomp::BroLvl_drageeth_Event3MgHideTrigger(ctx); }
DECOMP_FUNC(007A3070) { decomp::BroLvl_drageeth_FlakGunCrew(ctx); }
DECOMP_FUNC(007A32F0) { decomp::BroLvl_drageeth_FlakGunCrew_Threads(ctx); }
DECOMP_FUNC(007A6A90) { decomp::BroLvl_drageeth_SpawnPlanesEnd(ctx); }
DECOMP_FUNC(007A6AF0) { decomp::BroLvl_drageeth_StartFriendlyChainThread(ctx); }
DECOMP_FUNC(007A8AE0) { decomp::LevelScript_drageeth_ModuleEntry(ctx); }
DECOMP_FUNC(00793AF0) { decomp::BroLvl_drageeth_SetupScriptedActor(ctx); }
DECOMP_FUNC(00793D40) { decomp::BroLvl_drageeth_SetKeyFieldAndNotify(ctx); }
DECOMP_FUNC(00793DA0) { decomp::BroLvl_drageeth_MuzzleFlashShot(ctx); }
DECOMP_FUNC(007942F0) { decomp::BroLvl_drageeth_GetEntArrayFirst(ctx); }
DECOMP_FUNC(00794360) { decomp::BroLvl_drageeth_GetNodeByTargetname(ctx); }
DECOMP_FUNC(00794EE0) { decomp::BroLvl_drageeth_SetKeyField_BEE60(ctx); }
DECOMP_FUNC(00796030) { decomp::BroLvl_drageeth_Ev16EnemiesLoop(ctx); }
DECOMP_FUNC(00796220) { decomp::BroLvl_drageeth_Ev16EnemiesLoop_796220(ctx); }
DECOMP_FUNC(00797770) { decomp::BroLvl_drageeth_Ev16EnemiesLoop_797770(ctx); }
DECOMP_FUNC(00797EA0) { decomp::BroLvl_drageeth_PrintScriptMessage(ctx); }
DECOMP_FUNC(00797F50) { decomp::BroLvl_drageeth_PrintScriptMessageB(ctx); }
DECOMP_FUNC(00799D00) { decomp::BroLvl_drageeth_ThreadImport799D00(ctx); }
DECOMP_FUNC(0079C000) { decomp::BroLvl_drageeth_FakeTarget(ctx); }
DECOMP_FUNC(0078F850) { decomp::BroLvl_kasserine_AnimSetNames_DRAGEETH(ctx); }
DECOMP_FUNC(0078F980) { decomp::BroLvl_drageeth_NotifyObjective15aComplete(ctx); }
DECOMP_FUNC(0078FA30) { decomp::BroLvl_drageeth_Event3TankwaitFlak2_Notify(ctx); }
DECOMP_FUNC(0078FB90) { decomp::Bro_omaha_depot__StaircaseGuyLowDeath_DRAGEETH(ctx); }
DECOMP_FUNC(0078FBF0) { decomp::Bro_omaha_depot__StaircaseGuyLowDeath_DRAGEETH_78FBF0(ctx); }
DECOMP_FUNC(0078FFD0) { decomp::BroLvl_drageeth_Event3TankwaitFlak2_Notify_78FFD0(ctx); }
DECOMP_FUNC(00791420) { decomp::BroLvl_drageeth_GetEntArray(ctx); }
DECOMP_FUNC(00791480) { decomp::BroLvl_drageeth_GetNode(ctx); }
DECOMP_FUNC(007922A0) { decomp::LevelScript_kasserine_pass_AnimHandles_drageeth_e9_drones(ctx); }
DECOMP_FUNC(00792420) { decomp::LevelScript_kasserine_pass_AnimHandles_drageeth_truck_loaders(ctx); }
DECOMP_FUNC(00792470) { decomp::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_DRAGEETH(ctx); }
DECOMP_FUNC(007929C0) { decomp::BroLvl_drageeth_AnimCallByNames(ctx); }
