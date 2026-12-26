// script / DRAGEETH mission section, agent 1 round 69: drageeth level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_drageeth_ExploderGroup (00796D00): calls BroScr_Exploder, DynArray_Resize, ScrField_hce29c482, BroLvl_prologue_DynArray_At_Resize, Scr_Free; the script interface's 0x922564, 0x922BA0, 0x922B20, 0x9224C0; a loop; an SEH frame
void BroLvl_drageeth_ExploderGroup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00796D00 push 0xFFFFFFFF
    Push(c, 0x36A442u);  // 00796D02 push 0x36A442
    c.eax = R32(c.fs_base);  // 00796D07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00796D0D push eax
    W32(c.fs_base, c.esp);  // 00796D0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00796D15 sub esp, 0x38
    Push(c, c.ebx);  // 00796D18 push ebx
    Push(c, c.ebp);  // 00796D19 push ebp
    Push(c, c.esi);  // 00796D1A push esi
    Push(c, c.edi);  // 00796D1B push edi
    c.eax = R32(0x9220D8u);  // 00796D1C mov eax, [0x009220D8]
    c.ebx = 0u;  // 00796D21 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x50u, c.ebx);  // 00796D25 mov [esp+0x50], ebx
    if (ua != ub) {  // 00796D29 jz 0x00796D30
        c.ecx = c.eax + 0x4u;  // 00796D2B lea ecx, [eax+0x04]
        goto loc_00796D32;  // 00796D2E jmp 0x00796D32
    }
    c.ecx = 0u;  // 00796D30 xor ecx, ecx
loc_00796D32:
    Push(c, c.ecx);  // 00796D32 push ecx
    c.eax = c.esp;  // 00796D33 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00796D35 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00796D39 push ecx
    W32(c.eax, 0x1Fu);  // 00796D3A mov dword ptr [eax], 0x1F
    c.ecx = R32(c.ecx);  // 00796D40 mov ecx, [ecx]
    c.eax = c.esp;  // 00796D42 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00796D44 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00796D48 mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x00796D4F);  // 00796D4A call 0x001A9BF0
    c.edx = R32(c.esp + 0x6Cu);  // 00796D4F mov edx, [esp+0x6C]
    c.eax = 0u;  // 00796D53 xor eax, eax
    c.esp = c.esp + 0x8u;  // 00796D55 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00796D5A setnle al
    if (c.eax == c.ebx) goto loc_0079709F;  // 00796D5F jz 0x0079709F
    c.esi = 0x1u;  // 00796D65 mov esi, 0x01
    c.ebx = c.ebx;  // 00796D6A lea ebx, [ebx]
loc_00796D70:
    c.eax = R32(c.esp + 0x60u);  // 00796D70 mov eax, [esp+0x60]
    c.ebp = c.esi - 0x1u;  // 00796D74 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 00796D79 mov dword ptr [esp+0x10], 0x00
    if (ua < ub) {  // 00796D81 jnb 0x00796D8C
        c.edx = R32(c.esp + 0x58u);  // 00796D83 mov edx, [esp+0x58]
        c.edi = c.ebx + c.edx * 1;  // 00796D87 lea edi, [ebx+edx*1]
        goto loc_00796DA1;  // 00796D8A jmp 0x00796DA1
    }
    c.eax = c.esi + 0x3u;  // 00796D8C lea eax, [esi+0x03]
    Push(c, c.eax);  // 00796D8F push eax
    Push(c, c.esi);  // 00796D90 push esi
    c.ecx = c.esp + 0x60u;  // 00796D91 lea ecx, [esp+0x60]
    CallAt(c, 0x00015A90, 0x00796D9A);  // 00796D95 call 0x00015A90
    c.ecx = R32(c.esp + 0x58u);  // 00796D9A mov ecx, [esp+0x58]
    c.edi = c.ebx + c.ecx * 1;  // 00796D9E lea edi, [ebx+ecx*1]
loc_00796DA1:
    Push(c, c.ecx);  // 00796DA1 push ecx
    c.eax = c.edi;  // 00796DA2 mov eax, edi
    c.edx = R32(c.eax);  // 00796DA4 mov edx, [eax]
    c.ecx = c.esp;  // 00796DA6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00796DA8 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 00796DAC mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00796DB3);  // 00796DAE call 0x0018F890
    c.ecx = R32(c.eax);  // 00796DB3 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00796DB5 add esp, 0x04
    if (c.ecx == 0x1u) {  // 00796DBB jnz 0x00796DC7
        c.eax = R32(0x8CC9D0u);  // 00796DBD mov eax, [0x008CC9D0]
        goto loc_00796F8A;  // 00796DC2 jmp 0x00796F8A
    }
    if (c.ebp >= R32(c.esp + 0x60u)) {  // 00796DCB jb 0x00796DE2
        c.ecx = c.esi + 0x3u;  // 00796DCD lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00796DD0 push ecx
        Push(c, c.esi);  // 00796DD1 push esi
        c.ecx = c.esp + 0x60u;  // 00796DD2 lea ecx, [esp+0x60]
        CallAt(c, 0x00015A90, 0x00796DDB);  // 00796DD6 call 0x00015A90
        c.edx = R32(c.esp + 0x58u);  // 00796DDB mov edx, [esp+0x58]
        c.edi = c.ebx + c.edx * 1;  // 00796DDF lea edi, [ebx+edx*1]
    }
    Push(c, c.ecx);  // 00796DE2 push ecx
    c.eax = c.edi;  // 00796DE3 mov eax, edi
    c.eax = R32(c.eax);  // 00796DE5 mov eax, [eax]
    c.ecx = c.esp;  // 00796DE7 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00796DE9 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 00796DED mov [ecx], eax
    CallAt(c, 0x0018F890, 0x00796DF4);  // 00796DEF call 0x0018F890
    c.ecx = R32(c.eax);  // 00796DF4 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00796DF6 add esp, 0x04
    if (c.ecx == 0x2u) {  // 00796DFC jnz 0x00796E0D
        c.ecx = R32(0x8CC9DCu);  // 00796DFE mov ecx, [0x008CC9DC]
        W32(c.esp + 0x10u, c.ecx);  // 00796E04 mov [esp+0x10], ecx
        goto loc_00796F8E;  // 00796E08 jmp 0x00796F8E
    }
    if (c.ebp >= R32(c.esp + 0x60u)) {  // 00796E11 jb 0x00796E28
        c.edx = c.esi + 0x3u;  // 00796E13 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00796E16 push edx
        Push(c, c.esi);  // 00796E17 push esi
        c.ecx = c.esp + 0x60u;  // 00796E18 lea ecx, [esp+0x60]
        CallAt(c, 0x00015A90, 0x00796E21);  // 00796E1C call 0x00015A90
        c.eax = R32(c.esp + 0x58u);  // 00796E21 mov eax, [esp+0x58]
        c.edi = c.ebx + c.eax * 1;  // 00796E25 lea edi, [ebx+eax*1]
    }
    Push(c, c.ecx);  // 00796E28 push ecx
    c.eax = c.edi;  // 00796E29 mov eax, edi
    c.edx = R32(c.eax);  // 00796E2B mov edx, [eax]
    c.ecx = c.esp;  // 00796E2D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00796E2F mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 00796E33 mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00796E3A);  // 00796E35 call 0x0018F890
    c.ecx = R32(c.eax);  // 00796E3A mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00796E3C add esp, 0x04
    if (c.ecx == 0x3u) {  // 00796E42 jnz 0x00796E4E
        c.eax = R32(0x8CC9E8u);  // 00796E44 mov eax, [0x008CC9E8]
        goto loc_00796F8A;  // 00796E49 jmp 0x00796F8A
    }
    if (c.ebp >= R32(c.esp + 0x60u)) {  // 00796E52 jb 0x00796E69
        c.ecx = c.esi + 0x3u;  // 00796E54 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00796E57 push ecx
        Push(c, c.esi);  // 00796E58 push esi
        c.ecx = c.esp + 0x60u;  // 00796E59 lea ecx, [esp+0x60]
        CallAt(c, 0x00015A90, 0x00796E62);  // 00796E5D call 0x00015A90
        c.edx = R32(c.esp + 0x58u);  // 00796E62 mov edx, [esp+0x58]
        c.edi = c.ebx + c.edx * 1;  // 00796E66 lea edi, [ebx+edx*1]
    }
    Push(c, c.ecx);  // 00796E69 push ecx
    c.eax = c.edi;  // 00796E6A mov eax, edi
    c.eax = R32(c.eax);  // 00796E6C mov eax, [eax]
    c.ecx = c.esp;  // 00796E6E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00796E70 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 00796E74 mov [ecx], eax
    CallAt(c, 0x0018F890, 0x00796E7B);  // 00796E76 call 0x0018F890
    c.ecx = R32(c.eax);  // 00796E7B mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00796E7D add esp, 0x04
    if (c.ecx == 0x4u) {  // 00796E83 jnz 0x00796E94
        c.ecx = R32(0x8CC9F4u);  // 00796E85 mov ecx, [0x008CC9F4]
        W32(c.esp + 0x10u, c.ecx);  // 00796E8B mov [esp+0x10], ecx
        goto loc_00796F8E;  // 00796E8F jmp 0x00796F8E
    }
    if (c.ebp >= R32(c.esp + 0x60u)) {  // 00796E98 jb 0x00796EAF
        c.edx = c.esi + 0x3u;  // 00796E9A lea edx, [esi+0x03]
        Push(c, c.edx);  // 00796E9D push edx
        Push(c, c.esi);  // 00796E9E push esi
        c.ecx = c.esp + 0x60u;  // 00796E9F lea ecx, [esp+0x60]
        CallAt(c, 0x00015A90, 0x00796EA8);  // 00796EA3 call 0x00015A90
        c.eax = R32(c.esp + 0x58u);  // 00796EA8 mov eax, [esp+0x58]
        c.edi = c.ebx + c.eax * 1;  // 00796EAC lea edi, [ebx+eax*1]
    }
    Push(c, c.ecx);  // 00796EAF push ecx
    c.ecx = R32(c.edi);  // 00796EB0 mov ecx, [edi]
    c.eax = c.esp;  // 00796EB2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00796EB4 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00796EB8 mov [eax], ecx
    CallAt(c, 0x0018F890, 0x00796EBF);  // 00796EBA call 0x0018F890
    c.ecx = R32(c.eax);  // 00796EBF mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00796EC1 add esp, 0x04
    if (c.ecx == 0x5u) {  // 00796EC7 jnz 0x00796ED8
        c.edx = R32(0x8CCA00u);  // 00796EC9 mov edx, [0x008CCA00]
        W32(c.esp + 0x10u, c.edx);  // 00796ECF mov [esp+0x10], edx
        goto loc_00796F8E;  // 00796ED3 jmp 0x00796F8E
    }
    Push(c, c.ebp);  // 00796ED8 push ebp
    c.ecx = c.esp + 0x5Cu;  // 00796ED9 lea ecx, [esp+0x5C]
    CallAt(c, 0x0045CB70, 0x00796EE2);  // 00796EDD call 0x0045CB70
    c.eax = R32(c.eax);  // 00796EE2 mov eax, [eax]
    Push(c, c.ecx);  // 00796EE4 push ecx
    c.ecx = c.esp;  // 00796EE5 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00796EE7 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 00796EEB mov [ecx], eax
    CallAt(c, 0x0018F890, 0x00796EF2);  // 00796EED call 0x0018F890
    c.ecx = R32(c.eax);  // 00796EF2 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00796EF4 add esp, 0x04
    if (c.ecx == 0x6u) {  // 00796EFA jnz 0x00796F0B
        c.ecx = R32(0x8CCA0Cu);  // 00796EFC mov ecx, [0x008CCA0C]
        W32(c.esp + 0x10u, c.ecx);  // 00796F02 mov [esp+0x10], ecx
        goto loc_00796F8E;  // 00796F06 jmp 0x00796F8E
    }
    Push(c, c.ebp);  // 00796F0B push ebp
    c.ecx = c.esp + 0x5Cu;  // 00796F0C lea ecx, [esp+0x5C]
    CallAt(c, 0x0045CB70, 0x00796F15);  // 00796F10 call 0x0045CB70
    c.edx = R32(c.eax);  // 00796F15 mov edx, [eax]
    Push(c, c.ecx);  // 00796F17 push ecx
    c.ecx = c.esp;  // 00796F18 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00796F1A mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 00796F1E mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00796F25);  // 00796F20 call 0x0018F890
    c.ecx = R32(c.eax);  // 00796F25 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00796F27 add esp, 0x04
    if (c.ecx == 0x7u) {  // 00796F2D jnz 0x00796F36
        c.eax = R32(0x8CCA18u);  // 00796F2F mov eax, [0x008CCA18]
        goto loc_00796F8A;  // 00796F34 jmp 0x00796F8A
    }
    Push(c, c.ebp);  // 00796F36 push ebp
    c.ecx = c.esp + 0x5Cu;  // 00796F37 lea ecx, [esp+0x5C]
    CallAt(c, 0x0045CB70, 0x00796F40);  // 00796F3B call 0x0045CB70
    c.edx = R32(c.eax);  // 00796F40 mov edx, [eax]
    Push(c, c.ecx);  // 00796F42 push ecx
    c.ecx = c.esp;  // 00796F43 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00796F45 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 00796F49 mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00796F50);  // 00796F4B call 0x0018F890
    c.ecx = R32(c.eax);  // 00796F50 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00796F52 add esp, 0x04
    if (c.ecx == 0x8u) {  // 00796F58 jnz 0x00796F61
        c.eax = R32(0x8CCA24u);  // 00796F5A mov eax, [0x008CCA24]
        goto loc_00796F8A;  // 00796F5F jmp 0x00796F8A
    }
    Push(c, c.ebp);  // 00796F61 push ebp
    c.ecx = c.esp + 0x5Cu;  // 00796F62 lea ecx, [esp+0x5C]
    CallAt(c, 0x0045CB70, 0x00796F6B);  // 00796F66 call 0x0045CB70
    c.edx = R32(c.eax);  // 00796F6B mov edx, [eax]
    Push(c, c.ecx);  // 00796F6D push ecx
    c.ecx = c.esp;  // 00796F6E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00796F70 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 00796F74 mov [ecx], edx
    CallAt(c, 0x0018F890, 0x00796F7B);  // 00796F76 call 0x0018F890
    c.ecx = R32(c.eax);  // 00796F7B mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00796F7D add esp, 0x04
    if (c.ecx != 0x9u) goto loc_00796F8E;  // 00796F83 jnz 0x00796F8E
    c.eax = R32(0x8CCA30u);  // 00796F85 mov eax, [0x008CCA30]
loc_00796F8A:
    W32(c.esp + 0x10u, c.eax);  // 00796F8A mov [esp+0x10], eax
loc_00796F8E:
    if (c.ebp < R32(c.esp + 0x60u)) {  // 00796F92 jnb 0x00796F9D
        c.ecx = R32(c.esp + 0x58u);  // 00796F94 mov ecx, [esp+0x58]
        c.edi = c.ebx + c.ecx * 1;  // 00796F98 lea edi, [ebx+ecx*1]
        goto loc_00796FB2;  // 00796F9B jmp 0x00796FB2
    }
    c.edx = c.esi + 0x3u;  // 00796F9D lea edx, [esi+0x03]
    Push(c, c.edx);  // 00796FA0 push edx
    Push(c, c.esi);  // 00796FA1 push esi
    c.ecx = c.esp + 0x60u;  // 00796FA2 lea ecx, [esp+0x60]
    CallAt(c, 0x00015A90, 0x00796FAB);  // 00796FA6 call 0x00015A90
    c.eax = R32(c.esp + 0x58u);  // 00796FAB mov eax, [esp+0x58]
    c.edi = c.ebx + c.eax * 1;  // 00796FAF lea edi, [ebx+eax*1]
