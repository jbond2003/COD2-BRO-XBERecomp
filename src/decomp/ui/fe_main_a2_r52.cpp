// ui / fe_main, agent 2 round 52: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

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

// UITextLine_Init (00320F20): (a line of text with button tokens ~x) the tokens turned into button characters, the text cut into lines that fit the width (nglGetTextExtent), and the item's array of line starts made
void UITextLine_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_00320F20;
loc_003207F0:
    c.esp = c.esp - 0x44u;  // 003207F0 sub esp, 0x44
    c.xmm[0] = X86Xmm{};  // 003207F3 xorps xmm0, xmm0
    Push(c, c.esi);  // 003207F6 push esi
    Push(c, c.edi);  // 003207F7 push edi
    c.edi = R32(c.esp + 0x50u);  // 003207F8 mov edi, [esp+0x50]
    c.eax = R32(c.edi + 0x1Cu);  // 003207FC mov eax, [edi+0x1C]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 003207FF cdq
    c.eax = c.eax - c.edx;  // 00320800 sub eax, edx
    c.esi = 0u;  // 00320802 xor esi, esi
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00320804 sar eax, 0x01
    ua = c.eax;
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00320808 movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.esi);  // 0032080E mov [esp+0x0C], esi
    if (int32_t(ua) <= 0) goto loc_00320AEE;  // 00320812 jle 0x00320AEE
    Push(c, c.ebx);  // 00320818 push ebx
    Push(c, c.ebp);  // 00320819 push ebp
    c.ebp = c.edi + 0x14u;  // 0032081A lea ebp, [edi+0x14]
    W32(c.esp + 0x18u, 0x1u);  // 0032081D mov dword ptr [esp+0x18], 0x01
    goto loc_00320830;  // 00320825 jmp 0x00320830
loc_00320827:
    c.edi = R32(c.esp + 0x58u);  // 00320827 mov edi, [esp+0x58]
    goto loc_00320830;  // 0032082B jmp 0x00320830
loc_00320830:
    Push(c, 0x7Eu);  // 00320830 push 0x7E
    Push(c, c.esi);  // 00320832 push esi
    c.ecx = c.ebp;  // 00320833 mov ecx, ebp
    CallAt(c, 0x0011D700, 0x0032083A);  // 00320835 call 0x0011D700
    c.ebx = c.eax;  // 0032083A mov ebx, eax
    c.eax = c.eax - c.esi;  // 0032083C sub eax, esi
    Push(c, c.eax);  // 0032083E push eax
    Push(c, c.esi);  // 0032083F push esi
    c.ecx = c.esp + 0x2Cu;  // 00320840 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00320844 push ecx
    c.ecx = c.ebp;  // 00320845 mov ecx, ebp
    CallAt(c, 0x0011E290, 0x0032084C);  // 00320847 call 0x0011E290
    c.eax = R32(c.eax);  // 0032084C mov eax, [eax]
    if (c.eax != 0) {  // 00320850 jz 0x00320857
        c.ecx = c.eax + 0x6u;  // 00320852 lea ecx, [eax+0x06]
        goto loc_00320859;  // 00320855 jmp 0x00320859
    }
    c.ecx = 0u;  // 00320857 xor ecx, ecx
loc_00320859:
    ua = c.ecx;
    c.eax = R32(c.edi);  // 0032085B mov eax, [edi]
    if (ua == 0) goto loc_003208AC;  // 0032085D jz 0x003208AC
    if (c.eax == 0x8u) goto loc_003208AC;  // 00320862 jz 0x003208AC
    if (c.eax != 0x7u) {  // 00320867 jz 0x00320872
        c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 00320869 mov eax, [eax*4+0x95F8D4]
        goto loc_00320874;  // 00320870 jmp 0x00320874
    }
    c.eax = 0u;  // 00320872 xor eax, eax
