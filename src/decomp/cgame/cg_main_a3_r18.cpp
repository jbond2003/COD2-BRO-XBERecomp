// cgame / cg_main, agent 3 round 18: small functions (0x234B90, 0x234BA0, 0x2757A0, 0x2757C0, 0x275810, 0x275F00,
// 0x275FB0, 0x277970, 0x277A50, 0x277B10, 0x27D0B0, 0x2C3930).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a3_r18(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r18(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r18(c, 0));
    x87_pop(c);
}

// CG_CallImport2C (00234B90): (eax) the cgame import at 0x92852C called
void CG_CallImport2C(X86Context& c) {
    Push(c, c.eax);  // 00234B90 push eax
    CallAt(c, R32(0x92852Cu), 0x00234B97);  // 00234B91 call [0x0092852C]
    c.ecx = Pop(c);  // 00234B97 pop ecx
    return Ret(c);  // 00234B98 ret
}

// CG_CallImport24 (00234BA0): (eax) the cgame import at 0x928524 called
void CG_CallImport24(X86Context& c) {
    Push(c, c.eax);  // 00234BA0 push eax
    CallAt(c, R32(0x928524u), 0x00234BA7);  // 00234BA1 call [0x00928524]
    c.ecx = Pop(c);  // 00234BA7 pop ecx
    return Ret(c);  // 00234BA8 ret
}

// CG_CallImport54 (002757A0): (eax, ecx, edx; three arguments) the import at 0x928554 called
void CG_CallImport54(X86Context& c) {
    Push(c, c.eax);  // 002757A0 push eax
    c.eax = R32(c.esp + 0x10u);  // 002757A1 mov eax, [esp+0x10]
    Push(c, c.ecx);  // 002757A5 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 002757A6 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 002757AA push edx
    c.edx = R32(c.esp + 0x10u);  // 002757AB mov edx, [esp+0x10]
    Push(c, c.eax);  // 002757AF push eax
    Push(c, c.ecx);  // 002757B0 push ecx
    Push(c, c.edx);  // 002757B1 push edx
    CallAt(c, R32(0x928554u), 0x002757B8);  // 002757B2 call [0x00928554]
    c.esp = c.esp + 0x18u;  // 002757B8 add esp, 0x18
    return Ret(c);  // 002757BB ret
}

// CG_CallImport3C (002757C0): (eax, ecx, edx) the import at 0x92853C called
void CG_CallImport3C(X86Context& c) {
    Push(c, c.eax);  // 002757C0 push eax
    Push(c, c.ecx);  // 002757C1 push ecx
    Push(c, c.edx);  // 002757C2 push edx
    CallAt(c, R32(0x92853Cu), 0x002757C9);  // 002757C3 call [0x0092853C]
    c.esp = c.esp + 0xCu;  // 002757C9 add esp, 0x0C
    return Ret(c);  // 002757CC ret
}

// CG_CallImport78 (00275810): (eax, ecx, edx; arguments) the import at 0x928578 called
void CG_CallImport78(X86Context& c) {
    c.eax = R32(c.esp + 0x24u);  // 00275810 mov eax, [esp+0x24]
    Push(c, c.eax);  // 00275814 push eax
    c.eax = R32(c.esp + 0x24u);  // 00275815 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 00275819 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0027581A mov ecx, [esp+0x24]
    Push(c, c.edx);  // 0027581E push edx
    c.edx = R32(c.esp + 0x24u);  // 0027581F mov edx, [esp+0x24]
    Push(c, c.eax);  // 00275823 push eax
    c.eax = R32(c.esp + 0x24u);  // 00275824 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 00275828 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 00275829 mov ecx, [esp+0x24]
    Push(c, c.edx);  // 0027582D push edx
    c.edx = R32(c.esp + 0x24u);  // 0027582E mov edx, [esp+0x24]
    Push(c, c.eax);  // 00275832 push eax
    c.eax = R32(c.esp + 0x24u);  // 00275833 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 00275837 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 00275838 mov ecx, [esp+0x24]
    Push(c, c.edx);  // 0027583C push edx
    Push(c, c.eax);  // 0027583D push eax
    Push(c, c.ecx);  // 0027583E push ecx
    CallAt(c, R32(0x928534u), 0x00275845);  // 0027583F call [0x00928534]
    c.esp = c.esp + 0x2Cu;  // 00275845 add esp, 0x2C
    return Ret(c);  // 00275848 ret
}

