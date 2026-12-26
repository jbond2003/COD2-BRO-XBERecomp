// agent 2, round 15: script functions (BroScr_*) drafted by tools/decomp/draft.py and reviewed against the game's
// listing, written register for register (src/decomp/regs.h); the flags the draft does not follow (a compare before a
// loop's label, sbb after neg, cmov, a branch after a jump into it) written by hand; checked with made-up cases
// (tools/decomp/tests/a2_r15.h), autotest.py and in play where reached.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"
#include <cmath>

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a2_r15(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a2_r15(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a2_r15(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_a2_r15(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a2_r15(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroScr_ActorMayMoveToPointForStance (0018D9B0): (self, ent, point, out): whether the actor may move to the point for its stance ([0x92278c], crouch when the stance hash [0x922dc0] is 0x738b1a5), stored as 1 or 0 at out
void BroScr_ActorMayMoveToPointForStance(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0018D9B0 push ecx
    Push(c, c.esi);  // 0018D9B1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0018D9B2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0018D9B6 push esi
    CallAt(c, R32(0x922DC0u), 0x0018D9BD);  // 0018D9B7 call [0x00922DC0]
    c.edx = R32(c.esp + 0x24u);  // 0018D9BD mov edx, [esp+0x24]
    SetLow8(c.eax, (c.eax == 0x738B1A5u) ? 1u : 0u);  // 0018D9C6 setz al
    W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 0018D9C9 mov byte ptr [esp+0x08], al
    c.ecx = R32(c.esp + 0x8u);  // 0018D9CD mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 0018D9D1 push ecx
    Push(c, c.edx);  // 0018D9D2 push edx
    c.eax = c.esp + 0x20u;  // 0018D9D3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0018D9D7 push eax
    Push(c, c.esi);  // 0018D9D8 push esi
    CallAt(c, R32(0x92278Cu), 0x0018D9DF);  // 0018D9D9 call [0x0092278C]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0018D9DF mov cl, al
    c.eax = R32(c.esp + 0x20u);  // 0018D9E1 mov eax, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 0018D9E5 add esp, 0x14
    SetLow8(c.ecx, 0u - (c.ecx & 0xFF));  // 0018D9E8 neg cl
    ua = (c.ecx & 0xFF);
    c.esi = Pop(c);  // 0018D9EA pop esi
    c.ecx = ua != 0 ? 0xFFFFFFFFu : 0u;  // 0018D9EB sbb ecx, ecx (neg cl: carry when cl was not 0)
    c.ecx = 0u - c.ecx;  // 0018D9ED neg ecx
    W32(c.eax, c.ecx);  // 0018D9EF mov [eax], ecx
    c.ecx = Pop(c);  // 0018D9F1 pop ecx
    return Ret(c);  // 0018D9F2 ret
}

// BroScr_DeleteFloodSpawner (0018BE70): (self): when the entity is defined ([0x922214]) and its targetname-style string is not the empty string at 0x824e54, it is deleted ([0x922540])
void BroScr_DeleteFloodSpawner(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0018BE70 push 0xFFFFFFFF
    Push(c, 0x36FCA3u);  // 0018BE72 push 0x36FCA3
    c.eax = R32(c.fs_base);  // 0018BE77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0018BE7D push eax
    W32(c.fs_base, c.esp);  // 0018BE7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0018BE85 push ecx
    Push(c, c.esi);  // 0018BE86 push esi
    c.esi = R32(c.esp + 0x18u);  // 0018BE87 mov esi, [esp+0x18]
    Push(c, c.esi);  // 0018BE8B push esi
    CallAt(c, R32(0x922214u), 0x0018BE92);  // 0018BE8C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018BE92 add esp, 0x04
    if (c.eax == 0) goto loc_0018BEE6;  // 0018BE97 jz 0x0018BEE6
    Push(c, c.ebx);  // 0018BE99 push ebx
    c.eax = c.esp + 0x8u;  // 0018BE9A lea eax, [esp+0x08]
    Push(c, c.eax);  // 0018BE9E push eax
    c.ecx = c.esp + 0x20u;  // 0018BE9F lea ecx, [esp+0x20]
    CallAt(c, 0x00119EF0, 0x0018BEA8);  // 0018BEA3 call 0x00119EF0
    Push(c, 0x824E54u);  // 0018BEA8 push 0x824E54
    Push(c, c.eax);  // 0018BEAD push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 0018BEAE mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D7C0, 0x0018BEBB);  // 0018BEB6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0018BEBB add esp, 0x08
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0018BEBE mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 0018BEC0 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // sbb bl, bl (neg bl: carry when bl was not 0)
    c.ecx = c.esp + 0x8u;  // 0018BEC4 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 0018BEC8 inc bl
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0018BECA mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0018BED7);  // 0018BED2 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 0018BED9 pop ebx
    if (ua != 0) goto loc_0018BEE6;  // 0018BEDA jnz 0x0018BEE6
    Push(c, c.esi);  // 0018BEDC push esi
    CallAt(c, R32(0x922540u), 0x0018BEE3);  // 0018BEDD call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0018BEE3 add esp, 0x04
loc_0018BEE6:
    c.ecx = R32(c.esp + 0x8u);  // 0018BEE6 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0018BEEA pop esi
    W32(c.fs_base, c.ecx);  // 0018BEEB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0018BEF2 add esp, 0x10
    return Ret(c);  // 0018BEF5 ret
}

// BroScr_FlakPanzerKeepUnusable (0013CEB0): (self, ents, n): a thread loop: the turret made unusable ([0x9228b4]), then every entity of the array that is alive ([0x922210]) makes it usable again ([0x9228b8]), and a wait of 0.05 s (Scr_Wait)
void BroScr_FlakPanzerKeepUnusable(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0013CEB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0013CEB6 push 0xFFFFFFFF
    Push(c, 0x36C2C2u);  // 0013CEB8 push 0x36C2C2
    Push(c, c.eax);  // 0013CEBD push eax
    W32(c.fs_base, c.esp);  // 0013CEBE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 0013CEC5 push ebx
    Push(c, c.ebp);  // 0013CEC6 push ebp
    Push(c, c.esi);  // 0013CEC7 push esi
    Push(c, c.edi);  // 0013CEC8 push edi
    c.ebp = R32(c.esp + 0x20u);  // 0013CEC9 mov ebp, [esp+0x20]
    c.ebx = R32(c.esp + 0x2Cu);  // 0013CECD mov ebx, [esp+0x2C]
    c.edi = R32(c.esp + 0x24u);  // 0013CED1 mov edi, [esp+0x24]
    W32(c.esp + 0x18u, 0x0u);  // 0013CED5 mov dword ptr [esp+0x18], 0x00
    c.ecx = c.ecx;  // 0013CEDD lea ecx, [ecx]
loc_0013CEE0:
    Push(c, c.ebp);  // 0013CEE0 push ebp
    CallAt(c, R32(0x9228B4u), 0x0013CEE7);  // 0013CEE1 call [0x009228B4]
    c.esp = c.esp + 0x4u;  // 0013CEE7 add esp, 0x04
    c.esi = 0u;  // 0013CEEA xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_0013CF2D;  // 0013CEEE jle 0x0013CF2D
loc_0013CEF2:
    if (c.esi < c.ebx) goto loc_0013CF0D;  // 0013CEF0 cmp esi, ebx (here and on the way back) / 0013CEF2 jb 0x0013CF0D
    c.eax = c.esi + 0x1u;  // 0013CEF4 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0013CEF7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0013CEFA push ecx
    Push(c, c.eax);  // 0013CEFB push eax
    c.ecx = c.esp + 0x2Cu;  // 0013CEFC lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0013CF05);  // 0013CF00 call 0x00015A90
    c.edi = R32(c.esp + 0x24u);  // 0013CF05 mov edi, [esp+0x24]
    c.ebx = R32(c.esp + 0x2Cu);  // 0013CF09 mov ebx, [esp+0x2C]
loc_0013CF0D:
    c.eax = R32(c.edi + c.esi * 4);  // 0013CF0D mov eax, [edi+esi*4]
    Push(c, c.eax);  // 0013CF10 push eax
    CallAt(c, R32(0x922210u), 0x0013CF17);  // 0013CF11 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0013CF17 add esp, 0x04
    if (c.eax != 0) {  // 0013CF1C jz 0x0013CF28
        Push(c, c.ebp);  // 0013CF1E push ebp
        CallAt(c, R32(0x9228B8u), 0x0013CF25);  // 0013CF1F call [0x009228B8]
        c.esp = c.esp + 0x4u;  // 0013CF25 add esp, 0x04
    }
    c.esi = c.esi + 1u;  // 0013CF28 inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_0013CEF2;  // 0013CF2B jl 0x0013CEF2
loc_0013CF2D:
    Push(c, 0x3D4CCCCDu);  // 0013CF2D push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0013CF37);  // 0013CF32 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0013CF37 add esp, 0x04
    goto loc_0013CEE0;  // 0013CF3A jmp 0x0013CEE0
}

// BroScr_ArrayAddUnique (0013F100): (array, value): the value appended to the script array unless it is in it already (an array of one undefined entry is overwritten)
void BroScr_ArrayAddUnique(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0013F100 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0013F101 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 0013F105 push esi
    c.esi = R32(c.esp + 0xCu);  // 0013F106 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x4u);  // 0013F10A mov eax, [esi+0x04]
    ua = c.eax;
    Push(c, c.edi);  // 0013F10F push edi
    if (ua == 0) goto loc_0013F146;  // 0013F110 jz 0x0013F146
    c.eax = R32(c.esi + 0x8u);  // 0013F112 mov eax, [esi+0x08]
    c.edi = 0u;  // 0013F115 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0013F146;  // 0013F119 jle 0x0013F146
loc_0013F11D:
    if (c.edi >= c.eax) goto loc_0013F126;  // 0013F11B cmp edi, eax (here and on the way back) / 0013F11D jnb 0x0013F126
    c.eax = R32(c.esi);  // 0013F11F mov eax, [esi]
    c.eax = c.eax + c.edi * 4;  // 0013F121 lea eax, [eax+edi*4]
    goto loc_0013F13A;  // 0013F124 jmp 0x0013F13A
loc_0013F126:
    c.eax = c.edi + 0x1u;  // 0013F126 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 0013F129 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0013F12C push ecx
    Push(c, c.eax);  // 0013F12D push eax
    c.ecx = c.esi;  // 0013F12E mov ecx, esi
    CallAt(c, 0x00015A90, 0x0013F135);  // 0013F130 call 0x00015A90
    c.edx = R32(c.esi);  // 0013F135 mov edx, [esi]
    c.eax = c.edx + c.edi * 4;  // 0013F137 lea eax, [edx+edi*4]
loc_0013F13A:
    if (R32(c.eax) == c.ebx) goto loc_0013F18B;  // 0013F13C jz 0x0013F18B
    c.eax = R32(c.esi + 0x8u);  // 0013F13E mov eax, [esi+0x08]
    c.edi = c.edi + 1u;  // 0013F141 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0013F11D;  // 0013F144 jl 0x0013F11D
loc_0013F146:
    c.edi = R32(c.esi + 0x8u);  // 0013F146 mov edi, [esi+0x08]
    if (c.edi != 0x1u) goto loc_0013F170;  // 0013F14C jnz 0x0013F170
    if (int32_t(c.edi) == 0) {  // 0013F150 jnbe 0x0013F15C
        Push(c, 0x4u);  // 0013F152 push 0x04
        Push(c, c.edi);  // 0013F154 push edi
        c.ecx = c.esi;  // 0013F155 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0013F15C);  // 0013F157 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0013F15C mov eax, [esi]
    c.eax = R32(c.eax);  // 0013F15E mov eax, [eax]
    Push(c, c.eax);  // 0013F160 push eax
    CallAt(c, R32(0x922214u), 0x0013F167);  // 0013F161 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013F167 add esp, 0x04
    if (c.eax != 0) goto loc_0013F170;  // 0013F16C jnz 0x0013F170
    c.edi = 0u;  // 0013F16E xor edi, edi
loc_0013F170:
    if (c.edi >= R32(c.esi + 0x8u)) {  // 0013F173 jb 0x0013F184
        c.edx = c.edi + 0x4u;  // 0013F175 lea edx, [edi+0x04]
        Push(c, c.edx);  // 0013F178 push edx
        c.eax = c.edi + 0x1u;  // 0013F179 lea eax, [edi+0x01]
        Push(c, c.eax);  // 0013F17C push eax
        c.ecx = c.esi;  // 0013F17D mov ecx, esi
        CallAt(c, 0x00015A90, 0x0013F184);  // 0013F17F call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 0013F184 mov ecx, [esi]
    c.eax = c.ecx + c.edi * 4;  // 0013F186 lea eax, [ecx+edi*4]
    W32(c.eax, c.ebx);  // 0013F189 mov [eax], ebx
loc_0013F18B:
    c.edi = Pop(c);  // 0013F18B pop edi
    c.esi = Pop(c);  // 0013F18C pop esi
    c.ebx = Pop(c);  // 0013F18D pop ebx
    return Ret(c);  // 0013F18E ret
}

// BroScr_TurretStutter (00135030): (turret): the turret fires in bursts: random waits between bursts and shots (Scr_Wait), each shot through [0x922230] while the turret is in use, notifying 0x2f68c7a5
void BroScr_TurretStutter(X86Context& c) {
    Push(c, c.ebx);  // 00135030 push ebx
    Push(c, c.ebp);  // 00135031 push ebp
    Push(c, c.esi);  // 00135032 push esi
    Push(c, c.edi);  // 00135033 push edi
    c.edi = R32(c.esp + 0x14u);  // 00135034 mov edi, [esp+0x14]
    Push(c, 0x831F60u);  // 00135038 push 0x831F60
    Push(c, c.ecx);  // 0013503D push ecx
    c.eax = c.esp;  // 0013503E mov eax, esp
    W32(c.eax, c.edi);  // 00135040 mov [eax], edi
    CallAt(c, 0x0011D930, 0x00135047);  // 00135042 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00135047 add esp, 0x08
    Push(c, 0x82461Cu);  // 0013504A push 0x82461C
    Push(c, c.ecx);  // 0013504F push ecx
    c.eax = c.esp;  // 00135050 mov eax, esp
    W32(c.eax, c.edi);  // 00135052 mov [eax], edi
    CallAt(c, 0x0011D930, 0x00135059);  // 00135054 call 0x0011D930
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00135059 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 0013505F subss xmm0, [esp+0x28]
    c.eax = R32(c.esp + 0x28u);  // 00135065 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x20u);  // 00135069 mov ecx, [esp+0x20]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0013506D movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00135073 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 00135079 subss xmm0, [esp+0x20]
    c.ebx = R32(c.esp + 0x28u);  // 0013507F mov ebx, [esp+0x28]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00135083 movss [esp+0x20], xmm0
    c.ebp = R32(c.esp + 0x20u);  // 00135089 mov ebp, [esp+0x20]
    W32(c.esp + 0x1Cu, c.eax);  // 0013508D mov [esp+0x1C], eax
    W32(c.esp + 0x2Cu, c.ecx);  // 00135091 mov [esp+0x2C], ecx
loc_00135095:
    c.esp = c.esp + 0x8u;  // 00135095 add esp, 0x08
    Push(c, c.ebx);  // 00135098 push ebx
    CallAt(c, R32(0x922230u), 0x0013509F);  // 00135099 call [0x00922230]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST_a2_r15(c, 0); ST_a2_r15(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0013509F fadd [esp+0x18]
    FstpF_a2_r15(c, c.esp + 0x24u);  // 001350A3 fstp [esp+0x24]
    c.edx = R32(c.esp + 0x24u);  // 001350A7 mov edx, [esp+0x24]
    Push(c, c.edx);  // 001350AB push edx
    CallAt(c, 0x0011E4F0, 0x001350B1);  // 001350AC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001350B1 add esp, 0x04
    c.eax = c.esp;  // 001350B4 mov eax, esp
    W32(c.eax, c.edi);  // 001350B6 mov [eax], edi
    CallAt(c, 0x00134EC0, 0x001350BD);  // 001350B8 call 0x00134EC0
    Push(c, c.ebp);  // 001350BD push ebp
    CallAt(c, R32(0x922230u), 0x001350C4);  // 001350BE call [0x00922230]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a2_r15(c, 0); ST_a2_r15(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001350C4 fadd [esp+0x2C]
    FstpF_a2_r15(c, c.esp + 0x28u);  // 001350C8 fstp [esp+0x28]
    c.eax = R32(c.esp + 0x28u);  // 001350CC mov eax, [esp+0x28]
    Push(c, c.eax);  // 001350D0 push eax
    CallAt(c, 0x0011E4F0, 0x001350D6);  // 001350D1 call 0x0011E4F0
    Push(c, c.edi);  // 001350D6 push edi
    CallAt(c, 0x0011DB20, 0x001350DC);  // 001350D7 call 0x0011DB20
    c.esi = c.eax;  // 001350DC mov esi, eax
    c.esp = c.esp + 0x10u;  // 001350DE add esp, 0x10
    if (c.esi == 0) {  // 001350E3 jnz 0x001350EA
        c.esi = 0x922E94u;  // 001350E5 mov esi, 0x922E94
    }
    Push(c, 0x2F68C7A5u);  // 001350EA push 0x2F68C7A5
    c.ecx = c.esi;  // 001350EF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001350F6);  // 001350F1 call 0x0011DB70
    if (c.eax == 0) {  // 001350F8 jnz 0x0013510F
        c.ecx = c.esp + 0x18u;  // 001350FA lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 001350FE push ecx
        Push(c, 0x2F68C7A5u);  // 001350FF push 0x2F68C7A5
        c.ecx = c.esi;  // 00135104 mov ecx, esi
        W32(c.esp + 0x20u, c.eax);  // 00135106 mov [esp+0x20], eax
        CallAt(c, 0x00458E10, 0x0013510F);  // 0013510A call 0x00458E10
    }
    c.edx = R32(c.eax);  // 0013510F mov edx, [eax]
    Push(c, 0xDC26D84Cu);  // 00135111 push 0xDC26D84C
    Push(c, c.edx);  // 00135116 push edx
    CallAt(c, R32(0x922584u), 0x0013511D);  // 00135117 call [0x00922584]
    goto loc_00135095;  // 0013511D jmp 0x00135095
}

// BroScr_TriggerSpawnerThink (00130C80): (trigger): a trigger thread: waits for the trigger ([0x922188] 0x6730ae8), then spawns its targets' spawners (0x191340) and repeats while they live
void BroScr_TriggerSpawnerThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 00130C80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00130C86 push 0xFFFFFFFF
    Push(c, 0x36B8F8u);  // 00130C88 push 0x36B8F8
    Push(c, c.eax);  // 00130C8D push eax
    W32(c.fs_base, c.esp);  // 00130C8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00130C95 sub esp, 0x0C
    Push(c, c.ebx);  // 00130C98 push ebx
    Push(c, c.esi);  // 00130C99 push esi
    c.esi = R32(c.esp + 0x28u);  // 00130C9A mov esi, [esp+0x28]
    Push(c, c.edi);  // 00130C9E push edi
    Push(c, 0x6730AE8u);  // 00130C9F push 0x6730AE8
    Push(c, c.esi);  // 00130CA4 push esi
    CallAt(c, R32(0x922188u), 0x00130CAB);  // 00130CA5 call [0x00922188]
    Push(c, c.esi);  // 00130CAB push esi
    CallAt(c, R32(0x922B88u), 0x00130CB2);  // 00130CAC call [0x00922B88]
    c.esp = c.esp + 0xCu;  // 00130CB2 add esp, 0x0C
    if (c.eax == 0) goto loc_00130DD9;  // 00130CB7 jz 0x00130DD9
    c.eax = c.esp + 0x10u;  // 00130CBD lea eax, [esp+0x10]
    Push(c, c.eax);  // 00130CC1 push eax
    c.ecx = c.esp + 0x30u;  // 00130CC2 lea ecx, [esp+0x30]
    CallAt(c, 0x00119EF0, 0x00130CCB);  // 00130CC6 call 0x00119EF0
    c.edi = c.eax;  // 00130CCB mov edi, eax
    c.ecx = c.esp + 0xCu;  // 00130CCD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00130CD1 push ecx
    c.ecx = c.esp + 0x2Cu;  // 00130CD2 lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, 0x0u);  // 00130CD6 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x00119E50, 0x00130CE3);  // 00130CDE call 0x00119E50
    Push(c, c.edi);  // 00130CE3 push edi
    Push(c, c.eax);  // 00130CE4 push eax
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00130CE5 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D820, 0x00130CEF);  // 00130CEA call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00130CEF add esp, 0x08
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00130CF2 mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 00130CF4 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // sbb bl, bl (neg bl: carry when bl was not 0)
    c.ecx = c.esp + 0xCu;  // 00130CF8 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 00130CFC inc bl
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00130CFE mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00130D08);  // 00130D03 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00130D08 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00130D0C mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00130D19);  // 00130D14 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_00130DD9;  // 00130D1B jnz 0x00130DD9
    Push(c, c.ecx);  // 00130D21 push ecx
    c.eax = c.esp;  // 00130D22 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00130D24 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00130D28 mov [eax], esi
    CallAt(c, 0x00191340, 0x00130D2F);  // 00130D2A call 0x00191340
    c.ecx = R32(c.eax);  // 00130D2F mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00130D31 add esp, 0x04
    ua = c.ecx; ub = 0x1u;
    Push(c, 0x0u);  // 00130D37 push 0x00
    Push(c, c.esi);  // 00130D39 push esi
    if (ua == ub) {  // 00130D3A jnz 0x00130D44
        CallAt(c, R32(0x922520u), 0x00130D42);  // 00130D3C call [0x00922520]
        goto loc_00130D4A;  // 00130D42 jmp 0x00130D4A
    }
    CallAt(c, R32(0x922518u), 0x00130D4A);  // 00130D44 call [0x00922518]
loc_00130D4A:
    c.edi = R32(c.esp + 0x30u);  // 00130D4A mov edi, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 00130D4E add esp, 0x08
    Push(c, c.edi);  // 00130D51 push edi
    CallAt(c, R32(0x922B78u), 0x00130D58);  // 00130D52 call [0x00922B78]
    x87_push(c, double(F(0x83EAFCu)));  // 00130D58 fld [0x0083EAFC]
    { double t = ST_a2_r15(c, 0); ST_a2_r15(c, 0) = ST_a2_r15(c, 1); ST_a2_r15(c, 1) = t; }  // 00130D5E fxch st1
    c.esp = c.esp + 0x4u;  // 00130D60 add esp, 0x04
    da = ST_a2_r15(c, 0); db = ST_a2_r15(c, 1); x87_pop(c);  // 00130D63 fcomip st0, st1
    { ST_a2_r15(c, 0) = ST_a2_r15(c, 0); x87_pop(c); }  // 00130D65 fstp st0
    if (da > db) {  // 00130D67 jbe 0x00130D70
        c.eax = 0x1u;  // 00130D69 mov eax, 0x01
        goto loc_00130D72;  // 00130D6E jmp 0x00130D72
    }
    c.eax = 0u;  // 00130D70 xor eax, eax
loc_00130D72:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00130D72 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf_a2_r15(c.xmm[0].f[0], F(0x83EAFCu)));  // 00130D7D lahf
    if (EvenParity_a2_r15(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00130D81 jnp 0x00130D9B
        Push(c, c.edi);  // 00130D83 push edi
        CallAt(c, R32(0x922B78u), 0x00130D8A);  // 00130D84 call [0x00922B78]
        FstpF_a2_r15(c, c.esp + 0x18u);  // 00130D8A fstp [esp+0x18]
        c.edx = R32(c.esp + 0x18u);  // 00130D8E mov edx, [esp+0x18]
        Push(c, c.edx);  // 00130D92 push edx
        CallAt(c, 0x0011E4F0, 0x00130D98);  // 00130D93 call 0x0011E4F0
        c.esp = c.esp + 0x8u;  // 00130D98 add esp, 0x08
    }
    Push(c, c.esi);  // 00130D9B push esi
    CallAt(c, R32(0x922B88u), 0x00130DA2);  // 00130D9C call [0x00922B88]
    c.esp = c.esp + 0x4u;  // 00130DA2 add esp, 0x04
    if (c.eax == 0) goto loc_00130DD9;  // 00130DA7 jz 0x00130DD9
    c.eax = c.esp + 0x2Cu;  // 00130DA9 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00130DAD push eax
    Push(c, c.ecx);  // 00130DAE push ecx
    c.eax = c.esp;  // 00130DAF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00130DB1 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00130DB5 mov [eax], edi
    Push(c, 0x130C80u);  // 00130DB7 push 0x130C80
    c.eax = 0xE2A210CFu;  // 00130DBC mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00130DC1 push eax
    Push(c, c.ecx);  // 00130DC2 push ecx
    c.eax = c.esp;  // 00130DC3 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00130DC5 mov [esp+0x28], esp
    Push(c, 0x0u);  // 00130DC9 push 0x00
    Push(c, 0x0u);  // 00130DCB push 0x00
    Push(c, 0x0u);  // 00130DCD push 0x00
    W32(c.eax, c.edi);  // 00130DCF mov [eax], edi
    CallAt(c, 0x0078A980, 0x00130DD6);  // 00130DD1 call 0x0078A980
    c.esp = c.esp + 0x20u;  // 00130DD6 add esp, 0x20
loc_00130DD9:
    c.ecx = R32(c.esp + 0x18u);  // 00130DD9 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00130DDD pop edi
    c.esi = Pop(c);  // 00130DDE pop esi
    W32(c.fs_base, c.ecx);  // 00130DDF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00130DE6 pop ebx
    c.esp = c.esp + 0x18u;  // 00130DE7 add esp, 0x18
    return Ret(c);  // 00130DEA ret
}

// BroScr_ArrayExclude (001A7650): (out, a, b, sink): the entries of array a not in array b (at most 1024) passed one by one to the sink object's second virtual function; a copied whole when b is empty
void BroScr_ArrayExclude(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001A7650 push ebp
    c.ebp = c.esp;  // 001A7651 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 001A7653 and esp, 0xFFFFFFF8
    c.eax = 0x100Cu;  // 001A7656 mov eax, 0x100C
    CallAt(c, 0x001F0FB0, 0x001A7660);  // 001A765B call 0x001F0FB0
    Push(c, c.ebx);  // 001A7660 push ebx
    Push(c, c.esi);  // 001A7661 push esi
    Push(c, c.edi);  // 001A7662 push edi
    c.esi = 0u;  // 001A7663 xor esi, esi
    c.eax = 0u;  // 001A7665 xor eax, eax
    c.ecx = 0x400u;  // 001A7667 mov ecx, 0x400
    c.edi = c.esp + 0x14u;  // 001A766C lea edi, [esp+0x14]
    W32(c.esp + 0x10u, c.esi);  // 001A7670 mov [esp+0x10], esi
    x86_rep_stos(c, kernel::g_base, 4);  // 001A7674 rep stosd
    c.eax = R32(c.ebp + 0x10u);  // 001A7676 mov eax, [ebp+0x10]
    ua = R32(c.eax + 0x8u); ub = c.esi;
    c.edi = R32(c.ebp + 0xCu);  // 001A767C mov edi, [ebp+0x0C]
    if (ua == ub) goto loc_001A7744;  // 001A767F jz 0x001A7744
    if (int32_t(R32(c.edi + 0x8u)) <= int32_t(c.esi)) goto loc_001A7703;  // 001A7688 jle 0x001A7703
    c.eax = R32(c.edi);  // 001A768A mov eax, [edi]
    c.esp = c.esp;  // 001A768C lea esp, [esp]
loc_001A7690:
    c.ecx = R32(c.ebp + 0x10u);  // 001A7690 mov ecx, [ebp+0x10]
    c.edx = R32(c.ecx + 0x8u);  // 001A7693 mov edx, [ecx+0x08]
    c.ebx = 0u;  // 001A7696 xor ebx, ebx
    if (int32_t(c.edx) <= 0) goto loc_001A76CE;  // 001A769A jle 0x001A76CE
    c.esp = c.esp;  // 001A769C lea esp, [esp]
loc_001A76A0:
    if (c.esi >= R32(c.edi + 0x8u)) {  // 001A76A3 jb 0x001A76B6
        c.edx = c.esi + 0x4u;  // 001A76A5 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001A76A8 push edx
        c.eax = c.esi + 0x1u;  // 001A76A9 lea eax, [esi+0x01]
        Push(c, c.eax);  // 001A76AC push eax
        c.ecx = c.edi;  // 001A76AD mov ecx, edi
        CallAt(c, 0x00015A90, 0x001A76B4);  // 001A76AF call 0x00015A90
        c.eax = R32(c.edi);  // 001A76B4 mov eax, [edi]
    }
    c.ecx = R32(c.ebp + 0x10u);  // 001A76B6 mov ecx, [ebp+0x10]
    c.edx = R32(c.ecx);  // 001A76B9 mov edx, [ecx]
    c.ecx = R32(c.eax + c.esi * 4);  // 001A76BB mov ecx, [eax+esi*4]
    if (c.ecx == R32(c.edx + c.ebx * 4)) goto loc_001A76FB;  // 001A76C1 jz 0x001A76FB
    c.edx = R32(c.ebp + 0x10u);  // 001A76C3 mov edx, [ebp+0x10]
    c.ecx = R32(c.edx + 0x8u);  // 001A76C6 mov ecx, [edx+0x08]
    c.ebx = c.ebx + 1u;  // 001A76C9 inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_001A76A0;  // 001A76CC jl 0x001A76A0
loc_001A76CE:
    if (c.esi >= R32(c.edi + 0x8u)) {  // 001A76D1 jb 0x001A76E2
        c.eax = c.esi + 0x4u;  // 001A76D3 lea eax, [esi+0x04]
        Push(c, c.eax);  // 001A76D6 push eax
        c.ecx = c.esi + 0x1u;  // 001A76D7 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 001A76DA push ecx
        c.ecx = c.edi;  // 001A76DB mov ecx, edi
        CallAt(c, 0x00015A90, 0x001A76E2);  // 001A76DD call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x10u);  // 001A76E2 mov ecx, [esp+0x10]
    ua = c.ecx; ub = 0x400u;
    c.eax = R32(c.edi);  // 001A76EC mov eax, [edi]
    if (ua >= ub) goto loc_001A76FB;  // 001A76EE jnb 0x001A76FB
    c.edx = R32(c.eax + c.esi * 4);  // 001A76F0 mov edx, [eax+esi*4]
    W32(c.esp + c.ecx * 4 + 0x14u, c.edx);  // 001A76F3 mov [esp+ecx*4+0x14], edx
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 001A76F7 inc [esp+0x10]
loc_001A76FB:
    c.ecx = R32(c.edi + 0x8u);  // 001A76FB mov ecx, [edi+0x08]
    c.esi = c.esi + 1u;  // 001A76FE inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_001A7690;  // 001A7701 jl 0x001A7690
loc_001A7703:
    c.eax = R32(c.esp + 0x10u);  // 001A7703 mov eax, [esp+0x10]
    c.esi = 0u;  // 001A7707 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_001A777F;  // 001A770B jle 0x001A777F
    c.edi = R32(c.ebp + 0x14u);  // 001A770D mov edi, [ebp+0x14]
    c.ebx = c.esp + 0x14u;  // 001A7710 lea ebx, [esp+0x14]
loc_001A7714:
    ua = c.esi; ub = 0x400u;
    c.eax = c.ebx;  // 001A771A mov eax, ebx
    if (ua >= ub) {  // 001A771C jb 0x001A7725
        c.eax = c.esp + 0x1010u;  // 001A771E lea eax, [esp+0x1010]
    }
    c.edx = R32(c.edi);  // 001A7725 mov edx, [edi]
    Push(c, c.eax);  // 001A7727 push eax
    c.eax = c.ebp + 0x8u;  // 001A7728 lea eax, [ebp+0x08]
    Push(c, c.eax);  // 001A772B push eax
    c.ecx = c.edi;  // 001A772C mov ecx, edi
    CallAt(c, R32(c.edx + 0x4u), 0x001A7731);  // 001A772E call [edx+0x04]
    c.eax = R32(c.esp + 0x10u);  // 001A7731 mov eax, [esp+0x10]
    c.esi = c.esi + 1u;  // 001A7735 inc esi
    c.ebx = c.ebx + 0x4u;  // 001A7736 add ebx, 0x04
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_001A7714;  // 001A773B jl 0x001A7714
    c.edi = Pop(c);  // 001A773D pop edi
    c.esi = Pop(c);  // 001A773E pop esi
    c.ebx = Pop(c);  // 001A773F pop ebx
    c.esp = c.ebp;  // 001A7740 mov esp, ebp
    c.ebp = Pop(c);  // 001A7742 pop ebp
    return Ret(c);  // 001A7743 ret
loc_001A7744:
    c.eax = R32(c.edi + 0x8u);  // 001A7744 mov eax, [edi+0x08]
    if (int32_t(c.esi) >= int32_t(c.eax)) goto loc_001A777F;  // 001A7749 jnl 0x001A777F
    c.ebx = R32(c.ebp + 0x14u);  // 001A774B mov ebx, [ebp+0x14]
loc_001A774E:
    if (c.esi >= c.eax) goto loc_001A7757;  // 001A7747 cmp esi, eax (here and on the way back) / 001A774E jnb 0x001A7757
    c.ecx = R32(c.edi);  // 001A7750 mov ecx, [edi]
    c.eax = c.ecx + c.esi * 4;  // 001A7752 lea eax, [ecx+esi*4]
    goto loc_001A776B;  // 001A7755 jmp 0x001A776B
loc_001A7757:
    c.eax = c.esi + 0x1u;  // 001A7757 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 001A775A lea edx, [eax+0x03]
    Push(c, c.edx);  // 001A775D push edx
    Push(c, c.eax);  // 001A775E push eax
    c.ecx = c.edi;  // 001A775F mov ecx, edi
    CallAt(c, 0x00015A90, 0x001A7766);  // 001A7761 call 0x00015A90
    c.eax = R32(c.edi);  // 001A7766 mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 001A7768 lea eax, [eax+esi*4]
loc_001A776B:
    c.edx = R32(c.ebx);  // 001A776B mov edx, [ebx]
    Push(c, c.eax);  // 001A776D push eax
    c.eax = c.ebp + 0x8u;  // 001A776E lea eax, [ebp+0x08]
    Push(c, c.eax);  // 001A7771 push eax
    c.ecx = c.ebx;  // 001A7772 mov ecx, ebx
    CallAt(c, R32(c.edx + 0x4u), 0x001A7777);  // 001A7774 call [edx+0x04]
    c.eax = R32(c.edi + 0x8u);  // 001A7777 mov eax, [edi+0x08]
    c.esi = c.esi + 1u;  // 001A777A inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_001A774E;  // 001A777D jl 0x001A774E
loc_001A777F:
    c.edi = Pop(c);  // 001A777F pop edi
    c.esi = Pop(c);  // 001A7780 pop esi
    c.ebx = Pop(c);  // 001A7781 pop ebx
    c.esp = c.ebp;  // 001A7782 mov esp, ebp
    c.ebp = Pop(c);  // 001A7784 pop ebp
    return Ret(c);  // 001A7785 ret
}

// BroScr_HeadLookMainLoop (0019F0D0): (self): the head-look thread: ends on death, reads the look-target, yaw and pitch fields, then each frame (Scr_WaitFrames) turns the head toward the target
void BroScr_HeadLookMainLoop(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0019F0D0 push 0xFFFFFFFF
    Push(c, 0x36FF98u);  // 0019F0D2 push 0x36FF98
    c.eax = R32(c.fs_base);  // 0019F0D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0019F0DD push eax
    W32(c.fs_base, c.esp);  // 0019F0DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0019F0E5 push ecx
    Push(c, c.ebx);  // 0019F0E6 push ebx
    Push(c, c.esi);  // 0019F0E7 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0019F0E8 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 0019F0EC push edi
    Push(c, 0x6730AE8u);  // 0019F0ED push 0x6730AE8
    Push(c, c.esi);  // 0019F0F2 push esi
    CallAt(c, R32(0x922188u), 0x0019F0F9);  // 0019F0F3 call [0x00922188]
    Push(c, 0x247AFC7Fu);  // 0019F0F9 push 0x247AFC7F
    Push(c, c.esi);  // 0019F0FE push esi
    CallAt(c, R32(0x922188u), 0x0019F105);  // 0019F0FF call [0x00922188]
    c.eax = R32(0x922EFCu);  // 0019F105 mov eax, [0x00922EFC]
    LoadSS(c, 0, R32(0x7F71FCu));  // 0019F10A movss xmm0, dword ptr [0x007F71FC]
    Push(c, c.esi);  // 0019F112 push esi
    W32(c.eax + 0x60u, c.xmm[0].u[0]);  // 0019F113 movss [eax+0x60], xmm0
    CallAt(c, 0x0011DB20, 0x0019F11D);  // 0019F118 call 0x0011DB20
    c.edi = c.eax;  // 0019F11D mov edi, eax
    c.esp = c.esp + 0x14u;  // 0019F11F add esp, 0x14
    if (c.edi == 0) {  // 0019F124 jnz 0x0019F12B
        c.edi = 0x922E94u;  // 0019F126 mov edi, 0x922E94
    }
    Push(c, 0x9A44DF1Eu);  // 0019F12B push 0x9A44DF1E
    c.ecx = c.edi;  // 0019F130 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019F137);  // 0019F132 call 0x0011DB70
    if (c.eax == 0) {  // 0019F139 jnz 0x0019F15A
        LoadSS(c, 0, R32(0x922EACu));  // 0019F13B movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0019F143 movss [esp+0x0C], xmm0
        c.ecx = R32(c.esp + 0xCu);  // 0019F149 mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0019F14D push ecx
        Push(c, 0x9A44DF1Eu);  // 0019F14E push 0x9A44DF1E
        c.ecx = c.edi;  // 0019F153 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0019F15A);  // 0019F155 call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EB64u));  // 0019F15A movss xmm0, dword ptr [0x0083EB64]
    W32(c.eax, c.xmm[0].u[0]);  // 0019F162 movss [eax], xmm0
    CallAt(c, R32(0x9223C4u), 0x0019F16C);  // 0019F166 call [0x009223C4]
    Push(c, c.esi);  // 0019F16C push esi
    c.ebx = c.eax;  // 0019F16D mov ebx, eax
    CallAt(c, 0x0011DB20, 0x0019F174);  // 0019F16F call 0x0011DB20
    c.edi = c.eax;  // 0019F174 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0019F176 add esp, 0x04
    if (c.edi == 0) {  // 0019F17B jnz 0x0019F182
        c.edi = 0x922E94u;  // 0019F17D mov edi, 0x922E94
    }
    Push(c, 0x644536D0u);  // 0019F182 push 0x644536D0
    c.ecx = c.edi;  // 0019F187 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019F18E);  // 0019F189 call 0x0011DB70
    if (c.eax == 0) {  // 0019F190 jnz 0x0019F1A4
        c.eax = R32(0x922EC0u);  // 0019F192 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019F197 push eax
        Push(c, 0x644536D0u);  // 0019F198 push 0x644536D0
        c.ecx = c.edi;  // 0019F19D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0019F1A4);  // 0019F19F call 0x0011EA10
    }
    Push(c, c.esi);  // 0019F1A4 push esi
    W32(c.eax, c.ebx);  // 0019F1A5 mov [eax], ebx
    CallAt(c, 0x0011DB20, 0x0019F1AC);  // 0019F1A7 call 0x0011DB20
    c.edi = c.eax;  // 0019F1AC mov edi, eax
    c.esp = c.esp + 0x4u;  // 0019F1AE add esp, 0x04
    if (c.edi == 0) {  // 0019F1B3 jnz 0x0019F1BA
        c.edi = 0x922E94u;  // 0019F1B5 mov edi, 0x922E94
    }
    Push(c, 0xFA9A8384u);  // 0019F1BA push 0xFA9A8384
    c.ecx = c.edi;  // 0019F1BF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019F1C6);  // 0019F1C1 call 0x0011DB70
    if (c.eax == 0) {  // 0019F1C8 jnz 0x0019F1DC
        c.eax = R32(0x922EC0u);  // 0019F1CA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019F1CF push eax
        Push(c, 0xFA9A8384u);  // 0019F1D0 push 0xFA9A8384
        c.ecx = c.edi;  // 0019F1D5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0019F1DC);  // 0019F1D7 call 0x0011EA10
    }
    Push(c, 0xCu);  // 0019F1DC push 0x0C
    W32(c.eax, 0x1u);  // 0019F1DE mov dword ptr [eax], 0x01
    CallAt(c, R32(0x922928u), 0x0019F1EA);  // 0019F1E4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0019F1EA add esp, 0x04
    if (c.eax != 0) {  // 0019F1EF jz 0x0019F203
        W32(c.eax, 0x7F5BA0u);  // 0019F1F1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x19F090u);  // 0019F1F7 mov dword ptr [eax+0x04], 0x19F090
        W32(c.eax + 0x8u, c.esi);  // 0019F1FE mov [eax+0x08], esi
        goto loc_0019F205;  // 0019F201 jmp 0x0019F205
    }
    c.eax = 0u;  // 0019F203 xor eax, eax
loc_0019F205:
    Push(c, 0x0u);  // 0019F205 push 0x00
    Push(c, c.eax);  // 0019F207 push eax
    Push(c, c.esi);  // 0019F208 push esi
    Push(c, 0x0u);  // 0019F209 push 0x00
    Push(c, 0x0u);  // 0019F20B push 0x00
    Push(c, 0x0u);  // 0019F20D push 0x00
    CallAt(c, R32(0x922168u), 0x0019F215);  // 0019F20F call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0019F215 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x0019F21E);  // 0019F218 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0019F220 jz 0x0019F22C
        Push(c, 0x0u);  // 0019F222 push 0x00
        CallAt(c, 0x0011E540, 0x0019F229);  // 0019F224 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0019F229 add esp, 0x04
    }
    c.edx = c.esp + 0xCu;  // 0019F22C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0019F230 push edx
    c.ecx = c.esp + 0x24u;  // 0019F231 lea ecx, [esp+0x24]
    CallAt(c, 0x0011B2D0, 0x0019F23A);  // 0019F235 call 0x0011B2D0
    Push(c, 0x832084u);  // 0019F23A push 0x832084
    Push(c, c.eax);  // 0019F23F push eax
    W32(c.esp + 0x20u, 0x0u);  // 0019F240 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D7C0, 0x0019F24D);  // 0019F248 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0019F24D add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0019F250 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0019F254 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0019F261);  // 0019F25C call 0x0011D640
    Push(c, 0xCu);  // 0019F261 push 0x0C
    CallAt(c, R32(0x922928u), 0x0019F269);  // 0019F263 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0019F269 add esp, 0x04
    if (c.eax != 0) {  // 0019F26E jz 0x0019F282
        W32(c.eax, 0x7F5BA0u);  // 0019F270 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1838C0u);  // 0019F276 mov dword ptr [eax+0x04], 0x1838C0
        W32(c.eax + 0x8u, c.esi);  // 0019F27D mov [eax+0x08], esi
        goto loc_0019F284;  // 0019F280 jmp 0x0019F284
    }
    c.eax = 0u;  // 0019F282 xor eax, eax
loc_0019F284:
    Push(c, 0x0u);  // 0019F284 push 0x00
    Push(c, c.eax);  // 0019F286 push eax
    Push(c, c.esi);  // 0019F287 push esi
    Push(c, 0x0u);  // 0019F288 push 0x00
    Push(c, 0x0u);  // 0019F28A push 0x00
    Push(c, 0x0u);  // 0019F28C push 0x00
    CallAt(c, R32(0x922168u), 0x0019F294);  // 0019F28E call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0019F294 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x0019F29D);  // 0019F297 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0019F29F jz 0x0019F2AB
        Push(c, 0x0u);  // 0019F2A1 push 0x00
        CallAt(c, 0x0011E540, 0x0019F2A8);  // 0019F2A3 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0019F2A8 add esp, 0x04
    }
    c.ebx = 0x189E36ECu;  // 0019F2AB mov ebx, 0x189E36EC
loc_0019F2B0:
    Push(c, c.ebx);  // 0019F2B0 push ebx
    Push(c, c.ecx);  // 0019F2B1 push ecx
    c.eax = c.esp;  // 0019F2B2 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0019F2B4 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0019F2B8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0019F2BF);  // 0019F2BA call 0x0011E570
    Push(c, 0xE099BB44u);  // 0019F2BF push 0xE099BB44
    Push(c, c.esi);  // 0019F2C4 push esi
    CallAt(c, R32(0x9221A4u), 0x0019F2CB);  // 0019F2C5 call [0x009221A4]
    c.edi = R32(0x922EB4u);  // 0019F2CB mov edi, [0x00922EB4]
    Push(c, 0x10u);  // 0019F2D1 push 0x10
    CallAt(c, R32(0x922928u), 0x0019F2D9);  // 0019F2D3 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0019F2D9 add esp, 0x14
    if (c.eax != 0) {  // 0019F2DE jz 0x0019F2F5
        W32(c.eax, 0x7F4B00u);  // 0019F2E0 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x19E5C0u);  // 0019F2E6 mov dword ptr [eax+0x04], 0x19E5C0
        W32(c.eax + 0x8u, c.esi);  // 0019F2ED mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0019F2F0 mov [eax+0x0C], edi
        goto loc_0019F2F7;  // 0019F2F3 jmp 0x0019F2F7
    }
    c.eax = 0u;  // 0019F2F5 xor eax, eax
loc_0019F2F7:
    Push(c, 0x0u);  // 0019F2F7 push 0x00
    Push(c, c.eax);  // 0019F2F9 push eax
    Push(c, c.esi);  // 0019F2FA push esi
    Push(c, 0x0u);  // 0019F2FB push 0x00
    Push(c, 0x0u);  // 0019F2FD push 0x00
    Push(c, 0x0u);  // 0019F2FF push 0x00
    CallAt(c, R32(0x922168u), 0x0019F307);  // 0019F301 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0019F307 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x0019F310);  // 0019F30A call [0x0092218C]
    if ((c.eax & 0xFF) == 0) goto loc_0019F2B0;  // 0019F312 jz 0x0019F2B0
    Push(c, 0x0u);  // 0019F314 push 0x00
    CallAt(c, 0x0011E540, 0x0019F31B);  // 0019F316 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0019F31B add esp, 0x04
    goto loc_0019F2B0;  // 0019F31E jmp 0x0019F2B0
}

// BroScr_UpdateLookRates (0019E360): (self): the look rates of the actor by its animation state and stance (pose hashes, aim fields), stored in the head-look fields
void BroScr_UpdateLookRates(X86Context& c) {
    Push(c, c.ecx);  // 0019E360 push ecx
    Push(c, c.ebx);  // 0019E361 push ebx
    Push(c, c.esi);  // 0019E362 push esi
    c.esi = R32(c.esp + 0x10u);  // 0019E363 mov esi, [esp+0x10]
    Push(c, c.edi);  // 0019E367 push edi
    Push(c, c.esi);  // 0019E368 push esi
    CallAt(c, 0x0011DB20, 0x0019E36E);  // 0019E369 call 0x0011DB20
    c.edi = c.eax;  // 0019E36E mov edi, eax
    c.esp = c.esp + 0x4u;  // 0019E370 add esp, 0x04
    if (c.edi == 0) {  // 0019E375 jnz 0x0019E37C
        c.edi = 0x922E94u;  // 0019E377 mov edi, 0x922E94
    }
    Push(c, 0x2181000Bu);  // 0019E37C push 0x2181000B
    c.ecx = c.edi;  // 0019E381 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019E388);  // 0019E383 call 0x0011DB70
    if (c.eax == 0) {  // 0019E38A jnz 0x0019E39E
        c.eax = R32(0x922EB4u);  // 0019E38C mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019E391 push eax
        Push(c, 0x2181000Bu);  // 0019E392 push 0x2181000B
        c.ecx = c.edi;  // 0019E397 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0019E39E);  // 0019E399 call 0x0011EA10
    }
    if (R32(c.eax) == 0x39894Eu) goto loc_0019E50A;  // 0019E3A4 jz 0x0019E50A
    Push(c, c.esi);  // 0019E3AA push esi
    CallAt(c, 0x0011DB20, 0x0019E3B0);  // 0019E3AB call 0x0011DB20
    c.edi = c.eax;  // 0019E3B0 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0019E3B2 add esp, 0x04
    if (c.edi == 0) {  // 0019E3B7 jnz 0x0019E3BE
        c.edi = 0x922E94u;  // 0019E3B9 mov edi, 0x922E94
    }
    Push(c, 0x2181000Bu);  // 0019E3BE push 0x2181000B
    c.ecx = c.edi;  // 0019E3C3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019E3CA);  // 0019E3C5 call 0x0011DB70
    if (c.eax == 0) {  // 0019E3CC jnz 0x0019E3E0
        c.eax = R32(0x922EB4u);  // 0019E3CE mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019E3D3 push eax
        Push(c, 0x2181000Bu);  // 0019E3D4 push 0x2181000B
        c.ecx = c.edi;  // 0019E3D9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0019E3E0);  // 0019E3DB call 0x0011EA10
    }
    if (R32(c.eax) == 0x6730AE8u) goto loc_0019E50A;  // 0019E3E6 jz 0x0019E50A
    Push(c, c.ecx);  // 0019E3EC push ecx
    c.eax = c.esp;  // 0019E3ED mov eax, esp
    W32(c.eax, c.esi);  // 0019E3EF mov [eax], esi
    CallAt(c, 0x00192300, 0x0019E3F6);  // 0019E3F1 call 0x00192300
    c.ecx = R32(c.eax);  // 0019E3F6 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0019E3F8 add esp, 0x04
    if (c.ecx != 0x22A9DF44u) goto loc_0019E441;  // 0019E401 jnz 0x0019E441
    Push(c, c.ecx);  // 0019E403 push ecx
    c.eax = c.esp;  // 0019E404 mov eax, esp
    W32(c.eax, c.esi);  // 0019E406 mov [eax], esi
    c.eax = c.esp + 0x18u;  // 0019E408 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0019E40C push eax
    CallAt(c, 0x001984D0, 0x0019E412);  // 0019E40D call 0x001984D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0019E412 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0019E414 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0019E441;  // 0019E419 jz 0x0019E441
    Push(c, c.ecx);  // 0019E41B push ecx
    c.eax = c.esp;  // 0019E41C mov eax, esp
    W32(c.eax, c.esi);  // 0019E41E mov [eax], esi
    CallAt(c, 0x00198490, 0x0019E425);  // 0019E420 call 0x00198490
    c.ecx = R32(c.eax);  // 0019E425 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0019E427 add esp, 0x04
    if (c.ecx != 0x1u) goto loc_0019E441;  // 0019E42D jnz 0x0019E441
    Push(c, c.ecx);  // 0019E42F push ecx
    c.eax = c.esp;  // 0019E430 mov eax, esp
    W32(c.eax, c.esi);  // 0019E432 mov [eax], esi
    CallAt(c, 0x00196A40, 0x0019E439);  // 0019E434 call 0x00196A40
    c.esp = c.esp + 0x4u;  // 0019E439 add esp, 0x04
    goto loc_0019E54D;  // 0019E43C jmp 0x0019E54D
loc_0019E441:
    Push(c, c.ecx);  // 0019E441 push ecx
    c.eax = c.esp;  // 0019E442 mov eax, esp
    W32(c.eax, c.esi);  // 0019E444 mov [eax], esi
    CallAt(c, 0x00192300, 0x0019E44B);  // 0019E446 call 0x00192300
    c.ecx = R32(c.eax);  // 0019E44B mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0019E44D add esp, 0x04
    if (c.ecx == 0x22A9DF44u) {  // 0019E456 jnz 0x0019E474
        Push(c, c.ecx);  // 0019E458 push ecx
        c.eax = c.esp;  // 0019E459 mov eax, esp
        c.ecx = c.esp + 0x18u;  // 0019E45B lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0019E45F push ecx
        W32(c.eax, c.esi);  // 0019E460 mov [eax], esi
        CallAt(c, 0x0018EAE0, 0x0019E467);  // 0019E462 call 0x0018EAE0
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0019E467 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 0019E469 add esp, 0x08
        if ((c.ecx & 0xFF) != 0) goto loc_0019E4F6;  // 0019E46E jnz 0x0019E4F6
    }
    c.eax = R32(c.esp + 0x2Cu);  // 0019E474 mov eax, [esp+0x2C]
    if (c.eax == R32(0x922EB4u)) goto loc_0019E499;  // 0019E47E jz 0x0019E499
    if (c.eax != 0xA3C65328u) goto loc_0019E499;  // 0019E485 jnz 0x0019E499
loc_0019E487:
    Push(c, c.ecx);  // 0019E487 push ecx
    c.eax = c.esp;  // 0019E488 mov eax, esp
    W32(c.eax, c.esi);  // 0019E48A mov [eax], esi
    CallAt(c, 0x00196A40, 0x0019E491);  // 0019E48C call 0x00196A40
    c.esp = c.esp + 0x4u;  // 0019E491 add esp, 0x04
    goto loc_0019E54D;  // 0019E494 jmp 0x0019E54D
loc_0019E499:
    c.eax = R32(c.esp + 0x18u);  // 0019E499 mov eax, [esp+0x18]
    if (c.eax == 0x70B89A4u) {  // 0019E4A2 jnz 0x0019E4C2
        c.eax = R32(c.esp + 0x24u);  // 0019E4A4 mov eax, [esp+0x24]
        if (c.eax == 0x36B1A5u) {  // 0019E4AD jnz 0x0019E4B9
            if (R32(c.esp + 0x1Cu) != 0x385D90u) goto loc_0019E487;  // 0019E4AF cmp dword ptr [esp+0x1C], 0x385D90 / 0019E4B7 jmp 0x0019E4F4 / 0019E4F4 jnz 0x0019E487
            goto loc_0019E4F6;
        }
        if (c.eax != 0xA1CB941Du) goto loc_0019E4E5;  // 0019E4BE jnz 0x0019E4E5
        goto loc_0019E4EC;  // 0019E4C0 jmp 0x0019E4EC
    }
    if (c.eax != 0xC1165808u) goto loc_0019E487;  // 0019E4C7 jnz 0x0019E487
    c.eax = R32(c.esp + 0x24u);  // 0019E4C9 mov eax, [esp+0x24]
    if (c.eax == 0x36B1A5u) {  // 0019E4D2 jnz 0x0019E4DE
        if (R32(c.esp + 0x1Cu) != 0x385D90u) goto loc_0019E487;  // 0019E4D4 cmp dword ptr [esp+0x1C], 0x385D90 / 0019E4DC jmp 0x0019E4F4 / 0019E4F4 jnz 0x0019E487
        goto loc_0019E4F6;
    }
    if (c.eax == 0xA1CB941Du) goto loc_0019E4EC;  // 0019E4E3 jz 0x0019E4EC
loc_0019E4E5:
    if (c.eax != 0x38948440u) goto loc_0019E487;  // 0019E4EA jnz 0x0019E487
loc_0019E4EC:
    if (R32(c.esp + 0x20u) != 0xC028584Cu) goto loc_0019E487;  // 0019E4EC cmp dword ptr [esp+0x20], 0xC028584C / 0019E4F4 jnz 0x0019E487
loc_0019E4F6:
    LoadSS(c, 0, R32(0x83EB64u));  // 0019E4F6 movss xmm0, dword ptr [0x0083EB64]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0019E4FE movss [esp+0x14], xmm0
    c.edi = R32(c.esp + 0x14u);  // 0019E504 mov edi, [esp+0x14]
    goto loc_0019E552;  // 0019E508 jmp 0x0019E552
loc_0019E50A:
    Push(c, c.esi);  // 0019E50A push esi
    CallAt(c, 0x0011DB20, 0x0019E510);  // 0019E50B call 0x0011DB20
    c.edi = c.eax;  // 0019E510 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0019E512 add esp, 0x04
    if (c.edi == 0) {  // 0019E517 jnz 0x0019E51E
        c.edi = 0x922E94u;  // 0019E519 mov edi, 0x922E94
    }
    Push(c, 0x9A44DF1Eu);  // 0019E51E push 0x9A44DF1E
    c.ecx = c.edi;  // 0019E523 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019E52A);  // 0019E525 call 0x0011DB70
    if (c.eax != 0) goto loc_0019E54D;  // 0019E52C jnz 0x0019E54D
    LoadSS(c, 0, R32(0x922EACu));  // 0019E52E movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0019E536 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 0019E53C mov edx, [esp+0x14]
    Push(c, c.edx);  // 0019E540 push edx
    Push(c, 0x9A44DF1Eu);  // 0019E541 push 0x9A44DF1E
    c.ecx = c.edi;  // 0019E546 mov ecx, edi
    CallAt(c, 0x0011EA10, 0x0019E54D);  // 0019E548 call 0x0011EA10
loc_0019E54D:
    c.xmm[0] = X86Xmm{};  // 0019E54D xorps xmm0, xmm0
    c.edi = R32(c.eax);  // 0019E550 mov edi, [eax]
loc_0019E552:
    Push(c, c.esi);  // 0019E552 push esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0019E553 movss [esp+0x10], xmm0
    CallAt(c, 0x0011DB20, 0x0019E55E);  // 0019E559 call 0x0011DB20
    c.ebx = c.eax;  // 0019E55E mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0019E560 add esp, 0x04
    if (c.ebx == 0) {  // 0019E565 jnz 0x0019E56C
        c.ebx = 0x922E94u;  // 0019E567 mov ebx, 0x922E94
    }
    Push(c, 0x9A44DF1Eu);  // 0019E56C push 0x9A44DF1E
    c.ecx = c.ebx;  // 0019E571 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x0019E578);  // 0019E573 call 0x0011DB70
    if (c.eax == 0) {  // 0019E57A jnz 0x0019E59B
        LoadSS(c, 0, R32(0x922EACu));  // 0019E57C movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0019E584 movss [esp+0x14], xmm0
        c.eax = R32(c.esp + 0x14u);  // 0019E58A mov eax, [esp+0x14]
        Push(c, c.eax);  // 0019E58E push eax
        Push(c, 0x9A44DF1Eu);  // 0019E58F push 0x9A44DF1E
        c.ecx = c.ebx;  // 0019E594 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0019E59B);  // 0019E596 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x28u);  // 0019E59B mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0xCu);  // 0019E59F mov edx, [esp+0x0C]
    Push(c, c.ecx);  // 0019E5A3 push ecx
    Push(c, c.edx);  // 0019E5A4 push edx
    Push(c, c.edi);  // 0019E5A5 push edi
    Push(c, c.esi);  // 0019E5A6 push esi
    W32(c.eax, c.edi);  // 0019E5A7 mov [eax], edi
    CallAt(c, R32(0x9226C8u), 0x0019E5AF);  // 0019E5A9 call [0x009226C8]
    c.esp = c.esp + 0x10u;  // 0019E5AF add esp, 0x10
    c.edi = Pop(c);  // 0019E5B2 pop edi
    c.esi = Pop(c);  // 0019E5B3 pop esi
    c.ebx = Pop(c);  // 0019E5B4 pop ebx
    c.ecx = Pop(c);  // 0019E5B5 pop ecx
    return Ret(c);  // 0019E5B6 ret
}

// BroScr_InitTankDebugCvars (00122F50): (): the tank debug cvars registered (Cvar_Get of each name at 0x824400.. with default "0") when not set yet
void BroScr_InitTankDebugCvars(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00122F50 push 0xFFFFFFFF
    Push(c, 0x36B446u);  // 00122F52 push 0x36B446
    c.eax = R32(c.fs_base);  // 00122F57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00122F5D push eax
    W32(c.fs_base, c.esp);  // 00122F5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00122F65 sub esp, 0x08
    Push(c, c.ebx);  // 00122F68 push ebx
    Push(c, c.esi);  // 00122F69 push esi
    c.eax = c.esp + 0x8u;  // 00122F6A lea eax, [esp+0x08]
    Push(c, 0x824400u);  // 00122F6E push 0x824400
    Push(c, c.eax);  // 00122F73 push eax
    CallAt(c, 0x0011A6B0, 0x00122F79);  // 00122F74 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00122F79 push 0x82DFEB
    Push(c, c.eax);  // 00122F7E push eax
    W32(c.esp + 0x28u, 0x0u);  // 00122F7F mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D7C0, 0x00122F8C);  // 00122F87 call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 00122F8C or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00122F8F add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00122F92 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00122F96 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00122F98 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00122FA1);  // 00122F9C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00122FA3 jz 0x00122FB8
        Push(c, 0x80DA58u);  // 00122FA5 push 0x80DA58
        Push(c, 0x824400u);  // 00122FAA push 0x824400
        CallAt(c, R32(0x9222E4u), 0x00122FB5);  // 00122FAF call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00122FB5 add esp, 0x08
    }
    c.ecx = c.esp + 0x8u;  // 00122FB8 lea ecx, [esp+0x08]
    Push(c, 0x8243F0u);  // 00122FBC push 0x8243F0
    Push(c, c.ecx);  // 00122FC1 push ecx
    CallAt(c, 0x0011A6B0, 0x00122FC7);  // 00122FC2 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00122FC7 push 0x82DFEB
    Push(c, c.eax);  // 00122FCC push eax
    W32(c.esp + 0x28u, 0x1u);  // 00122FCD mov dword ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D7C0, 0x00122FDA);  // 00122FD5 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00122FDA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00122FDD lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00122FE1 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00122FE3 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00122FEC);  // 00122FE7 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00122FEE jz 0x00123003
        Push(c, 0x80DA58u);  // 00122FF0 push 0x80DA58
        Push(c, 0x8243F0u);  // 00122FF5 push 0x8243F0
        CallAt(c, R32(0x9222E4u), 0x00123000);  // 00122FFA call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00123000 add esp, 0x08
    }
    c.edx = c.esp + 0x8u;  // 00123003 lea edx, [esp+0x08]
    Push(c, 0x8243E0u);  // 00123007 push 0x8243E0
    Push(c, c.edx);  // 0012300C push edx
    CallAt(c, 0x0011A6B0, 0x00123012);  // 0012300D call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00123012 push 0x82DFEB
    Push(c, c.eax);  // 00123017 push eax
    W32(c.esp + 0x28u, 0x2u);  // 00123018 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D7C0, 0x00123025);  // 00123020 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00123025 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00123028 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0012302C mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 0012302E mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00123037);  // 00123032 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00123039 jz 0x0012304E
        Push(c, 0x80DA58u);  // 0012303B push 0x80DA58
        Push(c, 0x8243E0u);  // 00123040 push 0x8243E0
        CallAt(c, R32(0x9222E4u), 0x0012304B);  // 00123045 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 0012304B add esp, 0x08
    }
    c.eax = c.esp + 0x8u;  // 0012304E lea eax, [esp+0x08]
    Push(c, 0x8243CCu);  // 00123052 push 0x8243CC
    Push(c, c.eax);  // 00123057 push eax
    CallAt(c, 0x0011A6B0, 0x0012305D);  // 00123058 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 0012305D push 0x82DFEB
    Push(c, c.eax);  // 00123062 push eax
    W32(c.esp + 0x28u, 0x3u);  // 00123063 mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D7C0, 0x00123070);  // 0012306B call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00123070 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00123073 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00123077 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00123079 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00123082);  // 0012307D call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00123084 jz 0x00123099
        Push(c, 0x80DA58u);  // 00123086 push 0x80DA58
        Push(c, 0x8243CCu);  // 0012308B push 0x8243CC
        CallAt(c, R32(0x9222E4u), 0x00123096);  // 00123090 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00123096 add esp, 0x08
    }
    c.ecx = c.esp + 0x8u;  // 00123099 lea ecx, [esp+0x08]
    Push(c, 0x8243BCu);  // 0012309D push 0x8243BC
    Push(c, c.ecx);  // 001230A2 push ecx
    CallAt(c, 0x0011A6B0, 0x001230A8);  // 001230A3 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 001230A8 push 0x82DFEB
    Push(c, c.eax);  // 001230AD push eax
    W32(c.esp + 0x28u, 0x4u);  // 001230AE mov dword ptr [esp+0x28], 0x04
    CallAt(c, 0x0011D7C0, 0x001230BB);  // 001230B6 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 001230BB add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 001230BE lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001230C2 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 001230C4 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x001230CD);  // 001230C8 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001230CF jz 0x001230E4
        Push(c, 0x80DA58u);  // 001230D1 push 0x80DA58
        Push(c, 0x8243BCu);  // 001230D6 push 0x8243BC
        CallAt(c, R32(0x9222E4u), 0x001230E1);  // 001230DB call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 001230E1 add esp, 0x08
    }
    c.edx = c.esp + 0x8u;  // 001230E4 lea edx, [esp+0x08]
    Push(c, 0x8243ACu);  // 001230E8 push 0x8243AC
    Push(c, c.edx);  // 001230ED push edx
    CallAt(c, 0x0011A6B0, 0x001230F3);  // 001230EE call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 001230F3 push 0x82DFEB
    Push(c, c.eax);  // 001230F8 push eax
    W32(c.esp + 0x28u, 0x5u);  // 001230F9 mov dword ptr [esp+0x28], 0x05
    CallAt(c, 0x0011D7C0, 0x00123106);  // 00123101 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00123106 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00123109 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0012310D mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 0012310F mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00123118);  // 00123113 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0012311A jz 0x0012312F
        Push(c, 0x80DA58u);  // 0012311C push 0x80DA58
        Push(c, 0x8243ACu);  // 00123121 push 0x8243AC
        CallAt(c, R32(0x9222E4u), 0x0012312C);  // 00123126 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 0012312C add esp, 0x08
    }
    c.eax = c.esp + 0x8u;  // 0012312F lea eax, [esp+0x08]
    Push(c, 0x8243BCu);  // 00123133 push 0x8243BC
    Push(c, c.eax);  // 00123138 push eax
    CallAt(c, 0x0011A6B0, 0x0012313E);  // 00123139 call 0x0011A6B0
    Push(c, 0x80DA58u);  // 0012313E push 0x80DA58
    Push(c, c.eax);  // 00123143 push eax
    W32(c.esp + 0x28u, 0x6u);  // 00123144 mov dword ptr [esp+0x28], 0x06
    CallAt(c, 0x0011D7C0, 0x00123151);  // 0012314C call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00123151 add esp, 0x10
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00123154 mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 00123156 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // sbb bl, bl (neg bl: carry when bl was not 0)
    c.ecx = c.esp + 0x8u;  // 0012315A lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 0012315E inc bl
    W32(c.esp + 0x18u, c.esi);  // 00123160 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00123169);  // 00123164 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0012316B jz 0x001231B0
        Push(c, 0x8243A8u);  // 0012316D push 0x8243A8
        Push(c, 0x8243E0u);  // 00123172 push 0x8243E0
        CallAt(c, R32(0x9222E4u), 0x0012317D);  // 00123177 call [0x009222E4]
        Push(c, 0x8243A8u);  // 0012317D push 0x8243A8
        Push(c, 0x8243F0u);  // 00123182 push 0x8243F0
        CallAt(c, R32(0x9222E4u), 0x0012318D);  // 00123187 call [0x009222E4]
        Push(c, 0x8243A8u);  // 0012318D push 0x8243A8
        Push(c, 0x8243CCu);  // 00123192 push 0x8243CC
        CallAt(c, R32(0x9222E4u), 0x0012319D);  // 00123197 call [0x009222E4]
        Push(c, 0x80DA58u);  // 0012319D push 0x80DA58
        Push(c, 0x8243BCu);  // 001231A2 push 0x8243BC
        CallAt(c, R32(0x9222E4u), 0x001231AD);  // 001231A7 call [0x009222E4]
        c.esp = c.esp + 0x20u;  // 001231AD add esp, 0x20
    }
    c.ecx = c.esp + 0xCu;  // 001231B0 lea ecx, [esp+0x0C]
    Push(c, 0x8243ACu);  // 001231B4 push 0x8243AC
    Push(c, c.ecx);  // 001231B9 push ecx
    CallAt(c, 0x0011A6B0, 0x001231BF);  // 001231BA call 0x0011A6B0
    Push(c, 0x80DA58u);  // 001231BF push 0x80DA58
    Push(c, c.eax);  // 001231C4 push eax
    W32(c.esp + 0x28u, 0x7u);  // 001231C5 mov dword ptr [esp+0x28], 0x07
    CallAt(c, 0x0011D7C0, 0x001231D2);  // 001231CD call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 001231D2 add esp, 0x10
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001231D5 mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 001231D7 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // sbb bl, bl (neg bl: carry when bl was not 0)
    c.ecx = c.esp + 0xCu;  // 001231DB lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 001231DF inc bl
    W32(c.esp + 0x18u, c.esi);  // 001231E1 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x001231EA);  // 001231E5 call 0x0011D640
    c.esi = Pop(c);  // 001231EA pop esi
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 001231ED pop ebx
    if (ua != 0) {  // 001231EE jz 0x00123233
        Push(c, 0x80DA58u);  // 001231F0 push 0x80DA58
        Push(c, 0x8243E0u);  // 001231F5 push 0x8243E0
        CallAt(c, R32(0x9222E4u), 0x00123200);  // 001231FA call [0x009222E4]
        Push(c, 0x80DA58u);  // 00123200 push 0x80DA58
        Push(c, 0x8243F0u);  // 00123205 push 0x8243F0
        CallAt(c, R32(0x9222E4u), 0x00123210);  // 0012320A call [0x009222E4]
        Push(c, 0x80DA58u);  // 00123210 push 0x80DA58
        Push(c, 0x8243CCu);  // 00123215 push 0x8243CC
        CallAt(c, R32(0x9222E4u), 0x00123220);  // 0012321A call [0x009222E4]
        Push(c, 0x80DA58u);  // 00123220 push 0x80DA58
        Push(c, 0x8243ACu);  // 00123225 push 0x8243AC
        CallAt(c, R32(0x9222E4u), 0x00123230);  // 0012322A call [0x009222E4]
        c.esp = c.esp + 0x20u;  // 00123230 add esp, 0x20
    }
    c.ecx = R32(c.esp + 0x8u);  // 00123233 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00123237 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0012323E add esp, 0x14
    return Ret(c);  // 00123241 ret
}