loc_00320874:
    c.edx = R32(c.esp + 0x5Cu);  // 00320874 mov edx, [esp+0x5C]
    Push(c, c.edx);  // 00320878 push edx
    Push(c, c.edx);  // 00320879 push edx
    c.edx = c.esp + 0x50u;  // 0032087A lea edx, [esp+0x50]
    Push(c, c.edx);  // 0032087E push edx
    c.edx = c.esp + 0x28u;  // 0032087F lea edx, [esp+0x28]
    Push(c, c.edx);  // 00320883 push edx
    Push(c, c.ecx);  // 00320884 push ecx
    Push(c, c.eax);  // 00320885 push eax
    CallAt(c, 0x00065F00, 0x0032088B);  // 00320886 call 0x00065F00
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0032088B fild [esp+0x34]
    c.eax = R32(c.esp + 0x34u);  // 0032088F mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00320893 add esp, 0x18
    if (int32_t(c.eax) < 0) {  // 00320898 jnl 0x003208A0
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0032089A fadd [0x0083EB2C]
    }
    FstpF(c, c.esp + 0x20u);  // 003208A0 fstp [esp+0x20]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 003208A4 movss xmm0, dword ptr [esp+0x20]
    goto loc_003208AF;  // 003208AA jmp 0x003208AF
loc_003208AC:
    c.xmm[0] = X86Xmm{};  // 003208AC xorps xmm0, xmm0
loc_003208AF:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 003208AF addss xmm0, [esp+0x10]
    c.ecx = c.esp + 0x24u;  // 003208B5 lea ecx, [esp+0x24]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 003208B9 movss [esp+0x10], xmm0
    CallAt(c, 0x0011D640, 0x003208C4);  // 003208BF call 0x0011D640
    c.ecx = R32(c.edi + 0x18u);  // 003208C4 mov ecx, [edi+0x18]
    c.eax = R32(c.esp + 0x14u);  // 003208C7 mov eax, [esp+0x14]
    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x10u)));  // 003208CB cvttss2si edx, [esp+0x10]
    W16(c.ecx + c.eax * 8, uint16_t((c.ebx & 0xFFFF)));  // 003208D1 mov word ptr [ecx+eax*8], bx
    c.ecx = R32(c.edi + 0x18u);  // 003208D5 mov ecx, [edi+0x18]
    W16(c.ecx + c.eax * 8 + 0x2u, uint16_t((c.edx & 0xFFFF)));  // 003208D8 mov word ptr [ecx+eax*8+0x02], dx
    c.eax = R32(c.ebp);  // 003208DD mov eax, [ebp]
    if (c.eax != 0) {  // 003208E2 jz 0x003208E9
        c.eax = c.eax + 0x6u;  // 003208E4 add eax, 0x06
        goto loc_003208EB;  // 003208E7 jmp 0x003208EB
    }
    c.eax = 0u;  // 003208E9 xor eax, eax
loc_003208EB:
    c.edi = c.eax + c.ebx * 1;  // 003208EB lea edi, [eax+ebx*1]
    c.esi = c.esp + 0x28u;  // 003208EE lea esi, [esp+0x28]
    CallAt(c, 0x00315620, 0x003208F7);  // 003208F2 call 0x00315620
    c.ecx = R32(c.ebp);  // 003208F7 mov ecx, [ebp]
    if (c.ecx != 0) {  // 003208FC jz 0x00320904
        c.ecx = uint32_t(R16(c.ecx + 0x2u));  // 003208FE movzx ecx, word ptr [ecx+0x02]
        goto loc_00320906;  // 00320902 jmp 0x00320906
    }
    c.ecx = 0u;  // 00320904 xor ecx, ecx
