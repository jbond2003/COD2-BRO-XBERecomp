// agent 2, round 16: physics world, pool, ragdoll and constraint functions, drafted by tools/decomp/draft.py and reviewed against the game's
// listing, register for register (src/decomp/regs.h); checked with hand-built worlds and shapes
// (tools/decomp/tests/a2_r16.h) and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a2_r16(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a2_r16(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a2_r16(c, 0));
    x87_pop(c);
}

// PhysWorld_RemoveBodyConstraints (000B5010): (body): every constraint of the world ([0x90a87c]) that holds the body
// (at +0 or +4) is removed from its pool: the pools at +0x1fc, +0x228, +0x23c, +0x250, +0x278, +0x28c and +0x2a0
// by their remove functions (0xb5c00, 0xb5c90, 0xb5d10, 0xb5da0, 0xb6250, 0xb5e80, 0xb5f10), the pool at +0x264 in
// place (its last used slot moved into the freed one, or every slot reset when it held one); the index stays on the
// slot a removal fills
void PhysWorld_RemoveBodyConstraints(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000B5010 push ecx
    c.eax = R32(0x90A87Cu);  // 000B5011 mov eax, [0x0090A87C]
    c.ecx = R32(c.eax + 0x20Cu);  // 000B5016 mov ecx, [eax+0x20C]
    Push(c, c.esi);  // 000B501C push esi
    c.esi = 0u;  // 000B501D xor esi, esi
    ua = c.ecx;
    Push(c, c.edi);  // 000B5021 push edi
    if (int32_t(ua) <= 0) goto loc_000B5062;  // 000B5022 jle 0x000B5062
loc_000B5024:
    c.ecx = R32(c.eax + 0x200u);  // 000B5024 mov ecx, [eax+0x200]
    c.ecx = R32(c.ecx + c.esi * 4);  // 000B502A mov ecx, [ecx+esi*4]
    c.edx = R32(c.ecx);  // 000B502D mov edx, [ecx]
    if (c.edx != 0) {  // 000B5031 jz 0x000B5039
        if (c.edx == R32(c.esp + 0x10u)) goto loc_000B5046;  // 000B5037 jz 0x000B5046
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B5039 mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B5059;  // 000B503E jz 0x000B5059
    if (c.edx != R32(c.esp + 0x10u)) goto loc_000B5059;  // 000B5044 jnz 0x000B5059
loc_000B5046:
    Push(c, c.ecx);  // 000B5046 push ecx
    c.ecx = c.eax + 0x1FCu;  // 000B5047 lea ecx, [eax+0x1FC]
    CallAt(c, 0x000B5C00, 0x000B5052);  // 000B504D call 0x000B5C00
    c.eax = R32(0x90A87Cu);  // 000B5052 mov eax, [0x0090A87C]
    goto loc_000B505A;  // 000B5057 jmp 0x000B505A
loc_000B5059:
    c.esi = c.esi + 1u;  // 000B5059 inc esi
loc_000B505A:
    if (int32_t(c.esi) < int32_t(R32(c.eax + 0x20Cu))) goto loc_000B5024;  // 000B5060 jl 0x000B5024
loc_000B5062:
    c.ecx = R32(c.eax + 0x238u);  // 000B5062 mov ecx, [eax+0x238]
    c.esi = 0u;  // 000B5068 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_000B50AE;  // 000B506C jle 0x000B50AE
    c.edi = c.edi;  // 000B506E mov edi, edi
loc_000B5070:
    c.edx = R32(c.eax + 0x22Cu);  // 000B5070 mov edx, [eax+0x22C]
    c.ecx = R32(c.edx + c.esi * 4);  // 000B5076 mov ecx, [edx+esi*4]
    c.edx = R32(c.ecx);  // 000B5079 mov edx, [ecx]
    if (c.edx != 0) {  // 000B507D jz 0x000B5085
        if (c.edx == R32(c.esp + 0x10u)) goto loc_000B5092;  // 000B5083 jz 0x000B5092
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B5085 mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B50A5;  // 000B508A jz 0x000B50A5
    if (c.edx != R32(c.esp + 0x10u)) goto loc_000B50A5;  // 000B5090 jnz 0x000B50A5
loc_000B5092:
    Push(c, c.ecx);  // 000B5092 push ecx
    c.ecx = c.eax + 0x228u;  // 000B5093 lea ecx, [eax+0x228]
    CallAt(c, 0x000B5C90, 0x000B509E);  // 000B5099 call 0x000B5C90
    c.eax = R32(0x90A87Cu);  // 000B509E mov eax, [0x0090A87C]
    goto loc_000B50A6;  // 000B50A3 jmp 0x000B50A6
loc_000B50A5:
    c.esi = c.esi + 1u;  // 000B50A5 inc esi
loc_000B50A6:
    if (int32_t(c.esi) < int32_t(R32(c.eax + 0x238u))) goto loc_000B5070;  // 000B50AC jl 0x000B5070
loc_000B50AE:
    c.ecx = R32(c.eax + 0x24Cu);  // 000B50AE mov ecx, [eax+0x24C]
    c.esi = 0u;  // 000B50B4 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_000B50FE;  // 000B50B8 jle 0x000B50FE
    c.ebx = c.ebx;  // 000B50BA lea ebx, [ebx]
loc_000B50C0:
    c.ecx = R32(c.eax + 0x240u);  // 000B50C0 mov ecx, [eax+0x240]
    c.ecx = R32(c.ecx + c.esi * 4);  // 000B50C6 mov ecx, [ecx+esi*4]
    c.edx = R32(c.ecx);  // 000B50C9 mov edx, [ecx]
    if (c.edx != 0) {  // 000B50CD jz 0x000B50D5
        if (c.edx == R32(c.esp + 0x10u)) goto loc_000B50E2;  // 000B50D3 jz 0x000B50E2
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B50D5 mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B50F5;  // 000B50DA jz 0x000B50F5
    if (c.edx != R32(c.esp + 0x10u)) goto loc_000B50F5;  // 000B50E0 jnz 0x000B50F5
loc_000B50E2:
    Push(c, c.ecx);  // 000B50E2 push ecx
    c.ecx = c.eax + 0x23Cu;  // 000B50E3 lea ecx, [eax+0x23C]
    CallAt(c, 0x000B5D10, 0x000B50EE);  // 000B50E9 call 0x000B5D10
    c.eax = R32(0x90A87Cu);  // 000B50EE mov eax, [0x0090A87C]
    goto loc_000B50F6;  // 000B50F3 jmp 0x000B50F6
loc_000B50F5:
    c.esi = c.esi + 1u;  // 000B50F5 inc esi
loc_000B50F6:
    if (int32_t(c.esi) < int32_t(R32(c.eax + 0x24Cu))) goto loc_000B50C0;  // 000B50FC jl 0x000B50C0
loc_000B50FE:
    c.ecx = R32(c.eax + 0x260u);  // 000B50FE mov ecx, [eax+0x260]
    c.esi = 0u;  // 000B5104 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_000B514E;  // 000B5108 jle 0x000B514E
    c.ebx = c.ebx;  // 000B510A lea ebx, [ebx]
loc_000B5110:
    c.edx = R32(c.eax + 0x254u);  // 000B5110 mov edx, [eax+0x254]
    c.ecx = R32(c.edx + c.esi * 4);  // 000B5116 mov ecx, [edx+esi*4]
    c.edx = R32(c.ecx);  // 000B5119 mov edx, [ecx]
    if (c.edx != 0) {  // 000B511D jz 0x000B5125
        if (c.edx == R32(c.esp + 0x10u)) goto loc_000B5132;  // 000B5123 jz 0x000B5132
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B5125 mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B5145;  // 000B512A jz 0x000B5145
    if (c.edx != R32(c.esp + 0x10u)) goto loc_000B5145;  // 000B5130 jnz 0x000B5145
loc_000B5132:
    Push(c, c.ecx);  // 000B5132 push ecx
    c.ecx = c.eax + 0x250u;  // 000B5133 lea ecx, [eax+0x250]
    CallAt(c, 0x000B5DA0, 0x000B513E);  // 000B5139 call 0x000B5DA0
    c.eax = R32(0x90A87Cu);  // 000B513E mov eax, [0x0090A87C]
    goto loc_000B5146;  // 000B5143 jmp 0x000B5146
loc_000B5145:
    c.esi = c.esi + 1u;  // 000B5145 inc esi
loc_000B5146:
    if (int32_t(c.esi) < int32_t(R32(c.eax + 0x260u))) goto loc_000B5110;  // 000B514C jl 0x000B5110
loc_000B514E:
    c.ecx = R32(c.eax + 0x274u);  // 000B514E mov ecx, [eax+0x274]
    c.edi = 0u;  // 000B5154 xor edi, edi
    ua = c.ecx;
    W32(c.esp + 0x8u, c.edi);  // 000B5158 mov [esp+0x08], edi
    if (int32_t(ua) <= 0) goto loc_000B5236;  // 000B515C jle 0x000B5236
    Push(c, c.ebx);  // 000B5162 push ebx
    Push(c, c.ebp);  // 000B5163 push ebp
loc_000B5164:
    c.ecx = R32(c.eax + 0x268u);  // 000B5164 mov ecx, [eax+0x268]
    c.ecx = R32(c.ecx + c.edi * 4);  // 000B516A mov ecx, [ecx+edi*4]
    c.edx = R32(c.ecx);  // 000B516D mov edx, [ecx]
    if (c.edx != 0) {  // 000B5171 jz 0x000B5179
        if (c.edx == R32(c.esp + 0x18u)) goto loc_000B518E;  // 000B5177 jz 0x000B518E
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B5179 mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B5223;  // 000B517E jz 0x000B5223
    if (c.edx != R32(c.esp + 0x18u)) goto loc_000B5223;  // 000B5188 jnz 0x000B5223
loc_000B518E:
    c.ebx = R32(c.eax + 0x264u);  // 000B518E mov ebx, [eax+0x264]
    c.edx = R32(c.eax + 0x26Cu);  // 000B5194 mov edx, [eax+0x26C]
    c.eax = c.eax + 0x264u;  // 000B519A add eax, 0x264
    c.ecx = c.ecx - c.ebx;  // 000B519F sub ecx, ebx
    c.ecx = uint32_t(int32_t(c.ecx) >> 4u);  // 000B51A1 sar ecx, 0x04
    c.ebp = c.ecx;  // 000B51A4 mov ebp, ecx
    c.ecx = R32(c.eax + 0x10u);  // 000B51A6 mov ecx, [eax+0x10]
    ua = c.ecx; ub = 0x1u;
    c.esi = R32(c.edx + c.ebp * 4);  // 000B51AC mov esi, [edx+ebp*4]
    if (ua != ub) goto loc_000B51E9;  // 000B51AF jnz 0x000B51E9
    c.edx = R32(c.eax + 0xCu);  // 000B51B1 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 000B51B4 xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_000B51DB;  // 000B51B8 jle 0x000B51DB
    c.edx = 0u;  // 000B51BA xor edx, edx
    c.esp = c.esp;  // 000B51BC lea esp, [esp]
loc_000B51C0:
    c.esi = R32(c.eax + 0x8u);  // 000B51C0 mov esi, [eax+0x08]
    W32(c.esi + c.ecx * 4, c.ecx);  // 000B51C3 mov [esi+ecx*4], ecx
    c.esi = R32(c.eax);  // 000B51C6 mov esi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 000B51C8 mov ebx, [eax+0x04]
    c.esi = c.esi + c.edx;  // 000B51CB add esi, edx
    W32(c.ebx + c.ecx * 4, c.esi);  // 000B51CD mov [ebx+ecx*4], esi
    c.esi = R32(c.eax + 0xCu);  // 000B51D0 mov esi, [eax+0x0C]
    c.ecx = c.ecx + 1u;  // 000B51D3 inc ecx
    c.edx = c.edx + 0x10u;  // 000B51D4 add edx, 0x10
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_000B51C0;  // 000B51D9 jl 0x000B51C0
loc_000B51DB:
    W32(c.eax + 0x10u, 0x0u);  // 000B51DB mov dword ptr [eax+0x10], 0x00
    c.eax = R32(0x90A87Cu);  // 000B51E2 mov eax, [0x0090A87C]
    goto loc_000B5228;  // 000B51E7 jmp 0x000B5228
loc_000B51E9:
    c.edx = R32(c.eax + 0x4u);  // 000B51E9 mov edx, [eax+0x04]
    c.ecx = c.ecx - 1u;  // 000B51EC dec ecx
    W32(c.eax + 0x10u, c.ecx);  // 000B51ED mov [eax+0x10], ecx
    c.edi = R32(c.edx + c.ecx * 4);  // 000B51F0 mov edi, [edx+ecx*4]
    c.ecx = c.edi;  // 000B51F3 mov ecx, edi
    c.ecx = c.ecx - c.ebx;  // 000B51F5 sub ecx, ebx
    c.ebx = R32(c.edx + c.esi * 4);  // 000B51F7 mov ebx, [edx+esi*4]
    W32(c.edx + c.esi * 4, c.edi);  // 000B51FA mov [edx+esi*4], edi
    c.edx = R32(c.eax + 0x10u);  // 000B51FD mov edx, [eax+0x10]
    c.edi = R32(c.eax + 0x4u);  // 000B5200 mov edi, [eax+0x04]
    W32(c.edi + c.edx * 4, c.ebx);  // 000B5203 mov [edi+edx*4], ebx
    c.edi = R32(c.eax + 0x10u);  // 000B5206 mov edi, [eax+0x10]
    c.edx = R32(c.eax + 0x8u);  // 000B5209 mov edx, [eax+0x08]
    W32(c.edx + c.ebp * 4, c.edi);  // 000B520C mov [edx+ebp*4], edi
    c.eax = R32(c.eax + 0x8u);  // 000B520F mov eax, [eax+0x08]
    c.edi = R32(c.esp + 0x10u);  // 000B5212 mov edi, [esp+0x10]
    c.ecx = uint32_t(int32_t(c.ecx) >> 4u);  // 000B5216 sar ecx, 0x04
    W32(c.eax + c.ecx * 4, c.esi);  // 000B5219 mov [eax+ecx*4], esi
    c.eax = R32(0x90A87Cu);  // 000B521C mov eax, [0x0090A87C]
    goto loc_000B5228;  // 000B5221 jmp 0x000B5228
loc_000B5223:
    c.edi = c.edi + 1u;  // 000B5223 inc edi
    W32(c.esp + 0x10u, c.edi);  // 000B5224 mov [esp+0x10], edi
loc_000B5228:
    if (int32_t(c.edi) < int32_t(R32(c.eax + 0x274u))) goto loc_000B5164;  // 000B522E jl 0x000B5164
    c.ebp = Pop(c);  // 000B5234 pop ebp
    c.ebx = Pop(c);  // 000B5235 pop ebx
loc_000B5236:
    c.ecx = R32(c.eax + 0x288u);  // 000B5236 mov ecx, [eax+0x288]
    c.esi = 0u;  // 000B523C xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_000B5280;  // 000B5240 jle 0x000B5280
loc_000B5242:
    c.ecx = R32(c.eax + 0x27Cu);  // 000B5242 mov ecx, [eax+0x27C]
    c.ecx = R32(c.ecx + c.esi * 4);  // 000B5248 mov ecx, [ecx+esi*4]
    c.edx = R32(c.ecx);  // 000B524B mov edx, [ecx]
    if (c.edx != 0) {  // 000B524F jz 0x000B5257
        if (c.edx == R32(c.esp + 0x10u)) goto loc_000B5264;  // 000B5255 jz 0x000B5264
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B5257 mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B5277;  // 000B525C jz 0x000B5277
    if (c.edx != R32(c.esp + 0x10u)) goto loc_000B5277;  // 000B5262 jnz 0x000B5277
loc_000B5264:
    Push(c, c.ecx);  // 000B5264 push ecx
    c.ecx = c.eax + 0x278u;  // 000B5265 lea ecx, [eax+0x278]
    CallAt(c, 0x000B6250, 0x000B5270);  // 000B526B call 0x000B6250
    c.eax = R32(0x90A87Cu);  // 000B5270 mov eax, [0x0090A87C]
    goto loc_000B5278;  // 000B5275 jmp 0x000B5278
loc_000B5277:
    c.esi = c.esi + 1u;  // 000B5277 inc esi
loc_000B5278:
    if (int32_t(c.esi) < int32_t(R32(c.eax + 0x288u))) goto loc_000B5242;  // 000B527E jl 0x000B5242
loc_000B5280:
    c.ecx = R32(c.eax + 0x29Cu);  // 000B5280 mov ecx, [eax+0x29C]
    c.esi = 0u;  // 000B5286 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_000B52CE;  // 000B528A jle 0x000B52CE
    c.esp = c.esp;  // 000B528C lea esp, [esp]
loc_000B5290:
    c.edx = R32(c.eax + 0x290u);  // 000B5290 mov edx, [eax+0x290]
    c.ecx = R32(c.edx + c.esi * 4);  // 000B5296 mov ecx, [edx+esi*4]
    c.edx = R32(c.ecx);  // 000B5299 mov edx, [ecx]
    if (c.edx != 0) {  // 000B529D jz 0x000B52A5
        if (c.edx == R32(c.esp + 0x10u)) goto loc_000B52B2;  // 000B52A3 jz 0x000B52B2
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B52A5 mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B52C5;  // 000B52AA jz 0x000B52C5
    if (c.edx != R32(c.esp + 0x10u)) goto loc_000B52C5;  // 000B52B0 jnz 0x000B52C5
loc_000B52B2:
    Push(c, c.ecx);  // 000B52B2 push ecx
    c.ecx = c.eax + 0x28Cu;  // 000B52B3 lea ecx, [eax+0x28C]
    CallAt(c, 0x000B5E80, 0x000B52BE);  // 000B52B9 call 0x000B5E80
    c.eax = R32(0x90A87Cu);  // 000B52BE mov eax, [0x0090A87C]
    goto loc_000B52C6;  // 000B52C3 jmp 0x000B52C6
loc_000B52C5:
    c.esi = c.esi + 1u;  // 000B52C5 inc esi
loc_000B52C6:
    if (int32_t(c.esi) < int32_t(R32(c.eax + 0x29Cu))) goto loc_000B5290;  // 000B52CC jl 0x000B5290
loc_000B52CE:
    c.ecx = R32(c.eax + 0x2B0u);  // 000B52CE mov ecx, [eax+0x2B0]
    c.esi = 0u;  // 000B52D4 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_000B531E;  // 000B52D8 jle 0x000B531E
    c.ebx = c.ebx;  // 000B52DA lea ebx, [ebx]
loc_000B52E0:
    c.ecx = R32(c.eax + 0x2A4u);  // 000B52E0 mov ecx, [eax+0x2A4]
    c.ecx = R32(c.ecx + c.esi * 4);  // 000B52E6 mov ecx, [ecx+esi*4]
    c.edx = R32(c.ecx);  // 000B52E9 mov edx, [ecx]
    if (c.edx != 0) {  // 000B52ED jz 0x000B52F5
        if (c.edx == R32(c.esp + 0x10u)) goto loc_000B5302;  // 000B52F3 jz 0x000B5302
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B52F5 mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B5315;  // 000B52FA jz 0x000B5315
    if (c.edx != R32(c.esp + 0x10u)) goto loc_000B5315;  // 000B5300 jnz 0x000B5315
loc_000B5302:
    Push(c, c.ecx);  // 000B5302 push ecx
    c.ecx = c.eax + 0x2A0u;  // 000B5303 lea ecx, [eax+0x2A0]
    CallAt(c, 0x000B5F10, 0x000B530E);  // 000B5309 call 0x000B5F10
    c.eax = R32(0x90A87Cu);  // 000B530E mov eax, [0x0090A87C]
    goto loc_000B5316;  // 000B5313 jmp 0x000B5316
loc_000B5315:
    c.esi = c.esi + 1u;  // 000B5315 inc esi
loc_000B5316:
    if (int32_t(c.esi) < int32_t(R32(c.eax + 0x2B0u))) goto loc_000B52E0;  // 000B531C jl 0x000B52E0
loc_000B531E:
    c.edi = Pop(c);  // 000B531E pop edi
    c.esi = Pop(c);  // 000B531F pop esi
    c.ecx = Pop(c);  // 000B5320 pop ecx
    return Ret(c);  // 000B5321 ret
}

// Phys_SphereShapeContact (000B26C0): (sphere, xform, shape, out): the sphere's centre (+0x10) moved by the 4x4 xform
// is tested against the shape by its vtable's [+0x10]; when that reports no overlap the closest point is written to
// out+0x20 and 0 returned, else the support and closest points are refined by Gjk_ClosestPoints (0xb1b40) up to six
// times while it reports progress, the separation normalised and, when it is within the sphere's radius (+0x1c) and
// still shrinking, out (+0 and +0x10, the two contact points) set from it and 1 returned (al)
void Phys_SphereShapeContact(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 000B26C0 push ebp
    c.ebp = c.esp;  // 000B26C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B26C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xD4u;  // 000B26C6 sub esp, 0xD4
    c.eax = R32(c.ebp + 0xCu);  // 000B26CC mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 000B26CF push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 000B26D0 mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 000B26D3 push esi
    c.esi = c.eax;  // 000B26D4 mov esi, eax
    Push(c, c.edi);  // 000B26D6 push edi
    c.ecx = 0x10u;  // 000B26D7 mov ecx, 0x10
    c.edi = c.esp + 0xA0u;  // 000B26DC lea edi, [esp+0xA0]
    x86_rep_movs(c, kernel::g_base, 4);  // 000B26E3 rep movsd
    c.ecx = R32(c.ebx + 0x1Cu);  // 000B26E5 mov ecx, [ebx+0x1C]
    W32(c.esp + 0x1Cu, c.ecx);  // 000B26E8 mov [esp+0x1C], ecx
    c.edx = c.ebx + 0x10u;  // 000B26EC lea edx, [ebx+0x10]
    c.ecx = R32(c.edx);  // 000B26EF mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 000B26F1 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000B26F5 mov ecx, [edx+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 000B26F8 mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000B26FC mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B26FF mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 000B2702 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 000B2706 mov [esp+0x4C], edx
    c.ecx = c.eax;  // 000B270A mov ecx, eax
    c.edx = R32(c.ecx);  // 000B270C mov edx, [ecx]
    W32(c.esp + 0x90u, c.edx);  // 000B270E mov [esp+0x90], edx
    c.edx = R32(c.ecx + 0x4u);  // 000B2715 mov edx, [ecx+0x04]
    W32(c.esp + 0x94u, c.edx);  // 000B2718 mov [esp+0x94], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B271F mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B2722 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x98u, c.edx);  // 000B2725 mov [esp+0x98], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B272C movaps xmm0, [esp+0x40]
    W32(c.esp + 0x9Cu, c.ecx);  // 000B2731 mov [esp+0x9C], ecx
    c.edx = c.eax + 0x10u;  // 000B2738 lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 000B273B mov ecx, [edx]
    W32(c.esp + 0x80u, c.ecx);  // 000B273D mov [esp+0x80], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000B2744 mov ecx, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000B2747 movaps xmm2, [esp+0x90]
    W32(c.esp + 0x84u, c.ecx);  // 000B274F mov [esp+0x84], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000B2756 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000B2759 mov edx, [edx+0x0C]
    W32(c.esp + 0x88u, c.ecx);  // 000B275C mov [esp+0x88], ecx
    c.ecx = c.eax + 0x20u;  // 000B2763 lea ecx, [eax+0x20]
    W32(c.esp + 0x8Cu, c.edx);  // 000B2766 mov [esp+0x8C], edx
    c.edx = R32(c.ecx);  // 000B276D mov edx, [ecx]
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000B276F movaps xmm3, [esp+0x80]
    W32(c.esp + 0x20u, c.edx);  // 000B2777 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000B277B mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000B277E mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B2782 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B2785 mov ecx, [ecx+0x0C]
    c.eax = c.eax + 0x30u;  // 000B2788 add eax, 0x30
    W32(c.esp + 0x3Cu, c.eax);  // 000B278B mov [esp+0x3C], eax
    W32(c.esp + 0x28u, c.edx);  // 000B278F mov [esp+0x28], edx
    c.edx = R32(c.eax);  // 000B2793 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 000B2795 mov [esp+0x2C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000B2799 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 000B279C mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 000B27A0 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000B27A3 mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 000B27A6 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B27A9 shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000B27AD mulps xmm2, xmm1
    W32(c.esp + 0x5Cu, c.eax);  // 000B27B0 mov [esp+0x5C], eax
    W32(c.esp + 0x54u, c.ecx);  // 000B27B4 mov [esp+0x54], ecx
    c.ecx = R32(c.ebp + 0x10u);  // 000B27B8 mov ecx, [ebp+0x10]
    W32(c.esp + 0x58u, c.edx);  // 000B27BB mov [esp+0x58], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B27BF movaps xmm1, [esp+0x50]
    c.edx = R32(c.ecx);  // 000B27C4 mov edx, [ecx]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B27C6 addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000B27C9 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B27CC shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000B27D0 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000B27D3 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000B27D6 shufps xmm2, xmm0, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B27DA movaps xmm0, [esp+0x20]
    c.eax = c.esp + 0x7Cu;  // 000B27DF lea eax, [esp+0x7C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B27E3 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B27E6 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000B27E9 addps xmm1, xmm0
    Push(c, c.eax);  // 000B27EC push eax
    W32(c.esp + 0x80u, 0xFFFFFFFFu);  // 000B27ED mov dword ptr [esp+0x80], 0xFFFFFFFF
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000B27F8 movaps [esp+0x24], xmm1
    c.eax = c.esp + 0x54u;  // 000B27FD lea eax, [esp+0x54]
    Push(c, c.eax);  // 000B2801 push eax
    c.eax = R32(c.esp + 0x24u);  // 000B2802 mov eax, [esp+0x24]
    Push(c, c.eax);  // 000B2806 push eax
    c.eax = c.esp + 0x2Cu;  // 000B2807 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 000B280B push eax
    CallAt(c, R32(c.edx + 0x10u), 0x000B280F);  // 000B280C call [edx+0x10]
    c.edx = R32(c.esp + 0x60u);  // 000B280F mov edx, [esp+0x60]
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x64u);  // 000B2815 mov eax, [esp+0x64]
    if (ua != 0) goto loc_000B283D;  // 000B2819 jnz 0x000B283D
    c.ecx = R32(c.ebp + 0x14u);  // 000B281B mov ecx, [ebp+0x14]
    c.ecx = c.ecx + 0x20u;  // 000B281E add ecx, 0x20
    W32(c.ecx, c.edx);  // 000B2821 mov [ecx], edx
    c.edx = R32(c.esp + 0x68u);  // 000B2823 mov edx, [esp+0x68]
    W32(c.ecx + 0x4u, c.eax);  // 000B2827 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x6Cu);  // 000B282A mov eax, [esp+0x6C]
    W32(c.ecx + 0x8u, c.edx);  // 000B282E mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 000B2831 mov [ecx+0x0C], eax
loc_000B2834:
    SetLow8(c.eax, 0u);  // 000B2834 xor al, al
    c.edi = Pop(c);  // 000B2836 pop edi
    c.esi = Pop(c);  // 000B2837 pop esi
    c.ebx = Pop(c);  // 000B2838 pop ebx
    c.esp = c.ebp;  // 000B2839 mov esp, ebp
    c.ebp = Pop(c);  // 000B283B pop ebp
    return Ret(c);  // 000B283C ret
loc_000B283D:
    c.edi = R32(c.ebp + 0x14u);  // 000B283D mov edi, [ebp+0x14]
    LoadSS(c, 0, R32(0x7CCE18u));  // 000B2840 movss xmm0, dword ptr [0x007CCE18]
    c.esi = c.edi + 0x20u;  // 000B2848 lea esi, [edi+0x20]
    c.ecx = c.esi;  // 000B284B mov ecx, esi
    W32(c.ecx, c.edx);  // 000B284D mov [ecx], edx
    c.edx = R32(c.esp + 0x68u);  // 000B284F mov edx, [esp+0x68]
    W32(c.ecx + 0x4u, c.eax);  // 000B2853 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x6Cu);  // 000B2856 mov eax, [esp+0x6C]
    W32(c.ecx + 0x8u, c.edx);  // 000B285A mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 000B285D mov [ecx+0x0C], eax
loc_000B2860:
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000B2860 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, 0x0u);  // 000B2866 mov dword ptr [esp+0x18], 0x00
    c.edi = c.edi;  // 000B286E mov edi, edi
loc_000B2870:
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B2870 movaps xmm0, [esp+0xD0]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B2878 movaps xmm1, [esp+0x60]
    Push(c, 0x0u);  // 000B287D push 0x00
    Push(c, 0x0u);  // 000B287F push 0x00
    Push(c, 0x0u);  // 000B2881 push 0x00
    Push(c, 0x0u);  // 000B2883 push 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000B2885 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B2888 movaps [esp+0x50], xmm0
    c.edx = R32(c.esp + 0x54u);  // 000B288D mov edx, [esp+0x54]
    c.ecx = R32(c.esp + 0x50u);  // 000B2891 mov ecx, [esp+0x50]
    c.eax = R32(c.esp + 0x58u);  // 000B2895 mov eax, [esp+0x58]
    Push(c, 0x1u);  // 000B2899 push 0x01
    W32(c.esp + 0xE8u, c.edx);  // 000B289B mov [esp+0xE8], edx
    c.edx = R32(0x8BD430u);  // 000B28A2 mov edx, [0x008BD430]
    Push(c, c.edx);  // 000B28A8 push edx
    W32(c.esp + 0xE8u, c.ecx);  // 000B28A9 mov [esp+0xE8], ecx
    c.ecx = R32(c.esp + 0x64u);  // 000B28B0 mov ecx, [esp+0x64]
    W32(c.esp + 0xF0u, c.eax);  // 000B28B4 mov [esp+0xF0], eax
    c.eax = R32(c.ebp + 0x10u);  // 000B28BB mov eax, [ebp+0x10]
    Push(c, c.edi);  // 000B28BE push edi
    W32(c.esp + 0xF8u, c.ecx);  // 000B28BF mov [esp+0xF8], ecx
    Push(c, c.eax);  // 000B28C6 push eax
    c.ecx = c.esp + 0xC0u;  // 000B28C7 lea ecx, [esp+0xC0]
    Push(c, c.ecx);  // 000B28CE push ecx
    Push(c, c.ebx);  // 000B28CF push ebx
    CallAt(c, 0x000B1B40, 0x000B28D5);  // 000B28D0 call 0x000B1B40
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B28D5 movaps xmm0, [esi]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B28D8 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 000B28DB movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000B28DE movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B28E1 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B28E5 shufps xmm2, xmm0, 0x55
    c.esp = c.esp + 0x28u;  // 000B28E9 add esp, 0x28
    ua = c.eax;
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000B28EE addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000B28F2 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B28F6 movaps [esp+0x20], xmm0
    if (ua != 0) {  // 000B28FB jz 0x000B2918
        c.eax = R32(c.esp + 0x18u);  // 000B28FD mov eax, [esp+0x18]
        c.eax = c.eax + 1u;  // 000B2901 inc eax
        ua = c.eax; ub = 0x5u;
        W32(c.esp + 0x18u, c.eax);  // 000B2905 mov [esp+0x18], eax
        if (ua <= ub) goto loc_000B2870;  // 000B2909 jbe 0x000B2870
        SetLow8(c.eax, 0u);  // 000B290F xor al, al
        c.edi = Pop(c);  // 000B2911 pop edi
        c.esi = Pop(c);  // 000B2912 pop esi
        c.ebx = Pop(c);  // 000B2913 pop ebx
        c.esp = c.ebp;  // 000B2914 mov esp, ebp
        c.ebp = Pop(c);  // 000B2916 pop ebp
        return Ret(c);  // 000B2917 ret
    }
    c.edx = R32(c.esp + 0x18u);  // 000B2918 mov edx, [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000B291C fild [esp+0x18]
    if (int32_t(c.edx) < 0) {  // 000B2922 jnl 0x000B292A
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a2_r16(c, 0); ST_a2_r16(c, 0) = x87_prec(c, (d + s)); }  // 000B2924 fadd [0x0083EB2C]
    }
    { uint32_t ea = (uint32_t)(0x83F278u); double s = (double)kernel::G<float>(ea); double d = ST_a2_r16(c, 0); ST_a2_r16(c, 0) = x87_prec(c, (d + s)); }  // 000B292A fadd [0x0083F278]
    { double v = ST_a2_r16(c, 0); x87_push(c, v); }  // 000B2930 fld st0
    { double s = ST_a2_r16(c, 0); double d = ST_a2_r16(c, 1); ST_a2_r16(c, 1) = x87_prec(c, (d * s)); x87_pop(c); }  // 000B2932 fmulp st1, st0
    x87_push(c, double(F(c.esp + 0x20u)));  // 000B2934 fld [esp+0x20]
    da = ST_a2_r16(c, 0); db = ST_a2_r16(c, 1); x87_pop(c);  // 000B2938 fcomip st0, st1
    { ST_a2_r16(c, 0) = ST_a2_r16(c, 0); x87_pop(c); }  // 000B293A fstp st0
    if (da > db) goto loc_000B2834;  // 000B293C jnbe 0x000B2834
    x87_push(c, double(F(c.esp + 0x20u)));  // 000B2942 fld [esp+0x20]
    { ST_a2_r16(c, 0) = x87_prec(c, std::sqrt(ST_a2_r16(c, 0))); }  // 000B2946 fsqrt
    FstpF_a2_r16(c, c.esp + 0x18u);  // 000B2948 fstp [esp+0x18]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000B294C movss xmm0, dword ptr [esp+0x18]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000B2952 shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[0];  // 000B2956 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000B2959 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B295D movaps xmm0, [esi]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }  // 000B2960 divps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B2963 movaps xmm1, [esp+0x60]
    { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B2968 movaps [esi], xmm0
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B296B movaps xmm0, [esi]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000B296E mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000B2971 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 000B2974 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000B2977 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000B297B shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000B297F addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000B2983 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B2987 movaps [esp+0x80], xmm0
    LoadSS(c, 0, R32(c.esp + 0x80u));  // 000B298F movss xmm0, dword ptr [esp+0x80]
    if (c.xmm[0].f[0] > F(0x7CCE14u)) goto loc_000B2A04;  // 000B299F jnbe 0x000B2A04
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 000B29A1 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[1] = c.xmm[0];  // 000B29A7 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EB88u);  // 000B29AA subss xmm1, [0x0083EB88]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_000B2A04;  // 000B29B5 jnbe 0x000B2A04
    c.eax = c.esi;  // 000B29B7 mov eax, esi
    c.ecx = R32(c.eax);  // 000B29B9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000B29BB mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 000B29BE mov [esp+0x60], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B29C2 mov ecx, [eax+0x08]
    W32(c.esp + 0x64u, c.edx);  // 000B29C5 mov [esp+0x64], edx
    c.edx = R32(c.eax + 0xCu);  // 000B29C9 mov edx, [eax+0x0C]
    c.eax = R32(c.esp + 0x3Cu);  // 000B29CC mov eax, [esp+0x3C]
    W32(c.esp + 0x68u, c.ecx);  // 000B29D0 mov [esp+0x68], ecx
    c.ecx = R32(c.eax);  // 000B29D4 mov ecx, [eax]
    W32(c.esp + 0x6Cu, c.edx);  // 000B29D6 mov [esp+0x6C], edx
    c.edx = R32(c.eax + 0x4u);  // 000B29DA mov edx, [eax+0x04]
    W32(c.esp + 0xD0u, c.ecx);  // 000B29DD mov [esp+0xD0], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000B29E4 mov ecx, [eax+0x08]
    W32(c.esp + 0xD4u, c.edx);  // 000B29E7 mov [esp+0xD4], edx
    c.edx = R32(c.eax + 0xCu);  // 000B29EE mov edx, [eax+0x0C]
    W32(c.esp + 0xD8u, c.ecx);  // 000B29F1 mov [esp+0xD8], ecx
    W32(c.esp + 0xDCu, c.edx);  // 000B29F8 mov [esp+0xDC], edx
    goto loc_000B2860;  // 000B29FF jmp 0x000B2860
loc_000B2A04:
    LoadSS(c, 0, R32(0x7CCE08u));  // 000B2A04 movss xmm0, dword ptr [0x007CCE08]
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000B2A0C movaps xmm1, [esi]
    c.eax = R32(c.esp + 0x3Cu);  // 000B2A0F mov eax, [esp+0x3C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000B2A13 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000B2A17 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B2A1A movaps xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000B2A1D subps xmm0, [esp+0x40]
    c.ecx = c.edi;  // 000B2A22 mov ecx, edi
    c.edx = R32(c.ecx);  // 000B2A24 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 000B2A26 mov eax, [ecx+0x04]
    W32(c.esp + 0x20u, c.edx);  // 000B2A29 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B2A2D mov edx, [ecx+0x08]
    W32(c.esp + 0x24u, c.eax);  // 000B2A30 mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0xCu);  // 000B2A34 mov eax, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.eax);  // 000B2A37 mov [esp+0x2C], eax
    c.eax = c.edi + 0x10u;  // 000B2A3B lea eax, [edi+0x10]
    W32(c.esp + 0x28u, c.edx);  // 000B2A3E mov [esp+0x28], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000B2A42 movaps xmm2, [esp+0x20]
    c.ecx = c.eax;  // 000B2A47 mov ecx, eax
    c.edx = R32(c.ecx);  // 000B2A49 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 000B2A4B mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000B2A4F mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000B2A52 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000B2A56 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000B2A59 mov ecx, [ecx+0x0C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000B2A5C subps xmm0, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 000B2A5F addps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.edi); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000B2A62 movups [edi], xmm2
    c.edi = Pop(c);  // 000B2A65 pop edi
    W32(c.esp + 0x24u, c.edx);  // 000B2A66 mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.ecx);  // 000B2A6A mov [esp+0x28], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000B2A6E movaps xmm0, [esp+0x1C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000B2A73 addps xmm0, xmm1
    c.esi = Pop(c);  // 000B2A76 pop esi
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000B2A77 movups [eax], xmm0
    SetLow8(c.eax, 0x1u);  // 000B2A7A mov al, 0x01
    c.ebx = Pop(c);  // 000B2A7C pop ebx
    c.esp = c.ebp;  // 000B2A7D mov esp, ebp
    c.ebp = Pop(c);  // 000B2A7F pop ebp
    return Ret(c);  // 000B2A80 ret
}

// PhysWorld_Substep (000BE390): (dt, keep), this in ecx (the world): the step's begin and end hooks ([0x90a888],
// [0x90a88c]) called round each stage; the world marked busy (+0 bit 0) while each body (+0x1ec, count +0x1f8) and each
// joint (+0x1d8, count +0x1e4) is integrated (0xbc170, 0xc17a0) and the world's callback (+0xc) runs; the islands
// built (0xbd380) and each solved (0xc2220) with the iteration count the largest of theirs (each island's own: its
// stiffest body's +0x13c * dt / +0x140, at least 1, one more when rounding left it over) added to +8; each joint's
// 64-byte state copied back from its saved copy (+0x1b0 when keep, else +0x40); the contact buffers (+0x30, +0x34)
// swapped, the pair tree (+0x1b0) emptied, and each contact (+0x200, count +0x20c) whose pair is gone removed
// (0xb5c00), the others' pair slots swapped and re-added to the pair tree (0xb60b0) (ret 8)
void PhysWorld_Substep(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000BE390 movss xmm0, dword ptr [esp+0x04]
    c.esp = c.esp - 0x8u;  // 000BE396 sub esp, 0x08
    Push(c, c.ebx);  // 000BE399 push ebx
    Push(c, c.ebp);  // 000BE39A push ebp
    c.ebp = c.ecx;  // 000BE39B mov ebp, ecx
    W32(c.ebp + 0x4u, c.xmm[0].u[0]);  // 000BE39D movss [ebp+0x04], xmm0
    c.eax = R32(0x90A888u);  // 000BE3A2 mov eax, [0x0090A888]
    c.ebx = 0u;  // 000BE3A7 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 000BE3AB push esi
    Push(c, c.edi);  // 000BE3AC push edi
    if (ua != ub) {  // 000BE3AD jz 0x000BE3B5
        Push(c, c.ebx);  // 000BE3AF push ebx
        CallAt(c, c.eax, 0x000BE3B2);  // 000BE3B0 call eax
        c.esp = c.esp + 0x4u;  // 000BE3B2 add esp, 0x04
    }
    c.ecx = R32(c.ebp);  // 000BE3B5 mov ecx, [ebp]
    c.esi = R32(c.ebp + 0x1ECu);  // 000BE3B8 mov esi, [ebp+0x1EC]
    c.ecx = c.ecx | 0x1u;  // 000BE3BE or ecx, 0x01
    W32(c.ebp, c.ecx);  // 000BE3C1 mov [ebp], ecx
    c.eax = R32(c.ebp + 0x1F8u);  // 000BE3C4 mov eax, [ebp+0x1F8]
    c.ecx = c.esi;  // 000BE3CA mov ecx, esi
    c.edi = c.ecx + c.eax * 4;  // 000BE3CC lea edi, [ecx+eax*4]
    if (c.edi == c.esi) goto loc_000BE3F7;  // 000BE3D1 jz 0x000BE3F7
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 000BE3D3 movss xmm0, dword ptr [esp+0x1C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000BE3D9 movss [esp+0x10], xmm0
loc_000BE3E0:
    c.eax = R32(c.esi);  // 000BE3E0 mov eax, [esi]
    c.edx = c.esp + 0x10u;  // 000BE3E2 lea edx, [esp+0x10]
    Push(c, c.edx);  // 000BE3E6 push edx
    Push(c, c.eax);  // 000BE3E7 push eax
    CallAt(c, 0x000BC170, 0x000BE3ED);  // 000BE3E8 call 0x000BC170
    c.esi = c.esi + 0x4u;  // 000BE3ED add esi, 0x04
    c.esp = c.esp + 0x8u;  // 000BE3F0 add esp, 0x08
    if (c.esi != c.edi) goto loc_000BE3E0;  // 000BE3F5 jnz 0x000BE3E0
loc_000BE3F7:
    c.esi = R32(c.ebp + 0x1D8u);  // 000BE3F7 mov esi, [ebp+0x1D8]
    c.ecx = R32(c.ebp + 0x1E4u);  // 000BE3FD mov ecx, [ebp+0x1E4]
    c.edx = c.esi;  // 000BE403 mov edx, esi
    c.edi = c.edx + c.ecx * 4;  // 000BE405 lea edi, [edx+ecx*4]
    if (c.edi == c.esi) goto loc_000BE42F;  // 000BE40A jz 0x000BE42F
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 000BE40C movss xmm0, dword ptr [esp+0x1C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000BE412 movss [esp+0x10], xmm0
loc_000BE418:
    c.ecx = R32(c.esi);  // 000BE418 mov ecx, [esi]
    c.eax = c.esp + 0x10u;  // 000BE41A lea eax, [esp+0x10]
    Push(c, c.eax);  // 000BE41E push eax
    Push(c, c.ecx);  // 000BE41F push ecx
    CallAt(c, 0x000C17A0, 0x000BE425);  // 000BE420 call 0x000C17A0
    c.esi = c.esi + 0x4u;  // 000BE425 add esi, 0x04
    c.esp = c.esp + 0x8u;  // 000BE428 add esp, 0x08
    if (c.esi != c.edi) goto loc_000BE418;  // 000BE42D jnz 0x000BE418
loc_000BE42F:
    c.eax = R32(c.ebp + 0xCu);  // 000BE42F mov eax, [ebp+0x0C]
    if (c.eax != c.ebx) {  // 000BE434 jz 0x000BE438
        CallAt(c, c.eax, 0x000BE438);  // 000BE436 call eax
    }
    W32(c.ebp, R32(c.ebp) & 0xFFFFFFFEu);  // 000BE438 and dword ptr [ebp], 0xFFFFFFFE
    c.eax = R32(0x90A88Cu);  // 000BE43C mov eax, [0x0090A88C]
    if (c.eax != c.ebx) {  // 000BE443 jz 0x000BE44B
        Push(c, c.ebx);  // 000BE445 push ebx
        CallAt(c, c.eax, 0x000BE448);  // 000BE446 call eax
        c.esp = c.esp + 0x4u;  // 000BE448 add esp, 0x04
    }
    c.eax = R32(0x90A888u);  // 000BE44B mov eax, [0x0090A888]
    if (c.eax != c.ebx) {  // 000BE452 jz 0x000BE45B
        Push(c, 0x1u);  // 000BE454 push 0x01
        CallAt(c, c.eax, 0x000BE458);  // 000BE456 call eax
        c.esp = c.esp + 0x4u;  // 000BE458 add esp, 0x04
    }
    c.edx = c.esp + 0x10u;  // 000BE45B lea edx, [esp+0x10]
    Push(c, c.edx);  // 000BE45F push edx
    c.ecx = c.ebp;  // 000BE460 mov ecx, ebp
    CallAt(c, 0x000BD380, 0x000BE467);  // 000BE462 call 0x000BD380
    c.eax = R32(0x90A88Cu);  // 000BE467 mov eax, [0x0090A88C]
    if (c.eax != c.ebx) {  // 000BE46E jz 0x000BE477
        Push(c, 0x1u);  // 000BE470 push 0x01
        CallAt(c, c.eax, 0x000BE474);  // 000BE472 call eax
        c.esp = c.esp + 0x4u;  // 000BE474 add esp, 0x04
    }
    c.esi = R32(c.esp + 0x10u);  // 000BE477 mov esi, [esp+0x10]
    c.edi = 0u;  // 000BE47B xor edi, edi
    ua = c.esi; ub = c.ebx;
    W8(0x9098CCu, uint8_t(0x1u));  // 000BE47F mov byte ptr [0x009098CC], 0x01
    c.eax = c.esi;  // 000BE486 mov eax, esi
    if (ua == ub) goto loc_000BE4EA;  // 000BE488 jz 0x000BE4EA
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 000BE48A movss xmm2, dword ptr [esp+0x1C]
loc_000BE490:
    c.ecx = R32(c.eax + 0x20u);  // 000BE490 mov ecx, [eax+0x20]
    LoadSS(c, 0, R32(c.ecx + 0x13Cu));  // 000BE493 movss xmm0, dword ptr [ecx+0x13C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 000BE49B mulss xmm0, xmm2
    W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 000BE49F movss [eax+0x34], xmm0
    LoadSS(c, 1, R32(c.ecx + 0x140u));  // 000BE4A4 movss xmm1, dword ptr [ecx+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000BE4AC divss xmm0, xmm1
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 000BE4B0 cvttss2si ecx, xmm0
    ua = c.ecx; ub = c.ebx;
    W32(c.eax + 0x30u, c.ecx);  // 000BE4B6 mov [eax+0x30], ecx
    if (ua == ub) {  // 000BE4B9 jnz 0x000BE4C2
        W32(c.eax + 0x30u, 0x1u);  // 000BE4BB mov dword ptr [eax+0x30], 0x01
    }
    c.ecx = R32(c.eax + 0x30u);  // 000BE4C2 mov ecx, [eax+0x30]
    LoadSS(c, 3, R32(c.eax + 0x34u));  // 000BE4C5 movss xmm3, dword ptr [eax+0x34]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 000BE4CA cvtsi2ss xmm0, ecx
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[0].f[0];  // 000BE4CE divss xmm3, xmm0
    if (c.xmm[3].f[0] > c.xmm[1].f[0]) {  // 000BE4D5 jbe 0x000BE4DB
        c.ecx = c.ecx + 1u;  // 000BE4D7 inc ecx
        W32(c.eax + 0x30u, c.ecx);  // 000BE4D8 mov [eax+0x30], ecx
    }
    c.ecx = R32(c.eax + 0x30u);  // 000BE4DB mov ecx, [eax+0x30]
    c.eax = R32(c.eax + 0x38u);  // 000BE4DE mov eax, [eax+0x38]
    if (int32_t(c.edi) <= int32_t(c.ecx)) c.edi = c.ecx;  // 000BE4E1 cmp edi, ecx / 000BE4E3 cmovle edi, ecx
    if (c.eax != c.ebx) goto loc_000BE490;  // 000BE4E8 jnz 0x000BE490
loc_000BE4EA:
    c.edi = c.edi + R32(c.ebp + 0x8u);  // 000BE4EA add edi, [ebp+0x08]
    if (c.esi == c.ebx) goto loc_000BE505;  // 000BE4EF jz 0x000BE505
loc_000BE4F1:
    c.eax = R32(c.ebp + 0x8u);  // 000BE4F1 mov eax, [ebp+0x08]
    Push(c, c.edi);  // 000BE4F4 push edi
    Push(c, c.eax);  // 000BE4F5 push eax
    Push(c, c.esi);  // 000BE4F6 push esi
    c.ecx = c.ebp;  // 000BE4F7 mov ecx, ebp
    CallAt(c, 0x000C2220, 0x000BE4FE);  // 000BE4F9 call 0x000C2220
    c.esi = R32(c.esi + 0x38u);  // 000BE4FE mov esi, [esi+0x38]
    if (c.esi != c.ebx) goto loc_000BE4F1;  // 000BE503 jnz 0x000BE4F1
loc_000BE505:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x20u)));  // 000BE505 mov al, byte ptr [esp+0x20]
    W32(c.ebp + 0x8u, c.edi);  // 000BE509 mov [ebp+0x08], edi
    W8(0x9098CCu, uint8_t(0x0u));  // 000BE50C mov byte ptr [0x009098CC], 0x00
    c.edx = R32(c.ebp + 0x1D8u);  // 000BE513 mov edx, [ebp+0x1D8]
    c.ecx = R32(c.ebp + 0x1E4u);  // 000BE519 mov ecx, [ebp+0x1E4]
    ua = (c.eax & 0xFF);
    c.eax = R32(c.ebp + 0x1D8u);  // 000BE521 mov eax, [ebp+0x1D8]
    c.edx = c.edx + c.ecx * 4;  // 000BE527 lea edx, [edx+ecx*4]
    if (ua == 0) goto loc_000BE548;  // 000BE52A jz 0x000BE548
    if (c.edx == c.eax) goto loc_000BE563;  // 000BE52E jz 0x000BE563
loc_000BE530:
    c.edi = R32(c.eax);  // 000BE530 mov edi, [eax]
    c.esi = R32(c.edi + 0x1B0u);  // 000BE532 mov esi, [edi+0x1B0]
    c.eax = c.eax + 0x4u;  // 000BE538 add eax, 0x04
    ua = c.eax; ub = c.edx;
    c.ecx = 0x10u;  // 000BE53D mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 000BE542 rep movsd
    if (ua != ub) goto loc_000BE530;  // 000BE544 jnz 0x000BE530
    goto loc_000BE563;  // 000BE546 jmp 0x000BE563
loc_000BE548:
    if (c.edx == c.eax) goto loc_000BE563;  // 000BE54A jz 0x000BE563
    c.esp = c.esp;  // 000BE54C lea esp, [esp]
loc_000BE550:
    c.edi = R32(c.eax);  // 000BE550 mov edi, [eax]
    c.eax = c.eax + 0x4u;  // 000BE552 add eax, 0x04
    ua = c.eax; ub = c.edx;
    c.esi = c.edi + 0x40u;  // 000BE557 lea esi, [edi+0x40]
    c.ecx = 0x10u;  // 000BE55A mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 000BE55F rep movsd
    if (ua != ub) goto loc_000BE550;  // 000BE561 jnz 0x000BE550
loc_000BE563:
    c.eax = R32(0x90A888u);  // 000BE563 mov eax, [0x0090A888]
    if (c.eax != c.ebx) {  // 000BE56A jz 0x000BE573
        Push(c, 0x1u);  // 000BE56C push 0x01
        CallAt(c, c.eax, 0x000BE570);  // 000BE56E call eax
        c.esp = c.esp + 0x4u;  // 000BE570 add esp, 0x04
    }
    c.eax = R32(c.ebp + 0x30u);  // 000BE573 mov eax, [ebp+0x30]
    c.ecx = R32(c.ebp + 0x34u);  // 000BE576 mov ecx, [ebp+0x34]
    W32(c.ebp + 0x30u, c.ecx);  // 000BE579 mov [ebp+0x30], ecx
    W32(c.ebp + 0x34u, c.eax);  // 000BE57C mov [ebp+0x34], eax
    W32(c.eax + 0x8u, c.ebx);  // 000BE57F mov [eax+0x08], ebx
    c.edi = c.ebp + 0x1B0u;  // 000BE582 lea edi, [ebp+0x1B0]
    W32(c.edi + 0xCu, c.ebx);  // 000BE588 mov [edi+0x0C], ebx
    W32(c.edi + 0x8u, c.ebx);  // 000BE58B mov [edi+0x08], ebx
    c.eax = R32(c.ebp + 0x20Cu);  // 000BE58E mov eax, [ebp+0x20C]
    c.ecx = 0u;  // 000BE594 xor ecx, ecx
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_000BE61B;  // 000BE598 jle 0x000BE61B
    c.edi = c.edi;  // 000BE59E mov edi, edi
loc_000BE5A0:
    c.edx = R32(c.ebp + 0x200u);  // 000BE5A0 mov edx, [ebp+0x200]
    c.esi = R32(c.edx + c.ebx * 4);  // 000BE5A6 mov esi, [edx+ebx*4]
    c.eax = R32(c.esi + 0x28u);  // 000BE5A9 mov eax, [esi+0x28]
    if (R32(c.eax + 0x8u) == c.ecx) {  // 000BE5AF jnz 0x000BE5C2
        W32(c.esi + 0x2Cu, c.ecx);  // 000BE5B1 mov [esi+0x2C], ecx
        Push(c, c.esi);  // 000BE5B4 push esi
        c.ecx = c.ebp + 0x1FCu;  // 000BE5B5 lea ecx, [ebp+0x1FC]
        CallAt(c, 0x000B5C00, 0x000BE5C0);  // 000BE5BB call 0x000B5C00
        goto loc_000BE60F;  // 000BE5C0 jmp 0x000BE60F
    }
    c.eax = R32(c.esi + 0x24u);  // 000BE5C2 mov eax, [esi+0x24]
    c.edx = R32(c.esi + 0x28u);  // 000BE5C5 mov edx, [esi+0x28]
    W32(c.esi + 0x28u, c.eax);  // 000BE5C8 mov [esi+0x28], eax
    W32(c.esi + 0x24u, c.edx);  // 000BE5CB mov [esi+0x24], edx
    W32(c.eax, c.ecx);  // 000BE5CE mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 000BE5D0 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 000BE5D3 mov [eax+0x08], ecx
    c.eax = R32(c.esi + 0x4u);  // 000BE5D6 mov eax, [esi+0x04]
    c.ecx = R32(c.esi);  // 000BE5D9 mov ecx, [esi]
    c.ebx = c.ebx + 1u;  // 000BE5DB inc ebx
    if (c.ecx < c.eax) {  // 000BE5DE jnb 0x000BE5EA
        W32(c.esp + 0x10u, c.ecx);  // 000BE5E0 mov [esp+0x10], ecx
        W32(c.esp + 0x14u, c.eax);  // 000BE5E4 mov [esp+0x14], eax
        goto loc_000BE5F2;  // 000BE5E8 jmp 0x000BE5F2
    }
    W32(c.esp + 0x10u, c.eax);  // 000BE5EA mov [esp+0x10], eax
    W32(c.esp + 0x14u, c.ecx);  // 000BE5EE mov [esp+0x14], ecx
loc_000BE5F2:
    c.ecx = c.edi + 0xCu;  // 000BE5F2 lea ecx, [edi+0x0C]
    c.eax = c.esp + 0x10u;  // 000BE5F5 lea eax, [esp+0x10]
    Push(c, c.ecx);  // 000BE5F9 push ecx
    c.ecx = c.edi;  // 000BE5FA mov ecx, edi
    W32(c.edi + 0x10u, c.eax);  // 000BE5FC mov [edi+0x10], eax
    CallAt(c, 0x000B60B0, 0x000BE604);  // 000BE5FF call 0x000B60B0
    c.eax = R32(c.edi + 0x14u);  // 000BE604 mov eax, [edi+0x14]
    c.eax = c.eax + 0x14u;  // 000BE607 add eax, 0x14
    W32(c.eax, c.esi);  // 000BE60A mov [eax], esi
    W32(c.esi + 0x2Cu, c.eax);  // 000BE60C mov [esi+0x2C], eax
loc_000BE60F:
    c.eax = R32(c.ebp + 0x20Cu);  // 000BE60F mov eax, [ebp+0x20C]
    c.ecx = 0u;  // 000BE615 xor ecx, ecx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_000BE5A0;  // 000BE619 jl 0x000BE5A0
loc_000BE61B:
    c.eax = R32(0x90A88Cu);  // 000BE61B mov eax, [0x0090A88C]
    ua = c.eax; ub = c.ecx;
    c.edi = Pop(c);  // 000BE622 pop edi
    c.esi = Pop(c);  // 000BE623 pop esi
    c.ebp = Pop(c);  // 000BE624 pop ebp
    c.ebx = Pop(c);  // 000BE625 pop ebx
    if (ua != ub) {  // 000BE626 jz 0x000BE62F
        Push(c, 0x1u);  // 000BE628 push 0x01
        CallAt(c, c.eax, 0x000BE62C);  // 000BE62A call eax
        c.esp = c.esp + 0x4u;  // 000BE62C add esp, 0x04
    }
    c.esp = c.esp + 0x8u;  // 000BE62F add esp, 0x08
    return Ret(c, 0x8);  // 000BE632 ret 0x08
}


// PhysRagdoll_InitLaunch (000B3010): this in ecx: the launch state cleared: the flags at +0x470 and +0x478, the floats +0x474 and +0x484 zero, +0x480 the default ([0x83eb9c])
void PhysRagdoll_InitLaunch(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 000B3010 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB9Cu));  // 000B3013 movss xmm1, dword ptr [0x0083EB9C]
    SetLow8(c.eax, 0u);  // 000B301B xor al, al
    W8(c.ecx + 0x470u, uint8_t((c.eax & 0xFF)));  // 000B301D mov byte ptr [ecx+0x470], al
    W8(c.ecx + 0x478u, uint8_t((c.eax & 0xFF)));  // 000B3023 mov byte ptr [ecx+0x478], al
    W32(c.ecx + 0x474u, c.xmm[0].u[0]);  // 000B3029 movss [ecx+0x474], xmm0
    W32(c.ecx + 0x480u, c.xmm[1].u[0]);  // 000B3031 movss [ecx+0x480], xmm1
    W32(c.ecx + 0x484u, c.xmm[0].u[0]);  // 000B3039 movss [ecx+0x484], xmm0
    return Ret(c);  // 000B3041 ret
}

// PhysRagdoll_FindBodyIndex (000B30E0): (body), this in ecx: the index of body in the ragdoll's bodies (+0x28, count +0x2c), or -1 (ret 4)
void PhysRagdoll_FindBodyIndex(X86Context& c) {
    c.edx = R32(c.ecx + 0x2Cu);  // 000B30E0 mov edx, [ecx+0x2C]
    Push(c, c.esi);  // 000B30E3 push esi
    c.eax = 0u;  // 000B30E4 xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_000B30FD;  // 000B30E8 jle 0x000B30FD
    c.ecx = R32(c.ecx + 0x28u);  // 000B30EA mov ecx, [ecx+0x28]
    c.esi = R32(c.esp + 0x8u);  // 000B30ED mov esi, [esp+0x08]
loc_000B30F1:
    if (c.esi == R32(c.ecx)) goto loc_000B3100;  // 000B30F3 jz 0x000B3100
    c.eax = c.eax + 1u;  // 000B30F5 inc eax
    c.ecx = c.ecx + 0x4u;  // 000B30F6 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_000B30F1;  // 000B30FB jl 0x000B30F1
loc_000B30FD:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000B30FD or eax, 0xFFFFFFFF
loc_000B3100:
    c.esi = Pop(c);  // 000B3100 pop esi
    return Ret(c, 0x4);  // 000B3101 ret 0x04
}

// PhysRagdoll_LinkBodies (000B3170): (from, to), this in ecx: a D0 constraint made (PhysWorld_AllocConstraintD0 0xb4b90) between body from (the world's static body when -1, 0xb4030) and body to, kept at +0x88[to] and returned (ret 8)
void PhysRagdoll_LinkBodies(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 000B3170 mov eax, [esp+0x04]
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.ebx);  // 000B3177 push ebx
    Push(c, c.esi);  // 000B3178 push esi
    Push(c, c.edi);  // 000B3179 push edi
    c.ebx = c.ecx;  // 000B317A mov ebx, ecx
    if (ua == ub) {  // 000B317C jnz 0x000B3185
        CallAt(c, 0x000B4030, 0x000B3183);  // 000B317E call 0x000B4030
        goto loc_000B318B;  // 000B3183 jmp 0x000B318B
    }
    c.ecx = R32(c.ebx + 0x28u);  // 000B3185 mov ecx, [ebx+0x28]
    c.eax = R32(c.ecx + c.eax * 4);  // 000B3188 mov eax, [ecx+eax*4]
loc_000B318B:
    c.esi = R32(c.esp + 0x14u);  // 000B318B mov esi, [esp+0x14]
    c.edx = R32(c.ebx + 0x28u);  // 000B318F mov edx, [ebx+0x28]
    c.edi = R32(c.ebx + 0x88u);  // 000B3192 mov edi, [ebx+0x88]
    c.esi = c.esi << 2u;  // 000B3198 shl esi, 0x02
    c.ecx = R32(c.edx + c.esi * 1);  // 000B319B mov ecx, [edx+esi*1]
    Push(c, c.ecx);  // 000B319E push ecx
    Push(c, c.eax);  // 000B319F push eax
    c.edi = c.edi + c.esi;  // 000B31A0 add edi, esi
    CallAt(c, 0x000B4B90, 0x000B31A7);  // 000B31A2 call 0x000B4B90
    c.esp = c.esp + 0x8u;  // 000B31A7 add esp, 0x08
    W32(c.edi, c.eax);  // 000B31AA mov [edi], eax
    c.edx = R32(c.ebx + 0x88u);  // 000B31AC mov edx, [ebx+0x88]
    c.eax = R32(c.esi + c.edx * 1);  // 000B31B2 mov eax, [esi+edx*1]
    c.edi = Pop(c);  // 000B31B5 pop edi
    c.esi = Pop(c);  // 000B31B6 pop esi
    c.ebx = Pop(c);  // 000B31B7 pop ebx
    return Ret(c, 0x8);  // 000B31B8 ret 0x08
}

// PhysRagdoll_GetBodyField134 (000B32C0): (i), this in ecx: body i's float +0x134 on the x87 stack (ret 4)
void PhysRagdoll_GetBodyField134(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 000B32C0 mov eax, [ecx+0x28]
    c.ecx = R32(c.esp + 0x4u);  // 000B32C3 mov ecx, [esp+0x04]
    c.edx = R32(c.eax + c.ecx * 4);  // 000B32C7 mov edx, [eax+ecx*4]
    x87_push(c, double(F(c.edx + 0x134u)));  // 000B32CA fld [edx+0x134]
    return Ret(c, 0x4);  // 000B32D0 ret 0x04
}

// PhysRagdoll_SetBodyField134 (000B32E0): (i, value), this in ecx: body i's float +0x134 set (ret 8)
void PhysRagdoll_SetBodyField134(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 000B32E0 mov eax, [ecx+0x28]
    c.ecx = R32(c.esp + 0x4u);  // 000B32E3 mov ecx, [esp+0x04]
    c.edx = R32(c.eax + c.ecx * 4);  // 000B32E7 mov edx, [eax+ecx*4]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 000B32EA movss xmm0, dword ptr [esp+0x08]
    W32(c.edx + 0x134u, c.xmm[0].u[0]);  // 000B32F0 movss [edx+0x134], xmm0
    return Ret(c, 0x8);  // 000B32F8 ret 0x08
}

// PhysRagdoll_FindAttachedByOwner (000B3460): (owner), this in ecx: the attached object (+0x410, count +0x464) whose +0x44 is owner, or 0 (ret 4)
void PhysRagdoll_FindAttachedByOwner(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ecx + 0x464u);  // 000B3460 mov eax, [ecx+0x464]
    c.edx = c.ecx + 0x410u;  // 000B3466 lea edx, [ecx+0x410]
    c.ecx = c.ecx + c.eax * 4 + 0x410u;  // 000B346C lea ecx, [ecx+eax*4+0x410]
    ua = c.ecx; ub = c.edx;
    Push(c, c.esi);  // 000B3475 push esi
    if (ua == ub) goto loc_000B348E;  // 000B3476 jz 0x000B348E
    c.esi = R32(c.esp + 0x8u);  // 000B3478 mov esi, [esp+0x08]
    c.esp = c.esp;  // 000B347C lea esp, [esp]
loc_000B3480:
    c.eax = R32(c.edx);  // 000B3480 mov eax, [edx]
    if (R32(c.eax + 0x44u) == c.esi) goto loc_000B3490;  // 000B3485 jz 0x000B3490
    c.edx = c.edx + 0x4u;  // 000B3487 add edx, 0x04
    if (c.ecx != c.edx) goto loc_000B3480;  // 000B348C jnz 0x000B3480
loc_000B348E:
    c.eax = 0u;  // 000B348E xor eax, eax
loc_000B3490:
    c.esi = Pop(c);  // 000B3490 pop esi
    return Ret(c, 0x4);  // 000B3491 ret 0x04
}

// PhysRagdoll_SetBodiesFlag1 (000B3D00): this in ecx: bit 0 of +0x144 set on every body (+0x28, count +0x2c) there is
void PhysRagdoll_SetBodiesFlag1(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 000B3D00 mov eax, [ecx+0x28]
    c.ecx = R32(c.ecx + 0x2Cu);  // 000B3D03 mov ecx, [ecx+0x2C]
    c.edx = c.eax + c.ecx * 4;  // 000B3D06 lea edx, [eax+ecx*4]
    if (c.edx == c.eax) goto loc_000B3D24;  // 000B3D0B jz 0x000B3D24
    c.ecx = c.ecx;  // 000B3D0D lea ecx, [ecx]
loc_000B3D10:
    c.ecx = R32(c.eax);  // 000B3D10 mov ecx, [eax]
    if (c.ecx != 0) {  // 000B3D14 jz 0x000B3D1D
        W32(c.ecx + 0x144u, R32(c.ecx + 0x144u) | 0x1u);  // 000B3D16 or dword ptr [ecx+0x144], 0x01
    }
    c.eax = c.eax + 0x4u;  // 000B3D1D add eax, 0x04
    if (c.eax != c.edx) goto loc_000B3D10;  // 000B3D22 jnz 0x000B3D10
loc_000B3D24:
    return Ret(c);  // 000B3D24 ret
}

// PhysRagdoll_ClearBodiesFlag1 (000B3D30): this in ecx: bit 0 of +0x144 cleared on every body there is
void PhysRagdoll_ClearBodiesFlag1(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 000B3D30 mov eax, [ecx+0x28]
    c.ecx = R32(c.ecx + 0x2Cu);  // 000B3D33 mov ecx, [ecx+0x2C]
    c.edx = c.eax + c.ecx * 4;  // 000B3D36 lea edx, [eax+ecx*4]
    if (c.edx == c.eax) goto loc_000B3D54;  // 000B3D3B jz 0x000B3D54
    c.ecx = c.ecx;  // 000B3D3D lea ecx, [ecx]
loc_000B3D40:
    c.ecx = R32(c.eax);  // 000B3D40 mov ecx, [eax]
    if (c.ecx != 0) {  // 000B3D44 jz 0x000B3D4D
        W32(c.ecx + 0x144u, R32(c.ecx + 0x144u) & 0xFFFFFFFEu);  // 000B3D46 and dword ptr [ecx+0x144], 0xFFFFFFFE
    }
    c.eax = c.eax + 0x4u;  // 000B3D4D add eax, 0x04
    if (c.eax != c.edx) goto loc_000B3D40;  // 000B3D52 jnz 0x000B3D40
loc_000B3D54:
    return Ret(c);  // 000B3D54 ret
}

// PhysRagdoll_SetBodiesField13C (000B3D60): (value), this in ecx: the float +0x13c of every body there is set (ret 4)
void PhysRagdoll_SetBodiesField13C(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 000B3D60 mov eax, [ecx+0x28]
    c.ecx = R32(c.ecx + 0x2Cu);  // 000B3D63 mov ecx, [ecx+0x2C]
    c.edx = c.eax + c.ecx * 4;  // 000B3D66 lea edx, [eax+ecx*4]
    if (c.edx == c.eax) goto loc_000B3D88;  // 000B3D6B jz 0x000B3D88
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000B3D6D movss xmm0, dword ptr [esp+0x04]
loc_000B3D73:
    c.ecx = R32(c.eax);  // 000B3D73 mov ecx, [eax]
    if (c.ecx != 0) {  // 000B3D77 jz 0x000B3D81
        W32(c.ecx + 0x13Cu, c.xmm[0].u[0]);  // 000B3D79 movss [ecx+0x13C], xmm0
    }
    c.eax = c.eax + 0x4u;  // 000B3D81 add eax, 0x04
    if (c.eax != c.edx) goto loc_000B3D73;  // 000B3D86 jnz 0x000B3D73
loc_000B3D88:
    return Ret(c, 0x4);  // 000B3D88 ret 0x04
}

// PhysRagdoll_SetBodiesField140 (000B3D90): (value), this in ecx: the float +0x140 of every body there is set (ret 4)
void PhysRagdoll_SetBodiesField140(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 000B3D90 mov eax, [ecx+0x28]
    c.ecx = R32(c.ecx + 0x2Cu);  // 000B3D93 mov ecx, [ecx+0x2C]
    c.edx = c.eax + c.ecx * 4;  // 000B3D96 lea edx, [eax+ecx*4]
    if (c.edx == c.eax) goto loc_000B3DB8;  // 000B3D9B jz 0x000B3DB8
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000B3D9D movss xmm0, dword ptr [esp+0x04]
loc_000B3DA3:
    c.ecx = R32(c.eax);  // 000B3DA3 mov ecx, [eax]
    if (c.ecx != 0) {  // 000B3DA7 jz 0x000B3DB1
        W32(c.ecx + 0x140u, c.xmm[0].u[0]);  // 000B3DA9 movss [ecx+0x140], xmm0
    }
    c.eax = c.eax + 0x4u;  // 000B3DB1 add eax, 0x04
    if (c.eax != c.edx) goto loc_000B3DA3;  // 000B3DB6 jnz 0x000B3DA3
loc_000B3DB8:
    return Ret(c, 0x4);  // 000B3DB8 ret 0x04
}

// CM_World_SetFloat10 (000B4040): (value): the physics world's ([0x90a87c]) float +0x10 set
void CM_World_SetFloat10(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4040 mov eax, [0x0090A87C]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000B4045 movss xmm0, dword ptr [esp+0x04]
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 000B404B movss [eax+0x10], xmm0
    return Ret(c);  // 000B4050 ret
}

// CM_World_GetFloat10 (000B4060): the physics world's float +0x10 on the x87 stack
void CM_World_GetFloat10(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4060 mov eax, [0x0090A87C]
    x87_push(c, double(F(c.eax + 0x10u)));  // 000B4065 fld [eax+0x10]
    return Ret(c);  // 000B4068 ret
}

// CM_GetTraceStart (000B40A0): (&a, &b, &c): the trace settings' +0x14, +0x18 and +0x1c read out (the words CM_SetTraceStart keeps)
void CM_GetTraceStart(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B40A0 mov eax, [0x0090A87C]
    c.ecx = R32(c.eax + 0x14u);  // 000B40A5 mov ecx, [eax+0x14]
    c.edx = R32(c.esp + 0x4u);  // 000B40A8 mov edx, [esp+0x04]
    W32(c.edx, c.ecx);  // 000B40AC mov [edx], ecx
    c.eax = R32(0x90A87Cu);  // 000B40AE mov eax, [0x0090A87C]
    c.ecx = R32(c.eax + 0x18u);  // 000B40B3 mov ecx, [eax+0x18]
    c.edx = R32(c.esp + 0x8u);  // 000B40B6 mov edx, [esp+0x08]
    W32(c.edx, c.ecx);  // 000B40BA mov [edx], ecx
    c.eax = R32(0x90A87Cu);  // 000B40BC mov eax, [0x0090A87C]
    c.ecx = R32(c.eax + 0x1Cu);  // 000B40C1 mov ecx, [eax+0x1C]
    c.edx = R32(c.esp + 0xCu);  // 000B40C4 mov edx, [esp+0x0C]
    W32(c.edx, c.ecx);  // 000B40C8 mov [edx], ecx
    return Ret(c);  // 000B40CA ret
}

// CM_GetTraceEnd (000B4100): (&a, &b, &c): the trace settings' +0x20, +0x24 and +0x28 read out (the words CM_SetTraceEnd keeps)
void CM_GetTraceEnd(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4100 mov eax, [0x0090A87C]
    c.ecx = R32(c.eax + 0x20u);  // 000B4105 mov ecx, [eax+0x20]
    c.edx = R32(c.esp + 0x4u);  // 000B4108 mov edx, [esp+0x04]
    W32(c.edx, c.ecx);  // 000B410C mov [edx], ecx
    c.eax = R32(0x90A87Cu);  // 000B410E mov eax, [0x0090A87C]
    c.ecx = R32(c.eax + 0x24u);  // 000B4113 mov ecx, [eax+0x24]
    c.edx = R32(c.esp + 0x8u);  // 000B4116 mov edx, [esp+0x08]
    W32(c.edx, c.ecx);  // 000B411A mov [edx], ecx
    c.eax = R32(0x90A87Cu);  // 000B411C mov eax, [0x0090A87C]
    c.ecx = R32(c.eax + 0x28u);  // 000B4121 mov ecx, [eax+0x28]
    c.edx = R32(c.esp + 0xCu);  // 000B4124 mov edx, [esp+0x0C]
    W32(c.edx, c.ecx);  // 000B4128 mov [edx], ecx
    return Ret(c);  // 000B412A ret
}

// CM_QuadTree_GetFloat2C (000B4150): the world's float +0x2c on the x87 stack (CM_QuadTree_SetFloat2C's)
void CM_QuadTree_GetFloat2C(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4150 mov eax, [0x0090A87C]
    x87_push(c, double(F(c.eax + 0x2Cu)));  // 000B4155 fld [eax+0x2C]
    return Ret(c);  // 000B4158 ret
}

// PhysWorld_SetStepHooks (000B41B0): (&hooks): the step's begin and end hooks ([0x90a888], [0x90a88c]) set from the two words at hooks
void PhysWorld_SetStepHooks(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000B41B0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax);  // 000B41B4 mov ecx, [eax]
    W32(0x90A888u, c.ecx);  // 000B41B6 mov [0x0090A888], ecx
    c.edx = R32(c.eax + 0x4u);  // 000B41BC mov edx, [eax+0x04]
    W32(0x90A88Cu, c.edx);  // 000B41BF mov [0x0090A88C], edx
    return Ret(c);  // 000B41C5 ret
}

