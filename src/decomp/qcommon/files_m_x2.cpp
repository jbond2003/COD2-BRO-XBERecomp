// qcommon/files: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_000C9530 (000C9530)
void Func_000C9530(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x98u;  // 000C9530 sub esp, 0x98
    c.ecx = R32(0x920790u);  // 000C9536 mov ecx, [0x00920790]
    c.eax = R32(0x8BFE7Cu);  // 000C953C mov eax, [0x008BFE7C]
    Push(c, c.ebx);  // 000C9541 push ebx
    c.ebx = c.esi;  // 000C9542 mov ebx, esi
    c.ebx = 0u - c.ebx;  // 000C9544 neg ebx
    ua = c.ebx;
    Push(c, c.ebp);  // 000C9546 push ebp
    c.ebx = (c.ebx != 0) ? 0xFFFFFFFFu : 0u;  // 000C9547 sbb ebx, ebx
    c.ebp = 0u;  // 000C9549 xor ebp, ebp
    Push(c, c.edi);  // 000C954B push edi
    c.ebx = c.ebx & c.ecx;  // 000C954C and ebx, ecx
    ua = c.eax; ub = c.ebp;
    c.edi = 0x1u;  // 000C9550 mov edi, 0x01
    W32(0x92078Cu, c.esi);  // 000C9555 mov [0x0092078C], esi
    W32(0x920794u, c.ebx);  // 000C955B mov [0x00920794], ebx
    W32(0x920790u, c.ebp);  // 000C9561 mov [0x00920790], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 000C9567 mov [esp+0x1C], ebp
    W32(c.esp + 0x18u, c.edi);  // 000C956B mov [esp+0x18], edi
    W32(c.esp + 0xCu, c.edi);  // 000C956F mov [esp+0x0C], edi
    W32(c.esp + 0x10u, c.ebp);  // 000C9573 mov [esp+0x10], ebp
    if (int32_t(ua) <= int32_t(ub)) goto loc_000C964D;  // 000C9577 jle 0x000C964D
    c.eax = R32(0x8BFE80u);  // 000C957D mov eax, [0x008BFE80]
    c.ecx = c.esp + 0x24u;  // 000C9582 lea ecx, [esp+0x24]
    c.eax = c.eax - c.ecx;  // 000C9586 sub eax, ecx
    W32(c.esp + 0x14u, c.eax);  // 000C9588 mov [esp+0x14], eax
    goto loc_000C9592;  // 000C958C jmp 0x000C9592
loc_000C958E:
    c.eax = R32(c.esp + 0x14u);  // 000C958E mov eax, [esp+0x14]
loc_000C9592:
    c.edx = c.eax + c.ebp * 4;  // 000C9592 lea edx, [eax+ebp*4]
    c.eax = R32(c.esp + c.edx * 1 + 0x24u);  // 000C9595 mov eax, [esp+edx*1+0x24]
    c.ecx = R32(c.eax + 0xCu);  // 000C9599 mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 000C959C mov edx, [ecx]
    if (R32(c.esp + 0xCu) < c.edx) {  // 000C95A2 jnb 0x000C95A8
        W32(c.esp + 0xCu, c.edx);  // 000C95A4 mov [esp+0x0C], edx
    }
    c.ecx = R32(c.ecx + 0x4u);  // 000C95A8 mov ecx, [ecx+0x04]
    if (c.edi < c.ecx) {  // 000C95AD jnb 0x000C95B5
        W32(c.esp + 0x18u, c.ecx);  // 000C95AF mov [esp+0x18], ecx
        c.edi = c.ecx;  // 000C95B3 mov edi, ecx
    }
    c.ecx = R32(c.eax + 0x4u);  // 000C95B5 mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx);  // 000C95B8 mov ecx, [ecx]
    if (c.ecx == 0x2u) goto loc_000C95C9;  // 000C95BD jz 0x000C95C9
    if (c.ecx == 0x3u) goto loc_000C95C9;  // 000C95C2 jz 0x000C95C9
    if (c.ecx != 0x4u) goto loc_000C9633;  // 000C95C7 jnz 0x000C9633
loc_000C95C9:
    c.ecx = R32(c.eax + 0x14u);  // 000C95C9 mov ecx, [eax+0x14]
    c.edx = R32(c.ecx + 0x10u);  // 000C95CC mov edx, [ecx+0x10]
    if (c.edx != 0) goto loc_000C9633;  // 000C95D1 jnz 0x000C9633
    c.eax = c.ecx;  // 000C95D3 mov eax, ecx
    c.edi = R32(c.eax);  // 000C95D5 mov edi, [eax]
    if (c.edi < R32(c.eax + 0x4u)) {  // 000C95DA jnb 0x000C95DF
        c.edi = R32(c.ecx + 0x4u);  // 000C95DC mov edi, [ecx+0x04]
    }
    ua = c.esi;
    c.edx = R32(c.ecx + 0xCu);  // 000C95E1 mov edx, [ecx+0x0C]
    c.ecx = c.edx + c.edi * 1 - 0x1u;  // 000C95E4 lea ecx, [edx+edi*1-0x01]
    if (ua != 0) {  // 000C95E8 jz 0x000C95F4
        if (c.ecx > c.ebx) {  // 000C95EC jbe 0x000C95F2
            c.edx = 0u;  // 000C95EE xor edx, edx
            goto loc_000C961C;  // 000C95F0 jmp 0x000C961C
        }
        c.ebx = c.ebx - c.ecx;  // 000C95F2 sub ebx, ecx
    }
    c.ebp = R32(0x920790u);  // 000C95F4 mov ebp, [0x00920790]
    c.eax = c.edi + c.ebp * 1;  // 000C95FA lea eax, [edi+ebp*1]
    c.edx = 0u;  // 000C95FD xor edx, edx
    c.eax = c.eax + c.esi * 1 - 0x1u;  // 000C95FF lea eax, [eax+esi*1-0x01]
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.edi; if (!d) x86_trap(c, 0xC9603, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC9603, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C9603 div edi
    c.ebp = c.ebp + c.ecx;  // 000C9605 add ebp, ecx
    c.edx = c.esi;  // 000C9607 mov edx, esi
    W32(0x920790u, c.ebp);  // 000C9609 mov [0x00920790], ebp
    c.ebp = R32(c.esp + 0x10u);  // 000C960F mov ebp, [esp+0x10]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edi));  // 000C9613 imul eax, edi
    c.edx = 0u - c.edx;  // 000C9616 neg edx
    c.edx = (c.edx != 0) ? 0xFFFFFFFFu : 0u;  // 000C9618 sbb edx, edx
    c.edx = c.edx & c.eax;  // 000C961A and edx, eax
loc_000C961C:
    c.edi = R32(c.esp + 0x18u);  // 000C961C mov edi, [esp+0x18]
    c.eax = 0u;  // 000C9620 xor eax, eax
    SetLow8(c.eax, (c.edx == 0) ? 1u : 0u);  // 000C9624 setz al
    c.ecx = c.ebp;  // 000C9627 mov ecx, ebp
    W32(c.esp + c.ebp * 4 + 0x24u, c.edx);  // 000C9629 mov [esp+ebp*4+0x24], edx
    c.eax = c.eax << (c.ecx & 31);  // 000C962D shl eax, cl
    W32(c.esp + 0x1Cu, R32(c.esp + 0x1Cu) | c.eax);  // 000C962F or [esp+0x1C], eax
loc_000C9633:
    c.eax = R32(0x8BFE7Cu);  // 000C9633 mov eax, [0x008BFE7C]
    c.ebp = c.ebp + 1u;  // 000C9638 inc ebp
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x10u, c.ebp);  // 000C963B mov [esp+0x10], ebp
    if (int32_t(ua) < int32_t(ub)) goto loc_000C958E;  // 000C963F jl 0x000C958E
    W32(0x920794u, c.ebx);  // 000C9645 mov [0x00920794], ebx
    c.ebp = 0u;  // 000C964B xor ebp, ebp
loc_000C964D:
    c.ecx = R32(c.esp + 0xCu);  // 000C964D mov ecx, [esp+0x0C]
    c.edx = 0u;  // 000C9651 xor edx, edx
    c.eax = c.edi + c.ecx * 1 - 0x1u;  // 000C9653 lea eax, [edi+ecx*1-0x01]
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.edi; if (!d) x86_trap(c, 0xC9657, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC9657, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C9657 div edi
    c.edx = R32(0x8BFD78u);  // 000C9659 mov edx, [0x008BFD78]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edi));  // 000C965F imul eax, edi
    W32(c.esp + 0xCu, c.eax);  // 000C9662 mov [esp+0x0C], eax
    c.eax = c.edx;  // 000C9666 mov eax, edx
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x44u));  // 000C9668 imul eax, eax, 0x44
    c.eax = c.eax + 0x3Fu;  // 000C966B add eax, 0x3F
    if (c.esi != c.ebp) {  // 000C9670 jz 0x000C9684
        if (c.eax > c.ebx) {  // 000C9674 jbe 0x000C967C
            W32(c.esp + 0x10u, c.ebp);  // 000C9676 mov [esp+0x10], ebp
            goto loc_000C96B0;  // 000C967A jmp 0x000C96B0
        }
        c.ebx = c.ebx - c.eax;  // 000C967C sub ebx, eax
        W32(0x920794u, c.ebx);  // 000C967E mov [0x00920794], ebx
    }
    c.ecx = R32(0x920790u);  // 000C9684 mov ecx, [0x00920790]
    c.edi = R32(0x920790u);  // 000C968A mov edi, [0x00920790]
    c.edi = c.edi + c.eax;  // 000C9690 add edi, eax
    c.ecx = c.ecx + c.esi * 1 + 0x3Fu;  // 000C9692 lea ecx, [ecx+esi*1+0x3F]
    c.ecx = c.ecx >> 6u;  // 000C9696 shr ecx, 0x06
    c.ecx = c.ecx << 6u;  // 000C9699 shl ecx, 0x06
    c.eax = c.esi;  // 000C969C mov eax, esi
    c.eax = 0u - c.eax;  // 000C969E neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 000C96A0 sbb eax, eax
    c.eax = c.eax & c.ecx;  // 000C96A2 and eax, ecx
    W32(0x920790u, c.edi);  // 000C96A4 mov [0x00920790], edi
    W32(c.esp + 0x10u, c.eax);  // 000C96AA mov [esp+0x10], eax
    c.ebp = 0u;  // 000C96AE xor ebp, ebp
loc_000C96B0:
    ua = c.esi; ub = c.ebp;
    c.ecx = c.edx + c.edx * 4;  // 000C96B2 lea ecx, [edx+edx*4]
    c.ecx = c.ecx * 4 + 0x3u;  // 000C96B5 lea ecx, [ecx*4+0x03]
    if (ua != ub) {  // 000C96BC jz 0x000C96D0
        if (c.ecx > c.ebx) {  // 000C96C0 jbe 0x000C96C8
            W32(c.esp + 0x14u, c.ebp);  // 000C96C2 mov [esp+0x14], ebp
            goto loc_000C96F4;  // 000C96C6 jmp 0x000C96F4
        }
        c.ebx = c.ebx - c.ecx;  // 000C96C8 sub ebx, ecx
        W32(0x920794u, c.ebx);  // 000C96CA mov [0x00920794], ebx
    }
    c.edx = R32(0x920790u);  // 000C96D0 mov edx, [0x00920790]
    c.eax = c.edx + c.esi * 1 + 0x3u;  // 000C96D6 lea eax, [edx+esi*1+0x03]
    c.edx = c.edx + c.ecx;  // 000C96DA add edx, ecx
    c.eax = c.eax >> 2u;  // 000C96DC shr eax, 0x02
    c.eax = c.eax << 2u;  // 000C96DF shl eax, 0x02
    c.ecx = c.esi;  // 000C96E2 mov ecx, esi
    c.ecx = 0u - c.ecx;  // 000C96E4 neg ecx
    c.ecx = (c.ecx != 0) ? 0xFFFFFFFFu : 0u;  // 000C96E6 sbb ecx, ecx
    c.ecx = c.ecx & c.eax;  // 000C96E8 and ecx, eax
    W32(0x920790u, c.edx);  // 000C96EA mov [0x00920790], edx
    W32(c.esp + 0x14u, c.ecx);  // 000C96F0 mov [esp+0x14], ecx
loc_000C96F4:
    c.ecx = R32(0x8BFD74u);  // 000C96F4 mov ecx, [0x008BFD74]
    c.ecx = c.ecx << 4u;  // 000C96FA shl ecx, 0x04
    c.ecx = c.ecx + 0x3Fu;  // 000C96FD add ecx, 0x3F
    if (c.esi != 0) {  // 000C9702 jz 0x000C9714
        if (c.ecx > c.ebx) {  // 000C9706 jbe 0x000C970C
            c.ebp = 0u;  // 000C9708 xor ebp, ebp
            goto loc_000C9734;  // 000C970A jmp 0x000C9734
        }
        c.ebx = c.ebx - c.ecx;  // 000C970C sub ebx, ecx
        W32(0x920794u, c.ebx);  // 000C970E mov [0x00920794], ebx
    }
    c.edx = R32(0x920790u);  // 000C9714 mov edx, [0x00920790]
    c.eax = c.edx + c.esi * 1 + 0x3Fu;  // 000C971A lea eax, [edx+esi*1+0x3F]
    c.eax = c.eax >> 6u;  // 000C971E shr eax, 0x06
    c.edx = c.edx + c.ecx;  // 000C9721 add edx, ecx
    c.eax = c.eax << 6u;  // 000C9723 shl eax, 0x06
    c.ebp = c.esi;  // 000C9726 mov ebp, esi
    c.ebp = 0u - c.ebp;  // 000C9728 neg ebp
    c.ebp = (c.ebp != 0) ? 0xFFFFFFFFu : 0u;  // 000C972A sbb ebp, ebp
    W32(0x920790u, c.edx);  // 000C972C mov [0x00920790], edx
    c.ebp = c.ebp & c.eax;  // 000C9732 and ebp, eax
loc_000C9734:
    ua = c.esi;
    c.edx = R32(0x8BFD70u);  // 000C9736 mov edx, [0x008BFD70]
    c.eax = c.edx + c.edx * 8;  // 000C973C lea eax, [edx+edx*8]
    c.eax = c.eax * 4 + 0x3Fu;  // 000C973F lea eax, [eax*4+0x3F]
    W32(c.esp + 0x20u, c.eax);  // 000C9746 mov [esp+0x20], eax
    if (ua != 0) {  // 000C974A jz 0x000C975C
        if (c.eax > c.ebx) {  // 000C974E jbe 0x000C9754
            c.edi = 0u;  // 000C9750 xor edi, edi
            goto loc_000C9780;  // 000C9752 jmp 0x000C9780
        }
        c.ebx = c.ebx - c.eax;  // 000C9754 sub ebx, eax
        W32(0x920794u, c.ebx);  // 000C9756 mov [0x00920794], ebx
    }
    c.ecx = R32(0x920790u);  // 000C975C mov ecx, [0x00920790]
    c.edi = R32(c.esp + 0x20u);  // 000C9762 mov edi, [esp+0x20]
    c.eax = c.ecx + c.esi * 1 + 0x3Fu;  // 000C9766 lea eax, [ecx+esi*1+0x3F]
    c.ecx = c.ecx + c.edi;  // 000C976A add ecx, edi
    c.eax = c.eax >> 6u;  // 000C976C shr eax, 0x06
    c.eax = c.eax << 6u;  // 000C976F shl eax, 0x06
    c.edi = c.esi;  // 000C9772 mov edi, esi
    c.edi = 0u - c.edi;  // 000C9774 neg edi
    c.edi = (c.edi != 0) ? 0xFFFFFFFFu : 0u;  // 000C9776 sbb edi, edi
    W32(0x920790u, c.ecx);  // 000C9778 mov [0x00920790], ecx
    c.edi = c.edi & c.eax;  // 000C977E and edi, eax
