// game/g_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Entity_YawToForward (00204DB0)
// the flat forward vector of an entity's yaw (+0x154, degrees): out = (cos yaw, sin yaw, 0), nothing when out is 0
void Entity_YawToForward(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00204DB0 sub esp, 0x08
    c.ecx = R32(c.eax);  // 00204DB3 mov ecx, [eax]
    LoadSS(c, 0, R32(c.ecx + 0x154u));  // 00204DB5 movss xmm0, dword ptr [ecx+0x154]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 00204DBD mulss xmm0, [0x0083EDD8]
    W32(c.esp, c.xmm[0].u[0]);  // 00204DC5 movss [esp], xmm0
    c.edx = R32(c.esp);  // 00204DCA mov edx, [esp]
    Push(c, c.edx);  // 00204DCD push edx
    c.ecx = c.esp + 0x4u;  // 00204DCE lea ecx, [esp+0x04]
    c.eax = c.esp + 0x8u;  // 00204DD2 lea eax, [esp+0x08]
    CallAt(c, 0x000110F0, 0x00204DDB);  // 00204DD6 call 0x000110F0
    c.esp = c.esp + 0x4u;  // 00204DDB add esp, 0x04
    if (c.esi != 0) {  // 00204DE0 jz 0x00204DFE
        LoadSS(c, 0, R32(c.esp));  // 00204DE2 movss xmm0, dword ptr [esp]
        W32(c.esi, c.xmm[0].u[0]);  // 00204DE7 movss [esi], xmm0
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 00204DEB movss xmm0, dword ptr [esp+0x04]
        W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00204DF1 movss [esi+0x04], xmm0
        c.xmm[0] = X86Xmm{};  // 00204DF6 xorps xmm0, xmm0
        W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00204DF9 movss [esi+0x08], xmm0
    }
    c.esp = c.esp + 0x8u;  // 00204DFE add esp, 0x08
    return Ret(c);  // 00204E01 ret
}

// G_GrenadeLandedNotifyActors (002207F0): a grenade's landing spot updated and every actor of the teams told to
// update its reaction (in: EAX)
void G_GrenadeLandedNotifyActors(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.ebx);  // 002207F2 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 002207F3 mov ebx, [esp+0x08]
    if (ua != 0) {  // 002207F7 jz 0x00220805
        if ((R32(c.eax + 0x134u) & 0x200C000u) == 0) goto loc_00220861;  // 00220803 jz 0x00220861
    }
    c.xmm[0] = X86Xmm{};  // 00220805 xorps xmm0, xmm0
    Push(c, c.esi);  // 00220808 push esi
    W32(c.ebx + 0x2C8u, c.xmm[0].u[0]);  // 00220809 movss [ebx+0x2C8], xmm0
    W32(c.ebx + 0x2C4u, c.xmm[0].u[0]);  // 00220811 movss [ebx+0x2C4], xmm0
    Push(c, c.edi);  // 00220819 push edi
    c.esi = c.ebx;  // 0022081A mov esi, ebx
    W32(c.ebx + 0x2C0u, c.xmm[0].u[0]);  // 0022081C movss [ebx+0x2C0], xmm0
    CallAt(c, 0x002128A0, 0x00220829);  // 00220824 call 0x002128A0
    c.esi = c.esi | 0xFFFFFFFFu;  // 00220829 or esi, 0xFFFFFFFF
    CallAt(c, 0x001FC0C0, 0x00220831);  // 0022082C call 0x001FC0C0
    c.edi = c.eax;  // 00220831 mov edi, eax
    if (c.edi == 0) goto loc_0022085F;  // 00220835 jz 0x0022085F
loc_00220837:
    if (R32(c.edi + 0x1310u) != c.ebx) goto loc_0022084F;  // 0022083D jnz 0x0022084F
    if (R32(c.edi + 0xA4u) != 0x6u) goto loc_0022084F;  // 00220846 jnz 0x0022084F
    c.esi = c.edi;  // 00220848 mov esi, edi
    CallAt(c, 0x0021F6D0, 0x0022084F);  // 0022084A call 0x0021F6D0
loc_0022084F:
    c.esi = c.esi | 0xFFFFFFFFu;  // 0022084F or esi, 0xFFFFFFFF
    c.eax = c.edi;  // 00220852 mov eax, edi
    CallAt(c, 0x001FC060, 0x00220859);  // 00220854 call 0x001FC060
    c.edi = c.eax;  // 00220859 mov edi, eax
    if (c.edi != 0) goto loc_00220837;  // 0022085D jnz 0x00220837
loc_0022085F:
    c.edi = Pop(c);  // 0022085F pop edi
    c.esi = Pop(c);  // 00220860 pop esi
loc_00220861:
    c.ebx = Pop(c);  // 00220861 pop ebx
    return Ret(c, 0x4);  // 00220862 ret 0x04
}

// SpawnVarBlocks_Free (00249010): the spawn var blocks' script strings released and the blocks freed
void SpawnVarBlocks_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00249010 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00249011 mov ebp, [esp+0x08]
    c.eax = 0u;  // 00249015 xor eax, eax
    ua = uint32_t(R16(c.ebp + 0x2u)); ub = (c.eax & 0xFFFF);
    W32(c.esp + 0x8u, c.eax);  // 0024901B mov [esp+0x08], eax
    if (int16_t(ua) <= int16_t(ub)) goto loc_00249078;  // 0024901F jle 0x00249078
    Push(c, c.ebx);  // 00249021 push ebx
    Push(c, c.esi);  // 00249022 push esi
    Push(c, c.edi);  // 00249023 push edi
    c.ebx = c.ebp + 0x8u;  // 00249024 lea ebx, [ebp+0x08]
    goto loc_00249030;  // 00249027 jmp 0x00249030
loc_00249030:
    c.esi = R32(c.ebx);  // 00249030 mov esi, [ebx]
    c.edi = 0x80u;  // 00249032 mov edi, 0x80
