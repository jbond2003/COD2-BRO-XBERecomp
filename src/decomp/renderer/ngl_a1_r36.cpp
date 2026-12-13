// renderer / ngl, agent 1 round 36: the texture manager's load and the font manager's release (each behind a jmp
// thunk whose target has no function of its own, so drafted whole), drafted by tools/decomp/draft.py and reviewed
// line by line against the game's listing (each line keeps the instruction it comes from): the same registers,
// pushes and return addresses as the game. Named from their file extensions and callees.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// nglTextureManager_Load (000254D0): (ecx the manager; the record (a 32-byte name block), ret 4) a 0x74-byte texture (Mem_AlignedAlloc, zeroed, count 1, the name block at +0x54) and its file tried by extension under the texture folder (0x9025F8): ".ifl" (nglReadFile; an animated list read by nglLoadAnimatedTextureList, skipped while one is loading, 0x902704), ".dds" and ".ddsmp" (nglReadFile, 0x80 aligned; nglLoadDDS, then the surfaces gathered and +0x2C -1; the file block kept at +0x40) and ".tga" (D3DXCreateTextureFromFileInMemory into +0x30); a texture made is added to the manager (vtable +0xC) and returned; none, the texture freed (Mem_AlignedFree, with the kept block) and the default texture (0x9026F8) returned
void nglTextureManager_Load(X86Context& c) {
    goto loc_0006B520;  // 000254D0 jmp 0x0006B520
loc_0006B520:
    c.esp = c.esp - 0x114u;  // 0006B520 sub esp, 0x114
    Push(c, c.ebx);  // 0006B526 push ebx
    Push(c, c.ebp);  // 0006B527 push ebp
    Push(c, c.esi);  // 0006B528 push esi
    Push(c, c.edi);  // 0006B529 push edi
    Push(c, 0x0u);  // 0006B52A push 0x00
    c.ebx = c.ecx;  // 0006B52C mov ebx, ecx
    Push(c, 0x4u);  // 0006B52E push 0x04
    Push(c, 0x74u);  // 0006B530 push 0x74
    W32(c.esp + 0x2Cu, c.ebx);  // 0006B532 mov [esp+0x2C], ebx
    CallAt(c, 0x00093950, 0x0006B53B);  // 0006B536 call 0x00093950
    c.ebp = c.eax;  // 0006B53B mov ebp, eax
    c.eax = 0u;  // 0006B53D xor eax, eax
    c.ecx = 0x1Du;  // 0006B53F mov ecx, 0x1D
    c.edi = c.ebp;  // 0006B544 mov edi, ebp
    x86_rep_stos(c, kernel::g_base, 4);  // 0006B546 rep stosd
    c.eax = R32(c.esp + 0x134u);  // 0006B548 mov eax, [esp+0x134]
    W32(c.ebp, 0x1u);  // 0006B54F mov dword ptr [ebp], 0x01
    c.ecx = R32(c.eax);  // 0006B556 mov ecx, [eax]
    W32(c.ebp + 0x54u, c.ecx);  // 0006B558 mov [ebp+0x54], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0006B55B mov ecx, [eax+0x04]
    c.edx = c.eax + 0x4u;  // 0006B55E lea edx, [eax+0x04]
    W32(c.ebp + 0x58u, c.ecx);  // 0006B561 mov [ebp+0x58], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0006B564 mov ecx, [eax+0x08]
    W32(c.ebp + 0x5Cu, c.ecx);  // 0006B567 mov [ebp+0x5C], ecx
    c.ecx = R32(c.eax + 0xCu);  // 0006B56A mov ecx, [eax+0x0C]
    W32(c.ebp + 0x60u, c.ecx);  // 0006B56D mov [ebp+0x60], ecx
    c.ecx = R32(c.eax + 0x10u);  // 0006B570 mov ecx, [eax+0x10]
    W32(c.ebp + 0x64u, c.ecx);  // 0006B573 mov [ebp+0x64], ecx
    c.ecx = R32(c.eax + 0x14u);  // 0006B576 mov ecx, [eax+0x14]
    W32(c.ebp + 0x68u, c.ecx);  // 0006B579 mov [ebp+0x68], ecx
    c.ecx = R32(c.eax + 0x18u);  // 0006B57C mov ecx, [eax+0x18]
    W32(c.ebp + 0x6Cu, c.ecx);  // 0006B57F mov [ebp+0x6C], ecx
    c.eax = R32(c.eax + 0x1Cu);  // 0006B582 mov eax, [eax+0x1C]
    c.esp = c.esp + 0xCu;  // 0006B585 add esp, 0x0C
    W32(c.ebp + 0x70u, c.eax);  // 0006B588 mov [ebp+0x70], eax
    c.eax = 0u;  // 0006B58B xor eax, eax
    c.ecx = c.ecx;  // 0006B58D lea ecx, [ecx]
loc_0006B590:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9025F8u)));  // 0006B590 mov cl, byte ptr [eax+0x9025F8]
    W8(c.esp + c.eax * 1 + 0x24u, uint8_t((c.ecx & 0xFF)));  // 0006B596 mov byte ptr [esp+eax*1+0x24], cl
    c.eax = c.eax + 1u;  // 0006B59A inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0006B590;  // 0006B59D jnz 0x0006B590
    c.eax = c.edx;  // 0006B59F mov eax, edx
