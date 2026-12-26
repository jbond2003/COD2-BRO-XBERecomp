// script / PROLOGUE mission section, agent 2 round 40: prologue level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_prologue_GetTime_shellshocked_default (0041FEC0): calls the script interface's GScr_GetTime, ScrField_shellshocked, the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag200000, ScrCall_ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's Client_ViewKick, the script interface's GScr_ShellShock ("default"), ScrField_shellshocked, the script interface's ScrSentient_SetInt_30, Scr_Wait, the script interface's ScrSentient_SetInt_30, ScrField_shellshocked, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's GScr_PlayerAllowPmFlag100000; in an SEH frame, its script strings released
void BroLvl_prologue_GetTime_shellshocked_default(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0041FEC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0041FEC6 push 0xFFFFFFFF
    Push(c, 0x33B4FEu);  // 0041FEC8 push 0x33B4FE
    Push(c, c.eax);  // 0041FECD push eax
    W32(c.fs_base, c.esp);  // 0041FECE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0041FED5 sub esp, 0x2C
    Push(c, c.ebx);  // 0041FED8 push ebx
    Push(c, c.esi);  // 0041FED9 push esi
    CallAt(c, R32(0x9223C4u), 0x0041FEE0);  // 0041FEDA call [0x009223C4]
    c.ecx = 0u;  // 0041FEE0 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x1388u)) ? 1u : 0u);  // 0041FEE7 setl cl
    c.eax = c.ecx;  // 0041FEEA mov eax, ecx
    if (c.eax != 0) goto loc_004201B1;  // 0041FEEE jnz 0x004201B1
    c.edx = R32(0x921CD0u);  // 0041FEF4 mov edx, [0x00921CD0]
    Push(c, c.ecx);  // 0041FEFA push ecx
    c.eax = c.esp;  // 0041FEFB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0041FEFD mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0041FF01 mov [eax], edx
    CallAt(c, 0x0012DD40, 0x0041FF08);  // 0041FF03 call 0x0012DD40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0041FF08 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0041FF0A add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_004201B1;  // 0041FF0F jnz 0x004201B1
    c.esi = R32(c.esp + 0x54u);  // 0041FF15 mov esi, [esp+0x54]
    c.eax = R32(0x921CD0u);  // 0041FF19 mov eax, [0x00921CD0]
    W32(c.esp + 0xCu, c.esi);  // 0041FF1E mov [esp+0x0C], esi
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0041FF22 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x10u, c.esi);  // 0041FF28 mov [esp+0x10], esi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0041FF2C mulss xmm0, [esp+0x10]
    Push(c, c.eax);  // 0041FF32 push eax
    c.ecx = c.esp + 0x2Cu;  // 0041FF33 lea ecx, [esp+0x2C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0041FF37 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x7F5144u));  // 0041FF3D movss xmm0, dword ptr [0x007F5144]
    Push(c, c.ecx);  // 0041FF45 push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0041FF46 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922B20u), 0x0041FF52);  // 0041FF4C call [0x00922B20]
    c.edx = R32(c.eax);  // 0041FF52 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 0041FF54 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0041FF58 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0041FF5B mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 0041FF5F mov edx, [eax+0x08]
    c.eax = c.esp + 0x50u;  // 0041FF62 lea eax, [esp+0x50]
    Push(c, c.eax);  // 0041FF66 push eax
    c.ecx = c.esp + 0x28u;  // 0041FF67 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0041FF6B push ecx
    W32(c.esp + 0x34u, c.edx);  // 0041FF6C mov [esp+0x34], edx
    CallAt(c, R32(0x92226Cu), 0x0041FF76);  // 0041FF70 call [0x0092226C]
    c.edx = R32(c.esp + 0x1Cu);  // 0041FF76 mov edx, [esp+0x1C]
    FstpF(c, c.esp + 0x18u);  // 0041FF7A fstp [esp+0x18]
    c.ecx = R32(c.esp + 0x18u);  // 0041FF7E mov ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.ecx);  // 0041FF82 mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0041FF86 movss xmm0, dword ptr [esp+0x20]
    c.esp = c.esp + 0x10u;  // 0041FF8C add esp, 0x10
    W32(c.esp + 0x14u, c.edx);  // 0041FF8F mov [esp+0x14], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 0041FF98 jbe 0x0041FFA1
        c.eax = 0x1u;  // 0041FF9A mov eax, 0x01
        goto loc_0041FFA3;  // 0041FF9F jmp 0x0041FFA3
    }
    c.eax = 0u;  // 0041FFA1 xor eax, eax
loc_0041FFA3:
    c.xmm[1] = X86Xmm{};  // 0041FFA3 xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0041FFA6 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0041FFAD lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004201B1;  // 0041FFB1 jp 0x004201B1
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x5Cu)));  // 0041FFB7 mov bl, byte ptr [esp+0x5C]
    ua = (c.ebx & 0xFF);
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0041FFBD movss xmm0, dword ptr [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xCu);  // 0041FFC3 divss xmm0, [esp+0x0C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0041FFC9 movss [esp+0x14], xmm0
    if (ua != 0) goto loc_0042001E;  // 0041FFCF jnz 0x0042001E
    c.eax = R32(c.esp + 0x14u);  // 0041FFD1 mov eax, [esp+0x14]
    W32(c.esp + 0x14u, c.eax);  // 0041FFD5 mov [esp+0x14], eax
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0041FFD9 movss xmm2, dword ptr [esp+0x14]
    if (c.xmm[2].f[0] > F(0x83EC24u)) {  // 0041FFE6 jbe 0x0041FFEF
        c.eax = 0x1u;  // 0041FFE8 mov eax, 0x01
        goto loc_0041FFF1;  // 0041FFED jmp 0x0041FFF1
    }
    c.eax = 0u;  // 0041FFEF xor eax, eax
loc_0041FFF1:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 0041FFF1 cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 0041FFF8 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0042001E;  // 0041FFFC jnp 0x0042001E
    c.edx = R32(c.esp + 0x58u);  // 0041FFFE mov edx, [esp+0x58]
    LoadSS(c, 2, R32(0x83EB20u));  // 00420002 movss xmm2, dword ptr [0x0083EB20]
    W32(c.esp + 0x14u, c.edx);  // 0042000A mov [esp+0x14], edx
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0042000E subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x14u));  // 00420012 mulss xmm2, [esp+0x14]
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 00420018 movss [esp+0x58], xmm2
loc_0042001E:
    c.eax = R32(c.esp + 0x18u);  // 0042001E mov eax, [esp+0x18]
    W32(c.esp + 0x18u, c.eax);  // 00420022 mov [esp+0x18], eax
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00420026 movss xmm0, dword ptr [esp+0x18]
    W32(c.esp + 0x14u, c.ecx);  // 0042002C mov [esp+0x14], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 00420035 jbe 0x0042003E
        c.eax = 0x1u;  // 00420037 mov eax, 0x01
        goto loc_00420040;  // 0042003C jmp 0x00420040
    }
    c.eax = 0u;  // 0042003E xor eax, eax
loc_00420040:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00420040 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00420047 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0042004B jnp 0x00420051
        SetLow8(c.ebx, 0x1u);  // 0042004D mov bl, 0x01
        goto loc_00420055;  // 0042004F jmp 0x00420055
    }
    if ((c.ebx & 0xFF) == 0) goto loc_00420084;  // 00420053 jz 0x00420084
loc_00420055:
    c.ecx = R32(0x921CD0u);  // 00420055 mov ecx, [0x00921CD0]
    Push(c, 0x0u);  // 0042005B push 0x00
    Push(c, c.ecx);  // 0042005D push ecx
    CallAt(c, R32(0x922820u), 0x00420064);  // 0042005E call [0x00922820]
    c.edx = R32(0x921CD0u);  // 00420064 mov edx, [0x00921CD0]
    Push(c, 0x0u);  // 0042006A push 0x00
    Push(c, c.edx);  // 0042006C push edx
    CallAt(c, R32(0x922824u), 0x00420073);  // 0042006D call [0x00922824]
    c.eax = R32(0x921CD0u);  // 00420073 mov eax, [0x00921CD0]
    Push(c, 0x1u);  // 00420078 push 0x01
    Push(c, c.eax);  // 0042007A push eax
    CallAt(c, R32(0x922828u), 0x00420081);  // 0042007B call [0x00922828]
    c.esp = c.esp + 0x18u;  // 00420081 add esp, 0x18
loc_00420084:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x60u)));  // 00420084 mov al, byte ptr [esp+0x60]
    if ((c.eax & 0xFF) == 0) {  // 0042008A jnz 0x004200C7
        W32(c.esp + 0x18u, c.esi);  // 0042008C mov [esp+0x18], esi
        x87_push(c, double(F(c.esp + 0x18u)));  // 00420090 fld [esp+0x18]
        { uint32_t ea = (uint32_t)(0x83EB58u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00420094 fmul [0x0083EB58]
        c.ecx = c.esp + 0x28u;  // 0042009A lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0042009E push ecx
        c.ecx = c.esp + 0x48u;  // 0042009F lea ecx, [esp+0x48]
        FstpF(c, c.esp + 0x1Cu);  // 004200A3 fstp [esp+0x1C]
        CallAt(c, 0x00119DA0, 0x004200AC);  // 004200A7 call 0x00119DA0
        c.edx = R32(c.esp + 0x18u);  // 004200AC mov edx, [esp+0x18]
        Push(c, c.edx);  // 004200B0 push edx
        Push(c, c.eax);  // 004200B1 push eax
        Push(c, 0x3F800000u);  // 004200B2 push 0x3F800000
        Push(c, 0x40800000u);  // 004200B7 push 0x40800000
        CallAt(c, R32(0x922444u), 0x004200C2);  // 004200BC call [0x00922444]
        c.esp = c.esp + 0x10u;  // 004200C2 add esp, 0x10
        goto loc_004200DE;  // 004200C5 jmp 0x004200DE
    }
    c.ecx = R32(0x921CD0u);  // 004200C7 mov ecx, [0x00921CD0]
    c.eax = c.esp + 0x48u;  // 004200CD lea eax, [esp+0x48]
    Push(c, c.eax);  // 004200D1 push eax
    Push(c, 0x7Fu);  // 004200D2 push 0x7F
    Push(c, c.ecx);  // 004200D4 push ecx
    CallAt(c, R32(0x92262Cu), 0x004200DB);  // 004200D5 call [0x0092262C]
    c.esp = c.esp + 0xCu;  // 004200DB add esp, 0x0C
loc_004200DE:
    Push(c, 0x831F70u);  // 004200DE push 0x831F70
    c.ecx = c.esp + 0xCu;  // 004200E3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004200EC);  // 004200E7 call 0x0011EB50
    c.esi = R32(c.esp + 0x58u);  // 004200EC mov esi, [esp+0x58]
    c.eax = R32(0x921CD0u);  // 004200F0 mov eax, [0x00921CD0]
    Push(c, c.esi);  // 004200F5 push esi
    c.edx = c.esp + 0xCu;  // 004200F6 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004200FA push edx
    Push(c, c.eax);  // 004200FB push eax
    W32(c.esp + 0x48u, 0x0u);  // 004200FC mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x922624u), 0x0042010A);  // 00420104 call [0x00922624]
    c.esp = c.esp + 0xCu;  // 0042010A add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 0042010D lea ecx, [esp+0x08]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00420111 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042011E);  // 00420119 call 0x0011D640
    Push(c, c.ecx);  // 0042011E push ecx
    c.ecx = R32(0x921CD0u);  // 0042011F mov ecx, [0x00921CD0]
    c.eax = c.esp;  // 00420125 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00420127 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0042012B mov [eax], ecx
    CallAt(c, 0x0012DD40, 0x00420132);  // 0042012D call 0x0012DD40
    W8(c.eax, uint8_t(0x1u));  // 00420132 mov byte ptr [eax], 0x01
    c.edx = R32(0x921CD0u);  // 00420135 mov edx, [0x00921CD0]
    Push(c, 0x1u);  // 0042013B push 0x01
    Push(c, c.edx);  // 0042013D push edx
    CallAt(c, R32(0x922E0Cu), 0x00420144);  // 0042013E call [0x00922E0C]
    W32(c.esp + 0x24u, c.esi);  // 00420144 mov [esp+0x24], esi
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00420148 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 0042014E addss xmm0, [0x0083EB24]
    c.esp = c.esp + 0x8u;  // 00420156 add esp, 0x08
    W32(c.esp, c.xmm[0].u[0]);  // 00420159 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00420163);  // 0042015E call 0x0011E4F0
    c.eax = R32(0x921CD0u);  // 00420163 mov eax, [0x00921CD0]
    Push(c, 0x0u);  // 00420168 push 0x00
    Push(c, c.eax);  // 0042016A push eax
    CallAt(c, R32(0x922E0Cu), 0x00420171);  // 0042016B call [0x00922E0C]
    c.ecx = R32(0x921CD0u);  // 00420171 mov ecx, [0x00921CD0]
    c.esp = c.esp + 0x8u;  // 00420177 add esp, 0x08
    c.eax = c.esp;  // 0042017A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0042017C mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00420180 mov [eax], ecx
    CallAt(c, 0x0012DD40, 0x00420187);  // 00420182 call 0x0012DD40
    c.esp = c.esp + 0x4u;  // 00420187 add esp, 0x04
    ua = (c.ebx & 0xFF);
    W8(c.eax, uint8_t(0x0u));  // 0042018C mov byte ptr [eax], 0x00
    if (ua == 0) goto loc_004201B1;  // 0042018F jz 0x004201B1
    c.edx = R32(0x921CD0u);  // 00420191 mov edx, [0x00921CD0]
    Push(c, 0x1u);  // 00420197 push 0x01
    Push(c, c.edx);  // 00420199 push edx
    CallAt(c, R32(0x922820u), 0x004201A0);  // 0042019A call [0x00922820]
    c.eax = R32(0x921CD0u);  // 004201A0 mov eax, [0x00921CD0]
    Push(c, 0x1u);  // 004201A5 push 0x01
    Push(c, c.eax);  // 004201A7 push eax
    CallAt(c, R32(0x922824u), 0x004201AE);  // 004201A8 call [0x00922824]
    c.esp = c.esp + 0x10u;  // 004201AE add esp, 0x10
loc_004201B1:
    c.ecx = R32(c.esp + 0x34u);  // 004201B1 mov ecx, [esp+0x34]
    c.esi = Pop(c);  // 004201B5 pop esi
    W32(c.fs_base, c.ecx);  // 004201B6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004201BD pop ebx
    c.esp = c.esp + 0x38u;  // 004201BE add esp, 0x38
    return Ret(c);  // 004201C1 ret
}

// BroLvl_prologue_Event4TigerDeath (0042E4A0): calls the script interface's GScr_GetEntArray ("event4_tiger1"), the script interface's GScr_GetCurrentZoneId, the script interface's ScrHudElem_Set_04, the script interface's ScrHudElem_Set_08, the script interface's ScrHudElem_Set_14, the script interface's ScrHudElem_Set_18, the script interface's HudElem_SetShaderTimer8 ("stopwatch"), Scr_Wait, the script interface's GScr_HudDestroy, the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Vehicle_PushFromPoint, the script interface's ScrEnt_GetOrigin, Scr_StartThread_ent_vec_f_f_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's GScr_DoDamage, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_prologue_Event4TigerDeath(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0042E4A0 push 0xFFFFFFFF
    Push(c, 0x33BEDEu);  // 0042E4A2 push 0x33BEDE
    c.eax = R32(c.fs_base);  // 0042E4A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042E4AD push eax
    W32(c.fs_base, c.esp);  // 0042E4AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 0042E4B5 sub esp, 0x58
    Push(c, c.esi);  // 0042E4B8 push esi
    Push(c, c.edi);  // 0042E4B9 push edi
    Push(c, 0x7F6418u);  // 0042E4BA push 0x7F6418
    c.ecx = c.esp + 0x10u;  // 0042E4BF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0042E4C8);  // 0042E4C3 call 0x0011EB50
    Push(c, 0x0u);  // 0042E4C8 push 0x00
    Push(c, 0x0u);  // 0042E4CA push 0x00
    Push(c, 0x0u);  // 0042E4CC push 0x00
    c.eax = c.esp + 0x18u;  // 0042E4CE lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0042E4D2 push 0xD786B4C
    Push(c, c.eax);  // 0042E4D7 push eax
    W32(c.esp + 0x7Cu, 0x0u);  // 0042E4D8 mov dword ptr [esp+0x7C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0042E4E6);  // 0042E4E0 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0042E4E6 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0042E4E9 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0042E4EC lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0042E4F0 mov esi, eax
    W32(c.esp + 0x68u, c.edi);  // 0042E4F2 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x0042E4FB);  // 0042E4F6 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0042E4FB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0042E4FF push ecx
    W32(c.esp + 0xCu, c.edi);  // 0042E500 mov [esp+0x0C], edi
    CallAt(c, R32(0x92248Cu), 0x0042E50A);  // 0042E504 call [0x0092248C]
    c.eax = R32(c.eax);  // 0042E50A mov eax, [eax]
    Push(c, 0x32u);  // 0042E50C push 0x32
    Push(c, c.eax);  // 0042E50E push eax
    W32(c.esp + 0x14u, c.eax);  // 0042E50F mov [esp+0x14], eax
    CallAt(c, R32(0x922A48u), 0x0042E519);  // 0042E513 call [0x00922A48]
    c.edx = R32(c.esp + 0x14u);  // 0042E519 mov edx, [esp+0x14]
    Push(c, 0xF0u);  // 0042E51D push 0xF0
    Push(c, c.edx);  // 0042E522 push edx
    CallAt(c, R32(0x922A50u), 0x0042E529);  // 0042E523 call [0x00922A50]
    c.eax = R32(c.esp + 0x1Cu);  // 0042E529 mov eax, [esp+0x1C]
    Push(c, 0x1u);  // 0042E52D push 0x01
    Push(c, c.eax);  // 0042E52F push eax
    CallAt(c, R32(0x922A58u), 0x0042E536);  // 0042E530 call [0x00922A58]
    c.ecx = R32(c.esp + 0x24u);  // 0042E536 mov ecx, [esp+0x24]
    Push(c, 0x1u);  // 0042E53A push 0x01
    Push(c, c.ecx);  // 0042E53C push ecx
    CallAt(c, R32(0x922A60u), 0x0042E543);  // 0042E53D call [0x00922A60]
    c.esp = c.esp + 0x24u;  // 0042E543 add esp, 0x24
    Push(c, 0x7F6484u);  // 0042E546 push 0x7F6484
    c.ecx = c.esp + 0x10u;  // 0042E54B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0042E554);  // 0042E54F call 0x0011EB50
    Push(c, 0x40u);  // 0042E554 push 0x40
    Push(c, 0x40u);  // 0042E556 push 0x40
    c.edx = c.esp + 0x14u;  // 0042E558 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0042E55C push edx
    Push(c, 0x42700000u);  // 0042E55D push 0x42700000
    c.eax = c.esp + 0x18u;  // 0042E562 lea eax, [esp+0x18]
    Push(c, 0x41200000u);  // 0042E566 push 0x41200000
    Push(c, c.eax);  // 0042E56B push eax
    W32(c.esp + 0x80u, 0x1u);  // 0042E56C mov dword ptr [esp+0x80], 0x01
    CallAt(c, R32(0x922900u), 0x0042E57D);  // 0042E577 call [0x00922900]
    c.esp = c.esp + 0x18u;  // 0042E57D add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0042E580 lea ecx, [esp+0x0C]
    W32(c.esp + 0x68u, c.edi);  // 0042E584 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x0042E58D);  // 0042E588 call 0x0011D640
    Push(c, 0x41200000u);  // 0042E58D push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0042E597);  // 0042E592 call 0x0011E4F0
    c.ecx = c.esp + 0xCu;  // 0042E597 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0042E59B push ecx
    CallAt(c, R32(0x92291Cu), 0x0042E5A2);  // 0042E59C call [0x0092291C]
    c.esp = c.esp + 0x8u;  // 0042E5A2 add esp, 0x08
    Push(c, 0x7F4E40u);  // 0042E5A5 push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 0042E5AA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0042E5B3);  // 0042E5AE call 0x0011EB50
    Push(c, 0x0u);  // 0042E5B3 push 0x00
    Push(c, 0x0u);  // 0042E5B5 push 0x00
    Push(c, 0x0u);  // 0042E5B7 push 0x00
    c.edx = c.esp + 0x18u;  // 0042E5B9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0042E5BD push edx
    Push(c, c.esi);  // 0042E5BE push esi
    W32(c.esp + 0x7Cu, 0x2u);  // 0042E5BF mov dword ptr [esp+0x7C], 0x02
    CallAt(c, R32(0x9221DCu), 0x0042E5CD);  // 0042E5C7 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0042E5CD add esp, 0x14
    W32(c.esp + 0x68u, c.edi);  // 0042E5D0 mov [esp+0x68], edi
    c.ecx = c.esp + 0xCu;  // 0042E5D4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x0042E5DD);  // 0042E5D8 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 0042E5DD movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x48u;  // 0042E5E5 lea eax, [esp+0x48]
    Push(c, c.esi);  // 0042E5E9 push esi
    Push(c, c.eax);  // 0042E5EA push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0042E5EB movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0042E5F1 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0042E5F7 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922BA0u), 0x0042E603);  // 0042E5FD call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0042E603 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0042E605 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0042E608 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 0042E60B mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 0042E60F movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 0042E615 mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0042E619 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB64u));  // 0042E61F addss xmm0, [0x0083EB64]
    c.ecx = c.esp + 0x38u;  // 0042E627 lea ecx, [esp+0x38]
    W32(c.esp + 0x34u, c.eax);  // 0042E62B mov [esp+0x34], eax
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0042E62F movss xmm1, dword ptr [esp+0x34]
    Push(c, c.ecx);  // 0042E635 push ecx
    c.edx = c.esp + 0x30u;  // 0042E636 lea edx, [esp+0x30]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0042E63A movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0042E640 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 0042E648 push edx
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0042E649 movss [esp+0x40], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0042E64F movss [esp+0x48], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042E655 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042E65B movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042E661 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922290u), 0x0042E66D);  // 0042E667 call [0x00922290]
    c.edx = R32(c.esp + 0x3Cu);  // 0042E66D mov edx, [esp+0x3C]
    LoadSS(c, 0, R32(0x83EB90u));  // 0042E671 movss xmm0, dword ptr [0x0083EB90]
    c.ecx = R32(c.esp + 0x38u);  // 0042E679 mov ecx, [esp+0x38]
    c.eax = R32(c.esp + 0x34u);  // 0042E67D mov eax, [esp+0x34]
    W32(c.esp + 0x30u, c.edx);  // 0042E681 mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0042E685 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0042E68B mulss xmm1, xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0042E68F movss [esp+0x1C], xmm1
    W32(c.esp + 0x2Cu, c.ecx);  // 0042E695 mov [esp+0x2C], ecx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0042E699 movss xmm1, dword ptr [esp+0x2C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0042E69F mulss xmm1, xmm0
    W32(c.esp + 0x28u, c.eax);  // 0042E6A3 mov [esp+0x28], eax
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0042E6A7 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0042E6AD movss xmm1, dword ptr [esp+0x28]
    c.eax = c.esp + 0x58u;  // 0042E6B3 lea eax, [esp+0x58]
    Push(c, c.esi);  // 0042E6B7 push esi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0042E6B8 mulss xmm1, xmm0
    Push(c, c.eax);  // 0042E6BC push eax
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0042E6BD movss [esp+0x48], xmm1
    CallAt(c, R32(0x922B20u), 0x0042E6C9);  // 0042E6C3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0042E6C9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0042E6CB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0042E6CE mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 0042E6D1 mov [esp+0x3C], ecx
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 0042E6D5 movss xmm2, dword ptr [esp+0x3C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x48u));  // 0042E6DB addss xmm2, [esp+0x48]
    Push(c, 0x0u);  // 0042E6E1 push 0x00
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0042E6E3 movss [esp+0x40], xmm2
    c.ecx = R32(c.esp + 0x40u);  // 0042E6E9 mov ecx, [esp+0x40]
    W32(c.esp + 0x44u, c.edx);  // 0042E6ED mov [esp+0x44], edx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 0042E6F1 movss xmm1, dword ptr [esp+0x44]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x2Cu));  // 0042E6F7 addss xmm1, [esp+0x2C]
    W32(c.esp + 0x48u, c.eax);  // 0042E6FD mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0042E701 movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 0042E707 addss xmm0, [esp+0x28]
    Push(c, 0x0u);  // 0042E70D push 0x00
    W32(c.esp + 0x38u, c.ecx);  // 0042E70F mov [esp+0x38], ecx
    Push(c, 0x3F800000u);  // 0042E713 push 0x3F800000
    c.ecx = c.esp + 0x3Cu;  // 0042E718 lea ecx, [esp+0x3C]
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0042E71C movss [esp+0x4C], xmm1
    c.edx = R32(c.esp + 0x4Cu);  // 0042E722 mov edx, [esp+0x4C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0042E726 movss [esp+0x50], xmm0
    c.eax = R32(c.esp + 0x50u);  // 0042E72C mov eax, [esp+0x50]
    Push(c, c.ecx);  // 0042E730 push ecx
    Push(c, c.esi);  // 0042E731 push esi
    W32(c.esp + 0x48u, c.edx);  // 0042E732 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 0042E736 mov [esp+0x4C], eax
    CallAt(c, R32(0x922898u), 0x0042E740);  // 0042E73A call [0x00922898]
    c.eax = R32(0x921CBCu);  // 0042E740 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x2Cu;  // 0042E745 add esp, 0x2C
    if (c.eax != 0) {  // 0042E74A jz 0x0042E751
        c.edi = c.eax + 0x4u;  // 0042E74C lea edi, [eax+0x04]
        goto loc_0042E753;  // 0042E74F jmp 0x0042E753
    }
    c.edi = 0u;  // 0042E751 xor edi, edi