// BroScr_FriendlyMg42TriggerThink (001BF200): (trigger): a friendly MG42 trigger thread: waits for the trigger, finds the friendly AI nearest the MG42 node and sends it to man the gun
void BroScr_FriendlyMg42TriggerThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001BF200 push 0xFFFFFFFF
    Push(c, 0x371307u);  // 001BF202 push 0x371307
    c.eax = R32(c.fs_base);  // 001BF207 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001BF20D push eax
    W32(c.fs_base, c.esp);  // 001BF20E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 001BF215 sub esp, 0x1C
    Push(c, c.ebx);  // 001BF218 push ebx
    Push(c, c.ebp);  // 001BF219 push ebp
    Push(c, c.esi);  // 001BF21A push esi
    Push(c, c.edi);  // 001BF21B push edi
    Push(c, 0x82DDA8u);  // 001BF21C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 001BF221 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x001BF22A);  // 001BF225 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 001BF22A lea eax, [esp+0x1C]
    c.esi = 0u;  // 001BF22E xor esi, esi
    Push(c, c.eax);  // 001BF230 push eax
    c.ecx = c.esp + 0x44u;  // 001BF231 lea ecx, [esp+0x44]
    W32(c.esp + 0x38u, c.esi);  // 001BF235 mov [esp+0x38], esi
    CallAt(c, 0x00119E50, 0x001BF23E);  // 001BF239 call 0x00119E50
    Push(c, c.esi);  // 001BF23E push esi
    Push(c, c.esi);  // 001BF23F push esi
    c.ecx = c.esp + 0x1Cu;  // 001BF240 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001BF244 push ecx
    Push(c, c.eax);  // 001BF245 push eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 001BF246 mov byte ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221CCu), 0x001BF251);  // 001BF24B call [0x009221CC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 001BF251 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 001BF254 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 001BF259 mov [esp+0x18], eax
    if (ua == ub) {  // 001BF25D jnz 0x001BF263
        W32(c.esp + 0x18u, c.esi);  // 001BF25F mov [esp+0x18], esi
    }
    c.ecx = c.esp + 0x1Cu;  // 001BF263 lea ecx, [esp+0x1C]
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 001BF267 mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x001BF271);  // 001BF26C call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 001BF271 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.edi);  // 001BF275 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x001BF27E);  // 001BF279 call 0x0011D640
    c.edx = c.esp + 0x1Cu;  // 001BF27E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001BF282 push edx
    c.ecx = c.esp + 0x1Cu;  // 001BF283 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119A80, 0x001BF28C);  // 001BF287 call 0x00119A80
    Push(c, c.esi);  // 001BF28C push esi
    Push(c, c.esi);  // 001BF28D push esi
    Push(c, c.esi);  // 001BF28E push esi
    Push(c, 0xD786B4Cu);  // 001BF28F push 0xD786B4C
    Push(c, c.eax);  // 001BF294 push eax
    W32(c.esp + 0x48u, 0x2u);  // 001BF295 mov dword ptr [esp+0x48], 0x02
    CallAt(c, R32(0x9221C4u), 0x001BF2A3);  // 001BF29D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 001BF2A3 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 001BF2A6 lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 001BF2AA mov ebp, eax
    W32(c.esp + 0x34u, c.edi);  // 001BF2AC mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x001BF2B5);  // 001BF2B0 call 0x0011D640
    Push(c, 0xAD76F051u);  // 001BF2B5 push 0xAD76F051
    Push(c, c.ebp);  // 001BF2BA push ebp
    CallAt(c, R32(0x922584u), 0x001BF2C1);  // 001BF2BB call [0x00922584]
    Push(c, c.ebp);  // 001BF2C1 push ebp
    CallAt(c, R32(0x922594u), 0x001BF2C8);  // 001BF2C2 call [0x00922594]
    c.esp = c.esp + 0xCu;  // 001BF2C8 add esp, 0x0C
    W32(c.esp + 0x14u, c.esi);  // 001BF2CB mov [esp+0x14], esi
loc_001BF2D0:
    c.eax = c.esp + 0x14u;  // 001BF2D0 lea eax, [esp+0x14]
    Push(c, c.eax);  // 001BF2D4 push eax
    c.eax = 0xE2A210CFu;  // 001BF2D5 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 001BF2DA push eax
    Push(c, c.ecx);  // 001BF2DB push ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 001BF2DC mov ecx, [esp+0x4C]
    c.eax = c.esp;  // 001BF2E0 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001BF2E2 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 001BF2E6 mov [eax], ecx
    CallAt(c, 0x004B1590, 0x001BF2ED);  // 001BF2E8 call 0x004B1590
    c.esi = R32(c.esp + 0x20u);  // 001BF2ED mov esi, [esp+0x20]
    Push(c, c.esi);  // 001BF2F1 push esi
    CallAt(c, R32(0x922220u), 0x001BF2F8);  // 001BF2F2 call [0x00922220]
    c.esp = c.esp + 0x10u;  // 001BF2F8 add esp, 0x10
    if (c.eax != 0) {  // 001BF2FD jz 0x001BF307
        if (c.esi == R32(0x9236DCu)) goto loc_001BF2D0;  // 001BF305 jz 0x001BF2D0
    }
    c.edx = c.esp + 0x1Cu;  // 001BF307 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001BF30B push edx
    c.ecx = c.esp + 0x18u;  // 001BF30C lea ecx, [esp+0x18]
    CallAt(c, 0x0011B2D0, 0x001BF315);  // 001BF310 call 0x0011B2D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x1Cu;  // 001BF318 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 001BF31C setz bl
    CallAt(c, 0x0011D640, 0x001BF324);  // 001BF31F call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_001BF2D0;  // 001BF326 jnz 0x001BF2D0
    c.eax = c.esp + 0x20u;  // 001BF328 lea eax, [esp+0x20]
    Push(c, c.eax);  // 001BF32C push eax
    c.ecx = c.esp + 0x18u;  // 001BF32D lea ecx, [esp+0x18]
    CallAt(c, 0x0011B2D0, 0x001BF336);  // 001BF331 call 0x0011B2D0
    Push(c, 0x832084u);  // 001BF336 push 0x832084
    Push(c, c.eax);  // 001BF33B push eax
    W32(c.esp + 0x3Cu, 0x3u);  // 001BF33C mov dword ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D7C0, 0x001BF349);  // 001BF344 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001BF349 add esp, 0x08
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001BF34C mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 001BF34E neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // sbb bl, bl (neg bl: carry when bl was not 0)
    c.ecx = c.esp + 0x20u;  // 001BF352 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 001BF356 inc bl
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 001BF358 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001BF365);  // 001BF360 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_001BF2D0;  // 001BF367 jnz 0x001BF2D0
    Push(c, c.ecx);  // 001BF36D push ecx
    c.eax = c.esp;  // 001BF36E mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001BF370 lea ecx, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 001BF374 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 001BF378 push ecx
    W32(c.eax, c.esi);  // 001BF379 mov [eax], esi
    CallAt(c, 0x00192680, 0x001BF380);  // 001BF37B call 0x00192680
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001BF380 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001BF382 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001BF387 jz 0x001BF3C8
        Push(c, c.esi);  // 001BF389 push esi
        CallAt(c, 0x0011DB20, 0x001BF38F);  // 001BF38A call 0x0011DB20
        c.edi = c.eax;  // 001BF38F mov edi, eax
        c.esp = c.esp + 0x4u;  // 001BF391 add esp, 0x04
        if (c.edi == 0) {  // 001BF396 jnz 0x001BF39D
            c.edi = 0x922E94u;  // 001BF398 mov edi, 0x922E94
        }
        Push(c, 0xA8CD6CB7u);  // 001BF39D push 0xA8CD6CB7
        c.ecx = c.edi;  // 001BF3A2 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001BF3A9);  // 001BF3A4 call 0x0011DB70
        if (c.eax == 0) {  // 001BF3AB jnz 0x001BF3BF
            c.eax = R32(0x922EC0u);  // 001BF3AD mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001BF3B2 push eax
            Push(c, 0xA8CD6CB7u);  // 001BF3B3 push 0xA8CD6CB7
            c.ecx = c.edi;  // 001BF3B8 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001BF3BF);  // 001BF3BA call 0x0011EA10
        }
        if (R32(c.eax) == 0x0u) goto loc_001BF2D0;  // 001BF3C2 jz 0x001BF2D0
    }
    c.edi = R32(c.esp + 0x18u);  // 001BF3C8 mov edi, [esp+0x18]
    Push(c, c.edi);  // 001BF3CC push edi
    Push(c, c.ecx);  // 001BF3CD push ecx
    c.eax = c.esp;  // 001BF3CE mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001BF3D0 mov [esp+0x30], esp
    Push(c, c.ecx);  // 001BF3D4 push ecx
    W32(c.eax, c.ebp);  // 001BF3D5 mov [eax], ebp
    c.eax = c.esp;  // 001BF3D7 mov eax, esp
    c.edx = c.esp + 0x30u;  // 001BF3D9 lea edx, [esp+0x30]
    W32(c.esp + 0x34u, c.esp);  // 001BF3DD mov [esp+0x34], esp
    Push(c, c.edx);  // 001BF3E1 push edx
    W32(c.eax, c.esi);  // 001BF3E2 mov [eax], esi
    CallAt(c, 0x0019AEF0, 0x001BF3E9);  // 001BF3E4 call 0x0019AEF0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 001BF3E9 mov al, byte ptr [esp+0x34]
    c.esp = c.esp + 0x10u;  // 001BF3ED add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_001BF473;  // 001BF3F2 jz 0x001BF473
    Push(c, 0x14u);  // 001BF3F4 push 0x14
    CallAt(c, R32(0x922928u), 0x001BF3FC);  // 001BF3F6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001BF3FC add esp, 0x04
    if (c.eax != 0) {  // 001BF401 jz 0x001BF41B
        W32(c.eax, 0x81A3A8u);  // 001BF403 mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x1B58E0u);  // 001BF409 mov dword ptr [eax+0x04], 0x1B58E0
        W32(c.eax + 0x8u, c.esi);  // 001BF410 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 001BF413 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.edi);  // 001BF416 mov [eax+0x10], edi
        goto loc_001BF41D;  // 001BF419 jmp 0x001BF41D
    }
    c.eax = 0u;  // 001BF41B xor eax, eax
