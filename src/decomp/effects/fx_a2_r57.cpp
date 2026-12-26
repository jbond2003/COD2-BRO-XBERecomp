// effects / fx, agent 2 round 57: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// FxEffect_StartParticles (002A4EC0): (ret 0x10) an effect's PARTICLE.FX parameters read into a new particle component: the chosen names and numbers, its texture or model stream, the component allocated and updated once
void FxEffect_StartParticles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002A4EC0 push ebp
    c.ebp = c.esp;  // 002A4EC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002A4EC3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x9ACu;  // 002A4EC6 sub esp, 0x9AC
    c.ecx = R32(c.ebp + 0xCu);  // 002A4ECC mov ecx, [ebp+0x0C]
    c.eax = R32(c.ecx + 0x208u);  // 002A4ECF mov eax, [ecx+0x208]
    ua = c.eax; ub = 0x1u;
    Push(c, c.ebx);  // 002A4ED8 push ebx
    Push(c, c.esi);  // 002A4ED9 push esi
    Push(c, c.edi);  // 002A4EDA push edi
    if (ua == ub) goto loc_002A4EE7;  // 002A4EDB jz 0x002A4EE7
    if (c.eax == 0x2u) goto loc_002A4EE7;  // 002A4EE0 jz 0x002A4EE7
    if (c.eax != 0x3u) goto loc_002A4F12;  // 002A4EE5 jnz 0x002A4F12
loc_002A4EE7:
    LoadSS(c, 0, R32(0x8FEF64u));  // 002A4EE7 movss xmm0, dword ptr [0x008FEF64]
    c.xmm[1] = c.xmm[0];  // 002A4EEF movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A4EF2 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.ebp + 0x14u));  // 002A4EF6 movss xmm0, dword ptr [ebp+0x14]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002A4F12;  // 002A4EFE jbe 0x002A4F12
    c.eax = R32(c.ebp + 0x10u);  // 002A4F00 mov eax, [ebp+0x10]
    W32(c.eax + 0x50u, R32(c.eax + 0x50u) & 0xFFFFFFFDu);  // 002A4F03 and dword ptr [eax+0x50], 0xFFFFFFFD
    c.eax = 0u;  // 002A4F07 xor eax, eax
    c.edi = Pop(c);  // 002A4F09 pop edi
    c.esi = Pop(c);  // 002A4F0A pop esi
    c.ebx = Pop(c);  // 002A4F0B pop ebx
    c.esp = c.ebp;  // 002A4F0C mov esp, ebp
    c.ebp = Pop(c);  // 002A4F0E pop ebp
    return Ret(c, 0x10);  // 002A4F0F ret 0x10
loc_002A4F12:
    c.eax = R32(c.ecx + 0x1F4u);  // 002A4F12 mov eax, [ecx+0x1F4]
    c.esi = 0u;  // 002A4F18 xor esi, esi
    Push(c, 0x837A14u);  // 002A4F1A push 0x837A14
    Push(c, c.esi);  // 002A4F1F push esi
    Push(c, c.eax);  // 002A4F20 push eax
    c.edi = c.esp + 0x64u;  // 002A4F21 lea edi, [esp+0x64]
    W32(c.esp + 0x20u, c.esi);  // 002A4F25 mov [esp+0x20], esi
    W32(c.esp + 0x64u, c.esi);  // 002A4F29 mov [esp+0x64], esi
    CallAt(c, 0x0029E1C0, 0x002A4F32);  // 002A4F2D call 0x0029E1C0
    c.eax = R32(c.esp + 0x58u);  // 002A4F32 mov eax, [esp+0x58]
    c.ecx = c.esp + 0x5Cu;  // 002A4F36 lea ecx, [esp+0x5C]
    c.eax = c.esp + c.eax * 4 + 0x5Cu;  // 002A4F3A lea eax, [esp+eax*4+0x5C]
    c.edx = c.ecx;  // 002A4F3E mov edx, ecx
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x20u, c.esi);  // 002A4F42 mov [esp+0x20], esi
    W32(c.esp + 0x1Cu, c.ecx);  // 002A4F46 mov [esp+0x1C], ecx
    W32(c.esp + 0x24u, c.eax);  // 002A4F4A mov [esp+0x24], eax
    if (ua == ub) goto loc_002A5803;  // 002A4F4E jz 0x002A5803