loc_000C9780:
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(R32(c.esp + 0xCu)));  // 000C9780 imul edx, [esp+0x0C]
    ua = c.esi;
    c.ecx = R32(c.esp + 0x18u);  // 000C9787 mov ecx, [esp+0x18]
    c.edx = c.edx + c.ecx * 1 - 0x1u;  // 000C978B lea edx, [edx+ecx*1-0x01]
    W32(c.esp + 0x20u, c.edx);  // 000C978F mov [esp+0x20], edx
    if (ua != 0) {  // 000C9793 jz 0x000C97AB
        if (c.edx > c.ebx) {  // 000C9797 jbe 0x000C97A3
            c.ebx = R32(0x920790u);  // 000C9799 mov ebx, [0x00920790]
            c.ecx = 0u;  // 000C979F xor ecx, ecx
            goto loc_000C97D1;  // 000C97A1 jmp 0x000C97D1
        }
        c.ebx = c.ebx - c.edx;  // 000C97A3 sub ebx, edx
        W32(0x920794u, c.ebx);  // 000C97A5 mov [0x00920794], ebx
    }
    c.ebx = R32(0x920790u);  // 000C97AB mov ebx, [0x00920790]
    c.edx = c.ebx + c.ecx * 1;  // 000C97B1 lea edx, [ebx+ecx*1]
    c.eax = c.edx + c.esi * 1 - 0x1u;  // 000C97B4 lea eax, [edx+esi*1-0x01]
    c.edx = 0u;  // 000C97B8 xor edx, edx
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ecx; if (!d) x86_trap(c, 0xC97BA, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC97BA, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C97BA div ecx
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 000C97BC imul eax, ecx
    c.ebx = c.ebx + R32(c.esp + 0x20u);  // 000C97BF add ebx, [esp+0x20]
    c.ecx = c.esi;  // 000C97C3 mov ecx, esi
    c.ecx = 0u - c.ecx;  // 000C97C5 neg ecx
    c.ecx = (c.ecx != 0) ? 0xFFFFFFFFu : 0u;  // 000C97C7 sbb ecx, ecx
    W32(0x920790u, c.ebx);  // 000C97C9 mov [0x00920790], ebx
    c.ecx = c.ecx & c.eax;  // 000C97CF and ecx, eax
loc_000C97D1:
    if (c.esi == 0) goto loc_000C986C;  // 000C97D3 jz 0x000C986C
    c.eax = R32(c.esp + 0x10u);  // 000C97D9 mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_000C986C;  // 000C97DF jz 0x000C986C
    if (c.ebp == 0) goto loc_000C986C;  // 000C97E7 jz 0x000C986C
    if (c.edi == 0) goto loc_000C986C;  // 000C97EF jz 0x000C986C
    if (c.ecx == 0) goto loc_000C986C;  // 000C97F3 jz 0x000C986C
    c.edx = R32(c.esp + 0x1Cu);  // 000C97F5 mov edx, [esp+0x1C]
    if (c.edx != 0) goto loc_000C986C;  // 000C97FB jnz 0x000C986C
    W32(0x920824u, c.ecx);  // 000C97FD mov [0x00920824], ecx
    c.ecx = R32(c.esp + 0x14u);  // 000C9803 mov ecx, [esp+0x14]
    W32(0x920810u, c.eax);  // 000C9807 mov [0x00920810], eax
    c.eax = R32(c.esp + 0xCu);  // 000C980C mov eax, [esp+0x0C]
    W32(0x920818u, c.ecx);  // 000C9810 mov [0x00920818], ecx
    c.ecx = R32(0x8BFE7Cu);  // 000C9816 mov ecx, [0x008BFE7C]
    W32(0x920828u, c.eax);  // 000C981C mov [0x00920828], eax
    c.eax = 0u;  // 000C9821 xor eax, eax
    ua = c.ecx;
    W32(0x92081Cu, c.ebp);  // 000C9825 mov [0x0092081C], ebp
    W32(0x920820u, c.edi);  // 000C982B mov [0x00920820], edi
    if (int32_t(ua) <= 0) goto loc_000C986C;  // 000C9831 jle 0x000C986C
loc_000C9833:
    c.edx = R32(0x8BFE80u);  // 000C9833 mov edx, [0x008BFE80]
    c.edx = R32(c.edx + c.eax * 4);  // 000C9839 mov edx, [edx+eax*4]
    c.ecx = R32(c.edx + 0x4u);  // 000C983C mov ecx, [edx+0x04]
    c.ecx = R32(c.ecx);  // 000C983F mov ecx, [ecx]
    if (c.ecx == 0x2u) goto loc_000C9850;  // 000C9844 jz 0x000C9850
    if (c.ecx == 0x3u) goto loc_000C9850;  // 000C9849 jz 0x000C9850
    if (c.ecx != 0x4u) goto loc_000C9861;  // 000C984E jnz 0x000C9861
loc_000C9850:
    c.edx = R32(c.edx + 0x14u);  // 000C9850 mov edx, [edx+0x14]
    c.ecx = R32(c.edx + 0x10u);  // 000C9853 mov ecx, [edx+0x10]
    if (c.ecx != 0) goto loc_000C9861;  // 000C9858 jnz 0x000C9861
    c.ecx = R32(c.esp + c.eax * 4 + 0x24u);  // 000C985A mov ecx, [esp+eax*4+0x24]
    W32(c.edx + 0x10u, c.ecx);  // 000C985E mov [edx+0x10], ecx
loc_000C9861:
    c.ecx = R32(0x8BFE7Cu);  // 000C9861 mov ecx, [0x008BFE7C]
    c.eax = c.eax + 1u;  // 000C9867 inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_000C9833;  // 000C986A jl 0x000C9833
loc_000C986C:
    c.edi = Pop(c);  // 000C986C pop edi
    c.ebp = Pop(c);  // 000C986D pop ebp
    c.eax = c.ebx;  // 000C986E mov eax, ebx
    c.ebx = Pop(c);  // 000C9870 pop ebx
    c.esp = c.esp + 0x98u;  // 000C9871 add esp, 0x98
    return Ret(c);  // 000C9877 ret
}

// File_ShutdownDevices (000C9910)
void File_ShutdownDevices(X86Context& c) {
    Push(c, c.esi);  // 000C9910 push esi
    c.esi = R32(0x8BFE7Cu);  // 000C9911 mov esi, [0x008BFE7C]
    c.esi = c.esi - 1u;  // 000C9917 dec esi
    if (int32_t(c.esi) < 0) goto loc_000C993B;  // 000C9918 js 0x000C993B
    // 000C991A lea ebx, [ebx] (filler)
loc_000C9920:
    c.eax = R32(0x8BFE80u);  // 000C9920 mov eax, [0x008BFE80]
    c.eax = R32(c.eax + c.esi * 4);  // 000C9925 mov eax, [eax+esi*4]
    c.ecx = R32(c.eax + 0x4u);  // 000C9928 mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 000C992B mov ecx, [ecx+0x08]
    if (c.ecx != 0) {  // 000C9930 jz 0x000C9938
        Push(c, c.eax);  // 000C9932 push eax
        CallAt(c, c.ecx, 0x000C9935);  // 000C9933 call ecx
        c.esp = c.esp + 0x4u;  // 000C9935 add esp, 0x04
    }
    c.esi = c.esi - 1u;  // 000C9938 dec esi
    if (int32_t(c.esi) >= 0) goto loc_000C9920;  // 000C9939 jns 0x000C9920
loc_000C993B:
    c.esi = Pop(c);  // 000C993B pop esi
    return Ret(c);  // 000C993C ret
}

// File_SetDevicePriority (000C9980)
void File_SetDevicePriority(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000C9980 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 000C9981 mov ebp, [esp+0x08]
    ua = c.ebp;
    c.eax = c.ebp;  // 000C9987 mov eax, ebp
    if (ua == 0) c.eax = R32(0x8BFD6Cu);  // 000C9989 cmovz eax, [0x008BFD6C]
    Push(c, c.eax);  // 000C9990 push eax
    Push(c, 0x9207C0u);  // 000C9991 push 0x9207C0
    CallAt(c, 0x000CB440, 0x000C999B);  // 000C9996 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C999B add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C9A55;  // 000C99A1 jz 0x000C9A55
    c.ecx = R32(0x92081Cu);  // 000C99A7 mov ecx, [0x0092081C]
    c.eax = c.eax << 4u;  // 000C99AD shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 000C99B0 add eax, ecx
    ua = c.eax;
    Push(c, c.esi);  // 000C99B2 push esi
    c.esi = c.eax;  // 000C99B3 mov esi, eax
    if (ua == 0) goto loc_000C9A54;  // 000C99B5 jz 0x000C9A54
    if (R32(0x8BFD80u) == 0x1u) {  // 000C99C2 jnz 0x000C99D1
        c.eax = R32(0x920784u);  // 000C99C4 mov eax, [0x00920784]
        Push(c, 0xFFFFFFFFu);  // 000C99C9 push 0xFFFFFFFF
        Push(c, c.eax);  // 000C99CB push eax
        CallAt(c, 0x001E86AB, 0x000C99D1);  // 000C99CC call 0x001E86AB
    }
    Push(c, c.ebx);  // 000C99D1 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 000C99D2 mov ebx, [esp+0x14]
    Push(c, 0x920798u);  // 000C99D6 push 0x920798
    W32(c.esi + 0xCu, c.ebx);  // 000C99DB mov [esi+0x0C], ebx
    CallAt(c, 0x000CB5E0, 0x000C99E3);  // 000C99DE call 0x000CB5E0
    c.esi = c.eax;  // 000C99E3 mov esi, eax
    c.esp = c.esp + 0x4u;  // 000C99E5 add esp, 0x04
    if (c.esi == 0xFFFFFFFFu) goto loc_000C9A3F;  // 000C99EB jz 0x000C9A3F
    Push(c, c.edi);  // 000C99ED push edi
    // 000C99EE mov edi, edi (filler)
loc_000C99F0:
    Push(c, c.esi);  // 000C99F0 push esi
    Push(c, 0x920798u);  // 000C99F1 push 0x920798
    c.edi = c.esi;  // 000C99F6 mov edi, esi
    CallAt(c, 0x000CB600, 0x000C99FD);  // 000C99F8 call 0x000CB600
    Push(c, c.edi);  // 000C99FD push edi
    Push(c, 0x920798u);  // 000C99FE push 0x920798
    c.esi = c.eax;  // 000C9A03 mov esi, eax
    CallAt(c, 0x000CB440, 0x000C9A0A);  // 000C9A05 call 0x000CB440
    c.esp = c.esp + 0x10u;  // 000C9A0A add esp, 0x10
    if (c.eax != 0xFFFFFFFFu) {  // 000C9A10 jz 0x000C9A1F
        c.ecx = R32(0x920810u);  // 000C9A12 mov ecx, [0x00920810]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x44u));  // 000C9A18 imul eax, eax, 0x44
        c.eax = c.eax + c.ecx;  // 000C9A1B add eax, ecx
        goto loc_000C9A21;  // 000C9A1D jmp 0x000C9A21
    }
    c.eax = 0u;  // 000C9A1F xor eax, eax
loc_000C9A21:
    if (R32(c.eax + 0x8u) == c.ebp) {  // 000C9A24 jnz 0x000C9A39
        c.ecx = R32(c.eax + 0x20u);  // 000C9A26 mov ecx, [eax+0x20]
        c.edx = c.ebx;  // 000C9A29 mov edx, ebx
        c.ecx = c.ecx & 0xFFu;  // 000C9A2B and ecx, 0xFF
        c.edx = c.edx << 8u;  // 000C9A31 shl edx, 0x08
        c.ecx = c.ecx | c.edx;  // 000C9A34 or ecx, edx
        W32(c.eax + 0x20u, c.ecx);  // 000C9A36 mov [eax+0x20], ecx
    }
    if (c.esi != 0xFFFFFFFFu) goto loc_000C99F0;  // 000C9A3C jnz 0x000C99F0
    c.edi = Pop(c);  // 000C9A3E pop edi
loc_000C9A3F:
    ua = R32(0x8BFD80u); ub = 0x1u;
    c.ebx = Pop(c);  // 000C9A46 pop ebx
    if (ua != ub) goto loc_000C9A54;  // 000C9A47 jnz 0x000C9A54
    c.eax = R32(0x920784u);  // 000C9A49 mov eax, [0x00920784]
    Push(c, c.eax);  // 000C9A4E push eax
    CallAt(c, 0x001E85F5, 0x000C9A54);  // 000C9A4F call 0x001E85F5
loc_000C9A54:
    c.esi = Pop(c);  // 000C9A54 pop esi
loc_000C9A55:
    c.ebp = Pop(c);  // 000C9A55 pop ebp
    return Ret(c);  // 000C9A56 ret
}

// File_Open (000C9AA0)
void File_Open(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x108u;  // 000C9AA0 sub esp, 0x108
    Push(c, c.ebx);  // 000C9AA6 push ebx
    Push(c, c.ebp);  // 000C9AA7 push ebp
    c.ebp = R32(c.esp + 0x114u);  // 000C9AA8 mov ebp, [esp+0x114]
    c.ecx = c.ebp;  // 000C9AAF mov ecx, ebp
    CallAt(c, 0x000C9250, 0x000C9AB6);  // 000C9AB1 call 0x000C9250
    if (c.eax == 0xFFFFFFFFu) goto loc_000C9AE8;  // 000C9AB9 jz 0x000C9AE8
    c.ecx = R32(0x8BFE80u);  // 000C9ABB mov ecx, [0x008BFE80]
    c.ebx = R32(c.ecx + c.eax * 4);  // 000C9AC1 mov ebx, [ecx+eax*4]
    if (c.ebx == 0) goto loc_000C9AE8;  // 000C9AC6 jz 0x000C9AE8
    c.ecx = R32(c.esp + 0x118u);  // 000C9AC8 mov ecx, [esp+0x118]
    c.edx = R32(c.ebx + 0x8u);  // 000C9ACF mov edx, [ebx+0x08]
    Push(c, 0x100u);  // 000C9AD2 push 0x100
    c.eax = c.esp + 0x14u;  // 000C9AD7 lea eax, [esp+0x14]
    Push(c, c.eax);  // 000C9ADB push eax
    Push(c, c.ecx);  // 000C9ADC push ecx
    Push(c, c.ebp);  // 000C9ADD push ebp
    CallAt(c, R32(c.edx + 0x4u), 0x000C9AE1);  // 000C9ADE call [edx+0x04]
    c.esp = c.esp + 0x10u;  // 000C9AE1 add esp, 0x10
    if (c.eax == 0) goto loc_000C9AF4;  // 000C9AE6 jz 0x000C9AF4
loc_000C9AE8:
    c.ebp = Pop(c);  // 000C9AE8 pop ebp
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C9AE9 or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 000C9AEC pop ebx
    c.esp = c.esp + 0x108u;  // 000C9AED add esp, 0x108
    return Ret(c);  // 000C9AF3 ret
loc_000C9AF4:
    c.eax = R32(0x8BFD80u);  // 000C9AF4 mov eax, [0x008BFD80]
    Push(c, c.edi);  // 000C9AF9 push edi
    c.edi = 0x1u;  // 000C9AFA mov edi, 0x01
    if (c.eax == c.edi) {  // 000C9B01 jnz 0x000C9B11
        c.edx = R32(0x920784u);  // 000C9B03 mov edx, [0x00920784]
        Push(c, 0xFFFFFFFFu);  // 000C9B09 push 0xFFFFFFFF
        Push(c, c.edx);  // 000C9B0B push edx
        CallAt(c, 0x001E86AB, 0x000C9B11);  // 000C9B0C call 0x001E86AB
    }
    Push(c, c.esi);  // 000C9B11 push esi
    Push(c, 0x9207E8u);  // 000C9B12 push 0x9207E8
    CallAt(c, 0x000CB510, 0x000C9B1C);  // 000C9B17 call 0x000CB510
    c.esi = c.eax;  // 000C9B1C mov esi, eax
    c.esp = c.esp + 0x4u;  // 000C9B1E add esp, 0x04
    if (c.esi == 0xFFFFFFFFu) {  // 000C9B24 jnz 0x000C9B4A
        if (R32(0x8BFD80u) != c.edi) goto loc_000C9C13;  // 000C9B2C jnz 0x000C9C13
        c.eax = R32(0x920784u);  // 000C9B32 mov eax, [0x00920784]
        Push(c, c.eax);  // 000C9B37 push eax
        CallAt(c, 0x001E85F5, 0x000C9B3D);  // 000C9B38 call 0x001E85F5
        c.eax = c.eax | c.esi;  // 000C9B3D or eax, esi
        c.esi = Pop(c);  // 000C9B3F pop esi
        c.edi = Pop(c);  // 000C9B40 pop edi
        c.ebp = Pop(c);  // 000C9B41 pop ebp
        c.ebx = Pop(c);  // 000C9B42 pop ebx
        c.esp = c.esp + 0x108u;  // 000C9B43 add esp, 0x108
        return Ret(c);  // 000C9B49 ret
    }
    Push(c, c.esi);  // 000C9B4A push esi
    Push(c, 0x9207E8u);  // 000C9B4B push 0x9207E8
    CallAt(c, 0x000CB440, 0x000C9B55);  // 000C9B50 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C9B55 add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000C9B5B jz 0x000C9B6B
        c.edx = R32(0x920820u);  // 000C9B5D mov edx, [0x00920820]
        c.ecx = c.eax + c.eax * 8;  // 000C9B63 lea ecx, [eax+eax*8]
        c.edi = c.edx + c.ecx * 4;  // 000C9B66 lea edi, [edx+ecx*4]
        goto loc_000C9B6D;  // 000C9B69 jmp 0x000C9B6D
    }
    c.edi = 0u;  // 000C9B6B xor edi, edi
