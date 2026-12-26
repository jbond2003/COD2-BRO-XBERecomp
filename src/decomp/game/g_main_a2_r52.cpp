// game / g_main, agent 2 round 52: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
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

// G_InitGame (00273790): the server game's init for a level: entities cleared, world and player made, the first zones waited for with the loading icon, weapon and vehicle files read, anim trees, actors, the vehicle pool, the map's entities spawned, configstrings
void G_InitGame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00273790 push ebp
    c.ebp = c.esp;  // 00273791 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00273793 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x94u;  // 00273796 sub esp, 0x94
    c.eax = R32(c.ebp + 0xCu);  // 0027379C mov eax, [ebp+0x0C]
    ua = c.eax;
    Push(c, c.ebx);  // 002737A1 push ebx
    Push(c, c.esi);  // 002737A2 push esi
    Push(c, c.edi);  // 002737A3 push edi
    if (ua == 0) goto loc_002739A6;  // 002737A4 jz 0x002739A6
    c.eax = R32(0x95F534u);  // 002737AA mov eax, [0x0095F534]
    Push(c, c.eax);  // 002737AF push eax
    CallAt(c, 0x002C3870, 0x002737B5);  // 002737B0 call 0x002C3870
    c.edi = R32(0x95F534u);  // 002737B5 mov edi, [0x0095F534]
    CallAt(c, 0x002DDEA0, 0x002737C0);  // 002737BB call 0x002DDEA0
    c.edi = R32(0x95F534u);  // 002737C0 mov edi, [0x0095F534]
    CallAt(c, 0x002DDF10, 0x002737CB);  // 002737C6 call 0x002DDF10
    c.eax = R32(0x927090u);  // 002737CB mov eax, [0x00927090]
    if (c.eax != 0) {  // 002737D2 jz 0x002737D6
        CallAt(c, c.eax, 0x002737D6);  // 002737D4 call eax
    }
    c.edi = R32(0x95F638u);  // 002737D6 mov edi, [0x0095F638]
    Push(c, 0x1u);  // 002737DC push 0x01
    c.esi = c.edi;  // 002737DE mov esi, edi
    CallAt(c, 0x0028CA90, 0x002737E5);  // 002737E0 call 0x0028CA90
    c.esi = R32(0x95F4F8u);  // 002737E5 mov esi, [0x0095F4F8]
    CallAt(c, 0x002AFC00, 0x002737F0);  // 002737EB call 0x002AFC00
    c.eax = R32(c.edi + 0x34u);  // 002737F0 mov eax, [edi+0x34]
    Push(c, c.eax);  // 002737F3 push eax
    c.ecx = c.edi;  // 002737F4 mov ecx, edi
    CallAt(c, 0x0028E550, 0x002737FB);  // 002737F6 call 0x0028E550
    if (c.eax != 0) {  // 002737FD jz 0x0027380D
        c.xmm[0] = X86Xmm{};  // 002737FF xorps xmm0, xmm0
        W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 00273802 movss [eax+0x34], xmm0
        W32(0x8D9D38u, R32(0x8D9D38u) + 1u);  // 00273807 inc [0x008D9D38]
    }
    c.eax = R32(0x95F4E0u);  // 0027380D mov eax, [0x0095F4E0]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x390u)));  // 00273812 mov cl, byte ptr [eax+0x390]
    ua = (c.ecx & 0xFF);
    c.esi = R32(0x95F640u);  // 0027381A mov esi, [0x0095F640]
    if (ua == 0) goto loc_0027386C;  // 00273820 jz 0x0027386C
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0027386C;  // 00273825 jz 0x0027386C
    LoadSS(c, 0, R32(c.eax + 0x384u));  // 00273827 movss xmm0, dword ptr [eax+0x384]
    LoadSS(c, 1, R32(c.eax + 0x38Cu));  // 0027382F movss xmm1, dword ptr [eax+0x38C]
    LoadSS(c, 2, R32(c.eax + 0x388u));  // 00273837 movss xmm2, dword ptr [eax+0x388]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0027383F movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00273845 movss [esp+0x28], xmm1
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0027384B movss [esp+0x24], xmm2
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00273851 movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00273857 movaps xmm0, [esp+0x20]
    c.edx = c.esp + 0x20u;  // 0027385C lea edx, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00273860 movaps [esp+0x20], xmm0
    CallAt(c, 0x0023CC80, 0x0027386A);  // 00273865 call 0x0023CC80
    goto loc_00273893;  // 0027386A jmp 0x00273893
loc_0027386C:
    c.ecx = c.esi + 0x1A0u;  // 0027386C lea ecx, [esi+0x1A0]
    c.edx = R32(c.ecx);  // 00273872 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 00273874 mov eax, [ecx+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00273877 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x8u);  // 0027387B mov edx, [ecx+0x08]
    W32(c.esp + 0x24u, c.eax);  // 0027387E mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0xCu);  // 00273882 mov eax, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.eax);  // 00273885 mov [esp+0x2C], eax
    c.eax = R32(c.esi + 0x1C0u);  // 00273889 mov eax, [esi+0x1C0]
    W32(c.esp + 0x28u, c.edx);  // 0027388F mov [esp+0x28], edx
loc_00273893:
    Push(c, 0x1u);  // 00273893 push 0x01
    c.ecx = c.esp + 0x24u;  // 00273895 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00273899 push ecx
    Push(c, c.eax);  // 0027389A push eax
    Push(c, c.esi);  // 0027389B push esi
    CallAt(c, 0x002914F0, 0x002738A1);  // 0027389C call 0x002914F0
    c.esi = 0x2u;  // 002738A1 mov esi, 0x02
loc_002738A6:
    CallAt(c, 0x00064660, 0x002738AB);  // 002738A6 call 0x00064660
    CallAt(c, 0x00064690, 0x002738B0);  // 002738AB call 0x00064690
    Push(c, 0xF3u);  // 002738B0 push 0xF3
    CallAt(c, 0x0005E430, 0x002738BA);  // 002738B5 call 0x0005E430
    c.edx = c.esp + 0x3Cu;  // 002738BA lea edx, [esp+0x3C]
    Push(c, c.edx);  // 002738BE push edx
    CallAt(c, 0x0005DDB0, 0x002738C4);  // 002738BF call 0x0005DDB0
    c.eax = c.esp + 0x40u;  // 002738C4 lea eax, [esp+0x40]
    Push(c, 0xFFFFFFFFu);  // 002738C8 push 0xFFFFFFFF
    Push(c, c.eax);  // 002738CA push eax
    CallAt(c, 0x0005DEB0, 0x002738D0);  // 002738CB call 0x0005DEB0
    c.ecx = c.esp + 0x48u;  // 002738D0 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 002738D4 push ecx
    CallAt(c, 0x0005E270, 0x002738DA);  // 002738D5 call 0x0005E270
    Push(c, 0x0u);  // 002738DA push 0x00
    CallAt(c, 0x002960A0, 0x002738E1);  // 002738DC call 0x002960A0
    c.esp = c.esp + 0x18u;  // 002738E1 add esp, 0x18
    CallAt(c, 0x00064EC0, 0x002738E9);  // 002738E4 call 0x00064EC0
    c.esi = c.esi - 1u;  // 002738E9 dec esi
    if (c.esi != 0) goto loc_002738A6;  // 002738EA jnz 0x002738A6
    c.eax = R32(0x95F638u);  // 002738EC mov eax, [0x0095F638]
    c.ebx = R32(0x92BDF0u);  // 002738F1 mov ebx, [0x0092BDF0]
    W32(0x92BDF0u, 0x1u);  // 002738F7 mov dword ptr [0x0092BDF0], 0x01
    c.esi = c.eax + 0x14u;  // 00273901 lea esi, [eax+0x14]
    W32(c.eax + 0x35Cu, 0x299780u);  // 00273904 mov dword ptr [eax+0x35C], 0x299780
    c.edi = c.eax;  // 0027390E mov edi, eax
    W8(c.esi, uint8_t(0x0u));  // 00273910 mov byte ptr [esi], 0x00
    W8(c.eax + 0x360u, uint8_t(0x0u));  // 00273913 mov byte ptr [eax+0x360], 0x00
    c.ebx = c.ebx;  // 0027391A lea ebx, [ebx]