loc_002A4F54:
    c.eax = R32(c.esp + 0x20u);  // 002A4F54 mov eax, [esp+0x20]
    c.ebx = c.eax;  // 002A4F58 mov ebx, eax
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(0xF9Cu));  // 002A4F5A imul ebx, ebx, 0xF9C
    c.esi = c.eax + c.eax * 2;  // 002A4F60 lea esi, [eax+eax*2]
    c.esi = c.esi << 5u;  // 002A4F63 shl esi, 0x05
    c.ebx = c.ebx + 0x96D970u;  // 002A4F66 add ebx, 0x96D970
    c.esi = c.esi + 0x971910u;  // 002A4F6C add esi, 0x971910
    c.eax = c.eax + 1u;  // 002A4F72 inc eax
    W32(c.esp + 0x20u, c.eax);  // 002A4F73 mov [esp+0x20], eax
    c.eax = R32(c.esp + 0x1Cu);  // 002A4F77 mov eax, [esp+0x1C]
    c.ecx = R32(c.eax);  // 002A4F7B mov ecx, [eax]
    c.eax = c.esp + 0x2D0u;  // 002A4F7D lea eax, [esp+0x2D0]
    W32(c.esp + 0x2C8u, 0x8376B8u);  // 002A4F84 mov dword ptr [esp+0x2C8], 0x8376B8
    W32(c.esp + 0x2CCu, c.ecx);  // 002A4F8F mov [esp+0x2CC], ecx
    CallAt(c, 0x00023690, 0x002A4F9B);  // 002A4F96 call 0x00023690
    c.eax = R32(c.ebp + 0xCu);  // 002A4F9B mov eax, [ebp+0x0C]
    c.edi = c.esp + 0x2C8u;  // 002A4F9E lea edi, [esp+0x2C8]
    W8(c.esp + 0x520u, uint8_t(0x0u));  // 002A4FA5 mov byte ptr [esp+0x520], 0x00
    W32(c.esp + 0x724u, 0x0u);  // 002A4FAD mov dword ptr [esp+0x724], 0x00
    CallAt(c, 0x00023B20, 0x002A4FBD);  // 002A4FB8 call 0x00023B20
    c.ecx = R32(0x8D5110u);  // 002A4FBD mov ecx, [0x008D5110]
    c.eax = 0u;  // 002A4FC3 xor eax, eax
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x7A8u, c.eax);  // 002A4FC7 mov [esp+0x7A8], eax
    W32(c.esp + 0x8ACu, c.eax);  // 002A4FCE mov [esp+0x8AC], eax
    W32(c.esp + 0x9B0u, c.eax);  // 002A4FD5 mov [esp+0x9B0], eax
    if (ua == ub) goto loc_002A51AD;  // 002A4FDC jz 0x002A51AD
    c.edx = R32(c.ebp + 0xCu);  // 002A4FE2 mov edx, [ebp+0x0C]
    c.edi = 0u;  // 002A4FE5 xor edi, edi
    SetLow16(c.edi, uint32_t(R16(c.edx + 0x20Eu)));  // 002A4FE7 mov di, word ptr [edx+0x20E]
    ua = (c.edi & 0xFFFF); ub = 0xFFFFu;
    W32(c.esp + 0x10u, c.edi);  // 002A4FF2 mov [esp+0x10], edi
    if (ua == ub) goto loc_002A510D;  // 002A4FF6 jz 0x002A510D
    c.eax = c.edx;  // 002A4FFC mov eax, edx
    c.ecx = R32(c.eax + 0x1F0u);  // 002A4FFE mov ecx, [eax+0x1F0]
    c.eax = c.ecx;  // 002A5004 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002A5006 and eax, 0xFFF
    c.edx = 0u;  // 002A500B xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002A502D;  // 002A5012 jnl 0x002A502D
    c.edi = c.ecx;  // 002A5014 mov edi, ecx
    c.edi = c.edi >> 12u;  // 002A5016 shr edi, 0x0C
    ua = c.edi; ub = R32(c.eax * 8 + 0x97A96Cu);
    c.edi = R32(c.esp + 0x10u);  // 002A5020 mov edi, [esp+0x10]
    if (ua != ub) goto loc_002A502D;  // 002A5024 jnz 0x002A502D
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002A5026 mov edx, [eax*8+0x97A968]
loc_002A502D:
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x3u)));  // 002A502D mov al, byte ptr [edx+0x03]
    if ((c.eax & 0xFF) == 0) goto loc_002A510D;  // 002A5032 jz 0x002A510D
    c.eax = c.ecx;  // 002A5038 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002A503A and eax, 0xFFF
    c.edx = 0u;  // 002A503F xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002A505D;  // 002A5046 jnl 0x002A505D
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 002A5048 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002A504F shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_002A505D;  // 002A5054 jnz 0x002A505D
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002A5056 mov edx, [eax*8+0x97A968]
loc_002A505D:
    c.ecx = uint32_t(R8(c.edx + 0x3u));  // 002A505D movzx ecx, byte ptr [edx+0x03]
    c.edx = R32(0x95F4D8u);  // 002A5061 mov edx, [0x0095F4D8]
    c.ebx = R32(c.edx + c.ecx * 4);  // 002A5067 mov ebx, [edx+ecx*4]
    if (c.ebx == 0) goto loc_002A50EA;  // 002A506C jz 0x002A50EA
    c.eax = uint32_t(int32_t(int16_t((c.edi & 0xFFFF))));  // 002A506E movsx eax, di
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x104u));  // 002A5071 imul eax, eax, 0x104
    c.ecx = R32(c.eax + c.ebx * 1 + 0x2B4u);  // 002A5077 mov ecx, [eax+ebx*1+0x2B4]
    if (c.ecx != 0) goto loc_002A50EA;  // 002A5080 jnz 0x002A50EA
    c.edx = R32(c.esp + 0x2C8u);  // 002A5082 mov edx, [esp+0x2C8]
    c.ecx = c.esp + 0x7A8u;  // 002A5089 lea ecx, [esp+0x7A8]
    Push(c, c.ecx);  // 002A5090 push ecx
    c.ecx = c.esp + 0x2CCu;  // 002A5091 lea ecx, [esp+0x2CC]
    CallAt(c, R32(c.edx + 0x4u), 0x002A509B);  // 002A5098 call [edx+0x04]
    c.eax = c.esp + 0xA0u;  // 002A509B lea eax, [esp+0xA0]
    c.ecx = 0x41u;  // 002A50A2 mov ecx, 0x41
    c.esi = c.esp + 0x7A8u;  // 002A50A7 lea esi, [esp+0x7A8]
    c.edi = c.esp + 0xA0u;  // 002A50AE lea edi, [esp+0xA0]
    Push(c, c.eax);  // 002A50B5 push eax
    x86_rep_movs(c, kernel::g_base, 4);  // 002A50B6 rep movsd
    CallAt(c, 0x0029B320, 0x002A50BD);  // 002A50B8 call 0x0029B320
    c.ecx = R32(c.ebp + 0xCu);  // 002A50BD mov ecx, [ebp+0x0C]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x20Eu)))));  // 002A50C0 movsx edx, word ptr [ecx+0x20E]
    c.esp = c.esp + 0x4u;  // 002A50C7 add esp, 0x04
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x104u));  // 002A50CA imul edx, edx, 0x104
    c.edi = c.edx + c.ebx * 1 + 0x2B4u;  // 002A50D0 lea edi, [edx+ebx*1+0x2B4]
    c.ecx = 0x41u;  // 002A50D7 mov ecx, 0x41
    c.esi = c.esp + 0xA0u;  // 002A50DC lea esi, [esp+0xA0]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A50E3 rep movsd
    goto loc_002A534D;  // 002A50E5 jmp 0x002A534D
loc_002A50EA:
    c.eax = uint32_t(int32_t(int16_t((c.edi & 0xFFFF))));  // 002A50EA movsx eax, di
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x104u));  // 002A50ED imul eax, eax, 0x104
    c.esi = c.eax + c.ebx * 1 + 0x2B4u;  // 002A50F3 lea esi, [eax+ebx*1+0x2B4]
    c.ecx = 0x41u;  // 002A50FA mov ecx, 0x41
    c.edi = c.esp + 0xA0u;  // 002A50FF lea edi, [esp+0xA0]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A5106 rep movsd
    goto loc_002A534D;  // 002A5108 jmp 0x002A534D
