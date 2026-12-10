// Agent 1, round 34: small functions from 0x17A550 to 0x17F490, the script runtime's containers: the script
// functors (each a vtable with a constructor that stores the function and its arguments, a run that calls the
// function with copies of them and a destructor that releases them), argument slot sets, script arrays' element
// access, the typed script tables' find-or-add and find-and-copy, and list node erases.
// Named from what the code does; a functor class is named after its vtable.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) and through a functor's function pointer are indirect calls, as in the
// game.
//
#include <cmath>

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
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

}  // namespace

// ScrFunctor824458_Construct (0017A550): builds a script functor (vtable 0x824458): the function, two words, a vector and four more words
void ScrFunctor824458_Construct(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 0017A550 mov edx, [esp+0x08]
    c.eax = c.ecx;  // 0017A554 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 0017A556 mov ecx, [esp+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 0017A55A mov [eax+0x04], ecx
    W32(c.eax, 0x824458u);  // 0017A55D mov dword ptr [eax], 0x824458
    c.ecx = R32(c.edx);  // 0017A563 mov ecx, [edx]
    c.edx = R32(c.esp + 0xCu);  // 0017A565 mov edx, [esp+0x0C]
    W32(c.eax + 0x8u, c.ecx);  // 0017A569 mov [eax+0x08], ecx
    c.ecx = R32(c.edx);  // 0017A56C mov ecx, [edx]
    W32(c.eax + 0xCu, c.ecx);  // 0017A56E mov [eax+0x0C], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0017A571 mov ecx, [esp+0x10]
    Push(c, c.esi);  // 0017A575 push esi
    c.esi = R32(c.ecx);  // 0017A576 mov esi, [ecx]
    c.edx = c.eax + 0x10u;  // 0017A578 lea edx, [eax+0x10]
    W32(c.edx, c.esi);  // 0017A57B mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0017A57D mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0017A580 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 0017A583 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0017A586 mov [edx+0x08], ecx
    c.edx = R32(c.esp + 0x18u);  // 0017A589 mov edx, [esp+0x18]
    c.ecx = R32(c.edx);  // 0017A58D mov ecx, [edx]
    c.edx = R32(c.esp + 0x1Cu);  // 0017A58F mov edx, [esp+0x1C]
    W32(c.eax + 0x1Cu, c.ecx);  // 0017A593 mov [eax+0x1C], ecx
    c.ecx = R32(c.edx);  // 0017A596 mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0017A598 mov edx, [esp+0x20]
    W32(c.eax + 0x20u, c.ecx);  // 0017A59C mov [eax+0x20], ecx
    c.ecx = R32(c.edx);  // 0017A59F mov ecx, [edx]
    c.edx = R32(c.esp + 0x24u);  // 0017A5A1 mov edx, [esp+0x24]
    W32(c.eax + 0x24u, c.ecx);  // 0017A5A5 mov [eax+0x24], ecx
    c.ecx = R32(c.edx);  // 0017A5A8 mov ecx, [edx]
    W32(c.eax + 0x28u, c.ecx);  // 0017A5AA mov [eax+0x28], ecx
    c.esi = Pop(c);  // 0017A5AD pop esi
    return Ret(c, 0x20);  // 0017A5AE ret 0x20
}

// ScrFunctor824458_Run (0017A5C0): calls the functor's function (+4) with its words (+8, +0xC), its vector (+0x10) and four more words (+0x1C..+0x28)
void ScrFunctor824458_Run(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 0017A5C0 mov eax, [ecx+0x28]
    c.edx = R32(c.ecx + 0x24u);  // 0017A5C3 mov edx, [ecx+0x24]
    Push(c, c.esi);  // 0017A5C6 push esi
    Push(c, c.eax);  // 0017A5C7 push eax
    c.eax = R32(c.ecx + 0x20u);  // 0017A5C8 mov eax, [ecx+0x20]
    Push(c, c.edx);  // 0017A5CB push edx
    c.edx = R32(c.ecx + 0x1Cu);  // 0017A5CC mov edx, [ecx+0x1C]
    Push(c, c.eax);  // 0017A5CF push eax
    Push(c, c.edx);  // 0017A5D0 push edx
    c.eax = c.ecx + 0x10u;  // 0017A5D1 lea eax, [ecx+0x10]
    c.esi = R32(c.eax);  // 0017A5D4 mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 0017A5D6 sub esp, 0x0C
    c.edx = c.esp;  // 0017A5D9 mov edx, esp
    W32(c.edx, c.esi);  // 0017A5DB mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 0017A5DD mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0017A5E0 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 0017A5E3 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 0017A5E6 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0xCu);  // 0017A5E9 mov edx, [ecx+0x0C]
    Push(c, c.edx);  // 0017A5EC push edx
    c.edx = R32(c.ecx + 0x8u);  // 0017A5ED mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0017A5F0 push ecx
    c.eax = c.esp;  // 0017A5F1 mov eax, esp
    W32(c.eax, c.edx);  // 0017A5F3 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0017A5F8);  // 0017A5F5 call [ecx+0x04]
    c.esp = c.esp + 0x24u;  // 0017A5F8 add esp, 0x24
    c.esi = Pop(c);  // 0017A5FB pop esi
    return Ret(c);  // 0017A5FC ret
}

// ScrFunctor3_Run (0017A600): calls the functor's function (+4) with its three words (+8, +0xC, +0x10)
void ScrFunctor3_Run(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 0017A600 mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 0017A603 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0017A606 push eax
    Push(c, c.edx);  // 0017A607 push edx
    c.edx = R32(c.ecx + 0x8u);  // 0017A608 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0017A60B push ecx
    c.eax = c.esp;  // 0017A60C mov eax, esp
    W32(c.eax, c.edx);  // 0017A60E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0017A613);  // 0017A610 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 0017A613 add esp, 0x0C
    return Ret(c);  // 0017A616 ret
}

// ScrFunctor5_Run (0017A720): calls the functor's function (+4) with its five words (+8..+0x18)
void ScrFunctor5_Run(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 0017A720 mov eax, [ecx+0x18]
    c.edx = R32(c.ecx + 0x14u);  // 0017A723 mov edx, [ecx+0x14]
    Push(c, c.eax);  // 0017A726 push eax
    c.eax = R32(c.ecx + 0x10u);  // 0017A727 mov eax, [ecx+0x10]
    Push(c, c.edx);  // 0017A72A push edx
    c.edx = R32(c.ecx + 0xCu);  // 0017A72B mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0017A72E push eax
    Push(c, c.edx);  // 0017A72F push edx
    c.edx = R32(c.ecx + 0x8u);  // 0017A730 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0017A733 push ecx
    c.eax = c.esp;  // 0017A734 mov eax, esp
    W32(c.eax, c.edx);  // 0017A736 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0017A73B);  // 0017A738 call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0017A73B add esp, 0x14
    return Ret(c);  // 0017A73E ret
}

// ScrFunctor824494_Construct (0017A740): builds a script functor (vtable 0x824494): the function, a word, a vector, a script value (0x11D5E0) and a vector
void ScrFunctor824494_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017A740 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017A742 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017A747 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017A74D push eax
    W32(c.fs_base, c.esp);  // 0017A74E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017A755 push ecx
    Push(c, c.esi);  // 0017A756 push esi
    c.esi = c.ecx;  // 0017A757 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017A759 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0017A75D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017A761 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0017A765 mov [esi+0x04], eax
    W32(c.esi, 0x824494u);  // 0017A768 mov dword ptr [esi], 0x824494
    c.edx = R32(c.ecx);  // 0017A76E mov edx, [ecx]
    c.ecx = R32(c.esp + 0x20u);  // 0017A770 mov ecx, [esp+0x20]
    W32(c.esi + 0x8u, c.edx);  // 0017A774 mov [esi+0x08], edx
    c.edx = R32(c.ecx);  // 0017A777 mov edx, [ecx]
    c.eax = c.esi + 0xCu;  // 0017A779 lea eax, [esi+0x0C]
    W32(c.eax, c.edx);  // 0017A77C mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 0017A77E mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0017A781 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 0017A784 mov ecx, [ecx+0x08]
    c.edx = R32(c.esp + 0x24u);  // 0017A787 mov edx, [esp+0x24]
    W32(c.eax + 0x8u, c.ecx);  // 0017A78B mov [eax+0x08], ecx
    Push(c, c.edx);  // 0017A78E push edx
    c.ecx = c.esi + 0x18u;  // 0017A78F lea ecx, [esi+0x18]
    W32(c.esp + 0x14u, 0x0u);  // 0017A792 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0017A79F);  // 0017A79A call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 0017A79F mov ecx, [esp+0x28]
    c.edx = R32(c.ecx);  // 0017A7A3 mov edx, [ecx]
    c.eax = c.esi + 0x1Cu;  // 0017A7A5 lea eax, [esi+0x1C]
    W32(c.eax, c.edx);  // 0017A7A8 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 0017A7AA mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0017A7AD mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 0017A7B0 mov ecx, [ecx+0x08]
    c.edx = R32(c.esp + 0x2Cu);  // 0017A7B3 mov edx, [esp+0x2C]
    W32(c.eax + 0x8u, c.ecx);  // 0017A7B7 mov [eax+0x08], ecx
    c.eax = R32(c.edx);  // 0017A7BA mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 0017A7BC mov ecx, [esp+0x08]
    W32(c.esi + 0x28u, c.eax);  // 0017A7C0 mov [esi+0x28], eax
    c.eax = c.esi;  // 0017A7C3 mov eax, esi
    c.esi = Pop(c);  // 0017A7C5 pop esi
    W32(c.fs_base, c.ecx);  // 0017A7C6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017A7CD add esp, 0x10
    return Ret(c, 0x18);  // 0017A7D0 ret 0x18
}

// ScrFunctor824494_Run (0017A7E0): calls the functor's function (+4) with its word, vector, script value (copied, 0x11D5E0), vector and last word
void ScrFunctor824494_Run(X86Context& c) {
    Push(c, c.ecx);  // 0017A7E0 push ecx
    Push(c, c.esi);  // 0017A7E1 push esi
    c.esi = c.ecx;  // 0017A7E2 mov esi, ecx
    c.eax = R32(c.esi + 0x28u);  // 0017A7E4 mov eax, [esi+0x28]
    Push(c, c.eax);  // 0017A7E7 push eax
    c.esp = c.esp - 0xCu;  // 0017A7E8 sub esp, 0x0C
    c.ecx = c.esi + 0x1Cu;  // 0017A7EB lea ecx, [esi+0x1C]
    c.eax = R32(c.ecx);  // 0017A7EE mov eax, [ecx]
    c.edx = c.esp;  // 0017A7F0 mov edx, esp
    W32(c.edx, c.eax);  // 0017A7F2 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 0017A7F4 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 0017A7F7 mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.eax);  // 0017A7FA mov [edx+0x04], eax
    Push(c, c.ecx);  // 0017A7FD push ecx
    W32(c.edx + 0x8u, c.ecx);  // 0017A7FE mov [edx+0x08], ecx
    c.edx = c.esi + 0x18u;  // 0017A801 lea edx, [esi+0x18]
    c.ecx = c.esp;  // 0017A804 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0017A806 mov [esp+0x18], esp
    Push(c, c.edx);  // 0017A80A push edx
    CallAt(c, 0x0011D5E0, 0x0017A810);  // 0017A80B call 0x0011D5E0
    c.eax = c.esi + 0xCu;  // 0017A810 lea eax, [esi+0x0C]
    c.edx = R32(c.eax);  // 0017A813 mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 0017A815 sub esp, 0x0C
    c.ecx = c.esp;  // 0017A818 mov ecx, esp
    W32(c.ecx, c.edx);  // 0017A81A mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0017A81C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0017A81F mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0017A822 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0017A825 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0017A826 mov [ecx+0x08], eax
    c.ecx = R32(c.esi + 0x8u);  // 0017A829 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0017A82C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0017A82E mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0017A832 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0017A837);  // 0017A834 call [esi+0x04]
    c.esp = c.esp + 0x24u;  // 0017A837 add esp, 0x24
    c.esi = Pop(c);  // 0017A83A pop esi
    c.ecx = Pop(c);  // 0017A83B pop ecx
    return Ret(c);  // 0017A83C ret
}