loc_00796FB2:
    c.eax = c.edi;  // 00796FB2 mov eax, edi
    c.eax = R32(c.eax);  // 00796FB4 mov eax, [eax]
    Push(c, c.eax);  // 00796FB6 push eax
    CallAt(c, R32(0x922564u), 0x00796FBD);  // 00796FB7 call [0x00922564]
    c.eax = R32(c.esp + 0x64u);  // 00796FBD mov eax, [esp+0x64]
    c.esp = c.esp + 0x4u;  // 00796FC1 add esp, 0x04
    if (c.ebp >= c.eax) {  // 00796FC6 jb 0x00796FDD
        c.ecx = c.esi + 0x3u;  // 00796FC8 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00796FCB push ecx
        Push(c, c.esi);  // 00796FCC push esi
        c.ecx = c.esp + 0x60u;  // 00796FCD lea ecx, [esp+0x60]
        CallAt(c, 0x00015A90, 0x00796FD6);  // 00796FD1 call 0x00015A90
        c.edx = R32(c.esp + 0x58u);  // 00796FD6 mov edx, [esp+0x58]
        c.edi = c.ebx + c.edx * 1;  // 00796FDA lea edi, [ebx+edx*1]
    }
    c.eax = c.edi;  // 00796FDD mov eax, edi
    c.eax = R32(c.eax);  // 00796FDF mov eax, [eax]
    Push(c, c.eax);  // 00796FE1 push eax
    c.ecx = c.esp + 0x34u;  // 00796FE2 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00796FE6 push ecx
    CallAt(c, R32(0x922BA0u), 0x00796FED);  // 00796FE7 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00796FED mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 00796FEF mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 00796FF3 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00796FF6 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 00796FFA mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x68u);  // 00796FFD mov eax, [esp+0x68]
    c.esp = c.esp + 0x8u;  // 00797001 add esp, 0x08
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x20u, c.edx);  // 00797006 mov [esp+0x20], edx
    if (ua >= ub) {  // 0079700A jb 0x00797021
        c.eax = c.esi + 0x3u;  // 0079700C lea eax, [esi+0x03]
        Push(c, c.eax);  // 0079700F push eax
        Push(c, c.esi);  // 00797010 push esi
        c.ecx = c.esp + 0x60u;  // 00797011 lea ecx, [esp+0x60]
        CallAt(c, 0x00015A90, 0x0079701A);  // 00797015 call 0x00015A90
        c.ecx = R32(c.esp + 0x58u);  // 0079701A mov ecx, [esp+0x58]
        c.edi = c.ebx + c.ecx * 1;  // 0079701E lea edi, [ebx+ecx*1]
    }
    c.eax = c.edi;  // 00797021 mov eax, edi
    c.edx = R32(c.eax);  // 00797023 mov edx, [eax]
    Push(c, c.edx);  // 00797025 push edx
    c.eax = c.esp + 0x40u;  // 00797026 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0079702A push eax
    CallAt(c, R32(0x922B20u), 0x00797031);  // 0079702B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00797031 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00797033 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00797037 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0079703A mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0079703E mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.eax);  // 00797041 mov [esp+0x34], eax
    c.eax = R32(c.esp + 0x68u);  // 00797045 mov eax, [esp+0x68]
    c.esp = c.esp + 0x8u;  // 00797049 add esp, 0x08
    if (c.ebp >= c.eax) {  // 0079704E jb 0x00797065
        c.ecx = c.esi + 0x3u;  // 00797050 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00797053 push ecx
        Push(c, c.esi);  // 00797054 push esi
        c.ecx = c.esp + 0x60u;  // 00797055 lea ecx, [esp+0x60]
        CallAt(c, 0x00015A90, 0x0079705E);  // 00797059 call 0x00015A90
        c.edx = R32(c.esp + 0x58u);  // 0079705E mov edx, [esp+0x58]
        c.edi = c.ebx + c.edx * 1;  // 00797062 lea edi, [ebx+edx*1]
    }
    c.ecx = R32(c.esp + 0x10u);  // 00797065 mov ecx, [esp+0x10]
    c.eax = R32(c.edi);  // 00797069 mov eax, [edi]
    Push(c, c.ecx);  // 0079706B push ecx
    c.edx = c.esp + 0x1Cu;  // 0079706C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00797070 push edx
    c.ecx = c.esp + 0x2Cu;  // 00797071 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00797075 push ecx
    Push(c, 0x54E3B2B6u);  // 00797076 push 0x54E3B2B6
    Push(c, c.eax);  // 0079707B push eax
    CallAt(c, R32(0x9224C0u), 0x00797082);  // 0079707C call [0x009224C0]
    c.edi = R32(c.esp + 0x78u);  // 00797082 mov edi, [esp+0x78]
    c.esp = c.esp + 0x14u;  // 00797086 add esp, 0x14
    c.esi = c.esi + 1u;  // 00797089 inc esi
    c.eax = 0u;  // 0079708A xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 0079708C add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 0079708F lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 00797094 setl al
    if (c.eax != 0) goto loc_00796D70;  // 00797099 jnz 0x00796D70
loc_0079709F:
    c.eax = R32(c.esp + 0x58u);  // 0079709F mov eax, [esp+0x58]
    ua = c.eax;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 007970A5 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != 0) {  // 007970AD jz 0x007970B8
        Push(c, c.eax);  // 007970AF push eax
        CallAt(c, 0x002F5E10, 0x007970B5);  // 007970B0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007970B5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 007970B8 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 007970BC pop edi
    c.esi = Pop(c);  // 007970BD pop esi
    c.ebp = Pop(c);  // 007970BE pop ebp
    W32(c.fs_base, c.ecx);  // 007970BF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007970C6 pop ebx
    c.esp = c.esp + 0x44u;  // 007970C7 add esp, 0x44
    return Ret(c);  // 007970CA ret
}

// BroLvl_drageeth_Objective14aFriendlyChain (0079FDA0): a piece of FUN_0079fae0 (+0x2C0); the texts objective_14a_complete, friendlychain5, FC6_1, FC6_3, FC6_4, DT_AI_node1, DT_AI_1, DT_AI_node2, DT_AI_2, DT_AI_node3, DT_AI_3; calls Scr_HashName, ScriptString_FromText, BroLvl_drageeth_GetEntArrayFirst, BroScr_TriggerOn, BroLvl_drageeth_GetNodeByTargetname; the script interface's 0x9221A4, 0x922928, 0x92216C, 0x922688
void BroLvl_drageeth_Objective14aFriendlyChain(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x9220D8u);  // 0079FDA0 mov eax, [0x009220D8]
    c.esp = c.esp - 0xCu;  // 0079FDA5 sub esp, 0x0C
    ua = c.eax;
    Push(c, c.ebx);  // 0079FDAA push ebx
    Push(c, c.esi);  // 0079FDAB push esi
    Push(c, c.edi);  // 0079FDAC push edi
    if (ua != 0) {  // 0079FDAD jz 0x0079FDB4
        c.esi = c.eax + 0x4u;  // 0079FDAF lea esi, [eax+0x04]
        goto loc_0079FDB6;  // 0079FDB2 jmp 0x0079FDB6
    }
    c.esi = 0u;  // 0079FDB4 xor esi, esi
loc_0079FDB6:
    c.eax = c.esp + 0xCu;  // 0079FDB6 lea eax, [esp+0x0C]
    Push(c, 0x823078u);  // 0079FDBA push 0x823078
    Push(c, c.eax);  // 0079FDBF push eax
    CallAt(c, 0x0011D890, 0x0079FDC5);  // 0079FDC0 call 0x0011D890
    c.ecx = R32(c.eax);  // 0079FDC5 mov ecx, [eax]
    c.edx = R32(c.esi);  // 0079FDC7 mov edx, [esi]
    Push(c, c.ecx);  // 0079FDC9 push ecx
    Push(c, c.edx);  // 0079FDCA push edx
    CallAt(c, R32(0x9221A4u), 0x0079FDD1);  // 0079FDCB call [0x009221A4]
    c.eax = R32(0x9220D8u);  // 0079FDD1 mov eax, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 0079FDD6 add esp, 0x10
    if (c.eax != 0) {  // 0079FDDB jz 0x0079FDE2
        c.eax = c.eax + 0x4u;  // 0079FDDD add eax, 0x04
        goto loc_0079FDE4;  // 0079FDE0 jmp 0x0079FDE4
    }
    c.eax = 0u;  // 0079FDE2 xor eax, eax
loc_0079FDE4:
    c.esi = R32(c.eax);  // 0079FDE4 mov esi, [eax]
    Push(c, 0xCu);  // 0079FDE6 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079FDEE);  // 0079FDE8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079FDEE add esp, 0x04
    if (c.eax != 0) {  // 0079FDF3 jz 0x0079FE07
        W32(c.eax, 0x7F5BA0u);  // 0079FDF5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79F4C0u);  // 0079FDFB mov dword ptr [eax+0x04], 0x79F4C0
        W32(c.eax + 0x8u, c.esi);  // 0079FE02 mov [eax+0x08], esi
        goto loc_0079FE09;  // 0079FE05 jmp 0x0079FE09
    }
    c.eax = 0u;  // 0079FE07 xor eax, eax
loc_0079FE09:
    Push(c, 0x0u);  // 0079FE09 push 0x00
    Push(c, c.eax);  // 0079FE0B push eax
    Push(c, c.esi);  // 0079FE0C push esi
    Push(c, 0x0u);  // 0079FE0D push 0x00
    Push(c, 0x0u);  // 0079FE0F push 0x00
    Push(c, 0x0u);  // 0079FE11 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079FE19);  // 0079FE13 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079FE19 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079FE1E add esp, 0x18
    if (c.eax != 0) {  // 0079FE23 jz 0x0079FE2A
        c.eax = c.eax + 0x4u;  // 0079FE25 add eax, 0x04
        goto loc_0079FE2C;  // 0079FE28 jmp 0x0079FE2C
    }
    c.eax = 0u;  // 0079FE2A xor eax, eax
loc_0079FE2C:
    c.esi = R32(c.eax);  // 0079FE2C mov esi, [eax]
    Push(c, 0xCu);  // 0079FE2E push 0x0C
    CallAt(c, R32(0x922928u), 0x0079FE36);  // 0079FE30 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079FE36 add esp, 0x04
    if (c.eax != 0) {  // 0079FE3B jz 0x0079FE4F
        W32(c.eax, 0x7F5BA0u);  // 0079FE3D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79A800u);  // 0079FE43 mov dword ptr [eax+0x04], 0x79A800
        W32(c.eax + 0x8u, c.esi);  // 0079FE4A mov [eax+0x08], esi
        goto loc_0079FE51;  // 0079FE4D jmp 0x0079FE51
    }
    c.eax = 0u;  // 0079FE4F xor eax, eax
loc_0079FE51:
    Push(c, 0x0u);  // 0079FE51 push 0x00
    Push(c, c.eax);  // 0079FE53 push eax
    Push(c, c.esi);  // 0079FE54 push esi
    Push(c, 0x0u);  // 0079FE55 push 0x00
    Push(c, 0x0u);  // 0079FE57 push 0x00
    Push(c, 0x0u);  // 0079FE59 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079FE61);  // 0079FE5B call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0079FE61 add esp, 0x14
    c.ecx = c.esp;  // 0079FE64 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0079FE66 mov [esp+0x10], esp
    Push(c, 0x8225F4u);  // 0079FE6A push 0x8225F4
    CallAt(c, 0x0011EB50, 0x0079FE74);  // 0079FE6F call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0079FE74 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0079FE78 push eax
    CallAt(c, 0x007942F0, 0x0079FE7E);  // 0079FE79 call 0x007942F0
    c.ecx = R32(c.esp + 0x14u);  // 0079FE7E mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0079FE82 add esp, 0x04
    c.eax = c.esp;  // 0079FE85 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0079FE87 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0079FE8B mov [eax], ecx
    CallAt(c, 0x0019B940, 0x0079FE92);  // 0079FE8D call 0x0019B940
    c.ecx = c.esp;  // 0079FE92 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079FE94 mov [esp+0x14], esp
    Push(c, 0x823224u);  // 0079FE98 push 0x823224
    CallAt(c, 0x0011EB50, 0x0079FEA2);  // 0079FE9D call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0079FEA2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0079FEA6 push edx
    CallAt(c, 0x00794360, 0x0079FEAC);  // 0079FEA7 call 0x00794360
    Push(c, c.eax);  // 0079FEAC push eax
    c.eax = R32(0x9220D8u);  // 0079FEAD mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x840u);  // 0079FEB2 mov ecx, [eax+0x840]
    Push(c, c.ecx);  // 0079FEB8 push ecx
    CallAt(c, R32(0x922688u), 0x0079FEBF);  // 0079FEB9 call [0x00922688]
    c.esp = c.esp + 0xCu;  // 0079FEBF add esp, 0x0C
    c.ecx = c.esp;  // 0079FEC2 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079FEC4 mov [esp+0x14], esp
    Push(c, 0x82321Cu);  // 0079FEC8 push 0x82321C
    CallAt(c, 0x0011EB50, 0x0079FED2);  // 0079FECD call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0079FED2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0079FED6 push edx
    CallAt(c, 0x00794360, 0x0079FEDC);  // 0079FED7 call 0x00794360
    Push(c, c.eax);  // 0079FEDC push eax
    c.eax = R32(0x9220D8u);  // 0079FEDD mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x8D4u);  // 0079FEE2 mov ecx, [eax+0x8D4]
    Push(c, c.ecx);  // 0079FEE8 push ecx
    CallAt(c, R32(0x922688u), 0x0079FEEF);  // 0079FEE9 call [0x00922688]
    c.esp = c.esp + 0xCu;  // 0079FEEF add esp, 0x0C
    c.ecx = c.esp;  // 0079FEF2 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079FEF4 mov [esp+0x14], esp
    Push(c, 0x823214u);  // 0079FEF8 push 0x823214
    CallAt(c, 0x0011EB50, 0x0079FF02);  // 0079FEFD call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0079FF02 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0079FF06 push edx
    CallAt(c, 0x00794360, 0x0079FF0C);  // 0079FF07 call 0x00794360
    Push(c, c.eax);  // 0079FF0C push eax
    c.eax = R32(0x9220D8u);  // 0079FF0D mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x914u);  // 0079FF12 mov ecx, [eax+0x914]
    Push(c, c.ecx);  // 0079FF18 push ecx
    CallAt(c, R32(0x922688u), 0x0079FF1F);  // 0079FF19 call [0x00922688]
    c.eax = R32(0x9220D8u);  // 0079FF1F mov eax, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 0079FF24 add esp, 0x10
    if (c.eax != 0) {  // 0079FF29 jz 0x0079FF30
        c.eax = c.eax + 0x4u;  // 0079FF2B add eax, 0x04
        goto loc_0079FF32;  // 0079FF2E jmp 0x0079FF32
    }
    c.eax = 0u;  // 0079FF30 xor eax, eax
loc_0079FF32:
    c.esi = R32(c.eax);  // 0079FF32 mov esi, [eax]
    Push(c, 0xCu);  // 0079FF34 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079FF3C);  // 0079FF36 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079FF3C add esp, 0x04
    if (c.eax != 0) {  // 0079FF41 jz 0x0079FF55
        W32(c.eax, 0x7F5BA0u);  // 0079FF43 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x78F9C0u);  // 0079FF49 mov dword ptr [eax+0x04], 0x78F9C0
        W32(c.eax + 0x8u, c.esi);  // 0079FF50 mov [eax+0x08], esi
        goto loc_0079FF57;  // 0079FF53 jmp 0x0079FF57
    }
    c.eax = 0u;  // 0079FF55 xor eax, eax
