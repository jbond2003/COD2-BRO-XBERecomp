// script / PROLOGUE mission section, agent 1 round 42: the prologue level script's container helpers (template
// instances of its std::list, hash map and vector code), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game. List clear and node making, hash map operator[], the static hash maps the level
// makes on demand (0x921CD4-0x921D00, live count 0x921CCC), vector assign and list range insert.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// PtrVector_Assign_PROLOGUE_45C270 (0045C270): (ecx vector {data, capacity, count}, source*; ret 4) the old data freed (0x2F5E10) when set; when the source has entries: a buffer for its capacity got (0x1B6D0), the count words copied and data, count and capacity taken from the source; else all three zeroed
void PtrVector_Assign_PROLOGUE_45C270(X86Context& c) {
    Push(c, c.esi);  // 0045C270 push esi
    Push(c, c.edi);  // 0045C271 push edi
    c.edi = c.ecx;  // 0045C272 mov edi, ecx
    c.eax = R32(c.edi);  // 0045C274 mov eax, [edi]
    if (c.eax != 0) {  // 0045C278 jz 0x0045C283
        Push(c, c.eax);  // 0045C27A push eax
        CallAt(c, 0x002F5E10, 0x0045C280);  // 0045C27B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045C280 add esp, 0x04
    }
    c.esi = R32(c.esp + 0xCu);  // 0045C283 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x8u);  // 0045C287 mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_0045C2C5;  // 0045C28C jz 0x0045C2C5
    c.eax = R32(c.esi + 0x4u);  // 0045C28E mov eax, [esi+0x04]
    Push(c, c.eax);  // 0045C291 push eax
    c.ecx = c.edi;  // 0045C292 mov ecx, edi
    CallAt(c, 0x0001B6D0, 0x0045C299);  // 0045C294 call 0x0001B6D0
    c.edx = R32(c.esi + 0x8u);  // 0045C299 mov edx, [esi+0x08]
    c.ecx = 0u;  // 0045C29C xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_0045C2B2;  // 0045C2A0 jle 0x0045C2B2
loc_0045C2A2:
    c.edx = R32(c.esi);  // 0045C2A2 mov edx, [esi]
    c.edx = R32(c.edx + c.ecx * 4);  // 0045C2A4 mov edx, [edx+ecx*4]
    W32(c.eax + c.ecx * 4, c.edx);  // 0045C2A7 mov [eax+ecx*4], edx
    c.edx = R32(c.esi + 0x8u);  // 0045C2AA mov edx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0045C2AD inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0045C2A2;  // 0045C2B0 jl 0x0045C2A2
loc_0045C2B2:
    W32(c.edi, c.eax);  // 0045C2B2 mov [edi], eax
    c.eax = R32(c.esi + 0x8u);  // 0045C2B4 mov eax, [esi+0x08]
    W32(c.edi + 0x8u, c.eax);  // 0045C2B7 mov [edi+0x08], eax
    c.ecx = R32(c.esi + 0x4u);  // 0045C2BA mov ecx, [esi+0x04]
    W32(c.edi + 0x4u, c.ecx);  // 0045C2BD mov [edi+0x04], ecx
    c.edi = Pop(c);  // 0045C2C0 pop edi
    c.esi = Pop(c);  // 0045C2C1 pop esi
    return Ret(c, 0x4);  // 0045C2C2 ret 0x04
loc_0045C2C5:
    W32(c.edi, 0x0u);  // 0045C2C5 mov dword ptr [edi], 0x00
    W32(c.edi + 0x8u, 0x0u);  // 0045C2CB mov dword ptr [edi+0x08], 0x00
    W32(c.edi + 0x4u, 0x0u);  // 0045C2D2 mov dword ptr [edi+0x04], 0x00
    c.edi = Pop(c);  // 0045C2D9 pop edi
    c.esi = Pop(c);  // 0045C2DA pop esi
    return Ret(c, 0x4);  // 0045C2DB ret 0x04
}

// PtrVector_Assign_PROLOGUE_45C5B0 (0045C5B0): (ecx vector {data, capacity, count}, source*; ret 4) as 0x45C270 with the buffer from 0x45A450
void PtrVector_Assign_PROLOGUE_45C5B0(X86Context& c) {
    Push(c, c.esi);  // 0045C5B0 push esi
    Push(c, c.edi);  // 0045C5B1 push edi
    c.edi = c.ecx;  // 0045C5B2 mov edi, ecx
    c.eax = R32(c.edi);  // 0045C5B4 mov eax, [edi]
    if (c.eax != 0) {  // 0045C5B8 jz 0x0045C5C3
        Push(c, c.eax);  // 0045C5BA push eax
        CallAt(c, 0x002F5E10, 0x0045C5C0);  // 0045C5BB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045C5C0 add esp, 0x04
    }
    c.esi = R32(c.esp + 0xCu);  // 0045C5C3 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x8u);  // 0045C5C7 mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_0045C605;  // 0045C5CC jz 0x0045C605
    c.eax = R32(c.esi + 0x4u);  // 0045C5CE mov eax, [esi+0x04]
    Push(c, c.eax);  // 0045C5D1 push eax
    c.ecx = c.edi;  // 0045C5D2 mov ecx, edi
    CallAt(c, 0x0045A450, 0x0045C5D9);  // 0045C5D4 call 0x0045A450
    c.edx = R32(c.esi + 0x8u);  // 0045C5D9 mov edx, [esi+0x08]
    c.ecx = 0u;  // 0045C5DC xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_0045C5F2;  // 0045C5E0 jle 0x0045C5F2
loc_0045C5E2:
    c.edx = R32(c.esi);  // 0045C5E2 mov edx, [esi]
    c.edx = R32(c.edx + c.ecx * 4);  // 0045C5E4 mov edx, [edx+ecx*4]
    W32(c.eax + c.ecx * 4, c.edx);  // 0045C5E7 mov [eax+ecx*4], edx
    c.edx = R32(c.esi + 0x8u);  // 0045C5EA mov edx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0045C5ED inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0045C5E2;  // 0045C5F0 jl 0x0045C5E2
loc_0045C5F2:
    W32(c.edi, c.eax);  // 0045C5F2 mov [edi], eax
    c.eax = R32(c.esi + 0x8u);  // 0045C5F4 mov eax, [esi+0x08]
    W32(c.edi + 0x8u, c.eax);  // 0045C5F7 mov [edi+0x08], eax
    c.ecx = R32(c.esi + 0x4u);  // 0045C5FA mov ecx, [esi+0x04]
    W32(c.edi + 0x4u, c.ecx);  // 0045C5FD mov [edi+0x04], ecx
    c.edi = Pop(c);  // 0045C600 pop edi
    c.esi = Pop(c);  // 0045C601 pop esi
    return Ret(c, 0x4);  // 0045C602 ret 0x04
loc_0045C605:
    W32(c.edi, 0x0u);  // 0045C605 mov dword ptr [edi], 0x00
    W32(c.edi + 0x8u, 0x0u);  // 0045C60B mov dword ptr [edi+0x08], 0x00
    W32(c.edi + 0x4u, 0x0u);  // 0045C612 mov dword ptr [edi+0x04], 0x00
    c.edi = Pop(c);  // 0045C619 pop edi
    c.esi = Pop(c);  // 0045C61A pop esi
    return Ret(c, 0x4);  // 0045C61B ret 0x04
}

// PtrVector_Assign_PROLOGUE_45D530 (0045D530): (ecx vector {data, capacity, count}, source*; ret 4) as 0x45C270 with the buffer from 0x45C950
void PtrVector_Assign_PROLOGUE_45D530(X86Context& c) {
    Push(c, c.esi);  // 0045D530 push esi
    Push(c, c.edi);  // 0045D531 push edi
    c.edi = c.ecx;  // 0045D532 mov edi, ecx
    c.eax = R32(c.edi);  // 0045D534 mov eax, [edi]
    if (c.eax != 0) {  // 0045D538 jz 0x0045D543
        Push(c, c.eax);  // 0045D53A push eax
        CallAt(c, 0x002F5E10, 0x0045D540);  // 0045D53B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045D540 add esp, 0x04
    }
    c.esi = R32(c.esp + 0xCu);  // 0045D543 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x8u);  // 0045D547 mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_0045D585;  // 0045D54C jz 0x0045D585
    c.eax = R32(c.esi + 0x4u);  // 0045D54E mov eax, [esi+0x04]
    Push(c, c.eax);  // 0045D551 push eax
    c.ecx = c.edi;  // 0045D552 mov ecx, edi
    CallAt(c, 0x0045C950, 0x0045D559);  // 0045D554 call 0x0045C950
    c.edx = R32(c.esi + 0x8u);  // 0045D559 mov edx, [esi+0x08]
    c.ecx = 0u;  // 0045D55C xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_0045D572;  // 0045D560 jle 0x0045D572
loc_0045D562:
    c.edx = R32(c.esi);  // 0045D562 mov edx, [esi]
    c.edx = R32(c.edx + c.ecx * 4);  // 0045D564 mov edx, [edx+ecx*4]
    W32(c.eax + c.ecx * 4, c.edx);  // 0045D567 mov [eax+ecx*4], edx
    c.edx = R32(c.esi + 0x8u);  // 0045D56A mov edx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0045D56D inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0045D562;  // 0045D570 jl 0x0045D562
loc_0045D572:
    W32(c.edi, c.eax);  // 0045D572 mov [edi], eax
    c.eax = R32(c.esi + 0x8u);  // 0045D574 mov eax, [esi+0x08]
    W32(c.edi + 0x8u, c.eax);  // 0045D577 mov [edi+0x08], eax
    c.ecx = R32(c.esi + 0x4u);  // 0045D57A mov ecx, [esi+0x04]
    W32(c.edi + 0x4u, c.ecx);  // 0045D57D mov [edi+0x04], ecx
    c.edi = Pop(c);  // 0045D580 pop edi
    c.esi = Pop(c);  // 0045D581 pop esi
    return Ret(c, 0x4);  // 0045D582 ret 0x04
loc_0045D585:
    W32(c.edi, 0x0u);  // 0045D585 mov dword ptr [edi], 0x00
    W32(c.edi + 0x8u, 0x0u);  // 0045D58B mov dword ptr [edi+0x08], 0x00
    W32(c.edi + 0x4u, 0x0u);  // 0045D592 mov dword ptr [edi+0x04], 0x00
    c.edi = Pop(c);  // 0045D599 pop edi
    c.esi = Pop(c);  // 0045D59A pop esi
    return Ret(c, 0x4);  // 0045D59B ret 0x04
}

// std_list_Clear_PROLOGUE_45E540 (0045E540): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (BroLvl_prologue_ReleaseStringC) and the node freed (0x2F5E10), walking until the head comes round
void std_list_Clear_PROLOGUE_45E540(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0045E540 push esi
    Push(c, c.edi);  // 0045E541 push edi
    c.edi = c.ecx;  // 0045E542 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 0045E544 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 0045E547 mov esi, [eax]
    W32(c.eax, c.eax);  // 0045E549 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 0045E54B mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 0045E54E mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 0045E554 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_0045E57C;  // 0045E55B jz 0x0045E57C
    Push(c, c.ebx);  // 0045E55D push ebx
    c.edi = c.edi;  // 0045E55E mov edi, edi
loc_0045E560:
    c.ebx = R32(c.esi);  // 0045E560 mov ebx, [esi]
    c.ecx = c.esi;  // 0045E562 mov ecx, esi
    CallAt(c, 0x0045A370, 0x0045E569);  // 0045E564 call 0x0045A370
    Push(c, c.esi);  // 0045E569 push esi
    CallAt(c, 0x002F5E10, 0x0045E56F);  // 0045E56A call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 0045E56F mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 0045E572 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 0045E577 mov esi, ebx
    if (ua != ub) goto loc_0045E560;  // 0045E579 jnz 0x0045E560
    c.ebx = Pop(c);  // 0045E57B pop ebx
loc_0045E57C:
    c.edi = Pop(c);  // 0045E57C pop edi
    c.esi = Pop(c);  // 0045E57D pop esi
    return Ret(c);  // 0045E57E ret
}

// std_list_Clear_PROLOGUE_45F110 (0045F110): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (0x45E4F0) and the node freed (0x2F5E10), walking until the head comes round
void std_list_Clear_PROLOGUE_45F110(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0045F110 push esi
    Push(c, c.edi);  // 0045F111 push edi
    c.edi = c.ecx;  // 0045F112 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 0045F114 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 0045F117 mov esi, [eax]
    W32(c.eax, c.eax);  // 0045F119 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 0045F11B mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 0045F11E mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 0045F124 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_0045F14C;  // 0045F12B jz 0x0045F14C
    Push(c, c.ebx);  // 0045F12D push ebx
    c.edi = c.edi;  // 0045F12E mov edi, edi
loc_0045F130:
    c.ebx = R32(c.esi);  // 0045F130 mov ebx, [esi]
    c.ecx = c.esi;  // 0045F132 mov ecx, esi
    CallAt(c, 0x0045E4F0, 0x0045F139);  // 0045F134 call 0x0045E4F0
    Push(c, c.esi);  // 0045F139 push esi
    CallAt(c, 0x002F5E10, 0x0045F13F);  // 0045F13A call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 0045F13F mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 0045F142 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 0045F147 mov esi, ebx
    if (ua != ub) goto loc_0045F130;  // 0045F149 jnz 0x0045F130
    c.ebx = Pop(c);  // 0045F14B pop ebx
loc_0045F14C:
    c.edi = Pop(c);  // 0045F14C pop edi
    c.esi = Pop(c);  // 0045F14D pop esi
    return Ret(c);  // 0045F14E ret
}

// std_list_Clear_PROLOGUE_45F3A0 (0045F3A0): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (BroLvl_prologue_FreeDataC) and the node freed (0x2F5E10), walking until the head comes round
void std_list_Clear_PROLOGUE_45F3A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0045F3A0 push esi
    Push(c, c.edi);  // 0045F3A1 push edi
    c.edi = c.ecx;  // 0045F3A2 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 0045F3A4 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 0045F3A7 mov esi, [eax]
    W32(c.eax, c.eax);  // 0045F3A9 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 0045F3AB mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 0045F3AE mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 0045F3B4 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_0045F3DC;  // 0045F3BB jz 0x0045F3DC
    Push(c, c.ebx);  // 0045F3BD push ebx
    c.edi = c.edi;  // 0045F3BE mov edi, edi
loc_0045F3C0:
    c.ebx = R32(c.esi);  // 0045F3C0 mov ebx, [esi]
    c.ecx = c.esi;  // 0045F3C2 mov ecx, esi
    CallAt(c, 0x0045E770, 0x0045F3C9);  // 0045F3C4 call 0x0045E770
    Push(c, c.esi);  // 0045F3C9 push esi
    CallAt(c, 0x002F5E10, 0x0045F3CF);  // 0045F3CA call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 0045F3CF mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 0045F3D2 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 0045F3D7 mov esi, ebx
    if (ua != ub) goto loc_0045F3C0;  // 0045F3D9 jnz 0x0045F3C0
    c.ebx = Pop(c);  // 0045F3DB pop ebx
loc_0045F3DC:
    c.edi = Pop(c);  // 0045F3DC pop edi
    c.esi = Pop(c);  // 0045F3DD pop esi
    return Ret(c);  // 0045F3DE ret
}

// std_list_InsertRange_PROLOGUE_45F490 (0045F490): (ecx list, where, first, last, ?; ret 0x10) each node from first up to last: a new node holding its value (+8) linked before where (BroLvl_prologue_NewPairNode), the size raised (std_list_IncSize_PROLOGUE) and the links fixed, in an SEH try frame
void std_list_InsertRange_PROLOGUE_45F490(X86Context& c) {
    Push(c, c.ebp);  // 0045F490 push ebp
    c.ebp = c.esp;  // 0045F491 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0045F493 push 0xFFFFFFFF
    Push(c, 0x33E4F0u);  // 0045F495 push 0x33E4F0
    c.eax = R32(c.fs_base);  // 0045F49A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045F4A0 push eax
    W32(c.fs_base, c.esp);  // 0045F4A1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0045F4A8 sub esp, 0x0C
    Push(c, c.ebx);  // 0045F4AB push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0045F4AC mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0045F4AF push esi
    c.esi = R32(c.ebp + 0xCu);  // 0045F4B0 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0045F4B3 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0045F4B4 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 0045F4B7 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 0045F4BA mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0045F4BD mov dword ptr [ebp-0x04], 0x00
loc_0045F4C4:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 0045F4C7 jz 0x0045F523
        c.ecx = R32(c.ebp - 0x14u);  // 0045F4C9 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 0045F4CC lea eax, [esi+0x08]
        Push(c, c.eax);  // 0045F4CF push eax
        c.eax = R32(c.ebx + 0x4u);  // 0045F4D0 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0045F4D3 push eax
        Push(c, c.ebx);  // 0045F4D4 push ebx
        CallAt(c, 0x0045CAA0, 0x0045F4DA);  // 0045F4D5 call 0x0045CAA0
        c.ecx = R32(c.ebp - 0x14u);  // 0045F4DA mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 0045F4DD push 0x01
        c.edi = c.eax;  // 0045F4DF mov edi, eax
        CallAt(c, 0x0045EAD0, 0x0045F4E6);  // 0045F4E1 call 0x0045EAD0
        W32(c.ebx + 0x4u, c.edi);  // 0045F4E6 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 0045F4E9 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 0045F4EC mov [ecx], edi
        c.esi = R32(c.esi);  // 0045F4EE mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 0045F4F0 mov [ebp+0x0C], esi
        goto loc_0045F4C4;  // 0045F4F3 jmp 0x0045F4C4
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0045F523 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045F526 pop edi
    c.esi = Pop(c);  // 0045F527 pop esi
    W32(c.fs_base, c.ecx);  // 0045F528 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045F52F pop ebx
    c.esp = c.ebp;  // 0045F530 mov esp, ebp
    c.ebp = Pop(c);  // 0045F532 pop ebp
    return Ret(c, 0x10);  // 0045F533 ret 0x10
}

// std_list_InsertRange_PROLOGUE_45F540 (0045F540): (ecx list, where, first, last, ?; ret 0x10) as 0x45F490 with the node maker 0x45EA30 and std_list_IncSize_PROLOGUE_3
void std_list_InsertRange_PROLOGUE_45F540(X86Context& c) {
    Push(c, c.ebp);  // 0045F540 push ebp
    c.ebp = c.esp;  // 0045F541 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0045F543 push 0xFFFFFFFF
    Push(c, 0x33E500u);  // 0045F545 push 0x33E500
    c.eax = R32(c.fs_base);  // 0045F54A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045F550 push eax
    W32(c.fs_base, c.esp);  // 0045F551 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0045F558 sub esp, 0x0C
    Push(c, c.ebx);  // 0045F55B push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0045F55C mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0045F55F push esi
    c.esi = R32(c.ebp + 0xCu);  // 0045F560 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0045F563 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0045F564 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 0045F567 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 0045F56A mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0045F56D mov dword ptr [ebp-0x04], 0x00
loc_0045F574:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 0045F577 jz 0x0045F5D3
        c.ecx = R32(c.ebp - 0x14u);  // 0045F579 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 0045F57C lea eax, [esi+0x08]
        Push(c, c.eax);  // 0045F57F push eax
        c.eax = R32(c.ebx + 0x4u);  // 0045F580 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0045F583 push eax
        Push(c, c.ebx);  // 0045F584 push ebx
        CallAt(c, 0x0045EA30, 0x0045F58A);  // 0045F585 call 0x0045EA30
        c.ecx = R32(c.ebp - 0x14u);  // 0045F58A mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 0045F58D push 0x01
        c.edi = c.eax;  // 0045F58F mov edi, eax
        CallAt(c, 0x0045EFB0, 0x0045F596);  // 0045F591 call 0x0045EFB0
        W32(c.ebx + 0x4u, c.edi);  // 0045F596 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 0045F599 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 0045F59C mov [ecx], edi
        c.esi = R32(c.esi);  // 0045F59E mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 0045F5A0 mov [ebp+0x0C], esi
        goto loc_0045F574;  // 0045F5A3 jmp 0x0045F574
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0045F5D3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045F5D6 pop edi
    c.esi = Pop(c);  // 0045F5D7 pop esi
    W32(c.fs_base, c.ecx);  // 0045F5D8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045F5DF pop ebx
    c.esp = c.ebp;  // 0045F5E0 mov esp, ebp
    c.ebp = Pop(c);  // 0045F5E2 pop ebp
    return Ret(c, 0x10);  // 0045F5E3 ret 0x10
}

