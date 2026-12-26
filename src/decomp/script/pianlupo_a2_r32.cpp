// script / PIANLUPO mission section, agent 2 round 32: pianlupo level script functions that do not reach a script wait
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

// BroLvl_pianlupo_Ev6BattleSkiptoStarts (00610010): calls the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's GScr_GetEntArray ("ev6_battle_skipto_start1"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetEntArray ("ev6_battle_skipto_start2"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetEntArray ("ev6_battle_skipto_start3"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetEntArray ("ev6_battle_skipto_start4"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetEntArray ("ev6_battle_skipto_start5"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport; sets to 1 the bytes +0x2C, +0x34, +0x28, +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_Ev6BattleSkiptoStarts(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00610010 push 0xFFFFFFFF
    Push(c, 0x353E3Cu);  // 00610012 push 0x353E3C
    c.eax = R32(c.fs_base);  // 00610017 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061001D push eax
    W32(c.fs_base, c.esp);  // 0061001E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x84u;  // 00610025 sub esp, 0x84
    c.eax = R32(0x921F04u);  // 0061002B mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x880u);  // 00610030 mov ecx, [eax+0x880]
    Push(c, c.ebx);  // 00610036 push ebx
    Push(c, c.esi);  // 00610037 push esi
    Push(c, c.edi);  // 00610038 push edi
    SetLow8(c.ebx, 0u);  // 00610039 xor bl, bl
    Push(c, c.ecx);  // 0061003B push ecx
    c.edx = c.esp + 0x58u;  // 0061003C lea edx, [esp+0x58]
    Push(c, c.edx);  // 00610040 push edx
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00610041 mov byte ptr [esp+0x34], bl
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00610045 mov byte ptr [esp+0x3C], bl
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00610049 mov byte ptr [esp+0x30], bl
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0061004D mov byte ptr [esp+0x38], bl
    CallAt(c, R32(0x922B20u), 0x00610057);  // 00610051 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00610057 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00610059 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061005D mov edx, [eax+0x04]
    c.ecx = R32(0x921F18u);  // 00610060 mov ecx, [0x00921F18]
    W32(c.esp + 0x24u, c.edx);  // 00610066 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0061006A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0061006D push ecx
    c.edx = c.esp + 0x54u;  // 0061006E lea edx, [esp+0x54]
    Push(c, c.edx);  // 00610072 push edx
    W32(c.esp + 0x30u, c.eax);  // 00610073 mov [esp+0x30], eax
    CallAt(c, R32(0x922B20u), 0x0061007D);  // 00610077 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061007D mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0061007F mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00610083 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00610086 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0061008A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x28u;  // 0061008D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00610091 push ecx
    c.edx = c.esp + 0x20u;  // 00610092 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00610096 push edx
    W32(c.esp + 0x2Cu, c.eax);  // 00610097 mov [esp+0x2C], eax
    CallAt(c, R32(0x922268u), 0x006100A1);  // 0061009B call [0x00922268]
    c.eax = R32(0x921F04u);  // 006100A1 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x854u);  // 006100A6 mov ecx, [eax+0x854]
    Push(c, c.ecx);  // 006100AC push ecx
    c.edx = c.esp + 0x64u;  // 006100AD lea edx, [esp+0x64]
    FstpF(c, c.esp + 0x40u);  // 006100B1 fstp [esp+0x40]
    Push(c, c.edx);  // 006100B5 push edx
    CallAt(c, R32(0x922B20u), 0x006100BC);  // 006100B6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006100BC mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 006100BE mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006100C2 mov edx, [eax+0x04]
    c.ecx = R32(0x921F18u);  // 006100C5 mov ecx, [0x00921F18]
    W32(c.esp + 0x30u, c.edx);  // 006100CB mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 006100CF mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006100D2 push ecx
    c.edx = c.esp + 0x78u;  // 006100D3 lea edx, [esp+0x78]
    Push(c, c.edx);  // 006100D7 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 006100D8 mov [esp+0x3C], eax
    CallAt(c, R32(0x922B20u), 0x006100E2);  // 006100DC call [0x00922B20]
    c.ecx = R32(c.eax);  // 006100E2 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 006100E4 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006100E8 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 006100EB mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 006100EF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 006100F2 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006100F6 push ecx
    c.edx = c.esp + 0x44u;  // 006100F7 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006100FB push edx
    W32(c.esp + 0x50u, c.eax);  // 006100FC mov [esp+0x50], eax
    CallAt(c, R32(0x922268u), 0x00610106);  // 00610100 call [0x00922268]
    c.eax = R32(0x921F04u);  // 00610106 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x960u);  // 0061010B mov ecx, [eax+0x960]
    Push(c, c.ecx);  // 00610111 push ecx
    c.edx = c.esp + 0x7Cu;  // 00610112 lea edx, [esp+0x7C]
    FstpF(c, c.esp + 0x74u);  // 00610116 fstp [esp+0x74]
    Push(c, c.edx);  // 0061011A push edx
    CallAt(c, R32(0x922B20u), 0x00610121);  // 0061011B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00610121 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 00610123 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 00610127 mov edx, [eax+0x04]
    c.ecx = R32(0x921F18u);  // 0061012A mov ecx, [0x00921F18]
    W32(c.esp + 0x48u, c.edx);  // 00610130 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 00610134 mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.eax);  // 00610137 mov [esp+0x4C], eax
    Push(c, c.ecx);  // 0061013B push ecx
    c.edx = c.esp + 0x90u;  // 0061013C lea edx, [esp+0x90]
    Push(c, c.edx);  // 00610143 push edx
    CallAt(c, R32(0x922B20u), 0x0061014A);  // 00610144 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061014A mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0061014C mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 00610150 mov edx, [eax+0x04]
    c.esp = c.esp + 0x40u;  // 00610153 add esp, 0x40
    W32(c.esp + 0x1Cu, c.edx);  // 00610156 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 0061015A mov eax, [eax+0x08]
    c.ecx = c.esp + 0xCu;  // 0061015D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00610161 push ecx
    c.edx = c.esp + 0x1Cu;  // 00610162 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00610166 push edx
    W32(c.esp + 0x28u, c.eax);  // 00610167 mov [esp+0x28], eax
    CallAt(c, R32(0x922268u), 0x00610171);  // 0061016B call [0x00922268]
    c.eax = R32(0x921F04u);  // 00610171 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B8u);  // 00610176 mov ecx, [eax+0x8B8]
    Push(c, c.ecx);  // 0061017C push ecx
    c.edx = c.esp + 0x54u;  // 0061017D lea edx, [esp+0x54]
    FstpF(c, c.esp + 0x50u);  // 00610181 fstp [esp+0x50]
    Push(c, c.edx);  // 00610185 push edx
    CallAt(c, R32(0x922B20u), 0x0061018C);  // 00610186 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061018C mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0061018E mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00610192 mov edx, [eax+0x04]
    c.ecx = R32(0x921F18u);  // 00610195 mov ecx, [0x00921F18]
    W32(c.esp + 0x20u, c.edx);  // 0061019B mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0061019F mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006101A2 push ecx
    c.edx = c.esp + 0x68u;  // 006101A3 lea edx, [esp+0x68]
    Push(c, c.edx);  // 006101A7 push edx
    W32(c.esp + 0x2Cu, c.eax);  // 006101A8 mov [esp+0x2C], eax
    CallAt(c, R32(0x922B20u), 0x006101B2);  // 006101AC call [0x00922B20]
    c.ecx = R32(c.eax);  // 006101B2 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 006101B4 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 006101B8 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 006101BB mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 006101BF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 006101C2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006101C6 push ecx
    c.edx = c.esp + 0x34u;  // 006101C7 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006101CB push edx
    W32(c.esp + 0x40u, c.eax);  // 006101CC mov [esp+0x40], eax
    CallAt(c, R32(0x922268u), 0x006101D6);  // 006101D0 call [0x00922268]
    c.eax = R32(0x921F04u);  // 006101D6 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x95Cu);  // 006101DB mov ecx, [eax+0x95C]
    Push(c, c.ecx);  // 006101E1 push ecx
    c.edx = c.esp + 0x6Cu;  // 006101E2 lea edx, [esp+0x6C]
    FstpF(c, c.esp + 0x60u);  // 006101E6 fstp [esp+0x60]
    Push(c, c.edx);  // 006101EA push edx
    CallAt(c, R32(0x922B20u), 0x006101F1);  // 006101EB call [0x00922B20]
    c.ecx = R32(c.eax);  // 006101F1 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 006101F3 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 006101F7 mov edx, [eax+0x04]
    c.ecx = R32(0x921F18u);  // 006101FA mov ecx, [0x00921F18]
    W32(c.esp + 0x38u, c.edx);  // 00610200 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00610204 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00610207 push ecx
    c.edx = c.esp + 0x80u;  // 00610208 lea edx, [esp+0x80]
    Push(c, c.edx);  // 0061020F push edx
    W32(c.esp + 0x44u, c.eax);  // 00610210 mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x0061021A);  // 00610214 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061021A mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 0061021C mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 00610220 mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 00610223 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 00610227 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 0061022A lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0061022E push ecx
    c.edx = c.esp + 0x4Cu;  // 0061022F lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00610233 push edx
    W32(c.esp + 0x58u, c.eax);  // 00610234 mov [esp+0x58], eax
    CallAt(c, R32(0x922268u), 0x0061023E);  // 00610238 call [0x00922268]
    c.eax = R32(c.esp + 0x5Cu);  // 0061023E mov eax, [esp+0x5C]
    FstpF(c, c.esp + 0x70u);  // 00610242 fstp [esp+0x70]
    c.esp = c.esp + 0x38u;  // 00610246 add esp, 0x38
    W32(c.esp + 0x24u, c.eax);  // 00610249 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0061024D movss xmm0, dword ptr [esp+0x24]
    LoadSS(c, 2, R32(0x80EE58u));  // 00610253 movss xmm2, dword ptr [0x0080EE58]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 0061025E jbe 0x00610267
        c.eax = 0x1u;  // 00610260 mov eax, 0x01
        goto loc_00610269;  // 00610265 jmp 0x00610269
    }
    c.eax = 0u;  // 00610267 xor eax, eax
loc_00610269:
    c.xmm[0] = X86Xmm{};  // 00610269 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0061026C cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00610273 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00610277 jnp 0x0061027B
        SetLow8(c.ebx, 0x1u);  // 00610279 mov bl, 0x01
    }
    c.ecx = R32(c.esp + 0x40u);  // 0061027B mov ecx, [esp+0x40]
    W32(c.esp + 0x40u, c.ecx);  // 0061027F mov [esp+0x40], ecx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 00610283 movss xmm1, dword ptr [esp+0x40]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 0061028C jbe 0x00610295
        c.eax = 0x1u;  // 0061028E mov eax, 0x01
        goto loc_00610297;  // 00610293 jmp 0x00610297
    }
    c.eax = 0u;  // 00610295 xor eax, eax
loc_00610297:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00610297 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0061029E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006102A2 jnp 0x006102A9
        W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006102A4 mov byte ptr [esp+0x2C], 0x01
    }
    c.edx = R32(c.esp + 0x44u);  // 006102A9 mov edx, [esp+0x44]
    W32(c.esp + 0x44u, c.edx);  // 006102AD mov [esp+0x44], edx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 006102B1 movss xmm1, dword ptr [esp+0x44]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 006102BA jbe 0x006102C3
        c.eax = 0x1u;  // 006102BC mov eax, 0x01
        goto loc_006102C5;  // 006102C1 jmp 0x006102C5
    }
    c.eax = 0u;  // 006102C3 xor eax, eax
loc_006102C5:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006102C5 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006102CC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006102D0 jnp 0x006102D7
        W8(c.esp + 0x34u, uint8_t(0x1u));  // 006102D2 mov byte ptr [esp+0x34], 0x01
    }
    c.eax = R32(c.esp + 0x3Cu);  // 006102D7 mov eax, [esp+0x3C]
    W32(c.esp + 0x3Cu, c.eax);  // 006102DB mov [esp+0x3C], eax
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 006102DF movss xmm1, dword ptr [esp+0x3C]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 006102E8 jbe 0x006102F1
        c.eax = 0x1u;  // 006102EA mov eax, 0x01
        goto loc_006102F3;  // 006102EF jmp 0x006102F3
    }
    c.eax = 0u;  // 006102F1 xor eax, eax
loc_006102F3:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006102F3 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006102FA lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006102FE jnp 0x00610305
        W8(c.esp + 0x28u, uint8_t(0x1u));  // 00610300 mov byte ptr [esp+0x28], 0x01
    }
    c.ecx = R32(c.esp + 0x38u);  // 00610305 mov ecx, [esp+0x38]
    W32(c.esp + 0x38u, c.ecx);  // 00610309 mov [esp+0x38], ecx
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0061030D movss xmm1, dword ptr [esp+0x38]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 00610316 jbe 0x0061031F
        c.eax = 0x1u;  // 00610318 mov eax, 0x01
        goto loc_00610321;  // 0061031D jmp 0x00610321
    }
    c.eax = 0u;  // 0061031F xor eax, eax