loc_00320906:
    c.ecx = c.ecx - c.eax;  // 00320906 sub ecx, eax
    c.ecx = c.ecx - c.ebx;  // 00320908 sub ecx, ebx
    Push(c, c.ecx);  // 0032090A push ecx
    c.eax = c.eax + c.ebx;  // 0032090B add eax, ebx
    Push(c, c.eax);  // 0032090D push eax
    c.edx = c.esp + 0x40u;  // 0032090E lea edx, [esp+0x40]
    Push(c, c.edx);  // 00320912 push edx
    c.ecx = c.ebp;  // 00320913 mov ecx, ebp
    CallAt(c, 0x0011E290, 0x0032091A);  // 00320915 call 0x0011E290
    c.edi = R32(c.esp + 0x28u);  // 0032091A mov edi, [esp+0x28]
    Push(c, c.eax);  // 0032091E push eax
    Push(c, c.edi);  // 0032091F push edi
    Push(c, c.ebx);  // 00320920 push ebx
    Push(c, 0x0u);  // 00320921 push 0x00
    c.eax = c.esp + 0x44u;  // 00320923 lea eax, [esp+0x44]
    Push(c, c.eax);  // 00320927 push eax
    c.ecx = c.ebp;  // 00320928 mov ecx, ebp
    CallAt(c, 0x0011E290, 0x0032092F);  // 0032092A call 0x0011E290
    Push(c, c.eax);  // 0032092F push eax
    c.ecx = c.esp + 0x3Cu;  // 00320930 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00320934 push ecx
    CallAt(c, 0x0011EEC0, 0x0032093A);  // 00320935 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 0032093A add esp, 0x0C
    Push(c, c.eax);  // 0032093D push eax
    c.edx = c.esp + 0x34u;  // 0032093E lea edx, [esp+0x34]
    Push(c, c.edx);  // 00320942 push edx
    CallAt(c, 0x0011E340, 0x00320948);  // 00320943 call 0x0011E340
    c.esp = c.esp + 0xCu;  // 00320948 add esp, 0x0C
    Push(c, c.eax);  // 0032094B push eax
    c.ecx = c.ebp;  // 0032094C mov ecx, ebp
    CallAt(c, 0x0011D600, 0x00320953);  // 0032094E call 0x0011D600
    c.ecx = c.esp + 0x2Cu;  // 00320953 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D640, 0x0032095C);  // 00320957 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 0032095C lea ecx, [esp+0x30]
    CallAt(c, 0x0011D640, 0x00320965);  // 00320960 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 00320965 lea ecx, [esp+0x34]
    CallAt(c, 0x0011D640, 0x0032096E);  // 00320969 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 0032096E lea ecx, [esp+0x38]
    CallAt(c, 0x0011D640, 0x00320977);  // 00320972 call 0x0011D640
    c.eax = c.edi;  // 00320977 mov eax, edi
    c.esi = c.eax + 0x1u;  // 00320979 lea esi, [eax+0x01]
    c.esp = c.esp;  // 0032097C lea esp, [esp]
loc_00320980:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00320980 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00320982 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00320980;  // 00320985 jnz 0x00320980
    c.eax = c.eax - c.esi;  // 00320987 sub eax, esi
    c.esi = c.eax + c.ebx * 1;  // 00320989 lea esi, [eax+ebx*1]
    c.eax = R32(c.ebp);  // 0032098C mov eax, [ebp]
    if (c.eax != 0) {  // 00320991 jz 0x0032099B
        c.eax = uint32_t(R16(c.eax + 0x2u));  // 00320993 movzx eax, word ptr [eax+0x02]
        if (c.esi < c.eax) goto loc_003209AC;  // 00320999 jb 0x003209AC
    }
    c.ebx = R32(c.esp + 0x58u);  // 0032099B mov ebx, [esp+0x58]
    c.eax = R32(c.esp + 0x18u);  // 0032099F mov eax, [esp+0x18]
    c.edi = R32(c.esp + 0x14u);  // 003209A3 mov edi, [esp+0x14]
    W32(c.ebx + 0x1Cu, c.eax);  // 003209A7 mov [ebx+0x1C], eax
    goto loc_00320A1C;  // 003209AA jmp 0x00320A1C