loc_002A510D:
    c.eax = R32(c.ebp + 0xCu);  // 002A510D mov eax, [ebp+0x0C]
    c.eax = c.eax + 0x1FCu;  // 002A5110 add eax, 0x1FC
    W32(c.esp + 0x18u, c.eax);  // 002A5115 mov [esp+0x18], eax
    c.eax = R32(c.eax);  // 002A5119 mov eax, [eax]
    if (c.eax == 0) goto loc_002A51AD;  // 002A511D jz 0x002A51AD
    c.eax = c.eax + 0x6u;  // 002A5123 add eax, 0x06
    if (c.eax == 0) goto loc_002A51AD;  // 002A5126 jz 0x002A51AD
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002A51AD;  // 002A512F jz 0x002A51AD
    c.eax = R32(0x8D5A78u);  // 002A5135 mov eax, [0x008D5A78]
    c.edi = 0u;  // 002A513A xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_002A5173;  // 002A513E jle 0x002A5173
    W32(c.esp + 0x10u, c.esi);  // 002A5140 mov [esp+0x10], esi
loc_002A5144:
    c.ecx = R32(c.esp + 0x18u);  // 002A5144 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x10u);  // 002A5148 mov edx, [esp+0x10]
    Push(c, c.ecx);  // 002A514C push ecx
    Push(c, c.edx);  // 002A514D push edx
    CallAt(c, 0x0011D820, 0x002A5153);  // 002A514E call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002A5153 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_002A5238;  // 002A5158 jnz 0x002A5238
    c.edx = R32(c.esp + 0x10u);  // 002A515E mov edx, [esp+0x10]
    c.eax = R32(0x8D5A78u);  // 002A5162 mov eax, [0x008D5A78]
    c.edi = c.edi + 1u;  // 002A5167 inc edi
    c.edx = c.edx + 0x4u;  // 002A5168 add edx, 0x04
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x10u, c.edx);  // 002A516D mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_002A5144;  // 002A5171 jl 0x002A5144
loc_002A5173:
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 002A5175 mov dword ptr [esp+0x10], 0x00
    if (int32_t(ua) <= 0) goto loc_002A51AD;  // 002A517D jle 0x002A51AD
    c.edi = c.ebx;  // 002A517F mov edi, ebx
loc_002A5181:
    c.eax = R32(c.esp + 0x18u);  // 002A5181 mov eax, [esp+0x18]
    Push(c, c.eax);  // 002A5185 push eax
    Push(c, c.edi);  // 002A5186 push edi
    CallAt(c, 0x0011D820, 0x002A518C);  // 002A5187 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002A518C add esp, 0x08
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x10u);  // 002A5191 mov eax, [esp+0x10]
    if (ua != 0) goto loc_002A5242;  // 002A5195 jnz 0x002A5242
    c.ecx = R32(0x8D5A78u);  // 002A519B mov ecx, [0x008D5A78]
    c.eax = c.eax + 1u;  // 002A51A1 inc eax
    c.edi = c.edi + 0x4u;  // 002A51A2 add edi, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 002A51A7 mov [esp+0x10], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002A5181;  // 002A51AB jl 0x002A5181
loc_002A51AD:
    c.eax = R32(c.esp + 0x2C8u);  // 002A51AD mov eax, [esp+0x2C8]
    c.edx = c.esp + 0x7A8u;  // 002A51B4 lea edx, [esp+0x7A8]
    Push(c, c.edx);  // 002A51BB push edx
    c.ecx = c.esp + 0x2CCu;  // 002A51BC lea ecx, [esp+0x2CC]
    CallAt(c, R32(c.eax + 0x4u), 0x002A51C6);  // 002A51C3 call [eax+0x04]
    c.eax = R32(c.esp + 0x7A8u);  // 002A51C6 mov eax, [esp+0x7A8]
    c.edi = 0u;  // 002A51CD xor edi, edi
    if (c.eax != c.edi) goto loc_002A529F;  // 002A51D1 jnz 0x002A529F
    if (R32(0x8D5110u) == c.edi) goto loc_002A5293;  // 002A51DD jz 0x002A5293
    c.ebx = R32(c.ebp + 0xCu);  // 002A51E3 mov ebx, [ebp+0x0C]
    c.eax = R32(c.ebx + 0x1FCu);  // 002A51E6 mov eax, [ebx+0x1FC]
    c.ebx = c.ebx + 0x1FCu;  // 002A51EC add ebx, 0x1FC
    if (c.eax == c.edi) goto loc_002A5293;  // 002A51F4 jz 0x002A5293
    c.eax = c.eax + 0x6u;  // 002A51FA add eax, 0x06
    if (c.eax == c.edi) goto loc_002A5293;  // 002A51FF jz 0x002A5293
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002A5293;  // 002A5208 jz 0x002A5293
    c.eax = R32(c.esi + 0x5Cu);  // 002A520E mov eax, [esi+0x5C]
    if (c.eax == c.edi) {  // 002A5213 jnz 0x002A521B
        c.eax = R32(0x8D5A78u);  // 002A5215 mov eax, [0x008D5A78]
        c.eax = c.eax - 1u;  // 002A521A dec eax
    }
    c.ecx = c.esi + c.eax * 4;  // 002A521B lea ecx, [esi+eax*4]
    Push(c, c.ebx);  // 002A521E push ebx
    Push(c, c.ecx);  // 002A521F push ecx
    CallAt(c, 0x0011D820, 0x002A5225);  // 002A5220 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002A5225 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_002A5269;  // 002A522A jz 0x002A5269
    W32(c.esp + 0x724u, c.edi);  // 002A522C mov [esp+0x724], edi
    goto loc_002A57B6;  // 002A5233 jmp 0x002A57B6
loc_002A5238:
    W16(c.esi + c.edi * 2 + 0x3Cu, uint16_t(uint32_t(R16(c.esi + c.edi * 2 + 0x3Cu)) + 1u));  // 002A5238 inc word ptr [esi+edi*2+0x3C]
    goto loc_002A57AB;  // 002A523D jmp 0x002A57AB
loc_002A5242:
    c.ecx = c.eax;  // 002A5242 mov ecx, eax
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x104u));  // 002A5244 imul ecx, ecx, 0x104
    W16(c.ebx + c.eax * 2 + 0xF78u, uint16_t(uint32_t(R16(c.ebx + c.eax * 2 + 0xF78u)) + 1u));  // 002A524A inc word ptr [ebx+eax*2+0xF78]
    c.esi = c.ecx + c.ebx * 1 + 0x3Cu;  // 002A5252 lea esi, [ecx+ebx*1+0x3C]
    c.ecx = 0x41u;  // 002A5256 mov ecx, 0x41
    c.edi = c.esp + 0xA0u;  // 002A525B lea edi, [esp+0xA0]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A5262 rep movsd
    goto loc_002A534D;  // 002A5264 jmp 0x002A534D