loc_0006B5A1:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0006B5A1 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0006B5A3 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0006B5A1;  // 0006B5A6 jnz 0x0006B5A1
    c.edi = c.esp + 0x24u;  // 0006B5A8 lea edi, [esp+0x24]
    c.eax = c.eax - c.edx;  // 0006B5AC sub eax, edx
    c.edi = c.edi - 1u;  // 0006B5AE dec edi
loc_0006B5B0:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 0006B5B0 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 0006B5B3 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_0006B5B0;  // 0006B5B6 jnz 0x0006B5B0
    c.ecx = c.eax;  // 0006B5B8 mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 0006B5BA shr ecx, 0x02
    c.esi = c.edx;  // 0006B5BD mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 0006B5BF rep movsd
    c.ecx = c.eax;  // 0006B5C1 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 0006B5C3 and ecx, 0x03
    c.eax = c.esp + 0x24u;  // 0006B5C6 lea eax, [esp+0x24]
    x86_rep_movs(c, kernel::g_base, 1);  // 0006B5CA rep movsb
    c.edx = c.eax + 0x1u;  // 0006B5CC lea edx, [eax+0x01]
loc_0006B5D0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0006B5D0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0006B5D2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0006B5D0;  // 0006B5D5 jnz 0x0006B5D0
    c.eax = c.eax - c.edx;  // 0006B5D7 sub eax, edx
    c.edx = R32(0x83870Cu);  // 0006B5D9 mov edx, [0x0083870C]
    c.esi = c.esp + c.eax * 1 + 0x24u;  // 0006B5DF lea esi, [esp+eax*1+0x24]
    SetLow8(c.eax, uint32_t(R8(0x838710u)));  // 0006B5E3 mov al, byte ptr [0x00838710]
    W8(c.esp + 0x13u, uint8_t((c.ecx & 0xFF)));  // 0006B5E8 mov byte ptr [esp+0x13], cl
    c.ecx = c.esi;  // 0006B5EC mov ecx, esi
    W32(c.ecx, c.edx);  // 0006B5EE mov [ecx], edx
    W8(c.ecx + 0x4u, uint8_t((c.eax & 0xFF)));  // 0006B5F0 mov byte ptr [ecx+0x04], al
    SetLow8(c.eax, uint32_t(R8(0x902704u)));  // 0006B5F3 mov al, byte ptr [0x00902704]
    if ((c.eax & 0xFF) != 0) goto loc_0006B66D;  // 0006B5FA jnz 0x0006B66D
    Push(c, 0x0u);  // 0006B5FC push 0x00
    Push(c, 0x4u);  // 0006B5FE push 0x04
    c.ecx = c.esp + 0x1Cu;  // 0006B600 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0006B604 push ecx
    c.edx = c.esp + 0x30u;  // 0006B605 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0006B609 push edx
    CallAt(c, 0x00093A50, 0x0006B60F);  // 0006B60A call 0x00093A50
    c.esp = c.esp + 0x10u;  // 0006B60F add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_0006B66D;  // 0006B614 jz 0x0006B66D
    c.eax = R32(c.esp + 0x18u);  // 0006B616 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 0006B61A mov ecx, [esp+0x14]
    Push(c, c.eax);  // 0006B61E push eax
    Push(c, c.ecx);  // 0006B61F push ecx
    Push(c, c.ebp);  // 0006B620 push ebp
    CallAt(c, 0x00063650, 0x0006B626);  // 0006B621 call 0x00063650
    c.edx = c.esp + 0x20u;  // 0006B626 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0006B62A push edx
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0006B62B mov bl, al
    CallAt(c, 0x00093B90, 0x0006B632);  // 0006B62D call 0x00093B90
    c.esp = c.esp + 0x10u;  // 0006B632 add esp, 0x10