loc_0079FF57:
    Push(c, 0x0u);  // 0079FF57 push 0x00
    Push(c, c.eax);  // 0079FF59 push eax
    Push(c, c.esi);  // 0079FF5A push esi
    Push(c, 0x0u);  // 0079FF5B push 0x00
    Push(c, 0x0u);  // 0079FF5D push 0x00
    Push(c, 0x0u);  // 0079FF5F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079FF67);  // 0079FF61 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079FF67 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079FF6C add esp, 0x18
    if (c.eax != 0) {  // 0079FF71 jz 0x0079FF78
        c.eax = c.eax + 0x4u;  // 0079FF73 add eax, 0x04
        goto loc_0079FF7A;  // 0079FF76 jmp 0x0079FF7A
    }
    c.eax = 0u;  // 0079FF78 xor eax, eax
loc_0079FF7A:
    c.esi = R32(c.eax);  // 0079FF7A mov esi, [eax]
    Push(c, 0xCu);  // 0079FF7C push 0x0C
    CallAt(c, R32(0x922928u), 0x0079FF84);  // 0079FF7E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079FF84 add esp, 0x04
    if (c.eax != 0) {  // 0079FF89 jz 0x0079FF9D
        W32(c.eax, 0x7F5BA0u);  // 0079FF8B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x798810u);  // 0079FF91 mov dword ptr [eax+0x04], 0x798810
        W32(c.eax + 0x8u, c.esi);  // 0079FF98 mov [eax+0x08], esi
        goto loc_0079FF9F;  // 0079FF9B jmp 0x0079FF9F
    }
    c.eax = 0u;  // 0079FF9D xor eax, eax
loc_0079FF9F:
    Push(c, 0x0u);  // 0079FF9F push 0x00
    Push(c, c.eax);  // 0079FFA1 push eax
    Push(c, c.esi);  // 0079FFA2 push esi
    Push(c, 0x0u);  // 0079FFA3 push 0x00
    Push(c, 0x0u);  // 0079FFA5 push 0x00
    Push(c, 0x0u);  // 0079FFA7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079FFAF);  // 0079FFA9 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079FFAF mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079FFB4 add esp, 0x18
    if (c.eax != 0) {  // 0079FFB9 jz 0x0079FFC0
        c.eax = c.eax + 0x4u;  // 0079FFBB add eax, 0x04
        goto loc_0079FFC2;  // 0079FFBE jmp 0x0079FFC2
    }
    c.eax = 0u;  // 0079FFC0 xor eax, eax
loc_0079FFC2:
    c.esi = R32(c.eax);  // 0079FFC2 mov esi, [eax]
    Push(c, 0xCu);  // 0079FFC4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0079FFCC);  // 0079FFC6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079FFCC add esp, 0x04
    if (c.eax != 0) {  // 0079FFD1 jz 0x0079FFE5
        W32(c.eax, 0x7F5BA0u);  // 0079FFD3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79C730u);  // 0079FFD9 mov dword ptr [eax+0x04], 0x79C730
        W32(c.eax + 0x8u, c.esi);  // 0079FFE0 mov [eax+0x08], esi
        goto loc_0079FFE7;  // 0079FFE3 jmp 0x0079FFE7
    }
    c.eax = 0u;  // 0079FFE5 xor eax, eax
loc_0079FFE7:
    Push(c, 0x0u);  // 0079FFE7 push 0x00
    Push(c, c.eax);  // 0079FFE9 push eax
    Push(c, c.esi);  // 0079FFEA push esi
    Push(c, 0x0u);  // 0079FFEB push 0x00
    Push(c, 0x0u);  // 0079FFED push 0x00
    Push(c, 0x0u);  // 0079FFEF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079FFF7);  // 0079FFF1 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079FFF7 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079FFFC add esp, 0x18
    if (c.eax != 0) {  // 007A0001 jz 0x007A0008
        c.esi = c.eax + 0x4u;  // 007A0003 lea esi, [eax+0x04]
        goto loc_007A000A;  // 007A0006 jmp 0x007A000A
    }
    c.esi = 0u;  // 007A0008 xor esi, esi
loc_007A000A:
    Push(c, c.ecx);  // 007A000A push ecx
    c.ecx = c.esp;  // 007A000B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007A000D mov [esp+0x14], esp
    Push(c, 0x8231D8u);  // 007A0011 push 0x8231D8
    CallAt(c, 0x0011EB50, 0x007A001B);  // 007A0016 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007A001B lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A001F push edx
    CallAt(c, 0x00794360, 0x007A0025);  // 007A0020 call 0x00794360
    c.esp = c.esp + 0x4u;  // 007A0025 add esp, 0x04
    c.ecx = c.esp;  // 007A0028 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A002A mov [esp+0x10], esp
    Push(c, 0x8231D0u);  // 007A002E push 0x8231D0
    c.edi = c.eax;  // 007A0033 mov edi, eax
    CallAt(c, 0x0011EB50, 0x007A003A);  // 007A0035 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 007A003A lea eax, [esp+0x18]
    Push(c, c.eax);  // 007A003E push eax
    CallAt(c, 0x007942F0, 0x007A0044);  // 007A003F call 0x007942F0
    c.esi = R32(c.esi);  // 007A0044 mov esi, [esi]
    Push(c, 0x14u);  // 007A0046 push 0x14
    c.ebx = c.eax;  // 007A0048 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x007A0050);  // 007A004A call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007A0050 add esp, 0x0C
    if (c.eax != 0) {  // 007A0055 jz 0x007A0073
        W32(c.eax, 0x81A3A8u);  // 007A0057 mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x792C90u);  // 007A005D mov dword ptr [eax+0x04], 0x792C90
        W32(c.eax + 0x8u, c.esi);  // 007A0064 mov [eax+0x08], esi
        c.ecx = R32(c.ebx);  // 007A0067 mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 007A0069 mov [eax+0x0C], ecx
        c.edx = R32(c.edi);  // 007A006C mov edx, [edi]
        W32(c.eax + 0x10u, c.edx);  // 007A006E mov [eax+0x10], edx
        goto loc_007A0075;  // 007A0071 jmp 0x007A0075
    }
    c.eax = 0u;  // 007A0073 xor eax, eax
loc_007A0075:
    Push(c, 0x0u);  // 007A0075 push 0x00
    Push(c, c.eax);  // 007A0077 push eax
    Push(c, c.esi);  // 007A0078 push esi
    Push(c, 0x0u);  // 007A0079 push 0x00
    Push(c, 0x0u);  // 007A007B push 0x00
    Push(c, 0x0u);  // 007A007D push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A0085);  // 007A007F call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A0085 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A008A add esp, 0x18
    if (c.eax != 0) {  // 007A008F jz 0x007A0096
        c.esi = c.eax + 0x4u;  // 007A0091 lea esi, [eax+0x04]
        goto loc_007A0098;  // 007A0094 jmp 0x007A0098
    }
    c.esi = 0u;  // 007A0096 xor esi, esi
loc_007A0098:
    Push(c, c.ecx);  // 007A0098 push ecx
    c.ecx = c.esp;  // 007A0099 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007A009B mov [esp+0x18], esp
    Push(c, 0x8231C4u);  // 007A009F push 0x8231C4
    CallAt(c, 0x0011EB50, 0x007A00A9);  // 007A00A4 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 007A00A9 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007A00AD push eax
    CallAt(c, 0x00794360, 0x007A00B3);  // 007A00AE call 0x00794360
    c.esp = c.esp + 0x4u;  // 007A00B3 add esp, 0x04
    c.ecx = c.esp;  // 007A00B6 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007A00B8 mov [esp+0x14], esp
    Push(c, 0x8231BCu);  // 007A00BC push 0x8231BC
    c.edi = c.eax;  // 007A00C1 mov edi, eax
    CallAt(c, 0x0011EB50, 0x007A00C8);  // 007A00C3 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 007A00C8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007A00CC push ecx
    CallAt(c, 0x007942F0, 0x007A00D2);  // 007A00CD call 0x007942F0
    c.esi = R32(c.esi);  // 007A00D2 mov esi, [esi]
    Push(c, 0x14u);  // 007A00D4 push 0x14
    c.ebx = c.eax;  // 007A00D6 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x007A00DE);  // 007A00D8 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007A00DE add esp, 0x0C
    if (c.eax != 0) {  // 007A00E3 jz 0x007A0101
        W32(c.eax, 0x81A3A8u);  // 007A00E5 mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x792C90u);  // 007A00EB mov dword ptr [eax+0x04], 0x792C90
        W32(c.eax + 0x8u, c.esi);  // 007A00F2 mov [eax+0x08], esi
        c.edx = R32(c.ebx);  // 007A00F5 mov edx, [ebx]
        W32(c.eax + 0xCu, c.edx);  // 007A00F7 mov [eax+0x0C], edx
        c.ecx = R32(c.edi);  // 007A00FA mov ecx, [edi]
        W32(c.eax + 0x10u, c.ecx);  // 007A00FC mov [eax+0x10], ecx
        goto loc_007A0103;  // 007A00FF jmp 0x007A0103
    }
    c.eax = 0u;  // 007A0101 xor eax, eax
loc_007A0103:
    Push(c, 0x0u);  // 007A0103 push 0x00
    Push(c, c.eax);  // 007A0105 push eax
    Push(c, c.esi);  // 007A0106 push esi
    Push(c, 0x0u);  // 007A0107 push 0x00
    Push(c, 0x0u);  // 007A0109 push 0x00
    Push(c, 0x0u);  // 007A010B push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A0113);  // 007A010D call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A0113 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A0118 add esp, 0x18
    if (c.eax != 0) {  // 007A011D jz 0x007A0124
        c.esi = c.eax + 0x4u;  // 007A011F lea esi, [eax+0x04]
        goto loc_007A0126;  // 007A0122 jmp 0x007A0126
    }
    c.esi = 0u;  // 007A0124 xor esi, esi
loc_007A0126:
    Push(c, c.ecx);  // 007A0126 push ecx
    c.ecx = c.esp;  // 007A0127 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007A0129 mov [esp+0x18], esp
    Push(c, 0x8231B0u);  // 007A012D push 0x8231B0
    CallAt(c, 0x0011EB50, 0x007A0137);  // 007A0132 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 007A0137 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007A013B push edx
    CallAt(c, 0x00794360, 0x007A0141);  // 007A013C call 0x00794360
    c.esp = c.esp + 0x4u;  // 007A0141 add esp, 0x04
    c.ecx = c.esp;  // 007A0144 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007A0146 mov [esp+0x14], esp
    Push(c, 0x8231A8u);  // 007A014A push 0x8231A8
    c.edi = c.eax;  // 007A014F mov edi, eax
    CallAt(c, 0x0011EB50, 0x007A0156);  // 007A0151 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 007A0156 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A015A push eax
    CallAt(c, 0x007942F0, 0x007A0160);  // 007A015B call 0x007942F0
    c.esi = R32(c.esi);  // 007A0160 mov esi, [esi]
    Push(c, 0x14u);  // 007A0162 push 0x14
    c.ebx = c.eax;  // 007A0164 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x007A016C);  // 007A0166 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007A016C add esp, 0x0C
    if (c.eax != 0) {  // 007A0171 jz 0x007A018F
        W32(c.eax, 0x81A3A8u);  // 007A0173 mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x792C90u);  // 007A0179 mov dword ptr [eax+0x04], 0x792C90
        W32(c.eax + 0x8u, c.esi);  // 007A0180 mov [eax+0x08], esi
        c.ecx = R32(c.ebx);  // 007A0183 mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 007A0185 mov [eax+0x0C], ecx
        c.edx = R32(c.edi);  // 007A0188 mov edx, [edi]
        W32(c.eax + 0x10u, c.edx);  // 007A018A mov [eax+0x10], edx
        goto loc_007A0191;  // 007A018D jmp 0x007A0191
    }
    c.eax = 0u;  // 007A018F xor eax, eax
loc_007A0191:
    Push(c, 0x0u);  // 007A0191 push 0x00
    Push(c, c.eax);  // 007A0193 push eax
    Push(c, c.esi);  // 007A0194 push esi
    Push(c, 0x0u);  // 007A0195 push 0x00
    Push(c, 0x0u);  // 007A0197 push 0x00
    Push(c, 0x0u);  // 007A0199 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A01A1);  // 007A019B call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A01A1 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A01A6 add esp, 0x18
    if (c.eax != 0) {  // 007A01AB jz 0x007A01B2
        c.eax = c.eax + 0x4u;  // 007A01AD add eax, 0x04
        goto loc_007A01B4;  // 007A01B0 jmp 0x007A01B4
    }
    c.eax = 0u;  // 007A01B2 xor eax, eax
loc_007A01B4:
    c.esi = R32(c.eax);  // 007A01B4 mov esi, [eax]
    Push(c, 0xCu);  // 007A01B6 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A01BE);  // 007A01B8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A01BE add esp, 0x04
    if (c.eax != 0) {  // 007A01C3 jz 0x007A01D7
        W32(c.eax, 0x7F5BA0u);  // 007A01C5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x78F800u);  // 007A01CB mov dword ptr [eax+0x04], 0x78F800
        W32(c.eax + 0x8u, c.esi);  // 007A01D2 mov [eax+0x08], esi
        goto loc_007A01D9;  // 007A01D5 jmp 0x007A01D9
    }
    c.eax = 0u;  // 007A01D7 xor eax, eax
loc_007A01D9:
    Push(c, 0x0u);  // 007A01D9 push 0x00
    Push(c, c.eax);  // 007A01DB push eax
    Push(c, c.esi);  // 007A01DC push esi
    Push(c, 0x0u);  // 007A01DD push 0x00
    Push(c, 0x0u);  // 007A01DF push 0x00
    Push(c, 0x0u);  // 007A01E1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A01E9);  // 007A01E3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007A01E9 add esp, 0x18
    c.edi = Pop(c);  // 007A01EC pop edi
    c.esi = Pop(c);  // 007A01ED pop esi
    c.ebx = Pop(c);  // 007A01EE pop ebx
    c.esp = c.esp + 0xCu;  // 007A01EF add esp, 0x0C
    return Ret(c);  // 007A01F2 ret
}