loc_0042E753:
    LoadSS(c, 0, R32(0x83EBA8u));  // 0042E753 movss xmm0, dword ptr [0x0083EBA8]
    c.edx = c.esp + 0x48u;  // 0042E75B lea edx, [esp+0x48]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0042E75F movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x83EBECu));  // 0042E765 movss xmm0, dword ptr [0x0083EBEC]
    Push(c, c.esi);  // 0042E76D push esi
    Push(c, c.edx);  // 0042E76E push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0042E76F movss [esp+0x14], xmm0
    CallAt(c, R32(0x922B20u), 0x0042E77B);  // 0042E775 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0042E77B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0042E77D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0042E780 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0042E783 add esp, 0x08
    W32(c.esp + 0x30u, c.ecx);  // 0042E786 mov [esp+0x30], ecx
    c.ecx = c.esp + 0x10u;  // 0042E78A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0042E78E push ecx
    W32(c.esp + 0x38u, c.edx);  // 0042E78F mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 0042E793 mov [esp+0x3C], eax
    c.edx = c.esp + 0x10u;  // 0042E797 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0042E79B push edx
    c.eax = c.esp + 0x38u;  // 0042E79C lea eax, [esp+0x38]
    Push(c, c.eax);  // 0042E7A0 push eax
    Push(c, c.ecx);  // 0042E7A1 push ecx
    c.ecx = R32(c.edi);  // 0042E7A2 mov ecx, [edi]
    c.eax = c.esp;  // 0042E7A4 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0042E7A6 mov [esp+0x24], esp
    Push(c, 0x4256B0u);  // 0042E7AA push 0x4256B0
    Push(c, 0x0u);  // 0042E7AF push 0x00
    Push(c, 0x0u);  // 0042E7B1 push 0x00
    Push(c, 0x0u);  // 0042E7B3 push 0x00
    Push(c, 0x0u);  // 0042E7B5 push 0x00
    W32(c.eax, c.ecx);  // 0042E7B7 mov [eax], ecx
    CallAt(c, 0x0045B440, 0x0042E7BE);  // 0042E7B9 call 0x0045B440
    c.edx = c.esp + 0x78u;  // 0042E7BE lea edx, [esp+0x78]
    Push(c, c.esi);  // 0042E7C2 push esi
    Push(c, c.edx);  // 0042E7C3 push edx
    CallAt(c, R32(0x922B20u), 0x0042E7CA);  // 0042E7C4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0042E7CA mov ecx, [eax]
    W32(c.esp + 0x68u, c.ecx);  // 0042E7CC mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 0042E7D0 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x68u;  // 0042E7D3 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0042E7D7 push ecx
    W32(c.esp + 0x70u, c.edx);  // 0042E7D8 mov [esp+0x70], edx
    c.eax = R32(c.eax + 0x8u);  // 0042E7DC mov eax, [eax+0x08]
    Push(c, 0x461C4000u);  // 0042E7DF push 0x461C4000
    Push(c, c.esi);  // 0042E7E4 push esi
    W32(c.esp + 0x7Cu, c.eax);  // 0042E7E5 mov [esp+0x7C], eax
    CallAt(c, R32(0x922558u), 0x0042E7EF);  // 0042E7E9 call [0x00922558]
    c.edx = R32(c.esp + 0xA8u);  // 0042E7EF mov edx, [esp+0xA8]
    Push(c, c.edx);  // 0042E7F6 push edx
    CallAt(c, R32(0x922540u), 0x0042E7FD);  // 0042E7F7 call [0x00922540]
    c.ecx = R32(c.esp + 0x9Cu);  // 0042E7FD mov ecx, [esp+0x9C]
    c.esp = c.esp + 0x3Cu;  // 0042E804 add esp, 0x3C
    c.edi = Pop(c);  // 0042E807 pop edi
    W32(c.fs_base, c.ecx);  // 0042E808 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0042E80F pop esi
    c.esp = c.esp + 0x64u;  // 0042E810 add esp, 0x64
    return Ret(c);  // 0042E813 ret
}

// BroLvl_prologue_GetOrigin_Spawn_script_origin (0042F640): calls the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's GScr_IsAlive, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_Free; sets to 1 the byte +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_GetOrigin_Spawn_script_origin(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0042F640 push 0xFFFFFFFF
    Push(c, 0x33BFDCu);  // 0042F642 push 0x33BFDC
    c.eax = R32(c.fs_base);  // 0042F647 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042F64D push eax
    W32(c.fs_base, c.esp);  // 0042F64E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0042F655 sub esp, 0x20
    Push(c, c.ebx);  // 0042F658 push ebx
    Push(c, c.ebp);  // 0042F659 push ebp
    Push(c, c.esi);  // 0042F65A push esi
    Push(c, c.edi);  // 0042F65B push edi
    c.ebx = 0u;  // 0042F65C xor ebx, ebx
    Push(c, 0x83AB88u);  // 0042F65E push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0042F663 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.ebx);  // 0042F667 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x0042F670);  // 0042F66B call 0x0011EB50
    c.eax = R32(0x921CD0u);  // 0042F670 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 0042F675 push eax
    c.ecx = c.esp + 0x28u;  // 0042F676 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0042F67A push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0042F67B mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x922B20u), 0x0042F686);  // 0042F680 call [0x00922B20]
    c.edx = R32(c.eax);  // 0042F686 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0042F688 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 0042F68C mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0042F68F mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 0042F693 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 0042F696 push ebx
    c.eax = c.esp + 0x24u;  // 0042F697 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0042F69B push eax
    c.ecx = c.esp + 0x24u;  // 0042F69C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0042F6A0 push ecx
    W32(c.esp + 0x34u, c.edx);  // 0042F6A1 mov [esp+0x34], edx
    CallAt(c, R32(0x9222F0u), 0x0042F6AB);  // 0042F6A5 call [0x009222F0]
    c.ebp = c.eax;  // 0042F6AB mov ebp, eax
    c.esp = c.esp + 0x14u;  // 0042F6AD add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0042F6B0 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.ebp);  // 0042F6B4 mov [esp+0x10], ebp
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0042F6B8 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0042F6C1);  // 0042F6BC call 0x0011D640
    Push(c, c.ebp);  // 0042F6C1 push ebp
    CallAt(c, 0x0011DB20, 0x0042F6C7);  // 0042F6C2 call 0x0011DB20
    c.esi = c.eax;  // 0042F6C7 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0042F6C9 add esp, 0x04
    if (c.esi == c.ebx) {  // 0042F6CE jnz 0x0042F6D5
        c.esi = 0x922E94u;  // 0042F6D0 mov esi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 0042F6D5 push 0x408E5187
    c.ecx = c.esi;  // 0042F6DA mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0042F6E1);  // 0042F6DC call 0x0011DB70
    if (c.eax == c.ebx) {  // 0042F6E3 jnz 0x0042F6F7
        c.eax = R32(0x922EC0u);  // 0042F6E5 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0042F6EA push eax
        Push(c, 0x408E5187u);  // 0042F6EB push 0x408E5187
        c.ecx = c.esi;  // 0042F6F0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0042F6F7);  // 0042F6F2 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x4Cu);  // 0042F6F7 mov edx, [esp+0x4C]
    W32(c.eax, c.ebx);  // 0042F6FB mov [eax], ebx
    c.eax = 0u;  // 0042F6FD xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 0042F701 setnle al
    if (c.eax == c.ebx) goto loc_0042F863;  // 0042F706 jz 0x0042F863
    c.esi = 0x1u;  // 0042F70C mov esi, 0x01
loc_0042F711:
    c.ecx = R32(c.esp + 0x4Cu);  // 0042F711 mov ecx, [esp+0x4C]
    c.eax = c.esi - 0x1u;  // 0042F715 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 0042F71A jnb 0x0042F725
        c.edx = R32(c.esp + 0x44u);  // 0042F71C mov edx, [esp+0x44]
        c.edi = c.ebx + c.edx * 1;  // 0042F720 lea edi, [ebx+edx*1]
        goto loc_0042F73A;  // 0042F723 jmp 0x0042F73A
    }
    c.eax = c.esi + 0x3u;  // 0042F725 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0042F728 push eax
    Push(c, c.esi);  // 0042F729 push esi
    c.ecx = c.esp + 0x4Cu;  // 0042F72A lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x0042F733);  // 0042F72E call 0x00015A90
    c.ecx = R32(c.esp + 0x44u);  // 0042F733 mov ecx, [esp+0x44]
    c.edi = c.ebx + c.ecx * 1;  // 0042F737 lea edi, [ebx+ecx*1]
loc_0042F73A:
    c.eax = c.edi;  // 0042F73A mov eax, edi
    c.eax = R32(c.eax);  // 0042F73C mov eax, [eax]
    Push(c, c.eax);  // 0042F73E push eax
    CallAt(c, R32(0x922210u), 0x0042F745);  // 0042F73F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0042F745 add esp, 0x04
    if (c.eax == 0) goto loc_0042F849;  // 0042F74A jz 0x0042F849
    Push(c, c.ebp);  // 0042F750 push ebp
    CallAt(c, 0x0011DB20, 0x0042F756);  // 0042F751 call 0x0011DB20
    c.ebp = c.eax;  // 0042F756 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0042F758 add esp, 0x04
    if (c.ebp == 0) {  // 0042F75D jnz 0x0042F764
        c.ebp = 0x922E94u;  // 0042F75F mov ebp, 0x922E94
    }
    Push(c, 0x408E5187u);  // 0042F764 push 0x408E5187
    c.ecx = c.ebp;  // 0042F769 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0042F770);  // 0042F76B call 0x0011DB70
    if (c.eax == 0) {  // 0042F772 jnz 0x0042F786
        c.eax = R32(0x922EC0u);  // 0042F774 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0042F779 push eax
        Push(c, 0x408E5187u);  // 0042F77A push 0x408E5187
        c.ecx = c.ebp;  // 0042F77F mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0042F786);  // 0042F781 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0042F786 mov edx, [eax]
    c.ecx = R32(c.esp + 0x4Cu);  // 0042F788 mov ecx, [esp+0x4C]
    c.edx = c.edx + 1u;  // 0042F78C inc edx
    W32(c.eax, c.edx);  // 0042F78D mov [eax], edx
    c.eax = c.esi - 0x1u;  // 0042F78F lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0042F794 jb 0x0042F7AB
        c.edx = c.esi + 0x3u;  // 0042F796 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0042F799 push edx
        Push(c, c.esi);  // 0042F79A push esi
        c.ecx = c.esp + 0x4Cu;  // 0042F79B lea ecx, [esp+0x4C]
        CallAt(c, 0x00015A90, 0x0042F7A4);  // 0042F79F call 0x00015A90
        c.eax = R32(c.esp + 0x44u);  // 0042F7A4 mov eax, [esp+0x44]
        c.edi = c.ebx + c.eax * 1;  // 0042F7A8 lea edi, [ebx+eax*1]
    }
    Push(c, 0x10u);  // 0042F7AB push 0x10
    CallAt(c, R32(0x922928u), 0x0042F7B3);  // 0042F7AD call [0x00922928]
    c.ebp = R32(c.esp + 0x14u);  // 0042F7B3 mov ebp, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0042F7B7 add esp, 0x04
    if (c.eax != 0) {  // 0042F7BC jz 0x0042F7D5
        W32(c.eax, 0x7F4A28u);  // 0042F7BE mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x425330u);  // 0042F7C4 mov dword ptr [eax+0x04], 0x425330
        W32(c.eax + 0x8u, c.ebp);  // 0042F7CB mov [eax+0x08], ebp
        c.ecx = R32(c.edi);  // 0042F7CE mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0042F7D0 mov [eax+0x0C], ecx
        goto loc_0042F7D7;  // 0042F7D3 jmp 0x0042F7D7
    }
    c.eax = 0u;  // 0042F7D5 xor eax, eax
loc_0042F7D7:
    Push(c, 0x0u);  // 0042F7D7 push 0x00
    Push(c, c.eax);  // 0042F7D9 push eax
    Push(c, c.ebp);  // 0042F7DA push ebp
    Push(c, 0x0u);  // 0042F7DB push 0x00
    Push(c, 0x0u);  // 0042F7DD push 0x00
    Push(c, 0x0u);  // 0042F7DF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042F7E7);  // 0042F7E1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x64u);  // 0042F7E7 mov ecx, [esp+0x64]
    c.eax = c.esi - 0x1u;  // 0042F7EB lea eax, [esi-0x01]
    c.esp = c.esp + 0x18u;  // 0042F7EE add esp, 0x18
    if (c.eax >= c.ecx) {  // 0042F7F3 jb 0x0042F80A
        c.edx = c.esi + 0x3u;  // 0042F7F5 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0042F7F8 push edx
        Push(c, c.esi);  // 0042F7F9 push esi
        c.ecx = c.esp + 0x4Cu;  // 0042F7FA lea ecx, [esp+0x4C]
        CallAt(c, 0x00015A90, 0x0042F803);  // 0042F7FE call 0x00015A90
        c.eax = R32(c.esp + 0x44u);  // 0042F803 mov eax, [esp+0x44]
        c.edi = c.ebx + c.eax * 1;  // 0042F807 lea edi, [ebx+eax*1]
    }
    Push(c, 0x10u);  // 0042F80A push 0x10
    CallAt(c, R32(0x922928u), 0x0042F812);  // 0042F80C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0042F812 add esp, 0x04
    if (c.eax != 0) {  // 0042F817 jz 0x0042F830
        W32(c.eax, 0x7F4A28u);  // 0042F819 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4253F0u);  // 0042F81F mov dword ptr [eax+0x04], 0x4253F0
        W32(c.eax + 0x8u, c.ebp);  // 0042F826 mov [eax+0x08], ebp
        c.ecx = R32(c.edi);  // 0042F829 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0042F82B mov [eax+0x0C], ecx
        goto loc_0042F832;  // 0042F82E jmp 0x0042F832
    }
    c.eax = 0u;  // 0042F830 xor eax, eax
loc_0042F832:
    Push(c, 0x0u);  // 0042F832 push 0x00
    Push(c, c.eax);  // 0042F834 push eax
    Push(c, c.ebp);  // 0042F835 push ebp
    Push(c, 0x0u);  // 0042F836 push 0x00
    Push(c, 0x0u);  // 0042F838 push 0x00
    Push(c, 0x0u);  // 0042F83A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042F842);  // 0042F83C call [0x0092216C]
    c.ebp = R32(c.esp + 0x28u);  // 0042F842 mov ebp, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 0042F846 add esp, 0x18
loc_0042F849:
    c.edi = R32(c.esp + 0x4Cu);  // 0042F849 mov edi, [esp+0x4C]
    c.esi = c.esi + 1u;  // 0042F84D inc esi
    c.eax = 0u;  // 0042F84E xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 0042F850 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 0042F853 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 0042F858 setl al
    if (c.eax != 0) goto loc_0042F711;  // 0042F85D jnz 0x0042F711
loc_0042F863:
    c.eax = 0x9A07F1E4u;  // 0042F863 mov eax, 0x9A07F1E4
    Push(c, c.eax);  // 0042F868 push eax
    Push(c, c.ecx);  // 0042F869 push ecx
    c.eax = c.esp;  // 0042F86A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0042F86C mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 0042F870 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0042F877);  // 0042F872 call 0x0011E570
    c.eax = R32(c.esp + 0x4Cu);  // 0042F877 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 0042F87B add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0042F880 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != 0) {  // 0042F888 jz 0x0042F893
        Push(c, c.eax);  // 0042F88A push eax
        CallAt(c, 0x002F5E10, 0x0042F890);  // 0042F88B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042F890 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 0042F893 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0042F897 pop edi
    c.esi = Pop(c);  // 0042F898 pop esi
    c.ebp = Pop(c);  // 0042F899 pop ebp
    W32(c.fs_base, c.ecx);  // 0042F89A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042F8A1 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0042F8A2 add esp, 0x2C
    return Ret(c);  // 0042F8A5 ret
}

// BroLvl_prologue_RandomFloat_Wait_script_origin (00431AD0): calls the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_EndOn, the script interface's GScr_Spawn ("script_origin"), the script interface's ScrEnt_SetTargetname ("anti_air"), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc ("flak_burst", "tracer_flak_single"), the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_RandomInt, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's Ent_PlaySoundWithNotify, the script interface's Scr_RandomInt, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomFloat, Scr_Wait; threads of BroLvl_prologue_FlakBurstAt; in an SEH frame, its script strings released
void BroLvl_prologue_RandomFloat_Wait_script_origin(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00431AD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00431AD6 push 0xFFFFFFFF
    Push(c, 0x33C216u);  // 00431AD8 push 0x33C216
    Push(c, c.eax);  // 00431ADD push eax
    W32(c.fs_base, c.esp);  // 00431ADE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00431AE5 sub esp, 0x40
    Push(c, c.ebx);  // 00431AE8 push ebx
    Push(c, c.ebp);  // 00431AE9 push ebp
    Push(c, c.esi);  // 00431AEA push esi
    Push(c, c.edi);  // 00431AEB push edi
    Push(c, 0x40400000u);  // 00431AEC push 0x40400000
    CallAt(c, R32(0x922230u), 0x00431AF7);  // 00431AF1 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00431AF7 fadd [0x0083ECE8]
    FstpF(c, c.esp);  // 00431AFD fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00431B05);  // 00431B00 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00431B05 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 00431B0A add esp, 0x04
    if (c.eax != 0) {  // 00431B0F jz 0x00431B16
        c.eax = c.eax + 0x4u;  // 00431B11 add eax, 0x04
        goto loc_00431B18;  // 00431B14 jmp 0x00431B18
    }
    c.eax = 0u;  // 00431B16 xor eax, eax
loc_00431B18:
    c.ecx = R32(c.esp + 0x74u);  // 00431B18 mov ecx, [esp+0x74]
    c.eax = R32(c.eax);  // 00431B1C mov eax, [eax]
    Push(c, c.ecx);  // 00431B1E push ecx
    Push(c, c.eax);  // 00431B1F push eax
    CallAt(c, R32(0x922188u), 0x00431B26);  // 00431B20 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00431B26 add esp, 0x08
    Push(c, 0x83AB88u);  // 00431B29 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00431B2E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00431B37);  // 00431B32 call 0x0011EB50
    Push(c, 0x0u);  // 00431B37 push 0x00
    c.edx = c.esp + 0x6Cu;  // 00431B39 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 00431B3D push edx
    c.eax = c.esp + 0x18u;  // 00431B3E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00431B42 push eax
    W32(c.esp + 0x64u, 0x0u);  // 00431B43 mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9222F0u), 0x00431B51);  // 00431B4B call [0x009222F0]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00431B51 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00431B54 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00431B57 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00431B5B mov edi, eax
    W32(c.esp + 0x58u, c.ebp);  // 00431B5D mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x00431B66);  // 00431B61 call 0x0011D640
    Push(c, 0x7F6580u);  // 00431B66 push 0x7F6580
    c.ecx = c.esp + 0x14u;  // 00431B6B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00431B74);  // 00431B6F call 0x0011EB50
    Push(c, c.ecx);  // 00431B74 push ecx
    c.edx = c.esp + 0x14u;  // 00431B75 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00431B79 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00431B7B mov [esp+0x1C], esp
    Push(c, c.edx);  // 00431B7F push edx
    W32(c.esp + 0x60u, 0x1u);  // 00431B80 mov dword ptr [esp+0x60], 0x01
    CallAt(c, 0x0011D5E0, 0x00431B8D);  // 00431B88 call 0x0011D5E0
    Push(c, c.edi);  // 00431B8D push edi
    CallAt(c, R32(0x922B54u), 0x00431B94);  // 00431B8E call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00431B94 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00431B97 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebp);  // 00431B9B mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x00431BA4);  // 00431B9F call 0x0011D640
    Push(c, 0x83AB88u);  // 00431BA4 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00431BA9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00431BB2);  // 00431BAD call 0x0011EB50
    c.eax = c.esp + 0x38u;  // 00431BB2 lea eax, [esp+0x38]
    Push(c, c.edi);  // 00431BB6 push edi
    Push(c, c.eax);  // 00431BB7 push eax
    W32(c.esp + 0x60u, 0x2u);  // 00431BB8 mov dword ptr [esp+0x60], 0x02
    CallAt(c, R32(0x922B20u), 0x00431BC6);  // 00431BC0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00431BC6 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00431BC8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00431BCB mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 00431BCE mov [esp+0x28], ecx
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 00431BD2 movss xmm2, dword ptr [esp+0x28]
    W32(c.esp + 0x2Cu, c.edx);  // 00431BD8 mov [esp+0x2C], edx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00431BDC movss xmm1, dword ptr [esp+0x2C]
    Push(c, 0x0u);  // 00431BE2 push 0x00
    c.ecx = c.esp + 0x38u;  // 00431BE4 lea ecx, [esp+0x38]
    W32(c.esp + 0x34u, c.eax);  // 00431BE8 mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00431BEC movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB90u));  // 00431BF2 addss xmm0, [0x0083EB90]
    Push(c, c.ecx);  // 00431BFA push ecx
    c.edx = c.esp + 0x20u;  // 00431BFB lea edx, [esp+0x20]
    Push(c, c.edx);  // 00431BFF push edx
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 00431C00 movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00431C06 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00431C0C movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222F0u), 0x00431C18);  // 00431C12 call [0x009222F0]
    Push(c, c.edi);  // 00431C18 push edi
    c.ebx = c.eax;  // 00431C19 mov ebx, eax
    CallAt(c, 0x0011DB20, 0x00431C20);  // 00431C1B call 0x0011DB20
    c.esi = c.eax;  // 00431C20 mov esi, eax
    c.esp = c.esp + 0x18u;  // 00431C22 add esp, 0x18
    if (c.esi == 0) {  // 00431C27 jnz 0x00431C2E
        c.esi = 0x922E94u;  // 00431C29 mov esi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 00431C2E push 0xD60D0AE
    c.ecx = c.esi;  // 00431C33 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00431C3A);  // 00431C35 call 0x0011DB70
    if (c.eax == 0) {  // 00431C3C jnz 0x00431C4B
        Push(c, c.eax);  // 00431C3E push eax
        Push(c, 0xD60D0AEu);  // 00431C3F push 0xD60D0AE
        c.ecx = c.esi;  // 00431C44 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00431C4B);  // 00431C46 call 0x0011EA10
    }
    c.ecx = c.esp + 0x10u;  // 00431C4B lea ecx, [esp+0x10]
    W32(c.eax, c.ebx);  // 00431C4F mov [eax], ebx
    W32(c.esp + 0x58u, c.ebp);  // 00431C51 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x00431C5A);  // 00431C55 call 0x0011D640
    Push(c, 0x7F5DC0u);  // 00431C5A push 0x7F5DC0
    c.ecx = c.esp + 0x20u;  // 00431C5F lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00431C68);  // 00431C63 call 0x0011EB50
    Push(c, 0x7F656Cu);  // 00431C68 push 0x7F656C
    c.ecx = c.esp + 0x18u;  // 00431C6D lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, 0x3u);  // 00431C71 mov dword ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011EB50, 0x00431C7E);  // 00431C79 call 0x0011EB50
    Push(c, 0x14u);  // 00431C7E push 0x14
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 00431C80 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x922928u), 0x00431C8B);  // 00431C85 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00431C8B add esp, 0x04
    if (c.eax != 0) {  // 00431C90 jz 0x00431CB2
        c.ecx = R32(c.esp + 0x64u);  // 00431C92 mov ecx, [esp+0x64]
        c.edx = R32(c.esp + 0x74u);  // 00431C96 mov edx, [esp+0x74]
        W32(c.eax, 0x7F4A88u);  // 00431C9A mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x427840u);  // 00431CA0 mov dword ptr [eax+0x04], 0x427840
        W32(c.eax + 0x8u, c.edi);  // 00431CA7 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 00431CAA mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00431CAD mov [eax+0x10], edx
        goto loc_00431CB4;  // 00431CB0 jmp 0x00431CB4
    }
    c.eax = 0u;  // 00431CB2 xor eax, eax
loc_00431CB4:
    Push(c, 0x0u);  // 00431CB4 push 0x00
    Push(c, c.eax);  // 00431CB6 push eax
    Push(c, c.edi);  // 00431CB7 push edi
    Push(c, 0x0u);  // 00431CB8 push 0x00
    Push(c, 0x0u);  // 00431CBA push 0x00
    Push(c, 0x0u);  // 00431CBC push 0x00
    CallAt(c, R32(0x92216Cu), 0x00431CC4);  // 00431CBE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00431CC4 add esp, 0x18
    c.eax = 0xAE6D9D1Du;  // 00431CC7 mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 00431CCC push eax
    Push(c, c.ecx);  // 00431CCD push ecx
    c.eax = c.esp;  // 00431CCE mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 00431CD0 mov [esp+0x7C], esp
    W32(c.eax, c.edi);  // 00431CD4 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00431CDB);  // 00431CD6 call 0x0011E570
    c.ebx = R32(c.esp + 0x68u);  // 00431CDB mov ebx, [esp+0x68]
    c.esp = c.esp + 0x8u;  // 00431CDF add esp, 0x08
    c.ebp = 0x427AA0u;  // 00431CE2 mov ebp, 0x427AA0
loc_00431CE7:
    Push(c, 0xAu);  // 00431CE7 push 0x0A
    CallAt(c, R32(0x92222Cu), 0x00431CEF);  // 00431CE9 call [0x0092222C]
    c.eax = c.eax + 0x14u;  // 00431CEF add eax, 0x14
    c.esp = c.esp + 0x4u;  // 00431CF2 add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_00431DFA;  // 00431CF7 jle 0x00431DFA
    W32(c.esp + 0x74u, c.eax);  // 00431CFD mov [esp+0x74], eax
