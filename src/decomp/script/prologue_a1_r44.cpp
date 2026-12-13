// script / PROLOGUE mission section, agent 1 round 44: prologue level script functions with no loop and no call through
// a pointer that the earlier rounds left, drafted by tools/decomp/draft.py and reviewed line by line against the game's
// listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses
// as the game. Level table set-up, record builders, two animation dispatchers, three thread functor constructors, an
// entity array map's operator[] and a level object constructor.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_prologue_AnimCallByType (0041B800): (type, a, b, c) 1 when 0x124AB0 (type, a, b, c) answers nonzero; else by type: 0x3B8FE918 goes on to 0x41B020, 0xC8A6BE0E to 0x41ADB0 and 0xEF77C779 to 0x41B650 (a, b and c passed in registers); any other type 0
void BroLvl_prologue_AnimCallByType(X86Context& c) {
    Push(c, c.ebx);  // 0041B800 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0041B801 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 0041B805 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0041B806 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0041B80A push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0041B80B mov esi, [esp+0x1C]
    Push(c, c.edi);  // 0041B80F push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0041B810 mov edi, [esp+0x1C]
    Push(c, c.esi);  // 0041B814 push esi
    Push(c, c.edi);  // 0041B815 push edi
    Push(c, c.ebx);  // 0041B816 push ebx
    Push(c, c.ebp);  // 0041B817 push ebp
    CallAt(c, 0x00124AB0, 0x0041B81D);  // 0041B818 call 0x00124AB0
    c.esp = c.esp + 0x10u;  // 0041B81D add esp, 0x10
    if (c.eax != 0) {  // 0041B822 jz 0x0041B82E
        c.edi = Pop(c);  // 0041B824 pop edi
        c.esi = Pop(c);  // 0041B825 pop esi
        c.ebp = Pop(c);  // 0041B826 pop ebp
        c.eax = 0x1u;  // 0041B827 mov eax, 0x01
        c.ebx = Pop(c);  // 0041B82C pop ebx
        return Ret(c);  // 0041B82D ret
    }
    if (c.ebp != 0x3B8FE918u) {  // 0041B834 jz 0x0041B86B
        if (c.ebp != 0xC8A6BE0Eu) {  // 0041B83C jz 0x0041B85C
            if (c.ebp != 0xEF77C779u) {  // 0041B844 jz 0x0041B84D
                c.edi = Pop(c);  // 0041B846 pop edi
                c.esi = Pop(c);  // 0041B847 pop esi
                c.ebp = Pop(c);  // 0041B848 pop ebp
                c.eax = 0u;  // 0041B849 xor eax, eax
                c.ebx = Pop(c);  // 0041B84B pop ebx
                return Ret(c);  // 0041B84C ret
            }
            c.eax = c.edi;  // 0041B84D mov eax, edi
            c.edi = Pop(c);  // 0041B84F pop edi
            c.edx = c.esi;  // 0041B850 mov edx, esi
            c.esi = Pop(c);  // 0041B852 pop esi
            c.ebp = Pop(c);  // 0041B853 pop ebp
            c.ecx = c.ebx;  // 0041B854 mov ecx, ebx
            c.ebx = Pop(c);  // 0041B856 pop ebx
            return Jump(c, 0x0041B650);  // 0041B857 jmp 0x0041B650
        }
        c.eax = c.edi;  // 0041B85C mov eax, edi
        c.edi = Pop(c);  // 0041B85E pop edi
        c.edx = c.esi;  // 0041B85F mov edx, esi
        c.esi = Pop(c);  // 0041B861 pop esi
        c.ebp = Pop(c);  // 0041B862 pop ebp
        c.ecx = c.ebx;  // 0041B863 mov ecx, ebx
        c.ebx = Pop(c);  // 0041B865 pop ebx
        return Jump(c, 0x0041ADB0);  // 0041B866 jmp 0x0041ADB0
    }
    c.ecx = c.edi;  // 0041B86B mov ecx, edi
    c.edi = Pop(c);  // 0041B86D pop edi
    c.edx = c.esi;  // 0041B86E mov edx, esi
    c.esi = Pop(c);  // 0041B870 pop esi
    c.ebp = Pop(c);  // 0041B871 pop ebp
    c.eax = c.ebx;  // 0041B872 mov eax, ebx
    c.ebx = Pop(c);  // 0041B874 pop ebx
    return Jump(c, 0x0041B020);  // 0041B875 jmp 0x0041B020
}

// BroLvl_prologue_LevelApi_AnimLookup (0041B8A0): the level callback at +0x54: (type, a) BroScr_AnimHandle_Lookup (type, a); when that is 0, by type: 0x3B8FE918 calls 0x41B020, 0xC8A6BE0E 0x41ADB0 and 0xEF77C779 0x41B650 with a, 0 and the address of a local word; returns the last answer
void BroLvl_prologue_LevelApi_AnimLookup(X86Context& c) {
    Push(c, c.ecx);  // 0041B8A0 push ecx
    Push(c, c.esi);  // 0041B8A1 push esi
    c.esi = R32(c.esp + 0xCu);  // 0041B8A2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 0041B8A6 push edi
    c.edi = R32(c.esp + 0x14u);  // 0041B8A7 mov edi, [esp+0x14]
    Push(c, c.edi);  // 0041B8AB push edi
    Push(c, c.esi);  // 0041B8AC push esi
    CallAt(c, 0x00124BE0, 0x0041B8B2);  // 0041B8AD call 0x00124BE0
    c.esp = c.esp + 0x8u;  // 0041B8B2 add esp, 0x08
    if (c.eax == 0) {  // 0041B8B7 jnz 0x0041B904
        if (c.esi != 0x3B8FE918u) {  // 0041B8BF jz 0x0041B8F7
            if (c.esi != 0xC8A6BE0Eu) {  // 0041B8C7 jz 0x0041B8E6
                if (c.esi != 0xEF77C779u) {  // 0041B8CF jz 0x0041B8D5
                    c.edi = Pop(c);  // 0041B8D1 pop edi
                    c.esi = Pop(c);  // 0041B8D2 pop esi
                    c.ecx = Pop(c);  // 0041B8D3 pop ecx
                    return Ret(c);  // 0041B8D4 ret
                }
                c.edx = 0u;  // 0041B8D5 xor edx, edx
                c.eax = c.esp + 0x8u;  // 0041B8D7 lea eax, [esp+0x08]
                c.ecx = c.edi;  // 0041B8DB mov ecx, edi
                CallAt(c, 0x0041B650, 0x0041B8E2);  // 0041B8DD call 0x0041B650
                c.edi = Pop(c);  // 0041B8E2 pop edi
                c.esi = Pop(c);  // 0041B8E3 pop esi
                c.ecx = Pop(c);  // 0041B8E4 pop ecx
                return Ret(c);  // 0041B8E5 ret
            }
            c.edx = 0u;  // 0041B8E6 xor edx, edx
            c.eax = c.esp + 0x8u;  // 0041B8E8 lea eax, [esp+0x08]
            c.ecx = c.edi;  // 0041B8EC mov ecx, edi
            CallAt(c, 0x0041ADB0, 0x0041B8F3);  // 0041B8EE call 0x0041ADB0
            c.edi = Pop(c);  // 0041B8F3 pop edi
            c.esi = Pop(c);  // 0041B8F4 pop esi
            c.ecx = Pop(c);  // 0041B8F5 pop ecx
            return Ret(c);  // 0041B8F6 ret
        }
        c.edx = 0u;  // 0041B8F7 xor edx, edx
        c.ecx = c.esp + 0x8u;  // 0041B8F9 lea ecx, [esp+0x08]
        c.eax = c.edi;  // 0041B8FD mov eax, edi
        CallAt(c, 0x0041B020, 0x0041B904);  // 0041B8FF call 0x0041B020
    }
    c.edi = Pop(c);  // 0041B904 pop edi
    c.esi = Pop(c);  // 0041B905 pop esi
    c.ecx = Pop(c);  // 0041B906 pop ecx
    return Ret(c);  // 0041B907 ret
}