loc_000C9B6D:
    c.eax = 0u;  // 000C9B6D xor eax, eax
    W32(c.edi + 0x20u, c.eax);  // 000C9B6F mov [edi+0x20], eax
    W32(c.edi + 0x10u, c.eax);  // 000C9B72 mov [edi+0x10], eax
    c.eax = R32(c.esp + 0x124u);  // 000C9B75 mov eax, [esp+0x124]
    W32(c.edi + 0xCu, c.eax);  // 000C9B7C mov [edi+0x0C], eax
    W32(c.edi + 0x8u, c.ebx);  // 000C9B7F mov [edi+0x08], ebx
    W32(c.edi + 0x4u, c.ebp);  // 000C9B82 mov [edi+0x04], ebp
    CallAt(c, 0x000C93D0, 0x000C9B8A);  // 000C9B85 call 0x000C93D0
    c.ebp = c.eax;  // 000C9B8A mov ebp, eax
    c.eax = R32(c.esp + 0x128u);  // 000C9B8C mov eax, [esp+0x128]
    if (c.eax != 0) {  // 000C9B95 jz 0x000C9B9B
        c.eax = R32(c.eax);  // 000C9B97 mov eax, [eax]
        goto loc_000C9B9D;  // 000C9B99 jmp 0x000C9B9D
    }
    c.eax = 0u;  // 000C9B9B xor eax, eax
loc_000C9B9D:
    c.edx = R32(c.esp + 0x124u);  // 000C9B9D mov edx, [esp+0x124]
    c.ecx = R32(c.ebx + 0xCu);  // 000C9BA4 mov ecx, [ebx+0x0C]
    Push(c, c.eax);  // 000C9BA7 push eax
    Push(c, c.edx);  // 000C9BA8 push edx
    c.eax = c.esp + 0x20u;  // 000C9BA9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 000C9BAD push eax
    Push(c, c.ebp);  // 000C9BAE push ebp
    CallAt(c, R32(c.ecx + 0x8u), 0x000C9BB2);  // 000C9BAF call [ecx+0x08]
    c.esp = c.esp + 0x10u;  // 000C9BB2 add esp, 0x10
    if (c.eax != 0) goto loc_000C9BF1;  // 000C9BB7 jnz 0x000C9BF1
    c.ecx = R32(c.ebx + 0xCu);  // 000C9BB9 mov ecx, [ebx+0x0C]
    c.edx = c.esp + 0x10u;  // 000C9BBC lea edx, [esp+0x10]
    Push(c, c.edx);  // 000C9BC0 push edx
    Push(c, c.ebp);  // 000C9BC1 push ebp
    CallAt(c, R32(c.ecx + 0x10u), 0x000C9BC5);  // 000C9BC2 call [ecx+0x10]
    c.esp = c.esp + 0x8u;  // 000C9BC5 add esp, 0x08
    if (c.eax != 0) goto loc_000C9BF1;  // 000C9BCA jnz 0x000C9BF1
    c.ecx = R32(c.esp + 0x128u);  // 000C9BCC mov ecx, [esp+0x128]
    ua = c.ecx;
    c.eax = R32(c.esp + 0x14u);  // 000C9BD5 mov eax, [esp+0x14]
    if (ua != 0) {  // 000C9BD9 jz 0x000C9BDD
        W32(c.ecx, c.eax);  // 000C9BDB mov [ecx], eax
    }
    W32(c.edi, c.eax);  // 000C9BDD mov [edi], eax
    CallAt(c, 0x000C9230, 0x000C9BE4);  // 000C9BDF call 0x000C9230
    c.eax = c.esi;  // 000C9BE4 mov eax, esi
    c.esi = Pop(c);  // 000C9BE6 pop esi
    c.edi = Pop(c);  // 000C9BE7 pop edi
    c.ebp = Pop(c);  // 000C9BE8 pop ebp
    c.ebx = Pop(c);  // 000C9BE9 pop ebx
    c.esp = c.esp + 0x108u;  // 000C9BEA add esp, 0x108
    return Ret(c);  // 000C9BF0 ret
loc_000C9BF1:
    if (R32(0x8BFD80u) == 0x1u) {  // 000C9BF8 jnz 0x000C9C05
        c.eax = R32(0x920784u);  // 000C9BFA mov eax, [0x00920784]
        Push(c, c.eax);  // 000C9BFF push eax
        CallAt(c, 0x001E85F5, 0x000C9C05);  // 000C9C00 call 0x001E85F5
    }
    Push(c, c.esi);  // 000C9C05 push esi
    Push(c, 0x9207E8u);  // 000C9C06 push 0x9207E8
    CallAt(c, 0x000CB580, 0x000C9C10);  // 000C9C0B call 0x000CB580
    c.esp = c.esp + 0x8u;  // 000C9C10 add esp, 0x08
loc_000C9C13:
    c.esi = Pop(c);  // 000C9C13 pop esi
    c.edi = Pop(c);  // 000C9C14 pop edi
    c.ebp = Pop(c);  // 000C9C15 pop ebp
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C9C16 or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 000C9C19 pop ebx
    c.esp = c.esp + 0x108u;  // 000C9C1A add esp, 0x108
    return Ret(c);  // 000C9C20 ret
}

// File_OpenMode7 (000C9D80)
void File_OpenMode7(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 000C9D80 mov eax, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 000C9D84 mov edx, [esp+0x08]
    c.ecx = c.esp + 0xCu;  // 000C9D88 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 000C9D8C push ecx
    Push(c, 0x7u);  // 000C9D8D push 0x07
    W32(c.esp + 0x14u, c.eax);  // 000C9D8F mov [esp+0x14], eax
    c.eax = R32(c.esp + 0xCu);  // 000C9D93 mov eax, [esp+0x0C]
    Push(c, c.edx);  // 000C9D97 push edx
    Push(c, c.eax);  // 000C9D98 push eax
    CallAt(c, 0x000C9AA0, 0x000C9D9E);  // 000C9D99 call 0x000C9AA0
    c.esp = c.esp + 0x10u;  // 000C9D9E add esp, 0x10
    return Ret(c);  // 000C9DA1 ret
}

// File_SetRequestPriority (000C9DF0)
void File_SetRequestPriority(X86Context& c) {
    if (R32(0x8BFD80u) == 0x1u) {  // 000C9DF7 jnz 0x000C9E06
        c.eax = R32(0x920784u);  // 000C9DF9 mov eax, [0x00920784]
        Push(c, 0xFFFFFFFFu);  // 000C9DFE push 0xFFFFFFFF
        Push(c, c.eax);  // 000C9E00 push eax
        CallAt(c, 0x001E86AB, 0x000C9E06);  // 000C9E01 call 0x001E86AB
    }
    c.ecx = R32(c.esp + 0x4u);  // 000C9E06 mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 000C9E0A push ecx
    Push(c, 0x920798u);  // 000C9E0B push 0x920798
    CallAt(c, 0x000CB440, 0x000C9E15);  // 000C9E10 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C9E15 add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C9E3E;  // 000C9E1B jz 0x000C9E3E
    c.edx = R32(0x920810u);  // 000C9E1D mov edx, [0x00920810]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x44u));  // 000C9E23 imul eax, eax, 0x44
    c.eax = c.eax + c.edx;  // 000C9E26 add eax, edx
    if (c.eax == 0) goto loc_000C9E3E;  // 000C9E2A jz 0x000C9E3E
    c.edx = R32(c.eax + 0x20u);  // 000C9E2C mov edx, [eax+0x20]
    c.ecx = R32(c.esp + 0x8u);  // 000C9E2F mov ecx, [esp+0x08]
    c.edx = c.edx & 0xFF00u;  // 000C9E33 and edx, 0xFF00
    c.edx = c.edx | c.ecx;  // 000C9E39 or edx, ecx
    W32(c.eax + 0x20u, c.edx);  // 000C9E3B mov [eax+0x20], edx
loc_000C9E3E:
    if (R32(0x8BFD80u) == 0x1u) {  // 000C9E45 jnz 0x000C9E52
        c.eax = R32(0x920784u);  // 000C9E47 mov eax, [0x00920784]
        Push(c, c.eax);  // 000C9E4C push eax
        CallAt(c, 0x001E85F5, 0x000C9E52);  // 000C9E4D call 0x001E85F5
    }
    return Ret(c);  // 000C9E52 ret
}

// File_QueueRead (000C9F70)
void File_QueueRead(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 000C9F70 push edi
    c.edi = R32(c.esp + 0x8u);  // 000C9F71 mov edi, [esp+0x08]
    c.eax = R32(c.edi);  // 000C9F75 mov eax, [edi]
    Push(c, c.eax);  // 000C9F77 push eax
    Push(c, 0x9207E8u);  // 000C9F78 push 0x9207E8
    CallAt(c, 0x000CB440, 0x000C9F82);  // 000C9F7D call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C9F82 add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000C9F88 jz 0x000C9F9A
        c.ecx = R32(0x920820u);  // 000C9F8A mov ecx, [0x00920820]
        c.eax = c.eax + c.eax * 8;  // 000C9F90 lea eax, [eax+eax*8]
        c.eax = c.ecx + c.eax * 4;  // 000C9F93 lea eax, [ecx+eax*4]
        if (c.eax != 0) goto loc_000C9F9F;  // 000C9F98 jnz 0x000C9F9F
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C9F9A or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 000C9F9D pop edi
    return Ret(c);  // 000C9F9E ret
loc_000C9F9F:
    c.eax = R32(c.edi + 0x4u);  // 000C9F9F mov eax, [edi+0x04]
    if (c.eax == 0) c.eax = R32(0x8BFD6Cu);  // 000C9FA4 cmovz eax, [0x008BFD6C]
    Push(c, c.ebx);  // 000C9FAB push ebx
    Push(c, c.eax);  // 000C9FAC push eax
    Push(c, 0x9207C0u);  // 000C9FAD push 0x9207C0
    CallAt(c, 0x000CB440, 0x000C9FB7);  // 000C9FB2 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C9FB7 add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000C9FBD jz 0x000C9FCE
        c.ecx = R32(0x92081Cu);  // 000C9FBF mov ecx, [0x0092081C]
        c.eax = c.eax << 4u;  // 000C9FC5 shl eax, 0x04
        c.eax = c.eax + c.ecx;  // 000C9FC8 add eax, ecx
        ua = c.eax;
        c.ebx = c.eax;  // 000C9FCA mov ebx, eax
        if (ua != 0) goto loc_000C9FD4;  // 000C9FCC jnz 0x000C9FD4
    }
    c.ebx = Pop(c);  // 000C9FCE pop ebx
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C9FCF or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 000C9FD2 pop edi
    return Ret(c);  // 000C9FD3 ret
loc_000C9FD4:
    c.eax = R32(0x8BFD80u);  // 000C9FD4 mov eax, [0x008BFD80]
    Push(c, c.esi);  // 000C9FD9 push esi
    c.esi = 0x1u;  // 000C9FDA mov esi, 0x01
    if (c.eax == c.esi) {  // 000C9FE1 jnz 0x000C9FF1
        c.edx = R32(0x920784u);  // 000C9FE3 mov edx, [0x00920784]
        Push(c, 0xFFFFFFFFu);  // 000C9FE9 push 0xFFFFFFFF
        Push(c, c.edx);  // 000C9FEB push edx
        CallAt(c, 0x001E86AB, 0x000C9FF1);  // 000C9FEC call 0x001E86AB
    }
    Push(c, c.ebp);  // 000C9FF1 push ebp
    Push(c, 0x920798u);  // 000C9FF2 push 0x920798
    CallAt(c, 0x000CB510, 0x000C9FFC);  // 000C9FF7 call 0x000CB510
    c.ebp = c.eax;  // 000C9FFC mov ebp, eax
    c.esp = c.esp + 0x4u;  // 000C9FFE add esp, 0x04
    if (c.ebp == 0xFFFFFFFFu) {  // 000CA004 jnz 0x000CA021
        if (R32(0x8BFD80u) == c.esi) {  // 000CA00C jnz 0x000CA019
            c.eax = R32(0x920784u);  // 000CA00E mov eax, [0x00920784]
            Push(c, c.eax);  // 000CA013 push eax
            CallAt(c, 0x001E85F5, 0x000CA019);  // 000CA014 call 0x001E85F5
        }
        c.ebp = Pop(c);  // 000CA019 pop ebp
        c.esi = Pop(c);  // 000CA01A pop esi
        c.ebx = Pop(c);  // 000CA01B pop ebx
        c.eax = c.eax | 0xFFFFFFFFu;  // 000CA01C or eax, 0xFFFFFFFF
        c.edi = Pop(c);  // 000CA01F pop edi
        return Ret(c);  // 000CA020 ret
    }
    Push(c, c.ebp);  // 000CA021 push ebp
    Push(c, 0x920798u);  // 000CA022 push 0x920798
    CallAt(c, 0x000CB440, 0x000CA02C);  // 000CA027 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000CA02C add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000CA032 jz 0x000CA043
        c.ecx = R32(0x920810u);  // 000CA034 mov ecx, [0x00920810]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x44u));  // 000CA03A imul eax, eax, 0x44
        c.eax = c.eax + c.ecx;  // 000CA03D add eax, ecx
        c.esi = c.eax;  // 000CA03F mov esi, eax
        goto loc_000CA045;  // 000CA041 jmp 0x000CA045
    }
    c.esi = 0u;  // 000CA043 xor esi, esi