loc_00431D01:
    c.eax = c.esp + 0x44u;  // 00431D01 lea eax, [esp+0x44]
    Push(c, c.ebx);  // 00431D05 push ebx
    Push(c, c.eax);  // 00431D06 push eax
    CallAt(c, R32(0x922BA0u), 0x00431D0D);  // 00431D07 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00431D0D mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00431D0F movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.ecx);  // 00431D17 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00431D1B mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 00431D1E mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00431D22 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 00431D25 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00431D29 push ecx
    c.edx = c.esp + 0x2Cu;  // 00431D2A lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00431D2E push edx
    W32(c.esp + 0x44u, c.eax);  // 00431D2F mov [esp+0x44], eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00431D33 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00431D39 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00431D3F movss [esp+0x38], xmm0
    CallAt(c, R32(0x922290u), 0x00431D4B);  // 00431D45 call [0x00922290]
    c.eax = R32(c.esp + 0x30u);  // 00431D4B mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 00431D4F mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 00431D53 mov edx, [esp+0x38]
    Push(c, 0x0u);  // 00431D57 push 0x00
    W32(c.esp + 0x4Cu, c.eax);  // 00431D59 mov [esp+0x4C], eax
    Push(c, 0x0u);  // 00431D5D push 0x00
    c.eax = c.esp + 0x50u;  // 00431D5F lea eax, [esp+0x50]
    W32(c.esp + 0x54u, c.ecx);  // 00431D63 mov [esp+0x54], ecx
    Push(c, c.eax);  // 00431D67 push eax
    c.ecx = c.esp + 0x30u;  // 00431D68 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00431D6C push ecx
    Push(c, c.edi);  // 00431D6D push edi
    W32(c.esp + 0x64u, c.edx);  // 00431D6E mov [esp+0x64], edx
    CallAt(c, R32(0x9221E0u), 0x00431D78);  // 00431D72 call [0x009221E0]
    Push(c, 0x64u);  // 00431D78 push 0x64
    CallAt(c, R32(0x92222Cu), 0x00431D80);  // 00431D7A call [0x0092222C]
    c.esp = c.esp + 0x28u;  // 00431D80 add esp, 0x28
    if (int32_t(c.eax) >= int32_t(0x3Cu)) goto loc_00431DCF;  // 00431D86 jnl 0x00431DCF
    c.eax = R32(0x921CBCu);  // 00431D88 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00431D8F jz 0x00431D96
        c.eax = c.eax + 0x4u;  // 00431D91 add eax, 0x04
        goto loc_00431D98;  // 00431D94 jmp 0x00431D98
    }
    c.eax = 0u;  // 00431D96 xor eax, eax
loc_00431D98:
    c.esi = R32(c.eax);  // 00431D98 mov esi, [eax]
    Push(c, 0x10u);  // 00431D9A push 0x10
    CallAt(c, R32(0x922928u), 0x00431DA2);  // 00431D9C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00431DA2 add esp, 0x04
    if (c.eax != 0) {  // 00431DA7 jz 0x00431DBA
        W32(c.eax, 0x7F4A28u);  // 00431DA9 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.ebp);  // 00431DAF mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00431DB2 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00431DB5 mov [eax+0x0C], edi
        goto loc_00431DBC;  // 00431DB8 jmp 0x00431DBC
    }
    c.eax = 0u;  // 00431DBA xor eax, eax
loc_00431DBC:
    Push(c, 0x0u);  // 00431DBC push 0x00
    Push(c, c.eax);  // 00431DBE push eax
    Push(c, c.esi);  // 00431DBF push esi
    Push(c, 0x0u);  // 00431DC0 push 0x00
    Push(c, 0x0u);  // 00431DC2 push 0x00
    Push(c, 0x0u);  // 00431DC4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00431DCC);  // 00431DC6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00431DCC add esp, 0x18
loc_00431DCF:
    Push(c, 0x3E800000u);  // 00431DCF push 0x3E800000
    CallAt(c, R32(0x922230u), 0x00431DDA);  // 00431DD4 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EDC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00431DDA fadd [0x0083EDC8]
    FstpF(c, c.esp);  // 00431DE0 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00431DE8);  // 00431DE3 call 0x0011E4F0
    c.eax = R32(c.esp + 0x78u);  // 00431DE8 mov eax, [esp+0x78]
    c.esp = c.esp + 0x4u;  // 00431DEC add esp, 0x04
    c.eax = c.eax - 1u;  // 00431DEF dec eax
    ua = c.eax;
    W32(c.esp + 0x74u, c.eax);  // 00431DF0 mov [esp+0x74], eax
    if (ua != 0) goto loc_00431D01;  // 00431DF4 jnz 0x00431D01
loc_00431DFA:
    Push(c, 0x3F800000u);  // 00431DFA push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00431E05);  // 00431DFF call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00431E05 fadd [0x0083EB24]
    FstpF(c, c.esp);  // 00431E0B fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00431E13);  // 00431E0E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00431E13 add esp, 0x04
    goto loc_00431CE7;  // 00431E16 jmp 0x00431CE7
}

// BroLvl_prologue_GetTime_ScrSentient_SetInt_30 (00437750): calls the script interface's GScr_GetTime, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_7e8, the script interface's ScrActor_SetInt_7ec, the script interface's ScrActor_GetFloat_82c, the script interface's ScrActor_SetFloat_82c, the script interface's Actor_SetGoalPosAndYaw, the script interface's ScrEnt_GetOrigin (2 times), the script interface's GScr_GetTime, Scr_StartThread_ent_hash_i_PROLOGUE, Scr_StartThread_ent_vec_vec_PROLOGUE, Scr_StartThread_ent_hash_i_PROLOGUE, the script interface's GScr_GetTime, the script interface's Scr_RandomInt, Scr_Wait, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_7e8, the script interface's ScrActor_SetInt_7ec, the script interface's ScrActor_SetFloat_82c, the script interface's GScr_SetGoalEntity
void BroLvl_prologue_GetTime_ScrSentient_SetInt_30(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x54u;  // 00437750 sub esp, 0x54
    Push(c, c.ebx);  // 00437753 push ebx
    Push(c, c.ebp);  // 00437754 push ebp
    Push(c, c.esi);  // 00437755 push esi
    Push(c, c.edi);  // 00437756 push edi
    CallAt(c, R32(0x9223C4u), 0x0043775D);  // 00437757 call [0x009223C4]
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 0043775D movss xmm0, dword ptr [esp+0x88]
    c.edi = R32(c.esp + 0x6Cu);  // 00437766 mov edi, [esp+0x6C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0043776A movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 00437770 movss xmm0, dword ptr [esp+0x8C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00437779 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x94u));  // 0043777F movss xmm0, dword ptr [esp+0x94]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00437788 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x98u));  // 0043778E movss xmm0, dword ptr [esp+0x98]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00437797 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 0043779D movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.edi);  // 004377A5 push edi
    c.ebx = c.eax + 0x1B58u;  // 004377A6 lea ebx, [eax+0x1B58]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004377AC movss [esp+0x14], xmm0
    CallAt(c, R32(0x922214u), 0x004377B8);  // 004377B2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004377B8 add esp, 0x04
    if (c.eax != 0) {  // 004377BD jz 0x0043780B
        Push(c, 0x1u);  // 004377BF push 0x01
        Push(c, c.edi);  // 004377C1 push edi
        CallAt(c, R32(0x922E0Cu), 0x004377C8);  // 004377C2 call [0x00922E0C]
        Push(c, 0x1u);  // 004377C8 push 0x01
        Push(c, c.edi);  // 004377CA push edi
        CallAt(c, R32(0x922D14u), 0x004377D1);  // 004377CB call [0x00922D14]
        Push(c, 0x0u);  // 004377D1 push 0x00
        Push(c, c.edi);  // 004377D3 push edi
        CallAt(c, R32(0x922D1Cu), 0x004377DA);  // 004377D4 call [0x00922D1C]
        Push(c, c.edi);  // 004377DA push edi
        CallAt(c, R32(0x922C88u), 0x004377E1);  // 004377DB call [0x00922C88]
        FstpF(c, c.esp + 0x2Cu);  // 004377E1 fstp [esp+0x2C]
        Push(c, 0x41100000u);  // 004377E5 push 0x41100000
        Push(c, c.edi);  // 004377EA push edi
        CallAt(c, R32(0x922C8Cu), 0x004377F1);  // 004377EB call [0x00922C8C]
        c.eax = R32(c.esp + 0xA4u);  // 004377F1 mov eax, [esp+0xA4]
        Push(c, c.eax);  // 004377F8 push eax
        c.ecx = c.esp + 0x98u;  // 004377F9 lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 00437800 push ecx
        Push(c, c.edi);  // 00437801 push edi
        CallAt(c, R32(0x922680u), 0x00437808);  // 00437802 call [0x00922680]
        c.esp = c.esp + 0x30u;  // 00437808 add esp, 0x30
    }
    c.edx = R32(c.esp + 0x14u);  // 0043780B mov edx, [esp+0x14]
    W32(c.esp + 0x18u, c.edx);  // 0043780F mov [esp+0x18], edx
    c.ebp = 0xF90D48F4u;  // 00437813 mov ebp, 0xF90D48F4
    goto loc_00437820;  // 00437818 jmp 0x00437820
loc_00437820:
    c.eax = R32(0x921CD0u);  // 00437820 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00437825 push eax
    c.ecx = c.esp + 0x50u;  // 00437826 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0043782A push ecx
    CallAt(c, R32(0x922B20u), 0x00437831);  // 0043782B call [0x00922B20]
    c.edx = R32(c.eax);  // 00437831 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00437833 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00437836 mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x8u);  // 0043783A mov edx, [eax+0x08]
    c.eax = R32(0x921CD0u);  // 0043783D mov eax, [0x00921CD0]
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00437842 movss xmm0, dword ptr [esp+0x3C]
    W32(c.esp + 0x40u, c.ecx);  // 00437848 mov [esp+0x40], ecx
    Push(c, c.eax);  // 0043784C push eax
    c.ecx = c.esp + 0x64u;  // 0043784D lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00437851 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00437852 mov [esp+0x4C], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00437856 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922B20u), 0x00437862);  // 0043785C call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 00437862 mov ecx, [eax+0x04]
    c.edx = R32(c.eax);  // 00437865 mov edx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 00437867 mov [esp+0x54], ecx
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0043786B movss xmm0, dword ptr [esp+0x54]
    c.ecx = R32(c.esp + 0x24u);  // 00437871 mov ecx, [esp+0x24]
    W32(c.esp + 0x50u, c.edx);  // 00437875 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 00437879 mov edx, [eax+0x08]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0043787C movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00437882 movss xmm0, dword ptr [esp+0x28]
    c.esp = c.esp + 0x10u;  // 00437888 add esp, 0x10
    W32(c.esp + 0x1Cu, c.ecx);  // 0043788B mov [esp+0x1C], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x1Cu);
    W32(c.esp + 0x48u, c.edx);  // 00437894 mov [esp+0x48], edx
    if (fa > fb) {  // 00437898 jbe 0x004378A1
        c.eax = 0x1u;  // 0043789A mov eax, 0x01
        goto loc_004378A3;  // 0043789F jmp 0x004378A3
    }
    c.eax = 0u;  // 004378A1 xor eax, eax
loc_004378A3:
    c.xmm[0] = X86Xmm{};  // 004378A3 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 004378A6 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004378AD lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0043794C;  // 004378B1 jnp 0x0043794C
    c.eax = R32(c.esp + 0x20u);  // 004378B7 mov eax, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 004378BB mov edx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.eax);  // 004378BF mov [esp+0x1C], eax
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 004378C3 movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x28u, c.edx);  // 004378C9 mov [esp+0x28], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x28u)) {  // 004378D2 jbe 0x004378DB
        c.eax = 0x1u;  // 004378D4 mov eax, 0x01
        goto loc_004378DD;  // 004378D9 jmp 0x004378DD
    }
    c.eax = 0u;  // 004378DB xor eax, eax
loc_004378DD:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 004378DD cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004378E4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0043794C;  // 004378E8 jnp 0x0043794C
    c.eax = R32(c.esp + 0x2Cu);  // 004378EA mov eax, [esp+0x2C]
    W32(c.esp + 0x28u, c.ecx);  // 004378EE mov [esp+0x28], ecx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 004378F2 movss xmm1, dword ptr [esp+0x28]
    W32(c.esp + 0x1Cu, c.eax);  // 004378F8 mov [esp+0x1C], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x1Cu)) {  // 00437901 jbe 0x0043790A
        c.eax = 0x1u;  // 00437903 mov eax, 0x01
        goto loc_0043790C;  // 00437908 jmp 0x0043790C
    }
    c.eax = 0u;  // 0043790A xor eax, eax
loc_0043790C:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0043790C cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00437913 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0043794C;  // 00437917 jnp 0x0043794C
    c.ecx = R32(c.esp + 0x30u);  // 00437919 mov ecx, [esp+0x30]
    W32(c.esp + 0x28u, c.edx);  // 0043791D mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00437921 movss xmm1, dword ptr [esp+0x28]
    W32(c.esp + 0x1Cu, c.ecx);  // 00437927 mov [esp+0x1C], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x1Cu)) {  // 00437930 jbe 0x00437939
        c.eax = 0x1u;  // 00437932 mov eax, 0x01
        goto loc_0043793B;  // 00437937 jmp 0x0043793B
    }
    c.eax = 0u;  // 00437939 xor eax, eax
loc_0043793B:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0043793B cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00437942 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00437A1D;  // 00437946 jp 0x00437A1D
loc_0043794C:
    CallAt(c, R32(0x9223C4u), 0x00437952);  // 0043794C call [0x009223C4]
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_00437A0B;  // 00437954 jl 0x00437A0B
    Push(c, c.edi);  // 0043795A push edi
    CallAt(c, R32(0x922214u), 0x00437961);  // 0043795B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00437961 add esp, 0x04
    if (c.eax != 0) {  // 00437966 jz 0x004379B3
        Push(c, 0x922EBCu);  // 00437968 push 0x922EBC
        c.edx = c.esp + 0x2Cu;  // 0043796D lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00437971 push edx
        Push(c, c.ecx);  // 00437972 push ecx
        c.eax = c.esp;  // 00437973 mov eax, esp
        Push(c, 0x427BD0u);  // 00437975 push 0x427BD0
        Push(c, 0x0u);  // 0043797A push 0x00
        Push(c, 0x0u);  // 0043797C push 0x00
        Push(c, 0x0u);  // 0043797E push 0x00
        Push(c, 0x0u);  // 00437980 push 0x00
        W32(c.esp + 0x48u, c.ebp);  // 00437982 mov [esp+0x48], ebp
        W32(c.eax, c.edi);  // 00437986 mov [eax], edi
        CallAt(c, 0x0045B350, 0x0043798D);  // 00437988 call 0x0045B350
        c.esp = c.esp + 0x20u;  // 0043798D add esp, 0x20
        c.eax = c.esp + 0x7Cu;  // 00437990 lea eax, [esp+0x7C]
        Push(c, c.eax);  // 00437994 push eax
        c.ecx = c.esp + 0x74u;  // 00437995 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 00437999 push ecx
        Push(c, c.ecx);  // 0043799A push ecx
        c.eax = c.esp;  // 0043799B mov eax, esp
        Push(c, 0x41FDD0u);  // 0043799D push 0x41FDD0
        Push(c, 0x0u);  // 004379A2 push 0x00
        Push(c, 0x0u);  // 004379A4 push 0x00
        Push(c, 0x0u);  // 004379A6 push 0x00
        Push(c, 0x0u);  // 004379A8 push 0x00
        W32(c.eax, c.edi);  // 004379AA mov [eax], edi
        CallAt(c, 0x0045B700, 0x004379B1);  // 004379AC call 0x0045B700
        goto loc_004379EA;  // 004379B1 jmp 0x004379EA
    }
    c.eax = R32(0x921CBCu);  // 004379B3 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 004379BA jz 0x004379C1
        c.ecx = c.eax + 0x4u;  // 004379BC lea ecx, [eax+0x04]
        goto loc_004379C3;  // 004379BF jmp 0x004379C3
    }
    c.ecx = 0u;  // 004379C1 xor ecx, ecx
loc_004379C3:
    Push(c, 0x922EBCu);  // 004379C3 push 0x922EBC
    c.edx = c.esp + 0x2Cu;  // 004379C8 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004379CC push edx
    Push(c, c.ecx);  // 004379CD push ecx
    c.ecx = R32(c.ecx);  // 004379CE mov ecx, [ecx]
    c.eax = c.esp;  // 004379D0 mov eax, esp
    Push(c, 0x431E90u);  // 004379D2 push 0x431E90
    Push(c, 0x0u);  // 004379D7 push 0x00
    Push(c, 0x0u);  // 004379D9 push 0x00
    Push(c, 0x0u);  // 004379DB push 0x00
    Push(c, 0x0u);  // 004379DD push 0x00
    W32(c.esp + 0x48u, c.ebp);  // 004379DF mov [esp+0x48], ebp
    W32(c.eax, c.ecx);  // 004379E3 mov [eax], ecx
    CallAt(c, 0x0045B350, 0x004379EA);  // 004379E5 call 0x0045B350
loc_004379EA:
    c.esp = c.esp + 0x20u;  // 004379EA add esp, 0x20
    CallAt(c, R32(0x9223C4u), 0x004379F3);  // 004379ED call [0x009223C4]
    Push(c, 0xBB8u);  // 004379F3 push 0xBB8
    c.esi = c.eax + 0x1B58u;  // 004379F8 lea esi, [eax+0x1B58]
    CallAt(c, R32(0x92222Cu), 0x00437A04);  // 004379FE call [0x0092222C]
    c.ebx = c.eax;  // 00437A04 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00437A06 add esp, 0x04
    c.ebx = c.ebx + c.esi;  // 00437A09 add ebx, esi
loc_00437A0B:
    Push(c, 0x3F000000u);  // 00437A0B push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00437A15);  // 00437A10 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00437A15 add esp, 0x04
    goto loc_00437820;  // 00437A18 jmp 0x00437820
loc_00437A1D:
    Push(c, c.edi);  // 00437A1D push edi
    CallAt(c, R32(0x922214u), 0x00437A24);  // 00437A1E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00437A24 add esp, 0x04
    if (c.eax != 0) {  // 00437A29 jz 0x00437A62
        Push(c, 0x0u);  // 00437A2B push 0x00
        Push(c, c.edi);  // 00437A2D push edi
        CallAt(c, R32(0x922E0Cu), 0x00437A34);  // 00437A2E call [0x00922E0C]
        Push(c, 0x0u);  // 00437A34 push 0x00
        Push(c, c.edi);  // 00437A36 push edi
        CallAt(c, R32(0x922D14u), 0x00437A3D);  // 00437A37 call [0x00922D14]
        Push(c, 0x1u);  // 00437A3D push 0x01
        Push(c, c.edi);  // 00437A3F push edi
        CallAt(c, R32(0x922D1Cu), 0x00437A46);  // 00437A40 call [0x00922D1C]
        c.edx = R32(c.esp + 0x28u);  // 00437A46 mov edx, [esp+0x28]
        Push(c, c.edx);  // 00437A4A push edx
        Push(c, c.edi);  // 00437A4B push edi
        CallAt(c, R32(0x922C8Cu), 0x00437A52);  // 00437A4C call [0x00922C8C]
        c.eax = R32(0x921CD0u);  // 00437A52 mov eax, [0x00921CD0]
        Push(c, c.eax);  // 00437A57 push eax
        Push(c, c.edi);  // 00437A58 push edi
        CallAt(c, R32(0x92268Cu), 0x00437A5F);  // 00437A59 call [0x0092268C]
        c.esp = c.esp + 0x28u;  // 00437A5F add esp, 0x28
    }
    c.edi = Pop(c);  // 00437A62 pop edi
    c.esi = Pop(c);  // 00437A63 pop esi
    c.ebp = Pop(c);  // 00437A64 pop ebp
    c.ebx = Pop(c);  // 00437A65 pop ebx
    c.esp = c.esp + 0x54u;  // 00437A66 add esp, 0x54
    return Ret(c);  // 00437A69 ret
}

