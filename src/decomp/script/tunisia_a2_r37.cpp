// script / TUNISIA mission section, agent 2 round 37: tunisia level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_tunisia_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40_ScrEnt_GetTarget_vehicle_explode (004C40B0): calls BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage; in an SEH frame, its script strings released
void BroLvl_tunisia_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40_ScrEnt_GetTarget_vehicle_explode(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C40B0 push 0xFFFFFFFF
    Push(c, 0x34445Du);  // 004C40B2 push 0x34445D
    c.eax = R32(c.fs_base);  // 004C40B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C40BD push eax
    W32(c.fs_base, c.esp);  // 004C40BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 004C40C5 sub esp, 0x24
    c.eax = R32(0x922EC0u);  // 004C40C8 mov eax, [0x00922EC0]
    Push(c, c.esi);  // 004C40CD push esi
    Push(c, c.edi);  // 004C40CE push edi
    c.edi = R32(c.esp + 0x3Cu);  // 004C40CF mov edi, [esp+0x3C]
    W32(c.esp + 0xCu, c.eax);  // 004C40D3 mov [esp+0x0C], eax
    W32(c.esp + 0x8u, 0x0u);  // 004C40D7 mov dword ptr [esp+0x08], 0x00
    c.esi = 0xCE270885u;  // 004C40DF mov esi, 0xCE270885
loc_004C40E4:
    c.ecx = c.esp + 0x8u;  // 004C40E4 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004C40E8 push ecx
    c.edx = c.esp + 0x10u;  // 004C40E9 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C40ED push edx
    Push(c, c.esi);  // 004C40EE push esi
    Push(c, c.ecx);  // 004C40EF push ecx
    c.eax = c.esp;  // 004C40F0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004C40F2 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 004C40F6 mov [eax], edi
    CallAt(c, 0x0045CF40, 0x004C40FD);  // 004C40F8 call 0x0045CF40
    c.eax = R32(c.esp + 0x18u);  // 004C40FD mov eax, [esp+0x18]
    c.ecx = R32(0x921D88u);  // 004C4101 mov ecx, [0x00921D88]
    c.esp = c.esp + 0x10u;  // 004C4107 add esp, 0x10
    if (c.eax != c.ecx) {  // 004C410C jz 0x004C411C
        c.ecx = R32(0x921D6Cu);  // 004C410E mov ecx, [0x00921D6C]
        if (c.eax != R32(c.ecx + 0x6ECu)) goto loc_004C40E4;  // 004C411A jnz 0x004C40E4
    }
    c.edx = c.esp + 0xCu;  // 004C411C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004C4120 push edx
    c.ecx = c.esp + 0x40u;  // 004C4121 lea ecx, [esp+0x40]
    CallAt(c, 0x00119E50, 0x004C412A);  // 004C4125 call 0x00119E50
    Push(c, 0x0u);  // 004C412A push 0x00
    Push(c, 0x0u);  // 004C412C push 0x00
    Push(c, 0x0u);  // 004C412E push 0x00
    Push(c, 0xD786B4Cu);  // 004C4130 push 0xD786B4C
    Push(c, c.eax);  // 004C4135 push eax
    W32(c.esp + 0x48u, 0x0u);  // 004C4136 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x9221C4u), 0x004C4144);  // 004C413E call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004C4144 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004C4147 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C414A lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004C414E mov esi, eax
    W32(c.esp + 0x34u, c.edi);  // 004C4150 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x004C4159);  // 004C4154 call 0x0011D640
    Push(c, 0x7F4E40u);  // 004C4159 push 0x7F4E40
    c.ecx = c.esp + 0x40u;  // 004C415E lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x004C4167);  // 004C4162 call 0x0011EB50
    Push(c, 0x0u);  // 004C4167 push 0x00
    Push(c, 0x0u);  // 004C4169 push 0x00
    Push(c, 0x0u);  // 004C416B push 0x00
    c.eax = c.esp + 0x48u;  // 004C416D lea eax, [esp+0x48]
    Push(c, c.eax);  // 004C4171 push eax
    Push(c, c.esi);  // 004C4172 push esi
    W32(c.esp + 0x48u, 0x1u);  // 004C4173 mov dword ptr [esp+0x48], 0x01
    CallAt(c, R32(0x9221DCu), 0x004C4181);  // 004C417B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C4181 add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 004C4184 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.edi);  // 004C4188 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x004C4191);  // 004C418C call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 004C4191 lea ecx, [esp+0x20]
    Push(c, c.esi);  // 004C4195 push esi
    Push(c, c.ecx);  // 004C4196 push ecx
    CallAt(c, R32(0x922B20u), 0x004C419D);  // 004C4197 call [0x00922B20]
    c.edx = R32(c.eax);  // 004C419D mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 004C419F mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004C41A3 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 004C41A6 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 004C41AA mov edx, [eax+0x08]
    Push(c, c.esi);  // 004C41AD push esi
    W32(c.esp + 0x28u, c.edx);  // 004C41AE mov [esp+0x28], edx
    CallAt(c, R32(0x922B90u), 0x004C41B8);  // 004C41B2 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 004C41B8 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 004C41BB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004C41BF push ecx
    c.eax = c.eax + 0x32u;  // 004C41C0 add eax, 0x32
    Push(c, c.ecx);  // 004C41C3 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004C41C4 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 004C41C8 movss [esp], xmm0
    Push(c, c.esi);  // 004C41CD push esi
    CallAt(c, R32(0x922558u), 0x004C41D4);  // 004C41CE call [0x00922558]
    c.ecx = R32(c.esp + 0x38u);  // 004C41D4 mov ecx, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 004C41D8 add esp, 0x0C
    c.edi = Pop(c);  // 004C41DB pop edi
    W32(c.fs_base, c.ecx);  // 004C41DC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004C41E3 pop esi
    c.esp = c.esp + 0x30u;  // 004C41E4 add esp, 0x30
    return Ret(c);  // 004C41E7 ret
}