// ScrFunctor8244B8_Construct (0017A870): builds a script functor (vtable 0x8244B8): the function, two words, a 0xE0-byte argument block (0x52BA50) and more
void ScrFunctor8244B8_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017A870 push 0xFFFFFFFF
    Push(c, 0x36F3E3u);  // 0017A872 push 0x36F3E3
    c.eax = R32(c.fs_base);  // 0017A877 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017A87D push eax
    W32(c.fs_base, c.esp);  // 0017A87E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017A885 push ecx
    Push(c, c.esi);  // 0017A886 push esi
    c.esi = c.ecx;  // 0017A887 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017A889 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0017A88D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017A891 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0017A895 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0017A898 mov eax, [esp+0x20]
    W32(c.esi, 0x8244B8u);  // 0017A89C mov dword ptr [esi], 0x8244B8
    c.edx = R32(c.ecx);  // 0017A8A2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0017A8A4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0017A8A7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0017A8A9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0017A8AD mov [esi+0x0C], ecx
    Push(c, c.edx);  // 0017A8B0 push edx
    c.ecx = c.esi + 0x10u;  // 0017A8B1 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 0017A8B4 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0052BA50, 0x0017A8C1);  // 0017A8BC call 0x0052BA50
    c.eax = R32(c.esp + 0x28u);  // 0017A8C1 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 0017A8C5 mov ecx, [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 0017A8C7 mov edx, [esp+0x2C]
    W32(c.esi + 0xF0u, c.ecx);  // 0017A8CB mov [esi+0xF0], ecx
    Push(c, c.edx);  // 0017A8D1 push edx
    c.ecx = c.esi + 0xF4u;  // 0017A8D2 lea ecx, [esi+0xF4]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0017A8D8 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x0017A8E2);  // 0017A8DD call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 0017A8E2 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0017A8E6 mov eax, esi
    c.esi = Pop(c);  // 0017A8E8 pop esi
    W32(c.fs_base, c.ecx);  // 0017A8E9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017A8F0 add esp, 0x10
    return Ret(c, 0x18);  // 0017A8F3 ret 0x18
}

// ScrFunctor8244B8_Run (0017A900): calls the functor's function (+4) with its words, its argument block (copied, 0x52BA50) and its script value (+0xF4)
void ScrFunctor8244B8_Run(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017A900 push 0xFFFFFFFF
    Push(c, 0x36F3B8u);  // 0017A902 push 0x36F3B8
    c.eax = R32(c.fs_base);  // 0017A907 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017A90D push eax
    W32(c.fs_base, c.esp);  // 0017A90E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0017A915 sub esp, 0x08
    Push(c, c.esi);  // 0017A918 push esi
    c.esi = c.ecx;  // 0017A919 mov esi, ecx
    Push(c, c.ecx);  // 0017A91B push ecx
    c.eax = c.esi + 0xF4u;  // 0017A91C lea eax, [esi+0xF4]
    c.ecx = c.esp;  // 0017A922 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0017A924 mov [esp+0x08], esp
    Push(c, c.eax);  // 0017A928 push eax
    CallAt(c, 0x0011D5E0, 0x0017A92E);  // 0017A929 call 0x0011D5E0
    c.ecx = R32(c.esi + 0xF0u);  // 0017A92E mov ecx, [esi+0xF0]
    Push(c, c.ecx);  // 0017A934 push ecx
    c.esp = c.esp - 0xE0u;  // 0017A935 sub esp, 0xE0
    c.edx = c.esi + 0x10u;  // 0017A93B lea edx, [esi+0x10]
    c.ecx = c.esp;  // 0017A93E mov ecx, esp
    W32(c.esp + 0xF0u, c.esp);  // 0017A940 mov [esp+0xF0], esp
    Push(c, c.edx);  // 0017A947 push edx
    W32(c.esp + 0x100u, 0x0u);  // 0017A948 mov dword ptr [esp+0x100], 0x00
    CallAt(c, 0x0052BA50, 0x0017A958);  // 0017A953 call 0x0052BA50
    Push(c, c.ecx);  // 0017A958 push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0017A959 mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0017A95C mov eax, esp
    W32(c.esp + 0xF4u, c.esp);  // 0017A95E mov [esp+0xF4], esp
    W32(c.eax, c.ecx);  // 0017A965 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0017A967 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0017A96A push ecx
    c.eax = c.esp;  // 0017A96B mov eax, esp
    W32(c.esp + 0xF8u, c.esp);  // 0017A96D mov [esp+0xF8], esp
    W32(c.eax, c.edx);  // 0017A974 mov [eax], edx
    W32(c.esp + 0x104u, 0xFFFFFFFFu);  // 0017A976 mov dword ptr [esp+0x104], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0017A984);  // 0017A981 call [esi+0x04]
    c.ecx = R32(c.esp + 0xFCu);  // 0017A984 mov ecx, [esp+0xFC]
    c.esp = c.esp + 0xF0u;  // 0017A98B add esp, 0xF0
    W32(c.fs_base, c.ecx);  // 0017A991 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0017A998 pop esi
    c.esp = c.esp + 0x14u;  // 0017A999 add esp, 0x14
    return Ret(c);  // 0017A99C ret
}

// ScrFunctor8244C4_Construct (0017A9A0): builds a script functor (vtable 0x8244C4): the function, a word and a 0xE0-byte argument block (0x52BA50)
void ScrFunctor8244C4_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017A9A0 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017A9A2 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017A9A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017A9AD push eax
    W32(c.fs_base, c.esp);  // 0017A9AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017A9B5 push ecx
    Push(c, c.esi);  // 0017A9B6 push esi
    c.esi = c.ecx;  // 0017A9B7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017A9B9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0017A9BD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017A9C1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0017A9C5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0017A9C8 mov eax, [esp+0x20]
    W32(c.esi, 0x8244C4u);  // 0017A9CC mov dword ptr [esi], 0x8244C4
    c.edx = R32(c.ecx);  // 0017A9D2 mov edx, [ecx]
    Push(c, c.eax);  // 0017A9D4 push eax
    c.ecx = c.esi + 0xCu;  // 0017A9D5 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0017A9D8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0017A9E0 mov [esi+0x08], edx
    CallAt(c, 0x0052BA50, 0x0017A9E8);  // 0017A9E3 call 0x0052BA50
    c.ecx = R32(c.esp + 0x8u);  // 0017A9E8 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0017A9EC mov eax, esi
    c.esi = Pop(c);  // 0017A9EE pop esi
    W32(c.fs_base, c.ecx);  // 0017A9EF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017A9F6 add esp, 0x10
    return Ret(c, 0xC);  // 0017A9F9 ret 0x0C
}

// ScrFunctor8244C4_Run (0017AA00): calls the functor's function (+4) with its word and its argument block (copied, 0x52BA50)
void ScrFunctor8244C4_Run(X86Context& c) {
    Push(c, c.ecx);  // 0017AA00 push ecx
    Push(c, c.esi);  // 0017AA01 push esi
    c.esi = c.ecx;  // 0017AA02 mov esi, ecx
    c.esp = c.esp - 0xE0u;  // 0017AA04 sub esp, 0xE0
    c.eax = c.esi + 0xCu;  // 0017AA0A lea eax, [esi+0x0C]
    c.ecx = c.esp;  // 0017AA0D mov ecx, esp
    W32(c.esp + 0xE4u, c.esp);  // 0017AA0F mov [esp+0xE4], esp
    Push(c, c.eax);  // 0017AA16 push eax
    CallAt(c, 0x0052BA50, 0x0017AA1C);  // 0017AA17 call 0x0052BA50
    Push(c, c.ecx);  // 0017AA1C push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0017AA1D mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0017AA20 mov eax, esp
    W32(c.esp + 0xE8u, c.esp);  // 0017AA22 mov [esp+0xE8], esp
    W32(c.eax, c.ecx);  // 0017AA29 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0017AA2E);  // 0017AA2B call [esi+0x04]
    c.esp = c.esp + 0xE4u;  // 0017AA2E add esp, 0xE4
    c.esi = Pop(c);  // 0017AA34 pop esi
    c.ecx = Pop(c);  // 0017AA35 pop ecx
    return Ret(c);  // 0017AA36 ret
}

// ScrFunctor8244D0_Construct (0017AA40): builds a script functor (vtable 0x8244D0): the function, a word and two script values (0x11D5E0)
void ScrFunctor8244D0_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017AA40 push 0xFFFFFFFF
    Push(c, 0x36F403u);  // 0017AA42 push 0x36F403
    c.eax = R32(c.fs_base);  // 0017AA47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017AA4D push eax
    W32(c.fs_base, c.esp);  // 0017AA4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017AA55 push ecx
    Push(c, c.esi);  // 0017AA56 push esi
    c.esi = c.ecx;  // 0017AA57 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017AA59 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0017AA5D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017AA61 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0017AA65 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0017AA68 mov eax, [esp+0x20]
    W32(c.esi, 0x8244D0u);  // 0017AA6C mov dword ptr [esi], 0x8244D0
    c.edx = R32(c.ecx);  // 0017AA72 mov edx, [ecx]
    Push(c, c.eax);  // 0017AA74 push eax
    c.ecx = c.esi + 0xCu;  // 0017AA75 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0017AA78 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0017AA80 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x0017AA88);  // 0017AA83 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 0017AA88 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 0017AA8C mov edx, [ecx]
    c.eax = R32(c.esp + 0x28u);  // 0017AA8E mov eax, [esp+0x28]
    Push(c, c.eax);  // 0017AA92 push eax
    c.ecx = c.esi + 0x14u;  // 0017AA93 lea ecx, [esi+0x14]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0017AA96 mov byte ptr [esp+0x14], 0x01
    W32(c.esi + 0x10u, c.edx);  // 0017AA9B mov [esi+0x10], edx
    CallAt(c, 0x0011D5E0, 0x0017AAA3);  // 0017AA9E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 0017AAA3 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0017AAA7 mov eax, esi
    c.esi = Pop(c);  // 0017AAA9 pop esi
    W32(c.fs_base, c.ecx);  // 0017AAAA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017AAB1 add esp, 0x10
    return Ret(c, 0x14);  // 0017AAB4 ret 0x14
}

// ScrFunctor8244D0_Run (0017AAC0): calls the functor's function (+4) with its word and its two script values (copied, 0x11D5E0)
void ScrFunctor8244D0_Run(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017AAC0 push 0xFFFFFFFF
    Push(c, 0x36F3B8u);  // 0017AAC2 push 0x36F3B8
    c.eax = R32(c.fs_base);  // 0017AAC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017AACD push eax
    W32(c.fs_base, c.esp);  // 0017AACE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0017AAD5 sub esp, 0x08
    Push(c, c.esi);  // 0017AAD8 push esi
    c.esi = c.ecx;  // 0017AAD9 mov esi, ecx
    Push(c, c.ecx);  // 0017AADB push ecx
    c.eax = c.esi + 0x14u;  // 0017AADC lea eax, [esi+0x14]
    c.ecx = c.esp;  // 0017AADF mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0017AAE1 mov [esp+0x08], esp
    Push(c, c.eax);  // 0017AAE5 push eax
    CallAt(c, 0x0011D5E0, 0x0017AAEB);  // 0017AAE6 call 0x0011D5E0
    c.ecx = R32(c.esi + 0x10u);  // 0017AAEB mov ecx, [esi+0x10]
    Push(c, c.ecx);  // 0017AAEE push ecx
    Push(c, c.ecx);  // 0017AAEF push ecx
    c.edx = c.esi + 0xCu;  // 0017AAF0 lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0017AAF3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0017AAF5 mov [esp+0x14], esp
    Push(c, c.edx);  // 0017AAF9 push edx
    W32(c.esp + 0x24u, 0x0u);  // 0017AAFA mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x0017AB07);  // 0017AB02 call 0x0011D5E0
    Push(c, c.ecx);  // 0017AB07 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0017AB08 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0017AB0B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0017AB0D mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0017AB11 mov [eax], ecx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0017AB13 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0017AB1E);  // 0017AB1B call [esi+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017AB1E mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 0017AB22 add esp, 0x10
    W32(c.fs_base, c.ecx);  // 0017AB25 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0017AB2C pop esi
    c.esp = c.esp + 0x14u;  // 0017AB2D add esp, 0x14
    return Ret(c);  // 0017AB30 ret
}