loc_002A5269:
    c.edx = R32(c.esi + 0x5Cu);  // 002A5269 mov edx, [esi+0x5C]
    Push(c, c.ebx);  // 002A526C push ebx
    c.ecx = c.esi + c.edx * 4;  // 002A526D lea ecx, [esi+edx*4]
    CallAt(c, 0x0011D600, 0x002A5275);  // 002A5270 call 0x0011D600
    c.eax = R32(c.esi + 0x5Cu);  // 002A5275 mov eax, [esi+0x5C]
    c.ecx = R32(0x8D5A78u);  // 002A5278 mov ecx, [0x008D5A78]
    W16(c.esi + c.eax * 2 + 0x3Cu, uint16_t((c.edi & 0xFFFF)));  // 002A527E mov word ptr [esi+eax*2+0x3C], di
    c.edx = R32(c.esi + 0x5Cu);  // 002A5283 mov edx, [esi+0x5C]
    c.edx = c.edx + 1u;  // 002A5286 inc edx
    c.eax = c.edx;  // 002A5287 mov eax, edx
    ua = c.eax; ub = c.ecx;
    W32(c.esi + 0x5Cu, c.edx);  // 002A528B mov [esi+0x5C], edx
    if (ua != ub) goto loc_002A5293;  // 002A528E jnz 0x002A5293
    W32(c.esi + 0x5Cu, c.edi);  // 002A5290 mov [esi+0x5C], edi
loc_002A5293:
    W32(c.esp + 0x724u, c.edi);  // 002A5293 mov [esp+0x724], edi
    goto loc_002A57B6;  // 002A529A jmp 0x002A57B6
loc_002A529F:
    c.ecx = 0x41u;  // 002A529F mov ecx, 0x41
    c.esi = c.esp + 0x7A8u;  // 002A52A4 lea esi, [esp+0x7A8]
    c.edi = c.esp + 0xA0u;  // 002A52AB lea edi, [esp+0xA0]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A52B2 rep movsd
    c.ecx = c.esp + 0xA0u;  // 002A52B4 lea ecx, [esp+0xA0]
    Push(c, c.ecx);  // 002A52BB push ecx
    CallAt(c, 0x0029B320, 0x002A52C1);  // 002A52BC call 0x0029B320
    c.eax = R32(0x8D5110u);  // 002A52C1 mov eax, [0x008D5110]
    c.esp = c.esp + 0x4u;  // 002A52C6 add esp, 0x04
    if (c.eax == 0) goto loc_002A534D;  // 002A52CB jz 0x002A534D
    c.eax = R32(c.ebp + 0xCu);  // 002A52D1 mov eax, [ebp+0x0C]
    c.ecx = R32(c.eax + 0x1FCu);  // 002A52D4 mov ecx, [eax+0x1FC]
    c.eax = c.eax + 0x1FCu;  // 002A52DA add eax, 0x1FC
    if (c.ecx == 0) goto loc_002A534D;  // 002A52E1 jz 0x002A534D
    c.ecx = c.ecx + 0x6u;  // 002A52E3 add ecx, 0x06
    if (c.ecx == 0) goto loc_002A534D;  // 002A52E6 jz 0x002A534D
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_002A534D;  // 002A52EB jz 0x002A534D
    c.edx = R32(c.ebx + 0xF98u);  // 002A52ED mov edx, [ebx+0xF98]
    Push(c, c.eax);  // 002A52F3 push eax
    c.ecx = c.ebx + c.edx * 4;  // 002A52F4 lea ecx, [ebx+edx*4]
    CallAt(c, 0x0011D600, 0x002A52FC);  // 002A52F7 call 0x0011D600
    c.eax = R32(c.ebx + 0xF98u);  // 002A52FC mov eax, [ebx+0xF98]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x104u));  // 002A5302 imul eax, eax, 0x104
    c.edi = c.eax + c.ebx * 1 + 0x3Cu;  // 002A5308 lea edi, [eax+ebx*1+0x3C]
    c.ecx = 0x41u;  // 002A530C mov ecx, 0x41
    c.esi = c.esp + 0xA0u;  // 002A5311 lea esi, [esp+0xA0]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A5318 rep movsd
    c.ecx = R32(c.ebx + 0xF98u);  // 002A531A mov ecx, [ebx+0xF98]
    W16(c.ebx + c.ecx * 2 + 0xF78u, uint16_t(0x0u));  // 002A5320 mov word ptr [ebx+ecx*2+0xF78], 0x00
    c.edx = R32(c.ebx + 0xF98u);  // 002A532A mov edx, [ebx+0xF98]
    c.ecx = R32(0x8D5A78u);  // 002A5330 mov ecx, [0x008D5A78]
    c.edx = c.edx + 1u;  // 002A5336 inc edx
    c.eax = c.edx;  // 002A5337 mov eax, edx
    ua = c.eax; ub = c.ecx;
    W32(c.ebx + 0xF98u, c.edx);  // 002A533B mov [ebx+0xF98], edx
    if (ua != ub) goto loc_002A534D;  // 002A5341 jnz 0x002A534D
    W32(c.ebx + 0xF98u, 0x0u);  // 002A5343 mov dword ptr [ebx+0xF98], 0x00
loc_002A534D:
    c.eax = R32(c.esp + 0xA0u);  // 002A534D mov eax, [esp+0xA0]
    c.edi = 0u;  // 002A5354 xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 002A5358 mov [esp+0x10], edi
    if (int32_t(ua) <= 0) goto loc_002A57AB;  // 002A535C jle 0x002A57AB
loc_002A5362:
    c.eax = R32(c.esp + c.edi * 4 + 0xA4u);  // 002A5362 mov eax, [esp+edi*4+0xA4]
    c.esi = R32(c.eax + 0x4u);  // 002A5369 mov esi, [eax+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 002A536C movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A5370 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_002A5390;  // 002A5374 jbe 0x002A5390
    c.edx = R32(c.esi + 0x20u);  // 002A5376 mov edx, [esi+0x20]
    c.esp = c.esp;  // 002A5379 lea esp, [esp]
loc_002A5380:
    c.ebx = R32(c.edx);  // 002A5380 mov ebx, [edx]
    if (uint32_t(R16(c.ebx)) == 0x11u) goto loc_002A5393;  // 002A5386 jz 0x002A5393
    c.eax = c.eax + 1u;  // 002A5388 inc eax
    c.edx = c.edx + 0x4u;  // 002A5389 add edx, 0x04
    if (c.eax < c.ecx) goto loc_002A5380;  // 002A538E jb 0x002A5380