// BroLvl_prologue_EndOn_tank_firing_IsDefined_PROLOGUE (0043D4F0): calls the script interface's Scr_EndOn (2 times), ScrField_tank_firing_IsDefined_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, ScrField_tank_targets_IsDefined_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Shuffle, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThread_ent_ent_f_f_PROLOGUE, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait
void BroLvl_prologue_EndOn_tank_firing_IsDefined_PROLOGUE(X86Context& c) {
    Push(c, c.ebx);  // 0043D4F0 push ebx
    Push(c, c.esi);  // 0043D4F1 push esi
    Push(c, c.edi);  // 0043D4F2 push edi
    c.edi = R32(c.esp + 0x10u);  // 0043D4F3 mov edi, [esp+0x10]
    Push(c, 0x6730AE8u);  // 0043D4F7 push 0x6730AE8
    Push(c, c.edi);  // 0043D4FC push edi
    CallAt(c, R32(0x922188u), 0x0043D503);  // 0043D4FD call [0x00922188]
    Push(c, 0x318562C7u);  // 0043D503 push 0x318562C7
    Push(c, c.edi);  // 0043D508 push edi
    CallAt(c, R32(0x922188u), 0x0043D50F);  // 0043D509 call [0x00922188]
    c.esp = c.esp + 0xCu;  // 0043D50F add esp, 0x0C
    c.eax = c.esp;  // 0043D512 mov eax, esp
    c.esi = c.esp + 0x14u;  // 0043D514 lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 0043D518 mov [eax], edi
    CallAt(c, 0x00422FD0, 0x0043D51F);  // 0043D51A call 0x00422FD0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0043D51F mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0043D521 add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_0043D564;  // 0043D526 jnz 0x0043D564
    Push(c, c.edi);  // 0043D528 push edi
    CallAt(c, 0x0011DB20, 0x0043D52E);  // 0043D529 call 0x0011DB20
    c.esi = c.eax;  // 0043D52E mov esi, eax
    c.esp = c.esp + 0x4u;  // 0043D530 add esp, 0x04
    if (c.esi == 0) {  // 0043D535 jnz 0x0043D53C
        c.esi = 0x922E94u;  // 0043D537 mov esi, 0x922E94
    }
    Push(c, 0xB74E4E8u);  // 0043D53C push 0xB74E4E8
    c.ecx = c.esi;  // 0043D541 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0043D548);  // 0043D543 call 0x0011DB70
    if (c.eax == 0) {  // 0043D54A jnz 0x0043D55E
        c.eax = R32(0x922EC0u);  // 0043D54C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0043D551 push eax
        Push(c, 0xB74E4E8u);  // 0043D552 push 0xB74E4E8
        c.ecx = c.esi;  // 0043D557 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0043D55E);  // 0043D559 call 0x0011EA10
    }
    W32(c.eax, 0x1u);  // 0043D55E mov dword ptr [eax], 0x01
loc_0043D564:
    Push(c, c.edi);  // 0043D564 push edi
    CallAt(c, 0x0011DB20, 0x0043D56A);  // 0043D565 call 0x0011DB20
    c.esi = c.eax;  // 0043D56A mov esi, eax
    c.esp = c.esp + 0x4u;  // 0043D56C add esp, 0x04
    if (c.esi == 0) {  // 0043D571 jnz 0x0043D578
        c.esi = 0x922E94u;  // 0043D573 mov esi, 0x922E94
    }
    Push(c, 0xB74E4E8u);  // 0043D578 push 0xB74E4E8
    c.ecx = c.esi;  // 0043D57D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0043D584);  // 0043D57F call 0x0011DB70
    if (c.eax == 0) {  // 0043D586 jnz 0x0043D59A
        c.eax = R32(0x922EC0u);  // 0043D588 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0043D58D push eax
        Push(c, 0xB74E4E8u);  // 0043D58E push 0xB74E4E8
        c.ecx = c.esi;  // 0043D593 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0043D59A);  // 0043D595 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) {  // 0043D59D jnz 0x0043D5AE
        Push(c, 0x3E800000u);  // 0043D59F push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x0043D5A9);  // 0043D5A4 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0043D5A9 add esp, 0x04
        goto loc_0043D564;  // 0043D5AC jmp 0x0043D564
    }
    Push(c, c.ecx);  // 0043D5AE push ecx
    c.eax = c.esp;  // 0043D5AF mov eax, esp
    c.esi = c.esp + 0x14u;  // 0043D5B1 lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 0043D5B5 mov [eax], edi
    CallAt(c, 0x00432D30, 0x0043D5BC);  // 0043D5B7 call 0x00432D30
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0043D5BC mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0043D5BE add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0043D720;  // 0043D5C3 jz 0x0043D720
    Push(c, c.edi);  // 0043D5C9 push edi
    CallAt(c, 0x0011DB20, 0x0043D5CF);  // 0043D5CA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0043D5CF add esp, 0x04
    if (c.eax == 0) {  // 0043D5D4 jnz 0x0043D5DB
        c.eax = 0x922E94u;  // 0043D5D6 mov eax, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 0043D5DB push 0xFE9BB316
    c.ecx = c.eax;  // 0043D5E0 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0043D5E7);  // 0043D5E2 call 0x0045CD50
    if (int32_t(R32(c.eax + 0x8u)) < int32_t(0x1u)) goto loc_0043D720;  // 0043D5EB jl 0x0043D720
    Push(c, c.edi);  // 0043D5F1 push edi
    CallAt(c, 0x0011DB20, 0x0043D5F7);  // 0043D5F2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0043D5F7 add esp, 0x04
    if (c.eax == 0) {  // 0043D5FC jnz 0x0043D603
        c.eax = 0x922E94u;  // 0043D5FE mov eax, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 0043D603 push 0xFE9BB316
    c.ecx = c.eax;  // 0043D608 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0043D60F);  // 0043D60A call 0x0045CD50
    Push(c, c.eax);  // 0043D60F push eax
    CallAt(c, 0x001A95E0, 0x0043D615);  // 0043D610 call 0x001A95E0
    c.esp = c.esp + 0x4u;  // 0043D615 add esp, 0x04
    c.ebx = 0u;  // 0043D618 xor ebx, ebx
    c.ebx = c.ebx;  // 0043D61A lea ebx, [ebx]
loc_0043D620:
    Push(c, c.edi);  // 0043D620 push edi
    CallAt(c, 0x0011DB20, 0x0043D626);  // 0043D621 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0043D626 add esp, 0x04
    if (c.eax == 0) {  // 0043D62B jnz 0x0043D632
        c.eax = 0x922E94u;  // 0043D62D mov eax, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 0043D632 push 0xFE9BB316
    c.ecx = c.eax;  // 0043D637 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0043D63E);  // 0043D639 call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 0043D63E mov eax, [eax+0x08]
    c.ecx = 0u;  // 0043D641 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0043D645 setl cl
    c.eax = c.ecx;  // 0043D648 mov eax, ecx
    if (c.eax == 0) goto loc_0043D564;  // 0043D64C jz 0x0043D564
    c.edx = c.esp + 0x18u;  // 0043D652 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0043D656 push edx
    c.eax = c.esp + 0x18u;  // 0043D657 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0043D65B push eax
    Push(c, c.edi);  // 0043D65C push edi
    CallAt(c, 0x0011DB20, 0x0043D662);  // 0043D65D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0043D662 add esp, 0x04
    if (c.eax == 0) {  // 0043D667 jnz 0x0043D66E
        c.eax = 0x922E94u;  // 0043D669 mov eax, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 0043D66E push 0xFE9BB316
    c.ecx = c.eax;  // 0043D673 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0043D67A);  // 0043D675 call 0x0045CD50
    c.esi = c.eax;  // 0043D67A mov esi, eax
    if (c.ebx < R32(c.esi + 0x8u)) {  // 0043D67F jnb 0x0043D688
        c.ecx = R32(c.esi);  // 0043D681 mov ecx, [esi]
        c.eax = c.ecx + c.ebx * 4;  // 0043D683 lea eax, [ecx+ebx*4]
        goto loc_0043D69C;  // 0043D686 jmp 0x0043D69C
    }
    c.eax = c.ebx + 0x1u;  // 0043D688 lea eax, [ebx+0x01]
    c.edx = c.eax + 0x3u;  // 0043D68B lea edx, [eax+0x03]
    Push(c, c.edx);  // 0043D68E push edx
    Push(c, c.eax);  // 0043D68F push eax
    c.ecx = c.esi;  // 0043D690 mov ecx, esi
    CallAt(c, 0x00015A90, 0x0043D697);  // 0043D692 call 0x00015A90
    c.eax = R32(c.esi);  // 0043D697 mov eax, [esi]
    c.eax = c.eax + c.ebx * 4;  // 0043D699 lea eax, [eax+ebx*4]
loc_0043D69C:
    Push(c, c.eax);  // 0043D69C push eax
    Push(c, c.ecx);  // 0043D69D push ecx
    c.eax = c.esp;  // 0043D69E mov eax, esp
    Push(c, 0x432C90u);  // 0043D6A0 push 0x432C90
    Push(c, 0x0u);  // 0043D6A5 push 0x00
    Push(c, 0x0u);  // 0043D6A7 push 0x00
    Push(c, 0x0u);  // 0043D6A9 push 0x00
    Push(c, 0x0u);  // 0043D6AB push 0x00
    W32(c.eax, c.edi);  // 0043D6AD mov [eax], edi
    CallAt(c, 0x0045A850, 0x0043D6B4);  // 0043D6AF call 0x0045A850
    c.esp = c.esp + 0x24u;  // 0043D6B4 add esp, 0x24
    c.eax = 0xF931A702u;  // 0043D6B7 mov eax, 0xF931A702
    Push(c, c.eax);  // 0043D6BC push eax
    Push(c, c.ecx);  // 0043D6BD push ecx
    c.eax = c.esp;  // 0043D6BE mov eax, esp
    W32(c.eax, c.edi);  // 0043D6C0 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0043D6C7);  // 0043D6C2 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0043D6C7 add esp, 0x08
    c.ebx = c.ebx;  // 0043D6CA lea ebx, [ebx]
loc_0043D6D0:
    Push(c, c.edi);  // 0043D6D0 push edi
    CallAt(c, 0x0011DB20, 0x0043D6D6);  // 0043D6D1 call 0x0011DB20
    c.esi = c.eax;  // 0043D6D6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0043D6D8 add esp, 0x04
    if (c.esi == 0) {  // 0043D6DD jnz 0x0043D6E4
        c.esi = 0x922E94u;  // 0043D6DF mov esi, 0x922E94
    }
    Push(c, 0xB74E4E8u);  // 0043D6E4 push 0xB74E4E8
    c.ecx = c.esi;  // 0043D6E9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0043D6F0);  // 0043D6EB call 0x0011DB70
    if (c.eax == 0) {  // 0043D6F2 jnz 0x0043D706
        c.eax = R32(0x922EC0u);  // 0043D6F4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0043D6F9 push eax
        Push(c, 0xB74E4E8u);  // 0043D6FA push 0xB74E4E8
        c.ecx = c.esi;  // 0043D6FF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0043D706);  // 0043D701 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) {  // 0043D709 jnz 0x0043D71A
        Push(c, 0x3E800000u);  // 0043D70B push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x0043D715);  // 0043D710 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0043D715 add esp, 0x04
        goto loc_0043D6D0;  // 0043D718 jmp 0x0043D6D0
    }
    c.ebx = c.ebx + 1u;  // 0043D71A inc ebx
    goto loc_0043D620;  // 0043D71B jmp 0x0043D620
loc_0043D720:
    c.edi = Pop(c);  // 0043D720 pop edi
    c.esi = Pop(c);  // 0043D721 pop esi
    c.ebx = Pop(c);  // 0043D722 pop ebx
    return Ret(c);  // 0043D723 ret
}

// BroLvl_prologue_QueueNotify_SpawnGroup_437A90_event1_aa_1 (0043DD40): calls the script interface's Scr_QueueNotify, BroLvl_prologue_SpawnGroup_437A90 ("event1_aa_1"), BroLvl_prologue_SpawnGroup_437A90 ("event1_aa_2"), BroLvl_prologue_SpawnGroup_437A90 ("event1_jeep1"), BroLvl_prologue_SpawnGroup_437A90 ("event1_dozerpanzer"), BroLvl_prologue_SpawnGroup_437A90 ("event1_truck1"), the script interface's GScr_ZoneClearField34, BroLvl_prologue_SpawnGroup_437A90 ("event1_barn_dude"), BroLvl_prologue_SpawnGroup_437A90 ("event1_panzer1_dudes"), BroLvl_prologue_SpawnGroup_437A90 ("event1_sherman_attack"), BroLvl_prologue_SpawnGroup_437A90 ("event1_drones3a_start"), BroLvl_prologue_SpawnGroup_437A90 ("event1_sherman3a_start") (notify hash 0x4D5785FD)
void BroLvl_prologue_QueueNotify_SpawnGroup_437A90_event1_aa_1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0043DD40 push ecx
    c.eax = R32(0x921CBCu);  // 0043DD41 mov eax, [0x00921CBC]
    ua = c.eax;
    Push(c, c.esi);  // 0043DD48 push esi
    if (ua != 0) {  // 0043DD49 jz 0x0043DD50
        c.eax = c.eax + 0x4u;  // 0043DD4B add eax, 0x04
        goto loc_0043DD52;  // 0043DD4E jmp 0x0043DD52
    }
    c.eax = 0u;  // 0043DD50 xor eax, eax
loc_0043DD52:
    c.eax = R32(c.eax);  // 0043DD52 mov eax, [eax]
    Push(c, 0x4D5785FDu);  // 0043DD54 push 0x4D5785FD
    Push(c, c.eax);  // 0043DD59 push eax
    CallAt(c, R32(0x9221A4u), 0x0043DD60);  // 0043DD5A call [0x009221A4]
    c.eax = R32(0x921CBCu);  // 0043DD60 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043DD65 add esp, 0x08
    if (c.eax != 0) {  // 0043DD6A jz 0x0043DD71
        c.esi = c.eax + 0x4u;  // 0043DD6C lea esi, [eax+0x04]
        goto loc_0043DD73;  // 0043DD6F jmp 0x0043DD73
    }
    c.esi = 0u;  // 0043DD71 xor esi, esi
loc_0043DD73:
    Push(c, c.ecx);  // 0043DD73 push ecx
    c.ecx = c.esp;  // 0043DD74 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043DD76 mov [esp+0x08], esp
    Push(c, 0x7F65D8u);  // 0043DD7A push 0x7F65D8
    CallAt(c, 0x0011EB50, 0x0043DD84);  // 0043DD7F call 0x0011EB50
    Push(c, c.ecx);  // 0043DD84 push ecx
    c.ecx = R32(c.esi);  // 0043DD85 mov ecx, [esi]
    c.eax = c.esp;  // 0043DD87 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043DD89 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043DD8D mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043DD94);  // 0043DD8F call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043DD94 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043DD99 add esp, 0x08
    if (c.eax != 0) {  // 0043DD9E jz 0x0043DDA5
        c.esi = c.eax + 0x4u;  // 0043DDA0 lea esi, [eax+0x04]
        goto loc_0043DDA7;  // 0043DDA3 jmp 0x0043DDA7
    }
    c.esi = 0u;  // 0043DDA5 xor esi, esi
loc_0043DDA7:
    Push(c, c.ecx);  // 0043DDA7 push ecx
    c.ecx = c.esp;  // 0043DDA8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043DDAA mov [esp+0x08], esp
    Push(c, 0x7F65C0u);  // 0043DDAE push 0x7F65C0
    CallAt(c, 0x0011EB50, 0x0043DDB8);  // 0043DDB3 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043DDB8 mov edx, [esi]
    Push(c, c.ecx);  // 0043DDBA push ecx
    c.eax = c.esp;  // 0043DDBB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043DDBD mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043DDC1 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043DDC8);  // 0043DDC3 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043DDC8 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043DDCD add esp, 0x08
    if (c.eax != 0) {  // 0043DDD2 jz 0x0043DDD9
        c.esi = c.eax + 0x4u;  // 0043DDD4 lea esi, [eax+0x04]
        goto loc_0043DDDB;  // 0043DDD7 jmp 0x0043DDDB
    }
    c.esi = 0u;  // 0043DDD9 xor esi, esi
loc_0043DDDB:
    Push(c, c.ecx);  // 0043DDDB push ecx
    c.ecx = c.esp;  // 0043DDDC mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043DDDE mov [esp+0x08], esp
    Push(c, 0x7F6608u);  // 0043DDE2 push 0x7F6608
    CallAt(c, 0x0011EB50, 0x0043DDEC);  // 0043DDE7 call 0x0011EB50
    Push(c, c.ecx);  // 0043DDEC push ecx
    c.ecx = R32(c.esi);  // 0043DDED mov ecx, [esi]
    c.eax = c.esp;  // 0043DDEF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043DDF1 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043DDF5 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043DDFC);  // 0043DDF7 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043DDFC mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043DE01 add esp, 0x08
    if (c.eax != 0) {  // 0043DE06 jz 0x0043DE0D
        c.esi = c.eax + 0x4u;  // 0043DE08 lea esi, [eax+0x04]
        goto loc_0043DE0F;  // 0043DE0B jmp 0x0043DE0F
    }
    c.esi = 0u;  // 0043DE0D xor esi, esi
loc_0043DE0F:
    Push(c, c.ecx);  // 0043DE0F push ecx
    c.ecx = c.esp;  // 0043DE10 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043DE12 mov [esp+0x08], esp
    Push(c, 0x7F7338u);  // 0043DE16 push 0x7F7338
    CallAt(c, 0x0011EB50, 0x0043DE20);  // 0043DE1B call 0x0011EB50
    c.edx = R32(c.esi);  // 0043DE20 mov edx, [esi]
    Push(c, c.ecx);  // 0043DE22 push ecx
    c.eax = c.esp;  // 0043DE23 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043DE25 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043DE29 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043DE30);  // 0043DE2B call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043DE30 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043DE35 add esp, 0x08
    if (c.eax != 0) {  // 0043DE3A jz 0x0043DE41
        c.esi = c.eax + 0x4u;  // 0043DE3C lea esi, [eax+0x04]
        goto loc_0043DE43;  // 0043DE3F jmp 0x0043DE43
    }
    c.esi = 0u;  // 0043DE41 xor esi, esi
loc_0043DE43:
    Push(c, c.ecx);  // 0043DE43 push ecx
    c.ecx = c.esp;  // 0043DE44 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043DE46 mov [esp+0x08], esp
    Push(c, 0x7F658Cu);  // 0043DE4A push 0x7F658C
    CallAt(c, 0x0011EB50, 0x0043DE54);  // 0043DE4F call 0x0011EB50
    Push(c, c.ecx);  // 0043DE54 push ecx
    c.ecx = R32(c.esi);  // 0043DE55 mov ecx, [esi]
    c.eax = c.esp;  // 0043DE57 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043DE59 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043DE5D mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043DE64);  // 0043DE5F call 0x00437A90
    c.edx = R32(0x921CBCu);  // 0043DE64 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x894u);  // 0043DE6A mov eax, [edx+0x894]
    Push(c, c.eax);  // 0043DE70 push eax
    CallAt(c, R32(0x9224A8u), 0x0043DE77);  // 0043DE71 call [0x009224A8]
    c.eax = R32(0x921CBCu);  // 0043DE77 mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 0043DE7C add esp, 0x0C
    if (c.eax != 0) {  // 0043DE81 jz 0x0043DE88
        c.esi = c.eax + 0x4u;  // 0043DE83 lea esi, [eax+0x04]
        goto loc_0043DE8A;  // 0043DE86 jmp 0x0043DE8A
    }
    c.esi = 0u;  // 0043DE88 xor esi, esi
loc_0043DE8A:
    Push(c, c.ecx);  // 0043DE8A push ecx
    c.ecx = c.esp;  // 0043DE8B mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043DE8D mov [esp+0x08], esp
    Push(c, 0x7F7324u);  // 0043DE91 push 0x7F7324
    CallAt(c, 0x0011EB50, 0x0043DE9B);  // 0043DE96 call 0x0011EB50
    Push(c, c.ecx);  // 0043DE9B push ecx
    c.ecx = R32(c.esi);  // 0043DE9C mov ecx, [esi]
    c.eax = c.esp;  // 0043DE9E mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043DEA0 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043DEA4 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043DEAB);  // 0043DEA6 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043DEAB mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043DEB0 add esp, 0x08
    if (c.eax != 0) {  // 0043DEB5 jz 0x0043DEBC
        c.esi = c.eax + 0x4u;  // 0043DEB7 lea esi, [eax+0x04]
        goto loc_0043DEBE;  // 0043DEBA jmp 0x0043DEBE
    }
    c.esi = 0u;  // 0043DEBC xor esi, esi
loc_0043DEBE:
    Push(c, c.ecx);  // 0043DEBE push ecx
    c.ecx = c.esp;  // 0043DEBF mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043DEC1 mov [esp+0x08], esp
    Push(c, 0x7F730Cu);  // 0043DEC5 push 0x7F730C
    CallAt(c, 0x0011EB50, 0x0043DECF);  // 0043DECA call 0x0011EB50
    c.edx = R32(c.esi);  // 0043DECF mov edx, [esi]
    Push(c, c.ecx);  // 0043DED1 push ecx
    c.eax = c.esp;  // 0043DED2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043DED4 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043DED8 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043DEDF);  // 0043DEDA call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043DEDF mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043DEE4 add esp, 0x08
    if (c.eax != 0) {  // 0043DEE9 jz 0x0043DEF0
        c.esi = c.eax + 0x4u;  // 0043DEEB lea esi, [eax+0x04]
        goto loc_0043DEF2;  // 0043DEEE jmp 0x0043DEF2
    }
    c.esi = 0u;  // 0043DEF0 xor esi, esi
loc_0043DEF2:
    Push(c, c.ecx);  // 0043DEF2 push ecx
    c.ecx = c.esp;  // 0043DEF3 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043DEF5 mov [esp+0x08], esp
    Push(c, 0x7F72F4u);  // 0043DEF9 push 0x7F72F4
    CallAt(c, 0x0011EB50, 0x0043DF03);  // 0043DEFE call 0x0011EB50
    Push(c, c.ecx);  // 0043DF03 push ecx
    c.ecx = R32(c.esi);  // 0043DF04 mov ecx, [esi]
    c.eax = c.esp;  // 0043DF06 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043DF08 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043DF0C mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043DF13);  // 0043DF0E call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043DF13 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043DF18 add esp, 0x08
    if (c.eax != 0) {  // 0043DF1D jz 0x0043DF24
        c.esi = c.eax + 0x4u;  // 0043DF1F lea esi, [eax+0x04]
        goto loc_0043DF26;  // 0043DF22 jmp 0x0043DF26
    }
    c.esi = 0u;  // 0043DF24 xor esi, esi
loc_0043DF26:
    Push(c, c.ecx);  // 0043DF26 push ecx
    c.ecx = c.esp;  // 0043DF27 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043DF29 mov [esp+0x08], esp
    Push(c, 0x7F72DCu);  // 0043DF2D push 0x7F72DC
    CallAt(c, 0x0011EB50, 0x0043DF37);  // 0043DF32 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043DF37 mov edx, [esi]
    Push(c, c.ecx);  // 0043DF39 push ecx
    c.eax = c.esp;  // 0043DF3A mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043DF3C mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0043DF40 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043DF47);  // 0043DF42 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0043DF47 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043DF4C add esp, 0x08
    if (c.eax != 0) {  // 0043DF51 jz 0x0043DF58
        c.esi = c.eax + 0x4u;  // 0043DF53 lea esi, [eax+0x04]
        goto loc_0043DF5A;  // 0043DF56 jmp 0x0043DF5A
    }
    c.esi = 0u;  // 0043DF58 xor esi, esi
loc_0043DF5A:
    Push(c, c.ecx);  // 0043DF5A push ecx
    c.ecx = c.esp;  // 0043DF5B mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0043DF5D mov [esp+0x08], esp
    Push(c, 0x7F72C4u);  // 0043DF61 push 0x7F72C4
    CallAt(c, 0x0011EB50, 0x0043DF6B);  // 0043DF66 call 0x0011EB50
    Push(c, c.ecx);  // 0043DF6B push ecx
    c.ecx = R32(c.esi);  // 0043DF6C mov ecx, [esi]
    c.eax = c.esp;  // 0043DF6E mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0043DF70 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0043DF74 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0043DF7B);  // 0043DF76 call 0x00437A90
    c.esp = c.esp + 0x8u;  // 0043DF7B add esp, 0x08
    c.esi = Pop(c);  // 0043DF7E pop esi
    c.ecx = Pop(c);  // 0043DF7F pop ecx
    return Ret(c);  // 0043DF80 ret
}

// BroLvl_prologue_Event3Chains (0043ED70): calls BroLvl_prologue_Call_437DC0, the script interface's GScr_GetNode ("targetname", "event3_chain3"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("event3_mg_nest"), Scr_WaitTill, Scr_StartThread_ent_str_str_i_str_str_PROLOGUE ("event3_axis_group2"), the script interface's GScr_GetEntArray ("event3_chain5"), Scr_WaitTill, BroLvl_prologue_FriendlyChainThink, the script interface's GScr_GetEntArray ("event3_player_in_mortar"), Scr_WaitTill, BroLvl_prologue_FriendlyChainThink, Scr_StartThread_ent_str_PROLOGUE ("event3_axis_group2"); sets to 1 the bytes +0x08, +0x34 of an object it holds (the level object for a notify); threads of BroScr_SpawnerGroupManagerCall_3, BroScr_StopManagerEntsByName_3; in an SEH frame, its script strings released
void BroLvl_prologue_Event3Chains(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0043ED70 push 0xFFFFFFFF
    Push(c, 0x33C9B3u);  // 0043ED72 push 0x33C9B3
    c.eax = R32(c.fs_base);  // 0043ED77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043ED7D push eax
    W32(c.fs_base, c.esp);  // 0043ED7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0043ED85 sub esp, 0x14
    c.edx = R32(0x921CBCu);  // 0043ED88 mov edx, [0x00921CBC]
    W8(c.esp + 0x8u, uint8_t(0x1u));  // 0043ED8E mov byte ptr [esp+0x08], 0x01
    c.ecx = R32(c.esp + 0x8u);  // 0043ED93 mov ecx, [esp+0x08]
    Push(c, c.esi);  // 0043ED97 push esi
    Push(c, c.edi);  // 0043ED98 push edi
    Push(c, c.ecx);  // 0043ED99 push ecx
    c.eax = 0x40C72AF4u;  // 0043ED9A mov eax, 0x40C72AF4
    Push(c, c.eax);  // 0043ED9F push eax
    Push(c, c.ecx);  // 0043EDA0 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0043EDA1 mov [esp+0x1C], esp
    c.ecx = R32(c.edx + 0x848u);  // 0043EDA5 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 0043EDAB mov eax, esp
    W32(c.eax, c.ecx);  // 0043EDAD mov [eax], ecx
    c.edx = R32(0x921CBCu);  // 0043EDAF mov edx, [0x00921CBC]
    Push(c, c.ecx);  // 0043EDB5 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 0043EDB6 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 0043EDBC mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0043EDBE mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0043EDC2 mov [eax], ecx
    CallAt(c, 0x00437DC0, 0x0043EDC9);  // 0043EDC4 call 0x00437DC0
    c.esp = c.esp + 0x10u;  // 0043EDC9 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0043EDCC push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0043EDD1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0043EDDA);  // 0043EDD5 call 0x0011EB50
    Push(c, 0x7F764Cu);  // 0043EDDA push 0x7F764C
    c.ecx = c.esp + 0xCu;  // 0043EDDF lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, 0x0u);  // 0043EDE3 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x0043EDF0);  // 0043EDEB call 0x0011EB50
    Push(c, 0x0u);  // 0043EDF0 push 0x00
    Push(c, 0x0u);  // 0043EDF2 push 0x00
    c.edx = c.esp + 0x14u;  // 0043EDF4 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0043EDF8 push edx
    c.eax = c.esp + 0x14u;  // 0043EDF9 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0043EDFD push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0043EDFE mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221CCu), 0x0043EE09);  // 0043EE03 call [0x009221CC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0043EE09 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0043EE0C add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 0043EE11 mov [esp+0x10], eax
    if (ua == ub) {  // 0043EE15 jnz 0x0043EE1F
        W32(c.esp + 0x10u, 0x0u);  // 0043EE17 mov dword ptr [esp+0x10], 0x00
    }
    c.ecx = c.esp + 0x8u;  // 0043EE1F lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0043EE23 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x0043EE2D);  // 0043EE28 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0043EE2D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.edi);  // 0043EE31 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0043EE3A);  // 0043EE35 call 0x0011D640
    c.edx = R32(0x921CD0u);  // 0043EE3A mov edx, [0x00921CD0]
    c.ecx = c.esp + 0x10u;  // 0043EE40 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0043EE44 push ecx
    Push(c, c.edx);  // 0043EE45 push edx
    CallAt(c, R32(0x922618u), 0x0043EE4C);  // 0043EE46 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0043EE4C add esp, 0x08
    Push(c, 0x7F763Cu);  // 0043EE4F push 0x7F763C
    c.ecx = c.esp + 0x10u;  // 0043EE54 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0043EE5D);  // 0043EE58 call 0x0011EB50
    Push(c, 0x0u);  // 0043EE5D push 0x00
    Push(c, 0x0u);  // 0043EE5F push 0x00
    Push(c, 0x0u);  // 0043EE61 push 0x00
    c.eax = c.esp + 0x18u;  // 0043EE63 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0043EE67 push 0xD786B4C
    Push(c, c.eax);  // 0043EE6C push eax
    W32(c.esp + 0x38u, 0x2u);  // 0043EE6D mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x0043EE7B);  // 0043EE75 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0043EE7B add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0043EE7E lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0043EE82 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 0043EE84 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0043EE8D);  // 0043EE88 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0043EE8D mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0043EE92 push eax
    Push(c, c.ecx);  // 0043EE93 push ecx
    c.eax = c.esp;  // 0043EE94 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0043EE96 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0043EE9A mov [eax], esi
    CallAt(c, 0x0011E570, 0x0043EEA1);  // 0043EE9C call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0043EEA1 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043EEA6 add esp, 0x08
    if (c.eax != 0) {  // 0043EEAB jz 0x0043EEB2
        c.esi = c.eax + 0x4u;  // 0043EEAD lea esi, [eax+0x04]
        goto loc_0043EEB4;  // 0043EEB0 jmp 0x0043EEB4
    }
    c.esi = 0u;  // 0043EEB2 xor esi, esi
loc_0043EEB4:
    Push(c, 0x7F7628u);  // 0043EEB4 push 0x7F7628
    c.ecx = c.esp + 0xCu;  // 0043EEB9 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0043EEC2);  // 0043EEBD call 0x0011EB50
    c.edx = R32(c.esi);  // 0043EEC2 mov edx, [esi]
    Push(c, 0x922E90u);  // 0043EEC4 push 0x922E90
    Push(c, 0x922E90u);  // 0043EEC9 push 0x922E90
    c.ecx = c.esp + 0x14u;  // 0043EECE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0043EED2 push ecx
    Push(c, 0x922E90u);  // 0043EED3 push 0x922E90
    Push(c, c.eax);  // 0043EED8 push eax
    Push(c, c.ecx);  // 0043EED9 push ecx
    c.eax = c.esp;  // 0043EEDA mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0043EEDC mov [esp+0x30], esp
    Push(c, 0x159530u);  // 0043EEE0 push 0x159530
    Push(c, 0x0u);  // 0043EEE5 push 0x00
    Push(c, 0x0u);  // 0043EEE7 push 0x00
    Push(c, 0x0u);  // 0043EEE9 push 0x00
    Push(c, 0x0u);  // 0043EEEB push 0x00
    W32(c.esp + 0x50u, 0x3u);  // 0043EEED mov dword ptr [esp+0x50], 0x03
    W32(c.esp + 0x38u, 0x5u);  // 0043EEF5 mov dword ptr [esp+0x38], 0x05
    W32(c.eax, c.edx);  // 0043EEFD mov [eax], edx
    CallAt(c, 0x0045AF50, 0x0043EF04);  // 0043EEFF call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 0043EF04 add esp, 0x2C
    c.ecx = c.esp + 0x8u;  // 0043EF07 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edi);  // 0043EF0B mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0043EF14);  // 0043EF0F call 0x0011D640
    Push(c, 0x7F7618u);  // 0043EF14 push 0x7F7618
    c.ecx = c.esp + 0x10u;  // 0043EF19 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0043EF22);  // 0043EF1D call 0x0011EB50
    Push(c, 0x0u);  // 0043EF22 push 0x00
    Push(c, 0x0u);  // 0043EF24 push 0x00
    Push(c, 0x0u);  // 0043EF26 push 0x00
    c.eax = c.esp + 0x18u;  // 0043EF28 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0043EF2C push 0xD786B4C
    Push(c, c.eax);  // 0043EF31 push eax
    W32(c.esp + 0x38u, 0x4u);  // 0043EF32 mov dword ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221C4u), 0x0043EF40);  // 0043EF3A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0043EF40 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0043EF43 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0043EF47 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 0043EF49 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0043EF52);  // 0043EF4D call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0043EF52 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0043EF57 push eax
    Push(c, c.ecx);  // 0043EF58 push ecx
    c.eax = c.esp;  // 0043EF59 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0043EF5B mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0043EF5F mov [eax], esi
    CallAt(c, 0x0011E570, 0x0043EF66);  // 0043EF61 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0043EF66 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043EF6B add esp, 0x08
    if (c.eax != 0) {  // 0043EF70 jz 0x0043EF77
        c.ecx = c.eax + 0x4u;  // 0043EF72 lea ecx, [eax+0x04]
        goto loc_0043EF79;  // 0043EF75 jmp 0x0043EF79
    }
    c.ecx = 0u;  // 0043EF77 xor ecx, ecx
loc_0043EF79:
    LoadSS(c, 0, R32(0x7F4DDCu));  // 0043EF79 movss xmm0, dword ptr [0x007F4DDC]
    Push(c, c.ecx);  // 0043EF81 push ecx
    c.eax = c.esp;  // 0043EF82 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0043EF84 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0043EF88 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0043EF89 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 0043EF8D mov ecx, [ecx]
    c.eax = c.esp;  // 0043EF8F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0043EF91 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0043EF95 mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x0043EF9C);  // 0043EF97 call 0x0041BE80
    c.esp = c.esp + 0x8u;  // 0043EF9C add esp, 0x08
    Push(c, 0x7F7600u);  // 0043EF9F push 0x7F7600
    c.ecx = c.esp + 0x10u;  // 0043EFA4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0043EFAD);  // 0043EFA8 call 0x0011EB50
    Push(c, 0x0u);  // 0043EFAD push 0x00
    Push(c, 0x0u);  // 0043EFAF push 0x00
    Push(c, 0x0u);  // 0043EFB1 push 0x00
    c.edx = c.esp + 0x18u;  // 0043EFB3 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0043EFB7 push 0xD786B4C
    Push(c, c.edx);  // 0043EFBC push edx
    W32(c.esp + 0x38u, 0x5u);  // 0043EFBD mov dword ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221C4u), 0x0043EFCB);  // 0043EFC5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0043EFCB add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0043EFCE lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0043EFD2 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 0043EFD4 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0043EFDD);  // 0043EFD8 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0043EFDD mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0043EFE2 push eax
    Push(c, c.ecx);  // 0043EFE3 push ecx
    c.eax = c.esp;  // 0043EFE4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0043EFE6 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0043EFEA mov [eax], esi
    CallAt(c, 0x0011E570, 0x0043EFF1);  // 0043EFEC call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0043EFF1 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043EFF6 add esp, 0x08
    if (c.eax != 0) {  // 0043EFFB jz 0x0043F002
        c.ecx = c.eax + 0x4u;  // 0043EFFD lea ecx, [eax+0x04]
        goto loc_0043F004;  // 0043F000 jmp 0x0043F004
    }
    c.ecx = 0u;  // 0043F002 xor ecx, ecx
loc_0043F004:
    LoadSS(c, 0, R32(0x83ED78u));  // 0043F004 movss xmm0, dword ptr [0x0083ED78]
    Push(c, c.ecx);  // 0043F00C push ecx
    c.eax = c.esp;  // 0043F00D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0043F00F mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0043F013 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0043F014 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 0043F018 mov ecx, [ecx]
    c.eax = c.esp;  // 0043F01A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0043F01C mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0043F020 mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x0043F027);  // 0043F022 call 0x0041BE80
    c.esi = R32(0x921CBCu);  // 0043F027 mov esi, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043F02D add esp, 0x08
    if (c.esi != 0) {  // 0043F032 jz 0x0043F039
        c.esi = c.esi + 0x4u;  // 0043F034 add esi, 0x04
        goto loc_0043F03B;  // 0043F037 jmp 0x0043F03B
    }
    c.esi = 0u;  // 0043F039 xor esi, esi
loc_0043F03B:
    Push(c, 0x7F7628u);  // 0043F03B push 0x7F7628
    c.ecx = c.esp + 0x18u;  // 0043F040 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0043F049);  // 0043F044 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043F049 mov edx, [esi]
    Push(c, c.eax);  // 0043F04B push eax
    Push(c, c.ecx);  // 0043F04C push ecx
    c.eax = c.esp;  // 0043F04D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0043F04F mov [esp+0x20], esp
    Push(c, 0x13C0D0u);  // 0043F053 push 0x13C0D0
    Push(c, 0x0u);  // 0043F058 push 0x00
    Push(c, 0x0u);  // 0043F05A push 0x00
    Push(c, 0x0u);  // 0043F05C push 0x00
    Push(c, 0x0u);  // 0043F05E push 0x00
    W32(c.esp + 0x40u, 0x6u);  // 0043F060 mov dword ptr [esp+0x40], 0x06
    W32(c.eax, c.edx);  // 0043F068 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0043F06F);  // 0043F06A call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0043F06F add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0043F072 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 0043F076 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0043F07F);  // 0043F07A call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0043F07F mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0043F083 pop edi
    W32(c.fs_base, c.ecx);  // 0043F084 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0043F08B pop esi
    c.esp = c.esp + 0x20u;  // 0043F08C add esp, 0x20
    return Ret(c);  // 0043F08F ret
}

// BroLvl_prologue_TankTargetsEvent3To4 (00443270): calls Scr_GetEntArray ("event3_sherman2_targets2"), PtrVector_Assign_PROLOGUE_45C270, BroLvl_prologue_AddToKeyArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_GetEntArray ("event4_tiger1"), 0x432A80, the script interface's Scr_QueueNotify, the script interface's ScrEnt_SetHealth, the script interface's ScrEnt_SetScriptNoteworthy ("fake_target"), the script interface's Scr_QueueNotify, 0x432A80, the script interface's Scr_QueueNotify, the script interface's ScrEnt_GetOrigin, the script interface's GScr_DoDamage, Scr_Free (notify hashes 0xFFFFFFFF, 0xF19B8DDA, 0x7CFBE451, 0xC602EC50, 0x461C4000); sets to 1 the byte +0x4C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_TankTargetsEvent3To4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00443270 push 0xFFFFFFFF
    Push(c, 0x33CC4Fu);  // 00443272 push 0x33CC4F
    c.eax = R32(c.fs_base);  // 00443277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0044327D push eax
    W32(c.fs_base, c.esp);  // 0044327E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00443285 sub esp, 0x28
    Push(c, c.ebx);  // 00443288 push ebx
    c.ebx = 0u;  // 00443289 xor ebx, ebx
    Push(c, c.esi);  // 0044328B push esi
    Push(c, c.edi);  // 0044328C push edi
    W32(c.esp + 0x10u, c.ebx);  // 0044328D mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00443291 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00443295 mov [esp+0x18], ebx
    Push(c, 0x7F7964u);  // 00443299 push 0x7F7964
    c.ecx = c.esp + 0x10u;  // 0044329E lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebx);  // 004432A2 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x004432AB);  // 004432A6 call 0x0011EB50
    Push(c, c.ebx);  // 004432AB push ebx
    c.ecx = c.esp + 0x14u;  // 004432AC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004432B0 push ecx
    c.eax = 0xD786B4Cu;  // 004432B1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004432B6 push eax
    c.edx = c.esp + 0x18u;  // 004432B7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004432BB push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 004432BC mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011F5D0, 0x004432C6);  // 004432C1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004432C6 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004432C9 lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004432CD mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004432D6);  // 004432D1 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 004432D6 sub esp, 0x0C
    c.ecx = c.esp;  // 004432D9 mov ecx, esp
    c.eax = c.esp + 0x1Cu;  // 004432DB lea eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.esp);  // 004432DF mov [esp+0x18], esp
    Push(c, c.eax);  // 004432E3 push eax
    W32(c.ecx, c.ebx);  // 004432E4 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004432E6 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004432E9 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004432F1);  // 004432EC call 0x0045C270
    c.esi = R32(c.esp + 0x54u);  // 004432F1 mov esi, [esp+0x54]
    Push(c, c.ecx);  // 004432F5 push ecx
    c.eax = c.esp;  // 004432F6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004432F8 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004432FC mov [eax], esi
    CallAt(c, 0x0043FBD0, 0x00443303);  // 004432FE call 0x0043FBD0
    LoadSS(c, 0, R32(0x83F1F8u));  // 00443303 movss xmm0, dword ptr [0x0083F1F8]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0044330B movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00443311 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, 0x14u);  // 00443319 push 0x14
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0044331B movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922928u), 0x00443327);  // 00443321 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00443327 add esp, 0x14
    if (c.eax != c.ebx) {  // 0044332C jz 0x0044334E
        c.ecx = R32(c.esp + 0x48u);  // 0044332E mov ecx, [esp+0x48]
        c.edx = R32(c.esp + 0xCu);  // 00443332 mov edx, [esp+0x0C]
        W32(c.eax, 0x7F4A64u);  // 00443336 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x43D4F0u);  // 0044333C mov dword ptr [eax+0x04], 0x43D4F0
        W32(c.eax + 0x8u, c.esi);  // 00443343 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00443346 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00443349 mov [eax+0x10], edx
        goto loc_00443350;  // 0044334C jmp 0x00443350
    }
    c.eax = 0u;  // 0044334E xor eax, eax
loc_00443350:
    Push(c, c.ebx);  // 00443350 push ebx
    Push(c, c.eax);  // 00443351 push eax
    Push(c, c.esi);  // 00443352 push esi
    Push(c, c.ebx);  // 00443353 push ebx
    Push(c, c.ebx);  // 00443354 push ebx
    Push(c, c.ebx);  // 00443355 push ebx
    CallAt(c, R32(0x92216Cu), 0x0044335C);  // 00443356 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0044335C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00443361 add esp, 0x18
    if (c.eax != c.ebx) {  // 00443366 jz 0x0044336D
        c.eax = c.eax + 0x4u;  // 00443368 add eax, 0x04
        goto loc_0044336F;  // 0044336B jmp 0x0044336F
    }
    c.eax = 0u;  // 0044336D xor eax, eax
loc_0044336F:
    c.edi = R32(c.eax);  // 0044336F mov edi, [eax]
    Push(c, 0xCu);  // 00443371 push 0x0C
    CallAt(c, R32(0x922928u), 0x00443379);  // 00443373 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00443379 add esp, 0x04
    if (c.eax != c.ebx) {  // 0044337E jz 0x00443392
        W32(c.eax, 0x7F5BA0u);  // 00443380 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x434E40u);  // 00443386 mov dword ptr [eax+0x04], 0x434E40
        W32(c.eax + 0x8u, c.edi);  // 0044338D mov [eax+0x08], edi
        goto loc_00443394;  // 00443390 jmp 0x00443394
    }
    c.eax = 0u;  // 00443392 xor eax, eax
loc_00443394:
    Push(c, c.ebx);  // 00443394 push ebx
    Push(c, c.eax);  // 00443395 push eax
    Push(c, c.edi);  // 00443396 push edi
    Push(c, c.ebx);  // 00443397 push ebx
    Push(c, c.ebx);  // 00443398 push ebx
    Push(c, c.ebx);  // 00443399 push ebx
    CallAt(c, R32(0x92216Cu), 0x004433A0);  // 0044339A call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 004433A0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 004433A5 add esp, 0x18
    if (c.eax != c.ebx) {  // 004433AA jz 0x004433B1
        c.ecx = c.eax + 0x4u;  // 004433AC lea ecx, [eax+0x04]
        goto loc_004433B3;  // 004433AF jmp 0x004433B3
    }
    c.ecx = 0u;  // 004433B1 xor ecx, ecx
loc_004433B3:
    c.eax = 0x8F80CBB3u;  // 004433B3 mov eax, 0x8F80CBB3
    Push(c, c.eax);  // 004433B8 push eax
    Push(c, c.ecx);  // 004433B9 push ecx
    c.ecx = R32(c.ecx);  // 004433BA mov ecx, [ecx]
    c.eax = c.esp;  // 004433BC mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 004433BE mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 004433C2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004433C9);  // 004433C4 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004433C9 add esp, 0x08
    Push(c, 0x7F6418u);  // 004433CC push 0x7F6418
    c.ecx = c.esp + 0x4Cu;  // 004433D1 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x004433DA);  // 004433D5 call 0x0011EB50
    Push(c, c.ebx);  // 004433DA push ebx
    Push(c, c.ebx);  // 004433DB push ebx
    Push(c, c.ebx);  // 004433DC push ebx
    c.edx = c.esp + 0x54u;  // 004433DD lea edx, [esp+0x54]
    Push(c, 0xD786B4Cu);  // 004433E1 push 0xD786B4C
    Push(c, c.edx);  // 004433E6 push edx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 004433E7 mov byte ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221C4u), 0x004433F2);  // 004433EC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004433F2 add esp, 0x14
    c.ecx = c.esp + 0x48u;  // 004433F5 lea ecx, [esp+0x48]
    c.edi = c.eax;  // 004433F9 mov edi, eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004433FB mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00443404);  // 004433FF call 0x0011D640
    LoadSS(c, 0, R32(0x922EACu));  // 00443404 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x922EC0u);  // 0044340C mov ecx, [0x00922EC0]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00443412 movss [esp+0x48], xmm0
    c.eax = R32(c.esp + 0x48u);  // 00443418 mov eax, [esp+0x48]
    Push(c, c.eax);  // 0044341C push eax
    Push(c, c.ecx);  // 0044341D push ecx
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 0044341E mov byte ptr [esp+0x14], bl
    c.edx = R32(c.esp + 0x14u);  // 00443422 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00443426 push edx
    Push(c, c.ecx);  // 00443427 push ecx
    c.eax = c.esp;  // 00443428 mov eax, esp
    W32(c.eax, c.edi);  // 0044342A mov [eax], edi
    Push(c, c.ecx);  // 0044342C push ecx
    c.eax = c.esp;  // 0044342D mov eax, esp
    W32(c.eax, c.esi);  // 0044342F mov [eax], esi
    CallAt(c, 0x00432A80, 0x00443436);  // 00443431 call 0x00432A80
    c.eax = R32(0x921CBCu);  // 00443436 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x14u;  // 0044343B add esp, 0x14
    if (c.eax != c.ebx) {  // 00443440 jz 0x00443447
        c.eax = c.eax + 0x4u;  // 00443442 add eax, 0x04
        goto loc_00443449;  // 00443445 jmp 0x00443449
    }
    c.eax = 0u;  // 00443447 xor eax, eax
loc_00443449:
    c.eax = R32(c.eax);  // 00443449 mov eax, [eax]
    Push(c, 0xF19B8DDAu);  // 0044344B push 0xF19B8DDA
    Push(c, c.eax);  // 00443450 push eax
    CallAt(c, R32(0x9221A4u), 0x00443457);  // 00443451 call [0x009221A4]
    Push(c, 0x2BCu);  // 00443457 push 0x2BC
    Push(c, c.esi);  // 0044345C push esi
    CallAt(c, R32(0x922B94u), 0x00443463);  // 0044345D call [0x00922B94]
    c.esp = c.esp + 0x10u;  // 00443463 add esp, 0x10
    Push(c, 0x7F7958u);  // 00443466 push 0x7F7958
    c.ecx = c.esp + 0x4Cu;  // 0044346B lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x00443474);  // 0044346F call 0x0011EB50
    Push(c, c.ecx);  // 00443474 push ecx
    c.eax = c.esp + 0x4Cu;  // 00443475 lea eax, [esp+0x4C]
    c.ecx = c.esp;  // 00443479 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0044347B mov [esp+0x10], esp
    Push(c, c.eax);  // 0044347F push eax
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 00443480 mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011D5E0, 0x0044348A);  // 00443485 call 0x0011D5E0
    Push(c, c.esi);  // 0044348A push esi
    CallAt(c, R32(0x922C2Cu), 0x00443491);  // 0044348B call [0x00922C2C]
    c.esp = c.esp + 0x8u;  // 00443491 add esp, 0x08
    c.ecx = c.esp + 0x48u;  // 00443494 lea ecx, [esp+0x48]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00443498 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004434A1);  // 0044349C call 0x0011D640
    Push(c, 0x7CFBE451u);  // 004434A1 push 0x7CFBE451
    Push(c, c.esi);  // 004434A6 push esi
    CallAt(c, R32(0x9221A4u), 0x004434AD);  // 004434A7 call [0x009221A4]
    LoadSS(c, 0, R32(0x922EACu));  // 004434AD movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(0x922EC0u);  // 004434B5 mov edx, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 004434BB add esp, 0x08
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004434BE movss [esp+0x48], xmm0
    c.ecx = R32(c.esp + 0x48u);  // 004434C4 mov ecx, [esp+0x48]
    Push(c, c.ecx);  // 004434C8 push ecx
    Push(c, c.edx);  // 004434C9 push edx
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 004434CA mov byte ptr [esp+0x14], bl
    c.eax = R32(c.esp + 0x14u);  // 004434CE mov eax, [esp+0x14]
    Push(c, c.eax);  // 004434D2 push eax
    Push(c, c.ecx);  // 004434D3 push ecx
    c.eax = c.esp;  // 004434D4 mov eax, esp
    W32(c.eax, c.esi);  // 004434D6 mov [eax], esi
    Push(c, c.ecx);  // 004434D8 push ecx
    c.eax = c.esp;  // 004434D9 mov eax, esp
    W32(c.eax, c.edi);  // 004434DB mov [eax], edi
    CallAt(c, 0x00432A80, 0x004434E2);  // 004434DD call 0x00432A80
    c.eax = R32(0x921CBCu);  // 004434E2 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x14u;  // 004434E7 add esp, 0x14
    if (c.eax != c.ebx) {  // 004434EC jz 0x004434F3
        c.eax = c.eax + 0x4u;  // 004434EE add eax, 0x04
        goto loc_004434F5;  // 004434F1 jmp 0x004434F5
    }
    c.eax = 0u;  // 004434F3 xor eax, eax