// CG_DrawSmallText (00275F00): (eax, ecx, xmm0; the text) the text drawn (0x928578) at the small size
void CG_DrawSmallText(X86Context& c) {
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBB8u));  // 00275F00 addss xmm0, [0x0083EBB8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBA8u);  // 00275F08 subss xmm0, [0x0083EBA8]
    c.edx = R32(c.esp + 0x4u);  // 00275F10 mov edx, [esp+0x04]
    Push(c, 0x0u);  // 00275F14 push 0x00
    Push(c, 0x0u);  // 00275F16 push 0x00
    Push(c, 0x41000000u);  // 00275F18 push 0x41000000
    Push(c, c.eax);  // 00275F1D push eax
    Push(c, c.ecx);  // 00275F1E push ecx
    Push(c, 0x3EAAAAABu);  // 00275F1F push 0x3EAAAAAB
    Push(c, 0x5u);  // 00275F24 push 0x05
    Push(c, c.ecx);  // 00275F26 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00275F27 movss [esp], xmm0
    Push(c, c.edx);  // 00275F2C push edx
    CallAt(c, R32(0x928578u), 0x00275F33);  // 00275F2D call [0x00928578]
    c.esp = c.esp + 0x24u;  // 00275F33 add esp, 0x24
    return Ret(c);  // 00275F36 ret
}

// CG_DrawBigText (00275FB0): (eax, ecx, xmm0; the text) the text drawn at the big size
void CG_DrawBigText(X86Context& c) {
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBB8u));  // 00275FB0 addss xmm0, [0x0083EBB8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBA8u);  // 00275FB8 subss xmm0, [0x0083EBA8]
    c.edx = R32(c.esp + 0x4u);  // 00275FC0 mov edx, [esp+0x04]
    Push(c, 0x3u);  // 00275FC4 push 0x03
    Push(c, 0x0u);  // 00275FC6 push 0x00
    Push(c, 0x41800000u);  // 00275FC8 push 0x41800000
    Push(c, c.eax);  // 00275FCD push eax
    Push(c, c.ecx);  // 00275FCE push ecx
    Push(c, 0x3EAAAAABu);  // 00275FCF push 0x3EAAAAAB
    Push(c, 0x4u);  // 00275FD4 push 0x04
    Push(c, c.ecx);  // 00275FD6 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00275FD7 movss [esp], xmm0
    Push(c, c.edx);  // 00275FDC push edx
    CallAt(c, R32(0x928578u), 0x00275FE3);  // 00275FDD call [0x00928578]
    c.esp = c.esp + 0x24u;  // 00275FE3 add esp, 0x24
    return Ret(c);  // 00275FE6 ret
}