// BroLvl_prologue_MakeRecord7F5EE8 (004275F0): (out*) a 0x1C-byte record built in out: the level object's word at +0x848, the word at 0x8C5AB8, a zero, a script string set to the text at 0x7F5EE8 (ScriptString_SetText, copied in with 0x11D5E0 and the temporary released) and the vector (0, the float at 0x83EB60, 0), in an SEH frame; returns out
void BroLvl_prologue_MakeRecord7F5EE8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004275F0 push 0xFFFFFFFF
    Push(c, 0x33B8DFu);  // 004275F2 push 0x33B8DF
    c.eax = R32(c.fs_base);  // 004275F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004275FD push eax
    W32(c.fs_base, c.esp);  // 004275FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00427605 sub esp, 0x2C
    Push(c, c.ebx);  // 00427608 push ebx
    c.ebx = 0u;  // 00427609 xor ebx, ebx
    Push(c, c.esi);  // 0042760B push esi
    W32(c.esp + 0x8u, c.ebx);  // 0042760C mov [esp+0x08], ebx
    Push(c, c.ebx);  // 00427610 push ebx
    c.ecx = c.esp + 0x28u;  // 00427611 lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, c.ebx);  // 00427615 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00427619 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0042761D mov [esp+0x24], ebx
    CallAt(c, 0x0011D5D0, 0x00427626);  // 00427621 call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EB8u));  // 00427626 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0042762E movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00427634 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0042763A movss [esp+0x30], xmm0
    c.eax = R32(0x921CBCu);  // 00427640 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x848u);  // 00427645 mov ecx, [eax+0x848]
    c.edx = R32(0x8C5AB8u);  // 0042764B mov edx, [0x008C5AB8]
    W32(c.esp + 0x18u, c.ecx);  // 00427651 mov [esp+0x18], ecx
    Push(c, 0x7F5EE8u);  // 00427655 push 0x7F5EE8
    c.ecx = c.esp + 0x28u;  // 0042765A lea ecx, [esp+0x28]
    W32(c.esp + 0x40u, 0x1u);  // 0042765E mov dword ptr [esp+0x40], 0x01
    W32(c.esp + 0x24u, c.edx);  // 00427666 mov [esp+0x24], edx
    CallAt(c, 0x0011DD20, 0x0042766F);  // 0042766A call 0x0011DD20
    c.xmm[0] = X86Xmm{};  // 0042766F xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 00427672 movss xmm1, dword ptr [0x0083EB60]
    c.esi = R32(c.esp + 0x44u);  // 0042767A mov esi, [esp+0x44]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0042767E movss [esp+0x0C], xmm0
    c.eax = R32(c.esp + 0xCu);  // 00427684 mov eax, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00427688 movss [esp+0x10], xmm1
    c.ecx = R32(c.esp + 0x10u);  // 0042768E mov ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.eax);  // 00427692 mov [esp+0x28], eax
    c.eax = R32(c.esp + 0x18u);  // 00427696 mov eax, [esp+0x18]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0042769A movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 004276A0 mov edx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ecx);  // 004276A4 mov [esp+0x2C], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 004276A8 mov ecx, [esp+0x1C]
    W32(c.esi, c.eax);  // 004276AC mov [esi], eax
    W32(c.esp + 0x30u, c.edx);  // 004276AE mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x20u);  // 004276B2 mov edx, [esp+0x20]
    c.eax = c.esp + 0x24u;  // 004276B6 lea eax, [esp+0x24]
    W32(c.esi + 0x4u, c.ecx);  // 004276BA mov [esi+0x04], ecx
    Push(c, c.eax);  // 004276BD push eax
    c.ecx = c.esi + 0xCu;  // 004276BE lea ecx, [esi+0x0C]
    W32(c.esi + 0x8u, c.edx);  // 004276C1 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x004276C9);  // 004276C4 call 0x0011D5E0
    c.edx = R32(c.esp + 0x28u);  // 004276C9 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 004276CD mov eax, [esp+0x2C]
    c.ecx = c.esi + 0x10u;  // 004276D1 lea ecx, [esi+0x10]
    W32(c.ecx, c.edx);  // 004276D4 mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 004276D6 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 004276DA mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 004276DD mov [ecx+0x08], edx
    c.ecx = c.esp + 0x24u;  // 004276E0 lea ecx, [esp+0x24]
    W32(c.esp + 0x8u, 0x1u);  // 004276E4 mov dword ptr [esp+0x08], 0x01
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004276EC mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004276F5);  // 004276F0 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 004276F5 mov ecx, [esp+0x34]
    c.eax = c.esi;  // 004276F9 mov eax, esi
    c.esi = Pop(c);  // 004276FB pop esi
    c.ebx = Pop(c);  // 004276FC pop ebx
    W32(c.fs_base, c.ecx);  // 004276FD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x38u;  // 00427704 add esp, 0x38
    return Ret(c);  // 00427707 ret
}