loc_00249037:
    c.ecx = c.esi + 0x10u;  // 00249037 lea ecx, [esi+0x10]
    CallAt(c, 0x0011D640, 0x0024903F);  // 0024903A call 0x0011D640
    c.ecx = c.esi + 0x4u;  // 0024903F lea ecx, [esi+0x04]
    CallAt(c, 0x0011D640, 0x00249047);  // 00249042 call 0x0011D640
    c.ecx = c.esi;  // 00249047 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0024904E);  // 00249049 call 0x0011D640
    c.esi = c.esi + 0x40u;  // 0024904E add esi, 0x40
    c.edi = c.edi - 1u;  // 00249051 dec edi
    if (c.edi != 0) goto loc_00249037;  // 00249052 jnz 0x00249037
    c.eax = R32(c.ebx);  // 00249054 mov eax, [ebx]
    Push(c, c.eax);  // 00249056 push eax
    CallAt(c, 0x000428D0, 0x0024905C);  // 00249057 call 0x000428D0
    c.eax = R32(c.esp + 0x18u);  // 0024905C mov eax, [esp+0x18]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x2u)))));  // 00249060 movsx ecx, word ptr [ebp+0x02]
    c.esp = c.esp + 0x4u;  // 00249064 add esp, 0x04
    c.eax = c.eax + 1u;  // 00249067 inc eax
    c.ebx = c.ebx + 0x4u;  // 00249068 add ebx, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 0024906D mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00249030;  // 00249071 jl 0x00249030
    c.edi = Pop(c);  // 00249073 pop edi
    c.esi = Pop(c);  // 00249074 pop esi
    c.eax = 0u;  // 00249075 xor eax, eax
    c.ebx = Pop(c);  // 00249077 pop ebx
loc_00249078:
    W16(c.ebp, uint16_t((c.eax & 0xFFFF)));  // 00249078 mov word ptr [ebp], ax
    W16(c.ebp + 0x2u, uint16_t((c.eax & 0xFFFF)));  // 0024907C mov word ptr [ebp+0x02], ax
    W16(c.ebp + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 00249080 mov word ptr [ebp+0x04], ax
    c.eax = c.ebp + 0x8u;  // 00249084 lea eax, [ebp+0x08]
    c.edx = 0u;  // 00249087 xor edx, edx
    W32(c.eax, c.edx);  // 00249089 mov [eax], edx
    W32(c.eax + 0x4u, c.edx);  // 0024908B mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.edx);  // 0024908E mov [eax+0x08], edx
    W32(c.eax + 0xCu, c.edx);  // 00249091 mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edx);  // 00249094 mov [eax+0x10], edx
    W32(c.eax + 0x14u, c.edx);  // 00249097 mov [eax+0x14], edx
    W32(c.eax + 0x18u, c.edx);  // 0024909A mov [eax+0x18], edx
    W32(c.eax + 0x1Cu, c.edx);  // 0024909D mov [eax+0x1C], edx
    W32(c.eax + 0x20u, c.edx);  // 002490A0 mov [eax+0x20], edx
    W32(c.eax + 0x24u, c.edx);  // 002490A3 mov [eax+0x24], edx
    W32(c.eax + 0x28u, c.edx);  // 002490A6 mov [eax+0x28], edx
    W32(c.eax + 0x2Cu, c.edx);  // 002490A9 mov [eax+0x2C], edx
    W32(c.eax + 0x30u, c.edx);  // 002490AC mov [eax+0x30], edx
    W32(c.eax + 0x34u, c.edx);  // 002490AF mov [eax+0x34], edx
    W32(c.eax + 0x38u, c.edx);  // 002490B2 mov [eax+0x38], edx
    W32(c.eax + 0x3Cu, c.edx);  // 002490B5 mov [eax+0x3C], edx
    c.ebp = Pop(c);  // 002490B8 pop ebp
    return Ret(c, 0x4);  // 002490B9 ret 0x04
}

// G_AddSpawnVarToken (00249C00)
// G_AddSpawnVarToken: a spawn var's text copied after the others in level.spawnVarChars (G_Error 0x00248af0 when it
// does not fit); its copy is returned, ecx the old count and edx the new one
void G_AddSpawnVarToken(X86Context& c) {
    Push(c, c.ebx);  // 00249C00 push ebx
    Push(c, c.esi);  // 00249C01 push esi
    Push(c, c.edi);  // 00249C02 push edi
    c.esi = c.eax;  // 00249C03 mov esi, eax
    c.edx = c.eax + 0x1u;  // 00249C05 lea edx, [eax+0x01]
loc_00249C08:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00249C08 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00249C0A inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00249C08;  // 00249C0D jnz 0x00249C08
    c.eax = c.eax - c.edx;  // 00249C0F sub eax, edx
    c.ebx = c.eax;  // 00249C11 mov ebx, eax
    c.eax = R32(0x985624u);  // 00249C13 mov eax, [0x00985624]
    c.ecx = c.eax + c.ebx * 1 + 0x1u;  // 00249C18 lea ecx, [eax+ebx*1+0x01]
    if (int32_t(c.ecx) > int32_t(0x800u)) {  // 00249C22 jle 0x00249C31
        Push(c, 0x839D74u);  // 00249C24 push 0x839D74
        CallAt(c, 0x00248AF0, 0x00249C2E);  // 00249C29 call 0x00248AF0
        c.esp = c.esp + 0x4u;  // 00249C2E add esp, 0x04
    }
    c.eax = R32(0x985624u);  // 00249C31 mov eax, [0x00985624]
    c.ecx = c.ebx + 0x1u;  // 00249C36 lea ecx, [ebx+0x01]
    c.edx = c.ecx;  // 00249C39 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 00249C3B shr ecx, 0x02
    c.eax = c.eax + 0x985628u;  // 00249C3E lea eax, [eax+0x985628]
    c.edi = c.eax;  // 00249C44 mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 00249C46 rep movsd
    c.ecx = c.edx;  // 00249C48 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 00249C4A and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00249C4D rep movsb
    c.ecx = R32(0x985624u);  // 00249C4F mov ecx, [0x00985624]
    c.edi = Pop(c);  // 00249C55 pop edi
    c.edx = c.ecx + c.ebx * 1 + 0x1u;  // 00249C56 lea edx, [ecx+ebx*1+0x01]
    c.esi = Pop(c);  // 00249C5A pop esi
    W32(0x985624u, c.edx);  // 00249C5B mov [0x00985624], edx
    c.ebx = Pop(c);  // 00249C61 pop ebx
    return Ret(c);  // 00249C62 ret
}

