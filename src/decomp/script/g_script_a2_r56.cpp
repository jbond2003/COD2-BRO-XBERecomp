// script / g_script, agent 2 round 56: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/decomp.h"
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

// BroScr_AnimFaceWait (001C1860): (an actor, a face anim, a sound, a priority, a notify name, 'wait' or not, a time) script thread: plays the face anim and its dialogue unless a more important one runs; that one waited for in the actor's list when asked, itself again when its turn comes; then 'finished', 'interrupted' or 'failed' notified
void BroScr_AnimFaceWait(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 001C1860 push 0xFFFFFFFF
    Push(c, 0x37141Du);  // 001C1862 push 0x37141D
    c.eax = R32(c.fs_base);  // 001C1867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001C186D push eax
    W32(c.fs_base, c.esp);  // 001C186E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 001C1875 sub esp, 0x44
    Push(c, c.ebx);  // 001C1878 push ebx
    Push(c, c.ebp);  // 001C1879 push ebp
    Push(c, c.esi);  // 001C187A push esi
    Push(c, c.edi);  // 001C187B push edi
    Push(c, c.ecx);  // 001C187C push ecx
    c.ecx = R32(c.esp + 0x68u);  // 001C187D mov ecx, [esp+0x68]
    c.eax = c.esp;  // 001C1881 mov eax, esp
    W32(c.esp + 0x60u, 0x1u);  // 001C1883 mov dword ptr [esp+0x60], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 001C188B mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 001C188F mov [eax], ecx
    CallAt(c, 0x0019E050, 0x001C1896);  // 001C1891 call 0x0019E050
    c.edi = R32(c.esp + 0x6Cu);  // 001C1896 mov edi, [esp+0x6C]
    c.esp = c.esp + 0x4u;  // 001C189A add esp, 0x04
    if (c.edi == 0) {  // 001C189F jnz 0x001C18AD
        c.eax = R32(c.esp + 0x6Cu);  // 001C18A1 mov eax, [esp+0x6C]
        if (c.eax == 0) goto loc_001C227A;  // 001C18A7 jz 0x001C227A
    }
    c.edx = R32(c.esp + 0x64u);  // 001C18AD mov edx, [esp+0x64]
    Push(c, 0x6730AE8u);  // 001C18B1 push 0x6730AE8
    Push(c, c.edx);  // 001C18B6 push edx
    CallAt(c, R32(0x922188u), 0x001C18BD);  // 001C18B7 call [0x00922188]
    c.eax = R32(c.esp + 0x6Cu);  // 001C18BD mov eax, [esp+0x6C]
    Push(c, c.eax);  // 001C18C1 push eax
    CallAt(c, 0x0011DB20, 0x001C18C7);  // 001C18C2 call 0x0011DB20
    c.esi = c.eax;  // 001C18C7 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001C18C9 add esp, 0x0C
    if (c.esi == 0) {  // 001C18CE jnz 0x001C18D5
        c.esi = 0x922E94u;  // 001C18D0 mov esi, 0x922E94
    }
    Push(c, 0x3375C37u);  // 001C18D5 push 0x3375C37
    c.ecx = c.esi;  // 001C18DA mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001C18E1);  // 001C18DC call 0x0011DB70
    if (c.eax == 0) {  // 001C18E3 jnz 0x001C18F7
        c.eax = R32(0x922EC0u);  // 001C18E5 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001C18EA push eax
        Push(c, 0x3375C37u);  // 001C18EB push 0x3375C37
        c.ecx = c.esi;  // 001C18F0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001C18F7);  // 001C18F2 call 0x0011EA10
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001C18F7 cvtsi2ss xmm0, [eax]
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x70u))) goto loc_001C1E73;  // 001C1900 jb 0x001C1E73
    c.eax = R32(c.esp + 0x78u);  // 001C1906 mov eax, [esp+0x78]
    if (c.eax == 0) goto loc_001C1E73;  // 001C190C jz 0x001C1E73
    c.ecx = c.esp + 0x78u;  // 001C1912 lea ecx, [esp+0x78]
    Push(c, 0x833C88u);  // 001C1916 push 0x833C88
    Push(c, c.ecx);  // 001C191B push ecx
    CallAt(c, 0x0011D7C0, 0x001C1921);  // 001C191C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001C1921 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001C1E73;  // 001C1926 jz 0x001C1E73
    c.edx = R32(c.esp + 0x64u);  // 001C192C mov edx, [esp+0x64]
    Push(c, c.ecx);  // 001C1930 push ecx
    c.eax = c.esp;  // 001C1931 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 001C1933 mov [esp+0x6C], esp
    W32(c.eax, c.edx);  // 001C1937 mov [eax], edx
    CallAt(c, 0x001BBF70, 0x001C193E);  // 001C1939 call 0x001BBF70
    c.ecx = R32(c.esp + 0x68u);  // 001C193E mov ecx, [esp+0x68]
    c.eax = c.esp;  // 001C1942 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001C1944 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 001C1948 mov [eax], ecx
    CallAt(c, 0x00194AD0, 0x001C194F);  // 001C194A call 0x00194AD0
    c.eax = R32(c.eax);  // 001C194F mov eax, [eax]
    c.ebx = c.eax + 0x1u;  // 001C1951 lea ebx, [eax+0x01]
    c.esp = c.esp + 0x4u;  // 001C1954 add esp, 0x04
    c.ecx = c.esp + 0x38u;  // 001C1957 lea ecx, [esp+0x38]
    W32(c.esp + 0x18u, c.ebx);  // 001C195B mov [esp+0x18], ebx
    CallAt(c, 0x0045BCD0, 0x001C1964);  // 001C195F call 0x0045BCD0
    c.edx = c.esp + 0x6Cu;  // 001C1964 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 001C1968 push edx
    c.ecx = c.esp + 0x40u;  // 001C1969 lea ecx, [esp+0x40]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 001C196D mov byte ptr [esp+0x60], 0x02
    W32(c.esp + 0x3Cu, c.edi);  // 001C1972 mov [esp+0x3C], edi
    CallAt(c, 0x0011D600, 0x001C197B);  // 001C1976 call 0x0011D600
    c.ecx = R32(c.esp + 0x74u);  // 001C197B mov ecx, [esp+0x74]
    c.eax = R32(c.esp + 0x70u);  // 001C197F mov eax, [esp+0x70]
    c.edx = c.esp + 0x78u;  // 001C1983 lea edx, [esp+0x78]
    W32(c.esp + 0x40u, c.ecx);  // 001C1987 mov [esp+0x40], ecx
    Push(c, c.edx);  // 001C198B push edx
    c.ecx = c.esp + 0x48u;  // 001C198C lea ecx, [esp+0x48]
    W32(c.esp + 0x54u, c.eax);  // 001C1990 mov [esp+0x54], eax
    CallAt(c, 0x0011D600, 0x001C1999);  // 001C1994 call 0x0011D600
    c.esi = R32(c.esp + 0x7Cu);  // 001C1999 mov esi, [esp+0x7C]
    W32(c.esp + 0x10u, c.esi);  // 001C199D mov [esp+0x10], esi
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 001C19A1 movss xmm0, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001C19AE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001C19B2 jnp 0x001C19BE
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001C19B4 cvttss2si eax, xmm0
        W32(c.esp + 0x48u, c.eax);  // 001C19B8 mov [esp+0x48], eax
        goto loc_001C19C8;  // 001C19BC jmp 0x001C19C8
    }
    c.ecx = R32(0x922EC0u);  // 001C19BE mov ecx, [0x00922EC0]
    W32(c.esp + 0x48u, c.ecx);  // 001C19C4 mov [esp+0x48], ecx
loc_001C19C8:
    c.edx = c.esp + 0x38u;  // 001C19C8 lea edx, [esp+0x38]
    Push(c, c.edx);  // 001C19CC push edx
    Push(c, c.ecx);  // 001C19CD push ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 001C19CE mov ecx, [esp+0x6C]
    c.eax = c.esp;  // 001C19D2 mov eax, esp
    W32(c.esp + 0x54u, c.ebx);  // 001C19D4 mov [esp+0x54], ebx
    W32(c.esp + 0x1Cu, c.esp);  // 001C19D8 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 001C19DC mov [eax], ecx
    CallAt(c, 0x001BBF70, 0x001C19E3);  // 001C19DE call 0x001BBF70
    c.esp = c.esp + 0x4u;  // 001C19E3 add esp, 0x04
    c.ecx = c.eax;  // 001C19E6 mov ecx, eax
    CallAt(c, 0x001E5BC0, 0x001C19ED);  // 001C19E8 call 0x001E5BC0
    Push(c, 0x82652Cu);  // 001C19ED push 0x82652C
    c.ecx = c.esp + 0x6Cu;  // 001C19F2 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x001C19FB);  // 001C19F6 call 0x0011EB50
    Push(c, c.ebx);  // 001C19FB push ebx
    c.ecx = c.esp + 0x6Cu;  // 001C19FC lea ecx, [esp+0x6C]
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 001C1A00 mov byte ptr [esp+0x60], 0x03
    CallAt(c, 0x0011EC30, 0x001C1A0A);  // 001C1A05 call 0x0011EC30
    c.edx = c.esp + 0x10u;  // 001C1A0A lea edx, [esp+0x10]
    Push(c, c.edx);  // 001C1A0E push edx
    c.edx = R32(c.esp + 0x68u);  // 001C1A0F mov edx, [esp+0x68]
    c.eax = c.esp + 0x18u;  // 001C1A13 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001C1A17 push eax
    c.ecx = c.esp + 0x70u;  // 001C1A18 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 001C1A1C push ecx
    Push(c, c.ecx);  // 001C1A1D push ecx
    c.eax = c.esp;  // 001C1A1E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001C1A20 mov [esp+0x2C], esp
    Push(c, 0x19E1A0u);  // 001C1A24 push 0x19E1A0
    Push(c, 0x0u);  // 001C1A29 push 0x00
    Push(c, 0x0u);  // 001C1A2B push 0x00
    c.edi = 0xC77F1E4Du;  // 001C1A2D mov edi, 0xC77F1E4D
    Push(c, 0x0u);  // 001C1A32 push 0x00
    Push(c, 0x0u);  // 001C1A34 push 0x00
    W32(c.esp + 0x34u, c.edi);  // 001C1A36 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 001C1A3A mov [esp+0x38], edi
    W32(c.eax, c.edx);  // 001C1A3E mov [eax], edx
    CallAt(c, 0x001E51C0, 0x001C1A45);  // 001C1A40 call 0x001E51C0
    c.esp = c.esp + 0x24u;  // 001C1A45 add esp, 0x24
    W32(c.esp + 0x14u, c.esi);  // 001C1A48 mov [esp+0x14], esi
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 001C1A4C movss xmm0, dword ptr [esp+0x14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001C1A59 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001C1A5D jnp 0x001C1A9B
        c.eax = c.esp + 0x14u;  // 001C1A5F lea eax, [esp+0x14]
        Push(c, c.eax);  // 001C1A63 push eax
        c.ecx = c.esp + 0x14u;  // 001C1A64 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 001C1A68 push ecx
        c.edx = c.esp + 0x84u;  // 001C1A69 lea edx, [esp+0x84]
        Push(c, c.edx);  // 001C1A70 push edx
        Push(c, c.ecx);  // 001C1A71 push ecx
        c.ecx = R32(c.esp + 0x74u);  // 001C1A72 mov ecx, [esp+0x74]
        c.eax = c.esp;  // 001C1A76 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001C1A78 mov [esp+0x2C], esp
        Push(c, 0x19E260u);  // 001C1A7C push 0x19E260
        Push(c, 0x0u);  // 001C1A81 push 0x00
        Push(c, 0x0u);  // 001C1A83 push 0x00
        Push(c, 0x0u);  // 001C1A85 push 0x00
        Push(c, 0x0u);  // 001C1A87 push 0x00
        W32(c.esp + 0x38u, c.edi);  // 001C1A89 mov [esp+0x38], edi
        W32(c.esp + 0x34u, c.edi);  // 001C1A8D mov [esp+0x34], edi
        W32(c.eax, c.ecx);  // 001C1A91 mov [eax], ecx
        CallAt(c, 0x001E5270, 0x001C1A98);  // 001C1A93 call 0x001E5270
        c.esp = c.esp + 0x24u;  // 001C1A98 add esp, 0x24
    }
    c.edx = R32(c.esp + 0x64u);  // 001C1A9B mov edx, [esp+0x64]
    c.eax = c.edi;  // 001C1A9F mov eax, edi
    Push(c, c.eax);  // 001C1AA1 push eax
    Push(c, c.ecx);  // 001C1AA2 push ecx
    c.eax = c.esp;  // 001C1AA3 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001C1AA5 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 001C1AA9 mov [eax], edx
    CallAt(c, 0x0011E570, 0x001C1AB0);  // 001C1AAB call 0x0011E570
    c.ebx = R32(0x922EC0u);  // 001C1AB0 mov ebx, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 001C1AB6 add esp, 0x08
    c.edi = 0u;  // 001C1AB9 xor edi, edi
    c.ebp = 0u;  // 001C1ABB xor ebp, ebp
    c.ecx = c.ecx;  // 001C1ABD lea ecx, [ecx]
loc_001C1AC0:
    c.eax = R32(c.esp + 0x64u);  // 001C1AC0 mov eax, [esp+0x64]
    Push(c, c.eax);  // 001C1AC4 push eax
    CallAt(c, 0x0011DB20, 0x001C1ACA);  // 001C1AC5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001C1ACA add esp, 0x04
    if (c.eax == 0) {  // 001C1ACF jnz 0x001C1AD6
        c.eax = 0x922E94u;  // 001C1AD1 mov eax, 0x922E94
    }
    Push(c, 0x53FE992u);  // 001C1AD6 push 0x53FE992
    c.ecx = c.eax;  // 001C1ADB mov ecx, eax
    CallAt(c, 0x001E6070, 0x001C1AE2);  // 001C1ADD call 0x001E6070
    c.eax = R32(c.eax + 0x8u);  // 001C1AE2 mov eax, [eax+0x08]
    c.ecx = 0u;  // 001C1AE5 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001C1AE9 setl cl
    c.eax = c.ecx;  // 001C1AEC mov eax, ecx
    if (c.eax != 0) {  // 001C1AF0 jz 0x001C1B42
        c.edx = R32(c.esp + 0x64u);  // 001C1AF2 mov edx, [esp+0x64]
        Push(c, c.edx);  // 001C1AF6 push edx
        CallAt(c, 0x0011DB20, 0x001C1AFC);  // 001C1AF7 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001C1AFC add esp, 0x04
        if (c.eax == 0) {  // 001C1B01 jnz 0x001C1B08
            c.eax = 0x922E94u;  // 001C1B03 mov eax, 0x922E94
        }
        Push(c, 0x53FE992u);  // 001C1B08 push 0x53FE992
        c.ecx = c.eax;  // 001C1B0D mov ecx, eax
        CallAt(c, 0x001E6070, 0x001C1B14);  // 001C1B0F call 0x001E6070
        c.esi = c.eax;  // 001C1B14 mov esi, eax
        if (c.edi >= R32(c.esi + 0x8u)) {  // 001C1B19 jb 0x001C1B2A
            c.eax = c.edi + 0x1u;  // 001C1B1B lea eax, [edi+0x01]
            c.ecx = c.eax + 0x3u;  // 001C1B1E lea ecx, [eax+0x03]
            Push(c, c.ecx);  // 001C1B21 push ecx
            Push(c, c.eax);  // 001C1B22 push eax
            c.ecx = c.esi;  // 001C1B23 mov ecx, esi
            CallAt(c, 0x001E59F0, 0x001C1B2A);  // 001C1B25 call 0x001E59F0
        }
        c.eax = R32(c.esi);  // 001C1B2A mov eax, [esi]
        c.edx = R32(c.esp + 0x18u);  // 001C1B2C mov edx, [esp+0x18]
        c.ecx = R32(c.eax + c.ebp * 1 + 0x14u);  // 001C1B30 mov ecx, [eax+ebp*1+0x14]
        c.eax = c.eax + c.ebp;  // 001C1B34 add eax, ebp
        if (c.ecx != c.edx) {  // 001C1B38 jz 0x001C1B40
            c.edi = c.edi + 1u;  // 001C1B3A inc edi
            c.ebp = c.ebp + 0x1Cu;  // 001C1B3B add ebp, 0x1C
            goto loc_001C1AC0;  // 001C1B3E jmp 0x001C1AC0
        }
        c.ebx = c.edi;  // 001C1B40 mov ebx, edi
    }
    c.eax = R32(c.esp + 0x64u);  // 001C1B42 mov eax, [esp+0x64]
    Push(c, 0x825EA8u);  // 001C1B46 push 0x825EA8
    Push(c, c.eax);  // 001C1B4B push eax
    CallAt(c, 0x0011DB20, 0x001C1B51);  // 001C1B4C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001C1B51 add esp, 0x04
    if (c.eax == 0) {  // 001C1B56 jnz 0x001C1B5D
        c.eax = 0x922E94u;  // 001C1B58 mov eax, 0x922E94
    }
    Push(c, 0x1CC76848u);  // 001C1B5D push 0x1CC76848
    c.ecx = c.eax;  // 001C1B62 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001C1B69);  // 001C1B64 call 0x00458DA0
    Push(c, c.eax);  // 001C1B69 push eax
    CallAt(c, 0x0011D7C0, 0x001C1B6F);  // 001C1B6A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001C1B6F add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001C1B74 jz 0x001C1CD5
        c.ecx = R32(c.esp + 0x80u);  // 001C1B7A mov ecx, [esp+0x80]
        c.edx = R32(0x922EA4u);  // 001C1B81 mov edx, [0x00922EA4]
        Push(c, c.ecx);  // 001C1B87 push ecx
        Push(c, c.edx);  // 001C1B88 push edx
        Push(c, c.ecx);  // 001C1B89 push ecx
        c.ecx = c.esp;  // 001C1B8A mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 001C1B8C mov [esp+0x28], esp
        Push(c, 0x922E90u);  // 001C1B90 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001C1B9A);  // 001C1B95 call 0x0011D5E0
        c.eax = R32(c.esp + 0x70u);  // 001C1B9A mov eax, [esp+0x70]
        Push(c, c.eax);  // 001C1B9E push eax
        W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 001C1B9F mov byte ptr [esp+0x6C], 0x04
        CallAt(c, 0x0011DB20, 0x001C1BA9);  // 001C1BA4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001C1BA9 add esp, 0x04
        if (c.eax == 0) {  // 001C1BAE jnz 0x001C1BB5
            c.eax = 0x922E94u;  // 001C1BB0 mov eax, 0x922E94
        }
        Push(c, 0x53FE992u);  // 001C1BB5 push 0x53FE992
        c.ecx = c.eax;  // 001C1BBA mov ecx, eax
        CallAt(c, 0x001E6070, 0x001C1BC1);  // 001C1BBC call 0x001E6070
        c.edi = c.eax;  // 001C1BC1 mov edi, eax
        if (c.ebx >= R32(c.edi + 0x8u)) {  // 001C1BC6 jb 0x001C1BD7
            c.ecx = c.ebx + 0x4u;  // 001C1BC8 lea ecx, [ebx+0x04]
            Push(c, c.ecx);  // 001C1BCB push ecx
            c.edx = c.ebx + 0x1u;  // 001C1BCC lea edx, [ebx+0x01]
            Push(c, c.edx);  // 001C1BCF push edx
            c.ecx = c.edi;  // 001C1BD0 mov ecx, edi
            CallAt(c, 0x001E59F0, 0x001C1BD7);  // 001C1BD2 call 0x001E59F0
        }
        c.eax = R32(c.edi);  // 001C1BD7 mov eax, [edi]
        c.ecx = R32(c.esp + 0x70u);  // 001C1BD9 mov ecx, [esp+0x70]
        c.esi = c.ebx;  // 001C1BDD mov esi, ebx
        c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x1Cu));  // 001C1BDF imul esi, esi, 0x1C
        c.eax = c.eax + c.esi;  // 001C1BE2 add eax, esi
        c.eax = R32(c.eax + 0x8u);  // 001C1BE4 mov eax, [eax+0x08]
        Push(c, c.eax);  // 001C1BE7 push eax
        Push(c, c.ecx);  // 001C1BE8 push ecx
        CallAt(c, 0x0011DB20, 0x001C1BEE);  // 001C1BE9 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001C1BEE add esp, 0x04
        if (c.eax == 0) {  // 001C1BF3 jnz 0x001C1BFA
            c.eax = 0x922E94u;  // 001C1BF5 mov eax, 0x922E94
        }
        Push(c, 0x53FE992u);  // 001C1BFA push 0x53FE992
        c.ecx = c.eax;  // 001C1BFF mov ecx, eax
        CallAt(c, 0x001E6070, 0x001C1C06);  // 001C1C01 call 0x001E6070
        c.edi = c.eax;  // 001C1C06 mov edi, eax
        if (c.ebx >= R32(c.edi + 0x8u)) {  // 001C1C0B jb 0x001C1C1C
            c.edx = c.ebx + 0x4u;  // 001C1C0D lea edx, [ebx+0x04]
            Push(c, c.edx);  // 001C1C10 push edx
            c.eax = c.ebx + 0x1u;  // 001C1C11 lea eax, [ebx+0x01]
            Push(c, c.eax);  // 001C1C14 push eax
            c.ecx = c.edi;  // 001C1C15 mov ecx, edi
            CallAt(c, 0x001E59F0, 0x001C1C1C);  // 001C1C17 call 0x001E59F0
        }
        c.eax = R32(c.edi);  // 001C1C1C mov eax, [edi]
        c.ecx = R32(c.eax + c.esi * 1 + 0x18u);  // 001C1C1E mov ecx, [eax+esi*1+0x18]
        c.edx = R32(c.esp + 0x74u);  // 001C1C22 mov edx, [esp+0x74]
        c.eax = c.eax + c.esi;  // 001C1C26 add eax, esi
        Push(c, c.ecx);  // 001C1C28 push ecx
        Push(c, c.edx);  // 001C1C29 push edx
        CallAt(c, 0x0011DB20, 0x001C1C2F);  // 001C1C2A call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001C1C2F add esp, 0x04
        if (c.eax == 0) {  // 001C1C34 jnz 0x001C1C3B
            c.eax = 0x922E94u;  // 001C1C36 mov eax, 0x922E94
        }
        Push(c, 0x53FE992u);  // 001C1C3B push 0x53FE992
        c.ecx = c.eax;  // 001C1C40 mov ecx, eax
        CallAt(c, 0x001E6070, 0x001C1C47);  // 001C1C42 call 0x001E6070
        c.edi = c.eax;  // 001C1C47 mov edi, eax
        if (c.ebx >= R32(c.edi + 0x8u)) {  // 001C1C4C jb 0x001C1C5D
            c.eax = c.ebx + 0x4u;  // 001C1C4E lea eax, [ebx+0x04]
            Push(c, c.eax);  // 001C1C51 push eax
            c.ecx = c.ebx + 0x1u;  // 001C1C52 lea ecx, [ebx+0x01]
            Push(c, c.ecx);  // 001C1C55 push ecx
            c.ecx = c.edi;  // 001C1C56 mov ecx, edi
            CallAt(c, 0x001E59F0, 0x001C1C5D);  // 001C1C58 call 0x001E59F0
        }
        c.eax = R32(c.edi);  // 001C1C5D mov eax, [edi]
        Push(c, c.ecx);  // 001C1C5F push ecx
        c.eax = c.eax + c.esi;  // 001C1C60 add eax, esi
        c.eax = c.eax + 0x4u;  // 001C1C62 add eax, 0x04
        c.ecx = c.esp;  // 001C1C65 mov ecx, esp
        W32(c.esp + 0x30u, c.esp);  // 001C1C67 mov [esp+0x30], esp
        Push(c, c.eax);  // 001C1C6B push eax
        CallAt(c, 0x0011D5E0, 0x001C1C71);  // 001C1C6C call 0x0011D5E0
        c.edx = R32(c.esp + 0x7Cu);  // 001C1C71 mov edx, [esp+0x7C]
        Push(c, c.edx);  // 001C1C75 push edx
        W8(c.esp + 0x78u, uint8_t(0x5u));  // 001C1C76 mov byte ptr [esp+0x78], 0x05
        CallAt(c, 0x0011DB20, 0x001C1C80);  // 001C1C7B call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001C1C80 add esp, 0x04
        if (c.eax == 0) {  // 001C1C85 jnz 0x001C1C8C
            c.eax = 0x922E94u;  // 001C1C87 mov eax, 0x922E94
        }
        Push(c, 0x53FE992u);  // 001C1C8C push 0x53FE992
        c.ecx = c.eax;  // 001C1C91 mov ecx, eax
        CallAt(c, 0x001E6070, 0x001C1C98);  // 001C1C93 call 0x001E6070
        c.edi = c.eax;  // 001C1C98 mov edi, eax
        if (c.ebx >= R32(c.edi + 0x8u)) {  // 001C1C9D jb 0x001C1CAE
            c.eax = c.ebx + 0x4u;  // 001C1C9F lea eax, [ebx+0x04]
            Push(c, c.eax);  // 001C1CA2 push eax
            c.ecx = c.ebx + 0x1u;  // 001C1CA3 lea ecx, [ebx+0x01]
            Push(c, c.ecx);  // 001C1CA6 push ecx
            c.ecx = c.edi;  // 001C1CA7 mov ecx, edi
            CallAt(c, 0x001E59F0, 0x001C1CAE);  // 001C1CA9 call 0x001E59F0
        }
        c.eax = R32(c.edi);  // 001C1CAE mov eax, [edi]
        c.edx = R32(c.eax + c.esi * 1);  // 001C1CB0 mov edx, [eax+esi*1]
        c.eax = c.eax + c.esi;  // 001C1CB3 add eax, esi
        Push(c, c.edx);  // 001C1CB5 push edx
        Push(c, c.ecx);  // 001C1CB6 push ecx
        c.ecx = R32(c.esp + 0x84u);  // 001C1CB7 mov ecx, [esp+0x84]
        c.eax = c.esp;  // 001C1CBE mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 001C1CC0 mov [esp+0x3C], esp
        W32(c.eax, c.ecx);  // 001C1CC4 mov [eax], ecx
        W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 001C1CC6 mov byte ptr [esp+0x7C], 0x03
        CallAt(c, 0x001C1860, 0x001C1CD0);  // 001C1CCB call 0x001C1860
        c.esp = c.esp + 0x20u;  // 001C1CD0 add esp, 0x20
        goto loc_001C1D1E;  // 001C1CD3 jmp 0x001C1D1E
    }
    c.esi = R32(c.esp + 0x74u);  // 001C1CD5 mov esi, [esp+0x74]
    if (c.esi == R32(0x922EB4u)) goto loc_001C1D1E;  // 001C1CDF jz 0x001C1D1E
    c.edx = R32(c.esp + 0x64u);  // 001C1CE1 mov edx, [esp+0x64]
    Push(c, 0x83AE08u);  // 001C1CE5 push 0x83AE08
    Push(c, c.edx);  // 001C1CEA push edx
    CallAt(c, 0x0011DB20, 0x001C1CF0);  // 001C1CEB call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001C1CF0 add esp, 0x04
    if (c.eax == 0) {  // 001C1CF5 jnz 0x001C1CFC
        c.eax = 0x922E94u;  // 001C1CF7 mov eax, 0x922E94
    }
    Push(c, 0xA264FBF5u);  // 001C1CFC push 0xA264FBF5
    c.ecx = c.eax;  // 001C1D01 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001C1D08);  // 001C1D03 call 0x00458DA0
    c.ecx = c.eax;  // 001C1D08 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001C1D0F);  // 001C1D0A call 0x0011DD20
    c.eax = R32(c.esp + 0x64u);  // 001C1D0F mov eax, [esp+0x64]
    Push(c, c.esi);  // 001C1D13 push esi
    Push(c, c.eax);  // 001C1D14 push eax
    CallAt(c, R32(0x9221A4u), 0x001C1D1B);  // 001C1D15 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001C1D1B add esp, 0x08
loc_001C1D1E:
    c.ecx = R32(c.esp + 0x64u);  // 001C1D1E mov ecx, [esp+0x64]
    Push(c, c.ecx);  // 001C1D22 push ecx
    CallAt(c, 0x0011DB20, 0x001C1D28);  // 001C1D23 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001C1D28 add esp, 0x04
    if (c.eax == 0) {  // 001C1D2D jnz 0x001C1D34
        c.eax = 0x922E94u;  // 001C1D2F mov eax, 0x922E94
    }
    Push(c, 0x53FE992u);  // 001C1D34 push 0x53FE992
    c.ecx = c.eax;  // 001C1D39 mov ecx, eax
    CallAt(c, 0x001E6070, 0x001C1D40);  // 001C1D3B call 0x001E6070
    c.ebp = R32(c.eax);  // 001C1D40 mov ebp, [eax]
    c.edi = 0u;  // 001C1D42 xor edi, edi
loc_001C1D44:
    c.edx = R32(c.esp + 0x64u);  // 001C1D44 mov edx, [esp+0x64]
    Push(c, c.edx);  // 001C1D48 push edx
    CallAt(c, 0x0011DB20, 0x001C1D4E);  // 001C1D49 call 0x0011DB20
    c.esi = c.eax;  // 001C1D4E mov esi, eax
    c.esp = c.esp + 0x4u;  // 001C1D50 add esp, 0x04
    if (c.esi == c.edi) {  // 001C1D55 jnz 0x001C1D5C
        c.esi = 0x922E94u;  // 001C1D57 mov esi, 0x922E94
    }
    Push(c, 0x53FE992u);  // 001C1D5C push 0x53FE992
    c.ecx = c.esi;  // 001C1D61 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001C1D68);  // 001C1D63 call 0x0011DB70
    if (c.eax == c.edi) {  // 001C1D6A jnz 0x001C1D93
        W32(c.esp + 0x20u, c.edi);  // 001C1D6C mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edi);  // 001C1D70 mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.edi);  // 001C1D74 mov [esp+0x28], edi
        c.eax = c.esp + 0x20u;  // 001C1D78 lea eax, [esp+0x20]
        Push(c, c.eax);  // 001C1D7C push eax
        Push(c, 0x53FE992u);  // 001C1D7D push 0x53FE992
        c.ecx = c.esi;  // 001C1D82 mov ecx, esi
        W8(c.esp + 0x64u, uint8_t(0x6u));  // 001C1D84 mov byte ptr [esp+0x64], 0x06
        CallAt(c, 0x001E5FA0, 0x001C1D8E);  // 001C1D89 call 0x001E5FA0
        W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 001C1D8E mov byte ptr [esp+0x5C], 0x03
    }
    c.eax = R32(c.eax);  // 001C1D93 mov eax, [eax]
    c.ecx = R32(c.eax + 0x8u);  // 001C1D95 mov ecx, [eax+0x08]
    c.edx = R32(c.eax);  // 001C1D98 mov edx, [eax]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 001C1D9A imul ecx, ecx, 0x1C
    c.ecx = c.ecx + c.edx;  // 001C1D9D add ecx, edx
    if (c.ebp != c.ecx) {  // 001C1DA1 jz 0x001C1E52
        c.edx = R32(c.esp + 0x64u);  // 001C1DA7 mov edx, [esp+0x64]
        Push(c, c.edx);  // 001C1DAB push edx
        CallAt(c, 0x0011DB20, 0x001C1DB1);  // 001C1DAC call 0x0011DB20
        c.esi = c.eax;  // 001C1DB1 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001C1DB3 add esp, 0x04
        if (c.esi == c.edi) {  // 001C1DB8 jnz 0x001C1DBF
            c.esi = 0x922E94u;  // 001C1DBA mov esi, 0x922E94
        }
        Push(c, 0x53FE992u);  // 001C1DBF push 0x53FE992
        c.ecx = c.esi;  // 001C1DC4 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001C1DCB);  // 001C1DC6 call 0x0011DB70
        if (c.eax == c.edi) {  // 001C1DCD jnz 0x001C1DF6
            W32(c.esp + 0x2Cu, c.edi);  // 001C1DCF mov [esp+0x2C], edi
            W32(c.esp + 0x30u, c.edi);  // 001C1DD3 mov [esp+0x30], edi
            W32(c.esp + 0x34u, c.edi);  // 001C1DD7 mov [esp+0x34], edi
            c.eax = c.esp + 0x2Cu;  // 001C1DDB lea eax, [esp+0x2C]
            Push(c, c.eax);  // 001C1DDF push eax
            Push(c, 0x53FE992u);  // 001C1DE0 push 0x53FE992
            c.ecx = c.esi;  // 001C1DE5 mov ecx, esi
            W8(c.esp + 0x64u, uint8_t(0x8u));  // 001C1DE7 mov byte ptr [esp+0x64], 0x08
            CallAt(c, 0x001E5FA0, 0x001C1DF1);  // 001C1DEC call 0x001E5FA0
            W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 001C1DF1 mov byte ptr [esp+0x5C], 0x03
        }
        c.esi = R32(c.eax);  // 001C1DF6 mov esi, [eax]
        if (c.ebx >= R32(c.esi + 0x8u)) {  // 001C1DFB jb 0x001C1E0C
            c.ecx = c.ebx + 0x4u;  // 001C1DFD lea ecx, [ebx+0x04]
            Push(c, c.ecx);  // 001C1E00 push ecx
            c.edx = c.ebx + 0x1u;  // 001C1E01 lea edx, [ebx+0x01]
            Push(c, c.edx);  // 001C1E04 push edx
            c.ecx = c.esi;  // 001C1E05 mov ecx, esi
            CallAt(c, 0x001E59F0, 0x001C1E0C);  // 001C1E07 call 0x001E59F0
        }
        c.ecx = R32(c.esi);  // 001C1E0C mov ecx, [esi]
        c.eax = c.ebx;  // 001C1E0E mov eax, ebx
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 001C1E10 imul eax, eax, 0x1C
        c.edx = R32(c.eax + c.ecx * 1 + 0x14u);  // 001C1E13 mov edx, [eax+ecx*1+0x14]
        c.eax = c.eax + c.ecx;  // 001C1E17 add eax, ecx
        c.ecx = R32(c.ebp + 0x14u);  // 001C1E19 mov ecx, [ebp+0x14]
        if (c.ecx != c.edx) {  // 001C1E1E jz 0x001C1E28
            c.ebp = c.ebp + 0x1Cu;  // 001C1E20 add ebp, 0x1C
            goto loc_001C1D44;  // 001C1E23 jmp 0x001C1D44
        }
        c.edx = R32(c.esp + 0x64u);  // 001C1E28 mov edx, [esp+0x64]
        Push(c, c.ebp);  // 001C1E2C push ebp
        Push(c, c.edx);  // 001C1E2D push edx
        CallAt(c, 0x0011DB20, 0x001C1E33);  // 001C1E2E call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001C1E33 add esp, 0x04
        if (c.eax == c.edi) {  // 001C1E38 jnz 0x001C1E3F
            c.eax = 0x922E94u;  // 001C1E3A mov eax, 0x922E94
        }
        Push(c, 0x53FE992u);  // 001C1E3F push 0x53FE992
        c.ecx = c.eax;  // 001C1E44 mov ecx, eax
        CallAt(c, 0x001E6070, 0x001C1E4B);  // 001C1E46 call 0x001E6070
        c.ecx = c.eax;  // 001C1E4B mov ecx, eax
        CallAt(c, 0x001E4880, 0x001C1E52);  // 001C1E4D call 0x001E4880
    }
    c.ecx = c.esp + 0x68u;  // 001C1E52 lea ecx, [esp+0x68]
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 001C1E56 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011D640, 0x001C1E60);  // 001C1E5B call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 001C1E60 lea ecx, [esp+0x38]
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 001C1E64 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x00458FD0, 0x001C1E6E);  // 001C1E69 call 0x00458FD0
    goto loc_001C227A;  // 001C1E6E jmp 0x001C227A
loc_001C1E73:
    c.eax = R32(c.esp + 0x64u);  // 001C1E73 mov eax, [esp+0x64]
    Push(c, c.eax);  // 001C1E77 push eax
    CallAt(c, 0x0011DB20, 0x001C1E7D);  // 001C1E78 call 0x0011DB20
    c.esi = c.eax;  // 001C1E7D mov esi, eax
    c.esp = c.esp + 0x4u;  // 001C1E7F add esp, 0x04
    if (c.esi == 0) {  // 001C1E84 jnz 0x001C1E8B
        c.esi = 0x922E94u;  // 001C1E86 mov esi, 0x922E94
    }
    Push(c, 0x3375C37u);  // 001C1E8B push 0x3375C37
    c.ecx = c.esi;  // 001C1E90 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001C1E97);  // 001C1E92 call 0x0011DB70
    if (c.eax == 0) {  // 001C1E99 jnz 0x001C1EAD
        c.eax = R32(0x922EC0u);  // 001C1E9B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001C1EA0 push eax
        Push(c, 0x3375C37u);  // 001C1EA1 push 0x3375C37
        c.ecx = c.esi;  // 001C1EA6 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001C1EAD);  // 001C1EA8 call 0x0011EA10
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001C1EAD cvtsi2ss xmm0, [eax]
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 001C1EB1 movss xmm1, dword ptr [esp+0x70]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_001C2231;  // 001C1EBA jb 0x001C2231
    c.ecx = R32(c.esp + 0x64u);  // 001C1EC0 mov ecx, [esp+0x64]
    Push(c, 0xAD9B8A7Bu);  // 001C1EC4 push 0xAD9B8A7B
    Push(c, c.ecx);  // 001C1EC9 push ecx
    CallAt(c, R32(0x9221A4u), 0x001C1ED0);  // 001C1ECA call [0x009221A4]
    Push(c, 0x2u);  // 001C1ED0 push 0x02
    CallAt(c, 0x0011E540, 0x001C1ED7);  // 001C1ED2 call 0x0011E540
    c.edx = R32(c.esp + 0x70u);  // 001C1ED7 mov edx, [esp+0x70]
    Push(c, 0xAD9B8A7Bu);  // 001C1EDB push 0xAD9B8A7B
    Push(c, c.edx);  // 001C1EE0 push edx
    CallAt(c, R32(0x922188u), 0x001C1EE7);  // 001C1EE1 call [0x00922188]
    c.ebx = R32(c.esp + 0x88u);  // 001C1EE7 mov ebx, [esp+0x88]
    c.eax = R32(0x922EB4u);  // 001C1EEE mov eax, [0x00922EB4]
    c.esp = c.esp + 0x14u;  // 001C1EF3 add esp, 0x14
    if (c.ebx == c.eax) goto loc_001C1F5E;  // 001C1EF8 jz 0x001C1F5E
    Push(c, c.ecx);  // 001C1EFA push ecx
    c.ecx = R32(c.esp + 0x68u);  // 001C1EFB mov ecx, [esp+0x68]
    W32(c.esp + 0x6Cu, c.esp);  // 001C1EFF mov [esp+0x6C], esp
    c.eax = c.esp;  // 001C1F03 mov eax, esp
    c.edx = c.esp + 0x6Cu;  // 001C1F05 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 001C1F09 push edx
    W32(c.eax, c.ecx);  // 001C1F0A mov [eax], ecx
    CallAt(c, 0x00196FC0, 0x001C1F11);  // 001C1F0C call 0x00196FC0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001C1F11 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001C1F13 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001C1F5E;  // 001C1F18 jz 0x001C1F5E
    Push(c, 0x826520u);  // 001C1F1A push 0x826520
    Push(c, c.ecx);  // 001C1F1F push ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 001C1F20 mov ecx, [esp+0x6C]
    c.eax = c.esp;  // 001C1F24 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 001C1F26 mov [esp+0x70], esp
    W32(c.eax, c.ecx);  // 001C1F2A mov [eax], ecx
    CallAt(c, 0x00193D10, 0x001C1F31);  // 001C1F2C call 0x00193D10
    c.esp = c.esp + 0x4u;  // 001C1F31 add esp, 0x04
    c.ecx = c.eax;  // 001C1F34 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001C1F3B);  // 001C1F36 call 0x0011DD20
    c.edx = R32(c.esp + 0x64u);  // 001C1F3B mov edx, [esp+0x64]
    Push(c, c.ecx);  // 001C1F3F push ecx
    c.eax = c.esp;  // 001C1F40 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 001C1F42 mov [esp+0x6C], esp
    W32(c.eax, c.edx);  // 001C1F46 mov [eax], edx
    CallAt(c, 0x00196F80, 0x001C1F4D);  // 001C1F48 call 0x00196F80
    c.eax = R32(c.eax);  // 001C1F4D mov eax, [eax]
    Push(c, c.eax);  // 001C1F4F push eax
    c.eax = R32(c.esp + 0x6Cu);  // 001C1F50 mov eax, [esp+0x6C]
    Push(c, c.eax);  // 001C1F54 push eax
    CallAt(c, R32(0x9221A4u), 0x001C1F5B);  // 001C1F55 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 001C1F5B add esp, 0x0C
loc_001C1F5E:
    Push(c, c.ecx);  // 001C1F5E push ecx
    c.ecx = R32(c.esp + 0x68u);  // 001C1F5F mov ecx, [esp+0x68]
    c.eax = c.esp;  // 001C1F63 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 001C1F65 mov [esp+0x6C], esp
    W32(c.eax, c.ecx);  // 001C1F69 mov [eax], ecx
    CallAt(c, 0x0018FA70, 0x001C1F70);  // 001C1F6B call 0x0018FA70
    c.edx = R32(c.esp + 0x74u);  // 001C1F70 mov edx, [esp+0x74]
    c.esp = c.esp + 0x4u;  // 001C1F74 add esp, 0x04
    W32(c.esp + 0x68u, c.edx);  // 001C1F77 mov [esp+0x68], edx
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 001C1F7B movss xmm0, dword ptr [esp+0x68]
    fa = c.xmm[0].f[0]; fb = F(0x922EACu);
    c.ecx = c.eax;  // 001C1F88 mov ecx, eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 001C1F8A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001C1F8E jnp 0x001C1F98
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001C1F90 cvttss2si eax, xmm0
        W32(c.ecx, c.eax);  // 001C1F94 mov [ecx], eax
        goto loc_001C1FA0;  // 001C1F96 jmp 0x001C1FA0
    }
    c.edx = R32(0x922EC0u);  // 001C1F98 mov edx, [0x00922EC0]
    W32(c.ecx, c.edx);  // 001C1F9E mov [ecx], edx
loc_001C1FA0:
    c.ecx = R32(c.esp + 0x64u);  // 001C1FA0 mov ecx, [esp+0x64]
    c.eax = c.esp + 0x6Cu;  // 001C1FA4 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 001C1FA8 push eax
    Push(c, c.ecx);  // 001C1FA9 push ecx
    CallAt(c, 0x0011DB20, 0x001C1FAF);  // 001C1FAA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001C1FAF add esp, 0x04
    if (c.eax == 0) {  // 001C1FB4 jnz 0x001C1FBB
        c.eax = 0x922E94u;  // 001C1FB6 mov eax, 0x922E94
    }
    Push(c, 0x22950D34u);  // 001C1FBB push 0x22950D34
    c.ecx = c.eax;  // 001C1FC0 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001C1FC7);  // 001C1FC2 call 0x00458DA0
    c.ecx = c.eax;  // 001C1FC7 mov ecx, eax
    CallAt(c, 0x0011D600, 0x001C1FCE);  // 001C1FC9 call 0x0011D600
    c.edx = R32(c.esp + 0x64u);  // 001C1FCE mov edx, [esp+0x64]
    Push(c, c.ecx);  // 001C1FD2 push ecx
    c.eax = c.esp;  // 001C1FD3 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 001C1FD5 mov [esp+0x6C], esp
    W32(c.eax, c.edx);  // 001C1FD9 mov [eax], edx
    CallAt(c, 0x00196F80, 0x001C1FE0);  // 001C1FDB call 0x00196F80
    W32(c.eax, c.ebx);  // 001C1FE0 mov [eax], ebx
    c.ecx = R32(c.esp + 0x68u);  // 001C1FE2 mov ecx, [esp+0x68]
    c.eax = c.esp;  // 001C1FE6 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 001C1FE8 mov [esp+0x6C], esp
    W32(c.eax, c.ecx);  // 001C1FEC mov [eax], ecx
    CallAt(c, 0x001937B0, 0x001C1FF3);  // 001C1FEE call 0x001937B0
    W32(c.eax, 0x1u);  // 001C1FF3 mov dword ptr [eax], 0x01
    c.edx = R32(c.esp + 0x68u);  // 001C1FF9 mov edx, [esp+0x68]
    c.eax = c.esp;  // 001C1FFD mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 001C1FFF mov [esp+0x6C], esp
    W32(c.eax, c.edx);  // 001C2003 mov [eax], edx
    CallAt(c, 0x001947B0, 0x001C200A);  // 001C2005 call 0x001947B0
    c.esp = c.esp + 0x4u;  // 001C200A add esp, 0x04
    ua = c.edi;
    W32(c.eax, 0x1u);  // 001C200F mov dword ptr [eax], 0x01
    if (ua != 0) {  // 001C2015 jz 0x001C2077
        c.eax = R32(c.esp + 0x64u);  // 001C2017 mov eax, [esp+0x64]
        Push(c, 0x1u);  // 001C201B push 0x01
        Push(c, 0x3F800000u);  // 001C201D push 0x3F800000
        Push(c, 0x3DCCCCCDu);  // 001C2022 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001C2027 push 0x3F800000
        Push(c, c.edi);  // 001C202C push edi
        Push(c, 0x1C859D65u);  // 001C202D push 0x1C859D65
        Push(c, c.eax);  // 001C2032 push eax
        CallAt(c, R32(0x9225E0u), 0x001C2039);  // 001C2033 call [0x009225E0]
        c.ecx = R32(c.esp + 0x80u);  // 001C2039 mov ecx, [esp+0x80]
        c.esp = c.esp + 0x18u;  // 001C2040 add esp, 0x18
        c.eax = c.esp;  // 001C2043 mov eax, esp
        W32(c.esp + 0x6Cu, c.esp);  // 001C2045 mov [esp+0x6C], esp
        W32(c.eax, c.ecx);  // 001C2049 mov [eax], ecx
        CallAt(c, 0x001937B0, 0x001C2050);  // 001C204B call 0x001937B0
        W32(c.eax, 0x0u);  // 001C2050 mov dword ptr [eax], 0x00
        c.edx = R32(c.esp + 0x68u);  // 001C2056 mov edx, [esp+0x68]
        c.eax = c.esp;  // 001C205A mov eax, esp
        W32(c.esp + 0x6Cu, c.esp);  // 001C205C mov [esp+0x6C], esp
        Push(c, 0x1B7BC0u);  // 001C2060 push 0x1B7BC0
        Push(c, 0x0u);  // 001C2065 push 0x00
        Push(c, 0x0u);  // 001C2067 push 0x00
        Push(c, 0x0u);  // 001C2069 push 0x00
        Push(c, 0x0u);  // 001C206B push 0x00
        W32(c.eax, c.edx);  // 001C206D mov [eax], edx
        CallAt(c, 0x0011B4D0, 0x001C2074);  // 001C206F call 0x0011B4D0
        c.esp = c.esp + 0x18u;  // 001C2074 add esp, 0x18
    }
    c.eax = R32(c.esp + 0x6Cu);  // 001C2077 mov eax, [esp+0x6C]
    if (c.eax == 0) goto loc_001C2160;  // 001C207D jz 0x001C2160
    if (c.edi == 0) goto loc_001C20E2;  // 001C2085 jz 0x001C20E2
    c.ecx = R32(c.esp + 0x64u);  // 001C2087 mov ecx, [esp+0x64]
    c.eax = c.esp + 0x68u;  // 001C208B lea eax, [esp+0x68]
    Push(c, c.eax);  // 001C208F push eax
    Push(c, c.edi);  // 001C2090 push edi
    Push(c, c.ecx);  // 001C2091 push ecx
    W32(c.esp + 0x74u, 0x84F611FFu);  // 001C2092 mov dword ptr [esp+0x74], 0x84F611FF
    CallAt(c, R32(0x9225D0u), 0x001C20A0);  // 001C209A call [0x009225D0]
    c.esp = c.esp + 0xCu;  // 001C20A0 add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_001C20E2;  // 001C20A5 jz 0x001C20E2
    Push(c, c.ecx);  // 001C20A7 push ecx
    c.eax = c.esp;  // 001C20A8 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 001C20AA mov [esp+0x6C], esp
    Push(c, c.ecx);  // 001C20AE push ecx
    W32(c.eax, 0x0u);  // 001C20AF mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 001C20B5 mov eax, esp
    W32(c.eax, 0x0u);  // 001C20B7 mov dword ptr [eax], 0x00
    c.edx = R32(c.esp + 0x6Cu);  // 001C20BD mov edx, [esp+0x6C]
    W32(c.esp + 0x70u, c.esp);  // 001C20C1 mov [esp+0x70], esp
    c.eax = 0x84F611FFu;  // 001C20C5 mov eax, 0x84F611FF
    Push(c, c.eax);  // 001C20CA push eax
    c.ecx = 0x1C859D65u;  // 001C20CB mov ecx, 0x1C859D65
    Push(c, c.ecx);  // 001C20D0 push ecx
    Push(c, c.ecx);  // 001C20D1 push ecx
    c.eax = c.esp;  // 001C20D2 mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 001C20D4 mov [esp+0x7C], esp
    W32(c.eax, c.edx);  // 001C20D8 mov [eax], edx
    CallAt(c, 0x0011E650, 0x001C20DF);  // 001C20DA call 0x0011E650
    c.esp = c.esp + 0x14u;  // 001C20DF add esp, 0x14
loc_001C20E2:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x80u)));  // 001C20E2 mov al, byte ptr [esp+0x80]
    if ((c.eax & 0xFF) != 0) {  // 001C20EB jz 0x001C2141
        c.ecx = R32(c.esp + 0x64u);  // 001C20ED mov ecx, [esp+0x64]
        Push(c, 0x1u);  // 001C20F1 push 0x01
        Push(c, 0x91935CA7u);  // 001C20F3 push 0x91935CA7
        c.eax = c.esp + 0x74u;  // 001C20F8 lea eax, [esp+0x74]
        Push(c, c.eax);  // 001C20FC push eax
        Push(c, c.ecx);  // 001C20FD push ecx
        CallAt(c, R32(0x92220Cu), 0x001C2104);  // 001C20FE call [0x0092220C]
        c.edx = R32(c.esp + 0x74u);  // 001C2104 mov edx, [esp+0x74]
        c.esp = c.esp + 0xCu;  // 001C2108 add esp, 0x0C
        c.eax = c.esp;  // 001C210B mov eax, esp
        W32(c.esp + 0x6Cu, c.esp);  // 001C210D mov [esp+0x6C], esp
        W32(c.eax, c.edx);  // 001C2111 mov [eax], edx
        CallAt(c, 0x001947B0, 0x001C2118);  // 001C2113 call 0x001947B0
        W32(c.eax, 0x0u);  // 001C2118 mov dword ptr [eax], 0x00
        c.ecx = R32(c.esp + 0x68u);  // 001C211E mov ecx, [esp+0x68]
        c.eax = c.esp;  // 001C2122 mov eax, esp
        W32(c.esp + 0x6Cu, c.esp);  // 001C2124 mov [esp+0x6C], esp
        Push(c, 0x19E120u);  // 001C2128 push 0x19E120
        Push(c, 0x0u);  // 001C212D push 0x00
        Push(c, 0x0u);  // 001C212F push 0x00
        Push(c, 0x0u);  // 001C2131 push 0x00
        Push(c, 0x0u);  // 001C2133 push 0x00
        W32(c.eax, c.ecx);  // 001C2135 mov [eax], ecx
        CallAt(c, 0x0011B4D0, 0x001C213C);  // 001C2137 call 0x0011B4D0
        c.esp = c.esp + 0x18u;  // 001C213C add esp, 0x18
        goto loc_001C2160;  // 001C213F jmp 0x001C2160
    }
    c.eax = R32(c.esp + 0x64u);  // 001C2141 mov eax, [esp+0x64]
    Push(c, 0x0u);  // 001C2145 push 0x00
    Push(c, 0x0u);  // 001C2147 push 0x00
    Push(c, 0x0u);  // 001C2149 push 0x00
    c.edx = c.esp + 0x78u;  // 001C214B lea edx, [esp+0x78]
    Push(c, c.edx);  // 001C214F push edx
    Push(c, c.eax);  // 001C2150 push eax
    CallAt(c, R32(0x9221DCu), 0x001C2157);  // 001C2151 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 001C2157 add esp, 0x14
    c.ebx = c.ebx;  // 001C215A lea ebx, [ebx]
loc_001C2160:
    c.ecx = R32(c.esp + 0x64u);  // 001C2160 mov ecx, [esp+0x64]
    Push(c, c.ecx);  // 001C2164 push ecx
    CallAt(c, 0x0011DB20, 0x001C216A);  // 001C2165 call 0x0011DB20
    c.esi = c.eax;  // 001C216A mov esi, eax
    c.esp = c.esp + 0x4u;  // 001C216C add esp, 0x04
    if (c.esi == 0) {  // 001C2171 jnz 0x001C2178
        c.esi = 0x922E94u;  // 001C2173 mov esi, 0x922E94
    }
    Push(c, 0xAA35A0B5u);  // 001C2178 push 0xAA35A0B5
    c.ecx = c.esi;  // 001C217D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001C2184);  // 001C217F call 0x0011DB70
    if (c.eax == 0) {  // 001C2186 jnz 0x001C219A
        c.eax = R32(0x922EC0u);  // 001C2188 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001C218D push eax
        Push(c, 0xAA35A0B5u);  // 001C218E push 0xAA35A0B5
        c.ecx = c.esi;  // 001C2193 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001C219A);  // 001C2195 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) {  // 001C219D jnz 0x001C21BC
        c.edx = R32(c.esp + 0x64u);  // 001C219F mov edx, [esp+0x64]
        c.eax = 0x1C87198Du;  // 001C21A3 mov eax, 0x1C87198D
        Push(c, c.eax);  // 001C21A8 push eax
        Push(c, c.ecx);  // 001C21A9 push ecx
        c.eax = c.esp;  // 001C21AA mov eax, esp
        W32(c.esp + 0x70u, c.esp);  // 001C21AC mov [esp+0x70], esp
        W32(c.eax, c.edx);  // 001C21B0 mov [eax], edx
        CallAt(c, 0x0011E570, 0x001C21B7);  // 001C21B2 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 001C21B7 add esp, 0x08
        goto loc_001C2160;  // 001C21BA jmp 0x001C2160
    }
    Push(c, c.ecx);  // 001C21BC push ecx
    c.ecx = R32(c.esp + 0x68u);  // 001C21BD mov ecx, [esp+0x68]
    c.eax = c.esp;  // 001C21C1 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 001C21C3 mov [esp+0x6C], esp
    W32(c.eax, c.ecx);  // 001C21C7 mov [eax], ecx
    CallAt(c, 0x0018FA70, 0x001C21CE);  // 001C21C9 call 0x0018FA70
    c.esp = c.esp + 0x4u;  // 001C21CE add esp, 0x04
    Push(c, 0x22950D34u);  // 001C21D1 push 0x22950D34
    c.ecx = c.esp + 0x68u;  // 001C21D6 lea ecx, [esp+0x68]
    W32(c.eax, 0x0u);  // 001C21DA mov dword ptr [eax], 0x00
    CallAt(c, 0x0011EB30, 0x001C21E5);  // 001C21E0 call 0x0011EB30
    Push(c, 0xBB50E708u);  // 001C21E5 push 0xBB50E708
    c.ecx = c.esp + 0x68u;  // 001C21EA lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB30, 0x001C21F3);  // 001C21EE call 0x0011EB30
    if (c.ebx == R32(0x922EB4u)) goto loc_001C227A;  // 001C21F9 jz 0x001C227A
    c.edx = R32(c.esp + 0x64u);  // 001C21FB mov edx, [esp+0x64]
    Push(c, 0x7F9E7Cu);  // 001C21FF push 0x7F9E7C
    Push(c, c.edx);  // 001C2204 push edx
    CallAt(c, 0x0011DB20, 0x001C220A);  // 001C2205 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001C220A add esp, 0x04
    if (c.eax == 0) {  // 001C220F jnz 0x001C2216
        c.eax = 0x922E94u;  // 001C2211 mov eax, 0x922E94
    }
    Push(c, 0xA264FBF5u);  // 001C2216 push 0xA264FBF5
    c.ecx = c.eax;  // 001C221B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001C2222);  // 001C221D call 0x00458DA0
    c.ecx = c.eax;  // 001C2222 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001C2229);  // 001C2224 call 0x0011DD20
    c.eax = R32(c.esp + 0x64u);  // 001C2229 mov eax, [esp+0x64]
    Push(c, c.ebx);  // 001C222D push ebx
    Push(c, c.eax);  // 001C222E push eax
    goto loc_001C2271;  // 001C222F jmp 0x001C2271
loc_001C2231:
    c.esi = R32(c.esp + 0x74u);  // 001C2231 mov esi, [esp+0x74]
    if (c.esi == R32(0x922EB4u)) goto loc_001C227A;  // 001C223B jz 0x001C227A
    c.ecx = R32(c.esp + 0x64u);  // 001C223D mov ecx, [esp+0x64]
    Push(c, 0x83AE08u);  // 001C2241 push 0x83AE08
    Push(c, c.ecx);  // 001C2246 push ecx
    CallAt(c, 0x0011DB20, 0x001C224C);  // 001C2247 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001C224C add esp, 0x04
    if (c.eax == 0) {  // 001C2251 jnz 0x001C2258
        c.eax = 0x922E94u;  // 001C2253 mov eax, 0x922E94
    }
    Push(c, 0xA264FBF5u);  // 001C2258 push 0xA264FBF5
    c.ecx = c.eax;  // 001C225D mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001C2264);  // 001C225F call 0x00458DA0
    c.ecx = c.eax;  // 001C2264 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001C226B);  // 001C2266 call 0x0011DD20
    c.edx = R32(c.esp + 0x64u);  // 001C226B mov edx, [esp+0x64]
    Push(c, c.esi);  // 001C226F push esi
    Push(c, c.edx);  // 001C2270 push edx
loc_001C2271:
    CallAt(c, R32(0x9221A4u), 0x001C2277);  // 001C2271 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001C2277 add esp, 0x08
loc_001C227A:
    c.ecx = c.esp + 0x6Cu;  // 001C227A lea ecx, [esp+0x6C]
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 001C227E mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x001C2288);  // 001C2283 call 0x0011D640
    c.ecx = c.esp + 0x78u;  // 001C2288 lea ecx, [esp+0x78]
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 001C228C mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001C2299);  // 001C2294 call 0x0011D640
    c.ecx = R32(c.esp + 0x54u);  // 001C2299 mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 001C229D pop edi
    c.esi = Pop(c);  // 001C229E pop esi
    c.ebp = Pop(c);  // 001C229F pop ebp
    W32(c.fs_base, c.ecx);  // 001C22A0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001C22A7 pop ebx
    c.esp = c.esp + 0x50u;  // 001C22A8 add esp, 0x50
    return Ret(c);  // 001C22AB ret
}

// BroScr_HangarChainMoverThink (001B4130): (a chain mover) script thread of a hangar chain: while its actors live and no enemy is too near its first spots, moves the chain on by a spot and tells its actors, waits for them, and drops the spot behind
void BroScr_HangarChainMoverThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 001B4130 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001B4136 push 0xFFFFFFFF
    Push(c, 0x370DB8u);  // 001B4138 push 0x370DB8
    Push(c, c.eax);  // 001B413D push eax
    c.eax = R32(0x922EF8u);  // 001B413E mov eax, [0x00922EF8]
    W32(c.fs_base, c.esp);  // 001B4143 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x118u;  // 001B414A sub esp, 0x118
    Push(c, c.ebx);  // 001B4150 push ebx
    Push(c, c.ebp);  // 001B4151 push ebp
    c.ebx = 0u;  // 001B4152 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 001B4156 push esi
    Push(c, c.edi);  // 001B4157 push edi
    if (ua != ub) {  // 001B4158 jz 0x001B415F
        c.eax = c.eax + 0x4u;  // 001B415A add eax, 0x04
        goto loc_001B4161;  // 001B415D jmp 0x001B4161
    }
    c.eax = 0u;  // 001B415F xor eax, eax
loc_001B4161:
    c.eax = R32(c.eax);  // 001B4161 mov eax, [eax]
    Push(c, 0x11066C4u);  // 001B4163 push 0x11066C4
    Push(c, c.eax);  // 001B4168 push eax
    CallAt(c, R32(0x922188u), 0x001B416F);  // 001B4169 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001B416F add esp, 0x08
    W32(c.esp + 0x18u, c.ebx);  // 001B4172 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 001B4176 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 001B417A mov [esp+0x20], ebx
    W32(c.esp + 0x130u, c.ebx);  // 001B417E mov [esp+0x130], ebx
    goto loc_001B4190;  // 001B4185 jmp 0x001B4190
loc_001B4190:
    c.ebp = R32(c.esp + 0x138u);  // 001B4190 mov ebp, [esp+0x138]
    Push(c, c.ebp);  // 001B4197 push ebp
    CallAt(c, 0x0011DB20, 0x001B419D);  // 001B4198 call 0x0011DB20
    c.esi = c.eax;  // 001B419D mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B419F add esp, 0x04
    if (c.esi == c.ebx) {  // 001B41A4 jnz 0x001B41AB
        c.esi = 0x922E94u;  // 001B41A6 mov esi, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B41AB push 0x605894E
    c.ecx = c.esi;  // 001B41B0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B41B7);  // 001B41B2 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001B41B9 jnz 0x001B41F3
        W32(c.esp + 0xDCu, c.ebx);  // 001B41BB mov [esp+0xDC], ebx
        W32(c.esp + 0xE0u, c.ebx);  // 001B41C2 mov [esp+0xE0], ebx
        W32(c.esp + 0xE4u, c.ebx);  // 001B41C9 mov [esp+0xE4], ebx
        c.eax = c.esp + 0xDCu;  // 001B41D0 lea eax, [esp+0xDC]
        Push(c, c.eax);  // 001B41D7 push eax
        Push(c, 0x605894Eu);  // 001B41D8 push 0x605894E
        c.ecx = c.esi;  // 001B41DD mov ecx, esi
        W8(c.esp + 0x138u, uint8_t(0x1u));  // 001B41DF mov byte ptr [esp+0x138], 0x01
        CallAt(c, 0x0045CC80, 0x001B41EC);  // 001B41E7 call 0x0045CC80
        W8(c.esp + 0x130u, uint8_t((c.ebx & 0xFF)));  // 001B41EC mov byte ptr [esp+0x130], bl
    }
    c.eax = R32(c.eax);  // 001B41F3 mov eax, [eax]
    if (int32_t(R32(c.eax + 0x8u)) <= int32_t(0x1u)) goto loc_001B4D54;  // 001B41F9 jle 0x001B4D54
    Push(c, 0x40000000u);  // 001B41FF push 0x40000000
    Push(c, 0x3F800000u);  // 001B4204 push 0x3F800000
    CallAt(c, R32(0x922238u), 0x001B420F);  // 001B4209 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 001B420F fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 001B4213 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x001B421B);  // 001B4216 call 0x0011E4F0
    Push(c, c.ebp);  // 001B421B push ebp
    CallAt(c, 0x0011DB20, 0x001B4221);  // 001B421C call 0x0011DB20
    c.esi = c.eax;  // 001B4221 mov esi, eax
    c.esp = c.esp + 0x8u;  // 001B4223 add esp, 0x08
    if (c.esi == c.ebx) {  // 001B4228 jnz 0x001B422F
        c.esi = 0x922E94u;  // 001B422A mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B422F push 0x8969D6D6
    c.ecx = c.esi;  // 001B4234 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B423B);  // 001B4236 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_001B4270;  // 001B423D jnz 0x001B4270
    W32(c.esp + 0x58u, c.ebx);  // 001B423F mov [esp+0x58], ebx
    W32(c.esp + 0x5Cu, c.ebx);  // 001B4243 mov [esp+0x5C], ebx
    W32(c.esp + 0x60u, c.ebx);  // 001B4247 mov [esp+0x60], ebx
    c.ecx = c.esp + 0x58u;  // 001B424B lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 001B424F push ecx
    Push(c, 0x8969D6D6u);  // 001B4250 push 0x8969D6D6
    c.ecx = c.esi;  // 001B4255 mov ecx, esi
    W8(c.esp + 0x138u, uint8_t(0x2u));  // 001B4257 mov byte ptr [esp+0x138], 0x02
    CallAt(c, 0x0045CC80, 0x001B4264);  // 001B425F call 0x0045CC80
    W8(c.esp + 0x130u, uint8_t((c.ebx & 0xFF)));  // 001B4264 mov byte ptr [esp+0x130], bl
    goto loc_001B4270;  // 001B426B jmp 0x001B4270
loc_001B4270:
    c.eax = R32(c.eax);  // 001B4270 mov eax, [eax]
    if (R32(c.eax + 0x8u) == c.ebx) goto loc_001B4190;  // 001B4275 jz 0x001B4190
    Push(c, c.ebp);  // 001B427B push ebp
    CallAt(c, 0x0011DB20, 0x001B4281);  // 001B427C call 0x0011DB20
    c.esi = c.eax;  // 001B4281 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B4283 add esp, 0x04
    if (c.esi == c.ebx) {  // 001B4288 jnz 0x001B428F
        c.esi = 0x922E94u;  // 001B428A mov esi, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B428F push 0x605894E
    c.ecx = c.esi;  // 001B4294 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B429B);  // 001B4296 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001B429D jnz 0x001B42D7
        W32(c.esp + 0x88u, c.ebx);  // 001B429F mov [esp+0x88], ebx
        W32(c.esp + 0x8Cu, c.ebx);  // 001B42A6 mov [esp+0x8C], ebx
        W32(c.esp + 0x90u, c.ebx);  // 001B42AD mov [esp+0x90], ebx
        c.edx = c.esp + 0x88u;  // 001B42B4 lea edx, [esp+0x88]
        Push(c, c.edx);  // 001B42BB push edx
        Push(c, 0x605894Eu);  // 001B42BC push 0x605894E
        c.ecx = c.esi;  // 001B42C1 mov ecx, esi
        W8(c.esp + 0x138u, uint8_t(0x3u));  // 001B42C3 mov byte ptr [esp+0x138], 0x03
        CallAt(c, 0x0045CC80, 0x001B42D0);  // 001B42CB call 0x0045CC80
        W8(c.esp + 0x130u, uint8_t((c.ebx & 0xFF)));  // 001B42D0 mov byte ptr [esp+0x130], bl
    }
    c.esi = R32(c.eax);  // 001B42D7 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 001B42DC jnbe 0x001B42E9
        Push(c, 0x4u);  // 001B42DE push 0x04
        Push(c, 0x1u);  // 001B42E0 push 0x01
        c.ecx = c.esi;  // 001B42E2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B42E9);  // 001B42E4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001B42E9 mov esi, [esi]
    c.esi = R32(c.esi);  // 001B42EB mov esi, [esi]
    Push(c, c.esi);  // 001B42ED push esi
    CallAt(c, R32(0x922214u), 0x001B42F4);  // 001B42EE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001B42F4 add esp, 0x04
    if (c.eax == 0) goto loc_001B44C5;  // 001B42F9 jz 0x001B44C5
    Push(c, c.esi);  // 001B42FF push esi
    CallAt(c, 0x0011DB20, 0x001B4305);  // 001B4300 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B4305 add esp, 0x04
    if (c.eax == c.ebx) goto loc_001B44C5;  // 001B430A jz 0x001B44C5
    Push(c, 0x2266F963u);  // 001B4310 push 0x2266F963
    c.ecx = c.eax;  // 001B4315 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001B431C);  // 001B4317 call 0x0011DB70
    ua = c.eax; ub = c.ebx;
    c.ecx = R32(0x922EC0u);  // 001B431E mov ecx, [0x00922EC0]
    if (ua != ub) {  // 001B4324 jz 0x001B432A
        c.eax = R32(c.eax);  // 001B4326 mov eax, [eax]
        goto loc_001B432C;  // 001B4328 jmp 0x001B432C
    }
    c.eax = c.ecx;  // 001B432A mov eax, ecx
loc_001B432C:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001B432E setnz al
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_001B44C5;  // 001B4333 jz 0x001B44C5
    Push(c, c.ebp);  // 001B4339 push ebp
    CallAt(c, 0x0011DB20, 0x001B433F);  // 001B433A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B433F add esp, 0x04
    if (c.eax == c.ebx) {  // 001B4344 jnz 0x001B434B
        c.eax = 0x922E94u;  // 001B4346 mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B434B push 0x605894E
    c.ecx = c.eax;  // 001B4350 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B4357);  // 001B4352 call 0x0045CD50
    c.esi = c.eax;  // 001B4357 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 001B435C jnbe 0x001B4369
        Push(c, 0x4u);  // 001B435E push 0x04
        Push(c, 0x1u);  // 001B4360 push 0x01
        c.ecx = c.esi;  // 001B4362 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B4369);  // 001B4364 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001B4369 mov esi, [esi]
    c.esi = R32(c.esi);  // 001B436B mov esi, [esi]
    Push(c, c.esi);  // 001B436D push esi
    CallAt(c, 0x0011DB20, 0x001B4373);  // 001B436E call 0x0011DB20
    c.esi = c.eax;  // 001B4373 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B4375 add esp, 0x04
    if (c.esi == c.ebx) {  // 001B437A jnz 0x001B4381
        c.esi = 0x922E94u;  // 001B437C mov esi, 0x922E94
    }
    Push(c, 0x2266F963u);  // 001B4381 push 0x2266F963
    c.ecx = c.esi;  // 001B4386 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B438D);  // 001B4388 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001B438F jnz 0x001B43A3
        c.eax = R32(0x922EC0u);  // 001B4391 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B4396 push eax
        Push(c, 0x2266F963u);  // 001B4397 push 0x2266F963
        c.ecx = c.esi;  // 001B439C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B43A3);  // 001B439E call 0x0011EA10
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001B43A3 cvtsi2ss xmm0, [eax]
    if (c.xmm[0].f[0] > F(0x7E5BF0u)) {  // 001B43AE jbe 0x001B43B7
        c.eax = 0x1u;  // 001B43B0 mov eax, 0x01
        goto loc_001B43B9;  // 001B43B5 jmp 0x001B43B9
    }
    c.eax = 0u;  // 001B43B7 xor eax, eax
loc_001B43B9:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B43B9 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001B43C4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001B44C5;  // 001B43C8 jnp 0x001B44C5
    Push(c, c.ebp);  // 001B43CE push ebp
    CallAt(c, 0x0011DB20, 0x001B43D4);  // 001B43CF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B43D4 add esp, 0x04
    if (c.eax == c.ebx) {  // 001B43D9 jnz 0x001B43E0
        c.eax = 0x922E94u;  // 001B43DB mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B43E0 push 0x605894E
    c.ecx = c.eax;  // 001B43E5 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B43EC);  // 001B43E7 call 0x0045CD50
    c.esi = c.eax;  // 001B43EC mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 001B43F1 jnbe 0x001B43FE
        Push(c, 0x4u);  // 001B43F3 push 0x04
        Push(c, 0x1u);  // 001B43F5 push 0x01
        c.ecx = c.esi;  // 001B43F7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B43FE);  // 001B43F9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001B43FE mov esi, [esi]
    c.esi = R32(c.esi);  // 001B4400 mov esi, [esi]
    Push(c, c.esi);  // 001B4402 push esi
    CallAt(c, 0x0011DB20, 0x001B4408);  // 001B4403 call 0x0011DB20
    c.esi = c.eax;  // 001B4408 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B440A add esp, 0x04
    if (c.esi == c.ebx) {  // 001B440F jnz 0x001B4416
        c.esi = 0x922E94u;  // 001B4411 mov esi, 0x922E94
    }
    Push(c, 0x2266F963u);  // 001B4416 push 0x2266F963
    c.ecx = c.esi;  // 001B441B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B4422);  // 001B441D call 0x0011DB70
    c.edi = c.eax;  // 001B4422 mov edi, eax
    if (c.edi == c.ebx) {  // 001B4426 jnz 0x001B443C
        c.eax = R32(0x922EC0u);  // 001B4428 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B442D push eax
        Push(c, 0x2266F963u);  // 001B442E push 0x2266F963
        c.ecx = c.esi;  // 001B4433 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B443A);  // 001B4435 call 0x0011EA10
        c.edi = c.eax;  // 001B443A mov edi, eax
    }
    Push(c, c.ebp);  // 001B443C push ebp
    CallAt(c, 0x0011DB20, 0x001B4442);  // 001B443D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B4442 add esp, 0x04
    if (c.eax == c.ebx) {  // 001B4447 jnz 0x001B444E
        c.eax = 0x922E94u;  // 001B4449 mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B444E push 0x605894E
    c.ecx = c.eax;  // 001B4453 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001B445A);  // 001B4455 call 0x0045CD50
    c.esi = c.eax;  // 001B445A mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 001B445F jnbe 0x001B446C
        Push(c, 0x4u);  // 001B4461 push 0x04
        Push(c, 0x1u);  // 001B4463 push 0x01
        c.ecx = c.esi;  // 001B4465 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B446C);  // 001B4467 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001B446C mov esi, [esi]
    c.esi = R32(c.esi);  // 001B446E mov esi, [esi]
    Push(c, c.esi);  // 001B4470 push esi
    CallAt(c, 0x0011DB20, 0x001B4476);  // 001B4471 call 0x0011DB20
    c.esi = c.eax;  // 001B4476 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B4478 add esp, 0x04
    if (c.esi == c.ebx) {  // 001B447D jnz 0x001B4484
        c.esi = 0x922E94u;  // 001B447F mov esi, 0x922E94
    }
    Push(c, 0x2266F963u);  // 001B4484 push 0x2266F963
    c.ecx = c.esi;  // 001B4489 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B4490);  // 001B448B call 0x0011DB70
    if (c.eax == c.ebx) {  // 001B4492 jnz 0x001B44A6
        c.eax = R32(0x922EC0u);  // 001B4494 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B4499 push eax
        Push(c, 0x2266F963u);  // 001B449A push 0x2266F963
        c.ecx = c.esi;  // 001B449F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B44A6);  // 001B44A1 call 0x0011EA10
    }
    c.ecx = R32(c.edi);  // 001B44A6 mov ecx, [edi]
    c.eax = R32(c.eax);  // 001B44A8 mov eax, [eax]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 001B44AA imul eax, ecx
    if (c.eax != R32(0x922EC0u)) {  // 001B44B3 jz 0x001B44BB
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B44B5 cvtsi2ss xmm0, eax
        goto loc_001B44DE;  // 001B44B9 jmp 0x001B44DE
    }
    LoadSS(c, 0, R32(0x922EACu));  // 001B44BB movss xmm0, dword ptr [0x00922EAC]
    goto loc_001B44DE;  // 001B44C3 jmp 0x001B44DE
loc_001B44C5:
    c.eax = R32(0x8CD770u);  // 001B44C5 mov eax, [0x008CD770]
    W32(c.esp + 0x14u, c.eax);  // 001B44CA mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 001B44CE movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 001B44D4 mov [esp+0x10], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 001B44D8 mulss xmm0, [esp+0x10]
loc_001B44DE:
    Push(c, 0x83208Cu);  // 001B44DE push 0x83208C
    c.ecx = c.esp + 0x2Cu;  // 001B44E3 lea ecx, [esp+0x2C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001B44E7 movss [esp+0x28], xmm0
    CallAt(c, 0x0011EB50, 0x001B44F2);  // 001B44ED call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 001B44F2 lea eax, [esp+0x28]
    Push(c, c.eax);  // 001B44F6 push eax
    c.ecx = c.esp + 0x1Cu;  // 001B44F7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001B44FB push ecx
    W8(c.esp + 0x138u, uint8_t(0x4u));  // 001B44FC mov byte ptr [esp+0x138], 0x04
    CallAt(c, R32(0x9223D0u), 0x001B450A);  // 001B4504 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 001B450A add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 001B450D lea ecx, [esp+0x28]
    W8(c.esp + 0x130u, uint8_t((c.ebx & 0xFF)));  // 001B4511 mov byte ptr [esp+0x130], bl
    CallAt(c, 0x0011D640, 0x001B451D);  // 001B4518 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 001B451D mov eax, [esp+0x20]
    c.ecx = 0u;  // 001B4521 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 001B4525 setnle cl
    W32(c.esp + 0x10u, c.ebx);  // 001B4528 mov [esp+0x10], ebx
    if (c.ecx == c.ebx) goto loc_001B46BD;  // 001B452E jz 0x001B46BD
    c.ebp = 0u;  // 001B4534 xor ebp, ebp
    c.edi = 0x1u;  // 001B4536 mov edi, 0x01
    goto loc_001B4540;  // 001B453B jmp 0x001B4540
loc_001B4540:
    c.esi = c.edi - 0x1u;  // 001B4540 lea esi, [edi-0x01]
    if (c.esi < c.eax) {  // 001B4545 jnb 0x001B4550
        c.edx = R32(c.esp + 0x18u);  // 001B4547 mov edx, [esp+0x18]
        c.eax = c.edx + c.ebp * 1;  // 001B454B lea eax, [edx+ebp*1]
        goto loc_001B4565;  // 001B454E jmp 0x001B4565
    }
    c.eax = c.edi + 0x3u;  // 001B4550 lea eax, [edi+0x03]
    Push(c, c.eax);  // 001B4553 push eax
    Push(c, c.edi);  // 001B4554 push edi
    c.ecx = c.esp + 0x20u;  // 001B4555 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x001B455E);  // 001B4559 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 001B455E mov ecx, [esp+0x18]
    c.eax = c.ecx + c.ebp * 1;  // 001B4562 lea eax, [ecx+ebp*1]
loc_001B4565:
    c.eax = R32(c.eax);  // 001B4565 mov eax, [eax]
    Push(c, c.eax);  // 001B4567 push eax
    CallAt(c, R32(0x922210u), 0x001B456E);  // 001B4568 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001B456E add esp, 0x04
    if (c.eax == 0) goto loc_001B46A1;  // 001B4573 jz 0x001B46A1
    if (c.esi < R32(c.esp + 0x20u)) {  // 001B457D jnb 0x001B4588
        c.edx = R32(c.esp + 0x18u);  // 001B457F mov edx, [esp+0x18]
        c.eax = c.edx + c.ebp * 1;  // 001B4583 lea eax, [edx+ebp*1]
        goto loc_001B459D;  // 001B4586 jmp 0x001B459D
    }
    c.eax = c.edi + 0x3u;  // 001B4588 lea eax, [edi+0x03]
    Push(c, c.eax);  // 001B458B push eax
    Push(c, c.edi);  // 001B458C push edi
    c.ecx = c.esp + 0x20u;  // 001B458D lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x001B4596);  // 001B4591 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 001B4596 mov ecx, [esp+0x18]
    c.eax = c.ecx + c.ebp * 1;  // 001B459A lea eax, [ecx+ebp*1]
loc_001B459D:
    c.edx = R32(c.eax);  // 001B459D mov edx, [eax]
    Push(c, c.edx);  // 001B459F push edx
    c.eax = c.esp + 0x114u;  // 001B45A0 lea eax, [esp+0x114]
    Push(c, c.eax);  // 001B45A7 push eax
    CallAt(c, R32(0x922B20u), 0x001B45AE);  // 001B45A8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001B45AE mov ecx, [eax]
    W32(c.esp + 0xA8u, c.ecx);  // 001B45B0 mov [esp+0xA8], ecx
    c.edx = R32(c.eax + 0x4u);  // 001B45B7 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x140u);  // 001B45BA mov ecx, [esp+0x140]
    W32(c.esp + 0xACu, c.edx);  // 001B45C1 mov [esp+0xAC], edx
    c.eax = R32(c.eax + 0x8u);  // 001B45C8 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 001B45CB push ecx
    W32(c.esp + 0xB4u, c.eax);  // 001B45CC mov [esp+0xB4], eax
    CallAt(c, 0x0011DB20, 0x001B45D8);  // 001B45D3 call 0x0011DB20
    c.esi = c.eax;  // 001B45D8 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001B45DA add esp, 0x0C
    if (c.esi == c.ebx) {  // 001B45DF jnz 0x001B45E6
        c.esi = 0x922E94u;  // 001B45E1 mov esi, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B45E6 push 0x605894E
    c.ecx = c.esi;  // 001B45EB mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B45F2);  // 001B45ED call 0x0011DB70
    if (c.eax == c.ebx) {  // 001B45F4 jnz 0x001B4622
        W32(c.esp + 0x70u, c.ebx);  // 001B45F6 mov [esp+0x70], ebx
        W32(c.esp + 0x74u, c.ebx);  // 001B45FA mov [esp+0x74], ebx
        W32(c.esp + 0x78u, c.ebx);  // 001B45FE mov [esp+0x78], ebx
        c.edx = c.esp + 0x70u;  // 001B4602 lea edx, [esp+0x70]
        Push(c, c.edx);  // 001B4606 push edx
        Push(c, 0x605894Eu);  // 001B4607 push 0x605894E
        c.ecx = c.esi;  // 001B460C mov ecx, esi
        W8(c.esp + 0x138u, uint8_t(0x5u));  // 001B460E mov byte ptr [esp+0x138], 0x05
        CallAt(c, 0x0045CC80, 0x001B461B);  // 001B4616 call 0x0045CC80
        W8(c.esp + 0x130u, uint8_t((c.ebx & 0xFF)));  // 001B461B mov byte ptr [esp+0x130], bl
    }
    c.esi = R32(c.eax);  // 001B4622 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 001B4627 jnbe 0x001B4634
        Push(c, 0x4u);  // 001B4629 push 0x04
        Push(c, 0x1u);  // 001B462B push 0x01
        c.ecx = c.esi;  // 001B462D mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B4634);  // 001B462F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001B4634 mov esi, [esi]
    c.eax = R32(c.esi);  // 001B4636 mov eax, [esi]
    Push(c, c.eax);  // 001B4638 push eax
    c.ecx = c.esp + 0xFCu;  // 001B4639 lea ecx, [esp+0xFC]
    Push(c, c.ecx);  // 001B4640 push ecx
    CallAt(c, R32(0x922B20u), 0x001B4647);  // 001B4641 call [0x00922B20]
    c.edx = R32(c.eax);  // 001B4647 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 001B4649 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 001B464D mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 001B4650 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 001B4654 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 001B4657 mov eax, [esp+0x2C]
    c.ecx = c.esp + 0xA8u;  // 001B465B lea ecx, [esp+0xA8]
    W32(c.esp + 0x44u, c.edx);  // 001B4662 mov [esp+0x44], edx
    Push(c, c.ecx);  // 001B4666 push ecx
    c.edx = c.esp + 0x40u;  // 001B4667 lea edx, [esp+0x40]
    Push(c, c.edx);  // 001B466B push edx
    W32(c.esp + 0x24u, c.eax);  // 001B466C mov [esp+0x24], eax
    CallAt(c, R32(0x92226Cu), 0x001B4676);  // 001B4670 call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x24u)));  // 001B4676 fld [esp+0x24]
    c.esp = c.esp + 0x10u;  // 001B467A add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001B467D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001B467F fstp st0
    if (da > db) {  // 001B4681 jbe 0x001B468A
        c.eax = 0x1u;  // 001B4683 mov eax, 0x01
        goto loc_001B468C;  // 001B4688 jmp 0x001B468C
    }
    c.eax = 0u;  // 001B468A xor eax, eax
loc_001B468C:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B468C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001B4697 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001B46A1;  // 001B469B jnp 0x001B46A1
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 001B469D inc [esp+0x10]
loc_001B46A1:
    c.eax = R32(c.esp + 0x20u);  // 001B46A1 mov eax, [esp+0x20]
    c.edi = c.edi + 1u;  // 001B46A5 inc edi
    c.edx = 0u;  // 001B46A6 xor edx, edx
    c.ecx = c.edi - 0x1u;  // 001B46A8 lea ecx, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 001B46AB add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 001B46B0 setl dl
    c.ecx = c.edx;  // 001B46B3 mov ecx, edx
    if (c.ecx != c.ebx) goto loc_001B4540;  // 001B46B7 jnz 0x001B4540
loc_001B46BD:
    c.esi = R32(c.esp + 0x10u);  // 001B46BD mov esi, [esp+0x10]
    c.ecx = 0u;  // 001B46C1 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) > int32_t(c.ebx)) ? 1u : 0u);  // 001B46C5 setnle cl
    if (c.ecx != c.ebx) goto loc_001B4190;  // 001B46CA jnz 0x001B4190
    c.ecx = 0u;  // 001B46D0 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 001B46D4 setnle cl
    W32(c.esp + 0x10u, c.ebx);  // 001B46D7 mov [esp+0x10], ebx
    if (c.ecx == c.ebx) goto loc_001B488C;  // 001B46DD jz 0x001B488C
    c.ebp = 0u;  // 001B46E3 xor ebp, ebp
    c.edi = 0x1u;  // 001B46E5 mov edi, 0x01
    c.ebx = c.ebx;  // 001B46EA lea ebx, [ebx]
loc_001B46F0:
    c.esi = c.edi - 0x1u;  // 001B46F0 lea esi, [edi-0x01]
    if (c.esi < c.eax) {  // 001B46F5 jnb 0x001B46FF
        c.eax = R32(c.esp + 0x18u);  // 001B46F7 mov eax, [esp+0x18]
        c.eax = c.eax + c.ebp;  // 001B46FB add eax, ebp
        goto loc_001B4714;  // 001B46FD jmp 0x001B4714
    }
    c.ecx = c.edi + 0x3u;  // 001B46FF lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 001B4702 push ecx
    Push(c, c.edi);  // 001B4703 push edi
    c.ecx = c.esp + 0x20u;  // 001B4704 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x001B470D);  // 001B4708 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 001B470D mov edx, [esp+0x18]
    c.eax = c.edx + c.ebp * 1;  // 001B4711 lea eax, [edx+ebp*1]
loc_001B4714:
    c.eax = R32(c.eax);  // 001B4714 mov eax, [eax]
    Push(c, c.eax);  // 001B4716 push eax
    CallAt(c, R32(0x922210u), 0x001B471D);  // 001B4717 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001B471D add esp, 0x04
    if (c.eax == 0) goto loc_001B4870;  // 001B4722 jz 0x001B4870
    if (c.esi < R32(c.esp + 0x20u)) {  // 001B472C jnb 0x001B4736
        c.eax = R32(c.esp + 0x18u);  // 001B472E mov eax, [esp+0x18]
        c.eax = c.eax + c.ebp;  // 001B4732 add eax, ebp
        goto loc_001B474B;  // 001B4734 jmp 0x001B474B
    }
    c.ecx = c.edi + 0x3u;  // 001B4736 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 001B4739 push ecx
    Push(c, c.edi);  // 001B473A push edi
    c.ecx = c.esp + 0x20u;  // 001B473B lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x001B4744);  // 001B473F call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 001B4744 mov edx, [esp+0x18]
    c.eax = c.edx + c.ebp * 1;  // 001B4748 lea eax, [edx+ebp*1]
loc_001B474B:
    c.eax = R32(c.eax);  // 001B474B mov eax, [eax]
    Push(c, c.eax);  // 001B474D push eax
    c.ecx = c.esp + 0x108u;  // 001B474E lea ecx, [esp+0x108]
    Push(c, c.ecx);  // 001B4755 push ecx
    CallAt(c, R32(0x922B20u), 0x001B475C);  // 001B4756 call [0x00922B20]
    c.edx = R32(c.eax);  // 001B475C mov edx, [eax]
    W32(c.esp + 0xCCu, c.edx);  // 001B475E mov [esp+0xCC], edx
    c.ecx = R32(c.eax + 0x4u);  // 001B4765 mov ecx, [eax+0x04]
    W32(c.esp + 0xD0u, c.ecx);  // 001B4768 mov [esp+0xD0], ecx
    c.edx = R32(c.eax + 0x8u);  // 001B476F mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x140u);  // 001B4772 mov eax, [esp+0x140]
    Push(c, c.eax);  // 001B4779 push eax
    W32(c.esp + 0xD8u, c.edx);  // 001B477A mov [esp+0xD8], edx
    CallAt(c, 0x0011DB20, 0x001B4786);  // 001B4781 call 0x0011DB20
    c.esi = c.eax;  // 001B4786 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001B4788 add esp, 0x0C
    if (c.esi == c.ebx) {  // 001B478D jnz 0x001B4794
        c.esi = 0x922E94u;  // 001B478F mov esi, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B4794 push 0x605894E
    c.ecx = c.esi;  // 001B4799 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B47A0);  // 001B479B call 0x0011DB70
    if (c.eax == c.ebx) {  // 001B47A2 jnz 0x001B47E0
        W32(c.esp + 0xB8u, c.ebx);  // 001B47A4 mov [esp+0xB8], ebx
        W32(c.esp + 0xBCu, c.ebx);  // 001B47AB mov [esp+0xBC], ebx
        W32(c.esp + 0xC0u, c.ebx);  // 001B47B2 mov [esp+0xC0], ebx
        c.ecx = c.esp + 0xB8u;  // 001B47B9 lea ecx, [esp+0xB8]
        Push(c, c.ecx);  // 001B47C0 push ecx
        Push(c, 0x605894Eu);  // 001B47C1 push 0x605894E
        c.ecx = c.esi;  // 001B47C6 mov ecx, esi
        W8(c.esp + 0x138u, uint8_t(0x6u));  // 001B47C8 mov byte ptr [esp+0x138], 0x06
        CallAt(c, 0x0045CC80, 0x001B47D5);  // 001B47D0 call 0x0045CC80
        W8(c.esp + 0x130u, uint8_t((c.ebx & 0xFF)));  // 001B47D5 mov byte ptr [esp+0x130], bl
        c.esp = c.esp;  // 001B47DC lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 001B47E0 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 001B47E6 jnbe 0x001B47F3
        Push(c, 0x5u);  // 001B47E8 push 0x05
        Push(c, 0x2u);  // 001B47EA push 0x02
        c.ecx = c.esi;  // 001B47EC mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B47F3);  // 001B47EE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B47F3 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 001B47F5 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 001B47F8 add eax, 0x04
    Push(c, c.edx);  // 001B47FB push edx
    c.eax = c.esp + 0x120u;  // 001B47FC lea eax, [esp+0x120]
    Push(c, c.eax);  // 001B4803 push eax
    CallAt(c, R32(0x922B20u), 0x001B480A);  // 001B4804 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001B480A mov ecx, [eax]
    W32(c.esp + 0xB4u, c.ecx);  // 001B480C mov [esp+0xB4], ecx
    c.edx = R32(c.eax + 0x4u);  // 001B4813 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x2Cu);  // 001B4816 mov ecx, [esp+0x2C]
    W32(c.esp + 0xB8u, c.edx);  // 001B481A mov [esp+0xB8], edx
    c.eax = R32(c.eax + 0x8u);  // 001B4821 mov eax, [eax+0x08]
    c.edx = c.esp + 0xCCu;  // 001B4824 lea edx, [esp+0xCC]
    W32(c.esp + 0xBCu, c.eax);  // 001B482B mov [esp+0xBC], eax
    Push(c, c.edx);  // 001B4832 push edx
    c.eax = c.esp + 0xB8u;  // 001B4833 lea eax, [esp+0xB8]
    Push(c, c.eax);  // 001B483A push eax
    W32(c.esp + 0x24u, c.ecx);  // 001B483B mov [esp+0x24], ecx
    CallAt(c, R32(0x92226Cu), 0x001B4845);  // 001B483F call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x24u)));  // 001B4845 fld [esp+0x24]
    c.esp = c.esp + 0x10u;  // 001B4849 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001B484C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001B484E fstp st0
    if (da > db) {  // 001B4850 jbe 0x001B4859
        c.eax = 0x1u;  // 001B4852 mov eax, 0x01
        goto loc_001B485B;  // 001B4857 jmp 0x001B485B
    }
    c.eax = 0u;  // 001B4859 xor eax, eax
loc_001B485B:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B485B cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001B4866 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001B4870;  // 001B486A jnp 0x001B4870
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 001B486C inc [esp+0x10]
loc_001B4870:
    c.eax = R32(c.esp + 0x20u);  // 001B4870 mov eax, [esp+0x20]
    c.edi = c.edi + 1u;  // 001B4874 inc edi
    c.edx = 0u;  // 001B4875 xor edx, edx
    c.ecx = c.edi - 0x1u;  // 001B4877 lea ecx, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 001B487A add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 001B487F setl dl
    c.ecx = c.edx;  // 001B4882 mov ecx, edx
    if (c.ecx != c.ebx) goto loc_001B46F0;  // 001B4886 jnz 0x001B46F0
loc_001B488C:
    c.edx = R32(c.esp + 0x10u);  // 001B488C mov edx, [esp+0x10]
    c.eax = 0u;  // 001B4890 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 001B4894 setnle al
    if (c.eax != c.ebx) goto loc_001B4190;  // 001B4899 jnz 0x001B4190
    c.ebp = R32(c.esp + 0x138u);  // 001B489F mov ebp, [esp+0x138]
    c.eax = 0xCE19D6B0u;  // 001B48A6 mov eax, 0xCE19D6B0
    Push(c, c.eax);  // 001B48AB push eax
    Push(c, c.ecx);  // 001B48AC push ecx
    c.eax = c.esp;  // 001B48AD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001B48AF mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 001B48B3 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x001B48BA);  // 001B48B5 call 0x0011E570
    Push(c, c.ebp);  // 001B48BA push ebp
    CallAt(c, 0x0011DB20, 0x001B48C0);  // 001B48BB call 0x0011DB20
    c.esi = c.eax;  // 001B48C0 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001B48C2 add esp, 0x0C
    if (c.esi == c.ebx) {  // 001B48C7 jnz 0x001B48CE
        c.esi = 0x922E94u;  // 001B48C9 mov esi, 0x922E94
    }
    Push(c, 0x14B95ADAu);  // 001B48CE push 0x14B95ADA
    c.ecx = c.esi;  // 001B48D3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B48DA);  // 001B48D5 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001B48DC jnz 0x001B48F8
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001B48DE mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x30u, uint8_t((c.eax & 0xFF)));  // 001B48E3 mov byte ptr [esp+0x30], al
        c.ecx = R32(c.esp + 0x30u);  // 001B48E7 mov ecx, [esp+0x30]
        Push(c, c.ecx);  // 001B48EB push ecx
        Push(c, 0x14B95ADAu);  // 001B48EC push 0x14B95ADA
        c.ecx = c.esi;  // 001B48F1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B48F8);  // 001B48F3 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 001B48F8 mov byte ptr [eax], 0x01
    W32(c.esp + 0x10u, c.ebx);  // 001B48FB mov [esp+0x10], ebx
    c.edi = 0x1u;  // 001B48FF mov edi, 0x01
loc_001B4904:
    Push(c, c.ebp);  // 001B4904 push ebp
    W32(c.esp + 0x18u, c.edi);  // 001B4905 mov [esp+0x18], edi
    CallAt(c, 0x0011DB20, 0x001B490E);  // 001B4909 call 0x0011DB20
    c.esi = c.eax;  // 001B490E mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B4910 add esp, 0x04
    if (c.esi == c.ebx) {  // 001B4915 jnz 0x001B491C
        c.esi = 0x922E94u;  // 001B4917 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B491C push 0x8969D6D6
    c.ecx = c.esi;  // 001B4921 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B4928);  // 001B4923 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001B492A jnz 0x001B4958
        W32(c.esp + 0x40u, c.ebx);  // 001B492C mov [esp+0x40], ebx
        W32(c.esp + 0x44u, c.ebx);  // 001B4930 mov [esp+0x44], ebx
        W32(c.esp + 0x48u, c.ebx);  // 001B4934 mov [esp+0x48], ebx
        c.edx = c.esp + 0x40u;  // 001B4938 lea edx, [esp+0x40]
        Push(c, c.edx);  // 001B493C push edx
        Push(c, 0x8969D6D6u);  // 001B493D push 0x8969D6D6
        c.ecx = c.esi;  // 001B4942 mov ecx, esi
        W8(c.esp + 0x138u, uint8_t(0x7u));  // 001B4944 mov byte ptr [esp+0x138], 0x07
        CallAt(c, 0x0045CC80, 0x001B4951);  // 001B494C call 0x0045CC80
        W8(c.esp + 0x130u, uint8_t((c.ebx & 0xFF)));  // 001B4951 mov byte ptr [esp+0x130], bl
    }
    c.eax = R32(c.eax);  // 001B4958 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 001B495A mov eax, [eax+0x08]
    c.edx = 0u;  // 001B495D xor edx, edx
    c.ecx = c.edi - 0x1u;  // 001B495F lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 001B4964 setl dl
    Push(c, c.ebp);  // 001B4967 push ebp
    c.eax = c.edx;  // 001B4968 mov eax, edx
    if (c.eax == c.ebx) goto loc_001B4C67;  // 001B496C jz 0x001B4C67
    CallAt(c, 0x0011DB20, 0x001B4977);  // 001B4972 call 0x0011DB20
    c.esi = c.eax;  // 001B4977 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B4979 add esp, 0x04
    if (c.esi == c.ebx) {  // 001B497E jnz 0x001B4985
        c.esi = 0x922E94u;  // 001B4980 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B4985 push 0x8969D6D6
    c.ecx = c.esi;  // 001B498A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B4991);  // 001B498C call 0x0011DB70
    if (c.eax == c.ebx) {  // 001B4993 jnz 0x001B49C1
        W32(c.esp + 0x4Cu, c.ebx);  // 001B4995 mov [esp+0x4C], ebx
        W32(c.esp + 0x50u, c.ebx);  // 001B4999 mov [esp+0x50], ebx
        W32(c.esp + 0x54u, c.ebx);  // 001B499D mov [esp+0x54], ebx
        c.eax = c.esp + 0x4Cu;  // 001B49A1 lea eax, [esp+0x4C]
        Push(c, c.eax);  // 001B49A5 push eax
        Push(c, 0x8969D6D6u);  // 001B49A6 push 0x8969D6D6
        c.ecx = c.esi;  // 001B49AB mov ecx, esi
        W8(c.esp + 0x138u, uint8_t(0x8u));  // 001B49AD mov byte ptr [esp+0x138], 0x08
        CallAt(c, 0x0045CC80, 0x001B49BA);  // 001B49B5 call 0x0045CC80
        W8(c.esp + 0x130u, uint8_t((c.ebx & 0xFF)));  // 001B49BA mov byte ptr [esp+0x130], bl
    }
    c.esi = R32(c.eax);  // 001B49C1 mov esi, [eax]
    c.eax = R32(c.esi + 0x8u);  // 001B49C3 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 001B49C6 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 001B49CB jb 0x001B49D9
        c.ecx = c.edi + 0x3u;  // 001B49CD lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 001B49D0 push ecx
        Push(c, c.edi);  // 001B49D1 push edi
        c.ecx = c.esi;  // 001B49D2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B49D9);  // 001B49D4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B49D9 mov eax, [esi]
    c.eax = c.eax + R32(c.esp + 0x10u);  // 001B49DB add eax, [esp+0x10]
    c.eax = R32(c.eax);  // 001B49DF mov eax, [eax]
    Push(c, c.eax);  // 001B49E1 push eax
    CallAt(c, R32(0x922210u), 0x001B49E8);  // 001B49E2 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001B49E8 add esp, 0x04
    if (c.eax == 0) goto loc_001B4C4F;  // 001B49ED jz 0x001B4C4F
    c.edx = R32(c.esp + 0x138u);  // 001B49F3 mov edx, [esp+0x138]
    Push(c, c.edx);  // 001B49FA push edx
    CallAt(c, 0x0011DB20, 0x001B4A00);  // 001B49FB call 0x0011DB20
    c.esi = c.eax;  // 001B4A00 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B4A02 add esp, 0x04
    if (c.esi == c.ebx) {  // 001B4A07 jnz 0x001B4A0E
        c.esi = 0x922E94u;  // 001B4A09 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B4A0E push 0x8969D6D6
    c.ecx = c.esi;  // 001B4A13 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B4A1A);  // 001B4A15 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001B4A1C jnz 0x001B4A50
        W32(c.esp + 0x64u, c.ebx);  // 001B4A1E mov [esp+0x64], ebx
        W32(c.esp + 0x68u, c.ebx);  // 001B4A22 mov [esp+0x68], ebx
        W32(c.esp + 0x6Cu, c.ebx);  // 001B4A26 mov [esp+0x6C], ebx
        c.eax = c.esp + 0x64u;  // 001B4A2A lea eax, [esp+0x64]
        Push(c, c.eax);  // 001B4A2E push eax
        Push(c, 0x8969D6D6u);  // 001B4A2F push 0x8969D6D6
        c.ecx = c.esi;  // 001B4A34 mov ecx, esi
        W8(c.esp + 0x138u, uint8_t(0x9u));  // 001B4A36 mov byte ptr [esp+0x138], 0x09
        CallAt(c, 0x0045CC80, 0x001B4A43);  // 001B4A3E call 0x0045CC80
        W8(c.esp + 0x130u, uint8_t((c.ebx & 0xFF)));  // 001B4A43 mov byte ptr [esp+0x130], bl
        c.ebx = c.ebx;  // 001B4A4A lea ebx, [ebx]
    }
    c.esi = R32(c.eax);  // 001B4A50 mov esi, [eax]
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001B4A55 jb 0x001B4A63
        c.ecx = c.edi + 0x3u;  // 001B4A57 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 001B4A5A push ecx
        Push(c, c.edi);  // 001B4A5B push edi
        c.ecx = c.esi;  // 001B4A5C mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B4A63);  // 001B4A5E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B4A63 mov eax, [esi]
    c.eax = c.eax + R32(c.esp + 0x10u);  // 001B4A65 add eax, [esp+0x10]
    c.eax = R32(c.eax);  // 001B4A69 mov eax, [eax]
    Push(c, 0xB633D42Eu);  // 001B4A6B push 0xB633D42E
    Push(c, c.eax);  // 001B4A70 push eax
    CallAt(c, R32(0x9221A4u), 0x001B4A77);  // 001B4A71 call [0x009221A4]
    c.edx = R32(c.esp + 0x140u);  // 001B4A77 mov edx, [esp+0x140]
    Push(c, c.edx);  // 001B4A7E push edx
    CallAt(c, 0x0011DB20, 0x001B4A84);  // 001B4A7F call 0x0011DB20
    c.esi = c.eax;  // 001B4A84 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001B4A86 add esp, 0x0C
    if (c.esi == c.ebx) {  // 001B4A8B jnz 0x001B4A92
        c.esi = 0x922E94u;  // 001B4A8D mov esi, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B4A92 push 0x605894E
    c.ecx = c.esi;  // 001B4A97 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B4A9E);  // 001B4A99 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001B4AA0 jnz 0x001B4AD4
        W32(c.esp + 0x7Cu, c.ebx);  // 001B4AA2 mov [esp+0x7C], ebx
        W32(c.esp + 0x80u, c.ebx);  // 001B4AA6 mov [esp+0x80], ebx
        W32(c.esp + 0x84u, c.ebx);  // 001B4AAD mov [esp+0x84], ebx
        c.eax = c.esp + 0x7Cu;  // 001B4AB4 lea eax, [esp+0x7C]
        Push(c, c.eax);  // 001B4AB8 push eax
        Push(c, 0x605894Eu);  // 001B4AB9 push 0x605894E
        c.ecx = c.esi;  // 001B4ABE mov ecx, esi
        W8(c.esp + 0x138u, uint8_t(0xAu));  // 001B4AC0 mov byte ptr [esp+0x138], 0x0A
        CallAt(c, 0x0045CC80, 0x001B4ACD);  // 001B4AC8 call 0x0045CC80
        W8(c.esp + 0x130u, uint8_t((c.ebx & 0xFF)));  // 001B4ACD mov byte ptr [esp+0x130], bl
    }
    c.esi = R32(c.eax);  // 001B4AD4 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 001B4ADA jnbe 0x001B4AE7
        Push(c, 0x5u);  // 001B4ADC push 0x05
        Push(c, 0x2u);  // 001B4ADE push 0x02
        c.ecx = c.esi;  // 001B4AE0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B4AE7);  // 001B4AE2 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x138u);  // 001B4AE7 mov ecx, [esp+0x138]
    c.esi = R32(c.esi);  // 001B4AEE mov esi, [esi]
    Push(c, c.ecx);  // 001B4AF0 push ecx
    c.esi = c.esi + 0x4u;  // 001B4AF1 add esi, 0x04
    CallAt(c, 0x0011DB20, 0x001B4AF9);  // 001B4AF4 call 0x0011DB20
    c.edi = c.eax;  // 001B4AF9 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B4AFB add esp, 0x04
    if (c.edi == c.ebx) {  // 001B4B00 jnz 0x001B4B07
        c.edi = 0x922E94u;  // 001B4B02 mov edi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001B4B07 push 0x8969D6D6
    c.ecx = c.edi;  // 001B4B0C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B4B13);  // 001B4B0E call 0x0011DB70
    if (c.eax == c.ebx) {  // 001B4B15 jnz 0x001B4B50
        W32(c.esp + 0xD0u, c.ebx);  // 001B4B17 mov [esp+0xD0], ebx
        W32(c.esp + 0xD4u, c.ebx);  // 001B4B1E mov [esp+0xD4], ebx
        W32(c.esp + 0xD8u, c.ebx);  // 001B4B25 mov [esp+0xD8], ebx
        c.edx = c.esp + 0xD0u;  // 001B4B2C lea edx, [esp+0xD0]
        Push(c, c.edx);  // 001B4B33 push edx
        Push(c, 0x8969D6D6u);  // 001B4B34 push 0x8969D6D6
        c.ecx = c.edi;  // 001B4B39 mov ecx, edi
        W8(c.esp + 0x138u, uint8_t(0xBu));  // 001B4B3B mov byte ptr [esp+0x138], 0x0B
        CallAt(c, 0x0045CC80, 0x001B4B48);  // 001B4B43 call 0x0045CC80
        W8(c.esp + 0x130u, uint8_t((c.ebx & 0xFF)));  // 001B4B48 mov byte ptr [esp+0x130], bl
    }
    c.edi = R32(c.eax);  // 001B4B50 mov edi, [eax]
    if (c.ebp >= R32(c.edi + 0x8u)) {  // 001B4B55 jb 0x001B4B67
        c.eax = R32(c.esp + 0x14u);  // 001B4B57 mov eax, [esp+0x14]
        c.ecx = c.eax + 0x3u;  // 001B4B5B lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 001B4B5E push ecx
        Push(c, c.eax);  // 001B4B5F push eax
        c.ecx = c.edi;  // 001B4B60 mov ecx, edi
        CallAt(c, 0x00015A90, 0x001B4B67);  // 001B4B62 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 001B4B67 mov eax, [edi]
    c.ecx = R32(c.esp + 0x10u);  // 001B4B69 mov ecx, [esp+0x10]
    c.edi = R32(c.eax + c.ecx * 1);  // 001B4B6D mov edi, [eax+ecx*1]
    c.eax = c.eax + c.ecx;  // 001B4B70 add eax, ecx
    Push(c, 0x10u);  // 001B4B72 push 0x10
    CallAt(c, R32(0x922928u), 0x001B4B7A);  // 001B4B74 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001B4B7A add esp, 0x04
    if (c.eax != c.ebx) {  // 001B4B7F jz 0x001B4B98
        W32(c.eax, 0x7F4A28u);  // 001B4B81 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x199120u);  // 001B4B87 mov dword ptr [eax+0x04], 0x199120
        W32(c.eax + 0x8u, c.edi);  // 001B4B8E mov [eax+0x08], edi
        c.edx = R32(c.esi);  // 001B4B91 mov edx, [esi]
        W32(c.eax + 0xCu, c.edx);  // 001B4B93 mov [eax+0x0C], edx
        goto loc_001B4B9A;  // 001B4B96 jmp 0x001B4B9A
    }
    c.eax = 0u;  // 001B4B98 xor eax, eax
loc_001B4B9A:
    Push(c, c.ebx);  // 001B4B9A push ebx
    Push(c, c.eax);  // 001B4B9B push eax
    Push(c, c.edi);  // 001B4B9C push edi
    Push(c, c.ebx);  // 001B4B9D push ebx
    Push(c, c.ebx);  // 001B4B9E push ebx
    Push(c, c.ebx);  // 001B4B9F push ebx
    CallAt(c, R32(0x92216Cu), 0x001B4BA6);  // 001B4BA0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001B4BA6 add esp, 0x18
    c.eax = 0x455955A2u;  // 001B4BA9 mov eax, 0x455955A2
    Push(c, c.eax);  // 001B4BAE push eax
    c.eax = R32(c.esp + 0x13Cu);  // 001B4BAF mov eax, [esp+0x13C]
    Push(c, c.eax);  // 001B4BB6 push eax
    CallAt(c, 0x0011DB20, 0x001B4BBC);  // 001B4BB7 call 0x0011DB20
    c.esi = c.eax;  // 001B4BBC mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B4BBE add esp, 0x04
    if (c.esi == c.ebx) {  // 001B4BC3 jnz 0x001B4BCA
        c.esi = 0x922E94u;  // 001B4BC5 mov esi, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B4BCA push 0x605894E
    c.ecx = c.esi;  // 001B4BCF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B4BD6);  // 001B4BD1 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001B4BD8 jnz 0x001B4C12
        W32(c.esp + 0xECu, c.ebx);  // 001B4BDA mov [esp+0xEC], ebx
        W32(c.esp + 0xF0u, c.ebx);  // 001B4BE1 mov [esp+0xF0], ebx
        W32(c.esp + 0xF4u, c.ebx);  // 001B4BE8 mov [esp+0xF4], ebx
        c.ecx = c.esp + 0xECu;  // 001B4BEF lea ecx, [esp+0xEC]
        Push(c, c.ecx);  // 001B4BF6 push ecx
        Push(c, 0x605894Eu);  // 001B4BF7 push 0x605894E
        c.ecx = c.esi;  // 001B4BFC mov ecx, esi
        W8(c.esp + 0x13Cu, uint8_t(0xCu));  // 001B4BFE mov byte ptr [esp+0x13C], 0x0C
        CallAt(c, 0x0045CC80, 0x001B4C0B);  // 001B4C06 call 0x0045CC80
        W8(c.esp + 0x134u, uint8_t((c.ebx & 0xFF)));  // 001B4C0B mov byte ptr [esp+0x134], bl
    }
    c.esi = R32(c.eax);  // 001B4C12 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 001B4C18 jnbe 0x001B4C25
        Push(c, 0x5u);  // 001B4C1A push 0x05
        Push(c, 0x2u);  // 001B4C1C push 0x02
        c.ecx = c.esi;  // 001B4C1E mov ecx, esi
        CallAt(c, 0x00015A90, 0x001B4C25);  // 001B4C20 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001B4C25 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 001B4C27 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 001B4C2A push ecx
    c.eax = c.eax + 0x4u;  // 001B4C2B add eax, 0x04
    c.ecx = c.esp;  // 001B4C2E mov ecx, esp
    W32(c.esp + 0xFCu, c.esp);  // 001B4C30 mov [esp+0xFC], esp
    W32(c.ecx, c.edx);  // 001B4C37 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x001B4C3E);  // 001B4C39 call 0x0011E570
    Push(c, 0x3F000000u);  // 001B4C3E push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x001B4C48);  // 001B4C43 call 0x0011E4F0
    c.edi = R32(c.esp + 0x20u);  // 001B4C48 mov edi, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 001B4C4C add esp, 0x0C
loc_001B4C4F:
    c.eax = R32(c.esp + 0x10u);  // 001B4C4F mov eax, [esp+0x10]
    c.ebp = R32(c.esp + 0x138u);  // 001B4C53 mov ebp, [esp+0x138]
    c.edi = c.edi + 1u;  // 001B4C5A inc edi
    c.eax = c.eax + 0x4u;  // 001B4C5B add eax, 0x04
    W32(c.esp + 0x10u, c.eax);  // 001B4C5E mov [esp+0x10], eax
    goto loc_001B4904;  // 001B4C62 jmp 0x001B4904
loc_001B4C67:
    CallAt(c, 0x0011DB20, 0x001B4C6C);  // 001B4C67 call 0x0011DB20
    c.esi = c.eax;  // 001B4C6C mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B4C6E add esp, 0x04
    if (c.esi == c.ebx) {  // 001B4C73 jnz 0x001B4C7A
        c.esi = 0x922E94u;  // 001B4C75 mov esi, 0x922E94
    }
    Push(c, 0x14B95ADAu);  // 001B4C7A push 0x14B95ADA
    c.ecx = c.esi;  // 001B4C7F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B4C86);  // 001B4C81 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001B4C88 jnz 0x001B4CA4
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001B4C8A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x2Cu, uint8_t((c.eax & 0xFF)));  // 001B4C8F mov byte ptr [esp+0x2C], al
        c.ecx = R32(c.esp + 0x2Cu);  // 001B4C93 mov ecx, [esp+0x2C]
        Push(c, c.ecx);  // 001B4C97 push ecx
        Push(c, 0x14B95ADAu);  // 001B4C98 push 0x14B95ADA
        c.ecx = c.esi;  // 001B4C9D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B4CA4);  // 001B4C9F call 0x0011EA10
    }
    Push(c, c.ebp);  // 001B4CA4 push ebp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 001B4CA5 mov byte ptr [eax], bl
    CallAt(c, 0x0011DB20, 0x001B4CAC);  // 001B4CA7 call 0x0011DB20
    c.esi = c.eax;  // 001B4CAC mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B4CAE add esp, 0x04
    if (c.esi == c.ebx) {  // 001B4CB3 jnz 0x001B4CBA
        c.esi = 0x922E94u;  // 001B4CB5 mov esi, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001B4CBA push 0x605894E
    c.ecx = c.esi;  // 001B4CBF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B4CC6);  // 001B4CC1 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001B4CC8 jnz 0x001B4D02
        W32(c.esp + 0x94u, c.ebx);  // 001B4CCA mov [esp+0x94], ebx
        W32(c.esp + 0x98u, c.ebx);  // 001B4CD1 mov [esp+0x98], ebx
        W32(c.esp + 0x9Cu, c.ebx);  // 001B4CD8 mov [esp+0x9C], ebx
        c.edx = c.esp + 0x94u;  // 001B4CDF lea edx, [esp+0x94]
        Push(c, c.edx);  // 001B4CE6 push edx
        Push(c, 0x605894Eu);  // 001B4CE7 push 0x605894E
        c.ecx = c.esi;  // 001B4CEC mov ecx, esi
        W8(c.esp + 0x138u, uint8_t(0xDu));  // 001B4CEE mov byte ptr [esp+0x138], 0x0D
        CallAt(c, 0x0045CC80, 0x001B4CFB);  // 001B4CF6 call 0x0045CC80
        W8(c.esp + 0x130u, uint8_t((c.ebx & 0xFF)));  // 001B4CFB mov byte ptr [esp+0x130], bl
    }
    c.esi = R32(c.eax);  // 001B4D02 mov esi, [eax]
    c.ecx = R32(c.esi + 0x8u);  // 001B4D04 mov ecx, [esi+0x08]
    c.edx = 0u;  // 001B4D07 xor edx, edx
    if (c.ecx <= c.ebx) goto loc_001B4190;  // 001B4D0B jbe 0x001B4190
    c.eax = R32(c.esi);  // 001B4D11 mov eax, [esi]
    c.ecx = c.eax + c.ecx * 4;  // 001B4D13 lea ecx, [eax+ecx*4]
    if (c.eax == c.ecx) goto loc_001B4190;  // 001B4D18 jz 0x001B4190
    c.edi = c.edi;  // 001B4D1E mov edi, edi
loc_001B4D20:
    if (c.edx != c.ebx) {  // 001B4D22 jz 0x001B4D31
        c.eax = c.eax + 0x4u;  // 001B4D24 add eax, 0x04
        c.edx = c.edx - 1u;  // 001B4D27 dec edx
        if (c.eax != c.ecx) goto loc_001B4D20;  // 001B4D2A jnz 0x001B4D20
        goto loc_001B4190;  // 001B4D2C jmp 0x001B4190
    }
    if (c.eax == c.ecx) goto loc_001B4190;  // 001B4D33 jz 0x001B4190
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 001B4D39 add ecx, 0xFFFFFFFC
    if (c.eax == c.ecx) goto loc_001B4D4C;  // 001B4D3E jz 0x001B4D4C
loc_001B4D40:
    c.edx = R32(c.eax + 0x4u);  // 001B4D40 mov edx, [eax+0x04]
    W32(c.eax, c.edx);  // 001B4D43 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 001B4D45 add eax, 0x04
    if (c.eax != c.ecx) goto loc_001B4D40;  // 001B4D4A jnz 0x001B4D40
loc_001B4D4C:
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) - 1u);  // 001B4D4C dec [esi+0x08]
    goto loc_001B4190;  // 001B4D4F jmp 0x001B4190
loc_001B4D54:
    Push(c, c.ebp);  // 001B4D54 push ebp
    CallAt(c, R32(0x922540u), 0x001B4D5B);  // 001B4D55 call [0x00922540]
    c.eax = R32(c.esp + 0x1Cu);  // 001B4D5B mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001B4D5F add esp, 0x04
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x130u, 0xFFFFFFFFu);  // 001B4D64 mov dword ptr [esp+0x130], 0xFFFFFFFF
    if (ua != ub) {  // 001B4D6F jz 0x001B4D7A
        Push(c, c.eax);  // 001B4D71 push eax
        CallAt(c, 0x002F5E10, 0x001B4D77);  // 001B4D72 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001B4D77 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x128u);  // 001B4D7A mov ecx, [esp+0x128]
    c.edi = Pop(c);  // 001B4D81 pop edi
    c.esi = Pop(c);  // 001B4D82 pop esi
    c.ebp = Pop(c);  // 001B4D83 pop ebp
    W32(c.fs_base, c.ecx);  // 001B4D84 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001B4D8B pop ebx
    c.esp = c.esp + 0x124u;  // 001B4D8C add esp, 0x124
    return Ret(c);  // 001B4D92 ret
}

// BroScr_WeaponClassFor (001A2E70): (a weapon's name) the script's weapon table built entry by entry (how it fires, its class, its name and its figures), then the entry for this weapon
void BroScr_WeaponClassFor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001A2E70 push 0xFFFFFFFF
    Push(c, 0x37021Eu);  // 001A2E72 push 0x37021E
    c.eax = R32(c.fs_base);  // 001A2E77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001A2E7D push eax
    W32(c.fs_base, c.esp);  // 001A2E7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 001A2E85 sub esp, 0x0C
    LoadSS(c, 0, R32(0x83ED78u));  // 001A2E88 movss xmm0, dword ptr [0x0083ED78]
    Push(c, c.esi);  // 001A2E90 push esi
    Push(c, c.edi);  // 001A2E91 push edi
    Push(c, c.ecx);  // 001A2E92 push ecx
    c.eax = c.esp;  // 001A2E93 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 001A2E95 mov [esp+0x0C], esp
    W32(c.eax, 0x1Eu);  // 001A2E99 mov dword ptr [eax], 0x1E
    c.eax = R32(0x922EA4u);  // 001A2E9F mov eax, [0x00922EA4]
    Push(c, c.eax);  // 001A2EA4 push eax
    Push(c, c.ecx);  // 001A2EA5 push ecx
    W32(c.esp + 0x14u, c.esp);  // 001A2EA6 mov [esp+0x14], esp
    c.eax = c.esp;  // 001A2EAA mov eax, esp
    Push(c, c.ecx);  // 001A2EAC push ecx
    c.ecx = c.esp;  // 001A2EAD mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 001A2EAF mov [esp+0x18], esp
    Push(c, 0x825FD8u);  // 001A2EB3 push 0x825FD8
    W32(c.eax, c.xmm[0].u[0]);  // 001A2EB8 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x001A2EC1);  // 001A2EBC call 0x0011EB50
    Push(c, c.ecx);  // 001A2EC1 push ecx
    c.ecx = c.esp;  // 001A2EC2 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 001A2EC4 mov [esp+0x20], esp
    Push(c, 0x82B6A4u);  // 001A2EC8 push 0x82B6A4
    W32(c.esp + 0x34u, 0x0u);  // 001A2ECD mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EB50, 0x001A2EDA);  // 001A2ED5 call 0x0011EB50
    Push(c, c.ecx);  // 001A2EDA push ecx
    c.ecx = c.esp;  // 001A2EDB mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001A2EDD mov [esp+0x28], esp
    Push(c, 0x832430u);  // 001A2EE1 push 0x832430
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 001A2EE6 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011EB50, 0x001A2EF0);  // 001A2EEB call 0x0011EB50
    c.esi = R32(c.esp + 0x3Cu);  // 001A2EF0 mov esi, [esp+0x3C]
    Push(c, c.ecx);  // 001A2EF4 push ecx
    c.eax = c.esp;  // 001A2EF5 mov eax, esp
    c.edi = c.edi | 0xFFFFFFFFu;  // 001A2EF7 or edi, 0xFFFFFFFF
    W32(c.esp + 0x2Cu, c.esp);  // 001A2EFA mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001A2EFE mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A2F00 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A2F09);  // 001A2F04 call 0x001A0EA0
    LoadSS(c, 0, R32(0x83ECA0u));  // 001A2F09 movss xmm0, dword ptr [0x0083ECA0]
    c.esp = c.esp + 0x18u;  // 001A2F11 add esp, 0x18
    c.eax = c.esp;  // 001A2F14 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A2F16 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A2F1A push ecx
    W32(c.eax, 0x8u);  // 001A2F1B mov dword ptr [eax], 0x08
    c.eax = c.esp;  // 001A2F21 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A2F23 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A2F27 movss [eax], xmm0
    c.ecx = R32(0x922EA4u);  // 001A2F2B mov ecx, [0x00922EA4]
    Push(c, c.ecx);  // 001A2F31 push ecx
    Push(c, c.ecx);  // 001A2F32 push ecx
    c.ecx = c.esp;  // 001A2F33 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A2F35 mov [esp+0x34], esp
    Push(c, 0x825FD0u);  // 001A2F39 push 0x825FD0
    CallAt(c, 0x0011EB50, 0x001A2F43);  // 001A2F3E call 0x0011EB50
    Push(c, c.ecx);  // 001A2F43 push ecx
    c.ecx = c.esp;  // 001A2F44 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A2F46 mov [esp+0x24], esp
    Push(c, 0x82B698u);  // 001A2F4A push 0x82B698
    W32(c.esp + 0x34u, 0x2u);  // 001A2F4F mov dword ptr [esp+0x34], 0x02
    CallAt(c, 0x0011EB50, 0x001A2F5C);  // 001A2F57 call 0x0011EB50
    Push(c, c.ecx);  // 001A2F5C push ecx
    c.ecx = c.esp;  // 001A2F5D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A2F5F mov [esp+0x24], esp
    Push(c, 0x800B00u);  // 001A2F63 push 0x800B00
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 001A2F68 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011EB50, 0x001A2F72);  // 001A2F6D call 0x0011EB50
    Push(c, c.ecx);  // 001A2F72 push ecx
    c.eax = c.esp;  // 001A2F73 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A2F75 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A2F79 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A2F7B mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A2F84);  // 001A2F7F call 0x001A0EA0
    c.esp = c.esp + 0x18u;  // 001A2F84 add esp, 0x18
    c.eax = c.esp;  // 001A2F87 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A2F89 mov [esp+0x28], esp
    W32(c.eax, 0x5u);  // 001A2F8D mov dword ptr [eax], 0x05
    Push(c, c.ecx);  // 001A2F93 push ecx
    LoadSS(c, 0, R32(0x83EC44u));  // 001A2F94 movss xmm0, dword ptr [0x0083EC44]
    c.eax = c.esp;  // 001A2F9C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A2F9E mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A2FA2 movss [eax], xmm0
    c.edx = R32(0x922EA4u);  // 001A2FA6 mov edx, [0x00922EA4]
    Push(c, c.edx);  // 001A2FAC push edx
    Push(c, c.ecx);  // 001A2FAD push ecx
    c.ecx = c.esp;  // 001A2FAE mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A2FB0 mov [esp+0x34], esp
    Push(c, 0x825FC8u);  // 001A2FB4 push 0x825FC8
    CallAt(c, 0x0011EB50, 0x001A2FBE);  // 001A2FB9 call 0x0011EB50
    Push(c, c.ecx);  // 001A2FBE push ecx
    c.ecx = c.esp;  // 001A2FBF mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A2FC1 mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A2FC5 push 0x82B6A4
    W32(c.esp + 0x34u, 0x4u);  // 001A2FCA mov dword ptr [esp+0x34], 0x04
    CallAt(c, 0x0011EB50, 0x001A2FD7);  // 001A2FD2 call 0x0011EB50
    Push(c, c.ecx);  // 001A2FD7 push ecx
    c.ecx = c.esp;  // 001A2FD8 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A2FDA mov [esp+0x24], esp
    Push(c, 0x824808u);  // 001A2FDE push 0x824808
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 001A2FE3 mov byte ptr [esp+0x38], 0x05
    CallAt(c, 0x0011EB50, 0x001A2FED);  // 001A2FE8 call 0x0011EB50
    Push(c, c.ecx);  // 001A2FED push ecx
    c.eax = c.esp;  // 001A2FEE mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A2FF0 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A2FF4 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A2FF6 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A2FFF);  // 001A2FFA call 0x001A0EA0
    LoadSS(c, 0, R32(0x83EC44u));  // 001A2FFF movss xmm0, dword ptr [0x0083EC44]
    c.esp = c.esp + 0x18u;  // 001A3007 add esp, 0x18
    c.eax = c.esp;  // 001A300A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A300C mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A3010 push ecx
    W32(c.eax, 0xAu);  // 001A3011 mov dword ptr [eax], 0x0A
    c.eax = c.esp;  // 001A3017 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A3019 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A301D movss [eax], xmm0
    c.eax = R32(0x922EA4u);  // 001A3021 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 001A3026 push eax
    Push(c, c.ecx);  // 001A3027 push ecx
    c.ecx = c.esp;  // 001A3028 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A302A mov [esp+0x34], esp
    Push(c, 0x825FD0u);  // 001A302E push 0x825FD0
    CallAt(c, 0x0011EB50, 0x001A3038);  // 001A3033 call 0x0011EB50
    Push(c, c.ecx);  // 001A3038 push ecx
    c.ecx = c.esp;  // 001A3039 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A303B mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A303F push 0x82B6A4
    W32(c.esp + 0x34u, 0x6u);  // 001A3044 mov dword ptr [esp+0x34], 0x06
    CallAt(c, 0x0011EB50, 0x001A3051);  // 001A304C call 0x0011EB50
    Push(c, c.ecx);  // 001A3051 push ecx
    c.ecx = c.esp;  // 001A3052 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3054 mov [esp+0x24], esp
    Push(c, 0x8247FCu);  // 001A3058 push 0x8247FC
    W8(c.esp + 0x38u, uint8_t(0x7u));  // 001A305D mov byte ptr [esp+0x38], 0x07
    CallAt(c, 0x0011EB50, 0x001A3067);  // 001A3062 call 0x0011EB50
    Push(c, c.ecx);  // 001A3067 push ecx
    c.eax = c.esp;  // 001A3068 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A306A mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A306E mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A3070 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A3079);  // 001A3074 call 0x001A0EA0
    LoadSS(c, 0, R32(0x7F9780u));  // 001A3079 movss xmm0, dword ptr [0x007F9780]
    c.esp = c.esp + 0x18u;  // 001A3081 add esp, 0x18
    c.eax = c.esp;  // 001A3084 mov eax, esp
    W32(c.eax, 0x20u);  // 001A3086 mov dword ptr [eax], 0x20
    c.ecx = R32(0x922EA4u);  // 001A308C mov ecx, [0x00922EA4]
    W32(c.esp + 0x28u, c.esp);  // 001A3092 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A3096 push ecx
    Push(c, c.ecx);  // 001A3097 push ecx
    W32(c.esp + 0x30u, c.esp);  // 001A3098 mov [esp+0x30], esp
    c.eax = c.esp;  // 001A309C mov eax, esp
    Push(c, c.ecx);  // 001A309E push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001A309F movss [eax], xmm0
    c.ecx = c.esp;  // 001A30A3 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A30A5 mov [esp+0x34], esp
    Push(c, 0x825FD8u);  // 001A30A9 push 0x825FD8
    CallAt(c, 0x0011EB50, 0x001A30B3);  // 001A30AE call 0x0011EB50
    Push(c, c.ecx);  // 001A30B3 push ecx
    c.ecx = c.esp;  // 001A30B4 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A30B6 mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A30BA push 0x82B6A4
    W32(c.esp + 0x34u, 0x8u);  // 001A30BF mov dword ptr [esp+0x34], 0x08
    CallAt(c, 0x0011EB50, 0x001A30CC);  // 001A30C7 call 0x0011EB50
    Push(c, c.ecx);  // 001A30CC push ecx
    c.ecx = c.esp;  // 001A30CD mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A30CF mov [esp+0x24], esp
    Push(c, 0x8247F4u);  // 001A30D3 push 0x8247F4
    W8(c.esp + 0x38u, uint8_t(0x9u));  // 001A30D8 mov byte ptr [esp+0x38], 0x09
    CallAt(c, 0x0011EB50, 0x001A30E2);  // 001A30DD call 0x0011EB50
    Push(c, c.ecx);  // 001A30E2 push ecx
    c.eax = c.esp;  // 001A30E3 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A30E5 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A30E9 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A30EB mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A30F4);  // 001A30EF call 0x001A0EA0
    LoadSS(c, 0, R32(0x83ED78u));  // 001A30F4 movss xmm0, dword ptr [0x0083ED78]
    c.esp = c.esp + 0x18u;  // 001A30FC add esp, 0x18
    c.eax = c.esp;  // 001A30FF mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A3101 mov [esp+0x28], esp
    W32(c.eax, 0x1Eu);  // 001A3105 mov dword ptr [eax], 0x1E
    c.edx = R32(0x922EA4u);  // 001A310B mov edx, [0x00922EA4]
    Push(c, c.edx);  // 001A3111 push edx
    Push(c, c.ecx);  // 001A3112 push ecx
    W32(c.esp + 0x30u, c.esp);  // 001A3113 mov [esp+0x30], esp
    c.eax = c.esp;  // 001A3117 mov eax, esp
    Push(c, c.ecx);  // 001A3119 push ecx
    c.ecx = c.esp;  // 001A311A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A311C mov [esp+0x34], esp
    Push(c, 0x825FD8u);  // 001A3120 push 0x825FD8
    W32(c.eax, c.xmm[0].u[0]);  // 001A3125 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x001A312E);  // 001A3129 call 0x0011EB50
    Push(c, c.ecx);  // 001A312E push ecx
    c.ecx = c.esp;  // 001A312F mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3131 mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A3135 push 0x82B6A4
    W32(c.esp + 0x34u, 0xAu);  // 001A313A mov dword ptr [esp+0x34], 0x0A
    CallAt(c, 0x0011EB50, 0x001A3147);  // 001A3142 call 0x0011EB50
    Push(c, c.ecx);  // 001A3147 push ecx
    c.ecx = c.esp;  // 001A3148 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A314A mov [esp+0x24], esp
    Push(c, 0x8247ECu);  // 001A314E push 0x8247EC
    W8(c.esp + 0x38u, uint8_t(0xBu));  // 001A3153 mov byte ptr [esp+0x38], 0x0B
    CallAt(c, 0x0011EB50, 0x001A315D);  // 001A3158 call 0x0011EB50
    Push(c, c.ecx);  // 001A315D push ecx
    c.eax = c.esp;  // 001A315E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A3160 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A3164 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A3166 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A316F);  // 001A316A call 0x001A0EA0
    LoadSS(c, 0, R32(0x83EAF4u));  // 001A316F movss xmm0, dword ptr [0x0083EAF4]
    c.esp = c.esp + 0x18u;  // 001A3177 add esp, 0x18
    c.eax = c.esp;  // 001A317A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A317C mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A3180 push ecx
    W32(c.eax, 0x5u);  // 001A3181 mov dword ptr [eax], 0x05
    c.eax = c.esp;  // 001A3187 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A3189 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A318D movss [eax], xmm0
    c.eax = R32(0x922EA4u);  // 001A3191 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 001A3196 push eax
    Push(c, c.ecx);  // 001A3197 push ecx
    c.ecx = c.esp;  // 001A3198 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A319A mov [esp+0x34], esp
    Push(c, 0x825FC8u);  // 001A319E push 0x825FC8
    CallAt(c, 0x0011EB50, 0x001A31A8);  // 001A31A3 call 0x0011EB50
    Push(c, c.ecx);  // 001A31A8 push ecx
    c.ecx = c.esp;  // 001A31A9 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A31AB mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A31AF push 0x82B6A4
    W32(c.esp + 0x34u, 0xCu);  // 001A31B4 mov dword ptr [esp+0x34], 0x0C
    CallAt(c, 0x0011EB50, 0x001A31C1);  // 001A31BC call 0x0011EB50
    Push(c, c.ecx);  // 001A31C1 push ecx
    c.ecx = c.esp;  // 001A31C2 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A31C4 mov [esp+0x24], esp
    Push(c, 0x8244F4u);  // 001A31C8 push 0x8244F4
    W8(c.esp + 0x38u, uint8_t(0xDu));  // 001A31CD mov byte ptr [esp+0x38], 0x0D
    CallAt(c, 0x0011EB50, 0x001A31D7);  // 001A31D2 call 0x0011EB50
    Push(c, c.ecx);  // 001A31D7 push ecx
    c.eax = c.esp;  // 001A31D8 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A31DA mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A31DE mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A31E0 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A31E9);  // 001A31E4 call 0x001A0EA0
    LoadSS(c, 0, R32(0x83EAF4u));  // 001A31E9 movss xmm0, dword ptr [0x0083EAF4]
    c.esp = c.esp + 0x18u;  // 001A31F1 add esp, 0x18
    c.eax = c.esp;  // 001A31F4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A31F6 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A31FA push ecx
    W32(c.eax, 0x5u);  // 001A31FB mov dword ptr [eax], 0x05
    c.eax = c.esp;  // 001A3201 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A3203 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A3207 movss [eax], xmm0
    c.ecx = R32(0x922EA4u);  // 001A320B mov ecx, [0x00922EA4]
    Push(c, c.ecx);  // 001A3211 push ecx
    Push(c, c.ecx);  // 001A3212 push ecx
    c.ecx = c.esp;  // 001A3213 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A3215 mov [esp+0x34], esp
    Push(c, 0x825FC8u);  // 001A3219 push 0x825FC8
    CallAt(c, 0x0011EB50, 0x001A3223);  // 001A321E call 0x0011EB50
    Push(c, c.ecx);  // 001A3223 push ecx
    c.ecx = c.esp;  // 001A3224 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3226 mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A322A push 0x82B6A4
    W32(c.esp + 0x34u, 0xEu);  // 001A322F mov dword ptr [esp+0x34], 0x0E
    CallAt(c, 0x0011EB50, 0x001A323C);  // 001A3237 call 0x0011EB50
    Push(c, c.ecx);  // 001A323C push ecx
    c.ecx = c.esp;  // 001A323D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A323F mov [esp+0x24], esp
    Push(c, 0x825FB4u);  // 001A3243 push 0x825FB4
    W8(c.esp + 0x38u, uint8_t(0xFu));  // 001A3248 mov byte ptr [esp+0x38], 0x0F
    CallAt(c, 0x0011EB50, 0x001A3252);  // 001A324D call 0x0011EB50
    Push(c, c.ecx);  // 001A3252 push ecx
    c.eax = c.esp;  // 001A3253 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A3255 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A3259 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A325B mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A3264);  // 001A325F call 0x001A0EA0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 001A3264 movss xmm0, dword ptr [0x0083EC9C]
    c.esp = c.esp + 0x18u;  // 001A326C add esp, 0x18
    c.eax = c.esp;  // 001A326F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A3271 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A3275 push ecx
    W32(c.eax, 0x1u);  // 001A3276 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 001A327C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A327E mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A3282 movss [eax], xmm0
    c.edx = R32(0x922EA4u);  // 001A3286 mov edx, [0x00922EA4]
    Push(c, c.edx);  // 001A328C push edx
    Push(c, c.ecx);  // 001A328D push ecx
    c.ecx = c.esp;  // 001A328E mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A3290 mov [esp+0x34], esp
    Push(c, 0x825FC8u);  // 001A3294 push 0x825FC8
    CallAt(c, 0x0011EB50, 0x001A329E);  // 001A3299 call 0x0011EB50
    Push(c, c.ecx);  // 001A329E push ecx
    c.ecx = c.esp;  // 001A329F mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A32A1 mov [esp+0x24], esp
    Push(c, 0x824750u);  // 001A32A5 push 0x824750
    W32(c.esp + 0x34u, 0x10u);  // 001A32AA mov dword ptr [esp+0x34], 0x10
    CallAt(c, 0x0011EB50, 0x001A32B7);  // 001A32B2 call 0x0011EB50
    Push(c, c.ecx);  // 001A32B7 push ecx
    c.ecx = c.esp;  // 001A32B8 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A32BA mov [esp+0x24], esp
    Push(c, 0x824750u);  // 001A32BE push 0x824750
    W8(c.esp + 0x38u, uint8_t(0x11u));  // 001A32C3 mov byte ptr [esp+0x38], 0x11
    CallAt(c, 0x0011EB50, 0x001A32CD);  // 001A32C8 call 0x0011EB50
    Push(c, c.ecx);  // 001A32CD push ecx
    W32(c.esp + 0x40u, c.esp);  // 001A32CE mov [esp+0x40], esp
    c.eax = c.esp;  // 001A32D2 mov eax, esp
    W32(c.eax, c.esi);  // 001A32D4 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A32D6 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A32DF);  // 001A32DA call 0x001A0EA0
    LoadSS(c, 0, R32(0x83ECE8u));  // 001A32DF movss xmm0, dword ptr [0x0083ECE8]
    c.esp = c.esp + 0x18u;  // 001A32E7 add esp, 0x18
    c.eax = c.esp;  // 001A32EA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A32EC mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A32F0 push ecx
    W32(c.eax, 0x1u);  // 001A32F1 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 001A32F7 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A32F9 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A32FD movss [eax], xmm0
    c.eax = R32(0x922EA4u);  // 001A3301 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 001A3306 push eax
    Push(c, c.ecx);  // 001A3307 push ecx
    c.ecx = c.esp;  // 001A3308 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A330A mov [esp+0x34], esp
    Push(c, 0x825FC8u);  // 001A330E push 0x825FC8
    CallAt(c, 0x0011EB50, 0x001A3318);  // 001A3313 call 0x0011EB50
    Push(c, c.ecx);  // 001A3318 push ecx
    c.ecx = c.esp;  // 001A3319 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A331B mov [esp+0x24], esp
    Push(c, 0x825FA4u);  // 001A331F push 0x825FA4
    W32(c.esp + 0x34u, 0x12u);  // 001A3324 mov dword ptr [esp+0x34], 0x12
    CallAt(c, 0x0011EB50, 0x001A3331);  // 001A332C call 0x0011EB50
    Push(c, c.ecx);  // 001A3331 push ecx
    c.ecx = c.esp;  // 001A3332 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3334 mov [esp+0x24], esp
    Push(c, 0x825FA4u);  // 001A3338 push 0x825FA4
    W8(c.esp + 0x38u, uint8_t(0x13u));  // 001A333D mov byte ptr [esp+0x38], 0x13
    CallAt(c, 0x0011EB50, 0x001A3347);  // 001A3342 call 0x0011EB50
    Push(c, c.ecx);  // 001A3347 push ecx
    c.eax = c.esp;  // 001A3348 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A334A mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A334E mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A3350 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A3359);  // 001A3354 call 0x001A0EA0
    LoadSS(c, 0, R32(0x83EB98u));  // 001A3359 movss xmm0, dword ptr [0x0083EB98]
    c.esp = c.esp + 0x18u;  // 001A3361 add esp, 0x18
    c.eax = c.esp;  // 001A3364 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A3366 mov [esp+0x28], esp
    W32(c.eax, 0x96u);  // 001A336A mov dword ptr [eax], 0x96
    c.ecx = R32(0x922EA4u);  // 001A3370 mov ecx, [0x00922EA4]
    Push(c, c.ecx);  // 001A3376 push ecx
    Push(c, c.ecx);  // 001A3377 push ecx
    W32(c.esp + 0x30u, c.esp);  // 001A3378 mov [esp+0x30], esp
    c.eax = c.esp;  // 001A337C mov eax, esp
    Push(c, c.ecx);  // 001A337E push ecx
    c.ecx = c.esp;  // 001A337F mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A3381 mov [esp+0x34], esp
    Push(c, 0x8367F4u);  // 001A3385 push 0x8367F4
    W32(c.eax, c.xmm[0].u[0]);  // 001A338A movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x001A3393);  // 001A338E call 0x0011EB50
    Push(c, c.ecx);  // 001A3393 push ecx
    c.ecx = c.esp;  // 001A3394 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3396 mov [esp+0x24], esp
    Push(c, 0x8367F4u);  // 001A339A push 0x8367F4
    W32(c.esp + 0x34u, 0x14u);  // 001A339F mov dword ptr [esp+0x34], 0x14
    CallAt(c, 0x0011EB50, 0x001A33AC);  // 001A33A7 call 0x0011EB50
    Push(c, c.ecx);  // 001A33AC push ecx
    c.ecx = c.esp;  // 001A33AD mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A33AF mov [esp+0x24], esp
    Push(c, 0x8247E4u);  // 001A33B3 push 0x8247E4
    W8(c.esp + 0x38u, uint8_t(0x15u));  // 001A33B8 mov byte ptr [esp+0x38], 0x15
    CallAt(c, 0x0011EB50, 0x001A33C2);  // 001A33BD call 0x0011EB50
    Push(c, c.ecx);  // 001A33C2 push ecx
    c.eax = c.esp;  // 001A33C3 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A33C5 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A33C9 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A33CB mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A33D4);  // 001A33CF call 0x001A0EA0
    c.esp = c.esp + 0x18u;  // 001A33D4 add esp, 0x18
    c.eax = c.esp;  // 001A33D7 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A33D9 mov [esp+0x28], esp
    W32(c.eax, 0x7u);  // 001A33DD mov dword ptr [eax], 0x07
    Push(c, c.ecx);  // 001A33E3 push ecx
    LoadSS(c, 0, R32(0x83EC24u));  // 001A33E4 movss xmm0, dword ptr [0x0083EC24]
    c.eax = c.esp;  // 001A33EC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A33EE mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A33F2 movss [eax], xmm0
    c.edx = R32(0x922EA4u);  // 001A33F6 mov edx, [0x00922EA4]
    Push(c, c.edx);  // 001A33FC push edx
    Push(c, c.ecx);  // 001A33FD push ecx
    c.ecx = c.esp;  // 001A33FE mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A3400 mov [esp+0x34], esp
    Push(c, 0x825FD0u);  // 001A3404 push 0x825FD0
    CallAt(c, 0x0011EB50, 0x001A340E);  // 001A3409 call 0x0011EB50
    Push(c, c.ecx);  // 001A340E push ecx
    c.ecx = c.esp;  // 001A340F mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3411 mov [esp+0x24], esp
    Push(c, 0x82B698u);  // 001A3415 push 0x82B698
    W32(c.esp + 0x34u, 0x16u);  // 001A341A mov dword ptr [esp+0x34], 0x16
    CallAt(c, 0x0011EB50, 0x001A3427);  // 001A3422 call 0x0011EB50
    Push(c, c.ecx);  // 001A3427 push ecx
    c.ecx = c.esp;  // 001A3428 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A342A mov [esp+0x24], esp
    Push(c, 0x824810u);  // 001A342E push 0x824810
    W8(c.esp + 0x38u, uint8_t(0x17u));  // 001A3433 mov byte ptr [esp+0x38], 0x17
    CallAt(c, 0x0011EB50, 0x001A343D);  // 001A3438 call 0x0011EB50
    Push(c, c.ecx);  // 001A343D push ecx
    c.eax = c.esp;  // 001A343E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A3440 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A3444 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A3446 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A344F);  // 001A344A call 0x001A0EA0
    LoadSS(c, 0, R32(0x83EC24u));  // 001A344F movss xmm0, dword ptr [0x0083EC24]
    c.esp = c.esp + 0x18u;  // 001A3457 add esp, 0x18
    c.eax = c.esp;  // 001A345A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A345C mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A3460 push ecx
    W32(c.eax, 0xFu);  // 001A3461 mov dword ptr [eax], 0x0F
    c.eax = c.esp;  // 001A3467 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A3469 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A346D movss [eax], xmm0
    c.eax = R32(0x922EA4u);  // 001A3471 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 001A3476 push eax
    Push(c, c.ecx);  // 001A3477 push ecx
    c.ecx = c.esp;  // 001A3478 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A347A mov [esp+0x34], esp
    Push(c, 0x825FD0u);  // 001A347E push 0x825FD0
    CallAt(c, 0x0011EB50, 0x001A3488);  // 001A3483 call 0x0011EB50
    Push(c, c.ecx);  // 001A3488 push ecx
    c.ecx = c.esp;  // 001A3489 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A348B mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A348F push 0x82B6A4
    W32(c.esp + 0x34u, 0x18u);  // 001A3494 mov dword ptr [esp+0x34], 0x18
    CallAt(c, 0x0011EB50, 0x001A34A1);  // 001A349C call 0x0011EB50
    Push(c, c.ecx);  // 001A34A1 push ecx
    c.ecx = c.esp;  // 001A34A2 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A34A4 mov [esp+0x24], esp
    Push(c, 0x81F5B0u);  // 001A34A8 push 0x81F5B0
    W8(c.esp + 0x38u, uint8_t(0x19u));  // 001A34AD mov byte ptr [esp+0x38], 0x19
    CallAt(c, 0x0011EB50, 0x001A34B7);  // 001A34B2 call 0x0011EB50
    Push(c, c.ecx);  // 001A34B7 push ecx
    c.eax = c.esp;  // 001A34B8 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A34BA mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A34BE mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A34C0 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A34C9);  // 001A34C4 call 0x001A0EA0
    LoadSS(c, 0, R32(0x7C6490u));  // 001A34C9 movss xmm0, dword ptr [0x007C6490]
    c.esp = c.esp + 0x18u;  // 001A34D1 add esp, 0x18
    c.eax = c.esp;  // 001A34D4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A34D6 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A34DA push ecx
    W32(c.eax, 0x8u);  // 001A34DB mov dword ptr [eax], 0x08
    c.eax = c.esp;  // 001A34E1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A34E3 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A34E7 movss [eax], xmm0
    c.ecx = R32(0x922EA4u);  // 001A34EB mov ecx, [0x00922EA4]
    Push(c, c.ecx);  // 001A34F1 push ecx
    Push(c, c.ecx);  // 001A34F2 push ecx
    c.ecx = c.esp;  // 001A34F3 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A34F5 mov [esp+0x34], esp
    Push(c, 0x825FD0u);  // 001A34F9 push 0x825FD0
    CallAt(c, 0x0011EB50, 0x001A3503);  // 001A34FE call 0x0011EB50
    Push(c, c.ecx);  // 001A3503 push ecx
    c.ecx = c.esp;  // 001A3504 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3506 mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A350A push 0x82B6A4
    W32(c.esp + 0x34u, 0x1Au);  // 001A350F mov dword ptr [esp+0x34], 0x1A
    CallAt(c, 0x0011EB50, 0x001A351C);  // 001A3517 call 0x0011EB50
    Push(c, c.ecx);  // 001A351C push ecx
    c.ecx = c.esp;  // 001A351D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A351F mov [esp+0x24], esp
    Push(c, 0x7F88C0u);  // 001A3523 push 0x7F88C0
    W8(c.esp + 0x38u, uint8_t(0x1Bu));  // 001A3528 mov byte ptr [esp+0x38], 0x1B
    CallAt(c, 0x0011EB50, 0x001A3532);  // 001A352D call 0x0011EB50
    Push(c, c.ecx);  // 001A3532 push ecx
    c.eax = c.esp;  // 001A3533 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A3535 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A3539 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A353B mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A3544);  // 001A353F call 0x001A0EA0
    LoadSS(c, 0, R32(0x7F4D98u));  // 001A3544 movss xmm0, dword ptr [0x007F4D98]
    c.esp = c.esp + 0x18u;  // 001A354C add esp, 0x18
    c.eax = c.esp;  // 001A354F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A3551 mov [esp+0x28], esp
    W32(c.eax, 0x1Eu);  // 001A3555 mov dword ptr [eax], 0x1E
    c.edx = R32(0x922EA4u);  // 001A355B mov edx, [0x00922EA4]
    Push(c, c.edx);  // 001A3561 push edx
    Push(c, c.ecx);  // 001A3562 push ecx
    W32(c.esp + 0x30u, c.esp);  // 001A3563 mov [esp+0x30], esp
    c.eax = c.esp;  // 001A3567 mov eax, esp
    Push(c, c.ecx);  // 001A3569 push ecx
    c.ecx = c.esp;  // 001A356A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A356C mov [esp+0x34], esp
    Push(c, 0x825FD8u);  // 001A3570 push 0x825FD8
    W32(c.eax, c.xmm[0].u[0]);  // 001A3575 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x001A357E);  // 001A3579 call 0x0011EB50
    Push(c, c.ecx);  // 001A357E push ecx
    c.ecx = c.esp;  // 001A357F mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3581 mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A3585 push 0x82B6A4
    W32(c.esp + 0x34u, 0x1Cu);  // 001A358A mov dword ptr [esp+0x34], 0x1C
    CallAt(c, 0x0011EB50, 0x001A3597);  // 001A3592 call 0x0011EB50
    Push(c, c.ecx);  // 001A3597 push ecx
    c.ecx = c.esp;  // 001A3598 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A359A mov [esp+0x24], esp
    Push(c, 0x7F88CCu);  // 001A359E push 0x7F88CC
    W8(c.esp + 0x38u, uint8_t(0x1Du));  // 001A35A3 mov byte ptr [esp+0x38], 0x1D
    CallAt(c, 0x0011EB50, 0x001A35AD);  // 001A35A8 call 0x0011EB50
    Push(c, c.ecx);  // 001A35AD push ecx
    c.eax = c.esp;  // 001A35AE mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A35B0 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A35B4 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A35B6 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A35BF);  // 001A35BA call 0x001A0EA0
    LoadSS(c, 0, R32(0x825FA0u));  // 001A35BF movss xmm0, dword ptr [0x00825FA0]
    c.esp = c.esp + 0x18u;  // 001A35C7 add esp, 0x18
    c.eax = c.esp;  // 001A35CA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A35CC mov [esp+0x28], esp
    W32(c.eax, 0x14u);  // 001A35D0 mov dword ptr [eax], 0x14
    c.eax = R32(0x922EA4u);  // 001A35D6 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 001A35DB push eax
    Push(c, c.ecx);  // 001A35DC push ecx
    W32(c.esp + 0x30u, c.esp);  // 001A35DD mov [esp+0x30], esp
    c.eax = c.esp;  // 001A35E1 mov eax, esp
    Push(c, c.ecx);  // 001A35E3 push ecx
    c.ecx = c.esp;  // 001A35E4 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A35E6 mov [esp+0x34], esp
    Push(c, 0x825FD8u);  // 001A35EA push 0x825FD8
    W32(c.eax, c.xmm[0].u[0]);  // 001A35EF movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x001A35F8);  // 001A35F3 call 0x0011EB50
    Push(c, c.ecx);  // 001A35F8 push ecx
    c.ecx = c.esp;  // 001A35F9 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A35FB mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A35FF push 0x82B6A4
    W32(c.esp + 0x34u, 0x1Eu);  // 001A3604 mov dword ptr [esp+0x34], 0x1E
    CallAt(c, 0x0011EB50, 0x001A3611);  // 001A360C call 0x0011EB50
    Push(c, c.ecx);  // 001A3611 push ecx
    c.ecx = c.esp;  // 001A3612 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3614 mov [esp+0x24], esp
    Push(c, 0x81F5BCu);  // 001A3618 push 0x81F5BC
    W8(c.esp + 0x38u, uint8_t(0x1Fu));  // 001A361D mov byte ptr [esp+0x38], 0x1F
    CallAt(c, 0x0011EB50, 0x001A3627);  // 001A3622 call 0x0011EB50
    Push(c, c.ecx);  // 001A3627 push ecx
    c.eax = c.esp;  // 001A3628 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A362A mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A362E mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A3630 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A3639);  // 001A3634 call 0x001A0EA0
    LoadSS(c, 0, R32(0x83EAF4u));  // 001A3639 movss xmm0, dword ptr [0x0083EAF4]
    c.esp = c.esp + 0x18u;  // 001A3641 add esp, 0x18
    c.eax = c.esp;  // 001A3644 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A3646 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A364A push ecx
    W32(c.eax, 0x5u);  // 001A364B mov dword ptr [eax], 0x05
    c.eax = c.esp;  // 001A3651 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A3653 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A3657 movss [eax], xmm0
    c.ecx = R32(0x922EA4u);  // 001A365B mov ecx, [0x00922EA4]
    Push(c, c.ecx);  // 001A3661 push ecx
    Push(c, c.ecx);  // 001A3662 push ecx
    c.ecx = c.esp;  // 001A3663 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A3665 mov [esp+0x34], esp
    Push(c, 0x825FC8u);  // 001A3669 push 0x825FC8
    CallAt(c, 0x0011EB50, 0x001A3673);  // 001A366E call 0x0011EB50
    Push(c, c.ecx);  // 001A3673 push ecx
    c.ecx = c.esp;  // 001A3674 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3676 mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A367A push 0x82B6A4
    W32(c.esp + 0x34u, 0x20u);  // 001A367F mov dword ptr [esp+0x34], 0x20
    CallAt(c, 0x0011EB50, 0x001A368C);  // 001A3687 call 0x0011EB50
    Push(c, c.ecx);  // 001A368C push ecx
    c.ecx = c.esp;  // 001A368D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A368F mov [esp+0x24], esp
    Push(c, 0x824818u);  // 001A3693 push 0x824818
    W8(c.esp + 0x38u, uint8_t(0x21u));  // 001A3698 mov byte ptr [esp+0x38], 0x21
    CallAt(c, 0x0011EB50, 0x001A36A2);  // 001A369D call 0x0011EB50
    Push(c, c.ecx);  // 001A36A2 push ecx
    c.eax = c.esp;  // 001A36A3 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A36A5 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A36A9 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A36AB mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A36B4);  // 001A36AF call 0x001A0EA0
    LoadSS(c, 0, R32(0x83EBA8u));  // 001A36B4 movss xmm0, dword ptr [0x0083EBA8]
    c.esp = c.esp + 0x18u;  // 001A36BC add esp, 0x18
    c.eax = c.esp;  // 001A36BF mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A36C1 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A36C5 push ecx
    W32(c.eax, 0x1u);  // 001A36C6 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 001A36CC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A36CE mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A36D2 movss [eax], xmm0
    c.edx = R32(0x922EA4u);  // 001A36D6 mov edx, [0x00922EA4]
    Push(c, c.edx);  // 001A36DC push edx
    Push(c, c.ecx);  // 001A36DD push ecx
    c.ecx = c.esp;  // 001A36DE mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A36E0 mov [esp+0x34], esp
    Push(c, 0x825FC8u);  // 001A36E4 push 0x825FC8
    CallAt(c, 0x0011EB50, 0x001A36EE);  // 001A36E9 call 0x0011EB50
    Push(c, c.ecx);  // 001A36EE push ecx
    c.ecx = c.esp;  // 001A36EF mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A36F1 mov [esp+0x24], esp
    Push(c, 0x81A91Cu);  // 001A36F5 push 0x81A91C
    W32(c.esp + 0x34u, 0x22u);  // 001A36FA mov dword ptr [esp+0x34], 0x22
    CallAt(c, 0x0011EB50, 0x001A3707);  // 001A3702 call 0x0011EB50
    Push(c, c.ecx);  // 001A3707 push ecx
    c.ecx = c.esp;  // 001A3708 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A370A mov [esp+0x24], esp
    Push(c, 0x81A91Cu);  // 001A370E push 0x81A91C
    W8(c.esp + 0x38u, uint8_t(0x23u));  // 001A3713 mov byte ptr [esp+0x38], 0x23
    CallAt(c, 0x0011EB50, 0x001A371D);  // 001A3718 call 0x0011EB50
    Push(c, c.ecx);  // 001A371D push ecx
    W32(c.esp + 0x40u, c.esp);  // 001A371E mov [esp+0x40], esp
    c.eax = c.esp;  // 001A3722 mov eax, esp
    W32(c.eax, c.esi);  // 001A3724 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A3726 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A372F);  // 001A372A call 0x001A0EA0
    LoadSS(c, 0, R32(0x83EB98u));  // 001A372F movss xmm0, dword ptr [0x0083EB98]
    c.esp = c.esp + 0x18u;  // 001A3737 add esp, 0x18
    c.eax = c.esp;  // 001A373A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A373C mov [esp+0x28], esp
    W32(c.eax, 0x96u);  // 001A3740 mov dword ptr [eax], 0x96
    c.eax = R32(0x922EA4u);  // 001A3746 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 001A374B push eax
    Push(c, c.ecx);  // 001A374C push ecx
    W32(c.esp + 0x30u, c.esp);  // 001A374D mov [esp+0x30], esp
    c.eax = c.esp;  // 001A3751 mov eax, esp
    Push(c, c.ecx);  // 001A3753 push ecx
    c.ecx = c.esp;  // 001A3754 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A3756 mov [esp+0x34], esp
    Push(c, 0x8367F4u);  // 001A375A push 0x8367F4
    W32(c.eax, c.xmm[0].u[0]);  // 001A375F movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x001A3768);  // 001A3763 call 0x0011EB50
    Push(c, c.ecx);  // 001A3768 push ecx
    c.ecx = c.esp;  // 001A3769 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A376B mov [esp+0x24], esp
    Push(c, 0x8367F4u);  // 001A376F push 0x8367F4
    W32(c.esp + 0x34u, 0x24u);  // 001A3774 mov dword ptr [esp+0x34], 0x24
    CallAt(c, 0x0011EB50, 0x001A3781);  // 001A377C call 0x0011EB50
    Push(c, c.ecx);  // 001A3781 push ecx
    c.ecx = c.esp;  // 001A3782 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3784 mov [esp+0x24], esp
    Push(c, 0x80D0D4u);  // 001A3788 push 0x80D0D4
    W8(c.esp + 0x38u, uint8_t(0x25u));  // 001A378D mov byte ptr [esp+0x38], 0x25
    CallAt(c, 0x0011EB50, 0x001A3797);  // 001A3792 call 0x0011EB50
    Push(c, c.ecx);  // 001A3797 push ecx
    c.eax = c.esp;  // 001A3798 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A379A mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A379E mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A37A0 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A37A9);  // 001A37A4 call 0x001A0EA0
    LoadSS(c, 0, R32(0x83EC24u));  // 001A37A9 movss xmm0, dword ptr [0x0083EC24]
    c.esp = c.esp + 0x18u;  // 001A37B1 add esp, 0x18
    c.eax = c.esp;  // 001A37B4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A37B6 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A37BA push ecx
    W32(c.eax, 0x8u);  // 001A37BB mov dword ptr [eax], 0x08
    c.eax = c.esp;  // 001A37C1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A37C3 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A37C7 movss [eax], xmm0
    c.ecx = R32(0x922EA4u);  // 001A37CB mov ecx, [0x00922EA4]
    Push(c, c.ecx);  // 001A37D1 push ecx
    Push(c, c.ecx);  // 001A37D2 push ecx
    c.ecx = c.esp;  // 001A37D3 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A37D5 mov [esp+0x34], esp
    Push(c, 0x825FD0u);  // 001A37D9 push 0x825FD0
    CallAt(c, 0x0011EB50, 0x001A37E3);  // 001A37DE call 0x0011EB50
    Push(c, c.ecx);  // 001A37E3 push ecx
    c.ecx = c.esp;  // 001A37E4 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A37E6 mov [esp+0x24], esp
    Push(c, 0x82B698u);  // 001A37EA push 0x82B698
    W32(c.esp + 0x34u, 0x26u);  // 001A37EF mov dword ptr [esp+0x34], 0x26
    CallAt(c, 0x0011EB50, 0x001A37FC);  // 001A37F7 call 0x0011EB50
    Push(c, c.ecx);  // 001A37FC push ecx
    c.ecx = c.esp;  // 001A37FD mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A37FF mov [esp+0x24], esp
    Push(c, 0x8247B0u);  // 001A3803 push 0x8247B0
    W8(c.esp + 0x38u, uint8_t(0x27u));  // 001A3808 mov byte ptr [esp+0x38], 0x27
    CallAt(c, 0x0011EB50, 0x001A3812);  // 001A380D call 0x0011EB50
    Push(c, c.ecx);  // 001A3812 push ecx
    c.eax = c.esp;  // 001A3813 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A3815 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A3819 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A381B mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A3824);  // 001A381F call 0x001A0EA0
    c.esp = c.esp + 0x18u;  // 001A3824 add esp, 0x18
    c.eax = c.esp;  // 001A3827 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A3829 mov [esp+0x28], esp
    W32(c.eax, 0x5u);  // 001A382D mov dword ptr [eax], 0x05
    Push(c, c.ecx);  // 001A3833 push ecx
    LoadSS(c, 0, R32(0x83EC44u));  // 001A3834 movss xmm0, dword ptr [0x0083EC44]
    c.eax = c.esp;  // 001A383C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A383E mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A3842 movss [eax], xmm0
    c.edx = R32(0x922EA4u);  // 001A3846 mov edx, [0x00922EA4]
    Push(c, c.edx);  // 001A384C push edx
    Push(c, c.ecx);  // 001A384D push ecx
    c.ecx = c.esp;  // 001A384E mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A3850 mov [esp+0x34], esp
    Push(c, 0x825FC8u);  // 001A3854 push 0x825FC8
    CallAt(c, 0x0011EB50, 0x001A385E);  // 001A3859 call 0x0011EB50
    Push(c, c.ecx);  // 001A385E push ecx
    c.ecx = c.esp;  // 001A385F mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3861 mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A3865 push 0x82B6A4
    W32(c.esp + 0x34u, 0x28u);  // 001A386A mov dword ptr [esp+0x34], 0x28
    CallAt(c, 0x0011EB50, 0x001A3877);  // 001A3872 call 0x0011EB50
    Push(c, c.ecx);  // 001A3877 push ecx
    c.ecx = c.esp;  // 001A3878 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A387A mov [esp+0x24], esp
    Push(c, 0x8247B8u);  // 001A387E push 0x8247B8
    W8(c.esp + 0x38u, uint8_t(0x29u));  // 001A3883 mov byte ptr [esp+0x38], 0x29
    CallAt(c, 0x0011EB50, 0x001A388D);  // 001A3888 call 0x0011EB50
    Push(c, c.ecx);  // 001A388D push ecx
    c.eax = c.esp;  // 001A388E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A3890 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A3894 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A3896 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A389F);  // 001A389A call 0x001A0EA0
    LoadSS(c, 0, R32(0x825F9Cu));  // 001A389F movss xmm0, dword ptr [0x00825F9C]
    c.esp = c.esp + 0x18u;  // 001A38A7 add esp, 0x18
    c.eax = c.esp;  // 001A38AA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A38AC mov [esp+0x28], esp
    W32(c.eax, 0x20u);  // 001A38B0 mov dword ptr [eax], 0x20
    c.eax = R32(0x922EA4u);  // 001A38B6 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 001A38BB push eax
    Push(c, c.ecx);  // 001A38BC push ecx
    W32(c.esp + 0x30u, c.esp);  // 001A38BD mov [esp+0x30], esp
    c.eax = c.esp;  // 001A38C1 mov eax, esp
    Push(c, c.ecx);  // 001A38C3 push ecx
    c.ecx = c.esp;  // 001A38C4 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A38C6 mov [esp+0x34], esp
    Push(c, 0x825FD8u);  // 001A38CA push 0x825FD8
    W32(c.eax, c.xmm[0].u[0]);  // 001A38CF movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x001A38D8);  // 001A38D3 call 0x0011EB50
    Push(c, c.ecx);  // 001A38D8 push ecx
    c.ecx = c.esp;  // 001A38D9 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A38DB mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A38DF push 0x82B6A4
    W32(c.esp + 0x34u, 0x2Au);  // 001A38E4 mov dword ptr [esp+0x34], 0x2A
    CallAt(c, 0x0011EB50, 0x001A38F1);  // 001A38EC call 0x0011EB50
    Push(c, c.ecx);  // 001A38F1 push ecx
    c.ecx = c.esp;  // 001A38F2 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A38F4 mov [esp+0x24], esp
    Push(c, 0x8247A8u);  // 001A38F8 push 0x8247A8
    W8(c.esp + 0x38u, uint8_t(0x2Bu));  // 001A38FD mov byte ptr [esp+0x38], 0x2B
    CallAt(c, 0x0011EB50, 0x001A3907);  // 001A3902 call 0x0011EB50
    Push(c, c.ecx);  // 001A3907 push ecx
    c.eax = c.esp;  // 001A3908 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A390A mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A390E mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A3910 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A3919);  // 001A3914 call 0x001A0EA0
    LoadSS(c, 0, R32(0x7F9780u));  // 001A3919 movss xmm0, dword ptr [0x007F9780]
    c.esp = c.esp + 0x18u;  // 001A3921 add esp, 0x18
    c.eax = c.esp;  // 001A3924 mov eax, esp
    W32(c.eax, 0x19u);  // 001A3926 mov dword ptr [eax], 0x19
    c.ecx = R32(0x922EA4u);  // 001A392C mov ecx, [0x00922EA4]
    W32(c.esp + 0x28u, c.esp);  // 001A3932 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A3936 push ecx
    Push(c, c.ecx);  // 001A3937 push ecx
    W32(c.esp + 0x30u, c.esp);  // 001A3938 mov [esp+0x30], esp
    c.eax = c.esp;  // 001A393C mov eax, esp
    Push(c, c.ecx);  // 001A393E push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001A393F movss [eax], xmm0
    c.ecx = c.esp;  // 001A3943 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A3945 mov [esp+0x34], esp
    Push(c, 0x825FD8u);  // 001A3949 push 0x825FD8
    CallAt(c, 0x0011EB50, 0x001A3953);  // 001A394E call 0x0011EB50
    Push(c, c.ecx);  // 001A3953 push ecx
    c.ecx = c.esp;  // 001A3954 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3956 mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A395A push 0x82B6A4
    W32(c.esp + 0x34u, 0x2Cu);  // 001A395F mov dword ptr [esp+0x34], 0x2C
    CallAt(c, 0x0011EB50, 0x001A396C);  // 001A3967 call 0x0011EB50
    Push(c, c.ecx);  // 001A396C push ecx
    c.ecx = c.esp;  // 001A396D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A396F mov [esp+0x24], esp
    Push(c, 0x824790u);  // 001A3973 push 0x824790
    W8(c.esp + 0x38u, uint8_t(0x2Du));  // 001A3978 mov byte ptr [esp+0x38], 0x2D
    CallAt(c, 0x0011EB50, 0x001A3982);  // 001A397D call 0x0011EB50
    Push(c, c.ecx);  // 001A3982 push ecx
    c.eax = c.esp;  // 001A3983 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A3985 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A3989 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A398B mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A3994);  // 001A398F call 0x001A0EA0
    LoadSS(c, 0, R32(0x83EC24u));  // 001A3994 movss xmm0, dword ptr [0x0083EC24]
    c.esp = c.esp + 0x18u;  // 001A399C add esp, 0x18
    c.eax = c.esp;  // 001A399F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A39A1 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A39A5 push ecx
    W32(c.eax, 0x7u);  // 001A39A6 mov dword ptr [eax], 0x07
    c.eax = c.esp;  // 001A39AC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A39AE mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A39B2 movss [eax], xmm0
    c.edx = R32(0x922EA4u);  // 001A39B6 mov edx, [0x00922EA4]
    Push(c, c.edx);  // 001A39BC push edx
    Push(c, c.ecx);  // 001A39BD push ecx
    c.ecx = c.esp;  // 001A39BE mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A39C0 mov [esp+0x34], esp
    Push(c, 0x825FD0u);  // 001A39C4 push 0x825FD0
    CallAt(c, 0x0011EB50, 0x001A39CE);  // 001A39C9 call 0x0011EB50
    Push(c, c.ecx);  // 001A39CE push ecx
    c.ecx = c.esp;  // 001A39CF mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A39D1 mov [esp+0x24], esp
    Push(c, 0x82B698u);  // 001A39D5 push 0x82B698
    W32(c.esp + 0x34u, 0x2Eu);  // 001A39DA mov dword ptr [esp+0x34], 0x2E
    CallAt(c, 0x0011EB50, 0x001A39E7);  // 001A39E2 call 0x0011EB50
    Push(c, c.ecx);  // 001A39E7 push ecx
    c.ecx = c.esp;  // 001A39E8 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A39EA mov [esp+0x24], esp
    Push(c, 0x8247D8u);  // 001A39EE push 0x8247D8
    W8(c.esp + 0x38u, uint8_t(0x2Fu));  // 001A39F3 mov byte ptr [esp+0x38], 0x2F
    CallAt(c, 0x0011EB50, 0x001A39FD);  // 001A39F8 call 0x0011EB50
    Push(c, c.ecx);  // 001A39FD push ecx
    c.eax = c.esp;  // 001A39FE mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A3A00 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A3A04 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A3A06 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A3A0F);  // 001A3A0A call 0x001A0EA0
    LoadSS(c, 0, R32(0x83EB24u));  // 001A3A0F movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x18u;  // 001A3A17 add esp, 0x18
    c.eax = c.esp;  // 001A3A1A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A3A1C mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A3A20 push ecx
    W32(c.eax, 0x6u);  // 001A3A21 mov dword ptr [eax], 0x06
    c.eax = c.esp;  // 001A3A27 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A3A29 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A3A2D movss [eax], xmm0
    c.eax = R32(0x922EA4u);  // 001A3A31 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 001A3A36 push eax
    Push(c, c.ecx);  // 001A3A37 push ecx
    c.ecx = c.esp;  // 001A3A38 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A3A3A mov [esp+0x34], esp
    Push(c, 0x825FC8u);  // 001A3A3E push 0x825FC8
    CallAt(c, 0x0011EB50, 0x001A3A48);  // 001A3A43 call 0x0011EB50
    Push(c, c.ecx);  // 001A3A48 push ecx
    c.ecx = c.esp;  // 001A3A49 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3A4B mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A3A4F push 0x82B6A4
    W32(c.esp + 0x34u, 0x30u);  // 001A3A54 mov dword ptr [esp+0x34], 0x30
    CallAt(c, 0x0011EB50, 0x001A3A61);  // 001A3A5C call 0x0011EB50
    Push(c, c.ecx);  // 001A3A61 push ecx
    c.ecx = c.esp;  // 001A3A62 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3A64 mov [esp+0x24], esp
    Push(c, 0x8247A0u);  // 001A3A68 push 0x8247A0
    W8(c.esp + 0x38u, uint8_t(0x31u));  // 001A3A6D mov byte ptr [esp+0x38], 0x31
    CallAt(c, 0x0011EB50, 0x001A3A77);  // 001A3A72 call 0x0011EB50
    Push(c, c.ecx);  // 001A3A77 push ecx
    c.eax = c.esp;  // 001A3A78 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A3A7A mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A3A7E mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A3A80 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A3A89);  // 001A3A84 call 0x001A0EA0
    LoadSS(c, 0, R32(0x825F9Cu));  // 001A3A89 movss xmm0, dword ptr [0x00825F9C]
    c.esp = c.esp + 0x18u;  // 001A3A91 add esp, 0x18
    c.eax = c.esp;  // 001A3A94 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A3A96 mov [esp+0x28], esp
    W32(c.eax, 0x1Eu);  // 001A3A9A mov dword ptr [eax], 0x1E
    c.ecx = R32(0x922EA4u);  // 001A3AA0 mov ecx, [0x00922EA4]
    Push(c, c.ecx);  // 001A3AA6 push ecx
    Push(c, c.ecx);  // 001A3AA7 push ecx
    W32(c.esp + 0x30u, c.esp);  // 001A3AA8 mov [esp+0x30], esp
    c.eax = c.esp;  // 001A3AAC mov eax, esp
    Push(c, c.ecx);  // 001A3AAE push ecx
    c.ecx = c.esp;  // 001A3AAF mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A3AB1 mov [esp+0x34], esp
    Push(c, 0x825FD8u);  // 001A3AB5 push 0x825FD8
    W32(c.eax, c.xmm[0].u[0]);  // 001A3ABA movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x001A3AC3);  // 001A3ABE call 0x0011EB50
    Push(c, c.ecx);  // 001A3AC3 push ecx
    c.ecx = c.esp;  // 001A3AC4 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3AC6 mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A3ACA push 0x82B6A4
    W32(c.esp + 0x34u, 0x32u);  // 001A3ACF mov dword ptr [esp+0x34], 0x32
    CallAt(c, 0x0011EB50, 0x001A3ADC);  // 001A3AD7 call 0x0011EB50
    Push(c, c.ecx);  // 001A3ADC push ecx
    c.ecx = c.esp;  // 001A3ADD mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3ADF mov [esp+0x24], esp
    Push(c, 0x8247CCu);  // 001A3AE3 push 0x8247CC
    W8(c.esp + 0x38u, uint8_t(0x33u));  // 001A3AE8 mov byte ptr [esp+0x38], 0x33
    CallAt(c, 0x0011EB50, 0x001A3AF2);  // 001A3AED call 0x0011EB50
    Push(c, c.ecx);  // 001A3AF2 push ecx
    c.eax = c.esp;  // 001A3AF3 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A3AF5 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A3AF9 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A3AFB mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A3B04);  // 001A3AFF call 0x001A0EA0
    LoadSS(c, 0, R32(0x83ED78u));  // 001A3B04 movss xmm0, dword ptr [0x0083ED78]
    c.esp = c.esp + 0x18u;  // 001A3B0C add esp, 0x18
    c.eax = c.esp;  // 001A3B0F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A3B11 mov [esp+0x28], esp
    W32(c.eax, 0x14u);  // 001A3B15 mov dword ptr [eax], 0x14
    c.edx = R32(0x922EA4u);  // 001A3B1B mov edx, [0x00922EA4]
    Push(c, c.edx);  // 001A3B21 push edx
    Push(c, c.ecx);  // 001A3B22 push ecx
    W32(c.esp + 0x30u, c.esp);  // 001A3B23 mov [esp+0x30], esp
    c.eax = c.esp;  // 001A3B27 mov eax, esp
    Push(c, c.ecx);  // 001A3B29 push ecx
    c.ecx = c.esp;  // 001A3B2A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A3B2C mov [esp+0x34], esp
    Push(c, 0x825FD8u);  // 001A3B30 push 0x825FD8
    W32(c.eax, c.xmm[0].u[0]);  // 001A3B35 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x001A3B3E);  // 001A3B39 call 0x0011EB50
    Push(c, c.ecx);  // 001A3B3E push ecx
    c.ecx = c.esp;  // 001A3B3F mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3B41 mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A3B45 push 0x82B6A4
    W32(c.esp + 0x34u, 0x34u);  // 001A3B4A mov dword ptr [esp+0x34], 0x34
    CallAt(c, 0x0011EB50, 0x001A3B57);  // 001A3B52 call 0x0011EB50
    Push(c, c.ecx);  // 001A3B57 push ecx
    c.ecx = c.esp;  // 001A3B58 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3B5A mov [esp+0x24], esp
    Push(c, 0x8247C0u);  // 001A3B5E push 0x8247C0
    W8(c.esp + 0x38u, uint8_t(0x35u));  // 001A3B63 mov byte ptr [esp+0x38], 0x35
    CallAt(c, 0x0011EB50, 0x001A3B6D);  // 001A3B68 call 0x0011EB50
    Push(c, c.ecx);  // 001A3B6D push ecx
    W32(c.esp + 0x40u, c.esp);  // 001A3B6E mov [esp+0x40], esp
    c.eax = c.esp;  // 001A3B72 mov eax, esp
    W32(c.eax, c.esi);  // 001A3B74 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A3B76 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A3B7F);  // 001A3B7A call 0x001A0EA0
    LoadSS(c, 0, R32(0x7C6490u));  // 001A3B7F movss xmm0, dword ptr [0x007C6490]
    c.esp = c.esp + 0x18u;  // 001A3B87 add esp, 0x18
    c.eax = c.esp;  // 001A3B8A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A3B8C mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A3B90 push ecx
    W32(c.eax, 0x8u);  // 001A3B91 mov dword ptr [eax], 0x08
    c.eax = c.esp;  // 001A3B97 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A3B99 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A3B9D movss [eax], xmm0
    c.eax = R32(0x922EA4u);  // 001A3BA1 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 001A3BA6 push eax
    Push(c, c.ecx);  // 001A3BA7 push ecx
    c.ecx = c.esp;  // 001A3BA8 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A3BAA mov [esp+0x34], esp
    Push(c, 0x825FD0u);  // 001A3BAE push 0x825FD0
    CallAt(c, 0x0011EB50, 0x001A3BB8);  // 001A3BB3 call 0x0011EB50
    Push(c, c.ecx);  // 001A3BB8 push ecx
    c.ecx = c.esp;  // 001A3BB9 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3BBB mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A3BBF push 0x82B6A4
    W32(c.esp + 0x34u, 0x36u);  // 001A3BC4 mov dword ptr [esp+0x34], 0x36
    CallAt(c, 0x0011EB50, 0x001A3BD1);  // 001A3BCC call 0x0011EB50
    Push(c, c.ecx);  // 001A3BD1 push ecx
    c.ecx = c.esp;  // 001A3BD2 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3BD4 mov [esp+0x24], esp
    Push(c, 0x825F8Cu);  // 001A3BD8 push 0x825F8C
    W8(c.esp + 0x38u, uint8_t(0x37u));  // 001A3BDD mov byte ptr [esp+0x38], 0x37
    CallAt(c, 0x0011EB50, 0x001A3BE7);  // 001A3BE2 call 0x0011EB50
    Push(c, c.ecx);  // 001A3BE7 push ecx
    c.eax = c.esp;  // 001A3BE8 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A3BEA mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A3BEE mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A3BF0 mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A3BF9);  // 001A3BF4 call 0x001A0EA0
    LoadSS(c, 0, R32(0x7C6490u));  // 001A3BF9 movss xmm0, dword ptr [0x007C6490]
    c.esp = c.esp + 0x18u;  // 001A3C01 add esp, 0x18
    c.eax = c.esp;  // 001A3C04 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001A3C06 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001A3C0A push ecx
    W32(c.eax, 0x8u);  // 001A3C0B mov dword ptr [eax], 0x08
    c.eax = c.esp;  // 001A3C11 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001A3C13 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001A3C17 movss [eax], xmm0
    c.ecx = R32(0x922EA4u);  // 001A3C1B mov ecx, [0x00922EA4]
    Push(c, c.ecx);  // 001A3C21 push ecx
    Push(c, c.ecx);  // 001A3C22 push ecx
    c.ecx = c.esp;  // 001A3C23 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001A3C25 mov [esp+0x34], esp
    Push(c, 0x825FD0u);  // 001A3C29 push 0x825FD0
    CallAt(c, 0x0011EB50, 0x001A3C33);  // 001A3C2E call 0x0011EB50
    Push(c, c.ecx);  // 001A3C33 push ecx
    c.ecx = c.esp;  // 001A3C34 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3C36 mov [esp+0x24], esp
    Push(c, 0x82B6A4u);  // 001A3C3A push 0x82B6A4
    W32(c.esp + 0x34u, 0x38u);  // 001A3C3F mov dword ptr [esp+0x34], 0x38
    CallAt(c, 0x0011EB50, 0x001A3C4C);  // 001A3C47 call 0x0011EB50
    Push(c, c.ecx);  // 001A3C4C push ecx
    c.ecx = c.esp;  // 001A3C4D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001A3C4F mov [esp+0x24], esp
    Push(c, 0x825F78u);  // 001A3C53 push 0x825F78
    W8(c.esp + 0x38u, uint8_t(0x39u));  // 001A3C58 mov byte ptr [esp+0x38], 0x39
    CallAt(c, 0x0011EB50, 0x001A3C62);  // 001A3C5D call 0x0011EB50
    Push(c, c.ecx);  // 001A3C62 push ecx
    c.eax = c.esp;  // 001A3C63 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001A3C65 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001A3C69 mov [eax], esi
    W32(c.esp + 0x38u, c.edi);  // 001A3C6B mov [esp+0x38], edi
    CallAt(c, 0x001A0EA0, 0x001A3C74);  // 001A3C6F call 0x001A0EA0
    c.ecx = R32(c.esp + 0x30u);  // 001A3C74 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 001A3C78 add esp, 0x1C
    c.edi = Pop(c);  // 001A3C7B pop edi
    W32(c.fs_base, c.ecx);  // 001A3C7C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001A3C83 pop esi
    c.esp = c.esp + 0x18u;  // 001A3C84 add esp, 0x18
    return Ret(c);  // 001A3C87 ret
}

// BroScr_HandleNoteTracks (001ADA20): (an actor, a notify name, a function for the unknown ones, its argument) script thread: each note of the running anim carried out: steps and falls by the ground's kind, pose, movement, alertness, gun hand, gravity, clip, melee side, helmet, until 'end'
void BroScr_HandleNoteTracks(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001ADA20 push 0xFFFFFFFF
    Push(c, 0x370A3Eu);  // 001ADA22 push 0x370A3E
    c.eax = R32(c.fs_base);  // 001ADA27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001ADA2D push eax
    W32(c.fs_base, c.esp);  // 001ADA2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xF4u;  // 001ADA35 sub esp, 0xF4
    Push(c, c.ebx);  // 001ADA3B push ebx
    Push(c, c.ebp);  // 001ADA3C push ebp
    Push(c, c.esi);  // 001ADA3D push esi
    Push(c, c.edi);  // 001ADA3E push edi
    W32(c.esp + 0x14u, 0x0u);  // 001ADA3F mov dword ptr [esp+0x14], 0x00
    Push(c, 0x0u);  // 001ADA47 push 0x00
    c.ecx = c.esp + 0x20u;  // 001ADA49 lea ecx, [esp+0x20]
    W32(c.esp + 0x110u, 0x1u);  // 001ADA4D mov dword ptr [esp+0x110], 0x01
    CallAt(c, 0x0011D5D0, 0x001ADA5D);  // 001ADA58 call 0x0011D5D0
    c.ebp = R32(c.esp + 0x120u);  // 001ADA5D mov ebp, [esp+0x120]
    c.edi = R32(c.esp + 0x11Cu);  // 001ADA64 mov edi, [esp+0x11C]
    W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001ADA6B mov byte ptr [esp+0x10C], 0x02
    goto loc_001ADA80;  // 001ADA73 jmp 0x001ADA80
loc_001ADA80:
    Push(c, 0x7F9E88u);  // 001ADA80 push 0x7F9E88
    c.ecx = c.esp + 0x20u;  // 001ADA85 lea ecx, [esp+0x20]
    CallAt(c, 0x0011DD20, 0x001ADA8E);  // 001ADA89 call 0x0011DD20
    c.eax = c.esp + 0x1Cu;  // 001ADA8E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 001ADA92 push eax
    Push(c, c.edi);  // 001ADA93 push edi
    Push(c, c.ecx);  // 001ADA94 push ecx
    c.ecx = R32(c.esp + 0x124u);  // 001ADA95 mov ecx, [esp+0x124]
    c.eax = c.esp;  // 001ADA9C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001ADA9E mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 001ADAA2 mov [eax], ecx
    CallAt(c, 0x004B14F0, 0x001ADAA9);  // 001ADAA4 call 0x004B14F0
    c.edx = c.esp + 0x28u;  // 001ADAA9 lea edx, [esp+0x28]
    Push(c, c.edx);  // 001ADAAD push edx
    c.eax = c.esp + 0xC4u;  // 001ADAAE lea eax, [esp+0xC4]
    Push(c, c.eax);  // 001ADAB5 push eax
    CallAt(c, 0x0011D8B0, 0x001ADABB);  // 001ADAB6 call 0x0011D8B0
    c.esi = R32(c.eax);  // 001ADABB mov esi, [eax]
    c.esp = c.esp + 0x14u;  // 001ADABD add esp, 0x14
    if (c.esi == 0x199A4u) goto loc_001AEA14;  // 001ADAC6 jz 0x001AEA14
    if (c.esi == 0x9AA82FEEu) goto loc_001AEA14;  // 001ADAD2 jz 0x001AEA14
    if (c.esi == 0xCC5542ADu) goto loc_001AEA14;  // 001ADADE jz 0x001AEA14
    if (c.esi == 0x19785FFBu) goto loc_001AE8CC;  // 001ADAEA jz 0x001AE8CC
    if (c.esi == 0x385CD0u) goto loc_001AE8CC;  // 001ADAF6 jz 0x001AE8CC
    if (c.esi != 0xE0042600u) goto loc_001ADC4A;  // 001ADB02 jnz 0x001ADC4A
    c.ecx = R32(c.esp + 0x118u);  // 001ADB08 mov ecx, [esp+0x118]
    Push(c, c.ecx);  // 001ADB0F push ecx
    CallAt(c, R32(0x92221Cu), 0x001ADB16);  // 001ADB10 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 001ADB16 add esp, 0x04
    if (c.eax == 0) goto loc_001ADB43;  // 001ADB1B jz 0x001ADB43
    c.edx = c.esp + 0x6Cu;  // 001ADB1D lea edx, [esp+0x6C]
    Push(c, c.edx);  // 001ADB21 push edx
    c.ecx = c.esp + 0x11Cu;  // 001ADB22 lea ecx, [esp+0x11C]
    CallAt(c, 0x0011F7B0, 0x001ADB2E);  // 001ADB29 call 0x0011F7B0
    c.edx = R32(c.esp + 0x14u);  // 001ADB2E mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 001ADB32 mov ecx, [eax]
    c.edx = c.edx | 0x4u;  // 001ADB34 or edx, 0x04
    ua = c.ecx;
    W32(c.esp + 0x14u, c.edx);  // 001ADB39 mov [esp+0x14], edx
    if (ua == 0) goto loc_001ADB43;  // 001ADB3D jz 0x001ADB43
    SetLow8(c.ebx, 0x1u);  // 001ADB3F mov bl, 0x01
    goto loc_001ADB45;  // 001ADB41 jmp 0x001ADB45
loc_001ADB43:
    SetLow8(c.ebx, 0u);  // 001ADB43 xor bl, bl
loc_001ADB45:
    if ((uint32_t(R8(c.esp + 0x14u)) & 0x4u) != 0) {  // 001ADB4A jz 0x001ADB60
        c.eax = R32(c.esp + 0x14u);  // 001ADB4C mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFBu;  // 001ADB50 and eax, 0xFFFFFFFB
        c.ecx = c.esp + 0x6Cu;  // 001ADB53 lea ecx, [esp+0x6C]
        W32(c.esp + 0x14u, c.eax);  // 001ADB57 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x001ADB60);  // 001ADB5B call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 001ADB62 jz 0x001ADC02
        Push(c, 0x8263A8u);  // 001ADB68 push 0x8263A8
        c.ecx = c.esp + 0x4Cu;  // 001ADB6D lea ecx, [esp+0x4C]
        CallAt(c, 0x0011EB50, 0x001ADB76);  // 001ADB71 call 0x0011EB50
        c.eax = c.esp + 0x7Cu;  // 001ADB76 lea eax, [esp+0x7C]
        Push(c, c.eax);  // 001ADB7A push eax
        c.ecx = c.esp + 0x11Cu;  // 001ADB7B lea ecx, [esp+0x11C]
        W8(c.esp + 0x110u, uint8_t(0x5u));  // 001ADB82 mov byte ptr [esp+0x110], 0x05
        CallAt(c, 0x0011F7B0, 0x001ADB8F);  // 001ADB8A call 0x0011F7B0
        Push(c, c.eax);  // 001ADB8F push eax
        c.ecx = c.esp + 0x4Cu;  // 001ADB90 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 001ADB94 push ecx
        c.edx = c.esp + 0x80u;  // 001ADB95 lea edx, [esp+0x80]
        Push(c, c.edx);  // 001ADB9C push edx
        W8(c.esp + 0x118u, uint8_t(0x6u));  // 001ADB9D mov byte ptr [esp+0x118], 0x06
        CallAt(c, 0x0011E340, 0x001ADBAA);  // 001ADBA5 call 0x0011E340
        Push(c, 0x0u);  // 001ADBAA push 0x00
        Push(c, 0x0u);  // 001ADBAC push 0x00
        Push(c, 0x0u);  // 001ADBAE push 0x00
        Push(c, c.eax);  // 001ADBB0 push eax
        c.eax = R32(c.esp + 0x134u);  // 001ADBB1 mov eax, [esp+0x134]
        Push(c, c.eax);  // 001ADBB8 push eax
        W8(c.esp + 0x12Cu, uint8_t(0x7u));  // 001ADBB9 mov byte ptr [esp+0x12C], 0x07
        CallAt(c, R32(0x9221DCu), 0x001ADBC7);  // 001ADBC1 call [0x009221DC]
        c.esp = c.esp + 0x20u;  // 001ADBC7 add esp, 0x20
        c.ecx = c.esp + 0x78u;  // 001ADBCA lea ecx, [esp+0x78]
        W8(c.esp + 0x10Cu, uint8_t(0x6u));  // 001ADBCE mov byte ptr [esp+0x10C], 0x06
        CallAt(c, 0x0011D640, 0x001ADBDB);  // 001ADBD6 call 0x0011D640
        c.ecx = c.esp + 0x7Cu;  // 001ADBDB lea ecx, [esp+0x7C]
        W8(c.esp + 0x10Cu, uint8_t(0x5u));  // 001ADBDF mov byte ptr [esp+0x10C], 0x05
        CallAt(c, 0x0011D640, 0x001ADBEC);  // 001ADBE7 call 0x0011D640
        c.ecx = c.esp + 0x48u;  // 001ADBEC lea ecx, [esp+0x48]
        W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001ADBF0 mov byte ptr [esp+0x10C], 0x02
        CallAt(c, 0x0011D640, 0x001ADBFD);  // 001ADBF8 call 0x0011D640
        goto loc_001ADA80;  // 001ADBFD jmp 0x001ADA80
    }
    Push(c, 0x826394u);  // 001ADC02 push 0x826394
    c.ecx = c.esp + 0x60u;  // 001ADC07 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x001ADC10);  // 001ADC0B call 0x0011EB50
    c.edx = R32(c.esp + 0x118u);  // 001ADC10 mov edx, [esp+0x118]
    Push(c, 0x0u);  // 001ADC17 push 0x00
    Push(c, 0x0u);  // 001ADC19 push 0x00
    Push(c, 0x0u);  // 001ADC1B push 0x00
    c.ecx = c.esp + 0x68u;  // 001ADC1D lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 001ADC21 push ecx
    Push(c, c.edx);  // 001ADC22 push edx
    W8(c.esp + 0x120u, uint8_t(0x8u));  // 001ADC23 mov byte ptr [esp+0x120], 0x08
    CallAt(c, R32(0x9221DCu), 0x001ADC31);  // 001ADC2B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 001ADC31 add esp, 0x14
    c.ecx = c.esp + 0x5Cu;  // 001ADC34 lea ecx, [esp+0x5C]
    W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001ADC38 mov byte ptr [esp+0x10C], 0x02
    CallAt(c, 0x0011D640, 0x001ADC45);  // 001ADC40 call 0x0011D640
    goto loc_001ADA80;  // 001ADC45 jmp 0x001ADA80
loc_001ADC4A:
    if (c.esi == 0x162775E2u) {  // 001ADC50 jnz 0x001ADC75
        Push(c, c.ecx);  // 001ADC52 push ecx
        c.ecx = R32(c.esp + 0x11Cu);  // 001ADC53 mov ecx, [esp+0x11C]
        c.eax = c.esp;  // 001ADC5A mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001ADC5C mov [esp+0x14], esp
        W32(c.eax, c.ecx);  // 001ADC60 mov [eax], ecx
        CallAt(c, 0x001957E0, 0x001ADC67);  // 001ADC62 call 0x001957E0
        c.esp = c.esp + 0x4u;  // 001ADC67 add esp, 0x04
        W32(c.eax, 0x0u);  // 001ADC6A mov dword ptr [eax], 0x00
        goto loc_001ADA80;  // 001ADC70 jmp 0x001ADA80
    }
    c.edx = c.esp + 0x9Cu;  // 001ADC75 lea edx, [esp+0x9C]
    Push(c, 0x826388u);  // 001ADC7C push 0x826388
    Push(c, c.edx);  // 001ADC81 push edx
    CallAt(c, 0x0011D890, 0x001ADC87);  // 001ADC82 call 0x0011D890
    c.ecx = R32(c.eax);  // 001ADC87 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001ADC89 add esp, 0x08
    if (c.esi == c.ecx) {  // 001ADC8E jnz 0x001ADCC7
        Push(c, c.ecx);  // 001ADC90 push ecx
        c.ecx = R32(c.esp + 0x11Cu);  // 001ADC91 mov ecx, [esp+0x11C]
        c.eax = c.esp;  // 001ADC98 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001ADC9A mov [esp+0x14], esp
        W32(c.eax, c.ecx);  // 001ADC9E mov [eax], ecx
        CallAt(c, 0x001A2CD0, 0x001ADCA5);  // 001ADCA0 call 0x001A2CD0
        c.edx = R32(c.esp + 0x11Cu);  // 001ADCA5 mov edx, [esp+0x11C]
        c.eax = c.esp;  // 001ADCAC mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001ADCAE mov [esp+0x14], esp
        W32(c.eax, c.edx);  // 001ADCB2 mov [eax], edx
        CallAt(c, 0x001957E0, 0x001ADCB9);  // 001ADCB4 call 0x001957E0
        c.esp = c.esp + 0x4u;  // 001ADCB9 add esp, 0x04
        W32(c.eax, 0x0u);  // 001ADCBC mov dword ptr [eax], 0x00
        goto loc_001ADA80;  // 001ADCC2 jmp 0x001ADA80
    }
    c.eax = c.esp + 0xF4u;  // 001ADCC7 lea eax, [esp+0xF4]
    Push(c, 0x826374u);  // 001ADCCE push 0x826374
    Push(c, c.eax);  // 001ADCD3 push eax
    CallAt(c, 0x0011D890, 0x001ADCD9);  // 001ADCD4 call 0x0011D890
    c.ecx = R32(c.eax);  // 001ADCD9 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001ADCDB add esp, 0x08
    if (c.esi == c.ecx) {  // 001ADCE0 jnz 0x001ADD9E
        c.ecx = R32(c.esp + 0x118u);  // 001ADCE6 mov ecx, [esp+0x118]
        Push(c, c.ecx);  // 001ADCED push ecx
        CallAt(c, R32(0x922DC0u), 0x001ADCF4);  // 001ADCEE call [0x00922DC0]
        c.esp = c.esp + 0x4u;  // 001ADCF4 add esp, 0x04
        if (c.eax == 0x738B1A5u) {  // 001ADCFC jnz 0x001ADD83
            Push(c, 0x83ADDCu);  // 001ADD02 push 0x83ADDC
            c.ecx = c.esp + 0x54u;  // 001ADD07 lea ecx, [esp+0x54]
            CallAt(c, 0x0011EB50, 0x001ADD10);  // 001ADD0B call 0x0011EB50
            c.eax = R32(c.esp + 0x118u);  // 001ADD10 mov eax, [esp+0x118]
            Push(c, 0x0u);  // 001ADD17 push 0x00
            Push(c, 0x0u);  // 001ADD19 push 0x00
            c.edx = c.esp + 0x58u;  // 001ADD1B lea edx, [esp+0x58]
            Push(c, c.edx);  // 001ADD1F push edx
            Push(c, c.eax);  // 001ADD20 push eax
            W8(c.esp + 0x11Cu, uint8_t(0x9u));  // 001ADD21 mov byte ptr [esp+0x11C], 0x09
            CallAt(c, R32(0x922740u), 0x001ADD2F);  // 001ADD29 call [0x00922740]
            c.esp = c.esp + 0x10u;  // 001ADD2F add esp, 0x10
            c.ecx = c.esp + 0x50u;  // 001ADD32 lea ecx, [esp+0x50]
            W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001ADD36 mov byte ptr [esp+0x10C], 0x02
            CallAt(c, 0x0011D640, 0x001ADD43);  // 001ADD3E call 0x0011D640
            c.ecx = R32(c.esp + 0x118u);  // 001ADD43 mov ecx, [esp+0x118]
            Push(c, 0x3F800000u);  // 001ADD4A push 0x3F800000
            Push(c, c.ecx);  // 001ADD4F push ecx
            CallAt(c, R32(0x9226B4u), 0x001ADD56);  // 001ADD50 call [0x009226B4]
            c.edx = R32(0x8CF1C8u);  // 001ADD56 mov edx, [0x008CF1C8]
            c.eax = R32(0x8CF1D4u);  // 001ADD5C mov eax, [0x008CF1D4]
            c.ecx = R32(c.esp + 0x120u);  // 001ADD61 mov ecx, [esp+0x120]
            Push(c, 0x3F800000u);  // 001ADD68 push 0x3F800000
            Push(c, 0x3DCCCCCDu);  // 001ADD6D push 0x3DCCCCCD
            Push(c, 0x3F800000u);  // 001ADD72 push 0x3F800000
            Push(c, c.edx);  // 001ADD77 push edx
            Push(c, c.eax);  // 001ADD78 push eax
            Push(c, c.ecx);  // 001ADD79 push ecx
            CallAt(c, R32(0x9226BCu), 0x001ADD80);  // 001ADD7A call [0x009226BC]
            c.esp = c.esp + 0x20u;  // 001ADD80 add esp, 0x20
        }
        c.edx = R32(c.esp + 0x118u);  // 001ADD83 mov edx, [esp+0x118]
        Push(c, 0x70B89A4u);  // 001ADD8A push 0x70B89A4
        Push(c, c.edx);  // 001ADD8F push edx
        CallAt(c, R32(0x922DC4u), 0x001ADD96);  // 001ADD90 call [0x00922DC4]
        c.esp = c.esp + 0x8u;  // 001ADD96 add esp, 0x08
        goto loc_001ADA80;  // 001ADD99 jmp 0x001ADA80
    }
    c.eax = c.esp + 0xA4u;  // 001ADD9E lea eax, [esp+0xA4]
    Push(c, 0x826360u);  // 001ADDA5 push 0x826360
    Push(c, c.eax);  // 001ADDAA push eax
    CallAt(c, 0x0011D890, 0x001ADDB0);  // 001ADDAB call 0x0011D890
    c.ecx = R32(c.eax);  // 001ADDB0 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001ADDB2 add esp, 0x08
    if (c.esi == c.ecx) {  // 001ADDB7 jnz 0x001ADE75
        c.ecx = R32(c.esp + 0x118u);  // 001ADDBD mov ecx, [esp+0x118]
        Push(c, c.ecx);  // 001ADDC4 push ecx
        CallAt(c, R32(0x922DC0u), 0x001ADDCB);  // 001ADDC5 call [0x00922DC0]
        c.esp = c.esp + 0x4u;  // 001ADDCB add esp, 0x04
        if (c.eax == 0x738B1A5u) {  // 001ADDD3 jnz 0x001ADE5A
            Push(c, 0x83ADDCu);  // 001ADDD9 push 0x83ADDC
            c.ecx = c.esp + 0x34u;  // 001ADDDE lea ecx, [esp+0x34]
            CallAt(c, 0x0011EB50, 0x001ADDE7);  // 001ADDE2 call 0x0011EB50
            c.eax = R32(c.esp + 0x118u);  // 001ADDE7 mov eax, [esp+0x118]
            Push(c, 0x0u);  // 001ADDEE push 0x00
            Push(c, 0x0u);  // 001ADDF0 push 0x00
            c.edx = c.esp + 0x38u;  // 001ADDF2 lea edx, [esp+0x38]
            Push(c, c.edx);  // 001ADDF6 push edx
            Push(c, c.eax);  // 001ADDF7 push eax
            W8(c.esp + 0x11Cu, uint8_t(0xAu));  // 001ADDF8 mov byte ptr [esp+0x11C], 0x0A
            CallAt(c, R32(0x922740u), 0x001ADE06);  // 001ADE00 call [0x00922740]
            c.esp = c.esp + 0x10u;  // 001ADE06 add esp, 0x10
            c.ecx = c.esp + 0x30u;  // 001ADE09 lea ecx, [esp+0x30]
            W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001ADE0D mov byte ptr [esp+0x10C], 0x02
            CallAt(c, 0x0011D640, 0x001ADE1A);  // 001ADE15 call 0x0011D640
            c.ecx = R32(c.esp + 0x118u);  // 001ADE1A mov ecx, [esp+0x118]
            Push(c, 0x3F800000u);  // 001ADE21 push 0x3F800000
            Push(c, c.ecx);  // 001ADE26 push ecx
            CallAt(c, R32(0x9226B4u), 0x001ADE2D);  // 001ADE27 call [0x009226B4]
            c.edx = R32(0x8CF1C8u);  // 001ADE2D mov edx, [0x008CF1C8]
            c.eax = R32(0x8CF1D4u);  // 001ADE33 mov eax, [0x008CF1D4]
            c.ecx = R32(c.esp + 0x120u);  // 001ADE38 mov ecx, [esp+0x120]
            Push(c, 0x3F800000u);  // 001ADE3F push 0x3F800000
            Push(c, 0x3DCCCCCDu);  // 001ADE44 push 0x3DCCCCCD
            Push(c, 0x3F800000u);  // 001ADE49 push 0x3F800000
            Push(c, c.edx);  // 001ADE4E push edx
            Push(c, c.eax);  // 001ADE4F push eax
            Push(c, c.ecx);  // 001ADE50 push ecx
            CallAt(c, R32(0x9226BCu), 0x001ADE57);  // 001ADE51 call [0x009226BC]
            c.esp = c.esp + 0x20u;  // 001ADE57 add esp, 0x20
        }
        c.edx = R32(c.esp + 0x118u);  // 001ADE5A mov edx, [esp+0x118]
        Push(c, 0xC1165808u);  // 001ADE61 push 0xC1165808
        Push(c, c.edx);  // 001ADE66 push edx
        CallAt(c, R32(0x922DC4u), 0x001ADE6D);  // 001ADE67 call [0x00922DC4]
        c.esp = c.esp + 0x8u;  // 001ADE6D add esp, 0x08
        goto loc_001ADA80;  // 001ADE70 jmp 0x001ADA80
    }
    c.eax = c.esp + 0xD4u;  // 001ADE75 lea eax, [esp+0xD4]
    Push(c, 0x82634Cu);  // 001ADE7C push 0x82634C
    Push(c, c.eax);  // 001ADE81 push eax
    CallAt(c, 0x0011D890, 0x001ADE87);  // 001ADE82 call 0x0011D890
    c.ecx = R32(c.eax);  // 001ADE87 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001ADE89 add esp, 0x08
    if (c.esi == c.ecx) {  // 001ADE8E jnz 0x001ADEF0
        c.ecx = R32(0x8CF144u);  // 001ADE90 mov ecx, [0x008CF144]
        c.edx = R32(0x8CF138u);  // 001ADE96 mov edx, [0x008CF138]
        c.eax = R32(0x8CF12Cu);  // 001ADE9C mov eax, [0x008CF12C]
        Push(c, c.ecx);  // 001ADEA1 push ecx
        c.ecx = R32(c.esp + 0x11Cu);  // 001ADEA2 mov ecx, [esp+0x11C]
        Push(c, c.edx);  // 001ADEA9 push edx
        Push(c, c.eax);  // 001ADEAA push eax
        Push(c, 0x42340000u);  // 001ADEAB push 0x42340000
        Push(c, 0xC2340000u);  // 001ADEB0 push 0xC2340000
        Push(c, c.ecx);  // 001ADEB5 push ecx
        CallAt(c, R32(0x9226B8u), 0x001ADEBC);  // 001ADEB6 call [0x009226B8]
        c.edx = R32(c.esp + 0x130u);  // 001ADEBC mov edx, [esp+0x130]
        Push(c, 0x3F800000u);  // 001ADEC3 push 0x3F800000
        Push(c, c.edx);  // 001ADEC8 push edx
        CallAt(c, R32(0x9226B0u), 0x001ADECF);  // 001ADEC9 call [0x009226B0]
        c.esp = c.esp + 0x20u;  // 001ADECF add esp, 0x20
        c.eax = c.esp + 0x10u;  // 001ADED2 lea eax, [esp+0x10]
        Push(c, c.eax);  // 001ADED6 push eax
        c.ecx = c.esp + 0x11Cu;  // 001ADED7 lea ecx, [esp+0x11C]
        W32(c.esp + 0x14u, 0x738B1A5u);  // 001ADEDE mov dword ptr [esp+0x14], 0x738B1A5
        CallAt(c, 0x0011F820, 0x001ADEEB);  // 001ADEE6 call 0x0011F820
        goto loc_001ADA80;  // 001ADEEB jmp 0x001ADA80
    }
    c.ecx = c.esp + 0xACu;  // 001ADEF0 lea ecx, [esp+0xAC]
    Push(c, 0x826338u);  // 001ADEF7 push 0x826338
    Push(c, c.ecx);  // 001ADEFC push ecx
    CallAt(c, 0x0011D890, 0x001ADF02);  // 001ADEFD call 0x0011D890
    c.ecx = R32(c.eax);  // 001ADF02 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001ADF04 add esp, 0x08
    if (c.esi == c.ecx) {  // 001ADF09 jnz 0x001ADF82
        c.edx = R32(c.esp + 0x118u);  // 001ADF0B mov edx, [esp+0x118]
        Push(c, c.edx);  // 001ADF12 push edx
        CallAt(c, R32(0x922DC0u), 0x001ADF19);  // 001ADF13 call [0x00922DC0]
        c.esp = c.esp + 0x4u;  // 001ADF19 add esp, 0x04
        if (c.eax == 0x738B1A5u) {  // 001ADF21 jnz 0x001ADF64
            c.eax = R32(c.esp + 0x118u);  // 001ADF23 mov eax, [esp+0x118]
            Push(c, 0x3F800000u);  // 001ADF2A push 0x3F800000
            Push(c, c.eax);  // 001ADF2F push eax
            CallAt(c, R32(0x9226B4u), 0x001ADF36);  // 001ADF30 call [0x009226B4]
            c.ecx = R32(0x8CF1C8u);  // 001ADF36 mov ecx, [0x008CF1C8]
            c.edx = R32(0x8CF1D4u);  // 001ADF3C mov edx, [0x008CF1D4]
            c.eax = R32(c.esp + 0x120u);  // 001ADF42 mov eax, [esp+0x120]
            Push(c, 0x3F800000u);  // 001ADF49 push 0x3F800000
            Push(c, 0x3DCCCCCDu);  // 001ADF4E push 0x3DCCCCCD
            Push(c, 0x3F800000u);  // 001ADF53 push 0x3F800000
            Push(c, c.ecx);  // 001ADF58 push ecx
            Push(c, c.edx);  // 001ADF59 push edx
            Push(c, c.eax);  // 001ADF5A push eax
            CallAt(c, R32(0x9226BCu), 0x001ADF61);  // 001ADF5B call [0x009226BC]
            c.esp = c.esp + 0x20u;  // 001ADF61 add esp, 0x20
        }
        c.ecx = c.esp + 0x10u;  // 001ADF64 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 001ADF68 push ecx
        c.ecx = c.esp + 0x11Cu;  // 001ADF69 lea ecx, [esp+0x11C]
        W32(c.esp + 0x14u, 0x30880Bu);  // 001ADF70 mov dword ptr [esp+0x14], 0x30880B
        CallAt(c, 0x0011F820, 0x001ADF7D);  // 001ADF78 call 0x0011F820
        goto loc_001ADA80;  // 001ADF7D jmp 0x001ADA80
    }
    c.edx = c.esp + 0xECu;  // 001ADF82 lea edx, [esp+0xEC]
    Push(c, 0x826320u);  // 001ADF89 push 0x826320
    Push(c, c.edx);  // 001ADF8E push edx
    CallAt(c, 0x0011D890, 0x001ADF94);  // 001ADF8F call 0x0011D890
    c.ecx = R32(c.eax);  // 001ADF94 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001ADF96 add esp, 0x08
    if (c.esi == c.ecx) {  // 001ADF9B jnz 0x001ADFC0
        Push(c, c.ecx);  // 001ADF9D push ecx
        c.ecx = R32(c.esp + 0x11Cu);  // 001ADF9E mov ecx, [esp+0x11C]
        c.eax = c.esp;  // 001ADFA5 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001ADFA7 mov [esp+0x14], esp
        W32(c.eax, c.ecx);  // 001ADFAB mov [eax], ecx
        CallAt(c, 0x00190DD0, 0x001ADFB2);  // 001ADFAD call 0x00190DD0
        c.esp = c.esp + 0x4u;  // 001ADFB2 add esp, 0x04
        W32(c.eax, 0x385D90u);  // 001ADFB5 mov dword ptr [eax], 0x385D90
        goto loc_001ADA80;  // 001ADFBB jmp 0x001ADA80
    }
    c.edx = c.esp + 0x94u;  // 001ADFC0 lea edx, [esp+0x94]
    Push(c, 0x826308u);  // 001ADFC7 push 0x826308
    Push(c, c.edx);  // 001ADFCC push edx
    CallAt(c, 0x0011D890, 0x001ADFD2);  // 001ADFCD call 0x0011D890
    c.ecx = R32(c.eax);  // 001ADFD2 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001ADFD4 add esp, 0x08
    if (c.esi == c.ecx) {  // 001ADFD9 jnz 0x001ADFFE
        Push(c, c.ecx);  // 001ADFDB push ecx
        c.ecx = R32(c.esp + 0x11Cu);  // 001ADFDC mov ecx, [esp+0x11C]
        c.eax = c.esp;  // 001ADFE3 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001ADFE5 mov [esp+0x14], esp
        W32(c.eax, c.ecx);  // 001ADFE9 mov [eax], ecx
        CallAt(c, 0x00190DD0, 0x001ADFF0);  // 001ADFEB call 0x00190DD0
        c.esp = c.esp + 0x4u;  // 001ADFF0 add esp, 0x04
        W32(c.eax, 0x3A09EBu);  // 001ADFF3 mov dword ptr [eax], 0x3A09EB
        goto loc_001ADA80;  // 001ADFF9 jmp 0x001ADA80
    }
    c.edx = c.esp + 0xDCu;  // 001ADFFE lea edx, [esp+0xDC]
    Push(c, 0x8262F4u);  // 001AE005 push 0x8262F4
    Push(c, c.edx);  // 001AE00A push edx
    CallAt(c, 0x0011D890, 0x001AE010);  // 001AE00B call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE010 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE012 add esp, 0x08
    if (c.esi == c.ecx) {  // 001AE017 jnz 0x001AE03C
        Push(c, c.ecx);  // 001AE019 push ecx
        c.ecx = R32(c.esp + 0x11Cu);  // 001AE01A mov ecx, [esp+0x11C]
        c.eax = c.esp;  // 001AE021 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001AE023 mov [esp+0x14], esp
        W32(c.eax, c.ecx);  // 001AE027 mov [eax], ecx
        CallAt(c, 0x00190DD0, 0x001AE02E);  // 001AE029 call 0x00190DD0
        c.esp = c.esp + 0x4u;  // 001AE02E add esp, 0x04
        W32(c.eax, 0x1C6CEu);  // 001AE031 mov dword ptr [eax], 0x1C6CE
        goto loc_001ADA80;  // 001AE037 jmp 0x001ADA80
    }
    c.edx = c.esp + 0xBCu;  // 001AE03C lea edx, [esp+0xBC]
    Push(c, 0x8262E4u);  // 001AE043 push 0x8262E4
    Push(c, c.edx);  // 001AE048 push edx
    CallAt(c, 0x0011D890, 0x001AE04E);  // 001AE049 call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE04E mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE050 add esp, 0x08
    if (c.esi == c.ecx) goto loc_001AE10D;  // 001AE055 jz 0x001AE10D
    c.edx = c.esp + 0xFCu;  // 001AE05B lea edx, [esp+0xFC]
    Push(c, 0x8262D4u);  // 001AE062 push 0x8262D4
    Push(c, c.edx);  // 001AE067 push edx
    CallAt(c, 0x0011D890, 0x001AE06D);  // 001AE068 call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE06D mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE06F add esp, 0x08
    if (c.esi != c.ecx) {  // 001AE074 jz 0x001AE0CF
        c.edx = c.esp + 0xC4u;  // 001AE076 lea edx, [esp+0xC4]
        Push(c, 0x8262BCu);  // 001AE07D push 0x8262BC
        Push(c, c.edx);  // 001AE082 push edx
        CallAt(c, 0x0011D890, 0x001AE088);  // 001AE083 call 0x0011D890
        c.ecx = R32(c.eax);  // 001AE088 mov ecx, [eax]
        c.esp = c.esp + 0x8u;  // 001AE08A add esp, 0x08
        if (c.esi == c.ecx) {  // 001AE08F jnz 0x001AE0B4
            Push(c, c.ecx);  // 001AE091 push ecx
            c.ecx = R32(c.esp + 0x11Cu);  // 001AE092 mov ecx, [esp+0x11C]
            c.eax = c.esp;  // 001AE099 mov eax, esp
            W32(c.esp + 0x14u, c.esp);  // 001AE09B mov [esp+0x14], esp
            W32(c.eax, c.ecx);  // 001AE09F mov [eax], ecx
            CallAt(c, 0x00190070, 0x001AE0A6);  // 001AE0A1 call 0x00190070
            c.esp = c.esp + 0x4u;  // 001AE0A6 add esp, 0x04
            W32(c.eax, 0xC028584Cu);  // 001AE0A9 mov dword ptr [eax], 0xC028584C
            goto loc_001ADA80;  // 001AE0AF jmp 0x001ADA80
        }
        c.edx = c.esp + 0xE4u;  // 001AE0B4 lea edx, [esp+0xE4]
        Push(c, 0x8262A4u);  // 001AE0BB push 0x8262A4
        Push(c, c.edx);  // 001AE0C0 push edx
        CallAt(c, 0x0011D890, 0x001AE0C6);  // 001AE0C1 call 0x0011D890
        c.ecx = R32(c.eax);  // 001AE0C6 mov ecx, [eax]
        c.esp = c.esp + 0x8u;  // 001AE0C8 add esp, 0x08
        if (c.esi != c.ecx) goto loc_001AE0F2;  // 001AE0CD jnz 0x001AE0F2
    }
    Push(c, c.ecx);  // 001AE0CF push ecx
    c.ecx = R32(c.esp + 0x11Cu);  // 001AE0D0 mov ecx, [esp+0x11C]
    c.eax = c.esp;  // 001AE0D7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001AE0D9 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 001AE0DD mov [eax], ecx
    CallAt(c, 0x00190070, 0x001AE0E4);  // 001AE0DF call 0x00190070
    c.esp = c.esp + 0x4u;  // 001AE0E4 add esp, 0x04
    W32(c.eax, 0x6279A34u);  // 001AE0E7 mov dword ptr [eax], 0x6279A34
    goto loc_001ADA80;  // 001AE0ED jmp 0x001ADA80
loc_001AE0F2:
    c.edx = c.esp + 0xCCu;  // 001AE0F2 lea edx, [esp+0xCC]
    Push(c, 0x82628Cu);  // 001AE0F9 push 0x82628C
    Push(c, c.edx);  // 001AE0FE push edx
    CallAt(c, 0x0011D890, 0x001AE104);  // 001AE0FF call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE104 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE106 add esp, 0x08
    if (c.esi != c.ecx) goto loc_001AE130;  // 001AE10B jnz 0x001AE130
loc_001AE10D:
    Push(c, c.ecx);  // 001AE10D push ecx
    c.ecx = R32(c.esp + 0x11Cu);  // 001AE10E mov ecx, [esp+0x11C]
    c.eax = c.esp;  // 001AE115 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001AE117 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 001AE11B mov [eax], ecx
    CallAt(c, 0x00190070, 0x001AE122);  // 001AE11D call 0x00190070
    c.esp = c.esp + 0x4u;  // 001AE122 add esp, 0x04
    W32(c.eax, 0xC4A729A7u);  // 001AE125 mov dword ptr [eax], 0xC4A729A7
    goto loc_001ADA80;  // 001AE12B jmp 0x001ADA80
loc_001AE130:
    if (c.esi == 0xE2C992D7u) {  // 001AE136 jnz 0x001AE155
        c.edx = R32(c.esp + 0x118u);  // 001AE138 mov edx, [esp+0x118]
        Push(c, c.ecx);  // 001AE13F push ecx
        c.eax = c.esp;  // 001AE140 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001AE142 mov [esp+0x14], esp
        W32(c.eax, c.edx);  // 001AE146 mov [eax], edx
        CallAt(c, 0x001AD910, 0x001AE14D);  // 001AE148 call 0x001AD910
        c.esp = c.esp + 0x4u;  // 001AE14D add esp, 0x04
        goto loc_001ADA80;  // 001AE150 jmp 0x001ADA80
    }
    c.eax = c.esp + 0x98u;  // 001AE155 lea eax, [esp+0x98]
    Push(c, 0x826280u);  // 001AE15C push 0x826280
    Push(c, c.eax);  // 001AE161 push eax
    CallAt(c, 0x0011D890, 0x001AE167);  // 001AE162 call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE167 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE169 add esp, 0x08
    if (c.esi == c.ecx) {  // 001AE16E jnz 0x001AE1B2
        Push(c, 0x83AD10u);  // 001AE170 push 0x83AD10
        c.ecx = c.esp + 0x28u;  // 001AE175 lea ecx, [esp+0x28]
        CallAt(c, 0x0011EB50, 0x001AE17E);  // 001AE179 call 0x0011EB50
        c.edx = R32(c.esp + 0x118u);  // 001AE17E mov edx, [esp+0x118]
        c.ecx = c.esp + 0x24u;  // 001AE185 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 001AE189 push ecx
        Push(c, c.edx);  // 001AE18A push edx
        W8(c.esp + 0x114u, uint8_t(0xBu));  // 001AE18B mov byte ptr [esp+0x114], 0x0B
        CallAt(c, R32(0x92273Cu), 0x001AE199);  // 001AE193 call [0x0092273C]
        c.esp = c.esp + 0x8u;  // 001AE199 add esp, 0x08
        c.ecx = c.esp + 0x24u;  // 001AE19C lea ecx, [esp+0x24]
        W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001AE1A0 mov byte ptr [esp+0x10C], 0x02
        CallAt(c, 0x0011D640, 0x001AE1AD);  // 001AE1A8 call 0x0011D640
        goto loc_001ADA80;  // 001AE1AD jmp 0x001ADA80
    }
    c.eax = c.esp + 0xA0u;  // 001AE1B2 lea eax, [esp+0xA0]
    Push(c, 0x826274u);  // 001AE1B9 push 0x826274
    Push(c, c.eax);  // 001AE1BE push eax
    CallAt(c, 0x0011D890, 0x001AE1C4);  // 001AE1BF call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE1C4 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE1C6 add esp, 0x08
    if (c.esi == c.ecx) {  // 001AE1CB jnz 0x001AE20F
        Push(c, 0x83AC50u);  // 001AE1CD push 0x83AC50
        c.ecx = c.esp + 0x3Cu;  // 001AE1D2 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x001AE1DB);  // 001AE1D6 call 0x0011EB50
        c.edx = R32(c.esp + 0x118u);  // 001AE1DB mov edx, [esp+0x118]
        c.ecx = c.esp + 0x38u;  // 001AE1E2 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 001AE1E6 push ecx
        Push(c, c.edx);  // 001AE1E7 push edx
        W8(c.esp + 0x114u, uint8_t(0xCu));  // 001AE1E8 mov byte ptr [esp+0x114], 0x0C
        CallAt(c, R32(0x92273Cu), 0x001AE1F6);  // 001AE1F0 call [0x0092273C]
        c.esp = c.esp + 0x8u;  // 001AE1F6 add esp, 0x08
        c.ecx = c.esp + 0x38u;  // 001AE1F9 lea ecx, [esp+0x38]
        W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001AE1FD mov byte ptr [esp+0x10C], 0x02
        CallAt(c, 0x0011D640, 0x001AE20A);  // 001AE205 call 0x0011D640
        goto loc_001ADA80;  // 001AE20A jmp 0x001ADA80
    }
    c.eax = c.esp + 0xA8u;  // 001AE20F lea eax, [esp+0xA8]
    Push(c, 0x826264u);  // 001AE216 push 0x826264
    Push(c, c.eax);  // 001AE21B push eax
    CallAt(c, 0x0011D890, 0x001AE221);  // 001AE21C call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE221 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE223 add esp, 0x08
    if (c.esi != c.ecx) goto loc_001AE397;  // 001AE228 jnz 0x001AE397
    c.ecx = R32(c.esp + 0x118u);  // 001AE22E mov ecx, [esp+0x118]
    Push(c, c.ecx);  // 001AE235 push ecx
    CallAt(c, R32(0x92221Cu), 0x001AE23C);  // 001AE236 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 001AE23C add esp, 0x04
    if (c.eax == 0) goto loc_001AE26C;  // 001AE241 jz 0x001AE26C
    c.edx = c.esp + 0x8Cu;  // 001AE243 lea edx, [esp+0x8C]
    Push(c, c.edx);  // 001AE24A push edx
    c.ecx = c.esp + 0x11Cu;  // 001AE24B lea ecx, [esp+0x11C]
    CallAt(c, 0x0011F7B0, 0x001AE257);  // 001AE252 call 0x0011F7B0
    c.edx = R32(c.esp + 0x14u);  // 001AE257 mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 001AE25B mov ecx, [eax]
    c.edx = c.edx | 0x8u;  // 001AE25D or edx, 0x08
    ua = c.ecx;
    W32(c.esp + 0x14u, c.edx);  // 001AE262 mov [esp+0x14], edx
    if (ua == 0) goto loc_001AE26C;  // 001AE266 jz 0x001AE26C
    SetLow8(c.ebx, 0x1u);  // 001AE268 mov bl, 0x01
    goto loc_001AE26E;  // 001AE26A jmp 0x001AE26E
loc_001AE26C:
    SetLow8(c.ebx, 0u);  // 001AE26C xor bl, bl
loc_001AE26E:
    if ((uint32_t(R8(c.esp + 0x14u)) & 0x8u) != 0) {  // 001AE273 jz 0x001AE28C
        c.eax = R32(c.esp + 0x14u);  // 001AE275 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFF7u;  // 001AE279 and eax, 0xFFFFFFF7
        c.ecx = c.esp + 0x8Cu;  // 001AE27C lea ecx, [esp+0x8C]
        W32(c.esp + 0x14u, c.eax);  // 001AE283 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x001AE28C);  // 001AE287 call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 001AE28E jz 0x001AE356
        Push(c, 0x826258u);  // 001AE294 push 0x826258
        c.ecx = c.esp + 0x5Cu;  // 001AE299 lea ecx, [esp+0x5C]
        CallAt(c, 0x0011EB50, 0x001AE2A2);  // 001AE29D call 0x0011EB50
        c.eax = c.esp + 0x64u;  // 001AE2A2 lea eax, [esp+0x64]
        Push(c, c.eax);  // 001AE2A6 push eax
        c.ecx = c.esp + 0x11Cu;  // 001AE2A7 lea ecx, [esp+0x11C]
        W8(c.esp + 0x110u, uint8_t(0xDu));  // 001AE2AE mov byte ptr [esp+0x110], 0x0D
        CallAt(c, 0x0011F7B0, 0x001AE2BB);  // 001AE2B6 call 0x0011F7B0
        Push(c, c.eax);  // 001AE2BB push eax
        c.ecx = c.esp + 0x5Cu;  // 001AE2BC lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 001AE2C0 push ecx
        c.edx = c.esp + 0x8Cu;  // 001AE2C1 lea edx, [esp+0x8C]
        Push(c, c.edx);  // 001AE2C8 push edx
        W8(c.esp + 0x118u, uint8_t(0xEu));  // 001AE2C9 mov byte ptr [esp+0x118], 0x0E
        CallAt(c, 0x0011E340, 0x001AE2D6);  // 001AE2D1 call 0x0011E340
        Push(c, 0x826250u);  // 001AE2D6 push 0x826250
        Push(c, c.eax);  // 001AE2DB push eax
        c.eax = c.esp + 0x88u;  // 001AE2DC lea eax, [esp+0x88]
        Push(c, c.eax);  // 001AE2E3 push eax
        W8(c.esp + 0x124u, uint8_t(0xFu));  // 001AE2E4 mov byte ptr [esp+0x124], 0x0F
        CallAt(c, 0x0011EEC0, 0x001AE2F1);  // 001AE2EC call 0x0011EEC0
        Push(c, c.eax);  // 001AE2F1 push eax
        c.ecx = c.esp + 0x134u;  // 001AE2F2 lea ecx, [esp+0x134]
        Push(c, c.ecx);  // 001AE2F9 push ecx
        W8(c.esp + 0x12Cu, uint8_t(0x10u));  // 001AE2FA mov byte ptr [esp+0x12C], 0x10
        CallAt(c, 0x0011A3C0, 0x001AE307);  // 001AE302 call 0x0011A3C0
        c.esp = c.esp + 0x20u;  // 001AE307 add esp, 0x20
        c.ecx = c.esp + 0x74u;  // 001AE30A lea ecx, [esp+0x74]
        W8(c.esp + 0x10Cu, uint8_t(0xFu));  // 001AE30E mov byte ptr [esp+0x10C], 0x0F
        CallAt(c, 0x0011D640, 0x001AE31B);  // 001AE316 call 0x0011D640
        c.ecx = c.esp + 0x84u;  // 001AE31B lea ecx, [esp+0x84]
        W8(c.esp + 0x10Cu, uint8_t(0xEu));  // 001AE322 mov byte ptr [esp+0x10C], 0x0E
        CallAt(c, 0x0011D640, 0x001AE32F);  // 001AE32A call 0x0011D640
        c.ecx = c.esp + 0x64u;  // 001AE32F lea ecx, [esp+0x64]
        W8(c.esp + 0x10Cu, uint8_t(0xDu));  // 001AE333 mov byte ptr [esp+0x10C], 0x0D
        CallAt(c, 0x0011D640, 0x001AE340);  // 001AE33B call 0x0011D640
        c.ecx = c.esp + 0x58u;  // 001AE340 lea ecx, [esp+0x58]
        W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001AE344 mov byte ptr [esp+0x10C], 0x02
        CallAt(c, 0x0011D640, 0x001AE351);  // 001AE34C call 0x0011D640
        goto loc_001ADA80;  // 001AE351 jmp 0x001ADA80
    }
    Push(c, 0x82623Cu);  // 001AE356 push 0x82623C
    c.ecx = c.esp + 0x44u;  // 001AE35B lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x001AE364);  // 001AE35F call 0x0011EB50
    c.edx = c.esp + 0x40u;  // 001AE364 lea edx, [esp+0x40]
    Push(c, c.edx);  // 001AE368 push edx
    c.eax = c.esp + 0x11Cu;  // 001AE369 lea eax, [esp+0x11C]
    Push(c, c.eax);  // 001AE370 push eax
    W8(c.esp + 0x114u, uint8_t(0x11u));  // 001AE371 mov byte ptr [esp+0x114], 0x11
    CallAt(c, 0x0011A3C0, 0x001AE37E);  // 001AE379 call 0x0011A3C0
    c.esp = c.esp + 0x8u;  // 001AE37E add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 001AE381 lea ecx, [esp+0x40]
    W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001AE385 mov byte ptr [esp+0x10C], 0x02
    CallAt(c, 0x0011D640, 0x001AE392);  // 001AE38D call 0x0011D640
    goto loc_001ADA80;  // 001AE392 jmp 0x001ADA80
loc_001AE397:
    c.ecx = c.esp + 0xB0u;  // 001AE397 lea ecx, [esp+0xB0]
    Push(c, 0x82622Cu);  // 001AE39E push 0x82622C
    Push(c, c.ecx);  // 001AE3A3 push ecx
    CallAt(c, 0x0011D890, 0x001AE3A9);  // 001AE3A4 call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE3A9 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE3AB add esp, 0x08
    if (c.esi != c.ecx) goto loc_001AE519;  // 001AE3B0 jnz 0x001AE519
    c.edx = R32(c.esp + 0x118u);  // 001AE3B6 mov edx, [esp+0x118]
    Push(c, c.edx);  // 001AE3BD push edx
    CallAt(c, R32(0x92221Cu), 0x001AE3C4);  // 001AE3BE call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 001AE3C4 add esp, 0x04
    if (c.eax == 0) goto loc_001AE3F1;  // 001AE3C9 jz 0x001AE3F1
    c.eax = c.esp + 0x68u;  // 001AE3CB lea eax, [esp+0x68]
    Push(c, c.eax);  // 001AE3CF push eax
    c.ecx = c.esp + 0x11Cu;  // 001AE3D0 lea ecx, [esp+0x11C]
    CallAt(c, 0x0011F7B0, 0x001AE3DC);  // 001AE3D7 call 0x0011F7B0
    c.edx = R32(c.esp + 0x14u);  // 001AE3DC mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 001AE3E0 mov ecx, [eax]
    c.edx = c.edx | 0x10u;  // 001AE3E2 or edx, 0x10
    ua = c.ecx;
    W32(c.esp + 0x14u, c.edx);  // 001AE3E7 mov [esp+0x14], edx
    if (ua == 0) goto loc_001AE3F1;  // 001AE3EB jz 0x001AE3F1
    SetLow8(c.ebx, 0x1u);  // 001AE3ED mov bl, 0x01
    goto loc_001AE3F3;  // 001AE3EF jmp 0x001AE3F3
loc_001AE3F1:
    SetLow8(c.ebx, 0u);  // 001AE3F1 xor bl, bl
loc_001AE3F3:
    if ((uint32_t(R8(c.esp + 0x14u)) & 0x10u) != 0) {  // 001AE3F8 jz 0x001AE40E
        c.eax = R32(c.esp + 0x14u);  // 001AE3FA mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFEFu;  // 001AE3FE and eax, 0xFFFFFFEF
        c.ecx = c.esp + 0x68u;  // 001AE401 lea ecx, [esp+0x68]
        W32(c.esp + 0x14u, c.eax);  // 001AE405 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x001AE40E);  // 001AE409 call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 001AE410 jz 0x001AE4D8
        Push(c, 0x826258u);  // 001AE416 push 0x826258
        c.ecx = c.esp + 0x2Cu;  // 001AE41B lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x001AE424);  // 001AE41F call 0x0011EB50
        c.ecx = c.esp + 0x80u;  // 001AE424 lea ecx, [esp+0x80]
        Push(c, c.ecx);  // 001AE42B push ecx
        c.ecx = c.esp + 0x11Cu;  // 001AE42C lea ecx, [esp+0x11C]
        W8(c.esp + 0x110u, uint8_t(0x12u));  // 001AE433 mov byte ptr [esp+0x110], 0x12
        CallAt(c, 0x0011F7B0, 0x001AE440);  // 001AE43B call 0x0011F7B0
        Push(c, c.eax);  // 001AE440 push eax
        c.edx = c.esp + 0x2Cu;  // 001AE441 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 001AE445 push edx
        c.eax = c.esp + 0x68u;  // 001AE446 lea eax, [esp+0x68]
        Push(c, c.eax);  // 001AE44A push eax
        W8(c.esp + 0x118u, uint8_t(0x13u));  // 001AE44B mov byte ptr [esp+0x118], 0x13
        CallAt(c, 0x0011E340, 0x001AE458);  // 001AE453 call 0x0011E340
        Push(c, 0x826224u);  // 001AE458 push 0x826224
        Push(c, c.eax);  // 001AE45D push eax
        c.ecx = c.esp + 0x84u;  // 001AE45E lea ecx, [esp+0x84]
        Push(c, c.ecx);  // 001AE465 push ecx
        W8(c.esp + 0x124u, uint8_t(0x14u));  // 001AE466 mov byte ptr [esp+0x124], 0x14
        CallAt(c, 0x0011EEC0, 0x001AE473);  // 001AE46E call 0x0011EEC0
        Push(c, c.eax);  // 001AE473 push eax
        c.edx = c.esp + 0x134u;  // 001AE474 lea edx, [esp+0x134]
        Push(c, c.edx);  // 001AE47B push edx
        W8(c.esp + 0x12Cu, uint8_t(0x15u));  // 001AE47C mov byte ptr [esp+0x12C], 0x15
        CallAt(c, 0x0011A3C0, 0x001AE489);  // 001AE484 call 0x0011A3C0
        c.esp = c.esp + 0x20u;  // 001AE489 add esp, 0x20
        c.ecx = c.esp + 0x70u;  // 001AE48C lea ecx, [esp+0x70]
        W8(c.esp + 0x10Cu, uint8_t(0x14u));  // 001AE490 mov byte ptr [esp+0x10C], 0x14
        CallAt(c, 0x0011D640, 0x001AE49D);  // 001AE498 call 0x0011D640
        c.ecx = c.esp + 0x60u;  // 001AE49D lea ecx, [esp+0x60]
        W8(c.esp + 0x10Cu, uint8_t(0x13u));  // 001AE4A1 mov byte ptr [esp+0x10C], 0x13
        CallAt(c, 0x0011D640, 0x001AE4AE);  // 001AE4A9 call 0x0011D640
        c.ecx = c.esp + 0x80u;  // 001AE4AE lea ecx, [esp+0x80]
        W8(c.esp + 0x10Cu, uint8_t(0x12u));  // 001AE4B5 mov byte ptr [esp+0x10C], 0x12
        CallAt(c, 0x0011D640, 0x001AE4C2);  // 001AE4BD call 0x0011D640
        c.ecx = c.esp + 0x28u;  // 001AE4C2 lea ecx, [esp+0x28]
        W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001AE4C6 mov byte ptr [esp+0x10C], 0x02
        CallAt(c, 0x0011D640, 0x001AE4D3);  // 001AE4CE call 0x0011D640
        goto loc_001ADA80;  // 001AE4D3 jmp 0x001ADA80
    }
    Push(c, 0x826210u);  // 001AE4D8 push 0x826210
    c.ecx = c.esp + 0x30u;  // 001AE4DD lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x001AE4E6);  // 001AE4E1 call 0x0011EB50
    c.eax = c.esp + 0x2Cu;  // 001AE4E6 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 001AE4EA push eax
    c.ecx = c.esp + 0x11Cu;  // 001AE4EB lea ecx, [esp+0x11C]
    Push(c, c.ecx);  // 001AE4F2 push ecx
    W8(c.esp + 0x114u, uint8_t(0x16u));  // 001AE4F3 mov byte ptr [esp+0x114], 0x16
    CallAt(c, 0x0011A3C0, 0x001AE500);  // 001AE4FB call 0x0011A3C0
    c.esp = c.esp + 0x8u;  // 001AE500 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 001AE503 lea ecx, [esp+0x2C]
    W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001AE507 mov byte ptr [esp+0x10C], 0x02
    CallAt(c, 0x0011D640, 0x001AE514);  // 001AE50F call 0x0011D640
    goto loc_001ADA80;  // 001AE514 jmp 0x001ADA80
loc_001AE519:
    c.edx = c.esp + 0xB8u;  // 001AE519 lea edx, [esp+0xB8]
    Push(c, 0x8254ACu);  // 001AE520 push 0x8254AC
    Push(c, c.edx);  // 001AE525 push edx
    CallAt(c, 0x0011D890, 0x001AE52B);  // 001AE526 call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE52B mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE52D add esp, 0x08
    if (c.esi == c.ecx) {  // 001AE532 jnz 0x001AE54A
        c.eax = R32(c.esp + 0x118u);  // 001AE534 mov eax, [esp+0x118]
        Push(c, c.eax);  // 001AE53B push eax
        CallAt(c, R32(0x92221Cu), 0x001AE542);  // 001AE53C call [0x0092221C]
        c.esp = c.esp + 0x4u;  // 001AE542 add esp, 0x04
        goto loc_001ADA80;  // 001AE545 jmp 0x001ADA80
    }
    c.ecx = c.esp + 0xC0u;  // 001AE54A lea ecx, [esp+0xC0]
    Push(c, 0x825494u);  // 001AE551 push 0x825494
    Push(c, c.ecx);  // 001AE556 push ecx
    CallAt(c, 0x0011D890, 0x001AE55C);  // 001AE557 call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE55C mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE55E add esp, 0x08
    if (c.esi == c.ecx) {  // 001AE563 jnz 0x001AE57B
        c.edx = R32(c.esp + 0x118u);  // 001AE565 mov edx, [esp+0x118]
        Push(c, c.edx);  // 001AE56C push edx
        CallAt(c, R32(0x92221Cu), 0x001AE573);  // 001AE56D call [0x0092221C]
        c.esp = c.esp + 0x4u;  // 001AE573 add esp, 0x04
        goto loc_001ADA80;  // 001AE576 jmp 0x001ADA80
    }
    c.eax = c.esp + 0xC8u;  // 001AE57B lea eax, [esp+0xC8]
    Push(c, 0x8261FCu);  // 001AE582 push 0x8261FC
    Push(c, c.eax);  // 001AE587 push eax
    CallAt(c, 0x0011D890, 0x001AE58D);  // 001AE588 call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE58D mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE58F add esp, 0x08
    if (c.esi == c.ecx) {  // 001AE594 jnz 0x001AE5AC
        c.ecx = R32(c.esp + 0x118u);  // 001AE596 mov ecx, [esp+0x118]
        Push(c, c.ecx);  // 001AE59D push ecx
        CallAt(c, R32(0x92221Cu), 0x001AE5A4);  // 001AE59E call [0x0092221C]
        c.esp = c.esp + 0x4u;  // 001AE5A4 add esp, 0x04
        goto loc_001ADA80;  // 001AE5A7 jmp 0x001ADA80
    }
    c.edx = c.esp + 0xD0u;  // 001AE5AC lea edx, [esp+0xD0]
    Push(c, 0x8261E8u);  // 001AE5B3 push 0x8261E8
    Push(c, c.edx);  // 001AE5B8 push edx
    CallAt(c, 0x0011D890, 0x001AE5BE);  // 001AE5B9 call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE5BE mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE5C0 add esp, 0x08
    if (c.esi == c.ecx) goto loc_001ADA80;  // 001AE5C5 jz 0x001ADA80
    c.eax = c.esp + 0xD8u;  // 001AE5CB lea eax, [esp+0xD8]
    Push(c, 0x8261D4u);  // 001AE5D2 push 0x8261D4
    Push(c, c.eax);  // 001AE5D7 push eax
    CallAt(c, 0x0011D890, 0x001AE5DD);  // 001AE5D8 call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE5DD mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE5DF add esp, 0x08
    if (c.esi == c.ecx) goto loc_001ADA80;  // 001AE5E4 jz 0x001ADA80
    c.ecx = c.esp + 0xE0u;  // 001AE5EA lea ecx, [esp+0xE0]
    Push(c, 0x8261C0u);  // 001AE5F1 push 0x8261C0
    Push(c, c.ecx);  // 001AE5F6 push ecx
    CallAt(c, 0x0011D890, 0x001AE5FC);  // 001AE5F7 call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE5FC mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE5FE add esp, 0x08
    if (c.esi == c.ecx) {  // 001AE603 jnz 0x001AE628
        c.edx = R32(c.esp + 0x118u);  // 001AE605 mov edx, [esp+0x118]
        Push(c, c.ecx);  // 001AE60C push ecx
        c.eax = c.esp;  // 001AE60D mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001AE60F mov [esp+0x14], esp
        W32(c.eax, c.edx);  // 001AE613 mov [eax], edx
        CallAt(c, 0x00197020, 0x001AE61A);  // 001AE615 call 0x00197020
        c.esp = c.esp + 0x4u;  // 001AE61A add esp, 0x04
        W32(c.eax, 0x7151174u);  // 001AE61D mov dword ptr [eax], 0x7151174
        goto loc_001ADA80;  // 001AE623 jmp 0x001ADA80
    }
    c.eax = c.esp + 0xE8u;  // 001AE628 lea eax, [esp+0xE8]
    Push(c, 0x8261ACu);  // 001AE62F push 0x8261AC
    Push(c, c.eax);  // 001AE634 push eax
    CallAt(c, 0x0011D890, 0x001AE63A);  // 001AE635 call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE63A mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE63C add esp, 0x08
    if (c.esi == c.ecx) {  // 001AE641 jnz 0x001AE666
        Push(c, c.ecx);  // 001AE643 push ecx
        c.ecx = R32(c.esp + 0x11Cu);  // 001AE644 mov ecx, [esp+0x11C]
        c.eax = c.esp;  // 001AE64B mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001AE64D mov [esp+0x14], esp
        W32(c.eax, c.ecx);  // 001AE651 mov [eax], ecx
        CallAt(c, 0x00197020, 0x001AE658);  // 001AE653 call 0x00197020
        c.esp = c.esp + 0x4u;  // 001AE658 add esp, 0x04
        W32(c.eax, 0x3798B4u);  // 001AE65B mov dword ptr [eax], 0x3798B4
        goto loc_001ADA80;  // 001AE661 jmp 0x001ADA80
    }
    c.edx = c.esp + 0xF0u;  // 001AE666 lea edx, [esp+0xF0]
    Push(c, 0x8261A0u);  // 001AE66D push 0x8261A0
    Push(c, c.edx);  // 001AE672 push edx
    CallAt(c, 0x0011D890, 0x001AE678);  // 001AE673 call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE678 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE67A add esp, 0x08
    if (c.esi == c.ecx) {  // 001AE67F jnz 0x001AE6C2
        Push(c, 0x82618Cu);  // 001AE681 push 0x82618C
        c.ecx = c.esp + 0x38u;  // 001AE686 lea ecx, [esp+0x38]
        CallAt(c, 0x0011EB50, 0x001AE68F);  // 001AE68A call 0x0011EB50
        c.eax = c.esp + 0x34u;  // 001AE68F lea eax, [esp+0x34]
        Push(c, c.eax);  // 001AE693 push eax
        c.ecx = c.esp + 0x11Cu;  // 001AE694 lea ecx, [esp+0x11C]
        Push(c, c.ecx);  // 001AE69B push ecx
        W8(c.esp + 0x114u, uint8_t(0x17u));  // 001AE69C mov byte ptr [esp+0x114], 0x17
        CallAt(c, 0x0011A3C0, 0x001AE6A9);  // 001AE6A4 call 0x0011A3C0
        c.esp = c.esp + 0x8u;  // 001AE6A9 add esp, 0x08
        c.ecx = c.esp + 0x34u;  // 001AE6AC lea ecx, [esp+0x34]
        W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001AE6B0 mov byte ptr [esp+0x10C], 0x02
        CallAt(c, 0x0011D640, 0x001AE6BD);  // 001AE6B8 call 0x0011D640
        goto loc_001ADA80;  // 001AE6BD jmp 0x001ADA80
    }
    c.edx = c.esp + 0xF8u;  // 001AE6C2 lea edx, [esp+0xF8]
    Push(c, 0x826180u);  // 001AE6C9 push 0x826180
    Push(c, c.edx);  // 001AE6CE push edx
    CallAt(c, 0x0011D890, 0x001AE6D4);  // 001AE6CF call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE6D4 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE6D6 add esp, 0x08
    if (c.esi == c.ecx) {  // 001AE6DB jnz 0x001AE71E
        Push(c, 0x82616Cu);  // 001AE6DD push 0x82616C
        c.ecx = c.esp + 0x40u;  // 001AE6E2 lea ecx, [esp+0x40]
        CallAt(c, 0x0011EB50, 0x001AE6EB);  // 001AE6E6 call 0x0011EB50
        c.eax = c.esp + 0x3Cu;  // 001AE6EB lea eax, [esp+0x3C]
        Push(c, c.eax);  // 001AE6EF push eax
        c.ecx = c.esp + 0x11Cu;  // 001AE6F0 lea ecx, [esp+0x11C]
        Push(c, c.ecx);  // 001AE6F7 push ecx
        W8(c.esp + 0x114u, uint8_t(0x18u));  // 001AE6F8 mov byte ptr [esp+0x114], 0x18
        CallAt(c, 0x0011A3C0, 0x001AE705);  // 001AE700 call 0x0011A3C0
        c.esp = c.esp + 0x8u;  // 001AE705 add esp, 0x08
        c.ecx = c.esp + 0x3Cu;  // 001AE708 lea ecx, [esp+0x3C]
        W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001AE70C mov byte ptr [esp+0x10C], 0x02
        CallAt(c, 0x0011D640, 0x001AE719);  // 001AE714 call 0x0011D640
        goto loc_001ADA80;  // 001AE719 jmp 0x001ADA80
    }
    c.edx = c.esp + 0x100u;  // 001AE71E lea edx, [esp+0x100]
    Push(c, 0x826150u);  // 001AE725 push 0x826150
    Push(c, c.edx);  // 001AE72A push edx
    CallAt(c, 0x0011D890, 0x001AE730);  // 001AE72B call 0x0011D890
    c.ecx = R32(c.eax);  // 001AE730 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 001AE732 add esp, 0x08
    if (c.esi == c.ecx) {  // 001AE737 jnz 0x001AE8A9
        Push(c, c.ecx);  // 001AE73D push ecx
        c.ecx = R32(c.esp + 0x11Cu);  // 001AE73E mov ecx, [esp+0x11C]
        c.eax = c.esp;  // 001AE745 mov eax, esp
        c.edx = c.esp + 0x27u;  // 001AE747 lea edx, [esp+0x27]
        W32(c.esp + 0x14u, c.esp);  // 001AE74B mov [esp+0x14], esp
        Push(c, c.edx);  // 001AE74F push edx
        W32(c.eax, c.ecx);  // 001AE750 mov [eax], ecx
        CallAt(c, 0x0018EB70, 0x001AE757);  // 001AE752 call 0x0018EB70
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001AE757 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 001AE759 add esp, 0x08
        if ((c.ecx & 0xFF) == 0) goto loc_001ADA80;  // 001AE75E jz 0x001ADA80
        Push(c, c.ecx);  // 001AE764 push ecx
        c.ecx = R32(c.esp + 0x11Cu);  // 001AE765 mov ecx, [esp+0x11C]
        c.eax = c.esp;  // 001AE76C mov eax, esp
        c.edx = c.esp + 0x26u;  // 001AE76E lea edx, [esp+0x26]
        W32(c.esp + 0x14u, c.esp);  // 001AE772 mov [esp+0x14], esp
        Push(c, c.edx);  // 001AE776 push edx
        W32(c.eax, c.ecx);  // 001AE777 mov [eax], ecx
        CallAt(c, 0x00190B60, 0x001AE77E);  // 001AE779 call 0x00190B60
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001AE77E mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 001AE780 add esp, 0x08
        if ((c.ecx & 0xFF) != 0) {  // 001AE785 jz 0x001AE7EB
            Push(c, 0x825E98u);  // 001AE787 push 0x825E98
            c.ecx = c.esp + 0x48u;  // 001AE78C lea ecx, [esp+0x48]
            CallAt(c, 0x0011EB50, 0x001AE795);  // 001AE790 call 0x0011EB50
            Push(c, c.ecx);  // 001AE795 push ecx
            c.ecx = R32(c.esp + 0x11Cu);  // 001AE796 mov ecx, [esp+0x11C]
            c.eax = c.esp;  // 001AE79D mov eax, esp
            W8(c.esp + 0x110u, uint8_t(0x19u));  // 001AE79F mov byte ptr [esp+0x110], 0x19
            W32(c.esp + 0x14u, c.esp);  // 001AE7A7 mov [esp+0x14], esp
            W32(c.eax, c.ecx);  // 001AE7AB mov [eax], ecx
            CallAt(c, 0x00190B30, 0x001AE7B2);  // 001AE7AD call 0x00190B30
            c.edx = c.esp + 0x48u;  // 001AE7B2 lea edx, [esp+0x48]
            Push(c, c.edx);  // 001AE7B6 push edx
            Push(c, c.eax);  // 001AE7B7 push eax
            c.eax = R32(c.esp + 0x124u);  // 001AE7B8 mov eax, [esp+0x124]
            Push(c, c.eax);  // 001AE7BF push eax
            CallAt(c, R32(0x9224D8u), 0x001AE7C6);  // 001AE7C0 call [0x009224D8]
            c.esp = c.esp + 0x10u;  // 001AE7C6 add esp, 0x10
            c.ecx = c.esp + 0x44u;  // 001AE7C9 lea ecx, [esp+0x44]
            W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001AE7CD mov byte ptr [esp+0x10C], 0x02
            CallAt(c, 0x0011D640, 0x001AE7DA);  // 001AE7D5 call 0x0011D640
            Push(c, 0x3BFCF651u);  // 001AE7DA push 0x3BFCF651
            c.ecx = c.esp + 0x11Cu;  // 001AE7DF lea ecx, [esp+0x11C]
            CallAt(c, 0x0011EB30, 0x001AE7EB);  // 001AE7E6 call 0x0011EB30
        }
        Push(c, 0x82DFEBu);  // 001AE7EB push 0x82DFEB
        c.ecx = c.esp + 0x50u;  // 001AE7F0 lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x001AE7F9);  // 001AE7F4 call 0x0011EB50
        Push(c, c.ecx);  // 001AE7F9 push ecx
        c.ecx = R32(c.esp + 0x11Cu);  // 001AE7FA mov ecx, [esp+0x11C]
        c.eax = c.esp;  // 001AE801 mov eax, esp
        W8(c.esp + 0x110u, uint8_t(0x1Au));  // 001AE803 mov byte ptr [esp+0x110], 0x1A
        W32(c.esp + 0x14u, c.esp);  // 001AE80B mov [esp+0x14], esp
        W32(c.eax, c.ecx);  // 001AE80F mov [eax], ecx
        CallAt(c, 0x0018EB40, 0x001AE816);  // 001AE811 call 0x0018EB40
        c.edx = c.esp + 0x50u;  // 001AE816 lea edx, [esp+0x50]
        Push(c, c.edx);  // 001AE81A push edx
        Push(c, c.eax);  // 001AE81B push eax
        c.eax = R32(c.esp + 0x124u);  // 001AE81C mov eax, [esp+0x124]
        Push(c, c.eax);  // 001AE823 push eax
        CallAt(c, R32(0x9224D8u), 0x001AE82A);  // 001AE824 call [0x009224D8]
        c.esp = c.esp + 0x10u;  // 001AE82A add esp, 0x10
        c.ecx = c.esp + 0x4Cu;  // 001AE82D lea ecx, [esp+0x4C]
        W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001AE831 mov byte ptr [esp+0x10C], 0x02
        CallAt(c, 0x0011D640, 0x001AE83E);  // 001AE839 call 0x0011D640
        Push(c, 0x7F644Cu);  // 001AE83E push 0x7F644C
        c.ecx = c.esp + 0x58u;  // 001AE843 lea ecx, [esp+0x58]
        CallAt(c, 0x0011EB50, 0x001AE84C);  // 001AE847 call 0x0011EB50
        Push(c, c.ecx);  // 001AE84C push ecx
        c.ecx = R32(c.esp + 0x11Cu);  // 001AE84D mov ecx, [esp+0x11C]
        c.eax = c.esp;  // 001AE854 mov eax, esp
        W8(c.esp + 0x110u, uint8_t(0x1Bu));  // 001AE856 mov byte ptr [esp+0x110], 0x1B
        W32(c.esp + 0x14u, c.esp);  // 001AE85E mov [esp+0x14], esp
        W32(c.eax, c.ecx);  // 001AE862 mov [eax], ecx
        CallAt(c, 0x0018EB40, 0x001AE869);  // 001AE864 call 0x0018EB40
        Push(c, 0x0u);  // 001AE869 push 0x00
        c.edx = c.esp + 0x5Cu;  // 001AE86B lea edx, [esp+0x5C]
        Push(c, c.edx);  // 001AE86F push edx
        Push(c, c.eax);  // 001AE870 push eax
        c.eax = R32(c.esp + 0x128u);  // 001AE871 mov eax, [esp+0x128]
        Push(c, c.eax);  // 001AE878 push eax
        CallAt(c, R32(0x9224D0u), 0x001AE87F);  // 001AE879 call [0x009224D0]
        c.esp = c.esp + 0x14u;  // 001AE87F add esp, 0x14
        c.ecx = c.esp + 0x54u;  // 001AE882 lea ecx, [esp+0x54]
        W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001AE886 mov byte ptr [esp+0x10C], 0x02
        CallAt(c, 0x0011D640, 0x001AE893);  // 001AE88E call 0x0011D640
        Push(c, 0xAEE61F94u);  // 001AE893 push 0xAEE61F94
        c.ecx = c.esp + 0x11Cu;  // 001AE898 lea ecx, [esp+0x11C]
        CallAt(c, 0x0011EB30, 0x001AE8A4);  // 001AE89F call 0x0011EB30
        goto loc_001ADA80;  // 001AE8A4 jmp 0x001ADA80
    }
    if (c.ebp == 0) goto loc_001ADA80;  // 001AE8AB jz 0x001ADA80
    Push(c, c.esi);  // 001AE8B1 push esi
    Push(c, c.ecx);  // 001AE8B2 push ecx
    c.ecx = R32(c.esp + 0x120u);  // 001AE8B3 mov ecx, [esp+0x120]
    c.eax = c.esp;  // 001AE8BA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001AE8BC mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 001AE8C0 mov [eax], ecx
    CallAt(c, c.ebp, 0x001AE8C4);  // 001AE8C2 call ebp
    c.esp = c.esp + 0x8u;  // 001AE8C4 add esp, 0x08
    goto loc_001ADA80;  // 001AE8C7 jmp 0x001ADA80
loc_001AE8CC:
    Push(c, 0x826144u);  // 001AE8CC push 0x826144
    c.ecx = c.esp + 0x1Cu;  // 001AE8D1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x001AE8DA);  // 001AE8D5 call 0x0011EB50
    c.edx = R32(c.esp + 0x118u);  // 001AE8DA mov edx, [esp+0x118]
    Push(c, c.edx);  // 001AE8E1 push edx
    W8(c.esp + 0x110u, uint8_t(0x3u));  // 001AE8E2 mov byte ptr [esp+0x110], 0x03
    CallAt(c, R32(0x92221Cu), 0x001AE8F0);  // 001AE8EA call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 001AE8F0 add esp, 0x04
    if (c.eax == 0) goto loc_001AE920;  // 001AE8F5 jz 0x001AE920
    c.eax = c.esp + 0x88u;  // 001AE8F7 lea eax, [esp+0x88]
    Push(c, c.eax);  // 001AE8FE push eax
    c.ecx = c.esp + 0x11Cu;  // 001AE8FF lea ecx, [esp+0x11C]
    CallAt(c, 0x0011F7B0, 0x001AE90B);  // 001AE906 call 0x0011F7B0
    c.edx = R32(c.esp + 0x14u);  // 001AE90B mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 001AE90F mov ecx, [eax]
    c.edx = c.edx | 0x2u;  // 001AE911 or edx, 0x02
    ua = c.ecx;
    W32(c.esp + 0x14u, c.edx);  // 001AE916 mov [esp+0x14], edx
    if (ua == 0) goto loc_001AE920;  // 001AE91A jz 0x001AE920
    SetLow8(c.ebx, 0x1u);  // 001AE91C mov bl, 0x01
    goto loc_001AE922;  // 001AE91E jmp 0x001AE922
loc_001AE920:
    SetLow8(c.ebx, 0u);  // 001AE920 xor bl, bl
loc_001AE922:
    if ((uint32_t(R8(c.esp + 0x14u)) & 0x2u) != 0) {  // 001AE927 jz 0x001AE940
        c.eax = R32(c.esp + 0x14u);  // 001AE929 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFDu;  // 001AE92D and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x88u;  // 001AE930 lea ecx, [esp+0x88]
        W32(c.esp + 0x14u, c.eax);  // 001AE937 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x001AE940);  // 001AE93B call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 001AE942 jz 0x001AE980
        c.ecx = c.esp + 0x90u;  // 001AE944 lea ecx, [esp+0x90]
        Push(c, c.ecx);  // 001AE94B push ecx
        c.ecx = c.esp + 0x11Cu;  // 001AE94C lea ecx, [esp+0x11C]
        CallAt(c, 0x0011F7B0, 0x001AE958);  // 001AE953 call 0x0011F7B0
        Push(c, c.eax);  // 001AE958 push eax
        c.ecx = c.esp + 0x1Cu;  // 001AE959 lea ecx, [esp+0x1C]
        W8(c.esp + 0x110u, uint8_t(0x4u));  // 001AE95D mov byte ptr [esp+0x110], 0x04
        CallAt(c, 0x0011EBF0, 0x001AE96A);  // 001AE965 call 0x0011EBF0
        c.ecx = c.esp + 0x90u;  // 001AE96A lea ecx, [esp+0x90]
        W8(c.esp + 0x10Cu, uint8_t(0x3u));  // 001AE971 mov byte ptr [esp+0x10C], 0x03
        CallAt(c, 0x0011D640, 0x001AE97E);  // 001AE979 call 0x0011D640
        goto loc_001AE9E2;  // 001AE97E jmp 0x001AE9E2
    }
    c.edx = R32(c.esp + 0x118u);  // 001AE980 mov edx, [esp+0x118]
    Push(c, c.ecx);  // 001AE987 push ecx
    c.eax = c.esp;  // 001AE988 mov eax, esp
    W32(c.eax, c.edx);  // 001AE98A mov [eax], edx
    c.eax = c.esp + 0x25u;  // 001AE98C lea eax, [esp+0x25]
    W32(c.esp + 0x14u, c.esp);  // 001AE990 mov [esp+0x14], esp
    Push(c, c.eax);  // 001AE994 push eax
    CallAt(c, 0x00192DC0, 0x001AE99A);  // 001AE995 call 0x00192DC0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001AE99A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001AE99C add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001AE9A1 jz 0x001AE9D4
        c.ecx = R32(c.esp + 0x118u);  // 001AE9A3 mov ecx, [esp+0x118]
        Push(c, c.ecx);  // 001AE9AA push ecx
        CallAt(c, 0x0011DB20, 0x001AE9B0);  // 001AE9AB call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001AE9B0 add esp, 0x04
        if (c.eax == 0) {  // 001AE9B5 jnz 0x001AE9BC
            c.eax = 0x922E94u;  // 001AE9B7 mov eax, 0x922E94
        }
        Push(c, 0x9E8B61C4u);  // 001AE9BC push 0x9E8B61C4
        c.ecx = c.eax;  // 001AE9C1 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x001AE9C8);  // 001AE9C3 call 0x00458DA0
        Push(c, c.eax);  // 001AE9C8 push eax
        c.ecx = c.esp + 0x1Cu;  // 001AE9C9 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EBF0, 0x001AE9D2);  // 001AE9CD call 0x0011EBF0
        goto loc_001AE9E2;  // 001AE9D2 jmp 0x001AE9E2
    }
    Push(c, 0x8331D4u);  // 001AE9D4 push 0x8331D4
    c.ecx = c.esp + 0x1Cu;  // 001AE9D9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EBC0, 0x001AE9E2);  // 001AE9DD call 0x0011EBC0
loc_001AE9E2:
    c.eax = R32(c.esp + 0x118u);  // 001AE9E2 mov eax, [esp+0x118]
    Push(c, 0x0u);  // 001AE9E9 push 0x00
    Push(c, 0x0u);  // 001AE9EB push 0x00
    Push(c, 0x0u);  // 001AE9ED push 0x00
    c.edx = c.esp + 0x24u;  // 001AE9EF lea edx, [esp+0x24]
    Push(c, c.edx);  // 001AE9F3 push edx
    Push(c, c.eax);  // 001AE9F4 push eax
    CallAt(c, R32(0x9221DCu), 0x001AE9FB);  // 001AE9F5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 001AE9FB add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 001AE9FE lea ecx, [esp+0x18]
    W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 001AEA02 mov byte ptr [esp+0x10C], 0x02
    CallAt(c, 0x0011D640, 0x001AEA0F);  // 001AEA0A call 0x0011D640
    goto loc_001ADA80;  // 001AEA0F jmp 0x001ADA80
loc_001AEA14:
    c.ecx = R32(c.esp + 0x118u);  // 001AEA14 mov ecx, [esp+0x118]
    Push(c, c.ecx);  // 001AEA1B push ecx
    CallAt(c, R32(0x92221Cu), 0x001AEA22);  // 001AEA1C call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 001AEA22 add esp, 0x04
    if (c.eax == 0) goto loc_001AEA57;  // 001AEA27 jz 0x001AEA57
    c.edx = R32(c.esp + 0x118u);  // 001AEA29 mov edx, [esp+0x118]
    Push(c, c.edx);  // 001AEA30 push edx
    CallAt(c, R32(0x922DC0u), 0x001AEA37);  // 001AEA31 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001AEA37 add esp, 0x04
    if (c.eax != 0x30880Bu) goto loc_001AEA57;  // 001AEA3F jnz 0x001AEA57
    c.eax = R32(c.esp + 0x118u);  // 001AEA41 mov eax, [esp+0x118]
    Push(c, 0xC1165808u);  // 001AEA48 push 0xC1165808
    Push(c, c.eax);  // 001AEA4D push eax
    CallAt(c, R32(0x922DC4u), 0x001AEA54);  // 001AEA4E call [0x00922DC4]
    c.esp = c.esp + 0x8u;  // 001AEA54 add esp, 0x08
loc_001AEA57:
    c.esi = R32(c.esp + 0x114u);  // 001AEA57 mov esi, [esp+0x114]
    c.ecx = c.esp + 0x1Cu;  // 001AEA5E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001AEA62 push ecx
    c.ecx = c.esi;  // 001AEA63 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x001AEA6A);  // 001AEA65 call 0x0011D5E0
    c.eax = R32(c.esp + 0x14u);  // 001AEA6A mov eax, [esp+0x14]
    c.eax = c.eax | 0x1u;  // 001AEA6E or eax, 0x01
    c.ecx = c.esp + 0x1Cu;  // 001AEA71 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 001AEA75 mov [esp+0x14], eax
    W8(c.esp + 0x10Cu, uint8_t(0x1u));  // 001AEA79 mov byte ptr [esp+0x10C], 0x01
    CallAt(c, 0x0011D640, 0x001AEA86);  // 001AEA81 call 0x0011D640
    c.ecx = c.esp + 0x124u;  // 001AEA86 lea ecx, [esp+0x124]
    W8(c.esp + 0x10Cu, uint8_t(0x0u));  // 001AEA8D mov byte ptr [esp+0x10C], 0x00
    CallAt(c, 0x0011D640, 0x001AEA9A);  // 001AEA95 call 0x0011D640
    c.ecx = R32(c.esp + 0x104u);  // 001AEA9A mov ecx, [esp+0x104]
    c.edi = Pop(c);  // 001AEAA1 pop edi
    c.eax = c.esi;  // 001AEAA2 mov eax, esi
    c.esi = Pop(c);  // 001AEAA4 pop esi
    c.ebp = Pop(c);  // 001AEAA5 pop ebp
    W32(c.fs_base, c.ecx);  // 001AEAA6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001AEAAD pop ebx
    c.esp = c.esp + 0x100u;  // 001AEAAE add esp, 0x100
    return Ret(c);  // 001AEAB4 ret
}

// BroScr_CoverAttack (001CBC70): (an actor, the anims to go out and back, a stance, the aim anims by direction) script thread: steps out of the corner cover, aims by the yaw to the enemy, shoots by the weapon kind while the enemy can be seen, and steps back
void BroScr_CoverAttack(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001CBC70 push 0xFFFFFFFF
    Push(c, 0x3717C5u);  // 001CBC72 push 0x3717C5
    c.eax = R32(c.fs_base);  // 001CBC77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001CBC7D push eax
    W32(c.fs_base, c.esp);  // 001CBC7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 001CBC85 sub esp, 0x18
    Push(c, c.ebx);  // 001CBC88 push ebx
    Push(c, c.ebp);  // 001CBC89 push ebp
    Push(c, c.esi);  // 001CBC8A push esi
    Push(c, c.edi);  // 001CBC8B push edi
    c.eax = c.esp + 0x1Cu;  // 001CBC8C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 001CBC90 push eax
    c.ecx = c.esp + 0x3Cu;  // 001CBC91 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, 0x0u);  // 001CBC95 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011F740, 0x001CBCA2);  // 001CBC9D call 0x0011F740
    c.ecx = R32(0x8CD7DCu);  // 001CBCA2 mov ecx, [0x008CD7DC]
    c.edx = R32(0x8CE448u);  // 001CBCA8 mov edx, [0x008CE448]
    c.esi = R32(c.esp + 0x38u);  // 001CBCAE mov esi, [esp+0x38]
    Push(c, 0x0u);  // 001CBCB2 push 0x00
    Push(c, 0x3F800000u);  // 001CBCB4 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 001CBCB9 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 001CBCBE push 0x3F800000
    Push(c, c.ecx);  // 001CBCC3 push ecx
    Push(c, c.edx);  // 001CBCC4 push edx
    Push(c, c.esi);  // 001CBCC5 push esi
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 001CBCC6 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9225C8u), 0x001CBCD1);  // 001CBCCB call [0x009225C8]
    c.eax = R32(0x8CE448u);  // 001CBCD1 mov eax, [0x008CE448]
    Push(c, 0x3E4CCCCDu);  // 001CBCD6 push 0x3E4CCCCD
    Push(c, c.eax);  // 001CBCDB push eax
    Push(c, c.esi);  // 001CBCDC push esi
    CallAt(c, R32(0x9225D4u), 0x001CBCE3);  // 001CBCDD call [0x009225D4]
    c.edi = R32(c.esp + 0x68u);  // 001CBCE3 mov edi, [esp+0x68]
    c.esp = c.esp + 0x28u;  // 001CBCE7 add esp, 0x28
    c.ecx = c.esp + 0x3Cu;  // 001CBCEA lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001CBCEE push ecx
    c.edx = c.edi + 0x24u;  // 001CBCEF lea edx, [edi+0x24]
    Push(c, c.edx);  // 001CBCF2 push edx
    c.eax = c.edi + 0x40u;  // 001CBCF3 lea eax, [edi+0x40]
    Push(c, c.eax);  // 001CBCF6 push eax
    c.eax = c.esp + 0x4Cu;  // 001CBCF7 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 001CBCFB push eax
    Push(c, c.ecx);  // 001CBCFC push ecx
    c.eax = c.esp;  // 001CBCFD mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001CBCFF mov [esp+0x34], esp
    Push(c, 0x1B6FE0u);  // 001CBD03 push 0x1B6FE0
    Push(c, 0x0u);  // 001CBD08 push 0x00
    Push(c, 0x0u);  // 001CBD0A push 0x00
    Push(c, 0x0u);  // 001CBD0C push 0x00
    Push(c, 0x0u);  // 001CBD0E push 0x00
    W32(c.esp + 0x68u, 0x281D9462u);  // 001CBD10 mov dword ptr [esp+0x68], 0x281D9462
    W32(c.eax, c.esi);  // 001CBD18 mov [eax], esi
    CallAt(c, 0x001E5000, 0x001CBD1F);  // 001CBD1A call 0x001E5000
    c.eax = R32(c.edi + 0x4Cu);  // 001CBD1F mov eax, [edi+0x4C]
    c.ebp = R32(c.edi + 0x50u);  // 001CBD22 mov ebp, [edi+0x50]
    c.ebx = R32(c.edi + 0x54u);  // 001CBD25 mov ebx, [edi+0x54]
    Push(c, 0x0u);  // 001CBD28 push 0x00
    Push(c, 0x3F800000u);  // 001CBD2A push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001CBD2F push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001CBD34 push 0x3F800000
    Push(c, c.eax);  // 001CBD39 push eax
    Push(c, c.esi);  // 001CBD3A push esi
    CallAt(c, R32(0x9225D8u), 0x001CBD41);  // 001CBD3B call [0x009225D8]
    c.esp = c.esp + 0x40u;  // 001CBD41 add esp, 0x40
    Push(c, 0x0u);  // 001CBD44 push 0x00
    Push(c, 0x3F800000u);  // 001CBD46 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001CBD4B push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001CBD50 push 0x3F800000
    Push(c, c.ebp);  // 001CBD55 push ebp
    Push(c, 0x54E3B2B6u);  // 001CBD56 push 0x54E3B2B6
    Push(c, c.esi);  // 001CBD5B push esi
    CallAt(c, R32(0x9225E0u), 0x001CBD62);  // 001CBD5C call [0x009225E0]
    Push(c, 0x0u);  // 001CBD62 push 0x00
    Push(c, 0x3F800000u);  // 001CBD64 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001CBD69 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001CBD6E push 0x3F800000
    Push(c, c.ebx);  // 001CBD73 push ebx
    Push(c, c.esi);  // 001CBD74 push esi
    CallAt(c, R32(0x9225D8u), 0x001CBD7B);  // 001CBD75 call [0x009225D8]
    c.esp = c.esp + 0x30u;  // 001CBD7B add esp, 0x30
    c.ecx = c.esp;  // 001CBD7E mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 001CBD80 mov [esp+0x44], esp
    Push(c, 0x922E90u);  // 001CBD84 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001CBD8E);  // 001CBD89 call 0x0011D5E0
    c.eax = 0x54E3B2B6u;  // 001CBD8E mov eax, 0x54E3B2B6
    Push(c, 0x0u);  // 001CBD93 push 0x00
    Push(c, c.eax);  // 001CBD95 push eax
    Push(c, c.ecx);  // 001CBD96 push ecx
    c.eax = c.esp;  // 001CBD97 mov eax, esp
    c.ecx = c.esp + 0x50u;  // 001CBD99 lea ecx, [esp+0x50]
    W32(c.esp + 0x30u, c.esp);  // 001CBD9D mov [esp+0x30], esp
    Push(c, c.ecx);  // 001CBDA1 push ecx
    W32(c.eax, c.esi);  // 001CBDA2 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001CBDA9);  // 001CBDA4 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001CBDA9 add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 001CBDAC lea ecx, [esp+0x40]
    CallAt(c, 0x0011D640, 0x001CBDB5);  // 001CBDB0 call 0x0011D640
    Push(c, c.esi);  // 001CBDB5 push esi
    CallAt(c, 0x0011DB20, 0x001CBDBB);  // 001CBDB6 call 0x0011DB20
    c.ebp = c.eax;  // 001CBDBB mov ebp, eax
    c.esp = c.esp + 0x4u;  // 001CBDBD add esp, 0x04
    if (c.ebp == 0) {  // 001CBDC2 jnz 0x001CBDC9
        c.ebp = 0x922E94u;  // 001CBDC4 mov ebp, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001CBDC9 push 0x764918AE
    c.ecx = c.ebp;  // 001CBDCE mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x001CBDD5);  // 001CBDD0 call 0x0011DB70
    if (c.eax == 0) {  // 001CBDD7 jnz 0x001CBDEB
        c.eax = R32(0x922EB4u);  // 001CBDD9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001CBDDE push eax
        Push(c, 0x764918AEu);  // 001CBDDF push 0x764918AE
        c.ecx = c.ebp;  // 001CBDE4 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x001CBDEB);  // 001CBDE6 call 0x0011EA10
    }
    W32(c.eax, 0xC4A729A7u);  // 001CBDEB mov dword ptr [eax], 0xC4A729A7
    c.edx = R32(0x922EFCu);  // 001CBDF1 mov edx, [0x00922EFC]
    c.edx = c.edx + 0x194u;  // 001CBDF7 add edx, 0x194
    Push(c, c.edx);  // 001CBDFD push edx
    c.ecx = c.esp + 0x44u;  // 001CBDFE lea ecx, [esp+0x44]
    CallAt(c, 0x0011D5E0, 0x001CBE07);  // 001CBE02 call 0x0011D5E0
    c.ecx = c.esp + 0x40u;  // 001CBE07 lea ecx, [esp+0x40]
    CallAt(c, 0x0011D640, 0x001CBE10);  // 001CBE0B call 0x0011D640
    c.eax = R32(c.edi + 0x70u);  // 001CBE10 mov eax, [edi+0x70]
    Push(c, 0x1u);  // 001CBE13 push 0x01
    Push(c, 0x0u);  // 001CBE15 push 0x00
    Push(c, 0x3DCCCCCDu);  // 001CBE17 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001CBE1C push 0x3F800000
    Push(c, c.eax);  // 001CBE21 push eax
    Push(c, c.esi);  // 001CBE22 push esi
    CallAt(c, R32(0x9225D8u), 0x001CBE29);  // 001CBE23 call [0x009225D8]
    c.eax = R32(c.edi + 0x74u);  // 001CBE29 mov eax, [edi+0x74]
    Push(c, 0x1u);  // 001CBE2C push 0x01
    Push(c, 0x0u);  // 001CBE2E push 0x00
    Push(c, 0x3DCCCCCDu);  // 001CBE30 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001CBE35 push 0x3F800000
    Push(c, c.eax);  // 001CBE3A push eax
    Push(c, c.esi);  // 001CBE3B push esi
    CallAt(c, R32(0x9225D8u), 0x001CBE42);  // 001CBE3C call [0x009225D8]
    c.eax = R32(c.edi + 0x78u);  // 001CBE42 mov eax, [edi+0x78]
    Push(c, 0x1u);  // 001CBE45 push 0x01
    Push(c, 0x0u);  // 001CBE47 push 0x00
    Push(c, 0x3DCCCCCDu);  // 001CBE49 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001CBE4E push 0x3F800000
    Push(c, c.eax);  // 001CBE53 push eax
    Push(c, c.esi);  // 001CBE54 push esi
    CallAt(c, R32(0x9225D8u), 0x001CBE5B);  // 001CBE55 call [0x009225D8]
    c.esp = c.esp + 0x48u;  // 001CBE5B add esp, 0x48
    Push(c, 0x3DCCCCCDu);  // 001CBE5E push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x001CBE68);  // 001CBE63 call 0x0011E4F0
    Push(c, 0xCu);  // 001CBE68 push 0x0C
    CallAt(c, R32(0x922928u), 0x001CBE70);  // 001CBE6A call [0x00922928]
    c.esp = c.esp + 0x8u;  // 001CBE70 add esp, 0x08
    if (c.eax != 0) {  // 001CBE75 jz 0x001CBE89
        W32(c.eax, 0x7F5BA0u);  // 001CBE77 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1BFE70u);  // 001CBE7D mov dword ptr [eax+0x04], 0x1BFE70
        W32(c.eax + 0x8u, c.esi);  // 001CBE84 mov [eax+0x08], esi
        goto loc_001CBE8B;  // 001CBE87 jmp 0x001CBE8B
    }
    c.eax = 0u;  // 001CBE89 xor eax, eax
loc_001CBE8B:
    Push(c, 0x0u);  // 001CBE8B push 0x00
    Push(c, c.eax);  // 001CBE8D push eax
    Push(c, c.esi);  // 001CBE8E push esi
    Push(c, 0x0u);  // 001CBE8F push 0x00
    Push(c, 0x0u);  // 001CBE91 push 0x00
    Push(c, 0x0u);  // 001CBE93 push 0x00
    CallAt(c, R32(0x922168u), 0x001CBE9B);  // 001CBE95 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001CBE9B add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x001CBEA4);  // 001CBE9E call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001CBEA6 jz 0x001CBEB2
        Push(c, 0x0u);  // 001CBEA8 push 0x00
        CallAt(c, 0x0011E540, 0x001CBEAF);  // 001CBEAA call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001CBEAF add esp, 0x04
    }
    c.eax = c.esp + 0x40u;  // 001CBEB2 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001CBEB6 push eax
    c.ecx = c.esp + 0x3Cu;  // 001CBEB7 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011B2D0, 0x001CBEC0);  // 001CBEBB call 0x0011B2D0
    Push(c, 0x832084u);  // 001CBEC0 push 0x832084
    Push(c, c.eax);  // 001CBEC5 push eax
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 001CBEC6 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D7C0, 0x001CBED0);  // 001CBECB call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001CBED0 add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 001CBED3 lea ecx, [esp+0x40]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001CBED7 mov bl, al
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 001CBED9 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x001CBEE3);  // 001CBEDE call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001CBEE5 jz 0x001CBEF9
        c.ecx = R32(0x922EFCu);  // 001CBEE7 mov ecx, [0x00922EFC]
        c.edx = R32(c.ecx + 0x15Cu);  // 001CBEED mov edx, [ecx+0x15C]
        W32(c.esp + 0x40u, c.edx);  // 001CBEF3 mov [esp+0x40], edx
        goto loc_001CBF4B;  // 001CBEF7 jmp 0x001CBF4B
    }
    c.eax = c.esp + 0x40u;  // 001CBEF9 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001CBEFD push eax
    c.ecx = c.esp + 0x3Cu;  // 001CBEFE lea ecx, [esp+0x3C]
    CallAt(c, 0x0011B2D0, 0x001CBF07);  // 001CBF02 call 0x0011B2D0
    Push(c, 0x83208Cu);  // 001CBF07 push 0x83208C
    Push(c, c.eax);  // 001CBF0C push eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 001CBF0D mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D7C0, 0x001CBF17);  // 001CBF12 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001CBF17 add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 001CBF1A lea ecx, [esp+0x40]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001CBF1E mov bl, al
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 001CBF20 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x001CBF2A);  // 001CBF25 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001CBF2C jz 0x001CBF3D
        c.ecx = R32(0x922EFCu);  // 001CBF2E mov ecx, [0x00922EFC]
        c.edx = R32(c.ecx + 0x54u);  // 001CBF34 mov edx, [ecx+0x54]
        W32(c.esp + 0x40u, c.edx);  // 001CBF37 mov [esp+0x40], edx
        goto loc_001CBF4B;  // 001CBF3B jmp 0x001CBF4B
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 001CBF3D movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001CBF45 movss [esp+0x40], xmm0
loc_001CBF4B:
    Push(c, c.ecx);  // 001CBF4B push ecx
    c.eax = c.esp;  // 001CBF4C mov eax, esp
    W32(c.eax, c.esi);  // 001CBF4E mov [eax], esi
    c.eax = c.esp + 0x1Cu;  // 001CBF50 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 001CBF54 push eax
    CallAt(c, 0x001A1040, 0x001CBF5A);  // 001CBF55 call 0x001A1040
    c.edx = R32(c.esp + 0x20u);  // 001CBF5A mov edx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 001CBF5E add esp, 0x08
    SetLow8(c.eax, (c.edx == 0x315AEFu) ? 1u : 0u);  // 001CBF67 setz al
    if ((c.eax & 0xFF) == 0) goto loc_001CC2F1;  // 001CBF6C jz 0x001CC2F1
    Push(c, 0x9u);  // 001CBF72 push 0x09
    CallAt(c, R32(0x92222Cu), 0x001CBF7A);  // 001CBF74 call [0x0092222C]
    c.eax = c.eax + 0x7u;  // 001CBF7A add eax, 0x07
    Push(c, 0x2u);  // 001CBF7D push 0x02
    W32(c.esp + 0x1Cu, c.eax);  // 001CBF7F mov [esp+0x1C], eax
    CallAt(c, R32(0x92222Cu), 0x001CBF89);  // 001CBF83 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001CBF89 add esp, 0x04
    c.ebx = c.eax;  // 001CBF8C mov ebx, eax
    W32(c.esp + 0x3Cu, c.esp);  // 001CBF8E mov [esp+0x3C], esp
    c.eax = c.esp;  // 001CBF92 mov eax, esp
    c.ecx = c.esp + 0x3Cu;  // 001CBF94 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001CBF98 push ecx
    c.ebx = c.ebx + 0x3u;  // 001CBF99 add ebx, 0x03
    W32(c.eax, c.esi);  // 001CBF9C mov [eax], esi
    CallAt(c, 0x001A27D0, 0x001CBFA3);  // 001CBF9E call 0x001A27D0
    c.edx = R32(0x922EBCu);  // 001CBFA3 mov edx, [0x00922EBC]
    c.ebp = R32(c.eax);  // 001CBFA9 mov ebp, [eax]
    c.esp = c.esp + 0x8u;  // 001CBFAB add esp, 0x08
    Push(c, c.edx);  // 001CBFAE push edx
    Push(c, c.ecx);  // 001CBFAF push ecx
    c.eax = c.esp;  // 001CBFB0 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001CBFB2 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001CBFB6 mov [eax], esi
    c.eax = c.esp + 0x40u;  // 001CBFB8 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001CBFBC push eax
    CallAt(c, 0x001C4360, 0x001CBFC2);  // 001CBFBD call 0x001C4360
    c.eax = R32(c.eax);  // 001CBFC2 mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 001CBFC4 add esp, 0x0C
    if (c.eax == 0) goto loc_001CC0F5;  // 001CBFC9 jz 0x001CC0F5
    LoadSS(c, 0, R32(0x83EBF8u));  // 001CBFCF movss xmm0, dword ptr [0x0083EBF8]
    Push(c, c.ebp);  // 001CBFD7 push ebp
    Push(c, c.ecx);  // 001CBFD8 push ecx
    c.eax = c.esp;  // 001CBFD9 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CBFDB movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 001CBFDF movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x40u, c.esp);  // 001CBFE7 mov [esp+0x40], esp
    Push(c, c.ecx);  // 001CBFEB push ecx
    c.eax = c.esp;  // 001CBFEC mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CBFEE movss [eax], xmm0
    c.edx = R32(c.edi + 0x64u);  // 001CBFF2 mov edx, [edi+0x64]
    W32(c.esp + 0x44u, c.esp);  // 001CBFF5 mov [esp+0x44], esp
    c.esp = c.esp - 0xCu;  // 001CBFF9 sub esp, 0x0C
    c.ecx = c.esp;  // 001CBFFC mov ecx, esp
    W32(c.ecx, c.edx);  // 001CBFFE mov [ecx], edx
    c.edx = R32(c.edi + 0x68u);  // 001CC000 mov edx, [edi+0x68]
    c.eax = 0x54E3B2B6u;  // 001CC003 mov eax, 0x54E3B2B6
    W32(c.ecx + 0x4u, c.edx);  // 001CC008 mov [ecx+0x04], edx
    c.edx = R32(c.edi + 0x6Cu);  // 001CC00B mov edx, [edi+0x6C]
    Push(c, c.eax);  // 001CC00E push eax
    Push(c, c.ecx);  // 001CC00F push ecx
    c.eax = c.esp;  // 001CC010 mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 001CC012 mov [ecx+0x08], edx
    W32(c.esp + 0x58u, c.esp);  // 001CC015 mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 001CC019 mov [eax], esi
    CallAt(c, 0x00183220, 0x001CC020);  // 001CC01B call 0x00183220
    c.esp = c.esp + 0x1Cu;  // 001CC020 add esp, 0x1C
    c.eax = c.esp;  // 001CC023 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001CC025 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001CC029 mov [eax], esi
    CallAt(c, 0x001905D0, 0x001CC030);  // 001CC02B call 0x001905D0
    c.eax = R32(c.eax);  // 001CC030 mov eax, [eax]
    c.ecx = 0u;  // 001CC032 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001CC034 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 001CC039 setl cl
    c.eax = c.ecx;  // 001CC03C mov eax, ecx
    if (c.eax != 0) {  // 001CC040 jz 0x001CC057
        Push(c, c.ecx);  // 001CC042 push ecx
        c.eax = c.esp;  // 001CC043 mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 001CC045 mov [esp+0x3C], esp
        W32(c.eax, c.esi);  // 001CC049 mov [eax], esi
        CallAt(c, 0x001905D0, 0x001CC050);  // 001CC04B call 0x001905D0
        c.eax = R32(c.eax);  // 001CC050 mov eax, [eax]
        c.esp = c.esp + 0x4u;  // 001CC052 add esp, 0x04
        goto loc_001CC059;  // 001CC055 jmp 0x001CC059
    }
    c.eax = c.ebx;  // 001CC057 mov eax, ebx
loc_001CC059:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001CC059 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBF8u));  // 001CC05D mulss xmm0, [0x0083EBF8]
    W32(c.esp + 0x38u, c.eax);  // 001CC065 mov [esp+0x38], eax
    c.edx = c.esp + 0x18u;  // 001CC069 lea edx, [esp+0x18]
    Push(c, c.edx);  // 001CC06D push edx
    c.eax = c.esp + 0x24u;  // 001CC06E lea eax, [esp+0x24]
    Push(c, c.eax);  // 001CC072 push eax
    Push(c, c.ecx);  // 001CC073 push ecx
    c.eax = c.esp;  // 001CC074 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001CC076 mov [esp+0x30], esp
    Push(c, 0x18C6A0u);  // 001CC07A push 0x18C6A0
    Push(c, 0x0u);  // 001CC07F push 0x00
    Push(c, 0x0u);  // 001CC081 push 0x00
    W32(c.esp + 0x30u, c.ebp);  // 001CC083 mov [esp+0x30], ebp
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x30u);  // 001CC087 divss xmm0, [esp+0x30]
    Push(c, 0x0u);  // 001CC08D push 0x00
    Push(c, 0x0u);  // 001CC08F push 0x00
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001CC091 movss [esp+0x38], xmm0
    W32(c.esp + 0x40u, 0x36F77B94u);  // 001CC097 mov dword ptr [esp+0x40], 0x36F77B94
    W32(c.eax, c.esi);  // 001CC09F mov [eax], esi
    CallAt(c, 0x001E4DC0, 0x001CC0A6);  // 001CC0A1 call 0x001E4DC0
    c.esp = c.esp + 0x20u;  // 001CC0A6 add esp, 0x20
    c.ecx = c.esp + 0x40u;  // 001CC0A9 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001CC0AD push ecx
    c.edx = c.esp + 0x3Cu;  // 001CC0AE lea edx, [esp+0x3C]
    Push(c, c.edx);  // 001CC0B2 push edx
    c.eax = c.esp + 0x28u;  // 001CC0B3 lea eax, [esp+0x28]
    Push(c, c.eax);  // 001CC0B7 push eax
    Push(c, c.ecx);  // 001CC0B8 push ecx
    c.eax = c.esp;  // 001CC0B9 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001CC0BB mov [esp+0x34], esp
    Push(c, 0x19DA60u);  // 001CC0BF push 0x19DA60
    Push(c, 0x0u);  // 001CC0C4 push 0x00
    Push(c, 0x0u);  // 001CC0C6 push 0x00
    Push(c, 0x0u);  // 001CC0C8 push 0x00
    Push(c, 0x0u);  // 001CC0CA push 0x00
    W32(c.esp + 0x44u, 0x36F77B94u);  // 001CC0CC mov dword ptr [esp+0x44], 0x36F77B94
    W32(c.eax, c.esi);  // 001CC0D4 mov [eax], esi
    CallAt(c, 0x001E5080, 0x001CC0DB);  // 001CC0D6 call 0x001E5080
    c.esp = c.esp + 0x24u;  // 001CC0DB add esp, 0x24
    c.eax = 0x36F77B94u;  // 001CC0DE mov eax, 0x36F77B94
    Push(c, c.eax);  // 001CC0E3 push eax
    Push(c, c.ecx);  // 001CC0E4 push ecx
    c.eax = c.esp;  // 001CC0E5 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001CC0E7 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001CC0EB mov [eax], esi
    CallAt(c, 0x0011E570, 0x001CC0F2);  // 001CC0ED call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001CC0F2 add esp, 0x08
loc_001CC0F5:
    Push(c, c.esi);  // 001CC0F5 push esi
    CallAt(c, 0x0011DB20, 0x001CC0FB);  // 001CC0F6 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001CC0FB add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x38u, c.eax);  // 001CC100 mov [esp+0x38], eax
    if (ua == 0) {  // 001CC104 jnz 0x001CC112
        W32(c.esp + 0x38u, 0x922E94u);  // 001CC106 mov dword ptr [esp+0x38], 0x922E94
        c.eax = R32(c.esp + 0x38u);  // 001CC10E mov eax, [esp+0x38]
    }
    Push(c, 0xFEDDBEAu);  // 001CC112 push 0xFEDDBEA
    c.ecx = c.eax;  // 001CC117 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001CC11E);  // 001CC119 call 0x0011DB70
    if (c.eax == 0) {  // 001CC120 jnz 0x001CC136
        c.eax = R32(0x922EC0u);  // 001CC122 mov eax, [0x00922EC0]
        c.ecx = R32(c.esp + 0x38u);  // 001CC127 mov ecx, [esp+0x38]
        Push(c, c.eax);  // 001CC12B push eax
        Push(c, 0xFEDDBEAu);  // 001CC12C push 0xFEDDBEA
        CallAt(c, 0x0011EA10, 0x001CC136);  // 001CC131 call 0x0011EA10
    }
    if (int32_t(R32(c.eax)) <= int32_t(0x0u)) goto loc_001CC495;  // 001CC139 jle 0x001CC495
    Push(c, c.ecx);  // 001CC13F push ecx
    c.ecx = c.esp;  // 001CC140 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001CC142 mov [esp+0x3C], esp
    Push(c, 0x8268F0u);  // 001CC146 push 0x8268F0
    CallAt(c, 0x0011EB50, 0x001CC150);  // 001CC14B call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 001CC150 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ecx);  // 001CC158 push ecx
    c.eax = c.esp;  // 001CC159 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CC15B movss [eax], xmm0
    c.edx = R32(c.edi + 0x58u);  // 001CC15F mov edx, [edi+0x58]
    c.eax = R32(c.edi + 0x5Cu);  // 001CC162 mov eax, [edi+0x5C]
    W32(c.esp + 0x40u, c.esp);  // 001CC165 mov [esp+0x40], esp
    c.esp = c.esp - 0xCu;  // 001CC169 sub esp, 0x0C
    c.ecx = c.esp;  // 001CC16C mov ecx, esp
    W32(c.ecx, c.edx);  // 001CC16E mov [ecx], edx
    c.edx = R32(c.edi + 0x60u);  // 001CC170 mov edx, [edi+0x60]
    W32(c.ecx + 0x4u, c.eax);  // 001CC173 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 001CC176 push ecx
    c.eax = c.esp;  // 001CC177 mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 001CC179 mov [ecx+0x08], edx
    W32(c.esp + 0x50u, c.esp);  // 001CC17C mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 001CC180 mov [eax], esi
    CallAt(c, 0x001C6EA0, 0x001CC187);  // 001CC182 call 0x001C6EA0
    Push(c, c.esi);  // 001CC187 push esi
    CallAt(c, R32(0x92271Cu), 0x001CC18E);  // 001CC188 call [0x0092271C]
    c.esp = c.esp + 0x1Cu;  // 001CC18E add esp, 0x1C
    if (c.eax != 0) goto loc_001CC840;  // 001CC193 jnz 0x001CC840
    c.eax = R32(0x922EBCu);  // 001CC199 mov eax, [0x00922EBC]
    Push(c, c.eax);  // 001CC19E push eax
    Push(c, c.ecx);  // 001CC19F push ecx
    W32(c.esp + 0x40u, c.esp);  // 001CC1A0 mov [esp+0x40], esp
    c.eax = c.esp;  // 001CC1A4 mov eax, esp
    c.ecx = c.esp + 0x40u;  // 001CC1A6 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001CC1AA push ecx
    W32(c.eax, c.esi);  // 001CC1AB mov [eax], esi
    CallAt(c, 0x001C4360, 0x001CC1B2);  // 001CC1AD call 0x001C4360
    c.ecx = R32(c.eax);  // 001CC1B2 mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 001CC1B4 add esp, 0x0C
    if (c.ecx == 0) goto loc_001CC840;  // 001CC1B9 jz 0x001CC840
    LoadSS(c, 0, R32(0x83EBF8u));  // 001CC1BF movss xmm0, dword ptr [0x0083EBF8]
    Push(c, c.ebp);  // 001CC1C7 push ebp
    Push(c, c.ecx);  // 001CC1C8 push ecx
    c.eax = c.esp;  // 001CC1C9 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CC1CB movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 001CC1CF movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x40u, c.esp);  // 001CC1D7 mov [esp+0x40], esp
    Push(c, c.ecx);  // 001CC1DB push ecx
    c.eax = c.esp;  // 001CC1DC mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CC1DE movss [eax], xmm0
    c.ecx = R32(c.edi + 0x64u);  // 001CC1E2 mov ecx, [edi+0x64]
    W32(c.esp + 0x44u, c.esp);  // 001CC1E5 mov [esp+0x44], esp
    c.esp = c.esp - 0xCu;  // 001CC1E9 sub esp, 0x0C
    c.edx = c.esp;  // 001CC1EC mov edx, esp
    W32(c.edx, c.ecx);  // 001CC1EE mov [edx], ecx
    c.ecx = R32(c.edi + 0x68u);  // 001CC1F0 mov ecx, [edi+0x68]
    c.eax = 0x54E3B2B6u;  // 001CC1F3 mov eax, 0x54E3B2B6
    W32(c.edx + 0x4u, c.ecx);  // 001CC1F8 mov [edx+0x04], ecx
    c.ecx = R32(c.edi + 0x6Cu);  // 001CC1FB mov ecx, [edi+0x6C]
    Push(c, c.eax);  // 001CC1FE push eax
    Push(c, c.ecx);  // 001CC1FF push ecx
    c.eax = c.esp;  // 001CC200 mov eax, esp
    W32(c.edx + 0x8u, c.ecx);  // 001CC202 mov [edx+0x08], ecx
    W32(c.esp + 0x58u, c.esp);  // 001CC205 mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 001CC209 mov [eax], esi
    CallAt(c, 0x00183220, 0x001CC210);  // 001CC20B call 0x00183220
    c.esp = c.esp + 0x1Cu;  // 001CC210 add esp, 0x1C
    c.eax = c.esp;  // 001CC213 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001CC215 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001CC219 mov [eax], esi
    CallAt(c, 0x001905D0, 0x001CC220);  // 001CC21B call 0x001905D0
    c.ecx = R32(c.esp + 0x18u);  // 001CC220 mov ecx, [esp+0x18]
    c.eax = R32(c.eax);  // 001CC224 mov eax, [eax]
    c.edx = 0u;  // 001CC226 xor edx, edx
    c.ecx = c.ecx - c.ebx;  // 001CC228 sub ecx, ebx
    c.esp = c.esp + 0x4u;  // 001CC22A add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 001CC22F setl dl
    c.eax = c.edx;  // 001CC232 mov eax, edx
    if (c.eax != 0) {  // 001CC236 jz 0x001CC24B
        Push(c, c.ecx);  // 001CC238 push ecx
        c.eax = c.esp;  // 001CC239 mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 001CC23B mov [esp+0x3C], esp
        W32(c.eax, c.esi);  // 001CC23F mov [eax], esi
        CallAt(c, 0x001905D0, 0x001CC246);  // 001CC241 call 0x001905D0
        c.ecx = R32(c.eax);  // 001CC246 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001CC248 add esp, 0x04
    }
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 001CC24B cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBF8u));  // 001CC24F mulss xmm0, [0x0083EBF8]
    c.eax = c.esp + 0x18u;  // 001CC257 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001CC25B push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 001CC25C mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x44u;  // 001CC260 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 001CC264 push ecx
    Push(c, c.ecx);  // 001CC265 push ecx
    c.eax = c.esp;  // 001CC266 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001CC268 mov [esp+0x30], esp
    Push(c, 0x18C6A0u);  // 001CC26C push 0x18C6A0
    Push(c, 0x0u);  // 001CC271 push 0x00
    Push(c, 0x0u);  // 001CC273 push 0x00
    W32(c.esp + 0x58u, c.ebp);  // 001CC275 mov [esp+0x58], ebp
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x58u);  // 001CC279 divss xmm0, [esp+0x58]
    Push(c, 0x0u);  // 001CC27F push 0x00
    c.ebx = 0x36F77B94u;  // 001CC281 mov ebx, 0x36F77B94
    Push(c, 0x0u);  // 001CC286 push 0x00
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001CC288 movss [esp+0x38], xmm0
    W32(c.esp + 0x60u, c.ebx);  // 001CC28E mov [esp+0x60], ebx
    W32(c.eax, c.esi);  // 001CC292 mov [eax], esi
    CallAt(c, 0x001E4DC0, 0x001CC299);  // 001CC294 call 0x001E4DC0
    LoadSS(c, 0, R32(0x83EB20u));  // 001CC299 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x20u;  // 001CC2A1 add esp, 0x20
    c.edx = c.esp + 0x40u;  // 001CC2A4 lea edx, [esp+0x40]
    Push(c, c.edx);  // 001CC2A8 push edx
    c.eax = c.esp + 0x3Cu;  // 001CC2A9 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 001CC2AD push eax
    c.ecx = c.esp + 0x28u;  // 001CC2AE lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 001CC2B2 push ecx
    Push(c, c.ecx);  // 001CC2B3 push ecx
    c.eax = c.esp;  // 001CC2B4 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001CC2B6 mov [esp+0x34], esp
    Push(c, 0x19DA60u);  // 001CC2BA push 0x19DA60
    Push(c, 0x0u);  // 001CC2BF push 0x00
    Push(c, 0x0u);  // 001CC2C1 push 0x00
    Push(c, 0x0u);  // 001CC2C3 push 0x00
    Push(c, 0x0u);  // 001CC2C5 push 0x00
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 001CC2C7 movss [esp+0x64], xmm0
    W32(c.esp + 0x44u, c.ebx);  // 001CC2CD mov [esp+0x44], ebx
    W32(c.eax, c.esi);  // 001CC2D1 mov [eax], esi
    CallAt(c, 0x001E5080, 0x001CC2D8);  // 001CC2D3 call 0x001E5080
    c.esp = c.esp + 0x24u;  // 001CC2D8 add esp, 0x24
    c.eax = c.ebx;  // 001CC2DB mov eax, ebx
    Push(c, c.eax);  // 001CC2DD push eax
    Push(c, c.ecx);  // 001CC2DE push ecx
    c.eax = c.esp;  // 001CC2DF mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001CC2E1 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001CC2E5 mov [eax], esi
    CallAt(c, 0x0011E570, 0x001CC2EC);  // 001CC2E7 call 0x0011E570
    goto loc_001CC83D;  // 001CC2EC jmp 0x001CC83D
loc_001CC2F1:
    Push(c, c.ecx);  // 001CC2F1 push ecx
    c.eax = c.esp;  // 001CC2F2 mov eax, esp
    c.edx = c.esp + 0x24u;  // 001CC2F4 lea edx, [esp+0x24]
    Push(c, c.edx);  // 001CC2F8 push edx
    W32(c.eax, c.esi);  // 001CC2F9 mov [eax], esi
    CallAt(c, 0x001A1040, 0x001CC300);  // 001CC2FB call 0x001A1040
    c.edx = R32(c.esp + 0x28u);  // 001CC300 mov edx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 001CC304 add esp, 0x08
    SetLow8(c.eax, (c.edx == 0x3819C9u) ? 1u : 0u);  // 001CC30D setz al
    if ((c.eax & 0xFF) == 0) goto loc_001CC697;  // 001CC312 jz 0x001CC697
    Push(c, 0x4u);  // 001CC318 push 0x04
    CallAt(c, R32(0x92222Cu), 0x001CC320);  // 001CC31A call [0x0092222C]
    c.ebp = c.eax;  // 001CC320 mov ebp, eax
    c.ebp = c.ebp + 0x3u;  // 001CC322 add ebp, 0x03
    c.eax = c.ebp - 0x2u;  // 001CC325 lea eax, [ebp-0x02]
    Push(c, c.eax);  // 001CC328 push eax
    W32(c.esp + 0x1Cu, c.ebp);  // 001CC329 mov [esp+0x1C], ebp
    CallAt(c, R32(0x92222Cu), 0x001CC333);  // 001CC32D call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001CC333 add esp, 0x04
    W32(c.esp + 0x3Cu, c.eax);  // 001CC336 mov [esp+0x3C], eax
    c.eax = c.esp;  // 001CC33A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001CC33C mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001CC340 mov [eax], esi
    c.eax = c.esp + 0x28u;  // 001CC342 lea eax, [esp+0x28]
    Push(c, c.eax);  // 001CC346 push eax
    CallAt(c, 0x001A2840, 0x001CC34C);  // 001CC347 call 0x001A2840
    c.ecx = R32(c.eax);  // 001CC34C mov ecx, [eax]
    c.edx = R32(0x922EBCu);  // 001CC34E mov edx, [0x00922EBC]
    c.esp = c.esp + 0x8u;  // 001CC354 add esp, 0x08
    Push(c, c.edx);  // 001CC357 push edx
    Push(c, c.ecx);  // 001CC358 push ecx
    c.eax = c.esp;  // 001CC359 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001CC35B mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001CC35F mov [eax], esi
    c.eax = c.esp + 0x2Cu;  // 001CC361 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 001CC365 push eax
    W32(c.esp + 0x24u, c.ecx);  // 001CC366 mov [esp+0x24], ecx
    CallAt(c, 0x001C4360, 0x001CC36F);  // 001CC36A call 0x001C4360
    c.ecx = R32(c.eax);  // 001CC36F mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 001CC371 add esp, 0x0C
    if (c.ecx == 0) goto loc_001CC45A;  // 001CC376 jz 0x001CC45A
    c.edx = R32(c.esp + 0x38u);  // 001CC37C mov edx, [esp+0x38]
    c.eax = 0u;  // 001CC380 xor eax, eax
    c.ebx = 0u;  // 001CC382 xor ebx, ebx
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 001CC386 setnle al
    if (c.eax == 0) goto loc_001CC45A;  // 001CC38B jz 0x001CC45A
loc_001CC391:
    Push(c, c.ecx);  // 001CC391 push ecx
    c.eax = c.esp;  // 001CC392 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001CC394 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001CC398 mov [eax], esi
    CallAt(c, 0x001905D0, 0x001CC39F);  // 001CC39A call 0x001905D0
    c.ecx = R32(c.eax);  // 001CC39F mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001CC3A1 add esp, 0x04
    if (int32_t(c.ecx) <= 0) goto loc_001CC45A;  // 001CC3A6 jle 0x001CC45A
    LoadSS(c, 0, R32(0x83EB20u));  // 001CC3AC movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(0x83EBF8u));  // 001CC3B4 movss xmm1, dword ptr [0x0083EBF8]
    Push(c, c.ecx);  // 001CC3BC push ecx
    c.eax = c.esp;  // 001CC3BD mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CC3BF movss [eax], xmm0
    W32(c.esp + 0x28u, c.esp);  // 001CC3C3 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001CC3C7 push ecx
    c.eax = c.esp;  // 001CC3C8 mov eax, esp
    W32(c.eax, c.xmm[1].u[0]);  // 001CC3CA movss [eax], xmm1
    W32(c.esp + 0x2Cu, c.esp);  // 001CC3CE mov [esp+0x2C], esp
    Push(c, c.ecx);  // 001CC3D2 push ecx
    c.eax = c.esp;  // 001CC3D3 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CC3D5 movss [eax], xmm0
    c.edx = R32(c.edi + 0x70u);  // 001CC3D9 mov edx, [edi+0x70]
    W32(c.esp + 0x30u, c.esp);  // 001CC3DC mov [esp+0x30], esp
    c.esp = c.esp - 0xCu;  // 001CC3E0 sub esp, 0x0C
    c.ecx = c.esp;  // 001CC3E3 mov ecx, esp
    W32(c.ecx, c.edx);  // 001CC3E5 mov [ecx], edx
    c.edx = R32(c.edi + 0x74u);  // 001CC3E7 mov edx, [edi+0x74]
    c.eax = 0x5F978625u;  // 001CC3EA mov eax, 0x5F978625
    W32(c.ecx + 0x4u, c.edx);  // 001CC3EF mov [ecx+0x04], edx
    c.edx = R32(c.edi + 0x78u);  // 001CC3F2 mov edx, [edi+0x78]
    Push(c, c.eax);  // 001CC3F5 push eax
    Push(c, c.ecx);  // 001CC3F6 push ecx
    c.eax = c.esp;  // 001CC3F7 mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 001CC3F9 mov [ecx+0x08], edx
    W32(c.esp + 0x44u, c.esp);  // 001CC3FC mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 001CC400 mov [eax], esi
    CallAt(c, 0x00183220, 0x001CC407);  // 001CC402 call 0x00183220
    c.eax = R32(c.esp + 0x60u);  // 001CC407 mov eax, [esp+0x60]
    Push(c, c.eax);  // 001CC40B push eax
    Push(c, c.esi);  // 001CC40C push esi
    CallAt(c, R32(0x92269Cu), 0x001CC413);  // 001CC40D call [0x0092269C]
    c.esp = c.esp + 0x24u;  // 001CC413 add esp, 0x24
    c.eax = c.esp;  // 001CC416 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001CC418 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001CC41C mov [eax], esi
    CallAt(c, 0x001905D0, 0x001CC423);  // 001CC41E call 0x001905D0
    c.ebp = R32(c.eax);  // 001CC423 mov ebp, [eax]
    c.eax = c.esp;  // 001CC425 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001CC427 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001CC42B mov [eax], esi
    CallAt(c, 0x001905D0, 0x001CC432);  // 001CC42D call 0x001905D0
    c.ecx = R32(c.esp + 0x1Cu);  // 001CC432 mov ecx, [esp+0x1C]
    c.ebp = c.ebp - 1u;  // 001CC436 dec ebp
    Push(c, c.ecx);  // 001CC437 push ecx
    W32(c.eax, c.ebp);  // 001CC438 mov [eax], ebp
    CallAt(c, 0x0011E4F0, 0x001CC43F);  // 001CC43A call 0x0011E4F0
    c.edx = R32(c.esp + 0x40u);  // 001CC43F mov edx, [esp+0x40]
    c.ebp = R32(c.esp + 0x1Cu);  // 001CC443 mov ebp, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 001CC447 add esp, 0x08
    c.ebx = c.ebx + 1u;  // 001CC44A inc ebx
    c.eax = 0u;  // 001CC44B xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(c.edx)) ? 1u : 0u);  // 001CC44F setl al
    if (c.eax != 0) goto loc_001CC391;  // 001CC454 jnz 0x001CC391
loc_001CC45A:
    Push(c, c.esi);  // 001CC45A push esi
    CallAt(c, 0x0011DB20, 0x001CC460);  // 001CC45B call 0x0011DB20
    c.ebx = c.eax;  // 001CC460 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 001CC462 add esp, 0x04
    if (c.ebx == 0) {  // 001CC467 jnz 0x001CC46E
        c.ebx = 0x922E94u;  // 001CC469 mov ebx, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001CC46E push 0xFEDDBEA
    c.ecx = c.ebx;  // 001CC473 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x001CC47A);  // 001CC475 call 0x0011DB70
    if (c.eax == 0) {  // 001CC47C jnz 0x001CC490
        c.eax = R32(0x922EC0u);  // 001CC47E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CC483 push eax
        Push(c, 0xFEDDBEAu);  // 001CC484 push 0xFEDDBEA
        c.ecx = c.ebx;  // 001CC489 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x001CC490);  // 001CC48B call 0x0011EA10
    }
    if (int32_t(R32(c.eax)) > int32_t(0x0u)) goto loc_001CC4A9;  // 001CC493 jnle 0x001CC4A9
loc_001CC495:
    Push(c, 0x807E5A80u);  // 001CC495 push 0x807E5A80
    Push(c, c.esi);  // 001CC49A push esi
    CallAt(c, R32(0x9221A4u), 0x001CC4A1);  // 001CC49B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001CC4A1 add esp, 0x08
    goto loc_001CC9C9;  // 001CC4A4 jmp 0x001CC9C9
loc_001CC4A9:
    Push(c, c.ecx);  // 001CC4A9 push ecx
    c.ecx = c.esp;  // 001CC4AA mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 001CC4AC mov [esp+0x44], esp
    Push(c, 0x8268F0u);  // 001CC4B0 push 0x8268F0
    CallAt(c, 0x0011EB50, 0x001CC4BA);  // 001CC4B5 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 001CC4BA movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ecx);  // 001CC4C2 push ecx
    c.eax = c.esp;  // 001CC4C3 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CC4C5 movss [eax], xmm0
    c.eax = R32(c.edi + 0x58u);  // 001CC4C9 mov eax, [edi+0x58]
    c.ecx = R32(c.edi + 0x5Cu);  // 001CC4CC mov ecx, [edi+0x5C]
    W32(c.esp + 0x48u, c.esp);  // 001CC4CF mov [esp+0x48], esp
    c.esp = c.esp - 0xCu;  // 001CC4D3 sub esp, 0x0C
    c.edx = c.esp;  // 001CC4D6 mov edx, esp
    W32(c.edx, c.eax);  // 001CC4D8 mov [edx], eax
    c.eax = R32(c.edi + 0x60u);  // 001CC4DA mov eax, [edi+0x60]
    W32(c.edx + 0x4u, c.ecx);  // 001CC4DD mov [edx+0x04], ecx
    Push(c, c.ecx);  // 001CC4E0 push ecx
    W32(c.edx + 0x8u, c.eax);  // 001CC4E1 mov [edx+0x08], eax
    c.eax = c.esp;  // 001CC4E4 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 001CC4E6 mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 001CC4EA mov [eax], esi
    CallAt(c, 0x001C6EA0, 0x001CC4F1);  // 001CC4EC call 0x001C6EA0
    c.ecx = R32(0x922EBCu);  // 001CC4F1 mov ecx, [0x00922EBC]
    c.esp = c.esp + 0x18u;  // 001CC4F7 add esp, 0x18
    Push(c, c.ecx);  // 001CC4FA push ecx
    Push(c, c.ecx);  // 001CC4FB push ecx
    W32(c.esp + 0x48u, c.esp);  // 001CC4FC mov [esp+0x48], esp
    c.eax = c.esp;  // 001CC500 mov eax, esp
    c.edx = c.esp + 0x48u;  // 001CC502 lea edx, [esp+0x48]
    Push(c, c.edx);  // 001CC506 push edx
    W32(c.eax, c.esi);  // 001CC507 mov [eax], esi
    CallAt(c, 0x001C4360, 0x001CC50E);  // 001CC509 call 0x001C4360
    c.ecx = R32(c.eax);  // 001CC50E mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 001CC510 add esp, 0x0C
    if (c.ecx == 0) goto loc_001CC840;  // 001CC515 jz 0x001CC840
    c.ebx = R32(c.esp + 0x38u);  // 001CC51B mov ebx, [esp+0x38]
    c.ebp = c.ebp - 1u;  // 001CC51F dec ebp
    c.eax = 0u;  // 001CC520 xor eax, eax
    c.edx = c.ebx;  // 001CC522 mov edx, ebx
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebp)) ? 1u : 0u);  // 001CC526 setl al
    W32(c.esp + 0x40u, c.ebp);  // 001CC529 mov [esp+0x40], ebp
    if (c.eax == 0) goto loc_001CC61E;  // 001CC52F jz 0x001CC61E
loc_001CC535:
    Push(c, c.esi);  // 001CC535 push esi
    CallAt(c, 0x0011DB20, 0x001CC53B);  // 001CC536 call 0x0011DB20
    c.ebp = c.eax;  // 001CC53B mov ebp, eax
    c.esp = c.esp + 0x4u;  // 001CC53D add esp, 0x04
    if (c.ebp == 0) {  // 001CC542 jnz 0x001CC549
        c.ebp = 0x922E94u;  // 001CC544 mov ebp, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001CC549 push 0xFEDDBEA
    c.ecx = c.ebp;  // 001CC54E mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x001CC555);  // 001CC550 call 0x0011DB70
    if (c.eax == 0) {  // 001CC557 jnz 0x001CC56B
        c.eax = R32(0x922EC0u);  // 001CC559 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CC55E push eax
        Push(c, 0xFEDDBEAu);  // 001CC55F push 0xFEDDBEA
        c.ecx = c.ebp;  // 001CC564 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x001CC56B);  // 001CC566 call 0x0011EA10
    }
    if (int32_t(R32(c.eax)) <= int32_t(0x0u)) goto loc_001CC61E;  // 001CC56E jle 0x001CC61E
    LoadSS(c, 0, R32(0x83EB20u));  // 001CC574 movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(0x83EBF8u));  // 001CC57C movss xmm1, dword ptr [0x0083EBF8]
    Push(c, c.ecx);  // 001CC584 push ecx
    c.eax = c.esp;  // 001CC585 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CC587 movss [eax], xmm0
    W32(c.esp + 0x3Cu, c.esp);  // 001CC58B mov [esp+0x3C], esp
    Push(c, c.ecx);  // 001CC58F push ecx
    c.eax = c.esp;  // 001CC590 mov eax, esp
    W32(c.eax, c.xmm[1].u[0]);  // 001CC592 movss [eax], xmm1
    W32(c.esp + 0x40u, c.esp);  // 001CC596 mov [esp+0x40], esp
    Push(c, c.ecx);  // 001CC59A push ecx
    c.eax = c.esp;  // 001CC59B mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CC59D movss [eax], xmm0
    c.edx = R32(c.edi + 0x70u);  // 001CC5A1 mov edx, [edi+0x70]
    W32(c.esp + 0x44u, c.esp);  // 001CC5A4 mov [esp+0x44], esp
    c.esp = c.esp - 0xCu;  // 001CC5A8 sub esp, 0x0C
    c.ecx = c.esp;  // 001CC5AB mov ecx, esp
    W32(c.ecx, c.edx);  // 001CC5AD mov [ecx], edx
    c.edx = R32(c.edi + 0x74u);  // 001CC5AF mov edx, [edi+0x74]
    c.eax = 0x5F978625u;  // 001CC5B2 mov eax, 0x5F978625
    W32(c.ecx + 0x4u, c.edx);  // 001CC5B7 mov [ecx+0x04], edx
    c.edx = R32(c.edi + 0x78u);  // 001CC5BA mov edx, [edi+0x78]
    Push(c, c.eax);  // 001CC5BD push eax
    Push(c, c.ecx);  // 001CC5BE push ecx
    c.eax = c.esp;  // 001CC5BF mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 001CC5C1 mov [ecx+0x08], edx
    W32(c.esp + 0x58u, c.esp);  // 001CC5C4 mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 001CC5C8 mov [eax], esi
    CallAt(c, 0x00183220, 0x001CC5CF);  // 001CC5CA call 0x00183220
    Push(c, 0x3F800000u);  // 001CC5CF push 0x3F800000
    Push(c, c.esi);  // 001CC5D4 push esi
    CallAt(c, R32(0x92269Cu), 0x001CC5DB);  // 001CC5D5 call [0x0092269C]
    c.esp = c.esp + 0x24u;  // 001CC5DB add esp, 0x24
    c.eax = c.esp;  // 001CC5DE mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001CC5E0 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001CC5E4 mov [eax], esi
    CallAt(c, 0x001905D0, 0x001CC5EB);  // 001CC5E6 call 0x001905D0
    c.ebp = R32(c.eax);  // 001CC5EB mov ebp, [eax]
    c.eax = c.esp;  // 001CC5ED mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001CC5EF mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001CC5F3 mov [eax], esi
    CallAt(c, 0x001905D0, 0x001CC5FA);  // 001CC5F5 call 0x001905D0
    c.ebp = c.ebp - 1u;  // 001CC5FA dec ebp
    W32(c.eax, c.ebp);  // 001CC5FB mov [eax], ebp
    c.eax = R32(c.esp + 0x1Cu);  // 001CC5FD mov eax, [esp+0x1C]
    Push(c, c.eax);  // 001CC601 push eax
    CallAt(c, 0x0011E4F0, 0x001CC607);  // 001CC602 call 0x0011E4F0
    c.edx = R32(c.esp + 0x48u);  // 001CC607 mov edx, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 001CC60B add esp, 0x08
    c.ebx = c.ebx + 1u;  // 001CC60E inc ebx
    c.eax = 0u;  // 001CC60F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(c.edx)) ? 1u : 0u);  // 001CC613 setl al
    if (c.eax != 0) goto loc_001CC535;  // 001CC618 jnz 0x001CC535
loc_001CC61E:
    LoadSS(c, 0, R32(0x83EB20u));  // 001CC61E movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(0x83EBF8u));  // 001CC626 movss xmm1, dword ptr [0x0083EBF8]
    Push(c, c.ecx);  // 001CC62E push ecx
    c.eax = c.esp;  // 001CC62F mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CC631 movss [eax], xmm0
    W32(c.esp + 0x3Cu, c.esp);  // 001CC635 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 001CC639 push ecx
    c.eax = c.esp;  // 001CC63A mov eax, esp
    W32(c.eax, c.xmm[1].u[0]);  // 001CC63C movss [eax], xmm1
    W32(c.esp + 0x40u, c.esp);  // 001CC640 mov [esp+0x40], esp
    Push(c, c.ecx);  // 001CC644 push ecx
    c.eax = c.esp;  // 001CC645 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CC647 movss [eax], xmm0
    c.edx = R32(c.edi + 0x70u);  // 001CC64B mov edx, [edi+0x70]
    W32(c.esp + 0x44u, c.esp);  // 001CC64E mov [esp+0x44], esp
    c.esp = c.esp - 0xCu;  // 001CC652 sub esp, 0x0C
    c.ecx = c.esp;  // 001CC655 mov ecx, esp
    W32(c.ecx, c.edx);  // 001CC657 mov [ecx], edx
    c.edx = R32(c.edi + 0x74u);  // 001CC659 mov edx, [edi+0x74]
    c.eax = 0x5F978625u;  // 001CC65C mov eax, 0x5F978625
    W32(c.ecx + 0x4u, c.edx);  // 001CC661 mov [ecx+0x04], edx
    c.edx = R32(c.edi + 0x78u);  // 001CC664 mov edx, [edi+0x78]
    Push(c, c.eax);  // 001CC667 push eax
    Push(c, c.ecx);  // 001CC668 push ecx
    c.eax = c.esp;  // 001CC669 mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 001CC66B mov [ecx+0x08], edx
    W32(c.esp + 0x58u, c.esp);  // 001CC66E mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 001CC672 mov [eax], esi
    CallAt(c, 0x00183220, 0x001CC679);  // 001CC674 call 0x00183220
    Push(c, 0x3F800000u);  // 001CC679 push 0x3F800000
    Push(c, c.esi);  // 001CC67E push esi
    CallAt(c, R32(0x92269Cu), 0x001CC685);  // 001CC67F call [0x0092269C]
    Push(c, 0x3E800000u);  // 001CC685 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x001CC68F);  // 001CC68A call 0x0011E4F0
    c.esp = c.esp + 0x2Cu;  // 001CC68F add esp, 0x2C
    goto loc_001CC840;  // 001CC692 jmp 0x001CC840
loc_001CC697:
    Push(c, 0x8268C4u);  // 001CC697 push 0x8268C4
    c.ecx = c.esp + 0x44u;  // 001CC69C lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x001CC6A5);  // 001CC6A0 call 0x0011EB50
    Push(c, c.ecx);  // 001CC6A5 push ecx
    c.eax = c.esp;  // 001CC6A6 mov eax, esp
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 001CC6A8 mov byte ptr [esp+0x34], 0x04
    W32(c.esp + 0x28u, c.esp);  // 001CC6AD mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001CC6B1 mov [eax], esi
    CallAt(c, 0x001957E0, 0x001CC6B8);  // 001CC6B3 call 0x001957E0
    c.esp = c.esp + 0x4u;  // 001CC6B8 add esp, 0x04
    c.ecx = c.esp + 0x40u;  // 001CC6BB lea ecx, [esp+0x40]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 001CC6BF mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x001CC6C9);  // 001CC6C4 call 0x0011D640
    c.eax = c.esp + 0x40u;  // 001CC6C9 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001CC6CD push eax
    c.ecx = c.esp + 0x3Cu;  // 001CC6CE lea ecx, [esp+0x3C]
    CallAt(c, 0x0011B2D0, 0x001CC6D7);  // 001CC6D2 call 0x0011B2D0
    Push(c, 0x83208Cu);  // 001CC6D7 push 0x83208C
    Push(c, c.eax);  // 001CC6DC push eax
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 001CC6DD mov byte ptr [esp+0x38], 0x05
    CallAt(c, 0x0011D7C0, 0x001CC6E7);  // 001CC6E2 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001CC6E7 add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 001CC6EA lea ecx, [esp+0x40]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001CC6EE mov bl, al
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 001CC6F0 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x001CC6FA);  // 001CC6F5 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001CC6FC jz 0x001CC70B
        Push(c, 0x3ECCCCCDu);  // 001CC6FE push 0x3ECCCCCD
        CallAt(c, 0x0011E4F0, 0x001CC708);  // 001CC703 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 001CC708 add esp, 0x04
    }
    Push(c, c.ecx);  // 001CC70B push ecx
    c.ecx = c.esp;  // 001CC70C mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001CC70E mov [esp+0x3C], esp
    Push(c, 0x8268F0u);  // 001CC712 push 0x8268F0
    CallAt(c, 0x0011EB50, 0x001CC71C);  // 001CC717 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 001CC71C movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ecx);  // 001CC724 push ecx
    c.eax = c.esp;  // 001CC725 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CC727 movss [eax], xmm0
    c.edx = R32(c.edi + 0x58u);  // 001CC72B mov edx, [edi+0x58]
    c.eax = R32(c.edi + 0x5Cu);  // 001CC72E mov eax, [edi+0x5C]
    W32(c.esp + 0x40u, c.esp);  // 001CC731 mov [esp+0x40], esp
    c.esp = c.esp - 0xCu;  // 001CC735 sub esp, 0x0C
    c.ecx = c.esp;  // 001CC738 mov ecx, esp
    W32(c.ecx, c.edx);  // 001CC73A mov [ecx], edx
    c.edx = R32(c.edi + 0x60u);  // 001CC73C mov edx, [edi+0x60]
    W32(c.ecx + 0x4u, c.eax);  // 001CC73F mov [ecx+0x04], eax
    Push(c, c.ecx);  // 001CC742 push ecx
    c.eax = c.esp;  // 001CC743 mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 001CC745 mov [ecx+0x08], edx
    W32(c.esp + 0x50u, c.esp);  // 001CC748 mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 001CC74C mov [eax], esi
    CallAt(c, 0x001C6EA0, 0x001CC753);  // 001CC74E call 0x001C6EA0
    c.eax = R32(0x922EBCu);  // 001CC753 mov eax, [0x00922EBC]
    c.esp = c.esp + 0x18u;  // 001CC758 add esp, 0x18
    Push(c, c.eax);  // 001CC75B push eax
    Push(c, c.ecx);  // 001CC75C push ecx
    W32(c.esp + 0x40u, c.esp);  // 001CC75D mov [esp+0x40], esp
    c.eax = c.esp;  // 001CC761 mov eax, esp
    c.ecx = c.esp + 0x40u;  // 001CC763 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001CC767 push ecx
    W32(c.eax, c.esi);  // 001CC768 mov [eax], esi
    CallAt(c, 0x001C4360, 0x001CC76F);  // 001CC76A call 0x001C4360
    c.ecx = R32(c.eax);  // 001CC76F mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 001CC771 add esp, 0x0C
    if (c.ecx == 0) goto loc_001CC840;  // 001CC776 jz 0x001CC840
    Push(c, c.ecx);  // 001CC77C push ecx
    W32(c.esp + 0x3Cu, c.esp);  // 001CC77D mov [esp+0x3C], esp
    c.eax = c.esp;  // 001CC781 mov eax, esp
    c.edx = c.esp + 0x3Cu;  // 001CC783 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 001CC787 push edx
    W32(c.eax, c.esi);  // 001CC788 mov [eax], esi
    CallAt(c, 0x001A2840, 0x001CC78F);  // 001CC78A call 0x001A2840
    LoadSS(c, 0, R32(0x83EB20u));  // 001CC78F movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(0x83EBF8u));  // 001CC797 movss xmm1, dword ptr [0x0083EBF8]
    c.esp = c.esp + 0x4u;  // 001CC79F add esp, 0x04
    c.eax = c.esp;  // 001CC7A2 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CC7A4 movss [eax], xmm0
    W32(c.esp + 0x3Cu, c.esp);  // 001CC7A8 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 001CC7AC push ecx
    c.eax = c.esp;  // 001CC7AD mov eax, esp
    W32(c.eax, c.xmm[1].u[0]);  // 001CC7AF movss [eax], xmm1
    W32(c.esp + 0x40u, c.esp);  // 001CC7B3 mov [esp+0x40], esp
    Push(c, c.ecx);  // 001CC7B7 push ecx
    c.eax = c.esp;  // 001CC7B8 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CC7BA movss [eax], xmm0
    c.edx = R32(c.edi + 0x7Cu);  // 001CC7BE mov edx, [edi+0x7C]
    W32(c.esp + 0x44u, c.esp);  // 001CC7C1 mov [esp+0x44], esp
    c.esp = c.esp - 0xCu;  // 001CC7C5 sub esp, 0x0C
    c.ecx = c.esp;  // 001CC7C8 mov ecx, esp
    W32(c.ecx, c.edx);  // 001CC7CA mov [ecx], edx
    c.edx = R32(c.edi + 0x80u);  // 001CC7CC mov edx, [edi+0x80]
    c.eax = 0x5F978625u;  // 001CC7D2 mov eax, 0x5F978625
    W32(c.ecx + 0x4u, c.edx);  // 001CC7D7 mov [ecx+0x04], edx
    c.edx = R32(c.edi + 0x84u);  // 001CC7DA mov edx, [edi+0x84]
    Push(c, c.eax);  // 001CC7E0 push eax
    Push(c, c.ecx);  // 001CC7E1 push ecx
    c.eax = c.esp;  // 001CC7E2 mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 001CC7E4 mov [ecx+0x08], edx
    W32(c.esp + 0x58u, c.esp);  // 001CC7E7 mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 001CC7EB mov [eax], esi
    CallAt(c, 0x00183220, 0x001CC7F2);  // 001CC7ED call 0x00183220
    Push(c, 0x3F800000u);  // 001CC7F2 push 0x3F800000
    Push(c, c.esi);  // 001CC7F7 push esi
    CallAt(c, R32(0x92269Cu), 0x001CC7FE);  // 001CC7F8 call [0x0092269C]
    c.esp = c.esp + 0x24u;  // 001CC7FE add esp, 0x24
    c.eax = c.esp;  // 001CC801 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001CC803 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001CC807 mov [eax], esi
    CallAt(c, 0x001957E0, 0x001CC80E);  // 001CC809 call 0x001957E0
    W32(c.eax, 0x1u);  // 001CC80E mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 001CC814 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001CC816 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001CC81A mov [eax], esi
    CallAt(c, 0x001905D0, 0x001CC821);  // 001CC81C call 0x001905D0
    c.ebx = R32(c.eax);  // 001CC821 mov ebx, [eax]
    c.eax = c.esp;  // 001CC823 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001CC825 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001CC829 mov [eax], esi
    CallAt(c, 0x001905D0, 0x001CC830);  // 001CC82B call 0x001905D0
    c.ebx = c.ebx - 1u;  // 001CC830 dec ebx
    Push(c, 0x3E800000u);  // 001CC831 push 0x3E800000
    W32(c.eax, c.ebx);  // 001CC836 mov [eax], ebx
    CallAt(c, 0x0011E4F0, 0x001CC83D);  // 001CC838 call 0x0011E4F0
loc_001CC83D:
    c.esp = c.esp + 0x8u;  // 001CC83D add esp, 0x08
loc_001CC840:
    Push(c, c.esi);  // 001CC840 push esi
    CallAt(c, R32(0x92271Cu), 0x001CC847);  // 001CC841 call [0x0092271C]
    c.esp = c.esp + 0x4u;  // 001CC847 add esp, 0x04
    if (c.eax == 0) {  // 001CC84C jnz 0x001CC8B6
        LoadSS(c, 0, R32(0x83EB20u));  // 001CC84E movss xmm0, dword ptr [0x0083EB20]
        LoadSS(c, 1, R32(0x83EBF8u));  // 001CC856 movss xmm1, dword ptr [0x0083EBF8]
        Push(c, c.ecx);  // 001CC85E push ecx
        c.eax = c.esp;  // 001CC85F mov eax, esp
        W32(c.eax, c.xmm[0].u[0]);  // 001CC861 movss [eax], xmm0
        W32(c.esp + 0x3Cu, c.esp);  // 001CC865 mov [esp+0x3C], esp
        Push(c, c.ecx);  // 001CC869 push ecx
        c.eax = c.esp;  // 001CC86A mov eax, esp
        W32(c.eax, c.xmm[1].u[0]);  // 001CC86C movss [eax], xmm1
        W32(c.esp + 0x40u, c.esp);  // 001CC870 mov [esp+0x40], esp
        Push(c, c.ecx);  // 001CC874 push ecx
        c.eax = c.esp;  // 001CC875 mov eax, esp
        W32(c.eax, c.xmm[0].u[0]);  // 001CC877 movss [eax], xmm0
        c.edx = R32(c.edi + 0x58u);  // 001CC87B mov edx, [edi+0x58]
        W32(c.esp + 0x44u, c.esp);  // 001CC87E mov [esp+0x44], esp
        c.esp = c.esp - 0xCu;  // 001CC882 sub esp, 0x0C
        c.ecx = c.esp;  // 001CC885 mov ecx, esp
        W32(c.ecx, c.edx);  // 001CC887 mov [ecx], edx
        c.edx = R32(c.edi + 0x5Cu);  // 001CC889 mov edx, [edi+0x5C]
        c.eax = 0x5F978625u;  // 001CC88C mov eax, 0x5F978625
        W32(c.ecx + 0x4u, c.edx);  // 001CC891 mov [ecx+0x04], edx
        c.edx = R32(c.edi + 0x60u);  // 001CC894 mov edx, [edi+0x60]
        Push(c, c.eax);  // 001CC897 push eax
        Push(c, c.ecx);  // 001CC898 push ecx
        c.eax = c.esp;  // 001CC899 mov eax, esp
        W32(c.ecx + 0x8u, c.edx);  // 001CC89B mov [ecx+0x08], edx
        W32(c.esp + 0x58u, c.esp);  // 001CC89E mov [esp+0x58], esp
        W32(c.eax, c.esi);  // 001CC8A2 mov [eax], esi
        CallAt(c, 0x00183220, 0x001CC8A9);  // 001CC8A4 call 0x00183220
        Push(c, 0x3E800000u);  // 001CC8A9 push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x001CC8B3);  // 001CC8AE call 0x0011E4F0
        c.esp = c.esp + 0x24u;  // 001CC8B3 add esp, 0x24
    }
    c.eax = R32(0x922EFCu);  // 001CC8B6 mov eax, [0x00922EFC]
    c.eax = c.eax + 0x98u;  // 001CC8BB add eax, 0x98
    Push(c, c.eax);  // 001CC8C0 push eax
    c.ecx = c.esp + 0x3Cu;  // 001CC8C1 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011D5E0, 0x001CC8CA);  // 001CC8C5 call 0x0011D5E0
    c.ecx = c.esp + 0x38u;  // 001CC8CA lea ecx, [esp+0x38]
    CallAt(c, 0x0011D640, 0x001CC8D3);  // 001CC8CE call 0x0011D640
    c.eax = R32(c.edi + 0x88u);  // 001CC8D3 mov eax, [edi+0x88]
    c.ebx = R32(c.edi + 0x8Cu);  // 001CC8D9 mov ebx, [edi+0x8C]
    Push(c, 0x0u);  // 001CC8DF push 0x00
    Push(c, 0x3F800000u);  // 001CC8E1 push 0x3F800000
    c.edi = c.edi + 0x88u;  // 001CC8E6 add edi, 0x88
    c.edi = R32(c.edi + 0x8u);  // 001CC8EC mov edi, [edi+0x08]
    Push(c, 0x3DCCCCCDu);  // 001CC8EF push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001CC8F4 push 0x3F800000
    Push(c, c.eax);  // 001CC8F9 push eax
    Push(c, c.esi);  // 001CC8FA push esi
    CallAt(c, R32(0x9225D8u), 0x001CC901);  // 001CC8FB call [0x009225D8]
    Push(c, 0x0u);  // 001CC901 push 0x00
    Push(c, 0x3F800000u);  // 001CC903 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001CC908 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001CC90D push 0x3F800000
    Push(c, c.ebx);  // 001CC912 push ebx
    Push(c, 0x54E3B2B6u);  // 001CC913 push 0x54E3B2B6
    Push(c, c.esi);  // 001CC918 push esi
    CallAt(c, R32(0x9225E0u), 0x001CC91F);  // 001CC919 call [0x009225E0]
    Push(c, 0x0u);  // 001CC91F push 0x00
    Push(c, 0x3F800000u);  // 001CC921 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001CC926 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001CC92B push 0x3F800000
    Push(c, c.edi);  // 001CC930 push edi
    Push(c, c.esi);  // 001CC931 push esi
    CallAt(c, R32(0x9225D8u), 0x001CC938);  // 001CC932 call [0x009225D8]
    c.esp = c.esp + 0x48u;  // 001CC938 add esp, 0x48
    c.ecx = c.esp;  // 001CC93B mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001CC93D mov [esp+0x3C], esp
    Push(c, 0x922E90u);  // 001CC941 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001CC94B);  // 001CC946 call 0x0011D5E0
    Push(c, 0x0u);  // 001CC94B push 0x00
    c.eax = 0x54E3B2B6u;  // 001CC94D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 001CC952 push eax
    Push(c, c.ecx);  // 001CC953 push ecx
    c.eax = c.esp;  // 001CC954 mov eax, esp
    c.ecx = c.esp + 0x48u;  // 001CC956 lea ecx, [esp+0x48]
    W32(c.esp + 0x50u, c.esp);  // 001CC95A mov [esp+0x50], esp
    Push(c, c.ecx);  // 001CC95E push ecx
    W32(c.eax, c.esi);  // 001CC95F mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001CC966);  // 001CC961 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001CC966 add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 001CC969 lea ecx, [esp+0x38]
    CallAt(c, 0x0011D640, 0x001CC972);  // 001CC96D call 0x0011D640
    Push(c, c.esi);  // 001CC972 push esi
    CallAt(c, 0x0011DB20, 0x001CC978);  // 001CC973 call 0x0011DB20
    c.edi = c.eax;  // 001CC978 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CC97A add esp, 0x04
    if (c.edi == 0) {  // 001CC97F jnz 0x001CC986
        c.edi = 0x922E94u;  // 001CC981 mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001CC986 push 0x764918AE
    c.ecx = c.edi;  // 001CC98B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CC992);  // 001CC98D call 0x0011DB70
    if (c.eax == 0) {  // 001CC994 jnz 0x001CC9A8
        c.eax = R32(0x922EB4u);  // 001CC996 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001CC99B push eax
        Push(c, 0x764918AEu);  // 001CC99C push 0x764918AE
        c.ecx = c.edi;  // 001CC9A1 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CC9A8);  // 001CC9A3 call 0x0011EA10
    }
    Push(c, 0x281D9462u);  // 001CC9A8 push 0x281D9462
    Push(c, c.esi);  // 001CC9AD push esi
    W32(c.eax, 0x6279A34u);  // 001CC9AE mov dword ptr [eax], 0x6279A34
    CallAt(c, R32(0x9221A4u), 0x001CC9BA);  // 001CC9B4 call [0x009221A4]
    Push(c, 0x807E5A80u);  // 001CC9BA push 0x807E5A80
    Push(c, c.esi);  // 001CC9BF push esi
    CallAt(c, R32(0x9221A4u), 0x001CC9C6);  // 001CC9C0 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 001CC9C6 add esp, 0x10
loc_001CC9C9:
    c.ecx = c.esp + 0x1Cu;  // 001CC9C9 lea ecx, [esp+0x1C]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 001CC9CD mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x001CC9D7);  // 001CC9D2 call 0x0011D640
    c.ecx = c.esp + 0x44u;  // 001CC9D7 lea ecx, [esp+0x44]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 001CC9DB mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001CC9E8);  // 001CC9E3 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 001CC9E8 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 001CC9EC pop edi
    c.esi = Pop(c);  // 001CC9ED pop esi
    c.ebp = Pop(c);  // 001CC9EE pop ebp
    W32(c.fs_base, c.ecx);  // 001CC9EF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001CC9F6 pop ebx
    c.esp = c.esp + 0x24u;  // 001CC9F7 add esp, 0x24
    return Ret(c);  // 001CC9FA ret
}

// BroScr_FallbackThink (001D3980): (a fallback number) script thread: the nodes, spawners and actors of this number gathered, a thread for each (BroScr_FallbackSpawnerThink, BroScr_FallbackerJoinFallback), waits for its trigger, then sends each actor to a free node of the next line
void BroScr_FallbackThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001D3980 push 0xFFFFFFFF
    Push(c, 0x371915u);  // 001D3982 push 0x371915
    c.eax = R32(c.fs_base);  // 001D3987 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001D398D push eax
    W32(c.fs_base, c.esp);  // 001D398E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 001D3995 sub esp, 0x4C
    Push(c, c.ebx);  // 001D3998 push ebx
    Push(c, c.ebp);  // 001D3999 push ebp
    Push(c, c.esi);  // 001D399A push esi
    Push(c, c.edi);  // 001D399B push edi
    c.edi = 0u;  // 001D399C xor edi, edi
    W32(c.esp + 0x50u, c.edi);  // 001D399E mov [esp+0x50], edi
    W32(c.esp + 0x54u, c.edi);  // 001D39A2 mov [esp+0x54], edi
    W32(c.esp + 0x58u, c.edi);  // 001D39A6 mov [esp+0x58], edi
    W32(c.esp + 0x64u, c.edi);  // 001D39AA mov [esp+0x64], edi
    W32(c.esp + 0x38u, c.edi);  // 001D39AE mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 001D39B2 mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 001D39B6 mov [esp+0x40], edi
    c.eax = c.esp + 0x50u;  // 001D39BA lea eax, [esp+0x50]
    Push(c, c.eax);  // 001D39BE push eax
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 001D39BF mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011F240, 0x001D39C9);  // 001D39C4 call 0x0011F240
    c.ecx = R32(c.esp + 0x5Cu);  // 001D39C9 mov ecx, [esp+0x5C]
    c.eax = 0u;  // 001D39CD xor eax, eax
    c.esp = c.esp + 0x4u;  // 001D39CF add esp, 0x04
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 001D39D4 setnle al
    if (c.eax == c.edi) goto loc_001D4671;  // 001D39D9 jz 0x001D4671
    c.ebx = R32(c.esp + 0x70u);  // 001D39DF mov ebx, [esp+0x70]
    c.esi = 0x1u;  // 001D39E3 mov esi, 0x01
loc_001D39E8:
    c.ebp = c.esi - 0x1u;  // 001D39E8 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 001D39ED jnb 0x001D39F8
        c.ecx = R32(c.esp + 0x50u);  // 001D39EF mov ecx, [esp+0x50]
        c.eax = c.edi + c.ecx * 1;  // 001D39F3 lea eax, [edi+ecx*1]
        goto loc_001D3A0C;  // 001D39F6 jmp 0x001D3A0C
    }
    c.edx = c.esi + 0x3u;  // 001D39F8 lea edx, [esi+0x03]
    Push(c, c.edx);  // 001D39FB push edx
    Push(c, c.esi);  // 001D39FC push esi
    c.ecx = c.esp + 0x58u;  // 001D39FD lea ecx, [esp+0x58]
    CallAt(c, 0x0045D480, 0x001D3A06);  // 001D3A01 call 0x0045D480
    c.eax = R32(c.esp + 0x50u);  // 001D3A06 mov eax, [esp+0x50]
    c.eax = c.eax + c.edi;  // 001D3A0A add eax, edi
loc_001D3A0C:
    c.eax = R32(c.eax);  // 001D3A0C mov eax, [eax]
    if (c.eax == 0) goto loc_001D3A37;  // 001D3A10 jz 0x001D3A37
    if (c.eax == 0xFFFFFFFFu) goto loc_001D3A37;  // 001D3A15 jz 0x001D3A37
    Push(c, 0x8BBE4822u);  // 001D3A17 push 0x8BBE4822
    Push(c, c.eax);  // 001D3A1C push eax
    CallAt(c, R32(0x922960u), 0x001D3A23);  // 001D3A1D call [0x00922960]
    c.ecx = R32(0x922EC0u);  // 001D3A23 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 001D3A29 add esp, 0x08
    if (c.eax == c.ecx) goto loc_001D3A37;  // 001D3A2E jz 0x001D3A37
    c.eax = 0x1u;  // 001D3A30 mov eax, 0x01
    goto loc_001D3A39;  // 001D3A35 jmp 0x001D3A39
loc_001D3A37:
    c.eax = 0u;  // 001D3A37 xor eax, eax
loc_001D3A39:
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 001D3A3B setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001D3AA7;  // 001D3A40 jz 0x001D3AA7
    if (c.ebp < R32(c.esp + 0x58u)) {  // 001D3A46 jnb 0x001D3A51
        c.ecx = R32(c.esp + 0x50u);  // 001D3A48 mov ecx, [esp+0x50]
        c.eax = c.edi + c.ecx * 1;  // 001D3A4C lea eax, [edi+ecx*1]
        goto loc_001D3A65;  // 001D3A4F jmp 0x001D3A65
    }
    c.edx = c.esi + 0x3u;  // 001D3A51 lea edx, [esi+0x03]
    Push(c, c.edx);  // 001D3A54 push edx
    Push(c, c.esi);  // 001D3A55 push esi
    c.ecx = c.esp + 0x58u;  // 001D3A56 lea ecx, [esp+0x58]
    CallAt(c, 0x0045D480, 0x001D3A5F);  // 001D3A5A call 0x0045D480
    c.eax = R32(c.esp + 0x50u);  // 001D3A5F mov eax, [esp+0x50]
    c.eax = c.eax + c.edi;  // 001D3A63 add eax, edi
loc_001D3A65:
    c.eax = R32(c.eax);  // 001D3A65 mov eax, [eax]
    Push(c, 0x8BBE4822u);  // 001D3A67 push 0x8BBE4822
    Push(c, c.eax);  // 001D3A6C push eax
    CallAt(c, R32(0x922960u), 0x001D3A73);  // 001D3A6D call [0x00922960]
    c.esp = c.esp + 0x8u;  // 001D3A73 add esp, 0x08
    if (c.eax != c.ebx) goto loc_001D3AA7;  // 001D3A78 jnz 0x001D3AA7
    if (c.ebp < R32(c.esp + 0x58u)) {  // 001D3A7E jnb 0x001D3A89
        c.ecx = R32(c.esp + 0x50u);  // 001D3A80 mov ecx, [esp+0x50]
        c.eax = c.edi + c.ecx * 1;  // 001D3A84 lea eax, [edi+ecx*1]
        goto loc_001D3A9D;  // 001D3A87 jmp 0x001D3A9D
    }
    c.edx = c.esi + 0x3u;  // 001D3A89 lea edx, [esi+0x03]
    Push(c, c.edx);  // 001D3A8C push edx
    Push(c, c.esi);  // 001D3A8D push esi
    c.ecx = c.esp + 0x58u;  // 001D3A8E lea ecx, [esp+0x58]
    CallAt(c, 0x0045D480, 0x001D3A97);  // 001D3A92 call 0x0045D480
    c.eax = R32(c.esp + 0x50u);  // 001D3A97 mov eax, [esp+0x50]
    c.eax = c.eax + c.edi;  // 001D3A9B add eax, edi
loc_001D3A9D:
    Push(c, c.eax);  // 001D3A9D push eax
    c.ecx = c.esp + 0x3Cu;  // 001D3A9E lea ecx, [esp+0x3C]
    CallAt(c, 0x001E5EC0, 0x001D3AA7);  // 001D3AA2 call 0x001E5EC0
loc_001D3AA7:
    c.ecx = R32(c.esp + 0x58u);  // 001D3AA7 mov ecx, [esp+0x58]
    c.esi = c.esi + 1u;  // 001D3AAB inc esi
    c.eax = 0u;  // 001D3AAC xor eax, eax
    c.edi = c.edi + 0x4u;  // 001D3AAE add edi, 0x04
    c.edx = c.esi - 0x1u;  // 001D3AB1 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 001D3AB6 setl al
    if (c.eax != 0) goto loc_001D39E8;  // 001D3ABB jnz 0x001D39E8
    c.eax = R32(c.esp + 0x3Cu);  // 001D3AC1 mov eax, [esp+0x3C]
    if (c.eax == 0) goto loc_001D4671;  // 001D3AC7 jz 0x001D4671
    c.esi = R32(0x922EF8u);  // 001D3ACD mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0x74u);  // 001D3AD3 mov eax, [esi+0x74]
    c.esi = c.esi + 0x6Cu;  // 001D3AD6 add esi, 0x6C
    if (c.ebx >= c.eax) {  // 001D3ADB jb 0x001D3AEC
        c.eax = c.ebx + 0x4u;  // 001D3ADD lea eax, [ebx+0x04]
        Push(c, c.eax);  // 001D3AE0 push eax
        c.ecx = c.ebx + 0x1u;  // 001D3AE1 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 001D3AE4 push ecx
        c.ecx = c.esi;  // 001D3AE5 mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x001D3AEC);  // 001D3AE7 call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 001D3AEC mov eax, [esi]
    c.edi = c.ebx * 4;  // 001D3AEE lea edi, [ebx*4]
    c.eax = c.eax + c.edi;  // 001D3AF5 add eax, edi
    c.ebp = 0u;  // 001D3AF7 xor ebp, ebp
    W32(c.eax, c.ebp);  // 001D3AF9 mov [eax], ebp
    c.esi = R32(0x922EF8u);  // 001D3AFB mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0x14u);  // 001D3B01 mov eax, [esi+0x14]
    c.esi = c.esi + 0xCu;  // 001D3B04 add esi, 0x0C
    if (c.ebx >= c.eax) {  // 001D3B09 jb 0x001D3B1A
        c.edx = c.ebx + 0x4u;  // 001D3B0B lea edx, [ebx+0x04]
        Push(c, c.edx);  // 001D3B0E push edx
        c.eax = c.ebx + 0x1u;  // 001D3B0F lea eax, [ebx+0x01]
        Push(c, c.eax);  // 001D3B12 push eax
        c.ecx = c.esi;  // 001D3B13 mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x001D3B1A);  // 001D3B15 call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 001D3B1A mov eax, [esi]
    c.eax = c.eax + c.edi;  // 001D3B1C add eax, edi
    W32(c.eax, c.ebp);  // 001D3B1E mov [eax], ebp
    c.esi = R32(0x922EF8u);  // 001D3B20 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0xECu);  // 001D3B26 mov eax, [esi+0xEC]
    c.esi = c.esi + 0xE4u;  // 001D3B2C add esi, 0xE4
    if (c.ebx >= c.eax) {  // 001D3B34 jb 0x001D3B43
        c.ecx = c.ebx + 0x4u;  // 001D3B36 lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 001D3B39 push ecx
        c.ebx = c.ebx + 1u;  // 001D3B3A inc ebx
        Push(c, c.ebx);  // 001D3B3B push ebx
        c.ecx = c.esi;  // 001D3B3C mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x001D3B43);  // 001D3B3E call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 001D3B43 mov eax, [esi]
    c.eax = c.eax + c.edi;  // 001D3B45 add eax, edi
    W32(c.eax, c.ebp);  // 001D3B47 mov [eax], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 001D3B49 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 001D3B4D mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 001D3B51 mov [esp+0x34], ebp
    c.edx = c.esp + 0x2Cu;  // 001D3B55 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001D3B59 push edx
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 001D3B5A mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9223D8u), 0x001D3B65);  // 001D3B5F call [0x009223D8]
    c.ecx = R32(c.esp + 0x38u);  // 001D3B65 mov ecx, [esp+0x38]
    c.eax = 0u;  // 001D3B69 xor eax, eax
    c.esp = c.esp + 0x4u;  // 001D3B6B add esp, 0x04
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 001D3B70 setnle al
    if (c.eax == c.ebp) goto loc_001D3D81;  // 001D3B75 jz 0x001D3D81
    c.ebx = 0u;  // 001D3B7B xor ebx, ebx
    c.ebp = 0x1u;  // 001D3B7D mov ebp, 0x01
loc_001D3B82:
    c.edi = c.ebp - 0x1u;  // 001D3B82 lea edi, [ebp-0x01]
    if (c.edi < c.ecx) {  // 001D3B87 jnb 0x001D3B91
        c.eax = R32(c.esp + 0x2Cu);  // 001D3B89 mov eax, [esp+0x2C]
        c.eax = c.eax + c.ebx;  // 001D3B8D add eax, ebx
        goto loc_001D3BA6;  // 001D3B8F jmp 0x001D3BA6
    }
    c.ecx = c.ebp + 0x3u;  // 001D3B91 lea ecx, [ebp+0x03]
    Push(c, c.ecx);  // 001D3B94 push ecx
    Push(c, c.ebp);  // 001D3B95 push ebp
    c.ecx = c.esp + 0x34u;  // 001D3B96 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x001D3B9F);  // 001D3B9A call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 001D3B9F mov edx, [esp+0x2C]
    c.eax = c.ebx + c.edx * 1;  // 001D3BA3 lea eax, [ebx+edx*1]
loc_001D3BA6:
    c.esi = R32(c.eax);  // 001D3BA6 mov esi, [eax]
    Push(c, c.esi);  // 001D3BA8 push esi
    CallAt(c, R32(0x922214u), 0x001D3BAF);  // 001D3BA9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001D3BAF add esp, 0x04
    if (c.eax == 0) goto loc_001D3D67;  // 001D3BB4 jz 0x001D3D67
    Push(c, c.esi);  // 001D3BBA push esi
    CallAt(c, 0x0011DB20, 0x001D3BC0);  // 001D3BBB call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001D3BC0 add esp, 0x04
    if (c.eax == 0) goto loc_001D3D67;  // 001D3BC5 jz 0x001D3D67
    Push(c, 0x8BBE4822u);  // 001D3BCB push 0x8BBE4822
    c.ecx = c.eax;  // 001D3BD0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001D3BD7);  // 001D3BD2 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001D3BD9 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001D3BDF jz 0x001D3BE5
        c.eax = R32(c.eax);  // 001D3BE1 mov eax, [eax]
        goto loc_001D3BE7;  // 001D3BE3 jmp 0x001D3BE7
    }
    c.eax = c.ecx;  // 001D3BE5 mov eax, ecx
loc_001D3BE7:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001D3BE9 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001D3D67;  // 001D3BEE jz 0x001D3D67
    if (c.edi < R32(c.esp + 0x34u)) {  // 001D3BF8 jnb 0x001D3C02
        c.eax = R32(c.esp + 0x2Cu);  // 001D3BFA mov eax, [esp+0x2C]
        c.eax = c.eax + c.ebx;  // 001D3BFE add eax, ebx
        goto loc_001D3C17;  // 001D3C00 jmp 0x001D3C17
    }
    c.ecx = c.ebp + 0x3u;  // 001D3C02 lea ecx, [ebp+0x03]
    Push(c, c.ecx);  // 001D3C05 push ecx
    Push(c, c.ebp);  // 001D3C06 push ebp
    c.ecx = c.esp + 0x34u;  // 001D3C07 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x001D3C10);  // 001D3C0B call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 001D3C10 mov edx, [esp+0x2C]
    c.eax = c.ebx + c.edx * 1;  // 001D3C14 lea eax, [ebx+edx*1]
loc_001D3C17:
    c.eax = R32(c.eax);  // 001D3C17 mov eax, [eax]
    Push(c, c.eax);  // 001D3C19 push eax
    CallAt(c, 0x0011DB20, 0x001D3C1F);  // 001D3C1A call 0x0011DB20
    c.esi = c.eax;  // 001D3C1F mov esi, eax
    c.esp = c.esp + 0x4u;  // 001D3C21 add esp, 0x04
    if (c.esi == 0) {  // 001D3C26 jnz 0x001D3C2D
        c.esi = 0x922E94u;  // 001D3C28 mov esi, 0x922E94
    }
    Push(c, 0x8BBE4822u);  // 001D3C2D push 0x8BBE4822
    c.ecx = c.esi;  // 001D3C32 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001D3C39);  // 001D3C34 call 0x0011DB70
    if (c.eax == 0) {  // 001D3C3B jnz 0x001D3C4F
        c.eax = R32(0x922EC0u);  // 001D3C3D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001D3C42 push eax
        Push(c, 0x8BBE4822u);  // 001D3C43 push 0x8BBE4822
        c.ecx = c.esi;  // 001D3C48 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001D3C4F);  // 001D3C4A call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001D3C4F mov eax, [eax]
    if (c.eax != R32(c.esp + 0x70u)) goto loc_001D3D67;  // 001D3C55 jnz 0x001D3D67
    if (c.edi < R32(c.esp + 0x34u)) {  // 001D3C5F jnb 0x001D3C6A
        c.ecx = R32(c.esp + 0x2Cu);  // 001D3C61 mov ecx, [esp+0x2C]
        c.eax = c.ebx + c.ecx * 1;  // 001D3C65 lea eax, [ebx+ecx*1]
        goto loc_001D3C7E;  // 001D3C68 jmp 0x001D3C7E
    }
    c.edx = c.ebp + 0x3u;  // 001D3C6A lea edx, [ebp+0x03]
    Push(c, c.edx);  // 001D3C6D push edx
    Push(c, c.ebp);  // 001D3C6E push ebp
    c.ecx = c.esp + 0x34u;  // 001D3C6F lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x001D3C78);  // 001D3C73 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 001D3C78 mov eax, [esp+0x2C]
    c.eax = c.eax + c.ebx;  // 001D3C7C add eax, ebx
loc_001D3C7E:
    c.ecx = R32(c.eax);  // 001D3C7E mov ecx, [eax]
    Push(c, c.ecx);  // 001D3C80 push ecx
    CallAt(c, R32(0x922B88u), 0x001D3C87);  // 001D3C81 call [0x00922B88]
    c.edx = 0u;  // 001D3C87 xor edx, edx
    c.esp = c.esp + 0x4u;  // 001D3C89 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001D3C8E setnle dl
    c.eax = c.edx;  // 001D3C91 mov eax, edx
    if (c.eax == 0) goto loc_001D3D67;  // 001D3C95 jz 0x001D3D67
    c.edi = R32(c.esp + 0x40u);  // 001D3C9B mov edi, [esp+0x40]
    Push(c, c.edi);  // 001D3C9F push edi
    CallAt(c, R32(0x92222Cu), 0x001D3CA6);  // 001D3CA0 call [0x0092222C]
    c.esi = c.eax;  // 001D3CA6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001D3CA8 add esp, 0x04
    if (c.esi >= c.edi) {  // 001D3CAD jb 0x001D3CC0
        c.ecx = c.esi + 0x4u;  // 001D3CAF lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 001D3CB2 push ecx
        c.edx = c.esi + 0x1u;  // 001D3CB3 lea edx, [esi+0x01]
        Push(c, c.edx);  // 001D3CB6 push edx
        c.ecx = c.esp + 0x40u;  // 001D3CB7 lea ecx, [esp+0x40]
        CallAt(c, 0x0045D480, 0x001D3CC0);  // 001D3CBB call 0x0045D480
    }
    c.eax = R32(c.esp + 0x38u);  // 001D3CC0 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x34u);  // 001D3CC4 mov ecx, [esp+0x34]
    c.edi = R32(c.eax + c.esi * 4);  // 001D3CC8 mov edi, [eax+esi*4]
    c.esi = c.eax + c.esi * 4;  // 001D3CCB lea esi, [eax+esi*4]
    c.eax = c.ebp - 0x1u;  // 001D3CCE lea eax, [ebp-0x01]
    if (c.eax < c.ecx) {  // 001D3CD3 jnb 0x001D3CDE
        c.ecx = R32(c.esp + 0x2Cu);  // 001D3CD5 mov ecx, [esp+0x2C]
        c.eax = c.ebx + c.ecx * 1;  // 001D3CD9 lea eax, [ebx+ecx*1]
        goto loc_001D3CF2;  // 001D3CDC jmp 0x001D3CF2
    }
    c.edx = c.ebp + 0x3u;  // 001D3CDE lea edx, [ebp+0x03]
    Push(c, c.edx);  // 001D3CE1 push edx
    Push(c, c.ebp);  // 001D3CE2 push ebp
    c.ecx = c.esp + 0x34u;  // 001D3CE3 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x001D3CEC);  // 001D3CE7 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 001D3CEC mov eax, [esp+0x2C]
    c.eax = c.eax + c.ebx;  // 001D3CF0 add eax, ebx
loc_001D3CF2:
    c.esi = R32(c.eax);  // 001D3CF2 mov esi, [eax]
    Push(c, 0x14u);  // 001D3CF4 push 0x14
    CallAt(c, R32(0x922928u), 0x001D3CFC);  // 001D3CF6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001D3CFC add esp, 0x04
    if (c.eax != 0) {  // 001D3D01 jz 0x001D3D1F
        c.ecx = R32(c.esp + 0x70u);  // 001D3D03 mov ecx, [esp+0x70]
        W32(c.eax, 0x80E554u);  // 001D3D07 mov dword ptr [eax], 0x80E554
        W32(c.eax + 0x4u, 0x1C5910u);  // 001D3D0D mov dword ptr [eax+0x04], 0x1C5910
        W32(c.eax + 0x8u, c.esi);  // 001D3D14 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 001D3D17 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edi);  // 001D3D1A mov [eax+0x10], edi
        goto loc_001D3D21;  // 001D3D1D jmp 0x001D3D21
    }
    c.eax = 0u;  // 001D3D1F xor eax, eax
loc_001D3D21:
    Push(c, 0x0u);  // 001D3D21 push 0x00
    Push(c, c.eax);  // 001D3D23 push eax
    Push(c, c.esi);  // 001D3D24 push esi
    Push(c, 0x0u);  // 001D3D25 push 0x00
    Push(c, 0x0u);  // 001D3D27 push 0x00
    Push(c, 0x0u);  // 001D3D29 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001D3D31);  // 001D3D2B call [0x0092216C]
    c.esi = R32(0x922EF8u);  // 001D3D31 mov esi, [0x00922EF8]
    c.edi = R32(c.esp + 0x88u);  // 001D3D37 mov edi, [esp+0x88]
    c.eax = R32(c.esi + 0x14u);  // 001D3D3E mov eax, [esi+0x14]
    c.esi = c.esi + 0xCu;  // 001D3D41 add esi, 0x0C
    c.esp = c.esp + 0x18u;  // 001D3D44 add esp, 0x18
    if (c.edi >= c.eax) {  // 001D3D49 jb 0x001D3D5A
        c.edx = c.edi + 0x4u;  // 001D3D4B lea edx, [edi+0x04]
        Push(c, c.edx);  // 001D3D4E push edx
        c.eax = c.edi + 0x1u;  // 001D3D4F lea eax, [edi+0x01]
        Push(c, c.eax);  // 001D3D52 push eax
        c.ecx = c.esi;  // 001D3D53 mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x001D3D5A);  // 001D3D55 call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 001D3D5A mov eax, [esi]
    c.ecx = c.edi * 4;  // 001D3D5C lea ecx, [edi*4]
    c.eax = c.eax + c.ecx;  // 001D3D63 add eax, ecx
    W32(c.eax, R32(c.eax) + 1u);  // 001D3D65 inc [eax]
loc_001D3D67:
    c.ecx = R32(c.esp + 0x34u);  // 001D3D67 mov ecx, [esp+0x34]
    c.ebp = c.ebp + 1u;  // 001D3D6B inc ebp
    c.eax = 0u;  // 001D3D6C xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 001D3D6E add ebx, 0x04
    c.edx = c.ebp - 0x1u;  // 001D3D71 lea edx, [ebp-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 001D3D76 setl al
    if (c.eax != 0) goto loc_001D3B82;  // 001D3D7B jnz 0x001D3B82
loc_001D3D81:
    c.esi = 0u;  // 001D3D81 xor esi, esi
    W32(c.esp + 0x20u, c.esi);  // 001D3D83 mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 001D3D87 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 001D3D8B mov [esp+0x28], esi
    c.eax = c.esp + 0x20u;  // 001D3D8F lea eax, [esp+0x20]
    Push(c, c.eax);  // 001D3D93 push eax
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 001D3D94 mov byte ptr [esp+0x68], 0x03
    CallAt(c, R32(0x9223D4u), 0x001D3D9F);  // 001D3D99 call [0x009223D4]
    c.ecx = R32(c.esp + 0x2Cu);  // 001D3D9F mov ecx, [esp+0x2C]
    c.eax = 0u;  // 001D3DA3 xor eax, eax
    c.esp = c.esp + 0x4u;  // 001D3DA5 add esp, 0x04
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 001D3DAA setnle al
    c.ebp = 0u;  // 001D3DAD xor ebp, ebp
    if (c.eax == c.esi) goto loc_001D3F04;  // 001D3DB1 jz 0x001D3F04
    c.edi = 0x1u;  // 001D3DB7 mov edi, 0x01
    c.esp = c.esp;  // 001D3DBC lea esp, [esp]
loc_001D3DC0:
    c.ebx = c.edi - 0x1u;  // 001D3DC0 lea ebx, [edi-0x01]
    if (c.ebx < c.ecx) {  // 001D3DC5 jnb 0x001D3DD0
        c.ecx = R32(c.esp + 0x20u);  // 001D3DC7 mov ecx, [esp+0x20]
        c.eax = c.ecx + c.ebp * 1;  // 001D3DCB lea eax, [ecx+ebp*1]
        goto loc_001D3DE4;  // 001D3DCE jmp 0x001D3DE4
    }
    c.edx = c.edi + 0x3u;  // 001D3DD0 lea edx, [edi+0x03]
    Push(c, c.edx);  // 001D3DD3 push edx
    Push(c, c.edi);  // 001D3DD4 push edi
    c.ecx = c.esp + 0x28u;  // 001D3DD5 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001D3DDE);  // 001D3DD9 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 001D3DDE mov eax, [esp+0x20]
    c.eax = c.eax + c.ebp;  // 001D3DE2 add eax, ebp
loc_001D3DE4:
    c.esi = R32(c.eax);  // 001D3DE4 mov esi, [eax]
    Push(c, c.esi);  // 001D3DE6 push esi
    CallAt(c, R32(0x922214u), 0x001D3DED);  // 001D3DE7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001D3DED add esp, 0x04
    if (c.eax == 0) goto loc_001D3EE8;  // 001D3DF2 jz 0x001D3EE8
    Push(c, c.esi);  // 001D3DF8 push esi
    CallAt(c, 0x0011DB20, 0x001D3DFE);  // 001D3DF9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001D3DFE add esp, 0x04
    if (c.eax == 0) goto loc_001D3EE8;  // 001D3E03 jz 0x001D3EE8
    Push(c, 0x8BBE4822u);  // 001D3E09 push 0x8BBE4822
    c.ecx = c.eax;  // 001D3E0E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001D3E15);  // 001D3E10 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001D3E17 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001D3E1D jz 0x001D3E23
        c.eax = R32(c.eax);  // 001D3E1F mov eax, [eax]
        goto loc_001D3E25;  // 001D3E21 jmp 0x001D3E25
    }
    c.eax = c.ecx;  // 001D3E23 mov eax, ecx
loc_001D3E25:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001D3E27 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001D3EE8;  // 001D3E2C jz 0x001D3EE8
    if (c.ebx < R32(c.esp + 0x28u)) {  // 001D3E36 jnb 0x001D3E41
        c.ecx = R32(c.esp + 0x20u);  // 001D3E38 mov ecx, [esp+0x20]
        c.eax = c.ecx + c.ebp * 1;  // 001D3E3C lea eax, [ecx+ebp*1]
        goto loc_001D3E55;  // 001D3E3F jmp 0x001D3E55
    }
    c.edx = c.edi + 0x3u;  // 001D3E41 lea edx, [edi+0x03]
    Push(c, c.edx);  // 001D3E44 push edx
    Push(c, c.edi);  // 001D3E45 push edi
    c.ecx = c.esp + 0x28u;  // 001D3E46 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001D3E4F);  // 001D3E4A call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 001D3E4F mov eax, [esp+0x20]
    c.eax = c.eax + c.ebp;  // 001D3E53 add eax, ebp
loc_001D3E55:
    c.eax = R32(c.eax);  // 001D3E55 mov eax, [eax]
    Push(c, c.eax);  // 001D3E57 push eax
    CallAt(c, 0x0011DB20, 0x001D3E5D);  // 001D3E58 call 0x0011DB20
    c.esi = c.eax;  // 001D3E5D mov esi, eax
    c.esp = c.esp + 0x4u;  // 001D3E5F add esp, 0x04
    if (c.esi == 0) {  // 001D3E64 jnz 0x001D3E6B
        c.esi = 0x922E94u;  // 001D3E66 mov esi, 0x922E94
    }
    Push(c, 0x8BBE4822u);  // 001D3E6B push 0x8BBE4822
    c.ecx = c.esi;  // 001D3E70 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001D3E77);  // 001D3E72 call 0x0011DB70
    if (c.eax == 0) {  // 001D3E79 jnz 0x001D3E8D
        c.eax = R32(0x922EC0u);  // 001D3E7B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001D3E80 push eax
        Push(c, 0x8BBE4822u);  // 001D3E81 push 0x8BBE4822
        c.ecx = c.esi;  // 001D3E86 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001D3E8D);  // 001D3E88 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x70u);  // 001D3E8D mov ecx, [esp+0x70]
    if (R32(c.eax) != c.ecx) goto loc_001D3EE8;  // 001D3E93 jnz 0x001D3EE8
    if (c.ebx < R32(c.esp + 0x28u)) {  // 001D3E99 jnb 0x001D3EA4
        c.edx = R32(c.esp + 0x20u);  // 001D3E9B mov edx, [esp+0x20]
        c.eax = c.edx + c.ebp * 1;  // 001D3E9F lea eax, [edx+ebp*1]
        goto loc_001D3EB9;  // 001D3EA2 jmp 0x001D3EB9
    }
    c.eax = c.edi + 0x3u;  // 001D3EA4 lea eax, [edi+0x03]
    Push(c, c.eax);  // 001D3EA7 push eax
    Push(c, c.edi);  // 001D3EA8 push edi
    c.ecx = c.esp + 0x28u;  // 001D3EA9 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001D3EB2);  // 001D3EAD call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 001D3EB2 mov ecx, [esp+0x20]
    c.eax = c.ecx + c.ebp * 1;  // 001D3EB6 lea eax, [ecx+ebp*1]
loc_001D3EB9:
    c.eax = R32(c.eax);  // 001D3EB9 mov eax, [eax]
    Push(c, 0x922E90u);  // 001D3EBB push 0x922E90
    Push(c, 0x922EA0u);  // 001D3EC0 push 0x922EA0
    c.edx = c.esp + 0x78u;  // 001D3EC5 lea edx, [esp+0x78]
    Push(c, c.edx);  // 001D3EC9 push edx
    Push(c, c.ecx);  // 001D3ECA push ecx
    c.ecx = c.esp;  // 001D3ECB mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D3ECD mov [esp+0x28], esp
    Push(c, 0x1BEA50u);  // 001D3ED1 push 0x1BEA50
    Push(c, 0x0u);  // 001D3ED6 push 0x00
    Push(c, 0x0u);  // 001D3ED8 push 0x00
    Push(c, 0x0u);  // 001D3EDA push 0x00
    Push(c, 0x0u);  // 001D3EDC push 0x00
    W32(c.ecx, c.eax);  // 001D3EDE mov [ecx], eax
    CallAt(c, 0x001E4B70, 0x001D3EE5);  // 001D3EE0 call 0x001E4B70
    c.esp = c.esp + 0x24u;  // 001D3EE5 add esp, 0x24
loc_001D3EE8:
    c.ecx = R32(c.esp + 0x28u);  // 001D3EE8 mov ecx, [esp+0x28]
    c.edi = c.edi + 1u;  // 001D3EEC inc edi
    c.eax = 0u;  // 001D3EED xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 001D3EEF add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 001D3EF2 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 001D3EF7 setl al
    if (c.eax != 0) goto loc_001D3DC0;  // 001D3EFC jnz 0x001D3DC0
    c.ebp = 0u;  // 001D3F02 xor ebp, ebp
loc_001D3F04:
    c.esi = R32(0x922EF8u);  // 001D3F04 mov esi, [0x00922EF8]
    c.ebx = R32(c.esp + 0x70u);  // 001D3F0A mov ebx, [esp+0x70]
    c.eax = R32(c.esi + 0x74u);  // 001D3F0E mov eax, [esi+0x74]
    c.esi = c.esi + 0x6Cu;  // 001D3F11 add esi, 0x6C
    if (c.ebx >= c.eax) {  // 001D3F16 jb 0x001D3F27
        c.eax = c.ebx + 0x4u;  // 001D3F18 lea eax, [ebx+0x04]
        Push(c, c.eax);  // 001D3F1B push eax
        c.ecx = c.ebx + 0x1u;  // 001D3F1C lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 001D3F1F push ecx
        c.ecx = c.esi;  // 001D3F20 mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x001D3F27);  // 001D3F22 call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 001D3F27 mov eax, [esi]
    c.edi = c.ebx * 4;  // 001D3F29 lea edi, [ebx*4]
    c.ecx = R32(c.eax + c.edi * 1);  // 001D3F30 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 001D3F33 add eax, edi
    if (c.ecx != c.ebp) goto loc_001D3FB0;  // 001D3F37 jnz 0x001D3FB0
    c.esi = R32(0x922EF8u);  // 001D3F39 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0x14u);  // 001D3F3F mov eax, [esi+0x14]
    c.esi = c.esi + 0xCu;  // 001D3F42 add esi, 0x0C
    if (c.ebx >= c.eax) {  // 001D3F47 jb 0x001D3F58
        c.edx = c.ebx + 0x4u;  // 001D3F49 lea edx, [ebx+0x04]
        Push(c, c.edx);  // 001D3F4C push edx
        c.eax = c.ebx + 0x1u;  // 001D3F4D lea eax, [ebx+0x01]
        Push(c, c.eax);  // 001D3F50 push eax
        c.ecx = c.esi;  // 001D3F51 mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x001D3F58);  // 001D3F53 call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 001D3F58 mov eax, [esi]
    c.ecx = R32(c.eax + c.edi * 1);  // 001D3F5A mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 001D3F5D add eax, edi
    if (c.ecx != c.ebp) goto loc_001D3FB0;  // 001D3F61 jnz 0x001D3FB0
    c.eax = R32(c.esp + 0x20u);  // 001D3F63 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 001D3F69 mov byte ptr [esp+0x64], 0x02
    if (ua != ub) {  // 001D3F6E jz 0x001D3F79
        Push(c, c.eax);  // 001D3F70 push eax
        CallAt(c, 0x002F5E10, 0x001D3F76);  // 001D3F71 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001D3F76 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 001D3F79 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 001D3F7F mov byte ptr [esp+0x64], 0x01
    if (ua != ub) {  // 001D3F84 jz 0x001D3F8F
        Push(c, c.eax);  // 001D3F86 push eax
        CallAt(c, 0x002F5E10, 0x001D3F8C);  // 001D3F87 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001D3F8C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x38u);  // 001D3F8F mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 001D3F95 mov byte ptr [esp+0x64], 0x00
    if (ua != ub) {  // 001D3F9A jz 0x001D3FA5
        Push(c, c.eax);  // 001D3F9C push eax
        CallAt(c, 0x002F5E10, 0x001D3FA2);  // 001D3F9D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001D3FA2 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x50u);  // 001D3FA5 mov eax, [esp+0x50]
    ua = c.eax; ub = c.ebp;
    goto loc_001D468D;  // 001D3FAB jmp 0x001D468D
loc_001D3FB0:
    Push(c, c.ebp);  // 001D3FB0 push ebp
    Push(c, c.ebp);  // 001D3FB1 push ebp
    c.ecx = c.esp + 0x34u;  // 001D3FB2 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x001D3FBB);  // 001D3FB6 call 0x00015A90
    Push(c, c.ebp);  // 001D3FBB push ebp
    Push(c, c.ebp);  // 001D3FBC push ebp
    c.ecx = c.esp + 0x28u;  // 001D3FBD lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001D3FC6);  // 001D3FC1 call 0x00015A90
    Push(c, 0x14u);  // 001D3FC6 push 0x14
    CallAt(c, R32(0x922928u), 0x001D3FCE);  // 001D3FC8 call [0x00922928]
    c.ecx = R32(c.esp + 0x70u);  // 001D3FCE mov ecx, [esp+0x70]
    c.esp = c.esp + 0x4u;  // 001D3FD2 add esp, 0x04
    if (c.eax != c.ebp) {  // 001D3FD7 jz 0x001D3FF5
        c.edx = R32(c.esp + 0x74u);  // 001D3FD9 mov edx, [esp+0x74]
        W32(c.eax, 0x7FFB9Cu);  // 001D3FDD mov dword ptr [eax], 0x7FFB9C
        W32(c.eax + 0x4u, 0x1BEC70u);  // 001D3FE3 mov dword ptr [eax+0x04], 0x1BEC70
        W32(c.eax + 0x8u, c.ecx);  // 001D3FEA mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.ebx);  // 001D3FED mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.edx);  // 001D3FF0 mov [eax+0x10], edx
        goto loc_001D3FF7;  // 001D3FF3 jmp 0x001D3FF7
    }
    c.eax = 0u;  // 001D3FF5 xor eax, eax
loc_001D3FF7:
    Push(c, c.ebp);  // 001D3FF7 push ebp
    Push(c, c.eax);  // 001D3FF8 push eax
    Push(c, c.ecx);  // 001D3FF9 push ecx
    Push(c, c.ebp);  // 001D3FFA push ebp
    Push(c, c.ebp);  // 001D3FFB push ebp
    Push(c, c.ebp);  // 001D3FFC push ebp
    CallAt(c, R32(0x92216Cu), 0x001D4003);  // 001D3FFD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001D4003 add esp, 0x18
    Push(c, 0x826458u);  // 001D4006 push 0x826458
    c.ecx = c.esp + 0x14u;  // 001D400B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001D4014);  // 001D400F call 0x0011EB50
    Push(c, c.ebx);  // 001D4014 push ebx
    c.ecx = c.esp + 0x14u;  // 001D4015 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 001D4019 mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011EC30, 0x001D4023);  // 001D401E call 0x0011EC30
    c.eax = R32(0x922EF8u);  // 001D4023 mov eax, [0x00922EF8]
    if (c.eax != c.ebp) {  // 001D402A jz 0x001D4031
        c.esi = c.eax + 0x4u;  // 001D402C lea esi, [eax+0x04]
        goto loc_001D4033;  // 001D402F jmp 0x001D4033
    }
    c.esi = 0u;  // 001D4031 xor esi, esi
loc_001D4033:
    c.eax = c.esp + 0x10u;  // 001D4033 lea eax, [esp+0x10]
    Push(c, c.eax);  // 001D4037 push eax
    c.ecx = c.esp + 0x1Cu;  // 001D4038 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001D403C push ecx
    CallAt(c, 0x0011D8B0, 0x001D4042);  // 001D403D call 0x0011D8B0
    c.edx = R32(c.eax);  // 001D4042 mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 001D4044 add esp, 0x08
    Push(c, c.edx);  // 001D4047 push edx
    Push(c, c.ecx);  // 001D4048 push ecx
    c.ecx = R32(c.esi);  // 001D4049 mov ecx, [esi]
    c.eax = c.esp;  // 001D404B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001D404D mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 001D4051 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x001D4058);  // 001D4053 call 0x0011E570
    c.edx = c.esp + 0x1Cu;  // 001D4058 lea edx, [esp+0x1C]
    Push(c, 0x823550u);  // 001D405C push 0x823550
    Push(c, c.edx);  // 001D4061 push edx
    CallAt(c, 0x0011A6B0, 0x001D4067);  // 001D4062 call 0x0011A6B0
    Push(c, 0x82E058u);  // 001D4067 push 0x82E058
    Push(c, c.eax);  // 001D406C push eax
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 001D406D mov byte ptr [esp+0x7C], 0x05
    CallAt(c, 0x0011D7C0, 0x001D4077);  // 001D4072 call 0x0011D7C0
    c.esp = c.esp + 0x18u;  // 001D4077 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 001D407A lea ecx, [esp+0x14]
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 001D407E mov byte ptr [esp+0x64], 0x04
    CallAt(c, 0x0011D640, 0x001D4088);  // 001D4083 call 0x0011D640
    c.esi = R32(0x922EF8u);  // 001D4088 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0xECu);  // 001D408E mov eax, [esi+0xEC]
    c.esi = c.esi + 0xE4u;  // 001D4094 add esi, 0xE4
    if (c.ebx >= c.eax) {  // 001D409C jb 0x001D40AD
        c.eax = c.ebx + 0x4u;  // 001D409E lea eax, [ebx+0x04]
        Push(c, c.eax);  // 001D40A1 push eax
        c.ecx = c.ebx + 0x1u;  // 001D40A2 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 001D40A5 push ecx
        c.ecx = c.esi;  // 001D40A6 mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x001D40AD);  // 001D40A8 call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 001D40AD mov eax, [esi]
    c.edx = c.esp + 0x20u;  // 001D40AF lea edx, [esp+0x20]
    c.eax = c.eax + c.edi;  // 001D40B3 add eax, edi
    Push(c, c.edx);  // 001D40B5 push edx
    W32(c.eax, 0x1u);  // 001D40B6 mov dword ptr [eax], 0x01
    CallAt(c, R32(0x9223D4u), 0x001D40C2);  // 001D40BC call [0x009223D4]
    c.esp = c.esp + 0x4u;  // 001D40C2 add esp, 0x04
    W32(c.esp + 0x44u, c.ebp);  // 001D40C5 mov [esp+0x44], ebp
    W32(c.esp + 0x48u, c.ebp);  // 001D40C9 mov [esp+0x48], ebp
    W32(c.esp + 0x4Cu, c.ebp);  // 001D40CD mov [esp+0x4C], ebp
    c.ecx = R32(c.esp + 0x28u);  // 001D40D1 mov ecx, [esp+0x28]
    c.eax = 0u;  // 001D40D5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 001D40D9 setnle al
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 001D40DC mov byte ptr [esp+0x64], 0x06
    if (c.eax == c.ebp) goto loc_001D42FB;  // 001D40E3 jz 0x001D42FB
    c.ebp = 0u;  // 001D40E9 xor ebp, ebp
    c.edi = 0x1u;  // 001D40EB mov edi, 0x01
loc_001D40F0:
    c.eax = c.edi - 0x1u;  // 001D40F0 lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 001D40F5 jnb 0x001D40FF
        c.eax = R32(c.esp + 0x20u);  // 001D40F7 mov eax, [esp+0x20]
        c.eax = c.eax + c.ebp;  // 001D40FB add eax, ebp
        goto loc_001D4114;  // 001D40FD jmp 0x001D4114
    }
    c.ecx = c.edi + 0x3u;  // 001D40FF lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 001D4102 push ecx
    Push(c, c.edi);  // 001D4103 push edi
    c.ecx = c.esp + 0x28u;  // 001D4104 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001D410D);  // 001D4108 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 001D410D mov edx, [esp+0x20]
    c.eax = c.edx + c.ebp * 1;  // 001D4111 lea eax, [edx+ebp*1]
loc_001D4114:
    c.esi = R32(c.eax);  // 001D4114 mov esi, [eax]
    Push(c, c.esi);  // 001D4116 push esi
    CallAt(c, R32(0x922214u), 0x001D411D);  // 001D4117 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001D411D add esp, 0x04
    if (c.eax == 0) goto loc_001D41C6;  // 001D4122 jz 0x001D41C6
    Push(c, c.esi);  // 001D4128 push esi
    CallAt(c, 0x0011DB20, 0x001D412E);  // 001D4129 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001D412E add esp, 0x04
    if (c.eax == 0) goto loc_001D41C6;  // 001D4133 jz 0x001D41C6
    Push(c, 0x8BBE4822u);  // 001D4139 push 0x8BBE4822
    c.ecx = c.eax;  // 001D413E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001D4145);  // 001D4140 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001D4147 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001D414D jz 0x001D4153
        c.eax = R32(c.eax);  // 001D414F mov eax, [eax]
        goto loc_001D4155;  // 001D4151 jmp 0x001D4155
    }
    c.eax = c.ecx;  // 001D4153 mov eax, ecx
loc_001D4155:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001D4157 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001D41C6;  // 001D415C jz 0x001D41C6
    c.ecx = R32(c.esp + 0x28u);  // 001D415E mov ecx, [esp+0x28]
    c.eax = c.edi - 0x1u;  // 001D4162 lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 001D4167 jnb 0x001D4171
        c.eax = R32(c.esp + 0x20u);  // 001D4169 mov eax, [esp+0x20]
        c.eax = c.eax + c.ebp;  // 001D416D add eax, ebp
        goto loc_001D4186;  // 001D416F jmp 0x001D4186
    }
    c.ecx = c.edi + 0x3u;  // 001D4171 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 001D4174 push ecx
    Push(c, c.edi);  // 001D4175 push edi
    c.ecx = c.esp + 0x28u;  // 001D4176 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001D417F);  // 001D417A call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 001D417F mov edx, [esp+0x20]
    c.eax = c.edx + c.ebp * 1;  // 001D4183 lea eax, [edx+ebp*1]
loc_001D4186:
    c.eax = R32(c.eax);  // 001D4186 mov eax, [eax]
    Push(c, c.eax);  // 001D4188 push eax
    CallAt(c, 0x0011DB20, 0x001D418E);  // 001D4189 call 0x0011DB20
    c.esi = c.eax;  // 001D418E mov esi, eax
    c.esp = c.esp + 0x4u;  // 001D4190 add esp, 0x04
    if (c.esi == 0) {  // 001D4195 jnz 0x001D419C
        c.esi = 0x922E94u;  // 001D4197 mov esi, 0x922E94
    }
    Push(c, 0x8BBE4822u);  // 001D419C push 0x8BBE4822
    c.ecx = c.esi;  // 001D41A1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001D41A8);  // 001D41A3 call 0x0011DB70
    if (c.eax == 0) {  // 001D41AA jnz 0x001D41BE
        c.eax = R32(0x922EC0u);  // 001D41AC mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001D41B1 push eax
        Push(c, 0x8BBE4822u);  // 001D41B2 push 0x8BBE4822
        c.ecx = c.esi;  // 001D41B7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001D41BE);  // 001D41B9 call 0x0011EA10
    }
    if (R32(c.eax) == c.ebx) goto loc_001D42AE;  // 001D41C0 jz 0x001D42AE
loc_001D41C6:
    c.ecx = R32(c.esp + 0x28u);  // 001D41C6 mov ecx, [esp+0x28]
    c.eax = c.edi - 0x1u;  // 001D41CA lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 001D41CF jnb 0x001D41D9
        c.eax = R32(c.esp + 0x20u);  // 001D41D1 mov eax, [esp+0x20]
        c.eax = c.eax + c.ebp;  // 001D41D5 add eax, ebp
        goto loc_001D41EE;  // 001D41D7 jmp 0x001D41EE
    }
    c.ecx = c.edi + 0x3u;  // 001D41D9 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 001D41DC push ecx
    Push(c, c.edi);  // 001D41DD push edi
    c.ecx = c.esp + 0x28u;  // 001D41DE lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001D41E7);  // 001D41E2 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 001D41E7 mov edx, [esp+0x20]
    c.eax = c.edx + c.ebp * 1;  // 001D41EB lea eax, [edx+ebp*1]
loc_001D41EE:
    c.esi = R32(c.eax);  // 001D41EE mov esi, [eax]
    Push(c, c.esi);  // 001D41F0 push esi
    CallAt(c, R32(0x922214u), 0x001D41F7);  // 001D41F1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001D41F7 add esp, 0x04
    if (c.eax == 0) goto loc_001D42E1;  // 001D41FC jz 0x001D42E1
    Push(c, c.esi);  // 001D4202 push esi
    CallAt(c, 0x0011DB20, 0x001D4208);  // 001D4203 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001D4208 add esp, 0x04
    if (c.eax == 0) goto loc_001D42E1;  // 001D420D jz 0x001D42E1
    Push(c, 0x1AA720D8u);  // 001D4213 push 0x1AA720D8
    c.ecx = c.eax;  // 001D4218 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001D421F);  // 001D421A call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001D4221 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001D4227 jz 0x001D422D
        c.eax = R32(c.eax);  // 001D4229 mov eax, [eax]
        goto loc_001D422F;  // 001D422B jmp 0x001D422F
    }
    c.eax = c.ecx;  // 001D422D mov eax, ecx
loc_001D422F:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001D4231 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001D42E1;  // 001D4236 jz 0x001D42E1
    if (R32(c.esp + 0x74u) == c.ecx) goto loc_001D42E1;  // 001D4240 jz 0x001D42E1
    c.ecx = R32(c.esp + 0x28u);  // 001D4246 mov ecx, [esp+0x28]
    c.eax = c.edi - 0x1u;  // 001D424A lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 001D424F jnb 0x001D4259
        c.eax = R32(c.esp + 0x20u);  // 001D4251 mov eax, [esp+0x20]
        c.eax = c.eax + c.ebp;  // 001D4255 add eax, ebp
        goto loc_001D426E;  // 001D4257 jmp 0x001D426E
    }
    c.ecx = c.edi + 0x3u;  // 001D4259 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 001D425C push ecx
    Push(c, c.edi);  // 001D425D push edi
    c.ecx = c.esp + 0x28u;  // 001D425E lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001D4267);  // 001D4262 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 001D4267 mov edx, [esp+0x20]
    c.eax = c.edx + c.ebp * 1;  // 001D426B lea eax, [edx+ebp*1]
loc_001D426E:
    c.eax = R32(c.eax);  // 001D426E mov eax, [eax]
    Push(c, c.eax);  // 001D4270 push eax
    CallAt(c, 0x0011DB20, 0x001D4276);  // 001D4271 call 0x0011DB20
    c.esi = c.eax;  // 001D4276 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001D4278 add esp, 0x04
    if (c.esi == 0) {  // 001D427D jnz 0x001D4284
        c.esi = 0x922E94u;  // 001D427F mov esi, 0x922E94
    }
    Push(c, 0x1AA720D8u);  // 001D4284 push 0x1AA720D8
    c.ecx = c.esi;  // 001D4289 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001D4290);  // 001D428B call 0x0011DB70
    if (c.eax == 0) {  // 001D4292 jnz 0x001D42A6
        c.eax = R32(0x922EC0u);  // 001D4294 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001D4299 push eax
        Push(c, 0x1AA720D8u);  // 001D429A push 0x1AA720D8
        c.ecx = c.esi;  // 001D429F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001D42A6);  // 001D42A1 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x74u);  // 001D42A6 mov ecx, [esp+0x74]
    if (R32(c.eax) != c.ecx) goto loc_001D42E1;  // 001D42AC jnz 0x001D42E1
loc_001D42AE:
    c.ecx = R32(c.esp + 0x28u);  // 001D42AE mov ecx, [esp+0x28]
    c.eax = c.edi - 0x1u;  // 001D42B2 lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 001D42B7 jnb 0x001D42C2
        c.edx = R32(c.esp + 0x20u);  // 001D42B9 mov edx, [esp+0x20]
        c.eax = c.edx + c.ebp * 1;  // 001D42BD lea eax, [edx+ebp*1]
        goto loc_001D42D7;  // 001D42C0 jmp 0x001D42D7
    }
    c.eax = c.edi + 0x3u;  // 001D42C2 lea eax, [edi+0x03]
    Push(c, c.eax);  // 001D42C5 push eax
    Push(c, c.edi);  // 001D42C6 push edi
    c.ecx = c.esp + 0x28u;  // 001D42C7 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001D42D0);  // 001D42CB call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 001D42D0 mov ecx, [esp+0x20]
    c.eax = c.ecx + c.ebp * 1;  // 001D42D4 lea eax, [ecx+ebp*1]
loc_001D42D7:
    Push(c, c.eax);  // 001D42D7 push eax
    c.ecx = c.esp + 0x48u;  // 001D42D8 lea ecx, [esp+0x48]
    CallAt(c, 0x00015B50, 0x001D42E1);  // 001D42DC call 0x00015B50
loc_001D42E1:
    c.ecx = R32(c.esp + 0x28u);  // 001D42E1 mov ecx, [esp+0x28]
    c.edi = c.edi + 1u;  // 001D42E5 inc edi
    c.eax = 0u;  // 001D42E6 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 001D42E8 add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 001D42EB lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 001D42F0 setl al
    if (c.eax != 0) goto loc_001D40F0;  // 001D42F5 jnz 0x001D40F0
loc_001D42FB:
    Push(c, 0x0u);  // 001D42FB push 0x00
    Push(c, 0x0u);  // 001D42FD push 0x00
    c.ecx = c.esp + 0x28u;  // 001D42FF lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001D4308);  // 001D4303 call 0x00015A90
    c.eax = R32(c.esp + 0x48u);  // 001D4308 mov eax, [esp+0x48]
    if (c.eax == 0) goto loc_001D4621;  // 001D430E jz 0x001D4621
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x4Cu)));  // 001D4314 cvtsi2ss xmm0, [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC44u);  // 001D431A mulss xmm0, [0x0083EC44]
    Push(c, 0x826914u);  // 001D4322 push 0x826914
    c.ecx = c.esp + 0x14u;  // 001D4327 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001D432B movss [esp+0x18], xmm0
    CallAt(c, 0x0011DD20, 0x001D4336);  // 001D4331 call 0x0011DD20
    Push(c, c.ebx);  // 001D4336 push ebx
    c.ecx = c.esp + 0x14u;  // 001D4337 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EC30, 0x001D4340);  // 001D433B call 0x0011EC30
    c.eax = R32(0x922EF8u);  // 001D4340 mov eax, [0x00922EF8]
    if (c.eax != 0) {  // 001D4347 jz 0x001D434E
        c.esi = c.eax + 0x4u;  // 001D4349 lea esi, [eax+0x04]
        goto loc_001D4350;  // 001D434C jmp 0x001D4350
    }
    c.esi = 0u;  // 001D434E xor esi, esi
loc_001D4350:
    c.eax = c.esp + 0x10u;  // 001D4350 lea eax, [esp+0x10]
    Push(c, c.eax);  // 001D4354 push eax
    c.ecx = c.esp + 0x1Cu;  // 001D4355 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001D4359 push ecx
    CallAt(c, 0x0011D8B0, 0x001D435F);  // 001D435A call 0x0011D8B0
    c.eax = R32(c.eax);  // 001D435F mov eax, [eax]
    c.ecx = R32(c.esi);  // 001D4361 mov ecx, [esi]
    Push(c, c.eax);  // 001D4363 push eax
    Push(c, c.ecx);  // 001D4364 push ecx
    CallAt(c, R32(0x9221A4u), 0x001D436B);  // 001D4365 call [0x009221A4]
    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x24u)));  // 001D436B cvttss2si edx, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 001D4371 add esp, 0x0C
    c.eax = c.esp;  // 001D4374 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001D4376 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 001D437A mov [eax], edx
    Push(c, c.ecx);  // 001D437C push ecx
    c.eax = c.esp;  // 001D437D mov eax, esp
    c.edi = 0u;  // 001D437F xor edi, edi
    W32(c.esp + 0x20u, c.esp);  // 001D4381 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 001D4385 mov [eax], edi
    c.esp = c.esp - 0xCu;  // 001D4387 sub esp, 0x0C
    c.ecx = c.esp;  // 001D438A mov ecx, esp
    c.eax = c.esp + 0x58u;  // 001D438C lea eax, [esp+0x58]
    W32(c.esp + 0x2Cu, c.esp);  // 001D4390 mov [esp+0x2C], esp
    Push(c, c.eax);  // 001D4394 push eax
    W32(c.ecx, c.edi);  // 001D4395 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 001D4397 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 001D439A mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x001D43A2);  // 001D439D call 0x0045C270
    CallAt(c, 0x001C9550, 0x001D43A7);  // 001D43A2 call 0x001C9550
    c.ecx = R32(c.esp + 0x28u);  // 001D43A7 mov ecx, [esp+0x28]
    c.ebx = R32(c.esp + 0x4Cu);  // 001D43AB mov ebx, [esp+0x4C]
    c.esp = c.esp + 0x14u;  // 001D43AF add esp, 0x14
    W32(c.esp + 0x18u, c.ecx);  // 001D43B2 mov [esp+0x18], ecx
loc_001D43B6:
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 001D43B6 movss xmm1, dword ptr [esp+0x18]
    c.ebp = R32(c.esp + 0x40u);  // 001D43BC mov ebp, [esp+0x40]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 001D43C0 cvtsi2ss xmm0, edi
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001D43C7 jbe 0x001D43D0
        c.eax = 0x1u;  // 001D43C9 mov eax, 0x01
        goto loc_001D43D2;  // 001D43CE jmp 0x001D43D2
    }
    c.eax = 0u;  // 001D43D0 xor eax, eax
loc_001D43D2:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001D43D2 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001D43DD lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D4481;  // 001D43E1 jnp 0x001D4481
    Push(c, c.ebp);  // 001D43E7 push ebp
    CallAt(c, R32(0x92222Cu), 0x001D43EE);  // 001D43E8 call [0x0092222C]
    c.esi = c.eax;  // 001D43EE mov esi, eax
    c.esp = c.esp + 0x4u;  // 001D43F0 add esp, 0x04
    if (c.esi >= c.ebp) {  // 001D43F5 jb 0x001D440C
        c.edx = c.esi + 0x4u;  // 001D43F7 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001D43FA push edx
        c.eax = c.esi + 0x1u;  // 001D43FB lea eax, [esi+0x01]
        Push(c, c.eax);  // 001D43FE push eax
        c.ecx = c.esp + 0x40u;  // 001D43FF lea ecx, [esp+0x40]
        CallAt(c, 0x0045D480, 0x001D4408);  // 001D4403 call 0x0045D480
        c.ebx = R32(c.esp + 0x38u);  // 001D4408 mov ebx, [esp+0x38]
    }
    ua = c.edi; ub = R32(c.esp + 0x4Cu);
    c.ebp = c.ebx + c.esi * 4;  // 001D4410 lea ebp, [ebx+esi*4]
    if (ua < ub) {  // 001D4413 jnb 0x001D441E
        c.ecx = R32(c.esp + 0x44u);  // 001D4415 mov ecx, [esp+0x44]
        c.eax = c.ecx + c.edi * 4;  // 001D4419 lea eax, [ecx+edi*4]
        goto loc_001D4436;  // 001D441C jmp 0x001D4436
    }
    c.eax = c.edi + 0x1u;  // 001D441E lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 001D4421 lea edx, [eax+0x03]
    Push(c, c.edx);  // 001D4424 push edx
    Push(c, c.eax);  // 001D4425 push eax
    c.ecx = c.esp + 0x4Cu;  // 001D4426 lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x001D442F);  // 001D442A call 0x00015A90
    c.eax = R32(c.esp + 0x44u);  // 001D442F mov eax, [esp+0x44]
    c.eax = c.eax + c.edi * 4;  // 001D4433 lea eax, [eax+edi*4]
loc_001D4436:
    c.esi = R32(c.eax);  // 001D4436 mov esi, [eax]
    Push(c, 0x14u);  // 001D4438 push 0x14
    CallAt(c, R32(0x922928u), 0x001D4440);  // 001D443A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001D4440 add esp, 0x04
    if (c.eax != 0) {  // 001D4445 jz 0x001D4466
        c.ecx = R32(c.esp + 0x70u);  // 001D4447 mov ecx, [esp+0x70]
        W32(c.eax, 0x80E554u);  // 001D444B mov dword ptr [eax], 0x80E554
        W32(c.eax + 0x4u, 0x19A5C0u);  // 001D4451 mov dword ptr [eax+0x04], 0x19A5C0
        W32(c.eax + 0x8u, c.esi);  // 001D4458 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 001D445B mov [eax+0x0C], ecx
        c.edx = R32(c.ebp);  // 001D445E mov edx, [ebp]
        W32(c.eax + 0x10u, c.edx);  // 001D4461 mov [eax+0x10], edx
        goto loc_001D4468;  // 001D4464 jmp 0x001D4468
    }
    c.eax = 0u;  // 001D4466 xor eax, eax
loc_001D4468:
    Push(c, 0x0u);  // 001D4468 push 0x00
    Push(c, c.eax);  // 001D446A push eax
    Push(c, c.esi);  // 001D446B push esi
    Push(c, 0x0u);  // 001D446C push 0x00
    Push(c, 0x0u);  // 001D446E push 0x00
    Push(c, 0x0u);  // 001D4470 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001D4478);  // 001D4472 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001D4478 add esp, 0x18
    c.edi = c.edi + 1u;  // 001D447B inc edi
    goto loc_001D43B6;  // 001D447C jmp 0x001D43B6
loc_001D4481:
    c.ebp = R32(c.esp + 0x14u);  // 001D4481 mov ebp, [esp+0x14]
    c.ebx = R32(c.esp + 0x70u);  // 001D4485 mov ebx, [esp+0x70]
    c.edi = 0u;  // 001D4489 xor edi, edi
    W32(c.esp + 0x18u, c.ebp);  // 001D448B mov [esp+0x18], ebp
loc_001D4490:
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 001D4490 movss xmm1, dword ptr [esp+0x18]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 001D4496 cvtsi2ss xmm0, edi
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001D449D jbe 0x001D44A6
        c.eax = 0x1u;  // 001D449F mov eax, 0x01
        goto loc_001D44A8;  // 001D44A4 jmp 0x001D44A8
    }
    c.eax = 0u;  // 001D44A6 xor eax, eax
loc_001D44A8:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001D44A8 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001D44B3 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D450C;  // 001D44B7 jnp 0x001D450C
    Push(c, 0x825AC4u);  // 001D44B9 push 0x825AC4
    c.ecx = c.esp + 0x14u;  // 001D44BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x001D44C7);  // 001D44C2 call 0x0011DD20
    Push(c, c.ebx);  // 001D44C7 push ebx
    c.ecx = c.esp + 0x14u;  // 001D44C8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EC30, 0x001D44D1);  // 001D44CC call 0x0011EC30
    c.eax = R32(0x922EF8u);  // 001D44D1 mov eax, [0x00922EF8]
    if (c.eax != 0) {  // 001D44D8 jz 0x001D44DF
        c.esi = c.eax + 0x4u;  // 001D44DA lea esi, [eax+0x04]
        goto loc_001D44E1;  // 001D44DD jmp 0x001D44E1
    }
    c.esi = 0u;  // 001D44DF xor esi, esi
loc_001D44E1:
    c.eax = c.esp + 0x10u;  // 001D44E1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 001D44E5 push eax
    c.ecx = c.esp + 0x18u;  // 001D44E6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 001D44EA push ecx
    CallAt(c, 0x0011D8B0, 0x001D44F0);  // 001D44EB call 0x0011D8B0
    c.edx = R32(c.eax);  // 001D44F0 mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 001D44F2 add esp, 0x08
    Push(c, c.edx);  // 001D44F5 push edx
    Push(c, c.ecx);  // 001D44F6 push ecx
    c.ecx = R32(c.esi);  // 001D44F7 mov ecx, [esi]
    c.eax = c.esp;  // 001D44F9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001D44FB mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 001D44FF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x001D4506);  // 001D4501 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001D4506 add esp, 0x08
    c.edi = c.edi + 1u;  // 001D4509 inc edi
    goto loc_001D4490;  // 001D450A jmp 0x001D4490
loc_001D450C:
    W32(c.esp + 0x18u, c.ebp);  // 001D450C mov [esp+0x18], ebp
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 001D4510 movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001D451D lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ebp = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001D4521 cvttss2si ebp, xmm0
    if (!EvenParity(ua & ub)) {  // 001D4525 jp 0x001D452D
        c.ebp = R32(0x922EC0u);  // 001D4527 mov ebp, [0x00922EC0]
    }
    c.edx = R32(c.esp + 0x4Cu);  // 001D452D mov edx, [esp+0x4C]
    c.eax = 0u;  // 001D4531 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.edx)) ? 1u : 0u);  // 001D4535 setl al
    if (c.eax == 0) goto loc_001D4621;  // 001D453A jz 0x001D4621
    c.ebx = c.ebp + 0x1u;  // 001D4540 lea ebx, [ebp+0x01]
loc_001D4543:
    if (c.ebp < R32(c.esp + 0x4Cu)) {  // 001D4547 jnb 0x001D4552
        c.edx = R32(c.esp + 0x44u);  // 001D4549 mov edx, [esp+0x44]
        c.esi = c.edx + c.ebp * 4;  // 001D454D lea esi, [edx+ebp*4]
        goto loc_001D4567;  // 001D4550 jmp 0x001D4567
    }
    c.eax = c.ebx + 0x3u;  // 001D4552 lea eax, [ebx+0x03]
    Push(c, c.eax);  // 001D4555 push eax
    Push(c, c.ebx);  // 001D4556 push ebx
    c.ecx = c.esp + 0x4Cu;  // 001D4557 lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x001D4560);  // 001D455B call 0x00015A90
    c.ecx = R32(c.esp + 0x44u);  // 001D4560 mov ecx, [esp+0x44]
    c.esi = c.ecx + c.ebp * 4;  // 001D4564 lea esi, [ecx+ebp*4]
loc_001D4567:
    c.eax = c.esi;  // 001D4567 mov eax, esi
    c.eax = R32(c.eax);  // 001D4569 mov eax, [eax]
    Push(c, c.eax);  // 001D456B push eax
    CallAt(c, R32(0x922210u), 0x001D4572);  // 001D456C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001D4572 add esp, 0x04
    if (c.eax == 0) goto loc_001D460C;  // 001D4577 jz 0x001D460C
    c.edx = R32(c.esp + 0x40u);  // 001D457D mov edx, [esp+0x40]
    Push(c, c.edx);  // 001D4581 push edx
    CallAt(c, R32(0x92222Cu), 0x001D4588);  // 001D4582 call [0x0092222C]
    c.edi = c.eax;  // 001D4588 mov edi, eax
    c.eax = R32(c.esp + 0x44u);  // 001D458A mov eax, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 001D458E add esp, 0x04
    if (c.edi >= c.eax) {  // 001D4593 jb 0x001D45A6
        c.ecx = c.edi + 0x4u;  // 001D4595 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 001D4598 push ecx
        c.edx = c.edi + 0x1u;  // 001D4599 lea edx, [edi+0x01]
        Push(c, c.edx);  // 001D459C push edx
        c.ecx = c.esp + 0x40u;  // 001D459D lea ecx, [esp+0x40]
        CallAt(c, 0x0045D480, 0x001D45A6);  // 001D45A1 call 0x0045D480
    }
    c.eax = R32(c.esp + 0x38u);  // 001D45A6 mov eax, [esp+0x38]
    c.edi = c.eax + c.edi * 4;  // 001D45AA lea edi, [eax+edi*4]
    if (c.ebp >= R32(c.esp + 0x4Cu)) {  // 001D45B1 jb 0x001D45C8
        c.ecx = c.ebx + 0x3u;  // 001D45B3 lea ecx, [ebx+0x03]
        Push(c, c.ecx);  // 001D45B6 push ecx
        Push(c, c.ebx);  // 001D45B7 push ebx
        c.ecx = c.esp + 0x4Cu;  // 001D45B8 lea ecx, [esp+0x4C]
        CallAt(c, 0x00015A90, 0x001D45C1);  // 001D45BC call 0x00015A90
        c.edx = R32(c.esp + 0x44u);  // 001D45C1 mov edx, [esp+0x44]
        c.esi = c.edx + c.ebp * 4;  // 001D45C5 lea esi, [edx+ebp*4]
    }
    c.esi = R32(c.esi);  // 001D45C8 mov esi, [esi]
    Push(c, 0x14u);  // 001D45CA push 0x14
    CallAt(c, R32(0x922928u), 0x001D45D2);  // 001D45CC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001D45D2 add esp, 0x04
    if (c.eax != 0) {  // 001D45D7 jz 0x001D45F7
        c.ecx = R32(c.esp + 0x70u);  // 001D45D9 mov ecx, [esp+0x70]
        W32(c.eax, 0x80E554u);  // 001D45DD mov dword ptr [eax], 0x80E554
        W32(c.eax + 0x4u, 0x19A5C0u);  // 001D45E3 mov dword ptr [eax+0x04], 0x19A5C0
        W32(c.eax + 0x8u, c.esi);  // 001D45EA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 001D45ED mov [eax+0x0C], ecx
        c.edx = R32(c.edi);  // 001D45F0 mov edx, [edi]
        W32(c.eax + 0x10u, c.edx);  // 001D45F2 mov [eax+0x10], edx
        goto loc_001D45F9;  // 001D45F5 jmp 0x001D45F9
    }
    c.eax = 0u;  // 001D45F7 xor eax, eax
loc_001D45F9:
    Push(c, 0x0u);  // 001D45F9 push 0x00
    Push(c, c.eax);  // 001D45FB push eax
    Push(c, c.esi);  // 001D45FC push esi
    Push(c, 0x0u);  // 001D45FD push 0x00
    Push(c, 0x0u);  // 001D45FF push 0x00
    Push(c, 0x0u);  // 001D4601 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001D4609);  // 001D4603 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001D4609 add esp, 0x18
loc_001D460C:
    c.edx = R32(c.esp + 0x4Cu);  // 001D460C mov edx, [esp+0x4C]
    c.ebp = c.ebp + 1u;  // 001D4610 inc ebp
    c.eax = 0u;  // 001D4611 xor eax, eax
    c.ebx = c.ebx + 1u;  // 001D4613 inc ebx
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.edx)) ? 1u : 0u);  // 001D4616 setl al
    if (c.eax != 0) goto loc_001D4543;  // 001D461B jnz 0x001D4543
loc_001D4621:
    c.eax = R32(c.esp + 0x44u);  // 001D4621 mov eax, [esp+0x44]
    ua = c.eax;
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 001D4627 mov byte ptr [esp+0x64], 0x04
    if (ua != 0) {  // 001D462C jz 0x001D4637
        Push(c, c.eax);  // 001D462E push eax
        CallAt(c, 0x002F5E10, 0x001D4634);  // 001D462F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001D4634 add esp, 0x04
    }
    c.ecx = c.esp + 0x10u;  // 001D4637 lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 001D463B mov byte ptr [esp+0x64], 0x03
    CallAt(c, 0x0011D640, 0x001D4645);  // 001D4640 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 001D4645 mov eax, [esp+0x20]
    ua = c.eax;
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 001D464B mov byte ptr [esp+0x64], 0x02
    if (ua != 0) {  // 001D4650 jz 0x001D465B
        Push(c, c.eax);  // 001D4652 push eax
        CallAt(c, 0x002F5E10, 0x001D4658);  // 001D4653 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001D4658 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 001D465B mov eax, [esp+0x2C]
    ua = c.eax;
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 001D4661 mov byte ptr [esp+0x64], 0x01
    if (ua == 0) goto loc_001D4671;  // 001D4666 jz 0x001D4671
    Push(c, c.eax);  // 001D4668 push eax
    CallAt(c, 0x002F5E10, 0x001D466E);  // 001D4669 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001D466E add esp, 0x04
loc_001D4671:
    c.eax = R32(c.esp + 0x38u);  // 001D4671 mov eax, [esp+0x38]
    ua = c.eax;
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 001D4677 mov byte ptr [esp+0x64], 0x00
    if (ua != 0) {  // 001D467C jz 0x001D4687
        Push(c, c.eax);  // 001D467E push eax
        CallAt(c, 0x002F5E10, 0x001D4684);  // 001D467F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001D4684 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x50u);  // 001D4687 mov eax, [esp+0x50]
    ua = c.eax; ub = 0u;
loc_001D468D:
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 001D468D mov dword ptr [esp+0x64], 0xFFFFFFFF
    if (ua != ub) {  // 001D4695 jz 0x001D46A0
        Push(c, c.eax);  // 001D4697 push eax
        CallAt(c, 0x002F5E10, 0x001D469D);  // 001D4698 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001D469D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x5Cu);  // 001D46A0 mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 001D46A4 pop edi
    c.esi = Pop(c);  // 001D46A5 pop esi
    c.ebp = Pop(c);  // 001D46A6 pop ebp
    W32(c.fs_base, c.ecx);  // 001D46A7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001D46AE pop ebx
    c.esp = c.esp + 0x58u;  // 001D46AF add esp, 0x58
    return Ret(c);  // 001D46B2 ret
}

// BroScr_ForceShootThread (001CA420): (an actor, a target, a time) script thread: shoots at the target no matter what the actor thinks: the aim anims by the yaw, shots by the weapon kind with their pauses, until the time is over or the target dead
void BroScr_ForceShootThread(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001CA420 push 0xFFFFFFFF
    Push(c, 0x37173Cu);  // 001CA422 push 0x37173C
    c.eax = R32(c.fs_base);  // 001CA427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001CA42D push eax
    W32(c.fs_base, c.esp);  // 001CA42E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 001CA435 sub esp, 0x48
    Push(c, c.ebx);  // 001CA438 push ebx
    Push(c, c.ebp);  // 001CA439 push ebp
    Push(c, c.esi);  // 001CA43A push esi
    Push(c, c.edi);  // 001CA43B push edi
    W32(c.esp + 0x60u, 0x0u);  // 001CA43C mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9223C4u), 0x001CA44A);  // 001CA444 call [0x009223C4]
    c.ecx = R32(c.esp + 0x78u);  // 001CA44A mov ecx, [esp+0x78]
    c.esi = R32(c.esp + 0x68u);  // 001CA44E mov esi, [esp+0x68]
    W32(c.esp + 0x78u, c.ecx);  // 001CA452 mov [esp+0x78], ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001CA456 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x78u));  // 001CA45A addss xmm0, [esp+0x78]
    Push(c, 0x6730AE8u);  // 001CA460 push 0x6730AE8
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001CA465 cvttss2si edx, xmm0
    Push(c, c.esi);  // 001CA469 push esi
    W32(c.esp + 0x18u, c.edx);  // 001CA46A mov [esp+0x18], edx
    CallAt(c, R32(0x922188u), 0x001CA474);  // 001CA46E call [0x00922188]
    Push(c, 0x39894Eu);  // 001CA474 push 0x39894E
    Push(c, c.esi);  // 001CA479 push esi
    CallAt(c, R32(0x922188u), 0x001CA480);  // 001CA47A call [0x00922188]
    Push(c, 0x2CF20DE4u);  // 001CA480 push 0x2CF20DE4
    Push(c, c.esi);  // 001CA485 push esi
    CallAt(c, R32(0x922188u), 0x001CA48C);  // 001CA486 call [0x00922188]
    Push(c, c.esi);  // 001CA48C push esi
    CallAt(c, 0x0011DB20, 0x001CA492);  // 001CA48D call 0x0011DB20
    c.edi = c.eax;  // 001CA492 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 001CA494 add esp, 0x1C
    if (c.edi == 0) {  // 001CA499 jnz 0x001CA4A0
        c.edi = 0x922E94u;  // 001CA49B mov edi, 0x922E94
    }
    Push(c, 0x88C31FB5u);  // 001CA4A0 push 0x88C31FB5
    c.ecx = c.edi;  // 001CA4A5 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CA4AC);  // 001CA4A7 call 0x0011DB70
    if (c.eax == 0) {  // 001CA4AE jnz 0x001CA4C2
        c.eax = R32(0x922EC0u);  // 001CA4B0 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CA4B5 push eax
        Push(c, 0x88C31FB5u);  // 001CA4B6 push 0x88C31FB5
        c.ecx = c.edi;  // 001CA4BB mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CA4C2);  // 001CA4BD call 0x0011EA10
    }
    Push(c, c.esi);  // 001CA4C2 push esi
    W32(c.eax, 0x1u);  // 001CA4C3 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x001CA4CE);  // 001CA4C9 call 0x0011DB20
    c.ebp = c.eax;  // 001CA4CE mov ebp, eax
    c.esp = c.esp + 0x4u;  // 001CA4D0 add esp, 0x04
    if (c.ebp == 0) {  // 001CA4D5 jnz 0x001CA4DC
        c.ebp = 0x922E94u;  // 001CA4D7 mov ebp, 0x922E94
    }
    Push(c, 0x60D7DF22u);  // 001CA4DC push 0x60D7DF22
    c.ecx = c.ebp;  // 001CA4E1 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x001CA4E8);  // 001CA4E3 call 0x0011DB70
    c.edi = c.eax;  // 001CA4E8 mov edi, eax
    if (c.edi == 0) {  // 001CA4EC jnz 0x001CA502
        c.eax = R32(0x922EC0u);  // 001CA4EE mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CA4F3 push eax
        Push(c, 0x60D7DF22u);  // 001CA4F4 push 0x60D7DF22
        c.ecx = c.ebp;  // 001CA4F9 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x001CA500);  // 001CA4FB call 0x0011EA10
        c.edi = c.eax;  // 001CA500 mov edi, eax
    }
    CallAt(c, R32(0x92219Cu), 0x001CA508);  // 001CA502 call [0x0092219C]
    c.ebx = 0u;  // 001CA508 xor ebx, ebx
    Push(c, c.ebx);  // 001CA50A push ebx
    W32(c.edi, c.eax);  // 001CA50B mov [edi], eax
    CallAt(c, 0x0011E540, 0x001CA512);  // 001CA50D call 0x0011E540
    c.eax = c.esp;  // 001CA512 mov eax, esp
    W32(c.eax, c.esi);  // 001CA514 mov [eax], esi
    c.eax = c.esp + 0x2Cu;  // 001CA516 lea eax, [esp+0x2C]
    W32(c.esp + 0x30u, c.esp);  // 001CA51A mov [esp+0x30], esp
    Push(c, c.eax);  // 001CA51E push eax
    W32(c.esp + 0x1Cu, c.ebx);  // 001CA51F mov [esp+0x1C], ebx
    W32(c.esp + 0x70u, c.ebx);  // 001CA523 mov [esp+0x70], ebx
    W32(c.esp + 0x80u, c.ebx);  // 001CA527 mov [esp+0x80], ebx
    CallAt(c, 0x001A0F70, 0x001CA533);  // 001CA52E call 0x001A0F70
    Push(c, c.esi);  // 001CA533 push esi
    CallAt(c, R32(0x922DC0u), 0x001CA53A);  // 001CA534 call [0x00922DC0]
    c.esp = c.esp + 0xCu;  // 001CA53A add esp, 0x0C
    if (c.eax == 0x70B89A4u) {  // 001CA542 jnz 0x001CA555
        c.ecx = R32(0x8CF510u);  // 001CA544 mov ecx, [0x008CF510]
        c.eax = R32(0x8CF504u);  // 001CA54A mov eax, [0x008CF504]
        W32(c.esp + 0x14u, c.ecx);  // 001CA54F mov [esp+0x14], ecx
        goto loc_001CA575;  // 001CA553 jmp 0x001CA575
    }
    Push(c, c.esi);  // 001CA555 push esi
    CallAt(c, R32(0x922DC0u), 0x001CA55C);  // 001CA556 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001CA55C add esp, 0x04
    if (c.eax != 0xC1165808u) goto loc_001CA57F;  // 001CA564 jnz 0x001CA57F
    c.edx = R32(0x8CE604u);  // 001CA566 mov edx, [0x008CE604]
    c.eax = R32(0x8CE5F8u);  // 001CA56C mov eax, [0x008CE5F8]
    W32(c.esp + 0x14u, c.edx);  // 001CA571 mov [esp+0x14], edx
loc_001CA575:
    c.ebx = c.eax;  // 001CA575 mov ebx, eax
    W32(c.esp + 0x68u, c.ebx);  // 001CA577 mov [esp+0x68], ebx
    W32(c.esp + 0x78u, c.eax);  // 001CA57B mov [esp+0x78], eax
loc_001CA57F:
    c.eax = R32(0x8CF318u);  // 001CA57F mov eax, [0x008CF318]
    Push(c, 0x0u);  // 001CA584 push 0x00
    Push(c, 0x3F800000u);  // 001CA586 push 0x3F800000
    Push(c, 0x3E19999Au);  // 001CA58B push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CA590 push 0x3F800000
    Push(c, c.eax);  // 001CA595 push eax
    Push(c, c.esi);  // 001CA596 push esi
    CallAt(c, R32(0x9225D8u), 0x001CA59D);  // 001CA597 call [0x009225D8]
    Push(c, 0x3C77A48Bu);  // 001CA59D push 0x3C77A48B
    Push(c, c.esi);  // 001CA5A2 push esi
    CallAt(c, R32(0x9221A4u), 0x001CA5A9);  // 001CA5A3 call [0x009221A4]
    c.ebp = R32(c.esp + 0xA4u);  // 001CA5A9 mov ebp, [esp+0xA4]
    Push(c, c.ebp);  // 001CA5B0 push ebp
    CallAt(c, R32(0x922214u), 0x001CA5B7);  // 001CA5B1 call [0x00922214]
    c.esp = c.esp + 0x24u;  // 001CA5B7 add esp, 0x24
    if (c.eax != 0) {  // 001CA5BC jz 0x001CA632
        c.ecx = c.esp + 0x84u;  // 001CA5BE lea ecx, [esp+0x84]
        Push(c, c.ecx);  // 001CA5C5 push ecx
        Push(c, c.ecx);  // 001CA5C6 push ecx
        c.eax = c.esp;  // 001CA5C7 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 001CA5C9 mov [esp+0x34], esp
        Push(c, 0x1C02D0u);  // 001CA5CD push 0x1C02D0
        Push(c, 0x0u);  // 001CA5D2 push 0x00
        Push(c, 0x0u);  // 001CA5D4 push 0x00
        Push(c, 0x0u);  // 001CA5D6 push 0x00
        Push(c, 0x0u);  // 001CA5D8 push 0x00
        W32(c.eax, c.esi);  // 001CA5DA mov [eax], esi
        CallAt(c, 0x004B09E0, 0x001CA5E1);  // 001CA5DC call 0x004B09E0
        c.esp = c.esp + 0x1Cu;  // 001CA5E1 add esp, 0x1C
        c.edx = c.esp + 0x84u;  // 001CA5E4 lea edx, [esp+0x84]
        Push(c, c.edx);  // 001CA5EB push edx
        Push(c, c.ecx);  // 001CA5EC push ecx
        c.eax = c.esp;  // 001CA5ED mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 001CA5EF mov [esp+0x34], esp
        Push(c, 0x1ABE30u);  // 001CA5F3 push 0x1ABE30
        Push(c, 0x0u);  // 001CA5F8 push 0x00
        Push(c, 0x0u);  // 001CA5FA push 0x00
        Push(c, 0x0u);  // 001CA5FC push 0x00
        Push(c, 0x0u);  // 001CA5FE push 0x00
        W32(c.eax, c.esi);  // 001CA600 mov [eax], esi
        CallAt(c, 0x004B09E0, 0x001CA607);  // 001CA602 call 0x004B09E0
        c.esp = c.esp + 0x1Cu;  // 001CA607 add esp, 0x1C
        c.eax = c.esp + 0x84u;  // 001CA60A lea eax, [esp+0x84]
        Push(c, c.eax);  // 001CA611 push eax
        Push(c, c.ecx);  // 001CA612 push ecx
        c.eax = c.esp;  // 001CA613 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 001CA615 mov [esp+0x34], esp
        Push(c, 0x1C6BA0u);  // 001CA619 push 0x1C6BA0
        Push(c, 0x0u);  // 001CA61E push 0x00
        Push(c, 0x0u);  // 001CA620 push 0x00
        Push(c, 0x0u);  // 001CA622 push 0x00
        Push(c, 0x0u);  // 001CA624 push 0x00
        W32(c.eax, c.esi);  // 001CA626 mov [eax], esi
        CallAt(c, 0x004B09E0, 0x001CA62D);  // 001CA628 call 0x004B09E0
        c.esp = c.esp + 0x1Cu;  // 001CA62D add esp, 0x1C
        goto loc_001CA68C;  // 001CA630 jmp 0x001CA68C
    }
    c.ecx = c.esp + 0x6Cu;  // 001CA632 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 001CA636 push ecx
    Push(c, c.ecx);  // 001CA637 push ecx
    c.eax = c.esp;  // 001CA638 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001CA63A mov [esp+0x34], esp
    Push(c, 0x1C0130u);  // 001CA63E push 0x1C0130
    Push(c, 0x0u);  // 001CA643 push 0x00
    Push(c, 0x0u);  // 001CA645 push 0x00
    Push(c, 0x0u);  // 001CA647 push 0x00
    Push(c, 0x0u);  // 001CA649 push 0x00
    W32(c.eax, c.esi);  // 001CA64B mov [eax], esi
    CallAt(c, 0x001E4F00, 0x001CA652);  // 001CA64D call 0x001E4F00
    c.esp = c.esp + 0x1Cu;  // 001CA652 add esp, 0x1C
    Push(c, 0x83AD6Cu);  // 001CA655 push 0x83AD6C
    c.ecx = c.esp + 0x1Cu;  // 001CA65A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x001CA663);  // 001CA65E call 0x0011EB50
    c.edx = c.esp + 0x6Cu;  // 001CA663 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 001CA667 push edx
    Push(c, 0x0u);  // 001CA668 push 0x00
    c.eax = c.esp + 0x20u;  // 001CA66A lea eax, [esp+0x20]
    Push(c, c.eax);  // 001CA66E push eax
    Push(c, c.esi);  // 001CA66F push esi
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 001CA670 mov byte ptr [esp+0x70], 0x01
    CallAt(c, R32(0x922740u), 0x001CA67B);  // 001CA675 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001CA67B add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 001CA67E lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 001CA682 mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x001CA68C);  // 001CA687 call 0x0011D640
loc_001CA68C:
    Push(c, c.esi);  // 001CA68C push esi
    CallAt(c, 0x0011DB20, 0x001CA692);  // 001CA68D call 0x0011DB20
    c.edi = c.eax;  // 001CA692 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CA694 add esp, 0x04
    if (c.edi == 0) {  // 001CA699 jnz 0x001CA6A0
        c.edi = 0x922E94u;  // 001CA69B mov edi, 0x922E94
    }
    Push(c, 0x27CC2178u);  // 001CA6A0 push 0x27CC2178
    c.ecx = c.edi;  // 001CA6A5 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CA6AC);  // 001CA6A7 call 0x0011DB70
    if (c.eax == 0) {  // 001CA6AE jnz 0x001CA6BD
        Push(c, c.eax);  // 001CA6B0 push eax
        Push(c, 0x27CC2178u);  // 001CA6B1 push 0x27CC2178
        c.ecx = c.edi;  // 001CA6B6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CA6BD);  // 001CA6B8 call 0x0011EA10
    }
    Push(c, c.ecx);  // 001CA6BD push ecx
    W32(c.eax, c.ebp);  // 001CA6BE mov [eax], ebp
    c.eax = c.esp;  // 001CA6C0 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001CA6C2 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001CA6C6 mov [eax], esi
    CallAt(c, 0x00197350, 0x001CA6CD);  // 001CA6C8 call 0x00197350
    c.ecx = R32(c.esp + 0x70u);  // 001CA6CD mov ecx, [esp+0x70]
    W32(c.eax, c.ecx);  // 001CA6D1 mov [eax], ecx
    c.edx = R32(c.esp + 0x74u);  // 001CA6D3 mov edx, [esp+0x74]
    W32(c.eax + 0x4u, c.edx);  // 001CA6D7 mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x78u);  // 001CA6DA mov ecx, [esp+0x78]
    W32(c.eax + 0x8u, c.ecx);  // 001CA6DE mov [eax+0x08], ecx
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 001CA6E1 movss xmm1, dword ptr [esp+0x70]
    LoadSS(c, 0, R32(0x922EB8u));  // 001CA6E7 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x4u;  // 001CA6EF add esp, 0x04
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001CA6F5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001CA719;  // 001CA6F9 jp 0x001CA719
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 001CA6FB movss xmm1, dword ptr [esp+0x70]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001CA704 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001CA719;  // 001CA708 jp 0x001CA719
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 001CA70A movss xmm1, dword ptr [esp+0x74]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001CA713 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001CA755;  // 001CA717 jnp 0x001CA755
loc_001CA719:
    Push(c, c.esi);  // 001CA719 push esi
    CallAt(c, 0x0011DB20, 0x001CA71F);  // 001CA71A call 0x0011DB20
    c.edi = c.eax;  // 001CA71F mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CA721 add esp, 0x04
    if (c.edi == 0) {  // 001CA726 jnz 0x001CA72D
        c.edi = 0x922E94u;  // 001CA728 mov edi, 0x922E94
    }
    Push(c, 0x33A4EA6Cu);  // 001CA72D push 0x33A4EA6C
    c.ecx = c.edi;  // 001CA732 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CA739);  // 001CA734 call 0x0011DB70
    if (c.eax == 0) {  // 001CA73B jnz 0x001CA74F
        c.eax = R32(0x922EC0u);  // 001CA73D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CA742 push eax
        Push(c, 0x33A4EA6Cu);  // 001CA743 push 0x33A4EA6C
        c.ecx = c.edi;  // 001CA748 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CA74F);  // 001CA74A call 0x0011EA10
    }
    W32(c.eax, 0x1u);  // 001CA74F mov dword ptr [eax], 0x01
loc_001CA755:
    LoadSS(c, 0, R32(0x83EB24u));  // 001CA755 movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x922EA4u);  // 001CA75D push 0x922EA4
    c.edx = c.esp + 0x1Cu;  // 001CA762 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001CA766 push edx
    Push(c, c.ecx);  // 001CA767 push ecx
    c.eax = c.esp;  // 001CA768 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001CA76A mov [esp+0x38], esp
    Push(c, 0x1C9890u);  // 001CA76E push 0x1C9890
    Push(c, 0x0u);  // 001CA773 push 0x00
    Push(c, 0x0u);  // 001CA775 push 0x00
    Push(c, 0x0u);  // 001CA777 push 0x00
    Push(c, 0x0u);  // 001CA779 push 0x00
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001CA77B movss [esp+0x38], xmm0
    W32(c.eax, c.esi);  // 001CA781 mov [eax], esi
    CallAt(c, 0x001E4F80, 0x001CA788);  // 001CA783 call 0x001E4F80
    c.esp = c.esp + 0x20u;  // 001CA788 add esp, 0x20
    c.eax = 0xF378E0C7u;  // 001CA78B mov eax, 0xF378E0C7
    Push(c, c.eax);  // 001CA790 push eax
    Push(c, c.ecx);  // 001CA791 push ecx
    c.eax = c.esp;  // 001CA792 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001CA794 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001CA798 mov [eax], esi
    CallAt(c, 0x0011E570, 0x001CA79F);  // 001CA79A call 0x0011E570
    c.esp = c.esp + 0x4u;  // 001CA79F add esp, 0x04
    c.eax = c.esp;  // 001CA7A2 mov eax, esp
    W32(c.eax, c.esi);  // 001CA7A4 mov [eax], esi
    c.eax = c.esp + 0x1Cu;  // 001CA7A6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 001CA7AA push eax
    CallAt(c, 0x001A0F70, 0x001CA7B0);  // 001CA7AB call 0x001A0F70
    c.edx = R32(c.esp + 0x20u);  // 001CA7B0 mov edx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 001CA7B4 add esp, 0x08
    SetLow8(c.eax, (c.edx == 0xE5AA1EE7u) ? 1u : 0u);  // 001CA7BD setz al
    if ((c.eax & 0xFF) == 0) goto loc_001CA9EC;  // 001CA7C2 jz 0x001CA9EC
    c.ecx = R32(0x922EFCu);  // 001CA7C8 mov ecx, [0x00922EFC]
    c.ecx = c.ecx + 0x160u;  // 001CA7CE add ecx, 0x160
    Push(c, c.ecx);  // 001CA7D4 push ecx
    c.ecx = c.esp + 0x7Cu;  // 001CA7D5 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011D5E0, 0x001CA7DE);  // 001CA7D9 call 0x0011D5E0
    c.ecx = c.esp + 0x78u;  // 001CA7DE lea ecx, [esp+0x78]
    CallAt(c, 0x0011D640, 0x001CA7E7);  // 001CA7E2 call 0x0011D640
    c.edi = R32(c.esp + 0x14u);  // 001CA7E7 mov edi, [esp+0x14]
    Push(c, 0x0u);  // 001CA7EB push 0x00
    Push(c, 0x0u);  // 001CA7ED push 0x00
    Push(c, 0x3E19999Au);  // 001CA7EF push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CA7F4 push 0x3F800000
    Push(c, c.edi);  // 001CA7F9 push edi
    Push(c, 0x54E3B2B6u);  // 001CA7FA push 0x54E3B2B6
    Push(c, c.esi);  // 001CA7FF push esi
    CallAt(c, R32(0x9225E0u), 0x001CA806);  // 001CA800 call [0x009225E0]
    Push(c, 0x3E4CCCCDu);  // 001CA806 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001CA810);  // 001CA80B call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 001CA810 add esp, 0x1C
    W32(c.esp + 0x7Cu, c.esp);  // 001CA813 mov [esp+0x7C], esp
    c.eax = c.esp;  // 001CA817 mov eax, esp
    c.edx = c.esp + 0x7Cu;  // 001CA819 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 001CA81D push edx
    W32(c.eax, c.esi);  // 001CA81E mov [eax], esi
    CallAt(c, 0x001A27D0, 0x001CA825);  // 001CA820 call 0x001A27D0
    c.eax = R32(c.eax);  // 001CA825 mov eax, [eax]
    Push(c, 0x1u);  // 001CA827 push 0x01
    Push(c, c.eax);  // 001CA829 push eax
    Push(c, 0x3D4CCCCDu);  // 001CA82A push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001CA82F push 0x3F800000
    Push(c, c.edi);  // 001CA834 push edi
    Push(c, 0x1973C1FEu);  // 001CA835 push 0x1973C1FE
    Push(c, c.esi);  // 001CA83A push esi
    CallAt(c, R32(0x9225E0u), 0x001CA841);  // 001CA83B call [0x009225E0]
    c.esp = c.esp + 0x24u;  // 001CA841 add esp, 0x24
    CallAt(c, R32(0x9223C4u), 0x001CA84A);  // 001CA844 call [0x009223C4]
    c.edx = R32(c.esp + 0x10u);  // 001CA84A mov edx, [esp+0x10]
    c.ecx = 0u;  // 001CA84E xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 001CA852 setl cl
    c.eax = c.ecx;  // 001CA855 mov eax, ecx
    if (c.eax == 0) goto loc_001CA9D8;  // 001CA859 jz 0x001CA9D8
    c.ebx = 0x3457A259u;  // 001CA85F mov ebx, 0x3457A259
    W32(c.esp + 0x18u, c.ebx);  // 001CA864 mov [esp+0x18], ebx
loc_001CA868:
    Push(c, 0x28u);  // 001CA868 push 0x28
    CallAt(c, R32(0x92222Cu), 0x001CA870);  // 001CA86A call [0x0092222C]
    c.ebp = c.eax;  // 001CA870 mov ebp, eax
    c.ebp = c.ebp + 0x50u;  // 001CA872 add ebp, 0x50
    Push(c, c.esi);  // 001CA875 push esi
    W32(c.esp + 0x70u, c.ebp);  // 001CA876 mov [esp+0x70], ebp
    CallAt(c, 0x0011DB20, 0x001CA87F);  // 001CA87A call 0x0011DB20
    c.edi = c.eax;  // 001CA87F mov edi, eax
    c.esp = c.esp + 0x8u;  // 001CA881 add esp, 0x08
    if (c.edi == 0) {  // 001CA886 jnz 0x001CA88D
        c.edi = 0x922E94u;  // 001CA888 mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001CA88D push 0xFEDDBEA
    c.ecx = c.edi;  // 001CA892 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CA899);  // 001CA894 call 0x0011DB70
    if (c.eax == 0) {  // 001CA89B jnz 0x001CA8AF
        c.eax = R32(0x922EC0u);  // 001CA89D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CA8A2 push eax
        Push(c, 0xFEDDBEAu);  // 001CA8A3 push 0xFEDDBEA
        c.ecx = c.edi;  // 001CA8A8 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CA8AF);  // 001CA8AA call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001CA8AF mov eax, [eax]
    c.edx = 0u;  // 001CA8B1 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 001CA8B5 setl dl
    c.eax = c.edx;  // 001CA8B8 mov eax, edx
    if (c.eax != 0) {  // 001CA8BC jz 0x001CA8FA
        Push(c, c.esi);  // 001CA8BE push esi
        CallAt(c, 0x0011DB20, 0x001CA8C4);  // 001CA8BF call 0x0011DB20
        c.edi = c.eax;  // 001CA8C4 mov edi, eax
        c.esp = c.esp + 0x4u;  // 001CA8C6 add esp, 0x04
        if (c.edi == 0) {  // 001CA8CB jnz 0x001CA8D2
            c.edi = 0x922E94u;  // 001CA8CD mov edi, 0x922E94
        }
        Push(c, 0xFEDDBEAu);  // 001CA8D2 push 0xFEDDBEA
        c.ecx = c.edi;  // 001CA8D7 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001CA8DE);  // 001CA8D9 call 0x0011DB70
        if (c.eax == 0) {  // 001CA8E0 jnz 0x001CA8F4
            c.eax = R32(0x922EC0u);  // 001CA8E2 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001CA8E7 push eax
            Push(c, 0xFEDDBEAu);  // 001CA8E8 push 0xFEDDBEA
            c.ecx = c.edi;  // 001CA8ED mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001CA8F4);  // 001CA8EF call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 001CA8F4 mov eax, [eax]
        W32(c.esp + 0x68u, c.eax);  // 001CA8F6 mov [esp+0x68], eax
    }
    c.ecx = c.esp + 0x84u;  // 001CA8FA lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 001CA901 push ecx
    c.edx = c.esp + 0x14u;  // 001CA902 lea edx, [esp+0x14]
    Push(c, c.edx);  // 001CA906 push edx
    c.eax = c.esp + 0x84u;  // 001CA907 lea eax, [esp+0x84]
    Push(c, c.eax);  // 001CA90E push eax
    c.ecx = c.esp + 0x74u;  // 001CA90F lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 001CA913 push ecx
    c.edx = c.esp + 0x28u;  // 001CA914 lea edx, [esp+0x28]
    Push(c, c.edx);  // 001CA918 push edx
    Push(c, c.ecx);  // 001CA919 push ecx
    c.eax = c.esp;  // 001CA91A mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001CA91C mov [esp+0x44], esp
    Push(c, 0x1AB050u);  // 001CA920 push 0x1AB050
    Push(c, 0x0u);  // 001CA925 push 0x00
    Push(c, 0x0u);  // 001CA927 push 0x00
    Push(c, 0x0u);  // 001CA929 push 0x00
    Push(c, 0x0u);  // 001CA92B push 0x00
    W32(c.eax, c.esi);  // 001CA92D mov [eax], esi
    CallAt(c, 0x001E4D00, 0x001CA934);  // 001CA92F call 0x001E4D00
    c.esp = c.esp + 0x2Cu;  // 001CA934 add esp, 0x2C
    Push(c, c.ebx);  // 001CA937 push ebx
    Push(c, c.ecx);  // 001CA938 push ecx
    c.eax = c.esp;  // 001CA939 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 001CA93B mov [esp+0x70], esp
    W32(c.eax, c.esi);  // 001CA93F mov [eax], esi
    CallAt(c, 0x0011E570, 0x001CA946);  // 001CA941 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001CA946 add esp, 0x08
    CallAt(c, R32(0x9223C4u), 0x001CA94F);  // 001CA949 call [0x009223C4]
    c.edi = R32(c.esp + 0x10u);  // 001CA94F mov edi, [esp+0x10]
    c.ecx = 0u;  // 001CA953 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 001CA957 setl cl
    c.eax = c.ecx;  // 001CA95A mov eax, ecx
    if (c.eax == 0) goto loc_001CA9B4;  // 001CA95E jz 0x001CA9B4
    c.xmm[0] = X86Xmm{};  // 001CA960 xorps xmm0, xmm0
    Push(c, c.ecx);  // 001CA963 push ecx
    c.eax = c.esp;  // 001CA964 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 001CA966 mov [esp+0x6C], esp
    Push(c, c.ecx);  // 001CA96A push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CA96B movss [eax], xmm0
    c.eax = c.esp;  // 001CA96F mov eax, esp
    c.edx = c.esp + 0x80u;  // 001CA971 lea edx, [esp+0x80]
    W32(c.esp + 0x70u, c.esp);  // 001CA978 mov [esp+0x70], esp
    Push(c, c.edx);  // 001CA97C push edx
    W32(c.eax, c.esi);  // 001CA97D mov [eax], esi
    CallAt(c, 0x001ABB70, 0x001CA984);  // 001CA97F call 0x001ABB70
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001CA984 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 001CA986 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_001CA9B4;  // 001CA98B jz 0x001CA9B4
    c.eax = R32(0x922EA8u);  // 001CA98D mov eax, [0x00922EA8]
    c.xmm[0] = X86Xmm{};  // 001CA992 xorps xmm0, xmm0
    Push(c, c.eax);  // 001CA995 push eax
    Push(c, c.ecx);  // 001CA996 push ecx
    c.eax = c.esp;  // 001CA997 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 001CA999 mov [esp+0x70], esp
    Push(c, c.ecx);  // 001CA99D push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CA99E movss [eax], xmm0
    c.eax = c.esp;  // 001CA9A2 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 001CA9A4 mov [esp+0x74], esp
    W32(c.eax, c.esi);  // 001CA9A8 mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001CA9AF);  // 001CA9AA call 0x001C99F0
    c.esp = c.esp + 0xCu;  // 001CA9AF add esp, 0x0C
    goto loc_001CA9C1;  // 001CA9B2 jmp 0x001CA9C1
loc_001CA9B4:
    Push(c, 0x3E99999Au);  // 001CA9B4 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x001CA9BE);  // 001CA9B9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001CA9BE add esp, 0x04
loc_001CA9C1:
    CallAt(c, R32(0x9223C4u), 0x001CA9C7);  // 001CA9C1 call [0x009223C4]
    c.ecx = 0u;  // 001CA9C7 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 001CA9CB setl cl
    c.eax = c.ecx;  // 001CA9CE mov eax, ecx
    if (c.eax != 0) goto loc_001CA868;  // 001CA9D2 jnz 0x001CA868
loc_001CA9D8:
    Push(c, 0x933BE1F6u);  // 001CA9D8 push 0x933BE1F6
    Push(c, c.esi);  // 001CA9DD push esi
    CallAt(c, R32(0x9221A4u), 0x001CA9E4);  // 001CA9DE call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001CA9E4 add esp, 0x08
    goto loc_001CB2E1;  // 001CA9E7 jmp 0x001CB2E1
loc_001CA9EC:
    Push(c, c.ecx);  // 001CA9EC push ecx
    c.eax = c.esp;  // 001CA9ED mov eax, esp
    c.edx = c.esp + 0x1Cu;  // 001CA9EF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001CA9F3 push edx
    W32(c.eax, c.esi);  // 001CA9F4 mov [eax], esi
    CallAt(c, 0x001A1040, 0x001CA9FB);  // 001CA9F6 call 0x001A1040
    c.edx = R32(c.esp + 0x20u);  // 001CA9FB mov edx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 001CA9FF add esp, 0x08
    SetLow8(c.eax, (c.edx == 0x315AEFu) ? 1u : 0u);  // 001CAA08 setz al
    if ((c.eax & 0xFF) == 0) goto loc_001CAD98;  // 001CAA0D jz 0x001CAD98
    c.eax = R32(0x922EFCu);  // 001CAA13 mov eax, [0x00922EFC]
    c.eax = c.eax + 0x160u;  // 001CAA18 add eax, 0x160
    Push(c, c.eax);  // 001CAA1D push eax
    c.ecx = c.esp + 0x7Cu;  // 001CAA1E lea ecx, [esp+0x7C]
    CallAt(c, 0x0011D5E0, 0x001CAA27);  // 001CAA22 call 0x0011D5E0
    c.ecx = c.esp + 0x78u;  // 001CAA27 lea ecx, [esp+0x78]
    CallAt(c, 0x0011D640, 0x001CAA30);  // 001CAA2B call 0x0011D640
    CallAt(c, R32(0x9223C4u), 0x001CAA36);  // 001CAA30 call [0x009223C4]
    c.ebx = R32(c.esp + 0x10u);  // 001CAA36 mov ebx, [esp+0x10]
    c.ecx = 0u;  // 001CAA3A xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 001CAA3E setl cl
    c.eax = c.ecx;  // 001CAA41 mov eax, ecx
    if (c.eax == 0) goto loc_001CAD6C;  // 001CAA45 jz 0x001CAD6C
    goto loc_001CAA50;  // 001CAA4B jmp 0x001CAA50
loc_001CAA50:
    c.edi = R32(c.esp + 0x14u);  // 001CAA50 mov edi, [esp+0x14]
    Push(c, 0x0u);  // 001CAA54 push 0x00
    Push(c, 0x0u);  // 001CAA56 push 0x00
    Push(c, 0x3E19999Au);  // 001CAA58 push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CAA5D push 0x3F800000
    Push(c, c.edi);  // 001CAA62 push edi
    Push(c, 0x54E3B2B6u);  // 001CAA63 push 0x54E3B2B6
    Push(c, c.esi);  // 001CAA68 push esi
    CallAt(c, R32(0x9225E0u), 0x001CAA6F);  // 001CAA69 call [0x009225E0]
    Push(c, 0x3E4CCCCDu);  // 001CAA6F push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001CAA79);  // 001CAA74 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 001CAA79 add esp, 0x1C
    c.eax = c.esp;  // 001CAA7C mov eax, esp
    c.edx = c.esp + 0x20u;  // 001CAA7E lea edx, [esp+0x20]
    Push(c, c.edx);  // 001CAA82 push edx
    W32(c.eax, c.esi);  // 001CAA83 mov [eax], esi
    CallAt(c, 0x001A1040, 0x001CAA8A);  // 001CAA85 call 0x001A1040
    c.edx = R32(c.esp + 0x24u);  // 001CAA8A mov edx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 001CAA8E add esp, 0x08
    SetLow8(c.eax, (c.edx == 0x315AEFu) ? 1u : 0u);  // 001CAA97 setz al
    if ((c.eax & 0xFF) != 0) {  // 001CAA9C jz 0x001CAAC0
        Push(c, c.ecx);  // 001CAA9E push ecx
        c.eax = c.esp;  // 001CAA9F mov eax, esp
        W32(c.eax, c.esi);  // 001CAAA1 mov [eax], esi
        c.eax = c.esp + 0x24u;  // 001CAAA3 lea eax, [esp+0x24]
        Push(c, c.eax);  // 001CAAA7 push eax
        CallAt(c, 0x001A10C0, 0x001CAAAD);  // 001CAAA8 call 0x001A10C0
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 001CAAAD movss xmm0, dword ptr [esp+0x28]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBF8u));  // 001CAAB3 mulss xmm0, [0x0083EBF8]
        c.esp = c.esp + 0x8u;  // 001CAABB add esp, 0x08
        goto loc_001CAAC8;  // 001CAABE jmp 0x001CAAC8
    }
    LoadSS(c, 0, R32(0x83ECA0u));  // 001CAAC0 movss xmm0, dword ptr [0x0083ECA0]
loc_001CAAC8:
    Push(c, 0x1u);  // 001CAAC8 push 0x01
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001CAACA movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 001CAAD0 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001CAAD4 push ecx
    Push(c, 0x3D4CCCCDu);  // 001CAAD5 push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001CAADA push 0x3F800000
    Push(c, c.edi);  // 001CAADF push edi
    Push(c, 0x1973C1FEu);  // 001CAAE0 push 0x1973C1FE
    Push(c, c.esi);  // 001CAAE5 push esi
    CallAt(c, R32(0x9225E0u), 0x001CAAEC);  // 001CAAE6 call [0x009225E0]
    c.esp = c.esp + 0x1Cu;  // 001CAAEC add esp, 0x1C
    CallAt(c, R32(0x9223C4u), 0x001CAAF5);  // 001CAAEF call [0x009223C4]
    c.edx = 0u;  // 001CAAF5 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 001CAAF9 setl dl
    c.eax = c.edx;  // 001CAAFC mov eax, edx
    if (c.eax == 0) goto loc_001CAD51;  // 001CAB00 jz 0x001CAD51
    c.ebx = R32(c.esp + 0x10u);  // 001CAB06 mov ebx, [esp+0x10]
    c.ebx = c.ebx;  // 001CAB0A lea ebx, [ebx]
loc_001CAB10:
    Push(c, 0x8u);  // 001CAB10 push 0x08
    CallAt(c, R32(0x92222Cu), 0x001CAB18);  // 001CAB12 call [0x0092222C]
    c.edi = c.eax;  // 001CAB18 mov edi, eax
    c.edi = c.edi + 0x6u;  // 001CAB1A add edi, 0x06
    Push(c, c.esi);  // 001CAB1D push esi
    W32(c.esp + 0x70u, c.edi);  // 001CAB1E mov [esp+0x70], edi
    CallAt(c, 0x0011DB20, 0x001CAB27);  // 001CAB22 call 0x0011DB20
    c.ebp = c.eax;  // 001CAB27 mov ebp, eax
    c.esp = c.esp + 0x8u;  // 001CAB29 add esp, 0x08
    if (c.ebp == 0) {  // 001CAB2E jnz 0x001CAB35
        c.ebp = 0x922E94u;  // 001CAB30 mov ebp, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001CAB35 push 0xFEDDBEA
    c.ecx = c.ebp;  // 001CAB3A mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x001CAB41);  // 001CAB3C call 0x0011DB70
    if (c.eax == 0) {  // 001CAB43 jnz 0x001CAB57
        c.eax = R32(0x922EC0u);  // 001CAB45 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CAB4A push eax
        Push(c, 0xFEDDBEAu);  // 001CAB4B push 0xFEDDBEA
        c.ecx = c.ebp;  // 001CAB50 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x001CAB57);  // 001CAB52 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001CAB57 mov eax, [eax]
    c.ecx = 0u;  // 001CAB59 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 001CAB5D setl cl
    c.eax = c.ecx;  // 001CAB60 mov eax, ecx
    if (c.eax != 0) {  // 001CAB64 jz 0x001CABA2
        Push(c, c.esi);  // 001CAB66 push esi
        CallAt(c, 0x0011DB20, 0x001CAB6C);  // 001CAB67 call 0x0011DB20
        c.edi = c.eax;  // 001CAB6C mov edi, eax
        c.esp = c.esp + 0x4u;  // 001CAB6E add esp, 0x04
        if (c.edi == 0) {  // 001CAB73 jnz 0x001CAB7A
            c.edi = 0x922E94u;  // 001CAB75 mov edi, 0x922E94
        }
        Push(c, 0xFEDDBEAu);  // 001CAB7A push 0xFEDDBEA
        c.ecx = c.edi;  // 001CAB7F mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001CAB86);  // 001CAB81 call 0x0011DB70
        if (c.eax == 0) {  // 001CAB88 jnz 0x001CAB9C
            c.eax = R32(0x922EC0u);  // 001CAB8A mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001CAB8F push eax
            Push(c, 0xFEDDBEAu);  // 001CAB90 push 0xFEDDBEA
            c.ecx = c.edi;  // 001CAB95 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001CAB9C);  // 001CAB97 call 0x0011EA10
        }
        c.edi = R32(c.eax);  // 001CAB9C mov edi, [eax]
        W32(c.esp + 0x68u, c.edi);  // 001CAB9E mov [esp+0x68], edi
    }
    c.eax = 0u;  // 001CABA2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 001CABA6 setnle al
    if (c.eax == 0) goto loc_001CAC6E;  // 001CABAB jz 0x001CAC6E
    c.edx = R32(c.esp + 0x18u);  // 001CABB1 mov edx, [esp+0x18]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 001CABB5 cvtsi2ss xmm0, edi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBF8u));  // 001CABB9 mulss xmm0, [0x0083EBF8]
    W32(c.esp + 0x24u, c.edx);  // 001CABC1 mov [esp+0x24], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x24u);  // 001CABC5 divss xmm0, [esp+0x24]
    Push(c, 0x14u);  // 001CABCB push 0x14
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001CABCD movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x001CABD9);  // 001CABD3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001CABD9 add esp, 0x04
    if (c.eax != 0) {  // 001CABDE jz 0x001CAC00
        c.ecx = R32(c.esp + 0x28u);  // 001CABE0 mov ecx, [esp+0x28]
        W32(c.eax, 0x7F4A58u);  // 001CABE4 mov dword ptr [eax], 0x7F4A58
        W32(c.eax + 0x4u, 0x18C6A0u);  // 001CABEA mov dword ptr [eax+0x04], 0x18C6A0
        W32(c.eax + 0x8u, c.esi);  // 001CABF1 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x36F77B94u);  // 001CABF4 mov dword ptr [eax+0x0C], 0x36F77B94
        W32(c.eax + 0x10u, c.ecx);  // 001CABFB mov [eax+0x10], ecx
        goto loc_001CAC02;  // 001CABFE jmp 0x001CAC02
    }
    c.eax = 0u;  // 001CAC00 xor eax, eax
loc_001CAC02:
    Push(c, 0x0u);  // 001CAC02 push 0x00
    Push(c, c.eax);  // 001CAC04 push eax
    Push(c, c.esi);  // 001CAC05 push esi
    Push(c, 0x0u);  // 001CAC06 push 0x00
    Push(c, 0x0u);  // 001CAC08 push 0x00
    Push(c, 0x0u);  // 001CAC0A push 0x00
    CallAt(c, R32(0x922168u), 0x001CAC12);  // 001CAC0C call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001CAC12 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x001CAC1B);  // 001CAC15 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001CAC1D jz 0x001CAC29
        Push(c, 0x0u);  // 001CAC1F push 0x00
        CallAt(c, 0x0011E540, 0x001CAC26);  // 001CAC21 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001CAC26 add esp, 0x04
    }
    c.edx = c.esp + 0x84u;  // 001CAC29 lea edx, [esp+0x84]
    Push(c, c.edx);  // 001CAC30 push edx
    c.eax = c.esp + 0x14u;  // 001CAC31 lea eax, [esp+0x14]
    Push(c, c.eax);  // 001CAC35 push eax
    c.ecx = c.esp + 0x84u;  // 001CAC36 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 001CAC3D push ecx
    c.edx = c.esp + 0x74u;  // 001CAC3E lea edx, [esp+0x74]
    Push(c, c.edx);  // 001CAC42 push edx
    c.eax = c.esp + 0x34u;  // 001CAC43 lea eax, [esp+0x34]
    Push(c, c.eax);  // 001CAC47 push eax
    Push(c, c.ecx);  // 001CAC48 push ecx
    c.eax = c.esp;  // 001CAC49 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 001CAC4B mov [esp+0x48], esp
    Push(c, 0x1AB530u);  // 001CAC4F push 0x1AB530
    Push(c, 0x0u);  // 001CAC54 push 0x00
    Push(c, 0x0u);  // 001CAC56 push 0x00
    Push(c, 0x0u);  // 001CAC58 push 0x00
    Push(c, 0x0u);  // 001CAC5A push 0x00
    W32(c.esp + 0x50u, 0x36F77B94u);  // 001CAC5C mov dword ptr [esp+0x50], 0x36F77B94
    W32(c.eax, c.esi);  // 001CAC64 mov [eax], esi
    CallAt(c, 0x001E4D00, 0x001CAC6B);  // 001CAC66 call 0x001E4D00
    c.esp = c.esp + 0x2Cu;  // 001CAC6B add esp, 0x2C
loc_001CAC6E:
    CallAt(c, R32(0x9223C4u), 0x001CAC74);  // 001CAC6E call [0x009223C4]
    c.ecx = 0u;  // 001CAC74 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 001CAC78 setl cl
    c.eax = c.ecx;  // 001CAC7B mov eax, ecx
    if (c.eax != 0) {  // 001CAC7F jz 0x001CACAE
        c.xmm[0] = X86Xmm{};  // 001CAC81 xorps xmm0, xmm0
        Push(c, c.ecx);  // 001CAC84 push ecx
        c.eax = c.esp;  // 001CAC85 mov eax, esp
        W32(c.esp + 0x6Cu, c.esp);  // 001CAC87 mov [esp+0x6C], esp
        Push(c, c.ecx);  // 001CAC8B push ecx
        W32(c.eax, c.xmm[0].u[0]);  // 001CAC8C movss [eax], xmm0
        c.eax = c.esp;  // 001CAC90 mov eax, esp
        c.edx = c.esp + 0x80u;  // 001CAC92 lea edx, [esp+0x80]
        W32(c.esp + 0x70u, c.esp);  // 001CAC99 mov [esp+0x70], esp
        Push(c, c.edx);  // 001CAC9D push edx
        W32(c.eax, c.esi);  // 001CAC9E mov [eax], esi
        CallAt(c, 0x001ABB70, 0x001CACA5);  // 001CACA0 call 0x001ABB70
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001CACA5 mov cl, byte ptr [eax]
        c.esp = c.esp + 0xCu;  // 001CACA7 add esp, 0x0C
        if ((c.ecx & 0xFF) != 0) goto loc_001CACDE;  // 001CACAC jnz 0x001CACDE
    }
    c.eax = 0x36F77B94u;  // 001CACAE mov eax, 0x36F77B94
    Push(c, c.eax);  // 001CACB3 push eax
    Push(c, c.ecx);  // 001CACB4 push ecx
    c.eax = c.esp;  // 001CACB5 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 001CACB7 mov [esp+0x70], esp
    W32(c.eax, c.esi);  // 001CACBB mov [eax], esi
    CallAt(c, 0x0011E570, 0x001CACC2);  // 001CACBD call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001CACC2 add esp, 0x08
    CallAt(c, R32(0x9223C4u), 0x001CACCB);  // 001CACC5 call [0x009223C4]
    c.ecx = 0u;  // 001CACCB xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 001CACCF setl cl
    c.eax = c.ecx;  // 001CACD2 mov eax, ecx
    if (c.eax != 0) goto loc_001CAB10;  // 001CACD6 jnz 0x001CAB10
    goto loc_001CAD51;  // 001CACDC jmp 0x001CAD51
loc_001CACDE:
    c.edx = R32(0x922EA8u);  // 001CACDE mov edx, [0x00922EA8]
    c.xmm[0] = X86Xmm{};  // 001CACE4 xorps xmm0, xmm0
    Push(c, c.edx);  // 001CACE7 push edx
    Push(c, c.ecx);  // 001CACE8 push ecx
    c.eax = c.esp;  // 001CACE9 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 001CACEB mov [esp+0x70], esp
    Push(c, c.ecx);  // 001CACEF push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CACF0 movss [eax], xmm0
    c.eax = c.esp;  // 001CACF4 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 001CACF6 mov [esp+0x74], esp
    W32(c.eax, c.esi);  // 001CACFA mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001CAD01);  // 001CACFC call 0x001C99F0
    LoadSS(c, 0, R32(0x83EB24u));  // 001CAD01 movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0xCu;  // 001CAD09 add esp, 0x0C
    Push(c, 0x922EA4u);  // 001CAD0C push 0x922EA4
    c.eax = c.esp + 0x30u;  // 001CAD11 lea eax, [esp+0x30]
    Push(c, c.eax);  // 001CAD15 push eax
    Push(c, c.ecx);  // 001CAD16 push ecx
    c.eax = c.esp;  // 001CAD17 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 001CAD19 mov [esp+0x74], esp
    Push(c, 0x1C9890u);  // 001CAD1D push 0x1C9890
    Push(c, 0x0u);  // 001CAD22 push 0x00
    Push(c, 0x0u);  // 001CAD24 push 0x00
    Push(c, 0x0u);  // 001CAD26 push 0x00
    Push(c, 0x0u);  // 001CAD28 push 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 001CAD2A movss [esp+0x4C], xmm0
    W32(c.eax, c.esi);  // 001CAD30 mov [eax], esi
    CallAt(c, 0x001E4F80, 0x001CAD37);  // 001CAD32 call 0x001E4F80
    c.esp = c.esp + 0x20u;  // 001CAD37 add esp, 0x20
    c.eax = 0xF378E0C7u;  // 001CAD3A mov eax, 0xF378E0C7
    Push(c, c.eax);  // 001CAD3F push eax
    Push(c, c.ecx);  // 001CAD40 push ecx
    c.eax = c.esp;  // 001CAD41 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 001CAD43 mov [esp+0x70], esp
    W32(c.eax, c.esi);  // 001CAD47 mov [eax], esi
    CallAt(c, 0x0011E570, 0x001CAD4E);  // 001CAD49 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001CAD4E add esp, 0x08
loc_001CAD51:
    CallAt(c, R32(0x9223C4u), 0x001CAD57);  // 001CAD51 call [0x009223C4]
    c.ebx = R32(c.esp + 0x10u);  // 001CAD57 mov ebx, [esp+0x10]
    c.ecx = 0u;  // 001CAD5B xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 001CAD5F setl cl
    c.eax = c.ecx;  // 001CAD62 mov eax, ecx
    if (c.eax != 0) goto loc_001CAA50;  // 001CAD66 jnz 0x001CAA50
loc_001CAD6C:
    c.eax = R32(c.esp + 0x80u);  // 001CAD6C mov eax, [esp+0x80]
    if (c.eax != 0) {  // 001CAD75 jz 0x001CAD84
        Push(c, 0x3E800000u);  // 001CAD77 push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x001CAD81);  // 001CAD7C call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 001CAD81 add esp, 0x04
    }
    Push(c, 0x933BE1F6u);  // 001CAD84 push 0x933BE1F6
    Push(c, c.esi);  // 001CAD89 push esi
    CallAt(c, R32(0x9221A4u), 0x001CAD90);  // 001CAD8A call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001CAD90 add esp, 0x08
    goto loc_001CB2E1;  // 001CAD93 jmp 0x001CB2E1
loc_001CAD98:
    Push(c, c.ecx);  // 001CAD98 push ecx
    c.eax = c.esp;  // 001CAD99 mov eax, esp
    c.edx = c.esp + 0x30u;  // 001CAD9B lea edx, [esp+0x30]
    Push(c, c.edx);  // 001CAD9F push edx
    W32(c.eax, c.esi);  // 001CADA0 mov [eax], esi
    CallAt(c, 0x001A1040, 0x001CADA7);  // 001CADA2 call 0x001A1040
    c.edx = R32(c.esp + 0x34u);  // 001CADA7 mov edx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 001CADAB add esp, 0x08
    SetLow8(c.eax, (c.edx == 0x3819C9u) ? 1u : 0u);  // 001CADB4 setz al
    if ((c.eax & 0xFF) == 0) goto loc_001CB079;  // 001CADB9 jz 0x001CB079
    c.eax = R32(0x922EFCu);  // 001CADBF mov eax, [0x00922EFC]
    c.eax = c.eax + 0x194u;  // 001CADC4 add eax, 0x194
    Push(c, c.eax);  // 001CADC9 push eax
    c.ecx = c.esp + 0x7Cu;  // 001CADCA lea ecx, [esp+0x7C]
    CallAt(c, 0x0011D5E0, 0x001CADD3);  // 001CADCE call 0x0011D5E0
    c.ecx = c.esp + 0x78u;  // 001CADD3 lea ecx, [esp+0x78]
    CallAt(c, 0x0011D640, 0x001CADDC);  // 001CADD7 call 0x0011D640
    Push(c, 0x0u);  // 001CADDC push 0x00
    Push(c, 0x0u);  // 001CADDE push 0x00
    Push(c, 0x3E19999Au);  // 001CADE0 push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CADE5 push 0x3F800000
    Push(c, c.ebx);  // 001CADEA push ebx
    Push(c, c.esi);  // 001CADEB push esi
    CallAt(c, R32(0x9225D8u), 0x001CADF2);  // 001CADEC call [0x009225D8]
    Push(c, 0x3E4CCCCDu);  // 001CADF2 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001CADFC);  // 001CADF7 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 001CADFC add esp, 0x1C
    CallAt(c, R32(0x9223C4u), 0x001CAE05);  // 001CADFF call [0x009223C4]
    c.edx = R32(c.esp + 0x10u);  // 001CAE05 mov edx, [esp+0x10]
    c.ecx = 0u;  // 001CAE09 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 001CAE0D setl cl
    c.eax = c.ecx;  // 001CAE10 mov eax, ecx
    if (c.eax == 0) goto loc_001CB2E1;  // 001CAE14 jz 0x001CB2E1
    LoadSS(c, 0, R32(0x83EC24u));  // 001CAE1A movss xmm0, dword ptr [0x0083EC24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001CAE22 movss [esp+0x18], xmm0
    c.ebx = R32(c.esp + 0x18u);  // 001CAE28 mov ebx, [esp+0x18]
    W32(c.esp + 0x20u, c.ebx);  // 001CAE2C mov [esp+0x20], ebx
loc_001CAE30:
    c.edx = R32(c.esp + 0x68u);  // 001CAE30 mov edx, [esp+0x68]
    Push(c, 0x1u);  // 001CAE34 push 0x01
    Push(c, 0x3F800000u);  // 001CAE36 push 0x3F800000
    Push(c, 0x0u);  // 001CAE3B push 0x00
    Push(c, 0x3F800000u);  // 001CAE3D push 0x3F800000
    Push(c, c.edx);  // 001CAE42 push edx
    Push(c, 0x1973C1FEu);  // 001CAE43 push 0x1973C1FE
    Push(c, c.esi);  // 001CAE48 push esi
    CallAt(c, R32(0x9225E0u), 0x001CAE4F);  // 001CAE49 call [0x009225E0]
    c.edi = R32(c.esp + 0xA0u);  // 001CAE4F mov edi, [esp+0xA0]
    Push(c, c.edi);  // 001CAE56 push edi
    CallAt(c, R32(0x922214u), 0x001CAE5D);  // 001CAE57 call [0x00922214]
    c.esp = c.esp + 0x20u;  // 001CAE5D add esp, 0x20
    if (c.eax != 0) {  // 001CAE62 jz 0x001CAEEC
        LoadSS(c, 0, R32(0x922EB8u));  // 001CAE68 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.edi);  // 001CAE70 push edi
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001CAE71 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001CAE77 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001CAE7D movss [esp+0x40], xmm0
        CallAt(c, R32(0x922220u), 0x001CAE89);  // 001CAE83 call [0x00922220]
        c.esp = c.esp + 0x4u;  // 001CAE89 add esp, 0x04
        if (c.eax != 0) {  // 001CAE8E jz 0x001CAEC0
            c.eax = c.esp + 0x84u;  // 001CAE90 lea eax, [esp+0x84]
            Push(c, c.eax);  // 001CAE97 push eax
            c.ecx = c.esp + 0x44u;  // 001CAE98 lea ecx, [esp+0x44]
            Push(c, c.ecx);  // 001CAE9C push ecx
            CallAt(c, 0x001814E0, 0x001CAEA2);  // 001CAE9D call 0x001814E0
            c.edx = R32(c.eax);  // 001CAEA2 mov edx, [eax]
            W32(c.esp + 0x3Cu, c.edx);  // 001CAEA4 mov [esp+0x3C], edx
            c.ecx = R32(c.eax + 0x4u);  // 001CAEA8 mov ecx, [eax+0x04]
            W32(c.esp + 0x40u, c.ecx);  // 001CAEAB mov [esp+0x40], ecx
            c.edx = R32(c.eax + 0x8u);  // 001CAEAF mov edx, [eax+0x08]
            c.esp = c.esp + 0x8u;  // 001CAEB2 add esp, 0x08
            c.ecx = c.esp + 0x34u;  // 001CAEB5 lea ecx, [esp+0x34]
            W32(c.esp + 0x3Cu, c.edx);  // 001CAEB9 mov [esp+0x3C], edx
            Push(c, c.ecx);  // 001CAEBD push ecx
            goto loc_001CAEF1;  // 001CAEBE jmp 0x001CAEF1
        }
        c.eax = c.esp + 0x4Cu;  // 001CAEC0 lea eax, [esp+0x4C]
        Push(c, c.eax);  // 001CAEC4 push eax
        c.ecx = c.esp + 0x88u;  // 001CAEC5 lea ecx, [esp+0x88]
        CallAt(c, 0x00119DA0, 0x001CAED1);  // 001CAECC call 0x00119DA0
        c.ecx = R32(c.eax);  // 001CAED1 mov ecx, [eax]
        W32(c.esp + 0x34u, c.ecx);  // 001CAED3 mov [esp+0x34], ecx
        c.edx = R32(c.eax + 0x4u);  // 001CAED7 mov edx, [eax+0x04]
        W32(c.esp + 0x38u, c.edx);  // 001CAEDA mov [esp+0x38], edx
        c.eax = R32(c.eax + 0x8u);  // 001CAEDE mov eax, [eax+0x08]
        c.ecx = c.esp + 0x34u;  // 001CAEE1 lea ecx, [esp+0x34]
        W32(c.esp + 0x3Cu, c.eax);  // 001CAEE5 mov [esp+0x3C], eax
        Push(c, c.ecx);  // 001CAEE9 push ecx
        goto loc_001CAEF1;  // 001CAEEA jmp 0x001CAEF1
    }
    c.edx = c.esp + 0x6Cu;  // 001CAEEC lea edx, [esp+0x6C]
    Push(c, c.edx);  // 001CAEF0 push edx
loc_001CAEF1:
    Push(c, 0x3F800000u);  // 001CAEF1 push 0x3F800000
    Push(c, c.esi);  // 001CAEF6 push esi
    CallAt(c, R32(0x922698u), 0x001CAEFD);  // 001CAEF7 call [0x00922698]
    c.esp = c.esp + 0xCu;  // 001CAEFD add esp, 0x0C
    Push(c, c.esi);  // 001CAF00 push esi
    CallAt(c, 0x0011DB20, 0x001CAF06);  // 001CAF01 call 0x0011DB20
    c.edi = c.eax;  // 001CAF06 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CAF08 add esp, 0x04
    if (c.edi == 0) {  // 001CAF0D jnz 0x001CAF14
        c.edi = 0x922E94u;  // 001CAF0F mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001CAF14 push 0xFEDDBEA
    c.ecx = c.edi;  // 001CAF19 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CAF20);  // 001CAF1B call 0x0011DB70
    if (c.eax == 0) {  // 001CAF22 jnz 0x001CAF36
        c.eax = R32(0x922EC0u);  // 001CAF24 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CAF29 push eax
        Push(c, 0xFEDDBEAu);  // 001CAF2A push 0xFEDDBEA
        c.ecx = c.edi;  // 001CAF2F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CAF36);  // 001CAF31 call 0x0011EA10
    }
    c.ebp = R32(c.eax);  // 001CAF36 mov ebp, [eax]
    Push(c, c.esi);  // 001CAF38 push esi
    CallAt(c, 0x0011DB20, 0x001CAF3E);  // 001CAF39 call 0x0011DB20
    c.edi = c.eax;  // 001CAF3E mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CAF40 add esp, 0x04
    if (c.edi == 0) {  // 001CAF45 jnz 0x001CAF4C
        c.edi = 0x922E94u;  // 001CAF47 mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001CAF4C push 0xFEDDBEA
    c.ecx = c.edi;  // 001CAF51 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CAF58);  // 001CAF53 call 0x0011DB70
    if (c.eax == 0) {  // 001CAF5A jnz 0x001CAF6E
        c.eax = R32(0x922EC0u);  // 001CAF5C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CAF61 push eax
        Push(c, 0xFEDDBEAu);  // 001CAF62 push 0xFEDDBEA
        c.ecx = c.edi;  // 001CAF67 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CAF6E);  // 001CAF69 call 0x0011EA10
    }
    Push(c, c.ecx);  // 001CAF6E push ecx
    c.ebp = c.ebp - 1u;  // 001CAF6F dec ebp
    W32(c.eax, c.ebp);  // 001CAF70 mov [eax], ebp
    c.eax = c.esp;  // 001CAF72 mov eax, esp
    W32(c.eax, c.esi);  // 001CAF74 mov [eax], esi
    c.eax = c.esp + 0x20u;  // 001CAF76 lea eax, [esp+0x20]
    W32(c.esp + 0x34u, c.esp);  // 001CAF7A mov [esp+0x34], esp
    Push(c, c.eax);  // 001CAF7E push eax
    CallAt(c, 0x001A2840, 0x001CAF84);  // 001CAF7F call 0x001A2840
    c.edi = R32(c.eax);  // 001CAF84 mov edi, [eax]
    c.esp = c.esp + 0x8u;  // 001CAF86 add esp, 0x08
    W32(c.esp + 0x24u, c.edi);  // 001CAF89 mov [esp+0x24], edi
    CallAt(c, R32(0x9223C4u), 0x001CAF93);  // 001CAF8D call [0x009223C4]
    c.edx = R32(c.esp + 0x10u);  // 001CAF93 mov edx, [esp+0x10]
    c.ecx = 0u;  // 001CAF97 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 001CAF9B setl cl
    c.eax = c.ecx;  // 001CAF9E mov eax, ecx
    if (c.eax == 0) goto loc_001CAFF8;  // 001CAFA2 jz 0x001CAFF8
    c.xmm[0] = X86Xmm{};  // 001CAFA4 xorps xmm0, xmm0
    Push(c, c.ecx);  // 001CAFA7 push ecx
    c.eax = c.esp;  // 001CAFA8 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001CAFAA mov [esp+0x34], esp
    Push(c, c.ecx);  // 001CAFAE push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CAFAF movss [eax], xmm0
    c.eax = c.esp;  // 001CAFB3 mov eax, esp
    c.edx = c.esp + 0x80u;  // 001CAFB5 lea edx, [esp+0x80]
    W32(c.esp + 0x38u, c.esp);  // 001CAFBC mov [esp+0x38], esp
    Push(c, c.edx);  // 001CAFC0 push edx
    W32(c.eax, c.esi);  // 001CAFC1 mov [eax], esi
    CallAt(c, 0x001ABB70, 0x001CAFC8);  // 001CAFC3 call 0x001ABB70
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001CAFC8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 001CAFCA add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_001CAFF8;  // 001CAFCF jz 0x001CAFF8
    c.eax = R32(0x922EA8u);  // 001CAFD1 mov eax, [0x00922EA8]
    c.xmm[0] = X86Xmm{};  // 001CAFD6 xorps xmm0, xmm0
    Push(c, c.eax);  // 001CAFD9 push eax
    Push(c, c.ecx);  // 001CAFDA push ecx
    c.eax = c.esp;  // 001CAFDB mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001CAFDD mov [esp+0x38], esp
    Push(c, c.ecx);  // 001CAFE1 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CAFE2 movss [eax], xmm0
    c.eax = c.esp;  // 001CAFE6 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001CAFE8 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001CAFEC mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001CAFF3);  // 001CAFEE call 0x001C99F0
    c.esp = c.esp + 0xCu;  // 001CAFF3 add esp, 0x0C
    goto loc_001CB059;  // 001CAFF6 jmp 0x001CB059
loc_001CAFF8:
    Push(c, c.ebx);  // 001CAFF8 push ebx
    CallAt(c, 0x0011E4F0, 0x001CAFFE);  // 001CAFF9 call 0x0011E4F0
    c.eax = R32(c.esp + 0x84u);  // 001CAFFE mov eax, [esp+0x84]
    c.esp = c.esp + 0x4u;  // 001CB005 add esp, 0x04
    if (c.eax == 0) goto loc_001CB059;  // 001CB00A jz 0x001CB059
    c.ecx = R32(c.esp + 0x18u);  // 001CB00C mov ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.edi);  // 001CB010 mov [esp+0x2C], edi
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001CB014 movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x28u, c.ecx);  // 001CB01A mov [esp+0x28], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x28u)) {  // 001CB023 jbe 0x001CB02C
        c.eax = 0x1u;  // 001CB025 mov eax, 0x01
        goto loc_001CB02E;  // 001CB02A jmp 0x001CB02E
    }
    c.eax = 0u;  // 001CB02C xor eax, eax
loc_001CB02E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001CB02E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001CB039 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001CB059;  // 001CB03D jnp 0x001CB059
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 001CB03F movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 001CB045 subss xmm0, [esp+0x20]
    Push(c, c.ecx);  // 001CB04B push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 001CB04C movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x001CB056);  // 001CB051 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001CB056 add esp, 0x04
loc_001CB059:
    CallAt(c, R32(0x9223C4u), 0x001CB05F);  // 001CB059 call [0x009223C4]
    c.edi = R32(c.esp + 0x10u);  // 001CB05F mov edi, [esp+0x10]
    c.edx = 0u;  // 001CB063 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 001CB067 setl dl
    c.eax = c.edx;  // 001CB06A mov eax, edx
    if (c.eax != 0) goto loc_001CAE30;  // 001CB06E jnz 0x001CAE30
    goto loc_001CB2E1;  // 001CB074 jmp 0x001CB2E1
loc_001CB079:
    CallAt(c, R32(0x9223C4u), 0x001CB07F);  // 001CB079 call [0x009223C4]
    c.edx = R32(c.esp + 0x10u);  // 001CB07F mov edx, [esp+0x10]
    c.ecx = 0u;  // 001CB083 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 001CB087 setl cl
    c.eax = c.ecx;  // 001CB08A mov eax, ecx
    if (c.eax == 0) goto loc_001CB2E1;  // 001CB08E jz 0x001CB2E1
    c.ebx = R32(c.esp + 0x28u);  // 001CB094 mov ebx, [esp+0x28]
loc_001CB098:
    Push(c, c.ecx);  // 001CB098 push ecx
    c.eax = c.esp;  // 001CB099 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001CB09B mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001CB09F mov [eax], esi
    CallAt(c, 0x001C98D0, 0x001CB0A6);  // 001CB0A1 call 0x001C98D0
    c.edx = R32(0x922EFCu);  // 001CB0A6 mov edx, [0x00922EFC]
    c.esp = c.esp + 0x4u;  // 001CB0AC add esp, 0x04
    c.edx = c.edx + 0x194u;  // 001CB0AF add edx, 0x194
    Push(c, c.edx);  // 001CB0B5 push edx
    c.ecx = c.esp + 0x6Cu;  // 001CB0B6 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011D5E0, 0x001CB0BF);  // 001CB0BA call 0x0011D5E0
    c.ecx = c.esp + 0x68u;  // 001CB0BF lea ecx, [esp+0x68]
    CallAt(c, 0x0011D640, 0x001CB0C8);  // 001CB0C3 call 0x0011D640
    c.edi = R32(c.esp + 0x78u);  // 001CB0C8 mov edi, [esp+0x78]
    Push(c, 0x0u);  // 001CB0CC push 0x00
    Push(c, 0x0u);  // 001CB0CE push 0x00
    Push(c, 0x3E19999Au);  // 001CB0D0 push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CB0D5 push 0x3F800000
    Push(c, c.edi);  // 001CB0DA push edi
    Push(c, c.esi);  // 001CB0DB push esi
    CallAt(c, R32(0x9225D8u), 0x001CB0E2);  // 001CB0DC call [0x009225D8]
    c.esp = c.esp + 0x18u;  // 001CB0E2 add esp, 0x18
    if (c.ebx == 0xA39D17DDu) goto loc_001CB104;  // 001CB0EB jz 0x001CB104
    if (c.ebx == 0x318FBE80u) goto loc_001CB104;  // 001CB0F3 jz 0x001CB104
    if (c.ebx == 0x45963119u) goto loc_001CB104;  // 001CB0FB jz 0x001CB104
    Push(c, 0x3E4CCCCDu);  // 001CB0FD push 0x3E4CCCCD
    goto loc_001CB109;  // 001CB102 jmp 0x001CB109
loc_001CB104:
    Push(c, 0x3F000000u);  // 001CB104 push 0x3F000000
loc_001CB109:
    CallAt(c, 0x0011E4F0, 0x001CB10E);  // 001CB109 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001CB10E add esp, 0x04
    Push(c, c.ecx);  // 001CB111 push ecx
    c.eax = c.esp;  // 001CB112 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001CB114 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001CB118 mov [eax], esi
    CallAt(c, 0x0018F550, 0x001CB11F);  // 001CB11A call 0x0018F550
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001CB11F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 001CB121 add esp, 0x04
    if ((c.ecx & 0xFF) == 0x1u) goto loc_001CB2E1;  // 001CB127 jz 0x001CB2E1
    Push(c, 0x1u);  // 001CB12D push 0x01
    Push(c, 0x3F800000u);  // 001CB12F push 0x3F800000
    Push(c, 0x0u);  // 001CB134 push 0x00
    Push(c, 0x3F800000u);  // 001CB136 push 0x3F800000
    Push(c, c.edi);  // 001CB13B push edi
    Push(c, 0x1973C1FEu);  // 001CB13C push 0x1973C1FE
    Push(c, c.esi);  // 001CB141 push esi
    CallAt(c, R32(0x9225E0u), 0x001CB148);  // 001CB142 call [0x009225E0]
    c.edi = R32(c.esp + 0xA0u);  // 001CB148 mov edi, [esp+0xA0]
    Push(c, c.edi);  // 001CB14F push edi
    CallAt(c, R32(0x922214u), 0x001CB156);  // 001CB150 call [0x00922214]
    c.esp = c.esp + 0x20u;  // 001CB156 add esp, 0x20
    if (c.eax != 0) {  // 001CB15B jz 0x001CB1E5
        LoadSS(c, 0, R32(0x922EB8u));  // 001CB161 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.edi);  // 001CB169 push edi
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001CB16A movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001CB170 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001CB176 movss [esp+0x40], xmm0
        CallAt(c, R32(0x922220u), 0x001CB182);  // 001CB17C call [0x00922220]
        c.esp = c.esp + 0x4u;  // 001CB182 add esp, 0x04
        if (c.eax != 0) {  // 001CB187 jz 0x001CB1B9
            c.eax = c.esp + 0x84u;  // 001CB189 lea eax, [esp+0x84]
            Push(c, c.eax);  // 001CB190 push eax
            c.ecx = c.esp + 0x50u;  // 001CB191 lea ecx, [esp+0x50]
            Push(c, c.ecx);  // 001CB195 push ecx
            CallAt(c, 0x001814E0, 0x001CB19B);  // 001CB196 call 0x001814E0
            c.edx = R32(c.eax);  // 001CB19B mov edx, [eax]
            W32(c.esp + 0x3Cu, c.edx);  // 001CB19D mov [esp+0x3C], edx
            c.ecx = R32(c.eax + 0x4u);  // 001CB1A1 mov ecx, [eax+0x04]
            W32(c.esp + 0x40u, c.ecx);  // 001CB1A4 mov [esp+0x40], ecx
            c.edx = R32(c.eax + 0x8u);  // 001CB1A8 mov edx, [eax+0x08]
            c.esp = c.esp + 0x8u;  // 001CB1AB add esp, 0x08
            c.ecx = c.esp + 0x34u;  // 001CB1AE lea ecx, [esp+0x34]
            W32(c.esp + 0x3Cu, c.edx);  // 001CB1B2 mov [esp+0x3C], edx
            Push(c, c.ecx);  // 001CB1B6 push ecx
            goto loc_001CB1EA;  // 001CB1B7 jmp 0x001CB1EA
        }
        c.eax = c.esp + 0x40u;  // 001CB1B9 lea eax, [esp+0x40]
        Push(c, c.eax);  // 001CB1BD push eax
        c.ecx = c.esp + 0x88u;  // 001CB1BE lea ecx, [esp+0x88]
        CallAt(c, 0x00119DA0, 0x001CB1CA);  // 001CB1C5 call 0x00119DA0
        c.ecx = R32(c.eax);  // 001CB1CA mov ecx, [eax]
        W32(c.esp + 0x34u, c.ecx);  // 001CB1CC mov [esp+0x34], ecx
        c.edx = R32(c.eax + 0x4u);  // 001CB1D0 mov edx, [eax+0x04]
        W32(c.esp + 0x38u, c.edx);  // 001CB1D3 mov [esp+0x38], edx
        c.eax = R32(c.eax + 0x8u);  // 001CB1D7 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x34u;  // 001CB1DA lea ecx, [esp+0x34]
        W32(c.esp + 0x3Cu, c.eax);  // 001CB1DE mov [esp+0x3C], eax
        Push(c, c.ecx);  // 001CB1E2 push ecx
        goto loc_001CB1EA;  // 001CB1E3 jmp 0x001CB1EA
    }
    c.edx = c.esp + 0x6Cu;  // 001CB1E5 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 001CB1E9 push edx
loc_001CB1EA:
    Push(c, 0x3F800000u);  // 001CB1EA push 0x3F800000
    Push(c, c.esi);  // 001CB1EF push esi
    CallAt(c, R32(0x922698u), 0x001CB1F6);  // 001CB1F0 call [0x00922698]
    c.esp = c.esp + 0xCu;  // 001CB1F6 add esp, 0x0C
    Push(c, c.esi);  // 001CB1F9 push esi
    CallAt(c, 0x0011DB20, 0x001CB1FF);  // 001CB1FA call 0x0011DB20
    c.edi = c.eax;  // 001CB1FF mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CB201 add esp, 0x04
    if (c.edi == 0) {  // 001CB206 jnz 0x001CB20D
        c.edi = 0x922E94u;  // 001CB208 mov edi, 0x922E94
    }
    Push(c, 0xC786FA48u);  // 001CB20D push 0xC786FA48
    c.ecx = c.edi;  // 001CB212 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CB219);  // 001CB214 call 0x0011DB70
    if (c.eax == 0) {  // 001CB21B jnz 0x001CB22F
        c.eax = R32(0x922EC0u);  // 001CB21D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CB222 push eax
        Push(c, 0xC786FA48u);  // 001CB223 push 0xC786FA48
        c.ecx = c.edi;  // 001CB228 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CB22F);  // 001CB22A call 0x0011EA10
    }
    Push(c, c.esi);  // 001CB22F push esi
    W32(c.eax, 0x1u);  // 001CB230 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x001CB23B);  // 001CB236 call 0x0011DB20
    c.edi = c.eax;  // 001CB23B mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CB23D add esp, 0x04
    if (c.edi == 0) {  // 001CB242 jnz 0x001CB249
        c.edi = 0x922E94u;  // 001CB244 mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001CB249 push 0xFEDDBEA
    c.ecx = c.edi;  // 001CB24E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CB255);  // 001CB250 call 0x0011DB70
    if (c.eax == 0) {  // 001CB257 jnz 0x001CB26B
        c.eax = R32(0x922EC0u);  // 001CB259 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CB25E push eax
        Push(c, 0xFEDDBEAu);  // 001CB25F push 0xFEDDBEA
        c.ecx = c.edi;  // 001CB264 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CB26B);  // 001CB266 call 0x0011EA10
    }
    c.ebp = R32(c.eax);  // 001CB26B mov ebp, [eax]
    Push(c, c.esi);  // 001CB26D push esi
    CallAt(c, 0x0011DB20, 0x001CB273);  // 001CB26E call 0x0011DB20
    c.edi = c.eax;  // 001CB273 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CB275 add esp, 0x04
    if (c.edi == 0) {  // 001CB27A jnz 0x001CB281
        c.edi = 0x922E94u;  // 001CB27C mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001CB281 push 0xFEDDBEA
    c.ecx = c.edi;  // 001CB286 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CB28D);  // 001CB288 call 0x0011DB70
    if (c.eax == 0) {  // 001CB28F jnz 0x001CB2A3
        c.eax = R32(0x922EC0u);  // 001CB291 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CB296 push eax
        Push(c, 0xFEDDBEAu);  // 001CB297 push 0xFEDDBEA
        c.ecx = c.edi;  // 001CB29C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CB2A3);  // 001CB29E call 0x0011EA10
    }
    Push(c, c.ecx);  // 001CB2A3 push ecx
    c.ebp = c.ebp - 1u;  // 001CB2A4 dec ebp
    W32(c.eax, c.ebp);  // 001CB2A5 mov [eax], ebp
    c.eax = c.esp;  // 001CB2A7 mov eax, esp
    W32(c.eax, c.esi);  // 001CB2A9 mov [eax], esi
    c.eax = c.esp + 0x30u;  // 001CB2AB lea eax, [esp+0x30]
    W32(c.esp + 0x34u, c.esp);  // 001CB2AF mov [esp+0x34], esp
    Push(c, c.eax);  // 001CB2B3 push eax
    CallAt(c, 0x001A2840, 0x001CB2B9);  // 001CB2B4 call 0x001A2840
    Push(c, 0x3E800000u);  // 001CB2B9 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x001CB2C3);  // 001CB2BE call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 001CB2C3 add esp, 0x0C
    CallAt(c, R32(0x9223C4u), 0x001CB2CC);  // 001CB2C6 call [0x009223C4]
    c.edx = R32(c.esp + 0x10u);  // 001CB2CC mov edx, [esp+0x10]
    c.ecx = 0u;  // 001CB2D0 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 001CB2D4 setl cl
    c.eax = c.ecx;  // 001CB2D7 mov eax, ecx
    if (c.eax != 0) goto loc_001CB098;  // 001CB2DB jnz 0x001CB098
loc_001CB2E1:
    c.ecx = c.esp + 0x7Cu;  // 001CB2E1 lea ecx, [esp+0x7C]
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 001CB2E5 mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001CB2F2);  // 001CB2ED call 0x0011D640
    c.ecx = R32(c.esp + 0x58u);  // 001CB2F2 mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 001CB2F6 pop edi
    c.esi = Pop(c);  // 001CB2F7 pop esi
    c.ebp = Pop(c);  // 001CB2F8 pop ebp
    W32(c.fs_base, c.ecx);  // 001CB2F9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001CB300 pop ebx
    c.esp = c.esp + 0x54u;  // 001CB301 add esp, 0x54
    return Ret(c);  // 001CB304 ret
}

// BroScr_AnimScript_Death (001D8080): the death script: gun dropped, the anim picked by the place hit, the damage's yaw and size, stance, speed and cover (a fall from a balcony by physics), played with its note tracks, the helmet off by chance, blood after it
void BroScr_AnimScript_Death(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 001D8080 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001D8086 push 0xFFFFFFFF
    Push(c, 0x371B43u);  // 001D8088 push 0x371B43
    Push(c, c.eax);  // 001D808D push eax
    W32(c.fs_base, c.esp);  // 001D808E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 001D8095 sub esp, 0x30
    Push(c, c.ebx);  // 001D8098 push ebx
    Push(c, c.ebp);  // 001D8099 push ebp
    Push(c, c.esi);  // 001D809A push esi
    c.esi = R32(c.esp + 0x4Cu);  // 001D809B mov esi, [esp+0x4C]
    Push(c, c.edi);  // 001D809F push edi
    Push(c, 0x7B4E7F7u);  // 001D80A0 push 0x7B4E7F7
    Push(c, c.esi);  // 001D80A5 push esi
    CallAt(c, R32(0x922188u), 0x001D80AC);  // 001D80A6 call [0x00922188]
    Push(c, c.esi);  // 001D80AC push esi
    CallAt(c, 0x0011DB20, 0x001D80B2);  // 001D80AD call 0x0011DB20
    c.edi = c.eax;  // 001D80B2 mov edi, eax
    c.esp = c.esp + 0xCu;  // 001D80B4 add esp, 0x0C
    if (c.edi == 0) {  // 001D80B9 jnz 0x001D80C0
        c.edi = 0x922E94u;  // 001D80BB mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001D80C0 push 0x175567A8
    c.ecx = c.edi;  // 001D80C5 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D80CC);  // 001D80C7 call 0x0011DB70
    if (c.eax == 0) {  // 001D80CE jnz 0x001D80E2
        c.eax = R32(0x922EB4u);  // 001D80D0 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D80D5 push eax
        Push(c, 0x175567A8u);  // 001D80D6 push 0x175567A8
        c.ecx = c.edi;  // 001D80DB mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D80E2);  // 001D80DD call 0x0011EA10
    }
    c.ebp = R32(c.eax);  // 001D80E2 mov ebp, [eax]
    Push(c, c.ecx);  // 001D80E4 push ecx
    c.eax = c.esp;  // 001D80E5 mov eax, esp
    W32(c.eax, c.esi);  // 001D80E7 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001D80E9 lea eax, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 001D80ED mov [esp+0x24], esp
    Push(c, c.eax);  // 001D80F1 push eax
    CallAt(c, 0x00194220, 0x001D80F7);  // 001D80F2 call 0x00194220
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001D80F7 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D80F9 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001D813F;  // 001D80FE jz 0x001D813F
    Push(c, c.esi);  // 001D8100 push esi
    CallAt(c, 0x0011DB20, 0x001D8106);  // 001D8101 call 0x0011DB20
    c.edi = c.eax;  // 001D8106 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D8108 add esp, 0x04
    if (c.edi == 0) {  // 001D810D jnz 0x001D8114
        c.edi = 0x922E94u;  // 001D810F mov edi, 0x922E94
    }
    Push(c, 0xE5F891D2u);  // 001D8114 push 0xE5F891D2
    c.ecx = c.edi;  // 001D8119 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D8120);  // 001D811B call 0x0011DB70
    if (c.eax == 0) {  // 001D8122 jnz 0x001D8136
        c.eax = R32(0x922EC0u);  // 001D8124 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001D8129 push eax
        Push(c, 0xE5F891D2u);  // 001D812A push 0xE5F891D2
        c.ecx = c.edi;  // 001D812F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D8136);  // 001D8131 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_001D813F;  // 001D8139 jz 0x001D813F
    SetLow8(c.ebx, 0x1u);  // 001D813B mov bl, 0x01
    goto loc_001D8141;  // 001D813D jmp 0x001D8141
loc_001D813F:
    SetLow8(c.ebx, 0u);  // 001D813F xor bl, bl
loc_001D8141:
    c.eax = 0x6730AE8u;  // 001D8141 mov eax, 0x6730AE8
    Push(c, c.eax);  // 001D8146 push eax
    Push(c, c.ecx);  // 001D8147 push ecx
    c.eax = c.esp;  // 001D8148 mov eax, esp
    W32(c.eax, c.esi);  // 001D814A mov [eax], esi
    CallAt(c, 0x001A1F50, 0x001D8151);  // 001D814C call 0x001A1F50
    c.esp = c.esp + 0x4u;  // 001D8151 add esp, 0x04
    c.eax = c.esp;  // 001D8154 mov eax, esp
    W32(c.eax, c.esi);  // 001D8156 mov [eax], esi
    CallAt(c, 0x001A2260, 0x001D815D);  // 001D8158 call 0x001A2260
    Push(c, 0x64u);  // 001D815D push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D8165);  // 001D815F call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001D8165 add esp, 0x04
    W32(c.esp + 0x18u, c.eax);  // 001D8168 mov [esp+0x18], eax
    c.eax = c.esp;  // 001D816C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001D816E mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001D8172 mov [eax], esi
    CallAt(c, 0x001AD910, 0x001D8179);  // 001D8174 call 0x001AD910
    c.esp = c.esp + 0x4u;  // 001D8179 add esp, 0x04
    if ((c.ebx & 0xFF) != 0) {  // 001D817E jz 0x001D8191
        Push(c, c.ecx);  // 001D8180 push ecx
        c.eax = c.esp;  // 001D8181 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 001D8183 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 001D8187 mov [eax], esi
        CallAt(c, 0x001835B0, 0x001D818E);  // 001D8189 call 0x001835B0
        c.esp = c.esp + 0x4u;  // 001D818E add esp, 0x04
    }
    Push(c, 0x247AFC7Fu);  // 001D8191 push 0x247AFC7F
    Push(c, c.esi);  // 001D8196 push esi
    CallAt(c, R32(0x9221A4u), 0x001D819D);  // 001D8197 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 001D819D add esp, 0x04
    c.eax = c.esp;  // 001D81A0 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001D81A2 lea ecx, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 001D81A6 mov [esp+0x24], esp
    Push(c, c.ecx);  // 001D81AA push ecx
    W32(c.eax, c.esi);  // 001D81AB mov [eax], esi
    CallAt(c, 0x001A3F10, 0x001D81B2);  // 001D81AD call 0x001A3F10
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D81B2 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D81B4 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001D82E5;  // 001D81B9 jz 0x001D82E5
    Push(c, c.esi);  // 001D81BF push esi
    CallAt(c, 0x0011DB20, 0x001D81C5);  // 001D81C0 call 0x0011DB20
    c.edi = c.eax;  // 001D81C5 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D81C7 add esp, 0x04
    if (c.edi == 0) {  // 001D81CC jnz 0x001D81D3
        c.edi = 0x922E94u;  // 001D81CE mov edi, 0x922E94
    }
    Push(c, 0xAEB1527Du);  // 001D81D3 push 0xAEB1527D
    c.ecx = c.edi;  // 001D81D8 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D81DF);  // 001D81DA call 0x0011DB70
    if (c.eax == 0) {  // 001D81E1 jnz 0x001D81F0
        Push(c, c.eax);  // 001D81E3 push eax
        Push(c, 0xAEB1527Du);  // 001D81E4 push 0xAEB1527D
        c.ecx = c.edi;  // 001D81E9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D81F0);  // 001D81EB call 0x0011EA10
    }
    c.edx = R32(0x8CF300u);  // 001D81F0 mov edx, [0x008CF300]
    c.eax = R32(c.eax);  // 001D81F6 mov eax, [eax]
    Push(c, 0x0u);  // 001D81F8 push 0x00
    Push(c, 0x3F800000u);  // 001D81FA push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D81FF push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001D8204 push 0x3F800000
    Push(c, c.edx);  // 001D8209 push edx
    Push(c, c.eax);  // 001D820A push eax
    Push(c, 0xAEB1527Du);  // 001D820B push 0xAEB1527D
    Push(c, c.esi);  // 001D8210 push esi
    CallAt(c, R32(0x9225E4u), 0x001D8217);  // 001D8211 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 001D8217 add esp, 0x1C
    c.ecx = c.esp;  // 001D821A mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 001D821C mov [esp+0x54], esp
    Push(c, 0x922E90u);  // 001D8220 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D822A);  // 001D8225 call 0x0011D5E0
    Push(c, 0x0u);  // 001D822A push 0x00
    c.eax = 0xAEB1527Du;  // 001D822C mov eax, 0xAEB1527D
    Push(c, c.eax);  // 001D8231 push eax
    Push(c, c.ecx);  // 001D8232 push ecx
    c.eax = c.esp;  // 001D8233 mov eax, esp
    W32(c.eax, c.esi);  // 001D8235 mov [eax], esi
    c.eax = c.esp + 0x60u;  // 001D8237 lea eax, [esp+0x60]
    W32(c.esp + 0x30u, c.esp);  // 001D823B mov [esp+0x30], esp
    Push(c, c.eax);  // 001D823F push eax
    CallAt(c, 0x001ADA20, 0x001D8245);  // 001D8240 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D8245 add esp, 0x14
    c.ecx = c.esp + 0x50u;  // 001D8248 lea ecx, [esp+0x50]
    CallAt(c, 0x0011D640, 0x001D8251);  // 001D824C call 0x0011D640
    Push(c, c.ecx);  // 001D8251 push ecx
    W32(c.esp + 0x54u, c.esp);  // 001D8252 mov [esp+0x54], esp
    c.eax = c.esp;  // 001D8256 mov eax, esp
    c.ecx = c.esp + 0x54u;  // 001D8258 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 001D825C push ecx
    W32(c.eax, c.esi);  // 001D825D mov [eax], esi
    CallAt(c, 0x001982B0, 0x001D8264);  // 001D825F call 0x001982B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D8264 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D8266 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001D91A4;  // 001D826B jz 0x001D91A4
    Push(c, c.ecx);  // 001D8271 push ecx
    c.eax = c.esp;  // 001D8272 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 001D8274 mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 001D8278 mov [eax], esi
    CallAt(c, 0x00198270, 0x001D827F);  // 001D827A call 0x00198270
    c.edx = R32(0x8CF300u);  // 001D827F mov edx, [0x008CF300]
    c.eax = R32(c.eax);  // 001D8285 mov eax, [eax]
    Push(c, 0x0u);  // 001D8287 push 0x00
    Push(c, 0x3F800000u);  // 001D8289 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D828E push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001D8293 push 0x3F800000
    Push(c, c.edx);  // 001D8298 push edx
    Push(c, c.eax);  // 001D8299 push eax
    Push(c, 0xAEB1527Du);  // 001D829A push 0xAEB1527D
    Push(c, c.esi);  // 001D829F push esi
    CallAt(c, R32(0x9225E4u), 0x001D82A6);  // 001D82A0 call [0x009225E4]
    c.esp = c.esp + 0x24u;  // 001D82A6 add esp, 0x24
    c.edi = 0xAEB1527Du;  // 001D82A9 mov edi, 0xAEB1527D
    c.edi = c.edi;  // 001D82AE mov edi, edi
loc_001D82B0:
    Push(c, c.ecx);  // 001D82B0 push ecx
    c.ecx = c.esp;  // 001D82B1 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001D82B3 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 001D82B7 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D82C1);  // 001D82BC call 0x0011D5E0
    Push(c, 0x0u);  // 001D82C1 push 0x00
    Push(c, c.edi);  // 001D82C3 push edi
    Push(c, c.ecx);  // 001D82C4 push ecx
    c.eax = c.esp;  // 001D82C5 mov eax, esp
    W32(c.eax, c.esi);  // 001D82C7 mov [eax], esi
    c.eax = c.esp + 0x60u;  // 001D82C9 lea eax, [esp+0x60]
    W32(c.esp + 0x30u, c.esp);  // 001D82CD mov [esp+0x30], esp
    Push(c, c.eax);  // 001D82D1 push eax
    CallAt(c, 0x001ADA20, 0x001D82D7);  // 001D82D2 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D82D7 add esp, 0x14
    c.ecx = c.esp + 0x50u;  // 001D82DA lea ecx, [esp+0x50]
    CallAt(c, 0x0011D640, 0x001D82E3);  // 001D82DE call 0x0011D640
    goto loc_001D82B0;  // 001D82E3 jmp 0x001D82B0
loc_001D82E5:
    if (c.ebp != 0x36B1A5u) {  // 001D82EB jz 0x001D830E
        Push(c, c.ebp);  // 001D82ED push ebp
        Push(c, c.ecx);  // 001D82EE push ecx
        c.eax = c.esp;  // 001D82EF mov eax, esp
        c.ecx = c.esp + 0x1Bu;  // 001D82F1 lea ecx, [esp+0x1B]
        W32(c.esp + 0x28u, c.esp);  // 001D82F5 mov [esp+0x28], esp
        Push(c, c.ecx);  // 001D82F9 push ecx
        W32(c.eax, c.esi);  // 001D82FA mov [eax], esi
        CallAt(c, 0x001B7980, 0x001D8301);  // 001D82FC call 0x001B7980
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D8301 mov cl, byte ptr [eax]
        c.esp = c.esp + 0xCu;  // 001D8303 add esp, 0x0C
        if ((c.ecx & 0xFF) != 0) goto loc_001D91A4;  // 001D8308 jnz 0x001D91A4
    }
    c.edx = R32(0x8CF300u);  // 001D830E mov edx, [0x008CF300]
    Push(c, 0x3E4CCCCDu);  // 001D8314 push 0x3E4CCCCD
    Push(c, c.edx);  // 001D8319 push edx
    Push(c, c.esi);  // 001D831A push esi
    CallAt(c, R32(0x9225D4u), 0x001D8321);  // 001D831B call [0x009225D4]
    c.esp = c.esp + 0xCu;  // 001D8321 add esp, 0x0C
    c.eax = c.esp + 0x13u;  // 001D8324 lea eax, [esp+0x13]
    Push(c, c.eax);  // 001D8328 push eax
    Push(c, c.ecx);  // 001D8329 push ecx
    c.eax = c.esp;  // 001D832A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D832C mov [esp+0x28], esp
    Push(c, 0x18DBC0u);  // 001D8330 push 0x18DBC0
    Push(c, 0x0u);  // 001D8335 push 0x00
    Push(c, 0x0u);  // 001D8337 push 0x00
    Push(c, 0x0u);  // 001D8339 push 0x00
    Push(c, 0x0u);  // 001D833B push 0x00
    W8(c.esp + 0x2Fu, uint8_t(0x1u));  // 001D833D mov byte ptr [esp+0x2F], 0x01
    W32(c.eax, c.esi);  // 001D8342 mov [eax], esi
    CallAt(c, 0x0052CB60, 0x001D8349);  // 001D8344 call 0x0052CB60
    c.esp = c.esp + 0x18u;  // 001D8349 add esp, 0x18
    c.ecx = c.esp;  // 001D834C mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001D834E mov [esp+0x24], esp
    Push(c, 0x831F60u);  // 001D8352 push 0x831F60
    CallAt(c, 0x0011EB50, 0x001D835C);  // 001D8357 call 0x0011EB50
    Push(c, c.ecx);  // 001D835C push ecx
    c.eax = c.esp;  // 001D835D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D835F mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D8363 mov [eax], esi
    CallAt(c, 0x001C70A0, 0x001D836A);  // 001D8365 call 0x001C70A0
    c.esp = c.esp + 0x8u;  // 001D836A add esp, 0x08
    Push(c, 0x0u);  // 001D836D push 0x00
    c.ecx = c.esp + 0x20u;  // 001D836F lea ecx, [esp+0x20]
    CallAt(c, 0x0011D5D0, 0x001D8378);  // 001D8373 call 0x0011D5D0
    c.ecx = R32(0x922EFCu);  // 001D8378 mov ecx, [0x00922EFC]
    Push(c, c.ecx);  // 001D837E push ecx
    c.edx = c.ecx + 0xA4u;  // 001D837F lea edx, [ecx+0xA4]
    c.ecx = c.esp;  // 001D8385 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D8387 mov [esp+0x28], esp
    Push(c, c.edx);  // 001D838B push edx
    W32(c.esp + 0x50u, 0x0u);  // 001D838C mov dword ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D5E0, 0x001D8399);  // 001D8394 call 0x0011D5E0
    Push(c, c.ecx);  // 001D8399 push ecx
    c.eax = c.esp;  // 001D839A mov eax, esp
    W32(c.eax, c.esi);  // 001D839C mov [eax], esi
    c.eax = c.esp + 0x20u;  // 001D839E lea eax, [esp+0x20]
    W32(c.esp + 0x2Cu, c.esp);  // 001D83A2 mov [esp+0x2C], esp
    Push(c, c.eax);  // 001D83A6 push eax
    CallAt(c, 0x00183710, 0x001D83AC);  // 001D83A7 call 0x00183710
    c.ecx = R32(0x922EA4u);  // 001D83AC mov ecx, [0x00922EA4]
    c.edi = R32(0x922EB4u);  // 001D83B2 mov edi, [0x00922EB4]
    c.esp = c.esp + 0xCu;  // 001D83B8 add esp, 0x0C
    Push(c, c.ecx);  // 001D83BB push ecx
    Push(c, c.ecx);  // 001D83BC push ecx
    c.ecx = c.esp;  // 001D83BD mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D83BF mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D83C3 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D83CD);  // 001D83C8 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EB20u));  // 001D83CD movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.edi);  // 001D83D5 push edi
    Push(c, c.ecx);  // 001D83D6 push ecx
    W32(c.esp + 0x30u, c.esp);  // 001D83D7 mov [esp+0x30], esp
    c.eax = c.esp;  // 001D83DB mov eax, esp
    Push(c, c.ecx);  // 001D83DD push ecx
    c.ecx = c.esp;  // 001D83DE mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001D83E0 mov [esp+0x34], esp
    Push(c, 0x922E90u);  // 001D83E4 push 0x922E90
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 001D83E9 mov byte ptr [esp+0x60], 0x01
    W32(c.eax, c.xmm[0].u[0]);  // 001D83EE movss [eax], xmm0
    CallAt(c, 0x0011D5E0, 0x001D83F7);  // 001D83F2 call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 001D83F7 mov edx, [esp+0x2C]
    Push(c, c.edx);  // 001D83FB push edx
    Push(c, c.ecx);  // 001D83FC push ecx
    c.eax = c.esp;  // 001D83FD mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001D83FF mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001D8403 mov [eax], esi
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 001D8405 mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x001C7600, 0x001D840F);  // 001D840A call 0x001C7600
    Push(c, 0x0u);  // 001D840F push 0x00
    Push(c, 0x3F800000u);  // 001D8411 push 0x3F800000
    c.eax = R32(0x8CE778u);  // 001D8416 mov eax, [0x008CE778]
    Push(c, 0x3D4CCCCDu);  // 001D841B push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001D8420 push 0x3F800000
    Push(c, c.eax);  // 001D8425 push eax
    Push(c, c.esi);  // 001D8426 push esi
    CallAt(c, R32(0x9225D8u), 0x001D842D);  // 001D8427 call [0x009225D8]
    c.esp = c.esp + 0x30u;  // 001D842D add esp, 0x30
    c.eax = c.esp;  // 001D8430 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001D8432 lea ecx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001D8436 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001D843A push ecx
    W32(c.eax, c.esi);  // 001D843B mov [eax], esi
    CallAt(c, 0x001975F0, 0x001D8442);  // 001D843D call 0x001975F0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001D8442 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D8444 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001D86AE;  // 001D8449 jz 0x001D86AE
    Push(c, c.ecx);  // 001D844F push ecx
    c.eax = c.esp;  // 001D8450 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D8452 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D8456 mov [eax], esi
    CallAt(c, 0x001975B0, 0x001D845D);  // 001D8458 call 0x001975B0
    c.ecx = R32(c.eax);  // 001D845D mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D845F add esp, 0x04
    if (c.ecx == 0) goto loc_001D86AE;  // 001D8464 jz 0x001D86AE
    Push(c, c.esi);  // 001D846A push esi
    CallAt(c, R32(0x922DC0u), 0x001D8471);  // 001D846B call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D8471 add esp, 0x04
    if (c.eax != 0x70B89A4u) goto loc_001D86AE;  // 001D8479 jnz 0x001D86AE
    Push(c, c.ecx);  // 001D847F push ecx
    c.eax = c.esp;  // 001D8480 mov eax, esp
    c.edx = c.esp + 0x17u;  // 001D8482 lea edx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001D8486 mov [esp+0x28], esp
    Push(c, c.edx);  // 001D848A push edx
    W32(c.eax, c.esi);  // 001D848B mov [eax], esi
    CallAt(c, 0x00198030, 0x001D8492);  // 001D848D call 0x00198030
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D8492 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D8494 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001D86AE;  // 001D8499 jz 0x001D86AE
    c.eax = c.esp + 0x28u;  // 001D849F lea eax, [esp+0x28]
    Push(c, c.eax);  // 001D84A3 push eax
    Push(c, c.ecx);  // 001D84A4 push ecx
    c.eax = c.esp;  // 001D84A5 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D84A7 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D84AB mov [eax], esi
    CallAt(c, 0x00197FF0, 0x001D84B2);  // 001D84AD call 0x00197FF0
    c.esp = c.esp + 0x4u;  // 001D84B2 add esp, 0x04
    c.ecx = c.eax;  // 001D84B5 mov ecx, eax
    CallAt(c, 0x00119AF0, 0x001D84BC);  // 001D84B7 call 0x00119AF0
    Push(c, c.eax);  // 001D84BC push eax
    c.ecx = c.esp + 0x38u;  // 001D84BD lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 001D84C1 push ecx
    c.ecx = c.esp + 0x58u;  // 001D84C2 lea ecx, [esp+0x58]
    CallAt(c, 0x00119DA0, 0x001D84CB);  // 001D84C6 call 0x00119DA0
    Push(c, c.eax);  // 001D84CB push eax
    CallAt(c, 0x0011A5F0, 0x001D84D1);  // 001D84CC call 0x0011A5F0
    FstpF(c, c.esp + 0x2Cu);  // 001D84D1 fstp [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 001D84D5 add esp, 0x04
    c.eax = c.esp;  // 001D84D8 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001D84DA mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001D84DE mov [eax], esi
    CallAt(c, 0x00197FF0, 0x001D84E5);  // 001D84E0 call 0x00197FF0
    c.edx = R32(c.eax);  // 001D84E5 mov edx, [eax]
    Push(c, c.edx);  // 001D84E7 push edx
    c.eax = c.esp + 0x1Bu;  // 001D84E8 lea eax, [esp+0x1B]
    Push(c, c.eax);  // 001D84EC push eax
    CallAt(c, 0x0018B200, 0x001D84F2);  // 001D84ED call 0x0018B200
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001D84F2 mov al, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 001D84F4 add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_001D8575;  // 001D84F9 jz 0x001D8575
    Push(c, c.ecx);  // 001D84FB push ecx
    c.eax = c.esp;  // 001D84FC mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001D84FE mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001D8502 mov [eax], esi
    CallAt(c, 0x00197FF0, 0x001D8509);  // 001D8504 call 0x00197FF0
    c.eax = R32(c.eax);  // 001D8509 mov eax, [eax]
    Push(c, c.eax);  // 001D850B push eax
    CallAt(c, R32(0x922AC8u), 0x001D8512);  // 001D850C call [0x00922AC8]
    x87_push(c, double(F(0x83EEACu)));  // 001D8512 fld [0x0083EEAC]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001D8518 fxch st1
    c.esp = c.esp + 0x8u;  // 001D851A add esp, 0x08
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001D851D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001D851F fstp st0
    if (da > db) {  // 001D8521 jbe 0x001D852A
        c.eax = 0x1u;  // 001D8523 mov eax, 0x01
        goto loc_001D852C;  // 001D8528 jmp 0x001D852C
    }
    c.eax = 0u;  // 001D852A xor eax, eax
loc_001D852C:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001D852C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001D8537 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D8575;  // 001D853B jnp 0x001D8575
    Push(c, c.ecx);  // 001D853D push ecx
    c.eax = c.esp;  // 001D853E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001D8540 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001D8544 mov [eax], esi
    CallAt(c, 0x00197FF0, 0x001D854B);  // 001D8546 call 0x00197FF0
    c.eax = R32(c.eax);  // 001D854B mov eax, [eax]
    Push(c, c.eax);  // 001D854D push eax
    CallAt(c, R32(0x922AC8u), 0x001D8554);  // 001D854E call [0x00922AC8]
    FstpF(c, c.esp + 0x20u);  // 001D8554 fstp [esp+0x20]
    c.eax = R32(c.esp + 0x20u);  // 001D8558 mov eax, [esp+0x20]
    W32(c.esp + 0x20u, c.eax);  // 001D855C mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001D8560 movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x28u, c.eax);  // 001D8566 mov [esp+0x28], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x28u);  // 001D856A mulss xmm0, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 001D8570 add esp, 0x08
    goto loc_001D857D;  // 001D8573 jmp 0x001D857D
loc_001D8575:
    LoadSS(c, 0, R32(0x83EFF8u));  // 001D8575 movss xmm0, dword ptr [0x0083EFF8]
loc_001D857D:
    c.edx = R32(c.esp + 0x24u);  // 001D857D mov edx, [esp+0x24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001D8581 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 001D8587 mov ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.ecx);  // 001D858B mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001D858F movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x24u, c.edx);  // 001D8595 mov [esp+0x24], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 001D859E jbe 0x001D85A7
        c.eax = 0x1u;  // 001D85A0 mov eax, 0x01
        goto loc_001D85A9;  // 001D85A5 jmp 0x001D85A9
    }
    c.eax = 0u;  // 001D85A7 xor eax, eax
loc_001D85A9:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001D85A9 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001D85B4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D86AE;  // 001D85B8 jnp 0x001D86AE
    Push(c, c.ecx);  // 001D85BE push ecx
    c.eax = c.esp;  // 001D85BF mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D85C1 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D85C5 mov [eax], esi
    CallAt(c, 0x00197FF0, 0x001D85CC);  // 001D85C7 call 0x00197FF0
    c.eax = R32(c.eax);  // 001D85CC mov eax, [eax]
    Push(c, c.eax);  // 001D85CE push eax
    CallAt(c, R32(0x922AD0u), 0x001D85D5);  // 001D85CF call [0x00922AD0]
    c.esp = c.esp + 0x8u;  // 001D85D5 add esp, 0x08
    if (((c.eax & 0xFF) & 0x20u) != 0) {  // 001D85DA jz 0x001D8637
        c.ecx = c.esp + 0x34u;  // 001D85DC lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 001D85E0 push ecx
        Push(c, c.ecx);  // 001D85E1 push ecx
        c.eax = c.esp;  // 001D85E2 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D85E4 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 001D85E8 mov [eax], esi
        CallAt(c, 0x00197FF0, 0x001D85EF);  // 001D85EA call 0x00197FF0
        c.esp = c.esp + 0x4u;  // 001D85EF add esp, 0x04
        c.ecx = c.eax;  // 001D85F2 mov ecx, eax
        CallAt(c, 0x00119B30, 0x001D85F9);  // 001D85F4 call 0x00119B30
        Push(c, c.eax);  // 001D85F9 push eax
        c.edx = c.esp + 0x2Cu;  // 001D85FA lea edx, [esp+0x2C]
        Push(c, c.edx);  // 001D85FE push edx
        CallAt(c, 0x0011A660, 0x001D8604);  // 001D85FF call 0x0011A660
        c.esp = c.esp + 0x8u;  // 001D8604 add esp, 0x08
        Push(c, 0x7F6214u);  // 001D8607 push 0x7F6214
        c.ecx = c.esp + 0x1Cu;  // 001D860C lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x001D8615);  // 001D8610 call 0x0011EB50
        c.eax = c.esp + 0x18u;  // 001D8615 lea eax, [esp+0x18]
        Push(c, c.eax);  // 001D8619 push eax
        c.ecx = c.esp + 0x54u;  // 001D861A lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 001D861E push ecx
        c.edx = c.esp + 0x3Cu;  // 001D861F lea edx, [esp+0x3C]
        Push(c, c.edx);  // 001D8623 push edx
        W8(c.esp + 0x54u, uint8_t(0x2u));  // 001D8624 mov byte ptr [esp+0x54], 0x02
        CallAt(c, 0x0011A4A0, 0x001D862E);  // 001D8629 call 0x0011A4A0
        Push(c, 0x0u);  // 001D862E push 0x00
        Push(c, 0x42800000u);  // 001D8630 push 0x42800000
        goto loc_001D8690;  // 001D8635 jmp 0x001D8690
    }
    c.edx = c.esp + 0x34u;  // 001D8637 lea edx, [esp+0x34]
    Push(c, c.edx);  // 001D863B push edx
    Push(c, c.ecx);  // 001D863C push ecx
    c.eax = c.esp;  // 001D863D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D863F mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D8643 mov [eax], esi
    CallAt(c, 0x00197FF0, 0x001D864A);  // 001D8645 call 0x00197FF0
    c.esp = c.esp + 0x4u;  // 001D864A add esp, 0x04
    c.ecx = c.eax;  // 001D864D mov ecx, eax
    CallAt(c, 0x00119B30, 0x001D8654);  // 001D864F call 0x00119B30
    Push(c, c.eax);  // 001D8654 push eax
    c.eax = c.esp + 0x2Cu;  // 001D8655 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 001D8659 push eax
    CallAt(c, 0x0011A660, 0x001D865F);  // 001D865A call 0x0011A660
    c.esp = c.esp + 0x8u;  // 001D865F add esp, 0x08
    Push(c, 0x7F645Cu);  // 001D8662 push 0x7F645C
    c.ecx = c.esp + 0x1Cu;  // 001D8667 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x001D8670);  // 001D866B call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 001D8670 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 001D8674 push ecx
    c.edx = c.esp + 0x54u;  // 001D8675 lea edx, [esp+0x54]
    Push(c, c.edx);  // 001D8679 push edx
    c.eax = c.esp + 0x3Cu;  // 001D867A lea eax, [esp+0x3C]
    Push(c, c.eax);  // 001D867E push eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 001D867F mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011A4A0, 0x001D8689);  // 001D8684 call 0x0011A4A0
    Push(c, 0x0u);  // 001D8689 push 0x00
    Push(c, 0x42C80000u);  // 001D868B push 0x42C80000
loc_001D8690:
    c.ecx = c.esp + 0x3Cu;  // 001D8690 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001D8694 push ecx
    Push(c, c.eax);  // 001D8695 push eax
    Push(c, c.esi);  // 001D8696 push esi
    CallAt(c, R32(0x9228DCu), 0x001D869D);  // 001D8697 call [0x009228DC]
    c.ecx = c.esp + 0x38u;  // 001D869D lea ecx, [esp+0x38]
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 001D86A1 mov byte ptr [esp+0x68], 0x00
    c.esp = c.esp + 0x20u;  // 001D86A6 add esp, 0x20
    goto loc_001D918E;  // 001D86A9 jmp 0x001D918E
loc_001D86AE:
    Push(c, c.ecx);  // 001D86AE push ecx
    c.eax = c.esp;  // 001D86AF mov eax, esp
    c.edx = c.esp + 0x17u;  // 001D86B1 lea edx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001D86B5 mov [esp+0x28], esp
    Push(c, c.edx);  // 001D86B9 push edx
    W32(c.eax, c.esi);  // 001D86BA mov [eax], esi
    CallAt(c, 0x00191230, 0x001D86C1);  // 001D86BC call 0x00191230
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001D86C1 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D86C3 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001D87AC;  // 001D86C8 jz 0x001D87AC
    Push(c, c.ecx);  // 001D86CE push ecx
    c.eax = c.esp;  // 001D86CF mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D86D1 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D86D5 mov [eax], esi
    CallAt(c, 0x001911F0, 0x001D86DC);  // 001D86D7 call 0x001911F0
    c.ecx = R32(c.eax);  // 001D86DC mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D86DE add esp, 0x04
    if (c.ecx == 0) goto loc_001D87AC;  // 001D86E3 jz 0x001D87AC
    Push(c, c.ecx);  // 001D86E9 push ecx
    c.eax = c.esp;  // 001D86EA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D86EC mov [esp+0x28], esp
    Push(c, 0x19DB90u);  // 001D86F0 push 0x19DB90
    Push(c, 0x0u);  // 001D86F5 push 0x00
    Push(c, 0x0u);  // 001D86F7 push 0x00
    Push(c, 0x0u);  // 001D86F9 push 0x00
    Push(c, 0x0u);  // 001D86FB push 0x00
    W32(c.eax, c.esi);  // 001D86FD mov [eax], esi
    CallAt(c, 0x0011B4D0, 0x001D8704);  // 001D86FF call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 001D8704 add esp, 0x18
loc_001D8707:
    c.edi = R32(c.esp + 0x14u);  // 001D8707 mov edi, [esp+0x14]
loc_001D870B:
    Push(c, c.esi);  // 001D870B push esi
    CallAt(c, R32(0x922CE8u), 0x001D8712);  // 001D870C call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D8712 add esp, 0x04
    ua = c.eax; ub = 0x36B1A5u;
    c.ebx = 0x54E3B2B6u;  // 001D871A mov ebx, 0x54E3B2B6
    if (ua != ub) goto loc_001D8AEC;  // 001D871F jnz 0x001D8AEC
    Push(c, c.esi);  // 001D8725 push esi
    CallAt(c, R32(0x922CD0u), 0x001D872C);  // 001D8726 call [0x00922CD0]
    c.ecx = 0u;  // 001D872C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D872E add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x28u)) ? 1u : 0u);  // 001D8734 setnle cl
    c.eax = c.ecx;  // 001D8737 mov eax, ecx
    if (c.eax == 0) goto loc_001D8AEC;  // 001D873B jz 0x001D8AEC
    Push(c, c.esi);  // 001D8741 push esi
    CallAt(c, R32(0x922CD0u), 0x001D8748);  // 001D8742 call [0x00922CD0]
    c.edx = 0u;  // 001D8748 xor edx, edx
    c.esp = c.esp + 0x4u;  // 001D874A add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0xD7u)) ? 1u : 0u);  // 001D8752 setnle dl
    c.eax = c.edx;  // 001D8755 mov eax, edx
    if (c.eax == 0) goto loc_001D87F8;  // 001D8759 jz 0x001D87F8
    Push(c, 0x83AC50u);  // 001D875F push 0x83AC50
    c.ecx = c.esp + 0x54u;  // 001D8764 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x001D876D);  // 001D8768 call 0x0011EB50
    c.eax = c.esp + 0x50u;  // 001D876D lea eax, [esp+0x50]
    Push(c, c.eax);  // 001D8771 push eax
    Push(c, c.esi);  // 001D8772 push esi
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 001D8773 mov byte ptr [esp+0x50], 0x04
    CallAt(c, R32(0x92273Cu), 0x001D877E);  // 001D8778 call [0x0092273C]
    c.esp = c.esp + 0x8u;  // 001D877E add esp, 0x08
    c.ecx = c.esp + 0x50u;  // 001D8781 lea ecx, [esp+0x50]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 001D8785 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x001D878F);  // 001D878A call 0x0011D640
    c.ecx = R32(0x8CE7B4u);  // 001D878F mov ecx, [0x008CE7B4]
    Push(c, 0x0u);  // 001D8795 push 0x00
    Push(c, 0x3F800000u);  // 001D8797 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D879C push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001D87A1 push 0x3F800000
    Push(c, c.ecx);  // 001D87A6 push ecx
    goto loc_001D9153;  // 001D87A7 jmp 0x001D9153
loc_001D87AC:
    Push(c, c.esi);  // 001D87AC push esi
    CallAt(c, R32(0x922CE8u), 0x001D87B3);  // 001D87AD call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D87B3 add esp, 0x04
    if (c.eax != 0x359844u) goto loc_001D8707;  // 001D87BB jnz 0x001D8707
    c.edi = R32(c.esp + 0x14u);  // 001D87C1 mov edi, [esp+0x14]
    c.eax = 0u;  // 001D87C5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x1Eu)) ? 1u : 0u);  // 001D87CA setl al
    if (c.eax == 0) goto loc_001D870B;  // 001D87CF jz 0x001D870B
    Push(c, c.ecx);  // 001D87D5 push ecx
    c.eax = c.esp;  // 001D87D6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D87D8 mov [esp+0x28], esp
    Push(c, 0x19DB90u);  // 001D87DC push 0x19DB90
    Push(c, 0x0u);  // 001D87E1 push 0x00
    Push(c, 0x0u);  // 001D87E3 push 0x00
    Push(c, 0x0u);  // 001D87E5 push 0x00
    Push(c, 0x0u);  // 001D87E7 push 0x00
    W32(c.eax, c.esi);  // 001D87E9 mov [eax], esi
    CallAt(c, 0x0011B4D0, 0x001D87F0);  // 001D87EB call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 001D87F0 add esp, 0x18
    goto loc_001D870B;  // 001D87F3 jmp 0x001D870B
loc_001D87F8:
    Push(c, c.esi);  // 001D87F8 push esi
    CallAt(c, R32(0x922CD0u), 0x001D87FF);  // 001D87F9 call [0x00922CD0]
    c.edx = 0u;  // 001D87FF xor edx, edx
    c.esp = c.esp + 0x4u;  // 001D8801 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0xA0u)) ? 1u : 0u);  // 001D8809 setnle dl
    Push(c, c.esi);  // 001D880C push esi
    c.eax = c.edx;  // 001D880D mov eax, edx
    if (c.eax == 0) goto loc_001D89D3;  // 001D8811 jz 0x001D89D3
    CallAt(c, R32(0x922CE0u), 0x001D881D);  // 001D8817 call [0x00922CE0]
    c.ecx = 0u;  // 001D881D xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D881F add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x87u)) ? 1u : 0u);  // 001D8827 setnle cl
    if (c.ecx != 0) goto loc_001D8972;  // 001D882C jnz 0x001D8972
    if (int32_t(c.eax) <= int32_t(0xFFFFFF79u)) goto loc_001D8972;  // 001D8837 jle 0x001D8972
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x2Du)) ? 1u : 0u);  // 001D8840 setnle cl
    if (c.ecx == 0) goto loc_001D88AF;  // 001D8845 jz 0x001D88AF
    if (int32_t(c.eax) > int32_t(0x87u)) goto loc_001D88AF;  // 001D884C jnle 0x001D88AF
    Push(c, 0x83AC50u);  // 001D884E push 0x83AC50
    c.ecx = c.esp + 0x1Cu;  // 001D8853 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x001D885C);  // 001D8857 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 001D885C lea eax, [esp+0x18]
    Push(c, c.eax);  // 001D8860 push eax
    Push(c, c.esi);  // 001D8861 push esi
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 001D8862 mov byte ptr [esp+0x50], 0x06
    CallAt(c, R32(0x92273Cu), 0x001D886D);  // 001D8867 call [0x0092273C]
    c.esp = c.esp + 0x8u;  // 001D886D add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 001D8870 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 001D8874 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x001D887E);  // 001D8879 call 0x0011D640
    c.ecx = R32(0x8CE79Cu);  // 001D887E mov ecx, [0x008CE79C]
    Push(c, 0x3F800000u);  // 001D8884 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D8889 push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001D888E push 0x3F800000
    Push(c, c.ecx);  // 001D8893 push ecx
    c.edx = c.esp + 0x34u;  // 001D8894 lea edx, [esp+0x34]
    Push(c, c.edx);  // 001D8898 push edx
    c.eax = c.esp + 0x64u;  // 001D8899 lea eax, [esp+0x64]
    Push(c, c.eax);  // 001D889D push eax
    W32(c.esp + 0x3Cu, c.ebx);  // 001D889E mov [esp+0x3C], ebx
    CallAt(c, 0x00181530, 0x001D88A7);  // 001D88A2 call 0x00181530
    c.esp = c.esp + 0x18u;  // 001D88A7 add esp, 0x18
    goto loc_001D915E;  // 001D88AA jmp 0x001D915E
loc_001D88AF:
    c.ecx = 0u;  // 001D88AF xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0xFFFFFFD3u)) ? 1u : 0u);  // 001D88B4 setnle cl
    if (c.ecx == 0) goto loc_001D8921;  // 001D88B9 jz 0x001D8921
    if (int32_t(c.eax) > int32_t(0x2Du)) goto loc_001D8921;  // 001D88BE jnle 0x001D8921
    Push(c, 0x83AC50u);  // 001D88C0 push 0x83AC50
    c.ecx = c.esp + 0x1Cu;  // 001D88C5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x001D88CE);  // 001D88C9 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 001D88CE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 001D88D2 push ecx
    Push(c, c.esi);  // 001D88D3 push esi
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 001D88D4 mov byte ptr [esp+0x50], 0x07
    CallAt(c, R32(0x92273Cu), 0x001D88DF);  // 001D88D9 call [0x0092273C]
    c.esp = c.esp + 0x8u;  // 001D88DF add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 001D88E2 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 001D88E6 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x001D88F0);  // 001D88EB call 0x0011D640
    c.edx = R32(0x8CE790u);  // 001D88F0 mov edx, [0x008CE790]
    Push(c, 0x3F800000u);  // 001D88F6 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D88FB push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001D8900 push 0x3F800000
    Push(c, c.edx);  // 001D8905 push edx
    c.eax = c.esp + 0x34u;  // 001D8906 lea eax, [esp+0x34]
    Push(c, c.eax);  // 001D890A push eax
    c.ecx = c.esp + 0x64u;  // 001D890B lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 001D890F push ecx
    W32(c.esp + 0x3Cu, c.ebx);  // 001D8910 mov [esp+0x3C], ebx
    CallAt(c, 0x00181530, 0x001D8919);  // 001D8914 call 0x00181530
    c.esp = c.esp + 0x18u;  // 001D8919 add esp, 0x18
    goto loc_001D915E;  // 001D891C jmp 0x001D915E
loc_001D8921:
    Push(c, 0x826AC0u);  // 001D8921 push 0x826AC0
    c.ecx = c.esp + 0x28u;  // 001D8926 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x001D892F);  // 001D892A call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 001D892F lea ecx, [esp+0x24]
    CallAt(c, 0x0011D640, 0x001D8938);  // 001D8933 call 0x0011D640
    Push(c, 0x83AC50u);  // 001D8938 push 0x83AC50
    c.ecx = c.esp + 0x1Cu;  // 001D893D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x001D8946);  // 001D8941 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 001D8946 lea edx, [esp+0x18]
    Push(c, c.edx);  // 001D894A push edx
    Push(c, c.esi);  // 001D894B push esi
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 001D894C mov byte ptr [esp+0x50], 0x08
    CallAt(c, R32(0x92273Cu), 0x001D8957);  // 001D8951 call [0x0092273C]
    c.esp = c.esp + 0x8u;  // 001D8957 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 001D895A lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 001D895E mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x001D8968);  // 001D8963 call 0x0011D640
    c.eax = R32(0x8CE7A8u);  // 001D8968 mov eax, [0x008CE7A8]
    goto loc_001D8F6B;  // 001D896D jmp 0x001D8F6B
loc_001D8972:
    Push(c, 0x83AC50u);  // 001D8972 push 0x83AC50
    c.ecx = c.esp + 0x1Cu;  // 001D8977 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x001D8980);  // 001D897B call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 001D8980 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001D8984 push eax
    Push(c, c.esi);  // 001D8985 push esi
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 001D8986 mov byte ptr [esp+0x50], 0x05
    CallAt(c, R32(0x92273Cu), 0x001D8991);  // 001D898B call [0x0092273C]
    c.esp = c.esp + 0x8u;  // 001D8991 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 001D8994 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 001D8998 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x001D89A2);  // 001D899D call 0x0011D640
    c.ecx = R32(0x8CE784u);  // 001D89A2 mov ecx, [0x008CE784]
    Push(c, 0x3F800000u);  // 001D89A8 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D89AD push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001D89B2 push 0x3F800000
    Push(c, c.ecx);  // 001D89B7 push ecx
    c.edx = c.esp + 0x34u;  // 001D89B8 lea edx, [esp+0x34]
    Push(c, c.edx);  // 001D89BC push edx
    c.eax = c.esp + 0x64u;  // 001D89BD lea eax, [esp+0x64]
    Push(c, c.eax);  // 001D89C1 push eax
    W32(c.esp + 0x3Cu, c.ebx);  // 001D89C2 mov [esp+0x3C], ebx
    CallAt(c, 0x00181530, 0x001D89CB);  // 001D89C6 call 0x00181530
    c.esp = c.esp + 0x18u;  // 001D89CB add esp, 0x18
    goto loc_001D915E;  // 001D89CE jmp 0x001D915E
loc_001D89D3:
    CallAt(c, R32(0x922CE0u), 0x001D89D9);  // 001D89D3 call [0x00922CE0]
    c.ecx = 0u;  // 001D89D9 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D89DB add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x87u)) ? 1u : 0u);  // 001D89E3 setnle cl
    c.eax = c.ecx;  // 001D89E6 mov eax, ecx
    if (c.eax != 0) goto loc_001D8ABB;  // 001D89EA jnz 0x001D8ABB
    Push(c, c.esi);  // 001D89F0 push esi
    CallAt(c, R32(0x922CE0u), 0x001D89F7);  // 001D89F1 call [0x00922CE0]
    c.esp = c.esp + 0x4u;  // 001D89F7 add esp, 0x04
    if (int32_t(c.eax) <= int32_t(0xFFFFFF79u)) goto loc_001D8ABB;  // 001D89FF jle 0x001D8ABB
    Push(c, c.esi);  // 001D8A05 push esi
    CallAt(c, R32(0x922CE0u), 0x001D8A0C);  // 001D8A06 call [0x00922CE0]
    c.edx = 0u;  // 001D8A0C xor edx, edx
    c.esp = c.esp + 0x4u;  // 001D8A0E add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0x2Du)) ? 1u : 0u);  // 001D8A14 setnle dl
    c.eax = c.edx;  // 001D8A17 mov eax, edx
    if (c.eax != 0) {  // 001D8A1B jz 0x001D8A32
        Push(c, c.esi);  // 001D8A1D push esi
        CallAt(c, R32(0x922CE0u), 0x001D8A24);  // 001D8A1E call [0x00922CE0]
        c.esp = c.esp + 0x4u;  // 001D8A24 add esp, 0x04
        if (int32_t(c.eax) <= int32_t(0x87u)) goto loc_001D8B5F;  // 001D8A2C jle 0x001D8B5F
    }
    Push(c, c.esi);  // 001D8A32 push esi
    CallAt(c, R32(0x922CE0u), 0x001D8A39);  // 001D8A33 call [0x00922CE0]
    c.ecx = 0u;  // 001D8A39 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D8A3B add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0xFFFFFFD3u)) ? 1u : 0u);  // 001D8A41 setnle cl
    c.eax = c.ecx;  // 001D8A44 mov eax, ecx
    if (c.eax == 0) goto loc_001D8A8A;  // 001D8A48 jz 0x001D8A8A
    Push(c, c.esi);  // 001D8A4A push esi
    CallAt(c, R32(0x922CE0u), 0x001D8A51);  // 001D8A4B call [0x00922CE0]
    c.esp = c.esp + 0x4u;  // 001D8A51 add esp, 0x04
    if (int32_t(c.eax) > int32_t(0x2Du)) goto loc_001D8A8A;  // 001D8A57 jnle 0x001D8A8A
    c.edx = R32(0x8CE7CCu);  // 001D8A59 mov edx, [0x008CE7CC]
    Push(c, 0x3F800000u);  // 001D8A5F push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D8A64 push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001D8A69 push 0x3F800000
    Push(c, c.edx);  // 001D8A6E push edx
    c.eax = c.esp + 0x34u;  // 001D8A6F lea eax, [esp+0x34]
    Push(c, c.eax);  // 001D8A73 push eax
    c.ecx = c.esp + 0x64u;  // 001D8A74 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 001D8A78 push ecx
    W32(c.esp + 0x3Cu, c.ebx);  // 001D8A79 mov [esp+0x3C], ebx
    CallAt(c, 0x00181530, 0x001D8A82);  // 001D8A7D call 0x00181530
    c.esp = c.esp + 0x18u;  // 001D8A82 add esp, 0x18
    goto loc_001D915E;  // 001D8A85 jmp 0x001D915E
loc_001D8A8A:
    c.edx = R32(0x8CE7FCu);  // 001D8A8A mov edx, [0x008CE7FC]
    Push(c, 0x3F800000u);  // 001D8A90 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D8A95 push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001D8A9A push 0x3F800000
    Push(c, c.edx);  // 001D8A9F push edx
    c.eax = c.esp + 0x34u;  // 001D8AA0 lea eax, [esp+0x34]
    Push(c, c.eax);  // 001D8AA4 push eax
    c.ecx = c.esp + 0x64u;  // 001D8AA5 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 001D8AA9 push ecx
    W32(c.esp + 0x3Cu, c.ebx);  // 001D8AAA mov [esp+0x3C], ebx
    CallAt(c, 0x00181530, 0x001D8AB3);  // 001D8AAE call 0x00181530
    c.esp = c.esp + 0x18u;  // 001D8AB3 add esp, 0x18
    goto loc_001D915E;  // 001D8AB6 jmp 0x001D915E
loc_001D8ABB:
    c.edx = R32(0x8CE7C0u);  // 001D8ABB mov edx, [0x008CE7C0]
    Push(c, 0x3F800000u);  // 001D8AC1 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D8AC6 push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001D8ACB push 0x3F800000
    Push(c, c.edx);  // 001D8AD0 push edx
    c.eax = c.esp + 0x34u;  // 001D8AD1 lea eax, [esp+0x34]
    Push(c, c.eax);  // 001D8AD5 push eax
    c.ecx = c.esp + 0x64u;  // 001D8AD6 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 001D8ADA push ecx
    W32(c.esp + 0x3Cu, c.ebx);  // 001D8ADB mov [esp+0x3C], ebx
    CallAt(c, 0x00181530, 0x001D8AE4);  // 001D8ADF call 0x00181530
    c.esp = c.esp + 0x18u;  // 001D8AE4 add esp, 0x18
    goto loc_001D915E;  // 001D8AE7 jmp 0x001D915E
loc_001D8AEC:
    Push(c, c.ecx);  // 001D8AEC push ecx
    c.eax = c.esp;  // 001D8AED mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D8AEF mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D8AF3 mov [eax], esi
    CallAt(c, 0x00190DD0, 0x001D8AFA);  // 001D8AF5 call 0x00190DD0
    c.ecx = R32(c.eax);  // 001D8AFA mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D8AFC add esp, 0x04
    if (c.ecx != 0x1C6CEu) goto loc_001D8C22;  // 001D8B05 jnz 0x001D8C22
    Push(c, c.esi);  // 001D8B0B push esi
    CallAt(c, R32(0x922DC0u), 0x001D8B12);  // 001D8B0C call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D8B12 add esp, 0x04
    if (c.eax == 0x738B1A5u) goto loc_001D8C22;  // 001D8B1A jz 0x001D8C22
    Push(c, c.esi);  // 001D8B20 push esi
    CallAt(c, R32(0x922744u), 0x001D8B27);  // 001D8B21 call [0x00922744]
    c.eax = c.esp;  // 001D8B27 mov eax, esp
    c.edx = c.esp + 0x28u;  // 001D8B29 lea edx, [esp+0x28]
    W32(c.esp + 0x28u, c.esp);  // 001D8B2D mov [esp+0x28], esp
    FstpF(c, c.eax);  // 001D8B31 fstp [eax]
    Push(c, c.edx);  // 001D8B33 push edx
    CallAt(c, 0x00184A20, 0x001D8B39);  // 001D8B34 call 0x00184A20
    c.eax = R32(c.esp + 0x2Cu);  // 001D8B39 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 001D8B3D add esp, 0x08
    if (c.eax > 0x658B1B4u) goto loc_001D8BFB;  // 001D8B45 jnbe 0x001D8BFB
    if (c.eax == 0x658B1B4u) goto loc_001D8B73;  // 001D8B4B jz 0x001D8B73
    if (c.eax == 0x30880Bu) goto loc_001D8B69;  // 001D8B52 jz 0x001D8B69
    if (c.eax != 0x3798B4u) goto loc_001D8C06;  // 001D8B59 jnz 0x001D8C06
loc_001D8B5F:
    c.eax = R32(0x8CE7D8u);  // 001D8B5F mov eax, [0x008CE7D8]
    goto loc_001D8F6B;  // 001D8B64 jmp 0x001D8F6B
loc_001D8B69:
    c.eax = R32(0x8CE7C0u);  // 001D8B69 mov eax, [0x008CE7C0]
    goto loc_001D8F6B;  // 001D8B6E jmp 0x001D8F6B
loc_001D8B73:
    c.ecx = R32(0x922EFCu);  // 001D8B73 mov ecx, [0x00922EFC]
    c.eax = R32(c.ecx + 0xCu);  // 001D8B79 mov eax, [ecx+0x0C]
    if (c.eax == R32(0x922EC0u)) {  // 001D8B82 jnz 0x001D8B9A
        Push(c, 0x6u);  // 001D8B84 push 0x06
        CallAt(c, R32(0x92222Cu), 0x001D8B8C);  // 001D8B86 call [0x0092222C]
        c.ecx = R32(0x922EFCu);  // 001D8B8C mov ecx, [0x00922EFC]
        c.esp = c.esp + 0x4u;  // 001D8B92 add esp, 0x04
        W32(c.ecx + 0xCu, c.eax);  // 001D8B95 mov [ecx+0x0C], eax
        goto loc_001D8BA6;  // 001D8B98 jmp 0x001D8BA6
    }
    c.eax = c.eax + 1u;  // 001D8B9A inc eax
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001D8B9B cdq
    c.edi = 0x6u;  // 001D8B9C mov edi, 0x06
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.edi; if (!d) x86_trap(c, 0x1D8BA1, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1D8BA1, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1D8BA1, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001D8BA1 idiv edi
    W32(c.ecx + 0xCu, c.edx);  // 001D8BA3 mov [ecx+0x0C], edx
loc_001D8BA6:
    c.edx = R32(0x922EFCu);  // 001D8BA6 mov edx, [0x00922EFC]
    c.eax = R32(c.edx + 0xCu);  // 001D8BAC mov eax, [edx+0x0C]
    if (c.eax > 0x5u) goto loc_001D915E;  // 001D8BB2 jnbe 0x001D915E
    switch (R32(c.eax * 4 + 0x1D91B8u)) {  // 001D8BB8 jmp [eax*4+0x1D91B8]
    case 0x1D8BBFu: goto loc_001D8BBF;
    case 0x1D8BC9u: goto loc_001D8BC9;
    case 0x1D8BD3u: goto loc_001D8BD3;
    case 0x1D8BDDu: goto loc_001D8BDD;
    case 0x1D8BE7u: goto loc_001D8BE7;
    case 0x1D8BF1u: goto loc_001D8BF1;
    default: return Jump(c, R32(c.eax * 4 + 0x1D91B8u));
    }
loc_001D8BBF:
    c.eax = R32(0x8CE7CCu);  // 001D8BBF mov eax, [0x008CE7CC]
    goto loc_001D8F6B;  // 001D8BC4 jmp 0x001D8F6B
loc_001D8BC9:
    c.eax = R32(0x8CE7E4u);  // 001D8BC9 mov eax, [0x008CE7E4]
    goto loc_001D8F6B;  // 001D8BCE jmp 0x001D8F6B
loc_001D8BD3:
    c.eax = R32(0x8CE7F0u);  // 001D8BD3 mov eax, [0x008CE7F0]
    goto loc_001D8F6B;  // 001D8BD8 jmp 0x001D8F6B
loc_001D8BDD:
    c.eax = R32(0x8CE808u);  // 001D8BDD mov eax, [0x008CE808]
    goto loc_001D8F6B;  // 001D8BE2 jmp 0x001D8F6B
loc_001D8BE7:
    c.eax = R32(0x8CE6F4u);  // 001D8BE7 mov eax, [0x008CE6F4]
    goto loc_001D8F6B;  // 001D8BEC jmp 0x001D8F6B
loc_001D8BF1:
    c.eax = R32(0x8CE6E8u);  // 001D8BF1 mov eax, [0x008CE6E8]
    goto loc_001D8F6B;  // 001D8BF6 jmp 0x001D8F6B
loc_001D8BFB:
    if (c.eax == 0x7151174u) goto loc_001D8D6F;  // 001D8C00 jz 0x001D8D6F
loc_001D8C06:
    Push(c, 0x826AB8u);  // 001D8C06 push 0x826AB8
loc_001D8C0B:
    c.ecx = c.esp + 0x24u;  // 001D8C0B lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001D8C14);  // 001D8C0F call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 001D8C14 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x001D8C1D);  // 001D8C18 call 0x0011D640
    goto loc_001D915E;  // 001D8C1D jmp 0x001D915E
loc_001D8C22:
    Push(c, c.esi);  // 001D8C22 push esi
    CallAt(c, R32(0x922DC0u), 0x001D8C29);  // 001D8C23 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D8C29 add esp, 0x04
    if (c.eax > 0x738B1A5u) goto loc_001D9042;  // 001D8C31 jnbe 0x001D9042
    if (c.eax == 0x738B1A5u) goto loc_001D9038;  // 001D8C37 jz 0x001D9038
    if (c.eax == 0x30880Bu) goto loc_001D8FE7;  // 001D8C42 jz 0x001D8FE7
    if (c.eax != 0x70B89A4u) goto loc_001D9050;  // 001D8C4D jnz 0x001D9050
    Push(c, c.esi);  // 001D8C53 push esi
    CallAt(c, R32(0x922CE8u), 0x001D8C5A);  // 001D8C54 call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D8C5A add esp, 0x04
    if (c.eax == 0xD667B8D4u) goto loc_001D8C9B;  // 001D8C62 jz 0x001D8C9B
    Push(c, c.esi);  // 001D8C64 push esi
    CallAt(c, R32(0x922CE8u), 0x001D8C6B);  // 001D8C65 call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D8C6B add esp, 0x04
    if (c.eax == 0x78B45D51u) goto loc_001D8C9B;  // 001D8C73 jz 0x001D8C9B
    Push(c, c.esi);  // 001D8C75 push esi
    CallAt(c, R32(0x922CE8u), 0x001D8C7C);  // 001D8C76 call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D8C7C add esp, 0x04
    if (c.eax == 0x9BB24E87u) goto loc_001D8C9B;  // 001D8C84 jz 0x001D8C9B
    Push(c, c.esi);  // 001D8C86 push esi
    CallAt(c, R32(0x922CE8u), 0x001D8C8D);  // 001D8C87 call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D8C8D add esp, 0x04
    if (c.eax != 0xBCB2520Du) goto loc_001D8DCA;  // 001D8C95 jnz 0x001D8DCA
loc_001D8C9B:
    Push(c, c.esi);  // 001D8C9B push esi
    CallAt(c, R32(0x922CD0u), 0x001D8CA2);  // 001D8C9C call [0x00922CD0]
    c.ecx = 0u;  // 001D8CA2 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D8CA4 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x50u)) ? 1u : 0u);  // 001D8CAA setnle cl
    c.eax = c.ecx;  // 001D8CAD mov eax, ecx
    if (c.eax == 0) goto loc_001D8DCA;  // 001D8CB1 jz 0x001D8DCA
    Push(c, c.esi);  // 001D8CB7 push esi
    CallAt(c, R32(0x922CE0u), 0x001D8CBE);  // 001D8CB8 call [0x00922CE0]
    c.edx = 0u;  // 001D8CBE xor edx, edx
    c.esp = c.esp + 0x4u;  // 001D8CC0 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0x87u)) ? 1u : 0u);  // 001D8CC8 setnle dl
    c.eax = c.edx;  // 001D8CCB mov eax, edx
    if (c.eax != 0) goto loc_001D8D79;  // 001D8CCF jnz 0x001D8D79
    Push(c, c.esi);  // 001D8CD5 push esi
    CallAt(c, R32(0x922CE0u), 0x001D8CDC);  // 001D8CD6 call [0x00922CE0]
    c.esp = c.esp + 0x4u;  // 001D8CDC add esp, 0x04
    if (int32_t(c.eax) <= int32_t(0xFFFFFF79u)) goto loc_001D8D79;  // 001D8CE4 jle 0x001D8D79
    Push(c, c.esi);  // 001D8CEA push esi
    CallAt(c, R32(0x922CE0u), 0x001D8CF1);  // 001D8CEB call [0x00922CE0]
    c.ecx = 0u;  // 001D8CF1 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D8CF3 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x2Du)) ? 1u : 0u);  // 001D8CF9 setnle cl
    c.eax = c.ecx;  // 001D8CFC mov eax, ecx
    if (c.eax == 0) goto loc_001D8D44;  // 001D8D00 jz 0x001D8D44
    Push(c, c.esi);  // 001D8D02 push esi
    CallAt(c, R32(0x922CE0u), 0x001D8D09);  // 001D8D03 call [0x00922CE0]
    c.esp = c.esp + 0x4u;  // 001D8D09 add esp, 0x04
    if (int32_t(c.eax) > int32_t(0x87u)) goto loc_001D8D44;  // 001D8D11 jnle 0x001D8D44
    c.edx = R32(0x8CE7D8u);  // 001D8D13 mov edx, [0x008CE7D8]
    Push(c, 0x3F800000u);  // 001D8D19 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D8D1E push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001D8D23 push 0x3F800000
    Push(c, c.edx);  // 001D8D28 push edx
    c.eax = c.esp + 0x34u;  // 001D8D29 lea eax, [esp+0x34]
    Push(c, c.eax);  // 001D8D2D push eax
    c.ecx = c.esp + 0x64u;  // 001D8D2E lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 001D8D32 push ecx
    W32(c.esp + 0x3Cu, c.ebx);  // 001D8D33 mov [esp+0x3C], ebx
    CallAt(c, 0x00181530, 0x001D8D3C);  // 001D8D37 call 0x00181530
    c.esp = c.esp + 0x18u;  // 001D8D3C add esp, 0x18
    goto loc_001D915E;  // 001D8D3F jmp 0x001D915E
loc_001D8D44:
    Push(c, c.esi);  // 001D8D44 push esi
    CallAt(c, R32(0x922CE0u), 0x001D8D4B);  // 001D8D45 call [0x00922CE0]
    c.edx = 0u;  // 001D8D4B xor edx, edx
    c.esp = c.esp + 0x4u;  // 001D8D4D add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0xFFFFFFD3u)) ? 1u : 0u);  // 001D8D53 setnle dl
    c.eax = c.edx;  // 001D8D56 mov eax, edx
    if (c.eax == 0) goto loc_001D8D6F;  // 001D8D5A jz 0x001D8D6F
    Push(c, c.esi);  // 001D8D5C push esi
    CallAt(c, R32(0x922CE0u), 0x001D8D63);  // 001D8D5D call [0x00922CE0]
    c.esp = c.esp + 0x4u;  // 001D8D63 add esp, 0x04
    if (int32_t(c.eax) <= int32_t(0x2Du)) goto loc_001D8BBF;  // 001D8D69 jle 0x001D8BBF
loc_001D8D6F:
    c.eax = R32(0x8CE7FCu);  // 001D8D6F mov eax, [0x008CE7FC]
    goto loc_001D8F6B;  // 001D8D74 jmp 0x001D8F6B
loc_001D8D79:
    c.eax = 0u;  // 001D8D79 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x32u)) ? 1u : 0u);  // 001D8D7E setl al
    Push(c, 0x3F800000u);  // 001D8D81 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D8D86 push 0x3D4CCCCD
    c.edx = c.esp + 0x58u;  // 001D8D8B lea edx, [esp+0x58]
    c.ecx = c.esp + 0x2Cu;  // 001D8D8F lea ecx, [esp+0x2C]
    W32(c.esp + 0x2Cu, c.ebx);  // 001D8D93 mov [esp+0x2C], ebx
    Push(c, 0x3F800000u);  // 001D8D97 push 0x3F800000
    if (c.eax != 0) {  // 001D8D9E jz 0x001D8DB5
        c.eax = R32(0x8CF444u);  // 001D8DA0 mov eax, [0x008CF444]
        Push(c, c.eax);  // 001D8DA5 push eax
        Push(c, c.ecx);  // 001D8DA6 push ecx
        Push(c, c.edx);  // 001D8DA7 push edx
        CallAt(c, 0x00181530, 0x001D8DAD);  // 001D8DA8 call 0x00181530
        c.esp = c.esp + 0x18u;  // 001D8DAD add esp, 0x18
        goto loc_001D915E;  // 001D8DB0 jmp 0x001D915E
    }
    c.eax = R32(0x8CE7C0u);  // 001D8DB5 mov eax, [0x008CE7C0]
    Push(c, c.eax);  // 001D8DBA push eax
    Push(c, c.ecx);  // 001D8DBB push ecx
    Push(c, c.edx);  // 001D8DBC push edx
    CallAt(c, 0x00181530, 0x001D8DC2);  // 001D8DBD call 0x00181530
    c.esp = c.esp + 0x18u;  // 001D8DC2 add esp, 0x18
    goto loc_001D915E;  // 001D8DC5 jmp 0x001D915E
loc_001D8DCA:
    Push(c, c.esi);  // 001D8DCA push esi
    CallAt(c, R32(0x922CE8u), 0x001D8DD1);  // 001D8DCB call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D8DD1 add esp, 0x04
    if (c.eax != 0x359844u) goto loc_001D8E75;  // 001D8DD9 jnz 0x001D8E75
    c.eax = 0u;  // 001D8DDF xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x2Du)) ? 1u : 0u);  // 001D8DE4 setl al
    if (c.eax != 0) {  // 001D8DE9 jz 0x001D8E25
        Push(c, c.esi);  // 001D8DEB push esi
        CallAt(c, R32(0x922CE0u), 0x001D8DF2);  // 001D8DEC call [0x00922CE0]
        c.ecx = 0u;  // 001D8DF2 xor ecx, ecx
        c.esp = c.esp + 0x4u;  // 001D8DF4 add esp, 0x04
        SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x5Au)) ? 1u : 0u);  // 001D8DFA setnle cl
        c.eax = c.ecx;  // 001D8DFD mov eax, ecx
        if (c.eax != 0) goto loc_001D8F66;  // 001D8E01 jnz 0x001D8F66
        Push(c, c.esi);  // 001D8E07 push esi
        CallAt(c, R32(0x922CE0u), 0x001D8E0E);  // 001D8E08 call [0x00922CE0]
        c.edx = 0u;  // 001D8E0E xor edx, edx
        c.esp = c.esp + 0x4u;  // 001D8E10 add esp, 0x04
        SetLow8(c.edx, (int32_t(c.eax) < int32_t(0xFFFFFF79u)) ? 1u : 0u);  // 001D8E18 setl dl
        c.eax = c.edx;  // 001D8E1B mov eax, edx
        if (c.eax != 0) goto loc_001D8F66;  // 001D8E1F jnz 0x001D8F66
    }
    c.eax = 0u;  // 001D8E25 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x5Au)) ? 1u : 0u);  // 001D8E2A setl al
    if (c.eax == 0) goto loc_001D8E6B;  // 001D8E2F jz 0x001D8E6B
    Push(c, c.esi);  // 001D8E31 push esi
    CallAt(c, R32(0x922CE0u), 0x001D8E38);  // 001D8E32 call [0x00922CE0]
    c.ecx = 0u;  // 001D8E38 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D8E3A add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x5Au)) ? 1u : 0u);  // 001D8E40 setnle cl
    c.eax = c.ecx;  // 001D8E43 mov eax, ecx
    if (c.eax == 0) {  // 001D8E47 jnz 0x001D8E61
        Push(c, c.esi);  // 001D8E49 push esi
        CallAt(c, R32(0x922CE0u), 0x001D8E50);  // 001D8E4A call [0x00922CE0]
        c.edx = 0u;  // 001D8E50 xor edx, edx
        c.esp = c.esp + 0x4u;  // 001D8E52 add esp, 0x04
        SetLow8(c.edx, (int32_t(c.eax) < int32_t(0xFFFFFFA6u)) ? 1u : 0u);  // 001D8E58 setl dl
        c.eax = c.edx;  // 001D8E5B mov eax, edx
        if (c.eax == 0) goto loc_001D8E6B;  // 001D8E5F jz 0x001D8E6B
    }
    c.eax = R32(0x8CF450u);  // 001D8E61 mov eax, [0x008CF450]
    goto loc_001D8F6B;  // 001D8E66 jmp 0x001D8F6B
loc_001D8E6B:
    c.eax = R32(0x8CF45Cu);  // 001D8E6B mov eax, [0x008CF45C]
    goto loc_001D8F6B;  // 001D8E70 jmp 0x001D8F6B
loc_001D8E75:
    Push(c, c.esi);  // 001D8E75 push esi
    CallAt(c, R32(0x922CE8u), 0x001D8E7C);  // 001D8E76 call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D8E7C add esp, 0x04
    if (c.eax == 0x36980Bu) goto loc_001D8F28;  // 001D8E84 jz 0x001D8F28
    Push(c, c.esi);  // 001D8E8A push esi
    CallAt(c, R32(0x922CE8u), 0x001D8E91);  // 001D8E8B call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D8E91 add esp, 0x04
    if (c.eax == 0x78B45D51u) goto loc_001D8F28;  // 001D8E99 jz 0x001D8F28
    Push(c, c.esi);  // 001D8E9F push esi
    CallAt(c, R32(0x922CE8u), 0x001D8EA6);  // 001D8EA0 call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D8EA6 add esp, 0x04
    if (c.eax == 0x1A2DDF3Du) goto loc_001D8F21;  // 001D8EAE jz 0x001D8F21
    Push(c, c.esi);  // 001D8EB0 push esi
    CallAt(c, R32(0x922CE8u), 0x001D8EB7);  // 001D8EB1 call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D8EB7 add esp, 0x04
    if (c.eax == 0x3D2DC3B7u) goto loc_001D8F21;  // 001D8EBF jz 0x001D8F21
    Push(c, c.esi);  // 001D8EC1 push esi
    CallAt(c, R32(0x922CE8u), 0x001D8EC8);  // 001D8EC2 call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D8EC8 add esp, 0x04
    if (c.eax == 0x6DC2DEA5u) goto loc_001D8F21;  // 001D8ED0 jz 0x001D8F21
    Push(c, c.esi);  // 001D8ED2 push esi
    CallAt(c, R32(0x922CE8u), 0x001D8ED9);  // 001D8ED3 call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D8ED9 add esp, 0x04
    if (c.eax == 0xEDCC9BB6u) goto loc_001D8F21;  // 001D8EE1 jz 0x001D8F21
    Push(c, c.esi);  // 001D8EE3 push esi
    CallAt(c, R32(0x922CE0u), 0x001D8EEA);  // 001D8EE4 call [0x00922CE0]
    c.ecx = 0u;  // 001D8EEA xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D8EEC add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2Du)) ? 1u : 0u);  // 001D8EF2 setl cl
    c.eax = c.ecx;  // 001D8EF5 mov eax, ecx
    if (c.eax == 0) goto loc_001D8F1A;  // 001D8EF9 jz 0x001D8F1A
    Push(c, c.esi);  // 001D8EFB push esi
    CallAt(c, R32(0x922CE0u), 0x001D8F02);  // 001D8EFC call [0x00922CE0]
    c.edx = 0u;  // 001D8F02 xor edx, edx
    c.esp = c.esp + 0x4u;  // 001D8F04 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0xFFFFFFD3u)) ? 1u : 0u);  // 001D8F0A setnle dl
    c.eax = c.edx;  // 001D8F0D mov eax, edx
    if (c.eax == 0) goto loc_001D8F1A;  // 001D8F11 jz 0x001D8F1A
    c.eax = R32(0x8CF474u);  // 001D8F13 mov eax, [0x008CF474]
    goto loc_001D8F6B;  // 001D8F18 jmp 0x001D8F6B
loc_001D8F1A:
    c.eax = R32(0x8CF498u);  // 001D8F1A mov eax, [0x008CF498]
    goto loc_001D8F6B;  // 001D8F1F jmp 0x001D8F6B
loc_001D8F21:
    c.eax = R32(0x8CF468u);  // 001D8F21 mov eax, [0x008CF468]
    goto loc_001D8F6B;  // 001D8F26 jmp 0x001D8F6B
loc_001D8F28:
    c.eax = 0u;  // 001D8F28 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x28u)) ? 1u : 0u);  // 001D8F2D setl al
    if (c.eax == 0) goto loc_001D8F96;  // 001D8F32 jz 0x001D8F96
    Push(c, c.esi);  // 001D8F34 push esi
    CallAt(c, R32(0x922CE0u), 0x001D8F3B);  // 001D8F35 call [0x00922CE0]
    c.ecx = 0u;  // 001D8F3B xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D8F3D add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x5Au)) ? 1u : 0u);  // 001D8F43 setnle cl
    c.eax = c.ecx;  // 001D8F46 mov eax, ecx
    if (c.eax != 0) goto loc_001D8F66;  // 001D8F4A jnz 0x001D8F66
    Push(c, c.esi);  // 001D8F4C push esi
    CallAt(c, R32(0x922CE0u), 0x001D8F53);  // 001D8F4D call [0x00922CE0]
    c.edx = 0u;  // 001D8F53 xor edx, edx
    c.esp = c.esp + 0x4u;  // 001D8F55 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0xFFFFFF79u)) ? 1u : 0u);  // 001D8F5D setl dl
    c.eax = c.edx;  // 001D8F60 mov eax, edx
    if (c.eax == 0) goto loc_001D8F96;  // 001D8F64 jz 0x001D8F96
loc_001D8F66:
    c.eax = R32(0x8CF444u);  // 001D8F66 mov eax, [0x008CF444]
loc_001D8F6B:
    Push(c, 0x3F800000u);  // 001D8F6B push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D8F70 push 0x3D4CCCCD
    W32(c.esp + 0x2Cu, c.ebx);  // 001D8F75 mov [esp+0x2C], ebx
    Push(c, 0x3F800000u);  // 001D8F79 push 0x3F800000
loc_001D8F7E:
    Push(c, c.eax);  // 001D8F7E push eax
    c.ecx = c.esp + 0x34u;  // 001D8F7F lea ecx, [esp+0x34]
    c.edx = c.esp + 0x60u;  // 001D8F83 lea edx, [esp+0x60]
    Push(c, c.ecx);  // 001D8F87 push ecx
    Push(c, c.edx);  // 001D8F88 push edx
    CallAt(c, 0x00181530, 0x001D8F8E);  // 001D8F89 call 0x00181530
    c.esp = c.esp + 0x18u;  // 001D8F8E add esp, 0x18
    goto loc_001D915E;  // 001D8F91 jmp 0x001D915E
loc_001D8F96:
    c.eax = 0u;  // 001D8F96 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x3Cu)) ? 1u : 0u);  // 001D8F9B setl al
    Push(c, 0x3F800000u);  // 001D8F9E push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D8FA3 push 0x3D4CCCCD
    c.edx = c.esp + 0x58u;  // 001D8FA8 lea edx, [esp+0x58]
    c.ecx = c.esp + 0x2Cu;  // 001D8FAC lea ecx, [esp+0x2C]
    W32(c.esp + 0x2Cu, c.ebx);  // 001D8FB0 mov [esp+0x2C], ebx
    Push(c, 0x3F800000u);  // 001D8FB4 push 0x3F800000
    if (c.eax != 0) {  // 001D8FBB jz 0x001D8FD2
        c.eax = R32(0x8CF48Cu);  // 001D8FBD mov eax, [0x008CF48C]
        Push(c, c.eax);  // 001D8FC2 push eax
        Push(c, c.ecx);  // 001D8FC3 push ecx
        Push(c, c.edx);  // 001D8FC4 push edx
        CallAt(c, 0x00181530, 0x001D8FCA);  // 001D8FC5 call 0x00181530
        c.esp = c.esp + 0x18u;  // 001D8FCA add esp, 0x18
        goto loc_001D915E;  // 001D8FCD jmp 0x001D915E
    }
    c.eax = R32(0x8CF480u);  // 001D8FD2 mov eax, [0x008CF480]
    Push(c, c.eax);  // 001D8FD7 push eax
    Push(c, c.ecx);  // 001D8FD8 push ecx
    Push(c, c.edx);  // 001D8FD9 push edx
    CallAt(c, 0x00181530, 0x001D8FDF);  // 001D8FDA call 0x00181530
    c.esp = c.esp + 0x18u;  // 001D8FDF add esp, 0x18
    goto loc_001D915E;  // 001D8FE2 jmp 0x001D915E
loc_001D8FE7:
    c.eax = 0u;  // 001D8FE7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x32u)) ? 1u : 0u);  // 001D8FEC setl al
    Push(c, 0x3F800000u);  // 001D8FEF push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D8FF4 push 0x3D4CCCCD
    c.edx = c.esp + 0x58u;  // 001D8FF9 lea edx, [esp+0x58]
    c.ecx = c.esp + 0x2Cu;  // 001D8FFD lea ecx, [esp+0x2C]
    W32(c.esp + 0x2Cu, c.ebx);  // 001D9001 mov [esp+0x2C], ebx
    Push(c, 0x3F800000u);  // 001D9005 push 0x3F800000
    if (c.eax != 0) {  // 001D900C jz 0x001D9023
        c.eax = R32(0x8CD794u);  // 001D900E mov eax, [0x008CD794]
        Push(c, c.eax);  // 001D9013 push eax
        Push(c, c.ecx);  // 001D9014 push ecx
        Push(c, c.edx);  // 001D9015 push edx
        CallAt(c, 0x00181530, 0x001D901B);  // 001D9016 call 0x00181530
        c.esp = c.esp + 0x18u;  // 001D901B add esp, 0x18
        goto loc_001D915E;  // 001D901E jmp 0x001D915E
    }
    c.eax = R32(0x8CD7A0u);  // 001D9023 mov eax, [0x008CD7A0]
    Push(c, c.eax);  // 001D9028 push eax
    Push(c, c.ecx);  // 001D9029 push ecx
    Push(c, c.edx);  // 001D902A push edx
    CallAt(c, 0x00181530, 0x001D9030);  // 001D902B call 0x00181530
    c.esp = c.esp + 0x18u;  // 001D9030 add esp, 0x18
    goto loc_001D915E;  // 001D9033 jmp 0x001D915E
loc_001D9038:
    c.eax = R32(0x8CF114u);  // 001D9038 mov eax, [0x008CF114]
    goto loc_001D9141;  // 001D903D jmp 0x001D9141
loc_001D9042:
    if (c.eax == 0x19669CD9u) goto loc_001D905A;  // 001D9047 jz 0x001D905A
    if (c.eax == 0xC1165808u) goto loc_001D905A;  // 001D904E jz 0x001D905A
loc_001D9050:
    Push(c, 0x826A9Cu);  // 001D9050 push 0x826A9C
    goto loc_001D8C0B;  // 001D9055 jmp 0x001D8C0B
loc_001D905A:
    Push(c, c.esi);  // 001D905A push esi
    CallAt(c, R32(0x922CE8u), 0x001D9061);  // 001D905B call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D9061 add esp, 0x04
    if (c.eax == 0x359844u) goto loc_001D908D;  // 001D9069 jz 0x001D908D
    Push(c, c.esi);  // 001D906B push esi
    CallAt(c, R32(0x922CE8u), 0x001D9072);  // 001D906C call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D9072 add esp, 0x04
    if (c.eax == 0xD667B8D4u) goto loc_001D908D;  // 001D907A jz 0x001D908D
    Push(c, c.esi);  // 001D907C push esi
    CallAt(c, R32(0x922CE8u), 0x001D9083);  // 001D907D call [0x00922CE8]
    c.esp = c.esp + 0x4u;  // 001D9083 add esp, 0x04
    if (c.eax != 0x36980Bu) goto loc_001D90C5;  // 001D908B jnz 0x001D90C5
loc_001D908D:
    Push(c, c.esi);  // 001D908D push esi
    CallAt(c, R32(0x922CE0u), 0x001D9094);  // 001D908E call [0x00922CE0]
    c.ecx = 0u;  // 001D9094 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D9096 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x87u)) ? 1u : 0u);  // 001D909E setnle cl
    c.eax = c.ecx;  // 001D90A1 mov eax, ecx
    if (c.eax != 0) goto loc_001D913C;  // 001D90A5 jnz 0x001D913C
    Push(c, c.esi);  // 001D90AB push esi
    CallAt(c, R32(0x922CE0u), 0x001D90B2);  // 001D90AC call [0x00922CE0]
    c.edx = 0u;  // 001D90B2 xor edx, edx
    c.esp = c.esp + 0x4u;  // 001D90B4 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0xFFFFFF79u)) ? 1u : 0u);  // 001D90BC setl dl
    c.eax = c.edx;  // 001D90BF mov eax, edx
    if (c.eax != 0) goto loc_001D913C;  // 001D90C3 jnz 0x001D913C
loc_001D90C5:
    c.eax = 0u;  // 001D90C5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x19u)) ? 1u : 0u);  // 001D90CA setl al
    if (c.eax != 0) {  // 001D90CF jz 0x001D90DB
        c.eax = R32(0x8CE580u);  // 001D90D1 mov eax, [0x008CE580]
        goto loc_001D8F6B;  // 001D90D6 jmp 0x001D8F6B
    }
    c.eax = 0u;  // 001D90DB xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x32u)) ? 1u : 0u);  // 001D90E0 setl al
    Push(c, 0x3F800000u);  // 001D90E3 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D90E8 push 0x3D4CCCCD
    W32(c.esp + 0x2Cu, c.ebx);  // 001D90ED mov [esp+0x2C], ebx
    Push(c, 0x3F800000u);  // 001D90F1 push 0x3F800000
    if (c.eax != 0) {  // 001D90F8 jz 0x001D9104
        c.eax = R32(0x8CE5A4u);  // 001D90FA mov eax, [0x008CE5A4]
        goto loc_001D8F7E;  // 001D90FF jmp 0x001D8F7E
    }
    c.eax = 0u;  // 001D9104 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x4Bu)) ? 1u : 0u);  // 001D9109 setl al
    c.edx = c.esp + 0x5Cu;  // 001D910C lea edx, [esp+0x5C]
    c.ecx = c.esp + 0x30u;  // 001D9110 lea ecx, [esp+0x30]
    if (c.eax != 0) {  // 001D9116 jz 0x001D912A
        c.eax = R32(0x8CE598u);  // 001D9118 mov eax, [0x008CE598]
        Push(c, c.eax);  // 001D911D push eax
        Push(c, c.ecx);  // 001D911E push ecx
        Push(c, c.edx);  // 001D911F push edx
        CallAt(c, 0x00181530, 0x001D9125);  // 001D9120 call 0x00181530
        c.esp = c.esp + 0x18u;  // 001D9125 add esp, 0x18
        goto loc_001D915E;  // 001D9128 jmp 0x001D915E
    }
    c.eax = R32(0x8CE58Cu);  // 001D912A mov eax, [0x008CE58C]
    Push(c, c.eax);  // 001D912F push eax
    Push(c, c.ecx);  // 001D9130 push ecx
    Push(c, c.edx);  // 001D9131 push edx
    CallAt(c, 0x00181530, 0x001D9137);  // 001D9132 call 0x00181530
    c.esp = c.esp + 0x18u;  // 001D9137 add esp, 0x18
    goto loc_001D915E;  // 001D913A jmp 0x001D915E
loc_001D913C:
    c.eax = R32(0x8CE5B0u);  // 001D913C mov eax, [0x008CE5B0]
loc_001D9141:
    Push(c, 0x0u);  // 001D9141 push 0x00
    Push(c, 0x3F800000u);  // 001D9143 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001D9148 push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001D914D push 0x3F800000
    Push(c, c.eax);  // 001D9152 push eax
loc_001D9153:
    Push(c, c.ebx);  // 001D9153 push ebx
    Push(c, c.esi);  // 001D9154 push esi
    CallAt(c, R32(0x9225E0u), 0x001D915B);  // 001D9155 call [0x009225E0]
    c.esp = c.esp + 0x1Cu;  // 001D915B add esp, 0x1C
loc_001D915E:
    Push(c, c.ecx);  // 001D915E push ecx
    c.ecx = c.esp;  // 001D915F mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 001D9161 mov [esp+0x54], esp
    Push(c, 0x922E90u);  // 001D9165 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D916F);  // 001D916A call 0x0011D5E0
    Push(c, 0x0u);  // 001D916F push 0x00
    c.eax = c.ebx;  // 001D9171 mov eax, ebx
    Push(c, c.eax);  // 001D9173 push eax
    Push(c, c.ecx);  // 001D9174 push ecx
    c.eax = c.esp;  // 001D9175 mov eax, esp
    c.ecx = c.esp + 0x34u;  // 001D9177 lea ecx, [esp+0x34]
    W32(c.esp + 0x60u, c.esp);  // 001D917B mov [esp+0x60], esp
    Push(c, c.ecx);  // 001D917F push ecx
    W32(c.eax, c.esi);  // 001D9180 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D9187);  // 001D9182 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D9187 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 001D918A lea ecx, [esp+0x24]
loc_001D918E:
    CallAt(c, 0x0011D640, 0x001D9193);  // 001D918E call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 001D9193 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 001D9197 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D91A4);  // 001D919F call 0x0011D640
loc_001D91A4:
    c.ecx = R32(c.esp + 0x40u);  // 001D91A4 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 001D91A8 pop edi
    c.esi = Pop(c);  // 001D91A9 pop esi
    c.ebp = Pop(c);  // 001D91AA pop ebp
    W32(c.fs_base, c.ecx);  // 001D91AB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001D91B2 pop ebx
    c.esp = c.esp + 0x3Cu;  // 001D91B3 add esp, 0x3C
    return Ret(c);  // 001D91B6 ret
}

// Bro_run__main (001D99E0): the run script: the stance picked, the run anims for the four directions blended by the move, shots at the enemy while running when he faces him, the changes between stand, crouch and prone, again and again
void Bro_run__main(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001D99E0 push 0xFFFFFFFF
    Push(c, 0x371BCEu);  // 001D99E2 push 0x371BCE
    c.eax = R32(c.fs_base);  // 001D99E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001D99ED push eax
    W32(c.fs_base, c.esp);  // 001D99EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x7Cu;  // 001D99F5 sub esp, 0x7C
    Push(c, c.ebx);  // 001D99F8 push ebx
    Push(c, c.ebp);  // 001D99F9 push ebp
    Push(c, c.esi);  // 001D99FA push esi
    Push(c, c.edi);  // 001D99FB push edi
    c.ebx = 0u;  // 001D99FC xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 001D99FE mov [esp+0x20], ebx
    c.esi = R32(c.esp + 0x9Cu);  // 001D9A02 mov esi, [esp+0x9C]
    Push(c, 0x7B4E7F7u);  // 001D9A09 push 0x7B4E7F7
    Push(c, c.esi);  // 001D9A0E push esi
    CallAt(c, R32(0x922188u), 0x001D9A15);  // 001D9A0F call [0x00922188]
    Push(c, c.esi);  // 001D9A15 push esi
    CallAt(c, 0x0011DB20, 0x001D9A1B);  // 001D9A16 call 0x0011DB20
    c.edi = c.eax;  // 001D9A1B mov edi, eax
    c.esp = c.esp + 0xCu;  // 001D9A1D add esp, 0x0C
    if (c.edi == c.ebx) {  // 001D9A22 jnz 0x001D9A29
        c.edi = 0x922E94u;  // 001D9A24 mov edi, 0x922E94
    }
    Push(c, 0x2181000Bu);  // 001D9A29 push 0x2181000B
    c.ecx = c.edi;  // 001D9A2E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D9A35);  // 001D9A30 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001D9A37 jnz 0x001D9A4B
        c.eax = R32(0x922EB4u);  // 001D9A39 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D9A3E push eax
        Push(c, 0x2181000Bu);  // 001D9A3F push 0x2181000B
        c.ecx = c.edi;  // 001D9A44 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D9A4B);  // 001D9A46 call 0x0011EA10
    }
    c.edi = R32(c.eax);  // 001D9A4B mov edi, [eax]
    c.eax = 0x1C6CEu;  // 001D9A4D mov eax, 0x1C6CE
    Push(c, c.eax);  // 001D9A52 push eax
    Push(c, c.ecx);  // 001D9A53 push ecx
    c.eax = c.esp;  // 001D9A54 mov eax, esp
    W32(c.eax, c.esi);  // 001D9A56 mov [eax], esi
    CallAt(c, 0x001A1F50, 0x001D9A5D);  // 001D9A58 call 0x001A1F50
    c.esp = c.esp + 0x4u;  // 001D9A5D add esp, 0x04
    c.eax = c.esp;  // 001D9A60 mov eax, esp
    W32(c.eax, c.esi);  // 001D9A62 mov [eax], esi
    CallAt(c, 0x001A2260, 0x001D9A69);  // 001D9A64 call 0x001A2260
    Push(c, c.esi);  // 001D9A69 push esi
    CallAt(c, R32(0x922DC0u), 0x001D9A70);  // 001D9A6A call [0x00922DC0]
    c.esp = c.esp + 0x8u;  // 001D9A70 add esp, 0x08
    if (c.eax == 0x19669CD9u) {  // 001D9A78 jnz 0x001D9A9C
        Push(c, c.ecx);  // 001D9A7A push ecx
        c.ecx = c.esp;  // 001D9A7B mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 001D9A7D mov [esp+0x20], esp
        Push(c, 0x826B68u);  // 001D9A81 push 0x826B68
        CallAt(c, 0x0011EB50, 0x001D9A8B);  // 001D9A86 call 0x0011EB50
        Push(c, c.ecx);  // 001D9A8B push ecx
        c.eax = c.esp;  // 001D9A8C mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 001D9A8E mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 001D9A92 mov [eax], esi
        CallAt(c, 0x001BB930, 0x001D9A99);  // 001D9A94 call 0x001BB930
        c.esp = c.esp + 0x8u;  // 001D9A99 add esp, 0x08
    }
    if (c.edi <= 0x689C5825u) {  // 001D9AA2 jnbe 0x001D9AD8
        if (c.edi == 0x689C5825u) goto loc_001D9B1D;  // 001D9AA4 jz 0x001D9B1D
        if (c.edi <= 0x388A1C90u) {  // 001D9AAC jnbe 0x001D9AC8
            if (c.edi == 0x388A1C90u) goto loc_001D9B1D;  // 001D9AAE jz 0x001D9B1D
            if (c.edi == 0x35A8E5u) goto loc_001D9B1D;  // 001D9AB6 jz 0x001D9B1D
            if (c.edi == 0x2AA2FDB3u) goto loc_001D9B1D;  // 001D9ABE jz 0x001D9B1D
            ua = c.edi; ub = 0x3124FE8Fu;
            goto loc_001D9B08;  // 001D9AC6 jmp 0x001D9B08
        }
        if (c.edi == 0x38948440u) goto loc_001D9B1D;  // 001D9ACE jz 0x001D9B1D
        ua = c.edi; ub = 0x38B92491u;
        goto loc_001D9B08;  // 001D9AD6 jmp 0x001D9B08
    }
    if (c.edi <= 0xD8562C89u) {  // 001D9ADE jnbe 0x001D9AFA
        if (c.edi == 0xD8562C89u) goto loc_001D9B1D;  // 001D9AE0 jz 0x001D9B1D
        if (c.edi == 0x91649867u) goto loc_001D9B1D;  // 001D9AE8 jz 0x001D9B1D
        if (c.edi == 0x9C8414FCu) goto loc_001D9B1D;  // 001D9AF0 jz 0x001D9B1D
        ua = c.edi; ub = 0xA1CB941Du;
        goto loc_001D9B08;  // 001D9AF8 jmp 0x001D9B08
    }
    if (c.edi == 0xD8651488u) goto loc_001D9B1D;  // 001D9B00 jz 0x001D9B1D
    ua = c.edi; ub = 0xEF68C4D4u;
loc_001D9B08:
    if (ua == ub) goto loc_001D9B1D;  // 001D9B08 jz 0x001D9B1D
    Push(c, c.ecx);  // 001D9B0A push ecx
    c.eax = c.esp;  // 001D9B0B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001D9B0D mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001D9B11 mov [eax], esi
    CallAt(c, 0x001D5E30, 0x001D9B18);  // 001D9B13 call 0x001D5E30
    c.esp = c.esp + 0x4u;  // 001D9B18 add esp, 0x04
    goto loc_001D9B3F;  // 001D9B1B jmp 0x001D9B3F
loc_001D9B1D:
    Push(c, c.ecx);  // 001D9B1D push ecx
    c.ecx = c.esp;  // 001D9B1E mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 001D9B20 mov [esp+0x20], esp
    Push(c, 0x826954u);  // 001D9B24 push 0x826954
    CallAt(c, 0x0011EB50, 0x001D9B2E);  // 001D9B29 call 0x0011EB50
    Push(c, c.ecx);  // 001D9B2E push ecx
    c.eax = c.esp;  // 001D9B2F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001D9B31 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001D9B35 mov [eax], esi
    CallAt(c, 0x001D5F70, 0x001D9B3C);  // 001D9B37 call 0x001D5F70
    c.esp = c.esp + 0x8u;  // 001D9B3C add esp, 0x08
loc_001D9B3F:
    LoadSS(c, 0, R32(0x83EBF8u));  // 001D9B3F movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001D9B47 movss [esp+0x28], xmm0
    W32(c.esp + 0x14u, c.ebx);  // 001D9B4D mov [esp+0x14], ebx
loc_001D9B51:
    c.eax = R32(c.esp + 0x14u);  // 001D9B51 mov eax, [esp+0x14]
    Push(c, c.ecx);  // 001D9B55 push ecx
    c.eax = c.eax + 1u;  // 001D9B56 inc eax
    W32(c.esp + 0x18u, c.eax);  // 001D9B57 mov [esp+0x18], eax
    c.eax = c.esp;  // 001D9B5B mov eax, esp
    c.ecx = c.esp + 0x58u;  // 001D9B5D lea ecx, [esp+0x58]
    W32(c.esp + 0x14u, c.esp);  // 001D9B61 mov [esp+0x14], esp
    Push(c, c.ecx);  // 001D9B65 push ecx
    W32(c.eax, c.esi);  // 001D9B66 mov [eax], esi
    CallAt(c, 0x001A0F70, 0x001D9B6D);  // 001D9B68 call 0x001A0F70
    c.edx = R32(c.esp + 0x30u);  // 001D9B6D mov edx, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 001D9B71 add esp, 0x08
    Push(c, c.edx);  // 001D9B74 push edx
    Push(c, c.ecx);  // 001D9B75 push ecx
    c.eax = c.esp;  // 001D9B76 mov eax, esp
    W32(c.eax, c.esi);  // 001D9B78 mov [eax], esi
    c.eax = c.esp + 0x2Fu;  // 001D9B7A lea eax, [esp+0x2F]
    W32(c.esp + 0x18u, c.esp);  // 001D9B7E mov [esp+0x18], esp
    Push(c, c.eax);  // 001D9B82 push eax
    CallAt(c, 0x001ABB70, 0x001D9B88);  // 001D9B83 call 0x001ABB70
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D9B88 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 001D9B8A add esp, 0x0C
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_001D9CE0;  // 001D9B8F jnz 0x001D9CE0
    c.ecx = c.esp + 0x64u;  // 001D9B95 lea ecx, [esp+0x64]
    Push(c, c.esi);  // 001D9B99 push esi
    Push(c, c.ecx);  // 001D9B9A push ecx
    CallAt(c, R32(0x922D58u), 0x001D9BA1);  // 001D9B9B call [0x00922D58]
    c.eax = R32(c.eax);  // 001D9BA1 mov eax, [eax]
    Push(c, c.eax);  // 001D9BA3 push eax
    CallAt(c, R32(0x922214u), 0x001D9BAA);  // 001D9BA4 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 001D9BAA add esp, 0x0C
    if (c.eax == 0) goto loc_001D9C04;  // 001D9BAF jz 0x001D9C04
    c.edx = R32(0x922EF8u);  // 001D9BB1 mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x84u);  // 001D9BB7 mov eax, [edx+0x84]
    if (c.eax != 0x330A19u) {  // 001D9BC2 jz 0x001D9BCB
        if (c.eax != 0xDC63AACDu) goto loc_001D9C04;  // 001D9BC9 jnz 0x001D9C04
    }
    c.eax = c.esp + 0x50u;  // 001D9BCB lea eax, [esp+0x50]
    Push(c, c.eax);  // 001D9BCF push eax
    c.ecx = c.esp + 0xA0u;  // 001D9BD0 lea ecx, [esp+0xA0]
    CallAt(c, 0x0011B2D0, 0x001D9BDC);  // 001D9BD7 call 0x0011B2D0
    c.ecx = R32(c.esp + 0x20u);  // 001D9BDC mov ecx, [esp+0x20]
    c.ecx = c.ecx | 0x1u;  // 001D9BE0 or ecx, 0x01
    Push(c, 0x832084u);  // 001D9BE3 push 0x832084
    Push(c, c.eax);  // 001D9BE8 push eax
    W32(c.esp + 0x9Cu, c.ebx);  // 001D9BE9 mov [esp+0x9C], ebx
    W32(c.esp + 0x28u, c.ecx);  // 001D9BF0 mov [esp+0x28], ecx
    CallAt(c, 0x0011D7C0, 0x001D9BF9);  // 001D9BF4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001D9BF9 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001D9CE0;  // 001D9BFE jz 0x001D9CE0
loc_001D9C04:
    c.eax = R32(c.esp + 0x54u);  // 001D9C04 mov eax, [esp+0x54]
    if (c.eax == 0xA39D17DDu) goto loc_001D9CE0;  // 001D9C0D jz 0x001D9CE0
    if (c.eax == 0x318FBE80u) goto loc_001D9CE0;  // 001D9C18 jz 0x001D9CE0
    if (c.eax == 0x45963119u) goto loc_001D9CE0;  // 001D9C23 jz 0x001D9CE0
    if (c.eax == 0x1BDC7u) goto loc_001D9CE0;  // 001D9C2E jz 0x001D9CE0
    if (c.eax == 0xE6A85D8Cu) goto loc_001D9CE0;  // 001D9C39 jz 0x001D9CE0
    Push(c, c.ecx);  // 001D9C3F push ecx
    c.eax = c.esp;  // 001D9C40 mov eax, esp
    c.ecx = c.esp + 0x8Cu;  // 001D9C42 lea ecx, [esp+0x8C]
    W32(c.esp + 0x14u, c.esp);  // 001D9C49 mov [esp+0x14], esp
    Push(c, c.ecx);  // 001D9C4D push ecx
    W32(c.eax, c.esi);  // 001D9C4E mov [eax], esi
    CallAt(c, 0x001A1CE0, 0x001D9C55);  // 001D9C50 call 0x001A1CE0
    c.edx = R32(c.eax);  // 001D9C55 mov edx, [eax]
    LoadSS(c, 0, R32(0x83EBC4u));  // 001D9C57 movss xmm0, dword ptr [0x0083EBC4]
    c.esp = c.esp + 0x8u;  // 001D9C5F add esp, 0x08
    W32(c.esp + 0x10u, c.edx);  // 001D9C62 mov [esp+0x10], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 001D9C6B jbe 0x001D9C74
        c.eax = 0x1u;  // 001D9C6D mov eax, 0x01
        goto loc_001D9C76;  // 001D9C72 jmp 0x001D9C76
    }
    c.eax = 0u;  // 001D9C74 xor eax, eax
loc_001D9C76:
    c.xmm[0] = X86Xmm{};  // 001D9C76 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 001D9C79 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001D9C80 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D9CE0;  // 001D9C84 jnp 0x001D9CE0
    c.eax = R32(0x922EBCu);  // 001D9C86 mov eax, [0x00922EBC]
    Push(c, c.eax);  // 001D9C8B push eax
    Push(c, c.ecx);  // 001D9C8C push ecx
    c.ecx = R32(0x922E84u);  // 001D9C8D mov ecx, [0x00922E84]
    c.eax = c.esp;  // 001D9C93 mov eax, esp
    W32(c.eax, c.ecx);  // 001D9C95 mov [eax], ecx
    c.esp = c.esp - 0xCu;  // 001D9C97 sub esp, 0x0C
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 001D9C9A movss [esp+0x58], xmm0
    c.eax = R32(c.esp + 0x58u);  // 001D9CA0 mov eax, [esp+0x58]
    c.edx = c.esp;  // 001D9CA4 mov edx, esp
    W32(c.edx, c.eax);  // 001D9CA6 mov [edx], eax
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 001D9CA8 movss [esp+0x5C], xmm0
    c.ecx = R32(c.esp + 0x5Cu);  // 001D9CAE mov ecx, [esp+0x5C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 001D9CB2 movss [esp+0x60], xmm0
    c.eax = R32(c.esp + 0x60u);  // 001D9CB8 mov eax, [esp+0x60]
    W32(c.edx + 0x4u, c.ecx);  // 001D9CBC mov [edx+0x04], ecx
    Push(c, c.ecx);  // 001D9CBF push ecx
    W32(c.edx + 0x8u, c.eax);  // 001D9CC0 mov [edx+0x08], eax
    c.eax = c.esp;  // 001D9CC3 mov eax, esp
    c.ecx = c.esp + 0x33u;  // 001D9CC5 lea ecx, [esp+0x33]
    Push(c, c.ecx);  // 001D9CC9 push ecx
    W32(c.eax, c.esi);  // 001D9CCA mov [eax], esi
    CallAt(c, 0x001B2990, 0x001D9CD1);  // 001D9CCC call 0x001B2990
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x37u)));  // 001D9CD1 mov al, byte ptr [esp+0x37]
    c.esp = c.esp + 0x1Cu;  // 001D9CD5 add esp, 0x1C
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_001D9CE0;  // 001D9CDA jz 0x001D9CE0
    SetLow8(c.eax, 0x1u);  // 001D9CDC mov al, 0x01
    goto loc_001D9CE2;  // 001D9CDE jmp 0x001D9CE2
loc_001D9CE0:
    SetLow8(c.eax, 0u);  // 001D9CE0 xor al, al
loc_001D9CE2:
    c.ebp = (c.eax & 0xFF);  // 001D9CE2 movzx ebp, al
    ua = uint32_t(R8(c.esp + 0x20u)); ub = 0x1u;
    W32(c.esp + 0x94u, 0xFFFFFFFFu);  // 001D9CEA mov dword ptr [esp+0x94], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 001D9CF5 jz 0x001D9D0B
        c.eax = R32(c.esp + 0x20u);  // 001D9CF7 mov eax, [esp+0x20]
        c.eax = c.eax & 0xFFFFFFFEu;  // 001D9CFB and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x50u;  // 001D9CFE lea ecx, [esp+0x50]
        W32(c.esp + 0x20u, c.eax);  // 001D9D02 mov [esp+0x20], eax
        CallAt(c, 0x0011D640, 0x001D9D0B);  // 001D9D06 call 0x0011D640
    }
    Push(c, c.esi);  // 001D9D0B push esi
    CallAt(c, R32(0x922DC0u), 0x001D9D12);  // 001D9D0C call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D9D12 add esp, 0x04
    if (c.eax == 0x738B1A5u) {  // 001D9D1A jnz 0x001D9D23
        c.eax = 0xC1165808u;  // 001D9D1C mov eax, 0xC1165808
        goto loc_001D9D60;  // 001D9D21 jmp 0x001D9D60
    }
    Push(c, c.esi);  // 001D9D23 push esi
    CallAt(c, R32(0x922DC0u), 0x001D9D2A);  // 001D9D24 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D9D2A add esp, 0x04
    if (c.eax != 0xC1165808u) goto loc_001D9D4B;  // 001D9D32 jnz 0x001D9D4B
    Push(c, 0x64u);  // 001D9D34 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D9D3C);  // 001D9D36 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001D9D3C add esp, 0x04
    if (int32_t(c.eax) <= int32_t(0x5Au)) goto loc_001D9D4B;  // 001D9D42 jle 0x001D9D4B
    c.eax = 0x70B89A4u;  // 001D9D44 mov eax, 0x70B89A4
    goto loc_001D9D60;  // 001D9D49 jmp 0x001D9D60
loc_001D9D4B:
    if (c.ebp != c.ebx) {  // 001D9D4D jz 0x001D9D56
        c.eax = 0x70B89A4u;  // 001D9D4F mov eax, 0x70B89A4
        goto loc_001D9D60;  // 001D9D54 jmp 0x001D9D60
    }
    Push(c, c.esi);  // 001D9D56 push esi
    CallAt(c, R32(0x922DC0u), 0x001D9D5D);  // 001D9D57 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D9D5D add esp, 0x04
loc_001D9D60:
    Push(c, c.eax);  // 001D9D60 push eax
    Push(c, c.ecx);  // 001D9D61 push ecx
    c.eax = c.esp;  // 001D9D62 mov eax, esp
    c.edx = c.esp + 0x64u;  // 001D9D64 lea edx, [esp+0x64]
    W32(c.esp + 0x18u, c.esp);  // 001D9D68 mov [esp+0x18], esp
    Push(c, c.edx);  // 001D9D6C push edx
    W32(c.eax, c.esi);  // 001D9D6D mov [eax], esi
    CallAt(c, 0x001A1DD0, 0x001D9D74);  // 001D9D6F call 0x001A1DD0
    c.edi = R32(c.eax);  // 001D9D74 mov edi, [eax]
    c.esp = c.esp + 0xCu;  // 001D9D76 add esp, 0x0C
    if (c.ebp == c.ebx) goto loc_001D9D91;  // 001D9D7B jz 0x001D9D91
    if (c.edi != 0x70B89A4u) {  // 001D9D83 jz 0x001D9D8D
        if (c.edi != 0xC1165808u) goto loc_001D9D91;  // 001D9D8B jnz 0x001D9D91
    }
    SetLow8(c.eax, 0x1u);  // 001D9D8D mov al, 0x01
    goto loc_001D9D93;  // 001D9D8F jmp 0x001D9D93
loc_001D9D91:
    SetLow8(c.eax, 0u);  // 001D9D91 xor al, al
loc_001D9D93:
    c.eax = (c.eax & 0xFF);  // 001D9D93 movzx eax, al
    if (c.eax == c.ebx) goto loc_001DA075;  // 001D9D98 jz 0x001DA075
    c.eax = R32(0x922EFCu);  // 001D9D9E mov eax, [0x00922EFC]
    c.eax = c.eax + 0x160u;  // 001D9DA3 add eax, 0x160
    Push(c, c.eax);  // 001D9DA8 push eax
    c.ecx = c.esp + 0x5Cu;  // 001D9DA9 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011D5E0, 0x001D9DB2);  // 001D9DAD call 0x0011D5E0
    c.ecx = c.esp + 0x58u;  // 001D9DB2 lea ecx, [esp+0x58]
    CallAt(c, 0x0011D640, 0x001D9DBB);  // 001D9DB6 call 0x0011D640
    Push(c, c.esi);  // 001D9DBB push esi
    CallAt(c, R32(0x922DC0u), 0x001D9DC2);  // 001D9DBC call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D9DC2 add esp, 0x04
    if (c.eax == 0x70B89A4u) goto loc_001D9DD8;  // 001D9DCA jz 0x001D9DD8
    if (c.edi != 0x70B89A4u) goto loc_001D9DD8;  // 001D9DD2 jnz 0x001D9DD8
    c.ecx = c.edi;  // 001D9DD4 mov ecx, edi
    goto loc_001D9DF3;  // 001D9DD6 jmp 0x001D9DF3
loc_001D9DD8:
    Push(c, c.esi);  // 001D9DD8 push esi
    CallAt(c, R32(0x922DC0u), 0x001D9DDF);  // 001D9DD9 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D9DDF add esp, 0x04
    if (c.eax == 0xC1165808u) goto loc_001D9E0B;  // 001D9DE7 jz 0x001D9E0B
    if (c.edi != 0xC1165808u) goto loc_001D9E0B;  // 001D9DEF jnz 0x001D9E0B
    c.ecx = c.edi;  // 001D9DF1 mov ecx, edi
loc_001D9DF3:
    c.eax = 0x1C6CEu;  // 001D9DF3 mov eax, 0x1C6CE
    Push(c, c.eax);  // 001D9DF8 push eax
    Push(c, c.ecx);  // 001D9DF9 push ecx
    Push(c, c.ecx);  // 001D9DFA push ecx
    c.eax = c.esp;  // 001D9DFB mov eax, esp
    W32(c.eax, c.esi);  // 001D9DFD mov [eax], esi
    W32(c.esp + 0x1Cu, c.esp);  // 001D9DFF mov [esp+0x1C], esp
    CallAt(c, 0x001A00C0, 0x001D9E08);  // 001D9E03 call 0x001A00C0
    c.esp = c.esp + 0xCu;  // 001D9E08 add esp, 0x0C
loc_001D9E0B:
    Push(c, c.esi);  // 001D9E0B push esi
    CallAt(c, R32(0x922DC0u), 0x001D9E12);  // 001D9E0C call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D9E12 add esp, 0x04
    if (c.eax == 0x70B89A4u) {  // 001D9E1A jnz 0x001D9E71
        Push(c, 0x8CF588u);  // 001D9E1C push 0x8CF588
        Push(c, 0x8CF594u);  // 001D9E21 push 0x8CF594
        Push(c, 0x8CF5ACu);  // 001D9E26 push 0x8CF5AC
        Push(c, 0x8CF5A0u);  // 001D9E2B push 0x8CF5A0
        Push(c, 0x8CF570u);  // 001D9E30 push 0x8CF570
        Push(c, 0x8CF57Cu);  // 001D9E35 push 0x8CF57C
        Push(c, c.ecx);  // 001D9E3A push ecx
        c.eax = c.esp;  // 001D9E3B mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D9E3D mov [esp+0x2C], esp
        Push(c, 0x19FF70u);  // 001D9E41 push 0x19FF70
        Push(c, c.ebx);  // 001D9E46 push ebx
        Push(c, c.ebx);  // 001D9E47 push ebx
        Push(c, c.ebx);  // 001D9E48 push ebx
        Push(c, c.ebx);  // 001D9E49 push ebx
        W32(c.eax, c.esi);  // 001D9E4A mov [eax], esi
        CallAt(c, 0x001E53E0, 0x001D9E51);  // 001D9E4C call 0x001E53E0
        c.ecx = R32(0x8CD7DCu);  // 001D9E51 mov ecx, [0x008CD7DC]
        c.edx = R32(0x8CF564u);  // 001D9E57 mov edx, [0x008CF564]
        Push(c, c.ebx);  // 001D9E5D push ebx
        Push(c, 0x3F800000u);  // 001D9E5E push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 001D9E63 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 001D9E68 push 0x3F800000
        Push(c, c.ecx);  // 001D9E6D push ecx
        Push(c, c.edx);  // 001D9E6E push edx
        goto loc_001D9EC3;  // 001D9E6F jmp 0x001D9EC3
    }
    Push(c, 0x8CE664u);  // 001D9E71 push 0x8CE664
    Push(c, 0x8CE670u);  // 001D9E76 push 0x8CE670
    Push(c, 0x8CE688u);  // 001D9E7B push 0x8CE688
    Push(c, 0x8CE67Cu);  // 001D9E80 push 0x8CE67C
    Push(c, 0x8CE64Cu);  // 001D9E85 push 0x8CE64C
    Push(c, 0x8CE658u);  // 001D9E8A push 0x8CE658
    Push(c, c.ecx);  // 001D9E8F push ecx
    c.eax = c.esp;  // 001D9E90 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D9E92 mov [esp+0x2C], esp
    Push(c, 0x19FF70u);  // 001D9E96 push 0x19FF70
    Push(c, c.ebx);  // 001D9E9B push ebx
    Push(c, c.ebx);  // 001D9E9C push ebx
    Push(c, c.ebx);  // 001D9E9D push ebx
    Push(c, c.ebx);  // 001D9E9E push ebx
    W32(c.eax, c.esi);  // 001D9E9F mov [eax], esi
    CallAt(c, 0x001E53E0, 0x001D9EA6);  // 001D9EA1 call 0x001E53E0
    c.eax = R32(0x8CD7DCu);  // 001D9EA6 mov eax, [0x008CD7DC]
    c.ecx = R32(0x8CE640u);  // 001D9EAB mov ecx, [0x008CE640]
    Push(c, c.ebx);  // 001D9EB1 push ebx
    Push(c, 0x3F800000u);  // 001D9EB2 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 001D9EB7 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 001D9EBC push 0x3F800000
    Push(c, c.eax);  // 001D9EC1 push eax
    Push(c, c.ecx);  // 001D9EC2 push ecx
loc_001D9EC3:
    Push(c, 0x6CD13551u);  // 001D9EC3 push 0x6CD13551
    Push(c, c.esi);  // 001D9EC8 push esi
    CallAt(c, R32(0x9225E4u), 0x001D9ECF);  // 001D9EC9 call [0x009225E4]
    c.edx = R32(c.esp + 0x64u);  // 001D9ECF mov edx, [esp+0x64]
    c.esp = c.esp + 0x50u;  // 001D9ED3 add esp, 0x50
    Push(c, c.edx);  // 001D9ED6 push edx
    Push(c, c.ecx);  // 001D9ED7 push ecx
    c.eax = c.esp;  // 001D9ED8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001D9EDA mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 001D9EDE mov [eax], esi
    CallAt(c, 0x001BA4E0, 0x001D9EE5);  // 001D9EE0 call 0x001BA4E0
    Push(c, c.esi);  // 001D9EE5 push esi
    CallAt(c, 0x0011DB20, 0x001D9EEB);  // 001D9EE6 call 0x0011DB20
    c.edi = c.eax;  // 001D9EEB mov edi, eax
    c.esp = c.esp + 0xCu;  // 001D9EED add esp, 0x0C
    if (c.edi == c.ebx) {  // 001D9EF2 jnz 0x001D9EF9
        c.edi = 0x922E94u;  // 001D9EF4 mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001D9EF9 push 0x764918AE
    c.ecx = c.edi;  // 001D9EFE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D9F05);  // 001D9F00 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001D9F07 jnz 0x001D9F1B
        c.eax = R32(0x922EB4u);  // 001D9F09 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D9F0E push eax
        Push(c, 0x764918AEu);  // 001D9F0F push 0x764918AE
        c.ecx = c.edi;  // 001D9F14 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D9F1B);  // 001D9F16 call 0x0011EA10
    }
    if (R32(c.eax) != 0xC028584Cu) {  // 001D9F21 jz 0x001D9F65
        Push(c, c.esi);  // 001D9F23 push esi
        CallAt(c, 0x0011DB20, 0x001D9F29);  // 001D9F24 call 0x0011DB20
        c.edi = c.eax;  // 001D9F29 mov edi, eax
        c.esp = c.esp + 0x4u;  // 001D9F2B add esp, 0x04
        if (c.edi == c.ebx) {  // 001D9F30 jnz 0x001D9F37
            c.edi = 0x922E94u;  // 001D9F32 mov edi, 0x922E94
        }
        Push(c, 0xCCEE5C1u);  // 001D9F37 push 0xCCEE5C1
        c.ecx = c.edi;  // 001D9F3C mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001D9F43);  // 001D9F3E call 0x0011DB70
        if (c.eax == c.ebx) {  // 001D9F45 jnz 0x001D9F59
            c.eax = R32(0x922EB4u);  // 001D9F47 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 001D9F4C push eax
            Push(c, 0xCCEE5C1u);  // 001D9F4D push 0xCCEE5C1
            c.ecx = c.edi;  // 001D9F52 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001D9F59);  // 001D9F54 call 0x0011EA10
        }
        if (R32(c.eax) == 0x1C6CEu) goto loc_001D9FE7;  // 001D9F5F jz 0x001D9FE7
    }
    Push(c, 0x3E800000u);  // 001D9F65 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x001D9F6F);  // 001D9F6A call 0x0011E4F0
    Push(c, c.esi);  // 001D9F6F push esi
    CallAt(c, 0x0011DB20, 0x001D9F75);  // 001D9F70 call 0x0011DB20
    c.edi = c.eax;  // 001D9F75 mov edi, eax
    c.esp = c.esp + 0x8u;  // 001D9F77 add esp, 0x08
    if (c.edi == c.ebx) {  // 001D9F7C jnz 0x001D9F83
        c.edi = 0x922E94u;  // 001D9F7E mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001D9F83 push 0x764918AE
    c.ecx = c.edi;  // 001D9F88 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D9F8F);  // 001D9F8A call 0x0011DB70
    if (c.eax == c.ebx) {  // 001D9F91 jnz 0x001D9FA5
        c.eax = R32(0x922EB4u);  // 001D9F93 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D9F98 push eax
        Push(c, 0x764918AEu);  // 001D9F99 push 0x764918AE
        c.ecx = c.edi;  // 001D9F9E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D9FA5);  // 001D9FA0 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D9FA5 push esi
    W32(c.eax, 0xC4A729A7u);  // 001D9FA6 mov dword ptr [eax], 0xC4A729A7
    CallAt(c, 0x0011DB20, 0x001D9FB1);  // 001D9FAC call 0x0011DB20
    c.edi = c.eax;  // 001D9FB1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D9FB3 add esp, 0x04
    if (c.edi == c.ebx) {  // 001D9FB8 jnz 0x001D9FBF
        c.edi = 0x922E94u;  // 001D9FBA mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D9FBF push 0xCCEE5C1
    c.ecx = c.edi;  // 001D9FC4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D9FCB);  // 001D9FC6 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001D9FCD jnz 0x001D9FE1
        c.eax = R32(0x922EB4u);  // 001D9FCF mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D9FD4 push eax
        Push(c, 0xCCEE5C1u);  // 001D9FD5 push 0xCCEE5C1
        c.ecx = c.edi;  // 001D9FDA mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D9FE1);  // 001D9FDC call 0x0011EA10
    }
    W32(c.eax, 0x1C6CEu);  // 001D9FE1 mov dword ptr [eax], 0x1C6CE
loc_001D9FE7:
    Push(c, c.esi);  // 001D9FE7 push esi
    CallAt(c, R32(0x922DC0u), 0x001D9FEE);  // 001D9FE8 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D9FEE add esp, 0x04
    Push(c, c.eax);  // 001D9FF1 push eax
    Push(c, c.ecx);  // 001D9FF2 push ecx
    c.eax = c.esp;  // 001D9FF3 mov eax, esp
    W32(c.eax, c.esi);  // 001D9FF5 mov [eax], esi
    c.eax = c.esp + 0x8Cu;  // 001D9FF7 lea eax, [esp+0x8C]
    W32(c.esp + 0x18u, c.esp);  // 001D9FFE mov [esp+0x18], esp
    Push(c, c.eax);  // 001DA002 push eax
    CallAt(c, 0x001A1DD0, 0x001DA008);  // 001DA003 call 0x001A1DD0
    c.edi = R32(c.eax);  // 001DA008 mov edi, [eax]
    Push(c, c.esi);  // 001DA00A push esi
    CallAt(c, R32(0x922DC0u), 0x001DA011);  // 001DA00B call [0x00922DC0]
    c.esp = c.esp + 0x10u;  // 001DA011 add esp, 0x10
    if (c.edi != c.eax) goto loc_001DA061;  // 001DA016 jnz 0x001DA061
    Push(c, c.ecx);  // 001DA018 push ecx
    c.eax = c.esp;  // 001DA019 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA01B mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA01F mov [eax], esi
    CallAt(c, 0x001C6840, 0x001DA026);  // 001DA021 call 0x001C6840
    Push(c, c.esi);  // 001DA026 push esi
    CallAt(c, R32(0x922DC0u), 0x001DA02D);  // 001DA027 call [0x00922DC0]
    c.esp = c.esp + 0x8u;  // 001DA02D add esp, 0x08
    Push(c, c.eax);  // 001DA030 push eax
    Push(c, c.ecx);  // 001DA031 push ecx
    c.eax = c.esp;  // 001DA032 mov eax, esp
    c.ecx = c.esp + 0x74u;  // 001DA034 lea ecx, [esp+0x74]
    W32(c.esp + 0x18u, c.esp);  // 001DA038 mov [esp+0x18], esp
    Push(c, c.ecx);  // 001DA03C push ecx
    W32(c.eax, c.esi);  // 001DA03D mov [eax], esi
    CallAt(c, 0x001A1DD0, 0x001DA044);  // 001DA03F call 0x001A1DD0
    c.edi = R32(c.eax);  // 001DA044 mov edi, [eax]
    Push(c, c.esi);  // 001DA046 push esi
    CallAt(c, R32(0x922DC0u), 0x001DA04D);  // 001DA047 call [0x00922DC0]
    c.esp = c.esp + 0x10u;  // 001DA04D add esp, 0x10
    if (c.edi != c.eax) goto loc_001DA061;  // 001DA052 jnz 0x001DA061
    Push(c, 0x3E800000u);  // 001DA054 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x001DA05E);  // 001DA059 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001DA05E add esp, 0x04
loc_001DA061:
    Push(c, 0x6D4893A9u);  // 001DA061 push 0x6D4893A9
    Push(c, c.esi);  // 001DA066 push esi
    CallAt(c, R32(0x9221A4u), 0x001DA06D);  // 001DA067 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001DA06D add esp, 0x08
    goto loc_001D9B51;  // 001DA070 jmp 0x001D9B51
loc_001DA075:
    c.edx = R32(0x922EFCu);  // 001DA075 mov edx, [0x00922EFC]
    c.edx = c.edx + 0x98u;  // 001DA07B add edx, 0x98
    Push(c, c.edx);  // 001DA081 push edx
    c.ecx = c.esp + 0x40u;  // 001DA082 lea ecx, [esp+0x40]
    CallAt(c, 0x0011D5E0, 0x001DA08B);  // 001DA086 call 0x0011D5E0
    c.ecx = c.esp + 0x3Cu;  // 001DA08B lea ecx, [esp+0x3C]
    CallAt(c, 0x0011D640, 0x001DA094);  // 001DA08F call 0x0011D640
    c.eax = 0x1C6CEu;  // 001DA094 mov eax, 0x1C6CE
    Push(c, c.eax);  // 001DA099 push eax
    Push(c, c.edi);  // 001DA09A push edi
    Push(c, c.ecx);  // 001DA09B push ecx
    c.eax = c.esp;  // 001DA09C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001DA09E mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 001DA0A2 mov [eax], esi
    CallAt(c, 0x001A00C0, 0x001DA0A9);  // 001DA0A4 call 0x001A00C0
    Push(c, c.esi);  // 001DA0A9 push esi
    c.ebp = 0u;  // 001DA0AA xor ebp, ebp
    CallAt(c, R32(0x922DC0u), 0x001DA0B2);  // 001DA0AC call [0x00922DC0]
    c.esp = c.esp + 0x10u;  // 001DA0B2 add esp, 0x10
    Push(c, c.eax);  // 001DA0B5 push eax
    Push(c, c.ecx);  // 001DA0B6 push ecx
    c.eax = c.esp;  // 001DA0B7 mov eax, esp
    W32(c.eax, c.esi);  // 001DA0B9 mov [eax], esi
    c.eax = c.esp + 0x84u;  // 001DA0BB lea eax, [esp+0x84]
    W32(c.esp + 0x18u, c.esp);  // 001DA0C2 mov [esp+0x18], esp
    Push(c, c.eax);  // 001DA0C6 push eax
    CallAt(c, 0x001A1DD0, 0x001DA0CC);  // 001DA0C7 call 0x001A1DD0
    c.edi = R32(c.eax);  // 001DA0CC mov edi, [eax]
    Push(c, c.esi);  // 001DA0CE push esi
    CallAt(c, R32(0x922DC0u), 0x001DA0D5);  // 001DA0CF call [0x00922DC0]
    c.esp = c.esp + 0x10u;  // 001DA0D5 add esp, 0x10
    if (c.edi != c.eax) goto loc_001D9B51;  // 001DA0DA jnz 0x001D9B51
    if (c.edi == 0x70B89A4u) goto loc_001DA2A6;  // 001DA0E6 jz 0x001DA2A6
    if (c.edi == 0x738B1A5u) goto loc_001DA249;  // 001DA0F2 jz 0x001DA249
    if (c.edi != 0xC1165808u) goto loc_001D9B51;  // 001DA0FE jnz 0x001D9B51
    Push(c, c.ecx);  // 001DA104 push ecx
    c.eax = c.esp;  // 001DA105 mov eax, esp
    c.ecx = c.esp + 0x30u;  // 001DA107 lea ecx, [esp+0x30]
    W32(c.esp + 0x14u, c.esp);  // 001DA10B mov [esp+0x14], esp
    Push(c, c.ecx);  // 001DA10F push ecx
    W32(c.eax, c.esi);  // 001DA110 mov [eax], esi
    CallAt(c, 0x001A3FB0, 0x001DA117);  // 001DA112 call 0x001A3FB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DA117 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001DA119 add esp, 0x08
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.ecx);  // 001DA11E push ecx
    c.eax = c.esp;  // 001DA11F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA121 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA125 mov [eax], esi
    if (ua != ub) {  // 001DA127 jz 0x001DA181
        CallAt(c, 0x0018FE60, 0x001DA12E);  // 001DA129 call 0x0018FE60
        c.edx = R32(c.eax);  // 001DA12E mov edx, [eax]
        c.ecx = R32(0x8CD7DCu);  // 001DA130 mov ecx, [0x008CD7DC]
        c.esp = c.esp + 0x4u;  // 001DA136 add esp, 0x04
        c.eax = c.edx;  // 001DA139 mov eax, edx
        Push(c, c.eax);  // 001DA13B push eax
        Push(c, 0x3ECCCCCDu);  // 001DA13C push 0x3ECCCCCD
        Push(c, 0x3F800000u);  // 001DA141 push 0x3F800000
        Push(c, c.ecx);  // 001DA146 push ecx
        Push(c, c.ecx);  // 001DA147 push ecx
        c.eax = c.esp;  // 001DA148 mov eax, esp
        W32(c.esp + 0x44u, c.edx);  // 001DA14A mov [esp+0x44], edx
        W32(c.esp + 0x24u, c.esp);  // 001DA14E mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 001DA152 mov [eax], esi
        CallAt(c, 0x001A3F70, 0x001DA159);  // 001DA154 call 0x001A3F70
        c.eax = R32(c.eax);  // 001DA159 mov eax, [eax]
        c.esp = c.esp + 0x4u;  // 001DA15B add esp, 0x04
        Push(c, c.eax);  // 001DA15E push eax
        c.edx = c.esp + 0x24u;  // 001DA15F lea edx, [esp+0x24]
        Push(c, c.edx);  // 001DA163 push edx
        c.eax = c.esp + 0xB4u;  // 001DA164 lea eax, [esp+0xB4]
        Push(c, c.eax);  // 001DA16B push eax
        W32(c.esp + 0x2Cu, 0x6CD13551u);  // 001DA16C mov dword ptr [esp+0x2C], 0x6CD13551
        CallAt(c, 0x00181560, 0x001DA179);  // 001DA174 call 0x00181560
        c.esp = c.esp + 0x1Cu;  // 001DA179 add esp, 0x1C
        goto loc_001DA218;  // 001DA17C jmp 0x001DA218
    }
    CallAt(c, 0x001A42C0, 0x001DA186);  // 001DA181 call 0x001A42C0
    c.eax = R32(c.eax);  // 001DA186 mov eax, [eax]
    Push(c, c.ebx);  // 001DA188 push ebx
    Push(c, 0x3F800000u);  // 001DA189 push 0x3F800000
    Push(c, 0x3ECCCCCDu);  // 001DA18E push 0x3ECCCCCD
    Push(c, 0x3F800000u);  // 001DA193 push 0x3F800000
    Push(c, c.eax);  // 001DA198 push eax
    Push(c, c.esi);  // 001DA199 push esi
    CallAt(c, R32(0x9225D8u), 0x001DA1A0);  // 001DA19A call [0x009225D8]
    c.esp = c.esp + 0x1Cu;  // 001DA1A0 add esp, 0x1C
    Push(c, 0x8CE724u);  // 001DA1A3 push 0x8CE724
    Push(c, 0x8CE730u);  // 001DA1A8 push 0x8CE730
    Push(c, 0x8CE748u);  // 001DA1AD push 0x8CE748
    Push(c, 0x8CE73Cu);  // 001DA1B2 push 0x8CE73C
    Push(c, 0x8CE700u);  // 001DA1B7 push 0x8CE700
    Push(c, 0x8CE70Cu);  // 001DA1BC push 0x8CE70C
    Push(c, c.ecx);  // 001DA1C1 push ecx
    c.eax = c.esp;  // 001DA1C2 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DA1C4 mov [esp+0x2C], esp
    Push(c, 0x19FF70u);  // 001DA1C8 push 0x19FF70
    Push(c, c.ebx);  // 001DA1CD push ebx
    Push(c, c.ebx);  // 001DA1CE push ebx
    Push(c, c.ebx);  // 001DA1CF push ebx
    Push(c, c.ebx);  // 001DA1D0 push ebx
    W32(c.eax, c.esi);  // 001DA1D1 mov [eax], esi
    CallAt(c, 0x001E53E0, 0x001DA1D8);  // 001DA1D3 call 0x001E53E0
    c.esp = c.esp + 0x2Cu;  // 001DA1D8 add esp, 0x2C
    c.eax = c.esp;  // 001DA1DB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA1DD mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA1E1 mov [eax], esi
    CallAt(c, 0x0018FE60, 0x001DA1E8);  // 001DA1E3 call 0x0018FE60
    c.ecx = R32(c.eax);  // 001DA1E8 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001DA1EA mov eax, [0x008CD7DC]
    Push(c, c.ebx);  // 001DA1EF push ebx
    c.edx = c.ecx;  // 001DA1F0 mov edx, ecx
    Push(c, c.edx);  // 001DA1F2 push edx
    Push(c, 0x3E4CCCCDu);  // 001DA1F3 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 001DA1F8 push 0x3F800000
    Push(c, c.eax);  // 001DA1FD push eax
    W32(c.esp + 0x4Cu, c.ecx);  // 001DA1FE mov [esp+0x4C], ecx
    c.ecx = R32(0x8CE6B8u);  // 001DA202 mov ecx, [0x008CE6B8]
    Push(c, c.ecx);  // 001DA208 push ecx
    Push(c, 0x6CD13551u);  // 001DA209 push 0x6CD13551
    Push(c, c.esi);  // 001DA20E push esi
    CallAt(c, R32(0x9225E4u), 0x001DA215);  // 001DA20F call [0x009225E4]
    c.esp = c.esp + 0x24u;  // 001DA215 add esp, 0x24
loc_001DA218:
    c.edx = R32(c.esp + 0x14u);  // 001DA218 mov edx, [esp+0x14]
    Push(c, c.edx);  // 001DA21C push edx
loc_001DA21D:
    Push(c, c.ecx);  // 001DA21D push ecx
    c.eax = c.esp;  // 001DA21E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001DA220 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 001DA224 mov [eax], esi
    CallAt(c, 0x001BA4E0, 0x001DA22B);  // 001DA226 call 0x001BA4E0
    Push(c, 0x3E4CCCCDu);  // 001DA22B push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001DA235);  // 001DA230 call 0x0011E4F0
    Push(c, 0x6D4893A9u);  // 001DA235 push 0x6D4893A9
    Push(c, c.esi);  // 001DA23A push esi
    CallAt(c, R32(0x9221A4u), 0x001DA241);  // 001DA23B call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 001DA241 add esp, 0x14
    goto loc_001D9B51;  // 001DA244 jmp 0x001D9B51
loc_001DA249:
    c.eax = R32(0x8CD7DCu);  // 001DA249 mov eax, [0x008CD7DC]
    c.ecx = R32(0x8CF0FCu);  // 001DA24E mov ecx, [0x008CF0FC]
    Push(c, c.ebx);  // 001DA254 push ebx
    Push(c, 0x3F800000u);  // 001DA255 push 0x3F800000
    Push(c, 0x3E99999Au);  // 001DA25A push 0x3E99999A
    Push(c, 0x3F800000u);  // 001DA25F push 0x3F800000
    Push(c, c.eax);  // 001DA264 push eax
    Push(c, c.ecx);  // 001DA265 push ecx
    Push(c, 0x6CD13551u);  // 001DA266 push 0x6CD13551
    Push(c, c.esi);  // 001DA26B push esi
    CallAt(c, R32(0x9225E4u), 0x001DA272);  // 001DA26C call [0x009225E4]
    c.edx = R32(c.esp + 0x34u);  // 001DA272 mov edx, [esp+0x34]
    c.esp = c.esp + 0x20u;  // 001DA276 add esp, 0x20
    Push(c, c.edx);  // 001DA279 push edx
    Push(c, c.ecx);  // 001DA27A push ecx
    c.eax = c.esp;  // 001DA27B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001DA27D mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 001DA281 mov [eax], esi
    CallAt(c, 0x001BA4E0, 0x001DA288);  // 001DA283 call 0x001BA4E0
    Push(c, 0x3E800000u);  // 001DA288 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x001DA292);  // 001DA28D call 0x0011E4F0
    Push(c, 0x6D4893A9u);  // 001DA292 push 0x6D4893A9
    Push(c, c.esi);  // 001DA297 push esi
    CallAt(c, R32(0x9221A4u), 0x001DA29E);  // 001DA298 call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 001DA29E add esp, 0x14
    goto loc_001D9B51;  // 001DA2A1 jmp 0x001D9B51
loc_001DA2A6:
    Push(c, c.ecx);  // 001DA2A6 push ecx
    c.eax = c.esp;  // 001DA2A7 mov eax, esp
    W32(c.eax, c.esi);  // 001DA2A9 mov [eax], esi
    c.eax = c.esp + 0x2Au;  // 001DA2AB lea eax, [esp+0x2A]
    W32(c.esp + 0x14u, c.esp);  // 001DA2AF mov [esp+0x14], esp
    Push(c, c.eax);  // 001DA2B3 push eax
    CallAt(c, 0x001A1510, 0x001DA2B9);  // 001DA2B4 call 0x001A1510
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DA2B9 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001DA2BB add esp, 0x08
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, 0x3F19999Au);  // 001DA2C0 push 0x3F19999A
    if (ua == ub) goto loc_001DA77A;  // 001DA2C5 jz 0x001DA77A
    c.ecx = R32(0x8CDA7Cu);  // 001DA2CB mov ecx, [0x008CDA7C]
    Push(c, c.ecx);  // 001DA2D1 push ecx
    Push(c, c.esi);  // 001DA2D2 push esi
    CallAt(c, R32(0x9225D4u), 0x001DA2D9);  // 001DA2D3 call [0x009225D4]
    c.edi = R32(c.esp + 0x34u);  // 001DA2D9 mov edi, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 001DA2DD add esp, 0x0C
    Push(c, c.edi);  // 001DA2E0 push edi
    Push(c, c.ecx);  // 001DA2E1 push ecx
    c.eax = c.esp;  // 001DA2E2 mov eax, esp
    c.edx = c.esp + 0x35u;  // 001DA2E4 lea edx, [esp+0x35]
    W32(c.esp + 0x18u, c.esp);  // 001DA2E8 mov [esp+0x18], esp
    Push(c, c.edx);  // 001DA2EC push edx
    W32(c.eax, c.esi);  // 001DA2ED mov [eax], esi
    CallAt(c, 0x001ABB70, 0x001DA2F4);  // 001DA2EF call 0x001ABB70
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DA2F4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 001DA2F6 add esp, 0x0C
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.ecx);  // 001DA2FB push ecx
    c.eax = c.esp;  // 001DA2FC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA2FE mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA302 mov [eax], esi
    if (ua != ub) {  // 001DA304 jz 0x001DA32E
        CallAt(c, 0x0018FE60, 0x001DA30B);  // 001DA306 call 0x0018FE60
        c.eax = R32(c.eax);  // 001DA30B mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001DA30D mov edx, [0x008CD7DC]
        Push(c, c.ebx);  // 001DA313 push ebx
        c.ecx = c.eax;  // 001DA314 mov ecx, eax
        Push(c, c.ecx);  // 001DA316 push ecx
        Push(c, 0x3F000000u);  // 001DA317 push 0x3F000000
        Push(c, 0x3DCCCCCDu);  // 001DA31C push 0x3DCCCCCD
        W32(c.esp + 0x4Cu, c.eax);  // 001DA321 mov [esp+0x4C], eax
        c.eax = R32(0x8CDA7Cu);  // 001DA325 mov eax, [0x008CDA7C]
        Push(c, c.edx);  // 001DA32A push edx
        Push(c, c.eax);  // 001DA32B push eax
        goto loc_001DA354;  // 001DA32C jmp 0x001DA354
    }
    CallAt(c, 0x0018FE60, 0x001DA333);  // 001DA32E call 0x0018FE60
    c.ecx = R32(c.eax);  // 001DA333 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001DA335 mov eax, [0x008CD7DC]
    Push(c, c.ebx);  // 001DA33A push ebx
    c.edx = c.ecx;  // 001DA33B mov edx, ecx
    Push(c, c.edx);  // 001DA33D push edx
    Push(c, 0x3F000000u);  // 001DA33E push 0x3F000000
    Push(c, 0x3F800000u);  // 001DA343 push 0x3F800000
    W32(c.esp + 0x54u, c.ecx);  // 001DA348 mov [esp+0x54], ecx
    c.ecx = R32(0x8CDA7Cu);  // 001DA34C mov ecx, [0x008CDA7C]
    Push(c, c.eax);  // 001DA352 push eax
    Push(c, c.ecx);  // 001DA353 push ecx
loc_001DA354:
    Push(c, c.esi);  // 001DA354 push esi
    CallAt(c, R32(0x9225C8u), 0x001DA35B);  // 001DA355 call [0x009225C8]
    c.esp = c.esp + 0x20u;  // 001DA35B add esp, 0x20
    Push(c, c.ecx);  // 001DA35E push ecx
    c.eax = c.esp;  // 001DA35F mov eax, esp
    c.edx = c.esp + 0x33u;  // 001DA361 lea edx, [esp+0x33]
    W32(c.esp + 0x14u, c.esp);  // 001DA365 mov [esp+0x14], esp
    Push(c, c.edx);  // 001DA369 push edx
    W32(c.eax, c.esi);  // 001DA36A mov [eax], esi
    CallAt(c, 0x001A4440, 0x001DA371);  // 001DA36C call 0x001A4440
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DA371 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001DA373 add esp, 0x08
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.ecx);  // 001DA378 push ecx
    c.eax = c.esp;  // 001DA379 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA37B mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA37F mov [eax], esi
    if (ua != ub) {  // 001DA381 jz 0x001DA3AF
        CallAt(c, 0x001A4400, 0x001DA388);  // 001DA383 call 0x001A4400
        c.eax = R32(c.eax);  // 001DA388 mov eax, [eax]
        Push(c, c.ebx);  // 001DA38A push ebx
        Push(c, 0x3F800000u);  // 001DA38B push 0x3F800000
        Push(c, 0x3F000000u);  // 001DA390 push 0x3F000000
        Push(c, 0x3F800000u);  // 001DA395 push 0x3F800000
        Push(c, c.eax);  // 001DA39A push eax
        Push(c, 0x6CD13551u);  // 001DA39B push 0x6CD13551
        Push(c, c.esi);  // 001DA3A0 push esi
        CallAt(c, R32(0x9225E0u), 0x001DA3A7);  // 001DA3A1 call [0x009225E0]
        c.esp = c.esp + 0x20u;  // 001DA3A7 add esp, 0x20
        goto loc_001DA6F9;  // 001DA3AA jmp 0x001DA6F9
    }
    CallAt(c, 0x00197F50, 0x001DA3B4);  // 001DA3AF call 0x00197F50
    c.esp = c.esp + 0x4u;  // 001DA3B4 add esp, 0x04
    c.edi = c.eax;  // 001DA3B7 mov edi, eax
    CallAt(c, R32(0x9223C4u), 0x001DA3BF);  // 001DA3B9 call [0x009223C4]
    c.edi = R32(c.edi);  // 001DA3BF mov edi, [edi]
    c.ecx = 0u;  // 001DA3C1 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 001DA3C5 setl cl
    c.eax = c.ecx;  // 001DA3C8 mov eax, ecx
    Push(c, c.ecx);  // 001DA3CA push ecx
    ua = c.eax; ub = c.ebx;
    c.eax = c.esp;  // 001DA3CD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA3CF mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA3D3 mov [eax], esi
    if (ua != ub) {  // 001DA3D5 jz 0x001DA46E
        CallAt(c, 0x00195FC0, 0x001DA3E0);  // 001DA3DB call 0x00195FC0
        c.ecx = R32(c.eax);  // 001DA3E0 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001DA3E2 add esp, 0x04
        if (c.ecx == 0x3798B4u) {  // 001DA3EB jnz 0x001DA415
            c.edx = R32(0x8CF744u);  // 001DA3ED mov edx, [0x008CF744]
            Push(c, 0x3F800000u);  // 001DA3F3 push 0x3F800000
            Push(c, 0x3E99999Au);  // 001DA3F8 push 0x3E99999A
            Push(c, 0x3F800000u);  // 001DA3FD push 0x3F800000
            Push(c, c.edx);  // 001DA402 push edx
            c.eax = c.esp + 0x20u;  // 001DA403 lea eax, [esp+0x20]
            Push(c, c.eax);  // 001DA407 push eax
            c.ecx = c.esp + 0xB0u;  // 001DA408 lea ecx, [esp+0xB0]
            Push(c, c.ecx);  // 001DA40F push ecx
            goto loc_001DA6AD;  // 001DA410 jmp 0x001DA6AD
        }
        Push(c, c.ecx);  // 001DA415 push ecx
        c.eax = c.esp;  // 001DA416 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001DA418 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 001DA41C mov [eax], esi
        CallAt(c, 0x00195FC0, 0x001DA423);  // 001DA41E call 0x00195FC0
        c.ecx = R32(c.eax);  // 001DA423 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001DA425 add esp, 0x04
        Push(c, 0x3F800000u);  // 001DA428 push 0x3F800000
        Push(c, 0x3E99999Au);  // 001DA42D push 0x3E99999A
        ua = c.ecx; ub = 0x7151174u;
        c.eax = c.esp + 0x18u;  // 001DA438 lea eax, [esp+0x18]
        W32(c.esp + 0x18u, 0x6CD13551u);  // 001DA43C mov dword ptr [esp+0x18], 0x6CD13551
        Push(c, 0x3F800000u);  // 001DA444 push 0x3F800000
        c.ecx = c.esp + 0xA8u;  // 001DA449 lea ecx, [esp+0xA8]
        if (ua == ub) {  // 001DA450 jnz 0x001DA460
            c.edx = R32(0x8CF750u);  // 001DA452 mov edx, [0x008CF750]
            Push(c, c.edx);  // 001DA458 push edx
            Push(c, c.eax);  // 001DA459 push eax
            Push(c, c.ecx);  // 001DA45A push ecx
            goto loc_001DA6B5;  // 001DA45B jmp 0x001DA6B5
        }
        c.edx = R32(0x8CF75Cu);  // 001DA460 mov edx, [0x008CF75C]
        Push(c, c.edx);  // 001DA466 push edx
        Push(c, c.eax);  // 001DA467 push eax
        Push(c, c.ecx);  // 001DA468 push ecx
        goto loc_001DA6B5;  // 001DA469 jmp 0x001DA6B5
    }
    CallAt(c, 0x0018E820, 0x001DA473);  // 001DA46E call 0x0018E820
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001DA473 cvtsi2ss xmm0, [eax]
    c.esp = c.esp + 0x4u;  // 001DA477 add esp, 0x04
    if (c.xmm[0].f[0] > F(0x83EB24u)) {  // 001DA481 jbe 0x001DA48A
        c.eax = 0x1u;  // 001DA483 mov eax, 0x01
        goto loc_001DA48C;  // 001DA488 jmp 0x001DA48C
    }
    c.eax = 0u;  // 001DA48A xor eax, eax
loc_001DA48C:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DA48C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DA497 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DA67D;  // 001DA49B jnp 0x001DA67D
    Push(c, c.ecx);  // 001DA4A1 push ecx
    c.eax = c.esp;  // 001DA4A2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA4A4 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA4A8 mov [eax], esi
    CallAt(c, 0x00192F60, 0x001DA4AF);  // 001DA4AA call 0x00192F60
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001DA4AF cvtsi2ss xmm0, [eax]
    c.esp = c.esp + 0x4u;  // 001DA4B3 add esp, 0x04
    if (c.xmm[0].f[0] > F(0x83EB24u)) {  // 001DA4BD jbe 0x001DA4C6
        c.eax = 0x1u;  // 001DA4BF mov eax, 0x01
        goto loc_001DA4C8;  // 001DA4C4 jmp 0x001DA4C8
    }
    c.eax = 0u;  // 001DA4C6 xor eax, eax
loc_001DA4C8:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DA4C8 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DA4D3 lahf
    Push(c, c.ecx);  // 001DA4D4 push ecx
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x14u, c.esp);  // 001DA4D8 mov [esp+0x14], esp
    c.eax = c.esp;  // 001DA4DC mov eax, esp
    if (EvenParity(ua & ub)) goto loc_001DA51A;  // 001DA4DE jp 0x001DA51A
    W32(c.eax, c.esi);  // 001DA4E0 mov [eax], esi
    CallAt(c, 0x00192F60, 0x001DA4E7);  // 001DA4E2 call 0x00192F60
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001DA4E7 cvtsi2ss xmm0, [eax]
    LoadSS(c, 1, R32(0x83EB28u));  // 001DA4EB movss xmm1, dword ptr [0x0083EB28]
    c.esp = c.esp + 0x4u;  // 001DA4F3 add esp, 0x04
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001DA4F9 jbe 0x001DA502
        c.eax = 0x1u;  // 001DA4FB mov eax, 0x01
        goto loc_001DA504;  // 001DA500 jmp 0x001DA504
    }
    c.eax = 0u;  // 001DA502 xor eax, eax
loc_001DA504:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DA504 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DA50F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DA57E;  // 001DA513 jp 0x001DA57E
    goto loc_001DA5E6;  // 001DA515 jmp 0x001DA5E6
loc_001DA51A:
    LoadSS(c, 0, R32(0x83EDC8u));  // 001DA51A movss xmm0, dword ptr [0x0083EDC8]
    W32(c.eax, c.xmm[0].u[0]);  // 001DA522 movss [eax], xmm0
    c.edx = R32(0x8CF768u);  // 001DA526 mov edx, [0x008CF768]
    Push(c, c.edx);  // 001DA52C push edx
    Push(c, c.ecx);  // 001DA52D push ecx
    c.eax = c.esp;  // 001DA52E mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA530 movss [eax], xmm0
    c.eax = R32(0x8CF75Cu);  // 001DA534 mov eax, [0x008CF75C]
    LoadSS(c, 0, R32(0x83EBF8u));  // 001DA539 movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x1Cu, c.esp);  // 001DA541 mov [esp+0x1C], esp
    Push(c, c.eax);  // 001DA545 push eax
    Push(c, c.ecx);  // 001DA546 push ecx
    c.eax = c.esp;  // 001DA547 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA549 movss [eax], xmm0
    c.ecx = R32(0x8CF744u);  // 001DA54D mov ecx, [0x008CF744]
    LoadSS(c, 0, R32(0x83EBC0u));  // 001DA553 movss xmm0, dword ptr [0x0083EBC0]
    W32(c.esp + 0x24u, c.esp);  // 001DA55B mov [esp+0x24], esp
    Push(c, c.ecx);  // 001DA55F push ecx
    Push(c, c.ecx);  // 001DA560 push ecx
    c.eax = c.esp;  // 001DA561 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DA563 mov [esp+0x2C], esp
    c.edx = c.esp + 0x90u;  // 001DA567 lea edx, [esp+0x90]
    Push(c, c.ebp);  // 001DA56E push ebp
    Push(c, c.edx);  // 001DA56F push edx
    W32(c.eax, c.xmm[0].u[0]);  // 001DA570 movss [eax], xmm0
    CallAt(c, 0x001BA0D0, 0x001DA579);  // 001DA574 call 0x001BA0D0
    c.ebp = R32(c.eax);  // 001DA579 mov ebp, [eax]
    c.esp = c.esp + 0x24u;  // 001DA57B add esp, 0x24
loc_001DA57E:
    LoadSS(c, 0, R32(0x83EDC8u));  // 001DA57E movss xmm0, dword ptr [0x0083EDC8]
    Push(c, c.ecx);  // 001DA586 push ecx
    c.eax = c.esp;  // 001DA587 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA589 movss [eax], xmm0
    c.eax = R32(0x8CF768u);  // 001DA58D mov eax, [0x008CF768]
    W32(c.esp + 0x14u, c.esp);  // 001DA592 mov [esp+0x14], esp
    Push(c, c.eax);  // 001DA596 push eax
    Push(c, c.ecx);  // 001DA597 push ecx
    c.eax = c.esp;  // 001DA598 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA59A movss [eax], xmm0
    c.ecx = R32(0x8CF75Cu);  // 001DA59E mov ecx, [0x008CF75C]
    LoadSS(c, 0, R32(0x83EBF8u));  // 001DA5A4 movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x1Cu, c.esp);  // 001DA5AC mov [esp+0x1C], esp
    Push(c, c.ecx);  // 001DA5B0 push ecx
    Push(c, c.ecx);  // 001DA5B1 push ecx
    c.eax = c.esp;  // 001DA5B2 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA5B4 movss [eax], xmm0
    c.edx = R32(0x8CF750u);  // 001DA5B8 mov edx, [0x008CF750]
    LoadSS(c, 0, R32(0x83EBC0u));  // 001DA5BE movss xmm0, dword ptr [0x0083EBC0]
    W32(c.esp + 0x24u, c.esp);  // 001DA5C6 mov [esp+0x24], esp
    Push(c, c.edx);  // 001DA5CA push edx
    Push(c, c.ecx);  // 001DA5CB push ecx
    c.eax = c.esp;  // 001DA5CC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DA5CE mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA5D2 movss [eax], xmm0
    c.eax = c.esp + 0x7Cu;  // 001DA5D6 lea eax, [esp+0x7C]
    Push(c, c.ebp);  // 001DA5DA push ebp
    Push(c, c.eax);  // 001DA5DB push eax
    CallAt(c, 0x001BA0D0, 0x001DA5E1);  // 001DA5DC call 0x001BA0D0
    c.ebp = R32(c.eax);  // 001DA5E1 mov ebp, [eax]
    c.esp = c.esp + 0x24u;  // 001DA5E3 add esp, 0x24
loc_001DA5E6:
    LoadSS(c, 0, R32(0x83F0D4u));  // 001DA5E6 movss xmm0, dword ptr [0x0083F0D4]
    Push(c, c.ecx);  // 001DA5EE push ecx
    c.eax = c.esp;  // 001DA5EF mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA5F1 movss [eax], xmm0
    c.ecx = R32(0x8CF768u);  // 001DA5F5 mov ecx, [0x008CF768]
    W32(c.esp + 0x14u, c.esp);  // 001DA5FB mov [esp+0x14], esp
    Push(c, c.ecx);  // 001DA5FF push ecx
    Push(c, c.ecx);  // 001DA600 push ecx
    c.eax = c.esp;  // 001DA601 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA603 movss [eax], xmm0
    c.edx = R32(0x8CF75Cu);  // 001DA607 mov edx, [0x008CF75C]
    LoadSS(c, 0, R32(0x83ED7Cu));  // 001DA60D movss xmm0, dword ptr [0x0083ED7C]
    W32(c.esp + 0x1Cu, c.esp);  // 001DA615 mov [esp+0x1C], esp
    Push(c, c.edx);  // 001DA619 push edx
    Push(c, c.ecx);  // 001DA61A push ecx
    c.eax = c.esp;  // 001DA61B mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA61D movss [eax], xmm0
    c.eax = R32(0x8CF744u);  // 001DA621 mov eax, [0x008CF744]
    LoadSS(c, 0, R32(0x83EBC0u));  // 001DA626 movss xmm0, dword ptr [0x0083EBC0]
    W32(c.esp + 0x24u, c.esp);  // 001DA62E mov [esp+0x24], esp
    Push(c, c.eax);  // 001DA632 push eax
    Push(c, c.ecx);  // 001DA633 push ecx
    c.eax = c.esp;  // 001DA634 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DA636 mov [esp+0x2C], esp
    c.ecx = c.esp + 0x84u;  // 001DA63A lea ecx, [esp+0x84]
    Push(c, c.ebp);  // 001DA641 push ebp
    Push(c, c.ecx);  // 001DA642 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001DA643 movss [eax], xmm0
    CallAt(c, 0x001BA0D0, 0x001DA64C);  // 001DA647 call 0x001BA0D0
    c.eax = R32(c.eax);  // 001DA64C mov eax, [eax]
    Push(c, 0x3F800000u);  // 001DA64E push 0x3F800000
    Push(c, 0x3E99999Au);  // 001DA653 push 0x3E99999A
    Push(c, 0x3F800000u);  // 001DA658 push 0x3F800000
    Push(c, c.eax);  // 001DA65D push eax
    c.edx = c.esp + 0x44u;  // 001DA65E lea edx, [esp+0x44]
    Push(c, c.edx);  // 001DA662 push edx
    c.eax = c.esp + 0xD4u;  // 001DA663 lea eax, [esp+0xD4]
    Push(c, c.eax);  // 001DA66A push eax
    W32(c.esp + 0x4Cu, 0x6CD13551u);  // 001DA66B mov dword ptr [esp+0x4C], 0x6CD13551
    CallAt(c, 0x00181530, 0x001DA678);  // 001DA673 call 0x00181530
    c.esp = c.esp + 0x3Cu;  // 001DA678 add esp, 0x3C
    goto loc_001DA6BD;  // 001DA67B jmp 0x001DA6BD
loc_001DA67D:
    Push(c, 0x3F800000u);  // 001DA67D push 0x3F800000
    Push(c, 0x3E99999Au);  // 001DA682 push 0x3E99999A
    Push(c, 0x3F800000u);  // 001DA687 push 0x3F800000
    Push(c, c.ecx);  // 001DA68C push ecx
    c.eax = c.esp;  // 001DA68D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DA68F mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DA693 mov [eax], esi
    CallAt(c, 0x001A3E30, 0x001DA69A);  // 001DA695 call 0x001A3E30
    c.eax = R32(c.eax);  // 001DA69A mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 001DA69C add esp, 0x04
    Push(c, c.eax);  // 001DA69F push eax
    c.ecx = c.esp + 0x20u;  // 001DA6A0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 001DA6A4 push ecx
    c.edx = c.esp + 0xB0u;  // 001DA6A5 lea edx, [esp+0xB0]
    Push(c, c.edx);  // 001DA6AC push edx
loc_001DA6AD:
    W32(c.esp + 0x28u, 0x6CD13551u);  // 001DA6AD mov dword ptr [esp+0x28], 0x6CD13551
loc_001DA6B5:
    CallAt(c, 0x00181530, 0x001DA6BA);  // 001DA6B5 call 0x00181530
    c.esp = c.esp + 0x18u;  // 001DA6BA add esp, 0x18
loc_001DA6BD:
    Push(c, 0x8CDAACu);  // 001DA6BD push 0x8CDAAC
    Push(c, 0x8CDAB8u);  // 001DA6C2 push 0x8CDAB8
    Push(c, 0x8CDAD0u);  // 001DA6C7 push 0x8CDAD0
    Push(c, 0x8CDAC4u);  // 001DA6CC push 0x8CDAC4
    Push(c, 0x8CDA88u);  // 001DA6D1 push 0x8CDA88
    Push(c, 0x8CDA94u);  // 001DA6D6 push 0x8CDA94
    Push(c, c.ecx);  // 001DA6DB push ecx
    c.eax = c.esp;  // 001DA6DC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DA6DE mov [esp+0x2C], esp
    Push(c, 0x19FF70u);  // 001DA6E2 push 0x19FF70
    Push(c, c.ebx);  // 001DA6E7 push ebx
    Push(c, c.ebx);  // 001DA6E8 push ebx
    Push(c, c.ebx);  // 001DA6E9 push ebx
    Push(c, c.ebx);  // 001DA6EA push ebx
    W32(c.eax, c.esi);  // 001DA6EB mov [eax], esi
    CallAt(c, 0x001E53E0, 0x001DA6F2);  // 001DA6ED call 0x001E53E0
    c.edi = R32(c.esp + 0x58u);  // 001DA6F2 mov edi, [esp+0x58]
    c.esp = c.esp + 0x30u;  // 001DA6F6 add esp, 0x30
loc_001DA6F9:
    c.eax = R32(c.esp + 0x14u);  // 001DA6F9 mov eax, [esp+0x14]
    Push(c, c.eax);  // 001DA6FD push eax
    Push(c, c.ecx);  // 001DA6FE push ecx
    c.eax = c.esp;  // 001DA6FF mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001DA701 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 001DA705 mov [eax], esi
    CallAt(c, 0x001BA4E0, 0x001DA70C);  // 001DA707 call 0x001BA4E0
    c.esp = c.esp + 0x8u;  // 001DA70C add esp, 0x08
    Push(c, c.edi);  // 001DA70F push edi
    Push(c, c.ecx);  // 001DA710 push ecx
    c.eax = c.esp;  // 001DA711 mov eax, esp
    c.ecx = c.esp + 0x2Du;  // 001DA713 lea ecx, [esp+0x2D]
    W32(c.esp + 0x18u, c.esp);  // 001DA717 mov [esp+0x18], esp
    Push(c, c.ecx);  // 001DA71B push ecx
    W32(c.eax, c.esi);  // 001DA71C mov [eax], esi
    CallAt(c, 0x001ABB70, 0x001DA723);  // 001DA71E call 0x001ABB70
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DA723 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 001DA725 add esp, 0x0C
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 001DA72A jz 0x001DA759
        c.edx = R32(0x922EA8u);  // 001DA72C mov edx, [0x00922EA8]
        Push(c, c.edx);  // 001DA732 push edx
        Push(c, c.edi);  // 001DA733 push edi
        Push(c, c.ecx);  // 001DA734 push ecx
        c.eax = c.esp;  // 001DA735 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 001DA737 mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 001DA73B mov [eax], esi
        CallAt(c, 0x001C99F0, 0x001DA742);  // 001DA73D call 0x001C99F0
        c.esp = c.esp + 0xCu;  // 001DA742 add esp, 0x0C
        Push(c, 0x6D4893A9u);  // 001DA745 push 0x6D4893A9
        Push(c, c.esi);  // 001DA74A push esi
        CallAt(c, R32(0x9221A4u), 0x001DA751);  // 001DA74B call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 001DA751 add esp, 0x08
        goto loc_001D9B51;  // 001DA754 jmp 0x001D9B51
    }
    Push(c, 0x3E4CCCCDu);  // 001DA759 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001DA763);  // 001DA75E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001DA763 add esp, 0x04
    Push(c, 0x6D4893A9u);  // 001DA766 push 0x6D4893A9
    Push(c, c.esi);  // 001DA76B push esi
    CallAt(c, R32(0x9221A4u), 0x001DA772);  // 001DA76C call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001DA772 add esp, 0x08
    goto loc_001D9B51;  // 001DA775 jmp 0x001D9B51
loc_001DA77A:
    c.eax = R32(0x8CDA7Cu);  // 001DA77A mov eax, [0x008CDA7C]
    Push(c, c.eax);  // 001DA77F push eax
    Push(c, c.esi);  // 001DA780 push esi
    CallAt(c, R32(0x9225D4u), 0x001DA787);  // 001DA781 call [0x009225D4]
    c.esp = c.esp + 0x8u;  // 001DA787 add esp, 0x08
    c.eax = c.esp;  // 001DA78A mov eax, esp
    c.ecx = c.esp + 0x32u;  // 001DA78C lea ecx, [esp+0x32]
    W32(c.esp + 0x14u, c.esp);  // 001DA790 mov [esp+0x14], esp
    Push(c, c.ecx);  // 001DA794 push ecx
    W32(c.eax, c.esi);  // 001DA795 mov [eax], esi
    CallAt(c, 0x001A4050, 0x001DA79C);  // 001DA797 call 0x001A4050
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DA79C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001DA79E add esp, 0x08
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.ecx);  // 001DA7A3 push ecx
    c.eax = c.esp;  // 001DA7A4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA7A6 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA7AA mov [eax], esi
    if (ua != ub) {  // 001DA7AC jz 0x001DA7D2
        CallAt(c, 0x001A4010, 0x001DA7B3);  // 001DA7AE call 0x001A4010
        c.edx = R32(0x8CD7DCu);  // 001DA7B3 mov edx, [0x008CD7DC]
        c.eax = R32(c.eax);  // 001DA7B9 mov eax, [eax]
        Push(c, c.ebx);  // 001DA7BB push ebx
        Push(c, 0x3F800000u);  // 001DA7BC push 0x3F800000
        Push(c, 0x3E99999Au);  // 001DA7C1 push 0x3E99999A
        Push(c, 0x3F800000u);  // 001DA7C6 push 0x3F800000
        Push(c, c.edx);  // 001DA7CB push edx
        Push(c, c.eax);  // 001DA7CC push eax
        goto loc_001DAB42;  // 001DA7CD jmp 0x001DAB42
    }
    CallAt(c, 0x00197F50, 0x001DA7D7);  // 001DA7D2 call 0x00197F50
    c.esp = c.esp + 0x4u;  // 001DA7D7 add esp, 0x04
    c.edi = c.eax;  // 001DA7DA mov edi, eax
    CallAt(c, R32(0x9223C4u), 0x001DA7E2);  // 001DA7DC call [0x009223C4]
    c.edi = R32(c.edi);  // 001DA7E2 mov edi, [edi]
    c.ecx = 0u;  // 001DA7E4 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 001DA7E8 setl cl
    c.eax = c.ecx;  // 001DA7EB mov eax, ecx
    Push(c, c.ecx);  // 001DA7ED push ecx
    ua = c.eax; ub = c.ebx;
    c.eax = c.esp;  // 001DA7F0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA7F2 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA7F6 mov [eax], esi
    if (ua != ub) {  // 001DA7F8 jz 0x001DA8A8
        CallAt(c, 0x00195FC0, 0x001DA803);  // 001DA7FE call 0x00195FC0
        c.ecx = R32(c.eax);  // 001DA803 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001DA805 add esp, 0x04
        if (c.ecx == 0x3798B4u) {  // 001DA80E jnz 0x001DA845
            c.edx = R32(0x8CF744u);  // 001DA810 mov edx, [0x008CF744]
            Push(c, 0x3F800000u);  // 001DA816 push 0x3F800000
            Push(c, 0x3E99999Au);  // 001DA81B push 0x3E99999A
            Push(c, 0x3F800000u);  // 001DA820 push 0x3F800000
            Push(c, c.edx);  // 001DA825 push edx
            c.eax = c.esp + 0x20u;  // 001DA826 lea eax, [esp+0x20]
            Push(c, c.eax);  // 001DA82A push eax
            c.ecx = c.esp + 0xB0u;  // 001DA82B lea ecx, [esp+0xB0]
            Push(c, c.ecx);  // 001DA832 push ecx
            W32(c.esp + 0x28u, 0x6CD13551u);  // 001DA833 mov dword ptr [esp+0x28], 0x6CD13551
            CallAt(c, 0x00181530, 0x001DA840);  // 001DA83B call 0x00181530
            goto loc_001DAAD8;  // 001DA840 jmp 0x001DAAD8
        }
        Push(c, c.ecx);  // 001DA845 push ecx
        c.eax = c.esp;  // 001DA846 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001DA848 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 001DA84C mov [eax], esi
        CallAt(c, 0x00195FC0, 0x001DA853);  // 001DA84E call 0x00195FC0
        c.ecx = R32(c.eax);  // 001DA853 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001DA855 add esp, 0x04
        Push(c, 0x3F800000u);  // 001DA858 push 0x3F800000
        Push(c, 0x3E99999Au);  // 001DA85D push 0x3E99999A
        ua = c.ecx; ub = 0x7151174u;
        c.eax = c.esp + 0x18u;  // 001DA868 lea eax, [esp+0x18]
        W32(c.esp + 0x18u, 0x6CD13551u);  // 001DA86C mov dword ptr [esp+0x18], 0x6CD13551
        Push(c, 0x3F800000u);  // 001DA874 push 0x3F800000
        c.ecx = c.esp + 0xA8u;  // 001DA879 lea ecx, [esp+0xA8]
        if (ua == ub) {  // 001DA880 jnz 0x001DA895
            c.edx = R32(0x8CF750u);  // 001DA882 mov edx, [0x008CF750]
            Push(c, c.edx);  // 001DA888 push edx
            Push(c, c.eax);  // 001DA889 push eax
            Push(c, c.ecx);  // 001DA88A push ecx
            CallAt(c, 0x00181530, 0x001DA890);  // 001DA88B call 0x00181530
            goto loc_001DAAD8;  // 001DA890 jmp 0x001DAAD8
        }
        c.edx = R32(0x8CF75Cu);  // 001DA895 mov edx, [0x008CF75C]
        Push(c, c.edx);  // 001DA89B push edx
        Push(c, c.eax);  // 001DA89C push eax
        Push(c, c.ecx);  // 001DA89D push ecx
        CallAt(c, 0x00181530, 0x001DA8A3);  // 001DA89E call 0x00181530
        goto loc_001DAAD8;  // 001DA8A3 jmp 0x001DAAD8
    }
    CallAt(c, 0x0018E820, 0x001DA8AD);  // 001DA8A8 call 0x0018E820
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001DA8AD cvtsi2ss xmm0, [eax]
    c.esp = c.esp + 0x4u;  // 001DA8B1 add esp, 0x04
    if (c.xmm[0].f[0] > F(0x83EB24u)) {  // 001DA8BB jbe 0x001DA8C4
        c.eax = 0x1u;  // 001DA8BD mov eax, 0x01
        goto loc_001DA8C6;  // 001DA8C2 jmp 0x001DA8C6
    }
    c.eax = 0u;  // 001DA8C4 xor eax, eax
loc_001DA8C6:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DA8C6 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DA8D1 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DAABA;  // 001DA8D5 jnp 0x001DAABA
    Push(c, c.ecx);  // 001DA8DB push ecx
    c.eax = c.esp;  // 001DA8DC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA8DE mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA8E2 mov [eax], esi
    CallAt(c, 0x00192F60, 0x001DA8E9);  // 001DA8E4 call 0x00192F60
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001DA8E9 cvtsi2ss xmm0, [eax]
    c.esp = c.esp + 0x4u;  // 001DA8ED add esp, 0x04
    if (c.xmm[0].f[0] > F(0x83EB24u)) {  // 001DA8F7 jbe 0x001DA900
        c.eax = 0x1u;  // 001DA8F9 mov eax, 0x01
        goto loc_001DA902;  // 001DA8FE jmp 0x001DA902
    }
    c.eax = 0u;  // 001DA900 xor eax, eax
loc_001DA902:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DA902 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DA90D lahf
    Push(c, c.ecx);  // 001DA90E push ecx
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x14u, c.esp);  // 001DA912 mov [esp+0x14], esp
    c.eax = c.esp;  // 001DA916 mov eax, esp
    if (EvenParity(ua & ub)) goto loc_001DA954;  // 001DA918 jp 0x001DA954
    W32(c.eax, c.esi);  // 001DA91A mov [eax], esi
    CallAt(c, 0x00192F60, 0x001DA921);  // 001DA91C call 0x00192F60
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001DA921 cvtsi2ss xmm0, [eax]
    LoadSS(c, 1, R32(0x83EB28u));  // 001DA925 movss xmm1, dword ptr [0x0083EB28]
    c.esp = c.esp + 0x4u;  // 001DA92D add esp, 0x04
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001DA933 jbe 0x001DA93C
        c.eax = 0x1u;  // 001DA935 mov eax, 0x01
        goto loc_001DA93E;  // 001DA93A jmp 0x001DA93E
    }
    c.eax = 0u;  // 001DA93C xor eax, eax
loc_001DA93E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DA93E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DA949 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DA9B8;  // 001DA94D jp 0x001DA9B8
    goto loc_001DAA23;  // 001DA94F jmp 0x001DAA23
loc_001DA954:
    LoadSS(c, 0, R32(0x83EDC8u));  // 001DA954 movss xmm0, dword ptr [0x0083EDC8]
    W32(c.eax, c.xmm[0].u[0]);  // 001DA95C movss [eax], xmm0
    c.edx = R32(0x8CF768u);  // 001DA960 mov edx, [0x008CF768]
    Push(c, c.edx);  // 001DA966 push edx
    Push(c, c.ecx);  // 001DA967 push ecx
    c.eax = c.esp;  // 001DA968 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA96A movss [eax], xmm0
    c.eax = R32(0x8CF75Cu);  // 001DA96E mov eax, [0x008CF75C]
    LoadSS(c, 0, R32(0x83EBF8u));  // 001DA973 movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x1Cu, c.esp);  // 001DA97B mov [esp+0x1C], esp
    Push(c, c.eax);  // 001DA97F push eax
    Push(c, c.ecx);  // 001DA980 push ecx
    c.eax = c.esp;  // 001DA981 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA983 movss [eax], xmm0
    c.ecx = R32(0x8CF744u);  // 001DA987 mov ecx, [0x008CF744]
    LoadSS(c, 0, R32(0x83EBC0u));  // 001DA98D movss xmm0, dword ptr [0x0083EBC0]
    W32(c.esp + 0x24u, c.esp);  // 001DA995 mov [esp+0x24], esp
    Push(c, c.ecx);  // 001DA999 push ecx
    Push(c, c.ecx);  // 001DA99A push ecx
    c.eax = c.esp;  // 001DA99B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DA99D mov [esp+0x2C], esp
    c.edx = c.esp + 0x8Cu;  // 001DA9A1 lea edx, [esp+0x8C]
    Push(c, c.ebp);  // 001DA9A8 push ebp
    Push(c, c.edx);  // 001DA9A9 push edx
    W32(c.eax, c.xmm[0].u[0]);  // 001DA9AA movss [eax], xmm0
    CallAt(c, 0x001BA0D0, 0x001DA9B3);  // 001DA9AE call 0x001BA0D0
    c.ebp = R32(c.eax);  // 001DA9B3 mov ebp, [eax]
    c.esp = c.esp + 0x24u;  // 001DA9B5 add esp, 0x24
loc_001DA9B8:
    LoadSS(c, 0, R32(0x83EDC8u));  // 001DA9B8 movss xmm0, dword ptr [0x0083EDC8]
    Push(c, c.ecx);  // 001DA9C0 push ecx
    c.eax = c.esp;  // 001DA9C1 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA9C3 movss [eax], xmm0
    c.eax = R32(0x8CF768u);  // 001DA9C7 mov eax, [0x008CF768]
    W32(c.esp + 0x14u, c.esp);  // 001DA9CC mov [esp+0x14], esp
    Push(c, c.eax);  // 001DA9D0 push eax
    Push(c, c.ecx);  // 001DA9D1 push ecx
    c.eax = c.esp;  // 001DA9D2 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA9D4 movss [eax], xmm0
    c.ecx = R32(0x8CF75Cu);  // 001DA9D8 mov ecx, [0x008CF75C]
    LoadSS(c, 0, R32(0x83EBF8u));  // 001DA9DE movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x1Cu, c.esp);  // 001DA9E6 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 001DA9EA push ecx
    Push(c, c.ecx);  // 001DA9EB push ecx
    c.eax = c.esp;  // 001DA9EC mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA9EE movss [eax], xmm0
    c.edx = R32(0x8CF750u);  // 001DA9F2 mov edx, [0x008CF750]
    LoadSS(c, 0, R32(0x83EBC0u));  // 001DA9F8 movss xmm0, dword ptr [0x0083EBC0]
    W32(c.esp + 0x24u, c.esp);  // 001DAA00 mov [esp+0x24], esp
    Push(c, c.edx);  // 001DAA04 push edx
    Push(c, c.ecx);  // 001DAA05 push ecx
    c.eax = c.esp;  // 001DAA06 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DAA08 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DAA0C movss [eax], xmm0
    c.eax = c.esp + 0x94u;  // 001DAA10 lea eax, [esp+0x94]
    Push(c, c.ebp);  // 001DAA17 push ebp
    Push(c, c.eax);  // 001DAA18 push eax
    CallAt(c, 0x001BA0D0, 0x001DAA1E);  // 001DAA19 call 0x001BA0D0
    c.ebp = R32(c.eax);  // 001DAA1E mov ebp, [eax]
    c.esp = c.esp + 0x24u;  // 001DAA20 add esp, 0x24
loc_001DAA23:
    LoadSS(c, 0, R32(0x83F0D4u));  // 001DAA23 movss xmm0, dword ptr [0x0083F0D4]
    Push(c, c.ecx);  // 001DAA2B push ecx
    c.eax = c.esp;  // 001DAA2C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DAA2E movss [eax], xmm0
    c.ecx = R32(0x8CF768u);  // 001DAA32 mov ecx, [0x008CF768]
    W32(c.esp + 0x14u, c.esp);  // 001DAA38 mov [esp+0x14], esp
    Push(c, c.ecx);  // 001DAA3C push ecx
    Push(c, c.ecx);  // 001DAA3D push ecx
    c.eax = c.esp;  // 001DAA3E mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DAA40 movss [eax], xmm0
    c.edx = R32(0x8CF75Cu);  // 001DAA44 mov edx, [0x008CF75C]
    LoadSS(c, 0, R32(0x83ED7Cu));  // 001DAA4A movss xmm0, dword ptr [0x0083ED7C]
    W32(c.esp + 0x1Cu, c.esp);  // 001DAA52 mov [esp+0x1C], esp
    Push(c, c.edx);  // 001DAA56 push edx
    Push(c, c.ecx);  // 001DAA57 push ecx
    c.eax = c.esp;  // 001DAA58 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DAA5A movss [eax], xmm0
    c.eax = R32(0x8CF744u);  // 001DAA5E mov eax, [0x008CF744]
    LoadSS(c, 0, R32(0x83EBC0u));  // 001DAA63 movss xmm0, dword ptr [0x0083EBC0]
    W32(c.esp + 0x24u, c.esp);  // 001DAA6B mov [esp+0x24], esp
    Push(c, c.eax);  // 001DAA6F push eax
    Push(c, c.ecx);  // 001DAA70 push ecx
    c.eax = c.esp;  // 001DAA71 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DAA73 mov [esp+0x2C], esp
    c.ecx = c.esp + 0x9Cu;  // 001DAA77 lea ecx, [esp+0x9C]
    Push(c, c.ebp);  // 001DAA7E push ebp
    Push(c, c.ecx);  // 001DAA7F push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001DAA80 movss [eax], xmm0
    CallAt(c, 0x001BA0D0, 0x001DAA89);  // 001DAA84 call 0x001BA0D0
    c.eax = R32(c.eax);  // 001DAA89 mov eax, [eax]
    Push(c, 0x3F800000u);  // 001DAA8B push 0x3F800000
    Push(c, 0x3E99999Au);  // 001DAA90 push 0x3E99999A
    Push(c, 0x3F800000u);  // 001DAA95 push 0x3F800000
    Push(c, c.eax);  // 001DAA9A push eax
    c.edx = c.esp + 0x44u;  // 001DAA9B lea edx, [esp+0x44]
    Push(c, c.edx);  // 001DAA9F push edx
    c.eax = c.esp + 0xD4u;  // 001DAAA0 lea eax, [esp+0xD4]
    Push(c, c.eax);  // 001DAAA7 push eax
    W32(c.esp + 0x4Cu, 0x6CD13551u);  // 001DAAA8 mov dword ptr [esp+0x4C], 0x6CD13551
    CallAt(c, 0x00181530, 0x001DAAB5);  // 001DAAB0 call 0x00181530
    c.esp = c.esp + 0x3Cu;  // 001DAAB5 add esp, 0x3C
    goto loc_001DAADB;  // 001DAAB8 jmp 0x001DAADB
loc_001DAABA:
    c.ecx = R32(0x8CF0A8u);  // 001DAABA mov ecx, [0x008CF0A8]
    Push(c, c.ebx);  // 001DAAC0 push ebx
    Push(c, 0x3F800000u);  // 001DAAC1 push 0x3F800000
    Push(c, 0x3E99999Au);  // 001DAAC6 push 0x3E99999A
    Push(c, 0x3F800000u);  // 001DAACB push 0x3F800000
    Push(c, c.ecx);  // 001DAAD0 push ecx
    Push(c, c.esi);  // 001DAAD1 push esi
    CallAt(c, R32(0x9225D8u), 0x001DAAD8);  // 001DAAD2 call [0x009225D8]
loc_001DAAD8:
    c.esp = c.esp + 0x18u;  // 001DAAD8 add esp, 0x18
loc_001DAADB:
    Push(c, 0x8CDAACu);  // 001DAADB push 0x8CDAAC
    Push(c, 0x8CDAB8u);  // 001DAAE0 push 0x8CDAB8
    Push(c, 0x8CDAD0u);  // 001DAAE5 push 0x8CDAD0
    Push(c, 0x8CDAC4u);  // 001DAAEA push 0x8CDAC4
    Push(c, 0x8CDA88u);  // 001DAAEF push 0x8CDA88
    Push(c, 0x8CDA94u);  // 001DAAF4 push 0x8CDA94
    Push(c, c.ecx);  // 001DAAF9 push ecx
    c.eax = c.esp;  // 001DAAFA mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DAAFC mov [esp+0x2C], esp
    Push(c, 0x19FF70u);  // 001DAB00 push 0x19FF70
    Push(c, c.ebx);  // 001DAB05 push ebx
    Push(c, c.ebx);  // 001DAB06 push ebx
    Push(c, c.ebx);  // 001DAB07 push ebx
    Push(c, c.ebx);  // 001DAB08 push ebx
    W32(c.eax, c.esi);  // 001DAB09 mov [eax], esi
    CallAt(c, 0x001E53E0, 0x001DAB10);  // 001DAB0B call 0x001E53E0
    c.esp = c.esp + 0x2Cu;  // 001DAB10 add esp, 0x2C
    c.eax = c.esp;  // 001DAB13 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DAB15 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DAB19 mov [eax], esi
    CallAt(c, 0x0018FE60, 0x001DAB20);  // 001DAB1B call 0x0018FE60
    c.edx = R32(c.eax);  // 001DAB20 mov edx, [eax]
    c.ecx = R32(0x8CD7DCu);  // 001DAB22 mov ecx, [0x008CD7DC]
    Push(c, c.ebx);  // 001DAB28 push ebx
    c.eax = c.edx;  // 001DAB29 mov eax, edx
    Push(c, c.eax);  // 001DAB2B push eax
    Push(c, 0x3E4CCCCDu);  // 001DAB2C push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 001DAB31 push 0x3F800000
    W32(c.esp + 0x30u, c.edx);  // 001DAB36 mov [esp+0x30], edx
    c.edx = R32(0x8CDA7Cu);  // 001DAB3A mov edx, [0x008CDA7C]
    Push(c, c.ecx);  // 001DAB40 push ecx
    Push(c, c.edx);  // 001DAB41 push edx
loc_001DAB42:
    Push(c, 0x6CD13551u);  // 001DAB42 push 0x6CD13551
    Push(c, c.esi);  // 001DAB47 push esi
    CallAt(c, R32(0x9225E4u), 0x001DAB4E);  // 001DAB48 call [0x009225E4]
    c.eax = R32(c.esp + 0x38u);  // 001DAB4E mov eax, [esp+0x38]
    c.esp = c.esp + 0x24u;  // 001DAB52 add esp, 0x24
    Push(c, c.eax);  // 001DAB55 push eax
    goto loc_001DA21D;  // 001DAB56 jmp 0x001DA21D
}

// BroScr_MgTurretThink (001DEAB0): (a turret's gunner) script thread of a manual machine gun: its aim entities spawned, its targets in turn while the player is away; at the player: the aim moved to him with a wander, bursts and pauses by the skill, over and over until its notify
void BroScr_MgTurretThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001DEAB0 push 0xFFFFFFFF
    Push(c, 0x371ED2u);  // 001DEAB2 push 0x371ED2
    c.eax = R32(c.fs_base);  // 001DEAB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001DEABD push eax
    W32(c.fs_base, c.esp);  // 001DEABE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x230u;  // 001DEAC5 sub esp, 0x230
    Push(c, c.ebx);  // 001DEACB push ebx
    Push(c, c.ebp);  // 001DEACC push ebp
    Push(c, c.esi);  // 001DEACD push esi
    Push(c, c.edi);  // 001DEACE push edi
    W32(c.esp + 0x5Cu, 0x0u);  // 001DEACF mov dword ptr [esp+0x5C], 0x00
    c.esi = R32(c.esp + 0x250u);  // 001DEAD7 mov esi, [esp+0x250]
    Push(c, 0x831F60u);  // 001DEADE push 0x831F60
    Push(c, c.ecx);  // 001DEAE3 push ecx
    c.eax = c.esp;  // 001DEAE4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DEAE6 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DEAEA mov [eax], esi
    CallAt(c, 0x0011D930, 0x001DEAF1);  // 001DEAEC call 0x0011D930
    c.esp = c.esp + 0x8u;  // 001DEAF1 add esp, 0x08
    Push(c, 0x83A97Cu);  // 001DEAF4 push 0x83A97C
    Push(c, c.ecx);  // 001DEAF9 push ecx
    c.eax = c.esp;  // 001DEAFA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DEAFC mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DEB00 mov [eax], esi
    CallAt(c, 0x0011D930, 0x001DEB07);  // 001DEB02 call 0x0011D930
    c.eax = c.esp + 0x184u;  // 001DEB07 lea eax, [esp+0x184]
    Push(c, c.esi);  // 001DEB0E push esi
    Push(c, c.eax);  // 001DEB0F push eax
    CallAt(c, R32(0x922B20u), 0x001DEB16);  // 001DEB10 call [0x00922B20]
    c.esp = c.esp + 0x10u;  // 001DEB16 add esp, 0x10
    Push(c, 0x826E5Cu);  // 001DEB19 push 0x826E5C
    c.ecx = c.esp + 0x14u;  // 001DEB1E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001DEB27);  // 001DEB22 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 001DEB27 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x001DEB30);  // 001DEB2B call 0x0011D640
    Push(c, 0x1u);  // 001DEB30 push 0x01
    Push(c, c.esi);  // 001DEB32 push esi
    CallAt(c, R32(0x922D14u), 0x001DEB39);  // 001DEB33 call [0x00922D14]
    c.edi = R32(c.esp + 0x25Cu);  // 001DEB39 mov edi, [esp+0x25C]
    c.esp = c.esp + 0x4u;  // 001DEB40 add esp, 0x04
    c.eax = c.esp;  // 001DEB43 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001DEB45 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 001DEB49 mov [eax], edi
    CallAt(c, 0x00192140, 0x001DEB50);  // 001DEB4B call 0x00192140
    Push(c, c.eax);  // 001DEB50 push eax
    Push(c, c.esi);  // 001DEB51 push esi
    CallAt(c, R32(0x922684u), 0x001DEB58);  // 001DEB52 call [0x00922684]
    c.ecx = R32(0x922EF8u);  // 001DEB58 mov ecx, [0x00922EF8]
    c.edx = R32(c.ecx + 0x14Cu);  // 001DEB5E mov edx, [ecx+0x14C]
    c.eax = c.edx;  // 001DEB64 mov eax, edx
    Push(c, c.eax);  // 001DEB66 push eax
    Push(c, c.esi);  // 001DEB67 push esi
    W32(c.esp + 0x24u, c.edx);  // 001DEB68 mov [esp+0x24], edx
    CallAt(c, R32(0x922DF4u), 0x001DEB72);  // 001DEB6C call [0x00922DF4]
    c.esp = c.esp + 0x14u;  // 001DEB72 add esp, 0x14
    Push(c, 0x83AD18u);  // 001DEB75 push 0x83AD18
    Push(c, c.ecx);  // 001DEB7A push ecx
    c.eax = c.esp;  // 001DEB7B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DEB7D mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DEB81 mov [eax], esi
    CallAt(c, 0x0011E750, 0x001DEB88);  // 001DEB83 call 0x0011E750
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x260u)));  // 001DEB88 mov cl, byte ptr [esp+0x260]
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001DEB8F mov al, byte ptr [0x00922ED0]
    c.esp = c.esp + 0x8u;  // 001DEB94 add esp, 0x08
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 001DEB97 or ebp, 0xFFFFFFFF
    if ((c.ecx & 0xFF) == (c.eax & 0xFF)) goto loc_001DEC51;  // 001DEB9C jz 0x001DEC51
    c.edx = c.esp + 0x10u;  // 001DEBA2 lea edx, [esp+0x10]
    Push(c, c.edx);  // 001DEBA6 push edx
    c.ecx = c.esp + 0x258u;  // 001DEBA7 lea ecx, [esp+0x258]
    CallAt(c, 0x00119E50, 0x001DEBB3);  // 001DEBAE call 0x00119E50
    Push(c, c.eax);  // 001DEBB3 push eax
    c.eax = c.esp + 0x1Cu;  // 001DEBB4 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 001DEBB8 push eax
    W32(c.esp + 0x250u, 0x0u);  // 001DEBB9 mov dword ptr [esp+0x250], 0x00
    CallAt(c, 0x0011D8B0, 0x001DEBC9);  // 001DEBC4 call 0x0011D8B0
    c.ecx = R32(0x922EF8u);  // 001DEBC9 mov ecx, [0x00922EF8]
    c.esp = c.esp + 0x8u;  // 001DEBCF add esp, 0x08
    Push(c, c.eax);  // 001DEBD2 push eax
    c.ecx = c.ecx + 0xFCu;  // 001DEBD3 add ecx, 0xFC
    CallAt(c, 0x004611E0, 0x001DEBDE);  // 001DEBD9 call 0x004611E0
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 001DEBE1 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 001DEBE5 setz bl
    W32(c.esp + 0x248u, c.ebp);  // 001DEBE8 mov [esp+0x248], ebp
    CallAt(c, 0x0011D640, 0x001DEBF4);  // 001DEBEF call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001DEC51;  // 001DEBF6 jz 0x001DEC51
    c.eax = R32(0x922EF8u);  // 001DEBF8 mov eax, [0x00922EF8]
    if (c.eax != 0) {  // 001DEBFF jz 0x001DEC06
        c.esi = c.eax + 0x4u;  // 001DEC01 lea esi, [eax+0x04]
        goto loc_001DEC08;  // 001DEC04 jmp 0x001DEC08
    }
    c.esi = 0u;  // 001DEC06 xor esi, esi
loc_001DEC08:
    c.ecx = c.esp + 0x10u;  // 001DEC08 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 001DEC0C push ecx
    c.ecx = c.esp + 0x258u;  // 001DEC0D lea ecx, [esp+0x258]
    CallAt(c, 0x00119E50, 0x001DEC19);  // 001DEC14 call 0x00119E50
    c.eax = R32(c.eax);  // 001DEC19 mov eax, [eax]
    ua = c.eax;
    c.esi = R32(c.esi);  // 001DEC1D mov esi, [esi]
    W32(c.esp + 0x248u, 0x1u);  // 001DEC1F mov dword ptr [esp+0x248], 0x01
    if (ua != 0) {  // 001DEC2A jz 0x001DEC31
        c.eax = c.eax + 0x6u;  // 001DEC2C add eax, 0x06
        goto loc_001DEC33;  // 001DEC2F jmp 0x001DEC33
    }
    c.eax = 0u;  // 001DEC31 xor eax, eax
loc_001DEC33:
    Push(c, c.eax);  // 001DEC33 push eax
    Push(c, c.ecx);  // 001DEC34 push ecx
    c.eax = c.esp;  // 001DEC35 mov eax, esp
    W32(c.eax, c.esi);  // 001DEC37 mov [eax], esi
    CallAt(c, 0x0011E750, 0x001DEC3E);  // 001DEC39 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 001DEC3E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 001DEC41 lea ecx, [esp+0x10]
    W32(c.esp + 0x248u, c.ebp);  // 001DEC45 mov [esp+0x248], ebp
    CallAt(c, 0x0011D640, 0x001DEC51);  // 001DEC4C call 0x0011D640
loc_001DEC51:
    c.edx = R32(c.esp + 0x250u);  // 001DEC51 mov edx, [esp+0x250]
    Push(c, 0x0u);  // 001DEC58 push 0x00
    Push(c, c.edx);  // 001DEC5A push edx
    CallAt(c, R32(0x922D14u), 0x001DEC61);  // 001DEC5B call [0x00922D14]
    Push(c, 0xAD76F051u);  // 001DEC61 push 0xAD76F051
    Push(c, c.edi);  // 001DEC66 push edi
    CallAt(c, R32(0x922584u), 0x001DEC6D);  // 001DEC67 call [0x00922584]
    Push(c, c.edi);  // 001DEC6D push edi
    CallAt(c, R32(0x922594u), 0x001DEC74);  // 001DEC6E call [0x00922594]
    c.esp = c.esp + 0x14u;  // 001DEC74 add esp, 0x14
    Push(c, 0x83AB88u);  // 001DEC77 push 0x83AB88
    c.ecx = c.esp + 0x20u;  // 001DEC7C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x001DEC85);  // 001DEC80 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 001DEC85 xorps xmm0, xmm0
    Push(c, 0x0u);  // 001DEC88 push 0x00
    c.eax = c.esp + 0x40u;  // 001DEC8A lea eax, [esp+0x40]
    Push(c, c.eax);  // 001DEC8E push eax
    c.ecx = c.esp + 0x24u;  // 001DEC8F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 001DEC93 push ecx
    W32(c.esp + 0x254u, 0x2u);  // 001DEC94 mov dword ptr [esp+0x254], 0x02
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001DEC9F movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 001DECA5 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001DECAB movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222F0u), 0x001DECB7);  // 001DECB1 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 001DECB7 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 001DECBA lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, c.eax);  // 001DECBE mov [esp+0x38], eax
    W32(c.esp + 0x248u, c.ebp);  // 001DECC2 mov [esp+0x248], ebp
    CallAt(c, 0x0011D640, 0x001DECCE);  // 001DECC9 call 0x0011D640
    Push(c, 0x83AB98u);  // 001DECCE push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 001DECD3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001DECDC);  // 001DECD7 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 001DECDC xorps xmm0, xmm0
    Push(c, 0x0u);  // 001DECDF push 0x00
    c.edx = c.esp + 0x40u;  // 001DECE1 lea edx, [esp+0x40]
    Push(c, c.edx);  // 001DECE5 push edx
    c.eax = c.esp + 0x18u;  // 001DECE6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001DECEA push eax
    W32(c.esp + 0x254u, 0x3u);  // 001DECEB mov dword ptr [esp+0x254], 0x03
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001DECF6 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 001DECFC movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001DED02 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222F0u), 0x001DED0E);  // 001DED08 call [0x009222F0]
    c.esi = c.eax;  // 001DED0E mov esi, eax
    c.esp = c.esp + 0xCu;  // 001DED10 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 001DED13 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.esi);  // 001DED17 mov [esp+0x1C], esi
    W32(c.esp + 0x248u, c.ebp);  // 001DED1B mov [esp+0x248], ebp
    CallAt(c, 0x0011D640, 0x001DED27);  // 001DED22 call 0x0011D640
    Push(c, c.esi);  // 001DED27 push esi
    CallAt(c, 0x0011DB20, 0x001DED2D);  // 001DED28 call 0x0011DB20
    c.esi = c.eax;  // 001DED2D mov esi, eax
    c.esp = c.esp + 0x4u;  // 001DED2F add esp, 0x04
    if (c.esi == 0) {  // 001DED34 jnz 0x001DED3B
        c.esi = 0x922E94u;  // 001DED36 mov esi, 0x922E94
    }
    Push(c, 0x70009E5u);  // 001DED3B push 0x70009E5
    c.ecx = c.esi;  // 001DED40 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001DED47);  // 001DED42 call 0x0011DB70
    if (c.eax == 0) {  // 001DED49 jnz 0x001DED6A
        LoadSS(c, 0, R32(0x922EACu));  // 001DED4B movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 001DED53 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 001DED59 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 001DED5D push ecx
        Push(c, 0x70009E5u);  // 001DED5E push 0x70009E5
        c.ecx = c.esi;  // 001DED63 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001DED6A);  // 001DED65 call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EC9Cu));  // 001DED6A movss xmm0, dword ptr [0x0083EC9C]
    c.edx = c.esp + 0x10u;  // 001DED72 lea edx, [esp+0x10]
    Push(c, 0x7F49A8u);  // 001DED76 push 0x7F49A8
    Push(c, c.edx);  // 001DED7B push edx
    W32(c.eax, c.xmm[0].u[0]);  // 001DED7C movss [eax], xmm0
    CallAt(c, 0x0011A6B0, 0x001DED85);  // 001DED80 call 0x0011A6B0
    Push(c, 0x80DA58u);  // 001DED85 push 0x80DA58
    Push(c, c.eax);  // 001DED8A push eax
    W32(c.esp + 0x258u, 0x4u);  // 001DED8B mov dword ptr [esp+0x258], 0x04
    CallAt(c, 0x0011D7C0, 0x001DED9B);  // 001DED96 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 001DED9B add esp, 0x10
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001DED9E mov bl, al
    ua = 0u; ub = (c.ebx & 0xFF);
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 001DEDA0 neg bl
    SetLow8(c.ebx, (ua < ub) ? 0xFFFFFFFFu : 0u);  // 001DEDA2 sbb bl, bl
    c.ecx = c.esp + 0x10u;  // 001DEDA4 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 001DEDA8 inc bl
    W32(c.esp + 0x248u, c.ebp);  // 001DEDAA mov [esp+0x248], ebp
    CallAt(c, 0x0011D640, 0x001DEDB6);  // 001DEDB1 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001DEDB8 jz 0x001DEDFA
        Push(c, 0x826E50u);  // 001DEDBA push 0x826E50
        c.ecx = c.esp + 0x14u;  // 001DEDBF lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x001DEDC8);  // 001DEDC3 call 0x0011EB50
        c.esi = R32(c.esp + 0x1Cu);  // 001DEDC8 mov esi, [esp+0x1C]
        Push(c, 0x0u);  // 001DEDCC push 0x00
        c.eax = c.esp + 0x14u;  // 001DEDCE lea eax, [esp+0x14]
        Push(c, c.eax);  // 001DEDD2 push eax
        Push(c, c.esi);  // 001DEDD3 push esi
        W32(c.esp + 0x254u, 0x5u);  // 001DEDD4 mov dword ptr [esp+0x254], 0x05
        CallAt(c, R32(0x922548u), 0x001DEDE5);  // 001DEDDF call [0x00922548]
        c.esp = c.esp + 0xCu;  // 001DEDE5 add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 001DEDE8 lea ecx, [esp+0x10]
        W32(c.esp + 0x248u, c.ebp);  // 001DEDEC mov [esp+0x248], ebp
        CallAt(c, 0x0011D640, 0x001DEDF8);  // 001DEDF3 call 0x0011D640
        goto loc_001DEDFE;  // 001DEDF8 jmp 0x001DEDFE
    }
    c.esi = R32(c.esp + 0x1Cu);  // 001DEDFA mov esi, [esp+0x1C]
loc_001DEDFE:
    Push(c, 0x14u);  // 001DEDFE push 0x14
    CallAt(c, R32(0x922928u), 0x001DEE06);  // 001DEE00 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001DEE06 add esp, 0x04
    if (c.eax != 0) {  // 001DEE0B jz 0x001DEE29
        c.ecx = R32(c.esp + 0x38u);  // 001DEE0D mov ecx, [esp+0x38]
        W32(c.eax, 0x7F4A10u);  // 001DEE11 mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x199940u);  // 001DEE17 mov dword ptr [eax+0x04], 0x199940
        W32(c.eax + 0x8u, c.esi);  // 001DEE1E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 001DEE21 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ecx);  // 001DEE24 mov [eax+0x10], ecx
        goto loc_001DEE2B;  // 001DEE27 jmp 0x001DEE2B
    }
    c.eax = 0u;  // 001DEE29 xor eax, eax
loc_001DEE2B:
    Push(c, 0x0u);  // 001DEE2B push 0x00
    Push(c, c.eax);  // 001DEE2D push eax
    Push(c, c.esi);  // 001DEE2E push esi
    Push(c, 0x0u);  // 001DEE2F push 0x00
    Push(c, 0x0u);  // 001DEE31 push 0x00
    Push(c, 0x0u);  // 001DEE33 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001DEE3B);  // 001DEE35 call [0x0092216C]
    c.eax = R32(0x922EF8u);  // 001DEE3B mov eax, [0x00922EF8]
    c.esp = c.esp + 0x18u;  // 001DEE40 add esp, 0x18
    if (c.eax != 0) {  // 001DEE45 jz 0x001DEE4C
        c.esi = c.eax + 0x4u;  // 001DEE47 lea esi, [eax+0x04]
        goto loc_001DEE4E;  // 001DEE4A jmp 0x001DEE4E
    }
    c.esi = 0u;  // 001DEE4C xor esi, esi
loc_001DEE4E:
    Push(c, 0x831F60u);  // 001DEE4E push 0x831F60
    c.ecx = c.esp + 0x14u;  // 001DEE53 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001DEE5C);  // 001DEE57 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 001DEE5C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001DEE60 push edx
    c.ecx = c.esp + 0x3Cu;  // 001DEE61 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001DEE65 push ecx
    Push(c, c.eax);  // 001DEE66 push eax
    c.edx = c.esp + 0x25Cu;  // 001DEE67 lea edx, [esp+0x25C]
    Push(c, c.edx);  // 001DEE6E push edx
    Push(c, c.ecx);  // 001DEE6F push ecx
    c.ecx = R32(c.esi);  // 001DEE70 mov ecx, [esi]
    c.eax = c.esp;  // 001DEE72 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DEE74 mov [esp+0x2C], esp
    Push(c, 0x18BA10u);  // 001DEE78 push 0x18BA10
    c.ebx = 0u;  // 001DEE7D xor ebx, ebx
    Push(c, c.ebx);  // 001DEE7F push ebx
    Push(c, c.ebx);  // 001DEE80 push ebx
    Push(c, c.ebx);  // 001DEE81 push ebx
    Push(c, c.ebx);  // 001DEE82 push ebx
    W32(c.esp + 0x270u, 0x6u);  // 001DEE83 mov dword ptr [esp+0x270], 0x06
    W32(c.eax, c.ecx);  // 001DEE8E mov [eax], ecx
    CallAt(c, 0x001E4AE0, 0x001DEE95);  // 001DEE90 call 0x001E4AE0
    c.esp = c.esp + 0x28u;  // 001DEE95 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 001DEE98 lea ecx, [esp+0x10]
    W32(c.esp + 0x248u, c.ebp);  // 001DEE9C mov [esp+0x248], ebp
    CallAt(c, 0x0011D640, 0x001DEEA8);  // 001DEEA3 call 0x0011D640
    c.eax = R32(0x922EF8u);  // 001DEEA8 mov eax, [0x00922EF8]
    if (c.eax != c.ebx) {  // 001DEEAF jz 0x001DEEB6
        c.esi = c.eax + 0x4u;  // 001DEEB1 lea esi, [eax+0x04]
        goto loc_001DEEB8;  // 001DEEB4 jmp 0x001DEEB8
    }
    c.esi = 0u;  // 001DEEB6 xor esi, esi
loc_001DEEB8:
    Push(c, 0x83A97Cu);  // 001DEEB8 push 0x83A97C
    c.ecx = c.esp + 0x14u;  // 001DEEBD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001DEEC6);  // 001DEEC1 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 001DEEC6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001DEECA push edx
    c.ecx = c.esp + 0x3Cu;  // 001DEECB lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001DEECF push ecx
    Push(c, c.eax);  // 001DEED0 push eax
    c.edx = c.esp + 0x25Cu;  // 001DEED1 lea edx, [esp+0x25C]
    Push(c, c.edx);  // 001DEED8 push edx
    Push(c, c.ecx);  // 001DEED9 push ecx
    c.ecx = R32(c.esi);  // 001DEEDA mov ecx, [esi]
    c.eax = c.esp;  // 001DEEDC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DEEDE mov [esp+0x2C], esp
    Push(c, 0x18BA10u);  // 001DEEE2 push 0x18BA10
    Push(c, c.ebx);  // 001DEEE7 push ebx
    Push(c, c.ebx);  // 001DEEE8 push ebx
    Push(c, c.ebx);  // 001DEEE9 push ebx
    Push(c, c.ebx);  // 001DEEEA push ebx
    W32(c.esp + 0x270u, 0x7u);  // 001DEEEB mov dword ptr [esp+0x270], 0x07
    W32(c.eax, c.ecx);  // 001DEEF6 mov [eax], ecx
    CallAt(c, 0x001E4AE0, 0x001DEEFD);  // 001DEEF8 call 0x001E4AE0
    c.esp = c.esp + 0x28u;  // 001DEEFD add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 001DEF00 lea ecx, [esp+0x10]
    W32(c.esp + 0x248u, c.ebp);  // 001DEF04 mov [esp+0x248], ebp
    CallAt(c, 0x0011D640, 0x001DEF10);  // 001DEF0B call 0x0011D640
    Push(c, c.edi);  // 001DEF10 push edi
    CallAt(c, 0x0011DB20, 0x001DEF16);  // 001DEF11 call 0x0011DB20
    c.esi = c.eax;  // 001DEF16 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001DEF18 add esp, 0x04
    if (c.esi == c.ebx) {  // 001DEF1D jnz 0x001DEF24
        c.esi = 0x922E94u;  // 001DEF1F mov esi, 0x922E94
    }
    Push(c, 0x19A3D654u);  // 001DEF24 push 0x19A3D654
    c.ecx = c.esi;  // 001DEF29 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001DEF30);  // 001DEF2B call 0x0011DB70
    if (c.eax == c.ebx) {  // 001DEF32 jnz 0x001DEF4F
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 001DEF34 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 001DEF3A mov byte ptr [esp+0x10], dl
        c.eax = R32(c.esp + 0x10u);  // 001DEF3E mov eax, [esp+0x10]
        Push(c, c.eax);  // 001DEF42 push eax
        Push(c, 0x19A3D654u);  // 001DEF43 push 0x19A3D654
        c.ecx = c.esi;  // 001DEF48 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001DEF4F);  // 001DEF4A call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 001DEF4F mov byte ptr [eax], 0x00
    W32(c.esp + 0x2Cu, c.ebx);  // 001DEF52 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 001DEF56 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 001DEF5A mov [esp+0x34], ebx
    Push(c, 0x826E44u);  // 001DEF5E push 0x826E44
    c.ecx = c.esp + 0x14u;  // 001DEF63 lea ecx, [esp+0x14]
    W32(c.esp + 0x24Cu, 0x8u);  // 001DEF67 mov dword ptr [esp+0x24C], 0x08
    CallAt(c, 0x0011EB50, 0x001DEF77);  // 001DEF72 call 0x0011EB50
    Push(c, c.ebx);  // 001DEF77 push ebx
    c.ecx = c.esp + 0x30u;  // 001DEF78 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 001DEF7C push ecx
    c.eax = 0xD786B4Cu;  // 001DEF7D mov eax, 0xD786B4C
    Push(c, c.eax);  // 001DEF82 push eax
    c.edx = c.esp + 0x1Cu;  // 001DEF83 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001DEF87 push edx
    W8(c.esp + 0x258u, uint8_t(0x9u));  // 001DEF88 mov byte ptr [esp+0x258], 0x09
    CallAt(c, 0x0011F5D0, 0x001DEF95);  // 001DEF90 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001DEF95 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001DEF98 lea ecx, [esp+0x10]
    W8(c.esp + 0x248u, uint8_t(0x8u));  // 001DEF9C mov byte ptr [esp+0x248], 0x08
    CallAt(c, 0x0011D640, 0x001DEFA9);  // 001DEFA4 call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 001DEFA9 mov eax, [esp+0x34]
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_001E0086;  // 001DEFAF jle 0x001E0086
    Push(c, c.eax);  // 001DEFB5 push eax
    CallAt(c, R32(0x92222Cu), 0x001DEFBC);  // 001DEFB6 call [0x0092222C]
    c.esi = c.eax;  // 001DEFBC mov esi, eax
    c.eax = R32(c.esp + 0x38u);  // 001DEFBE mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 001DEFC2 add esp, 0x04
    if (c.esi >= c.eax) {  // 001DEFC7 jb 0x001DEFDA
        c.ecx = c.esi + 0x4u;  // 001DEFC9 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 001DEFCC push ecx
        c.edx = c.esi + 0x1u;  // 001DEFCD lea edx, [esi+0x01]
        Push(c, c.edx);  // 001DEFD0 push edx
        c.ecx = c.esp + 0x34u;  // 001DEFD1 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x001DEFDA);  // 001DEFD5 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x2Cu);  // 001DEFDA mov eax, [esp+0x2C]
    c.ecx = R32(c.eax + c.esi * 4);  // 001DEFDE mov ecx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 001DEFE1 lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 001DEFE4 push ecx
    c.edx = c.esp + 0x180u;  // 001DEFE5 lea edx, [esp+0x180]
    Push(c, c.edx);  // 001DEFEC push edx
    CallAt(c, R32(0x922B20u), 0x001DEFF3);  // 001DEFED call [0x00922B20]
    c.ecx = R32(c.eax);  // 001DEFF3 mov ecx, [eax]
    c.ebp = R32(c.esp + 0x258u);  // 001DEFF5 mov ebp, [esp+0x258]
    c.esp = c.esp + 0x8u;  // 001DEFFC add esp, 0x08
    W32(c.esp + 0x20u, c.ecx);  // 001DEFFF mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 001DF003 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x2Cu;  // 001DF006 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001DF00A push ecx
    Push(c, c.ecx);  // 001DF00B push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 001DF00C mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 001DF010 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.esp);  // 001DF013 mov [esp+0x20], esp
    W32(c.esp + 0x30u, c.eax);  // 001DF017 mov [esp+0x30], eax
    c.eax = c.esp;  // 001DF01B mov eax, esp
    Push(c, 0x1A5100u);  // 001DF01D push 0x1A5100
    Push(c, c.ebx);  // 001DF022 push ebx
    Push(c, c.ebx);  // 001DF023 push ebx
    Push(c, c.ebx);  // 001DF024 push ebx
    Push(c, c.ebx);  // 001DF025 push ebx
    W32(c.eax, c.ebp);  // 001DF026 mov [eax], ebp
    CallAt(c, 0x004B1850, 0x001DF02D);  // 001DF028 call 0x004B1850
    c.esp = c.esp + 0x18u;  // 001DF02D add esp, 0x18
    c.eax = c.esp;  // 001DF030 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001DF032 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 001DF036 mov [eax], edi
    CallAt(c, 0x00192140, 0x001DF03D);  // 001DF038 call 0x00192140
    Push(c, c.eax);  // 001DF03D push eax
    Push(c, c.ebp);  // 001DF03E push ebp
    CallAt(c, R32(0x922684u), 0x001DF045);  // 001DF03F call [0x00922684]
    c.edx = R32(0x922EF8u);  // 001DF045 mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x14Cu);  // 001DF04B mov eax, [edx+0x14C]
    c.ecx = c.eax;  // 001DF051 mov ecx, eax
    Push(c, c.ecx);  // 001DF053 push ecx
    Push(c, c.ebp);  // 001DF054 push ebp
    W32(c.esp + 0x24u, c.eax);  // 001DF055 mov [esp+0x24], eax
    CallAt(c, R32(0x922DF4u), 0x001DF05F);  // 001DF059 call [0x00922DF4]
    c.esp = c.esp + 0x14u;  // 001DF05F add esp, 0x14
    Push(c, 0x83AD18u);  // 001DF062 push 0x83AD18
    Push(c, c.ecx);  // 001DF067 push ecx
    c.eax = c.esp;  // 001DF068 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DF06A mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 001DF06E mov [eax], ebp
    CallAt(c, 0x0011E750, 0x001DF075);  // 001DF070 call 0x0011E750
    Push(c, c.edi);  // 001DF075 push edi
    Push(c, c.ebp);  // 001DF076 push ebp
    CallAt(c, R32(0x92272Cu), 0x001DF07D);  // 001DF077 call [0x0092272C]
    Push(c, c.ebp);  // 001DF07D push ebp
    CallAt(c, 0x0011DB20, 0x001DF083);  // 001DF07E call 0x0011DB20
    c.esi = c.eax;  // 001DF083 mov esi, eax
    c.esp = c.esp + 0x14u;  // 001DF085 add esp, 0x14
    if (c.esi == c.ebx) {  // 001DF08A jnz 0x001DF091
        c.esi = 0x922E94u;  // 001DF08C mov esi, 0x922E94
    }
    Push(c, 0x7D9F2C49u);  // 001DF091 push 0x7D9F2C49
    c.ecx = c.esi;  // 001DF096 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001DF09D);  // 001DF098 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001DF09F jnz 0x001DF0AE
        Push(c, c.ebx);  // 001DF0A1 push ebx
        Push(c, 0x7D9F2C49u);  // 001DF0A2 push 0x7D9F2C49
        c.ecx = c.esi;  // 001DF0A7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001DF0AE);  // 001DF0A9 call 0x0011EA10
    }
    c.ebx = R32(c.esp + 0x38u);  // 001DF0AE mov ebx, [esp+0x38]
    Push(c, 0x6C271E5Au);  // 001DF0B2 push 0x6C271E5A
    Push(c, c.edi);  // 001DF0B7 push edi
    W32(c.eax, c.ebx);  // 001DF0B8 mov [eax], ebx
    CallAt(c, R32(0x922584u), 0x001DF0C0);  // 001DF0BA call [0x00922584]
    Push(c, c.ebx);  // 001DF0C0 push ebx
    Push(c, c.edi);  // 001DF0C1 push edi
    CallAt(c, R32(0x922590u), 0x001DF0C8);  // 001DF0C2 call [0x00922590]
    c.edx = c.esp + 0x28u;  // 001DF0C8 lea edx, [esp+0x28]
    Push(c, 0x825FE0u);  // 001DF0CC push 0x825FE0
    Push(c, c.edx);  // 001DF0D1 push edx
    CallAt(c, 0x0011D890, 0x001DF0D7);  // 001DF0D2 call 0x0011D890
    c.eax = R32(c.eax);  // 001DF0D7 mov eax, [eax]
    Push(c, c.eax);  // 001DF0D9 push eax
    Push(c, c.edi);  // 001DF0DA push edi
    CallAt(c, R32(0x9221A4u), 0x001DF0E1);  // 001DF0DB call [0x009221A4]
    LoadSS(c, 0, R32(0x83EF10u));  // 001DF0E1 movss xmm0, dword ptr [0x0083EF10]
    c.eax = R32(c.esp + 0x54u);  // 001DF0E9 mov eax, [esp+0x54]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 001DF0ED movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EDC8u));  // 001DF0F3 movss xmm0, dword ptr [0x0083EDC8]
    Push(c, c.eax);  // 001DF0FB push eax
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 001DF0FC movss [esp+0x7C], xmm0
    CallAt(c, R32(0x92222Cu), 0x001DF108);  // 001DF102 call [0x0092222C]
    c.esi = c.eax;  // 001DF108 mov esi, eax
    c.eax = R32(c.esp + 0x58u);  // 001DF10A mov eax, [esp+0x58]
    c.esp = c.esp + 0x24u;  // 001DF10E add esp, 0x24
    if (c.esi >= c.eax) {  // 001DF113 jb 0x001DF126
        c.edx = c.esi + 0x4u;  // 001DF115 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001DF118 push edx
        c.eax = c.esi + 0x1u;  // 001DF119 lea eax, [esi+0x01]
        Push(c, c.eax);  // 001DF11C push eax
        c.ecx = c.esp + 0x34u;  // 001DF11D lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x001DF126);  // 001DF121 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 001DF126 mov ecx, [esp+0x2C]
    c.edx = R32(c.ecx + c.esi * 4);  // 001DF12A mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 001DF12D lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 001DF130 push edx
    c.eax = c.esp + 0x180u;  // 001DF131 lea eax, [esp+0x180]
    Push(c, c.eax);  // 001DF138 push eax
    CallAt(c, R32(0x922B20u), 0x001DF13F);  // 001DF139 call [0x00922B20]
    c.edx = R32(c.eax);  // 001DF13F mov edx, [eax]
    Push(c, c.ecx);  // 001DF141 push ecx
    c.ecx = c.esp;  // 001DF142 mov ecx, esp
    W32(c.ecx, c.edx);  // 001DF144 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 001DF146 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001DF149 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 001DF14C mov [ecx+0x04], edx
    Push(c, c.ebx);  // 001DF14F push ebx
    W32(c.ecx + 0x8u, c.eax);  // 001DF150 mov [ecx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x001DF159);  // 001DF153 call [0x00922B24]
    c.ecx = R32(0x922EF8u);  // 001DF159 mov ecx, [0x00922EF8]
    c.edx = R32(c.ecx + 0x190u);  // 001DF15F mov edx, [ecx+0x190]
    Push(c, c.edx);  // 001DF165 push edx
    CallAt(c, R32(0x922214u), 0x001DF16C);  // 001DF166 call [0x00922214]
    c.edi = R32(c.esp + 0x24u);  // 001DF16C mov edi, [esp+0x24]
    c.esp = c.esp + 0x14u;  // 001DF170 add esp, 0x14
    if (c.eax != 0) goto loc_001DF4B9;  // 001DF175 jnz 0x001DF4B9
    W32(c.esp + 0x1Cu, c.edi);  // 001DF17B mov [esp+0x1C], edi
loc_001DF180:
    c.eax = c.esp + 0x17Cu;  // 001DF180 lea eax, [esp+0x17C]
    Push(c, c.ebx);  // 001DF187 push ebx
    Push(c, c.eax);  // 001DF188 push eax
    CallAt(c, R32(0x922B20u), 0x001DF18F);  // 001DF189 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001DF18F mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 001DF191 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 001DF195 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 001DF198 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 001DF19C mov eax, [eax+0x08]
    Push(c, c.ebp);  // 001DF19F push ebp
    W32(c.esp + 0x34u, c.eax);  // 001DF1A0 mov [esp+0x34], eax
    CallAt(c, 0x0011DB20, 0x001DF1A9);  // 001DF1A4 call 0x0011DB20
    c.esi = c.eax;  // 001DF1A9 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001DF1AB add esp, 0x0C
    if (c.esi == 0) {  // 001DF1B0 jnz 0x001DF1B7
        c.esi = 0x922E94u;  // 001DF1B2 mov esi, 0x922E94
    }
    Push(c, 0x99CB8902u);  // 001DF1B7 push 0x99CB8902
    c.ecx = c.esi;  // 001DF1BC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001DF1C3);  // 001DF1BE call 0x0011DB70
    if (c.eax == 0) {  // 001DF1C5 jnz 0x001DF1D9
        c.eax = R32(0x922EC0u);  // 001DF1C7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001DF1CC push eax
        Push(c, 0x99CB8902u);  // 001DF1CD push 0x99CB8902
        c.ecx = c.esi;  // 001DF1D2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001DF1D9);  // 001DF1D4 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 001DF1D9 mov esi, [eax]
    if (c.esi >= R32(c.esp + 0x34u)) {  // 001DF1DF jb 0x001DF1F2
        c.edx = c.esi + 0x4u;  // 001DF1E1 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001DF1E4 push edx
        c.eax = c.esi + 0x1u;  // 001DF1E5 lea eax, [esi+0x01]
        Push(c, c.eax);  // 001DF1E8 push eax
        c.ecx = c.esp + 0x34u;  // 001DF1E9 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x001DF1F2);  // 001DF1ED call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 001DF1F2 mov ecx, [esp+0x2C]
    c.edx = R32(c.ecx + c.esi * 4);  // 001DF1F6 mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 001DF1F9 lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 001DF1FC push edx
    c.eax = c.esp + 0x1D8u;  // 001DF1FD lea eax, [esp+0x1D8]
    Push(c, c.eax);  // 001DF204 push eax
    CallAt(c, R32(0x922B20u), 0x001DF20B);  // 001DF205 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001DF20B mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 001DF20D mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 001DF211 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 001DF214 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 001DF218 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 001DF21B lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 001DF21F push ecx
    c.edx = c.esp + 0x2Cu;  // 001DF220 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001DF224 push edx
    W32(c.esp + 0x54u, c.eax);  // 001DF225 mov [esp+0x54], eax
    CallAt(c, R32(0x922268u), 0x001DF22F);  // 001DF229 call [0x00922268]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 001DF22F fld [esp+0x2C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001DF233 fxch st1
    c.esp = c.esp + 0x10u;  // 001DF235 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001DF238 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001DF23A fstp st0
    if (da > db) {  // 001DF23C jbe 0x001DF245
        c.eax = 0x1u;  // 001DF23E mov eax, 0x01
        goto loc_001DF247;  // 001DF243 jmp 0x001DF247
    }
    c.eax = 0u;  // 001DF245 xor eax, eax
loc_001DF247:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DF247 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DF252 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001DF256 jnp 0x001DF456
        Push(c, c.ebp);  // 001DF25C push ebp
        CallAt(c, 0x0011DB20, 0x001DF262);  // 001DF25D call 0x0011DB20
        c.esi = c.eax;  // 001DF262 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001DF264 add esp, 0x04
        if (c.esi == 0) {  // 001DF269 jnz 0x001DF270
            c.esi = 0x922E94u;  // 001DF26B mov esi, 0x922E94
        }
        Push(c, 0x99CB8902u);  // 001DF270 push 0x99CB8902
        c.ecx = c.esi;  // 001DF275 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001DF27C);  // 001DF277 call 0x0011DB70
        if (c.eax == 0) {  // 001DF27E jnz 0x001DF292
            c.eax = R32(0x922EC0u);  // 001DF280 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001DF285 push eax
            Push(c, 0x99CB8902u);  // 001DF286 push 0x99CB8902
            c.ecx = c.esi;  // 001DF28B mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001DF292);  // 001DF28D call 0x0011EA10
        }
        c.esi = R32(c.eax);  // 001DF292 mov esi, [eax]
        if (c.esi >= R32(c.esp + 0x34u)) {  // 001DF298 jb 0x001DF2AB
            c.ecx = c.esi + 0x4u;  // 001DF29A lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 001DF29D push ecx
            c.edx = c.esi + 0x1u;  // 001DF29E lea edx, [esi+0x01]
            Push(c, c.edx);  // 001DF2A1 push edx
            c.ecx = c.esp + 0x34u;  // 001DF2A2 lea ecx, [esp+0x34]
            CallAt(c, 0x00015A90, 0x001DF2AB);  // 001DF2A6 call 0x00015A90
        }
        c.eax = R32(c.esp + 0x2Cu);  // 001DF2AB mov eax, [esp+0x2C]
        c.ecx = R32(c.eax + c.esi * 4);  // 001DF2AF mov ecx, [eax+esi*4]
        c.eax = c.eax + c.esi * 4;  // 001DF2B2 lea eax, [eax+esi*4]
        Push(c, c.ecx);  // 001DF2B5 push ecx
        c.edx = c.esp + 0x120u;  // 001DF2B6 lea edx, [esp+0x120]
        Push(c, c.edx);  // 001DF2BD push edx
        CallAt(c, R32(0x922B20u), 0x001DF2C4);  // 001DF2BE call [0x00922B20]
        c.ecx = R32(c.eax);  // 001DF2C4 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 001DF2C6 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 001DF2C9 mov eax, [eax+0x08]
        W32(c.esp + 0xA8u, c.ecx);  // 001DF2CC mov [esp+0xA8], ecx
        LoadSS(c, 2, R32(c.esp + 0xA8u));  // 001DF2D3 movss xmm2, dword ptr [esp+0xA8]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x28u);  // 001DF2DC subss xmm2, [esp+0x28]
        W32(c.esp + 0xACu, c.edx);  // 001DF2E2 mov [esp+0xAC], edx
        LoadSS(c, 1, R32(c.esp + 0xACu));  // 001DF2E9 movss xmm1, dword ptr [esp+0xAC]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x2Cu);  // 001DF2F2 subss xmm1, [esp+0x2C]
        W32(c.esp + 0xB0u, c.eax);  // 001DF2F8 mov [esp+0xB0], eax
        LoadSS(c, 0, R32(c.esp + 0xB0u));  // 001DF2FF movss xmm0, dword ptr [esp+0xB0]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 001DF308 subss xmm0, [esp+0x30]
        c.ecx = c.esp + 0x78u;  // 001DF30E lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 001DF312 push ecx
        c.edx = c.esp + 0x70u;  // 001DF313 lea edx, [esp+0x70]
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 001DF317 movss [esp+0x84], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001DF320 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.edx);  // 001DF328 push edx
        W32(c.esp + 0x80u, c.xmm[2].u[0]);  // 001DF329 movss [esp+0x80], xmm2
        W32(c.esp + 0x84u, c.xmm[1].u[0]);  // 001DF332 movss [esp+0x84], xmm1
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 001DF33B movss [esp+0x74], xmm0
        W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 001DF341 movss [esp+0x78], xmm0
        W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 001DF347 movss [esp+0x7C], xmm0
        CallAt(c, R32(0x922280u), 0x001DF353);  // 001DF34D call [0x00922280]
        c.eax = R32(c.esp + 0x74u);  // 001DF353 mov eax, [esp+0x74]
        c.ecx = R32(c.esp + 0x78u);  // 001DF357 mov ecx, [esp+0x78]
        c.edx = R32(c.esp + 0x7Cu);  // 001DF35B mov edx, [esp+0x7C]
        W32(c.esp + 0x8Cu, c.eax);  // 001DF35F mov [esp+0x8C], eax
        LoadSS(c, 3, R32(c.esp + 0x8Cu));  // 001DF366 movss xmm3, dword ptr [esp+0x8C]
        W32(c.esp + 0x24u, c.edi);  // 001DF36F mov [esp+0x24], edi
        LoadSS(c, 2, R32(c.esp + 0x24u));  // 001DF373 movss xmm2, dword ptr [esp+0x24]
        W32(c.esp + 0x90u, c.ecx);  // 001DF379 mov [esp+0x90], ecx
        W32(c.esp + 0x94u, c.edx);  // 001DF380 mov [esp+0x94], edx
        c.xmm[0] = c.xmm[2];  // 001DF387 movaps xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x94u);  // 001DF38A mulss xmm0, [esp+0x94]
        c.xmm[1] = c.xmm[2];  // 001DF393 movaps xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x90u);  // 001DF396 mulss xmm1, [esp+0x90]
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 001DF39F mulss xmm3, xmm2
        W32(c.esp + 0xC0u, c.xmm[1].u[0]);  // 001DF3A3 movss [esp+0xC0], xmm1
        c.ecx = R32(c.esp + 0xC0u);  // 001DF3AC mov ecx, [esp+0xC0]
        W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 001DF3B3 movss [esp+0xC4], xmm0
        c.edx = R32(c.esp + 0xC4u);  // 001DF3BC mov edx, [esp+0xC4]
        W32(c.esp + 0xBCu, c.xmm[3].u[0]);  // 001DF3C3 movss [esp+0xBC], xmm3
        c.eax = R32(c.esp + 0xBCu);  // 001DF3CC mov eax, [esp+0xBC]
        W32(c.esp + 0xA4u, c.eax);  // 001DF3D3 mov [esp+0xA4], eax
        LoadSS(c, 2, R32(c.esp + 0xA4u));  // 001DF3DA movss xmm2, dword ptr [esp+0xA4]
        c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esp + 0x30u);  // 001DF3E3 addss xmm2, [esp+0x30]
        W32(c.esp + 0xA8u, c.ecx);  // 001DF3E9 mov [esp+0xA8], ecx
        LoadSS(c, 1, R32(c.esp + 0xA8u));  // 001DF3F0 movss xmm1, dword ptr [esp+0xA8]
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x34u);  // 001DF3F9 addss xmm1, [esp+0x34]
        W32(c.esp + 0xACu, c.edx);  // 001DF3FF mov [esp+0xAC], edx
        LoadSS(c, 0, R32(c.esp + 0xACu));  // 001DF406 movss xmm0, dword ptr [esp+0xAC]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x38u);  // 001DF40F addss xmm0, [esp+0x38]
        W32(c.esp + 0x98u, c.xmm[2].u[0]);  // 001DF415 movss [esp+0x98], xmm2
        c.eax = R32(c.esp + 0x98u);  // 001DF41E mov eax, [esp+0x98]
        W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 001DF425 movss [esp+0x9C], xmm1
        c.ecx = R32(c.esp + 0x9Cu);  // 001DF42E mov ecx, [esp+0x9C]
        W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 001DF435 movss [esp+0xA0], xmm0
        c.edx = R32(c.esp + 0xA0u);  // 001DF43E mov edx, [esp+0xA0]
        c.esp = c.esp + 0x10u;  // 001DF445 add esp, 0x10
        W32(c.esp + 0x20u, c.eax);  // 001DF448 mov [esp+0x20], eax
        W32(c.esp + 0x24u, c.ecx);  // 001DF44C mov [esp+0x24], ecx
        W32(c.esp + 0x28u, c.edx);  // 001DF450 mov [esp+0x28], edx
        goto loc_001DF472;  // 001DF454 jmp 0x001DF472
    }
    c.eax = c.esp + 0x18u;  // 001DF456 lea eax, [esp+0x18]
    Push(c, 0x825FECu);  // 001DF45A push 0x825FEC
    Push(c, c.eax);  // 001DF45F push eax
    CallAt(c, 0x0011D890, 0x001DF465);  // 001DF460 call 0x0011D890
    c.eax = R32(c.eax);  // 001DF465 mov eax, [eax]
    Push(c, c.eax);  // 001DF467 push eax
    Push(c, c.ebp);  // 001DF468 push ebp
    CallAt(c, R32(0x9221A4u), 0x001DF46F);  // 001DF469 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 001DF46F add esp, 0x10
loc_001DF472:
    c.edx = R32(c.esp + 0x20u);  // 001DF472 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 001DF476 mov eax, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 001DF47A sub esp, 0x0C
    c.ecx = c.esp;  // 001DF47D mov ecx, esp
    W32(c.ecx, c.edx);  // 001DF47F mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 001DF481 mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.eax);  // 001DF485 mov [ecx+0x04], eax
    Push(c, c.ebx);  // 001DF488 push ebx
    W32(c.ecx + 0x8u, c.edx);  // 001DF489 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x001DF492);  // 001DF48C call [0x00922B24]
    Push(c, 0x3DCCCCCDu);  // 001DF492 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x001DF49C);  // 001DF497 call 0x0011E4F0
    c.eax = R32(0x922EF8u);  // 001DF49C mov eax, [0x00922EF8]
    c.ecx = R32(c.eax + 0x190u);  // 001DF4A1 mov ecx, [eax+0x190]
    Push(c, c.ecx);  // 001DF4A7 push ecx
    CallAt(c, R32(0x922214u), 0x001DF4AE);  // 001DF4A8 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 001DF4AE add esp, 0x18
    if (c.eax == 0) goto loc_001DF180;  // 001DF4B3 jz 0x001DF180
loc_001DF4B9:
    c.edx = R32(c.esp + 0x58u);  // 001DF4B9 mov edx, [esp+0x58]
    W32(c.esp + 0x114u, c.edx);  // 001DF4BD mov [esp+0x114], edx
loc_001DF4C4:
    c.edi = R32(c.esp + 0x38u);  // 001DF4C4 mov edi, [esp+0x38]
    c.esi = 0u;  // 001DF4C8 xor esi, esi
    c.ebx = c.ebx;  // 001DF4CA lea ebx, [ebx]
loc_001DF4D0:
    c.ecx = R32(0x9236DCu);  // 001DF4D0 mov ecx, [0x009236DC]
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 001DF4D6 cvtsi2ss xmm0, esi
    c.eax = c.esp + 0x88u;  // 001DF4DA lea eax, [esp+0x88]
    Push(c, c.eax);  // 001DF4E1 push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001DF4E2 movss [esp+0x20], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 001DF4E8 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 001DF4EE movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 001DF4F6 push ecx
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 001DF4F7 movss [esp+0x90], xmm0
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 001DF500 movss [esp+0x94], xmm0
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 001DF509 movss [esp+0x98], xmm0
    CallAt(c, R32(0x922524u), 0x001DF518);  // 001DF512 call [0x00922524]
    c.edx = R32(c.esp + 0x90u);  // 001DF518 mov edx, [esp+0x90]
    c.eax = R32(c.esp + 0x94u);  // 001DF51F mov eax, [esp+0x94]
    c.ecx = R32(c.esp + 0x98u);  // 001DF526 mov ecx, [esp+0x98]
    W32(c.esp + 0x19Cu, c.edx);  // 001DF52D mov [esp+0x19C], edx
    c.edx = c.esp + 0x230u;  // 001DF534 lea edx, [esp+0x230]
    Push(c, c.edx);  // 001DF53B push edx
    W32(c.esp + 0x1A4u, c.eax);  // 001DF53C mov [esp+0x1A4], eax
    W32(c.esp + 0x1A8u, c.ecx);  // 001DF543 mov [esp+0x1A8], ecx
    CallAt(c, 0x001819C0, 0x001DF54F);  // 001DF54A call 0x001819C0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 001DF54F movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 001DF554 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.esp + 0x1A0u));  // 001DF559 movss xmm2, dword ptr [esp+0x1A0]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax);  // 001DF562 addss xmm2, [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x1A8u);  // 001DF566 addss xmm0, [esp+0x1A8]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x1A4u);  // 001DF56F addss xmm1, [esp+0x1A4]
    W32(c.esp + 0x140u, c.xmm[2].u[0]);  // 001DF578 movss [esp+0x140], xmm2
    c.eax = R32(c.esp + 0x140u);  // 001DF581 mov eax, [esp+0x140]
    W32(c.esp + 0x14Cu, c.eax);  // 001DF588 mov [esp+0x14C], eax
    c.eax = R32(c.esp + 0x64u);  // 001DF58F mov eax, [esp+0x64]
    W32(c.esp + 0x148u, c.xmm[0].u[0]);  // 001DF593 movss [esp+0x148], xmm0
    c.edx = R32(c.esp + 0x148u);  // 001DF59C mov edx, [esp+0x148]
    W32(c.esp + 0x20u, c.eax);  // 001DF5A3 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001DF5A7 movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x20u, c.eax);  // 001DF5AD mov [esp+0x20], eax
    W32(c.esp + 0x144u, c.xmm[1].u[0]);  // 001DF5B1 movss [esp+0x144], xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 001DF5BA movss xmm1, dword ptr [esp+0x20]
    c.ecx = R32(c.esp + 0x144u);  // 001DF5C0 mov ecx, [esp+0x144]
    W32(c.esp + 0x20u, c.eax);  // 001DF5C7 mov [esp+0x20], eax
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 001DF5CB movss xmm2, dword ptr [esp+0x20]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x14Cu);  // 001DF5D1 mulss xmm2, [esp+0x14C]
    W32(c.esp + 0x164u, c.xmm[2].u[0]);  // 001DF5DA movss [esp+0x164], xmm2
    c.eax = R32(c.esp + 0x164u);  // 001DF5E3 mov eax, [esp+0x164]
    W32(c.esp + 0x154u, c.edx);  // 001DF5EA mov [esp+0x154], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x154u);  // 001DF5F1 mulss xmm0, [esp+0x154]
    W32(c.esp + 0x16Cu, c.xmm[0].u[0]);  // 001DF5FA movss [esp+0x16C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 001DF603 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 001DF60B subss xmm0, [esp+0x28]
    c.edx = R32(c.esp + 0x16Cu);  // 001DF611 mov edx, [esp+0x16C]
    W32(c.esp + 0x134u, c.eax);  // 001DF618 mov [esp+0x134], eax
    c.eax = R32(c.esp + 0x2Cu);  // 001DF61F mov eax, [esp+0x2C]
    W32(c.esp + 0x150u, c.ecx);  // 001DF623 mov [esp+0x150], ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x150u);  // 001DF62A mulss xmm1, [esp+0x150]
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 001DF633 movss [esp+0xD4], xmm0
    W32(c.esp + 0x17Cu, c.eax);  // 001DF63C mov [esp+0x17C], eax
    c.eax = R32(c.esp + 0xD4u);  // 001DF643 mov eax, [esp+0xD4]
    W32(c.esp + 0x168u, c.xmm[1].u[0]);  // 001DF64A movss [esp+0x168], xmm1
    c.ecx = R32(c.esp + 0x168u);  // 001DF653 mov ecx, [esp+0x168]
    W32(c.esp + 0x20u, c.eax);  // 001DF65A mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001DF65E movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x20u, c.eax);  // 001DF664 mov [esp+0x20], eax
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 001DF668 movss xmm1, dword ptr [esp+0x20]
    W32(c.esp + 0x138u, c.ecx);  // 001DF66E mov [esp+0x138], ecx
    c.ecx = R32(c.esp + 0x30u);  // 001DF675 mov ecx, [esp+0x30]
    W32(c.esp + 0x20u, c.eax);  // 001DF679 mov [esp+0x20], eax
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 001DF67D movss xmm2, dword ptr [esp+0x20]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x17Cu);  // 001DF683 mulss xmm2, [esp+0x17C]
    W32(c.esp + 0x180u, c.ecx);  // 001DF68C mov [esp+0x180], ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x180u);  // 001DF693 mulss xmm1, [esp+0x180]
    W32(c.esp + 0x13Cu, c.edx);  // 001DF69C mov [esp+0x13C], edx
    c.edx = R32(c.esp + 0x34u);  // 001DF6A3 mov edx, [esp+0x34]
    W32(c.esp + 0x194u, c.xmm[2].u[0]);  // 001DF6A7 movss [esp+0x194], xmm2
    c.eax = R32(c.esp + 0x194u);  // 001DF6B0 mov eax, [esp+0x194]
    W32(c.esp + 0x198u, c.xmm[1].u[0]);  // 001DF6B7 movss [esp+0x198], xmm1
    c.ecx = R32(c.esp + 0x198u);  // 001DF6C0 mov ecx, [esp+0x198]
    W32(c.esp + 0x184u, c.edx);  // 001DF6C7 mov [esp+0x184], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x184u);  // 001DF6CE mulss xmm0, [esp+0x184]
    W32(c.esp + 0x19Cu, c.xmm[0].u[0]);  // 001DF6D7 movss [esp+0x19C], xmm0
    W32(c.esp + 0x1ACu, c.eax);  // 001DF6E0 mov [esp+0x1AC], eax
    W32(c.esp + 0x1B0u, c.ecx);  // 001DF6E7 mov [esp+0x1B0], ecx
    LoadSS(c, 2, R32(c.esp + 0x134u));  // 001DF6EE movss xmm2, dword ptr [esp+0x134]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esp + 0x1ACu);  // 001DF6F7 addss xmm2, [esp+0x1AC]
    c.edx = R32(c.esp + 0x19Cu);  // 001DF700 mov edx, [esp+0x19C]
    LoadSS(c, 1, R32(c.esp + 0x138u));  // 001DF707 movss xmm1, dword ptr [esp+0x138]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x1B0u);  // 001DF710 addss xmm1, [esp+0x1B0]
    LoadSS(c, 0, R32(c.esp + 0x13Cu));  // 001DF719 movss xmm0, dword ptr [esp+0x13C]
    W32(c.esp + 0x158u, c.xmm[2].u[0]);  // 001DF722 movss [esp+0x158], xmm2
    c.ecx = R32(c.esp + 0x158u);  // 001DF72B mov ecx, [esp+0x158]
    W32(c.esp + 0x1B4u, c.edx);  // 001DF732 mov [esp+0x1B4], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x1B4u);  // 001DF739 addss xmm0, [esp+0x1B4]
    c.eax = c.esp;  // 001DF742 mov eax, esp
    W32(c.eax, c.ecx);  // 001DF744 mov [eax], ecx
    W32(c.esp + 0x15Cu, c.xmm[1].u[0]);  // 001DF746 movss [esp+0x15C], xmm1
    c.edx = R32(c.esp + 0x15Cu);  // 001DF74F mov edx, [esp+0x15C]
    W32(c.esp + 0x160u, c.xmm[0].u[0]);  // 001DF756 movss [esp+0x160], xmm0
    c.ecx = R32(c.esp + 0x160u);  // 001DF75F mov ecx, [esp+0x160]
    W32(c.eax + 0x4u, c.edx);  // 001DF766 mov [eax+0x04], edx
    Push(c, c.edi);  // 001DF769 push edi
    W32(c.eax + 0x8u, c.ecx);  // 001DF76A mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x001DF773);  // 001DF76D call [0x00922B24]
    c.edx = c.esp + 0xDFu;  // 001DF773 lea edx, [esp+0xDF]
    Push(c, c.edx);  // 001DF77A push edx
    CallAt(c, 0x0018BAB0, 0x001DF780);  // 001DF77B call 0x0018BAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DF780 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x14u;  // 001DF782 add esp, 0x14
    if ((c.ecx & 0xFF) != 0) {  // 001DF787 jz 0x001DF78E
        c.esi = 0x2u;  // 001DF789 mov esi, 0x02
    }
    Push(c, 0x3DA3D70Au);  // 001DF78E push 0x3DA3D70A
    CallAt(c, 0x0011E4F0, 0x001DF798);  // 001DF793 call 0x0011E4F0
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 001DF798 cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x118u);  // 001DF79C addss xmm0, [esp+0x118]
    c.esp = c.esp + 0x4u;  // 001DF7A5 add esp, 0x04
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001DF7AF lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.esi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001DF7B3 cvttss2si esi, xmm0
    if (!EvenParity(ua & ub)) {  // 001DF7B7 jp 0x001DF7BF
        c.esi = R32(0x922EC0u);  // 001DF7B9 mov esi, [0x00922EC0]
    }
    c.eax = 0u;  // 001DF7BF xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x1u)) ? 1u : 0u);  // 001DF7C4 setl al
    if (c.eax != 0) goto loc_001DF4D0;  // 001DF7C9 jnz 0x001DF4D0
    LoadSS(c, 0, R32(0x922EB8u));  // 001DF7CF movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(0x9236DCu);  // 001DF7D7 mov ecx, [0x009236DC]
    c.eax = c.esp + 0x94u;  // 001DF7DD lea eax, [esp+0x94]
    Push(c, c.eax);  // 001DF7E4 push eax
    Push(c, c.ecx);  // 001DF7E5 push ecx
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 001DF7E6 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 001DF7EF movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 001DF7F8 movss [esp+0xA4], xmm0
    CallAt(c, R32(0x922524u), 0x001DF807);  // 001DF801 call [0x00922524]
    c.edx = R32(c.esp + 0x9Cu);  // 001DF807 mov edx, [esp+0x9C]
    c.eax = R32(c.esp + 0xA0u);  // 001DF80E mov eax, [esp+0xA0]
    c.ecx = R32(c.esp + 0xA4u);  // 001DF815 mov ecx, [esp+0xA4]
    W32(c.esp + 0x6Cu, c.edx);  // 001DF81C mov [esp+0x6C], edx
    c.edx = c.esp + 0x52u;  // 001DF820 lea edx, [esp+0x52]
    Push(c, c.edx);  // 001DF824 push edx
    W32(c.esp + 0x74u, c.eax);  // 001DF825 mov [esp+0x74], eax
    W32(c.esp + 0x78u, c.ecx);  // 001DF829 mov [esp+0x78], ecx
    CallAt(c, 0x0018BAB0, 0x001DF832);  // 001DF82D call 0x0018BAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DF832 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 001DF834 add esp, 0x0C
    if ((c.ecx & 0xFF) != 0) goto loc_001DFA93;  // 001DF839 jnz 0x001DFA93
loc_001DF840:
    LoadSS(c, 0, R32(0x922EB8u));  // 001DF840 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(0x9236DCu);  // 001DF848 mov ecx, [0x009236DC]
    c.eax = c.esp + 0xACu;  // 001DF84E lea eax, [esp+0xAC]
    Push(c, c.eax);  // 001DF855 push eax
    Push(c, c.ecx);  // 001DF856 push ecx
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 001DF857 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 001DF860 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 001DF869 movss [esp+0xBC], xmm0
    CallAt(c, R32(0x922524u), 0x001DF878);  // 001DF872 call [0x00922524]
    c.eax = R32(c.esp + 0xB4u);  // 001DF878 mov eax, [esp+0xB4]
    Push(c, c.ecx);  // 001DF87F push ecx
    c.ecx = R32(c.esp + 0xBCu);  // 001DF880 mov ecx, [esp+0xBC]
    c.edx = c.esp;  // 001DF887 mov edx, esp
    W32(c.edx, c.eax);  // 001DF889 mov [edx], eax
    c.eax = R32(c.esp + 0xC0u);  // 001DF88B mov eax, [esp+0xC0]
    W32(c.edx + 0x4u, c.ecx);  // 001DF892 mov [edx+0x04], ecx
    Push(c, c.edi);  // 001DF895 push edi
    W32(c.edx + 0x8u, c.eax);  // 001DF896 mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x001DF89F);  // 001DF899 call [0x00922B24]
    c.ecx = c.esp + 0x244u;  // 001DF89F lea ecx, [esp+0x244]
    Push(c, c.edi);  // 001DF8A6 push edi
    Push(c, c.ecx);  // 001DF8A7 push ecx
    CallAt(c, R32(0x922B20u), 0x001DF8AE);  // 001DF8A8 call [0x00922B20]
    c.edx = R32(c.eax);  // 001DF8AE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 001DF8B0 mov ecx, [eax+0x04]
    W32(c.esp + 0x1C4u, c.edx);  // 001DF8B3 mov [esp+0x1C4], edx
    c.edx = R32(c.eax + 0x8u);  // 001DF8BA mov edx, [eax+0x08]
    W32(c.esp + 0x1CCu, c.edx);  // 001DF8BD mov [esp+0x1CC], edx
    LoadSS(c, 0, R32(c.esp + 0x1CCu));  // 001DF8C4 movss xmm0, dword ptr [esp+0x1CC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x84u);  // 001DF8CD subss xmm0, [esp+0x84]
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 001DF8D6 movss [esp+0xE8], xmm0
    W32(c.esp + 0x1C8u, c.ecx);  // 001DF8DF mov [esp+0x1C8], ecx
    LoadSS(c, 0, R32(c.esp + 0x1C8u));  // 001DF8E6 movss xmm0, dword ptr [esp+0x1C8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x80u);  // 001DF8EF subss xmm0, [esp+0x80]
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 001DF8F8 movss [esp+0xD4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1C4u));  // 001DF901 movss xmm0, dword ptr [esp+0x1C4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x7Cu);  // 001DF90A subss xmm0, [esp+0x7C]
    c.eax = c.esp + 0x204u;  // 001DF910 lea eax, [esp+0x204]
    Push(c, c.edi);  // 001DF917 push edi
    Push(c, c.eax);  // 001DF918 push eax
    W32(c.esp + 0x1F4u, c.xmm[0].u[0]);  // 001DF919 movss [esp+0x1F4], xmm0
    CallAt(c, R32(0x922B20u), 0x001DF928);  // 001DF922 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001DF928 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001DF92A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001DF92D mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xF0u));  // 001DF930 movss xmm0, dword ptr [esp+0xF0]
    W32(c.esp + 0x18Cu, c.eax);  // 001DF939 mov [esp+0x18C], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x18Cu);  // 001DF940 addss xmm0, [esp+0x18C]
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 001DF949 movss [esp+0x138], xmm0
    LoadSS(c, 0, R32(c.esp + 0xDCu));  // 001DF952 movss xmm0, dword ptr [esp+0xDC]
    W32(c.esp + 0x184u, c.ecx);  // 001DF95B mov [esp+0x184], ecx
    W32(c.esp + 0x188u, c.edx);  // 001DF962 mov [esp+0x188], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x188u);  // 001DF969 addss xmm0, [esp+0x188]
    W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 001DF972 movss [esp+0x124], xmm0
    LoadSS(c, 0, R32(c.esp + 0x184u));  // 001DF97B movss xmm0, dword ptr [esp+0x184]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x1F4u);  // 001DF984 addss xmm0, [esp+0x1F4]
    c.ecx = c.esp + 0x230u;  // 001DF98D lea ecx, [esp+0x230]
    Push(c, c.ecx);  // 001DF994 push ecx
    W32(c.esp + 0x1A0u, c.xmm[0].u[0]);  // 001DF995 movss [esp+0x1A0], xmm0
    CallAt(c, 0x001819C0, 0x001DF9A3);  // 001DF99E call 0x001819C0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 001DF9A3 movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 001DF9A8 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.esp + 0x1A0u));  // 001DF9AD movss xmm2, dword ptr [esp+0x1A0]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax);  // 001DF9B6 addss xmm2, [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x128u);  // 001DF9BA addss xmm1, [esp+0x128]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x13Cu);  // 001DF9C3 addss xmm0, [esp+0x13C]
    c.esp = c.esp + 0x18u;  // 001DF9CC add esp, 0x18
    W32(c.esp + 0xE0u, c.xmm[2].u[0]);  // 001DF9CF movss [esp+0xE0], xmm2
    c.eax = R32(c.esp + 0xE0u);  // 001DF9D8 mov eax, [esp+0xE0]
    c.edx = c.esp;  // 001DF9DF mov edx, esp
    W32(c.edx, c.eax);  // 001DF9E1 mov [edx], eax
    W32(c.esp + 0xE4u, c.xmm[1].u[0]);  // 001DF9E3 movss [esp+0xE4], xmm1
    c.ecx = R32(c.esp + 0xE4u);  // 001DF9EC mov ecx, [esp+0xE4]
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 001DF9F3 movss [esp+0xE8], xmm0
    c.eax = R32(c.esp + 0xE8u);  // 001DF9FC mov eax, [esp+0xE8]
    W32(c.edx + 0x4u, c.ecx);  // 001DFA03 mov [edx+0x04], ecx
    Push(c, c.edi);  // 001DFA06 push edi
    W32(c.edx + 0x8u, c.eax);  // 001DFA07 mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x001DFA10);  // 001DFA0A call [0x00922B24]
    LoadSS(c, 0, R32(0x922EB8u));  // 001DFA10 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 001DFA18 movss [esp+0x8C], xmm0
    c.edx = R32(0x9236DCu);  // 001DFA21 mov edx, [0x009236DC]
    c.ecx = c.esp + 0x8Cu;  // 001DFA27 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 001DFA2E push ecx
    Push(c, c.edx);  // 001DFA2F push edx
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 001DFA30 movss [esp+0x98], xmm0
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 001DFA39 movss [esp+0x9C], xmm0
    CallAt(c, R32(0x922524u), 0x001DFA48);  // 001DFA42 call [0x00922524]
    c.eax = R32(c.esp + 0x94u);  // 001DFA48 mov eax, [esp+0x94]
    c.ecx = R32(c.esp + 0x98u);  // 001DFA4F mov ecx, [esp+0x98]
    c.edx = R32(c.esp + 0x9Cu);  // 001DFA56 mov edx, [esp+0x9C]
    Push(c, 0x3DCCCCCDu);  // 001DFA5D push 0x3DCCCCCD
    W32(c.esp + 0x80u, c.eax);  // 001DFA62 mov [esp+0x80], eax
    W32(c.esp + 0x84u, c.ecx);  // 001DFA69 mov [esp+0x84], ecx
    W32(c.esp + 0x88u, c.edx);  // 001DFA70 mov [esp+0x88], edx
    CallAt(c, 0x0011E4F0, 0x001DFA7C);  // 001DFA77 call 0x0011E4F0
    c.eax = c.esp + 0x66u;  // 001DFA7C lea eax, [esp+0x66]
    Push(c, c.eax);  // 001DFA80 push eax
    CallAt(c, 0x0018BAB0, 0x001DFA86);  // 001DFA81 call 0x0018BAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DFA86 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x20u;  // 001DFA88 add esp, 0x20
    if ((c.ecx & 0xFF) == 0) goto loc_001DF840;  // 001DFA8D jz 0x001DF840
loc_001DFA93:
    c.ecx = c.esp + 0xC7u;  // 001DFA93 lea ecx, [esp+0xC7]
    Push(c, c.ecx);  // 001DFA9A push ecx
    CallAt(c, 0x0018BAB0, 0x001DFAA0);  // 001DFA9B call 0x0018BAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DFAA0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 001DFAA2 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_001DFD5E;  // 001DFAA7 jz 0x001DFD5E
    CallAt(c, R32(0x9223C4u), 0x001DFAB3);  // 001DFAAD call [0x009223C4]
    c.eax = c.eax + 0x5DCu;  // 001DFAB3 add eax, 0x5DC
    Push(c, 0x457A0000u);  // 001DFAB8 push 0x457A0000
    W32(c.esp + 0x18u, c.eax);  // 001DFABD mov [esp+0x18], eax
    CallAt(c, R32(0x922230u), 0x001DFAC7);  // 001DFAC1 call [0x00922230]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 001DFAC7 fild [esp+0x18]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 001DFACB fadd st0, st1
    FstpF(c, c.esp + 0x64u);  // 001DFACD fstp [esp+0x64]
    c.ebp = R32(c.esp + 0x64u);  // 001DFAD1 mov ebp, [esp+0x64]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001DFAD5 fstp st0
loc_001DFAD7:
    c.esp = c.esp + 0x4u;  // 001DFAD7 add esp, 0x04
    c.ebx = c.ebx;  // 001DFADA lea ebx, [ebx]
loc_001DFAE0:
    c.edx = c.esp + 0xF3u;  // 001DFAE0 lea edx, [esp+0xF3]
    Push(c, c.edx);  // 001DFAE7 push edx
    CallAt(c, 0x0018BAB0, 0x001DFAED);  // 001DFAE8 call 0x0018BAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DFAED mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 001DFAEF add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_001DFB5F;  // 001DFAF4 jz 0x001DFB5F
    c.ecx = R32(0x922EF8u);  // 001DFAF6 mov ecx, [0x00922EF8]
    c.eax = c.esp + 0xB8u;  // 001DFAFC lea eax, [esp+0xB8]
    Push(c, c.eax);  // 001DFB03 push eax
    c.ecx = c.ecx + 0x190u;  // 001DFB04 add ecx, 0x190
    CallAt(c, 0x00119E50, 0x001DFB0F);  // 001DFB0A call 0x00119E50
    c.edx = R32(c.esp + 0x5Cu);  // 001DFB0F mov edx, [esp+0x5C]
    c.ecx = R32(c.eax);  // 001DFB13 mov ecx, [eax]
    c.edx = c.edx | 0x1u;  // 001DFB15 or edx, 0x01
    ua = c.ecx;
    W8(c.esp + 0x248u, uint8_t(0xAu));  // 001DFB1A mov byte ptr [esp+0x248], 0x0A
    W32(c.esp + 0x5Cu, c.edx);  // 001DFB22 mov [esp+0x5C], edx
    if (ua == 0) goto loc_001DFB5F;  // 001DFB26 jz 0x001DFB5F
    CallAt(c, R32(0x9223C4u), 0x001DFB2E);  // 001DFB28 call [0x009223C4]
    W32(c.esp + 0x14u, c.ebp);  // 001DFB2E mov [esp+0x14], ebp
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 001DFB32 movss xmm1, dword ptr [esp+0x14]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DFB38 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001DFB3F jbe 0x001DFB48
        c.eax = 0x1u;  // 001DFB41 mov eax, 0x01
        goto loc_001DFB4A;  // 001DFB46 jmp 0x001DFB4A
    }
    c.eax = 0u;  // 001DFB48 xor eax, eax
loc_001DFB4A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DFB4A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DFB55 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DFB5F;  // 001DFB59 jnp 0x001DFB5F
    SetLow8(c.ebx, 0x1u);  // 001DFB5B mov bl, 0x01
    goto loc_001DFB61;  // 001DFB5D jmp 0x001DFB61
loc_001DFB5F:
    SetLow8(c.ebx, 0u);  // 001DFB5F xor bl, bl
loc_001DFB61:
    ua = uint32_t(R8(c.esp + 0x5Cu)); ub = 0x1u;
    W32(c.esp + 0x248u, 0x8u);  // 001DFB66 mov dword ptr [esp+0x248], 0x08
    if ((ua & ub) != 0) {  // 001DFB71 jz 0x001DFB8A
        c.eax = R32(c.esp + 0x5Cu);  // 001DFB73 mov eax, [esp+0x5C]
        c.eax = c.eax & 0xFFFFFFFEu;  // 001DFB77 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0xB8u;  // 001DFB7A lea ecx, [esp+0xB8]
        W32(c.esp + 0x5Cu, c.eax);  // 001DFB81 mov [esp+0x5C], eax
        CallAt(c, 0x0011D640, 0x001DFB8A);  // 001DFB85 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_001DFD5E;  // 001DFB8C jz 0x001DFD5E
    c.edi = 0u;  // 001DFB92 xor edi, edi
    W32(c.esp + 0x4Cu, c.edi);  // 001DFB94 mov [esp+0x4C], edi
    W32(c.esp + 0x50u, c.edi);  // 001DFB98 mov [esp+0x50], edi
    W32(c.esp + 0x54u, c.edi);  // 001DFB9C mov [esp+0x54], edi
    c.ecx = c.esp + 0xE0u;  // 001DFBA0 lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 001DFBA7 push ecx
    c.ecx = R32(0x922EF8u);  // 001DFBA8 mov ecx, [0x00922EF8]
    c.ecx = c.ecx + 0x190u;  // 001DFBAE add ecx, 0x190
    W8(c.esp + 0x24Cu, uint8_t(0xBu));  // 001DFBB4 mov byte ptr [esp+0x24C], 0x0B
    CallAt(c, 0x00119E50, 0x001DFBC1);  // 001DFBBC call 0x00119E50
    Push(c, c.edi);  // 001DFBC1 push edi
    c.edx = c.esp + 0x50u;  // 001DFBC2 lea edx, [esp+0x50]
    Push(c, c.edx);  // 001DFBC6 push edx
    c.ecx = 0xD786B4Cu;  // 001DFBC7 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 001DFBCC push ecx
    Push(c, c.eax);  // 001DFBCD push eax
    W8(c.esp + 0x258u, uint8_t(0xCu));  // 001DFBCE mov byte ptr [esp+0x258], 0x0C
    CallAt(c, 0x0011F5D0, 0x001DFBDB);  // 001DFBD6 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001DFBDB add esp, 0x10
    c.ecx = c.esp + 0xE0u;  // 001DFBDE lea ecx, [esp+0xE0]
    W8(c.esp + 0x248u, uint8_t(0xBu));  // 001DFBE5 mov byte ptr [esp+0x248], 0x0B
    CallAt(c, 0x0011D640, 0x001DFBF2);  // 001DFBED call 0x0011D640
    c.eax = R32(c.esp + 0x54u);  // 001DFBF2 mov eax, [esp+0x54]
    Push(c, c.eax);  // 001DFBF6 push eax
    CallAt(c, R32(0x92222Cu), 0x001DFBFD);  // 001DFBF7 call [0x0092222C]
    c.esi = c.eax;  // 001DFBFD mov esi, eax
    c.eax = R32(c.esp + 0x58u);  // 001DFBFF mov eax, [esp+0x58]
    c.esp = c.esp + 0x4u;  // 001DFC03 add esp, 0x04
    if (c.esi >= c.eax) {  // 001DFC08 jb 0x001DFC1B
        c.edx = c.esi + 0x4u;  // 001DFC0A lea edx, [esi+0x04]
        Push(c, c.edx);  // 001DFC0D push edx
        c.eax = c.esi + 0x1u;  // 001DFC0E lea eax, [esi+0x01]
        Push(c, c.eax);  // 001DFC11 push eax
        c.ecx = c.esp + 0x54u;  // 001DFC12 lea ecx, [esp+0x54]
        CallAt(c, 0x00015A90, 0x001DFC1B);  // 001DFC16 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 001DFC1B mov ecx, [esp+0x4C]
    c.eax = c.ecx + c.esi * 4;  // 001DFC1F lea eax, [ecx+esi*4]
    c.esi = R32(c.eax);  // 001DFC22 mov esi, [eax]
    Push(c, 0x41F00000u);  // 001DFC24 push 0x41F00000
    CallAt(c, R32(0x922230u), 0x001DFC2F);  // 001DFC29 call [0x00922230]
    FstpF(c, c.esp + 0x104u);  // 001DFC2F fstp [esp+0x104]
    Push(c, 0x41F00000u);  // 001DFC36 push 0x41F00000
    CallAt(c, R32(0x922230u), 0x001DFC41);  // 001DFC3B call [0x00922230]
    FstpF(c, c.esp + 0x1Cu);  // 001DFC41 fstp [esp+0x1C]
    Push(c, 0x42200000u);  // 001DFC45 push 0x42200000
    CallAt(c, R32(0x922230u), 0x001DFC50);  // 001DFC4A call [0x00922230]
    LoadSS(c, 1, R32(0x83EF10u));  // 001DFC50 movss xmm1, dword ptr [0x0083EF10]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001DFC58 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 001DFC5E subss xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x83EB3Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 001DFC62 fsub [0x0083EB3C]
    W32(c.esp + 0x1D4u, c.xmm[0].u[0]);  // 001DFC68 movss [esp+0x1D4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10Cu));  // 001DFC71 movss xmm0, dword ptr [esp+0x10C]
    c.edx = c.esp + 0x204u;  // 001DFC7A lea edx, [esp+0x204]
    FstpF(c, c.esp + 0x24u);  // 001DFC81 fstp [esp+0x24]
    Push(c, c.esi);  // 001DFC85 push esi
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 001DFC86 subss xmm0, xmm1
    Push(c, c.edx);  // 001DFC8A push edx
    W32(c.esp + 0x1E0u, c.xmm[0].u[0]);  // 001DFC8B movss [esp+0x1E0], xmm0
    CallAt(c, R32(0x922B20u), 0x001DFC9A);  // 001DFC94 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001DFC9A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001DFC9C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001DFC9F mov eax, [eax+0x08]
    W32(c.esp + 0xF8u, c.ecx);  // 001DFCA2 mov [esp+0xF8], ecx
    LoadSS(c, 2, R32(c.esp + 0xF8u));  // 001DFCA9 movss xmm2, dword ptr [esp+0xF8]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esp + 0x1DCu);  // 001DFCB2 addss xmm2, [esp+0x1DC]
    W32(c.esp + 0xFCu, c.edx);  // 001DFCBB mov [esp+0xFC], edx
    LoadSS(c, 1, R32(c.esp + 0xFCu));  // 001DFCC2 movss xmm1, dword ptr [esp+0xFC]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x1E0u);  // 001DFCCB addss xmm1, [esp+0x1E0]
    c.esp = c.esp + 0x8u;  // 001DFCD4 add esp, 0x08
    W32(c.esp + 0xF8u, c.eax);  // 001DFCD7 mov [esp+0xF8], eax
    LoadSS(c, 0, R32(c.esp + 0xF8u));  // 001DFCDE movss xmm0, dword ptr [esp+0xF8]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x24u);  // 001DFCE7 addss xmm0, [esp+0x24]
    W32(c.esp + 0x100u, c.xmm[2].u[0]);  // 001DFCED movss [esp+0x100], xmm2
    c.edx = R32(c.esp + 0x100u);  // 001DFCF6 mov edx, [esp+0x100]
    c.ecx = c.esp;  // 001DFCFD mov ecx, esp
    W32(c.ecx, c.edx);  // 001DFCFF mov [ecx], edx
    W32(c.esp + 0x104u, c.xmm[1].u[0]);  // 001DFD01 movss [esp+0x104], xmm1
    c.eax = R32(c.esp + 0x104u);  // 001DFD0A mov eax, [esp+0x104]
    W32(c.ecx + 0x4u, c.eax);  // 001DFD11 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x44u);  // 001DFD14 mov eax, [esp+0x44]
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 001DFD18 movss [esp+0x108], xmm0
    c.edx = R32(c.esp + 0x108u);  // 001DFD21 mov edx, [esp+0x108]
    Push(c, c.eax);  // 001DFD28 push eax
    W32(c.ecx + 0x8u, c.edx);  // 001DFD29 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x001DFD32);  // 001DFD2C call [0x00922B24]
    Push(c, 0x3DCCCCCDu);  // 001DFD32 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x001DFD3C);  // 001DFD37 call 0x0011E4F0
    c.eax = R32(c.esp + 0x60u);  // 001DFD3C mov eax, [esp+0x60]
    c.esp = c.esp + 0x14u;  // 001DFD40 add esp, 0x14
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x248u, uint8_t(0x8u));  // 001DFD45 mov byte ptr [esp+0x248], 0x08
    if (ua == ub) goto loc_001DFAE0;  // 001DFD4D jz 0x001DFAE0
    Push(c, c.eax);  // 001DFD53 push eax
    CallAt(c, 0x002F5E10, 0x001DFD59);  // 001DFD54 call 0x002F5E10
    goto loc_001DFAD7;  // 001DFD59 jmp 0x001DFAD7
loc_001DFD5E:
    c.ecx = c.esp + 0x1B8u;  // 001DFD5E lea ecx, [esp+0x1B8]
    Push(c, 0x825FECu);  // 001DFD65 push 0x825FEC
    Push(c, c.ecx);  // 001DFD6A push ecx
    CallAt(c, 0x0011D890, 0x001DFD70);  // 001DFD6B call 0x0011D890
    c.edx = R32(c.eax);  // 001DFD70 mov edx, [eax]
    c.eax = R32(c.esp + 0x258u);  // 001DFD72 mov eax, [esp+0x258]
    Push(c, c.edx);  // 001DFD79 push edx
    Push(c, c.eax);  // 001DFD7A push eax
    CallAt(c, R32(0x9221A4u), 0x001DFD81);  // 001DFD7B call [0x009221A4]
    c.ecx = c.esp + 0x5Bu;  // 001DFD81 lea ecx, [esp+0x5B]
    Push(c, c.ecx);  // 001DFD85 push ecx
    CallAt(c, 0x0018BAB0, 0x001DFD8B);  // 001DFD86 call 0x0018BAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DFD8B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x14u;  // 001DFD8D add esp, 0x14
    if ((c.ecx & 0xFF) == 0) goto loc_001DF4C4;  // 001DFD92 jz 0x001DF4C4
    c.edx = R32(c.esp + 0x10u);  // 001DFD98 mov edx, [esp+0x10]
    c.ebx = R32(c.esp + 0x38u);  // 001DFD9C mov ebx, [esp+0x38]
    c.edi = R32(c.esp + 0x250u);  // 001DFDA0 mov edi, [esp+0x250]
    W32(c.esp + 0x18u, c.edx);  // 001DFDA7 mov [esp+0x18], edx
    goto loc_001DFDB0;  // 001DFDAB jmp 0x001DFDB0
loc_001DFDB0:
    c.eax = c.esp + 0x204u;  // 001DFDB0 lea eax, [esp+0x204]
    Push(c, c.ebx);  // 001DFDB7 push ebx
    Push(c, c.eax);  // 001DFDB8 push eax
    CallAt(c, R32(0x922B20u), 0x001DFDBF);  // 001DFDB9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001DFDBF mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 001DFDC1 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 001DFDC5 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 001DFDC8 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 001DFDCC mov eax, [eax+0x08]
    Push(c, c.edi);  // 001DFDCF push edi
    W32(c.esp + 0x34u, c.eax);  // 001DFDD0 mov [esp+0x34], eax
    CallAt(c, 0x0011DB20, 0x001DFDD9);  // 001DFDD4 call 0x0011DB20
    c.esi = c.eax;  // 001DFDD9 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001DFDDB add esp, 0x0C
    if (c.esi == 0) {  // 001DFDE0 jnz 0x001DFDE7
        c.esi = 0x922E94u;  // 001DFDE2 mov esi, 0x922E94
    }
    Push(c, 0x99CB8902u);  // 001DFDE7 push 0x99CB8902
    c.ecx = c.esi;  // 001DFDEC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001DFDF3);  // 001DFDEE call 0x0011DB70
    if (c.eax == 0) {  // 001DFDF5 jnz 0x001DFE09
        c.eax = R32(0x922EC0u);  // 001DFDF7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001DFDFC push eax
        Push(c, 0x99CB8902u);  // 001DFDFD push 0x99CB8902
        c.ecx = c.esi;  // 001DFE02 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001DFE09);  // 001DFE04 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 001DFE09 mov esi, [eax]
    if (c.esi >= R32(c.esp + 0x34u)) {  // 001DFE0F jb 0x001DFE22
        c.edx = c.esi + 0x4u;  // 001DFE11 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001DFE14 push edx
        c.eax = c.esi + 0x1u;  // 001DFE15 lea eax, [esi+0x01]
        Push(c, c.eax);  // 001DFE18 push eax
        c.ecx = c.esp + 0x34u;  // 001DFE19 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x001DFE22);  // 001DFE1D call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 001DFE22 mov ecx, [esp+0x2C]
    c.edx = R32(c.ecx + c.esi * 4);  // 001DFE26 mov edx, [ecx+esi*4]
    c.esi = c.ecx + c.esi * 4;  // 001DFE29 lea esi, [ecx+esi*4]
    Push(c, c.edx);  // 001DFE2C push edx
    c.eax = c.esp + 0x220u;  // 001DFE2D lea eax, [esp+0x220]
    Push(c, c.eax);  // 001DFE34 push eax
    CallAt(c, R32(0x922B20u), 0x001DFE3B);  // 001DFE35 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001DFE3B mov ecx, [eax]
    W32(c.esp + 0x1C4u, c.ecx);  // 001DFE3D mov [esp+0x1C4], ecx
    c.edx = R32(c.eax + 0x4u);  // 001DFE44 mov edx, [eax+0x04]
    W32(c.esp + 0x1C8u, c.edx);  // 001DFE47 mov [esp+0x1C8], edx
    c.eax = R32(c.eax + 0x8u);  // 001DFE4E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1C4u;  // 001DFE51 lea ecx, [esp+0x1C4]
    Push(c, c.ecx);  // 001DFE58 push ecx
    c.edx = c.esp + 0x2Cu;  // 001DFE59 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001DFE5D push edx
    W32(c.esp + 0x1D4u, c.eax);  // 001DFE5E mov [esp+0x1D4], eax
    CallAt(c, R32(0x922268u), 0x001DFE6B);  // 001DFE65 call [0x00922268]
    x87_push(c, double(F(c.esp + 0x28u)));  // 001DFE6B fld [esp+0x28]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001DFE6F fxch st1
    c.esp = c.esp + 0x10u;  // 001DFE71 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001DFE74 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001DFE76 fstp st0
    if (da > db) {  // 001DFE78 jbe 0x001DFE81
        c.eax = 0x1u;  // 001DFE7A mov eax, 0x01
        goto loc_001DFE83;  // 001DFE7F jmp 0x001DFE83
    }
    c.eax = 0u;  // 001DFE81 xor eax, eax
loc_001DFE83:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DFE83 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DFE8E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001DFE92 jnp 0x001E0021
        Push(c, c.edi);  // 001DFE98 push edi
        CallAt(c, 0x0011DB20, 0x001DFE9E);  // 001DFE99 call 0x0011DB20
        c.esi = c.eax;  // 001DFE9E mov esi, eax
        c.esp = c.esp + 0x4u;  // 001DFEA0 add esp, 0x04
        if (c.esi == 0) {  // 001DFEA5 jnz 0x001DFEAC
            c.esi = 0x922E94u;  // 001DFEA7 mov esi, 0x922E94
        }
        Push(c, 0x99CB8902u);  // 001DFEAC push 0x99CB8902
        c.ecx = c.esi;  // 001DFEB1 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001DFEB8);  // 001DFEB3 call 0x0011DB70
        if (c.eax == 0) {  // 001DFEBA jnz 0x001DFECE
            c.eax = R32(0x922EC0u);  // 001DFEBC mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001DFEC1 push eax
            Push(c, 0x99CB8902u);  // 001DFEC2 push 0x99CB8902
            c.ecx = c.esi;  // 001DFEC7 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001DFECE);  // 001DFEC9 call 0x0011EA10
        }
        c.esi = R32(c.eax);  // 001DFECE mov esi, [eax]
        if (c.esi >= R32(c.esp + 0x34u)) {  // 001DFED4 jb 0x001DFEE7
            c.ecx = c.esi + 0x4u;  // 001DFED6 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 001DFED9 push ecx
            c.edx = c.esi + 0x1u;  // 001DFEDA lea edx, [esi+0x01]
            Push(c, c.edx);  // 001DFEDD push edx
            c.ecx = c.esp + 0x34u;  // 001DFEDE lea ecx, [esp+0x34]
            CallAt(c, 0x00015A90, 0x001DFEE7);  // 001DFEE2 call 0x00015A90
        }
        c.eax = R32(c.esp + 0x2Cu);  // 001DFEE7 mov eax, [esp+0x2C]
        c.ecx = R32(c.eax + c.esi * 4);  // 001DFEEB mov ecx, [eax+esi*4]
        c.eax = c.eax + c.esi * 4;  // 001DFEEE lea eax, [eax+esi*4]
        Push(c, c.ecx);  // 001DFEF1 push ecx
        c.edx = c.esp + 0x1E4u;  // 001DFEF2 lea edx, [esp+0x1E4]
        Push(c, c.edx);  // 001DFEF9 push edx
        CallAt(c, R32(0x922B20u), 0x001DFF00);  // 001DFEFA call [0x00922B20]
        c.ecx = R32(c.eax);  // 001DFF00 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 001DFF02 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 001DFF05 mov eax, [eax+0x08]
        W32(c.esp + 0x110u, c.ecx);  // 001DFF08 mov [esp+0x110], ecx
        LoadSS(c, 0, R32(c.esp + 0x110u));  // 001DFF0F movss xmm0, dword ptr [esp+0x110]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 001DFF18 subss xmm0, [esp+0x28]
        W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 001DFF1E movss [esp+0x124], xmm0
        W32(c.esp + 0x114u, c.edx);  // 001DFF27 mov [esp+0x114], edx
        LoadSS(c, 0, R32(c.esp + 0x114u));  // 001DFF2E movss xmm0, dword ptr [esp+0x114]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 001DFF37 subss xmm0, [esp+0x2C]
        W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 001DFF3D movss [esp+0x128], xmm0
        W32(c.esp + 0x118u, c.eax);  // 001DFF46 mov [esp+0x118], eax
        LoadSS(c, 0, R32(c.esp + 0x118u));  // 001DFF4D movss xmm0, dword ptr [esp+0x118]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 001DFF56 subss xmm0, [esp+0x30]
        c.ecx = c.esp + 0x124u;  // 001DFF5C lea ecx, [esp+0x124]
        Push(c, c.ecx);  // 001DFF63 push ecx
        c.edx = c.esp + 0xACu;  // 001DFF64 lea edx, [esp+0xAC]
        W32(c.esp + 0x130u, c.xmm[0].u[0]);  // 001DFF6B movss [esp+0x130], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001DFF74 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.edx);  // 001DFF7C push edx
        W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 001DFF7D movss [esp+0xB0], xmm0
        W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 001DFF86 movss [esp+0xB4], xmm0
        W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 001DFF8F movss [esp+0xB8], xmm0
        CallAt(c, R32(0x922280u), 0x001DFF9E);  // 001DFF98 call [0x00922280]
        c.eax = R32(c.esp + 0xB0u);  // 001DFF9E mov eax, [esp+0xB0]
        c.ecx = R32(c.esp + 0xB4u);  // 001DFFA5 mov ecx, [esp+0xB4]
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 001DFFAC movss xmm0, dword ptr [esp+0x30]
        c.edx = R32(c.esp + 0xB8u);  // 001DFFB2 mov edx, [esp+0xB8]
        W32(c.esp + 0x80u, c.eax);  // 001DFFB9 mov [esp+0x80], eax
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x80u);  // 001DFFC0 addss xmm0, [esp+0x80]
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 001DFFC9 movss [esp+0x4C], xmm0
        c.eax = R32(c.esp + 0x4Cu);  // 001DFFCF mov eax, [esp+0x4C]
        W32(c.esp + 0x84u, c.ecx);  // 001DFFD3 mov [esp+0x84], ecx
        LoadSS(c, 0, R32(c.esp + 0x84u));  // 001DFFDA movss xmm0, dword ptr [esp+0x84]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x34u);  // 001DFFE3 addss xmm0, [esp+0x34]
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001DFFE9 movss [esp+0x50], xmm0
        c.ecx = R32(c.esp + 0x50u);  // 001DFFEF mov ecx, [esp+0x50]
        W32(c.esp + 0x88u, c.edx);  // 001DFFF3 mov [esp+0x88], edx
        LoadSS(c, 0, R32(c.esp + 0x88u));  // 001DFFFA movss xmm0, dword ptr [esp+0x88]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x38u);  // 001E0003 addss xmm0, [esp+0x38]
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 001E0009 movss [esp+0x54], xmm0
        c.edx = R32(c.esp + 0x54u);  // 001E000F mov edx, [esp+0x54]
        W32(c.esp + 0x30u, c.eax);  // 001E0013 mov [esp+0x30], eax
        W32(c.esp + 0x34u, c.ecx);  // 001E0017 mov [esp+0x34], ecx
        W32(c.esp + 0x38u, c.edx);  // 001E001B mov [esp+0x38], edx
        goto loc_001E003D;  // 001E001F jmp 0x001E003D
    }
    c.eax = c.esp + 0xC0u;  // 001E0021 lea eax, [esp+0xC0]
    Push(c, 0x825FECu);  // 001E0028 push 0x825FEC
    Push(c, c.eax);  // 001E002D push eax
    CallAt(c, 0x0011D890, 0x001E0033);  // 001E002E call 0x0011D890
    c.ecx = R32(c.eax);  // 001E0033 mov ecx, [eax]
    Push(c, c.ecx);  // 001E0035 push ecx
    Push(c, c.edi);  // 001E0036 push edi
    CallAt(c, R32(0x9221A4u), 0x001E003D);  // 001E0037 call [0x009221A4]
loc_001E003D:
    c.eax = R32(c.esp + 0x30u);  // 001E003D mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 001E0041 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x10u;  // 001E0045 add esp, 0x10
    c.esp = c.esp - 0xCu;  // 001E0048 sub esp, 0x0C
    c.edx = c.esp;  // 001E004B mov edx, esp
    W32(c.edx, c.eax);  // 001E004D mov [edx], eax
    c.eax = R32(c.esp + 0x34u);  // 001E004F mov eax, [esp+0x34]
    W32(c.edx + 0x4u, c.ecx);  // 001E0053 mov [edx+0x04], ecx
    Push(c, c.ebx);  // 001E0056 push ebx
    W32(c.edx + 0x8u, c.eax);  // 001E0057 mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x001E0060);  // 001E005A call [0x00922B24]
    Push(c, 0x3DCCCCCDu);  // 001E0060 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x001E006A);  // 001E0065 call 0x0011E4F0
    c.ecx = c.esp + 0x5Fu;  // 001E006A lea ecx, [esp+0x5F]
    Push(c, c.ecx);  // 001E006E push ecx
    CallAt(c, 0x0018BAB0, 0x001E0074);  // 001E006F call 0x0018BAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E0074 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x18u;  // 001E0076 add esp, 0x18
    if ((c.ecx & 0xFF) != 0) goto loc_001DFDB0;  // 001E007B jnz 0x001DFDB0
    goto loc_001DF4C4;  // 001E0081 jmp 0x001DF4C4
loc_001E0086:
    c.ebp = R32(c.esp + 0x250u);  // 001E0086 mov ebp, [esp+0x250]
    c.ecx = c.ecx;  // 001E008D lea ecx, [ecx]
loc_001E0090:
    Push(c, c.edi);  // 001E0090 push edi
    CallAt(c, 0x0011DB20, 0x001E0096);  // 001E0091 call 0x0011DB20
    c.esi = c.eax;  // 001E0096 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E0098 add esp, 0x04
    if (c.esi == c.ebx) {  // 001E009D jnz 0x001E00A4
        c.esi = 0x922E94u;  // 001E009F mov esi, 0x922E94
    }
    Push(c, 0x1B227u);  // 001E00A4 push 0x1B227
    c.ecx = c.esi;  // 001E00A9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E00B0);  // 001E00AB call 0x0011DB70
    if (c.eax != c.ebx) goto loc_001E0105;  // 001E00B2 jnz 0x001E0105
    LoadSS(c, 0, R32(0x922EB8u));  // 001E00B4 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x4u);  // 001E00BC push 0x04
    Push(c, 0xCu);  // 001E00BE push 0x0C
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001E00C0 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001E00C6 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 001E00CC movss [esp+0x4C], xmm0
    CallAt(c, 0x002FB3D0, 0x001E00D7);  // 001E00D2 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 001E00D7 add esp, 0x08
    if (c.eax != c.ebx) {  // 001E00DC jz 0x001E00F6
        c.ecx = R32(c.esp + 0x3Cu);  // 001E00DE mov ecx, [esp+0x3C]
        c.edx = c.eax;  // 001E00E2 mov edx, eax
        W32(c.edx, c.ecx);  // 001E00E4 mov [edx], ecx
        c.ecx = R32(c.esp + 0x40u);  // 001E00E6 mov ecx, [esp+0x40]
        W32(c.edx + 0x4u, c.ecx);  // 001E00EA mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x44u);  // 001E00ED mov ecx, [esp+0x44]
        W32(c.edx + 0x8u, c.ecx);  // 001E00F1 mov [edx+0x08], ecx
        goto loc_001E00F8;  // 001E00F4 jmp 0x001E00F8
    }
    c.eax = 0u;  // 001E00F6 xor eax, eax
loc_001E00F8:
    Push(c, c.eax);  // 001E00F8 push eax
    Push(c, 0x1B227u);  // 001E00F9 push 0x1B227
    c.ecx = c.esi;  // 001E00FE mov ecx, esi
    CallAt(c, 0x0011EA10, 0x001E0105);  // 001E0100 call 0x0011EA10
loc_001E0105:
    c.eax = R32(c.eax);  // 001E0105 mov eax, [eax]
    Push(c, c.eax);  // 001E0107 push eax
    Push(c, c.ebp);  // 001E0108 push ebp
    CallAt(c, R32(0x922684u), 0x001E010F);  // 001E0109 call [0x00922684]
    c.edx = R32(0x922EF8u);  // 001E010F mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x14Cu);  // 001E0115 mov eax, [edx+0x14C]
    c.ecx = c.eax;  // 001E011B mov ecx, eax
    Push(c, c.ecx);  // 001E011D push ecx
    Push(c, c.ebp);  // 001E011E push ebp
    W32(c.esp + 0x28u, c.eax);  // 001E011F mov [esp+0x28], eax
    CallAt(c, R32(0x922DF4u), 0x001E0129);  // 001E0123 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 001E0129 add esp, 0x10
    Push(c, 0x83AD18u);  // 001E012C push 0x83AD18
    Push(c, c.ecx);  // 001E0131 push ecx
    c.eax = c.esp;  // 001E0132 mov eax, esp
    W32(c.esp + 0xC8u, c.esp);  // 001E0134 mov [esp+0xC8], esp
    W32(c.eax, c.ebp);  // 001E013B mov [eax], ebp
    CallAt(c, 0x0011E750, 0x001E0142);  // 001E013D call 0x0011E750
    Push(c, c.edi);  // 001E0142 push edi
    Push(c, c.ebp);  // 001E0143 push ebp
    CallAt(c, R32(0x92272Cu), 0x001E014A);  // 001E0144 call [0x0092272C]
    c.edx = R32(0x922EF8u);  // 001E014A mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x190u);  // 001E0150 mov eax, [edx+0x190]
    Push(c, c.eax);  // 001E0156 push eax
    CallAt(c, R32(0x922214u), 0x001E015D);  // 001E0157 call [0x00922214]
    c.esp = c.esp + 0x14u;  // 001E015D add esp, 0x14
    if (c.eax != 0) goto loc_001E0270;  // 001E0162 jnz 0x001E0270
loc_001E0168:
    Push(c, c.edi);  // 001E0168 push edi
    CallAt(c, 0x0011DB20, 0x001E016E);  // 001E0169 call 0x0011DB20
    c.esi = c.eax;  // 001E016E mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E0170 add esp, 0x04
    if (c.esi == c.ebx) {  // 001E0175 jnz 0x001E017C
        c.esi = 0x922E94u;  // 001E0177 mov esi, 0x922E94
    }
    Push(c, 0x19A3D654u);  // 001E017C push 0x19A3D654
    c.ecx = c.esi;  // 001E0181 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E0188);  // 001E0183 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001E018A jnz 0x001E01AD
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001E018C mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x100u, uint8_t((c.ecx & 0xFF)));  // 001E0192 mov byte ptr [esp+0x100], cl
        c.edx = R32(c.esp + 0x100u);  // 001E0199 mov edx, [esp+0x100]
        Push(c, c.edx);  // 001E01A0 push edx
        Push(c, 0x19A3D654u);  // 001E01A1 push 0x19A3D654
        c.ecx = c.esi;  // 001E01A6 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E01AD);  // 001E01A8 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 001E01B0 jnz 0x001E0248
        c.eax = R32(0x9236DCu);  // 001E01B6 mov eax, [0x009236DC]
        Push(c, c.eax);  // 001E01BB push eax
        Push(c, c.edi);  // 001E01BC push edi
        CallAt(c, R32(0x922590u), 0x001E01C3);  // 001E01BD call [0x00922590]
        Push(c, c.edi);  // 001E01C3 push edi
        CallAt(c, 0x0011DB20, 0x001E01C9);  // 001E01C4 call 0x0011DB20
        c.esi = c.eax;  // 001E01C9 mov esi, eax
        c.esp = c.esp + 0xCu;  // 001E01CB add esp, 0x0C
        if (c.esi == c.ebx) {  // 001E01D0 jnz 0x001E01D7
            c.esi = 0x922E94u;  // 001E01D2 mov esi, 0x922E94
        }
        Push(c, 0x19A3D654u);  // 001E01D7 push 0x19A3D654
        c.ecx = c.esi;  // 001E01DC mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001E01E3);  // 001E01DE call 0x0011DB70
        if (c.eax == c.ebx) {  // 001E01E5 jnz 0x001E0208
            SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001E01E7 mov cl, byte ptr [0x00922ED0]
            W8(c.esp + 0xE0u, uint8_t((c.ecx & 0xFF)));  // 001E01ED mov byte ptr [esp+0xE0], cl
            c.edx = R32(c.esp + 0xE0u);  // 001E01F4 mov edx, [esp+0xE0]
            Push(c, c.edx);  // 001E01FB push edx
            Push(c, 0x19A3D654u);  // 001E01FC push 0x19A3D654
            c.ecx = c.esi;  // 001E0201 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001E0208);  // 001E0203 call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x1u));  // 001E0208 mov byte ptr [eax], 0x01
        c.eax = R32(c.esp + 0x1Cu);  // 001E020B mov eax, [esp+0x1C]
        Push(c, c.eax);  // 001E020F push eax
        CallAt(c, 0x0011DB20, 0x001E0215);  // 001E0210 call 0x0011DB20
        c.esi = c.eax;  // 001E0215 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001E0217 add esp, 0x04
        if (c.esi == c.ebx) {  // 001E021C jnz 0x001E0223
            c.esi = 0x922E94u;  // 001E021E mov esi, 0x922E94
        }
        Push(c, 0xC51219A9u);  // 001E0223 push 0xC51219A9
        c.ecx = c.esi;  // 001E0228 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001E022F);  // 001E022A call 0x0011DB70
        if (c.eax == c.ebx) {  // 001E0231 jnz 0x001E0240
            Push(c, c.ebx);  // 001E0233 push ebx
            Push(c, 0xC51219A9u);  // 001E0234 push 0xC51219A9
            c.ecx = c.esi;  // 001E0239 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001E0240);  // 001E023B call 0x0011EA10
        }
        c.ecx = R32(0x9236DCu);  // 001E0240 mov ecx, [0x009236DC]
        W32(c.eax, c.ecx);  // 001E0246 mov [eax], ecx
    }
    Push(c, 0x3E4CCCCDu);  // 001E0248 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001E0252);  // 001E024D call 0x0011E4F0
    c.edx = R32(0x922EF8u);  // 001E0252 mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x190u);  // 001E0258 mov eax, [edx+0x190]
    Push(c, c.eax);  // 001E025E push eax
    CallAt(c, R32(0x922214u), 0x001E0265);  // 001E025F call [0x00922214]
    c.esp = c.esp + 0x8u;  // 001E0265 add esp, 0x08
    if (c.eax == 0) goto loc_001E0168;  // 001E026A jz 0x001E0168
loc_001E0270:
    Push(c, 0x6C271E5Au);  // 001E0270 push 0x6C271E5A
    Push(c, c.edi);  // 001E0275 push edi
    CallAt(c, R32(0x922584u), 0x001E027C);  // 001E0276 call [0x00922584]
    Push(c, c.edi);  // 001E027C push edi
    CallAt(c, 0x0011DB20, 0x001E0282);  // 001E027D call 0x0011DB20
    c.esi = c.eax;  // 001E0282 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001E0284 add esp, 0x0C
    if (c.esi == c.ebx) {  // 001E0289 jnz 0x001E0290
        c.esi = 0x922E94u;  // 001E028B mov esi, 0x922E94
    }
    Push(c, 0x1B227u);  // 001E0290 push 0x1B227
    c.ecx = c.esi;  // 001E0295 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E029C);  // 001E0297 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_001E02F4;  // 001E029E jnz 0x001E02F4
    LoadSS(c, 0, R32(0x922EB8u));  // 001E02A0 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x4u);  // 001E02A8 push 0x04
    Push(c, 0xCu);  // 001E02AA push 0x0C
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 001E02AC movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 001E02B2 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 001E02B8 movss [esp+0x80], xmm0
    CallAt(c, 0x002FB3D0, 0x001E02C6);  // 001E02C1 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 001E02C6 add esp, 0x08
    if (c.eax != c.ebx) {  // 001E02CB jz 0x001E02E5
        c.edx = R32(c.esp + 0x70u);  // 001E02CD mov edx, [esp+0x70]
        c.ecx = c.eax;  // 001E02D1 mov ecx, eax
        W32(c.ecx, c.edx);  // 001E02D3 mov [ecx], edx
        c.edx = R32(c.esp + 0x74u);  // 001E02D5 mov edx, [esp+0x74]
        W32(c.ecx + 0x4u, c.edx);  // 001E02D9 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x78u);  // 001E02DC mov edx, [esp+0x78]
        W32(c.ecx + 0x8u, c.edx);  // 001E02E0 mov [ecx+0x08], edx
        goto loc_001E02E7;  // 001E02E3 jmp 0x001E02E7
    }
    c.eax = 0u;  // 001E02E5 xor eax, eax
loc_001E02E7:
    Push(c, c.eax);  // 001E02E7 push eax
    Push(c, 0x1B227u);  // 001E02E8 push 0x1B227
    c.ecx = c.esi;  // 001E02ED mov ecx, esi
    CallAt(c, 0x0011EA10, 0x001E02F4);  // 001E02EF call 0x0011EA10
loc_001E02F4:
    c.eax = R32(c.eax);  // 001E02F4 mov eax, [eax]
    Push(c, c.eax);  // 001E02F6 push eax
    Push(c, c.ebp);  // 001E02F7 push ebp
    CallAt(c, R32(0x922684u), 0x001E02FE);  // 001E02F8 call [0x00922684]
    c.eax = R32(0x922EF8u);  // 001E02FE mov eax, [0x00922EF8]
    c.ecx = R32(c.eax + 0x14Cu);  // 001E0303 mov ecx, [eax+0x14C]
    c.edx = c.ecx;  // 001E0309 mov edx, ecx
    Push(c, c.edx);  // 001E030B push edx
    Push(c, c.ebp);  // 001E030C push ebp
    W32(c.esp + 0xC8u, c.ecx);  // 001E030D mov [esp+0xC8], ecx
    CallAt(c, R32(0x922DF4u), 0x001E031A);  // 001E0314 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 001E031A add esp, 0x10
    Push(c, 0x83AD18u);  // 001E031D push 0x83AD18
    Push(c, c.ecx);  // 001E0322 push ecx
    c.eax = c.esp;  // 001E0323 mov eax, esp
    W32(c.esp + 0xC8u, c.esp);  // 001E0325 mov [esp+0xC8], esp
    W32(c.eax, c.ebp);  // 001E032C mov [eax], ebp
    CallAt(c, 0x0011E750, 0x001E0333);  // 001E032E call 0x0011E750
    Push(c, c.edi);  // 001E0333 push edi
    Push(c, c.ebp);  // 001E0334 push ebp
    CallAt(c, R32(0x92272Cu), 0x001E033B);  // 001E0335 call [0x0092272C]
    c.eax = c.esp + 0x1C8u;  // 001E033B lea eax, [esp+0x1C8]
    Push(c, 0x825FE0u);  // 001E0342 push 0x825FE0
    Push(c, c.eax);  // 001E0347 push eax
    CallAt(c, 0x0011D890, 0x001E034D);  // 001E0348 call 0x0011D890
    c.eax = R32(c.eax);  // 001E034D mov eax, [eax]
    Push(c, c.eax);  // 001E034F push eax
    Push(c, c.edi);  // 001E0350 push edi
    CallAt(c, R32(0x9221A4u), 0x001E0357);  // 001E0351 call [0x009221A4]
    CallAt(c, R32(0x9223C4u), 0x001E035D);  // 001E0357 call [0x009223C4]
    c.eax = c.eax + 0x5DCu;  // 001E035D add eax, 0x5DC
    Push(c, 0x457A0000u);  // 001E0362 push 0x457A0000
    W32(c.esp + 0x84u, c.eax);  // 001E0367 mov [esp+0x84], eax
    CallAt(c, R32(0x922230u), 0x001E0374);  // 001E036E call [0x00922230]
    { uint32_t ea = (uint32_t)(c.esp + 0x84u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 001E0374 fild [esp+0x84]
    c.esp = c.esp + 0x24u;  // 001E037B add esp, 0x24
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 001E037E fadd st0, st1
    FstpF(c, c.esp + 0x104u);  // 001E0380 fstp [esp+0x104]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001E0387 fstp st0
    c.esp = c.esp;  // 001E0389 lea esp, [esp]
loc_001E0390:
    CallAt(c, R32(0x9223C4u), 0x001E0396);  // 001E0390 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x104u));  // 001E0396 movss xmm1, dword ptr [esp+0x104]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001E039F cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001E03A6 jbe 0x001E03AF
        c.eax = 0x1u;  // 001E03A8 mov eax, 0x01
        goto loc_001E03B1;  // 001E03AD jmp 0x001E03B1
    }
    c.eax = 0u;  // 001E03AF xor eax, eax
loc_001E03B1:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001E03B1 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001E03BC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001E0603;  // 001E03C0 jnp 0x001E0603
    c.ecx = R32(0x922EF8u);  // 001E03C6 mov ecx, [0x00922EF8]
    c.edx = R32(c.ecx + 0x190u);  // 001E03CC mov edx, [ecx+0x190]
    Push(c, c.edx);  // 001E03D2 push edx
    CallAt(c, R32(0x922214u), 0x001E03D9);  // 001E03D3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001E03D9 add esp, 0x04
    if (c.eax == 0) goto loc_001E0603;  // 001E03DE jz 0x001E0603
    W32(c.esp + 0x4Cu, c.ebx);  // 001E03E4 mov [esp+0x4C], ebx
    W32(c.esp + 0x50u, c.ebx);  // 001E03E8 mov [esp+0x50], ebx
    W32(c.esp + 0x54u, c.ebx);  // 001E03EC mov [esp+0x54], ebx
    c.ecx = R32(0x922EF8u);  // 001E03F0 mov ecx, [0x00922EF8]
    c.eax = c.esp + 0x118u;  // 001E03F6 lea eax, [esp+0x118]
    Push(c, c.eax);  // 001E03FD push eax
    c.ecx = c.ecx + 0x190u;  // 001E03FE add ecx, 0x190
    W8(c.esp + 0x24Cu, uint8_t(0xDu));  // 001E0404 mov byte ptr [esp+0x24C], 0x0D
    CallAt(c, 0x00119E50, 0x001E0411);  // 001E040C call 0x00119E50
    Push(c, c.ebx);  // 001E0411 push ebx
    c.edx = c.esp + 0x50u;  // 001E0412 lea edx, [esp+0x50]
    Push(c, c.edx);  // 001E0416 push edx
    c.ecx = 0xD786B4Cu;  // 001E0417 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 001E041C push ecx
    Push(c, c.eax);  // 001E041D push eax
    W8(c.esp + 0x258u, uint8_t(0xEu));  // 001E041E mov byte ptr [esp+0x258], 0x0E
    CallAt(c, 0x0011F5D0, 0x001E042B);  // 001E0426 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001E042B add esp, 0x10
    c.ecx = c.esp + 0x118u;  // 001E042E lea ecx, [esp+0x118]
    W8(c.esp + 0x248u, uint8_t(0xDu));  // 001E0435 mov byte ptr [esp+0x248], 0x0D
    CallAt(c, 0x0011D640, 0x001E0442);  // 001E043D call 0x0011D640
    c.eax = R32(c.esp + 0x54u);  // 001E0442 mov eax, [esp+0x54]
    Push(c, c.eax);  // 001E0446 push eax
    CallAt(c, R32(0x92222Cu), 0x001E044D);  // 001E0447 call [0x0092222C]
    c.esi = c.eax;  // 001E044D mov esi, eax
    c.eax = R32(c.esp + 0x58u);  // 001E044F mov eax, [esp+0x58]
    c.esp = c.esp + 0x4u;  // 001E0453 add esp, 0x04
    if (c.esi >= c.eax) {  // 001E0458 jb 0x001E046B
        c.edx = c.esi + 0x4u;  // 001E045A lea edx, [esi+0x04]
        Push(c, c.edx);  // 001E045D push edx
        c.eax = c.esi + 0x1u;  // 001E045E lea eax, [esi+0x01]
        Push(c, c.eax);  // 001E0461 push eax
        c.ecx = c.esp + 0x54u;  // 001E0462 lea ecx, [esp+0x54]
        CallAt(c, 0x00015A90, 0x001E046B);  // 001E0466 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 001E046B mov ecx, [esp+0x4C]
    c.eax = c.ecx + c.esi * 4;  // 001E046F lea eax, [ecx+esi*4]
    c.esi = R32(c.eax);  // 001E0472 mov esi, [eax]
    Push(c, 0x41F00000u);  // 001E0474 push 0x41F00000
    CallAt(c, R32(0x922230u), 0x001E047F);  // 001E0479 call [0x00922230]
    FstpF(c, c.esp + 0xC0u);  // 001E047F fstp [esp+0xC0]
    Push(c, 0x41F00000u);  // 001E0486 push 0x41F00000
    CallAt(c, R32(0x922230u), 0x001E0491);  // 001E048B call [0x00922230]
    FstpF(c, c.esp + 0x68u);  // 001E0491 fstp [esp+0x68]
    Push(c, 0x42200000u);  // 001E0495 push 0x42200000
    CallAt(c, R32(0x922230u), 0x001E04A0);  // 001E049A call [0x00922230]
    LoadSS(c, 1, R32(0x83EF10u));  // 001E04A0 movss xmm1, dword ptr [0x0083EF10]
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 001E04A8 movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 001E04AE subss xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x83EB3Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 001E04B2 fsub [0x0083EB3C]
    W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 001E04B8 movss [esp+0x128], xmm0
    LoadSS(c, 0, R32(c.esp + 0xC8u));  // 001E04C1 movss xmm0, dword ptr [esp+0xC8]
    c.edx = c.esp + 0x1ECu;  // 001E04CA lea edx, [esp+0x1EC]
    FstpF(c, c.esp + 0xDCu);  // 001E04D1 fstp [esp+0xDC]
    Push(c, c.esi);  // 001E04D8 push esi
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 001E04D9 subss xmm0, xmm1
    Push(c, c.edx);  // 001E04DD push edx
    W32(c.esp + 0x134u, c.xmm[0].u[0]);  // 001E04DE movss [esp+0x134], xmm0
    CallAt(c, R32(0x922B20u), 0x001E04ED);  // 001E04E7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001E04ED mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001E04EF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001E04F2 mov eax, [eax+0x08]
    c.esi = R32(c.esp + 0x4Cu);  // 001E04F5 mov esi, [esp+0x4C]
    W32(c.esp + 0x11Cu, c.ecx);  // 001E04F9 mov [esp+0x11C], ecx
    LoadSS(c, 2, R32(c.esp + 0x11Cu));  // 001E0500 movss xmm2, dword ptr [esp+0x11C]
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esp + 0x130u);  // 001E0509 addss xmm2, [esp+0x130]
    W32(c.esp + 0x120u, c.edx);  // 001E0512 mov [esp+0x120], edx
    LoadSS(c, 1, R32(c.esp + 0x120u));  // 001E0519 movss xmm1, dword ptr [esp+0x120]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x134u);  // 001E0522 addss xmm1, [esp+0x134]
    c.esp = c.esp + 0x8u;  // 001E052B add esp, 0x08
    W32(c.esp + 0x11Cu, c.eax);  // 001E052E mov [esp+0x11C], eax
    LoadSS(c, 0, R32(c.esp + 0x11Cu));  // 001E0535 movss xmm0, dword ptr [esp+0x11C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0xDCu);  // 001E053E addss xmm0, [esp+0xDC]
    W32(c.esp + 0x100u, c.xmm[2].u[0]);  // 001E0547 movss [esp+0x100], xmm2
    c.edx = R32(c.esp + 0x100u);  // 001E0550 mov edx, [esp+0x100]
    c.ecx = c.esp;  // 001E0557 mov ecx, esp
    W32(c.ecx, c.edx);  // 001E0559 mov [ecx], edx
    W32(c.esp + 0x104u, c.xmm[1].u[0]);  // 001E055B movss [esp+0x104], xmm1
    c.eax = R32(c.esp + 0x104u);  // 001E0564 mov eax, [esp+0x104]
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 001E056B movss [esp+0x108], xmm0
    c.edx = R32(c.esp + 0x108u);  // 001E0574 mov edx, [esp+0x108]
    W32(c.ecx + 0x4u, c.eax);  // 001E057B mov [ecx+0x04], eax
    Push(c, c.esi);  // 001E057E push esi
    W32(c.ecx + 0x8u, c.edx);  // 001E057F mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x001E0588);  // 001E0582 call [0x00922B24]
    Push(c, c.esi);  // 001E0588 push esi
    Push(c, c.edi);  // 001E0589 push edi
    CallAt(c, R32(0x922590u), 0x001E0590);  // 001E058A call [0x00922590]
    c.eax = R32(c.esp + 0x34u);  // 001E0590 mov eax, [esp+0x34]
    Push(c, c.eax);  // 001E0594 push eax
    CallAt(c, 0x0011DB20, 0x001E059A);  // 001E0595 call 0x0011DB20
    c.esi = c.eax;  // 001E059A mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 001E059C add esp, 0x1C
    if (c.esi == c.ebx) {  // 001E05A1 jnz 0x001E05A8
        c.esi = 0x922E94u;  // 001E05A3 mov esi, 0x922E94
    }
    Push(c, 0xC51219A9u);  // 001E05A8 push 0xC51219A9
    c.ecx = c.esi;  // 001E05AD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E05B4);  // 001E05AF call 0x0011DB70
    if (c.eax == c.ebx) {  // 001E05B6 jnz 0x001E05C5
        Push(c, c.ebx);  // 001E05B8 push ebx
        Push(c, 0xC51219A9u);  // 001E05B9 push 0xC51219A9
        c.ecx = c.esi;  // 001E05BE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E05C5);  // 001E05C0 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x38u);  // 001E05C5 mov ecx, [esp+0x38]
    Push(c, 0x3F800000u);  // 001E05C9 push 0x3F800000
    W32(c.eax, c.ecx);  // 001E05CE mov [eax], ecx
    CallAt(c, R32(0x922230u), 0x001E05D6);  // 001E05D0 call [0x00922230]
    FstpF(c, c.esp);  // 001E05D6 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x001E05DE);  // 001E05D9 call 0x0011E4F0
    c.eax = R32(c.esp + 0x50u);  // 001E05DE mov eax, [esp+0x50]
    c.esp = c.esp + 0x4u;  // 001E05E2 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x248u, uint8_t(0x8u));  // 001E05E7 mov byte ptr [esp+0x248], 0x08
    if (ua == ub) goto loc_001E0390;  // 001E05EF jz 0x001E0390
    Push(c, c.eax);  // 001E05F5 push eax
    CallAt(c, 0x002F5E10, 0x001E05FB);  // 001E05F6 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001E05FB add esp, 0x04
    goto loc_001E0390;  // 001E05FE jmp 0x001E0390
loc_001E0603:
    c.edx = c.esp + 0x14u;  // 001E0603 lea edx, [esp+0x14]
    Push(c, 0x825D0Cu);  // 001E0607 push 0x825D0C
    Push(c, c.edx);  // 001E060C push edx
    CallAt(c, 0x0011D890, 0x001E0612);  // 001E060D call 0x0011D890
    c.eax = R32(c.eax);  // 001E0612 mov eax, [eax]
    Push(c, c.eax);  // 001E0614 push eax
    Push(c, c.edi);  // 001E0615 push edi
    CallAt(c, R32(0x9221A4u), 0x001E061C);  // 001E0616 call [0x009221A4]
    Push(c, c.edi);  // 001E061C push edi
    CallAt(c, 0x0011DB20, 0x001E0622);  // 001E061D call 0x0011DB20
    c.esi = c.eax;  // 001E0622 mov esi, eax
    c.esp = c.esp + 0x14u;  // 001E0624 add esp, 0x14
    if (c.esi == c.ebx) {  // 001E0629 jnz 0x001E0630
        c.esi = 0x922E94u;  // 001E062B mov esi, 0x922E94
    }
    Push(c, 0x1B227u);  // 001E0630 push 0x1B227
    c.ecx = c.esi;  // 001E0635 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E063C);  // 001E0637 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_001E06A3;  // 001E063E jnz 0x001E06A3
    LoadSS(c, 0, R32(0x922EB8u));  // 001E0640 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x4u);  // 001E0648 push 0x04
    Push(c, 0xCu);  // 001E064A push 0x0C
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 001E064C movss [esp+0xEC], xmm0
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 001E0655 movss [esp+0xF0], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 001E065E movss [esp+0xF4], xmm0
    CallAt(c, 0x002FB3D0, 0x001E066C);  // 001E0667 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 001E066C add esp, 0x08
    if (c.eax != c.ebx) {  // 001E0671 jz 0x001E0694
        c.edx = R32(c.esp + 0xE4u);  // 001E0673 mov edx, [esp+0xE4]
        c.ecx = c.eax;  // 001E067A mov ecx, eax
        W32(c.ecx, c.edx);  // 001E067C mov [ecx], edx
        c.edx = R32(c.esp + 0xE8u);  // 001E067E mov edx, [esp+0xE8]
        W32(c.ecx + 0x4u, c.edx);  // 001E0685 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0xECu);  // 001E0688 mov edx, [esp+0xEC]
        W32(c.ecx + 0x8u, c.edx);  // 001E068F mov [ecx+0x08], edx
        goto loc_001E0696;  // 001E0692 jmp 0x001E0696
    }
    c.eax = 0u;  // 001E0694 xor eax, eax
loc_001E0696:
    Push(c, c.eax);  // 001E0696 push eax
    Push(c, 0x1B227u);  // 001E0697 push 0x1B227
    c.ecx = c.esi;  // 001E069C mov ecx, esi
    CallAt(c, 0x0011EA10, 0x001E06A3);  // 001E069E call 0x0011EA10
loc_001E06A3:
    c.eax = R32(c.eax);  // 001E06A3 mov eax, [eax]
    Push(c, c.eax);  // 001E06A5 push eax
    Push(c, c.ebp);  // 001E06A6 push ebp
    CallAt(c, R32(0x922684u), 0x001E06AD);  // 001E06A7 call [0x00922684]
    c.eax = R32(0x922EF8u);  // 001E06AD mov eax, [0x00922EF8]
    c.ecx = R32(c.eax + 0x14Cu);  // 001E06B2 mov ecx, [eax+0x14C]
    c.edx = c.ecx;  // 001E06B8 mov edx, ecx
    Push(c, c.edx);  // 001E06BA push edx
    Push(c, c.ebp);  // 001E06BB push ebp
    W32(c.esp + 0x124u, c.ecx);  // 001E06BC mov [esp+0x124], ecx
    CallAt(c, R32(0x922DF4u), 0x001E06C9);  // 001E06C3 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 001E06C9 add esp, 0x10
    Push(c, 0x83AD18u);  // 001E06CC push 0x83AD18
    Push(c, c.ecx);  // 001E06D1 push ecx
    c.eax = c.esp;  // 001E06D2 mov eax, esp
    W32(c.esp + 0xC8u, c.esp);  // 001E06D4 mov [esp+0xC8], esp
    W32(c.eax, c.ebp);  // 001E06DB mov [eax], ebp
    CallAt(c, 0x0011E750, 0x001E06E2);  // 001E06DD call 0x0011E750
    Push(c, c.edi);  // 001E06E2 push edi
    Push(c, c.ebp);  // 001E06E3 push ebp
    CallAt(c, R32(0x92272Cu), 0x001E06EA);  // 001E06E4 call [0x0092272C]
    Push(c, c.edi);  // 001E06EA push edi
    CallAt(c, 0x0011DB20, 0x001E06F0);  // 001E06EB call 0x0011DB20
    c.esi = c.eax;  // 001E06F0 mov esi, eax
    c.esp = c.esp + 0x14u;  // 001E06F2 add esp, 0x14
    if (c.esi == c.ebx) {  // 001E06F7 jnz 0x001E06FE
        c.esi = 0x922E94u;  // 001E06F9 mov esi, 0x922E94
    }
    Push(c, 0x19A3D654u);  // 001E06FE push 0x19A3D654
    c.ecx = c.esi;  // 001E0703 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E070A);  // 001E0705 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001E070C jnz 0x001E072E
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001E070E mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xC8u, uint8_t((c.eax & 0xFF)));  // 001E0713 mov byte ptr [esp+0xC8], al
        c.ecx = R32(c.esp + 0xC8u);  // 001E071A mov ecx, [esp+0xC8]
        Push(c, c.ecx);  // 001E0721 push ecx
        Push(c, 0x19A3D654u);  // 001E0722 push 0x19A3D654
        c.ecx = c.esi;  // 001E0727 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E072E);  // 001E0729 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 001E0731 jz 0x001E0811
        Push(c, 0xAD76F051u);  // 001E0737 push 0xAD76F051
        Push(c, c.edi);  // 001E073C push edi
        CallAt(c, R32(0x922584u), 0x001E0743);  // 001E073D call [0x00922584]
        Push(c, c.edi);  // 001E0743 push edi
        CallAt(c, R32(0x922594u), 0x001E074A);  // 001E0744 call [0x00922594]
        Push(c, c.edi);  // 001E074A push edi
        CallAt(c, 0x0011DB20, 0x001E0750);  // 001E074B call 0x0011DB20
        c.esi = c.eax;  // 001E0750 mov esi, eax
        c.esp = c.esp + 0x10u;  // 001E0752 add esp, 0x10
        if (c.esi == c.ebx) {  // 001E0757 jnz 0x001E075E
            c.esi = 0x922E94u;  // 001E0759 mov esi, 0x922E94
        }
        Push(c, 0x19A3D654u);  // 001E075E push 0x19A3D654
        c.ecx = c.esi;  // 001E0763 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001E076A);  // 001E0765 call 0x0011DB70
        if (c.eax == c.ebx) {  // 001E076C jnz 0x001E0789
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 001E076E mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0x58u, uint8_t((c.edx & 0xFF)));  // 001E0774 mov byte ptr [esp+0x58], dl
            c.eax = R32(c.esp + 0x58u);  // 001E0778 mov eax, [esp+0x58]
            Push(c, c.eax);  // 001E077C push eax
            Push(c, 0x19A3D654u);  // 001E077D push 0x19A3D654
            c.ecx = c.esi;  // 001E0782 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001E0789);  // 001E0784 call 0x0011EA10
        }
        c.ecx = R32(c.esp + 0x1Cu);  // 001E0789 mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 001E078D push ecx
        W8(c.eax, uint8_t(0x0u));  // 001E078E mov byte ptr [eax], 0x00
        CallAt(c, 0x0011DB20, 0x001E0796);  // 001E0791 call 0x0011DB20
        c.esi = c.eax;  // 001E0796 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001E0798 add esp, 0x04
        if (c.esi == c.ebx) {  // 001E079D jnz 0x001E07A4
            c.esi = 0x922E94u;  // 001E079F mov esi, 0x922E94
        }
        Push(c, 0xC51219A9u);  // 001E07A4 push 0xC51219A9
        c.ecx = c.esi;  // 001E07A9 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001E07B0);  // 001E07AB call 0x0011DB70
        if (c.eax == c.ebx) {  // 001E07B2 jnz 0x001E07C1
            Push(c, c.ebx);  // 001E07B4 push ebx
            Push(c, 0xC51219A9u);  // 001E07B5 push 0xC51219A9
            c.ecx = c.esi;  // 001E07BA mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001E07C1);  // 001E07BC call 0x0011EA10
        }
        c.ecx = R32(c.esp + 0x1Cu);  // 001E07C1 mov ecx, [esp+0x1C]
        c.xmm[0] = X86Xmm{};  // 001E07C5 xorps xmm0, xmm0
        W32(c.eax, c.ecx);  // 001E07C8 mov [eax], ecx
        c.esp = c.esp - 0xCu;  // 001E07CA sub esp, 0x0C
        W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 001E07CD movss [esp+0xE0], xmm0
        c.eax = R32(c.esp + 0xE0u);  // 001E07D6 mov eax, [esp+0xE0]
        c.edx = c.esp;  // 001E07DD mov edx, esp
        W32(c.edx, c.eax);  // 001E07DF mov [edx], eax
        W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 001E07E1 movss [esp+0xE4], xmm0
        c.eax = R32(c.esp + 0xE4u);  // 001E07EA mov eax, [esp+0xE4]
        W32(c.edx + 0x4u, c.eax);  // 001E07F1 mov [edx+0x04], eax
        W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 001E07F4 movss [esp+0xE8], xmm0
        c.eax = R32(c.esp + 0xE8u);  // 001E07FD mov eax, [esp+0xE8]
        Push(c, c.ecx);  // 001E0804 push ecx
        W32(c.edx + 0x8u, c.eax);  // 001E0805 mov [edx+0x08], eax
        CallAt(c, R32(0x922B24u), 0x001E080E);  // 001E0808 call [0x00922B24]
        c.esp = c.esp + 0x10u;  // 001E080E add esp, 0x10
    }
    c.ecx = R32(0x922EF8u);  // 001E0811 mov ecx, [0x00922EF8]
    c.edx = R32(c.ecx + 0x190u);  // 001E0817 mov edx, [ecx+0x190]
    Push(c, c.edx);  // 001E081D push edx
    CallAt(c, R32(0x922214u), 0x001E0824);  // 001E081E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001E0824 add esp, 0x04
    if (c.eax == 0) goto loc_001E0853;  // 001E0829 jz 0x001E0853
    goto loc_001E0830;  // 001E082B jmp 0x001E0830
loc_001E0830:
    Push(c, 0x3E4CCCCDu);  // 001E0830 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001E083A);  // 001E0835 call 0x0011E4F0
    c.eax = R32(0x922EF8u);  // 001E083A mov eax, [0x00922EF8]
    c.ecx = R32(c.eax + 0x190u);  // 001E083F mov ecx, [eax+0x190]
    Push(c, c.ecx);  // 001E0845 push ecx
    CallAt(c, R32(0x922214u), 0x001E084C);  // 001E0846 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 001E084C add esp, 0x08
    if (c.eax != 0) goto loc_001E0830;  // 001E0851 jnz 0x001E0830
loc_001E0853:
    Push(c, 0x3E4CCCCDu);  // 001E0853 push 0x3E4CCCCD
    CallAt(c, R32(0x922230u), 0x001E085E);  // 001E0858 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB58u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 001E085E fadd [0x0083EB58]
    FstpF(c, c.esp);  // 001E0864 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x001E086C);  // 001E0867 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001E086C add esp, 0x04
    goto loc_001E0090;  // 001E086F jmp 0x001E0090
}

// BroScr_HangarChainAIThink (001BC7C0): (an AI chain) script thread of a hangar chain for the player's side: while its actors live, looks for the spot nearest to the front, sends them on when the enemies near it are gone, waits for them and drops the spot behind
void BroScr_HangarChainAIThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 001BC7C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001BC7C6 push 0xFFFFFFFF
    Push(c, 0x371210u);  // 001BC7C8 push 0x371210
    Push(c, c.eax);  // 001BC7CD push eax
    c.eax = R32(0x922EF8u);  // 001BC7CE mov eax, [0x00922EF8]
    W32(c.fs_base, c.esp);  // 001BC7D3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x184u;  // 001BC7DA sub esp, 0x184
    Push(c, c.ebx);  // 001BC7E0 push ebx
    Push(c, c.ebp);  // 001BC7E1 push ebp
    Push(c, c.esi);  // 001BC7E2 push esi
    c.esi = 0u;  // 001BC7E3 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 001BC7E7 push edi
    if (ua != ub) {  // 001BC7E8 jz 0x001BC7EF
        c.eax = c.eax + 0x4u;  // 001BC7EA add eax, 0x04
        goto loc_001BC7F1;  // 001BC7ED jmp 0x001BC7F1
    }
    c.eax = 0u;  // 001BC7EF xor eax, eax
loc_001BC7F1:
    c.eax = R32(c.eax);  // 001BC7F1 mov eax, [eax]
    Push(c, 0x11066C4u);  // 001BC7F3 push 0x11066C4
    Push(c, c.eax);  // 001BC7F8 push eax
    CallAt(c, R32(0x922188u), 0x001BC7FF);  // 001BC7F9 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001BC7FF add esp, 0x08
    W32(c.esp + 0x24u, c.esi);  // 001BC802 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 001BC806 mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.esi);  // 001BC80A mov [esp+0x2C], esi
    W32(c.esp + 0x19Cu, c.esi);  // 001BC80E mov [esp+0x19C], esi
    W32(c.esp + 0x14u, c.esi);  // 001BC815 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.esi);  // 001BC819 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 001BC81D mov [esp+0x1C], esi
    W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BC821 mov byte ptr [esp+0x19C], 0x01
    c.esp = c.esp;  // 001BC829 lea esp, [esp]
loc_001BC830:
    c.ebx = R32(c.esp + 0x1A4u);  // 001BC830 mov ebx, [esp+0x1A4]
    Push(c, c.ebx);  // 001BC837 push ebx
    CallAt(c, 0x0011DB20, 0x001BC83D);  // 001BC838 call 0x0011DB20
    c.esi = c.eax;  // 001BC83D mov esi, eax
    c.ebp = 0u;  // 001BC83F xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 001BC841 add esp, 0x04
    if (c.esi == c.ebp) {  // 001BC846 jnz 0x001BC84D
        c.esi = 0x922E94u;  // 001BC848 mov esi, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001BC84D push 0x605894E
    c.ecx = c.esi;  // 001BC852 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BC859);  // 001BC854 call 0x0011DB70
    if (c.eax != c.ebp) goto loc_001BC8A0;  // 001BC85B jnz 0x001BC8A0
    W32(c.esp + 0x11Cu, c.ebp);  // 001BC85D mov [esp+0x11C], ebp
    W32(c.esp + 0x120u, c.ebp);  // 001BC864 mov [esp+0x120], ebp
    W32(c.esp + 0x124u, c.ebp);  // 001BC86B mov [esp+0x124], ebp
    c.eax = c.esp + 0x11Cu;  // 001BC872 lea eax, [esp+0x11C]
    Push(c, c.eax);  // 001BC879 push eax
    Push(c, 0x605894Eu);  // 001BC87A push 0x605894E
    c.ecx = c.esi;  // 001BC87F mov ecx, esi
    W8(c.esp + 0x1A4u, uint8_t(0x2u));  // 001BC881 mov byte ptr [esp+0x1A4], 0x02
    CallAt(c, 0x0045CC80, 0x001BC88E);  // 001BC889 call 0x0045CC80
    W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BC88E mov byte ptr [esp+0x19C], 0x01
    goto loc_001BC8A0;  // 001BC896 jmp 0x001BC8A0
loc_001BC8A0:
    c.eax = R32(c.eax);  // 001BC8A0 mov eax, [eax]
    if (int32_t(R32(c.eax + 0x8u)) <= int32_t(0x1u)) goto loc_001BDED6;  // 001BC8A6 jle 0x001BDED6
    Push(c, 0x40A00000u);  // 001BC8AC push 0x40A00000
    Push(c, 0x40400000u);  // 001BC8B1 push 0x40400000
    CallAt(c, R32(0x922238u), 0x001BC8BC);  // 001BC8B6 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 001BC8BC fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 001BC8C0 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x001BC8C8);  // 001BC8C3 call 0x0011E4F0
    Push(c, c.ebx);  // 001BC8C8 push ebx
    CallAt(c, 0x0011DB20, 0x001BC8CE);  // 001BC8C9 call 0x0011DB20
    c.esi = c.eax;  // 001BC8CE mov esi, eax
    c.esp = c.esp + 0x8u;  // 001BC8D0 add esp, 0x08
    if (c.esi == c.ebp) {  // 001BC8D5 jnz 0x001BC8DC
        c.esi = 0x922E94u;  // 001BC8D7 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BC8DC push 0x8969D6D6
    c.ecx = c.esi;  // 001BC8E1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BC8E8);  // 001BC8E3 call 0x0011DB70
    if (c.eax == c.ebp) {  // 001BC8EA jnz 0x001BC925
        W32(c.esp + 0x164u, c.ebp);  // 001BC8EC mov [esp+0x164], ebp
        W32(c.esp + 0x168u, c.ebp);  // 001BC8F3 mov [esp+0x168], ebp
        W32(c.esp + 0x16Cu, c.ebp);  // 001BC8FA mov [esp+0x16C], ebp
        c.ecx = c.esp + 0x164u;  // 001BC901 lea ecx, [esp+0x164]
        Push(c, c.ecx);  // 001BC908 push ecx
        Push(c, 0x8969D6D6u);  // 001BC909 push 0x8969D6D6
        c.ecx = c.esi;  // 001BC90E mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x3u));  // 001BC910 mov byte ptr [esp+0x1A4], 0x03
        CallAt(c, 0x0045CC80, 0x001BC91D);  // 001BC918 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BC91D mov byte ptr [esp+0x19C], 0x01
    }
    c.eax = R32(c.eax);  // 001BC925 mov eax, [eax]
    if (R32(c.eax + 0x8u) == c.ebp) goto loc_001BC830;  // 001BC92A jz 0x001BC830
    Push(c, c.ebx);  // 001BC930 push ebx
    CallAt(c, 0x0011DB20, 0x001BC936);  // 001BC931 call 0x0011DB20
    c.esi = c.eax;  // 001BC936 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BC938 add esp, 0x04
    if (c.esi == c.ebp) {  // 001BC93D jnz 0x001BC944
        c.esi = 0x922E94u;  // 001BC93F mov esi, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001BC944 push 0x605894E
    c.ecx = c.esi;  // 001BC949 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BC950);  // 001BC94B call 0x0011DB70
    if (c.eax == c.ebp) {  // 001BC952 jnz 0x001BC981
        W32(c.esp + 0x74u, c.ebp);  // 001BC954 mov [esp+0x74], ebp
        W32(c.esp + 0x78u, c.ebp);  // 001BC958 mov [esp+0x78], ebp
        W32(c.esp + 0x7Cu, c.ebp);  // 001BC95C mov [esp+0x7C], ebp
        c.edx = c.esp + 0x74u;  // 001BC960 lea edx, [esp+0x74]
        Push(c, c.edx);  // 001BC964 push edx
        Push(c, 0x605894Eu);  // 001BC965 push 0x605894E
        c.ecx = c.esi;  // 001BC96A mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x4u));  // 001BC96C mov byte ptr [esp+0x1A4], 0x04
        CallAt(c, 0x0045CC80, 0x001BC979);  // 001BC974 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BC979 mov byte ptr [esp+0x19C], 0x01
    }
    c.esi = R32(c.eax);  // 001BC981 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 001BC986 jnbe 0x001BC993
        Push(c, 0x4u);  // 001BC988 push 0x04
        Push(c, 0x1u);  // 001BC98A push 0x01
        c.ecx = c.esi;  // 001BC98C mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BC993);  // 001BC98E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001BC993 mov esi, [esi]
    c.esi = R32(c.esi);  // 001BC995 mov esi, [esi]
    Push(c, c.esi);  // 001BC997 push esi
    CallAt(c, R32(0x922214u), 0x001BC99E);  // 001BC998 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001BC99E add esp, 0x04
    if (c.eax == 0) goto loc_001BCB6F;  // 001BC9A3 jz 0x001BCB6F
    Push(c, c.esi);  // 001BC9A9 push esi
    CallAt(c, 0x0011DB20, 0x001BC9AF);  // 001BC9AA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BC9AF add esp, 0x04
    if (c.eax == c.ebp) goto loc_001BCB6F;  // 001BC9B4 jz 0x001BCB6F
    Push(c, 0x2266F963u);  // 001BC9BA push 0x2266F963
    c.ecx = c.eax;  // 001BC9BF mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001BC9C6);  // 001BC9C1 call 0x0011DB70
    ua = c.eax; ub = c.ebp;
    c.ecx = R32(0x922EC0u);  // 001BC9C8 mov ecx, [0x00922EC0]
    if (ua != ub) {  // 001BC9CE jz 0x001BC9D4
        c.eax = R32(c.eax);  // 001BC9D0 mov eax, [eax]
        goto loc_001BC9D6;  // 001BC9D2 jmp 0x001BC9D6
    }
    c.eax = c.ecx;  // 001BC9D4 mov eax, ecx
loc_001BC9D6:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001BC9D8 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001BCB6F;  // 001BC9DD jz 0x001BCB6F
    Push(c, c.ebx);  // 001BC9E3 push ebx
    CallAt(c, 0x0011DB20, 0x001BC9E9);  // 001BC9E4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BC9E9 add esp, 0x04
    if (c.eax == c.ebp) {  // 001BC9EE jnz 0x001BC9F5
        c.eax = 0x922E94u;  // 001BC9F0 mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001BC9F5 push 0x605894E
    c.ecx = c.eax;  // 001BC9FA mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BCA01);  // 001BC9FC call 0x0045CD50
    c.esi = c.eax;  // 001BCA01 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 001BCA06 jnbe 0x001BCA13
        Push(c, 0x4u);  // 001BCA08 push 0x04
        Push(c, 0x1u);  // 001BCA0A push 0x01
        c.ecx = c.esi;  // 001BCA0C mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BCA13);  // 001BCA0E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001BCA13 mov esi, [esi]
    c.esi = R32(c.esi);  // 001BCA15 mov esi, [esi]
    Push(c, c.esi);  // 001BCA17 push esi
    CallAt(c, 0x0011DB20, 0x001BCA1D);  // 001BCA18 call 0x0011DB20
    c.esi = c.eax;  // 001BCA1D mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BCA1F add esp, 0x04
    if (c.esi == c.ebp) {  // 001BCA24 jnz 0x001BCA2B
        c.esi = 0x922E94u;  // 001BCA26 mov esi, 0x922E94
    }
    Push(c, 0x2266F963u);  // 001BCA2B push 0x2266F963
    c.ecx = c.esi;  // 001BCA30 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BCA37);  // 001BCA32 call 0x0011DB70
    if (c.eax == c.ebp) {  // 001BCA39 jnz 0x001BCA4D
        c.eax = R32(0x922EC0u);  // 001BCA3B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001BCA40 push eax
        Push(c, 0x2266F963u);  // 001BCA41 push 0x2266F963
        c.ecx = c.esi;  // 001BCA46 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BCA4D);  // 001BCA48 call 0x0011EA10
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001BCA4D cvtsi2ss xmm0, [eax]
    if (c.xmm[0].f[0] > F(0x7E5BF0u)) {  // 001BCA58 jbe 0x001BCA61
        c.eax = 0x1u;  // 001BCA5A mov eax, 0x01
        goto loc_001BCA63;  // 001BCA5F jmp 0x001BCA63
    }
    c.eax = 0u;  // 001BCA61 xor eax, eax
loc_001BCA63:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001BCA63 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001BCA6E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001BCB6F;  // 001BCA72 jnp 0x001BCB6F
    Push(c, c.ebx);  // 001BCA78 push ebx
    CallAt(c, 0x0011DB20, 0x001BCA7E);  // 001BCA79 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BCA7E add esp, 0x04
    if (c.eax == c.ebp) {  // 001BCA83 jnz 0x001BCA8A
        c.eax = 0x922E94u;  // 001BCA85 mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001BCA8A push 0x605894E
    c.ecx = c.eax;  // 001BCA8F mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BCA96);  // 001BCA91 call 0x0045CD50
    c.esi = c.eax;  // 001BCA96 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 001BCA9B jnbe 0x001BCAA8
        Push(c, 0x4u);  // 001BCA9D push 0x04
        Push(c, 0x1u);  // 001BCA9F push 0x01
        c.ecx = c.esi;  // 001BCAA1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BCAA8);  // 001BCAA3 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001BCAA8 mov esi, [esi]
    c.esi = R32(c.esi);  // 001BCAAA mov esi, [esi]
    Push(c, c.esi);  // 001BCAAC push esi
    CallAt(c, 0x0011DB20, 0x001BCAB2);  // 001BCAAD call 0x0011DB20
    c.esi = c.eax;  // 001BCAB2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BCAB4 add esp, 0x04
    if (c.esi == c.ebp) {  // 001BCAB9 jnz 0x001BCAC0
        c.esi = 0x922E94u;  // 001BCABB mov esi, 0x922E94
    }
    Push(c, 0x2266F963u);  // 001BCAC0 push 0x2266F963
    c.ecx = c.esi;  // 001BCAC5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BCACC);  // 001BCAC7 call 0x0011DB70
    c.edi = c.eax;  // 001BCACC mov edi, eax
    if (c.edi == c.ebp) {  // 001BCAD0 jnz 0x001BCAE6
        c.eax = R32(0x922EC0u);  // 001BCAD2 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001BCAD7 push eax
        Push(c, 0x2266F963u);  // 001BCAD8 push 0x2266F963
        c.ecx = c.esi;  // 001BCADD mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BCAE4);  // 001BCADF call 0x0011EA10
        c.edi = c.eax;  // 001BCAE4 mov edi, eax
    }
    Push(c, c.ebx);  // 001BCAE6 push ebx
    CallAt(c, 0x0011DB20, 0x001BCAEC);  // 001BCAE7 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BCAEC add esp, 0x04
    if (c.eax == c.ebp) {  // 001BCAF1 jnz 0x001BCAF8
        c.eax = 0x922E94u;  // 001BCAF3 mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001BCAF8 push 0x605894E
    c.ecx = c.eax;  // 001BCAFD mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BCB04);  // 001BCAFF call 0x0045CD50
    c.esi = c.eax;  // 001BCB04 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 001BCB09 jnbe 0x001BCB16
        Push(c, 0x4u);  // 001BCB0B push 0x04
        Push(c, 0x1u);  // 001BCB0D push 0x01
        c.ecx = c.esi;  // 001BCB0F mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BCB16);  // 001BCB11 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001BCB16 mov esi, [esi]
    c.esi = R32(c.esi);  // 001BCB18 mov esi, [esi]
    Push(c, c.esi);  // 001BCB1A push esi
    CallAt(c, 0x0011DB20, 0x001BCB20);  // 001BCB1B call 0x0011DB20
    c.esi = c.eax;  // 001BCB20 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BCB22 add esp, 0x04
    if (c.esi == c.ebp) {  // 001BCB27 jnz 0x001BCB2E
        c.esi = 0x922E94u;  // 001BCB29 mov esi, 0x922E94
    }
    Push(c, 0x2266F963u);  // 001BCB2E push 0x2266F963
    c.ecx = c.esi;  // 001BCB33 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BCB3A);  // 001BCB35 call 0x0011DB70
    if (c.eax == c.ebp) {  // 001BCB3C jnz 0x001BCB50
        c.eax = R32(0x922EC0u);  // 001BCB3E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001BCB43 push eax
        Push(c, 0x2266F963u);  // 001BCB44 push 0x2266F963
        c.ecx = c.esi;  // 001BCB49 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BCB50);  // 001BCB4B call 0x0011EA10
    }
    c.ecx = R32(c.edi);  // 001BCB50 mov ecx, [edi]
    c.eax = R32(c.eax);  // 001BCB52 mov eax, [eax]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 001BCB54 imul eax, ecx
    if (c.eax != R32(0x922EC0u)) {  // 001BCB5D jz 0x001BCB65
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 001BCB5F cvtsi2ss xmm0, eax
        goto loc_001BCB88;  // 001BCB63 jmp 0x001BCB88
    }
    LoadSS(c, 0, R32(0x922EACu));  // 001BCB65 movss xmm0, dword ptr [0x00922EAC]
    goto loc_001BCB88;  // 001BCB6D jmp 0x001BCB88
loc_001BCB6F:
    c.eax = R32(0x8CD774u);  // 001BCB6F mov eax, [0x008CD774]
    W32(c.esp + 0x10u, c.eax);  // 001BCB74 mov [esp+0x10], eax
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 001BCB78 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 001BCB7E mov [esp+0x20], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 001BCB82 mulss xmm0, [esp+0x20]
loc_001BCB88:
    Push(c, c.ebp);  // 001BCB88 push ebp
    Push(c, c.ebp);  // 001BCB89 push ebp
    c.ecx = c.esp + 0x1Cu;  // 001BCB8A lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001BCB8E movss [esp+0x38], xmm0
    CallAt(c, 0x00015A90, 0x001BCB99);  // 001BCB94 call 0x00015A90
    c.ebx = 0u;  // 001BCB99 xor ebx, ebx
    c.edi = 0x1u;  // 001BCB9B mov edi, 0x01
loc_001BCBA0:
    c.eax = R32(c.esp + 0x1A4u);  // 001BCBA0 mov eax, [esp+0x1A4]
    Push(c, c.eax);  // 001BCBA7 push eax
    CallAt(c, 0x0011DB20, 0x001BCBAD);  // 001BCBA8 call 0x0011DB20
    c.esi = c.eax;  // 001BCBAD mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BCBAF add esp, 0x04
    if (c.esi == c.ebp) {  // 001BCBB4 jnz 0x001BCBBB
        c.esi = 0x922E94u;  // 001BCBB6 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BCBBB push 0x8969D6D6
    c.ecx = c.esi;  // 001BCBC0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BCBC7);  // 001BCBC2 call 0x0011DB70
    if (c.eax == c.ebp) {  // 001BCBC9 jnz 0x001BCC04
        W32(c.esp + 0x104u, c.ebp);  // 001BCBCB mov [esp+0x104], ebp
        W32(c.esp + 0x108u, c.ebp);  // 001BCBD2 mov [esp+0x108], ebp
        W32(c.esp + 0x10Cu, c.ebp);  // 001BCBD9 mov [esp+0x10C], ebp
        c.ecx = c.esp + 0x104u;  // 001BCBE0 lea ecx, [esp+0x104]
        Push(c, c.ecx);  // 001BCBE7 push ecx
        Push(c, 0x8969D6D6u);  // 001BCBE8 push 0x8969D6D6
        c.ecx = c.esi;  // 001BCBED mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x5u));  // 001BCBEF mov byte ptr [esp+0x1A4], 0x05
        CallAt(c, 0x0045CC80, 0x001BCBFC);  // 001BCBF7 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BCBFC mov byte ptr [esp+0x19C], 0x01
    }
    c.eax = R32(c.eax);  // 001BCC04 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 001BCC06 mov eax, [eax+0x08]
    c.ecx = 0u;  // 001BCC09 xor ecx, ecx
    c.edx = c.edi - 0x1u;  // 001BCC0B lea edx, [edi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 001BCC10 setl cl
    c.eax = c.ecx;  // 001BCC13 mov eax, ecx
    if (c.eax == c.ebp) goto loc_001BCE0B;  // 001BCC17 jz 0x001BCE0B
    c.edx = R32(c.esp + 0x1A4u);  // 001BCC1D mov edx, [esp+0x1A4]
    Push(c, c.edx);  // 001BCC24 push edx
    CallAt(c, 0x0011DB20, 0x001BCC2A);  // 001BCC25 call 0x0011DB20
    c.esi = c.eax;  // 001BCC2A mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BCC2C add esp, 0x04
    if (c.esi == c.ebp) {  // 001BCC31 jnz 0x001BCC38
        c.esi = 0x922E94u;  // 001BCC33 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BCC38 push 0x8969D6D6
    c.ecx = c.esi;  // 001BCC3D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BCC44);  // 001BCC3F call 0x0011DB70
    if (c.eax == c.ebp) {  // 001BCC46 jnz 0x001BCC81
        W32(c.esp + 0x8Cu, c.ebp);  // 001BCC48 mov [esp+0x8C], ebp
        W32(c.esp + 0x90u, c.ebp);  // 001BCC4F mov [esp+0x90], ebp
        W32(c.esp + 0x94u, c.ebp);  // 001BCC56 mov [esp+0x94], ebp
        c.eax = c.esp + 0x8Cu;  // 001BCC5D lea eax, [esp+0x8C]
        Push(c, c.eax);  // 001BCC64 push eax
        Push(c, 0x8969D6D6u);  // 001BCC65 push 0x8969D6D6
        c.ecx = c.esi;  // 001BCC6A mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x6u));  // 001BCC6C mov byte ptr [esp+0x1A4], 0x06
        CallAt(c, 0x0045CC80, 0x001BCC79);  // 001BCC74 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BCC79 mov byte ptr [esp+0x19C], 0x01
    }
    c.esi = R32(c.eax);  // 001BCC81 mov esi, [eax]
    c.eax = R32(c.esi + 0x8u);  // 001BCC83 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 001BCC86 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 001BCC8B jb 0x001BCC99
        c.ecx = c.edi + 0x3u;  // 001BCC8D lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 001BCC90 push ecx
        Push(c, c.edi);  // 001BCC91 push edi
        c.ecx = c.esi;  // 001BCC92 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BCC99);  // 001BCC94 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BCC99 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 001BCC9B mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 001BCC9E add eax, ebx
    Push(c, c.edx);  // 001BCCA0 push edx
    CallAt(c, R32(0x922214u), 0x001BCCA7);  // 001BCCA1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001BCCA7 add esp, 0x04
    if (c.eax == 0) goto loc_001BCE00;  // 001BCCAC jz 0x001BCE00
    c.eax = R32(c.esp + 0x1A4u);  // 001BCCB2 mov eax, [esp+0x1A4]
    Push(c, c.eax);  // 001BCCB9 push eax
    CallAt(c, 0x0011DB20, 0x001BCCBF);  // 001BCCBA call 0x0011DB20
    c.esi = c.eax;  // 001BCCBF mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BCCC1 add esp, 0x04
    if (c.esi == 0) {  // 001BCCC6 jnz 0x001BCCCD
        c.esi = 0x922E94u;  // 001BCCC8 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BCCCD push 0x8969D6D6
    c.ecx = c.esi;  // 001BCCD2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BCCD9);  // 001BCCD4 call 0x0011DB70
    if (c.eax == 0) {  // 001BCCDB jnz 0x001BCD16
        W32(c.esp + 0x14Cu, c.eax);  // 001BCCDD mov [esp+0x14C], eax
        W32(c.esp + 0x150u, c.eax);  // 001BCCE4 mov [esp+0x150], eax
        W32(c.esp + 0x154u, c.eax);  // 001BCCEB mov [esp+0x154], eax
        c.ecx = c.esp + 0x14Cu;  // 001BCCF2 lea ecx, [esp+0x14C]
        Push(c, c.ecx);  // 001BCCF9 push ecx
        Push(c, 0x8969D6D6u);  // 001BCCFA push 0x8969D6D6
        c.ecx = c.esi;  // 001BCCFF mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x7u));  // 001BCD01 mov byte ptr [esp+0x1A4], 0x07
        CallAt(c, 0x0045CC80, 0x001BCD0E);  // 001BCD09 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BCD0E mov byte ptr [esp+0x19C], 0x01
    }
    c.esi = R32(c.eax);  // 001BCD16 mov esi, [eax]
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001BCD1B jb 0x001BCD29
        c.edx = c.edi + 0x3u;  // 001BCD1D lea edx, [edi+0x03]
        Push(c, c.edx);  // 001BCD20 push edx
        Push(c, c.edi);  // 001BCD21 push edi
        c.ecx = c.esi;  // 001BCD22 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BCD29);  // 001BCD24 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BCD29 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 001BCD2B add eax, ebx
    c.eax = R32(c.eax);  // 001BCD2D mov eax, [eax]
    Push(c, c.eax);  // 001BCD2F push eax
    CallAt(c, R32(0x922210u), 0x001BCD36);  // 001BCD30 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001BCD36 add esp, 0x04
    if (c.eax == 0) goto loc_001BCE00;  // 001BCD3B jz 0x001BCE00
    c.eax = R32(c.esp + 0x1A4u);  // 001BCD41 mov eax, [esp+0x1A4]
    Push(c, c.eax);  // 001BCD48 push eax
    CallAt(c, 0x0011DB20, 0x001BCD4E);  // 001BCD49 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BCD4E add esp, 0x04
    if (c.eax == 0) {  // 001BCD53 jnz 0x001BCD5A
        c.eax = 0x922E94u;  // 001BCD55 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BCD5A push 0x8969D6D6
    c.ecx = c.eax;  // 001BCD5F mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BCD66);  // 001BCD61 call 0x0045CD50
    c.esi = c.eax;  // 001BCD66 mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001BCD6B jb 0x001BCD79
        c.ecx = c.edi + 0x3u;  // 001BCD6D lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 001BCD70 push ecx
        Push(c, c.edi);  // 001BCD71 push edi
        c.ecx = c.esi;  // 001BCD72 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BCD79);  // 001BCD74 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BCD79 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 001BCD7B add eax, ebx
    c.eax = R32(c.eax);  // 001BCD7D mov eax, [eax]
    Push(c, c.eax);  // 001BCD7F push eax
    CallAt(c, 0x0011DB20, 0x001BCD85);  // 001BCD80 call 0x0011DB20
    c.esi = c.eax;  // 001BCD85 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BCD87 add esp, 0x04
    if (c.esi == 0) {  // 001BCD8C jnz 0x001BCD93
        c.esi = 0x922E94u;  // 001BCD8E mov esi, 0x922E94
    }
    Push(c, 0x94CE2DCBu);  // 001BCD93 push 0x94CE2DCB
    c.ecx = c.esi;  // 001BCD98 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BCD9F);  // 001BCD9A call 0x0011DB70
    if (c.eax == 0) {  // 001BCDA1 jnz 0x001BCDB5
        c.eax = R32(0x922EC0u);  // 001BCDA3 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001BCDA8 push eax
        Push(c, 0x94CE2DCBu);  // 001BCDA9 push 0x94CE2DCB
        c.ecx = c.esi;  // 001BCDAE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BCDB5);  // 001BCDB0 call 0x0011EA10
    }
    if (R32(c.eax) != 0x0u) goto loc_001BCE00;  // 001BCDB8 jnz 0x001BCE00
    c.edx = R32(c.esp + 0x1A4u);  // 001BCDBA mov edx, [esp+0x1A4]
    Push(c, c.edx);  // 001BCDC1 push edx
    CallAt(c, 0x0011DB20, 0x001BCDC7);  // 001BCDC2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BCDC7 add esp, 0x04
    if (c.eax == 0) {  // 001BCDCC jnz 0x001BCDD3
        c.eax = 0x922E94u;  // 001BCDCE mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BCDD3 push 0x8969D6D6
    c.ecx = c.eax;  // 001BCDD8 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BCDDF);  // 001BCDDA call 0x0045CD50
    c.esi = c.eax;  // 001BCDDF mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001BCDE4 jb 0x001BCDF2
        c.eax = c.edi + 0x3u;  // 001BCDE6 lea eax, [edi+0x03]
        Push(c, c.eax);  // 001BCDE9 push eax
        Push(c, c.edi);  // 001BCDEA push edi
        c.ecx = c.esi;  // 001BCDEB mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BCDF2);  // 001BCDED call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BCDF2 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 001BCDF4 add eax, ebx
    Push(c, c.eax);  // 001BCDF6 push eax
    c.ecx = c.esp + 0x18u;  // 001BCDF7 lea ecx, [esp+0x18]
    CallAt(c, 0x00015B50, 0x001BCE00);  // 001BCDFB call 0x00015B50
loc_001BCE00:
    c.edi = c.edi + 1u;  // 001BCE00 inc edi
    c.ebx = c.ebx + 0x4u;  // 001BCE01 add ebx, 0x04
    c.ebp = 0u;  // 001BCE04 xor ebp, ebp
    goto loc_001BCBA0;  // 001BCE06 jmp 0x001BCBA0
loc_001BCE0B:
    c.ebp = R32(c.esp + 0x1Cu);  // 001BCE0B mov ebp, [esp+0x1C]
    c.edx = R32(0x8CD778u);  // 001BCE0F mov edx, [0x008CD778]
    c.eax = 0u;  // 001BCE15 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.edx)) ? 1u : 0u);  // 001BCE19 setnle al
    c.ebx = 0u;  // 001BCE1C xor ebx, ebx
    if (c.eax == c.ebx) goto loc_001BD10B;  // 001BCE20 jz 0x001BD10B
    c.edi = R32(c.esp + 0x1A4u);  // 001BCE26 mov edi, [esp+0x1A4]
    c.eax = 0xCE19D6B0u;  // 001BCE2D mov eax, 0xCE19D6B0
    Push(c, c.eax);  // 001BCE32 push eax
    Push(c, c.ecx);  // 001BCE33 push ecx
    c.eax = c.esp;  // 001BCE34 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001BCE36 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 001BCE3A mov [eax], edi
    CallAt(c, 0x0011E570, 0x001BCE41);  // 001BCE3C call 0x0011E570
    Push(c, c.edi);  // 001BCE41 push edi
    CallAt(c, 0x0011DB20, 0x001BCE47);  // 001BCE42 call 0x0011DB20
    c.esi = c.eax;  // 001BCE47 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001BCE49 add esp, 0x0C
    if (c.esi == c.ebx) {  // 001BCE4E jnz 0x001BCE55
        c.esi = 0x922E94u;  // 001BCE50 mov esi, 0x922E94
    }
    Push(c, 0x14B95ADAu);  // 001BCE55 push 0x14B95ADA
    c.ecx = c.esi;  // 001BCE5A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BCE61);  // 001BCE5C call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BCE63 jnz 0x001BCE80
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001BCE65 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x44u, uint8_t((c.ecx & 0xFF)));  // 001BCE6B mov byte ptr [esp+0x44], cl
        c.edx = R32(c.esp + 0x44u);  // 001BCE6F mov edx, [esp+0x44]
        Push(c, c.edx);  // 001BCE73 push edx
        Push(c, 0x14B95ADAu);  // 001BCE74 push 0x14B95ADA
        c.ecx = c.esi;  // 001BCE79 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BCE80);  // 001BCE7B call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 001BCE80 mov byte ptr [eax], 0x01
    c.edx = R32(0x8CD778u);  // 001BCE83 mov edx, [0x008CD778]
    c.eax = 0u;  // 001BCE89 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.edx)) ? 1u : 0u);  // 001BCE8D setnle al
    if (c.eax == c.ebx) goto loc_001BD0CA;  // 001BCE92 jz 0x001BD0CA
    goto loc_001BCEA0;  // 001BCE98 jmp 0x001BCEA0
loc_001BCEA0:
    c.eax = R32(c.esp + 0x1A4u);  // 001BCEA0 mov eax, [esp+0x1A4]
    Push(c, c.eax);  // 001BCEA7 push eax
    CallAt(c, 0x0011DB20, 0x001BCEAD);  // 001BCEA8 call 0x0011DB20
    c.esi = c.eax;  // 001BCEAD mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BCEAF add esp, 0x04
    if (c.esi == c.ebx) {  // 001BCEB4 jnz 0x001BCEBB
        c.esi = 0x922E94u;  // 001BCEB6 mov esi, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001BCEBB push 0x605894E
    c.ecx = c.esi;  // 001BCEC0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BCEC7);  // 001BCEC2 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BCEC9 jnz 0x001BCF04
        W32(c.esp + 0xA4u, c.ebx);  // 001BCECB mov [esp+0xA4], ebx
        W32(c.esp + 0xA8u, c.ebx);  // 001BCED2 mov [esp+0xA8], ebx
        W32(c.esp + 0xACu, c.ebx);  // 001BCED9 mov [esp+0xAC], ebx
        c.ecx = c.esp + 0xA4u;  // 001BCEE0 lea ecx, [esp+0xA4]
        Push(c, c.ecx);  // 001BCEE7 push ecx
        Push(c, 0x605894Eu);  // 001BCEE8 push 0x605894E
        c.ecx = c.esi;  // 001BCEED mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x8u));  // 001BCEEF mov byte ptr [esp+0x1A4], 0x08
        CallAt(c, 0x0045CC80, 0x001BCEFC);  // 001BCEF7 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BCEFC mov byte ptr [esp+0x19C], 0x01
    }
    c.eax = R32(c.eax);  // 001BCF04 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 001BCF06 mov eax, [eax+0x08]
    c.eax = c.eax - 1u;  // 001BCF09 dec eax
    Push(c, c.eax);  // 001BCF0A push eax
    CallAt(c, R32(0x92222Cu), 0x001BCF11);  // 001BCF0B call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001BCF11 add esp, 0x04
    c.edi = c.eax;  // 001BCF14 mov edi, eax
    c.edi = c.edi + 1u;  // 001BCF16 inc edi
    if (c.ebp <= c.ebx) {  // 001BCF19 jnbe 0x001BCF2C
        Push(c, 0x4u);  // 001BCF1B push 0x04
        Push(c, 0x1u);  // 001BCF1D push 0x01
        c.ecx = c.esp + 0x1Cu;  // 001BCF1F lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x001BCF28);  // 001BCF23 call 0x00015A90
        c.ebp = R32(c.esp + 0x1Cu);  // 001BCF28 mov ebp, [esp+0x1C]
    }
    c.edx = R32(c.esp + 0x14u);  // 001BCF2C mov edx, [esp+0x14]
    c.eax = R32(c.edx);  // 001BCF30 mov eax, [edx]
    Push(c, 0xB633D42Eu);  // 001BCF32 push 0xB633D42E
    Push(c, c.eax);  // 001BCF37 push eax
    CallAt(c, R32(0x9221A4u), 0x001BCF3E);  // 001BCF38 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001BCF3E add esp, 0x08
    if (c.ebp <= c.ebx) {  // 001BCF43 jnbe 0x001BCF56
        Push(c, 0x4u);  // 001BCF45 push 0x04
        Push(c, 0x1u);  // 001BCF47 push 0x01
        c.ecx = c.esp + 0x1Cu;  // 001BCF49 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x001BCF52);  // 001BCF4D call 0x00015A90
        c.ebp = R32(c.esp + 0x1Cu);  // 001BCF52 mov ebp, [esp+0x1C]
    }
    c.eax = R32(c.esp + 0x14u);  // 001BCF56 mov eax, [esp+0x14]
    c.eax = R32(c.eax);  // 001BCF5A mov eax, [eax]
    Push(c, c.eax);  // 001BCF5C push eax
    CallAt(c, 0x0011DB20, 0x001BCF62);  // 001BCF5D call 0x0011DB20
    c.esi = c.eax;  // 001BCF62 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BCF64 add esp, 0x04
    if (c.esi == c.ebx) {  // 001BCF69 jnz 0x001BCF70
        c.esi = 0x922E94u;  // 001BCF6B mov esi, 0x922E94
    }
    Push(c, 0x94CE2DCBu);  // 001BCF70 push 0x94CE2DCB
    c.ecx = c.esi;  // 001BCF75 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BCF7C);  // 001BCF77 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BCF7E jnz 0x001BCF92
        c.eax = R32(0x922EC0u);  // 001BCF80 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001BCF85 push eax
        Push(c, 0x94CE2DCBu);  // 001BCF86 push 0x94CE2DCB
        c.ecx = c.esi;  // 001BCF8B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BCF92);  // 001BCF8D call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x1A4u);  // 001BCF92 mov ecx, [esp+0x1A4]
    Push(c, c.ecx);  // 001BCF99 push ecx
    W32(c.eax, c.edi);  // 001BCF9A mov [eax], edi
    CallAt(c, 0x0011DB20, 0x001BCFA1);  // 001BCF9C call 0x0011DB20
    c.esi = c.eax;  // 001BCFA1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BCFA3 add esp, 0x04
    if (c.esi == c.ebx) {  // 001BCFA8 jnz 0x001BCFAF
        c.esi = 0x922E94u;  // 001BCFAA mov esi, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001BCFAF push 0x605894E
    c.ecx = c.esi;  // 001BCFB4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BCFBB);  // 001BCFB6 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BCFBD jnz 0x001BCFF0
        W32(c.esp + 0x50u, c.ebx);  // 001BCFBF mov [esp+0x50], ebx
        W32(c.esp + 0x54u, c.ebx);  // 001BCFC3 mov [esp+0x54], ebx
        W32(c.esp + 0x58u, c.ebx);  // 001BCFC7 mov [esp+0x58], ebx
        c.edx = c.esp + 0x50u;  // 001BCFCB lea edx, [esp+0x50]
        Push(c, c.edx);  // 001BCFCF push edx
        Push(c, 0x605894Eu);  // 001BCFD0 push 0x605894E
        c.ecx = c.esi;  // 001BCFD5 mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x9u));  // 001BCFD7 mov byte ptr [esp+0x1A4], 0x09
        CallAt(c, 0x0045CC80, 0x001BCFE4);  // 001BCFDF call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BCFE4 mov byte ptr [esp+0x19C], 0x01
        c.esp = c.esp;  // 001BCFEC lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 001BCFF0 mov esi, [eax]
    if (c.edi >= R32(c.esi + 0x8u)) {  // 001BCFF5 jb 0x001BD006
        c.ecx = c.edi + 0x4u;  // 001BCFF7 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 001BCFFA push ecx
        c.edx = c.edi + 0x1u;  // 001BCFFB lea edx, [edi+0x01]
        Push(c, c.edx);  // 001BCFFE push edx
        c.ecx = c.esi;  // 001BCFFF mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BD006);  // 001BD001 call 0x00015A90
    }
    ua = c.ebp; ub = c.ebx;
    c.eax = R32(c.esi);  // 001BD008 mov eax, [esi]
    c.edi = c.eax + c.edi * 4;  // 001BD00A lea edi, [eax+edi*4]
    if (ua <= ub) {  // 001BD00D jnbe 0x001BD020
        Push(c, 0x4u);  // 001BD00F push 0x04
        Push(c, 0x1u);  // 001BD011 push 0x01
        c.ecx = c.esp + 0x1Cu;  // 001BD013 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x001BD01C);  // 001BD017 call 0x00015A90
        c.ebp = R32(c.esp + 0x1Cu);  // 001BD01C mov ebp, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x14u);  // 001BD020 mov ecx, [esp+0x14]
    c.esi = R32(c.ecx);  // 001BD024 mov esi, [ecx]
    Push(c, 0x10u);  // 001BD026 push 0x10
    CallAt(c, R32(0x922928u), 0x001BD02E);  // 001BD028 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001BD02E add esp, 0x04
    if (c.eax != c.ebx) {  // 001BD033 jz 0x001BD04C
        W32(c.eax, 0x7F4A28u);  // 001BD035 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x199200u);  // 001BD03B mov dword ptr [eax+0x04], 0x199200
        W32(c.eax + 0x8u, c.esi);  // 001BD042 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 001BD045 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 001BD047 mov [eax+0x0C], edx
        goto loc_001BD04E;  // 001BD04A jmp 0x001BD04E
    }
    c.eax = 0u;  // 001BD04C xor eax, eax
loc_001BD04E:
    Push(c, c.ebx);  // 001BD04E push ebx
    Push(c, c.eax);  // 001BD04F push eax
    Push(c, c.esi);  // 001BD050 push esi
    Push(c, c.ebx);  // 001BD051 push ebx
    Push(c, c.ebx);  // 001BD052 push ebx
    Push(c, c.ebx);  // 001BD053 push ebx
    CallAt(c, R32(0x92216Cu), 0x001BD05A);  // 001BD054 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001BD05A add esp, 0x18
    c.edx = 0u;  // 001BD05D xor edx, edx
    if (c.ebp <= c.ebx) goto loc_001BD0A1;  // 001BD061 jbe 0x001BD0A1
    c.eax = R32(c.esp + 0x14u);  // 001BD063 mov eax, [esp+0x14]
    c.ecx = c.eax + c.ebp * 4;  // 001BD067 lea ecx, [eax+ebp*4]
    if (c.eax == c.ecx) goto loc_001BD0A1;  // 001BD06C jz 0x001BD0A1
    c.edi = c.edi;  // 001BD06E mov edi, edi
loc_001BD070:
    if (c.edx != c.ebx) {  // 001BD072 jz 0x001BD07E
        c.eax = c.eax + 0x4u;  // 001BD074 add eax, 0x04
        c.edx = c.edx - 1u;  // 001BD077 dec edx
        if (c.eax != c.ecx) goto loc_001BD070;  // 001BD07A jnz 0x001BD070
        goto loc_001BD0A1;  // 001BD07C jmp 0x001BD0A1
    }
    if (c.eax == c.ecx) goto loc_001BD0A1;  // 001BD080 jz 0x001BD0A1
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 001BD082 add ecx, 0xFFFFFFFC
    if (c.eax == c.ecx) goto loc_001BD09C;  // 001BD087 jz 0x001BD09C
    c.esp = c.esp;  // 001BD089 lea esp, [esp]
loc_001BD090:
    c.edx = R32(c.eax + 0x4u);  // 001BD090 mov edx, [eax+0x04]
    W32(c.eax, c.edx);  // 001BD093 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 001BD095 add eax, 0x04
    if (c.eax != c.ecx) goto loc_001BD090;  // 001BD09A jnz 0x001BD090
loc_001BD09C:
    c.ebp = c.ebp - 1u;  // 001BD09C dec ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 001BD09D mov [esp+0x1C], ebp
loc_001BD0A1:
    Push(c, 0x3F800000u);  // 001BD0A1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x001BD0AB);  // 001BD0A6 call 0x0011E4F0
    c.edx = R32(0x8CD778u);  // 001BD0AB mov edx, [0x008CD778]
    c.eax = 0u;  // 001BD0B1 xor eax, eax
    c.esp = c.esp + 0x4u;  // 001BD0B3 add esp, 0x04
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.edx)) ? 1u : 0u);  // 001BD0B8 setnle al
    if (c.eax != c.ebx) goto loc_001BCEA0;  // 001BD0BD jnz 0x001BCEA0
    c.edi = R32(c.esp + 0x1A4u);  // 001BD0C3 mov edi, [esp+0x1A4]
loc_001BD0CA:
    Push(c, c.edi);  // 001BD0CA push edi
    CallAt(c, 0x0011DB20, 0x001BD0D0);  // 001BD0CB call 0x0011DB20
    c.esi = c.eax;  // 001BD0D0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BD0D2 add esp, 0x04
    if (c.esi == c.ebx) {  // 001BD0D7 jnz 0x001BD0DE
        c.esi = 0x922E94u;  // 001BD0D9 mov esi, 0x922E94
    }
    Push(c, 0x14B95ADAu);  // 001BD0DE push 0x14B95ADA
    c.ecx = c.esi;  // 001BD0E3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BD0EA);  // 001BD0E5 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BD0EC jnz 0x001BD108
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001BD0EE mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x38u, uint8_t((c.eax & 0xFF)));  // 001BD0F3 mov byte ptr [esp+0x38], al
        c.ecx = R32(c.esp + 0x38u);  // 001BD0F7 mov ecx, [esp+0x38]
        Push(c, c.ecx);  // 001BD0FB push ecx
        Push(c, 0x14B95ADAu);  // 001BD0FC push 0x14B95ADA
        c.ecx = c.esi;  // 001BD101 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BD108);  // 001BD103 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 001BD108 mov byte ptr [eax], 0x00
loc_001BD10B:
    Push(c, 0x832084u);  // 001BD10B push 0x832084
    c.ecx = c.esp + 0x38u;  // 001BD110 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x001BD119);  // 001BD114 call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 001BD119 lea edx, [esp+0x34]
    Push(c, c.edx);  // 001BD11D push edx
    c.eax = c.esp + 0x28u;  // 001BD11E lea eax, [esp+0x28]
    Push(c, c.eax);  // 001BD122 push eax
    W8(c.esp + 0x1A4u, uint8_t(0xAu));  // 001BD123 mov byte ptr [esp+0x1A4], 0x0A
    CallAt(c, R32(0x9223D0u), 0x001BD131);  // 001BD12B call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 001BD131 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 001BD134 lea ecx, [esp+0x34]
    W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BD138 mov byte ptr [esp+0x19C], 0x01
    CallAt(c, 0x0011D640, 0x001BD145);  // 001BD140 call 0x0011D640
    Push(c, 0x9236DCu);  // 001BD145 push 0x9236DC
    c.ecx = c.esp + 0x28u;  // 001BD14A lea ecx, [esp+0x28]
    CallAt(c, 0x00015B50, 0x001BD153);  // 001BD14E call 0x00015B50
    c.ecx = R32(c.esp + 0x2Cu);  // 001BD153 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 001BD157 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 001BD15B setnle al
    W32(c.esp + 0x10u, c.ebx);  // 001BD15E mov [esp+0x10], ebx
    if (c.eax == c.ebx) goto loc_001BD9B0;  // 001BD164 jz 0x001BD9B0
    c.ebx = 0u;  // 001BD16A xor ebx, ebx
    c.ebp = 0u;  // 001BD16C xor ebp, ebp
    c.edi = 0x1u;  // 001BD16E mov edi, 0x01
loc_001BD173:
    c.esi = c.edi - 0x1u;  // 001BD173 lea esi, [edi-0x01]
    if (c.esi < c.ecx) {  // 001BD178 jnb 0x001BD183
        c.ecx = R32(c.esp + 0x24u);  // 001BD17A mov ecx, [esp+0x24]
        c.eax = c.ecx + c.ebp * 1;  // 001BD17E lea eax, [ecx+ebp*1]
        goto loc_001BD197;  // 001BD181 jmp 0x001BD197
    }
    c.edx = c.edi + 0x3u;  // 001BD183 lea edx, [edi+0x03]
    Push(c, c.edx);  // 001BD186 push edx
    Push(c, c.edi);  // 001BD187 push edi
    c.ecx = c.esp + 0x2Cu;  // 001BD188 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x001BD191);  // 001BD18C call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 001BD191 mov eax, [esp+0x24]
    c.eax = c.eax + c.ebp;  // 001BD195 add eax, ebp
loc_001BD197:
    c.eax = R32(c.eax);  // 001BD197 mov eax, [eax]
    Push(c, c.eax);  // 001BD199 push eax
    CallAt(c, R32(0x922210u), 0x001BD1A0);  // 001BD19A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001BD1A0 add esp, 0x04
    if (c.eax == 0) goto loc_001BD2EB;  // 001BD1A5 jz 0x001BD2EB
    if (c.esi < R32(c.esp + 0x2Cu)) {  // 001BD1AF jnb 0x001BD1BA
        c.ecx = R32(c.esp + 0x24u);  // 001BD1B1 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.ebp * 1;  // 001BD1B5 lea eax, [ecx+ebp*1]
        goto loc_001BD1CE;  // 001BD1B8 jmp 0x001BD1CE
    }
    c.edx = c.edi + 0x3u;  // 001BD1BA lea edx, [edi+0x03]
    Push(c, c.edx);  // 001BD1BD push edx
    Push(c, c.edi);  // 001BD1BE push edi
    c.ecx = c.esp + 0x2Cu;  // 001BD1BF lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x001BD1C8);  // 001BD1C3 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 001BD1C8 mov eax, [esp+0x24]
    c.eax = c.eax + c.ebp;  // 001BD1CC add eax, ebp
loc_001BD1CE:
    c.ecx = R32(c.eax);  // 001BD1CE mov ecx, [eax]
    Push(c, c.ecx);  // 001BD1D0 push ecx
    c.edx = c.esp + 0x180u;  // 001BD1D1 lea edx, [esp+0x180]
    Push(c, c.edx);  // 001BD1D8 push edx
    CallAt(c, R32(0x922B20u), 0x001BD1DF);  // 001BD1D9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001BD1DF mov ecx, [eax]
    W32(c.esp + 0x178u, c.ecx);  // 001BD1E1 mov [esp+0x178], ecx
    c.edx = R32(c.eax + 0x4u);  // 001BD1E8 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x1ACu);  // 001BD1EB mov ecx, [esp+0x1AC]
    W32(c.esp + 0x17Cu, c.edx);  // 001BD1F2 mov [esp+0x17C], edx
    c.eax = R32(c.eax + 0x8u);  // 001BD1F9 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 001BD1FC push ecx
    W32(c.esp + 0x184u, c.eax);  // 001BD1FD mov [esp+0x184], eax
    CallAt(c, 0x0011DB20, 0x001BD209);  // 001BD204 call 0x0011DB20
    c.esi = c.eax;  // 001BD209 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001BD20B add esp, 0x0C
    if (c.esi == c.ebx) {  // 001BD210 jnz 0x001BD217
        c.esi = 0x922E94u;  // 001BD212 mov esi, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001BD217 push 0x605894E
    c.ecx = c.esi;  // 001BD21C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BD223);  // 001BD21E call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BD225 jnz 0x001BD260
        W32(c.esp + 0xBCu, c.ebx);  // 001BD227 mov [esp+0xBC], ebx
        W32(c.esp + 0xC0u, c.ebx);  // 001BD22E mov [esp+0xC0], ebx
        W32(c.esp + 0xC4u, c.ebx);  // 001BD235 mov [esp+0xC4], ebx
        c.edx = c.esp + 0xBCu;  // 001BD23C lea edx, [esp+0xBC]
        Push(c, c.edx);  // 001BD243 push edx
        Push(c, 0x605894Eu);  // 001BD244 push 0x605894E
        c.ecx = c.esi;  // 001BD249 mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0xBu));  // 001BD24B mov byte ptr [esp+0x1A4], 0x0B
        CallAt(c, 0x0045CC80, 0x001BD258);  // 001BD253 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BD258 mov byte ptr [esp+0x19C], 0x01
    }
    c.esi = R32(c.eax);  // 001BD260 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 001BD265 jnbe 0x001BD272
        Push(c, 0x4u);  // 001BD267 push 0x04
        Push(c, 0x1u);  // 001BD269 push 0x01
        c.ecx = c.esi;  // 001BD26B mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BD272);  // 001BD26D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001BD272 mov esi, [esi]
    c.eax = R32(c.esi);  // 001BD274 mov eax, [esi]
    Push(c, c.eax);  // 001BD276 push eax
    c.ecx = c.esp + 0x18Cu;  // 001BD277 lea ecx, [esp+0x18C]
    Push(c, c.ecx);  // 001BD27E push ecx
    CallAt(c, R32(0x922B20u), 0x001BD285);  // 001BD27F call [0x00922B20]
    c.edx = R32(c.eax);  // 001BD285 mov edx, [eax]
    W32(c.esp + 0xDCu, c.edx);  // 001BD287 mov [esp+0xDC], edx
    c.ecx = R32(c.eax + 0x4u);  // 001BD28E mov ecx, [eax+0x04]
    W32(c.esp + 0xE0u, c.ecx);  // 001BD291 mov [esp+0xE0], ecx
    c.edx = R32(c.eax + 0x8u);  // 001BD298 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x38u);  // 001BD29B mov eax, [esp+0x38]
    c.ecx = c.esp + 0x178u;  // 001BD29F lea ecx, [esp+0x178]
    W32(c.esp + 0xE4u, c.edx);  // 001BD2A6 mov [esp+0xE4], edx
    Push(c, c.ecx);  // 001BD2AD push ecx
    c.edx = c.esp + 0xE0u;  // 001BD2AE lea edx, [esp+0xE0]
    Push(c, c.edx);  // 001BD2B5 push edx
    W32(c.esp + 0x30u, c.eax);  // 001BD2B6 mov [esp+0x30], eax
    CallAt(c, R32(0x92226Cu), 0x001BD2C0);  // 001BD2BA call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x30u)));  // 001BD2C0 fld [esp+0x30]
    c.esp = c.esp + 0x10u;  // 001BD2C4 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001BD2C7 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001BD2C9 fstp st0
    if (da > db) {  // 001BD2CB jbe 0x001BD2D4
        c.eax = 0x1u;  // 001BD2CD mov eax, 0x01
        goto loc_001BD2D6;  // 001BD2D2 jmp 0x001BD2D6
    }
    c.eax = 0u;  // 001BD2D4 xor eax, eax
loc_001BD2D6:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001BD2D6 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001BD2E1 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001BD2EB;  // 001BD2E5 jnp 0x001BD2EB
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 001BD2E7 inc [esp+0x10]
loc_001BD2EB:
    c.ecx = R32(c.esp + 0x2Cu);  // 001BD2EB mov ecx, [esp+0x2C]
    c.edi = c.edi + 1u;  // 001BD2EF inc edi
    c.edx = 0u;  // 001BD2F0 xor edx, edx
    c.eax = c.edi - 0x1u;  // 001BD2F2 lea eax, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 001BD2F5 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 001BD2FA setl dl
    c.eax = c.edx;  // 001BD2FD mov eax, edx
    if (c.eax != c.ebx) goto loc_001BD173;  // 001BD301 jnz 0x001BD173
    if (int32_t(R32(c.esp + 0x10u)) < int32_t(0x2u)) goto loc_001BD9B4;  // 001BD30C jl 0x001BD9B4
    c.esi = R32(c.esp + 0x1A4u);  // 001BD312 mov esi, [esp+0x1A4]
    c.eax = 0xCE19D6B0u;  // 001BD319 mov eax, 0xCE19D6B0
    Push(c, c.eax);  // 001BD31E push eax
    Push(c, c.ecx);  // 001BD31F push ecx
    c.eax = c.esp;  // 001BD320 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001BD322 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001BD326 mov [eax], esi
    CallAt(c, 0x0011E570, 0x001BD32D);  // 001BD328 call 0x0011E570
    Push(c, c.esi);  // 001BD32D push esi
    CallAt(c, 0x0011DB20, 0x001BD333);  // 001BD32E call 0x0011DB20
    c.esi = c.eax;  // 001BD333 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001BD335 add esp, 0x0C
    if (c.esi == c.ebx) {  // 001BD33A jnz 0x001BD341
        c.esi = 0x922E94u;  // 001BD33C mov esi, 0x922E94
    }
    Push(c, 0x14B95ADAu);  // 001BD341 push 0x14B95ADA
    c.ecx = c.esi;  // 001BD346 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BD34D);  // 001BD348 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BD34F jnz 0x001BD36B
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001BD351 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x4Cu, uint8_t((c.eax & 0xFF)));  // 001BD356 mov byte ptr [esp+0x4C], al
        c.ecx = R32(c.esp + 0x4Cu);  // 001BD35A mov ecx, [esp+0x4C]
        Push(c, c.ecx);  // 001BD35E push ecx
        Push(c, 0x14B95ADAu);  // 001BD35F push 0x14B95ADA
        c.ecx = c.esi;  // 001BD364 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BD36B);  // 001BD366 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x1Cu);  // 001BD36B mov edx, [esp+0x1C]
    W8(c.eax, uint8_t(0x1u));  // 001BD36F mov byte ptr [eax], 0x01
    c.eax = 0u;  // 001BD372 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 001BD376 setnle al
    if (c.eax == c.ebx) goto loc_001BD58D;  // 001BD37B jz 0x001BD58D
    c.ebx = 0u;  // 001BD381 xor ebx, ebx
    c.ebp = 0x1u;  // 001BD383 mov ebp, 0x01
    goto loc_001BD390;  // 001BD388 jmp 0x001BD390
loc_001BD390:
    c.edx = R32(c.esp + 0x1A4u);  // 001BD390 mov edx, [esp+0x1A4]
    Push(c, c.edx);  // 001BD397 push edx
    CallAt(c, 0x0011DB20, 0x001BD39D);  // 001BD398 call 0x0011DB20
    c.esi = c.eax;  // 001BD39D mov esi, eax
    c.edi = 0u;  // 001BD39F xor edi, edi
    c.esp = c.esp + 0x4u;  // 001BD3A1 add esp, 0x04
    if (c.esi == c.edi) {  // 001BD3A6 jnz 0x001BD3AD
        c.esi = 0x922E94u;  // 001BD3A8 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BD3AD push 0x8969D6D6
    c.ecx = c.esi;  // 001BD3B2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BD3B9);  // 001BD3B4 call 0x0011DB70
    if (c.eax == c.edi) {  // 001BD3BB jnz 0x001BD3F6
        W32(c.esp + 0x134u, c.edi);  // 001BD3BD mov [esp+0x134], edi
        W32(c.esp + 0x138u, c.edi);  // 001BD3C4 mov [esp+0x138], edi
        W32(c.esp + 0x13Cu, c.edi);  // 001BD3CB mov [esp+0x13C], edi
        c.eax = c.esp + 0x134u;  // 001BD3D2 lea eax, [esp+0x134]
        Push(c, c.eax);  // 001BD3D9 push eax
        Push(c, 0x8969D6D6u);  // 001BD3DA push 0x8969D6D6
        c.ecx = c.esi;  // 001BD3DF mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0xCu));  // 001BD3E1 mov byte ptr [esp+0x1A4], 0x0C
        CallAt(c, 0x0045CC80, 0x001BD3EE);  // 001BD3E9 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BD3EE mov byte ptr [esp+0x19C], 0x01
    }
    c.esi = R32(c.eax);  // 001BD3F6 mov esi, [eax]
    c.eax = R32(c.esi + 0x8u);  // 001BD3F8 mov eax, [esi+0x08]
    c.edi = c.ebp - 0x1u;  // 001BD3FB lea edi, [ebp-0x01]
    if (c.edi >= c.eax) {  // 001BD400 jb 0x001BD40E
        c.ecx = c.ebp + 0x3u;  // 001BD402 lea ecx, [ebp+0x03]
        Push(c, c.ecx);  // 001BD405 push ecx
        Push(c, c.ebp);  // 001BD406 push ebp
        c.ecx = c.esi;  // 001BD407 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BD40E);  // 001BD409 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BD40E mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 001BD410 add eax, ebx
    c.eax = R32(c.eax);  // 001BD412 mov eax, [eax]
    Push(c, 0xB633D42Eu);  // 001BD414 push 0xB633D42E
    Push(c, c.eax);  // 001BD419 push eax
    CallAt(c, R32(0x9221A4u), 0x001BD420);  // 001BD41A call [0x009221A4]
    c.eax = R32(c.esp + 0x24u);  // 001BD420 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 001BD424 add esp, 0x08
    if (c.edi < c.eax) {  // 001BD429 jnb 0x001BD434
        c.edx = R32(c.esp + 0x14u);  // 001BD42B mov edx, [esp+0x14]
        c.edi = c.ebx + c.edx * 1;  // 001BD42F lea edi, [ebx+edx*1]
        goto loc_001BD449;  // 001BD432 jmp 0x001BD449
    }
    c.eax = c.ebp + 0x3u;  // 001BD434 lea eax, [ebp+0x03]
    Push(c, c.eax);  // 001BD437 push eax
    Push(c, c.ebp);  // 001BD438 push ebp
    c.ecx = c.esp + 0x1Cu;  // 001BD439 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x001BD442);  // 001BD43D call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 001BD442 mov ecx, [esp+0x14]
    c.edi = c.ebx + c.ecx * 1;  // 001BD446 lea edi, [ebx+ecx*1]
loc_001BD449:
    c.eax = c.edi;  // 001BD449 mov eax, edi
    c.eax = R32(c.eax);  // 001BD44B mov eax, [eax]
    Push(c, c.eax);  // 001BD44D push eax
    CallAt(c, 0x0011DB20, 0x001BD453);  // 001BD44E call 0x0011DB20
    c.esi = c.eax;  // 001BD453 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BD455 add esp, 0x04
    if (c.esi == 0) {  // 001BD45A jnz 0x001BD461
        c.esi = 0x922E94u;  // 001BD45C mov esi, 0x922E94
    }
    Push(c, 0x94CE2DCBu);  // 001BD461 push 0x94CE2DCB
    c.ecx = c.esi;  // 001BD466 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BD46D);  // 001BD468 call 0x0011DB70
    if (c.eax == 0) {  // 001BD46F jnz 0x001BD483
        c.eax = R32(0x922EC0u);  // 001BD471 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001BD476 push eax
        Push(c, 0x94CE2DCBu);  // 001BD477 push 0x94CE2DCB
        c.ecx = c.esi;  // 001BD47C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BD483);  // 001BD47E call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x1A4u);  // 001BD483 mov edx, [esp+0x1A4]
    Push(c, c.edx);  // 001BD48A push edx
    W32(c.eax, 0x1u);  // 001BD48B mov dword ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x001BD496);  // 001BD491 call 0x0011DB20
    c.esi = c.eax;  // 001BD496 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BD498 add esp, 0x04
    if (c.esi == 0) {  // 001BD49D jnz 0x001BD4A4
        c.esi = 0x922E94u;  // 001BD49F mov esi, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001BD4A4 push 0x605894E
    c.ecx = c.esi;  // 001BD4A9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BD4B0);  // 001BD4AB call 0x0011DB70
    if (c.eax == 0) {  // 001BD4B2 jnz 0x001BD4F0
        W32(c.esp + 0xECu, c.eax);  // 001BD4B4 mov [esp+0xEC], eax
        W32(c.esp + 0xF0u, c.eax);  // 001BD4BB mov [esp+0xF0], eax
        W32(c.esp + 0xF4u, c.eax);  // 001BD4C2 mov [esp+0xF4], eax
        c.eax = c.esp + 0xECu;  // 001BD4C9 lea eax, [esp+0xEC]
        Push(c, c.eax);  // 001BD4D0 push eax
        Push(c, 0x605894Eu);  // 001BD4D1 push 0x605894E
        c.ecx = c.esi;  // 001BD4D6 mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0xDu));  // 001BD4D8 mov byte ptr [esp+0x1A4], 0x0D
        CallAt(c, 0x0045CC80, 0x001BD4E5);  // 001BD4E0 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BD4E5 mov byte ptr [esp+0x19C], 0x01
        c.ecx = c.ecx;  // 001BD4ED lea ecx, [ecx]
    }
    c.esi = R32(c.eax);  // 001BD4F0 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 001BD4F6 jnbe 0x001BD503
        Push(c, 0x5u);  // 001BD4F8 push 0x05
        Push(c, 0x2u);  // 001BD4FA push 0x02
        c.ecx = c.esi;  // 001BD4FC mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BD503);  // 001BD4FE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001BD503 mov esi, [esi]
    c.ecx = R32(c.esp + 0x1Cu);  // 001BD505 mov ecx, [esp+0x1C]
    c.eax = c.ebp - 0x1u;  // 001BD509 lea eax, [ebp-0x01]
    c.esi = c.esi + 0x4u;  // 001BD50C add esi, 0x04
    if (c.eax < c.ecx) {  // 001BD511 jnb 0x001BD517
        c.eax = c.edi;  // 001BD513 mov eax, edi
        goto loc_001BD52C;  // 001BD515 jmp 0x001BD52C
    }
    c.ecx = c.ebp + 0x3u;  // 001BD517 lea ecx, [ebp+0x03]
    Push(c, c.ecx);  // 001BD51A push ecx
    Push(c, c.ebp);  // 001BD51B push ebp
    c.ecx = c.esp + 0x1Cu;  // 001BD51C lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x001BD525);  // 001BD520 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 001BD525 mov edx, [esp+0x14]
    c.eax = c.ebx + c.edx * 1;  // 001BD529 lea eax, [ebx+edx*1]
loc_001BD52C:
    c.edi = R32(c.eax);  // 001BD52C mov edi, [eax]
    Push(c, 0x10u);  // 001BD52E push 0x10
    CallAt(c, R32(0x922928u), 0x001BD536);  // 001BD530 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001BD536 add esp, 0x04
    if (c.eax != 0) {  // 001BD53B jz 0x001BD554
        W32(c.eax, 0x7F4A28u);  // 001BD53D mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x199200u);  // 001BD543 mov dword ptr [eax+0x04], 0x199200
        W32(c.eax + 0x8u, c.edi);  // 001BD54A mov [eax+0x08], edi
        c.ecx = R32(c.esi);  // 001BD54D mov ecx, [esi]
        W32(c.eax + 0xCu, c.ecx);  // 001BD54F mov [eax+0x0C], ecx
        goto loc_001BD556;  // 001BD552 jmp 0x001BD556
    }
    c.eax = 0u;  // 001BD554 xor eax, eax
loc_001BD556:
    Push(c, 0x0u);  // 001BD556 push 0x00
    Push(c, c.eax);  // 001BD558 push eax
    Push(c, c.edi);  // 001BD559 push edi
    Push(c, 0x0u);  // 001BD55A push 0x00
    Push(c, 0x0u);  // 001BD55C push 0x00
    Push(c, 0x0u);  // 001BD55E push 0x00
    CallAt(c, R32(0x92216Cu), 0x001BD566);  // 001BD560 call [0x0092216C]
    Push(c, 0x3F800000u);  // 001BD566 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x001BD570);  // 001BD56B call 0x0011E4F0
    c.esi = R32(c.esp + 0x38u);  // 001BD570 mov esi, [esp+0x38]
    c.esp = c.esp + 0x1Cu;  // 001BD574 add esp, 0x1C
    c.ebp = c.ebp + 1u;  // 001BD577 inc ebp
    c.eax = 0u;  // 001BD578 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 001BD57A add ebx, 0x04
    c.edx = c.ebp - 0x1u;  // 001BD57D lea edx, [ebp-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.esi)) ? 1u : 0u);  // 001BD582 setl al
    if (c.eax != 0) goto loc_001BD390;  // 001BD587 jnz 0x001BD390
loc_001BD58D:
    c.ebp = R32(c.esp + 0x1A4u);  // 001BD58D mov ebp, [esp+0x1A4]
    Push(c, c.ebp);  // 001BD594 push ebp
    c.edi = 0u;  // 001BD595 xor edi, edi
    CallAt(c, 0x0011DB20, 0x001BD59C);  // 001BD597 call 0x0011DB20
    c.esi = c.eax;  // 001BD59C mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BD59E add esp, 0x04
    if (c.esi == c.edi) {  // 001BD5A3 jnz 0x001BD5AA
        c.esi = 0x922E94u;  // 001BD5A5 mov esi, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001BD5AA push 0x605894E
    c.ecx = c.esi;  // 001BD5AF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BD5B6);  // 001BD5B1 call 0x0011DB70
    if (c.eax == c.edi) {  // 001BD5B8 jnz 0x001BD5E7
        W32(c.esp + 0x5Cu, c.edi);  // 001BD5BA mov [esp+0x5C], edi
        W32(c.esp + 0x60u, c.edi);  // 001BD5BE mov [esp+0x60], edi
        W32(c.esp + 0x64u, c.edi);  // 001BD5C2 mov [esp+0x64], edi
        c.eax = c.esp + 0x5Cu;  // 001BD5C6 lea eax, [esp+0x5C]
        Push(c, c.eax);  // 001BD5CA push eax
        Push(c, 0x605894Eu);  // 001BD5CB push 0x605894E
        c.ecx = c.esi;  // 001BD5D0 mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0xEu));  // 001BD5D2 mov byte ptr [esp+0x1A4], 0x0E
        CallAt(c, 0x0045CC80, 0x001BD5DF);  // 001BD5DA call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BD5DF mov byte ptr [esp+0x19C], 0x01
    }
    c.esi = R32(c.eax);  // 001BD5E7 mov esi, [eax]
    c.ecx = R32(c.esi + 0x8u);  // 001BD5E9 mov ecx, [esi+0x08]
    c.edx = 0u;  // 001BD5EC xor edx, edx
    if (c.ecx <= c.edi) goto loc_001BD62F;  // 001BD5F0 jbe 0x001BD62F
    c.eax = R32(c.esi);  // 001BD5F2 mov eax, [esi]
    c.ecx = c.eax + c.ecx * 4;  // 001BD5F4 lea ecx, [eax+ecx*4]
    if (c.eax == c.ecx) goto loc_001BD62F;  // 001BD5F9 jz 0x001BD62F
    goto loc_001BD600;  // 001BD5FB jmp 0x001BD600
loc_001BD600:
    if (c.edx != c.edi) {  // 001BD602 jz 0x001BD60E
        c.eax = c.eax + 0x4u;  // 001BD604 add eax, 0x04
        c.edx = c.edx - 1u;  // 001BD607 dec edx
        if (c.eax != c.ecx) goto loc_001BD600;  // 001BD60A jnz 0x001BD600
        goto loc_001BD62F;  // 001BD60C jmp 0x001BD62F
    }
    if (c.eax == c.ecx) goto loc_001BD62F;  // 001BD610 jz 0x001BD62F
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 001BD612 add ecx, 0xFFFFFFFC
    if (c.eax == c.ecx) goto loc_001BD62C;  // 001BD617 jz 0x001BD62C
    c.esp = c.esp;  // 001BD619 lea esp, [esp]
loc_001BD620:
    c.edx = R32(c.eax + 0x4u);  // 001BD620 mov edx, [eax+0x04]
    W32(c.eax, c.edx);  // 001BD623 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 001BD625 add eax, 0x04
    if (c.eax != c.ecx) goto loc_001BD620;  // 001BD62A jnz 0x001BD620
loc_001BD62C:
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) - 1u);  // 001BD62C dec [esi+0x08]
loc_001BD62F:
    W32(c.esp + 0x10u, c.edi);  // 001BD62F mov [esp+0x10], edi
    c.ebx = 0x1u;  // 001BD633 mov ebx, 0x01
loc_001BD638:
    Push(c, c.ebp);  // 001BD638 push ebp
    CallAt(c, 0x0011DB20, 0x001BD63E);  // 001BD639 call 0x0011DB20
    c.esi = c.eax;  // 001BD63E mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BD640 add esp, 0x04
    if (c.esi == c.edi) {  // 001BD645 jnz 0x001BD64C
        c.esi = 0x922E94u;  // 001BD647 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BD64C push 0x8969D6D6
    c.ecx = c.esi;  // 001BD651 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BD658);  // 001BD653 call 0x0011DB70
    if (c.eax == c.edi) {  // 001BD65A jnz 0x001BD690
        W32(c.esp + 0x68u, c.edi);  // 001BD65C mov [esp+0x68], edi
        W32(c.esp + 0x6Cu, c.edi);  // 001BD660 mov [esp+0x6C], edi
        W32(c.esp + 0x70u, c.edi);  // 001BD664 mov [esp+0x70], edi
        c.eax = c.esp + 0x68u;  // 001BD668 lea eax, [esp+0x68]
        Push(c, c.eax);  // 001BD66C push eax
        Push(c, 0x8969D6D6u);  // 001BD66D push 0x8969D6D6
        c.ecx = c.esi;  // 001BD672 mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0xFu));  // 001BD674 mov byte ptr [esp+0x1A4], 0x0F
        CallAt(c, 0x0045CC80, 0x001BD681);  // 001BD67C call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BD681 mov byte ptr [esp+0x19C], 0x01
        c.esp = c.esp;  // 001BD689 lea esp, [esp]
    }
    c.eax = R32(c.eax);  // 001BD690 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 001BD692 mov eax, [eax+0x08]
    c.edx = 0u;  // 001BD695 xor edx, edx
    c.ecx = c.ebx - 0x1u;  // 001BD697 lea ecx, [ebx-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 001BD69C setl dl
    Push(c, c.ebp);  // 001BD69F push ebp
    c.eax = c.edx;  // 001BD6A0 mov eax, edx
    if (c.eax == c.edi) goto loc_001BD96B;  // 001BD6A4 jz 0x001BD96B
    CallAt(c, 0x0011DB20, 0x001BD6AF);  // 001BD6AA call 0x0011DB20
    c.esi = c.eax;  // 001BD6AF mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BD6B1 add esp, 0x04
    if (c.esi == c.edi) {  // 001BD6B6 jnz 0x001BD6BD
        c.esi = 0x922E94u;  // 001BD6B8 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BD6BD push 0x8969D6D6
    c.ecx = c.esi;  // 001BD6C2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BD6C9);  // 001BD6C4 call 0x0011DB70
    if (c.eax == c.edi) {  // 001BD6CB jnz 0x001BD706
        W32(c.esp + 0x80u, c.edi);  // 001BD6CD mov [esp+0x80], edi
        W32(c.esp + 0x84u, c.edi);  // 001BD6D4 mov [esp+0x84], edi
        W32(c.esp + 0x88u, c.edi);  // 001BD6DB mov [esp+0x88], edi
        c.eax = c.esp + 0x80u;  // 001BD6E2 lea eax, [esp+0x80]
        Push(c, c.eax);  // 001BD6E9 push eax
        Push(c, 0x8969D6D6u);  // 001BD6EA push 0x8969D6D6
        c.ecx = c.esi;  // 001BD6EF mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x10u));  // 001BD6F1 mov byte ptr [esp+0x1A4], 0x10
        CallAt(c, 0x0045CC80, 0x001BD6FE);  // 001BD6F9 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BD6FE mov byte ptr [esp+0x19C], 0x01
    }
    c.esi = R32(c.eax);  // 001BD706 mov esi, [eax]
    c.eax = R32(c.esi + 0x8u);  // 001BD708 mov eax, [esi+0x08]
    c.ebp = c.ebx - 0x1u;  // 001BD70B lea ebp, [ebx-0x01]
    if (c.ebp >= c.eax) {  // 001BD710 jb 0x001BD71E
        c.ecx = c.ebx + 0x3u;  // 001BD712 lea ecx, [ebx+0x03]
        Push(c, c.ecx);  // 001BD715 push ecx
        Push(c, c.ebx);  // 001BD716 push ebx
        c.ecx = c.esi;  // 001BD717 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BD71E);  // 001BD719 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BD71E mov eax, [esi]
    c.ecx = R32(c.esp + 0x10u);  // 001BD720 mov ecx, [esp+0x10]
    c.edx = R32(c.eax + c.ecx * 1);  // 001BD724 mov edx, [eax+ecx*1]
    c.eax = c.eax + c.ecx;  // 001BD727 add eax, ecx
    Push(c, c.edx);  // 001BD729 push edx
    CallAt(c, R32(0x922214u), 0x001BD730);  // 001BD72A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001BD730 add esp, 0x04
    if (c.eax == 0) goto loc_001BD953;  // 001BD735 jz 0x001BD953
    c.eax = R32(c.esp + 0x1A4u);  // 001BD73B mov eax, [esp+0x1A4]
    Push(c, c.eax);  // 001BD742 push eax
    CallAt(c, 0x0011DB20, 0x001BD748);  // 001BD743 call 0x0011DB20
    c.esi = c.eax;  // 001BD748 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BD74A add esp, 0x04
    if (c.esi == c.edi) {  // 001BD74F jnz 0x001BD756
        c.esi = 0x922E94u;  // 001BD751 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BD756 push 0x8969D6D6
    c.ecx = c.esi;  // 001BD75B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BD762);  // 001BD75D call 0x0011DB70
    if (c.eax == c.edi) {  // 001BD764 jnz 0x001BD7A0
        W32(c.esp + 0x98u, c.edi);  // 001BD766 mov [esp+0x98], edi
        W32(c.esp + 0x9Cu, c.edi);  // 001BD76D mov [esp+0x9C], edi
        W32(c.esp + 0xA0u, c.edi);  // 001BD774 mov [esp+0xA0], edi
        c.ecx = c.esp + 0x98u;  // 001BD77B lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 001BD782 push ecx
        Push(c, 0x8969D6D6u);  // 001BD783 push 0x8969D6D6
        c.ecx = c.esi;  // 001BD788 mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x11u));  // 001BD78A mov byte ptr [esp+0x1A4], 0x11
        CallAt(c, 0x0045CC80, 0x001BD797);  // 001BD792 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BD797 mov byte ptr [esp+0x19C], 0x01
    }
    c.esi = R32(c.eax);  // 001BD7A0 mov esi, [eax]
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001BD7A5 jb 0x001BD7B3
        c.edx = c.ebx + 0x3u;  // 001BD7A7 lea edx, [ebx+0x03]
        Push(c, c.edx);  // 001BD7AA push edx
        Push(c, c.ebx);  // 001BD7AB push ebx
        c.ecx = c.esi;  // 001BD7AC mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BD7B3);  // 001BD7AE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BD7B3 mov eax, [esi]
    c.eax = c.eax + R32(c.esp + 0x10u);  // 001BD7B5 add eax, [esp+0x10]
    c.eax = R32(c.eax);  // 001BD7B9 mov eax, [eax]
    Push(c, c.eax);  // 001BD7BB push eax
    CallAt(c, R32(0x922210u), 0x001BD7C2);  // 001BD7BC call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001BD7C2 add esp, 0x04
    if (c.eax == 0) goto loc_001BD953;  // 001BD7C7 jz 0x001BD953
    c.eax = R32(c.esp + 0x1A4u);  // 001BD7CD mov eax, [esp+0x1A4]
    Push(c, c.eax);  // 001BD7D4 push eax
    CallAt(c, 0x0011DB20, 0x001BD7DA);  // 001BD7D5 call 0x0011DB20
    c.esi = c.eax;  // 001BD7DA mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BD7DC add esp, 0x04
    if (c.esi == c.edi) {  // 001BD7E1 jnz 0x001BD7E8
        c.esi = 0x922E94u;  // 001BD7E3 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BD7E8 push 0x8969D6D6
    c.ecx = c.esi;  // 001BD7ED mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BD7F4);  // 001BD7EF call 0x0011DB70
    if (c.eax == c.edi) {  // 001BD7F6 jnz 0x001BD831
        W32(c.esp + 0xB0u, c.edi);  // 001BD7F8 mov [esp+0xB0], edi
        W32(c.esp + 0xB4u, c.edi);  // 001BD7FF mov [esp+0xB4], edi
        W32(c.esp + 0xB8u, c.edi);  // 001BD806 mov [esp+0xB8], edi
        c.ecx = c.esp + 0xB0u;  // 001BD80D lea ecx, [esp+0xB0]
        Push(c, c.ecx);  // 001BD814 push ecx
        Push(c, 0x8969D6D6u);  // 001BD815 push 0x8969D6D6
        c.ecx = c.esi;  // 001BD81A mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x12u));  // 001BD81C mov byte ptr [esp+0x1A4], 0x12
        CallAt(c, 0x0045CC80, 0x001BD829);  // 001BD824 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BD829 mov byte ptr [esp+0x19C], 0x01
    }
    c.esi = R32(c.eax);  // 001BD831 mov esi, [eax]
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001BD836 jb 0x001BD844
        c.edx = c.ebx + 0x3u;  // 001BD838 lea edx, [ebx+0x03]
        Push(c, c.edx);  // 001BD83B push edx
        Push(c, c.ebx);  // 001BD83C push ebx
        c.ecx = c.esi;  // 001BD83D mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BD844);  // 001BD83F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BD844 mov eax, [esi]
    c.ecx = R32(c.esp + 0x10u);  // 001BD846 mov ecx, [esp+0x10]
    c.esi = R32(c.eax + c.ecx * 1);  // 001BD84A mov esi, [eax+ecx*1]
    c.eax = c.eax + c.ecx;  // 001BD84D add eax, ecx
    Push(c, c.esi);  // 001BD84F push esi
    CallAt(c, R32(0x922214u), 0x001BD856);  // 001BD850 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001BD856 add esp, 0x04
    if (c.eax == 0) goto loc_001BD953;  // 001BD85B jz 0x001BD953
    Push(c, c.esi);  // 001BD861 push esi
    CallAt(c, 0x0011DB20, 0x001BD867);  // 001BD862 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BD867 add esp, 0x04
    if (c.eax == c.edi) goto loc_001BD953;  // 001BD86C jz 0x001BD953
    Push(c, 0x94CE2DCBu);  // 001BD872 push 0x94CE2DCB
    c.ecx = c.eax;  // 001BD877 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001BD87E);  // 001BD879 call 0x0011DB70
    ua = c.eax; ub = c.edi;
    c.ecx = R32(0x922EC0u);  // 001BD880 mov ecx, [0x00922EC0]
    if (ua != ub) {  // 001BD886 jz 0x001BD88C
        c.eax = R32(c.eax);  // 001BD888 mov eax, [eax]
        goto loc_001BD88E;  // 001BD88A jmp 0x001BD88E
    }
    c.eax = c.ecx;  // 001BD88C mov eax, ecx
loc_001BD88E:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 001BD890 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001BD953;  // 001BD895 jz 0x001BD953
    c.eax = R32(c.esp + 0x1A4u);  // 001BD89B mov eax, [esp+0x1A4]
    Push(c, c.eax);  // 001BD8A2 push eax
    CallAt(c, 0x0011DB20, 0x001BD8A8);  // 001BD8A3 call 0x0011DB20
    c.esi = c.eax;  // 001BD8A8 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BD8AA add esp, 0x04
    if (c.esi == c.edi) {  // 001BD8AF jnz 0x001BD8B6
        c.esi = 0x922E94u;  // 001BD8B1 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BD8B6 push 0x8969D6D6
    c.ecx = c.esi;  // 001BD8BB mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BD8C2);  // 001BD8BD call 0x0011DB70
    if (c.eax == c.edi) {  // 001BD8C4 jnz 0x001BD900
        W32(c.esp + 0xC8u, c.edi);  // 001BD8C6 mov [esp+0xC8], edi
        W32(c.esp + 0xCCu, c.edi);  // 001BD8CD mov [esp+0xCC], edi
        W32(c.esp + 0xD0u, c.edi);  // 001BD8D4 mov [esp+0xD0], edi
        c.ecx = c.esp + 0xC8u;  // 001BD8DB lea ecx, [esp+0xC8]
        Push(c, c.ecx);  // 001BD8E2 push ecx
        Push(c, 0x8969D6D6u);  // 001BD8E3 push 0x8969D6D6
        c.ecx = c.esi;  // 001BD8E8 mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x13u));  // 001BD8EA mov byte ptr [esp+0x1A4], 0x13
        CallAt(c, 0x0045CC80, 0x001BD8F7);  // 001BD8F2 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BD8F7 mov byte ptr [esp+0x19C], 0x01
    }
    c.esi = R32(c.eax);  // 001BD900 mov esi, [eax]
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001BD905 jb 0x001BD913
        c.edx = c.ebx + 0x3u;  // 001BD907 lea edx, [ebx+0x03]
        Push(c, c.edx);  // 001BD90A push edx
        Push(c, c.ebx);  // 001BD90B push ebx
        c.ecx = c.esi;  // 001BD90C mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BD913);  // 001BD90E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BD913 mov eax, [esi]
    c.eax = c.eax + R32(c.esp + 0x10u);  // 001BD915 add eax, [esp+0x10]
    c.eax = R32(c.eax);  // 001BD919 mov eax, [eax]
    Push(c, c.eax);  // 001BD91B push eax
    CallAt(c, 0x0011DB20, 0x001BD921);  // 001BD91C call 0x0011DB20
    c.esi = c.eax;  // 001BD921 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BD923 add esp, 0x04
    if (c.esi == c.edi) {  // 001BD928 jnz 0x001BD92F
        c.esi = 0x922E94u;  // 001BD92A mov esi, 0x922E94
    }
    Push(c, 0x94CE2DCBu);  // 001BD92F push 0x94CE2DCB
    c.ecx = c.esi;  // 001BD934 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BD93B);  // 001BD936 call 0x0011DB70
    if (c.eax == c.edi) {  // 001BD93D jnz 0x001BD951
        c.eax = R32(0x922EC0u);  // 001BD93F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001BD944 push eax
        Push(c, 0x94CE2DCBu);  // 001BD945 push 0x94CE2DCB
        c.ecx = c.esi;  // 001BD94A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BD951);  // 001BD94C call 0x0011EA10
    }
    W32(c.eax, R32(c.eax) - 1u);  // 001BD951 dec [eax]
loc_001BD953:
    c.eax = R32(c.esp + 0x10u);  // 001BD953 mov eax, [esp+0x10]
    c.ebp = R32(c.esp + 0x1A4u);  // 001BD957 mov ebp, [esp+0x1A4]
    c.ebx = c.ebx + 1u;  // 001BD95E inc ebx
    c.eax = c.eax + 0x4u;  // 001BD95F add eax, 0x04
    W32(c.esp + 0x10u, c.eax);  // 001BD962 mov [esp+0x10], eax
    goto loc_001BD638;  // 001BD966 jmp 0x001BD638
loc_001BD96B:
    CallAt(c, 0x0011DB20, 0x001BD970);  // 001BD96B call 0x0011DB20
    c.esi = c.eax;  // 001BD970 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BD972 add esp, 0x04
    if (c.esi == c.edi) {  // 001BD977 jnz 0x001BD97E
        c.esi = 0x922E94u;  // 001BD979 mov esi, 0x922E94
    }
    Push(c, 0x14B95ADAu);  // 001BD97E push 0x14B95ADA
    c.ecx = c.esi;  // 001BD983 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BD98A);  // 001BD985 call 0x0011DB70
    if (c.eax == c.edi) {  // 001BD98C jnz 0x001BD9A8
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001BD98E mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x40u, uint8_t((c.eax & 0xFF)));  // 001BD993 mov byte ptr [esp+0x40], al
        c.ecx = R32(c.esp + 0x40u);  // 001BD997 mov ecx, [esp+0x40]
        Push(c, c.ecx);  // 001BD99B push ecx
        Push(c, 0x14B95ADAu);  // 001BD99C push 0x14B95ADA
        c.ecx = c.esi;  // 001BD9A1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BD9A8);  // 001BD9A3 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 001BD9A8 mov byte ptr [eax], 0x00
    goto loc_001BC830;  // 001BD9AB jmp 0x001BC830
loc_001BD9B0:
    c.ebx = 0u;  // 001BD9B0 xor ebx, ebx
    goto loc_001BD9B8;  // 001BD9B2 jmp 0x001BD9B8
loc_001BD9B4:
    c.ebp = R32(c.esp + 0x1Cu);  // 001BD9B4 mov ebp, [esp+0x1C]
loc_001BD9B8:
    c.eax = R32(0x8CD778u);  // 001BD9B8 mov eax, [0x008CD778]
    c.eax = c.eax - c.ebp;  // 001BD9BD sub eax, ebp
    c.edx = 0u;  // 001BD9BF xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 001BD9C3 setnle dl
    W32(c.esp + 0x10u, c.eax);  // 001BD9C6 mov [esp+0x10], eax
    c.eax = c.edx;  // 001BD9CA mov eax, edx
    if (c.eax == c.ebx) goto loc_001BC830;  // 001BD9CE jz 0x001BC830
    c.esi = R32(c.esp + 0x1A4u);  // 001BD9D4 mov esi, [esp+0x1A4]
    c.eax = 0xCE19D6B0u;  // 001BD9DB mov eax, 0xCE19D6B0
    Push(c, c.eax);  // 001BD9E0 push eax
    Push(c, c.ecx);  // 001BD9E1 push ecx
    c.eax = c.esp;  // 001BD9E2 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001BD9E4 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001BD9E8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x001BD9EF);  // 001BD9EA call 0x0011E570
    Push(c, c.esi);  // 001BD9EF push esi
    CallAt(c, 0x0011DB20, 0x001BD9F5);  // 001BD9F0 call 0x0011DB20
    c.esi = c.eax;  // 001BD9F5 mov esi, eax
    c.edi = 0u;  // 001BD9F7 xor edi, edi
    c.esp = c.esp + 0xCu;  // 001BD9F9 add esp, 0x0C
    if (c.esi == c.edi) {  // 001BD9FE jnz 0x001BDA05
        c.esi = 0x922E94u;  // 001BDA00 mov esi, 0x922E94
    }
    Push(c, 0x14B95ADAu);  // 001BDA05 push 0x14B95ADA
    c.ecx = c.esi;  // 001BDA0A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BDA11);  // 001BDA0C call 0x0011DB70
    if (c.eax == c.edi) {  // 001BDA13 jnz 0x001BDA2F
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001BDA15 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x48u, uint8_t((c.eax & 0xFF)));  // 001BDA1A mov byte ptr [esp+0x48], al
        c.ecx = R32(c.esp + 0x48u);  // 001BDA1E mov ecx, [esp+0x48]
        Push(c, c.ecx);  // 001BDA22 push ecx
        Push(c, 0x14B95ADAu);  // 001BDA23 push 0x14B95ADA
        c.ecx = c.esi;  // 001BDA28 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BDA2F);  // 001BDA2A call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 001BDA2F mov byte ptr [eax], 0x01
    c.ebp = 0u;  // 001BDA32 xor ebp, ebp
    c.ebx = 0x1u;  // 001BDA34 mov ebx, 0x01
    c.esp = c.esp;  // 001BDA39 lea esp, [esp]
loc_001BDA40:
    c.edx = R32(c.esp + 0x1A4u);  // 001BDA40 mov edx, [esp+0x1A4]
    Push(c, c.edx);  // 001BDA47 push edx
    CallAt(c, 0x0011DB20, 0x001BDA4D);  // 001BDA48 call 0x0011DB20
    c.esi = c.eax;  // 001BDA4D mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BDA4F add esp, 0x04
    if (c.esi == c.edi) {  // 001BDA54 jnz 0x001BDA5B
        c.esi = 0x922E94u;  // 001BDA56 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BDA5B push 0x8969D6D6
    c.ecx = c.esi;  // 001BDA60 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BDA67);  // 001BDA62 call 0x0011DB70
    if (c.eax == c.edi) {  // 001BDA69 jnz 0x001BDAA4
        W32(c.esp + 0xE0u, c.edi);  // 001BDA6B mov [esp+0xE0], edi
        W32(c.esp + 0xE4u, c.edi);  // 001BDA72 mov [esp+0xE4], edi
        W32(c.esp + 0xE8u, c.edi);  // 001BDA79 mov [esp+0xE8], edi
        c.eax = c.esp + 0xE0u;  // 001BDA80 lea eax, [esp+0xE0]
        Push(c, c.eax);  // 001BDA87 push eax
        Push(c, 0x8969D6D6u);  // 001BDA88 push 0x8969D6D6
        c.ecx = c.esi;  // 001BDA8D mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x14u));  // 001BDA8F mov byte ptr [esp+0x1A4], 0x14
        CallAt(c, 0x0045CC80, 0x001BDA9C);  // 001BDA97 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BDA9C mov byte ptr [esp+0x19C], 0x01
    }
    c.eax = R32(c.eax);  // 001BDAA4 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 001BDAA6 mov eax, [eax+0x08]
    c.edx = 0u;  // 001BDAA9 xor edx, edx
    c.ecx = c.ebx - 0x1u;  // 001BDAAB lea ecx, [ebx-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 001BDAB0 setl dl
    c.eax = c.edx;  // 001BDAB3 mov eax, edx
    if (c.eax == c.edi) goto loc_001BDE88;  // 001BDAB7 jz 0x001BDE88
    c.eax = R32(c.esp + 0x1A4u);  // 001BDABD mov eax, [esp+0x1A4]
    Push(c, c.eax);  // 001BDAC4 push eax
    CallAt(c, 0x0011DB20, 0x001BDACA);  // 001BDAC5 call 0x0011DB20
    c.esi = c.eax;  // 001BDACA mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BDACC add esp, 0x04
    if (c.esi == c.edi) {  // 001BDAD1 jnz 0x001BDAD8
        c.esi = 0x922E94u;  // 001BDAD3 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BDAD8 push 0x8969D6D6
    c.ecx = c.esi;  // 001BDADD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BDAE4);  // 001BDADF call 0x0011DB70
    if (c.eax == c.edi) {  // 001BDAE6 jnz 0x001BDB21
        W32(c.esp + 0xF8u, c.edi);  // 001BDAE8 mov [esp+0xF8], edi
        W32(c.esp + 0xFCu, c.edi);  // 001BDAEF mov [esp+0xFC], edi
        W32(c.esp + 0x100u, c.edi);  // 001BDAF6 mov [esp+0x100], edi
        c.ecx = c.esp + 0xF8u;  // 001BDAFD lea ecx, [esp+0xF8]
        Push(c, c.ecx);  // 001BDB04 push ecx
        Push(c, 0x8969D6D6u);  // 001BDB05 push 0x8969D6D6
        c.ecx = c.esi;  // 001BDB0A mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x15u));  // 001BDB0C mov byte ptr [esp+0x1A4], 0x15
        CallAt(c, 0x0045CC80, 0x001BDB19);  // 001BDB14 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BDB19 mov byte ptr [esp+0x19C], 0x01
    }
    c.esi = R32(c.eax);  // 001BDB21 mov esi, [eax]
    c.ecx = R32(c.esi + 0x8u);  // 001BDB23 mov ecx, [esi+0x08]
    c.eax = c.ebx - 0x1u;  // 001BDB26 lea eax, [ebx-0x01]
    if (c.eax >= c.ecx) {  // 001BDB2B jb 0x001BDB39
        c.edx = c.ebx + 0x3u;  // 001BDB2D lea edx, [ebx+0x03]
        Push(c, c.edx);  // 001BDB30 push edx
        Push(c, c.ebx);  // 001BDB31 push ebx
        c.ecx = c.esi;  // 001BDB32 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BDB39);  // 001BDB34 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BDB39 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 001BDB3B add eax, ebp
    c.eax = R32(c.eax);  // 001BDB3D mov eax, [eax]
    Push(c, c.eax);  // 001BDB3F push eax
    CallAt(c, R32(0x922214u), 0x001BDB46);  // 001BDB40 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001BDB46 add esp, 0x04
    if (c.eax == 0) goto loc_001BDE79;  // 001BDB4B jz 0x001BDE79
    c.ecx = R32(c.esp + 0x1A4u);  // 001BDB51 mov ecx, [esp+0x1A4]
    Push(c, c.ecx);  // 001BDB58 push ecx
    CallAt(c, 0x0011DB20, 0x001BDB5E);  // 001BDB59 call 0x0011DB20
    c.esi = c.eax;  // 001BDB5E mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BDB60 add esp, 0x04
    if (c.esi == c.edi) {  // 001BDB65 jnz 0x001BDB6C
        c.esi = 0x922E94u;  // 001BDB67 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BDB6C push 0x8969D6D6
    c.ecx = c.esi;  // 001BDB71 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BDB78);  // 001BDB73 call 0x0011DB70
    if (c.eax == c.edi) {  // 001BDB7A jnz 0x001BDBB5
        W32(c.esp + 0x110u, c.edi);  // 001BDB7C mov [esp+0x110], edi
        W32(c.esp + 0x114u, c.edi);  // 001BDB83 mov [esp+0x114], edi
        W32(c.esp + 0x118u, c.edi);  // 001BDB8A mov [esp+0x118], edi
        c.edx = c.esp + 0x110u;  // 001BDB91 lea edx, [esp+0x110]
        Push(c, c.edx);  // 001BDB98 push edx
        Push(c, 0x8969D6D6u);  // 001BDB99 push 0x8969D6D6
        c.ecx = c.esi;  // 001BDB9E mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x16u));  // 001BDBA0 mov byte ptr [esp+0x1A4], 0x16
        CallAt(c, 0x0045CC80, 0x001BDBAD);  // 001BDBA8 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BDBAD mov byte ptr [esp+0x19C], 0x01
    }
    c.esi = R32(c.eax);  // 001BDBB5 mov esi, [eax]
    c.ecx = R32(c.esi + 0x8u);  // 001BDBB7 mov ecx, [esi+0x08]
    c.eax = c.ebx - 0x1u;  // 001BDBBA lea eax, [ebx-0x01]
    if (c.eax >= c.ecx) {  // 001BDBBF jb 0x001BDBCD
        c.eax = c.ebx + 0x3u;  // 001BDBC1 lea eax, [ebx+0x03]
        Push(c, c.eax);  // 001BDBC4 push eax
        Push(c, c.ebx);  // 001BDBC5 push ebx
        c.ecx = c.esi;  // 001BDBC6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BDBCD);  // 001BDBC8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BDBCD mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 001BDBCF add eax, ebp
    c.eax = R32(c.eax);  // 001BDBD1 mov eax, [eax]
    Push(c, c.eax);  // 001BDBD3 push eax
    CallAt(c, R32(0x922210u), 0x001BDBDA);  // 001BDBD4 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001BDBDA add esp, 0x04
    if (c.eax == 0) goto loc_001BDE79;  // 001BDBDF jz 0x001BDE79
    c.ecx = R32(c.esp + 0x1A4u);  // 001BDBE5 mov ecx, [esp+0x1A4]
    Push(c, c.ecx);  // 001BDBEC push ecx
    CallAt(c, 0x0011DB20, 0x001BDBF2);  // 001BDBED call 0x0011DB20
    c.esi = c.eax;  // 001BDBF2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BDBF4 add esp, 0x04
    if (c.esi == c.edi) {  // 001BDBF9 jnz 0x001BDC00
        c.esi = 0x922E94u;  // 001BDBFB mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BDC00 push 0x8969D6D6
    c.ecx = c.esi;  // 001BDC05 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BDC0C);  // 001BDC07 call 0x0011DB70
    if (c.eax == c.edi) {  // 001BDC0E jnz 0x001BDC50
        W32(c.esp + 0x128u, c.edi);  // 001BDC10 mov [esp+0x128], edi
        W32(c.esp + 0x12Cu, c.edi);  // 001BDC17 mov [esp+0x12C], edi
        W32(c.esp + 0x130u, c.edi);  // 001BDC1E mov [esp+0x130], edi
        c.edx = c.esp + 0x128u;  // 001BDC25 lea edx, [esp+0x128]
        Push(c, c.edx);  // 001BDC2C push edx
        Push(c, 0x8969D6D6u);  // 001BDC2D push 0x8969D6D6
        c.ecx = c.esi;  // 001BDC32 mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x17u));  // 001BDC34 mov byte ptr [esp+0x1A4], 0x17
        CallAt(c, 0x0045CC80, 0x001BDC41);  // 001BDC3C call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BDC41 mov byte ptr [esp+0x19C], 0x01
        c.esp = c.esp;  // 001BDC49 lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 001BDC50 mov esi, [eax]
    c.ecx = R32(c.esi + 0x8u);  // 001BDC52 mov ecx, [esi+0x08]
    c.eax = c.ebx - 0x1u;  // 001BDC55 lea eax, [ebx-0x01]
    if (c.eax >= c.ecx) {  // 001BDC5A jb 0x001BDC68
        c.eax = c.ebx + 0x3u;  // 001BDC5C lea eax, [ebx+0x03]
        Push(c, c.eax);  // 001BDC5F push eax
        Push(c, c.ebx);  // 001BDC60 push ebx
        c.ecx = c.esi;  // 001BDC61 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BDC68);  // 001BDC63 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BDC68 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 001BDC6A add eax, ebp
    c.eax = R32(c.eax);  // 001BDC6C mov eax, [eax]
    Push(c, c.eax);  // 001BDC6E push eax
    CallAt(c, 0x0011DB20, 0x001BDC74);  // 001BDC6F call 0x0011DB20
    c.esi = c.eax;  // 001BDC74 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BDC76 add esp, 0x04
    if (c.esi == c.edi) {  // 001BDC7B jnz 0x001BDC82
        c.esi = 0x922E94u;  // 001BDC7D mov esi, 0x922E94
    }
    Push(c, 0x94CE2DCBu);  // 001BDC82 push 0x94CE2DCB
    c.ecx = c.esi;  // 001BDC87 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BDC8E);  // 001BDC89 call 0x0011DB70
    if (c.eax == c.edi) {  // 001BDC90 jnz 0x001BDCA4
        c.eax = R32(0x922EC0u);  // 001BDC92 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001BDC97 push eax
        Push(c, 0x94CE2DCBu);  // 001BDC98 push 0x94CE2DCB
        c.ecx = c.esi;  // 001BDC9D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BDCA4);  // 001BDC9F call 0x0011EA10
    }
    if (R32(c.eax) == c.edi) goto loc_001BDE79;  // 001BDCA6 jz 0x001BDE79
    c.ecx = R32(c.esp + 0x1A4u);  // 001BDCAC mov ecx, [esp+0x1A4]
    Push(c, c.ecx);  // 001BDCB3 push ecx
    CallAt(c, 0x0011DB20, 0x001BDCB9);  // 001BDCB4 call 0x0011DB20
    c.esi = c.eax;  // 001BDCB9 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BDCBB add esp, 0x04
    if (c.esi == c.edi) {  // 001BDCC0 jnz 0x001BDCC7
        c.esi = 0x922E94u;  // 001BDCC2 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BDCC7 push 0x8969D6D6
    c.ecx = c.esi;  // 001BDCCC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BDCD3);  // 001BDCCE call 0x0011DB70
    if (c.eax == c.edi) {  // 001BDCD5 jnz 0x001BDD10
        W32(c.esp + 0x140u, c.edi);  // 001BDCD7 mov [esp+0x140], edi
        W32(c.esp + 0x144u, c.edi);  // 001BDCDE mov [esp+0x144], edi
        W32(c.esp + 0x148u, c.edi);  // 001BDCE5 mov [esp+0x148], edi
        c.edx = c.esp + 0x140u;  // 001BDCEC lea edx, [esp+0x140]
        Push(c, c.edx);  // 001BDCF3 push edx
        Push(c, 0x8969D6D6u);  // 001BDCF4 push 0x8969D6D6
        c.ecx = c.esi;  // 001BDCF9 mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x18u));  // 001BDCFB mov byte ptr [esp+0x1A4], 0x18
        CallAt(c, 0x0045CC80, 0x001BDD08);  // 001BDD03 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BDD08 mov byte ptr [esp+0x19C], 0x01
    }
    c.esi = R32(c.eax);  // 001BDD10 mov esi, [eax]
    c.ecx = R32(c.esi + 0x8u);  // 001BDD12 mov ecx, [esi+0x08]
    c.eax = c.ebx - 0x1u;  // 001BDD15 lea eax, [ebx-0x01]
    if (c.eax >= c.ecx) {  // 001BDD1A jb 0x001BDD28
        c.eax = c.ebx + 0x3u;  // 001BDD1C lea eax, [ebx+0x03]
        Push(c, c.eax);  // 001BDD1F push eax
        Push(c, c.ebx);  // 001BDD20 push ebx
        c.ecx = c.esi;  // 001BDD21 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BDD28);  // 001BDD23 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BDD28 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 001BDD2A add eax, ebp
    c.eax = R32(c.eax);  // 001BDD2C mov eax, [eax]
    Push(c, 0xB633D42Eu);  // 001BDD2E push 0xB633D42E
    Push(c, c.eax);  // 001BDD33 push eax
    CallAt(c, R32(0x9221A4u), 0x001BDD3A);  // 001BDD34 call [0x009221A4]
    c.ecx = R32(c.esp + 0x1ACu);  // 001BDD3A mov ecx, [esp+0x1AC]
    Push(c, c.ecx);  // 001BDD41 push ecx
    CallAt(c, 0x0011DB20, 0x001BDD47);  // 001BDD42 call 0x0011DB20
    c.esi = c.eax;  // 001BDD47 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001BDD49 add esp, 0x0C
    if (c.esi == c.edi) {  // 001BDD4E jnz 0x001BDD55
        c.esi = 0x922E94u;  // 001BDD50 mov esi, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BDD55 push 0x8969D6D6
    c.ecx = c.esi;  // 001BDD5A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BDD61);  // 001BDD5C call 0x0011DB70
    if (c.eax == c.edi) {  // 001BDD63 jnz 0x001BDDA0
        W32(c.esp + 0x158u, c.edi);  // 001BDD65 mov [esp+0x158], edi
        W32(c.esp + 0x15Cu, c.edi);  // 001BDD6C mov [esp+0x15C], edi
        W32(c.esp + 0x160u, c.edi);  // 001BDD73 mov [esp+0x160], edi
        c.edx = c.esp + 0x158u;  // 001BDD7A lea edx, [esp+0x158]
        Push(c, c.edx);  // 001BDD81 push edx
        Push(c, 0x8969D6D6u);  // 001BDD82 push 0x8969D6D6
        c.ecx = c.esi;  // 001BDD87 mov ecx, esi
        W8(c.esp + 0x1A4u, uint8_t(0x19u));  // 001BDD89 mov byte ptr [esp+0x1A4], 0x19
        CallAt(c, 0x0045CC80, 0x001BDD96);  // 001BDD91 call 0x0045CC80
        W8(c.esp + 0x19Cu, uint8_t(0x1u));  // 001BDD96 mov byte ptr [esp+0x19C], 0x01
        c.edi = c.edi;  // 001BDD9E mov edi, edi
    }
    c.esi = R32(c.eax);  // 001BDDA0 mov esi, [eax]
    c.ecx = R32(c.esi + 0x8u);  // 001BDDA2 mov ecx, [esi+0x08]
    c.eax = c.ebx - 0x1u;  // 001BDDA5 lea eax, [ebx-0x01]
    if (c.eax >= c.ecx) {  // 001BDDAA jb 0x001BDDB8
        c.eax = c.ebx + 0x3u;  // 001BDDAC lea eax, [ebx+0x03]
        Push(c, c.eax);  // 001BDDAF push eax
        Push(c, c.ebx);  // 001BDDB0 push ebx
        c.ecx = c.esi;  // 001BDDB1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BDDB8);  // 001BDDB3 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BDDB8 mov eax, [esi]
    c.edx = R32(c.eax + c.ebp * 1);  // 001BDDBA mov edx, [eax+ebp*1]
    Push(c, c.ecx);  // 001BDDBD push ecx
    c.eax = c.eax + c.ebp;  // 001BDDBE add eax, ebp
    c.ecx = c.esp;  // 001BDDC0 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001BDDC2 mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 001BDDC6 mov [ecx], edx
    CallAt(c, 0x0018F7F0, 0x001BDDCD);  // 001BDDC8 call 0x0018F7F0
    W32(c.eax, c.edi);  // 001BDDCD mov [eax], edi
    c.eax = R32(c.esp + 0x1A8u);  // 001BDDCF mov eax, [esp+0x1A8]
    Push(c, c.eax);  // 001BDDD6 push eax
    CallAt(c, 0x0011DB20, 0x001BDDDC);  // 001BDDD7 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 001BDDDC add esp, 0x08
    if (c.eax == c.edi) {  // 001BDDE1 jnz 0x001BDDE8
        c.eax = 0x922E94u;  // 001BDDE3 mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001BDDE8 push 0x605894E
    c.ecx = c.eax;  // 001BDDED mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BDDF4);  // 001BDDEF call 0x0045CD50
    c.esi = c.eax;  // 001BDDF4 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.edi) {  // 001BDDF9 jnbe 0x001BDE06
        Push(c, 0x4u);  // 001BDDFB push 0x04
        Push(c, 0x1u);  // 001BDDFD push 0x01
        c.ecx = c.esi;  // 001BDDFF mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BDE06);  // 001BDE01 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 001BDE06 mov esi, [esi]
    c.ecx = R32(c.esp + 0x1A4u);  // 001BDE08 mov ecx, [esp+0x1A4]
    Push(c, c.esi);  // 001BDE0F push esi
    Push(c, c.ecx);  // 001BDE10 push ecx
    CallAt(c, 0x0011DB20, 0x001BDE16);  // 001BDE11 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BDE16 add esp, 0x04
    if (c.eax == c.edi) {  // 001BDE1B jnz 0x001BDE22
        c.eax = 0x922E94u;  // 001BDE1D mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BDE22 push 0x8969D6D6
    c.ecx = c.eax;  // 001BDE27 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BDE2E);  // 001BDE29 call 0x0045CD50
    c.esi = c.eax;  // 001BDE2E mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 001BDE30 mov ecx, [esi+0x08]
    c.eax = c.ebx - 0x1u;  // 001BDE33 lea eax, [ebx-0x01]
    if (c.eax >= c.ecx) {  // 001BDE38 jb 0x001BDE46
        c.edx = c.ebx + 0x3u;  // 001BDE3A lea edx, [ebx+0x03]
        Push(c, c.edx);  // 001BDE3D push edx
        Push(c, c.ebx);  // 001BDE3E push ebx
        c.ecx = c.esi;  // 001BDE3F mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BDE46);  // 001BDE41 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BDE46 mov eax, [esi]
    Push(c, c.ecx);  // 001BDE48 push ecx
    c.ecx = c.esp;  // 001BDE49 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001BDE4B mov [esp+0x28], esp
    Push(c, 0x199200u);  // 001BDE4F push 0x199200
    Push(c, c.edi);  // 001BDE54 push edi
    Push(c, c.edi);  // 001BDE55 push edi
    c.eax = c.eax + c.ebp;  // 001BDE56 add eax, ebp
    c.eax = R32(c.eax);  // 001BDE58 mov eax, [eax]
    Push(c, c.edi);  // 001BDE5A push edi
    Push(c, c.edi);  // 001BDE5B push edi
    W32(c.ecx, c.eax);  // 001BDE5C mov [ecx], eax
    CallAt(c, 0x0045A6D0, 0x001BDE63);  // 001BDE5E call 0x0045A6D0
    c.edx = R32(c.esp + 0x2Cu);  // 001BDE63 mov edx, [esp+0x2C]
    c.edx = c.edx - 1u;  // 001BDE67 dec edx
    Push(c, 0x3F800000u);  // 001BDE68 push 0x3F800000
    W32(c.esp + 0x30u, c.edx);  // 001BDE6D mov [esp+0x30], edx
    CallAt(c, 0x0011E4F0, 0x001BDE76);  // 001BDE71 call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 001BDE76 add esp, 0x20
loc_001BDE79:
    if (R32(c.esp + 0x10u) == c.edi) goto loc_001BDE88;  // 001BDE7D jz 0x001BDE88
    c.ebx = c.ebx + 1u;  // 001BDE7F inc ebx
    c.ebp = c.ebp + 0x4u;  // 001BDE80 add ebp, 0x04
    goto loc_001BDA40;  // 001BDE83 jmp 0x001BDA40
loc_001BDE88:
    c.ecx = R32(c.esp + 0x1A4u);  // 001BDE88 mov ecx, [esp+0x1A4]
    Push(c, c.ecx);  // 001BDE8F push ecx
    CallAt(c, 0x0011DB20, 0x001BDE95);  // 001BDE90 call 0x0011DB20
    c.esi = c.eax;  // 001BDE95 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BDE97 add esp, 0x04
    if (c.esi == c.edi) {  // 001BDE9C jnz 0x001BDEA3
        c.esi = 0x922E94u;  // 001BDE9E mov esi, 0x922E94
    }
    Push(c, 0x14B95ADAu);  // 001BDEA3 push 0x14B95ADA
    c.ecx = c.esi;  // 001BDEA8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BDEAF);  // 001BDEAA call 0x0011DB70
    if (c.eax == c.edi) {  // 001BDEB1 jnz 0x001BDECE
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 001BDEB3 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x3Cu, uint8_t((c.edx & 0xFF)));  // 001BDEB9 mov byte ptr [esp+0x3C], dl
        c.eax = R32(c.esp + 0x3Cu);  // 001BDEBD mov eax, [esp+0x3C]
        Push(c, c.eax);  // 001BDEC1 push eax
        Push(c, 0x14B95ADAu);  // 001BDEC2 push 0x14B95ADA
        c.ecx = c.esi;  // 001BDEC7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BDECE);  // 001BDEC9 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 001BDECE mov byte ptr [eax], 0x00
    goto loc_001BC830;  // 001BDED1 jmp 0x001BC830
loc_001BDED6:
    c.esi = R32(c.esp + 0x1A4u);  // 001BDED6 mov esi, [esp+0x1A4]
    c.ecx = c.ecx;  // 001BDEDD lea ecx, [ecx]
loc_001BDEE0:
    Push(c, 0x40A00000u);  // 001BDEE0 push 0x40A00000
    Push(c, 0x40400000u);  // 001BDEE5 push 0x40400000
    CallAt(c, R32(0x922238u), 0x001BDEF0);  // 001BDEEA call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 001BDEF0 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 001BDEF4 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x001BDEFC);  // 001BDEF7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001BDEFC add esp, 0x04
    c.ebx = 0u;  // 001BDEFF xor ebx, ebx
    c.ebp = 0x1u;  // 001BDF01 mov ebp, 0x01
loc_001BDF06:
    Push(c, c.esi);  // 001BDF06 push esi
    CallAt(c, 0x0011DB20, 0x001BDF0C);  // 001BDF07 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BDF0C add esp, 0x04
    if (c.eax == 0) {  // 001BDF11 jnz 0x001BDF18
        c.eax = 0x922E94u;  // 001BDF13 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BDF18 push 0x8969D6D6
    c.ecx = c.eax;  // 001BDF1D mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BDF24);  // 001BDF1F call 0x0045CD50
    c.edx = R32(c.eax + 0x8u);  // 001BDF24 mov edx, [eax+0x08]
    c.ecx = c.ebp - 0x1u;  // 001BDF27 lea ecx, [ebp-0x01]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_001BDEE0;  // 001BDF2C jnl 0x001BDEE0
    Push(c, c.esi);  // 001BDF2E push esi
    CallAt(c, 0x0011DB20, 0x001BDF34);  // 001BDF2F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BDF34 add esp, 0x04
    if (c.eax == 0) {  // 001BDF39 jnz 0x001BDF40
        c.eax = 0x922E94u;  // 001BDF3B mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BDF40 push 0x8969D6D6
    c.ecx = c.eax;  // 001BDF45 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BDF4C);  // 001BDF47 call 0x0045CD50
    c.esi = c.eax;  // 001BDF4C mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 001BDF4E mov eax, [esi+0x08]
    c.edi = c.ebp - 0x1u;  // 001BDF51 lea edi, [ebp-0x01]
    if (c.edi >= c.eax) {  // 001BDF56 jb 0x001BDF64
        c.edx = c.ebp + 0x3u;  // 001BDF58 lea edx, [ebp+0x03]
        Push(c, c.edx);  // 001BDF5B push edx
        Push(c, c.ebp);  // 001BDF5C push ebp
        c.ecx = c.esi;  // 001BDF5D mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BDF64);  // 001BDF5F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BDF64 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 001BDF66 add eax, ebx
    c.eax = R32(c.eax);  // 001BDF68 mov eax, [eax]
    Push(c, c.eax);  // 001BDF6A push eax
    CallAt(c, R32(0x922214u), 0x001BDF71);  // 001BDF6B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001BDF71 add esp, 0x04
    if (c.eax == 0) goto loc_001BE155;  // 001BDF76 jz 0x001BE155
    c.ecx = R32(c.esp + 0x1A4u);  // 001BDF7C mov ecx, [esp+0x1A4]
    Push(c, c.ecx);  // 001BDF83 push ecx
    CallAt(c, 0x0011DB20, 0x001BDF89);  // 001BDF84 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BDF89 add esp, 0x04
    if (c.eax == 0) {  // 001BDF8E jnz 0x001BDF95
        c.eax = 0x922E94u;  // 001BDF90 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BDF95 push 0x8969D6D6
    c.ecx = c.eax;  // 001BDF9A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BDFA1);  // 001BDF9C call 0x0045CD50
    c.esi = c.eax;  // 001BDFA1 mov esi, eax
    if (c.edi >= R32(c.esi + 0x8u)) {  // 001BDFA6 jb 0x001BDFB4
        c.edx = c.ebp + 0x3u;  // 001BDFA8 lea edx, [ebp+0x03]
        Push(c, c.edx);  // 001BDFAB push edx
        Push(c, c.ebp);  // 001BDFAC push ebp
        c.ecx = c.esi;  // 001BDFAD mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BDFB4);  // 001BDFAF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BDFB4 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 001BDFB6 add eax, ebx
    c.eax = R32(c.eax);  // 001BDFB8 mov eax, [eax]
    Push(c, c.eax);  // 001BDFBA push eax
    CallAt(c, R32(0x922210u), 0x001BDFC1);  // 001BDFBB call [0x00922210]
    c.esp = c.esp + 0x4u;  // 001BDFC1 add esp, 0x04
    if (c.eax == 0) goto loc_001BE155;  // 001BDFC6 jz 0x001BE155
    c.eax = R32(c.esp + 0x1A4u);  // 001BDFCC mov eax, [esp+0x1A4]
    Push(c, c.eax);  // 001BDFD3 push eax
    CallAt(c, 0x0011DB20, 0x001BDFD9);  // 001BDFD4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BDFD9 add esp, 0x04
    if (c.eax == 0) {  // 001BDFDE jnz 0x001BDFE5
        c.eax = 0x922E94u;  // 001BDFE0 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BDFE5 push 0x8969D6D6
    c.ecx = c.eax;  // 001BDFEA mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BDFF1);  // 001BDFEC call 0x0045CD50
    c.esi = c.eax;  // 001BDFF1 mov esi, eax
    if (c.edi >= R32(c.esi + 0x8u)) {  // 001BDFF6 jb 0x001BE004
        c.ecx = c.ebp + 0x3u;  // 001BDFF8 lea ecx, [ebp+0x03]
        Push(c, c.ecx);  // 001BDFFB push ecx
        Push(c, c.ebp);  // 001BDFFC push ebp
        c.ecx = c.esi;  // 001BDFFD mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BE004);  // 001BDFFF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BE004 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 001BE006 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 001BE009 add eax, ebx
    Push(c, 0xB633D42Eu);  // 001BE00B push 0xB633D42E
    Push(c, c.edx);  // 001BE010 push edx
    CallAt(c, R32(0x9221A4u), 0x001BE017);  // 001BE011 call [0x009221A4]
    c.eax = R32(c.esp + 0x1ACu);  // 001BE017 mov eax, [esp+0x1AC]
    Push(c, c.eax);  // 001BE01E push eax
    CallAt(c, 0x0011DB20, 0x001BE024);  // 001BE01F call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 001BE024 add esp, 0x0C
    if (c.eax == 0) {  // 001BE029 jnz 0x001BE030
        c.eax = 0x922E94u;  // 001BE02B mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BE030 push 0x8969D6D6
    c.ecx = c.eax;  // 001BE035 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BE03C);  // 001BE037 call 0x0045CD50
    c.esi = c.eax;  // 001BE03C mov esi, eax
    if (c.edi >= R32(c.esi + 0x8u)) {  // 001BE041 jb 0x001BE04F
        c.ecx = c.ebp + 0x3u;  // 001BE043 lea ecx, [ebp+0x03]
        Push(c, c.ecx);  // 001BE046 push ecx
        Push(c, c.ebp);  // 001BE047 push ebp
        c.ecx = c.esi;  // 001BE048 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BE04F);  // 001BE04A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BE04F mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 001BE051 add eax, ebx
    c.eax = R32(c.eax);  // 001BE053 mov eax, [eax]
    Push(c, c.eax);  // 001BE055 push eax
    CallAt(c, 0x0011DB20, 0x001BE05B);  // 001BE056 call 0x0011DB20
    c.esi = c.eax;  // 001BE05B mov esi, eax
    c.esp = c.esp + 0x4u;  // 001BE05D add esp, 0x04
    if (c.esi == 0) {  // 001BE062 jnz 0x001BE069
        c.esi = 0x922E94u;  // 001BE064 mov esi, 0x922E94
    }
    Push(c, 0x94CE2DCBu);  // 001BE069 push 0x94CE2DCB
    c.ecx = c.esi;  // 001BE06E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001BE075);  // 001BE070 call 0x0011DB70
    if (c.eax == 0) {  // 001BE077 jnz 0x001BE08B
        c.eax = R32(0x922EC0u);  // 001BE079 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001BE07E push eax
        Push(c, 0x94CE2DCBu);  // 001BE07F push 0x94CE2DCB
        c.ecx = c.esi;  // 001BE084 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001BE08B);  // 001BE086 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x1A4u);  // 001BE08B mov edx, [esp+0x1A4]
    Push(c, c.edx);  // 001BE092 push edx
    W32(c.eax, 0x0u);  // 001BE093 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x001BE09E);  // 001BE099 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BE09E add esp, 0x04
    if (c.eax == 0) {  // 001BE0A3 jnz 0x001BE0AA
        c.eax = 0x922E94u;  // 001BE0A5 mov eax, 0x922E94
    }
    Push(c, 0x605894Eu);  // 001BE0AA push 0x605894E
    c.ecx = c.eax;  // 001BE0AF mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BE0B6);  // 001BE0B1 call 0x0045CD50
    c.esi = c.eax;  // 001BE0B6 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 001BE0B8 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 001BE0BD jnbe 0x001BE0CA
        Push(c, 0x4u);  // 001BE0BF push 0x04
        Push(c, 0x1u);  // 001BE0C1 push 0x01
        c.ecx = c.esi;  // 001BE0C3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BE0CA);  // 001BE0C5 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x1A4u);  // 001BE0CA mov eax, [esp+0x1A4]
    c.edi = R32(c.esi);  // 001BE0D1 mov edi, [esi]
    Push(c, c.eax);  // 001BE0D3 push eax
    CallAt(c, 0x0011DB20, 0x001BE0D9);  // 001BE0D4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BE0D9 add esp, 0x04
    if (c.eax == 0) {  // 001BE0DE jnz 0x001BE0E5
        c.eax = 0x922E94u;  // 001BE0E0 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BE0E5 push 0x8969D6D6
    c.ecx = c.eax;  // 001BE0EA mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BE0F1);  // 001BE0EC call 0x0045CD50
    c.esi = c.eax;  // 001BE0F1 mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 001BE0F3 mov ecx, [esi+0x08]
    c.eax = c.ebp - 0x1u;  // 001BE0F6 lea eax, [ebp-0x01]
    if (c.eax >= c.ecx) {  // 001BE0FB jb 0x001BE109
        c.ecx = c.ebp + 0x3u;  // 001BE0FD lea ecx, [ebp+0x03]
        Push(c, c.ecx);  // 001BE100 push ecx
        Push(c, c.ebp);  // 001BE101 push ebp
        c.ecx = c.esi;  // 001BE102 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001BE109);  // 001BE104 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001BE109 mov eax, [esi]
    c.esi = R32(c.eax + c.ebx * 1);  // 001BE10B mov esi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 001BE10E add eax, ebx
    Push(c, 0x10u);  // 001BE110 push 0x10
    CallAt(c, R32(0x922928u), 0x001BE118);  // 001BE112 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001BE118 add esp, 0x04
    if (c.eax != 0) {  // 001BE11D jz 0x001BE136
        W32(c.eax, 0x7F4A28u);  // 001BE11F mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x199200u);  // 001BE125 mov dword ptr [eax+0x04], 0x199200
        W32(c.eax + 0x8u, c.esi);  // 001BE12C mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 001BE12F mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 001BE131 mov [eax+0x0C], edx
        goto loc_001BE138;  // 001BE134 jmp 0x001BE138
    }
    c.eax = 0u;  // 001BE136 xor eax, eax
loc_001BE138:
    Push(c, 0x0u);  // 001BE138 push 0x00
    Push(c, c.eax);  // 001BE13A push eax
    Push(c, c.esi);  // 001BE13B push esi
    Push(c, 0x0u);  // 001BE13C push 0x00
    Push(c, 0x0u);  // 001BE13E push 0x00
    Push(c, 0x0u);  // 001BE140 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001BE148);  // 001BE142 call [0x0092216C]
    Push(c, 0x3F800000u);  // 001BE148 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x001BE152);  // 001BE14D call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 001BE152 add esp, 0x1C
loc_001BE155:
    c.esi = R32(c.esp + 0x1A4u);  // 001BE155 mov esi, [esp+0x1A4]
    c.ebp = c.ebp + 1u;  // 001BE15C inc ebp
    c.ebx = c.ebx + 0x4u;  // 001BE15D add ebx, 0x04
    goto loc_001BDF06;  // 001BE160 jmp 0x001BDF06
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(001C1860) { decomp::BroScr_AnimFaceWait(ctx); }
DECOMP_FUNC(001B4130) { decomp::BroScr_HangarChainMoverThink(ctx); }
DECOMP_FUNC(001A2E70) { decomp::BroScr_WeaponClassFor(ctx); }
DECOMP_FUNC(001ADA20) { decomp::BroScr_HandleNoteTracks(ctx); }
DECOMP_FUNC(001CBC70) { decomp::BroScr_CoverAttack(ctx); }
DECOMP_FUNC(001D3980) { decomp::BroScr_FallbackThink(ctx); }
DECOMP_FUNC(001CA420) { decomp::BroScr_ForceShootThread(ctx); }
DECOMP_FUNC(001D8080) { decomp::BroScr_AnimScript_Death(ctx); }
DECOMP_FUNC(001D99E0) { decomp::Bro_run__main(ctx); }
DECOMP_FUNC(001DEAB0) { decomp::BroScr_MgTurretThink(ctx); }
DECOMP_FUNC(001BC7C0) { decomp::BroScr_HangarChainAIThink(ctx); }