// BroLvl_tunisia_Wait_GetEntArray (004C6F10): calls Scr_Wait, Scr_GetEntArray, DynArray_Resize (2 times), the script interface's GScr_IsAlive, Scr_Free; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_tunisia_Wait_GetEntArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C6F10 push 0xFFFFFFFF
    Push(c, 0x344729u);  // 004C6F12 push 0x344729
    c.eax = R32(c.fs_base);  // 004C6F17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C6F1D push eax
    W32(c.fs_base, c.esp);  // 004C6F1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004C6F25 sub esp, 0x0C
    Push(c, c.ebx);  // 004C6F28 push ebx
    Push(c, c.ebp);  // 004C6F29 push ebp
    Push(c, c.esi);  // 004C6F2A push esi
    Push(c, c.edi);  // 004C6F2B push edi
    c.ebx = 0u;  // 004C6F2C xor ebx, ebx
    W32(c.esp + 0x24u, c.ebx);  // 004C6F2E mov [esp+0x24], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004C6F32 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004C6F36 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 004C6F3A mov [esp+0x18], ebx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 004C6F3E mov byte ptr [esp+0x24], 0x01
loc_004C6F43:
    Push(c, 0x3F800000u);  // 004C6F43 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004C6F4D);  // 004C6F48 call 0x0011E4F0
    Push(c, c.ebx);  // 004C6F4D push ebx
    c.eax = c.esp + 0x18u;  // 004C6F4E lea eax, [esp+0x18]
    Push(c, c.eax);  // 004C6F52 push eax
    c.eax = 0x2D36ED4Eu;  // 004C6F53 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004C6F58 push eax
    c.ecx = c.esp + 0x3Cu;  // 004C6F59 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004C6F5D push ecx
    CallAt(c, 0x0011F5D0, 0x004C6F63);  // 004C6F5E call 0x0011F5D0
    c.eax = R32(c.esp + 0x28u);  // 004C6F63 mov eax, [esp+0x28]
    c.esp = c.esp + 0x14u;  // 004C6F67 add esp, 0x14
    if (c.eax == c.ebx) goto loc_004C7018;  // 004C6F6C jz 0x004C7018
    c.ecx = R32(c.esp + 0x18u);  // 004C6F72 mov ecx, [esp+0x18]
    c.eax = 0u;  // 004C6F76 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C6F7A setnle al
    if (c.eax == c.ebx) goto loc_004C7018;  // 004C6F7F jz 0x004C7018
    c.edi = 0u;  // 004C6F85 xor edi, edi
    c.esi = 0x1u;  // 004C6F87 mov esi, 0x01
    c.esp = c.esp;  // 004C6F8C lea esp, [esp]
loc_004C6F90:
    c.ebp = c.esi - 0x1u;  // 004C6F90 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 004C6F95 jnb 0x004C6FA0
        c.edx = R32(c.esp + 0x10u);  // 004C6F97 mov edx, [esp+0x10]
        c.eax = c.edi + c.edx * 1;  // 004C6F9B lea eax, [edi+edx*1]
        goto loc_004C6FB5;  // 004C6F9E jmp 0x004C6FB5
    }
    c.eax = c.esi + 0x3u;  // 004C6FA0 lea eax, [esi+0x03]
    Push(c, c.eax);  // 004C6FA3 push eax
    Push(c, c.esi);  // 004C6FA4 push esi
    c.ecx = c.esp + 0x18u;  // 004C6FA5 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x004C6FAE);  // 004C6FA9 call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 004C6FAE mov ecx, [esp+0x10]
    c.eax = c.edi + c.ecx * 1;  // 004C6FB2 lea eax, [edi+ecx*1]