// PhysWorld_GetBodyCapacity (000B41D0): the body pool's capacity (world +0x1f4)
void PhysWorld_GetBodyCapacity(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B41D0 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x1F4u);  // 000B41D5 mov eax, [eax+0x1F4]
    return Ret(c);  // 000B41DB ret
}

// PhysWorld_GetObject1c0Capacity (000B41E0): the 0x1c0 object pool's capacity (+0x1e0)
void PhysWorld_GetObject1c0Capacity(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B41E0 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x1E0u);  // 000B41E5 mov eax, [eax+0x1E0]
    return Ret(c);  // 000B41EB ret
}

// PhysWorld_GetPool30Capacity (000B41F0): constraint pool 30's capacity (+0x208)
void PhysWorld_GetPool30Capacity(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B41F0 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x208u);  // 000B41F5 mov eax, [eax+0x208]
    return Ret(c);  // 000B41FB ret
}

// PhysWorld_GetPool50Capacity (000B4200): constraint pool 50's capacity (+0x234)
void PhysWorld_GetPool50Capacity(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4200 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x234u);  // 000B4205 mov eax, [eax+0x234]
    return Ret(c);  // 000B420B ret
}

// PhysWorld_GetPoolF0Capacity (000B4210): constraint pool F0's capacity (+0x248)
void PhysWorld_GetPoolF0Capacity(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4210 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x248u);  // 000B4215 mov eax, [eax+0x248]
    return Ret(c);  // 000B421B ret
}

