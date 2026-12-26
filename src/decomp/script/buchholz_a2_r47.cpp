// script / BUCHHOLZ mission section, agent 2 round 47: buchholz level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_buchholz_ScrIface_Jump9E8_ScriptKeyTable_Find_script_origin (0077A050): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_EndOn (2 times), the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_EndOn, BroLvl_buchholz_EntFlagD4D42A1D, ScrField_D4D42A1D_BUCHHOLZ, the script interface's Scr_QueueNotify, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_WaitTill, the script interface's Scr_RandomIntRange, BroLvl_buchholz_MuzzleFlashShot, Scr_Wait, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_Vehicle_SetTurretTargetEnt, the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's Scr_QueueNotify, Scr_Wait, BroLvl_buchholz_Flak88Fire_Wait_7798D0, Scr_WaitTillTimeout, the script interface's GScr_Vehicle_SetTurretTargetEnt, the script interface's GScr_Delete, the script interface's GScr_IsAlive (notify hashes 0xFFFFFFFF, 0xDC26B4C4, 0xA79D83C5, 0xBC55CF1E, 0x3F800000, 0x40600000, 0x3FC00000, 0x40C72AF4); in an SEH frame, its script strings released
void BroLvl_buchholz_ScrIface_Jump9E8_ScriptKeyTable_Find_script_origin(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0077A050 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0077A056 push 0xFFFFFFFF
    Push(c, 0x368C5Cu);  // 0077A058 push 0x368C5C
    Push(c, c.eax);  // 0077A05D push eax
    W32(c.fs_base, c.esp);  // 0077A05E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0077A065 sub esp, 0x3C
    Push(c, c.ebx);  // 0077A068 push ebx
    Push(c, c.ebp);  // 0077A069 push ebp
    Push(c, c.esi);  // 0077A06A push esi
    Push(c, c.edi);  // 0077A06B push edi
    c.edi = R32(c.esp + 0x5Cu);  // 0077A06C mov edi, [esp+0x5C]
    Push(c, c.edi);  // 0077A070 push edi
    CallAt(c, 0x0011DB20, 0x0077A076);  // 0077A071 call 0x0011DB20
    c.esi = c.eax;  // 0077A076 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0077A078 add esp, 0x04
    if (c.esi == 0) {  // 0077A07D jnz 0x0077A084
        c.esi = 0x922E94u;  // 0077A07F mov esi, 0x922E94
    }
    Push(c, 0xDC26B4C4u);  // 0077A084 push 0xDC26B4C4
    c.ecx = c.esi;  // 0077A089 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0077A090);  // 0077A08B call 0x0011DB70
    if (c.eax == 0) {  // 0077A092 jnz 0x0077A0AE
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0077A094 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x5Cu, uint8_t((c.eax & 0xFF)));  // 0077A099 mov byte ptr [esp+0x5C], al
        c.ecx = R32(c.esp + 0x5Cu);  // 0077A09D mov ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0077A0A1 push ecx
        Push(c, 0xDC26B4C4u);  // 0077A0A2 push 0xDC26B4C4
        c.ecx = c.esi;  // 0077A0A7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0077A0AE);  // 0077A0A9 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0077A31A;  // 0077A0B1 jz 0x0077A31A
    Push(c, 0x6730AE8u);  // 0077A0B7 push 0x6730AE8
    Push(c, c.edi);  // 0077A0BC push edi
    CallAt(c, R32(0x922188u), 0x0077A0C3);  // 0077A0BD call [0x00922188]
    Push(c, 0xA79D83C5u);  // 0077A0C3 push 0xA79D83C5
    Push(c, c.edi);  // 0077A0C8 push edi
    CallAt(c, R32(0x922188u), 0x0077A0CF);  // 0077A0C9 call [0x00922188]
    Push(c, 0xBC55CF1Eu);  // 0077A0CF push 0xBC55CF1E
    Push(c, c.edi);  // 0077A0D4 push edi
    CallAt(c, R32(0x9221A4u), 0x0077A0DB);  // 0077A0D5 call [0x009221A4]
    Push(c, 0x0u);  // 0077A0DB push 0x00
    CallAt(c, 0x0011E540, 0x0077A0E2);  // 0077A0DD call 0x0011E540
    Push(c, 0xBC55CF1Eu);  // 0077A0E2 push 0xBC55CF1E
    Push(c, c.edi);  // 0077A0E7 push edi
    CallAt(c, R32(0x922188u), 0x0077A0EE);  // 0077A0E8 call [0x00922188]
    c.esp = c.esp + 0x20u;  // 0077A0EE add esp, 0x20
    c.eax = c.esp;  // 0077A0F1 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 0077A0F3 mov [esp+0x60], esp
    c.esi = c.esp + 0x60u;  // 0077A0F7 lea esi, [esp+0x60]
    W32(c.eax, c.edi);  // 0077A0FB mov [eax], edi
    CallAt(c, 0x00763580, 0x0077A102);  // 0077A0FD call 0x00763580
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0077A102 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0077A104 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0077A131;  // 0077A109 jz 0x0077A131
    Push(c, c.ecx);  // 0077A10B push ecx
    c.eax = c.esp;  // 0077A10C mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 0077A10E mov [esp+0x60], esp
    W32(c.eax, c.edi);  // 0077A112 mov [eax], edi
    CallAt(c, 0x00763530, 0x0077A119);  // 0077A114 call 0x00763530
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0077A119 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0077A11B add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0077A131;  // 0077A120 jz 0x0077A131
    Push(c, 0xA79D83C5u);  // 0077A122 push 0xA79D83C5
    Push(c, c.edi);  // 0077A127 push edi
    CallAt(c, R32(0x9221A4u), 0x0077A12E);  // 0077A128 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0077A12E add esp, 0x08
loc_0077A131:
    c.ebp = R32(c.esp + 0x60u);  // 0077A131 mov ebp, [esp+0x60]
    c.edx = c.esp + 0x64u;  // 0077A135 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0077A139 push edx
    Push(c, c.ebp);  // 0077A13A push ebp
    Push(c, c.edi);  // 0077A13B push edi
    CallAt(c, R32(0x9228CCu), 0x0077A142);  // 0077A13C call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 0077A142 add esp, 0x0C
loc_0077A145:
    c.eax = 0x3D70A110u;  // 0077A145 mov eax, 0x3D70A110
    Push(c, c.eax);  // 0077A14A push eax
    Push(c, c.ecx);  // 0077A14B push ecx
    c.eax = c.esp;  // 0077A14C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0077A14E mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 0077A152 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0077A159);  // 0077A154 call 0x0011E570
    Push(c, 0x32u);  // 0077A159 push 0x32
    Push(c, 0x0u);  // 0077A15B push 0x00
    CallAt(c, R32(0x922234u), 0x0077A163);  // 0077A15D call [0x00922234]
    c.esp = c.esp + 0x10u;  // 0077A163 add esp, 0x10
    c.ebx = c.eax;  // 0077A166 mov ebx, eax
    goto loc_0077A170;  // 0077A168 jmp 0x0077A170
loc_0077A170:
    c.ecx = R32(c.esp + 0x64u);  // 0077A170 mov ecx, [esp+0x64]
    c.edx = R32(c.esp + 0x68u);  // 0077A174 mov edx, [esp+0x68]
    c.esp = c.esp - 0xCu;  // 0077A178 sub esp, 0x0C
    c.eax = c.esp;  // 0077A17B mov eax, esp
    W32(c.eax, c.ecx);  // 0077A17D mov [eax], ecx
    c.ecx = R32(c.esp + 0x78u);  // 0077A17F mov ecx, [esp+0x78]
    Push(c, c.ecx);  // 0077A183 push ecx
    W32(c.eax + 0x4u, c.edx);  // 0077A184 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0077A187 mov [eax+0x08], ecx
    c.ecx = c.esp;  // 0077A18A mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0077A18C mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0077A190 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0077A19A);  // 0077A195 call 0x0011D5E0
    Push(c, c.ecx);  // 0077A19A push ecx
    c.eax = c.esp;  // 0077A19B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0077A19D mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0077A1A1 push ecx
    W32(c.eax, c.ebp);  // 0077A1A2 mov [eax], ebp
    c.eax = c.esp;  // 0077A1A4 mov eax, esp
    c.edx = c.esp + 0x74u;  // 0077A1A6 lea edx, [esp+0x74]
    W32(c.esp + 0x30u, c.esp);  // 0077A1AA mov [esp+0x30], esp
    Push(c, c.edx);  // 0077A1AE push edx
    W32(c.eax, c.edi);  // 0077A1AF mov [eax], edi
    CallAt(c, 0x00761410, 0x0077A1B6);  // 0077A1B1 call 0x00761410
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0077A1B6 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 0077A1B8 add esp, 0x1C
    if ((c.ecx & 0xFF) == 0) {  // 0077A1BD jnz 0x0077A1CE
        Push(c, 0x3F800000u);  // 0077A1BF push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x0077A1C9);  // 0077A1C4 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0077A1C9 add esp, 0x04
        goto loc_0077A170;  // 0077A1CC jmp 0x0077A170
    }
    Push(c, 0x83AB88u);  // 0077A1CE push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0077A1D3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0077A1DC);  // 0077A1D7 call 0x0011EB50
    c.eax = c.esp + 0x40u;  // 0077A1DC lea eax, [esp+0x40]
    Push(c, c.ebp);  // 0077A1E0 push ebp
    Push(c, c.eax);  // 0077A1E1 push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 0077A1E2 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x922B20u), 0x0077A1F0);  // 0077A1EA call [0x00922B20]
    c.ecx = R32(c.eax);  // 0077A1F0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0077A1F2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0077A1F5 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 0077A1F8 movss xmm0, dword ptr [esp+0x74]
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 0077A1FE movss xmm1, dword ptr [esp+0x70]
    LoadSS(c, 2, R32(c.esp + 0x6Cu));  // 0077A204 movss xmm2, dword ptr [esp+0x6C]
    W32(c.esp + 0x24u, c.ecx);  // 0077A20A mov [esp+0x24], ecx
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x24u));  // 0077A20E addss xmm2, [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 0077A214 mov [esp+0x28], edx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 0077A218 addss xmm1, [esp+0x28]
    Push(c, 0x0u);  // 0077A21E push 0x00
    c.ecx = c.esp + 0x34u;  // 0077A220 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0077A224 push ecx
    c.edx = c.esp + 0x24u;  // 0077A225 lea edx, [esp+0x24]
    W32(c.esp + 0x34u, c.eax);  // 0077A229 mov [esp+0x34], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 0077A22D addss xmm0, [esp+0x34]
    Push(c, c.edx);  // 0077A233 push edx
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 0077A234 movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0077A23A movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0077A240 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222F0u), 0x0077A24C);  // 0077A246 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0077A24C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0077A24F lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0077A253 mov esi, eax
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0077A255 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077A262);  // 0077A25D call 0x0011D640
    c.xmm[1] = X86Xmm{};  // 0077A262 xorps xmm1, xmm1
    c.eax = c.esp + 0x34u;  // 0077A265 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0077A269 push eax
    Push(c, c.esi);  // 0077A26A push esi
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 0077A26B cvtsi2ss xmm0, ebx
    Push(c, c.edi);  // 0077A26F push edi
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0077A270 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0077A276 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0077A27C movss [esp+0x48], xmm0
    CallAt(c, R32(0x9228CCu), 0x0077A288);  // 0077A282 call [0x009228CC]
    Push(c, 0x40600000u);  // 0077A288 push 0x40600000
    Push(c, 0x3FC00000u);  // 0077A28D push 0x3FC00000
    CallAt(c, R32(0x922238u), 0x0077A298);  // 0077A292 call [0x00922238]
    FstpF(c, c.esp + 0x10u);  // 0077A298 fstp [esp+0x10]
    c.esp = c.esp + 0x10u;  // 0077A29C add esp, 0x10
    CallAt(c, 0x0011E4F0, 0x0077A2A4);  // 0077A29F call 0x0011E4F0
    Push(c, 0x40C72AF4u);  // 0077A2A4 push 0x40C72AF4
    Push(c, c.edi);  // 0077A2A9 push edi
    CallAt(c, R32(0x9221A4u), 0x0077A2B0);  // 0077A2AA call [0x009221A4]
    Push(c, 0x3F800000u);  // 0077A2B0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0077A2BA);  // 0077A2B5 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0077A2BA add esp, 0x0C
    c.eax = c.esp;  // 0077A2BD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0077A2BF mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0077A2C3 push ecx
    W32(c.eax, c.esi);  // 0077A2C4 mov [eax], esi
    c.eax = c.esp;  // 0077A2C6 mov eax, esp
    c.ecx = c.esp + 0x1Bu;  // 0077A2C8 lea ecx, [esp+0x1B]
    W32(c.esp + 0x20u, c.esp);  // 0077A2CC mov [esp+0x20], esp
    Push(c, c.ecx);  // 0077A2D0 push ecx
    W32(c.eax, c.edi);  // 0077A2D1 mov [eax], edi
    CallAt(c, 0x007798D0, 0x0077A2D8);  // 0077A2D3 call 0x007798D0
    c.esp = c.esp + 0xCu;  // 0077A2D8 add esp, 0x0C
    Push(c, 0x3FC00000u);  // 0077A2DB push 0x3FC00000
    c.eax = 0x6EE43305u;  // 0077A2E0 mov eax, 0x6EE43305
    Push(c, c.eax);  // 0077A2E5 push eax
    Push(c, c.ecx);  // 0077A2E6 push ecx
    c.eax = c.esp;  // 0077A2E7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0077A2E9 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0077A2ED mov [eax], edi
    CallAt(c, 0x0011E5E0, 0x0077A2F4);  // 0077A2EF call 0x0011E5E0
    c.edx = c.esp + 0x70u;  // 0077A2F4 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0077A2F8 push edx
    Push(c, c.ebp);  // 0077A2F9 push ebp
    Push(c, c.edi);  // 0077A2FA push edi
    CallAt(c, R32(0x9228CCu), 0x0077A301);  // 0077A2FB call [0x009228CC]
    Push(c, c.esi);  // 0077A301 push esi
    CallAt(c, R32(0x922540u), 0x0077A308);  // 0077A302 call [0x00922540]
    Push(c, c.ebp);  // 0077A308 push ebp
    CallAt(c, R32(0x922210u), 0x0077A30F);  // 0077A309 call [0x00922210]
    c.esp = c.esp + 0x20u;  // 0077A30F add esp, 0x20
    if (c.eax != 0) goto loc_0077A145;  // 0077A314 jnz 0x0077A145
loc_0077A31A:
    c.ecx = R32(c.esp + 0x4Cu);  // 0077A31A mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 0077A31E pop edi
    c.esi = Pop(c);  // 0077A31F pop esi
    c.ebp = Pop(c);  // 0077A320 pop ebp
    W32(c.fs_base, c.ecx);  // 0077A321 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077A328 pop ebx
    c.esp = c.esp + 0x48u;  // 0077A329 add esp, 0x48
    return Ret(c);  // 0077A32C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0077A050) { decomp::BroLvl_buchholz_ScrIface_Jump9E8_ScriptKeyTable_Find_script_origin(ctx); }
