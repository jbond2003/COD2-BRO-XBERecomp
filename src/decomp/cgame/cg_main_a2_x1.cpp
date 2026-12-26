// cgame/cg_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// CG_DrawWhiteString (00275F40)
// CG_DrawWhiteStringFont5 / 4 (eax and three stack words: x, y, alpha): white text (colour 1, 1, 1, alpha in the
// frame) at scale 1/3 (0x3eaaaaab), y moved by 0x83ebb8 - 0x83eba8, font 5 (size 8, style 0) or 4 (size 16, style 3)
void CG_DrawWhiteString(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00275F40 sub esp, 0x10
    LoadSS(c, 0, R32(0x83EB20u));  // 00275F43 movss xmm0, dword ptr [0x0083EB20]
    c.edx = R32(c.esp + 0x14u);  // 00275F4B mov edx, [esp+0x14]
    Push(c, 0x0u);  // 00275F4F push 0x00
    Push(c, 0x0u);  // 00275F51 push 0x00
    Push(c, 0x41000000u);  // 00275F53 push 0x41000000
    Push(c, c.eax);  // 00275F58 push eax
    c.ecx = c.esp + 0x10u;  // 00275F59 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00275F5D push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00275F5E movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00275F64 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00275F6A movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00275F70 movss xmm0, dword ptr [esp+0x30]
    Push(c, 0x3EAAAAABu);  // 00275F76 push 0x3EAAAAAB
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00275F7B movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00275F81 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBB8u));  // 00275F87 addss xmm0, [0x0083EBB8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBA8u);  // 00275F8F subss xmm0, [0x0083EBA8]
    Push(c, 0x5u);  // 00275F97 push 0x05
    Push(c, c.ecx);  // 00275F99 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00275F9A movss [esp], xmm0
    Push(c, c.edx);  // 00275F9F push edx
    CallAt(c, R32(0x928578u), 0x00275FA6);  // 00275FA0 call [0x00928578]
    c.esp = c.esp + 0x34u;  // 00275FA6 add esp, 0x34
    return Ret(c);  // 00275FA9 ret
}

// CG_DrawWhiteString_00275FF0 (00275FF0)
// CG_DrawWhiteStringFont5 / 4 (eax and three stack words: x, y, alpha): white text (colour 1, 1, 1, alpha in the
// frame) at scale 1/3 (0x3eaaaaab), y moved by 0x83ebb8 - 0x83eba8, font 5 (size 8, style 0) or 4 (size 16, style 3)
void CG_DrawWhiteString_00275FF0(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00275FF0 sub esp, 0x10
    LoadSS(c, 0, R32(0x83EB20u));  // 00275FF3 movss xmm0, dword ptr [0x0083EB20]
    c.edx = R32(c.esp + 0x14u);  // 00275FFB mov edx, [esp+0x14]
    Push(c, 0x3u);  // 00275FFF push 0x03
    Push(c, 0x0u);  // 00276001 push 0x00
    Push(c, 0x41800000u);  // 00276003 push 0x41800000
    Push(c, c.eax);  // 00276008 push eax
    c.ecx = c.esp + 0x10u;  // 00276009 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0027600D push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0027600E movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00276014 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0027601A movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00276020 movss xmm0, dword ptr [esp+0x30]
    Push(c, 0x3EAAAAABu);  // 00276026 push 0x3EAAAAAB
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0027602B movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00276031 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBB8u));  // 00276037 addss xmm0, [0x0083EBB8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBA8u);  // 0027603F subss xmm0, [0x0083EBA8]
    Push(c, 0x4u);  // 00276047 push 0x04
    Push(c, c.ecx);  // 00276049 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0027604A movss [esp], xmm0
    Push(c, c.edx);  // 0027604F push edx
    CallAt(c, R32(0x928578u), 0x00276056);  // 00276050 call [0x00928578]
    c.esp = c.esp + 0x34u;  // 00276056 add esp, 0x34
    return Ret(c);  // 00276059 ret
}