// G_InitTurretAnimScripts (0024ABB0)
// each turret weapon's (class 7) anim script record (0x00987bf8, 16 bytes) cleared, and its function (+8) from the
// table of 0x34 {hash, function} at 0x00927170 by the hash of the weapon's script name (+0x864), 0 when not there
void G_InitTurretAnimScripts(X86Context& c) {
    Push(c, c.ebp);  // 0024ABB0 push ebp
    c.ebp = R32(0x95F4D4u);  // 0024ABB1 mov ebp, [0x0095F4D4]
    Push(c, c.esi);  // 0024ABB7 push esi
    c.esi = 0u;  // 0024ABB8 xor esi, esi
    if (int32_t(c.ebp) < 0) goto loc_0024AC1E;  // 0024ABBC jl 0x0024AC1E
    Push(c, c.ebx);  // 0024ABBE push ebx
    c.ebx = R32(0x95F4D8u);  // 0024ABBF mov ebx, [0x0095F4D8]
    Push(c, c.edi);  // 0024ABC5 push edi
    c.edi = 0x987C00u;  // 0024ABC6 mov edi, 0x987C00
    goto loc_0024ABD0;  // 0024ABCB jmp 0x0024ABD0
loc_0024ABD0:
    c.eax = R32(c.ebx + c.esi * 4);  // 0024ABD0 mov eax, [ebx+esi*4]
    if (R32(c.eax + 0x98u) != 0x7u) goto loc_0024AC14;  // 0024ABDA jnz 0x0024AC14
    c.ecx = 0u;  // 0024ABDC xor ecx, ecx
    c.edx = c.edi - 0x8u;  // 0024ABDE lea edx, [edi-0x08]
    W32(c.edx, c.ecx);  // 0024ABE1 mov [edx], ecx
    W32(c.edx + 0x4u, c.ecx);  // 0024ABE3 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.ecx);  // 0024ABE6 mov [edx+0x08], ecx
    W32(c.edx + 0xCu, c.ecx);  // 0024ABE9 mov [edx+0x0C], ecx
    c.edx = R32(c.eax + 0x864u);  // 0024ABEC mov edx, [eax+0x864]
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_0024AC14;  // 0024ABF5 jz 0x0024AC14
    CallAt(c, 0x00292FE0, 0x0024ABFC);  // 0024ABF7 call 0x00292FE0
    c.edx = 0x927170u;  // 0024ABFC mov edx, 0x927170
    c.ecx = 0u;  // 0024AC01 xor ecx, ecx
loc_0024AC03:
    if (c.eax == R32(c.edx)) goto loc_0024AC21;  // 0024AC05 jz 0x0024AC21
    c.ecx = c.ecx + 1u;  // 0024AC07 inc ecx
    c.edx = c.edx + 0x8u;  // 0024AC08 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024AC03;  // 0024AC0E jl 0x0024AC03
    c.edx = 0u;  // 0024AC10 xor edx, edx
loc_0024AC12:
    W32(c.edi, c.edx);  // 0024AC12 mov [edi], edx
loc_0024AC14:
    c.esi = c.esi + 1u;  // 0024AC14 inc esi
    c.edi = c.edi + 0x10u;  // 0024AC15 add edi, 0x10
    if (int32_t(c.esi) <= int32_t(c.ebp)) goto loc_0024ABD0;  // 0024AC1A jle 0x0024ABD0
    c.edi = Pop(c);  // 0024AC1C pop edi
    c.ebx = Pop(c);  // 0024AC1D pop ebx
loc_0024AC1E:
    c.esi = Pop(c);  // 0024AC1E pop esi
    c.ebp = Pop(c);  // 0024AC1F pop ebp
    return Ret(c);  // 0024AC20 ret
loc_0024AC21:
    c.edx = R32(c.edx + 0x4u);  // 0024AC21 mov edx, [edx+0x04]
    goto loc_0024AC12;  // 0024AC24 jmp 0x0024AC12
}

// G_VehicleCountRider (0024BCE0)
// G_VehicleCountRider: the vehicle record's rider count (+0x2fc of +0x248) up or down by one, unless the entity's
// rider handle (+0x1a0) names the player (0x0095f534 +4); returns the new count, or that pointer when skipped.
// ecx and edx as the game leaves them (the handle's generation, the entity it names)
void G_VehicleCountRider(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.eax + 0x1A0u);  // 0024BCE0 mov ecx, [eax+0x1A0]
    Push(c, c.esi);  // 0024BCE6 push esi
    c.esi = R32(c.eax + 0x248u);  // 0024BCE7 mov esi, [eax+0x248]
    c.eax = c.ecx;  // 0024BCED mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0024BCEF and eax, 0xFFF
    c.edx = 0u;  // 0024BCF4 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0024BD14;  // 0024BCFB jnl 0x0024BD14
    Push(c, c.edi);  // 0024BCFD push edi
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 0024BCFE mov edi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0024BD05 shr ecx, 0x0C
    ua = c.ecx; ub = c.edi;
    c.edi = Pop(c);  // 0024BD0A pop edi
    if (ua != ub) goto loc_0024BD14;  // 0024BD0B jnz 0x0024BD14
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0024BD0D mov edx, [eax*8+0x97A968]
loc_0024BD14:
    c.eax = R32(0x95F534u);  // 0024BD14 mov eax, [0x0095F534]
    if (c.edx != R32(c.eax + 0x4u)) {  // 0024BD1C jz 0x0024BD3C
        c.eax = R32(c.esp + 0x8u);  // 0024BD1E mov eax, [esp+0x08]
        ua = c.eax;
        c.eax = R32(c.esi + 0x2FCu);  // 0024BD24 mov eax, [esi+0x2FC]
        if (ua != 0) {  // 0024BD2A jz 0x0024BD35
            c.eax = c.eax + 1u;  // 0024BD2C inc eax
            W32(c.esi + 0x2FCu, c.eax);  // 0024BD2D mov [esi+0x2FC], eax
            c.esi = Pop(c);  // 0024BD33 pop esi
            return Ret(c);  // 0024BD34 ret
        }
        c.eax = c.eax - 1u;  // 0024BD35 dec eax
        W32(c.esi + 0x2FCu, c.eax);  // 0024BD36 mov [esi+0x2FC], eax
    }
    c.esi = Pop(c);  // 0024BD3C pop esi
    return Ret(c);  // 0024BD3D ret
}

// G_FreeFieldStrings (0024C5A0)
// G_FreeFieldStrings: each string field (type 0x10) of a field table ({offset, type} pairs, ending at type 0) of the
// structure at base released (ScriptStringRep_Release 0x0011d5b0, the string in ecx) and cleared. eax ends 0, ecx
// and edx as the game leaves them
void G_FreeFieldStrings(X86Context& c) {
    Push(c, c.edi);  // 0024C5A0 push edi
    c.edi = c.eax;  // 0024C5A1 mov edi, eax
    c.eax = R32(c.edi + 0x4u);  // 0024C5A3 mov eax, [edi+0x04]
    c.edi = c.edi + 0x4u;  // 0024C5A6 add edi, 0x04
    if (c.eax == 0) goto loc_0024C5D7;  // 0024C5AB jz 0x0024C5D7
    Push(c, c.esi);  // 0024C5AD push esi
    // 0024C5AE mov edi, edi (filler)
loc_0024C5B0:
    if (R32(c.edi) != 0x10u) goto loc_0024C5CC;  // 0024C5B3 jnz 0x0024C5CC
    c.esi = R32(c.edi - 0x4u);  // 0024C5B5 mov esi, [edi-0x04]
    c.ecx = R32(c.esi + c.ebx * 1);  // 0024C5B8 mov ecx, [esi+ebx*1]
    c.esi = c.esi + c.ebx;  // 0024C5BB add esi, ebx
    if (c.ecx == 0) goto loc_0024C5CC;  // 0024C5BF jz 0x0024C5CC
    CallAt(c, 0x0011D5B0, 0x0024C5C6);  // 0024C5C1 call 0x0011D5B0
    W32(c.esi, 0x0u);  // 0024C5C6 mov dword ptr [esi], 0x00
loc_0024C5CC:
    c.eax = R32(c.edi + 0x8u);  // 0024C5CC mov eax, [edi+0x08]
    c.edi = c.edi + 0x8u;  // 0024C5CF add edi, 0x08
    if (c.eax != 0) goto loc_0024C5B0;  // 0024C5D4 jnz 0x0024C5B0
    c.esi = Pop(c);  // 0024C5D6 pop esi
loc_0024C5D7:
    c.edi = Pop(c);  // 0024C5D7 pop edi
    return Ret(c);  // 0024C5D8 ret
}

