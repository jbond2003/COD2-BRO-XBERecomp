// ui / fe_main, agent 2 round 54: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// UIPicture_LoadMesh (00332390): (a stream) a menu picture made of triangles: points, colours and corners read, pairs of triangles joined to quads (Panel_TrianglePairToQuad), a UIQuad built for each, the texture set and the bounds taken
void UIPicture_LoadMesh(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00332390 push ebp
    c.ebp = c.esp;  // 00332391 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00332393 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x154u;  // 00332396 sub esp, 0x154
    W32(c.esp + 0x40u, c.ecx);  // 0033239C mov [esp+0x40], ecx
    c.ecx = 0u;  // 003323A0 xor ecx, ecx
    Push(c, c.ebx);  // 003323A2 push ebx
    c.ebx = R32(c.ebp + 0x10u);  // 003323A3 mov ebx, [ebp+0x10]
    c.eax = R32(c.ebx);  // 003323A6 mov eax, [ebx]
    Push(c, c.esi);  // 003323A8 push esi
    c.esi = R32(c.ebp + 0xCu);  // 003323A9 mov esi, [ebp+0x0C]
    SetHigh8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 + 0x1u)));  // 003323AC mov ch, byte ptr [eax+esi*1+0x01]
    Push(c, c.edi);  // 003323B0 push edi
    c.edi = R32(c.ebp + 0x8u);  // 003323B1 mov edi, [ebp+0x08]
    c.eax = c.eax + 0x2u;  // 003323B4 add eax, 0x02
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 - 0x2u)));  // 003323B7 mov cl, byte ptr [eax+esi*1-0x02]
    W32(c.ebx, c.eax);  // 003323BB mov [ebx], eax
    c.eax = c.eax + 0x2u;  // 003323BD add eax, 0x02
    c.ecx = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 003323C0 movsx ecx, cx
    c.ecx = c.ecx << 4u;  // 003323C3 shl ecx, 0x04
    c.ecx = c.ecx + c.edi;  // 003323C6 add ecx, edi
    W32(c.esp + 0x48u, c.ecx);  // 003323C8 mov [esp+0x48], ecx
    c.ecx = 0u;  // 003323CC xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 - 0x1u)));  // 003323CE mov ch, byte ptr [eax+esi*1-0x01]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 - 0x2u)));  // 003323D2 mov cl, byte ptr [eax+esi*1-0x02]
    W32(c.ebx, c.eax);  // 003323D6 mov [ebx], eax
    c.edi = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 003323D8 movsx edi, cx
    c.eax = c.edi + c.edi * 2;  // 003323DB lea eax, [edi+edi*2]
    c.eax = c.eax << 2u;  // 003323DE shl eax, 0x02
    Push(c, c.eax);  // 003323E1 push eax
    W32(c.esp + 0x28u, c.edi);  // 003323E2 mov [esp+0x28], edi
    W32(c.esp + 0x24u, c.eax);  // 003323E6 mov [esp+0x24], eax
    CallAt(c, 0x00042C30, 0x003323EF);  // 003323EA call 0x00042C30
    c.esp = c.esp + 0x4u;  // 003323EF add esp, 0x04
    if (c.eax == 0) goto loc_0033242A;  // 003323F4 jz 0x0033242A
    c.edx = c.edi - 0x1u;  // 003323F6 lea edx, [edi-0x01]
    if (int32_t(c.edx) < 0) goto loc_00332424;  // 003323FB jl 0x00332424
    LoadSS(c, 0, R32(0x922EB8u));  // 003323FD movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.eax + 0x8u;  // 00332405 lea ecx, [eax+0x08]
    c.edx = c.edx + 1u;  // 00332408 inc edx
    c.esp = c.esp;  // 00332409 lea esp, [esp]
loc_00332410:
    W32(c.ecx - 0x8u, c.xmm[0].u[0]);  // 00332410 movss [ecx-0x08], xmm0
    W32(c.ecx - 0x4u, c.xmm[0].u[0]);  // 00332415 movss [ecx-0x04], xmm0
    W32(c.ecx, c.xmm[0].u[0]);  // 0033241A movss [ecx], xmm0
    c.ecx = c.ecx + 0xCu;  // 0033241E add ecx, 0x0C
    c.edx = c.edx - 1u;  // 00332421 dec edx
    if (c.edx != 0) goto loc_00332410;  // 00332422 jnz 0x00332410
loc_00332424:
    W32(c.esp + 0x2Cu, c.eax);  // 00332424 mov [esp+0x2C], eax
    goto loc_00332432;  // 00332428 jmp 0x00332432
loc_0033242A:
    W32(c.esp + 0x2Cu, 0x0u);  // 0033242A mov dword ptr [esp+0x2C], 0x00
loc_00332432:
    c.eax = c.edi * 4;  // 00332432 lea eax, [edi*4]
    Push(c, c.eax);  // 00332439 push eax
    CallAt(c, 0x00042C30, 0x0033243F);  // 0033243A call 0x00042C30
    c.edx = c.eax;  // 0033243F mov edx, eax
    c.esp = c.esp + 0x4u;  // 00332441 add esp, 0x04
    if (c.edx != 0) {  // 00332446 jz 0x00332462
        c.eax = c.edi - 0x1u;  // 00332448 lea eax, [edi-0x01]
        if (int32_t(c.eax) >= 0) {  // 0033244D jl 0x0033245C
            c.ecx = c.eax + 0x1u;  // 0033244F lea ecx, [eax+0x01]
            c.eax = 0u;  // 00332452 xor eax, eax
            c.edi = c.edx;  // 00332454 mov edi, edx
            x86_rep_stos(c, kernel::g_base, 4);  // 00332456 rep stosd
            c.edi = R32(c.esp + 0x24u);  // 00332458 mov edi, [esp+0x24]
        }
        W32(c.esp + 0x28u, c.edx);  // 0033245C mov [esp+0x28], edx
        goto loc_0033246A;  // 00332460 jmp 0x0033246A
    }
    W32(c.esp + 0x28u, 0x0u);  // 00332462 mov dword ptr [esp+0x28], 0x00