// CG_DrawTextScaled (00276060)
// CG_DrawTextScaled (eax: style 3 when set; ecx: the colour, or white in the frame; edx: 0 to scale to the screen;
// xmm1: the size; the stack: x, y, text, max chars, font... as the renderer's text draw takes them): y moved down by
// size x 0x83ebc0, scale size x 0x83ebbc; unscaled (edx 0) x, y, the fourth word and the scale divided by the screen
// scale (0x9758b8, 0x9758bc) in place. The adjusted words are written back over the caller's arguments, as the game
// does
void CG_DrawTextScaled(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x14u;  // 00276060 sub esp, 0x14
    ua = c.edx;
    LoadSS(c, 0, R32(0x83EB20u));  // 00276065 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[2] = c.xmm[1];  // 0027606D movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBC0u));  // 00276070 mulss xmm2, [0x0083EBC0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBBCu));  // 00276078 mulss xmm1, [0x0083EBBC]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x1Cu));  // 00276080 addss xmm2, [esp+0x1C]
    c.xmm[3] = c.xmm[1];  // 00276086 movaps xmm3, xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00276089 movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0027608F movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00276095 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0027609B movss [esp+0x10], xmm0
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 002760A1 movss [esp+0x1C], xmm2
    W32(c.esp, c.xmm[3].u[0]);  // 002760A7 movss [esp], xmm3
    if (ua == 0) {  // 002760AC jnz 0x002760F2
        c.xmm[1] = c.xmm[0];  // 002760AE movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] / F(0x9758B8u);  // 002760B1 divss xmm1, [0x009758B8]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x9758BCu);  // 002760B9 divss xmm0, [0x009758BC]
        c.xmm[4] = c.xmm[1];  // 002760C1 movaps xmm4, xmm1
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x18u));  // 002760C4 mulss xmm4, [esp+0x18]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 002760CA mulss xmm1, [esp+0x24]
        W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 002760D0 movss [esp+0x18], xmm4
        c.xmm[4] = c.xmm[0];  // 002760D6 movaps xmm4, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 002760D9 mulss xmm4, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002760DD mulss xmm0, xmm3
        W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 002760E1 movss [esp+0x1C], xmm4
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002760E7 movss [esp+0x24], xmm1
        W32(c.esp, c.xmm[0].u[0]);  // 002760ED movss [esp], xmm0
    }
    if (c.ecx == 0) {  // 002760F4 jnz 0x002760FA
        c.ecx = c.esp + 0x4u;  // 002760F6 lea ecx, [esp+0x04]
    }
    c.edx = R32(c.esp + 0x24u);  // 002760FA mov edx, [esp+0x24]
    c.eax = 0u - c.eax;  // 002760FE neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 00276100 sbb eax, eax
    c.eax = c.eax & 0x3u;  // 00276102 and eax, 0x03
    Push(c, c.eax);  // 00276105 push eax
    c.eax = R32(c.esp + 0x2Cu);  // 00276106 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 0027610A push eax
    c.eax = R32(c.esp + 0x28u);  // 0027610B mov eax, [esp+0x28]
    Push(c, c.edx);  // 0027610F push edx
    c.edx = R32(c.esp + 0x28u);  // 00276110 mov edx, [esp+0x28]
    Push(c, c.eax);  // 00276114 push eax
    c.eax = R32(c.esp + 0x28u);  // 00276115 mov eax, [esp+0x28]
    Push(c, c.ecx);  // 00276119 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0027611A mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0027611E push ecx
    Push(c, 0x5u);  // 0027611F push 0x05
    Push(c, c.edx);  // 00276121 push edx
    Push(c, c.eax);  // 00276122 push eax
    CallAt(c, R32(0x928578u), 0x00276129);  // 00276123 call [0x00928578]
    c.esp = c.esp + 0x38u;  // 00276129 add esp, 0x38
    return Ret(c);  // 0027612C ret
}

// CG_ScoresUp_f (002766A0)
// "+scores" released: the scores (0x973a78) hidden, the time noted (0x973a7c); eax as the game leaves it
void CG_ScoresUp_f(X86Context& c) {
    c.eax = R32(0x973A78u);  // 002766A0 mov eax, [0x00973A78]
    if (c.eax != 0) {  // 002766A7 jz 0x002766BD
        c.eax = R32(0x97253Cu);  // 002766A9 mov eax, [0x0097253C]
        W32(0x973A78u, 0x0u);  // 002766AE mov dword ptr [0x00973A78], 0x00
        W32(0x973A7Cu, c.eax);  // 002766B8 mov [0x00973A7C], eax
    }
    return Ret(c);  // 002766BD ret
}