// BroLvl_prologue_MakeRecord7F5F04 (00427710): (out*) a 0x1C-byte record built in out: the level object's word at +0x848, the word at 0x8C59F8, a zero, a script string set to the text at 0x7F5F04 (ScriptString_SetText, copied in with 0x11D5E0 and the temporary released) and a zero vector, in an SEH frame; returns out
void BroLvl_prologue_MakeRecord7F5F04(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00427710 push 0xFFFFFFFF
    Push(c, 0x33B90Au);  // 00427712 push 0x33B90A
    c.eax = R32(c.fs_base);  // 00427717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042771D push eax
    W32(c.fs_base, c.esp);  // 0042771E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00427725 sub esp, 0x2C
    Push(c, c.ebx);  // 00427728 push ebx
    c.ebx = 0u;  // 00427729 xor ebx, ebx
    Push(c, c.esi);  // 0042772B push esi
    W32(c.esp + 0x8u, c.ebx);  // 0042772C mov [esp+0x08], ebx
    Push(c, c.ebx);  // 00427730 push ebx
    c.ecx = c.esp + 0x28u;  // 00427731 lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, c.ebx);  // 00427735 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00427739 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0042773D mov [esp+0x24], ebx
    CallAt(c, 0x0011D5D0, 0x00427746);  // 00427741 call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EB8u));  // 00427746 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0042774E movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00427754 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0042775A movss [esp+0x30], xmm0
    c.eax = R32(0x921CBCu);  // 00427760 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x848u);  // 00427765 mov ecx, [eax+0x848]
    c.edx = R32(0x8C59F8u);  // 0042776B mov edx, [0x008C59F8]
    W32(c.esp + 0x18u, c.ecx);  // 00427771 mov [esp+0x18], ecx
    Push(c, 0x7F5F04u);  // 00427775 push 0x7F5F04
    c.ecx = c.esp + 0x28u;  // 0042777A lea ecx, [esp+0x28]
    W32(c.esp + 0x40u, 0x1u);  // 0042777E mov dword ptr [esp+0x40], 0x01
    W32(c.esp + 0x20u, c.edx);  // 00427786 mov [esp+0x20], edx
    CallAt(c, 0x0011DD20, 0x0042778F);  // 0042778A call 0x0011DD20
    c.xmm[0] = X86Xmm{};  // 0042778F xorps xmm0, xmm0
    c.esi = R32(c.esp + 0x44u);  // 00427792 mov esi, [esp+0x44]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00427796 movss [esp+0x0C], xmm0
    c.eax = R32(c.esp + 0xCu);  // 0042779C mov eax, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004277A0 movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 004277A6 mov ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.eax);  // 004277AA mov [esp+0x28], eax
    c.eax = R32(c.esp + 0x18u);  // 004277AE mov eax, [esp+0x18]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004277B2 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 004277B8 mov edx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ecx);  // 004277BC mov [esp+0x2C], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 004277C0 mov ecx, [esp+0x1C]
    W32(c.esi, c.eax);  // 004277C4 mov [esi], eax
    W32(c.esp + 0x30u, c.edx);  // 004277C6 mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x20u);  // 004277CA mov edx, [esp+0x20]
    c.eax = c.esp + 0x24u;  // 004277CE lea eax, [esp+0x24]
    W32(c.esi + 0x4u, c.ecx);  // 004277D2 mov [esi+0x04], ecx
    Push(c, c.eax);  // 004277D5 push eax
    c.ecx = c.esi + 0xCu;  // 004277D6 lea ecx, [esi+0x0C]
    W32(c.esi + 0x8u, c.edx);  // 004277D9 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x004277E1);  // 004277DC call 0x0011D5E0
    c.edx = R32(c.esp + 0x28u);  // 004277E1 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 004277E5 mov eax, [esp+0x2C]
    c.ecx = c.esi + 0x10u;  // 004277E9 lea ecx, [esi+0x10]
    W32(c.ecx, c.edx);  // 004277EC mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 004277EE mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 004277F2 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 004277F5 mov [ecx+0x08], edx
    c.ecx = c.esp + 0x24u;  // 004277F8 lea ecx, [esp+0x24]
    W32(c.esp + 0x8u, 0x1u);  // 004277FC mov dword ptr [esp+0x08], 0x01
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00427804 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0042780D);  // 00427808 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 0042780D mov ecx, [esp+0x34]
    c.eax = c.esi;  // 00427811 mov eax, esi
    c.esi = Pop(c);  // 00427813 pop esi
    c.ebx = Pop(c);  // 00427814 pop ebx
    W32(c.fs_base, c.ecx);  // 00427815 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x38u;  // 0042781C add esp, 0x38
    return Ret(c);  // 0042781F ret
}

// BroLvl_prologue_ListCall430170 (00437BB0): (?, string a, string b; both by value) the list named by a under 0xD786B4C when a is set, else by b under 0x2D36ED4E, read into a vector (Scr_GetArgStrings); when it has entries 0x430170 called with the level object's word at +4, the word at 0x922E84 and a copy of the vector (PtrVector_Assign_PROLOGUE_45C270); the vector freed (0x2F5E10) and both strings released (0x11D640), in an SEH frame
void BroLvl_prologue_ListCall430170(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00437BB0 push 0xFFFFFFFF
    Push(c, 0x33C7ADu);  // 00437BB2 push 0x33C7AD
    c.eax = R32(c.fs_base);  // 00437BB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00437BBD push eax
    W32(c.fs_base, c.esp);  // 00437BBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00437BC5 sub esp, 0x10
    Push(c, c.ebx);  // 00437BC8 push ebx
    Push(c, c.esi);  // 00437BC9 push esi
    c.ebx = 0u;  // 00437BCA xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 00437BCC mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00437BD0 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00437BD4 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00437BD8 mov [esp+0x14], ebx
    ua = R32(c.esp + 0x2Cu); ub = c.ebx;
    c.ecx = c.esp + 0xCu;  // 00437BE0 lea ecx, [esp+0x0C]
    Push(c, c.ebx);  // 00437BE4 push ebx
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 00437BE5 mov byte ptr [esp+0x24], 0x02
    Push(c, c.ecx);  // 00437BEA push ecx
    if (ua != ub) {  // 00437BEB jz 0x00437BF8
        c.eax = 0xD786B4Cu;  // 00437BED mov eax, 0xD786B4C
        c.edx = c.esp + 0x34u;  // 00437BF2 lea edx, [esp+0x34]
        goto loc_00437C01;  // 00437BF6 jmp 0x00437C01
    }
    c.eax = 0x2D36ED4Eu;  // 00437BF8 mov eax, 0x2D36ED4E
    c.edx = c.esp + 0x38u;  // 00437BFD lea edx, [esp+0x38]
loc_00437C01:
    Push(c, c.eax);  // 00437C01 push eax
    Push(c, c.edx);  // 00437C02 push edx
    CallAt(c, 0x0011F5D0, 0x00437C08);  // 00437C03 call 0x0011F5D0
    c.eax = R32(c.esp + 0x24u);  // 00437C08 mov eax, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 00437C0C add esp, 0x10
    if (int32_t(c.eax) < int32_t(0x1u)) goto loc_00437C61;  // 00437C12 jl 0x00437C61
    c.eax = R32(0x921CBCu);  // 00437C14 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00437C1B jz 0x00437C22
        c.esi = c.eax + 0x4u;  // 00437C1D lea esi, [eax+0x04]
        goto loc_00437C24;  // 00437C20 jmp 0x00437C24
    }
    c.esi = 0u;  // 00437C22 xor esi, esi
loc_00437C24:
    c.esp = c.esp - 0xCu;  // 00437C24 sub esp, 0x0C
    c.ecx = c.esp;  // 00437C27 mov ecx, esp
    c.eax = c.esp + 0x18u;  // 00437C29 lea eax, [esp+0x18]
    W32(c.esp + 0x14u, c.esp);  // 00437C2D mov [esp+0x14], esp
    Push(c, c.eax);  // 00437C31 push eax
    W32(c.ecx, c.ebx);  // 00437C32 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00437C34 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00437C37 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00437C3F);  // 00437C3A call 0x0045C270
    Push(c, c.ecx);  // 00437C3F push ecx
    c.ecx = R32(0x922E84u);  // 00437C40 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00437C46 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00437C48 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00437C4C mov [eax], ecx
    c.edx = R32(c.esi);  // 00437C4E mov edx, [esi]
    Push(c, c.ecx);  // 00437C50 push ecx
    c.eax = c.esp;  // 00437C51 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00437C53 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00437C57 mov [eax], edx
    CallAt(c, 0x00430170, 0x00437C5E);  // 00437C59 call 0x00430170
    c.esp = c.esp + 0x14u;  // 00437C5E add esp, 0x14