// CG_DrawScaledPic (00277970): (arguments) a picture drawn scaled by the screen (0x9758B8)
void CG_DrawScaledPic(X86Context& c) {
    c.ecx = R32(c.esp + 0x20u);  // 00277970 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x1Cu);  // 00277974 mov edx, [esp+0x1C]
    LoadSS(c, 0, R32(0x9758BCu));  // 00277978 movss xmm0, dword ptr [0x009758BC]
    Push(c, c.eax);  // 00277980 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 00277981 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 00277985 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00277986 mov ecx, [esp+0x1C]
    Push(c, c.edx);  // 0027798A push edx
    Push(c, c.eax);  // 0027798B push eax
    Push(c, c.ecx);  // 0027798C push ecx
    c.esp = c.esp - 0x10u;  // 0027798D sub esp, 0x10
    c.xmm[1] = c.xmm[0];  // 00277990 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x34u));  // 00277993 mulss xmm1, [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 00277999 mulss xmm0, [esp+0x2C]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0027799F movss [esp+0x0C], xmm1
    LoadSS(c, 1, R32(0x9758B8u));  // 002779A5 movss xmm1, dword ptr [0x009758B8]
    c.xmm[2] = c.xmm[1];  // 002779AD movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x30u));  // 002779B0 mulss xmm2, [esp+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 002779B6 mulss xmm1, [esp+0x28]
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 002779BC movss [esp+0x08], xmm2
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002779C2 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 002779C8 movss [esp], xmm1
    CallAt(c, R32(0x928530u), 0x002779D3);  // 002779CD call [0x00928530]
    c.esp = c.esp + 0x24u;  // 002779D3 add esp, 0x24
    return Ret(c);  // 002779D6 ret
}

// CG_DrawScaledRect (00277A50): (arguments) a rectangle drawn scaled
void CG_DrawScaledRect(X86Context& c) {
    x87_push(c, double(F(0x9758BCu)));  // 00277A50 fld [0x009758BC]
    c.eax = R32(0x975C3Cu);  // 00277A56 mov eax, [0x00975C3C]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00277A5B fmul [esp+0x08]
    LoadSS(c, 0, R32(0x9758B8u));  // 00277A5F movss xmm0, dword ptr [0x009758B8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4u));  // 00277A67 mulss xmm0, [esp+0x04]
    Push(c, c.ebx);  // 00277A6D push ebx
    FstpF_a3_r18(c, c.esp + 0xCu);  // 00277A6E fstp [esp+0x0C]
    Push(c, c.esi);  // 00277A72 push esi
    x87_push(c, double(F(0x9758B8u)));  // 00277A73 fld [0x009758B8]
    c.ecx = R32(c.esp + 0x10u);  // 00277A79 mov ecx, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00277A7D fmul [esp+0x14]
    Push(c, c.edi);  // 00277A81 push edi
    Push(c, c.eax);  // 00277A82 push eax
    Push(c, 0x0u);  // 00277A83 push 0x00
    FstpF_a3_r18(c, c.esp + 0x20u);  // 00277A85 fstp [esp+0x20]
    Push(c, 0x0u);  // 00277A89 push 0x00
    x87_push(c, double(F(0x9758BCu)));  // 00277A8B fld [0x009758BC]
    c.edi = R32(c.esp + 0x24u);  // 00277A91 mov edi, [esp+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00277A95 fmul [esp+0x2C]
    Push(c, 0x0u);  // 00277A99 push 0x00
    Push(c, 0x0u);  // 00277A9B push 0x00
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00277A9D movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x9758BCu));  // 00277AA3 movss xmm0, dword ptr [0x009758BC]
    FstpF_a3_r18(c, c.esp + 0x34u);  // 00277AAB fstp [esp+0x34]
    c.esi = R32(c.esp + 0x34u);  // 00277AAF mov esi, [esp+0x34]
    c.ebx = R32(c.esp + 0x24u);  // 00277AB3 mov ebx, [esp+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 00277AB7 mulss xmm0, [esp+0x30]
    Push(c, c.esi);  // 00277ABD push esi
    Push(c, c.edi);  // 00277ABE push edi
    Push(c, c.ecx);  // 00277ABF push ecx
    Push(c, c.ebx);  // 00277AC0 push ebx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00277AC1 movss [esp+0x40], xmm0
    CallAt(c, R32(0x928530u), 0x00277ACD);  // 00277AC7 call [0x00928530]
    c.edx = R32(0x975C3Cu);  // 00277ACD mov edx, [0x00975C3C]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00277AD3 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x40u));  // 00277AD9 addss xmm0, [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 00277ADF subss xmm0, [esp+0x44]
    c.esp = c.esp + 0x24u;  // 00277AE5 add esp, 0x24
    Push(c, c.edx);  // 00277AE8 push edx
    Push(c, 0x0u);  // 00277AE9 push 0x00
    Push(c, 0x0u);  // 00277AEB push 0x00
    Push(c, 0x0u);  // 00277AED push 0x00
    Push(c, 0x0u);  // 00277AEF push 0x00
    Push(c, c.esi);  // 00277AF1 push esi
    Push(c, c.edi);  // 00277AF2 push edi
    Push(c, c.ecx);  // 00277AF3 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00277AF4 movss [esp], xmm0
    Push(c, c.ebx);  // 00277AF9 push ebx
    CallAt(c, R32(0x928530u), 0x00277B00);  // 00277AFA call [0x00928530]
    c.esp = c.esp + 0x24u;  // 00277B00 add esp, 0x24
    c.edi = Pop(c);  // 00277B03 pop edi
    c.esi = Pop(c);  // 00277B04 pop esi
    c.ebx = Pop(c);  // 00277B05 pop ebx
    return Ret(c);  // 00277B06 ret
}