// HashMapArray_Free_PROLOGUE_460370 (00460370): (ecx object, array at +4, count at +0xC) when the array is set: each 0x28-byte hash map in it destroyed (HashMap_Dtor_PROLOGUE), then the array freed (0x2F5E10)
void HashMapArray_Free_PROLOGUE_460370(X86Context& c) {
    Push(c, c.ebx);  // 00460370 push ebx
    c.ebx = c.ecx;  // 00460371 mov ebx, ecx
    Push(c, c.esi);  // 00460373 push esi
    c.esi = R32(c.ebx + 0x4u);  // 00460374 mov esi, [ebx+0x04]
    if (c.esi == 0) goto loc_004603AB;  // 00460379 jz 0x004603AB
    c.eax = R32(c.ebx + 0xCu);  // 0046037B mov eax, [ebx+0x0C]
    c.eax = c.eax + c.eax * 4;  // 0046037E lea eax, [eax+eax*4]
    Push(c, c.edi);  // 00460381 push edi
    c.edi = c.esi + c.eax * 8;  // 00460382 lea edi, [esi+eax*8]
    if (c.esi == c.edi) goto loc_0046039E;  // 00460387 jz 0x0046039E
    c.esp = c.esp;  // 00460389 lea esp, [esp]
loc_00460390:
    c.ecx = c.esi;  // 00460390 mov ecx, esi
    CallAt(c, 0x0045EBE0, 0x00460397);  // 00460392 call 0x0045EBE0
    c.esi = c.esi + 0x28u;  // 00460397 add esi, 0x28
    if (c.esi != c.edi) goto loc_00460390;  // 0046039C jnz 0x00460390
loc_0046039E:
    c.ecx = R32(c.ebx + 0x4u);  // 0046039E mov ecx, [ebx+0x04]
    Push(c, c.ecx);  // 004603A1 push ecx
    CallAt(c, 0x002F5E10, 0x004603A7);  // 004603A2 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004603A7 add esp, 0x04
    c.edi = Pop(c);  // 004603AA pop edi
loc_004603AB:
    c.esi = Pop(c);  // 004603AB pop esi
    c.ebx = Pop(c);  // 004603AC pop ebx
    return Ret(c);  // 004603AD ret
}

// HashMapArray_Free_PROLOGUE_4610E0 (004610E0): (ecx object, array at +4, count at +0xC) when the array is set: each 0x28-byte hash map in it destroyed (HashMap_Dtor_PROLOGUE_2), then the array freed (0x2F5E10)
void HashMapArray_Free_PROLOGUE_4610E0(X86Context& c) {
    Push(c, c.ebx);  // 004610E0 push ebx
    c.ebx = c.ecx;  // 004610E1 mov ebx, ecx
    Push(c, c.esi);  // 004610E3 push esi
    c.esi = R32(c.ebx + 0x4u);  // 004610E4 mov esi, [ebx+0x04]
    if (c.esi == 0) goto loc_0046111B;  // 004610E9 jz 0x0046111B
    c.eax = R32(c.ebx + 0xCu);  // 004610EB mov eax, [ebx+0x0C]
    c.eax = c.eax + c.eax * 4;  // 004610EE lea eax, [eax+eax*4]
    Push(c, c.edi);  // 004610F1 push edi
    c.edi = c.esi + c.eax * 8;  // 004610F2 lea edi, [esi+eax*8]
    if (c.esi == c.edi) goto loc_0046110E;  // 004610F7 jz 0x0046110E
    c.esp = c.esp;  // 004610F9 lea esp, [esp]
loc_00461100:
    c.ecx = c.esi;  // 00461100 mov ecx, esi
    CallAt(c, 0x0045EC50, 0x00461107);  // 00461102 call 0x0045EC50
    c.esi = c.esi + 0x28u;  // 00461107 add esi, 0x28
    if (c.esi != c.edi) goto loc_00461100;  // 0046110C jnz 0x00461100
loc_0046110E:
    c.ecx = R32(c.ebx + 0x4u);  // 0046110E mov ecx, [ebx+0x04]
    Push(c, c.ecx);  // 00461111 push ecx
    CallAt(c, 0x002F5E10, 0x00461117);  // 00461112 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00461117 add esp, 0x04
    c.edi = Pop(c);  // 0046111A pop edi
loc_0046111B:
    c.esi = Pop(c);  // 0046111B pop esi
    c.ebx = Pop(c);  // 0046111C pop ebx
    return Ret(c);  // 0046111D ret
}

// StringMap_Index_PROLOGUE_461120 (00461120): (ecx map, key*; ret 4) operator[] of a key-to-script-string map: the key looked up (0x45E6D0); when the node found is the end (+8), a pair of the key and an empty string (0x11D5D0, copied with 0x11D5E0) inserted (HashMap_Insert_PROLOGUE) and both strings released (0x11D640); returns the address of the node's value (node+0xC)
void StringMap_Index_PROLOGUE_461120(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00461120 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00461126 push 0xFFFFFFFF
    Push(c, 0x33E870u);  // 00461128 push 0x33E870
    Push(c, c.eax);  // 0046112D push eax
    W32(c.fs_base, c.esp);  // 0046112E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00461135 sub esp, 0x10
    Push(c, c.esi);  // 00461138 push esi
    Push(c, c.edi);  // 00461139 push edi
    c.edi = R32(c.esp + 0x28u);  // 0046113A mov edi, [esp+0x28]
    Push(c, c.edi);  // 0046113E push edi
    c.eax = c.esp + 0x2Cu;  // 0046113F lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00461143 push eax
    c.esi = c.ecx;  // 00461144 mov esi, ecx
    CallAt(c, 0x0045E6D0, 0x0046114B);  // 00461146 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 0046114B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x28u);  // 0046114E mov ecx, [esp+0x28]
    if (c.ecx == c.eax) {  // 00461154 jnz 0x004611C6
        Push(c, 0x0u);  // 00461156 push 0x00
        c.ecx = c.esp + 0x2Cu;  // 00461158 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011D5D0, 0x00461161);  // 0046115C call 0x0011D5D0
        c.ecx = R32(c.edi);  // 00461161 mov ecx, [edi]
        W32(c.esp + 0x8u, c.ecx);  // 00461163 mov [esp+0x08], ecx
        Push(c, c.eax);  // 00461167 push eax
        c.ecx = c.esp + 0x10u;  // 00461168 lea ecx, [esp+0x10]
        W32(c.esp + 0x24u, 0x0u);  // 0046116C mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x0011D5E0, 0x00461179);  // 00461174 call 0x0011D5E0
        c.edx = c.esp + 0x8u;  // 00461179 lea edx, [esp+0x08]
        Push(c, c.edx);  // 0046117D push edx
        c.eax = c.esp + 0x14u;  // 0046117E lea eax, [esp+0x14]
        Push(c, c.eax);  // 00461182 push eax
        c.ecx = c.esi;  // 00461183 mov ecx, esi
        W8(c.esp + 0x28u, uint8_t(0x1u));  // 00461185 mov byte ptr [esp+0x28], 0x01
        CallAt(c, 0x00460400, 0x0046118F);  // 0046118A call 0x00460400
        c.esi = R32(c.eax);  // 0046118F mov esi, [eax]
        c.ecx = c.esp + 0xCu;  // 00461191 lea ecx, [esp+0x0C]
        W8(c.esp + 0x20u, uint8_t(0x0u));  // 00461195 mov byte ptr [esp+0x20], 0x00
        CallAt(c, 0x0011D640, 0x0046119F);  // 0046119A call 0x0011D640
        c.ecx = c.esp + 0x28u;  // 0046119F lea ecx, [esp+0x28]
        W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004611A3 mov dword ptr [esp+0x20], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004611B0);  // 004611AB call 0x0011D640
        c.edi = Pop(c);  // 004611B0 pop edi
        c.eax = c.esi + 0xCu;  // 004611B1 lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 004611B4 pop esi
        c.ecx = R32(c.esp + 0x10u);  // 004611B5 mov ecx, [esp+0x10]
        W32(c.fs_base, c.ecx);  // 004611B9 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x1Cu;  // 004611C0 add esp, 0x1C
        return Ret(c, 0x4);  // 004611C3 ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 004611C6 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x18u);  // 004611C9 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 004611CD pop edi
    c.esi = Pop(c);  // 004611CE pop esi
    W32(c.fs_base, c.ecx);  // 004611CF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004611D6 add esp, 0x1C
    return Ret(c, 0x4);  // 004611D9 ret 0x04
}

// StringMap_Index_PROLOGUE_461230 (00461230): (ecx map, key*; ret 4) as 0x461120 with the lookup 0x45E450 and the insert 0x460650
void StringMap_Index_PROLOGUE_461230(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00461230 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00461236 push 0xFFFFFFFF
    Push(c, 0x33E890u);  // 00461238 push 0x33E890
    Push(c, c.eax);  // 0046123D push eax
    W32(c.fs_base, c.esp);  // 0046123E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00461245 sub esp, 0x10
    Push(c, c.esi);  // 00461248 push esi
    Push(c, c.edi);  // 00461249 push edi
    c.edi = R32(c.esp + 0x28u);  // 0046124A mov edi, [esp+0x28]
    Push(c, c.edi);  // 0046124E push edi
    c.eax = c.esp + 0x2Cu;  // 0046124F lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00461253 push eax
    c.esi = c.ecx;  // 00461254 mov esi, ecx
    CallAt(c, 0x0045E450, 0x0046125B);  // 00461256 call 0x0045E450
    c.eax = R32(c.esi + 0x8u);  // 0046125B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x28u);  // 0046125E mov ecx, [esp+0x28]
    if (c.ecx == c.eax) {  // 00461264 jnz 0x004612D6
        Push(c, 0x0u);  // 00461266 push 0x00
        c.ecx = c.esp + 0x2Cu;  // 00461268 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011D5D0, 0x00461271);  // 0046126C call 0x0011D5D0
        c.ecx = R32(c.edi);  // 00461271 mov ecx, [edi]
        W32(c.esp + 0x8u, c.ecx);  // 00461273 mov [esp+0x08], ecx
        Push(c, c.eax);  // 00461277 push eax
        c.ecx = c.esp + 0x10u;  // 00461278 lea ecx, [esp+0x10]
        W32(c.esp + 0x24u, 0x0u);  // 0046127C mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x0011D5E0, 0x00461289);  // 00461284 call 0x0011D5E0
        c.edx = c.esp + 0x8u;  // 00461289 lea edx, [esp+0x08]
        Push(c, c.edx);  // 0046128D push edx
        c.eax = c.esp + 0x14u;  // 0046128E lea eax, [esp+0x14]
        Push(c, c.eax);  // 00461292 push eax
        c.ecx = c.esi;  // 00461293 mov ecx, esi
        W8(c.esp + 0x28u, uint8_t(0x1u));  // 00461295 mov byte ptr [esp+0x28], 0x01
        CallAt(c, 0x00460650, 0x0046129F);  // 0046129A call 0x00460650
        c.esi = R32(c.eax);  // 0046129F mov esi, [eax]
        c.ecx = c.esp + 0xCu;  // 004612A1 lea ecx, [esp+0x0C]
        W8(c.esp + 0x20u, uint8_t(0x0u));  // 004612A5 mov byte ptr [esp+0x20], 0x00
        CallAt(c, 0x0011D640, 0x004612AF);  // 004612AA call 0x0011D640
        c.ecx = c.esp + 0x28u;  // 004612AF lea ecx, [esp+0x28]
        W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004612B3 mov dword ptr [esp+0x20], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004612C0);  // 004612BB call 0x0011D640
        c.edi = Pop(c);  // 004612C0 pop edi
        c.eax = c.esi + 0xCu;  // 004612C1 lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 004612C4 pop esi
        c.ecx = R32(c.esp + 0x10u);  // 004612C5 mov ecx, [esp+0x10]
        W32(c.fs_base, c.ecx);  // 004612C9 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x1Cu;  // 004612D0 add esp, 0x1C
        return Ret(c, 0x4);  // 004612D3 ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 004612D6 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x18u);  // 004612D9 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 004612DD pop edi
    c.esi = Pop(c);  // 004612DE pop esi
    W32(c.fs_base, c.ecx);  // 004612DF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004612E6 add esp, 0x1C
    return Ret(c, 0x4);  // 004612E9 ret 0x04
}

// std_list_Clear_PROLOGUE_4613C0 (004613C0): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (BroLvl_prologue_HashMap1_DtorAtC) and the node freed (0x2F5E10), walking until the head comes round
void std_list_Clear_PROLOGUE_4613C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 004613C0 push esi
    Push(c, c.edi);  // 004613C1 push edi
    c.edi = c.ecx;  // 004613C2 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 004613C4 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 004613C7 mov esi, [eax]
    W32(c.eax, c.eax);  // 004613C9 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 004613CB mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 004613CE mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 004613D4 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_004613FC;  // 004613DB jz 0x004613FC
    Push(c, c.ebx);  // 004613DD push ebx
    c.edi = c.edi;  // 004613DE mov edi, edi
loc_004613E0:
    c.ebx = R32(c.esi);  // 004613E0 mov ebx, [esi]
    c.ecx = c.esi;  // 004613E2 mov ecx, esi
    CallAt(c, 0x0045F350, 0x004613E9);  // 004613E4 call 0x0045F350
    Push(c, c.esi);  // 004613E9 push esi
    CallAt(c, 0x002F5E10, 0x004613EF);  // 004613EA call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 004613EF mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 004613F2 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 004613F7 mov esi, ebx
    if (ua != ub) goto loc_004613E0;  // 004613F9 jnz 0x004613E0
    c.ebx = Pop(c);  // 004613FB pop ebx
loc_004613FC:
    c.edi = Pop(c);  // 004613FC pop edi
    c.esi = Pop(c);  // 004613FD pop esi
    return Ret(c);  // 004613FE ret
}

// std_list_Clear_PROLOGUE_461400 (00461400): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (BroLvl_prologue_HashMap2_DtorAtC) and the node freed (0x2F5E10), walking until the head comes round
void std_list_Clear_PROLOGUE_461400(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00461400 push esi
    Push(c, c.edi);  // 00461401 push edi
    c.edi = c.ecx;  // 00461402 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 00461404 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 00461407 mov esi, [eax]
    W32(c.eax, c.eax);  // 00461409 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 0046140B mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 0046140E mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 00461414 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_0046143C;  // 0046141B jz 0x0046143C
    Push(c, c.ebx);  // 0046141D push ebx
    c.edi = c.edi;  // 0046141E mov edi, edi
loc_00461420:
    c.ebx = R32(c.esi);  // 00461420 mov ebx, [esi]
    c.ecx = c.esi;  // 00461422 mov ecx, esi
    CallAt(c, 0x0045F340, 0x00461429);  // 00461424 call 0x0045F340
    Push(c, c.esi);  // 00461429 push esi
    CallAt(c, 0x002F5E10, 0x0046142F);  // 0046142A call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 0046142F mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 00461432 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 00461437 mov esi, ebx
    if (ua != ub) goto loc_00461420;  // 00461439 jnz 0x00461420
    c.ebx = Pop(c);  // 0046143B pop ebx
loc_0046143C:
    c.edi = Pop(c);  // 0046143C pop edi
    c.esi = Pop(c);  // 0046143D pop esi
    return Ret(c);  // 0046143E ret
}

// std_list_Clear_PROLOGUE_461450 (00461450): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (BroLvl_prologue_HashMap3_DtorAtC) and the node freed (0x2F5E10), walking until the head comes round
void std_list_Clear_PROLOGUE_461450(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00461450 push esi
    Push(c, c.edi);  // 00461451 push edi
    c.edi = c.ecx;  // 00461452 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 00461454 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 00461457 mov esi, [eax]
    W32(c.eax, c.eax);  // 00461459 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 0046145B mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 0046145E mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 00461464 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_0046148C;  // 0046146B jz 0x0046148C
    Push(c, c.ebx);  // 0046146D push ebx
    c.edi = c.edi;  // 0046146E mov edi, edi
loc_00461470:
    c.ebx = R32(c.esi);  // 00461470 mov ebx, [esi]
    c.ecx = c.esi;  // 00461472 mov ecx, esi
    CallAt(c, 0x0045F5F0, 0x00461479);  // 00461474 call 0x0045F5F0
    Push(c, c.esi);  // 00461479 push esi
    CallAt(c, 0x002F5E10, 0x0046147F);  // 0046147A call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 0046147F mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 00461482 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 00461487 mov esi, ebx
    if (ua != ub) goto loc_00461470;  // 00461489 jnz 0x00461470
    c.ebx = Pop(c);  // 0046148B pop ebx
loc_0046148C:
    c.edi = Pop(c);  // 0046148C pop edi
    c.esi = Pop(c);  // 0046148D pop esi
    return Ret(c);  // 0046148E ret
}

// std_list_Clear_PROLOGUE_461490 (00461490): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (BroLvl_prologue_HashMap4_DtorAtC) and the node freed (0x2F5E10), walking until the head comes round
void std_list_Clear_PROLOGUE_461490(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00461490 push esi
    Push(c, c.edi);  // 00461491 push edi
    c.edi = c.ecx;  // 00461492 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 00461494 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 00461497 mov esi, [eax]
    W32(c.eax, c.eax);  // 00461499 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 0046149B mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 0046149E mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 004614A4 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_004614CC;  // 004614AB jz 0x004614CC
    Push(c, c.ebx);  // 004614AD push ebx
    c.edi = c.edi;  // 004614AE mov edi, edi
loc_004614B0:
    c.ebx = R32(c.esi);  // 004614B0 mov ebx, [esi]
    c.ecx = c.esi;  // 004614B2 mov ecx, esi
    CallAt(c, 0x0045F600, 0x004614B9);  // 004614B4 call 0x0045F600
    Push(c, c.esi);  // 004614B9 push esi
    CallAt(c, 0x002F5E10, 0x004614BF);  // 004614BA call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 004614BF mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 004614C2 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 004614C7 mov esi, ebx
    if (ua != ub) goto loc_004614B0;  // 004614C9 jnz 0x004614B0
    c.ebx = Pop(c);  // 004614CB pop ebx
loc_004614CC:
    c.edi = Pop(c);  // 004614CC pop edi
    c.esi = Pop(c);  // 004614CD pop esi
    return Ret(c);  // 004614CE ret
}

// std_list_BuyNodeHashMap_PROLOGUE_461510 (00461510): (next, prev, pair*; ret 0xC) a 0x34-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the hash map value copy-built at +0xC from pair+4 (HashMap_CopyCtor_PROLOGUE); returns the node
void std_list_BuyNodeHashMap_PROLOGUE_461510(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00461510 push ebp
    c.ebp = c.esp;  // 00461511 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00461513 push 0xFFFFFFFF
    Push(c, 0x33E8D1u);  // 00461515 push 0x33E8D1
    c.eax = R32(c.fs_base);  // 0046151A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461520 push eax
    W32(c.fs_base, c.esp);  // 00461521 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00461528 sub esp, 0x0C
    Push(c, c.ebx);  // 0046152B push ebx
    Push(c, c.esi);  // 0046152C push esi
    Push(c, c.edi);  // 0046152D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0046152E mov [ebp-0x10], esp
    Push(c, 0x4u);  // 00461531 push 0x04
    Push(c, 0x34u);  // 00461533 push 0x34
    CallAt(c, 0x002FB3D0, 0x0046153A);  // 00461535 call 0x002FB3D0
    c.esi = c.eax;  // 0046153A mov esi, eax
    c.esp = c.esp + 0x8u;  // 0046153C add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0046153F mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 00461542 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 00461549 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0046154E mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 00461552 jz 0x00461573
        c.eax = R32(c.ebp + 0x8u);  // 00461554 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 00461557 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0046155A mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0046155C mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0046155F mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 00461562 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 00461564 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 00461567 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 0046156A push eax
        W32(c.esi + 0x8u, c.edx);  // 0046156B mov [esi+0x08], edx
        CallAt(c, 0x0045FF30, 0x00461573);  // 0046156E call 0x0045FF30
    }
    c.ecx = R32(c.ebp - 0xCu);  // 00461573 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 00461576 pop edi
    c.eax = c.esi;  // 00461577 mov eax, esi
    c.esi = Pop(c);  // 00461579 pop esi
    W32(c.fs_base, c.ecx);  // 0046157A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00461581 pop ebx
    c.esp = c.ebp;  // 00461582 mov esp, ebp
    c.ebp = Pop(c);  // 00461584 pop ebp
    return Ret(c, 0xC);  // 00461585 ret 0x0C
}