loc_000CA045:
    c.ecx = R32(c.edi + 0xCu);  // 000CA045 mov ecx, [edi+0x0C]
    W32(c.esi + 0x4u, c.ecx);  // 000CA048 mov [esi+0x04], ecx
    c.edx = R32(c.edi);  // 000CA04B mov edx, [edi]
    W32(c.esi + 0xCu, c.edx);  // 000CA04D mov [esi+0x0C], edx
    c.eax = R32(c.edi + 0x4u);  // 000CA050 mov eax, [edi+0x04]
    W32(c.esi + 0x8u, c.eax);  // 000CA053 mov [esi+0x08], eax
    c.ecx = R32(c.ebx + 0xCu);  // 000CA056 mov ecx, [ebx+0x0C]
    c.eax = R32(c.edi + 0x10u);  // 000CA059 mov eax, [edi+0x10]
    c.ecx = c.ecx << 8u;  // 000CA05C shl ecx, 0x08
    c.ecx = c.ecx | c.eax;  // 000CA05F or ecx, eax
    W32(c.esi + 0x20u, c.ecx);  // 000CA061 mov [esi+0x20], ecx
    c.edx = R32(c.edi + 0x8u);  // 000CA064 mov edx, [edi+0x08]
    W32(c.esi + 0x10u, c.edx);  // 000CA067 mov [esi+0x10], edx
    c.eax = R32(c.edi + 0x24u);  // 000CA06A mov eax, [edi+0x24]
    W32(c.esi + 0x14u, c.eax);  // 000CA06D mov [esi+0x14], eax
    CallAt(c, 0x000CB200, 0x000CA075);  // 000CA070 call 0x000CB200
    W32(c.esi + 0x18u, c.eax);  // 000CA075 mov [esi+0x18], eax
    c.ecx = R32(c.edi + 0x20u);  // 000CA078 mov ecx, [edi+0x20]
    c.edx = 0u;  // 000CA07B xor edx, edx
    if (c.ecx > c.edx) {  // 000CA07F jbe 0x000CA085
        c.ecx = c.ecx + c.eax;  // 000CA081 add ecx, eax
        goto loc_000CA08A;  // 000CA083 jmp 0x000CA08A
    }
    c.ecx = 0x7FFFFFFFu;  // 000CA085 mov ecx, 0x7FFFFFFF
loc_000CA08A:
    W32(c.esi + 0x1Cu, c.ecx);  // 000CA08A mov [esi+0x1C], ecx
    W32(c.esi + 0x30u, c.eax);  // 000CA08D mov [esi+0x30], eax
    W32(c.esi + 0x2Cu, c.edx);  // 000CA090 mov [esi+0x2C], edx
    c.ecx = R32(c.edi + 0x18u);  // 000CA093 mov ecx, [edi+0x18]
    W32(c.esi + 0x24u, c.ecx);  // 000CA096 mov [esi+0x24], ecx
    c.eax = R32(c.edi + 0x1Cu);  // 000CA099 mov eax, [edi+0x1C]
    W32(c.esi + 0x28u, c.eax);  // 000CA09C mov [esi+0x28], eax
    c.ecx = R32(c.edi + 0x14u);  // 000CA09F mov ecx, [edi+0x14]
    W32(c.esi, c.ecx);  // 000CA0A2 mov [esi], ecx
    W32(c.esi + 0x34u, c.edx);  // 000CA0A4 mov [esi+0x34], edx
    c.eax = R32(0x8BFD80u);  // 000CA0A7 mov eax, [0x008BFD80]
    c.esi = 0x1u;  // 000CA0AC mov esi, 0x01
    if (c.eax != c.esi) goto loc_000CA0D4;  // 000CA0B3 jnz 0x000CA0D4
    c.edx = R32(0x920784u);  // 000CA0B5 mov edx, [0x00920784]
    Push(c, c.edx);  // 000CA0BB push edx
    CallAt(c, 0x001E85F5, 0x000CA0C1);  // 000CA0BC call 0x001E85F5
    if (R32(0x8BFD80u) != c.esi) goto loc_000CA0D4;  // 000CA0C7 jnz 0x000CA0D4
    c.eax = R32(0x920788u);  // 000CA0C9 mov eax, [0x00920788]
    Push(c, c.eax);  // 000CA0CE push eax
    CallAt(c, 0x001E857D, 0x000CA0D4);  // 000CA0CF call 0x001E857D
loc_000CA0D4:
    c.eax = c.ebp;  // 000CA0D4 mov eax, ebp
    c.ebp = Pop(c);  // 000CA0D6 pop ebp
    c.esi = Pop(c);  // 000CA0D7 pop esi
    c.ebx = Pop(c);  // 000CA0D8 pop ebx
    c.edi = Pop(c);  // 000CA0D9 pop edi
    return Ret(c);  // 000CA0DA ret
}

// File_AbortRequest (000CA0E0)
void File_AbortRequest(X86Context& c) {
    if (R32(0x8BFD80u) == 0x1u) {  // 000CA0E7 jnz 0x000CA0F6
        c.eax = R32(0x920784u);  // 000CA0E9 mov eax, [0x00920784]
        Push(c, 0xFFFFFFFFu);  // 000CA0EE push 0xFFFFFFFF
        Push(c, c.eax);  // 000CA0F0 push eax
        CallAt(c, 0x001E86AB, 0x000CA0F6);  // 000CA0F1 call 0x001E86AB
    }
    c.ecx = R32(c.esp + 0x4u);  // 000CA0F6 mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 000CA0FA push ecx
    Push(c, 0x920798u);  // 000CA0FB push 0x920798
    CallAt(c, 0x000CB440, 0x000CA105);  // 000CA100 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000CA105 add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000CA139;  // 000CA10B jz 0x000CA139
    c.edx = R32(0x920810u);  // 000CA10D mov edx, [0x00920810]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x44u));  // 000CA113 imul eax, eax, 0x44
    c.eax = c.eax + c.edx;  // 000CA116 add eax, edx
    if (c.eax == 0) goto loc_000CA139;  // 000CA11A jz 0x000CA139
    c.ecx = R32(c.eax + 0x2Cu);  // 000CA11C mov ecx, [eax+0x2C]
    if (c.ecx == 0x1u) {  // 000CA122 jnz 0x000CA12D
        W32(c.eax + 0x2Cu, 0x3u);  // 000CA124 mov dword ptr [eax+0x2C], 0x03
        goto loc_000CA139;  // 000CA12B jmp 0x000CA139
    }
    if (c.ecx == 0x3u) goto loc_000CA139;  // 000CA130 jz 0x000CA139
    W32(c.eax + 0x2Cu, 0x4u);  // 000CA132 mov dword ptr [eax+0x2C], 0x04
loc_000CA139:
    if (R32(0x8BFD80u) == 0x1u) {  // 000CA140 jnz 0x000CA14E
        c.edx = R32(0x920784u);  // 000CA142 mov edx, [0x00920784]
        Push(c, c.edx);  // 000CA148 push edx
        CallAt(c, 0x001E85F5, 0x000CA14E);  // 000CA149 call 0x001E85F5
    }
    return Ret(c);  // 000CA14E ret
}

// Func_000CA150 (000CA150)
void Func_000CA150(X86Context& c) {
    c.eax = R32(c.esi + 0x40u);  // 000CA150 mov eax, [esi+0x40]
    Push(c, c.ebx);  // 000CA153 push ebx
    c.ebx = 0u;  // 000CA154 xor ebx, ebx
    if (c.eax == c.ebx) goto loc_000CA1D1;  // 000CA158 jz 0x000CA1D1
    c.eax = R32(c.esi + 0x10u);  // 000CA15A mov eax, [esi+0x10]
    c.eax = R32(c.eax + 0x8u);  // 000CA15D mov eax, [eax+0x08]
    if (c.eax != c.ebx) {  // 000CA162 jz 0x000CA16E
        CallAt(c, c.eax, 0x000CA166);  // 000CA164 call eax
        if (c.eax != 0) goto loc_000CA237;  // 000CA168 jnz 0x000CA237
    }
    c.eax = R32(c.esi + 0x30u);  // 000CA16E mov eax, [esi+0x30]
    Push(c, c.eax);  // 000CA171 push eax
    Push(c, 0x920798u);  // 000CA172 push 0x920798
    CallAt(c, 0x000CB440, 0x000CA17C);  // 000CA177 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000CA17C add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000CA1B4;  // 000CA182 jz 0x000CA1B4
    c.edx = R32(0x920810u);  // 000CA184 mov edx, [0x00920810]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x44u));  // 000CA18A imul eax, eax, 0x44
    c.eax = c.eax + c.edx;  // 000CA18D add eax, edx
    if (c.eax == c.ebx) goto loc_000CA1B4;  // 000CA191 jz 0x000CA1B4
    c.ecx = R32(c.esi + 0x40u);  // 000CA193 mov ecx, [esi+0x40]
    c.ecx = c.ecx - 1u;  // 000CA196 dec ecx
    c.edx = 0x4u;  // 000CA197 mov edx, 0x04
    if (c.ecx > c.edx) goto loc_000CA237;  // 000CA19E jnbe 0x000CA237
    switch (R32(c.ecx * 4 + 0xCA23Cu)) {  // 000CA1A4 jmp [ecx*4+0xCA23C]
    case 0xCA202u: goto loc_000CA202;
    case 0xCA1ABu: goto loc_000CA1AB;
    case 0xCA237u: goto loc_000CA237;
    case 0xCA1B1u: goto loc_000CA1B1;
    case 0xCA22Au: goto loc_000CA22A;
    default: return Jump(c, R32(c.ecx * 4 + 0xCA23Cu));
    }
loc_000CA1AB:
    if (R32(c.eax + 0x2Cu) != 0x3u) goto loc_000CA1D8;  // 000CA1AF jnz 0x000CA1D8
loc_000CA1B1:
    W32(c.eax + 0x2Cu, c.edx);  // 000CA1B1 mov [eax+0x2C], edx
loc_000CA1B4:
    W32(c.esi + 0x40u, c.ebx);  // 000CA1B4 mov [esi+0x40], ebx
    W32(c.esi + 0x34u, c.ebx);  // 000CA1B7 mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.ebx);  // 000CA1BA mov [esi+0x38], ebx
    W32(c.esi + 0x2Cu, c.ebx);  // 000CA1BD mov [esi+0x2C], ebx
    W32(c.esi + 0x28u, c.ebx);  // 000CA1C0 mov [esi+0x28], ebx
    W32(c.esi + 0x30u, 0xFFFFFFFFu);  // 000CA1C3 mov dword ptr [esi+0x30], 0xFFFFFFFF
    W32(c.esi + 0x3Cu, 0xFFFFFFFFu);  // 000CA1CA mov dword ptr [esi+0x3C], 0xFFFFFFFF
loc_000CA1D1:
    c.eax = 0x1u;  // 000CA1D1 mov eax, 0x01
    c.ebx = Pop(c);  // 000CA1D6 pop ebx
    return Ret(c);  // 000CA1D7 ret
loc_000CA1D8:
    c.ecx = R32(c.esi + 0x1Cu);  // 000CA1D8 mov ecx, [esi+0x1C]
    if (c.ecx != c.ebx) {  // 000CA1DD jz 0x000CA1F9
        c.edx = R32(c.eax + 0x34u);  // 000CA1DF mov edx, [eax+0x34]
        c.edx = c.edx + c.ecx;  // 000CA1E2 add edx, ecx
        c.ecx = c.edx;  // 000CA1E4 mov ecx, edx
        W32(c.eax + 0x34u, c.edx);  // 000CA1E6 mov [eax+0x34], edx
        c.ecx = (c.ecx < R32(c.eax + 0x28u)) ? 0xFFFFFFFFu : 0u;  // 000CA1EC sbb ecx, ecx
        c.ecx = c.ecx & 0xFFFFFFFEu;  // 000CA1EE and ecx, 0xFFFFFFFE
        c.ecx = c.ecx + 0x2u;  // 000CA1F1 add ecx, 0x02
        W32(c.eax + 0x2Cu, c.ecx);  // 000CA1F4 mov [eax+0x2C], ecx
        goto loc_000CA1B4;  // 000CA1F7 jmp 0x000CA1B4
    }
    W32(c.eax + 0x2Cu, 0x2u);  // 000CA1F9 mov dword ptr [eax+0x2C], 0x02
    goto loc_000CA1B4;  // 000CA200 jmp 0x000CA1B4
loc_000CA202:
    if (R32(c.eax + 0x2Cu) == 0x3u) {  // 000CA206 jnz 0x000CA226
        c.edx = R32(c.esi + 0x10u);  // 000CA208 mov edx, [esi+0x10]
        c.eax = R32(c.edx + 0x4u);  // 000CA20B mov eax, [edx+0x04]
        if (c.eax != c.ebx) {  // 000CA210 jz 0x000CA21F
            c.ecx = R32(c.esi + 0x2Cu);  // 000CA212 mov ecx, [esi+0x2C]
            Push(c, c.ecx);  // 000CA215 push ecx
            CallAt(c, c.eax, 0x000CA218);  // 000CA216 call eax
            c.esp = c.esp + 0x4u;  // 000CA218 add esp, 0x04
            if (c.eax != 0) goto loc_000CA237;  // 000CA21D jnz 0x000CA237
        }
        W32(c.esi + 0x40u, 0x3u);  // 000CA21F mov dword ptr [esi+0x40], 0x03
    }
    c.eax = 0u;  // 000CA226 xor eax, eax
    c.ebx = Pop(c);  // 000CA228 pop ebx
    return Ret(c);  // 000CA229 ret
loc_000CA22A:
    if (R32(c.eax + 0x2Cu) == 0x7u) goto loc_000CA237;  // 000CA22E jz 0x000CA237
    W32(c.eax + 0x2Cu, 0x6u);  // 000CA230 mov dword ptr [eax+0x2C], 0x06
loc_000CA237:
    c.eax = 0u;  // 000CA237 xor eax, eax
    c.ebx = Pop(c);  // 000CA239 pop ebx
    return Ret(c);  // 000CA23A ret
}

// File_StartDeviceRequest (000CA380)
void File_StartDeviceRequest(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x1Cu;  // 000CA380 sub esp, 0x1C
    Push(c, c.esi);  // 000CA383 push esi
    c.esi = c.eax;  // 000CA384 mov esi, eax
    c.eax = R32(c.esp + 0x24u);  // 000CA386 mov eax, [esp+0x24]
    c.ecx = R32(c.eax + 0x40u);  // 000CA38A mov ecx, [eax+0x40]
    if (c.ecx != 0) {  // 000CA38F jz 0x000CA39B
        c.eax = 0x5u;  // 000CA391 mov eax, 0x05
        c.esi = Pop(c);  // 000CA396 pop esi
        c.esp = c.esp + 0x1Cu;  // 000CA397 add esp, 0x1C
        return Ret(c);  // 000CA39A ret
    }
    Push(c, c.ebx);  // 000CA39B push ebx
    Push(c, c.esi);  // 000CA39C push esi
    Push(c, 0x920798u);  // 000CA39D push 0x920798
    CallAt(c, 0x000CB440, 0x000CA3A7);  // 000CA3A2 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000CA3A7 add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000CA3AD jz 0x000CA3BE
        c.ecx = R32(0x920810u);  // 000CA3AF mov ecx, [0x00920810]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x44u));  // 000CA3B5 imul eax, eax, 0x44
        c.eax = c.eax + c.ecx;  // 000CA3B8 add eax, ecx
        c.ebx = c.eax;  // 000CA3BA mov ebx, eax
        goto loc_000CA3C0;  // 000CA3BC jmp 0x000CA3C0
    }
    c.ebx = 0u;  // 000CA3BE xor ebx, ebx