// CG_DrawScaledRect2 (00277B10): (arguments) a second scaled rectangle draw
void CG_DrawScaledRect2(X86Context& c) {
    x87_push(c, double(F(0x9758BCu)));  // 00277B10 fld [0x009758BC]
    c.eax = R32(0x975C3Cu);  // 00277B16 mov eax, [0x00975C3C]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00277B1B fmul [esp+0x08]
    LoadSS(c, 0, R32(0x9758B8u));  // 00277B1F movss xmm0, dword ptr [0x009758B8]
    Push(c, c.ebx);  // 00277B27 push ebx
    Push(c, c.esi);  // 00277B28 push esi
    FstpF_a3_r18(c, c.esp + 0x10u);  // 00277B29 fstp [esp+0x10]
    Push(c, c.edi);  // 00277B2D push edi
    x87_push(c, double(F(0x9758BCu)));  // 00277B2E fld [0x009758BC]
    c.ebx = R32(c.esp + 0x14u);  // 00277B34 mov ebx, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00277B38 fmul [esp+0x1C]
    Push(c, c.eax);  // 00277B3C push eax
    Push(c, 0x0u);  // 00277B3D push 0x00
    Push(c, 0x0u);  // 00277B3F push 0x00
    FstpF_a3_r18(c, c.esp + 0x28u);  // 00277B41 fstp [esp+0x28]
    Push(c, 0x0u);  // 00277B45 push 0x00
    x87_push(c, double(F(0x9758B8u)));  // 00277B47 fld [0x009758B8]
    c.esi = R32(c.esp + 0x2Cu);  // 00277B4D mov esi, [esp+0x2C]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00277B51 fmul [esp+0x30]
    Push(c, 0x0u);  // 00277B55 push 0x00
    c.xmm[1] = c.xmm[0];  // 00277B57 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 00277B5A mulss xmm1, [esp+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 00277B60 mulss xmm0, [esp+0x2C]
    FstpF_a3_r18(c, c.esp + 0x34u);  // 00277B66 fstp [esp+0x34]
    c.edi = R32(c.esp + 0x34u);  // 00277B6A mov edi, [esp+0x34]
    Push(c, c.esi);  // 00277B6E push esi
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00277B6F movss [esp+0x28], xmm1
    c.ecx = R32(c.esp + 0x28u);  // 00277B75 mov ecx, [esp+0x28]
    Push(c, c.edi);  // 00277B79 push edi
    Push(c, c.ebx);  // 00277B7A push ebx
    Push(c, c.ecx);  // 00277B7B push ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00277B7C movss [esp+0x3C], xmm0
    CallAt(c, R32(0x928530u), 0x00277B88);  // 00277B82 call [0x00928530]
    c.edx = R32(0x975C3Cu);  // 00277B88 mov edx, [0x00975C3C]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00277B8E movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 00277B94 addss xmm0, [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 00277B9A subss xmm0, [esp+0x44]
    c.esp = c.esp + 0x24u;  // 00277BA0 add esp, 0x24
    Push(c, c.edx);  // 00277BA3 push edx
    Push(c, 0x0u);  // 00277BA4 push 0x00
    Push(c, 0x0u);  // 00277BA6 push 0x00
    Push(c, 0x0u);  // 00277BA8 push 0x00
    Push(c, 0x0u);  // 00277BAA push 0x00
    Push(c, c.esi);  // 00277BAC push esi
    Push(c, c.edi);  // 00277BAD push edi
    Push(c, c.ebx);  // 00277BAE push ebx
    Push(c, c.ecx);  // 00277BAF push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00277BB0 movss [esp], xmm0
    CallAt(c, R32(0x928530u), 0x00277BBB);  // 00277BB5 call [0x00928530]
    c.esp = c.esp + 0x24u;  // 00277BBB add esp, 0x24
    c.edi = Pop(c);  // 00277BBE pop edi
    c.esi = Pop(c);  // 00277BBF pop esi
    c.ebx = Pop(c);  // 00277BC0 pop ebx
    return Ret(c);  // 00277BC1 ret
}