loc_002A5390:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A5390 or eax, 0xFFFFFFFF
loc_002A5393:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A5393 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A53C7;  // 002A5399 jz 0x002A53C7
    c.ecx = R32(c.esp + c.edi * 4 + 0xA4u);  // 002A539B mov ecx, [esp+edi*4+0xA4]
    c.edx = R32(c.ecx);  // 002A53A2 mov edx, [ecx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 2)))));  // 002A53A4 movsx ecx, word ptr [edx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A53C7;  // 002A53AB jz 0x002A53C7
    c.edx = R32(c.esi + 0x20u);  // 002A53AD mov edx, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 002A53B0 movzx eax, ax
    c.eax = R32(c.edx + c.eax * 4);  // 002A53B3 mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 002A53B6 mov edx, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 002A53B9 movzx ecx, cx
    c.eax = c.edx + c.ecx * 4;  // 002A53BC lea eax, [edx+ecx*4]
    if (c.eax == 0) goto loc_002A53C7;  // 002A53C1 jz 0x002A53C7
    c.eax = R32(c.eax);  // 002A53C3 mov eax, [eax]
    goto loc_002A53C9;  // 002A53C5 jmp 0x002A53C9
loc_002A53C7:
    c.eax = 0u;  // 002A53C7 xor eax, eax
loc_002A53C9:
    Push(c, c.eax);  // 002A53C9 push eax
    Push(c, 0x7Fu);  // 002A53CA push 0x7F
    c.eax = c.esp + 0x38u;  // 002A53CC lea eax, [esp+0x38]
    Push(c, c.eax);  // 002A53D0 push eax
    c.ecx = c.esp + 0x254u;  // 002A53D1 lea ecx, [esp+0x254]
    Push(c, c.ecx);  // 002A53D8 push ecx
    CallAt(c, 0x000442E0, 0x002A53DE);  // 002A53D9 call 0x000442E0
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x40u)));  // 002A53DE mov dl, byte ptr [esp+0x40]
    c.eax = c.esp + 0x258u;  // 002A53E2 lea eax, [esp+0x258]
    c.esp = c.esp + 0x10u;  // 002A53E9 add esp, 0x10
    W8(c.esp + 0x2C7u, uint8_t((c.edx & 0xFF)));  // 002A53EC mov byte ptr [esp+0x2C7], dl
    c.esi = c.eax + 0x1u;  // 002A53F3 lea esi, [eax+0x01]
loc_002A53F6:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002A53F6 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002A53F8 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002A53F6;  // 002A53FB jnz 0x002A53F6
    ua = c.eax; ub = c.esi;
    c.eax = c.eax - c.esi;  // 002A53FD sub eax, esi
    W32(c.esp + 0x18u, c.eax);  // 002A53FF mov [esp+0x18], eax
    if (ua == ub) goto loc_002A5797;  // 002A5403 jz 0x002A5797
    c.eax = R32(c.ebp + 0xCu);  // 002A5409 mov eax, [ebp+0x0C]
    c.ecx = R32(c.eax + 0x1F4u);  // 002A540C mov ecx, [eax+0x1F4]
    W32(0x9717F0u, c.ecx);  // 002A5412 mov [0x009717F0], ecx
    c.eax = R32(c.eax + 0x1F0u);  // 002A5418 mov eax, [eax+0x1F0]
    c.edx = (c.edx & 0xFF);  // 002A541E movzx edx, dl
    Push(c, 0x1u);  // 002A5421 push 0x01
    c.ecx = c.esp + 0x24Cu;  // 002A5423 lea ecx, [esp+0x24C]
    Push(c, c.edx);  // 002A542A push edx
    W32(0x9717F4u, c.eax);  // 002A542B mov [0x009717F4], eax
    c.eax = c.ecx;  // 002A5430 mov eax, ecx
    W32(0x971800u, c.ecx);  // 002A5432 mov [0x00971800], ecx
    Push(c, c.eax);  // 002A5438 push eax
    c.ecx = c.esp + 0x38u;  // 002A5439 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 002A543D push ecx
    c.edx = c.esp + 0x1D8u;  // 002A543E lea edx, [esp+0x1D8]
    Push(c, c.edx);  // 002A5445 push edx
    W8(c.esp + 0x25Bu, uint8_t(0x0u));  // 002A5446 mov byte ptr [esp+0x25B], 0x00
    W8(c.esp + 0x1DCu, uint8_t(0x0u));  // 002A544E mov byte ptr [esp+0x1DC], 0x00
    CallAt(c, 0x00044500, 0x002A545B);  // 002A5456 call 0x00044500
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x40u)));  // 002A545B mov al, byte ptr [esp+0x40]
    W8(c.esp + 0x25Bu, uint8_t((c.eax & 0xFF)));  // 002A545F mov byte ptr [esp+0x25B], al
    c.eax = (c.eax & 0xFF);  // 002A5466 movzx eax, al
    Push(c, c.eax);  // 002A5469 push eax
    c.ecx = c.esp + 0x1E0u;  // 002A546A lea ecx, [esp+0x1E0]
    Push(c, c.ecx);  // 002A5471 push ecx
    Push(c, 0x7Fu);  // 002A5472 push 0x7F
    c.edx = c.esp + 0x54u;  // 002A5474 lea edx, [esp+0x54]
    Push(c, c.edx);  // 002A5478 push edx
    c.eax = c.esp + 0x74Cu;  // 002A5479 lea eax, [esp+0x74C]
    Push(c, c.eax);  // 002A5480 push eax
    CallAt(c, 0x00044370, 0x002A5486);  // 002A5481 call 0x00044370
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x5Cu)));  // 002A5486 mov cl, byte ptr [esp+0x5C]
    c.esp = c.esp + 0x28u;  // 002A548A add esp, 0x28
    c.edx = c.esp + 0x728u;  // 002A548D lea edx, [esp+0x728]
    W8(c.esp + 0x7A7u, uint8_t((c.ecx & 0xFF)));  // 002A5494 mov byte ptr [esp+0x7A7], cl
    Push(c, c.edx);  // 002A549B push edx
    c.ecx = c.esp + 0x1ACu;  // 002A549C lea ecx, [esp+0x1AC]
    CallAt(c, 0x00011060, 0x002A54A8);  // 002A54A3 call 0x00011060
    c.eax = R32(0x95F638u);  // 002A54A8 mov eax, [0x0095F638]
    c.eax = R32(c.eax + 0x34u);  // 002A54AD mov eax, [eax+0x34]
    c.edx = R32(0x95F630u);  // 002A54B0 mov edx, [0x0095F630]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 002A54B6 mov byte ptr [esp+0x28], 0x00
    c.ecx = R32(c.esp + 0x28u);  // 002A54BB mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 002A54BF push ecx
    Push(c, 0x0u);  // 002A54C0 push 0x00
    Push(c, c.eax);  // 002A54C2 push eax
    Push(c, c.edx);  // 002A54C3 push edx
    c.ebx = c.esp + 0x1B8u;  // 002A54C4 lea ebx, [esp+0x1B8]
    CallAt(c, 0x00290150, 0x002A54D0);  // 002A54CB call 0x00290150
    c.ebx = R32(c.ebp + 0xCu);  // 002A54D0 mov ebx, [ebp+0x0C]
    W32(0x971830u, c.eax);  // 002A54D3 mov [0x00971830], eax
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x20Cu)));  // 002A54D8 mov al, byte ptr [ebx+0x20C]
    SetLow8(c.eax, (c.eax & 0xFF) >> 2u);  // 002A54DE shr al, 0x02
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 002A54E3 jz 0x002A54F3
        c.ecx = c.ebx + 0x1C0u;  // 002A54E5 lea ecx, [ebx+0x1C0]
        W32(0x971804u, c.ecx);  // 002A54EB mov [0x00971804], ecx
        goto loc_002A54FD;  // 002A54F1 jmp 0x002A54FD
    }
    W32(0x971804u, 0x0u);  // 002A54F3 mov dword ptr [0x00971804], 0x00