loc_000CA3C0:
    c.eax = R32(c.ebx + 0xCu);  // 000CA3C0 mov eax, [ebx+0x0C]
    Push(c, c.ebp);  // 000CA3C3 push ebp
    Push(c, c.edi);  // 000CA3C4 push edi
    Push(c, c.eax);  // 000CA3C5 push eax
    Push(c, 0x9207E8u);  // 000CA3C6 push 0x9207E8
    CallAt(c, 0x000CB440, 0x000CA3D0);  // 000CA3CB call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000CA3D0 add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000CA3D6 jz 0x000CA3E6
        c.edx = R32(0x920820u);  // 000CA3D8 mov edx, [0x00920820]
        c.ecx = c.eax + c.eax * 8;  // 000CA3DE lea ecx, [eax+eax*8]
        c.edi = c.edx + c.ecx * 4;  // 000CA3E1 lea edi, [edx+ecx*4]
        goto loc_000CA3E8;  // 000CA3E4 jmp 0x000CA3E8
    }
    c.edi = 0u;  // 000CA3E6 xor edi, edi
loc_000CA3E8:
    c.ebp = R32(c.ebx + 0x34u);  // 000CA3E8 mov ebp, [ebx+0x34]
    c.eax = R32(c.ebx + 0x4u);  // 000CA3EB mov eax, [ebx+0x04]
    W32(c.esp + 0x28u, c.eax);  // 000CA3EE mov [esp+0x28], eax
    c.ecx = R32(c.ebx + 0x24u);  // 000CA3F2 mov ecx, [ebx+0x24]
    c.ecx = c.ecx + c.ebp;  // 000CA3F5 add ecx, ebp
    W32(c.esp + 0x20u, c.ecx);  // 000CA3F7 mov [esp+0x20], ecx
    c.edx = R32(c.ebx + 0x28u);  // 000CA3FB mov edx, [ebx+0x28]
    c.edx = c.edx - c.ebp;  // 000CA3FE sub edx, ebp
    W32(c.esp + 0x24u, c.edx);  // 000CA400 mov [esp+0x24], edx
    c.eax = R32(c.ebx);  // 000CA404 mov eax, [ebx]
    c.eax = c.eax + c.ebp;  // 000CA406 add eax, ebp
    W32(c.esp + 0x14u, c.eax);  // 000CA408 mov [esp+0x14], eax
    W32(c.esp + 0x1Cu, c.esi);  // 000CA40C mov [esp+0x1C], esi
    c.esi = R32(c.ebx + 0xCu);  // 000CA410 mov esi, [ebx+0x0C]
    CallAt(c, 0x000C93D0, 0x000CA418);  // 000CA413 call 0x000C93D0
    W32(c.esp + 0x18u, c.eax);  // 000CA418 mov [esp+0x18], eax
    c.ecx = R32(c.edi);  // 000CA41C mov ecx, [edi]
    W32(c.esp + 0x10u, c.ecx);  // 000CA41E mov [esp+0x10], ecx
    if (R32(c.edi + 0x20u) != 0x1u) goto loc_000CA47A;  // 000CA426 jnz 0x000CA47A
    c.eax = R32(c.edi + 0x8u);  // 000CA428 mov eax, [edi+0x08]
    Push(c, c.eax);  // 000CA42B push eax
    Push(c, 0x9207E8u);  // 000CA42C push 0x9207E8
    CallAt(c, 0x000CB440, 0x000CA436);  // 000CA431 call 0x000CB440
    c.ecx = R32(c.edi + 0xCu);  // 000CA436 mov ecx, [edi+0x0C]
    c.esi = R32(c.edi + 0x10u);  // 000CA439 mov esi, [edi+0x10]
    c.esp = c.esp + 0x8u;  // 000CA43C add esp, 0x08
    if (c.ecx != 0) goto loc_000CA44E;  // 000CA441 jnz 0x000CA44E
    if (c.esi != 0) goto loc_000CA44E;  // 000CA445 jnz 0x000CA44E
    c.esi = 0x40000000u;  // 000CA447 mov esi, 0x40000000
    c.ecx = c.esi;  // 000CA44C mov ecx, esi
loc_000CA44E:
    c.eax = c.ebp;  // 000CA44E mov eax, ebp
    c.edx = 0u;  // 000CA450 xor edx, edx
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ecx; if (!d) x86_trap(c, 0xCA452, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xCA452, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000CA452 div ecx
    c.ebp = R32(c.esp + 0x24u);  // 000CA454 mov ebp, [esp+0x24]
    c.ecx = c.ecx - c.edx;  // 000CA458 sub ecx, edx
    if (c.ebp > c.ecx) {  // 000CA45C jbe 0x000CA462
        W32(c.esp + 0x24u, c.ecx);  // 000CA45E mov [esp+0x24], ecx
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.esi));  // 000CA462 imul eax, esi
    c.eax = c.eax + R32(c.edi + 0x4u);  // 000CA465 add eax, [edi+0x04]
    c.eax = c.eax + c.edx;  // 000CA468 add eax, edx
    W32(c.esp + 0x14u, c.eax);  // 000CA46A mov [esp+0x14], eax
    c.esi = R32(c.edi + 0x8u);  // 000CA46E mov esi, [edi+0x08]
    CallAt(c, 0x000C93D0, 0x000CA476);  // 000CA471 call 0x000C93D0
    W32(c.esp + 0x18u, c.eax);  // 000CA476 mov [esp+0x18], eax
loc_000CA47A:
    c.eax = R32(c.esp + 0x30u);  // 000CA47A mov eax, [esp+0x30]
    c.edx = c.esp + 0x10u;  // 000CA47E lea edx, [esp+0x10]
    Push(c, c.edx);  // 000CA482 push edx
    Push(c, c.eax);  // 000CA483 push eax
    W32(c.ebx + 0x2Cu, 0x1u);  // 000CA484 mov dword ptr [ebx+0x2C], 0x01
    CallAt(c, 0x000CB8D0, 0x000CA490);  // 000CA48B call 0x000CB8D0
    c.esp = c.esp + 0x8u;  // 000CA490 add esp, 0x08
    ua = c.eax;
    c.edi = Pop(c);  // 000CA495 pop edi
    c.ebp = Pop(c);  // 000CA496 pop ebp
    if (ua != 0) {  // 000CA497 jz 0x000CA4A0
        W32(c.ebx + 0x2Cu, 0x6u);  // 000CA499 mov dword ptr [ebx+0x2C], 0x06
    }
    c.ebx = Pop(c);  // 000CA4A0 pop ebx
    c.esi = Pop(c);  // 000CA4A1 pop esi
    c.esp = c.esp + 0x1Cu;  // 000CA4A2 add esp, 0x1C
    return Ret(c);  // 000CA4A5 ret
}

// File_PumpRequests (000CA690)
void File_PumpRequests(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x8BFD80u);  // 000CA690 mov eax, [0x008BFD80]
    Push(c, c.ebp);  // 000CA695 push ebp
    c.ebp = 0u;  // 000CA696 xor ebp, ebp
    ua = c.eax; ub = 0x1u;
    W32(0x920814u, c.ebp);  // 000CA69B mov [0x00920814], ebp
    if (ua == ub) {  // 000CA6A1 jnz 0x000CA6B0
        c.eax = R32(0x920784u);  // 000CA6A3 mov eax, [0x00920784]
        Push(c, 0xFFFFFFFFu);  // 000CA6A8 push 0xFFFFFFFF
        Push(c, c.eax);  // 000CA6AA push eax
        CallAt(c, 0x001E86AB, 0x000CA6B0);  // 000CA6AB call 0x001E86AB
    }
    Push(c, c.esi);  // 000CA6B0 push esi
    Push(c, c.edi);  // 000CA6B1 push edi
    Push(c, 0x920798u);  // 000CA6B2 push 0x920798
    CallAt(c, 0x000CB5E0, 0x000CA6BC);  // 000CA6B7 call 0x000CB5E0
    c.edi = c.eax;  // 000CA6BC mov edi, eax
    c.esp = c.esp + 0x4u;  // 000CA6BE add esp, 0x04
    if (c.edi == 0xFFFFFFFFu) goto loc_000CA7DD;  // 000CA6C4 jz 0x000CA7DD
    // 000CA6CA lea ebx, [ebx] (filler)
loc_000CA6D0:
    Push(c, c.edi);  // 000CA6D0 push edi
    Push(c, 0x920798u);  // 000CA6D1 push 0x920798
    CallAt(c, 0x000CB440, 0x000CA6DB);  // 000CA6D6 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000CA6DB add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000CA6E1 jz 0x000CA6F2
        c.ecx = R32(0x920810u);  // 000CA6E3 mov ecx, [0x00920810]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x44u));  // 000CA6E9 imul eax, eax, 0x44
        c.eax = c.eax + c.ecx;  // 000CA6EC add eax, ecx
        c.esi = c.eax;  // 000CA6EE mov esi, eax
        goto loc_000CA6F4;  // 000CA6F0 jmp 0x000CA6F4
    }
    c.esi = 0u;  // 000CA6F2 xor esi, esi
loc_000CA6F4:
    Push(c, c.edi);  // 000CA6F4 push edi
    Push(c, 0x920798u);  // 000CA6F5 push 0x920798
    CallAt(c, 0x000CB600, 0x000CA6FF);  // 000CA6FA call 0x000CB600
    c.edi = c.eax;  // 000CA6FF mov edi, eax
    c.eax = R32(c.esi + 0x2Cu);  // 000CA701 mov eax, [esi+0x2C]
    c.esp = c.esp + 0x8u;  // 000CA704 add esp, 0x08
    if (c.eax > 0x6u) goto loc_000CA718;  // 000CA70A jnbe 0x000CA718
    switch (R32(c.eax * 4 + 0xCA8C8u)) {  // 000CA70C jmp [eax*4+0xCA8C8]
    case 0xCA713u: goto loc_000CA713;
    case 0xCA718u: goto loc_000CA718;
    case 0xCA728u: goto loc_000CA728;
    case 0xCA790u: goto loc_000CA790;
    default: return Jump(c, R32(c.eax * 4 + 0xCA8C8u));
    }
loc_000CA713:
    CallAt(c, 0x000CB200, 0x000CA718);  // 000CA713 call 0x000CB200
loc_000CA718:
    c.edx = R32(0x920818u);  // 000CA718 mov edx, [0x00920818]
loc_000CA71E:
    if (c.edi != 0xFFFFFFFFu) goto loc_000CA6D0;  // 000CA721 jnz 0x000CA6D0
    goto loc_000CA7E3;  // 000CA723 jmp 0x000CA7E3
loc_000CA728:
    c.ebp = R32(0x920814u);  // 000CA728 mov ebp, [0x00920814]
    c.edx = R32(0x920818u);  // 000CA72E mov edx, [0x00920818]
    c.ecx = c.ebp + c.ebp * 4;  // 000CA734 lea ecx, [ebp+ebp*4]
    c.ebp = c.ebp + 1u;  // 000CA738 inc ebp
    ua = c.eax; ub = 0x7u;
    c.ecx = c.edx + c.ecx * 4;  // 000CA73C lea ecx, [edx+ecx*4]
    W32(0x920814u, c.ebp);  // 000CA73F mov [0x00920814], ebp
    if (ua > ub) goto loc_000CA76E;  // 000CA745 jnbe 0x000CA76E
    switch (R32(c.eax * 4 + 0xCA8E4u)) {  // 000CA747 jmp [eax*4+0xCA8E4]
    case 0xCA74Eu: goto loc_000CA74E;
    case 0xCA755u: goto loc_000CA755;
    case 0xCA759u: goto loc_000CA759;
    case 0xCA767u: goto loc_000CA767;
    case 0xCA760u: goto loc_000CA760;
    default: return Jump(c, R32(c.eax * 4 + 0xCA8E4u));
    }
loc_000CA74E:
    c.eax = 0x4u;  // 000CA74E mov eax, 0x04
    goto loc_000CA771;  // 000CA753 jmp 0x000CA771
loc_000CA755:
    c.eax = 0u;  // 000CA755 xor eax, eax
    goto loc_000CA771;  // 000CA757 jmp 0x000CA771
loc_000CA759:
    c.eax = 0x1u;  // 000CA759 mov eax, 0x01
    goto loc_000CA771;  // 000CA75E jmp 0x000CA771
loc_000CA760:
    c.eax = 0x3u;  // 000CA760 mov eax, 0x03
    goto loc_000CA771;  // 000CA765 jmp 0x000CA771
loc_000CA767:
    c.eax = 0x2u;  // 000CA767 mov eax, 0x02
    goto loc_000CA771;  // 000CA76C jmp 0x000CA771
loc_000CA76E:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CA76E or eax, 0xFFFFFFFF
loc_000CA771:
    W32(c.ecx, c.eax);  // 000CA771 mov [ecx], eax
    c.eax = R32(c.esi + 0x40u);  // 000CA773 mov eax, [esi+0x40]
    W32(c.ecx + 0x8u, c.eax);  // 000CA776 mov [ecx+0x08], eax
    c.eax = R32(c.esi + 0x10u);  // 000CA779 mov eax, [esi+0x10]
    W32(c.ecx + 0x4u, c.eax);  // 000CA77C mov [ecx+0x04], eax
    c.eax = R32(c.esi + 0x14u);  // 000CA77F mov eax, [esi+0x14]
    W32(c.ecx + 0xCu, c.eax);  // 000CA782 mov [ecx+0x0C], eax
    W32(c.ecx + 0x10u, 0x1u);  // 000CA785 mov dword ptr [ecx+0x10], 0x01
    c.ebp = 0u;  // 000CA78C xor ebp, ebp
    goto loc_000CA71E;  // 000CA78E jmp 0x000CA71E
loc_000CA790:
    ua = R32(c.esi + 0x10u); ub = c.ebp;
    W32(c.esi + 0x2Cu, 0x7u);  // 000CA793 mov dword ptr [esi+0x2C], 0x07
    if (ua == ub) goto loc_000CA718;  // 000CA79A jz 0x000CA718
    c.eax = R32(0x920814u);  // 000CA7A0 mov eax, [0x00920814]
    c.edx = R32(0x920818u);  // 000CA7A5 mov edx, [0x00920818]
    c.ecx = c.eax + c.eax * 4;  // 000CA7AB lea ecx, [eax+eax*4]
    c.eax = c.eax + 1u;  // 000CA7AE inc eax
    W32(0x920814u, c.eax);  // 000CA7AF mov [0x00920814], eax
    c.eax = 0x7u;  // 000CA7B4 mov eax, 0x07
    c.ecx = c.edx + c.ecx * 4;  // 000CA7B9 lea ecx, [edx+ecx*4]
    CallAt(c, 0x000C9490, 0x000CA7C1);  // 000CA7BC call 0x000C9490
    W32(c.ecx, c.eax);  // 000CA7C1 mov [ecx], eax
    c.eax = R32(c.esi + 0x40u);  // 000CA7C3 mov eax, [esi+0x40]
    W32(c.ecx + 0x8u, c.eax);  // 000CA7C6 mov [ecx+0x08], eax
    c.eax = R32(c.esi + 0x10u);  // 000CA7C9 mov eax, [esi+0x10]
    W32(c.ecx + 0x4u, c.eax);  // 000CA7CC mov [ecx+0x04], eax
    c.eax = R32(c.esi + 0x14u);  // 000CA7CF mov eax, [esi+0x14]
    W32(c.ecx + 0xCu, c.eax);  // 000CA7D2 mov [ecx+0x0C], eax
    W32(c.ecx + 0x10u, c.ebp);  // 000CA7D5 mov [ecx+0x10], ebp
    goto loc_000CA71E;  // 000CA7D8 jmp 0x000CA71E
loc_000CA7DD:
    c.edx = R32(0x920818u);  // 000CA7DD mov edx, [0x00920818]