// std_list_BuyNodeHashMap_PROLOGUE_4615A0 (004615A0): (next, prev, pair*; ret 0xC) a 0x34-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the hash map value copy-built at +0xC from pair+4 (HashMap_CopyCtor_PROLOGUE_2); returns the node
void std_list_BuyNodeHashMap_PROLOGUE_4615A0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 004615A0 push ebp
    c.ebp = c.esp;  // 004615A1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 004615A3 push 0xFFFFFFFF
    Push(c, 0x33E8F1u);  // 004615A5 push 0x33E8F1
    c.eax = R32(c.fs_base);  // 004615AA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004615B0 push eax
    W32(c.fs_base, c.esp);  // 004615B1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004615B8 sub esp, 0x0C
    Push(c, c.ebx);  // 004615BB push ebx
    Push(c, c.esi);  // 004615BC push esi
    Push(c, c.edi);  // 004615BD push edi
    W32(c.ebp - 0x10u, c.esp);  // 004615BE mov [ebp-0x10], esp
    Push(c, 0x4u);  // 004615C1 push 0x04
    Push(c, 0x34u);  // 004615C3 push 0x34
    CallAt(c, 0x002FB3D0, 0x004615CA);  // 004615C5 call 0x002FB3D0
    c.esi = c.eax;  // 004615CA mov esi, eax
    c.esp = c.esp + 0x8u;  // 004615CC add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 004615CF mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 004615D2 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 004615D9 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 004615DE mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 004615E2 jz 0x00461603
        c.eax = R32(c.ebp + 0x8u);  // 004615E4 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 004615E7 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 004615EA mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 004615EC mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 004615EF mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 004615F2 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 004615F4 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 004615F7 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 004615FA push eax
        W32(c.esi + 0x8u, c.edx);  // 004615FB mov [esi+0x08], edx
        CallAt(c, 0x00460020, 0x00461603);  // 004615FE call 0x00460020
    }
    c.ecx = R32(c.ebp - 0xCu);  // 00461603 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 00461606 pop edi
    c.eax = c.esi;  // 00461607 mov eax, esi
    c.esi = Pop(c);  // 00461609 pop esi
    W32(c.fs_base, c.ecx);  // 0046160A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00461611 pop ebx
    c.esp = c.ebp;  // 00461612 mov esp, ebp
    c.ebp = Pop(c);  // 00461614 pop ebp
    return Ret(c, 0xC);  // 00461615 ret 0x0C
}

// std_list_BuyNodeHashMap_PROLOGUE_461630 (00461630): (next, prev, pair*; ret 0xC) a 0x34-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the hash map value copy-built at +0xC from pair+4 (HashMap_CopyCtor_PROLOGUE_3); returns the node
void std_list_BuyNodeHashMap_PROLOGUE_461630(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00461630 push ebp
    c.ebp = c.esp;  // 00461631 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00461633 push 0xFFFFFFFF
    Push(c, 0x33E911u);  // 00461635 push 0x33E911
    c.eax = R32(c.fs_base);  // 0046163A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461640 push eax
    W32(c.fs_base, c.esp);  // 00461641 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00461648 sub esp, 0x0C
    Push(c, c.ebx);  // 0046164B push ebx
    Push(c, c.esi);  // 0046164C push esi
    Push(c, c.edi);  // 0046164D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0046164E mov [ebp-0x10], esp
    Push(c, 0x4u);  // 00461651 push 0x04
    Push(c, 0x34u);  // 00461653 push 0x34
    CallAt(c, 0x002FB3D0, 0x0046165A);  // 00461655 call 0x002FB3D0
    c.esi = c.eax;  // 0046165A mov esi, eax
    c.esp = c.esp + 0x8u;  // 0046165C add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0046165F mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 00461662 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 00461669 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0046166E mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 00461672 jz 0x00461693
        c.eax = R32(c.ebp + 0x8u);  // 00461674 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 00461677 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0046167A mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0046167C mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0046167F mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 00461682 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 00461684 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 00461687 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 0046168A push eax
        W32(c.esi + 0x8u, c.edx);  // 0046168B mov [esi+0x08], edx
        CallAt(c, 0x00460110, 0x00461693);  // 0046168E call 0x00460110
    }
    c.ecx = R32(c.ebp - 0xCu);  // 00461693 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 00461696 pop edi
    c.eax = c.esi;  // 00461697 mov eax, esi
    c.esi = Pop(c);  // 00461699 pop esi
    W32(c.fs_base, c.ecx);  // 0046169A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004616A1 pop ebx
    c.esp = c.ebp;  // 004616A2 mov esp, ebp
    c.ebp = Pop(c);  // 004616A4 pop ebp
    return Ret(c, 0xC);  // 004616A5 ret 0x0C
}

// std_list_BuyNodeHashMap_PROLOGUE_4616C0 (004616C0): (next, prev, pair*; ret 0xC) a 0x34-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the hash map value copy-built at +0xC from pair+4 (HashMap_CopyCtor_PROLOGUE_4); returns the node
void std_list_BuyNodeHashMap_PROLOGUE_4616C0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 004616C0 push ebp
    c.ebp = c.esp;  // 004616C1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 004616C3 push 0xFFFFFFFF
    Push(c, 0x33E931u);  // 004616C5 push 0x33E931
    c.eax = R32(c.fs_base);  // 004616CA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004616D0 push eax
    W32(c.fs_base, c.esp);  // 004616D1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004616D8 sub esp, 0x0C
    Push(c, c.ebx);  // 004616DB push ebx
    Push(c, c.esi);  // 004616DC push esi
    Push(c, c.edi);  // 004616DD push edi
    W32(c.ebp - 0x10u, c.esp);  // 004616DE mov [ebp-0x10], esp
    Push(c, 0x4u);  // 004616E1 push 0x04
    Push(c, 0x34u);  // 004616E3 push 0x34
    CallAt(c, 0x002FB3D0, 0x004616EA);  // 004616E5 call 0x002FB3D0
    c.esi = c.eax;  // 004616EA mov esi, eax
    c.esp = c.esp + 0x8u;  // 004616EC add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 004616EF mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 004616F2 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 004616F9 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 004616FE mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 00461702 jz 0x00461723
        c.eax = R32(c.ebp + 0x8u);  // 00461704 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 00461707 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0046170A mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0046170C mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0046170F mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 00461712 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 00461714 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 00461717 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 0046171A push eax
        W32(c.esi + 0x8u, c.edx);  // 0046171B mov [esi+0x08], edx
        CallAt(c, 0x00460200, 0x00461723);  // 0046171E call 0x00460200
    }
    c.ecx = R32(c.ebp - 0xCu);  // 00461723 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 00461726 pop edi
    c.eax = c.esi;  // 00461727 mov eax, esi
    c.esi = Pop(c);  // 00461729 pop esi
    W32(c.fs_base, c.ecx);  // 0046172A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00461731 pop ebx
    c.esp = c.ebp;  // 00461732 mov esp, ebp
    c.ebp = Pop(c);  // 00461734 pop ebp
    return Ret(c, 0xC);  // 00461735 ret 0x0C
}

// std_list_BuyNodeHashMap_PROLOGUE_461750 (00461750): (next, prev, pair*; ret 0xC) a 0x34-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the hash map value copy-built at +0xC from pair+4 (HashMap_CopyCtor_PROLOGUE_5); returns the node
void std_list_BuyNodeHashMap_PROLOGUE_461750(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00461750 push ebp
    c.ebp = c.esp;  // 00461751 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00461753 push 0xFFFFFFFF
    Push(c, 0x33E951u);  // 00461755 push 0x33E951
    c.eax = R32(c.fs_base);  // 0046175A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461760 push eax
    W32(c.fs_base, c.esp);  // 00461761 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00461768 sub esp, 0x0C
    Push(c, c.ebx);  // 0046176B push ebx
    Push(c, c.esi);  // 0046176C push esi
    Push(c, c.edi);  // 0046176D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0046176E mov [ebp-0x10], esp
    Push(c, 0x4u);  // 00461771 push 0x04
    Push(c, 0x34u);  // 00461773 push 0x34
    CallAt(c, 0x002FB3D0, 0x0046177A);  // 00461775 call 0x002FB3D0
    c.esi = c.eax;  // 0046177A mov esi, eax
    c.esp = c.esp + 0x8u;  // 0046177C add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0046177F mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 00461782 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 00461789 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0046178E mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 00461792 jz 0x004617B3
        c.eax = R32(c.ebp + 0x8u);  // 00461794 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 00461797 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0046179A mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0046179C mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0046179F mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 004617A2 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 004617A4 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 004617A7 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 004617AA push eax
        W32(c.esi + 0x8u, c.edx);  // 004617AB mov [esi+0x08], edx
        CallAt(c, 0x004602F0, 0x004617B3);  // 004617AE call 0x004602F0
    }
    c.ecx = R32(c.ebp - 0xCu);  // 004617B3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 004617B6 pop edi
    c.eax = c.esi;  // 004617B7 mov eax, esi
    c.esi = Pop(c);  // 004617B9 pop esi
    W32(c.fs_base, c.ecx);  // 004617BA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004617C1 pop ebx
    c.esp = c.ebp;  // 004617C2 mov esp, ebp
    c.ebp = Pop(c);  // 004617C4 pop ebp
    return Ret(c, 0xC);  // 004617C5 ret 0x0C
}

// std_list_BuyNodeHashMap_PROLOGUE_461840 (00461840): (next, prev, pair*; ret 0xC) a 0x34-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the hash map value copy-built at +0xC from pair+4 (HashMap_CopyCtor_PROLOGUE_6); returns the node
void std_list_BuyNodeHashMap_PROLOGUE_461840(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00461840 push ebp
    c.ebp = c.esp;  // 00461841 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00461843 push 0xFFFFFFFF
    Push(c, 0x33E971u);  // 00461845 push 0x33E971
    c.eax = R32(c.fs_base);  // 0046184A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461850 push eax
    W32(c.fs_base, c.esp);  // 00461851 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00461858 sub esp, 0x0C
    Push(c, c.ebx);  // 0046185B push ebx
    Push(c, c.esi);  // 0046185C push esi
    Push(c, c.edi);  // 0046185D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0046185E mov [ebp-0x10], esp
    Push(c, 0x4u);  // 00461861 push 0x04
    Push(c, 0x34u);  // 00461863 push 0x34
    CallAt(c, 0x002FB3D0, 0x0046186A);  // 00461865 call 0x002FB3D0
    c.esi = c.eax;  // 0046186A mov esi, eax
    c.esp = c.esp + 0x8u;  // 0046186C add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0046186F mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 00461872 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 00461879 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0046187E mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 00461882 jz 0x004618A3
        c.eax = R32(c.ebp + 0x8u);  // 00461884 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 00461887 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0046188A mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0046188C mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0046188F mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 00461892 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 00461894 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 00461897 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 0046189A push eax
        W32(c.esi + 0x8u, c.edx);  // 0046189B mov [esi+0x08], edx
        CallAt(c, 0x00460D40, 0x004618A3);  // 0046189E call 0x00460D40
    }
    c.ecx = R32(c.ebp - 0xCu);  // 004618A3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 004618A6 pop edi
    c.eax = c.esi;  // 004618A7 mov eax, esi
    c.esi = Pop(c);  // 004618A9 pop esi
    W32(c.fs_base, c.ecx);  // 004618AA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004618B1 pop ebx
    c.esp = c.ebp;  // 004618B2 mov esp, ebp
    c.ebp = Pop(c);  // 004618B4 pop ebp
    return Ret(c, 0xC);  // 004618B5 ret 0x0C
}

// std_list_BuyNodeHashMap_PROLOGUE_4618D0 (004618D0): (next, prev, pair*; ret 0xC) a 0x34-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the hash map value copy-built at +0xC from pair+4 (HashMap_CopyCtor_PROLOGUE_8); returns the node
void std_list_BuyNodeHashMap_PROLOGUE_4618D0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 004618D0 push ebp
    c.ebp = c.esp;  // 004618D1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 004618D3 push 0xFFFFFFFF
    Push(c, 0x33E991u);  // 004618D5 push 0x33E991
    c.eax = R32(c.fs_base);  // 004618DA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004618E0 push eax
    W32(c.fs_base, c.esp);  // 004618E1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004618E8 sub esp, 0x0C
    Push(c, c.ebx);  // 004618EB push ebx
    Push(c, c.esi);  // 004618EC push esi
    Push(c, c.edi);  // 004618ED push edi
    W32(c.ebp - 0x10u, c.esp);  // 004618EE mov [ebp-0x10], esp
    Push(c, 0x4u);  // 004618F1 push 0x04
    Push(c, 0x34u);  // 004618F3 push 0x34
    CallAt(c, 0x002FB3D0, 0x004618FA);  // 004618F5 call 0x002FB3D0
    c.esi = c.eax;  // 004618FA mov esi, eax
    c.esp = c.esp + 0x8u;  // 004618FC add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 004618FF mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 00461902 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 00461909 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0046190E mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 00461912 jz 0x00461933
        c.eax = R32(c.ebp + 0x8u);  // 00461914 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 00461917 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0046191A mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0046191C mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0046191F mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 00461922 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 00461924 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 00461927 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 0046192A push eax
        W32(c.esi + 0x8u, c.edx);  // 0046192B mov [esi+0x08], edx
        CallAt(c, 0x00460E20, 0x00461933);  // 0046192E call 0x00460E20
    }
    c.ecx = R32(c.ebp - 0xCu);  // 00461933 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 00461936 pop edi
    c.eax = c.esi;  // 00461937 mov eax, esi
    c.esi = Pop(c);  // 00461939 pop esi
    W32(c.fs_base, c.ecx);  // 0046193A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00461941 pop ebx
    c.esp = c.ebp;  // 00461942 mov esp, ebp
    c.ebp = Pop(c);  // 00461944 pop ebp
    return Ret(c, 0xC);  // 00461945 ret 0x0C
}

// std_list_BuyNodeHashMap_PROLOGUE_461960 (00461960): (next, prev, pair*; ret 0xC) a 0x34-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the hash map value copy-built at +0xC from pair+4 (HashMap_CopyCtor_PROLOGUE_7); returns the node
void std_list_BuyNodeHashMap_PROLOGUE_461960(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00461960 push ebp
    c.ebp = c.esp;  // 00461961 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00461963 push 0xFFFFFFFF
    Push(c, 0x33E9B1u);  // 00461965 push 0x33E9B1
    c.eax = R32(c.fs_base);  // 0046196A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461970 push eax
    W32(c.fs_base, c.esp);  // 00461971 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00461978 sub esp, 0x0C
    Push(c, c.ebx);  // 0046197B push ebx
    Push(c, c.esi);  // 0046197C push esi
    Push(c, c.edi);  // 0046197D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0046197E mov [ebp-0x10], esp
    Push(c, 0x4u);  // 00461981 push 0x04
    Push(c, 0x34u);  // 00461983 push 0x34
    CallAt(c, 0x002FB3D0, 0x0046198A);  // 00461985 call 0x002FB3D0
    c.esi = c.eax;  // 0046198A mov esi, eax
    c.esp = c.esp + 0x8u;  // 0046198C add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0046198F mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 00461992 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 00461999 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0046199E mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 004619A2 jz 0x004619C3
        c.eax = R32(c.ebp + 0x8u);  // 004619A4 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 004619A7 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 004619AA mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 004619AC mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 004619AF mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 004619B2 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 004619B4 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 004619B7 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 004619BA push eax
        W32(c.esi + 0x8u, c.edx);  // 004619BB mov [esi+0x08], edx
        CallAt(c, 0x00460DB0, 0x004619C3);  // 004619BE call 0x00460DB0
    }
    c.ecx = R32(c.ebp - 0xCu);  // 004619C3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 004619C6 pop edi
    c.eax = c.esi;  // 004619C7 mov eax, esi
    c.esi = Pop(c);  // 004619C9 pop esi
    W32(c.fs_base, c.ecx);  // 004619CA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004619D1 pop ebx
    c.esp = c.ebp;  // 004619D2 mov esp, ebp
    c.ebp = Pop(c);  // 004619D4 pop ebp
    return Ret(c, 0xC);  // 004619D5 ret 0x0C
}

// std_list_BuyNodeHashMap_PROLOGUE_4619F0 (004619F0): (next, prev, pair*; ret 0xC) a 0x34-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the hash map value copy-built at +0xC from pair+4 (HashMap_CopyCtor_PROLOGUE_9); returns the node
void std_list_BuyNodeHashMap_PROLOGUE_4619F0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 004619F0 push ebp
    c.ebp = c.esp;  // 004619F1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 004619F3 push 0xFFFFFFFF
    Push(c, 0x33E9D1u);  // 004619F5 push 0x33E9D1
    c.eax = R32(c.fs_base);  // 004619FA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00461A00 push eax
    W32(c.fs_base, c.esp);  // 00461A01 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00461A08 sub esp, 0x0C
    Push(c, c.ebx);  // 00461A0B push ebx
    Push(c, c.esi);  // 00461A0C push esi
    Push(c, c.edi);  // 00461A0D push edi
    W32(c.ebp - 0x10u, c.esp);  // 00461A0E mov [ebp-0x10], esp
    Push(c, 0x4u);  // 00461A11 push 0x04
    Push(c, 0x34u);  // 00461A13 push 0x34
    CallAt(c, 0x002FB3D0, 0x00461A1A);  // 00461A15 call 0x002FB3D0
    c.esi = c.eax;  // 00461A1A mov esi, eax
    c.esp = c.esp + 0x8u;  // 00461A1C add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 00461A1F mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 00461A22 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 00461A29 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 00461A2E mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 00461A32 jz 0x00461A53
        c.eax = R32(c.ebp + 0x8u);  // 00461A34 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 00461A37 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 00461A3A mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 00461A3C mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 00461A3F mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 00461A42 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 00461A44 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 00461A47 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 00461A4A push eax
        W32(c.esi + 0x8u, c.edx);  // 00461A4B mov [esi+0x08], edx
        CallAt(c, 0x00460E90, 0x00461A53);  // 00461A4E call 0x00460E90
    }
    c.ecx = R32(c.ebp - 0xCu);  // 00461A53 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 00461A56 pop edi
    c.eax = c.esi;  // 00461A57 mov eax, esi
    c.esi = Pop(c);  // 00461A59 pop esi
    W32(c.fs_base, c.ecx);  // 00461A5A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00461A61 pop ebx
    c.esp = c.ebp;  // 00461A62 mov esp, ebp
    c.ebp = Pop(c);  // 00461A64 pop ebp
    return Ret(c, 0xC);  // 00461A65 ret 0x0C
}

// std_list_Clear_PROLOGUE_461AA0 (00461AA0): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (0x460360) and the node freed (0x2F5E10), walking until the head comes round
void std_list_Clear_PROLOGUE_461AA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00461AA0 push esi
    Push(c, c.edi);  // 00461AA1 push edi
    c.edi = c.ecx;  // 00461AA2 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 00461AA4 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 00461AA7 mov esi, [eax]
    W32(c.eax, c.eax);  // 00461AA9 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 00461AAB mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 00461AAE mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 00461AB4 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_00461ADC;  // 00461ABB jz 0x00461ADC
    Push(c, c.ebx);  // 00461ABD push ebx
    c.edi = c.edi;  // 00461ABE mov edi, edi
loc_00461AC0:
    c.ebx = R32(c.esi);  // 00461AC0 mov ebx, [esi]
    c.ecx = c.esi;  // 00461AC2 mov ecx, esi
    CallAt(c, 0x00460360, 0x00461AC9);  // 00461AC4 call 0x00460360
    Push(c, c.esi);  // 00461AC9 push esi
    CallAt(c, 0x002F5E10, 0x00461ACF);  // 00461ACA call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 00461ACF mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 00461AD2 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 00461AD7 mov esi, ebx
    if (ua != ub) goto loc_00461AC0;  // 00461AD9 jnz 0x00461AC0
    c.ebx = Pop(c);  // 00461ADB pop ebx