loc_001BF41D:
    Push(c, 0x0u);  // 001BF41D push 0x00
    Push(c, c.eax);  // 001BF41F push eax
    Push(c, c.esi);  // 001BF420 push esi
    Push(c, 0x0u);  // 001BF421 push 0x00
    Push(c, 0x0u);  // 001BF423 push 0x00
    Push(c, 0x0u);  // 001BF425 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001BF42D);  // 001BF427 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001BF42D add esp, 0x18
    c.eax = 0x7B91738Cu;  // 001BF430 mov eax, 0x7B91738C
    Push(c, c.eax);  // 001BF435 push eax
    Push(c, c.ecx);  // 001BF436 push ecx
    c.eax = c.esp;  // 001BF437 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001BF439 mov [esp+0x30], esp
    W32(c.eax, c.ebp);  // 001BF43D mov [eax], ebp
    CallAt(c, 0x0011E570, 0x001BF444);  // 001BF43F call 0x0011E570
    Push(c, c.esi);  // 001BF444 push esi
    CallAt(c, R32(0x922210u), 0x001BF44B);  // 001BF445 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 001BF44B add esp, 0x0C
    if (c.eax == 0) goto loc_001BF473;  // 001BF450 jz 0x001BF473
    CallAt(c, R32(0x9223C4u), 0x001BF458);  // 001BF452 call [0x009223C4]
    Push(c, c.ecx);  // 001BF458 push ecx
    c.edi = c.eax;  // 001BF459 mov edi, eax
    c.eax = c.esp;  // 001BF45B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001BF45D mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001BF461 mov [eax], esi
    CallAt(c, 0x0018EF90, 0x001BF468);  // 001BF463 call 0x0018EF90
    c.esp = c.esp + 0x4u;  // 001BF468 add esp, 0x04
    c.edi = c.edi + 0x2710u;  // 001BF46B add edi, 0x2710
    W32(c.eax, c.edi);  // 001BF471 mov [eax], edi
loc_001BF473:
    Push(c, 0x3F800000u);  // 001BF473 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x001BF47D);  // 001BF478 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001BF47D add esp, 0x04
    goto loc_001BF2D0;  // 001BF480 jmp 0x001BF2D0
}

// BroScr_PainAnimByHitLocation (0018DBC0): (self, ent, quick): a pain animation picked by the hit location and stance (the anim tables at 0x8cea60..0x8ceb14), played through the script interface
void BroScr_PainAnimByHitLocation(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0018DBC0 push ecx
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 0018DBC1 mov al, byte ptr [esp+0x0C]
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 0018DBC7 push ebx
    Push(c, c.ebp);  // 0018DBC8 push ebp
    Push(c, c.esi);  // 0018DBC9 push esi
    c.esi = R32(c.esp + 0x14u);  // 0018DBCA mov esi, [esp+0x14]
    Push(c, c.edi);  // 0018DBCE push edi
    if (ua != 0) goto loc_0018DBF7;  // 0018DBCF jnz 0x0018DBF7
    Push(c, c.esi);  // 0018DBD1 push esi
    CallAt(c, R32(0x922DC0u), 0x0018DBD8);  // 0018DBD2 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 0018DBD8 add esp, 0x04
    if (c.eax == 0x70B89A4u) goto loc_0018DBF7;  // 0018DBE0 jz 0x0018DBF7
    Push(c, c.esi);  // 0018DBE2 push esi
    CallAt(c, R32(0x922DC0u), 0x0018DBE9);  // 0018DBE3 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 0018DBE9 add esp, 0x04
    if (c.eax != 0xC1165808u) goto loc_0018DEDD;  // 0018DBF1 jnz 0x0018DEDD
loc_0018DBF7:
    Push(c, c.esi);  // 0018DBF7 push esi
    CallAt(c, R32(0x922CE0u), 0x0018DBFE);  // 0018DBF8 call [0x00922CE0]
    c.ecx = c.esp;  // 0018DBFE mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0018DC00 mov [esp+0x20], esp
    Push(c, c.ecx);  // 0018DC04 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0018DC05 cvtsi2ss xmm0, eax
    c.eax = c.esp;  // 0018DC09 mov eax, esp
    W32(c.ecx, c.xmm[0].u[0]);  // 0018DC0B movss [ecx], xmm0
    W32(c.esp + 0x24u, c.esp);  // 0018DC0F mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0018DC13 mov [eax], esi
    CallAt(c, 0x00184520, 0x0018DC1A);  // 0018DC15 call 0x00184520
    Push(c, c.esi);  // 0018DC1A push esi
    CallAt(c, R32(0x922CE8u), 0x0018DC21);  // 0018DC1B call [0x00922CE8]
    c.esp = c.esp + 0xCu;  // 0018DC21 add esp, 0x0C
    if (c.eax <= 0x6DC5E695u) {  // 0018DC29 jnbe 0x0018DC9C
        if (c.eax == 0x6DC5E695u) goto loc_0018DD0C;  // 0018DC2B jz 0x0018DD0C
        if (c.eax <= 0x1A2DDF3Du) {  // 0018DC36 jnbe 0x0018DC70
            if (c.eax == 0x1A2DDF3Du) goto loc_0018DEDD;  // 0018DC38 jz 0x0018DEDD
            if (c.eax <= 0x36980Bu) {  // 0018DC43 jnbe 0x0018DC66
                if (c.eax == 0x36980Bu) goto loc_0018DD41;  // 0018DC45 jz 0x0018DD41
                if (c.eax == 0x192CEu) goto loc_0018DD5F;  // 0018DC50 jz 0x0018DD5F
                if (c.eax == 0x359844u) goto loc_0018DD41;  // 0018DC5B jz 0x0018DD41
                goto loc_0018DD86;  // 0018DC61 jmp 0x0018DD86
            }
            if (c.eax == 0x36B1A5u) goto loc_0018DEDD;  // 0018DC66 cmp eax, 0x36B1A5 / 0018DC6B jmp 0x0018DD80 / 0018DD80 jz 0x0018DEDD
            goto loc_0018DD86;
        }
        if (c.eax <= 0x3D2DC3B7u) {  // 0018DC75 jnbe 0x0018DC92
            if (c.eax == 0x3D2DC3B7u) goto loc_0018DEDD;  // 0018DC77 jz 0x0018DEDD
            if (c.eax == 0x1BB2433Du) goto loc_0018DEDD;  // 0018DC82 jz 0x0018DEDD
            if (c.eax == 0x3CB25FB7u) goto loc_0018DEDD;  // 0018DC88 cmp eax, 0x3CB25FB7 / 0018DC8D jmp 0x0018DD80 / 0018DD80 jz 0x0018DEDD
            goto loc_0018DD86;
        }
        if (c.eax == 0x6DC2DEA5u) goto loc_0018DEDD;  // 0018DC92 cmp eax, 0x6DC2DEA5 / 0018DC97 jmp 0x0018DD80 / 0018DD80 jz 0x0018DEDD
        goto loc_0018DD86;
    }
    if (c.eax > 0xBCB2520Du) goto loc_0018DD2A;  // 0018DCA1 jnbe 0x0018DD2A
    if (c.eax == 0xBCB2520Du) goto loc_0018DD5F;  // 0018DCA7 jz 0x0018DD5F
    if (c.eax > 0x9A2DD287u) goto loc_0018DD05;  // 0018DCB2 jnbe 0x0018DD05
    if (c.eax == 0x9A2DD287u) goto loc_0018DD0C;  // 0018DCB4 jz 0x0018DD0C
    if (c.eax != 0x78B45D51u) {  // 0018DCBB jz 0x0018DCC8
        if (c.eax != 0x792BC151u) goto loc_0018DD86;  // 0018DCC2 jnz 0x0018DD86
    }
    c.edi = R32(0x8CEA6Cu);  // 0018DCC8 mov edi, [0x008CEA6C]
    c.ebx = R32(0x8CEA60u);  // 0018DCCE mov ebx, [0x008CEA60]
    c.ebp = R32(0x8CEA78u);  // 0018DCD4 mov ebp, [0x008CEA78]
    c.eax = R32(0x8CEA84u);  // 0018DCDA mov eax, [0x008CEA84]
loc_0018DCDF:
    W32(c.esp + 0x1Cu, c.eax);  // 0018DCDF mov [esp+0x1C], eax
loc_0018DCE3:
    Push(c, c.esi);  // 0018DCE3 push esi
    CallAt(c, R32(0x922CD0u), 0x0018DCEA);  // 0018DCE4 call [0x00922CD0]
    c.esp = c.esp + 0x4u;  // 0018DCEA add esp, 0x04
    if (int32_t(c.eax) <= int32_t(0xC8u)) goto loc_0018DDA3;  // 0018DCF2 jle 0x0018DDA3
    LoadSS(c, 0, R32(0x83EB20u));  // 0018DCF8 movss xmm0, dword ptr [0x0083EB20]
    goto loc_0018DDC1;  // 0018DD00 jmp 0x0018DDC1
loc_0018DD05:
    if (c.eax != 0x9BB24E87u) goto loc_0018DD86;  // 0018DD0A jnz 0x0018DD86
loc_0018DD0C:
    c.ecx = R32(0x8CEAE4u);  // 0018DD0C mov ecx, [0x008CEAE4]
    c.edi = R32(0x8CEACCu);  // 0018DD12 mov edi, [0x008CEACC]
    c.ebx = R32(0x8CEAC0u);  // 0018DD18 mov ebx, [0x008CEAC0]
    c.ebp = R32(0x8CEAD8u);  // 0018DD1E mov ebp, [0x008CEAD8]
    W32(c.esp + 0x1Cu, c.ecx);  // 0018DD24 mov [esp+0x1C], ecx
    goto loc_0018DCE3;  // 0018DD28 jmp 0x0018DCE3
loc_0018DD2A:
    if (c.eax > 0xEDCBA386u) goto loc_0018DD7B;  // 0018DD2F jnbe 0x0018DD7B
    if (c.eax == 0xEDCBA386u) goto loc_0018DD5F;  // 0018DD31 jz 0x0018DD5F
    if (c.eax == 0xBD2DCE0Du) goto loc_0018DD5F;  // 0018DD38 jz 0x0018DD5F
    if (c.eax != 0xD667B8D4u) goto loc_0018DD86;  // 0018DD3F jnz 0x0018DD86
loc_0018DD41:
    c.edx = R32(0x8CEAB4u);  // 0018DD41 mov edx, [0x008CEAB4]
    c.edi = R32(0x8CEA9Cu);  // 0018DD47 mov edi, [0x008CEA9C]
    c.ebx = R32(0x8CEA90u);  // 0018DD4D mov ebx, [0x008CEA90]
    c.ebp = R32(0x8CEAA8u);  // 0018DD53 mov ebp, [0x008CEAA8]
    W32(c.esp + 0x1Cu, c.edx);  // 0018DD59 mov [esp+0x1C], edx
    goto loc_0018DCE3;  // 0018DD5D jmp 0x0018DCE3
loc_0018DD5F:
    c.edi = R32(0x8CEAFCu);  // 0018DD5F mov edi, [0x008CEAFC]
    c.ebx = R32(0x8CEAF0u);  // 0018DD65 mov ebx, [0x008CEAF0]
    c.ebp = R32(0x8CEB08u);  // 0018DD6B mov ebp, [0x008CEB08]
    c.eax = R32(0x8CEB14u);  // 0018DD71 mov eax, [0x008CEB14]
    goto loc_0018DCDF;  // 0018DD76 jmp 0x0018DCDF
loc_0018DD7B:
    if (c.eax == 0xEDCC9BB6u) goto loc_0018DEDD;  // 0018DD7B cmp eax, 0xEDCC9BB6 / 0018DD80 jz 0x0018DEDD
loc_0018DD86:
    Push(c, 0x825CACu);  // 0018DD86 push 0x825CAC
    c.ecx = c.esp + 0x20u;  // 0018DD8B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0018DD94);  // 0018DD8F call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 0018DD94 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x0018DD9D);  // 0018DD98 call 0x0011D640
    c.edi = Pop(c);  // 0018DD9D pop edi
    c.esi = Pop(c);  // 0018DD9E pop esi
    c.ebp = Pop(c);  // 0018DD9F pop ebp
    c.ebx = Pop(c);  // 0018DDA0 pop ebx
    c.ecx = Pop(c);  // 0018DDA1 pop ecx
    return Ret(c);  // 0018DDA2 ret
loc_0018DDA3:
    Push(c, c.esi);  // 0018DDA3 push esi
    CallAt(c, R32(0x922CD0u), 0x0018DDAA);  // 0018DDA4 call [0x00922CD0]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0018DDAA cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC30u));  // 0018DDAE addss xmm0, [0x0083EC30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EF78u));  // 0018DDB6 mulss xmm0, [0x0083EF78]
    c.esp = c.esp + 0x4u;  // 0018DDBE add esp, 0x04
loc_0018DDC1:
    c.ecx = R32(0x8CEA54u);  // 0018DDC1 mov ecx, [0x008CEA54]
    Push(c, 0x3DCCCCCDu);  // 0018DDC7 push 0x3DCCCCCD
    Push(c, c.ecx);  // 0018DDCC push ecx
    Push(c, c.esi);  // 0018DDCD push esi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0018DDCE movss [esp+0x1C], xmm0
    CallAt(c, R32(0x9225D4u), 0x0018DDDA);  // 0018DDD4 call [0x009225D4]
    c.edx = R32(0x922EFCu);  // 0018DDDA mov edx, [0x00922EFC]
    c.eax = R32(c.edx + 0x140u);  // 0018DDE0 mov eax, [edx+0x140]
    Push(c, 0x0u);  // 0018DDE6 push 0x00
    Push(c, 0x3F800000u);  // 0018DDE8 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 0018DDED push 0x3D4CCCCD
    Push(c, c.eax);  // 0018DDF2 push eax
    Push(c, c.edi);  // 0018DDF3 push edi
    Push(c, c.esi);  // 0018DDF4 push esi
    CallAt(c, R32(0x9225DCu), 0x0018DDFB);  // 0018DDF5 call [0x009225DC]
    c.ecx = R32(0x922EFCu);  // 0018DDFB mov ecx, [0x00922EFC]
    c.edx = R32(c.ecx + 0x13Cu);  // 0018DE01 mov edx, [ecx+0x13C]
    Push(c, 0x0u);  // 0018DE07 push 0x00
    Push(c, 0x3F800000u);  // 0018DE09 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 0018DE0E push 0x3D4CCCCD
    Push(c, c.edx);  // 0018DE13 push edx
    Push(c, c.ebx);  // 0018DE14 push ebx
    Push(c, c.esi);  // 0018DE15 push esi
    CallAt(c, R32(0x9225DCu), 0x0018DE1C);  // 0018DE16 call [0x009225DC]
    c.eax = R32(0x922EFCu);  // 0018DE1C mov eax, [0x00922EFC]
    c.ecx = R32(c.eax + 0x144u);  // 0018DE21 mov ecx, [eax+0x144]
    Push(c, 0x0u);  // 0018DE27 push 0x00
    Push(c, 0x3F800000u);  // 0018DE29 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 0018DE2E push 0x3D4CCCCD
    Push(c, c.ecx);  // 0018DE33 push ecx
    Push(c, c.ebp);  // 0018DE34 push ebp
    Push(c, c.esi);  // 0018DE35 push esi
    CallAt(c, R32(0x9225DCu), 0x0018DE3C);  // 0018DE36 call [0x009225DC]
    c.edx = R32(0x922EFCu);  // 0018DE3C mov edx, [0x00922EFC]
    c.eax = R32(c.edx + 0x148u);  // 0018DE42 mov eax, [edx+0x148]
    c.ecx = R32(c.esp + 0x70u);  // 0018DE48 mov ecx, [esp+0x70]
    c.esp = c.esp + 0x54u;  // 0018DE4C add esp, 0x54
    Push(c, 0x0u);  // 0018DE4F push 0x00
    Push(c, 0x3F800000u);  // 0018DE51 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 0018DE56 push 0x3D4CCCCD
    Push(c, c.eax);  // 0018DE5B push eax
    Push(c, c.ecx);  // 0018DE5C push ecx
    Push(c, c.esi);  // 0018DE5D push esi
    CallAt(c, R32(0x9225DCu), 0x0018DE64);  // 0018DE5E call [0x009225DC]
    LoadSS(c, 0, R32(0x83EB20u));  // 0018DE64 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x28u);  // 0018DE6C divss xmm0, [esp+0x28]
    c.edx = R32(c.esp + 0x28u);  // 0018DE72 mov edx, [esp+0x28]
    c.eax = R32(0x8CEA54u);  // 0018DE76 mov eax, [0x008CEA54]
    c.esp = c.esp + 0x18u;  // 0018DE7B add esp, 0x18
    Push(c, 0x0u);  // 0018DE7E push 0x00
    Push(c, 0x3F800000u);  // 0018DE80 push 0x3F800000
    Push(c, c.ecx);  // 0018DE85 push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0018DE86 movss [esp+0x28], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDC8u));  // 0018DE8C mulss xmm0, [0x0083EDC8]
    W32(c.esp, c.xmm[0].u[0]);  // 0018DE94 movss [esp], xmm0
    Push(c, c.edx);  // 0018DE99 push edx
    Push(c, c.eax);  // 0018DE9A push eax
    Push(c, c.esi);  // 0018DE9B push esi
    CallAt(c, R32(0x9225DCu), 0x0018DEA2);  // 0018DE9C call [0x009225DC]
    Push(c, 0x3D4CCCCDu);  // 0018DEA2 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0018DEAC);  // 0018DEA7 call 0x0011E4F0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0018DEAC movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECA0u));  // 0018DEB2 mulss xmm0, [0x0083ECA0]
    c.ecx = R32(0x8CEA54u);  // 0018DEBA mov ecx, [0x008CEA54]
    c.esp = c.esp + 0x18u;  // 0018DEC0 add esp, 0x18
    W32(c.esp, c.xmm[0].u[0]);  // 0018DEC3 movss [esp], xmm0
    Push(c, c.ecx);  // 0018DEC8 push ecx
    Push(c, c.esi);  // 0018DEC9 push esi
    CallAt(c, R32(0x9225D4u), 0x0018DED0);  // 0018DECA call [0x009225D4]
    Push(c, 0x3E4CCCCDu);  // 0018DED0 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0018DEDA);  // 0018DED5 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 0018DEDA add esp, 0x10
loc_0018DEDD:
    c.edi = Pop(c);  // 0018DEDD pop edi
    c.esi = Pop(c);  // 0018DEDE pop esi
    c.ebp = Pop(c);  // 0018DEDF pop ebp
    c.ebx = Pop(c);  // 0018DEE0 pop ebx
    c.ecx = Pop(c);  // 0018DEE1 pop ecx
    return Ret(c);  // 0018DEE2 ret
}

// BroScr_GetFriendlyChainNode (001AA3B0): (self, node): the friendly chain node the actor should use: the chain's nodes by targetname, the first unclaimed one, else -1
void BroScr_GetFriendlyChainNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001AA3B0 push 0xFFFFFFFF
    Push(c, 0x3707BCu);  // 001AA3B2 push 0x3707BC
    c.eax = R32(c.fs_base);  // 001AA3B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001AA3BD push eax
    W32(c.fs_base, c.esp);  // 001AA3BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 001AA3C5 sub esp, 0x1C
    Push(c, c.ebx);  // 001AA3C8 push ebx
    Push(c, c.ebp);  // 001AA3C9 push ebp
    Push(c, c.esi);  // 001AA3CA push esi
    Push(c, c.edi);  // 001AA3CB push edi
    c.ebp = 0u;  // 001AA3CC xor ebp, ebp
    W32(c.esp + 0x34u, c.ebp);  // 001AA3CE mov [esp+0x34], ebp
    W32(c.esp + 0x20u, c.ebp);  // 001AA3D2 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 001AA3D6 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 001AA3DA mov [esp+0x28], ebp
    c.ebx = 0u;  // 001AA3DE xor ebx, ebx
    Push(c, 0x839E3Cu);  // 001AA3E0 push 0x839E3C
    c.ecx = c.esp + 0x18u;  // 001AA3E5 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 001AA3E9 mov byte ptr [esp+0x38], 0x01
    W32(c.esp + 0x1Cu, c.ebx);  // 001AA3EE mov [esp+0x1C], ebx
    CallAt(c, 0x0011EB50, 0x001AA3F7);  // 001AA3F2 call 0x0011EB50
    Push(c, c.ebp);  // 001AA3F7 push ebp
    c.ecx = c.esp + 0x24u;  // 001AA3F8 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 001AA3FC push ecx
    c.eax = 0xA106E9BDu;  // 001AA3FD mov eax, 0xA106E9BD
    Push(c, c.eax);  // 001AA402 push eax
    c.edx = c.esp + 0x20u;  // 001AA403 lea edx, [esp+0x20]
    Push(c, c.edx);  // 001AA407 push edx
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 001AA408 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011F5D0, 0x001AA412);  // 001AA40D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001AA412 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 001AA415 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 001AA419 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x001AA423);  // 001AA41E call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 001AA423 mov ecx, [esp+0x28]
    c.eax = 0u;  // 001AA427 xor eax, eax
    c.esi = 0u;  // 001AA429 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 001AA42D setnle al
    if (c.eax == c.ebp) goto loc_001AA512;  // 001AA432 jz 0x001AA512
    c.edi = 0x1u;  // 001AA438 mov edi, 0x01
    c.ecx = c.ecx;  // 001AA43D lea ecx, [ecx]
loc_001AA440:
    if (c.esi < c.ecx) {  // 001AA442 jnb 0x001AA44D
        c.eax = R32(c.esp + 0x20u);  // 001AA444 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 001AA448 lea eax, [eax+esi*4]
        goto loc_001AA462;  // 001AA44B jmp 0x001AA462
    }
    c.ecx = c.edi + 0x3u;  // 001AA44D lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 001AA450 push ecx
    Push(c, c.edi);  // 001AA451 push edi
    c.ecx = c.esp + 0x28u;  // 001AA452 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001AA45B);  // 001AA456 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 001AA45B mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 001AA45F lea eax, [edx+esi*4]
loc_001AA462:
    c.eax = R32(c.eax);  // 001AA462 mov eax, [eax]
    Push(c, c.ecx);  // 001AA464 push ecx
    c.ecx = c.esp;  // 001AA465 mov ecx, esp
    W32(c.ecx, c.eax);  // 001AA467 mov [ecx], eax
    c.ecx = c.esp + 0x17u;  // 001AA469 lea ecx, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 001AA46D mov [esp+0x20], esp
    Push(c, c.ecx);  // 001AA471 push ecx
    CallAt(c, 0x00190210, 0x001AA477);  // 001AA472 call 0x00190210
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001AA477 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001AA479 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001AA4D6;  // 001AA47E jz 0x001AA4D6
    if (c.esi < R32(c.esp + 0x28u)) {  // 001AA484 jnb 0x001AA48F
        c.edx = R32(c.esp + 0x20u);  // 001AA486 mov edx, [esp+0x20]
        c.eax = c.edx + c.esi * 4;  // 001AA48A lea eax, [edx+esi*4]
        goto loc_001AA4A4;  // 001AA48D jmp 0x001AA4A4
    }
    c.eax = c.edi + 0x3u;  // 001AA48F lea eax, [edi+0x03]
    Push(c, c.eax);  // 001AA492 push eax
    Push(c, c.edi);  // 001AA493 push edi
    c.ecx = c.esp + 0x28u;  // 001AA494 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001AA49D);  // 001AA498 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 001AA49D mov ecx, [esp+0x20]
    c.eax = c.ecx + c.esi * 4;  // 001AA4A1 lea eax, [ecx+esi*4]
loc_001AA4A4:
    c.eax = R32(c.eax);  // 001AA4A4 mov eax, [eax]
    c.edx = c.esp + 0x40u;  // 001AA4A6 lea edx, [esp+0x40]
    Push(c, c.edx);  // 001AA4AA push edx
    Push(c, c.eax);  // 001AA4AB push eax
    CallAt(c, 0x0011DB20, 0x001AA4B1);  // 001AA4AC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001AA4B1 add esp, 0x04
    if (c.eax == c.ebp) {  // 001AA4B6 jnz 0x001AA4BD
        c.eax = 0x922E94u;  // 001AA4B8 mov eax, 0x922E94
    }
    Push(c, 0x8007A3D3u);  // 001AA4BD push 0x8007A3D3
    c.ecx = c.eax;  // 001AA4C2 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001AA4C9);  // 001AA4C4 call 0x00458DA0
    Push(c, c.eax);  // 001AA4C9 push eax
    CallAt(c, 0x0011D820, 0x001AA4CF);  // 001AA4CA call 0x0011D820
    c.esp = c.esp + 0x8u;  // 001AA4CF add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001AA4ED;  // 001AA4D4 jnz 0x001AA4ED
loc_001AA4D6:
    c.ecx = R32(c.esp + 0x28u);  // 001AA4D6 mov ecx, [esp+0x28]
    c.esi = c.esi + 1u;  // 001AA4DA inc esi
    c.eax = 0u;  // 001AA4DB xor eax, eax
    c.edi = c.edi + 1u;  // 001AA4DD inc edi
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 001AA4E0 setl al
    if (c.eax != c.ebp) goto loc_001AA440;  // 001AA4E5 jnz 0x001AA440
    goto loc_001AA512;  // 001AA4EB jmp 0x001AA512
loc_001AA4ED:
    if (c.esi >= R32(c.esp + 0x28u)) {  // 001AA4F1 jb 0x001AA504
        c.ecx = c.esi + 0x4u;  // 001AA4F3 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 001AA4F6 push ecx
        c.edx = c.esi + 0x1u;  // 001AA4F7 lea edx, [esi+0x01]
        Push(c, c.edx);  // 001AA4FA push edx
        c.ecx = c.esp + 0x28u;  // 001AA4FB lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x001AA504);  // 001AA4FF call 0x00015A90
    }
    c.eax = R32(c.esp + 0x20u);  // 001AA504 mov eax, [esp+0x20]
    c.ebx = R32(c.eax + c.esi * 4);  // 001AA508 mov ebx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 001AA50B lea eax, [eax+esi*4]
    W32(c.esp + 0x18u, c.ebx);  // 001AA50E mov [esp+0x18], ebx
loc_001AA512:
    Push(c, c.ebx);  // 001AA512 push ebx
    CallAt(c, R32(0x922214u), 0x001AA519);  // 001AA513 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001AA519 add esp, 0x04
    ua = c.eax;
    c.ecx = c.esp + 0x14u;  // 001AA51E lea ecx, [esp+0x14]
    if (ua == 0) {  // 001AA522 jnz 0x001AA5CA
        Push(c, 0x8260C0u);  // 001AA528 push 0x8260C0
        CallAt(c, 0x0011EB50, 0x001AA532);  // 001AA52D call 0x0011EB50
        c.ecx = c.esp + 0x40u;  // 001AA532 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 001AA536 push ecx
        c.edx = c.esp + 0x18u;  // 001AA537 lea edx, [esp+0x18]
        Push(c, c.edx);  // 001AA53B push edx
        c.eax = c.esp + 0x24u;  // 001AA53C lea eax, [esp+0x24]
        SetLow8(c.ebx, 0x3u);  // 001AA540 mov bl, 0x03
        Push(c, c.eax);  // 001AA542 push eax
        W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 001AA543 mov byte ptr [esp+0x40], bl
        CallAt(c, 0x0011E340, 0x001AA54C);  // 001AA547 call 0x0011E340
        Push(c, 0x826088u);  // 001AA54C push 0x826088
        Push(c, c.eax);  // 001AA551 push eax
        c.ecx = c.esp + 0x2Cu;  // 001AA552 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 001AA556 push ecx
        W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 001AA557 mov byte ptr [esp+0x4C], 0x04
        CallAt(c, 0x0011EEC0, 0x001AA561);  // 001AA55C call 0x0011EEC0
        c.esp = c.esp + 0x18u;  // 001AA561 add esp, 0x18
        c.ecx = c.esp + 0x18u;  // 001AA564 lea ecx, [esp+0x18]
        CallAt(c, 0x0011D640, 0x001AA56D);  // 001AA568 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 001AA56D lea ecx, [esp+0x1C]
        W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 001AA571 mov byte ptr [esp+0x34], bl
        CallAt(c, 0x0011D640, 0x001AA57A);  // 001AA575 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 001AA57A lea ecx, [esp+0x14]
        W8(c.esp + 0x34u, uint8_t(0x1u));  // 001AA57E mov byte ptr [esp+0x34], 0x01
        CallAt(c, 0x0011D640, 0x001AA588);  // 001AA583 call 0x0011D640
        c.eax = R32(c.esp + 0x20u);  // 001AA588 mov eax, [esp+0x20]
        ua = c.eax; ub = c.ebp;
        c.esi = R32(c.esp + 0x3Cu);  // 001AA58E mov esi, [esp+0x3C]
        W32(c.esi, c.ebp);  // 001AA592 mov [esi], ebp
        W8(c.esp + 0x34u, uint8_t(0x0u));  // 001AA594 mov byte ptr [esp+0x34], 0x00
        if (ua != ub) {  // 001AA599 jz 0x001AA5A4
            Push(c, c.eax);  // 001AA59B push eax
            CallAt(c, 0x002F5E10, 0x001AA5A1);  // 001AA59C call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 001AA5A1 add esp, 0x04
        }
        c.ecx = c.esp + 0x40u;  // 001AA5A4 lea ecx, [esp+0x40]
        W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 001AA5A8 mov dword ptr [esp+0x34], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x001AA5B5);  // 001AA5B0 call 0x0011D640
        c.eax = c.esi;  // 001AA5B5 mov eax, esi
        c.ecx = R32(c.esp + 0x2Cu);  // 001AA5B7 mov ecx, [esp+0x2C]
        W32(c.fs_base, c.ecx);  // 001AA5BB mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 001AA5C2 pop edi
        c.esi = Pop(c);  // 001AA5C3 pop esi
        c.ebp = Pop(c);  // 001AA5C4 pop ebp
        c.ebx = Pop(c);  // 001AA5C5 pop ebx
        c.esp = c.esp + 0x28u;  // 001AA5C6 add esp, 0x28
        return Ret(c);  // 001AA5C9 ret
    }
    Push(c, 0x82DDA8u);  // 001AA5CA push 0x82DDA8
    CallAt(c, 0x0011EB50, 0x001AA5D4);  // 001AA5CF call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 001AA5D4 lea edx, [esp+0x1C]
    SetLow8(c.ebx, 0x5u);  // 001AA5D8 mov bl, 0x05
    Push(c, c.edx);  // 001AA5DA push edx
    c.ecx = c.esp + 0x1Cu;  // 001AA5DB lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 001AA5DF mov byte ptr [esp+0x38], bl
    CallAt(c, 0x00119E50, 0x001AA5E8);  // 001AA5E3 call 0x00119E50
    Push(c, c.ebp);  // 001AA5E8 push ebp
    Push(c, c.ebp);  // 001AA5E9 push ebp
    c.ecx = c.esp + 0x1Cu;  // 001AA5EA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001AA5EE push ecx
    Push(c, c.eax);  // 001AA5EF push eax
    W8(c.esp + 0x44u, uint8_t(0x6u));  // 001AA5F0 mov byte ptr [esp+0x44], 0x06
    CallAt(c, R32(0x9221CCu), 0x001AA5FB);  // 001AA5F5 call [0x009221CC]
    c.esi = c.eax;  // 001AA5FB mov esi, eax
    c.esp = c.esp + 0x10u;  // 001AA5FD add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 001AA603 lea ecx, [esp+0x1C]
    if (c.esi == 0xFFFFFFFFu) c.esi = c.ebp;  // 001AA600 cmp esi, 0xFFFFFFFF / 001AA607 cmovz esi, ebp
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 001AA60A mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x001AA613);  // 001AA60E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 001AA613 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 001AA617 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x001AA621);  // 001AA61C call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 001AA621 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebp;
    c.edi = R32(c.esp + 0x3Cu);  // 001AA627 mov edi, [esp+0x3C]
    W32(c.edi, c.esi);  // 001AA62B mov [edi], esi
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 001AA62D mov byte ptr [esp+0x34], 0x00
    if (ua != ub) {  // 001AA632 jz 0x001AA63D
        Push(c, c.eax);  // 001AA634 push eax
        CallAt(c, 0x002F5E10, 0x001AA63A);  // 001AA635 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001AA63A add esp, 0x04
    }
    c.ecx = c.esp + 0x40u;  // 001AA63D lea ecx, [esp+0x40]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 001AA641 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001AA64E);  // 001AA649 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 001AA64E mov ecx, [esp+0x2C]
    c.eax = c.edi;  // 001AA652 mov eax, edi
    c.edi = Pop(c);  // 001AA654 pop edi
    c.esi = Pop(c);  // 001AA655 pop esi
    c.ebp = Pop(c);  // 001AA656 pop ebp
    W32(c.fs_base, c.ecx);  // 001AA657 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001AA65E pop ebx
    c.esp = c.esp + 0x28u;  // 001AA65F add esp, 0x28
    return Ret(c);  // 001AA662 ret
}

// BroScr_FriendlyChatTriggers (00138760): (level): the friendly chat triggers set up: each trigger with the chat key gets its chat lines and its thread
void BroScr_FriendlyChatTriggers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00138760 push 0xFFFFFFFF
    Push(c, 0x36BE72u);  // 00138762 push 0x36BE72
    c.eax = R32(c.fs_base);  // 00138767 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013876D push eax
    W32(c.fs_base, c.esp);  // 0013876E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00138775 sub esp, 0x24
    Push(c, c.ebx);  // 00138778 push ebx
    Push(c, c.ebp);  // 00138779 push ebp
    Push(c, c.esi);  // 0013877A push esi
    Push(c, c.edi);  // 0013877B push edi
    c.edi = 0u;  // 0013877C xor edi, edi
    W32(c.esp + 0x28u, c.edi);  // 0013877E mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 00138782 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 00138786 mov [esp+0x30], edi
    c.eax = c.esp + 0x14u;  // 0013878A lea eax, [esp+0x14]
    Push(c, c.eax);  // 0013878E push eax
    c.ecx = c.esp + 0x4Cu;  // 0013878F lea ecx, [esp+0x4C]
    W32(c.esp + 0x40u, c.edi);  // 00138793 mov [esp+0x40], edi
    CallAt(c, 0x00119EF0, 0x0013879C);  // 00138797 call 0x00119EF0
    Push(c, c.edi);  // 0013879C push edi
    c.ecx = c.esp + 0x14u;  // 0013879D lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 001387A1 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D5D0, 0x001387AB);  // 001387A6 call 0x0011D5D0
    Push(c, 0x831F60u);  // 001387AB push 0x831F60
    Push(c, c.ecx);  // 001387B0 push ecx
    c.ecx = R32(c.esp + 0x50u);  // 001387B1 mov ecx, [esp+0x50]
    c.eax = c.esp;  // 001387B5 mov eax, esp
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 001387B7 mov byte ptr [esp+0x44], 0x02
    W32(c.esp + 0x2Cu, c.esp);  // 001387BC mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 001387C0 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x001387C7);  // 001387C2 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 001387C7 add esp, 0x08
    c.esi = 0u;  // 001387CA xor esi, esi
    W32(c.esp + 0x48u, c.esi);  // 001387CC mov [esp+0x48], esi
loc_001387D0:
    if (c.esi > 0x4u) goto loc_00138806;  // 001387D3 jnbe 0x00138806
    switch (R32(c.esi * 4 + 0x138A24u)) {  // 001387D5 jmp [esi*4+0x138A24]
    case 0x1387DCu: goto loc_001387DC;
    case 0x1387E3u: goto loc_001387E3;
    case 0x1387EAu: goto loc_001387EA;
    case 0x1387F1u: goto loc_001387F1;
    case 0x1387F8u: goto loc_001387F8;
    default: return Jump(c, R32(c.esi * 4 + 0x138A24u));
    }
loc_001387DC:
    Push(c, 0x832270u);  // 001387DC push 0x832270
    goto loc_001387FD;  // 001387E1 jmp 0x001387FD
loc_001387E3:
    Push(c, 0x839E64u);  // 001387E3 push 0x839E64
    goto loc_001387FD;  // 001387E8 jmp 0x001387FD
loc_001387EA:
    Push(c, 0x83AA4Cu);  // 001387EA push 0x83AA4C
    goto loc_001387FD;  // 001387EF jmp 0x001387FD
loc_001387F1:
    Push(c, 0x83AA3Cu);  // 001387F1 push 0x83AA3C
    goto loc_001387FD;  // 001387F6 jmp 0x001387FD
loc_001387F8:
    Push(c, 0x83AA2Cu);  // 001387F8 push 0x83AA2C
loc_001387FD:
    c.ecx = c.esp + 0x14u;  // 001387FD lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x00138806);  // 00138801 call 0x0011DD20
loc_00138806:
    Push(c, c.edi);  // 00138806 push edi
    c.edx = c.esp + 0x2Cu;  // 00138807 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0013880B push edx
    c.eax = 0xA106E9BDu;  // 0013880C mov eax, 0xA106E9BD
    Push(c, c.eax);  // 00138811 push eax
    c.eax = c.esp + 0x1Cu;  // 00138812 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00138816 push eax
    CallAt(c, 0x0011F5D0, 0x0013881C);  // 00138817 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x40u);  // 0013881C mov ecx, [esp+0x40]
    c.eax = 0u;  // 00138820 xor eax, eax
    c.esp = c.esp + 0x10u;  // 00138822 add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00138827 setnle al
    if (c.eax == c.edi) goto loc_001389C2;  // 0013882C jz 0x001389C2
    c.esi = 0x1u;  // 00138832 mov esi, 0x01
loc_00138837:
    c.ebp = c.esi - 0x1u;  // 00138837 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0013883C jnb 0x00138846
        c.ecx = R32(c.esp + 0x28u);  // 0013883E mov ecx, [esp+0x28]
        c.ecx = c.ecx + c.edi;  // 00138842 add ecx, edi
        goto loc_0013885B;  // 00138844 jmp 0x0013885B
    }
    c.edx = c.esi + 0x3u;  // 00138846 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00138849 push edx
    Push(c, c.esi);  // 0013884A push esi
    c.ecx = c.esp + 0x30u;  // 0013884B lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00138854);  // 0013884F call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 00138854 mov eax, [esp+0x28]
    c.ecx = c.edi + c.eax * 1;  // 00138858 lea ecx, [edi+eax*1]