loc_004434F5:
    c.eax = R32(c.eax);  // 004434F5 mov eax, [eax]
    Push(c, 0xC602EC50u);  // 004434F7 push 0xC602EC50
    Push(c, c.eax);  // 004434FC push eax
    CallAt(c, R32(0x9221A4u), 0x00443503);  // 004434FD call [0x009221A4]
    c.ecx = c.esp + 0x30u;  // 00443503 lea ecx, [esp+0x30]
    Push(c, c.esi);  // 00443507 push esi
    Push(c, c.ecx);  // 00443508 push ecx
    CallAt(c, R32(0x922B20u), 0x0044350F);  // 00443509 call [0x00922B20]
    c.edx = R32(c.eax);  // 0044350F mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 00443511 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00443515 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 00443518 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0044351C mov edx, [eax+0x08]
    c.eax = c.esp + 0x2Cu;  // 0044351F lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00443523 push eax
    Push(c, 0x461C4000u);  // 00443524 push 0x461C4000
    Push(c, c.esi);  // 00443529 push esi
    W32(c.esp + 0x40u, c.edx);  // 0044352A mov [esp+0x40], edx
    CallAt(c, R32(0x922558u), 0x00443534);  // 0044352E call [0x00922558]
    c.eax = R32(c.esp + 0x2Cu);  // 00443534 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x1Cu;  // 00443538 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0044353D mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 00443545 jz 0x00443550
        Push(c, c.eax);  // 00443547 push eax
        CallAt(c, 0x002F5E10, 0x0044354D);  // 00443548 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0044354D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 00443550 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 00443554 pop edi
    c.esi = Pop(c);  // 00443555 pop esi
    W32(c.fs_base, c.ecx);  // 00443556 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0044355D pop ebx
    c.esp = c.esp + 0x34u;  // 0044355E add esp, 0x34
    return Ret(c);  // 00443561 ret
}

// BroLvl_prologue_ScrIface_Alloc_CreateThread_event5_axis_group1_ai (00448FB0): calls 0x42F180 ("event5_axis_group1_ai"), 0x437750, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_PROLOGUE ("PRO_E05LAC_BLO_Wegotsomeb"), Scr_WaitTill, Scr_Wait, BroLvl_prologue_FriendlyChainThink, BroLvl_prologue_Event5PopSmoke, the script interface's GScr_SetCvar ("r_zfar"), BroLvl_prologue_Event5Bombers, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_prologue_ScrIface_Alloc_CreateThread_event5_axis_group1_ai(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00448FB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00448FB6 push 0xFFFFFFFF
    Push(c, 0x33D06Eu);  // 00448FB8 push 0x33D06E
    Push(c, c.eax);  // 00448FBD push eax
    c.eax = R32(0x921CBCu);  // 00448FBE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 00448FC3 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x844u);  // 00448FCA mov ecx, [eax+0x844]
    c.esp = c.esp - 0x20u;  // 00448FD0 sub esp, 0x20
    ua = c.ecx; ub = 0xCD5336B5u;
    Push(c, c.ebx);  // 00448FD9 push ebx
    Push(c, c.esi);  // 00448FDA push esi
    if (ua != ub) {  // 00448FDB jz 0x00449037
        Push(c, c.ecx);  // 00448FDD push ecx
        W32(c.esp + 0xCu, c.esp);  // 00448FDE mov [esp+0x0C], esp
        c.esi = c.eax + 0x4u;  // 00448FE2 lea esi, [eax+0x04]
        c.eax = c.esp;  // 00448FE5 mov eax, esp
        Push(c, c.ecx);  // 00448FE7 push ecx
        c.ecx = c.esp;  // 00448FE8 mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 00448FEA mov [esp+0x10], esp
        Push(c, 0x922E90u);  // 00448FEE push 0x922E90
        W32(c.eax, 0x0u);  // 00448FF3 mov dword ptr [eax], 0x00
        CallAt(c, 0x0011D5E0, 0x00448FFE);  // 00448FF9 call 0x0011D5E0
        Push(c, c.ecx);  // 00448FFE push ecx
        c.ecx = c.esp;  // 00448FFF mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00449001 mov [esp+0x18], esp
        Push(c, 0x7F7ECCu);  // 00449005 push 0x7F7ECC
        W32(c.esp + 0x40u, 0x0u);  // 0044900A mov dword ptr [esp+0x40], 0x00
        CallAt(c, 0x0011EB50, 0x00449017);  // 00449012 call 0x0011EB50
        Push(c, c.ecx);  // 00449017 push ecx
        c.ecx = R32(c.esi);  // 00449018 mov ecx, [esi]
        c.eax = c.esp;  // 0044901A mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0044901C mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 00449020 mov [eax], ecx
        W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00449022 mov dword ptr [esp+0x40], 0xFFFFFFFF
        CallAt(c, 0x0042F180, 0x0044902F);  // 0044902A call 0x0042F180
        c.eax = R32(0x921CBCu);  // 0044902F mov eax, [0x00921CBC]
        c.esp = c.esp + 0x10u;  // 00449034 add esp, 0x10
    }
    if (c.eax != 0) {  // 00449039 jz 0x00449040
        c.esi = c.eax + 0x4u;  // 0044903B lea esi, [eax+0x04]
        goto loc_00449042;  // 0044903E jmp 0x00449042
    }
    c.esi = 0u;  // 00449040 xor esi, esi
loc_00449042:
    LoadSS(c, 0, R32(0x7F7D9Cu));  // 00449042 movss xmm0, dword ptr [0x007F7D9C]
    LoadSS(c, 1, R32(0x83EC74u));  // 0044904A movss xmm1, dword ptr [0x0083EC74]
    c.esp = c.esp - 0xCu;  // 00449052 sub esp, 0x0C
    c.edx = c.esp;  // 00449055 mov edx, esp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00449057 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83ECF4u));  // 0044905D movss xmm0, dword ptr [0x0083ECF4]
    c.eax = R32(c.esp + 0x1Cu);  // 00449065 mov eax, [esp+0x1C]
    W32(c.edx, c.eax);  // 00449069 mov [edx], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0044906B movss [esp+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 00449071 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x20u);  // 00449074 mov ecx, [esp+0x20]
    W32(c.edx + 0x4u, c.ecx);  // 00449078 mov [edx+0x04], ecx
    c.esp = c.esp - 0xCu;  // 0044907B sub esp, 0x0C
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0044907E movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 00449084 mov eax, [esp+0x30]
    W32(c.edx + 0x8u, c.eax);  // 00449088 mov [edx+0x08], eax
    c.ecx = c.esp;  // 0044908B mov ecx, esp
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0044908D movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(0x83EB7Cu));  // 00449093 movss xmm1, dword ptr [0x0083EB7C]
    c.edx = R32(c.esp + 0x34u);  // 0044909B mov edx, [esp+0x34]
    W32(c.ecx, c.edx);  // 0044909F mov [ecx], edx
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 004490A1 movss [esp+0x38], xmm1
    c.eax = R32(c.esp + 0x38u);  // 004490A7 mov eax, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 004490AB mov [ecx+0x04], eax
    c.eax = R32(0x922EC4u);  // 004490AE mov eax, [0x00922EC4]
    c.esp = c.esp - 0xCu;  // 004490B3 sub esp, 0x0C
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004490B6 movss [esp+0x48], xmm0
    c.edx = R32(c.esp + 0x48u);  // 004490BC mov edx, [esp+0x48]
    W32(c.ecx + 0x8u, c.edx);  // 004490C0 mov [ecx+0x08], edx
    c.ecx = R32(0x922EC8u);  // 004490C3 mov ecx, [0x00922EC8]
    c.edx = R32(0x922ECCu);  // 004490C9 mov edx, [0x00922ECC]
    c.ebx = c.esp;  // 004490CF mov ebx, esp
    W32(c.ebx, c.eax);  // 004490D1 mov [ebx], eax
    W32(c.ebx + 0x4u, c.ecx);  // 004490D3 mov [ebx+0x04], ecx
    W32(c.ebx + 0x8u, c.edx);  // 004490D6 mov [ebx+0x08], edx
    c.esp = c.esp - 0xCu;  // 004490D9 sub esp, 0x0C
    c.ebx = c.esp;  // 004490DC mov ebx, esp
    W32(c.ebx, c.eax);  // 004490DE mov [ebx], eax
    Push(c, c.ecx);  // 004490E0 push ecx
    W32(c.ebx + 0x4u, c.ecx);  // 004490E1 mov [ebx+0x04], ecx
    c.ecx = R32(0x922E84u);  // 004490E4 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 004490EA mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004490EC mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 004490F0 mov [eax], ecx
    Push(c, c.ecx);  // 004490F2 push ecx
    W32(c.ebx + 0x8u, c.edx);  // 004490F3 mov [ebx+0x08], edx
    c.edx = R32(c.esi);  // 004490F6 mov edx, [esi]
    c.eax = c.esp;  // 004490F8 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 004490FA mov [esp+0x44], esp
    W32(c.eax, c.edx);  // 004490FE mov [eax], edx
    CallAt(c, 0x00437750, 0x00449105);  // 00449100 call 0x00437750
    c.eax = R32(0x921CBCu);  // 00449105 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x38u;  // 0044910A add esp, 0x38
    if (c.eax != 0) {  // 0044910F jz 0x00449116
        c.eax = c.eax + 0x4u;  // 00449111 add eax, 0x04
        goto loc_00449118;  // 00449114 jmp 0x00449118
    }
    c.eax = 0u;  // 00449116 xor eax, eax