// ScrArgs5_Init (0017AC70): fills five argument slots of 0x14 bytes with 0 and the undefined int and float
void ScrArgs5_Init(X86Context& c) {
    c.eax = c.ecx;  // 0017AC70 mov eax, ecx
    W32(c.eax, 0x0u);  // 0017AC72 mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 0017AC78 mov dword ptr [eax+0x04], 0x00
    c.ecx = R32(0x922EC0u);  // 0017AC7F mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 0017AC85 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 0017AC88 mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 0017AC8E mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 0017AC91 mov ecx, [0x00922EC0]
    W32(c.eax + 0x10u, c.ecx);  // 0017AC97 mov [eax+0x10], ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0017AC9A movss xmm0, dword ptr [0x00922EAC]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0017ACA2 movss [eax+0x14], xmm0
    c.edx = c.eax + 0x4u;  // 0017ACA7 lea edx, [eax+0x04]
    W32(c.edx + 0x14u, 0x0u);  // 0017ACAA mov dword ptr [edx+0x14], 0x00
    c.ecx = R32(0x922EC0u);  // 0017ACB1 mov ecx, [0x00922EC0]
    W32(c.edx + 0x18u, c.ecx);  // 0017ACB7 mov [edx+0x18], ecx
    c.ecx = R32(0x922EC0u);  // 0017ACBA mov ecx, [0x00922EC0]
    W32(c.edx + 0x1Cu, c.ecx);  // 0017ACC0 mov [edx+0x1C], ecx
    c.ecx = R32(0x922EC0u);  // 0017ACC3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x20u, c.ecx);  // 0017ACC9 mov [edx+0x20], ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0017ACCC movss xmm0, dword ptr [0x00922EAC]
    c.edx = c.edx + 0x14u;  // 0017ACD4 add edx, 0x14
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 0017ACD7 movss [edx+0x10], xmm0
    W32(c.edx + 0x14u, 0x0u);  // 0017ACDC mov dword ptr [edx+0x14], 0x00
    c.ecx = R32(0x922EC0u);  // 0017ACE3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x18u, c.ecx);  // 0017ACE9 mov [edx+0x18], ecx
    c.ecx = R32(0x922EC0u);  // 0017ACEC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0x14u;  // 0017ACF2 add edx, 0x14
    W32(c.edx + 0x8u, c.ecx);  // 0017ACF5 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 0017ACF8 mov ecx, [0x00922EC0]
    W32(c.edx + 0xCu, c.ecx);  // 0017ACFE mov [edx+0x0C], ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0017AD01 movss xmm0, dword ptr [0x00922EAC]
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 0017AD09 movss [edx+0x10], xmm0
    W32(c.edx + 0x14u, 0x0u);  // 0017AD0E mov dword ptr [edx+0x14], 0x00
    c.ecx = R32(0x922EC0u);  // 0017AD15 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0x14u;  // 0017AD1B add edx, 0x14
    W32(c.edx + 0x4u, c.ecx);  // 0017AD1E mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 0017AD21 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 0017AD27 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 0017AD2A mov ecx, [0x00922EC0]
    W32(c.edx + 0xCu, c.ecx);  // 0017AD30 mov [edx+0x0C], ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0017AD33 movss xmm0, dword ptr [0x00922EAC]
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 0017AD3B movss [edx+0x10], xmm0
    return Ret(c);  // 0017AD40 ret
}

// ScrArgs5_Copy (0017AD50): copies the five argument slots of 0x14 bytes and the leading word from another set
void ScrArgs5_Copy(X86Context& c) {
    Push(c, c.ebx);  // 0017AD50 push ebx
    c.eax = c.ecx;  // 0017AD51 mov eax, ecx
    Push(c, c.esi);  // 0017AD53 push esi
    Push(c, c.edi);  // 0017AD54 push edi
    c.edi = R32(c.esp + 0x10u);  // 0017AD55 mov edi, [esp+0x10]
    c.ecx = R32(c.edi);  // 0017AD59 mov ecx, [edi]
    c.esi = c.eax + 0x4u;  // 0017AD5B lea esi, [eax+0x04]
    W32(c.eax, c.ecx);  // 0017AD5E mov [eax], ecx
    c.edx = c.esi;  // 0017AD60 mov edx, esi
    c.edx = c.edx - c.eax;  // 0017AD62 sub edx, eax
    c.ecx = c.eax;  // 0017AD64 mov ecx, eax
    c.edx = c.edx + c.edi * 1 + 0x8u;  // 0017AD66 lea edx, [edx+edi*1+0x08]
    c.ecx = c.ecx - c.edi;  // 0017AD6A sub ecx, edi
    c.edi = 0x4u;  // 0017AD6C mov edi, 0x04
loc_0017AD71:
    c.ebx = R32(c.edx - 0x8u);  // 0017AD71 mov ebx, [edx-0x08]
    W32(c.esi, c.ebx);  // 0017AD74 mov [esi], ebx
    c.ebx = R32(c.edx - 0x4u);  // 0017AD76 mov ebx, [edx-0x04]
    W32(c.esi + 0x4u, c.ebx);  // 0017AD79 mov [esi+0x04], ebx
    c.ebx = R32(c.edx);  // 0017AD7C mov ebx, [edx]
    W32(c.ecx + c.edx * 1, c.ebx);  // 0017AD7E mov [ecx+edx*1], ebx
    c.ebx = R32(c.edx + 0x4u);  // 0017AD81 mov ebx, [edx+0x04]
    W32(c.esi + 0xCu, c.ebx);  // 0017AD84 mov [esi+0x0C], ebx
    c.ebx = R32(c.edx + 0x8u);  // 0017AD87 mov ebx, [edx+0x08]
    W32(c.esi + 0x10u, c.ebx);  // 0017AD8A mov [esi+0x10], ebx
    c.esi = c.esi + 0x14u;  // 0017AD8D add esi, 0x14
    c.edx = c.edx + 0x14u;  // 0017AD90 add edx, 0x14
    c.edi = c.edi - 1u;  // 0017AD93 dec edi
    if (c.edi != 0) goto loc_0017AD71;  // 0017AD94 jnz 0x0017AD71
    c.edi = Pop(c);  // 0017AD96 pop edi
    c.esi = Pop(c);  // 0017AD97 pop esi
    c.ebx = Pop(c);  // 0017AD98 pop ebx
    return Ret(c, 0x4);  // 0017AD99 ret 0x04
}

// ScrFunctor824458_Start (0017B050): allocates (0x922928) and builds a ScrFunctor824458 (0x17A550) and starts it as a functor thread (0x92216C)
void ScrFunctor824458_Start(X86Context& c) {
    Push(c, 0x2Cu);  // 0017B050 push 0x2C
    CallAt(c, R32(0x922928u), 0x0017B058);  // 0017B052 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017B058 add esp, 0x04
    if (c.eax != 0) {  // 0017B05D jz 0x0017B090
        c.ecx = R32(c.esp + 0x30u);  // 0017B05F mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 0017B063 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0017B067 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0017B068 mov ecx, [esp+0x2C]
        Push(c, c.edx);  // 0017B06C push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0017B06D mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0017B071 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0017B072 mov ecx, [esp+0x2C]
        Push(c, c.edx);  // 0017B076 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0017B077 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0017B07B push ecx
        Push(c, c.edx);  // 0017B07C push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0017B07D mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 0017B081 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0017B085 push ecx
        Push(c, c.edx);  // 0017B086 push edx
        c.ecx = c.eax;  // 0017B087 mov ecx, eax
        CallAt(c, 0x0017A550, 0x0017B08E);  // 0017B089 call 0x0017A550
        goto loc_0017B092;  // 0017B08E jmp 0x0017B092
    }
    c.eax = 0u;  // 0017B090 xor eax, eax
loc_0017B092:
    c.ecx = R32(c.esp + 0x4u);  // 0017B092 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x18u);  // 0017B096 mov edx, [esp+0x18]
    Push(c, c.ecx);  // 0017B09A push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0017B09B mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0017B09F push eax
    c.eax = R32(c.esp + 0x18u);  // 0017B0A0 mov eax, [esp+0x18]
    Push(c, c.edx);  // 0017B0A4 push edx
    c.edx = R32(c.esp + 0x14u);  // 0017B0A5 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0017B0A9 push eax
    Push(c, c.ecx);  // 0017B0AA push ecx
    Push(c, c.edx);  // 0017B0AB push edx
    CallAt(c, R32(0x92216Cu), 0x0017B0B2);  // 0017B0AC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0017B0B2 add esp, 0x18
    return Ret(c);  // 0017B0B5 ret
}

// ScrFunctor_Destroy_Str10 (0017B6A0): destroys a script functor: releases the script value at +0x10 and resets the vtable to the base (0x7F48D4)
void ScrFunctor_Destroy_Str10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017B6A0 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017B6A2 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017B6A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B6AD push eax
    W32(c.fs_base, c.esp);  // 0017B6AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B6B5 push ecx
    Push(c, c.esi);  // 0017B6B6 push esi
    c.esi = c.ecx;  // 0017B6B7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017B6B9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 0017B6BD lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x0u);  // 0017B6C0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0017B6CD);  // 0017B6C8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0017B6CD mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017B6D1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017B6D7 pop esi
    W32(c.fs_base, c.ecx);  // 0017B6D8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017B6DF add esp, 0x10
    return Ret(c);  // 0017B6E2 ret
}

// ScrFunctor_Destroy_Str14 (0017B710): destroys a script functor: releases the script value at +0x14 and resets the vtable to the base (0x7F48D4)
void ScrFunctor_Destroy_Str14(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017B710 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017B712 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017B717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B71D push eax
    W32(c.fs_base, c.esp);  // 0017B71E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B725 push ecx
    Push(c, c.esi);  // 0017B726 push esi
    c.esi = c.ecx;  // 0017B727 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017B729 mov [esp+0x04], esi
    c.ecx = c.esi + 0x14u;  // 0017B72D lea ecx, [esi+0x14]
    W32(c.esp + 0x10u, 0x0u);  // 0017B730 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0017B73D);  // 0017B738 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0017B73D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017B741 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017B747 pop esi
    W32(c.fs_base, c.ecx);  // 0017B748 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017B74F add esp, 0x10
    return Ret(c);  // 0017B752 ret
}

// ScrFunctor_Destroy_Str18 (0017B7F0): destroys a script functor: releases the script value at +0x18 and resets the vtable to the base (0x7F48D4)
void ScrFunctor_Destroy_Str18(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017B7F0 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017B7F2 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017B7F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B7FD push eax
    W32(c.fs_base, c.esp);  // 0017B7FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B805 push ecx
    Push(c, c.esi);  // 0017B806 push esi
    c.esi = c.ecx;  // 0017B807 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017B809 mov [esp+0x04], esi
    c.ecx = c.esi + 0x18u;  // 0017B80D lea ecx, [esi+0x18]
    W32(c.esp + 0x10u, 0x0u);  // 0017B810 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0017B81D);  // 0017B818 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0017B81D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017B821 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017B827 pop esi
    W32(c.fs_base, c.ecx);  // 0017B828 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017B82F add esp, 0x10
    return Ret(c);  // 0017B832 ret
}

// ScrFunctor_Destroy_StrF4Args10 (0017B860): destroys a script functor: releases the script value at +0xF4 and the argument block at +0x10 (0x52B970), resets the vtable
void ScrFunctor_Destroy_StrF4Args10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017B860 push 0xFFFFFFFF
    Push(c, 0x36F3E3u);  // 0017B862 push 0x36F3E3
    c.eax = R32(c.fs_base);  // 0017B867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B86D push eax
    W32(c.fs_base, c.esp);  // 0017B86E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B875 push ecx
    Push(c, c.esi);  // 0017B876 push esi
    c.esi = c.ecx;  // 0017B877 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017B879 mov [esp+0x04], esi
    c.ecx = c.esi + 0xF4u;  // 0017B87D lea ecx, [esi+0xF4]
    W32(c.esp + 0x10u, 0x1u);  // 0017B883 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0017B890);  // 0017B88B call 0x0011D640
    c.ecx = c.esi + 0x10u;  // 0017B890 lea ecx, [esi+0x10]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0017B893 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0052B970, 0x0017B89D);  // 0017B898 call 0x0052B970
    c.ecx = R32(c.esp + 0x8u);  // 0017B89D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017B8A1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017B8A7 pop esi
    W32(c.fs_base, c.ecx);  // 0017B8A8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017B8AF add esp, 0x10
    return Ret(c);  // 0017B8B2 ret
}

// ScrFunctor_Destroy_ArgsC (0017B8E0): destroys a script functor: releases the argument block at +0xC (0x52B970) and resets the vtable to the base (0x7F48D4)
void ScrFunctor_Destroy_ArgsC(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017B8E0 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017B8E2 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017B8E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B8ED push eax
    W32(c.fs_base, c.esp);  // 0017B8EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B8F5 push ecx
    Push(c, c.esi);  // 0017B8F6 push esi
    c.esi = c.ecx;  // 0017B8F7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017B8F9 mov [esp+0x04], esi
    c.ecx = c.esi + 0xCu;  // 0017B8FD lea ecx, [esi+0x0C]
    W32(c.esp + 0x10u, 0x0u);  // 0017B900 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0052B970, 0x0017B90D);  // 0017B908 call 0x0052B970
    c.ecx = R32(c.esp + 0x8u);  // 0017B90D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017B911 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017B917 pop esi
    W32(c.fs_base, c.ecx);  // 0017B918 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017B91F add esp, 0x10
    return Ret(c);  // 0017B922 ret
}

// ScrFunctor_Destroy_Str14StrC (0017B950): destroys a script functor: releases the script values at +0x14 and +0xC and resets the vtable to the base (0x7F48D4)
void ScrFunctor_Destroy_Str14StrC(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017B950 push 0xFFFFFFFF
    Push(c, 0x36F403u);  // 0017B952 push 0x36F403
    c.eax = R32(c.fs_base);  // 0017B957 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B95D push eax
    W32(c.fs_base, c.esp);  // 0017B95E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B965 push ecx
    Push(c, c.esi);  // 0017B966 push esi
    c.esi = c.ecx;  // 0017B967 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017B969 mov [esp+0x04], esi
    c.ecx = c.esi + 0x14u;  // 0017B96D lea ecx, [esi+0x14]
    W32(c.esp + 0x10u, 0x1u);  // 0017B970 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0017B97D);  // 0017B978 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 0017B97D lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0017B980 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0017B98A);  // 0017B985 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0017B98A mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017B98E mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017B994 pop esi
    W32(c.fs_base, c.ecx);  // 0017B995 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017B99C add esp, 0x10
    return Ret(c);  // 0017B99F ret
}