loc_0033246A:
    c.ecx = R32(c.esp + 0x20u);  // 0033246A mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 0033246E push ecx
    CallAt(c, 0x00042C30, 0x00332474);  // 0033246F call 0x00042C30
    c.esp = c.esp + 0x4u;  // 00332474 add esp, 0x04
    if (c.eax == 0) goto loc_003324AC;  // 00332479 jz 0x003324AC
    c.edx = c.edi - 0x1u;  // 0033247B lea edx, [edi-0x01]
    if (int32_t(c.edx) < 0) goto loc_003324A4;  // 00332480 jl 0x003324A4
    LoadSS(c, 0, R32(0x922EB8u));  // 00332482 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.eax + 0x8u;  // 0033248A lea ecx, [eax+0x08]
    c.edx = c.edx + 1u;  // 0033248D inc edx
    c.edi = c.edi;  // 0033248E mov edi, edi
loc_00332490:
    W32(c.ecx - 0x8u, c.xmm[0].u[0]);  // 00332490 movss [ecx-0x08], xmm0
    W32(c.ecx - 0x4u, c.xmm[0].u[0]);  // 00332495 movss [ecx-0x04], xmm0
    W32(c.ecx, c.xmm[0].u[0]);  // 0033249A movss [ecx], xmm0
    c.ecx = c.ecx + 0xCu;  // 0033249E add ecx, 0x0C
    c.edx = c.edx - 1u;  // 003324A1 dec edx
    if (c.edx != 0) goto loc_00332490;  // 003324A2 jnz 0x00332490
loc_003324A4:
    c.ecx = c.eax;  // 003324A4 mov ecx, eax
    W32(c.esp + 0x30u, c.ecx);  // 003324A6 mov [esp+0x30], ecx
    goto loc_003324B8;  // 003324AA jmp 0x003324B8
loc_003324AC:
    W32(c.esp + 0x30u, 0x0u);  // 003324AC mov dword ptr [esp+0x30], 0x00
    c.ecx = R32(c.esp + 0x30u);  // 003324B4 mov ecx, [esp+0x30]
loc_003324B8:
    if (int32_t(c.edi) <= 0) goto loc_003325C3;  // 003324BA jle 0x003325C3
    c.eax = R32(c.esp + 0x2Cu);  // 003324C0 mov eax, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 003324C4 mov edx, [esp+0x28]
    c.eax = c.eax - c.ecx;  // 003324C8 sub eax, ecx
    W32(c.esp + 0x10u, c.ecx);  // 003324CA mov [esp+0x10], ecx
    W32(c.esp + 0x18u, c.edx);  // 003324CE mov [esp+0x18], edx
    W32(c.esp + 0x24u, c.eax);  // 003324D2 mov [esp+0x24], eax
    W32(c.esp + 0x1Cu, c.edi);  // 003324D6 mov [esp+0x1C], edi
    goto loc_003324E0;  // 003324DA jmp 0x003324E0
loc_003324DC:
    c.eax = R32(c.esp + 0x24u);  // 003324DC mov eax, [esp+0x24]