loc_00449118:
    c.esi = R32(c.eax);  // 00449118 mov esi, [eax]
    Push(c, 0xCu);  // 0044911A push 0x0C
    CallAt(c, R32(0x922928u), 0x00449122);  // 0044911C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00449122 add esp, 0x04
    if (c.eax != 0) {  // 00449127 jz 0x0044913B
        W32(c.eax, 0x7F5BA0u);  // 00449129 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x447290u);  // 0044912F mov dword ptr [eax+0x04], 0x447290
        W32(c.eax + 0x8u, c.esi);  // 00449136 mov [eax+0x08], esi
        goto loc_0044913D;  // 00449139 jmp 0x0044913D
    }
    c.eax = 0u;  // 0044913B xor eax, eax
loc_0044913D:
    Push(c, 0x0u);  // 0044913D push 0x00
    Push(c, c.eax);  // 0044913F push eax
    Push(c, c.esi);  // 00449140 push esi
    Push(c, 0x0u);  // 00449141 push 0x00
    Push(c, 0x0u);  // 00449143 push 0x00
    Push(c, 0x0u);  // 00449145 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044914D);  // 00449147 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0044914D add esp, 0x18
    Push(c, 0x7F7EB0u);  // 00449150 push 0x7F7EB0
    c.ecx = c.esp + 0xCu;  // 00449155 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0044915E);  // 00449159 call 0x0011EB50
    Push(c, c.eax);  // 0044915E push eax
    Push(c, c.ecx);  // 0044915F push ecx
    c.ecx = R32(0x921CBCu);  // 00449160 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 00449166 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 0044916C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0044916E mov [esp+0x14], esp
    Push(c, 0x425640u);  // 00449172 push 0x425640
    Push(c, 0x0u);  // 00449177 push 0x00
    Push(c, 0x0u);  // 00449179 push 0x00
    Push(c, 0x0u);  // 0044917B push 0x00
    Push(c, 0x0u);  // 0044917D push 0x00
    W32(c.esp + 0x4Cu, 0x1u);  // 0044917F mov dword ptr [esp+0x4C], 0x01
    W32(c.eax, c.edx);  // 00449187 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0044918E);  // 00449189 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0044918E add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 00449191 lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00449195 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004491A2);  // 0044919D call 0x0011D640
    c.eax = 0x32304Cu;  // 004491A2 mov eax, 0x32304C
    Push(c, c.eax);  // 004491A7 push eax
    Push(c, c.ecx);  // 004491A8 push ecx
    c.ecx = R32(0x921CBCu);  // 004491A9 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x840u);  // 004491AF mov edx, [ecx+0x840]
    c.eax = c.esp;  // 004491B5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004491B7 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 004491BB mov [eax], edx
    CallAt(c, 0x0011E570, 0x004491C2);  // 004491BD call 0x0011E570
    Push(c, 0x40400000u);  // 004491C2 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004491CC);  // 004491C7 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 004491CC mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 004491D1 add esp, 0x0C
    if (c.eax != 0) {  // 004491D6 jz 0x004491DD
        c.ecx = c.eax + 0x4u;  // 004491D8 lea ecx, [eax+0x04]
        goto loc_004491DF;  // 004491DB jmp 0x004491DF
    }
    c.ecx = 0u;  // 004491DD xor ecx, ecx
loc_004491DF:
    LoadSS(c, 0, R32(0x83F294u));  // 004491DF movss xmm0, dword ptr [0x0083F294]
    Push(c, c.ecx);  // 004491E7 push ecx
    c.eax = c.esp;  // 004491E8 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004491EA mov [esp+0x10], esp
    Push(c, c.ecx);  // 004491EE push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 004491EF movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 004491F3 mov ecx, [ecx]
    c.eax = c.esp;  // 004491F5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004491F7 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 004491FB mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x00449202);  // 004491FD call 0x0041BE80
    c.eax = R32(0x921CBCu);  // 00449202 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00449207 add esp, 0x08
    if (c.eax != 0) {  // 0044920C jz 0x00449213
        c.ecx = c.eax + 0x4u;  // 0044920E lea ecx, [eax+0x04]
        goto loc_00449215;  // 00449211 jmp 0x00449215
    }
    c.ecx = 0u;  // 00449213 xor ecx, ecx
loc_00449215:
    c.edx = R32(c.ecx);  // 00449215 mov edx, [ecx]
    Push(c, c.ecx);  // 00449217 push ecx
    c.eax = c.esp;  // 00449218 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0044921A mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 0044921E mov [eax], edx
    CallAt(c, 0x0042E820, 0x00449225);  // 00449220 call 0x0042E820
    Push(c, 0x7F7EA8u);  // 00449225 push 0x7F7EA8
    Push(c, 0x83C34Cu);  // 0044922A push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x00449235);  // 0044922F call [0x009222E4]
    c.eax = R32(0x921CBCu);  // 00449235 mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 0044923A add esp, 0x0C
    if (c.eax != 0) {  // 0044923F jz 0x00449246
        c.ecx = c.eax + 0x4u;  // 00449241 lea ecx, [eax+0x04]
        goto loc_00449248;  // 00449244 jmp 0x00449248
    }
    c.ecx = 0u;  // 00449246 xor ecx, ecx
loc_00449248:
    Push(c, c.ecx);  // 00449248 push ecx
    c.ecx = R32(c.ecx);  // 00449249 mov ecx, [ecx]
    c.eax = c.esp;  // 0044924B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0044924D mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00449251 mov [eax], ecx
    CallAt(c, 0x00444FC0, 0x00449258);  // 00449253 call 0x00444FC0
    c.eax = R32(0x921CBCu);  // 00449258 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 0044925D add esp, 0x04
    if (c.eax != 0) {  // 00449262 jz 0x00449269
        c.eax = c.eax + 0x4u;  // 00449264 add eax, 0x04
        goto loc_0044926B;  // 00449267 jmp 0x0044926B
    }
    c.eax = 0u;  // 00449269 xor eax, eax
loc_0044926B:
    c.esi = R32(c.eax);  // 0044926B mov esi, [eax]
    Push(c, 0xCu);  // 0044926D push 0x0C
    CallAt(c, R32(0x922928u), 0x00449275);  // 0044926F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00449275 add esp, 0x04
    if (c.eax != 0) {  // 0044927A jz 0x0044928E
        W32(c.eax, 0x7F5BA0u);  // 0044927C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x448C40u);  // 00449282 mov dword ptr [eax+0x04], 0x448C40
        W32(c.eax + 0x8u, c.esi);  // 00449289 mov [eax+0x08], esi
        goto loc_00449290;  // 0044928C jmp 0x00449290
    }
    c.eax = 0u;  // 0044928E xor eax, eax
loc_00449290:
    Push(c, 0x0u);  // 00449290 push 0x00
    Push(c, c.eax);  // 00449292 push eax
    Push(c, c.esi);  // 00449293 push esi
    Push(c, 0x0u);  // 00449294 push 0x00
    Push(c, 0x0u);  // 00449296 push 0x00
    Push(c, 0x0u);  // 00449298 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004492A0);  // 0044929A call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 004492A0 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 004492A4 add esp, 0x18
    c.esi = Pop(c);  // 004492A7 pop esi
    W32(c.fs_base, c.ecx);  // 004492A8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004492AF pop ebx
    c.esp = c.esp + 0x2Cu;  // 004492B0 add esp, 0x2C
    return Ret(c);  // 004492B3 ret
}