loc_004C6FB5:
    c.edx = R32(c.eax);  // 004C6FB5 mov edx, [eax]
    Push(c, c.edx);  // 004C6FB7 push edx
    CallAt(c, R32(0x922214u), 0x004C6FBE);  // 004C6FB8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C6FBE add esp, 0x04
    if (c.eax == 0) goto loc_004C6FFC;  // 004C6FC3 jz 0x004C6FFC
    if (c.ebp < R32(c.esp + 0x18u)) {  // 004C6FC9 jnb 0x004C6FD3
        c.eax = R32(c.esp + 0x10u);  // 004C6FCB mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 004C6FCF add eax, edi
        goto loc_004C6FE8;  // 004C6FD1 jmp 0x004C6FE8
    }
    c.ecx = c.esi + 0x3u;  // 004C6FD3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004C6FD6 push ecx
    Push(c, c.esi);  // 004C6FD7 push esi
    c.ecx = c.esp + 0x18u;  // 004C6FD8 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x004C6FE1);  // 004C6FDC call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 004C6FE1 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 004C6FE5 lea eax, [edi+edx*1]
loc_004C6FE8:
    c.eax = R32(c.eax);  // 004C6FE8 mov eax, [eax]
    Push(c, c.eax);  // 004C6FEA push eax
    CallAt(c, R32(0x922210u), 0x004C6FF1);  // 004C6FEB call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C6FF1 add esp, 0x04
    if (c.eax != 0) goto loc_004C6F43;  // 004C6FF6 jnz 0x004C6F43
loc_004C6FFC:
    c.ecx = R32(c.esp + 0x18u);  // 004C6FFC mov ecx, [esp+0x18]
    c.esi = c.esi + 1u;  // 004C7000 inc esi
    c.edx = 0u;  // 004C7001 xor edx, edx
    c.eax = c.esi - 0x1u;  // 004C7003 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 004C7006 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 004C700B setl dl
    c.eax = c.edx;  // 004C700E mov eax, edx
    if (c.eax != c.ebx) goto loc_004C6F90;  // 004C7012 jnz 0x004C6F90
loc_004C7018:
    c.eax = R32(c.esp + 0x10u);  // 004C7018 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 004C701C pop edi
    c.esi = Pop(c);  // 004C701D pop esi
    c.ebp = Pop(c);  // 004C701E pop ebp
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C701F mov byte ptr [esp+0x18], bl
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);  // 004C7025 pop ebx
    if (ua != ub) {  // 004C7026 jz 0x004C7031
        Push(c, c.eax);  // 004C7028 push eax
        CallAt(c, 0x002F5E10, 0x004C702E);  // 004C7029 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C702E add esp, 0x04
    }
    c.ecx = c.esp + 0x1Cu;  // 004C7031 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004C7035 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C7042);  // 004C703D call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004C7042 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004C7046 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 004C704D add esp, 0x18
    return Ret(c);  // 004C7050 ret
}

// BroLvl_tunisia_Wait_GetEntArray_event4_warningshot (004CDB80): calls Scr_Wait, the script interface's GScr_GetEntArray ("event4_warningshot"), the script interface's GScr_PlaySound ("vehicle_explode_a_p1"), the script interface's GScr_IsAlive, BroLvl_tunisia_FlakDeath, BroLvl_tunisia_Event3TankWait, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x40000000, 0xF8CD4F95, 0xB4CDAB6D); sets to 1 the byte +0x8A0 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_tunisia_Wait_GetEntArray_event4_warningshot(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004CDB80 push 0xFFFFFFFF
    Push(c, 0x344DF0u);  // 004CDB82 push 0x344DF0
    c.eax = R32(c.fs_base);  // 004CDB87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004CDB8D push eax
    W32(c.fs_base, c.esp);  // 004CDB8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004CDB95 sub esp, 0x08
    Push(c, c.esi);  // 004CDB98 push esi
    Push(c, 0x40000000u);  // 004CDB99 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004CDBA3);  // 004CDB9E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CDBA3 add esp, 0x04
    Push(c, 0x7FEBB0u);  // 004CDBA6 push 0x7FEBB0
    c.ecx = c.esp + 0x8u;  // 004CDBAB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004CDBB4);  // 004CDBAF call 0x0011EB50
    Push(c, 0x0u);  // 004CDBB4 push 0x00
    Push(c, 0x0u);  // 004CDBB6 push 0x00
    Push(c, 0x0u);  // 004CDBB8 push 0x00
    c.eax = c.esp + 0x10u;  // 004CDBBA lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004CDBBE push 0xD786B4C
    Push(c, c.eax);  // 004CDBC3 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004CDBC4 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004CDBD2);  // 004CDBCC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004CDBD2 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004CDBD5 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004CDBD9 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004CDBDB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CDBE8);  // 004CDBE3 call 0x0011D640
    Push(c, c.esi);  // 004CDBE8 push esi
    CallAt(c, R32(0x922214u), 0x004CDBEF);  // 004CDBE9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CDBEF add esp, 0x04
    if (c.eax == 0) goto loc_004CDC7F;  // 004CDBF4 jz 0x004CDC7F
    Push(c, 0x7FDF88u);  // 004CDBFA push 0x7FDF88
    c.ecx = c.esp + 0xCu;  // 004CDBFF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004CDC08);  // 004CDC03 call 0x0011EB50
    Push(c, 0x0u);  // 004CDC08 push 0x00
    Push(c, 0x0u);  // 004CDC0A push 0x00
    Push(c, 0x0u);  // 004CDC0C push 0x00
    c.ecx = c.esp + 0x14u;  // 004CDC0E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004CDC12 push ecx
    Push(c, c.esi);  // 004CDC13 push esi
    W32(c.esp + 0x28u, 0x1u);  // 004CDC14 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x004CDC22);  // 004CDC1C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004CDC22 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004CDC25 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004CDC29 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CDC36);  // 004CDC31 call 0x0011D640
    c.edx = R32(0x921D6Cu);  // 004CDC36 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8F4u);  // 004CDC3C mov eax, [edx+0x8F4]
    Push(c, c.eax);  // 004CDC42 push eax
    CallAt(c, R32(0x922210u), 0x004CDC49);  // 004CDC43 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CDC49 add esp, 0x04
    if (c.eax == 0) goto loc_004CDC7F;  // 004CDC4E jz 0x004CDC7F
    Push(c, c.ecx);  // 004CDC50 push ecx
    c.ecx = R32(0x921D6Cu);  // 004CDC51 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x8F4u);  // 004CDC57 mov edx, [ecx+0x8F4]
    c.eax = c.esp;  // 004CDC5D mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004CDC5F mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 004CDC63 mov [eax], edx
    CallAt(c, 0x004CADD0, 0x004CDC6A);  // 004CDC65 call 0x004CADD0
    c.eax = R32(0x921D6Cu);  // 004CDC6A mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x900u);  // 004CDC6F mov ecx, [eax+0x900]
    c.esp = c.esp + 0x4u;  // 004CDC75 add esp, 0x04
    c.ecx = c.ecx + 1u;  // 004CDC78 inc ecx
    W32(c.eax + 0x900u, c.ecx);  // 004CDC79 mov [eax+0x900], ecx