loc_00437C61:
    c.eax = R32(c.esp + 0xCu);  // 00437C61 mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00437C67 mov byte ptr [esp+0x20], 0x01
    if (ua != ub) {  // 00437C6C jz 0x00437C77
        Push(c, c.eax);  // 00437C6E push eax
        CallAt(c, 0x002F5E10, 0x00437C74);  // 00437C6F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00437C74 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 00437C77 lea ecx, [esp+0x2C]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00437C7B mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00437C84);  // 00437C7F call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 00437C84 lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00437C88 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00437C95);  // 00437C90 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00437C95 mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 00437C99 pop esi
    W32(c.fs_base, c.ecx);  // 00437C9A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00437CA1 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00437CA2 add esp, 0x1C
    return Ret(c);  // 00437CA5 ret
}

// BroLvl_prologue_SetLevelTexts (0044ED20): three texts (0x7F82BC, 0x7F699C, 0x7F7DE4) set (ScriptString_SetText) in the level object's two-key string table (+0x124, HashMap_Index_PROLOGUE_464110 then StringMap_Index_PROLOGUE_461120) under 0x627BCCE with 0x1B597, 0xFC840C4 and 0xF808B693
void BroLvl_prologue_SetLevelTexts(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0044ED20 sub esp, 0x08
    Push(c, 0x7F82BCu);  // 0044ED23 push 0x7F82BC
    c.eax = c.esp + 0x4u;  // 0044ED28 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0044ED2C push eax
    c.ecx = c.esp + 0xCu;  // 0044ED2D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044ED31 push ecx
    c.ecx = R32(0x921CBCu);  // 0044ED32 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x124u;  // 0044ED38 add ecx, 0x124
    W32(c.esp + 0xCu, 0x1B597u);  // 0044ED3E mov dword ptr [esp+0x0C], 0x1B597
    W32(c.esp + 0x10u, 0x627BCCEu);  // 0044ED46 mov dword ptr [esp+0x10], 0x627BCCE
    CallAt(c, 0x00464110, 0x0044ED53);  // 0044ED4E call 0x00464110
    c.ecx = c.eax;  // 0044ED53 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044ED5A);  // 0044ED55 call 0x00461120
    c.ecx = c.eax;  // 0044ED5A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044ED61);  // 0044ED5C call 0x0011DD20
    c.ecx = R32(0x921CBCu);  // 0044ED61 mov ecx, [0x00921CBC]
    Push(c, 0x7F699Cu);  // 0044ED67 push 0x7F699C
    c.edx = c.esp + 0x8u;  // 0044ED6C lea edx, [esp+0x08]
    Push(c, c.edx);  // 0044ED70 push edx
    c.eax = c.esp + 0x8u;  // 0044ED71 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0044ED75 push eax
    c.ecx = c.ecx + 0x124u;  // 0044ED76 add ecx, 0x124
    W32(c.esp + 0x10u, 0xFC840C4u);  // 0044ED7C mov dword ptr [esp+0x10], 0xFC840C4
    W32(c.esp + 0xCu, 0x627BCCEu);  // 0044ED84 mov dword ptr [esp+0x0C], 0x627BCCE
    CallAt(c, 0x00464110, 0x0044ED91);  // 0044ED8C call 0x00464110
    c.ecx = c.eax;  // 0044ED91 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044ED98);  // 0044ED93 call 0x00461120
    c.ecx = c.eax;  // 0044ED98 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044ED9F);  // 0044ED9A call 0x0011DD20
    Push(c, 0x7F7DE4u);  // 0044ED9F push 0x7F7DE4
    c.ecx = c.esp + 0x8u;  // 0044EDA4 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0044EDA8 push ecx
    c.ecx = R32(0x921CBCu);  // 0044EDA9 mov ecx, [0x00921CBC]
    c.edx = c.esp + 0x8u;  // 0044EDAF lea edx, [esp+0x08]
    Push(c, c.edx);  // 0044EDB3 push edx
    c.ecx = c.ecx + 0x124u;  // 0044EDB4 add ecx, 0x124
    W32(c.esp + 0x10u, 0xF808B693u);  // 0044EDBA mov dword ptr [esp+0x10], 0xF808B693
    W32(c.esp + 0xCu, 0x627BCCEu);  // 0044EDC2 mov dword ptr [esp+0x0C], 0x627BCCE
    CallAt(c, 0x00464110, 0x0044EDCF);  // 0044EDCA call 0x00464110
    c.ecx = c.eax;  // 0044EDCF mov ecx, eax
    CallAt(c, 0x00461120, 0x0044EDD6);  // 0044EDD1 call 0x00461120
    c.ecx = c.eax;  // 0044EDD6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044EDDD);  // 0044EDD8 call 0x0011DD20
    c.esp = c.esp + 0x8u;  // 0044EDDD add esp, 0x08
    return Ret(c);  // 0044EDE0 ret
}