// BodySink (0024D4D0)
// BodySink: a corpse's think: after 6500 ms from its time +0x2f0 it is unlinked (its link +0xd0 cleared, 0x002aacb0)
// and +0x294 cleared; until then it sinks one unit a frame (+0x28 less 1) and thinks again next level time. eax and
// ecx as the game leaves them on that path
void BodySink(X86Context& c) {
    c.eax = R32(0x98540Cu);  // 0024D4D0 mov eax, [0x0098540C]
    Push(c, c.esi);  // 0024D4D5 push esi
    c.esi = R32(c.esp + 0x8u);  // 0024D4D6 mov esi, [esp+0x08]
    c.edx = R32(c.esi + 0x2F0u);  // 0024D4DA mov edx, [esi+0x2F0]
    c.ecx = c.eax;  // 0024D4E0 mov ecx, eax
    c.ecx = c.ecx - c.edx;  // 0024D4E2 sub ecx, edx
    if (int32_t(c.ecx) > int32_t(0x1964u)) {  // 0024D4EA jle 0x0024D506
        c.eax = c.esi + 0xD0u;  // 0024D4EC lea eax, [esi+0xD0]
        W32(c.eax, 0x0u);  // 0024D4F2 mov dword ptr [eax], 0x00
        CallAt(c, 0x002AACB0, 0x0024D4FD);  // 0024D4F8 call 0x002AACB0
        W8(c.esi + 0x294u, uint8_t(0x0u));  // 0024D4FD mov byte ptr [esi+0x294], 0x00
        c.esi = Pop(c);  // 0024D504 pop esi
        return Ret(c);  // 0024D505 ret
    }
    LoadSS(c, 0, R32(c.esi + 0x28u));  // 0024D506 movss xmm0, dword ptr [esi+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 0024D50B subss xmm0, [0x0083EB20]
    c.eax = c.eax + 1u;  // 0024D513 inc eax
    W32(c.esi + 0x328u, c.eax);  // 0024D514 mov [esi+0x328], eax
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 0024D51A movss [esi+0x28], xmm0
    c.esi = Pop(c);  // 0024D51F pop esi
    return Ret(c);  // 0024D520 ret
}

// G_EntityArray_FindByStringField (0024D630)
// G_EntityArray_FindByStringField: the first entity pointer from begin to end (0 entries skipped) whose script
// string field (at offset ebx) is set, not empty and equal to name (0x0011d820); its place goes to out and out is
// returned. The game keeps the field's copy in out's own argument slot and releases it, then name (passed by value)
void G_EntityArray_FindByStringField(X86Context& c) {
    Push(c, c.ebp);  // 0024D630 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 0024D631 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 0024D635 push esi
    Push(c, c.edi);  // 0024D636 push edi
    Push(c, 0x0u);  // 0024D637 push 0x00
    c.ecx = c.esp + 0x14u;  // 0024D639 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x0024D642);  // 0024D63D call 0x0011D5D0
    c.esi = R32(c.esp + 0x18u);  // 0024D642 mov esi, [esp+0x18]
    c.edi = R32(c.esp + 0x1Cu);  // 0024D646 mov edi, [esp+0x1C]
    if (c.esi == c.edi) goto loc_0024D691;  // 0024D64C jz 0x0024D691
    // 0024D64E mov edi, edi (filler)
loc_0024D650:
    c.eax = R32(c.esi);  // 0024D650 mov eax, [esi]
    if (c.eax == 0) goto loc_0024D68A;  // 0024D654 jz 0x0024D68A
    c.eax = c.eax + c.ebx;  // 0024D656 add eax, ebx
    Push(c, c.eax);  // 0024D658 push eax
    c.ecx = c.esp + 0x14u;  // 0024D659 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D600, 0x0024D662);  // 0024D65D call 0x0011D600
    c.eax = R32(c.esp + 0x10u);  // 0024D662 mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_0024D68A;  // 0024D668 jz 0x0024D68A
    c.eax = c.eax + 0x6u;  // 0024D66A add eax, 0x06
    if (c.eax == 0) goto loc_0024D68A;  // 0024D66D jz 0x0024D68A
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0024D68A;  // 0024D672 jz 0x0024D68A
    c.eax = c.esp + 0x14u;  // 0024D674 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0024D678 push eax
    c.ecx = c.esp + 0x14u;  // 0024D679 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0024D67D push ecx
    CallAt(c, 0x0011D820, 0x0024D683);  // 0024D67E call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0024D683 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0024D691;  // 0024D688 jnz 0x0024D691
loc_0024D68A:
    c.esi = c.esi + 0x4u;  // 0024D68A add esi, 0x04
    if (c.esi != c.edi) goto loc_0024D650;  // 0024D68F jnz 0x0024D650
loc_0024D691:
    c.ecx = c.esp + 0x10u;  // 0024D691 lea ecx, [esp+0x10]
    W32(c.ebp, c.esi);  // 0024D695 mov [ebp], esi
    CallAt(c, 0x0011D640, 0x0024D69D);  // 0024D698 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0024D69D lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x0024D6A6);  // 0024D6A1 call 0x0011D640
    c.edi = Pop(c);  // 0024D6A6 pop edi
    c.esi = Pop(c);  // 0024D6A7 pop esi
    c.eax = c.ebp;  // 0024D6A8 mov eax, ebp
    c.ebp = Pop(c);  // 0024D6AA pop ebp
    return Ret(c, 0x10);  // 0024D6AB ret 0x10
}