loc_002A54FD:
    c.eax = R32(c.esp + c.edi * 4 + 0xA4u);  // 002A54FD mov eax, [esp+edi*4+0xA4]
    c.esi = R32(c.eax + 0x4u);  // 002A5504 mov esi, [eax+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 002A5507 movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A550B xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_002A5528;  // 002A550F jbe 0x002A5528
    c.edx = R32(c.esi + 0x20u);  // 002A5511 mov edx, [esi+0x20]
loc_002A5514:
    c.edi = R32(c.edx);  // 002A5514 mov edi, [edx]
    if (uint32_t(R16(c.edi)) == 0x10u) goto loc_002A5561;  // 002A551A jz 0x002A5561
    c.eax = c.eax + 1u;  // 002A551C inc eax
    c.edx = c.edx + 0x4u;  // 002A551D add edx, 0x04
    if (c.eax < c.ecx) goto loc_002A5514;  // 002A5522 jb 0x002A5514
    c.edi = R32(c.esp + 0x10u);  // 002A5524 mov edi, [esp+0x10]
loc_002A5528:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A5528 or eax, 0xFFFFFFFF
loc_002A552B:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A552B movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A5567;  // 002A5531 jz 0x002A5567
    c.ecx = R32(c.esp + c.edi * 4 + 0xA4u);  // 002A5533 mov ecx, [esp+edi*4+0xA4]
    c.edx = R32(c.ecx);  // 002A553A mov edx, [ecx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.eax * 2)))));  // 002A553C movsx ecx, word ptr [edx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A5567;  // 002A5543 jz 0x002A5567
    c.edx = R32(c.esi + 0x20u);  // 002A5545 mov edx, [esi+0x20]
    c.eax = (c.eax & 0xFFFF);  // 002A5548 movzx eax, ax
    c.eax = R32(c.edx + c.eax * 4);  // 002A554B mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x8u);  // 002A554E mov edx, [eax+0x08]
    c.ecx = (c.ecx & 0xFFFF);  // 002A5551 movzx ecx, cx
    c.eax = c.edx + c.ecx * 4;  // 002A5554 lea eax, [edx+ecx*4]
    if (c.eax == 0) goto loc_002A5567;  // 002A5559 jz 0x002A5567
    LoadSS(c, 0, R32(c.eax));  // 002A555B movss xmm0, dword ptr [eax]
    goto loc_002A556A;  // 002A555F jmp 0x002A556A
loc_002A5561:
    c.edi = R32(c.esp + 0x10u);  // 002A5561 mov edi, [esp+0x10]
    goto loc_002A552B;  // 002A5565 jmp 0x002A552B
loc_002A5567:
    c.xmm[0] = X86Xmm{};  // 002A5567 xorps xmm0, xmm0
loc_002A556A:
    c.esi = R32(c.esp + c.edi * 4 + 0xA4u);  // 002A556A mov esi, [esp+edi*4+0xA4]
    c.eax = c.esi;  // 002A5571 mov eax, esi
    W32(0x9717FCu, c.xmm[0].u[0]);  // 002A5573 movss [0x009717FC], xmm0
    CallAt(c, 0x002990D0, 0x002A5580);  // 002A557B call 0x002990D0
    W32(0x9717F8u, c.eax);  // 002A5580 mov [0x009717F8], eax
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x20Cu)));  // 002A5585 mov al, byte ptr [ebx+0x20C]
    SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);  // 002A558B and al, 0x01
    W8(0x97182Cu, uint8_t((c.eax & 0xFF)));  // 002A558D mov byte ptr [0x0097182C], al
    c.esi = R32(c.esi + 0x4u);  // 002A5592 mov esi, [esi+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 002A5595 movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A5599 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_002A55B6;  // 002A559D jbe 0x002A55B6
    c.edx = R32(c.esi + 0x20u);  // 002A559F mov edx, [esi+0x20]
loc_002A55A2:
    c.edi = R32(c.edx);  // 002A55A2 mov edi, [edx]
    if (uint32_t(R16(c.edi)) == 0x17u) goto loc_002A55ED;  // 002A55A8 jz 0x002A55ED
    c.eax = c.eax + 1u;  // 002A55AA inc eax
    c.edx = c.edx + 0x4u;  // 002A55AB add edx, 0x04
    if (c.eax < c.ecx) goto loc_002A55A2;  // 002A55B0 jb 0x002A55A2
    c.edi = R32(c.esp + 0x10u);  // 002A55B2 mov edi, [esp+0x10]
loc_002A55B6:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A55B6 or eax, 0xFFFFFFFF
loc_002A55B9:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A55B9 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A55F3;  // 002A55BF jz 0x002A55F3
    c.ecx = R32(c.esp + c.edi * 4 + 0xA4u);  // 002A55C1 mov ecx, [esp+edi*4+0xA4]
    c.ecx = R32(c.ecx);  // 002A55C8 mov ecx, [ecx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 002A55CA movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A55F3;  // 002A55D1 jz 0x002A55F3
    c.edx = (c.eax & 0xFFFF);  // 002A55D3 movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 002A55D6 mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 002A55D9 mov edx, [eax+edx*4]
    c.eax = (c.ecx & 0xFFFF);  // 002A55DC movzx eax, cx
    c.ecx = R32(c.edx + 0x8u);  // 002A55DF mov ecx, [edx+0x08]
    c.eax = c.ecx + c.eax * 4;  // 002A55E2 lea eax, [ecx+eax*4]
    if (c.eax == 0) goto loc_002A55F3;  // 002A55E7 jz 0x002A55F3
    c.eax = R32(c.eax);  // 002A55E9 mov eax, [eax]
    goto loc_002A55F8;  // 002A55EB jmp 0x002A55F8