// CG_WriteSaveState (00276B10)
// the save game: for each client (1..0x95f4d4, records of 0xc4 bytes from 0x9760ec) its byte at +4 and dword at +0,
// then 0x972f00 (0x60 bytes) and 0x97300c (0x90 bytes), through the save writer (0x2a84e0: edx the interface
// 0x95f50c; 0x14, data, size)
void CG_WriteSaveState(X86Context& c) {
    c.eax = R32(0x95F4D4u);  // 00276B10 mov eax, [0x0095F4D4]
    Push(c, c.edi);  // 00276B15 push edi
    c.edi = 0x1u;  // 00276B16 mov edi, 0x01
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_00276B5C;  // 00276B1D jl 0x00276B5C
    Push(c, c.esi);  // 00276B1F push esi
    c.esi = 0x9760ECu;  // 00276B20 mov esi, 0x9760EC
loc_00276B25:
    c.edx = R32(0x95F50Cu);  // 00276B25 mov edx, [0x0095F50C]
    Push(c, 0x1u);  // 00276B2B push 0x01
    c.eax = c.esi + 0x4u;  // 00276B2D lea eax, [esi+0x04]
    Push(c, c.eax);  // 00276B30 push eax
    Push(c, 0x14u);  // 00276B31 push 0x14
    CallAt(c, 0x002A84E0, 0x00276B38);  // 00276B33 call 0x002A84E0
    c.edx = R32(0x95F50Cu);  // 00276B38 mov edx, [0x0095F50C]
    Push(c, 0x4u);  // 00276B3E push 0x04
    Push(c, c.esi);  // 00276B40 push esi
    Push(c, 0x14u);  // 00276B41 push 0x14
    CallAt(c, 0x002A84E0, 0x00276B48);  // 00276B43 call 0x002A84E0
    c.eax = R32(0x95F4D4u);  // 00276B48 mov eax, [0x0095F4D4]
    c.esp = c.esp + 0x18u;  // 00276B4D add esp, 0x18
    c.edi = c.edi + 1u;  // 00276B50 inc edi
    c.esi = c.esi + 0xC4u;  // 00276B51 add esi, 0xC4
    if (int32_t(c.edi) <= int32_t(c.eax)) goto loc_00276B25;  // 00276B59 jle 0x00276B25
    c.esi = Pop(c);  // 00276B5B pop esi
loc_00276B5C:
    c.edx = R32(0x95F50Cu);  // 00276B5C mov edx, [0x0095F50C]
    Push(c, 0x60u);  // 00276B62 push 0x60
    Push(c, 0x972F00u);  // 00276B64 push 0x972F00
    Push(c, 0x14u);  // 00276B69 push 0x14
    CallAt(c, 0x002A84E0, 0x00276B70);  // 00276B6B call 0x002A84E0
    c.edx = R32(0x95F50Cu);  // 00276B70 mov edx, [0x0095F50C]
    Push(c, 0x90u);  // 00276B76 push 0x90
    Push(c, 0x97300Cu);  // 00276B7B push 0x97300C
    Push(c, 0x14u);  // 00276B80 push 0x14
    CallAt(c, 0x002A84E0, 0x00276B87);  // 00276B82 call 0x002A84E0
    c.esp = c.esp + 0x18u;  // 00276B87 add esp, 0x18
    c.edi = Pop(c);  // 00276B8A pop edi
    return Ret(c);  // 00276B8B ret
}

// CG_SaveViewModelAnimTrees (00276B90)
// every weapon in use (bg_lastWeaponIndex 0x95f4d4 of them, 0xc4 bytes each from 0x97606c, +0x84 set) must have its
// view model's anim tree (+0): a Com_Error (ERR_DROP) otherwise
void CG_SaveViewModelAnimTrees(X86Context& c) {
    c.ecx = R32(0x95F4D4u);  // 00276B90 mov ecx, [0x0095F4D4]
    if (int32_t(c.ecx) < int32_t(0x1u)) goto loc_00276BC6;  // 00276B99 jl 0x00276BC6
    c.eax = 0x97606Cu;  // 00276B9B mov eax, 0x97606C
loc_00276BA0:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x84u)));  // 00276BA0 mov dl, byte ptr [eax+0x84]
    if ((c.edx & 0xFF) == 0) goto loc_00276BBE;  // 00276BA8 jz 0x00276BBE
    if (R32(c.eax) != 0x0u) goto loc_00276BBE;  // 00276BAD jnz 0x00276BBE
    Push(c, 0x8387F8u);  // 00276BAF push 0x8387F8
    Push(c, 0x1u);  // 00276BB4 push 0x01
    CallAt(c, 0x002938F0, 0x00276BBB);  // 00276BB6 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 00276BBB add esp, 0x08