loc_00610321:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00610321 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00610328 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0061032C jnp 0x00610333
        W8(c.esp + 0x30u, uint8_t(0x1u));  // 0061032E mov byte ptr [esp+0x30], 0x01
    }
    c.edi = c.edi | 0xFFFFFFFFu;  // 00610333 or edi, 0xFFFFFFFF
    if ((c.ebx & 0xFF) != 0) {  // 00610338 jz 0x006103E3
        Push(c, 0x80EE3Cu);  // 0061033E push 0x80EE3C
        c.ecx = c.esp + 0x28u;  // 00610343 lea ecx, [esp+0x28]
        CallAt(c, 0x0011EB50, 0x0061034C);  // 00610347 call 0x0011EB50
        Push(c, 0x0u);  // 0061034C push 0x00
        Push(c, 0x0u);  // 0061034E push 0x00
        Push(c, 0x0u);  // 00610350 push 0x00
        c.edx = c.esp + 0x30u;  // 00610352 lea edx, [esp+0x30]
        Push(c, 0xD786B4Cu);  // 00610356 push 0xD786B4C
        Push(c, c.edx);  // 0061035B push edx
        W32(c.esp + 0xACu, 0x0u);  // 0061035C mov dword ptr [esp+0xAC], 0x00
        CallAt(c, R32(0x9221C4u), 0x0061036D);  // 00610367 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0061036D add esp, 0x14
        c.ecx = c.esp + 0x24u;  // 00610370 lea ecx, [esp+0x24]
        c.esi = c.eax;  // 00610374 mov esi, eax
        W32(c.esp + 0x98u, c.edi);  // 00610376 mov [esp+0x98], edi
        CallAt(c, 0x0011D640, 0x00610382);  // 0061037D call 0x0011D640
        c.eax = c.esp + 0x48u;  // 00610382 lea eax, [esp+0x48]
        Push(c, c.esi);  // 00610386 push esi
        Push(c, c.eax);  // 00610387 push eax
        CallAt(c, R32(0x922BA0u), 0x0061038E);  // 00610388 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 0061038E mov ecx, [eax]
        W32(c.esp + 0x14u, c.ecx);  // 00610390 mov [esp+0x14], ecx
        c.edx = R32(c.eax + 0x4u);  // 00610394 mov edx, [eax+0x04]
        W32(c.esp + 0x18u, c.edx);  // 00610397 mov [esp+0x18], edx
        c.eax = R32(c.eax + 0x8u);  // 0061039B mov eax, [eax+0x08]
        c.ecx = c.esp + 0x5Cu;  // 0061039E lea ecx, [esp+0x5C]
        Push(c, c.esi);  // 006103A2 push esi
        Push(c, c.ecx);  // 006103A3 push ecx
        W32(c.esp + 0x24u, c.eax);  // 006103A4 mov [esp+0x24], eax
        CallAt(c, R32(0x922B20u), 0x006103AE);  // 006103A8 call [0x00922B20]
        c.edx = R32(c.eax);  // 006103AE mov edx, [eax]
        W32(c.esp + 0x28u, c.edx);  // 006103B0 mov [esp+0x28], edx
        c.ecx = R32(c.eax + 0x4u);  // 006103B4 mov ecx, [eax+0x04]
        W32(c.esp + 0x2Cu, c.ecx);  // 006103B7 mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x8u);  // 006103BB mov edx, [eax+0x08]
        c.eax = R32(0x921F04u);  // 006103BE mov eax, [0x00921F04]
        Push(c, 0x1u);  // 006103C3 push 0x01
        W32(c.esp + 0x34u, c.edx);  // 006103C5 mov [esp+0x34], edx
        c.eax = R32(c.eax + 0x880u);  // 006103C9 mov eax, [eax+0x880]
        c.ecx = c.esp + 0x20u;  // 006103CF lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 006103D3 push ecx
        c.edx = c.esp + 0x30u;  // 006103D4 lea edx, [esp+0x30]
        Push(c, c.edx);  // 006103D8 push edx
        Push(c, c.eax);  // 006103D9 push eax
        CallAt(c, R32(0x9226F8u), 0x006103E0);  // 006103DA call [0x009226F8]
        c.esp = c.esp + 0x20u;  // 006103E0 add esp, 0x20
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 006103E3 mov al, byte ptr [esp+0x34]
    if ((c.eax & 0xFF) != 0) {  // 006103E9 jz 0x00610495
        Push(c, 0x80EE20u);  // 006103EF push 0x80EE20
        c.ecx = c.esp + 0x38u;  // 006103F4 lea ecx, [esp+0x38]
        CallAt(c, 0x0011EB50, 0x006103FD);  // 006103F8 call 0x0011EB50
        Push(c, 0x0u);  // 006103FD push 0x00
        Push(c, 0x0u);  // 006103FF push 0x00
        Push(c, 0x0u);  // 00610401 push 0x00
        c.eax = c.esp + 0x40u;  // 00610403 lea eax, [esp+0x40]
        Push(c, 0xD786B4Cu);  // 00610407 push 0xD786B4C
        Push(c, c.eax);  // 0061040C push eax
        W32(c.esp + 0xACu, 0x1u);  // 0061040D mov dword ptr [esp+0xAC], 0x01
        CallAt(c, R32(0x9221C4u), 0x0061041E);  // 00610418 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0061041E add esp, 0x14
        c.ecx = c.esp + 0x34u;  // 00610421 lea ecx, [esp+0x34]
        c.esi = c.eax;  // 00610425 mov esi, eax
        W32(c.esp + 0x98u, c.edi);  // 00610427 mov [esp+0x98], edi
        CallAt(c, 0x0011D640, 0x00610433);  // 0061042E call 0x0011D640
        c.ecx = c.esp + 0x48u;  // 00610433 lea ecx, [esp+0x48]
        Push(c, c.esi);  // 00610437 push esi
        Push(c, c.ecx);  // 00610438 push ecx
        CallAt(c, R32(0x922BA0u), 0x0061043F);  // 00610439 call [0x00922BA0]
        c.edx = R32(c.eax);  // 0061043F mov edx, [eax]
        W32(c.esp + 0x14u, c.edx);  // 00610441 mov [esp+0x14], edx
        c.ecx = R32(c.eax + 0x4u);  // 00610445 mov ecx, [eax+0x04]
        W32(c.esp + 0x18u, c.ecx);  // 00610448 mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x8u);  // 0061044C mov edx, [eax+0x08]
        c.eax = c.esp + 0x5Cu;  // 0061044F lea eax, [esp+0x5C]
        Push(c, c.esi);  // 00610453 push esi
        Push(c, c.eax);  // 00610454 push eax
        W32(c.esp + 0x24u, c.edx);  // 00610455 mov [esp+0x24], edx
        CallAt(c, R32(0x922B20u), 0x0061045F);  // 00610459 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0061045F mov ecx, [eax]
        W32(c.esp + 0x28u, c.ecx);  // 00610461 mov [esp+0x28], ecx
        c.edx = R32(c.eax + 0x4u);  // 00610465 mov edx, [eax+0x04]
        c.ecx = R32(0x921F04u);  // 00610468 mov ecx, [0x00921F04]
        W32(c.esp + 0x2Cu, c.edx);  // 0061046E mov [esp+0x2C], edx
        c.eax = R32(c.eax + 0x8u);  // 00610472 mov eax, [eax+0x08]
        Push(c, 0x1u);  // 00610475 push 0x01
        W32(c.esp + 0x34u, c.eax);  // 00610477 mov [esp+0x34], eax
        c.eax = R32(c.ecx + 0x960u);  // 0061047B mov eax, [ecx+0x960]
        c.edx = c.esp + 0x20u;  // 00610481 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00610485 push edx
        c.ecx = c.esp + 0x30u;  // 00610486 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0061048A push ecx
        Push(c, c.eax);  // 0061048B push eax
        CallAt(c, R32(0x9226F8u), 0x00610492);  // 0061048C call [0x009226F8]
        c.esp = c.esp + 0x20u;  // 00610492 add esp, 0x20
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x2Cu)));  // 00610495 mov al, byte ptr [esp+0x2C]
    if ((c.eax & 0xFF) != 0) {  // 0061049B jz 0x00610546
        Push(c, 0x80EE04u);  // 006104A1 push 0x80EE04
        c.ecx = c.esp + 0x30u;  // 006104A6 lea ecx, [esp+0x30]
        CallAt(c, 0x0011EB50, 0x006104AF);  // 006104AA call 0x0011EB50
        Push(c, 0x0u);  // 006104AF push 0x00
        Push(c, 0x0u);  // 006104B1 push 0x00
        Push(c, 0x0u);  // 006104B3 push 0x00
        c.edx = c.esp + 0x38u;  // 006104B5 lea edx, [esp+0x38]
        Push(c, 0xD786B4Cu);  // 006104B9 push 0xD786B4C
        Push(c, c.edx);  // 006104BE push edx
        W32(c.esp + 0xACu, 0x2u);  // 006104BF mov dword ptr [esp+0xAC], 0x02
        CallAt(c, R32(0x9221C4u), 0x006104D0);  // 006104CA call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 006104D0 add esp, 0x14
        c.ecx = c.esp + 0x2Cu;  // 006104D3 lea ecx, [esp+0x2C]
        c.esi = c.eax;  // 006104D7 mov esi, eax
        W32(c.esp + 0x98u, c.edi);  // 006104D9 mov [esp+0x98], edi
        CallAt(c, 0x0011D640, 0x006104E5);  // 006104E0 call 0x0011D640
        c.eax = c.esp + 0x48u;  // 006104E5 lea eax, [esp+0x48]
        Push(c, c.esi);  // 006104E9 push esi
        Push(c, c.eax);  // 006104EA push eax
        CallAt(c, R32(0x922BA0u), 0x006104F1);  // 006104EB call [0x00922BA0]
        c.ecx = R32(c.eax);  // 006104F1 mov ecx, [eax]
        W32(c.esp + 0x14u, c.ecx);  // 006104F3 mov [esp+0x14], ecx
        c.edx = R32(c.eax + 0x4u);  // 006104F7 mov edx, [eax+0x04]
        W32(c.esp + 0x18u, c.edx);  // 006104FA mov [esp+0x18], edx
        c.eax = R32(c.eax + 0x8u);  // 006104FE mov eax, [eax+0x08]
        c.ecx = c.esp + 0x5Cu;  // 00610501 lea ecx, [esp+0x5C]
        Push(c, c.esi);  // 00610505 push esi
        Push(c, c.ecx);  // 00610506 push ecx
        W32(c.esp + 0x24u, c.eax);  // 00610507 mov [esp+0x24], eax
        CallAt(c, R32(0x922B20u), 0x00610511);  // 0061050B call [0x00922B20]
        c.edx = R32(c.eax);  // 00610511 mov edx, [eax]
        W32(c.esp + 0x28u, c.edx);  // 00610513 mov [esp+0x28], edx
        c.ecx = R32(c.eax + 0x4u);  // 00610517 mov ecx, [eax+0x04]
        W32(c.esp + 0x2Cu, c.ecx);  // 0061051A mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x8u);  // 0061051E mov edx, [eax+0x08]
        c.eax = R32(0x921F04u);  // 00610521 mov eax, [0x00921F04]
        Push(c, 0x1u);  // 00610526 push 0x01
        W32(c.esp + 0x34u, c.edx);  // 00610528 mov [esp+0x34], edx
        c.eax = R32(c.eax + 0x854u);  // 0061052C mov eax, [eax+0x854]
        c.ecx = c.esp + 0x20u;  // 00610532 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00610536 push ecx
        c.edx = c.esp + 0x30u;  // 00610537 lea edx, [esp+0x30]
        Push(c, c.edx);  // 0061053B push edx
        Push(c, c.eax);  // 0061053C push eax
        CallAt(c, R32(0x9226F8u), 0x00610543);  // 0061053D call [0x009226F8]
        c.esp = c.esp + 0x20u;  // 00610543 add esp, 0x20
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 00610546 mov al, byte ptr [esp+0x28]
    if ((c.eax & 0xFF) != 0) {  // 0061054C jz 0x006105F8
        Push(c, 0x80EDE8u);  // 00610552 push 0x80EDE8
        c.ecx = c.esp + 0x2Cu;  // 00610557 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x00610560);  // 0061055B call 0x0011EB50
        Push(c, 0x0u);  // 00610560 push 0x00
        Push(c, 0x0u);  // 00610562 push 0x00
        Push(c, 0x0u);  // 00610564 push 0x00
        c.eax = c.esp + 0x34u;  // 00610566 lea eax, [esp+0x34]
        Push(c, 0xD786B4Cu);  // 0061056A push 0xD786B4C
        Push(c, c.eax);  // 0061056F push eax
        W32(c.esp + 0xACu, 0x3u);  // 00610570 mov dword ptr [esp+0xAC], 0x03
        CallAt(c, R32(0x9221C4u), 0x00610581);  // 0061057B call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 00610581 add esp, 0x14
        c.ecx = c.esp + 0x28u;  // 00610584 lea ecx, [esp+0x28]
        c.esi = c.eax;  // 00610588 mov esi, eax
        W32(c.esp + 0x98u, c.edi);  // 0061058A mov [esp+0x98], edi
        CallAt(c, 0x0011D640, 0x00610596);  // 00610591 call 0x0011D640
        c.ecx = c.esp + 0x48u;  // 00610596 lea ecx, [esp+0x48]
        Push(c, c.esi);  // 0061059A push esi
        Push(c, c.ecx);  // 0061059B push ecx
        CallAt(c, R32(0x922BA0u), 0x006105A2);  // 0061059C call [0x00922BA0]
        c.edx = R32(c.eax);  // 006105A2 mov edx, [eax]
        W32(c.esp + 0x14u, c.edx);  // 006105A4 mov [esp+0x14], edx
        c.ecx = R32(c.eax + 0x4u);  // 006105A8 mov ecx, [eax+0x04]
        W32(c.esp + 0x18u, c.ecx);  // 006105AB mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x8u);  // 006105AF mov edx, [eax+0x08]
        c.eax = c.esp + 0x5Cu;  // 006105B2 lea eax, [esp+0x5C]
        Push(c, c.esi);  // 006105B6 push esi
        Push(c, c.eax);  // 006105B7 push eax
        W32(c.esp + 0x24u, c.edx);  // 006105B8 mov [esp+0x24], edx
        CallAt(c, R32(0x922B20u), 0x006105C2);  // 006105BC call [0x00922B20]
        c.ecx = R32(c.eax);  // 006105C2 mov ecx, [eax]
        W32(c.esp + 0x28u, c.ecx);  // 006105C4 mov [esp+0x28], ecx
        c.edx = R32(c.eax + 0x4u);  // 006105C8 mov edx, [eax+0x04]
        c.ecx = R32(0x921F04u);  // 006105CB mov ecx, [0x00921F04]
        W32(c.esp + 0x2Cu, c.edx);  // 006105D1 mov [esp+0x2C], edx
        c.eax = R32(c.eax + 0x8u);  // 006105D5 mov eax, [eax+0x08]
        Push(c, 0x1u);  // 006105D8 push 0x01
        W32(c.esp + 0x34u, c.eax);  // 006105DA mov [esp+0x34], eax
        c.eax = R32(c.ecx + 0x8B8u);  // 006105DE mov eax, [ecx+0x8B8]
        c.edx = c.esp + 0x20u;  // 006105E4 lea edx, [esp+0x20]
        Push(c, c.edx);  // 006105E8 push edx
        c.ecx = c.esp + 0x30u;  // 006105E9 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 006105ED push ecx
        Push(c, c.eax);  // 006105EE push eax
        CallAt(c, R32(0x9226F8u), 0x006105F5);  // 006105EF call [0x009226F8]
        c.esp = c.esp + 0x20u;  // 006105F5 add esp, 0x20
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x30u)));  // 006105F8 mov al, byte ptr [esp+0x30]
    if ((c.eax & 0xFF) != 0) {  // 006105FE jz 0x006106B3
        Push(c, 0x80EDCCu);  // 00610604 push 0x80EDCC
        c.ecx = c.esp + 0x34u;  // 00610609 lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x00610612);  // 0061060D call 0x0011EB50
        Push(c, 0x0u);  // 00610612 push 0x00
        Push(c, 0x0u);  // 00610614 push 0x00
        Push(c, 0x0u);  // 00610616 push 0x00
        c.edx = c.esp + 0x3Cu;  // 00610618 lea edx, [esp+0x3C]
        Push(c, 0xD786B4Cu);  // 0061061C push 0xD786B4C
        Push(c, c.edx);  // 00610621 push edx
        W32(c.esp + 0xACu, 0x4u);  // 00610622 mov dword ptr [esp+0xAC], 0x04
        CallAt(c, R32(0x9221C4u), 0x00610633);  // 0061062D call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 00610633 add esp, 0x14
        c.ecx = c.esp + 0x30u;  // 00610636 lea ecx, [esp+0x30]
        c.esi = c.eax;  // 0061063A mov esi, eax
        W32(c.esp + 0x98u, c.edi);  // 0061063C mov [esp+0x98], edi
        CallAt(c, 0x0011D640, 0x00610648);  // 00610643 call 0x0011D640
        c.eax = c.esp + 0x78u;  // 00610648 lea eax, [esp+0x78]
        Push(c, c.esi);  // 0061064C push esi
        Push(c, c.eax);  // 0061064D push eax
        CallAt(c, R32(0x922BA0u), 0x00610654);  // 0061064E call [0x00922BA0]
        c.ecx = R32(c.eax);  // 00610654 mov ecx, [eax]
        W32(c.esp + 0x74u, c.ecx);  // 00610656 mov [esp+0x74], ecx
        c.edx = R32(c.eax + 0x4u);  // 0061065A mov edx, [eax+0x04]
        W32(c.esp + 0x78u, c.edx);  // 0061065D mov [esp+0x78], edx
        c.eax = R32(c.eax + 0x8u);  // 00610661 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x8Cu;  // 00610664 lea ecx, [esp+0x8C]
        Push(c, c.esi);  // 0061066B push esi
        Push(c, c.ecx);  // 0061066C push ecx
        W32(c.esp + 0x84u, c.eax);  // 0061066D mov [esp+0x84], eax
        CallAt(c, R32(0x922B20u), 0x0061067A);  // 00610674 call [0x00922B20]
        c.edx = R32(c.eax);  // 0061067A mov edx, [eax]
        W32(c.esp + 0x70u, c.edx);  // 0061067C mov [esp+0x70], edx
        c.ecx = R32(c.eax + 0x4u);  // 00610680 mov ecx, [eax+0x04]
        W32(c.esp + 0x74u, c.ecx);  // 00610683 mov [esp+0x74], ecx
        c.edx = R32(c.eax + 0x8u);  // 00610687 mov edx, [eax+0x08]
        Push(c, 0x1u);  // 0061068A push 0x01
        W32(c.esp + 0x7Cu, c.edx);  // 0061068C mov [esp+0x7C], edx
        c.edx = R32(0x921F04u);  // 00610690 mov edx, [0x00921F04]
        c.eax = c.esp + 0x80u;  // 00610696 lea eax, [esp+0x80]
        Push(c, c.eax);  // 0061069D push eax
        c.eax = R32(c.edx + 0x95Cu);  // 0061069E mov eax, [edx+0x95C]
        c.ecx = c.esp + 0x78u;  // 006106A4 lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 006106A8 push ecx
        Push(c, c.eax);  // 006106A9 push eax
        CallAt(c, R32(0x9226F8u), 0x006106B0);  // 006106AA call [0x009226F8]
        c.esp = c.esp + 0x20u;  // 006106B0 add esp, 0x20
    }
    c.ecx = R32(c.esp + 0x90u);  // 006106B3 mov ecx, [esp+0x90]
    c.edi = Pop(c);  // 006106BA pop edi
    c.esi = Pop(c);  // 006106BB pop esi
    c.ebx = Pop(c);  // 006106BC pop ebx
    W32(c.fs_base, c.ecx);  // 006106BD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x90u;  // 006106C4 add esp, 0x90
    return Ret(c);  // 006106CA ret
}