// BroLvl_prologue_InitLevelTables (0044F4B0): in the level object's tables at +0x19C and +0x1D8 (HashMap_Index_PROLOGUE_4641E0), the entry 0x6A6DE2F of 0x8D39895A made when missing (0x45E6D0, 0x4608A0) and its value set to the word at 0x8C59EC and 0x8C5AA0; then the text at 0x7F8558 set in the string table (+0x124) under 0x8D39895A with 0x452B8E59
void BroLvl_prologue_InitLevelTables(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0044F4B0 sub esp, 0x10
    c.ecx = R32(0x921CBCu);  // 0044F4B3 mov ecx, [0x00921CBC]
    Push(c, c.esi);  // 0044F4B9 push esi
    Push(c, c.edi);  // 0044F4BA push edi
    c.eax = c.esp + 0x8u;  // 0044F4BB lea eax, [esp+0x08]
    c.edi = 0x6A6DE2Fu;  // 0044F4BF mov edi, 0x6A6DE2F
    Push(c, c.eax);  // 0044F4C4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0044F4C5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 0044F4CB mov [esp+0x14], edi
    W32(c.esp + 0xCu, 0x8D39895Au);  // 0044F4CF mov dword ptr [esp+0x0C], 0x8D39895A
    CallAt(c, 0x004641E0, 0x0044F4DC);  // 0044F4D7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0044F4DC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0044F4E0 push ecx
    c.esi = c.eax;  // 0044F4E1 mov esi, eax
    c.edx = c.esp + 0xCu;  // 0044F4E3 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0044F4E7 push edx
    c.ecx = c.esi;  // 0044F4E8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0044F4EF);  // 0044F4EA call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 0044F4EF mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0044F4F6 jnz 0x0044F517
        c.eax = c.esp + 0x10u;  // 0044F4F8 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0044F4FC push eax
        c.ecx = c.esp + 0xCu;  // 0044F4FD lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0044F501 push ecx
        c.ecx = c.esi;  // 0044F502 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 0044F504 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 0044F508 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x0044F515);  // 0044F510 call 0x004608A0
        c.eax = R32(c.eax);  // 0044F515 mov eax, [eax]
    }
    c.edx = R32(0x8C59ECu);  // 0044F517 mov edx, [0x008C59EC]
    W32(c.eax + 0xCu, c.edx);  // 0044F51D mov [eax+0x0C], edx
    c.ecx = R32(0x921CBCu);  // 0044F520 mov ecx, [0x00921CBC]
    c.eax = c.esp + 0x10u;  // 0044F526 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0044F52A push eax
    c.ecx = c.ecx + 0x1D8u;  // 0044F52B add ecx, 0x1D8
    W32(c.esp + 0xCu, c.edi);  // 0044F531 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x8D39895Au);  // 0044F535 mov dword ptr [esp+0x14], 0x8D39895A
    CallAt(c, 0x004641E0, 0x0044F542);  // 0044F53D call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 0044F542 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0044F546 push ecx
    c.esi = c.eax;  // 0044F547 mov esi, eax
    c.edx = c.esp + 0x14u;  // 0044F549 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0044F54D push edx
    c.ecx = c.esi;  // 0044F54E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0044F555);  // 0044F550 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0044F555 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0044F55C jnz 0x0044F57D
        c.eax = c.esp + 0x10u;  // 0044F55E lea eax, [esp+0x10]
        Push(c, c.eax);  // 0044F562 push eax
        c.ecx = c.esp + 0xCu;  // 0044F563 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0044F567 push ecx
        c.ecx = c.esi;  // 0044F568 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 0044F56A mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 0044F56E mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x0044F57B);  // 0044F576 call 0x004608A0
        c.eax = R32(c.eax);  // 0044F57B mov eax, [eax]
    }
    c.edx = R32(0x8C5AA0u);  // 0044F57D mov edx, [0x008C5AA0]
    W32(c.eax + 0xCu, c.edx);  // 0044F583 mov [eax+0x0C], edx
    Push(c, 0x7F8558u);  // 0044F586 push 0x7F8558
    c.eax = c.esp + 0x14u;  // 0044F58B lea eax, [esp+0x14]
    Push(c, c.eax);  // 0044F58F push eax
    c.ecx = c.esp + 0x10u;  // 0044F590 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0044F594 push ecx
    c.ecx = R32(0x921CBCu);  // 0044F595 mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x124u;  // 0044F59B add ecx, 0x124
    W32(c.esp + 0x1Cu, 0x452B8E59u);  // 0044F5A1 mov dword ptr [esp+0x1C], 0x452B8E59
    W32(c.esp + 0x14u, 0x8D39895Au);  // 0044F5A9 mov dword ptr [esp+0x14], 0x8D39895A
    CallAt(c, 0x00464110, 0x0044F5B6);  // 0044F5B1 call 0x00464110
    c.ecx = c.eax;  // 0044F5B6 mov ecx, eax
    CallAt(c, 0x00461120, 0x0044F5BD);  // 0044F5B8 call 0x00461120
    c.ecx = c.eax;  // 0044F5BD mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0044F5C4);  // 0044F5BF call 0x0011DD20
    c.edi = Pop(c);  // 0044F5C4 pop edi
    c.esi = Pop(c);  // 0044F5C5 pop esi
    c.esp = c.esp + 0x10u;  // 0044F5C6 add esp, 0x10
    return Ret(c);  // 0044F5C9 ret
}

// BroLvl_prologue_InitLevelEntArrays (0044F5D0): in the level object's entity array table (+0x744, HashMap_Index_PROLOGUE_464380 then EntArrayMap_Index_PROLOGUE), the arrays under 0x846E3BD9 with 0xA5C25861 and 0xA5C25862 given one entry when empty (0x45D480) and their first word set to the words at 0x8C5A04 and 0x8C5A10
void BroLvl_prologue_InitLevelEntArrays(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0044F5D0 sub esp, 0x08
    Push(c, c.esi);  // 0044F5D3 push esi
    c.eax = c.esp + 0x4u;  // 0044F5D4 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0044F5D8 push eax
    c.ecx = c.esp + 0xCu;  // 0044F5D9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0044F5DD push ecx
    c.ecx = R32(0x921CBCu);  // 0044F5DE mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x744u;  // 0044F5E4 add ecx, 0x744
    W32(c.esp + 0xCu, 0x846E3BD9u);  // 0044F5EA mov dword ptr [esp+0x0C], 0x846E3BD9
    W32(c.esp + 0x10u, 0xA5C25861u);  // 0044F5F2 mov dword ptr [esp+0x10], 0xA5C25861
    CallAt(c, 0x00464380, 0x0044F5FF);  // 0044F5FA call 0x00464380
    c.ecx = c.eax;  // 0044F5FF mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044F606);  // 0044F601 call 0x004612F0
    c.esi = c.eax;  // 0044F606 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0044F608 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0044F60D jnbe 0x0044F61A
        Push(c, 0x4u);  // 0044F60F push 0x04
        Push(c, 0x1u);  // 0044F611 push 0x01
        c.ecx = c.esi;  // 0044F613 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0044F61A);  // 0044F615 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 0044F61A mov esi, [esi]
    c.edx = R32(0x8C5A04u);  // 0044F61C mov edx, [0x008C5A04]
    c.eax = c.esp + 0x8u;  // 0044F622 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0044F626 push eax
    c.ecx = c.esp + 0x8u;  // 0044F627 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0044F62B push ecx
    W32(c.esi, c.edx);  // 0044F62C mov [esi], edx
    c.ecx = R32(0x921CBCu);  // 0044F62E mov ecx, [0x00921CBC]
    c.ecx = c.ecx + 0x744u;  // 0044F634 add ecx, 0x744
    W32(c.esp + 0x10u, 0x846E3BD9u);  // 0044F63A mov dword ptr [esp+0x10], 0x846E3BD9
    W32(c.esp + 0xCu, 0xA5C25862u);  // 0044F642 mov dword ptr [esp+0x0C], 0xA5C25862
    CallAt(c, 0x00464380, 0x0044F64F);  // 0044F64A call 0x00464380
    c.ecx = c.eax;  // 0044F64F mov ecx, eax
    CallAt(c, 0x004612F0, 0x0044F656);  // 0044F651 call 0x004612F0
    c.esi = c.eax;  // 0044F656 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0044F658 mov eax, [esi+0x08]
    if (int32_t(c.eax) != 0) {  // 0044F65D jbe 0x0044F66E
        c.esi = R32(c.esi);  // 0044F65F mov esi, [esi]
        c.edx = R32(0x8C5A10u);  // 0044F661 mov edx, [0x008C5A10]
        W32(c.esi, c.edx);  // 0044F667 mov [esi], edx
        c.esi = Pop(c);  // 0044F669 pop esi
        c.esp = c.esp + 0x8u;  // 0044F66A add esp, 0x08
        return Ret(c);  // 0044F66D ret
    }
    Push(c, 0x4u);  // 0044F66E push 0x04
    Push(c, 0x1u);  // 0044F670 push 0x01
    c.ecx = c.esi;  // 0044F672 mov ecx, esi
    CallAt(c, 0x0045D480, 0x0044F679);  // 0044F674 call 0x0045D480
    c.esi = R32(c.esi);  // 0044F679 mov esi, [esi]
    c.eax = R32(0x8C5A10u);  // 0044F67B mov eax, [0x008C5A10]
    W32(c.esi, c.eax);  // 0044F680 mov [esi], eax
    c.esi = Pop(c);  // 0044F682 pop esi
    c.esp = c.esp + 0x8u;  // 0044F683 add esp, 0x08
    return Ret(c);  // 0044F686 ret
}