loc_00276BBE:
    c.eax = c.eax + 0xC4u;  // 00276BBE add eax, 0xC4
    c.ecx = c.ecx - 1u;  // 00276BC3 dec ecx
    if (c.ecx != 0) goto loc_00276BA0;  // 00276BC4 jnz 0x00276BA0
loc_00276BC6:
    return Ret(c);  // 00276BC6 ret
}

// CG_BobCycleVertical (00276D00)
// the view bob's side to side at this point of the bob cycle
void CG_BobCycleVertical(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 00276D00 push ecx
    c.eax = R32(0x9725F8u);  // 00276D01 mov eax, [0x009725F8]
    if (c.eax == R32(0x972970u)) {  // 00276D0C jnz 0x00276D18
        LoadSS(c, 0, R32(0x94AA90u));  // 00276D0E movss xmm0, dword ptr [0x0094AA90]
        goto loc_00276D30;  // 00276D16 jmp 0x00276D30
    }
    ua = c.eax; ub = R32(0x972974u);
    LoadSS(c, 0, R32(0x947E80u));  // 00276D1E movss xmm0, dword ptr [0x00947E80]
    if (ua == ub) goto loc_00276D30;  // 00276D26 jz 0x00276D30
    LoadSS(c, 0, R32(0x94A6A0u));  // 00276D28 movss xmm0, dword ptr [0x0094A6A0]
loc_00276D30:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 00276D30 mulss xmm0, [esp+0x0C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp, c.xmm[0].u[0]);  // 00276D39 movss [esp], xmm0
    if (fa > fb) {  // 00276D3E jbe 0x00276D45
        W32(c.esp, c.xmm[1].u[0]);  // 00276D40 movss [esp], xmm1
    }
    x87_push(c, double(F(c.esp + 0x8u)));  // 00276D45 fld [esp+0x08]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 00276D49 fsin
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00276D4B fmul [esp]
    c.ecx = Pop(c);  // 00276D4E pop ecx
    return Ret(c);  // 00276D4F ret
}