loc_00461ADC:
    c.edi = Pop(c);  // 00461ADC pop edi
    c.esi = Pop(c);  // 00461ADD pop esi
    return Ret(c);  // 00461ADE ret
}

// std_list_Clear_PROLOGUE_462260 (00462260): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (BroLvl_prologue_Map460370_At8) and the node freed (0x2F5E10), walking until the head comes round
void std_list_Clear_PROLOGUE_462260(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00462260 push esi
    Push(c, c.edi);  // 00462261 push edi
    c.edi = c.ecx;  // 00462262 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 00462264 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 00462267 mov esi, [eax]
    W32(c.eax, c.eax);  // 00462269 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 0046226B mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 0046226E mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 00462274 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_0046229C;  // 0046227B jz 0x0046229C
    Push(c, c.ebx);  // 0046227D push ebx
    c.edi = c.edi;  // 0046227E mov edi, edi
loc_00462280:
    c.ebx = R32(c.esi);  // 00462280 mov ebx, [esi]
    c.ecx = c.esi;  // 00462282 mov ecx, esi
    CallAt(c, 0x004610D0, 0x00462289);  // 00462284 call 0x004610D0
    Push(c, c.esi);  // 00462289 push esi
    CallAt(c, 0x002F5E10, 0x0046228F);  // 0046228A call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 0046228F mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 00462292 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 00462297 mov esi, ebx
    if (ua != ub) goto loc_00462280;  // 00462299 jnz 0x00462280
    c.ebx = Pop(c);  // 0046229B pop ebx
loc_0046229C:
    c.edi = Pop(c);  // 0046229C pop edi
    c.esi = Pop(c);  // 0046229D pop esi
    return Ret(c);  // 0046229E ret
}

// std_list_Clear_PROLOGUE_4622E0 (004622E0): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (BroLvl_prologue_Map4610E0_At8) and the node freed (0x2F5E10), walking until the head comes round
void std_list_Clear_PROLOGUE_4622E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 004622E0 push esi
    Push(c, c.edi);  // 004622E1 push edi
    c.edi = c.ecx;  // 004622E2 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 004622E4 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 004622E7 mov esi, [eax]
    W32(c.eax, c.eax);  // 004622E9 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 004622EB mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 004622EE mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 004622F4 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_0046231C;  // 004622FB jz 0x0046231C
    Push(c, c.ebx);  // 004622FD push ebx
    c.edi = c.edi;  // 004622FE mov edi, edi
loc_00462300:
    c.ebx = R32(c.esi);  // 00462300 mov ebx, [esi]
    c.ecx = c.esi;  // 00462302 mov ecx, esi
    CallAt(c, 0x004614D0, 0x00462309);  // 00462304 call 0x004614D0
    Push(c, c.esi);  // 00462309 push esi
    CallAt(c, 0x002F5E10, 0x0046230F);  // 0046230A call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 0046230F mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 00462312 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 00462317 mov esi, ebx
    if (ua != ub) goto loc_00462300;  // 00462319 jnz 0x00462300
    c.ebx = Pop(c);  // 0046231B pop ebx
loc_0046231C:
    c.edi = Pop(c);  // 0046231C pop edi
    c.esi = Pop(c);  // 0046231D pop esi
    return Ret(c);  // 0046231E ret
}

// std_list_Clear_PROLOGUE_462430 (00462430): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (BroLvl_prologue_HashMap5_DtorAtC) and the node freed (0x2F5E10), walking until the head comes round
void std_list_Clear_PROLOGUE_462430(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00462430 push esi
    Push(c, c.edi);  // 00462431 push edi
    c.edi = c.ecx;  // 00462432 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 00462434 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 00462437 mov esi, [eax]
    W32(c.eax, c.eax);  // 00462439 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 0046243B mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 0046243E mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 00462444 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_0046246C;  // 0046244B jz 0x0046246C
    Push(c, c.ebx);  // 0046244D push ebx
    c.edi = c.edi;  // 0046244E mov edi, edi
loc_00462450:
    c.ebx = R32(c.esi);  // 00462450 mov ebx, [esi]
    c.ecx = c.esi;  // 00462452 mov ecx, esi
    CallAt(c, 0x004614F0, 0x00462459);  // 00462454 call 0x004614F0
    Push(c, c.esi);  // 00462459 push esi
    CallAt(c, 0x002F5E10, 0x0046245F);  // 0046245A call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 0046245F mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 00462462 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 00462467 mov esi, ebx
    if (ua != ub) goto loc_00462450;  // 00462469 jnz 0x00462450
    c.ebx = Pop(c);  // 0046246B pop ebx
loc_0046246C:
    c.edi = Pop(c);  // 0046246C pop edi
    c.esi = Pop(c);  // 0046246D pop esi
    return Ret(c);  // 0046246E ret
}

// std_list_Clear_PROLOGUE_463C30 (00463C30): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (BroLvl_prologue_HashMap6_DtorAtC) and the node freed (0x2F5E10), walking until the head comes round
void std_list_Clear_PROLOGUE_463C30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00463C30 push esi
    Push(c, c.edi);  // 00463C31 push edi
    c.edi = c.ecx;  // 00463C32 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 00463C34 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 00463C37 mov esi, [eax]
    W32(c.eax, c.eax);  // 00463C39 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 00463C3B mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 00463C3E mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 00463C44 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_00463C6C;  // 00463C4B jz 0x00463C6C
    Push(c, c.ebx);  // 00463C4D push ebx
    c.edi = c.edi;  // 00463C4E mov edi, edi
loc_00463C50:
    c.ebx = R32(c.esi);  // 00463C50 mov ebx, [esi]
    c.ecx = c.esi;  // 00463C52 mov ecx, esi
    CallAt(c, 0x004614E0, 0x00463C59);  // 00463C54 call 0x004614E0
    Push(c, c.esi);  // 00463C59 push esi
    CallAt(c, 0x002F5E10, 0x00463C5F);  // 00463C5A call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 00463C5F mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 00463C62 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 00463C67 mov esi, ebx
    if (ua != ub) goto loc_00463C50;  // 00463C69 jnz 0x00463C50
    c.ebx = Pop(c);  // 00463C6B pop ebx
loc_00463C6C:
    c.edi = Pop(c);  // 00463C6C pop edi
    c.esi = Pop(c);  // 00463C6D pop esi
    return Ret(c);  // 00463C6E ret
}

// HashMap_Index_PROLOGUE_463D00 (00463D00): (ecx map, key*; ret 4) operator[]: the key looked up (0x45E450); when the found node is the end (+8), a pair of the key and an empty map (HashMap_Ctor_PROLOGUE_10, copied with 0x45FF30) inserted (0x462570) and both temporaries destroyed (HashMap_Dtor_PROLOGUE_3); returns the address of the node's value (node+0xC)
void HashMap_Index_PROLOGUE_463D00(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00463D00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00463D06 push 0xFFFFFFFF
    Push(c, 0x33EB90u);  // 00463D08 push 0x33EB90
    Push(c, c.eax);  // 00463D0D push eax
    W32(c.fs_base, c.esp);  // 00463D0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 00463D15 sub esp, 0x5C
    Push(c, c.esi);  // 00463D18 push esi
    Push(c, c.edi);  // 00463D19 push edi
    c.edi = R32(c.esp + 0x74u);  // 00463D1A mov edi, [esp+0x74]
    Push(c, c.edi);  // 00463D1E push edi
    c.eax = c.esp + 0x78u;  // 00463D1F lea eax, [esp+0x78]
    Push(c, c.eax);  // 00463D23 push eax
    c.esi = c.ecx;  // 00463D24 mov esi, ecx
    CallAt(c, 0x0045E450, 0x00463D2B);  // 00463D26 call 0x0045E450
    c.eax = R32(c.esi + 0x8u);  // 00463D2B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 00463D2E mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 00463D34 jnz 0x00463DB2
        c.ecx = c.esp + 0x74u;  // 00463D36 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 00463D3A push ecx
        c.edx = c.esp + 0x78u;  // 00463D3B lea edx, [esp+0x78]
        Push(c, c.edx);  // 00463D3F push edx
        c.ecx = c.esp + 0x18u;  // 00463D40 lea ecx, [esp+0x18]
        CallAt(c, 0x0045FEB0, 0x00463D49);  // 00463D44 call 0x0045FEB0
        c.eax = R32(c.edi);  // 00463D49 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 00463D4B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00463D4F push ecx
        c.ecx = c.esp + 0x40u;  // 00463D50 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 00463D54 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 00463D5C mov [esp+0x3C], eax
        CallAt(c, 0x0045FF30, 0x00463D65);  // 00463D60 call 0x0045FF30
        c.edx = c.esp + 0x38u;  // 00463D65 lea edx, [esp+0x38]
        Push(c, c.edx);  // 00463D69 push edx
        c.eax = c.esp + 0xCu;  // 00463D6A lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00463D6E push eax
        c.ecx = c.esi;  // 00463D6F mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 00463D71 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x00462570, 0x00463D7B);  // 00463D76 call 0x00462570
        c.esi = R32(c.eax);  // 00463D7B mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 00463D7D lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 00463D81 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x0045F0A0, 0x00463D8B);  // 00463D86 call 0x0045F0A0
        c.ecx = c.esp + 0x10u;  // 00463D8B lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 00463D8F mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x0045F0A0, 0x00463D9C);  // 00463D97 call 0x0045F0A0
        c.edi = Pop(c);  // 00463D9C pop edi
        c.eax = c.esi + 0xCu;  // 00463D9D lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 00463DA0 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 00463DA1 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 00463DA5 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 00463DAC add esp, 0x68
        return Ret(c, 0x4);  // 00463DAF ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 00463DB2 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 00463DB5 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00463DB9 pop edi
    c.esi = Pop(c);  // 00463DBA pop esi
    W32(c.fs_base, c.ecx);  // 00463DBB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 00463DC2 add esp, 0x68
    return Ret(c, 0x4);  // 00463DC5 ret 0x04
}

// HashMap_Index_PROLOGUE_463DD0 (00463DD0): (ecx map, key*; ret 4) operator[]: the key looked up (0x45E450); when the found node is the end (+8), a pair of the key and an empty map (HashMap_Ctor_PROLOGUE_11, copied with 0x460020) inserted (0x4627C0) and both temporaries destroyed (HashMap_Dtor_PROLOGUE_4); returns the address of the node's value (node+0xC)
void HashMap_Index_PROLOGUE_463DD0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00463DD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00463DD6 push 0xFFFFFFFF
    Push(c, 0x33EBB0u);  // 00463DD8 push 0x33EBB0
    Push(c, c.eax);  // 00463DDD push eax
    W32(c.fs_base, c.esp);  // 00463DDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 00463DE5 sub esp, 0x5C
    Push(c, c.esi);  // 00463DE8 push esi
    Push(c, c.edi);  // 00463DE9 push edi
    c.edi = R32(c.esp + 0x74u);  // 00463DEA mov edi, [esp+0x74]
    Push(c, c.edi);  // 00463DEE push edi
    c.eax = c.esp + 0x78u;  // 00463DEF lea eax, [esp+0x78]
    Push(c, c.eax);  // 00463DF3 push eax
    c.esi = c.ecx;  // 00463DF4 mov esi, ecx
    CallAt(c, 0x0045E450, 0x00463DFB);  // 00463DF6 call 0x0045E450
    c.eax = R32(c.esi + 0x8u);  // 00463DFB mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 00463DFE mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 00463E04 jnz 0x00463E82
        c.ecx = c.esp + 0x74u;  // 00463E06 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 00463E0A push ecx
        c.edx = c.esp + 0x78u;  // 00463E0B lea edx, [esp+0x78]
        Push(c, c.edx);  // 00463E0F push edx
        c.ecx = c.esp + 0x18u;  // 00463E10 lea ecx, [esp+0x18]
        CallAt(c, 0x0045FFA0, 0x00463E19);  // 00463E14 call 0x0045FFA0
        c.eax = R32(c.edi);  // 00463E19 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 00463E1B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00463E1F push ecx
        c.ecx = c.esp + 0x40u;  // 00463E20 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 00463E24 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 00463E2C mov [esp+0x3C], eax
        CallAt(c, 0x00460020, 0x00463E35);  // 00463E30 call 0x00460020
        c.edx = c.esp + 0x38u;  // 00463E35 lea edx, [esp+0x38]
        Push(c, c.edx);  // 00463E39 push edx
        c.eax = c.esp + 0xCu;  // 00463E3A lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00463E3E push eax
        c.ecx = c.esi;  // 00463E3F mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 00463E41 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x004627C0, 0x00463E4B);  // 00463E46 call 0x004627C0
        c.esi = R32(c.eax);  // 00463E4B mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 00463E4D lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 00463E51 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x0045F1A0, 0x00463E5B);  // 00463E56 call 0x0045F1A0
        c.ecx = c.esp + 0x10u;  // 00463E5B lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 00463E5F mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x0045F1A0, 0x00463E6C);  // 00463E67 call 0x0045F1A0
        c.edi = Pop(c);  // 00463E6C pop edi
        c.eax = c.esi + 0xCu;  // 00463E6D lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 00463E70 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 00463E71 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 00463E75 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 00463E7C add esp, 0x68
        return Ret(c, 0x4);  // 00463E7F ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 00463E82 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 00463E85 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00463E89 pop edi
    c.esi = Pop(c);  // 00463E8A pop esi
    W32(c.fs_base, c.ecx);  // 00463E8B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 00463E92 add esp, 0x68
    return Ret(c, 0x4);  // 00463E95 ret 0x04
}

// HashMap_Index_PROLOGUE_463EA0 (00463EA0): (ecx map, key*; ret 4) operator[]: the key looked up (0x45E450); when the found node is the end (+8), a pair of the key and an empty map (HashMap_Ctor_PROLOGUE_12, copied with 0x460110) inserted (0x462A10) and both temporaries destroyed (HashMap_Dtor_PROLOGUE_4); returns the address of the node's value (node+0xC)
void HashMap_Index_PROLOGUE_463EA0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00463EA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00463EA6 push 0xFFFFFFFF
    Push(c, 0x33EBD0u);  // 00463EA8 push 0x33EBD0
    Push(c, c.eax);  // 00463EAD push eax
    W32(c.fs_base, c.esp);  // 00463EAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 00463EB5 sub esp, 0x5C
    Push(c, c.esi);  // 00463EB8 push esi
    Push(c, c.edi);  // 00463EB9 push edi
    c.edi = R32(c.esp + 0x74u);  // 00463EBA mov edi, [esp+0x74]
    Push(c, c.edi);  // 00463EBE push edi
    c.eax = c.esp + 0x78u;  // 00463EBF lea eax, [esp+0x78]
    Push(c, c.eax);  // 00463EC3 push eax
    c.esi = c.ecx;  // 00463EC4 mov esi, ecx
    CallAt(c, 0x0045E450, 0x00463ECB);  // 00463EC6 call 0x0045E450
    c.eax = R32(c.esi + 0x8u);  // 00463ECB mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 00463ECE mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 00463ED4 jnz 0x00463F52
        c.ecx = c.esp + 0x74u;  // 00463ED6 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 00463EDA push ecx
        c.edx = c.esp + 0x78u;  // 00463EDB lea edx, [esp+0x78]
        Push(c, c.edx);  // 00463EDF push edx
        c.ecx = c.esp + 0x18u;  // 00463EE0 lea ecx, [esp+0x18]
        CallAt(c, 0x00460090, 0x00463EE9);  // 00463EE4 call 0x00460090
        c.eax = R32(c.edi);  // 00463EE9 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 00463EEB lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00463EEF push ecx
        c.ecx = c.esp + 0x40u;  // 00463EF0 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 00463EF4 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 00463EFC mov [esp+0x3C], eax
        CallAt(c, 0x00460110, 0x00463F05);  // 00463F00 call 0x00460110
        c.edx = c.esp + 0x38u;  // 00463F05 lea edx, [esp+0x38]
        Push(c, c.edx);  // 00463F09 push edx
        c.eax = c.esp + 0xCu;  // 00463F0A lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00463F0E push eax
        c.ecx = c.esi;  // 00463F0F mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 00463F11 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x00462A10, 0x00463F1B);  // 00463F16 call 0x00462A10
        c.esi = R32(c.eax);  // 00463F1B mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 00463F1D lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 00463F21 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x0045F1A0, 0x00463F2B);  // 00463F26 call 0x0045F1A0
        c.ecx = c.esp + 0x10u;  // 00463F2B lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 00463F2F mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x0045F1A0, 0x00463F3C);  // 00463F37 call 0x0045F1A0
        c.edi = Pop(c);  // 00463F3C pop edi
        c.eax = c.esi + 0xCu;  // 00463F3D lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 00463F40 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 00463F41 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 00463F45 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 00463F4C add esp, 0x68
        return Ret(c, 0x4);  // 00463F4F ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 00463F52 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 00463F55 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00463F59 pop edi
    c.esi = Pop(c);  // 00463F5A pop esi
    W32(c.fs_base, c.ecx);  // 00463F5B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 00463F62 add esp, 0x68
    return Ret(c, 0x4);  // 00463F65 ret 0x04
}

// HashMap_Index_PROLOGUE_463F70 (00463F70): (ecx map, key*; ret 4) operator[]: the key looked up (0x45E450); when the found node is the end (+8), a pair of the key and an empty map (HashMap_Ctor_PROLOGUE_13, copied with 0x460200) inserted (0x462C60) and both temporaries destroyed (HashMap_Dtor_PROLOGUE_4); returns the address of the node's value (node+0xC)
void HashMap_Index_PROLOGUE_463F70(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00463F70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00463F76 push 0xFFFFFFFF
    Push(c, 0x33EBF0u);  // 00463F78 push 0x33EBF0
    Push(c, c.eax);  // 00463F7D push eax
    W32(c.fs_base, c.esp);  // 00463F7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 00463F85 sub esp, 0x5C
    Push(c, c.esi);  // 00463F88 push esi
    Push(c, c.edi);  // 00463F89 push edi
    c.edi = R32(c.esp + 0x74u);  // 00463F8A mov edi, [esp+0x74]
    Push(c, c.edi);  // 00463F8E push edi
    c.eax = c.esp + 0x78u;  // 00463F8F lea eax, [esp+0x78]
    Push(c, c.eax);  // 00463F93 push eax
    c.esi = c.ecx;  // 00463F94 mov esi, ecx
    CallAt(c, 0x0045E450, 0x00463F9B);  // 00463F96 call 0x0045E450
    c.eax = R32(c.esi + 0x8u);  // 00463F9B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 00463F9E mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 00463FA4 jnz 0x00464022
        c.ecx = c.esp + 0x74u;  // 00463FA6 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 00463FAA push ecx
        c.edx = c.esp + 0x78u;  // 00463FAB lea edx, [esp+0x78]
        Push(c, c.edx);  // 00463FAF push edx
        c.ecx = c.esp + 0x18u;  // 00463FB0 lea ecx, [esp+0x18]
        CallAt(c, 0x00460180, 0x00463FB9);  // 00463FB4 call 0x00460180
        c.eax = R32(c.edi);  // 00463FB9 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 00463FBB lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00463FBF push ecx
        c.ecx = c.esp + 0x40u;  // 00463FC0 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 00463FC4 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 00463FCC mov [esp+0x3C], eax
        CallAt(c, 0x00460200, 0x00463FD5);  // 00463FD0 call 0x00460200
        c.edx = c.esp + 0x38u;  // 00463FD5 lea edx, [esp+0x38]
        Push(c, c.edx);  // 00463FD9 push edx
        c.eax = c.esp + 0xCu;  // 00463FDA lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00463FDE push eax
        c.ecx = c.esi;  // 00463FDF mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 00463FE1 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x00462C60, 0x00463FEB);  // 00463FE6 call 0x00462C60
        c.esi = R32(c.eax);  // 00463FEB mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 00463FED lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 00463FF1 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x0045F1A0, 0x00463FFB);  // 00463FF6 call 0x0045F1A0
        c.ecx = c.esp + 0x10u;  // 00463FFB lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 00463FFF mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x0045F1A0, 0x0046400C);  // 00464007 call 0x0045F1A0
        c.edi = Pop(c);  // 0046400C pop edi
        c.eax = c.esi + 0xCu;  // 0046400D lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 00464010 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 00464011 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 00464015 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 0046401C add esp, 0x68
        return Ret(c, 0x4);  // 0046401F ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 00464022 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 00464025 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00464029 pop edi
    c.esi = Pop(c);  // 0046402A pop esi
    W32(c.fs_base, c.ecx);  // 0046402B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 00464032 add esp, 0x68
    return Ret(c, 0x4);  // 00464035 ret 0x04
}