loc_003324E0:
    c.ecx = R32(c.esp + 0x10u);  // 003324E0 mov ecx, [esp+0x10]
    c.edi = c.eax + c.ecx * 1;  // 003324E4 lea edi, [eax+ecx*1]
    c.ecx = c.ebx;  // 003324E7 mov ecx, ebx
    c.eax = c.esi;  // 003324E9 mov eax, esi
    CallAt(c, 0x00316480, 0x003324F0);  // 003324EB call 0x00316480
    c.eax = R32(c.ebx);  // 003324F0 mov eax, [ebx]
    SetLow8(c.edx, uint32_t(R8(c.eax + c.esi * 1 + 0x2u)));  // 003324F2 mov dl, byte ptr [eax+esi*1+0x02]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 + 0x1u)));  // 003324F6 mov cl, byte ptr [eax+esi*1+0x01]
    c.edi = R32(c.esp + 0x18u);  // 003324FA mov edi, [esp+0x18]
    W8(c.esp + 0x15u, uint8_t((c.ecx & 0xFF)));  // 003324FE mov byte ptr [esp+0x15], cl
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 + 0x3u)));  // 00332502 mov cl, byte ptr [eax+esi*1+0x03]
    W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 00332506 mov byte ptr [esp+0x14], dl
    SetLow8(c.edx, uint32_t(R8(c.eax + c.esi * 1)));  // 0033250A mov dl, byte ptr [eax+esi*1]
    c.eax = c.eax + 0x4u;  // 0033250D add eax, 0x04
    W8(c.esp + 0x17u, uint8_t((c.ecx & 0xFF)));  // 00332510 mov byte ptr [esp+0x17], cl
    W32(c.ebx, c.eax);  // 00332514 mov [ebx], eax
    c.eax = R32(c.esp + 0x48u);  // 00332516 mov eax, [esp+0x48]
    W8(c.esp + 0x16u, uint8_t((c.edx & 0xFF)));  // 0033251A mov byte ptr [esp+0x16], dl
    c.edx = R32(c.esp + 0x14u);  // 0033251E mov edx, [esp+0x14]
    W32(c.edi, c.edx);  // 00332522 mov [edi], edx
    c.ecx = R32(c.eax + 0x8u);  // 00332524 mov ecx, [eax+0x08]
    Push(c, c.ecx);  // 00332527 push ecx
    Push(c, c.edx);  // 00332528 push edx
    c.ecx = c.esp + 0x124u;  // 00332529 lea ecx, [esp+0x124]
    CallAt(c, 0x00316E20, 0x00332535);  // 00332530 call 0x00316E20
    c.eax = R32(c.eax);  // 00332535 mov eax, [eax]
    W32(c.edi, c.eax);  // 00332537 mov [edi], eax
    c.eax = R32(c.ebx);  // 00332539 mov eax, [ebx]
    c.edx = uint32_t(R8(c.eax + c.esi * 1 + 0x1u));  // 0033253B movzx edx, byte ptr [eax+esi*1+0x01]
    c.ecx = 0u;  // 00332540 xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 + 0x3u)));  // 00332542 mov ch, byte ptr [eax+esi*1+0x03]
    c.eax = c.eax + 0x4u;  // 00332546 add eax, 0x04
    c.edi = c.edi + 0x4u;  // 00332549 add edi, 0x04
    c.esp = c.esp + 0x8u;  // 0033254C add esp, 0x08
    W32(c.esp + 0x18u, c.edi);  // 0033254F mov [esp+0x18], edi
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 - 0x2u)));  // 00332553 mov cl, byte ptr [eax+esi*1-0x02]
    c.ecx = c.ecx << 8u;  // 00332557 shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 0033255A or ecx, edx
    c.edx = uint32_t(R8(c.eax + c.esi * 1 - 0x4u));  // 0033255C movzx edx, byte ptr [eax+esi*1-0x04]
    W32(c.ebx, c.eax);  // 00332561 mov [ebx], eax
    c.eax = R32(c.esp + 0x10u);  // 00332563 mov eax, [esp+0x10]
    c.ecx = c.ecx << 8u;  // 00332567 shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 0033256A or ecx, edx
    W32(c.esp + 0x20u, c.ecx);  // 0033256C mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00332570 movss xmm0, dword ptr [esp+0x20]
    W32(c.eax, c.xmm[0].u[0]);  // 00332576 movss [eax], xmm0
    c.eax = R32(c.ebx);  // 0033257A mov eax, [ebx]
    c.edx = uint32_t(R8(c.eax + c.esi * 1 + 0x1u));  // 0033257C movzx edx, byte ptr [eax+esi*1+0x01]
    c.ecx = 0u;  // 00332581 xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 + 0x3u)));  // 00332583 mov ch, byte ptr [eax+esi*1+0x03]
    c.eax = c.eax + 0x4u;  // 00332587 add eax, 0x04
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 - 0x2u)));  // 0033258A mov cl, byte ptr [eax+esi*1-0x02]
    c.ecx = c.ecx << 8u;  // 0033258E shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 00332591 or ecx, edx
    c.edx = uint32_t(R8(c.eax + c.esi * 1 - 0x4u));  // 00332593 movzx edx, byte ptr [eax+esi*1-0x04]
    c.ecx = c.ecx << 8u;  // 00332598 shl ecx, 0x08
    W32(c.ebx, c.eax);  // 0033259B mov [ebx], eax
    c.eax = R32(c.esp + 0x10u);  // 0033259D mov eax, [esp+0x10]
    c.ecx = c.ecx | c.edx;  // 003325A1 or ecx, edx
    W32(c.esp + 0x44u, c.ecx);  // 003325A3 mov [esp+0x44], ecx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 003325A7 movss xmm0, dword ptr [esp+0x44]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 003325AD movss [eax+0x04], xmm0
    c.eax = c.eax + 0xCu;  // 003325B2 add eax, 0x0C
    W32(c.esp + 0x10u, c.eax);  // 003325B5 mov [esp+0x10], eax
    W32(c.esp + 0x1Cu, R32(c.esp + 0x1Cu) - 1u);  // 003325B9 dec [esp+0x1C]
    if (R32(c.esp + 0x1Cu) != 0) goto loc_003324DC;  // 003325BD jnz 0x003324DC