// BroLvl_pianlupo_ScrEnt_GetTarget_script_sound_IsDefined (00645290): calls ScrCall_ScrEnt_GetTarget, ScrField_script_sound_IsDefined, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's ScrIface_Alloc, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, Vec3_SetScaled, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, the script interface's GScr_Delete, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_pianlupo_ScrEnt_GetTarget_script_sound_IsDefined(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 00645290 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00645296 push 0xFFFFFFFF
    Push(c, 0x357459u);  // 00645298 push 0x357459
    Push(c, c.eax);  // 0064529D push eax
    W32(c.fs_base, c.esp);  // 0064529E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xD4u;  // 006452A5 sub esp, 0xD4
    Push(c, c.ebx);  // 006452AB push ebx
    Push(c, c.ebp);  // 006452AC push ebp
    Push(c, c.esi);  // 006452AD push esi
    Push(c, c.edi);  // 006452AE push edi
    c.eax = c.esp + 0x10u;  // 006452AF lea eax, [esp+0x10]
    Push(c, c.eax);  // 006452B3 push eax
    c.ecx = c.esp + 0xF8u;  // 006452B4 lea ecx, [esp+0xF8]
    CallAt(c, 0x00119E50, 0x006452C0);  // 006452BB call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 006452C3 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 006452C7 setz bl
    CallAt(c, 0x0011D640, 0x006452CF);  // 006452CA call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_00645A14;  // 006452D1 jnz 0x00645A14
    c.esi = R32(c.esp + 0xF4u);  // 006452D7 mov esi, [esp+0xF4]
    Push(c, c.ecx);  // 006452DE push ecx
    c.eax = c.esp;  // 006452DF mov eax, esp
    c.ecx = c.esp + 0x2Bu;  // 006452E1 lea ecx, [esp+0x2B]
    W32(c.esp + 0x40u, c.esp);  // 006452E5 mov [esp+0x40], esp
    Push(c, c.ecx);  // 006452E9 push ecx
    W32(c.eax, c.esi);  // 006452EA mov [eax], esi
    CallAt(c, 0x00190730, 0x006452F1);  // 006452EC call 0x00190730
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006452F1 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006452F3 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00645A14;  // 006452F8 jz 0x00645A14
    c.edx = c.esp + 0x74u;  // 006452FE lea edx, [esp+0x74]
    Push(c, c.esi);  // 00645302 push esi
    Push(c, c.edx);  // 00645303 push edx
    CallAt(c, R32(0x922B20u), 0x0064530A);  // 00645304 call [0x00922B20]
    c.edi = R32(c.eax);  // 0064530A mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 0064530C mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 0064530F mov ebp, [eax+0x08]
    Push(c, c.esi);  // 00645312 push esi
    CallAt(c, 0x0011DB20, 0x00645318);  // 00645313 call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 00645318 add esp, 0x0C
    if (c.eax == 0) {  // 0064531D jnz 0x00645324
        c.eax = 0x922E94u;  // 0064531F mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 00645324 push 0x1CD93
    c.ecx = c.eax;  // 00645329 mov ecx, eax
    CallAt(c, 0x00602A40, 0x00645330);  // 0064532B call 0x00602A40
    c.esi = c.eax;  // 00645330 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00645332 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00645337 jnbe 0x00645344
        Push(c, 0x4u);  // 00645339 push 0x04
        Push(c, 0x1u);  // 0064533B push 0x01
        c.ecx = c.esi;  // 0064533D mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x00645344);  // 0064533F call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 00645344 mov eax, [esi]
    W32(c.eax, c.edi);  // 00645346 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 00645348 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 0064534B mov [eax+0x08], ebp
    c.eax = c.esp + 0x10u;  // 0064534E lea eax, [esp+0x10]
    Push(c, c.eax);  // 00645352 push eax
    c.ecx = c.esp + 0xF8u;  // 00645353 lea ecx, [esp+0xF8]
    CallAt(c, 0x00119E50, 0x0064535F);  // 0064535A call 0x00119E50
    Push(c, 0x0u);  // 0064535F push 0x00
    Push(c, 0x0u);  // 00645361 push 0x00
    Push(c, 0x0u);  // 00645363 push 0x00
    Push(c, 0xD786B4Cu);  // 00645365 push 0xD786B4C
    Push(c, c.eax);  // 0064536A push eax
    W32(c.esp + 0x100u, 0x0u);  // 0064536B mov dword ptr [esp+0x100], 0x00
    CallAt(c, R32(0x9221C4u), 0x0064537C);  // 00645376 call [0x009221C4]
    c.ebx = c.eax;  // 0064537C mov ebx, eax
    c.esp = c.esp + 0x14u;  // 0064537E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00645381 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.ebx);  // 00645385 mov [esp+0x14], ebx
    W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 00645389 mov dword ptr [esp+0xEC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00645399);  // 00645394 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 00645399 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 006453A1 push ebx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006453A2 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006453A8 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006453AE movss [esp+0x24], xmm0
    CallAt(c, R32(0x922214u), 0x006453BA);  // 006453B4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006453BA add esp, 0x04
    if (c.eax != 0) goto loc_00645400;  // 006453BF jnz 0x00645400
    c.ebp = R32(c.esp + 0xF4u);  // 006453C1 mov ebp, [esp+0xF4]
loc_006453C8:
    Push(c, 0xCu);  // 006453C8 push 0x0C
    CallAt(c, R32(0x922928u), 0x006453D0);  // 006453CA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006453D0 add esp, 0x04
    if (c.eax == 0) goto loc_006459FF;  // 006453D5 jz 0x006459FF
    W32(c.eax, 0x7F5BA0u);  // 006453DB mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x6436D0u);  // 006453E1 mov dword ptr [eax+0x04], 0x6436D0
    W32(c.eax + 0x8u, c.ebp);  // 006453E8 mov [eax+0x08], ebp
    goto loc_00645A01;  // 006453EB jmp 0x00645A01
loc_006453F0:
    c.ebx = R32(c.esp + 0x14u);  // 006453F0 mov ebx, [esp+0x14]
    goto loc_00645400;  // 006453F4 jmp 0x00645400
loc_00645400:
    c.ebp = R32(c.esp + 0xF4u);  // 00645400 mov ebp, [esp+0xF4]
    Push(c, c.ebp);  // 00645407 push ebp
    CallAt(c, 0x0011DB20, 0x0064540D);  // 00645408 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0064540D add esp, 0x04
    if (c.eax == 0) {  // 00645412 jnz 0x00645419
        c.eax = 0x922E94u;  // 00645414 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 00645419 push 0x1CD93
    c.ecx = c.eax;  // 0064541E mov ecx, eax
    CallAt(c, 0x00602A40, 0x00645425);  // 00645420 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 00645425 mov esi, [eax+0x08]
    Push(c, c.ebp);  // 00645428 push ebp
    CallAt(c, 0x0011DB20, 0x0064542E);  // 00645429 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0064542E add esp, 0x04
    if (c.eax == 0) {  // 00645433 jnz 0x0064543A
        c.eax = 0x922E94u;  // 00645435 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 0064543A push 0x1CD93
    c.ecx = c.eax;  // 0064543F mov ecx, eax
    CallAt(c, 0x00602A40, 0x00645446);  // 00645441 call 0x00602A40
    c.edi = c.eax;  // 00645446 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 00645448 mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 0064544B dec esi
    if (c.esi < c.eax) {  // 0064544E jnb 0x0064545A
        c.edx = R32(c.edi);  // 00645450 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 00645452 lea ecx, [esi+esi*2]
        c.esi = c.edx + c.ecx * 4;  // 00645455 lea esi, [edx+ecx*4]
        goto loc_00645471;  // 00645458 jmp 0x00645471
    }
    c.eax = c.esi + 0x4u;  // 0064545A lea eax, [esi+0x04]
    Push(c, c.eax);  // 0064545D push eax
    c.ecx = c.esi + 0x1u;  // 0064545E lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 00645461 push ecx
    c.ecx = c.edi;  // 00645462 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x00645469);  // 00645464 call 0x0045CDE0
    c.eax = R32(c.edi);  // 00645469 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 0064546B lea edx, [esi+esi*2]
    c.esi = c.eax + c.edx * 4;  // 0064546E lea esi, [eax+edx*4]
loc_00645471:
    c.ecx = c.esp + 0xB4u;  // 00645471 lea ecx, [esp+0xB4]
    Push(c, c.ebx);  // 00645478 push ebx
    Push(c, c.ecx);  // 00645479 push ecx
    CallAt(c, R32(0x922B20u), 0x00645480);  // 0064547A call [0x00922B20]
    c.edx = R32(c.eax);  // 00645480 mov edx, [eax]
    W32(c.esp + 0x94u, c.edx);  // 00645482 mov [esp+0x94], edx
    c.ecx = R32(c.eax + 0x4u);  // 00645489 mov ecx, [eax+0x04]
    W32(c.esp + 0x98u, c.ecx);  // 0064548C mov [esp+0x98], ecx
    c.edx = R32(c.eax + 0x8u);  // 00645493 mov edx, [eax+0x08]
    c.eax = c.esp + 0x94u;  // 00645496 lea eax, [esp+0x94]
    Push(c, c.esi);  // 0064549D push esi
    Push(c, c.eax);  // 0064549E push eax
    W32(c.esp + 0xA4u, c.edx);  // 0064549F mov [esp+0xA4], edx
    CallAt(c, R32(0x922268u), 0x006454AC);  // 006454A6 call [0x00922268]
    FstpF(c, c.esp + 0x48u);  // 006454AC fstp [esp+0x48]
    Push(c, c.ebp);  // 006454B0 push ebp
    CallAt(c, 0x0011DB20, 0x006454B6);  // 006454B1 call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 006454B6 add esp, 0x14
    if (c.eax == 0) {  // 006454BB jnz 0x006454C2
        c.eax = 0x922E94u;  // 006454BD mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006454C2 push 0x1CD93
    c.ecx = c.eax;  // 006454C7 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006454CE);  // 006454C9 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 006454CE mov esi, [eax+0x08]
    Push(c, c.ebp);  // 006454D1 push ebp
    CallAt(c, 0x0011DB20, 0x006454D7);  // 006454D2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006454D7 add esp, 0x04
    if (c.eax == 0) {  // 006454DC jnz 0x006454E3
        c.eax = 0x922E94u;  // 006454DE mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006454E3 push 0x1CD93
    c.ecx = c.eax;  // 006454E8 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006454EF);  // 006454EA call 0x00602A40
    c.edi = c.eax;  // 006454EF mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 006454F1 mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 006454F4 dec esi
    if (c.esi < c.eax) {  // 006454F7 jnb 0x00645503
        c.edx = R32(c.edi);  // 006454F9 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 006454FB lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 006454FE lea eax, [edx+ecx*4]
        goto loc_0064551A;  // 00645501 jmp 0x0064551A
    }
    c.eax = c.esi + 0x4u;  // 00645503 lea eax, [esi+0x04]
    Push(c, c.eax);  // 00645506 push eax
    c.ecx = c.esi + 0x1u;  // 00645507 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 0064550A push ecx
    c.ecx = c.edi;  // 0064550B mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x00645512);  // 0064550D call 0x0045CDE0
    c.eax = R32(c.edi);  // 00645512 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 00645514 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 00645517 lea eax, [eax+edx*4]
loc_0064551A:
    c.ecx = R32(c.eax);  // 0064551A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0064551C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064551F mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 00645522 mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x38u);  // 00645526 mov ecx, [esp+0x38]
    W32(c.esp + 0x10u, c.ecx);  // 0064552A mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0064552E movss xmm0, dword ptr [esp+0x10]
    fa = c.xmm[0].f[0]; fb = F(0x83EBB8u);
    W32(c.esp + 0x2Cu, c.edx);  // 0064553B mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.eax);  // 0064553F mov [esp+0x30], eax
    if (fa > fb) {  // 00645543 jbe 0x0064554C
        c.eax = 0x1u;  // 00645545 mov eax, 0x01
        goto loc_0064554E;  // 0064554A jmp 0x0064554E
    }
    c.eax = 0u;  // 0064554C xor eax, eax
loc_0064554E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0064554E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00645559 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00645834;  // 0064555D jnp 0x00645834
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00645563 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F028u));  // 00645569 mulss xmm0, [0x0083F028]
    c.ecx = R32(0x922EC0u);  // 00645571 mov ecx, [0x00922EC0]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00645577 cvttss2si eax, xmm0
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0064557D cvtsi2ss xmm0, eax
    if (ua == ub) {  // 00645581 jnz 0x0064558B
        LoadSS(c, 0, R32(0x922EACu));  // 00645583 movss xmm0, dword ptr [0x00922EAC]
    }
    c.edx = c.esp + 0xCCu;  // 0064558B lea edx, [esp+0xCC]
    Push(c, c.ebx);  // 00645592 push ebx
    Push(c, c.edx);  // 00645593 push edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00645594 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922B20u), 0x006455A0);  // 0064559A call [0x00922B20]
    c.ecx = R32(c.eax);  // 006455A0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006455A2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006455A5 mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 006455A8 mov [esp+0x64], ecx
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 006455AC movss xmm2, dword ptr [esp+0x64]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 006455B2 subss xmm2, [esp+0x30]
    W32(c.esp + 0x68u, c.edx);  // 006455B8 mov [esp+0x68], edx
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 006455BC movss xmm1, dword ptr [esp+0x68]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 006455C2 subss xmm1, [esp+0x34]
    W32(c.esp + 0x6Cu, c.eax);  // 006455C8 mov [esp+0x6C], eax
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 006455CC movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 006455D2 subss xmm0, [esp+0x38]
    c.ecx = c.esp + 0x88u;  // 006455D8 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 006455DF push ecx
    c.edx = c.esp + 0x58u;  // 006455E0 lea edx, [esp+0x58]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 006455E4 movss [esp+0x94], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006455ED movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006455F5 push edx
    W32(c.esp + 0x90u, c.xmm[2].u[0]);  // 006455F6 movss [esp+0x90], xmm2
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 006455FF movss [esp+0x94], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00645608 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0064560E movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00645614 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922284u), 0x00645620);  // 0064561A call [0x00922284]
    c.eax = R32(c.esp + 0x5Cu);  // 00645620 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 00645624 mov ecx, [esp+0x60]
    LoadSS(c, 0, R32(0x922EB8u));  // 00645628 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x64u);  // 00645630 mov edx, [esp+0x64]
    W32(c.esp + 0x28u, c.eax);  // 00645634 mov [esp+0x28], eax
    c.eax = c.esp + 0x28u;  // 00645638 lea eax, [esp+0x28]
    W32(c.esp + 0x2Cu, c.ecx);  // 0064563C mov [esp+0x2C], ecx
    Push(c, c.eax);  // 00645640 push eax
    c.ecx = c.esp + 0x54u;  // 00645641 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00645645 push ecx
    W32(c.esp + 0x38u, c.edx);  // 00645646 mov [esp+0x38], edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0064564A movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00645650 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00645656 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922290u), 0x00645662);  // 0064565C call [0x00922290]
    c.edx = R32(c.esp + 0x58u);  // 00645662 mov edx, [esp+0x58]
    c.eax = R32(c.esp + 0x5Cu);  // 00645666 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 0064566A mov ecx, [esp+0x60]
    W32(c.esp + 0x30u, c.edx);  // 0064566E mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x4Cu);  // 00645672 mov edx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 00645676 add esp, 0x18
    W32(c.esp + 0x1Cu, c.eax);  // 00645679 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.ecx);  // 0064567D mov [esp+0x20], ecx
    c.ebx = 0u;  // 00645681 xor ebx, ebx
    W32(c.esp + 0x10u, c.edx);  // 00645683 mov [esp+0x10], edx
    goto loc_00645690;  // 00645687 jmp 0x00645690
loc_00645690:
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00645690 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00645696 cvtsi2ss xmm0, ebx
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0064569D jbe 0x006456A6
        c.eax = 0x1u;  // 0064569F mov eax, 0x01
        goto loc_006456A8;  // 006456A4 jmp 0x006456A8
    }
    c.eax = 0u;  // 006456A6 xor eax, eax