loc_00273920:
    c.eax = c.edi;  // 00273920 mov eax, edi
    CallAt(c, 0x00292C20, 0x00273927);  // 00273922 call 0x00292C20
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_00273920;  // 0027392A jz 0x00273920
    c.edx = R32(0x95F638u);  // 0027392C mov edx, [0x0095F638]
    c.eax = R32(0x95F4F4u);  // 00273932 mov eax, [0x0095F4F4]
    c.edi = 0u;  // 00273937 xor edi, edi
    W32(c.edx + 0x35Cu, c.edi);  // 00273939 mov [edx+0x35C], edi
    Push(c, c.eax);  // 0027393F push eax
    W32(0x92BDF0u, c.ebx);  // 00273940 mov [0x0092BDF0], ebx
    CallAt(c, 0x002B0B90, 0x0027394B);  // 00273946 call 0x002B0B90
    c.ecx = R32(0x95F8F0u);  // 0027394B mov ecx, [0x0095F8F0]
    c.eax = R32(c.ecx + 0x4u);  // 00273951 mov eax, [ecx+0x04]
    c.esi = R32(0x95F5B4u);  // 00273954 mov esi, [0x0095F5B4]
    W16(c.eax + 0x13D0u, uint16_t((c.edi & 0xFFFF)));  // 0027395A mov word ptr [eax+0x13D0], di
    W16(c.eax + 0x13D2u, uint16_t((c.edi & 0xFFFF)));  // 00273961 mov word ptr [eax+0x13D2], di
    CallAt(c, 0x0029B860, 0x0027396D);  // 00273968 call 0x0029B860
    CallAt(c, 0x00055E40, 0x00273972);  // 0027396D call 0x00055E40
    c.ecx = c.eax;  // 00273972 mov ecx, eax
    CallAt(c, 0x00056AE0, 0x00273979);  // 00273974 call 0x00056AE0
    c.eax = 0u;  // 00273979 xor eax, eax
    goto loc_00273980;  // 0027397B jmp 0x00273980
loc_00273980:
    W32(c.eax + 0x94CC88u, c.edi);  // 00273980 mov [eax+0x94CC88], edi
    c.eax = c.eax + 0x7Cu;  // 00273986 add eax, 0x7C
    if (c.eax < 0x7C0u) goto loc_00273980;  // 0027398E jb 0x00273980
    CallAt(c, 0x0023B800, 0x00273995);  // 00273990 call 0x0023B800
    CallAt(c, 0x0023B6D0, 0x0027399A);  // 00273995 call 0x0023B6D0
    CallAt(c, 0x00094170, 0x0027399F);  // 0027399A call 0x00094170
    CallAt(c, 0x00236AA0, 0x002739A4);  // 0027399F call 0x00236AA0
    goto loc_002739AB;  // 002739A4 jmp 0x002739AB
loc_002739A6:
    CallAt(c, 0x0030B960, 0x002739AB);  // 002739A6 call 0x0030B960
loc_002739AB:
    c.eax = R32(0x95F4E0u);  // 002739AB mov eax, [0x0095F4E0]
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002739D4;  // 002739B3 jz 0x002739D4
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x390u)));  // 002739B5 mov cl, byte ptr [eax+0x390]
    if ((c.ecx & 0xFF) == 0) goto loc_002739D4;  // 002739BD jz 0x002739D4
    c.ecx = c.eax + 0x56Cu;  // 002739BF lea ecx, [eax+0x56C]
    c.eax = c.eax + 0x350u;  // 002739C5 add eax, 0x350
    if (c.eax == c.ecx) goto loc_002739D4;  // 002739CC jz 0x002739D4
    Push(c, c.eax);  // 002739CE push eax
    CallAt(c, 0x0001FDF0, 0x002739D4);  // 002739CF call 0x0001FDF0
loc_002739D4:
    c.eax = R32(c.ebp + 0xCu);  // 002739D4 mov eax, [ebp+0x0C]
    if (c.eax != 0) {  // 002739D9 jz 0x002739EA
        c.eax = R32(c.ebp + 0x10u);  // 002739DB mov eax, [ebp+0x10]
        ua = c.eax;
        W32(c.esp + 0x1Cu, 0x1u);  // 002739E0 mov dword ptr [esp+0x1C], 0x01
        if (ua != 0) goto loc_002739F2;  // 002739E8 jnz 0x002739F2
    }
    W32(c.esp + 0x1Cu, 0x0u);  // 002739EA mov dword ptr [esp+0x1C], 0x00