// HashMap_Index_PROLOGUE_464040 (00464040): (ecx map, key*; ret 4) operator[]: the key looked up (0x45E450); when the found node is the end (+8), a pair of the key and an empty map (HashMap_Ctor_PROLOGUE_14, copied with 0x4602F0) inserted (0x462EB0) and both temporaries destroyed (HashMap_Dtor_PROLOGUE_4); returns the address of the node's value (node+0xC)
void HashMap_Index_PROLOGUE_464040(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00464040 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00464046 push 0xFFFFFFFF
    Push(c, 0x33EC10u);  // 00464048 push 0x33EC10
    Push(c, c.eax);  // 0046404D push eax
    W32(c.fs_base, c.esp);  // 0046404E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 00464055 sub esp, 0x5C
    Push(c, c.esi);  // 00464058 push esi
    Push(c, c.edi);  // 00464059 push edi
    c.edi = R32(c.esp + 0x74u);  // 0046405A mov edi, [esp+0x74]
    Push(c, c.edi);  // 0046405E push edi
    c.eax = c.esp + 0x78u;  // 0046405F lea eax, [esp+0x78]
    Push(c, c.eax);  // 00464063 push eax
    c.esi = c.ecx;  // 00464064 mov esi, ecx
    CallAt(c, 0x0045E450, 0x0046406B);  // 00464066 call 0x0045E450
    c.eax = R32(c.esi + 0x8u);  // 0046406B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 0046406E mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 00464074 jnz 0x004640F2
        c.ecx = c.esp + 0x74u;  // 00464076 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0046407A push ecx
        c.edx = c.esp + 0x78u;  // 0046407B lea edx, [esp+0x78]
        Push(c, c.edx);  // 0046407F push edx
        c.ecx = c.esp + 0x18u;  // 00464080 lea ecx, [esp+0x18]
        CallAt(c, 0x00460270, 0x00464089);  // 00464084 call 0x00460270
        c.eax = R32(c.edi);  // 00464089 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 0046408B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0046408F push ecx
        c.ecx = c.esp + 0x40u;  // 00464090 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 00464094 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 0046409C mov [esp+0x3C], eax
        CallAt(c, 0x004602F0, 0x004640A5);  // 004640A0 call 0x004602F0
        c.edx = c.esp + 0x38u;  // 004640A5 lea edx, [esp+0x38]
        Push(c, c.edx);  // 004640A9 push edx
        c.eax = c.esp + 0xCu;  // 004640AA lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004640AE push eax
        c.ecx = c.esi;  // 004640AF mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 004640B1 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x00462EB0, 0x004640BB);  // 004640B6 call 0x00462EB0
        c.esi = R32(c.eax);  // 004640BB mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 004640BD lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 004640C1 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x0045F1A0, 0x004640CB);  // 004640C6 call 0x0045F1A0
        c.ecx = c.esp + 0x10u;  // 004640CB lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 004640CF mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x0045F1A0, 0x004640DC);  // 004640D7 call 0x0045F1A0
        c.edi = Pop(c);  // 004640DC pop edi
        c.eax = c.esi + 0xCu;  // 004640DD lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 004640E0 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 004640E1 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 004640E5 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 004640EC add esp, 0x68
        return Ret(c, 0x4);  // 004640EF ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 004640F2 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 004640F5 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 004640F9 pop edi
    c.esi = Pop(c);  // 004640FA pop esi
    W32(c.fs_base, c.ecx);  // 004640FB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 00464102 add esp, 0x68
    return Ret(c, 0x4);  // 00464105 ret 0x04
}

// HashMap_Index_PROLOGUE_464110 (00464110): (ecx map, key*; ret 4) operator[]: the key looked up (0x45E6D0); when the found node is the end (+8), a pair of the key and an empty map (HashMap_Ctor_PROLOGUE, copied with 0x460D40) inserted (0x463270) and both temporaries destroyed (HashMap_Dtor_PROLOGUE); returns the address of the node's value (node+0xC)
void HashMap_Index_PROLOGUE_464110(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00464110 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00464116 push 0xFFFFFFFF
    Push(c, 0x33EC30u);  // 00464118 push 0x33EC30
    Push(c, c.eax);  // 0046411D push eax
    W32(c.fs_base, c.esp);  // 0046411E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 00464125 sub esp, 0x5C
    Push(c, c.esi);  // 00464128 push esi
    Push(c, c.edi);  // 00464129 push edi
    c.edi = R32(c.esp + 0x74u);  // 0046412A mov edi, [esp+0x74]
    Push(c, c.edi);  // 0046412E push edi
    c.eax = c.esp + 0x78u;  // 0046412F lea eax, [esp+0x78]
    Push(c, c.eax);  // 00464133 push eax
    c.esi = c.ecx;  // 00464134 mov esi, ecx
    CallAt(c, 0x0045E6D0, 0x0046413B);  // 00464136 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 0046413B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 0046413E mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 00464144 jnz 0x004641C2
        c.ecx = c.esp + 0x74u;  // 00464146 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0046414A push ecx
        c.edx = c.esp + 0x78u;  // 0046414B lea edx, [esp+0x78]
        Push(c, c.edx);  // 0046414F push edx
        c.ecx = c.esp + 0x18u;  // 00464150 lea ecx, [esp+0x18]
        CallAt(c, 0x0045F8B0, 0x00464159);  // 00464154 call 0x0045F8B0
        c.eax = R32(c.edi);  // 00464159 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 0046415B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0046415F push ecx
        c.ecx = c.esp + 0x40u;  // 00464160 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 00464164 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 0046416C mov [esp+0x3C], eax
        CallAt(c, 0x00460D40, 0x00464175);  // 00464170 call 0x00460D40
        c.edx = c.esp + 0x38u;  // 00464175 lea edx, [esp+0x38]
        Push(c, c.edx);  // 00464179 push edx
        c.eax = c.esp + 0xCu;  // 0046417A lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046417E push eax
        c.ecx = c.esi;  // 0046417F mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 00464181 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x00463270, 0x0046418B);  // 00464186 call 0x00463270
        c.esi = R32(c.eax);  // 0046418B mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 0046418D lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 00464191 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x0045EBE0, 0x0046419B);  // 00464196 call 0x0045EBE0
        c.ecx = c.esp + 0x10u;  // 0046419B lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0046419F mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x0045EBE0, 0x004641AC);  // 004641A7 call 0x0045EBE0
        c.edi = Pop(c);  // 004641AC pop edi
        c.eax = c.esi + 0xCu;  // 004641AD lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 004641B0 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 004641B1 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 004641B5 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 004641BC add esp, 0x68
        return Ret(c, 0x4);  // 004641BF ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 004641C2 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 004641C5 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 004641C9 pop edi
    c.esi = Pop(c);  // 004641CA pop esi
    W32(c.fs_base, c.ecx);  // 004641CB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 004641D2 add esp, 0x68
    return Ret(c, 0x4);  // 004641D5 ret 0x04
}

// HashMap_Index_PROLOGUE_4641E0 (004641E0): (ecx map, key*; ret 4) operator[]: the key looked up (0x45E6D0); when the found node is the end (+8), a pair of the key and an empty map (HashMap_Ctor_PROLOGUE_8, copied with 0x460E20) inserted (0x4634C0) and both temporaries destroyed (HashMap_Dtor_PROLOGUE_2); returns the address of the node's value (node+0xC)
void HashMap_Index_PROLOGUE_4641E0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004641E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004641E6 push 0xFFFFFFFF
    Push(c, 0x33EC50u);  // 004641E8 push 0x33EC50
    Push(c, c.eax);  // 004641ED push eax
    W32(c.fs_base, c.esp);  // 004641EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 004641F5 sub esp, 0x5C
    Push(c, c.esi);  // 004641F8 push esi
    Push(c, c.edi);  // 004641F9 push edi
    c.edi = R32(c.esp + 0x74u);  // 004641FA mov edi, [esp+0x74]
    Push(c, c.edi);  // 004641FE push edi
    c.eax = c.esp + 0x78u;  // 004641FF lea eax, [esp+0x78]
    Push(c, c.eax);  // 00464203 push eax
    c.esi = c.ecx;  // 00464204 mov esi, ecx
    CallAt(c, 0x0045E6D0, 0x0046420B);  // 00464206 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 0046420B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 0046420E mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 00464214 jnz 0x00464292
        c.ecx = c.esp + 0x74u;  // 00464216 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0046421A push ecx
        c.edx = c.esp + 0x78u;  // 0046421B lea edx, [esp+0x78]
        Push(c, c.edx);  // 0046421F push edx
        c.ecx = c.esp + 0x18u;  // 00464220 lea ecx, [esp+0x18]
        CallAt(c, 0x0045FC30, 0x00464229);  // 00464224 call 0x0045FC30
        c.eax = R32(c.edi);  // 00464229 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 0046422B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0046422F push ecx
        c.ecx = c.esp + 0x40u;  // 00464230 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 00464234 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 0046423C mov [esp+0x3C], eax
        CallAt(c, 0x00460E20, 0x00464245);  // 00464240 call 0x00460E20
        c.edx = c.esp + 0x38u;  // 00464245 lea edx, [esp+0x38]
        Push(c, c.edx);  // 00464249 push edx
        c.eax = c.esp + 0xCu;  // 0046424A lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046424E push eax
        c.ecx = c.esi;  // 0046424F mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 00464251 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x004634C0, 0x0046425B);  // 00464256 call 0x004634C0
        c.esi = R32(c.eax);  // 0046425B mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 0046425D lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 00464261 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x0045EC50, 0x0046426B);  // 00464266 call 0x0045EC50
        c.ecx = c.esp + 0x10u;  // 0046426B lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0046426F mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x0045EC50, 0x0046427C);  // 00464277 call 0x0045EC50
        c.edi = Pop(c);  // 0046427C pop edi
        c.eax = c.esi + 0xCu;  // 0046427D lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 00464280 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 00464281 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 00464285 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 0046428C add esp, 0x68
        return Ret(c, 0x4);  // 0046428F ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 00464292 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 00464295 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00464299 pop edi
    c.esi = Pop(c);  // 0046429A pop esi
    W32(c.fs_base, c.ecx);  // 0046429B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 004642A2 add esp, 0x68
    return Ret(c, 0x4);  // 004642A5 ret 0x04
}

// HashMap_Index_PROLOGUE_4642B0 (004642B0): (ecx map, key*; ret 4) operator[]: the key looked up (0x45E6D0); when the found node is the end (+8), a pair of the key and an empty map (HashMap_Ctor_PROLOGUE_7, copied with 0x460DB0) inserted (0x463710) and both temporaries destroyed (HashMap_Dtor_PROLOGUE); returns the address of the node's value (node+0xC)
void HashMap_Index_PROLOGUE_4642B0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004642B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004642B6 push 0xFFFFFFFF
    Push(c, 0x33EC70u);  // 004642B8 push 0x33EC70
    Push(c, c.eax);  // 004642BD push eax
    W32(c.fs_base, c.esp);  // 004642BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 004642C5 sub esp, 0x5C
    Push(c, c.esi);  // 004642C8 push esi
    Push(c, c.edi);  // 004642C9 push edi
    c.edi = R32(c.esp + 0x74u);  // 004642CA mov edi, [esp+0x74]
    Push(c, c.edi);  // 004642CE push edi
    c.eax = c.esp + 0x78u;  // 004642CF lea eax, [esp+0x78]
    Push(c, c.eax);  // 004642D3 push eax
    c.esi = c.ecx;  // 004642D4 mov esi, ecx
    CallAt(c, 0x0045E6D0, 0x004642DB);  // 004642D6 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 004642DB mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 004642DE mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 004642E4 jnz 0x00464362
        c.ecx = c.esp + 0x74u;  // 004642E6 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 004642EA push ecx
        c.edx = c.esp + 0x78u;  // 004642EB lea edx, [esp+0x78]
        Push(c, c.edx);  // 004642EF push edx
        c.ecx = c.esp + 0x18u;  // 004642F0 lea ecx, [esp+0x18]
        CallAt(c, 0x0045FBB0, 0x004642F9);  // 004642F4 call 0x0045FBB0
        c.eax = R32(c.edi);  // 004642F9 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 004642FB lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004642FF push ecx
        c.ecx = c.esp + 0x40u;  // 00464300 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 00464304 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 0046430C mov [esp+0x3C], eax
        CallAt(c, 0x00460DB0, 0x00464315);  // 00464310 call 0x00460DB0
        c.edx = c.esp + 0x38u;  // 00464315 lea edx, [esp+0x38]
        Push(c, c.edx);  // 00464319 push edx
        c.eax = c.esp + 0xCu;  // 0046431A lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046431E push eax
        c.ecx = c.esi;  // 0046431F mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 00464321 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x00463710, 0x0046432B);  // 00464326 call 0x00463710
        c.esi = R32(c.eax);  // 0046432B mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 0046432D lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 00464331 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x0045EBE0, 0x0046433B);  // 00464336 call 0x0045EBE0
        c.ecx = c.esp + 0x10u;  // 0046433B lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0046433F mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x0045EBE0, 0x0046434C);  // 00464347 call 0x0045EBE0
        c.edi = Pop(c);  // 0046434C pop edi
        c.eax = c.esi + 0xCu;  // 0046434D lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 00464350 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 00464351 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 00464355 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 0046435C add esp, 0x68
        return Ret(c, 0x4);  // 0046435F ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 00464362 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 00464365 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00464369 pop edi
    c.esi = Pop(c);  // 0046436A pop esi
    W32(c.fs_base, c.ecx);  // 0046436B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 00464372 add esp, 0x68
    return Ret(c, 0x4);  // 00464375 ret 0x04
}

// HashMap_Index_PROLOGUE_464380 (00464380): (ecx map, key*; ret 4) operator[]: the key looked up (0x45E6D0); when the found node is the end (+8), a pair of the key and an empty map (HashMap_Ctor_PROLOGUE_9, copied with 0x460E90) inserted (0x4639E0) and both temporaries destroyed (HashMap_Dtor_PROLOGUE_6); returns the address of the node's value (node+0xC)
void HashMap_Index_PROLOGUE_464380(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00464380 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00464386 push 0xFFFFFFFF
    Push(c, 0x33EC90u);  // 00464388 push 0x33EC90
    Push(c, c.eax);  // 0046438D push eax
    W32(c.fs_base, c.esp);  // 0046438E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 00464395 sub esp, 0x5C
    Push(c, c.esi);  // 00464398 push esi
    Push(c, c.edi);  // 00464399 push edi
    c.edi = R32(c.esp + 0x74u);  // 0046439A mov edi, [esp+0x74]
    Push(c, c.edi);  // 0046439E push edi
    c.eax = c.esp + 0x78u;  // 0046439F lea eax, [esp+0x78]
    Push(c, c.eax);  // 004643A3 push eax
    c.esi = c.ecx;  // 004643A4 mov esi, ecx
    CallAt(c, 0x0045E6D0, 0x004643AB);  // 004643A6 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 004643AB mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 004643AE mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 004643B4 jnz 0x00464432
        c.ecx = c.esp + 0x74u;  // 004643B6 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 004643BA push ecx
        c.edx = c.esp + 0x78u;  // 004643BB lea edx, [esp+0x78]
        Push(c, c.edx);  // 004643BF push edx
        c.ecx = c.esp + 0x18u;  // 004643C0 lea ecx, [esp+0x18]
        CallAt(c, 0x0045FCB0, 0x004643C9);  // 004643C4 call 0x0045FCB0
        c.eax = R32(c.edi);  // 004643C9 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 004643CB lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004643CF push ecx
        c.ecx = c.esp + 0x40u;  // 004643D0 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 004643D4 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 004643DC mov [esp+0x3C], eax
        CallAt(c, 0x00460E90, 0x004643E5);  // 004643E0 call 0x00460E90
        c.edx = c.esp + 0x38u;  // 004643E5 lea edx, [esp+0x38]
        Push(c, c.edx);  // 004643E9 push edx
        c.eax = c.esp + 0xCu;  // 004643EA lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004643EE push eax
        c.ecx = c.esi;  // 004643EF mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 004643F1 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x004639E0, 0x004643FB);  // 004643F6 call 0x004639E0
        c.esi = R32(c.eax);  // 004643FB mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 004643FD lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 00464401 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x00460F10, 0x0046440B);  // 00464406 call 0x00460F10
        c.ecx = c.esp + 0x10u;  // 0046440B lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0046440F mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x00460F10, 0x0046441C);  // 00464417 call 0x00460F10
        c.edi = Pop(c);  // 0046441C pop edi
        c.eax = c.esi + 0xCu;  // 0046441D lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 00464420 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 00464421 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 00464425 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 0046442C add esp, 0x68
        return Ret(c, 0x4);  // 0046442F ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 00464432 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 00464435 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00464439 pop edi
    c.esi = Pop(c);  // 0046443A pop esi
    W32(c.fs_base, c.ecx);  // 0046443B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 00464442 add esp, 0x68
    return Ret(c, 0x4);  // 00464445 ret 0x04
}

// StaticHashMap_921CD4_CreateOrDestroy (00464490): (byte destroy) with destroy 0 and no map at [0x00921CD4] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921CCC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921CD4] cleared and the count lowered; otherwise nothing
void StaticHashMap_921CD4_CreateOrDestroy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00464490 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00464496 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0046449A push 0xFFFFFFFF
    Push(c, 0x33ED8Bu);  // 0046449C push 0x33ED8B
    Push(c, c.eax);  // 004644A1 push eax
    c.eax = R32(0x921CD4u);  // 004644A2 mov eax, [0x00921CD4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004644A9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004644B0 push esi
    if (ua == 0) {  // 004644B1 jnz 0x004644FE
        if ((c.ecx & 0xFF) != 0) goto loc_00464528;  // 004644B5 jnz 0x00464528
        Push(c, 0x4u);  // 004644B7 push 0x04
        Push(c, 0x28u);  // 004644B9 push 0x28
        CallAt(c, 0x002FB3D0, 0x004644C0);  // 004644BB call 0x002FB3D0
        c.esi = c.eax;  // 004644C0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004644C2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004644C5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004644CB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004644D3 jz 0x004644F1
            c.eax = c.esp + 0x14u;  // 004644D5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004644D9 push eax
            c.ecx = c.esp + 0x18u;  // 004644DA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004644DE push ecx
            c.ecx = c.esi;  // 004644DF mov ecx, esi
            CallAt(c, 0x00461FE0, 0x004644E6);  // 004644E1 call 0x00461FE0
            c.ecx = R32(0x921CCCu);  // 004644E6 mov ecx, [0x00921CCC]
            c.eax = c.esi;  // 004644EC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004644EE inc ecx
            goto loc_0046451D;  // 004644EF jmp 0x0046451D
        }
        c.ecx = R32(0x921CCCu);  // 004644F1 mov ecx, [0x00921CCC]
        c.esi = 0u;  // 004644F7 xor esi, esi
        c.eax = c.esi;  // 004644F9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004644FB inc ecx
        goto loc_0046451D;  // 004644FC jmp 0x0046451D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00464528;  // 00464500 jz 0x00464528
    c.ecx = c.eax;  // 00464502 mov ecx, eax
    c.esi = c.eax;  // 00464504 mov esi, eax
    CallAt(c, 0x00461DB0, 0x0046450B);  // 00464506 call 0x00461DB0
    Push(c, c.esi);  // 0046450B push esi
    CallAt(c, 0x002F5E10, 0x00464511);  // 0046450C call 0x002F5E10
    c.ecx = R32(0x921CCCu);  // 00464511 mov ecx, [0x00921CCC]
    c.esp = c.esp + 0x4u;  // 00464517 add esp, 0x04
    c.eax = 0u;  // 0046451A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0046451C dec ecx