loc_0013885B:
    c.edx = c.esp + 0x18u;  // 0013885B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0013885F push edx
    CallAt(c, 0x00119EF0, 0x00138865);  // 00138860 call 0x00119EF0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x18u;  // 00138868 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0013886C setz bl
    CallAt(c, 0x0011D640, 0x00138874);  // 0013886F call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_001389A4;  // 00138876 jnz 0x001389A4
    if (c.ebp < R32(c.esp + 0x30u)) {  // 00138880 jnb 0x0013888B
        c.eax = R32(c.esp + 0x28u);  // 00138882 mov eax, [esp+0x28]
        c.ecx = c.edi + c.eax * 1;  // 00138886 lea ecx, [edi+eax*1]
        goto loc_001388A0;  // 00138889 jmp 0x001388A0
    }
    c.ecx = c.esi + 0x3u;  // 0013888B lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0013888E push ecx
    Push(c, c.esi);  // 0013888F push esi
    c.ecx = c.esp + 0x30u;  // 00138890 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00138899);  // 00138894 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 00138899 mov edx, [esp+0x28]
    c.ecx = c.edi + c.edx * 1;  // 0013889D lea ecx, [edi+edx*1]
loc_001388A0:
    c.eax = c.esp + 0x1Cu;  // 001388A0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 001388A4 push eax
    CallAt(c, 0x00119EF0, 0x001388AA);  // 001388A5 call 0x00119EF0
    Push(c, 0x824724u);  // 001388AA push 0x824724
    Push(c, c.eax);  // 001388AF push eax
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 001388B0 mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011D7C0, 0x001388BA);  // 001388B5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001388BA add esp, 0x08
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001388BD mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 001388BF neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // sbb bl, bl (neg bl: carry when bl was not 0)
    c.ecx = c.esp + 0x1Cu;  // 001388C3 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 001388C7 inc bl
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 001388C9 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x001388D3);  // 001388CE call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_001389A4;  // 001388D5 jnz 0x001389A4
    if (c.ebp < R32(c.esp + 0x30u)) {  // 001388DF jnb 0x001388E9
        c.ecx = R32(c.esp + 0x28u);  // 001388E1 mov ecx, [esp+0x28]
        c.ecx = c.ecx + c.edi;  // 001388E5 add ecx, edi
        goto loc_001388FE;  // 001388E7 jmp 0x001388FE
    }
    c.edx = c.esi + 0x3u;  // 001388E9 lea edx, [esi+0x03]
    Push(c, c.edx);  // 001388EC push edx
    Push(c, c.esi);  // 001388ED push esi
    c.ecx = c.esp + 0x30u;  // 001388EE lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x001388F7);  // 001388F2 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 001388F7 mov eax, [esp+0x28]
    c.ecx = c.edi + c.eax * 1;  // 001388FB lea ecx, [edi+eax*1]
loc_001388FE:
    c.edx = c.esp + 0x20u;  // 001388FE lea edx, [esp+0x20]
    Push(c, c.edx);  // 00138902 push edx
    CallAt(c, 0x00119E50, 0x00138908);  // 00138903 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x20u;  // 0013890B lea ecx, [esp+0x20]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0013890F setz bl
    CallAt(c, 0x0011D640, 0x00138917);  // 00138912 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_001389A4;  // 00138919 jnz 0x001389A4
    if (c.ebp < R32(c.esp + 0x30u)) {  // 00138923 jnb 0x0013892E
        c.eax = R32(c.esp + 0x28u);  // 00138925 mov eax, [esp+0x28]
        c.ecx = c.edi + c.eax * 1;  // 00138929 lea ecx, [edi+eax*1]
        goto loc_00138943;  // 0013892C jmp 0x00138943
    }
    c.ecx = c.esi + 0x3u;  // 0013892E lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00138931 push ecx
    Push(c, c.esi);  // 00138932 push esi
    c.ecx = c.esp + 0x30u;  // 00138933 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0013893C);  // 00138937 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 0013893C mov edx, [esp+0x28]
    c.ecx = c.edi + c.edx * 1;  // 00138940 lea ecx, [edi+edx*1]
loc_00138943:
    c.eax = c.esp + 0x24u;  // 00138943 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00138947 push eax
    CallAt(c, 0x00119E50, 0x0013894D);  // 00138948 call 0x00119E50
    c.ecx = c.esp + 0x14u;  // 0013894D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00138951 push ecx
    Push(c, c.eax);  // 00138952 push eax
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 00138953 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D820, 0x0013895D);  // 00138958 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0013895D add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 00138960 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00138964 mov bl, al
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 00138966 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x00138970);  // 0013896B call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001389A4;  // 00138972 jz 0x001389A4
    if (c.ebp < R32(c.esp + 0x30u)) {  // 00138978 jnb 0x00138983
        c.edx = R32(c.esp + 0x28u);  // 0013897A mov edx, [esp+0x28]
        c.eax = c.edi + c.edx * 1;  // 0013897E lea eax, [edi+edx*1]
        goto loc_00138998;  // 00138981 jmp 0x00138998
    }
    c.eax = c.esi + 0x3u;  // 00138983 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00138986 push eax
    Push(c, c.esi);  // 00138987 push esi
    c.ecx = c.esp + 0x30u;  // 00138988 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00138991);  // 0013898C call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 00138991 mov ecx, [esp+0x28]
    c.eax = c.edi + c.ecx * 1;  // 00138995 lea eax, [edi+ecx*1]
loc_00138998:
    c.eax = R32(c.eax);  // 00138998 mov eax, [eax]
    Push(c, c.eax);  // 0013899A push eax
    CallAt(c, R32(0x922540u), 0x001389A1);  // 0013899B call [0x00922540]
    c.esp = c.esp + 0x4u;  // 001389A1 add esp, 0x04
loc_001389A4:
    c.ecx = R32(c.esp + 0x30u);  // 001389A4 mov ecx, [esp+0x30]
    c.esi = c.esi + 1u;  // 001389A8 inc esi
    c.eax = 0u;  // 001389A9 xor eax, eax
    c.edi = c.edi + 0x4u;  // 001389AB add edi, 0x04
    c.edx = c.esi - 0x1u;  // 001389AE lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 001389B3 setl al
    if (c.eax != 0) goto loc_00138837;  // 001389B8 jnz 0x00138837
    c.esi = R32(c.esp + 0x48u);  // 001389BE mov esi, [esp+0x48]
loc_001389C2:
    c.esi = c.esi + 1u;  // 001389C2 inc esi
    c.eax = 0u;  // 001389C3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x5u)) ? 1u : 0u);  // 001389C8 setl al
    c.edi = 0u;  // 001389CB xor edi, edi
    W32(c.esp + 0x48u, c.esi);  // 001389CD mov [esp+0x48], esi
    if (c.eax != c.edi) goto loc_001387D0;  // 001389D3 jnz 0x001387D0
    c.ecx = c.esp + 0x10u;  // 001389D9 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 001389DD mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x001389E7);  // 001389E2 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 001389E7 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 001389EB mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x001389F5);  // 001389F0 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 001389F5 mov eax, [esp+0x28]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 001389FB mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 00138A03 jz 0x00138A0E
        Push(c, c.eax);  // 00138A05 push eax
        CallAt(c, 0x002F5E10, 0x00138A0B);  // 00138A06 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00138A0B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 00138A0E mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 00138A12 pop edi
    c.esi = Pop(c);  // 00138A13 pop esi
    c.ebp = Pop(c);  // 00138A14 pop ebp
    W32(c.fs_base, c.ecx);  // 00138A15 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00138A1C pop ebx
    c.esp = c.esp + 0x30u;  // 00138A1D add esp, 0x30
    return Ret(c);  // 00138A20 ret
}

// BroScr_AddFollowers (00158AA0): (leader, followers): each follower in the array given the leader as its follow target and its follower thread started
void BroScr_AddFollowers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00158AA0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00158AA1 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 00158AA5 push ebp
    Push(c, c.esi);  // 00158AA6 push esi
    Push(c, c.edi);  // 00158AA7 push edi
    Push(c, c.ebx);  // 00158AA8 push ebx
    CallAt(c, 0x0011DB20, 0x00158AAE);  // 00158AA9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00158AAE add esp, 0x04
    if (c.eax == 0) {  // 00158AB3 jnz 0x00158ABA
        c.eax = 0x922E94u;  // 00158AB5 mov eax, 0x922E94
    }
    Push(c, 0xAEAE4E0Bu);  // 00158ABA push 0xAEAE4E0B
    c.ecx = c.eax;  // 00158ABF mov ecx, eax
    CallAt(c, 0x0017C400, 0x00158AC6);  // 00158AC1 call 0x0017C400
    c.ecx = R32(c.eax + 0x8u);  // 00158AC6 mov ecx, [eax+0x08]
    if (c.ecx == 0) goto loc_00158D2D;  // 00158ACB jz 0x00158D2D
    c.ebp = R32(c.esp + 0x18u);  // 00158AD1 mov ebp, [esp+0x18]
    c.edi = 0u;  // 00158AD5 xor edi, edi
loc_00158AD7:
    Push(c, c.ebx);  // 00158AD7 push ebx
    CallAt(c, 0x0011DB20, 0x00158ADD);  // 00158AD8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00158ADD add esp, 0x04
    if (c.eax == 0) {  // 00158AE2 jnz 0x00158AE9
        c.eax = 0x922E94u;  // 00158AE4 mov eax, 0x922E94
    }
    Push(c, 0xDECA7F50u);  // 00158AE9 push 0xDECA7F50
    c.ecx = c.eax;  // 00158AEE mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00158AF5);  // 00158AF0 call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 00158AF5 mov eax, [eax+0x08]
    c.ecx = 0u;  // 00158AF8 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 00158AFC setl cl
    Push(c, c.ebx);  // 00158AFF push ebx
    c.eax = c.ecx;  // 00158B00 mov eax, ecx
    if (c.eax != 0) {  // 00158B04 jz 0x00158B4C
        CallAt(c, 0x0011DB20, 0x00158B0B);  // 00158B06 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00158B0B add esp, 0x04
        if (c.eax == 0) {  // 00158B10 jnz 0x00158B17
            c.eax = 0x922E94u;  // 00158B12 mov eax, 0x922E94
        }
        Push(c, 0xDECA7F50u);  // 00158B17 push 0xDECA7F50
        c.ecx = c.eax;  // 00158B1C mov ecx, eax
        CallAt(c, 0x0045CD50, 0x00158B23);  // 00158B1E call 0x0045CD50
        c.esi = c.eax;  // 00158B23 mov esi, eax
        if (c.edi >= R32(c.esi + 0x8u)) {  // 00158B28 jb 0x00158B39
            c.eax = c.edi + 0x1u;  // 00158B2A lea eax, [edi+0x01]
            c.ecx = c.eax + 0x3u;  // 00158B2D lea ecx, [eax+0x03]
            Push(c, c.ecx);  // 00158B30 push ecx
            Push(c, c.eax);  // 00158B31 push eax
            c.ecx = c.esi;  // 00158B32 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00158B39);  // 00158B34 call 0x00015A90
        }
        c.edx = R32(c.esi);  // 00158B39 mov edx, [esi]
        c.ecx = R32(c.edx + c.edi * 4);  // 00158B3B mov ecx, [edx+edi*4]
        ua = c.ecx; ub = c.ebp;
        c.eax = c.edx + c.edi * 4;  // 00158B40 lea eax, [edx+edi*4]
        if (ua == ub) goto loc_00158D2D;  // 00158B43 jz 0x00158D2D
        c.edi = c.edi + 1u;  // 00158B49 inc edi
        goto loc_00158AD7;  // 00158B4A jmp 0x00158AD7
    }
    CallAt(c, 0x0011DB20, 0x00158B51);  // 00158B4C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00158B51 add esp, 0x04
    if (c.eax == 0) {  // 00158B56 jnz 0x00158B5D
        c.eax = 0x922E94u;  // 00158B58 mov eax, 0x922E94
    }
    Push(c, 0xDECA7F50u);  // 00158B5D push 0xDECA7F50
    c.ecx = c.eax;  // 00158B62 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00158B69);  // 00158B64 call 0x0045CD50
    c.edi = R32(c.eax + 0x8u);  // 00158B69 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 00158B6C push ebp
    CallAt(c, 0x0011DB20, 0x00158B72);  // 00158B6D call 0x0011DB20
    c.esi = c.eax;  // 00158B72 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00158B74 add esp, 0x04
    if (c.esi == 0) {  // 00158B79 jnz 0x00158B80
        c.esi = 0x922E94u;  // 00158B7B mov esi, 0x922E94
    }
    Push(c, 0x185CAC5Bu);  // 00158B80 push 0x185CAC5B
    c.ecx = c.esi;  // 00158B85 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00158B8C);  // 00158B87 call 0x0011DB70
    if (c.eax == 0) {  // 00158B8E jnz 0x00158BA2
        c.eax = R32(0x922EC0u);  // 00158B90 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00158B95 push eax
        Push(c, 0x185CAC5Bu);  // 00158B96 push 0x185CAC5B
        c.ecx = c.esi;  // 00158B9B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00158BA2);  // 00158B9D call 0x0011EA10
    }
    W32(c.eax, c.edi);  // 00158BA2 mov [eax], edi
    c.eax = c.esp + 0x18u;  // 00158BA4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00158BA8 push eax
    Push(c, c.ebx);  // 00158BA9 push ebx
    CallAt(c, 0x0011DB20, 0x00158BAF);  // 00158BAA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00158BAF add esp, 0x04
    if (c.eax == 0) {  // 00158BB4 jnz 0x00158BBB
        c.eax = 0x922E94u;  // 00158BB6 mov eax, 0x922E94
    }
    Push(c, 0xDECA7F50u);  // 00158BBB push 0xDECA7F50
    c.ecx = c.eax;  // 00158BC0 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00158BC7);  // 00158BC2 call 0x0045CD50
    c.ecx = c.eax;  // 00158BC7 mov ecx, eax
    CallAt(c, 0x00015B50, 0x00158BCE);  // 00158BC9 call 0x00015B50
    Push(c, c.ecx);  // 00158BCE push ecx
    W32(c.esp + 0x18u, c.esp);  // 00158BCF mov [esp+0x18], esp
    c.eax = c.esp;  // 00158BD3 mov eax, esp
    c.ecx = c.esp + 0x18u;  // 00158BD5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00158BD9 push ecx
    W32(c.eax, c.ebx);  // 00158BDA mov [eax], ebx
    CallAt(c, 0x0012CD20, 0x00158BE1);  // 00158BDC call 0x0012CD20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00158BE1 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00158BE3 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_00158C5D;  // 00158BE8 jnz 0x00158C5D
    Push(c, 0xCu);  // 00158BEA push 0x0C
    CallAt(c, R32(0x922928u), 0x00158BF2);  // 00158BEC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00158BF2 add esp, 0x04
    if (c.eax != 0) {  // 00158BF7 jz 0x00158C0B
        W32(c.eax, 0x7F5BA0u);  // 00158BF9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x156AC0u);  // 00158BFF mov dword ptr [eax+0x04], 0x156AC0
        W32(c.eax + 0x8u, c.ebx);  // 00158C06 mov [eax+0x08], ebx
        goto loc_00158C0D;  // 00158C09 jmp 0x00158C0D
    }
    c.eax = 0u;  // 00158C0B xor eax, eax
loc_00158C0D:
    Push(c, 0x0u);  // 00158C0D push 0x00
    Push(c, c.eax);  // 00158C0F push eax
    Push(c, c.ebx);  // 00158C10 push ebx
    Push(c, 0x0u);  // 00158C11 push 0x00
    Push(c, 0x0u);  // 00158C13 push 0x00
    Push(c, 0x0u);  // 00158C15 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00158C1D);  // 00158C17 call [0x0092216C]
    Push(c, 0xCu);  // 00158C1D push 0x0C
    CallAt(c, R32(0x922928u), 0x00158C25);  // 00158C1F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00158C25 add esp, 0x1C
    if (c.eax != 0) {  // 00158C2A jz 0x00158C3E
        W32(c.eax, 0x7F5BA0u);  // 00158C2C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x151CD0u);  // 00158C32 mov dword ptr [eax+0x04], 0x151CD0
        W32(c.eax + 0x8u, c.ebx);  // 00158C39 mov [eax+0x08], ebx
        goto loc_00158C40;  // 00158C3C jmp 0x00158C40
    }
    c.eax = 0u;  // 00158C3E xor eax, eax
loc_00158C40:
    Push(c, 0x0u);  // 00158C40 push 0x00
    Push(c, c.eax);  // 00158C42 push eax
    Push(c, c.ebx);  // 00158C43 push ebx
    Push(c, 0x0u);  // 00158C44 push 0x00
    Push(c, 0x0u);  // 00158C46 push 0x00
    Push(c, 0x0u);  // 00158C48 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00158C50);  // 00158C4A call [0x0092216C]
    Push(c, 0x3D4CCCCDu);  // 00158C50 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00158C5A);  // 00158C55 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00158C5A add esp, 0x1C
loc_00158C5D:
    Push(c, 0x10u);  // 00158C5D push 0x10
    CallAt(c, R32(0x922928u), 0x00158C65);  // 00158C5F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00158C65 add esp, 0x04
    if (c.eax != 0) {  // 00158C6A jz 0x00158C81
        W32(c.eax, 0x7F4A28u);  // 00158C6C mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x14A670u);  // 00158C72 mov dword ptr [eax+0x04], 0x14A670
        W32(c.eax + 0x8u, c.ebx);  // 00158C79 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebp);  // 00158C7C mov [eax+0x0C], ebp
        goto loc_00158C83;  // 00158C7F jmp 0x00158C83
    }
    c.eax = 0u;  // 00158C81 xor eax, eax
loc_00158C83:
    Push(c, 0x0u);  // 00158C83 push 0x00
    Push(c, c.eax);  // 00158C85 push eax
    Push(c, c.ebx);  // 00158C86 push ebx
    Push(c, 0x0u);  // 00158C87 push 0x00
    Push(c, 0x0u);  // 00158C89 push 0x00
    Push(c, 0x0u);  // 00158C8B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00158C93);  // 00158C8D call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00158C93 add esp, 0x14
    W32(c.esp + 0x18u, c.esp);  // 00158C96 mov [esp+0x18], esp
    c.eax = c.esp;  // 00158C9A mov eax, esp
    c.edx = c.esp + 0x18u;  // 00158C9C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00158CA0 push edx
    W32(c.eax, c.ebx);  // 00158CA1 mov [eax], ebx
    CallAt(c, 0x0012EB20, 0x00158CA8);  // 00158CA3 call 0x0012EB20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00158CA8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00158CAA add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 00158CAF jz 0x00158CF4
        Push(c, c.ebx);  // 00158CB1 push ebx
        CallAt(c, 0x0011DB20, 0x00158CB7);  // 00158CB2 call 0x0011DB20
        c.esi = c.eax;  // 00158CB7 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00158CB9 add esp, 0x04
        if (c.esi == 0) {  // 00158CBE jnz 0x00158CC5
            c.esi = 0x922E94u;  // 00158CC0 mov esi, 0x922E94
        }
        Push(c, 0x262B2A4Bu);  // 00158CC5 push 0x262B2A4B
        c.ecx = c.esi;  // 00158CCA mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00158CD1);  // 00158CCC call 0x0011DB70
        if (c.eax == 0) {  // 00158CD3 jnz 0x00158CEF
            SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00158CD5 mov al, byte ptr [0x00922ED0]
            W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 00158CDA mov byte ptr [esp+0x14], al
            c.ecx = R32(c.esp + 0x14u);  // 00158CDE mov ecx, [esp+0x14]
            Push(c, c.ecx);  // 00158CE2 push ecx
            Push(c, 0x262B2A4Bu);  // 00158CE3 push 0x262B2A4B
            c.ecx = c.esi;  // 00158CE8 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00158CEF);  // 00158CEA call 0x0011EA10
        }
        if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00158D2D;  // 00158CF2 jnz 0x00158D2D
    }
    Push(c, 0x10u);  // 00158CF4 push 0x10
    CallAt(c, R32(0x922928u), 0x00158CFC);  // 00158CF6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00158CFC add esp, 0x04
    if (c.eax != 0) {  // 00158D01 jz 0x00158D18
        W32(c.eax, 0x7F4A28u);  // 00158D03 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x151E70u);  // 00158D09 mov dword ptr [eax+0x04], 0x151E70
        W32(c.eax + 0x8u, c.ebx);  // 00158D10 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebp);  // 00158D13 mov [eax+0x0C], ebp
        goto loc_00158D1A;  // 00158D16 jmp 0x00158D1A
    }
    c.eax = 0u;  // 00158D18 xor eax, eax
loc_00158D1A:
    Push(c, 0x0u);  // 00158D1A push 0x00
    Push(c, c.eax);  // 00158D1C push eax
    Push(c, c.ebx);  // 00158D1D push ebx
    Push(c, 0x0u);  // 00158D1E push 0x00
    Push(c, 0x0u);  // 00158D20 push 0x00
    Push(c, 0x0u);  // 00158D22 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00158D2A);  // 00158D24 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00158D2A add esp, 0x18
loc_00158D2D:
    c.edi = Pop(c);  // 00158D2D pop edi
    c.esi = Pop(c);  // 00158D2E pop esi
    c.ebp = Pop(c);  // 00158D2F pop ebp
    c.ebx = Pop(c);  // 00158D30 pop ebx
    return Ret(c);  // 00158D31 ret
}

// BroScr_GetNonSentientsByGroupname (0013C150): (out, groupname): every entity of the group that is not a sentient, collected into the out array
void BroScr_GetNonSentientsByGroupname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    bool z = false;  // the zero flag the two ways into 0x13C3B3 leave
    Push(c, 0xFFFFFFFFu);  // 0013C150 push 0xFFFFFFFF
    Push(c, 0x36C1B9u);  // 0013C152 push 0x36C1B9
    c.eax = R32(c.fs_base);  // 0013C157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013C15D push eax
    W32(c.fs_base, c.esp);  // 0013C15E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0013C165 sub esp, 0x1C
    Push(c, c.ebx);  // 0013C168 push ebx
    Push(c, c.ebp);  // 0013C169 push ebp
    Push(c, c.esi);  // 0013C16A push esi
    Push(c, c.edi);  // 0013C16B push edi
    c.edi = 0u;  // 0013C16C xor edi, edi
    W32(c.esp + 0x34u, c.edi);  // 0013C16E mov [esp+0x34], edi
    W32(c.esp + 0x20u, c.edi);  // 0013C172 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 0013C176 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 0013C17A mov [esp+0x28], edi
    Push(c, c.edi);  // 0013C17E push edi
    c.ecx = c.esp + 0x24u;  // 0013C17F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0013C183 push ecx
    c.eax = 0x2D36ED4Eu;  // 0013C184 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0013C189 push eax
    c.edx = c.esp + 0x48u;  // 0013C18A lea edx, [esp+0x48]
    Push(c, c.edx);  // 0013C18E push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0013C18F mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x0013C199);  // 0013C194 call 0x0011F5D0
    c.ebx = 0u;  // 0013C199 xor ebx, ebx
    c.esp = c.esp + 0x10u;  // 0013C19B add esp, 0x10
    W32(c.esp + 0x14u, c.ebx);  // 0013C19E mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.edi);  // 0013C1A2 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 0013C1A6 mov [esp+0x1C], edi
    c.ecx = R32(c.esp + 0x28u);  // 0013C1AA mov ecx, [esp+0x28]
    c.eax = 0u;  // 0013C1AE xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0013C1B2 setnle al
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 0013C1B5 mov byte ptr [esp+0x34], 0x02
    if (c.eax == c.edi) goto loc_0013C24F;  // 0013C1BC jz 0x0013C24F
    c.esi = 0x1u;  // 0013C1C2 mov esi, 0x01
loc_0013C1C7:
    c.ebp = c.esi - 0x1u;  // 0013C1C7 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0013C1CC jnb 0x0013C1D6
        c.eax = R32(c.esp + 0x20u);  // 0013C1CE mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 0013C1D2 add eax, edi
        goto loc_0013C1EB;  // 0013C1D4 jmp 0x0013C1EB
    }
    c.ecx = c.esi + 0x3u;  // 0013C1D6 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0013C1D9 push ecx
    Push(c, c.esi);  // 0013C1DA push esi
    c.ecx = c.esp + 0x28u;  // 0013C1DB lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0013C1E4);  // 0013C1DF call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0013C1E4 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 0013C1E8 lea eax, [edi+edx*1]
loc_0013C1EB:
    c.eax = R32(c.eax);  // 0013C1EB mov eax, [eax]
    Push(c, c.eax);  // 0013C1ED push eax
    CallAt(c, R32(0x922220u), 0x0013C1F4);  // 0013C1EE call [0x00922220]
    c.esp = c.esp + 0x4u;  // 0013C1F4 add esp, 0x04
    if (c.eax != 0) goto loc_0013C22C;  // 0013C1F9 jnz 0x0013C22C
    if (c.ebp < R32(c.esp + 0x28u)) {  // 0013C1FF jnb 0x0013C209
        c.eax = R32(c.esp + 0x20u);  // 0013C201 mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 0013C205 add eax, edi
        goto loc_0013C21E;  // 0013C207 jmp 0x0013C21E
    }
    c.ecx = c.esi + 0x3u;  // 0013C209 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0013C20C push ecx
    Push(c, c.esi);  // 0013C20D push esi
    c.ecx = c.esp + 0x28u;  // 0013C20E lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0013C217);  // 0013C212 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0013C217 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 0013C21B lea eax, [edi+edx*1]
loc_0013C21E:
    Push(c, c.eax);  // 0013C21E push eax
    c.ecx = c.esp + 0x18u;  // 0013C21F lea ecx, [esp+0x18]
    CallAt(c, 0x00015B50, 0x0013C228);  // 0013C223 call 0x00015B50
    c.ebx = R32(c.esp + 0x14u);  // 0013C228 mov ebx, [esp+0x14]
loc_0013C22C:
    c.ecx = R32(c.esp + 0x28u);  // 0013C22C mov ecx, [esp+0x28]
    c.esi = c.esi + 1u;  // 0013C230 inc esi
    c.edx = 0u;  // 0013C231 xor edx, edx
    c.eax = c.esi - 0x1u;  // 0013C233 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0013C236 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0013C23B setl dl
    c.eax = c.edx;  // 0013C23E mov eax, edx
    if (c.eax != 0) goto loc_0013C1C7;  // 0013C242 jnz 0x0013C1C7
    c.ebp = R32(c.esp + 0x1Cu);  // 0013C244 mov ebp, [esp+0x1C]
    if (int32_t(c.ebp) >= int32_t(0x1u)) goto loc_0013C26C;  // 0013C24B jnl 0x0013C26C
    c.edi = 0u;  // 0013C24D xor edi, edi