// AeThreadFunctor7_ent_ent_hash_str_ent_ent_b_PROLOGUE_Ctor (004592D0): (ecx functor, body, ent*, ent*, hash*, str*, ent*, ent*, b*; ret 0x20) vtable 0x7F4A94, body at +4, the words at +8, +0xC and +0x10, the string copied to +0x14 (0x11D5E0), the words at +0x18 and +0x1C and the byte at +0x20, in an SEH frame; returns the functor
void AeThreadFunctor7_ent_ent_hash_str_ent_ent_b_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004592D0 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 004592D2 push 0x33E018
    c.eax = R32(c.fs_base);  // 004592D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004592DD push eax
    W32(c.fs_base, c.esp);  // 004592DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004592E5 push ecx
    Push(c, c.esi);  // 004592E6 push esi
    c.esi = c.ecx;  // 004592E7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004592E9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004592ED mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004592F1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 004592F5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004592F8 mov eax, [esp+0x20]
    W32(c.esi, 0x7F4A94u);  // 004592FC mov dword ptr [esi], 0x7F4A94
    c.edx = R32(c.ecx);  // 00459302 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 00459304 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 00459307 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 00459309 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0045930D mov [esi+0x0C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00459310 mov ecx, [esp+0x28]
    c.eax = R32(c.edx);  // 00459314 mov eax, [edx]
    Push(c, c.ecx);  // 00459316 push ecx
    c.ecx = c.esi + 0x14u;  // 00459317 lea ecx, [esi+0x14]
    W32(c.esp + 0x14u, 0x0u);  // 0045931A mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x10u, c.eax);  // 00459322 mov [esi+0x10], eax
    CallAt(c, 0x0011D5E0, 0x0045932A);  // 00459325 call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 0045932A mov edx, [esp+0x2C]
    c.eax = R32(c.edx);  // 0045932E mov eax, [edx]
    c.ecx = R32(c.esp + 0x30u);  // 00459330 mov ecx, [esp+0x30]
    W32(c.esi + 0x18u, c.eax);  // 00459334 mov [esi+0x18], eax
    c.edx = R32(c.ecx);  // 00459337 mov edx, [ecx]
    c.eax = R32(c.esp + 0x34u);  // 00459339 mov eax, [esp+0x34]
    W32(c.esi + 0x1Cu, c.edx);  // 0045933D mov [esi+0x1C], edx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00459340 mov cl, byte ptr [eax]
    W8(c.esi + 0x20u, uint8_t((c.ecx & 0xFF)));  // 00459342 mov byte ptr [esi+0x20], cl
    c.ecx = R32(c.esp + 0x8u);  // 00459345 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00459349 mov eax, esi
    c.esi = Pop(c);  // 0045934B pop esi
    W32(c.fs_base, c.ecx);  // 0045934C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00459353 add esp, 0x10
    return Ret(c, 0x20);  // 00459356 ret 0x20
}

// AeThreadFunctor6_ent_str_str_i_str_str_PROLOGUE_Ctor (00459680): (ecx functor, body, ent*, str*, str*, i*, str*, str*; ret 0x1C) vtable 0x7F4B30, body at +4, the entity at +8, the strings copied to +0xC, +0x10, +0x18 and +0x1C (0x11D5E0) and the word at +0x14, in an SEH frame; returns the functor
void AeThreadFunctor6_ent_str_str_i_str_str_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00459680 push 0xFFFFFFFF
    Push(c, 0x33DDF9u);  // 00459682 push 0x33DDF9
    c.eax = R32(c.fs_base);  // 00459687 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045968D push eax
    W32(c.fs_base, c.esp);  // 0045968E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00459695 push ecx
    Push(c, c.esi);  // 00459696 push esi
    c.esi = c.ecx;  // 00459697 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00459699 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0045969D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004596A1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 004596A5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004596A8 mov eax, [esp+0x20]
    W32(c.esi, 0x7F4B30u);  // 004596AC mov dword ptr [esi], 0x7F4B30
    c.edx = R32(c.ecx);  // 004596B2 mov edx, [ecx]
    Push(c, c.eax);  // 004596B4 push eax
    c.ecx = c.esi + 0xCu;  // 004596B5 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 004596B8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 004596C0 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x004596C8);  // 004596C3 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 004596C8 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 004596CC push ecx
    c.ecx = c.esi + 0x10u;  // 004596CD lea ecx, [esi+0x10]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 004596D0 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x004596DA);  // 004596D5 call 0x0011D5E0
    c.edx = R32(c.esp + 0x28u);  // 004596DA mov edx, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 004596DE mov ecx, [esp+0x2C]
    c.eax = R32(c.edx);  // 004596E2 mov eax, [edx]
    Push(c, c.ecx);  // 004596E4 push ecx
    c.ecx = c.esi + 0x18u;  // 004596E5 lea ecx, [esi+0x18]
    W8(c.esp + 0x14u, uint8_t(0x2u));  // 004596E8 mov byte ptr [esp+0x14], 0x02
    W32(c.esi + 0x14u, c.eax);  // 004596ED mov [esi+0x14], eax
    CallAt(c, 0x0011D5E0, 0x004596F5);  // 004596F0 call 0x0011D5E0
    c.edx = R32(c.esp + 0x30u);  // 004596F5 mov edx, [esp+0x30]
    Push(c, c.edx);  // 004596F9 push edx
    c.ecx = c.esi + 0x1Cu;  // 004596FA lea ecx, [esi+0x1C]
    W8(c.esp + 0x14u, uint8_t(0x3u));  // 004596FD mov byte ptr [esp+0x14], 0x03
    CallAt(c, 0x0011D5E0, 0x00459707);  // 00459702 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 00459707 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0045970B mov eax, esi
    c.esi = Pop(c);  // 0045970D pop esi
    W32(c.fs_base, c.ecx);  // 0045970E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00459715 add esp, 0x10
    return Ret(c, 0x1C);  // 00459718 ret 0x1C
}