// PhysWorld_GetPool60Capacity (000B4220): constraint pool 60's capacity (+0x25c)
void PhysWorld_GetPool60Capacity(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4220 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x25Cu);  // 000B4225 mov eax, [eax+0x25C]
    return Ret(c);  // 000B422B ret
}

// PhysWorld_GetPool10Capacity (000B4230): pool 10's capacity (+0x270)
void PhysWorld_GetPool10Capacity(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4230 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x270u);  // 000B4235 mov eax, [eax+0x270]
    return Ret(c);  // 000B423B ret
}

// PhysWorld_GetPool1B0Capacity (000B4240): constraint pool 1B0's capacity (+0x284)
void PhysWorld_GetPool1B0Capacity(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4240 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x284u);  // 000B4245 mov eax, [eax+0x284]
    return Ret(c);  // 000B424B ret
}

// PhysWorld_GetPoolE0Capacity (000B4250): constraint pool E0's capacity (+0x298)
void PhysWorld_GetPoolE0Capacity(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4250 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x298u);  // 000B4255 mov eax, [eax+0x298]
    return Ret(c);  // 000B425B ret
}

// PhysWorld_GetPoolD0Capacity (000B4260): constraint pool D0's capacity (+0x2ac)
void PhysWorld_GetPoolD0Capacity(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4260 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x2ACu);  // 000B4265 mov eax, [eax+0x2AC]
    return Ret(c);  // 000B426B ret
}