loc_0046451D:
    W32(0x921CD4u, c.eax);  // 0046451D mov [0x00921CD4], eax
    W32(0x921CCCu, c.ecx);  // 00464522 mov [0x00921CCC], ecx
loc_00464528:
    c.ecx = R32(c.esp + 0x4u);  // 00464528 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0046452C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00464533 pop esi
    c.esp = c.esp + 0xCu;  // 00464534 add esp, 0x0C
    return Ret(c);  // 00464537 ret
}

// StaticHashMap_921CD8_CreateOrDestroy (00464540): (byte destroy) with destroy 0 and no map at [0x00921CD8] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_19) and stored there, the live count [0x921CCC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_11), freed (0x2F5E10), [0x00921CD8] cleared and the count lowered; otherwise nothing
void StaticHashMap_921CD8_CreateOrDestroy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00464540 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00464546 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0046454A push 0xFFFFFFFF
    Push(c, 0x33ED8Bu);  // 0046454C push 0x33ED8B
    Push(c, c.eax);  // 00464551 push eax
    c.eax = R32(0x921CD8u);  // 00464552 mov eax, [0x00921CD8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00464559 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00464560 push esi
    if (ua == 0) {  // 00464561 jnz 0x004645AE
        if ((c.ecx & 0xFF) != 0) goto loc_004645D8;  // 00464565 jnz 0x004645D8
        Push(c, 0x4u);  // 00464567 push 0x04
        Push(c, 0x28u);  // 00464569 push 0x28
        CallAt(c, 0x002FB3D0, 0x00464570);  // 0046456B call 0x002FB3D0
        c.esi = c.eax;  // 00464570 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00464572 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00464575 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0046457B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00464583 jz 0x004645A1
            c.eax = c.esp + 0x14u;  // 00464585 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00464589 push eax
            c.ecx = c.esp + 0x18u;  // 0046458A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0046458E push ecx
            c.ecx = c.esi;  // 0046458F mov ecx, esi
            CallAt(c, 0x00462060, 0x00464596);  // 00464591 call 0x00462060
            c.ecx = R32(0x921CCCu);  // 00464596 mov ecx, [0x00921CCC]
            c.eax = c.esi;  // 0046459C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0046459E inc ecx
            goto loc_004645CD;  // 0046459F jmp 0x004645CD
        }
        c.ecx = R32(0x921CCCu);  // 004645A1 mov ecx, [0x00921CCC]
        c.esi = 0u;  // 004645A7 xor esi, esi
        c.eax = c.esi;  // 004645A9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004645AB inc ecx
        goto loc_004645CD;  // 004645AC jmp 0x004645CD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004645D8;  // 004645B0 jz 0x004645D8
    c.ecx = c.eax;  // 004645B2 mov ecx, eax
    c.esi = c.eax;  // 004645B4 mov esi, eax
    CallAt(c, 0x00461E20, 0x004645BB);  // 004645B6 call 0x00461E20
    Push(c, c.esi);  // 004645BB push esi
    CallAt(c, 0x002F5E10, 0x004645C1);  // 004645BC call 0x002F5E10
    c.ecx = R32(0x921CCCu);  // 004645C1 mov ecx, [0x00921CCC]
    c.esp = c.esp + 0x4u;  // 004645C7 add esp, 0x04
    c.eax = 0u;  // 004645CA xor eax, eax
    c.ecx = c.ecx - 1u;  // 004645CC dec ecx
loc_004645CD:
    W32(0x921CD8u, c.eax);  // 004645CD mov [0x00921CD8], eax
    W32(0x921CCCu, c.ecx);  // 004645D2 mov [0x00921CCC], ecx
loc_004645D8:
    c.ecx = R32(c.esp + 0x4u);  // 004645D8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004645DC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004645E3 pop esi
    c.esp = c.esp + 0xCu;  // 004645E4 add esp, 0x0C
    return Ret(c);  // 004645E7 ret
}

// StaticHashMap_921CDC_CreateOrDestroy (004645F0): (byte destroy) with destroy 0 and no map at [0x00921CDC] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_20) and stored there, the live count [0x921CCC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_12), freed (0x2F5E10), [0x00921CDC] cleared and the count lowered; otherwise nothing
void StaticHashMap_921CDC_CreateOrDestroy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004645F0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004645F6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004645FA push 0xFFFFFFFF
    Push(c, 0x33ED8Bu);  // 004645FC push 0x33ED8B
    Push(c, c.eax);  // 00464601 push eax
    c.eax = R32(0x921CDCu);  // 00464602 mov eax, [0x00921CDC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00464609 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00464610 push esi
    if (ua == 0) {  // 00464611 jnz 0x0046465E
        if ((c.ecx & 0xFF) != 0) goto loc_00464688;  // 00464615 jnz 0x00464688
        Push(c, 0x4u);  // 00464617 push 0x04
        Push(c, 0x28u);  // 00464619 push 0x28
        CallAt(c, 0x002FB3D0, 0x00464620);  // 0046461B call 0x002FB3D0
        c.esi = c.eax;  // 00464620 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00464622 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00464625 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0046462B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00464633 jz 0x00464651
            c.eax = c.esp + 0x14u;  // 00464635 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00464639 push eax
            c.ecx = c.esp + 0x18u;  // 0046463A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0046463E push ecx
            c.ecx = c.esi;  // 0046463F mov ecx, esi
            CallAt(c, 0x004620E0, 0x00464646);  // 00464641 call 0x004620E0
            c.ecx = R32(0x921CCCu);  // 00464646 mov ecx, [0x00921CCC]
            c.eax = c.esi;  // 0046464C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0046464E inc ecx
            goto loc_0046467D;  // 0046464F jmp 0x0046467D
        }
        c.ecx = R32(0x921CCCu);  // 00464651 mov ecx, [0x00921CCC]
        c.esi = 0u;  // 00464657 xor esi, esi
        c.eax = c.esi;  // 00464659 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0046465B inc ecx
        goto loc_0046467D;  // 0046465C jmp 0x0046467D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00464688;  // 00464660 jz 0x00464688
    c.ecx = c.eax;  // 00464662 mov ecx, eax
    c.esi = c.eax;  // 00464664 mov esi, eax
    CallAt(c, 0x00461E90, 0x0046466B);  // 00464666 call 0x00461E90
    Push(c, c.esi);  // 0046466B push esi
    CallAt(c, 0x002F5E10, 0x00464671);  // 0046466C call 0x002F5E10
    c.ecx = R32(0x921CCCu);  // 00464671 mov ecx, [0x00921CCC]
    c.esp = c.esp + 0x4u;  // 00464677 add esp, 0x04
    c.eax = 0u;  // 0046467A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0046467C dec ecx
loc_0046467D:
    W32(0x921CDCu, c.eax);  // 0046467D mov [0x00921CDC], eax
    W32(0x921CCCu, c.ecx);  // 00464682 mov [0x00921CCC], ecx
loc_00464688:
    c.ecx = R32(c.esp + 0x4u);  // 00464688 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0046468C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00464693 pop esi
    c.esp = c.esp + 0xCu;  // 00464694 add esp, 0x0C
    return Ret(c);  // 00464697 ret
}

// StaticHashMap_921CE0_CreateOrDestroy (004646A0): (byte destroy) with destroy 0 and no map at [0x00921CE0] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_21) and stored there, the live count [0x921CCC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_13), freed (0x2F5E10), [0x00921CE0] cleared and the count lowered; otherwise nothing
void StaticHashMap_921CE0_CreateOrDestroy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004646A0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004646A6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004646AA push 0xFFFFFFFF
    Push(c, 0x33ED8Bu);  // 004646AC push 0x33ED8B
    Push(c, c.eax);  // 004646B1 push eax
    c.eax = R32(0x921CE0u);  // 004646B2 mov eax, [0x00921CE0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004646B9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004646C0 push esi
    if (ua == 0) {  // 004646C1 jnz 0x0046470E
        if ((c.ecx & 0xFF) != 0) goto loc_00464738;  // 004646C5 jnz 0x00464738
        Push(c, 0x4u);  // 004646C7 push 0x04
        Push(c, 0x28u);  // 004646C9 push 0x28
        CallAt(c, 0x002FB3D0, 0x004646D0);  // 004646CB call 0x002FB3D0
        c.esi = c.eax;  // 004646D0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004646D2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004646D5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004646DB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004646E3 jz 0x00464701
            c.eax = c.esp + 0x14u;  // 004646E5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004646E9 push eax
            c.ecx = c.esp + 0x18u;  // 004646EA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004646EE push ecx
            c.ecx = c.esi;  // 004646EF mov ecx, esi
            CallAt(c, 0x00462160, 0x004646F6);  // 004646F1 call 0x00462160
            c.ecx = R32(0x921CCCu);  // 004646F6 mov ecx, [0x00921CCC]
            c.eax = c.esi;  // 004646FC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004646FE inc ecx
            goto loc_0046472D;  // 004646FF jmp 0x0046472D
        }
        c.ecx = R32(0x921CCCu);  // 00464701 mov ecx, [0x00921CCC]
        c.esi = 0u;  // 00464707 xor esi, esi
        c.eax = c.esi;  // 00464709 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0046470B inc ecx
        goto loc_0046472D;  // 0046470C jmp 0x0046472D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00464738;  // 00464710 jz 0x00464738
    c.ecx = c.eax;  // 00464712 mov ecx, eax
    c.esi = c.eax;  // 00464714 mov esi, eax
    CallAt(c, 0x00461F00, 0x0046471B);  // 00464716 call 0x00461F00
    Push(c, c.esi);  // 0046471B push esi
    CallAt(c, 0x002F5E10, 0x00464721);  // 0046471C call 0x002F5E10
    c.ecx = R32(0x921CCCu);  // 00464721 mov ecx, [0x00921CCC]
    c.esp = c.esp + 0x4u;  // 00464727 add esp, 0x04
    c.eax = 0u;  // 0046472A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0046472C dec ecx
loc_0046472D:
    W32(0x921CE0u, c.eax);  // 0046472D mov [0x00921CE0], eax
    W32(0x921CCCu, c.ecx);  // 00464732 mov [0x00921CCC], ecx
loc_00464738:
    c.ecx = R32(c.esp + 0x4u);  // 00464738 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0046473C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00464743 pop esi
    c.esp = c.esp + 0xCu;  // 00464744 add esp, 0x0C
    return Ret(c);  // 00464747 ret
}

// StaticHashMap_921CE4_CreateOrDestroy (00464750): (byte destroy) with destroy 0 and no map at [0x00921CE4] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_18) and stored there, the live count [0x921CCC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_10), freed (0x2F5E10), [0x00921CE4] cleared and the count lowered; otherwise nothing
void StaticHashMap_921CE4_CreateOrDestroy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00464750 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00464756 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0046475A push 0xFFFFFFFF
    Push(c, 0x33ED8Bu);  // 0046475C push 0x33ED8B
    Push(c, c.eax);  // 00464761 push eax
    c.eax = R32(0x921CE4u);  // 00464762 mov eax, [0x00921CE4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00464769 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00464770 push esi
    if (ua == 0) {  // 00464771 jnz 0x004647BE
        if ((c.ecx & 0xFF) != 0) goto loc_004647E8;  // 00464775 jnz 0x004647E8
        Push(c, 0x4u);  // 00464777 push 0x04
        Push(c, 0x28u);  // 00464779 push 0x28
        CallAt(c, 0x002FB3D0, 0x00464780);  // 0046477B call 0x002FB3D0
        c.esi = c.eax;  // 00464780 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00464782 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00464785 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0046478B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00464793 jz 0x004647B1
            c.eax = c.esp + 0x14u;  // 00464795 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00464799 push eax
            c.ecx = c.esp + 0x18u;  // 0046479A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0046479E push ecx
            c.ecx = c.esi;  // 0046479F mov ecx, esi
            CallAt(c, 0x00461FE0, 0x004647A6);  // 004647A1 call 0x00461FE0
            c.ecx = R32(0x921CCCu);  // 004647A6 mov ecx, [0x00921CCC]
            c.eax = c.esi;  // 004647AC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004647AE inc ecx
            goto loc_004647DD;  // 004647AF jmp 0x004647DD
        }
        c.ecx = R32(0x921CCCu);  // 004647B1 mov ecx, [0x00921CCC]
        c.esi = 0u;  // 004647B7 xor esi, esi
        c.eax = c.esi;  // 004647B9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004647BB inc ecx
        goto loc_004647DD;  // 004647BC jmp 0x004647DD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004647E8;  // 004647C0 jz 0x004647E8
    c.ecx = c.eax;  // 004647C2 mov ecx, eax
    c.esi = c.eax;  // 004647C4 mov esi, eax
    CallAt(c, 0x00461DB0, 0x004647CB);  // 004647C6 call 0x00461DB0
    Push(c, c.esi);  // 004647CB push esi
    CallAt(c, 0x002F5E10, 0x004647D1);  // 004647CC call 0x002F5E10
    c.ecx = R32(0x921CCCu);  // 004647D1 mov ecx, [0x00921CCC]
    c.esp = c.esp + 0x4u;  // 004647D7 add esp, 0x04
    c.eax = 0u;  // 004647DA xor eax, eax
    c.ecx = c.ecx - 1u;  // 004647DC dec ecx
loc_004647DD:
    W32(0x921CE4u, c.eax);  // 004647DD mov [0x00921CE4], eax
    W32(0x921CCCu, c.ecx);  // 004647E2 mov [0x00921CCC], ecx
loc_004647E8:
    c.ecx = R32(c.esp + 0x4u);  // 004647E8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004647EC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004647F3 pop esi
    c.esp = c.esp + 0xCu;  // 004647F4 add esp, 0x0C
    return Ret(c);  // 004647F7 ret
}

// StaticHashMap_921CE8_CreateOrDestroy (00464800): (byte destroy) with destroy 0 and no map at [0x00921CE8] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_19) and stored there, the live count [0x921CCC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_11), freed (0x2F5E10), [0x00921CE8] cleared and the count lowered; otherwise nothing
void StaticHashMap_921CE8_CreateOrDestroy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00464800 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00464806 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0046480A push 0xFFFFFFFF
    Push(c, 0x33ED8Bu);  // 0046480C push 0x33ED8B
    Push(c, c.eax);  // 00464811 push eax
    c.eax = R32(0x921CE8u);  // 00464812 mov eax, [0x00921CE8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00464819 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00464820 push esi
    if (ua == 0) {  // 00464821 jnz 0x0046486E
        if ((c.ecx & 0xFF) != 0) goto loc_00464898;  // 00464825 jnz 0x00464898
        Push(c, 0x4u);  // 00464827 push 0x04
        Push(c, 0x28u);  // 00464829 push 0x28
        CallAt(c, 0x002FB3D0, 0x00464830);  // 0046482B call 0x002FB3D0
        c.esi = c.eax;  // 00464830 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00464832 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00464835 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0046483B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00464843 jz 0x00464861
            c.eax = c.esp + 0x14u;  // 00464845 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00464849 push eax
            c.ecx = c.esp + 0x18u;  // 0046484A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0046484E push ecx
            c.ecx = c.esi;  // 0046484F mov ecx, esi
            CallAt(c, 0x00462060, 0x00464856);  // 00464851 call 0x00462060
            c.ecx = R32(0x921CCCu);  // 00464856 mov ecx, [0x00921CCC]
            c.eax = c.esi;  // 0046485C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0046485E inc ecx
            goto loc_0046488D;  // 0046485F jmp 0x0046488D
        }
        c.ecx = R32(0x921CCCu);  // 00464861 mov ecx, [0x00921CCC]
        c.esi = 0u;  // 00464867 xor esi, esi
        c.eax = c.esi;  // 00464869 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0046486B inc ecx
        goto loc_0046488D;  // 0046486C jmp 0x0046488D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00464898;  // 00464870 jz 0x00464898
    c.ecx = c.eax;  // 00464872 mov ecx, eax
    c.esi = c.eax;  // 00464874 mov esi, eax
    CallAt(c, 0x00461E20, 0x0046487B);  // 00464876 call 0x00461E20
    Push(c, c.esi);  // 0046487B push esi
    CallAt(c, 0x002F5E10, 0x00464881);  // 0046487C call 0x002F5E10
    c.ecx = R32(0x921CCCu);  // 00464881 mov ecx, [0x00921CCC]
    c.esp = c.esp + 0x4u;  // 00464887 add esp, 0x04
    c.eax = 0u;  // 0046488A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0046488C dec ecx
loc_0046488D:
    W32(0x921CE8u, c.eax);  // 0046488D mov [0x00921CE8], eax
    W32(0x921CCCu, c.ecx);  // 00464892 mov [0x00921CCC], ecx
loc_00464898:
    c.ecx = R32(c.esp + 0x4u);  // 00464898 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0046489C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004648A3 pop esi
    c.esp = c.esp + 0xCu;  // 004648A4 add esp, 0x0C
    return Ret(c);  // 004648A7 ret
}

// StaticHashMap_921CEC_CreateOrDestroy (004648B0): (byte destroy) with destroy 0 and no map at [0x00921CEC] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_20) and stored there, the live count [0x921CCC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_12), freed (0x2F5E10), [0x00921CEC] cleared and the count lowered; otherwise nothing
void StaticHashMap_921CEC_CreateOrDestroy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004648B0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004648B6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004648BA push 0xFFFFFFFF
    Push(c, 0x33ED8Bu);  // 004648BC push 0x33ED8B
    Push(c, c.eax);  // 004648C1 push eax
    c.eax = R32(0x921CECu);  // 004648C2 mov eax, [0x00921CEC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004648C9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004648D0 push esi
    if (ua == 0) {  // 004648D1 jnz 0x0046491E
        if ((c.ecx & 0xFF) != 0) goto loc_00464948;  // 004648D5 jnz 0x00464948
        Push(c, 0x4u);  // 004648D7 push 0x04
        Push(c, 0x28u);  // 004648D9 push 0x28
        CallAt(c, 0x002FB3D0, 0x004648E0);  // 004648DB call 0x002FB3D0
        c.esi = c.eax;  // 004648E0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004648E2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004648E5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004648EB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004648F3 jz 0x00464911
            c.eax = c.esp + 0x14u;  // 004648F5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004648F9 push eax
            c.ecx = c.esp + 0x18u;  // 004648FA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004648FE push ecx
            c.ecx = c.esi;  // 004648FF mov ecx, esi
            CallAt(c, 0x004620E0, 0x00464906);  // 00464901 call 0x004620E0
            c.ecx = R32(0x921CCCu);  // 00464906 mov ecx, [0x00921CCC]
            c.eax = c.esi;  // 0046490C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0046490E inc ecx
            goto loc_0046493D;  // 0046490F jmp 0x0046493D
        }
        c.ecx = R32(0x921CCCu);  // 00464911 mov ecx, [0x00921CCC]
        c.esi = 0u;  // 00464917 xor esi, esi
        c.eax = c.esi;  // 00464919 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0046491B inc ecx
        goto loc_0046493D;  // 0046491C jmp 0x0046493D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00464948;  // 00464920 jz 0x00464948
    c.ecx = c.eax;  // 00464922 mov ecx, eax
    c.esi = c.eax;  // 00464924 mov esi, eax
    CallAt(c, 0x00461E90, 0x0046492B);  // 00464926 call 0x00461E90
    Push(c, c.esi);  // 0046492B push esi
    CallAt(c, 0x002F5E10, 0x00464931);  // 0046492C call 0x002F5E10
    c.ecx = R32(0x921CCCu);  // 00464931 mov ecx, [0x00921CCC]
    c.esp = c.esp + 0x4u;  // 00464937 add esp, 0x04
    c.eax = 0u;  // 0046493A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0046493C dec ecx
loc_0046493D:
    W32(0x921CECu, c.eax);  // 0046493D mov [0x00921CEC], eax
    W32(0x921CCCu, c.ecx);  // 00464942 mov [0x00921CCC], ecx
loc_00464948:
    c.ecx = R32(c.esp + 0x4u);  // 00464948 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0046494C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00464953 pop esi
    c.esp = c.esp + 0xCu;  // 00464954 add esp, 0x0C
    return Ret(c);  // 00464957 ret
}