// BroLvl_drageeth_PrintScriptMessage (007944E0): the texts event, dialogue, hint, ^3Hint: , todo, ^1TODO: , radio, [Radio]: , buildnote, ^5BuildNote: , Someone: ; calls ScriptString_FromRep, ScriptString_Equals, ScriptString_FromText, ScriptString_Concat, ScriptString_Assign, ScriptString_Release, BroLvl_pianlupo_SendGameMessageBold, ScrHandle_GetString2B50, ScrHandle_GetString2D28, ScriptString_ConcatText; the script interface's 0x922188; a loop; an SEH frame (the same code as BroLvl_buchholz_PrintScriptMessage, 0x00765790, of BUCHHOLZ)
void BroLvl_drageeth_PrintScriptMessage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007944E0 push 0xFFFFFFFF
    Push(c, 0x36A1B3u);  // 007944E2 push 0x36A1B3
    c.eax = R32(c.fs_base);  // 007944E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007944ED push eax
    W32(c.fs_base, c.esp);  // 007944EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 007944F5 sub esp, 0x28
    Push(c, c.ebx);  // 007944F8 push ebx
    Push(c, c.esi);  // 007944F9 push esi
    c.esi = R32(c.esp + 0x40u);  // 007944FA mov esi, [esp+0x40]
    Push(c, 0x6730AE8u);  // 007944FE push 0x6730AE8
    Push(c, c.esi);  // 00794503 push esi
    W32(c.esp + 0x40u, 0x1u);  // 00794504 mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x922188u), 0x00794512);  // 0079450C call [0x00922188]
    c.eax = R32(c.esp + 0x4Cu);  // 00794512 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 00794516 add esp, 0x08
    if (c.eax == 0) goto loc_007945BB;  // 0079451B jz 0x007945BB
    Push(c, 0x0u);  // 00794521 push 0x00
    c.ecx = c.esp + 0x10u;  // 00794523 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x0079452C);  // 00794527 call 0x0011D5D0
    c.eax = c.esp + 0x44u;  // 0079452C lea eax, [esp+0x44]
    Push(c, 0x81094Cu);  // 00794530 push 0x81094C
    SetLow8(c.ebx, 0x2u);  // 00794535 mov bl, 0x02
    Push(c, c.eax);  // 00794537 push eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00794538 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D7C0, 0x00794541);  // 0079453C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00794541 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_007945EB;  // 00794546 jz 0x007945EB
    Push(c, 0x810948u);  // 0079454C push 0x810948
    c.ecx = c.esp + 0x44u;  // 00794551 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0079455A);  // 00794555 call 0x0011EB50
    c.ecx = c.esp + 0x48u;  // 0079455A lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0079455E push ecx
    c.edx = c.esp + 0x44u;  // 0079455F lea edx, [esp+0x44]
    Push(c, c.edx);  // 00794563 push edx
    c.eax = c.esp + 0x18u;  // 00794564 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00794568 push eax
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 00794569 mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011E340, 0x00794573);  // 0079456E call 0x0011E340
    c.esp = c.esp + 0xCu;  // 00794573 add esp, 0x0C
    Push(c, c.eax);  // 00794576 push eax
    c.ecx = c.esp + 0x10u;  // 00794577 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 0079457B mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D600, 0x00794585);  // 00794580 call 0x0011D600
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00794585 mov byte ptr [esp+0x38], 0x03
loc_0079458A:
    c.ecx = c.esp + 0x10u;  // 0079458A lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00794593);  // 0079458E call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 00794593 lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00794597 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x007945A0);  // 0079459B call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 007945A0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007945A4 push ecx
    CallAt(c, 0x00660590, 0x007945AA);  // 007945A5 call 0x00660590
    c.esp = c.esp + 0x4u;  // 007945AA add esp, 0x04
loc_007945AD:
    c.ecx = c.esp + 0xCu;  // 007945AD lea ecx, [esp+0x0C]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 007945B1 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x007945BB);  // 007945B6 call 0x0011D640
loc_007945BB:
    c.ecx = c.esp + 0x44u;  // 007945BB lea ecx, [esp+0x44]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 007945BF mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x007945C9);  // 007945C4 call 0x0011D640
    c.ecx = c.esp + 0x48u;  // 007945C9 lea ecx, [esp+0x48]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 007945CD mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007945DA);  // 007945D5 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 007945DA mov ecx, [esp+0x30]
    c.esi = Pop(c);  // 007945DE pop esi
    W32(c.fs_base, c.ecx);  // 007945DF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007945E6 pop ebx
    c.esp = c.esp + 0x34u;  // 007945E7 add esp, 0x34
    return Ret(c);  // 007945EA ret
loc_007945EB:
    c.ecx = c.esp + 0x44u;  // 007945EB lea ecx, [esp+0x44]
    Push(c, 0x81093Cu);  // 007945EF push 0x81093C
    Push(c, c.ecx);  // 007945F4 push ecx
    CallAt(c, 0x0011D7C0, 0x007945FA);  // 007945F5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007945FA add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 007945FF jz 0x0079475B
        c.edx = c.esp + 0x48u;  // 00794605 lea edx, [esp+0x48]
        Push(c, c.edx);  // 00794609 push edx
        c.ecx = c.esp + 0x10u;  // 0079460A lea ecx, [esp+0x10]
        CallAt(c, 0x0011D600, 0x00794613);  // 0079460E call 0x0011D600
        c.ecx = c.esp + 0x10u;  // 00794613 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00794617 push ecx
        c.ecx = c.esp + 0x44u;  // 00794618 lea ecx, [esp+0x44]
        CallAt(c, 0x00119EF0, 0x00794621);  // 0079461C call 0x00119EF0
        ua = R32(c.eax); ub = 0x0u;
        c.ecx = c.esp + 0x10u;  // 00794624 lea ecx, [esp+0x10]
        W8(c.esp + 0xBu, uint8_t((ua != ub) ? 1u : 0u));  // 00794628 setnz byte ptr [esp+0x0B]
        CallAt(c, 0x0011D640, 0x00794632);  // 0079462D call 0x0011D640
        SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 00794632 mov al, byte ptr [esp+0x0B]
        if ((c.eax & 0xFF) == 0) goto loc_007948C3;  // 00794638 jz 0x007948C3
        Push(c, 0x8207A4u);  // 0079463E push 0x8207A4
        c.ecx = c.esp + 0x14u;  // 00794643 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0079464C);  // 00794647 call 0x0011EB50
        c.edx = c.esp + 0x2Cu;  // 0079464C lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00794650 push edx
        c.ecx = c.esp + 0x44u;  // 00794651 lea ecx, [esp+0x44]
        W8(c.esp + 0x3Cu, uint8_t(0xDu));  // 00794655 mov byte ptr [esp+0x3C], 0x0D
        CallAt(c, 0x0011CAE0, 0x0079465F);  // 0079465A call 0x0011CAE0
        c.esi = c.eax;  // 0079465F mov esi, eax
        c.eax = c.esp + 0x28u;  // 00794661 lea eax, [esp+0x28]
        Push(c, c.eax);  // 00794665 push eax
        c.ecx = c.esp + 0x44u;  // 00794666 lea ecx, [esp+0x44]
        W8(c.esp + 0x3Cu, uint8_t(0xEu));  // 0079466A mov byte ptr [esp+0x3C], 0x0E
        CallAt(c, 0x00119EF0, 0x00794674);  // 0079466F call 0x00119EF0
        Push(c, c.eax);  // 00794674 push eax
        c.ecx = c.esp + 0x14u;  // 00794675 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00794679 push ecx
        c.edx = c.esp + 0x2Cu;  // 0079467A lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0079467E push edx
        W8(c.esp + 0x44u, uint8_t(0xFu));  // 0079467F mov byte ptr [esp+0x44], 0x0F
        CallAt(c, 0x0011E340, 0x00794689);  // 00794684 call 0x0011E340
        Push(c, 0x8207A0u);  // 00794689 push 0x8207A0
        Push(c, c.eax);  // 0079468E push eax
        c.eax = c.esp + 0x34u;  // 0079468F lea eax, [esp+0x34]
        Push(c, c.eax);  // 00794693 push eax
        W8(c.esp + 0x50u, uint8_t(0x10u));  // 00794694 mov byte ptr [esp+0x50], 0x10
        CallAt(c, 0x0011EEC0, 0x0079469E);  // 00794699 call 0x0011EEC0
        Push(c, c.esi);  // 0079469E push esi
        Push(c, c.eax);  // 0079469F push eax
        c.ecx = c.esp + 0x3Cu;  // 007946A0 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 007946A4 push ecx
        W8(c.esp + 0x5Cu, uint8_t(0x11u));  // 007946A5 mov byte ptr [esp+0x5C], 0x11
        CallAt(c, 0x0011E340, 0x007946AF);  // 007946AA call 0x0011E340
        Push(c, 0x810938u);  // 007946AF push 0x810938
        Push(c, c.eax);  // 007946B4 push eax
        c.edx = c.esp + 0x44u;  // 007946B5 lea edx, [esp+0x44]
        Push(c, c.edx);  // 007946B9 push edx
        W8(c.esp + 0x68u, uint8_t(0x12u));  // 007946BA mov byte ptr [esp+0x68], 0x12
        CallAt(c, 0x0011EEC0, 0x007946C4);  // 007946BF call 0x0011EEC0
        c.ecx = c.esp + 0x3Cu;  // 007946C4 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 007946C8 push ecx
        Push(c, c.eax);  // 007946C9 push eax
        c.edx = c.esp + 0x4Cu;  // 007946CA lea edx, [esp+0x4C]
        Push(c, c.edx);  // 007946CE push edx
        W8(c.esp + 0x74u, uint8_t(0x13u));  // 007946CF mov byte ptr [esp+0x74], 0x13
        CallAt(c, 0x0011E340, 0x007946D9);  // 007946D4 call 0x0011E340
        Push(c, c.eax);  // 007946D9 push eax
        W8(c.esp + 0x78u, uint8_t(0x14u));  // 007946DA mov byte ptr [esp+0x78], 0x14
        CallAt(c, 0x00660590, 0x007946E4);  // 007946DF call 0x00660590
        c.esp = c.esp + 0x40u;  // 007946E4 add esp, 0x40
        c.ecx = c.esp + 0x14u;  // 007946E7 lea ecx, [esp+0x14]
        W8(c.esp + 0x38u, uint8_t(0x13u));  // 007946EB mov byte ptr [esp+0x38], 0x13
        CallAt(c, 0x0011D640, 0x007946F5);  // 007946F0 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 007946F5 lea ecx, [esp+0x18]
        W8(c.esp + 0x38u, uint8_t(0x12u));  // 007946F9 mov byte ptr [esp+0x38], 0x12
        CallAt(c, 0x0011D640, 0x00794703);  // 007946FE call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 00794703 lea ecx, [esp+0x1C]
        W8(c.esp + 0x38u, uint8_t(0x11u));  // 00794707 mov byte ptr [esp+0x38], 0x11
        CallAt(c, 0x0011D640, 0x00794711);  // 0079470C call 0x0011D640
        c.ecx = c.esp + 0x20u;  // 00794711 lea ecx, [esp+0x20]
        W8(c.esp + 0x38u, uint8_t(0x10u));  // 00794715 mov byte ptr [esp+0x38], 0x10
        CallAt(c, 0x0011D640, 0x0079471F);  // 0079471A call 0x0011D640
        c.ecx = c.esp + 0x24u;  // 0079471F lea ecx, [esp+0x24]
        W8(c.esp + 0x38u, uint8_t(0xFu));  // 00794723 mov byte ptr [esp+0x38], 0x0F
        CallAt(c, 0x0011D640, 0x0079472D);  // 00794728 call 0x0011D640
        c.ecx = c.esp + 0x28u;  // 0079472D lea ecx, [esp+0x28]
        W8(c.esp + 0x38u, uint8_t(0xEu));  // 00794731 mov byte ptr [esp+0x38], 0x0E
        CallAt(c, 0x0011D640, 0x0079473B);  // 00794736 call 0x0011D640
        c.ecx = c.esp + 0x2Cu;  // 0079473B lea ecx, [esp+0x2C]
        W8(c.esp + 0x38u, uint8_t(0xDu));  // 0079473F mov byte ptr [esp+0x38], 0x0D
        CallAt(c, 0x0011D640, 0x00794749);  // 00794744 call 0x0011D640
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00794749 mov byte ptr [esp+0x38], bl
        c.ecx = c.esp + 0x10u;  // 0079474D lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x00794756);  // 00794751 call 0x0011D640
        goto loc_007945AD;  // 00794756 jmp 0x007945AD
    }
    c.eax = c.esp + 0x44u;  // 0079475B lea eax, [esp+0x44]
    Push(c, 0x833094u);  // 0079475F push 0x833094
    Push(c, c.eax);  // 00794764 push eax
    CallAt(c, 0x0011D7C0, 0x0079476A);  // 00794765 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0079476A add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0079476F jz 0x007947B4
        Push(c, 0x81092Cu);  // 00794771 push 0x81092C
        c.ecx = c.esp + 0x44u;  // 00794776 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x0079477F);  // 0079477A call 0x0011EB50
        c.ecx = c.esp + 0x48u;  // 0079477F lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 00794783 push ecx
        c.edx = c.esp + 0x44u;  // 00794784 lea edx, [esp+0x44]
        Push(c, c.edx);  // 00794788 push edx
        c.eax = c.esp + 0x18u;  // 00794789 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0079478D push eax
        W8(c.esp + 0x44u, uint8_t(0x5u));  // 0079478E mov byte ptr [esp+0x44], 0x05
        CallAt(c, 0x0011E340, 0x00794798);  // 00794793 call 0x0011E340
        c.esp = c.esp + 0xCu;  // 00794798 add esp, 0x0C
        Push(c, c.eax);  // 0079479B push eax
        c.ecx = c.esp + 0x10u;  // 0079479C lea ecx, [esp+0x10]
        W8(c.esp + 0x3Cu, uint8_t(0x6u));  // 007947A0 mov byte ptr [esp+0x3C], 0x06
        CallAt(c, 0x0011D600, 0x007947AA);  // 007947A5 call 0x0011D600
        W8(c.esp + 0x38u, uint8_t(0x5u));  // 007947AA mov byte ptr [esp+0x38], 0x05
        goto loc_0079458A;  // 007947AF jmp 0x0079458A
    }
    c.ecx = c.esp + 0x44u;  // 007947B4 lea ecx, [esp+0x44]
    Push(c, 0x810924u);  // 007947B8 push 0x810924
    Push(c, c.ecx);  // 007947BD push ecx
    CallAt(c, 0x0011D7C0, 0x007947C3);  // 007947BE call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007947C3 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 007947C8 jz 0x0079480D
        Push(c, 0x810918u);  // 007947CA push 0x810918
        c.ecx = c.esp + 0x44u;  // 007947CF lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x007947D8);  // 007947D3 call 0x0011EB50
        c.edx = c.esp + 0x48u;  // 007947D8 lea edx, [esp+0x48]
        Push(c, c.edx);  // 007947DC push edx
        c.eax = c.esp + 0x44u;  // 007947DD lea eax, [esp+0x44]
        Push(c, c.eax);  // 007947E1 push eax
        c.ecx = c.esp + 0x18u;  // 007947E2 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 007947E6 push ecx
        W8(c.esp + 0x44u, uint8_t(0x7u));  // 007947E7 mov byte ptr [esp+0x44], 0x07
        CallAt(c, 0x0011E340, 0x007947F1);  // 007947EC call 0x0011E340
        c.esp = c.esp + 0xCu;  // 007947F1 add esp, 0x0C
        Push(c, c.eax);  // 007947F4 push eax
        c.ecx = c.esp + 0x10u;  // 007947F5 lea ecx, [esp+0x10]
        W8(c.esp + 0x3Cu, uint8_t(0x8u));  // 007947F9 mov byte ptr [esp+0x3C], 0x08
        CallAt(c, 0x0011D600, 0x00794803);  // 007947FE call 0x0011D600
        W8(c.esp + 0x38u, uint8_t(0x7u));  // 00794803 mov byte ptr [esp+0x38], 0x07
        goto loc_0079458A;  // 00794808 jmp 0x0079458A
    }
    c.edx = c.esp + 0x44u;  // 0079480D lea edx, [esp+0x44]
    Push(c, 0x8078A8u);  // 00794811 push 0x8078A8
    Push(c, c.edx);  // 00794816 push edx
    CallAt(c, 0x0011D7C0, 0x0079481C);  // 00794817 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0079481C add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00794821 jz 0x00794866
        Push(c, 0x820794u);  // 00794823 push 0x820794
        c.ecx = c.esp + 0x44u;  // 00794828 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x00794831);  // 0079482C call 0x0011EB50
        c.eax = c.esp + 0x48u;  // 00794831 lea eax, [esp+0x48]
        Push(c, c.eax);  // 00794835 push eax
        c.ecx = c.esp + 0x44u;  // 00794836 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 0079483A push ecx
        c.edx = c.esp + 0x18u;  // 0079483B lea edx, [esp+0x18]
        Push(c, c.edx);  // 0079483F push edx
        W8(c.esp + 0x44u, uint8_t(0x9u));  // 00794840 mov byte ptr [esp+0x44], 0x09
        CallAt(c, 0x0011E340, 0x0079484A);  // 00794845 call 0x0011E340
        c.esp = c.esp + 0xCu;  // 0079484A add esp, 0x0C
        Push(c, c.eax);  // 0079484D push eax
        c.ecx = c.esp + 0x10u;  // 0079484E lea ecx, [esp+0x10]
        W8(c.esp + 0x3Cu, uint8_t(0xAu));  // 00794852 mov byte ptr [esp+0x3C], 0x0A
        CallAt(c, 0x0011D600, 0x0079485C);  // 00794857 call 0x0011D600
        W8(c.esp + 0x38u, uint8_t(0x9u));  // 0079485C mov byte ptr [esp+0x38], 0x09
        goto loc_0079458A;  // 00794861 jmp 0x0079458A
    }
    c.eax = c.esp + 0x44u;  // 00794866 lea eax, [esp+0x44]
    Push(c, 0x820788u);  // 0079486A push 0x820788
    Push(c, c.eax);  // 0079486F push eax
    CallAt(c, 0x0011D7C0, 0x00794875);  // 00794870 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00794875 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_007945AD;  // 0079487A jz 0x007945AD
    Push(c, 0x820778u);  // 00794880 push 0x820778
    c.ecx = c.esp + 0x44u;  // 00794885 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0079488E);  // 00794889 call 0x0011EB50
    c.ecx = c.esp + 0x48u;  // 0079488E lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00794892 push ecx
    c.edx = c.esp + 0x44u;  // 00794893 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00794897 push edx
    c.eax = c.esp + 0x18u;  // 00794898 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0079489C push eax
    W8(c.esp + 0x44u, uint8_t(0xBu));  // 0079489D mov byte ptr [esp+0x44], 0x0B
    CallAt(c, 0x0011E340, 0x007948A7);  // 007948A2 call 0x0011E340
    c.esp = c.esp + 0xCu;  // 007948A7 add esp, 0x0C
    Push(c, c.eax);  // 007948AA push eax
    c.ecx = c.esp + 0x10u;  // 007948AB lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0xCu));  // 007948AF mov byte ptr [esp+0x3C], 0x0C
    CallAt(c, 0x0011D600, 0x007948B9);  // 007948B4 call 0x0011D600
    W8(c.esp + 0x38u, uint8_t(0xBu));  // 007948B9 mov byte ptr [esp+0x38], 0x0B
    goto loc_0079458A;  // 007948BE jmp 0x0079458A