loc_000CA7E3:
    if (R32(0x920814u) == c.ebp) goto loc_000CA85D;  // 000CA7E9 jz 0x000CA85D
    if (R32(0x8BFD80u) == 0x1u) {  // 000CA7F2 jnz 0x000CA806
        c.ecx = R32(0x920784u);  // 000CA7F4 mov ecx, [0x00920784]
        Push(c, c.ecx);  // 000CA7FA push ecx
        CallAt(c, 0x001E85F5, 0x000CA800);  // 000CA7FB call 0x001E85F5
        c.edx = R32(0x920818u);  // 000CA800 mov edx, [0x00920818]
    }
    c.eax = R32(0x920814u);  // 000CA806 mov eax, [0x00920814]
    c.edi = 0u;  // 000CA80B xor edi, edi
    if (int32_t(c.eax) <= int32_t(c.ebp)) goto loc_000CA841;  // 000CA80F jle 0x000CA841
    c.esi = 0u;  // 000CA811 xor esi, esi
loc_000CA813:
    c.eax = R32(c.esi + c.edx * 1 + 0x4u);  // 000CA813 mov eax, [esi+edx*1+0x04]
    if (c.eax != c.ebp) {  // 000CA819 jz 0x000CA834
        c.ecx = R32(c.esi + c.edx * 1 + 0xCu);  // 000CA81B mov ecx, [esi+edx*1+0x0C]
        Push(c, c.ecx);  // 000CA81F push ecx
        c.ecx = R32(c.esi + c.edx * 1 + 0x8u);  // 000CA820 mov ecx, [esi+edx*1+0x08]
        c.edx = R32(c.esi + c.edx * 1);  // 000CA824 mov edx, [esi+edx*1]
        Push(c, c.ecx);  // 000CA827 push ecx
        Push(c, c.edx);  // 000CA828 push edx
        CallAt(c, c.eax, 0x000CA82B);  // 000CA829 call eax
        c.edx = R32(0x920818u);  // 000CA82B mov edx, [0x00920818]
        c.esp = c.esp + 0xCu;  // 000CA831 add esp, 0x0C
    }
    c.eax = R32(0x920814u);  // 000CA834 mov eax, [0x00920814]
    c.edi = c.edi + 1u;  // 000CA839 inc edi
    c.esi = c.esi + 0x14u;  // 000CA83A add esi, 0x14
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_000CA813;  // 000CA83F jl 0x000CA813
loc_000CA841:
    if (R32(0x8BFD80u) != 0x1u) goto loc_000CA85D;  // 000CA848 jnz 0x000CA85D
    c.eax = R32(0x920784u);  // 000CA84A mov eax, [0x00920784]
    Push(c, 0xFFFFFFFFu);  // 000CA84F push 0xFFFFFFFF
    Push(c, c.eax);  // 000CA851 push eax
    CallAt(c, 0x001E86AB, 0x000CA857);  // 000CA852 call 0x001E86AB
    c.edx = R32(0x920818u);  // 000CA857 mov edx, [0x00920818]
loc_000CA85D:
    c.eax = R32(0x920814u);  // 000CA85D mov eax, [0x00920814]
    c.edi = 0u;  // 000CA862 xor edi, edi
    if (int32_t(c.eax) <= int32_t(c.ebp)) goto loc_000CA89B;  // 000CA866 jle 0x000CA89B
    c.esi = 0u;  // 000CA868 xor esi, esi
    // 000CA86A lea ebx, [ebx] (filler)
loc_000CA870:
    if (R32(c.esi + c.edx * 1 + 0x10u) != c.ebp) {  // 000CA874 jz 0x000CA88E
        c.ecx = R32(c.esi + c.edx * 1 + 0x8u);  // 000CA876 mov ecx, [esi+edx*1+0x08]
        Push(c, c.ecx);  // 000CA87A push ecx
        Push(c, 0x920798u);  // 000CA87B push 0x920798
        CallAt(c, 0x000CB580, 0x000CA885);  // 000CA880 call 0x000CB580
        c.edx = R32(0x920818u);  // 000CA885 mov edx, [0x00920818]
        c.esp = c.esp + 0x8u;  // 000CA88B add esp, 0x08
    }
    c.eax = R32(0x920814u);  // 000CA88E mov eax, [0x00920814]
    c.edi = c.edi + 1u;  // 000CA893 inc edi
    c.esi = c.esi + 0x14u;  // 000CA894 add esi, 0x14
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_000CA870;  // 000CA899 jl 0x000CA870
loc_000CA89B:
    ua = R32(0x8BFD80u); ub = 0x1u;
    c.edi = Pop(c);  // 000CA8A2 pop edi
    W32(0x920814u, c.ebp);  // 000CA8A3 mov [0x00920814], ebp
    c.esi = Pop(c);  // 000CA8A9 pop esi
    if (ua == ub) {  // 000CA8AA jnz 0x000CA8B8
        c.edx = R32(0x920784u);  // 000CA8AC mov edx, [0x00920784]
        Push(c, c.edx);  // 000CA8B2 push edx
        CallAt(c, 0x001E85F5, 0x000CA8B8);  // 000CA8B3 call 0x001E85F5
    }
    ua = R32(0x8BFD80u); ub = c.ebp;
    c.ebp = Pop(c);  // 000CA8BE pop ebp
    if (ua == ub) {  // 000CA8BF jnz 0x000CA8C6
        return Jump(c, 0x000CA500);  // 000CA8C1 jmp 0x000CA500
    }
    return Ret(c);  // 000CA8C6 ret
}

// File_GetNativeHandle (000CA910)
void File_GetNativeHandle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 000CA910 sub esp, 0x0C
    Push(c, c.esi);  // 000CA913 push esi
    c.esi = R32(c.esp + 0x14u);  // 000CA914 mov esi, [esp+0x14]
    Push(c, c.edi);  // 000CA918 push edi
    Push(c, c.esi);  // 000CA919 push esi
    Push(c, 0x9207E8u);  // 000CA91A push 0x9207E8
    CallAt(c, 0x000CB440, 0x000CA924);  // 000CA91F call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000CA924 add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000CA92A jz 0x000CA93C
        c.ecx = R32(0x920820u);  // 000CA92C mov ecx, [0x00920820]
        c.eax = c.eax + c.eax * 8;  // 000CA932 lea eax, [eax+eax*8]
        c.edi = c.ecx + c.eax * 4;  // 000CA935 lea edi, [ecx+eax*4]
        if (c.edi != 0) goto loc_000CA944;  // 000CA93A jnz 0x000CA944
    }
    c.edi = Pop(c);  // 000CA93C pop edi
    c.eax = 0u;  // 000CA93D xor eax, eax
    c.esi = Pop(c);  // 000CA93F pop esi
    c.esp = c.esp + 0xCu;  // 000CA940 add esp, 0x0C
    return Ret(c);  // 000CA943 ret
loc_000CA944:
    c.eax = R32(c.edi + 0x20u);  // 000CA944 mov eax, [edi+0x20]
    c.edx = R32(c.edi);  // 000CA947 mov edx, [edi]
    Push(c, c.ebx);  // 000CA949 push ebx
    Push(c, c.ebp);  // 000CA94A push ebp
    c.ebx = 0u;  // 000CA94B xor ebx, ebx
    c.ebp = 0u;  // 000CA94D xor ebp, ebp
    ua = c.eax; ub = 0x1u;
    W32(c.esp + 0x14u, c.edx);  // 000CA952 mov [esp+0x14], edx
    if (ua == ub) {  // 000CA956 jnz 0x000CA984
        c.esi = R32(c.edi + 0x8u);  // 000CA958 mov esi, [edi+0x08]
        c.ebx = R32(c.edi + 0x4u);  // 000CA95B mov ebx, [edi+0x04]
        c.ebp = R32(c.edi + 0x10u);  // 000CA95E mov ebp, [edi+0x10]
        Push(c, c.esi);  // 000CA961 push esi
        Push(c, 0x9207E8u);  // 000CA962 push 0x9207E8
        CallAt(c, 0x000CB440, 0x000CA96C);  // 000CA967 call 0x000CB440
        c.esp = c.esp + 0x8u;  // 000CA96C add esp, 0x08
        if (c.eax == 0xFFFFFFFFu) goto loc_000CA9F2;  // 000CA972 jz 0x000CA9F2
        c.ecx = R32(0x920820u);  // 000CA974 mov ecx, [0x00920820]
        c.eax = c.eax + c.eax * 8;  // 000CA97A lea eax, [eax+eax*8]
        c.edi = c.ecx + c.eax * 4;  // 000CA97D lea edi, [ecx+eax*4]
        if (c.edi == 0) goto loc_000CA9F2;  // 000CA982 jz 0x000CA9F2
    }
    CallAt(c, 0x000C93D0, 0x000CA989);  // 000CA984 call 0x000C93D0
    if (c.eax == 0) goto loc_000CA9F2;  // 000CA98B jz 0x000CA9F2
    c.edi = R32(c.edi + 0x8u);  // 000CA98D mov edi, [edi+0x08]
    if (c.edi == 0) goto loc_000CA9F2;  // 000CA992 jz 0x000CA9F2
    c.ecx = R32(c.edi + 0xCu);  // 000CA994 mov ecx, [edi+0x0C]
    if (c.ecx == 0) goto loc_000CA9F2;  // 000CA999 jz 0x000CA9F2
    c.ecx = R32(c.ecx + 0x14u);  // 000CA99B mov ecx, [ecx+0x14]
    if (c.ecx == 0) goto loc_000CA9F2;  // 000CA9A0 jz 0x000CA9F2
    c.edx = c.esp + 0x10u;  // 000CA9A2 lea edx, [esp+0x10]
    Push(c, c.edx);  // 000CA9A6 push edx
    c.edx = c.esp + 0x1Cu;  // 000CA9A7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 000CA9AB push edx
    Push(c, c.eax);  // 000CA9AC push eax
    CallAt(c, c.ecx, 0x000CA9AF);  // 000CA9AD call ecx
    c.esp = c.esp + 0xCu;  // 000CA9AF add esp, 0x0C
    if (c.eax != 0) goto loc_000CA9F2;  // 000CA9B4 jnz 0x000CA9F2
    c.eax = R32(c.esp + 0x24u);  // 000CA9B6 mov eax, [esp+0x24]
    if (c.eax != 0) {  // 000CA9BC jz 0x000CA9C4
        c.ecx = R32(c.esp + 0x10u);  // 000CA9BE mov ecx, [esp+0x10]
        W32(c.eax, c.ecx);  // 000CA9C2 mov [eax], ecx
    }
    c.eax = R32(c.esp + 0x28u);  // 000CA9C4 mov eax, [esp+0x28]
    if (c.eax != 0) {  // 000CA9CA jz 0x000CA9CE
        W32(c.eax, c.ebx);  // 000CA9CC mov [eax], ebx
    }
    c.eax = R32(c.esp + 0x2Cu);  // 000CA9CE mov eax, [esp+0x2C]
    if (c.eax != 0) {  // 000CA9D4 jz 0x000CA9DC
        c.edx = R32(c.esp + 0x14u);  // 000CA9D6 mov edx, [esp+0x14]
        W32(c.eax, c.edx);  // 000CA9DA mov [eax], edx
    }
    c.eax = R32(c.esp + 0x30u);  // 000CA9DC mov eax, [esp+0x30]
    if (c.eax != 0) {  // 000CA9E2 jz 0x000CA9E6
        W32(c.eax, c.ebp);  // 000CA9E4 mov [eax], ebp
    }
    c.eax = R32(c.esp + 0x18u);  // 000CA9E6 mov eax, [esp+0x18]
    c.ebp = Pop(c);  // 000CA9EA pop ebp
    c.ebx = Pop(c);  // 000CA9EB pop ebx
    c.edi = Pop(c);  // 000CA9EC pop edi
    c.esi = Pop(c);  // 000CA9ED pop esi
    c.esp = c.esp + 0xCu;  // 000CA9EE add esp, 0x0C
    return Ret(c);  // 000CA9F1 ret
loc_000CA9F2:
    c.ebp = Pop(c);  // 000CA9F2 pop ebp
    c.ebx = Pop(c);  // 000CA9F3 pop ebx
    c.edi = Pop(c);  // 000CA9F4 pop edi
    c.eax = 0u;  // 000CA9F5 xor eax, eax
    c.esi = Pop(c);  // 000CA9F7 pop esi
    c.esp = c.esp + 0xCu;  // 000CA9F8 add esp, 0x0C
    return Ret(c);  // 000CA9FB ret
}

// File_Close (000CAC90)
void File_Close(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000CAC90 push esi
    c.esi = R32(c.esp + 0x8u);  // 000CAC91 mov esi, [esp+0x08]
    Push(c, c.edi);  // 000CAC95 push edi
    goto loc_000CACA0;  // 000CAC96 jmp 0x000CACA0
loc_000CACA0:
    Push(c, c.esi);  // 000CACA0 push esi
    Push(c, 0x9207E8u);  // 000CACA1 push 0x9207E8
    CallAt(c, 0x000CB440, 0x000CACAB);  // 000CACA6 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000CACAB add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000CAD37;  // 000CACB1 jz 0x000CAD37
    c.ecx = R32(0x920820u);  // 000CACB7 mov ecx, [0x00920820]
    c.eax = c.eax + c.eax * 8;  // 000CACBD lea eax, [eax+eax*8]
    c.edi = c.ecx + c.eax * 4;  // 000CACC0 lea edi, [ecx+eax*4]
    if (c.edi == 0) goto loc_000CAD37;  // 000CACC5 jz 0x000CAD37
    Push(c, c.esi);  // 000CACC7 push esi
    CallAt(c, 0x000CAC20, 0x000CACCD);  // 000CACC8 call 0x000CAC20
    c.eax = R32(c.edi + 0x20u);  // 000CACCD mov eax, [edi+0x20]
    c.esp = c.esp + 0x4u;  // 000CACD0 add esp, 0x04
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 000CACD3 sub eax, 0x00
    if (ua != ub) {  // 000CACD6 jz 0x000CAD13
        c.eax = c.eax - 1u;  // 000CACD8 dec eax
        if (c.eax != 0) goto loc_000CAD37;  // 000CACD9 jnz 0x000CAD37
        c.eax = R32(c.edi + 0x8u);  // 000CACDB mov eax, [edi+0x08]
        Push(c, c.eax);  // 000CACDE push eax
        Push(c, 0x9207E8u);  // 000CACDF push 0x9207E8
        CallAt(c, 0x000CB440, 0x000CACE9);  // 000CACE4 call 0x000CB440
        c.esp = c.esp + 0x8u;  // 000CACE9 add esp, 0x08
        if (c.eax != 0xFFFFFFFFu) {  // 000CACEF jz 0x000CAD09
            c.edx = c.eax + c.eax * 8;  // 000CACF1 lea edx, [eax+eax*8]
            c.eax = R32(0x920820u);  // 000CACF4 mov eax, [0x00920820]
            c.ecx = R32(c.eax + c.edx * 4 + 0x10u);  // 000CACF9 mov ecx, [eax+edx*4+0x10]
            c.eax = c.eax + c.edx * 4;  // 000CACFD lea eax, [eax+edx*4]
            c.ecx = c.ecx - 1u;  // 000CAD00 dec ecx
            W32(c.eax + 0x10u, c.ecx);  // 000CAD01 mov [eax+0x10], ecx
            c.esi = R32(c.edi + 0x8u);  // 000CAD04 mov esi, [edi+0x08]
            goto loc_000CACA0;  // 000CAD07 jmp 0x000CACA0
        }
        c.eax = 0u;  // 000CAD09 xor eax, eax
        W32(c.eax + 0x10u, R32(c.eax + 0x10u) - 1u);  // 000CAD0B dec [eax+0x10]
        c.esi = R32(c.edi + 0x8u);  // 000CAD0E mov esi, [edi+0x08]
        goto loc_000CACA0;  // 000CAD11 jmp 0x000CACA0
    }
    c.eax = R32(c.edi + 0x10u);  // 000CAD13 mov eax, [edi+0x10]
    if (c.eax != 0) goto loc_000CAD37;  // 000CAD18 jnz 0x000CAD37
    c.ecx = R32(c.edi + 0x8u);  // 000CAD1A mov ecx, [edi+0x08]
    c.edi = R32(c.ecx + 0xCu);  // 000CAD1D mov edi, [ecx+0x0C]
    CallAt(c, 0x000C93D0, 0x000CAD25);  // 000CAD20 call 0x000C93D0
    Push(c, c.eax);  // 000CAD25 push eax
    CallAt(c, R32(c.edi + 0xCu), 0x000CAD29);  // 000CAD26 call [edi+0x0C]
    Push(c, c.esi);  // 000CAD29 push esi
    Push(c, 0x9207E8u);  // 000CAD2A push 0x9207E8
    CallAt(c, 0x000CB580, 0x000CAD34);  // 000CAD2F call 0x000CB580
    c.esp = c.esp + 0xCu;  // 000CAD34 add esp, 0x0C
loc_000CAD37:
    c.edi = Pop(c);  // 000CAD37 pop edi
    c.esi = Pop(c);  // 000CAD38 pop esi
    return Ret(c);  // 000CAD39 ret
}