loc_004CDC7F:
    CallAt(c, 0x004BC0C0, 0x004CDC84);  // 004CDC7F call 0x004BC0C0
    c.eax = R32(0x921D6Cu);  // 004CDC84 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CDC8B jz 0x004CDC92
        c.eax = c.eax + 0x4u;  // 004CDC8D add eax, 0x04
        goto loc_004CDC94;  // 004CDC90 jmp 0x004CDC94
    }
    c.eax = 0u;  // 004CDC92 xor eax, eax
loc_004CDC94:
    c.eax = R32(c.eax);  // 004CDC94 mov eax, [eax]
    Push(c, 0xF8CD4F95u);  // 004CDC96 push 0xF8CD4F95
    Push(c, c.eax);  // 004CDC9B push eax
    CallAt(c, R32(0x9221A4u), 0x004CDCA2);  // 004CDC9C call [0x009221A4]
    c.ecx = R32(0x921D6Cu);  // 004CDCA2 mov ecx, [0x00921D6C]
    Push(c, 0x40000000u);  // 004CDCA8 push 0x40000000
    W8(c.ecx + 0x8A0u, uint8_t(0x1u));  // 004CDCAD mov byte ptr [ecx+0x8A0], 0x01
    CallAt(c, 0x0011E4F0, 0x004CDCB9);  // 004CDCB4 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004CDCB9 mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004CDCBE add esp, 0x0C
    if (c.eax != 0) {  // 004CDCC3 jz 0x004CDCCA
        c.eax = c.eax + 0x4u;  // 004CDCC5 add eax, 0x04
        goto loc_004CDCCC;  // 004CDCC8 jmp 0x004CDCCC
    }
    c.eax = 0u;  // 004CDCCA xor eax, eax
loc_004CDCCC:
    c.edx = R32(c.eax);  // 004CDCCC mov edx, [eax]
    Push(c, 0xB4CDAB6Du);  // 004CDCCE push 0xB4CDAB6D
    Push(c, c.edx);  // 004CDCD3 push edx
    CallAt(c, R32(0x9221A4u), 0x004CDCDA);  // 004CDCD4 call [0x009221A4]
    c.ecx = R32(c.esp + 0x14u);  // 004CDCDA mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 004CDCDE add esp, 0x08
    W32(c.fs_base, c.ecx);  // 004CDCE1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004CDCE8 pop esi
    c.esp = c.esp + 0x14u;  // 004CDCE9 add esp, 0x14
    return Ret(c);  // 004CDCEC ret
}