loc_0013C24F:
    ua = c.ebx; ub = c.edi;
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0013C251 mov byte ptr [esp+0x34], 0x01
    if (ua != ub) {  // 0013C256 jz 0x0013C261
        Push(c, c.ebx);  // 0013C258 push ebx
        CallAt(c, 0x002F5E10, 0x0013C25E);  // 0013C259 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013C25E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 0013C261 mov eax, [esp+0x20]
    z = c.eax == c.edi;  // 0013C265 cmp eax, edi
    goto loc_0013C3B3;  // 0013C267 jmp 0x0013C3B3
loc_0013C26C:
    c.edx = R32(c.esp + 0x40u);  // 0013C26C mov edx, [esp+0x40]
    c.esi = 0u;  // 0013C270 xor esi, esi
    c.eax = 0u;  // 0013C272 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.esi)) ? 1u : 0u);  // 0013C276 setnle al
    W32(c.esp + 0x10u, c.esi);  // 0013C279 mov [esp+0x10], esi
    if (c.eax == c.esi) goto loc_0013C39B;  // 0013C27F jz 0x0013C39B
loc_0013C285:
    if (c.esi >= c.ebp) {  // 0013C287 jb 0x0013C2A2
        c.eax = c.esi + 0x4u;  // 0013C289 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0013C28C push eax
        c.ecx = c.esi + 0x1u;  // 0013C28D lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0013C290 push ecx
        c.ecx = c.esp + 0x1Cu;  // 0013C291 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0013C29A);  // 0013C295 call 0x00015A90
        c.ebx = R32(c.esp + 0x14u);  // 0013C29A mov ebx, [esp+0x14]
        c.ebp = R32(c.esp + 0x1Cu);  // 0013C29E mov ebp, [esp+0x1C]
    }
    c.edi = c.ebx + c.esi * 4;  // 0013C2A2 lea edi, [ebx+esi*4]
    c.eax = c.edi;  // 0013C2A5 mov eax, edi
    c.edx = R32(c.eax);  // 0013C2A7 mov edx, [eax]
    Push(c, c.edx);  // 0013C2A9 push edx
    CallAt(c, 0x0011DB20, 0x0013C2AF);  // 0013C2AA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0013C2AF add esp, 0x04
    if (c.eax == 0) {  // 0013C2B4 jnz 0x0013C2BB
        c.eax = 0x922E94u;  // 0013C2B6 mov eax, 0x922E94
    }
    Push(c, 0x78063481u);  // 0013C2BB push 0x78063481
    c.ecx = c.eax;  // 0013C2C0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0013C2C7);  // 0013C2C2 call 0x0011DB70
    if (c.eax != 0) {  // 0013C2C9 jz 0x0013C2D5
        c.eax = R32(c.eax);  // 0013C2CB mov eax, [eax]
        if (c.eax != R32(0x922EC0u)) goto loc_0013C319;  // 0013C2D3 jnz 0x0013C319
    }
    if (c.esi >= c.ebp) {  // 0013C2D7 jb 0x0013C2F5
        c.eax = c.esi + 0x4u;  // 0013C2D9 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0013C2DC push eax
        c.ecx = c.esi + 0x1u;  // 0013C2DD lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0013C2E0 push ecx
        c.ecx = c.esp + 0x1Cu;  // 0013C2E1 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0013C2EA);  // 0013C2E5 call 0x00015A90
        c.ebx = R32(c.esp + 0x14u);  // 0013C2EA mov ebx, [esp+0x14]
        c.ebp = R32(c.esp + 0x1Cu);  // 0013C2EE mov ebp, [esp+0x1C]
        c.edi = c.ebx + c.esi * 4;  // 0013C2F2 lea edi, [ebx+esi*4]
    }
    c.eax = c.edi;  // 0013C2F5 mov eax, edi
    c.edx = R32(c.eax);  // 0013C2F7 mov edx, [eax]
    Push(c, c.edx);  // 0013C2F9 push edx
    CallAt(c, 0x0011DB20, 0x0013C2FF);  // 0013C2FA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0013C2FF add esp, 0x04
    if (c.eax == 0) {  // 0013C304 jnz 0x0013C30B
        c.eax = 0x922E94u;  // 0013C306 mov eax, 0x922E94
    }
    Push(c, 0x0u);  // 0013C30B push 0x00
    Push(c, 0x78063481u);  // 0013C30D push 0x78063481
    c.ecx = c.eax;  // 0013C312 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x0013C319);  // 0013C314 call 0x0011EA10
loc_0013C319:
    if (c.esi >= c.ebp) {  // 0013C31B jb 0x0013C339
        c.eax = c.esi + 0x4u;  // 0013C31D lea eax, [esi+0x04]
        Push(c, c.eax);  // 0013C320 push eax
        c.ecx = c.esi + 0x1u;  // 0013C321 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0013C324 push ecx
        c.ecx = c.esp + 0x1Cu;  // 0013C325 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0013C32E);  // 0013C329 call 0x00015A90
        c.ebx = R32(c.esp + 0x14u);  // 0013C32E mov ebx, [esp+0x14]
        c.ebp = R32(c.esp + 0x1Cu);  // 0013C332 mov ebp, [esp+0x1C]
        c.edi = c.ebx + c.esi * 4;  // 0013C336 lea edi, [ebx+esi*4]
    }
    c.edx = R32(c.edi);  // 0013C339 mov edx, [edi]
    Push(c, c.edx);  // 0013C33B push edx
    CallAt(c, 0x0011DB20, 0x0013C341);  // 0013C33C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0013C341 add esp, 0x04
    if (c.eax == 0) {  // 0013C346 jnz 0x0013C34D
        c.eax = 0x922E94u;  // 0013C348 mov eax, 0x922E94
    }
    c.edi = c.eax;  // 0013C34D mov edi, eax
    Push(c, 0x78063481u);  // 0013C34F push 0x78063481
    c.ecx = c.edi;  // 0013C354 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0013C35B);  // 0013C356 call 0x0011DB70
    if (c.eax != 0) {  // 0013C35D jz 0x0013C363
        c.eax = R32(c.eax);  // 0013C35F mov eax, [eax]
        goto loc_0013C368;  // 0013C361 jmp 0x0013C368
    }
    c.eax = R32(0x922EC0u);  // 0013C363 mov eax, [0x00922EC0]
loc_0013C368:
    c.eax = c.eax + 1u;  // 0013C368 inc eax
    Push(c, c.eax);  // 0013C369 push eax
    Push(c, 0x78063481u);  // 0013C36A push 0x78063481
    c.ecx = c.edi;  // 0013C36F mov ecx, edi
    CallAt(c, 0x0011EA10, 0x0013C376);  // 0013C371 call 0x0011EA10
    c.esi = c.esi + 1u;  // 0013C376 inc esi
    if (int32_t(c.esi) >= int32_t(c.ebp)) {  // 0013C379 jl 0x0013C37D
        c.esi = 0u;  // 0013C37B xor esi, esi
    }
    c.eax = R32(c.esp + 0x10u);  // 0013C37D mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0x40u);  // 0013C381 mov edx, [esp+0x40]
    c.eax = c.eax + 1u;  // 0013C385 inc eax
    c.ecx = 0u;  // 0013C386 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 0013C38A setl cl
    W32(c.esp + 0x10u, c.eax);  // 0013C38D mov [esp+0x10], eax
    c.eax = c.ecx;  // 0013C391 mov eax, ecx
    if (c.eax != 0) goto loc_0013C285;  // 0013C395 jnz 0x0013C285
loc_0013C39B:
    ua = c.ebx;
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0013C39D mov byte ptr [esp+0x34], 0x01
    if (ua != 0) {  // 0013C3A2 jz 0x0013C3AD
        Push(c, c.ebx);  // 0013C3A4 push ebx
        CallAt(c, 0x002F5E10, 0x0013C3AA);  // 0013C3A5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013C3AA add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 0013C3AD mov eax, [esp+0x20]
    z = c.eax == 0;  // 0013C3B1 test eax, eax
loc_0013C3B3:
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 0013C3B3 mov byte ptr [esp+0x34], 0x00
    if (z) goto loc_0013C3C3;  // 0013C3B8 jz 0x0013C3C3
    Push(c, c.eax);  // 0013C3BA push eax
    CallAt(c, 0x002F5E10, 0x0013C3C0);  // 0013C3BB call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0013C3C0 add esp, 0x04
loc_0013C3C3:
    c.ecx = c.esp + 0x3Cu;  // 0013C3C3 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0013C3C7 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013C3D4);  // 0013C3CF call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 0013C3D4 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 0013C3D8 pop edi
    c.esi = Pop(c);  // 0013C3D9 pop esi
    c.ebp = Pop(c);  // 0013C3DA pop ebp
    c.ebx = Pop(c);  // 0013C3DB pop ebx
    W32(c.fs_base, c.ecx);  // 0013C3DC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0013C3E3 add esp, 0x28
    return Ret(c);  // 0013C3E6 ret
}

// BroScr_CycleTargetsThread (001A5100): (self, targets): cycles the turret's target through the array: each living target is aimed at for a while, then the next
void BroScr_CycleTargetsThread(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001A5100 push 0xFFFFFFFF
    Push(c, 0x3702DDu);  // 001A5102 push 0x3702DD
    c.eax = R32(c.fs_base);  // 001A5107 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001A510D push eax
    W32(c.fs_base, c.esp);  // 001A510E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 001A5115 sub esp, 0x14
    Push(c, c.ebx);  // 001A5118 push ebx
    Push(c, c.ebp);  // 001A5119 push ebp
    Push(c, c.esi);  // 001A511A push esi
    Push(c, c.edi);  // 001A511B push edi
    c.ebp = R32(c.esp + 0x34u);  // 001A511C mov ebp, [esp+0x34]
    Push(c, 0x831F60u);  // 001A5120 push 0x831F60
    Push(c, c.ecx);  // 001A5125 push ecx
    c.eax = c.esp;  // 001A5126 mov eax, esp
    c.ebx = 0u;  // 001A5128 xor ebx, ebx
    W32(c.esp + 0x34u, c.ebx);  // 001A512A mov [esp+0x34], ebx
    W32(c.esp + 0x18u, c.esp);  // 001A512E mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 001A5132 mov [eax], ebp
    CallAt(c, 0x0011D930, 0x001A5139);  // 001A5134 call 0x0011D930
    c.edi = R32(c.esp + 0x48u);  // 001A5139 mov edi, [esp+0x48]
    c.eax = 0u;  // 001A513D xor eax, eax
    c.esp = c.esp + 0x8u;  // 001A513F add esp, 0x08
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 001A5144 setnle al
    W32(c.esp + 0x34u, c.eax);  // 001A5147 mov [esp+0x34], eax
    goto loc_001A5150;  // 001A514B jmp 0x001A5150
loc_001A5150:
    c.ecx = 0u;  // 001A5150 xor ecx, ecx
    W32(c.esp + 0x18u, c.ecx);  // 001A5152 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.ebx);  // 001A5156 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 001A515A mov [esp+0x20], ebx
    c.eax = R32(c.esp + 0x34u);  // 001A515E mov eax, [esp+0x34]
    c.esi = 0u;  // 001A5162 xor esi, esi
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 001A5166 mov byte ptr [esp+0x2C], 0x01
    if (ua == ub) goto loc_001A51A3;  // 001A516B jz 0x001A51A3
    c.ecx = c.ecx;  // 001A516D lea ecx, [ecx]
loc_001A5170:
    if (c.esi < R32(c.esp + 0x20u)) {  // 001A5174 jnb 0x001A517B
        c.eax = c.ecx + c.esi * 1;  // 001A5176 lea eax, [ecx+esi*1]
        goto loc_001A5195;  // 001A5179 jmp 0x001A5195
    }
    c.eax = c.esi + 0x1u;  // 001A517B lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 001A517E lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 001A5181 push ecx
    Push(c, c.eax);  // 001A5182 push eax
    c.ecx = c.esp + 0x20u;  // 001A5183 lea ecx, [esp+0x20]
    CallAt(c, 0x0017BAA0, 0x001A518C);  // 001A5187 call 0x0017BAA0
    c.edx = R32(c.esp + 0x18u);  // 001A518C mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 1;  // 001A5190 lea eax, [edx+esi*1]
    c.ecx = c.edx;  // 001A5193 mov ecx, edx
loc_001A5195:
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 001A5195 mov byte ptr [eax], bl
    c.esi = c.esi + 1u;  // 001A5197 inc esi
    c.eax = 0u;  // 001A5198 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 001A519C setl al
    if (c.eax != c.ebx) goto loc_001A5170;  // 001A51A1 jnz 0x001A5170
loc_001A51A3:
    ua = R32(c.esp + 0x34u); ub = c.ebx;
    W32(c.esp + 0x10u, c.ebx);  // 001A51A7 mov [esp+0x10], ebx
    if (ua == ub) goto loc_001A539D;  // 001A51AB jz 0x001A539D
loc_001A51B1:
    Push(c, c.ebp);  // 001A51B1 push ebp
    CallAt(c, 0x0011DB20, 0x001A51B7);  // 001A51B2 call 0x0011DB20
    c.edi = c.eax;  // 001A51B7 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001A51B9 add esp, 0x04
    if (c.edi == c.ebx) {  // 001A51BE jnz 0x001A51C5
        c.edi = 0x922E94u;  // 001A51C0 mov edi, 0x922E94
    }
    Push(c, 0x99CB8902u);  // 001A51C5 push 0x99CB8902
    c.ecx = c.edi;  // 001A51CA mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001A51D1);  // 001A51CC call 0x0011DB70
    c.esi = c.eax;  // 001A51D1 mov esi, eax
    if (c.esi == c.ebx) {  // 001A51D5 jnz 0x001A51EB
        c.eax = R32(0x922EC0u);  // 001A51D7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A51DC push eax
        Push(c, 0x99CB8902u);  // 001A51DD push 0x99CB8902
        c.ecx = c.edi;  // 001A51E2 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001A51E9);  // 001A51E4 call 0x0011EA10
        c.esi = c.eax;  // 001A51E9 mov esi, eax
    }
    c.edi = R32(c.esp + 0x40u);  // 001A51EB mov edi, [esp+0x40]
    Push(c, c.edi);  // 001A51EF push edi
    CallAt(c, R32(0x92222Cu), 0x001A51F6);  // 001A51F0 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001A51F6 add esp, 0x04
    Push(c, 0x825FECu);  // 001A51F9 push 0x825FEC
    Push(c, c.ecx);  // 001A51FE push ecx
    W32(c.esi, c.eax);  // 001A51FF mov [esi], eax
    c.eax = c.esp;  // 001A5201 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001A5203 mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 001A5207 mov [eax], ebp
    CallAt(c, 0x0011E750, 0x001A520E);  // 001A5209 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 001A520E add esp, 0x08
loc_001A5211:
    Push(c, c.ebp);  // 001A5211 push ebp
    CallAt(c, 0x0011DB20, 0x001A5217);  // 001A5212 call 0x0011DB20
    c.esi = c.eax;  // 001A5217 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A5219 add esp, 0x04
    if (c.esi == c.ebx) {  // 001A521E jnz 0x001A5225
        c.esi = 0x922E94u;  // 001A5220 mov esi, 0x922E94
    }
    Push(c, 0x99CB8902u);  // 001A5225 push 0x99CB8902
    c.ecx = c.esi;  // 001A522A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A5231);  // 001A522C call 0x0011DB70
    if (c.eax == c.ebx) {  // 001A5233 jnz 0x001A5247
        c.eax = R32(0x922EC0u);  // 001A5235 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A523A push eax
        Push(c, 0x99CB8902u);  // 001A523B push 0x99CB8902
        c.ecx = c.esi;  // 001A5240 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A5247);  // 001A5242 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 001A5247 mov esi, [eax]
    if (c.esi >= R32(c.esp + 0x20u)) {  // 001A524D jb 0x001A5260
        c.ecx = c.esi + 0x4u;  // 001A524F lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 001A5252 push ecx
        c.edx = c.esi + 0x1u;  // 001A5253 lea edx, [esi+0x01]
        Push(c, c.edx);  // 001A5256 push edx
        c.ecx = c.esp + 0x20u;  // 001A5257 lea ecx, [esp+0x20]
        CallAt(c, 0x0017BAA0, 0x001A5260);  // 001A525B call 0x0017BAA0
    }
    c.eax = R32(c.esp + 0x18u);  // 001A5260 mov eax, [esp+0x18]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.esi * 1)));  // 001A5264 mov cl, byte ptr [eax+esi*1]
    c.eax = c.eax + c.esi;  // 001A5267 add eax, esi
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.ebp);  // 001A526B push ebp
    if (ua != ub) {  // 001A526C jz 0x001A5327
        CallAt(c, 0x0011DB20, 0x001A5277);  // 001A5272 call 0x0011DB20
        c.esi = c.eax;  // 001A5277 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001A5279 add esp, 0x04
        if (c.esi == c.ebx) {  // 001A527E jnz 0x001A5285
            c.esi = 0x922E94u;  // 001A5280 mov esi, 0x922E94
        }
        Push(c, 0x99CB8902u);  // 001A5285 push 0x99CB8902
        c.ecx = c.esi;  // 001A528A mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001A5291);  // 001A528C call 0x0011DB70
        if (c.eax == c.ebx) {  // 001A5293 jnz 0x001A52A7
            c.eax = R32(0x922EC0u);  // 001A5295 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001A529A push eax
            Push(c, 0x99CB8902u);  // 001A529B push 0x99CB8902
            c.ecx = c.esi;  // 001A52A0 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001A52A7);  // 001A52A2 call 0x0011EA10
        }
        c.esi = R32(c.eax);  // 001A52A7 mov esi, [eax]
        c.esi = c.esi + 1u;  // 001A52A9 inc esi
        Push(c, c.ebp);  // 001A52AA push ebp
        W32(c.eax, c.esi);  // 001A52AB mov [eax], esi
        CallAt(c, 0x0011DB20, 0x001A52B2);  // 001A52AD call 0x0011DB20
        c.esi = c.eax;  // 001A52B2 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001A52B4 add esp, 0x04
        if (c.esi == c.ebx) {  // 001A52B9 jnz 0x001A52C0
            c.esi = 0x922E94u;  // 001A52BB mov esi, 0x922E94
        }
        Push(c, 0x99CB8902u);  // 001A52C0 push 0x99CB8902
        c.ecx = c.esi;  // 001A52C5 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001A52CC);  // 001A52C7 call 0x0011DB70
        if (c.eax == c.ebx) {  // 001A52CE jnz 0x001A52E2
            c.eax = R32(0x922EC0u);  // 001A52D0 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001A52D5 push eax
            Push(c, 0x99CB8902u);  // 001A52D6 push 0x99CB8902
            c.ecx = c.esi;  // 001A52DB mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001A52E2);  // 001A52DD call 0x0011EA10
        }
        if (int32_t(R32(c.eax)) < int32_t(c.edi)) goto loc_001A5211;  // 001A52E4 jl 0x001A5211
        Push(c, c.ebp);  // 001A52EA push ebp
        CallAt(c, 0x0011DB20, 0x001A52F0);  // 001A52EB call 0x0011DB20
        c.esi = c.eax;  // 001A52F0 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001A52F2 add esp, 0x04
        if (c.esi == c.ebx) {  // 001A52F7 jnz 0x001A52FE
            c.esi = 0x922E94u;  // 001A52F9 mov esi, 0x922E94
        }
        Push(c, 0x99CB8902u);  // 001A52FE push 0x99CB8902
        c.ecx = c.esi;  // 001A5303 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001A530A);  // 001A5305 call 0x0011DB70
        if (c.eax == c.ebx) {  // 001A530C jnz 0x001A5320
            c.eax = R32(0x922EC0u);  // 001A530E mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001A5313 push eax
            Push(c, 0x99CB8902u);  // 001A5314 push 0x99CB8902
            c.ecx = c.esi;  // 001A5319 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001A5320);  // 001A531B call 0x0011EA10
        }
        W32(c.eax, c.ebx);  // 001A5320 mov [eax], ebx
        goto loc_001A5211;  // 001A5322 jmp 0x001A5211
    }
    CallAt(c, 0x0011DB20, 0x001A532C);  // 001A5327 call 0x0011DB20
    c.esi = c.eax;  // 001A532C mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A532E add esp, 0x04
    if (c.esi == c.ebx) {  // 001A5333 jnz 0x001A533A
        c.esi = 0x922E94u;  // 001A5335 mov esi, 0x922E94
    }
    Push(c, 0x99CB8902u);  // 001A533A push 0x99CB8902
    c.ecx = c.esi;  // 001A533F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A5346);  // 001A5341 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001A5348 jnz 0x001A535C
        c.eax = R32(0x922EC0u);  // 001A534A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A534F push eax
        Push(c, 0x99CB8902u);  // 001A5350 push 0x99CB8902
        c.ecx = c.esi;  // 001A5355 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A535C);  // 001A5357 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 001A535C mov esi, [eax]
    if (c.esi >= R32(c.esp + 0x20u)) {  // 001A5362 jb 0x001A5375
        c.edx = c.esi + 0x4u;  // 001A5364 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001A5367 push edx
        c.eax = c.esi + 0x1u;  // 001A5368 lea eax, [esi+0x01]
        Push(c, c.eax);  // 001A536B push eax
        c.ecx = c.esp + 0x20u;  // 001A536C lea ecx, [esp+0x20]
        CallAt(c, 0x0017BAA0, 0x001A5375);  // 001A5370 call 0x0017BAA0
    }
    c.ecx = R32(c.esp + 0x18u);  // 001A5375 mov ecx, [esp+0x18]
    c.eax = c.esi + c.ecx * 1;  // 001A5379 lea eax, [esi+ecx*1]
    W8(c.eax, uint8_t(0x1u));  // 001A537C mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x10u);  // 001A537F mov eax, [esp+0x10]
    c.eax = c.eax + 1u;  // 001A5383 inc eax
    c.edx = 0u;  // 001A5384 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 001A5388 setl dl
    W32(c.esp + 0x10u, c.eax);  // 001A538B mov [esp+0x10], eax
    c.eax = c.edx;  // 001A538F mov eax, edx
    if (c.eax != c.ebx) goto loc_001A51B1;  // 001A5393 jnz 0x001A51B1
    c.edi = R32(c.esp + 0x40u);  // 001A5399 mov edi, [esp+0x40]
loc_001A539D:
    ua = c.ecx; ub = c.ebx;
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 001A539F mov byte ptr [esp+0x2C], bl
    if (ua == ub) goto loc_001A5150;  // 001A53A3 jz 0x001A5150
    Push(c, c.ecx);  // 001A53A9 push ecx
    CallAt(c, 0x002F5E10, 0x001A53AF);  // 001A53AA call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001A53AF add esp, 0x04
    goto loc_001A5150;  // 001A53B2 jmp 0x001A5150
}

// BroScr_AnyAliveAITouching (001A8590): (out, trigger): whether any living AI touches the trigger: 1 or 0 stored at out
void BroScr_AnyAliveAITouching(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    bool z = false;  // the zero flag the two ways into 0x1A87D8 leave
    Push(c, 0xFFFFFFFFu);  // 001A8590 push 0xFFFFFFFF
    Push(c, 0x3706C4u);  // 001A8592 push 0x3706C4
    c.eax = R32(c.fs_base);  // 001A8597 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001A859D push eax
    W32(c.fs_base, c.esp);  // 001A859E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 001A85A5 sub esp, 0x18
    Push(c, c.esi);  // 001A85A8 push esi
    Push(c, c.edi);  // 001A85A9 push edi
    c.eax = R32(c.esp + 0x34u);  // 001A85AA mov eax, [esp+0x34]
    c.edi = 0u;  // 001A85AE xor edi, edi
    Push(c, c.eax);  // 001A85B0 push eax
    W32(c.esp + 0x2Cu, c.edi);  // 001A85B1 mov [esp+0x2C], edi
    CallAt(c, R32(0x922214u), 0x001A85BB);  // 001A85B5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A85BB add esp, 0x04
    if (c.eax == 0) {  // 001A85C0 jnz 0x001A85EC
        c.esi = R32(c.esp + 0x30u);  // 001A85C2 mov esi, [esp+0x30]
        c.ecx = c.esp + 0x38u;  // 001A85C6 lea ecx, [esp+0x38]
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 001A85CA mov byte ptr [esi], al
        W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 001A85CC mov dword ptr [esp+0x28], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x001A85D9);  // 001A85D4 call 0x0011D640
        c.edi = Pop(c);  // 001A85D9 pop edi
        c.eax = c.esi;  // 001A85DA mov eax, esi
        c.esi = Pop(c);  // 001A85DC pop esi
        c.ecx = R32(c.esp + 0x18u);  // 001A85DD mov ecx, [esp+0x18]
        W32(c.fs_base, c.ecx);  // 001A85E1 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x24u;  // 001A85E8 add esp, 0x24
        return Ret(c);  // 001A85EB ret
    }
    Push(c, c.ebx);  // 001A85EC push ebx
    W32(c.esp + 0xCu, c.edi);  // 001A85ED mov [esp+0x0C], edi
    W32(c.esp + 0x10u, c.edi);  // 001A85F1 mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 001A85F5 mov [esp+0x14], edi
    c.ebx = 0u;  // 001A85F9 xor ebx, ebx
    W32(c.esp + 0x18u, c.edi);  // 001A85FB mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 001A85FF mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.ebx);  // 001A8603 mov [esp+0x20], ebx
    c.ecx = c.esp + 0x3Cu;  // 001A8607 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001A860B push ecx
    c.edx = c.esp + 0x10u;  // 001A860C lea edx, [esp+0x10]
    Push(c, c.edx);  // 001A8610 push edx
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 001A8611 mov byte ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9223D0u), 0x001A861C);  // 001A8616 call [0x009223D0]
    c.ecx = R32(c.esp + 0x1Cu);  // 001A861C mov ecx, [esp+0x1C]
    c.eax = 0u;  // 001A8620 xor eax, eax
    c.esp = c.esp + 0x8u;  // 001A8622 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 001A8627 setnle al
    if (c.eax == c.edi) goto loc_001A87B5;  // 001A862C jz 0x001A87B5
    c.esi = 0x1u;  // 001A8632 mov esi, 0x01
    Push(c, c.ebp);  // 001A8637 push ebp
loc_001A8638:
    c.ebp = c.esi - 0x1u;  // 001A8638 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 001A863D jnb 0x001A8647
        c.eax = R32(c.esp + 0x10u);  // 001A863F mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 001A8643 add eax, edi
        goto loc_001A865C;  // 001A8645 jmp 0x001A865C
    }
    c.ecx = c.esi + 0x3u;  // 001A8647 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 001A864A push ecx
    Push(c, c.esi);  // 001A864B push esi
    c.ecx = c.esp + 0x18u;  // 001A864C lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x001A8655);  // 001A8650 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 001A8655 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 001A8659 lea eax, [edi+edx*1]
loc_001A865C:
    c.ecx = R32(c.esp + 0x3Cu);  // 001A865C mov ecx, [esp+0x3C]
    c.eax = R32(c.eax);  // 001A8660 mov eax, [eax]
    Push(c, c.ecx);  // 001A8662 push ecx
    Push(c, c.eax);  // 001A8663 push eax
    CallAt(c, R32(0x922530u), 0x001A866A);  // 001A8664 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 001A866A add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001A873C;  // 001A866F jz 0x001A873C
    if (c.ebp < R32(c.esp + 0x18u)) {  // 001A8679 jnb 0x001A8684
        c.edx = R32(c.esp + 0x10u);  // 001A867B mov edx, [esp+0x10]
        c.eax = c.edi + c.edx * 1;  // 001A867F lea eax, [edi+edx*1]
        goto loc_001A8699;  // 001A8682 jmp 0x001A8699
    }
    c.eax = c.esi + 0x3u;  // 001A8684 lea eax, [esi+0x03]
    Push(c, c.eax);  // 001A8687 push eax
    Push(c, c.esi);  // 001A8688 push esi
    c.ecx = c.esp + 0x18u;  // 001A8689 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x001A8692);  // 001A868D call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 001A8692 mov ecx, [esp+0x10]
    c.eax = c.edi + c.ecx * 1;  // 001A8696 lea eax, [edi+ecx*1]
loc_001A8699:
    c.eax = R32(c.eax);  // 001A8699 mov eax, [eax]
    Push(c, c.eax);  // 001A869B push eax
    CallAt(c, R32(0x922210u), 0x001A86A2);  // 001A869C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001A86A2 add esp, 0x04
    if (c.eax == 0) goto loc_001A873C;  // 001A86A7 jz 0x001A873C
    c.eax = R32(c.esp + 0x20u);  // 001A86AD mov eax, [esp+0x20]
    ua = c.eax;
    c.eax = R32(c.esp + 0x18u);  // 001A86B3 mov eax, [esp+0x18]
    if (ua != 0) goto loc_001A86FB;  // 001A86B7 jnz 0x001A86FB
    if (c.ebp < c.eax) {  // 001A86BB jnb 0x001A86C6
        c.edx = R32(c.esp + 0x10u);  // 001A86BD mov edx, [esp+0x10]
        c.ebp = c.edi + c.edx * 1;  // 001A86C1 lea ebp, [edi+edx*1]
        goto loc_001A86DB;  // 001A86C4 jmp 0x001A86DB
    }
    c.eax = c.esi + 0x3u;  // 001A86C6 lea eax, [esi+0x03]
    Push(c, c.eax);  // 001A86C9 push eax
    Push(c, c.esi);  // 001A86CA push esi
    c.ecx = c.esp + 0x18u;  // 001A86CB lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x001A86D4);  // 001A86CF call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 001A86D4 mov ecx, [esp+0x10]
    c.ebp = c.edi + c.ecx * 1;  // 001A86D8 lea ebp, [edi+ecx*1]
loc_001A86DB:
    if (int32_t(c.ebx) == 0) {  // 001A86DD jnbe 0x001A86F0
        Push(c, 0x4u);  // 001A86DF push 0x04
        Push(c, 0x1u);  // 001A86E1 push 0x01
        c.ecx = c.esp + 0x24u;  // 001A86E3 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x001A86EC);  // 001A86E7 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 001A86EC mov ebx, [esp+0x24]
    }
    c.edx = R32(c.ebp);  // 001A86F0 mov edx, [ebp]
    c.eax = R32(c.esp + 0x1Cu);  // 001A86F3 mov eax, [esp+0x1C]
    W32(c.eax, c.edx);  // 001A86F7 mov [eax], edx
    goto loc_001A873C;  // 001A86F9 jmp 0x001A873C
loc_001A86FB:
    if (c.ebp < c.eax) {  // 001A86FD jnb 0x001A8708
        c.ecx = R32(c.esp + 0x10u);  // 001A86FF mov ecx, [esp+0x10]
        c.ebp = c.edi + c.ecx * 1;  // 001A8703 lea ebp, [edi+ecx*1]
        goto loc_001A871D;  // 001A8706 jmp 0x001A871D
    }
    c.edx = c.esi + 0x3u;  // 001A8708 lea edx, [esi+0x03]
    Push(c, c.edx);  // 001A870B push edx
    Push(c, c.esi);  // 001A870C push esi
    c.ecx = c.esp + 0x18u;  // 001A870D lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x001A8716);  // 001A8711 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 001A8716 mov eax, [esp+0x10]
    c.ebp = c.edi + c.eax * 1;  // 001A871A lea ebp, [edi+eax*1]
loc_001A871D:
    c.ecx = c.ebx + 0x4u;  // 001A871D lea ecx, [ebx+0x04]
    Push(c, c.ecx);  // 001A8720 push ecx
    c.edx = c.ebx + 0x1u;  // 001A8721 lea edx, [ebx+0x01]
    Push(c, c.edx);  // 001A8724 push edx
    c.ecx = c.esp + 0x24u;  // 001A8725 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x001A872E);  // 001A8729 call 0x00015A90
    c.eax = R32(c.ebp);  // 001A872E mov eax, [ebp]
    c.ecx = R32(c.esp + 0x1Cu);  // 001A8731 mov ecx, [esp+0x1C]
    W32(c.ecx + c.ebx * 4, c.eax);  // 001A8735 mov [ecx+ebx*4], eax
    c.ebx = R32(c.esp + 0x24u);  // 001A8738 mov ebx, [esp+0x24]
loc_001A873C:
    c.ecx = R32(c.esp + 0x18u);  // 001A873C mov ecx, [esp+0x18]
    c.esi = c.esi + 1u;  // 001A8740 inc esi
    c.eax = 0u;  // 001A8741 xor eax, eax
    c.edi = c.edi + 0x4u;  // 001A8743 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 001A8746 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 001A874B setl al
    if (c.eax != 0) goto loc_001A8638;  // 001A8750 jnz 0x001A8638
    c.eax = R32(c.esp + 0x20u);  // 001A8756 mov eax, [esp+0x20]
    ua = c.eax;
    c.ebp = Pop(c);  // 001A875C pop ebp
    if (ua == 0) goto loc_001A87B3;  // 001A875D jz 0x001A87B3
    c.eax = 0u;  // 001A875F xor eax, eax
    c.esi = 0u;  // 001A8761 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 001A8765 setnle al
    if (c.eax == 0) goto loc_001A87B3;  // 001A876A jz 0x001A87B3
    c.esp = c.esp;  // 001A876C lea esp, [esp]
loc_001A8770:
    if (c.esi < c.ebx) {  // 001A8772 jnb 0x001A877D
        c.eax = R32(c.esp + 0x18u);  // 001A8774 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 001A8778 lea eax, [eax+esi*4]
        goto loc_001A8799;  // 001A877B jmp 0x001A8799
    }
    c.eax = c.esi + 0x1u;  // 001A877D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 001A8780 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 001A8783 push ecx
    Push(c, c.eax);  // 001A8784 push eax
    c.ecx = c.esp + 0x20u;  // 001A8785 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x001A878E);  // 001A8789 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 001A878E mov edx, [esp+0x18]
    c.ebx = R32(c.esp + 0x20u);  // 001A8792 mov ebx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 001A8796 lea eax, [edx+esi*4]
loc_001A8799:
    c.eax = R32(c.eax);  // 001A8799 mov eax, [eax]
    Push(c, c.eax);  // 001A879B push eax
    CallAt(c, R32(0x922210u), 0x001A87A2);  // 001A879C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001A87A2 add esp, 0x04
    if (c.eax != 0) goto loc_001A880D;  // 001A87A7 jnz 0x001A880D
    c.esi = c.esi + 1u;  // 001A87A9 inc esi
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 001A87AC setl al
    if (c.eax != 0) goto loc_001A8770;  // 001A87B1 jnz 0x001A8770
loc_001A87B3:
    c.edi = 0u;  // 001A87B3 xor edi, edi
loc_001A87B5:
    c.eax = R32(c.esp + 0x18u);  // 001A87B5 mov eax, [esp+0x18]
    ua = c.eax; ub = c.edi;
    c.esi = R32(c.esp + 0x34u);  // 001A87BB mov esi, [esp+0x34]
    W8(c.esi, uint8_t(0x0u));  // 001A87BF mov byte ptr [esi], 0x00
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 001A87C2 mov byte ptr [esp+0x2C], 0x01
    if (ua != ub) {  // 001A87C7 jz 0x001A87D2
        Push(c, c.eax);  // 001A87C9 push eax
        CallAt(c, 0x002F5E10, 0x001A87CF);  // 001A87CA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001A87CF add esp, 0x04
    }
    c.eax = R32(c.esp + 0xCu);  // 001A87D2 mov eax, [esp+0x0C]
    z = c.eax == c.edi;  // 001A87D6 cmp eax, edi
loc_001A87D8:
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 001A87D8 mov byte ptr [esp+0x2C], 0x00
    if (z) goto loc_001A87E8;  // 001A87DD jz 0x001A87E8
    Push(c, c.eax);  // 001A87DF push eax
    CallAt(c, 0x002F5E10, 0x001A87E5);  // 001A87E0 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001A87E5 add esp, 0x04
loc_001A87E8:
    c.ecx = c.esp + 0x3Cu;  // 001A87E8 lea ecx, [esp+0x3C]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 001A87EC mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001A87F9);  // 001A87F4 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 001A87F9 mov ecx, [esp+0x24]
    c.ebx = Pop(c);  // 001A87FD pop ebx
    c.edi = Pop(c);  // 001A87FE pop edi
    c.eax = c.esi;  // 001A87FF mov eax, esi
    c.esi = Pop(c);  // 001A8801 pop esi
    W32(c.fs_base, c.ecx);  // 001A8802 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 001A8809 add esp, 0x24
    return Ret(c);  // 001A880C ret
loc_001A880D:
    c.eax = R32(c.esp + 0x18u);  // 001A880D mov eax, [esp+0x18]
    ua = c.eax;
    c.esi = R32(c.esp + 0x34u);  // 001A8813 mov esi, [esp+0x34]
    W8(c.esi, uint8_t(0x1u));  // 001A8817 mov byte ptr [esi], 0x01
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 001A881A mov byte ptr [esp+0x2C], 0x01
    if (ua != 0) {  // 001A881F jz 0x001A882A
        Push(c, c.eax);  // 001A8821 push eax
        CallAt(c, 0x002F5E10, 0x001A8827);  // 001A8822 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001A8827 add esp, 0x04
    }
    c.eax = R32(c.esp + 0xCu);  // 001A882A mov eax, [esp+0x0C]
    z = c.eax == 0;  // 001A882E test eax, eax
    goto loc_001A87D8;  // 001A8830 jmp 0x001A87D8
}