// ScrFunctorArgs5_Run (0017BBE0): calls the functor's function (+4) with its five argument slots (copied, 0x17AD50) and its words and vectors
void ScrFunctorArgs5_Run(X86Context& c) {
    Push(c, c.esi);  // 0017BBE0 push esi
    c.esi = c.ecx;  // 0017BBE1 mov esi, ecx
    c.esp = c.esp - 0xCu;  // 0017BBE3 sub esp, 0x0C
    c.ecx = c.esp;  // 0017BBE6 mov ecx, esp
    c.eax = c.esi + 0x74u;  // 0017BBE8 lea eax, [esi+0x74]
    c.edx = R32(c.eax);  // 0017BBEB mov edx, [eax]
    W32(c.ecx, c.edx);  // 0017BBED mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0017BBEF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0017BBF2 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0017BBF5 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 0017BBF8 mov [ecx+0x08], eax
    c.esp = c.esp - 0xCu;  // 0017BBFB sub esp, 0x0C
    c.edx = c.esp;  // 0017BBFE mov edx, esp
    c.ecx = c.esi + 0x68u;  // 0017BC00 lea ecx, [esi+0x68]
    c.eax = R32(c.ecx);  // 0017BC03 mov eax, [ecx]
    W32(c.edx, c.eax);  // 0017BC05 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 0017BC07 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 0017BC0A mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.eax);  // 0017BC0D mov [edx+0x04], eax
    Push(c, c.ecx);  // 0017BC10 push ecx
    c.eax = c.esp;  // 0017BC11 mov eax, esp
    W32(c.edx + 0x8u, c.ecx);  // 0017BC13 mov [edx+0x08], ecx
    c.edx = R32(c.esi + 0x64u);  // 0017BC16 mov edx, [esi+0x64]
    W32(c.eax, c.edx);  // 0017BC19 mov [eax], edx
    c.eax = R32(c.esi + 0x60u);  // 0017BC1B mov eax, [esi+0x60]
    Push(c, c.eax);  // 0017BC1E push eax
    c.esp = c.esp - 0x54u;  // 0017BC1F sub esp, 0x54
    c.edx = c.esi + 0xCu;  // 0017BC22 lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0017BC25 mov ecx, esp
    Push(c, c.edx);  // 0017BC27 push edx
    CallAt(c, 0x0017AD50, 0x0017BC2D);  // 0017BC28 call 0x0017AD50
    Push(c, c.ecx);  // 0017BC2D push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0017BC2E mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0017BC31 mov eax, esp
    W32(c.eax, c.ecx);  // 0017BC33 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0017BC38);  // 0017BC35 call [esi+0x04]
    c.esp = c.esp + 0x78u;  // 0017BC38 add esp, 0x78
    c.esi = Pop(c);  // 0017BC3B pop esi
    return Ret(c);  // 0017BC3C ret
}

// ScrArray24_At (0017BE40): the address of element n (0x18 bytes each) of a script array, grown (0x17BD20) when n is past its size
void ScrArray24_At(X86Context& c) {
    Push(c, c.esi);  // 0017BE40 push esi
    c.esi = R32(c.esp + 0x8u);  // 0017BE41 mov esi, [esp+0x08]
    Push(c, c.edi);  // 0017BE45 push edi
    c.edi = c.ecx;  // 0017BE46 mov edi, ecx
    if (c.esi < R32(c.edi + 0x8u)) {  // 0017BE4B jnb 0x0017BE5A
        c.ecx = R32(c.edi);  // 0017BE4D mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 0017BE4F lea eax, [esi+esi*2]
        c.edi = Pop(c);  // 0017BE52 pop edi
        c.eax = c.ecx + c.eax * 8;  // 0017BE53 lea eax, [ecx+eax*8]
        c.esi = Pop(c);  // 0017BE56 pop esi
        return Ret(c, 0x4);  // 0017BE57 ret 0x04
    }
    c.edx = c.esi + 0x4u;  // 0017BE5A lea edx, [esi+0x04]
    Push(c, c.edx);  // 0017BE5D push edx
    c.eax = c.esi + 0x1u;  // 0017BE5E lea eax, [esi+0x01]
    Push(c, c.eax);  // 0017BE61 push eax
    c.ecx = c.edi;  // 0017BE62 mov ecx, edi
    CallAt(c, 0x0017BD20, 0x0017BE69);  // 0017BE64 call 0x0017BD20
    c.edx = R32(c.edi);  // 0017BE69 mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 0017BE6B lea ecx, [esi+esi*2]
    c.edi = Pop(c);  // 0017BE6E pop edi
    c.eax = c.edx + c.ecx * 8;  // 0017BE6F lea eax, [edx+ecx*8]
    c.esi = Pop(c);  // 0017BE72 pop esi
    return Ret(c, 0x4);  // 0017BE73 ret 0x04
}

// ScrArray8_At (0017C050): the address of element n (8 bytes each) of a script array, grown (0x17BFB0) when n is past its capacity
void ScrArray8_At(X86Context& c) {
    Push(c, c.esi);  // 0017C050 push esi
    c.esi = c.ecx;  // 0017C051 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 0017C053 mov eax, [esi+0x08]
    Push(c, c.edi);  // 0017C056 push edi
    c.edi = R32(c.esp + 0xCu);  // 0017C057 mov edi, [esp+0x0C]
    if (c.edi >= c.eax) {  // 0017C05D jb 0x0017C06E
        c.ecx = c.edi + 0x4u;  // 0017C05F lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0017C062 push ecx
        c.edx = c.edi + 0x1u;  // 0017C063 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0017C066 push edx
        c.ecx = c.esi;  // 0017C067 mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x0017C06E);  // 0017C069 call 0x0017BFB0
    }
    c.eax = R32(c.esi);  // 0017C06E mov eax, [esi]
    c.eax = c.eax + c.edi * 8;  // 0017C070 lea eax, [eax+edi*8]
    c.edi = Pop(c);  // 0017C073 pop edi
    c.esi = Pop(c);  // 0017C074 pop esi
    return Ret(c, 0x4);  // 0017C075 ret 0x04
}

// ScrTable_GetOrAdd1C (0017C080): finds key n in a script table (0x11DB70) or adds a new zeroed 0x1C-byte entry (0x2FB3D0, 0x11EA10); returns its first word
void ScrTable_GetOrAdd1C(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 0017C080 sub esp, 0x1C
    Push(c, c.ebx);  // 0017C083 push ebx
    Push(c, c.ebp);  // 0017C084 push ebp
    c.ebp = R32(c.esp + 0x28u);  // 0017C085 mov ebp, [esp+0x28]
    Push(c, c.esi);  // 0017C089 push esi
    Push(c, c.ebp);  // 0017C08A push ebp
    c.ebx = c.ecx;  // 0017C08B mov ebx, ecx
    CallAt(c, 0x0011DB70, 0x0017C092);  // 0017C08D call 0x0011DB70
    c.esi = 0u;  // 0017C092 xor esi, esi
    if (c.eax == c.esi) {  // 0017C096 jnz 0x0017C0F2
        Push(c, 0x4u);  // 0017C098 push 0x04
        Push(c, 0x1Cu);  // 0017C09A push 0x1C
        W32(c.esp + 0x14u, c.esi);  // 0017C09C mov [esp+0x14], esi
        W32(c.esp + 0x18u, c.esi);  // 0017C0A0 mov [esp+0x18], esi
        W32(c.esp + 0x1Cu, c.esi);  // 0017C0A4 mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.esi);  // 0017C0A8 mov [esp+0x20], esi
        W32(c.esp + 0x24u, c.esi);  // 0017C0AC mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.esi);  // 0017C0B0 mov [esp+0x28], esi
        W32(c.esp + 0x2Cu, c.esi);  // 0017C0B4 mov [esp+0x2C], esi
        CallAt(c, 0x002FB3D0, 0x0017C0BD);  // 0017C0B8 call 0x002FB3D0
        c.esp = c.esp + 0x8u;  // 0017C0BD add esp, 0x08
        if (c.eax != c.esi) {  // 0017C0C2 jz 0x0017C0E7
            Push(c, c.edi);  // 0017C0C4 push edi
            c.edi = c.eax;  // 0017C0C5 mov edi, eax
            c.ecx = 0x7u;  // 0017C0C7 mov ecx, 0x07
            c.esi = c.esp + 0x10u;  // 0017C0CC lea esi, [esp+0x10]
            x86_rep_movs(c, kernel::g_base, 4);  // 0017C0D0 rep movsd
            c.edi = Pop(c);  // 0017C0D2 pop edi
            Push(c, c.eax);  // 0017C0D3 push eax
            Push(c, c.ebp);  // 0017C0D4 push ebp
            c.ecx = c.ebx;  // 0017C0D5 mov ecx, ebx
            CallAt(c, 0x0011EA10, 0x0017C0DC);  // 0017C0D7 call 0x0011EA10
            c.eax = R32(c.eax);  // 0017C0DC mov eax, [eax]
            c.esi = Pop(c);  // 0017C0DE pop esi
            c.ebp = Pop(c);  // 0017C0DF pop ebp
            c.ebx = Pop(c);  // 0017C0E0 pop ebx
            c.esp = c.esp + 0x1Cu;  // 0017C0E1 add esp, 0x1C
            return Ret(c, 0x4);  // 0017C0E4 ret 0x04
        }
        c.eax = 0u;  // 0017C0E7 xor eax, eax
        Push(c, c.eax);  // 0017C0E9 push eax
        Push(c, c.ebp);  // 0017C0EA push ebp
        c.ecx = c.ebx;  // 0017C0EB mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0017C0F2);  // 0017C0ED call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0017C0F2 mov eax, [eax]
    c.esi = Pop(c);  // 0017C0F4 pop esi
    c.ebp = Pop(c);  // 0017C0F5 pop ebp
    c.ebx = Pop(c);  // 0017C0F6 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0017C0F7 add esp, 0x1C
    return Ret(c, 0x4);  // 0017C0FA ret 0x04
}

// ScrFunctorVec_Run (0017C1B0): calls the functor's function (+4) with its words (+8, +0xC), a vector made from +0x10 (0x52D600) and its last word (+0x1C)
void ScrFunctorVec_Run(X86Context& c) {
    Push(c, c.ecx);  // 0017C1B0 push ecx
    Push(c, c.esi);  // 0017C1B1 push esi
    c.esi = c.ecx;  // 0017C1B2 mov esi, ecx
    c.eax = R32(c.esi + 0x1Cu);  // 0017C1B4 mov eax, [esi+0x1C]
    Push(c, c.eax);  // 0017C1B7 push eax
    c.esp = c.esp - 0xCu;  // 0017C1B8 sub esp, 0x0C
    c.ecx = c.esp;  // 0017C1BB mov ecx, esp
    c.eax = 0u;  // 0017C1BD xor eax, eax
    c.edx = c.esi + 0x10u;  // 0017C1BF lea edx, [esi+0x10]
    W32(c.esp + 0x14u, c.esp);  // 0017C1C2 mov [esp+0x14], esp
    Push(c, c.edx);  // 0017C1C6 push edx
    W32(c.ecx, c.eax);  // 0017C1C7 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0017C1C9 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0017C1CC mov [ecx+0x08], eax
    CallAt(c, 0x0052D600, 0x0017C1D4);  // 0017C1CF call 0x0052D600
    Push(c, c.ecx);  // 0017C1D4 push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0017C1D5 mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0017C1D8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0017C1DA mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0017C1DE mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0017C1E0 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0017C1E3 push ecx
    c.eax = c.esp;  // 0017C1E4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0017C1E6 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0017C1EA mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x0017C1EF);  // 0017C1EC call [esi+0x04]
    c.esp = c.esp + 0x18u;  // 0017C1EF add esp, 0x18
    c.esi = Pop(c);  // 0017C1F2 pop esi
    c.ecx = Pop(c);  // 0017C1F3 pop ecx
    return Ret(c);  // 0017C1F4 ret
}

// ScrTable_GetOrAdd_17C200 (0017C280): finds key n in a script table (0x11DB70) or adds an empty entry (0x17C200); returns its first word
void ScrTable_GetOrAdd_17C200(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0017C280 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0017C286 push 0xFFFFFFFF
    Push(c, 0x36F418u);  // 0017C288 push 0x36F418
    Push(c, c.eax);  // 0017C28D push eax
    W32(c.fs_base, c.esp);  // 0017C28E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017C295 sub esp, 0x0C
    Push(c, c.esi);  // 0017C298 push esi
    Push(c, c.edi);  // 0017C299 push edi
    c.edi = R32(c.esp + 0x24u);  // 0017C29A mov edi, [esp+0x24]
    Push(c, c.edi);  // 0017C29E push edi
    c.esi = c.ecx;  // 0017C29F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x0017C2A6);  // 0017C2A1 call 0x0011DB70
    c.ecx = 0u;  // 0017C2A6 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0017C2AA jnz 0x0017C2C9
        W32(c.esp + 0x8u, c.ecx);  // 0017C2AC mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 0017C2B0 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 0017C2B4 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 0017C2B8 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0017C2BC push eax
        W32(c.esp + 0x20u, c.ecx);  // 0017C2BD mov [esp+0x20], ecx
        Push(c, c.edi);  // 0017C2C1 push edi
        c.ecx = c.esi;  // 0017C2C2 mov ecx, esi
        CallAt(c, 0x0017C200, 0x0017C2C9);  // 0017C2C4 call 0x0017C200
    }
    c.ecx = R32(c.esp + 0x14u);  // 0017C2C9 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 0017C2CD mov eax, [eax]
    c.edi = Pop(c);  // 0017C2CF pop edi
    c.esi = Pop(c);  // 0017C2D0 pop esi
    W32(c.fs_base, c.ecx);  // 0017C2D1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0017C2D8 add esp, 0x18
    return Ret(c, 0x4);  // 0017C2DB ret 0x04
}