// G_FindEntityByStringField (0024D6B0)
// G_FindEntityByStringField: the entity of the list (esi: its count at +0x2aac, the pointers from +0x2ab0) whose
// script string field at offset (on the stack) equals the script string at name (edx), or 0. The game keeps the
// found place in its argument slot. ecx and edx end as the count and the list's end
void G_FindEntityByStringField(X86Context& c) {
    c.eax = R32(c.esi + 0x2AACu);  // 0024D6B0 mov eax, [esi+0x2AAC]
    Push(c, c.ebx);  // 0024D6B6 push ebx
    c.eax = c.esi + c.eax * 4 + 0x2AB0u;  // 0024D6B7 lea eax, [esi+eax*4+0x2AB0]
    Push(c, c.eax);  // 0024D6BE push eax
    c.ecx = c.esi + 0x2AB0u;  // 0024D6BF lea ecx, [esi+0x2AB0]
    Push(c, c.ecx);  // 0024D6C5 push ecx
    Push(c, c.ecx);  // 0024D6C6 push ecx
    c.ecx = c.esp;  // 0024D6C7 mov ecx, esp
    Push(c, c.edx);  // 0024D6C9 push edx
    CallAt(c, 0x0011D5E0, 0x0024D6CF);  // 0024D6CA call 0x0011D5E0
    c.ebx = R32(c.esp + 0x14u);  // 0024D6CF mov ebx, [esp+0x14]
    c.eax = c.esp + 0x14u;  // 0024D6D3 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0024D6D7 push eax
    CallAt(c, 0x0024D630, 0x0024D6DD);  // 0024D6D8 call 0x0024D630
    c.ecx = R32(c.esi + 0x2AACu);  // 0024D6DD mov ecx, [esi+0x2AAC]
    c.eax = R32(c.esp + 0x8u);  // 0024D6E3 mov eax, [esp+0x08]
    c.edx = c.esi + c.ecx * 4 + 0x2AB0u;  // 0024D6E7 lea edx, [esi+ecx*4+0x2AB0]
    if (c.eax != c.edx) {  // 0024D6F0 jz 0x0024D6F8
        c.eax = R32(c.eax);  // 0024D6F2 mov eax, [eax]
        c.ebx = Pop(c);  // 0024D6F4 pop ebx
        return Ret(c, 0x4);  // 0024D6F5 ret 0x04
    }
    c.eax = 0u;  // 0024D6F8 xor eax, eax
    c.ebx = Pop(c);  // 0024D6FA pop ebx
    return Ret(c, 0x4);  // 0024D6FB ret 0x04
}

// Vehicle_GetTankEntityNum (0024DAD0)
// Vehicle_GetTankEntityNum: into out the entity number (+0x224) of the tank a vehicle slot (0x340 bytes each from
// 0x0098537c) holds: a def of type 2 with a crew (+0x190), its entity a live vehicle (+0x248, health +0x350 above 0)
// without a rider (+0x1a0 0); else 0. Returns out, ecx and edx as the game leaves them
void Vehicle_GetTankEntityNum(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x98537Cu);  // 0024DAD0 mov ecx, [0x0098537C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x340u));  // 0024DAD6 imul eax, eax, 0x340
    c.eax = c.eax + c.ecx;  // 0024DADC add eax, ecx
    c.edx = R32(c.eax + 0x170u);  // 0024DADE mov edx, [eax+0x170]
    ua = c.edx;
    c.ecx = c.eax + 0x170u;  // 0024DAE6 lea ecx, [eax+0x170]
    if (ua == 0) goto loc_0024DB3D;  // 0024DAEC jz 0x0024DB3D
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));  // 0024DAEE movsx edx, word ptr [eax+0x178]
    c.edx = R32(c.edx * 4 + 0x950A28u);  // 0024DAF5 mov edx, [edx*4+0x950A28]
    if (uint32_t(R16(c.edx + 0x20u)) != 0x2u) goto loc_0024DB3D;  // 0024DB01 jnz 0x0024DB3D
    c.edx = R32(c.eax + 0x190u);  // 0024DB03 mov edx, [eax+0x190]
    if (c.edx == 0) goto loc_0024DB3D;  // 0024DB0B jz 0x0024DB3D
    c.eax = c.ecx;  // 0024DB0D mov eax, ecx
    CallAt(c, 0x00013860, 0x0024DB14);  // 0024DB0F call 0x00013860
    c.ecx = R32(c.eax + 0x248u);  // 0024DB14 mov ecx, [eax+0x248]
    if (c.ecx == 0) goto loc_0024DB3D;  // 0024DB1C jz 0x0024DB3D
    c.ecx = R32(c.eax + 0x350u);  // 0024DB1E mov ecx, [eax+0x350]
    if (int32_t(c.ecx) <= 0) goto loc_0024DB3D;  // 0024DB26 jle 0x0024DB3D
    c.ecx = R32(c.eax + 0x1A0u);  // 0024DB28 mov ecx, [eax+0x1A0]
    if (c.ecx != 0) goto loc_0024DB3D;  // 0024DB30 jnz 0x0024DB3D
    c.eax = R32(c.eax + 0x224u);  // 0024DB32 mov eax, [eax+0x224]
    W32(c.esi, c.eax);  // 0024DB38 mov [esi], eax
    c.eax = c.esi;  // 0024DB3A mov eax, esi
    return Ret(c);  // 0024DB3C ret
loc_0024DB3D:
    W32(c.esi, 0x0u);  // 0024DB3D mov dword ptr [esi], 0x00
    c.eax = c.esi;  // 0024DB43 mov eax, esi
    return Ret(c);  // 0024DB45 ret
}

// InfoNotnull (0024E620)
void InfoNotnull(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0024E620 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x140u);  // 0024E624 mov ecx, [eax+0x140]
    c.xmm[0] = X86Xmm{};  // 0024E62A xorps xmm0, xmm0
    W32(c.eax + 0x20u, c.ecx);  // 0024E62D mov [eax+0x20], ecx
    c.edx = R32(c.eax + 0x144u);  // 0024E630 mov edx, [eax+0x144]
    W32(c.eax + 0x24u, c.edx);  // 0024E636 mov [eax+0x24], edx
    c.ecx = R32(c.eax + 0x148u);  // 0024E639 mov ecx, [eax+0x148]
    W32(c.eax + 0x28u, c.ecx);  // 0024E63F mov [eax+0x28], ecx
    c.ecx = 0u;  // 0024E642 xor ecx, ecx
    W32(c.eax + 0x14u, c.ecx);  // 0024E644 mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 0024E647 mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.ecx);  // 0024E64A mov [eax+0x1C], ecx
    W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 0024E64D movss [eax+0x34], xmm0
    W32(c.eax + 0x30u, c.xmm[0].u[0]);  // 0024E652 movss [eax+0x30], xmm0
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);  // 0024E657 movss [eax+0x2C], xmm0
    c.edx = R32(c.eax + 0x140u);  // 0024E65C mov edx, [eax+0x140]
    W32(c.eax + 0x140u, c.edx);  // 0024E662 mov [eax+0x140], edx
    c.ecx = R32(c.eax + 0x144u);  // 0024E668 mov ecx, [eax+0x144]
    W32(c.eax + 0x144u, c.ecx);  // 0024E66E mov [eax+0x144], ecx
    c.edx = R32(c.eax + 0x148u);  // 0024E674 mov edx, [eax+0x148]
    W32(c.eax + 0x148u, c.edx);  // 0024E67A mov [eax+0x148], edx
    return Ret(c);  // 0024E680 ret
}