// PhysWorld_GetBodiesFree (000B4270): the body pool's free slots (capacity +0x1f4 less used +0x1f8)
void PhysWorld_GetBodiesFree(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4270 mov ecx, [0x0090A87C]
    c.eax = R32(c.ecx + 0x1F4u);  // 000B4276 mov eax, [ecx+0x1F4]
    c.eax = c.eax - R32(c.ecx + 0x1F8u);  // 000B427C sub eax, [ecx+0x1F8]
    return Ret(c);  // 000B4282 ret
}

// PhysWorld_GetObjects1c0Free (000B4290): the 0x1c0 object pool's free slots (+0x1e0 less +0x1e4)
void PhysWorld_GetObjects1c0Free(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4290 mov ecx, [0x0090A87C]
    c.eax = R32(c.ecx + 0x1E0u);  // 000B4296 mov eax, [ecx+0x1E0]
    c.eax = c.eax - R32(c.ecx + 0x1E4u);  // 000B429C sub eax, [ecx+0x1E4]
    return Ret(c);  // 000B42A2 ret
}

// PhysWorld_GetPool30Free (000B42B0): pool 30's free slots (+0x208 less +0x20c)
void PhysWorld_GetPool30Free(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B42B0 mov ecx, [0x0090A87C]
    c.eax = R32(c.ecx + 0x208u);  // 000B42B6 mov eax, [ecx+0x208]
    c.eax = c.eax - R32(c.ecx + 0x20Cu);  // 000B42BC sub eax, [ecx+0x20C]
    return Ret(c);  // 000B42C2 ret
}

// PhysWorld_GetPool50Free (000B42D0): pool 50's free slots (+0x234 less +0x238)
void PhysWorld_GetPool50Free(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B42D0 mov ecx, [0x0090A87C]
    c.eax = R32(c.ecx + 0x234u);  // 000B42D6 mov eax, [ecx+0x234]
    c.eax = c.eax - R32(c.ecx + 0x238u);  // 000B42DC sub eax, [ecx+0x238]
    return Ret(c);  // 000B42E2 ret
}

// PhysWorld_GetPoolF0Free (000B42F0): pool F0's free slots (+0x248 less +0x24c)
void PhysWorld_GetPoolF0Free(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B42F0 mov ecx, [0x0090A87C]
    c.eax = R32(c.ecx + 0x248u);  // 000B42F6 mov eax, [ecx+0x248]
    c.eax = c.eax - R32(c.ecx + 0x24Cu);  // 000B42FC sub eax, [ecx+0x24C]
    return Ret(c);  // 000B4302 ret
}

// PhysWorld_GetPool60Free (000B4310): pool 60's free slots (+0x25c less +0x260)
void PhysWorld_GetPool60Free(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4310 mov ecx, [0x0090A87C]
    c.eax = R32(c.ecx + 0x25Cu);  // 000B4316 mov eax, [ecx+0x25C]
    c.eax = c.eax - R32(c.ecx + 0x260u);  // 000B431C sub eax, [ecx+0x260]
    return Ret(c);  // 000B4322 ret
}

// PhysWorld_GetPool10Free (000B4330): pool 10's free slots (+0x270 less +0x274)
void PhysWorld_GetPool10Free(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4330 mov ecx, [0x0090A87C]
    c.eax = R32(c.ecx + 0x270u);  // 000B4336 mov eax, [ecx+0x270]
    c.eax = c.eax - R32(c.ecx + 0x274u);  // 000B433C sub eax, [ecx+0x274]
    return Ret(c);  // 000B4342 ret
}

// PhysWorld_GetPool1B0Free (000B4350): pool 1B0's free slots (+0x284 less +0x288)
void PhysWorld_GetPool1B0Free(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4350 mov ecx, [0x0090A87C]
    c.eax = R32(c.ecx + 0x284u);  // 000B4356 mov eax, [ecx+0x284]
    c.eax = c.eax - R32(c.ecx + 0x288u);  // 000B435C sub eax, [ecx+0x288]
    return Ret(c);  // 000B4362 ret
}

// PhysWorld_GetPoolE0Free (000B4370): pool E0's free slots (+0x298 less +0x29c)
void PhysWorld_GetPoolE0Free(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4370 mov ecx, [0x0090A87C]
    c.eax = R32(c.ecx + 0x298u);  // 000B4376 mov eax, [ecx+0x298]
    c.eax = c.eax - R32(c.ecx + 0x29Cu);  // 000B437C sub eax, [ecx+0x29C]
    return Ret(c);  // 000B4382 ret
}

// PhysWorld_GetPoolD0Free (000B4390): pool D0's free slots (+0x2ac less +0x2b0)
void PhysWorld_GetPoolD0Free(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4390 mov ecx, [0x0090A87C]
    c.eax = R32(c.ecx + 0x2ACu);  // 000B4396 mov eax, [ecx+0x2AC]
    c.eax = c.eax - R32(c.ecx + 0x2B0u);  // 000B439C sub eax, [ecx+0x2B0]
    return Ret(c);  // 000B43A2 ret
}

// PhysWorld_GetBodiesUsed (000B43B0): the bodies in use (+0x1f8)
void PhysWorld_GetBodiesUsed(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B43B0 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x1F8u);  // 000B43B5 mov eax, [eax+0x1F8]
    return Ret(c);  // 000B43BB ret
}

// PhysWorld_GetObjects1c0Used (000B43C0): the 0x1c0 objects in use (+0x1e4)
void PhysWorld_GetObjects1c0Used(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B43C0 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x1E4u);  // 000B43C5 mov eax, [eax+0x1E4]
    return Ret(c);  // 000B43CB ret
}

// PhysWorld_GetPool30Used (000B43D0): pool 30's entries in use (+0x20c)
void PhysWorld_GetPool30Used(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B43D0 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x20Cu);  // 000B43D5 mov eax, [eax+0x20C]
    return Ret(c);  // 000B43DB ret
}

// PhysWorld_GetPool50Used (000B43E0): pool 50's entries in use (+0x238)
void PhysWorld_GetPool50Used(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B43E0 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x238u);  // 000B43E5 mov eax, [eax+0x238]
    return Ret(c);  // 000B43EB ret
}

// PhysWorld_GetPoolF0Used (000B43F0): pool F0's entries in use (+0x24c)
void PhysWorld_GetPoolF0Used(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B43F0 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x24Cu);  // 000B43F5 mov eax, [eax+0x24C]
    return Ret(c);  // 000B43FB ret
}

// PhysWorld_GetPool60Used (000B4400): pool 60's entries in use (+0x260)
void PhysWorld_GetPool60Used(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4400 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x260u);  // 000B4405 mov eax, [eax+0x260]
    return Ret(c);  // 000B440B ret
}

// PhysWorld_GetPool10Used (000B4410): pool 10's entries in use (+0x274)
void PhysWorld_GetPool10Used(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4410 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x274u);  // 000B4415 mov eax, [eax+0x274]
    return Ret(c);  // 000B441B ret
}

// PhysWorld_GetPool1B0Used (000B4420): pool 1B0's entries in use (+0x288)
void PhysWorld_GetPool1B0Used(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4420 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x288u);  // 000B4425 mov eax, [eax+0x288]
    return Ret(c);  // 000B442B ret
}

// PhysWorld_GetPoolE0Used (000B4430): pool E0's entries in use (+0x29c)
void PhysWorld_GetPoolE0Used(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4430 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x29Cu);  // 000B4435 mov eax, [eax+0x29C]
    return Ret(c);  // 000B443B ret
}

// PhysWorld_GetPoolD0Used (000B4440): pool D0's entries in use (+0x2b0)
void PhysWorld_GetPoolD0Used(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4440 mov eax, [0x0090A87C]
    c.eax = R32(c.eax + 0x2B0u);  // 000B4445 mov eax, [eax+0x2B0]
    return Ret(c);  // 000B444B ret
}

// PhysWorld_CountBodyLinks (000B44E0): every body's link counts (+0x158 and +0x15c; the static body at world +0x40 too) zeroed, then for each pool 30 contact both bodies' +0x15c raised by the larger of its pair slots' +8, and for each constraint of the other pools both bodies' +0x158 counted up
void PhysWorld_CountBodyLinks(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x90A87Cu);  // 000B44E0 mov eax, [0x0090A87C]
    Push(c, c.ebx);  // 000B44E5 push ebx
    Push(c, c.ebp);  // 000B44E6 push ebp
    c.eax = c.eax + 0x40u;  // 000B44E7 add eax, 0x40
    c.ebp = 0u;  // 000B44EA xor ebp, ebp
    W32(c.eax + 0x158u, c.ebp);  // 000B44EC mov [eax+0x158], ebp
    W32(c.eax + 0x15Cu, c.ebp);  // 000B44F2 mov [eax+0x15C], ebp
    c.ebx = R32(0x90A87Cu);  // 000B44F8 mov ebx, [0x0090A87C]
    c.eax = R32(c.ebx + 0x1D8u);  // 000B44FE mov eax, [ebx+0x1D8]
    c.ecx = R32(c.ebx + 0x1E4u);  // 000B4504 mov ecx, [ebx+0x1E4]
    c.edx = c.eax;  // 000B450A mov edx, eax
    c.edx = c.edx + c.ecx * 4;  // 000B450C lea edx, [edx+ecx*4]
    ua = c.edx; ub = c.eax;
    Push(c, c.esi);  // 000B4511 push esi
    Push(c, c.edi);  // 000B4512 push edi
    if (ua == ub) goto loc_000B4530;  // 000B4513 jz 0x000B4530
loc_000B4515:
    c.ecx = R32(c.eax);  // 000B4515 mov ecx, [eax]
    c.eax = c.eax + 0x4u;  // 000B4517 add eax, 0x04
    ua = c.eax; ub = c.edx;
    W32(c.ecx + 0x158u, c.ebp);  // 000B451C mov [ecx+0x158], ebp
    W32(c.ecx + 0x15Cu, c.ebp);  // 000B4522 mov [ecx+0x15C], ebp
    if (ua != ub) goto loc_000B4515;  // 000B4528 jnz 0x000B4515
    c.ebx = R32(0x90A87Cu);  // 000B452A mov ebx, [0x0090A87C]
loc_000B4530:
    c.eax = R32(c.ebx + 0x1ECu);  // 000B4530 mov eax, [ebx+0x1EC]
    c.ecx = R32(c.ebx + 0x1F8u);  // 000B4536 mov ecx, [ebx+0x1F8]
    c.edx = c.eax;  // 000B453C mov edx, eax
    c.edx = c.edx + c.ecx * 4;  // 000B453E lea edx, [edx+ecx*4]
    if (c.edx == c.eax) goto loc_000B4560;  // 000B4543 jz 0x000B4560
loc_000B4545:
    c.ecx = R32(c.eax);  // 000B4545 mov ecx, [eax]
    c.eax = c.eax + 0x4u;  // 000B4547 add eax, 0x04
    ua = c.eax; ub = c.edx;
    W32(c.ecx + 0x158u, c.ebp);  // 000B454C mov [ecx+0x158], ebp
    W32(c.ecx + 0x15Cu, c.ebp);  // 000B4552 mov [ecx+0x15C], ebp
    if (ua != ub) goto loc_000B4545;  // 000B4558 jnz 0x000B4545
    c.ebx = R32(0x90A87Cu);  // 000B455A mov ebx, [0x0090A87C]
loc_000B4560:
    c.esi = R32(c.ebx + 0x200u);  // 000B4560 mov esi, [ebx+0x200]
    c.eax = R32(c.ebx + 0x20Cu);  // 000B4566 mov eax, [ebx+0x20C]
    c.ecx = c.esi;  // 000B456C mov ecx, esi
    c.edi = c.ecx + c.eax * 4;  // 000B456E lea edi, [ecx+eax*4]
    if (c.edi == c.esi) goto loc_000B45B4;  // 000B4573 jz 0x000B45B4