loc_002739F2:
    CallAt(c, 0x002B0140, 0x002739F7);  // 002739F2 call 0x002B0140
    SetLow8(c.edx, uint32_t(R8(0x986014u)));  // 002739F7 mov dl, byte ptr [0x00986014]
    SetLow8(c.eax, uint32_t(R8(0x986016u)));  // 002739FD mov al, byte ptr [0x00986016]
    SetLow8(c.ebx, uint32_t(R8(0x986015u)));  // 00273A02 mov bl, byte ptr [0x00986015]
    c.esi = 0x985370u;  // 00273A08 mov esi, 0x985370
    W8(c.esp + 0x17u, uint8_t((c.edx & 0xFF)));  // 00273A0D mov byte ptr [esp+0x17], dl
    W8(c.esp + 0x16u, uint8_t((c.eax & 0xFF)));  // 00273A11 mov byte ptr [esp+0x16], al
    CallAt(c, 0x00026CC0, 0x00273A1A);  // 00273A15 call 0x00026CC0
    c.eax = R32(c.ebp + 0x10u);  // 00273A1A mov eax, [ebp+0x10]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x17u)));  // 00273A1D mov cl, byte ptr [esp+0x17]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x16u)));  // 00273A21 mov dl, byte ptr [esp+0x16]
    W8(0x986015u, uint8_t((c.ebx & 0xFF)));  // 00273A25 mov byte ptr [0x00986015], bl
    c.ebx = 0u;  // 00273A2B xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    W32(0x986018u, 0x1u);  // 00273A2F mov dword ptr [0x00986018], 0x01
    W8(0x986014u, uint8_t((c.ecx & 0xFF)));  // 00273A39 mov byte ptr [0x00986014], cl
    W8(0x986016u, uint8_t((c.edx & 0xFF)));  // 00273A3F mov byte ptr [0x00986016], dl
    if (ua != ub) {  // 00273A45 jz 0x00273A4B
        W32(c.esp + 0x1Cu, c.ebx);  // 00273A47 mov [esp+0x1C], ebx
    }
    c.esi = R32(c.ebp + 0xCu);  // 00273A4B mov esi, [ebp+0x0C]
    if (c.esi == c.ebx) {  // 00273A50 jnz 0x00273A60
        c.ecx = 0x240u;  // 00273A52 mov ecx, 0x240
        c.eax = 0u;  // 00273A57 xor eax, eax
        c.edi = 0x987A88u;  // 00273A59 mov edi, 0x987A88
        x86_rep_stos(c, kernel::g_base, 4);  // 00273A5E rep stosd
    }
    c.eax = R32(c.ebp + 0x8u);  // 00273A60 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 00273A63 push eax
    CallAt(c, 0x001EFCB3, 0x00273A69);  // 00273A64 call 0x001EFCB3
    CallAt(c, 0x002B1CA0, 0x00273A6E);  // 00273A69 call 0x002B1CA0
    Push(c, c.esi);  // 00273A6E push esi
    W32(0x8D5A70u, c.eax);  // 00273A6F mov [0x008D5A70], eax
    CallAt(c, 0x00254E70, 0x00273A79);  // 00273A74 call 0x00254E70
    LoadSS(c, 0, R32(0x950638u));  // 00273A79 movss xmm0, dword ptr [0x00950638]
    c.xmm[1] = c.xmm[0];  // 00273A81 movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 00273A84 mulss xmm0, [0x0083EB24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB28u));  // 00273A8C mulss xmm1, [0x0083EB28]
    W32(0x984D04u, c.xmm[0].u[0]);  // 00273A94 movss [0x00984D04], xmm0
    W32(0x984D00u, c.xmm[0].u[0]);  // 00273A9C movss [0x00984D00], xmm0
    LoadSS(c, 0, R32(0x950880u));  // 00273AA4 movss xmm0, dword ptr [0x00950880]
    c.esp = c.esp + 0x8u;  // 00273AAC add esp, 0x08
    W32(0x927314u, c.ebx);  // 00273AAF mov [0x00927314], ebx
    W32(0x98AB08u, c.ebx);  // 00273AB5 mov [0x0098AB08], ebx
    W32(0x97A8A4u, c.xmm[1].u[0]);  // 00273ABB movss [0x0097A8A4], xmm1
    W32(0x97A8A0u, c.xmm[1].u[0]);  // 00273AC3 movss [0x0097A8A0], xmm1
    W32(0x984D08u, c.xmm[0].u[0]);  // 00273ACB movss [0x00984D08], xmm0
    CallAt(c, 0x002CDF00, 0x00273AD8);  // 00273AD3 call 0x002CDF00
    c.ecx = R32(0x95F8F0u);  // 00273AD8 mov ecx, [0x0095F8F0]
    c.eax = R32(c.ecx + 0x18u);  // 00273ADE mov eax, [ecx+0x18]
    if (c.eax != c.ebx) {  // 00273AE3 jz 0x00273AEE
        c.ecx = R32(c.ecx + 0x44u);  // 00273AE5 mov ecx, [ecx+0x44]
        Push(c, c.ecx);  // 00273AE8 push ecx
        CallAt(c, 0x00323870, 0x00273AEE);  // 00273AE9 call 0x00323870
    }
    c.edx = 0x83A00Cu;  // 00273AEE mov edx, 0x83A00C
    c.eax = c.edx;  // 00273AF3 mov eax, edx
    W16(0x95E228u, uint16_t((c.ebx & 0xFFFF)));  // 00273AF5 mov word ptr [0x0095E228], bx
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00273AFC mov byte ptr [esp+0x18], 0x00
    c.edi = 0x24DF70u;  // 00273B01 mov edi, 0x24DF70
    c.esi = c.eax + 0x1u;  // 00273B06 lea esi, [eax+0x01]
    c.esp = c.esp;  // 00273B09 lea esp, [esp]
loc_00273B10:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00273B10 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00273B12 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00273B10;  // 00273B15 jnz 0x00273B10
    c.ecx = R32(c.esp + 0x18u);  // 00273B17 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 00273B1B push ecx
    c.esp = c.esp - 0xCu;  // 00273B1C sub esp, 0x0C
    c.ecx = c.esp;  // 00273B1F mov ecx, esp
    W32(c.ecx, c.edx);  // 00273B21 mov [ecx], edx
    c.eax = c.eax - c.esi;  // 00273B23 sub eax, esi
    W32(c.ecx + 0x4u, c.eax);  // 00273B25 mov [ecx+0x04], eax
    c.eax = R32(0x95F5D4u);  // 00273B28 mov eax, [0x0095F5D4]
    c.edx = c.esp + 0x28u;  // 00273B2D lea edx, [esp+0x28]
    W32(c.ecx + 0x8u, c.edi);  // 00273B31 mov [ecx+0x08], edi
    c.ecx = R32(0x95F638u);  // 00273B34 mov ecx, [0x0095F638]
    Push(c, c.edx);  // 00273B3A push edx
    c.edx = R32(c.ecx + 0x34u);  // 00273B3B mov edx, [ecx+0x34]
    Push(c, c.eax);  // 00273B3E push eax
    CallAt(c, 0x00024820, 0x00273B44);  // 00273B3F call 0x00024820
    c.eax = R32(0x950C5Cu);  // 00273B44 mov eax, [0x00950C5C]
    c.esi = 0x1u;  // 00273B49 mov esi, 0x01
    ua = c.eax; ub = c.esi;
    W32(0x985418u, c.eax);  // 00273B50 mov [0x00985418], eax
    if (int32_t(ua) < int32_t(ub)) {  // 00273B55 jnl 0x00273B5F
        W32(0x985418u, c.esi);  // 00273B57 mov [0x00985418], esi
        goto loc_00273B6E;  // 00273B5D jmp 0x00273B6E
    }
    if (int32_t(c.eax) <= int32_t(0x10u)) goto loc_00273B6E;  // 00273B62 jle 0x00273B6E
    W32(0x985418u, 0x10u);  // 00273B64 mov dword ptr [0x00985418], 0x10
loc_00273B6E:
    if (R32(c.esp + 0x1Cu) != c.ebx) goto loc_00273B9C;  // 00273B72 jnz 0x00273B9C
    SetLow8(c.edx, (R32(c.ebp + 0xCu) != c.ebx) ? 1u : 0u);  // 00273B77 setnz dl
    Push(c, c.edx);  // 00273B7A push edx
    CallAt(c, 0x00251240, 0x00273B80);  // 00273B7B call 0x00251240
    c.esp = c.esp + 0x4u;  // 00273B80 add esp, 0x04
    c.eax = 0x9881C8u;  // 00273B83 mov eax, 0x9881C8
    goto loc_00273B90;  // 00273B88 jmp 0x00273B90
loc_00273B90:
    W32(c.eax, c.ebx);  // 00273B90 mov [eax], ebx
    c.eax = c.eax + 0x1Cu;  // 00273B92 add eax, 0x1C
    if (int32_t(c.eax) < int32_t(0x988388u)) goto loc_00273B90;  // 00273B9A jl 0x00273B90
loc_00273B9C:
    CallAt(c, 0x002557C0, 0x00273BA1);  // 00273B9C call 0x002557C0
    W32(0x985404u, c.esi);  // 00273BA1 mov [0x00985404], esi
    c.esi = 0x984D10u;  // 00273BA7 mov esi, 0x984D10
    CallAt(c, 0x00026B60, 0x00273BB1);  // 00273BAC call 0x00026B60
    W32(0x985370u, c.esi);  // 00273BB1 mov [0x00985370], esi
    W32(0x985378u, 0x983E48u);  // 00273BB7 mov dword ptr [0x00985378], 0x983E48
    CallAt(c, 0x001FA480, 0x00273BC6);  // 00273BC1 call 0x001FA480
    CallAt(c, 0x001FC130, 0x00273BCB);  // 00273BC6 call 0x001FC130
    c.eax = R32(0x985404u);  // 00273BCB mov eax, [0x00985404]
    c.edx = 0u;  // 00273BD0 xor edx, edx
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_00273C04;  // 00273BD4 jle 0x00273C04
    c.ecx = R32(0x95F534u);  // 00273BD6 mov ecx, [0x0095F534]
    c.eax = 0u;  // 00273BDC xor eax, eax
    c.ecx = c.ecx + 0x4u;  // 00273BDE add ecx, 0x04