// G_LoadVehicleFiles (0024F590): the vehicle count (0x95E228) cleared and every VEHICLEFILE asset of the current
// zone run through the vehicle file parser (0x24DF70) by the asset walker (0x24820) (in: ECX)
void G_LoadVehicleFiles(X86Context& c) {
    Push(c, c.ecx);  // 0024F590 push ecx
    Push(c, c.esi);  // 0024F591 push esi
    c.edx = 0x83A00Cu;  // 0024F592 mov edx, 0x83A00C
    c.eax = c.edx;  // 0024F597 mov eax, edx
    Push(c, c.edi);  // 0024F599 push edi
    W16(0x95E228u, uint16_t(0x0u));  // 0024F59A mov word ptr [0x0095E228], 0x00
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 0024F5A3 mov byte ptr [esp+0x08], 0x00
    c.esi = 0x24DF70u;  // 0024F5A8 mov esi, 0x24DF70
    c.edi = c.eax + 0x1u;  // 0024F5AD lea edi, [eax+0x01]
loc_0024F5B0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0024F5B0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0024F5B2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0024F5B0;  // 0024F5B5 jnz 0x0024F5B0
    c.ecx = R32(c.esp + 0x8u);  // 0024F5B7 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 0024F5BB push ecx
    c.esp = c.esp - 0xCu;  // 0024F5BC sub esp, 0x0C
    c.ecx = c.esp;  // 0024F5BF mov ecx, esp
    W32(c.ecx, c.edx);  // 0024F5C1 mov [ecx], edx
    c.eax = c.eax - c.edi;  // 0024F5C3 sub eax, edi
    W32(c.ecx + 0x4u, c.eax);  // 0024F5C5 mov [ecx+0x04], eax
    c.eax = R32(0x95F5D4u);  // 0024F5C8 mov eax, [0x0095F5D4]
    c.edx = c.esp + 0x18u;  // 0024F5CD lea edx, [esp+0x18]
    W32(c.ecx + 0x8u, c.esi);  // 0024F5D1 mov [ecx+0x08], esi
    c.ecx = R32(0x95F638u);  // 0024F5D4 mov ecx, [0x0095F638]
    Push(c, c.edx);  // 0024F5DA push edx
    c.edx = R32(c.ecx + 0x34u);  // 0024F5DB mov edx, [ecx+0x34]
    Push(c, c.eax);  // 0024F5DE push eax
    CallAt(c, 0x00024820, 0x0024F5E4);  // 0024F5DF call 0x00024820
    c.edi = Pop(c);  // 0024F5E4 pop edi
    c.esi = Pop(c);  // 0024F5E5 pop esi
    c.ecx = Pop(c);  // 0024F5E6 pop ecx
    return Ret(c);  // 0024F5E7 ret
}

// G_FreeAnimTrees (0024FE10): the anim trees' notetracks and memory freed
void G_FreeAnimTrees(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x927098u);  // 0024FE10 mov eax, [0x00927098]
    Push(c, c.esi);  // 0024FE15 push esi
    c.esi = 0x1u;  // 0024FE16 mov esi, 0x01
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_0024FE31;  // 0024FE1D jle 0x0024FE31
loc_0024FE20:
    c.eax = c.esi;  // 0024FE20 mov eax, esi
    CallAt(c, 0x002F6840, 0x0024FE27);  // 0024FE22 call 0x002F6840
    c.eax = R32(0x927098u);  // 0024FE27 mov eax, [0x00927098]
    c.esi = c.esi + 1u;  // 0024FE2C inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0024FE20;  // 0024FE2F jl 0x0024FE20
loc_0024FE31:
    ua = R32(0x95F5A0u); ub = 0x1u;
    c.esi = Pop(c);  // 0024FE38 pop esi
    if (ua == ub) {  // 0024FE39 jnz 0x0024FE55
        c.eax = R32(0x95F59Cu);  // 0024FE3B mov eax, [0x0095F59C]
        Push(c, c.eax);  // 0024FE40 push eax
        CallAt(c, 0x000428D0, 0x0024FE46);  // 0024FE41 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0024FE46 add esp, 0x04
        c.eax = 0u;  // 0024FE49 xor eax, eax
        W32(0x95F59Cu, c.eax);  // 0024FE4B mov [0x0095F59C], eax
        W32(0x95F5A0u, c.eax);  // 0024FE50 mov [0x0095F5A0], eax
    }
    return Ret(c);  // 0024FE55 ret
}

// G_LoadLocDmgTables (00250780): every LOCDMGTABLE asset of the current zone run through the location damage table
// parser (0x24E980) by the asset walker (0x24820) (in: ECX)
void G_LoadLocDmgTables(X86Context& c) {
    Push(c, c.ecx);  // 00250780 push ecx
    Push(c, c.esi);  // 00250781 push esi
    c.edx = 0x83B9ACu;  // 00250782 mov edx, 0x83B9AC
    c.eax = c.edx;  // 00250787 mov eax, edx
    Push(c, c.edi);  // 00250789 push edi
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 0025078A mov byte ptr [esp+0x08], 0x00
    c.esi = 0x24E980u;  // 0025078F mov esi, 0x24E980
    c.edi = c.eax + 0x1u;  // 00250794 lea edi, [eax+0x01]
loc_00250797:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00250797 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00250799 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00250797;  // 0025079C jnz 0x00250797
    c.ecx = R32(c.esp + 0x8u);  // 0025079E mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 002507A2 push ecx
    c.esp = c.esp - 0xCu;  // 002507A3 sub esp, 0x0C
    c.ecx = c.esp;  // 002507A6 mov ecx, esp
    W32(c.ecx, c.edx);  // 002507A8 mov [ecx], edx
    c.eax = c.eax - c.edi;  // 002507AA sub eax, edi
    W32(c.ecx + 0x4u, c.eax);  // 002507AC mov [ecx+0x04], eax
    c.eax = R32(0x95F5D4u);  // 002507AF mov eax, [0x0095F5D4]
    c.edx = c.esp + 0x18u;  // 002507B4 lea edx, [esp+0x18]
    W32(c.ecx + 0x8u, c.esi);  // 002507B8 mov [ecx+0x08], esi
    c.ecx = R32(0x95F638u);  // 002507BB mov ecx, [0x0095F638]
    Push(c, c.edx);  // 002507C1 push edx
    c.edx = R32(c.ecx + 0x34u);  // 002507C2 mov edx, [ecx+0x34]
    Push(c, c.eax);  // 002507C5 push eax
    CallAt(c, 0x00024820, 0x002507CB);  // 002507C6 call 0x00024820
    c.edi = Pop(c);  // 002507CB pop edi
    c.esi = Pop(c);  // 002507CC pop esi
    c.ecx = Pop(c);  // 002507CD pop ecx
    return Ret(c);  // 002507CE ret
}