// BroScr_ComputeMoveDirectionWeights (00184640): (self, yaw): the four move-direction weights (forward, back, left, right) from the yaw relative to the facing, written to the anim weight fields (+0x13c..+0x150)
void BroScr_ComputeMoveDirectionWeights(X86Context& c) {
    bool be = false;  // below or equal (or unordered) from the two comiss before 0x18485B
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0xCu;  // 00184640 sub esp, 0x0C
    c.eax = R32(c.esp + 0x14u);  // 00184643 mov eax, [esp+0x14]
    W32(c.esp + 0x14u, c.eax);  // 00184647 mov [esp+0x14], eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 0018464B cvttss2si eax, [esp+0x14]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00184651 cdq
    c.ecx = 0x168u;  // 00184652 mov ecx, 0x168
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x184657, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x184657, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x184657, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00184657 idiv ecx
    Push(c, c.esi);  // 00184659 push esi
    c.ecx = c.esp + 0x4u;  // 0018465A lea ecx, [esp+0x04]
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 0018465E cvtsi2ss xmm0, edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00184662 movss [esp+0x18], xmm0
    c.esi = R32(c.esp + 0x18u);  // 00184668 mov esi, [esp+0x18]
    c.edx = c.esp + 0x8u;  // 0018466C lea edx, [esp+0x08]
    Push(c, c.edx);  // 00184670 push edx
    c.eax = c.esi;  // 00184671 mov eax, esi
    Push(c, c.ecx);  // 00184673 push ecx
    Push(c, c.eax);  // 00184674 push eax
    W32(c.esp + 0x24u, c.eax);  // 00184675 mov [esp+0x24], eax
    CallAt(c, R32(0x92223Cu), 0x0018467F);  // 00184679 call [0x0092223C]
    c.edx = R32(0x922EFCu);  // 0018467F mov edx, [0x00922EFC]
    c.xmm[0] = X86Xmm{};  // 00184685 xorps xmm0, xmm0
    W32(c.edx + 0x14Cu, c.xmm[0].u[0]);  // 00184688 movss [edx+0x14C], xmm0
    c.eax = R32(0x922EFCu);  // 00184690 mov eax, [0x00922EFC]
    W32(c.eax + 0x150u, c.xmm[0].u[0]);  // 00184695 movss [eax+0x150], xmm0
    c.ecx = R32(0x922EFCu);  // 0018469D mov ecx, [0x00922EFC]
    W32(c.ecx + 0x140u, c.xmm[0].u[0]);  // 001846A3 movss [ecx+0x140], xmm0
    c.edx = R32(0x922EFCu);  // 001846AB mov edx, [0x00922EFC]
    W32(c.edx + 0x13Cu, c.xmm[0].u[0]);  // 001846B1 movss [edx+0x13C], xmm0
    c.eax = R32(0x922EFCu);  // 001846B9 mov eax, [0x00922EFC]
    W32(c.eax + 0x144u, c.xmm[0].u[0]);  // 001846BE movss [eax+0x144], xmm0
    c.ecx = R32(0x922EFCu);  // 001846C6 mov ecx, [0x00922EFC]
    W32(c.ecx + 0x148u, c.xmm[0].u[0]);  // 001846CC movss [ecx+0x148], xmm0
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 001846D4 movss xmm1, dword ptr [esp+0x14]
    c.esp = c.esp + 0xCu;  // 001846DA add esp, 0x0C
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_001847EE;  // 001846E0 jbe 0x001847EE
    c.edx = R32(0x922EFCu);  // 001846E6 mov edx, [0x00922EFC]
    c.xmm[2] = c.xmm[0];  // 001846EC movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 001846EF subss xmm2, xmm1
    W32(c.edx + 0x13Cu, c.xmm[2].u[0]);  // 001846F3 movss [edx+0x13C], xmm2
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 001846FB movss xmm1, dword ptr [esp+0x04]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0018477D;  // 00184704 jbe 0x0018477D
    c.eax = R32(0x922EFCu);  // 00184706 mov eax, [0x00922EFC]
    c.xmm[2] = c.xmm[0];  // 0018470B movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0018470E subss xmm2, xmm1
    W32(c.eax + 0x148u, c.xmm[2].u[0]);  // 00184712 movss [eax+0x148], xmm2
    c.ecx = R32(0x922EFCu);  // 0018471A mov ecx, [0x00922EFC]
    c.edx = R32(c.ecx + 0x148u);  // 00184720 mov edx, [ecx+0x148]
    W32(c.esp + 0x18u, c.edx);  // 00184726 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0018472A movss xmm1, dword ptr [esp+0x18]
    if (c.xmm[1].f[0] > F(0x825BACu)) {  // 00184737 jbe 0x00184740
        c.eax = 0x1u;  // 00184739 mov eax, 0x01
        goto loc_00184742;  // 0018473E jmp 0x00184742
    }
    c.eax = 0u;  // 00184740 xor eax, eax
loc_00184742:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00184742 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf_a2_r15(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00184749 lahf
    if (!EvenParity_a2_r15(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00184A0E;  // 0018474D jnp 0x00184A0E
    LoadSS(c, 0, R32(0x83EB88u));  // 00184753 movss xmm0, dword ptr [0x0083EB88]
    W32(c.ecx + 0x13Cu, c.xmm[0].u[0]);  // 0018475B movss [ecx+0x13C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00184763 movss xmm0, dword ptr [0x0083EB20]
loc_0018476B:
    c.eax = R32(0x922EFCu);  // 0018476B mov eax, [0x00922EFC]
    W32(c.eax + 0x148u, c.xmm[0].u[0]);  // 00184770 movss [eax+0x148], xmm0
    c.esi = Pop(c);  // 00184778 pop esi
    c.esp = c.esp + 0xCu;  // 00184779 add esp, 0x0C
    return Ret(c);  // 0018477C ret
loc_0018477D:
    c.ecx = R32(0x922EFCu);  // 0018477D mov ecx, [0x00922EFC]
    W32(c.ecx + 0x144u, c.xmm[1].u[0]);  // 00184783 movss [ecx+0x144], xmm1
    c.ecx = R32(0x922EFCu);  // 0018478B mov ecx, [0x00922EFC]
    c.edx = R32(c.ecx + 0x144u);  // 00184791 mov edx, [ecx+0x144]
    W32(c.esp + 0x18u, c.edx);  // 00184797 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0018479B movss xmm1, dword ptr [esp+0x18]
    if (c.xmm[1].f[0] > F(0x825BACu)) {  // 001847A8 jbe 0x001847B1
        c.eax = 0x1u;  // 001847AA mov eax, 0x01
        goto loc_001847B3;  // 001847AF jmp 0x001847B3
    }
    c.eax = 0u;  // 001847B1 xor eax, eax
loc_001847B3:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 001847B3 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf_a2_r15(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001847BA lahf
    if (!EvenParity_a2_r15(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00184A0E;  // 001847BE jnp 0x00184A0E
    LoadSS(c, 0, R32(0x83EB88u));  // 001847C4 movss xmm0, dword ptr [0x0083EB88]
    W32(c.ecx + 0x13Cu, c.xmm[0].u[0]);  // 001847CC movss [ecx+0x13C], xmm0
    c.eax = R32(0x922EFCu);  // 001847D4 mov eax, [0x00922EFC]
    LoadSS(c, 0, R32(0x83EB20u));  // 001847D9 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax + 0x144u, c.xmm[0].u[0]);  // 001847E1 movss [eax+0x144], xmm0
    c.esi = Pop(c);  // 001847E9 pop esi
    c.esp = c.esp + 0xCu;  // 001847EA add esp, 0x0C
    return Ret(c);  // 001847ED ret
loc_001847EE:
    if (c.xmm[1].f[0] > F(0x825BACu)) {  // 001847F5 jbe 0x00184820
        LoadSS(c, 1, R32(0x83EB20u));  // 001847F7 movss xmm1, dword ptr [0x0083EB20]
        c.ecx = R32(0x922EFCu);  // 001847FF mov ecx, [0x00922EFC]
        W32(c.ecx + 0x140u, c.xmm[1].u[0]);  // 00184805 movss [ecx+0x140], xmm1
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 0018480D movss xmm1, dword ptr [esp+0x04]
        be = !(c.xmm[1].f[0] > c.xmm[0].f[0]);  // 00184813 comiss xmm1, xmm0
        LoadSS(c, 0, R32(0x83EB88u));  // 00184816 movss xmm0, dword ptr [0x0083EB88]
        goto loc_0018485B;  // 0018481E jmp 0x0018485B
    }
    x87_push(c, double(F(c.esp + 0x4u)));  // 00184820 fld [esp+0x04]
    { ST_a2_r15(c, 0) = std::fabs(ST_a2_r15(c, 0)); }  // 00184824 fabs
    x87_push(c, double(F(0x825BACu)));  // 00184826 fld [0x00825BAC]
    { double t = ST_a2_r15(c, 0); ST_a2_r15(c, 0) = ST_a2_r15(c, 1); ST_a2_r15(c, 1) = t; }  // 0018482C fxch st1
    da = ST_a2_r15(c, 0); db = ST_a2_r15(c, 1); x87_pop(c);  // 0018482E fcomip st0, st1
    { ST_a2_r15(c, 0) = ST_a2_r15(c, 0); x87_pop(c); }  // 00184830 fstp st0
    if (!(da > db)) goto loc_00184874;  // 00184832 jbe 0x00184874
    LoadSS(c, 1, R32(0x83EB88u));  // 00184834 movss xmm1, dword ptr [0x0083EB88]
    c.ecx = R32(0x922EFCu);  // 0018483C mov ecx, [0x00922EFC]
    W32(c.ecx + 0x140u, c.xmm[1].u[0]);  // 00184842 movss [ecx+0x140], xmm1
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0018484A movss xmm1, dword ptr [esp+0x04]
    be = !(c.xmm[1].f[0] > c.xmm[0].f[0]);  // 00184850 comiss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00184853 movss xmm0, dword ptr [0x0083EB20]
loc_0018485B:
    if (be) goto loc_0018476B;  // 0018485B jbe 0x0018476B
    c.edx = R32(0x922EFCu);  // 00184861 mov edx, [0x00922EFC]
    W32(c.edx + 0x144u, c.xmm[0].u[0]);  // 00184867 movss [edx+0x144], xmm0
    c.esi = Pop(c);  // 0018486F pop esi
    c.esp = c.esp + 0xCu;  // 00184870 add esp, 0x0C
    return Ret(c);  // 00184873 ret
loc_00184874:
    fa = c.xmm[1].f[0]; fb = F(0x825BA8u);
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0018487B movss xmm1, dword ptr [esp+0x04]
    Push(c, c.ecx);  // 00184881 push ecx
    c.eax = c.esp;  // 00184882 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 00184884 mov byte ptr [eax], 0x00
    if (!(fa > fb)) goto loc_00184941;  // 00184887 jbe 0x00184941
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.edx = c.esp + 0x10u;  // 00184890 lea edx, [esp+0x10]
    if (fa > fb) {  // 00184894 jbe 0x001848E1
        W32(c.esp + 0x1Cu, c.esi);  // 00184896 mov [esp+0x1C], esi
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0018489A movss xmm0, dword ptr [esp+0x1C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x825BA4u));  // 001848A0 addss xmm0, [0x00825BA4]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001848A8 movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 001848AE mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 001848B2 push ecx
        Push(c, c.edx);  // 001848B3 push edx
        CallAt(c, 0x001844A0, 0x001848B9);  // 001848B4 call 0x001844A0
        c.eax = R32(c.eax);  // 001848B9 mov eax, [eax]
        c.ecx = c.esp + 0x14u;  // 001848BB lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 001848BF push ecx
        c.edx = c.esp + 0x14u;  // 001848C0 lea edx, [esp+0x14]
        Push(c, c.edx);  // 001848C4 push edx
        Push(c, c.eax);  // 001848C5 push eax
        CallAt(c, R32(0x92223Cu), 0x001848CC);  // 001848C6 call [0x0092223C]
        c.eax = R32(0x922EFCu);  // 001848CC mov eax, [0x00922EFC]
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 001848D1 movss xmm0, dword ptr [esp+0x1C]
        W32(c.eax + 0x150u, c.xmm[0].u[0]);  // 001848D7 movss [eax+0x150], xmm0
        goto loc_00184925;  // 001848DF jmp 0x00184925
    }
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 001848E1 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x825BA4u);  // 001848E7 subss xmm0, [0x00825BA4]
    Push(c, c.ecx);  // 001848EF push ecx
    c.eax = c.esp;  // 001848F0 mov eax, esp
    Push(c, c.edx);  // 001848F2 push edx
    W32(c.eax, c.xmm[0].u[0]);  // 001848F3 movss [eax], xmm0
    CallAt(c, 0x001844A0, 0x001848FC);  // 001848F7 call 0x001844A0
    c.eax = R32(c.eax);  // 001848FC mov eax, [eax]
    c.ecx = c.esp + 0x14u;  // 001848FE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00184902 push ecx
    c.edx = c.esp + 0x14u;  // 00184903 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00184907 push edx
    Push(c, c.eax);  // 00184908 push eax
    CallAt(c, R32(0x92223Cu), 0x0018490F);  // 00184909 call [0x0092223C]
    c.xmm[0] = X86Xmm{};  // 0018490F xorps xmm0, xmm0
    c.eax = R32(0x922EFCu);  // 00184912 mov eax, [0x00922EFC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 00184917 subss xmm0, [esp+0x1C]
    W32(c.eax + 0x14Cu, c.xmm[0].u[0]);  // 0018491D movss [eax+0x14C], xmm0
loc_00184925:
    c.ecx = R32(0x922EFCu);  // 00184925 mov ecx, [0x00922EFC]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0018492B movss xmm0, dword ptr [esp+0x20]
    W32(c.ecx + 0x140u, c.xmm[0].u[0]);  // 00184931 movss [ecx+0x140], xmm0
    c.esp = c.esp + 0x18u;  // 00184939 add esp, 0x18
    c.esi = Pop(c);  // 0018493C pop esi
    c.esp = c.esp + 0xCu;  // 0018493D add esp, 0x0C
    return Ret(c);  // 00184940 ret
loc_00184941:
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00184944 jbe 0x001849A7
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00184946 movss xmm0, dword ptr [esp+0x1C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x825BA4u);  // 0018494C subss xmm0, [0x00825BA4]
        Push(c, c.ecx);  // 00184954 push ecx
        c.eax = c.esp;  // 00184955 mov eax, esp
        c.edx = c.esp + 0x14u;  // 00184957 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0018495B push edx
        W32(c.eax, c.xmm[0].u[0]);  // 0018495C movss [eax], xmm0
        CallAt(c, 0x001844A0, 0x00184965);  // 00184960 call 0x001844A0
        c.eax = R32(c.eax);  // 00184965 mov eax, [eax]
        c.ecx = c.esp + 0x14u;  // 00184967 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0018496B push ecx
        c.edx = c.esp + 0x14u;  // 0018496C lea edx, [esp+0x14]
        Push(c, c.edx);  // 00184970 push edx
        Push(c, c.eax);  // 00184971 push eax
        CallAt(c, R32(0x92223Cu), 0x00184978);  // 00184972 call [0x0092223C]
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00184978 movss xmm0, dword ptr [esp+0x1C]
        c.eax = R32(0x922EFCu);  // 0018497E mov eax, [0x00922EFC]
        W32(c.eax + 0x144u, c.xmm[0].u[0]);  // 00184983 movss [eax+0x144], xmm0
        c.ecx = R32(0x922EFCu);  // 0018498B mov ecx, [0x00922EFC]
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 00184991 movss xmm0, dword ptr [esp+0x20]
        W32(c.ecx + 0x150u, c.xmm[0].u[0]);  // 00184997 movss [ecx+0x150], xmm0
        c.esp = c.esp + 0x18u;  // 0018499F add esp, 0x18
        c.esi = Pop(c);  // 001849A2 pop esi
        c.esp = c.esp + 0xCu;  // 001849A3 add esp, 0x0C
        return Ret(c);  // 001849A6 ret
    }
    W32(c.esp + 0x1Cu, c.esi);  // 001849A7 mov [esp+0x1C], esi
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 001849AB movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x825BA4u));  // 001849B1 addss xmm0, [0x00825BA4]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001849B9 movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 001849BF mov edx, [esp+0x1C]
    Push(c, c.edx);  // 001849C3 push edx
    c.eax = c.esp + 0x14u;  // 001849C4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 001849C8 push eax
    CallAt(c, 0x001844A0, 0x001849CE);  // 001849C9 call 0x001844A0
    c.eax = R32(c.eax);  // 001849CE mov eax, [eax]
    c.ecx = c.esp + 0x14u;  // 001849D0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 001849D4 push ecx
    c.edx = c.esp + 0x14u;  // 001849D5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 001849D9 push edx
    Push(c, c.eax);  // 001849DA push eax
    CallAt(c, R32(0x92223Cu), 0x001849E1);  // 001849DB call [0x0092223C]
    c.eax = R32(0x922EFCu);  // 001849E1 mov eax, [0x00922EFC]
    c.xmm[0] = X86Xmm{};  // 001849E6 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 001849E9 subss xmm0, [esp+0x1C]
    W32(c.eax + 0x148u, c.xmm[0].u[0]);  // 001849EF movss [eax+0x148], xmm0
    c.ecx = R32(0x922EFCu);  // 001849F7 mov ecx, [0x00922EFC]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001849FD movss xmm0, dword ptr [esp+0x20]
    W32(c.ecx + 0x14Cu, c.xmm[0].u[0]);  // 00184A03 movss [ecx+0x14C], xmm0
    c.esp = c.esp + 0x18u;  // 00184A0B add esp, 0x18
loc_00184A0E:
    c.esi = Pop(c);  // 00184A0E pop esi
    c.esp = c.esp + 0xCu;  // 00184A0F add esp, 0x0C
    return Ret(c);  // 00184A12 ret
}

// BroScr_SetIntroScreenCvars (001373B0): (): the intro screen cvars set (the mission title, place and date lines) through Cvar_Set
void BroScr_SetIntroScreenCvars(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001373B0 push 0xFFFFFFFF
    Push(c, 0x36BCE2u);  // 001373B2 push 0x36BCE2
    c.eax = R32(c.fs_base);  // 001373B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001373BD push eax
    W32(c.fs_base, c.esp);  // 001373BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001373C5 sub esp, 0x08
    c.eax = R32(0x922EB4u);  // 001373C8 mov eax, [0x00922EB4]
    Push(c, c.ebx);  // 001373CD push ebx
    Push(c, c.ebp);  // 001373CE push ebp
    Push(c, c.esi);  // 001373CF push esi
    Push(c, c.edi);  // 001373D0 push edi
    Push(c, 0x1u);  // 001373D1 push 0x01
    Push(c, 0x8344F4u);  // 001373D3 push 0x8344F4
    c.esi = c.eax;  // 001373D8 mov esi, eax
    c.edi = c.eax;  // 001373DA mov edi, eax
    c.ebp = c.eax;  // 001373DC mov ebp, eax
    W32(c.esp + 0x1Cu, c.eax);  // 001373DE mov [esp+0x1C], eax
    CallAt(c, R32(0x9222E8u), 0x001373E8);  // 001373E2 call [0x009222E8]
    c.eax = c.esp + 0x18u;  // 001373E8 lea eax, [esp+0x18]
    Push(c, 0x8353B8u);  // 001373EC push 0x8353B8
    Push(c, c.eax);  // 001373F1 push eax
    CallAt(c, 0x0011A6B0, 0x001373F7);  // 001373F2 call 0x0011A6B0
    Push(c, 0x82E098u);  // 001373F7 push 0x82E098
    Push(c, c.eax);  // 001373FC push eax
    W32(c.esp + 0x38u, 0x0u);  // 001373FD mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D7C0, 0x0013740A);  // 00137405 call 0x0011D7C0
    c.esp = c.esp + 0x18u;  // 0013740A add esp, 0x18
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0013740D mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 0013740F neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // sbb bl, bl (neg bl: carry when bl was not 0)
    c.ecx = c.esp + 0x10u;  // 00137413 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 00137417 inc bl
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00137419 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00137426);  // 00137421 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00137428 jz 0x00137435
        Push(c, c.esi);  // 0013742A push esi
        c.ecx = c.ebp;  // 0013742B mov ecx, ebp
        Push(c, c.ecx);  // 0013742D push ecx
        Push(c, c.ebp);  // 0013742E push ebp
        Push(c, c.edi);  // 0013742F push edi
        goto loc_00137726;  // 00137430 jmp 0x00137726
    }
    c.edx = R32(0x922EE0u);  // 00137435 mov edx, [0x00922EE0]
    c.edx = c.edx + 0x1C4u;  // 0013743B add edx, 0x1C4
    Push(c, 0x82BCB8u);  // 00137441 push 0x82BCB8
    Push(c, c.edx);  // 00137446 push edx
    CallAt(c, 0x0011D7C0, 0x0013744C);  // 00137447 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0013744C add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00137451 jz 0x0013746C
        c.eax = 0x462A0ACFu;  // 00137453 mov eax, 0x462A0ACF
        c.ecx = 0x47705CEBu;  // 00137458 mov ecx, 0x47705CEB
        c.edx = 0x7231B442u;  // 0013745D mov edx, 0x7231B442
        c.esi = 0x72399762u;  // 00137462 mov esi, 0x72399762
        goto loc_00137722;  // 00137467 jmp 0x00137722
    }
    c.eax = R32(0x922EE0u);  // 0013746C mov eax, [0x00922EE0]
    c.eax = c.eax + 0x1C4u;  // 00137471 add eax, 0x1C4
    Push(c, 0x82CC0Cu);  // 00137476 push 0x82CC0C
    Push(c, c.eax);  // 0013747B push eax
    CallAt(c, 0x0011D7C0, 0x00137481);  // 0013747C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00137481 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00137486 jz 0x001374A1
        c.eax = 0x72957A86u;  // 00137488 mov eax, 0x72957A86
        c.ecx = 0x73CF2CA2u;  // 0013748D mov ecx, 0x73CF2CA2
        c.edx = 0x3B944FC0u;  // 00137492 mov edx, 0x3B944FC0
        c.esi = 0x3B9C6CE0u;  // 00137497 mov esi, 0x3B9C6CE0
        goto loc_00137722;  // 0013749C jmp 0x00137722
    }
    c.ecx = R32(0x922EE0u);  // 001374A1 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x1C4u;  // 001374A7 add ecx, 0x1C4
    Push(c, 0x82BC28u);  // 001374AD push 0x82BC28
    Push(c, c.ecx);  // 001374B2 push ecx
    CallAt(c, 0x0011D7C0, 0x001374B8);  // 001374B3 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001374B8 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001374BD jz 0x001374D8
        c.eax = 0x93F8F2ADu;  // 001374BF mov eax, 0x93F8F2AD
        c.ecx = 0x92A2A489u;  // 001374C4 mov ecx, 0x92A2A489
        c.edx = 0x649F2381u;  // 001374C9 mov edx, 0x649F2381
        c.esi = 0x649700A1u;  // 001374CE mov esi, 0x649700A1
        goto loc_00137722;  // 001374D3 jmp 0x00137722
    }
    c.edx = R32(0x922EE0u);  // 001374D8 mov edx, [0x00922EE0]
    c.edx = c.edx + 0x1C4u;  // 001374DE add edx, 0x1C4
    Push(c, 0x8325D0u);  // 001374E4 push 0x8325D0
    Push(c, c.edx);  // 001374E9 push edx
    CallAt(c, 0x0011D7C0, 0x001374EF);  // 001374EA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001374EF add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001374F4 jz 0x0013750F
        c.eax = 0xC3CB08BFu;  // 001374F6 mov eax, 0xC3CB08BF
        c.ecx = 0xC2915E9Bu;  // 001374FB mov ecx, 0xC2915E9B
        c.edx = 0xF61EBC51u;  // 00137500 mov edx, 0xF61EBC51
        c.esi = 0xF6169F71u;  // 00137505 mov esi, 0xF6169F71
        goto loc_00137722;  // 0013750A jmp 0x00137722
    }
    c.eax = R32(0x922EE0u);  // 0013750F mov eax, [0x00922EE0]
    c.eax = c.eax + 0x1C4u;  // 00137514 add eax, 0x1C4
    Push(c, 0x82BC3Cu);  // 00137519 push 0x82BC3C
    Push(c, c.eax);  // 0013751E push eax
    CallAt(c, 0x0011D7C0, 0x00137524);  // 0013751F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00137524 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00137529 jz 0x00137544
        c.eax = 0x4442E5B1u;  // 0013752B mov eax, 0x4442E5B1
        c.ecx = 0x4518B395u;  // 00137530 mov ecx, 0x4518B395
        c.edx = 0x8222F339u;  // 00137535 mov edx, 0x8222F339
        c.esi = 0x822AD019u;  // 0013753A mov esi, 0x822AD019
        goto loc_00137722;  // 0013753F jmp 0x00137722
    }
    c.ecx = R32(0x922EE0u);  // 00137544 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x1C4u;  // 0013754A add ecx, 0x1C4
    Push(c, 0x82BC48u);  // 00137550 push 0x82BC48
    Push(c, c.ecx);  // 00137555 push ecx
    CallAt(c, 0x0011D7C0, 0x0013755B);  // 00137556 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0013755B add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00137560 jz 0x0013757B
        c.eax = 0x503CFC13u;  // 00137562 mov eax, 0x503CFC13
        c.ecx = 0x5166AA37u;  // 00137567 mov ecx, 0x5166AA37
        c.edx = 0x928103F4u;  // 0013756C mov edx, 0x928103F4
        c.esi = 0x928920D4u;  // 00137571 mov esi, 0x928920D4
        goto loc_00137722;  // 00137576 jmp 0x00137722
    }
    c.edx = R32(0x922EE0u);  // 0013757B mov edx, [0x00922EE0]
    c.edx = c.edx + 0x1C4u;  // 00137581 add edx, 0x1C4
    Push(c, 0x82BCA0u);  // 00137587 push 0x82BCA0
    Push(c, c.edx);  // 0013758C push edx
    CallAt(c, 0x0011D7C0, 0x00137592);  // 0013758D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00137592 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00137597 jz 0x001375B2
        c.eax = 0x2E4F3285u;  // 00137599 mov eax, 0x2E4F3285
        c.ecx = 0x2F1564A1u;  // 0013759E mov ecx, 0x2F1564A1
        c.edx = 0x21729D80u;  // 001375A3 mov edx, 0x21729D80
        c.esi = 0x217ABEA0u;  // 001375A8 mov esi, 0x217ABEA0
        goto loc_00137722;  // 001375AD jmp 0x00137722
    }
    c.eax = R32(0x922EE0u);  // 001375B2 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x1C4u;  // 001375B7 add eax, 0x1C4
    Push(c, 0x82BCC0u);  // 001375BC push 0x82BCC0
    Push(c, c.eax);  // 001375C1 push eax
    CallAt(c, 0x0011D7C0, 0x001375C7);  // 001375C2 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001375C7 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001375CC jz 0x001375E7
        c.eax = 0x59DE450Fu;  // 001375CE mov eax, 0x59DE450F
        c.ecx = 0x5884132Bu;  // 001375D3 mov ecx, 0x5884132B
        c.edx = 0x72CE163Cu;  // 001375D8 mov edx, 0x72CE163C
        c.esi = 0x72C6351Cu;  // 001375DD mov esi, 0x72C6351C
        goto loc_00137722;  // 001375E2 jmp 0x00137722
    }
    c.ecx = R32(0x922EE0u);  // 001375E7 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x1C4u;  // 001375ED add ecx, 0x1C4
    Push(c, 0x82BC60u);  // 001375F3 push 0x82BC60
    Push(c, c.ecx);  // 001375F8 push ecx
    CallAt(c, 0x0011D7C0, 0x001375FE);  // 001375F9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001375FE add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00137603 jz 0x0013761E
        c.eax = 0xB6470DEEu;  // 00137605 mov eax, 0xB6470DEE
        c.ecx = 0xB71D5BCAu;  // 0013760A mov ecx, 0xB71D5BCA
        c.edx = 0x7DB2DC7Bu;  // 0013760F mov edx, 0x7DB2DC7B
        c.esi = 0x7DBAFF5Bu;  // 00137614 mov esi, 0x7DBAFF5B
        goto loc_00137722;  // 00137619 jmp 0x00137722
    }
    c.edx = R32(0x922EE0u);  // 0013761E mov edx, [0x00922EE0]
    c.edx = c.edx + 0x1C4u;  // 00137624 add edx, 0x1C4
    Push(c, 0x82BC90u);  // 0013762A push 0x82BC90
    Push(c, c.edx);  // 0013762F push edx
    CallAt(c, 0x0011D7C0, 0x00137635);  // 00137630 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00137635 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0013763A jz 0x00137655
        c.eax = 0x765BD0C2u;  // 0013763C mov eax, 0x765BD0C2
        c.ecx = 0x770186E6u;  // 00137641 mov ecx, 0x770186E6
        c.edx = 0x1BB23A92u;  // 00137646 mov edx, 0x1BB23A92
        c.esi = 0x1BBA19B2u;  // 0013764B mov esi, 0x1BBA19B2
        goto loc_00137722;  // 00137650 jmp 0x00137722
    }
    c.eax = R32(0x922EE0u);  // 00137655 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x1C4u;  // 0013765A add eax, 0x1C4
    Push(c, 0x82BC20u);  // 0013765F push 0x82BC20
    Push(c, c.eax);  // 00137664 push eax
    CallAt(c, 0x0011D7C0, 0x0013766A);  // 00137665 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0013766A add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0013766F jz 0x0013768A
        c.eax = 0x48B50B30u;  // 00137671 mov eax, 0x48B50B30
        c.ecx = 0x49EF5D14u;  // 00137676 mov ecx, 0x49EF5D14
        c.edx = 0x8A454C4Du;  // 0013767B mov edx, 0x8A454C4D
        c.esi = 0x8A4D6F6Du;  // 00137680 mov esi, 0x8A4D6F6D
        goto loc_00137722;  // 00137685 jmp 0x00137722
    }
    c.ecx = R32(0x922EE0u);  // 0013768A mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x1C4u;  // 00137690 add ecx, 0x1C4
    Push(c, 0x82BCACu);  // 00137696 push 0x82BCAC
    Push(c, c.ecx);  // 0013769B push ecx
    CallAt(c, 0x0011D7C0, 0x001376A1);  // 0013769C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001376A1 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001376A6 jz 0x001376BE
        c.eax = 0xA8954EDu;  // 001376A8 mov eax, 0xA8954ED
        c.ecx = 0xBD302C9u;  // 001376AD mov ecx, 0xBD302C9
        c.edx = 0x6054AEB3u;  // 001376B2 mov edx, 0x6054AEB3
        c.esi = 0x605C8D93u;  // 001376B7 mov esi, 0x605C8D93
        goto loc_00137722;  // 001376BC jmp 0x00137722
    }
    c.edx = R32(0x922EE0u);  // 001376BE mov edx, [0x00922EE0]
    c.edx = c.edx + 0x1C4u;  // 001376C4 add edx, 0x1C4
    Push(c, 0x82BC58u);  // 001376CA push 0x82BC58
    Push(c, c.edx);  // 001376CF push edx
    CallAt(c, 0x0011D7C0, 0x001376D5);  // 001376D0 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001376D5 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001376DA jz 0x001376F2
        c.eax = 0x98893DBFu;  // 001376DC mov eax, 0x98893DBF
        c.ecx = 0x99D36B9Bu;  // 001376E1 mov ecx, 0x99D36B9B
        c.edx = 0xF4C4ADF9u;  // 001376E6 mov edx, 0xF4C4ADF9
        c.esi = 0xF4CC8ED9u;  // 001376EB mov esi, 0xF4CC8ED9
        goto loc_00137722;  // 001376F0 jmp 0x00137722
    }
    c.eax = R32(0x922EE0u);  // 001376F2 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x1C4u;  // 001376F7 add eax, 0x1C4
    Push(c, 0x82BC34u);  // 001376FC push 0x82BC34
    Push(c, c.eax);  // 00137701 push eax
    CallAt(c, 0x0011D7C0, 0x00137707);  // 00137702 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00137707 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0013774E;  // 0013770C jz 0x0013774E
    c.eax = 0x46474834u;  // 0013770E mov eax, 0x46474834
    c.ecx = 0x471D1E10u;  // 00137713 mov ecx, 0x471D1E10
    c.edx = 0xAA32DE55u;  // 00137718 mov edx, 0xAA32DE55
    c.esi = 0xAA3AFD75u;  // 0013771D mov esi, 0xAA3AFD75
loc_00137722:
    Push(c, c.eax);  // 00137722 push eax
    Push(c, c.esi);  // 00137723 push esi
    Push(c, c.edx);  // 00137724 push edx
    Push(c, c.ecx);  // 00137725 push ecx
loc_00137726:
    CallAt(c, 0x00130A10, 0x0013772B);  // 00137726 call 0x00130A10
    Push(c, 0x0u);  // 0013772B push 0x00
    Push(c, 0x8344F4u);  // 0013772D push 0x8344F4
    CallAt(c, R32(0x9222E8u), 0x00137738);  // 00137732 call [0x009222E8]
    c.esp = c.esp + 0x18u;  // 00137738 add esp, 0x18
    c.edi = Pop(c);  // 0013773B pop edi
    c.esi = Pop(c);  // 0013773C pop esi
    c.ebp = Pop(c);  // 0013773D pop ebp
    c.ebx = Pop(c);  // 0013773E pop ebx
    c.ecx = R32(c.esp + 0x8u);  // 0013773F mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00137743 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0013774A add esp, 0x14
    return Ret(c);  // 0013774D ret
loc_0013774E:
    Push(c, 0x0u);  // 0013774E push 0x00
    Push(c, 0x8344F4u);  // 00137750 push 0x8344F4
    CallAt(c, R32(0x9222E8u), 0x0013775B);  // 00137755 call [0x009222E8]
    c.ecx = R32(c.esp + 0x20u);  // 0013775B mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0013775F add esp, 0x08
    c.edi = Pop(c);  // 00137762 pop edi
    c.esi = Pop(c);  // 00137763 pop esi
    c.ebp = Pop(c);  // 00137764 pop ebp
    c.ebx = Pop(c);  // 00137765 pop ebx
    W32(c.fs_base, c.ecx);  // 00137766 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0013776D add esp, 0x14
    return Ret(c);  // 00137770 ret
}

// BroScr_MortarGroupNearEntLoop (00171530): (group, ent): a loop: mortar shells of the group fall near the entity while it lives, at random points within range
void BroScr_MortarGroupNearEntLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00171530 push 0xFFFFFFFF
    Push(c, 0x36EAF5u);  // 00171532 push 0x36EAF5
    c.eax = R32(c.fs_base);  // 00171537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017153D push eax
    W32(c.fs_base, c.esp);  // 0017153E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00171545 sub esp, 0x58
    Push(c, c.ebx);  // 00171548 push ebx
    Push(c, c.ebp);  // 00171549 push ebp
    Push(c, c.esi);  // 0017154A push esi
    Push(c, c.edi);  // 0017154B push edi
    c.eax = R32(c.esp + 0x88u);  // 0017154C mov eax, [esp+0x88]
    c.esi = 0u;  // 00171553 xor esi, esi
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x70u, 0x1u);  // 00171557 mov dword ptr [esp+0x70], 0x01
    if (ua == ub) goto loc_00171582;  // 0017155F jz 0x00171582
    c.eax = R32(c.esp + 0x98u);  // 00171561 mov eax, [esp+0x98]
    if (c.eax == R32(0x922EB4u)) goto loc_00171582;  // 0017156E jz 0x00171582
    c.ecx = R32(c.esp + 0x7Cu);  // 00171570 mov ecx, [esp+0x7C]
    Push(c, c.ecx);  // 00171574 push ecx
    CallAt(c, R32(0x922214u), 0x0017157B);  // 00171575 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0017157B add esp, 0x04
    if (c.eax != 0) goto loc_001715CA;  // 00171580 jnz 0x001715CA
loc_00171582:
    c.eax = R32(c.esp + 0x80u);  // 00171582 mov eax, [esp+0x80]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 0017158B mov byte ptr [esp+0x70], 0x00
    if (ua != ub) {  // 00171590 jz 0x0017159B
        Push(c, c.eax);  // 00171592 push eax
        CallAt(c, 0x002F5E10, 0x00171598);  // 00171593 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00171598 add esp, 0x04
    }
    c.eax = R32(c.esp + 0xA0u);  // 0017159B mov eax, [esp+0xA0]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 001715A4 mov dword ptr [esp+0x70], 0xFFFFFFFF
    if (ua != ub) {  // 001715AC jz 0x001715B7
        Push(c, c.eax);  // 001715AE push eax
        CallAt(c, 0x002F5E10, 0x001715B4);  // 001715AF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001715B4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x68u);  // 001715B7 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 001715BB pop edi
    c.esi = Pop(c);  // 001715BC pop esi
    c.ebp = Pop(c);  // 001715BD pop ebp
    W32(c.fs_base, c.ecx);  // 001715BE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001715C5 pop ebx
    c.esp = c.esp + 0x64u;  // 001715C6 add esp, 0x64
    return Ret(c);  // 001715C9 ret
loc_001715CA:
    c.ecx = R32(c.esp + 0x94u);  // 001715CA mov ecx, [esp+0x94]
    if (c.ecx == R32(0x922EB4u)) goto loc_001715F6;  // 001715D7 jz 0x001715F6
    c.eax = R32(0x922EE0u);  // 001715D9 mov eax, [0x00922EE0]
    if (c.eax != c.esi) {  // 001715E0 jz 0x001715E7
        c.eax = c.eax + 0x4u;  // 001715E2 add eax, 0x04
        goto loc_001715E9;  // 001715E5 jmp 0x001715E9
    }
    c.eax = 0u;  // 001715E7 xor eax, eax
loc_001715E9:
    c.eax = R32(c.eax);  // 001715E9 mov eax, [eax]
    Push(c, c.ecx);  // 001715EB push ecx
    Push(c, c.eax);  // 001715EC push eax
    CallAt(c, R32(0x922188u), 0x001715F3);  // 001715ED call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001715F3 add esp, 0x08
loc_001715F6:
    c.eax = R32(c.esp + 0x8Cu);  // 001715F6 mov eax, [esp+0x8C]
    W32(c.esp + 0x10u, c.eax);  // 001715FD mov [esp+0x10], eax
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00171601 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 00171607 mov [esp+0x14], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0017160B mulss xmm0, [esp+0x14]
    c.eax = R32(c.esp + 0x90u);  // 00171611 mov eax, [esp+0x90]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00171618 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.eax);  // 0017161E mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00171622 movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 00171628 mov [esp+0x10], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0017162C mulss xmm0, [esp+0x10]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00171632 movss [esp+0x24], xmm0
    W32(c.esp + 0x2Cu, c.esi);  // 00171638 mov [esp+0x2C], esi
    W32(c.esp + 0x30u, c.esi);  // 0017163C mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.esi);  // 00171640 mov [esp+0x34], esi
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 00171644 mov byte ptr [esp+0x70], 0x02
    c.esp = c.esp;  // 00171649 lea esp, [esp]
loc_00171650:
    c.ecx = R32(0x922EE0u);  // 00171650 mov ecx, [0x00922EE0]
    c.edx = c.esp + 0x98u;  // 00171656 lea edx, [esp+0x98]
    Push(c, c.edx);  // 0017165D push edx
    c.ecx = c.ecx + 0x208u;  // 0017165E add ecx, 0x208
    CallAt(c, 0x00460F80, 0x00171669);  // 00171664 call 0x00460F80
    c.esi = R32(c.eax);  // 00171669 mov esi, [eax]
    c.ecx = R32(0x922EE0u);  // 0017166B mov ecx, [0x00922EE0]
    c.eax = c.esp + 0x98u;  // 00171671 lea eax, [esp+0x98]
    Push(c, c.eax);  // 00171678 push eax
    c.ecx = c.ecx + 0x2E8u;  // 00171679 add ecx, 0x2E8
    CallAt(c, 0x00460F80, 0x00171684);  // 0017167F call 0x00460F80
    c.eax = R32(c.eax);  // 00171684 mov eax, [eax]
    c.esp = c.esp - 0x8u;  // 00171686 sub esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00171689 cvtsi2ss xmm0, esi
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0017168D movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00171693 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00171697 movss [esp], xmm0
    CallAt(c, R32(0x922238u), 0x001716A2);  // 0017169C call [0x00922238]
    FstpF_a2_r15(c, c.esp + 0x1Cu);  // 001716A2 fstp [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 001716A6 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001716AA push ecx
    CallAt(c, 0x0011E4F0, 0x001716B0);  // 001716AB call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 001716B0 add esp, 0x0C
    Push(c, 0x0u);  // 001716B3 push 0x00
    Push(c, 0x0u);  // 001716B5 push 0x00
    c.ecx = c.esp + 0x34u;  // 001716B7 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x001716C0);  // 001716BB call 0x00015A90
    c.eax = R32(c.esp + 0x88u);  // 001716C0 mov eax, [esp+0x88]
    if (int32_t(c.eax) <= 0) goto loc_00171818;  // 001716C9 jle 0x00171818
    c.edx = R32(c.esp + 0x18u);  // 001716CF mov edx, [esp+0x18]
    W32(c.esp + 0x20u, c.edx);  // 001716D3 mov [esp+0x20], edx
    c.ebp = 0u;  // 001716D7 xor ebp, ebp
    c.esi = 0x1u;  // 001716D9 mov esi, 0x01
    c.edi = c.edi;  // 001716DE mov edi, edi
loc_001716E0:
    c.eax = R32(c.esp + 0x7Cu);  // 001716E0 mov eax, [esp+0x7C]
    Push(c, c.eax);  // 001716E4 push eax
    c.ecx = c.esp + 0x54u;  // 001716E5 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 001716E9 push ecx
    CallAt(c, R32(0x922B20u), 0x001716F0);  // 001716EA call [0x00922B20]
    c.edx = R32(c.eax);  // 001716F0 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 001716F2 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 001716F6 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 001716F9 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 001716FD mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x90u);  // 00171700 mov eax, [esp+0x90]
    c.ebx = c.esi - 0x1u;  // 00171707 lea ebx, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 0017170A add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x40u, c.edx);  // 0017170F mov [esp+0x40], edx
    if (ua < ub) {  // 00171713 jnb 0x00171721
        c.eax = R32(c.esp + 0x80u);  // 00171715 mov eax, [esp+0x80]
        c.edi = c.eax + c.ebp * 1;  // 0017171C lea edi, [eax+ebp*1]
        goto loc_0017173C;  // 0017171F jmp 0x0017173C
    }
    c.ecx = c.esi + 0x3u;  // 00171721 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00171724 push ecx
    Push(c, c.esi);  // 00171725 push esi
    c.ecx = c.esp + 0x88u;  // 00171726 lea ecx, [esp+0x88]
    CallAt(c, 0x00015A90, 0x00171732);  // 0017172D call 0x00015A90
    c.edx = R32(c.esp + 0x80u);  // 00171732 mov edx, [esp+0x80]
    c.edi = c.edx + c.ebp * 1;  // 00171739 lea edi, [edx+ebp*1]
loc_0017173C:
    c.eax = c.edi;  // 0017173C mov eax, edi
    c.eax = R32(c.eax);  // 0017173E mov eax, [eax]
    Push(c, c.eax);  // 00171740 push eax
    c.ecx = c.esp + 0x60u;  // 00171741 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00171745 push ecx
    CallAt(c, R32(0x922B20u), 0x0017174C);  // 00171746 call [0x00922B20]
    c.edx = R32(c.eax);  // 0017174C mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 0017174E mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00171752 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 00171755 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 00171759 mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 0017175C lea eax, [esp+0x40]
    Push(c, c.eax);  // 00171760 push eax
    c.ecx = c.esp + 0x50u;  // 00171761 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00171765 push ecx
    W32(c.esp + 0x5Cu, c.edx);  // 00171766 mov [esp+0x5C], edx
    CallAt(c, R32(0x92226Cu), 0x00171770);  // 0017176A call [0x0092226C]
    FstpF_a2_r15(c, c.esp + 0x2Cu);  // 00171770 fstp [esp+0x2C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00171774 mov ecx, [esp+0x2C]
    W32(c.esp + 0x20u, c.ecx);  // 00171778 mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0017177C movss xmm0, dword ptr [esp+0x20]
    c.esp = c.esp + 0x10u;  // 00171782 add esp, 0x10
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 0017178A jbe 0x00171793
        c.eax = 0x1u;  // 0017178C mov eax, 0x01
        goto loc_00171795;  // 00171791 jmp 0x00171795
    }
    c.eax = 0u;  // 00171793 xor eax, eax