loc_000B4575:
    c.eax = R32(c.esi);  // 000B4575 mov eax, [esi]
    c.edx = R32(c.eax + 0x28u);  // 000B4577 mov edx, [eax+0x28]
    c.ecx = R32(c.edx + 0x8u);  // 000B457A mov ecx, [edx+0x08]
    c.edx = R32(c.eax + 0x24u);  // 000B457D mov edx, [eax+0x24]
    c.edx = R32(c.edx + 0x8u);  // 000B4580 mov edx, [edx+0x08]
    if (int32_t(c.edx) <= int32_t(c.ecx)) c.edx = c.ecx;  // 000B4583 cmp edx, ecx / 000B4585 cmovle edx, ecx
    c.ecx = R32(c.eax);  // 000B4588 mov ecx, [eax]
    if (c.ecx != c.ebp) {  // 000B458C jz 0x000B459A
        W32(c.ecx + 0x15Cu, R32(c.ecx + 0x15Cu) + c.edx);  // 000B458E add [ecx+0x15C], edx
        c.ebx = R32(0x90A87Cu);  // 000B4594 mov ebx, [0x0090A87C]
    }
    c.eax = R32(c.eax + 0x4u);  // 000B459A mov eax, [eax+0x04]
    if (c.eax != c.ebp) {  // 000B459F jz 0x000B45AD
        W32(c.eax + 0x15Cu, R32(c.eax + 0x15Cu) + c.edx);  // 000B45A1 add [eax+0x15C], edx
        c.ebx = R32(0x90A87Cu);  // 000B45A7 mov ebx, [0x0090A87C]
    }
    c.esi = c.esi + 0x4u;  // 000B45AD add esi, 0x04
    if (c.esi != c.edi) goto loc_000B4575;  // 000B45B2 jnz 0x000B4575
loc_000B45B4:
    c.edx = R32(c.ebx + 0x22Cu);  // 000B45B4 mov edx, [ebx+0x22C]
    c.eax = R32(c.ebx + 0x238u);  // 000B45BA mov eax, [ebx+0x238]
    c.ecx = c.edx;  // 000B45C0 mov ecx, edx
    c.esi = c.ecx + c.eax * 4;  // 000B45C2 lea esi, [ecx+eax*4]
    if (c.esi == c.edx) goto loc_000B45FE;  // 000B45C7 jz 0x000B45FE
    c.esp = c.esp;  // 000B45C9 lea esp, [esp]
loc_000B45D0:
    c.ecx = R32(c.edx);  // 000B45D0 mov ecx, [edx]
    c.eax = R32(c.ecx);  // 000B45D2 mov eax, [ecx]
    if (c.eax != c.ebp) {  // 000B45D6 jz 0x000B45E4
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000B45D8 inc [eax+0x158]
        c.ebx = R32(0x90A87Cu);  // 000B45DE mov ebx, [0x0090A87C]
    }
    c.eax = R32(c.ecx + 0x4u);  // 000B45E4 mov eax, [ecx+0x04]
    if (c.eax != c.ebp) {  // 000B45E9 jz 0x000B45F7
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000B45EB inc [eax+0x158]
        c.ebx = R32(0x90A87Cu);  // 000B45F1 mov ebx, [0x0090A87C]
    }
    c.edx = c.edx + 0x4u;  // 000B45F7 add edx, 0x04
    if (c.edx != c.esi) goto loc_000B45D0;  // 000B45FC jnz 0x000B45D0
loc_000B45FE:
    c.edx = R32(c.ebx + 0x240u);  // 000B45FE mov edx, [ebx+0x240]
    c.eax = R32(c.ebx + 0x24Cu);  // 000B4604 mov eax, [ebx+0x24C]
    c.ecx = c.edx;  // 000B460A mov ecx, edx
    c.esi = c.ecx + c.eax * 4;  // 000B460C lea esi, [ecx+eax*4]
    if (c.esi == c.edx) goto loc_000B4641;  // 000B4611 jz 0x000B4641
loc_000B4613:
    c.ecx = R32(c.edx);  // 000B4613 mov ecx, [edx]
    c.eax = R32(c.ecx);  // 000B4615 mov eax, [ecx]
    if (c.eax != c.ebp) {  // 000B4619 jz 0x000B4627
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000B461B inc [eax+0x158]
        c.ebx = R32(0x90A87Cu);  // 000B4621 mov ebx, [0x0090A87C]
    }
    c.eax = R32(c.ecx + 0x4u);  // 000B4627 mov eax, [ecx+0x04]
    if (c.eax != c.ebp) {  // 000B462C jz 0x000B463A
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000B462E inc [eax+0x158]
        c.ebx = R32(0x90A87Cu);  // 000B4634 mov ebx, [0x0090A87C]
    }
    c.edx = c.edx + 0x4u;  // 000B463A add edx, 0x04
    if (c.edx != c.esi) goto loc_000B4613;  // 000B463F jnz 0x000B4613
loc_000B4641:
    c.edx = R32(c.ebx + 0x254u);  // 000B4641 mov edx, [ebx+0x254]
    c.eax = R32(c.ebx + 0x260u);  // 000B4647 mov eax, [ebx+0x260]
    c.ecx = c.edx;  // 000B464D mov ecx, edx
    c.esi = c.ecx + c.eax * 4;  // 000B464F lea esi, [ecx+eax*4]
    if (c.esi == c.edx) goto loc_000B4684;  // 000B4654 jz 0x000B4684
loc_000B4656:
    c.ecx = R32(c.edx);  // 000B4656 mov ecx, [edx]
    c.eax = R32(c.ecx);  // 000B4658 mov eax, [ecx]
    if (c.eax != c.ebp) {  // 000B465C jz 0x000B466A
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000B465E inc [eax+0x158]
        c.ebx = R32(0x90A87Cu);  // 000B4664 mov ebx, [0x0090A87C]
    }
    c.eax = R32(c.ecx + 0x4u);  // 000B466A mov eax, [ecx+0x04]
    if (c.eax != c.ebp) {  // 000B466F jz 0x000B467D
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000B4671 inc [eax+0x158]
        c.ebx = R32(0x90A87Cu);  // 000B4677 mov ebx, [0x0090A87C]
    }
    c.edx = c.edx + 0x4u;  // 000B467D add edx, 0x04
    if (c.edx != c.esi) goto loc_000B4656;  // 000B4682 jnz 0x000B4656
loc_000B4684:
    c.edx = R32(c.ebx + 0x268u);  // 000B4684 mov edx, [ebx+0x268]
    c.eax = R32(c.ebx + 0x274u);  // 000B468A mov eax, [ebx+0x274]
    c.ecx = c.edx;  // 000B4690 mov ecx, edx
    c.esi = c.ecx + c.eax * 4;  // 000B4692 lea esi, [ecx+eax*4]
    if (c.esi == c.edx) goto loc_000B46CE;  // 000B4697 jz 0x000B46CE
    c.esp = c.esp;  // 000B4699 lea esp, [esp]
loc_000B46A0:
    c.ecx = R32(c.edx);  // 000B46A0 mov ecx, [edx]
    c.eax = R32(c.ecx);  // 000B46A2 mov eax, [ecx]
    if (c.eax != c.ebp) {  // 000B46A6 jz 0x000B46B4
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000B46A8 inc [eax+0x158]
        c.ebx = R32(0x90A87Cu);  // 000B46AE mov ebx, [0x0090A87C]
    }
    c.eax = R32(c.ecx + 0x4u);  // 000B46B4 mov eax, [ecx+0x04]
    if (c.eax != c.ebp) {  // 000B46B9 jz 0x000B46C7
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000B46BB inc [eax+0x158]
        c.ebx = R32(0x90A87Cu);  // 000B46C1 mov ebx, [0x0090A87C]
    }
    c.edx = c.edx + 0x4u;  // 000B46C7 add edx, 0x04
    if (c.edx != c.esi) goto loc_000B46A0;  // 000B46CC jnz 0x000B46A0
loc_000B46CE:
    c.edx = R32(c.ebx + 0x27Cu);  // 000B46CE mov edx, [ebx+0x27C]
    c.eax = R32(c.ebx + 0x288u);  // 000B46D4 mov eax, [ebx+0x288]
    c.ecx = c.edx;  // 000B46DA mov ecx, edx
    c.esi = c.ecx + c.eax * 4;  // 000B46DC lea esi, [ecx+eax*4]
    if (c.esi == c.edx) goto loc_000B4711;  // 000B46E1 jz 0x000B4711
loc_000B46E3:
    c.ecx = R32(c.edx);  // 000B46E3 mov ecx, [edx]
    c.eax = R32(c.ecx);  // 000B46E5 mov eax, [ecx]
    if (c.eax != c.ebp) {  // 000B46E9 jz 0x000B46F7
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000B46EB inc [eax+0x158]
        c.ebx = R32(0x90A87Cu);  // 000B46F1 mov ebx, [0x0090A87C]
    }
    c.eax = R32(c.ecx + 0x4u);  // 000B46F7 mov eax, [ecx+0x04]
    if (c.eax != c.ebp) {  // 000B46FC jz 0x000B470A
        W32(c.eax + 0x158u, R32(c.eax + 0x158u) + 1u);  // 000B46FE inc [eax+0x158]
        c.ebx = R32(0x90A87Cu);  // 000B4704 mov ebx, [0x0090A87C]
    }
    c.edx = c.edx + 0x4u;  // 000B470A add edx, 0x04
    if (c.edx != c.esi) goto loc_000B46E3;  // 000B470F jnz 0x000B46E3
loc_000B4711:
    c.edx = R32(c.ebx + 0x290u);  // 000B4711 mov edx, [ebx+0x290]
    c.eax = R32(c.ebx + 0x29Cu);  // 000B4717 mov eax, [ebx+0x29C]
    c.ecx = c.edx;  // 000B471D mov ecx, edx
    c.esi = c.ecx + c.eax * 4;  // 000B471F lea esi, [ecx+eax*4]
    if (c.esi == c.edx) goto loc_000B4771;  // 000B4724 jz 0x000B4771
    SetLow8(c.ebx, 0x1u);  // 000B4726 mov bl, 0x01
loc_000B4728:
    c.eax = R32(c.edx);  // 000B4728 mov eax, [edx]
    c.ecx = R32(c.eax);  // 000B472A mov ecx, [eax]
    if (c.ecx != c.ebp) {  // 000B472E jz 0x000B4736
        W32(c.ecx + 0x158u, R32(c.ecx + 0x158u) + 1u);  // 000B4730 inc [ecx+0x158]
    }
    c.ecx = R32(c.eax + 0x4u);  // 000B4736 mov ecx, [eax+0x04]
    if (c.ecx != c.ebp) {  // 000B473B jz 0x000B4743
        W32(c.ecx + 0x158u, R32(c.ecx + 0x158u) + 1u);  // 000B473D inc [ecx+0x158]
    }
    if ((uint32_t(R8(c.eax + 0xA4u)) & (c.ebx & 0xFF)) == 0) goto loc_000B4764;  // 000B4749 jz 0x000B4764
    c.ecx = R32(c.eax);  // 000B474B mov ecx, [eax]
    if (c.ecx != c.ebp) {  // 000B474F jz 0x000B4757
        W32(c.ecx + 0x15Cu, R32(c.ecx + 0x15Cu) + 1u);  // 000B4751 inc [ecx+0x15C]
    }
    c.eax = R32(c.eax + 0x4u);  // 000B4757 mov eax, [eax+0x04]
    if (c.eax == c.ebp) goto loc_000B4764;  // 000B475C jz 0x000B4764
    W32(c.eax + 0x15Cu, R32(c.eax + 0x15Cu) + 1u);  // 000B475E inc [eax+0x15C]
loc_000B4764:
    c.edx = c.edx + 0x4u;  // 000B4764 add edx, 0x04
    if (c.edx != c.esi) goto loc_000B4728;  // 000B4769 jnz 0x000B4728
    c.ebx = R32(0x90A87Cu);  // 000B476B mov ebx, [0x0090A87C]
loc_000B4771:
    c.eax = R32(c.ebx + 0x2A4u);  // 000B4771 mov eax, [ebx+0x2A4]
    c.edx = R32(c.ebx + 0x2B0u);  // 000B4777 mov edx, [ebx+0x2B0]
    c.ecx = c.eax;  // 000B477D mov ecx, eax
    c.esi = c.ecx + c.edx * 4;  // 000B477F lea esi, [ecx+edx*4]
    if (c.esi == c.eax) goto loc_000B47A8;  // 000B4784 jz 0x000B47A8
loc_000B4786:
    c.ecx = R32(c.eax);  // 000B4786 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 000B4788 mov edx, [ecx]
    if (c.edx != c.ebp) {  // 000B478C jz 0x000B4794
        W32(c.edx + 0x158u, R32(c.edx + 0x158u) + 1u);  // 000B478E inc [edx+0x158]
    }
    c.ecx = R32(c.ecx + 0x4u);  // 000B4794 mov ecx, [ecx+0x04]
    if (c.ecx != c.ebp) {  // 000B4799 jz 0x000B47A1
        W32(c.ecx + 0x158u, R32(c.ecx + 0x158u) + 1u);  // 000B479B inc [ecx+0x158]
    }
    c.eax = c.eax + 0x4u;  // 000B47A1 add eax, 0x04
    if (c.eax != c.esi) goto loc_000B4786;  // 000B47A6 jnz 0x000B4786
loc_000B47A8:
    c.edi = Pop(c);  // 000B47A8 pop edi
    c.esi = Pop(c);  // 000B47A9 pop esi
    c.ebp = Pop(c);  // 000B47AA pop ebp
    c.ebx = Pop(c);  // 000B47AB pop ebx
    return Ret(c);  // 000B47AC ret
}

// PhysWorld_AllocConstraintF0 (000B4810): (a, b): the next free F0 constraint (pool +0x23c) taken, initialised (PhysConstraintF0_Init 0xb5740) and given bodies a and b; returns it (when the pool is full the game writes a and b through a null pointer)
void PhysWorld_AllocConstraintF0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x90A87Cu);  // 000B4810 mov eax, [0x0090A87C]
    c.ecx = R32(c.eax + 0x24Cu);  // 000B4815 mov ecx, [eax+0x24C]
    if (int32_t(c.ecx) >= int32_t(R32(c.eax + 0x248u))) {  // 000B4821 jl 0x000B4833
        c.ecx = R32(c.esp + 0x4u);  // 000B4823 mov ecx, [esp+0x04]
        c.edx = R32(c.esp + 0x8u);  // 000B4827 mov edx, [esp+0x08]
        c.eax = 0u;  // 000B482B xor eax, eax
        W32(c.eax, c.ecx);  // 000B482D mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 000B482F mov [eax+0x04], edx
        return Ret(c);  // 000B4832 ret
    }
    c.edx = R32(c.eax + 0x240u);  // 000B4833 mov edx, [eax+0x240]
    Push(c, c.esi);  // 000B4839 push esi
    c.esi = R32(c.edx + c.ecx * 4);  // 000B483A mov esi, [edx+ecx*4]
    c.ecx = c.ecx + 1u;  // 000B483D inc ecx
    ua = c.esi;
    W32(c.eax + 0x24Cu, c.ecx);  // 000B4840 mov [eax+0x24C], ecx
    if (ua != 0) {  // 000B4846 jz 0x000B484F
        c.ecx = c.esi;  // 000B4848 mov ecx, esi
        CallAt(c, 0x000B5740, 0x000B484F);  // 000B484A call 0x000B5740
    }
    c.ecx = R32(c.esp + 0x8u);  // 000B484F mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 000B4853 mov edx, [esp+0x0C]
    c.eax = c.esi;  // 000B4857 mov eax, esi
    c.esi = Pop(c);  // 000B4859 pop esi
    W32(c.eax, c.ecx);  // 000B485A mov [eax], ecx
    W32(c.eax + 0x4u, c.edx);  // 000B485C mov [eax+0x04], edx
    return Ret(c);  // 000B485F ret
}

// PhysWorld_FreeConstraint30 (000B48F0): (c): c given back to pool 30 (PhysConstraintPool30_Free 0xb5c00)
void PhysWorld_FreeConstraint30(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000B48F0 mov eax, [esp+0x04]
    c.ecx = R32(0x90A87Cu);  // 000B48F4 mov ecx, [0x0090A87C]
    Push(c, c.eax);  // 000B48FA push eax
    c.ecx = c.ecx + 0x1FCu;  // 000B48FB add ecx, 0x1FC
    CallAt(c, 0x000B5C00, 0x000B4906);  // 000B4901 call 0x000B5C00
    return Ret(c);  // 000B4906 ret
}

// PhysWorld_FreeConstraint50 (000B4910): (c): c given back to pool 50 (0xb5c90)
void PhysWorld_FreeConstraint50(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000B4910 mov eax, [esp+0x04]
    c.ecx = R32(0x90A87Cu);  // 000B4914 mov ecx, [0x0090A87C]
    Push(c, c.eax);  // 000B491A push eax
    c.ecx = c.ecx + 0x228u;  // 000B491B add ecx, 0x228
    CallAt(c, 0x000B5C90, 0x000B4926);  // 000B4921 call 0x000B5C90
    return Ret(c);  // 000B4926 ret
}

// PhysWorld_FreeConstraintF0 (000B4930): (c): c given back to pool F0 (0xb5d10)
void PhysWorld_FreeConstraintF0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000B4930 mov eax, [esp+0x04]
    c.ecx = R32(0x90A87Cu);  // 000B4934 mov ecx, [0x0090A87C]
    Push(c, c.eax);  // 000B493A push eax
    c.ecx = c.ecx + 0x23Cu;  // 000B493B add ecx, 0x23C
    CallAt(c, 0x000B5D10, 0x000B4946);  // 000B4941 call 0x000B5D10
    return Ret(c);  // 000B4946 ret
}

// PhysWorld_FreeConstraint60 (000B4950): (c): c given back to pool 60 (0xb5da0)
void PhysWorld_FreeConstraint60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000B4950 mov eax, [esp+0x04]
    c.ecx = R32(0x90A87Cu);  // 000B4954 mov ecx, [0x0090A87C]
    Push(c, c.eax);  // 000B495A push eax
    c.ecx = c.ecx + 0x250u;  // 000B495B add ecx, 0x250
    CallAt(c, 0x000B5DA0, 0x000B4966);  // 000B4961 call 0x000B5DA0
    return Ret(c);  // 000B4966 ret
}

// PhysWorld_FreeLink10 (000B4970): (c): c given back to pool 10 (PhysConstraintPool10_Free 0xb5e20)
void PhysWorld_FreeLink10(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000B4970 mov eax, [esp+0x04]
    c.ecx = R32(0x90A87Cu);  // 000B4974 mov ecx, [0x0090A87C]
    Push(c, c.eax);  // 000B497A push eax
    c.ecx = c.ecx + 0x264u;  // 000B497B add ecx, 0x264
    CallAt(c, 0x000B5E20, 0x000B4986);  // 000B4981 call 0x000B5E20
    return Ret(c);  // 000B4986 ret
}

// PhysWorld_FreeConstraintE0 (000B4990): (c): c given back to pool E0 (0xb5e80)
void PhysWorld_FreeConstraintE0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000B4990 mov eax, [esp+0x04]
    c.ecx = R32(0x90A87Cu);  // 000B4994 mov ecx, [0x0090A87C]
    Push(c, c.eax);  // 000B499A push eax
    c.ecx = c.ecx + 0x28Cu;  // 000B499B add ecx, 0x28C
    CallAt(c, 0x000B5E80, 0x000B49A6);  // 000B49A1 call 0x000B5E80
    return Ret(c);  // 000B49A6 ret
}

// PhysWorld_ResetPool30 (000B49D0): pool 30 emptied (a tail jump to CM_Pool30_Reset 0xb5820)
void PhysWorld_ResetPool30(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B49D0 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x1FCu;  // 000B49D6 add ecx, 0x1FC
    return Jump(c, 0x000B5820);  // 000B49DC jmp 0x000B5820
}

// PhysWorld_ResetPool50 (000B49F0): pool 50 emptied (0xb5880)
void PhysWorld_ResetPool50(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B49F0 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x228u;  // 000B49F6 add ecx, 0x228
    return Jump(c, 0x000B5880);  // 000B49FC jmp 0x000B5880
}

// PhysWorld_ResetPoolF0 (000B4A10): pool F0 emptied (0xb58c0)
void PhysWorld_ResetPoolF0(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4A10 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x23Cu;  // 000B4A16 add ecx, 0x23C
    return Jump(c, 0x000B58C0);  // 000B4A1C jmp 0x000B58C0
}

// PhysWorld_ResetPool60 (000B4A30): pool 60 emptied (0xb5900)
void PhysWorld_ResetPool60(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4A30 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x250u;  // 000B4A36 add ecx, 0x250
    return Jump(c, 0x000B5900);  // 000B4A3C jmp 0x000B5900
}

// PhysWorld_ResetPool10 (000B4A50): pool 10 emptied (0xb5940)
void PhysWorld_ResetPool10(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4A50 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x264u;  // 000B4A56 add ecx, 0x264
    return Jump(c, 0x000B5940);  // 000B4A5C jmp 0x000B5940
}

// PhysWorld_ResetPoolE0 (000B4A70): pool E0 emptied (0xb5980)
void PhysWorld_ResetPoolE0(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4A70 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x28Cu;  // 000B4A76 add ecx, 0x28C
    return Jump(c, 0x000B5980);  // 000B4A7C jmp 0x000B5980
}

// PhysWorld_ResetPoolD0 (000B4A90): pool D0 emptied (0xb59c0)
void PhysWorld_ResetPoolD0(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4A90 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x2A0u;  // 000B4A96 add ecx, 0x2A0
    return Jump(c, 0x000B59C0);  // 000B4A9C jmp 0x000B59C0
}

// PhysWorld_FreeUnownedObjects1c0 (000B4AB0): every 0x1c0 object (+0x1d8, count +0x1e4) whose owner (+0x158) is 0 freed (PhysPool1c0_Free 0xb5ae0); the index stays on the slot a free fills
void PhysWorld_FreeUnownedObjects1c0(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4AB0 mov ecx, [0x0090A87C]
    c.eax = R32(c.ecx + 0x1E4u);  // 000B4AB6 mov eax, [ecx+0x1E4]
    Push(c, c.esi);  // 000B4ABC push esi
    c.esi = 0u;  // 000B4ABD xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_000B4B00;  // 000B4AC1 jle 0x000B4B00
    goto loc_000B4AD0;  // 000B4AC3 jmp 0x000B4AD0
loc_000B4AD0:
    c.eax = R32(c.ecx + 0x1D8u);  // 000B4AD0 mov eax, [ecx+0x1D8]
    c.eax = R32(c.eax + c.esi * 4);  // 000B4AD6 mov eax, [eax+esi*4]
    c.edx = R32(c.eax + 0x158u);  // 000B4AD9 mov edx, [eax+0x158]
    if (c.edx == 0) {  // 000B4AE1 jnz 0x000B4AF7
        Push(c, c.eax);  // 000B4AE3 push eax
        c.ecx = c.ecx + 0x1D4u;  // 000B4AE4 add ecx, 0x1D4
        CallAt(c, 0x000B5AE0, 0x000B4AEF);  // 000B4AEA call 0x000B5AE0
        c.ecx = R32(0x90A87Cu);  // 000B4AEF mov ecx, [0x0090A87C]
        goto loc_000B4AF8;  // 000B4AF5 jmp 0x000B4AF8
    }
    c.esi = c.esi + 1u;  // 000B4AF7 inc esi
loc_000B4AF8:
    if (int32_t(c.esi) < int32_t(R32(c.ecx + 0x1E4u))) goto loc_000B4AD0;  // 000B4AFE jl 0x000B4AD0
loc_000B4B00:
    c.esi = Pop(c);  // 000B4B00 pop esi
    return Ret(c);  // 000B4B01 ret
}