// StaticHashMap_921CF0_CreateOrDestroy (00464960): (byte destroy) with destroy 0 and no map at [0x00921CF0] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_22) and stored there, the live count [0x921CCC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_14), freed (0x2F5E10), [0x00921CF0] cleared and the count lowered; otherwise nothing
void StaticHashMap_921CF0_CreateOrDestroy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00464960 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00464966 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0046496A push 0xFFFFFFFF
    Push(c, 0x33ED8Bu);  // 0046496C push 0x33ED8B
    Push(c, c.eax);  // 00464971 push eax
    c.eax = R32(0x921CF0u);  // 00464972 mov eax, [0x00921CF0]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00464979 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00464980 push esi
    if (ua == 0) {  // 00464981 jnz 0x004649CE
        if ((c.ecx & 0xFF) != 0) goto loc_004649F8;  // 00464985 jnz 0x004649F8
        Push(c, 0x4u);  // 00464987 push 0x04
        Push(c, 0x28u);  // 00464989 push 0x28
        CallAt(c, 0x002FB3D0, 0x00464990);  // 0046498B call 0x002FB3D0
        c.esi = c.eax;  // 00464990 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00464992 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00464995 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0046499B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004649A3 jz 0x004649C1
            c.eax = c.esp + 0x14u;  // 004649A5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004649A9 push eax
            c.ecx = c.esp + 0x18u;  // 004649AA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004649AE push ecx
            c.ecx = c.esi;  // 004649AF mov ecx, esi
            CallAt(c, 0x004621E0, 0x004649B6);  // 004649B1 call 0x004621E0
            c.ecx = R32(0x921CCCu);  // 004649B6 mov ecx, [0x00921CCC]
            c.eax = c.esi;  // 004649BC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004649BE inc ecx
            goto loc_004649ED;  // 004649BF jmp 0x004649ED
        }
        c.ecx = R32(0x921CCCu);  // 004649C1 mov ecx, [0x00921CCC]
        c.esi = 0u;  // 004649C7 xor esi, esi
        c.eax = c.esi;  // 004649C9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004649CB inc ecx
        goto loc_004649ED;  // 004649CC jmp 0x004649ED
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004649F8;  // 004649D0 jz 0x004649F8
    c.ecx = c.eax;  // 004649D2 mov ecx, eax
    c.esi = c.eax;  // 004649D4 mov esi, eax
    CallAt(c, 0x00461F70, 0x004649DB);  // 004649D6 call 0x00461F70
    Push(c, c.esi);  // 004649DB push esi
    CallAt(c, 0x002F5E10, 0x004649E1);  // 004649DC call 0x002F5E10
    c.ecx = R32(0x921CCCu);  // 004649E1 mov ecx, [0x00921CCC]
    c.esp = c.esp + 0x4u;  // 004649E7 add esp, 0x04
    c.eax = 0u;  // 004649EA xor eax, eax
    c.ecx = c.ecx - 1u;  // 004649EC dec ecx
loc_004649ED:
    W32(0x921CF0u, c.eax);  // 004649ED mov [0x00921CF0], eax
    W32(0x921CCCu, c.ecx);  // 004649F2 mov [0x00921CCC], ecx
loc_004649F8:
    c.ecx = R32(c.esp + 0x4u);  // 004649F8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004649FC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00464A03 pop esi
    c.esp = c.esp + 0xCu;  // 00464A04 add esp, 0x0C
    return Ret(c);  // 00464A07 ret
}

// StaticHashMap_00921CD4_SetString (00464D00): (key0, key1, script string by value) the map at [0x921CD4] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921CCC] raised), then the string copied (0x11D5E0) and stored under the key (HashMap_SetString_PROLOGUE); the by-value string released (0x11D640)
void StaticHashMap_00921CD4_SetString(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00464D00 push 0xFFFFFFFF
    Push(c, 0x33ED33u);  // 00464D02 push 0x33ED33
    c.eax = R32(c.fs_base);  // 00464D07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00464D0D push eax
    W32(c.fs_base, c.esp);  // 00464D0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00464D15 sub esp, 0x08
    Push(c, c.esi);  // 00464D18 push esi
    c.eax = R32(0x921CD4u);  // 00464D19 mov eax, [0x00921CD4]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 00464D20 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_00464D73;  // 00464D28 jnz 0x00464D73
    Push(c, 0x4u);  // 00464D2A push 0x04
    Push(c, 0x28u);  // 00464D2C push 0x28
    CallAt(c, 0x002FB3D0, 0x00464D33);  // 00464D2E call 0x002FB3D0
    c.esi = c.eax;  // 00464D33 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00464D35 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 00464D38 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00464D3E mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 00464D43 jz 0x00464D5A
        c.eax = c.esp + 0x7u;  // 00464D45 lea eax, [esp+0x07]
        Push(c, c.eax);  // 00464D49 push eax
        c.ecx = c.esp + 0xBu;  // 00464D4A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 00464D4E push ecx
        c.ecx = c.esi;  // 00464D4F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00464D56);  // 00464D51 call 0x00461FE0
        c.eax = c.esi;  // 00464D56 mov eax, esi
        goto loc_00464D5C;  // 00464D58 jmp 0x00464D5C
    }
    c.eax = 0u;  // 00464D5A xor eax, eax
loc_00464D5C:
    c.ecx = R32(0x921CCCu);  // 00464D5C mov ecx, [0x00921CCC]
    c.ecx = c.ecx + 1u;  // 00464D62 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00464D63 mov byte ptr [esp+0x14], 0x00
    W32(0x921CD4u, c.eax);  // 00464D68 mov [0x00921CD4], eax
    W32(0x921CCCu, c.ecx);  // 00464D6D mov [0x00921CCC], ecx
loc_00464D73:
    Push(c, c.ecx);  // 00464D73 push ecx
    c.edx = c.esp + 0x28u;  // 00464D74 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 00464D78 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00464D7A mov [esp+0x0C], esp
    Push(c, c.edx);  // 00464D7E push edx
    c.esi = c.eax;  // 00464D7F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x00464D86);  // 00464D81 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 00464D86 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 00464D8A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 00464D8E push eax
    Push(c, c.ecx);  // 00464D8F push ecx
    c.ecx = c.esi;  // 00464D90 mov ecx, esi
    CallAt(c, 0x00464A90, 0x00464D97);  // 00464D92 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 00464D97 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00464D9B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00464DA8);  // 00464DA3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00464DA8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00464DAC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00464DB3 pop esi
    c.esp = c.esp + 0x14u;  // 00464DB4 add esp, 0x14
    return Ret(c);  // 00464DB7 ret
}

// StaticHashMap_00921CD4_Get (00464DC0): (out*, key0, key1) the map at [0x921CD4] made when missing (0x2FB3D0, HashMap_Ctor_PROLOGUE_18, the live count [0x921CCC] raised), then the value under the key read into out (0x45E7B0, ecx the map); returns out
void StaticHashMap_00921CD4_Get(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00464DC0 push 0xFFFFFFFF
    Push(c, 0x33ED4Bu);  // 00464DC2 push 0x33ED4B
    c.eax = R32(c.fs_base);  // 00464DC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00464DCD push eax
    W32(c.fs_base, c.esp);  // 00464DCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00464DD5 push ecx
    W32(c.esp, 0x0u);  // 00464DD6 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921CD4u);  // 00464DDD mov ecx, [0x00921CD4]
    ua = c.ecx;
    Push(c, c.esi);  // 00464DE5 push esi
    if (ua != 0) goto loc_00464E36;  // 00464DE6 jnz 0x00464E36
    Push(c, 0x4u);  // 00464DE8 push 0x04
    Push(c, 0x28u);  // 00464DEA push 0x28
    CallAt(c, 0x002FB3D0, 0x00464DF1);  // 00464DEC call 0x002FB3D0
    c.esi = c.eax;  // 00464DF1 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00464DF3 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 00464DF6 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 00464DFC mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00464E04 jz 0x00464E1B
        c.eax = c.esp + 0x18u;  // 00464E06 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00464E0A push eax
        c.ecx = c.esp + 0x1Cu;  // 00464E0B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00464E0F push ecx
        c.ecx = c.esi;  // 00464E10 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00464E17);  // 00464E12 call 0x00461FE0
        c.ecx = c.esi;  // 00464E17 mov ecx, esi
        goto loc_00464E1D;  // 00464E19 jmp 0x00464E1D
    }
    c.ecx = 0u;  // 00464E1B xor ecx, ecx
loc_00464E1D:
    c.eax = R32(0x921CCCu);  // 00464E1D mov eax, [0x00921CCC]
    c.eax = c.eax + 1u;  // 00464E22 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00464E23 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921CD4u, c.ecx);  // 00464E2B mov [0x00921CD4], ecx
    W32(0x921CCCu, c.eax);  // 00464E31 mov [0x00921CCC], eax
loc_00464E36:
    c.edx = R32(c.esp + 0x20u);  // 00464E36 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 00464E3A mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 00464E3E mov esi, [esp+0x18]
    Push(c, c.edx);  // 00464E42 push edx
    Push(c, c.eax);  // 00464E43 push eax
    Push(c, c.esi);  // 00464E44 push esi
    CallAt(c, 0x0045E7B0, 0x00464E4A);  // 00464E45 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 00464E4A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00464E4E mov eax, esi
    c.esi = Pop(c);  // 00464E50 pop esi
    W32(c.fs_base, c.ecx);  // 00464E51 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00464E58 add esp, 0x10
    return Ret(c);  // 00464E5B ret
}

// StaticHashMap_00921CE4_SetString (00464FC0): (key0, key1, script string by value) as 0x464D00 for the map at [0x921CE4]
void StaticHashMap_00921CE4_SetString(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00464FC0 push 0xFFFFFFFF
    Push(c, 0x33ED33u);  // 00464FC2 push 0x33ED33
    c.eax = R32(c.fs_base);  // 00464FC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00464FCD push eax
    W32(c.fs_base, c.esp);  // 00464FCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00464FD5 sub esp, 0x08
    Push(c, c.esi);  // 00464FD8 push esi
    c.eax = R32(0x921CE4u);  // 00464FD9 mov eax, [0x00921CE4]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 00464FE0 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) goto loc_00465033;  // 00464FE8 jnz 0x00465033
    Push(c, 0x4u);  // 00464FEA push 0x04
    Push(c, 0x28u);  // 00464FEC push 0x28
    CallAt(c, 0x002FB3D0, 0x00464FF3);  // 00464FEE call 0x002FB3D0
    c.esi = c.eax;  // 00464FF3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00464FF5 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 00464FF8 mov [esp+0x08], esi
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00464FFE mov byte ptr [esp+0x14], 0x01
    if (ua != 0) {  // 00465003 jz 0x0046501A
        c.eax = c.esp + 0x7u;  // 00465005 lea eax, [esp+0x07]
        Push(c, c.eax);  // 00465009 push eax
        c.ecx = c.esp + 0xBu;  // 0046500A lea ecx, [esp+0x0B]
        Push(c, c.ecx);  // 0046500E push ecx
        c.ecx = c.esi;  // 0046500F mov ecx, esi
        CallAt(c, 0x00461FE0, 0x00465016);  // 00465011 call 0x00461FE0
        c.eax = c.esi;  // 00465016 mov eax, esi
        goto loc_0046501C;  // 00465018 jmp 0x0046501C
    }
    c.eax = 0u;  // 0046501A xor eax, eax
loc_0046501C:
    c.ecx = R32(0x921CCCu);  // 0046501C mov ecx, [0x00921CCC]
    c.ecx = c.ecx + 1u;  // 00465022 inc ecx
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00465023 mov byte ptr [esp+0x14], 0x00
    W32(0x921CE4u, c.eax);  // 00465028 mov [0x00921CE4], eax
    W32(0x921CCCu, c.ecx);  // 0046502D mov [0x00921CCC], ecx
loc_00465033:
    Push(c, c.ecx);  // 00465033 push ecx
    c.edx = c.esp + 0x28u;  // 00465034 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 00465038 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0046503A mov [esp+0x0C], esp
    Push(c, c.edx);  // 0046503E push edx
    c.esi = c.eax;  // 0046503F mov esi, eax
    CallAt(c, 0x0011D5E0, 0x00465046);  // 00465041 call 0x0011D5E0
    c.eax = R32(c.esp + 0x24u);  // 00465046 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0046504A mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0046504E push eax
    Push(c, c.ecx);  // 0046504F push ecx
    c.ecx = c.esi;  // 00465050 mov ecx, esi
    CallAt(c, 0x00464A90, 0x00465057);  // 00465052 call 0x00464A90
    c.ecx = c.esp + 0x24u;  // 00465057 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0046505B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00465068);  // 00465063 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00465068 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0046506C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00465073 pop esi
    c.esp = c.esp + 0x14u;  // 00465074 add esp, 0x14
    return Ret(c);  // 00465077 ret
}

// StaticHashMap_00921CE4_Get (00465080): (out*, key0, key1) as 0x464DC0 for the map at [0x921CE4]
void StaticHashMap_00921CE4_Get(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00465080 push 0xFFFFFFFF
    Push(c, 0x33ED4Bu);  // 00465082 push 0x33ED4B
    c.eax = R32(c.fs_base);  // 00465087 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046508D push eax
    W32(c.fs_base, c.esp);  // 0046508E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00465095 push ecx
    W32(c.esp, 0x0u);  // 00465096 mov dword ptr [esp], 0x00
    c.ecx = R32(0x921CE4u);  // 0046509D mov ecx, [0x00921CE4]
    ua = c.ecx;
    Push(c, c.esi);  // 004650A5 push esi
    if (ua != 0) goto loc_004650F6;  // 004650A6 jnz 0x004650F6
    Push(c, 0x4u);  // 004650A8 push 0x04
    Push(c, 0x28u);  // 004650AA push 0x28
    CallAt(c, 0x002FB3D0, 0x004650B1);  // 004650AC call 0x002FB3D0
    c.esi = c.eax;  // 004650B1 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004650B3 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 004650B6 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x0u);  // 004650BC mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 004650C4 jz 0x004650DB
        c.eax = c.esp + 0x18u;  // 004650C6 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004650CA push eax
        c.ecx = c.esp + 0x1Cu;  // 004650CB lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004650CF push ecx
        c.ecx = c.esi;  // 004650D0 mov ecx, esi
        CallAt(c, 0x00461FE0, 0x004650D7);  // 004650D2 call 0x00461FE0
        c.ecx = c.esi;  // 004650D7 mov ecx, esi
        goto loc_004650DD;  // 004650D9 jmp 0x004650DD
    }
    c.ecx = 0u;  // 004650DB xor ecx, ecx
loc_004650DD:
    c.eax = R32(0x921CCCu);  // 004650DD mov eax, [0x00921CCC]
    c.eax = c.eax + 1u;  // 004650E2 inc eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004650E3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921CE4u, c.ecx);  // 004650EB mov [0x00921CE4], ecx
    W32(0x921CCCu, c.eax);  // 004650F1 mov [0x00921CCC], eax
loc_004650F6:
    c.edx = R32(c.esp + 0x20u);  // 004650F6 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 004650FA mov eax, [esp+0x1C]
    c.esi = R32(c.esp + 0x18u);  // 004650FE mov esi, [esp+0x18]
    Push(c, c.edx);  // 00465102 push edx
    Push(c, c.eax);  // 00465103 push eax
    Push(c, c.esi);  // 00465104 push esi
    CallAt(c, 0x0045E7B0, 0x0046510A);  // 00465105 call 0x0045E7B0
    c.ecx = R32(c.esp + 0x8u);  // 0046510A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0046510E mov eax, esi
    c.esi = Pop(c);  // 00465110 pop esi
    W32(c.fs_base, c.ecx);  // 00465111 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00465118 add esp, 0x10
    return Ret(c);  // 0046511B ret
}

// StaticHashMap_921CF4_CreateOrDestroy (00465390): (byte destroy) with destroy 0 and no map at [0x00921CF4] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_24) and stored there, the live count [0x921CCC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_16), freed (0x2F5E10), [0x00921CF4] cleared and the count lowered; otherwise nothing
void StaticHashMap_921CF4_CreateOrDestroy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00465390 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00465396 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0046539A push 0xFFFFFFFF
    Push(c, 0x33ED8Bu);  // 0046539C push 0x33ED8B
    Push(c, c.eax);  // 004653A1 push eax
    c.eax = R32(0x921CF4u);  // 004653A2 mov eax, [0x00921CF4]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004653A9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004653B0 push esi
    if (ua == 0) {  // 004653B1 jnz 0x004653FE
        if ((c.ecx & 0xFF) != 0) goto loc_00465428;  // 004653B5 jnz 0x00465428
        Push(c, 0x4u);  // 004653B7 push 0x04
        Push(c, 0x28u);  // 004653B9 push 0x28
        CallAt(c, 0x002FB3D0, 0x004653C0);  // 004653BB call 0x002FB3D0
        c.esi = c.eax;  // 004653C0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004653C2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004653C5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004653CB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004653D3 jz 0x004653F1
            c.eax = c.esp + 0x14u;  // 004653D5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004653D9 push eax
            c.ecx = c.esp + 0x18u;  // 004653DA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004653DE push ecx
            c.ecx = c.esi;  // 004653DF mov ecx, esi
            CallAt(c, 0x00463100, 0x004653E6);  // 004653E1 call 0x00463100
            c.ecx = R32(0x921CCCu);  // 004653E6 mov ecx, [0x00921CCC]
            c.eax = c.esi;  // 004653EC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004653EE inc ecx
            goto loc_0046541D;  // 004653EF jmp 0x0046541D
        }
        c.ecx = R32(0x921CCCu);  // 004653F1 mov ecx, [0x00921CCC]
        c.esi = 0u;  // 004653F7 xor esi, esi
        c.eax = c.esi;  // 004653F9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004653FB inc ecx
        goto loc_0046541D;  // 004653FC jmp 0x0046541D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00465428;  // 00465400 jz 0x00465428
    c.ecx = c.eax;  // 00465402 mov ecx, eax
    c.esi = c.eax;  // 00465404 mov esi, eax
    CallAt(c, 0x00462490, 0x0046540B);  // 00465406 call 0x00462490
    Push(c, c.esi);  // 0046540B push esi
    CallAt(c, 0x002F5E10, 0x00465411);  // 0046540C call 0x002F5E10
    c.ecx = R32(0x921CCCu);  // 00465411 mov ecx, [0x00921CCC]
    c.esp = c.esp + 0x4u;  // 00465417 add esp, 0x04
    c.eax = 0u;  // 0046541A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0046541C dec ecx
loc_0046541D:
    W32(0x921CF4u, c.eax);  // 0046541D mov [0x00921CF4], eax
    W32(0x921CCCu, c.ecx);  // 00465422 mov [0x00921CCC], ecx
loc_00465428:
    c.ecx = R32(c.esp + 0x4u);  // 00465428 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0046542C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00465433 pop esi
    c.esp = c.esp + 0xCu;  // 00465434 add esp, 0x0C
    return Ret(c);  // 00465437 ret
}