loc_006456A8:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006456A8 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006456B3 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00645830;  // 006456B7 jnp 0x00645830
    Push(c, c.ebp);  // 006456BD push ebp
    CallAt(c, 0x0011DB20, 0x006456C3);  // 006456BE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006456C3 add esp, 0x04
    if (c.eax == 0) {  // 006456C8 jnz 0x006456CF
        c.eax = 0x922E94u;  // 006456CA mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006456CF push 0x1CD93
    c.ecx = c.eax;  // 006456D4 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006456DB);  // 006456D6 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 006456DB mov esi, [eax+0x08]
    Push(c, c.ebp);  // 006456DE push ebp
    CallAt(c, 0x0011DB20, 0x006456E4);  // 006456DF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006456E4 add esp, 0x04
    if (c.eax == 0) {  // 006456E9 jnz 0x006456F0
        c.eax = 0x922E94u;  // 006456EB mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006456F0 push 0x1CD93
    c.ecx = c.eax;  // 006456F5 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006456FC);  // 006456F7 call 0x00602A40
    c.edi = c.eax;  // 006456FC mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 006456FE mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 00645701 dec esi
    if (c.esi < c.eax) {  // 00645704 jnb 0x00645710
        c.ecx = R32(c.edi);  // 00645706 mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 00645708 lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 4;  // 0064570B lea eax, [ecx+eax*4]
        goto loc_00645727;  // 0064570E jmp 0x00645727
    }
    c.edx = c.esi + 0x4u;  // 00645710 lea edx, [esi+0x04]
    Push(c, c.edx);  // 00645713 push edx
    c.eax = c.esi + 0x1u;  // 00645714 lea eax, [esi+0x01]
    Push(c, c.eax);  // 00645717 push eax
    c.ecx = c.edi;  // 00645718 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x0064571F);  // 0064571A call 0x0045CDE0
    c.edx = R32(c.edi);  // 0064571F mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 00645721 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 00645724 lea eax, [edx+ecx*4]
loc_00645727:
    c.ecx = R32(c.eax);  // 00645727 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00645729 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0064572C mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EBB8u));  // 0064572F movss xmm0, dword ptr [0x0083EBB8]
    Push(c, c.ecx);  // 00645737 push ecx
    W32(c.esp + 0x34u, c.eax);  // 00645738 mov [esp+0x34], eax
    c.eax = c.esp;  // 0064573C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0064573E movss [eax], xmm0
    c.eax = R32(c.esp + 0x20u);  // 00645742 mov eax, [esp+0x20]
    W32(c.esp + 0x2Cu, c.ecx);  // 00645746 mov [esp+0x2C], ecx
    W32(c.esp + 0xB4u, c.esp);  // 0064574A mov [esp+0xB4], esp
    W32(c.esp + 0x30u, c.edx);  // 00645751 mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00645755 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 00645759 sub esp, 0x0C
    c.ecx = c.esp;  // 0064575C mov ecx, esp
    W32(c.ecx, c.edx);  // 0064575E mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 00645760 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 00645764 mov [ecx+0x04], eax
    c.eax = c.esp + 0xD0u;  // 00645767 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 0064576E push eax
    W32(c.ecx + 0x8u, c.edx);  // 0064576F mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x00645777);  // 00645772 call 0x00182090
    LoadSS(c, 0, R32(c.eax));  // 00645777 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 0064577B addss xmm0, [esp+0x3C]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00645781 movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00645787 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x40u));  // 0064578C addss xmm0, [esp+0x40]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00645792 movss [esp+0x80], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0064579B movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 006457A0 addss xmm0, [esp+0x44]
    Push(c, c.ebp);  // 006457A6 push ebp
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 006457A7 movss [esp+0x88], xmm0
    CallAt(c, 0x0011DB20, 0x006457B5);  // 006457B0 call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 006457B5 add esp, 0x18
    if (c.eax == 0) {  // 006457BA jnz 0x006457C1
        c.eax = 0x922E94u;  // 006457BC mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006457C1 push 0x1CD93
    c.ecx = c.eax;  // 006457C6 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006457CD);  // 006457C8 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 006457CD mov esi, [eax+0x08]
    Push(c, c.ebp);  // 006457D0 push ebp
    CallAt(c, 0x0011DB20, 0x006457D6);  // 006457D1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006457D6 add esp, 0x04
    if (c.eax == 0) {  // 006457DB jnz 0x006457E2
        c.eax = 0x922E94u;  // 006457DD mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006457E2 push 0x1CD93
    c.ecx = c.eax;  // 006457E7 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006457EE);  // 006457E9 call 0x00602A40
    c.edi = c.eax;  // 006457EE mov edi, eax
    if (c.esi < R32(c.edi + 0x8u)) {  // 006457F3 jnb 0x006457FF
        c.edx = R32(c.edi);  // 006457F5 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 006457F7 lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 006457FA lea eax, [edx+ecx*4]
        goto loc_00645816;  // 006457FD jmp 0x00645816
    }
    c.eax = c.esi + 0x4u;  // 006457FF lea eax, [esi+0x04]
    Push(c, c.eax);  // 00645802 push eax
    c.ecx = c.esi + 0x1u;  // 00645803 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 00645806 push ecx
    c.ecx = c.edi;  // 00645807 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x0064580E);  // 00645809 call 0x0045CDE0
    c.eax = R32(c.edi);  // 0064580E mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 00645810 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 00645813 lea eax, [eax+edx*4]
loc_00645816:
    c.ecx = R32(c.esp + 0x68u);  // 00645816 mov ecx, [esp+0x68]
    c.edx = R32(c.esp + 0x6Cu);  // 0064581A mov edx, [esp+0x6C]
    W32(c.eax, c.ecx);  // 0064581E mov [eax], ecx
    c.ecx = R32(c.esp + 0x70u);  // 00645820 mov ecx, [esp+0x70]
    W32(c.eax + 0x4u, c.edx);  // 00645824 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00645827 mov [eax+0x08], ecx
    c.ebx = c.ebx + 1u;  // 0064582A inc ebx
    goto loc_00645690;  // 0064582B jmp 0x00645690
loc_00645830:
    c.ebx = R32(c.esp + 0x14u);  // 00645830 mov ebx, [esp+0x14]
loc_00645834:
    c.edx = c.esp + 0xD8u;  // 00645834 lea edx, [esp+0xD8]
    Push(c, c.ebx);  // 0064583B push ebx
    Push(c, c.edx);  // 0064583C push edx
    CallAt(c, R32(0x922B20u), 0x00645843);  // 0064583D call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 00645843 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 00645846 mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 00645849 mov ebx, [eax]
    Push(c, c.ebp);  // 0064584B push ebp
    W32(c.esp + 0x84u, c.ecx);  // 0064584C mov [esp+0x84], ecx
    W32(c.esp + 0x88u, c.edx);  // 00645853 mov [esp+0x88], edx
    CallAt(c, 0x0011DB20, 0x0064585F);  // 0064585A call 0x0011DB20
    c.esi = c.eax;  // 0064585F mov esi, eax
    c.edi = 0u;  // 00645861 xor edi, edi
    c.esp = c.esp + 0xCu;  // 00645863 add esp, 0x0C
    if (c.esi == c.edi) {  // 00645868 jnz 0x0064586F
        c.esi = 0x922E94u;  // 0064586A mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 0064586F push 0x1CD93
    c.ecx = c.esi;  // 00645874 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0064587B);  // 00645876 call 0x0011DB70
    if (c.eax == c.edi) {  // 0064587D jnz 0x006458C0
        W32(c.esp + 0xA4u, c.edi);  // 0064587F mov [esp+0xA4], edi
        W32(c.esp + 0xA8u, c.edi);  // 00645886 mov [esp+0xA8], edi
        W32(c.esp + 0xACu, c.edi);  // 0064588D mov [esp+0xAC], edi
        c.eax = c.esp + 0xA4u;  // 00645894 lea eax, [esp+0xA4]
        Push(c, c.eax);  // 0064589B push eax
        Push(c, 0x1CD93u);  // 0064589C push 0x1CD93
        c.ecx = c.esi;  // 006458A1 mov ecx, esi
        W32(c.esp + 0xF4u, 0x1u);  // 006458A3 mov dword ptr [esp+0xF4], 0x01
        CallAt(c, 0x006029C0, 0x006458B3);  // 006458AE call 0x006029C0
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 006458B3 mov dword ptr [esp+0xEC], 0xFFFFFFFF
        c.edi = c.edi;  // 006458BE mov edi, edi
    }
    c.eax = R32(c.eax);  // 006458C0 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 006458C2 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 006458C5 push ebp
    CallAt(c, 0x0011DB20, 0x006458CB);  // 006458C6 call 0x0011DB20
    c.esi = c.eax;  // 006458CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 006458CD add esp, 0x04
    if (c.esi == 0) {  // 006458D2 jnz 0x006458D9
        c.esi = 0x922E94u;  // 006458D4 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006458D9 push 0x1CD93
    c.ecx = c.esi;  // 006458DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006458E5);  // 006458E0 call 0x0011DB70
    c.ecx = 0u;  // 006458E5 xor ecx, ecx
    if (c.eax == c.ecx) {  // 006458E9 jnz 0x00645930
        W32(c.esp + 0x98u, c.ecx);  // 006458EB mov [esp+0x98], ecx
        W32(c.esp + 0x9Cu, c.ecx);  // 006458F2 mov [esp+0x9C], ecx
        W32(c.esp + 0xA0u, c.ecx);  // 006458F9 mov [esp+0xA0], ecx
        c.ecx = c.esp + 0x98u;  // 00645900 lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 00645907 push ecx
        Push(c, 0x1CD93u);  // 00645908 push 0x1CD93
        c.ecx = c.esi;  // 0064590D mov ecx, esi
        W32(c.esp + 0xF4u, 0x2u);  // 0064590F mov dword ptr [esp+0xF4], 0x02
        CallAt(c, 0x006029C0, 0x0064591F);  // 0064591A call 0x006029C0
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 0064591F mov dword ptr [esp+0xEC], 0xFFFFFFFF
        c.ecx = 0u;  // 0064592A xor ecx, ecx
        c.esp = c.esp;  // 0064592C lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 00645930 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 00645935 jnb 0x00645941
        c.eax = R32(c.esi);  // 00645937 mov eax, [esi]
        c.edx = c.edi + c.edi * 2;  // 00645939 lea edx, [edi+edi*2]
        c.eax = c.eax + c.edx * 4;  // 0064593C lea eax, [eax+edx*4]
        goto loc_0064595A;  // 0064593F jmp 0x0064595A
    }
    c.ecx = c.edi + 0x4u;  // 00645941 lea ecx, [edi+0x04]
    Push(c, c.ecx);  // 00645944 push ecx
    c.edx = c.edi + 0x1u;  // 00645945 lea edx, [edi+0x01]
    Push(c, c.edx);  // 00645948 push edx
    c.ecx = c.esi;  // 00645949 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x00645950);  // 0064594B call 0x0045CDE0
    c.ecx = R32(c.esi);  // 00645950 mov ecx, [esi]
    c.eax = c.edi + c.edi * 2;  // 00645952 lea eax, [edi+edi*2]
    c.eax = c.ecx + c.eax * 4;  // 00645955 lea eax, [ecx+eax*4]
    c.ecx = 0u;  // 00645958 xor ecx, ecx
loc_0064595A:
    c.edx = R32(c.esp + 0x78u);  // 0064595A mov edx, [esp+0x78]
    c.esi = R32(c.esp + 0x14u);  // 0064595E mov esi, [esp+0x14]
    W32(c.eax, c.ebx);  // 00645962 mov [eax], ebx
    W32(c.eax + 0x4u, c.edx);  // 00645964 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x7Cu);  // 00645967 mov edx, [esp+0x7C]
    W32(c.eax + 0x8u, c.edx);  // 0064596B mov [eax+0x08], edx
    c.eax = c.esp + 0x58u;  // 0064596E lea eax, [esp+0x58]
    W32(c.esp + 0x14u, c.ecx);  // 00645972 mov [esp+0x14], ecx
    Push(c, c.eax);  // 00645976 push eax
    c.ecx = c.esp + 0x14u;  // 00645977 lea ecx, [esp+0x14]
    W32(c.esp + 0x14u, c.esi);  // 0064597B mov [esp+0x14], esi
    CallAt(c, 0x00119E50, 0x00645984);  // 0064597F call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x58u;  // 00645987 lea ecx, [esp+0x58]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0064598B setnz bl
    CallAt(c, 0x0011D640, 0x00645993);  // 0064598E call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00645995 jz 0x006459DD
        c.ecx = c.esp + 0x3Cu;  // 00645997 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0064599B push ecx
        c.ecx = c.esp + 0x14u;  // 0064599C lea ecx, [esp+0x14]
        CallAt(c, 0x00119E50, 0x006459A5);  // 006459A0 call 0x00119E50
        Push(c, 0x0u);  // 006459A5 push 0x00
        Push(c, 0x0u);  // 006459A7 push 0x00
        Push(c, 0x0u);  // 006459A9 push 0x00
        Push(c, 0xD786B4Cu);  // 006459AB push 0xD786B4C
        Push(c, c.eax);  // 006459B0 push eax
        W32(c.esp + 0x100u, 0x3u);  // 006459B1 mov dword ptr [esp+0x100], 0x03
        CallAt(c, R32(0x9221C4u), 0x006459C2);  // 006459BC call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 006459C2 add esp, 0x14
        c.ecx = c.esp + 0x3Cu;  // 006459C5 lea ecx, [esp+0x3C]
        W32(c.esp + 0x14u, c.eax);  // 006459C9 mov [esp+0x14], eax
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 006459CD mov dword ptr [esp+0xEC], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006459DD);  // 006459D8 call 0x0011D640
    }
    Push(c, c.esi);  // 006459DD push esi
    CallAt(c, R32(0x922540u), 0x006459E4);  // 006459DE call [0x00922540]
    c.edx = R32(c.esp + 0x18u);  // 006459E4 mov edx, [esp+0x18]
    Push(c, c.edx);  // 006459E8 push edx
    CallAt(c, R32(0x922214u), 0x006459EF);  // 006459E9 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 006459EF add esp, 0x08
    if (c.eax != 0) goto loc_006453F0;  // 006459F4 jnz 0x006453F0
    goto loc_006453C8;  // 006459FA jmp 0x006453C8
loc_006459FF:
    c.eax = 0u;  // 006459FF xor eax, eax
loc_00645A01:
    Push(c, 0x0u);  // 00645A01 push 0x00
    Push(c, c.eax);  // 00645A03 push eax
    Push(c, c.ebp);  // 00645A04 push ebp
    Push(c, 0x0u);  // 00645A05 push 0x00
    Push(c, 0x0u);  // 00645A07 push 0x00
    Push(c, 0x0u);  // 00645A09 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00645A11);  // 00645A0B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00645A11 add esp, 0x18
loc_00645A14:
    c.ecx = R32(c.esp + 0xE4u);  // 00645A14 mov ecx, [esp+0xE4]
    c.edi = Pop(c);  // 00645A1B pop edi
    c.esi = Pop(c);  // 00645A1C pop esi
    c.ebp = Pop(c);  // 00645A1D pop ebp
    W32(c.fs_base, c.ecx);  // 00645A1E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00645A25 pop ebx
    c.esp = c.esp + 0xE0u;  // 00645A26 add esp, 0xE0
    return Ret(c);  // 00645A2C ret
}

// LevelScript_pianlupo_CallFunctionByHash (0065B260): calls Scr_StartThreadFunctor1 (7 times), Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThreadFunctor1 (11 times), Scr_StartThread_ent_i_ent_PROLOGUE, Scr_StartThreadFunctor1 (5 times), Scr_StartThread_ent_ent_PROLOGUE, Scr_StartThreadFunctor1 (5 times); threads of Bro__treefall_callbacked__treefall, Bro__spawner_gmi__KillFriends_MissionFail_OnDamage, Bro_piano_lupo__event8_radio_room, BroScr_SetupStackers, Bro_piano_lupo__ev5_hawkins_armor, Bro_piano_lupo__event3_wave1, Bro_piano_lupo__event5_falling_ruins, Bro__spawner_gmi__KillFriends_Damage_Think, Bro_piano_lupo__event3_wave2, Bro_piano_lupo__event6_move_into_caves_queue, Bro_piano_lupo__event5_medic_trig, Bro_piano_lupo__event3_begin, Bro_piano_lupo__event4_player_attacks_convoy, BroLvl_piano_lupo_SetupEvent5Dia03, BroLvl_piano_lupo_Event5RoadDrones2, BroLvl_piano_lupo_Event5RoadDrones1, Bro_piano_lupo__event5_dia_06, Bro_piano_lupo__event2_house_esplode, Bro_piano_lupo__event5_dia_29, Bro__window_gmi__new_window_break, Bro_piano_lupo__event5_bazooka_guy, BroScr_WindowBreakSetup, Bro_piano_lupo__event6_rockhider, Bro__spawner_gmi__Allies_Death, Bro_piano_lupo__event5_river_init, Bro_piano_lupo__event6b_spawn_tanks, Bro__util__Switch_Music, Bro_piano_lupo__event4_scene_anim_goals, BroScr_AiSpawnInit, Bro_piano_lupo__event6_think, Bro_piano_lupo__event3_wave1_end, Bro_piano_lupo__event3_wave2_end, Bro_piano_lupo__CheckPoint_11, BroScr_SetupSpawnerTriggers, Bro__spawner_gmi__KillFriends_MissionFail_OnDeath, BroScr_SetupExploders, Bro_piano_lupo__event6_tunnel_crash, BroScr_PanzerfaustAmmoBox, Bro_piano_lupo__event5_stuka_bomb_run, Bro_piano_lupo__event6_end_mortar_line, BroScr_MgUserGoToNode, Bro_piano_lupo__event8_init, BroScr_EmptyFunc, BroScr_SetupStackers_2, Bro_piano_lupo__event5_end_battle, Bro__spawner_gmi__tanksquish, Bro_piano_lupo__event6_tree_fall, Bro_piano_lupo__event6_start_anims, Bro__spawner_gmi__friendly_wave_callback, Bro_piano_lupo__event6b_spawn_tanks_real, Bro_piano_lupo__event8_open_door, Bro_piano_lupo__CheckPoint_5, Bro_piano_lupo__event5_ruins_end, Bro_piano_lupo__CheckPoint_1, Bro_piano_lupo__CheckPoint_3, Bro_piano_lupo__event8_flying_guys, Bro_piano_lupo__event3_gate_closer1, Bro__spawner_gmi__Axis_Death, Bro_piano_lupo__event2_friendly_warper, Bro_piano_lupo__event5_entry_spawn, Bro_piano_lupo__event6_shooting_drone_kill_off, Bro_piano_lupo__event5_tank_event, Bro_piano_lupo__event5_ruins_spawn1, Bro_piano_lupo__event4_wall_up, BroScr_DeleteEnt, BroScr_GetGameSkill
void LevelScript_pianlupo_CallFunctionByHash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0065B260 mov eax, [esp+0x04]
    if (c.eax <= 0x6E3830C1u) {  // 0065B269 jnbe 0x0065B6C7
        if (c.eax != 0x6E3830C1u) {  // 0065B26F jz 0x0065B6A6
            if (c.eax <= 0x29BBA3A5u) {  // 0065B27A jnbe 0x0065B495
                if (c.eax != 0x29BBA3A5u) {  // 0065B280 jz 0x0065B488
                    if (c.eax <= 0x1879865Fu) {  // 0065B28B jnbe 0x0065B3A4
                        if (c.eax != 0x1879865Fu) {  // 0065B291 jz 0x0065B397
                            if (c.eax <= 0xBBBD638u) {  // 0065B29C jnbe 0x0065B329
                                if (c.eax != 0xBBBD638u) {  // 0065B2A2 jz 0x0065B31C
                                    if (c.eax <= 0x478E212u) {  // 0065B2A9 jnbe 0x0065B2F0
                                        if (c.eax != 0x478E212u) {  // 0065B2AB jz 0x0065B2E3
                                            if (c.eax != 0x24380Au) {  // 0065B2B2 jz 0x0065B2D1
                                                if (c.eax != 0x3305D88u) goto loc_0065BADA;  // 0065B2B9 jnz 0x0065BADA
                                                c.eax = c.esp + 0xCu;  // 0065B2BF lea eax, [esp+0x0C]
                                                Push(c, c.eax);  // 0065B2C3 push eax
                                                Push(c, c.ecx);  // 0065B2C4 push ecx
                                                c.eax = c.esp;  // 0065B2C5 mov eax, esp
                                                Push(c, 0x1288E0u);  // 0065B2C7 push 0x1288E0
                                                goto loc_0065BA07;  // 0065B2CC jmp 0x0065BA07
                                            }
                                            c.edx = c.esp + 0xCu;  // 0065B2D1 lea edx, [esp+0x0C]
                                            Push(c, c.edx);  // 0065B2D5 push edx
                                            Push(c, c.ecx);  // 0065B2D6 push ecx
                                            c.eax = c.esp;  // 0065B2D7 mov eax, esp
                                            Push(c, 0x19B6B0u);  // 0065B2D9 push 0x19B6B0
                                            goto loc_0065BA07;  // 0065B2DE jmp 0x0065BA07
                                        }
                                        Push(c, c.ecx);  // 0065B2E3 push ecx
                                        c.eax = c.esp;  // 0065B2E4 mov eax, esp
                                        Push(c, 0x65A9E0u);  // 0065B2E6 push 0x65A9E0
                                        goto loc_0065BB10;  // 0065B2EB jmp 0x0065BB10
                                    }
                                    if (c.eax != 0x515C11Cu) goto loc_0065BADA;  // 0065B2F5 jnz 0x0065BADA
                                    Push(c, c.ecx);  // 0065B2FB push ecx
                                    c.ecx = R32(c.esp + 0xCu);  // 0065B2FC mov ecx, [esp+0x0C]
                                    c.eax = c.esp;  // 0065B300 mov eax, esp
                                    Push(c, 0x14F560u);  // 0065B302 push 0x14F560
                                    Push(c, 0x0u);  // 0065B307 push 0x00
                                    Push(c, 0x0u);  // 0065B309 push 0x00
                                    Push(c, 0x0u);  // 0065B30B push 0x00
                                    Push(c, 0x0u);  // 0065B30D push 0x00
                                    W32(c.eax, c.ecx);  // 0065B30F mov [eax], ecx
                                    CallAt(c, 0x0011A910, 0x0065B316);  // 0065B311 call 0x0011A910
                                    c.esp = c.esp + 0x18u;  // 0065B316 add esp, 0x18
                                    SetLow8(c.eax, 0x1u);  // 0065B319 mov al, 0x01
                                    return Ret(c);  // 0065B31B ret
                                }
                                Push(c, c.ecx);  // 0065B31C push ecx
                                c.eax = c.esp;  // 0065B31D mov eax, esp
                                Push(c, 0x6190C0u);  // 0065B31F push 0x6190C0
                                goto loc_0065BB10;  // 0065B324 jmp 0x0065BB10
                            }
                            if (c.eax != 0xBC95135u) {  // 0065B32E jz 0x0065B370
                                if (c.eax != 0x10F40F43u) {  // 0065B335 jz 0x0065B363
                                    if (c.eax != 0x1879865Cu) goto loc_0065BADA;  // 0065B33C jnz 0x0065BADA
                                    Push(c, c.ecx);  // 0065B342 push ecx
                                    c.ecx = R32(c.esp + 0xCu);  // 0065B343 mov ecx, [esp+0x0C]
                                    c.eax = c.esp;  // 0065B347 mov eax, esp
                                    Push(c, 0x628200u);  // 0065B349 push 0x628200
                                    Push(c, 0x0u);  // 0065B34E push 0x00
                                    Push(c, 0x0u);  // 0065B350 push 0x00
                                    Push(c, 0x0u);  // 0065B352 push 0x00
                                    Push(c, 0x0u);  // 0065B354 push 0x00
                                    W32(c.eax, c.ecx);  // 0065B356 mov [eax], ecx
                                    CallAt(c, 0x0011A910, 0x0065B35D);  // 0065B358 call 0x0011A910
                                    c.esp = c.esp + 0x18u;  // 0065B35D add esp, 0x18
                                    SetLow8(c.eax, 0x1u);  // 0065B360 mov al, 0x01
                                    return Ret(c);  // 0065B362 ret
                                }
                                Push(c, c.ecx);  // 0065B363 push ecx
                                c.eax = c.esp;  // 0065B364 mov eax, esp
                                Push(c, 0x63CCE0u);  // 0065B366 push 0x63CCE0
                                goto loc_0065BB10;  // 0065B36B jmp 0x0065BB10
                            }
                            c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 0065B370 cvttss2si eax, [esp+0x14]
                            c.ecx = c.esp + 0xCu;  // 0065B376 lea ecx, [esp+0x0C]
                            Push(c, c.ecx);  // 0065B37A push ecx
                            c.edx = c.esp + 0x8u;  // 0065B37B lea edx, [esp+0x08]
                            Push(c, c.edx);  // 0065B37F push edx
                            Push(c, c.ecx);  // 0065B380 push ecx
                            c.ecx = R32(c.esp + 0x14u);  // 0065B381 mov ecx, [esp+0x14]
                            W32(c.esp + 0x10u, c.eax);  // 0065B385 mov [esp+0x10], eax
                            c.eax = c.esp;  // 0065B389 mov eax, esp
                            W32(c.eax, c.ecx);  // 0065B38B mov [eax], ecx
                            Push(c, 0x19B540u);  // 0065B38D push 0x19B540
                            goto loc_0065B875;  // 0065B392 jmp 0x0065B875
                        }
                        Push(c, c.ecx);  // 0065B397 push ecx
                        c.eax = c.esp;  // 0065B398 mov eax, esp
                        Push(c, 0x629980u);  // 0065B39A push 0x629980
                        goto loc_0065BB10;  // 0065B39F jmp 0x0065BB10
                    }
                    if (c.eax <= 0x22C4821Cu) {  // 0065B3A9 jnbe 0x0065B422
                        if (c.eax != 0x22C4821Cu) {  // 0065B3AB jz 0x0065B415
                            if (c.eax != 0x192BC383u) {  // 0065B3B2 jz 0x0065B3F4
                                if (c.eax != 0x1AF872D8u) {  // 0065B3B9 jz 0x0065B3E7
                                    if (c.eax != 0x211B4541u) goto loc_0065BADA;  // 0065B3C0 jnz 0x0065BADA
                                    Push(c, c.ecx);  // 0065B3C6 push ecx
                                    c.ecx = R32(c.esp + 0xCu);  // 0065B3C7 mov ecx, [esp+0x0C]
                                    c.eax = c.esp;  // 0065B3CB mov eax, esp
                                    Push(c, 0x648500u);  // 0065B3CD push 0x648500
                                    Push(c, 0x0u);  // 0065B3D2 push 0x00
                                    Push(c, 0x0u);  // 0065B3D4 push 0x00
                                    Push(c, 0x0u);  // 0065B3D6 push 0x00
                                    Push(c, 0x0u);  // 0065B3D8 push 0x00
                                    W32(c.eax, c.ecx);  // 0065B3DA mov [eax], ecx
                                    CallAt(c, 0x0011A910, 0x0065B3E1);  // 0065B3DC call 0x0011A910
                                    c.esp = c.esp + 0x18u;  // 0065B3E1 add esp, 0x18
                                    SetLow8(c.eax, 0x1u);  // 0065B3E4 mov al, 0x01
                                    return Ret(c);  // 0065B3E6 ret
                                }
                                Push(c, c.ecx);  // 0065B3E7 push ecx
                                c.eax = c.esp;  // 0065B3E8 mov eax, esp
                                Push(c, 0x620EA0u);  // 0065B3EA push 0x620EA0
                                goto loc_0065BB10;  // 0065B3EF jmp 0x0065BB10
                            }
                            Push(c, c.ecx);  // 0065B3F4 push ecx
                            c.ecx = R32(c.esp + 0xCu);  // 0065B3F5 mov ecx, [esp+0x0C]
                            c.eax = c.esp;  // 0065B3F9 mov eax, esp
                            Push(c, 0x61EBC0u);  // 0065B3FB push 0x61EBC0
                            Push(c, 0x0u);  // 0065B400 push 0x00
                            Push(c, 0x0u);  // 0065B402 push 0x00
                            Push(c, 0x0u);  // 0065B404 push 0x00
                            Push(c, 0x0u);  // 0065B406 push 0x00
                            W32(c.eax, c.ecx);  // 0065B408 mov [eax], ecx
                            CallAt(c, 0x0011A910, 0x0065B40F);  // 0065B40A call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 0065B40F add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 0065B412 mov al, 0x01
                            return Ret(c);  // 0065B414 ret
                        }
                        Push(c, c.ecx);  // 0065B415 push ecx
                        c.eax = c.esp;  // 0065B416 mov eax, esp
                        Push(c, 0x61F600u);  // 0065B418 push 0x61F600
                        goto loc_0065BB10;  // 0065B41D jmp 0x0065BB10
                    }
                    ua = c.eax; ub = 0x23B04AD4u;
                    c.eax = c.eax - 0x23B04AD4u;  // 0065B422 sub eax, 0x23B04AD4
                    if (ua != ub) {  // 0065B427 jz 0x0065B467
                        ua = c.eax; ub = 0x3u;
                        c.eax = c.eax - 0x3u;  // 0065B429 sub eax, 0x03
                        if (ua != ub) {  // 0065B42C jz 0x0065B45A
                            ua = c.eax; ub = 0x60B58C9u;
                            c.eax = c.eax - 0x60B58C9u;  // 0065B42E sub eax, 0x60B58C9
                            if (ua != ub) goto loc_0065BADA;  // 0065B433 jnz 0x0065BADA
                            Push(c, c.ecx);  // 0065B439 push ecx
                            c.ecx = R32(c.esp + 0xCu);  // 0065B43A mov ecx, [esp+0x0C]
                            c.eax = c.esp;  // 0065B43E mov eax, esp
                            Push(c, 0x6253C0u);  // 0065B440 push 0x6253C0
                            Push(c, 0x0u);  // 0065B445 push 0x00
                            Push(c, 0x0u);  // 0065B447 push 0x00
                            Push(c, 0x0u);  // 0065B449 push 0x00
                            Push(c, 0x0u);  // 0065B44B push 0x00
                            W32(c.eax, c.ecx);  // 0065B44D mov [eax], ecx
                            CallAt(c, 0x0011A910, 0x0065B454);  // 0065B44F call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 0065B454 add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 0065B457 mov al, 0x01
                            return Ret(c);  // 0065B459 ret
                        }
                        Push(c, c.ecx);  // 0065B45A push ecx
                        c.eax = c.esp;  // 0065B45B mov eax, esp
                        Push(c, 0x62FF50u);  // 0065B45D push 0x62FF50
                        goto loc_0065BB10;  // 0065B462 jmp 0x0065BB10
                    }
                    Push(c, c.ecx);  // 0065B467 push ecx
                    c.ecx = R32(c.esp + 0xCu);  // 0065B468 mov ecx, [esp+0x0C]
                    c.eax = c.esp;  // 0065B46C mov eax, esp
                    Push(c, 0x62FCB0u);  // 0065B46E push 0x62FCB0
                    Push(c, 0x0u);  // 0065B473 push 0x00
                    Push(c, 0x0u);  // 0065B475 push 0x00
                    Push(c, 0x0u);  // 0065B477 push 0x00
                    Push(c, 0x0u);  // 0065B479 push 0x00
                    W32(c.eax, c.ecx);  // 0065B47B mov [eax], ecx
                    CallAt(c, 0x0011A910, 0x0065B482);  // 0065B47D call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 0065B482 add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 0065B485 mov al, 0x01
                    return Ret(c);  // 0065B487 ret
                }
                Push(c, c.ecx);  // 0065B488 push ecx
                c.eax = c.esp;  // 0065B489 mov eax, esp
                Push(c, 0x625550u);  // 0065B48B push 0x625550
                goto loc_0065BB10;  // 0065B490 jmp 0x0065BB10
            }
            if (c.eax <= 0x3EF5C1D1u) {  // 0065B49A jnbe 0x0065B5D4
                if (c.eax != 0x3EF5C1D1u) {  // 0065B4A0 jz 0x0065B5B3
                    if (c.eax <= 0x37332270u) {  // 0065B4AB jnbe 0x0065B56E
                        if (c.eax != 0x37332270u) {  // 0065B4B1 jz 0x0065B54D
                            if (c.eax <= 0x3628E4EBu) {  // 0065B4BC jnbe 0x0065B535
                                if (c.eax != 0x3628E4EBu) {  // 0065B4BE jz 0x0065B500
                                    if (c.eax != 0x29BBA3EAu) {  // 0065B4C5 jz 0x0065B4F3
                                        if (c.eax != 0x2FBF7A5Du) goto loc_0065BADA;  // 0065B4CC jnz 0x0065BADA
                                        Push(c, c.ecx);  // 0065B4D2 push ecx
                                        c.ecx = R32(c.esp + 0xCu);  // 0065B4D3 mov ecx, [esp+0x0C]
                                        c.eax = c.esp;  // 0065B4D7 mov eax, esp
                                        Push(c, 0x630230u);  // 0065B4D9 push 0x630230
                                        Push(c, 0x0u);  // 0065B4DE push 0x00
                                        Push(c, 0x0u);  // 0065B4E0 push 0x00
                                        Push(c, 0x0u);  // 0065B4E2 push 0x00
                                        Push(c, 0x0u);  // 0065B4E4 push 0x00
                                        W32(c.eax, c.ecx);  // 0065B4E6 mov [eax], ecx
                                        CallAt(c, 0x0011A910, 0x0065B4ED);  // 0065B4E8 call 0x0011A910
                                        c.esp = c.esp + 0x18u;  // 0065B4ED add esp, 0x18
                                        SetLow8(c.eax, 0x1u);  // 0065B4F0 mov al, 0x01
                                        return Ret(c);  // 0065B4F2 ret
                                    }
                                    Push(c, c.ecx);  // 0065B4F3 push ecx
                                    c.eax = c.esp;  // 0065B4F4 mov eax, esp
                                    Push(c, 0x618F70u);  // 0065B4F6 push 0x618F70
                                    goto loc_0065BB10;  // 0065B4FB jmp 0x0065BB10
                                }
                                c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 0065B500 cvttss2si eax, [esp+0x14]
                                c.ecx = c.esp + 0x4u;  // 0065B506 lea ecx, [esp+0x04]
                                Push(c, c.ecx);  // 0065B50A push ecx
                                c.edx = c.esp + 0x10u;  // 0065B50B lea edx, [esp+0x10]
                                Push(c, c.edx);  // 0065B50F push edx
                                Push(c, c.ecx);  // 0065B510 push ecx
                                c.ecx = R32(c.esp + 0x14u);  // 0065B511 mov ecx, [esp+0x14]
                                W32(c.esp + 0x10u, c.eax);  // 0065B515 mov [esp+0x10], eax
                                c.eax = c.esp;  // 0065B519 mov eax, esp
                                Push(c, 0x123C00u);  // 0065B51B push 0x123C00
                                Push(c, 0x0u);  // 0065B520 push 0x00
                                Push(c, 0x0u);  // 0065B522 push 0x00
                                Push(c, 0x0u);  // 0065B524 push 0x00
                                Push(c, 0x0u);  // 0065B526 push 0x00
                                W32(c.eax, c.ecx);  // 0065B528 mov [eax], ecx
                                CallAt(c, 0x0045AD90, 0x0065B52F);  // 0065B52A call 0x0045AD90
                                c.esp = c.esp + 0x20u;  // 0065B52F add esp, 0x20
                                SetLow8(c.eax, 0x1u);  // 0065B532 mov al, 0x01
                                return Ret(c);  // 0065B534 ret
                            }
                            if (c.eax != 0x36747F09u) goto loc_0065BADA;  // 0065B53A jnz 0x0065BADA
                            Push(c, c.ecx);  // 0065B540 push ecx
                            c.eax = c.esp;  // 0065B541 mov eax, esp
                            Push(c, 0x61FB50u);  // 0065B543 push 0x61FB50
                            goto loc_0065BB10;  // 0065B548 jmp 0x0065BB10
                        }
                        Push(c, c.ecx);  // 0065B54D push ecx
                        c.ecx = R32(c.esp + 0xCu);  // 0065B54E mov ecx, [esp+0x0C]
                        c.eax = c.esp;  // 0065B552 mov eax, esp
                        Push(c, 0x128FF0u);  // 0065B554 push 0x128FF0
                        Push(c, 0x0u);  // 0065B559 push 0x00
                        Push(c, 0x0u);  // 0065B55B push 0x00
                        Push(c, 0x0u);  // 0065B55D push 0x00
                        Push(c, 0x0u);  // 0065B55F push 0x00
                        W32(c.eax, c.ecx);  // 0065B561 mov [eax], ecx
                        CallAt(c, 0x0011A910, 0x0065B568);  // 0065B563 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 0065B568 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 0065B56B mov al, 0x01
                        return Ret(c);  // 0065B56D ret
                    }
                    if (c.eax != 0x38F56E58u) {  // 0065B573 jz 0x0065B5A6
                        if (c.eax != 0x3A523A33u) {  // 0065B57A jz 0x0065B594
                            if (c.eax != 0x3C709E3Fu) goto loc_0065BADA;  // 0065B581 jnz 0x0065BADA
                            Push(c, c.ecx);  // 0065B587 push ecx
                            c.eax = c.esp;  // 0065B588 mov eax, esp
                            Push(c, 0x619710u);  // 0065B58A push 0x619710
                            goto loc_0065BB10;  // 0065B58F jmp 0x0065BB10
                        }
                        c.eax = c.esp + 0xCu;  // 0065B594 lea eax, [esp+0x0C]
                        Push(c, c.eax);  // 0065B598 push eax
                        Push(c, c.ecx);  // 0065B599 push ecx
                        c.eax = c.esp;  // 0065B59A mov eax, esp
                        Push(c, 0x19B440u);  // 0065B59C push 0x19B440
                        goto loc_0065BA07;  // 0065B5A1 jmp 0x0065BA07
                    }
                    Push(c, c.ecx);  // 0065B5A6 push ecx
                    c.eax = c.esp;  // 0065B5A7 mov eax, esp
                    Push(c, 0x658270u);  // 0065B5A9 push 0x658270
                    goto loc_0065BB10;  // 0065B5AE jmp 0x0065BB10
                }
                Push(c, c.ecx);  // 0065B5B3 push ecx
                c.ecx = R32(c.esp + 0xCu);  // 0065B5B4 mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 0065B5B8 mov eax, esp
                Push(c, 0x6423B0u);  // 0065B5BA push 0x6423B0
                Push(c, 0x0u);  // 0065B5BF push 0x00
                Push(c, 0x0u);  // 0065B5C1 push 0x00
                Push(c, 0x0u);  // 0065B5C3 push 0x00
                Push(c, 0x0u);  // 0065B5C5 push 0x00
                W32(c.eax, c.ecx);  // 0065B5C7 mov [eax], ecx
                CallAt(c, 0x0011A910, 0x0065B5CE);  // 0065B5C9 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0065B5CE add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0065B5D1 mov al, 0x01
                return Ret(c);  // 0065B5D3 ret
            }
            if (c.eax <= 0x584D7B67u) {  // 0065B5D9 jnbe 0x0065B652
                if (c.eax != 0x584D7B67u) {  // 0065B5DB jz 0x0065B631
                    if (c.eax != 0x4D100B0Fu) {  // 0065B5E2 jz 0x0065B624
                        if (c.eax != 0x4DDA58C5u) {  // 0065B5E9 jz 0x0065B603
                            if (c.eax != 0x526D4537u) goto loc_0065BADA;  // 0065B5F0 jnz 0x0065BADA
                            Push(c, c.ecx);  // 0065B5F6 push ecx
                            c.eax = c.esp;  // 0065B5F7 mov eax, esp
                            Push(c, 0x18C190u);  // 0065B5F9 push 0x18C190
                            goto loc_0065BB10;  // 0065B5FE jmp 0x0065BB10
                        }
                        Push(c, c.ecx);  // 0065B603 push ecx
                        c.ecx = R32(c.esp + 0xCu);  // 0065B604 mov ecx, [esp+0x0C]
                        c.eax = c.esp;  // 0065B608 mov eax, esp
                        Push(c, 0x648A00u);  // 0065B60A push 0x648A00
                        Push(c, 0x0u);  // 0065B60F push 0x00
                        Push(c, 0x0u);  // 0065B611 push 0x00
                        Push(c, 0x0u);  // 0065B613 push 0x00
                        Push(c, 0x0u);  // 0065B615 push 0x00
                        W32(c.eax, c.ecx);  // 0065B617 mov [eax], ecx
                        CallAt(c, 0x0011A910, 0x0065B61E);  // 0065B619 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 0065B61E add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 0065B621 mov al, 0x01
                        return Ret(c);  // 0065B623 ret
                    }
                    Push(c, c.ecx);  // 0065B624 push ecx
                    c.eax = c.esp;  // 0065B625 mov eax, esp
                    Push(c, 0x130B50u);  // 0065B627 push 0x130B50
                    goto loc_0065BB10;  // 0065B62C jmp 0x0065BB10
                }
                Push(c, c.ecx);  // 0065B631 push ecx
                c.ecx = R32(c.esp + 0xCu);  // 0065B632 mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 0065B636 mov eax, esp
                Push(c, 0x63E4C0u);  // 0065B638 push 0x63E4C0
                Push(c, 0x0u);  // 0065B63D push 0x00
                Push(c, 0x0u);  // 0065B63F push 0x00
                Push(c, 0x0u);  // 0065B641 push 0x00
                Push(c, 0x0u);  // 0065B643 push 0x00
                W32(c.eax, c.ecx);  // 0065B645 mov [eax], ecx
                CallAt(c, 0x0011A910, 0x0065B64C);  // 0065B647 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0065B64C add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0065B64F mov al, 0x01
                return Ret(c);  // 0065B651 ret
            }
            if (c.eax != 0x5CC09EA6u) {  // 0065B657 jz 0x0065B699
                if (c.eax != 0x65DF9E3Cu) {  // 0065B65E jz 0x0065B678
                    if (c.eax != 0x65EF9E3Cu) goto loc_0065BADA;  // 0065B665 jnz 0x0065BADA
                    Push(c, c.ecx);  // 0065B66B push ecx
                    c.eax = c.esp;  // 0065B66C mov eax, esp
                    Push(c, 0x629830u);  // 0065B66E push 0x629830
                    goto loc_0065BB10;  // 0065B673 jmp 0x0065BB10
                }
                Push(c, c.ecx);  // 0065B678 push ecx
                c.ecx = R32(c.esp + 0xCu);  // 0065B679 mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 0065B67D mov eax, esp
                Push(c, 0x64B1F0u);  // 0065B67F push 0x64B1F0
                Push(c, 0x0u);  // 0065B684 push 0x00
                Push(c, 0x0u);  // 0065B686 push 0x00
                Push(c, 0x0u);  // 0065B688 push 0x00
                Push(c, 0x0u);  // 0065B68A push 0x00
                W32(c.eax, c.ecx);  // 0065B68C mov [eax], ecx
                CallAt(c, 0x0011A910, 0x0065B693);  // 0065B68E call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0065B693 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0065B696 mov al, 0x01
                return Ret(c);  // 0065B698 ret
            }
            Push(c, c.ecx);  // 0065B699 push ecx
            c.eax = c.esp;  // 0065B69A mov eax, esp
            Push(c, 0x6080D0u);  // 0065B69C push 0x6080D0
            goto loc_0065BB10;  // 0065B6A1 jmp 0x0065BB10
        }
        Push(c, c.ecx);  // 0065B6A6 push ecx
        c.ecx = R32(c.esp + 0xCu);  // 0065B6A7 mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 0065B6AB mov eax, esp
        Push(c, 0x154990u);  // 0065B6AD push 0x154990
        Push(c, 0x0u);  // 0065B6B2 push 0x00
        Push(c, 0x0u);  // 0065B6B4 push 0x00
        Push(c, 0x0u);  // 0065B6B6 push 0x00
        Push(c, 0x0u);  // 0065B6B8 push 0x00
        W32(c.eax, c.ecx);  // 0065B6BA mov [eax], ecx
        CallAt(c, 0x0011A910, 0x0065B6C1);  // 0065B6BC call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0065B6C1 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 0065B6C4 mov al, 0x01
        return Ret(c);  // 0065B6C6 ret
    }
    if (c.eax > 0xB53E2E86u) goto loc_0065B90F;  // 0065B6CC jnbe 0x0065B90F
    if (c.eax == 0xB53E2E86u) goto loc_0065B8EE;  // 0065B6D2 jz 0x0065B8EE
    if (c.eax <= 0x9537FF97u) {  // 0065B6DD jnbe 0x0065B7FF
        if (c.eax != 0x9537FF97u) {  // 0065B6E3 jz 0x0065B7DE
            if (c.eax <= 0x7D77A9C3u) {  // 0065B6EE jnbe 0x0065B78A
                if (c.eax != 0x7D77A9C3u) {  // 0065B6F4 jz 0x0065B769
                    if (c.eax <= 0x7A17B159u) {  // 0065B6FB jnbe 0x0065B751
                        if (c.eax != 0x7A17B159u) {  // 0065B6FD jz 0x0065B730
                            if (c.eax != 0x75B21E35u) {  // 0065B704 jz 0x0065B723
                                if (c.eax != 0x7803136Cu) goto loc_0065BADA;  // 0065B70B jnz 0x0065BADA
                                c.edx = c.esp + 0xCu;  // 0065B711 lea edx, [esp+0x0C]
                                Push(c, c.edx);  // 0065B715 push edx
                                Push(c, c.ecx);  // 0065B716 push ecx
                                c.eax = c.esp;  // 0065B717 mov eax, esp
                                Push(c, 0x19B760u);  // 0065B719 push 0x19B760
                                goto loc_0065BA07;  // 0065B71E jmp 0x0065BA07
                            }
                            Push(c, c.ecx);  // 0065B723 push ecx
                            c.eax = c.esp;  // 0065B724 mov eax, esp
                            Push(c, 0x137D60u);  // 0065B726 push 0x137D60
                            goto loc_0065BB10;  // 0065B72B jmp 0x0065BB10
                        }
                        Push(c, c.ecx);  // 0065B730 push ecx
                        c.ecx = R32(c.esp + 0xCu);  // 0065B731 mov ecx, [esp+0x0C]
                        c.eax = c.esp;  // 0065B735 mov eax, esp
                        Push(c, 0x614700u);  // 0065B737 push 0x614700
                        Push(c, 0x0u);  // 0065B73C push 0x00
                        Push(c, 0x0u);  // 0065B73E push 0x00
                        Push(c, 0x0u);  // 0065B740 push 0x00
                        Push(c, 0x0u);  // 0065B742 push 0x00
                        W32(c.eax, c.ecx);  // 0065B744 mov [eax], ecx
                        CallAt(c, 0x0011A910, 0x0065B74B);  // 0065B746 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 0065B74B add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 0065B74E mov al, 0x01
                        return Ret(c);  // 0065B750 ret
                    }
                    if (c.eax != 0x7BDB8BFDu) goto loc_0065BADA;  // 0065B756 jnz 0x0065BADA
                    Push(c, c.ecx);  // 0065B75C push ecx
                    c.eax = c.esp;  // 0065B75D mov eax, esp
                    Push(c, 0x138BA0u);  // 0065B75F push 0x138BA0
                    goto loc_0065BB10;  // 0065B764 jmp 0x0065BB10
                }
                Push(c, c.ecx);  // 0065B769 push ecx
                c.ecx = R32(c.esp + 0xCu);  // 0065B76A mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 0065B76E mov eax, esp
                Push(c, 0x63C500u);  // 0065B770 push 0x63C500
                Push(c, 0x0u);  // 0065B775 push 0x00
                Push(c, 0x0u);  // 0065B777 push 0x00
                Push(c, 0x0u);  // 0065B779 push 0x00
                Push(c, 0x0u);  // 0065B77B push 0x00
                W32(c.eax, c.ecx);  // 0065B77D mov [eax], ecx
                CallAt(c, 0x0011A910, 0x0065B784);  // 0065B77F call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0065B784 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0065B787 mov al, 0x01
                return Ret(c);  // 0065B789 ret
            }
            if (c.eax != 0x7ECCF3C2u) {  // 0065B78F jz 0x0065B7D1
                if (c.eax != 0x82A4A831u) {  // 0065B796 jz 0x0065B7B0
                    if (c.eax != 0x84CF5D64u) goto loc_0065BADA;  // 0065B79D jnz 0x0065BADA
                    Push(c, c.ecx);  // 0065B7A3 push ecx
                    c.eax = c.esp;  // 0065B7A4 mov eax, esp
                    Push(c, 0x6145B0u);  // 0065B7A6 push 0x6145B0
                    goto loc_0065BB10;  // 0065B7AB jmp 0x0065BB10
                }
                Push(c, c.ecx);  // 0065B7B0 push ecx
                c.ecx = R32(c.esp + 0xCu);  // 0065B7B1 mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 0065B7B5 mov eax, esp
                Push(c, 0x1BE170u);  // 0065B7B7 push 0x1BE170
                Push(c, 0x0u);  // 0065B7BC push 0x00
                Push(c, 0x0u);  // 0065B7BE push 0x00
                Push(c, 0x0u);  // 0065B7C0 push 0x00
                Push(c, 0x0u);  // 0065B7C2 push 0x00
                W32(c.eax, c.ecx);  // 0065B7C4 mov [eax], ecx
                CallAt(c, 0x0011A910, 0x0065B7CB);  // 0065B7C6 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0065B7CB add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0065B7CE mov al, 0x01
                return Ret(c);  // 0065B7D0 ret
            }
            Push(c, c.ecx);  // 0065B7D1 push ecx
            c.eax = c.esp;  // 0065B7D2 mov eax, esp
            Push(c, 0x636DF0u);  // 0065B7D4 push 0x636DF0
            goto loc_0065BB10;  // 0065B7D9 jmp 0x0065BB10
        }
        Push(c, c.ecx);  // 0065B7DE push ecx
        c.ecx = R32(c.esp + 0xCu);  // 0065B7DF mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 0065B7E3 mov eax, esp
        Push(c, 0x120E40u);  // 0065B7E5 push 0x120E40
        Push(c, 0x0u);  // 0065B7EA push 0x00
        Push(c, 0x0u);  // 0065B7EC push 0x00
        Push(c, 0x0u);  // 0065B7EE push 0x00
        Push(c, 0x0u);  // 0065B7F0 push 0x00
        W32(c.eax, c.ecx);  // 0065B7F2 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x0065B7F9);  // 0065B7F4 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0065B7F9 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 0065B7FC mov al, 0x01
        return Ret(c);  // 0065B7FE ret
    }
    if (c.eax > 0xA3070DE8u) goto loc_0065B8A9;  // 0065B804 jnbe 0x0065B8A9
    if (c.eax == 0xA3070DE8u) goto loc_0065B888;  // 0065B80A jz 0x0065B888
    if (c.eax != 0x9AF90F54u) {  // 0065B811 jz 0x0065B853
        if (c.eax != 0x9B196177u) {  // 0065B818 jz 0x0065B832
            if (c.eax != 0x9EECE3FEu) goto loc_0065BADA;  // 0065B81F jnz 0x0065BADA
            Push(c, c.ecx);  // 0065B825 push ecx
            c.eax = c.esp;  // 0065B826 mov eax, esp
            Push(c, 0x14F000u);  // 0065B828 push 0x14F000
            goto loc_0065BB10;  // 0065B82D jmp 0x0065BB10
        }
        Push(c, c.ecx);  // 0065B832 push ecx
        c.ecx = R32(c.esp + 0xCu);  // 0065B833 mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 0065B837 mov eax, esp
        Push(c, 0x65A370u);  // 0065B839 push 0x65A370
        Push(c, 0x0u);  // 0065B83E push 0x00
        Push(c, 0x0u);  // 0065B840 push 0x00
        Push(c, 0x0u);  // 0065B842 push 0x00
        Push(c, 0x0u);  // 0065B844 push 0x00
        W32(c.eax, c.ecx);  // 0065B846 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x0065B84D);  // 0065B848 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0065B84D add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 0065B850 mov al, 0x01
        return Ret(c);  // 0065B852 ret
    }
    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 0065B853 cvttss2si edx, [esp+0x14]
    c.eax = c.esp + 0xCu;  // 0065B859 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0065B85D push eax
    c.ecx = c.esp + 0x8u;  // 0065B85E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0065B862 push ecx
    Push(c, c.ecx);  // 0065B863 push ecx
    W32(c.esp + 0x10u, c.edx);  // 0065B864 mov [esp+0x10], edx
    c.edx = R32(c.esp + 0x14u);  // 0065B868 mov edx, [esp+0x14]
    c.eax = c.esp;  // 0065B86C mov eax, esp
    W32(c.eax, c.edx);  // 0065B86E mov [eax], edx
    Push(c, 0x19B390u);  // 0065B870 push 0x19B390
loc_0065B875:
    Push(c, 0x0u);  // 0065B875 push 0x00
    Push(c, 0x0u);  // 0065B877 push 0x00
    Push(c, 0x0u);  // 0065B879 push 0x00
    Push(c, 0x0u);  // 0065B87B push 0x00
    CallAt(c, 0x0045BBB0, 0x0065B882);  // 0065B87D call 0x0045BBB0
    c.esp = c.esp + 0x20u;  // 0065B882 add esp, 0x20
    SetLow8(c.eax, 0x1u);  // 0065B885 mov al, 0x01
    return Ret(c);  // 0065B887 ret
loc_0065B888:
    Push(c, c.ecx);  // 0065B888 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0065B889 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0065B88D mov eax, esp
    Push(c, 0x6106D0u);  // 0065B88F push 0x6106D0
    Push(c, 0x0u);  // 0065B894 push 0x00
    Push(c, 0x0u);  // 0065B896 push 0x00
    Push(c, 0x0u);  // 0065B898 push 0x00
    Push(c, 0x0u);  // 0065B89A push 0x00
    W32(c.eax, c.ecx);  // 0065B89C mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0065B8A3);  // 0065B89E call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0065B8A3 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0065B8A6 mov al, 0x01
    return Ret(c);  // 0065B8A8 ret
loc_0065B8A9:
    if (c.eax != 0xA7B573CFu) {  // 0065B8AE jz 0x0065B8E1
        if (c.eax != 0xADBE0D94u) {  // 0065B8B5 jz 0x0065B8CF
            if (c.eax != 0xAE2A7FEDu) goto loc_0065BADA;  // 0065B8BC jnz 0x0065BADA
            Push(c, c.ecx);  // 0065B8C2 push ecx
            c.eax = c.esp;  // 0065B8C3 mov eax, esp
            Push(c, 0x659820u);  // 0065B8C5 push 0x659820
            goto loc_0065BB10;  // 0065B8CA jmp 0x0065BB10
        }
        c.eax = c.esp + 0xCu;  // 0065B8CF lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0065B8D3 push eax
        Push(c, c.ecx);  // 0065B8D4 push ecx
        c.eax = c.esp;  // 0065B8D5 mov eax, esp
        Push(c, 0x181CF0u);  // 0065B8D7 push 0x181CF0
        goto loc_0065BA07;  // 0065B8DC jmp 0x0065BA07
    }
    Push(c, c.ecx);  // 0065B8E1 push ecx
    c.eax = c.esp;  // 0065B8E2 mov eax, esp
    Push(c, 0x641320u);  // 0065B8E4 push 0x641320
    goto loc_0065BB10;  // 0065B8E9 jmp 0x0065BB10
loc_0065B8EE:
    Push(c, c.ecx);  // 0065B8EE push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0065B8EF mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0065B8F3 mov eax, esp
    Push(c, 0x621A30u);  // 0065B8F5 push 0x621A30
    Push(c, 0x0u);  // 0065B8FA push 0x00
    Push(c, 0x0u);  // 0065B8FC push 0x00
    Push(c, 0x0u);  // 0065B8FE push 0x00
    Push(c, 0x0u);  // 0065B900 push 0x00
    W32(c.eax, c.ecx);  // 0065B902 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0065B909);  // 0065B904 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0065B909 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0065B90C mov al, 0x01
    return Ret(c);  // 0065B90E ret
loc_0065B90F:
    if (c.eax > 0xDF5E09B3u) goto loc_0065BA4E;  // 0065B914 jnbe 0x0065BA4E
    if (c.eax == 0xDF5E09B3u) goto loc_0065BA2D;  // 0065B91A jz 0x0065BA2D
    if (c.eax <= 0xBD9995B3u) {  // 0065B925 jnbe 0x0065B9C0
        if (c.eax != 0xBD9995B3u) {  // 0065B92B jz 0x0065B9B3
            if (c.eax <= 0xBAE604F4u) {  // 0065B936 jnbe 0x0065B987
                if (c.eax != 0xBAE604F4u) {  // 0065B938 jz 0x0065B97A
                    if (c.eax != 0xB7D79B9Bu) {  // 0065B93F jz 0x0065B959
                        if (c.eax != 0xBAE604F0u) goto loc_0065BADA;  // 0065B946 jnz 0x0065BADA
                        Push(c, c.ecx);  // 0065B94C push ecx
                        c.eax = c.esp;  // 0065B94D mov eax, esp
                        Push(c, 0x607F50u);  // 0065B94F push 0x607F50
                        goto loc_0065BB10;  // 0065B954 jmp 0x0065BB10
                    }
                    Push(c, c.ecx);  // 0065B959 push ecx
                    c.ecx = R32(c.esp + 0xCu);  // 0065B95A mov ecx, [esp+0x0C]
                    c.eax = c.esp;  // 0065B95E mov eax, esp
                    Push(c, 0x620090u);  // 0065B960 push 0x620090
                    Push(c, 0x0u);  // 0065B965 push 0x00
                    Push(c, 0x0u);  // 0065B967 push 0x00
                    Push(c, 0x0u);  // 0065B969 push 0x00
                    Push(c, 0x0u);  // 0065B96B push 0x00
                    W32(c.eax, c.ecx);  // 0065B96D mov [eax], ecx
                    CallAt(c, 0x0011A910, 0x0065B974);  // 0065B96F call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 0065B974 add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 0065B977 mov al, 0x01
                    return Ret(c);  // 0065B979 ret
                }
                Push(c, c.ecx);  // 0065B97A push ecx
                c.eax = c.esp;  // 0065B97B mov eax, esp
                Push(c, 0x607E50u);  // 0065B97D push 0x607E50
                goto loc_0065BB10;  // 0065B982 jmp 0x0065BB10
            }
            if (c.eax != 0xBAE604F6u) goto loc_0065BADA;  // 0065B98C jnz 0x0065BADA
            Push(c, c.ecx);  // 0065B992 push ecx
            c.ecx = R32(c.esp + 0xCu);  // 0065B993 mov ecx, [esp+0x0C]
            c.eax = c.esp;  // 0065B997 mov eax, esp
            Push(c, 0x607ED0u);  // 0065B999 push 0x607ED0
            Push(c, 0x0u);  // 0065B99E push 0x00
            Push(c, 0x0u);  // 0065B9A0 push 0x00
            Push(c, 0x0u);  // 0065B9A2 push 0x00
            Push(c, 0x0u);  // 0065B9A4 push 0x00
            W32(c.eax, c.ecx);  // 0065B9A6 mov [eax], ecx
            CallAt(c, 0x0011A910, 0x0065B9AD);  // 0065B9A8 call 0x0011A910
            c.esp = c.esp + 0x18u;  // 0065B9AD add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 0065B9B0 mov al, 0x01
            return Ret(c);  // 0065B9B2 ret
        }
        Push(c, c.ecx);  // 0065B9B3 push ecx
        c.eax = c.esp;  // 0065B9B4 mov eax, esp
        Push(c, 0x614D50u);  // 0065B9B6 push 0x614D50
        goto loc_0065BB10;  // 0065B9BB jmp 0x0065BB10
    }
    if (c.eax == 0xC029468Cu) goto loc_0065BA20;  // 0065B9C5 jz 0x0065BA20
    if (c.eax != 0xC3A3968Au) {  // 0065B9CC jz 0x0065B9FA
        if (c.eax != 0xD5046BF9u) goto loc_0065BADA;  // 0065B9D3 jnz 0x0065BADA
        Push(c, c.ecx);  // 0065B9D9 push ecx
        c.ecx = R32(c.esp + 0xCu);  // 0065B9DA mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 0065B9DE mov eax, esp
        Push(c, 0x61CFA0u);  // 0065B9E0 push 0x61CFA0
        Push(c, 0x0u);  // 0065B9E5 push 0x00
        Push(c, 0x0u);  // 0065B9E7 push 0x00
        Push(c, 0x0u);  // 0065B9E9 push 0x00
        Push(c, 0x0u);  // 0065B9EB push 0x00
        W32(c.eax, c.ecx);  // 0065B9ED mov [eax], ecx
        CallAt(c, 0x0011A910, 0x0065B9F4);  // 0065B9EF call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0065B9F4 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 0065B9F7 mov al, 0x01
        return Ret(c);  // 0065B9F9 ret
    }
    c.edx = c.esp + 0xCu;  // 0065B9FA lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0065B9FE push edx
    Push(c, c.ecx);  // 0065B9FF push ecx
    c.eax = c.esp;  // 0065BA00 mov eax, esp
    Push(c, 0x18C0B0u);  // 0065BA02 push 0x18C0B0
loc_0065BA07:
    c.ecx = R32(c.esp + 0x14u);  // 0065BA07 mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 0065BA0B push 0x00
    Push(c, 0x0u);  // 0065BA0D push 0x00
    Push(c, 0x0u);  // 0065BA0F push 0x00
    Push(c, 0x0u);  // 0065BA11 push 0x00
    W32(c.eax, c.ecx);  // 0065BA13 mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x0065BA1A);  // 0065BA15 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 0065BA1A add esp, 0x1C
    SetLow8(c.eax, 0x1u);  // 0065BA1D mov al, 0x01
    return Ret(c);  // 0065BA1F ret
loc_0065BA20:
    Push(c, c.ecx);  // 0065BA20 push ecx
    c.eax = c.esp;  // 0065BA21 mov eax, esp
    Push(c, 0x6280B0u);  // 0065BA23 push 0x6280B0
    goto loc_0065BB10;  // 0065BA28 jmp 0x0065BB10
loc_0065BA2D:
    Push(c, c.ecx);  // 0065BA2D push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0065BA2E mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0065BA32 mov eax, esp
    Push(c, 0x62A4B0u);  // 0065BA34 push 0x62A4B0
    Push(c, 0x0u);  // 0065BA39 push 0x00
    Push(c, 0x0u);  // 0065BA3B push 0x00
    Push(c, 0x0u);  // 0065BA3D push 0x00
    Push(c, 0x0u);  // 0065BA3F push 0x00
    W32(c.eax, c.ecx);  // 0065BA41 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0065BA48);  // 0065BA43 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0065BA48 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0065BA4B mov al, 0x01
    return Ret(c);  // 0065BA4D ret
loc_0065BA4E:
    if (c.eax <= 0xE7BC41B1u) {  // 0065BA53 jnbe 0x0065BAC5
        if (c.eax != 0xE7BC41B1u) {  // 0065BA55 jz 0x0065BAA4
            if (c.eax != 0xE02E8A1Au) {  // 0065BA5C jz 0x0065BA9A
                if (c.eax != 0xE15A0A7Bu) {  // 0065BA63 jz 0x0065BA79
                    if (c.eax != 0xE4F71666u) goto loc_0065BADA;  // 0065BA6A jnz 0x0065BADA
                    Push(c, c.ecx);  // 0065BA6C push ecx
                    c.eax = c.esp;  // 0065BA6D mov eax, esp
                    Push(c, 0x6216C0u);  // 0065BA6F push 0x6216C0
                    goto loc_0065BB10;  // 0065BA74 jmp 0x0065BB10
                }
                Push(c, c.ecx);  // 0065BA79 push ecx
                c.ecx = R32(c.esp + 0xCu);  // 0065BA7A mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 0065BA7E mov eax, esp
                Push(c, 0x6410B0u);  // 0065BA80 push 0x6410B0
                Push(c, 0x0u);  // 0065BA85 push 0x00
                Push(c, 0x0u);  // 0065BA87 push 0x00
                Push(c, 0x0u);  // 0065BA89 push 0x00
                Push(c, 0x0u);  // 0065BA8B push 0x00
                W32(c.eax, c.ecx);  // 0065BA8D mov [eax], ecx
                CallAt(c, 0x0011A910, 0x0065BA94);  // 0065BA8F call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0065BA94 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0065BA97 mov al, 0x01
                return Ret(c);  // 0065BA99 ret
            }
            Push(c, c.ecx);  // 0065BA9A push ecx
            c.eax = c.esp;  // 0065BA9B mov eax, esp
            Push(c, 0x6363B0u);  // 0065BA9D push 0x6363B0
            goto loc_0065BB10;  // 0065BAA2 jmp 0x0065BB10
        }
        Push(c, c.ecx);  // 0065BAA4 push ecx
        c.ecx = R32(c.esp + 0xCu);  // 0065BAA5 mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 0065BAA9 mov eax, esp
        Push(c, 0x60D4F0u);  // 0065BAAB push 0x60D4F0
        Push(c, 0x0u);  // 0065BAB0 push 0x00
        Push(c, 0x0u);  // 0065BAB2 push 0x00
        Push(c, 0x0u);  // 0065BAB4 push 0x00
        Push(c, 0x0u);  // 0065BAB6 push 0x00
        W32(c.eax, c.ecx);  // 0065BAB8 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x0065BABF);  // 0065BABA call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0065BABF add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 0065BAC2 mov al, 0x01
        return Ret(c);  // 0065BAC4 ret
    }
    if (c.eax == 0xF8ABAF63u) goto loc_0065BB08;  // 0065BACA jz 0x0065BB08
    if (c.eax == 0xFEB3A855u) goto loc_0065BAE7;  // 0065BAD1 jz 0x0065BAE7
    if (c.eax == 0xFF04651Eu) goto loc_0065BADD;  // 0065BAD8 jz 0x0065BADD
loc_0065BADA:
    SetLow8(c.eax, 0u);  // 0065BADA xor al, al
    return Ret(c);  // 0065BADC ret
loc_0065BADD:
    Push(c, c.ecx);  // 0065BADD push ecx
    c.eax = c.esp;  // 0065BADE mov eax, esp
    Push(c, 0x122CF0u);  // 0065BAE0 push 0x122CF0
    goto loc_0065BB10;  // 0065BAE5 jmp 0x0065BB10
loc_0065BAE7:
    Push(c, c.ecx);  // 0065BAE7 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0065BAE8 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0065BAEC mov eax, esp
    Push(c, 0x120B00u);  // 0065BAEE push 0x120B00
    Push(c, 0x0u);  // 0065BAF3 push 0x00
    Push(c, 0x0u);  // 0065BAF5 push 0x00
    Push(c, 0x0u);  // 0065BAF7 push 0x00
    Push(c, 0x0u);  // 0065BAF9 push 0x00
    W32(c.eax, c.ecx);  // 0065BAFB mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0065BB02);  // 0065BAFD call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0065BB02 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0065BB05 mov al, 0x01
    return Ret(c);  // 0065BB07 ret
loc_0065BB08:
    Push(c, c.ecx);  // 0065BB08 push ecx
    c.eax = c.esp;  // 0065BB09 mov eax, esp
    Push(c, 0x619B60u);  // 0065BB0B push 0x619B60
loc_0065BB10:
    c.edx = R32(c.esp + 0x10u);  // 0065BB10 mov edx, [esp+0x10]
    Push(c, 0x0u);  // 0065BB14 push 0x00
    Push(c, 0x0u);  // 0065BB16 push 0x00
    Push(c, 0x0u);  // 0065BB18 push 0x00
    Push(c, 0x0u);  // 0065BB1A push 0x00
    W32(c.eax, c.edx);  // 0065BB1C mov [eax], edx
    CallAt(c, 0x0011A910, 0x0065BB23);  // 0065BB1E call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0065BB23 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0065BB26 mov al, 0x01
    return Ret(c);  // 0065BB28 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00610010) { decomp::BroLvl_pianlupo_Ev6BattleSkiptoStarts(ctx); }
DECOMP_FUNC(00645290) { decomp::BroLvl_pianlupo_ScrEnt_GetTarget_script_sound_IsDefined(ctx); }
DECOMP_FUNC(0065B260) { decomp::LevelScript_pianlupo_CallFunctionByHash(ctx); }