// G_ShutdownGame (002513C0): the game shut down: entities, anim trees, vehicle defs and memory freed
void G_ShutdownGame(X86Context& c) {
    c.eax = R32(0x95F534u);  // 002513C0 mov eax, [0x0095F534]
    Push(c, c.eax);  // 002513C5 push eax
    CallAt(c, 0x002C3870, 0x002513CB);  // 002513C6 call 0x002C3870
    c.eax = R32(0x95F694u);  // 002513CB mov eax, [0x0095F694]
    if (c.eax != 0) {  // 002513D2 jz 0x002513F0
        Push(c, c.eax);  // 002513D4 push eax
        CallAt(c, 0x000428D0, 0x002513DA);  // 002513D5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002513DA add esp, 0x04
        W32(0x95F694u, 0x0u);  // 002513DD mov dword ptr [0x0095F694], 0x00
        W16(0x986000u, uint16_t(0x0u));  // 002513E7 mov word ptr [0x00986000], 0x00
    }
    c.eax = R32(0x95F690u);  // 002513F0 mov eax, [0x0095F690]
    if (c.eax != 0) {  // 002513F7 jz 0x0025140C
        Push(c, c.eax);  // 002513F9 push eax
        CallAt(c, 0x000428D0, 0x002513FF);  // 002513FA call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002513FF add esp, 0x04
        W32(0x95F690u, 0x0u);  // 00251402 mov dword ptr [0x0095F690], 0x00
    }
    CallAt(c, 0x00249E70, 0x00251411);  // 0025140C call 0x00249E70
    c.eax = R32(c.esp + 0x4u);  // 00251411 mov eax, [esp+0x04]
    if (c.eax != 0) goto loc_00251435;  // 00251417 jnz 0x00251435
    c.eax = 0x9881C8u;  // 00251419 mov eax, 0x9881C8
    // 0025141E mov edi, edi (filler)
loc_00251420:
    W32(c.eax, 0x0u);  // 00251420 mov dword ptr [eax], 0x00
    c.eax = c.eax + 0x1Cu;  // 00251426 add eax, 0x1C
    if (int32_t(c.eax) < int32_t(0x988388u)) goto loc_00251420;  // 0025142E jl 0x00251420
    return Jump(c, 0x0024FE10);  // 00251430 jmp 0x0024FE10
loc_00251435:
    return Ret(c);  // 00251435 ret
}

// G_RegisterCvars (002530A0): the game's cvars registered from the table
void G_RegisterCvars(X86Context& c) {
    c.eax = R32(0x8DAE40u);  // 002530A0 mov eax, [0x008DAE40]
    Push(c, c.ebx);  // 002530A5 push ebx
    Push(c, c.edi);  // 002530A6 push edi
    c.edi = 0u;  // 002530A7 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0025310E;  // 002530AB jle 0x0025310E
    Push(c, c.esi);  // 002530AD push esi
    c.esi = 0x8DA8F0u;  // 002530AE mov esi, 0x8DA8F0
loc_002530B3:
    c.eax = R32(c.esi + 0x4u);  // 002530B3 mov eax, [esi+0x04]
    c.ecx = R32(c.esi);  // 002530B6 mov ecx, [esi]
    c.edx = R32(c.esi - 0x4u);  // 002530B8 mov edx, [esi-0x04]
    c.ebx = R32(c.esi - 0x8u);  // 002530BB mov ebx, [esi-0x08]
    Push(c, c.eax);  // 002530BE push eax
    Push(c, c.ecx);  // 002530BF push ecx
    Push(c, c.edx);  // 002530C0 push edx
    CallAt(c, 0x0029C2D0, 0x002530C6);  // 002530C1 call 0x0029C2D0
    c.esp = c.esp + 0xCu;  // 002530C6 add esp, 0x0C
    if (c.ebx != 0) {  // 002530CB jz 0x002530F3
        c.eax = c.eax - 0x940A10u;  // 002530CD sub eax, 0x940A10
        c.ecx = c.eax;  // 002530D2 mov ecx, eax
        c.eax = 0x2E8BA2E9u;  // 002530D4 mov eax, 0x2E8BA2E9
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002530D9 imul ecx
        c.edx = uint32_t(int32_t(c.edx) >> 3u);  // 002530DB sar edx, 0x03
        c.eax = c.edx;  // 002530DE mov eax, edx
        c.eax = c.eax >> 31u;  // 002530E0 shr eax, 0x1F
        c.eax = c.eax + c.edx;  // 002530E3 add eax, edx
        W32(c.ebx, c.eax);  // 002530E5 mov [ebx], eax
        W32(c.ebx + 0x4u, 0xFFFFFFFFu);  // 002530E7 mov dword ptr [ebx+0x04], 0xFFFFFFFF
        CallAt(c, 0x00296EC0, 0x002530F3);  // 002530EE call 0x00296EC0
    }
    c.eax = R32(c.esi - 0x8u);  // 002530F3 mov eax, [esi-0x08]
    if (c.eax != 0) {  // 002530F8 jz 0x00253100
        c.ecx = R32(c.eax + 0x4u);  // 002530FA mov ecx, [eax+0x04]
        W32(c.esi + 0x8u, c.ecx);  // 002530FD mov [esi+0x08], ecx
    }
    c.eax = R32(0x8DAE40u);  // 00253100 mov eax, [0x008DAE40]
    c.edi = c.edi + 1u;  // 00253105 inc edi
    c.esi = c.esi + 0x18u;  // 00253106 add esi, 0x18
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002530B3;  // 0025310B jl 0x002530B3
    c.esi = Pop(c);  // 0025310D pop esi
loc_0025310E:
    c.edx = R32(0x948898u);  // 0025310E mov edx, [0x00948898]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x2Cu));  // 00253114 imul edx, edx, 0x2C
    c.eax = R32(c.edx + 0x940A10u);  // 00253117 mov eax, [edx+0x940A10]
    Push(c, 0x1u);  // 0025311D push 0x01
    Push(c, 0x82DFEBu);  // 0025311F push 0x82DFEB
    Push(c, c.eax);  // 00253124 push eax
    CallAt(c, 0x0029C030, 0x0025312A);  // 00253125 call 0x0029C030
    c.ebx = 0x948898u;  // 0025312A mov ebx, 0x948898
    CallAt(c, 0x00296EC0, 0x00253134);  // 0025312F call 0x00296EC0
    c.ecx = R32(0x9482F8u);  // 00253134 mov ecx, [0x009482F8]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x2Cu));  // 0025313A imul ecx, ecx, 0x2C
    c.edx = R32(c.ecx + 0x940A10u);  // 0025313D mov edx, [ecx+0x940A10]
    Push(c, 0x1u);  // 00253143 push 0x01
    Push(c, 0x82DFEBu);  // 00253145 push 0x82DFEB
    Push(c, c.edx);  // 0025314A push edx
    CallAt(c, 0x0029C030, 0x00253150);  // 0025314B call 0x0029C030
    c.ebx = 0x9482F8u;  // 00253150 mov ebx, 0x9482F8
    CallAt(c, 0x00296EC0, 0x0025315A);  // 00253155 call 0x00296EC0
    c.eax = R32(0x94B780u);  // 0025315A mov eax, [0x0094B780]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x2Cu));  // 0025315F imul eax, eax, 0x2C
    c.ecx = R32(c.eax + 0x940A10u);  // 00253162 mov ecx, [eax+0x940A10]
    Push(c, 0x1u);  // 00253168 push 0x01
    Push(c, 0x82DFEBu);  // 0025316A push 0x82DFEB
    Push(c, c.ecx);  // 0025316F push ecx
    CallAt(c, 0x0029C030, 0x00253175);  // 00253170 call 0x0029C030
    c.ebx = 0x94B780u;  // 00253175 mov ebx, 0x94B780
    CallAt(c, 0x00296EC0, 0x0025317F);  // 0025317A call 0x00296EC0
    c.edx = R32(0x948538u);  // 0025317F mov edx, [0x00948538]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x2Cu));  // 00253185 imul edx, edx, 0x2C
    c.eax = R32(c.edx + 0x940A10u);  // 00253188 mov eax, [edx+0x940A10]
    Push(c, 0x1u);  // 0025318E push 0x01
    Push(c, 0x82DFEBu);  // 00253190 push 0x82DFEB
    Push(c, c.eax);  // 00253195 push eax
    CallAt(c, 0x0029C030, 0x0025319B);  // 00253196 call 0x0029C030
    c.esp = c.esp + 0x30u;  // 0025319B add esp, 0x30
    c.ebx = 0x948538u;  // 0025319E mov ebx, 0x948538
    CallAt(c, 0x00296EC0, 0x002531A8);  // 002531A3 call 0x00296EC0
    c.edi = Pop(c);  // 002531A8 pop edi
    c.ebx = Pop(c);  // 002531A9 pop ebx
    return Ret(c);  // 002531AA ret
}