// PhysWorld_AllocConstraintD0 (000B4B90): (a, b): a D0 constraint for bodies a and b from pool D0 (PhysConstraintPoolD0_Alloc 0xb61f0); returns it
void PhysWorld_AllocConstraintD0(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000B4B90 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000B4B94 mov ecx, [esp+0x04]
    c.edx = R32(0x90A87Cu);  // 000B4B98 mov edx, [0x0090A87C]
    Push(c, c.eax);  // 000B4B9E push eax
    Push(c, c.ecx);  // 000B4B9F push ecx
    c.edx = c.edx + 0x2A0u;  // 000B4BA0 add edx, 0x2A0
    Push(c, 0x0u);  // 000B4BA6 push 0x00
    Push(c, c.edx);  // 000B4BA8 push edx
    CallAt(c, 0x000B61F0, 0x000B4BAE);  // 000B4BA9 call 0x000B61F0
    c.esp = c.esp + 0x10u;  // 000B4BAE add esp, 0x10
    return Ret(c);  // 000B4BB1 ret
}

// PhysWorld_FreeConstraint1B0 (000B4BF0): (c): c given back to pool 1B0 (0xb6250)
void PhysWorld_FreeConstraint1B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000B4BF0 mov eax, [esp+0x04]
    c.ecx = R32(0x90A87Cu);  // 000B4BF4 mov ecx, [0x0090A87C]
    Push(c, c.eax);  // 000B4BFA push eax
    c.ecx = c.ecx + 0x278u;  // 000B4BFB add ecx, 0x278
    CallAt(c, 0x000B6250, 0x000B4C06);  // 000B4C01 call 0x000B6250
    return Ret(c);  // 000B4C06 ret
}

// PhysWorld_ResetAllPools (000B4C10): every constraint pool emptied in turn (30, 50, F0, 60, 10, 1B0, E0, D0), then the body pool (+0x1e8) by a tail jump to CM_Pool170_Reset (0xb57e0)
void PhysWorld_ResetAllPools(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4C10 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x1FCu;  // 000B4C16 add ecx, 0x1FC
    CallAt(c, 0x000B5820, 0x000B4C21);  // 000B4C1C call 0x000B5820
    c.ecx = R32(0x90A87Cu);  // 000B4C21 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x228u;  // 000B4C27 add ecx, 0x228
    CallAt(c, 0x000B5880, 0x000B4C32);  // 000B4C2D call 0x000B5880
    c.ecx = R32(0x90A87Cu);  // 000B4C32 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x23Cu;  // 000B4C38 add ecx, 0x23C
    CallAt(c, 0x000B58C0, 0x000B4C43);  // 000B4C3E call 0x000B58C0
    c.ecx = R32(0x90A87Cu);  // 000B4C43 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x250u;  // 000B4C49 add ecx, 0x250
    CallAt(c, 0x000B5900, 0x000B4C54);  // 000B4C4F call 0x000B5900
    c.ecx = R32(0x90A87Cu);  // 000B4C54 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x264u;  // 000B4C5A add ecx, 0x264
    CallAt(c, 0x000B5940, 0x000B4C65);  // 000B4C60 call 0x000B5940
    c.ecx = R32(0x90A87Cu);  // 000B4C65 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x278u;  // 000B4C6B add ecx, 0x278
    CallAt(c, 0x000B61B0, 0x000B4C76);  // 000B4C71 call 0x000B61B0
    c.ecx = R32(0x90A87Cu);  // 000B4C76 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x28Cu;  // 000B4C7C add ecx, 0x28C
    CallAt(c, 0x000B5980, 0x000B4C87);  // 000B4C82 call 0x000B5980
    c.ecx = R32(0x90A87Cu);  // 000B4C87 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x2A0u;  // 000B4C8D add ecx, 0x2A0
    CallAt(c, 0x000B59C0, 0x000B4C98);  // 000B4C93 call 0x000B59C0
    c.ecx = R32(0x90A87Cu);  // 000B4C98 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x1E8u;  // 000B4C9E add ecx, 0x1E8
    return Jump(c, 0x000B57E0);  // 000B4CA4 jmp 0x000B57E0
}

// PhysWorld_RemoveFrozenConstraints (000B4CB0): every constraint of pools 30, 50, F0, 60, 1B0, E0 and D0 that holds a body with bit 0x20 of +0x144 removed by its pool's free (the index stays on the slot a removal fills), then the 0x1c0 object pool (+0x1d4) emptied by a tail jump to CM_Pool1C0_Reset (0xb57a0)
void PhysWorld_RemoveFrozenConstraints(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000B4CB0 push ecx
    c.eax = R32(0x90A87Cu);  // 000B4CB1 mov eax, [0x0090A87C]
    c.ecx = R32(c.eax + 0x20Cu);  // 000B4CB6 mov ecx, [eax+0x20C]
    Push(c, c.ebx);  // 000B4CBC push ebx
    Push(c, c.esi);  // 000B4CBD push esi
    c.esi = 0u;  // 000B4CBE xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_000B4D08;  // 000B4CC2 jle 0x000B4D08
loc_000B4CC4:
    c.ecx = R32(c.eax + 0x200u);  // 000B4CC4 mov ecx, [eax+0x200]
    c.ecx = R32(c.ecx + c.esi * 4);  // 000B4CCA mov ecx, [ecx+esi*4]
    c.edx = R32(c.ecx);  // 000B4CCD mov edx, [ecx]
    if (c.edx != 0) {  // 000B4CD1 jz 0x000B4CDC
        if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) != 0) goto loc_000B4CEC;  // 000B4CDA jnz 0x000B4CEC
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B4CDC mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B4CFF;  // 000B4CE1 jz 0x000B4CFF
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B4CFF;  // 000B4CEA jz 0x000B4CFF
loc_000B4CEC:
    Push(c, c.ecx);  // 000B4CEC push ecx
    c.ecx = c.eax + 0x1FCu;  // 000B4CED lea ecx, [eax+0x1FC]
    CallAt(c, 0x000B5C00, 0x000B4CF8);  // 000B4CF3 call 0x000B5C00
    c.eax = R32(0x90A87Cu);  // 000B4CF8 mov eax, [0x0090A87C]
    goto loc_000B4D00;  // 000B4CFD jmp 0x000B4D00
loc_000B4CFF:
    c.esi = c.esi + 1u;  // 000B4CFF inc esi
loc_000B4D00:
    if (int32_t(c.esi) < int32_t(R32(c.eax + 0x20Cu))) goto loc_000B4CC4;  // 000B4D06 jl 0x000B4CC4
loc_000B4D08:
    c.ecx = R32(c.eax + 0x238u);  // 000B4D08 mov ecx, [eax+0x238]
    c.esi = 0u;  // 000B4D0E xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_000B4D58;  // 000B4D12 jle 0x000B4D58
loc_000B4D14:
    c.edx = R32(c.eax + 0x22Cu);  // 000B4D14 mov edx, [eax+0x22C]
    c.ecx = R32(c.edx + c.esi * 4);  // 000B4D1A mov ecx, [edx+esi*4]
    c.edx = R32(c.ecx);  // 000B4D1D mov edx, [ecx]
    if (c.edx != 0) {  // 000B4D21 jz 0x000B4D2C
        if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) != 0) goto loc_000B4D3C;  // 000B4D2A jnz 0x000B4D3C
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B4D2C mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B4D4F;  // 000B4D31 jz 0x000B4D4F
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B4D4F;  // 000B4D3A jz 0x000B4D4F
loc_000B4D3C:
    Push(c, c.ecx);  // 000B4D3C push ecx
    c.ecx = c.eax + 0x228u;  // 000B4D3D lea ecx, [eax+0x228]
    CallAt(c, 0x000B5C90, 0x000B4D48);  // 000B4D43 call 0x000B5C90
    c.eax = R32(0x90A87Cu);  // 000B4D48 mov eax, [0x0090A87C]
    goto loc_000B4D50;  // 000B4D4D jmp 0x000B4D50
loc_000B4D4F:
    c.esi = c.esi + 1u;  // 000B4D4F inc esi
loc_000B4D50:
    if (int32_t(c.esi) < int32_t(R32(c.eax + 0x238u))) goto loc_000B4D14;  // 000B4D56 jl 0x000B4D14
loc_000B4D58:
    c.ecx = R32(c.eax + 0x24Cu);  // 000B4D58 mov ecx, [eax+0x24C]
    c.esi = 0u;  // 000B4D5E xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_000B4DA8;  // 000B4D62 jle 0x000B4DA8
loc_000B4D64:
    c.ecx = R32(c.eax + 0x240u);  // 000B4D64 mov ecx, [eax+0x240]
    c.ecx = R32(c.ecx + c.esi * 4);  // 000B4D6A mov ecx, [ecx+esi*4]
    c.edx = R32(c.ecx);  // 000B4D6D mov edx, [ecx]
    if (c.edx != 0) {  // 000B4D71 jz 0x000B4D7C
        if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) != 0) goto loc_000B4D8C;  // 000B4D7A jnz 0x000B4D8C
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B4D7C mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B4D9F;  // 000B4D81 jz 0x000B4D9F
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B4D9F;  // 000B4D8A jz 0x000B4D9F
loc_000B4D8C:
    Push(c, c.ecx);  // 000B4D8C push ecx
    c.ecx = c.eax + 0x23Cu;  // 000B4D8D lea ecx, [eax+0x23C]
    CallAt(c, 0x000B5D10, 0x000B4D98);  // 000B4D93 call 0x000B5D10
    c.eax = R32(0x90A87Cu);  // 000B4D98 mov eax, [0x0090A87C]
    goto loc_000B4DA0;  // 000B4D9D jmp 0x000B4DA0
loc_000B4D9F:
    c.esi = c.esi + 1u;  // 000B4D9F inc esi
loc_000B4DA0:
    if (int32_t(c.esi) < int32_t(R32(c.eax + 0x24Cu))) goto loc_000B4D64;  // 000B4DA6 jl 0x000B4D64
loc_000B4DA8:
    c.ecx = R32(c.eax + 0x260u);  // 000B4DA8 mov ecx, [eax+0x260]
    c.esi = 0u;  // 000B4DAE xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_000B4DF8;  // 000B4DB2 jle 0x000B4DF8
loc_000B4DB4:
    c.edx = R32(c.eax + 0x254u);  // 000B4DB4 mov edx, [eax+0x254]
    c.ecx = R32(c.edx + c.esi * 4);  // 000B4DBA mov ecx, [edx+esi*4]
    c.edx = R32(c.ecx);  // 000B4DBD mov edx, [ecx]
    if (c.edx != 0) {  // 000B4DC1 jz 0x000B4DCC
        if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) != 0) goto loc_000B4DDC;  // 000B4DCA jnz 0x000B4DDC
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B4DCC mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B4DEF;  // 000B4DD1 jz 0x000B4DEF
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B4DEF;  // 000B4DDA jz 0x000B4DEF
loc_000B4DDC:
    Push(c, c.ecx);  // 000B4DDC push ecx
    c.ecx = c.eax + 0x250u;  // 000B4DDD lea ecx, [eax+0x250]
    CallAt(c, 0x000B5DA0, 0x000B4DE8);  // 000B4DE3 call 0x000B5DA0
    c.eax = R32(0x90A87Cu);  // 000B4DE8 mov eax, [0x0090A87C]
    goto loc_000B4DF0;  // 000B4DED jmp 0x000B4DF0
loc_000B4DEF:
    c.esi = c.esi + 1u;  // 000B4DEF inc esi
loc_000B4DF0:
    if (int32_t(c.esi) < int32_t(R32(c.eax + 0x260u))) goto loc_000B4DB4;  // 000B4DF6 jl 0x000B4DB4
loc_000B4DF8:
    c.ecx = R32(c.eax + 0x274u);  // 000B4DF8 mov ecx, [eax+0x274]
    Push(c, c.edi);  // 000B4DFE push edi
    c.edi = 0u;  // 000B4DFF xor edi, edi
    ua = c.ecx;
    W32(c.esp + 0xCu, c.edi);  // 000B4E03 mov [esp+0x0C], edi
    if (int32_t(ua) <= 0) goto loc_000B4EE5;  // 000B4E07 jle 0x000B4EE5
    Push(c, c.ebp);  // 000B4E0D push ebp
    c.edi = c.edi;  // 000B4E0E mov edi, edi
loc_000B4E10:
    c.ecx = R32(c.eax + 0x268u);  // 000B4E10 mov ecx, [eax+0x268]
    c.ecx = R32(c.ecx + c.edi * 4);  // 000B4E16 mov ecx, [ecx+edi*4]
    c.edx = R32(c.ecx);  // 000B4E19 mov edx, [ecx]
    if (c.edx != 0) {  // 000B4E1D jz 0x000B4E28
        if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) != 0) goto loc_000B4E40;  // 000B4E26 jnz 0x000B4E40
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B4E28 mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B4ED3;  // 000B4E2D jz 0x000B4ED3
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B4ED3;  // 000B4E3A jz 0x000B4ED3
loc_000B4E40:
    c.ebp = R32(c.eax + 0x264u);  // 000B4E40 mov ebp, [eax+0x264]
    c.edx = R32(c.eax + 0x26Cu);  // 000B4E46 mov edx, [eax+0x26C]
    c.eax = c.eax + 0x264u;  // 000B4E4C add eax, 0x264
    c.ecx = c.ecx - c.ebp;  // 000B4E51 sub ecx, ebp
    c.ecx = uint32_t(int32_t(c.ecx) >> 4u);  // 000B4E53 sar ecx, 0x04
    c.ebx = c.ecx;  // 000B4E56 mov ebx, ecx
    c.ecx = R32(c.eax + 0x10u);  // 000B4E58 mov ecx, [eax+0x10]
    ua = c.ecx; ub = 0x1u;
    c.esi = R32(c.edx + c.ebx * 4);  // 000B4E5E mov esi, [edx+ebx*4]
    if (ua != ub) goto loc_000B4E99;  // 000B4E61 jnz 0x000B4E99
    c.edx = R32(c.eax + 0xCu);  // 000B4E63 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 000B4E66 xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_000B4E8B;  // 000B4E6A jle 0x000B4E8B
    c.edx = 0u;  // 000B4E6C xor edx, edx
    c.edi = c.edi;  // 000B4E6E mov edi, edi
loc_000B4E70:
    c.esi = R32(c.eax + 0x8u);  // 000B4E70 mov esi, [eax+0x08]
    W32(c.esi + c.ecx * 4, c.ecx);  // 000B4E73 mov [esi+ecx*4], ecx
    c.esi = R32(c.eax);  // 000B4E76 mov esi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 000B4E78 mov ebx, [eax+0x04]
    c.esi = c.esi + c.edx;  // 000B4E7B add esi, edx
    W32(c.ebx + c.ecx * 4, c.esi);  // 000B4E7D mov [ebx+ecx*4], esi
    c.esi = R32(c.eax + 0xCu);  // 000B4E80 mov esi, [eax+0x0C]
    c.ecx = c.ecx + 1u;  // 000B4E83 inc ecx
    c.edx = c.edx + 0x10u;  // 000B4E84 add edx, 0x10
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_000B4E70;  // 000B4E89 jl 0x000B4E70
loc_000B4E8B:
    W32(c.eax + 0x10u, 0x0u);  // 000B4E8B mov dword ptr [eax+0x10], 0x00
    c.eax = R32(0x90A87Cu);  // 000B4E92 mov eax, [0x0090A87C]
    goto loc_000B4ED8;  // 000B4E97 jmp 0x000B4ED8
loc_000B4E99:
    c.edx = R32(c.eax + 0x4u);  // 000B4E99 mov edx, [eax+0x04]
    c.ecx = c.ecx - 1u;  // 000B4E9C dec ecx
    W32(c.eax + 0x10u, c.ecx);  // 000B4E9D mov [eax+0x10], ecx
    c.edi = R32(c.edx + c.ecx * 4);  // 000B4EA0 mov edi, [edx+ecx*4]
    c.ecx = c.edi;  // 000B4EA3 mov ecx, edi
    c.ecx = c.ecx - c.ebp;  // 000B4EA5 sub ecx, ebp
    c.ebp = R32(c.edx + c.esi * 4);  // 000B4EA7 mov ebp, [edx+esi*4]
    W32(c.edx + c.esi * 4, c.edi);  // 000B4EAA mov [edx+esi*4], edi
    c.edx = R32(c.eax + 0x10u);  // 000B4EAD mov edx, [eax+0x10]
    c.edi = R32(c.eax + 0x4u);  // 000B4EB0 mov edi, [eax+0x04]
    W32(c.edi + c.edx * 4, c.ebp);  // 000B4EB3 mov [edi+edx*4], ebp
    c.edi = R32(c.eax + 0x10u);  // 000B4EB6 mov edi, [eax+0x10]
    c.edx = R32(c.eax + 0x8u);  // 000B4EB9 mov edx, [eax+0x08]
    W32(c.edx + c.ebx * 4, c.edi);  // 000B4EBC mov [edx+ebx*4], edi
    c.eax = R32(c.eax + 0x8u);  // 000B4EBF mov eax, [eax+0x08]
    c.edi = R32(c.esp + 0x10u);  // 000B4EC2 mov edi, [esp+0x10]
    c.ecx = uint32_t(int32_t(c.ecx) >> 4u);  // 000B4EC6 sar ecx, 0x04
    W32(c.eax + c.ecx * 4, c.esi);  // 000B4EC9 mov [eax+ecx*4], esi
    c.eax = R32(0x90A87Cu);  // 000B4ECC mov eax, [0x0090A87C]
    goto loc_000B4ED8;  // 000B4ED1 jmp 0x000B4ED8
loc_000B4ED3:
    c.edi = c.edi + 1u;  // 000B4ED3 inc edi
    W32(c.esp + 0x10u, c.edi);  // 000B4ED4 mov [esp+0x10], edi
loc_000B4ED8:
    if (int32_t(c.edi) < int32_t(R32(c.eax + 0x274u))) goto loc_000B4E10;  // 000B4EDE jl 0x000B4E10
    c.ebp = Pop(c);  // 000B4EE4 pop ebp
loc_000B4EE5:
    c.ecx = R32(c.eax + 0x288u);  // 000B4EE5 mov ecx, [eax+0x288]
    c.esi = 0u;  // 000B4EEB xor esi, esi
    ua = c.ecx;
    c.edi = Pop(c);  // 000B4EEF pop edi
    if (int32_t(ua) <= 0) goto loc_000B4F36;  // 000B4EF0 jle 0x000B4F36
loc_000B4EF2:
    c.ecx = R32(c.eax + 0x27Cu);  // 000B4EF2 mov ecx, [eax+0x27C]
    c.ecx = R32(c.ecx + c.esi * 4);  // 000B4EF8 mov ecx, [ecx+esi*4]
    c.edx = R32(c.ecx);  // 000B4EFB mov edx, [ecx]
    if (c.edx != 0) {  // 000B4EFF jz 0x000B4F0A
        if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) != 0) goto loc_000B4F1A;  // 000B4F08 jnz 0x000B4F1A
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B4F0A mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B4F2D;  // 000B4F0F jz 0x000B4F2D
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B4F2D;  // 000B4F18 jz 0x000B4F2D
loc_000B4F1A:
    Push(c, c.ecx);  // 000B4F1A push ecx
    c.ecx = c.eax + 0x278u;  // 000B4F1B lea ecx, [eax+0x278]
    CallAt(c, 0x000B6250, 0x000B4F26);  // 000B4F21 call 0x000B6250
    c.eax = R32(0x90A87Cu);  // 000B4F26 mov eax, [0x0090A87C]
    goto loc_000B4F2E;  // 000B4F2B jmp 0x000B4F2E
loc_000B4F2D:
    c.esi = c.esi + 1u;  // 000B4F2D inc esi
loc_000B4F2E:
    if (int32_t(c.esi) < int32_t(R32(c.eax + 0x288u))) goto loc_000B4EF2;  // 000B4F34 jl 0x000B4EF2
loc_000B4F36:
    c.ecx = R32(c.eax + 0x29Cu);  // 000B4F36 mov ecx, [eax+0x29C]
    c.esi = 0u;  // 000B4F3C xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_000B4F86;  // 000B4F40 jle 0x000B4F86
loc_000B4F42:
    c.edx = R32(c.eax + 0x290u);  // 000B4F42 mov edx, [eax+0x290]
    c.ecx = R32(c.edx + c.esi * 4);  // 000B4F48 mov ecx, [edx+esi*4]
    c.edx = R32(c.ecx);  // 000B4F4B mov edx, [ecx]
    if (c.edx != 0) {  // 000B4F4F jz 0x000B4F5A
        if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) != 0) goto loc_000B4F6A;  // 000B4F58 jnz 0x000B4F6A
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B4F5A mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B4F7D;  // 000B4F5F jz 0x000B4F7D
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B4F7D;  // 000B4F68 jz 0x000B4F7D
loc_000B4F6A:
    Push(c, c.ecx);  // 000B4F6A push ecx
    c.ecx = c.eax + 0x28Cu;  // 000B4F6B lea ecx, [eax+0x28C]
    CallAt(c, 0x000B5E80, 0x000B4F76);  // 000B4F71 call 0x000B5E80
    c.eax = R32(0x90A87Cu);  // 000B4F76 mov eax, [0x0090A87C]
    goto loc_000B4F7E;  // 000B4F7B jmp 0x000B4F7E
loc_000B4F7D:
    c.esi = c.esi + 1u;  // 000B4F7D inc esi
loc_000B4F7E:
    if (int32_t(c.esi) < int32_t(R32(c.eax + 0x29Cu))) goto loc_000B4F42;  // 000B4F84 jl 0x000B4F42
loc_000B4F86:
    c.ecx = R32(c.eax + 0x2B0u);  // 000B4F86 mov ecx, [eax+0x2B0]
    c.esi = 0u;  // 000B4F8C xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_000B4FD6;  // 000B4F90 jle 0x000B4FD6