loc_00171795:
    c.xmm[0] = X86Xmm{};  // 00171795 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00171798 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf_a2_r15(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0017179F lahf
    if (!EvenParity_a2_r15(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00171802;  // 001717A3 jnp 0x00171802
    c.edx = R32(c.esp + 0x24u);  // 001717A5 mov edx, [esp+0x24]
    W32(c.esp + 0x10u, c.edx);  // 001717A9 mov [esp+0x10], edx
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 001717AD movss xmm1, dword ptr [esp+0x10]
    W32(c.esp + 0x28u, c.ecx);  // 001717B3 mov [esp+0x28], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x28u)) {  // 001717BC jbe 0x001717C5
        c.eax = 0x1u;  // 001717BE mov eax, 0x01
        goto loc_001717C7;  // 001717C3 jmp 0x001717C7
    }
    c.eax = 0u;  // 001717C5 xor eax, eax
loc_001717C7:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 001717C7 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf_a2_r15(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001717CE lahf
    if (!EvenParity_a2_r15(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00171802;  // 001717D2 jnp 0x00171802
    if (c.ebx >= R32(c.esp + 0x88u)) {  // 001717DB jb 0x001717F8
        c.eax = c.esi + 0x3u;  // 001717DD lea eax, [esi+0x03]
        Push(c, c.eax);  // 001717E0 push eax
        Push(c, c.esi);  // 001717E1 push esi
        c.ecx = c.esp + 0x88u;  // 001717E2 lea ecx, [esp+0x88]
        CallAt(c, 0x00015A90, 0x001717EE);  // 001717E9 call 0x00015A90
        c.ecx = R32(c.esp + 0x80u);  // 001717EE mov ecx, [esp+0x80]
        c.edi = c.ecx + c.ebp * 1;  // 001717F5 lea edi, [ecx+ebp*1]
    }
    Push(c, c.edi);  // 001717F8 push edi
    c.ecx = c.esp + 0x30u;  // 001717F9 lea ecx, [esp+0x30]
    CallAt(c, 0x00015B50, 0x00171802);  // 001717FD call 0x00015B50
loc_00171802:
    c.eax = R32(c.esp + 0x88u);  // 00171802 mov eax, [esp+0x88]
    c.esi = c.esi + 1u;  // 00171809 inc esi
    c.edx = c.esi - 0x1u;  // 0017180A lea edx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0017180D add ebp, 0x04
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_001716E0;  // 00171812 jl 0x001716E0
loc_00171818:
    c.ebp = R32(c.esp + 0x34u);  // 00171818 mov ebp, [esp+0x34]
    c.eax = R32(c.esp + 0x9Cu);  // 0017181C mov eax, [esp+0x9C]
    if (int32_t(c.ebp) < int32_t(c.eax)) c.eax = c.ebp;  // 00171823 cmp ebp, eax / 00171825 cmovl eax, ebp
    if (int32_t(c.eax) <= 0) goto loc_00171650;  // 0017182A jle 0x00171650
    c.ebx = R32(c.esp + 0x2Cu);  // 00171830 mov ebx, [esp+0x2C]
    W32(c.esp + 0x10u, c.eax);  // 00171834 mov [esp+0x10], eax
loc_00171838:
    Push(c, c.ebp);  // 00171838 push ebp
    CallAt(c, R32(0x92222Cu), 0x0017183F);  // 00171839 call [0x0092222C]
    c.esi = c.eax;  // 0017183F mov esi, eax
    c.esp = c.esp + 0x4u;  // 00171841 add esp, 0x04
    if (c.esi >= c.ebp) {  // 00171846 jb 0x00171861
        c.eax = c.esi + 0x4u;  // 00171848 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0017184B push eax
        c.ecx = c.esi + 0x1u;  // 0017184C lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0017184F push ecx
        c.ecx = c.esp + 0x34u;  // 00171850 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x00171859);  // 00171854 call 0x00015A90
        c.ebx = R32(c.esp + 0x2Cu);  // 00171859 mov ebx, [esp+0x2C]
        c.ebp = R32(c.esp + 0x34u);  // 0017185D mov ebp, [esp+0x34]
    }
    c.edi = R32(c.ebx + c.esi * 4);  // 00171861 mov edi, [ebx+esi*4]
    Push(c, 0x10u);  // 00171864 push 0x10
    CallAt(c, R32(0x922928u), 0x0017186C);  // 00171866 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017186C add esp, 0x04
    if (c.eax != 0) {  // 00171871 jz 0x0017188F
        c.edx = R32(c.esp + 0x98u);  // 00171873 mov edx, [esp+0x98]
        W32(c.eax, 0x7F4B00u);  // 0017187A mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x171450u);  // 00171880 mov dword ptr [eax+0x04], 0x171450
        W32(c.eax + 0x8u, c.edi);  // 00171887 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.edx);  // 0017188A mov [eax+0x0C], edx
        goto loc_00171891;  // 0017188D jmp 0x00171891
    }
    c.eax = 0u;  // 0017188F xor eax, eax
loc_00171891:
    Push(c, 0x0u);  // 00171891 push 0x00
    Push(c, c.eax);  // 00171893 push eax
    Push(c, c.edi);  // 00171894 push edi
    Push(c, 0x0u);  // 00171895 push 0x00
    Push(c, 0x0u);  // 00171897 push 0x00
    Push(c, 0x0u);  // 00171899 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001718A1);  // 0017189B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001718A1 add esp, 0x18
    ua = c.esi; ub = c.ebp;
    c.edx = c.esi;  // 001718A6 mov edx, esi
    if (ua >= ub) goto loc_001718E1;  // 001718A8 jnb 0x001718E1
    c.ecx = c.ebx + c.ebp * 4;  // 001718AA lea ecx, [ebx+ebp*4]
    ua = c.ebx; ub = c.ecx;
    c.eax = c.ebx;  // 001718AF mov eax, ebx
    if (ua == ub) goto loc_001718E1;  // 001718B1 jz 0x001718E1
loc_001718B3:
    if (c.edx != 0) {  // 001718B5 jz 0x001718C1
        c.eax = c.eax + 0x4u;  // 001718B7 add eax, 0x04
        c.edx = c.edx - 1u;  // 001718BA dec edx
        if (c.eax != c.ecx) goto loc_001718B3;  // 001718BD jnz 0x001718B3
        goto loc_001718E1;  // 001718BF jmp 0x001718E1
    }
    if (c.eax == c.ecx) goto loc_001718E1;  // 001718C3 jz 0x001718E1
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 001718C5 add ecx, 0xFFFFFFFC
    if (c.eax == c.ecx) goto loc_001718DC;  // 001718CA jz 0x001718DC
    c.esp = c.esp;  // 001718CC lea esp, [esp]
loc_001718D0:
    c.edx = R32(c.eax + 0x4u);  // 001718D0 mov edx, [eax+0x04]
    W32(c.eax, c.edx);  // 001718D3 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 001718D5 add eax, 0x04
    if (c.eax != c.ecx) goto loc_001718D0;  // 001718DA jnz 0x001718D0
loc_001718DC:
    c.ebp = c.ebp - 1u;  // 001718DC dec ebp
    W32(c.esp + 0x34u, c.ebp);  // 001718DD mov [esp+0x34], ebp
loc_001718E1:
    Push(c, 0x3F800000u);  // 001718E1 push 0x3F800000
    Push(c, 0x3F000000u);  // 001718E6 push 0x3F000000
    CallAt(c, R32(0x922238u), 0x001718F1);  // 001718EB call [0x00922238]
    FstpF_a2_r15(c, c.esp + 0x4u);  // 001718F1 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 001718F5 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x001718FD);  // 001718F8 call 0x0011E4F0
    c.eax = R32(c.esp + 0x14u);  // 001718FD mov eax, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00171901 add esp, 0x04
    c.eax = c.eax - 1u;  // 00171904 dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 00171905 mov [esp+0x10], eax
    if (ua != 0) goto loc_00171838;  // 00171909 jnz 0x00171838
    goto loc_00171650;  // 0017190F jmp 0x00171650
}

// BroScr_MgGetNewUser (001A63A0): (mg): finds a new user for the MG42: the nearest friendly AI not busy, sent to the gun, waiting on its death to find another
void BroScr_MgGetNewUser(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001A63A0 push 0xFFFFFFFF
    Push(c, 0x37040Fu);  // 001A63A2 push 0x37040F
    c.eax = R32(c.fs_base);  // 001A63A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001A63AD push eax
    W32(c.fs_base, c.esp);  // 001A63AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 001A63B5 sub esp, 0x2C
    Push(c, c.ebx);  // 001A63B8 push ebx
    Push(c, c.ebp);  // 001A63B9 push ebp
    Push(c, c.esi);  // 001A63BA push esi
    Push(c, c.edi);  // 001A63BB push edi
    c.edi = 0u;  // 001A63BC xor edi, edi
    W32(c.esp + 0x18u, c.edi);  // 001A63BE mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 001A63C2 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 001A63C6 mov [esp+0x20], edi
    c.ebp = 0u;  // 001A63CA xor ebp, ebp
    W32(c.esp + 0x44u, c.edi);  // 001A63CC mov [esp+0x44], edi
    W32(c.esp + 0x24u, c.ebp);  // 001A63D0 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.edi);  // 001A63D4 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 001A63D8 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 001A63DC mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 001A63E0 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 001A63E4 mov [esp+0x38], edi
    SetLow8(c.ebx, 0x2u);  // 001A63E8 mov bl, 0x02
    Push(c, 0x839E80u);  // 001A63EA push 0x839E80
    c.ecx = c.esp + 0x14u;  // 001A63EF lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 001A63F3 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011EB50, 0x001A63FC);  // 001A63F7 call 0x0011EB50
    Push(c, c.edi);  // 001A63FC push edi
    c.ecx = c.esp + 0x1Cu;  // 001A63FD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001A6401 push ecx
    c.eax = 0xA106E9BDu;  // 001A6402 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 001A6407 push eax
    c.edx = c.esp + 0x1Cu;  // 001A6408 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001A640C push edx
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 001A640D mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011F5D0, 0x001A6417);  // 001A6412 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001A6417 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001A641A lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 001A641E mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x001A6427);  // 001A6422 call 0x0011D640
    Push(c, 0x839E8Cu);  // 001A6427 push 0x839E8C
    c.ecx = c.esp + 0x14u;  // 001A642C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001A6435);  // 001A6430 call 0x0011EB50
    Push(c, c.edi);  // 001A6435 push edi
    c.ecx = c.esp + 0x34u;  // 001A6436 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 001A643A push ecx
    c.eax = 0xA106E9BDu;  // 001A643B mov eax, 0xA106E9BD
    Push(c, c.eax);  // 001A6440 push eax
    c.edx = c.esp + 0x1Cu;  // 001A6441 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001A6445 push edx
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 001A6446 mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011F5D0, 0x001A6450);  // 001A644B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001A6450 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001A6453 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 001A6457 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x001A6460);  // 001A645B call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 001A6460 mov eax, [esp+0x38]
    c.ecx = 0u;  // 001A6464 xor ecx, ecx
    c.esi = 0u;  // 001A6466 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 001A646A setnle cl
    if (c.ecx == c.edi) goto loc_001A64B0;  // 001A646F jz 0x001A64B0
loc_001A6471:
    if (c.esi < c.eax) {  // 001A6473 jnb 0x001A647E
        c.eax = R32(c.esp + 0x30u);  // 001A6475 mov eax, [esp+0x30]
        c.eax = c.eax + c.esi * 4;  // 001A6479 lea eax, [eax+esi*4]
        goto loc_001A6496;  // 001A647C jmp 0x001A6496
    }
    c.eax = c.esi + 0x1u;  // 001A647E lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 001A6481 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 001A6484 push ecx
    Push(c, c.eax);  // 001A6485 push eax
    c.ecx = c.esp + 0x38u;  // 001A6486 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x001A648F);  // 001A648A call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 001A648F mov edx, [esp+0x30]
    c.eax = c.edx + c.esi * 4;  // 001A6493 lea eax, [edx+esi*4]
loc_001A6496:
    Push(c, c.eax);  // 001A6496 push eax
    c.ecx = c.esp + 0x1Cu;  // 001A6497 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015B50, 0x001A64A0);  // 001A649B call 0x00015B50
    c.eax = R32(c.esp + 0x38u);  // 001A64A0 mov eax, [esp+0x38]
    c.esi = c.esi + 1u;  // 001A64A4 inc esi
    c.ecx = 0u;  // 001A64A5 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 001A64A9 setl cl
    if (c.ecx != c.edi) goto loc_001A6471;  // 001A64AE jnz 0x001A6471
loc_001A64B0:
    c.ecx = R32(c.esp + 0x20u);  // 001A64B0 mov ecx, [esp+0x20]
    c.eax = 0u;  // 001A64B4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 001A64B8 setnle al
    if (c.eax == c.edi) goto loc_001A65FB;  // 001A64BD jz 0x001A65FB
    c.ebx = 0u;  // 001A64C3 xor ebx, ebx
    c.edi = 0x1u;  // 001A64C5 mov edi, 0x01
    c.ebx = c.ebx;  // 001A64CA lea ebx, [ebx]
loc_001A64D0:
    c.ebp = c.edi - 0x1u;  // 001A64D0 lea ebp, [edi-0x01]
    if (c.ebp < c.ecx) {  // 001A64D5 jnb 0x001A64DF
        c.eax = R32(c.esp + 0x18u);  // 001A64D7 mov eax, [esp+0x18]
        c.eax = c.eax + c.ebx;  // 001A64DB add eax, ebx
        goto loc_001A64F4;  // 001A64DD jmp 0x001A64F4
    }
    c.ecx = c.edi + 0x3u;  // 001A64DF lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 001A64E2 push ecx
    Push(c, c.edi);  // 001A64E3 push edi
    c.ecx = c.esp + 0x20u;  // 001A64E4 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x001A64ED);  // 001A64E8 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 001A64ED mov edx, [esp+0x18]
    c.eax = c.ebx + c.edx * 1;  // 001A64F1 lea eax, [ebx+edx*1]
loc_001A64F4:
    c.esi = R32(c.eax);  // 001A64F4 mov esi, [eax]
    Push(c, c.esi);  // 001A64F6 push esi
    CallAt(c, R32(0x922214u), 0x001A64FD);  // 001A64F7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A64FD add esp, 0x04
    if (c.eax == 0) goto loc_001A65D3;  // 001A6502 jz 0x001A65D3
    Push(c, c.esi);  // 001A6508 push esi
    CallAt(c, 0x0011DB20, 0x001A650E);  // 001A6509 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001A650E add esp, 0x04
    if (c.eax == 0) goto loc_001A65D3;  // 001A6513 jz 0x001A65D3
    Push(c, 0xEC070BE6u);  // 001A6519 push 0xEC070BE6
    c.ecx = c.eax;  // 001A651E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A6525);  // 001A6520 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001A6527 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001A652D jz 0x001A6533
        c.eax = R32(c.eax);  // 001A652F mov eax, [eax]
        goto loc_001A6535;  // 001A6531 jmp 0x001A6535
    }
    c.eax = c.ecx;  // 001A6533 mov eax, ecx
loc_001A6535:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001A6537 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001A65D3;  // 001A653C jz 0x001A65D3
    if (c.ebp < R32(c.esp + 0x20u)) {  // 001A6546 jnb 0x001A6550
        c.eax = R32(c.esp + 0x18u);  // 001A6548 mov eax, [esp+0x18]
        c.eax = c.eax + c.ebx;  // 001A654C add eax, ebx
        goto loc_001A6565;  // 001A654E jmp 0x001A6565
    }
    c.ecx = c.edi + 0x3u;  // 001A6550 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 001A6553 push ecx
    Push(c, c.edi);  // 001A6554 push edi
    c.ecx = c.esp + 0x20u;  // 001A6555 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x001A655E);  // 001A6559 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 001A655E mov edx, [esp+0x18]
    c.eax = c.ebx + c.edx * 1;  // 001A6562 lea eax, [ebx+edx*1]
loc_001A6565:
    c.eax = R32(c.eax);  // 001A6565 mov eax, [eax]
    Push(c, c.eax);  // 001A6567 push eax
    CallAt(c, 0x0011DB20, 0x001A656D);  // 001A6568 call 0x0011DB20
    c.esi = c.eax;  // 001A656D mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A656F add esp, 0x04
    if (c.esi == 0) {  // 001A6574 jnz 0x001A657B
        c.esi = 0x922E94u;  // 001A6576 mov esi, 0x922E94
    }
    Push(c, 0xEC070BE6u);  // 001A657B push 0xEC070BE6
    c.ecx = c.esi;  // 001A6580 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A6587);  // 001A6582 call 0x0011DB70
    if (c.eax == 0) {  // 001A6589 jnz 0x001A659D
        c.eax = R32(0x922EC0u);  // 001A658B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A6590 push eax
        Push(c, 0xEC070BE6u);  // 001A6591 push 0xEC070BE6
        c.ecx = c.esi;  // 001A6596 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A659D);  // 001A6598 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x50u);  // 001A659D mov ecx, [esp+0x50]
    if (R32(c.eax) != c.ecx) goto loc_001A65D3;  // 001A65A3 jnz 0x001A65D3
    if (c.ebp < R32(c.esp + 0x20u)) {  // 001A65A9 jnb 0x001A65B4
        c.edx = R32(c.esp + 0x18u);  // 001A65AB mov edx, [esp+0x18]
        c.eax = c.ebx + c.edx * 1;  // 001A65AF lea eax, [ebx+edx*1]
        goto loc_001A65C9;  // 001A65B2 jmp 0x001A65C9
    }
    c.eax = c.edi + 0x3u;  // 001A65B4 lea eax, [edi+0x03]
    Push(c, c.eax);  // 001A65B7 push eax
    Push(c, c.edi);  // 001A65B8 push edi
    c.ecx = c.esp + 0x20u;  // 001A65B9 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x001A65C2);  // 001A65BD call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 001A65C2 mov ecx, [esp+0x18]
    c.eax = c.ebx + c.ecx * 1;  // 001A65C6 lea eax, [ebx+ecx*1]
loc_001A65C9:
    Push(c, c.eax);  // 001A65C9 push eax
    c.ecx = c.esp + 0x28u;  // 001A65CA lea ecx, [esp+0x28]
    CallAt(c, 0x00015B50, 0x001A65D3);  // 001A65CE call 0x00015B50
loc_001A65D3:
    c.ecx = R32(c.esp + 0x20u);  // 001A65D3 mov ecx, [esp+0x20]
    c.edi = c.edi + 1u;  // 001A65D7 inc edi
    c.eax = 0u;  // 001A65D8 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 001A65DA add ebx, 0x04
    c.edx = c.edi - 0x1u;  // 001A65DD lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 001A65E2 setl al
    if (c.eax != 0) goto loc_001A64D0;  // 001A65E7 jnz 0x001A64D0
    c.ebx = R32(c.esp + 0x2Cu);  // 001A65ED mov ebx, [esp+0x2C]
    if (c.ebx != 0) goto loc_001A664F;  // 001A65F3 jnz 0x001A664F
    c.ebp = R32(c.esp + 0x24u);  // 001A65F5 mov ebp, [esp+0x24]
    c.edi = 0u;  // 001A65F9 xor edi, edi
loc_001A65FB:
    c.eax = R32(c.esp + 0x30u);  // 001A65FB mov eax, [esp+0x30]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 001A6601 mov byte ptr [esp+0x44], 0x01
    if (ua != ub) {  // 001A6606 jz 0x001A6611
        Push(c, c.eax);  // 001A6608 push eax
        CallAt(c, 0x002F5E10, 0x001A660E);  // 001A6609 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001A660E add esp, 0x04
    }
    ua = c.ebp; ub = c.edi;
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 001A6613 mov byte ptr [esp+0x44], 0x00
    if (ua != ub) {  // 001A6618 jz 0x001A6623
        Push(c, c.ebp);  // 001A661A push ebp
        CallAt(c, 0x002F5E10, 0x001A6620);  // 001A661B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001A6620 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 001A6623 mov eax, [esp+0x18]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 001A6629 mov dword ptr [esp+0x44], 0xFFFFFFFF
    if (ua != ub) {  // 001A6631 jz 0x001A663C
        Push(c, c.eax);  // 001A6633 push eax
        CallAt(c, 0x002F5E10, 0x001A6639);  // 001A6634 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001A6639 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 001A663C mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 001A6640 pop edi
    c.esi = Pop(c);  // 001A6641 pop esi
    c.ebp = Pop(c);  // 001A6642 pop ebp
    W32(c.fs_base, c.ecx);  // 001A6643 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001A664A pop ebx
    c.esp = c.esp + 0x38u;  // 001A664B add esp, 0x38
    return Ret(c);  // 001A664E ret
loc_001A664F:
    c.ebp = R32(c.esp + 0x4Cu);  // 001A664F mov ebp, [esp+0x4C]
loc_001A6653:
    c.eax = 0x262A34D8u;  // 001A6653 mov eax, 0x262A34D8
    Push(c, c.eax);  // 001A6658 push eax
    Push(c, c.ecx);  // 001A6659 push ecx
    c.eax = c.esp;  // 001A665A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001A665C mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 001A6660 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x001A6667);  // 001A6662 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001A6667 add esp, 0x08
    c.esi = 0u;  // 001A666A xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_001A6653;  // 001A666E jle 0x001A6653
loc_001A6672:
    if (c.esi >= c.ebx) goto loc_001A667D;  // 001A6670 cmp esi, ebx (here and on the way back) / 001A6672 jnb 0x001A667D
    c.eax = R32(c.esp + 0x24u);  // 001A6674 mov eax, [esp+0x24]
    c.eax = c.eax + c.esi * 4;  // 001A6678 lea eax, [eax+esi*4]
    goto loc_001A6699;  // 001A667B jmp 0x001A6699
loc_001A667D:
    c.eax = c.esi + 0x1u;  // 001A667D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 001A6680 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 001A6683 push ecx
    Push(c, c.eax);  // 001A6684 push eax
    c.ecx = c.esp + 0x2Cu;  // 001A6685 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x001A668E);  // 001A6689 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 001A668E mov edx, [esp+0x24]
    c.ebx = R32(c.esp + 0x2Cu);  // 001A6692 mov ebx, [esp+0x2C]
    c.eax = c.edx + c.esi * 4;  // 001A6696 lea eax, [edx+esi*4]
loc_001A6699:
    c.eax = R32(c.eax);  // 001A6699 mov eax, [eax]
    Push(c, c.eax);  // 001A669B push eax
    CallAt(c, 0x0011DB20, 0x001A66A1);  // 001A669C call 0x0011DB20
    c.edi = c.eax;  // 001A66A1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001A66A3 add esp, 0x04
    if (c.edi == 0) {  // 001A66A8 jnz 0x001A66AF
        c.edi = 0x922E94u;  // 001A66AA mov edi, 0x922E94
    }
    Push(c, 0x7B1E85BAu);  // 001A66AF push 0x7B1E85BA
    c.ecx = c.edi;  // 001A66B4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001A66BB);  // 001A66B6 call 0x0011DB70
    if (c.eax == 0) {  // 001A66BD jnz 0x001A66D1
        c.eax = R32(0x922EC0u);  // 001A66BF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A66C4 push eax
        Push(c, 0x7B1E85BAu);  // 001A66C5 push 0x7B1E85BA
        c.ecx = c.edi;  // 001A66CA mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001A66D1);  // 001A66CC call 0x0011EA10
    }
    if (R32(c.eax) != 0x0u) {  // 001A66D4 jz 0x001A66E0
        c.esi = c.esi + 1u;  // 001A66D6 inc esi
        if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_001A6672;  // 001A66D9 jl 0x001A6672
        goto loc_001A6653;  // 001A66DB jmp 0x001A6653
    }
    if (c.esi >= c.ebx) {  // 001A66E2 jb 0x001A66F9
        c.ecx = c.esi + 0x4u;  // 001A66E4 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 001A66E7 push ecx
        c.edx = c.esi + 0x1u;  // 001A66E8 lea edx, [esi+0x01]
        Push(c, c.edx);  // 001A66EB push edx
        c.ecx = c.esp + 0x2Cu;  // 001A66EC lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x001A66F5);  // 001A66F0 call 0x00015A90
        c.ebx = R32(c.esp + 0x2Cu);  // 001A66F5 mov ebx, [esp+0x2C]
    }
    c.eax = R32(c.esp + 0x24u);  // 001A66F9 mov eax, [esp+0x24]
    c.ecx = c.esp + 0x14u;  // 001A66FD lea ecx, [esp+0x14]
    Push(c, 0x7FFF6Cu);  // 001A6701 push 0x7FFF6C
    Push(c, c.ecx);  // 001A6706 push ecx
    c.esi = c.eax + c.esi * 4;  // 001A6707 lea esi, [eax+esi*4]
    CallAt(c, 0x0011D890, 0x001A670F);  // 001A670A call 0x0011D890
    c.edx = R32(c.eax);  // 001A670F mov edx, [eax]
    c.eax = R32(c.esi);  // 001A6711 mov eax, [esi]
    Push(c, c.edx);  // 001A6713 push edx
    Push(c, c.eax);  // 001A6714 push eax
    CallAt(c, R32(0x9221A4u), 0x001A671B);  // 001A6715 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 001A671B add esp, 0x10
    goto loc_001A6653;  // 001A671E jmp 0x001A6653
}

// BroScr_InitFriendlyChainNodes (00138230): (level): the friendly chain nodes set up: each node by targetname linked to its chain and its triggers
void BroScr_InitFriendlyChainNodes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00138230 push 0xFFFFFFFF
    Push(c, 0x36BE40u);  // 00138232 push 0x36BE40
    c.eax = R32(c.fs_base);  // 00138237 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013823D push eax
    W32(c.fs_base, c.esp);  // 0013823E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x80u;  // 00138245 sub esp, 0x80
    Push(c, c.ebx);  // 0013824B push ebx
    Push(c, c.ebp);  // 0013824C push ebp
    c.ebx = 0u;  // 0013824D xor ebx, ebx
    Push(c, c.esi);  // 0013824F push esi
    Push(c, c.edi);  // 00138250 push edi
    W32(c.esp + 0x24u, c.ebx);  // 00138251 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00138255 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00138259 mov [esp+0x2C], ebx
    c.eax = c.esp + 0x24u;  // 0013825D lea eax, [esp+0x24]
    Push(c, c.eax);  // 00138261 push eax
    W32(c.esp + 0x9Cu, c.ebx);  // 00138262 mov [esp+0x9C], ebx
    CallAt(c, 0x0011F240, 0x0013826E);  // 00138269 call 0x0011F240
    c.esp = c.esp + 0x4u;  // 0013826E add esp, 0x04
    W32(c.esp + 0x30u, c.ebx);  // 00138271 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00138275 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 00138279 mov [esp+0x38], ebx
    W32(c.esp + 0x54u, c.ebx);  // 0013827D mov [esp+0x54], ebx
    W32(c.esp + 0x58u, c.ebx);  // 00138281 mov [esp+0x58], ebx
    W32(c.esp + 0x5Cu, c.ebx);  // 00138285 mov [esp+0x5C], ebx
    W32(c.esp + 0x60u, c.ebx);  // 00138289 mov [esp+0x60], ebx
    W32(c.esp + 0x64u, c.ebx);  // 0013828D mov [esp+0x64], ebx
    W32(c.esp + 0x68u, c.ebx);  // 00138291 mov [esp+0x68], ebx
    c.ecx = R32(c.esp + 0x2Cu);  // 00138295 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 00138299 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0013829D setnle al
    W8(c.esp + 0x98u, uint8_t(0x3u));  // 001382A0 mov byte ptr [esp+0x98], 0x03
    if (c.eax == c.ebx) goto loc_0013848F;  // 001382AA jz 0x0013848F
    c.edi = 0u;  // 001382B0 xor edi, edi
    c.esi = 0x1u;  // 001382B2 mov esi, 0x01
loc_001382B7:
    c.ebp = c.esi - 0x1u;  // 001382B7 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 001382BC jnb 0x001382C7
        c.ecx = R32(c.esp + 0x24u);  // 001382BE mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 001382C2 lea eax, [edi+ecx*1]
        goto loc_001382DB;  // 001382C5 jmp 0x001382DB
    }
    c.edx = c.esi + 0x3u;  // 001382C7 lea edx, [esi+0x03]
    Push(c, c.edx);  // 001382CA push edx
    Push(c, c.esi);  // 001382CB push esi
    c.ecx = c.esp + 0x2Cu;  // 001382CC lea ecx, [esp+0x2C]
    CallAt(c, 0x0045D480, 0x001382D5);  // 001382D0 call 0x0045D480
    c.eax = R32(c.esp + 0x24u);  // 001382D5 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 001382D9 add eax, edi
loc_001382DB:
    c.ecx = R32(c.eax);  // 001382DB mov ecx, [eax]
    Push(c, c.ecx);  // 001382DD push ecx
    CallAt(c, R32(0x922AD0u), 0x001382E4);  // 001382DE call [0x00922AD0]
    c.esp = c.esp + 0x4u;  // 001382E4 add esp, 0x04
    if (((c.eax & 0xFF) & 0x2u) != 0) goto loc_00138473;  // 001382E9 jnz 0x00138473
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 001382F3 jnb 0x001382FE
        c.edx = R32(c.esp + 0x24u);  // 001382F5 mov edx, [esp+0x24]
        c.ecx = c.edi + c.edx * 1;  // 001382F9 lea ecx, [edi+edx*1]
        goto loc_00138312;  // 001382FC jmp 0x00138312
    }
    c.eax = c.esi + 0x3u;  // 001382FE lea eax, [esi+0x03]
    Push(c, c.eax);  // 00138301 push eax
    Push(c, c.esi);  // 00138302 push esi
    c.ecx = c.esp + 0x2Cu;  // 00138303 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045D480, 0x0013830C);  // 00138307 call 0x0045D480
    c.ecx = R32(c.esp + 0x24u);  // 0013830C mov ecx, [esp+0x24]
    c.ecx = c.ecx + c.edi;  // 00138310 add ecx, edi
loc_00138312:
    c.edx = c.esp + 0x18u;  // 00138312 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00138316 push edx
    CallAt(c, 0x00119A80, 0x0013831C);  // 00138317 call 0x00119A80
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x18u;  // 0013831E lea ecx, [esp+0x18]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00138322 setnz bl
    CallAt(c, 0x0011D640, 0x0013832A);  // 00138325 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00138471;  // 0013832C jz 0x00138471
    Push(c, 0x82DDA8u);  // 00138332 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00138337 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00138340);  // 0013833B call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x98u, uint8_t(0x4u));  // 00138344 mov byte ptr [esp+0x98], 0x04
    if (ua < ub) {  // 0013834C jnb 0x00138357
        c.eax = R32(c.esp + 0x24u);  // 0013834E mov eax, [esp+0x24]
        c.ecx = c.edi + c.eax * 1;  // 00138352 lea ecx, [edi+eax*1]
        goto loc_0013836C;  // 00138355 jmp 0x0013836C
    }
    c.ecx = c.esi + 0x3u;  // 00138357 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0013835A push ecx
    Push(c, c.esi);  // 0013835B push esi
    c.ecx = c.esp + 0x2Cu;  // 0013835C lea ecx, [esp+0x2C]
    CallAt(c, 0x0045D480, 0x00138365);  // 00138360 call 0x0045D480
    c.edx = R32(c.esp + 0x24u);  // 00138365 mov edx, [esp+0x24]
    c.ecx = c.edi + c.edx * 1;  // 00138369 lea ecx, [edi+edx*1]
loc_0013836C:
    c.eax = c.esp + 0x1Cu;  // 0013836C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00138370 push eax
    CallAt(c, 0x00119A80, 0x00138376);  // 00138371 call 0x00119A80
    c.ecx = c.esp + 0x54u;  // 00138376 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0013837A push ecx
    c.edx = c.esp + 0x14u;  // 0013837B lea edx, [esp+0x14]
    Push(c, c.edx);  // 0013837F push edx
    Push(c, c.eax);  // 00138380 push eax
    W8(c.esp + 0xA4u, uint8_t(0x5u));  // 00138381 mov byte ptr [esp+0xA4], 0x05
    CallAt(c, 0x0011F1B0, 0x0013838E);  // 00138389 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 0013838E add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00138391 lea ecx, [esp+0x1C]
    W8(c.esp + 0x98u, uint8_t(0x4u));  // 00138395 mov byte ptr [esp+0x98], 0x04
    CallAt(c, 0x0011D640, 0x001383A2);  // 0013839D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 001383A2 lea ecx, [esp+0x10]
    W8(c.esp + 0x98u, uint8_t(0x3u));  // 001383A6 mov byte ptr [esp+0x98], 0x03
    CallAt(c, 0x0011D640, 0x001383B3);  // 001383AE call 0x0011D640
    Push(c, 0x833AD0u);  // 001383B3 push 0x833AD0
    c.ecx = c.esp + 0x18u;  // 001383B8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x001383C1);  // 001383BC call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x98u, uint8_t(0x6u));  // 001383C5 mov byte ptr [esp+0x98], 0x06
    if (ua < ub) {  // 001383CD jnb 0x001383D8
        c.eax = R32(c.esp + 0x24u);  // 001383CF mov eax, [esp+0x24]
        c.ecx = c.edi + c.eax * 1;  // 001383D3 lea ecx, [edi+eax*1]
        goto loc_001383ED;  // 001383D6 jmp 0x001383ED
    }
    c.ecx = c.esi + 0x3u;  // 001383D8 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 001383DB push ecx
    Push(c, c.esi);  // 001383DC push esi
    c.ecx = c.esp + 0x2Cu;  // 001383DD lea ecx, [esp+0x2C]
    CallAt(c, 0x0045D480, 0x001383E6);  // 001383E1 call 0x0045D480
    c.edx = R32(c.esp + 0x24u);  // 001383E6 mov edx, [esp+0x24]
    c.ecx = c.edi + c.edx * 1;  // 001383EA lea ecx, [edi+edx*1]
loc_001383ED:
    c.eax = c.esp + 0x20u;  // 001383ED lea eax, [esp+0x20]
    Push(c, c.eax);  // 001383F1 push eax
    CallAt(c, 0x0011CD30, 0x001383F7);  // 001383F2 call 0x0011CD30
    c.ecx = c.esp + 0x60u;  // 001383F7 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 001383FB push ecx
    c.edx = c.esp + 0x18u;  // 001383FC lea edx, [esp+0x18]
    Push(c, c.edx);  // 00138400 push edx
    Push(c, c.eax);  // 00138401 push eax
    W8(c.esp + 0xA4u, uint8_t(0x7u));  // 00138402 mov byte ptr [esp+0xA4], 0x07
    CallAt(c, 0x0011F1B0, 0x0013840F);  // 0013840A call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 0013840F add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 00138412 lea ecx, [esp+0x20]
    W8(c.esp + 0x98u, uint8_t(0x6u));  // 00138416 mov byte ptr [esp+0x98], 0x06
    CallAt(c, 0x0011D640, 0x00138423);  // 0013841E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00138423 lea ecx, [esp+0x14]
    W8(c.esp + 0x98u, uint8_t(0x3u));  // 00138427 mov byte ptr [esp+0x98], 0x03
    CallAt(c, 0x0011D640, 0x00138434);  // 0013842F call 0x0011D640
    c.eax = R32(c.esp + 0x5Cu);  // 00138434 mov eax, [esp+0x5C]
    if (int32_t(c.eax) <= 0) {  // 0013843A jnle 0x00138444
        c.eax = R32(c.esp + 0x68u);  // 0013843C mov eax, [esp+0x68]
        if (int32_t(c.eax) <= 0) goto loc_00138471;  // 00138442 jle 0x00138471
    }
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 00138448 jnb 0x00138452
        c.eax = R32(c.esp + 0x24u);  // 0013844A mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 0013844E add eax, edi
        goto loc_00138467;  // 00138450 jmp 0x00138467
    }
    c.ecx = c.esi + 0x3u;  // 00138452 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00138455 push ecx
    Push(c, c.esi);  // 00138456 push esi
    c.ecx = c.esp + 0x2Cu;  // 00138457 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045D480, 0x00138460);  // 0013845B call 0x0045D480
    c.edx = R32(c.esp + 0x24u);  // 00138460 mov edx, [esp+0x24]
    c.eax = c.edi + c.edx * 1;  // 00138464 lea eax, [edi+edx*1]
loc_00138467:
    Push(c, c.eax);  // 00138467 push eax
    c.ecx = c.esp + 0x34u;  // 00138468 lea ecx, [esp+0x34]
    CallAt(c, 0x001E5EC0, 0x00138471);  // 0013846C call 0x001E5EC0
loc_00138471:
    c.ebx = 0u;  // 00138471 xor ebx, ebx
loc_00138473:
    c.ecx = R32(c.esp + 0x2Cu);  // 00138473 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00138477 inc esi
    c.edx = 0u;  // 00138478 xor edx, edx
    c.eax = c.esi - 0x1u;  // 0013847A lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0013847D add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00138482 setl dl
    c.eax = c.edx;  // 00138485 mov eax, edx
    if (c.eax != c.ebx) goto loc_001382B7;  // 00138489 jnz 0x001382B7
loc_0013848F:
    W32(c.esp + 0x3Cu, c.ebx);  // 0013848F mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 00138493 mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 00138497 mov [esp+0x44], ebx
    W8(c.esp + 0x98u, uint8_t(0x8u));  // 0013849B mov byte ptr [esp+0x98], 0x08
loc_001384A3:
    c.eax = c.esp + 0x20u;  // 001384A3 lea eax, [esp+0x20]
    Push(c, 0x82355Cu);  // 001384A7 push 0x82355C
    Push(c, c.eax);  // 001384AC push eax
    CallAt(c, 0x0011A6B0, 0x001384B2);  // 001384AD call 0x0011A6B0
    Push(c, 0x82E058u);  // 001384B2 push 0x82E058
    Push(c, c.eax);  // 001384B7 push eax
    W8(c.esp + 0xA8u, uint8_t(0x9u));  // 001384B8 mov byte ptr [esp+0xA8], 0x09
    CallAt(c, 0x0011D7C0, 0x001384C5);  // 001384C0 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 001384C5 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 001384C8 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001384CC mov bl, al
    W8(c.esp + 0x98u, uint8_t(0x8u));  // 001384CE mov byte ptr [esp+0x98], 0x08
    CallAt(c, 0x0011D640, 0x001384DB);  // 001384D6 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00138641;  // 001384DD jz 0x00138641
    c.edi = R32(c.esp + 0x38u);  // 001384E3 mov edi, [esp+0x38]
    c.eax = 0u;  // 001384E7 xor eax, eax
    c.esi = 0u;  // 001384E9 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 001384ED setnle al
    if (c.eax == 0) goto loc_001385BE;  // 001384F2 jz 0x001385BE
loc_001384F8:
    if (c.esi < c.edi) {  // 001384FA jnb 0x00138505
        c.ecx = R32(c.esp + 0x30u);  // 001384FC mov ecx, [esp+0x30]
        c.eax = c.ecx + c.esi * 4;  // 00138500 lea eax, [ecx+esi*4]
        goto loc_00138521;  // 00138503 jmp 0x00138521
    }
    c.eax = c.esi + 0x1u;  // 00138505 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00138508 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0013850B push edx
    Push(c, c.eax);  // 0013850C push eax
    c.ecx = c.esp + 0x38u;  // 0013850D lea ecx, [esp+0x38]
    CallAt(c, 0x0045D480, 0x00138516);  // 00138511 call 0x0045D480
    c.eax = R32(c.esp + 0x30u);  // 00138516 mov eax, [esp+0x30]
    c.edi = R32(c.esp + 0x38u);  // 0013851A mov edi, [esp+0x38]
    c.eax = c.eax + c.esi * 4;  // 0013851E lea eax, [eax+esi*4]
loc_00138521:
    c.ecx = R32(c.eax);  // 00138521 mov ecx, [eax]
    Push(c, c.ecx);  // 00138523 push ecx
    c.edx = c.esp + 0x88u;  // 00138524 lea edx, [esp+0x88]
    Push(c, c.edx);  // 0013852B push edx
    CallAt(c, R32(0x922AB8u), 0x00138532);  // 0013852C call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00138532 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00138534 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x74u, c.ecx);  // 0013853C mov [esp+0x74], ecx
    c.edx = R32(c.eax + 0x4u);  // 00138540 mov edx, [eax+0x04]
    W32(c.esp + 0x78u, c.edx);  // 00138543 mov [esp+0x78], edx
    c.edx = R32(0x922EECu);  // 00138547 mov edx, [0x00922EEC]
    c.eax = R32(c.eax + 0x8u);  // 0013854D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x50u;  // 00138550 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00138554 push ecx
    Push(c, c.edx);  // 00138555 push edx
    W32(c.esp + 0x84u, c.eax);  // 00138556 mov [esp+0x84], eax
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0013855D movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00138563 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00138569 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922524u), 0x00138575);  // 0013856F call [0x00922524]
    c.eax = R32(c.esp + 0x58u);  // 00138575 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x5Cu);  // 00138579 mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 0013857D mov edx, [esp+0x60]
    W32(c.esp + 0x88u, c.eax);  // 00138581 mov [esp+0x88], eax
    c.eax = c.esp + 0x7Cu;  // 00138588 lea eax, [esp+0x7C]
    W32(c.esp + 0x8Cu, c.ecx);  // 0013858C mov [esp+0x8C], ecx
    Push(c, c.eax);  // 00138593 push eax
    c.ecx = c.esp + 0x8Cu;  // 00138594 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 0013859B push ecx
    W32(c.esp + 0x98u, c.edx);  // 0013859C mov [esp+0x98], edx
    CallAt(c, R32(0x922268u), 0x001385A9);  // 001385A3 call [0x00922268]
    { ST_a2_r15(c, 0) = ST_a2_r15(c, 0); x87_pop(c); }  // 001385A9 fstp st0
    c.esp = c.esp + 0x18u;  // 001385AB add esp, 0x18
    c.esi = c.esi + 1u;  // 001385AE inc esi
    c.eax = 0u;  // 001385AF xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 001385B3 setl al
    if (c.eax != 0) goto loc_001384F8;  // 001385B8 jnz 0x001384F8
loc_001385BE:
    Push(c, 0x832084u);  // 001385BE push 0x832084
    c.ecx = c.esp + 0x18u;  // 001385C3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x001385CC);  // 001385C7 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 001385CC lea edx, [esp+0x14]
    Push(c, c.edx);  // 001385D0 push edx
    c.eax = c.esp + 0x40u;  // 001385D1 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001385D5 push eax
    W8(c.esp + 0xA0u, uint8_t(0xAu));  // 001385D6 mov byte ptr [esp+0xA0], 0x0A
    CallAt(c, R32(0x9223D0u), 0x001385E4);  // 001385DE call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 001385E4 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 001385E7 lea ecx, [esp+0x14]
    W8(c.esp + 0x98u, uint8_t(0x8u));  // 001385EB mov byte ptr [esp+0x98], 0x08
    CallAt(c, 0x0011D640, 0x001385F8);  // 001385F3 call 0x0011D640
    c.eax = R32(c.esp + 0x44u);  // 001385F8 mov eax, [esp+0x44]
    c.esi = 0u;  // 001385FC xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_00138641;  // 00138600 jle 0x00138641
loc_00138604:
    if (c.esi >= c.eax) goto loc_0013860F;  // 00138602 cmp esi, eax (here and on the way back) / 00138604 jnb 0x0013860F
    c.ecx = R32(c.esp + 0x3Cu);  // 00138606 mov ecx, [esp+0x3C]
    c.eax = c.ecx + c.esi * 4;  // 0013860A lea eax, [ecx+esi*4]
    goto loc_00138627;  // 0013860D jmp 0x00138627
loc_0013860F:
    c.eax = c.esi + 0x1u;  // 0013860F lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00138612 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00138615 push edx
    Push(c, c.eax);  // 00138616 push eax
    c.ecx = c.esp + 0x44u;  // 00138617 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x00138620);  // 0013861B call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 00138620 mov eax, [esp+0x3C]
    c.eax = c.eax + c.esi * 4;  // 00138624 lea eax, [eax+esi*4]
loc_00138627:
    c.ecx = R32(c.eax);  // 00138627 mov ecx, [eax]
    Push(c, c.ecx);  // 00138629 push ecx
    c.edx = c.esp + 0x20u;  // 0013862A lea edx, [esp+0x20]
    Push(c, c.edx);  // 0013862E push edx
    CallAt(c, R32(0x922DE0u), 0x00138635);  // 0013862F call [0x00922DE0]
    c.eax = R32(c.esp + 0x4Cu);  // 00138635 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 00138639 add esp, 0x08
    c.esi = c.esi + 1u;  // 0013863C inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00138604;  // 0013863F jl 0x00138604
loc_00138641:
    CallAt(c, 0x00181CE0, 0x00138646);  // 00138641 call 0x00181CE0
    goto loc_001384A3;  // 00138646 jmp 0x001384A3
}