// BroLvl_prologue_Event2ScaredDude (0044DE30): calls the script interface's GScr_GetEntArray ("event2_scared_dude"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_SetTargetname ("wounded_drone"), the script interface's GScr_UseAnimTree ("prologue_wounded"), HashMap_Index_PROLOGUE_4642B0, the script interface's Scr_RandomInt, the script interface's GScr_SetModel ("c_1stInffallW_Multi2_01"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, the script interface's GScr_SetFlaggedAnimKnobAll, BroScr_HandleNoteTracks; in an SEH frame, its script strings released
void BroLvl_prologue_Event2ScaredDude(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0044DE30 push 0xFFFFFFFF
    Push(c, 0x33D47Eu);  // 0044DE32 push 0x33D47E
    c.eax = R32(c.fs_base);  // 0044DE37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0044DE3D push eax
    W32(c.fs_base, c.esp);  // 0044DE3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0044DE45 sub esp, 0x24
    Push(c, c.ebx);  // 0044DE48 push ebx
    Push(c, c.ebp);  // 0044DE49 push ebp
    Push(c, c.esi);  // 0044DE4A push esi
    Push(c, c.edi);  // 0044DE4B push edi
    Push(c, 0x7F8280u);  // 0044DE4C push 0x7F8280
    c.ecx = c.esp + 0x14u;  // 0044DE51 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0044DE5A);  // 0044DE55 call 0x0011EB50
    Push(c, 0x0u);  // 0044DE5A push 0x00
    Push(c, 0x0u);  // 0044DE5C push 0x00
    Push(c, 0x0u);  // 0044DE5E push 0x00
    c.eax = c.esp + 0x1Cu;  // 0044DE60 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0044DE64 push 0xD786B4C
    Push(c, c.eax);  // 0044DE69 push eax
    W32(c.esp + 0x50u, 0x0u);  // 0044DE6A mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x0044DE78);  // 0044DE72 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0044DE78 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0044DE7B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0044DE7E lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0044DE82 mov edi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 0044DE84 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x0044DE8D);  // 0044DE88 call 0x0011D640
    Push(c, 0x83AB98u);  // 0044DE8D push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0044DE92 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0044DE9B);  // 0044DE96 call 0x0011EB50
    c.ecx = c.esp + 0x28u;  // 0044DE9B lea ecx, [esp+0x28]
    Push(c, c.edi);  // 0044DE9F push edi
    Push(c, c.ecx);  // 0044DEA0 push ecx
    W32(c.esp + 0x44u, 0x1u);  // 0044DEA1 mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x922B20u), 0x0044DEAF);  // 0044DEA9 call [0x00922B20]
    c.edx = R32(c.eax);  // 0044DEAF mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 0044DEB1 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0044DEB5 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0044DEB8 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 0044DEBC mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0044DEBF push 0x00
    c.eax = c.esp + 0x28u;  // 0044DEC1 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0044DEC5 push eax
    c.ecx = c.esp + 0x20u;  // 0044DEC6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0044DECA push ecx
    W32(c.esp + 0x38u, c.edx);  // 0044DECB mov [esp+0x38], edx
    CallAt(c, R32(0x9222F0u), 0x0044DED5);  // 0044DECF call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0044DED5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0044DED8 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0044DEDC mov esi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 0044DEDE mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x0044DEE7);  // 0044DEE2 call 0x0011D640
    c.edx = c.esp + 0x28u;  // 0044DEE7 lea edx, [esp+0x28]
    Push(c, c.edi);  // 0044DEEB push edi
    Push(c, c.edx);  // 0044DEEC push edx
    CallAt(c, R32(0x922BA0u), 0x0044DEF3);  // 0044DEED call [0x00922BA0]
    c.edx = R32(c.eax);  // 0044DEF3 mov edx, [eax]
    Push(c, c.ecx);  // 0044DEF5 push ecx
    c.ecx = c.esp;  // 0044DEF6 mov ecx, esp
    W32(c.ecx, c.edx);  // 0044DEF8 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0044DEFA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0044DEFD mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0044DF00 mov [ecx+0x04], edx
    Push(c, c.esi);  // 0044DF03 push esi
    W32(c.ecx + 0x8u, c.eax);  // 0044DF04 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0044DF0D);  // 0044DF07 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0044DF0D add esp, 0x10
    Push(c, 0x7F8270u);  // 0044DF10 push 0x7F8270
    c.ecx = c.esp + 0x14u;  // 0044DF15 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0044DF1E);  // 0044DF19 call 0x0011EB50
    Push(c, c.ecx);  // 0044DF1E push ecx
    c.edx = c.esp + 0x14u;  // 0044DF1F lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0044DF23 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044DF25 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0044DF29 push edx
    W32(c.esp + 0x44u, 0x2u);  // 0044DF2A mov dword ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D5E0, 0x0044DF37);  // 0044DF32 call 0x0011D5E0
    Push(c, c.esi);  // 0044DF37 push esi
    CallAt(c, R32(0x922B54u), 0x0044DF3E);  // 0044DF38 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0044DF3E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0044DF41 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebx);  // 0044DF45 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x0044DF4E);  // 0044DF49 call 0x0011D640
    Push(c, 0x7F4978u);  // 0044DF4E push 0x7F4978
    c.ecx = c.esp + 0x14u;  // 0044DF53 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0044DF5C);  // 0044DF57 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0044DF5C lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044DF60 push eax
    Push(c, c.esi);  // 0044DF61 push esi
    W32(c.esp + 0x44u, 0x3u);  // 0044DF62 mov dword ptr [esp+0x44], 0x03
    CallAt(c, R32(0x9225F0u), 0x0044DF70);  // 0044DF6A call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0044DF70 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0044DF73 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebx);  // 0044DF77 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x0044DF80);  // 0044DF7B call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0044DF80 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0044DF84 push ecx
    c.ecx = R32(0x921CBCu);  // 0044DF85 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x814u;  // 0044DF8B add ecx, 0x814
    W32(c.esp + 0x14u, 0x658F814Au);  // 0044DF91 mov dword ptr [esp+0x14], 0x658F814A
    CallAt(c, 0x004642B0, 0x0044DF9E);  // 0044DF99 call 0x004642B0
    c.eax = R32(c.eax + 0xCu);  // 0044DF9E mov eax, [eax+0x0C]
    Push(c, c.eax);  // 0044DFA1 push eax
    CallAt(c, R32(0x92222Cu), 0x0044DFA8);  // 0044DFA2 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0044DFA8 add esp, 0x04
    Push(c, 0x7F60FCu);  // 0044DFAB push 0x7F60FC
    c.ecx = c.esp + 0x14u;  // 0044DFB0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0044DFB9);  // 0044DFB4 call 0x0011EB50
    Push(c, 0x0u);  // 0044DFB9 push 0x00
    c.edx = c.esp + 0x14u;  // 0044DFBB lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044DFBF push edx
    Push(c, c.esi);  // 0044DFC0 push esi
    W32(c.esp + 0x48u, 0x4u);  // 0044DFC1 mov dword ptr [esp+0x48], 0x04
    CallAt(c, R32(0x922548u), 0x0044DFCF);  // 0044DFC9 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0044DFCF add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0044DFD2 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebx);  // 0044DFD6 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x0044DFDF);  // 0044DFDA call 0x0011D640
    c.ebp = R32(0x8C5AD0u);  // 0044DFDF mov ebp, [0x008C5AD0]
    Push(c, 0xCu);  // 0044DFE5 push 0x0C
    CallAt(c, R32(0x922928u), 0x0044DFED);  // 0044DFE7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044DFED add esp, 0x04
    if (c.eax != 0) {  // 0044DFF2 jz 0x0044E006
        W32(c.eax, 0x7F5BA0u);  // 0044DFF4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x423F80u);  // 0044DFFA mov dword ptr [eax+0x04], 0x423F80
        W32(c.eax + 0x8u, c.esi);  // 0044E001 mov [eax+0x08], esi
        goto loc_0044E008;  // 0044E004 jmp 0x0044E008
    }
    c.eax = 0u;  // 0044E006 xor eax, eax
loc_0044E008:
    Push(c, 0x0u);  // 0044E008 push 0x00
    Push(c, c.eax);  // 0044E00A push eax
    Push(c, c.esi);  // 0044E00B push esi
    Push(c, 0x0u);  // 0044E00C push 0x00
    Push(c, 0x0u);  // 0044E00E push 0x00
    Push(c, 0x0u);  // 0044E010 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044E018);  // 0044E012 call [0x0092216C]
    Push(c, c.esi);  // 0044E018 push esi
    CallAt(c, 0x0011DB20, 0x0044E01E);  // 0044E019 call 0x0011DB20
    c.edi = c.eax;  // 0044E01E mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 0044E020 add esp, 0x1C
    if (c.edi == 0) {  // 0044E025 jnz 0x0044E02C
        c.edi = 0x922E94u;  // 0044E027 mov edi, 0x922E94
    }
    Push(c, 0xAFF1238u);  // 0044E02C push 0xAFF1238
    c.ecx = c.edi;  // 0044E031 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0044E038);  // 0044E033 call 0x0011DB70
    if (c.eax == 0) {  // 0044E03A jnz 0x0044E056
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0044E03C mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0044E041 mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 0044E045 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 0044E049 push ecx
        Push(c, 0xAFF1238u);  // 0044E04A push 0xAFF1238
        c.ecx = c.edi;  // 0044E04F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0044E056);  // 0044E051 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0044E056 mov byte ptr [eax], 0x00
    c.ebx = 0x4FCDC42Eu;  // 0044E059 mov ebx, 0x4FCDC42E
    c.edi = c.edi;  // 0044E05E mov edi, edi
loc_0044E060:
    Push(c, c.esi);  // 0044E060 push esi
    CallAt(c, 0x0011DB20, 0x0044E066);  // 0044E061 call 0x0011DB20
    c.edi = c.eax;  // 0044E066 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0044E068 add esp, 0x04
    if (c.edi == 0) {  // 0044E06D jnz 0x0044E074
        c.edi = 0x922E94u;  // 0044E06F mov edi, 0x922E94
    }
    Push(c, 0xAFF1238u);  // 0044E074 push 0xAFF1238
    c.ecx = c.edi;  // 0044E079 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0044E080);  // 0044E07B call 0x0011DB70
    if (c.eax == 0) {  // 0044E082 jnz 0x0044E09F
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0044E084 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 0044E08A mov byte ptr [esp+0x10], dl
        c.eax = R32(c.esp + 0x10u);  // 0044E08E mov eax, [esp+0x10]
        Push(c, c.eax);  // 0044E092 push eax
        Push(c, 0xAFF1238u);  // 0044E093 push 0xAFF1238
        c.ecx = c.edi;  // 0044E098 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0044E09F);  // 0044E09A call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 0044E0A2 jz 0x0044E0B3
        Push(c, 0x3DCCCCCDu);  // 0044E0A4 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x0044E0AE);  // 0044E0A9 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0044E0AE add esp, 0x04
        goto loc_0044E060;  // 0044E0B1 jmp 0x0044E060
    }
    c.ecx = R32(0x8C5B3Cu);  // 0044E0B3 mov ecx, [0x008C5B3C]
    Push(c, 0x1u);  // 0044E0B9 push 0x01
    Push(c, 0x3F800000u);  // 0044E0BB push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 0044E0C0 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 0044E0C5 push 0x3F800000
    Push(c, c.ecx);  // 0044E0CA push ecx
    Push(c, c.ebp);  // 0044E0CB push ebp
    Push(c, 0x4FCDC42Eu);  // 0044E0CC push 0x4FCDC42E
    Push(c, c.esi);  // 0044E0D1 push esi
    CallAt(c, R32(0x9225E4u), 0x0044E0D8);  // 0044E0D2 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 0044E0D8 add esp, 0x1C
    c.ecx = c.esp;  // 0044E0DB mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044E0DD mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 0044E0E1 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0044E0EB);  // 0044E0E6 call 0x0011D5E0
    Push(c, 0x0u);  // 0044E0EB push 0x00
    Push(c, c.ebx);  // 0044E0ED push ebx
    Push(c, c.ecx);  // 0044E0EE push ecx
    c.eax = c.esp;  // 0044E0EF mov eax, esp
    c.edx = c.esp + 0x24u;  // 0044E0F1 lea edx, [esp+0x24]
    W32(c.esp + 0x28u, c.esp);  // 0044E0F5 mov [esp+0x28], esp
    Push(c, c.edx);  // 0044E0F9 push edx
    W32(c.eax, c.esi);  // 0044E0FA mov [eax], esi
    CallAt(c, 0x001ADA20, 0x0044E101);  // 0044E0FC call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 0044E101 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0044E104 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x0044E10D);  // 0044E108 call 0x0011D640
    goto loc_0044E060;  // 0044E10D jmp 0x0044E060
}

// BroLvl_prologue_Event1Truck (00450700): calls the script interface's GScr_GetEntArray ("event1_truck1"), the script interface's ScrEnt_SetHealth, BroLvl_prologue_TruckDrones, the script interface's GScr_GetVehicleNode ("targetname", "event1_truck1_path"), the script interface's GScr_Vehicle_AttachPath, Scr_WaitTill, the script interface's GScr_GetVehicleNode ("targetname", "md_467"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_StartPath, Scr_WaitTill, the script interface's GScr_SetModel ("v_gmctruck_d1"), the script interface's GScr_PlaySound ("vehicle_explode"), Scr_WaitTill, Scr_Wait, the script interface's GScr_Vehicle_Kill; in an SEH frame, its script strings released
void BroLvl_prologue_Event1Truck(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00450700 push 0xFFFFFFFF
    Push(c, 0x33D61Cu);  // 00450702 push 0x33D61C
    c.eax = R32(c.fs_base);  // 00450707 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045070D push eax
    W32(c.fs_base, c.esp);  // 0045070E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00450715 sub esp, 0x10
    Push(c, c.ebx);  // 00450718 push ebx
    Push(c, c.ebp);  // 00450719 push ebp
    Push(c, c.esi);  // 0045071A push esi
    Push(c, c.edi);  // 0045071B push edi
    Push(c, 0x7F658Cu);  // 0045071C push 0x7F658C
    c.ecx = c.esp + 0x14u;  // 00450721 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0045072A);  // 00450725 call 0x0011EB50
    Push(c, 0x0u);  // 0045072A push 0x00
    Push(c, 0x0u);  // 0045072C push 0x00
    Push(c, 0x0u);  // 0045072E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00450730 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00450734 push 0xD786B4C
    Push(c, c.eax);  // 00450739 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 0045073A mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00450748);  // 00450742 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00450748 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0045074B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0045074E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00450752 mov esi, eax
    W32(c.esp + 0x28u, c.ebp);  // 00450754 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x0045075D);  // 00450758 call 0x0011D640
    Push(c, 0x186A0u);  // 0045075D push 0x186A0
    Push(c, c.esi);  // 00450762 push esi
    CallAt(c, R32(0x922B94u), 0x00450769);  // 00450763 call [0x00922B94]
    c.eax = R32(0x921CBCu);  // 00450769 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0045076E add esp, 0x08
    if (c.eax != 0) {  // 00450773 jz 0x0045077A
        c.ecx = c.eax + 0x4u;  // 00450775 lea ecx, [eax+0x04]
        goto loc_0045077C;  // 00450778 jmp 0x0045077C
    }
    c.ecx = 0u;  // 0045077A xor ecx, ecx
loc_0045077C:
    Push(c, c.ecx);  // 0045077C push ecx
    c.eax = c.esp;  // 0045077D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0045077F mov [esp+0x18], esp
    Push(c, c.ecx);  // 00450783 push ecx
    W32(c.eax, c.esi);  // 00450784 mov [eax], esi
    c.ecx = R32(c.ecx);  // 00450786 mov ecx, [ecx]
    c.eax = c.esp;  // 00450788 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045078A mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0045078E mov [eax], ecx
    CallAt(c, 0x0044CFB0, 0x00450795);  // 00450790 call 0x0044CFB0
    c.esp = c.esp + 0x8u;  // 00450795 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00450798 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0045079D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004507A6);  // 004507A1 call 0x0011EB50
    c.ebx = 0x1u;  // 004507A6 mov ebx, 0x01
    Push(c, 0x7F85F0u);  // 004507AB push 0x7F85F0
    c.ecx = c.esp + 0x14u;  // 004507B0 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebx);  // 004507B4 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x004507BD);  // 004507B8 call 0x0011EB50
    Push(c, 0x0u);  // 004507BD push 0x00
    Push(c, 0x0u);  // 004507BF push 0x00
    c.edx = c.esp + 0x1Cu;  // 004507C1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004507C5 push edx
    c.eax = c.esp + 0x1Cu;  // 004507C6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004507CA push eax
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 004507CB mov byte ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221D0u), 0x004507D6);  // 004507D0 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004507D6 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004507D9 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 004507DD mov [esp+0x18], eax
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 004507E1 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x004507EA);  // 004507E5 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004507EA lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebp);  // 004507EE mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x004507F7);  // 004507F2 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004507F7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004507FB push ecx
    Push(c, c.esi);  // 004507FC push esi
    CallAt(c, R32(0x92287Cu), 0x00450803);  // 004507FD call [0x0092287C]
    c.eax = R32(0x921CBCu);  // 00450803 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x844u);  // 00450808 mov ecx, [eax+0x844]
    c.esp = c.esp + 0x8u;  // 0045080E add esp, 0x08
    if (c.ecx != 0x392E691Bu) {  // 00450817 jz 0x00450838
        c.edx = R32(c.eax + 0x4u);  // 00450819 mov edx, [eax+0x04]
        c.ecx = 0x80A98702u;  // 0045081C mov ecx, 0x80A98702
        Push(c, c.ecx);  // 00450821 push ecx
        Push(c, c.ecx);  // 00450822 push ecx
        c.ecx = c.esp;  // 00450823 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00450825 mov [esp+0x1C], esp
        W32(c.ecx, c.edx);  // 00450829 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x00450830);  // 0045082B call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00450830 add esp, 0x08
        goto loc_004508C5;  // 00450833 jmp 0x004508C5
    }
    Push(c, 0x82DDA8u);  // 00450838 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0045083D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00450846);  // 00450841 call 0x0011EB50
    Push(c, 0x7F85E8u);  // 00450846 push 0x7F85E8
    c.ecx = c.esp + 0x18u;  // 0045084B lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x3u);  // 0045084F mov dword ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011EB50, 0x0045085C);  // 00450857 call 0x0011EB50
    Push(c, 0x0u);  // 0045085C push 0x00
    Push(c, 0x0u);  // 0045085E push 0x00
    c.eax = c.esp + 0x18u;  // 00450860 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00450864 push eax
    c.ecx = c.esp + 0x20u;  // 00450865 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00450869 push ecx
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 0045086A mov byte ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221D0u), 0x00450875);  // 0045086F call [0x009221D0]
    Push(c, c.esi);  // 00450875 push esi
    c.ebx = c.eax;  // 00450876 mov ebx, eax
    CallAt(c, 0x0011DB20, 0x0045087D);  // 00450878 call 0x0011DB20
    c.edi = c.eax;  // 0045087D mov edi, eax
    c.esp = c.esp + 0x14u;  // 0045087F add esp, 0x14
    if (c.edi == 0) {  // 00450884 jnz 0x0045088B
        c.edi = 0x922E94u;  // 00450886 mov edi, 0x922E94
    }
    Push(c, 0x714CEA67u);  // 0045088B push 0x714CEA67
    c.ecx = c.edi;  // 00450890 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00450897);  // 00450892 call 0x0011DB70
    if (c.eax == 0) {  // 00450899 jnz 0x004508A8
        Push(c, c.ebp);  // 0045089B push ebp
        Push(c, 0x714CEA67u);  // 0045089C push 0x714CEA67
        c.ecx = c.edi;  // 004508A1 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004508A8);  // 004508A3 call 0x0011EA10
    }
    c.ecx = c.esp + 0x14u;  // 004508A8 lea ecx, [esp+0x14]
    W32(c.eax, c.ebx);  // 004508AC mov [eax], ebx
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 004508AE mov byte ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D640, 0x004508B8);  // 004508B3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004508B8 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 004508BC mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x004508C5);  // 004508C0 call 0x0011D640
loc_004508C5:
    Push(c, c.esi);  // 004508C5 push esi
    CallAt(c, 0x0011DB20, 0x004508CB);  // 004508C6 call 0x0011DB20
    c.edi = c.eax;  // 004508CB mov edi, eax
    c.esp = c.esp + 0x4u;  // 004508CD add esp, 0x04
    if (c.edi == 0) {  // 004508D2 jnz 0x004508D9
        c.edi = 0x922E94u;  // 004508D4 mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004508D9 push 0xFD2768EA
    c.ecx = c.edi;  // 004508DE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004508E5);  // 004508E0 call 0x0011DB70
    if (c.eax == 0) {  // 004508E7 jnz 0x004508F6
        Push(c, c.ebp);  // 004508E9 push ebp
        Push(c, 0xFD2768EAu);  // 004508EA push 0xFD2768EA
        c.ecx = c.edi;  // 004508EF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004508F6);  // 004508F1 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x18u);  // 004508F6 mov edx, [esp+0x18]
    Push(c, 0xCu);  // 004508FA push 0x0C
    W32(c.eax, c.edx);  // 004508FC mov [eax], edx
    CallAt(c, R32(0x922928u), 0x00450904);  // 004508FE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00450904 add esp, 0x04
    if (c.eax != 0) {  // 00450909 jz 0x0045091D
        W32(c.eax, 0x7F5BA0u);  // 0045090B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x44ECE0u);  // 00450911 mov dword ptr [eax+0x04], 0x44ECE0
        W32(c.eax + 0x8u, c.esi);  // 00450918 mov [eax+0x08], esi
        goto loc_0045091F;  // 0045091B jmp 0x0045091F
    }
    c.eax = 0u;  // 0045091D xor eax, eax
loc_0045091F:
    Push(c, 0x0u);  // 0045091F push 0x00
    Push(c, c.eax);  // 00450921 push eax
    Push(c, c.esi);  // 00450922 push esi
    Push(c, 0x0u);  // 00450923 push 0x00
    Push(c, 0x0u);  // 00450925 push 0x00
    Push(c, 0x0u);  // 00450927 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0045092F);  // 00450929 call [0x0092216C]
    Push(c, c.esi);  // 0045092F push esi
    CallAt(c, R32(0x922880u), 0x00450936);  // 00450930 call [0x00922880]
    c.esp = c.esp + 0x1Cu;  // 00450936 add esp, 0x1C
    c.eax = 0x6730AE8u;  // 00450939 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0045093E push eax
    Push(c, c.ecx);  // 0045093F push ecx
    c.eax = c.esp;  // 00450940 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00450942 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00450946 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0045094D);  // 00450948 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0045094D add esp, 0x08
    Push(c, 0x7F85D8u);  // 00450950 push 0x7F85D8
    c.ecx = c.esp + 0x18u;  // 00450955 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0045095E);  // 00450959 call 0x0011EB50
    Push(c, 0x0u);  // 0045095E push 0x00
    c.eax = c.esp + 0x18u;  // 00450960 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00450964 push eax
    Push(c, c.esi);  // 00450965 push esi
    W32(c.esp + 0x34u, 0x5u);  // 00450966 mov dword ptr [esp+0x34], 0x05
    CallAt(c, R32(0x922548u), 0x00450974);  // 0045096E call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00450974 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00450977 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebp);  // 0045097B mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00450984);  // 0045097F call 0x0011D640
    Push(c, 0x7F4E40u);  // 00450984 push 0x7F4E40
    c.ecx = c.esp + 0x20u;  // 00450989 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00450992);  // 0045098D call 0x0011EB50
    Push(c, 0x0u);  // 00450992 push 0x00
    Push(c, 0x0u);  // 00450994 push 0x00
    Push(c, 0x0u);  // 00450996 push 0x00
    c.ecx = c.esp + 0x28u;  // 00450998 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0045099C push ecx
    Push(c, c.esi);  // 0045099D push esi
    W32(c.esp + 0x3Cu, 0x6u);  // 0045099E mov dword ptr [esp+0x3C], 0x06
    CallAt(c, R32(0x9221DCu), 0x004509AC);  // 004509A6 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004509AC add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 004509AF lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.ebp);  // 004509B3 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x004509BC);  // 004509B7 call 0x0011D640
    c.eax = 0x485DE552u;  // 004509BC mov eax, 0x485DE552
    Push(c, c.eax);  // 004509C1 push eax
    Push(c, c.ecx);  // 004509C2 push ecx
    c.eax = c.esp;  // 004509C3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004509C5 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004509C9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004509D0);  // 004509CB call 0x0011E570
    Push(c, 0x3F000000u);  // 004509D0 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004509DA);  // 004509D5 call 0x0011E4F0
    Push(c, c.esi);  // 004509DA push esi
    CallAt(c, R32(0x92289Cu), 0x004509E1);  // 004509DB call [0x0092289C]
    c.ecx = R32(c.esp + 0x30u);  // 004509E1 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x10u;  // 004509E5 add esp, 0x10
    c.edi = Pop(c);  // 004509E8 pop edi
    c.esi = Pop(c);  // 004509E9 pop esi
    c.ebp = Pop(c);  // 004509EA pop ebp
    W32(c.fs_base, c.ecx);  // 004509EB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004509F2 pop ebx
    c.esp = c.esp + 0x1Cu;  // 004509F3 add esp, 0x1C
    return Ret(c);  // 004509F6 ret
}

// BroLvl_prologue_Wait_HudSetTextByHash_InitShrimps_event1_drones3e (004520F0): calls BroLvl_prologue_Wait_HudSetTextByHash, BroScr_InitShrimps ("event1_drones3e"), BroLvl_prologue_SpawnGroup_437A90 ("event1_jeep1"), the script interface's Scr_EndOn, BroLvl_prologue_SpawnVehicleDrone ("Stuka_FlyBy_2", "event1_stuka5_path"), Scr_Wait, Scr_GetVehicleNodeArray ("targetname", "event1_random_stuka_path"), the script interface's GScr_GetVehicleNode ("targetname", "event1_stuka5_path"), PtrVector_PushBack_PROLOGUE, PtrVector_Assign_PROLOGUE_45C5B0, BroLvl_prologue_EndOn_DynArray_Shuffle_3; sets to 1 the bytes +0x10, +0x2C, +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_Wait_HudSetTextByHash_InitShrimps_event1_drones3e(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004520F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004520F6 push 0xFFFFFFFF
    Push(c, 0x33D790u);  // 004520F8 push 0x33D790
    Push(c, c.eax);  // 004520FD push eax
    c.eax = R32(0x921CBCu);  // 004520FE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 00452103 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0045210A sub esp, 0x1C
    Push(c, c.ebx);  // 0045210D push ebx
    c.ebx = 0u;  // 0045210E xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 00452112 push esi
    if (ua != ub) {  // 00452113 jz 0x0045211A
        c.eax = c.eax + 0x4u;  // 00452115 add eax, 0x04
        goto loc_0045211C;  // 00452118 jmp 0x0045211C
    }
    c.eax = 0u;  // 0045211A xor eax, eax
loc_0045211C:
    c.edx = R32(0x922EA4u);  // 0045211C mov edx, [0x00922EA4]
    c.eax = R32(c.eax);  // 00452122 mov eax, [eax]
    c.ecx = 0x32AA25u;  // 00452124 mov ecx, 0x32AA25
    Push(c, c.edx);  // 00452129 push edx
    Push(c, c.ecx);  // 0045212A push ecx
    Push(c, c.ecx);  // 0045212B push ecx
    c.ecx = c.esp;  // 0045212C mov ecx, esp
    W32(c.ecx, c.eax);  // 0045212E mov [ecx], eax
    CallAt(c, 0x0042FBD0, 0x00452135);  // 00452130 call 0x0042FBD0
    c.eax = R32(0x921CBCu);  // 00452135 mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 0045213A add esp, 0x0C
    if (c.eax != c.ebx) {  // 0045213F jz 0x00452146
        c.esi = c.eax + 0x4u;  // 00452141 lea esi, [eax+0x04]
        goto loc_00452148;  // 00452144 jmp 0x00452148
    }
    c.esi = 0u;  // 00452146 xor esi, esi
loc_00452148:
    Push(c, c.ecx);  // 00452148 push ecx
    c.ecx = c.esp;  // 00452149 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0045214B mov [esp+0x14], esp
    Push(c, 0x7F734Cu);  // 0045214F push 0x7F734C
    CallAt(c, 0x0011EB50, 0x00452159);  // 00452154 call 0x0011EB50
    Push(c, c.ecx);  // 00452159 push ecx
    c.ecx = R32(c.esi);  // 0045215A mov ecx, [esi]
    c.eax = c.esp;  // 0045215C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0045215E mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00452162 mov [eax], ecx
    CallAt(c, 0x0013DDF0, 0x00452169);  // 00452164 call 0x0013DDF0
    c.eax = R32(0x921CBCu);  // 00452169 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0045216E add esp, 0x08
    if (c.eax != c.ebx) {  // 00452173 jz 0x0045217A
        c.esi = c.eax + 0x4u;  // 00452175 lea esi, [eax+0x04]
        goto loc_0045217C;  // 00452178 jmp 0x0045217C
    }
    c.esi = 0u;  // 0045217A xor esi, esi
loc_0045217C:
    Push(c, c.ecx);  // 0045217C push ecx
    c.ecx = c.esp;  // 0045217D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0045217F mov [esp+0x14], esp
    Push(c, 0x7F6608u);  // 00452183 push 0x7F6608
    CallAt(c, 0x0011EB50, 0x0045218D);  // 00452188 call 0x0011EB50
    c.edx = R32(c.esi);  // 0045218D mov edx, [esi]
    Push(c, c.ecx);  // 0045218F push ecx
    c.eax = c.esp;  // 00452190 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00452192 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00452196 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0045219D);  // 00452198 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0045219D mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004521A2 add esp, 0x08
    if (c.eax != c.ebx) {  // 004521A7 jz 0x004521AE
        c.eax = c.eax + 0x4u;  // 004521A9 add eax, 0x04
        goto loc_004521B0;  // 004521AC jmp 0x004521B0
    }
    c.eax = 0u;  // 004521AE xor eax, eax
loc_004521B0:
    c.eax = R32(c.eax);  // 004521B0 mov eax, [eax]
    Push(c, 0x665917C8u);  // 004521B2 push 0x665917C8
    Push(c, c.eax);  // 004521B7 push eax
    CallAt(c, R32(0x922188u), 0x004521BE);  // 004521B8 call [0x00922188]
    c.eax = R32(0x921CBCu);  // 004521BE mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004521C3 add esp, 0x08
    if (c.eax != c.ebx) {  // 004521C8 jz 0x004521CF
        c.esi = c.eax + 0x4u;  // 004521CA lea esi, [eax+0x04]
        goto loc_004521D1;  // 004521CD jmp 0x004521D1
    }
    c.esi = 0u;  // 004521CF xor esi, esi
loc_004521D1:
    c.edx = R32(0x922EA4u);  // 004521D1 mov edx, [0x00922EA4]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 004521D7 mov byte ptr [esp+0x10], 0x01
    c.eax = R32(c.esp + 0x10u);  // 004521DC mov eax, [esp+0x10]
    Push(c, c.eax);  // 004521E0 push eax
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 004521E1 mov byte ptr [esp+0x14], bl
    c.ecx = R32(c.esp + 0x14u);  // 004521E5 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 004521E9 push ecx
    Push(c, c.edx);  // 004521EA push edx
    Push(c, c.ecx);  // 004521EB push ecx
    c.ecx = c.esp;  // 004521EC mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004521EE mov [esp+0x20], esp
    Push(c, 0x7F608Cu);  // 004521F2 push 0x7F608C
    CallAt(c, 0x0011EB50, 0x004521FC);  // 004521F7 call 0x0011EB50
    LoadSS(c, 0, R32(0x7C6490u));  // 004521FC movss xmm0, dword ptr [0x007C6490]
    Push(c, c.ecx);  // 00452204 push ecx
    c.eax = c.esp;  // 00452205 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00452207 mov [esp+0x28], esp
    Push(c, c.ecx);  // 0045220B push ecx
    W32(c.eax, 0x2710u);  // 0045220C mov dword ptr [eax], 0x2710
    W32(c.esp + 0x2Cu, c.esp);  // 00452212 mov [esp+0x2C], esp
    c.eax = c.esp;  // 00452216 mov eax, esp
    Push(c, c.ecx);  // 00452218 push ecx
    c.ecx = c.esp;  // 00452219 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0045221B mov [esp+0x30], esp
    Push(c, 0x7F8718u);  // 0045221F push 0x7F8718
    W32(c.esp + 0x4Cu, c.ebx);  // 00452224 mov [esp+0x4C], ebx
    W32(c.eax, c.xmm[0].u[0]);  // 00452228 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00452231);  // 0045222C call 0x0011EB50
    c.eax = 0x229C91ACu;  // 00452231 mov eax, 0x229C91AC
    Push(c, c.eax);  // 00452236 push eax
    Push(c, c.ecx);  // 00452237 push ecx
    c.ecx = R32(c.esi);  // 00452238 mov ecx, [esi]
    c.eax = c.esp;  // 0045223A mov eax, esp
    c.edx = c.esp + 0x38u;  // 0045223C lea edx, [esp+0x38]
    W32(c.esp + 0x38u, c.esp);  // 00452240 mov [esp+0x38], esp
    Push(c, c.edx);  // 00452244 push edx
    W32(c.eax, c.ecx);  // 00452245 mov [eax], ecx
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00452247 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0044E120, 0x00452254);  // 0045224F call 0x0044E120
    Push(c, 0x41700000u);  // 00452254 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0045225E);  // 00452259 call 0x0011E4F0
    c.esp = c.esp + 0x2Cu;  // 0045225E add esp, 0x2C
    W32(c.esp + 0x18u, c.ebx);  // 00452261 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00452265 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00452269 mov [esp+0x20], ebx
    Push(c, 0x82DDA8u);  // 0045226D push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00452272 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, 0x1u);  // 00452276 mov dword ptr [esp+0x30], 0x01
    CallAt(c, 0x0011EB50, 0x00452283);  // 0045227E call 0x0011EB50
    Push(c, 0x7F86FCu);  // 00452283 push 0x7F86FC
    c.ecx = c.esp + 0xCu;  // 00452288 lea ecx, [esp+0x0C]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0045228C mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011EB50, 0x00452296);  // 00452291 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 00452296 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0045229A push eax
    c.ecx = c.esp + 0x10u;  // 0045229B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0045229F push ecx
    c.edx = c.esp + 0x10u;  // 004522A0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004522A4 push edx
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 004522A5 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011F320, 0x004522AF);  // 004522AA call 0x0011F320
    c.esp = c.esp + 0xCu;  // 004522AF add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004522B2 lea ecx, [esp+0x08]
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 004522B6 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D640, 0x004522C0);  // 004522BB call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004522C0 lea ecx, [esp+0x0C]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 004522C4 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x004522CE);  // 004522C9 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004522CE push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 004522D3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004522DC);  // 004522D7 call 0x0011EB50
    Push(c, 0x7F8718u);  // 004522DC push 0x7F8718
    c.ecx = c.esp + 0x10u;  // 004522E1 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x4u));  // 004522E5 mov byte ptr [esp+0x30], 0x04
    CallAt(c, 0x0011EB50, 0x004522EF);  // 004522EA call 0x0011EB50
    Push(c, c.ebx);  // 004522EF push ebx
    Push(c, c.ebx);  // 004522F0 push ebx
    c.eax = c.esp + 0x10u;  // 004522F1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004522F5 push eax
    c.ecx = c.esp + 0x18u;  // 004522F6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004522FA push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 004522FB mov byte ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221D0u), 0x00452306);  // 00452300 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00452306 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00452309 lea ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.eax);  // 0045230D mov [esp+0x10], eax
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 00452311 mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D640, 0x0045231B);  // 00452316 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0045231B lea ecx, [esp+0x08]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0045231F mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x00452329);  // 00452324 call 0x0011D640
    c.edx = c.esp + 0x10u;  // 00452329 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0045232D push edx
    c.ecx = c.esp + 0x1Cu;  // 0045232E lea ecx, [esp+0x1C]
    CallAt(c, 0x0045C550, 0x00452337);  // 00452332 call 0x0045C550
    c.eax = R32(0x921CBCu);  // 00452337 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 0045233E jz 0x00452345
        c.esi = c.eax + 0x4u;  // 00452340 lea esi, [eax+0x04]
        goto loc_00452347;  // 00452343 jmp 0x00452347
    }
    c.esi = 0u;  // 00452345 xor esi, esi
loc_00452347:
    LoadSS(c, 0, R32(0x83ECE8u));  // 00452347 movss xmm0, dword ptr [0x0083ECE8]
    c.eax = 0x665917C8u;  // 0045234F mov eax, 0x665917C8
    Push(c, c.eax);  // 00452354 push eax
    Push(c, c.ecx);  // 00452355 push ecx
    c.eax = c.esp;  // 00452356 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00452358 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EF10u));  // 0045235C movss xmm0, dword ptr [0x0083EF10]
    W32(c.esp + 0x1Cu, c.esp);  // 00452364 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00452368 push ecx
    c.eax = c.esp;  // 00452369 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0045236B mov [esp+0x20], esp
    W32(c.eax, c.xmm[0].u[0]);  // 0045236F movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 00452373 sub esp, 0x0C
    c.ecx = c.esp;  // 00452376 mov ecx, esp
    c.eax = c.esp + 0x30u;  // 00452378 lea eax, [esp+0x30]
    W32(c.esp + 0x2Cu, c.esp);  // 0045237C mov [esp+0x2C], esp
    Push(c, c.eax);  // 00452380 push eax
    W32(c.ecx, c.ebx);  // 00452381 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00452383 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00452386 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C5B0, 0x0045238E);  // 00452389 call 0x0045C5B0
    Push(c, c.ecx);  // 0045238E push ecx
    c.ecx = R32(c.esi);  // 0045238F mov ecx, [esi]
    c.eax = c.esp;  // 00452391 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00452393 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00452397 mov [eax], ecx
    CallAt(c, 0x00433660, 0x0045239E);  // 00452399 call 0x00433660
    x86_trap(c, 0x45239E, "int3");  // 0045239E int3
}

// BroLvl_prologue_SpawnVehicleDrone_GetTagOrigin_ARPL_StukaBy_New_1 (00452B90): calls BroLvl_prologue_SpawnVehicleDrone ("ARPL_StukaBy_New_1", "event4_planecrash_path"), the script interface's GScr_GetTagOrigin ("tag_bombright", "script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's GScr_PlaySound ("plane_fire_trail"), the script interface's GScr_GetTagOrigin ("tag_bombleft", "script_origin"), the script interface's GScr_Spawn, the script interface's GScr_PlaySound ("plane_fire_trail"), the script interface's GScr_LinkTo, Scr_WaitTill, the script interface's GScr_Unlink (2 times), the script interface's GScr_FreeSound (2 times), the script interface's GScr_PlaySound ("artillery_dirt"), Scr_WaitTill, the script interface's GScr_Delete (2 times); sets to 1 the bytes +0x14, +0x4C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_SpawnVehicleDrone_GetTagOrigin_ARPL_StukaBy_New_1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00452B90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00452B96 push 0xFFFFFFFF
    Push(c, 0x33D87Eu);  // 00452B98 push 0x33D87E
    Push(c, c.eax);  // 00452B9D push eax
    c.eax = R32(0x921CBCu);  // 00452B9E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 00452BA3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00452BAA sub esp, 0x34
    ua = c.eax;
    Push(c, c.ebx);  // 00452BAF push ebx
    Push(c, c.ebp);  // 00452BB0 push ebp
    Push(c, c.esi);  // 00452BB1 push esi
    Push(c, c.edi);  // 00452BB2 push edi
    if (ua != 0) {  // 00452BB3 jz 0x00452BBA
        c.esi = c.eax + 0x4u;  // 00452BB5 lea esi, [eax+0x04]
        goto loc_00452BBC;  // 00452BB8 jmp 0x00452BBC
    }
    c.esi = 0u;  // 00452BBA xor esi, esi