// CG_BobCycleLateral (00276D50)
// the view bob's up and down at this point of the bob cycle (x87, as the game returns it)
void CG_BobCycleLateral(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 00276D50 push ecx
    c.eax = R32(0x9725F8u);  // 00276D51 mov eax, [0x009725F8]
    if (c.eax == R32(0x972970u)) {  // 00276D5C jnz 0x00276D68
        LoadSS(c, 0, R32(0x94AA90u));  // 00276D5E movss xmm0, dword ptr [0x0094AA90]
        goto loc_00276D80;  // 00276D66 jmp 0x00276D80
    }
    ua = c.eax; ub = R32(0x972974u);
    LoadSS(c, 0, R32(0x947E80u));  // 00276D6E movss xmm0, dword ptr [0x00947E80]
    if (ua == ub) goto loc_00276D80;  // 00276D76 jz 0x00276D80
    LoadSS(c, 0, R32(0x94A6A0u));  // 00276D78 movss xmm0, dword ptr [0x0094A6A0]
loc_00276D80:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 00276D80 mulss xmm0, [esp+0x0C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp, c.xmm[0].u[0]);  // 00276D89 movss [esp], xmm0
    if (fa > fb) {  // 00276D8E jbe 0x00276D95
        W32(c.esp, c.xmm[1].u[0]);  // 00276D90 movss [esp], xmm1
    }
    x87_push(c, double(F(c.esp + 0x8u)));  // 00276D95 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83100Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00276D99 fmul [0x0083100C]
    { uint32_t ea = (uint32_t)(0x83ED0Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00276D9F fadd [0x0083ED0C]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 00276DA5 fsin
    { uint32_t ea = (uint32_t)(0x83ECA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00276DA7 fmul [0x0083ECA0]
    x87_push(c, double(F(c.esp + 0x8u)));  // 00276DAD fld [esp+0x08]
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00276DB1 fadd st0, st0
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 00276DB3 fsin
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00276DB5 fxch st1
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00276DB7 fxch st1
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00276DB9 faddp st1, st0
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00276DBB fmul [esp]
    { uint32_t ea = (uint32_t)(0x83EB58u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00276DBE fmul [0x0083EB58]
    c.ecx = Pop(c);  // 00276DC4 pop ecx
    return Ret(c);  // 00276DC5 ret
}

// HudElem_FormatTenthsTimer (00277850)
// the timer as text with tenths, "m:ss.t" or "h:mm:ss.t"
void HudElem_FormatTenthsTimer(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00277850 push esi
    Push(c, c.edi);  // 00277851 push edi
    CallAt(c, 0x00275D00, 0x00277857);  // 00277852 call 0x00275D00
    c.ecx = c.eax;  // 00277857 mov ecx, eax
    c.eax = 0x51EB851Fu;  // 00277859 mov eax, 0x51EB851F
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0027785E imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 00277860 sar edx, 0x05
    c.ecx = c.edx;  // 00277863 mov ecx, edx
    c.ecx = c.ecx >> 31u;  // 00277865 shr ecx, 0x1F
    c.ecx = c.ecx + c.edx;  // 00277868 add ecx, edx
    c.eax = 0x7482296Bu;  // 0027786A mov eax, 0x7482296B
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0027786F imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 14u);  // 00277871 sar edx, 0x0E
    c.esi = c.edx;  // 00277874 mov esi, edx
    c.esi = c.esi >> 31u;  // 00277876 shr esi, 0x1F
    c.esi = c.esi + c.edx;  // 00277879 add esi, edx
    c.eax = c.esi;  // 0027787B mov eax, esi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFFFF7360u));  // 0027787D imul eax, eax, 0xFFFF7360
    c.ecx = c.ecx + c.eax;  // 00277883 add ecx, eax
    c.eax = 0x1B4E81B5u;  // 00277885 mov eax, 0x1B4E81B5
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0027788A imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 6u);  // 0027788C sar edx, 0x06
    c.edi = c.edx;  // 0027788F mov edi, edx
    c.edi = c.edi >> 31u;  // 00277891 shr edi, 0x1F
    c.edi = c.edi + c.edx;  // 00277894 add edi, edx
    c.edx = c.edi;  // 00277896 mov edx, edi
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0xFFFFFDA8u));  // 00277898 imul edx, edx, 0xFFFFFDA8
    c.ecx = c.ecx + c.edx;  // 0027789E add ecx, edx
    c.eax = 0x66666667u;  // 002778A0 mov eax, 0x66666667
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002778A5 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 002778A7 sar edx, 0x02
    c.eax = c.edx;  // 002778AA mov eax, edx
    c.eax = c.eax >> 31u;  // 002778AC shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 002778AF add eax, edx
    c.edx = c.eax + c.eax * 4;  // 002778B1 lea edx, [eax+eax*4]
    c.edx = c.edx << 1u;  // 002778B4 shl edx, 0x01
    c.ecx = c.ecx - c.edx;  // 002778B6 sub ecx, edx
    ua = c.esi;
    Push(c, c.ecx);  // 002778BA push ecx
    Push(c, c.eax);  // 002778BB push eax
    Push(c, c.edi);  // 002778BC push edi
    if (ua != 0) {  // 002778BD jz 0x002778D0
        Push(c, c.esi);  // 002778BF push esi
        Push(c, 0x839950u);  // 002778C0 push 0x839950
        CallAt(c, 0x002A93D0, 0x002778CA);  // 002778C5 call 0x002A93D0
        c.esp = c.esp + 0x14u;  // 002778CA add esp, 0x14
        c.edi = Pop(c);  // 002778CD pop edi
        c.esi = Pop(c);  // 002778CE pop esi
        return Ret(c);  // 002778CF ret
    }
    Push(c, 0x839944u);  // 002778D0 push 0x839944
    CallAt(c, 0x002A93D0, 0x002778DA);  // 002778D5 call 0x002A93D0
    c.esp = c.esp + 0x10u;  // 002778DA add esp, 0x10
    c.edi = Pop(c);  // 002778DD pop edi
    c.esi = Pop(c);  // 002778DE pop esi
    return Ret(c);  // 002778DF ret
}

// HudElem_FormatTimer (002778E0)
// the timer as text, "m:ss" or "h:mm:ss"
void HudElem_FormatTimer(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002778E0 push esi
    CallAt(c, 0x00275D00, 0x002778E6);  // 002778E1 call 0x00275D00
    c.ecx = c.eax;  // 002778E6 mov ecx, eax
    c.eax = 0x10624DD3u;  // 002778E8 mov eax, 0x10624DD3
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002778ED imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 6u);  // 002778EF sar edx, 0x06
    c.ecx = c.edx;  // 002778F2 mov ecx, edx
    c.ecx = c.ecx >> 31u;  // 002778F4 shr ecx, 0x1F
    c.ecx = c.ecx + c.edx;  // 002778F7 add ecx, edx
    c.eax = 0x91A2B3C5u;  // 002778F9 mov eax, 0x91A2B3C5
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002778FE imul ecx
    c.edx = c.edx + c.ecx;  // 00277900 add edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 11u);  // 00277902 sar edx, 0x0B
    c.esi = c.edx;  // 00277905 mov esi, edx
    c.esi = c.esi >> 31u;  // 00277907 shr esi, 0x1F
    c.esi = c.esi + c.edx;  // 0027790A add esi, edx
    c.eax = c.esi;  // 0027790C mov eax, esi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFFFFF1F0u));  // 0027790E imul eax, eax, 0xFFFFF1F0
    c.ecx = c.ecx + c.eax;  // 00277914 add ecx, eax
    c.eax = 0x88888889u;  // 00277916 mov eax, 0x88888889
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0027791B imul ecx
    c.edx = c.edx + c.ecx;  // 0027791D add edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 0027791F sar edx, 0x05
    c.eax = c.edx;  // 00277922 mov eax, edx
    c.eax = c.eax >> 31u;  // 00277924 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 00277927 add eax, edx
    c.edx = c.eax;  // 00277929 mov edx, eax
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x3Cu));  // 0027792B imul edx, edx, 0x3C
    c.ecx = c.ecx - c.edx;  // 0027792E sub ecx, edx
    ua = c.esi;
    Push(c, c.ecx);  // 00277932 push ecx
    Push(c, c.eax);  // 00277933 push eax
    if (ua != 0) {  // 00277934 jz 0x00277946
        Push(c, c.esi);  // 00277936 push esi
        Push(c, 0x839968u);  // 00277937 push 0x839968
        CallAt(c, 0x002A93D0, 0x00277941);  // 0027793C call 0x002A93D0
        c.esp = c.esp + 0x10u;  // 00277941 add esp, 0x10
        c.esi = Pop(c);  // 00277944 pop esi
        return Ret(c);  // 00277945 ret
    }
    Push(c, 0x839960u);  // 00277946 push 0x839960
    CallAt(c, 0x002A93D0, 0x00277950);  // 0027794B call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 00277950 add esp, 0x0C
    c.esi = Pop(c);  // 00277953 pop esi
    return Ret(c);  // 00277954 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00275F40) { decomp::exact::CG_DrawWhiteString(ctx); }
DECOMP_FUNC(00275FF0) { decomp::exact::CG_DrawWhiteString_00275FF0(ctx); }
DECOMP_FUNC(00276060) { decomp::exact::CG_DrawTextScaled(ctx); }
DECOMP_FUNC(002766A0) { decomp::exact::CG_ScoresUp_f(ctx); }
DECOMP_FUNC(00276B10) { decomp::exact::CG_WriteSaveState(ctx); }
DECOMP_FUNC(00276B90) { decomp::exact::CG_SaveViewModelAnimTrees(ctx); }
DECOMP_FUNC(00276D00) { decomp::exact::CG_BobCycleVertical(ctx); }
DECOMP_FUNC(00276D50) { decomp::exact::CG_BobCycleLateral(ctx); }
DECOMP_FUNC(00277850) { decomp::exact::HudElem_FormatTenthsTimer(ctx); }
DECOMP_FUNC(002778E0) { decomp::exact::HudElem_FormatTimer(ctx); }