loc_003325C3:
    c.edx = R32(c.ebx);  // 003325C3 mov edx, [ebx]
    c.edx = c.edx + 0x2u;  // 003325C5 add edx, 0x02
    c.eax = c.edx;  // 003325C8 mov eax, edx
    c.ecx = 0u;  // 003325CA xor ecx, ecx
    W32(c.ebx, c.edx);  // 003325CC mov [ebx], edx
    SetHigh8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 + 0x1u)));  // 003325CE mov ch, byte ptr [eax+esi*1+0x01]
    c.eax = c.eax + 0x2u;  // 003325D2 add eax, 0x02
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.esi * 1 - 0x2u)));  // 003325D5 mov cl, byte ptr [eax+esi*1-0x02]
    W32(c.ebx, c.eax);  // 003325D9 mov [ebx], eax
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 003325DB movsx eax, cx
    W32(c.esp + 0x18u, c.eax);  // 003325DE mov [esp+0x18], eax
    c.eax = c.eax + c.eax;  // 003325E2 add eax, eax
    Push(c, c.eax);  // 003325E4 push eax
    CallAt(c, 0x00042C30, 0x003325EA);  // 003325E5 call 0x00042C30
    W32(c.esp + 0x18u, c.eax);  // 003325EA mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x1Cu);  // 003325EE mov eax, [esp+0x1C]
    c.ecx = 0u;  // 003325F2 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 003325F4 add esp, 0x04
    c.edi = 0u;  // 003325F7 xor edi, edi
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_00332621;  // 003325FB jle 0x00332621
    c.ecx = c.ecx;  // 003325FD lea ecx, [ecx]
loc_00332600:
    c.ecx = R32(c.ebx);  // 00332600 mov ecx, [ebx]
    c.edx = 0u;  // 00332602 xor edx, edx
    SetHigh8(c.edx, uint32_t(R8(c.ecx + c.esi * 1 + 0x1u)));  // 00332604 mov dh, byte ptr [ecx+esi*1+0x01]
    c.ecx = c.ecx + 0x2u;  // 00332608 add ecx, 0x02
    c.edi = c.edi + 1u;  // 0033260B inc edi
    ua = c.edi; ub = c.eax;
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.esi * 1 - 0x2u)));  // 0033260E mov dl, byte ptr [ecx+esi*1-0x02]
    W32(c.ebx, c.ecx);  // 00332612 mov [ebx], ecx
    c.ecx = R32(c.esp + 0x14u);  // 00332614 mov ecx, [esp+0x14]
    W16(c.ecx + c.edi * 2 - 0x2u, uint16_t((c.edx & 0xFFFF)));  // 00332618 mov word ptr [ecx+edi*2-0x02], dx
    if (int32_t(ua) < int32_t(ub)) goto loc_00332600;  // 0033261D jl 0x00332600
    c.ecx = 0u;  // 0033261F xor ecx, ecx
loc_00332621:
    LoadSS(c, 0, R32(0x922EB8u));  // 00332621 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.ebp + 0x14u);  // 00332629 mov esi, [ebp+0x14]
    c.eax = 0x55555556u;  // 0033262C mov eax, 0x55555556
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(R32(c.esp + 0x18u)); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 00332631 imul [esp+0x18]
    W32(c.esp + 0x34u, c.ecx);  // 00332635 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.ecx);  // 00332639 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.ecx);  // 0033263D mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.ecx);  // 00332641 mov [esp+0x40], ecx
    c.eax = c.edx;  // 00332645 mov eax, edx
    c.eax = c.eax >> 31u;  // 00332647 shr eax, 0x1F
    c.ecx = 0x10u;  // 0033264A mov ecx, 0x10
    c.edi = c.esp + 0x120u;  // 0033264F lea edi, [esp+0x120]
    c.eax = c.eax + c.edx;  // 00332656 add eax, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 00332658 rep movsd
    c.edi = 0u;  // 0033265A xor edi, edi
    ua = c.eax;
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 0033265E movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 00332667 movss [esp+0xA4], xmm0
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 00332670 movss [esp+0xA8], xmm0
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 00332679 movss [esp+0xAC], xmm0
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 00332682 movss [esp+0xB0], xmm0
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 0033268B movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 00332694 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0033269D movss [esp+0xBC], xmm0
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 003326A6 movss [esp+0xC0], xmm0
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 003326AF movss [esp+0xC4], xmm0
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 003326B8 movss [esp+0xC8], xmm0
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 003326C1 movss [esp+0xCC], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 003326CA movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 003326D0 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 003326D6 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 003326DC movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 003326E2 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 003326E8 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 003326EE movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 003326F4 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 003326FA movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00332700 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00332706 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0033270C movss [esp+0x7C], xmm0
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 00332712 movss [esp+0xEC], xmm0
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 0033271B movss [esp+0xF0], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 00332724 movss [esp+0xF4], xmm0
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 0033272D movss [esp+0xF8], xmm0
    W32(c.esp + 0xFCu, c.xmm[0].u[0]);  // 00332736 movss [esp+0xFC], xmm0
    W32(c.esp + 0x100u, c.xmm[0].u[0]);  // 0033273F movss [esp+0x100], xmm0
    W32(c.esp + 0x104u, c.xmm[0].u[0]);  // 00332748 movss [esp+0x104], xmm0
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 00332751 movss [esp+0x108], xmm0
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 0033275A movss [esp+0x10C], xmm0
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 00332763 movss [esp+0x110], xmm0
    W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 0033276C movss [esp+0x114], xmm0
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 00332775 movss [esp+0x118], xmm0
    c.xmm[0] = X86Xmm{};  // 0033277E xorps xmm0, xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00332781 movss [esp+0x24], xmm0
    W32(c.esp + 0x44u, c.eax);  // 00332787 mov [esp+0x44], eax
    W32(c.esp + 0x1Cu, c.edi);  // 0033278B mov [esp+0x1C], edi
    if (int32_t(ua) <= 0) goto loc_00332A5F;  // 0033278F jle 0x00332A5F
    c.ebx = R32(c.esp + 0x14u);  // 00332795 mov ebx, [esp+0x14]
    c.esi = 0x1u;  // 00332799 mov esi, 0x01
    W32(c.esp + 0x18u, c.esi);  // 0033279E mov [esp+0x18], esi
    W32(c.esp + 0x10u, c.ebx);  // 003327A2 mov [esp+0x10], ebx
    goto loc_003327B0;  // 003327A6 jmp 0x003327B0
