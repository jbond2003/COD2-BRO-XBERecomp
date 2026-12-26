// script / OMAHEACH mission section, agent 1 round 82: omaheach level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_omaha_beach_WaitLoop_69E710 (0069E710): the texts beach_redshirt; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Wait, Scr_WaitTill, Scr_Free; the script interface's 0x922520, 0x92255C, 0x922B94, 0x922D24, 0x922540, 0x922210, 0x922B20, 0x922B90, 0x922558; a loop; an SEH frame
void BroLvl_omaha_beach_WaitLoop_69E710(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0069E710 push 0xFFFFFFFF
    Push(c, 0x35C4CAu);  // 0069E712 push 0x35C4CA
    c.eax = R32(c.fs_base);  // 0069E717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069E71D push eax
    W32(c.fs_base, c.esp);  // 0069E71E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0069E725 sub esp, 0x34
    Push(c, c.ebx);  // 0069E728 push ebx
    Push(c, c.ebp);  // 0069E729 push ebp
    c.ebx = 0u;  // 0069E72A xor ebx, ebx
    Push(c, c.esi);  // 0069E72C push esi
    Push(c, c.edi);  // 0069E72D push edi
    W32(c.esp + 0x20u, c.ebx);  // 0069E72E mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0069E732 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0069E736 mov [esp+0x28], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 0069E73A mov [esp+0x4C], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0069E73E mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0069E742 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0069E746 mov [esp+0x1C], ebx
    Push(c, 0x816B6Cu);  // 0069E74A push 0x816B6C
    c.ecx = c.esp + 0x14u;  // 0069E74F lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0069E753 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011EB50, 0x0069E75D);  // 0069E758 call 0x0011EB50
    Push(c, c.ebx);  // 0069E75D push ebx
    c.ecx = c.esp + 0x24u;  // 0069E75E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0069E762 push ecx
    c.eax = 0xD786B4Cu;  // 0069E763 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0069E768 push eax
    c.edx = c.esp + 0x1Cu;  // 0069E769 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0069E76D push edx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 0069E76E mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011F5D0, 0x0069E778);  // 0069E773 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0069E778 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0069E77B lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0069E77F mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x0069E789);  // 0069E784 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 0069E789 mov ecx, [esp+0x28]
    c.eax = 0u;  // 0069E78D xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0069E791 setnle al
    if (c.eax == c.ebx) goto loc_0069E84C;  // 0069E796 jz 0x0069E84C
    c.edi = 0u;  // 0069E79C xor edi, edi
    c.esi = 0x1u;  // 0069E79E mov esi, 0x01
loc_0069E7A3:
    c.ebp = c.esi - 0x1u;  // 0069E7A3 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0069E7A8 jnb 0x0069E7B2
        c.eax = R32(c.esp + 0x20u);  // 0069E7AA mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 0069E7AE add eax, edi
        goto loc_0069E7C7;  // 0069E7B0 jmp 0x0069E7C7
    }
    c.ecx = c.esi + 0x3u;  // 0069E7B2 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0069E7B5 push ecx
    Push(c, c.esi);  // 0069E7B6 push esi
    c.ecx = c.esp + 0x28u;  // 0069E7B7 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0069E7C0);  // 0069E7BB call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0069E7C0 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 0069E7C4 lea eax, [edi+edx*1]
loc_0069E7C7:
    c.eax = R32(c.eax);  // 0069E7C7 mov eax, [eax]
    Push(c, c.ebx);  // 0069E7C9 push ebx
    Push(c, c.eax);  // 0069E7CA push eax
    CallAt(c, R32(0x922520u), 0x0069E7D1);  // 0069E7CB call [0x00922520]
    c.ebx = c.eax;  // 0069E7D1 mov ebx, eax
    c.eax = R32(c.esp + 0x24u);  // 0069E7D3 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0069E7D7 add esp, 0x08
    if (c.ebp < c.eax) {  // 0069E7DC jnb 0x0069E7E6
        c.eax = R32(c.esp + 0x14u);  // 0069E7DE mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 0069E7E2 add eax, edi
        goto loc_0069E7FB;  // 0069E7E4 jmp 0x0069E7FB
    }
    c.ecx = c.esi + 0x3u;  // 0069E7E6 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0069E7E9 push ecx
    Push(c, c.esi);  // 0069E7EA push esi
    c.ecx = c.esp + 0x1Cu;  // 0069E7EB lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0069E7F4);  // 0069E7EF call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0069E7F4 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 0069E7F8 lea eax, [edi+edx*1]
loc_0069E7FB:
    W32(c.eax, c.ebx);  // 0069E7FB mov [eax], ebx
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 0069E801 jnb 0x0069E80B
        c.eax = R32(c.esp + 0x14u);  // 0069E803 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 0069E807 add eax, edi
        goto loc_0069E820;  // 0069E809 jmp 0x0069E820
    }
    c.ecx = c.esi + 0x3u;  // 0069E80B lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0069E80E push ecx
    Push(c, c.esi);  // 0069E80F push esi
    c.ecx = c.esp + 0x1Cu;  // 0069E810 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0069E819);  // 0069E814 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0069E819 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 0069E81D lea eax, [edi+edx*1]
loc_0069E820:
    c.eax = R32(c.eax);  // 0069E820 mov eax, [eax]
    Push(c, 0x0u);  // 0069E822 push 0x00
    Push(c, c.eax);  // 0069E824 push eax
    CallAt(c, R32(0x92255Cu), 0x0069E82B);  // 0069E825 call [0x0092255C]
    c.ecx = R32(c.esp + 0x30u);  // 0069E82B mov ecx, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 0069E82F add esp, 0x08
    c.esi = c.esi + 1u;  // 0069E832 inc esi
    c.edx = 0u;  // 0069E833 xor edx, edx
    c.eax = c.esi - 0x1u;  // 0069E835 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0069E838 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0069E83D setl dl
    c.ebx = 0u;  // 0069E840 xor ebx, ebx
    c.eax = c.edx;  // 0069E842 mov eax, edx
    if (c.eax != 0) goto loc_0069E7A3;  // 0069E846 jnz 0x0069E7A3
loc_0069E84C:
    Push(c, 0x41700000u);  // 0069E84C push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0069E856);  // 0069E851 call 0x0011E4F0
    c.eax = R32(c.esp + 0x2Cu);  // 0069E856 mov eax, [esp+0x2C]
    c.ecx = 0u;  // 0069E85A xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0069E85C add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0069E861 setnle cl
    if (c.ecx == c.ebx) goto loc_0069E928;  // 0069E866 jz 0x0069E928
    c.edi = 0u;  // 0069E86C xor edi, edi
    c.esi = 0x1u;  // 0069E86E mov esi, 0x01
loc_0069E873:
    c.eax = R32(c.esp + 0x1Cu);  // 0069E873 mov eax, [esp+0x1C]
    c.ebp = c.esi - 0x1u;  // 0069E877 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 0069E87C jnb 0x0069E886
        c.eax = R32(c.esp + 0x14u);  // 0069E87E mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 0069E882 add eax, edi
        goto loc_0069E89B;  // 0069E884 jmp 0x0069E89B
    }
    c.ecx = c.esi + 0x3u;  // 0069E886 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0069E889 push ecx
    Push(c, c.esi);  // 0069E88A push esi
    c.ecx = c.esp + 0x1Cu;  // 0069E88B lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0069E894);  // 0069E88F call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0069E894 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 0069E898 lea eax, [edi+edx*1]
loc_0069E89B:
    c.eax = R32(c.eax);  // 0069E89B mov eax, [eax]
    Push(c, 0x1u);  // 0069E89D push 0x01
    Push(c, c.eax);  // 0069E89F push eax
    CallAt(c, R32(0x92255Cu), 0x0069E8A6);  // 0069E8A0 call [0x0092255C]
    c.eax = R32(c.esp + 0x24u);  // 0069E8A6 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0069E8AA add esp, 0x08
    if (c.ebp < c.eax) {  // 0069E8AF jnb 0x0069E8B9
        c.eax = R32(c.esp + 0x14u);  // 0069E8B1 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 0069E8B5 add eax, edi
        goto loc_0069E8CE;  // 0069E8B7 jmp 0x0069E8CE
    }
    c.ecx = c.esi + 0x3u;  // 0069E8B9 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0069E8BC push ecx
    Push(c, c.esi);  // 0069E8BD push esi
    c.ecx = c.esp + 0x1Cu;  // 0069E8BE lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0069E8C7);  // 0069E8C2 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0069E8C7 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 0069E8CB lea eax, [edi+edx*1]
loc_0069E8CE:
    c.eax = R32(c.eax);  // 0069E8CE mov eax, [eax]
    Push(c, 0xAu);  // 0069E8D0 push 0x0A
    Push(c, c.eax);  // 0069E8D2 push eax
    CallAt(c, R32(0x922B94u), 0x0069E8D9);  // 0069E8D3 call [0x00922B94]
    c.eax = R32(c.esp + 0x24u);  // 0069E8D9 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0069E8DD add esp, 0x08
    if (c.ebp < c.eax) {  // 0069E8E2 jnb 0x0069E8ED
        c.ecx = R32(c.esp + 0x14u);  // 0069E8E4 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 0069E8E8 lea eax, [edi+ecx*1]
        goto loc_0069E901;  // 0069E8EB jmp 0x0069E901
    }
    c.edx = c.esi + 0x3u;  // 0069E8ED lea edx, [esi+0x03]
    Push(c, c.edx);  // 0069E8F0 push edx
    Push(c, c.esi);  // 0069E8F1 push esi
    c.ecx = c.esp + 0x1Cu;  // 0069E8F2 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0069E8FB);  // 0069E8F6 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0069E8FB mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0069E8FF add eax, edi
loc_0069E901:
    c.ecx = R32(c.eax);  // 0069E901 mov ecx, [eax]
    Push(c, c.ebx);  // 0069E903 push ebx
    Push(c, c.ecx);  // 0069E904 push ecx
    CallAt(c, R32(0x922D24u), 0x0069E90B);  // 0069E905 call [0x00922D24]
    c.eax = R32(c.esp + 0x30u);  // 0069E90B mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 0069E90F add esp, 0x08
    c.esi = c.esi + 1u;  // 0069E912 inc esi
    c.ecx = 0u;  // 0069E913 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 0069E915 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0069E918 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0069E91D setl cl
    if (c.ecx != c.ebx) goto loc_0069E873;  // 0069E922 jnz 0x0069E873
loc_0069E928:
    c.ecx = 0u;  // 0069E928 xor ecx, ecx
    c.esi = 0u;  // 0069E92A xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0069E92E setnle cl
    if (c.ecx == c.ebx) goto loc_0069E976;  // 0069E933 jz 0x0069E976
loc_0069E935:
    if (c.esi < c.eax) {  // 0069E937 jnb 0x0069E942
        c.eax = R32(c.esp + 0x20u);  // 0069E939 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 0069E93D lea eax, [eax+esi*4]
        goto loc_0069E95A;  // 0069E940 jmp 0x0069E95A
    }
    c.eax = c.esi + 0x1u;  // 0069E942 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0069E945 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0069E948 push ecx
    Push(c, c.eax);  // 0069E949 push eax
    c.ecx = c.esp + 0x28u;  // 0069E94A lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0069E953);  // 0069E94E call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0069E953 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 0069E957 lea eax, [edx+esi*4]
loc_0069E95A:
    c.eax = R32(c.eax);  // 0069E95A mov eax, [eax]
    Push(c, c.eax);  // 0069E95C push eax
    CallAt(c, R32(0x922540u), 0x0069E963);  // 0069E95D call [0x00922540]
    c.eax = R32(c.esp + 0x2Cu);  // 0069E963 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 0069E967 add esp, 0x04
    c.esi = c.esi + 1u;  // 0069E96A inc esi
    c.ecx = 0u;  // 0069E96B xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0069E96F setl cl
    if (c.ecx != c.ebx) goto loc_0069E935;  // 0069E974 jnz 0x0069E935
loc_0069E976:
    c.ecx = R32(0x921F94u);  // 0069E976 mov ecx, [0x00921F94]
    if (c.ecx != c.ebx) {  // 0069E97E jz 0x0069E985
        c.ecx = c.ecx + 0x4u;  // 0069E980 add ecx, 0x04
        goto loc_0069E987;  // 0069E983 jmp 0x0069E987
    }
    c.ecx = 0u;  // 0069E985 xor ecx, ecx
loc_0069E987:
    c.eax = 0xD0838AD7u;  // 0069E987 mov eax, 0xD0838AD7
    Push(c, c.eax);  // 0069E98C push eax
    Push(c, c.ecx);  // 0069E98D push ecx
    c.ecx = R32(c.ecx);  // 0069E98E mov ecx, [ecx]
    c.eax = c.esp;  // 0069E990 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0069E992 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0069E996 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0069E99D);  // 0069E998 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0069E99D add esp, 0x08
    Push(c, 0x816B6Cu);  // 0069E9A0 push 0x816B6C
    c.ecx = c.esp + 0x14u;  // 0069E9A5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069E9AE);  // 0069E9A9 call 0x0011EB50
    Push(c, c.ebx);  // 0069E9AE push ebx
    c.edx = c.esp + 0x18u;  // 0069E9AF lea edx, [esp+0x18]
    Push(c, c.edx);  // 0069E9B3 push edx
    c.eax = 0x2D36ED4Eu;  // 0069E9B4 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0069E9B9 push eax
    c.eax = c.esp + 0x1Cu;  // 0069E9BA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0069E9BE push eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 0069E9BF mov byte ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011F5D0, 0x0069E9C9);  // 0069E9C4 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0069E9C9 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0069E9CC lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0069E9D0 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x0069E9DA);  // 0069E9D5 call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 0069E9DA mov eax, [esp+0x1C]
    c.ecx = 0u;  // 0069E9DE xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0069E9E2 setnle cl
    if (c.ecx == c.ebx) goto loc_0069EB0A;  // 0069E9E7 jz 0x0069EB0A
    c.edi = 0u;  // 0069E9ED xor edi, edi
    c.esi = 0x1u;  // 0069E9EF mov esi, 0x01
loc_0069E9F4:
    c.ebp = c.esi - 0x1u;  // 0069E9F4 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 0069E9F9 jnb 0x0069EA04
        c.ecx = R32(c.esp + 0x14u);  // 0069E9FB mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 0069E9FF lea eax, [edi+ecx*1]
        goto loc_0069EA18;  // 0069EA02 jmp 0x0069EA18
    }
    c.edx = c.esi + 0x3u;  // 0069EA04 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0069EA07 push edx
    Push(c, c.esi);  // 0069EA08 push esi
    c.ecx = c.esp + 0x1Cu;  // 0069EA09 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0069EA12);  // 0069EA0D call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0069EA12 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0069EA16 add eax, edi
loc_0069EA18:
    c.eax = R32(c.eax);  // 0069EA18 mov eax, [eax]
    Push(c, c.eax);  // 0069EA1A push eax
    CallAt(c, R32(0x922210u), 0x0069EA21);  // 0069EA1B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0069EA21 add esp, 0x04
    if (c.eax == 0) goto loc_0069EAF0;  // 0069EA26 jz 0x0069EAF0
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 0069EA30 jnb 0x0069EA3B
        c.ecx = R32(c.esp + 0x14u);  // 0069EA32 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 0069EA36 lea eax, [edi+ecx*1]
        goto loc_0069EA4F;  // 0069EA39 jmp 0x0069EA4F
    }
    c.edx = c.esi + 0x3u;  // 0069EA3B lea edx, [esi+0x03]
    Push(c, c.edx);  // 0069EA3E push edx
    Push(c, c.esi);  // 0069EA3F push esi
    c.ecx = c.esp + 0x1Cu;  // 0069EA40 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0069EA49);  // 0069EA44 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0069EA49 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0069EA4D add eax, edi
loc_0069EA4F:
    c.ecx = R32(c.eax);  // 0069EA4F mov ecx, [eax]
    Push(c, c.ecx);  // 0069EA51 push ecx
    c.edx = c.esp + 0x3Cu;  // 0069EA52 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0069EA56 push edx
    CallAt(c, R32(0x922B20u), 0x0069EA5D);  // 0069EA57 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069EA5D mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0069EA5F mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069EA63 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0069EA66 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0069EA6A mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.eax);  // 0069EA6D mov [esp+0x3C], eax
    c.eax = R32(c.esp + 0x24u);  // 0069EA71 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0069EA75 add esp, 0x08
    if (c.ebp < c.eax) {  // 0069EA7A jnb 0x0069EA85
        c.ecx = R32(c.esp + 0x14u);  // 0069EA7C mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 0069EA80 lea eax, [edi+ecx*1]
        goto loc_0069EA99;  // 0069EA83 jmp 0x0069EA99
    }
    c.edx = c.esi + 0x3u;  // 0069EA85 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0069EA88 push edx
    Push(c, c.esi);  // 0069EA89 push esi
    c.ecx = c.esp + 0x1Cu;  // 0069EA8A lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0069EA93);  // 0069EA8E call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0069EA93 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0069EA97 add eax, edi
loc_0069EA99:
    c.ecx = R32(c.eax);  // 0069EA99 mov ecx, [eax]
    Push(c, c.ecx);  // 0069EA9B push ecx
    CallAt(c, R32(0x922B90u), 0x0069EAA2);  // 0069EA9C call [0x00922B90]
    c.eax = c.eax + 0xAu;  // 0069EAA2 add eax, 0x0A
    W32(c.esp + 0x14u, c.eax);  // 0069EAA5 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 0069EAA9 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0069EAAD add esp, 0x04
    if (c.ebp < c.eax) {  // 0069EAB2 jnb 0x0069EABD
        c.edx = R32(c.esp + 0x14u);  // 0069EAB4 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0069EAB8 lea eax, [edi+edx*1]
        goto loc_0069EAD2;  // 0069EABB jmp 0x0069EAD2
    }
    c.eax = c.esi + 0x3u;  // 0069EABD lea eax, [esi+0x03]
    Push(c, c.eax);  // 0069EAC0 push eax
    Push(c, c.esi);  // 0069EAC1 push esi
    c.ecx = c.esp + 0x1Cu;  // 0069EAC2 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0069EACB);  // 0069EAC6 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0069EACB mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 0069EACF lea eax, [edi+ecx*1]
loc_0069EAD2:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0069EAD2 fild [esp+0x10]
    c.eax = R32(c.eax);  // 0069EAD6 mov eax, [eax]
    c.edx = c.esp + 0x2Cu;  // 0069EAD8 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0069EADC push edx
    FstpF(c, c.esp + 0x14u);  // 0069EADD fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 0069EAE1 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0069EAE5 push ecx
    Push(c, c.eax);  // 0069EAE6 push eax
    CallAt(c, R32(0x922558u), 0x0069EAED);  // 0069EAE7 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 0069EAED add esp, 0x0C
loc_0069EAF0:
    c.eax = R32(c.esp + 0x1Cu);  // 0069EAF0 mov eax, [esp+0x1C]
    c.esi = c.esi + 1u;  // 0069EAF4 inc esi
    c.ecx = 0u;  // 0069EAF5 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 0069EAF7 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0069EAFA lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0069EAFF setl cl
    if (c.ecx != c.ebx) goto loc_0069E9F4;  // 0069EB04 jnz 0x0069E9F4
loc_0069EB0A:
    c.eax = R32(c.esp + 0x14u);  // 0069EB0A mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 0069EB10 mov byte ptr [esp+0x4C], 0x00
    if (ua != ub) {  // 0069EB15 jz 0x0069EB20
        Push(c, c.eax);  // 0069EB17 push eax
        CallAt(c, 0x002F5E10, 0x0069EB1D);  // 0069EB18 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0069EB1D add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 0069EB20 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0069EB26 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 0069EB2E jz 0x0069EB39
        Push(c, c.eax);  // 0069EB30 push eax
        CallAt(c, 0x002F5E10, 0x0069EB36);  // 0069EB31 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0069EB36 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 0069EB39 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 0069EB3D pop edi
    c.esi = Pop(c);  // 0069EB3E pop esi
    c.ebp = Pop(c);  // 0069EB3F pop ebp
    W32(c.fs_base, c.ecx);  // 0069EB40 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069EB47 pop ebx
    c.esp = c.esp + 0x40u;  // 0069EB48 add esp, 0x40
    return Ret(c);  // 0069EB4B ret
}

// BroLvl_omaha_beach_SuckerTank_WaitLoop_69FA1D (0069FA1D): a piece of BroLvl_omaha_beach_SuckerTank (+0xECD); the texts dozer_push_barricade, tk_start, trigger, axis, objective_complete_2, barricade; calls DynArray_Resize, ScrHandle_GetString2C28, ScriptString_Release, ScriptString_FromText, Scr_Wait, ScrWait_NotifyName, Mission_Call128430_Undef, Scr_HashName, Scr_Free; the script interface's 0x9221DC, 0x922540, 0x9221A4, 0x9221C4, 0x922928, 0x92216C, 0x9221F4, 0x9223D0, 0x922210, 0x922B20, 0x92226C, 0x922428, 0x922B90, 0x922558, 0x922320; a loop
void BroLvl_omaha_beach_SuckerTank_WaitLoop_69FA1D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.ecx = c.ecx;  // 0069FA1D lea ecx, [ecx]
loc_0069FA20:
    c.ecx = c.edi - 0x1u;  // 0069FA20 lea ecx, [edi-0x01]
    if (c.ecx < c.eax) {  // 0069FA25 jnb 0x0069FA2F
        c.ecx = R32(c.esp + 0x2Cu);  // 0069FA27 mov ecx, [esp+0x2C]
        c.ecx = c.ecx + c.ebp;  // 0069FA2B add ecx, ebp
        goto loc_0069FA44;  // 0069FA2D jmp 0x0069FA44
    }
    c.edx = c.edi + 0x3u;  // 0069FA2F lea edx, [edi+0x03]
    Push(c, c.edx);  // 0069FA32 push edx
    Push(c, c.edi);  // 0069FA33 push edi
    c.ecx = c.esp + 0x34u;  // 0069FA34 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0069FA3D);  // 0069FA38 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 0069FA3D mov eax, [esp+0x2C]
    c.ecx = c.eax + c.ebp * 1;  // 0069FA41 lea ecx, [eax+ebp*1]
loc_0069FA44:
    c.edx = c.esp + 0x24u;  // 0069FA44 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0069FA48 push edx
    CallAt(c, 0x0011A0D0, 0x0069FA4E);  // 0069FA49 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x24u;  // 0069FA51 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0069FA55 setnz bl
    CallAt(c, 0x0011D640, 0x0069FA5D);  // 0069FA58 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0069FAE9;  // 0069FA5F jz 0x0069FAE9
    Push(c, 0x816C74u);  // 0069FA65 push 0x816C74
    c.ecx = c.esp + 0x20u;  // 0069FA6A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0069FA73);  // 0069FA6E call 0x0011EB50
    c.eax = R32(c.esp + 0x34u);  // 0069FA73 mov eax, [esp+0x34]
    c.ebx = c.edi - 0x1u;  // 0069FA77 lea ebx, [edi-0x01]
    ua = c.ebx; ub = c.eax;
    W8(c.esp + 0x88u, uint8_t(0x14u));  // 0069FA7C mov byte ptr [esp+0x88], 0x14
    if (ua < ub) {  // 0069FA84 jnb 0x0069FA8E
        c.eax = R32(c.esp + 0x2Cu);  // 0069FA86 mov eax, [esp+0x2C]
        c.eax = c.eax + c.ebp;  // 0069FA8A add eax, ebp
        goto loc_0069FAA3;  // 0069FA8C jmp 0x0069FAA3
    }
    c.ecx = c.edi + 0x3u;  // 0069FA8E lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0069FA91 push ecx
    Push(c, c.edi);  // 0069FA92 push edi
    c.ecx = c.esp + 0x34u;  // 0069FA93 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0069FA9C);  // 0069FA97 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 0069FA9C mov edx, [esp+0x2C]
    c.eax = c.edx + c.ebp * 1;  // 0069FAA0 lea eax, [edx+ebp*1]
loc_0069FAA3:
    c.eax = R32(c.eax);  // 0069FAA3 mov eax, [eax]
    Push(c, 0x0u);  // 0069FAA5 push 0x00
    Push(c, 0x0u);  // 0069FAA7 push 0x00
    Push(c, 0x0u);  // 0069FAA9 push 0x00
    c.ecx = c.esp + 0x28u;  // 0069FAAB lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0069FAAF push ecx
    Push(c, c.eax);  // 0069FAB0 push eax
    CallAt(c, R32(0x9221DCu), 0x0069FAB7);  // 0069FAB1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069FAB7 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0069FABA lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t(0x12u));  // 0069FABE mov byte ptr [esp+0x88], 0x12
    CallAt(c, 0x0011D640, 0x0069FACB);  // 0069FAC6 call 0x0011D640
    Push(c, 0x3E800000u);  // 0069FACB push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0069FAD5);  // 0069FAD0 call 0x0011E4F0
    c.eax = R32(c.esp + 0x38u);  // 0069FAD5 mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 0069FAD9 add esp, 0x04
    if (c.ebx >= c.eax) goto loc_0069FAFD;  // 0069FADE jnb 0x0069FAFD
    c.edx = R32(c.esp + 0x2Cu);  // 0069FAE0 mov edx, [esp+0x2C]
    c.eax = c.edx + c.ebp * 1;  // 0069FAE4 lea eax, [edx+ebp*1]
    goto loc_0069FB12;  // 0069FAE7 jmp 0x0069FB12
loc_0069FAE9:
    c.ecx = R32(c.esp + 0x34u);  // 0069FAE9 mov ecx, [esp+0x34]
    c.eax = c.edi - 0x1u;  // 0069FAED lea eax, [edi-0x01]
    if (c.eax >= c.ecx) goto loc_0069FAFD;  // 0069FAF2 jnb 0x0069FAFD
    c.edx = R32(c.esp + 0x2Cu);  // 0069FAF4 mov edx, [esp+0x2C]
    c.eax = c.edx + c.ebp * 1;  // 0069FAF8 lea eax, [edx+ebp*1]
    goto loc_0069FB12;  // 0069FAFB jmp 0x0069FB12
loc_0069FAFD:
    c.eax = c.edi + 0x3u;  // 0069FAFD lea eax, [edi+0x03]
    Push(c, c.eax);  // 0069FB00 push eax
    c.ecx = c.esp + 0x30u;  // 0069FB01 lea ecx, [esp+0x30]
    Push(c, c.edi);  // 0069FB05 push edi
    CallAt(c, 0x00015A90, 0x0069FB0B);  // 0069FB06 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 0069FB0B mov ecx, [esp+0x2C]
    c.eax = c.ecx + c.ebp * 1;  // 0069FB0F lea eax, [ecx+ebp*1]
loc_0069FB12:
    c.eax = R32(c.eax);  // 0069FB12 mov eax, [eax]
    Push(c, c.eax);  // 0069FB14 push eax
    CallAt(c, R32(0x922540u), 0x0069FB1B);  // 0069FB15 call [0x00922540]
    c.eax = R32(c.esp + 0x38u);  // 0069FB1B mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 0069FB1F add esp, 0x04
    c.edi = c.edi + 1u;  // 0069FB22 inc edi
    c.ecx = 0u;  // 0069FB23 xor ecx, ecx
    c.ebp = c.ebp + 0x4u;  // 0069FB25 add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 0069FB28 lea edx, [edi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0069FB2D setl cl
    if (c.ecx != 0) goto loc_0069FA20;  // 0069FB32 jnz 0x0069FA20
    c.ebp = 0u;  // 0069FB38 xor ebp, ebp
    Push(c, 0x40400000u);  // 0069FB3A push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0069FB44);  // 0069FB3F call 0x0011E4F0
    Push(c, 0x7CFBE451u);  // 0069FB44 push 0x7CFBE451
    Push(c, c.esi);  // 0069FB49 push esi
    CallAt(c, R32(0x9221A4u), 0x0069FB50);  // 0069FB4A call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0069FB50 add esp, 0x0C
    Push(c, 0x816C68u);  // 0069FB53 push 0x816C68
    c.ecx = c.esp + 0x20u;  // 0069FB58 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0069FB61);  // 0069FB5C call 0x0011EB50
    Push(c, c.ebp);  // 0069FB61 push ebp
    Push(c, c.ebp);  // 0069FB62 push ebp
    Push(c, c.ebp);  // 0069FB63 push ebp
    c.eax = c.esp + 0x28u;  // 0069FB64 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0069FB68 push 0xD786B4C
    Push(c, c.eax);  // 0069FB6D push eax
    W8(c.esp + 0x9Cu, uint8_t(0x15u));  // 0069FB6E mov byte ptr [esp+0x9C], 0x15
    CallAt(c, R32(0x9221C4u), 0x0069FB7C);  // 0069FB76 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069FB7C add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0069FB7F lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 0069FB83 mov edi, eax
    W8(c.esp + 0x88u, uint8_t(0x12u));  // 0069FB85 mov byte ptr [esp+0x88], 0x12
    CallAt(c, 0x0011D640, 0x0069FB92);  // 0069FB8D call 0x0011D640
    Push(c, 0x83AA58u);  // 0069FB92 push 0x83AA58
    Push(c, c.ecx);  // 0069FB97 push ecx
    c.eax = c.esp;  // 0069FB98 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0069FB9A mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 0069FB9E mov [eax], edi
    CallAt(c, 0x0011E750, 0x0069FBA5);  // 0069FBA0 call 0x0011E750
    LoadSS(c, 0, R32(0x83EB20u));  // 0069FBA5 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x10u);  // 0069FBAD push 0x10
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0069FBAF movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x0069FBBB);  // 0069FBB5 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0069FBBB add esp, 0x0C
    if (c.eax != c.ebp) {  // 0069FBC0 jz 0x0069FBDB
        c.ecx = R32(c.esp + 0x24u);  // 0069FBC2 mov ecx, [esp+0x24]
        W32(c.eax, 0x7F4A70u);  // 0069FBC6 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x697410u);  // 0069FBCC mov dword ptr [eax+0x04], 0x697410
        W32(c.eax + 0x8u, c.edi);  // 0069FBD3 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0069FBD6 mov [eax+0x0C], ecx
        goto loc_0069FBDD;  // 0069FBD9 jmp 0x0069FBDD
    }
    c.eax = 0u;  // 0069FBDB xor eax, eax
loc_0069FBDD:
    Push(c, c.ebp);  // 0069FBDD push ebp
    Push(c, c.eax);  // 0069FBDE push eax
    Push(c, c.edi);  // 0069FBDF push edi
    Push(c, c.ebp);  // 0069FBE0 push ebp
    Push(c, c.ebp);  // 0069FBE1 push ebp
    Push(c, c.ebp);  // 0069FBE2 push ebp
    CallAt(c, R32(0x92216Cu), 0x0069FBE9);  // 0069FBE3 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 0069FBE9 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 0069FBEE add esp, 0x18
    if (c.eax != c.ebp) {  // 0069FBF3 jz 0x0069FBFA
        c.eax = c.eax + 0x4u;  // 0069FBF5 add eax, 0x04
        goto loc_0069FBFC;  // 0069FBF8 jmp 0x0069FBFC
    }
    c.eax = 0u;  // 0069FBFA xor eax, eax
loc_0069FBFC:
    c.edi = R32(c.eax);  // 0069FBFC mov edi, [eax]
    Push(c, 0xCu);  // 0069FBFE push 0x0C
    CallAt(c, R32(0x922928u), 0x0069FC06);  // 0069FC00 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0069FC06 add esp, 0x04
    if (c.eax != c.ebp) {  // 0069FC0B jz 0x0069FC1F
        W32(c.eax, 0x7F5BA0u);  // 0069FC0D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69A430u);  // 0069FC13 mov dword ptr [eax+0x04], 0x69A430
        W32(c.eax + 0x8u, c.edi);  // 0069FC1A mov [eax+0x08], edi
        goto loc_0069FC21;  // 0069FC1D jmp 0x0069FC21
    }
    c.eax = 0u;  // 0069FC1F xor eax, eax
loc_0069FC21:
    Push(c, c.ebp);  // 0069FC21 push ebp
    Push(c, c.eax);  // 0069FC22 push eax
    Push(c, c.edi);  // 0069FC23 push edi
    Push(c, c.ebp);  // 0069FC24 push ebp
    Push(c, c.ebp);  // 0069FC25 push ebp
    Push(c, c.ebp);  // 0069FC26 push ebp
    CallAt(c, R32(0x92216Cu), 0x0069FC2D);  // 0069FC27 call [0x0092216C]
    Push(c, 0x40000000u);  // 0069FC2D push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0069FC37);  // 0069FC32 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 0069FC37 mov eax, [0x00921F94]
    c.esp = c.esp + 0x1Cu;  // 0069FC3C add esp, 0x1C
    if (c.eax != c.ebp) {  // 0069FC41 jz 0x0069FC48
        c.eax = c.eax + 0x4u;  // 0069FC43 add eax, 0x04
        goto loc_0069FC4A;  // 0069FC46 jmp 0x0069FC4A
    }
    c.eax = 0u;  // 0069FC48 xor eax, eax
loc_0069FC4A:
    c.edi = R32(c.eax);  // 0069FC4A mov edi, [eax]
    Push(c, 0x10u);  // 0069FC4C push 0x10
    CallAt(c, R32(0x922928u), 0x0069FC54);  // 0069FC4E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0069FC54 add esp, 0x04
    if (c.eax != c.ebp) {  // 0069FC59 jz 0x0069FC70
        W32(c.eax, 0x7F4A28u);  // 0069FC5B mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x694FD0u);  // 0069FC61 mov dword ptr [eax+0x04], 0x694FD0
        W32(c.eax + 0x8u, c.edi);  // 0069FC68 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0069FC6B mov [eax+0x0C], esi
        goto loc_0069FC72;  // 0069FC6E jmp 0x0069FC72
    }
    c.eax = 0u;  // 0069FC70 xor eax, eax
loc_0069FC72:
    Push(c, c.ebp);  // 0069FC72 push ebp
    Push(c, c.eax);  // 0069FC73 push eax
    Push(c, c.edi);  // 0069FC74 push edi
    Push(c, c.ebp);  // 0069FC75 push ebp
    Push(c, c.ebp);  // 0069FC76 push ebp
    Push(c, c.ebp);  // 0069FC77 push ebp
    CallAt(c, R32(0x92216Cu), 0x0069FC7E);  // 0069FC78 call [0x0092216C]
    c.edx = R32(c.esp + 0x2Cu);  // 0069FC7E mov edx, [esp+0x2C]
    Push(c, c.edx);  // 0069FC82 push edx
    CallAt(c, R32(0x9221F4u), 0x0069FC89);  // 0069FC83 call [0x009221F4]
    c.esp = c.esp + 0x1Cu;  // 0069FC89 add esp, 0x1C
    W32(c.esp + 0x38u, c.ebp);  // 0069FC8C mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 0069FC90 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 0069FC94 mov [esp+0x40], ebp
    Push(c, 0x83208Cu);  // 0069FC98 push 0x83208C
    c.ecx = c.esp + 0x20u;  // 0069FC9D lea ecx, [esp+0x20]
    W8(c.esp + 0x8Cu, uint8_t(0x16u));  // 0069FCA1 mov byte ptr [esp+0x8C], 0x16
    CallAt(c, 0x0011EB50, 0x0069FCAE);  // 0069FCA9 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0069FCAE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0069FCB2 push eax
    c.ecx = c.esp + 0x3Cu;  // 0069FCB3 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0069FCB7 push ecx
    W8(c.esp + 0x90u, uint8_t(0x17u));  // 0069FCB8 mov byte ptr [esp+0x90], 0x17
    CallAt(c, R32(0x9223D0u), 0x0069FCC6);  // 0069FCC0 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0069FCC6 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0069FCC9 lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t(0x16u));  // 0069FCCD mov byte ptr [esp+0x88], 0x16
    CallAt(c, 0x0011D640, 0x0069FCDA);  // 0069FCD5 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 0069FCDA mov ecx, [esp+0x40]
    c.eax = 0u;  // 0069FCDE xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0069FCE2 setnle al
    if (c.eax == c.ebp) goto loc_0069FE5D;  // 0069FCE7 jz 0x0069FE5D
    c.edi = 0x1u;  // 0069FCED mov edi, 0x01
loc_0069FCF2:
    c.ebx = c.edi - 0x1u;  // 0069FCF2 lea ebx, [edi-0x01]
    if (c.ebx < c.ecx) {  // 0069FCF7 jnb 0x0069FD02
        c.edx = R32(c.esp + 0x38u);  // 0069FCF9 mov edx, [esp+0x38]
        c.eax = c.edx + c.ebp * 1;  // 0069FCFD lea eax, [edx+ebp*1]
        goto loc_0069FD17;  // 0069FD00 jmp 0x0069FD17
    }
    c.eax = c.edi + 0x3u;  // 0069FD02 lea eax, [edi+0x03]
    Push(c, c.eax);  // 0069FD05 push eax
    Push(c, c.edi);  // 0069FD06 push edi
    c.ecx = c.esp + 0x40u;  // 0069FD07 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0069FD10);  // 0069FD0B call 0x00015A90
    c.ecx = R32(c.esp + 0x38u);  // 0069FD10 mov ecx, [esp+0x38]
    c.eax = c.ecx + c.ebp * 1;  // 0069FD14 lea eax, [ecx+ebp*1]
loc_0069FD17:
    c.eax = R32(c.eax);  // 0069FD17 mov eax, [eax]
    Push(c, c.eax);  // 0069FD19 push eax
    CallAt(c, R32(0x922210u), 0x0069FD20);  // 0069FD1A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0069FD20 add esp, 0x04
    if (c.eax == 0) goto loc_0069FE3F;  // 0069FD25 jz 0x0069FE3F
    c.edx = c.esp + 0x68u;  // 0069FD2B lea edx, [esp+0x68]
    Push(c, c.esi);  // 0069FD2F push esi
    Push(c, c.edx);  // 0069FD30 push edx
    CallAt(c, R32(0x922B20u), 0x0069FD37);  // 0069FD31 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069FD37 mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0069FD39 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069FD3D mov edx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 0069FD40 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 0069FD44 mov eax, [eax+0x08]
    W32(c.esp + 0x60u, c.eax);  // 0069FD47 mov [esp+0x60], eax
    c.eax = R32(c.esp + 0x48u);  // 0069FD4B mov eax, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 0069FD4F add esp, 0x08
    if (c.ebx < c.eax) {  // 0069FD54 jnb 0x0069FD5F
        c.ecx = R32(c.esp + 0x38u);  // 0069FD56 mov ecx, [esp+0x38]
        c.eax = c.ecx + c.ebp * 1;  // 0069FD5A lea eax, [ecx+ebp*1]
        goto loc_0069FD73;  // 0069FD5D jmp 0x0069FD73
    }
    c.edx = c.edi + 0x3u;  // 0069FD5F lea edx, [edi+0x03]
    Push(c, c.edx);  // 0069FD62 push edx
    Push(c, c.edi);  // 0069FD63 push edi
    c.ecx = c.esp + 0x40u;  // 0069FD64 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0069FD6D);  // 0069FD68 call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 0069FD6D mov eax, [esp+0x38]
    c.eax = c.eax + c.ebp;  // 0069FD71 add eax, ebp
loc_0069FD73:
    c.ecx = R32(c.eax);  // 0069FD73 mov ecx, [eax]
    Push(c, c.ecx);  // 0069FD75 push ecx
    c.edx = c.esp + 0x78u;  // 0069FD76 lea edx, [esp+0x78]
    Push(c, c.edx);  // 0069FD7A push edx
    CallAt(c, R32(0x922B20u), 0x0069FD81);  // 0069FD7B call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069FD81 mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 0069FD83 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069FD87 mov edx, [eax+0x04]
    W32(c.esp + 0x68u, c.edx);  // 0069FD8A mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 0069FD8E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x58u;  // 0069FD91 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0069FD95 push ecx
    c.edx = c.esp + 0x68u;  // 0069FD96 lea edx, [esp+0x68]
    Push(c, c.edx);  // 0069FD9A push edx
    W32(c.esp + 0x74u, c.eax);  // 0069FD9B mov [esp+0x74], eax
    CallAt(c, R32(0x92226Cu), 0x0069FDA5);  // 0069FD9F call [0x0092226C]
    x87_push(c, double(F(0x816C64u)));  // 0069FDA5 fld [0x00816C64]
    c.esp = c.esp + 0x10u;  // 0069FDAB add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0069FDAE fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0069FDB0 fstp st0
    if (!(da > db)) goto loc_0069FE3F;  // 0069FDB2 jbe 0x0069FE3F
    LoadSS(c, 0, R32(0x83EF08u));  // 0069FDB8 movss xmm0, dword ptr [0x0083EF08]
    ua = c.ebx; ub = R32(c.esp + 0x40u);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0069FDC4 movss [esp+0x24], xmm0
    c.xmm[0] = X86Xmm{};  // 0069FDCA xorps xmm0, xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0069FDCD movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EF30u));  // 0069FDD3 movss xmm0, dword ptr [0x0083EF30]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0069FDDB movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EB3Cu));  // 0069FDE1 movss xmm0, dword ptr [0x0083EB3C]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0069FDE9 movss [esp+0x4C], xmm0
    if (ua < ub) {  // 0069FDEF jnb 0x0069FDF9
        c.eax = R32(c.esp + 0x38u);  // 0069FDF1 mov eax, [esp+0x38]
        c.eax = c.eax + c.ebp;  // 0069FDF5 add eax, ebp
        goto loc_0069FE0E;  // 0069FDF7 jmp 0x0069FE0E
    }
    c.ecx = c.edi + 0x3u;  // 0069FDF9 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0069FDFC push ecx
    Push(c, c.edi);  // 0069FDFD push edi
    c.ecx = c.esp + 0x40u;  // 0069FDFE lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0069FE07);  // 0069FE02 call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 0069FE07 mov edx, [esp+0x38]
    c.eax = c.edx + c.ebp * 1;  // 0069FE0B lea eax, [edx+ebp*1]
loc_0069FE0E:
    c.ecx = R32(c.esp + 0x24u);  // 0069FE0E mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0069FE12 push ecx
    c.ecx = R32(c.esp + 0x48u);  // 0069FE13 mov ecx, [esp+0x48]
    c.esp = c.esp - 0xCu;  // 0069FE17 sub esp, 0x0C
    c.edx = c.esp;  // 0069FE1A mov edx, esp
    W32(c.edx, c.ecx);  // 0069FE1C mov [edx], ecx
    c.ecx = R32(c.esp + 0x58u);  // 0069FE1E mov ecx, [esp+0x58]
    W32(c.edx + 0x4u, c.ecx);  // 0069FE22 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 0069FE25 mov ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0069FE29 push ecx
    W32(c.edx + 0x8u, c.ecx);  // 0069FE2A mov [edx+0x08], ecx
    c.edx = R32(c.eax);  // 0069FE2D mov edx, [eax]
    c.ecx = c.esp;  // 0069FE2F mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0069FE31 mov [esp+0x30], esp
    W32(c.ecx, c.edx);  // 0069FE35 mov [ecx], edx
    CallAt(c, 0x00132B40, 0x0069FE3C);  // 0069FE37 call 0x00132B40
    c.esp = c.esp + 0x14u;  // 0069FE3C add esp, 0x14
loc_0069FE3F:
    c.ecx = R32(c.esp + 0x40u);  // 0069FE3F mov ecx, [esp+0x40]
    c.edi = c.edi + 1u;  // 0069FE43 inc edi
    c.edx = 0u;  // 0069FE44 xor edx, edx
    c.eax = c.edi - 0x1u;  // 0069FE46 lea eax, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0069FE49 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0069FE4E setl dl
    c.eax = c.edx;  // 0069FE51 mov eax, edx
    if (c.eax != 0) goto loc_0069FCF2;  // 0069FE55 jnz 0x0069FCF2
    c.ebp = 0u;  // 0069FE5B xor ebp, ebp
loc_0069FE5D:
    c.eax = c.esp + 0x74u;  // 0069FE5D lea eax, [esp+0x74]
    Push(c, c.esi);  // 0069FE61 push esi
    Push(c, c.eax);  // 0069FE62 push eax
    CallAt(c, R32(0x922B20u), 0x0069FE69);  // 0069FE63 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069FE69 mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 0069FE6B mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069FE6F mov edx, [eax+0x04]
    Push(c, 0x42C80000u);  // 0069FE72 push 0x42C80000
    Push(c, 0x43960000u);  // 0069FE77 push 0x43960000
    W32(c.esp + 0x70u, c.edx);  // 0069FE7C mov [esp+0x70], edx
    c.eax = R32(c.eax + 0x8u);  // 0069FE80 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x6Cu;  // 0069FE83 lea ecx, [esp+0x6C]
    Push(c, 0x44000000u);  // 0069FE87 push 0x44000000
    Push(c, c.ecx);  // 0069FE8C push ecx
    W32(c.esp + 0x7Cu, c.eax);  // 0069FE8D mov [esp+0x7C], eax
    CallAt(c, R32(0x922428u), 0x0069FE97);  // 0069FE91 call [0x00922428]
    c.edx = c.esp + 0x8Cu;  // 0069FE97 lea edx, [esp+0x8C]
    Push(c, c.esi);  // 0069FE9E push esi
    Push(c, c.edx);  // 0069FE9F push edx
    CallAt(c, R32(0x922B20u), 0x0069FEA6);  // 0069FEA0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069FEA6 mov ecx, [eax]
    W32(c.esp + 0x7Cu, c.ecx);  // 0069FEA8 mov [esp+0x7C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069FEAC mov edx, [eax+0x04]
    W32(c.esp + 0x80u, c.edx);  // 0069FEAF mov [esp+0x80], edx
    c.eax = R32(c.eax + 0x8u);  // 0069FEB6 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0069FEB9 push esi
    W32(c.esp + 0x88u, c.eax);  // 0069FEBA mov [esp+0x88], eax
    CallAt(c, R32(0x922B90u), 0x0069FEC7);  // 0069FEC1 call [0x00922B90]
    W32(c.esp + 0x48u, c.eax);  // 0069FEC7 mov [esp+0x48], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0069FECB fild [esp+0x48]
    c.ecx = c.esp + 0x80u;  // 0069FECF lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 0069FED6 push ecx
    FstpF(c, c.esp + 0x4Cu);  // 0069FED7 fstp [esp+0x4C]
    c.edx = R32(c.esp + 0x4Cu);  // 0069FEDB mov edx, [esp+0x4C]
    Push(c, c.edx);  // 0069FEDF push edx
    Push(c, c.esi);  // 0069FEE0 push esi
    CallAt(c, R32(0x922558u), 0x0069FEE7);  // 0069FEE1 call [0x00922558]
    c.eax = R32(0x921F94u);  // 0069FEE7 mov eax, [0x00921F94]
    c.esp = c.esp + 0x30u;  // 0069FEEC add esp, 0x30
    if (c.eax != c.ebp) {  // 0069FEF1 jz 0x0069FEF8
        c.esi = c.eax + 0x4u;  // 0069FEF3 lea esi, [eax+0x04]
        goto loc_0069FEFA;  // 0069FEF6 jmp 0x0069FEFA
    }
    c.esi = 0u;  // 0069FEF8 xor esi, esi
loc_0069FEFA:
    c.eax = c.esp + 0x24u;  // 0069FEFA lea eax, [esp+0x24]
    Push(c, 0x815D20u);  // 0069FEFE push 0x815D20
    Push(c, c.eax);  // 0069FF03 push eax
    CallAt(c, 0x0011D890, 0x0069FF09);  // 0069FF04 call 0x0011D890
    c.eax = R32(c.eax);  // 0069FF09 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0069FF0B mov ecx, [esi]
    Push(c, c.eax);  // 0069FF0D push eax
    Push(c, c.ecx);  // 0069FF0E push ecx
    CallAt(c, R32(0x9221A4u), 0x0069FF15);  // 0069FF0F call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0069FF15 add esp, 0x10
    Push(c, 0x816C58u);  // 0069FF18 push 0x816C58
    c.ecx = c.esp + 0x28u;  // 0069FF1D lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0069FF26);  // 0069FF21 call 0x0011EB50
    c.eax = R32(c.esp + 0x24u);  // 0069FF26 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x88u, uint8_t(0x18u));  // 0069FF2C mov byte ptr [esp+0x88], 0x18
    if (ua != ub) {  // 0069FF34 jz 0x0069FF3B
        c.eax = c.eax + 0x6u;  // 0069FF36 add eax, 0x06
        goto loc_0069FF3D;  // 0069FF39 jmp 0x0069FF3D
    }
    c.eax = 0u;  // 0069FF3B xor eax, eax
loc_0069FF3D:
    Push(c, c.eax);  // 0069FF3D push eax
    CallAt(c, R32(0x922320u), 0x0069FF44);  // 0069FF3E call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0069FF44 add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 0069FF47 lea ecx, [esp+0x24]
    W8(c.esp + 0x88u, uint8_t(0x16u));  // 0069FF4B mov byte ptr [esp+0x88], 0x16
    CallAt(c, 0x0011D640, 0x0069FF58);  // 0069FF53 call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 0069FF58 mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x88u, uint8_t(0x12u));  // 0069FF5E mov byte ptr [esp+0x88], 0x12
    if (ua != ub) {  // 0069FF66 jz 0x0069FF71
        Push(c, c.eax);  // 0069FF68 push eax
        CallAt(c, 0x002F5E10, 0x0069FF6E);  // 0069FF69 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0069FF6E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 0069FF71 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x88u, 0xFFFFFFFFu);  // 0069FF77 mov dword ptr [esp+0x88], 0xFFFFFFFF
    if (ua != ub) {  // 0069FF82 jz 0x0069FF8D
        Push(c, c.eax);  // 0069FF84 push eax
        CallAt(c, 0x002F5E10, 0x0069FF8A);  // 0069FF85 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0069FF8A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x80u);  // 0069FF8D mov ecx, [esp+0x80]
    c.edi = Pop(c);  // 0069FF94 pop edi
    c.esi = Pop(c);  // 0069FF95 pop esi
    c.ebp = Pop(c);  // 0069FF96 pop ebp
    W32(c.fs_base, c.ecx);  // 0069FF97 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069FF9E pop ebx
    c.esp = c.esp + 0x7Cu;  // 0069FF9F add esp, 0x7C
    return Ret(c);  // 0069FFA2 ret
}

// BroLvl_omaha_beach_BunkerCourtSpawner_WaitNotifyLoop_6A24A6 (006A24A6): a piece of BroLvl_omaha_beach_BunkerCourtSpawner (+0xBB6); the texts mortar_pit_destroyed, done; calls ScrWait_NotifyName, Scr_WaitFrames, DynArray_Resize4_PROLOGUE, DynArray_Resize, ScriptString_FromText, ScriptString_Release, Scr_Free; the script interface's 0x9222C4, 0x922B20, 0x9222CC, 0x9222BC, 0x9222D4; a loop
void BroLvl_omaha_beach_BunkerCourtSpawner_WaitNotifyLoop_6A24A6(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_006A24A6;
loc_006A1FC4:
    c.edi = R32(c.esp + 0x20u);  // 006A1FC4 mov edi, [esp+0x20]
    c.eax = R32(c.eax + 0x4u);  // 006A1FC8 mov eax, [eax+0x04]
    Push(c, 0x816FA8u);  // 006A1FCB push 0x816FA8
    Push(c, c.ecx);  // 006A1FD0 push ecx
    c.ecx = c.esp;  // 006A1FD1 mov ecx, esp
    c.ebx = 0x3u;  // 006A1FD3 mov ebx, 0x03
    W32(c.esp + 0x90u, c.esp);  // 006A1FD8 mov [esp+0x90], esp
    W32(c.ecx, c.eax);  // 006A1FDF mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006A1FE6);  // 006A1FE1 call 0x0011E750
    Push(c, 0x0u);  // 006A1FE6 push 0x00
    CallAt(c, 0x0011E540, 0x006A1FED);  // 006A1FE8 call 0x0011E540
    c.eax = R32(0x921F94u);  // 006A1FED mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x9F4u);  // 006A1FF2 mov ecx, [eax+0x9F4]
    c.esp = c.esp + 0xCu;  // 006A1FF8 add esp, 0x0C
    if (c.ecx == 0x2u) {  // 006A1FFE jnz 0x006A200E
        c.ecx = R32(0x922EC0u);  // 006A2000 mov ecx, [0x00922EC0]
        Push(c, c.ecx);  // 006A2006 push ecx
        Push(c, 0xA065ABD8u);  // 006A2007 push 0xA065ABD8
        goto loc_006A201F;  // 006A200C jmp 0x006A201F
    }
    if (c.ecx != 0x1u) goto loc_006A2034;  // 006A2011 jnz 0x006A2034
    c.edx = R32(0x922EC0u);  // 006A2013 mov edx, [0x00922EC0]
    Push(c, c.edx);  // 006A2019 push edx
    Push(c, 0xA065ABDBu);  // 006A201A push 0xA065ABDB
loc_006A201F:
    c.eax = R32(c.eax + 0x850u);  // 006A201F mov eax, [eax+0x850]
    Push(c, c.eax);  // 006A2025 push eax
    CallAt(c, R32(0x9222C4u), 0x006A202C);  // 006A2026 call [0x009222C4]
    c.eax = R32(0x921F94u);  // 006A202C mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 006A2031 add esp, 0x0C
loc_006A2034:
    c.ecx = R32(c.eax + 0x8D8u);  // 006A2034 mov ecx, [eax+0x8D8]
    ua = c.ecx; ub = 0x1u;
    c.esi = c.eax + 0x8D0u;  // 006A203D lea esi, [eax+0x8D0]
    if (ua <= ub) {  // 006A2043 jnbe 0x006A2055
        Push(c, 0x5u);  // 006A2045 push 0x05
        Push(c, 0x2u);  // 006A2047 push 0x02
        c.ecx = c.esi;  // 006A2049 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A2050);  // 006A204B call 0x0045CAD0
        c.eax = R32(0x921F94u);  // 006A2050 mov eax, [0x00921F94]
    }
    c.ecx = R32(c.esi);  // 006A2055 mov ecx, [esi]
    c.edx = R32(c.ecx + 0x4u);  // 006A2057 mov edx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 006A205A add ecx, 0x04
    if (c.edx != 0x1u) goto loc_006A21B4;  // 006A2060 jnz 0x006A21B4
    c.ecx = R32(c.eax + 0x8D8u);  // 006A2066 mov ecx, [eax+0x8D8]
    ua = c.ecx; ub = c.ebx;
    c.esi = c.eax + 0x8D0u;  // 006A206E lea esi, [eax+0x8D0]
    if (ua <= ub) {  // 006A2074 jnbe 0x006A2086
        Push(c, 0x7u);  // 006A2076 push 0x07
        Push(c, 0x4u);  // 006A2078 push 0x04
        c.ecx = c.esi;  // 006A207A mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A2081);  // 006A207C call 0x0045CAD0
        c.eax = R32(0x921F94u);  // 006A2081 mov eax, [0x00921F94]
    }
    c.ecx = R32(c.esi);  // 006A2086 mov ecx, [esi]
    c.edx = R32(c.ecx + 0xCu);  // 006A2088 mov edx, [ecx+0x0C]
    c.ecx = c.ecx + 0xCu;  // 006A208B add ecx, 0x0C
    if (c.edx == 0x1u) {  // 006A2091 jnz 0x006A20E4
        if (c.edi <= 0x2u) {  // 006A2096 jnbe 0x006A20AC
            Push(c, 0x6u);  // 006A2098 push 0x06
            Push(c, c.ebx);  // 006A209A push ebx
            c.ecx = c.esp + 0x20u;  // 006A209B lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x006A20A4);  // 006A209F call 0x00015A90
            c.ebp = R32(c.esp + 0x18u);  // 006A20A4 mov ebp, [esp+0x18]
            c.edi = R32(c.esp + 0x20u);  // 006A20A8 mov edi, [esp+0x20]
        }
        c.eax = R32(c.ebp + 0x8u);  // 006A20AC mov eax, [ebp+0x08]
        Push(c, c.eax);  // 006A20AF push eax
        c.ecx = c.esp + 0x90u;  // 006A20B0 lea ecx, [esp+0x90]
        Push(c, c.ecx);  // 006A20B7 push ecx
        CallAt(c, R32(0x922B20u), 0x006A20BE);  // 006A20B8 call [0x00922B20]
        c.edx = R32(c.eax);  // 006A20BE mov edx, [eax]
        W32(c.esp + 0x2Cu, c.edx);  // 006A20C0 mov [esp+0x2C], edx
        c.ecx = R32(c.eax + 0x4u);  // 006A20C4 mov ecx, [eax+0x04]
        W32(c.esp + 0x30u, c.ecx);  // 006A20C7 mov [esp+0x30], ecx
        c.edx = R32(c.eax + 0x8u);  // 006A20CB mov edx, [eax+0x08]
        c.eax = R32(0x921F94u);  // 006A20CE mov eax, [0x00921F94]
        c.ecx = c.esp + 0x2Cu;  // 006A20D3 lea ecx, [esp+0x2C]
        W32(c.esp + 0x34u, c.edx);  // 006A20D7 mov [esp+0x34], edx
        c.eax = R32(c.eax + 0x850u);  // 006A20DB mov eax, [eax+0x850]
        Push(c, c.ecx);  // 006A20E1 push ecx
        goto loc_006A2163;  // 006A20E2 jmp 0x006A2163
    }
    c.esi = c.eax + 0x8D0u;  // 006A20E4 lea esi, [eax+0x8D0]
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 006A20EE jnbe 0x006A20FA
        Push(c, 0x6u);  // 006A20F0 push 0x06
        Push(c, c.ebx);  // 006A20F2 push ebx
        c.ecx = c.esi;  // 006A20F3 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A20FA);  // 006A20F5 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006A20FA mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 006A20FC mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 006A20FF add eax, 0x08
    if (c.ecx != 0x1u) goto loc_006A216D;  // 006A2105 jnz 0x006A216D
    if (c.edi <= c.ebx) {  // 006A2109 jnbe 0x006A2120
        Push(c, 0x7u);  // 006A210B push 0x07
        Push(c, 0x4u);  // 006A210D push 0x04
        c.ecx = c.esp + 0x20u;  // 006A210F lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006A2118);  // 006A2113 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006A2118 mov ebp, [esp+0x18]
        c.edi = R32(c.esp + 0x20u);  // 006A211C mov edi, [esp+0x20]
    }
    c.edx = R32(c.ebp + 0xCu);  // 006A2120 mov edx, [ebp+0x0C]
    Push(c, c.edx);  // 006A2123 push edx
    c.eax = c.esp + 0xCCu;  // 006A2124 lea eax, [esp+0xCC]
    Push(c, c.eax);  // 006A212B push eax
    CallAt(c, R32(0x922B20u), 0x006A2132);  // 006A212C call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A2132 mov ecx, [eax]
    W32(c.esp + 0x84u, c.ecx);  // 006A2134 mov [esp+0x84], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A213B mov edx, [eax+0x04]
    c.ecx = R32(0x921F94u);  // 006A213E mov ecx, [0x00921F94]
    W32(c.esp + 0x88u, c.edx);  // 006A2144 mov [esp+0x88], edx
    c.eax = R32(c.eax + 0x8u);  // 006A214B mov eax, [eax+0x08]
    c.edx = c.esp + 0x84u;  // 006A214E lea edx, [esp+0x84]
    W32(c.esp + 0x8Cu, c.eax);  // 006A2155 mov [esp+0x8C], eax
    c.eax = R32(c.ecx + 0x850u);  // 006A215C mov eax, [ecx+0x850]
    Push(c, c.edx);  // 006A2162 push edx
loc_006A2163:
    Push(c, c.eax);  // 006A2163 push eax
    CallAt(c, R32(0x9222CCu), 0x006A216A);  // 006A2164 call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 006A216A add esp, 0x10
loc_006A216D:
    Push(c, 0x83AE34u);  // 006A216D push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 006A2172 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A217B);  // 006A2176 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006A217B mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006A2180 mov eax, [eax+0x850]
    c.ecx = c.esp + 0x10u;  // 006A2186 lea ecx, [esp+0x10]
    c.eax = c.eax + 1u;  // 006A218A inc eax
    Push(c, c.ecx);  // 006A218B push ecx
    Push(c, c.eax);  // 006A218C push eax
    W8(c.esp + 0xF0u, uint8_t(0xFu));  // 006A218D mov byte ptr [esp+0xF0], 0x0F
    CallAt(c, R32(0x9222BCu), 0x006A219B);  // 006A2195 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A219B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006A219E lea ecx, [esp+0x10]
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A21A2 mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A21AF);  // 006A21AA call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A21AF mov eax, [0x00921F94]
loc_006A21B4:
    c.ecx = R32(c.eax + 0x8D8u);  // 006A21B4 mov ecx, [eax+0x8D8]
    ua = c.ecx; ub = 0x2u;
    c.esi = c.eax + 0x8D0u;  // 006A21BD lea esi, [eax+0x8D0]
    if (ua <= ub) {  // 006A21C3 jnbe 0x006A21D4
        Push(c, 0x6u);  // 006A21C5 push 0x06
        Push(c, c.ebx);  // 006A21C7 push ebx
        c.ecx = c.esi;  // 006A21C8 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A21CF);  // 006A21CA call 0x0045CAD0
        c.eax = R32(0x921F94u);  // 006A21CF mov eax, [0x00921F94]
    }
    c.ecx = R32(c.esi);  // 006A21D4 mov ecx, [esi]
    c.edx = R32(c.ecx + 0x8u);  // 006A21D6 mov edx, [ecx+0x08]
    c.ecx = c.ecx + 0x8u;  // 006A21D9 add ecx, 0x08
    if (c.edx != 0x1u) goto loc_006A232C;  // 006A21DF jnz 0x006A232C
    c.ecx = R32(c.eax + 0x8D8u);  // 006A21E5 mov ecx, [eax+0x8D8]
    ua = c.ecx; ub = c.ebx;
    c.esi = c.eax + 0x8D0u;  // 006A21ED lea esi, [eax+0x8D0]
    if (ua <= ub) {  // 006A21F3 jnbe 0x006A2205
        Push(c, 0x7u);  // 006A21F5 push 0x07
        Push(c, 0x4u);  // 006A21F7 push 0x04
        c.ecx = c.esi;  // 006A21F9 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A2200);  // 006A21FB call 0x0045CAD0
        c.eax = R32(0x921F94u);  // 006A2200 mov eax, [0x00921F94]
    }
    c.ecx = R32(c.esi);  // 006A2205 mov ecx, [esi]
    c.edx = R32(c.ecx + 0xCu);  // 006A2207 mov edx, [ecx+0x0C]
    c.ecx = c.ecx + 0xCu;  // 006A220A add ecx, 0x0C
    if (c.edx == 0x1u) {  // 006A2210 jnz 0x006A2265
        if (c.edi <= 0x1u) {  // 006A2215 jnbe 0x006A222C
            Push(c, 0x5u);  // 006A2217 push 0x05
            Push(c, 0x2u);  // 006A2219 push 0x02
            c.ecx = c.esp + 0x20u;  // 006A221B lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x006A2224);  // 006A221F call 0x00015A90
            c.ebp = R32(c.esp + 0x18u);  // 006A2224 mov ebp, [esp+0x18]
            c.edi = R32(c.esp + 0x20u);  // 006A2228 mov edi, [esp+0x20]
        }
        c.edx = R32(c.ebp + 0x4u);  // 006A222C mov edx, [ebp+0x04]
        Push(c, c.edx);  // 006A222F push edx
        c.eax = c.esp + 0xB4u;  // 006A2230 lea eax, [esp+0xB4]
        Push(c, c.eax);  // 006A2237 push eax
        CallAt(c, R32(0x922B20u), 0x006A223E);  // 006A2238 call [0x00922B20]
        c.ecx = R32(c.eax);  // 006A223E mov ecx, [eax]
        W32(c.esp + 0x6Cu, c.ecx);  // 006A2240 mov [esp+0x6C], ecx
        c.edx = R32(c.eax + 0x4u);  // 006A2244 mov edx, [eax+0x04]
        c.ecx = R32(0x921F94u);  // 006A2247 mov ecx, [0x00921F94]
        W32(c.esp + 0x70u, c.edx);  // 006A224D mov [esp+0x70], edx
        c.eax = R32(c.eax + 0x8u);  // 006A2251 mov eax, [eax+0x08]
        c.edx = c.esp + 0x6Cu;  // 006A2254 lea edx, [esp+0x6C]
        W32(c.esp + 0x74u, c.eax);  // 006A2258 mov [esp+0x74], eax
        c.eax = R32(c.ecx + 0x850u);  // 006A225C mov eax, [ecx+0x850]
        Push(c, c.edx);  // 006A2262 push edx
        goto loc_006A22D8;  // 006A2263 jmp 0x006A22D8
    }
    c.esi = c.eax + 0x8D0u;  // 006A2265 lea esi, [eax+0x8D0]
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 006A226F jnbe 0x006A227C
        Push(c, 0x5u);  // 006A2271 push 0x05
        Push(c, 0x2u);  // 006A2273 push 0x02
        c.ecx = c.esi;  // 006A2275 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A227C);  // 006A2277 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006A227C mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 006A227E mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 006A2281 add eax, 0x04
    if (c.ecx != 0x1u) goto loc_006A22E2;  // 006A2287 jnz 0x006A22E2
    if (c.edi <= c.ebx) {  // 006A228B jnbe 0x006A22A2
        Push(c, 0x7u);  // 006A228D push 0x07
        Push(c, 0x4u);  // 006A228F push 0x04
        c.ecx = c.esp + 0x20u;  // 006A2291 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006A229A);  // 006A2295 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006A229A mov ebp, [esp+0x18]
        c.edi = R32(c.esp + 0x20u);  // 006A229E mov edi, [esp+0x20]
    }
    c.eax = R32(c.ebp + 0xCu);  // 006A22A2 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 006A22A5 push eax
    c.ecx = c.esp + 0x9Cu;  // 006A22A6 lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 006A22AD push ecx
    CallAt(c, R32(0x922B20u), 0x006A22B4);  // 006A22AE call [0x00922B20]
    c.edx = R32(c.eax);  // 006A22B4 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 006A22B6 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 006A22BA mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 006A22BD mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 006A22C1 mov edx, [eax+0x08]
    c.eax = R32(0x921F94u);  // 006A22C4 mov eax, [0x00921F94]
    c.ecx = c.esp + 0x54u;  // 006A22C9 lea ecx, [esp+0x54]
    W32(c.esp + 0x5Cu, c.edx);  // 006A22CD mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x850u);  // 006A22D1 mov eax, [eax+0x850]
    Push(c, c.ecx);  // 006A22D7 push ecx
loc_006A22D8:
    Push(c, c.eax);  // 006A22D8 push eax
    CallAt(c, R32(0x9222CCu), 0x006A22DF);  // 006A22D9 call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 006A22DF add esp, 0x10
loc_006A22E2:
    Push(c, 0x83AE34u);  // 006A22E2 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 006A22E7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A22F0);  // 006A22EB call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006A22F0 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006A22F6 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x14u;  // 006A22FC lea ecx, [esp+0x14]
    c.eax = c.eax + 0x2u;  // 006A2300 add eax, 0x02
    Push(c, c.ecx);  // 006A2303 push ecx
    Push(c, c.eax);  // 006A2304 push eax
    W8(c.esp + 0xF0u, uint8_t(0x10u));  // 006A2305 mov byte ptr [esp+0xF0], 0x10
    CallAt(c, R32(0x9222BCu), 0x006A2313);  // 006A230D call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A2313 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006A2316 lea ecx, [esp+0x14]
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A231A mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A2327);  // 006A2322 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A2327 mov eax, [0x00921F94]
loc_006A232C:
    c.ecx = R32(c.eax + 0x8D8u);  // 006A232C mov ecx, [eax+0x8D8]
    ua = c.ecx; ub = c.ebx;
    c.esi = c.eax + 0x8D0u;  // 006A2334 lea esi, [eax+0x8D0]
    if (ua <= ub) {  // 006A233A jnbe 0x006A234C
        Push(c, 0x7u);  // 006A233C push 0x07
        Push(c, 0x4u);  // 006A233E push 0x04
        c.ecx = c.esi;  // 006A2340 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A2347);  // 006A2342 call 0x0045CAD0
        c.eax = R32(0x921F94u);  // 006A2347 mov eax, [0x00921F94]
    }
    c.ecx = R32(c.esi);  // 006A234C mov ecx, [esi]
    c.edx = R32(c.ecx + 0xCu);  // 006A234E mov edx, [ecx+0x0C]
    c.ecx = c.ecx + 0xCu;  // 006A2351 add ecx, 0x0C
    if (c.edx != 0x1u) goto loc_006A249F;  // 006A2357 jnz 0x006A249F
    c.ecx = R32(c.eax + 0x8D8u);  // 006A235D mov ecx, [eax+0x8D8]
    ua = c.ecx; ub = 0x2u;
    c.esi = c.eax + 0x8D0u;  // 006A2366 lea esi, [eax+0x8D0]
    if (ua <= ub) {  // 006A236C jnbe 0x006A237D
        Push(c, 0x6u);  // 006A236E push 0x06
        Push(c, c.ebx);  // 006A2370 push ebx
        c.ecx = c.esi;  // 006A2371 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A2378);  // 006A2373 call 0x0045CAD0
        c.eax = R32(0x921F94u);  // 006A2378 mov eax, [0x00921F94]
    }
    c.ecx = R32(c.esi);  // 006A237D mov ecx, [esi]
    c.edx = R32(c.ecx + 0x8u);  // 006A237F mov edx, [ecx+0x08]
    c.ecx = c.ecx + 0x8u;  // 006A2382 add ecx, 0x08
    if (c.edx == 0x1u) {  // 006A2388 jnz 0x006A23D9
        if (c.edi <= 0x1u) {  // 006A238D jnbe 0x006A23A0
            Push(c, 0x5u);  // 006A238F push 0x05
            Push(c, 0x2u);  // 006A2391 push 0x02
            c.ecx = c.esp + 0x20u;  // 006A2393 lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x006A239C);  // 006A2397 call 0x00015A90
            c.ebp = R32(c.esp + 0x18u);  // 006A239C mov ebp, [esp+0x18]
        }
        c.edx = R32(c.ebp + 0x4u);  // 006A23A0 mov edx, [ebp+0x04]
        Push(c, c.edx);  // 006A23A3 push edx
        c.eax = c.esp + 0xA8u;  // 006A23A4 lea eax, [esp+0xA8]
        Push(c, c.eax);  // 006A23AB push eax
        CallAt(c, R32(0x922B20u), 0x006A23B2);  // 006A23AC call [0x00922B20]
        c.ecx = R32(c.eax);  // 006A23B2 mov ecx, [eax]
        W32(c.esp + 0x60u, c.ecx);  // 006A23B4 mov [esp+0x60], ecx
        c.edx = R32(c.eax + 0x4u);  // 006A23B8 mov edx, [eax+0x04]
        c.ecx = R32(0x921F94u);  // 006A23BB mov ecx, [0x00921F94]
        W32(c.esp + 0x64u, c.edx);  // 006A23C1 mov [esp+0x64], edx
        c.eax = R32(c.eax + 0x8u);  // 006A23C5 mov eax, [eax+0x08]
        c.edx = c.esp + 0x60u;  // 006A23C8 lea edx, [esp+0x60]
        W32(c.esp + 0x68u, c.eax);  // 006A23CC mov [esp+0x68], eax
        c.eax = R32(c.ecx + 0x850u);  // 006A23D0 mov eax, [ecx+0x850]
        Push(c, c.edx);  // 006A23D6 push edx
        goto loc_006A244B;  // 006A23D7 jmp 0x006A244B
    }
    c.esi = c.eax + 0x8D0u;  // 006A23D9 lea esi, [eax+0x8D0]
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 006A23E3 jnbe 0x006A23F0
        Push(c, 0x5u);  // 006A23E5 push 0x05
        Push(c, 0x2u);  // 006A23E7 push 0x02
        c.ecx = c.esi;  // 006A23E9 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006A23F0);  // 006A23EB call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006A23F0 mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 006A23F2 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 006A23F5 add eax, 0x04
    if (c.ecx != 0x1u) goto loc_006A2455;  // 006A23FB jnz 0x006A2455
    if (c.edi <= 0x2u) {  // 006A2400 jnbe 0x006A2412
        Push(c, 0x6u);  // 006A2402 push 0x06
        Push(c, c.ebx);  // 006A2404 push ebx
        c.ecx = c.esp + 0x20u;  // 006A2405 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006A240E);  // 006A2409 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006A240E mov ebp, [esp+0x18]
    }
    c.eax = R32(c.ebp + 0x8u);  // 006A2412 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 006A2415 push eax
    c.ecx = c.esp + 0xC0u;  // 006A2416 lea ecx, [esp+0xC0]
    Push(c, c.ecx);  // 006A241D push ecx
    CallAt(c, R32(0x922B20u), 0x006A2424);  // 006A241E call [0x00922B20]
    c.edx = R32(c.eax);  // 006A2424 mov edx, [eax]
    W32(c.esp + 0x78u, c.edx);  // 006A2426 mov [esp+0x78], edx
    c.ecx = R32(c.eax + 0x4u);  // 006A242A mov ecx, [eax+0x04]
    W32(c.esp + 0x7Cu, c.ecx);  // 006A242D mov [esp+0x7C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006A2431 mov edx, [eax+0x08]
    c.eax = R32(0x921F94u);  // 006A2434 mov eax, [0x00921F94]
    c.ecx = c.esp + 0x78u;  // 006A2439 lea ecx, [esp+0x78]
    W32(c.esp + 0x80u, c.edx);  // 006A243D mov [esp+0x80], edx
    c.eax = R32(c.eax + 0x850u);  // 006A2444 mov eax, [eax+0x850]
    Push(c, c.ecx);  // 006A244A push ecx
loc_006A244B:
    Push(c, c.eax);  // 006A244B push eax
    CallAt(c, R32(0x9222CCu), 0x006A2452);  // 006A244C call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 006A2452 add esp, 0x10
loc_006A2455:
    Push(c, 0x83AE34u);  // 006A2455 push 0x83AE34
    c.ecx = c.esp + 0x34u;  // 006A245A lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x006A2463);  // 006A245E call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006A2463 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006A2469 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x30u;  // 006A246F lea ecx, [esp+0x30]
    c.eax = c.eax + 0x3u;  // 006A2473 add eax, 0x03
    Push(c, c.ecx);  // 006A2476 push ecx
    Push(c, c.eax);  // 006A2477 push eax
    W8(c.esp + 0xF0u, uint8_t(0x11u));  // 006A2478 mov byte ptr [esp+0xF0], 0x11
    CallAt(c, R32(0x9222BCu), 0x006A2486);  // 006A2480 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006A2486 add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 006A2489 lea ecx, [esp+0x30]
    W8(c.esp + 0xE8u, uint8_t(0x1u));  // 006A248D mov byte ptr [esp+0xE8], 0x01
    CallAt(c, 0x0011D640, 0x006A249A);  // 006A2495 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A249A mov eax, [0x00921F94]
loc_006A249F:
    c.esi = 0x1u;  // 006A249F mov esi, 0x01
    goto loc_006A24B0;  // 006A24A4 jmp 0x006A24B0
loc_006A24A6:
    c.esp = c.esp;  // 006A24A6 lea esp, [esp]
    c.ecx = c.ecx;  // 006A24AD lea ecx, [ecx]
loc_006A24B0:
    c.ecx = R32(c.eax + 0x8D8u);  // 006A24B0 mov ecx, [eax+0x8D8]
    ua = c.esi; ub = c.ecx;
    c.edi = c.eax + 0x8D0u;  // 006A24B8 lea edi, [eax+0x8D0]
    if (ua >= ub) {  // 006A24BE jb 0x006A24D4
        c.eax = c.esi + 0x1u;  // 006A24C0 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006A24C3 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006A24C6 push ecx
        Push(c, c.eax);  // 006A24C7 push eax
        c.ecx = c.edi;  // 006A24C8 mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x006A24CF);  // 006A24CA call 0x0045CAD0
        c.eax = R32(0x921F94u);  // 006A24CF mov eax, [0x00921F94]
    }
    c.edx = R32(c.edi);  // 006A24D4 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 006A24D6 lea ecx, [edx+esi*4]
    if (R32(c.ecx) != 0x0u) {  // 006A24DC jz 0x006A24ED
        c.esi = c.esi + 1u;  // 006A24DE inc esi
        c.ecx = 0u;  // 006A24DF xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.esi) < int32_t(0x4u)) ? 1u : 0u);  // 006A24E4 setl cl
        if (c.ecx != 0) goto loc_006A24B0;  // 006A24E9 jnz 0x006A24B0
        goto loc_006A2565;  // 006A24EB jmp 0x006A2565
    }
    if (c.esi >= R32(c.esp + 0x20u)) {  // 006A24F1 jb 0x006A2508
        c.eax = c.esi + 0x4u;  // 006A24F3 lea eax, [esi+0x04]
        Push(c, c.eax);  // 006A24F6 push eax
        c.ecx = c.esi + 0x1u;  // 006A24F7 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006A24FA push ecx
        c.ecx = c.esp + 0x20u;  // 006A24FB lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006A2504);  // 006A24FF call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 006A2504 mov ebp, [esp+0x18]
    }
    c.edx = R32(c.ebp + c.esi * 4);  // 006A2508 mov edx, [ebp+esi*4]
    c.eax = c.ebp + c.esi * 4;  // 006A250C lea eax, [ebp+esi*4]
    Push(c, c.edx);  // 006A2510 push edx
    c.eax = c.esp + 0xD8u;  // 006A2511 lea eax, [esp+0xD8]
    Push(c, c.eax);  // 006A2518 push eax
    CallAt(c, R32(0x922B20u), 0x006A251F);  // 006A2519 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A251F mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 006A2521 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A2525 mov edx, [eax+0x04]
    c.ecx = R32(0x921F94u);  // 006A2528 mov ecx, [0x00921F94]
    W32(c.esp + 0x4Cu, c.edx);  // 006A252E mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 006A2532 mov eax, [eax+0x08]
    c.edx = c.esp + 0x48u;  // 006A2535 lea edx, [esp+0x48]
    W32(c.esp + 0x50u, c.eax);  // 006A2539 mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x850u);  // 006A253D mov eax, [ecx+0x850]
    Push(c, c.edx);  // 006A2543 push edx
    Push(c, c.eax);  // 006A2544 push eax
    CallAt(c, R32(0x9222CCu), 0x006A254B);  // 006A2545 call [0x009222CC]
    c.eax = R32(0x921F94u);  // 006A254B mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006A2550 mov eax, [eax+0x850]
    Push(c, c.eax);  // 006A2556 push eax
    CallAt(c, R32(0x9222D4u), 0x006A255D);  // 006A2557 call [0x009222D4]
    c.eax = R32(0x921F94u);  // 006A255D mov eax, [0x00921F94]
    c.esp = c.esp + 0x14u;  // 006A2562 add esp, 0x14
loc_006A2565:
    c.ecx = R32(c.eax + 0x9F4u);  // 006A2565 mov ecx, [eax+0x9F4]
    c.edx = 0u;  // 006A256B xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 006A256F setnle dl
    c.ecx = c.edx;  // 006A2572 mov ecx, edx
    if (c.ecx != 0) goto loc_006A1FC4;  // 006A2576 jnz 0x006A1FC4
    ua = c.ebp;
    W8(c.esp + 0xE8u, uint8_t(0x0u));  // 006A257E mov byte ptr [esp+0xE8], 0x00
    if (ua != 0) {  // 006A2586 jz 0x006A2591
        Push(c, c.ebp);  // 006A2588 push ebp
        CallAt(c, 0x002F5E10, 0x006A258E);  // 006A2589 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A258E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x34u);  // 006A2591 mov eax, [esp+0x34]
    ua = c.eax;
    W32(c.esp + 0xE8u, 0xFFFFFFFFu);  // 006A2597 mov dword ptr [esp+0xE8], 0xFFFFFFFF
    if (ua != 0) {  // 006A25A2 jz 0x006A25AD
        Push(c, c.eax);  // 006A25A4 push eax
        CallAt(c, 0x002F5E10, 0x006A25AA);  // 006A25A5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A25AA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xE0u);  // 006A25AD mov ecx, [esp+0xE0]
    c.edi = Pop(c);  // 006A25B4 pop edi
    c.esi = Pop(c);  // 006A25B5 pop esi
    c.ebp = Pop(c);  // 006A25B6 pop ebp
    W32(c.fs_base, c.ecx);  // 006A25B7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A25BE pop ebx
    c.esp = c.esp + 0xDCu;  // 006A25BF add esp, 0xDC
    return Ret(c);  // 006A25C5 ret
}

// BroLvl_omaha_beach_FinalObjectiveCounter_WaitNotifyLoop_6A6790 (006A6790): a piece of BroLvl_omaha_beach_FinalObjectiveCounter (+0xBE0); the texts tag_gunner_1, tag_loader_1, tag_passenger_1, tag_passenger_2, tag_passenger_5, tag_passenger_9, tag_passenger_6, script_model, c_1stInffall_Multi_2E, boat_drone, tag_Hawkins, tag_Bloomfield, tag_Kelly, tag_Smith, lci_sinking; calls DynArray_ReserveString_PROLOGUE, ScriptString_SetText, ScriptString_FromText, ScriptString_Release, ScriptString_Copy, ScrWait_NotifyName, Scr_Wait, Scr_Free; the script interface's 0x922B20, 0x9222F0, 0x922674, 0x922B54, 0x9224F4, 0x922928, 0x92216C, 0x922A40; a loop; an SEH frame
void BroLvl_omaha_beach_FinalObjectiveCounter_WaitNotifyLoop_6A6790(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A6790 push 0xFFFFFFFF
    Push(c, 0x35CD9Au);  // 006A6792 push 0x35CD9A
    c.eax = R32(c.fs_base);  // 006A6797 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A679D push eax
    W32(c.fs_base, c.esp);  // 006A679E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 006A67A5 sub esp, 0x4C
    Push(c, c.ebx);  // 006A67A8 push ebx
    Push(c, c.ebp);  // 006A67A9 push ebp
    c.ebx = 0u;  // 006A67AA xor ebx, ebx
    Push(c, c.esi);  // 006A67AC push esi
    Push(c, c.edi);  // 006A67AD push edi
    W32(c.esp + 0x20u, c.ebx);  // 006A67AE mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006A67B2 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006A67B6 mov [esp+0x28], ebx
    Push(c, 0x4u);  // 006A67BA push 0x04
    Push(c, 0x1u);  // 006A67BC push 0x01
    c.ecx = c.esp + 0x28u;  // 006A67BE lea ecx, [esp+0x28]
    W32(c.esp + 0x6Cu, c.ebx);  // 006A67C2 mov [esp+0x6C], ebx
    CallAt(c, 0x0045C2E0, 0x006A67CB);  // 006A67C6 call 0x0045C2E0
    c.edi = R32(c.esp + 0x20u);  // 006A67CB mov edi, [esp+0x20]
    Push(c, 0x817450u);  // 006A67CF push 0x817450
    c.ecx = c.edi;  // 006A67D4 mov ecx, edi
    CallAt(c, 0x0011DD20, 0x006A67DB);  // 006A67D6 call 0x0011DD20
    if (R32(c.esp + 0x28u) > 0x1u) {  // 006A67E0 jbe 0x006A67E7
        c.ecx = c.edi + 0x4u;  // 006A67E2 lea ecx, [edi+0x04]
        goto loc_006A67FF;  // 006A67E5 jmp 0x006A67FF
    }
    Push(c, 0x5u);  // 006A67E7 push 0x05
    Push(c, 0x2u);  // 006A67E9 push 0x02
    c.ecx = c.esp + 0x28u;  // 006A67EB lea ecx, [esp+0x28]
    CallAt(c, 0x0045C2E0, 0x006A67F4);  // 006A67EF call 0x0045C2E0
    c.ecx = R32(c.esp + 0x20u);  // 006A67F4 mov ecx, [esp+0x20]
    c.edi = R32(c.esp + 0x20u);  // 006A67F8 mov edi, [esp+0x20]
    c.ecx = c.ecx + 0x4u;  // 006A67FC add ecx, 0x04
loc_006A67FF:
    Push(c, 0x817440u);  // 006A67FF push 0x817440
    CallAt(c, 0x0011DD20, 0x006A6809);  // 006A6804 call 0x0011DD20
    if (R32(c.esp + 0x28u) > 0x2u) {  // 006A680E jbe 0x006A6815
        c.ecx = c.edi + 0x8u;  // 006A6810 lea ecx, [edi+0x08]
        goto loc_006A682D;  // 006A6813 jmp 0x006A682D
    }
    Push(c, 0x6u);  // 006A6815 push 0x06
    Push(c, 0x3u);  // 006A6817 push 0x03
    c.ecx = c.esp + 0x28u;  // 006A6819 lea ecx, [esp+0x28]
    CallAt(c, 0x0045C2E0, 0x006A6822);  // 006A681D call 0x0045C2E0
    c.ecx = R32(c.esp + 0x20u);  // 006A6822 mov ecx, [esp+0x20]
    c.edi = R32(c.esp + 0x20u);  // 006A6826 mov edi, [esp+0x20]
    c.ecx = c.ecx + 0x8u;  // 006A682A add ecx, 0x08
loc_006A682D:
    Push(c, 0x817430u);  // 006A682D push 0x817430
    CallAt(c, 0x0011DD20, 0x006A6837);  // 006A6832 call 0x0011DD20
    if (R32(c.esp + 0x28u) > 0x3u) {  // 006A683C jbe 0x006A6843
        c.ecx = c.edi + 0xCu;  // 006A683E lea ecx, [edi+0x0C]
        goto loc_006A685B;  // 006A6841 jmp 0x006A685B
    }
    Push(c, 0x7u);  // 006A6843 push 0x07
    Push(c, 0x4u);  // 006A6845 push 0x04
    c.ecx = c.esp + 0x28u;  // 006A6847 lea ecx, [esp+0x28]
    CallAt(c, 0x0045C2E0, 0x006A6850);  // 006A684B call 0x0045C2E0
    c.ecx = R32(c.esp + 0x20u);  // 006A6850 mov ecx, [esp+0x20]
    c.edi = R32(c.esp + 0x20u);  // 006A6854 mov edi, [esp+0x20]
    c.ecx = c.ecx + 0xCu;  // 006A6858 add ecx, 0x0C
loc_006A685B:
    Push(c, 0x817420u);  // 006A685B push 0x817420
    CallAt(c, 0x0011DD20, 0x006A6865);  // 006A6860 call 0x0011DD20
    if (R32(c.esp + 0x28u) > 0x4u) {  // 006A686A jbe 0x006A6871
        c.ecx = c.edi + 0x10u;  // 006A686C lea ecx, [edi+0x10]
        goto loc_006A6889;  // 006A686F jmp 0x006A6889
    }
    Push(c, 0x8u);  // 006A6871 push 0x08
    Push(c, 0x5u);  // 006A6873 push 0x05
    c.ecx = c.esp + 0x28u;  // 006A6875 lea ecx, [esp+0x28]
    CallAt(c, 0x0045C2E0, 0x006A687E);  // 006A6879 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x20u);  // 006A687E mov ecx, [esp+0x20]
    c.edi = R32(c.esp + 0x20u);  // 006A6882 mov edi, [esp+0x20]
    c.ecx = c.ecx + 0x10u;  // 006A6886 add ecx, 0x10
loc_006A6889:
    Push(c, 0x817410u);  // 006A6889 push 0x817410
    CallAt(c, 0x0011DD20, 0x006A6893);  // 006A688E call 0x0011DD20
    if (R32(c.esp + 0x28u) > 0x5u) {  // 006A6898 jbe 0x006A689F
        c.ecx = c.edi + 0x14u;  // 006A689A lea ecx, [edi+0x14]
        goto loc_006A68B7;  // 006A689D jmp 0x006A68B7
    }
    Push(c, 0x9u);  // 006A689F push 0x09
    Push(c, 0x6u);  // 006A68A1 push 0x06
    c.ecx = c.esp + 0x28u;  // 006A68A3 lea ecx, [esp+0x28]
    CallAt(c, 0x0045C2E0, 0x006A68AC);  // 006A68A7 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x20u);  // 006A68AC mov ecx, [esp+0x20]
    c.edi = R32(c.esp + 0x20u);  // 006A68B0 mov edi, [esp+0x20]
    c.ecx = c.ecx + 0x14u;  // 006A68B4 add ecx, 0x14
loc_006A68B7:
    Push(c, 0x817400u);  // 006A68B7 push 0x817400
    CallAt(c, 0x0011DD20, 0x006A68C1);  // 006A68BC call 0x0011DD20
    if (R32(c.esp + 0x28u) > 0x6u) {  // 006A68C6 jbe 0x006A68CD
        c.ecx = c.edi + 0x18u;  // 006A68C8 lea ecx, [edi+0x18]
        goto loc_006A68E5;  // 006A68CB jmp 0x006A68E5
    }
    Push(c, 0xAu);  // 006A68CD push 0x0A
    Push(c, 0x7u);  // 006A68CF push 0x07
    c.ecx = c.esp + 0x28u;  // 006A68D1 lea ecx, [esp+0x28]
    CallAt(c, 0x0045C2E0, 0x006A68DA);  // 006A68D5 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x20u);  // 006A68DA mov ecx, [esp+0x20]
    c.edi = R32(c.esp + 0x20u);  // 006A68DE mov edi, [esp+0x20]
    c.ecx = c.ecx + 0x18u;  // 006A68E2 add ecx, 0x18
loc_006A68E5:
    Push(c, 0x8173F0u);  // 006A68E5 push 0x8173F0
    CallAt(c, 0x0011DD20, 0x006A68EF);  // 006A68EA call 0x0011DD20
    c.edx = R32(c.esp + 0x28u);  // 006A68EF mov edx, [esp+0x28]
    c.ebp = R32(c.esp + 0x70u);  // 006A68F3 mov ebp, [esp+0x70]
    c.eax = 0u;  // 006A68F7 xor eax, eax
    c.esi = 0u;  // 006A68F9 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006A68FD setnle al
    if (c.eax == c.ebx) goto loc_006A6AAB;  // 006A6902 jz 0x006A6AAB
loc_006A6908:
    if (c.esi < R32(c.esp + 0x28u)) {  // 006A690C jnb 0x006A6913
        c.ebx = c.edi + c.esi * 4;  // 006A690E lea ebx, [edi+esi*4]
        goto loc_006A692D;  // 006A6911 jmp 0x006A692D
    }
    c.eax = c.esi + 0x1u;  // 006A6913 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006A6916 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006A6919 push ecx
    Push(c, c.eax);  // 006A691A push eax
    c.ecx = c.esp + 0x28u;  // 006A691B lea ecx, [esp+0x28]
    CallAt(c, 0x0045C2E0, 0x006A6924);  // 006A691F call 0x0045C2E0
    c.edx = R32(c.esp + 0x20u);  // 006A6924 mov edx, [esp+0x20]
    c.ebx = c.edx + c.esi * 4;  // 006A6928 lea ebx, [edx+esi*4]
    c.edi = c.edx;  // 006A692B mov edi, edx
loc_006A692D:
    if (R32(c.ebx) == 0x0u) goto loc_006A6A95;  // 006A6930 jz 0x006A6A95
    Push(c, 0x83AB98u);  // 006A6936 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 006A693B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A6944);  // 006A693F call 0x0011EB50
    c.eax = R32(c.esp + 0x6Cu);  // 006A6944 mov eax, [esp+0x6C]
    Push(c, c.eax);  // 006A6948 push eax
    c.ecx = c.esp + 0x54u;  // 006A6949 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 006A694D push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 006A694E mov byte ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x922B20u), 0x006A6959);  // 006A6953 call [0x00922B20]
    c.edx = R32(c.eax);  // 006A6959 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 006A695B mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 006A695F mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 006A6962 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 006A6966 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 006A6969 push 0x00
    c.eax = c.esp + 0x38u;  // 006A696B lea eax, [esp+0x38]
    Push(c, c.eax);  // 006A696F push eax
    c.ecx = c.esp + 0x20u;  // 006A6970 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006A6974 push ecx
    W32(c.esp + 0x48u, c.edx);  // 006A6975 mov [esp+0x48], edx
    CallAt(c, R32(0x9222F0u), 0x006A697F);  // 006A6979 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006A697F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A6982 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006A6986 mov edi, eax
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 006A6988 mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x006A6992);  // 006A698D call 0x0011D640
    Push(c, 0x816B30u);  // 006A6992 push 0x816B30
    c.ecx = c.esp + 0x18u;  // 006A6997 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006A69A0);  // 006A699B call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 006A69A0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006A69A4 push edx
    Push(c, c.edi);  // 006A69A5 push edi
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 006A69A6 mov byte ptr [esp+0x6C], 0x02
    CallAt(c, R32(0x922674u), 0x006A69B1);  // 006A69AB call [0x00922674]
    c.esp = c.esp + 0x8u;  // 006A69B1 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006A69B4 lea ecx, [esp+0x14]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 006A69B8 mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x006A69C2);  // 006A69BD call 0x0011D640
    Push(c, 0x8172E8u);  // 006A69C2 push 0x8172E8
    c.ecx = c.esp + 0x1Cu;  // 006A69C7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A69D0);  // 006A69CB call 0x0011EB50
    Push(c, c.ecx);  // 006A69D0 push ecx
    c.eax = c.esp + 0x1Cu;  // 006A69D1 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 006A69D5 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006A69D7 mov [esp+0x20], esp
    Push(c, c.eax);  // 006A69DB push eax
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 006A69DC mov byte ptr [esp+0x6C], 0x03
    CallAt(c, 0x0011D5E0, 0x006A69E6);  // 006A69E1 call 0x0011D5E0
    Push(c, c.edi);  // 006A69E6 push edi
    CallAt(c, R32(0x922B54u), 0x006A69ED);  // 006A69E7 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006A69ED add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006A69F0 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 006A69F4 mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x006A69FE);  // 006A69F9 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 006A69FE xorps xmm0, xmm0
    ua = c.esi; ub = R32(c.esp + 0x28u);
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006A6A05 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006A6A0B movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006A6A11 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006A6A17 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006A6A1D movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006A6A23 movss [esp+0x4C], xmm0
    if (ua >= ub) {  // 006A6A29 jb 0x006A6A43
        c.eax = c.esi + 0x1u;  // 006A6A2B lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006A6A2E lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006A6A31 push ecx
        Push(c, c.eax);  // 006A6A32 push eax
        c.ecx = c.esp + 0x28u;  // 006A6A33 lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x006A6A3C);  // 006A6A37 call 0x0045C2E0
        c.edx = R32(c.esp + 0x20u);  // 006A6A3C mov edx, [esp+0x20]
        c.ebx = c.edx + c.esi * 4;  // 006A6A40 lea ebx, [edx+esi*4]
    }
    Push(c, 0x0u);  // 006A6A43 push 0x00
    c.eax = c.esp + 0x3Cu;  // 006A6A45 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006A6A49 push eax
    c.ecx = c.esp + 0x4Cu;  // 006A6A4A lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006A6A4E push ecx
    Push(c, c.ebx);  // 006A6A4F push ebx
    Push(c, c.ebp);  // 006A6A50 push ebp
    Push(c, c.edi);  // 006A6A51 push edi
    CallAt(c, R32(0x9224F4u), 0x006A6A58);  // 006A6A52 call [0x009224F4]
    Push(c, 0x10u);  // 006A6A58 push 0x10
    CallAt(c, R32(0x922928u), 0x006A6A60);  // 006A6A5A call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006A6A60 add esp, 0x1C
    if (c.eax != 0) {  // 006A6A65 jz 0x006A6A7C
        W32(c.eax, 0x7F4A1Cu);  // 006A6A67 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x6969D0u);  // 006A6A6D mov dword ptr [eax+0x04], 0x6969D0
        W32(c.eax + 0x8u, c.edi);  // 006A6A74 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 006A6A77 mov [eax+0x0C], esi
        goto loc_006A6A7E;  // 006A6A7A jmp 0x006A6A7E
    }
    c.eax = 0u;  // 006A6A7C xor eax, eax
loc_006A6A7E:
    Push(c, 0x0u);  // 006A6A7E push 0x00
    Push(c, c.eax);  // 006A6A80 push eax
    Push(c, c.edi);  // 006A6A81 push edi
    Push(c, 0x0u);  // 006A6A82 push 0x00
    Push(c, 0x0u);  // 006A6A84 push 0x00
    Push(c, 0x0u);  // 006A6A86 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006A6A8E);  // 006A6A88 call [0x0092216C]
    c.edi = R32(c.esp + 0x38u);  // 006A6A8E mov edi, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 006A6A92 add esp, 0x18
loc_006A6A95:
    c.edx = R32(c.esp + 0x28u);  // 006A6A95 mov edx, [esp+0x28]
    c.esi = c.esi + 1u;  // 006A6A99 inc esi
    c.eax = 0u;  // 006A6A9A xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 006A6A9E setl al
    if (c.eax != 0) goto loc_006A6908;  // 006A6AA3 jnz 0x006A6908
    c.ebx = 0u;  // 006A6AA9 xor ebx, ebx
loc_006A6AAB:
    Push(c, 0x8173E4u);  // 006A6AAB push 0x8173E4
    c.ecx = c.esp + 0x1Cu;  // 006A6AB0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A6AB9);  // 006A6AB4 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006A6AB9 xorps xmm0, xmm0
    c.edx = R32(0x921F94u);  // 006A6ABC mov edx, [0x00921F94]
    Push(c, c.ebx);  // 006A6AC2 push ebx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006A6AC3 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006A6AC9 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006A6ACF movss [esp+0x50], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006A6AD5 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006A6ADB movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006A6AE1 movss [esp+0x44], xmm0
    c.eax = R32(c.edx + 0x8A0u);  // 006A6AE7 mov eax, [edx+0x8A0]
    c.ecx = c.esp + 0x48u;  // 006A6AED lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006A6AF1 push ecx
    c.edx = c.esp + 0x40u;  // 006A6AF2 lea edx, [esp+0x40]
    Push(c, c.edx);  // 006A6AF6 push edx
    c.ecx = c.esp + 0x24u;  // 006A6AF7 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006A6AFB push ecx
    Push(c, c.ebp);  // 006A6AFC push ebp
    Push(c, c.eax);  // 006A6AFD push eax
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 006A6AFE mov byte ptr [esp+0x7C], 0x04
    CallAt(c, R32(0x9224F4u), 0x006A6B09);  // 006A6B03 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006A6B09 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 006A6B0C lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 006A6B10 mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x006A6B1A);  // 006A6B15 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006A6B1A mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006A6B20 mov eax, [edx+0x8A0]
    Push(c, c.eax);  // 006A6B26 push eax
    CallAt(c, R32(0x922A40u), 0x006A6B2D);  // 006A6B27 call [0x00922A40]
    c.esp = c.esp + 0x4u;  // 006A6B2D add esp, 0x04
    Push(c, 0x8173D4u);  // 006A6B30 push 0x8173D4
    c.ecx = c.esp + 0x1Cu;  // 006A6B35 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A6B3E);  // 006A6B39 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006A6B3E xorps xmm0, xmm0
    c.eax = R32(0x921F94u);  // 006A6B41 mov eax, [0x00921F94]
    Push(c, c.ebx);  // 006A6B46 push ebx
    c.ecx = c.esp + 0x48u;  // 006A6B47 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006A6B4B push ecx
    c.edx = c.esp + 0x40u;  // 006A6B4C lea edx, [esp+0x40]
    Push(c, c.edx);  // 006A6B50 push edx
    c.ecx = c.esp + 0x24u;  // 006A6B51 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006A6B55 push ecx
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006A6B56 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006A6B5C movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 006A6B62 movss [esp+0x5C], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006A6B68 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006A6B6E movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006A6B74 movss [esp+0x50], xmm0
    c.eax = R32(c.eax + 0x854u);  // 006A6B7A mov eax, [eax+0x854]
    Push(c, c.ebp);  // 006A6B80 push ebp
    Push(c, c.eax);  // 006A6B81 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 006A6B82 mov byte ptr [esp+0x7C], 0x05
    CallAt(c, R32(0x9224F4u), 0x006A6B8D);  // 006A6B87 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006A6B8D add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 006A6B90 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 006A6B94 mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x006A6B9E);  // 006A6B99 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006A6B9E mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x854u);  // 006A6BA4 mov eax, [edx+0x854]
    Push(c, c.eax);  // 006A6BAA push eax
    CallAt(c, R32(0x922A40u), 0x006A6BB1);  // 006A6BAB call [0x00922A40]
    c.esp = c.esp + 0x4u;  // 006A6BB1 add esp, 0x04
    Push(c, 0x8173C8u);  // 006A6BB4 push 0x8173C8
    c.ecx = c.esp + 0x1Cu;  // 006A6BB9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A6BC2);  // 006A6BBD call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006A6BC2 xorps xmm0, xmm0
    c.eax = R32(0x921F94u);  // 006A6BC5 mov eax, [0x00921F94]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006A6BCA movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006A6BD0 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006A6BD6 movss [esp+0x4C], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006A6BDC movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006A6BE2 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006A6BE8 movss [esp+0x40], xmm0
    c.eax = R32(c.eax + 0x840u);  // 006A6BEE mov eax, [eax+0x840]
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 006A6BF4 mov byte ptr [esp+0x64], 0x06
    Push(c, c.ebx);  // 006A6BF9 push ebx
    c.ecx = c.esp + 0x48u;  // 006A6BFA lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006A6BFE push ecx
    c.edx = c.esp + 0x40u;  // 006A6BFF lea edx, [esp+0x40]
    Push(c, c.edx);  // 006A6C03 push edx
    c.ecx = c.esp + 0x24u;  // 006A6C04 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006A6C08 push ecx
    Push(c, c.ebp);  // 006A6C09 push ebp
    Push(c, c.eax);  // 006A6C0A push eax
    CallAt(c, R32(0x9224F4u), 0x006A6C11);  // 006A6C0B call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006A6C11 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 006A6C14 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 006A6C18 mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x006A6C22);  // 006A6C1D call 0x0011D640
    c.edx = R32(0x921F94u);  // 006A6C22 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x840u);  // 006A6C28 mov eax, [edx+0x840]
    Push(c, c.eax);  // 006A6C2E push eax
    CallAt(c, R32(0x922A40u), 0x006A6C35);  // 006A6C2F call [0x00922A40]
    c.esp = c.esp + 0x4u;  // 006A6C35 add esp, 0x04
    Push(c, 0x8173BCu);  // 006A6C38 push 0x8173BC
    c.ecx = c.esp + 0x1Cu;  // 006A6C3D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A6C46);  // 006A6C41 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006A6C46 xorps xmm0, xmm0
    c.eax = R32(0x921F94u);  // 006A6C49 mov eax, [0x00921F94]
    Push(c, c.ebx);  // 006A6C4E push ebx
    c.ecx = c.esp + 0x48u;  // 006A6C4F lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006A6C53 push ecx
    c.edx = c.esp + 0x40u;  // 006A6C54 lea edx, [esp+0x40]
    Push(c, c.edx);  // 006A6C58 push edx
    c.ecx = c.esp + 0x24u;  // 006A6C59 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006A6C5D push ecx
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006A6C5E movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006A6C64 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 006A6C6A movss [esp+0x5C], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006A6C70 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006A6C76 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006A6C7C movss [esp+0x50], xmm0
    c.eax = R32(c.eax + 0x968u);  // 006A6C82 mov eax, [eax+0x968]
    Push(c, c.ebp);  // 006A6C88 push ebp
    Push(c, c.eax);  // 006A6C89 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 006A6C8A mov byte ptr [esp+0x7C], 0x07
    CallAt(c, R32(0x9224F4u), 0x006A6C95);  // 006A6C8F call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 006A6C95 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 006A6C98 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 006A6C9C mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x006A6CA6);  // 006A6CA1 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006A6CA6 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006A6CAC mov eax, [edx+0x968]
    Push(c, c.eax);  // 006A6CB2 push eax
    CallAt(c, R32(0x922A40u), 0x006A6CB9);  // 006A6CB3 call [0x00922A40]
    c.eax = R32(0x921F94u);  // 006A6CB9 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006A6CBE add esp, 0x04
    if (c.eax != c.ebx) {  // 006A6CC3 jz 0x006A6CCA
        c.eax = c.eax + 0x4u;  // 006A6CC5 add eax, 0x04
        goto loc_006A6CCC;  // 006A6CC8 jmp 0x006A6CCC
    }
    c.eax = 0u;  // 006A6CCA xor eax, eax
loc_006A6CCC:
    c.eax = R32(c.eax);  // 006A6CCC mov eax, [eax]
    Push(c, 0x815FB0u);  // 006A6CCE push 0x815FB0
    Push(c, c.ecx);  // 006A6CD3 push ecx
    c.ecx = c.esp;  // 006A6CD4 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006A6CD6 mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 006A6CDA mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006A6CE1);  // 006A6CDC call 0x0011E750
    Push(c, 0x3F800000u);  // 006A6CE1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006A6CEB);  // 006A6CE6 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006A6CEB mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 006A6CF0 add esp, 0x0C
    if (c.eax != c.ebx) {  // 006A6CF5 jz 0x006A6CFC
        c.eax = c.eax + 0x4u;  // 006A6CF7 add eax, 0x04
        goto loc_006A6CFE;  // 006A6CFA jmp 0x006A6CFE
    }
    c.eax = 0u;  // 006A6CFC xor eax, eax
loc_006A6CFE:
    c.esi = R32(c.eax);  // 006A6CFE mov esi, [eax]
    Push(c, 0xCu);  // 006A6D00 push 0x0C
    CallAt(c, R32(0x922928u), 0x006A6D08);  // 006A6D02 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A6D08 add esp, 0x04
    if (c.eax != c.ebx) {  // 006A6D0D jz 0x006A6D21
        W32(c.eax, 0x7F5BA0u);  // 006A6D0F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x696830u);  // 006A6D15 mov dword ptr [eax+0x04], 0x696830
        W32(c.eax + 0x8u, c.esi);  // 006A6D1C mov [eax+0x08], esi
        goto loc_006A6D23;  // 006A6D1F jmp 0x006A6D23
    }
    c.eax = 0u;  // 006A6D21 xor eax, eax
loc_006A6D23:
    Push(c, c.ebx);  // 006A6D23 push ebx
    Push(c, c.eax);  // 006A6D24 push eax
    Push(c, c.esi);  // 006A6D25 push esi
    Push(c, c.ebx);  // 006A6D26 push ebx
    Push(c, c.ebx);  // 006A6D27 push ebx
    Push(c, c.ebx);  // 006A6D28 push ebx
    CallAt(c, R32(0x92216Cu), 0x006A6D2F);  // 006A6D29 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006A6D2F add esp, 0x18
    ua = c.edi; ub = c.ebx;
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 006A6D34 mov dword ptr [esp+0x64], 0xFFFFFFFF
    if (ua == ub) goto loc_006A6D67;  // 006A6D3C jz 0x006A6D67
    c.ecx = R32(c.esp + 0x28u);  // 006A6D3E mov ecx, [esp+0x28]
    c.ebx = c.edi + c.ecx * 4;  // 006A6D42 lea ebx, [edi+ecx*4]
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 006A6D47 mov esi, edi
    if (ua == ub) goto loc_006A6D5E;  // 006A6D49 jz 0x006A6D5E
    goto loc_006A6D50;  // 006A6D4B jmp 0x006A6D50
loc_006A6D50:
    c.ecx = c.esi;  // 006A6D50 mov ecx, esi
    CallAt(c, 0x0011D640, 0x006A6D57);  // 006A6D52 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 006A6D57 add esi, 0x04
    if (c.esi != c.ebx) goto loc_006A6D50;  // 006A6D5C jnz 0x006A6D50
loc_006A6D5E:
    Push(c, c.edi);  // 006A6D5E push edi
    CallAt(c, 0x002F5E10, 0x006A6D64);  // 006A6D5F call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006A6D64 add esp, 0x04
loc_006A6D67:
    c.ecx = R32(c.esp + 0x5Cu);  // 006A6D67 mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 006A6D6B pop edi
    c.esi = Pop(c);  // 006A6D6C pop esi
    c.ebp = Pop(c);  // 006A6D6D pop ebp
    W32(c.fs_base, c.ecx);  // 006A6D6E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A6D75 pop ebx
    c.esp = c.esp + 0x58u;  // 006A6D76 add esp, 0x58
    return Ret(c);  // 006A6D79 ret
}

// BroLvl_omaha_beach_BunkerExplosions_RunOnLoop_6AB6E0 (006AB6E0): the texts bunker2_anim1, bunker2_anim2, bunker2_left_delete, depot_exp, origin_bunker_3_exp, fire_fuel_a150_xxlg_a, Building_explo, origin_bunker_1_exp, building_3_panzer_dude, script_origin, omaha_depot_bunkers, bunker2_rubbleleft; calls ScriptString_FromText, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, BroScr_DeathPhysicsLaunchNoForce, Scr_Free; the script interface's 0x9221C4, 0x9221DC, 0x922214, 0x922210, 0x922B20, 0x9222F0, 0x922568, 0x9227C0, 0x9225F0, 0x922BA0, 0x9224C0, 0x922564, 0x9227BC; a loop; an SEH frame
void BroLvl_omaha_beach_BunkerExplosions_RunOnLoop_6AB6E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006AB6E0 push 0xFFFFFFFF
    Push(c, 0x35D426u);  // 006AB6E2 push 0x35D426
    c.eax = R32(c.fs_base);  // 006AB6E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006AB6ED push eax
    W32(c.fs_base, c.esp);  // 006AB6EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 006AB6F5 sub esp, 0x4C
    Push(c, c.ebx);  // 006AB6F8 push ebx
    Push(c, c.ebp);  // 006AB6F9 push ebp
    Push(c, c.esi);  // 006AB6FA push esi
    Push(c, c.edi);  // 006AB6FB push edi
    Push(c, 0x8178FCu);  // 006AB6FC push 0x8178FC
    c.ecx = c.esp + 0x14u;  // 006AB701 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AB70A);  // 006AB705 call 0x0011EB50
    c.esi = 0u;  // 006AB70A xor esi, esi
    Push(c, c.esi);  // 006AB70C push esi
    Push(c, c.esi);  // 006AB70D push esi
    Push(c, c.esi);  // 006AB70E push esi
    c.eax = c.esp + 0x1Cu;  // 006AB70F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AB713 push 0xD786B4C
    Push(c, c.eax);  // 006AB718 push eax
    W32(c.esp + 0x78u, c.esi);  // 006AB719 mov [esp+0x78], esi
    CallAt(c, R32(0x9221C4u), 0x006AB723);  // 006AB71D call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006AB723 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006AB726 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006AB729 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006AB72D mov edi, eax
    W32(c.esp + 0x64u, c.ebx);  // 006AB72F mov [esp+0x64], ebx
    CallAt(c, 0x0011D640, 0x006AB738);  // 006AB733 call 0x0011D640
    Push(c, 0x8178ECu);  // 006AB738 push 0x8178EC
    c.ecx = c.esp + 0x14u;  // 006AB73D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AB746);  // 006AB741 call 0x0011EB50
    Push(c, c.esi);  // 006AB746 push esi
    Push(c, c.esi);  // 006AB747 push esi
    Push(c, c.esi);  // 006AB748 push esi
    c.ecx = c.esp + 0x1Cu;  // 006AB749 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AB74D push 0xD786B4C
    Push(c, c.ecx);  // 006AB752 push ecx
    W32(c.esp + 0x78u, 0x1u);  // 006AB753 mov dword ptr [esp+0x78], 0x01
    CallAt(c, R32(0x9221C4u), 0x006AB761);  // 006AB75B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AB761 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006AB764 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006AB768 mov ebp, eax
    W32(c.esp + 0x64u, c.ebx);  // 006AB76A mov [esp+0x64], ebx
    CallAt(c, 0x0011D640, 0x006AB773);  // 006AB76E call 0x0011D640
    Push(c, 0x8178D8u);  // 006AB773 push 0x8178D8
    c.ecx = c.esp + 0x14u;  // 006AB778 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AB781);  // 006AB77C call 0x0011EB50
    Push(c, c.esi);  // 006AB781 push esi
    Push(c, c.esi);  // 006AB782 push esi
    Push(c, c.esi);  // 006AB783 push esi
    c.edx = c.esp + 0x1Cu;  // 006AB784 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AB788 push 0xD786B4C
    Push(c, c.edx);  // 006AB78D push edx
    W32(c.esp + 0x78u, 0x2u);  // 006AB78E mov dword ptr [esp+0x78], 0x02
    CallAt(c, R32(0x9221C4u), 0x006AB79C);  // 006AB796 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AB79C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006AB79F lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 006AB7A3 mov [esp+0x18], eax
    W32(c.esp + 0x64u, c.ebx);  // 006AB7A7 mov [esp+0x64], ebx
    CallAt(c, 0x0011D640, 0x006AB7B0);  // 006AB7AB call 0x0011D640
    Push(c, 0x816048u);  // 006AB7B0 push 0x816048
    c.ecx = c.esp + 0x18u;  // 006AB7B5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AB7BE);  // 006AB7B9 call 0x0011EB50
    Push(c, 0x8178C4u);  // 006AB7BE push 0x8178C4
    c.ecx = c.esp + 0x14u;  // 006AB7C3 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, 0x3u);  // 006AB7C7 mov dword ptr [esp+0x68], 0x03
    CallAt(c, 0x0011EB50, 0x006AB7D4);  // 006AB7CF call 0x0011EB50
    Push(c, c.esi);  // 006AB7D4 push esi
    Push(c, c.esi);  // 006AB7D5 push esi
    Push(c, c.esi);  // 006AB7D6 push esi
    c.eax = c.esp + 0x1Cu;  // 006AB7D7 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AB7DB push 0xD786B4C
    Push(c, c.eax);  // 006AB7E0 push eax
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 006AB7E1 mov byte ptr [esp+0x78], 0x04
    CallAt(c, R32(0x9221C4u), 0x006AB7EC);  // 006AB7E6 call [0x009221C4]
    Push(c, c.esi);  // 006AB7EC push esi
    Push(c, c.esi);  // 006AB7ED push esi
    Push(c, c.esi);  // 006AB7EE push esi
    c.ecx = c.esp + 0x34u;  // 006AB7EF lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006AB7F3 push ecx
    Push(c, c.eax);  // 006AB7F4 push eax
    CallAt(c, R32(0x9221DCu), 0x006AB7FB);  // 006AB7F5 call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 006AB7FB add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 006AB7FE lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 006AB802 mov byte ptr [esp+0x64], 0x03
    CallAt(c, 0x0011D640, 0x006AB80C);  // 006AB807 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006AB80C lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, c.ebx);  // 006AB810 mov [esp+0x64], ebx
    CallAt(c, 0x0011D640, 0x006AB819);  // 006AB814 call 0x0011D640
    Push(c, 0x81601Cu);  // 006AB819 push 0x81601C
    c.ecx = c.esp + 0x14u;  // 006AB81E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AB827);  // 006AB822 call 0x0011EB50
    Push(c, 0x8178C4u);  // 006AB827 push 0x8178C4
    c.ecx = c.esp + 0x18u;  // 006AB82C lea ecx, [esp+0x18]
    W32(c.esp + 0x68u, 0x5u);  // 006AB830 mov dword ptr [esp+0x68], 0x05
    CallAt(c, 0x0011EB50, 0x006AB83D);  // 006AB838 call 0x0011EB50
    Push(c, c.esi);  // 006AB83D push esi
    Push(c, c.esi);  // 006AB83E push esi
    Push(c, c.esi);  // 006AB83F push esi
    c.edx = c.esp + 0x20u;  // 006AB840 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AB844 push 0xD786B4C
    Push(c, c.edx);  // 006AB849 push edx
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 006AB84A mov byte ptr [esp+0x78], 0x06
    CallAt(c, R32(0x9221C4u), 0x006AB855);  // 006AB84F call [0x009221C4]
    Push(c, c.esi);  // 006AB855 push esi
    Push(c, c.esi);  // 006AB856 push esi
    Push(c, c.esi);  // 006AB857 push esi
    c.ecx = c.esp + 0x30u;  // 006AB858 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006AB85C push ecx
    Push(c, c.eax);  // 006AB85D push eax
    CallAt(c, R32(0x9221DCu), 0x006AB864);  // 006AB85E call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 006AB864 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 006AB867 lea ecx, [esp+0x14]
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 006AB86B mov byte ptr [esp+0x64], 0x05
    CallAt(c, 0x0011D640, 0x006AB875);  // 006AB870 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006AB875 lea ecx, [esp+0x10]
    W32(c.esp + 0x64u, c.ebx);  // 006AB879 mov [esp+0x64], ebx
    CallAt(c, 0x0011D640, 0x006AB882);  // 006AB87D call 0x0011D640
    Push(c, 0x802C68u);  // 006AB882 push 0x802C68
    c.ecx = c.esp + 0x14u;  // 006AB887 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AB890);  // 006AB88B call 0x0011EB50
    Push(c, 0x816008u);  // 006AB890 push 0x816008
    c.ecx = c.esp + 0x18u;  // 006AB895 lea ecx, [esp+0x18]
    W32(c.esp + 0x68u, 0x7u);  // 006AB899 mov dword ptr [esp+0x68], 0x07
    CallAt(c, 0x0011EB50, 0x006AB8A6);  // 006AB8A1 call 0x0011EB50
    Push(c, c.esi);  // 006AB8A6 push esi
    Push(c, c.esi);  // 006AB8A7 push esi
    Push(c, c.esi);  // 006AB8A8 push esi
    c.edx = c.esp + 0x20u;  // 006AB8A9 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AB8AD push 0xD786B4C
    Push(c, c.edx);  // 006AB8B2 push edx
    W8(c.esp + 0x78u, uint8_t(0x8u));  // 006AB8B3 mov byte ptr [esp+0x78], 0x08
    CallAt(c, R32(0x9221C4u), 0x006AB8BE);  // 006AB8B8 call [0x009221C4]
    Push(c, c.esi);  // 006AB8BE push esi
    Push(c, c.esi);  // 006AB8BF push esi
    Push(c, c.esi);  // 006AB8C0 push esi
    c.ecx = c.esp + 0x30u;  // 006AB8C1 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006AB8C5 push ecx
    Push(c, c.eax);  // 006AB8C6 push eax
    CallAt(c, R32(0x9221DCu), 0x006AB8CD);  // 006AB8C7 call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 006AB8CD add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 006AB8D0 lea ecx, [esp+0x14]
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 006AB8D4 mov byte ptr [esp+0x64], 0x07
    CallAt(c, 0x0011D640, 0x006AB8DE);  // 006AB8D9 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006AB8DE lea ecx, [esp+0x10]
    W32(c.esp + 0x64u, c.ebx);  // 006AB8E2 mov [esp+0x64], ebx
    CallAt(c, 0x0011D640, 0x006AB8EB);  // 006AB8E6 call 0x0011D640
    W32(c.esp + 0x20u, c.esi);  // 006AB8EB mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 006AB8EF mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 006AB8F3 mov [esp+0x28], esi
    Push(c, 0x8178ACu);  // 006AB8F7 push 0x8178AC
    c.ecx = c.esp + 0x18u;  // 006AB8FC lea ecx, [esp+0x18]
    W32(c.esp + 0x68u, 0x9u);  // 006AB900 mov dword ptr [esp+0x68], 0x09
    CallAt(c, 0x0011EB50, 0x006AB90D);  // 006AB908 call 0x0011EB50
    W8(c.esp + 0x64u, uint8_t(0xAu));  // 006AB90D mov byte ptr [esp+0x64], 0x0A
    c.eax = 0xD786B4Cu;  // 006AB912 mov eax, 0xD786B4C
    Push(c, c.esi);  // 006AB917 push esi
    c.edx = c.esp + 0x24u;  // 006AB918 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006AB91C push edx
    Push(c, c.eax);  // 006AB91D push eax
    c.eax = c.esp + 0x20u;  // 006AB91E lea eax, [esp+0x20]
    Push(c, c.eax);  // 006AB922 push eax
    CallAt(c, 0x0011F5D0, 0x006AB928);  // 006AB923 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006AB928 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006AB92B lea ecx, [esp+0x14]
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 006AB92F mov byte ptr [esp+0x64], 0x09
    CallAt(c, 0x0011D640, 0x006AB939);  // 006AB934 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 006AB939 mov ecx, [esp+0x28]
    c.eax = 0u;  // 006AB93D xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 006AB941 setnle al
    if (c.eax == c.esi) goto loc_006ABAAB;  // 006AB946 jz 0x006ABAAB
    c.ebx = 0x1u;  // 006AB94C mov ebx, 0x01
loc_006AB951:
    if (c.esi < c.ecx) {  // 006AB953 jnb 0x006AB95E
        c.ecx = R32(c.esp + 0x20u);  // 006AB955 mov ecx, [esp+0x20]
        c.eax = c.ecx + c.esi * 4;  // 006AB959 lea eax, [ecx+esi*4]
        goto loc_006AB973;  // 006AB95C jmp 0x006AB973
    }
    c.edx = c.ebx + 0x3u;  // 006AB95E lea edx, [ebx+0x03]
    Push(c, c.edx);  // 006AB961 push edx
    Push(c, c.ebx);  // 006AB962 push ebx
    c.ecx = c.esp + 0x28u;  // 006AB963 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006AB96C);  // 006AB967 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 006AB96C mov eax, [esp+0x20]
    c.eax = c.eax + c.esi * 4;  // 006AB970 lea eax, [eax+esi*4]
loc_006AB973:
    c.ecx = R32(c.eax);  // 006AB973 mov ecx, [eax]
    Push(c, c.ecx);  // 006AB975 push ecx
    CallAt(c, R32(0x922214u), 0x006AB97C);  // 006AB976 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006AB97C add esp, 0x04
    if (c.eax == 0) goto loc_006AB9B7;  // 006AB981 jz 0x006AB9B7
    if (c.esi < R32(c.esp + 0x28u)) {  // 006AB987 jnb 0x006AB992
        c.edx = R32(c.esp + 0x20u);  // 006AB989 mov edx, [esp+0x20]
        c.eax = c.edx + c.esi * 4;  // 006AB98D lea eax, [edx+esi*4]
        goto loc_006AB9A7;  // 006AB990 jmp 0x006AB9A7
    }
    c.eax = c.ebx + 0x3u;  // 006AB992 lea eax, [ebx+0x03]
    Push(c, c.eax);  // 006AB995 push eax
    Push(c, c.ebx);  // 006AB996 push ebx
    c.ecx = c.esp + 0x28u;  // 006AB997 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006AB9A0);  // 006AB99B call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 006AB9A0 mov ecx, [esp+0x20]
    c.eax = c.ecx + c.esi * 4;  // 006AB9A4 lea eax, [ecx+esi*4]
loc_006AB9A7:
    c.eax = R32(c.eax);  // 006AB9A7 mov eax, [eax]
    Push(c, c.eax);  // 006AB9A9 push eax
    CallAt(c, R32(0x922210u), 0x006AB9B0);  // 006AB9AA call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006AB9B0 add esp, 0x04
    if (c.eax != 0) goto loc_006AB9CD;  // 006AB9B5 jnz 0x006AB9CD
loc_006AB9B7:
    c.ecx = R32(c.esp + 0x28u);  // 006AB9B7 mov ecx, [esp+0x28]
    c.esi = c.esi + 1u;  // 006AB9BB inc esi
    c.eax = 0u;  // 006AB9BC xor eax, eax
    c.ebx = c.ebx + 1u;  // 006AB9BE inc ebx
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006AB9C1 setl al
    if (c.eax != 0) goto loc_006AB951;  // 006AB9C6 jnz 0x006AB951
    goto loc_006ABAA6;  // 006AB9C8 jmp 0x006ABAA6
loc_006AB9CD:
    if (c.esi >= R32(c.esp + 0x28u)) {  // 006AB9D1 jb 0x006AB9E4
        c.eax = c.esi + 0x4u;  // 006AB9D3 lea eax, [esi+0x04]
        Push(c, c.eax);  // 006AB9D6 push eax
        c.ecx = c.esi + 0x1u;  // 006AB9D7 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006AB9DA push ecx
        c.ecx = c.esp + 0x28u;  // 006AB9DB lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x006AB9E4);  // 006AB9DF call 0x00015A90
    }
    c.edx = R32(c.esp + 0x20u);  // 006AB9E4 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 006AB9E8 lea eax, [edx+esi*4]
    c.esi = R32(c.eax);  // 006AB9EB mov esi, [eax]
    Push(c, 0x83AB88u);  // 006AB9ED push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 006AB9F2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AB9FB);  // 006AB9F6 call 0x0011EB50
    c.eax = c.esp + 0x44u;  // 006AB9FB lea eax, [esp+0x44]
    Push(c, c.esi);  // 006AB9FF push esi
    Push(c, c.eax);  // 006ABA00 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x10u));  // 006ABA01 mov byte ptr [esp+0x6C], 0x10
    CallAt(c, R32(0x922B20u), 0x006ABA0C);  // 006ABA06 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006ABA0C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006ABA0E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006ABA11 mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.ecx);  // 006ABA14 mov [esp+0x34], ecx
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 006ABA18 movss xmm2, dword ptr [esp+0x34]
    W32(c.esp + 0x38u, c.edx);  // 006ABA1E mov [esp+0x38], edx
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 006ABA22 movss xmm1, dword ptr [esp+0x38]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EB90u);  // 006ABA28 subss xmm1, [0x0083EB90]
    Push(c, 0x0u);  // 006ABA30 push 0x00
    c.ecx = c.esp + 0x44u;  // 006ABA32 lea ecx, [esp+0x44]
    W32(c.esp + 0x40u, c.eax);  // 006ABA36 mov [esp+0x40], eax
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 006ABA3A movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ED80u));  // 006ABA40 addss xmm0, [0x0083ED80]
    Push(c, c.ecx);  // 006ABA48 push ecx
    c.edx = c.esp + 0x24u;  // 006ABA49 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006ABA4D push edx
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 006ABA4E movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 006ABA54 movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006ABA5A movss [esp+0x54], xmm0
    CallAt(c, R32(0x9222F0u), 0x006ABA66);  // 006ABA60 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006ABA66 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006ABA69 lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 006ABA6D mov ebx, eax
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 006ABA6F mov byte ptr [esp+0x64], 0x09
    CallAt(c, 0x0011D640, 0x006ABA79);  // 006ABA74 call 0x0011D640
    LoadSS(c, 0, R32(0x83EF08u));  // 006ABA79 movss xmm0, dword ptr [0x0083EF08]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006ABA81 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 006ABA87 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 006ABA8B push eax
    Push(c, c.ecx);  // 006ABA8C push ecx
    c.eax = c.esp;  // 006ABA8D mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006ABA8F mov [esp+0x24], esp
    Push(c, c.ecx);  // 006ABA93 push ecx
    W32(c.eax, c.ebx);  // 006ABA94 mov [eax], ebx
    c.eax = c.esp;  // 006ABA96 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006ABA98 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 006ABA9C mov [eax], esi
    CallAt(c, 0x001285E0, 0x006ABAA3);  // 006ABA9E call 0x001285E0
    c.esp = c.esp + 0xCu;  // 006ABAA3 add esp, 0x0C
loc_006ABAA6:
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006ABAA6 or ebx, 0xFFFFFFFF
    c.esi = 0u;  // 006ABAA9 xor esi, esi
loc_006ABAAB:
    c.ecx = R32(c.esp + 0x18u);  // 006ABAAB mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 006ABAAF push ecx
    CallAt(c, R32(0x922568u), 0x006ABAB6);  // 006ABAB0 call [0x00922568]
    c.edx = R32(c.esp + 0x1Cu);  // 006ABAB6 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 006ABABA push edx
    CallAt(c, R32(0x9227C0u), 0x006ABAC1);  // 006ABABB call [0x009227C0]
    c.esp = c.esp + 0x8u;  // 006ABAC1 add esp, 0x08
    Push(c, 0x815B50u);  // 006ABAC4 push 0x815B50
    c.ecx = c.esp + 0x1Cu;  // 006ABAC9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006ABAD2);  // 006ABACD call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 006ABAD2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006ABAD6 push eax
    Push(c, c.edi);  // 006ABAD7 push edi
    W8(c.esp + 0x6Cu, uint8_t(0x11u));  // 006ABAD8 mov byte ptr [esp+0x6C], 0x11
    CallAt(c, R32(0x9225F0u), 0x006ABAE3);  // 006ABADD call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006ABAE3 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006ABAE6 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 006ABAEA mov byte ptr [esp+0x64], 0x09
    CallAt(c, 0x0011D640, 0x006ABAF4);  // 006ABAEF call 0x0011D640
    c.ecx = c.esp + 0x44u;  // 006ABAF4 lea ecx, [esp+0x44]
    Push(c, c.edi);  // 006ABAF8 push edi
    Push(c, c.ecx);  // 006ABAF9 push ecx
    CallAt(c, R32(0x922BA0u), 0x006ABB00);  // 006ABAFA call [0x00922BA0]
    c.edx = R32(c.eax);  // 006ABB00 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 006ABB02 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 006ABB06 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 006ABB09 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 006ABB0D mov edx, [eax+0x08]
    c.eax = c.esp + 0x58u;  // 006ABB10 lea eax, [esp+0x58]
    Push(c, c.edi);  // 006ABB14 push edi
    Push(c, c.eax);  // 006ABB15 push eax
    W32(c.esp + 0x50u, c.edx);  // 006ABB16 mov [esp+0x50], edx
    CallAt(c, R32(0x922B20u), 0x006ABB20);  // 006ABB1A call [0x00922B20]
    c.ecx = R32(c.eax);  // 006ABB20 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 006ABB22 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006ABB26 mov edx, [eax+0x04]
    c.ecx = R32(0x8CACA0u);  // 006ABB29 mov ecx, [0x008CACA0]
    W32(c.esp + 0x40u, c.edx);  // 006ABB2F mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 006ABB33 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006ABB36 push ecx
    c.edx = c.esp + 0x4Cu;  // 006ABB37 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006ABB3B push edx
    W32(c.esp + 0x4Cu, c.eax);  // 006ABB3C mov [esp+0x4C], eax
    c.eax = c.esp + 0x44u;  // 006ABB40 lea eax, [esp+0x44]
    Push(c, c.eax);  // 006ABB44 push eax
    Push(c, 0x138596FBu);  // 006ABB45 push 0x138596FB
    Push(c, c.edi);  // 006ABB4A push edi
    CallAt(c, R32(0x9224C0u), 0x006ABB51);  // 006ABB4B call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006ABB51 add esp, 0x24
    Push(c, 0x815B50u);  // 006ABB54 push 0x815B50
    c.ecx = c.esp + 0x1Cu;  // 006ABB59 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006ABB62);  // 006ABB5D call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 006ABB62 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006ABB66 push ecx
    Push(c, c.ebp);  // 006ABB67 push ebp
    W8(c.esp + 0x6Cu, uint8_t(0x12u));  // 006ABB68 mov byte ptr [esp+0x6C], 0x12
    CallAt(c, R32(0x9225F0u), 0x006ABB73);  // 006ABB6D call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006ABB73 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006ABB76 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 006ABB7A mov byte ptr [esp+0x64], 0x09
    CallAt(c, 0x0011D640, 0x006ABB84);  // 006ABB7F call 0x0011D640
    c.edx = c.esp + 0x50u;  // 006ABB84 lea edx, [esp+0x50]
    Push(c, c.ebp);  // 006ABB88 push ebp
    Push(c, c.edx);  // 006ABB89 push edx
    CallAt(c, R32(0x922BA0u), 0x006ABB90);  // 006ABB8A call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006ABB90 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 006ABB92 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006ABB96 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 006ABB99 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 006ABB9D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x4Cu;  // 006ABBA0 lea ecx, [esp+0x4C]
    Push(c, c.ebp);  // 006ABBA4 push ebp
    Push(c, c.ecx);  // 006ABBA5 push ecx
    W32(c.esp + 0x50u, c.eax);  // 006ABBA6 mov [esp+0x50], eax
    CallAt(c, R32(0x922B20u), 0x006ABBB0);  // 006ABBAA call [0x00922B20]
    c.edx = R32(c.eax);  // 006ABBB0 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 006ABBB2 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006ABBB6 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 006ABBB9 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 006ABBBD mov edx, [eax+0x08]
    c.eax = R32(0x8CACACu);  // 006ABBC0 mov eax, [0x008CACAC]
    Push(c, c.eax);  // 006ABBC5 push eax
    c.ecx = c.esp + 0x4Cu;  // 006ABBC6 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006ABBCA push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 006ABBCB mov [esp+0x4C], edx
    c.edx = c.esp + 0x44u;  // 006ABBCF lea edx, [esp+0x44]
    Push(c, c.edx);  // 006ABBD3 push edx
    Push(c, 0x158596FBu);  // 006ABBD4 push 0x158596FB
    Push(c, c.ebp);  // 006ABBD9 push ebp
    CallAt(c, R32(0x9224C0u), 0x006ABBE0);  // 006ABBDA call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006ABBE0 add esp, 0x24
    Push(c, 0x815A8Cu);  // 006ABBE3 push 0x815A8C
    c.ecx = c.esp + 0x1Cu;  // 006ABBE8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006ABBF1);  // 006ABBEC call 0x0011EB50
    Push(c, c.esi);  // 006ABBF1 push esi
    Push(c, c.esi);  // 006ABBF2 push esi
    Push(c, c.esi);  // 006ABBF3 push esi
    c.eax = c.esp + 0x24u;  // 006ABBF4 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006ABBF8 push 0xD786B4C
    Push(c, c.eax);  // 006ABBFD push eax
    W8(c.esp + 0x78u, uint8_t(0x13u));  // 006ABBFE mov byte ptr [esp+0x78], 0x13
    CallAt(c, R32(0x9221C4u), 0x006ABC09);  // 006ABC03 call [0x009221C4]
    Push(c, c.eax);  // 006ABC09 push eax
    CallAt(c, R32(0x922564u), 0x006ABC10);  // 006ABC0A call [0x00922564]
    c.esp = c.esp + 0x18u;  // 006ABC10 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 006ABC13 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 006ABC17 mov byte ptr [esp+0x64], 0x09
    CallAt(c, 0x0011D640, 0x006ABC21);  // 006ABC1C call 0x0011D640
    Push(c, 0x815A8Cu);  // 006ABC21 push 0x815A8C
    c.ecx = c.esp + 0x20u;  // 006ABC26 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006ABC2F);  // 006ABC2A call 0x0011EB50
    Push(c, c.esi);  // 006ABC2F push esi
    Push(c, c.esi);  // 006ABC30 push esi
    Push(c, c.esi);  // 006ABC31 push esi
    c.ecx = c.esp + 0x28u;  // 006ABC32 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 006ABC36 push 0xD786B4C
    Push(c, c.ecx);  // 006ABC3B push ecx
    W8(c.esp + 0x78u, uint8_t(0x14u));  // 006ABC3C mov byte ptr [esp+0x78], 0x14
    CallAt(c, R32(0x9221C4u), 0x006ABC47);  // 006ABC41 call [0x009221C4]
    Push(c, c.eax);  // 006ABC47 push eax
    CallAt(c, R32(0x9227BCu), 0x006ABC4E);  // 006ABC48 call [0x009227BC]
    c.esp = c.esp + 0x18u;  // 006ABC4E add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 006ABC51 lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 006ABC55 mov byte ptr [esp+0x64], 0x09
    CallAt(c, 0x0011D640, 0x006ABC5F);  // 006ABC5A call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 006ABC5F mov eax, [esp+0x20]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x64u, c.ebx);  // 006ABC65 mov [esp+0x64], ebx
    if (ua != ub) {  // 006ABC69 jz 0x006ABC74
        Push(c, c.eax);  // 006ABC6B push eax
        CallAt(c, 0x002F5E10, 0x006ABC71);  // 006ABC6C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006ABC71 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x5Cu);  // 006ABC74 mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 006ABC78 pop edi
    c.esi = Pop(c);  // 006ABC79 pop esi
    c.ebp = Pop(c);  // 006ABC7A pop ebp
    W32(c.fs_base, c.ecx);  // 006ABC7B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006ABC82 pop ebx
    c.esp = c.esp + 0x58u;  // 006ABC83 add esp, 0x58
    return Ret(c);  // 006ABC86 ret
}

// BroLvl_omaha_beach_depot_BunkerBasementAware_WaitLoop_6AD3E0 (006AD3E0): the texts omaha_depot::BunkerBasementAware, dg108, dguz93, dg109, targetname, dguz94, node_bunker_basement, node_bunker_basement_1; calls Scr_HashName, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Wait, Scr_Free; the script interface's 0x9221C0, 0x922210, 0x922214, 0x922DF4, 0x9221CC, 0x922688, 0x922540; a loop; an SEH frame
void BroLvl_omaha_beach_depot_BunkerBasementAware_WaitLoop_6AD3E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006AD3E0 push 0xFFFFFFFF
    Push(c, 0x35D64Eu);  // 006AD3E2 push 0x35D64E
    c.eax = R32(c.fs_base);  // 006AD3E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006AD3ED push eax
    W32(c.fs_base, c.esp);  // 006AD3EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 006AD3F5 sub esp, 0x34
    Push(c, c.ebx);  // 006AD3F8 push ebx
    Push(c, c.ebp);  // 006AD3F9 push ebp
    Push(c, c.esi);  // 006AD3FA push esi
    Push(c, c.edi);  // 006AD3FB push edi
    c.eax = c.esp + 0x1Cu;  // 006AD3FC lea eax, [esp+0x1C]
    Push(c, 0x817A94u);  // 006AD400 push 0x817A94
    Push(c, c.eax);  // 006AD405 push eax
    CallAt(c, 0x0011D890, 0x006AD40B);  // 006AD406 call 0x0011D890
    c.eax = R32(c.eax);  // 006AD40B mov eax, [eax]
    c.ecx = R32(c.esp + 0x5Cu);  // 006AD40D mov ecx, [esp+0x5C]
    Push(c, c.eax);  // 006AD411 push eax
    Push(c, 0xE2A210CFu);  // 006AD412 push 0xE2A210CF
    Push(c, c.ecx);  // 006AD417 push ecx
    CallAt(c, R32(0x9221C0u), 0x006AD41E);  // 006AD418 call [0x009221C0]
    c.ebx = 0u;  // 006AD41E xor ebx, ebx
    c.esp = c.esp + 0x14u;  // 006AD420 add esp, 0x14
    W32(c.esp + 0x38u, c.ebx);  // 006AD423 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 006AD427 mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 006AD42B mov [esp+0x40], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 006AD42F mov [esp+0x4C], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 006AD433 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 006AD437 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006AD43B mov [esp+0x34], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006AD43F mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006AD443 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006AD447 mov [esp+0x28], ebx
    Push(c, 0x817A8Cu);  // 006AD44B push 0x817A8C
    c.ecx = c.esp + 0x14u;  // 006AD450 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 006AD454 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011EB50, 0x006AD45E);  // 006AD459 call 0x0011EB50
    Push(c, c.ebx);  // 006AD45E push ebx
    c.edx = c.esp + 0x3Cu;  // 006AD45F lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006AD463 push edx
    c.eax = 0xEE2890D4u;  // 006AD464 mov eax, 0xEE2890D4
    Push(c, c.eax);  // 006AD469 push eax
    c.eax = c.esp + 0x1Cu;  // 006AD46A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006AD46E push eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 006AD46F mov byte ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011F5D0, 0x006AD479);  // 006AD474 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006AD479 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006AD47C lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006AD480 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x006AD48A);  // 006AD485 call 0x0011D640
    Push(c, 0x817A84u);  // 006AD48A push 0x817A84
    c.ecx = c.esp + 0x14u;  // 006AD48F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AD498);  // 006AD493 call 0x0011EB50
    Push(c, c.ebx);  // 006AD498 push ebx
    c.ecx = c.esp + 0x30u;  // 006AD499 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006AD49D push ecx
    c.eax = 0xEE2890D4u;  // 006AD49E mov eax, 0xEE2890D4
    Push(c, c.eax);  // 006AD4A3 push eax
    c.edx = c.esp + 0x1Cu;  // 006AD4A4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006AD4A8 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 006AD4A9 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011F5D0, 0x006AD4B3);  // 006AD4AE call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006AD4B3 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006AD4B6 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006AD4BA mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x006AD4C4);  // 006AD4BF call 0x0011D640
    Push(c, 0x817A7Cu);  // 006AD4C4 push 0x817A7C
    c.ecx = c.esp + 0x14u;  // 006AD4C9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AD4D2);  // 006AD4CD call 0x0011EB50
    Push(c, c.ebx);  // 006AD4D2 push ebx
    c.ecx = c.esp + 0x24u;  // 006AD4D3 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006AD4D7 push ecx
    c.eax = 0xEE2890D4u;  // 006AD4D8 mov eax, 0xEE2890D4
    Push(c, c.eax);  // 006AD4DD push eax
    c.edx = c.esp + 0x1Cu;  // 006AD4DE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006AD4E2 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 006AD4E3 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, 0x0011F5D0, 0x006AD4ED);  // 006AD4E8 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006AD4ED add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006AD4F0 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006AD4F4 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x006AD4FE);  // 006AD4F9 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 006AD4FE mov ecx, [esp+0x40]
    c.eax = 0u;  // 006AD502 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006AD506 setnle al
    if (c.eax == c.ebx) goto loc_006AD66D;  // 006AD50B jz 0x006AD66D
    c.edi = 0u;  // 006AD511 xor edi, edi
    c.esi = 0x1u;  // 006AD513 mov esi, 0x01
loc_006AD518:
    c.ebp = c.esi - 0x1u;  // 006AD518 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006AD51D jnb 0x006AD527
        c.eax = R32(c.esp + 0x38u);  // 006AD51F mov eax, [esp+0x38]
        c.eax = c.eax + c.edi;  // 006AD523 add eax, edi
        goto loc_006AD53C;  // 006AD525 jmp 0x006AD53C
    }
    c.ecx = c.esi + 0x3u;  // 006AD527 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AD52A push ecx
    Push(c, c.esi);  // 006AD52B push esi
    c.ecx = c.esp + 0x40u;  // 006AD52C lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x006AD535);  // 006AD530 call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 006AD535 mov edx, [esp+0x38]
    c.eax = c.edi + c.edx * 1;  // 006AD539 lea eax, [edi+edx*1]
loc_006AD53C:
    c.eax = R32(c.eax);  // 006AD53C mov eax, [eax]
    Push(c, c.eax);  // 006AD53E push eax
    CallAt(c, R32(0x922210u), 0x006AD545);  // 006AD53F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006AD545 add esp, 0x04
    if (c.eax == 0) goto loc_006AD653;  // 006AD54A jz 0x006AD653
    if (c.ebp < R32(c.esp + 0x40u)) {  // 006AD554 jnb 0x006AD55E
        c.eax = R32(c.esp + 0x38u);  // 006AD556 mov eax, [esp+0x38]
        c.eax = c.eax + c.edi;  // 006AD55A add eax, edi
        goto loc_006AD573;  // 006AD55C jmp 0x006AD573
    }
    c.ecx = c.esi + 0x3u;  // 006AD55E lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AD561 push ecx
    Push(c, c.esi);  // 006AD562 push esi
    c.ecx = c.esp + 0x40u;  // 006AD563 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x006AD56C);  // 006AD567 call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 006AD56C mov edx, [esp+0x38]
    c.eax = c.edi + c.edx * 1;  // 006AD570 lea eax, [edi+edx*1]
loc_006AD573:
    c.eax = R32(c.eax);  // 006AD573 mov eax, [eax]
    Push(c, c.eax);  // 006AD575 push eax
    CallAt(c, R32(0x922214u), 0x006AD57C);  // 006AD576 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006AD57C add esp, 0x04
    if (c.eax == 0) goto loc_006AD653;  // 006AD581 jz 0x006AD653
    if (c.ebp < R32(c.esp + 0x40u)) {  // 006AD58B jnb 0x006AD596
        c.ecx = R32(c.esp + 0x38u);  // 006AD58D mov ecx, [esp+0x38]
        c.eax = c.edi + c.ecx * 1;  // 006AD591 lea eax, [edi+ecx*1]
        goto loc_006AD5AA;  // 006AD594 jmp 0x006AD5AA
    }
    c.edx = c.esi + 0x3u;  // 006AD596 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006AD599 push edx
    Push(c, c.esi);  // 006AD59A push esi
    c.ecx = c.esp + 0x40u;  // 006AD59B lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x006AD5A4);  // 006AD59F call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 006AD5A4 mov eax, [esp+0x38]
    c.eax = c.eax + c.edi;  // 006AD5A8 add eax, edi
loc_006AD5AA:
    c.ecx = R32(c.eax);  // 006AD5AA mov ecx, [eax]
    Push(c, 0x41000000u);  // 006AD5AC push 0x41000000
    Push(c, c.ecx);  // 006AD5B1 push ecx
    CallAt(c, R32(0x922DF4u), 0x006AD5B8);  // 006AD5B2 call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 006AD5B8 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006AD5BB push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006AD5C0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006AD5C9);  // 006AD5C4 call 0x0011EB50
    Push(c, 0x817A74u);  // 006AD5C9 push 0x817A74
    c.ecx = c.esp + 0x18u;  // 006AD5CE lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 006AD5D2 mov byte ptr [esp+0x50], 0x06
    CallAt(c, 0x0011EB50, 0x006AD5DC);  // 006AD5D7 call 0x0011EB50
    Push(c, c.ebx);  // 006AD5DC push ebx
    Push(c, c.ebx);  // 006AD5DD push ebx
    c.edx = c.esp + 0x20u;  // 006AD5DE lea edx, [esp+0x20]
    Push(c, c.edx);  // 006AD5E2 push edx
    c.eax = c.esp + 0x20u;  // 006AD5E3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006AD5E7 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 006AD5E8 mov byte ptr [esp+0x5C], 0x07
    CallAt(c, R32(0x9221CCu), 0x006AD5F3);  // 006AD5ED call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006AD5F3 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 006AD5F9 mov [esp+0x10], eax
    if (ua == ub) {  // 006AD5FD jnz 0x006AD603
        W32(c.esp + 0x10u, c.ebx);  // 006AD5FF mov [esp+0x10], ebx
    }
    if (c.ebp < R32(c.esp + 0x40u)) {  // 006AD607 jnb 0x006AD612
        c.ecx = R32(c.esp + 0x38u);  // 006AD609 mov ecx, [esp+0x38]
        c.eax = c.edi + c.ecx * 1;  // 006AD60D lea eax, [edi+ecx*1]
        goto loc_006AD626;  // 006AD610 jmp 0x006AD626
    }
    c.edx = c.esi + 0x3u;  // 006AD612 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006AD615 push edx
    Push(c, c.esi);  // 006AD616 push esi
    c.ecx = c.esp + 0x40u;  // 006AD617 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x006AD620);  // 006AD61B call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 006AD620 mov eax, [esp+0x38]
    c.eax = c.eax + c.edi;  // 006AD624 add eax, edi
loc_006AD626:
    c.eax = R32(c.eax);  // 006AD626 mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 006AD628 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006AD62C push ecx
    Push(c, c.eax);  // 006AD62D push eax
    CallAt(c, R32(0x922688u), 0x006AD634);  // 006AD62E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006AD634 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006AD637 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 006AD63B mov byte ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011D640, 0x006AD645);  // 006AD640 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006AD645 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006AD649 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x006AD653);  // 006AD64E call 0x0011D640
loc_006AD653:
    c.ecx = R32(c.esp + 0x40u);  // 006AD653 mov ecx, [esp+0x40]
    c.esi = c.esi + 1u;  // 006AD657 inc esi
    c.eax = 0u;  // 006AD658 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006AD65A add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006AD65D lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006AD662 setl al
    if (c.eax != c.ebx) goto loc_006AD518;  // 006AD667 jnz 0x006AD518
loc_006AD66D:
    c.ecx = R32(c.esp + 0x34u);  // 006AD66D mov ecx, [esp+0x34]
    c.eax = 0u;  // 006AD671 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006AD675 setnle al
    if (c.eax == c.ebx) goto loc_006AD7DC;  // 006AD67A jz 0x006AD7DC
    c.edi = 0u;  // 006AD680 xor edi, edi
    c.esi = 0x1u;  // 006AD682 mov esi, 0x01
loc_006AD687:
    c.ebp = c.esi - 0x1u;  // 006AD687 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006AD68C jnb 0x006AD696
        c.eax = R32(c.esp + 0x2Cu);  // 006AD68E mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 006AD692 add eax, edi
        goto loc_006AD6AB;  // 006AD694 jmp 0x006AD6AB
    }
    c.ecx = c.esi + 0x3u;  // 006AD696 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AD699 push ecx
    Push(c, c.esi);  // 006AD69A push esi
    c.ecx = c.esp + 0x34u;  // 006AD69B lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006AD6A4);  // 006AD69F call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006AD6A4 mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 006AD6A8 lea eax, [edi+edx*1]
loc_006AD6AB:
    c.eax = R32(c.eax);  // 006AD6AB mov eax, [eax]
    Push(c, c.eax);  // 006AD6AD push eax
    CallAt(c, R32(0x922210u), 0x006AD6B4);  // 006AD6AE call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006AD6B4 add esp, 0x04
    if (c.eax == 0) goto loc_006AD7C2;  // 006AD6B9 jz 0x006AD7C2
    if (c.ebp < R32(c.esp + 0x34u)) {  // 006AD6C3 jnb 0x006AD6CD
        c.eax = R32(c.esp + 0x2Cu);  // 006AD6C5 mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 006AD6C9 add eax, edi
        goto loc_006AD6E2;  // 006AD6CB jmp 0x006AD6E2
    }
    c.ecx = c.esi + 0x3u;  // 006AD6CD lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AD6D0 push ecx
    Push(c, c.esi);  // 006AD6D1 push esi
    c.ecx = c.esp + 0x34u;  // 006AD6D2 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006AD6DB);  // 006AD6D6 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006AD6DB mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 006AD6DF lea eax, [edi+edx*1]
loc_006AD6E2:
    c.eax = R32(c.eax);  // 006AD6E2 mov eax, [eax]
    Push(c, c.eax);  // 006AD6E4 push eax
    CallAt(c, R32(0x922214u), 0x006AD6EB);  // 006AD6E5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006AD6EB add esp, 0x04
    if (c.eax == 0) goto loc_006AD7C2;  // 006AD6F0 jz 0x006AD7C2
    if (c.ebp < R32(c.esp + 0x34u)) {  // 006AD6FA jnb 0x006AD705
        c.ecx = R32(c.esp + 0x2Cu);  // 006AD6FC mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 006AD700 lea eax, [edi+ecx*1]
        goto loc_006AD719;  // 006AD703 jmp 0x006AD719
    }
    c.edx = c.esi + 0x3u;  // 006AD705 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006AD708 push edx
    Push(c, c.esi);  // 006AD709 push esi
    c.ecx = c.esp + 0x34u;  // 006AD70A lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006AD713);  // 006AD70E call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 006AD713 mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 006AD717 add eax, edi
loc_006AD719:
    c.ecx = R32(c.eax);  // 006AD719 mov ecx, [eax]
    Push(c, 0x41000000u);  // 006AD71B push 0x41000000
    Push(c, c.ecx);  // 006AD720 push ecx
    CallAt(c, R32(0x922DF4u), 0x006AD727);  // 006AD721 call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 006AD727 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006AD72A push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006AD72F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AD738);  // 006AD733 call 0x0011EB50
    Push(c, 0x817A5Cu);  // 006AD738 push 0x817A5C
    c.ecx = c.esp + 0x18u;  // 006AD73D lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 006AD741 mov byte ptr [esp+0x50], 0x08
    CallAt(c, 0x0011EB50, 0x006AD74B);  // 006AD746 call 0x0011EB50
    Push(c, c.ebx);  // 006AD74B push ebx
    Push(c, c.ebx);  // 006AD74C push ebx
    c.edx = c.esp + 0x18u;  // 006AD74D lea edx, [esp+0x18]
    Push(c, c.edx);  // 006AD751 push edx
    c.eax = c.esp + 0x20u;  // 006AD752 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006AD756 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 006AD757 mov byte ptr [esp+0x5C], 0x09
    CallAt(c, R32(0x9221CCu), 0x006AD762);  // 006AD75C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006AD762 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 006AD768 mov [esp+0x18], eax
    if (ua == ub) {  // 006AD76C jnz 0x006AD772
        W32(c.esp + 0x18u, c.ebx);  // 006AD76E mov [esp+0x18], ebx
    }
    if (c.ebp < R32(c.esp + 0x34u)) {  // 006AD776 jnb 0x006AD781
        c.ecx = R32(c.esp + 0x2Cu);  // 006AD778 mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 006AD77C lea eax, [edi+ecx*1]
        goto loc_006AD795;  // 006AD77F jmp 0x006AD795
    }
    c.edx = c.esi + 0x3u;  // 006AD781 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006AD784 push edx
    Push(c, c.esi);  // 006AD785 push esi
    c.ecx = c.esp + 0x34u;  // 006AD786 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006AD78F);  // 006AD78A call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 006AD78F mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 006AD793 add eax, edi
loc_006AD795:
    c.eax = R32(c.eax);  // 006AD795 mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 006AD797 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006AD79B push ecx
    Push(c, c.eax);  // 006AD79C push eax
    CallAt(c, R32(0x922688u), 0x006AD7A3);  // 006AD79D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006AD7A3 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006AD7A6 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 006AD7AA mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011D640, 0x006AD7B4);  // 006AD7AF call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006AD7B4 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006AD7B8 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x006AD7C2);  // 006AD7BD call 0x0011D640
loc_006AD7C2:
    c.ecx = R32(c.esp + 0x34u);  // 006AD7C2 mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 006AD7C6 inc esi
    c.eax = 0u;  // 006AD7C7 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006AD7C9 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006AD7CC lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006AD7D1 setl al
    if (c.eax != c.ebx) goto loc_006AD687;  // 006AD7D6 jnz 0x006AD687
loc_006AD7DC:
    Push(c, 0x3F800000u);  // 006AD7DC push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006AD7E6);  // 006AD7E1 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x2Cu);  // 006AD7E6 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 006AD7EA xor eax, eax
    c.esp = c.esp + 0x4u;  // 006AD7EC add esp, 0x04
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006AD7F1 setnle al
    if (c.eax == c.ebx) goto loc_006AD960;  // 006AD7F6 jz 0x006AD960
    c.edi = 0u;  // 006AD7FC xor edi, edi
    c.esi = 0x1u;  // 006AD7FE mov esi, 0x01
    SetLow8(c.ebx, 0xAu);  // 006AD803 mov bl, 0x0A
loc_006AD805:
    c.ebp = c.esi - 0x1u;  // 006AD805 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006AD80A jnb 0x006AD814
        c.eax = R32(c.esp + 0x20u);  // 006AD80C mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 006AD810 add eax, edi
        goto loc_006AD829;  // 006AD812 jmp 0x006AD829
    }
    c.ecx = c.esi + 0x3u;  // 006AD814 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AD817 push ecx
    Push(c, c.esi);  // 006AD818 push esi
    c.ecx = c.esp + 0x28u;  // 006AD819 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006AD822);  // 006AD81D call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006AD822 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 006AD826 lea eax, [edi+edx*1]
loc_006AD829:
    c.eax = R32(c.eax);  // 006AD829 mov eax, [eax]
    Push(c, c.eax);  // 006AD82B push eax
    CallAt(c, R32(0x922210u), 0x006AD832);  // 006AD82C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006AD832 add esp, 0x04
    if (c.eax == 0) goto loc_006AD944;  // 006AD837 jz 0x006AD944
    if (c.ebp < R32(c.esp + 0x28u)) {  // 006AD841 jnb 0x006AD84B
        c.eax = R32(c.esp + 0x20u);  // 006AD843 mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 006AD847 add eax, edi
        goto loc_006AD860;  // 006AD849 jmp 0x006AD860
    }
    c.ecx = c.esi + 0x3u;  // 006AD84B lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006AD84E push ecx
    Push(c, c.esi);  // 006AD84F push esi
    c.ecx = c.esp + 0x28u;  // 006AD850 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006AD859);  // 006AD854 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006AD859 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 006AD85D lea eax, [edi+edx*1]
loc_006AD860:
    c.eax = R32(c.eax);  // 006AD860 mov eax, [eax]
    Push(c, c.eax);  // 006AD862 push eax
    CallAt(c, R32(0x922214u), 0x006AD869);  // 006AD863 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006AD869 add esp, 0x04
    if (c.eax == 0) goto loc_006AD944;  // 006AD86E jz 0x006AD944
    if (c.ebp < R32(c.esp + 0x28u)) {  // 006AD878 jnb 0x006AD883
        c.ecx = R32(c.esp + 0x20u);  // 006AD87A mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 006AD87E lea eax, [edi+ecx*1]
        goto loc_006AD897;  // 006AD881 jmp 0x006AD897
    }
    c.edx = c.esi + 0x3u;  // 006AD883 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006AD886 push edx
    Push(c, c.esi);  // 006AD887 push esi
    c.ecx = c.esp + 0x28u;  // 006AD888 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006AD891);  // 006AD88C call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 006AD891 mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 006AD895 add eax, edi
loc_006AD897:
    c.ecx = R32(c.eax);  // 006AD897 mov ecx, [eax]
    Push(c, 0x41000000u);  // 006AD899 push 0x41000000
    Push(c, c.ecx);  // 006AD89E push ecx
    CallAt(c, R32(0x922DF4u), 0x006AD8A5);  // 006AD89F call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 006AD8A5 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006AD8A8 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006AD8AD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AD8B6);  // 006AD8B1 call 0x0011EB50
    Push(c, 0x817A44u);  // 006AD8B6 push 0x817A44
    c.ecx = c.esp + 0x18u;  // 006AD8BB lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006AD8BF mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011EB50, 0x006AD8C8);  // 006AD8C3 call 0x0011EB50
    Push(c, 0x0u);  // 006AD8C8 push 0x00
    Push(c, 0x0u);  // 006AD8CA push 0x00
    c.edx = c.esp + 0x18u;  // 006AD8CC lea edx, [esp+0x18]
    Push(c, c.edx);  // 006AD8D0 push edx
    c.eax = c.esp + 0x20u;  // 006AD8D1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006AD8D5 push eax
    W8(c.esp + 0x5Cu, uint8_t(0xBu));  // 006AD8D6 mov byte ptr [esp+0x5C], 0x0B
    CallAt(c, R32(0x9221CCu), 0x006AD8E1);  // 006AD8DB call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006AD8E1 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 006AD8E7 mov [esp+0x18], eax
    if (ua == ub) {  // 006AD8EB jnz 0x006AD8F5
        W32(c.esp + 0x18u, 0x0u);  // 006AD8ED mov dword ptr [esp+0x18], 0x00
    }
    if (c.ebp < R32(c.esp + 0x28u)) {  // 006AD8F9 jnb 0x006AD904
        c.ecx = R32(c.esp + 0x20u);  // 006AD8FB mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 006AD8FF lea eax, [edi+ecx*1]
        goto loc_006AD918;  // 006AD902 jmp 0x006AD918
    }
    c.edx = c.esi + 0x3u;  // 006AD904 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006AD907 push edx
    Push(c, c.esi);  // 006AD908 push esi
    c.ecx = c.esp + 0x28u;  // 006AD909 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006AD912);  // 006AD90D call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 006AD912 mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 006AD916 add eax, edi
loc_006AD918:
    c.eax = R32(c.eax);  // 006AD918 mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 006AD91A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006AD91E push ecx
    Push(c, c.eax);  // 006AD91F push eax
    CallAt(c, R32(0x922688u), 0x006AD926);  // 006AD920 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006AD926 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006AD929 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006AD92D mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x006AD936);  // 006AD931 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006AD936 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006AD93A mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x006AD944);  // 006AD93F call 0x0011D640
loc_006AD944:
    c.ecx = R32(c.esp + 0x28u);  // 006AD944 mov ecx, [esp+0x28]
    c.esi = c.esi + 1u;  // 006AD948 inc esi
    c.eax = 0u;  // 006AD949 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006AD94B add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006AD94E lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006AD953 setl al
    if (c.eax != 0) goto loc_006AD805;  // 006AD958 jnz 0x006AD805
    c.ebx = 0u;  // 006AD95E xor ebx, ebx
loc_006AD960:
    c.eax = R32(c.esp + 0x54u);  // 006AD960 mov eax, [esp+0x54]
    Push(c, c.eax);  // 006AD964 push eax
    CallAt(c, R32(0x922540u), 0x006AD96B);  // 006AD965 call [0x00922540]
    c.eax = R32(c.esp + 0x24u);  // 006AD96B mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006AD96F add esp, 0x04
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 006AD974 mov byte ptr [esp+0x4C], 0x01
    if (ua != ub) {  // 006AD979 jz 0x006AD984
        Push(c, c.eax);  // 006AD97B push eax
        CallAt(c, 0x002F5E10, 0x006AD981);  // 006AD97C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AD981 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006AD984 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 006AD98A mov byte ptr [esp+0x4C], 0x00
    if (ua != ub) {  // 006AD98F jz 0x006AD99A
        Push(c, c.eax);  // 006AD991 push eax
        CallAt(c, 0x002F5E10, 0x006AD997);  // 006AD992 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AD997 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x38u);  // 006AD99A mov eax, [esp+0x38]
    c.edi = Pop(c);  // 006AD99E pop edi
    c.esi = Pop(c);  // 006AD99F pop esi
    c.ebp = Pop(c);  // 006AD9A0 pop ebp
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006AD9A3 mov dword ptr [esp+0x40], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006AD9AB pop ebx
    if (ua != ub) {  // 006AD9AC jz 0x006AD9B7
        Push(c, c.eax);  // 006AD9AE push eax
        CallAt(c, 0x002F5E10, 0x006AD9B4);  // 006AD9AF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AD9B4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 006AD9B7 mov ecx, [esp+0x34]
    W32(c.fs_base, c.ecx);  // 006AD9BB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x40u;  // 006AD9C2 add esp, 0x40
    return Ret(c);  // 006AD9C5 ret
}

// BroLvl_omaha_beach_DepotOpel2Damage_WaitTill_6AF560 (006AF560): a piece of BroLvl_omaha_beach_DepotOpel2Damage (+0x240); the texts active, done; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release; the script interface's 0x9222B4, 0x9222D0, 0x9222BC, 0x922928, 0x92216C, 0x9222C4; an SEH frame
void BroLvl_omaha_beach_DepotOpel2Damage_WaitTill_6AF560(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006AF560 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006AF566 push 0xFFFFFFFF
    Push(c, 0x35D8BAu);  // 006AF568 push 0x35D8BA
    Push(c, c.eax);  // 006AF56D push eax
    c.eax = R32(0x921F94u);  // 006AF56E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006AF573 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 006AF57A sub esp, 0x20
    ua = c.eax;
    Push(c, c.esi);  // 006AF57F push esi
    if (ua != 0) {  // 006AF580 jz 0x006AF587
        c.ecx = c.eax + 0x4u;  // 006AF582 lea ecx, [eax+0x04]
        goto loc_006AF589;  // 006AF585 jmp 0x006AF589
    }
    c.ecx = 0u;  // 006AF587 xor ecx, ecx
loc_006AF589:
    c.eax = 0x88BD9640u;  // 006AF589 mov eax, 0x88BD9640
    Push(c, c.eax);  // 006AF58E push eax
    Push(c, c.ecx);  // 006AF58F push ecx
    c.ecx = R32(c.ecx);  // 006AF590 mov ecx, [ecx]
    c.eax = c.esp;  // 006AF592 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006AF594 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006AF598 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006AF59F);  // 006AF59A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006AF59F add esp, 0x08
    Push(c, 0x83AECCu);  // 006AF5A2 push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 006AF5A7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006AF5B0);  // 006AF5AB call 0x0011EB50
    LoadSS(c, 0, R32(0x817D7Cu));  // 006AF5B0 movss xmm0, dword ptr [0x00817D7C]
    c.edx = R32(0x921F94u);  // 006AF5B8 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006AF5BE mov eax, [edx+0x850]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006AF5C4 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x817D78u));  // 006AF5CA movss xmm0, dword ptr [0x00817D78]
    c.ecx = R32(c.esp + 0xCu);  // 006AF5D2 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006AF5D6 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 006AF5DC mov edx, [esp+0x10]
    LoadSS(c, 0, R32(0x817D74u));  // 006AF5E0 movss xmm0, dword ptr [0x00817D74]
    W32(c.esp + 0x18u, c.ecx);  // 006AF5E8 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 006AF5EC mov [esp+0x1C], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006AF5F0 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 006AF5F6 mov ecx, [esp+0x14]
    c.edx = c.esp + 0x18u;  // 006AF5FA lea edx, [esp+0x18]
    Push(c, c.edx);  // 006AF5FE push edx
    W32(c.esp + 0x24u, c.ecx);  // 006AF5FF mov [esp+0x24], ecx
    Push(c, 0x74FD9724u);  // 006AF603 push 0x74FD9724
    c.ecx = c.esp + 0xCu;  // 006AF608 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006AF60C push ecx
    Push(c, c.eax);  // 006AF60D push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 006AF60E mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9222B4u), 0x006AF61C);  // 006AF616 call [0x009222B4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006AF61C or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006AF61F add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006AF622 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 006AF626 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006AF62F);  // 006AF62A call 0x0011D640
    c.edx = R32(0x921F94u);  // 006AF62F mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006AF635 mov eax, [edx+0x850]
    Push(c, c.eax);  // 006AF63B push eax
    CallAt(c, R32(0x9222D0u), 0x006AF642);  // 006AF63C call [0x009222D0]
    c.eax = R32(0x921F94u);  // 006AF642 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006AF647 add esp, 0x04
    if (c.eax != 0) {  // 006AF64C jz 0x006AF653
        c.ecx = c.eax + 0x4u;  // 006AF64E lea ecx, [eax+0x04]
        goto loc_006AF655;  // 006AF651 jmp 0x006AF655
    }
    c.ecx = 0u;  // 006AF653 xor ecx, ecx
loc_006AF655:
    c.eax = 0x88BD964Fu;  // 006AF655 mov eax, 0x88BD964F
    Push(c, c.eax);  // 006AF65A push eax
    Push(c, c.ecx);  // 006AF65B push ecx
    c.ecx = R32(c.ecx);  // 006AF65C mov ecx, [ecx]
    c.eax = c.esp;  // 006AF65E mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006AF660 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006AF664 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006AF66B);  // 006AF666 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006AF66B add esp, 0x08
    Push(c, 0x83AE34u);  // 006AF66E push 0x83AE34
    c.ecx = c.esp + 0x8u;  // 006AF673 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006AF67C);  // 006AF677 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006AF67C mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006AF682 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x4u;  // 006AF688 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 006AF68C push ecx
    Push(c, c.eax);  // 006AF68D push eax
    W32(c.esp + 0x34u, 0x1u);  // 006AF68E mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9222BCu), 0x006AF69C);  // 006AF696 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006AF69C add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 006AF69F lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 006AF6A3 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006AF6AC);  // 006AF6A7 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006AF6AC mov eax, [0x00921F94]
    W32(c.eax + 0x850u, R32(c.eax + 0x850u) + 1u);  // 006AF6B1 inc [eax+0x850]
    Push(c, 0x83AECCu);  // 006AF6B7 push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 006AF6BC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006AF6C5);  // 006AF6C0 call 0x0011EB50
    LoadSS(c, 0, R32(0x817D70u));  // 006AF6C5 movss xmm0, dword ptr [0x00817D70]
    c.edx = R32(0x921F94u);  // 006AF6CD mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006AF6D3 mov eax, [edx+0x850]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006AF6D9 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x817D6Cu));  // 006AF6DF movss xmm0, dword ptr [0x00817D6C]
    c.ecx = R32(c.esp + 0xCu);  // 006AF6E7 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006AF6EB movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 006AF6F1 mov edx, [esp+0x10]
    LoadSS(c, 0, R32(0x817D68u));  // 006AF6F5 movss xmm0, dword ptr [0x00817D68]
    W32(c.esp + 0x18u, c.ecx);  // 006AF6FD mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 006AF701 mov [esp+0x1C], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006AF705 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 006AF70B mov ecx, [esp+0x14]
    c.edx = c.esp + 0x18u;  // 006AF70F lea edx, [esp+0x18]
    Push(c, c.edx);  // 006AF713 push edx
    W32(c.esp + 0x24u, c.ecx);  // 006AF714 mov [esp+0x24], ecx
    Push(c, 0x357D6ACAu);  // 006AF718 push 0x357D6ACA
    c.ecx = c.esp + 0xCu;  // 006AF71D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006AF721 push ecx
    Push(c, c.eax);  // 006AF722 push eax
    W32(c.esp + 0x3Cu, 0x2u);  // 006AF723 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9222B4u), 0x006AF731);  // 006AF72B call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 006AF731 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006AF734 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 006AF738 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006AF741);  // 006AF73C call 0x0011D640
    c.edx = R32(0x921F94u);  // 006AF741 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006AF747 mov eax, [edx+0x850]
    Push(c, c.eax);  // 006AF74D push eax
    CallAt(c, R32(0x9222D0u), 0x006AF754);  // 006AF74E call [0x009222D0]
    c.eax = R32(0x921F94u);  // 006AF754 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006AF759 add esp, 0x04
    if (c.eax != 0) {  // 006AF75E jz 0x006AF765
        c.ecx = c.eax + 0x4u;  // 006AF760 lea ecx, [eax+0x04]
        goto loc_006AF767;  // 006AF763 jmp 0x006AF767
    }
    c.ecx = 0u;  // 006AF765 xor ecx, ecx
loc_006AF767:
    c.eax = 0x88BD964Eu;  // 006AF767 mov eax, 0x88BD964E
    Push(c, c.eax);  // 006AF76C push eax
    Push(c, c.ecx);  // 006AF76D push ecx
    c.ecx = R32(c.ecx);  // 006AF76E mov ecx, [ecx]
    c.eax = c.esp;  // 006AF770 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006AF772 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006AF776 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006AF77D);  // 006AF778 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006AF77D add esp, 0x08
    Push(c, 0x83AE34u);  // 006AF780 push 0x83AE34
    c.ecx = c.esp + 0x8u;  // 006AF785 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006AF78E);  // 006AF789 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006AF78E mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006AF794 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x4u;  // 006AF79A lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 006AF79E push ecx
    Push(c, c.eax);  // 006AF79F push eax
    W32(c.esp + 0x34u, 0x3u);  // 006AF7A0 mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9222BCu), 0x006AF7AE);  // 006AF7A8 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006AF7AE add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 006AF7B1 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 006AF7B5 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006AF7BE);  // 006AF7B9 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006AF7BE mov eax, [0x00921F94]
    W32(c.eax + 0x850u, R32(c.eax + 0x850u) + 1u);  // 006AF7C3 inc [eax+0x850]
    Push(c, 0x83AECCu);  // 006AF7C9 push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 006AF7CE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006AF7D7);  // 006AF7D2 call 0x0011EB50
    LoadSS(c, 0, R32(0x817D70u));  // 006AF7D7 movss xmm0, dword ptr [0x00817D70]
    c.edx = R32(0x921F94u);  // 006AF7DF mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006AF7E5 mov eax, [edx+0x850]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006AF7EB movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x817D6Cu));  // 006AF7F1 movss xmm0, dword ptr [0x00817D6C]
    c.ecx = R32(c.esp + 0xCu);  // 006AF7F9 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006AF7FD movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 006AF803 mov edx, [esp+0x10]
    LoadSS(c, 0, R32(0x817D68u));  // 006AF807 movss xmm0, dword ptr [0x00817D68]
    W32(c.esp + 0x18u, c.ecx);  // 006AF80F mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 006AF813 mov [esp+0x1C], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006AF817 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 006AF81D mov ecx, [esp+0x14]
    c.edx = c.esp + 0x18u;  // 006AF821 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006AF825 push edx
    W32(c.esp + 0x24u, c.ecx);  // 006AF826 mov [esp+0x24], ecx
    Push(c, 0x11577289u);  // 006AF82A push 0x11577289
    c.ecx = c.esp + 0xCu;  // 006AF82F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006AF833 push ecx
    Push(c, c.eax);  // 006AF834 push eax
    W32(c.esp + 0x3Cu, 0x4u);  // 006AF835 mov dword ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9222B4u), 0x006AF843);  // 006AF83D call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 006AF843 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006AF846 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 006AF84A mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006AF853);  // 006AF84E call 0x0011D640
    c.edx = R32(0x921F94u);  // 006AF853 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006AF859 mov eax, [edx+0x850]
    Push(c, c.eax);  // 006AF85F push eax
    CallAt(c, R32(0x9222D0u), 0x006AF866);  // 006AF860 call [0x009222D0]
    c.eax = R32(0x921F94u);  // 006AF866 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006AF86B add esp, 0x04
    if (c.eax != 0) {  // 006AF870 jz 0x006AF877
        c.ecx = c.eax + 0x4u;  // 006AF872 lea ecx, [eax+0x04]
        goto loc_006AF879;  // 006AF875 jmp 0x006AF879
    }
    c.ecx = 0u;  // 006AF877 xor ecx, ecx
loc_006AF879:
    c.eax = 0x17B2C8E1u;  // 006AF879 mov eax, 0x17B2C8E1
    Push(c, c.eax);  // 006AF87E push eax
    Push(c, c.ecx);  // 006AF87F push ecx
    c.ecx = R32(c.ecx);  // 006AF880 mov ecx, [ecx]
    c.eax = c.esp;  // 006AF882 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006AF884 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006AF888 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006AF88F);  // 006AF88A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006AF88F add esp, 0x08
    Push(c, 0x83AE34u);  // 006AF892 push 0x83AE34
    c.ecx = c.esp + 0x8u;  // 006AF897 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006AF8A0);  // 006AF89B call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006AF8A0 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006AF8A6 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x4u;  // 006AF8AC lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 006AF8B0 push ecx
    Push(c, c.eax);  // 006AF8B1 push eax
    W32(c.esp + 0x34u, 0x5u);  // 006AF8B2 mov dword ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9222BCu), 0x006AF8C0);  // 006AF8BA call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006AF8C0 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 006AF8C3 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 006AF8C7 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006AF8D0);  // 006AF8CB call 0x0011D640
    c.eax = R32(0x921F94u);  // 006AF8D0 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x850u);  // 006AF8D5 mov ecx, [eax+0x850]
    c.ecx = c.ecx + 1u;  // 006AF8DB inc ecx
    Push(c, 0xCu);  // 006AF8DC push 0x0C
    W32(c.eax + 0x850u, c.ecx);  // 006AF8DE mov [eax+0x850], ecx
    CallAt(c, R32(0x922928u), 0x006AF8EA);  // 006AF8E4 call [0x00922928]
    c.ecx = R32(c.esp + 0x38u);  // 006AF8EA mov ecx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 006AF8EE add esp, 0x04
    if (c.eax != 0) {  // 006AF8F3 jz 0x006AF907
        W32(c.eax, 0x7F5BA0u);  // 006AF8F5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A9AE0u);  // 006AF8FB mov dword ptr [eax+0x04], 0x6A9AE0
        W32(c.eax + 0x8u, c.ecx);  // 006AF902 mov [eax+0x08], ecx
        goto loc_006AF909;  // 006AF905 jmp 0x006AF909
    }
    c.eax = 0u;  // 006AF907 xor eax, eax
loc_006AF909:
    Push(c, 0x0u);  // 006AF909 push 0x00
    Push(c, c.eax);  // 006AF90B push eax
    Push(c, c.ecx);  // 006AF90C push ecx
    Push(c, 0x0u);  // 006AF90D push 0x00
    Push(c, 0x0u);  // 006AF90F push 0x00
    Push(c, 0x0u);  // 006AF911 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006AF919);  // 006AF913 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006AF919 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006AF91E add esp, 0x18
    if (c.eax != 0) {  // 006AF923 jz 0x006AF92A
        c.ecx = c.eax + 0x4u;  // 006AF925 lea ecx, [eax+0x04]
        goto loc_006AF92C;  // 006AF928 jmp 0x006AF92C
    }
    c.ecx = 0u;  // 006AF92A xor ecx, ecx
loc_006AF92C:
    c.edx = R32(c.ecx);  // 006AF92C mov edx, [ecx]
    c.eax = 0x17B2C8E0u;  // 006AF92E mov eax, 0x17B2C8E0
    Push(c, c.eax);  // 006AF933 push eax
    Push(c, c.ecx);  // 006AF934 push ecx
    c.eax = c.esp;  // 006AF935 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006AF937 mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 006AF93B mov [eax], edx
    CallAt(c, 0x0011E570, 0x006AF942);  // 006AF93D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006AF942 add esp, 0x08
    Push(c, 0x83AE34u);  // 006AF945 push 0x83AE34
    c.ecx = c.esp + 0x38u;  // 006AF94A lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x006AF953);  // 006AF94E call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006AF953 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006AF958 mov eax, [eax+0x850]
    c.ecx = c.esp + 0x34u;  // 006AF95E lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006AF962 push ecx
    Push(c, c.eax);  // 006AF963 push eax
    W32(c.esp + 0x34u, 0x6u);  // 006AF964 mov dword ptr [esp+0x34], 0x06
    CallAt(c, R32(0x9222BCu), 0x006AF972);  // 006AF96C call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006AF972 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 006AF975 lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, c.esi);  // 006AF979 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006AF982);  // 006AF97D call 0x0011D640
    c.ecx = R32(0x922EC0u);  // 006AF982 mov ecx, [0x00922EC0]
    c.edx = R32(0x921F94u);  // 006AF988 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006AF98E mov eax, [edx+0x850]
    Push(c, c.ecx);  // 006AF994 push ecx
    Push(c, 0xAD4399BCu);  // 006AF995 push 0xAD4399BC
    Push(c, c.eax);  // 006AF99A push eax
    CallAt(c, R32(0x9222C4u), 0x006AF9A1);  // 006AF99B call [0x009222C4]
    c.eax = R32(0x921F94u);  // 006AF9A1 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x850u);  // 006AF9A6 mov ecx, [eax+0x850]
    c.esp = c.esp + 0xCu;  // 006AF9AC add esp, 0x0C
    c.ecx = c.ecx + 1u;  // 006AF9AF inc ecx
    W32(c.eax + 0x850u, c.ecx);  // 006AF9B0 mov [eax+0x850], ecx
    Push(c, 0x83AECCu);  // 006AF9B6 push 0x83AECC
    c.ecx = c.esp + 0x38u;  // 006AF9BB lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x006AF9C4);  // 006AF9BF call 0x0011EB50
    LoadSS(c, 0, R32(0x817D64u));  // 006AF9C4 movss xmm0, dword ptr [0x00817D64]
    c.edx = R32(0x921F94u);  // 006AF9CC mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006AF9D2 mov eax, [edx+0x850]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006AF9D8 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x817D60u));  // 006AF9DE movss xmm0, dword ptr [0x00817D60]
    c.ecx = R32(c.esp + 0xCu);  // 006AF9E6 mov ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006AF9EA movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 006AF9F0 mov edx, [esp+0x10]
    LoadSS(c, 0, R32(0x817D5Cu));  // 006AF9F4 movss xmm0, dword ptr [0x00817D5C]
    W32(c.esp + 0x18u, c.ecx);  // 006AF9FC mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 006AFA00 mov [esp+0x1C], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006AFA04 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 006AFA0A mov ecx, [esp+0x14]
    c.edx = c.esp + 0x18u;  // 006AFA0E lea edx, [esp+0x18]
    Push(c, c.edx);  // 006AFA12 push edx
    W32(c.esp + 0x24u, c.ecx);  // 006AFA13 mov [esp+0x24], ecx
    Push(c, 0x79B41B6Cu);  // 006AFA17 push 0x79B41B6C
    c.ecx = c.esp + 0x3Cu;  // 006AFA1C lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006AFA20 push ecx
    Push(c, c.eax);  // 006AFA21 push eax
    W32(c.esp + 0x3Cu, 0x7u);  // 006AFA22 mov dword ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9222B4u), 0x006AFA30);  // 006AFA2A call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 006AFA30 add esp, 0x10
    c.ecx = c.esp + 0x34u;  // 006AFA33 lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, c.esi);  // 006AFA37 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006AFA40);  // 006AFA3B call 0x0011D640
    c.edx = R32(0x921F94u);  // 006AFA40 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006AFA46 mov eax, [edx+0x850]
    Push(c, c.eax);  // 006AFA4C push eax
    CallAt(c, R32(0x9222D0u), 0x006AFA53);  // 006AFA4D call [0x009222D0]
    c.eax = R32(0x921F94u);  // 006AFA53 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006AFA58 add esp, 0x04
    if (c.eax != 0) {  // 006AFA5D jz 0x006AFA64
        c.ecx = c.eax + 0x4u;  // 006AFA5F lea ecx, [eax+0x04]
        goto loc_006AFA66;  // 006AFA62 jmp 0x006AFA66
    }
    c.ecx = 0u;  // 006AFA64 xor ecx, ecx
loc_006AFA66:
    c.eax = 0x17B2C8E3u;  // 006AFA66 mov eax, 0x17B2C8E3
    Push(c, c.eax);  // 006AFA6B push eax
    Push(c, c.ecx);  // 006AFA6C push ecx
    c.ecx = R32(c.ecx);  // 006AFA6D mov ecx, [ecx]
    c.eax = c.esp;  // 006AFA6F mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006AFA71 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 006AFA75 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006AFA7C);  // 006AFA77 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006AFA7C add esp, 0x08
    Push(c, 0x83AE34u);  // 006AFA7F push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 006AFA84 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006AFA8D);  // 006AFA88 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006AFA8D mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x850u);  // 006AFA93 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x8u;  // 006AFA99 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006AFA9D push ecx
    Push(c, c.eax);  // 006AFA9E push eax
    W32(c.esp + 0x34u, 0x8u);  // 006AFA9F mov dword ptr [esp+0x34], 0x08
    CallAt(c, R32(0x9222BCu), 0x006AFAAD);  // 006AFAA7 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006AFAAD add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006AFAB0 lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, c.esi);  // 006AFAB4 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006AFABD);  // 006AFAB8 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006AFABD mov eax, [0x00921F94]
    W32(c.eax + 0x850u, R32(c.eax + 0x850u) + 1u);  // 006AFAC2 inc [eax+0x850]
    c.ecx = R32(c.esp + 0x24u);  // 006AFAC8 mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 006AFACC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006AFAD3 pop esi
    c.esp = c.esp + 0x2Cu;  // 006AFAD4 add esp, 0x2C
    return Ret(c);  // 006AFAD7 ret
}

// BroLvl_omaha_beach_SkipToDepot_WaitOnObjectLoop_6B5660 (006B5660): the texts 5000, r_zfar, targetname, depot_skip, script_origin, omaha_beach_zone08, omaha_beach_zone08b, omaha_beach_zone01, omaha_beach_zone02, omaha_beach_zone03, omaha_beach_zone04, omaha_beach_lci, omaha_beach_depot, omaha_beach_zone10, first_88_chain_node_2, objective_complete_; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, BroLvl_omaheach_EntVecThreads, Scr_Wait, ScrString_AppendInt, Scr_HashScriptString, Scr_WaitFrames; the script interface's 0x9222E4, 0x922540, 0x9221CC, 0x922AB8, 0x9227F4, 0x922B20, 0x9222F0, 0x9224FC, 0x922494, 0x9224A4, 0x92249C, 0x9221A4, 0x922618, 0x92250C; a loop; an SEH frame
void BroLvl_omaha_beach_SkipToDepot_WaitOnObjectLoop_6B5660(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B5660 push 0xFFFFFFFF
    Push(c, 0x35DF7Bu);  // 006B5662 push 0x35DF7B
    c.eax = R32(c.fs_base);  // 006B5667 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B566D push eax
    W32(c.fs_base, c.esp);  // 006B566E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006B5675 sub esp, 0x2C
    Push(c, c.ebx);  // 006B5678 push ebx
    Push(c, c.ebp);  // 006B5679 push ebp
    Push(c, c.esi);  // 006B567A push esi
    Push(c, c.edi);  // 006B567B push edi
    Push(c, 0x81856Cu);  // 006B567C push 0x81856C
    Push(c, 0x83C34Cu);  // 006B5681 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x006B568C);  // 006B5686 call [0x009222E4]
    c.eax = R32(0x921F94u);  // 006B568C mov eax, [0x00921F94]
    W32(c.eax + 0x844u, 0x6u);  // 006B5691 mov dword ptr [eax+0x844], 0x06
    c.ecx = R32(0x921F94u);  // 006B569B mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x840u);  // 006B56A1 mov eax, [ecx+0x840]
    Push(c, c.eax);  // 006B56A7 push eax
    CallAt(c, R32(0x922540u), 0x006B56AE);  // 006B56A8 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 006B56AE add esp, 0x0C
    Push(c, 0x82DDA8u);  // 006B56B1 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006B56B6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B56BF);  // 006B56BA call 0x0011EB50
    Push(c, 0x818560u);  // 006B56BF push 0x818560
    c.ecx = c.esp + 0x14u;  // 006B56C4 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, 0x0u);  // 006B56C8 mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011EB50, 0x006B56D5);  // 006B56D0 call 0x0011EB50
    Push(c, 0x0u);  // 006B56D5 push 0x00
    Push(c, 0x0u);  // 006B56D7 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006B56D9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B56DD push edx
    c.eax = c.esp + 0x1Cu;  // 006B56DE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006B56E2 push eax
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006B56E3 mov byte ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221CCu), 0x006B56EE);  // 006B56E8 call [0x009221CC]
    c.edi = c.eax;  // 006B56EE mov edi, eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 006B56F0 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006B56F3 add esp, 0x10
    if (c.edi == c.esi) {  // 006B56F8 jnz 0x006B56FC
        c.edi = 0u;  // 006B56FA xor edi, edi
    }
    c.ecx = c.esp + 0x10u;  // 006B56FC lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 006B5700 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x006B570A);  // 006B5705 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006B570A lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 006B570E mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006B5717);  // 006B5712 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 006B5717 lea ecx, [esp+0x24]
    Push(c, c.edi);  // 006B571B push edi
    Push(c, c.ecx);  // 006B571C push ecx
    CallAt(c, R32(0x922AB8u), 0x006B5723);  // 006B571D call [0x00922AB8]
    c.edx = R32(c.eax);  // 006B5723 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 006B5725 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 006B5729 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 006B572C mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006B5730 mov edx, [eax+0x08]
    c.ecx = R32(0x921FA8u);  // 006B5733 mov ecx, [0x00921FA8]
    c.eax = c.esp + 0x38u;  // 006B5739 lea eax, [esp+0x38]
    Push(c, c.eax);  // 006B573D push eax
    Push(c, c.ecx);  // 006B573E push ecx
    W32(c.esp + 0x48u, c.edx);  // 006B573F mov [esp+0x48], edx
    CallAt(c, R32(0x9227F4u), 0x006B5749);  // 006B5743 call [0x009227F4]
    c.esp = c.esp + 0x10u;  // 006B5749 add esp, 0x10
    Push(c, 0x83AB88u);  // 006B574C push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 006B5751 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B575A);  // 006B5755 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006B575A mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 006B5760 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 006B5766 push eax
    c.ecx = c.esp + 0x28u;  // 006B5767 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006B576B push ecx
    W32(c.esp + 0x4Cu, 0x2u);  // 006B576C mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x922B20u), 0x006B577A);  // 006B5774 call [0x00922B20]
    c.edx = R32(c.eax);  // 006B577A mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 006B577C mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 006B5780 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 006B5783 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006B5787 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 006B578A push 0x00
    c.eax = c.esp + 0x3Cu;  // 006B578C lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006B5790 push eax
    c.ecx = c.esp + 0x24u;  // 006B5791 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006B5795 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 006B5796 mov [esp+0x4C], edx
    CallAt(c, R32(0x9222F0u), 0x006B57A0);  // 006B579A call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006B57A0 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B57A3 lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 006B57A7 mov ebx, eax
    W32(c.esp + 0x44u, c.esi);  // 006B57A9 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006B57B2);  // 006B57AD call 0x0011D640
    c.edx = R32(0x921F94u);  // 006B57B2 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 006B57B8 mov eax, [edx+0x7F8]
    Push(c, c.ebx);  // 006B57BE push ebx
    Push(c, c.eax);  // 006B57BF push eax
    CallAt(c, R32(0x9224FCu), 0x006B57C6);  // 006B57C0 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 006B57C6 add esp, 0x08
    Push(c, 0x8164F0u);  // 006B57C9 push 0x8164F0
    c.ecx = c.esp + 0x18u;  // 006B57CE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B57D7);  // 006B57D2 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 006B57D7 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006B57DB push eax
    W32(c.esp + 0x48u, 0x3u);  // 006B57DC mov dword ptr [esp+0x48], 0x03
    CallAt(c, R32(0x922494u), 0x006B57EA);  // 006B57E4 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006B57EA add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006B57ED lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006B57F1 mov ebp, eax
    W32(c.esp + 0x44u, c.esi);  // 006B57F3 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006B57FC);  // 006B57F7 call 0x0011D640
    Push(c, 0xBF800000u);  // 006B57FC push 0xBF800000
    Push(c, c.ebp);  // 006B5801 push ebp
    CallAt(c, R32(0x9224A4u), 0x006B5808);  // 006B5802 call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 006B5808 add esp, 0x08
    Push(c, 0x81854Cu);  // 006B580B push 0x81854C
    c.ecx = c.esp + 0x18u;  // 006B5810 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B5819);  // 006B5814 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 006B5819 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006B581D push ecx
    W32(c.esp + 0x48u, 0x4u);  // 006B581E mov dword ptr [esp+0x48], 0x04
    CallAt(c, R32(0x922494u), 0x006B582C);  // 006B5826 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006B582C add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006B582F lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006B5833 mov ebp, eax
    W32(c.esp + 0x44u, c.esi);  // 006B5835 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006B583E);  // 006B5839 call 0x0011D640
    Push(c, 0xBF800000u);  // 006B583E push 0xBF800000
    Push(c, c.ebp);  // 006B5843 push ebp
    CallAt(c, R32(0x9224A4u), 0x006B584A);  // 006B5844 call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 006B584A add esp, 0x08
    Push(c, 0x818538u);  // 006B584D push 0x818538
    c.ecx = c.esp + 0x18u;  // 006B5852 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B585B);  // 006B5856 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 006B585B lea edx, [esp+0x14]
    Push(c, c.edx);  // 006B585F push edx
    W32(c.esp + 0x48u, 0x5u);  // 006B5860 mov dword ptr [esp+0x48], 0x05
    CallAt(c, R32(0x922494u), 0x006B586E);  // 006B5868 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006B586E add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006B5871 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006B5875 mov ebp, eax
    W32(c.esp + 0x44u, c.esi);  // 006B5877 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006B5880);  // 006B587B call 0x0011D640
    Push(c, 0xBF800000u);  // 006B5880 push 0xBF800000
    Push(c, c.ebp);  // 006B5885 push ebp
    CallAt(c, R32(0x9224A4u), 0x006B588C);  // 006B5886 call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 006B588C add esp, 0x08
    Push(c, 0x817334u);  // 006B588F push 0x817334
    c.ecx = c.esp + 0x18u;  // 006B5894 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B589D);  // 006B5898 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 006B589D lea eax, [esp+0x14]
    Push(c, c.eax);  // 006B58A1 push eax
    W32(c.esp + 0x48u, 0x6u);  // 006B58A2 mov dword ptr [esp+0x48], 0x06
    CallAt(c, R32(0x922494u), 0x006B58B0);  // 006B58AA call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006B58B0 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006B58B3 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006B58B7 mov ebp, eax
    W32(c.esp + 0x44u, c.esi);  // 006B58B9 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006B58C2);  // 006B58BD call 0x0011D640
    Push(c, 0xBF800000u);  // 006B58C2 push 0xBF800000
    Push(c, c.ebp);  // 006B58C7 push ebp
    CallAt(c, R32(0x9224A4u), 0x006B58CE);  // 006B58C8 call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 006B58CE add esp, 0x08
    Push(c, 0x818524u);  // 006B58D1 push 0x818524
    c.ecx = c.esp + 0x18u;  // 006B58D6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B58DF);  // 006B58DA call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 006B58DF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006B58E3 push ecx
    W32(c.esp + 0x48u, 0x7u);  // 006B58E4 mov dword ptr [esp+0x48], 0x07
    CallAt(c, R32(0x922494u), 0x006B58F2);  // 006B58EC call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006B58F2 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006B58F5 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006B58F9 mov ebp, eax
    W32(c.esp + 0x44u, c.esi);  // 006B58FB mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006B5904);  // 006B58FF call 0x0011D640
    Push(c, 0xBF800000u);  // 006B5904 push 0xBF800000
    Push(c, c.ebp);  // 006B5909 push ebp
    CallAt(c, R32(0x9224A4u), 0x006B5910);  // 006B590A call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 006B5910 add esp, 0x08
    Push(c, 0x818510u);  // 006B5913 push 0x818510
    c.ecx = c.esp + 0x18u;  // 006B5918 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B5921);  // 006B591C call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 006B5921 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006B5925 push edx
    W32(c.esp + 0x48u, 0x8u);  // 006B5926 mov dword ptr [esp+0x48], 0x08
    CallAt(c, R32(0x922494u), 0x006B5934);  // 006B592E call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006B5934 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006B5937 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006B593B mov ebp, eax
    W32(c.esp + 0x44u, c.esi);  // 006B593D mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006B5946);  // 006B5941 call 0x0011D640
    Push(c, 0xBF800000u);  // 006B5946 push 0xBF800000
    Push(c, c.ebp);  // 006B594B push ebp
    CallAt(c, R32(0x9224A4u), 0x006B5952);  // 006B594C call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 006B5952 add esp, 0x08
    Push(c, 0x8164E0u);  // 006B5955 push 0x8164E0
    c.ecx = c.esp + 0x18u;  // 006B595A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B5963);  // 006B595E call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 006B5963 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006B5967 push eax
    W32(c.esp + 0x48u, 0x9u);  // 006B5968 mov dword ptr [esp+0x48], 0x09
    CallAt(c, R32(0x922494u), 0x006B5976);  // 006B5970 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006B5976 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006B5979 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006B597D mov ebp, eax
    W32(c.esp + 0x44u, c.esi);  // 006B597F mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006B5988);  // 006B5983 call 0x0011D640
    Push(c, 0xBF800000u);  // 006B5988 push 0xBF800000
    Push(c, c.ebp);  // 006B598D push ebp
    CallAt(c, R32(0x9224A4u), 0x006B5994);  // 006B598E call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 006B5994 add esp, 0x08
    Push(c, 0x8184FCu);  // 006B5997 push 0x8184FC
    c.ecx = c.esp + 0x18u;  // 006B599C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B59A5);  // 006B59A0 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 006B59A5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006B59A9 push ecx
    W32(c.esp + 0x48u, 0xAu);  // 006B59AA mov dword ptr [esp+0x48], 0x0A
    CallAt(c, R32(0x922494u), 0x006B59B8);  // 006B59B2 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006B59B8 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006B59BB lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006B59BF mov ebp, eax
    W32(c.esp + 0x44u, c.esi);  // 006B59C1 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006B59CA);  // 006B59C5 call 0x0011D640
    Push(c, 0x0u);  // 006B59CA push 0x00
    Push(c, c.ebp);  // 006B59CC push ebp
    CallAt(c, R32(0x9224A4u), 0x006B59D3);  // 006B59CD call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 006B59D3 add esp, 0x08
    Push(c, 0x8164CCu);  // 006B59D6 push 0x8164CC
    c.ecx = c.esp + 0x18u;  // 006B59DB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B59E4);  // 006B59DF call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 006B59E4 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006B59E8 push edx
    W32(c.esp + 0x48u, 0xBu);  // 006B59E9 mov dword ptr [esp+0x48], 0x0B
    CallAt(c, R32(0x922494u), 0x006B59F7);  // 006B59F1 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006B59F7 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006B59FA lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006B59FE mov ebp, eax
    W32(c.esp + 0x44u, c.esi);  // 006B5A00 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006B5A09);  // 006B5A04 call 0x0011D640
    Push(c, 0x0u);  // 006B5A09 push 0x00
    Push(c, c.ebp);  // 006B5A0B push ebp
    CallAt(c, R32(0x9224A4u), 0x006B5A12);  // 006B5A0C call [0x009224A4]
    Push(c, c.ebp);  // 006B5A12 push ebp
    CallAt(c, 0x0011E780, 0x006B5A18);  // 006B5A13 call 0x0011E780
    c.eax = c.esp + 0x3Cu;  // 006B5A18 lea eax, [esp+0x3C]
    Push(c, c.edi);  // 006B5A1C push edi
    Push(c, c.eax);  // 006B5A1D push eax
    CallAt(c, R32(0x922AB8u), 0x006B5A24);  // 006B5A1E call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006B5A24 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B5A26 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B5A29 mov eax, [eax+0x08]
    Push(c, c.eax);  // 006B5A2C push eax
    Push(c, c.edx);  // 006B5A2D push edx
    Push(c, c.ecx);  // 006B5A2E push ecx
    CallAt(c, R32(0x92249Cu), 0x006B5A35);  // 006B5A2F call [0x0092249C]
    Push(c, c.eax);  // 006B5A35 push eax
    CallAt(c, 0x0011E780, 0x006B5A3B);  // 006B5A36 call 0x0011E780
    c.eax = R32(0x921F94u);  // 006B5A3B mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006B5A40 add esp, 0x24
    if (c.eax != 0) {  // 006B5A45 jz 0x006B5A4C
        c.eax = c.eax + 0x4u;  // 006B5A47 add eax, 0x04
        goto loc_006B5A4E;  // 006B5A4A jmp 0x006B5A4E
    }
    c.eax = 0u;  // 006B5A4C xor eax, eax
loc_006B5A4E:
    c.eax = R32(c.eax);  // 006B5A4E mov eax, [eax]
    Push(c, 0xB88FDB9Cu);  // 006B5A50 push 0xB88FDB9C
    Push(c, c.eax);  // 006B5A55 push eax
    CallAt(c, R32(0x9221A4u), 0x006B5A5C);  // 006B5A56 call [0x009221A4]
    c.ecx = c.esp + 0x38u;  // 006B5A5C lea ecx, [esp+0x38]
    Push(c, c.edi);  // 006B5A60 push edi
    Push(c, c.ecx);  // 006B5A61 push ecx
    CallAt(c, R32(0x922AB8u), 0x006B5A68);  // 006B5A62 call [0x00922AB8]
    c.edx = R32(c.eax);  // 006B5A68 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006B5A6A mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 006B5A6D mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 006B5A71 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 006B5A74 movss xmm2, dword ptr [esp+0x34]
    W32(c.esp + 0x3Cu, c.edx);  // 006B5A7A mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 006B5A7E movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 006B5A84 addss xmm0, [0x0083EEAC]
    W32(c.esp + 0x38u, c.ecx);  // 006B5A8C mov [esp+0x38], ecx
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 006B5A90 movss xmm1, dword ptr [esp+0x38]
    c.esp = c.esp + 0xCu;  // 006B5A96 add esp, 0x0C
    c.eax = c.esp;  // 006B5A99 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 006B5A9B mov byte ptr [eax], 0x00
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006B5A9E movss [esp+0x3C], xmm0
    c.xmm[0] = X86Xmm{};  // 006B5AA4 xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.esp);  // 006B5AA7 mov [esp+0x18], esp
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 006B5AAB movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(0x83F018u));  // 006B5AB1 movss xmm1, dword ptr [0x0083F018]
    c.esp = c.esp - 0xCu;  // 006B5AB9 sub esp, 0x0C
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006B5ABC movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 006B5AC2 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006B5AC6 mov eax, esp
    W32(c.eax, c.ecx);  // 006B5AC8 mov [eax], ecx
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 006B5ACA movss [esp+0x38], xmm1
    c.edx = R32(c.esp + 0x38u);  // 006B5AD0 mov edx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 006B5AD4 mov [eax+0x04], edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006B5AD7 movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 006B5ADD mov ecx, [esp+0x3C]
    W32(c.eax + 0x8u, c.ecx);  // 006B5AE1 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x44u);  // 006B5AE4 mov ecx, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 006B5AE8 sub esp, 0x0C
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 006B5AEB movss [esp+0x4C], xmm2
    c.eax = R32(c.esp + 0x4Cu);  // 006B5AF1 mov eax, [esp+0x4C]
    c.edx = c.esp;  // 006B5AF5 mov edx, esp
    W32(c.edx, c.eax);  // 006B5AF7 mov [edx], eax
    c.eax = R32(c.esp + 0x54u);  // 006B5AF9 mov eax, [esp+0x54]
    W32(c.edx + 0x4u, c.ecx);  // 006B5AFD mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 006B5B00 mov [edx+0x08], eax
    CallAt(c, 0x006B0C20, 0x006B5B08);  // 006B5B03 call 0x006B0C20
    c.esp = c.esp + 0x1Cu;  // 006B5B08 add esp, 0x1C
    Push(c, 0x82DDA8u);  // 006B5B0B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006B5B10 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B5B19);  // 006B5B14 call 0x0011EB50
    Push(c, 0x8184E4u);  // 006B5B19 push 0x8184E4
    c.ecx = c.esp + 0x18u;  // 006B5B1E lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, 0xCu);  // 006B5B22 mov dword ptr [esp+0x48], 0x0C
    CallAt(c, 0x0011EB50, 0x006B5B2F);  // 006B5B2A call 0x0011EB50
    Push(c, 0x0u);  // 006B5B2F push 0x00
    Push(c, 0x0u);  // 006B5B31 push 0x00
    c.ecx = c.esp + 0x18u;  // 006B5B33 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B5B37 push ecx
    c.edx = c.esp + 0x20u;  // 006B5B38 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006B5B3C push edx
    W8(c.esp + 0x54u, uint8_t(0xDu));  // 006B5B3D mov byte ptr [esp+0x54], 0x0D
    CallAt(c, R32(0x9221CCu), 0x006B5B48);  // 006B5B42 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006B5B48 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 006B5B4D mov [esp+0x18], eax
    if (ua == ub) {  // 006B5B51 jnz 0x006B5B5B
        W32(c.esp + 0x18u, 0x0u);  // 006B5B53 mov dword ptr [esp+0x18], 0x00
    }
    c.ecx = c.esp + 0x14u;  // 006B5B5B lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0xCu));  // 006B5B5F mov byte ptr [esp+0x44], 0x0C
    CallAt(c, 0x0011D640, 0x006B5B69);  // 006B5B64 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006B5B69 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.esi);  // 006B5B6D mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006B5B76);  // 006B5B71 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B5B76 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x7F8u);  // 006B5B7B mov eax, [eax+0x7F8]
    c.ecx = c.esp + 0x18u;  // 006B5B81 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B5B85 push ecx
    Push(c, c.eax);  // 006B5B86 push eax
    CallAt(c, R32(0x922618u), 0x006B5B8D);  // 006B5B87 call [0x00922618]
    c.edx = R32(0x921F94u);  // 006B5B8D mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 006B5B93 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 006B5B99 push eax
    CallAt(c, R32(0x92250Cu), 0x006B5BA0);  // 006B5B9A call [0x0092250C]
    Push(c, 0x3C23D70Au);  // 006B5BA0 push 0x3C23D70A
    CallAt(c, 0x0011E4F0, 0x006B5BAA);  // 006B5BA5 call 0x0011E4F0
    Push(c, c.ebx);  // 006B5BAA push ebx
    CallAt(c, R32(0x922540u), 0x006B5BB1);  // 006B5BAB call [0x00922540]
    c.esp = c.esp + 0x14u;  // 006B5BB1 add esp, 0x14
    c.edi = 0x1u;  // 006B5BB4 mov edi, 0x01
    c.ebp = 0xEu;  // 006B5BB9 mov ebp, 0x0E
    c.edi = c.edi;  // 006B5BBE mov edi, edi
loc_006B5BC0:
    c.eax = R32(0x921F94u);  // 006B5BC0 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B5BC7 jz 0x006B5BCE
        c.ebx = c.eax + 0x4u;  // 006B5BC9 lea ebx, [eax+0x04]
        goto loc_006B5BD0;  // 006B5BCC jmp 0x006B5BD0
    }
    c.ebx = 0u;  // 006B5BCE xor ebx, ebx
loc_006B5BD0:
    Push(c, c.edi);  // 006B5BD0 push edi
    c.eax = c.esp + 0x20u;  // 006B5BD1 lea eax, [esp+0x20]
    Push(c, 0x8184ACu);  // 006B5BD5 push 0x8184AC
    Push(c, c.eax);  // 006B5BDA push eax
    CallAt(c, 0x0011A7D0, 0x006B5BE0);  // 006B5BDB call 0x0011A7D0
    Push(c, c.eax);  // 006B5BE0 push eax
    c.ecx = c.esp + 0x30u;  // 006B5BE1 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006B5BE5 push ecx
    W32(c.esp + 0x58u, c.ebp);  // 006B5BE6 mov [esp+0x58], ebp
    CallAt(c, 0x0011D8B0, 0x006B5BEF);  // 006B5BEA call 0x0011D8B0
    c.eax = R32(c.eax);  // 006B5BEF mov eax, [eax]
    c.ecx = R32(c.ebx);  // 006B5BF1 mov ecx, [ebx]
    Push(c, c.eax);  // 006B5BF3 push eax
    Push(c, c.ecx);  // 006B5BF4 push ecx
    CallAt(c, R32(0x9221A4u), 0x006B5BFB);  // 006B5BF5 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 006B5BFB add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 006B5BFE lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.esi);  // 006B5C02 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x006B5C0B);  // 006B5C06 call 0x0011D640
    Push(c, 0x0u);  // 006B5C0B push 0x00
    CallAt(c, 0x0011E540, 0x006B5C12);  // 006B5C0D call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006B5C12 add esp, 0x04
    c.edi = c.edi + 1u;  // 006B5C15 inc edi
    if (int32_t(c.edi) < int32_t(0x8u)) goto loc_006B5BC0;  // 006B5C19 jl 0x006B5BC0
    c.ecx = R32(c.esp + 0x3Cu);  // 006B5C1B mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 006B5C1F pop edi
    c.esi = Pop(c);  // 006B5C20 pop esi
    c.ebp = Pop(c);  // 006B5C21 pop ebp
    W32(c.fs_base, c.ecx);  // 006B5C22 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B5C29 pop ebx
    c.esp = c.esp + 0x38u;  // 006B5C2A add esp, 0x38
    return Ret(c);  // 006B5C2D ret
}

// BroLvl_omaha_beach_Event3cBeach_Wait_6B8BF0 (006B8BF0): the texts 4500, r_zfar, r_znear, targetname, beach_skip, OMA_E03L06_RCO_TwoKindsOf, script_origin, OMA_E03c_L, OMA_E03c_R, oma_ev3c, default; calls ScriptString_FromText, ScriptString_Release, BroLvl_omaheach_EntVecThreads, Scr_Wait, Scr_WaitTill; the script interface's 0x9222E4, 0x922A08, 0x922A10, 0x92250C, 0x9221CC, 0x922AB8, 0x92220C, 0x922B20, 0x9222F0, 0x9221E8, 0x922A30, 0x92290C, 0x922A78, 0x922928, 0x92216C, 0x922A34, 0x9221EC, 0x922624, 0x922540; an SEH frame
void BroLvl_omaha_beach_Event3cBeach_Wait_6B8BF0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006B8BF0 push 0xFFFFFFFF
    Push(c, 0x35E2E8u);  // 006B8BF2 push 0x35E2E8
    c.eax = R32(c.fs_base);  // 006B8BF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B8BFD push eax
    W32(c.fs_base, c.esp);  // 006B8BFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 006B8C05 sub esp, 0x38
    Push(c, c.ebx);  // 006B8C08 push ebx
    Push(c, c.ebp);  // 006B8C09 push ebp
    Push(c, c.esi);  // 006B8C0A push esi
    Push(c, c.edi);  // 006B8C0B push edi
    Push(c, 0x8045C4u);  // 006B8C0C push 0x8045C4
    Push(c, 0x83C34Cu);  // 006B8C11 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x006B8C1C);  // 006B8C16 call [0x009222E4]
    Push(c, 0x83B43Cu);  // 006B8C1C push 0x83B43C
    Push(c, 0x83C35Cu);  // 006B8C21 push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x006B8C2C);  // 006B8C26 call [0x009222E4]
    Push(c, 0x45FA0000u);  // 006B8C2C push 0x45FA0000
    Push(c, 0x44160000u);  // 006B8C31 push 0x44160000
    CallAt(c, R32(0x922A08u), 0x006B8C3C);  // 006B8C36 call [0x00922A08]
    Push(c, 0x3EF8D4FEu);  // 006B8C3C push 0x3EF8D4FE
    Push(c, 0x3F028F5Cu);  // 006B8C41 push 0x3F028F5C
    Push(c, 0x3F039581u);  // 006B8C46 push 0x3F039581
    CallAt(c, R32(0x922A10u), 0x006B8C51);  // 006B8C4B call [0x00922A10]
    c.eax = R32(0x921FA8u);  // 006B8C51 mov eax, [0x00921FA8]
    Push(c, c.eax);  // 006B8C56 push eax
    CallAt(c, R32(0x92250Cu), 0x006B8C5D);  // 006B8C57 call [0x0092250C]
    c.esp = c.esp + 0x28u;  // 006B8C5D add esp, 0x28
    Push(c, 0x82DDA8u);  // 006B8C60 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006B8C65 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B8C6E);  // 006B8C69 call 0x0011EB50
    Push(c, 0x8187A8u);  // 006B8C6E push 0x8187A8
    c.ecx = c.esp + 0x14u;  // 006B8C73 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0x0u);  // 006B8C77 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011EB50, 0x006B8C84);  // 006B8C7F call 0x0011EB50
    Push(c, 0x0u);  // 006B8C84 push 0x00
    Push(c, 0x0u);  // 006B8C86 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006B8C88 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B8C8C push ecx
    c.edx = c.esp + 0x1Cu;  // 006B8C8D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B8C91 push edx
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 006B8C92 mov byte ptr [esp+0x60], 0x01
    CallAt(c, R32(0x9221CCu), 0x006B8C9D);  // 006B8C97 call [0x009221CC]
    c.edi = c.eax;  // 006B8C9D mov edi, eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 006B8C9F or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006B8CA2 add esp, 0x10
    if (c.edi == c.esi) {  // 006B8CA7 jnz 0x006B8CAB
        c.edi = 0u;  // 006B8CA9 xor edi, edi
    }
    c.ecx = c.esp + 0x10u;  // 006B8CAB lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 006B8CAF mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x006B8CB9);  // 006B8CB4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006B8CB9 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 006B8CBD mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B8CC6);  // 006B8CC1 call 0x0011D640
    c.eax = c.esp + 0x30u;  // 006B8CC6 lea eax, [esp+0x30]
    Push(c, c.edi);  // 006B8CCA push edi
    Push(c, c.eax);  // 006B8CCB push eax
    CallAt(c, R32(0x922AB8u), 0x006B8CD2);  // 006B8CCC call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006B8CD2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B8CD4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B8CD7 mov eax, [eax+0x08]
    c.xmm[0] = X86Xmm{};  // 006B8CDA xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7F4E18u));  // 006B8CDD movss xmm1, dword ptr [0x007F4E18]
    c.esp = c.esp + 0x4u;  // 006B8CE5 add esp, 0x04
    c.edi = c.esp;  // 006B8CE8 mov edi, esp
    W8(c.edi, uint8_t(0x0u));  // 006B8CEA mov byte ptr [edi], 0x00
    W32(c.esp + 0x24u, c.esp);  // 006B8CED mov [esp+0x24], esp
    c.esp = c.esp - 0xCu;  // 006B8CF1 sub esp, 0x0C
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006B8CF4 movss [esp+0x34], xmm0
    c.ebx = R32(c.esp + 0x34u);  // 006B8CFA mov ebx, [esp+0x34]
    c.edi = c.esp;  // 006B8CFE mov edi, esp
    W32(c.edi, c.ebx);  // 006B8D00 mov [edi], ebx
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 006B8D02 movss [esp+0x38], xmm1
    c.ebx = R32(c.esp + 0x38u);  // 006B8D08 mov ebx, [esp+0x38]
    W32(c.edi + 0x4u, c.ebx);  // 006B8D0C mov [edi+0x04], ebx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006B8D0F movss [esp+0x3C], xmm0
    c.ebx = R32(c.esp + 0x3Cu);  // 006B8D15 mov ebx, [esp+0x3C]
    W32(c.edi + 0x8u, c.ebx);  // 006B8D19 mov [edi+0x08], ebx
    c.esp = c.esp - 0xCu;  // 006B8D1C sub esp, 0x0C
    c.edi = c.esp;  // 006B8D1F mov edi, esp
    W32(c.edi, c.ecx);  // 006B8D21 mov [edi], ecx
    W32(c.edi + 0x4u, c.edx);  // 006B8D23 mov [edi+0x04], edx
    W32(c.edi + 0x8u, c.eax);  // 006B8D26 mov [edi+0x08], eax
    CallAt(c, 0x006B0C20, 0x006B8D2E);  // 006B8D29 call 0x006B0C20
    Push(c, 0x3F800000u);  // 006B8D2E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006B8D38);  // 006B8D33 call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 006B8D38 add esp, 0x20
    Push(c, 0x81878Cu);  // 006B8D3B push 0x81878C
    c.ecx = c.esp + 0x18u;  // 006B8D40 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B8D49);  // 006B8D44 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006B8D49 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x968u);  // 006B8D4F mov eax, [ecx+0x968]
    Push(c, 0x0u);  // 006B8D55 push 0x00
    Push(c, 0x0u);  // 006B8D57 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006B8D59 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B8D5D push edx
    Push(c, c.eax);  // 006B8D5E push eax
    W32(c.esp + 0x60u, 0x2u);  // 006B8D5F mov dword ptr [esp+0x60], 0x02
    CallAt(c, R32(0x92220Cu), 0x006B8D6D);  // 006B8D67 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006B8D6D add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006B8D70 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 006B8D74 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B8D7D);  // 006B8D78 call 0x0011D640
    Push(c, 0x40A00000u);  // 006B8D7D push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006B8D87);  // 006B8D82 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006B8D87 add esp, 0x04
    Push(c, 0x83AB88u);  // 006B8D8A push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 006B8D8F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B8D98);  // 006B8D93 call 0x0011EB50
    c.eax = R32(0x921FA8u);  // 006B8D98 mov eax, [0x00921FA8]
    Push(c, c.eax);  // 006B8D9D push eax
    c.ecx = c.esp + 0x40u;  // 006B8D9E lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006B8DA2 push ecx
    W32(c.esp + 0x58u, 0x3u);  // 006B8DA3 mov dword ptr [esp+0x58], 0x03
    CallAt(c, R32(0x922B20u), 0x006B8DB1);  // 006B8DAB call [0x00922B20]
    c.edx = R32(c.eax);  // 006B8DB1 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006B8DB3 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 006B8DB6 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 006B8DBA mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 006B8DBD movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.ecx);  // 006B8DC3 mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 006B8DC7 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x7E5BF0u);  // 006B8DCD subss xmm1, [0x007E5BF0]
    W32(c.esp + 0x34u, c.edx);  // 006B8DD5 mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006B8DD9 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 006B8DDF addss xmm0, [0x0083EB3C]
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 006B8DE7 movss [esp+0x38], xmm2
    Push(c, 0x0u);  // 006B8DED push 0x00
    c.eax = c.esp + 0x3Cu;  // 006B8DEF lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006B8DF3 push eax
    c.ecx = c.esp + 0x24u;  // 006B8DF4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006B8DF8 push ecx
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 006B8DF9 movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006B8DFF movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222F0u), 0x006B8E0B);  // 006B8E05 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006B8E0B add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B8E0E lea ecx, [esp+0x14]
    c.edi = c.eax;  // 006B8E12 mov edi, eax
    W32(c.esp + 0x50u, c.esi);  // 006B8E14 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B8E1D);  // 006B8E18 call 0x0011D640
    Push(c, 0x83AB88u);  // 006B8E1D push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 006B8E22 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B8E2B);  // 006B8E26 call 0x0011EB50
    c.edx = R32(0x921FA8u);  // 006B8E2B mov edx, [0x00921FA8]
    Push(c, c.edx);  // 006B8E31 push edx
    c.eax = c.esp + 0x40u;  // 006B8E32 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006B8E36 push eax
    W32(c.esp + 0x58u, 0x4u);  // 006B8E37 mov dword ptr [esp+0x58], 0x04
    CallAt(c, R32(0x922B20u), 0x006B8E45);  // 006B8E3F call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B8E45 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B8E47 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B8E4A mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 006B8E4D mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 006B8E51 movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 006B8E57 mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 006B8E5B movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x7E5BF0u));  // 006B8E61 addss xmm1, [0x007E5BF0]
    Push(c, 0x0u);  // 006B8E69 push 0x00
    c.ecx = c.esp + 0x3Cu;  // 006B8E6B lea ecx, [esp+0x3C]
    W32(c.esp + 0x38u, c.eax);  // 006B8E6F mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006B8E73 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 006B8E79 addss xmm0, [0x0083EB3C]
    Push(c, c.ecx);  // 006B8E81 push ecx
    c.edx = c.esp + 0x24u;  // 006B8E82 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B8E86 push edx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 006B8E87 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 006B8E8D movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006B8E93 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222F0u), 0x006B8E9F);  // 006B8E99 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006B8E9F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B8EA2 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006B8EA6 mov ebp, eax
    W32(c.esp + 0x50u, c.esi);  // 006B8EA8 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B8EB1);  // 006B8EAC call 0x0011D640
    Push(c, 0x818780u);  // 006B8EB1 push 0x818780
    c.ecx = c.esp + 0x18u;  // 006B8EB6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B8EBF);  // 006B8EBA call 0x0011EB50
    Push(c, 0x0u);  // 006B8EBF push 0x00
    Push(c, 0x25635B90u);  // 006B8EC1 push 0x25635B90
    c.eax = c.esp + 0x1Cu;  // 006B8EC6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006B8ECA push eax
    Push(c, c.edi);  // 006B8ECB push edi
    W32(c.esp + 0x60u, 0x5u);  // 006B8ECC mov dword ptr [esp+0x60], 0x05
    CallAt(c, R32(0x9221E8u), 0x006B8EDA);  // 006B8ED4 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 006B8EDA add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006B8EDD lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 006B8EE1 mov [esp+0x1C], eax
    W32(c.esp + 0x50u, c.esi);  // 006B8EE5 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B8EEE);  // 006B8EE9 call 0x0011D640
    c.eax = 0x25635B90u;  // 006B8EEE mov eax, 0x25635B90
    Push(c, c.eax);  // 006B8EF3 push eax
    Push(c, c.ecx);  // 006B8EF4 push ecx
    c.eax = c.esp;  // 006B8EF5 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B8EF7 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 006B8EFB mov [eax], edi
    CallAt(c, 0x0011E570, 0x006B8F02);  // 006B8EFD call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006B8F02 add esp, 0x08
    Push(c, 0x818774u);  // 006B8F05 push 0x818774
    c.ecx = c.esp + 0x18u;  // 006B8F0A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B8F13);  // 006B8F0E call 0x0011EB50
    Push(c, 0x0u);  // 006B8F13 push 0x00
    Push(c, 0x25635B90u);  // 006B8F15 push 0x25635B90
    c.ecx = c.esp + 0x1Cu;  // 006B8F1A lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, 0x6u);  // 006B8F1E mov dword ptr [esp+0x58], 0x06
    Push(c, c.ecx);  // 006B8F26 push ecx
    Push(c, c.ebp);  // 006B8F27 push ebp
    CallAt(c, R32(0x9221E8u), 0x006B8F2E);  // 006B8F28 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 006B8F2E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006B8F31 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 006B8F35 mov [esp+0x20], eax
    W32(c.esp + 0x50u, c.esi);  // 006B8F39 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B8F42);  // 006B8F3D call 0x0011D640
    c.eax = 0x25635B90u;  // 006B8F42 mov eax, 0x25635B90
    Push(c, c.eax);  // 006B8F47 push eax
    Push(c, c.ecx);  // 006B8F48 push ecx
    c.eax = c.esp;  // 006B8F49 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B8F4B mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 006B8F4F mov [eax], ebp
    CallAt(c, 0x0011E570, 0x006B8F56);  // 006B8F51 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006B8F56 add esp, 0x08
    Push(c, 0x818768u);  // 006B8F59 push 0x818768
    c.ecx = c.esp + 0x18u;  // 006B8F5E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B8F67);  // 006B8F62 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 006B8F67 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x50u, 0x7u);  // 006B8F6D mov dword ptr [esp+0x50], 0x07
    if (ua != 0) {  // 006B8F75 jz 0x006B8F7C
        c.eax = c.eax + 0x6u;  // 006B8F77 add eax, 0x06
        goto loc_006B8F7E;  // 006B8F7A jmp 0x006B8F7E
    }
    c.eax = 0u;  // 006B8F7C xor eax, eax
loc_006B8F7E:
    Push(c, 0x1u);  // 006B8F7E push 0x01
    Push(c, 0x0u);  // 006B8F80 push 0x00
    Push(c, 0x0u);  // 006B8F82 push 0x00
    Push(c, 0x1B79B3D7u);  // 006B8F84 push 0x1B79B3D7
    Push(c, c.eax);  // 006B8F89 push eax
    CallAt(c, R32(0x922A30u), 0x006B8F90);  // 006B8F8A call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 006B8F90 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B8F93 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 006B8F97 mov [esp+0x10], eax
    W32(c.esp + 0x50u, c.esi);  // 006B8F9B mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B8FA4);  // 006B8F9F call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B8FA4 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B8FAB jz 0x006B8FB2
        c.ecx = c.eax + 0x4u;  // 006B8FAD lea ecx, [eax+0x04]
        goto loc_006B8FB4;  // 006B8FB0 jmp 0x006B8FB4
    }
    c.ecx = 0u;  // 006B8FB2 xor ecx, ecx
loc_006B8FB4:
    c.edx = R32(c.ecx);  // 006B8FB4 mov edx, [ecx]
    c.eax = 0x1B79B3D7u;  // 006B8FB6 mov eax, 0x1B79B3D7
    Push(c, c.eax);  // 006B8FBB push eax
    Push(c, c.ecx);  // 006B8FBC push ecx
    c.eax = c.esp;  // 006B8FBD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B8FBF mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 006B8FC3 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006B8FCA);  // 006B8FC5 call 0x0011E570
    c.eax = R32(0x921F94u);  // 006B8FCA mov eax, [0x00921F94]
    c.eax = c.eax + 0x2E0u;  // 006B8FCF add eax, 0x2E0
    Push(c, 0x40000000u);  // 006B8FD4 push 0x40000000
    Push(c, c.eax);  // 006B8FD9 push eax
    CallAt(c, R32(0x92290Cu), 0x006B8FE0);  // 006B8FDA call [0x0092290C]
    c.eax = R32(0x921F94u);  // 006B8FE0 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x2E0u);  // 006B8FE5 mov ecx, [eax+0x2E0]
    Push(c, 0x0u);  // 006B8FEB push 0x00
    Push(c, c.ecx);  // 006B8FED push ecx
    CallAt(c, R32(0x922A78u), 0x006B8FF4);  // 006B8FEE call [0x00922A78]
    c.eax = R32(0x921F94u);  // 006B8FF4 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006B8FF9 add esp, 0x18
    if (c.eax != 0) {  // 006B8FFE jz 0x006B9005
        c.eax = c.eax + 0x4u;  // 006B9000 add eax, 0x04
        goto loc_006B9007;  // 006B9003 jmp 0x006B9007
    }
    c.eax = 0u;  // 006B9005 xor eax, eax
loc_006B9007:
    c.ebx = R32(c.eax);  // 006B9007 mov ebx, [eax]
    Push(c, 0xCu);  // 006B9009 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B9011);  // 006B900B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B9011 add esp, 0x04
    if (c.eax != 0) {  // 006B9016 jz 0x006B902A
        W32(c.eax, 0x7F5BA0u);  // 006B9018 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B6F50u);  // 006B901E mov dword ptr [eax+0x04], 0x6B6F50
        W32(c.eax + 0x8u, c.ebx);  // 006B9025 mov [eax+0x08], ebx
        goto loc_006B902C;  // 006B9028 jmp 0x006B902C
    }
    c.eax = 0u;  // 006B902A xor eax, eax
loc_006B902C:
    Push(c, 0x0u);  // 006B902C push 0x00
    Push(c, c.eax);  // 006B902E push eax
    Push(c, c.ebx);  // 006B902F push ebx
    Push(c, 0x0u);  // 006B9030 push 0x00
    Push(c, 0x0u);  // 006B9032 push 0x00
    Push(c, 0x0u);  // 006B9034 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B903C);  // 006B9036 call [0x0092216C]
    c.edx = R32(c.esp + 0x28u);  // 006B903C mov edx, [esp+0x28]
    Push(c, 0x0u);  // 006B9040 push 0x00
    Push(c, 0xC4CC371Fu);  // 006B9042 push 0xC4CC371F
    Push(c, c.edx);  // 006B9047 push edx
    CallAt(c, R32(0x922A34u), 0x006B904E);  // 006B9048 call [0x00922A34]
    c.eax = R32(c.esp + 0x40u);  // 006B904E mov eax, [esp+0x40]
    Push(c, c.eax);  // 006B9052 push eax
    CallAt(c, R32(0x9221ECu), 0x006B9059);  // 006B9053 call [0x009221EC]
    c.ecx = R32(c.esp + 0x48u);  // 006B9059 mov ecx, [esp+0x48]
    Push(c, c.ecx);  // 006B905D push ecx
    CallAt(c, R32(0x9221ECu), 0x006B9064);  // 006B905E call [0x009221EC]
    c.esp = c.esp + 0x2Cu;  // 006B9064 add esp, 0x2C
    Push(c, 0x831F70u);  // 006B9067 push 0x831F70
    c.ecx = c.esp + 0x1Cu;  // 006B906C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006B9075);  // 006B9070 call 0x0011EB50
    c.eax = R32(0x921FA8u);  // 006B9075 mov eax, [0x00921FA8]
    Push(c, 0x41200000u);  // 006B907A push 0x41200000
    c.edx = c.esp + 0x1Cu;  // 006B907F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B9083 push edx
    Push(c, c.eax);  // 006B9084 push eax
    W32(c.esp + 0x5Cu, 0x8u);  // 006B9085 mov dword ptr [esp+0x5C], 0x08
    CallAt(c, R32(0x922624u), 0x006B9093);  // 006B908D call [0x00922624]
    c.esp = c.esp + 0xCu;  // 006B9093 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 006B9096 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.esi);  // 006B909A mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006B90A3);  // 006B909E call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B90A3 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B90AA jz 0x006B90B1
        c.ecx = c.eax + 0x4u;  // 006B90AC lea ecx, [eax+0x04]
        goto loc_006B90B3;  // 006B90AF jmp 0x006B90B3
    }
    c.ecx = 0u;  // 006B90B1 xor ecx, ecx
loc_006B90B3:
    c.eax = 0xC4CC371Fu;  // 006B90B3 mov eax, 0xC4CC371F
    Push(c, c.eax);  // 006B90B8 push eax
    Push(c, c.ecx);  // 006B90B9 push ecx
    c.ecx = R32(c.ecx);  // 006B90BA mov ecx, [ecx]
    c.eax = c.esp;  // 006B90BC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B90BE mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006B90C2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006B90C9);  // 006B90C4 call 0x0011E570
    Push(c, c.edi);  // 006B90C9 push edi
    CallAt(c, R32(0x922540u), 0x006B90D0);  // 006B90CA call [0x00922540]
    Push(c, c.ebp);  // 006B90D0 push ebp
    CallAt(c, R32(0x922540u), 0x006B90D7);  // 006B90D1 call [0x00922540]
    c.ecx = R32(c.esp + 0x58u);  // 006B90D7 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x10u;  // 006B90DB add esp, 0x10
    c.edi = Pop(c);  // 006B90DE pop edi
    c.esi = Pop(c);  // 006B90DF pop esi
    c.ebp = Pop(c);  // 006B90E0 pop ebp
    W32(c.fs_base, c.ecx);  // 006B90E1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B90E8 pop ebx
    c.esp = c.esp + 0x44u;  // 006B90E9 add esp, 0x44
    return Ret(c);  // 006B90EC ret
}

// BroLvl_omaha_beach_Building2Squad_WaitTillLoop_6B9700 (006B9700): the texts trigger_building_2, done, building_4_squad_done, building_4_squad_1, building_4_squad_2, SQD_SMI_CHA_02_NiceShotMa, OMA_E07L04r_SMI_Morekraut, building_3_panzer_dude, finished spawning, SQD_HAW_SIT_12_Panzerschr, level_completed, end_road_squad; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release, BroLvl_omaha_beach_BunkerExplosions_2, DynArray_Resize4_PROLOGUE, BroLvl_omaheach_Call2FE3B0ByName, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO, Scr_Wait, ScrWait_NotifyName, Scr_AddThreadImport; the script interface's 0x9221C4, 0x9221A4, 0x9222BC, 0x922928, 0x92216C, 0x92222C, 0x92220C, 0x922520, 0x922230; a loop; an SEH frame
void BroLvl_omaha_beach_Building2Squad_WaitTillLoop_6B9700(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B9700 push 0xFFFFFFFF
    Push(c, 0x35E3BCu);  // 006B9702 push 0x35E3BC
    c.eax = R32(c.fs_base);  // 006B9707 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B970D push eax
    W32(c.fs_base, c.esp);  // 006B970E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 006B9715 sub esp, 0x1C
    Push(c, c.ebx);  // 006B9718 push ebx
    Push(c, c.ebp);  // 006B9719 push ebp
    Push(c, c.esi);  // 006B971A push esi
    Push(c, c.edi);  // 006B971B push edi
    Push(c, 0x81883Cu);  // 006B971C push 0x81883C
    c.ecx = c.esp + 0x14u;  // 006B9721 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B972A);  // 006B9725 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 006B972A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006B972F push eax
    Push(c, c.ecx);  // 006B9730 push ecx
    W32(c.esp + 0x24u, c.esp);  // 006B9731 mov [esp+0x24], esp
    c.esi = c.esp;  // 006B9735 mov esi, esp
    Push(c, 0x0u);  // 006B9737 push 0x00
    Push(c, 0x0u);  // 006B9739 push 0x00
    Push(c, 0x0u);  // 006B973B push 0x00
    c.eax = c.esp + 0x24u;  // 006B973D lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006B9741 push 0xD786B4C
    Push(c, c.eax);  // 006B9746 push eax
    W32(c.esp + 0x50u, 0x0u);  // 006B9747 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x006B9755);  // 006B974F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B9755 add esp, 0x14
    W32(c.esi, c.eax);  // 006B9758 mov [esi], eax
    CallAt(c, 0x0011E570, 0x006B975F);  // 006B975A call 0x0011E570
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006B975F or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 006B9762 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006B9765 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.ebx);  // 006B9769 mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x006B9772);  // 006B976D call 0x0011D640
    CallAt(c, 0x00697900, 0x006B9777);  // 006B9772 call 0x00697900
    c.eax = R32(0x921F94u);  // 006B9777 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B977E jz 0x006B9785
        c.eax = c.eax + 0x4u;  // 006B9780 add eax, 0x04
        goto loc_006B9787;  // 006B9783 jmp 0x006B9787
    }
    c.eax = 0u;  // 006B9785 xor eax, eax
loc_006B9787:
    c.eax = R32(c.eax);  // 006B9787 mov eax, [eax]
    Push(c, 0x1832C7FEu);  // 006B9789 push 0x1832C7FE
    Push(c, c.eax);  // 006B978E push eax
    CallAt(c, R32(0x9221A4u), 0x006B9795);  // 006B978F call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006B9795 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B979A add esp, 0x08
    if (c.eax != 0) {  // 006B979F jz 0x006B97A6
        c.eax = c.eax + 0x4u;  // 006B97A1 add eax, 0x04
        goto loc_006B97A8;  // 006B97A4 jmp 0x006B97A8
    }
    c.eax = 0u;  // 006B97A6 xor eax, eax
loc_006B97A8:
    c.eax = R32(c.eax);  // 006B97A8 mov eax, [eax]
    Push(c, 0x4C56F645u);  // 006B97AA push 0x4C56F645
    Push(c, c.eax);  // 006B97AF push eax
    CallAt(c, R32(0x9221A4u), 0x006B97B6);  // 006B97B0 call [0x009221A4]
    c.esi = R32(0x921F94u);  // 006B97B6 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA10u);  // 006B97BC mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 006B97C2 add esi, 0xA08
    c.ebp = 0x1u;  // 006B97C8 mov ebp, 0x01
    c.esp = c.esp + 0x8u;  // 006B97CD add esp, 0x08
    if (c.eax <= c.ebp) {  // 006B97D2 jnbe 0x006B97DF
        Push(c, 0x5u);  // 006B97D4 push 0x05
        Push(c, 0x2u);  // 006B97D6 push 0x02
        c.ecx = c.esi;  // 006B97D8 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006B97DF);  // 006B97DA call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006B97DF mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 006B97E1 add eax, 0x04
    W32(c.eax, c.ebp);  // 006B97E4 mov [eax], ebp
    c.eax = R32(0x921F94u);  // 006B97E6 mov eax, [0x00921F94]
    W32(c.eax + 0xA80u, R32(c.eax + 0xA80u) - 1u);  // 006B97EB dec [eax+0xA80]
    CallAt(c, 0x00697700, 0x006B97F6);  // 006B97F1 call 0x00697700
    Push(c, 0x83AE34u);  // 006B97F6 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 006B97FB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B9804);  // 006B97FF call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006B9804 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x850u);  // 006B980A mov eax, [ecx+0x850]
    c.edx = c.esp + 0x10u;  // 006B9810 lea edx, [esp+0x10]
    c.eax = c.eax + 0x2u;  // 006B9814 add eax, 0x02
    Push(c, c.edx);  // 006B9817 push edx
    Push(c, c.eax);  // 006B9818 push eax
    W32(c.esp + 0x3Cu, c.ebp);  // 006B9819 mov [esp+0x3C], ebp
    CallAt(c, R32(0x9222BCu), 0x006B9823);  // 006B981D call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006B9823 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006B9826 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.ebx);  // 006B982A mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x006B9833);  // 006B982E call 0x0011D640
    Push(c, 0xCu);  // 006B9833 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B983B);  // 006B9835 call [0x00922928]
    c.edi = R32(c.esp + 0x40u);  // 006B983B mov edi, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 006B983F add esp, 0x04
    if (c.eax != 0) {  // 006B9844 jz 0x006B9858
        W32(c.eax, 0x7F5BA0u);  // 006B9846 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6AA0C0u);  // 006B984C mov dword ptr [eax+0x04], 0x6AA0C0
        W32(c.eax + 0x8u, c.edi);  // 006B9853 mov [eax+0x08], edi
        goto loc_006B985A;  // 006B9856 jmp 0x006B985A
    }
    c.eax = 0u;  // 006B9858 xor eax, eax
loc_006B985A:
    Push(c, 0x0u);  // 006B985A push 0x00
    Push(c, c.eax);  // 006B985C push eax
    Push(c, c.edi);  // 006B985D push edi
    Push(c, 0x0u);  // 006B985E push 0x00
    Push(c, 0x0u);  // 006B9860 push 0x00
    Push(c, 0x0u);  // 006B9862 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B986A);  // 006B9864 call [0x0092216C]
    c.ecx = R32(0x921F94u);  // 006B986A mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0xA80u);  // 006B9870 mov eax, [ecx+0xA80]
    c.esp = c.esp + 0x18u;  // 006B9876 add esp, 0x18
    if (c.eax != 0x3u) goto loc_006B9A7B;  // 006B987C jnz 0x006B9A7B
    c.esi = c.ecx + 0x4u;  // 006B9882 lea esi, [ecx+0x04]
    Push(c, 0x818810u);  // 006B9885 push 0x818810
    c.ecx = c.esp + 0x20u;  // 006B988A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006B9893);  // 006B988E call 0x0011EB50
    c.edi = c.eax;  // 006B9893 mov edi, eax
    Push(c, 0x8187FCu);  // 006B9895 push 0x8187FC
    c.ecx = c.esp + 0x1Cu;  // 006B989A lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, 0x2u);  // 006B989E mov dword ptr [esp+0x38], 0x02
    CallAt(c, 0x0011EB50, 0x006B98AB);  // 006B98A6 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006B98AB mov ecx, [0x00921F94]
    LoadSS(c, 0, R32(0x83EB58u));  // 006B98B1 movss xmm0, dword ptr [0x0083EB58]
    c.ecx = c.ecx + 0x9B8u;  // 006B98B9 add ecx, 0x9B8
    Push(c, c.ecx);  // 006B98BF push ecx
    c.edx = c.esp + 0x40u;  // 006B98C0 lea edx, [esp+0x40]
    Push(c, c.edx);  // 006B98C4 push edx
    Push(c, c.edi);  // 006B98C5 push edi
    c.ecx = c.esp + 0x1Cu;  // 006B98C6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B98CA push ecx
    c.edx = c.esp + 0x24u;  // 006B98CB lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B98CF push edx
    Push(c, c.eax);  // 006B98D0 push eax
    Push(c, c.ecx);  // 006B98D1 push ecx
    c.ecx = R32(c.esi);  // 006B98D2 mov ecx, [esi]
    c.eax = c.esp;  // 006B98D4 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006B98D6 mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 006B98DA push 0x14C5A0
    Push(c, 0x0u);  // 006B98DF push 0x00
    Push(c, 0x0u);  // 006B98E1 push 0x00
    Push(c, 0x0u);  // 006B98E3 push 0x00
    Push(c, 0x0u);  // 006B98E5 push 0x00
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 006B98E7 mov byte ptr [esp+0x64], 0x03
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006B98EC movss [esp+0x6C], xmm0
    W32(c.esp + 0x40u, c.ebp);  // 006B98F2 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 006B98F6 mov [esp+0x44], ebp
    W32(c.eax, c.ecx);  // 006B98FA mov [eax], ecx
    CallAt(c, 0x00660320, 0x006B9901);  // 006B98FC call 0x00660320
    c.esp = c.esp + 0x30u;  // 006B9901 add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 006B9904 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 006B9908 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D640, 0x006B9912);  // 006B990D call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006B9912 lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.ebx);  // 006B9916 mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x006B991F);  // 006B991A call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B991F mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B9926 jz 0x006B992D
        c.edi = c.eax + 0x4u;  // 006B9928 lea edi, [eax+0x04]
        goto loc_006B992F;  // 006B992B jmp 0x006B992F
    }
    c.edi = 0u;  // 006B992D xor edi, edi
loc_006B992F:
    Push(c, 0x818810u);  // 006B992F push 0x818810
    c.ecx = c.esp + 0x14u;  // 006B9934 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B993D);  // 006B9938 call 0x0011EB50
    c.esi = c.eax;  // 006B993D mov esi, eax
    Push(c, 0x816118u);  // 006B993F push 0x816118
    c.ecx = c.esp + 0x18u;  // 006B9944 lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, 0x4u);  // 006B9948 mov dword ptr [esp+0x38], 0x04
    CallAt(c, 0x0011EB50, 0x006B9955);  // 006B9950 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006B9955 mov edx, [0x00921F94]
    LoadSS(c, 0, R32(0x83EB58u));  // 006B995B movss xmm0, dword ptr [0x0083EB58]
    c.edx = c.edx + 0xA5Cu;  // 006B9963 add edx, 0xA5C
    Push(c, c.edx);  // 006B9969 push edx
    c.ecx = c.esp + 0x40u;  // 006B996A lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006B996E push ecx
    Push(c, c.esi);  // 006B996F push esi
    c.edx = c.esp + 0x28u;  // 006B9970 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006B9974 push edx
    c.edx = R32(c.edi);  // 006B9975 mov edx, [edi]
    c.ecx = c.esp + 0x28u;  // 006B9977 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006B997B push ecx
    Push(c, c.eax);  // 006B997C push eax
    Push(c, c.ecx);  // 006B997D push ecx
    c.eax = c.esp;  // 006B997E mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006B9980 mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 006B9984 push 0x14C5A0
    Push(c, 0x0u);  // 006B9989 push 0x00
    Push(c, 0x0u);  // 006B998B push 0x00
    Push(c, 0x0u);  // 006B998D push 0x00
    Push(c, 0x0u);  // 006B998F push 0x00
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 006B9991 mov byte ptr [esp+0x64], 0x05
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006B9996 movss [esp+0x6C], xmm0
    W32(c.esp + 0x4Cu, c.ebp);  // 006B999C mov [esp+0x4C], ebp
    W32(c.esp + 0x48u, c.ebp);  // 006B99A0 mov [esp+0x48], ebp
    W32(c.eax, c.edx);  // 006B99A4 mov [eax], edx
    CallAt(c, 0x00660320, 0x006B99AB);  // 006B99A6 call 0x00660320
    c.esp = c.esp + 0x30u;  // 006B99AB add esp, 0x30
    c.ecx = c.esp + 0x14u;  // 006B99AE lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 006B99B2 mov byte ptr [esp+0x34], 0x04
    CallAt(c, 0x0011D640, 0x006B99BC);  // 006B99B7 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006B99BC lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.ebx);  // 006B99C0 mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x006B99C9);  // 006B99C4 call 0x0011D640
    Push(c, 0x2u);  // 006B99C9 push 0x02
    CallAt(c, R32(0x92222Cu), 0x006B99D1);  // 006B99CB call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 006B99D1 add esp, 0x04
    if (c.eax == c.ebp) {  // 006B99D6 jnz 0x006B9A19
        Push(c, 0x8187E0u);  // 006B99D8 push 0x8187E0
        c.ecx = c.esp + 0x40u;  // 006B99DD lea ecx, [esp+0x40]
        CallAt(c, 0x0011EB50, 0x006B99E6);  // 006B99E1 call 0x0011EB50
        c.eax = R32(0x921F94u);  // 006B99E6 mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0x968u);  // 006B99EB mov eax, [eax+0x968]
        Push(c, 0x0u);  // 006B99F1 push 0x00
        Push(c, 0x0u);  // 006B99F3 push 0x00
        c.ecx = c.esp + 0x44u;  // 006B99F5 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 006B99F9 push ecx
        Push(c, c.eax);  // 006B99FA push eax
        W32(c.esp + 0x44u, 0x6u);  // 006B99FB mov dword ptr [esp+0x44], 0x06
        CallAt(c, R32(0x92220Cu), 0x006B9A09);  // 006B9A03 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 006B9A09 add esp, 0x10
        c.ecx = c.esp + 0x3Cu;  // 006B9A0C lea ecx, [esp+0x3C]
        W32(c.esp + 0x34u, c.ebx);  // 006B9A10 mov [esp+0x34], ebx
        CallAt(c, 0x0011D640, 0x006B9A19);  // 006B9A14 call 0x0011D640
    }
    Push(c, 0x40000000u);  // 006B9A19 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006B9A23);  // 006B9A1E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006B9A23 add esp, 0x04
    Push(c, 0x816EA0u);  // 006B9A26 push 0x816EA0
    c.ecx = c.esp + 0x40u;  // 006B9A2B lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x006B9A34);  // 006B9A2F call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006B9A34 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006B9A3A mov eax, [edx+0x968]
    W32(c.esp + 0x34u, 0x7u);  // 006B9A40 mov dword ptr [esp+0x34], 0x07
loc_006B9A48:
    Push(c, 0x0u);  // 006B9A48 push 0x00
    Push(c, 0x0u);  // 006B9A4A push 0x00
    c.ecx = c.esp + 0x44u;  // 006B9A4C lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006B9A50 push ecx
    Push(c, c.eax);  // 006B9A51 push eax
    CallAt(c, R32(0x92220Cu), 0x006B9A58);  // 006B9A52 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006B9A58 add esp, 0x10
    c.ecx = c.esp + 0x3Cu;  // 006B9A5B lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.ebx);  // 006B9A5F mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x006B9A68);  // 006B9A63 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 006B9A68 mov ecx, [esp+0x2C]
    W32(c.fs_base, c.ecx);  // 006B9A6C mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 006B9A73 pop edi
    c.esi = Pop(c);  // 006B9A74 pop esi
    c.ebp = Pop(c);  // 006B9A75 pop ebp
    c.ebx = Pop(c);  // 006B9A76 pop ebx
    c.esp = c.esp + 0x28u;  // 006B9A77 add esp, 0x28
    return Ret(c);  // 006B9A7A ret
loc_006B9A7B:
    if (c.eax != 0x2u) goto loc_006B9B3C;  // 006B9A7E jnz 0x006B9B3C
    c.eax = R32(c.ecx + 0xA10u);  // 006B9A84 mov eax, [ecx+0xA10]
    ua = c.eax; ub = 0x2u;
    c.esi = c.ecx + 0xA08u;  // 006B9A8D lea esi, [ecx+0xA08]
    if (ua <= ub) {  // 006B9A93 jnbe 0x006B9AA6
        Push(c, 0x6u);  // 006B9A95 push 0x06
        Push(c, 0x3u);  // 006B9A97 push 0x03
        c.ecx = c.esi;  // 006B9A99 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006B9AA0);  // 006B9A9B call 0x0045CAD0
        c.ecx = R32(0x921F94u);  // 006B9AA0 mov ecx, [0x00921F94]
    }
    c.eax = R32(c.esi);  // 006B9AA6 mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 006B9AA8 mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 006B9AAB add eax, 0x08
    if (c.edx != 0) goto loc_006B9B3C;  // 006B9AB0 jnz 0x006B9B3C
    Push(c, 0x8178ACu);  // 006B9AB6 push 0x8178AC
    c.ecx = c.esp + 0x40u;  // 006B9ABB lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x006B9AC4);  // 006B9ABF call 0x0011EB50
    Push(c, 0x0u);  // 006B9AC4 push 0x00
    Push(c, 0x0u);  // 006B9AC6 push 0x00
    Push(c, 0x0u);  // 006B9AC8 push 0x00
    c.edx = c.esp + 0x48u;  // 006B9ACA lea edx, [esp+0x48]
    Push(c, 0xD786B4Cu);  // 006B9ACE push 0xD786B4C
    Push(c, c.edx);  // 006B9AD3 push edx
    W32(c.esp + 0x48u, 0x8u);  // 006B9AD4 mov dword ptr [esp+0x48], 0x08
    CallAt(c, R32(0x9221C4u), 0x006B9AE2);  // 006B9ADC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B9AE2 add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 006B9AE5 lea ecx, [esp+0x3C]
    c.esi = c.eax;  // 006B9AE9 mov esi, eax
    W32(c.esp + 0x34u, c.ebx);  // 006B9AEB mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x006B9AF4);  // 006B9AEF call 0x0011D640
    Push(c, 0x0u);  // 006B9AF4 push 0x00
    Push(c, c.esi);  // 006B9AF6 push esi
    CallAt(c, R32(0x922520u), 0x006B9AFD);  // 006B9AF7 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006B9AFD add esp, 0x08
    Push(c, 0x7F6000u);  // 006B9B00 push 0x7F6000
    Push(c, c.ecx);  // 006B9B05 push ecx
    c.ecx = c.esp;  // 006B9B06 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 006B9B08 mov [esp+0x44], esp
    W32(c.ecx, c.eax);  // 006B9B0C mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006B9B13);  // 006B9B0E call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006B9B13 add esp, 0x08
    Push(c, 0x8187C4u);  // 006B9B16 push 0x8187C4
    c.ecx = c.esp + 0x40u;  // 006B9B1B lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x006B9B24);  // 006B9B1F call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006B9B24 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006B9B29 mov eax, [eax+0x8A0]
    W32(c.esp + 0x34u, 0x9u);  // 006B9B2F mov dword ptr [esp+0x34], 0x09
    goto loc_006B9A48;  // 006B9B37 jmp 0x006B9A48
loc_006B9B3C:
    c.eax = R32(c.ecx + 0xA80u);  // 006B9B3C mov eax, [ecx+0xA80]
    if (c.eax != c.ebp) goto loc_006B9B8F;  // 006B9B44 jnz 0x006B9B8F
    Push(c, 0xCu);  // 006B9B46 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B9B4E);  // 006B9B48 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B9B4E add esp, 0x04
    if (c.eax != 0) {  // 006B9B53 jz 0x006B9B67
        W32(c.eax, 0x7F5BA0u);  // 006B9B55 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6AA170u);  // 006B9B5B mov dword ptr [eax+0x04], 0x6AA170
        W32(c.eax + 0x8u, c.edi);  // 006B9B62 mov [eax+0x08], edi
        goto loc_006B9B69;  // 006B9B65 jmp 0x006B9B69
    }
    c.eax = 0u;  // 006B9B67 xor eax, eax
loc_006B9B69:
    Push(c, 0x0u);  // 006B9B69 push 0x00
    Push(c, c.eax);  // 006B9B6B push eax
    Push(c, c.edi);  // 006B9B6C push edi
    Push(c, 0x0u);  // 006B9B6D push 0x00
    Push(c, 0x0u);  // 006B9B6F push 0x00
    Push(c, 0x0u);  // 006B9B71 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B9B79);  // 006B9B73 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B9B79 add esp, 0x18
    c.ecx = R32(c.esp + 0x2Cu);  // 006B9B7C mov ecx, [esp+0x2C]
    W32(c.fs_base, c.ecx);  // 006B9B80 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 006B9B87 pop edi
    c.esi = Pop(c);  // 006B9B88 pop esi
    c.ebp = Pop(c);  // 006B9B89 pop ebp
    c.ebx = Pop(c);  // 006B9B8A pop ebx
    c.esp = c.esp + 0x28u;  // 006B9B8B add esp, 0x28
    return Ret(c);  // 006B9B8E ret
loc_006B9B8F:
    if (int32_t(c.eax) > 0) goto loc_006B9CDF;  // 006B9B91 jnle 0x006B9CDF
    c.ecx = R32(c.ecx + 0x4u);  // 006B9B97 mov ecx, [ecx+0x04]
    Push(c, 0xFB8308CAu);  // 006B9B9A push 0xFB8308CA
    Push(c, c.ecx);  // 006B9B9F push ecx
    CallAt(c, R32(0x9221A4u), 0x006B9BA6);  // 006B9BA0 call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006B9BA6 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B9BAB add esp, 0x08
    if (c.eax != 0) {  // 006B9BB0 jz 0x006B9BB7
        c.eax = c.eax + 0x4u;  // 006B9BB2 add eax, 0x04
        goto loc_006B9BB9;  // 006B9BB5 jmp 0x006B9BB9
    }
    c.eax = 0u;  // 006B9BB7 xor eax, eax
loc_006B9BB9:
    c.eax = R32(c.eax);  // 006B9BB9 mov eax, [eax]
    Push(c, 0x17B2C8E0u);  // 006B9BBB push 0x17B2C8E0
    Push(c, c.eax);  // 006B9BC0 push eax
    CallAt(c, R32(0x9221A4u), 0x006B9BC7);  // 006B9BC1 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 006B9BC7 add esp, 0x04
    c.eax = c.esp;  // 006B9BCA mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006B9BCC mov [esp+0x40], esp
    Push(c, 0x6B77E0u);  // 006B9BD0 push 0x6B77E0
    Push(c, 0x0u);  // 006B9BD5 push 0x00
    Push(c, 0x0u);  // 006B9BD7 push 0x00
    Push(c, 0x0u);  // 006B9BD9 push 0x00
    Push(c, 0x0u);  // 006B9BDB push 0x00
    W32(c.eax, c.edi);  // 006B9BDD mov [eax], edi
    CallAt(c, 0x0011A910, 0x006B9BE4);  // 006B9BDF call 0x0011A910
    Push(c, 0x40000000u);  // 006B9BE4 push 0x40000000
    CallAt(c, R32(0x922230u), 0x006B9BEF);  // 006B9BE9 call [0x00922230]
    FstpF(c, c.esp + 0x18u);  // 006B9BEF fstp [esp+0x18]
    c.esp = c.esp + 0x18u;  // 006B9BF3 add esp, 0x18
    CallAt(c, 0x0011E4F0, 0x006B9BFB);  // 006B9BF6 call 0x0011E4F0
    c.edi = R32(0x921F94u);  // 006B9BFB mov edi, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006B9C01 add esp, 0x04
    if (c.edi != 0) {  // 006B9C06 jz 0x006B9C0D
        c.edi = c.edi + 0x4u;  // 006B9C08 add edi, 0x04
        goto loc_006B9C0F;  // 006B9C0B jmp 0x006B9C0F
    }
    c.edi = 0u;  // 006B9C0D xor edi, edi
loc_006B9C0F:
    Push(c, 0x817770u);  // 006B9C0F push 0x817770
    c.ecx = c.esp + 0x28u;  // 006B9C14 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006B9C1D);  // 006B9C18 call 0x0011EB50
    c.esi = c.eax;  // 006B9C1D mov esi, eax
    c.ebx = 0xAu;  // 006B9C1F mov ebx, 0x0A
    Push(c, 0x8187B4u);  // 006B9C24 push 0x8187B4
    c.ecx = c.esp + 0x24u;  // 006B9C29 lea ecx, [esp+0x24]
    W32(c.esp + 0x38u, c.ebx);  // 006B9C2D mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x006B9C36);  // 006B9C31 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006B9C36 mov edx, [0x00921F94]
    LoadSS(c, 0, R32(0x83EB58u));  // 006B9C3C movss xmm0, dword ptr [0x0083EB58]
    c.edx = c.edx + 0x9B8u;  // 006B9C44 add edx, 0x9B8
    Push(c, c.edx);  // 006B9C4A push edx
    c.ecx = c.esp + 0x40u;  // 006B9C4B lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006B9C4F push ecx
    Push(c, c.esi);  // 006B9C50 push esi
    c.edx = c.esp + 0x28u;  // 006B9C51 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006B9C55 push edx
    c.edx = R32(c.edi);  // 006B9C56 mov edx, [edi]
    c.ecx = c.esp + 0x28u;  // 006B9C58 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006B9C5C push ecx
    Push(c, c.eax);  // 006B9C5D push eax
    Push(c, c.ecx);  // 006B9C5E push ecx
    c.eax = c.esp;  // 006B9C5F mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006B9C61 mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 006B9C65 push 0x14C5A0
    Push(c, 0x0u);  // 006B9C6A push 0x00
    Push(c, 0x0u);  // 006B9C6C push 0x00
    Push(c, 0x0u);  // 006B9C6E push 0x00
    Push(c, 0x0u);  // 006B9C70 push 0x00
    W8(c.esp + 0x64u, uint8_t(0xBu));  // 006B9C72 mov byte ptr [esp+0x64], 0x0B
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006B9C77 movss [esp+0x6C], xmm0
    W32(c.esp + 0x4Cu, 0x2u);  // 006B9C7D mov dword ptr [esp+0x4C], 0x02
    W32(c.esp + 0x48u, c.ebp);  // 006B9C85 mov [esp+0x48], ebp
    W32(c.eax, c.edx);  // 006B9C89 mov [eax], edx
    CallAt(c, 0x00660320, 0x006B9C90);  // 006B9C8B call 0x00660320
    c.esp = c.esp + 0x30u;  // 006B9C90 add esp, 0x30
    c.ecx = c.esp + 0x20u;  // 006B9C93 lea ecx, [esp+0x20]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006B9C97 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006B9CA0);  // 006B9C9B call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 006B9CA0 lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006B9CA4 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B9CB1);  // 006B9CAC call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B9CB1 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B9CB8 jz 0x006B9CBF
        c.eax = c.eax + 0x4u;  // 006B9CBA add eax, 0x04
        goto loc_006B9CC1;  // 006B9CBD jmp 0x006B9CC1
    }
    c.eax = 0u;  // 006B9CBF xor eax, eax
loc_006B9CC1:
    c.eax = R32(c.eax);  // 006B9CC1 mov eax, [eax]
    Push(c, 0xA06FB168u);  // 006B9CC3 push 0xA06FB168
    Push(c, c.eax);  // 006B9CC8 push eax
    CallAt(c, R32(0x9221A4u), 0x006B9CCF);  // 006B9CC9 call [0x009221A4]
    c.ecx = R32(0x921F94u);  // 006B9CCF mov ecx, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B9CD5 add esp, 0x08
    W8(c.ecx + 0x974u, uint8_t(0x1u));  // 006B9CD8 mov byte ptr [ecx+0x974], 0x01
loc_006B9CDF:
    c.ecx = R32(c.esp + 0x2Cu);  // 006B9CDF mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 006B9CE3 pop edi
    c.esi = Pop(c);  // 006B9CE4 pop esi
    c.ebp = Pop(c);  // 006B9CE5 pop ebp
    W32(c.fs_base, c.ecx);  // 006B9CE6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B9CED pop ebx
    c.esp = c.esp + 0x28u;  // 006B9CEE add esp, 0x28
    return Ret(c);  // 006B9CF1 ret
}

// BroLvl_omaha_beach_TrenchGuys_WaitTillLoop_6BC950 (006BC950): the texts trigger_trench_guys, restart flak guys, depot_drones_1, depot_drones_0, event1_drones, 33s@restart flak guys, tower_1_mg_guy, tower_2_mg_guy, finished spawning, SQD_HAW_SIT_10_Mg42, node_chain_trench, SQD_BLO_MVT_04_LetsGo; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release, Scr_HashName, Scr_StartThread_ent_str_PROLOGUE, Scr_GetArgStrings, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, ScrWait_NotifyName, Scr_Wait, Scr_WaitFrames, BroLvl_omaheach_SetGoalNodeByTargetname, Scr_Free; the script interface's 0x9221C4, 0x9221A4, 0x922928, 0x92216C, 0x922520, 0x922B94, 0x922C8C, 0x922D14, 0x922D24, 0x922210, 0x92220C; a loop; an SEH frame
void BroLvl_omaha_beach_TrenchGuys_WaitTillLoop_6BC950(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006BC950 push 0xFFFFFFFF
    Push(c, 0x35E6BDu);  // 006BC952 push 0x35E6BD
    c.eax = R32(c.fs_base);  // 006BC957 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006BC95D push eax
    W32(c.fs_base, c.esp);  // 006BC95E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006BC965 sub esp, 0x24
    Push(c, c.ebx);  // 006BC968 push ebx
    Push(c, c.ebp);  // 006BC969 push ebp
    Push(c, c.esi);  // 006BC96A push esi
    Push(c, c.edi);  // 006BC96B push edi
    Push(c, 0x818A94u);  // 006BC96C push 0x818A94
    c.ecx = c.esp + 0x18u;  // 006BC971 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006BC97A);  // 006BC975 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 006BC97A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006BC97F push eax
    Push(c, c.ecx);  // 006BC980 push ecx
    c.edi = 0u;  // 006BC981 xor edi, edi
    W32(c.esp + 0x28u, c.esp);  // 006BC983 mov [esp+0x28], esp
    c.esi = c.esp;  // 006BC987 mov esi, esp
    Push(c, c.edi);  // 006BC989 push edi
    Push(c, c.edi);  // 006BC98A push edi
    Push(c, c.edi);  // 006BC98B push edi
    c.eax = c.esp + 0x28u;  // 006BC98C lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 006BC990 push 0xD786B4C
    Push(c, c.eax);  // 006BC995 push eax
    W32(c.esp + 0x58u, c.edi);  // 006BC996 mov [esp+0x58], edi
    CallAt(c, R32(0x9221C4u), 0x006BC9A0);  // 006BC99A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006BC9A0 add esp, 0x14
    W32(c.esi, c.eax);  // 006BC9A3 mov [esi], eax
    CallAt(c, 0x0011E570, 0x006BC9AA);  // 006BC9A5 call 0x0011E570
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006BC9AA or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 006BC9AD add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006BC9B0 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 006BC9B4 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x006BC9BD);  // 006BC9B8 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006BC9BD mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006BC9C4 jz 0x006BC9CB
        c.esi = c.eax + 0x4u;  // 006BC9C6 lea esi, [eax+0x04]
        goto loc_006BC9CD;  // 006BC9C9 jmp 0x006BC9CD
    }
    c.esi = 0u;  // 006BC9CB xor esi, esi
loc_006BC9CD:
    c.ecx = c.esp + 0x20u;  // 006BC9CD lea ecx, [esp+0x20]
    Push(c, 0x818A80u);  // 006BC9D1 push 0x818A80
    Push(c, c.ecx);  // 006BC9D6 push ecx
    CallAt(c, 0x0011D890, 0x006BC9DC);  // 006BC9D7 call 0x0011D890
    c.eax = R32(c.eax);  // 006BC9DC mov eax, [eax]
    c.ecx = R32(c.esi);  // 006BC9DE mov ecx, [esi]
    Push(c, c.eax);  // 006BC9E0 push eax
    Push(c, c.ecx);  // 006BC9E1 push ecx
    CallAt(c, R32(0x9221A4u), 0x006BC9E8);  // 006BC9E2 call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006BC9E8 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006BC9ED add esp, 0x10
    if (c.eax != c.edi) {  // 006BC9F2 jz 0x006BC9F9
        c.esi = c.eax + 0x4u;  // 006BC9F4 lea esi, [eax+0x04]
        goto loc_006BC9FB;  // 006BC9F7 jmp 0x006BC9FB
    }
    c.esi = 0u;  // 006BC9F9 xor esi, esi
loc_006BC9FB:
    Push(c, 0x818750u);  // 006BC9FB push 0x818750
    c.ecx = c.esp + 0x18u;  // 006BCA00 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006BCA09);  // 006BCA04 call 0x0011EB50
    c.edx = R32(c.esi);  // 006BCA09 mov edx, [esi]
    Push(c, c.eax);  // 006BCA0B push eax
    Push(c, c.ecx);  // 006BCA0C push ecx
    c.eax = c.esp;  // 006BCA0D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006BCA0F mov [esp+0x28], esp
    Push(c, 0x135ED0u);  // 006BCA13 push 0x135ED0
    Push(c, c.edi);  // 006BCA18 push edi
    Push(c, c.edi);  // 006BCA19 push edi
    Push(c, c.edi);  // 006BCA1A push edi
    Push(c, c.edi);  // 006BCA1B push edi
    W32(c.esp + 0x58u, 0x1u);  // 006BCA1C mov dword ptr [esp+0x58], 0x01
    W32(c.eax, c.edx);  // 006BCA24 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006BCA2B);  // 006BCA26 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006BCA2B add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 006BCA2E lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 006BCA32 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x006BCA3B);  // 006BCA36 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006BCA3B mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006BCA42 jz 0x006BCA49
        c.esi = c.eax + 0x4u;  // 006BCA44 lea esi, [eax+0x04]
        goto loc_006BCA4B;  // 006BCA47 jmp 0x006BCA4B
    }
    c.esi = 0u;  // 006BCA49 xor esi, esi
loc_006BCA4B:
    Push(c, 0x818740u);  // 006BCA4B push 0x818740
    c.ecx = c.esp + 0x18u;  // 006BCA50 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006BCA59);  // 006BCA54 call 0x0011EB50
    Push(c, c.eax);  // 006BCA59 push eax
    Push(c, c.ecx);  // 006BCA5A push ecx
    c.ecx = R32(c.esi);  // 006BCA5B mov ecx, [esi]
    c.eax = c.esp;  // 006BCA5D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006BCA5F mov [esp+0x28], esp
    Push(c, 0x135ED0u);  // 006BCA63 push 0x135ED0
    Push(c, c.edi);  // 006BCA68 push edi
    Push(c, c.edi);  // 006BCA69 push edi
    Push(c, c.edi);  // 006BCA6A push edi
    Push(c, c.edi);  // 006BCA6B push edi
    W32(c.esp + 0x58u, 0x2u);  // 006BCA6C mov dword ptr [esp+0x58], 0x02
    W32(c.eax, c.ecx);  // 006BCA74 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006BCA7B);  // 006BCA76 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006BCA7B add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 006BCA7E lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 006BCA82 mov [esp+0x3C], ebp
    CallAt(c, 0x0011D640, 0x006BCA8B);  // 006BCA86 call 0x0011D640
    W32(c.esp + 0x28u, c.edi);  // 006BCA8B mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 006BCA8F mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 006BCA93 mov [esp+0x30], edi
    c.ebx = 0x3u;  // 006BCA97 mov ebx, 0x03
    Push(c, 0x818740u);  // 006BCA9C push 0x818740
    c.ecx = c.esp + 0x18u;  // 006BCAA1 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.ebx);  // 006BCAA5 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x006BCAAE);  // 006BCAA9 call 0x0011EB50
    Push(c, c.edi);  // 006BCAAE push edi
    c.edx = c.esp + 0x2Cu;  // 006BCAAF lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006BCAB3 push edx
    c.eax = 0xD786B4Cu;  // 006BCAB4 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006BCAB9 push eax
    c.eax = c.esp + 0x20u;  // 006BCABA lea eax, [esp+0x20]
    Push(c, c.eax);  // 006BCABE push eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 006BCABF mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011F5D0, 0x006BCAC9);  // 006BCAC4 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006BCAC9 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006BCACC lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006BCAD0 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006BCAD9);  // 006BCAD4 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006BCAD9 mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006BCAE0 jz 0x006BCAE7
        c.esi = c.eax + 0x4u;  // 006BCAE2 lea esi, [eax+0x04]
        goto loc_006BCAE9;  // 006BCAE5 jmp 0x006BCAE9
    }
    c.esi = 0u;  // 006BCAE7 xor esi, esi
loc_006BCAE9:
    Push(c, 0x7F6644u);  // 006BCAE9 push 0x7F6644
    c.ecx = c.esp + 0x24u;  // 006BCAEE lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006BCAF7);  // 006BCAF2 call 0x0011EB50
    LoadSS(c, 0, R32(0x818A7Cu));  // 006BCAF7 movss xmm0, dword ptr [0x00818A7C]
    c.ecx = c.esp + 0x13u;  // 006BCAFF lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 006BCB03 push ecx
    c.edx = c.esp + 0x18u;  // 006BCB04 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006BCB08 push edx
    c.ecx = c.esp + 0x20u;  // 006BCB09 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006BCB0D push ecx
    c.edx = c.esp + 0x28u;  // 006BCB0E lea edx, [esp+0x28]
    Push(c, c.edx);  // 006BCB12 push edx
    Push(c, c.eax);  // 006BCB13 push eax
    c.eax = c.esp + 0x3Cu;  // 006BCB14 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006BCB18 push eax
    Push(c, c.ecx);  // 006BCB19 push ecx
    c.ecx = R32(c.esi);  // 006BCB1A mov ecx, [esi]
    c.eax = c.esp;  // 006BCB1C mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006BCB1E mov [esp+0x40], esp
    Push(c, 0x173710u);  // 006BCB22 push 0x173710
    Push(c, c.edi);  // 006BCB27 push edi
    Push(c, c.edi);  // 006BCB28 push edi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006BCB29 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83F0E8u));  // 006BCB2F movss xmm0, dword ptr [0x0083F0E8]
    Push(c, c.edi);  // 006BCB37 push edi
    Push(c, c.edi);  // 006BCB38 push edi
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 006BCB39 mov byte ptr [esp+0x6C], 0x05
    W8(c.esp + 0x43u, uint8_t(0x1u));  // 006BCB3E mov byte ptr [esp+0x43], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006BCB43 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.edi);  // 006BCB49 mov [esp+0x4C], edi
    W32(c.eax, c.ecx);  // 006BCB4D mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006BCB54);  // 006BCB4F call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 006BCB54 add esp, 0x30
    c.ecx = c.esp + 0x20u;  // 006BCB57 lea ecx, [esp+0x20]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006BCB5B mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006BCB64);  // 006BCB5F call 0x0011D640
    Push(c, 0xCu);  // 006BCB64 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BCB6C);  // 006BCB66 call [0x00922928]
    c.esi = R32(c.esp + 0x48u);  // 006BCB6C mov esi, [esp+0x48]
    c.esp = c.esp + 0x4u;  // 006BCB70 add esp, 0x04
    if (c.eax != c.edi) {  // 006BCB75 jz 0x006BCB89
        W32(c.eax, 0x7F5BA0u);  // 006BCB77 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6BB9F0u);  // 006BCB7D mov dword ptr [eax+0x04], 0x6BB9F0
        W32(c.eax + 0x8u, c.esi);  // 006BCB84 mov [eax+0x08], esi
        goto loc_006BCB8B;  // 006BCB87 jmp 0x006BCB8B
    }
    c.eax = 0u;  // 006BCB89 xor eax, eax
loc_006BCB8B:
    Push(c, c.edi);  // 006BCB8B push edi
    Push(c, c.eax);  // 006BCB8C push eax
    Push(c, c.esi);  // 006BCB8D push esi
    Push(c, c.edi);  // 006BCB8E push edi
    Push(c, c.edi);  // 006BCB8F push edi
    Push(c, c.edi);  // 006BCB90 push edi
    CallAt(c, R32(0x92216Cu), 0x006BCB97);  // 006BCB91 call [0x0092216C]
    Push(c, 0xCu);  // 006BCB97 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BCB9F);  // 006BCB99 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006BCB9F add esp, 0x1C
    if (c.eax != c.edi) {  // 006BCBA4 jz 0x006BCBB8
        W32(c.eax, 0x7F5BA0u);  // 006BCBA6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6AEAC0u);  // 006BCBAC mov dword ptr [eax+0x04], 0x6AEAC0
        W32(c.eax + 0x8u, c.esi);  // 006BCBB3 mov [eax+0x08], esi
        goto loc_006BCBBA;  // 006BCBB6 jmp 0x006BCBBA
    }
    c.eax = 0u;  // 006BCBB8 xor eax, eax
loc_006BCBBA:
    Push(c, c.edi);  // 006BCBBA push edi
    Push(c, c.eax);  // 006BCBBB push eax
    Push(c, c.esi);  // 006BCBBC push esi
    Push(c, c.edi);  // 006BCBBD push edi
    Push(c, c.edi);  // 006BCBBE push edi
    Push(c, c.edi);  // 006BCBBF push edi
    CallAt(c, R32(0x92216Cu), 0x006BCBC6);  // 006BCBC0 call [0x0092216C]
    Push(c, 0xCu);  // 006BCBC6 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BCBCE);  // 006BCBC8 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006BCBCE add esp, 0x1C
    if (c.eax != c.edi) {  // 006BCBD3 jz 0x006BCBE7
        W32(c.eax, 0x7F5BA0u);  // 006BCBD5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A9660u);  // 006BCBDB mov dword ptr [eax+0x04], 0x6A9660
        W32(c.eax + 0x8u, c.esi);  // 006BCBE2 mov [eax+0x08], esi
        goto loc_006BCBE9;  // 006BCBE5 jmp 0x006BCBE9
    }
    c.eax = 0u;  // 006BCBE7 xor eax, eax
loc_006BCBE9:
    Push(c, c.edi);  // 006BCBE9 push edi
    Push(c, c.eax);  // 006BCBEA push eax
    Push(c, c.esi);  // 006BCBEB push esi
    Push(c, c.edi);  // 006BCBEC push edi
    Push(c, c.edi);  // 006BCBED push edi
    Push(c, c.edi);  // 006BCBEE push edi
    CallAt(c, R32(0x92216Cu), 0x006BCBF5);  // 006BCBEF call [0x0092216C]
    Push(c, 0xCu);  // 006BCBF5 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BCBFD);  // 006BCBF7 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006BCBFD add esp, 0x1C
    if (c.eax != c.edi) {  // 006BCC02 jz 0x006BCC16
        W32(c.eax, 0x7F5BA0u);  // 006BCC04 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6AE3C0u);  // 006BCC0A mov dword ptr [eax+0x04], 0x6AE3C0
        W32(c.eax + 0x8u, c.esi);  // 006BCC11 mov [eax+0x08], esi
        goto loc_006BCC18;  // 006BCC14 jmp 0x006BCC18
    }
    c.eax = 0u;  // 006BCC16 xor eax, eax
loc_006BCC18:
    Push(c, c.edi);  // 006BCC18 push edi
    Push(c, c.eax);  // 006BCC19 push eax
    Push(c, c.esi);  // 006BCC1A push esi
    Push(c, c.edi);  // 006BCC1B push edi
    Push(c, c.edi);  // 006BCC1C push edi
    Push(c, c.edi);  // 006BCC1D push edi
    CallAt(c, R32(0x92216Cu), 0x006BCC24);  // 006BCC1E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006BCC24 add esp, 0x18
    Push(c, 0x818A6Cu);  // 006BCC27 push 0x818A6C
    c.ecx = c.esp + 0x48u;  // 006BCC2C lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x006BCC35);  // 006BCC30 call 0x0011EB50
    Push(c, c.edi);  // 006BCC35 push edi
    Push(c, c.edi);  // 006BCC36 push edi
    Push(c, c.edi);  // 006BCC37 push edi
    c.edx = c.esp + 0x50u;  // 006BCC38 lea edx, [esp+0x50]
    Push(c, 0xD786B4Cu);  // 006BCC3C push 0xD786B4C
    Push(c, c.edx);  // 006BCC41 push edx
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 006BCC42 mov byte ptr [esp+0x50], 0x06
    CallAt(c, R32(0x9221C4u), 0x006BCC4D);  // 006BCC47 call [0x009221C4]
    c.ecx = R32(0x921F94u);  // 006BCC4D mov ecx, [0x00921F94]
    W32(c.ecx + 0x9C8u, c.eax);  // 006BCC53 mov [ecx+0x9C8], eax
    c.esp = c.esp + 0x14u;  // 006BCC59 add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 006BCC5C lea ecx, [esp+0x44]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006BCC60 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006BCC69);  // 006BCC64 call 0x0011D640
    Push(c, 0x818A5Cu);  // 006BCC69 push 0x818A5C
    c.ecx = c.esp + 0x48u;  // 006BCC6E lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x006BCC77);  // 006BCC72 call 0x0011EB50
    Push(c, c.edi);  // 006BCC77 push edi
    Push(c, c.edi);  // 006BCC78 push edi
    Push(c, c.edi);  // 006BCC79 push edi
    c.edx = c.esp + 0x50u;  // 006BCC7A lea edx, [esp+0x50]
    Push(c, 0xD786B4Cu);  // 006BCC7E push 0xD786B4C
    Push(c, c.edx);  // 006BCC83 push edx
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 006BCC84 mov byte ptr [esp+0x50], 0x07
    CallAt(c, R32(0x9221C4u), 0x006BCC8F);  // 006BCC89 call [0x009221C4]
    c.ecx = R32(0x921F94u);  // 006BCC8F mov ecx, [0x00921F94]
    W32(c.ecx + 0x9B4u, c.eax);  // 006BCC95 mov [ecx+0x9B4], eax
    c.esp = c.esp + 0x14u;  // 006BCC9B add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 006BCC9E lea ecx, [esp+0x44]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006BCCA2 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006BCCAB);  // 006BCCA6 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006BCCAB mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x9C8u);  // 006BCCB1 mov eax, [edx+0x9C8]
    Push(c, c.edi);  // 006BCCB7 push edi
    Push(c, c.eax);  // 006BCCB8 push eax
    CallAt(c, R32(0x922520u), 0x006BCCBF);  // 006BCCB9 call [0x00922520]
    c.ecx = R32(0x921F94u);  // 006BCCBF mov ecx, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006BCCC5 add esp, 0x08
    W32(c.ecx + 0x9C8u, c.eax);  // 006BCCC8 mov [ecx+0x9C8], eax
    c.edx = R32(0x921F94u);  // 006BCCCE mov edx, [0x00921F94]
    Push(c, 0x7F6000u);  // 006BCCD4 push 0x7F6000
    Push(c, c.ecx);  // 006BCCD9 push ecx
    c.ecx = R32(c.edx + 0x9C8u);  // 006BCCDA mov ecx, [edx+0x9C8]
    c.eax = c.esp;  // 006BCCE0 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006BCCE2 mov [esp+0x4C], esp
    W32(c.eax, c.ecx);  // 006BCCE6 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006BCCED);  // 006BCCE8 call 0x0011E750
    c.edx = R32(0x921F94u);  // 006BCCED mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x9C8u);  // 006BCCF3 mov eax, [edx+0x9C8]
    Push(c, 0x1u);  // 006BCCF9 push 0x01
    Push(c, c.eax);  // 006BCCFB push eax
    CallAt(c, R32(0x922B94u), 0x006BCD02);  // 006BCCFC call [0x00922B94]
    c.ecx = R32(0x921F94u);  // 006BCD02 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x9B4u);  // 006BCD08 mov eax, [ecx+0x9B4]
    Push(c, c.edi);  // 006BCD0E push edi
    Push(c, c.eax);  // 006BCD0F push eax
    CallAt(c, R32(0x922520u), 0x006BCD16);  // 006BCD10 call [0x00922520]
    c.edx = R32(0x921F94u);  // 006BCD16 mov edx, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006BCD1C add esp, 0x18
    W32(c.edx + 0x9B4u, c.eax);  // 006BCD1F mov [edx+0x9B4], eax
    Push(c, 0x7F6000u);  // 006BCD25 push 0x7F6000
    Push(c, c.ecx);  // 006BCD2A push ecx
    c.ecx = R32(0x921F94u);  // 006BCD2B mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x9B4u);  // 006BCD31 mov edx, [ecx+0x9B4]
    c.eax = c.esp;  // 006BCD37 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006BCD39 mov [esp+0x4C], esp
    W32(c.eax, c.edx);  // 006BCD3D mov [eax], edx
    CallAt(c, 0x0011E750, 0x006BCD44);  // 006BCD3F call 0x0011E750
    c.eax = R32(0x921F94u);  // 006BCD44 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x9B4u);  // 006BCD49 mov ecx, [eax+0x9B4]
    Push(c, 0x1u);  // 006BCD4F push 0x01
    Push(c, c.ecx);  // 006BCD51 push ecx
    CallAt(c, R32(0x922B94u), 0x006BCD58);  // 006BCD52 call [0x00922B94]
    c.edx = R32(0x921F94u);  // 006BCD58 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x9B4u);  // 006BCD5E mov eax, [edx+0x9B4]
    Push(c, 0x42800000u);  // 006BCD64 push 0x42800000
    Push(c, c.eax);  // 006BCD69 push eax
    CallAt(c, R32(0x922C8Cu), 0x006BCD70);  // 006BCD6A call [0x00922C8C]
    c.ecx = R32(0x921F94u);  // 006BCD70 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x9B4u);  // 006BCD76 mov edx, [ecx+0x9B4]
    Push(c, 0x1u);  // 006BCD7C push 0x01
    Push(c, c.edx);  // 006BCD7E push edx
    CallAt(c, R32(0x922D14u), 0x006BCD85);  // 006BCD7F call [0x00922D14]
    c.eax = R32(0x921F94u);  // 006BCD85 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x9B4u);  // 006BCD8A mov ecx, [eax+0x9B4]
    Push(c, 0x1u);  // 006BCD90 push 0x01
    Push(c, c.ecx);  // 006BCD92 push ecx
    CallAt(c, R32(0x922D24u), 0x006BCD99);  // 006BCD93 call [0x00922D24]
    Push(c, 0x40600000u);  // 006BCD99 push 0x40600000
    CallAt(c, 0x0011E4F0, 0x006BCDA3);  // 006BCD9E call 0x0011E4F0
    c.edx = R32(0x921F94u);  // 006BCDA3 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x9C8u);  // 006BCDA9 mov eax, [edx+0x9C8]
    Push(c, c.eax);  // 006BCDAF push eax
    CallAt(c, R32(0x922210u), 0x006BCDB6);  // 006BCDB0 call [0x00922210]
    c.esp = c.esp + 0x30u;  // 006BCDB6 add esp, 0x30
    if (c.eax != 0) {  // 006BCDBB jz 0x006BCDF9
        Push(c, 0x818A48u);  // 006BCDBD push 0x818A48
        c.ecx = c.esp + 0x48u;  // 006BCDC2 lea ecx, [esp+0x48]
        CallAt(c, 0x0011EB50, 0x006BCDCB);  // 006BCDC6 call 0x0011EB50
        c.eax = R32(0x921F94u);  // 006BCDCB mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0x8A0u);  // 006BCDD0 mov eax, [eax+0x8A0]
        Push(c, c.edi);  // 006BCDD6 push edi
        Push(c, c.edi);  // 006BCDD7 push edi
        c.ecx = c.esp + 0x4Cu;  // 006BCDD8 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 006BCDDC push ecx
        Push(c, c.eax);  // 006BCDDD push eax
        W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 006BCDDE mov byte ptr [esp+0x4C], 0x08
        CallAt(c, R32(0x92220Cu), 0x006BCDE9);  // 006BCDE3 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 006BCDE9 add esp, 0x10
        c.ecx = c.esp + 0x44u;  // 006BCDEC lea ecx, [esp+0x44]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006BCDF0 mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x006BCDF9);  // 006BCDF4 call 0x0011D640
    }
    c.edx = R32(0x921F94u);  // 006BCDF9 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x9C8u);  // 006BCDFF mov eax, [edx+0x9C8]
    Push(c, c.eax);  // 006BCE05 push eax
    CallAt(c, R32(0x922210u), 0x006BCE0C);  // 006BCE06 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006BCE0C add esp, 0x04
    if (c.eax == 0) goto loc_006BCE32;  // 006BCE11 jz 0x006BCE32
loc_006BCE13:
    Push(c, c.edi);  // 006BCE13 push edi
    CallAt(c, 0x0011E540, 0x006BCE19);  // 006BCE14 call 0x0011E540
    c.eax = R32(0x921F94u);  // 006BCE19 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x9C8u);  // 006BCE1E mov eax, [eax+0x9C8]
    Push(c, c.eax);  // 006BCE24 push eax
    CallAt(c, R32(0x922210u), 0x006BCE2B);  // 006BCE25 call [0x00922210]
    c.esp = c.esp + 0x8u;  // 006BCE2B add esp, 0x08
    if (c.eax != 0) goto loc_006BCE13;  // 006BCE30 jnz 0x006BCE13
loc_006BCE32:
    Push(c, c.ecx);  // 006BCE32 push ecx
    c.ecx = c.esp;  // 006BCE33 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 006BCE35 mov [esp+0x48], esp
    Push(c, 0x818A34u);  // 006BCE39 push 0x818A34
    CallAt(c, 0x0011EB50, 0x006BCE43);  // 006BCE3E call 0x0011EB50
    CallAt(c, 0x00692D20, 0x006BCE48);  // 006BCE43 call 0x00692D20
    Push(c, 0x3E99999Au);  // 006BCE48 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x006BCE52);  // 006BCE4D call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 006BCE52 add esp, 0x08
    Push(c, 0x7F5914u);  // 006BCE55 push 0x7F5914
    c.ecx = c.esp + 0x48u;  // 006BCE5A lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x006BCE63);  // 006BCE5E call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006BCE63 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x854u);  // 006BCE69 mov eax, [ecx+0x854]
    Push(c, c.edi);  // 006BCE6F push edi
    Push(c, c.edi);  // 006BCE70 push edi
    c.edx = c.esp + 0x4Cu;  // 006BCE71 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006BCE75 push edx
    Push(c, c.eax);  // 006BCE76 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x9u));  // 006BCE77 mov byte ptr [esp+0x4C], 0x09
    CallAt(c, R32(0x92220Cu), 0x006BCE82);  // 006BCE7C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006BCE82 add esp, 0x10
    c.ecx = c.esp + 0x44u;  // 006BCE85 lea ecx, [esp+0x44]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006BCE89 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006BCE92);  // 006BCE8D call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 006BCE92 mov eax, [esp+0x28]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x3Cu, c.ebp);  // 006BCE98 mov [esp+0x3C], ebp
    if (ua != ub) {  // 006BCE9C jz 0x006BCEA7
        Push(c, c.eax);  // 006BCE9E push eax
        CallAt(c, 0x002F5E10, 0x006BCEA4);  // 006BCE9F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006BCEA4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 006BCEA7 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 006BCEAB pop edi
    c.esi = Pop(c);  // 006BCEAC pop esi
    c.ebp = Pop(c);  // 006BCEAD pop ebp
    W32(c.fs_base, c.ecx);  // 006BCEAE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006BCEB5 pop ebx
    c.esp = c.esp + 0x30u;  // 006BCEB6 add esp, 0x30
    return Ret(c);  // 006BCEB9 ret
}

// BroLvl_omaha_beach_HigginsTugboat_WaitOnObjectLoop_6BD120 (006BD120): the texts omaha_beach_zone02, targetname, h_node, h_skipnode, tugboat, higgin, v_higgins_lcvp_intro; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, ScrArray_AppendList, DynArray_Resize, DynArray_ReserveIntNeg1_PROLOGUE, IntArray_SwapPairs, PtrVector_Assign_PROLOGUE_45C270, Scr_Free; the script interface's 0x922494, 0x9222FC, 0x9223A4, 0x92287C, 0x922880, 0x922B94, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_omaha_beach_HigginsTugboat_WaitOnObjectLoop_6BD120(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006BD120 push 0xFFFFFFFF
    Push(c, 0x35E741u);  // 006BD122 push 0x35E741
    c.eax = R32(c.fs_base);  // 006BD127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006BD12D push eax
    W32(c.fs_base, c.esp);  // 006BD12E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 006BD135 sub esp, 0x3C
    Push(c, c.ebx);  // 006BD138 push ebx
    Push(c, c.esi);  // 006BD139 push esi
    Push(c, c.edi);  // 006BD13A push edi
    c.edi = 0u;  // 006BD13B xor edi, edi
    W32(c.esp + 0x24u, c.edi);  // 006BD13D mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 006BD141 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 006BD145 mov [esp+0x2C], edi
    W32(c.esp + 0x50u, c.edi);  // 006BD149 mov [esp+0x50], edi
    W32(c.esp + 0x18u, c.edi);  // 006BD14D mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006BD151 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 006BD155 mov [esp+0x20], edi
    Push(c, 0x817334u);  // 006BD159 push 0x817334
    c.ecx = c.esp + 0x10u;  // 006BD15E lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006BD162 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011EB50, 0x006BD16C);  // 006BD167 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 006BD16C lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006BD170 push eax
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006BD171 mov byte ptr [esp+0x54], 0x02
    CallAt(c, R32(0x922494u), 0x006BD17C);  // 006BD176 call [0x00922494]
    c.ecx = R32(0x921F94u);  // 006BD17C mov ecx, [0x00921F94]
    W32(c.ecx + 0xA24u, c.eax);  // 006BD182 mov [ecx+0xA24], eax
    c.esp = c.esp + 0x4u;  // 006BD188 add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 006BD18B lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 006BD18F mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x006BD199);  // 006BD194 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006BD199 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0xA24u);  // 006BD19F mov eax, [edx+0xA24]
    Push(c, c.eax);  // 006BD1A5 push eax
    CallAt(c, 0x0011E780, 0x006BD1AB);  // 006BD1A6 call 0x0011E780
    c.ecx = R32(0x921F94u);  // 006BD1AB mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x844u);  // 006BD1B1 mov eax, [ecx+0x844]
    c.esp = c.esp + 0x4u;  // 006BD1B7 add esp, 0x04
    ua = c.eax; ub = c.edi;
    Push(c, 0x82DDA8u);  // 006BD1BC push 0x82DDA8
    if (ua == ub) {  // 006BD1C1 jnz 0x006BD20F
        c.ecx = c.esp + 0x14u;  // 006BD1C3 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006BD1CC);  // 006BD1C7 call 0x0011EB50
        SetLow8(c.ebx, 0x3u);  // 006BD1CC mov bl, 0x03
        Push(c, 0x818B00u);  // 006BD1CE push 0x818B00
        c.ecx = c.esp + 0x10u;  // 006BD1D3 lea ecx, [esp+0x10]
        W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006BD1D7 mov byte ptr [esp+0x54], bl
        CallAt(c, 0x0011EB50, 0x006BD1E0);  // 006BD1DB call 0x0011EB50
        c.edx = c.esp + 0x24u;  // 006BD1E0 lea edx, [esp+0x24]
        Push(c, c.edx);  // 006BD1E4 push edx
        c.eax = c.esp + 0x14u;  // 006BD1E5 lea eax, [esp+0x14]
        Push(c, c.eax);  // 006BD1E9 push eax
        c.ecx = c.esp + 0x14u;  // 006BD1EA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006BD1EE push ecx
        W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 006BD1EF mov byte ptr [esp+0x5C], 0x04
        CallAt(c, 0x0011F320, 0x006BD1F9);  // 006BD1F4 call 0x0011F320
        c.esp = c.esp + 0xCu;  // 006BD1F9 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 006BD1FC lea ecx, [esp+0x0C]
        W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006BD200 mov byte ptr [esp+0x50], bl
        CallAt(c, 0x0011D640, 0x006BD209);  // 006BD204 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 006BD209 lea ecx, [esp+0x10]
        goto loc_006BD259;  // 006BD20D jmp 0x006BD259
    }
    c.ecx = c.esp + 0x10u;  // 006BD20F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006BD218);  // 006BD213 call 0x0011EB50
    SetLow8(c.ebx, 0x5u);  // 006BD218 mov bl, 0x05
    Push(c, 0x818AF4u);  // 006BD21A push 0x818AF4
    c.ecx = c.esp + 0x14u;  // 006BD21F lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006BD223 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011EB50, 0x006BD22C);  // 006BD227 call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 006BD22C lea edx, [esp+0x24]
    Push(c, c.edx);  // 006BD230 push edx
    c.eax = c.esp + 0x10u;  // 006BD231 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006BD235 push eax
    c.ecx = c.esp + 0x18u;  // 006BD236 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006BD23A push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 006BD23B mov byte ptr [esp+0x5C], 0x06
    CallAt(c, 0x0011F320, 0x006BD245);  // 006BD240 call 0x0011F320
    c.esp = c.esp + 0xCu;  // 006BD245 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006BD248 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006BD24C mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006BD255);  // 006BD250 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006BD255 lea ecx, [esp+0x0C]
loc_006BD259:
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 006BD259 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x006BD263);  // 006BD25E call 0x0011D640
    c.edx = R32(c.esp + 0x2Cu);  // 006BD263 mov edx, [esp+0x2C]
    c.eax = 0u;  // 006BD267 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.edi)) ? 1u : 0u);  // 006BD26B setnle al
    if (c.eax == c.edi) goto loc_006BD533;  // 006BD270 jz 0x006BD533
    c.esi = 0x1u;  // 006BD276 mov esi, 0x01
    Push(c, c.ebp);  // 006BD27B push ebp
    c.esp = c.esp;  // 006BD27C lea esp, [esp]
loc_006BD280:
    Push(c, 0x818AECu);  // 006BD280 push 0x818AEC
    c.ecx = c.esp + 0x1Cu;  // 006BD285 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006BD28E);  // 006BD289 call 0x0011EB50
    Push(c, 0x8175B0u);  // 006BD28E push 0x8175B0
    c.ecx = c.esp + 0x14u;  // 006BD293 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 006BD297 mov byte ptr [esp+0x58], 0x07
    CallAt(c, 0x0011EB50, 0x006BD2A1);  // 006BD29C call 0x0011EB50
    Push(c, 0x80A38Cu);  // 006BD2A1 push 0x80A38C
    c.ecx = c.esp + 0x18u;  // 006BD2A6 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x8u));  // 006BD2AA mov byte ptr [esp+0x58], 0x08
    CallAt(c, 0x0011EB50, 0x006BD2B4);  // 006BD2AF call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006BD2B4 xorps xmm0, xmm0
    c.edx = R32(0x921F94u);  // 006BD2B7 mov edx, [0x00921F94]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006BD2BD movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006BD2C3 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006BD2C9 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006BD2CF movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006BD2D5 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006BD2DB movss [esp+0x48], xmm0
    c.eax = R32(c.edx + 0xA24u);  // 006BD2E1 mov eax, [edx+0xA24]
    Push(c, c.eax);  // 006BD2E7 push eax
    c.eax = c.esp + 0x38u;  // 006BD2E8 lea eax, [esp+0x38]
    Push(c, c.eax);  // 006BD2EC push eax
    c.ecx = c.esp + 0x48u;  // 006BD2ED lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006BD2F1 push ecx
    c.edx = c.esp + 0x24u;  // 006BD2F2 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006BD2F6 push edx
    c.eax = c.esp + 0x20u;  // 006BD2F7 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006BD2FB push eax
    c.ecx = c.esp + 0x28u;  // 006BD2FC lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006BD300 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x9u));  // 006BD301 mov byte ptr [esp+0x6C], 0x09
    CallAt(c, R32(0x9222FCu), 0x006BD30C);  // 006BD306 call [0x009222FC]
    c.ebx = c.eax;  // 006BD30C mov ebx, eax
    c.eax = R32(c.esp + 0x3Cu);  // 006BD30E mov eax, [esp+0x3C]
    c.ebp = c.esi - 0x1u;  // 006BD312 lea ebp, [esi-0x01]
    c.esp = c.esp + 0x18u;  // 006BD315 add esp, 0x18
    if (c.ebp < c.eax) {  // 006BD31A jnb 0x006BD325
        c.edx = R32(c.esp + 0x1Cu);  // 006BD31C mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 006BD320 lea eax, [edi+edx*1]
        goto loc_006BD33A;  // 006BD323 jmp 0x006BD33A
    }
    c.eax = c.esi + 0x3u;  // 006BD325 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006BD328 push eax
    Push(c, c.esi);  // 006BD329 push esi
    c.ecx = c.esp + 0x24u;  // 006BD32A lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BD333);  // 006BD32E call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 006BD333 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 006BD337 lea eax, [edi+ecx*1]
loc_006BD33A:
    c.ecx = c.esp + 0x14u;  // 006BD33A lea ecx, [esp+0x14]
    W32(c.eax, c.ebx);  // 006BD33E mov [eax], ebx
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 006BD340 mov byte ptr [esp+0x54], 0x08
    CallAt(c, 0x0011D640, 0x006BD34A);  // 006BD345 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006BD34A lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 006BD34E mov byte ptr [esp+0x54], 0x07
    CallAt(c, 0x0011D640, 0x006BD358);  // 006BD353 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006BD358 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006BD35C mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x006BD366);  // 006BD361 call 0x0011D640
    if (c.ebp < R32(c.esp + 0x24u)) {  // 006BD36A jnb 0x006BD375
        c.edx = R32(c.esp + 0x1Cu);  // 006BD36C mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 006BD370 lea eax, [edi+edx*1]
        goto loc_006BD38A;  // 006BD373 jmp 0x006BD38A
    }
    c.eax = c.esi + 0x3u;  // 006BD375 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006BD378 push eax
    Push(c, c.esi);  // 006BD379 push esi
    c.ecx = c.esp + 0x24u;  // 006BD37A lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BD383);  // 006BD37E call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 006BD383 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 006BD387 lea eax, [edi+ecx*1]
loc_006BD38A:
    c.eax = R32(c.eax);  // 006BD38A mov eax, [eax]
    Push(c, 0xFFFFFFD8u);  // 006BD38C push 0xFFFFFFD8
    Push(c, 0x1u);  // 006BD38E push 0x01
    Push(c, c.eax);  // 006BD390 push eax
    CallAt(c, R32(0x9223A4u), 0x006BD397);  // 006BD391 call [0x009223A4]
    c.eax = R32(c.esp + 0x3Cu);  // 006BD397 mov eax, [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 006BD39B add esp, 0x0C
    if (c.ebp < c.eax) {  // 006BD3A0 jnb 0x006BD3AB
        c.edx = R32(c.esp + 0x28u);  // 006BD3A2 mov edx, [esp+0x28]
        c.ebx = c.edi + c.edx * 1;  // 006BD3A6 lea ebx, [edi+edx*1]
        goto loc_006BD3C0;  // 006BD3A9 jmp 0x006BD3C0
    }
    c.eax = c.esi + 0x3u;  // 006BD3AB lea eax, [esi+0x03]
    Push(c, c.eax);  // 006BD3AE push eax
    Push(c, c.esi);  // 006BD3AF push esi
    c.ecx = c.esp + 0x30u;  // 006BD3B0 lea ecx, [esp+0x30]
    CallAt(c, 0x0045C4A0, 0x006BD3B9);  // 006BD3B4 call 0x0045C4A0
    c.ecx = R32(c.esp + 0x28u);  // 006BD3B9 mov ecx, [esp+0x28]
    c.ebx = c.edi + c.ecx * 1;  // 006BD3BD lea ebx, [edi+ecx*1]
loc_006BD3C0:
    if (c.ebp < R32(c.esp + 0x24u)) {  // 006BD3C4 jnb 0x006BD3CF
        c.edx = R32(c.esp + 0x1Cu);  // 006BD3C6 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 006BD3CA lea eax, [edi+edx*1]
        goto loc_006BD3E4;  // 006BD3CD jmp 0x006BD3E4
    }
    c.eax = c.esi + 0x3u;  // 006BD3CF lea eax, [esi+0x03]
    Push(c, c.eax);  // 006BD3D2 push eax
    Push(c, c.esi);  // 006BD3D3 push esi
    c.ecx = c.esp + 0x24u;  // 006BD3D4 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BD3DD);  // 006BD3D8 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 006BD3DD mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 006BD3E1 lea eax, [edi+ecx*1]
loc_006BD3E4:
    c.eax = R32(c.eax);  // 006BD3E4 mov eax, [eax]
    Push(c, c.ebx);  // 006BD3E6 push ebx
    Push(c, c.eax);  // 006BD3E7 push eax
    CallAt(c, R32(0x92287Cu), 0x006BD3EE);  // 006BD3E8 call [0x0092287C]
    c.eax = R32(c.esp + 0x2Cu);  // 006BD3EE mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 006BD3F2 add esp, 0x08
    if (c.ebp < c.eax) {  // 006BD3F7 jnb 0x006BD402
        c.edx = R32(c.esp + 0x1Cu);  // 006BD3F9 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 006BD3FD lea eax, [edi+edx*1]
        goto loc_006BD417;  // 006BD400 jmp 0x006BD417
    }
    c.eax = c.esi + 0x3u;  // 006BD402 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006BD405 push eax
    Push(c, c.esi);  // 006BD406 push esi
    c.ecx = c.esp + 0x24u;  // 006BD407 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BD410);  // 006BD40B call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 006BD410 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 006BD414 lea eax, [edi+ecx*1]
loc_006BD417:
    c.eax = R32(c.eax);  // 006BD417 mov eax, [eax]
    Push(c, c.eax);  // 006BD419 push eax
    CallAt(c, R32(0x922880u), 0x006BD420);  // 006BD41A call [0x00922880]
    c.eax = R32(c.esp + 0x28u);  // 006BD420 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 006BD424 add esp, 0x04
    if (c.ebp < c.eax) {  // 006BD429 jnb 0x006BD434
        c.edx = R32(c.esp + 0x1Cu);  // 006BD42B mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 006BD42F lea eax, [edi+edx*1]
        goto loc_006BD449;  // 006BD432 jmp 0x006BD449
    }
    c.eax = c.esi + 0x3u;  // 006BD434 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006BD437 push eax
    Push(c, c.esi);  // 006BD438 push esi
    c.ecx = c.esp + 0x24u;  // 006BD439 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BD442);  // 006BD43D call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 006BD442 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 006BD446 lea eax, [edi+ecx*1]
loc_006BD449:
    c.edx = R32(c.eax);  // 006BD449 mov edx, [eax]
    Push(c, 0x186A0u);  // 006BD44B push 0x186A0
    Push(c, c.edx);  // 006BD450 push edx
    CallAt(c, R32(0x922B94u), 0x006BD457);  // 006BD451 call [0x00922B94]
    c.eax = R32(c.esp + 0x2Cu);  // 006BD457 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 006BD45B add esp, 0x08
    if (c.ebp < c.eax) {  // 006BD460 jnb 0x006BD46A
        c.eax = R32(c.esp + 0x1Cu);  // 006BD462 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 006BD466 add eax, edi
        goto loc_006BD47F;  // 006BD468 jmp 0x006BD47F
    }
    c.ecx = c.esi + 0x3u;  // 006BD46A lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006BD46D push ecx
    Push(c, c.esi);  // 006BD46E push esi
    c.ecx = c.esp + 0x24u;  // 006BD46F lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BD478);  // 006BD473 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 006BD478 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 006BD47C lea eax, [edi+edx*1]
loc_006BD47F:
    c.ebx = R32(c.eax);  // 006BD47F mov ebx, [eax]
    Push(c, 0xCu);  // 006BD481 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BD489);  // 006BD483 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BD489 add esp, 0x04
    if (c.eax != 0) {  // 006BD48E jz 0x006BD4A2
        W32(c.eax, 0x7F5BA0u);  // 006BD490 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B3FB0u);  // 006BD496 mov dword ptr [eax+0x04], 0x6B3FB0
        W32(c.eax + 0x8u, c.ebx);  // 006BD49D mov [eax+0x08], ebx
        goto loc_006BD4A4;  // 006BD4A0 jmp 0x006BD4A4
    }
    c.eax = 0u;  // 006BD4A2 xor eax, eax
loc_006BD4A4:
    Push(c, 0x0u);  // 006BD4A4 push 0x00
    Push(c, c.eax);  // 006BD4A6 push eax
    Push(c, c.ebx);  // 006BD4A7 push ebx
    Push(c, 0x0u);  // 006BD4A8 push 0x00
    Push(c, 0x0u);  // 006BD4AA push 0x00
    Push(c, 0x0u);  // 006BD4AC push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BD4B4);  // 006BD4AE call [0x0092216C]
    c.eax = R32(c.esp + 0x3Cu);  // 006BD4B4 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 006BD4B8 add esp, 0x18
    if (c.ebp < c.eax) {  // 006BD4BD jnb 0x006BD4C7
        c.eax = R32(c.esp + 0x1Cu);  // 006BD4BF mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 006BD4C3 add eax, edi
        goto loc_006BD4DC;  // 006BD4C5 jmp 0x006BD4DC
    }
    c.ecx = c.esi + 0x3u;  // 006BD4C7 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006BD4CA push ecx
    Push(c, c.esi);  // 006BD4CB push esi
    c.ecx = c.esp + 0x24u;  // 006BD4CC lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006BD4D5);  // 006BD4D0 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 006BD4D5 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 006BD4D9 lea eax, [edi+edx*1]
loc_006BD4DC:
    c.ebp = R32(c.eax);  // 006BD4DC mov ebp, [eax]
    Push(c, 0xCu);  // 006BD4DE push 0x0C
    CallAt(c, R32(0x922928u), 0x006BD4E6);  // 006BD4E0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BD4E6 add esp, 0x04
    if (c.eax != 0) {  // 006BD4EB jz 0x006BD4FF
        W32(c.eax, 0x7F5BA0u);  // 006BD4ED mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6BA6A0u);  // 006BD4F3 mov dword ptr [eax+0x04], 0x6BA6A0
        W32(c.eax + 0x8u, c.ebp);  // 006BD4FA mov [eax+0x08], ebp
        goto loc_006BD501;  // 006BD4FD jmp 0x006BD501
    }
    c.eax = 0u;  // 006BD4FF xor eax, eax
loc_006BD501:
    Push(c, 0x0u);  // 006BD501 push 0x00
    Push(c, c.eax);  // 006BD503 push eax
    Push(c, c.ebp);  // 006BD504 push ebp
    Push(c, 0x0u);  // 006BD505 push 0x00
    Push(c, 0x0u);  // 006BD507 push 0x00
    Push(c, 0x0u);  // 006BD509 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BD511);  // 006BD50B call [0x0092216C]
    c.edx = R32(c.esp + 0x48u);  // 006BD511 mov edx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 006BD515 add esp, 0x18
    c.esi = c.esi + 1u;  // 006BD518 inc esi
    c.ecx = 0u;  // 006BD519 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 006BD51B lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006BD51E add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006BD523 setl cl
    c.eax = c.ecx;  // 006BD526 mov eax, ecx
    if (c.eax != 0) goto loc_006BD280;  // 006BD52A jnz 0x006BD280
    c.edi = 0u;  // 006BD530 xor edi, edi
    c.ebp = Pop(c);  // 006BD532 pop ebp
loc_006BD533:
    c.edx = c.esp + 0x18u;  // 006BD533 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006BD537 push edx
    CallAt(c, 0x001A95E0, 0x006BD53D);  // 006BD538 call 0x001A95E0
    c.ecx = R32(0x921F94u);  // 006BD53D mov ecx, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006BD543 add esp, 0x04
    c.eax = c.esp + 0x18u;  // 006BD546 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006BD54A push eax
    c.ecx = c.ecx + 0x8C4u;  // 006BD54B add ecx, 0x8C4
    CallAt(c, 0x0045C270, 0x006BD556);  // 006BD551 call 0x0045C270
    c.ecx = R32(c.esp + 0x20u);  // 006BD556 mov ecx, [esp+0x20]
    c.edx = R32(0x921F94u);  // 006BD55A mov edx, [0x00921F94]
    W32(c.edx + 0xA18u, c.ecx);  // 006BD560 mov [edx+0xA18], ecx
    c.eax = R32(0x921F94u);  // 006BD566 mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006BD56D jz 0x006BD574
        c.eax = c.eax + 0x4u;  // 006BD56F add eax, 0x04
        goto loc_006BD576;  // 006BD572 jmp 0x006BD576
    }
    c.eax = 0u;  // 006BD574 xor eax, eax
loc_006BD576:
    c.esi = R32(c.eax);  // 006BD576 mov esi, [eax]
    Push(c, 0xCu);  // 006BD578 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BD580);  // 006BD57A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BD580 add esp, 0x04
    if (c.eax != c.edi) {  // 006BD585 jz 0x006BD599
        W32(c.eax, 0x7F5BA0u);  // 006BD587 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6AFE80u);  // 006BD58D mov dword ptr [eax+0x04], 0x6AFE80
        W32(c.eax + 0x8u, c.esi);  // 006BD594 mov [eax+0x08], esi
        goto loc_006BD59B;  // 006BD597 jmp 0x006BD59B
    }
    c.eax = 0u;  // 006BD599 xor eax, eax
loc_006BD59B:
    Push(c, c.edi);  // 006BD59B push edi
    Push(c, c.eax);  // 006BD59C push eax
    Push(c, c.esi);  // 006BD59D push esi
    Push(c, c.edi);  // 006BD59E push edi
    Push(c, c.edi);  // 006BD59F push edi
    Push(c, c.edi);  // 006BD5A0 push edi
    CallAt(c, R32(0x92216Cu), 0x006BD5A7);  // 006BD5A1 call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 006BD5A7 mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 006BD5AB add esp, 0x18
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 006BD5B0 mov byte ptr [esp+0x50], 0x00
    if (ua != ub) {  // 006BD5B5 jz 0x006BD5C0
        Push(c, c.eax);  // 006BD5B7 push eax
        CallAt(c, 0x002F5E10, 0x006BD5BD);  // 006BD5B8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006BD5BD add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 006BD5C0 mov eax, [esp+0x24]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 006BD5C6 pop edi
    c.esi = Pop(c);  // 006BD5C7 pop esi
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 006BD5C8 mov dword ptr [esp+0x48], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006BD5D0 pop ebx
    if (ua != ub) {  // 006BD5D1 jz 0x006BD5DC
        Push(c, c.eax);  // 006BD5D3 push eax
        CallAt(c, 0x002F5E10, 0x006BD5D9);  // 006BD5D4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006BD5D9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 006BD5DC mov ecx, [esp+0x3C]
    W32(c.fs_base, c.ecx);  // 006BD5E0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x48u;  // 006BD5E7 add esp, 0x48
    return Ret(c);  // 006BD5EA ret
}

// BroLvl_omaha_beach_WaitLoop_6C15B0 (006C15B0): calls Scr_EndOnString, DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, PtrArray_RemoveValue, Scr_Wait, BroLvl_omaha_beach_RunOn_6C0980; the script interface's 0x922928, 0x92216C, 0x92222C, 0x922238; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_WaitLoop_6C15B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006C15B0 push 0xFFFFFFFF
    Push(c, 0x35E871u);  // 006C15B2 push 0x35E871
    c.eax = R32(c.fs_base);  // 006C15B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C15BD push eax
    W32(c.fs_base, c.esp);  // 006C15BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xA0u;  // 006C15C5 sub esp, 0xA0
    Push(c, c.ebx);  // 006C15CB push ebx
    Push(c, c.ebp);  // 006C15CC push ebp
    Push(c, c.esi);  // 006C15CD push esi
    Push(c, c.edi);  // 006C15CE push edi
    c.edi = 0u;  // 006C15CF xor edi, edi
    W32(c.esp + 0xB8u, c.edi);  // 006C15D1 mov [esp+0xB8], edi
    W32(c.esp + 0x10u, c.edi);  // 006C15D8 mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 006C15DC mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 006C15E0 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006C15E4 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 006C15E8 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 006C15EC mov [esp+0x24], edi
    LoadSS(c, 0, R32(0x922EACu));  // 006C15F0 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.esp + 0xD0u);  // 006C15F8 mov ecx, [esp+0xD0]
    ua = c.ecx; ub = c.edi;
    W8(c.esp + 0xB8u, uint8_t(0x3u));  // 006C1601 mov byte ptr [esp+0xB8], 0x03
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006C1609 movss [esp+0x34], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006C160F movss [esp+0x48], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006C1615 movss [esp+0x50], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006C161B movss [esp+0x40], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006C1621 movss [esp+0x58], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006C1627 movss [esp+0x54], xmm0
    if (ua == ub) goto loc_006C1652;  // 006C162D jz 0x006C1652
    c.eax = R32(0x921F94u);  // 006C162F mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006C1636 jz 0x006C163D
        c.eax = c.eax + 0x4u;  // 006C1638 add eax, 0x04
        goto loc_006C163F;  // 006C163B jmp 0x006C163F
    }
    c.eax = 0u;  // 006C163D xor eax, eax
loc_006C163F:
    c.eax = R32(c.eax);  // 006C163F mov eax, [eax]
    c.ecx = c.ecx + 0x6u;  // 006C1641 add ecx, 0x06
    Push(c, c.ecx);  // 006C1644 push ecx
    Push(c, c.ecx);  // 006C1645 push ecx
    c.ecx = c.esp;  // 006C1646 mov ecx, esp
    W32(c.ecx, c.eax);  // 006C1648 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x006C164F);  // 006C164A call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006C164F add esp, 0x08
loc_006C1652:
    c.ebp = R32(c.esp + 0xCCu);  // 006C1652 mov ebp, [esp+0xCC]
    if (c.ebp <= c.edi) {  // 006C165B jnbe 0x006C1674
        Push(c, 0x4u);  // 006C165D push 0x04
        Push(c, 0x1u);  // 006C165F push 0x01
        c.ecx = c.esp + 0xCCu;  // 006C1661 lea ecx, [esp+0xCC]
        CallAt(c, 0x00015A90, 0x006C166D);  // 006C1668 call 0x00015A90
        c.ebp = R32(c.esp + 0xCCu);  // 006C166D mov ebp, [esp+0xCC]
    }
    c.ebx = R32(c.esp + 0xC4u);  // 006C1674 mov ebx, [esp+0xC4]
    c.eax = R32(c.ebx);  // 006C167B mov eax, [ebx]
    W32(c.esp + 0x2Cu, c.eax);  // 006C167D mov [esp+0x2C], eax
    c.eax = 0u;  // 006C1681 xor eax, eax
    c.esi = 0u;  // 006C1683 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.edi)) ? 1u : 0u);  // 006C1687 setnle al
    if (c.eax == c.edi) goto loc_006C1700;  // 006C168C jz 0x006C1700
    c.edi = c.edi;  // 006C168E mov edi, edi
loc_006C1690:
    if (c.esi >= c.ebp) {  // 006C1692 jb 0x006C16B6
        c.eax = c.esi + 0x1u;  // 006C1694 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006C1697 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006C169A push ecx
        Push(c, c.eax);  // 006C169B push eax
        c.ecx = c.esp + 0xCCu;  // 006C169C lea ecx, [esp+0xCC]
        CallAt(c, 0x00015A90, 0x006C16A8);  // 006C16A3 call 0x00015A90
        c.ebx = R32(c.esp + 0xC4u);  // 006C16A8 mov ebx, [esp+0xC4]
        c.ebp = R32(c.esp + 0xCCu);  // 006C16AF mov ebp, [esp+0xCC]
    }
    c.edi = R32(c.ebx + c.esi * 4);  // 006C16B6 mov edi, [ebx+esi*4]
    Push(c, 0xCu);  // 006C16B9 push 0x0C
    CallAt(c, R32(0x922928u), 0x006C16C1);  // 006C16BB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C16C1 add esp, 0x04
    if (c.eax != 0) {  // 006C16C6 jz 0x006C16DA
        W32(c.eax, 0x7F5BA0u);  // 006C16C8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B8000u);  // 006C16CE mov dword ptr [eax+0x04], 0x6B8000
        W32(c.eax + 0x8u, c.edi);  // 006C16D5 mov [eax+0x08], edi
        goto loc_006C16DC;  // 006C16D8 jmp 0x006C16DC
    }
    c.eax = 0u;  // 006C16DA xor eax, eax
loc_006C16DC:
    Push(c, 0x0u);  // 006C16DC push 0x00
    Push(c, c.eax);  // 006C16DE push eax
    Push(c, c.edi);  // 006C16DF push edi
    Push(c, 0x0u);  // 006C16E0 push 0x00
    Push(c, 0x0u);  // 006C16E2 push 0x00
    Push(c, 0x0u);  // 006C16E4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C16EC);  // 006C16E6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006C16EC add esp, 0x18
    c.esi = c.esi + 1u;  // 006C16EF inc esi
    c.eax = 0u;  // 006C16F0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 006C16F4 setl al
    if (c.eax != 0) goto loc_006C1690;  // 006C16F9 jnz 0x006C1690
loc_006C16FB:
    c.edi = 0u;  // 006C16FB xor edi, edi
    c.ecx = c.ecx;  // 006C16FD lea ecx, [ecx]
loc_006C1700:
    c.edx = c.esp + 0xC4u;  // 006C1700 lea edx, [esp+0xC4]
    Push(c, c.edx);  // 006C1707 push edx
    c.ecx = c.esp + 0x14u;  // 006C1708 lea ecx, [esp+0x14]
    CallAt(c, 0x0045C270, 0x006C1711);  // 006C170C call 0x0045C270
    c.esi = R32(0x921F94u);  // 006C1711 mov esi, [0x00921F94]
    c.eax = c.esp + 0xD4u;  // 006C1717 lea eax, [esp+0xD4]
    Push(c, c.eax);  // 006C171E push eax
    c.ecx = c.esp + 0x48u;  // 006C171F lea ecx, [esp+0x48]
    c.esi = c.esi + 0x858u;  // 006C1723 add esi, 0x858
    Push(c, c.ecx);  // 006C1729 push ecx
    c.ecx = c.esi;  // 006C172A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006C1731);  // 006C172C call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006C1731 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x44u);  // 006C1734 mov eax, [esp+0x44]
    ua = c.eax; ub = c.ecx;
    c.ebp = R32(c.esp + 0xD4u);  // 006C173A mov ebp, [esp+0xD4]
    if (ua == ub) {  // 006C1741 jnz 0x006C1774
        c.edx = R32(0x922EC0u);  // 006C1743 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x80u;  // 006C1749 lea eax, [esp+0x80]
        Push(c, c.eax);  // 006C1750 push eax
        c.ecx = c.esp + 0xACu;  // 006C1751 lea ecx, [esp+0xAC]
        Push(c, c.ecx);  // 006C1758 push ecx
        c.ecx = c.esi;  // 006C1759 mov ecx, esi
        W32(c.esp + 0x88u, c.ebp);  // 006C175B mov [esp+0x88], ebp
        W32(c.esp + 0x8Cu, c.edx);  // 006C1762 mov [esp+0x8C], edx
        CallAt(c, 0x004608A0, 0x006C176E);  // 006C1769 call 0x004608A0
        c.eax = R32(c.eax);  // 006C176E mov eax, [eax]
        W32(c.esp + 0x44u, c.eax);  // 006C1770 mov [esp+0x44], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 006C1774 mov eax, [eax+0x0C]
    c.edx = 0u;  // 006C1777 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 006C177B setnle dl
    c.eax = c.edx;  // 006C177E mov eax, edx
    if (c.eax != c.edi) {  // 006C1782 jz 0x006C17E9
        c.esi = R32(0x921F94u);  // 006C1784 mov esi, [0x00921F94]
        c.eax = c.esp + 0xD4u;  // 006C178A lea eax, [esp+0xD4]
        Push(c, c.eax);  // 006C1791 push eax
        c.ecx = c.esp + 0x60u;  // 006C1792 lea ecx, [esp+0x60]
        c.esi = c.esi + 0x858u;  // 006C1796 add esi, 0x858
        Push(c, c.ecx);  // 006C179C push ecx
        c.ecx = c.esi;  // 006C179D mov ecx, esi
        CallAt(c, 0x0045E6D0, 0x006C17A4);  // 006C179F call 0x0045E6D0
        c.ecx = R32(c.esi + 0x8u);  // 006C17A4 mov ecx, [esi+0x08]
        c.eax = R32(c.esp + 0x5Cu);  // 006C17A7 mov eax, [esp+0x5C]
        if (c.eax == c.ecx) {  // 006C17AD jnz 0x006C17D7
            c.edx = R32(0x922EC0u);  // 006C17AF mov edx, [0x00922EC0]
            c.eax = c.esp + 0x60u;  // 006C17B5 lea eax, [esp+0x60]
            Push(c, c.eax);  // 006C17B9 push eax
            c.ecx = c.esp + 0x9Cu;  // 006C17BA lea ecx, [esp+0x9C]
            Push(c, c.ecx);  // 006C17C1 push ecx
            c.ecx = c.esi;  // 006C17C2 mov ecx, esi
            W32(c.esp + 0x68u, c.ebp);  // 006C17C4 mov [esp+0x68], ebp
            W32(c.esp + 0x6Cu, c.edx);  // 006C17C8 mov [esp+0x6C], edx
            CallAt(c, 0x004608A0, 0x006C17D1);  // 006C17CC call 0x004608A0
            c.eax = R32(c.eax);  // 006C17D1 mov eax, [eax]
            W32(c.esp + 0x5Cu, c.eax);  // 006C17D3 mov [esp+0x5C], eax
        }
        c.eax = R32(c.eax + 0xCu);  // 006C17D7 mov eax, [eax+0x0C]
        Push(c, c.eax);  // 006C17DA push eax
        CallAt(c, R32(0x92222Cu), 0x006C17E1);  // 006C17DB call [0x0092222C]
        c.esi = c.eax;  // 006C17E1 mov esi, eax
        c.esp = c.esp + 0x4u;  // 006C17E3 add esp, 0x04
        c.esi = c.esi + 1u;  // 006C17E6 inc esi
        goto loc_006C17EB;  // 006C17E7 jmp 0x006C17EB
    }
    c.esi = 0u;  // 006C17E9 xor esi, esi
loc_006C17EB:
    c.edx = R32(c.esp + 0x2Cu);  // 006C17EB mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006C17EF push ecx
    c.eax = c.esp;  // 006C17F0 mov eax, esp
    W32(c.eax, c.edx);  // 006C17F2 mov [eax], edx
    c.eax = c.esp + 0x14u;  // 006C17F4 lea eax, [esp+0x14]
    W32(c.esp + 0x50u, c.esp);  // 006C17F8 mov [esp+0x50], esp
    Push(c, c.eax);  // 006C17FC push eax
    CallAt(c, 0x0019BA60, 0x006C1802);  // 006C17FD call 0x0019BA60
    c.eax = 0u;  // 006C1802 xor eax, eax
    c.esp = c.esp + 0x8u;  // 006C1804 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(0x1u)) ? 1u : 0u);  // 006C180A setnle al
    if (c.eax == c.edi) goto loc_006C1A50;  // 006C180F jz 0x006C1A50
    c.ebx = 0u;  // 006C1815 xor ebx, ebx
    c.esi = 0x1u;  // 006C1817 mov esi, 0x01
    c.esp = c.esp;  // 006C181C lea esp, [esp]
loc_006C1820:
    c.edi = R32(0x921F94u);  // 006C1820 mov edi, [0x00921F94]
    c.ecx = c.esp + 0xD4u;  // 006C1826 lea ecx, [esp+0xD4]
    Push(c, c.ecx);  // 006C182D push ecx
    c.edx = c.esp + 0x3Cu;  // 006C182E lea edx, [esp+0x3C]
    c.edi = c.edi + 0x858u;  // 006C1832 add edi, 0x858
    Push(c, c.edx);  // 006C1838 push edx
    c.ecx = c.edi;  // 006C1839 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x006C1840);  // 006C183B call 0x0045E6D0
    c.eax = R32(c.esp + 0x38u);  // 006C1840 mov eax, [esp+0x38]
    if (c.eax == R32(c.edi + 0x8u)) {  // 006C1847 jnz 0x006C1876
        c.eax = R32(0x922EC0u);  // 006C1849 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x78u;  // 006C184E lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 006C1852 push ecx
        c.edx = c.esp + 0x8Cu;  // 006C1853 lea edx, [esp+0x8C]
        Push(c, c.edx);  // 006C185A push edx
        c.ecx = c.edi;  // 006C185B mov ecx, edi
        W32(c.esp + 0x80u, c.ebp);  // 006C185D mov [esp+0x80], ebp
        W32(c.esp + 0x84u, c.eax);  // 006C1864 mov [esp+0x84], eax
        CallAt(c, 0x004608A0, 0x006C1870);  // 006C186B call 0x004608A0
        c.eax = R32(c.eax);  // 006C1870 mov eax, [eax]
        W32(c.esp + 0x38u, c.eax);  // 006C1872 mov [esp+0x38], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 006C1876 mov eax, [eax+0x0C]
    c.ecx = c.esi - 0x1u;  // 006C1879 lea ecx, [esi-0x01]
    if (int32_t(c.ecx) >= int32_t(c.eax)) goto loc_006C1923;  // 006C187E jnl 0x006C1923
    c.edx = R32(c.esp + 0x18u);  // 006C1884 mov edx, [esp+0x18]
    Push(c, c.edx);  // 006C1888 push edx
    CallAt(c, R32(0x92222Cu), 0x006C188F);  // 006C1889 call [0x0092222C]
    c.edi = c.eax;  // 006C188F mov edi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 006C1891 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 006C1895 add esp, 0x04
    if (c.edi >= c.eax) {  // 006C189A jb 0x006C18AD
        c.ecx = c.edi + 0x4u;  // 006C189C lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 006C189F push ecx
        c.edx = c.edi + 0x1u;  // 006C18A0 lea edx, [edi+0x01]
        Push(c, c.edx);  // 006C18A3 push edx
        c.ecx = c.esp + 0x18u;  // 006C18A4 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x006C18AD);  // 006C18A8 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x10u);  // 006C18AD mov eax, [esp+0x10]
    c.ebp = c.eax + c.edi * 4;  // 006C18B1 lea ebp, [eax+edi*4]
    c.eax = R32(c.esp + 0x24u);  // 006C18B4 mov eax, [esp+0x24]
    c.edi = c.esi - 0x1u;  // 006C18B8 lea edi, [esi-0x01]
    if (c.edi < c.eax) {  // 006C18BD jnb 0x006C18C8
        c.ecx = R32(c.esp + 0x1Cu);  // 006C18BF mov ecx, [esp+0x1C]
        c.eax = c.ebx + c.ecx * 1;  // 006C18C3 lea eax, [ebx+ecx*1]
        goto loc_006C18DC;  // 006C18C6 jmp 0x006C18DC
    }
    c.edx = c.esi + 0x3u;  // 006C18C8 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006C18CB push edx
    Push(c, c.esi);  // 006C18CC push esi
    c.ecx = c.esp + 0x24u;  // 006C18CD lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006C18D6);  // 006C18D1 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006C18D6 mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebx;  // 006C18DA add eax, ebx
loc_006C18DC:
    c.ecx = R32(c.ebp);  // 006C18DC mov ecx, [ebp]
    W32(c.eax, c.ecx);  // 006C18DF mov [eax], ecx
    if (c.edi >= R32(c.esp + 0x24u)) {  // 006C18E5 jb 0x006C18FB
        c.edx = c.esi + 0x3u;  // 006C18E7 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006C18EA push edx
        Push(c, c.esi);  // 006C18EB push esi
        c.ecx = c.esp + 0x24u;  // 006C18EC lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006C18F5);  // 006C18F0 call 0x00015A90
        c.eax = R32(c.esp + 0x1Cu);  // 006C18F5 mov eax, [esp+0x1C]
        c.eax = c.eax + c.ebx;  // 006C18F9 add eax, ebx
    }
    c.edx = R32(c.eax);  // 006C18FB mov edx, [eax]
    Push(c, c.ecx);  // 006C18FD push ecx
    c.ecx = c.esp;  // 006C18FE mov ecx, esp
    c.eax = c.esp + 0x14u;  // 006C1900 lea eax, [esp+0x14]
    W32(c.esp + 0x50u, c.esp);  // 006C1904 mov [esp+0x50], esp
    Push(c, c.eax);  // 006C1908 push eax
    W32(c.ecx, c.edx);  // 006C1909 mov [ecx], edx
    CallAt(c, 0x0019BA60, 0x006C1910);  // 006C190B call 0x0019BA60
    c.ebp = R32(c.esp + 0xDCu);  // 006C1910 mov ebp, [esp+0xDC]
    c.esp = c.esp + 0x8u;  // 006C1917 add esp, 0x08
    c.esi = c.esi + 1u;  // 006C191A inc esi
    c.ebx = c.ebx + 0x4u;  // 006C191B add ebx, 0x04
    goto loc_006C1820;  // 006C191E jmp 0x006C1820
loc_006C1923:
    c.eax = R32(c.esp + 0x24u);  // 006C1923 mov eax, [esp+0x24]
    if (int32_t(c.eax) <= 0) goto loc_006C1A2A;  // 006C1929 jle 0x006C1A2A
    c.ebx = 0u;  // 006C192F xor ebx, ebx
    c.esi = 0x1u;  // 006C1931 mov esi, 0x01
loc_006C1936:
    c.ecx = R32(c.esp + 0x24u);  // 006C1936 mov ecx, [esp+0x24]
    c.eax = c.esi - 0x1u;  // 006C193A lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 006C193F jnb 0x006C194A
        c.ecx = R32(c.esp + 0x1Cu);  // 006C1941 mov ecx, [esp+0x1C]
        c.ebp = c.ebx + c.ecx * 1;  // 006C1945 lea ebp, [ebx+ecx*1]
        goto loc_006C195F;  // 006C1948 jmp 0x006C195F
    }
    c.edx = c.esi + 0x3u;  // 006C194A lea edx, [esi+0x03]
    Push(c, c.edx);  // 006C194D push edx
    Push(c, c.esi);  // 006C194E push esi
    c.ecx = c.esp + 0x24u;  // 006C194F lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006C1958);  // 006C1953 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006C1958 mov eax, [esp+0x1C]
    c.ebp = c.ebx + c.eax * 1;  // 006C195C lea ebp, [ebx+eax*1]
loc_006C195F:
    c.eax = c.ebp;  // 006C195F mov eax, ebp
    c.edi = R32(c.eax);  // 006C1961 mov edi, [eax]
    Push(c, 0x28u);  // 006C1963 push 0x28
    CallAt(c, R32(0x922928u), 0x006C196B);  // 006C1965 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C196B add esp, 0x04
    if (c.eax != 0) {  // 006C1970 jz 0x006C19B8
        c.ecx = R32(c.esp + 0x34u);  // 006C1972 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x48u);  // 006C1976 mov edx, [esp+0x48]
        W32(c.eax, 0x7F4B18u);  // 006C197A mov dword ptr [eax], 0x7F4B18
        W32(c.eax + 0x4u, 0x6C0980u);  // 006C1980 mov dword ptr [eax+0x04], 0x6C0980
        W32(c.eax + 0x8u, c.edi);  // 006C1987 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 006C198A mov [eax+0x0C], ecx
        c.ecx = R32(c.esp + 0x50u);  // 006C198D mov ecx, [esp+0x50]
        W32(c.eax + 0x10u, c.edx);  // 006C1991 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x40u);  // 006C1994 mov edx, [esp+0x40]
        W32(c.eax + 0x14u, c.ecx);  // 006C1998 mov [eax+0x14], ecx
        c.ecx = R32(c.esp + 0x58u);  // 006C199B mov ecx, [esp+0x58]
        W32(c.eax + 0x18u, c.edx);  // 006C199F mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x54u);  // 006C19A2 mov edx, [esp+0x54]
        W32(c.eax + 0x1Cu, c.ecx);  // 006C19A6 mov [eax+0x1C], ecx
        c.ecx = R32(c.esp + 0xD4u);  // 006C19A9 mov ecx, [esp+0xD4]
        W32(c.eax + 0x20u, c.edx);  // 006C19B0 mov [eax+0x20], edx
        W32(c.eax + 0x24u, c.ecx);  // 006C19B3 mov [eax+0x24], ecx
        goto loc_006C19BA;  // 006C19B6 jmp 0x006C19BA
    }
    c.eax = 0u;  // 006C19B8 xor eax, eax
loc_006C19BA:
    Push(c, 0x0u);  // 006C19BA push 0x00
    Push(c, c.eax);  // 006C19BC push eax
    Push(c, c.edi);  // 006C19BD push edi
    Push(c, 0x0u);  // 006C19BE push 0x00
    Push(c, 0x0u);  // 006C19C0 push 0x00
    Push(c, 0x0u);  // 006C19C2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C19CA);  // 006C19C4 call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 006C19CA mov ecx, [esp+0x3C]
    c.eax = c.esi - 0x1u;  // 006C19CE lea eax, [esi-0x01]
    c.esp = c.esp + 0x18u;  // 006C19D1 add esp, 0x18
    if (c.eax < c.ecx) {  // 006C19D6 jnb 0x006C19DC
        c.eax = c.ebp;  // 006C19D8 mov eax, ebp
        goto loc_006C19F0;  // 006C19DA jmp 0x006C19F0
    }
    c.edx = c.esi + 0x3u;  // 006C19DC lea edx, [esi+0x03]
    Push(c, c.edx);  // 006C19DF push edx
    Push(c, c.esi);  // 006C19E0 push esi
    c.ecx = c.esp + 0x24u;  // 006C19E1 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006C19EA);  // 006C19E5 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006C19EA mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebx;  // 006C19EE add eax, ebx
loc_006C19F0:
    c.ecx = R32(c.eax);  // 006C19F0 mov ecx, [eax]
    Push(c, 0x3E800000u);  // 006C19F2 push 0x3E800000
    Push(c, 0x3D4CCCCDu);  // 006C19F7 push 0x3D4CCCCD
    W32(c.esp + 0x34u, c.ecx);  // 006C19FC mov [esp+0x34], ecx
    CallAt(c, R32(0x922238u), 0x006C1A06);  // 006C1A00 call [0x00922238]
    FstpF(c, c.esp + 0x30u);  // 006C1A06 fstp [esp+0x30]
    c.edx = R32(c.esp + 0x30u);  // 006C1A0A mov edx, [esp+0x30]
    Push(c, c.edx);  // 006C1A0E push edx
    CallAt(c, 0x0011E4F0, 0x006C1A14);  // 006C1A0F call 0x0011E4F0
    c.ecx = R32(c.esp + 0x30u);  // 006C1A14 mov ecx, [esp+0x30]
    c.esp = c.esp + 0xCu;  // 006C1A18 add esp, 0x0C
    c.esi = c.esi + 1u;  // 006C1A1B inc esi
    c.eax = c.esi - 0x1u;  // 006C1A1C lea eax, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 006C1A1F add ebx, 0x04
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_006C1936;  // 006C1A24 jl 0x006C1936
loc_006C1A2A:
    Push(c, 0x3F000000u);  // 006C1A2A push 0x3F000000
    Push(c, 0x3DCCCCCDu);  // 006C1A2F push 0x3DCCCCCD
loc_006C1A34:
    CallAt(c, R32(0x922238u), 0x006C1A3A);  // 006C1A34 call [0x00922238]
    FstpF(c, c.esp + 0x30u);  // 006C1A3A fstp [esp+0x30]
    c.ecx = R32(c.esp + 0x30u);  // 006C1A3E mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 006C1A42 push ecx
    CallAt(c, 0x0011E4F0, 0x006C1A48);  // 006C1A43 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006C1A48 add esp, 0x0C
    goto loc_006C16FB;  // 006C1A4B jmp 0x006C16FB
loc_006C1A50:
    c.edx = R32(c.esp + 0x18u);  // 006C1A50 mov edx, [esp+0x18]
    Push(c, c.edx);  // 006C1A54 push edx
    CallAt(c, R32(0x92222Cu), 0x006C1A5B);  // 006C1A55 call [0x0092222C]
    c.esi = c.eax;  // 006C1A5B mov esi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 006C1A5D mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 006C1A61 add esp, 0x04
    if (c.esi >= c.eax) {  // 006C1A66 jb 0x006C1A79
        c.ecx = c.esi + 0x4u;  // 006C1A68 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 006C1A6B push ecx
        c.edx = c.esi + 0x1u;  // 006C1A6C lea edx, [esi+0x01]
        Push(c, c.edx);  // 006C1A6F push edx
        c.ecx = c.esp + 0x18u;  // 006C1A70 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x006C1A79);  // 006C1A74 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x10u);  // 006C1A79 mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0x54u);  // 006C1A7D mov edx, [esp+0x54]
    Push(c, c.ebp);  // 006C1A81 push ebp
    Push(c, c.edx);  // 006C1A82 push edx
    c.edx = R32(c.esp + 0x48u);  // 006C1A83 mov edx, [esp+0x48]
    c.edi = c.esi * 4;  // 006C1A87 lea edi, [esi*4]
    c.ecx = c.edi + c.eax * 1;  // 006C1A8E lea ecx, [edi+eax*1]
    c.eax = R32(c.esp + 0x60u);  // 006C1A91 mov eax, [esp+0x60]
    Push(c, c.eax);  // 006C1A95 push eax
    c.eax = R32(c.esp + 0x5Cu);  // 006C1A96 mov eax, [esp+0x5C]
    Push(c, c.edx);  // 006C1A9A push edx
    c.edx = R32(c.esp + 0x58u);  // 006C1A9B mov edx, [esp+0x58]
    Push(c, c.eax);  // 006C1A9F push eax
    c.eax = R32(c.esp + 0x48u);  // 006C1AA0 mov eax, [esp+0x48]
    Push(c, c.edx);  // 006C1AA4 push edx
    Push(c, c.eax);  // 006C1AA5 push eax
    Push(c, c.ecx);  // 006C1AA6 push ecx
    c.ecx = R32(c.ecx);  // 006C1AA7 mov ecx, [ecx]
    c.eax = c.esp;  // 006C1AA9 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 006C1AAB mov [esp+0x6C], esp
    W32(c.eax, c.ecx);  // 006C1AAF mov [eax], ecx
    CallAt(c, 0x006C0980, 0x006C1AB6);  // 006C1AB1 call 0x006C0980
    c.eax = R32(c.esp + 0x38u);  // 006C1AB6 mov eax, [esp+0x38]
    c.esp = c.esp + 0x20u;  // 006C1ABA add esp, 0x20
    if (c.esi < c.eax) {  // 006C1ABF jnb 0x006C1ACA
        c.edx = R32(c.esp + 0x10u);  // 006C1AC1 mov edx, [esp+0x10]
        c.eax = c.edi + c.edx * 1;  // 006C1AC5 lea eax, [edi+edx*1]
        goto loc_006C1AE0;  // 006C1AC8 jmp 0x006C1AE0
    }
    c.eax = c.esi + 0x4u;  // 006C1ACA lea eax, [esi+0x04]
    Push(c, c.eax);  // 006C1ACD push eax
    c.esi = c.esi + 1u;  // 006C1ACE inc esi
    Push(c, c.esi);  // 006C1ACF push esi
    c.ecx = c.esp + 0x18u;  // 006C1AD0 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x006C1AD9);  // 006C1AD4 call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 006C1AD9 mov ecx, [esp+0x10]
    c.eax = c.edi + c.ecx * 1;  // 006C1ADD lea eax, [edi+ecx*1]
loc_006C1AE0:
    c.edx = R32(c.eax);  // 006C1AE0 mov edx, [eax]
    c.esi = R32(0x921F94u);  // 006C1AE2 mov esi, [0x00921F94]
    c.eax = c.esp + 0xD4u;  // 006C1AE8 lea eax, [esp+0xD4]
    Push(c, c.eax);  // 006C1AEF push eax
    c.ecx = c.esp + 0x40u;  // 006C1AF0 lea ecx, [esp+0x40]
    c.esi = c.esi + 0x938u;  // 006C1AF4 add esi, 0x938
    Push(c, c.ecx);  // 006C1AFA push ecx
    c.ecx = c.esi;  // 006C1AFB mov ecx, esi
    W32(c.esp + 0x34u, c.edx);  // 006C1AFD mov [esp+0x34], edx
    CallAt(c, 0x0045E6D0, 0x006C1B06);  // 006C1B01 call 0x0045E6D0
    c.eax = R32(c.esp + 0x3Cu);  // 006C1B06 mov eax, [esp+0x3C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006C1B0D jnz 0x006C1B37
        c.edx = R32(0x922EC0u);  // 006C1B0F mov edx, [0x00922EC0]
        c.eax = c.esp + 0x70u;  // 006C1B15 lea eax, [esp+0x70]
        Push(c, c.eax);  // 006C1B19 push eax
        c.ecx = c.esp + 0xA4u;  // 006C1B1A lea ecx, [esp+0xA4]
        Push(c, c.ecx);  // 006C1B21 push ecx
        c.ecx = c.esi;  // 006C1B22 mov ecx, esi
        W32(c.esp + 0x78u, c.ebp);  // 006C1B24 mov [esp+0x78], ebp
        W32(c.esp + 0x7Cu, c.edx);  // 006C1B28 mov [esp+0x7C], edx
        CallAt(c, 0x004608A0, 0x006C1B31);  // 006C1B2C call 0x004608A0
        c.eax = R32(c.eax);  // 006C1B31 mov eax, [eax]
        W32(c.esp + 0x3Cu, c.eax);  // 006C1B33 mov [esp+0x3C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 006C1B37 mov edi, [eax+0x0C]
    c.esi = R32(0x921F94u);  // 006C1B3A mov esi, [0x00921F94]
    c.edx = c.esp + 0xD4u;  // 006C1B40 lea edx, [esp+0xD4]
    Push(c, c.edx);  // 006C1B47 push edx
    c.eax = c.esp + 0x34u;  // 006C1B48 lea eax, [esp+0x34]
    c.esi = c.esi + 0x8DCu;  // 006C1B4C add esi, 0x8DC
    Push(c, c.eax);  // 006C1B52 push eax
    c.ecx = c.esi;  // 006C1B53 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006C1B5A);  // 006C1B55 call 0x0045E6D0
    c.eax = R32(c.esp + 0x30u);  // 006C1B5A mov eax, [esp+0x30]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006C1B61 jnz 0x006C1B8B
        c.ecx = R32(0x922EC0u);  // 006C1B63 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x68u;  // 006C1B69 lea edx, [esp+0x68]
        Push(c, c.edx);  // 006C1B6D push edx
        c.eax = c.esp + 0x94u;  // 006C1B6E lea eax, [esp+0x94]
        W32(c.esp + 0x70u, c.ecx);  // 006C1B75 mov [esp+0x70], ecx
        Push(c, c.eax);  // 006C1B79 push eax
        c.ecx = c.esi;  // 006C1B7A mov ecx, esi
        W32(c.esp + 0x70u, c.ebp);  // 006C1B7C mov [esp+0x70], ebp
        CallAt(c, 0x004608A0, 0x006C1B85);  // 006C1B80 call 0x004608A0
        c.eax = R32(c.eax);  // 006C1B85 mov eax, [eax]
        W32(c.esp + 0x30u, c.eax);  // 006C1B87 mov [esp+0x30], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 006C1B8B mov eax, [eax+0x0C]
    c.esp = c.esp - 0x8u;  // 006C1B8E sub esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 006C1B91 cvtsi2ss xmm0, edi
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006C1B95 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006C1B9B cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 006C1B9F movss [esp], xmm0
    goto loc_006C1A34;  // 006C1BA4 jmp 0x006C1A34
}

// BroLvl_omaha_beach_EnteringWarehouse_WaitOnObjectLoop_6C9C50 (006C9C50): a piece of BroLvl_omaha_beach_EnteringWarehouse (+0xC00); the texts targetname, depot_skip, warehouse_door, omaha_beach_depot, omaha_beach_zone10, omaha_beach_zone12, warehouse_kelly, Cpl. Kelly, kelly; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, Scr_WaitTill, BroScr_Exploder, Scr_GetArgStrings, DynArray_Resize, ScriptString_Copy, DynArray_PushBack, BroLvl_omaheach_DeleteBunkers, BroLvl_omaha_beach_RunOn_6C56C0, Scr_Free; the script interface's 0x9221CC, 0x922AB8, 0x92249C, 0x922574, 0x922494, 0x9224A4, 0x9221C4, 0x922520, 0x922D2C, 0x922C44, 0x922928, 0x92216C, 0x922D24, 0x922C8C, 0x92268C, 0x9221A4; a loop; an SEH frame
void BroLvl_omaha_beach_EnteringWarehouse_WaitOnObjectLoop_6C9C50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006C9C50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006C9C56 push 0xFFFFFFFF
    Push(c, 0x35EE90u);  // 006C9C58 push 0x35EE90
    Push(c, c.eax);  // 006C9C5D push eax
    c.eax = R32(0x921F94u);  // 006C9C5E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006C9C63 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x844u);  // 006C9C6A mov ecx, [eax+0x844]
    c.esp = c.esp - 0x20u;  // 006C9C70 sub esp, 0x20
    ua = c.ecx; ub = 0x6u;
    Push(c, c.ebx);  // 006C9C76 push ebx
    Push(c, c.ebp);  // 006C9C77 push ebp
    Push(c, c.esi);  // 006C9C78 push esi
    Push(c, c.edi);  // 006C9C79 push edi
    if (ua != ub) goto loc_006CA0F6;  // 006C9C7A jnz 0x006CA0F6
    Push(c, 0x82DDA8u);  // 006C9C80 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006C9C85 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C9C8E);  // 006C9C89 call 0x0011EB50
    c.edi = 0u;  // 006C9C8E xor edi, edi
    Push(c, 0x818560u);  // 006C9C90 push 0x818560
    c.ecx = c.esp + 0x14u;  // 006C9C95 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 006C9C99 mov [esp+0x3C], edi
    CallAt(c, 0x0011EB50, 0x006C9CA2);  // 006C9C9D call 0x0011EB50
    Push(c, c.edi);  // 006C9CA2 push edi
    Push(c, c.edi);  // 006C9CA3 push edi
    c.ecx = c.esp + 0x1Cu;  // 006C9CA4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006C9CA8 push ecx
    c.edx = c.esp + 0x1Cu;  // 006C9CA9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006C9CAD push edx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 006C9CAE mov byte ptr [esp+0x48], 0x01
    CallAt(c, R32(0x9221CCu), 0x006C9CB9);  // 006C9CB3 call [0x009221CC]
    c.esi = c.eax;  // 006C9CB9 mov esi, eax
    c.esp = c.esp + 0x10u;  // 006C9CBB add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006C9CC1 lea ecx, [esp+0x10]
    if (c.esi == 0xFFFFFFFFu) c.esi = c.edi;  // 006C9CC5 cmovz esi, edi (flags of 006C9CBE cmp esi, 0xFFFFFFFF)
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 006C9CC8 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x006C9CD2);  // 006C9CCD call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006C9CD2 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 006C9CD6 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C9CE3);  // 006C9CDE call 0x0011D640
    c.eax = c.esp + 0x24u;  // 006C9CE3 lea eax, [esp+0x24]
    Push(c, c.esi);  // 006C9CE7 push esi
    Push(c, c.eax);  // 006C9CE8 push eax
    CallAt(c, R32(0x922AB8u), 0x006C9CEF);  // 006C9CE9 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006C9CEF mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006C9CF1 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006C9CF4 mov eax, [eax+0x08]
    Push(c, c.eax);  // 006C9CF7 push eax
    Push(c, c.edx);  // 006C9CF8 push edx
    Push(c, c.ecx);  // 006C9CF9 push ecx
    CallAt(c, R32(0x92249Cu), 0x006C9D00);  // 006C9CFA call [0x0092249C]
    Push(c, c.eax);  // 006C9D00 push eax
    CallAt(c, 0x0011E780, 0x006C9D06);  // 006C9D01 call 0x0011E780
    c.eax = R32(0x921F94u);  // 006C9D06 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006C9D0B add esp, 0x18
    if (c.eax != c.edi) {  // 006C9D10 jz 0x006C9D17
        c.ecx = c.eax + 0x4u;  // 006C9D12 lea ecx, [eax+0x04]
        goto loc_006C9D19;  // 006C9D15 jmp 0x006C9D19
    }
    c.ecx = 0u;  // 006C9D17 xor ecx, ecx
loc_006C9D19:
    c.eax = 0xB88FDB9Cu;  // 006C9D19 mov eax, 0xB88FDB9C
    Push(c, c.eax);  // 006C9D1E push eax
    Push(c, c.ecx);  // 006C9D1F push ecx
    c.ecx = R32(c.ecx);  // 006C9D20 mov ecx, [ecx]
    c.eax = c.esp;  // 006C9D22 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006C9D24 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006C9D28 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006C9D2F);  // 006C9D2A call 0x0011E570
    c.eax = R32(0x921F94u);  // 006C9D2F mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006C9D34 add esp, 0x08
    if (c.eax != c.edi) {  // 006C9D39 jz 0x006C9D40
        c.ecx = c.eax + 0x4u;  // 006C9D3B lea ecx, [eax+0x04]
        goto loc_006C9D42;  // 006C9D3E jmp 0x006C9D42
    }
    c.ecx = 0u;  // 006C9D40 xor ecx, ecx
loc_006C9D42:
    Push(c, c.ecx);  // 006C9D42 push ecx
    c.eax = c.esp;  // 006C9D43 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006C9D45 mov [esp+0x18], esp
    W32(c.eax, 0x258u);  // 006C9D49 mov dword ptr [eax], 0x258
    c.edx = R32(c.ecx);  // 006C9D4F mov edx, [ecx]
    Push(c, c.ecx);  // 006C9D51 push ecx
    c.eax = c.esp;  // 006C9D52 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006C9D54 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 006C9D58 mov [eax], edx
    CallAt(c, 0x001A9BF0, 0x006C9D5F);  // 006C9D5A call 0x001A9BF0
    c.esp = c.esp + 0x8u;  // 006C9D5F add esp, 0x08
    W32(c.esp + 0x18u, c.edi);  // 006C9D62 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006C9D66 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 006C9D6A mov [esp+0x20], edi
    c.ebx = 0x2u;  // 006C9D6E mov ebx, 0x02
    Push(c, 0x816FCCu);  // 006C9D73 push 0x816FCC
    c.ecx = c.esp + 0x18u;  // 006C9D78 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.ebx);  // 006C9D7C mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x006C9D85);  // 006C9D80 call 0x0011EB50
    Push(c, c.edi);  // 006C9D85 push edi
    c.ecx = c.esp + 0x1Cu;  // 006C9D86 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006C9D8A push ecx
    c.eax = 0xD786B4Cu;  // 006C9D8B mov eax, 0xD786B4C
    Push(c, c.eax);  // 006C9D90 push eax
    c.edx = c.esp + 0x20u;  // 006C9D91 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006C9D95 push edx
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 006C9D96 mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011F5D0, 0x006C9DA0);  // 006C9D9B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006C9DA0 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006C9DA3 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006C9DA7 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006C9DB0);  // 006C9DAB call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 006C9DB0 mov eax, [esp+0x20]
    c.ecx = 0u;  // 006C9DB4 xor ecx, ecx
    c.esi = 0u;  // 006C9DB6 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 006C9DBA setnle cl
    if (c.ecx == c.edi) goto loc_006C9E02;  // 006C9DBF jz 0x006C9E02
loc_006C9DC1:
    if (c.esi < c.eax) {  // 006C9DC3 jnb 0x006C9DCE
        c.eax = R32(c.esp + 0x18u);  // 006C9DC5 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 006C9DC9 lea eax, [eax+esi*4]
        goto loc_006C9DE6;  // 006C9DCC jmp 0x006C9DE6
    }
    c.eax = c.esi + 0x1u;  // 006C9DCE lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006C9DD1 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006C9DD4 push ecx
    Push(c, c.eax);  // 006C9DD5 push eax
    c.ecx = c.esp + 0x20u;  // 006C9DD6 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006C9DDF);  // 006C9DDA call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 006C9DDF mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 006C9DE3 lea eax, [edx+esi*4]
loc_006C9DE6:
    c.eax = R32(c.eax);  // 006C9DE6 mov eax, [eax]
    Push(c, c.eax);  // 006C9DE8 push eax
    CallAt(c, R32(0x922574u), 0x006C9DEF);  // 006C9DE9 call [0x00922574]
    c.eax = R32(c.esp + 0x24u);  // 006C9DEF mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006C9DF3 add esp, 0x04
    c.esi = c.esi + 1u;  // 006C9DF6 inc esi
    c.ecx = 0u;  // 006C9DF7 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006C9DFB setl cl
    if (c.ecx != c.edi) goto loc_006C9DC1;  // 006C9E00 jnz 0x006C9DC1
loc_006C9E02:
    Push(c, 0x8184FCu);  // 006C9E02 push 0x8184FC
    c.ecx = c.esp + 0x18u;  // 006C9E07 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C9E10);  // 006C9E0B call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 006C9E10 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006C9E14 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 006C9E15 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x922494u), 0x006C9E20);  // 006C9E1A call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006C9E20 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006C9E23 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006C9E27 mov esi, eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006C9E29 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006C9E32);  // 006C9E2D call 0x0011D640
    Push(c, 0x8164CCu);  // 006C9E32 push 0x8164CC
    c.ecx = c.esp + 0x18u;  // 006C9E37 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C9E40);  // 006C9E3B call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 006C9E40 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006C9E44 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 006C9E45 mov byte ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x922494u), 0x006C9E50);  // 006C9E4A call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006C9E50 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006C9E53 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 006C9E57 mov edi, eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006C9E59 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006C9E62);  // 006C9E5D call 0x0011D640
    Push(c, 0x8164B8u);  // 006C9E62 push 0x8164B8
    c.ecx = c.esp + 0x18u;  // 006C9E67 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C9E70);  // 006C9E6B call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 006C9E70 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006C9E74 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x6u));  // 006C9E75 mov byte ptr [esp+0x3C], 0x06
    CallAt(c, R32(0x922494u), 0x006C9E80);  // 006C9E7A call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006C9E80 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006C9E83 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006C9E87 mov ebp, eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006C9E89 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006C9E92);  // 006C9E8D call 0x0011D640
    Push(c, 0x0u);  // 006C9E92 push 0x00
    Push(c, c.esi);  // 006C9E94 push esi
    CallAt(c, R32(0x9224A4u), 0x006C9E9B);  // 006C9E95 call [0x009224A4]
    Push(c, c.esi);  // 006C9E9B push esi
    CallAt(c, 0x0011E780, 0x006C9EA1);  // 006C9E9C call 0x0011E780
    Push(c, 0x0u);  // 006C9EA1 push 0x00
    Push(c, c.edi);  // 006C9EA3 push edi
    CallAt(c, R32(0x9224A4u), 0x006C9EAA);  // 006C9EA4 call [0x009224A4]
    Push(c, c.edi);  // 006C9EAA push edi
    CallAt(c, 0x0011E780, 0x006C9EB0);  // 006C9EAB call 0x0011E780
    Push(c, 0x0u);  // 006C9EB0 push 0x00
    Push(c, c.ebp);  // 006C9EB2 push ebp
    CallAt(c, R32(0x9224A4u), 0x006C9EB9);  // 006C9EB3 call [0x009224A4]
    Push(c, c.ebp);  // 006C9EB9 push ebp
    CallAt(c, 0x0011E780, 0x006C9EBF);  // 006C9EBA call 0x0011E780
    c.esp = c.esp + 0x24u;  // 006C9EBF add esp, 0x24
    Push(c, 0x816504u);  // 006C9EC2 push 0x816504
    c.ecx = c.esp + 0x18u;  // 006C9EC7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C9ED0);  // 006C9ECB call 0x0011EB50
    Push(c, 0x0u);  // 006C9ED0 push 0x00
    Push(c, 0x0u);  // 006C9ED2 push 0x00
    Push(c, 0x0u);  // 006C9ED4 push 0x00
    c.eax = c.esp + 0x20u;  // 006C9ED6 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006C9EDA push 0xD786B4C
    Push(c, c.eax);  // 006C9EDF push eax
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 006C9EE0 mov byte ptr [esp+0x4C], 0x07
    CallAt(c, R32(0x9221C4u), 0x006C9EEB);  // 006C9EE5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C9EEB add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006C9EEE lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006C9EF2 mov esi, eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006C9EF4 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006C9EFD);  // 006C9EF8 call 0x0011D640
    Push(c, 0x0u);  // 006C9EFD push 0x00
    Push(c, c.esi);  // 006C9EFF push esi
    CallAt(c, R32(0x922520u), 0x006C9F06);  // 006C9F00 call [0x00922520]
    c.ecx = R32(0x921F94u);  // 006C9F06 mov ecx, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006C9F0C add esp, 0x08
    W32(c.ecx + 0x840u, c.eax);  // 006C9F0F mov [ecx+0x840], eax
    Push(c, 0x7F5FBCu);  // 006C9F15 push 0x7F5FBC
    c.ecx = c.esp + 0x18u;  // 006C9F1A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C9F23);  // 006C9F1E call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006C9F23 mov esi, [0x00921F94]
    Push(c, c.ecx);  // 006C9F29 push ecx
    c.edx = c.esp + 0x18u;  // 006C9F2A lea edx, [esp+0x18]
    c.ecx = c.esp;  // 006C9F2E mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006C9F30 mov [esp+0x14], esp
    Push(c, c.edx);  // 006C9F34 push edx
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 006C9F35 mov byte ptr [esp+0x40], 0x08
    c.esi = c.esi + 0x840u;  // 006C9F3A add esi, 0x840
    CallAt(c, 0x0011D5E0, 0x006C9F45);  // 006C9F40 call 0x0011D5E0
    c.eax = R32(c.esi);  // 006C9F45 mov eax, [esi]
    Push(c, c.eax);  // 006C9F47 push eax
    CallAt(c, R32(0x922D2Cu), 0x006C9F4E);  // 006C9F48 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 006C9F4E add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006C9F51 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006C9F55 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006C9F5E);  // 006C9F59 call 0x0011D640
    Push(c, 0x7F6024u);  // 006C9F5E push 0x7F6024
    c.ecx = c.esp + 0x18u;  // 006C9F63 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C9F6C);  // 006C9F67 call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006C9F6C mov esi, [0x00921F94]
    Push(c, c.ecx);  // 006C9F72 push ecx
    c.edx = c.esp + 0x18u;  // 006C9F73 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 006C9F77 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006C9F79 mov [esp+0x14], esp
    Push(c, c.edx);  // 006C9F7D push edx
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 006C9F7E mov byte ptr [esp+0x40], 0x09
    c.esi = c.esi + 0x840u;  // 006C9F83 add esi, 0x840
    CallAt(c, 0x0011D5E0, 0x006C9F8E);  // 006C9F89 call 0x0011D5E0
    c.eax = R32(c.esi);  // 006C9F8E mov eax, [esi]
    Push(c, c.eax);  // 006C9F90 push eax
    CallAt(c, R32(0x922C44u), 0x006C9F97);  // 006C9F91 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006C9F97 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006C9F9A lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006C9F9E mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006C9FA7);  // 006C9FA2 call 0x0011D640
    c.eax = R32(0x922EC0u);  // 006C9FA7 mov eax, [0x00922EC0]
    c.ecx = R32(0x921F94u);  // 006C9FAC mov ecx, [0x00921F94]
    LoadSS(c, 0, R32(0x922EACu));  // 006C9FB2 movss xmm0, dword ptr [0x00922EAC]
    c.esi = R32(c.ecx + 0x840u);  // 006C9FBA mov esi, [ecx+0x840]
    Push(c, 0x1Cu);  // 006C9FC0 push 0x1C
    c.edi = c.eax;  // 006C9FC2 mov edi, eax
    c.ebx = c.eax;  // 006C9FC4 mov ebx, eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006C9FC6 movss [esp+0x18], xmm0
    c.ebp = c.eax;  // 006C9FCC mov ebp, eax
    CallAt(c, R32(0x922928u), 0x006C9FD4);  // 006C9FCE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C9FD4 add esp, 0x04
    if (c.eax != 0) {  // 006C9FD9 jz 0x006C9FFD
        c.edx = R32(c.esp + 0x14u);  // 006C9FDB mov edx, [esp+0x14]
        W32(c.eax, 0x7F49F8u);  // 006C9FDF mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 006C9FE5 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 006C9FEC mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 006C9FEF mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.edx);  // 006C9FF2 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ebx);  // 006C9FF5 mov [eax+0x14], ebx
        W32(c.eax + 0x18u, c.edi);  // 006C9FF8 mov [eax+0x18], edi
        goto loc_006C9FFF;  // 006C9FFB jmp 0x006C9FFF
    }
    c.eax = 0u;  // 006C9FFD xor eax, eax
loc_006C9FFF:
    Push(c, 0x0u);  // 006C9FFF push 0x00
    Push(c, c.eax);  // 006CA001 push eax
    Push(c, c.esi);  // 006CA002 push esi
    Push(c, 0x0u);  // 006CA003 push 0x00
    Push(c, 0x0u);  // 006CA005 push 0x00
    Push(c, 0x0u);  // 006CA007 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CA00F);  // 006CA009 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CA00F mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x840u);  // 006CA014 mov ecx, [eax+0x840]
    Push(c, 0x0u);  // 006CA01A push 0x00
    Push(c, c.ecx);  // 006CA01C push ecx
    CallAt(c, R32(0x922D24u), 0x006CA023);  // 006CA01D call [0x00922D24]
    c.edx = R32(0x921F94u);  // 006CA023 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x840u);  // 006CA029 mov eax, [edx+0x840]
    Push(c, 0x49800000u);  // 006CA02F push 0x49800000
    Push(c, c.eax);  // 006CA034 push eax
    CallAt(c, R32(0x922C8Cu), 0x006CA03B);  // 006CA035 call [0x00922C8C]
    c.eax = R32(0x921F94u);  // 006CA03B mov eax, [0x00921F94]
    c.ecx = c.eax + 0x840u;  // 006CA040 lea ecx, [eax+0x840]
    c.esp = c.esp + 0x28u;  // 006CA046 add esp, 0x28
    Push(c, c.ecx);  // 006CA049 push ecx
    c.ecx = c.eax + 0xA3Cu;  // 006CA04A lea ecx, [eax+0xA3C]
    CallAt(c, 0x00015B50, 0x006CA055);  // 006CA050 call 0x00015B50
    c.eax = R32(0x921F94u);  // 006CA055 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x7F8u);  // 006CA05A mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x840u);  // 006CA060 mov eax, [eax+0x840]
    Push(c, c.ecx);  // 006CA066 push ecx
    Push(c, c.eax);  // 006CA067 push eax
    CallAt(c, R32(0x92268Cu), 0x006CA06E);  // 006CA068 call [0x0092268C]
    c.eax = R32(0x921F94u);  // 006CA06E mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006CA073 add esp, 0x08
    if (c.eax != 0) {  // 006CA078 jz 0x006CA07F
        c.ecx = c.eax + 0x4u;  // 006CA07A lea ecx, [eax+0x04]
        goto loc_006CA081;  // 006CA07D jmp 0x006CA081
    }
    c.ecx = 0u;  // 006CA07F xor ecx, ecx
loc_006CA081:
    c.edx = R32(c.ecx);  // 006CA081 mov edx, [ecx]
    Push(c, c.ecx);  // 006CA083 push ecx
    c.eax = c.esp;  // 006CA084 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006CA086 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 006CA08A mov [eax], edx
    CallAt(c, 0x006B4490, 0x006CA091);  // 006CA08C call 0x006B4490
    c.eax = R32(0x921F94u);  // 006CA091 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006CA096 add esp, 0x04
    if (c.eax != 0) {  // 006CA09B jz 0x006CA0A2
        c.ecx = c.eax + 0x4u;  // 006CA09D lea ecx, [eax+0x04]
        goto loc_006CA0A4;  // 006CA0A0 jmp 0x006CA0A4
    }
    c.ecx = 0u;  // 006CA0A2 xor ecx, ecx
loc_006CA0A4:
    Push(c, c.ecx);  // 006CA0A4 push ecx
    c.ecx = R32(c.ecx);  // 006CA0A5 mov ecx, [ecx]
    c.eax = c.esp;  // 006CA0A7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006CA0A9 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006CA0AD mov [eax], ecx
    CallAt(c, 0x006B4540, 0x006CA0B4);  // 006CA0AF call 0x006B4540
    c.esp = c.esp + 0x4u;  // 006CA0B4 add esp, 0x04
    CallAt(c, 0x006C56C0, 0x006CA0BC);  // 006CA0B7 call 0x006C56C0
    c.eax = R32(0x921F94u);  // 006CA0BC mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006CA0C3 jz 0x006CA0CA
        c.eax = c.eax + 0x4u;  // 006CA0C5 add eax, 0x04
        goto loc_006CA0CC;  // 006CA0C8 jmp 0x006CA0CC
    }
    c.eax = 0u;  // 006CA0CA xor eax, eax
loc_006CA0CC:
    c.eax = R32(c.eax);  // 006CA0CC mov eax, [eax]
    Push(c, 0x88BD9640u);  // 006CA0CE push 0x88BD9640
    Push(c, c.eax);  // 006CA0D3 push eax
    CallAt(c, R32(0x9221A4u), 0x006CA0DA);  // 006CA0D4 call [0x009221A4]
    c.eax = R32(c.esp + 0x20u);  // 006CA0DA mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 006CA0DE add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 006CA0E3 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua == 0) goto loc_006CA0F6;  // 006CA0EB jz 0x006CA0F6
    Push(c, c.eax);  // 006CA0ED push eax
    CallAt(c, 0x002F5E10, 0x006CA0F3);  // 006CA0EE call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006CA0F3 add esp, 0x04
loc_006CA0F6:
    c.ecx = R32(c.esp + 0x30u);  // 006CA0F6 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 006CA0FA pop edi
    c.esi = Pop(c);  // 006CA0FB pop esi
    c.ebp = Pop(c);  // 006CA0FC pop ebp
    W32(c.fs_base, c.ecx);  // 006CA0FD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006CA104 pop ebx
    c.esp = c.esp + 0x2Cu;  // 006CA105 add esp, 0x2C
    return Ret(c);  // 006CA108 ret
}

// BroLvl_omaha_beach_BarricadeRadio_WaitNotifyLoop_6CBF40 (006CBF40): the texts omaha_beach_zone07a, barricade_radio, blow_barricade, trigger, NEAR RADIO!!, kill_radio, RADIO DESTROYED!!, script_model, o_lvl_germanradio_d1, Radio_Explode, radio_dead, objective_complete_4, omaha_beach_zone06; calls ScriptString_FromText, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, ScrWait_NotifyName, ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScrCall_SendGameMessageBoldCStr_KASSPASS, Scr_WaitFrames, Scr_HashName, Scr_Free; the script interface's 0x922494, 0x922928, 0x92216C, 0x9221C4, 0x922B20, 0x9222F4, 0x922BA0, 0x922BA4, 0x922548, 0x9221DC, 0x922540, 0x9221A4, 0x9224A8; a loop; an SEH frame
void BroLvl_omaha_beach_BarricadeRadio_WaitNotifyLoop_6CBF40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006CBF40 push 0xFFFFFFFF
    Push(c, 0x35F00Au);  // 006CBF42 push 0x35F00A
    c.eax = R32(c.fs_base);  // 006CBF47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006CBF4D push eax
    W32(c.fs_base, c.esp);  // 006CBF4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 006CBF55 sub esp, 0x40
    Push(c, c.ebx);  // 006CBF58 push ebx
    Push(c, c.ebp);  // 006CBF59 push ebp
    c.ebp = 0u;  // 006CBF5A xor ebp, ebp
    Push(c, c.esi);  // 006CBF5C push esi
    Push(c, c.edi);  // 006CBF5D push edi
    W32(c.esp + 0x20u, c.ebp);  // 006CBF5E mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 006CBF62 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 006CBF66 mov [esp+0x28], ebp
    Push(c, 0x81964Cu);  // 006CBF6A push 0x81964C
    c.ecx = c.esp + 0x14u;  // 006CBF6F lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.ebp);  // 006CBF73 mov [esp+0x5C], ebp
    CallAt(c, 0x0011EB50, 0x006CBF7C);  // 006CBF77 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 006CBF7C lea eax, [esp+0x10]
    Push(c, c.eax);  // 006CBF80 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 006CBF81 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x922494u), 0x006CBF8C);  // 006CBF86 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006CBF8C add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006CBF8F lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 006CBF93 mov [esp+0x14], eax
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 006CBF97 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x006CBFA1);  // 006CBF9C call 0x0011D640
    Push(c, 0x817F34u);  // 006CBFA1 push 0x817F34
    c.ecx = c.esp + 0x14u;  // 006CBFA6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CBFAF);  // 006CBFAA call 0x0011EB50
    Push(c, c.ebp);  // 006CBFAF push ebp
    c.ecx = c.esp + 0x24u;  // 006CBFB0 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006CBFB4 push ecx
    c.eax = 0xD786B4Cu;  // 006CBFB5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006CBFBA push eax
    c.edx = c.esp + 0x1Cu;  // 006CBFBB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006CBFBF push edx
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 006CBFC0 mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011F5D0, 0x006CBFCA);  // 006CBFC5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006CBFCA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006CBFCD lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 006CBFD1 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x006CBFDB);  // 006CBFD6 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 006CBFDB mov eax, [esp+0x28]
    c.ecx = 0u;  // 006CBFDF xor ecx, ecx
    c.esi = 0u;  // 006CBFE1 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 006CBFE5 setnle cl
    if (c.ecx == c.ebp) goto loc_006CC056;  // 006CBFEA jz 0x006CC056
    c.ebx = 0x695160u;  // 006CBFEC mov ebx, 0x695160
loc_006CBFF1:
    if (c.esi < c.eax) {  // 006CBFF3 jnb 0x006CBFFE
        c.eax = R32(c.esp + 0x20u);  // 006CBFF5 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 006CBFF9 lea eax, [eax+esi*4]
        goto loc_006CC016;  // 006CBFFC jmp 0x006CC016
    }
    c.eax = c.esi + 0x1u;  // 006CBFFE lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006CC001 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006CC004 push ecx
    Push(c, c.eax);  // 006CC005 push eax
    c.ecx = c.esp + 0x28u;  // 006CC006 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006CC00F);  // 006CC00A call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006CC00F mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 006CC013 lea eax, [edx+esi*4]
loc_006CC016:
    c.edi = R32(c.eax);  // 006CC016 mov edi, [eax]
    Push(c, 0xCu);  // 006CC018 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CC020);  // 006CC01A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CC020 add esp, 0x04
    if (c.eax != c.ebp) {  // 006CC025 jz 0x006CC035
        W32(c.eax, 0x7F5BA0u);  // 006CC027 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 006CC02D mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 006CC030 mov [eax+0x08], edi
        goto loc_006CC037;  // 006CC033 jmp 0x006CC037
    }
    c.eax = 0u;  // 006CC035 xor eax, eax
loc_006CC037:
    Push(c, c.ebp);  // 006CC037 push ebp
    Push(c, c.eax);  // 006CC038 push eax
    Push(c, c.edi);  // 006CC039 push edi
    Push(c, c.ebp);  // 006CC03A push ebp
    Push(c, c.ebp);  // 006CC03B push ebp
    Push(c, c.ebp);  // 006CC03C push ebp
    CallAt(c, R32(0x92216Cu), 0x006CC043);  // 006CC03D call [0x0092216C]
    c.eax = R32(c.esp + 0x40u);  // 006CC043 mov eax, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 006CC047 add esp, 0x18
    c.esi = c.esi + 1u;  // 006CC04A inc esi
    c.ecx = 0u;  // 006CC04B xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006CC04F setl cl
    if (c.ecx != c.ebp) goto loc_006CBFF1;  // 006CC054 jnz 0x006CBFF1
loc_006CC056:
    Push(c, 0x8194D8u);  // 006CC056 push 0x8194D8
    c.ecx = c.esp + 0x14u;  // 006CC05B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CC064);  // 006CC05F call 0x0011EB50
    Push(c, c.ebp);  // 006CC064 push ebp
    Push(c, c.ebp);  // 006CC065 push ebp
    Push(c, c.ebp);  // 006CC066 push ebp
    c.eax = c.esp + 0x1Cu;  // 006CC067 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006CC06B push 0xD786B4C
    Push(c, c.eax);  // 006CC070 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 006CC071 mov byte ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x9221C4u), 0x006CC07C);  // 006CC076 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006CC07C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006CC07F lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006CC083 mov esi, eax
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 006CC085 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x006CC08F);  // 006CC08A call 0x0011D640
    Push(c, 0x83AA58u);  // 006CC08F push 0x83AA58
    Push(c, c.ecx);  // 006CC094 push ecx
    c.eax = c.esp;  // 006CC095 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006CC097 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006CC09B mov [eax], esi
    CallAt(c, 0x0011E750, 0x006CC0A2);  // 006CC09D call 0x0011E750
    Push(c, 0x81963Cu);  // 006CC0A2 push 0x81963C
    CallAt(c, 0x005B45B0, 0x006CC0AC);  // 006CC0A7 call 0x005B45B0
    c.esp = c.esp + 0xCu;  // 006CC0AC add esp, 0x0C
    Push(c, 0x817F44u);  // 006CC0AF push 0x817F44
    c.ecx = c.esp + 0x14u;  // 006CC0B4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CC0BD);  // 006CC0B8 call 0x0011EB50
    Push(c, c.ebp);  // 006CC0BD push ebp
    Push(c, c.ebp);  // 006CC0BE push ebp
    Push(c, c.ebp);  // 006CC0BF push ebp
    c.ecx = c.esp + 0x1Cu;  // 006CC0C0 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006CC0C4 push 0xD786B4C
    Push(c, c.ecx);  // 006CC0C9 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 006CC0CA mov byte ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x9221C4u), 0x006CC0D5);  // 006CC0CF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006CC0D5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006CC0D8 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006CC0DC mov esi, eax
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 006CC0DE mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x006CC0E8);  // 006CC0E3 call 0x0011D640
    Push(c, 0x83AA58u);  // 006CC0E8 push 0x83AA58
    Push(c, c.ecx);  // 006CC0ED push ecx
    c.eax = c.esp;  // 006CC0EE mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006CC0F0 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006CC0F4 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006CC0FB);  // 006CC0F6 call 0x0011E750
    Push(c, 0x819628u);  // 006CC0FB push 0x819628
    CallAt(c, 0x0052CD50, 0x006CC105);  // 006CC100 call 0x0052CD50
    c.edx = R32(c.esp + 0x34u);  // 006CC105 mov edx, [esp+0x34]
    c.eax = 0u;  // 006CC109 xor eax, eax
    c.esp = c.esp + 0xCu;  // 006CC10B add esp, 0x0C
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 006CC110 setnle al
    if (c.eax == c.ebp) goto loc_006CC2DD;  // 006CC115 jz 0x006CC2DD
    c.esi = 0x1u;  // 006CC11B mov esi, 0x01
loc_006CC120:
    Push(c, 0x83AB98u);  // 006CC120 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 006CC125 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CC12E);  // 006CC129 call 0x0011EB50
    c.eax = R32(c.esp + 0x28u);  // 006CC12E mov eax, [esp+0x28]
    c.ebx = c.esi - 0x1u;  // 006CC132 lea ebx, [esi-0x01]
    ua = c.ebx; ub = c.eax;
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 006CC137 mov byte ptr [esp+0x58], 0x05
    if (ua < ub) {  // 006CC13C jnb 0x006CC147
        c.edx = R32(c.esp + 0x20u);  // 006CC13E mov edx, [esp+0x20]
        c.eax = c.edx + c.ebp * 1;  // 006CC142 lea eax, [edx+ebp*1]
        goto loc_006CC15C;  // 006CC145 jmp 0x006CC15C
    }
    c.eax = c.esi + 0x3u;  // 006CC147 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006CC14A push eax
    Push(c, c.esi);  // 006CC14B push esi
    c.ecx = c.esp + 0x28u;  // 006CC14C lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006CC155);  // 006CC150 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 006CC155 mov ecx, [esp+0x20]
    c.eax = c.ecx + c.ebp * 1;  // 006CC159 lea eax, [ecx+ebp*1]
loc_006CC15C:
    c.edx = R32(c.eax);  // 006CC15C mov edx, [eax]
    Push(c, c.edx);  // 006CC15E push edx
    c.eax = c.esp + 0x3Cu;  // 006CC15F lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006CC163 push eax
    CallAt(c, R32(0x922B20u), 0x006CC16A);  // 006CC164 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006CC16A mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 006CC16C mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 006CC170 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 006CC173 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006CC177 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 006CC178 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 006CC17C mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006CC17F push 0x00
    c.edx = c.esp + 0x3Cu;  // 006CC181 lea edx, [esp+0x3C]
    W32(c.esp + 0x44u, c.eax);  // 006CC185 mov [esp+0x44], eax
    Push(c, c.edx);  // 006CC189 push edx
    c.eax = c.esp + 0x24u;  // 006CC18A lea eax, [esp+0x24]
    Push(c, c.eax);  // 006CC18E push eax
    CallAt(c, R32(0x9222F4u), 0x006CC195);  // 006CC18F call [0x009222F4]
    c.esp = c.esp + 0x18u;  // 006CC195 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006CC198 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006CC19C mov edi, eax
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 006CC19E mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x006CC1A8);  // 006CC1A3 call 0x0011D640
    if (c.ebx < R32(c.esp + 0x28u)) {  // 006CC1AC jnb 0x006CC1B7
        c.ecx = R32(c.esp + 0x20u);  // 006CC1AE mov ecx, [esp+0x20]
        c.eax = c.ecx + c.ebp * 1;  // 006CC1B2 lea eax, [ecx+ebp*1]
        goto loc_006CC1CB;  // 006CC1B5 jmp 0x006CC1CB
    }
    c.edx = c.esi + 0x3u;  // 006CC1B7 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006CC1BA push edx
    Push(c, c.esi);  // 006CC1BB push esi
    c.ecx = c.esp + 0x28u;  // 006CC1BC lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006CC1C5);  // 006CC1C0 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 006CC1C5 mov eax, [esp+0x20]
    c.eax = c.eax + c.ebp;  // 006CC1C9 add eax, ebp
loc_006CC1CB:
    c.ecx = R32(c.eax);  // 006CC1CB mov ecx, [eax]
    Push(c, c.ecx);  // 006CC1CD push ecx
    c.edx = c.esp + 0x48u;  // 006CC1CE lea edx, [esp+0x48]
    Push(c, c.edx);  // 006CC1D2 push edx
    CallAt(c, R32(0x922BA0u), 0x006CC1D9);  // 006CC1D3 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006CC1D9 mov edx, [eax]
    Push(c, c.ecx);  // 006CC1DB push ecx
    c.ecx = c.esp;  // 006CC1DC mov ecx, esp
    W32(c.ecx, c.edx);  // 006CC1DE mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006CC1E0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006CC1E3 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 006CC1E6 mov [ecx+0x04], edx
    Push(c, c.edi);  // 006CC1E9 push edi
    W32(c.ecx + 0x8u, c.eax);  // 006CC1EA mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x006CC1F3);  // 006CC1ED call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 006CC1F3 add esp, 0x10
    Push(c, 0x819610u);  // 006CC1F6 push 0x819610
    c.ecx = c.esp + 0x1Cu;  // 006CC1FB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006CC204);  // 006CC1FF call 0x0011EB50
    c.ecx = R32(c.esp + 0x14u);  // 006CC204 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 006CC208 push ecx
    c.edx = c.esp + 0x1Cu;  // 006CC209 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006CC20D push edx
    Push(c, c.edi);  // 006CC20E push edi
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 006CC20F mov byte ptr [esp+0x64], 0x06
    CallAt(c, R32(0x922548u), 0x006CC21A);  // 006CC214 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006CC21A add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 006CC21D lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 006CC221 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x006CC22B);  // 006CC226 call 0x0011D640
    Push(c, 0x0u);  // 006CC22B push 0x00
    CallAt(c, 0x0011E540, 0x006CC232);  // 006CC22D call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006CC232 add esp, 0x04
    Push(c, 0x813A6Cu);  // 006CC235 push 0x813A6C
    c.ecx = c.esp + 0x20u;  // 006CC23A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006CC243);  // 006CC23E call 0x0011EB50
    Push(c, 0x0u);  // 006CC243 push 0x00
    Push(c, 0x0u);  // 006CC245 push 0x00
    Push(c, 0x0u);  // 006CC247 push 0x00
    c.eax = c.esp + 0x28u;  // 006CC249 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006CC24D push eax
    Push(c, c.edi);  // 006CC24E push edi
    W8(c.esp + 0x6Cu, uint8_t(0x7u));  // 006CC24F mov byte ptr [esp+0x6C], 0x07
    CallAt(c, R32(0x9221DCu), 0x006CC25A);  // 006CC254 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006CC25A add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006CC25D lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 006CC261 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x006CC26B);  // 006CC266 call 0x0011D640
    if (c.ebx < R32(c.esp + 0x28u)) {  // 006CC26F jnb 0x006CC27A
        c.ecx = R32(c.esp + 0x20u);  // 006CC271 mov ecx, [esp+0x20]
        c.eax = c.ecx + c.ebp * 1;  // 006CC275 lea eax, [ecx+ebp*1]
        goto loc_006CC28E;  // 006CC278 jmp 0x006CC28E
    }
    c.edx = c.esi + 0x3u;  // 006CC27A lea edx, [esi+0x03]
    Push(c, c.edx);  // 006CC27D push edx
    Push(c, c.esi);  // 006CC27E push esi
    c.ecx = c.esp + 0x28u;  // 006CC27F lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006CC288);  // 006CC283 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 006CC288 mov eax, [esp+0x20]
    c.eax = c.eax + c.ebp;  // 006CC28C add eax, ebp
loc_006CC28E:
    c.eax = R32(c.eax);  // 006CC28E mov eax, [eax]
    Push(c, c.eax);  // 006CC290 push eax
    CallAt(c, R32(0x922540u), 0x006CC297);  // 006CC291 call [0x00922540]
    c.eax = R32(c.esp + 0x2Cu);  // 006CC297 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 006CC29B add esp, 0x04
    if (c.ebx < c.eax) {  // 006CC2A0 jnb 0x006CC2AB
        c.ecx = R32(c.esp + 0x20u);  // 006CC2A2 mov ecx, [esp+0x20]
        c.eax = c.ecx + c.ebp * 1;  // 006CC2A6 lea eax, [ecx+ebp*1]
        goto loc_006CC2BF;  // 006CC2A9 jmp 0x006CC2BF
    }
    c.edx = c.esi + 0x3u;  // 006CC2AB lea edx, [esi+0x03]
    Push(c, c.edx);  // 006CC2AE push edx
    Push(c, c.esi);  // 006CC2AF push esi
    c.ecx = c.esp + 0x28u;  // 006CC2B0 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006CC2B9);  // 006CC2B4 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 006CC2B9 mov eax, [esp+0x20]
    c.eax = c.eax + c.ebp;  // 006CC2BD add eax, ebp
loc_006CC2BF:
    c.esi = c.esi + 1u;  // 006CC2BF inc esi
    W32(c.eax, c.edi);  // 006CC2C0 mov [eax], edi
    c.edx = R32(c.esp + 0x28u);  // 006CC2C2 mov edx, [esp+0x28]
    c.eax = 0u;  // 006CC2C6 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 006CC2C8 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 006CC2CB lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 006CC2D0 setl al
    if (c.eax != 0) goto loc_006CC120;  // 006CC2D5 jnz 0x006CC120
    c.ebp = 0u;  // 006CC2DB xor ebp, ebp
loc_006CC2DD:
    c.eax = R32(0x921F94u);  // 006CC2DD mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006CC2E4 jz 0x006CC2EB
        c.esi = c.eax + 0x4u;  // 006CC2E6 lea esi, [eax+0x04]
        goto loc_006CC2ED;  // 006CC2E9 jmp 0x006CC2ED
    }
    c.esi = 0u;  // 006CC2EB xor esi, esi
loc_006CC2ED:
    c.edx = c.esp + 0x1Cu;  // 006CC2ED lea edx, [esp+0x1C]
    Push(c, 0x815D94u);  // 006CC2F1 push 0x815D94
    Push(c, c.edx);  // 006CC2F6 push edx
    CallAt(c, 0x0011D890, 0x006CC2FC);  // 006CC2F7 call 0x0011D890
    c.eax = R32(c.eax);  // 006CC2FC mov eax, [eax]
    c.ecx = R32(c.esi);  // 006CC2FE mov ecx, [esi]
    Push(c, c.eax);  // 006CC300 push eax
    Push(c, c.ecx);  // 006CC301 push ecx
    CallAt(c, R32(0x9221A4u), 0x006CC308);  // 006CC302 call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006CC308 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006CC30D add esp, 0x10
    if (c.eax != c.ebp) {  // 006CC312 jz 0x006CC319
        c.esi = c.eax + 0x4u;  // 006CC314 lea esi, [eax+0x04]
        goto loc_006CC31B;  // 006CC317 jmp 0x006CC31B
    }
    c.esi = 0u;  // 006CC319 xor esi, esi
loc_006CC31B:
    c.eax = c.esp + 0x1Cu;  // 006CC31B lea eax, [esp+0x1C]
    Push(c, 0x815CE4u);  // 006CC31F push 0x815CE4
    Push(c, c.eax);  // 006CC324 push eax
    CallAt(c, 0x0011D890, 0x006CC32A);  // 006CC325 call 0x0011D890
    c.eax = R32(c.eax);  // 006CC32A mov eax, [eax]
    c.ecx = R32(c.esi);  // 006CC32C mov ecx, [esi]
    Push(c, c.eax);  // 006CC32E push eax
    Push(c, c.ecx);  // 006CC32F push ecx
    CallAt(c, R32(0x9221A4u), 0x006CC336);  // 006CC330 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006CC336 add esp, 0x10
    Push(c, 0x816AECu);  // 006CC339 push 0x816AEC
    c.ecx = c.esp + 0x20u;  // 006CC33E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006CC347);  // 006CC342 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 006CC347 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006CC34B push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 006CC34C mov byte ptr [esp+0x5C], 0x08
    CallAt(c, R32(0x922494u), 0x006CC357);  // 006CC351 call [0x00922494]
    Push(c, c.eax);  // 006CC357 push eax
    CallAt(c, R32(0x9224A8u), 0x006CC35E);  // 006CC358 call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 006CC35E add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006CC361 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 006CC365 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x006CC36F);  // 006CC36A call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CC36F mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006CC376 jz 0x006CC37D
        c.eax = c.eax + 0x4u;  // 006CC378 add eax, 0x04
        goto loc_006CC37F;  // 006CC37B jmp 0x006CC37F
    }
    c.eax = 0u;  // 006CC37D xor eax, eax
loc_006CC37F:
    c.esi = R32(c.eax);  // 006CC37F mov esi, [eax]
    Push(c, 0xCu);  // 006CC381 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CC389);  // 006CC383 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CC389 add esp, 0x04
    if (c.eax != c.ebp) {  // 006CC38E jz 0x006CC3A2
        W32(c.eax, 0x7F5BA0u);  // 006CC390 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6CA970u);  // 006CC396 mov dword ptr [eax+0x04], 0x6CA970
        W32(c.eax + 0x8u, c.esi);  // 006CC39D mov [eax+0x08], esi
        goto loc_006CC3A4;  // 006CC3A0 jmp 0x006CC3A4
    }
    c.eax = 0u;  // 006CC3A2 xor eax, eax
loc_006CC3A4:
    Push(c, c.ebp);  // 006CC3A4 push ebp
    Push(c, c.eax);  // 006CC3A5 push eax
    Push(c, c.esi);  // 006CC3A6 push esi
    Push(c, c.ebp);  // 006CC3A7 push ebp
    Push(c, c.ebp);  // 006CC3A8 push ebp
    Push(c, c.ebp);  // 006CC3A9 push ebp
    CallAt(c, R32(0x92216Cu), 0x006CC3B0);  // 006CC3AA call [0x0092216C]
    c.eax = R32(c.esp + 0x38u);  // 006CC3B0 mov eax, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 006CC3B4 add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 006CC3B9 mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua != ub) {  // 006CC3C1 jz 0x006CC3CC
        Push(c, c.eax);  // 006CC3C3 push eax
        CallAt(c, 0x002F5E10, 0x006CC3C9);  // 006CC3C4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006CC3C9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 006CC3CC mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 006CC3D0 pop edi
    c.esi = Pop(c);  // 006CC3D1 pop esi
    c.ebp = Pop(c);  // 006CC3D2 pop ebp
    W32(c.fs_base, c.ecx);  // 006CC3D3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006CC3DA pop ebx
    c.esp = c.esp + 0x4Cu;  // 006CC3DB add esp, 0x4C
    return Ret(c);  // 006CC3DE ret
}

// BroLvl_omaha_beach_BoatLandingDone_Wait_6CD5C0 (006CD5C0): the texts stop_mortars, player_boat_done, stop magic bullet shield, c_hawkomh1, c_schmitomh1, c_brookomh1, beach, initial; calls Scr_HashName, Mission_Call141890, BroScr_PutGunInHand, BroLvl_omaheach_AxisDamageAll, Scr_Wait, BroLvl_omaha_beach_Event3aBoatDrones, BroLvl_omaheach_SetOceanWavesA, BroLvl_omaha_beach_LciBeachedFallguys, BroLvl_omaha_beach_Event3cBeach, Scr_WaitFrames, ScriptString_FromText, ScriptString_Release, Scr_WaitTillTimeout, BroLvl_omaheach_GiveDefaultWeapons, BroScr_GetFriendlyChainNode; the script interface's 0x9221A4, 0x92250C, 0x922928, 0x92216C, 0x922A40, 0x922D14, 0x92230C, 0x922A44, 0x9227FC, 0x922E0C, 0x922548, 0x9224A8, 0x922844, 0x922824, 0x922828, 0x922320, 0x922618, 0x922168, 0x92218C; an SEH frame
void BroLvl_omaha_beach_BoatLandingDone_Wait_6CD5C0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006CD5C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006CD5C6 push 0xFFFFFFFF
    Push(c, 0x35F12Cu);  // 006CD5C8 push 0x35F12C
    Push(c, c.eax);  // 006CD5CD push eax
    c.eax = R32(0x921F94u);  // 006CD5CE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006CD5D3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006CD5DA sub esp, 0x14
    ua = c.eax;
    Push(c, c.esi);  // 006CD5DF push esi
    if (ua != 0) {  // 006CD5E0 jz 0x006CD5E7
        c.esi = c.eax + 0x4u;  // 006CD5E2 lea esi, [eax+0x04]
        goto loc_006CD5E9;  // 006CD5E5 jmp 0x006CD5E9
    }
    c.esi = 0u;  // 006CD5E7 xor esi, esi
loc_006CD5E9:
    c.eax = c.esp + 0x4u;  // 006CD5E9 lea eax, [esp+0x04]
    Push(c, 0x8175E0u);  // 006CD5ED push 0x8175E0
    Push(c, c.eax);  // 006CD5F2 push eax
    CallAt(c, 0x0011D890, 0x006CD5F8);  // 006CD5F3 call 0x0011D890
    c.eax = R32(c.eax);  // 006CD5F8 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006CD5FA mov ecx, [esi]
    Push(c, c.eax);  // 006CD5FC push eax
    Push(c, c.ecx);  // 006CD5FD push ecx
    CallAt(c, R32(0x9221A4u), 0x006CD604);  // 006CD5FE call [0x009221A4]
    c.ecx = R32(0x921F94u);  // 006CD604 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x8A0u);  // 006CD60A mov eax, [ecx+0x8A0]
    Push(c, c.eax);  // 006CD610 push eax
    CallAt(c, R32(0x92250Cu), 0x006CD617);  // 006CD611 call [0x0092250C]
    c.edx = R32(0x921F94u);  // 006CD617 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006CD61D mov eax, [edx+0x968]
    Push(c, c.eax);  // 006CD623 push eax
    CallAt(c, R32(0x92250Cu), 0x006CD62A);  // 006CD624 call [0x0092250C]
    c.eax = R32(0x921F94u);  // 006CD62A mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x854u);  // 006CD62F mov eax, [eax+0x854]
    Push(c, c.eax);  // 006CD635 push eax
    CallAt(c, R32(0x92250Cu), 0x006CD63C);  // 006CD636 call [0x0092250C]
    c.ecx = R32(0x921F94u);  // 006CD63C mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x840u);  // 006CD642 mov eax, [ecx+0x840]
    Push(c, c.eax);  // 006CD648 push eax
    CallAt(c, R32(0x92250Cu), 0x006CD64F);  // 006CD649 call [0x0092250C]
    c.edx = R32(0x921F94u);  // 006CD64F mov edx, [0x00921F94]
    c.esi = R32(c.edx + 0x7F8u);  // 006CD655 mov esi, [edx+0x7F8]
    Push(c, 0xCu);  // 006CD65B push 0x0C
    CallAt(c, R32(0x922928u), 0x006CD663);  // 006CD65D call [0x00922928]
    c.esp = c.esp + 0x24u;  // 006CD663 add esp, 0x24
    if (c.eax != 0) {  // 006CD668 jz 0x006CD67C
        W32(c.eax, 0x7F5BA0u);  // 006CD66A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 006CD670 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 006CD677 mov [eax+0x08], esi
        goto loc_006CD67E;  // 006CD67A jmp 0x006CD67E
    }
    c.eax = 0u;  // 006CD67C xor eax, eax
loc_006CD67E:
    Push(c, 0x0u);  // 006CD67E push 0x00
    Push(c, c.eax);  // 006CD680 push eax
    Push(c, c.esi);  // 006CD681 push esi
    Push(c, 0x0u);  // 006CD682 push 0x00
    Push(c, 0x0u);  // 006CD684 push 0x00
    Push(c, 0x0u);  // 006CD686 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CD68E);  // 006CD688 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CD68E mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CD693 add esp, 0x18
    if (c.eax != 0) {  // 006CD698 jz 0x006CD69F
        c.esi = c.eax + 0x4u;  // 006CD69A lea esi, [eax+0x04]
        goto loc_006CD6A1;  // 006CD69D jmp 0x006CD6A1
    }
    c.esi = 0u;  // 006CD69F xor esi, esi
loc_006CD6A1:
    c.eax = c.esp + 0x4u;  // 006CD6A1 lea eax, [esp+0x04]
    Push(c, 0x815F04u);  // 006CD6A5 push 0x815F04
    Push(c, c.eax);  // 006CD6AA push eax
    CallAt(c, 0x0011D890, 0x006CD6B0);  // 006CD6AB call 0x0011D890
    c.eax = R32(c.eax);  // 006CD6B0 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006CD6B2 mov ecx, [esi]
    Push(c, c.eax);  // 006CD6B4 push eax
    Push(c, c.ecx);  // 006CD6B5 push ecx
    CallAt(c, R32(0x9221A4u), 0x006CD6BC);  // 006CD6B6 call [0x009221A4]
    c.ecx = R32(0x921F94u);  // 006CD6BC mov ecx, [0x00921F94]
    W8(c.ecx + 0xA1Cu, uint8_t(0x0u));  // 006CD6C2 mov byte ptr [ecx+0xA1C], 0x00
    c.eax = R32(0x921F94u);  // 006CD6C9 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006CD6CE add esp, 0x10
    if (c.eax != 0) {  // 006CD6D3 jz 0x006CD6DA
        c.ecx = c.eax + 0x4u;  // 006CD6D5 lea ecx, [eax+0x04]
        goto loc_006CD6DC;  // 006CD6D8 jmp 0x006CD6DC
    }
    c.ecx = 0u;  // 006CD6DA xor ecx, ecx
loc_006CD6DC:
    LoadSS(c, 0, R32(0x83EC24u));  // 006CD6DC movss xmm0, dword ptr [0x0083EC24]
    Push(c, c.ecx);  // 006CD6E4 push ecx
    c.eax = c.esp;  // 006CD6E5 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 006CD6E7 mov byte ptr [eax], 0x01
    W32(c.esp + 0x8u, c.esp);  // 006CD6EA mov [esp+0x08], esp
    Push(c, c.ecx);  // 006CD6EE push ecx
    c.eax = c.esp;  // 006CD6EF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006CD6F1 mov [esp+0x0C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 006CD6F5 movss [eax], xmm0
    c.edx = R32(c.ecx);  // 006CD6F9 mov edx, [ecx]
    Push(c, c.ecx);  // 006CD6FB push ecx
    c.eax = c.esp;  // 006CD6FC mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006CD6FE mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 006CD702 mov [eax], edx
    CallAt(c, 0x00148CE0, 0x006CD709);  // 006CD704 call 0x00148CE0
    c.eax = R32(0x921F94u);  // 006CD709 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006CD70E mov eax, [eax+0x8A0]
    Push(c, c.eax);  // 006CD714 push eax
    CallAt(c, R32(0x922A40u), 0x006CD71B);  // 006CD715 call [0x00922A40]
    c.ecx = R32(0x921F94u);  // 006CD71B mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x854u);  // 006CD721 mov eax, [ecx+0x854]
    Push(c, c.eax);  // 006CD727 push eax
    CallAt(c, R32(0x922A40u), 0x006CD72E);  // 006CD728 call [0x00922A40]
    c.edx = R32(0x921F94u);  // 006CD72E mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x840u);  // 006CD734 mov eax, [edx+0x840]
    Push(c, c.eax);  // 006CD73A push eax
    CallAt(c, R32(0x922A40u), 0x006CD741);  // 006CD73B call [0x00922A40]
    c.eax = R32(0x921F94u);  // 006CD741 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x968u);  // 006CD746 mov eax, [eax+0x968]
    Push(c, c.eax);  // 006CD74C push eax
    CallAt(c, R32(0x922A40u), 0x006CD753);  // 006CD74D call [0x00922A40]
    c.ecx = R32(0x921F94u);  // 006CD753 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x8A0u);  // 006CD759 mov edx, [ecx+0x8A0]
    Push(c, 0x1u);  // 006CD75F push 0x01
    Push(c, c.edx);  // 006CD761 push edx
    CallAt(c, R32(0x922D14u), 0x006CD768);  // 006CD762 call [0x00922D14]
    c.eax = R32(0x921F94u);  // 006CD768 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x854u);  // 006CD76D mov ecx, [eax+0x854]
    Push(c, 0x1u);  // 006CD773 push 0x01
    Push(c, c.ecx);  // 006CD775 push ecx
    CallAt(c, R32(0x922D14u), 0x006CD77C);  // 006CD776 call [0x00922D14]
    c.edx = R32(0x921F94u);  // 006CD77C mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x840u);  // 006CD782 mov eax, [edx+0x840]
    Push(c, 0x1u);  // 006CD788 push 0x01
    Push(c, c.eax);  // 006CD78A push eax
    CallAt(c, R32(0x922D14u), 0x006CD791);  // 006CD78B call [0x00922D14]
    c.ecx = R32(0x921F94u);  // 006CD791 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x968u);  // 006CD797 mov edx, [ecx+0x968]
    Push(c, 0x1u);  // 006CD79D push 0x01
    Push(c, c.edx);  // 006CD79F push edx
    CallAt(c, R32(0x922D14u), 0x006CD7A6);  // 006CD7A0 call [0x00922D14]
    c.esp = c.esp + 0x3Cu;  // 006CD7A6 add esp, 0x3C
    c.eax = 0x36B1A5u;  // 006CD7A9 mov eax, 0x36B1A5
    Push(c, c.eax);  // 006CD7AE push eax
    Push(c, c.ecx);  // 006CD7AF push ecx
    c.ecx = R32(0x921F94u);  // 006CD7B0 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x8A0u);  // 006CD7B6 mov edx, [ecx+0x8A0]
    c.eax = c.esp;  // 006CD7BC mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006CD7BE mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 006CD7C2 mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x006CD7C9);  // 006CD7C4 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 006CD7C9 add esp, 0x08
    c.eax = 0x36B1A5u;  // 006CD7CC mov eax, 0x36B1A5
    Push(c, c.eax);  // 006CD7D1 push eax
    Push(c, c.ecx);  // 006CD7D2 push ecx
    c.ecx = R32(0x921F94u);  // 006CD7D3 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x854u);  // 006CD7D9 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 006CD7DF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006CD7E1 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 006CD7E5 mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x006CD7EC);  // 006CD7E7 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 006CD7EC add esp, 0x08
    c.eax = 0x36B1A5u;  // 006CD7EF mov eax, 0x36B1A5
    Push(c, c.eax);  // 006CD7F4 push eax
    Push(c, c.ecx);  // 006CD7F5 push ecx
    c.ecx = R32(0x921F94u);  // 006CD7F6 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x840u);  // 006CD7FC mov edx, [ecx+0x840]
    c.eax = c.esp;  // 006CD802 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006CD804 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 006CD808 mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x006CD80F);  // 006CD80A call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 006CD80F add esp, 0x08
    c.eax = 0x36B1A5u;  // 006CD812 mov eax, 0x36B1A5
    Push(c, c.eax);  // 006CD817 push eax
    Push(c, c.ecx);  // 006CD818 push ecx
    c.ecx = R32(0x921F94u);  // 006CD819 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x968u);  // 006CD81F mov edx, [ecx+0x968]
    c.eax = c.esp;  // 006CD825 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006CD827 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 006CD82B mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x006CD832);  // 006CD82D call 0x001AD3F0
    Push(c, 0x0u);  // 006CD832 push 0x00
    CallAt(c, R32(0x92230Cu), 0x006CD83A);  // 006CD834 call [0x0092230C]
    c.eax = R32(0x921F94u);  // 006CD83A mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 006CD83F add esp, 0x0C
    if (c.eax != 0) {  // 006CD844 jz 0x006CD84B
        c.ecx = c.eax + 0x4u;  // 006CD846 lea ecx, [eax+0x04]
        goto loc_006CD84D;  // 006CD849 jmp 0x006CD84D
    }
    c.ecx = 0u;  // 006CD84B xor ecx, ecx
loc_006CD84D:
    Push(c, c.ecx);  // 006CD84D push ecx
    c.ecx = R32(c.ecx);  // 006CD84E mov ecx, [ecx]
    c.eax = c.esp;  // 006CD850 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006CD852 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 006CD856 mov [eax], ecx
    CallAt(c, 0x006A2870, 0x006CD85D);  // 006CD858 call 0x006A2870
    Push(c, 0x3E800000u);  // 006CD85D push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006CD867);  // 006CD862 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 006CD867 add esp, 0x08
    CallAt(c, 0x006A4B00, 0x006CD86F);  // 006CD86A call 0x006A4B00
    CallAt(c, 0x006971B0, 0x006CD874);  // 006CD86F call 0x006971B0
    c.eax = R32(0x921F94u);  // 006CD874 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006CD87B jz 0x006CD882
        c.eax = c.eax + 0x4u;  // 006CD87D add eax, 0x04
        goto loc_006CD884;  // 006CD880 jmp 0x006CD884
    }
    c.eax = 0u;  // 006CD882 xor eax, eax
loc_006CD884:
    c.esi = R32(c.eax);  // 006CD884 mov esi, [eax]
    Push(c, 0xCu);  // 006CD886 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CD88E);  // 006CD888 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CD88E add esp, 0x04
    if (c.eax != 0) {  // 006CD893 jz 0x006CD8A7
        W32(c.eax, 0x7F5BA0u);  // 006CD895 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A8720u);  // 006CD89B mov dword ptr [eax+0x04], 0x6A8720
        W32(c.eax + 0x8u, c.esi);  // 006CD8A2 mov [eax+0x08], esi
        goto loc_006CD8A9;  // 006CD8A5 jmp 0x006CD8A9
    }
    c.eax = 0u;  // 006CD8A7 xor eax, eax
loc_006CD8A9:
    Push(c, 0x0u);  // 006CD8A9 push 0x00
    Push(c, c.eax);  // 006CD8AB push eax
    Push(c, c.esi);  // 006CD8AC push esi
    Push(c, 0x0u);  // 006CD8AD push 0x00
    Push(c, 0x0u);  // 006CD8AF push 0x00
    Push(c, 0x0u);  // 006CD8B1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CD8B9);  // 006CD8B3 call [0x0092216C]
    CallAt(c, 0x006A4F40, 0x006CD8BE);  // 006CD8B9 call 0x006A4F40
    c.edx = R32(0x921F94u);  // 006CD8BE mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006CD8C4 mov eax, [edx+0x968]
    Push(c, c.eax);  // 006CD8CA push eax
    CallAt(c, R32(0x922A40u), 0x006CD8D1);  // 006CD8CB call [0x00922A40]
    c.eax = R32(0x921F94u);  // 006CD8D1 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x854u);  // 006CD8D6 mov eax, [eax+0x854]
    Push(c, c.eax);  // 006CD8DC push eax
    CallAt(c, R32(0x922A40u), 0x006CD8E3);  // 006CD8DD call [0x00922A40]
    c.ecx = R32(0x921F94u);  // 006CD8E3 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x8A0u);  // 006CD8E9 mov eax, [ecx+0x8A0]
    Push(c, c.eax);  // 006CD8EF push eax
    CallAt(c, R32(0x922A40u), 0x006CD8F6);  // 006CD8F0 call [0x00922A40]
    CallAt(c, 0x006B8BF0, 0x006CD8FB);  // 006CD8F6 call 0x006B8BF0
    Push(c, 0x0u);  // 006CD8FB push 0x00
    CallAt(c, 0x0011E540, 0x006CD902);  // 006CD8FD call 0x0011E540
    c.edx = R32(0x921F94u);  // 006CD902 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006CD908 mov eax, [edx+0x968]
    Push(c, c.eax);  // 006CD90E push eax
    CallAt(c, R32(0x922A44u), 0x006CD915);  // 006CD90F call [0x00922A44]
    c.eax = R32(0x921F94u);  // 006CD915 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006CD91A mov eax, [eax+0x8A0]
    Push(c, c.eax);  // 006CD920 push eax
    CallAt(c, R32(0x922A44u), 0x006CD927);  // 006CD921 call [0x00922A44]
    c.ecx = R32(0x921F94u);  // 006CD927 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x854u);  // 006CD92D mov eax, [ecx+0x854]
    Push(c, c.eax);  // 006CD933 push eax
    CallAt(c, R32(0x922A44u), 0x006CD93A);  // 006CD934 call [0x00922A44]
    LoadSS(c, 0, R32(0x83F198u));  // 006CD93A movss xmm0, dword ptr [0x0083F198]
    c.eax = R32(0x921FA8u);  // 006CD942 mov eax, [0x00921FA8]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006CD947 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EF38u));  // 006CD94D movss xmm0, dword ptr [0x0083EF38]
    c.edx = c.esp + 0x40u;  // 006CD955 lea edx, [esp+0x40]
    Push(c, c.edx);  // 006CD959 push edx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006CD95A movss [esp+0x48], xmm0
    c.xmm[0] = X86Xmm{};  // 006CD960 xorps xmm0, xmm0
    Push(c, c.eax);  // 006CD963 push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006CD964 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9227FCu), 0x006CD970);  // 006CD96A call [0x009227FC]
    c.ecx = R32(0x921F94u);  // 006CD970 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x7F8u);  // 006CD976 mov edx, [ecx+0x7F8]
    Push(c, 0x0u);  // 006CD97C push 0x00
    Push(c, c.edx);  // 006CD97E push edx
    CallAt(c, R32(0x922E0Cu), 0x006CD985);  // 006CD97F call [0x00922E0C]
    c.esi = R32(0x921F94u);  // 006CD985 mov esi, [0x00921F94]
    c.esp = c.esp + 0x44u;  // 006CD98B add esp, 0x44
    c.eax = c.esp + 0x4u;  // 006CD98E lea eax, [esp+0x04]
    Push(c, 0x7F64F4u);  // 006CD992 push 0x7F64F4
    Push(c, c.eax);  // 006CD997 push eax
    c.esi = c.esi + 0x7F8u;  // 006CD998 add esi, 0x7F8
    CallAt(c, 0x0011D890, 0x006CD9A3);  // 006CD99E call 0x0011D890
    c.eax = R32(c.eax);  // 006CD9A3 mov eax, [eax]
    c.esi = R32(c.esi);  // 006CD9A5 mov esi, [esi]
    Push(c, c.eax);  // 006CD9A7 push eax
    Push(c, c.esi);  // 006CD9A8 push esi
    CallAt(c, R32(0x9221A4u), 0x006CD9AF);  // 006CD9A9 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006CD9AF add esp, 0x10
    Push(c, 0x819884u);  // 006CD9B2 push 0x819884
    c.ecx = c.esp + 0x8u;  // 006CD9B7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006CD9C0);  // 006CD9BB call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006CD9C0 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x8A0u);  // 006CD9C6 mov eax, [ecx+0x8A0]
    Push(c, 0x0u);  // 006CD9CC push 0x00
    c.edx = c.esp + 0x8u;  // 006CD9CE lea edx, [esp+0x08]
    Push(c, c.edx);  // 006CD9D2 push edx
    Push(c, c.eax);  // 006CD9D3 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006CD9D4 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x922548u), 0x006CD9E2);  // 006CD9DC call [0x00922548]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006CD9E2 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 006CD9E5 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 006CD9E8 lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, c.esi);  // 006CD9EC mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006CD9F5);  // 006CD9F0 call 0x0011D640
    Push(c, 0x819874u);  // 006CD9F5 push 0x819874
    c.ecx = c.esp + 0x8u;  // 006CD9FA lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006CDA03);  // 006CD9FE call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006CDA03 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x968u);  // 006CDA08 mov eax, [eax+0x968]
    Push(c, 0x0u);  // 006CDA0E push 0x00
    c.ecx = c.esp + 0x8u;  // 006CDA10 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006CDA14 push ecx
    Push(c, c.eax);  // 006CDA15 push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 006CDA16 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x922548u), 0x006CDA24);  // 006CDA1E call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006CDA24 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 006CDA27 lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, c.esi);  // 006CDA2B mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006CDA34);  // 006CDA2F call 0x0011D640
    Push(c, 0x819868u);  // 006CDA34 push 0x819868
    c.ecx = c.esp + 0x8u;  // 006CDA39 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006CDA42);  // 006CDA3D call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006CDA42 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x854u);  // 006CDA48 mov eax, [edx+0x854]
    Push(c, 0x0u);  // 006CDA4E push 0x00
    c.ecx = c.esp + 0x8u;  // 006CDA50 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006CDA54 push ecx
    Push(c, c.eax);  // 006CDA55 push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 006CDA56 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x922548u), 0x006CDA64);  // 006CDA5E call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006CDA64 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 006CDA67 lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, c.esi);  // 006CDA6B mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006CDA74);  // 006CDA6F call 0x0011D640
    Push(c, 0x0u);  // 006CDA74 push 0x00
    CallAt(c, 0x0011E540, 0x006CDA7B);  // 006CDA76 call 0x0011E540
    c.edx = R32(0x921F94u);  // 006CDA7B mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0xA20u);  // 006CDA81 mov eax, [edx+0xA20]
    Push(c, c.eax);  // 006CDA87 push eax
    CallAt(c, R32(0x9224A8u), 0x006CDA8E);  // 006CDA88 call [0x009224A8]
    c.eax = R32(0x921F94u);  // 006CDA8E mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006CDA93 add esp, 0x08
    if (c.eax != 0) {  // 006CDA98 jz 0x006CDA9F
        c.ecx = c.eax + 0x4u;  // 006CDA9A lea ecx, [eax+0x04]
        goto loc_006CDAA1;  // 006CDA9D jmp 0x006CDAA1
    }
    c.ecx = 0u;  // 006CDA9F xor ecx, ecx
loc_006CDAA1:
    LoadSS(c, 0, R32(0x83EC24u));  // 006CDAA1 movss xmm0, dword ptr [0x0083EC24]
    Push(c, c.ecx);  // 006CDAA9 push ecx
    c.eax = c.esp;  // 006CDAAA mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 006CDAAC mov byte ptr [eax], 0x00
    W32(c.esp + 0x8u, c.esp);  // 006CDAAF mov [esp+0x08], esp
    Push(c, c.ecx);  // 006CDAB3 push ecx
    c.eax = c.esp;  // 006CDAB4 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006CDAB6 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 006CDABA push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 006CDABB movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 006CDABF mov ecx, [ecx]
    c.eax = c.esp;  // 006CDAC1 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006CDAC3 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006CDAC7 mov [eax], ecx
    CallAt(c, 0x00148CE0, 0x006CDACE);  // 006CDAC9 call 0x00148CE0
    c.edx = R32(0x921F94u);  // 006CDACE mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 006CDAD4 mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 006CDADA push 0x00
    Push(c, c.eax);  // 006CDADC push eax
    CallAt(c, R32(0x922844u), 0x006CDAE3);  // 006CDADD call [0x00922844]
    c.eax = R32(0x921FA8u);  // 006CDAE3 mov eax, [0x00921FA8]
    Push(c, 0x1u);  // 006CDAE8 push 0x01
    Push(c, c.eax);  // 006CDAEA push eax
    CallAt(c, R32(0x922824u), 0x006CDAF1);  // 006CDAEB call [0x00922824]
    c.ecx = R32(0x921FA8u);  // 006CDAF1 mov ecx, [0x00921FA8]
    Push(c, 0x1u);  // 006CDAF7 push 0x01
    Push(c, c.ecx);  // 006CDAF9 push ecx
    CallAt(c, R32(0x922828u), 0x006CDB00);  // 006CDAFA call [0x00922828]
    c.eax = R32(0x921F94u);  // 006CDB00 mov eax, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 006CDB05 add esp, 0x24
    if (c.eax != 0) {  // 006CDB0A jz 0x006CDB11
        c.ecx = c.eax + 0x4u;  // 006CDB0C lea ecx, [eax+0x04]
        goto loc_006CDB13;  // 006CDB0F jmp 0x006CDB13
    }
    c.ecx = 0u;  // 006CDB11 xor ecx, ecx
loc_006CDB13:
    c.edx = R32(c.ecx);  // 006CDB13 mov edx, [ecx]
    c.eax = 0x88C7E941u;  // 006CDB15 mov eax, 0x88C7E941
    Push(c, 0x40A00000u);  // 006CDB1A push 0x40A00000
    Push(c, c.eax);  // 006CDB1F push eax
    Push(c, c.ecx);  // 006CDB20 push ecx
    c.eax = c.esp;  // 006CDB21 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006CDB23 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 006CDB27 mov [eax], edx
    CallAt(c, 0x0011E5E0, 0x006CDB2E);  // 006CDB29 call 0x0011E5E0
    c.eax = R32(0x921F94u);  // 006CDB2E mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 006CDB33 add esp, 0x0C
    if (c.eax != 0) {  // 006CDB38 jz 0x006CDB3F
        c.ecx = c.eax + 0x4u;  // 006CDB3A lea ecx, [eax+0x04]
        goto loc_006CDB41;  // 006CDB3D jmp 0x006CDB41
    }
    c.ecx = 0u;  // 006CDB3F xor ecx, ecx
loc_006CDB41:
    Push(c, c.ecx);  // 006CDB41 push ecx
    c.ecx = R32(c.ecx);  // 006CDB42 mov ecx, [ecx]
    c.eax = c.esp;  // 006CDB44 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006CDB46 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 006CDB4A mov [eax], ecx
    CallAt(c, 0x00693EE0, 0x006CDB51);  // 006CDB4C call 0x00693EE0
    Push(c, 0x3E99999Au);  // 006CDB51 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x006CDB5B);  // 006CDB56 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 006CDB5B add esp, 0x08
    Push(c, 0x818CA4u);  // 006CDB5E push 0x818CA4
    c.ecx = c.esp + 0x8u;  // 006CDB63 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006CDB6C);  // 006CDB67 call 0x0011EB50
    c.eax = R32(c.esp + 0x4u);  // 006CDB6C mov eax, [esp+0x04]
    ua = c.eax;
    W32(c.esp + 0x20u, 0x3u);  // 006CDB72 mov dword ptr [esp+0x20], 0x03
    if (ua != 0) {  // 006CDB7A jz 0x006CDB81
        c.eax = c.eax + 0x6u;  // 006CDB7C add eax, 0x06
        goto loc_006CDB83;  // 006CDB7F jmp 0x006CDB83
    }
    c.eax = 0u;  // 006CDB81 xor eax, eax
loc_006CDB83:
    Push(c, c.eax);  // 006CDB83 push eax
    CallAt(c, R32(0x922320u), 0x006CDB8A);  // 006CDB84 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 006CDB8A add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 006CDB8D lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, c.esi);  // 006CDB91 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006CDB9A);  // 006CDB95 call 0x0011D640
    Push(c, c.ecx);  // 006CDB9A push ecx
    c.ecx = c.esp;  // 006CDB9B mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 006CDB9D mov [esp+0x08], esp
    Push(c, 0x819860u);  // 006CDBA1 push 0x819860
    CallAt(c, 0x0011EB50, 0x006CDBAB);  // 006CDBA6 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 006CDBAB lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006CDBAF push edx
    CallAt(c, 0x001AA3B0, 0x006CDBB5);  // 006CDBB0 call 0x001AA3B0
    c.ecx = R32(0x921F94u);  // 006CDBB5 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x7F8u);  // 006CDBBB mov edx, [ecx+0x7F8]
    c.eax = c.esp + 0x10u;  // 006CDBC1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006CDBC5 push eax
    Push(c, c.edx);  // 006CDBC6 push edx
    CallAt(c, R32(0x922618u), 0x006CDBCD);  // 006CDBC7 call [0x00922618]
    c.eax = R32(0x921F94u);  // 006CDBCD mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006CDBD2 add esp, 0x10
    if (c.eax != 0) {  // 006CDBD7 jz 0x006CDBDE
        c.eax = c.eax + 0x4u;  // 006CDBD9 add eax, 0x04
        goto loc_006CDBE0;  // 006CDBDC jmp 0x006CDBE0
    }
    c.eax = 0u;  // 006CDBDE xor eax, eax
loc_006CDBE0:
    c.esi = R32(c.eax);  // 006CDBE0 mov esi, [eax]
    Push(c, 0xCu);  // 006CDBE2 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CDBEA);  // 006CDBE4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CDBEA add esp, 0x04
    if (c.eax != 0) {  // 006CDBEF jz 0x006CDC03
        W32(c.eax, 0x7F5BA0u);  // 006CDBF1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6CC650u);  // 006CDBF7 mov dword ptr [eax+0x04], 0x6CC650
        W32(c.eax + 0x8u, c.esi);  // 006CDBFE mov [eax+0x08], esi
        goto loc_006CDC05;  // 006CDC01 jmp 0x006CDC05
    }
    c.eax = 0u;  // 006CDC03 xor eax, eax
loc_006CDC05:
    Push(c, 0x0u);  // 006CDC05 push 0x00
    Push(c, c.eax);  // 006CDC07 push eax
    Push(c, c.esi);  // 006CDC08 push esi
    Push(c, 0x0u);  // 006CDC09 push 0x00
    Push(c, 0x0u);  // 006CDC0B push 0x00
    Push(c, 0x0u);  // 006CDC0D push 0x00
    CallAt(c, R32(0x922168u), 0x006CDC15);  // 006CDC0F call [0x00922168]
    c.esp = c.esp + 0x18u;  // 006CDC15 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x006CDC1E);  // 006CDC18 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 006CDC20 jz 0x006CDC2C
        Push(c, 0x0u);  // 006CDC22 push 0x00
        CallAt(c, 0x0011E540, 0x006CDC29);  // 006CDC24 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 006CDC29 add esp, 0x04
    }
    c.eax = R32(0x921F94u);  // 006CDC2C mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006CDC33 jz 0x006CDC3A
        c.eax = c.eax + 0x4u;  // 006CDC35 add eax, 0x04
        goto loc_006CDC3C;  // 006CDC38 jmp 0x006CDC3C
    }
    c.eax = 0u;  // 006CDC3A xor eax, eax
loc_006CDC3C:
    c.eax = R32(c.eax);  // 006CDC3C mov eax, [eax]
    Push(c, 0x6515945Eu);  // 006CDC3E push 0x6515945E
    Push(c, c.eax);  // 006CDC43 push eax
    CallAt(c, R32(0x9221A4u), 0x006CDC4A);  // 006CDC44 call [0x009221A4]
    c.ecx = R32(c.esp + 0x20u);  // 006CDC4A mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 006CDC4E add esp, 0x08
    W32(c.fs_base, c.ecx);  // 006CDC51 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006CDC58 pop esi
    c.esp = c.esp + 0x20u;  // 006CDC59 add esp, 0x20
    return Ret(c);  // 006CDC5C ret
}

// BroLvl_omaha_beach_LevelScript_omaha_beach_InternalMain_WaitLoop_6CFEA0 (006CFEA0): the texts artist, g_connectpaths, create_spline_files, omaha_beach, 4500, r_zfar, r_znear, checkpoint, garbage, should see this only after boat done, BG_Omaha_Beach; calls ScrValue_GetString22D8, ScriptString_Equals, ScriptString_Release, Scr_Wait, ScriptString_FromText, DynArray_AssignString_KASSPASS, Array_ReleaseStrings, ScrStringVector_Free_PROLOGUE, Bro__load_gmi__main, BroLvl_omaheach_SetLevelTexts, BroLvl_omaha_beach_InitDialogueHawkins, BroLvl_omaha_beach_InitDialogueBloomfield, BroLvl_omaha_beach_SetupDrones, BroLvl_omaha_beach_SetupSquad, FUN_006cebb0, BroLvl_omaha_beach_HandleSkipto, ScrThread_StartFunctor168, Scr_GetArgStrings, DynArray_Resize, BroLvl_omaha_beach_RunOn_6CFE30, Scr_WaitTill, BroLvl_omaha_beach_BoatLanding, ScrCall_SendGameMessageBoldCStr_GELA, Scr_Free; the script interface's 0x9222DC, 0x9222E4, 0x922A08, 0x922A10, 0x922540, 0x922308, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_omaha_beach_LevelScript_omaha_beach_InternalMain_WaitLoop_6CFEA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006CFEA0 push 0xFFFFFFFF
    Push(c, 0x35F390u);  // 006CFEA2 push 0x35F390
    c.eax = R32(c.fs_base);  // 006CFEA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006CFEAD push eax
    W32(c.fs_base, c.esp);  // 006CFEAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 006CFEB5 sub esp, 0x20
    Push(c, c.ebx);  // 006CFEB8 push ebx
    Push(c, c.ebp);  // 006CFEB9 push ebp
    Push(c, c.esi);  // 006CFEBA push esi
    Push(c, c.edi);  // 006CFEBB push edi
    c.eax = c.esp + 0x10u;  // 006CFEBC lea eax, [esp+0x10]
    Push(c, 0x7F4CC4u);  // 006CFEC0 push 0x7F4CC4
    Push(c, c.eax);  // 006CFEC5 push eax
    CallAt(c, 0x0011A6B0, 0x006CFECB);  // 006CFEC6 call 0x0011A6B0
    Push(c, 0x82E058u);  // 006CFECB push 0x82E058
    c.edi = 0u;  // 006CFED0 xor edi, edi
    Push(c, c.eax);  // 006CFED2 push eax
    W32(c.esp + 0x48u, c.edi);  // 006CFED3 mov [esp+0x48], edi
    CallAt(c, 0x0011D7C0, 0x006CFEDC);  // 006CFED7 call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 006CFEDC or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006CFEDF add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006CFEE2 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006CFEE6 mov bl, al
    W32(c.esp + 0x38u, c.esi);  // 006CFEE8 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006CFEF1);  // 006CFEEC call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_006D0376;  // 006CFEF3 jnz 0x006D0376
    c.ecx = c.esp + 0x10u;  // 006CFEF9 lea ecx, [esp+0x10]
    Push(c, 0x833A4Cu);  // 006CFEFD push 0x833A4C
    Push(c, c.ecx);  // 006CFF02 push ecx
    CallAt(c, 0x0011A6B0, 0x006CFF08);  // 006CFF03 call 0x0011A6B0
    Push(c, 0x82E058u);  // 006CFF08 push 0x82E058
    c.ebp = 0x1u;  // 006CFF0D mov ebp, 0x01
    Push(c, c.eax);  // 006CFF12 push eax
    W32(c.esp + 0x48u, c.ebp);  // 006CFF13 mov [esp+0x48], ebp
    CallAt(c, 0x0011D7C0, 0x006CFF1C);  // 006CFF17 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006CFF1C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006CFF1F lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006CFF23 mov bl, al
    W32(c.esp + 0x38u, c.esi);  // 006CFF25 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006CFF2E);  // 006CFF29 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_006D0376;  // 006CFF30 jnz 0x006D0376
    Push(c, 0x802344u);  // 006CFF36 push 0x802344
    CallAt(c, R32(0x9222DCu), 0x006CFF41);  // 006CFF3B call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 006CFF41 add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_006CFFEA;  // 006CFF46 jle 0x006CFFEA
    Push(c, 0x3F800000u);  // 006CFF4C push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006CFF56);  // 006CFF51 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006CFF56 add esp, 0x04
    W32(c.esp + 0x24u, c.edi);  // 006CFF59 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 006CFF5D mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 006CFF61 mov [esp+0x2C], edi
    c.eax = R32(0x921F94u);  // 006CFF65 mov eax, [0x00921F94]
    ua = c.eax; ub = c.edi;
    c.ebx = 0x2u;  // 006CFF6C mov ebx, 0x02
    W32(c.esp + 0x38u, c.ebx);  // 006CFF71 mov [esp+0x38], ebx
    if (ua != ub) {  // 006CFF75 jz 0x006CFF7C
        c.esi = c.eax + 0x4u;  // 006CFF77 lea esi, [eax+0x04]
        goto loc_006CFF7E;  // 006CFF7A jmp 0x006CFF7E
    }
    c.esi = 0u;  // 006CFF7C xor esi, esi
loc_006CFF7E:
    Push(c, c.ecx);  // 006CFF7E push ecx
    c.ecx = c.esp;  // 006CFF7F mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006CFF81 mov [esp+0x14], esp
    Push(c, 0x82BCC0u);  // 006CFF85 push 0x82BCC0
    CallAt(c, 0x0011EB50, 0x006CFF8F);  // 006CFF8A call 0x0011EB50
    c.esp = c.esp - 0xCu;  // 006CFF8F sub esp, 0x0C
    c.ecx = c.esp;  // 006CFF92 mov ecx, esp
    c.edx = c.esp + 0x34u;  // 006CFF94 lea edx, [esp+0x34]
    W32(c.esp + 0x24u, c.esp);  // 006CFF98 mov [esp+0x24], esp
    Push(c, c.edx);  // 006CFF9C push edx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 006CFF9D mov byte ptr [esp+0x4C], 0x03
    W32(c.ecx, c.edi);  // 006CFFA2 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 006CFFA4 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 006CFFA7 mov [ecx+0x08], edi
    CallAt(c, 0x0052D4A0, 0x006CFFAF);  // 006CFFAA call 0x0052D4A0
    Push(c, c.ecx);  // 006CFFAF push ecx
    c.ecx = R32(c.esi);  // 006CFFB0 mov ecx, [esi]
    c.eax = c.esp;  // 006CFFB2 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006CFFB4 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006CFFB8 mov [eax], ecx
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006CFFBA mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x00135FB0, 0x006CFFC3);  // 006CFFBE call 0x00135FB0
    c.esp = c.esp + 0x14u;  // 006CFFC3 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 006CFFC6 lea ecx, [esp+0x24]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 006CFFCA mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0045C9C0, 0x006CFFD7);  // 006CFFD2 call 0x0045C9C0
    c.ecx = R32(c.esp + 0x30u);  // 006CFFD7 mov ecx, [esp+0x30]
    W32(c.fs_base, c.ecx);  // 006CFFDB mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 006CFFE2 pop edi
    c.esi = Pop(c);  // 006CFFE3 pop esi
    c.ebp = Pop(c);  // 006CFFE4 pop ebp
    c.ebx = Pop(c);  // 006CFFE5 pop ebx
    c.esp = c.esp + 0x2Cu;  // 006CFFE6 add esp, 0x2C
    return Ret(c);  // 006CFFE9 ret
loc_006CFFEA:
    CallAt(c, 0x00148D10, 0x006CFFEF);  // 006CFFEA call 0x00148D10
    c.edx = R32(0x921F94u);  // 006CFFEF mov edx, [0x00921F94]
    W32(c.edx + 0x188u, c.ebp);  // 006CFFF5 mov [edx+0x188], ebp
    CallAt(c, 0x006C5E10, 0x006D0000);  // 006CFFFB call 0x006C5E10
    CallAt(c, 0x006C5EE0, 0x006D0005);  // 006D0000 call 0x006C5EE0
    CallAt(c, 0x006C6260, 0x006D000A);  // 006D0005 call 0x006C6260
    CallAt(c, 0x006C6390, 0x006D000F);  // 006D000A call 0x006C6390
    c.eax = R32(0x921F94u);  // 006D000F mov eax, [0x00921F94]
    W8(c.eax + 0xA90u, uint8_t(0x0u));  // 006D0014 mov byte ptr [eax+0xA90], 0x00
    c.ecx = R32(0x921F94u);  // 006D001B mov ecx, [0x00921F94]
    W32(c.ecx + 0x844u, c.edi);  // 006D0021 mov [ecx+0x844], edi
    c.eax = R32(0x921FA8u);  // 006D0027 mov eax, [0x00921FA8]
    c.edx = R32(0x921F94u);  // 006D002C mov edx, [0x00921F94]
    W32(c.edx + 0x7F8u, c.eax);  // 006D0032 mov [edx+0x7F8], eax
    c.ecx = R32(0x921F94u);  // 006D0038 mov ecx, [0x00921F94]
    W8(c.ecx + 0x890u, uint8_t(0x0u));  // 006D003E mov byte ptr [ecx+0x890], 0x00
    c.eax = R32(0x921F94u);  // 006D0045 mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006D004C jz 0x006D0053
        c.ecx = c.eax + 0x4u;  // 006D004E lea ecx, [eax+0x04]
        goto loc_006D0055;  // 006D0051 jmp 0x006D0055
    }
    c.ecx = 0u;  // 006D0053 xor ecx, ecx
loc_006D0055:
    c.edx = R32(c.ecx);  // 006D0055 mov edx, [ecx]
    Push(c, c.ecx);  // 006D0057 push ecx
    c.eax = c.esp;  // 006D0058 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006D005A mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 006D005E mov [eax], edx
    CallAt(c, 0x0069D2C0, 0x006D0065);  // 006D0060 call 0x0069D2C0
    c.eax = R32(0x921F94u);  // 006D0065 mov eax, [0x00921F94]
    W32(c.eax + 0x158u, c.ebp);  // 006D006A mov [eax+0x158], ebp
    c.ecx = R32(0x921F94u);  // 006D0070 mov ecx, [0x00921F94]
    Push(c, 0x8045C4u);  // 006D0076 push 0x8045C4
    Push(c, 0x83C34Cu);  // 006D007B push 0x83C34C
    W32(c.ecx + 0xF8u, c.edi);  // 006D0080 mov [ecx+0xF8], edi
    CallAt(c, R32(0x9222E4u), 0x006D008C);  // 006D0086 call [0x009222E4]
    Push(c, 0x83B43Cu);  // 006D008C push 0x83B43C
    Push(c, 0x83C35Cu);  // 006D0091 push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x006D009C);  // 006D0096 call [0x009222E4]
    Push(c, 0x45BB8000u);  // 006D009C push 0x45BB8000
    Push(c, 0x43FA0000u);  // 006D00A1 push 0x43FA0000
    CallAt(c, R32(0x922A08u), 0x006D00AC);  // 006D00A6 call [0x00922A08]
    Push(c, 0x3EF8D4FEu);  // 006D00AC push 0x3EF8D4FE
    Push(c, 0x3F028F5Cu);  // 006D00B1 push 0x3F028F5C
    Push(c, 0x3F039581u);  // 006D00B6 push 0x3F039581
    CallAt(c, R32(0x922A10u), 0x006D00C1);  // 006D00BB call [0x00922A10]
    c.edx = c.esp + 0x38u;  // 006D00C1 lea edx, [esp+0x38]
    Push(c, 0x8353B8u);  // 006D00C5 push 0x8353B8
    Push(c, c.edx);  // 006D00CA push edx
    CallAt(c, 0x0011A6B0, 0x006D00D0);  // 006D00CB call 0x0011A6B0
    Push(c, 0x82E098u);  // 006D00D0 push 0x82E098
    Push(c, c.eax);  // 006D00D5 push eax
    W32(c.esp + 0x70u, 0x4u);  // 006D00D6 mov dword ptr [esp+0x70], 0x04
    CallAt(c, 0x0011D7C0, 0x006D00E3);  // 006D00DE call 0x0011D7C0
    c.esp = c.esp + 0x38u;  // 006D00E3 add esp, 0x38
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006D00E6 mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 006D00E8 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFFu) != 0 ? 0xFFu : 0u);  // 006D00EA sbb bl, bl (the carry of the neg: the value was not 0)
    c.ecx = c.esp + 0x10u;  // 006D00EC lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 006D00F0 inc bl
    W32(c.esp + 0x38u, c.esi);  // 006D00F2 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006D00FB);  // 006D00F6 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006D00FD jz 0x006D0106
        CallAt(c, 0x006CEBB0, 0x006D0104);  // 006D00FF call 0x006CEBB0
        goto loc_006D0129;  // 006D0104 jmp 0x006D0129
    }
    c.eax = R32(0x921F94u);  // 006D0106 mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006D010D jz 0x006D0114
        c.eax = c.eax + 0x4u;  // 006D010F add eax, 0x04
        goto loc_006D0116;  // 006D0112 jmp 0x006D0116
    }
    c.eax = 0u;  // 006D0114 xor eax, eax
loc_006D0116:
    c.eax = R32(c.eax);  // 006D0116 mov eax, [eax]
    Push(c, c.ecx);  // 006D0118 push ecx
    c.ecx = c.esp;  // 006D0119 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006D011B mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 006D011F mov [ecx], eax
    CallAt(c, 0x006CEDD0, 0x006D0126);  // 006D0121 call 0x006CEDD0
    c.esp = c.esp + 0x4u;  // 006D0126 add esp, 0x04
loc_006D0129:
    c.eax = R32(0x921F94u);  // 006D0129 mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006D0130 jz 0x006D0137
        c.ecx = c.eax + 0x4u;  // 006D0132 lea ecx, [eax+0x04]
        goto loc_006D0139;  // 006D0135 jmp 0x006D0139
    }
    c.ecx = 0u;  // 006D0137 xor ecx, ecx
loc_006D0139:
    Push(c, c.ecx);  // 006D0139 push ecx
    c.ecx = R32(c.ecx);  // 006D013A mov ecx, [ecx]
    c.eax = c.esp;  // 006D013C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006D013E mov [esp+0x18], esp
    Push(c, 0x6CDFF0u);  // 006D0142 push 0x6CDFF0
    Push(c, c.edi);  // 006D0147 push edi
    Push(c, c.edi);  // 006D0148 push edi
    Push(c, c.edi);  // 006D0149 push edi
    Push(c, c.edi);  // 006D014A push edi
    W32(c.eax, c.ecx);  // 006D014B mov [eax], ecx
    CallAt(c, 0x0011B4D0, 0x006D0152);  // 006D014D call 0x0011B4D0
    c.eax = R32(0x921F94u);  // 006D0152 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006D0157 add esp, 0x18
    if (c.eax != c.edi) {  // 006D015C jz 0x006D0163
        c.ecx = c.eax + 0x4u;  // 006D015E lea ecx, [eax+0x04]
        goto loc_006D0165;  // 006D0161 jmp 0x006D0165
    }
    c.ecx = 0u;  // 006D0163 xor ecx, ecx
loc_006D0165:
    c.edx = R32(c.ecx);  // 006D0165 mov edx, [ecx]
    Push(c, c.ecx);  // 006D0167 push ecx
    c.eax = c.esp;  // 006D0168 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006D016A mov [esp+0x18], esp
    Push(c, 0x6CD290u);  // 006D016E push 0x6CD290
    Push(c, c.edi);  // 006D0173 push edi
    Push(c, c.edi);  // 006D0174 push edi
    Push(c, c.edi);  // 006D0175 push edi
    Push(c, c.edi);  // 006D0176 push edi
    W32(c.eax, c.edx);  // 006D0177 mov [eax], edx
    CallAt(c, 0x0011B4D0, 0x006D017E);  // 006D0179 call 0x0011B4D0
    c.eax = R32(0x921F94u);  // 006D017E mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006D0183 add esp, 0x18
    if (c.eax != c.edi) {  // 006D0188 jz 0x006D018F
        c.ecx = c.eax + 0x4u;  // 006D018A lea ecx, [eax+0x04]
        goto loc_006D0191;  // 006D018D jmp 0x006D0191
    }
    c.ecx = 0u;  // 006D018F xor ecx, ecx
loc_006D0191:
    Push(c, c.ecx);  // 006D0191 push ecx
    c.ecx = R32(c.ecx);  // 006D0192 mov ecx, [ecx]
    c.eax = c.esp;  // 006D0194 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006D0196 mov [esp+0x18], esp
    Push(c, 0x6CBA50u);  // 006D019A push 0x6CBA50
    Push(c, c.edi);  // 006D019F push edi
    Push(c, c.edi);  // 006D01A0 push edi
    Push(c, c.edi);  // 006D01A1 push edi
    Push(c, c.edi);  // 006D01A2 push edi
    W32(c.eax, c.ecx);  // 006D01A3 mov [eax], ecx
    CallAt(c, 0x0011B4D0, 0x006D01AA);  // 006D01A5 call 0x0011B4D0
    c.eax = R32(0x921F94u);  // 006D01AA mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006D01AF add esp, 0x18
    if (c.eax != c.edi) {  // 006D01B4 jz 0x006D01BB
        c.ecx = c.eax + 0x4u;  // 006D01B6 lea ecx, [eax+0x04]
        goto loc_006D01BD;  // 006D01B9 jmp 0x006D01BD
    }
    c.ecx = 0u;  // 006D01BB xor ecx, ecx
loc_006D01BD:
    c.edx = R32(c.ecx);  // 006D01BD mov edx, [ecx]
    Push(c, c.ecx);  // 006D01BF push ecx
    c.eax = c.esp;  // 006D01C0 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006D01C2 mov [esp+0x18], esp
    Push(c, 0x6C9C50u);  // 006D01C6 push 0x6C9C50
    Push(c, c.edi);  // 006D01CB push edi
    Push(c, c.edi);  // 006D01CC push edi
    Push(c, c.edi);  // 006D01CD push edi
    Push(c, c.edi);  // 006D01CE push edi
    W32(c.eax, c.edx);  // 006D01CF mov [eax], edx
    CallAt(c, 0x0011B4D0, 0x006D01D6);  // 006D01D1 call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 006D01D6 add esp, 0x18
    W32(c.esp + 0x18u, c.edi);  // 006D01D9 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006D01DD mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 006D01E1 mov [esp+0x20], edi
    c.ebx = 0x5u;  // 006D01E5 mov ebx, 0x05
    Push(c, 0x7F8AD4u);  // 006D01EA push 0x7F8AD4
    c.ecx = c.esp + 0x14u;  // 006D01EF lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebx);  // 006D01F3 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x006D01FC);  // 006D01F7 call 0x0011EB50
    Push(c, c.edi);  // 006D01FC push edi
    c.ecx = c.esp + 0x1Cu;  // 006D01FD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006D0201 push ecx
    c.eax = 0xD786B4Cu;  // 006D0202 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006D0207 push eax
    c.edx = c.esp + 0x1Cu;  // 006D0208 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006D020C push edx
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 006D020D mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011F5D0, 0x006D0217);  // 006D0212 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006D0217 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006D021A lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006D021E mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006D0227);  // 006D0222 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 006D0227 mov eax, [esp+0x20]
    if (int32_t(c.eax) <= int32_t(c.edi)) goto loc_006D0281;  // 006D022D jle 0x006D0281
    c.ecx = 0u;  // 006D022F xor ecx, ecx
    c.esi = 0u;  // 006D0231 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 006D0235 setnle cl
    if (c.ecx == c.edi) goto loc_006D0281;  // 006D023A jz 0x006D0281
    c.esp = c.esp;  // 006D023C lea esp, [esp]
loc_006D0240:
    if (c.esi < c.eax) {  // 006D0242 jnb 0x006D024D
        c.eax = R32(c.esp + 0x18u);  // 006D0244 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 006D0248 lea eax, [eax+esi*4]
        goto loc_006D0265;  // 006D024B jmp 0x006D0265
    }
    c.eax = c.esi + 0x1u;  // 006D024D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006D0250 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006D0253 push ecx
    Push(c, c.eax);  // 006D0254 push eax
    c.ecx = c.esp + 0x20u;  // 006D0255 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006D025E);  // 006D0259 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 006D025E mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 006D0262 lea eax, [edx+esi*4]
loc_006D0265:
    c.eax = R32(c.eax);  // 006D0265 mov eax, [eax]
    Push(c, c.eax);  // 006D0267 push eax
    CallAt(c, R32(0x922540u), 0x006D026E);  // 006D0268 call [0x00922540]
    c.eax = R32(c.esp + 0x24u);  // 006D026E mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006D0272 add esp, 0x04
    c.esi = c.esi + 1u;  // 006D0275 inc esi
    c.ecx = 0u;  // 006D0276 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006D027A setl cl
    if (c.ecx != c.edi) goto loc_006D0240;  // 006D027F jnz 0x006D0240
loc_006D0281:
    c.eax = R32(0x921F94u);  // 006D0281 mov eax, [0x00921F94]
    if (int32_t(R32(c.eax + 0x844u)) > int32_t(c.ebp)) goto loc_006D02C1;  // 006D028C jnle 0x006D02C1
    CallAt(c, 0x006CFE30, 0x006D0293);  // 006D028E call 0x006CFE30
    c.eax = R32(0x921F94u);  // 006D0293 mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006D029A jz 0x006D02A1
        c.ecx = c.eax + 0x4u;  // 006D029C lea ecx, [eax+0x04]
        goto loc_006D02A3;  // 006D029F jmp 0x006D02A3
    }
    c.ecx = 0u;  // 006D02A1 xor ecx, ecx
loc_006D02A3:
    c.eax = 0x6515945Eu;  // 006D02A3 mov eax, 0x6515945E
    Push(c, c.eax);  // 006D02A8 push eax
    Push(c, c.ecx);  // 006D02A9 push ecx
    c.ecx = R32(c.ecx);  // 006D02AA mov ecx, [ecx]
    c.eax = c.esp;  // 006D02AC mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006D02AE mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006D02B2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006D02B9);  // 006D02B4 call 0x0011E570
    c.eax = R32(0x921F94u);  // 006D02B9 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006D02BE add esp, 0x08
loc_006D02C1:
    if (int32_t(R32(c.eax + 0x844u)) >= int32_t(0x2u)) {  // 006D02C8 jl 0x006D02DE
        c.edx = R32(c.eax + 0x4u);  // 006D02CA mov edx, [eax+0x04]
        Push(c, c.ecx);  // 006D02CD push ecx
        c.ecx = c.esp;  // 006D02CE mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006D02D0 mov [esp+0x18], esp
        W32(c.ecx, c.edx);  // 006D02D4 mov [ecx], edx
        CallAt(c, 0x006A8720, 0x006D02DB);  // 006D02D6 call 0x006A8720
        c.esp = c.esp + 0x4u;  // 006D02DB add esp, 0x04
    }
    Push(c, 0x819A08u);  // 006D02DE push 0x819A08
    CallAt(c, 0x006025B0, 0x006D02E8);  // 006D02E3 call 0x006025B0
    c.esp = c.esp + 0x4u;  // 006D02E8 add esp, 0x04
    Push(c, 0x8199F8u);  // 006D02EB push 0x8199F8
    c.ecx = c.esp + 0x14u;  // 006D02F0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006D02F9);  // 006D02F4 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 006D02F9 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006D02FD push eax
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 006D02FE mov byte ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x922308u), 0x006D0309);  // 006D0303 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 006D0309 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006D030C lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006D0310 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006D0319);  // 006D0314 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006D0319 mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006D0320 jz 0x006D0327
        c.eax = c.eax + 0x4u;  // 006D0322 add eax, 0x04
        goto loc_006D0329;  // 006D0325 jmp 0x006D0329
    }
    c.eax = 0u;  // 006D0327 xor eax, eax
loc_006D0329:
    c.esi = R32(c.eax);  // 006D0329 mov esi, [eax]
    Push(c, 0xCu);  // 006D032B push 0x0C
    CallAt(c, R32(0x922928u), 0x006D0333);  // 006D032D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006D0333 add esp, 0x04
    if (c.eax != c.edi) {  // 006D0338 jz 0x006D034C
        W32(c.eax, 0x7F5BA0u);  // 006D033A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69DB80u);  // 006D0340 mov dword ptr [eax+0x04], 0x69DB80
        W32(c.eax + 0x8u, c.esi);  // 006D0347 mov [eax+0x08], esi
        goto loc_006D034E;  // 006D034A jmp 0x006D034E
    }
    c.eax = 0u;  // 006D034C xor eax, eax
loc_006D034E:
    Push(c, c.edi);  // 006D034E push edi
    Push(c, c.eax);  // 006D034F push eax
    Push(c, c.esi);  // 006D0350 push esi
    Push(c, c.edi);  // 006D0351 push edi
    Push(c, c.edi);  // 006D0352 push edi
    Push(c, c.edi);  // 006D0353 push edi
    CallAt(c, R32(0x92216Cu), 0x006D035A);  // 006D0354 call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 006D035A mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 006D035E add esp, 0x18
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 006D0363 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua == ub) goto loc_006D0376;  // 006D036B jz 0x006D0376
    Push(c, c.eax);  // 006D036D push eax
    CallAt(c, 0x002F5E10, 0x006D0373);  // 006D036E call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006D0373 add esp, 0x04
loc_006D0376:
    c.ecx = R32(c.esp + 0x30u);  // 006D0376 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 006D037A pop edi
    c.esi = Pop(c);  // 006D037B pop esi
    c.ebp = Pop(c);  // 006D037C pop ebp
    W32(c.fs_base, c.ecx);  // 006D037D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006D0384 pop ebx
    c.esp = c.esp + 0x2Cu;  // 006D0385 add esp, 0x2C
    return Ret(c);  // 006D0388 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0069E710) { decomp::BroLvl_omaha_beach_WaitLoop_69E710(ctx); }
DECOMP_FUNC(0069FA1D) { decomp::BroLvl_omaha_beach_SuckerTank_WaitLoop_69FA1D(ctx); }
DECOMP_FUNC(006A24A6) { decomp::BroLvl_omaha_beach_BunkerCourtSpawner_WaitNotifyLoop_6A24A6(ctx); }
DECOMP_FUNC(006A6790) { decomp::BroLvl_omaha_beach_FinalObjectiveCounter_WaitNotifyLoop_6A6790(ctx); }
DECOMP_FUNC(006AB6E0) { decomp::BroLvl_omaha_beach_BunkerExplosions_RunOnLoop_6AB6E0(ctx); }
DECOMP_FUNC(006AD3E0) { decomp::BroLvl_omaha_beach_depot_BunkerBasementAware_WaitLoop_6AD3E0(ctx); }
DECOMP_FUNC(006AF560) { decomp::BroLvl_omaha_beach_DepotOpel2Damage_WaitTill_6AF560(ctx); }
DECOMP_FUNC(006B5660) { decomp::BroLvl_omaha_beach_SkipToDepot_WaitOnObjectLoop_6B5660(ctx); }
DECOMP_FUNC(006B8BF0) { decomp::BroLvl_omaha_beach_Event3cBeach_Wait_6B8BF0(ctx); }
DECOMP_FUNC(006B9700) { decomp::BroLvl_omaha_beach_Building2Squad_WaitTillLoop_6B9700(ctx); }
DECOMP_FUNC(006BC950) { decomp::BroLvl_omaha_beach_TrenchGuys_WaitTillLoop_6BC950(ctx); }
DECOMP_FUNC(006BD120) { decomp::BroLvl_omaha_beach_HigginsTugboat_WaitOnObjectLoop_6BD120(ctx); }
DECOMP_FUNC(006C15B0) { decomp::BroLvl_omaha_beach_WaitLoop_6C15B0(ctx); }
DECOMP_FUNC(006C9C50) { decomp::BroLvl_omaha_beach_EnteringWarehouse_WaitOnObjectLoop_6C9C50(ctx); }
DECOMP_FUNC(006CBF40) { decomp::BroLvl_omaha_beach_BarricadeRadio_WaitNotifyLoop_6CBF40(ctx); }
DECOMP_FUNC(006CD5C0) { decomp::BroLvl_omaha_beach_BoatLandingDone_Wait_6CD5C0(ctx); }
DECOMP_FUNC(006CFEA0) { decomp::BroLvl_omaha_beach_LevelScript_omaha_beach_InternalMain_WaitLoop_6CFEA0(ctx); }