loc_007948C3:
    c.eax = R32(0x9220D8u);  // 007948C3 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007948CA jz 0x007948D1
        c.eax = c.eax + 0x4u;  // 007948CC add eax, 0x04
        goto loc_007948D3;  // 007948CF jmp 0x007948D3
    }
    c.eax = 0u;  // 007948D1 xor eax, eax
loc_007948D3:
    ua = c.esi; ub = R32(c.eax);
    c.ecx = c.esp + 0x40u;  // 007948D5 lea ecx, [esp+0x40]
    if (ua == ub) {  // 007948D9 jnz 0x0079492C
        Push(c, 0x82076Cu);  // 007948DB push 0x82076C
        CallAt(c, 0x0011EB50, 0x007948E5);  // 007948E0 call 0x0011EB50
        c.eax = c.esp + 0x48u;  // 007948E5 lea eax, [esp+0x48]
        Push(c, c.eax);  // 007948E9 push eax
        c.ecx = c.esp + 0x44u;  // 007948EA lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 007948EE push ecx
        c.edx = c.esp + 0x34u;  // 007948EF lea edx, [esp+0x34]
        Push(c, c.edx);  // 007948F3 push edx
        W8(c.esp + 0x44u, uint8_t(0x15u));  // 007948F4 mov byte ptr [esp+0x44], 0x15
        CallAt(c, 0x0011E340, 0x007948FE);  // 007948F9 call 0x0011E340
        Push(c, c.eax);  // 007948FE push eax
        W8(c.esp + 0x48u, uint8_t(0x16u));  // 007948FF mov byte ptr [esp+0x48], 0x16
        CallAt(c, 0x00660590, 0x00794909);  // 00794904 call 0x00660590
        c.esp = c.esp + 0x10u;  // 00794909 add esp, 0x10
        c.ecx = c.esp + 0x2Cu;  // 0079490C lea ecx, [esp+0x2C]
        W8(c.esp + 0x38u, uint8_t(0x15u));  // 00794910 mov byte ptr [esp+0x38], 0x15
        CallAt(c, 0x0011D640, 0x0079491A);  // 00794915 call 0x0011D640
        c.ecx = c.esp + 0x40u;  // 0079491A lea ecx, [esp+0x40]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0079491E mov byte ptr [esp+0x38], bl
        CallAt(c, 0x0011D640, 0x00794927);  // 00794922 call 0x0011D640
        goto loc_007945AD;  // 00794927 jmp 0x007945AD
    }
    c.eax = c.esp + 0x20u;  // 0079492C lea eax, [esp+0x20]
    Push(c, c.eax);  // 00794930 push eax
    CallAt(c, 0x0011CAE0, 0x00794936);  // 00794931 call 0x0011CAE0
    Push(c, 0x810938u);  // 00794936 push 0x810938
    Push(c, c.eax);  // 0079493B push eax
    c.ecx = c.esp + 0x2Cu;  // 0079493C lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00794940 push ecx
    W8(c.esp + 0x44u, uint8_t(0x17u));  // 00794941 mov byte ptr [esp+0x44], 0x17
    CallAt(c, 0x0011EEC0, 0x0079494B);  // 00794946 call 0x0011EEC0
    c.edx = c.esp + 0x18u;  // 0079494B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0079494F push edx
    Push(c, c.eax);  // 00794950 push eax
    c.eax = c.esp + 0x3Cu;  // 00794951 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00794955 push eax
    W8(c.esp + 0x50u, uint8_t(0x18u));  // 00794956 mov byte ptr [esp+0x50], 0x18
    CallAt(c, 0x0011E340, 0x00794960);  // 0079495B call 0x0011E340
    Push(c, c.eax);  // 00794960 push eax
    W8(c.esp + 0x54u, uint8_t(0x19u));  // 00794961 mov byte ptr [esp+0x54], 0x19
    CallAt(c, 0x00660590, 0x0079496B);  // 00794966 call 0x00660590
    c.esp = c.esp + 0x1Cu;  // 0079496B add esp, 0x1C
    c.ecx = c.esp + 0x28u;  // 0079496E lea ecx, [esp+0x28]
    W8(c.esp + 0x38u, uint8_t(0x18u));  // 00794972 mov byte ptr [esp+0x38], 0x18
    CallAt(c, 0x0011D640, 0x0079497C);  // 00794977 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0079497C lea ecx, [esp+0x24]
    W8(c.esp + 0x38u, uint8_t(0x17u));  // 00794980 mov byte ptr [esp+0x38], 0x17
    CallAt(c, 0x0011D640, 0x0079498A);  // 00794985 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0079498A lea ecx, [esp+0x20]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0079498E mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00794997);  // 00794992 call 0x0011D640
    goto loc_007945AD;  // 00794997 jmp 0x007945AD
}