loc_00273BE1:
    c.esi = R32(0x985370u);  // 00273BE1 mov esi, [0x00985370]
    c.edi = R32(c.ecx);  // 00273BE7 mov edi, [ecx]
    c.esi = c.esi + c.eax;  // 00273BE9 add esi, eax
    W32(c.edi + 0x23Cu, c.esi);  // 00273BEB mov [edi+0x23C], esi
    c.esi = R32(0x985404u);  // 00273BF1 mov esi, [0x00985404]
    c.edx = c.edx + 1u;  // 00273BF7 inc edx
    c.eax = c.eax + 0x640u;  // 00273BF8 add eax, 0x640
    c.ecx = c.ecx + 0x4u;  // 00273BFD add ecx, 0x04
    if (int32_t(c.edx) < int32_t(c.esi)) goto loc_00273BE1;  // 00273C02 jl 0x00273BE1
loc_00273C04:
    if (R32(c.ebp + 0xCu) != c.ebx) goto loc_00273C6F;  // 00273C07 jnz 0x00273C6F
    c.edx = 0x83B9ACu;  // 00273C09 mov edx, 0x83B9AC
    c.eax = c.edx;  // 00273C0E mov eax, edx
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00273C10 mov byte ptr [esp+0x18], 0x00
    c.esi = 0x24E980u;  // 00273C15 mov esi, 0x24E980
    c.edi = c.eax + 0x1u;  // 00273C1A lea edi, [eax+0x01]
    c.ecx = c.ecx;  // 00273C1D lea ecx, [ecx]
loc_00273C20:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00273C20 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00273C22 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00273C20;  // 00273C25 jnz 0x00273C20
    c.ecx = R32(c.esp + 0x18u);  // 00273C27 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 00273C2B push ecx
    c.esp = c.esp - 0xCu;  // 00273C2C sub esp, 0x0C
    c.ecx = c.esp;  // 00273C2F mov ecx, esp
    W32(c.ecx, c.edx);  // 00273C31 mov [ecx], edx
    c.eax = c.eax - c.edi;  // 00273C33 sub eax, edi
    W32(c.ecx + 0x4u, c.eax);  // 00273C35 mov [ecx+0x04], eax
    c.eax = R32(0x95F5D4u);  // 00273C38 mov eax, [0x0095F5D4]
    c.edx = c.esp + 0x28u;  // 00273C3D lea edx, [esp+0x28]
    W32(c.ecx + 0x8u, c.esi);  // 00273C41 mov [ecx+0x08], esi
    c.ecx = R32(0x95F638u);  // 00273C44 mov ecx, [0x0095F638]
    Push(c, c.edx);  // 00273C4A push edx
    c.edx = R32(c.ecx + 0x34u);  // 00273C4B mov edx, [ecx+0x34]
    Push(c, c.eax);  // 00273C4E push eax
    CallAt(c, 0x00024820, 0x00273C54);  // 00273C4F call 0x00024820
    c.ecx = 0x100u;  // 00273C54 mov ecx, 0x100
    c.eax = 0u;  // 00273C59 xor eax, eax
    c.edi = 0x950230u;  // 00273C5B mov edi, 0x950230
    c.esi = 0x1u;  // 00273C60 mov esi, 0x01
    x86_rep_stos(c, kernel::g_base, 4);  // 00273C65 rep stosd
    W32(0x950230u, c.esi);  // 00273C67 mov [0x00950230], esi
    goto loc_00273C74;  // 00273C6D jmp 0x00273C74
loc_00273C6F:
    c.esi = 0x1u;  // 00273C6F mov esi, 0x01
loc_00273C74:
    c.eax = 0u;  // 00273C74 xor eax, eax
    c.ecx = 0x140u;  // 00273C76 mov ecx, 0x140
    c.edi = 0x98A570u;  // 00273C7B mov edi, 0x98A570
    W32(0x929C34u, c.ebx);  // 00273C80 mov [0x00929C34], ebx
    x86_rep_stos(c, kernel::g_base, 4);  // 00273C86 rep stosd
    W32(0x94D4D8u, c.ebx);  // 00273C88 mov [0x0094D4D8], ebx
    CallAt(c, 0x0024BC70, 0x00273C93);  // 00273C8E call 0x0024BC70
    c.eax = 0x94D8E8u;  // 00273C93 mov eax, 0x94D8E8
    goto loc_00273CA0;  // 00273C98 jmp 0x00273CA0
loc_00273CA0:
    W8(c.eax, uint8_t(0x0u));  // 00273CA0 mov byte ptr [eax], 0x00
    c.eax = c.eax + 0x84u;  // 00273CA3 add eax, 0x84
    if (int32_t(c.eax) < int32_t(0x950228u)) goto loc_00273CA0;  // 00273CAD jl 0x00273CA0
    c.ecx = R32(c.ebp + 0x10u);  // 00273CAF mov ecx, [ebp+0x10]
    c.edx = 0u;  // 00273CB2 xor edx, edx
    SetLow8(c.edx, (c.ecx != c.ebx) ? 1u : 0u);  // 00273CB6 setnz dl
    Push(c, 0x20u);  // 00273CB9 push 0x20
    W32(0x985380u, 0x94D8E8u);  // 00273CBB mov dword ptr [0x00985380], 0x94D8E8
    c.edx = c.edx + 1u;  // 00273CC5 inc edx
    W32(0x985FE0u, c.edx);  // 00273CC6 mov [0x00985FE0], edx
    CallAt(c, 0x0024D940, 0x00273CD1);  // 00273CCC call 0x0024D940
    c.eax = R32(0x95F4F8u);  // 00273CD1 mov eax, [0x0095F4F8]
    c.esp = c.esp + 0x4u;  // 00273CD6 add esp, 0x04
    Push(c, c.eax);  // 00273CD9 push eax
    CallAt(c, 0x002EE4D0, 0x00273CDF);  // 00273CDA call 0x002EE4D0
    W32(0x985FE0u, c.ebx);  // 00273CDF mov [0x00985FE0], ebx
    CallAt(c, 0x0020E9A0, 0x00273CEA);  // 00273CE5 call 0x0020E9A0
    CallAt(c, 0x00251C10, 0x00273CEF);  // 00273CEA call 0x00251C10
    CallAt(c, 0x00259D60, 0x00273CF4);  // 00273CEF call 0x00259D60
    CallAt(c, 0x0024CBD0, 0x00273CF9);  // 00273CF4 call 0x0024CBD0
    c.ecx = R32(0x98540Cu);  // 00273CF9 mov ecx, [0x0098540C]
    W32(0x986004u, c.esi);  // 00273CFF mov [0x00986004], esi
    W32(0x985414u, c.ecx);  // 00273D05 mov [0x00985414], ecx
    CallAt(c, 0x00250010, 0x00273D10);  // 00273D0B call 0x00250010
    LoadSS(c, 0, R32(0x82EED0u));  // 00273D10 movss xmm0, dword ptr [0x0082EED0]
    W32(0x986008u, c.esi);  // 00273D18 mov [0x00986008], esi
    W32(0x985FCCu, c.xmm[0].u[0]);  // 00273D1E movss [0x00985FCC], xmm0
    W32(0x985FD0u, c.xmm[0].u[0]);  // 00273D26 movss [0x00985FD0], xmm0
    c.esi = 0u;  // 00273D2E xor esi, esi