loc_000B4F92:
    c.ecx = R32(c.eax + 0x2A4u);  // 000B4F92 mov ecx, [eax+0x2A4]
    c.ecx = R32(c.ecx + c.esi * 4);  // 000B4F98 mov ecx, [ecx+esi*4]
    c.edx = R32(c.ecx);  // 000B4F9B mov edx, [ecx]
    if (c.edx != 0) {  // 000B4F9F jz 0x000B4FAA
        if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) != 0) goto loc_000B4FBA;  // 000B4FA8 jnz 0x000B4FBA
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B4FAA mov edx, [ecx+0x04]
    if (c.edx == 0) goto loc_000B4FCD;  // 000B4FAF jz 0x000B4FCD
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B4FCD;  // 000B4FB8 jz 0x000B4FCD
loc_000B4FBA:
    Push(c, c.ecx);  // 000B4FBA push ecx
    c.ecx = c.eax + 0x2A0u;  // 000B4FBB lea ecx, [eax+0x2A0]
    CallAt(c, 0x000B5F10, 0x000B4FC6);  // 000B4FC1 call 0x000B5F10
    c.eax = R32(0x90A87Cu);  // 000B4FC6 mov eax, [0x0090A87C]
    goto loc_000B4FCE;  // 000B4FCB jmp 0x000B4FCE
loc_000B4FCD:
    c.esi = c.esi + 1u;  // 000B4FCD inc esi
loc_000B4FCE:
    if (int32_t(c.esi) < int32_t(R32(c.eax + 0x2B0u))) goto loc_000B4F92;  // 000B4FD4 jl 0x000B4F92
loc_000B4FD6:
    c.esi = Pop(c);  // 000B4FD6 pop esi
    c.ecx = c.eax + 0x1D4u;  // 000B4FD7 lea ecx, [eax+0x1D4]
    c.ebx = Pop(c);  // 000B4FDD pop ebx
    c.esp = c.esp + 0x4u;  // 000B4FDE add esp, 0x04
    return Jump(c, 0x000B57A0);  // 000B4FE1 jmp 0x000B57A0
}

// PhysWorld_ResetPool1B0 (000B4FF0): pool 1B0 emptied (a tail jump to CM_Pool1B0_Reset 0xb61b0)
void PhysWorld_ResetPool1B0(X86Context& c) {
    c.ecx = R32(0x90A87Cu);  // 000B4FF0 mov ecx, [0x0090A87C]
    c.ecx = c.ecx + 0x278u;  // 000B4FF6 add ecx, 0x278
    return Jump(c, 0x000B61B0);  // 000B4FFC jmp 0x000B61B0
}

// PhysWorld_RemoveFrozenConstraintsOf (000B5330): (body): every constraint of the pools between body and a body with bit 0x20 of +0x144 removed by its pool's free
void PhysWorld_RemoveFrozenConstraintsOf(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000B5330 push ecx
    c.eax = R32(0x90A87Cu);  // 000B5331 mov eax, [0x0090A87C]
    c.ecx = R32(c.eax + 0x20Cu);  // 000B5336 mov ecx, [eax+0x20C]
    Push(c, c.ebx);  // 000B533C push ebx
    Push(c, c.esi);  // 000B533D push esi
    c.ebx = 0u;  // 000B533E xor ebx, ebx
    ua = c.ecx;
    Push(c, c.edi);  // 000B5342 push edi
    if (int32_t(ua) <= 0) goto loc_000B5395;  // 000B5343 jle 0x000B5395
loc_000B5345:
    c.ecx = R32(c.eax + 0x200u);  // 000B5345 mov ecx, [eax+0x200]
    c.ecx = R32(c.ecx + c.ebx * 4);  // 000B534B mov ecx, [ecx+ebx*4]
    c.edx = R32(c.ecx);  // 000B534E mov edx, [ecx]
    if (c.edx == 0) goto loc_000B538C;  // 000B5352 jz 0x000B538C
    c.esi = R32(c.ecx + 0x4u);  // 000B5354 mov esi, [ecx+0x04]
    if (c.esi == 0) goto loc_000B538C;  // 000B5359 jz 0x000B538C
    c.edi = R32(c.esp + 0x14u);  // 000B535B mov edi, [esp+0x14]
    if (c.edx == c.edi) {  // 000B5361 jnz 0x000B536C
        if ((uint32_t(R8(c.esi + 0x144u)) & 0x20u) != 0) goto loc_000B5379;  // 000B536A jnz 0x000B5379
    }
    if (c.esi != c.edi) goto loc_000B538C;  // 000B536E jnz 0x000B538C
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B538C;  // 000B5377 jz 0x000B538C
loc_000B5379:
    Push(c, c.ecx);  // 000B5379 push ecx
    c.ecx = c.eax + 0x1FCu;  // 000B537A lea ecx, [eax+0x1FC]
    CallAt(c, 0x000B5C00, 0x000B5385);  // 000B5380 call 0x000B5C00
    c.eax = R32(0x90A87Cu);  // 000B5385 mov eax, [0x0090A87C]
    goto loc_000B538D;  // 000B538A jmp 0x000B538D
loc_000B538C:
    c.ebx = c.ebx + 1u;  // 000B538C inc ebx
loc_000B538D:
    if (int32_t(c.ebx) < int32_t(R32(c.eax + 0x20Cu))) goto loc_000B5345;  // 000B5393 jl 0x000B5345
loc_000B5395:
    c.ecx = R32(c.eax + 0x238u);  // 000B5395 mov ecx, [eax+0x238]
    c.ebx = 0u;  // 000B539B xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_000B53F1;  // 000B539F jle 0x000B53F1
loc_000B53A1:
    c.edx = R32(c.eax + 0x22Cu);  // 000B53A1 mov edx, [eax+0x22C]
    c.ecx = R32(c.edx + c.ebx * 4);  // 000B53A7 mov ecx, [edx+ebx*4]
    c.edx = R32(c.ecx);  // 000B53AA mov edx, [ecx]
    if (c.edx == 0) goto loc_000B53E8;  // 000B53AE jz 0x000B53E8
    c.esi = R32(c.ecx + 0x4u);  // 000B53B0 mov esi, [ecx+0x04]
    if (c.esi == 0) goto loc_000B53E8;  // 000B53B5 jz 0x000B53E8
    c.edi = R32(c.esp + 0x14u);  // 000B53B7 mov edi, [esp+0x14]
    if (c.edx == c.edi) {  // 000B53BD jnz 0x000B53C8
        if ((uint32_t(R8(c.esi + 0x144u)) & 0x20u) != 0) goto loc_000B53D5;  // 000B53C6 jnz 0x000B53D5
    }
    if (c.esi != c.edi) goto loc_000B53E8;  // 000B53CA jnz 0x000B53E8
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B53E8;  // 000B53D3 jz 0x000B53E8
loc_000B53D5:
    Push(c, c.ecx);  // 000B53D5 push ecx
    c.ecx = c.eax + 0x228u;  // 000B53D6 lea ecx, [eax+0x228]
    CallAt(c, 0x000B5C90, 0x000B53E1);  // 000B53DC call 0x000B5C90
    c.eax = R32(0x90A87Cu);  // 000B53E1 mov eax, [0x0090A87C]
    goto loc_000B53E9;  // 000B53E6 jmp 0x000B53E9
loc_000B53E8:
    c.ebx = c.ebx + 1u;  // 000B53E8 inc ebx
loc_000B53E9:
    if (int32_t(c.ebx) < int32_t(R32(c.eax + 0x238u))) goto loc_000B53A1;  // 000B53EF jl 0x000B53A1
loc_000B53F1:
    c.ecx = R32(c.eax + 0x24Cu);  // 000B53F1 mov ecx, [eax+0x24C]
    c.ebx = 0u;  // 000B53F7 xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_000B5450;  // 000B53FB jle 0x000B5450
    c.ecx = c.ecx;  // 000B53FD lea ecx, [ecx]
loc_000B5400:
    c.ecx = R32(c.eax + 0x240u);  // 000B5400 mov ecx, [eax+0x240]
    c.ecx = R32(c.ecx + c.ebx * 4);  // 000B5406 mov ecx, [ecx+ebx*4]
    c.edx = R32(c.ecx);  // 000B5409 mov edx, [ecx]
    if (c.edx == 0) goto loc_000B5447;  // 000B540D jz 0x000B5447
    c.esi = R32(c.ecx + 0x4u);  // 000B540F mov esi, [ecx+0x04]
    if (c.esi == 0) goto loc_000B5447;  // 000B5414 jz 0x000B5447
    c.edi = R32(c.esp + 0x14u);  // 000B5416 mov edi, [esp+0x14]
    if (c.edx == c.edi) {  // 000B541C jnz 0x000B5427
        if ((uint32_t(R8(c.esi + 0x144u)) & 0x20u) != 0) goto loc_000B5434;  // 000B5425 jnz 0x000B5434
    }
    if (c.esi != c.edi) goto loc_000B5447;  // 000B5429 jnz 0x000B5447
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B5447;  // 000B5432 jz 0x000B5447
loc_000B5434:
    Push(c, c.ecx);  // 000B5434 push ecx
    c.ecx = c.eax + 0x23Cu;  // 000B5435 lea ecx, [eax+0x23C]
    CallAt(c, 0x000B5D10, 0x000B5440);  // 000B543B call 0x000B5D10
    c.eax = R32(0x90A87Cu);  // 000B5440 mov eax, [0x0090A87C]
    goto loc_000B5448;  // 000B5445 jmp 0x000B5448
loc_000B5447:
    c.ebx = c.ebx + 1u;  // 000B5447 inc ebx
loc_000B5448:
    if (int32_t(c.ebx) < int32_t(R32(c.eax + 0x24Cu))) goto loc_000B5400;  // 000B544E jl 0x000B5400
loc_000B5450:
    c.ecx = R32(c.eax + 0x260u);  // 000B5450 mov ecx, [eax+0x260]
    c.ebx = 0u;  // 000B5456 xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_000B54B0;  // 000B545A jle 0x000B54B0
    c.esp = c.esp;  // 000B545C lea esp, [esp]
loc_000B5460:
    c.edx = R32(c.eax + 0x254u);  // 000B5460 mov edx, [eax+0x254]
    c.ecx = R32(c.edx + c.ebx * 4);  // 000B5466 mov ecx, [edx+ebx*4]
    c.edx = R32(c.ecx);  // 000B5469 mov edx, [ecx]
    if (c.edx == 0) goto loc_000B54A7;  // 000B546D jz 0x000B54A7
    c.esi = R32(c.ecx + 0x4u);  // 000B546F mov esi, [ecx+0x04]
    if (c.esi == 0) goto loc_000B54A7;  // 000B5474 jz 0x000B54A7
    c.edi = R32(c.esp + 0x14u);  // 000B5476 mov edi, [esp+0x14]
    if (c.edx == c.edi) {  // 000B547C jnz 0x000B5487
        if ((uint32_t(R8(c.esi + 0x144u)) & 0x20u) != 0) goto loc_000B5494;  // 000B5485 jnz 0x000B5494
    }
    if (c.esi != c.edi) goto loc_000B54A7;  // 000B5489 jnz 0x000B54A7
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B54A7;  // 000B5492 jz 0x000B54A7
loc_000B5494:
    Push(c, c.ecx);  // 000B5494 push ecx
    c.ecx = c.eax + 0x250u;  // 000B5495 lea ecx, [eax+0x250]
    CallAt(c, 0x000B5DA0, 0x000B54A0);  // 000B549B call 0x000B5DA0
    c.eax = R32(0x90A87Cu);  // 000B54A0 mov eax, [0x0090A87C]
    goto loc_000B54A8;  // 000B54A5 jmp 0x000B54A8
loc_000B54A7:
    c.ebx = c.ebx + 1u;  // 000B54A7 inc ebx
loc_000B54A8:
    if (int32_t(c.ebx) < int32_t(R32(c.eax + 0x260u))) goto loc_000B5460;  // 000B54AE jl 0x000B5460
loc_000B54B0:
    c.ecx = R32(c.eax + 0x274u);  // 000B54B0 mov ecx, [eax+0x274]
    c.edi = 0u;  // 000B54B6 xor edi, edi
    ua = c.ecx;
    W32(c.esp + 0xCu, c.edi);  // 000B54BA mov [esp+0x0C], edi
    if (int32_t(ua) <= 0) goto loc_000B55AC;  // 000B54BE jle 0x000B55AC
    Push(c, c.ebp);  // 000B54C4 push ebp
loc_000B54C5:
    c.ecx = R32(c.eax + 0x268u);  // 000B54C5 mov ecx, [eax+0x268]
    c.ecx = R32(c.ecx + c.edi * 4);  // 000B54CB mov ecx, [ecx+edi*4]
    c.edx = R32(c.ecx);  // 000B54CE mov edx, [ecx]
    if (c.edx == 0) goto loc_000B559A;  // 000B54D2 jz 0x000B559A
    c.esi = R32(c.ecx + 0x4u);  // 000B54D8 mov esi, [ecx+0x04]
    if (c.esi == 0) goto loc_000B559A;  // 000B54DD jz 0x000B559A
    c.ebx = R32(c.esp + 0x18u);  // 000B54E3 mov ebx, [esp+0x18]
    if (c.edx == c.ebx) {  // 000B54E9 jnz 0x000B54F4
        if ((uint32_t(R8(c.esi + 0x144u)) & 0x20u) != 0) goto loc_000B5509;  // 000B54F2 jnz 0x000B5509
    }
    if (c.esi != c.ebx) goto loc_000B559A;  // 000B54F6 jnz 0x000B559A
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B559A;  // 000B5503 jz 0x000B559A
loc_000B5509:
    c.ebp = R32(c.eax + 0x264u);  // 000B5509 mov ebp, [eax+0x264]
    c.edx = R32(c.eax + 0x26Cu);  // 000B550F mov edx, [eax+0x26C]
    c.eax = c.eax + 0x264u;  // 000B5515 add eax, 0x264
    c.ecx = c.ecx - c.ebp;  // 000B551A sub ecx, ebp
    c.ecx = uint32_t(int32_t(c.ecx) >> 4u);  // 000B551C sar ecx, 0x04
    c.ebx = c.ecx;  // 000B551F mov ebx, ecx
    c.ecx = R32(c.eax + 0x10u);  // 000B5521 mov ecx, [eax+0x10]
    ua = c.ecx; ub = 0x1u;
    c.esi = R32(c.edx + c.ebx * 4);  // 000B5527 mov esi, [edx+ebx*4]
    if (ua != ub) goto loc_000B5560;  // 000B552A jnz 0x000B5560
    c.edx = R32(c.eax + 0xCu);  // 000B552C mov edx, [eax+0x0C]
    c.ecx = 0u;  // 000B552F xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_000B5552;  // 000B5533 jle 0x000B5552
    c.edx = 0u;  // 000B5535 xor edx, edx
loc_000B5537:
    c.esi = R32(c.eax + 0x8u);  // 000B5537 mov esi, [eax+0x08]
    W32(c.esi + c.ecx * 4, c.ecx);  // 000B553A mov [esi+ecx*4], ecx
    c.esi = R32(c.eax);  // 000B553D mov esi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 000B553F mov ebx, [eax+0x04]
    c.esi = c.esi + c.edx;  // 000B5542 add esi, edx
    W32(c.ebx + c.ecx * 4, c.esi);  // 000B5544 mov [ebx+ecx*4], esi
    c.esi = R32(c.eax + 0xCu);  // 000B5547 mov esi, [eax+0x0C]
    c.ecx = c.ecx + 1u;  // 000B554A inc ecx
    c.edx = c.edx + 0x10u;  // 000B554B add edx, 0x10
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_000B5537;  // 000B5550 jl 0x000B5537
loc_000B5552:
    W32(c.eax + 0x10u, 0x0u);  // 000B5552 mov dword ptr [eax+0x10], 0x00
    c.eax = R32(0x90A87Cu);  // 000B5559 mov eax, [0x0090A87C]
    goto loc_000B559F;  // 000B555E jmp 0x000B559F
loc_000B5560:
    c.edx = R32(c.eax + 0x4u);  // 000B5560 mov edx, [eax+0x04]
    c.ecx = c.ecx - 1u;  // 000B5563 dec ecx
    W32(c.eax + 0x10u, c.ecx);  // 000B5564 mov [eax+0x10], ecx
    c.edi = R32(c.edx + c.ecx * 4);  // 000B5567 mov edi, [edx+ecx*4]
    c.ecx = c.edi;  // 000B556A mov ecx, edi
    c.ecx = c.ecx - c.ebp;  // 000B556C sub ecx, ebp
    c.ebp = R32(c.edx + c.esi * 4);  // 000B556E mov ebp, [edx+esi*4]
    W32(c.edx + c.esi * 4, c.edi);  // 000B5571 mov [edx+esi*4], edi
    c.edx = R32(c.eax + 0x10u);  // 000B5574 mov edx, [eax+0x10]
    c.edi = R32(c.eax + 0x4u);  // 000B5577 mov edi, [eax+0x04]
    W32(c.edi + c.edx * 4, c.ebp);  // 000B557A mov [edi+edx*4], ebp
    c.edi = R32(c.eax + 0x10u);  // 000B557D mov edi, [eax+0x10]
    c.edx = R32(c.eax + 0x8u);  // 000B5580 mov edx, [eax+0x08]
    W32(c.edx + c.ebx * 4, c.edi);  // 000B5583 mov [edx+ebx*4], edi
    c.eax = R32(c.eax + 0x8u);  // 000B5586 mov eax, [eax+0x08]
    c.edi = R32(c.esp + 0x10u);  // 000B5589 mov edi, [esp+0x10]
    c.ecx = uint32_t(int32_t(c.ecx) >> 4u);  // 000B558D sar ecx, 0x04
    W32(c.eax + c.ecx * 4, c.esi);  // 000B5590 mov [eax+ecx*4], esi
    c.eax = R32(0x90A87Cu);  // 000B5593 mov eax, [0x0090A87C]
    goto loc_000B559F;  // 000B5598 jmp 0x000B559F
loc_000B559A:
    c.edi = c.edi + 1u;  // 000B559A inc edi
    W32(c.esp + 0x10u, c.edi);  // 000B559B mov [esp+0x10], edi
loc_000B559F:
    if (int32_t(c.edi) < int32_t(R32(c.eax + 0x274u))) goto loc_000B54C5;  // 000B55A5 jl 0x000B54C5
    c.ebp = Pop(c);  // 000B55AB pop ebp
loc_000B55AC:
    c.ecx = R32(c.eax + 0x288u);  // 000B55AC mov ecx, [eax+0x288]
    c.ebx = 0u;  // 000B55B2 xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_000B5610;  // 000B55B6 jle 0x000B5610
    goto loc_000B55C0;  // 000B55B8 jmp 0x000B55C0
loc_000B55C0:
    c.ecx = R32(c.eax + 0x27Cu);  // 000B55C0 mov ecx, [eax+0x27C]
    c.ecx = R32(c.ecx + c.ebx * 4);  // 000B55C6 mov ecx, [ecx+ebx*4]
    c.edx = R32(c.ecx);  // 000B55C9 mov edx, [ecx]
    if (c.edx == 0) goto loc_000B5607;  // 000B55CD jz 0x000B5607
    c.esi = R32(c.ecx + 0x4u);  // 000B55CF mov esi, [ecx+0x04]
    if (c.esi == 0) goto loc_000B5607;  // 000B55D4 jz 0x000B5607
    c.edi = R32(c.esp + 0x14u);  // 000B55D6 mov edi, [esp+0x14]
    if (c.edx == c.edi) {  // 000B55DC jnz 0x000B55E7
        if ((uint32_t(R8(c.esi + 0x144u)) & 0x20u) != 0) goto loc_000B55F4;  // 000B55E5 jnz 0x000B55F4
    }
    if (c.esi != c.edi) goto loc_000B5607;  // 000B55E9 jnz 0x000B5607
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B5607;  // 000B55F2 jz 0x000B5607
loc_000B55F4:
    Push(c, c.ecx);  // 000B55F4 push ecx
    c.ecx = c.eax + 0x278u;  // 000B55F5 lea ecx, [eax+0x278]
    CallAt(c, 0x000B6250, 0x000B5600);  // 000B55FB call 0x000B6250
    c.eax = R32(0x90A87Cu);  // 000B5600 mov eax, [0x0090A87C]
    goto loc_000B5608;  // 000B5605 jmp 0x000B5608
loc_000B5607:
    c.ebx = c.ebx + 1u;  // 000B5607 inc ebx
loc_000B5608:
    if (int32_t(c.ebx) < int32_t(R32(c.eax + 0x288u))) goto loc_000B55C0;  // 000B560E jl 0x000B55C0
loc_000B5610:
    c.ecx = R32(c.eax + 0x29Cu);  // 000B5610 mov ecx, [eax+0x29C]
    c.ebx = 0u;  // 000B5616 xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_000B5670;  // 000B561A jle 0x000B5670
    c.esp = c.esp;  // 000B561C lea esp, [esp]
loc_000B5620:
    c.edx = R32(c.eax + 0x290u);  // 000B5620 mov edx, [eax+0x290]
    c.ecx = R32(c.edx + c.ebx * 4);  // 000B5626 mov ecx, [edx+ebx*4]
    c.edx = R32(c.ecx);  // 000B5629 mov edx, [ecx]
    if (c.edx == 0) goto loc_000B5667;  // 000B562D jz 0x000B5667
    c.esi = R32(c.ecx + 0x4u);  // 000B562F mov esi, [ecx+0x04]
    if (c.esi == 0) goto loc_000B5667;  // 000B5634 jz 0x000B5667
    c.edi = R32(c.esp + 0x14u);  // 000B5636 mov edi, [esp+0x14]
    if (c.edx == c.edi) {  // 000B563C jnz 0x000B5647
        if ((uint32_t(R8(c.esi + 0x144u)) & 0x20u) != 0) goto loc_000B5654;  // 000B5645 jnz 0x000B5654
    }
    if (c.esi != c.edi) goto loc_000B5667;  // 000B5649 jnz 0x000B5667
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B5667;  // 000B5652 jz 0x000B5667
loc_000B5654:
    Push(c, c.ecx);  // 000B5654 push ecx
    c.ecx = c.eax + 0x28Cu;  // 000B5655 lea ecx, [eax+0x28C]
    CallAt(c, 0x000B5E80, 0x000B5660);  // 000B565B call 0x000B5E80
    c.eax = R32(0x90A87Cu);  // 000B5660 mov eax, [0x0090A87C]
    goto loc_000B5668;  // 000B5665 jmp 0x000B5668
loc_000B5667:
    c.ebx = c.ebx + 1u;  // 000B5667 inc ebx
loc_000B5668:
    if (int32_t(c.ebx) < int32_t(R32(c.eax + 0x29Cu))) goto loc_000B5620;  // 000B566E jl 0x000B5620
loc_000B5670:
    c.ecx = R32(c.eax + 0x2B0u);  // 000B5670 mov ecx, [eax+0x2B0]
    c.ebx = 0u;  // 000B5676 xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_000B56D0;  // 000B567A jle 0x000B56D0
    c.esp = c.esp;  // 000B567C lea esp, [esp]
loc_000B5680:
    c.ecx = R32(c.eax + 0x2A4u);  // 000B5680 mov ecx, [eax+0x2A4]
    c.ecx = R32(c.ecx + c.ebx * 4);  // 000B5686 mov ecx, [ecx+ebx*4]
    c.edx = R32(c.ecx);  // 000B5689 mov edx, [ecx]
    if (c.edx == 0) goto loc_000B56C7;  // 000B568D jz 0x000B56C7
    c.esi = R32(c.ecx + 0x4u);  // 000B568F mov esi, [ecx+0x04]
    if (c.esi == 0) goto loc_000B56C7;  // 000B5694 jz 0x000B56C7
    c.edi = R32(c.esp + 0x14u);  // 000B5696 mov edi, [esp+0x14]
    if (c.edx == c.edi) {  // 000B569C jnz 0x000B56A7
        if ((uint32_t(R8(c.esi + 0x144u)) & 0x20u) != 0) goto loc_000B56B4;  // 000B56A5 jnz 0x000B56B4
    }
    if (c.esi != c.edi) goto loc_000B56C7;  // 000B56A9 jnz 0x000B56C7
    if ((uint32_t(R8(c.edx + 0x144u)) & 0x20u) == 0) goto loc_000B56C7;  // 000B56B2 jz 0x000B56C7
loc_000B56B4:
    Push(c, c.ecx);  // 000B56B4 push ecx
    c.ecx = c.eax + 0x2A0u;  // 000B56B5 lea ecx, [eax+0x2A0]
    CallAt(c, 0x000B5F10, 0x000B56C0);  // 000B56BB call 0x000B5F10
    c.eax = R32(0x90A87Cu);  // 000B56C0 mov eax, [0x0090A87C]
    goto loc_000B56C8;  // 000B56C5 jmp 0x000B56C8
loc_000B56C7:
    c.ebx = c.ebx + 1u;  // 000B56C7 inc ebx
loc_000B56C8:
    if (int32_t(c.ebx) < int32_t(R32(c.eax + 0x2B0u))) goto loc_000B5680;  // 000B56CE jl 0x000B5680
loc_000B56D0:
    c.edi = Pop(c);  // 000B56D0 pop edi
    c.esi = Pop(c);  // 000B56D1 pop esi
    c.ebx = Pop(c);  // 000B56D2 pop ebx
    c.ecx = Pop(c);  // 000B56D3 pop ecx
    return Ret(c);  // 000B56D4 ret
}