loc_0006B635:
    if ((c.ebx & 0xFF) != 0) goto loc_0006B7C1;  // 0006B637 jnz 0x0006B7C1
loc_0006B63D:
    Push(c, c.ebp);  // 0006B63D push ebp
    CallAt(c, 0x000939B0, 0x0006B643);  // 0006B63E call 0x000939B0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x17u)));  // 0006B643 mov al, byte ptr [esp+0x17]
    c.esp = c.esp + 0x4u;  // 0006B647 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 0006B64C jz 0x0006B65B
        c.eax = c.esp + 0x14u;  // 0006B64E lea eax, [esp+0x14]
        Push(c, c.eax);  // 0006B652 push eax
        CallAt(c, 0x00093B90, 0x0006B658);  // 0006B653 call 0x00093B90
        c.esp = c.esp + 0x4u;  // 0006B658 add esp, 0x04
    }
    c.eax = R32(0x9026F8u);  // 0006B65B mov eax, [0x009026F8]
    c.edi = Pop(c);  // 0006B660 pop edi
    c.esi = Pop(c);  // 0006B661 pop esi
    c.ebp = Pop(c);  // 0006B662 pop ebp
    c.ebx = Pop(c);  // 0006B663 pop ebx
    c.esp = c.esp + 0x114u;  // 0006B664 add esp, 0x114
    return Ret(c, 0x4);  // 0006B66A ret 0x04
loc_0006B66D:
    c.ecx = R32(0x838704u);  // 0006B66D mov ecx, [0x00838704]
    SetLow8(c.edx, uint32_t(R8(0x838708u)));  // 0006B673 mov dl, byte ptr [0x00838708]
    c.eax = c.esi;  // 0006B679 mov eax, esi
    W32(c.eax, c.ecx);  // 0006B67B mov [eax], ecx
    Push(c, 0x30000u);  // 0006B67D push 0x30000
    W8(c.eax + 0x4u, uint8_t((c.edx & 0xFF)));  // 0006B682 mov byte ptr [eax+0x04], dl
    Push(c, 0x80u);  // 0006B685 push 0x80
    c.eax = c.esp + 0x1Cu;  // 0006B68A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0006B68E push eax
    c.ecx = c.esp + 0x30u;  // 0006B68F lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0006B693 push ecx
    CallAt(c, 0x00093A50, 0x0006B699);  // 0006B694 call 0x00093A50
    c.esp = c.esp + 0x10u;  // 0006B699 add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_0006B6E7;  // 0006B69E jz 0x0006B6E7
    c.edx = R32(c.esp + 0x14u);  // 0006B6A0 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0006B6A4 push edx
    Push(c, c.ebp);  // 0006B6A5 push ebp
    CallAt(c, 0x0006B070, 0x0006B6AB);  // 0006B6A6 call 0x0006B070
    c.esp = c.esp + 0x8u;  // 0006B6AB add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0006B6B0 jnz 0x0006B6B6
        SetLow8(c.ebx, 0u);  // 0006B6B2 xor bl, bl
        goto loc_0006B6C6;  // 0006B6B4 jmp 0x0006B6C6
    }
    c.ecx = c.ebp;  // 0006B6B6 mov ecx, ebp
    CallAt(c, 0x0006A340, 0x0006B6BD);  // 0006B6B8 call 0x0006A340
    W32(c.ebp + 0x2Cu, 0xFFFFFFFFu);  // 0006B6BD mov dword ptr [ebp+0x2C], 0xFFFFFFFF
    SetLow8(c.ebx, 0x1u);  // 0006B6C4 mov bl, 0x01