loc_00452BBC:
    LoadSS(c, 0, R32(0x83EBF8u));  // 00452BBC movss xmm0, dword ptr [0x0083EBF8]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00452BC4 mov byte ptr [esp+0x14], 0x01
    c.eax = R32(c.esp + 0x14u);  // 00452BC9 mov eax, [esp+0x14]
    Push(c, c.eax);  // 00452BCD push eax
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00452BCE mov byte ptr [esp+0x18], 0x00
    c.ecx = R32(c.esp + 0x18u);  // 00452BD3 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 00452BD7 push ecx
    Push(c, c.ecx);  // 00452BD8 push ecx
    W32(c.esp + 0x28u, c.esp);  // 00452BD9 mov [esp+0x28], esp
    c.eax = c.esp;  // 00452BDD mov eax, esp
    Push(c, c.ecx);  // 00452BDF push ecx
    c.ecx = c.esp;  // 00452BE0 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00452BE2 mov [esp+0x2C], esp
    Push(c, 0x7F4ED4u);  // 00452BE6 push 0x7F4ED4
    W32(c.eax, c.xmm[0].u[0]);  // 00452BEB movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00452BF4);  // 00452BEF call 0x0011EB50
    Push(c, c.ecx);  // 00452BF4 push ecx
    c.eax = c.esp;  // 00452BF5 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00452BF7 mov [esp+0x28], esp
    W32(c.eax, 0x2710u);  // 00452BFB mov dword ptr [eax], 0x2710
    c.edx = R32(0x922EA4u);  // 00452C01 mov edx, [0x00922EA4]
    Push(c, c.edx);  // 00452C07 push edx
    Push(c, c.ecx);  // 00452C08 push ecx
    c.ecx = c.esp;  // 00452C09 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00452C0B mov [esp+0x30], esp
    Push(c, 0x7F8804u);  // 00452C0F push 0x7F8804
    W32(c.esp + 0x6Cu, 0x0u);  // 00452C14 mov dword ptr [esp+0x6C], 0x00
    CallAt(c, 0x0011EB50, 0x00452C21);  // 00452C1C call 0x0011EB50
    c.eax = 0x229C91ACu;  // 00452C21 mov eax, 0x229C91AC
    Push(c, c.eax);  // 00452C26 push eax
    Push(c, c.ecx);  // 00452C27 push ecx
    c.ecx = R32(c.esi);  // 00452C28 mov ecx, [esi]
    c.eax = c.esp;  // 00452C2A mov eax, esp
    c.edx = c.esp + 0x40u;  // 00452C2C lea edx, [esp+0x40]
    W32(c.esp + 0x40u, c.esp);  // 00452C30 mov [esp+0x40], esp
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00452C34 or ebx, 0xFFFFFFFF
    Push(c, c.edx);  // 00452C37 push edx
    W32(c.eax, c.ecx);  // 00452C38 mov [eax], ecx
    W32(c.esp + 0x74u, c.ebx);  // 00452C3A mov [esp+0x74], ebx
    CallAt(c, 0x0044E120, 0x00452C43);  // 00452C3E call 0x0044E120
    c.esp = c.esp + 0x28u;  // 00452C43 add esp, 0x28
    Push(c, 0x7F87F4u);  // 00452C46 push 0x7F87F4
    c.ecx = c.esp + 0x18u;  // 00452C4B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00452C54);  // 00452C4F call 0x0011EB50
    Push(c, 0x83AB88u);  // 00452C54 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00452C59 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x1u);  // 00452C5D mov dword ptr [esp+0x50], 0x01
    CallAt(c, 0x0011EB50, 0x00452C6A);  // 00452C65 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00452C6A movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x1Cu);  // 00452C72 mov edi, [esp+0x1C]
    c.eax = c.esp + 0x14u;  // 00452C76 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00452C7A push eax
    c.ecx = c.esp + 0x24u;  // 00452C7B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00452C7F push ecx
    Push(c, c.edi);  // 00452C80 push edi
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 00452C81 mov byte ptr [esp+0x58], 0x02
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00452C86 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00452C8C movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00452C92 movss [esp+0x34], xmm0
    CallAt(c, R32(0x92261Cu), 0x00452C9E);  // 00452C98 call [0x0092261C]
    c.edx = R32(c.esp + 0x2Cu);  // 00452C9E mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 00452CA2 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 00452CA6 mov ecx, [esp+0x34]
    W32(c.esp + 0x38u, c.edx);  // 00452CAA mov [esp+0x38], edx
    Push(c, 0x0u);  // 00452CAE push 0x00
    c.edx = c.esp + 0x3Cu;  // 00452CB0 lea edx, [esp+0x3C]
    W32(c.esp + 0x40u, c.eax);  // 00452CB4 mov [esp+0x40], eax
    Push(c, c.edx);  // 00452CB8 push edx
    c.eax = c.esp + 0x24u;  // 00452CB9 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00452CBD push eax
    W32(c.esp + 0x4Cu, c.ecx);  // 00452CBE mov [esp+0x4C], ecx
    CallAt(c, R32(0x9222F0u), 0x00452CC8);  // 00452CC2 call [0x009222F0]
    c.esp = c.esp + 0x18u;  // 00452CC8 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00452CCB lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00452CCF mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00452CD1 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x00452CDB);  // 00452CD6 call 0x0011D640
    W32(c.esp + 0x4Cu, c.ebx);  // 00452CDB mov [esp+0x4C], ebx
    c.ecx = c.esp + 0x14u;  // 00452CDF lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x00452CE8);  // 00452CE3 call 0x0011D640
    Push(c, c.edi);  // 00452CE8 push edi
    Push(c, c.esi);  // 00452CE9 push esi
    CallAt(c, R32(0x9224FCu), 0x00452CF0);  // 00452CEA call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 00452CF0 add esp, 0x08
    Push(c, 0x7F5E14u);  // 00452CF3 push 0x7F5E14
    c.ecx = c.esp + 0x18u;  // 00452CF8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00452D01);  // 00452CFC call 0x0011EB50
    Push(c, 0x0u);  // 00452D01 push 0x00
    Push(c, 0x1u);  // 00452D03 push 0x01
    Push(c, 0x778894Cu);  // 00452D05 push 0x778894C
    c.ecx = c.esp + 0x20u;  // 00452D0A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00452D0E push ecx
    Push(c, c.esi);  // 00452D0F push esi
    W32(c.esp + 0x60u, 0x3u);  // 00452D10 mov dword ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221DCu), 0x00452D1E);  // 00452D18 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00452D1E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00452D21 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 00452D25 mov [esp+0x1C], eax
    W32(c.esp + 0x4Cu, c.ebx);  // 00452D29 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x00452D32);  // 00452D2D call 0x0011D640
    Push(c, 0x7F87E4u);  // 00452D32 push 0x7F87E4
    c.ecx = c.esp + 0x14u;  // 00452D37 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00452D40);  // 00452D3B call 0x0011EB50
    Push(c, 0x83AB88u);  // 00452D40 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 00452D45 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, 0x4u);  // 00452D49 mov dword ptr [esp+0x50], 0x04
    CallAt(c, 0x0011EB50, 0x00452D56);  // 00452D51 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00452D56 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 00452D5E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00452D62 push edx
    c.eax = c.esp + 0x24u;  // 00452D63 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00452D67 push eax
    Push(c, c.edi);  // 00452D68 push edi
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 00452D69 mov byte ptr [esp+0x58], 0x05
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00452D6E movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00452D74 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00452D7A movss [esp+0x34], xmm0
    CallAt(c, R32(0x92261Cu), 0x00452D86);  // 00452D80 call [0x0092261C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00452D86 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 00452D8A mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 00452D8E mov eax, [esp+0x34]
    LoadSS(c, 2, R32(0x83EEACu));  // 00452D92 movss xmm2, dword ptr [0x0083EEAC]
    W32(c.esp + 0x38u, c.ecx);  // 00452D9A mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00452D9E mov [esp+0x3C], edx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 00452DA2 movss xmm1, dword ptr [esp+0x3C]
    W32(c.esp + 0x40u, c.eax);  // 00452DA8 mov [esp+0x40], eax
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00452DAC movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00452DB2 addss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00452DB6 subss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 00452DBA movss xmm2, dword ptr [esp+0x38]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EB90u));  // 00452DC0 addss xmm2, [0x0083EB90]
    Push(c, 0x0u);  // 00452DC8 push 0x00
    c.ecx = c.esp + 0x48u;  // 00452DCA lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00452DCE push ecx
    c.edx = c.esp + 0x28u;  // 00452DCF lea edx, [esp+0x28]
    Push(c, c.edx);  // 00452DD3 push edx
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 00452DD4 movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00452DDA movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00452DE0 movss [esp+0x58], xmm0
    CallAt(c, R32(0x9222F0u), 0x00452DEC);  // 00452DE6 call [0x009222F0]
    c.esp = c.esp + 0x18u;  // 00452DEC add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00452DEF lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 00452DF3 mov ebp, eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 00452DF5 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D640, 0x00452DFF);  // 00452DFA call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00452DFF lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.ebx);  // 00452E03 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x00452E0C);  // 00452E07 call 0x0011D640
    Push(c, 0x7F5E14u);  // 00452E0C push 0x7F5E14
    c.ecx = c.esp + 0x18u;  // 00452E11 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00452E1A);  // 00452E15 call 0x0011EB50
    Push(c, 0x0u);  // 00452E1A push 0x00
    Push(c, 0x1u);  // 00452E1C push 0x01
    W32(c.esp + 0x54u, 0x6u);  // 00452E1E mov dword ptr [esp+0x54], 0x06
    Push(c, 0xEF1129B2u);  // 00452E26 push 0xEF1129B2
    c.eax = c.esp + 0x20u;  // 00452E2B lea eax, [esp+0x20]
    Push(c, c.eax);  // 00452E2F push eax
    Push(c, c.ebp);  // 00452E30 push ebp
    CallAt(c, R32(0x9221DCu), 0x00452E37);  // 00452E31 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00452E37 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00452E3A lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 00452E3E mov [esp+0x10], eax
    W32(c.esp + 0x4Cu, c.ebx);  // 00452E42 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x00452E4B);  // 00452E46 call 0x0011D640
    Push(c, c.edi);  // 00452E4B push edi
    Push(c, c.ebp);  // 00452E4C push ebp
    CallAt(c, R32(0x9224FCu), 0x00452E53);  // 00452E4D call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 00452E53 add esp, 0x08
    c.eax = 0x485DE552u;  // 00452E56 mov eax, 0x485DE552
    Push(c, c.eax);  // 00452E5B push eax
    Push(c, c.ecx);  // 00452E5C push ecx
    c.eax = c.esp;  // 00452E5D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00452E5F mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00452E63 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00452E6A);  // 00452E65 call 0x0011E570
    Push(c, c.esi);  // 00452E6A push esi
    CallAt(c, R32(0x92250Cu), 0x00452E71);  // 00452E6B call [0x0092250C]
    Push(c, c.ebp);  // 00452E71 push ebp
    CallAt(c, R32(0x92250Cu), 0x00452E78);  // 00452E72 call [0x0092250C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00452E78 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00452E7C push ecx
    CallAt(c, R32(0x9221F4u), 0x00452E83);  // 00452E7D call [0x009221F4]
    c.edx = R32(c.esp + 0x24u);  // 00452E83 mov edx, [esp+0x24]
    Push(c, c.edx);  // 00452E87 push edx
    CallAt(c, R32(0x9221F4u), 0x00452E8E);  // 00452E88 call [0x009221F4]
    c.esp = c.esp + 0x18u;  // 00452E8E add esp, 0x18
    Push(c, 0x7F7C7Cu);  // 00452E91 push 0x7F7C7C
    c.ecx = c.esp + 0x1Cu;  // 00452E96 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00452E9F);  // 00452E9A call 0x0011EB50
    Push(c, 0x0u);  // 00452E9F push 0x00
    Push(c, 0x0u);  // 00452EA1 push 0x00
    Push(c, 0x75C3B1BCu);  // 00452EA3 push 0x75C3B1BC
    c.eax = c.esp + 0x24u;  // 00452EA8 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00452EAC push eax
    Push(c, c.esi);  // 00452EAD push esi
    W32(c.esp + 0x60u, 0x7u);  // 00452EAE mov dword ptr [esp+0x60], 0x07
    CallAt(c, R32(0x9221DCu), 0x00452EBC);  // 00452EB6 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00452EBC add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00452EBF lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebx);  // 00452EC3 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x00452ECC);  // 00452EC7 call 0x0011D640
    c.eax = 0x75C3B1BCu;  // 00452ECC mov eax, 0x75C3B1BC
    Push(c, c.eax);  // 00452ED1 push eax
    Push(c, c.ecx);  // 00452ED2 push ecx
    c.eax = c.esp;  // 00452ED3 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00452ED5 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00452ED9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00452EE0);  // 00452EDB call 0x0011E570
    Push(c, c.esi);  // 00452EE0 push esi
    CallAt(c, R32(0x922540u), 0x00452EE7);  // 00452EE1 call [0x00922540]
    Push(c, c.ebp);  // 00452EE7 push ebp
    CallAt(c, R32(0x922540u), 0x00452EEE);  // 00452EE8 call [0x00922540]
    c.ecx = R32(c.esp + 0x54u);  // 00452EEE mov ecx, [esp+0x54]
    c.esp = c.esp + 0x10u;  // 00452EF2 add esp, 0x10
    c.edi = Pop(c);  // 00452EF5 pop edi
    c.esi = Pop(c);  // 00452EF6 pop esi
    c.ebp = Pop(c);  // 00452EF7 pop ebp
    W32(c.fs_base, c.ecx);  // 00452EF8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00452EFF pop ebx
    c.esp = c.esp + 0x40u;  // 00452F00 add esp, 0x40
    return Ret(c);  // 00452F03 ret
}

// BroLvl_prologue_Start_Event2ScaredDude (00455D70): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("event2"), Scr_WaitTill, Scr_StartThread_ent_vec_f_hash_PROLOGUE (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xB1F02979); threads of BroLvl_prologue_Event2ScaredDude; in an SEH frame, its script strings released
void BroLvl_prologue_Start_Event2ScaredDude(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00455D70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00455D76 push 0xFFFFFFFF
    Push(c, 0x33DAECu);  // 00455D78 push 0x33DAEC
    Push(c, c.eax);  // 00455D7D push eax
    c.eax = R32(0x921CBCu);  // 00455D7E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 00455D83 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00455D8A sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 00455D8F push esi
    if (ua != 0) {  // 00455D90 jz 0x00455D97
        c.eax = c.eax + 0x4u;  // 00455D92 add eax, 0x04
        goto loc_00455D99;  // 00455D95 jmp 0x00455D99
    }
    c.eax = 0u;  // 00455D97 xor eax, eax
loc_00455D99:
    c.esi = R32(c.eax);  // 00455D99 mov esi, [eax]
    Push(c, 0xCu);  // 00455D9B push 0x0C
    CallAt(c, R32(0x922928u), 0x00455DA3);  // 00455D9D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00455DA3 add esp, 0x04
    if (c.eax != 0) {  // 00455DA8 jz 0x00455DBC
        W32(c.eax, 0x7F5BA0u);  // 00455DAA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x43DD40u);  // 00455DB0 mov dword ptr [eax+0x04], 0x43DD40
        W32(c.eax + 0x8u, c.esi);  // 00455DB7 mov [eax+0x08], esi
        goto loc_00455DBE;  // 00455DBA jmp 0x00455DBE
    }
    c.eax = 0u;  // 00455DBC xor eax, eax
loc_00455DBE:
    Push(c, 0x0u);  // 00455DBE push 0x00
    Push(c, c.eax);  // 00455DC0 push eax
    Push(c, c.esi);  // 00455DC1 push esi
    Push(c, 0x0u);  // 00455DC2 push 0x00
    Push(c, 0x0u);  // 00455DC4 push 0x00
    Push(c, 0x0u);  // 00455DC6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00455DCE);  // 00455DC8 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00455DCE mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00455DD3 add esp, 0x18
    if (c.eax != 0) {  // 00455DD8 jz 0x00455DDF
        c.eax = c.eax + 0x4u;  // 00455DDA add eax, 0x04
        goto loc_00455DE1;  // 00455DDD jmp 0x00455DE1
    }
    c.eax = 0u;  // 00455DDF xor eax, eax
loc_00455DE1:
    c.esi = R32(c.eax);  // 00455DE1 mov esi, [eax]
    Push(c, 0xCu);  // 00455DE3 push 0x0C
    CallAt(c, R32(0x922928u), 0x00455DEB);  // 00455DE5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00455DEB add esp, 0x04
    if (c.eax != 0) {  // 00455DF0 jz 0x00455E04
        W32(c.eax, 0x7F5BA0u);  // 00455DF2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x44DE30u);  // 00455DF8 mov dword ptr [eax+0x04], 0x44DE30
        W32(c.eax + 0x8u, c.esi);  // 00455DFF mov [eax+0x08], esi
        goto loc_00455E06;  // 00455E02 jmp 0x00455E06
    }
    c.eax = 0u;  // 00455E04 xor eax, eax
loc_00455E06:
    Push(c, 0x0u);  // 00455E06 push 0x00
    Push(c, c.eax);  // 00455E08 push eax
    Push(c, c.esi);  // 00455E09 push esi
    Push(c, 0x0u);  // 00455E0A push 0x00
    Push(c, 0x0u);  // 00455E0C push 0x00
    Push(c, 0x0u);  // 00455E0E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00455E16);  // 00455E10 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00455E16 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00455E1B add esp, 0x18
    if (c.eax != 0) {  // 00455E20 jz 0x00455E27
        c.eax = c.eax + 0x4u;  // 00455E22 add eax, 0x04
        goto loc_00455E29;  // 00455E25 jmp 0x00455E29
    }
    c.eax = 0u;  // 00455E27 xor eax, eax
loc_00455E29:
    c.esi = R32(c.eax);  // 00455E29 mov esi, [eax]
    Push(c, 0xCu);  // 00455E2B push 0x0C
    CallAt(c, R32(0x922928u), 0x00455E33);  // 00455E2D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00455E33 add esp, 0x04
    if (c.eax != 0) {  // 00455E38 jz 0x00455E4C
        W32(c.eax, 0x7F5BA0u);  // 00455E3A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x433940u);  // 00455E40 mov dword ptr [eax+0x04], 0x433940
        W32(c.eax + 0x8u, c.esi);  // 00455E47 mov [eax+0x08], esi
        goto loc_00455E4E;  // 00455E4A jmp 0x00455E4E
    }
    c.eax = 0u;  // 00455E4C xor eax, eax
loc_00455E4E:
    Push(c, 0x0u);  // 00455E4E push 0x00
    Push(c, c.eax);  // 00455E50 push eax
    Push(c, c.esi);  // 00455E51 push esi
    Push(c, 0x0u);  // 00455E52 push 0x00
    Push(c, 0x0u);  // 00455E54 push 0x00
    Push(c, 0x0u);  // 00455E56 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00455E5E);  // 00455E58 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00455E5E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00455E63 add esp, 0x18
    if (c.eax != 0) {  // 00455E68 jz 0x00455E6F
        c.eax = c.eax + 0x4u;  // 00455E6A add eax, 0x04
        goto loc_00455E71;  // 00455E6D jmp 0x00455E71
    }
    c.eax = 0u;  // 00455E6F xor eax, eax
loc_00455E71:
    c.eax = R32(c.eax);  // 00455E71 mov eax, [eax]
    Push(c, 0xB1F02979u);  // 00455E73 push 0xB1F02979
    Push(c, c.eax);  // 00455E78 push eax
    CallAt(c, R32(0x9221A4u), 0x00455E7F);  // 00455E79 call [0x009221A4]
    c.eax = R32(0x921CBCu);  // 00455E7F mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x844u);  // 00455E84 mov ecx, [eax+0x844]
    c.esp = c.esp + 0x8u;  // 00455E8A add esp, 0x08
    if (c.ecx == 0x3DE9E603u) goto loc_00455FF2;  // 00455E93 jz 0x00455FF2
    Push(c, 0x7F8A20u);  // 00455E99 push 0x7F8A20
    c.ecx = c.esp + 0x8u;  // 00455E9E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00455EA7);  // 00455EA2 call 0x0011EB50
    Push(c, 0x0u);  // 00455EA7 push 0x00
    Push(c, 0x0u);  // 00455EA9 push 0x00
    Push(c, 0x0u);  // 00455EAB push 0x00
    c.eax = c.esp + 0x10u;  // 00455EAD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00455EB1 push 0xD786B4C
    Push(c, c.eax);  // 00455EB6 push eax
    W32(c.esp + 0x38u, 0x0u);  // 00455EB7 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x00455EC5);  // 00455EBF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00455EC5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00455EC8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00455ECC mov esi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00455ECE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00455EDB);  // 00455ED6 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00455EDB mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00455EE0 push eax
    Push(c, c.ecx);  // 00455EE1 push ecx
    c.eax = c.esp;  // 00455EE2 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00455EE4 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00455EE8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00455EEF);  // 00455EEA call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00455EEF mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00455EF4 add esp, 0x08
    if (c.eax != 0) {  // 00455EF9 jz 0x00455F00
        c.ecx = c.eax + 0x4u;  // 00455EFB lea ecx, [eax+0x04]
        goto loc_00455F02;  // 00455EFE jmp 0x00455F02
    }
    c.ecx = 0u;  // 00455F00 xor ecx, ecx
loc_00455F02:
    LoadSS(c, 0, R32(0x83EF00u));  // 00455F02 movss xmm0, dword ptr [0x0083EF00]
    c.edx = c.esp + 0x4u;  // 00455F0A lea edx, [esp+0x04]
    Push(c, c.edx);  // 00455F0E push edx
    c.eax = c.esp + 0xCu;  // 00455F0F lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00455F13 push eax
    c.edx = c.esp + 0x18u;  // 00455F14 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00455F18 push edx
    Push(c, c.ecx);  // 00455F19 push ecx
    c.ecx = R32(c.ecx);  // 00455F1A mov ecx, [ecx]
    c.eax = c.esp;  // 00455F1C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00455F1E mov [esp+0x1C], esp
    Push(c, 0x421B80u);  // 00455F22 push 0x421B80
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00455F27 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x7F8A1Cu));  // 00455F2D movss xmm0, dword ptr [0x007F8A1C]
    Push(c, 0x0u);  // 00455F35 push 0x00
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00455F37 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7F8A18u));  // 00455F3D movss xmm0, dword ptr [0x007F8A18]
    Push(c, 0x0u);  // 00455F45 push 0x00
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00455F47 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 00455F4D movss xmm0, dword ptr [0x0083ECD8]
    Push(c, 0x0u);  // 00455F55 push 0x00
    c.esi = 0x9DD1EAE1u;  // 00455F57 mov esi, 0x9DD1EAE1
    Push(c, 0x0u);  // 00455F5C push 0x00
    W32(c.esp + 0x28u, c.esi);  // 00455F5E mov [esp+0x28], esi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00455F62 movss [esp+0x3C], xmm0
    W32(c.eax, c.ecx);  // 00455F68 mov [eax], ecx
    CallAt(c, 0x0045AD10, 0x00455F6F);  // 00455F6A call 0x0045AD10
    c.eax = R32(0x921CBCu);  // 00455F6F mov eax, [0x00921CBC]
    c.esp = c.esp + 0x24u;  // 00455F74 add esp, 0x24
    if (c.eax != 0) {  // 00455F79 jz 0x00455F80
        c.ecx = c.eax + 0x4u;  // 00455F7B lea ecx, [eax+0x04]
        goto loc_00455F82;  // 00455F7E jmp 0x00455F82
    }
    c.ecx = 0u;  // 00455F80 xor ecx, ecx
loc_00455F82:
    LoadSS(c, 0, R32(0x83EF00u));  // 00455F82 movss xmm0, dword ptr [0x0083EF00]
    c.edx = c.esp + 0x8u;  // 00455F8A lea edx, [esp+0x08]
    Push(c, c.edx);  // 00455F8E push edx
    c.eax = c.esp + 0x8u;  // 00455F8F lea eax, [esp+0x08]
    Push(c, c.eax);  // 00455F93 push eax
    c.edx = c.esp + 0x18u;  // 00455F94 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00455F98 push edx
    Push(c, c.ecx);  // 00455F99 push ecx
    c.ecx = R32(c.ecx);  // 00455F9A mov ecx, [ecx]
    c.eax = c.esp;  // 00455F9C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00455F9E mov [esp+0x1C], esp
    Push(c, 0x421B80u);  // 00455FA2 push 0x421B80
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00455FA7 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x7F8A14u));  // 00455FAD movss xmm0, dword ptr [0x007F8A14]
    Push(c, 0x0u);  // 00455FB5 push 0x00
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00455FB7 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7F8A10u));  // 00455FBD movss xmm0, dword ptr [0x007F8A10]
    Push(c, 0x0u);  // 00455FC5 push 0x00
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00455FC7 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EF28u));  // 00455FCD movss xmm0, dword ptr [0x0083EF28]
    Push(c, 0x0u);  // 00455FD5 push 0x00
    Push(c, 0x0u);  // 00455FD7 push 0x00
    W32(c.esp + 0x2Cu, c.esi);  // 00455FD9 mov [esp+0x2C], esi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00455FDD movss [esp+0x3C], xmm0
    W32(c.eax, c.ecx);  // 00455FE3 mov [eax], ecx
    CallAt(c, 0x0045AD10, 0x00455FEA);  // 00455FE5 call 0x0045AD10
    c.eax = R32(0x921CBCu);  // 00455FEA mov eax, [0x00921CBC]
    c.esp = c.esp + 0x24u;  // 00455FEF add esp, 0x24
loc_00455FF2:
    if (c.eax != 0) {  // 00455FF4 jz 0x00455FFB
        c.eax = c.eax + 0x4u;  // 00455FF6 add eax, 0x04
        goto loc_00455FFD;  // 00455FF9 jmp 0x00455FFD
    }
    c.eax = 0u;  // 00455FFB xor eax, eax
loc_00455FFD:
    c.esi = R32(c.eax);  // 00455FFD mov esi, [eax]
    Push(c, 0xCu);  // 00455FFF push 0x0C
    CallAt(c, R32(0x922928u), 0x00456007);  // 00456001 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00456007 add esp, 0x04
    if (c.eax != 0) {  // 0045600C jz 0x00456020
        W32(c.eax, 0x7F5BA0u);  // 0045600E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4544B0u);  // 00456014 mov dword ptr [eax+0x04], 0x4544B0
        W32(c.eax + 0x8u, c.esi);  // 0045601B mov [eax+0x08], esi
        goto loc_00456022;  // 0045601E jmp 0x00456022
    }
    c.eax = 0u;  // 00456020 xor eax, eax
loc_00456022:
    Push(c, 0x0u);  // 00456022 push 0x00
    Push(c, c.eax);  // 00456024 push eax
    Push(c, c.esi);  // 00456025 push esi
    Push(c, 0x0u);  // 00456026 push 0x00
    Push(c, 0x0u);  // 00456028 push 0x00
    Push(c, 0x0u);  // 0045602A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00456032);  // 0045602C call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 00456032 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00456036 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00456039 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00456040 pop esi
    c.esp = c.esp + 0x24u;  // 00456041 add esp, 0x24
    return Ret(c);  // 00456044 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041FEC0) { decomp::BroLvl_prologue_GetTime_shellshocked_default(ctx); }
DECOMP_FUNC(0042E4A0) { decomp::BroLvl_prologue_Event4TigerDeath(ctx); }
DECOMP_FUNC(0042F640) { decomp::BroLvl_prologue_GetOrigin_Spawn_script_origin(ctx); }
DECOMP_FUNC(00431AD0) { decomp::BroLvl_prologue_RandomFloat_Wait_script_origin(ctx); }
DECOMP_FUNC(00437750) { decomp::BroLvl_prologue_GetTime_ScrSentient_SetInt_30(ctx); }
DECOMP_FUNC(0043D4F0) { decomp::BroLvl_prologue_EndOn_tank_firing_IsDefined_PROLOGUE(ctx); }
DECOMP_FUNC(0043DD40) { decomp::BroLvl_prologue_QueueNotify_SpawnGroup_437A90_event1_aa_1(ctx); }
DECOMP_FUNC(0043ED70) { decomp::BroLvl_prologue_Event3Chains(ctx); }
DECOMP_FUNC(00443270) { decomp::BroLvl_prologue_TankTargetsEvent3To4(ctx); }
DECOMP_FUNC(00448FB0) { decomp::BroLvl_prologue_ScrIface_Alloc_CreateThread_event5_axis_group1_ai(ctx); }
DECOMP_FUNC(0044DE30) { decomp::BroLvl_prologue_Event2ScaredDude(ctx); }
DECOMP_FUNC(00450700) { decomp::BroLvl_prologue_Event1Truck(ctx); }
DECOMP_FUNC(004520F0) { decomp::BroLvl_prologue_Wait_HudSetTextByHash_InitShrimps_event1_drones3e(ctx); }
DECOMP_FUNC(00452B90) { decomp::BroLvl_prologue_SpawnVehicleDrone_GetTagOrigin_ARPL_StukaBy_New_1(ctx); }
DECOMP_FUNC(00455D70) { decomp::BroLvl_prologue_Start_Event2ScaredDude(ctx); }