// ScrTable_GetCopy_45C410 (0017C2E0): finds key n in a script table (0x11DB70) and copies its entry to the result (0x45C410), or clears the result
void ScrTable_GetCopy_45C410(X86Context& c) {
    Push(c, c.ecx);  // 0017C2E0 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0017C2E1 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0017C2E5 push edi
    c.edi = 0u;  // 0017C2E6 xor edi, edi
    Push(c, c.eax);  // 0017C2E8 push eax
    W32(c.esp + 0x8u, c.edi);  // 0017C2E9 mov [esp+0x08], edi
    CallAt(c, 0x0011DB70, 0x0017C2F2);  // 0017C2ED call 0x0011DB70
    if (c.eax != c.edi) {  // 0017C2F4 jz 0x0017C315
        c.eax = R32(c.eax);  // 0017C2F6 mov eax, [eax]
        Push(c, c.esi);  // 0017C2F8 push esi
        c.esi = R32(c.esp + 0x10u);  // 0017C2F9 mov esi, [esp+0x10]
        Push(c, c.eax);  // 0017C2FD push eax
        c.ecx = c.esi;  // 0017C2FE mov ecx, esi
        W32(c.esi, c.edi);  // 0017C300 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 0017C302 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edi);  // 0017C305 mov [esi+0x08], edi
        CallAt(c, 0x0045C410, 0x0017C30D);  // 0017C308 call 0x0045C410
        c.eax = c.esi;  // 0017C30D mov eax, esi
        c.esi = Pop(c);  // 0017C30F pop esi
        c.edi = Pop(c);  // 0017C310 pop edi
        c.ecx = Pop(c);  // 0017C311 pop ecx
        return Ret(c, 0x8);  // 0017C312 ret 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 0017C315 mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 0017C319 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 0017C31B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 0017C31E mov [eax+0x08], edi
    c.edi = Pop(c);  // 0017C321 pop edi
    c.ecx = Pop(c);  // 0017C322 pop ecx
    return Ret(c, 0x8);  // 0017C323 ret 0x08
}

// ScrTable_GetCopy_45C7C0 (0017C3B0): finds key n in a script table (0x11DB70) and copies its entry to the result (0x45C7C0), or clears the result
void ScrTable_GetCopy_45C7C0(X86Context& c) {
    Push(c, c.ecx);  // 0017C3B0 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0017C3B1 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0017C3B5 push edi
    c.edi = 0u;  // 0017C3B6 xor edi, edi
    Push(c, c.eax);  // 0017C3B8 push eax
    W32(c.esp + 0x8u, c.edi);  // 0017C3B9 mov [esp+0x08], edi
    CallAt(c, 0x0011DB70, 0x0017C3C2);  // 0017C3BD call 0x0011DB70
    if (c.eax != c.edi) {  // 0017C3C4 jz 0x0017C3E5
        c.eax = R32(c.eax);  // 0017C3C6 mov eax, [eax]
        Push(c, c.esi);  // 0017C3C8 push esi
        c.esi = R32(c.esp + 0x10u);  // 0017C3C9 mov esi, [esp+0x10]
        Push(c, c.eax);  // 0017C3CD push eax
        c.ecx = c.esi;  // 0017C3CE mov ecx, esi
        W32(c.esi, c.edi);  // 0017C3D0 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 0017C3D2 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edi);  // 0017C3D5 mov [esi+0x08], edi
        CallAt(c, 0x0045C7C0, 0x0017C3DD);  // 0017C3D8 call 0x0045C7C0
        c.eax = c.esi;  // 0017C3DD mov eax, esi
        c.esi = Pop(c);  // 0017C3DF pop esi
        c.edi = Pop(c);  // 0017C3E0 pop edi
        c.ecx = Pop(c);  // 0017C3E1 pop ecx
        return Ret(c, 0x8);  // 0017C3E2 ret 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 0017C3E5 mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 0017C3E9 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 0017C3EB mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 0017C3EE mov [eax+0x08], edi
    c.edi = Pop(c);  // 0017C3F1 pop edi
    c.ecx = Pop(c);  // 0017C3F2 pop ecx
    return Ret(c, 0x8);  // 0017C3F3 ret 0x08
}

// ScrTable_GetOrAdd_17C330 (0017C400): finds key n in a script table (0x11DB70) or adds an empty entry (0x17C330); returns its first word
void ScrTable_GetOrAdd_17C330(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0017C400 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0017C406 push 0xFFFFFFFF
    Push(c, 0x36F438u);  // 0017C408 push 0x36F438
    Push(c, c.eax);  // 0017C40D push eax
    W32(c.fs_base, c.esp);  // 0017C40E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017C415 sub esp, 0x0C
    Push(c, c.esi);  // 0017C418 push esi
    Push(c, c.edi);  // 0017C419 push edi
    c.edi = R32(c.esp + 0x24u);  // 0017C41A mov edi, [esp+0x24]
    Push(c, c.edi);  // 0017C41E push edi
    c.esi = c.ecx;  // 0017C41F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x0017C426);  // 0017C421 call 0x0011DB70
    c.ecx = 0u;  // 0017C426 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0017C42A jnz 0x0017C449
        W32(c.esp + 0x8u, c.ecx);  // 0017C42C mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 0017C430 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 0017C434 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 0017C438 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0017C43C push eax
        W32(c.esp + 0x20u, c.ecx);  // 0017C43D mov [esp+0x20], ecx
        Push(c, c.edi);  // 0017C441 push edi
        c.ecx = c.esi;  // 0017C442 mov ecx, esi
        CallAt(c, 0x0017C330, 0x0017C449);  // 0017C444 call 0x0017C330
    }
    c.ecx = R32(c.esp + 0x14u);  // 0017C449 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 0017C44D mov eax, [eax]
    c.edi = Pop(c);  // 0017C44F pop edi
    c.esi = Pop(c);  // 0017C450 pop esi
    W32(c.fs_base, c.ecx);  // 0017C451 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0017C458 add esp, 0x18
    return Ret(c, 0x4);  // 0017C45B ret 0x04
}

// ScrTable_GetCopy_45C860 (0017C4E0): finds key n in a script table (0x11DB70) and copies its entry to the result (0x45C860), or clears the result
void ScrTable_GetCopy_45C860(X86Context& c) {
    Push(c, c.ecx);  // 0017C4E0 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0017C4E1 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0017C4E5 push edi
    c.edi = 0u;  // 0017C4E6 xor edi, edi
    Push(c, c.eax);  // 0017C4E8 push eax
    W32(c.esp + 0x8u, c.edi);  // 0017C4E9 mov [esp+0x08], edi
    CallAt(c, 0x0011DB70, 0x0017C4F2);  // 0017C4ED call 0x0011DB70
    if (c.eax != c.edi) {  // 0017C4F4 jz 0x0017C515
        c.eax = R32(c.eax);  // 0017C4F6 mov eax, [eax]
        Push(c, c.esi);  // 0017C4F8 push esi
        c.esi = R32(c.esp + 0x10u);  // 0017C4F9 mov esi, [esp+0x10]
        Push(c, c.eax);  // 0017C4FD push eax
        c.ecx = c.esi;  // 0017C4FE mov ecx, esi
        W32(c.esi, c.edi);  // 0017C500 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 0017C502 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edi);  // 0017C505 mov [esi+0x08], edi
        CallAt(c, 0x0045C860, 0x0017C50D);  // 0017C508 call 0x0045C860
        c.eax = c.esi;  // 0017C50D mov eax, esi
        c.esi = Pop(c);  // 0017C50F pop esi
        c.edi = Pop(c);  // 0017C510 pop edi
        c.ecx = Pop(c);  // 0017C511 pop ecx
        return Ret(c, 0x8);  // 0017C512 ret 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 0017C515 mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 0017C519 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 0017C51B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 0017C51E mov [eax+0x08], edi
    c.edi = Pop(c);  // 0017C521 pop edi
    c.ecx = Pop(c);  // 0017C522 pop ecx
    return Ret(c, 0x8);  // 0017C523 ret 0x08
}

// ScrTable_GetOrAdd_17C460 (0017C530): finds key n in a script table (0x11DB70) or adds an empty entry (0x17C460); returns its first word
void ScrTable_GetOrAdd_17C460(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0017C530 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0017C536 push 0xFFFFFFFF
    Push(c, 0x36F458u);  // 0017C538 push 0x36F458
    Push(c, c.eax);  // 0017C53D push eax
    W32(c.fs_base, c.esp);  // 0017C53E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017C545 sub esp, 0x0C
    Push(c, c.esi);  // 0017C548 push esi
    Push(c, c.edi);  // 0017C549 push edi
    c.edi = R32(c.esp + 0x24u);  // 0017C54A mov edi, [esp+0x24]
    Push(c, c.edi);  // 0017C54E push edi
    c.esi = c.ecx;  // 0017C54F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x0017C556);  // 0017C551 call 0x0011DB70
    c.ecx = 0u;  // 0017C556 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0017C55A jnz 0x0017C579
        W32(c.esp + 0x8u, c.ecx);  // 0017C55C mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 0017C560 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 0017C564 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 0017C568 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0017C56C push eax
        W32(c.esp + 0x20u, c.ecx);  // 0017C56D mov [esp+0x20], ecx
        Push(c, c.edi);  // 0017C571 push edi
        c.ecx = c.esi;  // 0017C572 mov ecx, esi
        CallAt(c, 0x0017C460, 0x0017C579);  // 0017C574 call 0x0017C460
    }
    c.ecx = R32(c.esp + 0x14u);  // 0017C579 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 0017C57D mov eax, [eax]
    c.edi = Pop(c);  // 0017C57F pop edi
    c.esi = Pop(c);  // 0017C580 pop esi
    W32(c.fs_base, c.ecx);  // 0017C581 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0017C588 add esp, 0x18
    return Ret(c, 0x4);  // 0017C58B ret 0x04
}

// ScrTable_GetCopy_45C8E0 (0017C610): finds key n in a script table (0x11DB70) and copies its entry to the result (0x45C8E0), or clears the result
void ScrTable_GetCopy_45C8E0(X86Context& c) {
    Push(c, c.ecx);  // 0017C610 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0017C611 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0017C615 push edi
    c.edi = 0u;  // 0017C616 xor edi, edi
    Push(c, c.eax);  // 0017C618 push eax
    W32(c.esp + 0x8u, c.edi);  // 0017C619 mov [esp+0x08], edi
    CallAt(c, 0x0011DB70, 0x0017C622);  // 0017C61D call 0x0011DB70
    if (c.eax != c.edi) {  // 0017C624 jz 0x0017C645
        c.eax = R32(c.eax);  // 0017C626 mov eax, [eax]
        Push(c, c.esi);  // 0017C628 push esi
        c.esi = R32(c.esp + 0x10u);  // 0017C629 mov esi, [esp+0x10]
        Push(c, c.eax);  // 0017C62D push eax
        c.ecx = c.esi;  // 0017C62E mov ecx, esi
        W32(c.esi, c.edi);  // 0017C630 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 0017C632 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edi);  // 0017C635 mov [esi+0x08], edi
        CallAt(c, 0x0045C8E0, 0x0017C63D);  // 0017C638 call 0x0045C8E0
        c.eax = c.esi;  // 0017C63D mov eax, esi
        c.esi = Pop(c);  // 0017C63F pop esi
        c.edi = Pop(c);  // 0017C640 pop edi
        c.ecx = Pop(c);  // 0017C641 pop ecx
        return Ret(c, 0x8);  // 0017C642 ret 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 0017C645 mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 0017C649 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 0017C64B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 0017C64E mov [eax+0x08], edi
    c.edi = Pop(c);  // 0017C651 pop edi
    c.ecx = Pop(c);  // 0017C652 pop ecx
    return Ret(c, 0x8);  // 0017C653 ret 0x08
}

// ScrTable_GetOrAdd_17C590 (0017C660): finds key n in a script table (0x11DB70) or adds an empty entry (0x17C590); returns its first word
void ScrTable_GetOrAdd_17C590(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0017C660 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0017C666 push 0xFFFFFFFF
    Push(c, 0x36F498u);  // 0017C668 push 0x36F498
    Push(c, c.eax);  // 0017C66D push eax
    W32(c.fs_base, c.esp);  // 0017C66E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017C675 sub esp, 0x0C
    Push(c, c.esi);  // 0017C678 push esi
    Push(c, c.edi);  // 0017C679 push edi
    c.edi = R32(c.esp + 0x24u);  // 0017C67A mov edi, [esp+0x24]
    Push(c, c.edi);  // 0017C67E push edi
    c.esi = c.ecx;  // 0017C67F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x0017C686);  // 0017C681 call 0x0011DB70
    c.ecx = 0u;  // 0017C686 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0017C68A jnz 0x0017C6A9
        W32(c.esp + 0x8u, c.ecx);  // 0017C68C mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 0017C690 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 0017C694 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 0017C698 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0017C69C push eax
        W32(c.esp + 0x20u, c.ecx);  // 0017C69D mov [esp+0x20], ecx
        Push(c, c.edi);  // 0017C6A1 push edi
        c.ecx = c.esi;  // 0017C6A2 mov ecx, esi
        CallAt(c, 0x0017C590, 0x0017C6A9);  // 0017C6A4 call 0x0017C590
    }
    c.ecx = R32(c.esp + 0x14u);  // 0017C6A9 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 0017C6AD mov eax, [eax]
    c.edi = Pop(c);  // 0017C6AF pop edi
    c.esi = Pop(c);  // 0017C6B0 pop esi
    W32(c.fs_base, c.ecx);  // 0017C6B1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0017C6B8 add esp, 0x18
    return Ret(c, 0x4);  // 0017C6BB ret 0x04
}

// ScrTable_GetOrAdd_17C100 (0017C6C0): finds key n in a script table (0x11DB70) or adds an empty entry (0x17C100); returns its first word
void ScrTable_GetOrAdd_17C100(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0017C6C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0017C6C6 push 0xFFFFFFFF
    Push(c, 0x36F4B8u);  // 0017C6C8 push 0x36F4B8
    Push(c, c.eax);  // 0017C6CD push eax
    W32(c.fs_base, c.esp);  // 0017C6CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017C6D5 sub esp, 0x0C
    Push(c, c.esi);  // 0017C6D8 push esi
    Push(c, c.edi);  // 0017C6D9 push edi
    c.edi = R32(c.esp + 0x24u);  // 0017C6DA mov edi, [esp+0x24]
    Push(c, c.edi);  // 0017C6DE push edi
    c.esi = c.ecx;  // 0017C6DF mov esi, ecx
    CallAt(c, 0x0011DB70, 0x0017C6E6);  // 0017C6E1 call 0x0011DB70
    c.ecx = 0u;  // 0017C6E6 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0017C6EA jnz 0x0017C709
        W32(c.esp + 0x8u, c.ecx);  // 0017C6EC mov [esp+0x08], ecx
        W32(c.esp + 0xCu, c.ecx);  // 0017C6F0 mov [esp+0x0C], ecx
        W32(c.esp + 0x10u, c.ecx);  // 0017C6F4 mov [esp+0x10], ecx
        c.eax = c.esp + 0x8u;  // 0017C6F8 lea eax, [esp+0x08]
        Push(c, c.eax);  // 0017C6FC push eax
        W32(c.esp + 0x20u, c.ecx);  // 0017C6FD mov [esp+0x20], ecx
        Push(c, c.edi);  // 0017C701 push edi
        c.ecx = c.esi;  // 0017C702 mov ecx, esi
        CallAt(c, 0x0017C100, 0x0017C709);  // 0017C704 call 0x0017C100
    }
    c.ecx = R32(c.esp + 0x14u);  // 0017C709 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 0017C70D mov eax, [eax]
    c.edi = Pop(c);  // 0017C70F pop edi
    c.esi = Pop(c);  // 0017C710 pop esi
    W32(c.fs_base, c.ecx);  // 0017C711 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0017C718 add esp, 0x18
    return Ret(c, 0x4);  // 0017C71B ret 0x04
}