// BroLvl_tunisia_VarsD_Set_StartThreadFunctor1 (004D4400): calls the script interface's BroLvl_prologue_VarsD_Set (2 times), Scr_StartThreadFunctor1, ScrField_script_accuracy, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_StartThreadFunctor1, the script interface's BroLvl_prologue_VarsD_Get, the script interface's GScr_Vehicle_SetSpeed, Scr_Wait, the script interface's BroLvl_prologue_VarsD_Get, the script interface's GScr_Vehicle_SetSpeedMode2; threads of BroLvl_tunisia_Event2PanzerschreckGuys, BroLvl_tunisia_TurretThink
void BroLvl_tunisia_VarsD_Set_StartThreadFunctor1(X86Context& c) {
    Push(c, c.ecx);  // 004D4400 push ecx
    Push(c, c.esi);  // 004D4401 push esi
    c.esi = R32(c.esp + 0x10u);  // 004D4402 mov esi, [esp+0x10]
    Push(c, c.edi);  // 004D4406 push edi
    Push(c, 0x1u);  // 004D4407 push 0x01
    Push(c, 0xFEFDB41Bu);  // 004D4409 push 0xFEFDB41B
    Push(c, c.esi);  // 004D440E push esi
    CallAt(c, R32(0x92297Cu), 0x004D4415);  // 004D440F call [0x0092297C]
    Push(c, 0x1u);  // 004D4415 push 0x01
    Push(c, 0x37FF641Au);  // 004D4417 push 0x37FF641A
    Push(c, c.esi);  // 004D441C push esi
    CallAt(c, R32(0x92297Cu), 0x004D4423);  // 004D441D call [0x0092297C]
    c.ecx = R32(0x921D6Cu);  // 004D4423 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x858u);  // 004D4429 mov edx, [ecx+0x858]
    c.esp = c.esp + 0x14u;  // 004D442F add esp, 0x14
    c.eax = c.esp;  // 004D4432 mov eax, esp
    Push(c, 0x4CC2B0u);  // 004D4434 push 0x4CC2B0
    Push(c, 0x0u);  // 004D4439 push 0x00
    Push(c, 0x0u);  // 004D443B push 0x00
    Push(c, 0x0u);  // 004D443D push 0x00
    Push(c, 0x0u);  // 004D443F push 0x00
    W32(c.eax, c.edx);  // 004D4441 mov [eax], edx
    CallAt(c, 0x0011A910, 0x004D4448);  // 004D4443 call 0x0011A910
    c.ecx = R32(0x921D6Cu);  // 004D4448 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x858u);  // 004D444E mov edx, [ecx+0x858]
    c.esp = c.esp + 0x14u;  // 004D4454 add esp, 0x14
    c.eax = c.esp;  // 004D4457 mov eax, esp
    W32(c.eax, c.edx);  // 004D4459 mov [eax], edx
    CallAt(c, 0x00192770, 0x004D4460);  // 004D445B call 0x00192770
    LoadSS(c, 0, R32(0x83F11Cu));  // 004D4460 movss xmm0, dword ptr [0x0083F11C]
    W32(c.eax, c.xmm[0].u[0]);  // 004D4468 movss [eax], xmm0
    c.eax = R32(0x921D6Cu);  // 004D446C mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x858u);  // 004D4471 mov eax, [eax+0x858]
    Push(c, c.eax);  // 004D4477 push eax
    CallAt(c, 0x0011DB20, 0x004D447D);  // 004D4478 call 0x0011DB20
    c.edi = c.eax;  // 004D447D mov edi, eax
    c.esp = c.esp + 0x8u;  // 004D447F add esp, 0x08
    if (c.edi == 0) {  // 004D4484 jnz 0x004D448B
        c.edi = 0x922E94u;  // 004D4486 mov edi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004D448B push 0xEFB05F93
    c.ecx = c.edi;  // 004D4490 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004D4497);  // 004D4492 call 0x0011DB70
    if (c.eax == 0) {  // 004D4499 jnz 0x004D44BA
        LoadSS(c, 0, R32(0x922EACu));  // 004D449B movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 004D44A3 movss [esp+0x08], xmm0
        c.ecx = R32(c.esp + 0x8u);  // 004D44A9 mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 004D44AD push ecx
        Push(c, 0xEFB05F93u);  // 004D44AE push 0xEFB05F93
        c.ecx = c.edi;  // 004D44B3 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004D44BA);  // 004D44B5 call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 004D44BA movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 004D44C2 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 004D44C3 movss [eax], xmm0
    c.edx = R32(0x921D6Cu);  // 004D44C7 mov edx, [0x00921D6C]
    c.ecx = R32(c.edx + 0x858u);  // 004D44CD mov ecx, [edx+0x858]
    c.eax = c.esp;  // 004D44D3 mov eax, esp
    Push(c, 0x4CEFF0u);  // 004D44D5 push 0x4CEFF0
    Push(c, 0x0u);  // 004D44DA push 0x00
    Push(c, 0x0u);  // 004D44DC push 0x00
    Push(c, 0x0u);  // 004D44DE push 0x00
    Push(c, 0x0u);  // 004D44E0 push 0x00
    W32(c.eax, c.ecx);  // 004D44E2 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004D44E9);  // 004D44E4 call 0x0011A910
    Push(c, 0x37FF641Au);  // 004D44E9 push 0x37FF641A
    Push(c, c.esi);  // 004D44EE push esi
    CallAt(c, R32(0x922980u), 0x004D44F5);  // 004D44EF call [0x00922980]
    c.edi = R32(c.esp + 0x30u);  // 004D44F5 mov edi, [esp+0x30]
    c.esp = c.esp + 0x20u;  // 004D44F9 add esp, 0x20
    if (c.eax != 0x1u) goto loc_004D452D;  // 004D44FF jnz 0x004D452D
loc_004D4501:
    Push(c, 0x41700000u);  // 004D4501 push 0x41700000
    Push(c, 0x0u);  // 004D4506 push 0x00
    Push(c, c.edi);  // 004D4508 push edi
    CallAt(c, R32(0x922890u), 0x004D450F);  // 004D4509 call [0x00922890]
    Push(c, 0x3F800000u);  // 004D450F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004D4519);  // 004D4514 call 0x0011E4F0
    Push(c, 0x37FF641Au);  // 004D4519 push 0x37FF641A
    Push(c, c.esi);  // 004D451E push esi
    CallAt(c, R32(0x922980u), 0x004D4525);  // 004D451F call [0x00922980]
    c.esp = c.esp + 0x18u;  // 004D4525 add esp, 0x18
    if (c.eax == 0x1u) goto loc_004D4501;  // 004D452B jz 0x004D4501
loc_004D452D:
    Push(c, 0x41700000u);  // 004D452D push 0x41700000
    Push(c, c.edi);  // 004D4532 push edi
    CallAt(c, R32(0x922894u), 0x004D4539);  // 004D4533 call [0x00922894]
    c.esp = c.esp + 0x8u;  // 004D4539 add esp, 0x08
    c.edi = Pop(c);  // 004D453C pop edi
    c.esi = Pop(c);  // 004D453D pop esi
    c.ecx = Pop(c);  // 004D453E pop ecx
    return Ret(c);  // 004D453F ret
}

// BroLvl_tunisia_EndOn_PlaySound_mf_88_dust_kick (004DC5E0): calls the script interface's Scr_EndOn, the script interface's GScr_PlaySound ("mf_88_dust_kick"), 0x4DC3F0, the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's Scr_RandomInt ("flak_burst"), DynArray_Resize, the script interface's GScr_PlaySound, the script interface's Scr_RandomFloatRange, Scr_Wait; sets to 1 the byte +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_tunisia_EndOn_PlaySound_mf_88_dust_kick(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004DC5E0 push 0xFFFFFFFF
    Push(c, 0x3456A3u);  // 004DC5E2 push 0x3456A3
    c.eax = R32(c.fs_base);  // 004DC5E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004DC5ED push eax
    W32(c.fs_base, c.esp);  // 004DC5EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004DC5F5 sub esp, 0x10
    Push(c, c.ebx);  // 004DC5F8 push ebx
    Push(c, c.ebp);  // 004DC5F9 push ebp
    Push(c, c.esi);  // 004DC5FA push esi
    Push(c, c.edi);  // 004DC5FB push edi
    c.edi = R32(c.esp + 0x30u);  // 004DC5FC mov edi, [esp+0x30]
    Push(c, 0xA79D83C5u);  // 004DC600 push 0xA79D83C5
    Push(c, c.edi);  // 004DC605 push edi
    W32(c.esp + 0x30u, 0x0u);  // 004DC606 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x922188u), 0x004DC614);  // 004DC60E call [0x00922188]
    c.eax = R32(c.esp + 0x44u);  // 004DC614 mov eax, [esp+0x44]
    c.ebx = R32(c.esp + 0x3Cu);  // 004DC618 mov ebx, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 004DC61C add esp, 0x08
    W32(c.esp + 0x18u, c.eax);  // 004DC61F mov [esp+0x18], eax
    goto loc_004DC630;  // 004DC623 jmp 0x004DC630
loc_004DC630:
    Push(c, 0x7FF3E8u);  // 004DC630 push 0x7FF3E8
    c.ecx = c.esp + 0x14u;  // 004DC635 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004DC63E);  // 004DC639 call 0x0011EB50
    Push(c, 0x0u);  // 004DC63E push 0x00
    Push(c, 0x0u);  // 004DC640 push 0x00
    Push(c, 0x0u);  // 004DC642 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004DC644 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004DC648 push ecx
    Push(c, c.edi);  // 004DC649 push edi
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 004DC64A mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221DCu), 0x004DC655);  // 004DC64F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004DC655 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004DC658 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 004DC65C mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x004DC666);  // 004DC661 call 0x0011D640
    Push(c, c.ecx);  // 004DC666 push ecx
    c.eax = c.esp;  // 004DC667 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004DC669 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004DC66D push ecx
    W32(c.eax, c.edi);  // 004DC66E mov [eax], edi
    c.eax = c.esp;  // 004DC670 mov eax, esp
    c.edx = c.esp + 0x38u;  // 004DC672 lea edx, [esp+0x38]
    W32(c.esp + 0x24u, c.esp);  // 004DC676 mov [esp+0x24], esp
    Push(c, c.edx);  // 004DC67A push edx
    W32(c.eax, c.edi);  // 004DC67B mov [eax], edi
    CallAt(c, 0x004DC3F0, 0x004DC682);  // 004DC67D call 0x004DC3F0
    c.esp = c.esp + 0xCu;  // 004DC682 add esp, 0x0C
    c.ebp = 0x3u;  // 004DC685 mov ebp, 0x03
    c.ebx = c.ebx;  // 004DC68A lea ebx, [ebx]