// File_GetSizeByName (000CAE40)
void File_GetSizeByName(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000CAE40 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000CAE44 mov ecx, [esp+0x04]
    Push(c, c.esi);  // 000CAE48 push esi
    Push(c, c.edi);  // 000CAE49 push edi
    Push(c, c.eax);  // 000CAE4A push eax
    Push(c, c.ecx);  // 000CAE4B push ecx
    CallAt(c, 0x000C9D40, 0x000CAE51);  // 000CAE4C call 0x000C9D40
    c.esi = c.eax;  // 000CAE51 mov esi, eax
    Push(c, c.esi);  // 000CAE53 push esi
    CallAt(c, 0x000C9D10, 0x000CAE59);  // 000CAE54 call 0x000C9D10
    Push(c, c.esi);  // 000CAE59 push esi
    c.edi = c.eax;  // 000CAE5A mov edi, eax
    CallAt(c, 0x000CAC90, 0x000CAE61);  // 000CAE5C call 0x000CAC90
    c.esp = c.esp + 0x10u;  // 000CAE61 add esp, 0x10
    c.eax = c.edi;  // 000CAE64 mov eax, edi
    c.edi = Pop(c);  // 000CAE66 pop edi
    c.esi = Pop(c);  // 000CAE67 pop esi
    return Ret(c);  // 000CAE68 ret
}

// File_QueueRequestAlt (000CAF20)
void File_QueueRequestAlt(X86Context& c) {
    c.esp = c.esp - 0x28u;  // 000CAF20 sub esp, 0x28
    c.ecx = R32(c.esp + 0x2Cu);  // 000CAF23 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 000CAF27 mov edx, [esp+0x30]
    c.eax = 0u;  // 000CAF2B xor eax, eax
    W32(c.esp + 0x4u, c.eax);  // 000CAF2D mov [esp+0x04], eax
    W32(c.esp + 0x20u, c.eax);  // 000CAF31 mov [esp+0x20], eax
    W32(c.esp + 0x8u, c.eax);  // 000CAF35 mov [esp+0x08], eax
    W32(c.esp + 0x24u, c.eax);  // 000CAF39 mov [esp+0x24], eax
    W32(c.esp, c.ecx);  // 000CAF3D mov [esp], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000CAF40 mov ecx, [esp+0x34]
    W32(c.esp + 0x14u, c.edx);  // 000CAF44 mov [esp+0x14], edx
    c.edx = R32(c.esp + 0x38u);  // 000CAF48 mov edx, [esp+0x38]
    c.eax = c.esp;  // 000CAF4C lea eax, [esp]
    Push(c, c.eax);  // 000CAF4F push eax
    W32(c.esp + 0x10u, 0x1u);  // 000CAF50 mov dword ptr [esp+0x10], 0x01
    W32(c.esp + 0x14u, 0x2u);  // 000CAF58 mov dword ptr [esp+0x14], 0x02
    W32(c.esp + 0x1Cu, c.ecx);  // 000CAF60 mov [esp+0x1C], ecx
    W32(c.esp + 0x20u, c.edx);  // 000CAF64 mov [esp+0x20], edx
    CallAt(c, 0x000C9F70, 0x000CAF6D);  // 000CAF68 call 0x000C9F70
    c.esp = c.esp + 0x2Cu;  // 000CAF6D add esp, 0x2C
    return Ret(c);  // 000CAF70 ret
}

// File_QueueRequestMaybeAlt (000CAF80)
void File_QueueRequestMaybeAlt(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 000CAF80 push esi
    c.esi = R32(c.esp + 0x8u);  // 000CAF81 mov esi, [esp+0x08]
    ua = c.esi;
    Push(c, c.edi);  // 000CAF87 push edi
    Push(c, c.eax);  // 000CAF88 push eax
    Push(c, c.ecx);  // 000CAF89 push ecx
    Push(c, c.edx);  // 000CAF8A push edx
    if (ua != 0) {  // 000CAF8B jz 0x000CAF94
        CallAt(c, 0x000CAF20, 0x000CAF92);  // 000CAF8D call 0x000CAF20
        goto loc_000CAF99;  // 000CAF92 jmp 0x000CAF99
    }
    CallAt(c, 0x000CAED0, 0x000CAF99);  // 000CAF94 call 0x000CAED0
loc_000CAF99:
    c.esi = c.eax;  // 000CAF99 mov esi, eax
    c.esp = c.esp + 0x10u;  // 000CAF9B add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) goto loc_000CAFDF;  // 000CAFA1 jz 0x000CAFDF
    CallAt(c, 0x000CA690, 0x000CAFA8);  // 000CAFA3 call 0x000CA690
    Push(c, c.esi);  // 000CAFA8 push esi
    CallAt(c, 0x000C9DB0, 0x000CAFAE);  // 000CAFA9 call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 000CAFAE add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) goto loc_000CAFCE;  // 000CAFB4 jz 0x000CAFCE
loc_000CAFB6:
    if (c.eax == 0x3u) goto loc_000CAFD2;  // 000CAFB9 jz 0x000CAFD2
    CallAt(c, 0x000CA690, 0x000CAFC0);  // 000CAFBB call 0x000CA690
    Push(c, c.esi);  // 000CAFC0 push esi
    CallAt(c, 0x000C9DB0, 0x000CAFC6);  // 000CAFC1 call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 000CAFC6 add esp, 0x04
    if (c.eax != 0xFFFFFFFFu) goto loc_000CAFB6;  // 000CAFCC jnz 0x000CAFB6
loc_000CAFCE:
    c.eax = c.edi;  // 000CAFCE mov eax, edi
    c.esi = Pop(c);  // 000CAFD0 pop esi
    return Ret(c);  // 000CAFD1 ret
loc_000CAFD2:
    Push(c, c.esi);  // 000CAFD2 push esi
    CallAt(c, 0x000CA0E0, 0x000CAFD8);  // 000CAFD3 call 0x000CA0E0
    c.esp = c.esp + 0x4u;  // 000CAFD8 add esp, 0x04
    c.eax = 0u;  // 000CAFDB xor eax, eax
    c.esi = Pop(c);  // 000CAFDD pop esi
    return Ret(c);  // 000CAFDE ret
loc_000CAFDF:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CAFDF or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000CAFE2 pop esi
    return Ret(c);  // 000CAFE3 ret
}

// File_ReadAt (000CAFF0)
void File_ReadAt(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 000CAFF0 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 000CAFF4 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 000CAFF8 mov edx, [esp+0x04]
    Push(c, c.esi);  // 000CAFFC push esi
    Push(c, c.edi);  // 000CAFFD push edi
    c.edi = R32(c.esp + 0x18u);  // 000CAFFE mov edi, [esp+0x18]
    Push(c, c.edi);  // 000CB002 push edi
    Push(c, c.eax);  // 000CB003 push eax
    Push(c, c.ecx);  // 000CB004 push ecx
    Push(c, c.edx);  // 000CB005 push edx
    CallAt(c, 0x000CAED0, 0x000CB00B);  // 000CB006 call 0x000CAED0
    c.esi = c.eax;  // 000CB00B mov esi, eax
    c.esp = c.esp + 0x10u;  // 000CB00D add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) goto loc_000CB053;  // 000CB013 jz 0x000CB053
    CallAt(c, 0x000CA690, 0x000CB01A);  // 000CB015 call 0x000CA690
    Push(c, c.esi);  // 000CB01A push esi
    CallAt(c, 0x000C9DB0, 0x000CB020);  // 000CB01B call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 000CB020 add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) goto loc_000CB040;  // 000CB026 jz 0x000CB040
loc_000CB028:
    if (c.eax == 0x3u) goto loc_000CB045;  // 000CB02B jz 0x000CB045
    CallAt(c, 0x000CA690, 0x000CB032);  // 000CB02D call 0x000CA690
    Push(c, c.esi);  // 000CB032 push esi
    CallAt(c, 0x000C9DB0, 0x000CB038);  // 000CB033 call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 000CB038 add esp, 0x04
    if (c.eax != 0xFFFFFFFFu) goto loc_000CB028;  // 000CB03E jnz 0x000CB028
loc_000CB040:
    c.eax = c.edi;  // 000CB040 mov eax, edi
    c.edi = Pop(c);  // 000CB042 pop edi
    c.esi = Pop(c);  // 000CB043 pop esi
    return Ret(c);  // 000CB044 ret
loc_000CB045:
    Push(c, c.esi);  // 000CB045 push esi
    CallAt(c, 0x000CA0E0, 0x000CB04B);  // 000CB046 call 0x000CA0E0
    c.esp = c.esp + 0x4u;  // 000CB04B add esp, 0x04
    c.edi = Pop(c);  // 000CB04E pop edi
    c.eax = 0u;  // 000CB04F xor eax, eax
    c.esi = Pop(c);  // 000CB051 pop esi
    return Ret(c);  // 000CB052 ret
loc_000CB053:
    c.edi = Pop(c);  // 000CB053 pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CB054 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000CB057 pop esi
    return Ret(c);  // 000CB058 ret
}

// File_ReadAtAlt (000CB060)
void File_ReadAtAlt(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 000CB060 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 000CB064 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 000CB068 mov edx, [esp+0x04]
    Push(c, c.esi);  // 000CB06C push esi
    Push(c, c.edi);  // 000CB06D push edi
    c.edi = R32(c.esp + 0x18u);  // 000CB06E mov edi, [esp+0x18]
    Push(c, c.edi);  // 000CB072 push edi
    Push(c, c.eax);  // 000CB073 push eax
    Push(c, c.ecx);  // 000CB074 push ecx
    Push(c, c.edx);  // 000CB075 push edx
    CallAt(c, 0x000CAF20, 0x000CB07B);  // 000CB076 call 0x000CAF20
    c.esi = c.eax;  // 000CB07B mov esi, eax
    c.esp = c.esp + 0x10u;  // 000CB07D add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) goto loc_000CB0C3;  // 000CB083 jz 0x000CB0C3
    CallAt(c, 0x000CA690, 0x000CB08A);  // 000CB085 call 0x000CA690
    Push(c, c.esi);  // 000CB08A push esi
    CallAt(c, 0x000C9DB0, 0x000CB090);  // 000CB08B call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 000CB090 add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) goto loc_000CB0B0;  // 000CB096 jz 0x000CB0B0
loc_000CB098:
    if (c.eax == 0x3u) goto loc_000CB0B5;  // 000CB09B jz 0x000CB0B5
    CallAt(c, 0x000CA690, 0x000CB0A2);  // 000CB09D call 0x000CA690
    Push(c, c.esi);  // 000CB0A2 push esi
    CallAt(c, 0x000C9DB0, 0x000CB0A8);  // 000CB0A3 call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 000CB0A8 add esp, 0x04
    if (c.eax != 0xFFFFFFFFu) goto loc_000CB098;  // 000CB0AE jnz 0x000CB098
loc_000CB0B0:
    c.eax = c.edi;  // 000CB0B0 mov eax, edi
    c.edi = Pop(c);  // 000CB0B2 pop edi
    c.esi = Pop(c);  // 000CB0B3 pop esi
    return Ret(c);  // 000CB0B4 ret
loc_000CB0B5:
    Push(c, c.esi);  // 000CB0B5 push esi
    CallAt(c, 0x000CA0E0, 0x000CB0BB);  // 000CB0B6 call 0x000CA0E0
    c.esp = c.esp + 0x4u;  // 000CB0BB add esp, 0x04
    c.edi = Pop(c);  // 000CB0BE pop edi
    c.eax = 0u;  // 000CB0BF xor eax, eax
    c.esi = Pop(c);  // 000CB0C1 pop esi
    return Ret(c);  // 000CB0C2 ret
loc_000CB0C3:
    c.edi = Pop(c);  // 000CB0C3 pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CB0C4 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000CB0C7 pop esi
    return Ret(c);  // 000CB0C8 ret
}