// BroScr_AnimScript_Turret (001B9340): (self): the turret anim script: the actor's aim weights and blend set by its turret's state, each frame
void BroScr_AnimScript_Turret(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 001B9340 push 0xFFFFFFFF
    Push(c, 0x370FB8u);  // 001B9342 push 0x370FB8
    c.eax = R32(c.fs_base);  // 001B9347 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001B934D push eax
    W32(c.fs_base, c.esp);  // 001B934E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 001B9355 sub esp, 0x1C
    Push(c, c.ebx);  // 001B9358 push ebx
    Push(c, c.ebp);  // 001B9359 push ebp
    Push(c, c.esi);  // 001B935A push esi
    c.esi = R32(c.esp + 0x38u);  // 001B935B mov esi, [esp+0x38]
    Push(c, c.edi);  // 001B935F push edi
    Push(c, 0x7B4E7F7u);  // 001B9360 push 0x7B4E7F7
    Push(c, c.esi);  // 001B9365 push esi
    CallAt(c, R32(0x922188u), 0x001B936C);  // 001B9366 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001B936C add esp, 0x08
    c.eax = 0xEF68C4D4u;  // 001B936F mov eax, 0xEF68C4D4
    Push(c, c.eax);  // 001B9374 push eax
    Push(c, c.ecx);  // 001B9375 push ecx
    c.eax = c.esp;  // 001B9376 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001B9378 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001B937C mov [eax], esi
    CallAt(c, 0x001A1F50, 0x001B9383);  // 001B937E call 0x001A1F50
    c.esp = c.esp + 0x8u;  // 001B9383 add esp, 0x08
    c.eax = 0x36B1A5u;  // 001B9386 mov eax, 0x36B1A5
    Push(c, c.eax);  // 001B938B push eax
    Push(c, c.ecx);  // 001B938C push ecx
    c.eax = c.esp;  // 001B938D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001B938F mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001B9393 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x001B939A);  // 001B9395 call 0x001AD3F0
    Push(c, c.esi);  // 001B939A push esi
    CallAt(c, 0x0011DB20, 0x001B93A0);  // 001B939B call 0x0011DB20
    c.edi = c.eax;  // 001B93A0 mov edi, eax
    c.esp = c.esp + 0xCu;  // 001B93A2 add esp, 0x0C
    if (c.edi == 0) {  // 001B93A7 jnz 0x001B93AE
        c.edi = 0x922E94u;  // 001B93A9 mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001B93AE push 0x175567A8
    c.ecx = c.edi;  // 001B93B3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B93BA);  // 001B93B5 call 0x0011DB70
    if (c.eax == 0) {  // 001B93BC jnz 0x001B93D0
        c.eax = R32(0x922EB4u);  // 001B93BE mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B93C3 push eax
        Push(c, 0x175567A8u);  // 001B93C4 push 0x175567A8
        c.ecx = c.edi;  // 001B93C9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B93D0);  // 001B93CB call 0x0011EA10
    }
    W32(c.eax, 0x371AB2u);  // 001B93D0 mov dword ptr [eax], 0x371AB2
    LoadSS(c, 0, R32(0x922EACu));  // 001B93D6 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EF8u);  // 001B93DE mov eax, [0x00922EF8]
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001B93E5 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001B93EB movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001B93F1 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 001B93F7 movss [esp+0x10], xmm0
    if (ua != 0) {  // 001B93FD jz 0x001B9404
        c.ecx = c.eax + 0x4u;  // 001B93FF lea ecx, [eax+0x04]
        goto loc_001B9406;  // 001B9402 jmp 0x001B9406
    }
    c.ecx = 0u;  // 001B9404 xor ecx, ecx
loc_001B9406:
    c.ebx = R32(c.esp + 0x4Cu);  // 001B9406 mov ebx, [esp+0x4C]
    c.eax = c.esp + 0x10u;  // 001B940A lea eax, [esp+0x10]
    Push(c, c.eax);  // 001B940E push eax
    c.edx = c.esp + 0x18u;  // 001B940F lea edx, [esp+0x18]
    Push(c, c.edx);  // 001B9413 push edx
    c.eax = c.esp + 0x20u;  // 001B9414 lea eax, [esp+0x20]
    Push(c, c.eax);  // 001B9418 push eax
    c.edx = c.esp + 0x28u;  // 001B9419 lea edx, [esp+0x28]
    Push(c, c.edx);  // 001B941D push edx
    Push(c, c.ecx);  // 001B941E push ecx
    c.eax = c.esp;  // 001B941F mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001B9421 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 001B9425 push ecx
    W32(c.eax, c.ebx);  // 001B9426 mov [eax], ebx
    c.ecx = R32(c.ecx);  // 001B9428 mov ecx, [ecx]
    c.eax = c.esp;  // 001B942A mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001B942C mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 001B9430 mov [eax], ecx
    CallAt(c, 0x0019F550, 0x001B9437);  // 001B9432 call 0x0019F550
    c.esp = c.esp + 0x18u;  // 001B9437 add esp, 0x18
    CallAt(c, R32(0x9223C4u), 0x001B9440);  // 001B943A call [0x009223C4]
    Push(c, 0x82C0E0u);  // 001B9440 push 0x82C0E0
    c.ecx = c.esp + 0x40u;  // 001B9445 lea ecx, [esp+0x40]
    c.edi = c.eax;  // 001B9449 mov edi, eax
    CallAt(c, 0x0011EB50, 0x001B9450);  // 001B944B call 0x0011EB50
    c.ebp = R32(c.esp + 0x44u);  // 001B9450 mov ebp, [esp+0x44]
    W32(c.esp + 0x34u, 0x0u);  // 001B9454 mov dword ptr [esp+0x34], 0x00
    c.esp = c.esp;  // 001B945C lea esp, [esp]
loc_001B9460:
    Push(c, c.ebx);  // 001B9460 push ebx
    CallAt(c, R32(0x922614u), 0x001B9467);  // 001B9461 call [0x00922614]
    c.esp = c.esp + 0x4u;  // 001B9467 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_001B95C5;  // 001B946C jz 0x001B95C5
    CallAt(c, R32(0x9223C4u), 0x001B9478);  // 001B9472 call [0x009223C4]
    if (int32_t(c.edi) > int32_t(c.eax)) goto loc_001B95C5;  // 001B947A jnle 0x001B95C5
    c.edx = R32(c.esp + 0x10u);  // 001B9480 mov edx, [esp+0x10]
    Push(c, c.edx);  // 001B9484 push edx
    CallAt(c, R32(0x922230u), 0x001B948B);  // 001B9485 call [0x00922230]
    c.eax = R32(c.esp + 0x18u);  // 001B948B mov eax, [esp+0x18]
    c.xmm[1] = X86Xmm{};  // 001B948F xorps xmm1, xmm1
    W32(c.esp + 0x48u, c.eax);  // 001B9492 mov [esp+0x48], eax
    x87_push(c, double(F(c.esp + 0x48u)));  // 001B9496 fld [esp+0x48]
    { double s = ST_a2_r15(c, 1); double d = ST_a2_r15(c, 0); ST_a2_r15(c, 0) = x87_prec(c, X87Add(d, s)); }  // 001B949A fadd st0, st1
    c.esp = c.esp + 0x4u;  // 001B949C add esp, 0x04
    FstpF_a2_r15(c, c.esp + 0x20u);  // 001B949F fstp [esp+0x20]
    c.eax = R32(c.esp + 0x20u);  // 001B94A3 mov eax, [esp+0x20]
    W32(c.esp + 0x44u, c.eax);  // 001B94A7 mov [esp+0x44], eax
    { ST_a2_r15(c, 0) = ST_a2_r15(c, 0); x87_pop(c); }  // 001B94AB fstp st0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 001B94AD movss xmm0, dword ptr [esp+0x44]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x24u, c.eax);  // 001B94B6 mov [esp+0x24], eax
    if (fa > fb) {  // 001B94BA jbe 0x001B94C3
        c.eax = 0x1u;  // 001B94BC mov eax, 0x01
        goto loc_001B94C5;  // 001B94C1 jmp 0x001B94C5
    }
    c.eax = 0u;  // 001B94C3 xor eax, eax
loc_001B94C5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B94C5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf_a2_r15(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001B94CC lahf
    if (EvenParity_a2_r15(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001B94D0 jnp 0x001B955C
        c.ecx = c.esp + 0x3Cu;  // 001B94D6 lea ecx, [esp+0x3C]
        Push(c, 0x82C09Cu);  // 001B94DA push 0x82C09C
        Push(c, c.ecx);  // 001B94DF push ecx
        CallAt(c, 0x0011D7C0, 0x001B94E5);  // 001B94E0 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001B94E5 add esp, 0x08
        if ((c.eax & 0xFF) == 0) {  // 001B94EA jnz 0x001B951D
            Push(c, 0x82C09Cu);  // 001B94EC push 0x82C09C
            c.ecx = c.esp + 0x40u;  // 001B94F1 lea ecx, [esp+0x40]
            CallAt(c, 0x0011DD20, 0x001B94FA);  // 001B94F5 call 0x0011DD20
            c.edx = c.esp + 0x4Cu;  // 001B94FA lea edx, [esp+0x4C]
            Push(c, c.edx);  // 001B94FE push edx
            Push(c, c.ecx);  // 001B94FF push ecx
            c.eax = c.esp;  // 001B9500 mov eax, esp
            W32(c.esp + 0x4Cu, c.esp);  // 001B9502 mov [esp+0x4C], esp
            W32(c.eax, c.esi);  // 001B9506 mov [eax], esi
            c.eax = R32(c.esp + 0x48u);  // 001B9508 mov eax, [esp+0x48]
            Push(c, c.eax);  // 001B950C push eax
            Push(c, 0x0u);  // 001B950D push 0x00
            Push(c, 0x0u);  // 001B950F push 0x00
            Push(c, 0x0u);  // 001B9511 push 0x00
            Push(c, 0x0u);  // 001B9513 push 0x00
            CallAt(c, 0x004B09E0, 0x001B951A);  // 001B9515 call 0x004B09E0
            c.esp = c.esp + 0x1Cu;  // 001B951A add esp, 0x1C
        }
        c.ecx = c.esp + 0x4Cu;  // 001B951D lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 001B9521 push ecx
        c.edx = c.esp + 0x28u;  // 001B9522 lea edx, [esp+0x28]
        Push(c, c.edx);  // 001B9526 push edx
        Push(c, c.ecx);  // 001B9527 push ecx
        c.eax = c.esp;  // 001B9528 mov eax, esp
        W32(c.esp + 0x50u, c.esp);  // 001B952A mov [esp+0x50], esp
        Push(c, 0x183AD0u);  // 001B952E push 0x183AD0
        Push(c, 0x0u);  // 001B9533 push 0x00
        Push(c, 0x0u);  // 001B9535 push 0x00
        Push(c, 0x0u);  // 001B9537 push 0x00
        Push(c, 0x0u);  // 001B9539 push 0x00
        W32(c.eax, c.esi);  // 001B953B mov [eax], esi
        CallAt(c, 0x001E4C80, 0x001B9542);  // 001B953D call 0x001E4C80
        c.esp = c.esp + 0x20u;  // 001B9542 add esp, 0x20
        c.eax = 0xEB04625Eu;  // 001B9545 mov eax, 0xEB04625E
        Push(c, c.eax);  // 001B954A push eax
        Push(c, c.ecx);  // 001B954B push ecx
        c.eax = c.esp;  // 001B954C mov eax, esp
        W32(c.esp + 0x4Cu, c.esp);  // 001B954E mov [esp+0x4C], esp
        W32(c.eax, c.ebx);  // 001B9552 mov [eax], ebx
        CallAt(c, 0x0011E570, 0x001B9559);  // 001B9554 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 001B9559 add esp, 0x08
    }
    c.eax = R32(c.esp + 0x18u);  // 001B955C mov eax, [esp+0x18]
    Push(c, c.eax);  // 001B9560 push eax
    CallAt(c, R32(0x922230u), 0x001B9567);  // 001B9561 call [0x00922230]
    c.ecx = R32(c.esp + 0x20u);  // 001B9567 mov ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.ecx);  // 001B956B mov [esp+0x48], ecx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 001B956F movss xmm0, dword ptr [esp+0x48]
    FstpF_a2_r15(c, c.esp + 0x28u);  // 001B9575 fstp [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 001B9579 addss xmm0, [esp+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 001B957F mulss xmm0, [0x0083EB9C]
    c.esp = c.esp + 0x4u;  // 001B9587 add esp, 0x04
    c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001B958A cvttss2si edi, xmm0
    CallAt(c, R32(0x9223C4u), 0x001B9594);  // 001B958E call [0x009223C4]
    c.edi = c.edi + c.eax;  // 001B9594 add edi, eax
    if (c.ebp == 0) goto loc_001B96BD;  // 001B9598 jz 0x001B96BD
    Push(c, 0x82641Cu);  // 001B959E push 0x82641C
    c.ecx = c.esp + 0x40u;  // 001B95A3 lea ecx, [esp+0x40]
    CallAt(c, 0x0011DD20, 0x001B95AC);  // 001B95A7 call 0x0011DD20
    Push(c, c.ecx);  // 001B95AC push ecx
    c.eax = c.esp;  // 001B95AD mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 001B95AF mov [esp+0x48], esp
    Push(c, c.ecx);  // 001B95B3 push ecx
    W32(c.eax, c.ebx);  // 001B95B4 mov [eax], ebx
    c.eax = c.esp;  // 001B95B6 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001B95B8 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 001B95BC mov [eax], esi
    CallAt(c, c.ebp, 0x001B95C0);  // 001B95BE call ebp
    goto loc_001B96BA;  // 001B95C0 jmp 0x001B96BA
loc_001B95C5:
    c.edx = c.esp + 0x3Cu;  // 001B95C5 lea edx, [esp+0x3C]
    Push(c, 0x802DA0u);  // 001B95C9 push 0x802DA0
    Push(c, c.edx);  // 001B95CE push edx
    CallAt(c, 0x0011D7C0, 0x001B95D4);  // 001B95CF call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001B95D4 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001B9636;  // 001B95D9 jnz 0x001B9636
    Push(c, 0x802DA0u);  // 001B95DB push 0x802DA0
    c.ecx = c.esp + 0x40u;  // 001B95E0 lea ecx, [esp+0x40]
    CallAt(c, 0x0011DD20, 0x001B95E9);  // 001B95E4 call 0x0011DD20
    Push(c, 0x10u);  // 001B95E9 push 0x10
    CallAt(c, R32(0x922928u), 0x001B95F1);  // 001B95EB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001B95F1 add esp, 0x04
    if (c.eax != 0) {  // 001B95F6 jz 0x001B960D
        c.ecx = R32(c.esp + 0x48u);  // 001B95F8 mov ecx, [esp+0x48]
        W32(c.eax, 0x7F4A28u);  // 001B95FC mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.ecx);  // 001B9602 mov [eax+0x04], ecx
        W32(c.eax + 0x8u, c.esi);  // 001B9605 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 001B9608 mov [eax+0x0C], ebx
        goto loc_001B960F;  // 001B960B jmp 0x001B960F
    }
    c.eax = 0u;  // 001B960D xor eax, eax
loc_001B960F:
    Push(c, 0x0u);  // 001B960F push 0x00
    Push(c, c.eax);  // 001B9611 push eax
    Push(c, c.esi);  // 001B9612 push esi
    Push(c, 0x0u);  // 001B9613 push 0x00
    Push(c, 0x0u);  // 001B9615 push 0x00
    Push(c, 0x0u);  // 001B9617 push 0x00
    CallAt(c, R32(0x922168u), 0x001B961F);  // 001B9619 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001B961F add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x001B9628);  // 001B9622 call [0x0092218C]
    if ((c.eax & 0xFF) == 0) goto loc_001B9636;  // 001B962A jz 0x001B9636
    Push(c, 0x0u);  // 001B962C push 0x00
    CallAt(c, 0x0011E540, 0x001B9633);  // 001B962E call 0x0011E540
    c.esp = c.esp + 0x4u;  // 001B9633 add esp, 0x04
loc_001B9636:
    CallAt(c, R32(0x9223C4u), 0x001B963C);  // 001B9636 call [0x009223C4]
    c.ecx = c.edi;  // 001B963C mov ecx, edi
    c.ecx = c.ecx - c.eax;  // 001B963E sub ecx, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 001B9640 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 001B9644 mulss xmm0, [0x0083EB4C]
    Push(c, 0x14u);  // 001B964C push 0x14
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001B964E movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x001B965A);  // 001B9654 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001B965A add esp, 0x04
    if (c.eax != 0) {  // 001B965F jz 0x001B967D
        c.edx = R32(c.esp + 0x28u);  // 001B9661 mov edx, [esp+0x28]
        W32(c.eax, 0x7F4BFCu);  // 001B9665 mov dword ptr [eax], 0x7F4BFC
        W32(c.eax + 0x4u, 0x183AD0u);  // 001B966B mov dword ptr [eax+0x04], 0x183AD0
        W32(c.eax + 0x8u, c.esi);  // 001B9672 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 001B9675 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ebx);  // 001B9678 mov [eax+0x10], ebx
        goto loc_001B967F;  // 001B967B jmp 0x001B967F
    }
    c.eax = 0u;  // 001B967D xor eax, eax
loc_001B967F:
    Push(c, 0x0u);  // 001B967F push 0x00
    Push(c, c.eax);  // 001B9681 push eax
    Push(c, c.esi);  // 001B9682 push esi
    Push(c, 0x0u);  // 001B9683 push 0x00
    Push(c, 0x0u);  // 001B9685 push 0x00
    Push(c, 0x0u);  // 001B9687 push 0x00
    CallAt(c, R32(0x922168u), 0x001B968F);  // 001B9689 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001B968F add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x001B9698);  // 001B9692 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001B969A jz 0x001B96A6
        Push(c, 0x0u);  // 001B969C push 0x00
        CallAt(c, 0x0011E540, 0x001B96A3);  // 001B969E call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001B96A3 add esp, 0x04
    }
    c.eax = 0xEB04625Eu;  // 001B96A6 mov eax, 0xEB04625E
    Push(c, c.eax);  // 001B96AB push eax
    Push(c, c.ecx);  // 001B96AC push ecx
    c.eax = c.esp;  // 001B96AD mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001B96AF mov [esp+0x4C], esp
    W32(c.eax, c.ebx);  // 001B96B3 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x001B96BA);  // 001B96B5 call 0x0011E570
loc_001B96BA:
    c.esp = c.esp + 0x8u;  // 001B96BA add esp, 0x08
loc_001B96BD:
    c.eax = R32(0x922EF8u);  // 001B96BD mov eax, [0x00922EF8]
    if (c.eax != 0) {  // 001B96C4 jz 0x001B96CB
        c.ecx = c.eax + 0x4u;  // 001B96C6 lea ecx, [eax+0x04]
        goto loc_001B96CD;  // 001B96C9 jmp 0x001B96CD
    }
    c.ecx = 0u;  // 001B96CB xor ecx, ecx
loc_001B96CD:
    c.eax = c.esp + 0x10u;  // 001B96CD lea eax, [esp+0x10]
    Push(c, c.eax);  // 001B96D1 push eax
    c.edx = c.esp + 0x18u;  // 001B96D2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 001B96D6 push edx
    c.eax = c.esp + 0x20u;  // 001B96D7 lea eax, [esp+0x20]
    Push(c, c.eax);  // 001B96DB push eax
    c.edx = c.esp + 0x28u;  // 001B96DC lea edx, [esp+0x28]
    Push(c, c.edx);  // 001B96E0 push edx
    Push(c, c.ecx);  // 001B96E1 push ecx
    c.eax = c.esp;  // 001B96E2 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 001B96E4 mov [esp+0x58], esp
    Push(c, c.ecx);  // 001B96E8 push ecx
    W32(c.eax, c.ebx);  // 001B96E9 mov [eax], ebx
    c.ecx = R32(c.ecx);  // 001B96EB mov ecx, [ecx]
    c.eax = c.esp;  // 001B96ED mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 001B96EF mov [esp+0x5C], esp
    W32(c.eax, c.ecx);  // 001B96F3 mov [eax], ecx
    CallAt(c, 0x0019F550, 0x001B96FA);  // 001B96F5 call 0x0019F550
    c.esp = c.esp + 0x18u;  // 001B96FA add esp, 0x18
    goto loc_001B9460;  // 001B96FD jmp 0x001B9460
}

// BroScr_UpdateWoundedTime (0019FA40): (self): the wounded time updated from the damage taken and the stance (pose hashes), with the wounded anims played
void BroScr_UpdateWoundedTime(X86Context& c) {
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0xCu)));  // 0019FA40 cvtsi2ss xmm0, [esp+0x0C]
    Push(c, c.ebx);  // 0019FA46 push ebx
    Push(c, c.ebp);  // 0019FA47 push ebp
    Push(c, c.esi);  // 0019FA48 push esi
    c.esi = R32(c.esp + 0x10u);  // 0019FA49 mov esi, [esp+0x10]
    Push(c, c.edi);  // 0019FA4D push edi
    Push(c, c.esi);  // 0019FA4E push esi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0019FA4F movss [esp+0x20], xmm0
    CallAt(c, R32(0x922B90u), 0x0019FA5B);  // 0019FA55 call [0x00922B90]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0019FA5B movss xmm0, dword ptr [esp+0x20]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0019FA61 cvtsi2ss xmm1, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0019FA65 divss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECE8u));  // 0019FA69 mulss xmm0, [0x0083ECE8]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0019FA71 movss [esp+0x20], xmm0
    c.ebp = R32(c.esp + 0x20u);  // 0019FA77 mov ebp, [esp+0x20]
    LoadSS(c, 0, R32(0x83EB20u));  // 0019FA7B movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x18u, c.ebp);  // 0019FA83 mov [esp+0x18], ebp
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0019FA87 movss xmm1, dword ptr [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0019FA8D add esp, 0x04
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0019FA93 jbe 0x0019FA9C
        c.eax = 0x1u;  // 0019FA95 mov eax, 0x01
        goto loc_0019FA9E;  // 0019FA9A jmp 0x0019FA9E
    }
    c.eax = 0u;  // 0019FA9C xor eax, eax
loc_0019FA9E:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0019FA9E cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf_a2_r15(c.xmm[1].f[0], F(0x83EAFCu)));  // 0019FAA9 lahf
    if (EvenParity_a2_r15(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0019FAAD jnp 0x0019FAB9
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0019FAAF movss [esp+0x1C], xmm0
        c.ebp = R32(c.esp + 0x1Cu);  // 0019FAB5 mov ebp, [esp+0x1C]
    }
    CallAt(c, R32(0x9223C4u), 0x0019FABF);  // 0019FAB9 call [0x009223C4]
    Push(c, c.esi);  // 0019FABF push esi
    c.ebx = c.eax + 0x1388u;  // 0019FAC0 lea ebx, [eax+0x1388]
    CallAt(c, 0x0011DB20, 0x0019FACB);  // 0019FAC6 call 0x0011DB20
    c.edi = c.eax;  // 0019FACB mov edi, eax
    c.esp = c.esp + 0x4u;  // 0019FACD add esp, 0x04
    if (c.edi == 0) {  // 0019FAD2 jnz 0x0019FAD9
        c.edi = 0x922E94u;  // 0019FAD4 mov edi, 0x922E94
    }
    Push(c, 0x32292CF8u);  // 0019FAD9 push 0x32292CF8
    c.ecx = c.edi;  // 0019FADE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019FAE5);  // 0019FAE0 call 0x0011DB70
    if (c.eax == 0) {  // 0019FAE7 jnz 0x0019FAFB
        c.eax = R32(0x922EC0u);  // 0019FAE9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019FAEE push eax
        Push(c, 0x32292CF8u);  // 0019FAEF push 0x32292CF8
        c.ecx = c.edi;  // 0019FAF4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0019FAFB);  // 0019FAF6 call 0x0011EA10
    }
    Push(c, c.esi);  // 0019FAFB push esi
    W32(c.eax, c.ebx);  // 0019FAFC mov [eax], ebx
    CallAt(c, 0x0011DB20, 0x0019FB03);  // 0019FAFE call 0x0011DB20
    c.edi = c.eax;  // 0019FB03 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0019FB05 add esp, 0x04
    if (c.edi == 0) {  // 0019FB0A jnz 0x0019FB11
        c.edi = 0x922E94u;  // 0019FB0C mov edi, 0x922E94
    }
    Push(c, 0x8EF2AD7Cu);  // 0019FB11 push 0x8EF2AD7C
    c.ecx = c.edi;  // 0019FB16 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019FB1D);  // 0019FB18 call 0x0011DB70
    c.ebx = c.eax;  // 0019FB1D mov ebx, eax
    if (c.ebx == 0) {  // 0019FB21 jnz 0x0019FB37
        c.eax = R32(0x922EC0u);  // 0019FB23 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019FB28 push eax
        Push(c, 0x8EF2AD7Cu);  // 0019FB29 push 0x8EF2AD7C
        c.ecx = c.edi;  // 0019FB2E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0019FB35);  // 0019FB30 call 0x0011EA10
        c.ebx = c.eax;  // 0019FB35 mov ebx, eax
    }
    Push(c, c.esi);  // 0019FB37 push esi
    CallAt(c, R32(0x922550u), 0x0019FB3E);  // 0019FB38 call [0x00922550]
    { double s = ST_a2_r15(c, 0); double d = ST_a2_r15(c, 0); ST_a2_r15(c, 0) = x87_prec(c, X87Add(d, s)); }  // 0019FB3E fadd st0, st0
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST_a2_r15(c, 0); ST_a2_r15(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0019FB40 fsubr [0x0083EBA8]
    CallAt(c, 0x001F0BF4, 0x0019FB4B);  // 0019FB46 call 0x001F0BF4
    Push(c, c.esi);  // 0019FB4B push esi
    W32(c.ebx, c.eax);  // 0019FB4C mov [ebx], eax
    CallAt(c, 0x0011DB20, 0x0019FB53);  // 0019FB4E call 0x0011DB20
    c.edi = c.eax;  // 0019FB53 mov edi, eax
    c.esp = c.esp + 0x8u;  // 0019FB55 add esp, 0x08
    if (c.edi == 0) {  // 0019FB5A jnz 0x0019FB61
        c.edi = 0x922E94u;  // 0019FB5C mov edi, 0x922E94
    }
    Push(c, 0x8EF2AD7Cu);  // 0019FB61 push 0x8EF2AD7C
    c.ecx = c.edi;  // 0019FB66 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019FB6D);  // 0019FB68 call 0x0011DB70
    if (c.eax == 0) {  // 0019FB6F jnz 0x0019FB83
        c.eax = R32(0x922EC0u);  // 0019FB71 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019FB76 push eax
        Push(c, 0x8EF2AD7Cu);  // 0019FB77 push 0x8EF2AD7C
        c.ecx = c.edi;  // 0019FB7C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0019FB83);  // 0019FB7E call 0x0011EA10
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 0019FB83 cvtsi2ss xmm0, [eax]
    if (c.xmm[0].f[0] > F(0x83ED08u)) {  // 0019FB8E jbe 0x0019FB97
        c.eax = 0x1u;  // 0019FB90 mov eax, 0x01
        goto loc_0019FB99;  // 0019FB95 jmp 0x0019FB99
    }
    c.eax = 0u;  // 0019FB97 xor eax, eax
loc_0019FB99:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0019FB99 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf_a2_r15(c.xmm[0].f[0], F(0x83EAFCu)));  // 0019FBA4 lahf
    if (EvenParity_a2_r15(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0019FBA8 jnp 0x0019FBE6
        Push(c, c.esi);  // 0019FBAA push esi
        CallAt(c, 0x0011DB20, 0x0019FBB0);  // 0019FBAB call 0x0011DB20
        c.edi = c.eax;  // 0019FBB0 mov edi, eax
        c.esp = c.esp + 0x4u;  // 0019FBB2 add esp, 0x04
        if (c.edi == 0) {  // 0019FBB7 jnz 0x0019FBBE
            c.edi = 0x922E94u;  // 0019FBB9 mov edi, 0x922E94
        }
        Push(c, 0x8EF2AD7Cu);  // 0019FBBE push 0x8EF2AD7C
        c.ecx = c.edi;  // 0019FBC3 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0019FBCA);  // 0019FBC5 call 0x0011DB70
        if (c.eax == 0) {  // 0019FBCC jnz 0x0019FBE0
            c.eax = R32(0x922EC0u);  // 0019FBCE mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0019FBD3 push eax
            Push(c, 0x8EF2AD7Cu);  // 0019FBD4 push 0x8EF2AD7C
            c.ecx = c.edi;  // 0019FBD9 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x0019FBE0);  // 0019FBDB call 0x0011EA10
        }
        W32(c.eax, 0x0u);  // 0019FBE0 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x18u);  // 0019FBE6 mov eax, [esp+0x18]
    if (c.eax <= 0x3D2DC3B7u) {  // 0019FBEF jnbe 0x0019FC14
        if (c.eax == 0x3D2DC3B7u) goto loc_0019FCAA;  // 0019FBF1 jz 0x0019FCAA
        if (c.eax == 0x1A2DDF3Du) goto loc_0019FD4F;  // 0019FBFC jz 0x0019FD4F
        if (c.eax == 0x1BB2433Du) goto loc_0019FD4F;  // 0019FC07 jz 0x0019FD4F
        if (c.eax == 0x3CB25FB7u) goto loc_0019FCAA;  // 0019FC0D cmp eax, 0x3CB25FB7 / 0019FC12 jmp 0x0019FC24 / 0019FC24 jz 0x0019FCAA
        goto loc_0019FC2A;
    }
    if (c.eax == 0x6DC2DEA5u) goto loc_0019FD4F;  // 0019FC19 jz 0x0019FD4F
    if (c.eax == 0xEDCC9BB6u) goto loc_0019FCAA;  // 0019FC1F cmp eax, 0xEDCC9BB6 / 0019FC24 jz 0x0019FCAA
loc_0019FC2A:
    Push(c, c.ecx);  // 0019FC2A push ecx
    c.eax = c.esp;  // 0019FC2B mov eax, esp
    W32(c.eax, c.esi);  // 0019FC2D mov [eax], esi
    CallAt(c, 0x00195FC0, 0x0019FC34);  // 0019FC2F call 0x00195FC0
    W32(c.eax, 0x769CCD2u);  // 0019FC34 mov dword ptr [eax], 0x769CCD2
    c.eax = c.esp;  // 0019FC3A mov eax, esp
    W32(c.eax, c.esi);  // 0019FC3C mov [eax], esi
    CallAt(c, 0x00192F60, 0x0019FC43);  // 0019FC3E call 0x00192F60
    c.xmm[1].f[0] = float(int32_t(R32(c.eax)));  // 0019FC43 cvtsi2ss xmm1, [eax]
    LoadSS(c, 0, R32(0x83EB20u));  // 0019FC47 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 0019FC4F subss xmm0, [esp+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0019FC55 mulss xmm1, xmm0
    W32(c.esp + 0x20u, c.ebp);  // 0019FC59 mov [esp+0x20], ebp
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0019FC5D movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EAFCu));  // 0019FC63 mulss xmm0, [0x0083EAFC]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0019FC6B movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 0019FC71 mov ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0019FC75 movss [esp+0x18], xmm1
    c.eax = R32(c.esp + 0x18u);  // 0019FC7B mov eax, [esp+0x18]
    W32(c.esp + 0x18u, c.eax);  // 0019FC7F mov [esp+0x18], eax
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0019FC83 movss xmm0, dword ptr [esp+0x18]
    W32(c.esp + 0x20u, c.ecx);  // 0019FC89 mov [esp+0x20], ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 0019FC8D addss xmm0, [esp+0x20]
    c.eax = c.esp;  // 0019FC93 mov eax, esp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0019FC95 movss [esp+0x20], xmm0
    W32(c.eax, c.esi);  // 0019FC9B mov [eax], esi
    CallAt(c, 0x00192F60, 0x0019FCA2);  // 0019FC9D call 0x00192F60
    c.esp = c.esp + 0x4u;  // 0019FCA2 add esp, 0x04
    goto loc_0019FE47;  // 0019FCA5 jmp 0x0019FE47
loc_0019FCAA:
    Push(c, c.esi);  // 0019FCAA push esi
    CallAt(c, 0x0011DB20, 0x0019FCB0);  // 0019FCAB call 0x0011DB20
    c.edi = c.eax;  // 0019FCB0 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0019FCB2 add esp, 0x04
    if (c.edi == 0) {  // 0019FCB7 jnz 0x0019FCBE
        c.edi = 0x922E94u;  // 0019FCB9 mov edi, 0x922E94
    }
    Push(c, 0xFA79D674u);  // 0019FCBE push 0xFA79D674
    c.ecx = c.edi;  // 0019FCC3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019FCCA);  // 0019FCC5 call 0x0011DB70
    if (c.eax == 0) {  // 0019FCCC jnz 0x0019FCE0
        c.eax = R32(0x922EB4u);  // 0019FCCE mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019FCD3 push eax
        Push(c, 0xFA79D674u);  // 0019FCD4 push 0xFA79D674
        c.ecx = c.edi;  // 0019FCD9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0019FCE0);  // 0019FCDB call 0x0011EA10
    }
    Push(c, c.esi);  // 0019FCE0 push esi
    W32(c.eax, 0x7151174u);  // 0019FCE1 mov dword ptr [eax], 0x7151174
    CallAt(c, 0x0011DB20, 0x0019FCEC);  // 0019FCE7 call 0x0011DB20
    c.edi = c.eax;  // 0019FCEC mov edi, eax
    c.esp = c.esp + 0x4u;  // 0019FCEE add esp, 0x04
    if (c.edi == 0) {  // 0019FCF3 jnz 0x0019FCFA
        c.edi = 0x922E94u;  // 0019FCF5 mov edi, 0x922E94
    }
    Push(c, 0x32222D6Eu);  // 0019FCFA push 0x32222D6E
    c.ecx = c.edi;  // 0019FCFF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019FD06);  // 0019FD01 call 0x0011DB70
    if (c.eax == 0) {  // 0019FD08 jnz 0x0019FD1C
        c.eax = R32(0x922EC0u);  // 0019FD0A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019FD0F push eax
        Push(c, 0x32222D6Eu);  // 0019FD10 push 0x32222D6E
        c.ecx = c.edi;  // 0019FD15 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0019FD1C);  // 0019FD17 call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 0019FD1C movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 0019FD24 subss xmm0, [esp+0x1C]
    c.xmm[1].f[0] = float(int32_t(R32(c.eax)));  // 0019FD2A cvtsi2ss xmm1, [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0019FD2E mulss xmm0, xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0019FD32 movss [esp+0x14], xmm0
    W32(c.esp + 0x1Cu, c.ebp);  // 0019FD38 mov [esp+0x1C], ebp
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0019FD3C movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB34u));  // 0019FD42 mulss xmm0, [0x0083EB34]
    goto loc_0019FDE7;  // 0019FD4A jmp 0x0019FDE7
loc_0019FD4F:
    Push(c, c.esi);  // 0019FD4F push esi
    CallAt(c, 0x0011DB20, 0x0019FD55);  // 0019FD50 call 0x0011DB20
    c.edi = c.eax;  // 0019FD55 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0019FD57 add esp, 0x04
    if (c.edi == 0) {  // 0019FD5C jnz 0x0019FD63
        c.edi = 0x922E94u;  // 0019FD5E mov edi, 0x922E94
    }
    Push(c, 0xFA79D674u);  // 0019FD63 push 0xFA79D674
    c.ecx = c.edi;  // 0019FD68 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019FD6F);  // 0019FD6A call 0x0011DB70
    if (c.eax == 0) {  // 0019FD71 jnz 0x0019FD85
        c.eax = R32(0x922EB4u);  // 0019FD73 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019FD78 push eax
        Push(c, 0xFA79D674u);  // 0019FD79 push 0xFA79D674
        c.ecx = c.edi;  // 0019FD7E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0019FD85);  // 0019FD80 call 0x0011EA10
    }
    Push(c, c.esi);  // 0019FD85 push esi
    W32(c.eax, 0x3798B4u);  // 0019FD86 mov dword ptr [eax], 0x3798B4
    CallAt(c, 0x0011DB20, 0x0019FD91);  // 0019FD8C call 0x0011DB20
    c.edi = c.eax;  // 0019FD91 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0019FD93 add esp, 0x04
    if (c.edi == 0) {  // 0019FD98 jnz 0x0019FD9F
        c.edi = 0x922E94u;  // 0019FD9A mov edi, 0x922E94
    }
    Push(c, 0x32222D6Eu);  // 0019FD9F push 0x32222D6E
    c.ecx = c.edi;  // 0019FDA4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0019FDAB);  // 0019FDA6 call 0x0011DB70
    if (c.eax == 0) {  // 0019FDAD jnz 0x0019FDC1
        c.eax = R32(0x922EC0u);  // 0019FDAF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019FDB4 push eax
        Push(c, 0x32222D6Eu);  // 0019FDB5 push 0x32222D6E
        c.ecx = c.edi;  // 0019FDBA mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0019FDC1);  // 0019FDBC call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 0019FDC1 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 0019FDC9 subss xmm0, [esp+0x1C]
    c.xmm[1].f[0] = float(int32_t(R32(c.eax)));  // 0019FDCF cvtsi2ss xmm1, [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0019FDD3 mulss xmm0, xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0019FDD7 movss [esp+0x14], xmm0
    W32(c.esp + 0x1Cu, c.ebp);  // 0019FDDD mov [esp+0x1C], ebp
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0019FDE1 movss xmm0, dword ptr [esp+0x1C]
loc_0019FDE7:
    c.eax = R32(c.esp + 0x14u);  // 0019FDE7 mov eax, [esp+0x14]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0019FDEB movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 0019FDF1 mov ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 0019FDF5 mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0019FDF9 movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x1Cu, c.ecx);  // 0019FDFF mov [esp+0x1C], ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 0019FE03 addss xmm0, [esp+0x1C]
    Push(c, c.esi);  // 0019FE09 push esi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0019FE0A movss [esp+0x20], xmm0
    CallAt(c, 0x0011DB20, 0x0019FE15);  // 0019FE10 call 0x0011DB20
    c.esi = c.eax;  // 0019FE15 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019FE17 add esp, 0x04
    if (c.esi == 0) {  // 0019FE1C jnz 0x0019FE23
        c.esi = 0x922E94u;  // 0019FE1E mov esi, 0x922E94
    }
    c.ecx = c.esi;  // 0019FE23 mov ecx, esi
    Push(c, 0x32222D6Eu);  // 0019FE25 push 0x32222D6E
    CallAt(c, 0x0011DB70, 0x0019FE2F);  // 0019FE2A call 0x0011DB70
    c.ecx = c.eax;  // 0019FE2F mov ecx, eax
    if (c.ecx != 0) goto loc_0019FE49;  // 0019FE33 jnz 0x0019FE49
    c.eax = R32(0x922EC0u);  // 0019FE35 mov eax, [0x00922EC0]
    Push(c, c.eax);  // 0019FE3A push eax
    c.ecx = c.esi;  // 0019FE3B mov ecx, esi
    Push(c, 0x32222D6Eu);  // 0019FE3D push 0x32222D6E
    CallAt(c, 0x0011EA10, 0x0019FE47);  // 0019FE42 call 0x0011EA10
loc_0019FE47:
    c.ecx = c.eax;  // 0019FE47 mov ecx, eax
loc_0019FE49:
    c.edx = R32(c.esp + 0x1Cu);  // 0019FE49 mov edx, [esp+0x1C]
    W32(c.esp + 0x1Cu, c.edx);  // 0019FE4D mov [esp+0x1C], edx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0019FE51 movss xmm0, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf_a2_r15(c.xmm[0].f[0], F(0x922EACu)));  // 0019FE5E lahf
    if (EvenParity_a2_r15(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0019FE62 jnp 0x0019FE6F
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0019FE64 cvttss2si eax, xmm0
        W32(c.ecx, c.eax);  // 0019FE68 mov [ecx], eax
        c.edi = Pop(c);  // 0019FE6A pop edi
        c.esi = Pop(c);  // 0019FE6B pop esi
        c.ebp = Pop(c);  // 0019FE6C pop ebp
        c.ebx = Pop(c);  // 0019FE6D pop ebx
        return Ret(c);  // 0019FE6E ret
    }
    c.edx = R32(0x922EC0u);  // 0019FE6F mov edx, [0x00922EC0]
    c.edi = Pop(c);  // 0019FE75 pop edi
    c.esi = Pop(c);  // 0019FE76 pop esi
    c.ebp = Pop(c);  // 0019FE77 pop ebp
    W32(c.ecx, c.edx);  // 0019FE78 mov [ecx], edx
    c.ebx = Pop(c);  // 0019FE7A pop ebx
    return Ret(c);  // 0019FE7B ret
}

// BroScr_WaitForever (00135020): (): waits for ever (Scr_Wait 0.075 s in a loop)
void BroScr_WaitForever(X86Context& c) {
loc_00135020:
    Push(c, 0x3D99999Au);  // 00135020 push 0x3D99999A
    CallAt(c, 0x0011E4F0, 0x0013502A);  // 00135025 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0013502A add esp, 0x04
    goto loc_00135020;  // 0013502D jmp 0x00135020
}

// BroScr_WaitForever_2 (00182640): (): waits for ever (Scr_Wait 0 in a loop)
void BroScr_WaitForever_2(X86Context& c) {
loc_00182640:
    Push(c, 0x0u);  // 00182640 push 0x00
    CallAt(c, 0x0011E4F0, 0x00182647);  // 00182642 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00182647 add esp, 0x04
    goto loc_00182640;  // 0018264A jmp 0x00182640
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0018D9B0) { decomp::BroScr_ActorMayMoveToPointForStance(ctx); }
DECOMP_FUNC(0018BE70) { decomp::BroScr_DeleteFloodSpawner(ctx); }
DECOMP_FUNC(0013CEB0) { decomp::BroScr_FlakPanzerKeepUnusable(ctx); }
DECOMP_FUNC(0013F100) { decomp::BroScr_ArrayAddUnique(ctx); }
DECOMP_FUNC(00135030) { decomp::BroScr_TurretStutter(ctx); }
DECOMP_FUNC(00130C80) { decomp::BroScr_TriggerSpawnerThink(ctx); }
DECOMP_FUNC(001A7650) { decomp::BroScr_ArrayExclude(ctx); }
DECOMP_FUNC(0019F0D0) { decomp::BroScr_HeadLookMainLoop(ctx); }
DECOMP_FUNC(0019E360) { decomp::BroScr_UpdateLookRates(ctx); }
DECOMP_FUNC(00122F50) { decomp::BroScr_InitTankDebugCvars(ctx); }
DECOMP_FUNC(001BF200) { decomp::BroScr_FriendlyMg42TriggerThink(ctx); }
DECOMP_FUNC(0018DBC0) { decomp::BroScr_PainAnimByHitLocation(ctx); }
DECOMP_FUNC(001AA3B0) { decomp::BroScr_GetFriendlyChainNode(ctx); }
DECOMP_FUNC(00138760) { decomp::BroScr_FriendlyChatTriggers(ctx); }
DECOMP_FUNC(00158AA0) { decomp::BroScr_AddFollowers(ctx); }
DECOMP_FUNC(0013C150) { decomp::BroScr_GetNonSentientsByGroupname(ctx); }
DECOMP_FUNC(001A5100) { decomp::BroScr_CycleTargetsThread(ctx); }
DECOMP_FUNC(001A8590) { decomp::BroScr_AnyAliveAITouching(ctx); }
DECOMP_FUNC(00184640) { decomp::BroScr_ComputeMoveDirectionWeights(ctx); }
DECOMP_FUNC(001373B0) { decomp::BroScr_SetIntroScreenCvars(ctx); }
DECOMP_FUNC(00171530) { decomp::BroScr_MortarGroupNearEntLoop(ctx); }
DECOMP_FUNC(001A63A0) { decomp::BroScr_MgGetNewUser(ctx); }
DECOMP_FUNC(00138230) { decomp::BroScr_InitFriendlyChainNodes(ctx); }
DECOMP_FUNC(001B9340) { decomp::BroScr_AnimScript_Turret(ctx); }
DECOMP_FUNC(0019FA40) { decomp::BroScr_UpdateWoundedTime(ctx); }
DECOMP_FUNC(00135020) { decomp::BroScr_WaitForever(ctx); }
DECOMP_FUNC(00182640) { decomp::BroScr_WaitForever_2(ctx); }