loc_002A55ED:
    c.edi = R32(c.esp + 0x10u);  // 002A55ED mov edi, [esp+0x10]
    goto loc_002A55B9;  // 002A55F1 jmp 0x002A55B9
loc_002A55F3:
    c.eax = R32(0x8D5A74u);  // 002A55F3 mov eax, [0x008D5A74]
loc_002A55F8:
    Push(c, c.eax);  // 002A55F8 push eax
    c.ecx = c.esp + 0x3Cu;  // 002A55F9 lea ecx, [esp+0x3C]
    CallAt(c, 0x00011060, 0x002A5602);  // 002A55FD call 0x00011060
    c.edx = R32(c.esp + 0x38u);  // 002A5602 mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 002A5606 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 002A560A mov ecx, [esp+0x40]
    W32(0x971808u, c.edx);  // 002A560E mov [0x00971808], edx
    c.edx = R32(c.esp + 0x44u);  // 002A5614 mov edx, [esp+0x44]
    W32(0x97180Cu, c.eax);  // 002A5618 mov [0x0097180C], eax
    c.eax = R32(c.esp + 0x48u);  // 002A561D mov eax, [esp+0x48]
    W32(0x971814u, c.edx);  // 002A5621 mov [0x00971814], edx
    c.edx = R32(c.esp + 0x50u);  // 002A5627 mov edx, [esp+0x50]
    W32(0x971818u, c.eax);  // 002A562B mov [0x00971818], eax
    c.eax = R32(c.esp + 0x54u);  // 002A5630 mov eax, [esp+0x54]
    W32(0x971810u, c.ecx);  // 002A5634 mov [0x00971810], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 002A563A mov ecx, [esp+0x4C]
    W32(0x971820u, c.edx);  // 002A563E mov [0x00971820], edx
    W32(0x971824u, c.eax);  // 002A5644 mov [0x00971824], eax
    c.eax = R32(c.esp + c.edi * 4 + 0xA4u);  // 002A5649 mov eax, [esp+edi*4+0xA4]
    W32(0x97181Cu, c.ecx);  // 002A5650 mov [0x0097181C], ecx
    c.ecx = R32(c.ebx + 0x204u);  // 002A5656 mov ecx, [ebx+0x204]
    c.edx = 0u;  // 002A565C xor edx, edx
    W32(0x971828u, c.ecx);  // 002A565E mov [0x00971828], ecx
    SetLow8(c.edx, uint32_t(R8(c.ebx + 0x20Cu)));  // 002A5664 mov dl, byte ptr [ebx+0x20C]
    SetLow8(c.edx, (c.edx & 0xFF) >> 1u);  // 002A566A shr dl, 0x01
    c.edx = c.edx & 0x1u;  // 002A566C and edx, 0x01
    W32(0x971834u, c.edx);  // 002A566F mov [0x00971834], edx
    c.esi = R32(c.eax + 0x4u);  // 002A5675 mov esi, [eax+0x04]
    c.ecx = uint32_t(R16(c.esi + 0x1Eu));  // 002A5678 movzx ecx, word ptr [esi+0x1E]
    c.eax = 0u;  // 002A567C xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_002A5695;  // 002A5680 jbe 0x002A5695
    c.edx = R32(c.esi + 0x20u);  // 002A5682 mov edx, [esi+0x20]
loc_002A5685:
    c.ebx = R32(c.edx);  // 002A5685 mov ebx, [edx]
    if (uint32_t(R16(c.ebx)) == 0x18u) goto loc_002A5698;  // 002A568B jz 0x002A5698
    c.eax = c.eax + 1u;  // 002A568D inc eax
    c.edx = c.edx + 0x4u;  // 002A568E add edx, 0x04
    if (c.eax < c.ecx) goto loc_002A5685;  // 002A5693 jb 0x002A5685
loc_002A5695:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002A5695 or eax, 0xFFFFFFFF
loc_002A5698:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002A5698 movsx eax, ax
    if (c.eax == 0xFFFFFFFFu) goto loc_002A56CE;  // 002A569E jz 0x002A56CE
    c.ecx = R32(c.esp + c.edi * 4 + 0xA4u);  // 002A56A0 mov ecx, [esp+edi*4+0xA4]
    c.ecx = R32(c.ecx);  // 002A56A7 mov ecx, [ecx]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2)))));  // 002A56A9 movsx ecx, word ptr [ecx+eax*2]
    if (c.ecx == 0xFFFFFFFFu) goto loc_002A56CE;  // 002A56B0 jz 0x002A56CE
    c.edx = (c.eax & 0xFFFF);  // 002A56B2 movzx edx, ax
    c.eax = R32(c.esi + 0x20u);  // 002A56B5 mov eax, [esi+0x20]
    c.edx = R32(c.eax + c.edx * 4);  // 002A56B8 mov edx, [eax+edx*4]
    c.esi = R32(c.edx + 0x8u);  // 002A56BB mov esi, [edx+0x08]
    c.eax = (c.ecx & 0xFFFF);  // 002A56BE movzx eax, cx
    c.eax = c.eax + c.esi;  // 002A56C1 add eax, esi
    if (c.eax == 0) goto loc_002A56CE;  // 002A56C3 jz 0x002A56CE
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 002A56C5 mov al, byte ptr [eax]
    W8(0x971838u, uint8_t((c.eax & 0xFF)));  // 002A56C7 mov byte ptr [0x00971838], al
    goto loc_002A56D5;  // 002A56CC jmp 0x002A56D5
loc_002A56CE:
    W8(0x971838u, uint8_t(0x0u));  // 002A56CE mov byte ptr [0x00971838], 0x00