// AeThreadFunctor6_ent_ent_vec_vec_vec_vec_PROLOGUE_Ctor (00459F60): (ecx functor, body, ent*, ent*, vec*, vec*, vec*, vec*; ret 0x1C) vtable 0x7F4C50, body at +4, the words at +8 and +0xC and the four vectors at +0x10, +0x1C, +0x28 and +0x34; returns the functor
void AeThreadFunctor6_ent_ent_vec_vec_vec_vec_PROLOGUE_Ctor(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 00459F60 mov edx, [esp+0x08]
    c.eax = c.ecx;  // 00459F64 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 00459F66 mov ecx, [esp+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 00459F6A mov [eax+0x04], ecx
    W32(c.eax, 0x7F4C50u);  // 00459F6D mov dword ptr [eax], 0x7F4C50
    c.ecx = R32(c.edx);  // 00459F73 mov ecx, [edx]
    c.edx = R32(c.esp + 0xCu);  // 00459F75 mov edx, [esp+0x0C]
    W32(c.eax + 0x8u, c.ecx);  // 00459F79 mov [eax+0x08], ecx
    c.ecx = R32(c.edx);  // 00459F7C mov ecx, [edx]
    W32(c.eax + 0xCu, c.ecx);  // 00459F7E mov [eax+0x0C], ecx
    c.ecx = R32(c.esp + 0x10u);  // 00459F81 mov ecx, [esp+0x10]
    Push(c, c.esi);  // 00459F85 push esi
    c.esi = R32(c.ecx);  // 00459F86 mov esi, [ecx]
    c.edx = c.eax + 0x10u;  // 00459F88 lea edx, [eax+0x10]
    W32(c.edx, c.esi);  // 00459F8B mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00459F8D mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00459F90 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00459F93 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00459F96 mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x18u);  // 00459F99 mov ecx, [esp+0x18]
    c.esi = R32(c.ecx);  // 00459F9D mov esi, [ecx]
    c.edx = c.eax + 0x1Cu;  // 00459F9F lea edx, [eax+0x1C]
    W32(c.edx, c.esi);  // 00459FA2 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00459FA4 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00459FA7 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00459FAA mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00459FAD mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00459FB0 mov ecx, [esp+0x1C]
    c.esi = R32(c.ecx);  // 00459FB4 mov esi, [ecx]
    c.edx = c.eax + 0x28u;  // 00459FB6 lea edx, [eax+0x28]
    W32(c.edx, c.esi);  // 00459FB9 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00459FBB mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00459FBE mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00459FC1 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00459FC4 mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x20u);  // 00459FC7 mov ecx, [esp+0x20]
    c.esi = R32(c.ecx);  // 00459FCB mov esi, [ecx]
    c.edx = c.eax + 0x34u;  // 00459FCD lea edx, [eax+0x34]
    W32(c.edx, c.esi);  // 00459FD0 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00459FD2 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00459FD5 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00459FD8 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00459FDB mov [edx+0x08], ecx
    c.esi = Pop(c);  // 00459FDE pop esi
    return Ret(c, 0x1C);  // 00459FDF ret 0x1C
}

// EntArrayMap_Index_PROLOGUE (004612F0): (ecx map, key*; ret 4) operator[] of a key-to-entity-array map: the key looked up (0x45E6D0); when the node found is the end (+8), a pair of the key and an empty array (copied with PtrVector_Assign_PROLOGUE_45D530) inserted (0x460AF0) and the temporaries' data freed (0x2F5E10); returns the address of the node's value (node+0xC)
void EntArrayMap_Index_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004612F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004612F6 push 0xFFFFFFFF
    Push(c, 0x33E8B0u);  // 004612F8 push 0x33E8B0
    Push(c, c.eax);  // 004612FD push eax
    W32(c.fs_base, c.esp);  // 004612FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00461305 sub esp, 0x24
    Push(c, c.esi);  // 00461308 push esi
    Push(c, c.edi);  // 00461309 push edi
    c.edi = R32(c.esp + 0x3Cu);  // 0046130A mov edi, [esp+0x3C]
    Push(c, c.edi);  // 0046130E push edi
    c.eax = c.esp + 0x40u;  // 0046130F lea eax, [esp+0x40]
    Push(c, c.eax);  // 00461313 push eax
    c.esi = c.ecx;  // 00461314 mov esi, ecx
    CallAt(c, 0x0045E6D0, 0x0046131B);  // 00461316 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 0046131B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x3Cu);  // 0046131E mov ecx, [esp+0x3C]
    if (c.ecx == c.eax) {  // 00461324 jnz 0x0046139D
        Push(c, c.ebx);  // 00461326 push ebx
        c.ebx = 0u;  // 00461327 xor ebx, ebx
        W32(c.esp + 0x14u, c.ebx);  // 00461329 mov [esp+0x14], ebx
        W32(c.esp + 0x18u, c.ebx);  // 0046132D mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebx);  // 00461331 mov [esp+0x1C], ebx
        c.ecx = R32(c.edi);  // 00461335 mov ecx, [edi]
        c.edx = c.esp + 0x14u;  // 00461337 lea edx, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 0046133B mov [esp+0x20], ecx
        Push(c, c.edx);  // 0046133F push edx
        c.ecx = c.esp + 0x28u;  // 00461340 lea ecx, [esp+0x28]
        W32(c.esp + 0x3Cu, c.ebx);  // 00461344 mov [esp+0x3C], ebx
        W32(c.esp + 0x28u, c.ebx);  // 00461348 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 0046134C mov [esp+0x2C], ebx
        W32(c.esp + 0x30u, c.ebx);  // 00461350 mov [esp+0x30], ebx
        CallAt(c, 0x0045D530, 0x00461359);  // 00461354 call 0x0045D530
        c.eax = c.esp + 0x20u;  // 00461359 lea eax, [esp+0x20]
        Push(c, c.eax);  // 0046135D push eax
        c.ecx = c.esp + 0x10u;  // 0046135E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00461362 push ecx
        c.ecx = c.esi;  // 00461363 mov ecx, esi
        W8(c.esp + 0x40u, uint8_t(0x1u));  // 00461365 mov byte ptr [esp+0x40], 0x01
        CallAt(c, 0x00460AF0, 0x0046136F);  // 0046136A call 0x00460AF0
        c.esi = R32(c.eax);  // 0046136F mov esi, [eax]
        c.eax = R32(c.esp + 0x24u);  // 00461371 mov eax, [esp+0x24]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00461375 mov byte ptr [esp+0x38], bl
        ua = c.eax; ub = c.ebx;
        c.ebx = Pop(c);  // 0046137B pop ebx
        if (ua != ub) {  // 0046137C jz 0x00461387
            Push(c, c.eax);  // 0046137E push eax
            CallAt(c, 0x002F5E10, 0x00461384);  // 0046137F call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 00461384 add esp, 0x04
        }
        c.edi = Pop(c);  // 00461387 pop edi
        c.eax = c.esi + 0xCu;  // 00461388 lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 0046138B pop esi
        c.ecx = R32(c.esp + 0x24u);  // 0046138C mov ecx, [esp+0x24]
        W32(c.fs_base, c.ecx);  // 00461390 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x30u;  // 00461397 add esp, 0x30
        return Ret(c, 0x4);  // 0046139A ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 0046139D lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x2Cu);  // 004613A0 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 004613A4 pop edi
    c.esi = Pop(c);  // 004613A5 pop esi
    W32(c.fs_base, c.ecx);  // 004613A6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 004613AD add esp, 0x30
    return Ret(c, 0x4);  // 004613B0 ret 0x04
}