loc_004DC690:
    Push(c, 0x3E99999Au);  // 004DC690 push 0x3E99999A
    Push(c, 0x3DCCCCCDu);  // 004DC695 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x004DC6A0);  // 004DC69A call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 004DC6A0 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 004DC6A4 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x004DC6AC);  // 004DC6A7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004DC6AC add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004DC6AF push 0x7F5DC0
    c.ecx = c.esp + 0x18u;  // 004DC6B4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004DC6BD);  // 004DC6B8 call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 004DC6BD mov eax, [esp+0x18]
    Push(c, c.eax);  // 004DC6C1 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 004DC6C2 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x92222Cu), 0x004DC6CD);  // 004DC6C7 call [0x0092222C]
    c.esi = c.eax;  // 004DC6CD mov esi, eax
    c.eax = R32(c.esp + 0x40u);  // 004DC6CF mov eax, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 004DC6D3 add esp, 0x04
    if (c.esi >= c.eax) {  // 004DC6D8 jb 0x004DC6EF
        c.ecx = c.esi + 0x4u;  // 004DC6DA lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004DC6DD push ecx
        c.edx = c.esi + 0x1u;  // 004DC6DE lea edx, [esi+0x01]
        Push(c, c.edx);  // 004DC6E1 push edx
        c.ecx = c.esp + 0x3Cu;  // 004DC6E2 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x004DC6EB);  // 004DC6E6 call 0x00015A90
        c.ebx = R32(c.esp + 0x34u);  // 004DC6EB mov ebx, [esp+0x34]
    }
    Push(c, 0x0u);  // 004DC6EF push 0x00
    Push(c, 0x0u);  // 004DC6F1 push 0x00
    c.eax = c.ebx + c.esi * 4;  // 004DC6F3 lea eax, [ebx+esi*4]
    c.eax = R32(c.eax);  // 004DC6F6 mov eax, [eax]
    Push(c, 0x0u);  // 004DC6F8 push 0x00
    c.ecx = c.esp + 0x20u;  // 004DC6FA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004DC6FE push ecx
    Push(c, c.eax);  // 004DC6FF push eax
    CallAt(c, R32(0x9221DCu), 0x004DC706);  // 004DC700 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004DC706 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004DC709 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 004DC70D mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x004DC717);  // 004DC712 call 0x0011D640
    c.ebp = c.ebp - 1u;  // 004DC717 dec ebp
    if (c.ebp != 0) goto loc_004DC690;  // 004DC718 jnz 0x004DC690
    Push(c, 0x40400000u);  // 004DC71E push 0x40400000
    Push(c, 0x3F800000u);  // 004DC723 push 0x3F800000
    CallAt(c, R32(0x922238u), 0x004DC72E);  // 004DC728 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 004DC72E fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 004DC732 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x004DC73A);  // 004DC735 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004DC73A add esp, 0x04
    goto loc_004DC630;  // 004DC73D jmp 0x004DC630
}

