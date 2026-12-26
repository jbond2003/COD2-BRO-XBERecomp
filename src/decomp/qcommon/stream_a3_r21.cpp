// qcommon / stream, agent 3 round 21: small functions (0x28C2C0, 0x2985A0).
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
inline double& ST_a3_r21(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r21(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r21(c, 0));
    x87_pop(c);
}

// Stream_RequestFailed (0028C2C0): (eax the request) 1 when File_GetRequestStatus returns -1
void Stream_RequestFailed(X86Context& c) {
    Push(c, c.eax);  // 0028C2C0 push eax
    CallAt(c, 0x000C9DB0, 0x0028C2C6);  // 0028C2C1 call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 0028C2C6 add esp, 0x04
    c.eax = c.eax + 1u;  // 0028C2C9 inc eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 0028C2CA neg eax; sbb eax, eax
    c.eax = c.eax + 1u;  // 0028C2CE inc eax
    return Ret(c);  // 0028C2CF ret
}

// SND_HandleSpecialAlias (002985A0): (ebx the sound; ret 8) two special alias names (12 and 13 characters) matched and
// their volume or stop call made
void SND_HandleSpecialAlias(X86Context& c) {
    uint32_t ua = 0;
    bool cf_a3 = false;
    Push(c, c.ebx);  // 002985A0 push ebx
    c.ebx = c.ecx + 0x64u;  // 002985A1 lea ebx, [ecx+0x64]
    c.ecx = R32(c.ebx);  // 002985A4 mov ecx, [ebx]
    c.eax = c.ecx;  // 002985A6 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002985A8 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002986CD;  // 002985B2 jnl 0x002986CD
    c.edx = c.ecx;  // 002985B8 mov edx, ecx
    Push(c, c.esi);  // 002985BA push esi
    c.esi = R32(c.eax * 8 + 0x962864u);  // 002985BB mov esi, [eax*8+0x962864]
    c.edx = c.edx >> 12u;  // 002985C2 shr edx, 0x0C
    if (c.edx != c.esi) goto loc_002986CC;  // 002985C7 jnz 0x002986CC
    c.eax = R32(c.eax * 8 + 0x962860u);  // 002985CD mov eax, [eax*8+0x962860]
    if (c.eax == 0) goto loc_002986CC;  // 002985D6 jz 0x002986CC
    c.eax = c.ecx;  // 002985DC mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002985DE and eax, 0xFFF
    c.edx = 0u;  // 002985E3 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_00298601;  // 002985EA jnl 0x00298601
    c.esi = R32(c.eax * 8 + 0x962864u);  // 002985EC mov esi, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002985F3 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_00298601;  // 002985F8 jnz 0x00298601
    c.edx = R32(c.eax * 8 + 0x962860u);  // 002985FA mov edx, [eax*8+0x962860]
loc_00298601:
    if (R32(c.edx) == 0xFFFFFFFFu) goto loc_002986CC;  // 00298604 jz 0x002986CC
    c.eax = R32(c.esp + 0xCu);  // 0029860A mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0029860E push edi
    c.edi = 0x8379E8u;  // 0029860F mov edi, 0x8379E8
    c.esi = c.eax;  // 00298614 mov esi, eax
    c.ecx = 0xCu;  // 00298616 mov ecx, 0x0C
    c.edx = 0u;  // 0029861B xor edx, edx
    ua = c.edx;
    {  // repe cmpsb: bytes at esi and edi compared while ecx runs and they match (zf and cf of the last pair)
        bool z = true;
        cf_a3 = false;
        while (c.ecx != 0) {
            const uint8_t x = R8(c.esi), y = R8(c.edi);
            c.esi = c.esi + 1u, c.edi = c.edi + 1u, c.ecx = c.ecx - 1u;
            z = x == y, cf_a3 = x < y;
            if (!z) break;
        }
        ua = z ? 0u : 1u;
    }
    if (ua == 0) {  // 0029861F jnz 0x0029867C
        c.eax = c.ebx;  // 00298621 mov eax, ebx
        CallAt(c, 0x00013890, 0x00298628);  // 00298623 call 0x00013890
        c.eax = R32(c.eax + 0x4u);  // 00298628 mov eax, [eax+0x04]
        Push(c, 0x3F800000u);  // 0029862B push 0x3F800000
        Push(c, 0x1u);  // 00298630 push 0x01
        Push(c, c.eax);  // 00298632 push eax
        CallAt(c, 0x000C59B0, 0x00298638);  // 00298633 call 0x000C59B0
        FstpF_a3_r21(c, c.esp + 0x1Cu);  // 00298638 fstp [esp+0x1C]
        x87_push(c, double(F(c.esp + 0x1Cu)));  // 0029863C fld [esp+0x1C]
        c.esp = c.esp + 0xCu;  // 00298640 add esp, 0x0C
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r21(c, 0); ST_a3_r21(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00298643 fmul [esp+0x14]
        c.eax = c.ebx;  // 00298647 mov eax, ebx
        FstpF_a3_r21(c, c.esp + 0x10u);  // 00298649 fstp [esp+0x10]
        CallAt(c, 0x00013890, 0x00298652);  // 0029864D call 0x00013890
        c.esi = c.eax;  // 00298652 mov esi, eax
        c.eax = R32(c.esi);  // 00298654 mov eax, [esi]
        if (c.eax == 0xFFFFFFFFu) goto loc_002986CB;  // 00298659 jz 0x002986CB
        c.ecx = R32(c.esp + 0x10u);  // 0029865B mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 0029865F push ecx
        Push(c, 0x1u);  // 00298660 push 0x01
        Push(c, c.eax);  // 00298662 push eax
        CallAt(c, 0x000C44F0, 0x00298668);  // 00298663 call 0x000C44F0
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00298668 movss xmm0, dword ptr [esp+0x1C]
        c.esp = c.esp + 0xCu;  // 0029866E add esp, 0x0C
        c.edi = Pop(c);  // 00298671 pop edi
        W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 00298672 movss [esi+0x0C], xmm0
        c.esi = Pop(c);  // 00298677 pop esi
        c.ebx = Pop(c);  // 00298678 pop ebx
        return Ret(c, 0x8);  // 00298679 ret 0x08
    }
    c.edi = 0x8379D8u;  // 0029867C mov edi, 0x8379D8
    c.esi = c.eax;  // 00298681 mov esi, eax
    c.ecx = 0xDu;  // 00298683 mov ecx, 0x0D
    c.edx = 0u;  // 00298688 xor edx, edx
    ua = c.edx;
    {  // repe cmpsb: bytes at esi and edi compared while ecx runs and they match (zf and cf of the last pair)
        bool z = true;
        cf_a3 = false;
        while (c.ecx != 0) {
            const uint8_t x = R8(c.esi), y = R8(c.edi);
            c.esi = c.esi + 1u, c.edi = c.edi + 1u, c.ecx = c.ecx - 1u;
            z = x == y, cf_a3 = x < y;
            if (!z) break;
        }
        ua = z ? 0u : 1u;
    }
    if (ua != 0) goto loc_002986CB;  // 0029868C jnz 0x002986CB
    c.eax = c.ebx;  // 0029868E mov eax, ebx
    CallAt(c, 0x00013890, 0x00298695);  // 00298690 call 0x00013890
    c.eax = R32(c.eax + 0x4u);  // 00298695 mov eax, [eax+0x04]
    Push(c, 0x3F800000u);  // 00298698 push 0x3F800000
    Push(c, 0x0u);  // 0029869D push 0x00
    Push(c, c.eax);  // 0029869F push eax
    CallAt(c, 0x000C59B0, 0x002986A5);  // 002986A0 call 0x000C59B0
    FstpF_a3_r21(c, c.esp + 0x1Cu);  // 002986A5 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002986A9 fld [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 002986AD add esp, 0x0C
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r21(c, 0); ST_a3_r21(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002986B0 fmul [esp+0x14]
    c.eax = c.ebx;  // 002986B4 mov eax, ebx
    FstpF_a3_r21(c, c.esp + 0x10u);  // 002986B6 fstp [esp+0x10]
    c.ecx = R32(c.esp + 0x10u);  // 002986BA mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 002986BE push ecx
    CallAt(c, 0x00013890, 0x002986C4);  // 002986BF call 0x00013890
    c.esi = c.eax;  // 002986C4 mov esi, eax
    CallAt(c, 0x002ADEA0, 0x002986CB);  // 002986C6 call 0x002ADEA0
loc_002986CB:
    c.edi = Pop(c);  // 002986CB pop edi
loc_002986CC:
    c.esi = Pop(c);  // 002986CC pop esi
loc_002986CD:
    c.ebx = Pop(c);  // 002986CD pop ebx
    return Ret(c, 0x8);  // 002986CE ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0028C2C0) { decomp::Stream_RequestFailed(ctx); }
DECOMP_FUNC(002985A0) { decomp::SND_HandleSpecialAlias(ctx); }