// BroLvl_prologue_LevelObject_Ctor (00466240): (ecx object) the base built (0x465BD0), vtable 0x7F8B08, the fields from +0x840 to +0x8C4 set to zeros and the defaults at 0x922EB4, 0x922EC0 and 0x922ED0, and the hash map at +0x898 built (HashMap_Ctor_PROLOGUE_3), in an SEH frame; returns the object
void BroLvl_prologue_LevelObject_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00466240 push 0xFFFFFFFF
    Push(c, 0x33F1C4u);  // 00466242 push 0x33F1C4
    c.eax = R32(c.fs_base);  // 00466247 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046624D push eax
    W32(c.fs_base, c.esp);  // 0046624E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00466255 sub esp, 0x08
    Push(c, c.esi);  // 00466258 push esi
    c.esi = c.ecx;  // 00466259 mov esi, ecx
    W32(c.esp + 0x8u, c.esi);  // 0046625B mov [esp+0x08], esi
    CallAt(c, 0x00465BD0, 0x00466264);  // 0046625F call 0x00465BD0
    W32(c.esi, 0x7F8B08u);  // 00466264 mov dword ptr [esi], 0x7F8B08
    c.eax = 0u;  // 0046626A xor eax, eax
    W32(c.esi + 0x840u, c.eax);  // 0046626C mov [esi+0x840], eax
    c.ecx = R32(0x922EB4u);  // 00466272 mov ecx, [0x00922EB4]
    W32(c.esi + 0x844u, c.ecx);  // 00466278 mov [esi+0x844], ecx
    W32(c.esi + 0x848u, c.eax);  // 0046627E mov [esi+0x848], eax
    c.edx = R32(0x922EC0u);  // 00466284 mov edx, [0x00922EC0]
    W32(c.esi + 0x84Cu, c.edx);  // 0046628A mov [esi+0x84C], edx
    W32(c.esi + 0x850u, c.eax);  // 00466290 mov [esi+0x850], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00466296 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x858u, uint8_t((c.ecx & 0xFF)));  // 0046629C mov byte ptr [esi+0x858], cl
    W32(c.esi + 0x85Cu, c.eax);  // 004662A2 mov [esi+0x85C], eax
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004662A8 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x860u, uint8_t((c.edx & 0xFF)));  // 004662AE mov byte ptr [esi+0x860], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004662B4 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x868u, uint8_t((c.ecx & 0xFF)));  // 004662BA mov byte ptr [esi+0x868], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004662C0 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x869u, uint8_t((c.edx & 0xFF)));  // 004662C6 mov byte ptr [esi+0x869], dl
    c.ecx = R32(0x922EC0u);  // 004662CC mov ecx, [0x00922EC0]
    W32(c.esi + 0x86Cu, c.ecx);  // 004662D2 mov [esi+0x86C], ecx
    c.edx = R32(0x922EC0u);  // 004662D8 mov edx, [0x00922EC0]
    W32(c.esi + 0x870u, c.edx);  // 004662DE mov [esi+0x870], edx
    W32(c.esp + 0x14u, c.eax);  // 004662E4 mov [esp+0x14], eax
    W32(c.esi + 0x874u, c.eax);  // 004662E8 mov [esi+0x874], eax
    W32(c.esi + 0x878u, c.eax);  // 004662EE mov [esi+0x878], eax
    W32(c.esi + 0x87Cu, c.eax);  // 004662F4 mov [esi+0x87C], eax
    W32(c.esi + 0x880u, c.eax);  // 004662FA mov [esi+0x880], eax
    W32(c.esi + 0x884u, c.eax);  // 00466300 mov [esi+0x884], eax
    W32(c.esi + 0x888u, c.eax);  // 00466306 mov [esi+0x888], eax
    c.ecx = c.esp + 0x7u;  // 0046630C lea ecx, [esp+0x07]
    W32(c.esi + 0x88Cu, c.eax);  // 00466310 mov [esi+0x88C], eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00466316 mov al, byte ptr [0x00922ED0]
    Push(c, c.ecx);  // 0046631B push ecx
    c.edx = c.esp + 0xBu;  // 0046631C lea edx, [esp+0x0B]
    Push(c, c.edx);  // 00466320 push edx
    c.ecx = c.esi + 0x898u;  // 00466321 lea ecx, [esi+0x898]
    W8(c.esp + 0x1Cu, uint8_t(0x2u));  // 00466327 mov byte ptr [esp+0x1C], 0x02
    W8(c.esi + 0x890u, uint8_t((c.eax & 0xFF)));  // 0046632C mov byte ptr [esi+0x890], al
    CallAt(c, 0x0045F9B0, 0x00466337);  // 00466332 call 0x0045F9B0
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00466337 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x8C0u, uint8_t((c.eax & 0xFF)));  // 0046633C mov byte ptr [esi+0x8C0], al
    c.ecx = R32(0x922EC0u);  // 00466342 mov ecx, [0x00922EC0]
    W32(c.esi + 0x8C4u, c.ecx);  // 00466348 mov [esi+0x8C4], ecx
    c.ecx = R32(c.esp + 0xCu);  // 0046634E mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00466352 mov eax, esi
    c.esi = Pop(c);  // 00466354 pop esi
    W32(c.fs_base, c.ecx);  // 00466355 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0046635C add esp, 0x14
    return Ret(c);  // 0046635F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041B800) { decomp::BroLvl_prologue_AnimCallByType(ctx); }
DECOMP_FUNC(0041B8A0) { decomp::BroLvl_prologue_LevelApi_AnimLookup(ctx); }
DECOMP_FUNC(004275F0) { decomp::BroLvl_prologue_MakeRecord7F5EE8(ctx); }
DECOMP_FUNC(00427710) { decomp::BroLvl_prologue_MakeRecord7F5F04(ctx); }
DECOMP_FUNC(00437BB0) { decomp::BroLvl_prologue_ListCall430170(ctx); }
DECOMP_FUNC(0044ED20) { decomp::BroLvl_prologue_SetLevelTexts(ctx); }
DECOMP_FUNC(0044F4B0) { decomp::BroLvl_prologue_InitLevelTables(ctx); }
DECOMP_FUNC(0044F5D0) { decomp::BroLvl_prologue_InitLevelEntArrays(ctx); }
DECOMP_FUNC(004592D0) { decomp::AeThreadFunctor7_ent_ent_hash_str_ent_ent_b_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(00459680) { decomp::AeThreadFunctor6_ent_str_str_i_str_str_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(00459F60) { decomp::AeThreadFunctor6_ent_ent_vec_vec_vec_vec_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(004612F0) { decomp::EntArrayMap_Index_PROLOGUE(ctx); }
DECOMP_FUNC(00466240) { decomp::BroLvl_prologue_LevelObject_Ctor(ctx); }