// FileDevice_AlignTransfer (000CB780)
void FileDevice_AlignTransfer(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 000CB780 sub esp, 0x0C
    c.eax = R32(c.esp + 0x14u);  // 000CB783 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x10u);  // 000CB787 mov ecx, [esp+0x10]
    c.edx = R32(c.ecx + 0x14u);  // 000CB78B mov edx, [ecx+0x14]
    c.ecx = R32(c.eax + 0x4u);  // 000CB78E mov ecx, [eax+0x04]
    Push(c, c.esi);  // 000CB791 push esi
    c.esi = R32(c.eax + 0x10u);  // 000CB792 mov esi, [eax+0x10]
    Push(c, c.edi);  // 000CB795 push edi
    c.edi = R32(c.eax + 0x14u);  // 000CB796 mov edi, [eax+0x14]
    ua = c.edi;
    c.eax = R32(c.esp + 0x24u);  // 000CB79B mov eax, [esp+0x24]
    W32(c.eax, 0x0u);  // 000CB79F mov dword ptr [eax], 0x00
    c.eax = R32(c.esp + 0x28u);  // 000CB7A5 mov eax, [esp+0x28]
    W32(c.esp + 0x10u, c.esi);  // 000CB7A9 mov [esp+0x10], esi
    W32(c.esp + 0x8u, c.edi);  // 000CB7AD mov [esp+0x08], edi
    W32(c.esp + 0xCu, c.ecx);  // 000CB7B1 mov [esp+0x0C], ecx
    W32(c.eax, 0x0u);  // 000CB7B5 mov dword ptr [eax], 0x00
    if (int32_t(ua) == 0) {  // 000CB7BB jnbe 0x000CB7C5
        c.edi = Pop(c);  // 000CB7BD pop edi
        c.eax = 0u;  // 000CB7BE xor eax, eax
        c.esi = Pop(c);  // 000CB7C0 pop esi
        c.esp = c.esp + 0xCu;  // 000CB7C1 add esp, 0x0C
        return Ret(c);  // 000CB7C4 ret
    }
    c.eax = R32(c.edx);  // 000CB7C5 mov eax, [edx]
    Push(c, c.ebx);  // 000CB7C7 push ebx
    c.ebx = c.eax + c.esi * 1 - 0x1u;  // 000CB7C8 lea ebx, [eax+esi*1-0x01]
    c.esi = R32(c.edx + 0x4u);  // 000CB7CC mov esi, [edx+0x04]
    c.eax = c.eax - 1u;  // 000CB7CF dec eax
    c.eax = ~c.eax;  // 000CB7D0 not eax
    c.ebx = c.ebx & c.eax;  // 000CB7D2 and ebx, eax
    c.eax = R32(c.edx + 0x8u);  // 000CB7D4 mov eax, [edx+0x08]
    c.eax = c.eax - 1u;  // 000CB7D7 dec eax
    Push(c, c.ebp);  // 000CB7D8 push ebp
    c.eax = ~c.eax;  // 000CB7D9 not eax
    c.eax = c.eax & c.ecx;  // 000CB7DB and eax, ecx
    c.ebp = c.esi;  // 000CB7DD mov ebp, esi
    c.ebp = c.ebp - c.eax;  // 000CB7DF sub ebp, eax
    c.ebp = c.ebp + c.ecx;  // 000CB7E1 add ebp, ecx
    c.ecx = R32(c.esp + 0x10u);  // 000CB7E3 mov ecx, [esp+0x10]
    c.ecx = c.ecx + c.ebp * 1 - 0x1u;  // 000CB7E7 lea ecx, [ecx+ebp*1-0x01]
    c.ebp = R32(c.esp + 0x28u);  // 000CB7EB mov ebp, [esp+0x28]
    c.edi = c.esi - 0x1u;  // 000CB7EF lea edi, [esi-0x01]
    c.edi = ~c.edi;  // 000CB7F2 not edi
    c.ecx = c.ecx & c.edi;  // 000CB7F4 and ecx, edi
    c.esi = c.esi + c.ebp * 1 - 0x1u;  // 000CB7F6 lea esi, [esi+ebp*1-0x01]
    c.esi = c.esi & c.edi;  // 000CB7FA and esi, edi
    c.edi = R32(c.edx + 0xCu);  // 000CB7FC mov edi, [edx+0x0C]
    if (c.ecx > c.edi) c.ecx = c.edi;  // 000CB801 cmovnbe ecx, edi
    c.edi = R32(c.esp + 0x24u);  // 000CB804 mov edi, [esp+0x24]
    if (R32(c.edi + 0x18u) == 0x0u) {  // 000CB80C jnz 0x000CB835
        if (R32(c.esp + 0x14u) >= c.ebp) {  // 000CB812 jb 0x000CB81E
            c.ebp = Pop(c);  // 000CB814 pop ebp
            c.ebx = Pop(c);  // 000CB815 pop ebx
            c.edi = Pop(c);  // 000CB816 pop edi
            c.eax = 0u;  // 000CB817 xor eax, eax
            c.esi = Pop(c);  // 000CB819 pop esi
            c.esp = c.esp + 0xCu;  // 000CB81A add esp, 0x0C
            return Ret(c);  // 000CB81D ret
        }
        c.edi = c.ecx + c.eax * 1;  // 000CB81E lea edi, [ecx+eax*1]
        if (c.edi > c.esi) {  // 000CB823 jbe 0x000CB829
            c.esi = c.esi - c.eax;  // 000CB825 sub esi, eax
            c.ecx = c.esi;  // 000CB827 mov ecx, esi
        }
        c.esi = R32(c.edx + 0x4u);  // 000CB829 mov esi, [edx+0x04]
        c.ecx = c.esi + c.ecx * 1 - 0x1u;  // 000CB82C lea ecx, [esi+ecx*1-0x01]
        c.esi = c.esi - 1u;  // 000CB830 dec esi
        c.esi = ~c.esi;  // 000CB831 not esi
        c.ecx = c.ecx & c.esi;  // 000CB833 and ecx, esi
    }
    c.esi = R32(c.esp + 0x2Cu);  // 000CB835 mov esi, [esp+0x2C]
    W32(c.esi, c.eax);  // 000CB839 mov [esi], eax
    c.esi = R32(c.esp + 0x30u);  // 000CB83B mov esi, [esp+0x30]
    W32(c.esi, c.ecx);  // 000CB83F mov [esi], ecx
    c.ecx = R32(c.esp + 0x20u);  // 000CB841 mov ecx, [esp+0x20]
    c.ecx = R32(c.ecx + 0x4u);  // 000CB845 mov ecx, [ecx+0x04]
    c.esi = R32(c.ecx);  // 000CB848 mov esi, [ecx]
    c.ecx = c.esi - 0x1u;  // 000CB84A lea ecx, [esi-0x01]
    if (c.ecx > 0x3u) goto loc_000CB8AF;  // 000CB850 jnbe 0x000CB8AF
    switch (R32(c.ecx * 4 + 0xCB8BCu)) {  // 000CB852 jmp [ecx*4+0xCB8BC]
    case 0xCB859u: goto loc_000CB859;
    case 0xCB8A2u: goto loc_000CB8A2;
    default: return Jump(c, R32(c.ecx * 4 + 0xCB8BCu));
    }
loc_000CB859:
    c.edi = R32(c.esp + 0x18u);  // 000CB859 mov edi, [esp+0x18]
    c.ecx = 0u;  // 000CB85D xor ecx, ecx
    if (c.edi != c.ebx) {  // 000CB861 jz 0x000CB868
        c.ecx = 0x1u;  // 000CB863 mov ecx, 0x01
    }
    c.edx = R32(c.edx + 0x4u);  // 000CB868 mov edx, [edx+0x04]
    c.edi = R32(c.esp + 0x10u);  // 000CB86B mov edi, [esp+0x10]
    c.edx = c.edx - 1u;  // 000CB86F dec edx
    if ((c.edi & c.edx) != 0) {  // 000CB872 jz 0x000CB877
        c.ecx = c.ecx | 0x2u;  // 000CB874 or ecx, 0x02
    }
    if (R32(c.esp + 0x14u) != c.eax) {  // 000CB87B jz 0x000CB880
        c.ecx = c.ecx | 0x4u;  // 000CB87D or ecx, 0x04
    }
    if (c.esi == 0x1u) {  // 000CB883 jnz 0x000CB893
        c.ebp = Pop(c);  // 000CB885 pop ebp
        c.ebx = Pop(c);  // 000CB886 pop ebx
        c.ecx = 0u - c.ecx;  // 000CB887 neg ecx
        c.ecx = (c.ecx != 0) ? 0xFFFFFFFFu : 0u;  // 000CB889 sbb ecx, ecx
        c.edi = Pop(c);  // 000CB88B pop edi
        c.eax = c.ecx;  // 000CB88C mov eax, ecx
        c.esi = Pop(c);  // 000CB88E pop esi
        c.esp = c.esp + 0xCu;  // 000CB88F add esp, 0x0C
        return Ret(c);  // 000CB892 ret
    }
    c.ebp = Pop(c);  // 000CB893 pop ebp
    c.ebx = Pop(c);  // 000CB894 pop ebx
    c.eax = 0u;  // 000CB895 xor eax, eax
    ua = c.ecx;
    c.edi = Pop(c);  // 000CB899 pop edi
    SetLow8(c.eax, (ua != 0) ? 1u : 0u);  // 000CB89A setnz al
    c.esi = Pop(c);  // 000CB89D pop esi
    c.esp = c.esp + 0xCu;  // 000CB89E add esp, 0x0C
    return Ret(c);  // 000CB8A1 ret
loc_000CB8A2:
    c.ebp = Pop(c);  // 000CB8A2 pop ebp
    c.ebx = Pop(c);  // 000CB8A3 pop ebx
    c.edi = Pop(c);  // 000CB8A4 pop edi
    c.eax = 0x1u;  // 000CB8A5 mov eax, 0x01
    c.esi = Pop(c);  // 000CB8AA pop esi
    c.esp = c.esp + 0xCu;  // 000CB8AB add esp, 0x0C
    return Ret(c);  // 000CB8AE ret
loc_000CB8AF:
    c.ebp = Pop(c);  // 000CB8AF pop ebp
    c.ebx = Pop(c);  // 000CB8B0 pop ebx
    c.edi = Pop(c);  // 000CB8B1 pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CB8B2 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000CB8B5 pop esi
    c.esp = c.esp + 0xCu;  // 000CB8B6 add esp, 0x0C
    return Ret(c);  // 000CB8B9 ret
}

// FileDevice_IssueIo (000CB8D0)
void FileDevice_IssueIo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000CB8D0 push ecx
    Push(c, c.ebx);  // 000CB8D1 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 000CB8D2 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 000CB8D6 push esi
    c.esi = R32(c.esp + 0x14u);  // 000CB8D7 mov esi, [esp+0x14]
    c.eax = R32(c.esi + 0x18u);  // 000CB8DB mov eax, [esi+0x18]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 000CB8DE sub eax, 0x00
    Push(c, c.edi);  // 000CB8E1 push edi
    if (ua != ub) {  // 000CB8E2 jz 0x000CB8FB
        c.eax = c.eax - 1u;  // 000CB8E4 dec eax
        if (c.eax != 0) {  // 000CB8E5 jz 0x000CB8F1
            c.edi = Pop(c);  // 000CB8E7 pop edi
            c.esi = Pop(c);  // 000CB8E8 pop esi
            c.eax = 0x8u;  // 000CB8E9 mov eax, 0x08
            c.ebx = Pop(c);  // 000CB8EE pop ebx
            c.ecx = Pop(c);  // 000CB8EF pop ecx
            return Ret(c);  // 000CB8F0 ret
        }
        c.edx = R32(c.esi + 0x4u);  // 000CB8F1 mov edx, [esi+0x04]
        c.ecx = R32(c.esi + 0x14u);  // 000CB8F4 mov ecx, [esi+0x14]
        c.eax = 0u;  // 000CB8F7 xor eax, eax
        goto loc_000CB92D;  // 000CB8F9 jmp 0x000CB92D
    }
    c.edx = R32(c.esi);  // 000CB8FB mov edx, [esi]
    c.eax = c.esp + 0x18u;  // 000CB8FD lea eax, [esp+0x18]
    Push(c, c.eax);  // 000CB901 push eax
    c.ecx = c.esp + 0x10u;  // 000CB902 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 000CB906 push ecx
    Push(c, c.edx);  // 000CB907 push edx
    Push(c, c.esi);  // 000CB908 push esi
    Push(c, c.ebx);  // 000CB909 push ebx
    CallAt(c, 0x000CB780, 0x000CB90F);  // 000CB90A call 0x000CB780
    c.esp = c.esp + 0x14u;  // 000CB90F add esp, 0x14
    if (c.eax == 0xFFFFFFFFu) {  // 000CB915 jnz 0x000CB921
        c.edi = Pop(c);  // 000CB917 pop edi
        c.esi = Pop(c);  // 000CB918 pop esi
        c.eax = 0x3u;  // 000CB919 mov eax, 0x03
        c.ebx = Pop(c);  // 000CB91E pop ebx
        c.ecx = Pop(c);  // 000CB91F pop ecx
        return Ret(c);  // 000CB920 ret
    }
    c.ecx = R32(c.esp + 0x18u);  // 000CB921 mov ecx, [esp+0x18]
    if (c.ecx == 0) goto loc_000CB973;  // 000CB927 jz 0x000CB973
    c.edx = R32(c.esp + 0xCu);  // 000CB929 mov edx, [esp+0x0C]
loc_000CB92D:
    ua = c.eax;
    W32(c.ebx + 0x44u, c.eax);  // 000CB92F mov [ebx+0x44], eax
    W32(c.ebx + 0x18u, c.edx);  // 000CB932 mov [ebx+0x18], edx
    W32(c.ebx + 0x20u, c.ecx);  // 000CB935 mov [ebx+0x20], ecx
    if (ua != 0) {  // 000CB938 jz 0x000CB942
        c.eax = R32(c.ebx + 0x14u);  // 000CB93A mov eax, [ebx+0x14]
        c.eax = R32(c.eax + 0x10u);  // 000CB93D mov eax, [eax+0x10]
        goto loc_000CB945;  // 000CB940 jmp 0x000CB945
    }
    c.eax = R32(c.esi + 0x10u);  // 000CB942 mov eax, [esi+0x10]
loc_000CB945:
    c.edi = R32(c.ebx + 0x10u);  // 000CB945 mov edi, [ebx+0x10]
    Push(c, c.ecx);  // 000CB948 push ecx
    c.ecx = R32(c.esi + 0x18u);  // 000CB949 mov ecx, [esi+0x18]
    Push(c, c.eax);  // 000CB94C push eax
    Push(c, c.edx);  // 000CB94D push edx
    c.edx = R32(c.esi + 0x8u);  // 000CB94E mov edx, [esi+0x08]
    Push(c, c.ecx);  // 000CB951 push ecx
    Push(c, c.edx);  // 000CB952 push edx
    Push(c, c.ebx);  // 000CB953 push ebx
    CallAt(c, R32(c.edi), 0x000CB956);  // 000CB954 call [edi]
    c.esp = c.esp + 0x18u;  // 000CB956 add esp, 0x18
    if (c.eax != 0) goto loc_000CB98D;  // 000CB95B jnz 0x000CB98D
    c.edi = c.ebx + 0x24u;  // 000CB95D lea edi, [ebx+0x24]
    c.ecx = 0x7u;  // 000CB960 mov ecx, 0x07
    x86_rep_movs(c, kernel::g_base, 4);  // 000CB965 rep movsd
    c.edi = Pop(c);  // 000CB967 pop edi
    c.esi = Pop(c);  // 000CB968 pop esi
    W32(c.ebx + 0x40u, 0x1u);  // 000CB969 mov dword ptr [ebx+0x40], 0x01
    c.ebx = Pop(c);  // 000CB970 pop ebx
    c.ecx = Pop(c);  // 000CB971 pop ecx
    return Ret(c);  // 000CB972 ret
loc_000CB973:
    c.edi = c.ebx + 0x24u;  // 000CB973 lea edi, [ebx+0x24]
    c.ecx = 0x7u;  // 000CB976 mov ecx, 0x07
    W32(c.ebx + 0x1Cu, 0x0u);  // 000CB97B mov dword ptr [ebx+0x1C], 0x00
    x86_rep_movs(c, kernel::g_base, 4);  // 000CB982 rep movsd
    W32(c.ebx + 0x40u, 0x2u);  // 000CB984 mov dword ptr [ebx+0x40], 0x02
    c.eax = 0u;  // 000CB98B xor eax, eax
loc_000CB98D:
    c.edi = Pop(c);  // 000CB98D pop edi
    c.esi = Pop(c);  // 000CB98E pop esi
    c.ebx = Pop(c);  // 000CB98F pop ebx
    c.ecx = Pop(c);  // 000CB990 pop ecx
    return Ret(c);  // 000CB991 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000C9530) { decomp::exact::Func_000C9530(ctx); }
DECOMP_FUNC(000C9910) { decomp::exact::File_ShutdownDevices(ctx); }
DECOMP_FUNC(000C9980) { decomp::exact::File_SetDevicePriority(ctx); }
DECOMP_FUNC(000C9AA0) { decomp::exact::File_Open(ctx); }
DECOMP_FUNC(000C9D80) { decomp::exact::File_OpenMode7(ctx); }
DECOMP_FUNC(000C9DF0) { decomp::exact::File_SetRequestPriority(ctx); }
DECOMP_FUNC(000C9F70) { decomp::exact::File_QueueRead(ctx); }
DECOMP_FUNC(000CA0E0) { decomp::exact::File_AbortRequest(ctx); }
DECOMP_FUNC(000CA150) { decomp::exact::Func_000CA150(ctx); }
DECOMP_FUNC(000CA380) { decomp::exact::File_StartDeviceRequest(ctx); }
DECOMP_FUNC(000CA690) { decomp::exact::File_PumpRequests(ctx); }
DECOMP_FUNC(000CA910) { decomp::exact::File_GetNativeHandle(ctx); }
DECOMP_FUNC(000CAC90) { decomp::exact::File_Close(ctx); }
DECOMP_FUNC(000CAE40) { decomp::exact::File_GetSizeByName(ctx); }
DECOMP_FUNC(000CAF20) { decomp::exact::File_QueueRequestAlt(ctx); }
DECOMP_FUNC(000CAF80) { decomp::exact::File_QueueRequestMaybeAlt(ctx); }
DECOMP_FUNC(000CAFF0) { decomp::exact::File_ReadAt(ctx); }
DECOMP_FUNC(000CB060) { decomp::exact::File_ReadAtAlt(ctx); }
DECOMP_FUNC(000CB780) { decomp::exact::FileDevice_AlignTransfer(ctx); }
DECOMP_FUNC(000CB8D0) { decomp::exact::FileDevice_IssueIo(ctx); }