loc_003327A8:
    c.ebx = R32(c.esp + 0x10u);  // 003327A8 mov ebx, [esp+0x10]
    c.esp = c.esp;  // 003327AC lea esp, [esp]
loc_003327B0:
    if (int32_t(c.esi) >= int32_t(c.eax)) goto loc_003327E2;  // 003327B2 jnl 0x003327E2
    c.eax = R32(c.esp + 0x14u);  // 003327B4 mov eax, [esp+0x14]
    c.edx = c.esp + 0x80u;  // 003327B8 lea edx, [esp+0x80]
    Push(c, c.edx);  // 003327BF push edx
    Push(c, c.esi);  // 003327C0 push esi
    Push(c, c.eax);  // 003327C1 push eax
    CallAt(c, 0x003101D0, 0x003327C7);  // 003327C2 call 0x003101D0
    c.esp = c.esp + 0xCu;  // 003327C7 add esp, 0x0C
    if (c.eax != 0x2u) goto loc_003327E2;  // 003327CD jnz 0x003327E2
    c.edi = c.edi + 1u;  // 003327CF inc edi
    c.esi = c.esi + 1u;  // 003327D0 inc esi
    c.ebx = c.ebx + 0x6u;  // 003327D1 add ebx, 0x06
    W32(c.esp + 0x1Cu, c.edi);  // 003327D4 mov [esp+0x1C], edi
    W32(c.esp + 0x18u, c.esi);  // 003327D8 mov [esp+0x18], esi
    W32(c.esp + 0x10u, c.ebx);  // 003327DC mov [esp+0x10], ebx
    goto loc_00332809;  // 003327E0 jmp 0x00332809
loc_003327E2:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x4u)))));  // 003327E2 movsx eax, word ptr [ebx+0x04]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx)))));  // 003327E6 movsx ecx, word ptr [ebx]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x2u)))));  // 003327E9 movsx edx, word ptr [ebx+0x02]
    W32(c.esp + 0x80u, c.ecx);  // 003327ED mov [esp+0x80], ecx
    W32(c.esp + 0x84u, c.edx);  // 003327F4 mov [esp+0x84], edx
    W32(c.esp + 0x88u, c.eax);  // 003327FB mov [esp+0x88], eax
    W32(c.esp + 0x8Cu, c.eax);  // 00332802 mov [esp+0x8C], eax
loc_00332809:
    c.eax = 0u;  // 00332809 xor eax, eax
    c.edx = 0u;  // 0033280B xor edx, edx
    c.ecx = c.ecx;  // 0033280D lea ecx, [ecx]