loc_0006B6C6:
    c.ecx = R32(c.esp + 0x14u);  // 0006B6C6 mov ecx, [esp+0x14]
    c.eax = c.ebp + 0x40u;  // 0006B6CA lea eax, [ebp+0x40]
    W32(c.eax, c.ecx);  // 0006B6CD mov [eax], ecx
    c.edx = R32(c.esp + 0x18u);  // 0006B6CF mov edx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 0006B6D3 mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x1Cu);  // 0006B6D6 mov ecx, [esp+0x1C]
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0006B6DA mov byte ptr [esp+0x13], 0x01
    W32(c.eax + 0x8u, c.ecx);  // 0006B6DF mov [eax+0x08], ecx
    goto loc_0006B635;  // 0006B6E2 jmp 0x0006B635
loc_0006B6E7:
    c.eax = R32(0x8386FCu);  // 0006B6E7 mov eax, [0x008386FC]
    SetLow16(c.ecx, uint32_t(R16(0x838700u)));  // 0006B6EC mov cx, word ptr [0x00838700]
    c.edx = c.esi;  // 0006B6F3 mov edx, esi
    W32(c.edx, c.eax);  // 0006B6F5 mov [edx], eax
    SetLow8(c.eax, uint32_t(R8(0x838702u)));  // 0006B6F7 mov al, byte ptr [0x00838702]
    W16(c.edx + 0x4u, uint16_t((c.ecx & 0xFFFF)));  // 0006B6FC mov word ptr [edx+0x04], cx
    Push(c, 0x30000u);  // 0006B700 push 0x30000
    Push(c, 0x80u);  // 0006B705 push 0x80
    c.ecx = c.esp + 0x1Cu;  // 0006B70A lea ecx, [esp+0x1C]
    W8(c.edx + 0x6u, uint8_t((c.eax & 0xFF)));  // 0006B70E mov byte ptr [edx+0x06], al
    Push(c, c.ecx);  // 0006B711 push ecx
    c.edx = c.esp + 0x30u;  // 0006B712 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0006B716 push edx
    CallAt(c, 0x00093A50, 0x0006B71C);  // 0006B717 call 0x00093A50
    c.esp = c.esp + 0x10u;  // 0006B71C add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_0006B76A;  // 0006B721 jz 0x0006B76A
    c.eax = R32(c.esp + 0x14u);  // 0006B723 mov eax, [esp+0x14]
    Push(c, c.eax);  // 0006B727 push eax
    Push(c, c.ebp);  // 0006B728 push ebp
    CallAt(c, 0x0006B070, 0x0006B72E);  // 0006B729 call 0x0006B070
    c.esp = c.esp + 0x8u;  // 0006B72E add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0006B733 jnz 0x0006B739
        SetLow8(c.ebx, 0u);  // 0006B735 xor bl, bl
        goto loc_0006B749;  // 0006B737 jmp 0x0006B749
    }
    c.ecx = c.ebp;  // 0006B739 mov ecx, ebp
    CallAt(c, 0x0006A340, 0x0006B740);  // 0006B73B call 0x0006A340
    W32(c.ebp + 0x2Cu, 0xFFFFFFFFu);  // 0006B740 mov dword ptr [ebp+0x2C], 0xFFFFFFFF
    SetLow8(c.ebx, 0x1u);  // 0006B747 mov bl, 0x01