// BroLvl_drageeth_SetCrewTags (007A2520): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x1C20); the texts tag_leader, ejecter, tag_loader, loader, tag_passer, passer; calls ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_SetText, ScrField_Slot_62BEA65, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr; the script interface's 0x9224F4 (the same code as BroLvl_tunisia_SetCrewTags, 0x004DB660, of TUNISIA)
void BroLvl_drageeth_SetCrewTags(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0xCu);  // 007A2520 mov eax, [esp+0x0C]
    c.esp = c.esp - 0x18u;  // 007A2524 sub esp, 0x18
    ua = c.eax;
    Push(c, c.ebx);  // 007A2529 push ebx
    Push(c, c.esi);  // 007A252A push esi
    Push(c, c.edi);  // 007A252B push edi
    if (ua == 0) {  // 007A252C jnz 0x007A273E
        c.esi = R32(c.esp + 0x28u);  // 007A2532 mov esi, [esp+0x28]
        Push(c, 0x7FF398u);  // 007A2536 push 0x7FF398
        Push(c, c.esi);  // 007A253B push esi
        CallAt(c, 0x0011DB20, 0x007A2541);  // 007A253C call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007A2541 add esp, 0x04
        if (c.eax == 0) {  // 007A2546 jnz 0x007A254D
            c.eax = 0x922E94u;  // 007A2548 mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 007A254D push 0x1B231515
        c.ecx = c.eax;  // 007A2552 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x007A2559);  // 007A2554 call 0x00458DA0
        c.ecx = c.eax;  // 007A2559 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x007A2560);  // 007A255B call 0x0011DD20
        Push(c, 0x7FF390u);  // 007A2560 push 0x7FF390
        Push(c, c.ecx);  // 007A2565 push ecx
        c.eax = c.esp;  // 007A2566 mov eax, esp
        W32(c.eax, c.esi);  // 007A2568 mov [eax], esi
        CallAt(c, 0x0012C840, 0x007A256F);  // 007A256A call 0x0012C840
        c.esp = c.esp + 0x4u;  // 007A256F add esp, 0x04
        c.ecx = c.eax;  // 007A2572 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x007A2579);  // 007A2574 call 0x0011DD20
        c.eax = c.esp + 0x30u;  // 007A2579 lea eax, [esp+0x30]
        Push(c, c.eax);  // 007A257D push eax
        Push(c, c.esi);  // 007A257E push esi
        W32(c.esp + 0x38u, 0xE2651DF9u);  // 007A257F mov dword ptr [esp+0x38], 0xE2651DF9
        CallAt(c, 0x0011DB20, 0x007A258C);  // 007A2587 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007A258C add esp, 0x04
        if (c.eax == 0) {  // 007A2591 jnz 0x007A2598
            c.eax = 0x922E94u;  // 007A2593 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 007A2598 push 0xCBA2ABE2
        c.ecx = c.eax;  // 007A259D mov ecx, eax
        CallAt(c, 0x004E9B30, 0x007A25A4);  // 007A259F call 0x004E9B30
        c.ecx = c.eax;  // 007A25A4 mov ecx, eax
        CallAt(c, 0x00461030, 0x007A25AB);  // 007A25A6 call 0x00461030
        c.ecx = R32(0x8CD260u);  // 007A25AB mov ecx, [0x008CD260]
        c.edx = c.esp + 0x30u;  // 007A25B1 lea edx, [esp+0x30]
        Push(c, c.edx);  // 007A25B5 push edx
        Push(c, c.esi);  // 007A25B6 push esi
        W32(c.eax, c.ecx);  // 007A25B7 mov [eax], ecx
        W32(c.esp + 0x38u, 0x3BDA2Eu);  // 007A25B9 mov dword ptr [esp+0x38], 0x3BDA2E
        CallAt(c, 0x0011DB20, 0x007A25C6);  // 007A25C1 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007A25C6 add esp, 0x04
        if (c.eax == 0) {  // 007A25CB jnz 0x007A25D2
            c.eax = 0x922E94u;  // 007A25CD mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 007A25D2 push 0xCBA2ABE2
        c.ecx = c.eax;  // 007A25D7 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x007A25DE);  // 007A25D9 call 0x004E9B30
        c.ecx = c.eax;  // 007A25DE mov ecx, eax
        CallAt(c, 0x00461030, 0x007A25E5);  // 007A25E0 call 0x00461030
        c.ecx = R32(0x8CD278u);  // 007A25E5 mov ecx, [0x008CD278]
        c.edx = c.esp + 0x30u;  // 007A25EB lea edx, [esp+0x30]
        Push(c, c.edx);  // 007A25EF push edx
        Push(c, c.esi);  // 007A25F0 push esi
        W32(c.eax, c.ecx);  // 007A25F1 mov [eax], ecx
        W32(c.esp + 0x38u, 0x32AA25u);  // 007A25F3 mov dword ptr [esp+0x38], 0x32AA25
        CallAt(c, 0x0011DB20, 0x007A2600);  // 007A25FB call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007A2600 add esp, 0x04
        if (c.eax == 0) {  // 007A2605 jnz 0x007A260C
            c.eax = 0x922E94u;  // 007A2607 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 007A260C push 0xCBA2ABE2
        c.ecx = c.eax;  // 007A2611 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x007A2618);  // 007A2613 call 0x004E9B30
        c.ecx = c.eax;  // 007A2618 mov ecx, eax
        CallAt(c, 0x00461030, 0x007A261F);  // 007A261A call 0x00461030
        c.ecx = R32(0x8CD23Cu);  // 007A261F mov ecx, [0x008CD23C]
        c.edx = c.esp + 0x30u;  // 007A2625 lea edx, [esp+0x30]
        Push(c, c.edx);  // 007A2629 push edx
        Push(c, c.esi);  // 007A262A push esi
        W32(c.eax, c.ecx);  // 007A262B mov [eax], ecx
        W32(c.esp + 0x38u, 0x351DE5u);  // 007A262D mov dword ptr [esp+0x38], 0x351DE5
        CallAt(c, 0x0011DB20, 0x007A263A);  // 007A2635 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007A263A add esp, 0x04
        if (c.eax == 0) {  // 007A263F jnz 0x007A2646
            c.eax = 0x922E94u;  // 007A2641 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 007A2646 push 0xCBA2ABE2
        c.ecx = c.eax;  // 007A264B mov ecx, eax
        CallAt(c, 0x004E9B30, 0x007A2652);  // 007A264D call 0x004E9B30
        c.ecx = c.eax;  // 007A2652 mov ecx, eax
        CallAt(c, 0x00461030, 0x007A2659);  // 007A2654 call 0x00461030
        c.ecx = R32(0x8CD254u);  // 007A2659 mov ecx, [0x008CD254]
        c.edx = c.esp + 0x30u;  // 007A265F lea edx, [esp+0x30]
        Push(c, c.edx);  // 007A2663 push edx
        Push(c, c.esi);  // 007A2664 push esi
        W32(c.eax, c.ecx);  // 007A2665 mov [eax], ecx
        W32(c.esp + 0x38u, 0xEF455C08u);  // 007A2667 mov dword ptr [esp+0x38], 0xEF455C08
        CallAt(c, 0x0011DB20, 0x007A2674);  // 007A266F call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007A2674 add esp, 0x04
        if (c.eax == 0) {  // 007A2679 jnz 0x007A2680
            c.eax = 0x922E94u;  // 007A267B mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 007A2680 push 0xCBA2ABE2
        c.ecx = c.eax;  // 007A2685 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x007A268C);  // 007A2687 call 0x004E9B30
        c.ecx = c.eax;  // 007A268C mov ecx, eax
        CallAt(c, 0x00461030, 0x007A2693);  // 007A268E call 0x00461030
        c.ecx = R32(0x8CD290u);  // 007A2693 mov ecx, [0x008CD290]
        c.ebx = R32(c.esp + 0x2Cu);  // 007A2699 mov ebx, [esp+0x2C]
        Push(c, c.ebx);  // 007A269D push ebx
        W32(c.eax, c.ecx);  // 007A269E mov [eax], ecx
        CallAt(c, 0x0011DB20, 0x007A26A5);  // 007A26A0 call 0x0011DB20
        c.edi = c.eax;  // 007A26A5 mov edi, eax
        c.esp = c.esp + 0x4u;  // 007A26A7 add esp, 0x04
        if (c.edi == 0) {  // 007A26AC jnz 0x007A26B3
            c.edi = 0x922E94u;  // 007A26AE mov edi, 0x922E94
        }
        Push(c, 0xCC9734DCu);  // 007A26B3 push 0xCC9734DC
        c.ecx = c.edi;  // 007A26B8 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x007A26BF);  // 007A26BA call 0x0011DB70
        if (c.eax == 0) {  // 007A26C1 jnz 0x007A26D8
            c.edx = c.esp + 0x30u;  // 007A26C3 lea edx, [esp+0x30]
            Push(c, c.edx);  // 007A26C7 push edx
            Push(c, 0xCC9734DCu);  // 007A26C8 push 0xCC9734DC
            c.ecx = c.edi;  // 007A26CD mov ecx, edi
            W32(c.esp + 0x38u, c.eax);  // 007A26CF mov [esp+0x38], eax
            CallAt(c, 0x00458E10, 0x007A26D8);  // 007A26D3 call 0x00458E10
        }
        c.xmm[0] = X86Xmm{};  // 007A26D8 xorps xmm0, xmm0
        Push(c, c.esi);  // 007A26DB push esi
        W32(c.eax, c.esi);  // 007A26DC mov [eax], esi
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 007A26DE movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007A26E4 movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007A26EA movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007A26F0 movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007A26F6 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007A26FC movss [esp+0x24], xmm0
        CallAt(c, 0x0011DB20, 0x007A2707);  // 007A2702 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007A2707 add esp, 0x04
        if (c.eax == 0) {  // 007A270C jnz 0x007A2713
            c.eax = 0x922E94u;  // 007A270E mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 007A2713 push 0x1B231515
        c.ecx = c.eax;  // 007A2718 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x007A271F);  // 007A271A call 0x00458DA0
        Push(c, 0x0u);  // 007A271F push 0x00
        c.ecx = c.esp + 0x10u;  // 007A2721 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 007A2725 push ecx
        c.edx = c.esp + 0x20u;  // 007A2726 lea edx, [esp+0x20]
        Push(c, c.edx);  // 007A272A push edx
        Push(c, c.eax);  // 007A272B push eax
        Push(c, c.ebx);  // 007A272C push ebx
        Push(c, c.esi);  // 007A272D push esi
        CallAt(c, R32(0x9224F4u), 0x007A2734);  // 007A272E call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 007A2734 add esp, 0x18
        c.edi = Pop(c);  // 007A2737 pop edi
        c.esi = Pop(c);  // 007A2738 pop esi
        c.ebx = Pop(c);  // 007A2739 pop ebx
        c.esp = c.esp + 0x18u;  // 007A273A add esp, 0x18
        return Ret(c);  // 007A273D ret
    }
    if (c.eax == 0x1u) {  // 007A2741 jnz 0x007A28B3
        c.esi = R32(c.esp + 0x28u);  // 007A2747 mov esi, [esp+0x28]
        Push(c, 0x7FF384u);  // 007A274B push 0x7FF384
        Push(c, c.esi);  // 007A2750 push esi
        CallAt(c, 0x0011DB20, 0x007A2756);  // 007A2751 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007A2756 add esp, 0x04
        if (c.eax == 0) {  // 007A275B jnz 0x007A2762
            c.eax = 0x922E94u;  // 007A275D mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 007A2762 push 0x1B231515
        c.ecx = c.eax;  // 007A2767 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x007A276E);  // 007A2769 call 0x00458DA0
        c.ecx = c.eax;  // 007A276E mov ecx, eax
        CallAt(c, 0x0011DD20, 0x007A2775);  // 007A2770 call 0x0011DD20
        Push(c, 0x7FF37Cu);  // 007A2775 push 0x7FF37C
        Push(c, c.ecx);  // 007A277A push ecx
        c.eax = c.esp;  // 007A277B mov eax, esp
        W32(c.eax, c.esi);  // 007A277D mov [eax], esi
        CallAt(c, 0x0012C840, 0x007A2784);  // 007A277F call 0x0012C840
        c.esp = c.esp + 0x4u;  // 007A2784 add esp, 0x04
        c.ecx = c.eax;  // 007A2787 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x007A278E);  // 007A2789 call 0x0011DD20
        c.eax = c.esp + 0x30u;  // 007A278E lea eax, [esp+0x30]
        Push(c, c.eax);  // 007A2792 push eax
        Push(c, c.esi);  // 007A2793 push esi
        W32(c.esp + 0x38u, 0xE2651DF9u);  // 007A2794 mov dword ptr [esp+0x38], 0xE2651DF9
        CallAt(c, 0x0011DB20, 0x007A27A1);  // 007A279C call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007A27A1 add esp, 0x04
        if (c.eax == 0) {  // 007A27A6 jnz 0x007A27AD
            c.eax = 0x922E94u;  // 007A27A8 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 007A27AD push 0xCBA2ABE2
        c.ecx = c.eax;  // 007A27B2 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x007A27B9);  // 007A27B4 call 0x004E9B30
        c.ecx = c.eax;  // 007A27B9 mov ecx, eax
        CallAt(c, 0x00461030, 0x007A27C0);  // 007A27BB call 0x00461030
        c.ecx = R32(0x8CD314u);  // 007A27C0 mov ecx, [0x008CD314]
        c.edx = c.esp + 0x30u;  // 007A27C6 lea edx, [esp+0x30]
        Push(c, c.edx);  // 007A27CA push edx
        Push(c, c.esi);  // 007A27CB push esi
        W32(c.eax, c.ecx);  // 007A27CC mov [eax], ecx
        W32(c.esp + 0x38u, 0x3BDA2Eu);  // 007A27CE mov dword ptr [esp+0x38], 0x3BDA2E
        CallAt(c, 0x0011DB20, 0x007A27DB);  // 007A27D6 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007A27DB add esp, 0x04
        if (c.eax == 0) {  // 007A27E0 jnz 0x007A27E7
            c.eax = 0x922E94u;  // 007A27E2 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 007A27E7 push 0xCBA2ABE2
        c.ecx = c.eax;  // 007A27EC mov ecx, eax
        CallAt(c, 0x004E9B30, 0x007A27F3);  // 007A27EE call 0x004E9B30
        c.ecx = c.eax;  // 007A27F3 mov ecx, eax
        CallAt(c, 0x00461030, 0x007A27FA);  // 007A27F5 call 0x00461030
        c.ecx = R32(0x8CD32Cu);  // 007A27FA mov ecx, [0x008CD32C]
        c.edx = c.esp + 0x30u;  // 007A2800 lea edx, [esp+0x30]
        Push(c, c.edx);  // 007A2804 push edx
        Push(c, c.esi);  // 007A2805 push esi
        W32(c.eax, c.ecx);  // 007A2806 mov [eax], ecx
        W32(c.esp + 0x38u, 0x32AA25u);  // 007A2808 mov dword ptr [esp+0x38], 0x32AA25
        CallAt(c, 0x0011DB20, 0x007A2815);  // 007A2810 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007A2815 add esp, 0x04
        if (c.eax == 0) {  // 007A281A jnz 0x007A2821
            c.eax = 0x922E94u;  // 007A281C mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 007A2821 push 0xCBA2ABE2
        c.ecx = c.eax;  // 007A2826 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x007A282D);  // 007A2828 call 0x004E9B30
        c.ecx = c.eax;  // 007A282D mov ecx, eax
        CallAt(c, 0x00461030, 0x007A2834);  // 007A282F call 0x00461030
        c.ecx = R32(0x8CD2F0u);  // 007A2834 mov ecx, [0x008CD2F0]
        c.edx = c.esp + 0x30u;  // 007A283A lea edx, [esp+0x30]
        Push(c, c.edx);  // 007A283E push edx
        Push(c, c.esi);  // 007A283F push esi
        W32(c.eax, c.ecx);  // 007A2840 mov [eax], ecx
        W32(c.esp + 0x38u, 0x351DE5u);  // 007A2842 mov dword ptr [esp+0x38], 0x351DE5
        CallAt(c, 0x0011DB20, 0x007A284F);  // 007A284A call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007A284F add esp, 0x04
        if (c.eax == 0) {  // 007A2854 jnz 0x007A285B
            c.eax = 0x922E94u;  // 007A2856 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 007A285B push 0xCBA2ABE2
        c.ecx = c.eax;  // 007A2860 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x007A2867);  // 007A2862 call 0x004E9B30
        c.ecx = c.eax;  // 007A2867 mov ecx, eax
        CallAt(c, 0x00461030, 0x007A286E);  // 007A2869 call 0x00461030
        c.ecx = R32(0x8CD308u);  // 007A286E mov ecx, [0x008CD308]
        c.edx = c.esp + 0x30u;  // 007A2874 lea edx, [esp+0x30]
        Push(c, c.edx);  // 007A2878 push edx
        Push(c, c.esi);  // 007A2879 push esi
        W32(c.eax, c.ecx);  // 007A287A mov [eax], ecx
        W32(c.esp + 0x38u, 0xEF455C08u);  // 007A287C mov dword ptr [esp+0x38], 0xEF455C08
        CallAt(c, 0x0011DB20, 0x007A2889);  // 007A2884 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007A2889 add esp, 0x04
        if (c.eax == 0) {  // 007A288E jnz 0x007A2895
            c.eax = 0x922E94u;  // 007A2890 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 007A2895 push 0xCBA2ABE2
        c.ecx = c.eax;  // 007A289A mov ecx, eax
        CallAt(c, 0x004E9B30, 0x007A28A1);  // 007A289C call 0x004E9B30
        c.ecx = c.eax;  // 007A28A1 mov ecx, eax
        CallAt(c, 0x00461030, 0x007A28A8);  // 007A28A3 call 0x00461030
        c.ecx = R32(0x8CD344u);  // 007A28A8 mov ecx, [0x008CD344]
        goto loc_007A2A23;  // 007A28AE jmp 0x007A2A23
    }
    if (c.eax != 0x2u) goto loc_007A2A86;  // 007A28B6 jnz 0x007A2A86
    c.esi = R32(c.esp + 0x28u);  // 007A28BC mov esi, [esp+0x28]
    Push(c, 0x7FF370u);  // 007A28C0 push 0x7FF370
    Push(c, c.esi);  // 007A28C5 push esi
    CallAt(c, 0x0011DB20, 0x007A28CB);  // 007A28C6 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A28CB add esp, 0x04
    if (c.eax == 0) {  // 007A28D0 jnz 0x007A28D7
        c.eax = 0x922E94u;  // 007A28D2 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 007A28D7 push 0x1B231515
    c.ecx = c.eax;  // 007A28DC mov ecx, eax
    CallAt(c, 0x00458DA0, 0x007A28E3);  // 007A28DE call 0x00458DA0
    c.ecx = c.eax;  // 007A28E3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x007A28EA);  // 007A28E5 call 0x0011DD20
    Push(c, 0x7FF368u);  // 007A28EA push 0x7FF368
    Push(c, c.ecx);  // 007A28EF push ecx
    c.eax = c.esp;  // 007A28F0 mov eax, esp
    W32(c.eax, c.esi);  // 007A28F2 mov [eax], esi
    CallAt(c, 0x0012C840, 0x007A28F9);  // 007A28F4 call 0x0012C840
    c.esp = c.esp + 0x4u;  // 007A28F9 add esp, 0x04
    c.ecx = c.eax;  // 007A28FC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x007A2903);  // 007A28FE call 0x0011DD20
    c.eax = c.esp + 0x30u;  // 007A2903 lea eax, [esp+0x30]
    Push(c, c.eax);  // 007A2907 push eax
    Push(c, c.esi);  // 007A2908 push esi
    W32(c.esp + 0x38u, 0xE2651DF9u);  // 007A2909 mov dword ptr [esp+0x38], 0xE2651DF9
    CallAt(c, 0x0011DB20, 0x007A2916);  // 007A2911 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A2916 add esp, 0x04
    if (c.eax == 0) {  // 007A291B jnz 0x007A2922
        c.eax = 0x922E94u;  // 007A291D mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 007A2922 push 0xCBA2ABE2
    c.ecx = c.eax;  // 007A2927 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x007A292E);  // 007A2929 call 0x004E9B30
    c.ecx = c.eax;  // 007A292E mov ecx, eax
    CallAt(c, 0x00461030, 0x007A2935);  // 007A2930 call 0x00461030
    c.ecx = R32(0x8CD368u);  // 007A2935 mov ecx, [0x008CD368]
    c.edx = c.esp + 0x30u;  // 007A293B lea edx, [esp+0x30]
    Push(c, c.edx);  // 007A293F push edx
    Push(c, c.esi);  // 007A2940 push esi
    W32(c.eax, c.ecx);  // 007A2941 mov [eax], ecx
    W32(c.esp + 0x38u, 0x3BDA2Eu);  // 007A2943 mov dword ptr [esp+0x38], 0x3BDA2E
    CallAt(c, 0x0011DB20, 0x007A2950);  // 007A294B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A2950 add esp, 0x04
    if (c.eax == 0) {  // 007A2955 jnz 0x007A295C
        c.eax = 0x922E94u;  // 007A2957 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 007A295C push 0xCBA2ABE2
    c.ecx = c.eax;  // 007A2961 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x007A2968);  // 007A2963 call 0x004E9B30
    c.ecx = c.eax;  // 007A2968 mov ecx, eax
    CallAt(c, 0x00461030, 0x007A296F);  // 007A296A call 0x00461030
    c.ecx = R32(0x8CD374u);  // 007A296F mov ecx, [0x008CD374]
    c.edx = c.esp + 0x30u;  // 007A2975 lea edx, [esp+0x30]
    Push(c, c.edx);  // 007A2979 push edx
    Push(c, c.esi);  // 007A297A push esi
    W32(c.eax, c.ecx);  // 007A297B mov [eax], ecx
    W32(c.esp + 0x38u, 0x32AA25u);  // 007A297D mov dword ptr [esp+0x38], 0x32AA25
    CallAt(c, 0x0011DB20, 0x007A298A);  // 007A2985 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A298A add esp, 0x04
    if (c.eax == 0) {  // 007A298F jnz 0x007A2996
        c.eax = 0x922E94u;  // 007A2991 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 007A2996 push 0xCBA2ABE2
    c.ecx = c.eax;  // 007A299B mov ecx, eax
    CallAt(c, 0x004E9B30, 0x007A29A2);  // 007A299D call 0x004E9B30
    c.ecx = c.eax;  // 007A29A2 mov ecx, eax
    CallAt(c, 0x00461030, 0x007A29A9);  // 007A29A4 call 0x00461030
    c.ecx = R32(0x8CD350u);  // 007A29A9 mov ecx, [0x008CD350]
    c.edx = c.esp + 0x30u;  // 007A29AF lea edx, [esp+0x30]
    Push(c, c.edx);  // 007A29B3 push edx
    Push(c, c.esi);  // 007A29B4 push esi
    W32(c.eax, c.ecx);  // 007A29B5 mov [eax], ecx
    W32(c.esp + 0x38u, 0x351DE5u);  // 007A29B7 mov dword ptr [esp+0x38], 0x351DE5
    CallAt(c, 0x0011DB20, 0x007A29C4);  // 007A29BF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A29C4 add esp, 0x04
    if (c.eax == 0) {  // 007A29C9 jnz 0x007A29D0
        c.eax = 0x922E94u;  // 007A29CB mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 007A29D0 push 0xCBA2ABE2
    c.ecx = c.eax;  // 007A29D5 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x007A29DC);  // 007A29D7 call 0x004E9B30
    c.ecx = c.eax;  // 007A29DC mov ecx, eax
    CallAt(c, 0x00461030, 0x007A29E3);  // 007A29DE call 0x00461030
    c.ecx = R32(0x8CD35Cu);  // 007A29E3 mov ecx, [0x008CD35C]
    c.edx = c.esp + 0x30u;  // 007A29E9 lea edx, [esp+0x30]
    Push(c, c.edx);  // 007A29ED push edx
    Push(c, c.esi);  // 007A29EE push esi
    W32(c.eax, c.ecx);  // 007A29EF mov [eax], ecx
    W32(c.esp + 0x38u, 0xEF455C08u);  // 007A29F1 mov dword ptr [esp+0x38], 0xEF455C08
    CallAt(c, 0x0011DB20, 0x007A29FE);  // 007A29F9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A29FE add esp, 0x04
    if (c.eax == 0) {  // 007A2A03 jnz 0x007A2A0A
        c.eax = 0x922E94u;  // 007A2A05 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 007A2A0A push 0xCBA2ABE2
    c.ecx = c.eax;  // 007A2A0F mov ecx, eax
    CallAt(c, 0x004E9B30, 0x007A2A16);  // 007A2A11 call 0x004E9B30
    c.ecx = c.eax;  // 007A2A16 mov ecx, eax
    CallAt(c, 0x00461030, 0x007A2A1D);  // 007A2A18 call 0x00461030
    c.ecx = R32(0x8CD380u);  // 007A2A1D mov ecx, [0x008CD380]
loc_007A2A23:
    c.xmm[0] = X86Xmm{};  // 007A2A23 xorps xmm0, xmm0
    Push(c, c.esi);  // 007A2A26 push esi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007A2A27 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007A2A2D movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 007A2A33 movss [esp+0x10], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007A2A39 movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007A2A3F movss [esp+0x20], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007A2A45 movss [esp+0x1C], xmm0
    W32(c.eax, c.ecx);  // 007A2A4B mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x007A2A52);  // 007A2A4D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A2A52 add esp, 0x04
    if (c.eax == 0) {  // 007A2A57 jnz 0x007A2A5E
        c.eax = 0x922E94u;  // 007A2A59 mov eax, 0x922E94
    }
    c.ecx = c.eax;  // 007A2A5E mov ecx, eax
    Push(c, 0x1B231515u);  // 007A2A60 push 0x1B231515
    CallAt(c, 0x00458DA0, 0x007A2A6A);  // 007A2A65 call 0x00458DA0
    Push(c, 0x0u);  // 007A2A6A push 0x00
    c.edx = c.esp + 0x1Cu;  // 007A2A6C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007A2A70 push edx
    c.edx = R32(c.esp + 0x34u);  // 007A2A71 mov edx, [esp+0x34]
    c.ecx = c.esp + 0x14u;  // 007A2A75 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007A2A79 push ecx
    Push(c, c.eax);  // 007A2A7A push eax
    Push(c, c.edx);  // 007A2A7B push edx
    Push(c, c.esi);  // 007A2A7C push esi
    CallAt(c, R32(0x9224F4u), 0x007A2A83);  // 007A2A7D call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 007A2A83 add esp, 0x18
loc_007A2A86:
    c.edi = Pop(c);  // 007A2A86 pop edi
    c.esi = Pop(c);  // 007A2A87 pop esi
    c.ebx = Pop(c);  // 007A2A88 pop ebx
    c.esp = c.esp + 0x18u;  // 007A2A89 add esp, 0x18
    return Ret(c);  // 007A2A8C ret
}

// BroLvl_piano_lupo_Event6StartTail_DRAGEETH (007A1EE6): a piece of BroLvl_piano_lupo_Event6Start (+0x376); calls ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, Vec3_SetScaled, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrHandle_GetString2B48, ScriptString_Release; the script interface's 0x922928, 0x922B20, 0x922268, 0x922284, 0x922290, 0x9221C4, 0x922540, 0x922214, 0x92216C; a loop (the same code as BroLvl_piano_lupo_Event6StartTail, 0x006453F6, of PIANLUPO)
void BroLvl_piano_lupo_Event6StartTail_DRAGEETH(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    goto loc_007A1EE6;
loc_007A1EB8:
    Push(c, 0xCu);  // 007A1EB8 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A1EC0);  // 007A1EBA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A1EC0 add esp, 0x04
    if (c.eax == 0) goto loc_007A24EF;  // 007A1EC5 jz 0x007A24EF
    W32(c.eax, 0x7F5BA0u);  // 007A1ECB mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x79FAE0u);  // 007A1ED1 mov dword ptr [eax+0x04], 0x79FAE0
    W32(c.eax + 0x8u, c.ebp);  // 007A1ED8 mov [eax+0x08], ebp
    goto loc_007A24F1;  // 007A1EDB jmp 0x007A24F1
loc_007A1EE0:
    c.ebx = R32(c.esp + 0x14u);  // 007A1EE0 mov ebx, [esp+0x14]
    goto loc_007A1EF0;  // 007A1EE4 jmp 0x007A1EF0
loc_007A1EE6:
    c.esp = c.esp;  // 007A1EE6 lea esp, [esp]
    c.ecx = c.ecx;  // 007A1EED lea ecx, [ecx]
loc_007A1EF0:
    c.ebp = R32(c.esp + 0xF4u);  // 007A1EF0 mov ebp, [esp+0xF4]
    Push(c, c.ebp);  // 007A1EF7 push ebp
    CallAt(c, 0x0011DB20, 0x007A1EFD);  // 007A1EF8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A1EFD add esp, 0x04
    if (c.eax == 0) {  // 007A1F02 jnz 0x007A1F09
        c.eax = 0x922E94u;  // 007A1F04 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A1F09 push 0x1CD93
    c.ecx = c.eax;  // 007A1F0E mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A1F15);  // 007A1F10 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 007A1F15 mov esi, [eax+0x08]
    Push(c, c.ebp);  // 007A1F18 push ebp
    CallAt(c, 0x0011DB20, 0x007A1F1E);  // 007A1F19 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A1F1E add esp, 0x04
    if (c.eax == 0) {  // 007A1F23 jnz 0x007A1F2A
        c.eax = 0x922E94u;  // 007A1F25 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A1F2A push 0x1CD93
    c.ecx = c.eax;  // 007A1F2F mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A1F36);  // 007A1F31 call 0x00602A40
    c.edi = c.eax;  // 007A1F36 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 007A1F38 mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 007A1F3B dec esi
    if (c.esi < c.eax) {  // 007A1F3E jnb 0x007A1F4A
        c.edx = R32(c.edi);  // 007A1F40 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 007A1F42 lea ecx, [esi+esi*2]
        c.esi = c.edx + c.ecx * 4;  // 007A1F45 lea esi, [edx+ecx*4]
        goto loc_007A1F61;  // 007A1F48 jmp 0x007A1F61
    }
    c.eax = c.esi + 0x4u;  // 007A1F4A lea eax, [esi+0x04]
    Push(c, c.eax);  // 007A1F4D push eax
    c.ecx = c.esi + 0x1u;  // 007A1F4E lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 007A1F51 push ecx
    c.ecx = c.edi;  // 007A1F52 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x007A1F59);  // 007A1F54 call 0x0045CDE0
    c.eax = R32(c.edi);  // 007A1F59 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 007A1F5B lea edx, [esi+esi*2]
    c.esi = c.eax + c.edx * 4;  // 007A1F5E lea esi, [eax+edx*4]
loc_007A1F61:
    c.ecx = c.esp + 0xB4u;  // 007A1F61 lea ecx, [esp+0xB4]
    Push(c, c.ebx);  // 007A1F68 push ebx
    Push(c, c.ecx);  // 007A1F69 push ecx
    CallAt(c, R32(0x922B20u), 0x007A1F70);  // 007A1F6A call [0x00922B20]
    c.edx = R32(c.eax);  // 007A1F70 mov edx, [eax]
    W32(c.esp + 0x94u, c.edx);  // 007A1F72 mov [esp+0x94], edx
    c.ecx = R32(c.eax + 0x4u);  // 007A1F79 mov ecx, [eax+0x04]
    W32(c.esp + 0x98u, c.ecx);  // 007A1F7C mov [esp+0x98], ecx
    c.edx = R32(c.eax + 0x8u);  // 007A1F83 mov edx, [eax+0x08]
    c.eax = c.esp + 0x94u;  // 007A1F86 lea eax, [esp+0x94]
    Push(c, c.esi);  // 007A1F8D push esi
    Push(c, c.eax);  // 007A1F8E push eax
    W32(c.esp + 0xA4u, c.edx);  // 007A1F8F mov [esp+0xA4], edx
    CallAt(c, R32(0x922268u), 0x007A1F9C);  // 007A1F96 call [0x00922268]
    FstpF(c, c.esp + 0x48u);  // 007A1F9C fstp [esp+0x48]
    Push(c, c.ebp);  // 007A1FA0 push ebp
    CallAt(c, 0x0011DB20, 0x007A1FA6);  // 007A1FA1 call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 007A1FA6 add esp, 0x14
    if (c.eax == 0) {  // 007A1FAB jnz 0x007A1FB2
        c.eax = 0x922E94u;  // 007A1FAD mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A1FB2 push 0x1CD93
    c.ecx = c.eax;  // 007A1FB7 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A1FBE);  // 007A1FB9 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 007A1FBE mov esi, [eax+0x08]
    Push(c, c.ebp);  // 007A1FC1 push ebp
    CallAt(c, 0x0011DB20, 0x007A1FC7);  // 007A1FC2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A1FC7 add esp, 0x04
    if (c.eax == 0) {  // 007A1FCC jnz 0x007A1FD3
        c.eax = 0x922E94u;  // 007A1FCE mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A1FD3 push 0x1CD93
    c.ecx = c.eax;  // 007A1FD8 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A1FDF);  // 007A1FDA call 0x00602A40
    c.edi = c.eax;  // 007A1FDF mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 007A1FE1 mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 007A1FE4 dec esi
    if (c.esi < c.eax) {  // 007A1FE7 jnb 0x007A1FF3
        c.edx = R32(c.edi);  // 007A1FE9 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 007A1FEB lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 007A1FEE lea eax, [edx+ecx*4]
        goto loc_007A200A;  // 007A1FF1 jmp 0x007A200A
    }
    c.eax = c.esi + 0x4u;  // 007A1FF3 lea eax, [esi+0x04]
    Push(c, c.eax);  // 007A1FF6 push eax
    c.ecx = c.esi + 0x1u;  // 007A1FF7 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 007A1FFA push ecx
    c.ecx = c.edi;  // 007A1FFB mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x007A2002);  // 007A1FFD call 0x0045CDE0
    c.eax = R32(c.edi);  // 007A2002 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 007A2004 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 007A2007 lea eax, [eax+edx*4]
loc_007A200A:
    c.ecx = R32(c.eax);  // 007A200A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 007A200C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007A200F mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 007A2012 mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x38u);  // 007A2016 mov ecx, [esp+0x38]
    W32(c.esp + 0x10u, c.ecx);  // 007A201A mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 007A201E movss xmm0, dword ptr [esp+0x10]
    fa = c.xmm[0].f[0]; fb = F(0x83EBB8u);
    W32(c.esp + 0x2Cu, c.edx);  // 007A202B mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.eax);  // 007A202F mov [esp+0x30], eax
    if (fa > fb) {  // 007A2033 jbe 0x007A203C
        c.eax = 0x1u;  // 007A2035 mov eax, 0x01
        goto loc_007A203E;  // 007A203A jmp 0x007A203E
    }
    c.eax = 0u;  // 007A203C xor eax, eax
loc_007A203E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007A203E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 007A2049 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_007A2324;  // 007A204D jnp 0x007A2324
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 007A2053 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F028u));  // 007A2059 mulss xmm0, [0x0083F028]
    c.ecx = R32(0x922EC0u);  // 007A2061 mov ecx, [0x00922EC0]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 007A2067 cvttss2si eax, xmm0
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007A206D cvtsi2ss xmm0, eax
    if (ua == ub) {  // 007A2071 jnz 0x007A207B
        LoadSS(c, 0, R32(0x922EACu));  // 007A2073 movss xmm0, dword ptr [0x00922EAC]
    }
    c.edx = c.esp + 0xCCu;  // 007A207B lea edx, [esp+0xCC]
    Push(c, c.ebx);  // 007A2082 push ebx
    Push(c, c.edx);  // 007A2083 push edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007A2084 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922B20u), 0x007A2090);  // 007A208A call [0x00922B20]
    c.ecx = R32(c.eax);  // 007A2090 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 007A2092 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007A2095 mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 007A2098 mov [esp+0x64], ecx
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 007A209C movss xmm2, dword ptr [esp+0x64]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 007A20A2 subss xmm2, [esp+0x30]
    W32(c.esp + 0x68u, c.edx);  // 007A20A8 mov [esp+0x68], edx
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 007A20AC movss xmm1, dword ptr [esp+0x68]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 007A20B2 subss xmm1, [esp+0x34]
    W32(c.esp + 0x6Cu, c.eax);  // 007A20B8 mov [esp+0x6C], eax
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 007A20BC movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 007A20C2 subss xmm0, [esp+0x38]
    c.ecx = c.esp + 0x88u;  // 007A20C8 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 007A20CF push ecx
    c.edx = c.esp + 0x58u;  // 007A20D0 lea edx, [esp+0x58]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 007A20D4 movss [esp+0x94], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 007A20DD movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 007A20E5 push edx
    W32(c.esp + 0x90u, c.xmm[2].u[0]);  // 007A20E6 movss [esp+0x90], xmm2
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 007A20EF movss [esp+0x94], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 007A20F8 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 007A20FE movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 007A2104 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922284u), 0x007A2110);  // 007A210A call [0x00922284]
    c.eax = R32(c.esp + 0x5Cu);  // 007A2110 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 007A2114 mov ecx, [esp+0x60]
    LoadSS(c, 0, R32(0x922EB8u));  // 007A2118 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x64u);  // 007A2120 mov edx, [esp+0x64]
    W32(c.esp + 0x28u, c.eax);  // 007A2124 mov [esp+0x28], eax
    c.eax = c.esp + 0x28u;  // 007A2128 lea eax, [esp+0x28]
    W32(c.esp + 0x2Cu, c.ecx);  // 007A212C mov [esp+0x2C], ecx
    Push(c, c.eax);  // 007A2130 push eax
    c.ecx = c.esp + 0x54u;  // 007A2131 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 007A2135 push ecx
    W32(c.esp + 0x38u, c.edx);  // 007A2136 mov [esp+0x38], edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 007A213A movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 007A2140 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 007A2146 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922290u), 0x007A2152);  // 007A214C call [0x00922290]
    c.edx = R32(c.esp + 0x58u);  // 007A2152 mov edx, [esp+0x58]
    c.eax = R32(c.esp + 0x5Cu);  // 007A2156 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 007A215A mov ecx, [esp+0x60]
    W32(c.esp + 0x30u, c.edx);  // 007A215E mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x4Cu);  // 007A2162 mov edx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 007A2166 add esp, 0x18
    W32(c.esp + 0x1Cu, c.eax);  // 007A2169 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.ecx);  // 007A216D mov [esp+0x20], ecx
    c.ebx = 0u;  // 007A2171 xor ebx, ebx
    W32(c.esp + 0x10u, c.edx);  // 007A2173 mov [esp+0x10], edx
    goto loc_007A2180;  // 007A2177 jmp 0x007A2180
loc_007A2180:
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 007A2180 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 007A2186 cvtsi2ss xmm0, ebx
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 007A218D jbe 0x007A2196
        c.eax = 0x1u;  // 007A218F mov eax, 0x01
        goto loc_007A2198;  // 007A2194 jmp 0x007A2198
    }
    c.eax = 0u;  // 007A2196 xor eax, eax
loc_007A2198:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007A2198 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 007A21A3 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_007A2320;  // 007A21A7 jnp 0x007A2320
    Push(c, c.ebp);  // 007A21AD push ebp
    CallAt(c, 0x0011DB20, 0x007A21B3);  // 007A21AE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A21B3 add esp, 0x04
    if (c.eax == 0) {  // 007A21B8 jnz 0x007A21BF
        c.eax = 0x922E94u;  // 007A21BA mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A21BF push 0x1CD93
    c.ecx = c.eax;  // 007A21C4 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A21CB);  // 007A21C6 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 007A21CB mov esi, [eax+0x08]
    Push(c, c.ebp);  // 007A21CE push ebp
    CallAt(c, 0x0011DB20, 0x007A21D4);  // 007A21CF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A21D4 add esp, 0x04
    if (c.eax == 0) {  // 007A21D9 jnz 0x007A21E0
        c.eax = 0x922E94u;  // 007A21DB mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A21E0 push 0x1CD93
    c.ecx = c.eax;  // 007A21E5 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A21EC);  // 007A21E7 call 0x00602A40
    c.edi = c.eax;  // 007A21EC mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 007A21EE mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 007A21F1 dec esi
    if (c.esi < c.eax) {  // 007A21F4 jnb 0x007A2200
        c.ecx = R32(c.edi);  // 007A21F6 mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 007A21F8 lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 4;  // 007A21FB lea eax, [ecx+eax*4]
        goto loc_007A2217;  // 007A21FE jmp 0x007A2217
    }
    c.edx = c.esi + 0x4u;  // 007A2200 lea edx, [esi+0x04]
    Push(c, c.edx);  // 007A2203 push edx
    c.eax = c.esi + 0x1u;  // 007A2204 lea eax, [esi+0x01]
    Push(c, c.eax);  // 007A2207 push eax
    c.ecx = c.edi;  // 007A2208 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x007A220F);  // 007A220A call 0x0045CDE0
    c.edx = R32(c.edi);  // 007A220F mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 007A2211 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 007A2214 lea eax, [edx+ecx*4]
loc_007A2217:
    c.ecx = R32(c.eax);  // 007A2217 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 007A2219 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007A221C mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EBB8u));  // 007A221F movss xmm0, dword ptr [0x0083EBB8]
    Push(c, c.ecx);  // 007A2227 push ecx
    W32(c.esp + 0x34u, c.eax);  // 007A2228 mov [esp+0x34], eax
    c.eax = c.esp;  // 007A222C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 007A222E movss [eax], xmm0
    c.eax = R32(c.esp + 0x20u);  // 007A2232 mov eax, [esp+0x20]
    W32(c.esp + 0x2Cu, c.ecx);  // 007A2236 mov [esp+0x2C], ecx
    W32(c.esp + 0xB4u, c.esp);  // 007A223A mov [esp+0xB4], esp
    W32(c.esp + 0x30u, c.edx);  // 007A2241 mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x1Cu);  // 007A2245 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 007A2249 sub esp, 0x0C
    c.ecx = c.esp;  // 007A224C mov ecx, esp
    W32(c.ecx, c.edx);  // 007A224E mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 007A2250 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 007A2254 mov [ecx+0x04], eax
    c.eax = c.esp + 0xD0u;  // 007A2257 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 007A225E push eax
    W32(c.ecx + 0x8u, c.edx);  // 007A225F mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x007A2267);  // 007A2262 call 0x00182090
    LoadSS(c, 0, R32(c.eax));  // 007A2267 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 007A226B addss xmm0, [esp+0x3C]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 007A2271 movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 007A2277 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x40u));  // 007A227C addss xmm0, [esp+0x40]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 007A2282 movss [esp+0x80], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 007A228B movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 007A2290 addss xmm0, [esp+0x44]
    Push(c, c.ebp);  // 007A2296 push ebp
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 007A2297 movss [esp+0x88], xmm0
    CallAt(c, 0x0011DB20, 0x007A22A5);  // 007A22A0 call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 007A22A5 add esp, 0x18
    if (c.eax == 0) {  // 007A22AA jnz 0x007A22B1
        c.eax = 0x922E94u;  // 007A22AC mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A22B1 push 0x1CD93
    c.ecx = c.eax;  // 007A22B6 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A22BD);  // 007A22B8 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 007A22BD mov esi, [eax+0x08]
    Push(c, c.ebp);  // 007A22C0 push ebp
    CallAt(c, 0x0011DB20, 0x007A22C6);  // 007A22C1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A22C6 add esp, 0x04
    if (c.eax == 0) {  // 007A22CB jnz 0x007A22D2
        c.eax = 0x922E94u;  // 007A22CD mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A22D2 push 0x1CD93
    c.ecx = c.eax;  // 007A22D7 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A22DE);  // 007A22D9 call 0x00602A40
    c.edi = c.eax;  // 007A22DE mov edi, eax
    if (c.esi < R32(c.edi + 0x8u)) {  // 007A22E3 jnb 0x007A22EF
        c.edx = R32(c.edi);  // 007A22E5 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 007A22E7 lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 007A22EA lea eax, [edx+ecx*4]
        goto loc_007A2306;  // 007A22ED jmp 0x007A2306
    }
    c.eax = c.esi + 0x4u;  // 007A22EF lea eax, [esi+0x04]
    Push(c, c.eax);  // 007A22F2 push eax
    c.ecx = c.esi + 0x1u;  // 007A22F3 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 007A22F6 push ecx
    c.ecx = c.edi;  // 007A22F7 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x007A22FE);  // 007A22F9 call 0x0045CDE0
    c.eax = R32(c.edi);  // 007A22FE mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 007A2300 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 007A2303 lea eax, [eax+edx*4]
loc_007A2306:
    c.ecx = R32(c.esp + 0x68u);  // 007A2306 mov ecx, [esp+0x68]
    c.edx = R32(c.esp + 0x6Cu);  // 007A230A mov edx, [esp+0x6C]
    W32(c.eax, c.ecx);  // 007A230E mov [eax], ecx
    c.ecx = R32(c.esp + 0x70u);  // 007A2310 mov ecx, [esp+0x70]
    W32(c.eax + 0x4u, c.edx);  // 007A2314 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 007A2317 mov [eax+0x08], ecx
    c.ebx = c.ebx + 1u;  // 007A231A inc ebx
    goto loc_007A2180;  // 007A231B jmp 0x007A2180
loc_007A2320:
    c.ebx = R32(c.esp + 0x14u);  // 007A2320 mov ebx, [esp+0x14]
loc_007A2324:
    c.edx = c.esp + 0xD8u;  // 007A2324 lea edx, [esp+0xD8]
    Push(c, c.ebx);  // 007A232B push ebx
    Push(c, c.edx);  // 007A232C push edx
    CallAt(c, R32(0x922B20u), 0x007A2333);  // 007A232D call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 007A2333 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 007A2336 mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 007A2339 mov ebx, [eax]
    Push(c, c.ebp);  // 007A233B push ebp
    W32(c.esp + 0x84u, c.ecx);  // 007A233C mov [esp+0x84], ecx
    W32(c.esp + 0x88u, c.edx);  // 007A2343 mov [esp+0x88], edx
    CallAt(c, 0x0011DB20, 0x007A234F);  // 007A234A call 0x0011DB20
    c.esi = c.eax;  // 007A234F mov esi, eax
    c.edi = 0u;  // 007A2351 xor edi, edi
    c.esp = c.esp + 0xCu;  // 007A2353 add esp, 0x0C
    if (c.esi == c.edi) {  // 007A2358 jnz 0x007A235F
        c.esi = 0x922E94u;  // 007A235A mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A235F push 0x1CD93
    c.ecx = c.esi;  // 007A2364 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007A236B);  // 007A2366 call 0x0011DB70
    if (c.eax == c.edi) {  // 007A236D jnz 0x007A23B0
        W32(c.esp + 0xA4u, c.edi);  // 007A236F mov [esp+0xA4], edi
        W32(c.esp + 0xA8u, c.edi);  // 007A2376 mov [esp+0xA8], edi
        W32(c.esp + 0xACu, c.edi);  // 007A237D mov [esp+0xAC], edi
        c.eax = c.esp + 0xA4u;  // 007A2384 lea eax, [esp+0xA4]
        Push(c, c.eax);  // 007A238B push eax
        Push(c, 0x1CD93u);  // 007A238C push 0x1CD93
        c.ecx = c.esi;  // 007A2391 mov ecx, esi
        W32(c.esp + 0xF4u, 0x1u);  // 007A2393 mov dword ptr [esp+0xF4], 0x01
        CallAt(c, 0x006029C0, 0x007A23A3);  // 007A239E call 0x006029C0
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 007A23A3 mov dword ptr [esp+0xEC], 0xFFFFFFFF
        c.edi = c.edi;  // 007A23AE mov edi, edi
    }
    c.eax = R32(c.eax);  // 007A23B0 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 007A23B2 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 007A23B5 push ebp
    CallAt(c, 0x0011DB20, 0x007A23BB);  // 007A23B6 call 0x0011DB20
    c.esi = c.eax;  // 007A23BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 007A23BD add esp, 0x04
    if (c.esi == 0) {  // 007A23C2 jnz 0x007A23C9
        c.esi = 0x922E94u;  // 007A23C4 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A23C9 push 0x1CD93
    c.ecx = c.esi;  // 007A23CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007A23D5);  // 007A23D0 call 0x0011DB70
    c.ecx = 0u;  // 007A23D5 xor ecx, ecx
    if (c.eax == c.ecx) {  // 007A23D9 jnz 0x007A2420
        W32(c.esp + 0x98u, c.ecx);  // 007A23DB mov [esp+0x98], ecx
        W32(c.esp + 0x9Cu, c.ecx);  // 007A23E2 mov [esp+0x9C], ecx
        W32(c.esp + 0xA0u, c.ecx);  // 007A23E9 mov [esp+0xA0], ecx
        c.ecx = c.esp + 0x98u;  // 007A23F0 lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 007A23F7 push ecx
        Push(c, 0x1CD93u);  // 007A23F8 push 0x1CD93
        c.ecx = c.esi;  // 007A23FD mov ecx, esi
        W32(c.esp + 0xF4u, 0x2u);  // 007A23FF mov dword ptr [esp+0xF4], 0x02
        CallAt(c, 0x006029C0, 0x007A240F);  // 007A240A call 0x006029C0
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 007A240F mov dword ptr [esp+0xEC], 0xFFFFFFFF
        c.ecx = 0u;  // 007A241A xor ecx, ecx
        c.esp = c.esp;  // 007A241C lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 007A2420 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 007A2425 jnb 0x007A2431
        c.eax = R32(c.esi);  // 007A2427 mov eax, [esi]
        c.edx = c.edi + c.edi * 2;  // 007A2429 lea edx, [edi+edi*2]
        c.eax = c.eax + c.edx * 4;  // 007A242C lea eax, [eax+edx*4]
        goto loc_007A244A;  // 007A242F jmp 0x007A244A
    }
    c.ecx = c.edi + 0x4u;  // 007A2431 lea ecx, [edi+0x04]
    Push(c, c.ecx);  // 007A2434 push ecx
    c.edx = c.edi + 0x1u;  // 007A2435 lea edx, [edi+0x01]
    Push(c, c.edx);  // 007A2438 push edx
    c.ecx = c.esi;  // 007A2439 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x007A2440);  // 007A243B call 0x0045CDE0
    c.ecx = R32(c.esi);  // 007A2440 mov ecx, [esi]
    c.eax = c.edi + c.edi * 2;  // 007A2442 lea eax, [edi+edi*2]
    c.eax = c.ecx + c.eax * 4;  // 007A2445 lea eax, [ecx+eax*4]
    c.ecx = 0u;  // 007A2448 xor ecx, ecx
loc_007A244A:
    c.edx = R32(c.esp + 0x78u);  // 007A244A mov edx, [esp+0x78]
    c.esi = R32(c.esp + 0x14u);  // 007A244E mov esi, [esp+0x14]
    W32(c.eax, c.ebx);  // 007A2452 mov [eax], ebx
    W32(c.eax + 0x4u, c.edx);  // 007A2454 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x7Cu);  // 007A2457 mov edx, [esp+0x7C]
    W32(c.eax + 0x8u, c.edx);  // 007A245B mov [eax+0x08], edx
    c.eax = c.esp + 0x58u;  // 007A245E lea eax, [esp+0x58]
    W32(c.esp + 0x14u, c.ecx);  // 007A2462 mov [esp+0x14], ecx
    Push(c, c.eax);  // 007A2466 push eax
    c.ecx = c.esp + 0x14u;  // 007A2467 lea ecx, [esp+0x14]
    W32(c.esp + 0x14u, c.esi);  // 007A246B mov [esp+0x14], esi
    CallAt(c, 0x00119E50, 0x007A2474);  // 007A246F call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x58u;  // 007A2477 lea ecx, [esp+0x58]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 007A247B setnz bl
    CallAt(c, 0x0011D640, 0x007A2483);  // 007A247E call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 007A2485 jz 0x007A24CD
        c.ecx = c.esp + 0x3Cu;  // 007A2487 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 007A248B push ecx
        c.ecx = c.esp + 0x14u;  // 007A248C lea ecx, [esp+0x14]
        CallAt(c, 0x00119E50, 0x007A2495);  // 007A2490 call 0x00119E50
        Push(c, 0x0u);  // 007A2495 push 0x00
        Push(c, 0x0u);  // 007A2497 push 0x00
        Push(c, 0x0u);  // 007A2499 push 0x00
        Push(c, 0xD786B4Cu);  // 007A249B push 0xD786B4C
        Push(c, c.eax);  // 007A24A0 push eax
        W32(c.esp + 0x100u, 0x3u);  // 007A24A1 mov dword ptr [esp+0x100], 0x03
        CallAt(c, R32(0x9221C4u), 0x007A24B2);  // 007A24AC call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 007A24B2 add esp, 0x14
        c.ecx = c.esp + 0x3Cu;  // 007A24B5 lea ecx, [esp+0x3C]
        W32(c.esp + 0x14u, c.eax);  // 007A24B9 mov [esp+0x14], eax
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 007A24BD mov dword ptr [esp+0xEC], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x007A24CD);  // 007A24C8 call 0x0011D640
    }
    Push(c, c.esi);  // 007A24CD push esi
    CallAt(c, R32(0x922540u), 0x007A24D4);  // 007A24CE call [0x00922540]
    c.edx = R32(c.esp + 0x18u);  // 007A24D4 mov edx, [esp+0x18]
    Push(c, c.edx);  // 007A24D8 push edx
    CallAt(c, R32(0x922214u), 0x007A24DF);  // 007A24D9 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 007A24DF add esp, 0x08
    if (c.eax != 0) goto loc_007A1EE0;  // 007A24E4 jnz 0x007A1EE0
    goto loc_007A1EB8;  // 007A24EA jmp 0x007A1EB8
loc_007A24EF:
    c.eax = 0u;  // 007A24EF xor eax, eax
loc_007A24F1:
    Push(c, 0x0u);  // 007A24F1 push 0x00
    Push(c, c.eax);  // 007A24F3 push eax
    Push(c, c.ebp);  // 007A24F4 push ebp
    Push(c, 0x0u);  // 007A24F5 push 0x00
    Push(c, 0x0u);  // 007A24F7 push 0x00
    Push(c, 0x0u);  // 007A24F9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A2501);  // 007A24FB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007A2501 add esp, 0x18
    c.ecx = R32(c.esp + 0xE4u);  // 007A2504 mov ecx, [esp+0xE4]
    c.edi = Pop(c);  // 007A250B pop edi
    c.esi = Pop(c);  // 007A250C pop esi
    c.ebp = Pop(c);  // 007A250D pop ebp
    W32(c.fs_base, c.ecx);  // 007A250E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007A2515 pop ebx
    c.esp = c.esp + 0xE0u;  // 007A2516 add esp, 0xE0
    return Ret(c);  // 007A251C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00796D00) { decomp::BroLvl_drageeth_ExploderGroup(ctx); }
DECOMP_FUNC(0079FDA0) { decomp::BroLvl_drageeth_Objective14aFriendlyChain(ctx); }
DECOMP_FUNC(007944E0) { decomp::BroLvl_drageeth_PrintScriptMessage(ctx); }
DECOMP_FUNC(007A2520) { decomp::BroLvl_drageeth_SetCrewTags(ctx); }
DECOMP_FUNC(007A1EE6) { decomp::BroLvl_piano_lupo_Event6StartTail_DRAGEETH(ctx); }