loc_002A56D5:
    c.ecx = R32(0x95F5CCu);  // 002A56D5 mov ecx, [0x0095F5CC]
    Push(c, 0x0u);  // 002A56DB push 0x00
    Push(c, 0x30u);  // 002A56DD push 0x30
    CallAt(c, 0x00044850, 0x002A56E4);  // 002A56DF call 0x00044850
    c.esi = c.eax;  // 002A56E4 mov esi, eax
    if (c.esi == 0) goto loc_002A5797;  // 002A56E8 jz 0x002A5797
    LoadSS(c, 0, R32(0x9717FCu));  // 002A56EE movss xmm0, dword ptr [0x009717FC]
    c.ecx = R32(0x9717F4u);  // 002A56F6 mov ecx, [0x009717F4]
    c.edx = R32(0x9717F0u);  // 002A56FC mov edx, [0x009717F0]
    c.eax = R32(0x9717F8u);  // 002A5702 mov eax, [0x009717F8]
    c.ebx = 0u;  // 002A5707 xor ebx, ebx
    W32(c.esi + 0xCu, c.ebx);  // 002A5709 mov [esi+0x0C], ebx
    W16(c.esi + 0x2Au, uint16_t((c.ebx & 0xFFFF)));  // 002A570C mov word ptr [esi+0x2A], bx
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 002A5710 movss [esi+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 002A5715 xorps xmm0, xmm0
    W32(c.esi + 0xCu, c.ecx);  // 002A5718 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 002A571B mov [esi+0x08], edx
    W32(c.esi + 0x10u, c.eax);  // 002A571E mov [esi+0x10], eax
    W32(c.esi + 0x14u, c.ebx);  // 002A5721 mov [esi+0x14], ebx
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 002A5724 movss [esi+0x24], xmm0
    W16(c.esi + 0x28u, uint16_t((c.ebx & 0xFFFF)));  // 002A5729 mov word ptr [esi+0x28], bx
    W32(c.esi + 0x4u, c.ebx);  // 002A572D mov [esi+0x04], ebx
    W16(c.esi + 0x2Au, uint16_t((c.ebx & 0xFFFF)));  // 002A5730 mov word ptr [esi+0x2A], bx
    W32(c.esi, 0x8375E0u);  // 002A5734 mov dword ptr [esi], 0x8375E0
    c.edx = R32(0x971800u);  // 002A573A mov edx, [0x00971800]
    c.ecx = 0u;  // 002A5740 xor ecx, ecx
    if (c.edx == c.ebx) goto loc_002A5775;  // 002A5744 jz 0x002A5775
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 002A5746 mov al, byte ptr [edx]
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_002A5775;  // 002A574A jz 0x002A5775
    c.esp = c.esp;  // 002A574C lea esp, [esp]
loc_002A5750:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_002A575A;  // 002A5752 jl 0x002A575A
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_002A575A;  // 002A5756 jnle 0x002A575A
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 002A5758 add al, 0x20
loc_002A575A:
    c.edi = c.ecx;  // 002A575A mov edi, ecx
    c.ecx = c.ecx << 5u;  // 002A575C shl ecx, 0x05
    c.edi = c.edi >> 27u;  // 002A575F shr edi, 0x1B
    c.edi = c.edi | c.ecx;  // 002A5762 or edi, ecx
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002A5764 movsx ecx, al
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 002A5767 mov al, byte ptr [edx+0x01]
    c.ecx = c.ecx ^ c.edi;  // 002A576A xor ecx, edi
    c.edx = c.edx + 1u;  // 002A576C inc edx
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_002A5750;  // 002A576F jnz 0x002A5750
    c.edi = R32(c.esp + 0x10u);  // 002A5771 mov edi, [esp+0x10]
loc_002A5775:
    W32(c.esi + 0x4u, c.ecx);  // 002A5775 mov [esi+0x04], ecx
    Push(c, c.ebx);  // 002A5778 push ebx
    c.ecx = c.esi;  // 002A5779 mov ecx, esi
    W32(c.esi + 0x2Cu, c.ebx);  // 002A577B mov [esi+0x2C], ebx
    CallAt(c, 0x002A46D0, 0x002A5783);  // 002A577E call 0x002A46D0
    c.ecx = R32(c.ebp + 0x10u);  // 002A5783 mov ecx, [ebp+0x10]
    c.eax = R32(c.ecx);  // 002A5786 mov eax, [ecx]
    if (int32_t(c.eax) < int32_t(0x10u)) {  // 002A578B jnl 0x002A5793
        W32(c.ecx + c.eax * 4 + 0x4u, c.esi);  // 002A578D mov [ecx+eax*4+0x04], esi
        W32(c.ecx, R32(c.ecx) + 1u);  // 002A5791 inc [ecx]
    }
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) + 1u);  // 002A5793 inc [esp+0x14]
loc_002A5797:
    c.eax = R32(c.esp + 0xA0u);  // 002A5797 mov eax, [esp+0xA0]
    c.edi = c.edi + 1u;  // 002A579E inc edi
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 002A57A1 mov [esp+0x10], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_002A5362;  // 002A57A5 jl 0x002A5362
loc_002A57AB:
    W32(c.esp + 0x724u, 0x0u);  // 002A57AB mov dword ptr [esp+0x724], 0x00
loc_002A57B6:
    c.eax = c.esp + 0x2D0u;  // 002A57B6 lea eax, [esp+0x2D0]
    W32(c.esp + 0x2C8u, 0x8376B8u);  // 002A57BD mov dword ptr [esp+0x2C8], 0x8376B8
    CallAt(c, 0x000237B0, 0x002A57CD);  // 002A57C8 call 0x000237B0
    c.eax = c.esp + 0x2D0u;  // 002A57CD lea eax, [esp+0x2D0]
    W32(c.esp + 0x2D0u, 0x8376C0u);  // 002A57D4 mov dword ptr [esp+0x2D0], 0x8376C0
    W8(c.esp + 0x520u, uint8_t(0x0u));  // 002A57DF mov byte ptr [esp+0x520], 0x00
    CallAt(c, 0x000237B0, 0x002A57EC);  // 002A57E7 call 0x000237B0
    c.eax = R32(c.esp + 0x1Cu);  // 002A57EC mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x24u);  // 002A57F0 mov ecx, [esp+0x24]
    c.eax = c.eax + 0x4u;  // 002A57F4 add eax, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.eax);  // 002A57F9 mov [esp+0x1C], eax
    if (ua != ub) goto loc_002A4F54;  // 002A57FD jnz 0x002A4F54
loc_002A5803:
    c.eax = R32(c.esp + 0x14u);  // 002A5803 mov eax, [esp+0x14]
    c.edi = Pop(c);  // 002A5807 pop edi
    c.esi = Pop(c);  // 002A5808 pop esi
    c.ebx = Pop(c);  // 002A5809 pop ebx
    c.esp = c.ebp;  // 002A580A mov esp, ebp
    c.ebp = Pop(c);  // 002A580C pop ebp
    return Ret(c, 0x10);  // 002A580D ret 0x10
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002A4EC0) { decomp::FxEffect_StartParticles(ctx); }