// CG_DrawPausedText (0027D0B0): the paused text drawn when the game is paused
void CG_DrawPausedText(X86Context& c) {
    c.eax = R32(0x94C7A4u);  // 0027D0B0 mov eax, [0x0094C7A4]
    c.esp = c.esp - 0x18u;  // 0027D0B5 sub esp, 0x18
    if (c.eax == 0) goto loc_0027D174;  // 0027D0BA jz 0x0027D174
    c.eax = R32(0x94BF6Cu);  // 0027D0C0 mov eax, [0x0094BF6C]
    if (c.eax == 0) goto loc_0027D174;  // 0027D0C7 jz 0x0027D174
    Push(c, c.esi);  // 0027D0CD push esi
    Push(c, 0x83521Cu);  // 0027D0CE push 0x83521C
    c.eax = 0x839A5Cu;  // 0027D0D3 mov eax, 0x839A5C
    CallAt(c, 0x0027B9F0, 0x0027D0DD);  // 0027D0D8 call 0x0027B9F0
    LoadSS(c, 0, R32(0x83EB20u));  // 0027D0DD movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 0027D0E5 push 0x00
    Push(c, 0x0u);  // 0027D0E7 push 0x00
    Push(c, 0x3F000000u);  // 0027D0E9 push 0x3F000000
    c.esi = c.eax;  // 0027D0EE mov esi, eax
    Push(c, 0x0u);  // 0027D0F0 push 0x00
    Push(c, c.esi);  // 0027D0F2 push esi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0027D0F3 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0027D0F9 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0027D0FF movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0027D105 movss [esp+0x30], xmm0
    CallAt(c, 0x0023FC70, 0x0027D110);  // 0027D10B call 0x0023FC70
    W32(c.esp + 0x1Cu, c.eax);  // 0027D110 mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0027D114 fild [esp+0x1C]
    Push(c, 0x3F000000u);  // 0027D118 push 0x3F000000
    Push(c, 0x0u);  // 0027D11D push 0x00
    { uint32_t ea = (uint32_t)(0x83EC0Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027D11F fsubr [0x0083EC0C]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027D125 fmul [0x0083EB24]
    FstpF_a3_r18(c, c.esp + 0x28u);  // 0027D12B fstp [esp+0x28]
    CallAt(c, R32(0x928574u), 0x0027D135);  // 0027D12F call [0x00928574]
    c.edx = R32(c.esp + 0x28u);  // 0027D135 mov edx, [esp+0x28]
    W32(c.esp + 0x24u, c.eax);  // 0027D139 mov [esp+0x24], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0027D13D fild [esp+0x24]
    Push(c, 0x6u);  // 0027D141 push 0x06
    Push(c, 0x0u);  // 0027D143 push 0x00
    Push(c, 0x0u);  // 0027D145 push 0x00
    { uint32_t ea = (uint32_t)(0x83EC08u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027D147 fsubr [0x0083EC08]
    Push(c, c.esi);  // 0027D14D push esi
    c.eax = c.esp + 0x3Cu;  // 0027D14E lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0027D152 push eax
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027D153 fmul [0x0083EB24]
    Push(c, 0x3F000000u);  // 0027D159 push 0x3F000000
    Push(c, 0x0u);  // 0027D15E push 0x00
    FstpF_a3_r18(c, c.esp + 0x40u);  // 0027D160 fstp [esp+0x40]
    c.ecx = R32(c.esp + 0x40u);  // 0027D164 mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 0027D168 push ecx
    Push(c, c.edx);  // 0027D169 push edx
    CallAt(c, R32(0x928578u), 0x0027D170);  // 0027D16A call [0x00928578]
    c.esp = c.esp + 0x44u;  // 0027D170 add esp, 0x44
    c.esi = Pop(c);  // 0027D173 pop esi
loc_0027D174:
    c.esp = c.esp + 0x18u;  // 0027D174 add esp, 0x18
    return Ret(c);  // 0027D177 ret
}

// CG_ForEachAttachedModel (002C3930): (eax the entity, edi) 0x2BE510 run on each attached model
void CG_ForEachAttachedModel(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 002C3930 push ebx
    c.ebx = R32(c.eax + 0x3D0u);  // 002C3931 mov ebx, [eax+0x3D0]
    if (c.ebx == 0) goto loc_002C3957;  // 002C3939 jz 0x002C3957
    Push(c, c.esi);  // 002C393B push esi
    c.esp = c.esp;  // 002C393C lea esp, [esp]
loc_002C3940:
    c.ecx = R32(c.ebx + 0x3CCu);  // 002C3940 mov ecx, [ebx+0x3CC]
    c.esi = R32(c.ecx + 0x4u);  // 002C3946 mov esi, [ecx+0x04]
    c.ecx = c.edi;  // 002C3949 mov ecx, edi
    CallAt(c, 0x002BE510, 0x002C3950);  // 002C394B call 0x002BE510
    ua = c.esi;
    c.ebx = c.esi;  // 002C3952 mov ebx, esi
    if (ua != 0) goto loc_002C3940;  // 002C3954 jnz 0x002C3940
    c.esi = Pop(c);  // 002C3956 pop esi
loc_002C3957:
    c.ebx = Pop(c);  // 002C3957 pop ebx
    return Ret(c);  // 002C3958 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00234B90) { decomp::CG_CallImport2C(ctx); }
DECOMP_FUNC(00234BA0) { decomp::CG_CallImport24(ctx); }
DECOMP_FUNC(002757A0) { decomp::CG_CallImport54(ctx); }
DECOMP_FUNC(002757C0) { decomp::CG_CallImport3C(ctx); }
DECOMP_FUNC(00275810) { decomp::CG_CallImport78(ctx); }
DECOMP_FUNC(00275F00) { decomp::CG_DrawSmallText(ctx); }
DECOMP_FUNC(00275FB0) { decomp::CG_DrawBigText(ctx); }
DECOMP_FUNC(00277970) { decomp::CG_DrawScaledPic(ctx); }
DECOMP_FUNC(00277A50) { decomp::CG_DrawScaledRect(ctx); }
DECOMP_FUNC(00277B10) { decomp::CG_DrawScaledRect2(ctx); }
DECOMP_FUNC(0027D0B0) { decomp::CG_DrawPausedText(ctx); }
DECOMP_FUNC(002C3930) { decomp::CG_ForEachAttachedModel(ctx); }