// StaticHashMap_921CF8_CreateOrDestroy (00465440): (byte destroy) with destroy 0 and no map at [0x00921CF8] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_25) and stored there, the live count [0x921CCC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_17), freed (0x2F5E10), [0x00921CF8] cleared and the count lowered; otherwise nothing
void StaticHashMap_921CF8_CreateOrDestroy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00465440 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00465446 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0046544A push 0xFFFFFFFF
    Push(c, 0x33ED8Bu);  // 0046544C push 0x33ED8B
    Push(c, c.eax);  // 00465451 push eax
    c.eax = R32(0x921CF8u);  // 00465452 mov eax, [0x00921CF8]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00465459 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00465460 push esi
    if (ua == 0) {  // 00465461 jnz 0x004654AE
        if ((c.ecx & 0xFF) != 0) goto loc_004654D8;  // 00465465 jnz 0x004654D8
        Push(c, 0x4u);  // 00465467 push 0x04
        Push(c, 0x28u);  // 00465469 push 0x28
        CallAt(c, 0x002FB3D0, 0x00465470);  // 0046546B call 0x002FB3D0
        c.esi = c.eax;  // 00465470 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00465472 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00465475 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0046547B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00465483 jz 0x004654A1
            c.eax = c.esp + 0x14u;  // 00465485 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00465489 push eax
            c.ecx = c.esp + 0x18u;  // 0046548A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0046548E push ecx
            c.ecx = c.esi;  // 0046548F mov ecx, esi
            CallAt(c, 0x00463180, 0x00465496);  // 00465491 call 0x00463180
            c.ecx = R32(0x921CCCu);  // 00465496 mov ecx, [0x00921CCC]
            c.eax = c.esi;  // 0046549C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0046549E inc ecx
            goto loc_004654CD;  // 0046549F jmp 0x004654CD
        }
        c.ecx = R32(0x921CCCu);  // 004654A1 mov ecx, [0x00921CCC]
        c.esi = 0u;  // 004654A7 xor esi, esi
        c.eax = c.esi;  // 004654A9 mov eax, esi
        c.ecx = c.ecx + 1u;  // 004654AB inc ecx
        goto loc_004654CD;  // 004654AC jmp 0x004654CD
    }
    if ((c.ecx & 0xFF) == 0) goto loc_004654D8;  // 004654B0 jz 0x004654D8
    c.ecx = c.eax;  // 004654B2 mov ecx, eax
    c.esi = c.eax;  // 004654B4 mov esi, eax
    CallAt(c, 0x00462500, 0x004654BB);  // 004654B6 call 0x00462500
    Push(c, c.esi);  // 004654BB push esi
    CallAt(c, 0x002F5E10, 0x004654C1);  // 004654BC call 0x002F5E10
    c.ecx = R32(0x921CCCu);  // 004654C1 mov ecx, [0x00921CCC]
    c.esp = c.esp + 0x4u;  // 004654C7 add esp, 0x04
    c.eax = 0u;  // 004654CA xor eax, eax
    c.ecx = c.ecx - 1u;  // 004654CC dec ecx
loc_004654CD:
    W32(0x921CF8u, c.eax);  // 004654CD mov [0x00921CF8], eax
    W32(0x921CCCu, c.ecx);  // 004654D2 mov [0x00921CCC], ecx
loc_004654D8:
    c.ecx = R32(c.esp + 0x4u);  // 004654D8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004654DC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004654E3 pop esi
    c.esp = c.esp + 0xCu;  // 004654E4 add esp, 0x0C
    return Ret(c);  // 004654E7 ret
}

// StaticHashMap_921CFC_CreateOrDestroy (004654F0): (byte destroy) with destroy 0 and no map at [0x00921CFC] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_24) and stored there, the live count [0x921CCC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_16), freed (0x2F5E10), [0x00921CFC] cleared and the count lowered; otherwise nothing
void StaticHashMap_921CFC_CreateOrDestroy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004654F0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004654F6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004654FA push 0xFFFFFFFF
    Push(c, 0x33ED8Bu);  // 004654FC push 0x33ED8B
    Push(c, c.eax);  // 00465501 push eax
    c.eax = R32(0x921CFCu);  // 00465502 mov eax, [0x00921CFC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 00465509 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00465510 push esi
    if (ua == 0) {  // 00465511 jnz 0x0046555E
        if ((c.ecx & 0xFF) != 0) goto loc_00465588;  // 00465515 jnz 0x00465588
        Push(c, 0x4u);  // 00465517 push 0x04
        Push(c, 0x28u);  // 00465519 push 0x28
        CallAt(c, 0x002FB3D0, 0x00465520);  // 0046551B call 0x002FB3D0
        c.esi = c.eax;  // 00465520 mov esi, eax
        c.esp = c.esp + 0x8u;  // 00465522 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 00465525 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 0046552B mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 00465533 jz 0x00465551
            c.eax = c.esp + 0x14u;  // 00465535 lea eax, [esp+0x14]
            Push(c, c.eax);  // 00465539 push eax
            c.ecx = c.esp + 0x18u;  // 0046553A lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 0046553E push ecx
            c.ecx = c.esi;  // 0046553F mov ecx, esi
            CallAt(c, 0x00463100, 0x00465546);  // 00465541 call 0x00463100
            c.ecx = R32(0x921CCCu);  // 00465546 mov ecx, [0x00921CCC]
            c.eax = c.esi;  // 0046554C mov eax, esi
            c.ecx = c.ecx + 1u;  // 0046554E inc ecx
            goto loc_0046557D;  // 0046554F jmp 0x0046557D
        }
        c.ecx = R32(0x921CCCu);  // 00465551 mov ecx, [0x00921CCC]
        c.esi = 0u;  // 00465557 xor esi, esi
        c.eax = c.esi;  // 00465559 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0046555B inc ecx
        goto loc_0046557D;  // 0046555C jmp 0x0046557D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00465588;  // 00465560 jz 0x00465588
    c.ecx = c.eax;  // 00465562 mov ecx, eax
    c.esi = c.eax;  // 00465564 mov esi, eax
    CallAt(c, 0x00462490, 0x0046556B);  // 00465566 call 0x00462490
    Push(c, c.esi);  // 0046556B push esi
    CallAt(c, 0x002F5E10, 0x00465571);  // 0046556C call 0x002F5E10
    c.ecx = R32(0x921CCCu);  // 00465571 mov ecx, [0x00921CCC]
    c.esp = c.esp + 0x4u;  // 00465577 add esp, 0x04
    c.eax = 0u;  // 0046557A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0046557C dec ecx
loc_0046557D:
    W32(0x921CFCu, c.eax);  // 0046557D mov [0x00921CFC], eax
    W32(0x921CCCu, c.ecx);  // 00465582 mov [0x00921CCC], ecx
loc_00465588:
    c.ecx = R32(c.esp + 0x4u);  // 00465588 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0046558C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00465593 pop esi
    c.esp = c.esp + 0xCu;  // 00465594 add esp, 0x0C
    return Ret(c);  // 00465597 ret
}

// StaticHashMap_921D00_CreateOrDestroy (004655A0): (byte destroy) with destroy 0 and no map at [0x00921D00] yet: a 0x28-byte map allocated (0x2FB3D0), built (HashMap_Ctor_PROLOGUE_25) and stored there, the live count [0x921CCC] raised; with destroy set and a map there: it is destroyed (HashMap_Dtor_PROLOGUE_17), freed (0x2F5E10), [0x00921D00] cleared and the count lowered; otherwise nothing
void StaticHashMap_921D00_CreateOrDestroy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004655A0 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 004655A6 mov cl, byte ptr [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 004655AA push 0xFFFFFFFF
    Push(c, 0x33ED8Bu);  // 004655AC push 0x33ED8B
    Push(c, c.eax);  // 004655B1 push eax
    c.eax = R32(0x921D00u);  // 004655B2 mov eax, [0x00921D00]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 004655B9 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004655C0 push esi
    if (ua == 0) {  // 004655C1 jnz 0x0046560E
        if ((c.ecx & 0xFF) != 0) goto loc_00465638;  // 004655C5 jnz 0x00465638
        Push(c, 0x4u);  // 004655C7 push 0x04
        Push(c, 0x28u);  // 004655C9 push 0x28
        CallAt(c, 0x002FB3D0, 0x004655D0);  // 004655CB call 0x002FB3D0
        c.esi = c.eax;  // 004655D0 mov esi, eax
        c.esp = c.esp + 0x8u;  // 004655D2 add esp, 0x08
        W32(c.esp + 0x14u, c.esi);  // 004655D5 mov [esp+0x14], esi
        ua = c.esi;
        W32(c.esp + 0xCu, 0x0u);  // 004655DB mov dword ptr [esp+0x0C], 0x00
        if (ua != 0) {  // 004655E3 jz 0x00465601
            c.eax = c.esp + 0x14u;  // 004655E5 lea eax, [esp+0x14]
            Push(c, c.eax);  // 004655E9 push eax
            c.ecx = c.esp + 0x18u;  // 004655EA lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004655EE push ecx
            c.ecx = c.esi;  // 004655EF mov ecx, esi
            CallAt(c, 0x00463180, 0x004655F6);  // 004655F1 call 0x00463180
            c.ecx = R32(0x921CCCu);  // 004655F6 mov ecx, [0x00921CCC]
            c.eax = c.esi;  // 004655FC mov eax, esi
            c.ecx = c.ecx + 1u;  // 004655FE inc ecx
            goto loc_0046562D;  // 004655FF jmp 0x0046562D
        }
        c.ecx = R32(0x921CCCu);  // 00465601 mov ecx, [0x00921CCC]
        c.esi = 0u;  // 00465607 xor esi, esi
        c.eax = c.esi;  // 00465609 mov eax, esi
        c.ecx = c.ecx + 1u;  // 0046560B inc ecx
        goto loc_0046562D;  // 0046560C jmp 0x0046562D
    }
    if ((c.ecx & 0xFF) == 0) goto loc_00465638;  // 00465610 jz 0x00465638
    c.ecx = c.eax;  // 00465612 mov ecx, eax
    c.esi = c.eax;  // 00465614 mov esi, eax
    CallAt(c, 0x00462500, 0x0046561B);  // 00465616 call 0x00462500
    Push(c, c.esi);  // 0046561B push esi
    CallAt(c, 0x002F5E10, 0x00465621);  // 0046561C call 0x002F5E10
    c.ecx = R32(0x921CCCu);  // 00465621 mov ecx, [0x00921CCC]
    c.esp = c.esp + 0x4u;  // 00465627 add esp, 0x04
    c.eax = 0u;  // 0046562A xor eax, eax
    c.ecx = c.ecx - 1u;  // 0046562C dec ecx
loc_0046562D:
    W32(0x921D00u, c.eax);  // 0046562D mov [0x00921D00], eax
    W32(0x921CCCu, c.ecx);  // 00465632 mov [0x00921CCC], ecx
loc_00465638:
    c.ecx = R32(c.esp + 0x4u);  // 00465638 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0046563C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00465643 pop esi
    c.esp = c.esp + 0xCu;  // 00465644 add esp, 0x0C
    return Ret(c);  // 00465647 ret
}

// std_list_Clear_PROLOGUE_465680 (00465680): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (BroLvl_prologue_HashMap19_DtorAtC) and the node freed (0x2F5E10), walking until the head comes round
void std_list_Clear_PROLOGUE_465680(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00465680 push esi
    Push(c, c.edi);  // 00465681 push edi
    c.edi = c.ecx;  // 00465682 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 00465684 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 00465687 mov esi, [eax]
    W32(c.eax, c.eax);  // 00465689 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 0046568B mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 0046568E mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 00465694 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_004656BC;  // 0046569B jz 0x004656BC
    Push(c, c.ebx);  // 0046569D push ebx
    c.edi = c.edi;  // 0046569E mov edi, edi
loc_004656A0:
    c.ebx = R32(c.esi);  // 004656A0 mov ebx, [esi]
    c.ecx = c.esi;  // 004656A2 mov ecx, esi
    CallAt(c, 0x00465650, 0x004656A9);  // 004656A4 call 0x00465650
    Push(c, c.esi);  // 004656A9 push esi
    CallAt(c, 0x002F5E10, 0x004656AF);  // 004656AA call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 004656AF mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 004656B2 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 004656B7 mov esi, ebx
    if (ua != ub) goto loc_004656A0;  // 004656B9 jnz 0x004656A0
    c.ebx = Pop(c);  // 004656BB pop ebx
loc_004656BC:
    c.edi = Pop(c);  // 004656BC pop edi
    c.esi = Pop(c);  // 004656BD pop esi
    return Ret(c);  // 004656BE ret
}

// std_list_Clear_PROLOGUE_4656C0 (004656C0): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node's element destroyed (BroLvl_prologue_HashMap20_DtorAtC) and the node freed (0x2F5E10), walking until the head comes round
void std_list_Clear_PROLOGUE_4656C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 004656C0 push esi
    Push(c, c.edi);  // 004656C1 push edi
    c.edi = c.ecx;  // 004656C2 mov edi, ecx
    c.eax = R32(c.edi + 0x4u);  // 004656C4 mov eax, [edi+0x04]
    c.esi = R32(c.eax);  // 004656C7 mov esi, [eax]
    W32(c.eax, c.eax);  // 004656C9 mov [eax], eax
    c.eax = R32(c.edi + 0x4u);  // 004656CB mov eax, [edi+0x04]
    W32(c.eax + 0x4u, c.eax);  // 004656CE mov [eax+0x04], eax
    ua = c.esi; ub = R32(c.edi + 0x4u);
    W32(c.edi + 0x8u, 0x0u);  // 004656D4 mov dword ptr [edi+0x08], 0x00
    if (ua == ub) goto loc_004656FC;  // 004656DB jz 0x004656FC
    Push(c, c.ebx);  // 004656DD push ebx
    c.edi = c.edi;  // 004656DE mov edi, edi
loc_004656E0:
    c.ebx = R32(c.esi);  // 004656E0 mov ebx, [esi]
    c.ecx = c.esi;  // 004656E2 mov ecx, esi
    CallAt(c, 0x00465670, 0x004656E9);  // 004656E4 call 0x00465670
    Push(c, c.esi);  // 004656E9 push esi
    CallAt(c, 0x002F5E10, 0x004656EF);  // 004656EA call 0x002F5E10
    c.eax = R32(c.edi + 0x4u);  // 004656EF mov eax, [edi+0x04]
    c.esp = c.esp + 0x4u;  // 004656F2 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.esi = c.ebx;  // 004656F7 mov esi, ebx
    if (ua != ub) goto loc_004656E0;  // 004656F9 jnz 0x004656E0
    c.ebx = Pop(c);  // 004656FB pop ebx
loc_004656FC:
    c.edi = Pop(c);  // 004656FC pop edi
    c.esi = Pop(c);  // 004656FD pop esi
    return Ret(c);  // 004656FE ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0045C270) { decomp::PtrVector_Assign_PROLOGUE_45C270(ctx); }
DECOMP_FUNC(0045C5B0) { decomp::PtrVector_Assign_PROLOGUE_45C5B0(ctx); }
DECOMP_FUNC(0045D530) { decomp::PtrVector_Assign_PROLOGUE_45D530(ctx); }
DECOMP_FUNC(0045E540) { decomp::std_list_Clear_PROLOGUE_45E540(ctx); }
DECOMP_FUNC(0045F110) { decomp::std_list_Clear_PROLOGUE_45F110(ctx); }
DECOMP_FUNC(0045F3A0) { decomp::std_list_Clear_PROLOGUE_45F3A0(ctx); }
DECOMP_FUNC(0045F490) { decomp::std_list_InsertRange_PROLOGUE_45F490(ctx); }
DECOMP_FUNC(0045F540) { decomp::std_list_InsertRange_PROLOGUE_45F540(ctx); }
DECOMP_FUNC(00460370) { decomp::HashMapArray_Free_PROLOGUE_460370(ctx); }
DECOMP_FUNC(004610E0) { decomp::HashMapArray_Free_PROLOGUE_4610E0(ctx); }
DECOMP_FUNC(00461120) { decomp::StringMap_Index_PROLOGUE_461120(ctx); }
DECOMP_FUNC(00461230) { decomp::StringMap_Index_PROLOGUE_461230(ctx); }
DECOMP_FUNC(004613C0) { decomp::std_list_Clear_PROLOGUE_4613C0(ctx); }
DECOMP_FUNC(00461400) { decomp::std_list_Clear_PROLOGUE_461400(ctx); }
DECOMP_FUNC(00461450) { decomp::std_list_Clear_PROLOGUE_461450(ctx); }
DECOMP_FUNC(00461490) { decomp::std_list_Clear_PROLOGUE_461490(ctx); }
DECOMP_FUNC(00461510) { decomp::std_list_BuyNodeHashMap_PROLOGUE_461510(ctx); }
DECOMP_FUNC(004615A0) { decomp::std_list_BuyNodeHashMap_PROLOGUE_4615A0(ctx); }
DECOMP_FUNC(00461630) { decomp::std_list_BuyNodeHashMap_PROLOGUE_461630(ctx); }
DECOMP_FUNC(004616C0) { decomp::std_list_BuyNodeHashMap_PROLOGUE_4616C0(ctx); }
DECOMP_FUNC(00461750) { decomp::std_list_BuyNodeHashMap_PROLOGUE_461750(ctx); }
DECOMP_FUNC(00461840) { decomp::std_list_BuyNodeHashMap_PROLOGUE_461840(ctx); }
DECOMP_FUNC(004618D0) { decomp::std_list_BuyNodeHashMap_PROLOGUE_4618D0(ctx); }
DECOMP_FUNC(00461960) { decomp::std_list_BuyNodeHashMap_PROLOGUE_461960(ctx); }
DECOMP_FUNC(004619F0) { decomp::std_list_BuyNodeHashMap_PROLOGUE_4619F0(ctx); }
DECOMP_FUNC(00461AA0) { decomp::std_list_Clear_PROLOGUE_461AA0(ctx); }
DECOMP_FUNC(00462260) { decomp::std_list_Clear_PROLOGUE_462260(ctx); }
DECOMP_FUNC(004622E0) { decomp::std_list_Clear_PROLOGUE_4622E0(ctx); }
DECOMP_FUNC(00462430) { decomp::std_list_Clear_PROLOGUE_462430(ctx); }
DECOMP_FUNC(00463C30) { decomp::std_list_Clear_PROLOGUE_463C30(ctx); }
DECOMP_FUNC(00463D00) { decomp::HashMap_Index_PROLOGUE_463D00(ctx); }
DECOMP_FUNC(00463DD0) { decomp::HashMap_Index_PROLOGUE_463DD0(ctx); }
DECOMP_FUNC(00463EA0) { decomp::HashMap_Index_PROLOGUE_463EA0(ctx); }
DECOMP_FUNC(00463F70) { decomp::HashMap_Index_PROLOGUE_463F70(ctx); }
DECOMP_FUNC(00464040) { decomp::HashMap_Index_PROLOGUE_464040(ctx); }
DECOMP_FUNC(00464110) { decomp::HashMap_Index_PROLOGUE_464110(ctx); }
DECOMP_FUNC(004641E0) { decomp::HashMap_Index_PROLOGUE_4641E0(ctx); }
DECOMP_FUNC(004642B0) { decomp::HashMap_Index_PROLOGUE_4642B0(ctx); }
DECOMP_FUNC(00464380) { decomp::HashMap_Index_PROLOGUE_464380(ctx); }
DECOMP_FUNC(00464490) { decomp::StaticHashMap_921CD4_CreateOrDestroy(ctx); }
DECOMP_FUNC(00464540) { decomp::StaticHashMap_921CD8_CreateOrDestroy(ctx); }
DECOMP_FUNC(004645F0) { decomp::StaticHashMap_921CDC_CreateOrDestroy(ctx); }
DECOMP_FUNC(004646A0) { decomp::StaticHashMap_921CE0_CreateOrDestroy(ctx); }
DECOMP_FUNC(00464750) { decomp::StaticHashMap_921CE4_CreateOrDestroy(ctx); }
DECOMP_FUNC(00464800) { decomp::StaticHashMap_921CE8_CreateOrDestroy(ctx); }
DECOMP_FUNC(004648B0) { decomp::StaticHashMap_921CEC_CreateOrDestroy(ctx); }
DECOMP_FUNC(00464960) { decomp::StaticHashMap_921CF0_CreateOrDestroy(ctx); }
DECOMP_FUNC(00464D00) { decomp::StaticHashMap_00921CD4_SetString(ctx); }
DECOMP_FUNC(00464DC0) { decomp::StaticHashMap_00921CD4_Get(ctx); }
DECOMP_FUNC(00464FC0) { decomp::StaticHashMap_00921CE4_SetString(ctx); }
DECOMP_FUNC(00465080) { decomp::StaticHashMap_00921CE4_Get(ctx); }
DECOMP_FUNC(00465390) { decomp::StaticHashMap_921CF4_CreateOrDestroy(ctx); }
DECOMP_FUNC(00465440) { decomp::StaticHashMap_921CF8_CreateOrDestroy(ctx); }
DECOMP_FUNC(004654F0) { decomp::StaticHashMap_921CFC_CreateOrDestroy(ctx); }
DECOMP_FUNC(004655A0) { decomp::StaticHashMap_921D00_CreateOrDestroy(ctx); }
DECOMP_FUNC(00465680) { decomp::std_list_Clear_PROLOGUE_465680(ctx); }
DECOMP_FUNC(004656C0) { decomp::std_list_Clear_PROLOGUE_4656C0(ctx); }