// PhysConstraintF0_Init (000B5740): this in ecx: the body-pair slots +0xa4, +0xac, +0xb4, +0xbc, +0xcc, +0xd4, +0xdc and +0xe4 set to -1 (+0xc4 left); returns this
void PhysConstraintF0_Init(X86Context& c) {
    c.eax = c.ecx;  // 000B5740 mov eax, ecx
    W32(c.eax + 0xA4u, 0xFFFFFFFFu);  // 000B5742 mov dword ptr [eax+0xA4], 0xFFFFFFFF
    c.edx = c.eax + 0xA4u;  // 000B574C lea edx, [eax+0xA4]
    W32(c.edx + 0x8u, 0xFFFFFFFFu);  // 000B5752 mov dword ptr [edx+0x08], 0xFFFFFFFF
    c.edx = c.edx + 0x8u;  // 000B5759 add edx, 0x08
    W32(c.edx + 0x8u, 0xFFFFFFFFu);  // 000B575C mov dword ptr [edx+0x08], 0xFFFFFFFF
    c.edx = c.edx + 0x8u;  // 000B5763 add edx, 0x08
    W32(c.edx + 0x8u, 0xFFFFFFFFu);  // 000B5766 mov dword ptr [edx+0x08], 0xFFFFFFFF
    c.edx = c.edx + 0x8u;  // 000B576D add edx, 0x08
    c.edx = c.edx + 0x8u;  // 000B5770 add edx, 0x08
    W32(c.edx, 0xFFFFFFFFu);  // 000B5773 mov dword ptr [edx], 0xFFFFFFFF
    c.edx = c.edx + 0x8u;  // 000B5779 add edx, 0x08
    W32(c.edx, 0xFFFFFFFFu);  // 000B577C mov dword ptr [edx], 0xFFFFFFFF
    c.edx = c.edx + 0x8u;  // 000B5782 add edx, 0x08
    W32(c.edx, 0xFFFFFFFFu);  // 000B5785 mov dword ptr [edx], 0xFFFFFFFF
    W32(c.edx + 0x8u, 0xFFFFFFFFu);  // 000B578B mov dword ptr [edx+0x08], 0xFFFFFFFF
    return Ret(c);  // 000B5792 ret
}

// PhysConstraintPool10_Free (000B5E20): (item), this in ecx (the pool: +0 items of 16 bytes, +4 used slots, +8 item to slot, +0x10 count): the item's slot given the last used one, or the pool reset (CM_Pool10_Reset 0xb5940) when it held one (ret 4)
void PhysConstraintPool10_Free(X86Context& c) {
    c.eax = R32(c.ecx + 0x8u);  // 000B5E20 mov eax, [ecx+0x08]
    Push(c, c.ebp);  // 000B5E23 push ebp
    c.ebp = R32(c.ecx);  // 000B5E24 mov ebp, [ecx]
    Push(c, c.esi);  // 000B5E26 push esi
    c.esi = R32(c.esp + 0xCu);  // 000B5E27 mov esi, [esp+0x0C]
    c.esi = c.esi - c.ebp;  // 000B5E2B sub esi, ebp
    c.esi = uint32_t(int32_t(c.esi) >> 4u);  // 000B5E2D sar esi, 0x04
    Push(c, c.edi);  // 000B5E30 push edi
    c.edi = R32(c.eax + c.esi * 4);  // 000B5E31 mov edi, [eax+esi*4]
    c.eax = R32(c.ecx + 0x10u);  // 000B5E34 mov eax, [ecx+0x10]
    if (c.eax == 0x1u) {  // 000B5E3A jnz 0x000B5E47
        CallAt(c, 0x000B5940, 0x000B5E41);  // 000B5E3C call 0x000B5940
        c.edi = Pop(c);  // 000B5E41 pop edi
        c.esi = Pop(c);  // 000B5E42 pop esi
        c.ebp = Pop(c);  // 000B5E43 pop ebp
        return Ret(c, 0x4);  // 000B5E44 ret 0x04
    }
    c.edx = R32(c.ecx + 0x4u);  // 000B5E47 mov edx, [ecx+0x04]
    Push(c, c.ebx);  // 000B5E4A push ebx
    c.eax = c.eax - 1u;  // 000B5E4B dec eax
    W32(c.ecx + 0x10u, c.eax);  // 000B5E4C mov [ecx+0x10], eax
    c.ebx = R32(c.edx + c.eax * 4);  // 000B5E4F mov ebx, [edx+eax*4]
    c.eax = c.ebx;  // 000B5E52 mov eax, ebx
    c.eax = c.eax - c.ebp;  // 000B5E54 sub eax, ebp
    c.ebp = R32(c.edx + c.edi * 4);  // 000B5E56 mov ebp, [edx+edi*4]
    W32(c.edx + c.edi * 4, c.ebx);  // 000B5E59 mov [edx+edi*4], ebx
    c.edx = R32(c.ecx + 0x10u);  // 000B5E5C mov edx, [ecx+0x10]
    c.ebx = R32(c.ecx + 0x4u);  // 000B5E5F mov ebx, [ecx+0x04]
    W32(c.ebx + c.edx * 4, c.ebp);  // 000B5E62 mov [ebx+edx*4], ebp
    c.ebx = R32(c.ecx + 0x10u);  // 000B5E65 mov ebx, [ecx+0x10]
    c.edx = R32(c.ecx + 0x8u);  // 000B5E68 mov edx, [ecx+0x08]
    W32(c.edx + c.esi * 4, c.ebx);  // 000B5E6B mov [edx+esi*4], ebx
    c.ecx = R32(c.ecx + 0x8u);  // 000B5E6E mov ecx, [ecx+0x08]
    c.ebx = Pop(c);  // 000B5E71 pop ebx
    c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 000B5E72 sar eax, 0x04
    W32(c.ecx + c.eax * 4, c.edi);  // 000B5E75 mov [ecx+eax*4], edi
    c.edi = Pop(c);  // 000B5E78 pop edi
    c.esi = Pop(c);  // 000B5E79 pop esi
    c.ebp = Pop(c);  // 000B5E7A pop ebp
    return Ret(c, 0x4);  // 000B5E7B ret 0x04
}

// PhysConstraintPoolD0_Alloc (000B61F0): (pool, unused, a, b): the next free D0 constraint taken, its pair slots +0xac, +0xb4 and +0xbc set to -1 and given bodies a and b; returns it (when the pool is full the game writes a and b through a null pointer)
void PhysConstraintPoolD0_Alloc(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 000B61F0 mov eax, [esp+0x04]
    c.edx = R32(c.eax + 0x10u);  // 000B61F4 mov edx, [eax+0x10]
    if (int32_t(c.edx) >= int32_t(R32(c.eax + 0xCu))) {  // 000B61FA jl 0x000B620C
        c.edx = R32(c.esp + 0xCu);  // 000B61FC mov edx, [esp+0x0C]
        c.ecx = R32(c.esp + 0x10u);  // 000B6200 mov ecx, [esp+0x10]
        c.eax = 0u;  // 000B6204 xor eax, eax
        W32(c.eax, c.edx);  // 000B6206 mov [eax], edx
        W32(c.eax + 0x4u, c.ecx);  // 000B6208 mov [eax+0x04], ecx
        return Ret(c);  // 000B620B ret
    }
    c.ecx = R32(c.eax + 0x4u);  // 000B620C mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + c.edx * 4);  // 000B620F mov ecx, [ecx+edx*4]
    c.edx = c.edx + 1u;  // 000B6212 inc edx
    ua = c.ecx;
    W32(c.eax + 0x10u, c.edx);  // 000B6215 mov [eax+0x10], edx
    if (ua != 0) {  // 000B6218 jz 0x000B6236
        c.eax = c.ecx + 0xACu;  // 000B621A lea eax, [ecx+0xAC]
        W32(c.eax, 0xFFFFFFFFu);  // 000B6220 mov dword ptr [eax], 0xFFFFFFFF
        c.eax = c.eax + 0x8u;  // 000B6226 add eax, 0x08
        W32(c.eax, 0xFFFFFFFFu);  // 000B6229 mov dword ptr [eax], 0xFFFFFFFF
        W32(c.eax + 0x8u, 0xFFFFFFFFu);  // 000B622F mov dword ptr [eax+0x08], 0xFFFFFFFF
    }
    c.edx = R32(c.esp + 0xCu);  // 000B6236 mov edx, [esp+0x0C]
    c.eax = c.ecx;  // 000B623A mov eax, ecx
    c.ecx = R32(c.esp + 0x10u);  // 000B623C mov ecx, [esp+0x10]
    W32(c.eax, c.edx);  // 000B6240 mov [eax], edx
    W32(c.eax + 0x4u, c.ecx);  // 000B6242 mov [eax+0x04], ecx
    return Ret(c);  // 000B6245 ret
}

// PhysConstraint_SetLimits (000B6390): (lo, hi), this in ecx: the limits +0x80 and +0x84 set and the limit mode (+0xa0) 0 (ret 8)
void PhysConstraint_SetLimits(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000B6390 movss xmm0, dword ptr [esp+0x04]
    W32(c.ecx + 0x80u, c.xmm[0].u[0]);  // 000B6396 movss [ecx+0x80], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 000B639E movss xmm0, dword ptr [esp+0x08]
    W32(c.ecx + 0x84u, c.xmm[0].u[0]);  // 000B63A4 movss [ecx+0x84], xmm0
    W32(c.ecx + 0xA0u, 0x0u);  // 000B63AC mov dword ptr [ecx+0xA0], 0x00
    return Ret(c, 0x8);  // 000B63B6 ret 0x08
}

// PhysConstraint_SetLimit (000B63C0): (value), this in ecx: the single limit +0x88 set and the limit mode (+0xa0) 1 (ret 4)
void PhysConstraint_SetLimit(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000B63C0 movss xmm0, dword ptr [esp+0x04]
    W32(c.ecx + 0x88u, c.xmm[0].u[0]);  // 000B63C6 movss [ecx+0x88], xmm0
    W32(c.ecx + 0xA0u, 0x1u);  // 000B63CE mov dword ptr [ecx+0xA0], 0x01
    return Ret(c, 0x4);  // 000B63D8 ret 0x04
}

// PhysConstraint_ClearState (000B63E0): this in ecx: bit 0 of +0xa4 cleared and +4 zeroed
void PhysConstraint_ClearState(X86Context& c) {
    W32(c.ecx + 0xA4u, R32(c.ecx + 0xA4u) & 0xFFFFFFFEu);  // 000B63E0 and dword ptr [ecx+0xA4], 0xFFFFFFFE
    W32(c.ecx + 0x4u, 0x0u);  // 000B63E7 mov dword ptr [ecx+0x04], 0x00
    return Ret(c);  // 000B63EE ret
}

// PhysJoint_SetAngle (000B74D0): (angle), this in ecx: its cosine and sine stored at +0x10 and +0x14 (x87, ret 4)
void PhysJoint_SetAngle(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 000B74D0 fld [esp+0x04]
    { ST_a2_r16(c, 0) = std::cos(ST_a2_r16(c, 0)); c.fsw &= ~0x400; }  // 000B74D4 fcos
    FstpF_a2_r16(c, c.ecx + 0x10u);  // 000B74D6 fstp [ecx+0x10]
    x87_push(c, double(F(c.esp + 0x4u)));  // 000B74D9 fld [esp+0x04]
    { ST_a2_r16(c, 0) = std::sin(ST_a2_r16(c, 0)); c.fsw &= ~0x400; }  // 000B74DD fsin
    FstpF_a2_r16(c, c.ecx + 0x14u);  // 000B74DF fstp [ecx+0x14]
    return Ret(c, 0x4);  // 000B74E2 ret 0x04
}
}  // namespace
}  // namespace decomp

DECOMP_FUNC(000B5010) { decomp::PhysWorld_RemoveBodyConstraints(ctx); }
DECOMP_FUNC(000B26C0) { decomp::Phys_SphereShapeContact(ctx); }
DECOMP_FUNC(000BE390) { decomp::PhysWorld_Substep(ctx); }
DECOMP_FUNC(000B3010) { decomp::PhysRagdoll_InitLaunch(ctx); }
DECOMP_FUNC(000B30E0) { decomp::PhysRagdoll_FindBodyIndex(ctx); }
DECOMP_FUNC(000B3170) { decomp::PhysRagdoll_LinkBodies(ctx); }
DECOMP_FUNC(000B32C0) { decomp::PhysRagdoll_GetBodyField134(ctx); }
DECOMP_FUNC(000B32E0) { decomp::PhysRagdoll_SetBodyField134(ctx); }
DECOMP_FUNC(000B3460) { decomp::PhysRagdoll_FindAttachedByOwner(ctx); }
DECOMP_FUNC(000B3D00) { decomp::PhysRagdoll_SetBodiesFlag1(ctx); }
DECOMP_FUNC(000B3D30) { decomp::PhysRagdoll_ClearBodiesFlag1(ctx); }
DECOMP_FUNC(000B3D60) { decomp::PhysRagdoll_SetBodiesField13C(ctx); }
DECOMP_FUNC(000B3D90) { decomp::PhysRagdoll_SetBodiesField140(ctx); }
DECOMP_FUNC(000B4040) { decomp::CM_World_SetFloat10(ctx); }
DECOMP_FUNC(000B4060) { decomp::CM_World_GetFloat10(ctx); }
DECOMP_FUNC(000B40A0) { decomp::CM_GetTraceStart(ctx); }
DECOMP_FUNC(000B4100) { decomp::CM_GetTraceEnd(ctx); }
DECOMP_FUNC(000B4150) { decomp::CM_QuadTree_GetFloat2C(ctx); }
DECOMP_FUNC(000B41B0) { decomp::PhysWorld_SetStepHooks(ctx); }
DECOMP_FUNC(000B41D0) { decomp::PhysWorld_GetBodyCapacity(ctx); }
DECOMP_FUNC(000B41E0) { decomp::PhysWorld_GetObject1c0Capacity(ctx); }
DECOMP_FUNC(000B41F0) { decomp::PhysWorld_GetPool30Capacity(ctx); }
DECOMP_FUNC(000B4200) { decomp::PhysWorld_GetPool50Capacity(ctx); }
DECOMP_FUNC(000B4210) { decomp::PhysWorld_GetPoolF0Capacity(ctx); }
DECOMP_FUNC(000B4220) { decomp::PhysWorld_GetPool60Capacity(ctx); }
DECOMP_FUNC(000B4230) { decomp::PhysWorld_GetPool10Capacity(ctx); }
DECOMP_FUNC(000B4240) { decomp::PhysWorld_GetPool1B0Capacity(ctx); }
DECOMP_FUNC(000B4250) { decomp::PhysWorld_GetPoolE0Capacity(ctx); }
DECOMP_FUNC(000B4260) { decomp::PhysWorld_GetPoolD0Capacity(ctx); }
DECOMP_FUNC(000B4270) { decomp::PhysWorld_GetBodiesFree(ctx); }
DECOMP_FUNC(000B4290) { decomp::PhysWorld_GetObjects1c0Free(ctx); }
DECOMP_FUNC(000B42B0) { decomp::PhysWorld_GetPool30Free(ctx); }
DECOMP_FUNC(000B42D0) { decomp::PhysWorld_GetPool50Free(ctx); }
DECOMP_FUNC(000B42F0) { decomp::PhysWorld_GetPoolF0Free(ctx); }
DECOMP_FUNC(000B4310) { decomp::PhysWorld_GetPool60Free(ctx); }
DECOMP_FUNC(000B4330) { decomp::PhysWorld_GetPool10Free(ctx); }
DECOMP_FUNC(000B4350) { decomp::PhysWorld_GetPool1B0Free(ctx); }
DECOMP_FUNC(000B4370) { decomp::PhysWorld_GetPoolE0Free(ctx); }
DECOMP_FUNC(000B4390) { decomp::PhysWorld_GetPoolD0Free(ctx); }
DECOMP_FUNC(000B43B0) { decomp::PhysWorld_GetBodiesUsed(ctx); }
DECOMP_FUNC(000B43C0) { decomp::PhysWorld_GetObjects1c0Used(ctx); }
DECOMP_FUNC(000B43D0) { decomp::PhysWorld_GetPool30Used(ctx); }
DECOMP_FUNC(000B43E0) { decomp::PhysWorld_GetPool50Used(ctx); }
DECOMP_FUNC(000B43F0) { decomp::PhysWorld_GetPoolF0Used(ctx); }
DECOMP_FUNC(000B4400) { decomp::PhysWorld_GetPool60Used(ctx); }
DECOMP_FUNC(000B4410) { decomp::PhysWorld_GetPool10Used(ctx); }
DECOMP_FUNC(000B4420) { decomp::PhysWorld_GetPool1B0Used(ctx); }
DECOMP_FUNC(000B4430) { decomp::PhysWorld_GetPoolE0Used(ctx); }
DECOMP_FUNC(000B4440) { decomp::PhysWorld_GetPoolD0Used(ctx); }
DECOMP_FUNC(000B44E0) { decomp::PhysWorld_CountBodyLinks(ctx); }
DECOMP_FUNC(000B4810) { decomp::PhysWorld_AllocConstraintF0(ctx); }
DECOMP_FUNC(000B48F0) { decomp::PhysWorld_FreeConstraint30(ctx); }
DECOMP_FUNC(000B4910) { decomp::PhysWorld_FreeConstraint50(ctx); }
DECOMP_FUNC(000B4930) { decomp::PhysWorld_FreeConstraintF0(ctx); }
DECOMP_FUNC(000B4950) { decomp::PhysWorld_FreeConstraint60(ctx); }
DECOMP_FUNC(000B4970) { decomp::PhysWorld_FreeLink10(ctx); }
DECOMP_FUNC(000B4990) { decomp::PhysWorld_FreeConstraintE0(ctx); }
DECOMP_FUNC(000B49D0) { decomp::PhysWorld_ResetPool30(ctx); }
DECOMP_FUNC(000B49F0) { decomp::PhysWorld_ResetPool50(ctx); }
DECOMP_FUNC(000B4A10) { decomp::PhysWorld_ResetPoolF0(ctx); }
DECOMP_FUNC(000B4A30) { decomp::PhysWorld_ResetPool60(ctx); }
DECOMP_FUNC(000B4A50) { decomp::PhysWorld_ResetPool10(ctx); }
DECOMP_FUNC(000B4A70) { decomp::PhysWorld_ResetPoolE0(ctx); }
DECOMP_FUNC(000B4A90) { decomp::PhysWorld_ResetPoolD0(ctx); }
DECOMP_FUNC(000B4AB0) { decomp::PhysWorld_FreeUnownedObjects1c0(ctx); }
DECOMP_FUNC(000B4B90) { decomp::PhysWorld_AllocConstraintD0(ctx); }
DECOMP_FUNC(000B4BF0) { decomp::PhysWorld_FreeConstraint1B0(ctx); }
DECOMP_FUNC(000B4C10) { decomp::PhysWorld_ResetAllPools(ctx); }
DECOMP_FUNC(000B4CB0) { decomp::PhysWorld_RemoveFrozenConstraints(ctx); }
DECOMP_FUNC(000B4FF0) { decomp::PhysWorld_ResetPool1B0(ctx); }
DECOMP_FUNC(000B5330) { decomp::PhysWorld_RemoveFrozenConstraintsOf(ctx); }
DECOMP_FUNC(000B5740) { decomp::PhysConstraintF0_Init(ctx); }
DECOMP_FUNC(000B5E20) { decomp::PhysConstraintPool10_Free(ctx); }
DECOMP_FUNC(000B61F0) { decomp::PhysConstraintPoolD0_Alloc(ctx); }
DECOMP_FUNC(000B6390) { decomp::PhysConstraint_SetLimits(ctx); }
DECOMP_FUNC(000B63C0) { decomp::PhysConstraint_SetLimit(ctx); }
DECOMP_FUNC(000B63E0) { decomp::PhysConstraint_ClearState(ctx); }
DECOMP_FUNC(000B74D0) { decomp::PhysJoint_SetAngle(ctx); }