// G_FreeAllEntities (002C3870): every entity freed
void G_FreeAllEntities(X86Context& c) {
    Push(c, c.ebx);  // 002C3870 push ebx
    Push(c, c.ebp);  // 002C3871 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002C3872 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002C3876 push esi
    Push(c, c.edi);  // 002C3877 push edi
    c.edi = R32(0x97D36Cu);  // 002C3878 mov edi, [0x0097D36C]
    c.esi = 0x97D370u;  // 002C387E mov esi, 0x97D370
    c.edi = c.edi * 4 + 0x97D370u;  // 002C3883 lea edi, [edi*4+0x97D370]
    c.ebx = 0u;  // 002C388A xor ebx, ebx
    if (c.edi == c.esi) goto loc_002C38AD;  // 002C388E jz 0x002C38AD
loc_002C3890:
    c.eax = R32(c.esi);  // 002C3890 mov eax, [esi]
    if (c.eax != c.ebx) {  // 002C3894 jz 0x002C38A6
        Push(c, c.ebx);  // 002C3896 push ebx
        Push(c, c.eax);  // 002C3897 push eax
        W8(0x8D50D4u, uint8_t((c.ebx & 0xFF)));  // 002C3898 mov byte ptr [0x008D50D4], bl
        CallAt(c, 0x002BE420, 0x002C38A3);  // 002C389E call 0x002BE420
        c.esp = c.esp + 0x8u;  // 002C38A3 add esp, 0x08
    }
    c.esi = c.esi + 0x4u;  // 002C38A6 add esi, 0x04
    if (c.esi != c.edi) goto loc_002C3890;  // 002C38AB jnz 0x002C3890
loc_002C38AD:
    c.edi = Pop(c);  // 002C38AD pop edi
    W32(c.ebp + 0x4u, c.ebx);  // 002C38AE mov [ebp+0x04], ebx
    c.esi = Pop(c);  // 002C38B1 pop esi
    W32(c.ebp + 0x8u, c.ebx);  // 002C38B2 mov [ebp+0x08], ebx
    c.ebp = Pop(c);  // 002C38B5 pop ebp
    c.ebx = Pop(c);  // 002C38B6 pop ebx
    return Ret(c, 0x4);  // 002C38B7 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00204DB0) { decomp::exact::Entity_YawToForward(ctx); }
DECOMP_FUNC(002207F0) { decomp::exact::G_GrenadeLandedNotifyActors(ctx); }
DECOMP_FUNC(00249010) { decomp::exact::SpawnVarBlocks_Free(ctx); }
DECOMP_FUNC(00249C00) { decomp::exact::G_AddSpawnVarToken(ctx); }
DECOMP_FUNC(0024ABB0) { decomp::exact::G_InitTurretAnimScripts(ctx); }
DECOMP_FUNC(0024BCE0) { decomp::exact::G_VehicleCountRider(ctx); }
DECOMP_FUNC(0024C5A0) { decomp::exact::G_FreeFieldStrings(ctx); }
DECOMP_FUNC(0024D4D0) { decomp::exact::BodySink(ctx); }
DECOMP_FUNC(0024D630) { decomp::exact::G_EntityArray_FindByStringField(ctx); }
DECOMP_FUNC(0024D6B0) { decomp::exact::G_FindEntityByStringField(ctx); }
DECOMP_FUNC(0024DAD0) { decomp::exact::Vehicle_GetTankEntityNum(ctx); }
DECOMP_FUNC(0024E620) { decomp::exact::InfoNotnull(ctx); }
DECOMP_FUNC(0024F590) { decomp::exact::G_LoadVehicleFiles(ctx); }
DECOMP_FUNC(0024FE10) { decomp::exact::G_FreeAnimTrees(ctx); }
DECOMP_FUNC(00250780) { decomp::exact::G_LoadLocDmgTables(ctx); }
DECOMP_FUNC(002513C0) { decomp::exact::G_ShutdownGame(ctx); }
DECOMP_FUNC(002530A0) { decomp::exact::G_RegisterCvars(ctx); }
DECOMP_FUNC(002C3870) { decomp::exact::G_FreeAllEntities(ctx); }