loc_00332810:
    c.ecx = R32(c.esp + c.edx * 1 + 0x80u);  // 00332810 mov ecx, [esp+edx*1+0x80]
    c.esi = R32(c.esp + 0x2Cu);  // 00332817 mov esi, [esp+0x2C]
    { uint32_t ea = (uint32_t)(c.esp + 0x140u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0033281B movaps xmm2, [esp+0x140]
    c.edi = R32(c.esp + 0x30u);  // 00332823 mov edi, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x130u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00332827 movaps xmm3, [esp+0x130]
    c.ecx = c.ecx + c.ecx * 2;  // 0033282F lea ecx, [ecx+ecx*2]
    LoadSS(c, 1, R32(c.esi + c.ecx * 4 + 0x8u));  // 00332832 movss xmm1, dword ptr [esi+ecx*4+0x08]
    LoadSS(c, 0, R32(c.esi + c.ecx * 4));  // 00332838 movss xmm0, dword ptr [esi+ecx*4]
    c.ecx = c.esi + c.ecx * 4;  // 0033283D lea ecx, [esi+ecx*4]
    c.esi = R32(c.ecx);  // 00332840 mov esi, [ecx]
    W32(c.esp + 0xD8u, c.xmm[1].u[0]);  // 00332842 movss [esp+0xD8], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 0033284B movss xmm1, dword ptr [ecx+0x04]
    W32(c.esp + 0xD4u, c.xmm[1].u[0]);  // 00332850 movss [esp+0xD4], xmm1
    W32(c.esp + c.eax * 1 + 0x50u, c.esi);  // 00332859 mov [esp+eax*1+0x50], esi
    c.esi = R32(c.ecx + 0x4u);  // 0033285D mov esi, [ecx+0x04]
    c.ecx = R32(c.esp + c.edx * 1 + 0x80u);  // 00332860 mov ecx, [esp+edx*1+0x80]
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 00332867 movss [esp+0xDC], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 00332870 movss [esp+0xD0], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00332879 movaps xmm0, [esp+0xD0]
    c.xmm[1] = c.xmm[0];  // 00332881 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00332884 shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00332888 mulps xmm2, xmm1
    W32(c.esp + c.eax * 1 + 0x54u, c.esi);  // 0033288B mov [esp+eax*1+0x54], esi
    c.xmm[1] = c.xmm[0];  // 0033288F movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00332892 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00332896 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00332899 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0033289C shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 003328A0 movaps xmm0, [esp+0x120]
    c.esi = c.ecx + c.ecx * 2;  // 003328A8 lea esi, [ecx+ecx*2]
    c.esi = c.edi + c.esi * 4;  // 003328AB lea esi, [edi+esi*4]
    c.ebx = R32(c.esi);  // 003328AE mov ebx, [esi]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 003328B0 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x150u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 003328B3 movaps xmm1, [esp+0x150]
    c.edi = c.esp + c.eax * 1 + 0xECu;  // 003328BB lea edi, [esp+eax*1+0xEC]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 003328C2 addps xmm1, xmm0
    W32(c.edi, c.ebx);  // 003328C5 mov [edi], ebx
    c.ebx = R32(c.esi + 0x4u);  // 003328C7 mov ebx, [esi+0x04]
    c.esi = R32(c.esi + 0x8u);  // 003328CA mov esi, [esi+0x08]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 003328CD addps xmm1, xmm3
    W32(c.edi + 0x4u, c.ebx);  // 003328D0 mov [edi+0x04], ebx
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 003328D3 addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 003328D6 movaps [esp+0x90], xmm1
    LoadSS(c, 0, R32(c.esp + 0x90u));  // 003328DE movss xmm0, dword ptr [esp+0x90]
    W32(c.esp + c.eax * 1 + 0xA0u, c.xmm[0].u[0]);  // 003328E7 movss [esp+eax*1+0xA0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x94u));  // 003328F0 movss xmm0, dword ptr [esp+0x94]
    W32(c.edi + 0x8u, c.esi);  // 003328F9 mov [edi+0x08], esi
    c.esi = R32(c.esp + 0x28u);  // 003328FC mov esi, [esp+0x28]
    c.ecx = R32(c.esi + c.ecx * 4);  // 00332900 mov ecx, [esi+ecx*4]
    W32(c.esp + c.eax * 1 + 0xA4u, c.xmm[0].u[0]);  // 00332903 movss [esp+eax*1+0xA4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x98u));  // 0033290C movss xmm0, dword ptr [esp+0x98]
    W32(c.esp + c.edx * 1 + 0x34u, c.ecx);  // 00332915 mov [esp+edx*1+0x34], ecx
    c.eax = c.eax + 0xCu;  // 00332919 add eax, 0x0C
    c.edx = c.edx + 0x4u;  // 0033291C add edx, 0x04
    ua = c.eax; ub = 0x30u;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00332922 movss [esp+0x24], xmm0
    if (int32_t(ua) < int32_t(ub)) goto loc_00332810;  // 00332928 jl 0x00332810
    Push(c, 0xA8u);  // 0033292E push 0xA8
    CallAt(c, 0x00042C10, 0x00332938);  // 00332933 call 0x00042C10
    c.esi = c.eax;  // 00332938 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0033293A add esp, 0x04
    if (c.esi != 0) {  // 0033293F jz 0x0033299F
        LoadSS(c, 0, R32(0x922EB8u));  // 00332941 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esi + 0xCu;  // 00332949 lea eax, [esi+0x0C]
        W32(c.esi, c.xmm[0].u[0]);  // 0033294C movss [esi], xmm0
        W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00332950 movss [esi+0x04], xmm0
        W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00332955 movss [esi+0x08], xmm0
        W32(c.eax, c.xmm[0].u[0]);  // 0033295A movss [eax], xmm0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0033295E movss [eax+0x04], xmm0
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00332963 movss [eax+0x08], xmm0
        c.eax = c.eax + 0xCu;  // 00332968 add eax, 0x0C
        W32(c.eax, c.xmm[0].u[0]);  // 0033296B movss [eax], xmm0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0033296F movss [eax+0x04], xmm0
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00332974 movss [eax+0x08], xmm0
        c.eax = c.eax + 0xCu;  // 00332979 add eax, 0x0C
        c.edx = c.esi + 0x40u;  // 0033297C lea edx, [esi+0x40]
        Push(c, c.edx);  // 0033297F push edx
        W32(c.eax, c.xmm[0].u[0]);  // 00332980 movss [eax], xmm0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00332984 movss [eax+0x04], xmm0
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00332989 movss [eax+0x08], xmm0
        CallAt(c, 0x0005DDB0, 0x00332993);  // 0033298E call 0x0005DDB0
        c.esp = c.esp + 0x4u;  // 00332993 add esp, 0x04
        W8(c.esi + 0xA4u, uint8_t(0x1u));  // 00332996 mov byte ptr [esi+0xA4], 0x01
        goto loc_003329A1;  // 0033299D jmp 0x003329A1
    }
    c.esi = 0u;  // 0033299F xor esi, esi
loc_003329A1:
    c.eax = R32(c.esp + 0x98u);  // 003329A1 mov eax, [esp+0x98]
    Push(c, c.eax);  // 003329A8 push eax
    c.ecx = c.esp + 0x38u;  // 003329A9 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 003329AD push ecx
    c.edx = c.esp + 0xF4u;  // 003329AE lea edx, [esp+0xF4]
    Push(c, c.edx);  // 003329B5 push edx
    c.ecx = c.esp + 0xACu;  // 003329B6 lea ecx, [esp+0xAC]
    c.eax = c.esi;  // 003329BD mov eax, esi
    W32(c.esp + 0x2Cu, c.esi);  // 003329BF mov [esp+0x2C], esi
    CallAt(c, 0x003173E0, 0x003329C8);  // 003329C3 call 0x003173E0
    c.ecx = R32(c.esp + 0x50u);  // 003329C8 mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 003329CC mov edx, [esp+0x54]
    c.ebx = R32(c.esp + 0x4Cu);  // 003329D0 mov ebx, [esp+0x4C]
    c.eax = c.esi;  // 003329D4 mov eax, esi
    W32(c.eax, c.ecx);  // 003329D6 mov [eax], ecx
    c.ecx = R32(c.esp + 0x58u);  // 003329D8 mov ecx, [esp+0x58]
    W32(c.eax + 0x4u, c.edx);  // 003329DC mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 003329DF mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x5Cu);  // 003329E2 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 003329E6 mov ecx, [esp+0x60]
    c.edx = c.esi + 0xCu;  // 003329EA lea edx, [esi+0x0C]
    W32(c.edx, c.eax);  // 003329ED mov [edx], eax
    c.eax = R32(c.esp + 0x64u);  // 003329EF mov eax, [esp+0x64]
    W32(c.edx + 0x4u, c.ecx);  // 003329F3 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 003329F6 mov [edx+0x08], eax
    c.edx = R32(c.esp + 0x68u);  // 003329F9 mov edx, [esp+0x68]
    c.eax = R32(c.esp + 0x6Cu);  // 003329FD mov eax, [esp+0x6C]
    c.ecx = c.esi + 0x18u;  // 00332A01 lea ecx, [esi+0x18]
    W32(c.ecx, c.edx);  // 00332A04 mov [ecx], edx
    c.edx = R32(c.esp + 0x70u);  // 00332A06 mov edx, [esp+0x70]
    W32(c.ecx + 0x4u, c.eax);  // 00332A0A mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x74u);  // 00332A0D mov eax, [esp+0x74]
    c.esi = c.esi + 0x24u;  // 00332A11 add esi, 0x24
    W32(c.esi, c.eax);  // 00332A14 mov [esi], eax
    W32(c.ecx + 0x8u, c.edx);  // 00332A16 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x78u);  // 00332A19 mov ecx, [esp+0x78]
    c.edx = R32(c.esp + 0x7Cu);  // 00332A1D mov edx, [esp+0x7C]
    W32(c.esi + 0x4u, c.ecx);  // 00332A21 mov [esi+0x04], ecx
    c.eax = c.esp + 0x20u;  // 00332A24 lea eax, [esp+0x20]
    W32(c.esi + 0x8u, c.edx);  // 00332A28 mov [esi+0x08], edx
    Push(c, c.eax);  // 00332A2B push eax
    c.esi = c.ebx + 0x20u;  // 00332A2C lea esi, [ebx+0x20]
    CallAt(c, 0x000138C0, 0x00332A34);  // 00332A2F call 0x000138C0
    c.edi = R32(c.esp + 0x1Cu);  // 00332A34 mov edi, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 00332A38 mov esi, [esp+0x18]
    c.edx = R32(c.esp + 0x10u);  // 00332A3C mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x44u);  // 00332A40 mov eax, [esp+0x44]
    c.edi = c.edi + 1u;  // 00332A44 inc edi
    c.esi = c.esi + 1u;  // 00332A45 inc esi
    c.edx = c.edx + 0x6u;  // 00332A46 add edx, 0x06
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x1Cu, c.edi);  // 00332A4B mov [esp+0x1C], edi
    W32(c.esp + 0x18u, c.esi);  // 00332A4F mov [esp+0x18], esi
    W32(c.esp + 0x10u, c.edx);  // 00332A53 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_003327A8;  // 00332A57 jl 0x003327A8
    goto loc_00332A63;  // 00332A5D jmp 0x00332A63
loc_00332A5F:
    c.ebx = R32(c.esp + 0x4Cu);  // 00332A5F mov ebx, [esp+0x4C]
loc_00332A63:
    c.eax = R32(c.esp + 0x24u);  // 00332A63 mov eax, [esp+0x24]
    c.edx = R32(c.ebx);  // 00332A67 mov edx, [ebx]
    Push(c, c.eax);  // 00332A69 push eax
    c.ecx = c.ebx;  // 00332A6A mov ecx, ebx
    CallAt(c, R32(c.edx + 0x24u), 0x00332A6F);  // 00332A6C call [edx+0x24]
    c.esi = R32(c.esp + 0x48u);  // 00332A6F mov esi, [esp+0x48]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xDu)));  // 00332A73 mov al, byte ptr [esi+0x0D]
    c.edi = 0u;  // 00332A76 xor edi, edi
    if ((c.eax & 0xFF) != 0) {  // 00332A7A jz 0x00332A81
        c.edi = 0x2u;  // 00332A7C mov edi, 0x02
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xEu)));  // 00332A81 mov al, byte ptr [esi+0x0E]
    if ((c.eax & 0xFF) == 0) {  // 00332A86 jnz 0x00332A8B
        c.edi = c.edi | 0x40u;  // 00332A88 or edi, 0x40
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xFu)));  // 00332A8B mov al, byte ptr [esi+0x0F]
    if ((c.eax & 0xFF) == 0) {  // 00332A90 jnz 0x00332A98
        c.edi = c.edi | 0x80u;  // 00332A92 or edi, 0x80
    }
    c.eax = R32(c.esi);  // 00332A98 mov eax, [esi]
    if (c.eax == 0) goto loc_00332AB8;  // 00332A9C jz 0x00332AB8
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0xCu)));  // 00332A9E mov cl, byte ptr [esi+0x0C]
    if ((c.ecx & 0xFF) == 0) goto loc_00332AB8;  // 00332AA3 jz 0x00332AB8
    c.edx = R32(c.ebx);  // 00332AA5 mov edx, [ebx]
    Push(c, c.eax);  // 00332AA7 push eax
    c.ecx = c.ebx;  // 00332AA8 mov ecx, ebx
    CallAt(c, R32(c.edx + 0x68u), 0x00332AAD);  // 00332AAA call [edx+0x68]
    c.eax = R32(c.esi);  // 00332AAD mov eax, [esi]
    Push(c, c.eax);  // 00332AAF push eax
    CallAt(c, 0x00063520, 0x00332AB5);  // 00332AB0 call 0x00063520
    c.esp = c.esp + 0x4u;  // 00332AB5 add esp, 0x04