loc_00273D30:
    c.edx = c.esi + 0x10u;  // 00273D30 lea edx, [esi+0x10]
    Push(c, c.ebx);  // 00273D33 push ebx
    Push(c, c.edx);  // 00273D34 push edx
    CallAt(c, 0x002BFD80, 0x00273D3A);  // 00273D35 call 0x002BFD80
    c.esp = c.esp + 0x8u;  // 00273D3A add esp, 0x08
    c.esi = c.esi + 1u;  // 00273D3D inc esi
    if (int32_t(c.esi) < int32_t(0x10u)) goto loc_00273D30;  // 00273D41 jl 0x00273D30
    c.xmm[0] = X86Xmm{};  // 00273D43 xorps xmm0, xmm0
    c.eax = R32(0x95F4E0u);  // 00273D46 mov eax, [0x0095F4E0]
    c.edi = Pop(c);  // 00273D4B pop edi
    W32(0x986018u, c.ebx);  // 00273D4C mov [0x00986018], ebx
    W32(0x985FFCu, c.xmm[0].u[0]);  // 00273D52 movss [0x00985FFC], xmm0
    c.esi = Pop(c);  // 00273D5A pop esi
    W32(c.eax + 0x34Cu, c.xmm[0].u[0]);  // 00273D5B movss [eax+0x34C], xmm0
    c.eax = 0u;  // 00273D63 xor eax, eax
    c.ebx = Pop(c);  // 00273D65 pop ebx
    c.esp = c.ebp;  // 00273D66 mov esp, ebp
    c.ebp = Pop(c);  // 00273D68 pop ebp
    return Ret(c);  // 00273D69 ret
}

// G_RunMissile (00273EF0): a missile's frame: its trajectory, danger events for the actors (grenades), traces with the bounces through water and friendly fire skipped, resting grenades, damage triggers, the impact (G_MissileImpact) and its think
void G_RunMissile(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 00273EF0 push ebp
    c.ebp = c.esp;  // 00273EF1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00273EF3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x78u;  // 00273EF6 sub esp, 0x78
    c.ecx = R32(c.ebx + 0x368u);  // 00273EF9 mov ecx, [ebx+0x368]
    c.eax = 0u;  // 00273EFF xor eax, eax
    ua = c.ecx; ub = 0x3u;
    Push(c, c.esi);  // 00273F04 push esi
    Push(c, c.edi);  // 00273F05 push edi
    W32(c.esp + 0x70u, c.eax);  // 00273F06 mov [esp+0x70], eax
    W32(c.esp + 0x74u, c.eax);  // 00273F0A mov [esp+0x74], eax
    if (ua == ub) {  // 00273F0E jnz 0x00273F44
        c.ecx = R32(0x98540Cu);  // 00273F10 mov ecx, [0x0098540C]
        c.ecx = c.ecx - R32(c.ebx + 0x2F0u);  // 00273F16 sub ecx, [ebx+0x2F0]
        if (int32_t(c.ecx) < int32_t(0x1F4u)) goto loc_00273F57;  // 00273F22 jl 0x00273F57
        Push(c, c.eax);  // 00273F24 push eax
        c.edx = c.ebx + 0x140u;  // 00273F25 lea edx, [ebx+0x140]
        Push(c, c.edx);  // 00273F2B push edx
        Push(c, 0x8u);  // 00273F2C push 0x08
        Push(c, c.ebx);  // 00273F2E push ebx
        c.eax = c.eax | 0xFFFFFFFFu;  // 00273F2F or eax, 0xFFFFFFFF
        CallAt(c, 0x00214A90, 0x00273F37);  // 00273F32 call 0x00214A90
        c.eax = R32(0x98540Cu);  // 00273F37 mov eax, [0x0098540C]
        W32(c.ebx + 0x2F0u, c.eax);  // 00273F3C mov [ebx+0x2F0], eax
        goto loc_00273F57;  // 00273F42 jmp 0x00273F57
    }
    Push(c, c.eax);  // 00273F44 push eax
    c.ecx = c.ebx + 0x140u;  // 00273F45 lea ecx, [ebx+0x140]
    Push(c, c.ecx);  // 00273F4B push ecx
    Push(c, 0x9u);  // 00273F4C push 0x09
    Push(c, c.ebx);  // 00273F4E push ebx
    c.eax = c.eax | 0xFFFFFFFFu;  // 00273F4F or eax, 0xFFFFFFFF
    CallAt(c, 0x00214A90, 0x00273F57);  // 00273F52 call 0x00214A90
loc_00273F57:
    LoadSS(c, 0, R32(c.ebx + 0x140u));  // 00273F57 movss xmm0, dword ptr [ebx+0x140]
    c.eax = R32(0x98540Cu);  // 00273F5F mov eax, [0x0098540C]
    c.esi = c.ebx + 0x140u;  // 00273F64 lea esi, [ebx+0x140]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00273F6A movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x144u));  // 00273F70 movss xmm0, dword ptr [ebx+0x144]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00273F78 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x148u));  // 00273F7E movss xmm0, dword ptr [ebx+0x148]
    c.edi = c.ebx + 0x14u;  // 00273F86 lea edi, [ebx+0x14]
    c.ecx = c.esp + 0x20u;  // 00273F89 lea ecx, [esp+0x20]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00273F8D movss [esp+0x38], xmm0
    CallAt(c, 0x002D62C0, 0x00273F98);  // 00273F93 call 0x002D62C0
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 00273F98 movss xmm2, dword ptr [esp+0x28]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx + 0x148u);  // 00273F9E subss xmm2, [ebx+0x148]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 00273FA6 movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x144u);  // 00273FAC subss xmm1, [ebx+0x144]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00273FB4 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);  // 00273FBA subss xmm0, [esi]
    c.xmm[3] = c.xmm[2];  // 00273FBE movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00273FC1 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 00273FC5 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00273FC8 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00273FCC movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00273FCF addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00273FD3 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00273FD7 addss xmm3, xmm1
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 00273FDB movss [esp+0x10], xmm3
    x87_push(c, double(F(c.esp + 0x10u)));  // 00273FE1 fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x00273FEA);  // 00273FE5 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 00273FEA fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 00273FEE fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 00273FF2 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 00273FF6 fld [esp+0x10]
    x87_push(c, double(F(0x83EB88u)));  // 00273FFA fld [0x0083EB88]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00274000 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00274002 fstp st0
    if (da > db) goto loc_002744C1;  // 00274004 jnbe 0x002744C1
    LoadSS(c, 0, R32(0x985FFCu));  // 0027400A movss xmm0, dword ptr [0x00985FFC]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00274019 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00274047;  // 0027401D jnp 0x00274047
    c.eax = R32(0x98540Cu);  // 0027401F mov eax, [0x0098540C]
    c.eax = c.eax - R32(c.ebx + 0x2F0u);  // 00274024 sub eax, [ebx+0x2F0]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0027402A cvtsi2ss xmm1, eax
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_00274047;  // 00274031 jb 0x00274047
    c.ecx = R32(c.ebp + 0x8u);  // 00274033 mov ecx, [ebp+0x08]
    Push(c, c.ecx);  // 00274036 push ecx
    c.esi = c.ebx;  // 00274037 mov esi, ebx
    CallAt(c, 0x0024AC50, 0x0027403E);  // 00274039 call 0x0024AC50
    c.esp = c.esp + 0x4u;  // 0027403E add esp, 0x04
    c.edi = Pop(c);  // 00274041 pop edi
    c.esi = Pop(c);  // 00274042 pop esi
    c.esp = c.ebp;  // 00274043 mov esp, ebp
    c.ebp = Pop(c);  // 00274045 pop ebp
    return Ret(c);  // 00274046 ret