loc_0006B749:
    c.edx = R32(c.esp + 0x14u);  // 0006B749 mov edx, [esp+0x14]
    c.ecx = c.ebp + 0x40u;  // 0006B74D lea ecx, [ebp+0x40]
    W32(c.ecx, c.edx);  // 0006B750 mov [ecx], edx
    c.eax = R32(c.esp + 0x18u);  // 0006B752 mov eax, [esp+0x18]
    W32(c.ecx + 0x4u, c.eax);  // 0006B756 mov [ecx+0x04], eax
    c.edx = R32(c.esp + 0x1Cu);  // 0006B759 mov edx, [esp+0x1C]
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0006B75D mov byte ptr [esp+0x13], 0x01
    W32(c.ecx + 0x8u, c.edx);  // 0006B762 mov [ecx+0x08], edx
    goto loc_0006B635;  // 0006B765 jmp 0x0006B635
loc_0006B76A:
    c.eax = R32(0x82DC0Cu);  // 0006B76A mov eax, [0x0082DC0C]
    SetLow8(c.ecx, uint32_t(R8(0x82DC10u)));  // 0006B76F mov cl, byte ptr [0x0082DC10]
    Push(c, 0x0u);  // 0006B775 push 0x00
    W32(c.esi, c.eax);  // 0006B777 mov [esi], eax
    Push(c, 0x4u);  // 0006B779 push 0x04
    c.edx = c.esp + 0x1Cu;  // 0006B77B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0006B77F push edx
    c.eax = c.esp + 0x30u;  // 0006B780 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0006B784 push eax
    W8(c.esi + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0006B785 mov byte ptr [esi+0x04], cl
    CallAt(c, 0x00093A50, 0x0006B78D);  // 0006B788 call 0x00093A50
    c.esp = c.esp + 0x10u;  // 0006B78D add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_0006B63D;  // 0006B792 jz 0x0006B63D
    c.edx = R32(c.esp + 0x18u);  // 0006B798 mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x14u);  // 0006B79C mov eax, [esp+0x14]
    c.ecx = c.ebp + 0x30u;  // 0006B7A0 lea ecx, [ebp+0x30]
    Push(c, c.ecx);  // 0006B7A3 push ecx
    c.ecx = R32(0x902874u);  // 0006B7A4 mov ecx, [0x00902874]
    Push(c, c.edx);  // 0006B7AA push edx
    Push(c, c.eax);  // 0006B7AB push eax
    Push(c, c.ecx);  // 0006B7AC push ecx
    CallAt(c, 0x003ACBBC, 0x0006B7B2);  // 0006B7AD call 0x003ACBBC
    c.edx = c.esp + 0x14u;  // 0006B7B2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0006B7B6 push edx
    CallAt(c, 0x00093B90, 0x0006B7BC);  // 0006B7B7 call 0x00093B90
    c.esp = c.esp + 0x4u;  // 0006B7BC add esp, 0x04
    goto loc_0006B7C5;  // 0006B7BF jmp 0x0006B7C5
loc_0006B7C1:
    c.ebx = R32(c.esp + 0x20u);  // 0006B7C1 mov ebx, [esp+0x20]
loc_0006B7C5:
    c.edx = R32(c.ebx);  // 0006B7C5 mov edx, [ebx]
    Push(c, c.ebp);  // 0006B7C7 push ebp
    c.ecx = c.ebx;  // 0006B7C8 mov ecx, ebx
    CallAt(c, R32(c.edx + 0xCu), 0x0006B7CD);  // 0006B7CA call [edx+0x0C]
    c.edi = Pop(c);  // 0006B7CD pop edi
    c.esi = Pop(c);  // 0006B7CE pop esi
    c.eax = c.ebp;  // 0006B7CF mov eax, ebp
    c.ebp = Pop(c);  // 0006B7D1 pop ebp
    c.ebx = Pop(c);  // 0006B7D2 pop ebx
    c.esp = c.esp + 0x114u;  // 0006B7D3 add esp, 0x114
    return Ret(c, 0x4);  // 0006B7D9 ret 0x04
}