// ScrTable_GetCopy_17BB40 (0017C720): finds key n in a script table (0x11DB70) and copies its entry to the result (0x17BB40), or clears the result
void ScrTable_GetCopy_17BB40(X86Context& c) {
    Push(c, c.ecx);  // 0017C720 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0017C721 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0017C725 push edi
    c.edi = 0u;  // 0017C726 xor edi, edi
    Push(c, c.eax);  // 0017C728 push eax
    W32(c.esp + 0x8u, c.edi);  // 0017C729 mov [esp+0x08], edi
    CallAt(c, 0x0011DB70, 0x0017C732);  // 0017C72D call 0x0011DB70
    if (c.eax != c.edi) {  // 0017C734 jz 0x0017C755
        c.eax = R32(c.eax);  // 0017C736 mov eax, [eax]
        Push(c, c.esi);  // 0017C738 push esi
        c.esi = R32(c.esp + 0x10u);  // 0017C739 mov esi, [esp+0x10]
        Push(c, c.eax);  // 0017C73D push eax
        c.ecx = c.esi;  // 0017C73E mov ecx, esi
        W32(c.esi, c.edi);  // 0017C740 mov [esi], edi
        W32(c.esi + 0x4u, c.edi);  // 0017C742 mov [esi+0x04], edi
        W32(c.esi + 0x8u, c.edi);  // 0017C745 mov [esi+0x08], edi
        CallAt(c, 0x0017BB40, 0x0017C74D);  // 0017C748 call 0x0017BB40
        c.eax = c.esi;  // 0017C74D mov eax, esi
        c.esi = Pop(c);  // 0017C74F pop esi
        c.edi = Pop(c);  // 0017C750 pop edi
        c.ecx = Pop(c);  // 0017C751 pop ecx
        return Ret(c, 0x8);  // 0017C752 ret 0x08
    }
    c.eax = R32(c.esp + 0xCu);  // 0017C755 mov eax, [esp+0x0C]
    W32(c.eax, c.edi);  // 0017C759 mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 0017C75B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 0017C75E mov [eax+0x08], edi
    c.edi = Pop(c);  // 0017C761 pop edi
    c.ecx = Pop(c);  // 0017C762 pop ecx
    return Ret(c, 0x8);  // 0017C763 ret 0x08
}

// ScrFunctor82494C_Construct (0017C770): builds a script functor (vtable 0x82494C): the function, two words and two arrays (0x45C270)
void ScrFunctor82494C_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017C770 push 0xFFFFFFFF
    Push(c, 0x36F4E3u);  // 0017C772 push 0x36F4E3
    c.eax = R32(c.fs_base);  // 0017C777 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017C77D push eax
    W32(c.fs_base, c.esp);  // 0017C77E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017C785 push ecx
    Push(c, c.esi);  // 0017C786 push esi
    c.esi = c.ecx;  // 0017C787 mov esi, ecx
    Push(c, c.edi);  // 0017C789 push edi
    W32(c.esp + 0x8u, c.esi);  // 0017C78A mov [esp+0x08], esi
    c.eax = R32(c.esp + 0x1Cu);  // 0017C78E mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 0017C792 mov ecx, [esp+0x20]
    W32(c.esi + 0x4u, c.eax);  // 0017C796 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x24u);  // 0017C799 mov eax, [esp+0x24]
    W32(c.esi, 0x82494Cu);  // 0017C79D mov dword ptr [esi], 0x82494C
    c.edx = R32(c.ecx);  // 0017C7A3 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0017C7A5 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0017C7A8 mov ecx, [eax]
    c.edx = R32(c.esp + 0x28u);  // 0017C7AA mov edx, [esp+0x28]
    W32(c.esi + 0xCu, c.ecx);  // 0017C7AE mov [esi+0x0C], ecx
    c.edi = 0u;  // 0017C7B1 xor edi, edi
    c.ecx = c.esi + 0x10u;  // 0017C7B3 lea ecx, [esi+0x10]
    Push(c, c.edx);  // 0017C7B6 push edx
    W32(c.esp + 0x18u, c.edi);  // 0017C7B7 mov [esp+0x18], edi
    W32(c.ecx, c.edi);  // 0017C7BB mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 0017C7BD mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 0017C7C0 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x0017C7C8);  // 0017C7C3 call 0x0045C270
    c.eax = R32(c.esp + 0x2Cu);  // 0017C7C8 mov eax, [esp+0x2C]
    c.ecx = R32(c.eax);  // 0017C7CC mov ecx, [eax]
    c.edx = R32(c.esp + 0x30u);  // 0017C7CE mov edx, [esp+0x30]
    W32(c.esi + 0x1Cu, c.ecx);  // 0017C7D2 mov [esi+0x1C], ecx
    c.eax = R32(c.edx);  // 0017C7D5 mov eax, [edx]
    c.ecx = R32(c.esp + 0x34u);  // 0017C7D7 mov ecx, [esp+0x34]
    W32(c.esi + 0x20u, c.eax);  // 0017C7DB mov [esi+0x20], eax
    c.edx = R32(c.ecx);  // 0017C7DE mov edx, [ecx]
    c.eax = R32(c.esp + 0x38u);  // 0017C7E0 mov eax, [esp+0x38]
    W32(c.esi + 0x24u, c.edx);  // 0017C7E4 mov [esi+0x24], edx
    c.ecx = R32(c.eax);  // 0017C7E7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x3Cu);  // 0017C7E9 mov edx, [esp+0x3C]
    W32(c.esi + 0x28u, c.ecx);  // 0017C7ED mov [esi+0x28], ecx
    c.eax = R32(c.edx);  // 0017C7F0 mov eax, [edx]
    c.edx = R32(c.esp + 0x40u);  // 0017C7F2 mov edx, [esp+0x40]
    c.ecx = c.esi + 0x30u;  // 0017C7F6 lea ecx, [esi+0x30]
    W32(c.esi + 0x2Cu, c.eax);  // 0017C7F9 mov [esi+0x2C], eax
    Push(c, c.edx);  // 0017C7FC push edx
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 0017C7FD mov byte ptr [esp+0x18], 0x01
    W32(c.ecx, c.edi);  // 0017C802 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 0017C804 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 0017C807 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x0017C80F);  // 0017C80A call 0x0045C270
    c.ecx = R32(c.esp + 0xCu);  // 0017C80F mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0017C813 pop edi
    c.eax = c.esi;  // 0017C814 mov eax, esi
    c.esi = Pop(c);  // 0017C816 pop esi
    W32(c.fs_base, c.ecx);  // 0017C817 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017C81E add esp, 0x10
    return Ret(c, 0x28);  // 0017C821 ret 0x28
}

// ScrFunctor824958_Construct (0017C830): builds a script functor (vtable 0x824958): the function, four words and an array (0x45C270)
void ScrFunctor824958_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017C830 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017C832 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017C837 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017C83D push eax
    W32(c.fs_base, c.esp);  // 0017C83E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017C845 push ecx
    Push(c, c.esi);  // 0017C846 push esi
    c.esi = c.ecx;  // 0017C847 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017C849 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0017C84D mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0017C851 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0017C855 mov [esi+0x04], ecx
    W32(c.esi, 0x824958u);  // 0017C858 mov dword ptr [esi], 0x824958
    c.ecx = R32(c.edx);  // 0017C85E mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0017C860 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0017C864 mov [esi+0x08], ecx
    c.ecx = R32(c.edx);  // 0017C867 mov ecx, [edx]
    c.edx = R32(c.esp + 0x24u);  // 0017C869 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0017C86D mov [esi+0x0C], ecx
    c.ecx = R32(c.edx);  // 0017C870 mov ecx, [edx]
    c.edx = R32(c.esp + 0x28u);  // 0017C872 mov edx, [esp+0x28]
    W32(c.esi + 0x10u, c.ecx);  // 0017C876 mov [esi+0x10], ecx
    c.eax = 0u;  // 0017C879 xor eax, eax
    c.ecx = c.esi + 0x14u;  // 0017C87B lea ecx, [esi+0x14]
    Push(c, c.edx);  // 0017C87E push edx
    W32(c.esp + 0x14u, c.eax);  // 0017C87F mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0017C883 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0017C885 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0017C888 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0017C890);  // 0017C88B call 0x0045C270
    c.ecx = R32(c.esp + 0x8u);  // 0017C890 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0017C894 mov eax, esi
    c.esi = Pop(c);  // 0017C896 pop esi
    W32(c.fs_base, c.ecx);  // 0017C897 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017C89E add esp, 0x10
    return Ret(c, 0x14);  // 0017C8A1 ret 0x14
}