loc_00274047:
    c.edx = R32(c.ebx + 0x34u);  // 00274047 mov edx, [ebx+0x34]
    W32(c.esp + 0x10u, c.edx);  // 0027404A mov [esp+0x10], edx
    x87_push(c, double(F(c.esp + 0x10u)));  // 0027404E fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00274052 fabs
    FstpF(c, c.esp + 0x10u);  // 00274054 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 00274058 fld [esp+0x10]
    x87_push(c, double(F(0x83EE38u)));  // 0027405C fld [0x0083EE38]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00274062 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00274064 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00274066 fstp st0
    if (!(da > db)) goto loc_002740AB;  // 00274068 jbe 0x002740AB
    Push(c, 0x20u);  // 0027406A push 0x20
    Push(c, c.ecx);  // 0027406C push ecx
    c.eax = c.esp;  // 0027406D mov eax, esp
    Push(c, c.esi);  // 0027406F push esi
    W32(c.eax, 0x0u);  // 00274070 mov dword ptr [eax], 0x00
    CallAt(c, 0x002E01A0, 0x0027407B);  // 00274076 call 0x002E01A0
    c.esp = c.esp + 0xCu;  // 0027407B add esp, 0x0C
    if (c.eax != 0) goto loc_002740AB;  // 00274080 jnz 0x002740AB
    c.eax = R32(c.ebx + 0x1A0u);  // 00274082 mov eax, [ebx+0x1A0]
    c.ecx = R32(c.ebx + 0x2A8u);  // 00274088 mov ecx, [ebx+0x2A8]
    Push(c, c.eax);  // 0027408E push eax
    c.edx = c.esp + 0x44u;  // 0027408F lea edx, [esp+0x44]
    Push(c, c.esi);  // 00274093 push esi
    c.ecx = c.ecx | 0x20u;  // 00274094 or ecx, 0x20
    Push(c, c.edx);  // 00274097 push edx
    c.eax = 0x8DA6F0u;  // 00274098 mov eax, 0x8DA6F0
    c.edi = c.esp + 0x2Cu;  // 0027409D lea edi, [esp+0x2C]
    CallAt(c, 0x00262CE0, 0x002740A6);  // 002740A1 call 0x00262CE0
    c.esp = c.esp + 0xCu;  // 002740A6 add esp, 0x0C
    goto loc_002740D3;  // 002740A9 jmp 0x002740D3
loc_002740AB:
    c.eax = R32(c.ebx + 0x2A8u);  // 002740AB mov eax, [ebx+0x2A8]
    c.ecx = R32(c.ebx + 0x1A0u);  // 002740B1 mov ecx, [ebx+0x1A0]
    Push(c, 0x0u);  // 002740B7 push 0x00
    Push(c, 0x8DA6F0u);  // 002740B9 push 0x8DA6F0
    Push(c, c.eax);  // 002740BE push eax
    Push(c, c.ecx);  // 002740BF push ecx
    c.edx = c.esp + 0x30u;  // 002740C0 lea edx, [esp+0x30]
    Push(c, c.edx);  // 002740C4 push edx
    c.eax = c.esp + 0x54u;  // 002740C5 lea eax, [esp+0x54]
    Push(c, c.esi);  // 002740C9 push esi
    Push(c, c.eax);  // 002740CA push eax
    CallAt(c, 0x002600C0, 0x002740D0);  // 002740CB call 0x002600C0
    c.esp = c.esp + 0x1Cu;  // 002740D0 add esp, 0x1C
loc_002740D3:
    c.ecx = R32(c.esp + 0x64u);  // 002740D3 mov ecx, [esp+0x64]
    c.ecx = c.ecx & 0x1F00000u;  // 002740D7 and ecx, 0x1F00000
    if (c.ecx == 0x1400000u) {  // 002740E3 jnz 0x00274188
        c.esi = c.ebx + 0x2Cu;  // 002740E9 lea esi, [ebx+0x2C]
        c.edi = c.esp + 0x14u;  // 002740EC lea edi, [esp+0x14]
        CallAt(c, 0x002975C0, 0x002740F5);  // 002740F0 call 0x002975C0
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002740F5 movss xmm0, dword ptr [esp+0x1C]
        c.xmm[1] = X86Xmm{};  // 002740FB xorps xmm1, xmm1
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00274101 jbe 0x00274111
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB34u));  // 00274103 mulss xmm0, [0x0083EB34]
            W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0027410B movss [esp+0x1C], xmm0
        }
        c.eax = c.ebx + 0x140u;  // 00274111 lea eax, [ebx+0x140]
        Push(c, 0xB3u);  // 00274117 push 0xB3
        Push(c, c.eax);  // 0027411C push eax
        CallAt(c, 0x002DE2D0, 0x00274122);  // 0027411D call 0x002DE2D0
        c.esi = c.esp + 0x58u;  // 00274122 lea esi, [esp+0x58]
        c.edi = c.eax;  // 00274126 mov edi, eax
        CallAt(c, 0x00295B80, 0x0027412D);  // 00274128 call 0x00295B80
        c.esi = c.esp + 0x1Cu;  // 0027412D lea esi, [esp+0x1C]
        W8(c.edi + 0x4u, uint8_t((c.eax & 0xFF)));  // 00274131 mov byte ptr [edi+0x04], al
        CallAt(c, 0x00295B80, 0x00274139);  // 00274134 call 0x00295B80
        c.edx = R32(c.esp + 0x6Cu);  // 00274139 mov edx, [esp+0x6C]
        W8(c.edi + 0x5u, uint8_t((c.eax & 0xFF)));  // 0027413D mov byte ptr [edi+0x05], al
        c.edx = uint32_t(int32_t(c.edx) >> 20u);  // 00274140 sar edx, 0x14
        SetLow8(c.edx, (c.edx & 0xFF) & 0x1Fu);  // 00274143 and dl, 0x1F
        W8(c.edi + 0x2u, uint8_t((c.edx & 0xFF)));  // 00274146 mov byte ptr [edi+0x02], dl
        SetLow8(c.eax, uint32_t(R8(c.ebx + 0x3u)));  // 00274149 mov al, byte ptr [ebx+0x03]
        W8(c.edi + 0x3u, uint8_t((c.eax & 0xFF)));  // 0027414C mov byte ptr [edi+0x03], al
        c.eax = R32(c.ebx + 0x224u);  // 0027414F mov eax, [ebx+0x224]
        W32(c.edi + 0x8u, c.eax);  // 00274155 mov [edi+0x08], eax
        SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x3u)));  // 00274158 mov cl, byte ptr [ebx+0x03]
        W8(c.edi + 0x3u, uint8_t((c.ecx & 0xFF)));  // 0027415B mov byte ptr [edi+0x03], cl
        c.edx = R32(c.ebx + 0x1A0u);  // 0027415E mov edx, [ebx+0x1A0]
        c.ecx = R32(c.ebx + 0x2A8u);  // 00274164 mov ecx, [ebx+0x2A8]
        Push(c, c.edx);  // 0027416A push edx
        c.eax = c.ebx + 0x140u;  // 0027416B lea eax, [ebx+0x140]
        Push(c, c.eax);  // 00274171 push eax
        c.eax = c.esp + 0x50u;  // 00274172 lea eax, [esp+0x50]
        Push(c, c.eax);  // 00274176 push eax
        c.eax = 0x8DA6F0u;  // 00274177 mov eax, 0x8DA6F0
        c.edi = c.esp + 0x34u;  // 0027417C lea edi, [esp+0x34]
        CallAt(c, 0x00262CE0, 0x00274185);  // 00274180 call 0x00262CE0
        c.esp = c.esp + 0x14u;  // 00274185 add esp, 0x14
    }
    if (R32(c.ebx + 0x368u) != 0x3u) goto loc_0027422C;  // 0027418F jnz 0x0027422C
    c.ecx = R32(c.esp + 0x70u);  // 00274195 mov ecx, [esp+0x70]
    c.eax = c.ecx;  // 00274199 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0027419B and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0027422C;  // 002741A5 jnl 0x0027422C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002741AB mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002741B2 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0027422C;  // 002741B7 jnz 0x0027422C
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 002741B9 mov ecx, [eax*8+0x97A968]
    if (c.ecx == 0) goto loc_0027422C;  // 002741C2 jz 0x0027422C
    c.eax = c.esp + 0x70u;  // 002741C4 lea eax, [esp+0x70]
    CallAt(c, 0x00013860, 0x002741CD);  // 002741C8 call 0x00013860
    if ((R32(c.eax + 0x2A4u) & 0x80000u) == 0) goto loc_0027422C;  // 002741D7 jz 0x0027422C
    c.eax = c.esp + 0x70u;  // 002741D9 lea eax, [esp+0x70]
    CallAt(c, 0x00013860, 0x002741E2);  // 002741DD call 0x00013860
    c.esi = c.eax;  // 002741E2 mov esi, eax
    c.ecx = R32(c.esi + 0x134u);  // 002741E4 mov ecx, [esi+0x134]
    W32(c.esi + 0x134u, 0x0u);  // 002741EA mov dword ptr [esi+0x134], 0x00
    c.edx = R32(c.ebx + 0x1A0u);  // 002741F4 mov edx, [ebx+0x1A0]
    Push(c, c.edx);  // 002741FA push edx
    c.eax = c.ebx + 0x140u;  // 002741FB lea eax, [ebx+0x140]
    Push(c, c.eax);  // 00274201 push eax
    c.eax = c.esp + 0x48u;  // 00274202 lea eax, [esp+0x48]
    W32(c.esp + 0x18u, c.ecx);  // 00274206 mov [esp+0x18], ecx
    c.ecx = R32(c.ebx + 0x2A8u);  // 0027420A mov ecx, [ebx+0x2A8]
    Push(c, c.eax);  // 00274210 push eax
    c.eax = 0x8DA6F0u;  // 00274211 mov eax, 0x8DA6F0
    c.edi = c.esp + 0x2Cu;  // 00274216 lea edi, [esp+0x2C]
    CallAt(c, 0x00262CE0, 0x0027421F);  // 0027421A call 0x00262CE0
    c.ecx = R32(c.esp + 0x1Cu);  // 0027421F mov ecx, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 00274223 add esp, 0x0C
    W32(c.esi + 0x134u, c.ecx);  // 00274226 mov [esi+0x134], ecx
