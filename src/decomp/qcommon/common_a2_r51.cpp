// qcommon / common, agent 2 round 51: the aligned allocator every system uses
// (functions dropped in earlier rounds because they drive the host's sound, device, files or memory; checked with every
// such call stood in). Drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line
// keeps the instruction it comes from): the same registers, pushes and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Mem_AlignedAlloc (00093950): (size, alignment, flags) counts the allocation (0x9098C4); a hook set at 0x9098E8 takes the call over; flags 0x30000 allocate physical memory (XPhysicalAlloc, page protection 4, or 0x404 for 0x20000), others CRT_aligned_malloc
void Mem_AlignedAlloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(0x9098C4u);  // 00093950 mov edx, [0x009098C4]
    c.eax = R32(0x9098E8u);  // 00093956 mov eax, [0x009098E8]
    c.edx = c.edx + 1u;  // 0009395B inc edx
    ua = c.eax;
    W32(0x9098C4u, c.edx);  // 0009395E mov [0x009098C4], edx
    if (ua != 0) {  // 00093964 jz 0x00093968
        return Jump(c, c.eax);  // 00093966 jmp eax
    }
    c.ecx = R32(c.esp + 0xCu);  // 00093968 mov ecx, [esp+0x0C]
    if ((c.ecx & 0x30000u) != 0) {  // 00093972 jz 0x00093999
        ua = c.ecx; ub = 0x20000u;
        c.eax = 0x4u;  // 0009397A mov eax, 0x04
        if ((ua & ub) != 0) {  // 0009397F jz 0x00093986
            c.eax = 0x404u;  // 00093981 mov eax, 0x404
        }
        c.edx = R32(c.esp + 0x8u);  // 00093986 mov edx, [esp+0x08]
        Push(c, c.eax);  // 0009398A push eax
        c.eax = R32(c.esp + 0x8u);  // 0009398B mov eax, [esp+0x08]
        Push(c, c.edx);  // 0009398F push edx
        Push(c, 0xFFFFFFFFu);  // 00093990 push 0xFFFFFFFF
        Push(c, c.eax);  // 00093992 push eax
        CallAt(c, 0x001E763A, 0x00093998);  // 00093993 call 0x001E763A
        return Ret(c);  // 00093998 ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00093999 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0009399D mov edx, [esp+0x04]
    Push(c, c.ecx);  // 000939A1 push ecx
    Push(c, c.edx);  // 000939A2 push edx
    CallAt(c, 0x001F114F, 0x000939A8);  // 000939A3 call 0x001F114F
    c.esp = c.esp + 0x8u;  // 000939A8 add esp, 0x08
    return Ret(c);  // 000939AB ret
}

// Mem_AlignedFree (000939B0): (block) counts the block off (0x9098C4); a hook set at 0x9098EC takes the call over; a physical address (top bit set) goes to XPhysicalFree, others to _aligned_free (_free of the word before the block)
void Mem_AlignedFree(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(0x9098C4u);  // 000939B0 mov edx, [0x009098C4]
    c.eax = R32(0x9098ECu);  // 000939B6 mov eax, [0x009098EC]
    c.edx = c.edx - 1u;  // 000939BB dec edx
    ua = c.eax;
    W32(0x9098C4u, c.edx);  // 000939BE mov [0x009098C4], edx
    if (ua != 0) {  // 000939C4 jz 0x000939C8
        return Jump(c, c.eax);  // 000939C6 jmp eax
    }
    c.eax = R32(c.esp + 0x4u);  // 000939C8 mov eax, [esp+0x04]
    if (int32_t(c.eax) < 0) {  // 000939CE jns 0x000939D7
        Push(c, c.eax);  // 000939D0 push eax
        CallAt(c, 0x001E76BA, 0x000939D6);  // 000939D1 call 0x001E76BA
        return Ret(c);  // 000939D6 ret
    }
    W32(c.esp + 0x4u, c.eax);  // 000939D7 mov [esp+0x04], eax
    c.eax = R32(c.esp + 0x4u);  // 001F113A mov eax, [esp+0x04]
    if (c.eax != 0) {  // 001F1140 jz 0x001F114E
        c.eax = c.eax & 0xFFFFFFFCu;  // 001F1142 and eax, 0xFFFFFFFC
        Push(c, R32(c.eax - 0x4u));  // 001F1145 push [eax-0x04]
        CallAt(c, 0x001F0C69, 0x001F114D);  // 001F1148 call 0x001F0C69
        c.ecx = Pop(c);  // 001F114D pop ecx
    }
    return Ret(c);  // 001F114E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00093950) { decomp::Mem_AlignedAlloc(ctx); }
DECOMP_FUNC(000939B0) { decomp::Mem_AlignedFree(ctx); }