// BroLvl_tunisia_Wait_QueueNotify_event3_flak2_faketarget (004DD0D0): calls Scr_Wait, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill (2 times), Scr_Wait, Scr_StartThread_ent_str_PROLOGUE ("event3_flak2_faketarget") (notify hashes 0xFFFFFFFF, 0x3FC00000, 0xBC55CF1E, 0x3DCCCCCD); in an SEH frame, its script strings released
void BroLvl_tunisia_Wait_QueueNotify_event3_flak2_faketarget(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004DD0D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004DD0D6 push 0xFFFFFFFF
    Push(c, 0x3456D2u);  // 004DD0D8 push 0x3456D2
    Push(c, c.eax);  // 004DD0DD push eax
    W32(c.fs_base, c.esp);  // 004DD0DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004DD0E5 sub esp, 0x08
    Push(c, c.esi);  // 004DD0E8 push esi
    Push(c, 0x3FC00000u);  // 004DD0E9 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x004DD0F3);  // 004DD0EE call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004DD0F3 mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x8F4u);  // 004DD0F8 mov eax, [eax+0x8F4]
    Push(c, 0xBC55CF1Eu);  // 004DD0FE push 0xBC55CF1E
    Push(c, c.eax);  // 004DD103 push eax
    CallAt(c, R32(0x9221A4u), 0x004DD10A);  // 004DD104 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 004DD10A push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004DD114);  // 004DD10F call 0x0011E4F0
    c.ecx = R32(0x921D6Cu);  // 004DD114 mov ecx, [0x00921D6C]
    c.esi = R32(c.ecx + 0x8F4u);  // 004DD11A mov esi, [ecx+0x8F4]
    Push(c, 0x14u);  // 004DD120 push 0x14
    CallAt(c, R32(0x922928u), 0x004DD128);  // 004DD122 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 004DD128 add esp, 0x14
    if (c.eax != 0) {  // 004DD12D jz 0x004DD14F
        c.edx = R32(c.esp + 0x1Cu);  // 004DD12F mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A88u);  // 004DD133 mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x4DCEC0u);  // 004DD139 mov dword ptr [eax+0x04], 0x4DCEC0
        W32(c.eax + 0x8u, c.esi);  // 004DD140 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 004DD143 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0xC3EC9C1Au);  // 004DD146 mov dword ptr [eax+0x10], 0xC3EC9C1A
        goto loc_004DD151;  // 004DD14D jmp 0x004DD151
    }
    c.eax = 0u;  // 004DD14F xor eax, eax
loc_004DD151:
    Push(c, 0x0u);  // 004DD151 push 0x00
    Push(c, c.eax);  // 004DD153 push eax
    Push(c, c.esi);  // 004DD154 push esi
    Push(c, 0x0u);  // 004DD155 push 0x00
    Push(c, 0x0u);  // 004DD157 push 0x00
    Push(c, 0x0u);  // 004DD159 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DD161);  // 004DD15B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004DD161 add esp, 0x18
    c.eax = 0x2F89DFA3u;  // 004DD164 mov eax, 0x2F89DFA3
    Push(c, c.eax);  // 004DD169 push eax
    Push(c, c.ecx);  // 004DD16A push ecx
    c.ecx = R32(0x921D6Cu);  // 004DD16B mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x8F4u);  // 004DD171 mov edx, [ecx+0x8F4]
    c.eax = c.esp;  // 004DD177 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004DD179 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 004DD17D mov [eax], edx
    CallAt(c, 0x0011E570, 0x004DD184);  // 004DD17F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004DD184 add esp, 0x08
    c.eax = 0x6EE43305u;  // 004DD187 mov eax, 0x6EE43305
    Push(c, c.eax);  // 004DD18C push eax
    Push(c, c.ecx);  // 004DD18D push ecx
    c.ecx = R32(0x921D6Cu);  // 004DD18E mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x8F4u);  // 004DD194 mov edx, [ecx+0x8F4]
    c.eax = c.esp;  // 004DD19A mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004DD19C mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 004DD1A0 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004DD1A7);  // 004DD1A2 call 0x0011E570
    Push(c, 0x3DCCCCCDu);  // 004DD1A7 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004DD1B1);  // 004DD1AC call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004DD1B1 add esp, 0x0C
    Push(c, 0x7FDB60u);  // 004DD1B4 push 0x7FDB60
    c.ecx = c.esp + 0x8u;  // 004DD1B9 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004DD1C2);  // 004DD1BD call 0x0011EB50
    Push(c, c.eax);  // 004DD1C2 push eax
    Push(c, c.ecx);  // 004DD1C3 push ecx
    c.ecx = R32(0x921D6Cu);  // 004DD1C4 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x8F4u);  // 004DD1CA mov edx, [ecx+0x8F4]
    c.eax = c.esp;  // 004DD1D0 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004DD1D2 mov [esp+0x10], esp
    Push(c, 0x4DC750u);  // 004DD1D6 push 0x4DC750
    Push(c, 0x0u);  // 004DD1DB push 0x00
    Push(c, 0x0u);  // 004DD1DD push 0x00
    Push(c, 0x0u);  // 004DD1DF push 0x00
    Push(c, 0x0u);  // 004DD1E1 push 0x00
    W32(c.esp + 0x30u, 0x0u);  // 004DD1E3 mov dword ptr [esp+0x30], 0x00
    W32(c.eax, c.edx);  // 004DD1EB mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x004DD1F2);  // 004DD1ED call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 004DD1F2 add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 004DD1F5 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004DD1F9 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004DD206);  // 004DD201 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004DD206 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004DD20A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004DD211 pop esi
    c.esp = c.esp + 0x14u;  // 004DD212 add esp, 0x14
    return Ret(c);  // 004DD215 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004C40B0) { decomp::BroLvl_tunisia_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40_ScrEnt_GetTarget_vehicle_explode(ctx); }
DECOMP_FUNC(004C6F10) { decomp::BroLvl_tunisia_Wait_GetEntArray(ctx); }
DECOMP_FUNC(004CDB80) { decomp::BroLvl_tunisia_Wait_GetEntArray_event4_warningshot(ctx); }
DECOMP_FUNC(004D4400) { decomp::BroLvl_tunisia_VarsD_Set_StartThreadFunctor1(ctx); }
DECOMP_FUNC(004DC5E0) { decomp::BroLvl_tunisia_EndOn_PlaySound_mf_88_dust_kick(ctx); }
DECOMP_FUNC(004DD0D0) { decomp::BroLvl_tunisia_Wait_QueueNotify_event3_flak2_faketarget(ctx); }