loc_003209AC:
    if (c.edi != 0) {  // 003209AE jz 0x003209ED
        c.ecx = R32(c.esp + 0x60u);  // 003209B0 mov ecx, [esp+0x60]
        c.eax = R32(0x95F8DCu);  // 003209B4 mov eax, [0x0095F8DC]
        Push(c, c.ecx);  // 003209B9 push ecx
        Push(c, c.ecx);  // 003209BA push ecx
        c.ecx = c.esp + 0x54u;  // 003209BB lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 003209BF push ecx
        c.edx = c.esp + 0x48u;  // 003209C0 lea edx, [esp+0x48]
        Push(c, c.edx);  // 003209C4 push edx
        Push(c, c.edi);  // 003209C5 push edi
        Push(c, c.eax);  // 003209C6 push eax
        CallAt(c, 0x00065F00, 0x003209CC);  // 003209C7 call 0x00065F00
        { uint32_t ea = (uint32_t)(c.esp + 0x54u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 003209CC fild [esp+0x54]
        c.eax = R32(c.esp + 0x54u);  // 003209D0 mov eax, [esp+0x54]
        c.esp = c.esp + 0x18u;  // 003209D4 add esp, 0x18
        if (int32_t(c.eax) < 0) {  // 003209D9 jnl 0x003209E1
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 003209DB fadd [0x0083EB2C]
        }
        FstpF(c, c.esp + 0x20u);  // 003209E1 fstp [esp+0x20]
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 003209E5 movss xmm0, dword ptr [esp+0x20]
        goto loc_003209F0;  // 003209EB jmp 0x003209F0
    }
    c.xmm[0] = X86Xmm{};  // 003209ED xorps xmm0, xmm0
loc_003209F0:
    c.eax = R32(c.esp + 0x58u);  // 003209F0 mov eax, [esp+0x58]
    c.ecx = R32(c.eax + 0x18u);  // 003209F4 mov ecx, [eax+0x18]
    c.edi = R32(c.esp + 0x14u);  // 003209F7 mov edi, [esp+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 003209FB addss xmm0, [esp+0x10]
    c.ebx = R32(c.esp + 0x58u);  // 00320A01 mov ebx, [esp+0x58]
    W16(c.ecx + c.edi * 8 + 0x4u, uint16_t((c.esi & 0xFFFF)));  // 00320A05 mov word ptr [ecx+edi*8+0x04], si
    c.eax = R32(c.eax + 0x18u);  // 00320A0A mov eax, [eax+0x18]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00320A0D cvttss2si edx, xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00320A11 movss [esp+0x10], xmm0
    W16(c.eax + c.edi * 8 + 0x6u, uint16_t((c.edx & 0xFFFF)));  // 00320A17 mov word ptr [eax+edi*8+0x06], dx
loc_00320A1C:
    c.eax = R32(c.ebx + 0x1Cu);  // 00320A1C mov eax, [ebx+0x1C]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00320A1F cdq
    c.eax = c.eax - c.edx;  // 00320A20 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00320A22 sar eax, 0x01
    c.eax = c.eax - 1u;  // 00320A24 dec eax
    if (c.edi == c.eax) goto loc_00320A3C;  // 00320A27 jz 0x00320A3C
    c.eax = R32(c.ebp);  // 00320A29 mov eax, [ebp]
    if (c.eax == 0) goto loc_00320A3C;  // 00320A2E jz 0x00320A3C
    c.eax = uint32_t(R16(c.eax + 0x2u));  // 00320A30 movzx eax, word ptr [eax+0x02]
    if (c.esi < c.eax) goto loc_00320AD2;  // 00320A36 jb 0x00320AD2
loc_00320A3C:
    c.eax = R32(c.ebp);  // 00320A3C mov eax, [ebp]
    if (c.eax != 0) {  // 00320A41 jz 0x00320A49
        c.eax = uint32_t(R16(c.eax + 0x2u));  // 00320A43 movzx eax, word ptr [eax+0x02]
        goto loc_00320A4B;  // 00320A47 jmp 0x00320A4B
    }
    c.eax = 0u;  // 00320A49 xor eax, eax
loc_00320A4B:
    c.eax = c.eax - c.esi;  // 00320A4B sub eax, esi
    Push(c, c.eax);  // 00320A4D push eax
    Push(c, c.esi);  // 00320A4E push esi
    c.ecx = c.esp + 0x4Cu;  // 00320A4F lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00320A53 push ecx
    c.ecx = c.ebp;  // 00320A54 mov ecx, ebp
    CallAt(c, 0x0011E290, 0x00320A5B);  // 00320A56 call 0x0011E290
    c.eax = R32(c.eax);  // 00320A5B mov eax, [eax]
    if (c.eax != 0) {  // 00320A5F jz 0x00320A66
        c.eax = c.eax + 0x6u;  // 00320A61 add eax, 0x06
        goto loc_00320A68;  // 00320A64 jmp 0x00320A68
    }
    c.eax = 0u;  // 00320A66 xor eax, eax
loc_00320A68:
    ua = c.eax;
    c.ecx = R32(c.ebx);  // 00320A6A mov ecx, [ebx]
    if (ua == 0) goto loc_00320ABB;  // 00320A6C jz 0x00320ABB
    if (c.ecx == 0x8u) goto loc_00320ABB;  // 00320A71 jz 0x00320ABB
    if (c.ecx != 0x7u) {  // 00320A76 jz 0x00320A81
        c.ecx = R32(c.ecx * 4 + 0x95F8D4u);  // 00320A78 mov ecx, [ecx*4+0x95F8D4]
        goto loc_00320A83;  // 00320A7F jmp 0x00320A83
    }
    c.ecx = 0u;  // 00320A81 xor ecx, ecx
loc_00320A83:
    c.edx = R32(c.esp + 0x5Cu);  // 00320A83 mov edx, [esp+0x5C]
    Push(c, c.edx);  // 00320A87 push edx
    Push(c, c.edx);  // 00320A88 push edx
    c.edx = c.esp + 0x58u;  // 00320A89 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00320A8D push edx
    c.edx = c.esp + 0x4Cu;  // 00320A8E lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00320A92 push edx
    Push(c, c.eax);  // 00320A93 push eax
    Push(c, c.ecx);  // 00320A94 push ecx
    CallAt(c, 0x00065F00, 0x00320A9A);  // 00320A95 call 0x00065F00
    { uint32_t ea = (uint32_t)(c.esp + 0x58u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00320A9A fild [esp+0x58]
    c.eax = R32(c.esp + 0x58u);  // 00320A9E mov eax, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 00320AA2 add esp, 0x18
    if (int32_t(c.eax) < 0) {  // 00320AA7 jnl 0x00320AAF
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00320AA9 fadd [0x0083EB2C]
    }
    FstpF(c, c.esp + 0x20u);  // 00320AAF fstp [esp+0x20]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00320AB3 movss xmm0, dword ptr [esp+0x20]
    goto loc_00320ABE;  // 00320AB9 jmp 0x00320ABE
loc_00320ABB:
    c.xmm[0] = X86Xmm{};  // 00320ABB xorps xmm0, xmm0
loc_00320ABE:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00320ABE addss xmm0, [esp+0x10]
    c.ecx = c.esp + 0x44u;  // 00320AC4 lea ecx, [esp+0x44]
    W32(c.ebx + 0x10u, c.xmm[0].u[0]);  // 00320AC8 movss [ebx+0x10], xmm0
    CallAt(c, 0x0011D640, 0x00320AD2);  // 00320ACD call 0x0011D640
loc_00320AD2:
    W32(c.esp + 0x18u, R32(c.esp + 0x18u) + 0x2u);  // 00320AD2 add dword ptr [esp+0x18], 0x02
    c.eax = R32(c.ebx + 0x1Cu);  // 00320AD7 mov eax, [ebx+0x1C]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00320ADA cdq
    c.eax = c.eax - c.edx;  // 00320ADB sub eax, edx
    c.edi = c.edi + 1u;  // 00320ADD inc edi
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00320ADE sar eax, 0x01
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x14u, c.edi);  // 00320AE2 mov [esp+0x14], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_00320827;  // 00320AE6 jl 0x00320827
    c.ebp = Pop(c);  // 00320AEC pop ebp
    c.ebx = Pop(c);  // 00320AED pop ebx
loc_00320AEE:
    c.edi = Pop(c);  // 00320AEE pop edi
    c.esi = Pop(c);  // 00320AEF pop esi
    c.esp = c.esp + 0x44u;  // 00320AF0 add esp, 0x44
    return Ret(c, 0xC);  // 00320AF3 ret 0x0C
loc_00320F20:
    c.esp = c.esp - 0xCu;  // 00320F20 sub esp, 0x0C
    Push(c, c.ebp);  // 00320F23 push ebp
    Push(c, c.edi);  // 00320F24 push edi
    c.edi = c.esi + 0x14u;  // 00320F25 lea edi, [esi+0x14]
    Push(c, c.eax);  // 00320F28 push eax
    c.ecx = c.edi;  // 00320F29 mov ecx, edi
    CallAt(c, 0x0011DD20, 0x00320F30);  // 00320F2B call 0x0011DD20
    c.xmm[0] = X86Xmm{};  // 00320F30 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x18u);  // 00320F33 mov ecx, [esp+0x18]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00320F37 movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 00320F3D mov eax, [esp+0x08]
    c.edx = c.esi + 0x4u;  // 00320F41 lea edx, [esi+0x04]
    W32(c.edx, c.eax);  // 00320F44 mov [edx], eax
    W32(c.esi, c.ecx);  // 00320F46 mov [esi], ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00320F48 movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 00320F4E mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00320F52 movss [esp+0x10], xmm0
    c.eax = R32(c.esp + 0x10u);  // 00320F58 mov eax, [esp+0x10]
    W32(c.edx + 0x4u, c.ecx);  // 00320F5C mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 00320F5F mov [edx+0x08], eax
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 00320F62 movss [esi+0x10], xmm0
    W32(c.esi + 0x1Cu, 0x0u);  // 00320F67 mov dword ptr [esi+0x1C], 0x00
    c.eax = 0u;  // 00320F6E xor eax, eax
    c.ebp = 0x2u;  // 00320F70 mov ebp, 0x02
loc_00320F75:
    c.ecx = R32(c.edi);  // 00320F75 mov ecx, [edi]
    if (c.ecx == 0) goto loc_00320F9D;  // 00320F79 jz 0x00320F9D
    c.ecx = c.ecx + 0x6u;  // 00320F7B add ecx, 0x06
    if (c.ecx == 0) goto loc_00320F9D;  // 00320F7E jz 0x00320F9D
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_00320F9D;  // 00320F83 jz 0x00320F9D
    if (int32_t(c.eax) < 0) goto loc_00320F9D;  // 00320F87 jl 0x00320F9D
    Push(c, 0x7Eu);  // 00320F89 push 0x7E
    Push(c, c.eax);  // 00320F8B push eax
    c.ecx = c.edi;  // 00320F8C mov ecx, edi
    CallAt(c, 0x0011D700, 0x00320F93);  // 00320F8E call 0x0011D700
    if (int32_t(c.eax) < 0) goto loc_00320F75;  // 00320F95 jl 0x00320F75
    W32(c.esi + 0x1Cu, R32(c.esi + 0x1Cu) + c.ebp);  // 00320F97 add [esi+0x1C], ebp
    c.eax = c.eax + 1u;  // 00320F9A inc eax
    goto loc_00320F75;  // 00320F9B jmp 0x00320F75
loc_00320F9D:
    c.eax = R32(c.esi + 0x18u);  // 00320F9D mov eax, [esi+0x18]
    if (c.eax != 0) {  // 00320FA2 jz 0x00320FB4
        Push(c, c.eax);  // 00320FA4 push eax
        CallAt(c, 0x000428D0, 0x00320FAA);  // 00320FA5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00320FAA add esp, 0x04
        W32(c.esi + 0x18u, 0x0u);  // 00320FAD mov dword ptr [esi+0x18], 0x00
    }
    c.ebp = R32(c.esi + 0x1Cu);  // 00320FB4 mov ebp, [esi+0x1C]
    if (int32_t(c.ebp) > 0) {  // 00320FB9 jle 0x00321003
        c.ecx = c.ebp * 4;  // 00320FBB lea ecx, [ebp*4]
        Push(c, c.ecx);  // 00320FC2 push ecx
        CallAt(c, 0x00042C30, 0x00320FC8);  // 00320FC3 call 0x00042C30
        c.edi = c.eax;  // 00320FC8 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00320FCA add esp, 0x04
        if (c.edi != 0) {  // 00320FCF jz 0x00320FF0
            Push(c, 0x11750u);  // 00320FD1 push 0x11750
            Push(c, c.ebp);  // 00320FD6 push ebp
            Push(c, 0x4u);  // 00320FD7 push 0x04
            Push(c, c.edi);  // 00320FD9 push edi
            CallAt(c, 0x00011240, 0x00320FDF);  // 00320FDA call 0x00011240
            W32(c.esi + 0x18u, c.edi);  // 00320FDF mov [esi+0x18], edi
            c.edi = Pop(c);  // 00320FE2 pop edi
            c.ebp = Pop(c);  // 00320FE3 pop ebp
            c.esp = c.esp + 0xCu;  // 00320FE4 add esp, 0x0C
            W32(c.esp + 0x4u, c.esi);  // 00320FE7 mov [esp+0x04], esi
            goto loc_003207F0;  // 00320FEB jmp 0x003207F0
        }
        c.edi = 0u;  // 00320FF0 xor edi, edi
        W32(c.esi + 0x18u, c.edi);  // 00320FF2 mov [esi+0x18], edi
        c.edi = Pop(c);  // 00320FF5 pop edi
        c.ebp = Pop(c);  // 00320FF6 pop ebp
        c.esp = c.esp + 0xCu;  // 00320FF7 add esp, 0x0C
        W32(c.esp + 0x4u, c.esi);  // 00320FFA mov [esp+0x04], esi
        goto loc_003207F0;  // 00320FFE jmp 0x003207F0
    }
    c.edi = R32(c.edi);  // 00321003 mov edi, [edi]
    if (c.edi != 0) {  // 00321007 jz 0x0032100E
        c.edx = c.edi + 0x6u;  // 00321009 lea edx, [edi+0x06]
        goto loc_00321010;  // 0032100C jmp 0x00321010
    }
    c.edx = 0u;  // 0032100E xor edx, edx
loc_00321010:
    c.ecx = R32(c.esp + 0x1Cu);  // 00321010 mov ecx, [esp+0x1C]
    c.eax = R32(c.esi);  // 00321014 mov eax, [esi]
    Push(c, c.ecx);  // 00321016 push ecx
    CallAt(c, 0x0030F950, 0x0032101C);  // 00321017 call 0x0030F950
    FstpF(c, c.esi + 0x10u);  // 0032101C fstp [esi+0x10]
    c.esp = c.esp + 0x4u;  // 0032101F add esp, 0x04
    c.edi = Pop(c);  // 00321022 pop edi
    c.ebp = Pop(c);  // 00321023 pop ebp
    c.esp = c.esp + 0xCu;  // 00321024 add esp, 0x0C
    return Ret(c, 0xC);  // 00321027 ret 0x0C
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00320F20) { decomp::UITextLine_Init(ctx); }