// ScrTable_GetCopy_E337F297 (0017CA10): copies the entry of key 0xE337F297 of the table 0x10 bytes back to the result (ScrTable_GetCopy_45C860)
void ScrTable_GetCopy_E337F297(X86Context& c) {
    Push(c, c.ecx);  // 0017CA10 push ecx
    Push(c, c.esi);  // 0017CA11 push esi
    c.esi = R32(c.esp + 0xCu);  // 0017CA12 mov esi, [esp+0x0C]
    Push(c, 0xE337F297u);  // 0017CA16 push 0xE337F297
    Push(c, c.esi);  // 0017CA1B push esi
    c.ecx = c.ecx + 0xFFFFFFF0u;  // 0017CA1C add ecx, 0xFFFFFFF0
    W32(c.esp + 0xCu, 0x0u);  // 0017CA1F mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0017C4E0, 0x0017CA2C);  // 0017CA27 call 0x0017C4E0
    c.eax = c.esi;  // 0017CA2C mov eax, esi
    c.esi = Pop(c);  // 0017CA2E pop esi
    c.ecx = Pop(c);  // 0017CA2F pop ecx
    return Ret(c, 0x4);  // 0017CA30 ret 0x04
}

// ScrFunctor82494C_Run (0017CA40): calls the functor's function (+4) with its words and its arrays (copied, 0x45C270)
void ScrFunctor82494C_Run(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017CA40 push 0xFFFFFFFF
    Push(c, 0x36F518u);  // 0017CA42 push 0x36F518
    c.eax = R32(c.fs_base);  // 0017CA47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017CA4D push eax
    W32(c.fs_base, c.esp);  // 0017CA4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0017CA55 sub esp, 0x08
    Push(c, c.esi);  // 0017CA58 push esi
    Push(c, c.edi);  // 0017CA59 push edi
    c.esi = c.ecx;  // 0017CA5A mov esi, ecx
    c.esp = c.esp - 0xCu;  // 0017CA5C sub esp, 0x0C
    c.ecx = c.esp;  // 0017CA5F mov ecx, esp
    c.edi = 0u;  // 0017CA61 xor edi, edi
    c.eax = c.esi + 0x30u;  // 0017CA63 lea eax, [esi+0x30]
    W32(c.esp + 0x14u, c.esp);  // 0017CA66 mov [esp+0x14], esp
    Push(c, c.eax);  // 0017CA6A push eax
    W32(c.ecx, c.edi);  // 0017CA6B mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 0017CA6D mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 0017CA70 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x0017CA78);  // 0017CA73 call 0x0045C270
    c.ecx = R32(c.esi + 0x2Cu);  // 0017CA78 mov ecx, [esi+0x2C]
    c.edx = R32(c.esi + 0x28u);  // 0017CA7B mov edx, [esi+0x28]
    c.eax = R32(c.esi + 0x24u);  // 0017CA7E mov eax, [esi+0x24]
    Push(c, c.ecx);  // 0017CA81 push ecx
    c.ecx = R32(c.esi + 0x20u);  // 0017CA82 mov ecx, [esi+0x20]
    Push(c, c.edx);  // 0017CA85 push edx
    c.edx = R32(c.esi + 0x1Cu);  // 0017CA86 mov edx, [esi+0x1C]
    Push(c, c.eax);  // 0017CA89 push eax
    Push(c, c.ecx);  // 0017CA8A push ecx
    Push(c, c.edx);  // 0017CA8B push edx
    c.esp = c.esp - 0xCu;  // 0017CA8C sub esp, 0x0C
    c.ecx = c.esp;  // 0017CA8F mov ecx, esp
    c.eax = c.esi + 0x10u;  // 0017CA91 lea eax, [esi+0x10]
    W32(c.esp + 0x38u, c.esp);  // 0017CA94 mov [esp+0x38], esp
    Push(c, c.eax);  // 0017CA98 push eax
    W32(c.esp + 0x48u, c.edi);  // 0017CA99 mov [esp+0x48], edi
    W32(c.ecx, c.edi);  // 0017CA9D mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 0017CA9F mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 0017CAA2 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x0017CAAA);  // 0017CAA5 call 0x0045C270
    Push(c, c.ecx);  // 0017CAAA push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0017CAAB mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0017CAAE mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0017CAB0 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 0017CAB4 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0017CAB6 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0017CAB9 push ecx
    c.eax = c.esp;  // 0017CABA mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0017CABC mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 0017CAC0 mov [eax], edx
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0017CAC2 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0017CACD);  // 0017CACA call [esi+0x04]
    c.ecx = R32(c.esp + 0x44u);  // 0017CACD mov ecx, [esp+0x44]
    c.esp = c.esp + 0x34u;  // 0017CAD1 add esp, 0x34
    c.edi = Pop(c);  // 0017CAD4 pop edi
    W32(c.fs_base, c.ecx);  // 0017CAD5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0017CADC pop esi
    c.esp = c.esp + 0x14u;  // 0017CADD add esp, 0x14
    return Ret(c);  // 0017CAE0 ret
}

// ScrFunctor824958_Run (0017CAF0): calls the functor's function (+4) with its four words and its array (copied, 0x45C270)
void ScrFunctor824958_Run(X86Context& c) {
    Push(c, c.ecx);  // 0017CAF0 push ecx
    Push(c, c.esi);  // 0017CAF1 push esi
    c.esp = c.esp - 0xCu;  // 0017CAF2 sub esp, 0x0C
    c.eax = 0u;  // 0017CAF5 xor eax, eax
    c.esi = c.ecx;  // 0017CAF7 mov esi, ecx
    c.ecx = c.esp;  // 0017CAF9 mov ecx, esp
    W32(c.ecx, c.eax);  // 0017CAFB mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0017CAFD mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0017CB00 mov [ecx+0x08], eax
    c.eax = c.esi + 0x14u;  // 0017CB03 lea eax, [esi+0x14]
    W32(c.esp + 0x10u, c.esp);  // 0017CB06 mov [esp+0x10], esp
    Push(c, c.eax);  // 0017CB0A push eax
    CallAt(c, 0x0045C270, 0x0017CB10);  // 0017CB0B call 0x0045C270
    Push(c, c.ecx);  // 0017CB10 push ecx
    c.ecx = R32(c.esi + 0x10u);  // 0017CB11 mov ecx, [esi+0x10]
    c.eax = c.esp;  // 0017CB14 mov eax, esp
    W32(c.eax, c.ecx);  // 0017CB16 mov [eax], ecx
    c.edx = R32(c.esi + 0xCu);  // 0017CB18 mov edx, [esi+0x0C]
    W32(c.esp + 0x14u, c.esp);  // 0017CB1B mov [esp+0x14], esp
    Push(c, c.ecx);  // 0017CB1F push ecx
    c.eax = c.esp;  // 0017CB20 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0017CB22 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0017CB26 push ecx
    W32(c.eax, c.edx);  // 0017CB27 mov [eax], edx
    c.ecx = R32(c.esi + 0x8u);  // 0017CB29 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0017CB2C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0017CB2E mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0017CB32 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0017CB37);  // 0017CB34 call [esi+0x04]
    c.esp = c.esp + 0x18u;  // 0017CB37 add esp, 0x18
    c.esi = Pop(c);  // 0017CB3A pop esi
    c.ecx = Pop(c);  // 0017CB3B pop ecx
    return Ret(c);  // 0017CB3C ret
}

// ScrList_Erase_45E770 (0017CEA0): unlinks a node from a script list, destroys it (0x45E770), frees it (0x2F5E10), counts it out and returns the next
void ScrList_Erase_45E770(X86Context& c) {
    Push(c, c.ebx);  // 0017CEA0 push ebx
    Push(c, c.esi);  // 0017CEA1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0017CEA2 mov esi, [esp+0x10]
    c.ebx = R32(c.esi);  // 0017CEA6 mov ebx, [esi]
    Push(c, c.edi);  // 0017CEA8 push edi
    c.edi = c.ecx;  // 0017CEA9 mov edi, ecx
    if (c.esi != R32(c.edi + 0x4u)) {  // 0017CEAE jz 0x0017CED6
        c.eax = R32(c.esi + 0x4u);  // 0017CEB0 mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 0017CEB3 mov ecx, [esi]
        W32(c.eax, c.ecx);  // 0017CEB5 mov [eax], ecx
        c.edx = R32(c.esi);  // 0017CEB7 mov edx, [esi]
        c.eax = R32(c.esi + 0x4u);  // 0017CEB9 mov eax, [esi+0x04]
        c.ecx = c.esi;  // 0017CEBC mov ecx, esi
        W32(c.edx + 0x4u, c.eax);  // 0017CEBE mov [edx+0x04], eax
        CallAt(c, 0x0045E770, 0x0017CEC6);  // 0017CEC1 call 0x0045E770
        Push(c, c.esi);  // 0017CEC6 push esi
        CallAt(c, 0x002F5E10, 0x0017CECC);  // 0017CEC7 call 0x002F5E10
        c.eax = R32(c.edi + 0x8u);  // 0017CECC mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 0017CECF add esp, 0x04
        c.eax = c.eax - 1u;  // 0017CED2 dec eax
        W32(c.edi + 0x8u, c.eax);  // 0017CED3 mov [edi+0x08], eax
    }
    c.eax = R32(c.esp + 0x10u);  // 0017CED6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0017CEDA pop edi
    c.esi = Pop(c);  // 0017CEDB pop esi
    W32(c.eax, c.ebx);  // 0017CEDC mov [eax], ebx
    c.ebx = Pop(c);  // 0017CEDE pop ebx
    return Ret(c, 0x8);  // 0017CEDF ret 0x08
}

// ScrList_Erase_45F600 (0017EC00): unlinks a node from a script list, destroys it (0x45F600), frees it (0x2F5E10), counts it out and returns the next
void ScrList_Erase_45F600(X86Context& c) {
    Push(c, c.ebx);  // 0017EC00 push ebx
    Push(c, c.esi);  // 0017EC01 push esi
    c.esi = R32(c.esp + 0x10u);  // 0017EC02 mov esi, [esp+0x10]
    c.ebx = R32(c.esi);  // 0017EC06 mov ebx, [esi]
    Push(c, c.edi);  // 0017EC08 push edi
    c.edi = c.ecx;  // 0017EC09 mov edi, ecx
    if (c.esi != R32(c.edi + 0x4u)) {  // 0017EC0E jz 0x0017EC36
        c.eax = R32(c.esi + 0x4u);  // 0017EC10 mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 0017EC13 mov ecx, [esi]
        W32(c.eax, c.ecx);  // 0017EC15 mov [eax], ecx
        c.edx = R32(c.esi);  // 0017EC17 mov edx, [esi]
        c.eax = R32(c.esi + 0x4u);  // 0017EC19 mov eax, [esi+0x04]
        c.ecx = c.esi;  // 0017EC1C mov ecx, esi
        W32(c.edx + 0x4u, c.eax);  // 0017EC1E mov [edx+0x04], eax
        CallAt(c, 0x0045F600, 0x0017EC26);  // 0017EC21 call 0x0045F600
        Push(c, c.esi);  // 0017EC26 push esi
        CallAt(c, 0x002F5E10, 0x0017EC2C);  // 0017EC27 call 0x002F5E10
        c.eax = R32(c.edi + 0x8u);  // 0017EC2C mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 0017EC2F add esp, 0x04
        c.eax = c.eax - 1u;  // 0017EC32 dec eax
        W32(c.edi + 0x8u, c.eax);  // 0017EC33 mov [edi+0x08], eax
    }
    c.eax = R32(c.esp + 0x10u);  // 0017EC36 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0017EC3A pop edi
    c.esi = Pop(c);  // 0017EC3B pop esi
    W32(c.eax, c.ebx);  // 0017EC3C mov [eax], ebx
    c.ebx = Pop(c);  // 0017EC3E pop ebx
    return Ret(c, 0x8);  // 0017EC3F ret 0x08
}

// ScrTable_GetVecOrAdd (0017ED70): finds a key (0x17CB40) or adds it with the undefined vector (0x17E680); returns its entry
void ScrTable_GetVecOrAdd(X86Context& c) {
    c.esp = c.esp - 0x24u;  // 0017ED70 sub esp, 0x24
    Push(c, c.esi);  // 0017ED73 push esi
    Push(c, c.edi);  // 0017ED74 push edi
    c.edi = R32(c.esp + 0x30u);  // 0017ED75 mov edi, [esp+0x30]
    Push(c, c.edi);  // 0017ED79 push edi
    c.eax = c.esp + 0x34u;  // 0017ED7A lea eax, [esp+0x34]
    Push(c, c.eax);  // 0017ED7E push eax
    c.esi = c.ecx;  // 0017ED7F mov esi, ecx
    CallAt(c, 0x0017CB40, 0x0017ED86);  // 0017ED81 call 0x0017CB40
    c.eax = R32(c.esp + 0x30u);  // 0017ED86 mov eax, [esp+0x30]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0017ED8D jnz 0x0017EDDA
        LoadSS(c, 0, R32(0x922EB8u));  // 0017ED8F movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.edi);  // 0017ED97 mov ecx, [edi]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0017ED99 movss [esp+0x10], xmm0
        c.edx = R32(c.esp + 0x10u);  // 0017ED9F mov edx, [esp+0x10]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0017EDA3 movss [esp+0x14], xmm0
        c.eax = R32(c.esp + 0x14u);  // 0017EDA9 mov eax, [esp+0x14]
        W32(c.esp + 0x1Cu, c.ecx);  // 0017EDAD mov [esp+0x1C], ecx
        W32(c.esp + 0x20u, c.edx);  // 0017EDB1 mov [esp+0x20], edx
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0017EDB5 movss [esp+0x18], xmm0
        c.ecx = R32(c.esp + 0x18u);  // 0017EDBB mov ecx, [esp+0x18]
        c.edx = c.esp + 0x1Cu;  // 0017EDBF lea edx, [esp+0x1C]
        W32(c.esp + 0x24u, c.eax);  // 0017EDC3 mov [esp+0x24], eax
        Push(c, c.edx);  // 0017EDC7 push edx
        c.eax = c.esp + 0xCu;  // 0017EDC8 lea eax, [esp+0x0C]
        W32(c.esp + 0x2Cu, c.ecx);  // 0017EDCC mov [esp+0x2C], ecx
        Push(c, c.eax);  // 0017EDD0 push eax
        c.ecx = c.esi;  // 0017EDD1 mov ecx, esi
        CallAt(c, 0x0017E680, 0x0017EDD8);  // 0017EDD3 call 0x0017E680
        c.eax = R32(c.eax);  // 0017EDD8 mov eax, [eax]
    }
    c.edi = Pop(c);  // 0017EDDA pop edi
    c.eax = c.eax + 0xCu;  // 0017EDDB add eax, 0x0C
    c.esi = Pop(c);  // 0017EDDE pop esi
    c.esp = c.esp + 0x24u;  // 0017EDDF add esp, 0x24
    return Ret(c, 0x4);  // 0017EDE2 ret 0x04
}