loc_0027422C:
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0027422C movss xmm0, dword ptr [esp+0x40]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x7Du)));  // 00274232 mov al, byte ptr [esp+0x7D]
    ua = (c.eax & 0xFF);
    W32(c.ebx + 0x140u, c.xmm[0].u[0]);  // 00274238 movss [ebx+0x140], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00274240 movss xmm0, dword ptr [esp+0x44]
    c.esi = c.ebx + 0x140u;  // 00274246 lea esi, [ebx+0x140]
    W32(c.ebx + 0x144u, c.xmm[0].u[0]);  // 0027424C movss [ebx+0x144], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 00274254 movss xmm0, dword ptr [esp+0x48]
    W32(c.ebx + 0x148u, c.xmm[0].u[0]);  // 0027425A movss [ebx+0x148], xmm0
    if (ua != 0) {  // 00274262 jz 0x0027426F
        c.xmm[0] = X86Xmm{};  // 00274264 xorps xmm0, xmm0
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00274267 movss [esp+0x60], xmm0
        goto loc_00274275;  // 0027426D jmp 0x00274275
    }
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0027426F movss xmm0, dword ptr [esp+0x60]
loc_00274275:
    if ((R32(c.ebx + 0x10u) & 0x3000000u) == 0) goto loc_00274367;  // 0027427C jz 0x00274367
    LoadSS(c, 1, R32(0x83EB20u));  // 00274282 movss xmm1, dword ptr [0x0083EB20]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0027428D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00274291 jnp 0x002742AF
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00274367;  // 00274296 jbe 0x00274367
        LoadSS(c, 0, R32(c.esp + 0x58u));  // 0027429C movss xmm0, dword ptr [esp+0x58]
        if (!(c.xmm[0].f[0] > F(0x83ED28u))) goto loc_00274367;  // 002742A9 jbe 0x00274367
    }
    c.edx = R32(c.ebx + 0x1A0u);  // 002742AF mov edx, [ebx+0x1A0]
    LoadSS(c, 0, R32(c.esi));  // 002742B5 movss xmm0, dword ptr [esi]
    c.ecx = R32(c.ebx + 0x2A8u);  // 002742B9 mov ecx, [ebx+0x2A8]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002742BF movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x144u));  // 002742C5 movss xmm0, dword ptr [ebx+0x144]
    Push(c, c.edx);  // 002742CD push edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002742CE movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x148u));  // 002742D4 movss xmm0, dword ptr [ebx+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EAF4u);  // 002742DC subss xmm0, [0x0083EAF4]
    c.eax = c.esp + 0x44u;  // 002742E4 lea eax, [esp+0x44]
    Push(c, c.esi);  // 002742E8 push esi
    Push(c, c.eax);  // 002742E9 push eax
    c.eax = 0x8DA6F0u;  // 002742EA mov eax, 0x8DA6F0
    c.edi = c.esp + 0x2Cu;  // 002742EF lea edi, [esp+0x2C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002742F3 movss [esp+0x34], xmm0
    CallAt(c, 0x00262CE0, 0x002742FE);  // 002742F9 call 0x00262CE0
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 002742FE movss xmm0, dword ptr [esp+0x6C]
    c.esp = c.esp + 0xCu;  // 00274304 add esp, 0x0C
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 0027430E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00274367;  // 00274312 jnp 0x00274367
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 00274314 movss xmm0, dword ptr [esp+0x48]
    LoadSS(c, 1, R32(0x83EAF4u));  // 0027431A movss xmm1, dword ptr [0x0083EAF4]
    c.xmm[2] = c.xmm[0];  // 00274322 movaps xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00274325 addss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx + 0x148u);  // 00274329 subss xmm2, [ebx+0x148]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ebx + 0x28u));  // 00274331 addss xmm2, [ebx+0x28]
    W32(c.ebx + 0x28u, c.xmm[2].u[0]);  // 00274336 movss [ebx+0x28], xmm2
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 0027433B movss xmm2, dword ptr [esp+0x40]
    W32(c.esi, c.xmm[2].u[0]);  // 00274341 movss [esi], xmm2
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 00274345 movss xmm2, dword ptr [esp+0x44]
    W32(c.ebx + 0x144u, c.xmm[2].u[0]);  // 0027434B movss [ebx+0x144], xmm2
    W32(c.ebx + 0x148u, c.xmm[0].u[0]);  // 00274353 movss [ebx+0x148], xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027435B addss xmm0, xmm1
    W32(c.ebx + 0x148u, c.xmm[0].u[0]);  // 0027435F movss [ebx+0x148], xmm0