// nglFontManager_Release (000666C0): (ecx the manager; the font, mode, ret 0xC) a font with +0x50 set kept (1) unless the mode is set; mode 0: its count (+0x20) lowered and kept while above 0; else removed from the manager (vtable +0x10) when registered (+4), its texture released (nglReleaseTexture, +0x24), its two blocks (+0x4C, +0x28) and the font freed (Mem_AlignedFree); returns -1 when +0x50 was set, else 0
void nglFontManager_Release(X86Context& c) {
    uint32_t ua = 0;
    goto loc_000666C0;
loc_00065970:
    Push(c, c.esi);  // 00065970 push esi
    c.esi = R32(c.esp + 0x8u);  // 00065971 mov esi, [esp+0x08]
    if (c.esi == 0) {  // 00065977 jnz 0x0006597F
        c.eax = 0u;  // 00065979 xor eax, eax
        c.esi = Pop(c);  // 0006597B pop esi
        return Ret(c, 0xC);  // 0006597C ret 0x0C
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 0006597F mov al, byte ptr [esp+0x10]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 00065985 push edi
    c.edi = uint32_t(R8(c.esi + 0x50u));  // 00065986 movzx edi, byte ptr [esi+0x50]
    if (ua != 0) goto loc_0006599A;  // 0006598A jnz 0x0006599A
    if (c.edi == 0) goto loc_0006599A;  // 0006598E jz 0x0006599A
    c.edi = Pop(c);  // 00065990 pop edi
    c.eax = 0x1u;  // 00065991 mov eax, 0x01
    c.esi = Pop(c);  // 00065996 pop esi
    return Ret(c, 0xC);  // 00065997 ret 0x0C
loc_0006599A:
    c.eax = R32(c.esp + 0x10u);  // 0006599A mov eax, [esp+0x10]
    if (c.eax == 0) {  // 000659A0 jnz 0x000659AD
        c.eax = R32(c.esi + 0x20u);  // 000659A2 mov eax, [esi+0x20]
        c.eax = c.eax - 1u;  // 000659A5 dec eax
        ua = c.eax;
        W32(c.esi + 0x20u, c.eax);  // 000659A8 mov [esi+0x20], eax
        if (int32_t(ua) > 0) goto loc_000659E4;  // 000659AB jnle 0x000659E4
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 000659AD mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) != 0) {  // 000659B2 jz 0x000659BA
        c.eax = R32(c.ecx);  // 000659B4 mov eax, [ecx]
        Push(c, c.esi);  // 000659B6 push esi
        CallAt(c, R32(c.eax + 0x10u), 0x000659BA);  // 000659B7 call [eax+0x10]
    }
    c.ecx = R32(c.esi + 0x24u);  // 000659BA mov ecx, [esi+0x24]
    Push(c, c.ecx);  // 000659BD push ecx
    CallAt(c, 0x00063630, 0x000659C3);  // 000659BE call 0x00063630
    c.edx = R32(c.esi + 0x4Cu);  // 000659C3 mov edx, [esi+0x4C]
    Push(c, c.edx);  // 000659C6 push edx
    CallAt(c, 0x000939B0, 0x000659CC);  // 000659C7 call 0x000939B0
    c.eax = R32(c.esi + 0x28u);  // 000659CC mov eax, [esi+0x28]
    Push(c, c.eax);  // 000659CF push eax
    CallAt(c, 0x000939B0, 0x000659D5);  // 000659D0 call 0x000939B0
    Push(c, c.esi);  // 000659D5 push esi
    CallAt(c, 0x000939B0, 0x000659DB);  // 000659D6 call 0x000939B0
    c.esp = c.esp + 0x10u;  // 000659DB add esp, 0x10
    c.eax = c.edi;  // 000659DE mov eax, edi
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 000659E0 neg eax; 000659E2 sbb eax, eax (the carry of neg)
loc_000659E4:
    c.edi = Pop(c);  // 000659E4 pop edi
    c.esi = Pop(c);  // 000659E5 pop esi
    return Ret(c, 0xC);  // 000659E6 ret 0x0C
loc_000666C0:
    goto loc_00065970;  // 000666C0 jmp 0x00065970
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000254D0) { decomp::nglTextureManager_Load(ctx); }
DECOMP_FUNC(000666C0) { decomp::nglFontManager_Release(ctx); }