// ScrArray40_At (0017F2E0): the address of element n (0x28 bytes each) of a script array, grown (0x17EEC0) when n is past its size
void ScrArray40_At(X86Context& c) {
    Push(c, c.esi);  // 0017F2E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0017F2E1 mov esi, [esp+0x08]
    Push(c, c.edi);  // 0017F2E5 push edi
    c.edi = c.ecx;  // 0017F2E6 mov edi, ecx
    if (c.esi < R32(c.edi + 0x8u)) {  // 0017F2EB jnb 0x0017F2FA
        c.ecx = R32(c.edi);  // 0017F2ED mov ecx, [edi]
        c.eax = c.esi + c.esi * 4;  // 0017F2EF lea eax, [esi+esi*4]
        c.edi = Pop(c);  // 0017F2F2 pop edi
        c.eax = c.ecx + c.eax * 8;  // 0017F2F3 lea eax, [ecx+eax*8]
        c.esi = Pop(c);  // 0017F2F6 pop esi
        return Ret(c, 0x4);  // 0017F2F7 ret 0x04
    }
    c.edx = c.esi + 0x4u;  // 0017F2FA lea edx, [esi+0x04]
    Push(c, c.edx);  // 0017F2FD push edx
    c.eax = c.esi + 0x1u;  // 0017F2FE lea eax, [esi+0x01]
    Push(c, c.eax);  // 0017F301 push eax
    c.ecx = c.edi;  // 0017F302 mov ecx, edi
    CallAt(c, 0x0017EEC0, 0x0017F309);  // 0017F304 call 0x0017EEC0
    c.edx = R32(c.edi);  // 0017F309 mov edx, [edi]
    c.ecx = c.esi + c.esi * 4;  // 0017F30B lea ecx, [esi+esi*4]
    c.edi = Pop(c);  // 0017F30E pop edi
    c.eax = c.edx + c.ecx * 8;  // 0017F30F lea eax, [edx+ecx*8]
    c.esi = Pop(c);  // 0017F312 pop esi
    return Ret(c, 0x4);  // 0017F313 ret 0x04
}

// ScrList_Erase_4610D0 (0017F440): unlinks a node from a script list, destroys it (0x4610D0), frees it (0x2F5E10), counts it out and returns the next
void ScrList_Erase_4610D0(X86Context& c) {
    Push(c, c.ebx);  // 0017F440 push ebx
    Push(c, c.esi);  // 0017F441 push esi
    c.esi = R32(c.esp + 0x10u);  // 0017F442 mov esi, [esp+0x10]
    c.ebx = R32(c.esi);  // 0017F446 mov ebx, [esi]
    Push(c, c.edi);  // 0017F448 push edi
    c.edi = c.ecx;  // 0017F449 mov edi, ecx
    if (c.esi != R32(c.edi + 0x4u)) {  // 0017F44E jz 0x0017F476
        c.eax = R32(c.esi + 0x4u);  // 0017F450 mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 0017F453 mov ecx, [esi]
        W32(c.eax, c.ecx);  // 0017F455 mov [eax], ecx
        c.edx = R32(c.esi);  // 0017F457 mov edx, [esi]
        c.eax = R32(c.esi + 0x4u);  // 0017F459 mov eax, [esi+0x04]
        c.ecx = c.esi;  // 0017F45C mov ecx, esi
        W32(c.edx + 0x4u, c.eax);  // 0017F45E mov [edx+0x04], eax
        CallAt(c, 0x004610D0, 0x0017F466);  // 0017F461 call 0x004610D0
        Push(c, c.esi);  // 0017F466 push esi
        CallAt(c, 0x002F5E10, 0x0017F46C);  // 0017F467 call 0x002F5E10
        c.eax = R32(c.edi + 0x8u);  // 0017F46C mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 0017F46F add esp, 0x04
        c.eax = c.eax - 1u;  // 0017F472 dec eax
        W32(c.edi + 0x8u, c.eax);  // 0017F473 mov [edi+0x08], eax
    }
    c.eax = R32(c.esp + 0x10u);  // 0017F476 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0017F47A pop edi
    c.esi = Pop(c);  // 0017F47B pop esi
    W32(c.eax, c.ebx);  // 0017F47C mov [eax], ebx
    c.ebx = Pop(c);  // 0017F47E pop ebx
    return Ret(c, 0x8);  // 0017F47F ret 0x08
}

// ScrList_Erase_4614D0 (0017F490): unlinks a node from a script list, destroys it (0x4614D0), frees it (0x2F5E10), counts it out and returns the next
void ScrList_Erase_4614D0(X86Context& c) {
    Push(c, c.ebx);  // 0017F490 push ebx
    Push(c, c.esi);  // 0017F491 push esi
    c.esi = R32(c.esp + 0x10u);  // 0017F492 mov esi, [esp+0x10]
    c.ebx = R32(c.esi);  // 0017F496 mov ebx, [esi]
    Push(c, c.edi);  // 0017F498 push edi
    c.edi = c.ecx;  // 0017F499 mov edi, ecx
    if (c.esi != R32(c.edi + 0x4u)) {  // 0017F49E jz 0x0017F4C6
        c.eax = R32(c.esi + 0x4u);  // 0017F4A0 mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 0017F4A3 mov ecx, [esi]
        W32(c.eax, c.ecx);  // 0017F4A5 mov [eax], ecx
        c.edx = R32(c.esi);  // 0017F4A7 mov edx, [esi]
        c.eax = R32(c.esi + 0x4u);  // 0017F4A9 mov eax, [esi+0x04]
        c.ecx = c.esi;  // 0017F4AC mov ecx, esi
        W32(c.edx + 0x4u, c.eax);  // 0017F4AE mov [edx+0x04], eax
        CallAt(c, 0x004614D0, 0x0017F4B6);  // 0017F4B1 call 0x004614D0
        Push(c, c.esi);  // 0017F4B6 push esi
        CallAt(c, 0x002F5E10, 0x0017F4BC);  // 0017F4B7 call 0x002F5E10
        c.eax = R32(c.edi + 0x8u);  // 0017F4BC mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 0017F4BF add esp, 0x04
        c.eax = c.eax - 1u;  // 0017F4C2 dec eax
        W32(c.edi + 0x8u, c.eax);  // 0017F4C3 mov [edi+0x08], eax
    }
    c.eax = R32(c.esp + 0x10u);  // 0017F4C6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0017F4CA pop edi
    c.esi = Pop(c);  // 0017F4CB pop esi
    W32(c.eax, c.ebx);  // 0017F4CC mov [eax], ebx
    c.ebx = Pop(c);  // 0017F4CE pop ebx
    return Ret(c, 0x8);  // 0017F4CF ret 0x08
}

}  // namespace decomp

DECOMP_FUNC(0017A550) { decomp::ScrFunctor824458_Construct(ctx); }
DECOMP_FUNC(0017A5C0) { decomp::ScrFunctor824458_Run(ctx); }
DECOMP_FUNC(0017A600) { decomp::ScrFunctor3_Run(ctx); }
DECOMP_FUNC(0017A720) { decomp::ScrFunctor5_Run(ctx); }
DECOMP_FUNC(0017A740) { decomp::ScrFunctor824494_Construct(ctx); }
DECOMP_FUNC(0017A7E0) { decomp::ScrFunctor824494_Run(ctx); }
DECOMP_FUNC(0017A870) { decomp::ScrFunctor8244B8_Construct(ctx); }
DECOMP_FUNC(0017A900) { decomp::ScrFunctor8244B8_Run(ctx); }
DECOMP_FUNC(0017A9A0) { decomp::ScrFunctor8244C4_Construct(ctx); }
DECOMP_FUNC(0017AA00) { decomp::ScrFunctor8244C4_Run(ctx); }
DECOMP_FUNC(0017AA40) { decomp::ScrFunctor8244D0_Construct(ctx); }
DECOMP_FUNC(0017AAC0) { decomp::ScrFunctor8244D0_Run(ctx); }
DECOMP_FUNC(0017AC70) { decomp::ScrArgs5_Init(ctx); }
DECOMP_FUNC(0017AD50) { decomp::ScrArgs5_Copy(ctx); }
DECOMP_FUNC(0017B050) { decomp::ScrFunctor824458_Start(ctx); }
DECOMP_FUNC(0017B6A0) { decomp::ScrFunctor_Destroy_Str10(ctx); }
DECOMP_FUNC(0017B710) { decomp::ScrFunctor_Destroy_Str14(ctx); }
DECOMP_FUNC(0017B7F0) { decomp::ScrFunctor_Destroy_Str18(ctx); }
DECOMP_FUNC(0017B860) { decomp::ScrFunctor_Destroy_StrF4Args10(ctx); }
DECOMP_FUNC(0017B8E0) { decomp::ScrFunctor_Destroy_ArgsC(ctx); }
DECOMP_FUNC(0017B950) { decomp::ScrFunctor_Destroy_Str14StrC(ctx); }
DECOMP_FUNC(0017BBE0) { decomp::ScrFunctorArgs5_Run(ctx); }
DECOMP_FUNC(0017BE40) { decomp::ScrArray24_At(ctx); }
DECOMP_FUNC(0017C050) { decomp::ScrArray8_At(ctx); }
DECOMP_FUNC(0017C080) { decomp::ScrTable_GetOrAdd1C(ctx); }
DECOMP_FUNC(0017C1B0) { decomp::ScrFunctorVec_Run(ctx); }
DECOMP_FUNC(0017C280) { decomp::ScrTable_GetOrAdd_17C200(ctx); }
DECOMP_FUNC(0017C2E0) { decomp::ScrTable_GetCopy_45C410(ctx); }
DECOMP_FUNC(0017C3B0) { decomp::ScrTable_GetCopy_45C7C0(ctx); }
DECOMP_FUNC(0017C400) { decomp::ScrTable_GetOrAdd_17C330(ctx); }
DECOMP_FUNC(0017C4E0) { decomp::ScrTable_GetCopy_45C860(ctx); }
DECOMP_FUNC(0017C530) { decomp::ScrTable_GetOrAdd_17C460(ctx); }
DECOMP_FUNC(0017C610) { decomp::ScrTable_GetCopy_45C8E0(ctx); }
DECOMP_FUNC(0017C660) { decomp::ScrTable_GetOrAdd_17C590(ctx); }
DECOMP_FUNC(0017C6C0) { decomp::ScrTable_GetOrAdd_17C100(ctx); }
DECOMP_FUNC(0017C720) { decomp::ScrTable_GetCopy_17BB40(ctx); }
DECOMP_FUNC(0017C770) { decomp::ScrFunctor82494C_Construct(ctx); }
DECOMP_FUNC(0017C830) { decomp::ScrFunctor824958_Construct(ctx); }
DECOMP_FUNC(0017CA10) { decomp::ScrTable_GetCopy_E337F297(ctx); }
DECOMP_FUNC(0017CA40) { decomp::ScrFunctor82494C_Run(ctx); }
DECOMP_FUNC(0017CAF0) { decomp::ScrFunctor824958_Run(ctx); }
DECOMP_FUNC(0017CEA0) { decomp::ScrList_Erase_45E770(ctx); }
DECOMP_FUNC(0017EC00) { decomp::ScrList_Erase_45F600(ctx); }
DECOMP_FUNC(0017ED70) { decomp::ScrTable_GetVecOrAdd(ctx); }
DECOMP_FUNC(0017F2E0) { decomp::ScrArray40_At(ctx); }
DECOMP_FUNC(0017F440) { decomp::ScrList_Erase_4610D0(ctx); }
DECOMP_FUNC(0017F490) { decomp::ScrList_Erase_4614D0(ctx); }