loc_00274367:
    c.edi = c.ebx;  // 00274367 mov edi, ebx
    CallAt(c, 0x002D7FE0, 0x0027436E);  // 00274369 call 0x002D7FE0
    if (R32(c.ebx + 0x368u) == 0x3u) {  // 00274375 jnz 0x0027438F
        c.ecx = R32(c.ebx + 0x35Cu);  // 00274377 mov ecx, [ebx+0x35C]
        Push(c, 0x3u);  // 0027437D push 0x03
        Push(c, c.ecx);  // 0027437F push ecx
        Push(c, c.esi);  // 00274380 push esi
        c.edx = c.esp + 0x3Cu;  // 00274381 lea edx, [esp+0x3C]
        Push(c, c.edx);  // 00274385 push edx
        Push(c, c.ebx);  // 00274386 push ebx
        CallAt(c, 0x0025D7D0, 0x0027438C);  // 00274387 call 0x0025D7D0
        c.esp = c.esp + 0x14u;  // 0027438C add esp, 0x14
    }
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0027438F movss xmm0, dword ptr [esp+0x60]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 0027439C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002743A0 jnp 0x00274467
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x64u)));  // 002743A6 mov al, byte ptr [esp+0x64]
        if (((c.eax & 0xFF) & 0x4u) == 0) {  // 002743AC jnz 0x00274402
            if (((c.eax & 0xFF) & 0x10u) != 0) {  // 002743B0 jz 0x002743C5
                c.eax = R32(c.ebp + 0x8u);  // 002743B2 mov eax, [ebp+0x08]
                Push(c, c.eax);  // 002743B5 push eax
                Push(c, c.ebx);  // 002743B6 push ebx
                CallAt(c, 0x002BE420, 0x002743BC);  // 002743B7 call 0x002BE420
                c.esp = c.esp + 0x8u;  // 002743BC add esp, 0x08
                c.edi = Pop(c);  // 002743BF pop edi
                c.esi = Pop(c);  // 002743C0 pop esi
                c.esp = c.ebp;  // 002743C1 mov esp, ebp
                c.ebp = Pop(c);  // 002743C3 pop ebp
                return Ret(c);  // 002743C4 ret
            }
            c.ecx = c.esp + 0x40u;  // 002743C5 lea ecx, [esp+0x40]
            Push(c, c.ecx);  // 002743C9 push ecx
            c.eax = c.ebx;  // 002743CA mov eax, ebx
            W32(0x95F704u, c.ebx);  // 002743CC mov [0x0095F704], ebx
            CallAt(c, 0x00273200, 0x002743D7);  // 002743D2 call 0x00273200
            SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 002743D7 mov al, byte ptr [ebx]
            c.esp = c.esp + 0x4u;  // 002743D9 add esp, 0x04
            ua = (c.eax & 0xFF); ub = 0x3u;
            W32(0x95F704u, 0x0u);  // 002743DE mov dword ptr [0x0095F704], 0x00
            if (ua != ub) goto loc_002744CF;  // 002743E8 jnz 0x002744CF
            c.edx = R32(c.ebp + 0x8u);  // 002743EE mov edx, [ebp+0x08]
            Push(c, c.edx);  // 002743F1 push edx
            c.esi = c.ebx;  // 002743F2 mov esi, ebx
            CallAt(c, 0x0024AC50, 0x002743F9);  // 002743F4 call 0x0024AC50
            c.esp = c.esp + 0x4u;  // 002743F9 add esp, 0x04
            c.edi = Pop(c);  // 002743FC pop edi
            c.esi = Pop(c);  // 002743FD pop esi
            c.esp = c.ebp;  // 002743FE mov esp, ebp
            c.ebp = Pop(c);  // 00274400 pop ebp
            return Ret(c);  // 00274401 ret
        }
        c.eax = R32(c.ebx + 0x22Cu);  // 00274402 mov eax, [ebx+0x22C]
        if (c.eax == 0) goto loc_002744C1;  // 0027440A jz 0x002744C1
        c.eax = R32(c.ebx + 0x2A4u);  // 00274410 mov eax, [ebx+0x2A4]
        if ((c.eax & 0x200000u) != 0) goto loc_002744C1;  // 0027441B jnz 0x002744C1
        c.eax = c.eax | 0x200000u;  // 00274421 or eax, 0x200000
        W32(c.ebx + 0x2A4u, c.eax);  // 00274426 mov [ebx+0x2A4], eax
        c.ecx = R32(0x960070u);  // 0027442C mov ecx, [0x00960070]
        ua = c.ecx; ub = 0x20u;
        c.eax = R32(c.ebx + 0x224u);  // 00274435 mov eax, [ebx+0x224]
        if (int32_t(ua) >= int32_t(ub)) goto loc_002744C1;  // 0027443B jnl 0x002744C1
        c.edx = R32(c.ebp + 0x8u);  // 00274441 mov edx, [ebp+0x08]
        W32(c.ecx * 4 + 0x960074u, c.eax);  // 00274444 mov [ecx*4+0x960074], eax
        c.eax = R32(0x960070u);  // 0027444B mov eax, [0x00960070]
        c.eax = c.eax + 1u;  // 00274450 inc eax
        Push(c, c.edx);  // 00274451 push edx
        c.esi = c.ebx;  // 00274452 mov esi, ebx
        W32(0x960070u, c.eax);  // 00274454 mov [0x00960070], eax
        CallAt(c, 0x0024AC50, 0x0027445E);  // 00274459 call 0x0024AC50
        c.esp = c.esp + 0x4u;  // 0027445E add esp, 0x04
        c.edi = Pop(c);  // 00274461 pop edi
        c.esi = Pop(c);  // 00274462 pop esi
        c.esp = c.ebp;  // 00274463 mov esp, ebp
        c.ebp = Pop(c);  // 00274465 pop ebp
        return Ret(c);  // 00274466 ret
    }
    LoadSS(c, 2, R32(c.ebx + 0x2Cu));  // 00274467 movss xmm2, dword ptr [ebx+0x2C]
    LoadSS(c, 1, R32(c.ebx + 0x30u));  // 0027446C movss xmm1, dword ptr [ebx+0x30]
    LoadSS(c, 0, R32(c.ebx + 0x34u));  // 00274471 movss xmm0, dword ptr [ebx+0x34]
    c.xmm[3] = c.xmm[2];  // 00274476 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00274479 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 0027447D movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00274480 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00274484 movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00274487 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0027448B mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0027448F addss xmm3, xmm1
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 00274493 movss [esp+0x10], xmm3
    x87_push(c, double(F(c.esp + 0x10u)));  // 00274499 fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x002744A2);  // 0027449D call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002744A2 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002744A6 fld [esp+0x10]
    x87_push(c, double(F(0x83EAFCu)));  // 002744AA fld [0x0083EAFC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002744B0 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002744B2 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002744B4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002744C1;  // 002744B8 jnp 0x002744C1
    W32(c.ebx + 0xCu, 0x0u);  // 002744BA mov dword ptr [ebx+0x0C], 0x00
loc_002744C1:
    c.edx = R32(c.ebp + 0x8u);  // 002744C1 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 002744C4 push edx
    c.esi = c.ebx;  // 002744C5 mov esi, ebx
    CallAt(c, 0x0024AC50, 0x002744CC);  // 002744C7 call 0x0024AC50
    c.esp = c.esp + 0x4u;  // 002744CC add esp, 0x04
loc_002744CF:
    c.edi = Pop(c);  // 002744CF pop edi
    c.esi = Pop(c);  // 002744D0 pop esi
    c.esp = c.ebp;  // 002744D1 mov esp, ebp
    c.ebp = Pop(c);  // 002744D3 pop ebp
    return Ret(c);  // 002744D4 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00273790) { decomp::G_InitGame(ctx); }
DECOMP_FUNC(00273EF0) { decomp::G_RunMissile(ctx); }