loc_00332AB8:
    if (c.edi != 0) {  // 00332ABA jz 0x00332AC4
        c.edx = R32(c.ebx);  // 00332ABC mov edx, [ebx]
        Push(c, c.edi);  // 00332ABE push edi
        c.ecx = c.ebx;  // 00332ABF mov ecx, ebx
        CallAt(c, R32(c.edx + 0x6Cu), 0x00332AC4);  // 00332AC1 call [edx+0x6C]
    }
    c.eax = R32(c.esp + 0x2Cu);  // 00332AC4 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 00332AC8 push eax
    CallAt(c, 0x000428D0, 0x00332ACE);  // 00332AC9 call 0x000428D0
    c.ecx = R32(c.esp + 0x34u);  // 00332ACE mov ecx, [esp+0x34]
    Push(c, c.ecx);  // 00332AD2 push ecx
    CallAt(c, 0x000428D0, 0x00332AD8);  // 00332AD3 call 0x000428D0
    c.edx = R32(c.esp + 0x30u);  // 00332AD8 mov edx, [esp+0x30]
    Push(c, c.edx);  // 00332ADC push edx
    CallAt(c, 0x000428D0, 0x00332AE2);  // 00332ADD call 0x000428D0
    c.eax = R32(c.esp + 0x20u);  // 00332AE2 mov eax, [esp+0x20]
    Push(c, c.eax);  // 00332AE6 push eax
    CallAt(c, 0x000428D0, 0x00332AEC);  // 00332AE7 call 0x000428D0
    c.esp = c.esp + 0x10u;  // 00332AEC add esp, 0x10
    c.ecx = c.esp + 0x34u;  // 00332AEF lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00332AF3 push ecx
    c.eax = c.ebx;  // 00332AF4 mov eax, ebx
    CallAt(c, 0x0032C200, 0x00332AFB);  // 00332AF6 call 0x0032C200
    c.edx = c.esp + 0x80u;  // 00332AFB lea edx, [esp+0x80]
    Push(c, c.edx);  // 00332B02 push edx
    c.eax = c.ebx;  // 00332B03 mov eax, ebx
    CallAt(c, 0x0032C430, 0x00332B0A);  // 00332B05 call 0x0032C430
    LoadSS(c, 0, R32(c.eax));  // 00332B0A movss xmm0, dword ptr [eax]
    LoadSS(c, 4, R32(c.esp + 0x34u));  // 00332B0E movss xmm4, dword ptr [esp+0x34]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00332B14 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 3, R32(0x83EB24u));  // 00332B19 movss xmm3, dword ptr [0x0083EB24]
    LoadSS(c, 5, R32(c.esp + 0x38u));  // 00332B21 movss xmm5, dword ptr [esp+0x38]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 00332B27 movss xmm2, dword ptr [eax+0x08]
    LoadSS(c, 6, R32(c.esp + 0x3Cu));  // 00332B2C movss xmm6, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 00332B32 subss xmm0, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 00332B36 subss xmm1, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00332B3A mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 00332B3E addss xmm0, xmm4
    c.ebx = c.ebx + 0x14u;  // 00332B42 add ebx, 0x14
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 00332B45 subss xmm2, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00332B49 mulss xmm1, xmm3
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00332B4D movss [esp+0x34], xmm0
    c.eax = R32(c.esp + 0x34u);  // 00332B53 mov eax, [esp+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[5].f[0];  // 00332B57 addss xmm1, xmm5
    W32(c.ebx, c.eax);  // 00332B5B mov [ebx], eax
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 00332B5D mulss xmm2, xmm3
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 00332B61 movss [esp+0x38], xmm1
    c.ecx = R32(c.esp + 0x38u);  // 00332B67 mov ecx, [esp+0x38]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[6].f[0];  // 00332B6B addss xmm2, xmm6
    c.edi = Pop(c);  // 00332B6F pop edi
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 00332B70 movss [esp+0x38], xmm2
    c.edx = R32(c.esp + 0x38u);  // 00332B76 mov edx, [esp+0x38]
    W32(c.ebx + 0x4u, c.ecx);  // 00332B7A mov [ebx+0x04], ecx
    c.esi = Pop(c);  // 00332B7D pop esi
    W32(c.ebx + 0x8u, c.edx);  // 00332B7E mov [ebx+0x08], edx
    c.ebx = Pop(c);  // 00332B81 pop ebx
    c.esp = c.ebp;  // 00332B82 mov esp, ebp
    c.ebp = Pop(c);  // 00332B84 pop ebp
    return Ret(c, 0x10);  // 00332B85 ret 0x10
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00332390) { decomp::UIPicture_LoadMesh(ctx); }
