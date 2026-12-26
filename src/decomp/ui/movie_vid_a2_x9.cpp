// ui/movie_vid: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// LoadMm (000D0330)
// MovieVid_IdctAddBlock (count, block, frame, stride; cdecl): eax the last row; DC only, ecx the stride and edx dc,
// otherwise ecx the block and edx the stride
void LoadMm(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000D0330 push ebp
    c.ebp = c.esp;  // 000D0331 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 000D0333 and esp, 0xFFFFFFF8
    Push(c, c.ecx);  // 000D0336 push ecx
    ua = R32(c.ebp + 0x8u); ub = 0x81u;
    Push(c, c.esi);  // 000D033E push esi
    c.esi = R32(c.ebp + 0xCu);  // 000D033F mov esi, [ebp+0x0C]
    if (ua != ub) goto loc_000D035B;  // 000D0342 jnz 0x000D035B
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 000D0344 mov al, byte ptr [esi]
    SetLow8(c.eax, (c.eax & 0xFF) & 0x70u);  // 000D0346 and al, 0x70
    if ((c.eax & 0xFF) == 0x40u) goto loc_000D035B;  // 000D034A jz 0x000D035B
    c.ecx = R32(c.ebp + 0x14u);  // 000D034C mov ecx, [ebp+0x14]
    c.eax = R32(c.ebp + 0x10u);  // 000D034F mov eax, [ebp+0x10]
    c.edx = c.esi;  // 000D0352 mov edx, esi
    CallAt(c, 0x000CFA70, 0x000D0359);  // 000D0354 call 0x000CFA70
    goto loc_000D0371;  // 000D0359 jmp 0x000D0371
loc_000D035B:
    Push(c, c.esi);  // 000D035B push esi
    CallAt(c, 0x000CFB20, 0x000D0361);  // 000D035C call 0x000CFB20
    c.edx = R32(c.ebp + 0x14u);  // 000D0361 mov edx, [ebp+0x14]
    c.eax = R32(c.ebp + 0x10u);  // 000D0364 mov eax, [ebp+0x10]
    c.esp = c.esp + 0x4u;  // 000D0367 add esp, 0x04
    c.ecx = c.esi;  // 000D036A mov ecx, esi
    CallAt(c, 0x000CF950, 0x000D0371);  // 000D036C call 0x000CF950
loc_000D0371:
    c.mm[0] = 0;  // pxor mm0, mm0
    { uint32_t ea = (uint32_t)(c.esi); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0374 movq [esi], mm0
    { uint32_t ea = (uint32_t)(c.esi + 0x8u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0377 movq [esi+0x08], mm0
    { uint32_t ea = (uint32_t)(c.esi + 0x10u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D037B movq [esi+0x10], mm0
    { uint32_t ea = (uint32_t)(c.esi + 0x18u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D037F movq [esi+0x18], mm0
    { uint32_t ea = (uint32_t)(c.esi + 0x20u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0383 movq [esi+0x20], mm0
    { uint32_t ea = (uint32_t)(c.esi + 0x28u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0387 movq [esi+0x28], mm0
    { uint32_t ea = (uint32_t)(c.esi + 0x30u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D038B movq [esi+0x30], mm0
    { uint32_t ea = (uint32_t)(c.esi + 0x38u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D038F movq [esi+0x38], mm0
    { uint32_t ea = (uint32_t)(c.esi + 0x40u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0393 movq [esi+0x40], mm0
    { uint32_t ea = (uint32_t)(c.esi + 0x48u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0397 movq [esi+0x48], mm0
    { uint32_t ea = (uint32_t)(c.esi + 0x50u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D039B movq [esi+0x50], mm0
    { uint32_t ea = (uint32_t)(c.esi + 0x58u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D039F movq [esi+0x58], mm0
    { uint32_t ea = (uint32_t)(c.esi + 0x60u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D03A3 movq [esi+0x60], mm0
    { uint32_t ea = (uint32_t)(c.esi + 0x68u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D03A7 movq [esi+0x68], mm0
    { uint32_t ea = (uint32_t)(c.esi + 0x70u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D03AB movq [esi+0x70], mm0
    { uint32_t ea = (uint32_t)(c.esi + 0x78u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D03AF movq [esi+0x78], mm0
    c.esi = Pop(c);  // 000D03B3 pop esi
    c.esp = c.ebp;  // 000D03B4 mov esp, ebp
    c.ebp = Pop(c);  // 000D03B6 pop ebp
    return Ret(c);  // 000D03B7 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000D0330) { decomp::exact::LoadMm(ctx); }
