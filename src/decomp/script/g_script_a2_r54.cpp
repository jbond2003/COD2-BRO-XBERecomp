// script / g_script, agent 2 round 54: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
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

// BroScr_WoundedWalk (001BB930): (an actor) script thread of a wounded one: while its pose is 'wounded': from crouch or stand into the wounded pose, the wounded walk or idle anims by its speed, and out of it into a run
void BroScr_WoundedWalk(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001BB930 push 0xFFFFFFFF
    Push(c, 0x3710B8u);  // 001BB932 push 0x3710B8
    c.eax = R32(c.fs_base);  // 001BB937 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001BB93D push eax
    W32(c.fs_base, c.esp);  // 001BB93E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 001BB945 sub esp, 0x1C
    Push(c, c.ebx);  // 001BB948 push ebx
    Push(c, c.esi);  // 001BB949 push esi
    Push(c, c.edi);  // 001BB94A push edi
    c.eax = R32(0x922EFCu);  // 001BB94B mov eax, [0x00922EFC]
    c.eax = c.eax + 0x98u;  // 001BB950 add eax, 0x98
    c.ebx = 0u;  // 001BB955 xor ebx, ebx
    Push(c, c.eax);  // 001BB957 push eax
    c.ecx = c.esp + 0x18u;  // 001BB958 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 001BB95C mov [esp+0x34], ebx
    CallAt(c, 0x0011D5E0, 0x001BB965);  // 001BB960 call 0x0011D5E0
    c.ecx = c.esp + 0x14u;  // 001BB965 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x001BB96E);  // 001BB969 call 0x0011D640
    c.esi = R32(c.esp + 0x38u);  // 001BB96E mov esi, [esp+0x38]
    Push(c, c.esi);  // 001BB972 push esi
    CallAt(c, R32(0x922DC0u), 0x001BB979);  // 001BB973 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001BB979 add esp, 0x04
    if (c.eax != 0x19669CD9u) goto loc_001BBF41;  // 001BB981 jnz 0x001BBF41
loc_001BB987:
    Push(c, c.esi);  // 001BB987 push esi
    CallAt(c, 0x0011DB20, 0x001BB98D);  // 001BB988 call 0x0011DB20
    c.edi = c.eax;  // 001BB98D mov edi, eax
    c.esp = c.esp + 0x4u;  // 001BB98F add esp, 0x04
    if (c.edi == c.ebx) {  // 001BB994 jnz 0x001BB99B
        c.edi = 0x922E94u;  // 001BB996 mov edi, 0x922E94
    }
    Push(c, 0xB7F3F874u);  // 001BB99B push 0xB7F3F874
    c.ecx = c.edi;  // 001BB9A0 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001BB9A7);  // 001BB9A2 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BB9A9 jnz 0x001BB9BD
        c.eax = R32(0x922EB4u);  // 001BB9AB mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001BB9B0 push eax
        Push(c, 0xB7F3F874u);  // 001BB9B1 push 0xB7F3F874
        c.ecx = c.edi;  // 001BB9B6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001BB9BD);  // 001BB9B8 call 0x0011EA10
    }
    ua = R32(c.eax); ub = 0x6088A8Cu;
    Push(c, c.esi);  // 001BB9C3 push esi
    if (ua != ub) goto loc_001BBCF5;  // 001BB9C4 jnz 0x001BBCF5
    CallAt(c, 0x0011DB20, 0x001BB9CF);  // 001BB9CA call 0x0011DB20
    c.edi = c.eax;  // 001BB9CF mov edi, eax
    c.esp = c.esp + 0x4u;  // 001BB9D1 add esp, 0x04
    if (c.edi == c.ebx) {  // 001BB9D6 jnz 0x001BB9DD
        c.edi = 0x922E94u;  // 001BB9D8 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001BB9DD push 0xCCEE5C1
    c.ecx = c.edi;  // 001BB9E2 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001BB9E9);  // 001BB9E4 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BB9EB jnz 0x001BB9FF
        c.eax = R32(0x922EB4u);  // 001BB9ED mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001BB9F2 push eax
        Push(c, 0xCCEE5C1u);  // 001BB9F3 push 0xCCEE5C1
        c.ecx = c.edi;  // 001BB9F8 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001BB9FF);  // 001BB9FA call 0x0011EA10
    }
    if (R32(c.eax) != 0x385D90u) goto loc_001BBBDE;  // 001BBA05 jnz 0x001BBBDE
    c.ecx = R32(0x8CD7DCu);  // 001BBA0B mov ecx, [0x008CD7DC]
    c.edx = R32(0x8CF708u);  // 001BBA11 mov edx, [0x008CF708]
    Push(c, 0x1u);  // 001BBA17 push 0x01
    Push(c, 0x3F800000u);  // 001BBA19 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001BBA1E push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001BBA23 push 0x3F800000
    Push(c, c.ecx);  // 001BBA28 push ecx
    Push(c, c.edx);  // 001BBA29 push edx
    Push(c, 0xA8F155C5u);  // 001BBA2A push 0xA8F155C5
    Push(c, c.esi);  // 001BBA2F push esi
    CallAt(c, R32(0x9225E4u), 0x001BBA36);  // 001BBA30 call [0x009225E4]
    Push(c, 0x3D4CCCCDu);  // 001BBA36 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x001BBA40);  // 001BBA3B call 0x0011E4F0
    Push(c, c.esi);  // 001BBA40 push esi
    CallAt(c, R32(0x922744u), 0x001BBA47);  // 001BBA41 call [0x00922744]
    x87_push(c, double(F(0x83EE38u)));  // 001BBA47 fld [0x0083EE38]
    c.esp = c.esp + 0x28u;  // 001BBA4D add esp, 0x28
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001BBA50 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001BBA52 fstp st0
    if (!(da > db)) goto loc_001BBB1F;  // 001BBA54 jbe 0x001BBB1F
    Push(c, c.esi);  // 001BBA5A push esi
    CallAt(c, R32(0x922744u), 0x001BBA61);  // 001BBA5B call [0x00922744]
    x87_push(c, double(F(0x7F6A08u)));  // 001BBA61 fld [0x007F6A08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001BBA67 fxch st1
    c.esp = c.esp + 0x4u;  // 001BBA69 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001BBA6C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001BBA6E fstp st0
    if (!(da > db)) goto loc_001BBB1F;  // 001BBA70 jbe 0x001BBB1F
    Push(c, c.esi);  // 001BBA76 push esi
    CallAt(c, 0x0011DB20, 0x001BBA7C);  // 001BBA77 call 0x0011DB20
    c.edi = c.eax;  // 001BBA7C mov edi, eax
    c.esp = c.esp + 0x4u;  // 001BBA7E add esp, 0x04
    if (c.edi == c.ebx) {  // 001BBA83 jnz 0x001BBA8A
        c.edi = 0x922E94u;  // 001BBA85 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001BBA8A push 0xCCEE5C1
    c.ecx = c.edi;  // 001BBA8F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001BBA96);  // 001BBA91 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BBA98 jnz 0x001BBAAC
        c.eax = R32(0x922EB4u);  // 001BBA9A mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001BBA9F push eax
        Push(c, 0xCCEE5C1u);  // 001BBAA0 push 0xCCEE5C1
        c.ecx = c.edi;  // 001BBAA5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001BBAAC);  // 001BBAA7 call 0x0011EA10
    }
    Push(c, 0x83ADECu);  // 001BBAAC push 0x83ADEC
    c.ecx = c.esp + 0x3Cu;  // 001BBAB1 lea ecx, [esp+0x3C]
    W32(c.eax, 0x3A09EBu);  // 001BBAB5 mov dword ptr [eax], 0x3A09EB
    CallAt(c, 0x0011EB50, 0x001BBAC0);  // 001BBABB call 0x0011EB50
    Push(c, c.ebx);  // 001BBAC0 push ebx
    Push(c, c.ebx);  // 001BBAC1 push ebx
    c.eax = c.esp + 0x40u;  // 001BBAC2 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001BBAC6 push eax
    Push(c, c.esi);  // 001BBAC7 push esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 001BBAC8 mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x922740u), 0x001BBAD3);  // 001BBACD call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001BBAD3 add esp, 0x10
    c.ecx = c.esp + 0x38u;  // 001BBAD6 lea ecx, [esp+0x38]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 001BBADA mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x001BBAE3);  // 001BBADE call 0x0011D640
    Push(c, c.ecx);  // 001BBAE3 push ecx
    c.ecx = c.esp;  // 001BBAE4 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001BBAE6 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001BBAEA push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001BBAF4);  // 001BBAEF call 0x0011D5E0
    Push(c, c.ebx);  // 001BBAF4 push ebx
    c.eax = 0xA8F155C5u;  // 001BBAF5 mov eax, 0xA8F155C5
    Push(c, c.eax);  // 001BBAFA push eax
    Push(c, c.ecx);  // 001BBAFB push ecx
    c.eax = c.esp;  // 001BBAFC mov eax, esp
    c.ecx = c.esp + 0x28u;  // 001BBAFE lea ecx, [esp+0x28]
    W32(c.esp + 0x34u, c.esp);  // 001BBB02 mov [esp+0x34], esp
    Push(c, c.ecx);  // 001BBB06 push ecx
    W32(c.eax, c.esi);  // 001BBB07 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001BBB0E);  // 001BBB09 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001BBB0E add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 001BBB11 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x001BBB1A);  // 001BBB15 call 0x0011D640
    goto loc_001BBF2C;  // 001BBB1A jmp 0x001BBF2C
loc_001BBB1F:
    c.edx = R32(0x922EA8u);  // 001BBB1F mov edx, [0x00922EA8]
    Push(c, c.edx);  // 001BBB25 push edx
    Push(c, c.ecx);  // 001BBB26 push ecx
    c.eax = c.esp;  // 001BBB27 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001BBB29 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 001BBB2D push ecx
    W32(c.eax, 0x1u);  // 001BBB2E mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 001BBB34 mov eax, esp
    W32(c.eax, c.ebx);  // 001BBB36 mov [eax], ebx
    W32(c.esp + 0x30u, c.esp);  // 001BBB38 mov [esp+0x30], esp
    c.eax = 0x385D90u;  // 001BBB3C mov eax, 0x385D90
    Push(c, c.eax);  // 001BBB41 push eax
    c.eax = R32(0x8CF6F0u);  // 001BBB42 mov eax, [0x008CF6F0]
    c.ecx = 0x19669CD9u;  // 001BBB47 mov ecx, 0x19669CD9
    Push(c, c.ecx);  // 001BBB4C push ecx
    Push(c, c.eax);  // 001BBB4D push eax
    Push(c, c.ecx);  // 001BBB4E push ecx
    c.eax = c.esp;  // 001BBB4F mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001BBB51 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001BBB55 mov [eax], esi
    CallAt(c, 0x001BA730, 0x001BBB5C);  // 001BBB57 call 0x001BA730
    Push(c, c.esi);  // 001BBB5C push esi
    CallAt(c, 0x0011DB20, 0x001BBB62);  // 001BBB5D call 0x0011DB20
    c.edi = c.eax;  // 001BBB62 mov edi, eax
    c.esp = c.esp + 0x20u;  // 001BBB64 add esp, 0x20
    if (c.edi == c.ebx) {  // 001BBB69 jnz 0x001BBB70
        c.edi = 0x922E94u;  // 001BBB6B mov edi, 0x922E94
    }
    Push(c, 0xB7F3F874u);  // 001BBB70 push 0xB7F3F874
    c.ecx = c.edi;  // 001BBB75 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001BBB7C);  // 001BBB77 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BBB7E jnz 0x001BBB92
        c.eax = R32(0x922EB4u);  // 001BBB80 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001BBB85 push eax
        Push(c, 0xB7F3F874u);  // 001BBB86 push 0xB7F3F874
        c.ecx = c.edi;  // 001BBB8B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001BBB92);  // 001BBB8D call 0x0011EA10
    }
    W32(c.eax, 0x68698D3u);  // 001BBB92 mov dword ptr [eax], 0x68698D3
    c.ecx = R32(0x922EA8u);  // 001BBB98 mov ecx, [0x00922EA8]
    Push(c, c.ecx);  // 001BBB9E push ecx
    Push(c, c.ecx);  // 001BBB9F push ecx
    c.eax = c.esp;  // 001BBBA0 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001BBBA2 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 001BBBA6 push ecx
    W32(c.eax, 0x1u);  // 001BBBA7 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 001BBBAD mov eax, esp
    W32(c.eax, c.ebx);  // 001BBBAF mov [eax], ebx
    c.edx = R32(0x8CF720u);  // 001BBBB1 mov edx, [0x008CF720]
    W32(c.esp + 0x30u, c.esp);  // 001BBBB7 mov [esp+0x30], esp
    c.eax = 0x385D90u;  // 001BBBBB mov eax, 0x385D90
    Push(c, c.eax);  // 001BBBC0 push eax
    c.ecx = 0x70B89A4u;  // 001BBBC1 mov ecx, 0x70B89A4
    Push(c, c.ecx);  // 001BBBC6 push ecx
    Push(c, c.edx);  // 001BBBC7 push edx
loc_001BBBC8:
    Push(c, c.ecx);  // 001BBBC8 push ecx
    c.eax = c.esp;  // 001BBBC9 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001BBBCB mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001BBBCF mov [eax], esi
    CallAt(c, 0x001BA730, 0x001BBBD6);  // 001BBBD1 call 0x001BA730
    c.esp = c.esp + 0x1Cu;  // 001BBBD6 add esp, 0x1C
    goto loc_001BBF2C;  // 001BBBD9 jmp 0x001BBF2C
loc_001BBBDE:
    Push(c, 0x83ADECu);  // 001BBBDE push 0x83ADEC
    c.ecx = c.esp + 0x10u;  // 001BBBE3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x001BBBEC);  // 001BBBE7 call 0x0011EB50
    Push(c, c.ebx);  // 001BBBEC push ebx
    Push(c, c.ebx);  // 001BBBED push ebx
    c.eax = c.esp + 0x14u;  // 001BBBEE lea eax, [esp+0x14]
    Push(c, c.eax);  // 001BBBF2 push eax
    Push(c, c.esi);  // 001BBBF3 push esi
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 001BBBF4 mov byte ptr [esp+0x40], 0x02
    CallAt(c, R32(0x922740u), 0x001BBBFF);  // 001BBBF9 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001BBBFF add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 001BBC02 lea ecx, [esp+0x0C]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 001BBC06 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x001BBC0F);  // 001BBC0A call 0x0011D640
    c.ecx = R32(0x8CD7DCu);  // 001BBC0F mov ecx, [0x008CD7DC]
    c.edx = R32(0x8CF6FCu);  // 001BBC15 mov edx, [0x008CF6FC]
    Push(c, 0x1u);  // 001BBC1B push 0x01
    Push(c, 0x3F800000u);  // 001BBC1D push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001BBC22 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001BBC27 push 0x3F800000
    Push(c, c.ecx);  // 001BBC2C push ecx
    Push(c, c.edx);  // 001BBC2D push edx
    Push(c, 0x54E3B2B6u);  // 001BBC2E push 0x54E3B2B6
    Push(c, c.esi);  // 001BBC33 push esi
    CallAt(c, R32(0x9225E4u), 0x001BBC3A);  // 001BBC34 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 001BBC3A add esp, 0x1C
    c.ecx = c.esp;  // 001BBC3D mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001BBC3F mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001BBC43 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001BBC4D);  // 001BBC48 call 0x0011D5E0
    Push(c, 0x18E2B0u);  // 001BBC4D push 0x18E2B0
    c.eax = 0x54E3B2B6u;  // 001BBC52 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 001BBC57 push eax
    Push(c, c.ecx);  // 001BBC58 push ecx
    c.eax = c.esp;  // 001BBC59 mov eax, esp
    W32(c.eax, c.esi);  // 001BBC5B mov [eax], esi
    c.eax = c.esp + 0x2Cu;  // 001BBC5D lea eax, [esp+0x2C]
    W32(c.esp + 0x34u, c.esp);  // 001BBC61 mov [esp+0x34], esp
    Push(c, c.eax);  // 001BBC65 push eax
    CallAt(c, 0x001ADA20, 0x001BBC6B);  // 001BBC66 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001BBC6B add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 001BBC6E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x001BBC77);  // 001BBC72 call 0x0011D640
    Push(c, 0x70B89A4u);  // 001BBC77 push 0x70B89A4
    Push(c, c.esi);  // 001BBC7C push esi
    CallAt(c, R32(0x922DC4u), 0x001BBC83);  // 001BBC7D call [0x00922DC4]
    Push(c, c.esi);  // 001BBC83 push esi
    CallAt(c, 0x0011DB20, 0x001BBC89);  // 001BBC84 call 0x0011DB20
    c.edi = c.eax;  // 001BBC89 mov edi, eax
    c.esp = c.esp + 0xCu;  // 001BBC8B add esp, 0x0C
    if (c.edi == c.ebx) {  // 001BBC90 jnz 0x001BBC97
        c.edi = 0x922E94u;  // 001BBC92 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001BBC97 push 0xCCEE5C1
    c.ecx = c.edi;  // 001BBC9C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001BBCA3);  // 001BBC9E call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BBCA5 jnz 0x001BBCB9
        c.eax = R32(0x922EB4u);  // 001BBCA7 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001BBCAC push eax
        Push(c, 0xCCEE5C1u);  // 001BBCAD push 0xCCEE5C1
        c.ecx = c.edi;  // 001BBCB2 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001BBCB9);  // 001BBCB4 call 0x0011EA10
    }
    Push(c, 0x83ADECu);  // 001BBCB9 push 0x83ADEC
    c.ecx = c.esp + 0x14u;  // 001BBCBE lea ecx, [esp+0x14]
    W32(c.eax, 0x1C6CEu);  // 001BBCC2 mov dword ptr [eax], 0x1C6CE
    CallAt(c, 0x0011EB50, 0x001BBCCD);  // 001BBCC8 call 0x0011EB50
    Push(c, c.ebx);  // 001BBCCD push ebx
    Push(c, c.ebx);  // 001BBCCE push ebx
    c.ecx = c.esp + 0x18u;  // 001BBCCF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 001BBCD3 push ecx
    Push(c, c.esi);  // 001BBCD4 push esi
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 001BBCD5 mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x922740u), 0x001BBCE0);  // 001BBCDA call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001BBCE0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001BBCE3 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 001BBCE7 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x001BBCF0);  // 001BBCEB call 0x0011D640
    goto loc_001BBF2C;  // 001BBCF0 jmp 0x001BBF2C
loc_001BBCF5:
    CallAt(c, 0x0011DB20, 0x001BBCFA);  // 001BBCF5 call 0x0011DB20
    c.edi = c.eax;  // 001BBCFA mov edi, eax
    c.esp = c.esp + 0x4u;  // 001BBCFC add esp, 0x04
    if (c.edi == c.ebx) {  // 001BBD01 jnz 0x001BBD08
        c.edi = 0x922E94u;  // 001BBD03 mov edi, 0x922E94
    }
    Push(c, 0xB7F3F874u);  // 001BBD08 push 0xB7F3F874
    c.ecx = c.edi;  // 001BBD0D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001BBD14);  // 001BBD0F call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BBD16 jnz 0x001BBD2A
        c.eax = R32(0x922EB4u);  // 001BBD18 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001BBD1D push eax
        Push(c, 0xB7F3F874u);  // 001BBD1E push 0xB7F3F874
        c.ecx = c.edi;  // 001BBD23 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001BBD2A);  // 001BBD25 call 0x0011EA10
    }
    if (R32(c.eax) == 0x68698D3u) {  // 001BBD30 jnz 0x001BBD66
        c.edx = R32(0x922EA8u);  // 001BBD32 mov edx, [0x00922EA8]
        Push(c, c.edx);  // 001BBD38 push edx
        Push(c, c.ecx);  // 001BBD39 push ecx
        c.eax = c.esp;  // 001BBD3A mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001BBD3C mov [esp+0x2C], esp
        Push(c, c.ecx);  // 001BBD40 push ecx
        W32(c.eax, 0x1u);  // 001BBD41 mov dword ptr [eax], 0x01
        c.eax = c.esp;  // 001BBD47 mov eax, esp
        W32(c.eax, c.ebx);  // 001BBD49 mov [eax], ebx
        W32(c.esp + 0x30u, c.esp);  // 001BBD4B mov [esp+0x30], esp
        c.eax = 0x385D90u;  // 001BBD4F mov eax, 0x385D90
        Push(c, c.eax);  // 001BBD54 push eax
        c.eax = R32(0x8CF720u);  // 001BBD55 mov eax, [0x008CF720]
        c.ecx = 0x70B89A4u;  // 001BBD5A mov ecx, 0x70B89A4
        Push(c, c.ecx);  // 001BBD5F push ecx
        Push(c, c.eax);  // 001BBD60 push eax
        goto loc_001BBBC8;  // 001BBD61 jmp 0x001BBBC8
    }
    Push(c, c.esi);  // 001BBD66 push esi
    CallAt(c, 0x0011DB20, 0x001BBD6C);  // 001BBD67 call 0x0011DB20
    c.edi = c.eax;  // 001BBD6C mov edi, eax
    c.esp = c.esp + 0x4u;  // 001BBD6E add esp, 0x04
    if (c.edi == c.ebx) {  // 001BBD73 jnz 0x001BBD7A
        c.edi = 0x922E94u;  // 001BBD75 mov edi, 0x922E94
    }
    Push(c, 0xB7F3F874u);  // 001BBD7A push 0xB7F3F874
    c.ecx = c.edi;  // 001BBD7F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001BBD86);  // 001BBD81 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BBD88 jnz 0x001BBD9C
        c.eax = R32(0x922EB4u);  // 001BBD8A mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001BBD8F push eax
        Push(c, 0xB7F3F874u);  // 001BBD90 push 0xB7F3F874
        c.ecx = c.edi;  // 001BBD95 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001BBD9C);  // 001BBD97 call 0x0011EA10
    }
    if (R32(c.eax) != 0x70B89A4u) goto loc_001BBF2C;  // 001BBDA2 jnz 0x001BBF2C
    Push(c, c.esi);  // 001BBDA8 push esi
    CallAt(c, 0x0011DB20, 0x001BBDAE);  // 001BBDA9 call 0x0011DB20
    c.edi = c.eax;  // 001BBDAE mov edi, eax
    c.esp = c.esp + 0x4u;  // 001BBDB0 add esp, 0x04
    if (c.edi == c.ebx) {  // 001BBDB5 jnz 0x001BBDBC
        c.edi = 0x922E94u;  // 001BBDB7 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001BBDBC push 0xCCEE5C1
    c.ecx = c.edi;  // 001BBDC1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001BBDC8);  // 001BBDC3 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BBDCA jnz 0x001BBDDE
        c.eax = R32(0x922EB4u);  // 001BBDCC mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001BBDD1 push eax
        Push(c, 0xCCEE5C1u);  // 001BBDD2 push 0xCCEE5C1
        c.ecx = c.edi;  // 001BBDD7 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001BBDDE);  // 001BBDD9 call 0x0011EA10
    }
    if (R32(c.eax) == 0x385D90u) {  // 001BBDE4 jnz 0x001BBE27
        c.ecx = R32(0x922EA8u);  // 001BBDE6 mov ecx, [0x00922EA8]
        Push(c, c.ecx);  // 001BBDEC push ecx
        Push(c, c.ecx);  // 001BBDED push ecx
        c.eax = c.esp;  // 001BBDEE mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001BBDF0 mov [esp+0x2C], esp
        Push(c, c.ecx);  // 001BBDF4 push ecx
        W32(c.eax, 0x1u);  // 001BBDF5 mov dword ptr [eax], 0x01
        c.eax = c.esp;  // 001BBDFB mov eax, esp
        W32(c.eax, c.ebx);  // 001BBDFD mov [eax], ebx
        c.edx = R32(0x8CF774u);  // 001BBDFF mov edx, [0x008CF774]
        W32(c.esp + 0x30u, c.esp);  // 001BBE05 mov [esp+0x30], esp
        c.eax = 0x1C6CEu;  // 001BBE09 mov eax, 0x1C6CE
        Push(c, c.eax);  // 001BBE0E push eax
        c.ecx = 0x19669CD9u;  // 001BBE0F mov ecx, 0x19669CD9
        Push(c, c.ecx);  // 001BBE14 push ecx
        Push(c, c.edx);  // 001BBE15 push edx
        Push(c, c.ecx);  // 001BBE16 push ecx
        c.eax = c.esp;  // 001BBE17 mov eax, esp
        W32(c.esp + 0x40u, c.esp);  // 001BBE19 mov [esp+0x40], esp
        W32(c.eax, c.esi);  // 001BBE1D mov [eax], esi
        CallAt(c, 0x001BA730, 0x001BBE24);  // 001BBE1F call 0x001BA730
        c.esp = c.esp + 0x1Cu;  // 001BBE24 add esp, 0x1C
    }
    c.eax = R32(0x8CD7DCu);  // 001BBE27 mov eax, [0x008CD7DC]
    c.ecx = R32(0x8CF66Cu);  // 001BBE2C mov ecx, [0x008CF66C]
    Push(c, c.ebx);  // 001BBE32 push ebx
    Push(c, 0x3F800000u);  // 001BBE33 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001BBE38 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001BBE3D push 0x3F800000
    Push(c, c.eax);  // 001BBE42 push eax
    Push(c, c.ecx);  // 001BBE43 push ecx
    Push(c, 0x5FA3C33Du);  // 001BBE44 push 0x5FA3C33D
    Push(c, c.esi);  // 001BBE49 push esi
    CallAt(c, R32(0x9225E4u), 0x001BBE50);  // 001BBE4A call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001BBE50 add esp, 0x20
    Push(c, 0x83ADECu);  // 001BBE53 push 0x83ADEC
    c.ecx = c.esp + 0x18u;  // 001BBE58 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x001BBE61);  // 001BBE5C call 0x0011EB50
    Push(c, c.ebx);  // 001BBE61 push ebx
    Push(c, c.ebx);  // 001BBE62 push ebx
    c.edx = c.esp + 0x1Cu;  // 001BBE63 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001BBE67 push edx
    Push(c, c.esi);  // 001BBE68 push esi
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 001BBE69 mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x922740u), 0x001BBE74);  // 001BBE6E call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001BBE74 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 001BBE77 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 001BBE7B mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x001BBE84);  // 001BBE7F call 0x0011D640
    Push(c, c.ecx);  // 001BBE84 push ecx
    c.ecx = c.esp;  // 001BBE85 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001BBE87 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001BBE8B push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001BBE95);  // 001BBE90 call 0x0011D5E0
    Push(c, c.ebx);  // 001BBE95 push ebx
    c.eax = 0x5FA3C33Du;  // 001BBE96 mov eax, 0x5FA3C33D
    Push(c, c.eax);  // 001BBE9B push eax
    Push(c, c.ecx);  // 001BBE9C push ecx
    c.eax = c.esp;  // 001BBE9D mov eax, esp
    W32(c.eax, c.esi);  // 001BBE9F mov [eax], esi
    c.eax = c.esp + 0x30u;  // 001BBEA1 lea eax, [esp+0x30]
    W32(c.esp + 0x34u, c.esp);  // 001BBEA5 mov [esp+0x34], esp
    Push(c, c.eax);  // 001BBEA9 push eax
    CallAt(c, 0x001ADA20, 0x001BBEAF);  // 001BBEAA call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001BBEAF add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 001BBEB2 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x001BBEBB);  // 001BBEB6 call 0x0011D640
    Push(c, c.esi);  // 001BBEBB push esi
    CallAt(c, 0x0011DB20, 0x001BBEC1);  // 001BBEBC call 0x0011DB20
    c.edi = c.eax;  // 001BBEC1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001BBEC3 add esp, 0x04
    if (c.edi == c.ebx) {  // 001BBEC8 jnz 0x001BBECF
        c.edi = 0x922E94u;  // 001BBECA mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001BBECF push 0xCCEE5C1
    c.ecx = c.edi;  // 001BBED4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001BBEDB);  // 001BBED6 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001BBEDD jnz 0x001BBEF1
        c.eax = R32(0x922EB4u);  // 001BBEDF mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001BBEE4 push eax
        Push(c, 0xCCEE5C1u);  // 001BBEE5 push 0xCCEE5C1
        c.ecx = c.edi;  // 001BBEEA mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001BBEF1);  // 001BBEEC call 0x0011EA10
    }
    Push(c, 0x1u);  // 001BBEF1 push 0x01
    Push(c, 0x3F800000u);  // 001BBEF3 push 0x3F800000
    Push(c, c.ebx);  // 001BBEF8 push ebx
    W32(c.eax, 0x1C6CEu);  // 001BBEF9 mov dword ptr [eax], 0x1C6CE
    c.ecx = R32(0x8CD7DCu);  // 001BBEFF mov ecx, [0x008CD7DC]
    c.edx = R32(0x8CF678u);  // 001BBF05 mov edx, [0x008CF678]
    Push(c, 0x3F800000u);  // 001BBF0B push 0x3F800000
    Push(c, c.ecx);  // 001BBF10 push ecx
    Push(c, c.edx);  // 001BBF11 push edx
    Push(c, c.esi);  // 001BBF12 push esi
    CallAt(c, R32(0x9225C8u), 0x001BBF19);  // 001BBF13 call [0x009225C8]
    c.esp = c.esp + 0x18u;  // 001BBF19 add esp, 0x18
    c.eax = c.esp;  // 001BBF1C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001BBF1E mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001BBF22 mov [eax], esi
    CallAt(c, 0x001ACD90, 0x001BBF29);  // 001BBF24 call 0x001ACD90
    c.esp = c.esp + 0x4u;  // 001BBF29 add esp, 0x04
loc_001BBF2C:
    Push(c, c.esi);  // 001BBF2C push esi
    CallAt(c, R32(0x922DC0u), 0x001BBF33);  // 001BBF2D call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001BBF33 add esp, 0x04
    if (c.eax == 0x19669CD9u) goto loc_001BB987;  // 001BBF3B jz 0x001BB987
loc_001BBF41:
    c.ecx = c.esp + 0x3Cu;  // 001BBF41 lea ecx, [esp+0x3C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 001BBF45 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001BBF52);  // 001BBF4D call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 001BBF52 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 001BBF56 pop edi
    c.esi = Pop(c);  // 001BBF57 pop esi
    W32(c.fs_base, c.ecx);  // 001BBF58 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001BBF5F pop ebx
    c.esp = c.esp + 0x28u;  // 001BBF60 add esp, 0x28
    return Ret(c);  // 001BBF63 ret
}

// BroScr_GoToBalconyNode (001B5280): (an actor, a node) script thread: sends the actor to the node (a random one of its targets when none is given), with the node's radius and flags, and has him use the node's machine gun on arrival
void BroScr_GoToBalconyNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001B5280 push 0xFFFFFFFF
    Push(c, 0x370E82u);  // 001B5282 push 0x370E82
    c.eax = R32(c.fs_base);  // 001B5287 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001B528D push eax
    W32(c.fs_base, c.esp);  // 001B528E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 001B5295 sub esp, 0x20
    Push(c, c.ebx);  // 001B5298 push ebx
    Push(c, c.ebp);  // 001B5299 push ebp
    Push(c, c.esi);  // 001B529A push esi
    c.ebp = 0u;  // 001B529B xor ebp, ebp
    W32(c.esp + 0x10u, c.ebp);  // 001B529D mov [esp+0x10], ebp
    c.esi = R32(c.esp + 0x3Cu);  // 001B52A1 mov esi, [esp+0x3C]
    Push(c, c.edi);  // 001B52A5 push edi
    Push(c, c.esi);  // 001B52A6 push esi
    CallAt(c, 0x0011DB20, 0x001B52AC);  // 001B52A7 call 0x0011DB20
    c.edi = c.eax;  // 001B52AC mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B52AE add esp, 0x04
    if (c.edi == c.ebp) {  // 001B52B3 jnz 0x001B52BA
        c.edi = 0x922E94u;  // 001B52B5 mov edi, 0x922E94
    }
    Push(c, 0xA287DC52u);  // 001B52BA push 0xA287DC52
    c.ecx = c.edi;  // 001B52BF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B52C6);  // 001B52C1 call 0x0011DB70
    if (c.eax == c.ebp) {  // 001B52C8 jnz 0x001B52E4
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001B52CA mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 001B52CF mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 001B52D3 mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 001B52D7 push ecx
        Push(c, 0xA287DC52u);  // 001B52D8 push 0xA287DC52
        c.ecx = c.edi;  // 001B52DD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B52E4);  // 001B52DF call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_001B585E;  // 001B52E7 jnz 0x001B585E
    Push(c, 0x6730AE8u);  // 001B52ED push 0x6730AE8
    Push(c, c.esi);  // 001B52F2 push esi
    CallAt(c, R32(0x922188u), 0x001B52F9);  // 001B52F3 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001B52F9 add esp, 0x08
    Push(c, 0x8263F8u);  // 001B52FC push 0x8263F8
    Push(c, c.ecx);  // 001B5301 push ecx
    c.eax = c.esp;  // 001B5302 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001B5304 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001B5308 mov [eax], esi
    CallAt(c, 0x0011D930, 0x001B530F);  // 001B530A call 0x0011D930
    c.esp = c.esp + 0x8u;  // 001B530F add esp, 0x08
    W32(c.esp + 0x24u, c.ebp);  // 001B5312 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 001B5316 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 001B531A mov [esp+0x2C], ebp
    c.eax = R32(c.esp + 0x44u);  // 001B531E mov eax, [esp+0x44]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, c.ebp);  // 001B5324 mov [esp+0x38], ebp
    if (ua != ub) {  // 001B5328 jz 0x001B5333
        if (c.eax != 0xFFFFFFFFu) goto loc_001B5461;  // 001B532D jnz 0x001B5461
    }
    Push(c, 0x82DDA8u);  // 001B5333 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 001B5338 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x001B5341);  // 001B533C call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 001B5341 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001B5345 push edx
    c.ecx = c.esp + 0x44u;  // 001B5346 lea ecx, [esp+0x44]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 001B534A mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x00119E50, 0x001B5354);  // 001B534F call 0x00119E50
    c.ecx = c.esp + 0x24u;  // 001B5354 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 001B5358 push ecx
    c.edx = c.esp + 0x1Cu;  // 001B5359 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001B535D push edx
    Push(c, c.eax);  // 001B535E push eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 001B535F mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011F1B0, 0x001B5369);  // 001B5364 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 001B5369 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 001B536C lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 001B5370 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x001B537A);  // 001B5375 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 001B537A lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 001B537E mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x001B5388);  // 001B5383 call 0x0011D640
    Push(c, c.ecx);  // 001B5388 push ecx
    c.eax = c.esp;  // 001B5389 mov eax, esp
    W32(c.eax, c.esi);  // 001B538B mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001B538D lea eax, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 001B5391 mov [esp+0x24], esp
    Push(c, c.eax);  // 001B5395 push eax
    CallAt(c, 0x00193570, 0x001B539B);  // 001B5396 call 0x00193570
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001B539B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B539D add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001B53A2 jz 0x001B53E1
        c.eax = R32(c.esp + 0x2Cu);  // 001B53A4 mov eax, [esp+0x2C]
        if (int32_t(c.eax) > int32_t(0x1u)) {  // 001B53AB jle 0x001B53CC
            Push(c, c.eax);  // 001B53AD push eax
            CallAt(c, R32(0x92222Cu), 0x001B53B4);  // 001B53AE call [0x0092222C]
            c.esp = c.esp + 0x4u;  // 001B53B4 add esp, 0x04
            Push(c, c.eax);  // 001B53B7 push eax
            c.ecx = c.esp + 0x28u;  // 001B53B8 lea ecx, [esp+0x28]
            CallAt(c, 0x0045CEB0, 0x001B53C1);  // 001B53BC call 0x0045CEB0
            c.ecx = R32(c.eax);  // 001B53C1 mov ecx, [eax]
            W32(c.esp + 0x44u, c.ecx);  // 001B53C3 mov [esp+0x44], ecx
            goto loc_001B5461;  // 001B53C7 jmp 0x001B5461
        }
        Push(c, c.ebp);  // 001B53CC push ebp
        c.ecx = c.esp + 0x28u;  // 001B53CD lea ecx, [esp+0x28]
        CallAt(c, 0x0045CEB0, 0x001B53D6);  // 001B53D1 call 0x0045CEB0
        c.edx = R32(c.eax);  // 001B53D6 mov edx, [eax]
        W32(c.esp + 0x44u, c.edx);  // 001B53D8 mov [esp+0x44], edx
        goto loc_001B5461;  // 001B53DC jmp 0x001B5461
    }
    if (int32_t(R32(c.esp + 0x2Cu)) <= int32_t(c.ebp)) goto loc_001B5845;  // 001B53E5 jle 0x001B5845
    c.eax = R32(0x922EF8u);  // 001B53EB mov eax, [0x00922EF8]
    W32(c.eax + 0x198u, R32(c.eax + 0x198u) + 1u);  // 001B53F0 inc [eax+0x198]
    c.ecx = R32(0x922EF8u);  // 001B53F6 mov ecx, [0x00922EF8]
    c.eax = R32(c.ecx + 0x198u);  // 001B53FC mov eax, [ecx+0x198]
    c.edx = R32(c.esp + 0x2Cu);  // 001B5402 mov edx, [esp+0x2C]
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_001B542C;  // 001B5408 jl 0x001B542C
    c.ebx = c.ebx;  // 001B540A lea ebx, [ebx]
loc_001B5410:
    c.eax = c.eax - c.edx;  // 001B5410 sub eax, edx
    W32(c.ecx + 0x198u, c.eax);  // 001B5412 mov [ecx+0x198], eax
    c.ecx = R32(0x922EF8u);  // 001B5418 mov ecx, [0x00922EF8]
    c.eax = R32(c.ecx + 0x198u);  // 001B541E mov eax, [ecx+0x198]
    c.edx = R32(c.esp + 0x2Cu);  // 001B5424 mov edx, [esp+0x2C]
    if (int32_t(c.eax) >= int32_t(c.edx)) goto loc_001B5410;  // 001B542A jnl 0x001B5410
loc_001B542C:
    c.eax = R32(c.ecx + 0x198u);  // 001B542C mov eax, [ecx+0x198]
    c.edx = 0u;  // 001B5432 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 001B5436 setl dl
    c.eax = c.edx;  // 001B5439 mov eax, edx
    if (c.eax != c.ebp) {  // 001B543D jz 0x001B544B
        W32(c.ecx + 0x198u, c.ebp);  // 001B543F mov [ecx+0x198], ebp
        c.ecx = R32(0x922EF8u);  // 001B5445 mov ecx, [0x00922EF8]
    }
    c.ecx = R32(c.ecx + 0x198u);  // 001B544B mov ecx, [ecx+0x198]
    Push(c, c.ecx);  // 001B5451 push ecx
    c.ecx = c.esp + 0x28u;  // 001B5452 lea ecx, [esp+0x28]
    CallAt(c, 0x0045CEB0, 0x001B545B);  // 001B5456 call 0x0045CEB0
    c.eax = R32(c.eax);  // 001B545B mov eax, [eax]
    W32(c.esp + 0x44u, c.eax);  // 001B545D mov [esp+0x44], eax
loc_001B5461:
    c.ecx = c.esp + 0x1Cu;  // 001B5461 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001B5465 push ecx
    c.ecx = c.esp + 0x48u;  // 001B5466 lea ecx, [esp+0x48]
    CallAt(c, 0x00119A80, 0x001B546F);  // 001B546A call 0x00119A80
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x1Cu;  // 001B5471 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 001B5475 setnz bl
    CallAt(c, 0x0011D640, 0x001B547D);  // 001B5478 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001B5595;  // 001B547F jz 0x001B5595
    c.edx = c.esp + 0x1Cu;  // 001B5485 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001B5489 push edx
    c.ecx = c.esp + 0x48u;  // 001B548A lea ecx, [esp+0x48]
    CallAt(c, 0x00119A80, 0x001B5493);  // 001B548E call 0x00119A80
    Push(c, 0x1u);  // 001B5493 push 0x01
    Push(c, c.ebp);  // 001B5495 push ebp
    Push(c, c.ebp);  // 001B5496 push ebp
    Push(c, 0xD786B4Cu);  // 001B5497 push 0xD786B4C
    c.ebx = 0x3u;  // 001B549C mov ebx, 0x03
    Push(c, c.eax);  // 001B54A1 push eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 001B54A2 mov byte ptr [esp+0x4C], bl
    CallAt(c, R32(0x9221C4u), 0x001B54AC);  // 001B54A6 call [0x009221C4]
    c.edi = c.eax;  // 001B54AC mov edi, eax
    c.esp = c.esp + 0x14u;  // 001B54AE add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 001B54B1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.edi);  // 001B54B5 mov [esp+0x18], edi
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 001B54B9 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x001B54C3);  // 001B54BE call 0x0011D640
    Push(c, c.edi);  // 001B54C3 push edi
    CallAt(c, R32(0x922214u), 0x001B54CA);  // 001B54C4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001B54CA add esp, 0x04
    if (c.eax == 0) goto loc_001B552E;  // 001B54CF jz 0x001B552E
    c.eax = c.esp + 0x20u;  // 001B54D1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 001B54D5 push eax
    c.ecx = c.esp + 0x1Cu;  // 001B54D6 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119D00, 0x001B54DF);  // 001B54DA call 0x00119D00
    Push(c, 0x839E80u);  // 001B54DF push 0x839E80
    Push(c, c.eax);  // 001B54E4 push eax
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 001B54E5 mov byte ptr [esp+0x40], 0x04
    W32(c.esp + 0x1Cu, 0x1u);  // 001B54EA mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D7C0, 0x001B54F7);  // 001B54F2 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001B54F7 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 001B54FC jnz 0x001B552A
        c.ecx = c.esp + 0x1Cu;  // 001B54FE lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 001B5502 push ecx
        c.ecx = c.esp + 0x1Cu;  // 001B5503 lea ecx, [esp+0x1C]
        CallAt(c, 0x00119D00, 0x001B550C);  // 001B5507 call 0x00119D00
        Push(c, 0x839E8Cu);  // 001B550C push 0x839E8C
        Push(c, c.eax);  // 001B5511 push eax
        W32(c.esp + 0x40u, 0x5u);  // 001B5512 mov dword ptr [esp+0x40], 0x05
        W32(c.esp + 0x1Cu, c.ebx);  // 001B551A mov [esp+0x1C], ebx
        CallAt(c, 0x0011D7C0, 0x001B5523);  // 001B551E call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001B5523 add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_001B552E;  // 001B5528 jz 0x001B552E
    }
    SetLow8(c.ebx, 0x1u);  // 001B552A mov bl, 0x01
    goto loc_001B5530;  // 001B552C jmp 0x001B5530
loc_001B552E:
    SetLow8(c.ebx, 0u);  // 001B552E xor bl, bl
loc_001B5530:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x2u;
    W32(c.esp + 0x38u, 0x4u);  // 001B5535 mov dword ptr [esp+0x38], 0x04
    if ((ua & ub) != 0) {  // 001B553D jz 0x001B5553
        c.eax = R32(c.esp + 0x14u);  // 001B553F mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFDu;  // 001B5543 and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x1Cu;  // 001B5546 lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.eax);  // 001B554A mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x001B5553);  // 001B554E call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x1u;
    W32(c.esp + 0x38u, c.ebp);  // 001B5558 mov [esp+0x38], ebp
    if ((ua & ub) != 0) {  // 001B555C jz 0x001B5572
        c.eax = R32(c.esp + 0x14u);  // 001B555E mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFEu;  // 001B5562 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x20u;  // 001B5565 lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.eax);  // 001B5569 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x001B5572);  // 001B556D call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_001B5595;  // 001B5574 jz 0x001B5595
    c.edx = c.esp + 0x40u;  // 001B5576 lea edx, [esp+0x40]
    Push(c, c.edx);  // 001B557A push edx
    Push(c, c.ecx);  // 001B557B push ecx
    c.eax = c.esp;  // 001B557C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001B557E mov [esp+0x28], esp
    Push(c, 0x19A400u);  // 001B5582 push 0x19A400
    Push(c, c.ebp);  // 001B5587 push ebp
    Push(c, c.ebp);  // 001B5588 push ebp
    Push(c, c.ebp);  // 001B5589 push ebp
    Push(c, c.ebp);  // 001B558A push ebp
    W32(c.eax, c.edi);  // 001B558B mov [eax], edi
    CallAt(c, 0x0045A6D0, 0x001B5592);  // 001B558D call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 001B5592 add esp, 0x1C
loc_001B5595:
    Push(c, c.ecx);  // 001B5595 push ecx
    c.eax = c.esp;  // 001B5596 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001B5598 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 001B559C mov [eax], esi
    c.eax = c.esp + 0x44u;  // 001B559E lea eax, [esp+0x44]
    Push(c, c.eax);  // 001B55A2 push eax
    CallAt(c, 0x001975F0, 0x001B55A8);  // 001B55A3 call 0x001975F0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001B55A8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B55AA add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001B55DF;  // 001B55AF jz 0x001B55DF
    Push(c, c.ecx);  // 001B55B1 push ecx
    c.eax = c.esp;  // 001B55B2 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001B55B4 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 001B55B8 mov [eax], esi
    CallAt(c, 0x001975B0, 0x001B55BF);  // 001B55BA call 0x001975B0
    c.ecx = R32(c.eax);  // 001B55BF mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001B55C1 add esp, 0x04
    if (c.ecx == c.ebp) goto loc_001B55DF;  // 001B55C6 jz 0x001B55DF
    Push(c, c.ecx);  // 001B55C8 push ecx
    c.eax = c.esp;  // 001B55C9 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001B55CB mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 001B55CF mov [eax], esi
    CallAt(c, 0x00197FF0, 0x001B55D6);  // 001B55D1 call 0x00197FF0
    c.ecx = R32(c.esp + 0x48u);  // 001B55D6 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x4u;  // 001B55DA add esp, 0x04
    W32(c.eax, c.ecx);  // 001B55DD mov [eax], ecx
loc_001B55DF:
    c.edx = c.esp + 0x44u;  // 001B55DF lea edx, [esp+0x44]
    Push(c, c.edx);  // 001B55E3 push edx
    Push(c, c.esi);  // 001B55E4 push esi
    CallAt(c, R32(0x922688u), 0x001B55EB);  // 001B55E5 call [0x00922688]
    c.esp = c.esp + 0x4u;  // 001B55EB add esp, 0x04
    c.eax = c.esp;  // 001B55EE mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001B55F0 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 001B55F4 mov [eax], esi
    c.eax = c.esp + 0x44u;  // 001B55F6 lea eax, [esp+0x44]
    Push(c, c.eax);  // 001B55FA push eax
    CallAt(c, 0x00194BB0, 0x001B5600);  // 001B55FB call 0x00194BB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001B5600 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B5602 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001B563A;  // 001B5607 jz 0x001B563A
    Push(c, c.ecx);  // 001B5609 push ecx
    c.eax = c.esp;  // 001B560A mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001B560C mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 001B5610 mov [eax], esi
    CallAt(c, 0x00194B70, 0x001B5617);  // 001B5612 call 0x00194B70
    c.ecx = R32(c.eax);  // 001B5617 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001B5619 add esp, 0x04
    if (c.ecx == c.ebp) goto loc_001B563A;  // 001B561E jz 0x001B563A
    Push(c, c.ecx);  // 001B5620 push ecx
    c.eax = c.esp;  // 001B5621 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001B5623 mov [esp+0x44], esp
    Push(c, 0x181B70u);  // 001B5627 push 0x181B70
    Push(c, c.ebp);  // 001B562C push ebp
    Push(c, c.ebp);  // 001B562D push ebp
    Push(c, c.ebp);  // 001B562E push ebp
    Push(c, c.ebp);  // 001B562F push ebp
    W32(c.eax, c.esi);  // 001B5630 mov [eax], esi
    CallAt(c, 0x0011A910, 0x001B5637);  // 001B5632 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 001B5637 add esp, 0x18
loc_001B563A:
    Push(c, c.ecx);  // 001B563A push ecx
    W32(c.esp + 0x44u, c.esp);  // 001B563B mov [esp+0x44], esp
    c.eax = c.esp;  // 001B563F mov eax, esp
    c.ecx = c.esp + 0x44u;  // 001B5641 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 001B5645 push ecx
    W32(c.eax, c.esi);  // 001B5646 mov [eax], esi
    CallAt(c, 0x00194A70, 0x001B564D);  // 001B5648 call 0x00194A70
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001B564D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B564F add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001B5654 jz 0x001B5678
        Push(c, c.ebp);  // 001B5656 push ebp
        Push(c, c.esi);  // 001B5657 push esi
        CallAt(c, R32(0x922DF4u), 0x001B565E);  // 001B5658 call [0x00922DF4]
        c.esp = c.esp + 0x8u;  // 001B565E add esp, 0x08
        c.eax = 0x32304Cu;  // 001B5661 mov eax, 0x32304C
        Push(c, c.eax);  // 001B5666 push eax
        Push(c, c.ecx);  // 001B5667 push ecx
        c.eax = c.esp;  // 001B5668 mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 001B566A mov [esp+0x48], esp
        W32(c.eax, c.esi);  // 001B566E mov [eax], esi
        CallAt(c, 0x0011E570, 0x001B5675);  // 001B5670 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 001B5675 add esp, 0x08
    }
    c.edx = R32(c.esp + 0x44u);  // 001B5678 mov edx, [esp+0x44]
    Push(c, c.edx);  // 001B567C push edx
    CallAt(c, R32(0x922AC8u), 0x001B5683);  // 001B567D call [0x00922AC8]
    x87_push(c, double(F(0x83EAFCu)));  // 001B5683 fld [0x0083EAFC]
    c.esp = c.esp + 0x4u;  // 001B5689 add esp, 0x04
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001B568C fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001B568E fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001B5690 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 001B5692 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001B5696 jnp 0x001B56B8
        c.eax = R32(c.esp + 0x44u);  // 001B5698 mov eax, [esp+0x44]
        Push(c, c.eax);  // 001B569C push eax
        CallAt(c, R32(0x922AC8u), 0x001B56A3);  // 001B569D call [0x00922AC8]
        FstpF(c, c.esp + 0x44u);  // 001B56A3 fstp [esp+0x44]
        c.ecx = R32(c.esp + 0x44u);  // 001B56A7 mov ecx, [esp+0x44]
        Push(c, c.ecx);  // 001B56AB push ecx
        Push(c, c.esi);  // 001B56AC push esi
        CallAt(c, R32(0x922DF4u), 0x001B56B3);  // 001B56AD call [0x00922DF4]
        c.esp = c.esp + 0xCu;  // 001B56B3 add esp, 0x0C
        goto loc_001B56E3;  // 001B56B6 jmp 0x001B56E3
    }
    Push(c, c.ecx);  // 001B56B8 push ecx
    W32(c.esp + 0x44u, c.esp);  // 001B56B9 mov [esp+0x44], esp
    c.eax = c.esp;  // 001B56BD mov eax, esp
    c.edx = c.esp + 0x44u;  // 001B56BF lea edx, [esp+0x44]
    Push(c, c.edx);  // 001B56C3 push edx
    W32(c.eax, c.esi);  // 001B56C4 mov [eax], esi
    CallAt(c, 0x00190490, 0x001B56CB);  // 001B56C6 call 0x00190490
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001B56CB mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B56CD add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_001B56E3;  // 001B56D2 jnz 0x001B56E3
    Push(c, 0x44000000u);  // 001B56D4 push 0x44000000
    Push(c, c.esi);  // 001B56D9 push esi
    CallAt(c, R32(0x922DF4u), 0x001B56E0);  // 001B56DA call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 001B56E0 add esp, 0x08
loc_001B56E3:
    c.eax = c.esp + 0x40u;  // 001B56E3 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001B56E7 push eax
    c.ecx = c.esp + 0x48u;  // 001B56E8 lea ecx, [esp+0x48]
    CallAt(c, 0x00119A80, 0x001B56F1);  // 001B56EC call 0x00119A80
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x40u;  // 001B56F3 lea ecx, [esp+0x40]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 001B56F7 setnz bl
    CallAt(c, 0x0011D640, 0x001B56FF);  // 001B56FA call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001B5845;  // 001B5701 jz 0x001B5845
    c.ecx = c.esp + 0x40u;  // 001B5707 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001B570B push ecx
    c.ecx = c.esp + 0x48u;  // 001B570C lea ecx, [esp+0x48]
    CallAt(c, 0x00119A80, 0x001B5715);  // 001B5710 call 0x00119A80
    Push(c, 0x1u);  // 001B5715 push 0x01
    Push(c, c.ebp);  // 001B5717 push ebp
    Push(c, c.ebp);  // 001B5718 push ebp
    Push(c, 0xD786B4Cu);  // 001B5719 push 0xD786B4C
    Push(c, c.eax);  // 001B571E push eax
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 001B571F mov byte ptr [esp+0x4C], 0x06
    CallAt(c, R32(0x9221C4u), 0x001B572A);  // 001B5724 call [0x009221C4]
    c.edi = c.eax;  // 001B572A mov edi, eax
    c.esp = c.esp + 0x14u;  // 001B572C add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 001B572F lea ecx, [esp+0x40]
    W32(c.esp + 0x18u, c.edi);  // 001B5733 mov [esp+0x18], edi
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 001B5737 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x001B5741);  // 001B573C call 0x0011D640
    Push(c, c.edi);  // 001B5741 push edi
    CallAt(c, R32(0x922214u), 0x001B5748);  // 001B5742 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001B5748 add esp, 0x04
    if (c.eax == 0) goto loc_001B57B6;  // 001B574D jz 0x001B57B6
    c.edx = c.esp + 0x20u;  // 001B574F lea edx, [esp+0x20]
    Push(c, c.edx);  // 001B5753 push edx
    c.ecx = c.esp + 0x1Cu;  // 001B5754 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119D00, 0x001B575D);  // 001B5758 call 0x00119D00
    c.edx = R32(c.esp + 0x14u);  // 001B575D mov edx, [esp+0x14]
    c.edx = c.edx | 0x4u;  // 001B5761 or edx, 0x04
    Push(c, 0x839E80u);  // 001B5764 push 0x839E80
    Push(c, c.eax);  // 001B5769 push eax
    W8(c.esp + 0x40u, uint8_t(0x7u));  // 001B576A mov byte ptr [esp+0x40], 0x07
    W32(c.esp + 0x1Cu, c.edx);  // 001B576F mov [esp+0x1C], edx
    CallAt(c, 0x0011D7C0, 0x001B5778);  // 001B5773 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001B5778 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 001B577D jnz 0x001B57B2
        c.eax = c.esp + 0x40u;  // 001B577F lea eax, [esp+0x40]
        Push(c, c.eax);  // 001B5783 push eax
        c.ecx = c.esp + 0x1Cu;  // 001B5784 lea ecx, [esp+0x1C]
        CallAt(c, 0x00119D00, 0x001B578D);  // 001B5788 call 0x00119D00
        c.edx = R32(c.esp + 0x14u);  // 001B578D mov edx, [esp+0x14]
        c.ecx = 0x8u;  // 001B5791 mov ecx, 0x08
        c.edx = c.edx | c.ecx;  // 001B5796 or edx, ecx
        Push(c, 0x839E8Cu);  // 001B5798 push 0x839E8C
        Push(c, c.eax);  // 001B579D push eax
        W32(c.esp + 0x40u, c.ecx);  // 001B579E mov [esp+0x40], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 001B57A2 mov [esp+0x1C], edx
        CallAt(c, 0x0011D7C0, 0x001B57AB);  // 001B57A6 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001B57AB add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_001B57B6;  // 001B57B0 jz 0x001B57B6
    }
    SetLow8(c.ebx, 0x1u);  // 001B57B2 mov bl, 0x01
    goto loc_001B57B8;  // 001B57B4 jmp 0x001B57B8
loc_001B57B6:
    SetLow8(c.ebx, 0u);  // 001B57B6 xor bl, bl
loc_001B57B8:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x8u;
    W32(c.esp + 0x38u, 0x7u);  // 001B57BD mov dword ptr [esp+0x38], 0x07
    if ((ua & ub) != 0) {  // 001B57C5 jz 0x001B57DB
        c.eax = R32(c.esp + 0x14u);  // 001B57C7 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFF7u;  // 001B57CB and eax, 0xFFFFFFF7
        c.ecx = c.esp + 0x40u;  // 001B57CE lea ecx, [esp+0x40]
        W32(c.esp + 0x14u, c.eax);  // 001B57D2 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x001B57DB);  // 001B57D6 call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x4u;
    W32(c.esp + 0x38u, c.ebp);  // 001B57E0 mov [esp+0x38], ebp
    if ((ua & ub) != 0) {  // 001B57E4 jz 0x001B57EF
        c.ecx = c.esp + 0x20u;  // 001B57E6 lea ecx, [esp+0x20]
        CallAt(c, 0x0011D640, 0x001B57EF);  // 001B57EA call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_001B5845;  // 001B57F1 jz 0x001B5845
    c.ecx = c.esp + 0x44u;  // 001B57F3 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 001B57F7 push ecx
    Push(c, c.esi);  // 001B57F8 push esi
    CallAt(c, R32(0x922688u), 0x001B57FF);  // 001B57F9 call [0x00922688]
    Push(c, 0x40800000u);  // 001B57FF push 0x40800000
    Push(c, c.esi);  // 001B5804 push esi
    CallAt(c, R32(0x922DF4u), 0x001B580B);  // 001B5805 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 001B580B add esp, 0x10
    Push(c, 0x83AD18u);  // 001B580E push 0x83AD18
    Push(c, c.ecx);  // 001B5813 push ecx
    c.eax = c.esp;  // 001B5814 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001B5816 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001B581A mov [eax], esi
    CallAt(c, 0x0011E750, 0x001B5821);  // 001B581C call 0x0011E750
    c.edx = R32(0x922EA8u);  // 001B5821 mov edx, [0x00922EA8]
    c.esp = c.esp + 0x8u;  // 001B5827 add esp, 0x08
    Push(c, c.edx);  // 001B582A push edx
    Push(c, c.ecx);  // 001B582B push ecx
    c.eax = c.esp;  // 001B582C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001B582E mov [esp+0x24], esp
    Push(c, c.ecx);  // 001B5832 push ecx
    W32(c.eax, c.edi);  // 001B5833 mov [eax], edi
    c.eax = c.esp;  // 001B5835 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001B5837 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001B583B mov [eax], esi
    CallAt(c, 0x001A6730, 0x001B5842);  // 001B583D call 0x001A6730
    c.esp = c.esp + 0xCu;  // 001B5842 add esp, 0x0C
loc_001B5845:
    c.eax = R32(c.esp + 0x24u);  // 001B5845 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 001B584B mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua == ub) goto loc_001B585E;  // 001B5853 jz 0x001B585E
    Push(c, c.eax);  // 001B5855 push eax
    CallAt(c, 0x002F5E10, 0x001B585B);  // 001B5856 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001B585B add esp, 0x04
loc_001B585E:
    c.ecx = R32(c.esp + 0x30u);  // 001B585E mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 001B5862 pop edi
    c.esi = Pop(c);  // 001B5863 pop esi
    c.ebp = Pop(c);  // 001B5864 pop ebp
    W32(c.fs_base, c.ecx);  // 001B5865 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001B586C pop ebx
    c.esp = c.esp + 0x2Cu;  // 001B586D add esp, 0x2C
    return Ret(c);  // 001B5870 ret
}

// BroScr_GrenadeThrowTriggers (001C51A0): (a trigger, a count) script thread: its targets parted into triggers and throw spots, a thread for each, then while the player stands in the trigger 'throw' notified with random pauses, as many times as the count says
void BroScr_GrenadeThrowTriggers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001C51A0 push 0xFFFFFFFF
    Push(c, 0x371567u);  // 001C51A2 push 0x371567
    c.eax = R32(c.fs_base);  // 001C51A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001C51AD push eax
    W32(c.fs_base, c.esp);  // 001C51AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 001C51B5 sub esp, 0x4C
    Push(c, c.ebx);  // 001C51B8 push ebx
    Push(c, c.ebp);  // 001C51B9 push ebp
    c.ebx = 0u;  // 001C51BA xor ebx, ebx
    Push(c, c.esi);  // 001C51BC push esi
    Push(c, c.edi);  // 001C51BD push edi
    W32(c.esp + 0x50u, c.ebx);  // 001C51BE mov [esp+0x50], ebx
    W32(c.esp + 0x54u, c.ebx);  // 001C51C2 mov [esp+0x54], ebx
    W32(c.esp + 0x58u, c.ebx);  // 001C51C6 mov [esp+0x58], ebx
    W32(c.esp + 0x64u, c.ebx);  // 001C51CA mov [esp+0x64], ebx
    W32(c.esp + 0x44u, c.ebx);  // 001C51CE mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.ebx);  // 001C51D2 mov [esp+0x48], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 001C51D6 mov [esp+0x4C], ebx
    W32(c.esp + 0x38u, c.ebx);  // 001C51DA mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 001C51DE mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 001C51E2 mov [esp+0x40], ebx
    c.eax = c.esp + 0x18u;  // 001C51E6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001C51EA push eax
    c.ecx = c.esp + 0x70u;  // 001C51EB lea ecx, [esp+0x70]
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 001C51EF mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x00119E50, 0x001C51F9);  // 001C51F4 call 0x00119E50
    Push(c, c.ebx);  // 001C51F9 push ebx
    c.edx = c.esp + 0x3Cu;  // 001C51FA lea edx, [esp+0x3C]
    Push(c, c.edx);  // 001C51FE push edx
    c.ecx = 0xD786B4Cu;  // 001C51FF mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 001C5204 push ecx
    Push(c, c.eax);  // 001C5205 push eax
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 001C5206 mov byte ptr [esp+0x74], 0x03
    CallAt(c, 0x0011F5D0, 0x001C5210);  // 001C520B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001C5210 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 001C5213 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 001C5217 mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011D640, 0x001C5221);  // 001C521C call 0x0011D640
    c.eax = R32(c.esp + 0x40u);  // 001C5221 mov eax, [esp+0x40]
    c.ecx = 0u;  // 001C5225 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 001C5229 setnle cl
    if (c.ecx == c.ebx) goto loc_001C530E;  // 001C522E jz 0x001C530E
    c.edi = 0u;  // 001C5234 xor edi, edi
    c.esi = 0x1u;  // 001C5236 mov esi, 0x01
    goto loc_001C5240;  // 001C523B jmp 0x001C5240
loc_001C5240:
    c.ebp = c.esi - 0x1u;  // 001C5240 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 001C5245 jnb 0x001C5250
        c.eax = R32(c.esp + 0x38u);  // 001C5247 mov eax, [esp+0x38]
        c.ecx = c.edi + c.eax * 1;  // 001C524B lea ecx, [edi+eax*1]
        goto loc_001C5265;  // 001C524E jmp 0x001C5265
    }
    c.ecx = c.esi + 0x3u;  // 001C5250 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 001C5253 push ecx
    Push(c, c.esi);  // 001C5254 push esi
    c.ecx = c.esp + 0x40u;  // 001C5255 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x001C525E);  // 001C5259 call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 001C525E mov edx, [esp+0x38]
    c.ecx = c.edi + c.edx * 1;  // 001C5262 lea ecx, [edi+edx*1]
loc_001C5265:
    c.eax = c.esp + 0x18u;  // 001C5265 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001C5269 push eax
    CallAt(c, 0x00119D00, 0x001C526F);  // 001C526A call 0x00119D00
    Push(c, 0x832270u);  // 001C526F push 0x832270
    Push(c, c.eax);  // 001C5274 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 001C5275 mov byte ptr [esp+0x6C], 0x04
    CallAt(c, 0x0011D7C0, 0x001C527F);  // 001C527A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001C527F add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 001C5282 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001C5286 mov bl, al
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 001C5288 mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011D640, 0x001C5292);  // 001C528D call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.esp + 0x40u);  // 001C5294 mov eax, [esp+0x40]
    if (ua != 0) {  // 001C5298 jz 0x001C52C5
        if (c.ebp < c.eax) {  // 001C529C jnb 0x001C52AB
            c.ecx = R32(c.esp + 0x38u);  // 001C529E mov ecx, [esp+0x38]
            c.eax = c.edi + c.ecx * 1;  // 001C52A2 lea eax, [edi+ecx*1]
            c.ecx = c.esp + 0x44u;  // 001C52A5 lea ecx, [esp+0x44]
            goto loc_001C52EA;  // 001C52A9 jmp 0x001C52EA
        }
        c.edx = c.esi + 0x3u;  // 001C52AB lea edx, [esi+0x03]
        Push(c, c.edx);  // 001C52AE push edx
        Push(c, c.esi);  // 001C52AF push esi
        c.ecx = c.esp + 0x40u;  // 001C52B0 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x001C52B9);  // 001C52B4 call 0x00015A90
        c.eax = R32(c.esp + 0x38u);  // 001C52B9 mov eax, [esp+0x38]
        c.eax = c.eax + c.edi;  // 001C52BD add eax, edi
        c.ecx = c.esp + 0x44u;  // 001C52BF lea ecx, [esp+0x44]
        goto loc_001C52EA;  // 001C52C3 jmp 0x001C52EA
    }
    if (c.ebp < c.eax) {  // 001C52C7 jnb 0x001C52D2
        c.ecx = R32(c.esp + 0x38u);  // 001C52C9 mov ecx, [esp+0x38]
        c.eax = c.edi + c.ecx * 1;  // 001C52CD lea eax, [edi+ecx*1]
        goto loc_001C52E6;  // 001C52D0 jmp 0x001C52E6
    }
    c.edx = c.esi + 0x3u;  // 001C52D2 lea edx, [esi+0x03]
    Push(c, c.edx);  // 001C52D5 push edx
    Push(c, c.esi);  // 001C52D6 push esi
    c.ecx = c.esp + 0x40u;  // 001C52D7 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x001C52E0);  // 001C52DB call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 001C52E0 mov eax, [esp+0x38]
    c.eax = c.eax + c.edi;  // 001C52E4 add eax, edi
loc_001C52E6:
    c.ecx = c.esp + 0x50u;  // 001C52E6 lea ecx, [esp+0x50]
loc_001C52EA:
    Push(c, c.eax);  // 001C52EA push eax
    CallAt(c, 0x00015B50, 0x001C52F0);  // 001C52EB call 0x00015B50
    c.eax = R32(c.esp + 0x40u);  // 001C52F0 mov eax, [esp+0x40]
    c.esi = c.esi + 1u;  // 001C52F4 inc esi
    c.edx = 0u;  // 001C52F5 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 001C52F7 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 001C52FA add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 001C52FF setl dl
    c.ecx = c.edx;  // 001C5302 mov ecx, edx
    if (c.ecx != 0) goto loc_001C5240;  // 001C5306 jnz 0x001C5240
    c.ebx = 0u;  // 001C530C xor ebx, ebx
loc_001C530E:
    c.ebp = R32(c.esp + 0x6Cu);  // 001C530E mov ebp, [esp+0x6C]
    Push(c, c.ecx);  // 001C5312 push ecx
    c.eax = c.esp;  // 001C5313 mov eax, esp
    W32(c.eax, c.ebp);  // 001C5315 mov [eax], ebp
    c.eax = c.esp + 0x16u;  // 001C5317 lea eax, [esp+0x16]
    W32(c.esp + 0x38u, c.esp);  // 001C531B mov [esp+0x38], esp
    Push(c, c.eax);  // 001C531F push eax
    CallAt(c, 0x00190EC0, 0x001C5325);  // 001C5320 call 0x00190EC0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001C5325 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001C5327 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001C532C jz 0x001C5379
        Push(c, c.ebp);  // 001C532E push ebp
        CallAt(c, 0x0011DB20, 0x001C5334);  // 001C532F call 0x0011DB20
        c.esi = c.eax;  // 001C5334 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001C5336 add esp, 0x04
        if (c.esi == c.ebx) {  // 001C533B jnz 0x001C5342
            c.esi = 0x922E94u;  // 001C533D mov esi, 0x922E94
        }
        Push(c, 0x807116C4u);  // 001C5342 push 0x807116C4
        c.ecx = c.esi;  // 001C5347 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001C534E);  // 001C5349 call 0x0011DB70
        if (c.eax == c.ebx) {  // 001C5350 jnz 0x001C5371
            LoadSS(c, 0, R32(0x922EACu));  // 001C5352 movss xmm0, dword ptr [0x00922EAC]
            W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001C535A movss [esp+0x18], xmm0
            c.ecx = R32(c.esp + 0x18u);  // 001C5360 mov ecx, [esp+0x18]
            Push(c, c.ecx);  // 001C5364 push ecx
            Push(c, 0x807116C4u);  // 001C5365 push 0x807116C4
            c.ecx = c.esi;  // 001C536A mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001C5371);  // 001C536C call 0x0011EA10
        }
        c.edx = R32(c.eax);  // 001C5371 mov edx, [eax]
        W32(c.esp + 0x14u, c.edx);  // 001C5373 mov [esp+0x14], edx
        goto loc_001C5387;  // 001C5377 jmp 0x001C5387
    }
    LoadSS(c, 0, R32(0x83EC98u));  // 001C5379 movss xmm0, dword ptr [0x0083EC98]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001C5381 movss [esp+0x14], xmm0
loc_001C5387:
    c.ecx = R32(c.esp + 0x58u);  // 001C5387 mov ecx, [esp+0x58]
    c.eax = 0u;  // 001C538B xor eax, eax
    c.esi = 0u;  // 001C538D xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 001C5391 setnle al
    if (c.eax == c.ebx) goto loc_001C5412;  // 001C5396 jz 0x001C5412
    c.ebx = 0x1BE660u;  // 001C5398 mov ebx, 0x1BE660
    c.ecx = c.ecx;  // 001C539D lea ecx, [ecx]
loc_001C53A0:
    if (c.esi < c.ecx) {  // 001C53A2 jnb 0x001C53AD
        c.eax = R32(c.esp + 0x50u);  // 001C53A4 mov eax, [esp+0x50]
        c.eax = c.eax + c.esi * 4;  // 001C53A8 lea eax, [eax+esi*4]
        goto loc_001C53C5;  // 001C53AB jmp 0x001C53C5
    }
    c.eax = c.esi + 0x1u;  // 001C53AD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 001C53B0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 001C53B3 push ecx
    Push(c, c.eax);  // 001C53B4 push eax
    c.ecx = c.esp + 0x58u;  // 001C53B5 lea ecx, [esp+0x58]
    CallAt(c, 0x00015A90, 0x001C53BE);  // 001C53B9 call 0x00015A90
    c.edx = R32(c.esp + 0x50u);  // 001C53BE mov edx, [esp+0x50]
    c.eax = c.edx + c.esi * 4;  // 001C53C2 lea eax, [edx+esi*4]
loc_001C53C5:
    c.edi = R32(c.eax);  // 001C53C5 mov edi, [eax]
    Push(c, 0x10u);  // 001C53C7 push 0x10
    CallAt(c, R32(0x922928u), 0x001C53CF);  // 001C53C9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001C53CF add esp, 0x04
    if (c.eax != 0) {  // 001C53D4 jz 0x001C53EB
        c.ecx = R32(c.esp + 0x14u);  // 001C53D6 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 001C53DA mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, c.ebx);  // 001C53E0 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 001C53E3 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 001C53E6 mov [eax+0x0C], ecx
        goto loc_001C53ED;  // 001C53E9 jmp 0x001C53ED
    }
    c.eax = 0u;  // 001C53EB xor eax, eax
loc_001C53ED:
    Push(c, 0x0u);  // 001C53ED push 0x00
    Push(c, c.eax);  // 001C53EF push eax
    Push(c, c.edi);  // 001C53F0 push edi
    Push(c, 0x0u);  // 001C53F1 push 0x00
    Push(c, 0x0u);  // 001C53F3 push 0x00
    Push(c, 0x0u);  // 001C53F5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001C53FD);  // 001C53F7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x70u);  // 001C53FD mov ecx, [esp+0x70]
    c.esp = c.esp + 0x18u;  // 001C5401 add esp, 0x18
    c.esi = c.esi + 1u;  // 001C5404 inc esi
    c.eax = 0u;  // 001C5405 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 001C5409 setl al
    if (c.eax != 0) goto loc_001C53A0;  // 001C540E jnz 0x001C53A0
    c.ebx = 0u;  // 001C5410 xor ebx, ebx
loc_001C5412:
    c.edx = R32(c.esp + 0x4Cu);  // 001C5412 mov edx, [esp+0x4C]
    c.eax = 0u;  // 001C5416 xor eax, eax
    c.esi = 0u;  // 001C5418 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 001C541C setnle al
    if (c.eax == c.ebx) goto loc_001C5494;  // 001C5421 jz 0x001C5494
    c.ebx = 0x1A53E0u;  // 001C5423 mov ebx, 0x1A53E0
loc_001C5428:
    if (c.esi >= R32(c.esp + 0x4Cu)) {  // 001C542C jb 0x001C543F
        c.eax = c.esi + 0x1u;  // 001C542E lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 001C5431 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 001C5434 push ecx
        Push(c, c.eax);  // 001C5435 push eax
        c.ecx = c.esp + 0x4Cu;  // 001C5436 lea ecx, [esp+0x4C]
        CallAt(c, 0x00015A90, 0x001C543F);  // 001C543A call 0x00015A90
    }
    c.edx = R32(c.esp + 0x44u);  // 001C543F mov edx, [esp+0x44]
    c.edi = R32(c.edx + c.esi * 4);  // 001C5443 mov edi, [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 001C5446 lea eax, [edx+esi*4]
    Push(c, 0x10u);  // 001C5449 push 0x10
    CallAt(c, R32(0x922928u), 0x001C5451);  // 001C544B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001C5451 add esp, 0x04
    if (c.eax != 0) {  // 001C5456 jz 0x001C546D
        c.ecx = R32(c.esp + 0x14u);  // 001C5458 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 001C545C mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, c.ebx);  // 001C5462 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 001C5465 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 001C5468 mov [eax+0x0C], ecx
        goto loc_001C546F;  // 001C546B jmp 0x001C546F
    }
    c.eax = 0u;  // 001C546D xor eax, eax
loc_001C546F:
    Push(c, 0x0u);  // 001C546F push 0x00
    Push(c, c.eax);  // 001C5471 push eax
    Push(c, c.edi);  // 001C5472 push edi
    Push(c, 0x0u);  // 001C5473 push 0x00
    Push(c, 0x0u);  // 001C5475 push 0x00
    Push(c, 0x0u);  // 001C5477 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001C547F);  // 001C5479 call [0x0092216C]
    c.edx = R32(c.esp + 0x64u);  // 001C547F mov edx, [esp+0x64]
    c.esp = c.esp + 0x18u;  // 001C5483 add esp, 0x18
    c.esi = c.esi + 1u;  // 001C5486 inc esi
    c.eax = 0u;  // 001C5487 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 001C548B setl al
    if (c.eax != 0) goto loc_001C5428;  // 001C5490 jnz 0x001C5428
    c.ebx = 0u;  // 001C5492 xor ebx, ebx
loc_001C5494:
    c.esi = R32(0x922EC0u);  // 001C5494 mov esi, [0x00922EC0]
    Push(c, c.ebp);  // 001C549A push ebp
    CallAt(c, R32(0x922B88u), 0x001C54A1);  // 001C549B call [0x00922B88]
    c.ecx = R32(0x922EC0u);  // 001C54A1 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 001C54A7 add esp, 0x04
    if (c.eax == c.ecx) goto loc_001C54CB;  // 001C54AC jz 0x001C54CB
    c.eax = 0u;  // 001C54AE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.ebx)) ? 1u : 0u);  // 001C54B2 setnle al
    if (c.eax == c.ebx) goto loc_001C54CB;  // 001C54B7 jz 0x001C54CB
    Push(c, c.ebp);  // 001C54B9 push ebp
    CallAt(c, R32(0x922B88u), 0x001C54C0);  // 001C54BA call [0x00922B88]
    c.esi = c.eax;  // 001C54C0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001C54C2 add esp, 0x04
    W32(c.esp + 0x18u, c.esi);  // 001C54C5 mov [esp+0x18], esi
    goto loc_001C54D7;  // 001C54C9 jmp 0x001C54D7
loc_001C54CB:
    W32(c.esp + 0x18u, 0x2u);  // 001C54CB mov dword ptr [esp+0x18], 0x02
    c.esi = R32(c.esp + 0x18u);  // 001C54D3 mov esi, [esp+0x18]
loc_001C54D7:
    c.eax = 0u;  // 001C54D7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.ebx)) ? 1u : 0u);  // 001C54DB setnle al
    if (c.eax == c.ebx) goto loc_001C572A;  // 001C54E0 jz 0x001C572A
loc_001C54E6:
    c.eax = 0xE2A210CFu;  // 001C54E6 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 001C54EB push eax
    Push(c, c.ecx);  // 001C54EC push ecx
    c.eax = c.esp;  // 001C54ED mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001C54EF mov [esp+0x3C], esp
    W32(c.eax, c.ebp);  // 001C54F3 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x001C54FA);  // 001C54F5 call 0x0011E570
    c.edx = R32(0x9236DCu);  // 001C54FA mov edx, [0x009236DC]
    Push(c, c.ebp);  // 001C5500 push ebp
    Push(c, c.edx);  // 001C5501 push edx
    CallAt(c, R32(0x922530u), 0x001C5508);  // 001C5502 call [0x00922530]
    c.esp = c.esp + 0x10u;  // 001C5508 add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_001C571B;  // 001C550D jz 0x001C571B
loc_001C5513:
    c.eax = c.esp + 0x1Cu;  // 001C5513 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 001C5517 push eax
    c.ecx = c.esp + 0x70u;  // 001C5518 lea ecx, [esp+0x70]
    CallAt(c, 0x00119E50, 0x001C5521);  // 001C551C call 0x00119E50
    Push(c, c.ebx);  // 001C5521 push ebx
    c.ecx = c.esp + 0x54u;  // 001C5522 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 001C5526 push ecx
    c.ecx = 0xD786B4Cu;  // 001C5527 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 001C552C push ecx
    Push(c, c.eax);  // 001C552D push eax
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 001C552E mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011F5D0, 0x001C5538);  // 001C5533 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001C5538 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 001C553B lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 001C553F mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011D640, 0x001C5549);  // 001C5544 call 0x0011D640
    Push(c, c.ecx);  // 001C5549 push ecx
    c.ecx = c.esp;  // 001C554A mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 001C554C mov [esp+0x38], esp
    Push(c, 0x7FA3ECu);  // 001C5550 push 0x7FA3EC
    CallAt(c, 0x0011EB50, 0x001C555A);  // 001C5555 call 0x0011EB50
    c.edx = c.esp + 0x54u;  // 001C555A lea edx, [esp+0x54]
    Push(c, c.edx);  // 001C555E push edx
    CallAt(c, 0x001A7950, 0x001C5564);  // 001C555F call 0x001A7950
    c.esp = c.esp + 0x4u;  // 001C5564 add esp, 0x04
    c.ecx = c.esp;  // 001C5567 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 001C5569 mov [esp+0x38], esp
    Push(c, 0x7FA3ECu);  // 001C556D push 0x7FA3EC
    CallAt(c, 0x0011EB50, 0x001C5577);  // 001C5572 call 0x0011EB50
    c.eax = c.esp + 0x48u;  // 001C5577 lea eax, [esp+0x48]
    Push(c, c.eax);  // 001C557B push eax
    CallAt(c, 0x001A7950, 0x001C5581);  // 001C557C call 0x001A7950
    c.esp = c.esp + 0x4u;  // 001C5581 add esp, 0x04
    c.eax = c.esp;  // 001C5584 mov eax, esp
    c.ecx = c.esp + 0x16u;  // 001C5586 lea ecx, [esp+0x16]
    W32(c.esp + 0x38u, c.esp);  // 001C558A mov [esp+0x38], esp
    Push(c, c.ecx);  // 001C558E push ecx
    W32(c.eax, c.ebp);  // 001C558F mov [eax], ebp
    CallAt(c, 0x00190540, 0x001C5596);  // 001C5591 call 0x00190540
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001C5596 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001C5598 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001C56DE;  // 001C559D jz 0x001C56DE
    Push(c, c.ecx);  // 001C55A3 push ecx
    c.eax = c.esp;  // 001C55A4 mov eax, esp
    c.edx = c.esp + 0x17u;  // 001C55A6 lea edx, [esp+0x17]
    W32(c.esp + 0x38u, c.esp);  // 001C55AA mov [esp+0x38], esp
    Push(c, c.edx);  // 001C55AE push edx
    W32(c.eax, c.ebp);  // 001C55AF mov [eax], ebp
    CallAt(c, 0x0018FB60, 0x001C55B6);  // 001C55B1 call 0x0018FB60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001C55B6 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001C55B8 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001C56DE;  // 001C55BD jz 0x001C56DE
    Push(c, c.ebp);  // 001C55C3 push ebp
    CallAt(c, 0x0011DB20, 0x001C55C9);  // 001C55C4 call 0x0011DB20
    c.esi = c.eax;  // 001C55C9 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001C55CB add esp, 0x04
    if (c.esi == c.ebx) {  // 001C55D0 jnz 0x001C55D7
        c.esi = 0x922E94u;  // 001C55D2 mov esi, 0x922E94
    }
    Push(c, 0x6C663F49u);  // 001C55D7 push 0x6C663F49
    c.ecx = c.esi;  // 001C55DC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001C55E3);  // 001C55DE call 0x0011DB70
    if (c.eax == c.ebx) {  // 001C55E5 jnz 0x001C5606
        LoadSS(c, 0, R32(0x922EACu));  // 001C55E7 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001C55EF movss [esp+0x20], xmm0
        c.eax = R32(c.esp + 0x20u);  // 001C55F5 mov eax, [esp+0x20]
        Push(c, c.eax);  // 001C55F9 push eax
        Push(c, 0x6C663F49u);  // 001C55FA push 0x6C663F49
        c.ecx = c.esi;  // 001C55FF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001C5606);  // 001C5601 call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.eax));  // 001C5606 movss xmm0, dword ptr [eax]
    Push(c, c.ebp);  // 001C560A push ebp
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001C560B movss [esp+0x2C], xmm0
    CallAt(c, 0x0011DB20, 0x001C5616);  // 001C5611 call 0x0011DB20
    c.esi = c.eax;  // 001C5616 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001C5618 add esp, 0x04
    if (c.esi == c.ebx) {  // 001C561D jnz 0x001C5624
        c.esi = 0x922E94u;  // 001C561F mov esi, 0x922E94
    }
    Push(c, 0x6C663E5Fu);  // 001C5624 push 0x6C663E5F
    c.ecx = c.esi;  // 001C5629 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001C5630);  // 001C562B call 0x0011DB70
    if (c.eax == c.ebx) {  // 001C5632 jnz 0x001C5653
        LoadSS(c, 0, R32(0x922EACu));  // 001C5634 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001C563C movss [esp+0x24], xmm0
        c.ecx = R32(c.esp + 0x24u);  // 001C5642 mov ecx, [esp+0x24]
        Push(c, c.ecx);  // 001C5646 push ecx
        Push(c, 0x6C663E5Fu);  // 001C5647 push 0x6C663E5F
        c.ecx = c.esi;  // 001C564C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001C5653);  // 001C564E call 0x0011EA10
    }
    LoadSS(c, 1, R32(c.eax));  // 001C5653 movss xmm1, dword ptr [eax]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 001C5657 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 001C565D subss xmm0, xmm1
    Push(c, c.ebp);  // 001C5661 push ebp
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 001C5662 movss [esp+0x34], xmm0
    CallAt(c, 0x0011DB20, 0x001C566D);  // 001C5668 call 0x0011DB20
    c.esi = c.eax;  // 001C566D mov esi, eax
    c.esp = c.esp + 0x4u;  // 001C566F add esp, 0x04
    if (c.esi == c.ebx) {  // 001C5674 jnz 0x001C567B
        c.esi = 0x922E94u;  // 001C5676 mov esi, 0x922E94
    }
    Push(c, 0x6C663E5Fu);  // 001C567B push 0x6C663E5F
    c.ecx = c.esi;  // 001C5680 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001C5687);  // 001C5682 call 0x0011DB70
    c.edi = c.eax;  // 001C5687 mov edi, eax
    if (c.edi == c.ebx) {  // 001C568B jnz 0x001C56AE
        LoadSS(c, 0, R32(0x922EACu));  // 001C568D movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001C5695 movss [esp+0x2C], xmm0
        c.edx = R32(c.esp + 0x2Cu);  // 001C569B mov edx, [esp+0x2C]
        Push(c, c.edx);  // 001C569F push edx
        Push(c, 0x6C663E5Fu);  // 001C56A0 push 0x6C663E5F
        c.ecx = c.esi;  // 001C56A5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001C56AC);  // 001C56A7 call 0x0011EA10
        c.edi = c.eax;  // 001C56AC mov edi, eax
    }
    c.eax = R32(c.esp + 0x30u);  // 001C56AE mov eax, [esp+0x30]
    Push(c, c.eax);  // 001C56B2 push eax
    CallAt(c, R32(0x922230u), 0x001C56B9);  // 001C56B3 call [0x00922230]
    c.ecx = R32(c.edi);  // 001C56B9 mov ecx, [edi]
    W32(c.esp + 0x38u, c.ecx);  // 001C56BB mov [esp+0x38], ecx
    x87_push(c, double(F(c.esp + 0x38u)));  // 001C56BF fld [esp+0x38]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 001C56C3 fadd st0, st1
    FstpF(c, c.esp + 0x18u);  // 001C56C5 fstp [esp+0x18]
    c.edx = R32(c.esp + 0x18u);  // 001C56C9 mov edx, [esp+0x18]
    Push(c, c.edx);  // 001C56CD push edx
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001C56CE fstp st0
    CallAt(c, 0x0011E4F0, 0x001C56D5);  // 001C56D0 call 0x0011E4F0
    c.esi = R32(c.esp + 0x20u);  // 001C56D5 mov esi, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 001C56D9 add esp, 0x08
    goto loc_001C56FA;  // 001C56DC jmp 0x001C56FA
loc_001C56DE:
    Push(c, 0x40E00000u);  // 001C56DE push 0x40E00000
    CallAt(c, R32(0x922230u), 0x001C56E9);  // 001C56E3 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001C56E9 fadd [0x0083EBA8]
    FstpF(c, c.esp);  // 001C56EF fstp [esp]
    CallAt(c, 0x0011E4F0, 0x001C56F7);  // 001C56F2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001C56F7 add esp, 0x04
loc_001C56FA:
    c.esi = c.esi - 1u;  // 001C56FA dec esi
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x18u, c.esi);  // 001C56FD mov [esp+0x18], esi
    if (int32_t(ua) <= int32_t(ub)) goto loc_001C571B;  // 001C5701 jle 0x001C571B
    c.eax = R32(0x9236DCu);  // 001C5703 mov eax, [0x009236DC]
    Push(c, c.ebp);  // 001C5708 push ebp
    Push(c, c.eax);  // 001C5709 push eax
    CallAt(c, R32(0x922530u), 0x001C5710);  // 001C570A call [0x00922530]
    c.esp = c.esp + 0x8u;  // 001C5710 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001C5513;  // 001C5715 jnz 0x001C5513
loc_001C571B:
    c.eax = 0u;  // 001C571B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.ebx)) ? 1u : 0u);  // 001C571F setnle al
    if (c.eax != c.ebx) goto loc_001C54E6;  // 001C5724 jnz 0x001C54E6
loc_001C572A:
    c.eax = R32(c.esp + 0x38u);  // 001C572A mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 001C5730 mov byte ptr [esp+0x64], 0x01
    if (ua != ub) {  // 001C5735 jz 0x001C5740
        Push(c, c.eax);  // 001C5737 push eax
        CallAt(c, 0x002F5E10, 0x001C573D);  // 001C5738 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001C573D add esp, 0x04
    }
    c.eax = R32(c.esp + 0x44u);  // 001C5740 mov eax, [esp+0x44]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 001C5746 mov byte ptr [esp+0x64], 0x00
    if (ua != ub) {  // 001C574B jz 0x001C5756
        Push(c, c.eax);  // 001C574D push eax
        CallAt(c, 0x002F5E10, 0x001C5753);  // 001C574E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001C5753 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x50u);  // 001C5756 mov eax, [esp+0x50]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 001C575C mov dword ptr [esp+0x64], 0xFFFFFFFF
    if (ua != ub) {  // 001C5764 jz 0x001C576F
        Push(c, c.eax);  // 001C5766 push eax
        CallAt(c, 0x002F5E10, 0x001C576C);  // 001C5767 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001C576C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x5Cu);  // 001C576F mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 001C5773 pop edi
    c.esi = Pop(c);  // 001C5774 pop esi
    c.ebp = Pop(c);  // 001C5775 pop ebp
    W32(c.fs_base, c.ecx);  // 001C5776 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001C577D pop ebx
    c.esp = c.esp + 0x58u;  // 001C577E add esp, 0x58
    return Ret(c);  // 001C5781 ret
}

// BroScr_InitActorAnimFields (001B7E70): (an actor) all the anim fields a new actor starts with: pose stand, movement stop, alertness casual, times now, the gun in the right hand, the combat run anim, the head look thread, and its accuracy by weapon kind and side
void BroScr_InitActorAnimFields(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001B7E70 push 0xFFFFFFFF
    Push(c, 0x370F68u);  // 001B7E72 push 0x370F68
    c.eax = R32(c.fs_base);  // 001B7E77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001B7E7D push eax
    W32(c.fs_base, c.esp);  // 001B7E7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001B7E85 push ecx
    Push(c, c.ebx);  // 001B7E86 push ebx
    Push(c, c.esi);  // 001B7E87 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 001B7E88 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 001B7E8C push edi
    Push(c, c.esi);  // 001B7E8D push esi
    CallAt(c, 0x0011DB20, 0x001B7E93);  // 001B7E8E call 0x0011DB20
    c.edi = c.eax;  // 001B7E93 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B7E95 add esp, 0x04
    if (c.edi == 0) {  // 001B7E9A jnz 0x001B7EA1
        c.edi = 0x922E94u;  // 001B7E9C mov edi, 0x922E94
    }
    Push(c, 0x602384D4u);  // 001B7EA1 push 0x602384D4
    c.ecx = c.edi;  // 001B7EA6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B7EAD);  // 001B7EA8 call 0x0011DB70
    if (c.eax == 0) {  // 001B7EAF jnz 0x001B7ECB
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001B7EB1 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 001B7EB6 mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 001B7EBA mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 001B7EBE push ecx
        Push(c, 0x602384D4u);  // 001B7EBF push 0x602384D4
        c.ecx = c.edi;  // 001B7EC4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B7ECB);  // 001B7EC6 call 0x0011EA10
    }
    Push(c, 0x70B89A4u);  // 001B7ECB push 0x70B89A4
    Push(c, c.esi);  // 001B7ED0 push esi
    W8(c.eax, uint8_t(0x0u));  // 001B7ED1 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922DC4u), 0x001B7EDA);  // 001B7ED4 call [0x00922DC4]
    Push(c, c.esi);  // 001B7EDA push esi
    CallAt(c, 0x0011DB20, 0x001B7EE0);  // 001B7EDB call 0x0011DB20
    c.edi = c.eax;  // 001B7EE0 mov edi, eax
    c.esp = c.esp + 0xCu;  // 001B7EE2 add esp, 0x0C
    if (c.edi == 0) {  // 001B7EE7 jnz 0x001B7EEE
        c.edi = 0x922E94u;  // 001B7EE9 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001B7EEE push 0xCCEE5C1
    c.ecx = c.edi;  // 001B7EF3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B7EFA);  // 001B7EF5 call 0x0011DB70
    if (c.eax == 0) {  // 001B7EFC jnz 0x001B7F10
        c.eax = R32(0x922EB4u);  // 001B7EFE mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B7F03 push eax
        Push(c, 0xCCEE5C1u);  // 001B7F04 push 0xCCEE5C1
        c.ecx = c.edi;  // 001B7F09 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B7F10);  // 001B7F0B call 0x0011EA10
    }
    Push(c, c.esi);  // 001B7F10 push esi
    W32(c.eax, 0x385D90u);  // 001B7F11 mov dword ptr [eax], 0x385D90
    CallAt(c, 0x0011DB20, 0x001B7F1C);  // 001B7F17 call 0x0011DB20
    c.edi = c.eax;  // 001B7F1C mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B7F1E add esp, 0x04
    if (c.edi == 0) {  // 001B7F23 jnz 0x001B7F2A
        c.edi = 0x922E94u;  // 001B7F25 mov edi, 0x922E94
    }
    Push(c, 0xBFC60F36u);  // 001B7F2A push 0xBFC60F36
    c.ecx = c.edi;  // 001B7F2F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B7F36);  // 001B7F31 call 0x0011DB70
    if (c.eax == 0) {  // 001B7F38 jnz 0x001B7F4C
        c.eax = R32(0x922EB4u);  // 001B7F3A mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B7F3F push eax
        Push(c, 0xBFC60F36u);  // 001B7F40 push 0xBFC60F36
        c.ecx = c.edi;  // 001B7F45 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B7F4C);  // 001B7F47 call 0x0011EA10
    }
    Push(c, c.esi);  // 001B7F4C push esi
    W32(c.eax, 0x36B1A5u);  // 001B7F4D mov dword ptr [eax], 0x36B1A5
    CallAt(c, 0x0011DB20, 0x001B7F58);  // 001B7F53 call 0x0011DB20
    c.edi = c.eax;  // 001B7F58 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B7F5A add esp, 0x04
    if (c.edi == 0) {  // 001B7F5F jnz 0x001B7F66
        c.edi = 0x922E94u;  // 001B7F61 mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001B7F66 push 0x175567A8
    c.ecx = c.edi;  // 001B7F6B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B7F72);  // 001B7F6D call 0x0011DB70
    if (c.eax == 0) {  // 001B7F74 jnz 0x001B7F88
        c.eax = R32(0x922EB4u);  // 001B7F76 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B7F7B push eax
        Push(c, 0x175567A8u);  // 001B7F7C push 0x175567A8
        c.ecx = c.edi;  // 001B7F81 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B7F88);  // 001B7F83 call 0x0011EA10
    }
    Push(c, c.esi);  // 001B7F88 push esi
    W32(c.eax, 0x36B1A5u);  // 001B7F89 mov dword ptr [eax], 0x36B1A5
    CallAt(c, 0x0011DB20, 0x001B7F94);  // 001B7F8F call 0x0011DB20
    c.edi = c.eax;  // 001B7F94 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B7F96 add esp, 0x04
    if (c.edi == 0) {  // 001B7F9B jnz 0x001B7FA2
        c.edi = 0x922E94u;  // 001B7F9D mov edi, 0x922E94
    }
    Push(c, 0x1DE0C645u);  // 001B7FA2 push 0x1DE0C645
    c.ecx = c.edi;  // 001B7FA7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B7FAE);  // 001B7FA9 call 0x0011DB70
    if (c.eax == 0) {  // 001B7FB0 jnz 0x001B7FC4
        c.eax = R32(0x922EB4u);  // 001B7FB2 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B7FB7 push eax
        Push(c, 0x1DE0C645u);  // 001B7FB8 push 0x1DE0C645
        c.ecx = c.edi;  // 001B7FBD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B7FC4);  // 001B7FBF call 0x0011EA10
    }
    Push(c, c.esi);  // 001B7FC4 push esi
    W32(c.eax, 0x36B1A5u);  // 001B7FC5 mov dword ptr [eax], 0x36B1A5
    CallAt(c, 0x0011DB20, 0x001B7FD0);  // 001B7FCB call 0x0011DB20
    c.edi = c.eax;  // 001B7FD0 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B7FD2 add esp, 0x04
    if (c.edi == 0) {  // 001B7FD7 jnz 0x001B7FDE
        c.edi = 0x922E94u;  // 001B7FD9 mov edi, 0x922E94
    }
    Push(c, 0x77F1E6FAu);  // 001B7FDE push 0x77F1E6FA
    c.ecx = c.edi;  // 001B7FE3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B7FEA);  // 001B7FE5 call 0x0011DB70
    if (c.eax == 0) {  // 001B7FEC jnz 0x001B8000
        c.eax = R32(0x922EC0u);  // 001B7FEE mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B7FF3 push eax
        Push(c, 0x77F1E6FAu);  // 001B7FF4 push 0x77F1E6FA
        c.ecx = c.edi;  // 001B7FF9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B8000);  // 001B7FFB call 0x0011EA10
    }
    W32(c.eax, 0xFFFFFFFFu);  // 001B8000 mov dword ptr [eax], 0xFFFFFFFF
    c.eax = 0x7151174u;  // 001B8006 mov eax, 0x7151174
    Push(c, c.eax);  // 001B800B push eax
    Push(c, c.ecx);  // 001B800C push ecx
    c.eax = c.esp;  // 001B800D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001B800F mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001B8013 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x001B801A);  // 001B8015 call 0x001AD3F0
    Push(c, c.esi);  // 001B801A push esi
    CallAt(c, 0x0011DB20, 0x001B8020);  // 001B801B call 0x0011DB20
    c.edi = c.eax;  // 001B8020 mov edi, eax
    c.esp = c.esp + 0xCu;  // 001B8022 add esp, 0x0C
    if (c.edi == 0) {  // 001B8027 jnz 0x001B802E
        c.edi = 0x922E94u;  // 001B8029 mov edi, 0x922E94
    }
    Push(c, 0xC786FA48u);  // 001B802E push 0xC786FA48
    c.ecx = c.edi;  // 001B8033 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B803A);  // 001B8035 call 0x0011DB70
    if (c.eax == 0) {  // 001B803C jnz 0x001B8050
        c.eax = R32(0x922EC0u);  // 001B803E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B8043 push eax
        Push(c, 0xC786FA48u);  // 001B8044 push 0xC786FA48
        c.ecx = c.edi;  // 001B8049 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B8050);  // 001B804B call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 001B8050 mov dword ptr [eax], 0x00
    CallAt(c, R32(0x9223C4u), 0x001B805C);  // 001B8056 call [0x009223C4]
    Push(c, c.esi);  // 001B805C push esi
    c.ebx = c.eax;  // 001B805D mov ebx, eax
    CallAt(c, 0x0011DB20, 0x001B8064);  // 001B805F call 0x0011DB20
    c.edi = c.eax;  // 001B8064 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B8066 add esp, 0x04
    if (c.edi == 0) {  // 001B806B jnz 0x001B8072
        c.edi = 0x922E94u;  // 001B806D mov edi, 0x922E94
    }
    Push(c, 0x900ED884u);  // 001B8072 push 0x900ED884
    c.ecx = c.edi;  // 001B8077 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B807E);  // 001B8079 call 0x0011DB70
    if (c.eax == 0) {  // 001B8080 jnz 0x001B8094
        c.eax = R32(0x922EC0u);  // 001B8082 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B8087 push eax
        Push(c, 0x900ED884u);  // 001B8088 push 0x900ED884
        c.ecx = c.edi;  // 001B808D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B8094);  // 001B808F call 0x0011EA10
    }
    Push(c, c.esi);  // 001B8094 push esi
    W32(c.eax, c.ebx);  // 001B8095 mov [eax], ebx
    CallAt(c, 0x0011DB20, 0x001B809C);  // 001B8097 call 0x0011DB20
    c.edi = c.eax;  // 001B809C mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B809E add esp, 0x04
    if (c.edi == 0) {  // 001B80A3 jnz 0x001B80AA
        c.edi = 0x922E94u;  // 001B80A5 mov edi, 0x922E94
    }
    Push(c, 0x2181000Bu);  // 001B80AA push 0x2181000B
    c.ecx = c.edi;  // 001B80AF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B80B6);  // 001B80B1 call 0x0011DB70
    if (c.eax == 0) {  // 001B80B8 jnz 0x001B80CC
        c.eax = R32(0x922EB4u);  // 001B80BA mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B80BF push eax
        Push(c, 0x2181000Bu);  // 001B80C0 push 0x2181000B
        c.ecx = c.edi;  // 001B80C5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B80CC);  // 001B80C7 call 0x0011EA10
    }
    Push(c, c.esi);  // 001B80CC push esi
    W32(c.eax, 0x353554u);  // 001B80CD mov dword ptr [eax], 0x353554
    CallAt(c, 0x0011DB20, 0x001B80D8);  // 001B80D3 call 0x0011DB20
    c.edi = c.eax;  // 001B80D8 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B80DA add esp, 0x04
    if (c.edi == 0) {  // 001B80DF jnz 0x001B80E6
        c.edi = 0x922E94u;  // 001B80E1 mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001B80E6 push 0x764918AE
    c.ecx = c.edi;  // 001B80EB mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B80F2);  // 001B80ED call 0x0011DB70
    if (c.eax == 0) {  // 001B80F4 jnz 0x001B8108
        c.eax = R32(0x922EB4u);  // 001B80F6 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B80FB push eax
        Push(c, 0x764918AEu);  // 001B80FC push 0x764918AE
        c.ecx = c.edi;  // 001B8101 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B8108);  // 001B8103 call 0x0011EA10
    }
    Push(c, c.esi);  // 001B8108 push esi
    W32(c.eax, 0xC028584Cu);  // 001B8109 mov dword ptr [eax], 0xC028584C
    CallAt(c, 0x0011DB20, 0x001B8114);  // 001B810F call 0x0011DB20
    c.edi = c.eax;  // 001B8114 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B8116 add esp, 0x04
    if (c.edi == 0) {  // 001B811B jnz 0x001B8122
        c.edi = 0x922E94u;  // 001B811D mov edi, 0x922E94
    }
    Push(c, 0x32222D6Eu);  // 001B8122 push 0x32222D6E
    c.ecx = c.edi;  // 001B8127 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B812E);  // 001B8129 call 0x0011DB70
    if (c.eax == 0) {  // 001B8130 jnz 0x001B8144
        c.eax = R32(0x922EC0u);  // 001B8132 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B8137 push eax
        Push(c, 0x32222D6Eu);  // 001B8138 push 0x32222D6E
        c.ecx = c.edi;  // 001B813D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B8144);  // 001B813F call 0x0011EA10
    }
    Push(c, c.esi);  // 001B8144 push esi
    W32(c.eax, 0x0u);  // 001B8145 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x001B8150);  // 001B814B call 0x0011DB20
    c.edi = c.eax;  // 001B8150 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B8152 add esp, 0x04
    if (c.edi == 0) {  // 001B8157 jnz 0x001B815E
        c.edi = 0x922E94u;  // 001B8159 mov edi, 0x922E94
    }
    Push(c, 0x8EF2AD7Cu);  // 001B815E push 0x8EF2AD7C
    c.ecx = c.edi;  // 001B8163 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B816A);  // 001B8165 call 0x0011DB70
    if (c.eax == 0) {  // 001B816C jnz 0x001B8180
        c.eax = R32(0x922EC0u);  // 001B816E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B8173 push eax
        Push(c, 0x8EF2AD7Cu);  // 001B8174 push 0x8EF2AD7C
        c.ecx = c.edi;  // 001B8179 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B8180);  // 001B817B call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 001B8180 mov dword ptr [eax], 0x00
    CallAt(c, R32(0x9223C4u), 0x001B818C);  // 001B8186 call [0x009223C4]
    Push(c, c.esi);  // 001B818C push esi
    c.ebx = c.eax;  // 001B818D mov ebx, eax
    CallAt(c, 0x0011DB20, 0x001B8194);  // 001B818F call 0x0011DB20
    c.edi = c.eax;  // 001B8194 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B8196 add esp, 0x04
    if (c.edi == 0) {  // 001B819B jnz 0x001B81A2
        c.edi = 0x922E94u;  // 001B819D mov edi, 0x922E94
    }
    Push(c, 0x32292CF8u);  // 001B81A2 push 0x32292CF8
    c.ecx = c.edi;  // 001B81A7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B81AE);  // 001B81A9 call 0x0011DB70
    if (c.eax == 0) {  // 001B81B0 jnz 0x001B81C4
        c.eax = R32(0x922EC0u);  // 001B81B2 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B81B7 push eax
        Push(c, 0x32292CF8u);  // 001B81B8 push 0x32292CF8
        c.ecx = c.edi;  // 001B81BD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B81C4);  // 001B81BF call 0x0011EA10
    }
    Push(c, c.esi);  // 001B81C4 push esi
    W32(c.eax, c.ebx);  // 001B81C5 mov [eax], ebx
    CallAt(c, 0x0011DB20, 0x001B81CC);  // 001B81C7 call 0x0011DB20
    c.edi = c.eax;  // 001B81CC mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B81CE add esp, 0x04
    if (c.edi == 0) {  // 001B81D3 jnz 0x001B81DA
        c.edi = 0x922E94u;  // 001B81D5 mov edi, 0x922E94
    }
    Push(c, 0xFA79D674u);  // 001B81DA push 0xFA79D674
    c.ecx = c.edi;  // 001B81DF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B81E6);  // 001B81E1 call 0x0011DB70
    if (c.eax == 0) {  // 001B81E8 jnz 0x001B81FC
        c.eax = R32(0x922EB4u);  // 001B81EA mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B81EF push eax
        Push(c, 0xFA79D674u);  // 001B81F0 push 0xFA79D674
        c.ecx = c.edi;  // 001B81F5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B81FC);  // 001B81F7 call 0x0011EA10
    }
    Push(c, 0x82DFEBu);  // 001B81FC push 0x82DFEB
    Push(c, c.esi);  // 001B8201 push esi
    W32(c.eax, 0x769CCD2u);  // 001B8202 mov dword ptr [eax], 0x769CCD2
    CallAt(c, 0x0011DB20, 0x001B820D);  // 001B8208 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B820D add esp, 0x04
    if (c.eax == 0) {  // 001B8212 jnz 0x001B8219
        c.eax = 0x922E94u;  // 001B8214 mov eax, 0x922E94
    }
    Push(c, 0x28CE30A6u);  // 001B8219 push 0x28CE30A6
    c.ecx = c.eax;  // 001B821E mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001B8225);  // 001B8220 call 0x00458DA0
    c.ecx = c.eax;  // 001B8225 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001B822C);  // 001B8227 call 0x0011DD20
    Push(c, c.esi);  // 001B822C push esi
    CallAt(c, 0x0011DB20, 0x001B8232);  // 001B822D call 0x0011DB20
    c.edi = c.eax;  // 001B8232 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B8234 add esp, 0x04
    if (c.edi == 0) {  // 001B8239 jnz 0x001B8240
        c.edi = 0x922E94u;  // 001B823B mov edi, 0x922E94
    }
    Push(c, 0xE057503Bu);  // 001B8240 push 0xE057503B
    c.ecx = c.edi;  // 001B8245 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B824C);  // 001B8247 call 0x0011DB70
    if (c.eax == 0) {  // 001B824E jnz 0x001B825D
        Push(c, c.eax);  // 001B8250 push eax
        Push(c, 0xE057503Bu);  // 001B8251 push 0xE057503B
        c.ecx = c.edi;  // 001B8256 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B825D);  // 001B8258 call 0x0011EA10
    }
    Push(c, c.esi);  // 001B825D push esi
    W32(c.eax, 0x0u);  // 001B825E mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x001B8269);  // 001B8264 call 0x0011DB20
    c.edi = c.eax;  // 001B8269 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B826B add esp, 0x04
    if (c.edi == 0) {  // 001B8270 jnz 0x001B8277
        c.edi = 0x922E94u;  // 001B8272 mov edi, 0x922E94
    }
    Push(c, 0x552CFCABu);  // 001B8277 push 0x552CFCAB
    c.ecx = c.edi;  // 001B827C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B8283);  // 001B827E call 0x0011DB70
    if (c.eax == 0) {  // 001B8285 jnz 0x001B82A2
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 001B8287 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.edx & 0xFF)));  // 001B828D mov byte ptr [esp+0x0C], dl
        c.eax = R32(c.esp + 0xCu);  // 001B8291 mov eax, [esp+0x0C]
        Push(c, c.eax);  // 001B8295 push eax
        Push(c, 0x552CFCABu);  // 001B8296 push 0x552CFCAB
        c.ecx = c.edi;  // 001B829B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B82A2);  // 001B829D call 0x0011EA10
    }
    Push(c, c.ecx);  // 001B82A2 push ecx
    W8(c.eax, uint8_t(0x0u));  // 001B82A3 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 001B82A6 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 001B82A8 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 001B82AC mov [eax], esi
    CallAt(c, 0x001AC470, 0x001B82B3);  // 001B82AE call 0x001AC470
    c.esp = c.esp + 0x4u;  // 001B82B3 add esp, 0x04
    Push(c, 0x826424u);  // 001B82B6 push 0x826424
    Push(c, c.esi);  // 001B82BB push esi
    CallAt(c, 0x0011DB20, 0x001B82C1);  // 001B82BC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001B82C1 add esp, 0x04
    if (c.eax == 0) {  // 001B82C6 jnz 0x001B82CD
        c.eax = 0x922E94u;  // 001B82C8 mov eax, 0x922E94
    }
    Push(c, 0x28CE30A6u);  // 001B82CD push 0x28CE30A6
    c.ecx = c.eax;  // 001B82D2 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001B82D9);  // 001B82D4 call 0x00458DA0
    Push(c, c.eax);  // 001B82D9 push eax
    CallAt(c, 0x0011D7C0, 0x001B82DF);  // 001B82DA call 0x0011D7C0
    Push(c, 0xCu);  // 001B82DF push 0x0C
    CallAt(c, R32(0x922928u), 0x001B82E7);  // 001B82E1 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 001B82E7 add esp, 0x0C
    if (c.eax != 0) {  // 001B82EC jz 0x001B8300
        W32(c.eax, 0x7F5BA0u);  // 001B82EE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1AC460u);  // 001B82F4 mov dword ptr [eax+0x04], 0x1AC460
        W32(c.eax + 0x8u, c.esi);  // 001B82FB mov [eax+0x08], esi
        goto loc_001B8302;  // 001B82FE jmp 0x001B8302
    }
    c.eax = 0u;  // 001B8300 xor eax, eax
loc_001B8302:
    Push(c, 0x0u);  // 001B8302 push 0x00
    Push(c, c.eax);  // 001B8304 push eax
    Push(c, c.esi);  // 001B8305 push esi
    Push(c, 0x0u);  // 001B8306 push 0x00
    Push(c, 0x0u);  // 001B8308 push 0x00
    Push(c, 0x0u);  // 001B830A push 0x00
    CallAt(c, R32(0x922168u), 0x001B8312);  // 001B830C call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001B8312 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x001B831B);  // 001B8315 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001B831D jz 0x001B8329
        Push(c, 0x0u);  // 001B831F push 0x00
        CallAt(c, 0x0011E540, 0x001B8326);  // 001B8321 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001B8326 add esp, 0x04
    }
    Push(c, c.esi);  // 001B8329 push esi
    CallAt(c, R32(0x922D30u), 0x001B8330);  // 001B832A call [0x00922D30]
    c.ecx = R32(0x922EB4u);  // 001B8330 mov ecx, [0x00922EB4]
    c.esp = c.esp + 0x4u;  // 001B8336 add esp, 0x04
    if (c.eax == c.ecx) goto loc_001B835A;  // 001B833B jz 0x001B835A
    Push(c, c.esi);  // 001B833D push esi
    CallAt(c, R32(0x922D30u), 0x001B8344);  // 001B833E call [0x00922D30]
    c.esp = c.esp + 0x4u;  // 001B8344 add esp, 0x04
    if (c.eax != 0) goto loc_001B835A;  // 001B8349 jnz 0x001B835A
    Push(c, 0x36B1A5u);  // 001B834B push 0x36B1A5
    Push(c, c.esi);  // 001B8350 push esi
    CallAt(c, R32(0x922D34u), 0x001B8357);  // 001B8351 call [0x00922D34]
    c.esp = c.esp + 0x8u;  // 001B8357 add esp, 0x08
loc_001B835A:
    Push(c, c.ecx);  // 001B835A push ecx
    c.eax = c.esp;  // 001B835B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 001B835D mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 001B8361 mov [eax], esi
    CallAt(c, 0x001A2CD0, 0x001B8368);  // 001B8363 call 0x001A2CD0
    c.eax = c.esp;  // 001B8368 mov eax, esp
    c.ecx = c.esp + 0x10u;  // 001B836A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 001B836E push ecx
    W32(c.eax, c.esi);  // 001B836F mov [eax], esi
    CallAt(c, 0x001A1040, 0x001B8376);  // 001B8371 call 0x001A1040
    c.edx = R32(c.esp + 0x14u);  // 001B8376 mov edx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 001B837A add esp, 0x08
    SetLow8(c.eax, (c.edx == 0x315AEFu) ? 1u : 0u);  // 001B8383 setz al
    Push(c, c.ecx);  // 001B8386 push ecx
    ua = (c.eax & 0xFF);
    c.eax = c.esp;  // 001B8389 mov eax, esp
    W32(c.eax, c.esi);  // 001B838B mov [eax], esi
    if (ua != 0) {  // 001B838D jz 0x001B83A2
        W32(c.esp + 0x10u, c.esp);  // 001B838F mov [esp+0x10], esp
        CallAt(c, 0x00191920, 0x001B8398);  // 001B8393 call 0x00191920
        LoadSS(c, 0, R32(0x83EF10u));  // 001B8398 movss xmm0, dword ptr [0x0083EF10]
        goto loc_001B83E0;  // 001B83A0 jmp 0x001B83E0
    }
    c.edx = c.esp + 0x10u;  // 001B83A2 lea edx, [esp+0x10]
    Push(c, c.edx);  // 001B83A6 push edx
    CallAt(c, 0x001A1040, 0x001B83AC);  // 001B83A7 call 0x001A1040
    c.edx = R32(c.esp + 0x14u);  // 001B83AC mov edx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 001B83B0 add esp, 0x08
    SetLow8(c.eax, (c.edx == 0x3819C9u) ? 1u : 0u);  // 001B83B9 setz al
    Push(c, c.ecx);  // 001B83BC push ecx
    ua = (c.eax & 0xFF);
    c.eax = c.esp;  // 001B83BF mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 001B83C1 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 001B83C5 mov [eax], esi
    if (ua != 0) {  // 001B83C7 jz 0x001B83D8
        CallAt(c, 0x00191920, 0x001B83CE);  // 001B83C9 call 0x00191920
        LoadSS(c, 0, R32(0x83F1F8u));  // 001B83CE movss xmm0, dword ptr [0x0083F1F8]
        goto loc_001B83E0;  // 001B83D6 jmp 0x001B83E0
    }
    CallAt(c, 0x00191920, 0x001B83DD);  // 001B83D8 call 0x00191920
    c.xmm[0] = X86Xmm{};  // 001B83DD xorps xmm0, xmm0
loc_001B83E0:
    W32(c.eax, c.xmm[0].u[0]);  // 001B83E0 movss [eax], xmm0
    c.esp = c.esp + 0x4u;  // 001B83E4 add esp, 0x04
    c.eax = c.esp + 0xCu;  // 001B83E7 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 001B83EB push eax
    c.ecx = c.esp + 0x24u;  // 001B83EC lea ecx, [esp+0x24]
    CallAt(c, 0x0011B2D0, 0x001B83F5);  // 001B83F0 call 0x0011B2D0
    Push(c, 0x83208Cu);  // 001B83F5 push 0x83208C
    Push(c, c.eax);  // 001B83FA push eax
    W32(c.esp + 0x20u, 0x0u);  // 001B83FB mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D7C0, 0x001B8408);  // 001B8403 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001B8408 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 001B840B lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001B840F mov bl, al
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 001B8411 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001B841E);  // 001B8419 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001B8420 jz 0x001B8443
        Push(c, c.ecx);  // 001B8422 push ecx
        c.eax = c.esp;  // 001B8423 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 001B8425 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 001B8429 mov [eax], esi
        CallAt(c, 0x00191920, 0x001B8430);  // 001B842B call 0x00191920
        LoadSS(c, 0, R32(c.eax));  // 001B8430 movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 001B8434 mulss xmm0, [0x0083EBA8]
        c.esp = c.esp + 0x4u;  // 001B843C add esp, 0x04
        W32(c.eax, c.xmm[0].u[0]);  // 001B843F movss [eax], xmm0
    }
    Push(c, c.esi);  // 001B8443 push esi
    CallAt(c, 0x0011DB20, 0x001B8449);  // 001B8444 call 0x0011DB20
    c.esi = c.eax;  // 001B8449 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001B844B add esp, 0x04
    if (c.esi == 0) {  // 001B8450 jnz 0x001B8457
        c.esi = 0x922E94u;  // 001B8452 mov esi, 0x922E94
    }
    Push(c, 0x77749BE9u);  // 001B8457 push 0x77749BE9
    c.ecx = c.esi;  // 001B845C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B8463);  // 001B845E call 0x0011DB70
    if (c.eax == 0) {  // 001B8465 jnz 0x001B8479
        c.eax = R32(0x922EC0u);  // 001B8467 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B846C push eax
        Push(c, 0x77749BE9u);  // 001B846D push 0x77749BE9
        c.ecx = c.esi;  // 001B8472 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B8479);  // 001B8474 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 001B8479 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 001B847D pop edi
    c.esi = Pop(c);  // 001B847E pop esi
    W32(c.eax, 0xFFF55D77u);  // 001B847F mov dword ptr [eax], 0xFFF55D77
    W32(c.fs_base, c.ecx);  // 001B8485 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001B848C pop ebx
    c.esp = c.esp + 0x10u;  // 001B848D add esp, 0x10
    return Ret(c);  // 001B8490 ret
}

// BroScr_AddActorToHangarChain (001BC150): script thread: the chain spots of the actor's own group picked out of the level's by side and name, put in its table, and the thread for its side started (BroScr_GoToChainNode, BroScr_FriendlyChainThink)
void BroScr_AddActorToHangarChain(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001BC150 push 0xFFFFFFFF
    Push(c, 0x3710FAu);  // 001BC152 push 0x3710FA
    c.eax = R32(c.fs_base);  // 001BC157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001BC15D push eax
    W32(c.fs_base, c.esp);  // 001BC15E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 001BC165 sub esp, 0x0C
    Push(c, c.ebx);  // 001BC168 push ebx
    Push(c, c.ebp);  // 001BC169 push ebp
    Push(c, c.esi);  // 001BC16A push esi
    Push(c, c.edi);  // 001BC16B push edi
    c.eax = c.esp + 0x18u;  // 001BC16C lea eax, [esp+0x18]
    c.ebp = 0u;  // 001BC170 xor ebp, ebp
    Push(c, c.eax);  // 001BC172 push eax
    c.ecx = c.esp + 0x30u;  // 001BC173 lea ecx, [esp+0x30]
    W32(c.esp + 0x14u, c.ebp);  // 001BC177 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, 0x3E8u);  // 001BC17B mov dword ptr [esp+0x18], 0x3E8
    CallAt(c, 0x00119E50, 0x001BC188);  // 001BC183 call 0x00119E50
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x18u;  // 001BC18A lea ecx, [esp+0x18]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 001BC18E setnz bl
    CallAt(c, 0x0011D640, 0x001BC196);  // 001BC191 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001BC3DA;  // 001BC198 jz 0x001BC3DA
    c.ecx = c.esp + 0x18u;  // 001BC19E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 001BC1A2 push ecx
    c.ecx = c.esp + 0x30u;  // 001BC1A3 lea ecx, [esp+0x30]
    CallAt(c, 0x0011B2D0, 0x001BC1AC);  // 001BC1A7 call 0x0011B2D0
    Push(c, 0x832084u);  // 001BC1AC push 0x832084
    Push(c, c.eax);  // 001BC1B1 push eax
    W32(c.esp + 0x2Cu, c.ebp);  // 001BC1B2 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D7C0, 0x001BC1BB);  // 001BC1B6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001BC1BB add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 001BC1BE lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001BC1C2 mov bl, al
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 001BC1C4 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001BC1D1);  // 001BC1CC call 0x0011D640
    c.ecx = 0u;  // 001BC1D1 xor ecx, ecx
    if ((c.ebx & 0xFF) == 0) goto loc_001BC2DA;  // 001BC1D5 jz 0x001BC2DA
    c.edx = R32(0x922EF8u);  // 001BC1DB mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x94u);  // 001BC1E1 mov eax, [edx+0x94]
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 001BC1E9 setnle cl
    c.eax = c.ecx;  // 001BC1EC mov eax, ecx
    if (c.eax == c.ebp) goto loc_001BC67D;  // 001BC1F0 jz 0x001BC67D
    c.esi = 0x1u;  // 001BC1F6 mov esi, 0x01
    goto loc_001BC200;  // 001BC1FB jmp 0x001BC200
loc_001BC200:
    c.edx = c.esp + 0x18u;  // 001BC200 lea edx, [esp+0x18]
    Push(c, c.edx);  // 001BC204 push edx
    c.ecx = c.esp + 0x30u;  // 001BC205 lea ecx, [esp+0x30]
    CallAt(c, 0x00119E50, 0x001BC20E);  // 001BC209 call 0x00119E50
    c.ebx = c.eax;  // 001BC20E mov ebx, eax
    c.edi = R32(0x922EF8u);  // 001BC210 mov edi, [0x00922EF8]
    c.ecx = R32(c.edi + 0x94u);  // 001BC216 mov ecx, [edi+0x94]
    c.edi = c.edi + 0x8Cu;  // 001BC21C add edi, 0x8C
    c.eax = c.esi - 0x1u;  // 001BC222 lea eax, [esi-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x24u, 0x1u);  // 001BC227 mov dword ptr [esp+0x24], 0x01
    if (ua >= ub) {  // 001BC22F jb 0x001BC23D
        c.eax = c.esi + 0x3u;  // 001BC231 lea eax, [esi+0x03]
        Push(c, c.eax);  // 001BC234 push eax
        Push(c, c.esi);  // 001BC235 push esi
        c.ecx = c.edi;  // 001BC236 mov ecx, edi
        CallAt(c, 0x00015A90, 0x001BC23D);  // 001BC238 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 001BC23D mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 001BC23F add eax, ebp
    c.eax = R32(c.eax);  // 001BC241 mov eax, [eax]
    Push(c, c.eax);  // 001BC243 push eax
    CallAt(c, 0x0011DB20, 0x001BC249);  // 001BC244 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BC249 add esp, 0x04
    if (c.eax == 0) {  // 001BC24E jnz 0x001BC255
        c.eax = 0x922E94u;  // 001BC250 mov eax, 0x922E94
    }
    Push(c, 0x99CA82D7u);  // 001BC255 push 0x99CA82D7
    c.ecx = c.eax;  // 001BC25A mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001BC261);  // 001BC25C call 0x00458DA0
    Push(c, c.eax);  // 001BC261 push eax
    Push(c, c.ebx);  // 001BC262 push ebx
    CallAt(c, 0x0011D820, 0x001BC268);  // 001BC263 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 001BC268 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 001BC26B lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001BC26F mov bl, al
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 001BC271 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001BC27E);  // 001BC279 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001BC280 jz 0x001BC2B2
        c.edi = R32(0x922EF8u);  // 001BC282 mov edi, [0x00922EF8]
        c.ecx = R32(c.edi + 0x94u);  // 001BC288 mov ecx, [edi+0x94]
        c.edi = c.edi + 0x8Cu;  // 001BC28E add edi, 0x8C
        c.eax = c.esi - 0x1u;  // 001BC294 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 001BC299 jb 0x001BC2A7
            c.ecx = c.esi + 0x3u;  // 001BC29B lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 001BC29E push ecx
            Push(c, c.esi);  // 001BC29F push esi
            c.ecx = c.edi;  // 001BC2A0 mov ecx, edi
            CallAt(c, 0x00015A90, 0x001BC2A7);  // 001BC2A2 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 001BC2A7 mov eax, [edi]
        c.edx = R32(c.eax + c.ebp * 1);  // 001BC2A9 mov edx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 001BC2AC add eax, ebp
        W32(c.esp + 0x10u, c.edx);  // 001BC2AE mov [esp+0x10], edx
    }
    c.eax = R32(0x922EF8u);  // 001BC2B2 mov eax, [0x00922EF8]
    c.eax = R32(c.eax + 0x94u);  // 001BC2B7 mov eax, [eax+0x94]
    c.esi = c.esi + 1u;  // 001BC2BD inc esi
    c.edx = 0u;  // 001BC2BE xor edx, edx
    c.ebp = c.ebp + 0x4u;  // 001BC2C0 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 001BC2C3 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 001BC2C8 setl dl
    c.eax = c.edx;  // 001BC2CB mov eax, edx
    if (c.eax != 0) goto loc_001BC200;  // 001BC2CF jnz 0x001BC200
    goto loc_001BC67D;  // 001BC2D5 jmp 0x001BC67D
loc_001BC2DA:
    c.eax = R32(0x922EF8u);  // 001BC2DA mov eax, [0x00922EF8]
    c.eax = R32(c.eax + 0xA0u);  // 001BC2DF mov eax, [eax+0xA0]
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 001BC2E7 setnle cl
    c.eax = c.ecx;  // 001BC2EA mov eax, ecx
    if (c.eax == c.ebp) goto loc_001BC67D;  // 001BC2EE jz 0x001BC67D
    c.esi = 0x1u;  // 001BC2F4 mov esi, 0x01
    c.esp = c.esp;  // 001BC2F9 lea esp, [esp]
loc_001BC300:
    c.edx = c.esp + 0x18u;  // 001BC300 lea edx, [esp+0x18]
    Push(c, c.edx);  // 001BC304 push edx
    c.ecx = c.esp + 0x30u;  // 001BC305 lea ecx, [esp+0x30]
    CallAt(c, 0x00119E50, 0x001BC30E);  // 001BC309 call 0x00119E50
    c.ebx = c.eax;  // 001BC30E mov ebx, eax
    c.edi = R32(0x922EF8u);  // 001BC310 mov edi, [0x00922EF8]
    c.ecx = R32(c.edi + 0xA0u);  // 001BC316 mov ecx, [edi+0xA0]
    c.edi = c.edi + 0x98u;  // 001BC31C add edi, 0x98
    c.eax = c.esi - 0x1u;  // 001BC322 lea eax, [esi-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x24u, 0x2u);  // 001BC327 mov dword ptr [esp+0x24], 0x02
    if (ua >= ub) {  // 001BC32F jb 0x001BC33D
        c.eax = c.esi + 0x3u;  // 001BC331 lea eax, [esi+0x03]
        Push(c, c.eax);  // 001BC334 push eax
        Push(c, c.esi);  // 001BC335 push esi
        c.ecx = c.edi;  // 001BC336 mov ecx, edi
        CallAt(c, 0x00015A90, 0x001BC33D);  // 001BC338 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 001BC33D mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 001BC33F add eax, ebp
    c.eax = R32(c.eax);  // 001BC341 mov eax, [eax]
    Push(c, c.eax);  // 001BC343 push eax
    CallAt(c, 0x0011DB20, 0x001BC349);  // 001BC344 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BC349 add esp, 0x04
    if (c.eax == 0) {  // 001BC34E jnz 0x001BC355
        c.eax = 0x922E94u;  // 001BC350 mov eax, 0x922E94
    }
    Push(c, 0x99CA82D7u);  // 001BC355 push 0x99CA82D7
    c.ecx = c.eax;  // 001BC35A mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001BC361);  // 001BC35C call 0x00458DA0
    Push(c, c.eax);  // 001BC361 push eax
    Push(c, c.ebx);  // 001BC362 push ebx
    CallAt(c, 0x0011D820, 0x001BC368);  // 001BC363 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 001BC368 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 001BC36B lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001BC36F mov bl, al
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 001BC371 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001BC37E);  // 001BC379 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001BC380 jz 0x001BC3B2
        c.edi = R32(0x922EF8u);  // 001BC382 mov edi, [0x00922EF8]
        c.ecx = R32(c.edi + 0xA0u);  // 001BC388 mov ecx, [edi+0xA0]
        c.edi = c.edi + 0x98u;  // 001BC38E add edi, 0x98
        c.eax = c.esi - 0x1u;  // 001BC394 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 001BC399 jb 0x001BC3A7
            c.ecx = c.esi + 0x3u;  // 001BC39B lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 001BC39E push ecx
            Push(c, c.esi);  // 001BC39F push esi
            c.ecx = c.edi;  // 001BC3A0 mov ecx, edi
            CallAt(c, 0x00015A90, 0x001BC3A7);  // 001BC3A2 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 001BC3A7 mov eax, [edi]
        c.edx = R32(c.eax + c.ebp * 1);  // 001BC3A9 mov edx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 001BC3AC add eax, ebp
        W32(c.esp + 0x10u, c.edx);  // 001BC3AE mov [esp+0x10], edx
    }
    c.eax = R32(0x922EF8u);  // 001BC3B2 mov eax, [0x00922EF8]
    c.eax = R32(c.eax + 0xA0u);  // 001BC3B7 mov eax, [eax+0xA0]
    c.esi = c.esi + 1u;  // 001BC3BD inc esi
    c.edx = 0u;  // 001BC3BE xor edx, edx
    c.ebp = c.ebp + 0x4u;  // 001BC3C0 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 001BC3C3 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 001BC3C8 setl dl
    c.eax = c.edx;  // 001BC3CB mov eax, edx
    if (c.eax != 0) goto loc_001BC300;  // 001BC3CF jnz 0x001BC300
    goto loc_001BC67D;  // 001BC3D5 jmp 0x001BC67D
loc_001BC3DA:
    c.eax = c.esp + 0x18u;  // 001BC3DA lea eax, [esp+0x18]
    Push(c, c.eax);  // 001BC3DE push eax
    c.ecx = c.esp + 0x30u;  // 001BC3DF lea ecx, [esp+0x30]
    CallAt(c, 0x0011B2D0, 0x001BC3E8);  // 001BC3E3 call 0x0011B2D0
    Push(c, 0x832084u);  // 001BC3E8 push 0x832084
    Push(c, c.eax);  // 001BC3ED push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 001BC3EE mov dword ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D7C0, 0x001BC3FB);  // 001BC3F6 call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 001BC3FB or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 001BC3FE add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 001BC401 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001BC405 mov bl, al
    W32(c.esp + 0x24u, c.esi);  // 001BC407 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x001BC410);  // 001BC40B call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001BC552;  // 001BC412 jz 0x001BC552
    Push(c, 0xCu);  // 001BC418 push 0x0C
    CallAt(c, R32(0x922928u), 0x001BC420);  // 001BC41A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001BC420 add esp, 0x04
    if (c.eax != c.ebp) {  // 001BC425 jz 0x001BC43D
        c.ecx = R32(c.esp + 0x2Cu);  // 001BC427 mov ecx, [esp+0x2C]
        W32(c.eax, 0x7F5BA0u);  // 001BC42B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x181610u);  // 001BC431 mov dword ptr [eax+0x04], 0x181610
        W32(c.eax + 0x8u, c.ecx);  // 001BC438 mov [eax+0x08], ecx
        goto loc_001BC43F;  // 001BC43B jmp 0x001BC43F
    }
    c.eax = 0u;  // 001BC43D xor eax, eax
loc_001BC43F:
    c.edx = R32(c.esp + 0x2Cu);  // 001BC43F mov edx, [esp+0x2C]
    Push(c, c.ebp);  // 001BC443 push ebp
    Push(c, c.eax);  // 001BC444 push eax
    Push(c, c.edx);  // 001BC445 push edx
    Push(c, c.ebp);  // 001BC446 push ebp
    Push(c, c.ebp);  // 001BC447 push ebp
    Push(c, c.ebp);  // 001BC448 push ebp
    CallAt(c, R32(0x92216Cu), 0x001BC44F);  // 001BC449 call [0x0092216C]
    c.eax = R32(0x922EF8u);  // 001BC44F mov eax, [0x00922EF8]
    c.esp = c.esp + 0x18u;  // 001BC454 add esp, 0x18
    if (c.eax != c.ebp) {  // 001BC459 jz 0x001BC460
        c.ecx = c.eax + 0x4u;  // 001BC45B lea ecx, [eax+0x04]
        goto loc_001BC462;  // 001BC45E jmp 0x001BC462
    }
    c.ecx = 0u;  // 001BC460 xor ecx, ecx
loc_001BC462:
    c.eax = 0x1B179A21u;  // 001BC462 mov eax, 0x1B179A21
    Push(c, c.eax);  // 001BC467 push eax
    Push(c, c.ecx);  // 001BC468 push ecx
    c.ecx = R32(c.ecx);  // 001BC469 mov ecx, [ecx]
    c.eax = c.esp;  // 001BC46B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001BC46D mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 001BC471 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x001BC478);  // 001BC473 call 0x0011E570
    c.edi = R32(0x922EF8u);  // 001BC478 mov edi, [0x00922EF8]
    c.eax = R32(c.edi + 0x94u);  // 001BC47E mov eax, [edi+0x94]
    c.edx = 0u;  // 001BC484 xor edx, edx
    c.esp = c.esp + 0x8u;  // 001BC486 add esp, 0x08
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 001BC48B setnle dl
    c.eax = c.edx;  // 001BC48E mov eax, edx
    if (c.eax == c.ebp) goto loc_001BC67D;  // 001BC492 jz 0x001BC67D
    c.esi = 0x1u;  // 001BC498 mov esi, 0x01
    c.ecx = c.ecx;  // 001BC49D lea ecx, [ecx]
loc_001BC4A0:
    c.ecx = R32(c.edi + 0x94u);  // 001BC4A0 mov ecx, [edi+0x94]
    c.edi = c.edi + 0x8Cu;  // 001BC4A6 add edi, 0x8C
    c.eax = c.esi - 0x1u;  // 001BC4AC lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 001BC4B1 jb 0x001BC4BF
        c.eax = c.esi + 0x3u;  // 001BC4B3 lea eax, [esi+0x03]
        Push(c, c.eax);  // 001BC4B6 push eax
        Push(c, c.esi);  // 001BC4B7 push esi
        c.ecx = c.edi;  // 001BC4B8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x001BC4BF);  // 001BC4BA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 001BC4BF mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 001BC4C1 add eax, ebp
    c.eax = R32(c.eax);  // 001BC4C3 mov eax, [eax]
    Push(c, c.eax);  // 001BC4C5 push eax
    CallAt(c, 0x0011DB20, 0x001BC4CB);  // 001BC4C6 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BC4CB add esp, 0x04
    if (c.eax == 0) {  // 001BC4D0 jnz 0x001BC4D7
        c.eax = 0x922E94u;  // 001BC4D2 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BC4D7 push 0x8969D6D6
    c.ecx = c.eax;  // 001BC4DC mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BC4E3);  // 001BC4DE call 0x0045CD50
    c.ebx = R32(c.eax + 0x8u);  // 001BC4E3 mov ebx, [eax+0x08]
    c.edx = R32(c.esp + 0x14u);  // 001BC4E6 mov edx, [esp+0x14]
    c.eax = 0u;  // 001BC4EA xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(c.edx)) ? 1u : 0u);  // 001BC4EE setl al
    if (c.eax != 0) {  // 001BC4F3 jz 0x001BC529
        c.edi = R32(0x922EF8u);  // 001BC4F5 mov edi, [0x00922EF8]
        c.ecx = R32(c.edi + 0x94u);  // 001BC4FB mov ecx, [edi+0x94]
        c.edi = c.edi + 0x8Cu;  // 001BC501 add edi, 0x8C
        c.eax = c.esi - 0x1u;  // 001BC507 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 001BC50C jb 0x001BC51A
            c.ecx = c.esi + 0x3u;  // 001BC50E lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 001BC511 push ecx
            Push(c, c.esi);  // 001BC512 push esi
            c.ecx = c.edi;  // 001BC513 mov ecx, edi
            CallAt(c, 0x00015A90, 0x001BC51A);  // 001BC515 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 001BC51A mov eax, [edi]
        c.edx = R32(c.eax + c.ebp * 1);  // 001BC51C mov edx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 001BC51F add eax, ebp
        W32(c.esp + 0x10u, c.edx);  // 001BC521 mov [esp+0x10], edx
        W32(c.esp + 0x14u, c.ebx);  // 001BC525 mov [esp+0x14], ebx
    }
    c.edi = R32(0x922EF8u);  // 001BC529 mov edi, [0x00922EF8]
    c.eax = R32(c.edi + 0x94u);  // 001BC52F mov eax, [edi+0x94]
    c.esi = c.esi + 1u;  // 001BC535 inc esi
    c.edx = 0u;  // 001BC536 xor edx, edx
    c.ebp = c.ebp + 0x4u;  // 001BC538 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 001BC53B lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 001BC540 setl dl
    c.eax = c.edx;  // 001BC543 mov eax, edx
    if (c.eax != 0) goto loc_001BC4A0;  // 001BC547 jnz 0x001BC4A0
    goto loc_001BC67D;  // 001BC54D jmp 0x001BC67D
loc_001BC552:
    c.eax = c.esp + 0x18u;  // 001BC552 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001BC556 push eax
    c.ecx = c.esp + 0x30u;  // 001BC557 lea ecx, [esp+0x30]
    CallAt(c, 0x0011B2D0, 0x001BC560);  // 001BC55B call 0x0011B2D0
    Push(c, 0x83208Cu);  // 001BC560 push 0x83208C
    Push(c, c.eax);  // 001BC565 push eax
    W32(c.esp + 0x2Cu, 0x4u);  // 001BC566 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D7C0, 0x001BC573);  // 001BC56E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001BC573 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 001BC576 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001BC57A mov bl, al
    W32(c.esp + 0x24u, c.esi);  // 001BC57C mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x001BC585);  // 001BC580 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001BC67D;  // 001BC587 jz 0x001BC67D
    c.ecx = R32(c.esp + 0x2Cu);  // 001BC58D mov ecx, [esp+0x2C]
    Push(c, 0x42800000u);  // 001BC591 push 0x42800000
    Push(c, c.ecx);  // 001BC596 push ecx
    CallAt(c, R32(0x922DF4u), 0x001BC59D);  // 001BC597 call [0x00922DF4]
    c.edi = R32(0x922EF8u);  // 001BC59D mov edi, [0x00922EF8]
    c.eax = R32(c.edi + 0xA0u);  // 001BC5A3 mov eax, [edi+0xA0]
    c.edx = 0u;  // 001BC5A9 xor edx, edx
    c.esp = c.esp + 0x8u;  // 001BC5AB add esp, 0x08
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 001BC5B0 setnle dl
    c.eax = c.edx;  // 001BC5B3 mov eax, edx
    if (c.eax == c.ebp) goto loc_001BC67D;  // 001BC5B7 jz 0x001BC67D
    c.esi = 0x1u;  // 001BC5BD mov esi, 0x01
    goto loc_001BC5D0;  // 001BC5C2 jmp 0x001BC5D0
loc_001BC5D0:
    c.ecx = R32(c.edi + 0xA0u);  // 001BC5D0 mov ecx, [edi+0xA0]
    c.edi = c.edi + 0x98u;  // 001BC5D6 add edi, 0x98
    c.eax = c.esi - 0x1u;  // 001BC5DC lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 001BC5E1 jb 0x001BC5EF
        c.eax = c.esi + 0x3u;  // 001BC5E3 lea eax, [esi+0x03]
        Push(c, c.eax);  // 001BC5E6 push eax
        Push(c, c.esi);  // 001BC5E7 push esi
        c.ecx = c.edi;  // 001BC5E8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x001BC5EF);  // 001BC5EA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 001BC5EF mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 001BC5F1 add eax, ebp
    c.eax = R32(c.eax);  // 001BC5F3 mov eax, [eax]
    Push(c, c.eax);  // 001BC5F5 push eax
    CallAt(c, 0x0011DB20, 0x001BC5FB);  // 001BC5F6 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BC5FB add esp, 0x04
    if (c.eax == 0) {  // 001BC600 jnz 0x001BC607
        c.eax = 0x922E94u;  // 001BC602 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BC607 push 0x8969D6D6
    c.ecx = c.eax;  // 001BC60C mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BC613);  // 001BC60E call 0x0045CD50
    c.ebx = R32(c.eax + 0x8u);  // 001BC613 mov ebx, [eax+0x08]
    c.edx = R32(c.esp + 0x14u);  // 001BC616 mov edx, [esp+0x14]
    c.eax = 0u;  // 001BC61A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(c.edx)) ? 1u : 0u);  // 001BC61E setl al
    if (c.eax != 0) {  // 001BC623 jz 0x001BC659
        c.edi = R32(0x922EF8u);  // 001BC625 mov edi, [0x00922EF8]
        c.ecx = R32(c.edi + 0xA0u);  // 001BC62B mov ecx, [edi+0xA0]
        c.edi = c.edi + 0x98u;  // 001BC631 add edi, 0x98
        c.eax = c.esi - 0x1u;  // 001BC637 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 001BC63C jb 0x001BC64A
            c.ecx = c.esi + 0x3u;  // 001BC63E lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 001BC641 push ecx
            Push(c, c.esi);  // 001BC642 push esi
            c.ecx = c.edi;  // 001BC643 mov ecx, edi
            CallAt(c, 0x00015A90, 0x001BC64A);  // 001BC645 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 001BC64A mov eax, [edi]
        c.edx = R32(c.eax + c.ebp * 1);  // 001BC64C mov edx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 001BC64F add eax, ebp
        W32(c.esp + 0x10u, c.edx);  // 001BC651 mov [esp+0x10], edx
        W32(c.esp + 0x14u, c.ebx);  // 001BC655 mov [esp+0x14], ebx
    }
    c.edi = R32(0x922EF8u);  // 001BC659 mov edi, [0x00922EF8]
    c.eax = R32(c.edi + 0xA0u);  // 001BC65F mov eax, [edi+0xA0]
    c.esi = c.esi + 1u;  // 001BC665 inc esi
    c.edx = 0u;  // 001BC666 xor edx, edx
    c.ebp = c.ebp + 0x4u;  // 001BC668 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 001BC66B lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 001BC670 setl dl
    c.eax = c.edx;  // 001BC673 mov eax, edx
    if (c.eax != 0) goto loc_001BC5D0;  // 001BC677 jnz 0x001BC5D0
loc_001BC67D:
    c.edi = R32(c.esp + 0x10u);  // 001BC67D mov edi, [esp+0x10]
    Push(c, c.edi);  // 001BC681 push edi
    CallAt(c, R32(0x922214u), 0x001BC688);  // 001BC682 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001BC688 add esp, 0x04
    if (c.eax == 0) goto loc_001BC7AA;  // 001BC68D jz 0x001BC7AA
    c.eax = c.esp + 0x2Cu;  // 001BC693 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 001BC697 push eax
    Push(c, c.edi);  // 001BC698 push edi
    CallAt(c, 0x0011DB20, 0x001BC69E);  // 001BC699 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BC69E add esp, 0x04
    if (c.eax == 0) {  // 001BC6A3 jnz 0x001BC6AA
        c.eax = 0x922E94u;  // 001BC6A5 mov eax, 0x922E94
    }
    Push(c, 0x8969D6D6u);  // 001BC6AA push 0x8969D6D6
    c.ecx = c.eax;  // 001BC6AF mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001BC6B6);  // 001BC6B1 call 0x0045CD50
    c.ecx = c.eax;  // 001BC6B6 mov ecx, eax
    CallAt(c, 0x00015B50, 0x001BC6BD);  // 001BC6B8 call 0x00015B50
    c.ecx = c.esp + 0x18u;  // 001BC6BD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 001BC6C1 push ecx
    c.ecx = c.esp + 0x30u;  // 001BC6C2 lea ecx, [esp+0x30]
    CallAt(c, 0x0011B2D0, 0x001BC6CB);  // 001BC6C6 call 0x0011B2D0
    Push(c, 0x832084u);  // 001BC6CB push 0x832084
    Push(c, c.eax);  // 001BC6D0 push eax
    W32(c.esp + 0x2Cu, 0x5u);  // 001BC6D1 mov dword ptr [esp+0x2C], 0x05
    CallAt(c, 0x0011D7C0, 0x001BC6DE);  // 001BC6D9 call 0x0011D7C0
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 001BC6DE or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 001BC6E1 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 001BC6E4 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001BC6E8 mov bl, al
    W32(c.esp + 0x24u, c.ebp);  // 001BC6EA mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x001BC6F3);  // 001BC6EE call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001BC736;  // 001BC6F5 jz 0x001BC736
    Push(c, 0x10u);  // 001BC6F7 push 0x10
    CallAt(c, R32(0x922928u), 0x001BC6FF);  // 001BC6F9 call [0x00922928]
    c.esi = R32(c.esp + 0x30u);  // 001BC6FF mov esi, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 001BC703 add esp, 0x04
    if (c.eax != 0) {  // 001BC708 jz 0x001BC71F
        W32(c.eax, 0x7F4A28u);  // 001BC70A mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x1B3360u);  // 001BC710 mov dword ptr [eax+0x04], 0x1B3360
        W32(c.eax + 0x8u, c.esi);  // 001BC717 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 001BC71A mov [eax+0x0C], edi
        goto loc_001BC721;  // 001BC71D jmp 0x001BC721
    }
    c.eax = 0u;  // 001BC71F xor eax, eax
loc_001BC721:
    Push(c, 0x0u);  // 001BC721 push 0x00
    Push(c, c.eax);  // 001BC723 push eax
    Push(c, c.esi);  // 001BC724 push esi
    Push(c, 0x0u);  // 001BC725 push 0x00
    Push(c, 0x0u);  // 001BC727 push 0x00
    Push(c, 0x0u);  // 001BC729 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001BC731);  // 001BC72B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001BC731 add esp, 0x18
    goto loc_001BC73A;  // 001BC734 jmp 0x001BC73A
loc_001BC736:
    c.esi = R32(c.esp + 0x2Cu);  // 001BC736 mov esi, [esp+0x2C]
loc_001BC73A:
    c.edx = c.esp + 0x18u;  // 001BC73A lea edx, [esp+0x18]
    Push(c, c.edx);  // 001BC73E push edx
    c.ecx = c.esp + 0x30u;  // 001BC73F lea ecx, [esp+0x30]
    CallAt(c, 0x0011B2D0, 0x001BC748);  // 001BC743 call 0x0011B2D0
    Push(c, 0x83208Cu);  // 001BC748 push 0x83208C
    Push(c, c.eax);  // 001BC74D push eax
    W32(c.esp + 0x2Cu, 0x6u);  // 001BC74E mov dword ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011D7C0, 0x001BC75B);  // 001BC756 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001BC75B add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 001BC75E lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001BC762 mov bl, al
    W32(c.esp + 0x24u, c.ebp);  // 001BC764 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x001BC76D);  // 001BC768 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001BC7AA;  // 001BC76F jz 0x001BC7AA
    Push(c, 0x10u);  // 001BC771 push 0x10
    CallAt(c, R32(0x922928u), 0x001BC779);  // 001BC773 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001BC779 add esp, 0x04
    if (c.eax != 0) {  // 001BC77E jz 0x001BC795
        W32(c.eax, 0x7F4A28u);  // 001BC780 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x1B3450u);  // 001BC786 mov dword ptr [eax+0x04], 0x1B3450
        W32(c.eax + 0x8u, c.esi);  // 001BC78D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 001BC790 mov [eax+0x0C], edi
        goto loc_001BC797;  // 001BC793 jmp 0x001BC797
    }
    c.eax = 0u;  // 001BC795 xor eax, eax
loc_001BC797:
    Push(c, 0x0u);  // 001BC797 push 0x00
    Push(c, c.eax);  // 001BC799 push eax
    Push(c, c.esi);  // 001BC79A push esi
    Push(c, 0x0u);  // 001BC79B push 0x00
    Push(c, 0x0u);  // 001BC79D push 0x00
    Push(c, 0x0u);  // 001BC79F push 0x00
    CallAt(c, R32(0x92216Cu), 0x001BC7A7);  // 001BC7A1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001BC7A7 add esp, 0x18
loc_001BC7AA:
    c.ecx = R32(c.esp + 0x1Cu);  // 001BC7AA mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 001BC7AE pop edi
    c.esi = Pop(c);  // 001BC7AF pop esi
    c.ebp = Pop(c);  // 001BC7B0 pop ebp
    W32(c.fs_base, c.ecx);  // 001BC7B1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001BC7B8 pop ebx
    c.esp = c.esp + 0x18u;  // 001BC7B9 add esp, 0x18
    return Ret(c);  // 001BC7BC ret
}

// BroScr_TurnToEnemy (001B84A0): script thread, again and again: a prone actor turned to its enemy: anims of a small turn blended by the angle, past 45 degrees a whole turn anim; one that is not prone faces by default; then waits for the notify or time
void BroScr_TurnToEnemy(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001B84A0 push 0xFFFFFFFF
    Push(c, 0x370F82u);  // 001B84A2 push 0x370F82
    c.eax = R32(c.fs_base);  // 001B84A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001B84AD push eax
    W32(c.fs_base, c.esp);  // 001B84AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 001B84B5 sub esp, 0x34
    Push(c, c.ebx);  // 001B84B8 push ebx
    Push(c, c.esi);  // 001B84B9 push esi
    c.esi = R32(c.esp + 0x4Cu);  // 001B84BA mov esi, [esp+0x4C]
    Push(c, c.edi);  // 001B84BE push edi
    Push(c, 0x7B4E7F7u);  // 001B84BF push 0x7B4E7F7
    Push(c, c.esi);  // 001B84C4 push esi
    CallAt(c, R32(0x922188u), 0x001B84CB);  // 001B84C5 call [0x00922188]
    Push(c, 0x6730AE8u);  // 001B84CB push 0x6730AE8
    Push(c, c.esi);  // 001B84D0 push esi
    CallAt(c, R32(0x922188u), 0x001B84D7);  // 001B84D1 call [0x00922188]
    c.eax = R32(c.esp + 0x68u);  // 001B84D7 mov eax, [esp+0x68]
    Push(c, c.eax);  // 001B84DB push eax
    Push(c, c.esi);  // 001B84DC push esi
    CallAt(c, R32(0x922188u), 0x001B84E3);  // 001B84DD call [0x00922188]
    c.esp = c.esp + 0x18u;  // 001B84E3 add esp, 0x18
    c.eax = 0xA6F66BFDu;  // 001B84E6 mov eax, 0xA6F66BFD
    Push(c, c.eax);  // 001B84EB push eax
    Push(c, c.ecx);  // 001B84EC push ecx
    c.eax = c.esp;  // 001B84ED mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 001B84EF mov [esp+0x58], esp
    W32(c.eax, c.esi);  // 001B84F3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x001B84FA);  // 001B84F5 call 0x0011E570
    Push(c, c.esi);  // 001B84FA push esi
    CallAt(c, 0x0011DB20, 0x001B8500);  // 001B84FB call 0x0011DB20
    c.edi = c.eax;  // 001B8500 mov edi, eax
    c.esp = c.esp + 0xCu;  // 001B8502 add esp, 0x0C
    if (c.edi == 0) {  // 001B8507 jnz 0x001B850E
        c.edi = 0x922E94u;  // 001B8509 mov edi, 0x922E94
    }
    Push(c, 0xB66101F1u);  // 001B850E push 0xB66101F1
    c.ecx = c.edi;  // 001B8513 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B851A);  // 001B8515 call 0x0011DB70
    if (c.eax == 0) {  // 001B851C jnz 0x001B8530
        c.eax = R32(0x922EC0u);  // 001B851E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B8523 push eax
        Push(c, 0xB66101F1u);  // 001B8524 push 0xB66101F1
        c.ecx = c.edi;  // 001B8529 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B8530);  // 001B852B call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x54u);  // 001B8530 mov ecx, [esp+0x54]
    ua = c.ecx;
    W32(c.eax, 0x0u);  // 001B8536 mov dword ptr [eax], 0x00
    if (ua != 0) {  // 001B853C jz 0x001B8565
        c.edx = c.esp + 0x50u;  // 001B853E lea edx, [esp+0x50]
        Push(c, c.edx);  // 001B8542 push edx
        Push(c, c.ecx);  // 001B8543 push ecx
        c.eax = c.esp;  // 001B8544 mov eax, esp
        W32(c.esp + 0x60u, c.esp);  // 001B8546 mov [esp+0x60], esp
        Push(c, c.ecx);  // 001B854A push ecx
        Push(c, 0x0u);  // 001B854B push 0x00
        Push(c, 0x0u);  // 001B854D push 0x00
        Push(c, 0x0u);  // 001B854F push 0x00
        Push(c, 0x0u);  // 001B8551 push 0x00
        W32(c.esp + 0x6Cu, 0xFD17B5C8u);  // 001B8553 mov dword ptr [esp+0x6C], 0xFD17B5C8
        W32(c.eax, c.esi);  // 001B855B mov [eax], esi
        CallAt(c, 0x004B08E0, 0x001B8562);  // 001B855D call 0x004B08E0
        c.esp = c.esp + 0x1Cu;  // 001B8562 add esp, 0x1C
    }
    LoadSS(c, 0, R32(0x7C6490u));  // 001B8565 movss xmm0, dword ptr [0x007C6490]
    c.edi = 0x7FA61CEAu;  // 001B856D mov edi, 0x7FA61CEA
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001B8572 movss [esp+0x20], xmm0
loc_001B8578:
    Push(c, c.esi);  // 001B8578 push esi
    CallAt(c, R32(0x922DC0u), 0x001B857F);  // 001B8579 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001B857F add esp, 0x04
    if (c.eax != 0x738B1A5u) {  // 001B8587 jz 0x001B85C8
        Push(c, 0x83ADDCu);  // 001B8589 push 0x83ADDC
        c.ecx = c.esp + 0x5Cu;  // 001B858E lea ecx, [esp+0x5C]
        CallAt(c, 0x0011EB50, 0x001B8597);  // 001B8592 call 0x0011EB50
        Push(c, 0x0u);  // 001B8597 push 0x00
        Push(c, 0x0u);  // 001B8599 push 0x00
        c.eax = c.esp + 0x60u;  // 001B859B lea eax, [esp+0x60]
        Push(c, c.eax);  // 001B859F push eax
        Push(c, c.esi);  // 001B85A0 push esi
        W32(c.esp + 0x58u, 0x0u);  // 001B85A1 mov dword ptr [esp+0x58], 0x00
        CallAt(c, R32(0x922740u), 0x001B85AF);  // 001B85A9 call [0x00922740]
        c.esp = c.esp + 0x10u;  // 001B85AF add esp, 0x10
        c.ecx = c.esp + 0x58u;  // 001B85B2 lea ecx, [esp+0x58]
        W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 001B85B6 mov dword ptr [esp+0x48], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x001B85C3);  // 001B85BE call 0x0011D640
        goto loc_001B8A81;  // 001B85C3 jmp 0x001B8A81
    }
    Push(c, 0x83ADECu);  // 001B85C8 push 0x83ADEC
    c.ecx = c.esp + 0x10u;  // 001B85CD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x001B85D6);  // 001B85D1 call 0x0011EB50
    Push(c, 0x0u);  // 001B85D6 push 0x00
    Push(c, 0x0u);  // 001B85D8 push 0x00
    c.ecx = c.esp + 0x14u;  // 001B85DA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 001B85DE push ecx
    Push(c, c.esi);  // 001B85DF push esi
    W32(c.esp + 0x58u, 0x1u);  // 001B85E0 mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x922740u), 0x001B85EE);  // 001B85E8 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001B85EE add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 001B85F1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 001B85F5 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001B8602);  // 001B85FD call 0x0011D640
    Push(c, c.ecx);  // 001B8602 push ecx
    c.eax = c.esp;  // 001B8603 mov eax, esp
    c.edx = c.esp + 0x14u;  // 001B8605 lea edx, [esp+0x14]
    W32(c.esp + 0x18u, c.esp);  // 001B8609 mov [esp+0x18], esp
    Push(c, c.edx);  // 001B860D push edx
    W32(c.eax, c.esi);  // 001B860E mov [eax], esi
    CallAt(c, 0x001A18C0, 0x001B8615);  // 001B8610 call 0x001A18C0
    c.eax = c.esp + 0x3Cu;  // 001B8615 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 001B8619 push esi
    Push(c, c.eax);  // 001B861A push eax
    CallAt(c, R32(0x922BA0u), 0x001B8621);  // 001B861B call [0x00922BA0]
    c.ecx = R32(c.eax);  // 001B8621 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001B8623 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001B8626 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.eax);  // 001B8629 mov [esp+0x40], eax
    W32(c.esp + 0x3Cu, c.edx);  // 001B862D mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 001B8631 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 001B8637 subss xmm0, [esp+0x20]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001B863D cvttss2si eax, xmm0
    c.eax = c.eax + 0x168u;  // 001B8641 add eax, 0x168
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001B8646 cdq
    W32(c.esp + 0x38u, c.ecx);  // 001B8647 mov [esp+0x38], ecx
    c.ecx = 0x168u;  // 001B864B mov ecx, 0x168
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1B8650, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1B8650, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1B8650, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001B8650 idiv ecx
    c.eax = 0u;  // 001B8652 xor eax, eax
    c.esp = c.esp + 0x10u;  // 001B8654 add esp, 0x10
    c.ebx = c.edx;  // 001B8657 mov ebx, edx
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(0xB4u)) ? 1u : 0u);  // 001B865F setnle al
    if (c.eax != 0) {  // 001B8664 jz 0x001B8668
        c.ebx = c.ebx - c.ecx;  // 001B8666 sub ebx, ecx
    }
    c.eax = 0u;  // 001B8668 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 001B866C setnle al
    Push(c, c.esi);  // 001B866F push esi
    if (c.eax == 0) goto loc_001B8872;  // 001B8672 jz 0x001B8872
    CallAt(c, 0x0011DB20, 0x001B867D);  // 001B8678 call 0x0011DB20
    c.edi = c.eax;  // 001B867D mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B867F add esp, 0x04
    if (c.edi == 0) {  // 001B8684 jnz 0x001B868B
        c.edi = 0x922E94u;  // 001B8686 mov edi, 0x922E94
    }
    Push(c, 0xB66101F1u);  // 001B868B push 0xB66101F1
    c.ecx = c.edi;  // 001B8690 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B8697);  // 001B8692 call 0x0011DB70
    if (c.eax == 0) {  // 001B8699 jnz 0x001B86AD
        c.eax = R32(0x922EC0u);  // 001B869B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B86A0 push eax
        Push(c, 0xB66101F1u);  // 001B86A1 push 0xB66101F1
        c.ecx = c.edi;  // 001B86A6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B86AD);  // 001B86A8 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_001B8797;  // 001B86B0 jz 0x001B8797
    LoadSS(c, 2, R32(0x83EB94u));  // 001B86B6 movss xmm2, dword ptr [0x0083EB94]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 001B86BE cvtsi2ss xmm0, ebx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x826430u));  // 001B86C2 mulss xmm0, [0x00826430]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001B86CA movss [esp+0x50], xmm0
    c.ecx = R32(c.esp + 0x50u);  // 001B86D0 mov ecx, [esp+0x50]
    W32(c.esp + 0x14u, c.ecx);  // 001B86D4 mov [esp+0x14], ecx
    if (c.xmm[2].f[0] > F(c.esp + 0x14u)) {  // 001B86DD jbe 0x001B86E6
        c.eax = 0x1u;  // 001B86DF mov eax, 0x01
        goto loc_001B86E8;  // 001B86E4 jmp 0x001B86E8
    }
    c.eax = 0u;  // 001B86E6 xor eax, eax
loc_001B86E8:
    c.xmm[1] = X86Xmm{};  // 001B86E8 xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B86EB cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001B86F2 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001B8725;  // 001B86F6 jp 0x001B8725
    LoadSS(c, 2, R32(0x83ED08u));  // 001B86F8 movss xmm2, dword ptr [0x0083ED08]
    W32(c.esp + 0x14u, c.ecx);  // 001B8700 mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 001B8704 movss xmm0, dword ptr [esp+0x14]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 001B870D jbe 0x001B8716
        c.eax = 0x1u;  // 001B870F mov eax, 0x01
        goto loc_001B8718;  // 001B8714 jmp 0x001B8718
    }
    c.eax = 0u;  // 001B8716 xor eax, eax
loc_001B8718:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B8718 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001B871F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001B872B;  // 001B8723 jnp 0x001B872B
loc_001B8725:
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 001B8725 movss [esp+0x50], xmm2
loc_001B872B:
    x87_push(c, double(F(0x83EB20u)));  // 001B872B fld [0x0083EB20]
    c.eax = R32(0x8CF1E0u);  // 001B8731 mov eax, [0x008CF1E0]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001B8736 fsub [esp+0x50]
    Push(c, 0x0u);  // 001B873A push 0x00
    Push(c, 0x3F800000u);  // 001B873C push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B8741 push 0x3DCCCCCD
    FstpF(c, c.esp + 0x20u);  // 001B8746 fstp [esp+0x20]
    c.edx = R32(c.esp + 0x20u);  // 001B874A mov edx, [esp+0x20]
    Push(c, c.edx);  // 001B874E push edx
    Push(c, c.eax);  // 001B874F push eax
    Push(c, c.esi);  // 001B8750 push esi
    CallAt(c, R32(0x9225D8u), 0x001B8757);  // 001B8751 call [0x009225D8]
    c.ecx = R32(c.esp + 0x68u);  // 001B8757 mov ecx, [esp+0x68]
    c.edx = R32(0x8CF174u);  // 001B875B mov edx, [0x008CF174]
    Push(c, 0x0u);  // 001B8761 push 0x00
    Push(c, 0x3F800000u);  // 001B8763 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B8768 push 0x3DCCCCCD
    Push(c, c.ecx);  // 001B876D push ecx
    Push(c, c.edx);  // 001B876E push edx
    Push(c, c.esi);  // 001B876F push esi
    CallAt(c, R32(0x9225DCu), 0x001B8776);  // 001B8770 call [0x009225DC]
    c.eax = R32(0x8CF120u);  // 001B8776 mov eax, [0x008CF120]
    Push(c, 0x0u);  // 001B877B push 0x00
    Push(c, 0x3F800000u);  // 001B877D push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B8782 push 0x3DCCCCCD
    Push(c, 0x3C23D70Au);  // 001B8787 push 0x3C23D70A
    Push(c, c.eax);  // 001B878C push eax
    Push(c, c.esi);  // 001B878D push esi
    CallAt(c, R32(0x9225DCu), 0x001B8794);  // 001B878E call [0x009225DC]
    c.esp = c.esp + 0x48u;  // 001B8794 add esp, 0x48
loc_001B8797:
    c.eax = 0u;  // 001B8797 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(0x2Du)) ? 1u : 0u);  // 001B879C setnle al
    if (c.eax == 0) goto loc_001B8A7C;  // 001B87A1 jz 0x001B8A7C
    Push(c, 0xFD17B5C8u);  // 001B87A7 push 0xFD17B5C8
    Push(c, c.esi);  // 001B87AC push esi
    CallAt(c, R32(0x9221A4u), 0x001B87B3);  // 001B87AD call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001B87B3 add esp, 0x08
    c.eax = 0x7151174u;  // 001B87B6 mov eax, 0x7151174
    Push(c, c.eax);  // 001B87BB push eax
    Push(c, c.ecx);  // 001B87BC push ecx
    c.eax = c.esp;  // 001B87BD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001B87BF mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 001B87C3 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x001B87CA);  // 001B87C5 call 0x001AD3F0
    c.ecx = R32(0x8CF1F8u);  // 001B87CA mov ecx, [0x008CF1F8]
    Push(c, 0x1u);  // 001B87D0 push 0x01
    Push(c, 0x3F800000u);  // 001B87D2 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B87D7 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001B87DC push 0x3F800000
    Push(c, c.ecx);  // 001B87E1 push ecx
    Push(c, 0x59C142F9u);  // 001B87E2 push 0x59C142F9
    Push(c, c.esi);  // 001B87E7 push esi
    CallAt(c, R32(0x9225E0u), 0x001B87EE);  // 001B87E8 call [0x009225E0]
    c.esp = c.esp + 0x20u;  // 001B87EE add esp, 0x20
    c.ecx = c.esp;  // 001B87F1 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 001B87F3 mov [esp+0x18], esp
    Push(c, 0x922E90u);  // 001B87F7 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001B8801);  // 001B87FC call 0x0011D5E0
    Push(c, 0x0u);  // 001B8801 push 0x00
    c.eax = 0x59C142F9u;  // 001B8803 mov eax, 0x59C142F9
    Push(c, c.eax);  // 001B8808 push eax
    Push(c, c.ecx);  // 001B8809 push ecx
    c.eax = c.esp;  // 001B880A mov eax, esp
    c.edx = c.esp + 0x28u;  // 001B880C lea edx, [esp+0x28]
    W32(c.esp + 0x24u, c.esp);  // 001B8810 mov [esp+0x24], esp
    Push(c, c.edx);  // 001B8814 push edx
    W32(c.eax, c.esi);  // 001B8815 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001B881C);  // 001B8817 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001B881C add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 001B881F lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x001B8828);  // 001B8823 call 0x0011D640
    c.eax = R32(0x8CF1C8u);  // 001B8828 mov eax, [0x008CF1C8]
    c.ecx = R32(0x8CF1D4u);  // 001B882D mov ecx, [0x008CF1D4]
    Push(c, 0x3F800000u);  // 001B8833 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B8838 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001B883D push 0x3F800000
    Push(c, c.eax);  // 001B8842 push eax
    Push(c, c.ecx);  // 001B8843 push ecx
    Push(c, c.esi);  // 001B8844 push esi
    CallAt(c, R32(0x9226BCu), 0x001B884B);  // 001B8845 call [0x009226BC]
    c.eax = R32(c.esp + 0x6Cu);  // 001B884B mov eax, [esp+0x6C]
    c.esp = c.esp + 0x18u;  // 001B884F add esp, 0x18
    if (c.eax == 0) goto loc_001B8A7C;  // 001B8854 jz 0x001B8A7C
    c.edx = c.esp + 0x14u;  // 001B885A lea edx, [esp+0x14]
    Push(c, c.edx);  // 001B885E push edx
    Push(c, c.ecx);  // 001B885F push ecx
    c.eax = c.esp;  // 001B8860 mov eax, esp
    W32(c.eax, c.esi);  // 001B8862 mov [eax], esi
    c.eax = R32(c.esp + 0x5Cu);  // 001B8864 mov eax, [esp+0x5C]
    W32(c.esp + 0x2Cu, c.esp);  // 001B8868 mov [esp+0x2C], esp
    Push(c, c.eax);  // 001B886C push eax
    goto loc_001B8A64;  // 001B886D jmp 0x001B8A64
loc_001B8872:
    CallAt(c, 0x0011DB20, 0x001B8877);  // 001B8872 call 0x0011DB20
    c.edi = c.eax;  // 001B8877 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B8879 add esp, 0x04
    if (c.edi == 0) {  // 001B887E jnz 0x001B8885
        c.edi = 0x922E94u;  // 001B8880 mov edi, 0x922E94
    }
    Push(c, 0xB66101F1u);  // 001B8885 push 0xB66101F1
    c.ecx = c.edi;  // 001B888A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B8891);  // 001B888C call 0x0011DB70
    if (c.eax == 0) {  // 001B8893 jnz 0x001B88A7
        c.eax = R32(0x922EC0u);  // 001B8895 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B889A push eax
        Push(c, 0xB66101F1u);  // 001B889B push 0xB66101F1
        c.ecx = c.edi;  // 001B88A0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B88A7);  // 001B88A2 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_001B8993;  // 001B88AA jz 0x001B8993
    LoadSS(c, 2, R32(0x83EB94u));  // 001B88B0 movss xmm2, dword ptr [0x0083EB94]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 001B88B8 cvtsi2ss xmm0, ebx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x82642Cu));  // 001B88BC mulss xmm0, [0x0082642C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001B88C4 movss [esp+0x50], xmm0
    c.ecx = R32(c.esp + 0x50u);  // 001B88CA mov ecx, [esp+0x50]
    W32(c.esp + 0x14u, c.ecx);  // 001B88CE mov [esp+0x14], ecx
    if (c.xmm[2].f[0] > F(c.esp + 0x14u)) {  // 001B88D7 jbe 0x001B88E0
        c.eax = 0x1u;  // 001B88D9 mov eax, 0x01
        goto loc_001B88E2;  // 001B88DE jmp 0x001B88E2
    }
    c.eax = 0u;  // 001B88E0 xor eax, eax
loc_001B88E2:
    c.xmm[1] = X86Xmm{};  // 001B88E2 xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B88E5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001B88EC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001B891F;  // 001B88F0 jp 0x001B891F
    LoadSS(c, 2, R32(0x83ED08u));  // 001B88F2 movss xmm2, dword ptr [0x0083ED08]
    W32(c.esp + 0x14u, c.ecx);  // 001B88FA mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 001B88FE movss xmm0, dword ptr [esp+0x14]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 001B8907 jbe 0x001B8910
        c.eax = 0x1u;  // 001B8909 mov eax, 0x01
        goto loc_001B8912;  // 001B890E jmp 0x001B8912
    }
    c.eax = 0u;  // 001B8910 xor eax, eax
loc_001B8912:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B8912 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001B8919 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001B8925;  // 001B891D jnp 0x001B8925
loc_001B891F:
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 001B891F movss [esp+0x50], xmm2
loc_001B8925:
    x87_push(c, double(F(0x83EB20u)));  // 001B8925 fld [0x0083EB20]
    c.edx = R32(0x8CF1E0u);  // 001B892B mov edx, [0x008CF1E0]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001B8931 fsub [esp+0x50]
    Push(c, 0x0u);  // 001B8935 push 0x00
    Push(c, 0x3F800000u);  // 001B8937 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B893C push 0x3DCCCCCD
    FstpF(c, c.esp + 0x20u);  // 001B8941 fstp [esp+0x20]
    c.ecx = R32(c.esp + 0x20u);  // 001B8945 mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 001B8949 push ecx
    Push(c, c.edx);  // 001B894A push edx
    Push(c, c.esi);  // 001B894B push esi
    CallAt(c, R32(0x9225D8u), 0x001B8952);  // 001B894C call [0x009225D8]
    c.eax = R32(c.esp + 0x68u);  // 001B8952 mov eax, [esp+0x68]
    c.ecx = R32(0x8CF120u);  // 001B8956 mov ecx, [0x008CF120]
    Push(c, 0x0u);  // 001B895C push 0x00
    Push(c, 0x3F800000u);  // 001B895E push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B8963 push 0x3DCCCCCD
    Push(c, c.eax);  // 001B8968 push eax
    Push(c, c.ecx);  // 001B8969 push ecx
    Push(c, c.esi);  // 001B896A push esi
    CallAt(c, R32(0x9225DCu), 0x001B8971);  // 001B896B call [0x009225DC]
    c.edx = R32(0x8CF174u);  // 001B8971 mov edx, [0x008CF174]
    Push(c, 0x0u);  // 001B8977 push 0x00
    Push(c, 0x3F800000u);  // 001B8979 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B897E push 0x3DCCCCCD
    Push(c, 0x3C23D70Au);  // 001B8983 push 0x3C23D70A
    Push(c, c.edx);  // 001B8988 push edx
    Push(c, c.esi);  // 001B8989 push esi
    CallAt(c, R32(0x9225DCu), 0x001B8990);  // 001B898A call [0x009225DC]
    c.esp = c.esp + 0x48u;  // 001B8990 add esp, 0x48
loc_001B8993:
    c.eax = 0u;  // 001B8993 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0xFFFFFFD3u)) ? 1u : 0u);  // 001B8998 setl al
    if (c.eax == 0) goto loc_001B8A7C;  // 001B899D jz 0x001B8A7C
    Push(c, 0xFD17B5C8u);  // 001B89A3 push 0xFD17B5C8
    Push(c, c.esi);  // 001B89A8 push esi
    CallAt(c, R32(0x9221A4u), 0x001B89AF);  // 001B89A9 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001B89AF add esp, 0x08
    c.eax = 0x7151174u;  // 001B89B2 mov eax, 0x7151174
    Push(c, c.eax);  // 001B89B7 push eax
    Push(c, c.ecx);  // 001B89B8 push ecx
    c.eax = c.esp;  // 001B89B9 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001B89BB mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001B89BF mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x001B89C6);  // 001B89C1 call 0x001AD3F0
    c.eax = R32(0x8CF1ECu);  // 001B89C6 mov eax, [0x008CF1EC]
    Push(c, 0x1u);  // 001B89CB push 0x01
    Push(c, 0x3F800000u);  // 001B89CD push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B89D2 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001B89D7 push 0x3F800000
    Push(c, c.eax);  // 001B89DC push eax
    Push(c, 0x59C142F9u);  // 001B89DD push 0x59C142F9
    Push(c, c.esi);  // 001B89E2 push esi
    CallAt(c, R32(0x9225E0u), 0x001B89E9);  // 001B89E3 call [0x009225E0]
    c.esp = c.esp + 0x20u;  // 001B89E9 add esp, 0x20
    c.ecx = c.esp;  // 001B89EC mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001B89EE mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001B89F2 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001B89FC);  // 001B89F7 call 0x0011D5E0
    Push(c, 0x0u);  // 001B89FC push 0x00
    c.eax = 0x59C142F9u;  // 001B89FE mov eax, 0x59C142F9
    Push(c, c.eax);  // 001B8A03 push eax
    Push(c, c.ecx);  // 001B8A04 push ecx
    c.eax = c.esp;  // 001B8A05 mov eax, esp
    c.ecx = c.esp + 0x2Cu;  // 001B8A07 lea ecx, [esp+0x2C]
    W32(c.esp + 0x34u, c.esp);  // 001B8A0B mov [esp+0x34], esp
    Push(c, c.ecx);  // 001B8A0F push ecx
    W32(c.eax, c.esi);  // 001B8A10 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001B8A17);  // 001B8A12 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001B8A17 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 001B8A1A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x001B8A23);  // 001B8A1E call 0x0011D640
    c.edx = R32(0x8CF1C8u);  // 001B8A23 mov edx, [0x008CF1C8]
    c.eax = R32(0x8CF1D4u);  // 001B8A29 mov eax, [0x008CF1D4]
    Push(c, 0x3F800000u);  // 001B8A2E push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B8A33 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001B8A38 push 0x3F800000
    Push(c, c.edx);  // 001B8A3D push edx
    Push(c, c.eax);  // 001B8A3E push eax
    Push(c, c.esi);  // 001B8A3F push esi
    CallAt(c, R32(0x9226BCu), 0x001B8A46);  // 001B8A40 call [0x009226BC]
    c.eax = R32(c.esp + 0x6Cu);  // 001B8A46 mov eax, [esp+0x6C]
    c.esp = c.esp + 0x18u;  // 001B8A4A add esp, 0x18
    if (c.eax == 0) goto loc_001B8A7C;  // 001B8A4F jz 0x001B8A7C
    c.edx = R32(c.esp + 0x54u);  // 001B8A51 mov edx, [esp+0x54]
    c.ecx = c.esp + 0x14u;  // 001B8A55 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 001B8A59 push ecx
    Push(c, c.ecx);  // 001B8A5A push ecx
    c.eax = c.esp;  // 001B8A5B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001B8A5D mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001B8A61 mov [eax], esi
    Push(c, c.edx);  // 001B8A63 push edx
loc_001B8A64:
    Push(c, 0x0u);  // 001B8A64 push 0x00
    Push(c, 0x0u);  // 001B8A66 push 0x00
    Push(c, 0x0u);  // 001B8A68 push 0x00
    Push(c, 0x0u);  // 001B8A6A push 0x00
    W32(c.esp + 0x30u, 0xFD17B5C8u);  // 001B8A6C mov dword ptr [esp+0x30], 0xFD17B5C8
    CallAt(c, 0x004B08E0, 0x001B8A79);  // 001B8A74 call 0x004B08E0
    c.esp = c.esp + 0x1Cu;  // 001B8A79 add esp, 0x1C
loc_001B8A7C:
    c.edi = 0x7FA61CEAu;  // 001B8A7C mov edi, 0x7FA61CEA
loc_001B8A81:
    Push(c, 0x18u);  // 001B8A81 push 0x18
    CallAt(c, R32(0x922928u), 0x001B8A89);  // 001B8A83 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001B8A89 add esp, 0x04
    if (c.eax != 0) {  // 001B8A8E jz 0x001B8AAF
        W32(c.eax, 0x7FFB3Cu);  // 001B8A90 mov dword ptr [eax], 0x7FFB3C
        W32(c.eax + 0x4u, 0x183810u);  // 001B8A96 mov dword ptr [eax+0x04], 0x183810
        W32(c.eax + 0x8u, c.esi);  // 001B8A9D mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xEFD4EE43u);  // 001B8AA0 mov dword ptr [eax+0x0C], 0xEFD4EE43
        W32(c.eax + 0x10u, c.edi);  // 001B8AA7 mov [eax+0x10], edi
        W32(c.eax + 0x14u, c.edi);  // 001B8AAA mov [eax+0x14], edi
        goto loc_001B8AB1;  // 001B8AAD jmp 0x001B8AB1
    }
    c.eax = 0u;  // 001B8AAF xor eax, eax
loc_001B8AB1:
    Push(c, 0x0u);  // 001B8AB1 push 0x00
    Push(c, c.eax);  // 001B8AB3 push eax
    Push(c, c.esi);  // 001B8AB4 push esi
    Push(c, 0x0u);  // 001B8AB5 push 0x00
    Push(c, 0x0u);  // 001B8AB7 push 0x00
    Push(c, 0x0u);  // 001B8AB9 push 0x00
    CallAt(c, R32(0x922168u), 0x001B8AC1);  // 001B8ABB call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001B8AC1 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x001B8ACA);  // 001B8AC4 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001B8ACC jz 0x001B8AD8
        Push(c, 0x0u);  // 001B8ACE push 0x00
        CallAt(c, 0x0011E540, 0x001B8AD5);  // 001B8AD0 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001B8AD5 add esp, 0x04
    }
    Push(c, 0x18u);  // 001B8AD8 push 0x18
    CallAt(c, R32(0x922928u), 0x001B8AE0);  // 001B8ADA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001B8AE0 add esp, 0x04
    if (c.eax != 0) {  // 001B8AE5 jz 0x001B8B06
        c.ecx = R32(c.esp + 0x20u);  // 001B8AE7 mov ecx, [esp+0x20]
        W32(c.eax, 0x825C2Cu);  // 001B8AEB mov dword ptr [eax], 0x825C2C
        W32(c.eax + 0x4u, 0x183860u);  // 001B8AF1 mov dword ptr [eax+0x04], 0x183860
        W32(c.eax + 0x8u, c.esi);  // 001B8AF8 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 001B8AFB mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edi);  // 001B8AFE mov [eax+0x10], edi
        W32(c.eax + 0x14u, c.edi);  // 001B8B01 mov [eax+0x14], edi
        goto loc_001B8B08;  // 001B8B04 jmp 0x001B8B08
    }
    c.eax = 0u;  // 001B8B06 xor eax, eax
loc_001B8B08:
    Push(c, 0x0u);  // 001B8B08 push 0x00
    Push(c, c.eax);  // 001B8B0A push eax
    Push(c, c.esi);  // 001B8B0B push esi
    Push(c, 0x0u);  // 001B8B0C push 0x00
    Push(c, 0x0u);  // 001B8B0E push 0x00
    Push(c, 0x0u);  // 001B8B10 push 0x00
    CallAt(c, R32(0x922168u), 0x001B8B18);  // 001B8B12 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001B8B18 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x001B8B21);  // 001B8B1B call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001B8B23 jz 0x001B8B2F
        Push(c, 0x0u);  // 001B8B25 push 0x00
        CallAt(c, 0x0011E540, 0x001B8B2C);  // 001B8B27 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001B8B2C add esp, 0x04
    }
    c.eax = 0x7FA61CEAu;  // 001B8B2F mov eax, 0x7FA61CEA
    Push(c, c.eax);  // 001B8B34 push eax
    Push(c, c.ecx);  // 001B8B35 push ecx
    c.eax = c.esp;  // 001B8B36 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001B8B38 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001B8B3C mov [eax], esi
    CallAt(c, 0x0011E570, 0x001B8B43);  // 001B8B3E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001B8B43 add esp, 0x08
    goto loc_001B8578;  // 001B8B46 jmp 0x001B8578
}

// Bro_cover_crouch__cover_crouch (001D6A10): the crouch cover script: waits for a shot at the enemy, aims and shoots over the cover, or stays down, reloads, throws a grenade and shifts when suppressed
void Bro_cover_crouch__cover_crouch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001D6A10 push 0xFFFFFFFF
    Push(c, 0x371A43u);  // 001D6A12 push 0x371A43
    c.eax = R32(c.fs_base);  // 001D6A17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001D6A1D push eax
    W32(c.fs_base, c.esp);  // 001D6A1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 001D6A25 sub esp, 0x50
    Push(c, c.ebx);  // 001D6A28 push ebx
    Push(c, c.ebp);  // 001D6A29 push ebp
    Push(c, c.esi);  // 001D6A2A push esi
    c.eax = 0u;  // 001D6A2B xor eax, eax
    Push(c, c.edi);  // 001D6A2D push edi
    W32(c.esp + 0x18u, c.eax);  // 001D6A2E mov [esp+0x18], eax
    c.esi = R32(c.esp + 0x70u);  // 001D6A32 mov esi, [esp+0x70]
    Push(c, 0x7B4E7F7u);  // 001D6A36 push 0x7B4E7F7
    Push(c, c.esi);  // 001D6A3B push esi
    W32(c.esp + 0x70u, c.eax);  // 001D6A3C mov [esp+0x70], eax
    CallAt(c, R32(0x922188u), 0x001D6A46);  // 001D6A40 call [0x00922188]
    c.xmm[0] = X86Xmm{};  // 001D6A46 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 001D6A49 add esp, 0x04
    c.eax = c.esp;  // 001D6A4C mov eax, esp
    W32(c.eax, c.esi);  // 001D6A4E mov [eax], esi
    c.eax = c.esp + 0x58u;  // 001D6A50 lea eax, [esp+0x58]
    W32(c.esp + 0x44u, c.esp);  // 001D6A54 mov [esp+0x44], esp
    Push(c, c.eax);  // 001D6A58 push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001D6A59 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 001D6A5F movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 001D6A65 movss [esp+0x58], xmm0
    CallAt(c, 0x0018E1B0, 0x001D6A70);  // 001D6A6B call 0x0018E1B0
    c.esp = c.esp + 0x8u;  // 001D6A70 add esp, 0x08
loc_001D6A73:
    Push(c, c.esi);  // 001D6A73 push esi
    CallAt(c, R32(0x92271Cu), 0x001D6A7A);  // 001D6A74 call [0x0092271C]
    c.esp = c.esp + 0x4u;  // 001D6A7A add esp, 0x04
    if (c.eax != 0) goto loc_001D6E88;  // 001D6A7F jnz 0x001D6E88
loc_001D6A85:
    Push(c, c.esi);  // 001D6A85 push esi
    CallAt(c, 0x0011DB20, 0x001D6A8B);  // 001D6A86 call 0x0011DB20
    c.edi = c.eax;  // 001D6A8B mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D6A8D add esp, 0x04
    if (c.edi == 0) {  // 001D6A92 jnz 0x001D6A99
        c.edi = 0x922E94u;  // 001D6A94 mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001D6A99 push 0xFEDDBEA
    c.ecx = c.edi;  // 001D6A9E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D6AA5);  // 001D6AA0 call 0x0011DB70
    if (c.eax == 0) {  // 001D6AA7 jnz 0x001D6ABB
        c.eax = R32(0x922EC0u);  // 001D6AA9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001D6AAE push eax
        Push(c, 0xFEDDBEAu);  // 001D6AAF push 0xFEDDBEA
        c.ecx = c.edi;  // 001D6AB4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D6ABB);  // 001D6AB6 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001D6ABB mov eax, [eax]
    c.ecx = 0u;  // 001D6ABD xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001D6AC1 setnle cl
    c.eax = c.ecx;  // 001D6AC4 mov eax, ecx
    if (c.eax == 0) goto loc_001D6E88;  // 001D6AC8 jz 0x001D6E88
    Push(c, c.esi);  // 001D6ACE push esi
    CallAt(c, 0x0011DB20, 0x001D6AD4);  // 001D6ACF call 0x0011DB20
    c.edi = c.eax;  // 001D6AD4 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D6AD6 add esp, 0x04
    if (c.edi == 0) {  // 001D6ADB jnz 0x001D6AE2
        c.edi = 0x922E94u;  // 001D6ADD mov edi, 0x922E94
    }
    Push(c, 0xC786FA48u);  // 001D6AE2 push 0xC786FA48
    c.ecx = c.edi;  // 001D6AE7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D6AEE);  // 001D6AE9 call 0x0011DB70
    if (c.eax == 0) {  // 001D6AF0 jnz 0x001D6B04
        c.eax = R32(0x922EC0u);  // 001D6AF2 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001D6AF7 push eax
        Push(c, 0xC786FA48u);  // 001D6AF8 push 0xC786FA48
        c.ecx = c.edi;  // 001D6AFD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D6B04);  // 001D6AFF call 0x0011EA10
    }
    if (R32(c.eax) != 0x0u) goto loc_001D6E88;  // 001D6B07 jnz 0x001D6E88
    Push(c, 0x83ADC0u);  // 001D6B0D push 0x83ADC0
    c.ecx = c.esp + 0x20u;  // 001D6B12 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x001D6B1B);  // 001D6B16 call 0x0011EB50
    Push(c, 0x0u);  // 001D6B1B push 0x00
    Push(c, 0x0u);  // 001D6B1D push 0x00
    c.edx = c.esp + 0x24u;  // 001D6B1F lea edx, [esp+0x24]
    Push(c, c.edx);  // 001D6B23 push edx
    Push(c, c.esi);  // 001D6B24 push esi
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 001D6B25 mov byte ptr [esp+0x78], 0x01
    CallAt(c, R32(0x922740u), 0x001D6B30);  // 001D6B2A call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D6B30 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 001D6B33 lea ecx, [esp+0x1C]
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 001D6B37 mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x001D6B41);  // 001D6B3C call 0x0011D640
    Push(c, 0x826A5Cu);  // 001D6B41 push 0x826A5C
    c.ecx = c.esp + 0x28u;  // 001D6B46 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x001D6B4F);  // 001D6B4A call 0x0011EB50
    Push(c, c.esi);  // 001D6B4F push esi
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 001D6B50 mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011DB20, 0x001D6B5A);  // 001D6B55 call 0x0011DB20
    c.edi = c.eax;  // 001D6B5A mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D6B5C add esp, 0x04
    if (c.edi == 0) {  // 001D6B61 jnz 0x001D6B68
        c.edi = 0x922E94u;  // 001D6B63 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D6B68 push 0xCCEE5C1
    c.ecx = c.edi;  // 001D6B6D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D6B74);  // 001D6B6F call 0x0011DB70
    if (c.eax == 0) {  // 001D6B76 jnz 0x001D6B8A
        c.eax = R32(0x922EB4u);  // 001D6B78 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D6B7D push eax
        Push(c, 0xCCEE5C1u);  // 001D6B7E push 0xCCEE5C1
        c.ecx = c.edi;  // 001D6B83 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D6B8A);  // 001D6B85 call 0x0011EA10
    }
    c.ecx = c.esp + 0x24u;  // 001D6B8A lea ecx, [esp+0x24]
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 001D6B8E mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x001D6B98);  // 001D6B93 call 0x0011D640
    c.eax = c.esp + 0x28u;  // 001D6B98 lea eax, [esp+0x28]
    Push(c, c.eax);  // 001D6B9C push eax
    c.ecx = c.esp + 0x74u;  // 001D6B9D lea ecx, [esp+0x74]
    CallAt(c, 0x0011B2D0, 0x001D6BA6);  // 001D6BA1 call 0x0011B2D0
    Push(c, 0x83208Cu);  // 001D6BA6 push 0x83208C
    Push(c, c.eax);  // 001D6BAB push eax
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 001D6BAC mov byte ptr [esp+0x70], 0x03
    CallAt(c, 0x0011D7C0, 0x001D6BB6);  // 001D6BB1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001D6BB6 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 001D6BB9 lea ecx, [esp+0x28]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001D6BBD mov bl, al
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 001D6BBF mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x001D6BC9);  // 001D6BC4 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = R32(0x922EA4u);  // 001D6BCB mov ecx, [0x00922EA4]
    W32(0x92379Cu, c.ecx);  // 001D6BD1 mov [0x0092379C], ecx
    if (ua != 0) {  // 001D6BD7 jz 0x001D6C78
        LoadSS(c, 0, R32(0x83EB24u));  // 001D6BDD movss xmm0, dword ptr [0x0083EB24]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001D6BE5 movss [esp+0x2C], xmm0
        c.eax = R32(c.esp + 0x2Cu);  // 001D6BEB mov eax, [esp+0x2C]
        LoadSS(c, 0, R32(0x922EACu));  // 001D6BEF movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x30u, c.eax);  // 001D6BF7 mov [esp+0x30], eax
        LoadSS(c, 1, R32(c.esp + 0x30u));  // 001D6BFB movss xmm1, dword ptr [esp+0x30]
        c.edx = c.eax;  // 001D6C01 mov edx, eax
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001D6C06 lahf
        ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
        W32(0x9230ECu, c.edx);  // 001D6C0A mov [0x009230EC], edx
        if (!EvenParity(ua & ub)) {  // 001D6C10 jp 0x001D6C28
            LoadSS(c, 1, R32(0x83EBF8u));  // 001D6C12 movss xmm1, dword ptr [0x0083EBF8]
            W32(0x9230ECu, c.xmm[1].u[0]);  // 001D6C1A movss [0x009230EC], xmm1
            c.edx = R32(0x9230ECu);  // 001D6C22 mov edx, [0x009230EC]
        }
        W32(c.esp + 0x30u, c.ecx);  // 001D6C28 mov [esp+0x30], ecx
        LoadSS(c, 1, R32(c.esp + 0x30u));  // 001D6C2C movss xmm1, dword ptr [esp+0x30]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001D6C35 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D6D19;  // 001D6C39 jp 0x001D6D19
        LoadSS(c, 0, R32(0x83EBA8u));  // 001D6C3F movss xmm0, dword ptr [0x0083EBA8]
        W32(0x92379Cu, c.xmm[0].u[0]);  // 001D6C47 movss [0x0092379C], xmm0
        c.ecx = R32(0x92379Cu);  // 001D6C4F mov ecx, [0x0092379C]
        W32(c.esp + 0x30u, c.edx);  // 001D6C55 mov [esp+0x30], edx
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 001D6C59 movss xmm0, dword ptr [esp+0x30]
        W32(c.esp + 0x34u, c.ecx);  // 001D6C5F mov [esp+0x34], ecx
        if (!(c.xmm[0].f[0] > F(c.esp + 0x34u))) goto loc_001D6D00;  // 001D6C68 jbe 0x001D6D00
        c.eax = 0x1u;  // 001D6C6E mov eax, 0x01
        goto loc_001D6D02;  // 001D6C73 jmp 0x001D6D02
    }
    LoadSS(c, 0, R32(0x83EBF8u));  // 001D6C78 movss xmm0, dword ptr [0x0083EBF8]
    LoadSS(c, 1, R32(0x922EACu));  // 001D6C80 movss xmm1, dword ptr [0x00922EAC]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001D6C88 movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 001D6C8E mov eax, [esp+0x38]
    W32(c.esp + 0x34u, c.eax);  // 001D6C92 mov [esp+0x34], eax
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 001D6C96 movss xmm2, dword ptr [esp+0x34]
    c.edx = c.eax;  // 001D6C9C mov edx, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 001D6CA1 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(0x9230ECu, c.edx);  // 001D6CA5 mov [0x009230EC], edx
    if (!EvenParity(ua & ub)) {  // 001D6CAB jp 0x001D6CBB
        W32(0x9230ECu, c.xmm[0].u[0]);  // 001D6CAD movss [0x009230EC], xmm0
        c.edx = R32(0x9230ECu);  // 001D6CB5 mov edx, [0x009230EC]
    }
    W32(c.esp + 0x34u, c.ecx);  // 001D6CBB mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 001D6CBF movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001D6CC8 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D6D19;  // 001D6CCC jp 0x001D6D19
    LoadSS(c, 0, R32(0x83EBA8u));  // 001D6CCE movss xmm0, dword ptr [0x0083EBA8]
    W32(0x92379Cu, c.xmm[0].u[0]);  // 001D6CD6 movss [0x0092379C], xmm0
    c.ecx = R32(0x92379Cu);  // 001D6CDE mov ecx, [0x0092379C]
    W32(c.esp + 0x34u, c.edx);  // 001D6CE4 mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 001D6CE8 movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x30u, c.ecx);  // 001D6CEE mov [esp+0x30], ecx
    if (!(c.xmm[0].f[0] > F(c.esp + 0x30u))) goto loc_001D6D00;  // 001D6CF7 jbe 0x001D6D00
    c.eax = 0x1u;  // 001D6CF9 mov eax, 0x01
    goto loc_001D6D02;  // 001D6CFE jmp 0x001D6D02
loc_001D6D00:
    c.eax = 0u;  // 001D6D00 xor eax, eax
loc_001D6D02:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001D6D02 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001D6D0D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D6D19;  // 001D6D11 jnp 0x001D6D19
    W32(0x92379Cu, c.edx);  // 001D6D13 mov [0x0092379C], edx
loc_001D6D19:
    Push(c, c.ecx);  // 001D6D19 push ecx
    c.eax = c.esp;  // 001D6D1A mov eax, esp
    W32(c.eax, c.esi);  // 001D6D1C mov [eax], esi
    CallAt(c, 0x001C5C60, 0x001D6D23);  // 001D6D1E call 0x001C5C60
    c.edx = R32(0x92379Cu);  // 001D6D23 mov edx, [0x0092379C]
    c.eax = R32(0x9230ECu);  // 001D6D29 mov eax, [0x009230EC]
    c.esp = c.esp + 0x4u;  // 001D6D2E add esp, 0x04
    Push(c, c.edx);  // 001D6D31 push edx
    Push(c, c.eax);  // 001D6D32 push eax
    Push(c, c.ecx);  // 001D6D33 push ecx
    c.eax = c.esp;  // 001D6D34 mov eax, esp
    W32(c.eax, c.esi);  // 001D6D36 mov [eax], esi
    CallAt(c, 0x001C5F20, 0x001D6D3D);  // 001D6D38 call 0x001C5F20
    c.ecx = R32(0x8CD7DCu);  // 001D6D3D mov ecx, [0x008CD7DC]
    c.edx = R32(0x8CE4D8u);  // 001D6D43 mov edx, [0x008CE4D8]
    c.esp = c.esp + 0xCu;  // 001D6D49 add esp, 0x0C
    Push(c, 0x0u);  // 001D6D4C push 0x00
    Push(c, 0x3F800000u);  // 001D6D4E push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 001D6D53 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 001D6D58 push 0x3F800000
    Push(c, c.ecx);  // 001D6D5D push ecx
    Push(c, c.edx);  // 001D6D5E push edx
    Push(c, c.esi);  // 001D6D5F push esi
    CallAt(c, R32(0x9225C8u), 0x001D6D66);  // 001D6D60 call [0x009225C8]
    c.eax = R32(0x8CE4D8u);  // 001D6D66 mov eax, [0x008CE4D8]
    c.esp = c.esp + 0x18u;  // 001D6D6B add esp, 0x18
    c.ecx = c.esp;  // 001D6D6E mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 001D6D70 mov [esp+0x38], esp
    Push(c, 0x826A38u);  // 001D6D74 push 0x826A38
    c.edi = c.eax;  // 001D6D79 mov edi, eax
    c.ebp = c.eax;  // 001D6D7B mov ebp, eax
    c.ebx = c.eax;  // 001D6D7D mov ebx, eax
    CallAt(c, 0x0011EB50, 0x001D6D84);  // 001D6D7F call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 001D6D84 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ecx);  // 001D6D8C push ecx
    c.eax = c.esp;  // 001D6D8D mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001D6D8F movss [eax], xmm0
    W32(c.esp + 0x3Cu, c.esp);  // 001D6D93 mov [esp+0x3C], esp
    c.esp = c.esp - 0xCu;  // 001D6D97 sub esp, 0x0C
    c.eax = c.esp;  // 001D6D9A mov eax, esp
    W32(c.eax, c.edi);  // 001D6D9C mov [eax], edi
    W32(c.eax + 0x4u, c.ebp);  // 001D6D9E mov [eax+0x04], ebp
    Push(c, c.ecx);  // 001D6DA1 push ecx
    W32(c.eax + 0x8u, c.ebx);  // 001D6DA2 mov [eax+0x08], ebx
    c.eax = c.esp;  // 001D6DA5 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001D6DA7 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 001D6DAB mov [eax], esi
    CallAt(c, 0x001C6EA0, 0x001D6DB2);  // 001D6DAD call 0x001C6EA0
    c.ecx = R32(0x922EBCu);  // 001D6DB2 mov ecx, [0x00922EBC]
    c.esp = c.esp + 0x18u;  // 001D6DB8 add esp, 0x18
    Push(c, c.ecx);  // 001D6DBB push ecx
    Push(c, c.ecx);  // 001D6DBC push ecx
    c.eax = c.esp;  // 001D6DBD mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 001D6DBF lea edx, [esp+0x4C]
    W32(c.esp + 0x3Cu, c.esp);  // 001D6DC3 mov [esp+0x3C], esp
    Push(c, c.edx);  // 001D6DC7 push edx
    W32(c.eax, c.esi);  // 001D6DC8 mov [eax], esi
    CallAt(c, 0x001C4360, 0x001D6DCF);  // 001D6DCA call 0x001C4360
    c.ecx = R32(c.eax);  // 001D6DCF mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 001D6DD1 add esp, 0x0C
    if (c.ecx != 0) {  // 001D6DD6 jz 0x001D6E76
        Push(c, 0x8269F0u);  // 001D6DDC push 0x8269F0
        c.ecx = c.esp + 0x40u;  // 001D6DE1 lea ecx, [esp+0x40]
        CallAt(c, 0x0011EB50, 0x001D6DEA);  // 001D6DE5 call 0x0011EB50
        Push(c, c.esi);  // 001D6DEA push esi
        W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 001D6DEB mov byte ptr [esp+0x6C], 0x04
        CallAt(c, 0x0011DB20, 0x001D6DF5);  // 001D6DF0 call 0x0011DB20
        c.edi = c.eax;  // 001D6DF5 mov edi, eax
        c.esp = c.esp + 0x4u;  // 001D6DF7 add esp, 0x04
        if (c.edi == 0) {  // 001D6DFC jnz 0x001D6E03
            c.edi = 0x922E94u;  // 001D6DFE mov edi, 0x922E94
        }
        Push(c, 0x764918AEu);  // 001D6E03 push 0x764918AE
        c.ecx = c.edi;  // 001D6E08 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001D6E0F);  // 001D6E0A call 0x0011DB70
        if (c.eax == 0) {  // 001D6E11 jnz 0x001D6E25
            c.eax = R32(0x922EB4u);  // 001D6E13 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 001D6E18 push eax
            Push(c, 0x764918AEu);  // 001D6E19 push 0x764918AE
            c.ecx = c.edi;  // 001D6E1E mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001D6E25);  // 001D6E20 call 0x0011EA10
        }
        c.ecx = c.esp + 0x3Cu;  // 001D6E25 lea ecx, [esp+0x3C]
        W8(c.esp + 0x68u, uint8_t(0x0u));  // 001D6E29 mov byte ptr [esp+0x68], 0x00
        CallAt(c, 0x0011D640, 0x001D6E33);  // 001D6E2E call 0x0011D640
        Push(c, c.ecx);  // 001D6E33 push ecx
        c.ecx = R32(0x922E84u);  // 001D6E34 mov ecx, [0x00922E84]
        W32(c.esp + 0x38u, c.esp);  // 001D6E3A mov [esp+0x38], esp
        c.eax = c.esp;  // 001D6E3E mov eax, esp
        Push(c, c.ecx);  // 001D6E40 push ecx
        W32(c.eax, c.ecx);  // 001D6E41 mov [eax], ecx
        c.ecx = c.esp;  // 001D6E43 mov ecx, esp
        W32(c.esp + 0x3Cu, c.esp);  // 001D6E45 mov [esp+0x3C], esp
        Push(c, 0x922E90u);  // 001D6E49 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D6E53);  // 001D6E4E call 0x0011D5E0
        Push(c, c.ecx);  // 001D6E53 push ecx
        c.eax = c.esp;  // 001D6E54 mov eax, esp
        W32(c.esp + 0x40u, c.esp);  // 001D6E56 mov [esp+0x40], esp
        Push(c, c.ecx);  // 001D6E5A push ecx
        W32(c.eax, 0x0u);  // 001D6E5B mov dword ptr [eax], 0x00
        c.eax = c.esp;  // 001D6E61 mov eax, esp
        c.edx = c.esp + 0x40u;  // 001D6E63 lea edx, [esp+0x40]
        W32(c.esp + 0x44u, c.esp);  // 001D6E67 mov [esp+0x44], esp
        Push(c, c.edx);  // 001D6E6B push edx
        W32(c.eax, c.esi);  // 001D6E6C mov [eax], esi
        CallAt(c, 0x001D4A40, 0x001D6E73);  // 001D6E6E call 0x001D4A40
        c.esp = c.esp + 0x14u;  // 001D6E73 add esp, 0x14
    }
    Push(c, c.esi);  // 001D6E76 push esi
    CallAt(c, R32(0x92271Cu), 0x001D6E7D);  // 001D6E77 call [0x0092271C]
    c.esp = c.esp + 0x4u;  // 001D6E7D add esp, 0x04
    if (c.eax == 0) goto loc_001D6A85;  // 001D6E82 jz 0x001D6A85
loc_001D6E88:
    c.eax = c.esp + 0x40u;  // 001D6E88 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001D6E8C push eax
    c.ecx = c.esp + 0x74u;  // 001D6E8D lea ecx, [esp+0x74]
    CallAt(c, 0x0011B2D0, 0x001D6E96);  // 001D6E91 call 0x0011B2D0
    c.ebp = R32(c.esp + 0x18u);  // 001D6E96 mov ebp, [esp+0x18]
    Push(c, 0x832084u);  // 001D6E9A push 0x832084
    c.ebp = c.ebp | 0x1u;  // 001D6E9F or ebp, 0x01
    Push(c, c.eax);  // 001D6EA2 push eax
    W8(c.esp + 0x70u, uint8_t(0x5u));  // 001D6EA3 mov byte ptr [esp+0x70], 0x05
    W32(c.esp + 0x20u, c.ebp);  // 001D6EA8 mov [esp+0x20], ebp
    CallAt(c, 0x0011D7C0, 0x001D6EB1);  // 001D6EAC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001D6EB1 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001D6EE4;  // 001D6EB6 jnz 0x001D6EE4
    Push(c, c.esi);  // 001D6EB8 push esi
    CallAt(c, R32(0x92271Cu), 0x001D6EBF);  // 001D6EB9 call [0x0092271C]
    c.esp = c.esp + 0x4u;  // 001D6EBF add esp, 0x04
    if (c.eax != 0) goto loc_001D6EE4;  // 001D6EC4 jnz 0x001D6EE4
    Push(c, 0x3F800000u);  // 001D6EC6 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x001D6ED1);  // 001D6ECB call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 001D6ED1 fld [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 001D6ED7 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001D6EDA fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001D6EDC fstp st0
    if (da > db) goto loc_001D6EE4;  // 001D6EDE jnbe 0x001D6EE4
    SetLow8(c.ebx, 0u);  // 001D6EE0 xor bl, bl
    goto loc_001D6EE6;  // 001D6EE2 jmp 0x001D6EE6
loc_001D6EE4:
    SetLow8(c.ebx, 0x1u);  // 001D6EE4 mov bl, 0x01
loc_001D6EE6:
    ua = uint32_t(R8(c.esp + 0x18u)); ub = 0x1u;
    W32(c.esp + 0x68u, 0x0u);  // 001D6EEB mov dword ptr [esp+0x68], 0x00
    if ((ua & ub) != 0) {  // 001D6EF3 jz 0x001D6F09
        c.eax = R32(c.esp + 0x18u);  // 001D6EF5 mov eax, [esp+0x18]
        c.eax = c.eax & 0xFFFFFFFEu;  // 001D6EF9 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x40u;  // 001D6EFC lea ecx, [esp+0x40]
        W32(c.esp + 0x18u, c.eax);  // 001D6F00 mov [esp+0x18], eax
        CallAt(c, 0x0011D640, 0x001D6F09);  // 001D6F04 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_001D706E;  // 001D6F0B jz 0x001D706E
    Push(c, c.ecx);  // 001D6F11 push ecx
    c.ecx = c.esp;  // 001D6F12 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 001D6F14 mov [esp+0x38], esp
    Push(c, 0x8269D4u);  // 001D6F18 push 0x8269D4
    CallAt(c, 0x0011EB50, 0x001D6F22);  // 001D6F1D call 0x0011EB50
    Push(c, c.ecx);  // 001D6F22 push ecx
    c.eax = c.esp;  // 001D6F23 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001D6F25 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001D6F29 mov [eax], esi
    CallAt(c, 0x001C0F30, 0x001D6F30);  // 001D6F2B call 0x001C0F30
    Push(c, 0x0u);  // 001D6F30 push 0x00
    Push(c, 0x0u);  // 001D6F32 push 0x00
    c.ecx = c.esp + 0x64u;  // 001D6F34 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 001D6F38 push ecx
    Push(c, c.esi);  // 001D6F39 push esi
    CallAt(c, R32(0x9226F8u), 0x001D6F40);  // 001D6F3A call [0x009226F8]
    c.eax = R32(0x922EA8u);  // 001D6F40 mov eax, [0x00922EA8]
    c.ebp = R32(c.esp + 0x60u);  // 001D6F45 mov ebp, [esp+0x60]
    c.edi = R32(c.esp + 0x64u);  // 001D6F49 mov edi, [esp+0x64]
    c.ebx = R32(c.esp + 0x68u);  // 001D6F4D mov ebx, [esp+0x68]
    c.esp = c.esp + 0xCu;  // 001D6F51 add esp, 0x0C
    c.edx = c.esp;  // 001D6F54 mov edx, esp
    Push(c, c.eax);  // 001D6F56 push eax
    Push(c, c.ecx);  // 001D6F57 push ecx
    W32(c.edx, c.ebp);  // 001D6F58 mov [edx], ebp
    c.eax = c.esp;  // 001D6F5A mov eax, esp
    c.ecx = c.esp + 0x44u;  // 001D6F5C lea ecx, [esp+0x44]
    W32(c.edx + 0x4u, c.edi);  // 001D6F60 mov [edx+0x04], edi
    W32(c.esp + 0x48u, c.esp);  // 001D6F63 mov [esp+0x48], esp
    Push(c, c.ecx);  // 001D6F67 push ecx
    W32(c.edx + 0x8u, c.ebx);  // 001D6F68 mov [edx+0x08], ebx
    W32(c.eax, c.esi);  // 001D6F6B mov [eax], esi
    CallAt(c, 0x001C9FC0, 0x001D6F72);  // 001D6F6D call 0x001C9FC0
    c.edx = R32(0x922EA8u);  // 001D6F72 mov edx, [0x00922EA8]
    LoadSS(c, 0, R32(0x83ECA0u));  // 001D6F78 movss xmm0, dword ptr [0x0083ECA0]
    c.esp = c.esp + 0x18u;  // 001D6F80 add esp, 0x18
    Push(c, c.edx);  // 001D6F83 push edx
    Push(c, c.ecx);  // 001D6F84 push ecx
    c.eax = c.esp;  // 001D6F85 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001D6F87 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 001D6F8B push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001D6F8C movss [eax], xmm0
    c.eax = c.esp;  // 001D6F90 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001D6F92 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001D6F96 mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001D6F9D);  // 001D6F98 call 0x001C99F0
    c.esp = c.esp + 0x8u;  // 001D6F9D add esp, 0x08
    c.eax = c.esp;  // 001D6FA0 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001D6FA2 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 001D6FA6 mov [eax], esi
    CallAt(c, 0x001C98D0, 0x001D6FAD);  // 001D6FA8 call 0x001C98D0
    Push(c, c.esi);  // 001D6FAD push esi
    CallAt(c, R32(0x92271Cu), 0x001D6FB4);  // 001D6FAE call [0x0092271C]
    c.esp = c.esp + 0x8u;  // 001D6FB4 add esp, 0x08
    if (c.eax == 0) goto loc_001D7024;  // 001D6FB9 jz 0x001D7024
    goto loc_001D6FC0;  // 001D6FBB jmp 0x001D6FC0
loc_001D6FC0:
    Push(c, c.ecx);  // 001D6FC0 push ecx
    c.ecx = c.esp;  // 001D6FC1 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 001D6FC3 mov [esp+0x38], esp
    Push(c, 0x8269A8u);  // 001D6FC7 push 0x8269A8
    CallAt(c, 0x0011EB50, 0x001D6FD1);  // 001D6FCC call 0x0011EB50
    Push(c, c.ecx);  // 001D6FD1 push ecx
    c.eax = c.esp;  // 001D6FD2 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001D6FD4 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001D6FD8 mov [eax], esi
    CallAt(c, 0x001D5F70, 0x001D6FDF);  // 001D6FDA call 0x001D5F70
    c.esp = c.esp + 0x4u;  // 001D6FDF add esp, 0x04
    c.eax = c.esp;  // 001D6FE2 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001D6FE4 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 001D6FE8 mov [eax], esi
    CallAt(c, 0x001C0C10, 0x001D6FEF);  // 001D6FEA call 0x001C0C10
    c.ecx = R32(0x922EA8u);  // 001D6FEF mov ecx, [0x00922EA8]
    c.esp = c.esp - 0x8u;  // 001D6FF5 sub esp, 0x08
    c.eax = c.esp;  // 001D6FF8 mov eax, esp
    W32(c.eax, c.ebp);  // 001D6FFA mov [eax], ebp
    Push(c, c.ecx);  // 001D6FFC push ecx
    W32(c.eax + 0x4u, c.edi);  // 001D6FFD mov [eax+0x04], edi
    Push(c, c.ecx);  // 001D7000 push ecx
    W32(c.eax + 0x8u, c.ebx);  // 001D7001 mov [eax+0x08], ebx
    c.eax = c.esp;  // 001D7004 mov eax, esp
    c.edx = c.esp + 0x44u;  // 001D7006 lea edx, [esp+0x44]
    W32(c.esp + 0x48u, c.esp);  // 001D700A mov [esp+0x48], esp
    Push(c, c.edx);  // 001D700E push edx
    W32(c.eax, c.esi);  // 001D700F mov [eax], esi
    CallAt(c, 0x001C9FC0, 0x001D7016);  // 001D7011 call 0x001C9FC0
    Push(c, c.esi);  // 001D7016 push esi
    CallAt(c, R32(0x92271Cu), 0x001D701D);  // 001D7017 call [0x0092271C]
    c.esp = c.esp + 0x1Cu;  // 001D701D add esp, 0x1C
    if (c.eax != 0) goto loc_001D6FC0;  // 001D7022 jnz 0x001D6FC0
loc_001D7024:
    Push(c, 0x83ADC0u);  // 001D7024 push 0x83ADC0
    c.ecx = c.esp + 0x24u;  // 001D7029 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001D7032);  // 001D702D call 0x0011EB50
    Push(c, 0x0u);  // 001D7032 push 0x00
    Push(c, 0x0u);  // 001D7034 push 0x00
    c.eax = c.esp + 0x28u;  // 001D7036 lea eax, [esp+0x28]
    Push(c, c.eax);  // 001D703A push eax
    Push(c, c.esi);  // 001D703B push esi
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 001D703C mov byte ptr [esp+0x78], 0x06
    CallAt(c, R32(0x922740u), 0x001D7047);  // 001D7041 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D7047 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 001D704A lea ecx, [esp+0x20]
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 001D704E mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x001D7058);  // 001D7053 call 0x0011D640
    Push(c, c.ecx);  // 001D7058 push ecx
    c.eax = c.esp;  // 001D7059 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001D705B mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 001D705F mov [eax], esi
    CallAt(c, 0x001C1230, 0x001D7066);  // 001D7061 call 0x001C1230
    c.esp = c.esp + 0x4u;  // 001D7066 add esp, 0x04
    goto loc_001D6A73;  // 001D7069 jmp 0x001D6A73
loc_001D706E:
    c.edx = R32(c.esp + 0x48u);  // 001D706E mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 001D7072 mov eax, [esp+0x4C]
    c.esp = c.esp - 0xCu;  // 001D7076 sub esp, 0x0C
    c.ecx = c.esp;  // 001D7079 mov ecx, esp
    W32(c.ecx, c.edx);  // 001D707B mov [ecx], edx
    c.edx = R32(c.esp + 0x5Cu);  // 001D707D mov edx, [esp+0x5C]
    W32(c.ecx + 0x4u, c.eax);  // 001D7081 mov [ecx+0x04], eax
    c.eax = R32(0x922EA8u);  // 001D7084 mov eax, [0x00922EA8]
    Push(c, c.eax);  // 001D7089 push eax
    Push(c, c.ecx);  // 001D708A push ecx
    W32(c.ecx + 0x8u, c.edx);  // 001D708B mov [ecx+0x08], edx
    c.eax = c.esp;  // 001D708E mov eax, esp
    c.ecx = c.esp + 0x44u;  // 001D7090 lea ecx, [esp+0x44]
    W32(c.esp + 0x48u, c.esp);  // 001D7094 mov [esp+0x48], esp
    Push(c, c.ecx);  // 001D7098 push ecx
    W32(c.eax, c.esi);  // 001D7099 mov [eax], esi
    CallAt(c, 0x001C9FC0, 0x001D70A0);  // 001D709B call 0x001C9FC0
    c.edx = R32(0x922EA8u);  // 001D70A0 mov edx, [0x00922EA8]
    LoadSS(c, 0, R32(0x83ECA0u));  // 001D70A6 movss xmm0, dword ptr [0x0083ECA0]
    c.esp = c.esp + 0x18u;  // 001D70AE add esp, 0x18
    Push(c, c.edx);  // 001D70B1 push edx
    Push(c, c.ecx);  // 001D70B2 push ecx
    c.eax = c.esp;  // 001D70B3 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001D70B5 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 001D70B9 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001D70BA movss [eax], xmm0
    c.eax = c.esp;  // 001D70BE mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001D70C0 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001D70C4 mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001D70CB);  // 001D70C6 call 0x001C99F0
    c.esp = c.esp + 0x8u;  // 001D70CB add esp, 0x08
    c.eax = c.esp;  // 001D70CE mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001D70D0 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 001D70D4 mov [eax], esi
    CallAt(c, 0x001C98D0, 0x001D70DB);  // 001D70D6 call 0x001C98D0
    c.esp = c.esp + 0x4u;  // 001D70DB add esp, 0x04
    goto loc_001D6A73;  // 001D70DE jmp 0x001D6A73
}

// BroScr_TurnToEnemy_2 (001B99C0): script thread, again and again: a second form of BroScr_TurnToEnemy for the prone actor: the angle to the enemy brought to -180..180, a blend for small ones, a turn anim past 45 degrees
void BroScr_TurnToEnemy_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 001B99C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001B99C6 push 0xFFFFFFFF
    Push(c, 0x370FE4u);  // 001B99C8 push 0x370FE4
    Push(c, c.eax);  // 001B99CD push eax
    W32(c.fs_base, c.esp);  // 001B99CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 001B99D5 sub esp, 0x38
    Push(c, c.ebx);  // 001B99D8 push ebx
    Push(c, c.esi);  // 001B99D9 push esi
    c.esi = R32(c.esp + 0x50u);  // 001B99DA mov esi, [esp+0x50]
    Push(c, c.edi);  // 001B99DE push edi
    Push(c, 0x7B4E7F7u);  // 001B99DF push 0x7B4E7F7
    Push(c, c.esi);  // 001B99E4 push esi
    CallAt(c, R32(0x922188u), 0x001B99EB);  // 001B99E5 call [0x00922188]
    Push(c, 0x6730AE8u);  // 001B99EB push 0x6730AE8
    Push(c, c.esi);  // 001B99F0 push esi
    CallAt(c, R32(0x922188u), 0x001B99F7);  // 001B99F1 call [0x00922188]
    c.eax = R32(c.esp + 0x6Cu);  // 001B99F7 mov eax, [esp+0x6C]
    Push(c, c.eax);  // 001B99FB push eax
    Push(c, c.esi);  // 001B99FC push esi
    CallAt(c, R32(0x922188u), 0x001B9A03);  // 001B99FD call [0x00922188]
    Push(c, c.esi);  // 001B9A03 push esi
    CallAt(c, 0x0011DB20, 0x001B9A09);  // 001B9A04 call 0x0011DB20
    c.edi = c.eax;  // 001B9A09 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 001B9A0B add esp, 0x1C
    if (c.edi == 0) {  // 001B9A10 jnz 0x001B9A17
        c.edi = 0x922E94u;  // 001B9A12 mov edi, 0x922E94
    }
    Push(c, 0xB66101F1u);  // 001B9A17 push 0xB66101F1
    c.ecx = c.edi;  // 001B9A1C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B9A23);  // 001B9A1E call 0x0011DB70
    if (c.eax == 0) {  // 001B9A25 jnz 0x001B9A39
        c.eax = R32(0x922EC0u);  // 001B9A27 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B9A2C push eax
        Push(c, 0xB66101F1u);  // 001B9A2D push 0xB66101F1
        c.ecx = c.edi;  // 001B9A32 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B9A39);  // 001B9A34 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x58u);  // 001B9A39 mov ecx, [esp+0x58]
    ua = c.ecx;
    W32(c.eax, 0x0u);  // 001B9A3F mov dword ptr [eax], 0x00
    if (ua != 0) {  // 001B9A45 jz 0x001B9A6E
        c.edx = c.esp + 0x54u;  // 001B9A47 lea edx, [esp+0x54]
        Push(c, c.edx);  // 001B9A4B push edx
        Push(c, c.ecx);  // 001B9A4C push ecx
        c.eax = c.esp;  // 001B9A4D mov eax, esp
        W32(c.esp + 0x64u, c.esp);  // 001B9A4F mov [esp+0x64], esp
        Push(c, c.ecx);  // 001B9A53 push ecx
        Push(c, 0x0u);  // 001B9A54 push 0x00
        Push(c, 0x0u);  // 001B9A56 push 0x00
        Push(c, 0x0u);  // 001B9A58 push 0x00
        Push(c, 0x0u);  // 001B9A5A push 0x00
        W32(c.esp + 0x70u, 0x1C417C3Eu);  // 001B9A5C mov dword ptr [esp+0x70], 0x1C417C3E
        W32(c.eax, c.esi);  // 001B9A64 mov [eax], esi
        CallAt(c, 0x004B08E0, 0x001B9A6B);  // 001B9A66 call 0x004B08E0
        c.esp = c.esp + 0x1Cu;  // 001B9A6B add esp, 0x1C
    }
    LoadSS(c, 0, R32(0x7C6490u));  // 001B9A6E movss xmm0, dword ptr [0x007C6490]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001B9A76 movss [esp+0x28], xmm0
    c.edi = 0xF3E6FBCBu;  // 001B9A7C mov edi, 0xF3E6FBCB
loc_001B9A81:
    Push(c, c.esi);  // 001B9A81 push esi
    CallAt(c, R32(0x922DC0u), 0x001B9A88);  // 001B9A82 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001B9A88 add esp, 0x04
    if (c.eax != 0x738B1A5u) {  // 001B9A90 jz 0x001B9AD1
        Push(c, 0x83ADDCu);  // 001B9A92 push 0x83ADDC
        c.ecx = c.esp + 0x10u;  // 001B9A97 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x001B9AA0);  // 001B9A9B call 0x0011EB50
        Push(c, 0x0u);  // 001B9AA0 push 0x00
        Push(c, 0x0u);  // 001B9AA2 push 0x00
        c.eax = c.esp + 0x14u;  // 001B9AA4 lea eax, [esp+0x14]
        Push(c, c.eax);  // 001B9AA8 push eax
        Push(c, c.esi);  // 001B9AA9 push esi
        W32(c.esp + 0x5Cu, 0x0u);  // 001B9AAA mov dword ptr [esp+0x5C], 0x00
        CallAt(c, R32(0x922740u), 0x001B9AB8);  // 001B9AB2 call [0x00922740]
        c.esp = c.esp + 0x10u;  // 001B9AB8 add esp, 0x10
        c.ecx = c.esp + 0xCu;  // 001B9ABB lea ecx, [esp+0x0C]
        W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 001B9ABF mov dword ptr [esp+0x4C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x001B9ACC);  // 001B9AC7 call 0x0011D640
        goto loc_001BA004;  // 001B9ACC jmp 0x001BA004
    }
    Push(c, 0x83ADECu);  // 001B9AD1 push 0x83ADEC
    c.ecx = c.esp + 0x14u;  // 001B9AD6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001B9ADF);  // 001B9ADA call 0x0011EB50
    Push(c, 0x0u);  // 001B9ADF push 0x00
    Push(c, 0x0u);  // 001B9AE1 push 0x00
    c.ecx = c.esp + 0x18u;  // 001B9AE3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 001B9AE7 push ecx
    Push(c, c.esi);  // 001B9AE8 push esi
    W32(c.esp + 0x5Cu, 0x1u);  // 001B9AE9 mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x922740u), 0x001B9AF7);  // 001B9AF1 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001B9AF7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001B9AFA lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 001B9AFE mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001B9B0B);  // 001B9B06 call 0x0011D640
    Push(c, c.ecx);  // 001B9B0B push ecx
    c.eax = c.esp;  // 001B9B0C mov eax, esp
    c.edx = c.esp + 0x18u;  // 001B9B0E lea edx, [esp+0x18]
    W32(c.esp + 0x60u, c.esp);  // 001B9B12 mov [esp+0x60], esp
    Push(c, c.edx);  // 001B9B16 push edx
    W32(c.eax, c.esi);  // 001B9B17 mov [eax], esi
    CallAt(c, 0x001A18C0, 0x001B9B1E);  // 001B9B19 call 0x001A18C0
    c.eax = c.esp + 0x40u;  // 001B9B1E lea eax, [esp+0x40]
    Push(c, c.esi);  // 001B9B22 push esi
    Push(c, c.eax);  // 001B9B23 push eax
    CallAt(c, R32(0x922BA0u), 0x001B9B2A);  // 001B9B24 call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 001B9B2A mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 001B9B2D mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 001B9B2F mov eax, [eax+0x08]
    LoadSS(c, 1, R32(0x83EBCCu));  // 001B9B32 movss xmm1, dword ptr [0x0083EBCC]
    W32(c.esp + 0x40u, c.edx);  // 001B9B3A mov [esp+0x40], edx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 001B9B3E movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 001B9B44 subss xmm0, [esp+0x24]
    W32(c.esp + 0x44u, c.eax);  // 001B9B4A mov [esp+0x44], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001B9B4E addss xmm0, xmm1
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001B9B52 cvttss2si eax, xmm0
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001B9B56 cdq
    W32(c.esp + 0x3Cu, c.ecx);  // 001B9B57 mov [esp+0x3C], ecx
    c.ecx = 0x168u;  // 001B9B5B mov ecx, 0x168
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1B9B60, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1B9B60, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1B9B60, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001B9B60 idiv ecx
    c.esp = c.esp + 0x10u;  // 001B9B62 add esp, 0x10
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 001B9B65 cvtsi2ss xmm0, edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001B9B69 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 001B9B6F mov eax, [esp+0x18]
    W32(c.esp + 0x1Cu, c.eax);  // 001B9B73 mov [esp+0x1C], eax
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 001B9B77 movss xmm0, dword ptr [esp+0x1C]
    fa = c.xmm[0].f[0]; fb = F(0x83EB60u);
    c.ebx = c.eax;  // 001B9B84 mov ebx, eax
    W32(c.esp + 0x5Cu, c.ebx);  // 001B9B86 mov [esp+0x5C], ebx
    if (fa > fb) {  // 001B9B8A jbe 0x001B9B93
        c.eax = 0x1u;  // 001B9B8C mov eax, 0x01
        goto loc_001B9B95;  // 001B9B91 jmp 0x001B9B95
    }
    c.eax = 0u;  // 001B9B93 xor eax, eax
loc_001B9B95:
    c.xmm[2] = X86Xmm{};  // 001B9B95 xorps xmm2, xmm2
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B9B98 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 001B9B9F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001B9BA3 jnp 0x001B9BB9
        LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 001B9BA5 movss xmm0, dword ptr [esp+0x5C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 001B9BAB subss xmm0, xmm1
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 001B9BAF movss [esp+0x5C], xmm0
        c.ebx = R32(c.esp + 0x5Cu);  // 001B9BB5 mov ebx, [esp+0x5C]
    }
    W32(c.esp + 0x1Cu, c.ebx);  // 001B9BB9 mov [esp+0x1C], ebx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 001B9BBD movss xmm0, dword ptr [esp+0x1C]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 001B9BC6 jbe 0x001B9BCF
        c.eax = 0x1u;  // 001B9BC8 mov eax, 0x01
        goto loc_001B9BD1;  // 001B9BCD jmp 0x001B9BD1
    }
    c.eax = 0u;  // 001B9BCF xor eax, eax
loc_001B9BD1:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B9BD1 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 001B9BD8 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 001B9BDC push esi
    if (!EvenParity(ua & ub)) goto loc_001B9DE9;  // 001B9BDD jnp 0x001B9DE9
    CallAt(c, 0x0011DB20, 0x001B9BE8);  // 001B9BE3 call 0x0011DB20
    c.edi = c.eax;  // 001B9BE8 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B9BEA add esp, 0x04
    if (c.edi == 0) {  // 001B9BEF jnz 0x001B9BF6
        c.edi = 0x922E94u;  // 001B9BF1 mov edi, 0x922E94
    }
    Push(c, 0xB66101F1u);  // 001B9BF6 push 0xB66101F1
    c.ecx = c.edi;  // 001B9BFB mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B9C02);  // 001B9BFD call 0x0011DB70
    if (c.eax == 0) {  // 001B9C04 jnz 0x001B9C18
        c.eax = R32(0x922EC0u);  // 001B9C06 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B9C0B push eax
        Push(c, 0xB66101F1u);  // 001B9C0C push 0xB66101F1
        c.ecx = c.edi;  // 001B9C11 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B9C18);  // 001B9C13 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_001B9D04;  // 001B9C1B jz 0x001B9D04
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 001B9C21 movss xmm0, dword ptr [esp+0x5C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x826430u));  // 001B9C27 mulss xmm0, [0x00826430]
    LoadSS(c, 2, R32(0x83EB94u));  // 001B9C2F movss xmm2, dword ptr [0x0083EB94]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 001B9C37 movss [esp+0x54], xmm0
    c.ecx = R32(c.esp + 0x54u);  // 001B9C3D mov ecx, [esp+0x54]
    W32(c.esp + 0x5Cu, c.ecx);  // 001B9C41 mov [esp+0x5C], ecx
    if (c.xmm[2].f[0] > F(c.esp + 0x5Cu)) {  // 001B9C4A jbe 0x001B9C53
        c.eax = 0x1u;  // 001B9C4C mov eax, 0x01
        goto loc_001B9C55;  // 001B9C51 jmp 0x001B9C55
    }
    c.eax = 0u;  // 001B9C53 xor eax, eax
loc_001B9C55:
    c.xmm[1] = X86Xmm{};  // 001B9C55 xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B9C58 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001B9C5F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001B9C92;  // 001B9C63 jp 0x001B9C92
    LoadSS(c, 2, R32(0x83ED08u));  // 001B9C65 movss xmm2, dword ptr [0x0083ED08]
    W32(c.esp + 0x5Cu, c.ecx);  // 001B9C6D mov [esp+0x5C], ecx
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 001B9C71 movss xmm0, dword ptr [esp+0x5C]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 001B9C7A jbe 0x001B9C83
        c.eax = 0x1u;  // 001B9C7C mov eax, 0x01
        goto loc_001B9C85;  // 001B9C81 jmp 0x001B9C85
    }
    c.eax = 0u;  // 001B9C83 xor eax, eax
loc_001B9C85:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B9C85 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001B9C8C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001B9C98;  // 001B9C90 jnp 0x001B9C98
loc_001B9C92:
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 001B9C92 movss [esp+0x54], xmm2
loc_001B9C98:
    x87_push(c, double(F(0x83EB20u)));  // 001B9C98 fld [0x0083EB20]
    c.eax = R32(0x8CF1E0u);  // 001B9C9E mov eax, [0x008CF1E0]
    { uint32_t ea = (uint32_t)(c.esp + 0x54u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001B9CA3 fsub [esp+0x54]
    Push(c, 0x0u);  // 001B9CA7 push 0x00
    Push(c, 0x3F800000u);  // 001B9CA9 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B9CAE push 0x3DCCCCCD
    FstpF(c, c.esp + 0x68u);  // 001B9CB3 fstp [esp+0x68]
    c.edx = R32(c.esp + 0x68u);  // 001B9CB7 mov edx, [esp+0x68]
    Push(c, c.edx);  // 001B9CBB push edx
    Push(c, c.eax);  // 001B9CBC push eax
    Push(c, c.esi);  // 001B9CBD push esi
    CallAt(c, R32(0x9225D8u), 0x001B9CC4);  // 001B9CBE call [0x009225D8]
    c.ecx = R32(c.esp + 0x6Cu);  // 001B9CC4 mov ecx, [esp+0x6C]
    c.edx = R32(0x8CF174u);  // 001B9CC8 mov edx, [0x008CF174]
    Push(c, 0x0u);  // 001B9CCE push 0x00
    Push(c, 0x3F800000u);  // 001B9CD0 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B9CD5 push 0x3DCCCCCD
    Push(c, c.ecx);  // 001B9CDA push ecx
    Push(c, c.edx);  // 001B9CDB push edx
    Push(c, c.esi);  // 001B9CDC push esi
    CallAt(c, R32(0x9225DCu), 0x001B9CE3);  // 001B9CDD call [0x009225DC]
    c.eax = R32(0x8CF120u);  // 001B9CE3 mov eax, [0x008CF120]
    Push(c, 0x0u);  // 001B9CE8 push 0x00
    Push(c, 0x3F800000u);  // 001B9CEA push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B9CEF push 0x3DCCCCCD
    Push(c, 0x3C23D70Au);  // 001B9CF4 push 0x3C23D70A
    Push(c, c.eax);  // 001B9CF9 push eax
    Push(c, c.esi);  // 001B9CFA push esi
    CallAt(c, R32(0x9225DCu), 0x001B9D01);  // 001B9CFB call [0x009225DC]
    c.esp = c.esp + 0x48u;  // 001B9D01 add esp, 0x48
loc_001B9D04:
    W32(c.esp + 0x5Cu, c.ebx);  // 001B9D04 mov [esp+0x5C], ebx
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 001B9D08 movss xmm0, dword ptr [esp+0x5C]
    if (c.xmm[0].f[0] > F(0x83EF1Cu)) {  // 001B9D15 jbe 0x001B9D1E
        c.eax = 0x1u;  // 001B9D17 mov eax, 0x01
        goto loc_001B9D20;  // 001B9D1C jmp 0x001B9D20
    }
    c.eax = 0u;  // 001B9D1E xor eax, eax
loc_001B9D20:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B9D20 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001B9D2B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001B9FFF;  // 001B9D2F jnp 0x001B9FFF
    Push(c, 0x1C417C3Eu);  // 001B9D35 push 0x1C417C3E
    Push(c, c.esi);  // 001B9D3A push esi
    CallAt(c, R32(0x9221A4u), 0x001B9D41);  // 001B9D3B call [0x009221A4]
    c.ecx = R32(0x8CF1F8u);  // 001B9D41 mov ecx, [0x008CF1F8]
    Push(c, 0x1u);  // 001B9D47 push 0x01
    Push(c, 0x3F800000u);  // 001B9D49 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B9D4E push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001B9D53 push 0x3F800000
    Push(c, c.ecx);  // 001B9D58 push ecx
    Push(c, 0x59C142F9u);  // 001B9D59 push 0x59C142F9
    Push(c, c.esi);  // 001B9D5E push esi
    CallAt(c, R32(0x9225E0u), 0x001B9D65);  // 001B9D5F call [0x009225E0]
    c.esp = c.esp + 0x20u;  // 001B9D65 add esp, 0x20
    c.ecx = c.esp;  // 001B9D68 mov ecx, esp
    W32(c.esp + 0x60u, c.esp);  // 001B9D6A mov [esp+0x60], esp
    Push(c, 0x922E90u);  // 001B9D6E push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001B9D78);  // 001B9D73 call 0x0011D5E0
    Push(c, 0x0u);  // 001B9D78 push 0x00
    c.eax = 0x59C142F9u;  // 001B9D7A mov eax, 0x59C142F9
    Push(c, c.eax);  // 001B9D7F push eax
    Push(c, c.ecx);  // 001B9D80 push ecx
    c.eax = c.esp;  // 001B9D81 mov eax, esp
    c.edx = c.esp + 0x30u;  // 001B9D83 lea edx, [esp+0x30]
    W32(c.esp + 0x6Cu, c.esp);  // 001B9D87 mov [esp+0x6C], esp
    Push(c, c.edx);  // 001B9D8B push edx
    W32(c.eax, c.esi);  // 001B9D8C mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001B9D93);  // 001B9D8E call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001B9D93 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 001B9D96 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x001B9D9F);  // 001B9D9A call 0x0011D640
    c.eax = R32(0x8CF1C8u);  // 001B9D9F mov eax, [0x008CF1C8]
    c.ecx = R32(0x8CF1D4u);  // 001B9DA4 mov ecx, [0x008CF1D4]
    Push(c, 0x3F800000u);  // 001B9DAA push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B9DAF push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001B9DB4 push 0x3F800000
    Push(c, c.eax);  // 001B9DB9 push eax
    Push(c, c.ecx);  // 001B9DBA push ecx
    Push(c, c.esi);  // 001B9DBB push esi
    CallAt(c, R32(0x9226BCu), 0x001B9DC2);  // 001B9DBC call [0x009226BC]
    c.eax = R32(c.esp + 0x70u);  // 001B9DC2 mov eax, [esp+0x70]
    c.esp = c.esp + 0x18u;  // 001B9DC6 add esp, 0x18
    if (c.eax == 0) goto loc_001B9FFF;  // 001B9DCB jz 0x001B9FFF
    c.edx = c.esp + 0x5Cu;  // 001B9DD1 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 001B9DD5 push edx
    Push(c, c.ecx);  // 001B9DD6 push ecx
    c.eax = c.esp;  // 001B9DD7 mov eax, esp
    W32(c.eax, c.esi);  // 001B9DD9 mov [eax], esi
    c.eax = R32(c.esp + 0x60u);  // 001B9DDB mov eax, [esp+0x60]
    W32(c.esp + 0x24u, c.esp);  // 001B9DDF mov [esp+0x24], esp
    Push(c, c.eax);  // 001B9DE3 push eax
    goto loc_001B9FE7;  // 001B9DE4 jmp 0x001B9FE7
loc_001B9DE9:
    CallAt(c, 0x0011DB20, 0x001B9DEE);  // 001B9DE9 call 0x0011DB20
    c.edi = c.eax;  // 001B9DEE mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B9DF0 add esp, 0x04
    if (c.edi == 0) {  // 001B9DF5 jnz 0x001B9DFC
        c.edi = 0x922E94u;  // 001B9DF7 mov edi, 0x922E94
    }
    Push(c, 0xB66101F1u);  // 001B9DFC push 0xB66101F1
    c.ecx = c.edi;  // 001B9E01 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B9E08);  // 001B9E03 call 0x0011DB70
    if (c.eax == 0) {  // 001B9E0A jnz 0x001B9E1E
        c.eax = R32(0x922EC0u);  // 001B9E0C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B9E11 push eax
        Push(c, 0xB66101F1u);  // 001B9E12 push 0xB66101F1
        c.ecx = c.edi;  // 001B9E17 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B9E1E);  // 001B9E19 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_001B9F0C;  // 001B9E21 jz 0x001B9F0C
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 001B9E27 movss xmm0, dword ptr [esp+0x5C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x82642Cu));  // 001B9E2D mulss xmm0, [0x0082642C]
    LoadSS(c, 2, R32(0x83EB94u));  // 001B9E35 movss xmm2, dword ptr [0x0083EB94]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 001B9E3D movss [esp+0x54], xmm0
    c.ecx = R32(c.esp + 0x54u);  // 001B9E43 mov ecx, [esp+0x54]
    W32(c.esp + 0x5Cu, c.ecx);  // 001B9E47 mov [esp+0x5C], ecx
    if (c.xmm[2].f[0] > F(c.esp + 0x5Cu)) {  // 001B9E50 jbe 0x001B9E59
        c.eax = 0x1u;  // 001B9E52 mov eax, 0x01
        goto loc_001B9E5B;  // 001B9E57 jmp 0x001B9E5B
    }
    c.eax = 0u;  // 001B9E59 xor eax, eax
loc_001B9E5B:
    c.xmm[1] = X86Xmm{};  // 001B9E5B xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B9E5E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001B9E65 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001B9E98;  // 001B9E69 jp 0x001B9E98
    LoadSS(c, 2, R32(0x83ED08u));  // 001B9E6B movss xmm2, dword ptr [0x0083ED08]
    W32(c.esp + 0x5Cu, c.ecx);  // 001B9E73 mov [esp+0x5C], ecx
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 001B9E77 movss xmm0, dword ptr [esp+0x5C]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 001B9E80 jbe 0x001B9E89
        c.eax = 0x1u;  // 001B9E82 mov eax, 0x01
        goto loc_001B9E8B;  // 001B9E87 jmp 0x001B9E8B
    }
    c.eax = 0u;  // 001B9E89 xor eax, eax
loc_001B9E8B:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B9E8B cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001B9E92 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001B9E9E;  // 001B9E96 jnp 0x001B9E9E
loc_001B9E98:
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 001B9E98 movss [esp+0x54], xmm2
loc_001B9E9E:
    x87_push(c, double(F(0x83EB20u)));  // 001B9E9E fld [0x0083EB20]
    c.edx = R32(0x8CF1E0u);  // 001B9EA4 mov edx, [0x008CF1E0]
    { uint32_t ea = (uint32_t)(c.esp + 0x54u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001B9EAA fsub [esp+0x54]
    Push(c, 0x0u);  // 001B9EAE push 0x00
    Push(c, 0x3F800000u);  // 001B9EB0 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B9EB5 push 0x3DCCCCCD
    FstpF(c, c.esp + 0x68u);  // 001B9EBA fstp [esp+0x68]
    c.ecx = R32(c.esp + 0x68u);  // 001B9EBE mov ecx, [esp+0x68]
    Push(c, c.ecx);  // 001B9EC2 push ecx
    Push(c, c.edx);  // 001B9EC3 push edx
    Push(c, c.esi);  // 001B9EC4 push esi
    CallAt(c, R32(0x9225D8u), 0x001B9ECB);  // 001B9EC5 call [0x009225D8]
    c.eax = R32(c.esp + 0x6Cu);  // 001B9ECB mov eax, [esp+0x6C]
    c.ecx = R32(0x8CF120u);  // 001B9ECF mov ecx, [0x008CF120]
    Push(c, 0x0u);  // 001B9ED5 push 0x00
    Push(c, 0x3F800000u);  // 001B9ED7 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B9EDC push 0x3DCCCCCD
    Push(c, c.eax);  // 001B9EE1 push eax
    Push(c, c.ecx);  // 001B9EE2 push ecx
    Push(c, c.esi);  // 001B9EE3 push esi
    CallAt(c, R32(0x9225DCu), 0x001B9EEA);  // 001B9EE4 call [0x009225DC]
    c.edx = R32(0x8CF174u);  // 001B9EEA mov edx, [0x008CF174]
    Push(c, 0x0u);  // 001B9EF0 push 0x00
    Push(c, 0x3F800000u);  // 001B9EF2 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B9EF7 push 0x3DCCCCCD
    Push(c, 0x3C23D70Au);  // 001B9EFC push 0x3C23D70A
    Push(c, c.edx);  // 001B9F01 push edx
    Push(c, c.esi);  // 001B9F02 push esi
    CallAt(c, R32(0x9225DCu), 0x001B9F09);  // 001B9F03 call [0x009225DC]
    c.esp = c.esp + 0x48u;  // 001B9F09 add esp, 0x48
loc_001B9F0C:
    LoadSS(c, 0, R32(0x83EF18u));  // 001B9F0C movss xmm0, dword ptr [0x0083EF18]
    W32(c.esp + 0x5Cu, c.ebx);  // 001B9F14 mov [esp+0x5C], ebx
    if (c.xmm[0].f[0] > F(c.esp + 0x5Cu)) {  // 001B9F1D jbe 0x001B9F26
        c.eax = 0x1u;  // 001B9F1F mov eax, 0x01
        goto loc_001B9F28;  // 001B9F24 jmp 0x001B9F28
    }
    c.eax = 0u;  // 001B9F26 xor eax, eax
loc_001B9F28:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B9F28 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001B9F33 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001B9FFF;  // 001B9F37 jnp 0x001B9FFF
    Push(c, 0x1C417C3Eu);  // 001B9F3D push 0x1C417C3E
    Push(c, c.esi);  // 001B9F42 push esi
    CallAt(c, R32(0x9221A4u), 0x001B9F49);  // 001B9F43 call [0x009221A4]
    c.eax = R32(0x8CF1ECu);  // 001B9F49 mov eax, [0x008CF1EC]
    Push(c, 0x1u);  // 001B9F4E push 0x01
    Push(c, 0x3F800000u);  // 001B9F50 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B9F55 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001B9F5A push 0x3F800000
    Push(c, c.eax);  // 001B9F5F push eax
    Push(c, 0x59C142F9u);  // 001B9F60 push 0x59C142F9
    Push(c, c.esi);  // 001B9F65 push esi
    CallAt(c, R32(0x9225E0u), 0x001B9F6C);  // 001B9F66 call [0x009225E0]
    c.esp = c.esp + 0x20u;  // 001B9F6C add esp, 0x20
    c.ecx = c.esp;  // 001B9F6F mov ecx, esp
    W32(c.esp + 0x60u, c.esp);  // 001B9F71 mov [esp+0x60], esp
    Push(c, 0x922E90u);  // 001B9F75 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001B9F7F);  // 001B9F7A call 0x0011D5E0
    Push(c, 0x0u);  // 001B9F7F push 0x00
    c.eax = 0x59C142F9u;  // 001B9F81 mov eax, 0x59C142F9
    Push(c, c.eax);  // 001B9F86 push eax
    Push(c, c.ecx);  // 001B9F87 push ecx
    c.eax = c.esp;  // 001B9F88 mov eax, esp
    c.ecx = c.esp + 0x34u;  // 001B9F8A lea ecx, [esp+0x34]
    W32(c.esp + 0x6Cu, c.esp);  // 001B9F8E mov [esp+0x6C], esp
    Push(c, c.ecx);  // 001B9F92 push ecx
    W32(c.eax, c.esi);  // 001B9F93 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001B9F9A);  // 001B9F95 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001B9F9A add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 001B9F9D lea ecx, [esp+0x24]
    CallAt(c, 0x0011D640, 0x001B9FA6);  // 001B9FA1 call 0x0011D640
    c.edx = R32(0x8CF1C8u);  // 001B9FA6 mov edx, [0x008CF1C8]
    c.eax = R32(0x8CF1D4u);  // 001B9FAC mov eax, [0x008CF1D4]
    Push(c, 0x3F800000u);  // 001B9FB1 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B9FB6 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001B9FBB push 0x3F800000
    Push(c, c.edx);  // 001B9FC0 push edx
    Push(c, c.eax);  // 001B9FC1 push eax
    Push(c, c.esi);  // 001B9FC2 push esi
    CallAt(c, R32(0x9226BCu), 0x001B9FC9);  // 001B9FC3 call [0x009226BC]
    c.eax = R32(c.esp + 0x70u);  // 001B9FC9 mov eax, [esp+0x70]
    c.esp = c.esp + 0x18u;  // 001B9FCD add esp, 0x18
    if (c.eax == 0) goto loc_001B9FFF;  // 001B9FD2 jz 0x001B9FFF
    c.edx = R32(c.esp + 0x58u);  // 001B9FD4 mov edx, [esp+0x58]
    c.ecx = c.esp + 0x5Cu;  // 001B9FD8 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 001B9FDC push ecx
    Push(c, c.ecx);  // 001B9FDD push ecx
    c.eax = c.esp;  // 001B9FDE mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001B9FE0 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001B9FE4 mov [eax], esi
    Push(c, c.edx);  // 001B9FE6 push edx
loc_001B9FE7:
    Push(c, 0x0u);  // 001B9FE7 push 0x00
    Push(c, 0x0u);  // 001B9FE9 push 0x00
    Push(c, 0x0u);  // 001B9FEB push 0x00
    Push(c, 0x0u);  // 001B9FED push 0x00
    W32(c.esp + 0x78u, 0x1C417C3Eu);  // 001B9FEF mov dword ptr [esp+0x78], 0x1C417C3E
    CallAt(c, 0x004B08E0, 0x001B9FFC);  // 001B9FF7 call 0x004B08E0
    c.esp = c.esp + 0x1Cu;  // 001B9FFC add esp, 0x1C
loc_001B9FFF:
    c.edi = 0xF3E6FBCBu;  // 001B9FFF mov edi, 0xF3E6FBCB
loc_001BA004:
    Push(c, 0x18u);  // 001BA004 push 0x18
    CallAt(c, R32(0x922928u), 0x001BA00C);  // 001BA006 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001BA00C add esp, 0x04
    if (c.eax != 0) {  // 001BA011 jz 0x001BA032
        W32(c.eax, 0x7FFB3Cu);  // 001BA013 mov dword ptr [eax], 0x7FFB3C
        W32(c.eax + 0x4u, 0x183EA0u);  // 001BA019 mov dword ptr [eax+0x04], 0x183EA0
        W32(c.eax + 0x8u, c.esi);  // 001BA020 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x31E22E08u);  // 001BA023 mov dword ptr [eax+0x0C], 0x31E22E08
        W32(c.eax + 0x10u, c.edi);  // 001BA02A mov [eax+0x10], edi
        W32(c.eax + 0x14u, c.edi);  // 001BA02D mov [eax+0x14], edi
        goto loc_001BA034;  // 001BA030 jmp 0x001BA034
    }
    c.eax = 0u;  // 001BA032 xor eax, eax
loc_001BA034:
    Push(c, 0x0u);  // 001BA034 push 0x00
    Push(c, c.eax);  // 001BA036 push eax
    Push(c, c.esi);  // 001BA037 push esi
    Push(c, 0x0u);  // 001BA038 push 0x00
    Push(c, 0x0u);  // 001BA03A push 0x00
    Push(c, 0x0u);  // 001BA03C push 0x00
    CallAt(c, R32(0x922168u), 0x001BA044);  // 001BA03E call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001BA044 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x001BA04D);  // 001BA047 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001BA04F jz 0x001BA05B
        Push(c, 0x0u);  // 001BA051 push 0x00
        CallAt(c, 0x0011E540, 0x001BA058);  // 001BA053 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001BA058 add esp, 0x04
    }
    Push(c, 0x18u);  // 001BA05B push 0x18
    CallAt(c, R32(0x922928u), 0x001BA063);  // 001BA05D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001BA063 add esp, 0x04
    if (c.eax != 0) {  // 001BA068 jz 0x001BA089
        c.ecx = R32(c.esp + 0x28u);  // 001BA06A mov ecx, [esp+0x28]
        W32(c.eax, 0x825C2Cu);  // 001BA06E mov dword ptr [eax], 0x825C2C
        W32(c.eax + 0x4u, 0x183EF0u);  // 001BA074 mov dword ptr [eax+0x04], 0x183EF0
        W32(c.eax + 0x8u, c.esi);  // 001BA07B mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 001BA07E mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edi);  // 001BA081 mov [eax+0x10], edi
        W32(c.eax + 0x14u, c.edi);  // 001BA084 mov [eax+0x14], edi
        goto loc_001BA08B;  // 001BA087 jmp 0x001BA08B
    }
    c.eax = 0u;  // 001BA089 xor eax, eax
loc_001BA08B:
    Push(c, 0x0u);  // 001BA08B push 0x00
    Push(c, c.eax);  // 001BA08D push eax
    Push(c, c.esi);  // 001BA08E push esi
    Push(c, 0x0u);  // 001BA08F push 0x00
    Push(c, 0x0u);  // 001BA091 push 0x00
    Push(c, 0x0u);  // 001BA093 push 0x00
    CallAt(c, R32(0x922168u), 0x001BA09B);  // 001BA095 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001BA09B add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x001BA0A4);  // 001BA09E call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001BA0A6 jz 0x001BA0B2
        Push(c, 0x0u);  // 001BA0A8 push 0x00
        CallAt(c, 0x0011E540, 0x001BA0AF);  // 001BA0AA call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001BA0AF add esp, 0x04
    }
    c.eax = 0xF3E6FBCBu;  // 001BA0B2 mov eax, 0xF3E6FBCB
    Push(c, c.eax);  // 001BA0B7 push eax
    Push(c, c.ecx);  // 001BA0B8 push ecx
    c.eax = c.esp;  // 001BA0B9 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 001BA0BB mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 001BA0BF mov [eax], esi
    CallAt(c, 0x0011E570, 0x001BA0C6);  // 001BA0C1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001BA0C6 add esp, 0x08
    goto loc_001B9A81;  // 001BA0C9 jmp 0x001B9A81
}

// BroScr_ProneShootLoop (001CD420): the prone shots: pose set, the three aim anims by angle, then by the weapon kind a full burst, one to three single shots with pauses, or one shot; the clip counted down
void BroScr_ProneShootLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x2Cu;  // 001CD420 sub esp, 0x2C
    Push(c, c.ebx);  // 001CD423 push ebx
    Push(c, c.ebp);  // 001CD424 push ebp
    Push(c, c.esi);  // 001CD425 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 001CD426 mov esi, [esp+0x3C]
    Push(c, c.edi);  // 001CD42A push edi
    c.eax = 0x385D90u;  // 001CD42B mov eax, 0x385D90
    Push(c, c.eax);  // 001CD430 push eax
    c.ecx = 0x738B1A5u;  // 001CD431 mov ecx, 0x738B1A5
    Push(c, c.ecx);  // 001CD436 push ecx
    Push(c, c.ecx);  // 001CD437 push ecx
    c.eax = c.esp;  // 001CD438 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001CD43A mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001CD43E mov [eax], esi
    CallAt(c, 0x001A00C0, 0x001CD445);  // 001CD440 call 0x001A00C0
    c.eax = R32(0x922EFCu);  // 001CD445 mov eax, [0x00922EFC]
    c.esp = c.esp + 0xCu;  // 001CD44A add esp, 0x0C
    c.eax = c.eax + 0x194u;  // 001CD44D add eax, 0x194
    Push(c, c.eax);  // 001CD452 push eax
    c.ecx = c.esp + 0x44u;  // 001CD453 lea ecx, [esp+0x44]
    CallAt(c, 0x0011D5E0, 0x001CD45C);  // 001CD457 call 0x0011D5E0
    c.ecx = c.esp + 0x40u;  // 001CD45C lea ecx, [esp+0x40]
    CallAt(c, 0x0011D640, 0x001CD465);  // 001CD460 call 0x0011D640
    Push(c, c.esi);  // 001CD465 push esi
    CallAt(c, 0x0011DB20, 0x001CD46B);  // 001CD466 call 0x0011DB20
    c.edi = c.eax;  // 001CD46B mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CD46D add esp, 0x04
    if (c.edi == 0) {  // 001CD472 jnz 0x001CD479
        c.edi = 0x922E94u;  // 001CD474 mov edi, 0x922E94
    }
    Push(c, 0xB66101F1u);  // 001CD479 push 0xB66101F1
    c.ecx = c.edi;  // 001CD47E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CD485);  // 001CD480 call 0x0011DB70
    if (c.eax == 0) {  // 001CD487 jnz 0x001CD49B
        c.eax = R32(0x922EC0u);  // 001CD489 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CD48E push eax
        Push(c, 0xB66101F1u);  // 001CD48F push 0xB66101F1
        c.ecx = c.edi;  // 001CD494 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CD49B);  // 001CD496 call 0x0011EA10
    }
    Push(c, 0x31E22E08u);  // 001CD49B push 0x31E22E08
    Push(c, c.esi);  // 001CD4A0 push esi
    W32(c.eax, 0x1u);  // 001CD4A1 mov dword ptr [eax], 0x01
    CallAt(c, R32(0x9221A4u), 0x001CD4AD);  // 001CD4A7 call [0x009221A4]
    c.ecx = R32(0x8CF0B4u);  // 001CD4AD mov ecx, [0x008CF0B4]
    Push(c, 0x0u);  // 001CD4B3 push 0x00
    Push(c, 0x3F800000u);  // 001CD4B5 push 0x3F800000
    Push(c, 0x3E19999Au);  // 001CD4BA push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CD4BF push 0x3F800000
    Push(c, c.ecx);  // 001CD4C4 push ecx
    Push(c, c.esi);  // 001CD4C5 push esi
    CallAt(c, R32(0x9225D8u), 0x001CD4CC);  // 001CD4C6 call [0x009225D8]
    c.edi = R32(0x8CF1A4u);  // 001CD4CC mov edi, [0x008CF1A4]
    c.edx = R32(0x8CF180u);  // 001CD4D2 mov edx, [0x008CF180]
    c.eax = R32(0x8CF198u);  // 001CD4D8 mov eax, [0x008CF198]
    c.ecx = R32(0x8CF18Cu);  // 001CD4DD mov ecx, [0x008CF18C]
    c.ebx = R32(0x8CF1BCu);  // 001CD4E3 mov ebx, [0x008CF1BC]
    c.ebp = R32(0x8CF1B0u);  // 001CD4E9 mov ebp, [0x008CF1B0]
    Push(c, 0x0u);  // 001CD4EF push 0x00
    Push(c, 0x0u);  // 001CD4F1 push 0x00
    Push(c, 0x3E19999Au);  // 001CD4F3 push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CD4F8 push 0x3F800000
    Push(c, c.edi);  // 001CD4FD push edi
    Push(c, c.esi);  // 001CD4FE push esi
    W32(c.esp + 0x68u, c.edx);  // 001CD4FF mov [esp+0x68], edx
    W32(c.esp + 0x6Cu, c.eax);  // 001CD503 mov [esp+0x6C], eax
    W32(c.esp + 0x70u, c.ecx);  // 001CD507 mov [esp+0x70], ecx
    CallAt(c, R32(0x9225D8u), 0x001CD511);  // 001CD50B call [0x009225D8]
    Push(c, 0x0u);  // 001CD511 push 0x00
    Push(c, 0x0u);  // 001CD513 push 0x00
    Push(c, 0x3E19999Au);  // 001CD515 push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CD51A push 0x3F800000
    c.eax = c.ebx;  // 001CD51F mov eax, ebx
    Push(c, c.eax);  // 001CD521 push eax
    Push(c, 0x19714516u);  // 001CD522 push 0x19714516
    Push(c, c.esi);  // 001CD527 push esi
    CallAt(c, R32(0x9225E0u), 0x001CD52E);  // 001CD528 call [0x009225E0]
    c.esp = c.esp + 0x54u;  // 001CD52E add esp, 0x54
    Push(c, 0x0u);  // 001CD531 push 0x00
    Push(c, 0x0u);  // 001CD533 push 0x00
    Push(c, 0x3E19999Au);  // 001CD535 push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CD53A push 0x3F800000
    c.eax = c.ebp;  // 001CD53F mov eax, ebp
    Push(c, c.eax);  // 001CD541 push eax
    Push(c, c.esi);  // 001CD542 push esi
    CallAt(c, R32(0x9225D8u), 0x001CD549);  // 001CD543 call [0x009225D8]
    Push(c, 0x3F800000u);  // 001CD549 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x001CD554);  // 001CD54E call [0x00922230]
    FstpF(c, c.esp + 0x18u);  // 001CD554 fstp [esp+0x18]
    c.esp = c.esp + 0x18u;  // 001CD558 add esp, 0x18
    CallAt(c, 0x0011E4F0, 0x001CD560);  // 001CD55B call 0x0011E4F0
    c.eax = c.esp;  // 001CD560 mov eax, esp
    c.edx = c.esp + 0x44u;  // 001CD562 lea edx, [esp+0x44]
    Push(c, c.edx);  // 001CD566 push edx
    W32(c.eax, c.esi);  // 001CD567 mov [eax], esi
    CallAt(c, 0x001A1040, 0x001CD56E);  // 001CD569 call 0x001A1040
    c.edx = R32(c.esp + 0x48u);  // 001CD56E mov edx, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 001CD572 add esp, 0x08
    SetLow8(c.eax, (c.edx == 0x315AEFu) ? 1u : 0u);  // 001CD57B setz al
    if ((c.eax & 0xFF) == 0) goto loc_001CD753;  // 001CD580 jz 0x001CD753
    c.eax = R32(0x922EFCu);  // 001CD586 mov eax, [0x00922EFC]
    c.eax = c.eax + 0x160u;  // 001CD58B add eax, 0x160
    Push(c, c.eax);  // 001CD590 push eax
    c.ecx = c.esp + 0x44u;  // 001CD591 lea ecx, [esp+0x44]
    CallAt(c, 0x0011D5E0, 0x001CD59A);  // 001CD595 call 0x0011D5E0
    c.ecx = c.esp + 0x40u;  // 001CD59A lea ecx, [esp+0x40]
    CallAt(c, 0x0011D640, 0x001CD5A3);  // 001CD59E call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 001CD5A3 xorps xmm0, xmm0
    c.edi = R32(c.esp + 0x30u);  // 001CD5A6 mov edi, [esp+0x30]
    c.ebx = R32(c.esp + 0x34u);  // 001CD5AA mov ebx, [esp+0x34]
    c.ebp = R32(c.esp + 0x38u);  // 001CD5AE mov ebp, [esp+0x38]
    Push(c, c.ecx);  // 001CD5B2 push ecx
    c.eax = c.esp;  // 001CD5B3 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CD5B5 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83ED2Cu));  // 001CD5B9 movss xmm0, dword ptr [0x0083ED2C]
    W32(c.esp + 0x44u, c.esp);  // 001CD5C1 mov [esp+0x44], esp
    Push(c, c.ecx);  // 001CD5C5 push ecx
    c.eax = c.esp;  // 001CD5C6 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 001CD5C8 mov [esp+0x48], esp
    Push(c, c.ecx);  // 001CD5CC push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CD5CD movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 001CD5D1 movss xmm0, dword ptr [0x0083EB20]
    c.eax = c.esp;  // 001CD5D9 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001CD5DB mov [esp+0x4C], esp
    c.esp = c.esp - 0xCu;  // 001CD5DF sub esp, 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 001CD5E2 movss [eax], xmm0
    c.ecx = c.esp;  // 001CD5E6 mov ecx, esp
    W32(c.ecx, c.edi);  // 001CD5E8 mov [ecx], edi
    c.eax = 0x19714516u;  // 001CD5EA mov eax, 0x19714516
    W32(c.ecx + 0x4u, c.ebx);  // 001CD5EF mov [ecx+0x04], ebx
    Push(c, c.eax);  // 001CD5F2 push eax
    Push(c, c.ecx);  // 001CD5F3 push ecx
    c.eax = c.esp;  // 001CD5F4 mov eax, esp
    W32(c.ecx + 0x8u, c.ebp);  // 001CD5F6 mov [ecx+0x08], ebp
    W32(c.esp + 0x60u, c.esp);  // 001CD5F9 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 001CD5FD mov [eax], esi
    CallAt(c, 0x00183220, 0x001CD604);  // 001CD5FF call 0x00183220
    Push(c, 0x3E4CCCCDu);  // 001CD604 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001CD60E);  // 001CD609 call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 001CD60E add esp, 0x20
    c.eax = c.esp;  // 001CD611 mov eax, esp
    c.edx = c.esp + 0x44u;  // 001CD613 lea edx, [esp+0x44]
    W32(c.esp + 0x44u, c.esp);  // 001CD617 mov [esp+0x44], esp
    Push(c, c.edx);  // 001CD61B push edx
    W32(c.eax, c.esi);  // 001CD61C mov [eax], esi
    CallAt(c, 0x001A27D0, 0x001CD623);  // 001CD61E call 0x001A27D0
    c.eax = R32(c.esp + 0x48u);  // 001CD623 mov eax, [esp+0x48]
    LoadSS(c, 0, R32(0x83EDC8u));  // 001CD627 movss xmm0, dword ptr [0x0083EDC8]
    c.esp = c.esp + 0x8u;  // 001CD62F add esp, 0x08
    Push(c, c.eax);  // 001CD632 push eax
    Push(c, c.ecx);  // 001CD633 push ecx
    c.eax = c.esp;  // 001CD634 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 001CD636 mov [esp+0x48], esp
    Push(c, c.ecx);  // 001CD63A push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CD63B movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 001CD63F movss xmm0, dword ptr [0x0083EB20]
    c.eax = c.esp;  // 001CD647 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001CD649 mov [esp+0x4C], esp
    c.esp = c.esp - 0xCu;  // 001CD64D sub esp, 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 001CD650 movss [eax], xmm0
    c.ecx = c.esp;  // 001CD654 mov ecx, esp
    W32(c.ecx, c.edi);  // 001CD656 mov [ecx], edi
    c.eax = 0x19714516u;  // 001CD658 mov eax, 0x19714516
    W32(c.ecx + 0x4u, c.ebx);  // 001CD65D mov [ecx+0x04], ebx
    Push(c, c.eax);  // 001CD660 push eax
    Push(c, c.ecx);  // 001CD661 push ecx
    c.eax = c.esp;  // 001CD662 mov eax, esp
    W32(c.ecx + 0x8u, c.ebp);  // 001CD664 mov [ecx+0x08], ebp
    W32(c.esp + 0x60u, c.esp);  // 001CD667 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 001CD66B mov [eax], esi
    CallAt(c, 0x00183220, 0x001CD672);  // 001CD66D call 0x00183220
    Push(c, 0x8u);  // 001CD672 push 0x08
    CallAt(c, R32(0x92222Cu), 0x001CD67A);  // 001CD674 call [0x0092222C]
    c.eax = c.eax + 0x6u;  // 001CD67A add eax, 0x06
    c.ecx = 0u;  // 001CD67D xor ecx, ecx
    c.esp = c.esp + 0x24u;  // 001CD67F add esp, 0x24
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001CD684 setnle cl
    if (c.ecx == 0) goto loc_001CDABF;  // 001CD689 jz 0x001CDABF
    c.ebp = 0x32AA25u;  // 001CD68F mov ebp, 0x32AA25
    W32(c.esp + 0x40u, c.eax);  // 001CD694 mov [esp+0x40], eax
loc_001CD698:
    Push(c, c.ecx);  // 001CD698 push ecx
    c.eax = c.esp;  // 001CD699 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001CD69B mov [esp+0x2C], esp
    Push(c, c.ecx);  // 001CD69F push ecx
    W32(c.eax, 0x0u);  // 001CD6A0 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 001CD6A6 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001CD6A8 mov [esp+0x30], esp
    W32(c.eax, 0x0u);  // 001CD6AC mov dword ptr [eax], 0x00
    Push(c, c.ebp);  // 001CD6B2 push ebp
    c.eax = 0x19714516u;  // 001CD6B3 mov eax, 0x19714516
    Push(c, c.eax);  // 001CD6B8 push eax
    Push(c, c.ecx);  // 001CD6B9 push ecx
    c.eax = c.esp;  // 001CD6BA mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001CD6BC mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001CD6C0 mov [eax], esi
    CallAt(c, 0x0011E650, 0x001CD6C7);  // 001CD6C2 call 0x0011E650
    Push(c, 0x3F800000u);  // 001CD6C7 push 0x3F800000
    Push(c, c.esi);  // 001CD6CC push esi
    CallAt(c, R32(0x92269Cu), 0x001CD6D3);  // 001CD6CD call [0x0092269C]
    Push(c, c.esi);  // 001CD6D3 push esi
    CallAt(c, 0x0011DB20, 0x001CD6D9);  // 001CD6D4 call 0x0011DB20
    c.edi = c.eax;  // 001CD6D9 mov edi, eax
    c.esp = c.esp + 0x20u;  // 001CD6DB add esp, 0x20
    if (c.edi == 0) {  // 001CD6E0 jnz 0x001CD6E7
        c.edi = 0x922E94u;  // 001CD6E2 mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001CD6E7 push 0xFEDDBEA
    c.ecx = c.edi;  // 001CD6EC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CD6F3);  // 001CD6EE call 0x0011DB70
    if (c.eax == 0) {  // 001CD6F5 jnz 0x001CD709
        c.eax = R32(0x922EC0u);  // 001CD6F7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CD6FC push eax
        Push(c, 0xFEDDBEAu);  // 001CD6FD push 0xFEDDBEA
        c.ecx = c.edi;  // 001CD702 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CD709);  // 001CD704 call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 001CD709 mov ebx, [eax]
    Push(c, c.esi);  // 001CD70B push esi
    CallAt(c, 0x0011DB20, 0x001CD711);  // 001CD70C call 0x0011DB20
    c.edi = c.eax;  // 001CD711 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CD713 add esp, 0x04
    if (c.edi == 0) {  // 001CD718 jnz 0x001CD71F
        c.edi = 0x922E94u;  // 001CD71A mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001CD71F push 0xFEDDBEA
    c.ecx = c.edi;  // 001CD724 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CD72B);  // 001CD726 call 0x0011DB70
    if (c.eax == 0) {  // 001CD72D jnz 0x001CD741
        c.eax = R32(0x922EC0u);  // 001CD72F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CD734 push eax
        Push(c, 0xFEDDBEAu);  // 001CD735 push 0xFEDDBEA
        c.ecx = c.edi;  // 001CD73A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CD741);  // 001CD73C call 0x0011EA10
    }
    c.ebx = c.ebx - 1u;  // 001CD741 dec ebx
    W32(c.eax, c.ebx);  // 001CD742 mov [eax], ebx
    W32(c.esp + 0x40u, R32(c.esp + 0x40u) - 1u);  // 001CD744 dec [esp+0x40]
    if (R32(c.esp + 0x40u) != 0) goto loc_001CD698;  // 001CD748 jnz 0x001CD698
    goto loc_001CDABF;  // 001CD74E jmp 0x001CDABF
loc_001CD753:
    Push(c, c.ecx);  // 001CD753 push ecx
    c.eax = c.esp;  // 001CD754 mov eax, esp
    c.edx = c.esp + 0x44u;  // 001CD756 lea edx, [esp+0x44]
    Push(c, c.edx);  // 001CD75A push edx
    W32(c.eax, c.esi);  // 001CD75B mov [eax], esi
    CallAt(c, 0x001A1040, 0x001CD762);  // 001CD75D call 0x001A1040
    c.edx = R32(c.esp + 0x48u);  // 001CD762 mov edx, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 001CD766 add esp, 0x08
    SetLow8(c.eax, (c.edx == 0x3819C9u) ? 1u : 0u);  // 001CD76F setz al
    Push(c, c.ecx);  // 001CD772 push ecx
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x44u, c.esp);  // 001CD775 mov [esp+0x44], esp
    c.eax = c.esp;  // 001CD779 mov eax, esp
    if (ua == 0) goto loc_001CD9B5;  // 001CD77B jz 0x001CD9B5
    c.xmm[0] = X86Xmm{};  // 001CD781 xorps xmm0, xmm0
    Push(c, c.ecx);  // 001CD784 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CD785 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83ECA0u));  // 001CD789 movss xmm0, dword ptr [0x0083ECA0]
    c.eax = c.esp;  // 001CD791 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 001CD793 mov [esp+0x48], esp
    Push(c, c.ecx);  // 001CD797 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CD798 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 001CD79C movss xmm0, dword ptr [0x0083EB20]
    c.eax = c.esp;  // 001CD7A4 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001CD7A6 mov [esp+0x4C], esp
    c.esp = c.esp - 0xCu;  // 001CD7AA sub esp, 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 001CD7AD movss [eax], xmm0
    c.ecx = c.esp;  // 001CD7B1 mov ecx, esp
    W32(c.ecx, c.edi);  // 001CD7B3 mov [ecx], edi
    c.eax = 0x19714516u;  // 001CD7B5 mov eax, 0x19714516
    W32(c.ecx + 0x4u, c.ebx);  // 001CD7BA mov [ecx+0x04], ebx
    Push(c, c.eax);  // 001CD7BD push eax
    Push(c, c.ecx);  // 001CD7BE push ecx
    c.eax = c.esp;  // 001CD7BF mov eax, esp
    W32(c.ecx + 0x8u, c.ebp);  // 001CD7C1 mov [ecx+0x08], ebp
    W32(c.esp + 0x60u, c.esp);  // 001CD7C4 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 001CD7C8 mov [eax], esi
    CallAt(c, 0x00183220, 0x001CD7CF);  // 001CD7CA call 0x00183220
    Push(c, 0x3E4CCCCDu);  // 001CD7CF push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001CD7D9);  // 001CD7D4 call 0x0011E4F0
    Push(c, 0x3u);  // 001CD7D9 push 0x03
    CallAt(c, R32(0x92222Cu), 0x001CD7E1);  // 001CD7DB call [0x0092222C]
    c.eax = c.eax + 0x2u;  // 001CD7E1 add eax, 0x02
    c.edx = 0u;  // 001CD7E4 xor edx, edx
    c.esp = c.esp + 0x28u;  // 001CD7E6 add esp, 0x28
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001CD7EB setnle dl
    W32(c.esp + 0x1Cu, c.eax);  // 001CD7EE mov [esp+0x1C], eax
    W32(c.esp + 0x14u, 0x0u);  // 001CD7F2 mov dword ptr [esp+0x14], 0x00
    c.eax = c.edx;  // 001CD7FA mov eax, edx
    if (c.eax == 0) goto loc_001CDABF;  // 001CD7FE jz 0x001CDABF
    LoadSS(c, 0, R32(0x83EC24u));  // 001CD804 movss xmm0, dword ptr [0x0083EC24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001CD80C movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 001CD812 mov eax, [esp+0x18]
    W32(c.esp + 0x20u, 0x19714516u);  // 001CD816 mov dword ptr [esp+0x20], 0x19714516
    W32(c.esp + 0x40u, c.eax);  // 001CD81E mov [esp+0x40], eax
    goto loc_001CD830;  // 001CD822 jmp 0x001CD830
loc_001CD830:
    LoadSS(c, 0, R32(0x83EB20u));  // 001CD830 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[1] = X86Xmm{};  // 001CD838 xorps xmm1, xmm1
    c.edx = R32(c.esp + 0x20u);  // 001CD83B mov edx, [esp+0x20]
    Push(c, c.ecx);  // 001CD83F push ecx
    c.eax = c.esp;  // 001CD840 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001CD842 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 001CD846 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CD847 movss [eax], xmm0
    c.eax = c.esp;  // 001CD84B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001CD84D mov [esp+0x30], esp
    Push(c, c.ecx);  // 001CD851 push ecx
    W32(c.eax, c.xmm[1].u[0]);  // 001CD852 movss [eax], xmm1
    c.eax = c.esp;  // 001CD856 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001CD858 mov [esp+0x34], esp
    c.esp = c.esp - 0xCu;  // 001CD85C sub esp, 0x0C
    c.ecx = c.esp;  // 001CD85F mov ecx, esp
    W32(c.ecx, c.edi);  // 001CD861 mov [ecx], edi
    W32(c.ecx + 0x4u, c.ebx);  // 001CD863 mov [ecx+0x04], ebx
    Push(c, c.edx);  // 001CD866 push edx
    Push(c, c.ecx);  // 001CD867 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CD868 movss [eax], xmm0
    c.eax = c.esp;  // 001CD86C mov eax, esp
    W32(c.ecx + 0x8u, c.ebp);  // 001CD86E mov [ecx+0x08], ebp
    W32(c.esp + 0x48u, c.esp);  // 001CD871 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 001CD875 mov [eax], esi
    CallAt(c, 0x00183220, 0x001CD87C);  // 001CD877 call 0x00183220
    Push(c, 0x3F800000u);  // 001CD87C push 0x3F800000
    Push(c, c.esi);  // 001CD881 push esi
    CallAt(c, R32(0x92269Cu), 0x001CD888);  // 001CD882 call [0x0092269C]
    Push(c, c.esi);  // 001CD888 push esi
    CallAt(c, 0x0011DB20, 0x001CD88E);  // 001CD889 call 0x0011DB20
    c.esp = c.esp + 0x2Cu;  // 001CD88E add esp, 0x2C
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 001CD893 mov [esp+0x10], eax
    if (ua == 0) {  // 001CD897 jnz 0x001CD8A5
        W32(c.esp + 0x10u, 0x922E94u);  // 001CD899 mov dword ptr [esp+0x10], 0x922E94
        c.eax = R32(c.esp + 0x10u);  // 001CD8A1 mov eax, [esp+0x10]
    }
    Push(c, 0xFEDDBEAu);  // 001CD8A5 push 0xFEDDBEA
    c.ecx = c.eax;  // 001CD8AA mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001CD8B1);  // 001CD8AC call 0x0011DB70
    if (c.eax == 0) {  // 001CD8B3 jnz 0x001CD8C9
        c.eax = R32(0x922EC0u);  // 001CD8B5 mov eax, [0x00922EC0]
        c.ecx = R32(c.esp + 0x10u);  // 001CD8BA mov ecx, [esp+0x10]
        Push(c, c.eax);  // 001CD8BE push eax
        Push(c, 0xFEDDBEAu);  // 001CD8BF push 0xFEDDBEA
        CallAt(c, 0x0011EA10, 0x001CD8C9);  // 001CD8C4 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001CD8C9 mov eax, [eax]
    Push(c, c.esi);  // 001CD8CB push esi
    W32(c.esp + 0x28u, c.eax);  // 001CD8CC mov [esp+0x28], eax
    CallAt(c, 0x0011DB20, 0x001CD8D5);  // 001CD8D0 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001CD8D5 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 001CD8DA mov [esp+0x10], eax
    if (ua == 0) {  // 001CD8DE jnz 0x001CD8EC
        W32(c.esp + 0x10u, 0x922E94u);  // 001CD8E0 mov dword ptr [esp+0x10], 0x922E94
        c.eax = R32(c.esp + 0x10u);  // 001CD8E8 mov eax, [esp+0x10]
    }
    Push(c, 0xFEDDBEAu);  // 001CD8EC push 0xFEDDBEA
    c.ecx = c.eax;  // 001CD8F1 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001CD8F8);  // 001CD8F3 call 0x0011DB70
    if (c.eax == 0) {  // 001CD8FA jnz 0x001CD910
        c.eax = R32(0x922EC0u);  // 001CD8FC mov eax, [0x00922EC0]
        c.ecx = R32(c.esp + 0x10u);  // 001CD901 mov ecx, [esp+0x10]
        Push(c, c.eax);  // 001CD905 push eax
        Push(c, 0xFEDDBEAu);  // 001CD906 push 0xFEDDBEA
        CallAt(c, 0x0011EA10, 0x001CD910);  // 001CD90B call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x24u);  // 001CD910 mov ecx, [esp+0x24]
    c.ecx = c.ecx - 1u;  // 001CD914 dec ecx
    Push(c, c.ecx);  // 001CD915 push ecx
    W32(c.eax, c.ecx);  // 001CD916 mov [eax], ecx
    c.eax = c.esp;  // 001CD918 mov eax, esp
    c.edx = c.esp + 0x30u;  // 001CD91A lea edx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.esp);  // 001CD91E mov [esp+0x2C], esp
    Push(c, c.edx);  // 001CD922 push edx
    W32(c.eax, c.esi);  // 001CD923 mov [eax], esi
    CallAt(c, 0x001A2840, 0x001CD92A);  // 001CD925 call 0x001A2840
    c.ecx = R32(c.esp + 0x48u);  // 001CD92A mov ecx, [esp+0x48]
    c.eax = R32(c.eax);  // 001CD92E mov eax, [eax]
    Push(c, c.ecx);  // 001CD930 push ecx
    W32(c.esp + 0x1Cu, c.eax);  // 001CD931 mov [esp+0x1C], eax
    CallAt(c, 0x0011E4F0, 0x001CD93A);  // 001CD935 call 0x0011E4F0
    c.eax = R32(c.esp + 0x28u);  // 001CD93A mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x20u);  // 001CD93E mov ecx, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 001CD942 add esp, 0x0C
    c.eax = c.eax - 1u;  // 001CD945 dec eax
    if (int32_t(c.ecx) >= int32_t(c.eax)) goto loc_001CD99B;  // 001CD948 jnl 0x001CD99B
    c.eax = R32(c.esp + 0x10u);  // 001CD94A mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0x18u);  // 001CD94E mov edx, [esp+0x18]
    W32(c.esp + 0x24u, c.eax);  // 001CD952 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 001CD956 movss xmm0, dword ptr [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 001CD95C mov [esp+0x28], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x28u)) {  // 001CD965 jbe 0x001CD96E
        c.eax = 0x1u;  // 001CD967 mov eax, 0x01
        goto loc_001CD970;  // 001CD96C jmp 0x001CD970
    }
    c.eax = 0u;  // 001CD96E xor eax, eax
loc_001CD970:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001CD970 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001CD97B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001CD99B;  // 001CD97F jnp 0x001CD99B
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 001CD981 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 001CD987 subss xmm0, [esp+0x40]
    Push(c, c.ecx);  // 001CD98D push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 001CD98E movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x001CD998);  // 001CD993 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001CD998 add esp, 0x04
loc_001CD99B:
    c.eax = R32(c.esp + 0x14u);  // 001CD99B mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x1Cu);  // 001CD99F mov ecx, [esp+0x1C]
    c.eax = c.eax + 1u;  // 001CD9A3 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 001CD9A6 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_001CD830;  // 001CD9AA jl 0x001CD830
    goto loc_001CDABF;  // 001CD9B0 jmp 0x001CDABF
loc_001CD9B5:
    W32(c.eax, c.esi);  // 001CD9B5 mov [eax], esi
    CallAt(c, 0x001C98D0, 0x001CD9BC);  // 001CD9B7 call 0x001C98D0
    c.xmm[0] = X86Xmm{};  // 001CD9BC xorps xmm0, xmm0
    c.eax = c.esp;  // 001CD9BF mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CD9C1 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83ECA0u));  // 001CD9C5 movss xmm0, dword ptr [0x0083ECA0]
    W32(c.esp + 0x44u, c.esp);  // 001CD9CD mov [esp+0x44], esp
    Push(c, c.ecx);  // 001CD9D1 push ecx
    c.eax = c.esp;  // 001CD9D2 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 001CD9D4 mov [esp+0x48], esp
    Push(c, c.ecx);  // 001CD9D8 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CD9D9 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 001CD9DD movss xmm0, dword ptr [0x0083EB20]
    c.eax = c.esp;  // 001CD9E5 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001CD9E7 mov [esp+0x4C], esp
    c.esp = c.esp - 0xCu;  // 001CD9EB sub esp, 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 001CD9EE movss [eax], xmm0
    c.ecx = c.esp;  // 001CD9F2 mov ecx, esp
    W32(c.ecx, c.edi);  // 001CD9F4 mov [ecx], edi
    c.eax = 0x19714516u;  // 001CD9F6 mov eax, 0x19714516
    W32(c.ecx + 0x4u, c.ebx);  // 001CD9FB mov [ecx+0x04], ebx
    Push(c, c.eax);  // 001CD9FE push eax
    Push(c, c.ecx);  // 001CD9FF push ecx
    c.eax = c.esp;  // 001CDA00 mov eax, esp
    W32(c.ecx + 0x8u, c.ebp);  // 001CDA02 mov [ecx+0x08], ebp
    W32(c.esp + 0x60u, c.esp);  // 001CDA05 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 001CDA09 mov [eax], esi
    CallAt(c, 0x00183220, 0x001CDA10);  // 001CDA0B call 0x00183220
    Push(c, 0x3E4CCCCDu);  // 001CDA10 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001CDA1A);  // 001CDA15 call 0x0011E4F0
    LoadSS(c, 0, R32(0x83EB20u));  // 001CDA1A movss xmm0, dword ptr [0x0083EB20]
    c.xmm[1] = X86Xmm{};  // 001CDA22 xorps xmm1, xmm1
    c.esp = c.esp + 0x20u;  // 001CDA25 add esp, 0x20
    c.eax = c.esp;  // 001CDA28 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001CDA2A mov [esp+0x44], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CDA2E movss [eax], xmm0
    Push(c, c.ecx);  // 001CDA32 push ecx
    c.eax = c.esp;  // 001CDA33 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 001CDA35 mov [esp+0x48], esp
    Push(c, c.ecx);  // 001CDA39 push ecx
    W32(c.eax, c.xmm[1].u[0]);  // 001CDA3A movss [eax], xmm1
    c.eax = c.esp;  // 001CDA3E mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001CDA40 mov [esp+0x4C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CDA44 movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 001CDA48 sub esp, 0x0C
    c.eax = 0x19714516u;  // 001CDA4B mov eax, 0x19714516
    c.edx = c.esp;  // 001CDA50 mov edx, esp
    Push(c, c.eax);  // 001CDA52 push eax
    W32(c.edx, c.edi);  // 001CDA53 mov [edx], edi
    Push(c, c.ecx);  // 001CDA55 push ecx
    W32(c.edx + 0x4u, c.ebx);  // 001CDA56 mov [edx+0x04], ebx
    c.eax = c.esp;  // 001CDA59 mov eax, esp
    W32(c.edx + 0x8u, c.ebp);  // 001CDA5B mov [edx+0x08], ebp
    W32(c.esp + 0x60u, c.esp);  // 001CDA5E mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 001CDA62 mov [eax], esi
    CallAt(c, 0x00183220, 0x001CDA69);  // 001CDA64 call 0x00183220
    Push(c, 0x3F800000u);  // 001CDA69 push 0x3F800000
    Push(c, c.esi);  // 001CDA6E push esi
    CallAt(c, R32(0x92269Cu), 0x001CDA75);  // 001CDA6F call [0x0092269C]
    c.esp = c.esp + 0x24u;  // 001CDA75 add esp, 0x24
    c.eax = c.esp;  // 001CDA78 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001CDA7A mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 001CDA7E mov [eax], esi
    CallAt(c, 0x001905D0, 0x001CDA85);  // 001CDA80 call 0x001905D0
    c.edi = R32(c.eax);  // 001CDA85 mov edi, [eax]
    c.eax = c.esp;  // 001CDA87 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001CDA89 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 001CDA8D mov [eax], esi
    CallAt(c, 0x001905D0, 0x001CDA94);  // 001CDA8F call 0x001905D0
    c.edi = c.edi - 1u;  // 001CDA94 dec edi
    W32(c.eax, c.edi);  // 001CDA95 mov [eax], edi
    c.eax = c.esp;  // 001CDA97 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001CDA99 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 001CDA9D mov [eax], esi
    CallAt(c, 0x001957E0, 0x001CDAA4);  // 001CDA9F call 0x001957E0
    W32(c.eax, 0x1u);  // 001CDAA4 mov dword ptr [eax], 0x01
    W32(c.esp + 0x44u, 0x3E800000u);  // 001CDAAA mov dword ptr [esp+0x44], 0x3E800000
    c.eax = R32(c.esp + 0x44u);  // 001CDAB2 mov eax, [esp+0x44]
    Push(c, c.eax);  // 001CDAB6 push eax
    CallAt(c, 0x0011E4F0, 0x001CDABC);  // 001CDAB7 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 001CDABC add esp, 0x08
loc_001CDABF:
    Push(c, c.esi);  // 001CDABF push esi
    CallAt(c, 0x0011DB20, 0x001CDAC5);  // 001CDAC0 call 0x0011DB20
    c.esi = c.eax;  // 001CDAC5 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001CDAC7 add esp, 0x04
    if (c.esi == 0) {  // 001CDACC jnz 0x001CDAD3
        c.esi = 0x922E94u;  // 001CDACE mov esi, 0x922E94
    }
    Push(c, 0xB66101F1u);  // 001CDAD3 push 0xB66101F1
    c.ecx = c.esi;  // 001CDAD8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001CDADF);  // 001CDADA call 0x0011DB70
    if (c.eax == 0) {  // 001CDAE1 jnz 0x001CDAF5
        c.eax = R32(0x922EC0u);  // 001CDAE3 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CDAE8 push eax
        Push(c, 0xB66101F1u);  // 001CDAE9 push 0xB66101F1
        c.ecx = c.esi;  // 001CDAEE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001CDAF5);  // 001CDAF0 call 0x0011EA10
    }
    c.edi = Pop(c);  // 001CDAF5 pop edi
    c.esi = Pop(c);  // 001CDAF6 pop esi
    c.ebp = Pop(c);  // 001CDAF7 pop ebp
    W32(c.eax, 0x0u);  // 001CDAF8 mov dword ptr [eax], 0x00
    c.ebx = Pop(c);  // 001CDAFE pop ebx
    c.esp = c.esp + 0x2Cu;  // 001CDAFF add esp, 0x2C
    return Ret(c);  // 001CDB02 ret
}

// BroScr_ProneShootLoop_2 (001CE710): a second form of BroScr_ProneShootLoop: the aim anims picked before, the rest the same
void BroScr_ProneShootLoop_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x38u;  // 001CE710 sub esp, 0x38
    Push(c, c.ebx);  // 001CE713 push ebx
    Push(c, c.ebp);  // 001CE714 push ebp
    Push(c, c.esi);  // 001CE715 push esi
    c.esi = R32(c.esp + 0x48u);  // 001CE716 mov esi, [esp+0x48]
    Push(c, c.edi);  // 001CE71A push edi
    c.eax = 0x385D90u;  // 001CE71B mov eax, 0x385D90
    Push(c, c.eax);  // 001CE720 push eax
    c.ecx = 0x738B1A5u;  // 001CE721 mov ecx, 0x738B1A5
    Push(c, c.ecx);  // 001CE726 push ecx
    Push(c, c.ecx);  // 001CE727 push ecx
    c.eax = c.esp;  // 001CE728 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001CE72A mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001CE72E mov [eax], esi
    CallAt(c, 0x001A00C0, 0x001CE735);  // 001CE730 call 0x001A00C0
    c.eax = R32(0x8CF180u);  // 001CE735 mov eax, [0x008CF180]
    c.ecx = R32(0x8CF198u);  // 001CE73A mov ecx, [0x008CF198]
    c.edi = R32(0x8CF1B0u);  // 001CE740 mov edi, [0x008CF1B0]
    c.edx = R32(0x8CF18Cu);  // 001CE746 mov edx, [0x008CF18C]
    c.ebx = R32(0x8CF1A4u);  // 001CE74C mov ebx, [0x008CF1A4]
    c.ebp = R32(0x8CF1BCu);  // 001CE752 mov ebp, [0x008CF1BC]
    W32(c.esp + 0x3Cu, c.eax);  // 001CE758 mov [esp+0x3C], eax
    c.eax = R32(0x922EFCu);  // 001CE75C mov eax, [0x00922EFC]
    c.esp = c.esp + 0xCu;  // 001CE761 add esp, 0x0C
    c.eax = c.eax + 0x194u;  // 001CE764 add eax, 0x194
    W32(c.esp + 0x34u, c.ecx);  // 001CE769 mov [esp+0x34], ecx
    Push(c, c.eax);  // 001CE76D push eax
    c.ecx = c.esp + 0x50u;  // 001CE76E lea ecx, [esp+0x50]
    W32(c.esp + 0x48u, c.edi);  // 001CE772 mov [esp+0x48], edi
    W32(c.esp + 0x3Cu, c.edx);  // 001CE776 mov [esp+0x3C], edx
    CallAt(c, 0x0011D5E0, 0x001CE77F);  // 001CE77A call 0x0011D5E0
    c.ecx = c.esp + 0x4Cu;  // 001CE77F lea ecx, [esp+0x4C]
    CallAt(c, 0x0011D640, 0x001CE788);  // 001CE783 call 0x0011D640
    Push(c, c.esi);  // 001CE788 push esi
    CallAt(c, 0x0011DB20, 0x001CE78E);  // 001CE789 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001CE78E add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x4Cu, c.eax);  // 001CE793 mov [esp+0x4C], eax
    if (ua == 0) {  // 001CE797 jnz 0x001CE7A5
        W32(c.esp + 0x4Cu, 0x922E94u);  // 001CE799 mov dword ptr [esp+0x4C], 0x922E94
        c.eax = R32(c.esp + 0x4Cu);  // 001CE7A1 mov eax, [esp+0x4C]
    }
    Push(c, 0xB66101F1u);  // 001CE7A5 push 0xB66101F1
    c.ecx = c.eax;  // 001CE7AA mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001CE7B1);  // 001CE7AC call 0x0011DB70
    if (c.eax == 0) {  // 001CE7B3 jnz 0x001CE7C9
        c.eax = R32(0x922EC0u);  // 001CE7B5 mov eax, [0x00922EC0]
        c.ecx = R32(c.esp + 0x4Cu);  // 001CE7BA mov ecx, [esp+0x4C]
        Push(c, c.eax);  // 001CE7BE push eax
        Push(c, 0xB66101F1u);  // 001CE7BF push 0xB66101F1
        CallAt(c, 0x0011EA10, 0x001CE7C9);  // 001CE7C4 call 0x0011EA10
    }
    Push(c, 0x31E22E08u);  // 001CE7C9 push 0x31E22E08
    Push(c, c.esi);  // 001CE7CE push esi
    W32(c.eax, 0x1u);  // 001CE7CF mov dword ptr [eax], 0x01
    CallAt(c, R32(0x9221A4u), 0x001CE7DB);  // 001CE7D5 call [0x009221A4]
    c.ecx = R32(0x8CF0B4u);  // 001CE7DB mov ecx, [0x008CF0B4]
    Push(c, 0x0u);  // 001CE7E1 push 0x00
    Push(c, 0x3F800000u);  // 001CE7E3 push 0x3F800000
    Push(c, 0x3E19999Au);  // 001CE7E8 push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CE7ED push 0x3F800000
    Push(c, c.ecx);  // 001CE7F2 push ecx
    Push(c, c.esi);  // 001CE7F3 push esi
    CallAt(c, R32(0x9225D8u), 0x001CE7FA);  // 001CE7F4 call [0x009225D8]
    Push(c, 0x3F800000u);  // 001CE7FA push 0x3F800000
    CallAt(c, R32(0x922230u), 0x001CE805);  // 001CE7FF call [0x00922230]
    Push(c, 0x0u);  // 001CE805 push 0x00
    Push(c, 0x0u);  // 001CE807 push 0x00
    Push(c, 0x3E19999Au);  // 001CE809 push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CE80E push 0x3F800000
    Push(c, c.ebx);  // 001CE813 push ebx
    FstpF(c, c.esp + 0x84u);  // 001CE814 fstp [esp+0x84]
    Push(c, c.esi);  // 001CE81B push esi
    CallAt(c, R32(0x9225D8u), 0x001CE822);  // 001CE81C call [0x009225D8]
    Push(c, 0x0u);  // 001CE822 push 0x00
    Push(c, 0x0u);  // 001CE824 push 0x00
    Push(c, 0x3E19999Au);  // 001CE826 push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CE82B push 0x3F800000
    c.eax = c.ebp;  // 001CE830 mov eax, ebp
    Push(c, c.eax);  // 001CE832 push eax
    Push(c, 0x19714516u);  // 001CE833 push 0x19714516
    Push(c, c.esi);  // 001CE838 push esi
    CallAt(c, R32(0x9225E0u), 0x001CE83F);  // 001CE839 call [0x009225E0]
    c.esp = c.esp + 0x58u;  // 001CE83F add esp, 0x58
    Push(c, 0x0u);  // 001CE842 push 0x00
    Push(c, 0x0u);  // 001CE844 push 0x00
    Push(c, 0x3E19999Au);  // 001CE846 push 0x3E19999A
    Push(c, 0x3F800000u);  // 001CE84B push 0x3F800000
    c.eax = c.edi;  // 001CE850 mov eax, edi
    Push(c, c.eax);  // 001CE852 push eax
    Push(c, c.esi);  // 001CE853 push esi
    CallAt(c, R32(0x9225D8u), 0x001CE85A);  // 001CE854 call [0x009225D8]
    c.edx = R32(c.esp + 0x64u);  // 001CE85A mov edx, [esp+0x64]
    Push(c, c.edx);  // 001CE85E push edx
    CallAt(c, 0x0011E4F0, 0x001CE864);  // 001CE85F call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 001CE864 add esp, 0x18
    c.eax = c.esp;  // 001CE867 mov eax, esp
    W32(c.eax, c.esi);  // 001CE869 mov [eax], esi
    c.eax = c.esp + 0x50u;  // 001CE86B lea eax, [esp+0x50]
    Push(c, c.eax);  // 001CE86F push eax
    CallAt(c, 0x001A1040, 0x001CE875);  // 001CE870 call 0x001A1040
    c.edx = R32(c.esp + 0x54u);  // 001CE875 mov edx, [esp+0x54]
    c.esp = c.esp + 0x8u;  // 001CE879 add esp, 0x08
    SetLow8(c.eax, (c.edx == 0x315AEFu) ? 1u : 0u);  // 001CE882 setz al
    if ((c.eax & 0xFF) == 0) goto loc_001CEA5C;  // 001CE887 jz 0x001CEA5C
    c.ecx = R32(0x922EFCu);  // 001CE88D mov ecx, [0x00922EFC]
    c.ecx = c.ecx + 0x160u;  // 001CE893 add ecx, 0x160
    Push(c, c.ecx);  // 001CE899 push ecx
    c.ecx = c.esp + 0x50u;  // 001CE89A lea ecx, [esp+0x50]
    CallAt(c, 0x0011D5E0, 0x001CE8A3);  // 001CE89E call 0x0011D5E0
    c.ecx = c.esp + 0x4Cu;  // 001CE8A3 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011D640, 0x001CE8AC);  // 001CE8A7 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 001CE8AC xorps xmm0, xmm0
    c.edi = R32(c.esp + 0x30u);  // 001CE8AF mov edi, [esp+0x30]
    c.ebx = R32(c.esp + 0x34u);  // 001CE8B3 mov ebx, [esp+0x34]
    c.ebp = R32(c.esp + 0x38u);  // 001CE8B7 mov ebp, [esp+0x38]
    Push(c, c.ecx);  // 001CE8BB push ecx
    c.eax = c.esp;  // 001CE8BC mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CE8BE movss [eax], xmm0
    LoadSS(c, 0, R32(0x83ED2Cu));  // 001CE8C2 movss xmm0, dword ptr [0x0083ED2C]
    W32(c.esp + 0x50u, c.esp);  // 001CE8CA mov [esp+0x50], esp
    Push(c, c.ecx);  // 001CE8CE push ecx
    c.eax = c.esp;  // 001CE8CF mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 001CE8D1 mov [esp+0x54], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CE8D5 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 001CE8D9 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 001CE8E1 push ecx
    c.eax = c.esp;  // 001CE8E2 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 001CE8E4 mov [esp+0x58], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CE8E8 movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 001CE8EC sub esp, 0x0C
    c.eax = 0x19714516u;  // 001CE8EF mov eax, 0x19714516
    c.edx = c.esp;  // 001CE8F4 mov edx, esp
    Push(c, c.eax);  // 001CE8F6 push eax
    W32(c.edx, c.edi);  // 001CE8F7 mov [edx], edi
    Push(c, c.ecx);  // 001CE8F9 push ecx
    W32(c.edx + 0x4u, c.ebx);  // 001CE8FA mov [edx+0x04], ebx
    c.eax = c.esp;  // 001CE8FD mov eax, esp
    W32(c.edx + 0x8u, c.ebp);  // 001CE8FF mov [edx+0x08], ebp
    W32(c.esp + 0x6Cu, c.esp);  // 001CE902 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 001CE906 mov [eax], esi
    CallAt(c, 0x00183220, 0x001CE90D);  // 001CE908 call 0x00183220
    Push(c, 0x3E4CCCCDu);  // 001CE90D push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001CE917);  // 001CE912 call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 001CE917 add esp, 0x20
    c.eax = c.esp;  // 001CE91A mov eax, esp
    W32(c.eax, c.esi);  // 001CE91C mov [eax], esi
    c.eax = c.esp + 0x50u;  // 001CE91E lea eax, [esp+0x50]
    W32(c.esp + 0x50u, c.esp);  // 001CE922 mov [esp+0x50], esp
    Push(c, c.eax);  // 001CE926 push eax
    CallAt(c, 0x001A27D0, 0x001CE92C);  // 001CE927 call 0x001A27D0
    c.ecx = R32(c.esp + 0x54u);  // 001CE92C mov ecx, [esp+0x54]
    LoadSS(c, 0, R32(0x83EDC8u));  // 001CE930 movss xmm0, dword ptr [0x0083EDC8]
    c.esp = c.esp + 0x8u;  // 001CE938 add esp, 0x08
    Push(c, c.ecx);  // 001CE93B push ecx
    Push(c, c.ecx);  // 001CE93C push ecx
    c.eax = c.esp;  // 001CE93D mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 001CE93F mov [esp+0x54], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CE943 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 001CE947 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 001CE94F push ecx
    c.eax = c.esp;  // 001CE950 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 001CE952 mov [esp+0x58], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CE956 movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 001CE95A sub esp, 0x0C
    c.eax = 0x19714516u;  // 001CE95D mov eax, 0x19714516
    c.edx = c.esp;  // 001CE962 mov edx, esp
    Push(c, c.eax);  // 001CE964 push eax
    W32(c.edx, c.edi);  // 001CE965 mov [edx], edi
    Push(c, c.ecx);  // 001CE967 push ecx
    W32(c.edx + 0x4u, c.ebx);  // 001CE968 mov [edx+0x04], ebx
    c.eax = c.esp;  // 001CE96B mov eax, esp
    W32(c.edx + 0x8u, c.ebp);  // 001CE96D mov [edx+0x08], ebp
    W32(c.esp + 0x6Cu, c.esp);  // 001CE970 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 001CE974 mov [eax], esi
    CallAt(c, 0x00183220, 0x001CE97B);  // 001CE976 call 0x00183220
    Push(c, 0x8u);  // 001CE97B push 0x08
    CallAt(c, R32(0x92222Cu), 0x001CE983);  // 001CE97D call [0x0092222C]
    c.eax = c.eax + 0x6u;  // 001CE983 add eax, 0x06
    c.ecx = 0u;  // 001CE986 xor ecx, ecx
    c.esp = c.esp + 0x24u;  // 001CE988 add esp, 0x24
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001CE98D setnle cl
    if (c.ecx == 0) goto loc_001CEDA6;  // 001CE992 jz 0x001CEDA6
    c.ebp = 0x32AA25u;  // 001CE998 mov ebp, 0x32AA25
    W32(c.esp + 0x4Cu, c.eax);  // 001CE99D mov [esp+0x4C], eax
loc_001CE9A1:
    Push(c, c.ecx);  // 001CE9A1 push ecx
    c.eax = c.esp;  // 001CE9A2 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001CE9A4 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 001CE9A8 push ecx
    W32(c.eax, 0x0u);  // 001CE9A9 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 001CE9AF mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001CE9B1 mov [esp+0x30], esp
    W32(c.eax, 0x0u);  // 001CE9B5 mov dword ptr [eax], 0x00
    Push(c, c.ebp);  // 001CE9BB push ebp
    c.eax = 0x19714516u;  // 001CE9BC mov eax, 0x19714516
    Push(c, c.eax);  // 001CE9C1 push eax
    Push(c, c.ecx);  // 001CE9C2 push ecx
    c.eax = c.esp;  // 001CE9C3 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001CE9C5 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001CE9C9 mov [eax], esi
    CallAt(c, 0x0011E650, 0x001CE9D0);  // 001CE9CB call 0x0011E650
    Push(c, 0x3F800000u);  // 001CE9D0 push 0x3F800000
    Push(c, c.esi);  // 001CE9D5 push esi
    CallAt(c, R32(0x92269Cu), 0x001CE9DC);  // 001CE9D6 call [0x0092269C]
    Push(c, c.esi);  // 001CE9DC push esi
    CallAt(c, 0x0011DB20, 0x001CE9E2);  // 001CE9DD call 0x0011DB20
    c.edi = c.eax;  // 001CE9E2 mov edi, eax
    c.esp = c.esp + 0x20u;  // 001CE9E4 add esp, 0x20
    if (c.edi == 0) {  // 001CE9E9 jnz 0x001CE9F0
        c.edi = 0x922E94u;  // 001CE9EB mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001CE9F0 push 0xFEDDBEA
    c.ecx = c.edi;  // 001CE9F5 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CE9FC);  // 001CE9F7 call 0x0011DB70
    if (c.eax == 0) {  // 001CE9FE jnz 0x001CEA12
        c.eax = R32(0x922EC0u);  // 001CEA00 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CEA05 push eax
        Push(c, 0xFEDDBEAu);  // 001CEA06 push 0xFEDDBEA
        c.ecx = c.edi;  // 001CEA0B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CEA12);  // 001CEA0D call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 001CEA12 mov ebx, [eax]
    Push(c, c.esi);  // 001CEA14 push esi
    CallAt(c, 0x0011DB20, 0x001CEA1A);  // 001CEA15 call 0x0011DB20
    c.edi = c.eax;  // 001CEA1A mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CEA1C add esp, 0x04
    if (c.edi == 0) {  // 001CEA21 jnz 0x001CEA28
        c.edi = 0x922E94u;  // 001CEA23 mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001CEA28 push 0xFEDDBEA
    c.ecx = c.edi;  // 001CEA2D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CEA34);  // 001CEA2F call 0x0011DB70
    if (c.eax == 0) {  // 001CEA36 jnz 0x001CEA4A
        c.eax = R32(0x922EC0u);  // 001CEA38 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CEA3D push eax
        Push(c, 0xFEDDBEAu);  // 001CEA3E push 0xFEDDBEA
        c.ecx = c.edi;  // 001CEA43 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CEA4A);  // 001CEA45 call 0x0011EA10
    }
    c.ebx = c.ebx - 1u;  // 001CEA4A dec ebx
    W32(c.eax, c.ebx);  // 001CEA4B mov [eax], ebx
    W32(c.esp + 0x4Cu, R32(c.esp + 0x4Cu) - 1u);  // 001CEA4D dec [esp+0x4C]
    if (R32(c.esp + 0x4Cu) != 0) goto loc_001CE9A1;  // 001CEA51 jnz 0x001CE9A1
    goto loc_001CEDA6;  // 001CEA57 jmp 0x001CEDA6
loc_001CEA5C:
    Push(c, c.ecx);  // 001CEA5C push ecx
    c.eax = c.esp;  // 001CEA5D mov eax, esp
    W32(c.eax, c.esi);  // 001CEA5F mov [eax], esi
    c.eax = c.esp + 0x50u;  // 001CEA61 lea eax, [esp+0x50]
    Push(c, c.eax);  // 001CEA65 push eax
    CallAt(c, 0x001A1040, 0x001CEA6B);  // 001CEA66 call 0x001A1040
    c.edx = R32(c.esp + 0x54u);  // 001CEA6B mov edx, [esp+0x54]
    c.esp = c.esp + 0x8u;  // 001CEA6F add esp, 0x08
    SetLow8(c.eax, (c.edx == 0x3819C9u) ? 1u : 0u);  // 001CEA78 setz al
    Push(c, c.ecx);  // 001CEA7B push ecx
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x50u, c.esp);  // 001CEA7E mov [esp+0x50], esp
    c.eax = c.esp;  // 001CEA82 mov eax, esp
    if (ua == 0) goto loc_001CEC9C;  // 001CEA84 jz 0x001CEC9C
    c.xmm[0] = X86Xmm{};  // 001CEA8A xorps xmm0, xmm0
    Push(c, c.ecx);  // 001CEA8D push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CEA8E movss [eax], xmm0
    LoadSS(c, 0, R32(0x83ECA0u));  // 001CEA92 movss xmm0, dword ptr [0x0083ECA0]
    c.eax = c.esp;  // 001CEA9A mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 001CEA9C mov [esp+0x54], esp
    Push(c, c.ecx);  // 001CEAA0 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CEAA1 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 001CEAA5 movss xmm0, dword ptr [0x0083EB20]
    c.eax = c.esp;  // 001CEAAD mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 001CEAAF mov [esp+0x58], esp
    c.esp = c.esp - 0xCu;  // 001CEAB3 sub esp, 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 001CEAB6 movss [eax], xmm0
    c.ecx = c.esp;  // 001CEABA mov ecx, esp
    W32(c.ecx, c.ebx);  // 001CEABC mov [ecx], ebx
    c.eax = 0x19714516u;  // 001CEABE mov eax, 0x19714516
    W32(c.ecx + 0x4u, c.ebp);  // 001CEAC3 mov [ecx+0x04], ebp
    Push(c, c.eax);  // 001CEAC6 push eax
    Push(c, c.ecx);  // 001CEAC7 push ecx
    c.eax = c.esp;  // 001CEAC8 mov eax, esp
    W32(c.ecx + 0x8u, c.edi);  // 001CEACA mov [ecx+0x08], edi
    W32(c.esp + 0x6Cu, c.esp);  // 001CEACD mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 001CEAD1 mov [eax], esi
    CallAt(c, 0x00183220, 0x001CEAD8);  // 001CEAD3 call 0x00183220
    Push(c, 0x3E4CCCCDu);  // 001CEAD8 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001CEAE2);  // 001CEADD call 0x0011E4F0
    Push(c, 0x3u);  // 001CEAE2 push 0x03
    CallAt(c, R32(0x92222Cu), 0x001CEAEA);  // 001CEAE4 call [0x0092222C]
    c.eax = c.eax + 0x2u;  // 001CEAEA add eax, 0x02
    c.edx = 0u;  // 001CEAED xor edx, edx
    c.esp = c.esp + 0x28u;  // 001CEAEF add esp, 0x28
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001CEAF4 setnle dl
    W32(c.esp + 0x18u, c.eax);  // 001CEAF7 mov [esp+0x18], eax
    W32(c.esp + 0x10u, 0x0u);  // 001CEAFB mov dword ptr [esp+0x10], 0x00
    c.eax = c.edx;  // 001CEB03 mov eax, edx
    if (c.eax == 0) goto loc_001CEDA6;  // 001CEB07 jz 0x001CEDA6
    LoadSS(c, 0, R32(0x83EC24u));  // 001CEB0D movss xmm0, dword ptr [0x0083EC24]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001CEB15 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 001CEB1B mov eax, [esp+0x14]
    W32(c.esp + 0x1Cu, 0x19714516u);  // 001CEB1F mov dword ptr [esp+0x1C], 0x19714516
    W32(c.esp + 0x4Cu, c.eax);  // 001CEB27 mov [esp+0x4C], eax
    goto loc_001CEB31;  // 001CEB2B jmp 0x001CEB31
loc_001CEB2D:
    c.edi = R32(c.esp + 0x44u);  // 001CEB2D mov edi, [esp+0x44]
loc_001CEB31:
    LoadSS(c, 0, R32(0x83EB20u));  // 001CEB31 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[1] = X86Xmm{};  // 001CEB39 xorps xmm1, xmm1
    c.edx = R32(c.esp + 0x1Cu);  // 001CEB3C mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 001CEB40 push ecx
    c.eax = c.esp;  // 001CEB41 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001CEB43 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 001CEB47 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CEB48 movss [eax], xmm0
    c.eax = c.esp;  // 001CEB4C mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001CEB4E mov [esp+0x30], esp
    Push(c, c.ecx);  // 001CEB52 push ecx
    W32(c.eax, c.xmm[1].u[0]);  // 001CEB53 movss [eax], xmm1
    c.eax = c.esp;  // 001CEB57 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001CEB59 mov [esp+0x34], esp
    c.esp = c.esp - 0xCu;  // 001CEB5D sub esp, 0x0C
    c.ecx = c.esp;  // 001CEB60 mov ecx, esp
    W32(c.ecx, c.ebx);  // 001CEB62 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebp);  // 001CEB64 mov [ecx+0x04], ebp
    Push(c, c.edx);  // 001CEB67 push edx
    Push(c, c.ecx);  // 001CEB68 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CEB69 movss [eax], xmm0
    c.eax = c.esp;  // 001CEB6D mov eax, esp
    W32(c.ecx + 0x8u, c.edi);  // 001CEB6F mov [ecx+0x08], edi
    W32(c.esp + 0x48u, c.esp);  // 001CEB72 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 001CEB76 mov [eax], esi
    CallAt(c, 0x00183220, 0x001CEB7D);  // 001CEB78 call 0x00183220
    Push(c, 0x3F800000u);  // 001CEB7D push 0x3F800000
    Push(c, c.esi);  // 001CEB82 push esi
    CallAt(c, R32(0x92269Cu), 0x001CEB89);  // 001CEB83 call [0x0092269C]
    Push(c, c.esi);  // 001CEB89 push esi
    CallAt(c, 0x0011DB20, 0x001CEB8F);  // 001CEB8A call 0x0011DB20
    c.edi = c.eax;  // 001CEB8F mov edi, eax
    c.esp = c.esp + 0x2Cu;  // 001CEB91 add esp, 0x2C
    if (c.edi == 0) {  // 001CEB96 jnz 0x001CEB9D
        c.edi = 0x922E94u;  // 001CEB98 mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001CEB9D push 0xFEDDBEA
    c.ecx = c.edi;  // 001CEBA2 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CEBA9);  // 001CEBA4 call 0x0011DB70
    if (c.eax == 0) {  // 001CEBAB jnz 0x001CEBBF
        c.eax = R32(0x922EC0u);  // 001CEBAD mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CEBB2 push eax
        Push(c, 0xFEDDBEAu);  // 001CEBB3 push 0xFEDDBEA
        c.ecx = c.edi;  // 001CEBB8 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CEBBF);  // 001CEBBA call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001CEBBF mov eax, [eax]
    Push(c, c.esi);  // 001CEBC1 push esi
    W32(c.esp + 0x24u, c.eax);  // 001CEBC2 mov [esp+0x24], eax
    CallAt(c, 0x0011DB20, 0x001CEBCB);  // 001CEBC6 call 0x0011DB20
    c.edi = c.eax;  // 001CEBCB mov edi, eax
    c.esp = c.esp + 0x4u;  // 001CEBCD add esp, 0x04
    if (c.edi == 0) {  // 001CEBD2 jnz 0x001CEBD9
        c.edi = 0x922E94u;  // 001CEBD4 mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001CEBD9 push 0xFEDDBEA
    c.ecx = c.edi;  // 001CEBDE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001CEBE5);  // 001CEBE0 call 0x0011DB70
    if (c.eax == 0) {  // 001CEBE7 jnz 0x001CEBFB
        c.eax = R32(0x922EC0u);  // 001CEBE9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CEBEE push eax
        Push(c, 0xFEDDBEAu);  // 001CEBEF push 0xFEDDBEA
        c.ecx = c.edi;  // 001CEBF4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001CEBFB);  // 001CEBF6 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x20u);  // 001CEBFB mov ecx, [esp+0x20]
    c.ecx = c.ecx - 1u;  // 001CEBFF dec ecx
    Push(c, c.ecx);  // 001CEC00 push ecx
    W32(c.eax, c.ecx);  // 001CEC01 mov [eax], ecx
    c.eax = c.esp;  // 001CEC03 mov eax, esp
    c.edx = c.esp + 0x30u;  // 001CEC05 lea edx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.esp);  // 001CEC09 mov [esp+0x2C], esp
    Push(c, c.edx);  // 001CEC0D push edx
    W32(c.eax, c.esi);  // 001CEC0E mov [eax], esi
    CallAt(c, 0x001A2840, 0x001CEC15);  // 001CEC10 call 0x001A2840
    c.edi = R32(c.eax);  // 001CEC15 mov edi, [eax]
    c.eax = R32(c.esp + 0x54u);  // 001CEC17 mov eax, [esp+0x54]
    Push(c, c.eax);  // 001CEC1B push eax
    W32(c.esp + 0x34u, c.edi);  // 001CEC1C mov [esp+0x34], edi
    CallAt(c, 0x0011E4F0, 0x001CEC25);  // 001CEC20 call 0x0011E4F0
    c.eax = R32(c.esp + 0x24u);  // 001CEC25 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x1Cu);  // 001CEC29 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 001CEC2D add esp, 0x0C
    c.eax = c.eax - 1u;  // 001CEC30 dec eax
    if (int32_t(c.ecx) >= int32_t(c.eax)) goto loc_001CEC82;  // 001CEC33 jnl 0x001CEC82
    c.ecx = R32(c.esp + 0x14u);  // 001CEC35 mov ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.edi);  // 001CEC39 mov [esp+0x20], edi
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001CEC3D movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x24u, c.ecx);  // 001CEC43 mov [esp+0x24], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 001CEC4C jbe 0x001CEC55
        c.eax = 0x1u;  // 001CEC4E mov eax, 0x01
        goto loc_001CEC57;  // 001CEC53 jmp 0x001CEC57
    }
    c.eax = 0u;  // 001CEC55 xor eax, eax
loc_001CEC57:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001CEC57 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001CEC62 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001CEC82;  // 001CEC66 jnp 0x001CEC82
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 001CEC68 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4Cu);  // 001CEC6E subss xmm0, [esp+0x4C]
    Push(c, c.ecx);  // 001CEC74 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 001CEC75 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x001CEC7F);  // 001CEC7A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001CEC7F add esp, 0x04
loc_001CEC82:
    c.eax = R32(c.esp + 0x10u);  // 001CEC82 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x18u);  // 001CEC86 mov ecx, [esp+0x18]
    c.eax = c.eax + 1u;  // 001CEC8A inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 001CEC8D mov [esp+0x10], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_001CEB2D;  // 001CEC91 jl 0x001CEB2D
    goto loc_001CEDA6;  // 001CEC97 jmp 0x001CEDA6
loc_001CEC9C:
    W32(c.eax, c.esi);  // 001CEC9C mov [eax], esi
    CallAt(c, 0x001C98D0, 0x001CECA3);  // 001CEC9E call 0x001C98D0
    c.xmm[0] = X86Xmm{};  // 001CECA3 xorps xmm0, xmm0
    c.eax = c.esp;  // 001CECA6 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CECA8 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83ECA0u));  // 001CECAC movss xmm0, dword ptr [0x0083ECA0]
    W32(c.esp + 0x50u, c.esp);  // 001CECB4 mov [esp+0x50], esp
    Push(c, c.ecx);  // 001CECB8 push ecx
    c.eax = c.esp;  // 001CECB9 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 001CECBB mov [esp+0x54], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CECBF movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 001CECC3 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 001CECCB push ecx
    c.eax = c.esp;  // 001CECCC mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 001CECCE mov [esp+0x58], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001CECD2 movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 001CECD6 sub esp, 0x0C
    c.eax = 0x19714516u;  // 001CECD9 mov eax, 0x19714516
    c.edx = c.esp;  // 001CECDE mov edx, esp
    Push(c, c.eax);  // 001CECE0 push eax
    W32(c.edx, c.ebx);  // 001CECE1 mov [edx], ebx
    Push(c, c.ecx);  // 001CECE3 push ecx
    W32(c.edx + 0x4u, c.ebp);  // 001CECE4 mov [edx+0x04], ebp
    c.eax = c.esp;  // 001CECE7 mov eax, esp
    W32(c.edx + 0x8u, c.edi);  // 001CECE9 mov [edx+0x08], edi
    W32(c.esp + 0x6Cu, c.esp);  // 001CECEC mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 001CECF0 mov [eax], esi
    CallAt(c, 0x00183220, 0x001CECF7);  // 001CECF2 call 0x00183220
    Push(c, 0x3E4CCCCDu);  // 001CECF7 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001CED01);  // 001CECFC call 0x0011E4F0
    LoadSS(c, 0, R32(0x83EB20u));  // 001CED01 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[1] = X86Xmm{};  // 001CED09 xorps xmm1, xmm1
    c.esp = c.esp + 0x20u;  // 001CED0C add esp, 0x20
    c.eax = c.esp;  // 001CED0F mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 001CED11 mov [esp+0x50], esp
    Push(c, c.ecx);  // 001CED15 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001CED16 movss [eax], xmm0
    c.eax = c.esp;  // 001CED1A mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 001CED1C mov [esp+0x54], esp
    Push(c, c.ecx);  // 001CED20 push ecx
    W32(c.eax, c.xmm[1].u[0]);  // 001CED21 movss [eax], xmm1
    c.eax = c.esp;  // 001CED25 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 001CED27 mov [esp+0x58], esp
    c.esp = c.esp - 0xCu;  // 001CED2B sub esp, 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 001CED2E movss [eax], xmm0
    c.ecx = c.esp;  // 001CED32 mov ecx, esp
    W32(c.ecx, c.ebx);  // 001CED34 mov [ecx], ebx
    c.eax = 0x19714516u;  // 001CED36 mov eax, 0x19714516
    W32(c.ecx + 0x4u, c.ebp);  // 001CED3B mov [ecx+0x04], ebp
    Push(c, c.eax);  // 001CED3E push eax
    Push(c, c.ecx);  // 001CED3F push ecx
    c.eax = c.esp;  // 001CED40 mov eax, esp
    W32(c.ecx + 0x8u, c.edi);  // 001CED42 mov [ecx+0x08], edi
    W32(c.esp + 0x6Cu, c.esp);  // 001CED45 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 001CED49 mov [eax], esi
    CallAt(c, 0x00183220, 0x001CED50);  // 001CED4B call 0x00183220
    Push(c, 0x3F800000u);  // 001CED50 push 0x3F800000
    Push(c, c.esi);  // 001CED55 push esi
    CallAt(c, R32(0x92269Cu), 0x001CED5C);  // 001CED56 call [0x0092269C]
    c.esp = c.esp + 0x24u;  // 001CED5C add esp, 0x24
    c.eax = c.esp;  // 001CED5F mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 001CED61 mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 001CED65 mov [eax], esi
    CallAt(c, 0x001905D0, 0x001CED6C);  // 001CED67 call 0x001905D0
    c.edi = R32(c.eax);  // 001CED6C mov edi, [eax]
    c.eax = c.esp;  // 001CED6E mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 001CED70 mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 001CED74 mov [eax], esi
    CallAt(c, 0x001905D0, 0x001CED7B);  // 001CED76 call 0x001905D0
    c.edi = c.edi - 1u;  // 001CED7B dec edi
    W32(c.eax, c.edi);  // 001CED7C mov [eax], edi
    c.eax = c.esp;  // 001CED7E mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 001CED80 mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 001CED84 mov [eax], esi
    CallAt(c, 0x001957E0, 0x001CED8B);  // 001CED86 call 0x001957E0
    W32(c.esp + 0x50u, 0x3E800000u);  // 001CED8B mov dword ptr [esp+0x50], 0x3E800000
    c.edx = R32(c.esp + 0x50u);  // 001CED93 mov edx, [esp+0x50]
    Push(c, c.edx);  // 001CED97 push edx
    W32(c.eax, 0x1u);  // 001CED98 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011E4F0, 0x001CEDA3);  // 001CED9E call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 001CEDA3 add esp, 0x08
loc_001CEDA6:
    Push(c, c.esi);  // 001CEDA6 push esi
    CallAt(c, 0x0011DB20, 0x001CEDAC);  // 001CEDA7 call 0x0011DB20
    c.esi = c.eax;  // 001CEDAC mov esi, eax
    c.esp = c.esp + 0x4u;  // 001CEDAE add esp, 0x04
    if (c.esi == 0) {  // 001CEDB3 jnz 0x001CEDBA
        c.esi = 0x922E94u;  // 001CEDB5 mov esi, 0x922E94
    }
    Push(c, 0xB66101F1u);  // 001CEDBA push 0xB66101F1
    c.ecx = c.esi;  // 001CEDBF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001CEDC6);  // 001CEDC1 call 0x0011DB70
    if (c.eax == 0) {  // 001CEDC8 jnz 0x001CEDDC
        c.eax = R32(0x922EC0u);  // 001CEDCA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001CEDCF push eax
        Push(c, 0xB66101F1u);  // 001CEDD0 push 0xB66101F1
        c.ecx = c.esi;  // 001CEDD5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001CEDDC);  // 001CEDD7 call 0x0011EA10
    }
    c.edi = Pop(c);  // 001CEDDC pop edi
    c.esi = Pop(c);  // 001CEDDD pop esi
    c.ebp = Pop(c);  // 001CEDDE pop ebp
    W32(c.eax, 0x0u);  // 001CEDDF mov dword ptr [eax], 0x00
    c.ebx = Pop(c);  // 001CEDE5 pop ebx
    c.esp = c.esp + 0x38u;  // 001CEDE6 add esp, 0x38
    return Ret(c);  // 001CEDE9 ret
}

// BroLvl_oran_SetupEvent4Chains (001C4A80): script thread of oran's event 4: for each numbered chain of movers and of AI an origin spawned, its chain built, its thread started, then the update thread and the notify that all is ready
void BroLvl_oran_SetupEvent4Chains(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 001C4A80 push 0xFFFFFFFF
    Push(c, 0x37152Du);  // 001C4A82 push 0x37152D
    c.eax = R32(c.fs_base);  // 001C4A87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001C4A8D push eax
    W32(c.fs_base, c.esp);  // 001C4A8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 001C4A95 sub esp, 0x30
    Push(c, c.ebx);  // 001C4A98 push ebx
    Push(c, c.ebp);  // 001C4A99 push ebp
    Push(c, c.esi);  // 001C4A9A push esi
    Push(c, c.edi);  // 001C4A9B push edi
    c.eax = R32(0x922EF8u);  // 001C4A9C mov eax, [0x00922EF8]
    ua = c.eax;
    W32(c.esp + 0x48u, 0x1u);  // 001C4AA3 mov dword ptr [esp+0x48], 0x01
    if (ua != 0) {  // 001C4AAB jz 0x001C4AB2
        c.eax = c.eax + 0x4u;  // 001C4AAD add eax, 0x04
        goto loc_001C4AB4;  // 001C4AB0 jmp 0x001C4AB4
    }
    c.eax = 0u;  // 001C4AB2 xor eax, eax
loc_001C4AB4:
    c.eax = R32(c.eax);  // 001C4AB4 mov eax, [eax]
    Push(c, 0x11066C4u);  // 001C4AB6 push 0x11066C4
    Push(c, c.eax);  // 001C4ABB push eax
    CallAt(c, R32(0x9221A4u), 0x001C4AC2);  // 001C4ABC call [0x009221A4]
    Push(c, 0x0u);  // 001C4AC2 push 0x00
    CallAt(c, 0x0011E540, 0x001C4AC9);  // 001C4AC4 call 0x0011E540
    c.eax = R32(0x922EF8u);  // 001C4AC9 mov eax, [0x00922EF8]
    c.ecx = R32(c.eax + 0x94u);  // 001C4ACE mov ecx, [eax+0x94]
    c.edx = 0u;  // 001C4AD4 xor edx, edx
    c.esp = c.esp + 0xCu;  // 001C4AD6 add esp, 0x0C
    c.esi = 0u;  // 001C4AD9 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 001C4ADD setnle dl
    c.ecx = c.edx;  // 001C4AE0 mov ecx, edx
    if (c.ecx == 0) goto loc_001C4B3B;  // 001C4AE4 jz 0x001C4B3B
    goto loc_001C4AF0;  // 001C4AE6 jmp 0x001C4AF0
loc_001C4AF0:
    c.edi = c.eax + 0x8Cu;  // 001C4AF0 lea edi, [eax+0x8C]
    if (c.esi < R32(c.edi + 0x8u)) {  // 001C4AF9 jnb 0x001C4B02
        c.eax = R32(c.edi);  // 001C4AFB mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 001C4AFD lea eax, [eax+esi*4]
        goto loc_001C4B16;  // 001C4B00 jmp 0x001C4B16
    }
    c.eax = c.esi + 0x1u;  // 001C4B02 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 001C4B05 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 001C4B08 push ecx
    Push(c, c.eax);  // 001C4B09 push eax
    c.ecx = c.edi;  // 001C4B0A mov ecx, edi
    CallAt(c, 0x00015A90, 0x001C4B11);  // 001C4B0C call 0x00015A90
    c.edx = R32(c.edi);  // 001C4B11 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 001C4B13 lea eax, [edx+esi*4]
loc_001C4B16:
    c.eax = R32(c.eax);  // 001C4B16 mov eax, [eax]
    Push(c, c.eax);  // 001C4B18 push eax
    CallAt(c, R32(0x922540u), 0x001C4B1F);  // 001C4B19 call [0x00922540]
    c.eax = R32(0x922EF8u);  // 001C4B1F mov eax, [0x00922EF8]
    c.ecx = R32(c.eax + 0x94u);  // 001C4B24 mov ecx, [eax+0x94]
    c.esp = c.esp + 0x4u;  // 001C4B2A add esp, 0x04
    c.edx = 0u;  // 001C4B2D xor edx, edx
    c.esi = c.esi + 1u;  // 001C4B2F inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 001C4B32 setl dl
    c.ecx = c.edx;  // 001C4B35 mov ecx, edx
    if (c.ecx != 0) goto loc_001C4AF0;  // 001C4B39 jnz 0x001C4AF0
loc_001C4B3B:
    c.ecx = R32(c.eax + 0xA0u);  // 001C4B3B mov ecx, [eax+0xA0]
    c.edx = 0u;  // 001C4B41 xor edx, edx
    c.esi = 0u;  // 001C4B43 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 001C4B47 setnle dl
    c.ecx = c.edx;  // 001C4B4A mov ecx, edx
    if (c.ecx == 0) goto loc_001C4B9B;  // 001C4B4E jz 0x001C4B9B
loc_001C4B50:
    c.edi = c.eax + 0x98u;  // 001C4B50 lea edi, [eax+0x98]
    if (c.esi < R32(c.edi + 0x8u)) {  // 001C4B59 jnb 0x001C4B62
        c.eax = R32(c.edi);  // 001C4B5B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 001C4B5D lea eax, [eax+esi*4]
        goto loc_001C4B76;  // 001C4B60 jmp 0x001C4B76
    }
    c.eax = c.esi + 0x1u;  // 001C4B62 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 001C4B65 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 001C4B68 push ecx
    Push(c, c.eax);  // 001C4B69 push eax
    c.ecx = c.edi;  // 001C4B6A mov ecx, edi
    CallAt(c, 0x00015A90, 0x001C4B71);  // 001C4B6C call 0x00015A90
    c.edx = R32(c.edi);  // 001C4B71 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 001C4B73 lea eax, [edx+esi*4]
loc_001C4B76:
    c.eax = R32(c.eax);  // 001C4B76 mov eax, [eax]
    Push(c, c.eax);  // 001C4B78 push eax
    CallAt(c, R32(0x922540u), 0x001C4B7F);  // 001C4B79 call [0x00922540]
    c.eax = R32(0x922EF8u);  // 001C4B7F mov eax, [0x00922EF8]
    c.ecx = R32(c.eax + 0xA0u);  // 001C4B84 mov ecx, [eax+0xA0]
    c.esp = c.esp + 0x4u;  // 001C4B8A add esp, 0x04
    c.edx = 0u;  // 001C4B8D xor edx, edx
    c.esi = c.esi + 1u;  // 001C4B8F inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 001C4B92 setl dl
    c.ecx = c.edx;  // 001C4B95 mov ecx, edx
    if (c.ecx != 0) goto loc_001C4B50;  // 001C4B99 jnz 0x001C4B50
loc_001C4B9B:
    c.eax = c.eax + 0x8Cu;  // 001C4B9B add eax, 0x8C
    Push(c, 0x0u);  // 001C4BA0 push 0x00
    Push(c, 0x0u);  // 001C4BA2 push 0x00
    c.ecx = c.eax;  // 001C4BA4 mov ecx, eax
    CallAt(c, 0x00015A90, 0x001C4BAB);  // 001C4BA6 call 0x00015A90
    c.ecx = R32(0x922EF8u);  // 001C4BAB mov ecx, [0x00922EF8]
    Push(c, 0x0u);  // 001C4BB1 push 0x00
    c.ecx = c.ecx + 0x98u;  // 001C4BB3 add ecx, 0x98
    Push(c, 0x0u);  // 001C4BB9 push 0x00
    CallAt(c, 0x00015A90, 0x001C4BC0);  // 001C4BBB call 0x00015A90
    c.eax = R32(c.esp + 0x50u);  // 001C4BC0 mov eax, [esp+0x50]
    if (c.eax == 0) goto loc_001C4E1C;  // 001C4BC6 jz 0x001C4E1C
    Push(c, 0x82B1B8u);  // 001C4BCC push 0x82B1B8
    c.eax = c.esp + 0x54u;  // 001C4BD1 lea eax, [esp+0x54]
    Push(c, c.eax);  // 001C4BD5 push eax
    c.ecx = c.esp + 0x20u;  // 001C4BD6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 001C4BDA push ecx
    W32(c.esp + 0x30u, 0x0u);  // 001C4BDB mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011EEC0, 0x001C4BE8);  // 001C4BE3 call 0x0011EEC0
    Push(c, 0x0u);  // 001C4BE8 push 0x00
    Push(c, c.eax);  // 001C4BEA push eax
    c.edx = c.esp + 0x28u;  // 001C4BEB lea edx, [esp+0x28]
    Push(c, c.edx);  // 001C4BEF push edx
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 001C4BF0 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011B1C0, 0x001C4BFA);  // 001C4BF5 call 0x0011B1C0
    Push(c, 0x0u);  // 001C4BFA push 0x00
    Push(c, 0x0u);  // 001C4BFC push 0x00
    Push(c, 0x0u);  // 001C4BFE push 0x00
    Push(c, 0xD786B4Cu);  // 001C4C00 push 0xD786B4C
    Push(c, c.eax);  // 001C4C05 push eax
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 001C4C06 mov byte ptr [esp+0x74], 0x03
    CallAt(c, R32(0x9221C4u), 0x001C4C11);  // 001C4C0B call [0x009221C4]
    c.edi = c.eax;  // 001C4C11 mov edi, eax
    c.esp = c.esp + 0x2Cu;  // 001C4C13 add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 001C4C16 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.edi);  // 001C4C1A mov [esp+0x10], edi
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 001C4C1E mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x001C4C28);  // 001C4C23 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 001C4C28 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 001C4C2C mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x001C4C36);  // 001C4C31 call 0x0011D640
    Push(c, c.edi);  // 001C4C36 push edi
    CallAt(c, R32(0x922214u), 0x001C4C3D);  // 001C4C37 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001C4C3D add esp, 0x04
    if (c.eax == 0) goto loc_001C4E1C;  // 001C4C42 jz 0x001C4E1C
    goto loc_001C4C50;  // 001C4C48 jmp 0x001C4C50
loc_001C4C50:
    Push(c, 0x83AB88u);  // 001C4C50 push 0x83AB88
    c.ecx = c.esp + 0x20u;  // 001C4C55 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x001C4C5E);  // 001C4C59 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 001C4C5E xorps xmm0, xmm0
    Push(c, 0x0u);  // 001C4C61 push 0x00
    c.eax = c.esp + 0x38u;  // 001C4C63 lea eax, [esp+0x38]
    Push(c, c.eax);  // 001C4C67 push eax
    c.ecx = c.esp + 0x24u;  // 001C4C68 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 001C4C6C push ecx
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 001C4C6D mov byte ptr [esp+0x54], 0x04
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001C4C72 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001C4C78 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001C4C7E movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222F0u), 0x001C4C8A);  // 001C4C84 call [0x009222F0]
    c.esi = c.eax;  // 001C4C8A mov esi, eax
    c.esp = c.esp + 0xCu;  // 001C4C8C add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 001C4C8F lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.esi);  // 001C4C93 mov [esp+0x30], esi
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 001C4C97 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x001C4CA1);  // 001C4C9C call 0x0011D640
    c.edx = c.esp + 0x2Cu;  // 001C4CA1 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001C4CA5 push edx
    c.ecx = c.esp + 0x14u;  // 001C4CA6 lea ecx, [esp+0x14]
    CallAt(c, 0x00119EF0, 0x001C4CAF);  // 001C4CAA call 0x00119EF0
    Push(c, c.eax);  // 001C4CAF push eax
    Push(c, c.esi);  // 001C4CB0 push esi
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 001C4CB1 mov byte ptr [esp+0x50], 0x05
    CallAt(c, 0x0011DB20, 0x001C4CBB);  // 001C4CB6 call 0x0011DB20
    c.ebp = c.eax;  // 001C4CBB mov ebp, eax
    c.esp = c.esp + 0x4u;  // 001C4CBD add esp, 0x04
    if (c.ebp == 0) {  // 001C4CC2 jnz 0x001C4CC9
        c.ebp = 0x922E94u;  // 001C4CC4 mov ebp, 0x922E94
    }
    Push(c, 0x99CA82D7u);  // 001C4CC9 push 0x99CA82D7
    c.ecx = c.ebp;  // 001C4CCE mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x001C4CD5);  // 001C4CD0 call 0x0011DB70
    c.ebx = c.eax;  // 001C4CD5 mov ebx, eax
    if (c.ebx == 0) {  // 001C4CD9 jnz 0x001C4D1E
        Push(c, c.eax);  // 001C4CDB push eax
        c.ecx = c.esp + 0x30u;  // 001C4CDC lea ecx, [esp+0x30]
        CallAt(c, 0x0011D5D0, 0x001C4CE5);  // 001C4CE0 call 0x0011D5D0
        c.ecx = c.esp + 0x24u;  // 001C4CE5 lea ecx, [esp+0x24]
        W32(c.esp + 0x14u, c.ecx);  // 001C4CE9 mov [esp+0x14], ecx
        Push(c, c.eax);  // 001C4CED push eax
        W8(c.esp + 0x50u, uint8_t(0x7u));  // 001C4CEE mov byte ptr [esp+0x50], 0x07
        CallAt(c, 0x0011D5E0, 0x001C4CF8);  // 001C4CF3 call 0x0011D5E0
        c.edx = R32(c.esp + 0x24u);  // 001C4CF8 mov edx, [esp+0x24]
        Push(c, c.edx);  // 001C4CFC push edx
        Push(c, 0x99CA82D7u);  // 001C4CFD push 0x99CA82D7
        c.ecx = c.ebp;  // 001C4D02 mov ecx, ebp
        W8(c.esp + 0x54u, uint8_t(0x6u));  // 001C4D04 mov byte ptr [esp+0x54], 0x06
        CallAt(c, 0x0011EA10, 0x001C4D0E);  // 001C4D09 call 0x0011EA10
        c.ecx = c.esp + 0x2Cu;  // 001C4D0E lea ecx, [esp+0x2C]
        c.ebx = c.eax;  // 001C4D12 mov ebx, eax
        W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 001C4D14 mov byte ptr [esp+0x4C], 0x05
        CallAt(c, 0x0011D640, 0x001C4D1E);  // 001C4D19 call 0x0011D640
    }
    c.ecx = c.ebx;  // 001C4D1E mov ecx, ebx
    CallAt(c, 0x0011D600, 0x001C4D25);  // 001C4D20 call 0x0011D600
    c.ecx = c.esp + 0x2Cu;  // 001C4D25 lea ecx, [esp+0x2C]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 001C4D29 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x001C4D33);  // 001C4D2E call 0x0011D640
    Push(c, c.ecx);  // 001C4D33 push ecx
    c.eax = c.esp;  // 001C4D34 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001C4D36 mov [esp+0x14], esp
    W8(c.eax, uint8_t(0x1u));  // 001C4D3A mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 001C4D3D push ecx
    c.eax = c.esp;  // 001C4D3E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001C4D40 mov [esp+0x18], esp
    Push(c, c.ecx);  // 001C4D44 push ecx
    W32(c.eax, c.edi);  // 001C4D45 mov [eax], edi
    c.eax = c.esp;  // 001C4D47 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001C4D49 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 001C4D4D mov [eax], esi
    CallAt(c, 0x001B3250, 0x001C4D54);  // 001C4D4F call 0x001B3250
    Push(c, 0xCu);  // 001C4D54 push 0x0C
    CallAt(c, R32(0x922928u), 0x001C4D5C);  // 001C4D56 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 001C4D5C add esp, 0x10
    if (c.eax != 0) {  // 001C4D61 jz 0x001C4D75
        W32(c.eax, 0x7F5BA0u);  // 001C4D63 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B4130u);  // 001C4D69 mov dword ptr [eax+0x04], 0x1B4130
        W32(c.eax + 0x8u, c.esi);  // 001C4D70 mov [eax+0x08], esi
        goto loc_001C4D77;  // 001C4D73 jmp 0x001C4D77
    }
    c.eax = 0u;  // 001C4D75 xor eax, eax
loc_001C4D77:
    Push(c, 0x0u);  // 001C4D77 push 0x00
    Push(c, c.eax);  // 001C4D79 push eax
    Push(c, c.esi);  // 001C4D7A push esi
    Push(c, 0x0u);  // 001C4D7B push 0x00
    Push(c, 0x0u);  // 001C4D7D push 0x00
    Push(c, 0x0u);  // 001C4D7F push 0x00
    CallAt(c, R32(0x92216Cu), 0x001C4D87);  // 001C4D81 call [0x0092216C]
    c.ecx = R32(0x922EF8u);  // 001C4D87 mov ecx, [0x00922EF8]
    c.esp = c.esp + 0x18u;  // 001C4D8D add esp, 0x18
    c.eax = c.esp + 0x30u;  // 001C4D90 lea eax, [esp+0x30]
    Push(c, c.eax);  // 001C4D94 push eax
    c.ecx = c.ecx + 0x8Cu;  // 001C4D95 add ecx, 0x8C
    CallAt(c, 0x00015B50, 0x001C4DA0);  // 001C4D9B call 0x00015B50
    c.esi = R32(c.esp + 0x24u);  // 001C4DA0 mov esi, [esp+0x24]
    Push(c, 0x82B1B8u);  // 001C4DA4 push 0x82B1B8
    c.ecx = c.esp + 0x54u;  // 001C4DA9 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 001C4DAD push ecx
    c.edx = c.esp + 0x20u;  // 001C4DAE lea edx, [esp+0x20]
    c.esi = c.esi + 1u;  // 001C4DB2 inc esi
    Push(c, c.edx);  // 001C4DB3 push edx
    W32(c.esp + 0x30u, c.esi);  // 001C4DB4 mov [esp+0x30], esi
    CallAt(c, 0x0011EEC0, 0x001C4DBD);  // 001C4DB8 call 0x0011EEC0
    Push(c, c.esi);  // 001C4DBD push esi
    Push(c, c.eax);  // 001C4DBE push eax
    c.eax = c.esp + 0x28u;  // 001C4DBF lea eax, [esp+0x28]
    Push(c, c.eax);  // 001C4DC3 push eax
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 001C4DC4 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011B1C0, 0x001C4DCE);  // 001C4DC9 call 0x0011B1C0
    Push(c, 0x0u);  // 001C4DCE push 0x00
    Push(c, 0x0u);  // 001C4DD0 push 0x00
    Push(c, 0x0u);  // 001C4DD2 push 0x00
    Push(c, 0xD786B4Cu);  // 001C4DD4 push 0xD786B4C
    Push(c, c.eax);  // 001C4DD9 push eax
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 001C4DDA mov byte ptr [esp+0x74], 0x03
    CallAt(c, R32(0x9221C4u), 0x001C4DE5);  // 001C4DDF call [0x009221C4]
    c.edi = c.eax;  // 001C4DE5 mov edi, eax
    c.esp = c.esp + 0x2Cu;  // 001C4DE7 add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 001C4DEA lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.edi);  // 001C4DEE mov [esp+0x10], edi
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 001C4DF2 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x001C4DFC);  // 001C4DF7 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 001C4DFC lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 001C4E00 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x001C4E0A);  // 001C4E05 call 0x0011D640
    Push(c, c.edi);  // 001C4E0A push edi
    CallAt(c, R32(0x922214u), 0x001C4E11);  // 001C4E0B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001C4E11 add esp, 0x04
    if (c.eax != 0) goto loc_001C4C50;  // 001C4E16 jnz 0x001C4C50
loc_001C4E1C:
    c.eax = R32(c.esp + 0x54u);  // 001C4E1C mov eax, [esp+0x54]
    if (c.eax == 0) goto loc_001C50EF;  // 001C4E22 jz 0x001C50EF
    Push(c, 0x82B1B8u);  // 001C4E28 push 0x82B1B8
    c.ecx = c.esp + 0x58u;  // 001C4E2D lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 001C4E31 push ecx
    c.edx = c.esp + 0x1Cu;  // 001C4E32 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001C4E36 push edx
    W32(c.esp + 0x28u, 0x0u);  // 001C4E37 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EEC0, 0x001C4E44);  // 001C4E3F call 0x0011EEC0
    Push(c, 0x0u);  // 001C4E44 push 0x00
    Push(c, c.eax);  // 001C4E46 push eax
    c.eax = c.esp + 0x2Cu;  // 001C4E47 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 001C4E4B push eax
    W8(c.esp + 0x60u, uint8_t(0x9u));  // 001C4E4C mov byte ptr [esp+0x60], 0x09
    CallAt(c, 0x0011B1C0, 0x001C4E56);  // 001C4E51 call 0x0011B1C0
    Push(c, 0x0u);  // 001C4E56 push 0x00
    Push(c, 0x0u);  // 001C4E58 push 0x00
    Push(c, 0x0u);  // 001C4E5A push 0x00
    Push(c, 0xD786B4Cu);  // 001C4E5C push 0xD786B4C
    Push(c, c.eax);  // 001C4E61 push eax
    W8(c.esp + 0x74u, uint8_t(0xAu));  // 001C4E62 mov byte ptr [esp+0x74], 0x0A
    CallAt(c, R32(0x9221C4u), 0x001C4E6D);  // 001C4E67 call [0x009221C4]
    c.esi = c.eax;  // 001C4E6D mov esi, eax
    c.esp = c.esp + 0x2Cu;  // 001C4E6F add esp, 0x2C
    c.ecx = c.esp + 0x18u;  // 001C4E72 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.esi);  // 001C4E76 mov [esp+0x10], esi
    W8(c.esp + 0x48u, uint8_t(0x9u));  // 001C4E7A mov byte ptr [esp+0x48], 0x09
    CallAt(c, 0x0011D640, 0x001C4E84);  // 001C4E7F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 001C4E84 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 001C4E88 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x001C4E92);  // 001C4E8D call 0x0011D640
    Push(c, c.esi);  // 001C4E92 push esi
    CallAt(c, R32(0x922214u), 0x001C4E99);  // 001C4E93 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001C4E99 add esp, 0x04
    if (c.eax == 0) goto loc_001C50EF;  // 001C4E9E jz 0x001C50EF
    goto loc_001C4EB0;  // 001C4EA4 jmp 0x001C4EB0
loc_001C4EB0:
    Push(c, 0x83AB88u);  // 001C4EB0 push 0x83AB88
    c.ecx = c.esp + 0x28u;  // 001C4EB5 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x001C4EBE);  // 001C4EB9 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 001C4EBE xorps xmm0, xmm0
    Push(c, 0x0u);  // 001C4EC1 push 0x00
    c.ecx = c.esp + 0x38u;  // 001C4EC3 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 001C4EC7 push ecx
    c.edx = c.esp + 0x2Cu;  // 001C4EC8 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001C4ECC push edx
    W8(c.esp + 0x54u, uint8_t(0xBu));  // 001C4ECD mov byte ptr [esp+0x54], 0x0B
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001C4ED2 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001C4ED8 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001C4EDE movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222F0u), 0x001C4EEA);  // 001C4EE4 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 001C4EEA add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 001C4EED lea ecx, [esp+0x24]
    c.ebx = c.eax;  // 001C4EF1 mov ebx, eax
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 001C4EF3 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x001C4EFD);  // 001C4EF8 call 0x0011D640
    c.eax = c.esp + 0x2Cu;  // 001C4EFD lea eax, [esp+0x2C]
    Push(c, c.eax);  // 001C4F01 push eax
    c.ecx = c.esp + 0x14u;  // 001C4F02 lea ecx, [esp+0x14]
    CallAt(c, 0x00119EF0, 0x001C4F0B);  // 001C4F06 call 0x00119EF0
    Push(c, c.eax);  // 001C4F0B push eax
    Push(c, c.ebx);  // 001C4F0C push ebx
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 001C4F0D mov byte ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011DB20, 0x001C4F17);  // 001C4F12 call 0x0011DB20
    c.edi = c.eax;  // 001C4F17 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001C4F19 add esp, 0x04
    if (c.edi == 0) {  // 001C4F1E jnz 0x001C4F25
        c.edi = 0x922E94u;  // 001C4F20 mov edi, 0x922E94
    }
    Push(c, 0x99CA82D7u);  // 001C4F25 push 0x99CA82D7
    c.ecx = c.edi;  // 001C4F2A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001C4F31);  // 001C4F2C call 0x0011DB70
    c.ebp = c.eax;  // 001C4F31 mov ebp, eax
    if (c.ebp == 0) {  // 001C4F35 jnz 0x001C4F7A
        Push(c, c.eax);  // 001C4F37 push eax
        c.ecx = c.esp + 0x38u;  // 001C4F38 lea ecx, [esp+0x38]
        CallAt(c, 0x0011D5D0, 0x001C4F41);  // 001C4F3C call 0x0011D5D0
        c.ecx = c.esp + 0x24u;  // 001C4F41 lea ecx, [esp+0x24]
        W32(c.esp + 0x2Cu, c.ecx);  // 001C4F45 mov [esp+0x2C], ecx
        Push(c, c.eax);  // 001C4F49 push eax
        W8(c.esp + 0x50u, uint8_t(0xEu));  // 001C4F4A mov byte ptr [esp+0x50], 0x0E
        CallAt(c, 0x0011D5E0, 0x001C4F54);  // 001C4F4F call 0x0011D5E0
        c.edx = R32(c.esp + 0x24u);  // 001C4F54 mov edx, [esp+0x24]
        Push(c, c.edx);  // 001C4F58 push edx
        Push(c, 0x99CA82D7u);  // 001C4F59 push 0x99CA82D7
        c.ecx = c.edi;  // 001C4F5E mov ecx, edi
        W8(c.esp + 0x54u, uint8_t(0xDu));  // 001C4F60 mov byte ptr [esp+0x54], 0x0D
        CallAt(c, 0x0011EA10, 0x001C4F6A);  // 001C4F65 call 0x0011EA10
        c.ecx = c.esp + 0x34u;  // 001C4F6A lea ecx, [esp+0x34]
        c.ebp = c.eax;  // 001C4F6E mov ebp, eax
        W8(c.esp + 0x4Cu, uint8_t(0xCu));  // 001C4F70 mov byte ptr [esp+0x4C], 0x0C
        CallAt(c, 0x0011D640, 0x001C4F7A);  // 001C4F75 call 0x0011D640
    }
    c.ecx = c.ebp;  // 001C4F7A mov ecx, ebp
    CallAt(c, 0x0011D600, 0x001C4F81);  // 001C4F7C call 0x0011D600
    c.ecx = c.esp + 0x2Cu;  // 001C4F81 lea ecx, [esp+0x2C]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 001C4F85 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x001C4F8F);  // 001C4F8A call 0x0011D640
    Push(c, c.ecx);  // 001C4F8F push ecx
    c.eax = c.esp;  // 001C4F90 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001C4F92 mov [esp+0x2C], esp
    W8(c.eax, uint8_t(0x0u));  // 001C4F96 mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 001C4F99 push ecx
    c.eax = c.esp;  // 001C4F9A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001C4F9C mov [esp+0x30], esp
    Push(c, c.ecx);  // 001C4FA0 push ecx
    W32(c.eax, c.esi);  // 001C4FA1 mov [eax], esi
    c.eax = c.esp;  // 001C4FA3 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001C4FA5 mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 001C4FA9 mov [eax], ebx
    CallAt(c, 0x001B3250, 0x001C4FB0);  // 001C4FAB call 0x001B3250
    Push(c, 0xCu);  // 001C4FB0 push 0x0C
    CallAt(c, R32(0x922928u), 0x001C4FB8);  // 001C4FB2 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 001C4FB8 add esp, 0x10
    if (c.eax != 0) {  // 001C4FBD jz 0x001C4FD1
        W32(c.eax, 0x7F5BA0u);  // 001C4FBF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1BC7C0u);  // 001C4FC5 mov dword ptr [eax+0x04], 0x1BC7C0
        W32(c.eax + 0x8u, c.ebx);  // 001C4FCC mov [eax+0x08], ebx
        goto loc_001C4FD3;  // 001C4FCF jmp 0x001C4FD3
    }
    c.eax = 0u;  // 001C4FD1 xor eax, eax
loc_001C4FD3:
    Push(c, 0x0u);  // 001C4FD3 push 0x00
    Push(c, c.eax);  // 001C4FD5 push eax
    Push(c, c.ebx);  // 001C4FD6 push ebx
    Push(c, 0x0u);  // 001C4FD7 push 0x00
    Push(c, 0x0u);  // 001C4FD9 push 0x00
    Push(c, 0x0u);  // 001C4FDB push 0x00
    CallAt(c, R32(0x92216Cu), 0x001C4FE3);  // 001C4FDD call [0x0092216C]
    c.esi = R32(0x922EF8u);  // 001C4FE3 mov esi, [0x00922EF8]
    c.eax = R32(c.esi + 0xA0u);  // 001C4FE9 mov eax, [esi+0xA0]
    c.ecx = R32(c.esi + 0x9Cu);  // 001C4FEF mov ecx, [esi+0x9C]
    c.esi = c.esi + 0x98u;  // 001C4FF5 add esi, 0x98
    c.esp = c.esp + 0x18u;  // 001C4FFB add esp, 0x18
    if (c.eax < c.ecx) goto loc_001C5068;  // 001C5000 jb 0x001C5068
    c.eax = c.eax + 0x4u;  // 001C5002 add eax, 0x04
    c.ebp = c.eax * 4;  // 001C5005 lea ebp, [eax*4]
    Push(c, 0x4u);  // 001C500C push 0x04
    Push(c, c.ebp);  // 001C500E push ebp
    W32(c.esp + 0x30u, c.eax);  // 001C500F mov [esp+0x30], eax
    CallAt(c, 0x002FB3D0, 0x001C5018);  // 001C5013 call 0x002FB3D0
    c.edi = c.eax;  // 001C5018 mov edi, eax
    c.ebp = c.ebp + c.edi;  // 001C501A add ebp, edi
    c.esp = c.esp + 0x8u;  // 001C501C add esp, 0x08
    if (c.edi == c.ebp) goto loc_001C5034;  // 001C5021 jz 0x001C5034
loc_001C5023:
    if (c.eax != 0) {  // 001C5025 jz 0x001C502D
        W32(c.eax, 0x0u);  // 001C5027 mov dword ptr [eax], 0x00
    }
    c.eax = c.eax + 0x4u;  // 001C502D add eax, 0x04
    if (c.eax != c.ebp) goto loc_001C5023;  // 001C5032 jnz 0x001C5023
loc_001C5034:
    c.ecx = R32(c.esi + 0x8u);  // 001C5034 mov ecx, [esi+0x08]
    c.eax = 0u;  // 001C5037 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_001C5050;  // 001C503B jbe 0x001C5050
    c.ecx = c.ecx;  // 001C503D lea ecx, [ecx]
loc_001C5040:
    c.ecx = R32(c.esi);  // 001C5040 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 001C5042 mov edx, [ecx+eax*4]
    W32(c.edi + c.eax * 4, c.edx);  // 001C5045 mov [edi+eax*4], edx
    c.ecx = R32(c.esi + 0x8u);  // 001C5048 mov ecx, [esi+0x08]
    c.eax = c.eax + 1u;  // 001C504B inc eax
    if (c.eax < c.ecx) goto loc_001C5040;  // 001C504E jb 0x001C5040
loc_001C5050:
    c.eax = R32(c.esi);  // 001C5050 mov eax, [esi]
    if (c.eax != 0) {  // 001C5054 jz 0x001C505F
        Push(c, c.eax);  // 001C5056 push eax
        CallAt(c, 0x002F5E10, 0x001C505C);  // 001C5057 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001C505C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 001C505F mov eax, [esp+0x28]
    W32(c.esi, c.edi);  // 001C5063 mov [esi], edi
    W32(c.esi + 0x4u, c.eax);  // 001C5065 mov [esi+0x04], eax
loc_001C5068:
    c.ecx = R32(c.esi + 0x8u);  // 001C5068 mov ecx, [esi+0x08]
    c.edx = R32(c.esi);  // 001C506B mov edx, [esi]
    W32(c.edx + c.ecx * 4, c.ebx);  // 001C506D mov [edx+ecx*4], ebx
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 001C5070 inc [esi+0x08]
    c.esi = R32(c.esp + 0x1Cu);  // 001C5073 mov esi, [esp+0x1C]
    Push(c, 0x82B1B8u);  // 001C5077 push 0x82B1B8
    c.eax = c.esp + 0x58u;  // 001C507C lea eax, [esp+0x58]
    Push(c, c.eax);  // 001C5080 push eax
    c.ecx = c.esp + 0x1Cu;  // 001C5081 lea ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 001C5085 inc esi
    Push(c, c.ecx);  // 001C5086 push ecx
    W32(c.esp + 0x28u, c.esi);  // 001C5087 mov [esp+0x28], esi
    CallAt(c, 0x0011EEC0, 0x001C5090);  // 001C508B call 0x0011EEC0
    Push(c, c.esi);  // 001C5090 push esi
    Push(c, c.eax);  // 001C5091 push eax
    c.edx = c.esp + 0x2Cu;  // 001C5092 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001C5096 push edx
    W8(c.esp + 0x60u, uint8_t(0x9u));  // 001C5097 mov byte ptr [esp+0x60], 0x09
    CallAt(c, 0x0011B1C0, 0x001C50A1);  // 001C509C call 0x0011B1C0
    Push(c, 0x0u);  // 001C50A1 push 0x00
    Push(c, 0x0u);  // 001C50A3 push 0x00
    Push(c, 0x0u);  // 001C50A5 push 0x00
    Push(c, 0xD786B4Cu);  // 001C50A7 push 0xD786B4C
    Push(c, c.eax);  // 001C50AC push eax
    W8(c.esp + 0x74u, uint8_t(0xAu));  // 001C50AD mov byte ptr [esp+0x74], 0x0A
    CallAt(c, R32(0x9221C4u), 0x001C50B8);  // 001C50B2 call [0x009221C4]
    c.esi = c.eax;  // 001C50B8 mov esi, eax
    c.esp = c.esp + 0x2Cu;  // 001C50BA add esp, 0x2C
    c.ecx = c.esp + 0x18u;  // 001C50BD lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.esi);  // 001C50C1 mov [esp+0x10], esi
    W8(c.esp + 0x48u, uint8_t(0x9u));  // 001C50C5 mov byte ptr [esp+0x48], 0x09
    CallAt(c, 0x0011D640, 0x001C50CF);  // 001C50CA call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 001C50CF lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 001C50D3 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x001C50DD);  // 001C50D8 call 0x0011D640
    Push(c, c.esi);  // 001C50DD push esi
    CallAt(c, R32(0x922214u), 0x001C50E4);  // 001C50DE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001C50E4 add esp, 0x04
    if (c.eax != 0) goto loc_001C4EB0;  // 001C50E9 jnz 0x001C4EB0
loc_001C50EF:
    c.eax = R32(0x922EF8u);  // 001C50EF mov eax, [0x00922EF8]
    W8(c.eax + 0x15Cu, uint8_t(0x1u));  // 001C50F4 mov byte ptr [eax+0x15C], 0x01
    c.eax = R32(0x922EF8u);  // 001C50FB mov eax, [0x00922EF8]
    if (c.eax != 0) {  // 001C5102 jz 0x001C5109
        c.eax = c.eax + 0x4u;  // 001C5104 add eax, 0x04
        goto loc_001C510B;  // 001C5107 jmp 0x001C510B
    }
    c.eax = 0u;  // 001C5109 xor eax, eax
loc_001C510B:
    c.esi = R32(c.eax);  // 001C510B mov esi, [eax]
    Push(c, 0xCu);  // 001C510D push 0x0C
    CallAt(c, R32(0x922928u), 0x001C5115);  // 001C510F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001C5115 add esp, 0x04
    if (c.eax != 0) {  // 001C511A jz 0x001C512E
        W32(c.eax, 0x7F5BA0u);  // 001C511C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B3990u);  // 001C5122 mov dword ptr [eax+0x04], 0x1B3990
        W32(c.eax + 0x8u, c.esi);  // 001C5129 mov [eax+0x08], esi
        goto loc_001C5130;  // 001C512C jmp 0x001C5130
    }
    c.eax = 0u;  // 001C512E xor eax, eax
loc_001C5130:
    Push(c, 0x0u);  // 001C5130 push 0x00
    Push(c, c.eax);  // 001C5132 push eax
    Push(c, c.esi);  // 001C5133 push esi
    Push(c, 0x0u);  // 001C5134 push 0x00
    Push(c, 0x0u);  // 001C5136 push 0x00
    Push(c, 0x0u);  // 001C5138 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001C5140);  // 001C513A call [0x0092216C]
    c.eax = R32(0x922EF8u);  // 001C5140 mov eax, [0x00922EF8]
    c.esp = c.esp + 0x18u;  // 001C5145 add esp, 0x18
    if (c.eax != 0) {  // 001C514A jz 0x001C5151
        c.eax = c.eax + 0x4u;  // 001C514C add eax, 0x04
        goto loc_001C5153;  // 001C514F jmp 0x001C5153
    }
    c.eax = 0u;  // 001C5151 xor eax, eax
loc_001C5153:
    c.eax = R32(c.eax);  // 001C5153 mov eax, [eax]
    Push(c, 0x492F14BCu);  // 001C5155 push 0x492F14BC
    Push(c, c.eax);  // 001C515A push eax
    CallAt(c, R32(0x9221A4u), 0x001C5161);  // 001C515B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001C5161 add esp, 0x08
    c.ecx = c.esp + 0x50u;  // 001C5164 lea ecx, [esp+0x50]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 001C5168 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x001C5172);  // 001C516D call 0x0011D640
    c.ecx = c.esp + 0x54u;  // 001C5172 lea ecx, [esp+0x54]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 001C5176 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001C5183);  // 001C517E call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 001C5183 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 001C5187 pop edi
    c.esi = Pop(c);  // 001C5188 pop esi
    c.ebp = Pop(c);  // 001C5189 pop ebp
    W32(c.fs_base, c.ecx);  // 001C518A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001C5191 pop ebx
    c.esp = c.esp + 0x3Cu;  // 001C5192 add esp, 0x3C
    return Ret(c);  // 001C5195 ret
}

// Bro_combat__MeleeCombat (001DD8D0): script thread of a hand to hand fight: the charge, the pair linked, the blow's anim by both stances and by chance with its note tracks, until the enemy is dead or gone; then unlinked and back to combat
void Bro_combat__MeleeCombat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001DD8D0 push 0xFFFFFFFF
    Push(c, 0x371DA7u);  // 001DD8D2 push 0x371DA7
    c.eax = R32(c.fs_base);  // 001DD8D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001DD8DD push eax
    W32(c.fs_base, c.esp);  // 001DD8DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 001DD8E5 sub esp, 0x40
    Push(c, c.ebx);  // 001DD8E8 push ebx
    Push(c, c.ebp);  // 001DD8E9 push ebp
    Push(c, c.esi);  // 001DD8EA push esi
    Push(c, c.edi);  // 001DD8EB push edi
    c.esi = R32(c.esp + 0x60u);  // 001DD8EC mov esi, [esp+0x60]
    Push(c, 0x7B4E7F7u);  // 001DD8F0 push 0x7B4E7F7
    Push(c, c.esi);  // 001DD8F5 push esi
    W32(c.esp + 0x60u, 0x0u);  // 001DD8F6 mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x922188u), 0x001DD904);  // 001DD8FE call [0x00922188]
    Push(c, c.esi);  // 001DD904 push esi
    CallAt(c, R32(0x922690u), 0x001DD90B);  // 001DD905 call [0x00922690]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001DD90B fstp st0
    c.esp = c.esp + 0xCu;  // 001DD90D add esp, 0x0C
    Push(c, 0x826DC8u);  // 001DD910 push 0x826DC8
    c.ecx = c.esp + 0x24u;  // 001DD915 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001DD91E);  // 001DD919 call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 001DD91E lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x001DD927);  // 001DD922 call 0x0011D640
    Push(c, 0x826DA0u);  // 001DD927 push 0x826DA0
    c.ecx = c.esp + 0x24u;  // 001DD92C lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001DD935);  // 001DD930 call 0x0011EB50
    c.eax = c.esp + 0x30u;  // 001DD935 lea eax, [esp+0x30]
    Push(c, c.esi);  // 001DD939 push esi
    Push(c, c.eax);  // 001DD93A push eax
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 001DD93B mov byte ptr [esp+0x60], 0x01
    CallAt(c, R32(0x922E00u), 0x001DD946);  // 001DD940 call [0x00922E00]
    c.eax = R32(c.eax);  // 001DD946 mov eax, [eax]
    Push(c, c.eax);  // 001DD948 push eax
    CallAt(c, R32(0x922210u), 0x001DD94F);  // 001DD949 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 001DD94F add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 001DD952 lea ecx, [esp+0x20]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 001DD956 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x001DD960);  // 001DD95B call 0x0011D640
    Push(c, 0x826C88u);  // 001DD960 push 0x826C88
    c.ecx = c.esp + 0x24u;  // 001DD965 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001DD96E);  // 001DD969 call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 001DD96E lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x001DD977);  // 001DD972 call 0x0011D640
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 001DD977 mov byte ptr [esp+0x20], 0x00
    c.esp = c.esp;  // 001DD97C lea esp, [esp]
loc_001DD980:
    Push(c, c.ecx);  // 001DD980 push ecx
    c.eax = c.esp;  // 001DD981 mov eax, esp
    c.ecx = c.esp + 0x1Eu;  // 001DD983 lea ecx, [esp+0x1E]
    W32(c.esp + 0x2Cu, c.esp);  // 001DD987 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 001DD98B push ecx
    W32(c.eax, c.esi);  // 001DD98C mov [eax], esi
    CallAt(c, 0x001CDB60, 0x001DD993);  // 001DD98E call 0x001CDB60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DD993 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001DD995 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001DDF44;  // 001DD99A jz 0x001DDF44
    Push(c, c.ecx);  // 001DD9A0 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 001DD9A1 mov [esp+0x2C], esp
    c.edi = c.esp;  // 001DD9A5 mov edi, esp
    c.edx = c.esp + 0x38u;  // 001DD9A7 lea edx, [esp+0x38]
    Push(c, c.esi);  // 001DD9AB push esi
    Push(c, c.edx);  // 001DD9AC push edx
    CallAt(c, R32(0x922E00u), 0x001DD9B3);  // 001DD9AD call [0x00922E00]
    c.eax = R32(c.eax);  // 001DD9B3 mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 001DD9B5 add esp, 0x04
    W32(c.edi, c.eax);  // 001DD9B8 mov [edi], eax
    c.eax = c.esp;  // 001DD9BA mov eax, esp
    c.ecx = c.esp + 0x23u;  // 001DD9BC lea ecx, [esp+0x23]
    W32(c.esp + 0x30u, c.esp);  // 001DD9C0 mov [esp+0x30], esp
    Push(c, c.ecx);  // 001DD9C4 push ecx
    W32(c.eax, c.esi);  // 001DD9C5 mov [eax], esi
    CallAt(c, 0x001B2C80, 0x001DD9CC);  // 001DD9C7 call 0x001B2C80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DD9CC mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 001DD9CE add esp, 0x0C
    if ((c.ecx & 0xFF) != 0) {  // 001DD9D3 jz 0x001DDA06
        Push(c, c.ecx);  // 001DD9D5 push ecx
        W32(c.esp + 0x2Cu, c.esp);  // 001DD9D6 mov [esp+0x2C], esp
        c.edi = c.esp;  // 001DD9DA mov edi, esp
        c.edx = c.esp + 0x3Cu;  // 001DD9DC lea edx, [esp+0x3C]
        Push(c, c.esi);  // 001DD9E0 push esi
        Push(c, c.edx);  // 001DD9E1 push edx
        CallAt(c, R32(0x922E00u), 0x001DD9E8);  // 001DD9E2 call [0x00922E00]
        c.eax = R32(c.eax);  // 001DD9E8 mov eax, [eax]
        c.esp = c.esp + 0x4u;  // 001DD9EA add esp, 0x04
        W32(c.edi, c.eax);  // 001DD9ED mov [edi], eax
        c.eax = c.esp;  // 001DD9EF mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 001DD9F1 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 001DD9F5 mov [eax], esi
        CallAt(c, 0x001A19A0, 0x001DD9FC);  // 001DD9F7 call 0x001A19A0
        c.esp = c.esp + 0x8u;  // 001DD9FC add esp, 0x08
        W8(c.esp + 0x20u, uint8_t(0x1u));  // 001DD9FF mov byte ptr [esp+0x20], 0x01
        goto loc_001DDA0B;  // 001DDA04 jmp 0x001DDA0B
    }
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 001DDA06 mov byte ptr [esp+0x20], 0x00
loc_001DDA0B:
    Push(c, 0xCu);  // 001DDA0B push 0x0C
    CallAt(c, R32(0x922928u), 0x001DDA13);  // 001DDA0D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001DDA13 add esp, 0x04
    if (c.eax != 0) {  // 001DDA18 jz 0x001DDA2C
        W32(c.eax, 0x7F5BA0u);  // 001DDA1A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1BFE70u);  // 001DDA20 mov dword ptr [eax+0x04], 0x1BFE70
        W32(c.eax + 0x8u, c.esi);  // 001DDA27 mov [eax+0x08], esi
        goto loc_001DDA2E;  // 001DDA2A jmp 0x001DDA2E
    }
    c.eax = 0u;  // 001DDA2C xor eax, eax
loc_001DDA2E:
    Push(c, 0x0u);  // 001DDA2E push 0x00
    Push(c, c.eax);  // 001DDA30 push eax
    Push(c, c.esi);  // 001DDA31 push esi
    Push(c, 0x0u);  // 001DDA32 push 0x00
    Push(c, 0x0u);  // 001DDA34 push 0x00
    Push(c, 0x0u);  // 001DDA36 push 0x00
    CallAt(c, R32(0x922168u), 0x001DDA3E);  // 001DDA38 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001DDA3E add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x001DDA47);  // 001DDA41 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001DDA49 jz 0x001DDA55
        Push(c, 0x0u);  // 001DDA4B push 0x00
        CallAt(c, 0x0011E540, 0x001DDA52);  // 001DDA4D call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001DDA52 add esp, 0x04
    }
    Push(c, c.esi);  // 001DDA55 push esi
    CallAt(c, 0x0011DB20, 0x001DDA5B);  // 001DDA56 call 0x0011DB20
    c.edi = c.eax;  // 001DDA5B mov edi, eax
    c.esp = c.esp + 0x4u;  // 001DDA5D add esp, 0x04
    if (c.edi == 0) {  // 001DDA62 jnz 0x001DDA69
        c.edi = 0x922E94u;  // 001DDA64 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001DDA69 push 0xCCEE5C1
    c.ecx = c.edi;  // 001DDA6E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001DDA75);  // 001DDA70 call 0x0011DB70
    if (c.eax == 0) {  // 001DDA77 jnz 0x001DDA8B
        c.eax = R32(0x922EB4u);  // 001DDA79 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001DDA7E push eax
        Push(c, 0xCCEE5C1u);  // 001DDA7F push 0xCCEE5C1
        c.ecx = c.edi;  // 001DDA84 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001DDA8B);  // 001DDA86 call 0x0011EA10
    }
    if (R32(c.eax) != 0x1C6CEu) goto loc_001DDAB7;  // 001DDA91 jnz 0x001DDAB7
    Push(c, c.esi);  // 001DDA93 push esi
    CallAt(c, R32(0x922DC0u), 0x001DDA9A);  // 001DDA94 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001DDA9A add esp, 0x04
    if (c.eax != 0x70B89A4u) goto loc_001DDAB7;  // 001DDAA2 jnz 0x001DDAB7
    Push(c, c.ecx);  // 001DDAA4 push ecx
    c.eax = c.esp;  // 001DDAA5 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DDAA7 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001DDAAB mov [eax], esi
    CallAt(c, 0x001C7AD0, 0x001DDAB2);  // 001DDAAD call 0x001C7AD0
    c.esp = c.esp + 0x4u;  // 001DDAB2 add esp, 0x04
    goto loc_001DDAD4;  // 001DDAB5 jmp 0x001DDAD4
loc_001DDAB7:
    c.eax = 0x385D90u;  // 001DDAB7 mov eax, 0x385D90
    Push(c, c.eax);  // 001DDABC push eax
    c.ecx = 0x70B89A4u;  // 001DDABD mov ecx, 0x70B89A4
    Push(c, c.ecx);  // 001DDAC2 push ecx
    Push(c, c.ecx);  // 001DDAC3 push ecx
    c.eax = c.esp;  // 001DDAC4 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001DDAC6 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001DDACA mov [eax], esi
    CallAt(c, 0x001A00C0, 0x001DDAD1);  // 001DDACC call 0x001A00C0
    c.esp = c.esp + 0xCu;  // 001DDAD1 add esp, 0x0C
loc_001DDAD4:
    Push(c, 0x826D90u);  // 001DDAD4 push 0x826D90
    c.ecx = c.esp + 0x28u;  // 001DDAD9 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x001DDAE2);  // 001DDADD call 0x0011EB50
    Push(c, c.esi);  // 001DDAE2 push esi
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 001DDAE3 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011DB20, 0x001DDAED);  // 001DDAE8 call 0x0011DB20
    c.edi = c.eax;  // 001DDAED mov edi, eax
    c.esp = c.esp + 0x4u;  // 001DDAEF add esp, 0x04
    if (c.edi == 0) {  // 001DDAF4 jnz 0x001DDAFB
        c.edi = 0x922E94u;  // 001DDAF6 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001DDAFB push 0xCCEE5C1
    c.ecx = c.edi;  // 001DDB00 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001DDB07);  // 001DDB02 call 0x0011DB70
    if (c.eax == 0) {  // 001DDB09 jnz 0x001DDB1D
        c.eax = R32(0x922EB4u);  // 001DDB0B mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001DDB10 push eax
        Push(c, 0xCCEE5C1u);  // 001DDB11 push 0xCCEE5C1
        c.ecx = c.edi;  // 001DDB16 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001DDB1D);  // 001DDB18 call 0x0011EA10
    }
    c.ecx = c.esp + 0x24u;  // 001DDB1D lea ecx, [esp+0x24]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 001DDB21 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x001DDB2B);  // 001DDB26 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 001DDB2B lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 001DDB2F push esi
    Push(c, c.ecx);  // 001DDB30 push ecx
    CallAt(c, R32(0x922E00u), 0x001DDB37);  // 001DDB31 call [0x00922E00]
    c.eax = R32(c.eax);  // 001DDB37 mov eax, [eax]
    Push(c, c.eax);  // 001DDB39 push eax
    CallAt(c, R32(0x922210u), 0x001DDB40);  // 001DDB3A call [0x00922210]
    c.esp = c.esp + 0xCu;  // 001DDB40 add esp, 0x0C
    if (c.eax == 0) goto loc_001DDF44;  // 001DDB45 jz 0x001DDF44
    Push(c, c.ecx);  // 001DDB4B push ecx
    c.ecx = c.esp;  // 001DDB4C mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DDB4E mov [esp+0x2C], esp
    Push(c, 0x8267C0u);  // 001DDB52 push 0x8267C0
    CallAt(c, 0x0011EB50, 0x001DDB5C);  // 001DDB57 call 0x0011EB50
    Push(c, c.ecx);  // 001DDB5C push ecx
    c.eax = c.esp;  // 001DDB5D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001DDB5F mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 001DDB63 mov [eax], esi
    CallAt(c, 0x001C70A0, 0x001DDB6A);  // 001DDB65 call 0x001C70A0
    c.edx = R32(0x8CD7DCu);  // 001DDB6A mov edx, [0x008CD7DC]
    c.eax = R32(0x8CE9B8u);  // 001DDB70 mov eax, [0x008CE9B8]
    Push(c, 0x0u);  // 001DDB75 push 0x00
    Push(c, 0x3F800000u);  // 001DDB77 push 0x3F800000
    Push(c, 0x3D4CCCCDu);  // 001DDB7C push 0x3D4CCCCD
    Push(c, 0x3F800000u);  // 001DDB81 push 0x3F800000
    Push(c, c.edx);  // 001DDB86 push edx
    Push(c, c.eax);  // 001DDB87 push eax
    Push(c, c.esi);  // 001DDB88 push esi
    CallAt(c, R32(0x9225C8u), 0x001DDB8F);  // 001DDB89 call [0x009225C8]
    Push(c, c.esi);  // 001DDB8F push esi
    CallAt(c, 0x0011DB20, 0x001DDB95);  // 001DDB90 call 0x0011DB20
    c.edi = c.eax;  // 001DDB95 mov edi, eax
    c.esp = c.esp + 0x28u;  // 001DDB97 add esp, 0x28
    if (c.edi == 0) {  // 001DDB9C jnz 0x001DDBA3
        c.edi = 0x922E94u;  // 001DDB9E mov edi, 0x922E94
    }
    Push(c, 0x2AFA5406u);  // 001DDBA3 push 0x2AFA5406
    c.ecx = c.edi;  // 001DDBA8 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001DDBAF);  // 001DDBAA call 0x0011DB70
    if (c.eax == 0) {  // 001DDBB1 jnz 0x001DDBC5
        c.eax = R32(0x922EB4u);  // 001DDBB3 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001DDBB8 push eax
        Push(c, 0x2AFA5406u);  // 001DDBB9 push 0x2AFA5406
        c.ecx = c.edi;  // 001DDBBE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001DDBC5);  // 001DDBC0 call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 001DDBC5 mov ebx, [eax]
    c.ecx = c.esp + 0x40u;  // 001DDBC7 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 001DDBCB push esi
    Push(c, c.ecx);  // 001DDBCC push ecx
    CallAt(c, R32(0x922E00u), 0x001DDBD3);  // 001DDBCD call [0x00922E00]
    c.eax = R32(c.eax);  // 001DDBD3 mov eax, [eax]
    c.ecx = R32(0x9236DCu);  // 001DDBD5 mov ecx, [0x009236DC]
    c.esp = c.esp + 0x8u;  // 001DDBDB add esp, 0x08
    if (c.eax == c.ecx) {  // 001DDBE0 jnz 0x001DDC27
        Push(c, 0x0u);  // 001DDBE2 push 0x00
        c.ecx = c.esp + 0x20u;  // 001DDBE4 lea ecx, [esp+0x20]
        CallAt(c, 0x0011D5D0, 0x001DDBED);  // 001DDBE8 call 0x0011D5D0
        c.eax = R32(0x9236DCu);  // 001DDBED mov eax, [0x009236DC]
        c.edx = c.esp + 0x1Cu;  // 001DDBF2 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 001DDBF6 push edx
        Push(c, c.eax);  // 001DDBF7 push eax
        W8(c.esp + 0x60u, uint8_t(0x3u));  // 001DDBF8 mov byte ptr [esp+0x60], 0x03
        CallAt(c, R32(0x922600u), 0x001DDC03);  // 001DDBFD call [0x00922600]
        c.ecx = c.esp + 0x24u;  // 001DDC03 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 001DDC07 push ecx
        c.edx = c.esp + 0x50u;  // 001DDC08 lea edx, [esp+0x50]
        Push(c, c.edx);  // 001DDC0C push edx
        CallAt(c, 0x0011D8B0, 0x001DDC12);  // 001DDC0D call 0x0011D8B0
        c.ebp = R32(c.eax);  // 001DDC12 mov ebp, [eax]
        c.esp = c.esp + 0x10u;  // 001DDC14 add esp, 0x10
        c.ecx = c.esp + 0x1Cu;  // 001DDC17 lea ecx, [esp+0x1C]
        W8(c.esp + 0x58u, uint8_t(0x0u));  // 001DDC1B mov byte ptr [esp+0x58], 0x00
        CallAt(c, 0x0011D640, 0x001DDC25);  // 001DDC20 call 0x0011D640
        goto loc_001DDC41;  // 001DDC25 jmp 0x001DDC41
    }
    c.eax = c.esp + 0x48u;  // 001DDC27 lea eax, [esp+0x48]
    Push(c, c.esi);  // 001DDC2B push esi
    Push(c, c.eax);  // 001DDC2C push eax
    CallAt(c, R32(0x922E00u), 0x001DDC33);  // 001DDC2D call [0x00922E00]
    c.eax = R32(c.eax);  // 001DDC33 mov eax, [eax]
    Push(c, c.eax);  // 001DDC35 push eax
    CallAt(c, R32(0x922DC0u), 0x001DDC3C);  // 001DDC36 call [0x00922DC0]
    c.esp = c.esp + 0xCu;  // 001DDC3C add esp, 0x0C
    c.ebp = c.eax;  // 001DDC3F mov ebp, eax
loc_001DDC41:
    Push(c, c.esi);  // 001DDC41 push esi
    CallAt(c, 0x0011DB20, 0x001DDC47);  // 001DDC42 call 0x0011DB20
    c.edi = c.eax;  // 001DDC47 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001DDC49 add esp, 0x04
    if (c.edi == 0) {  // 001DDC4E jnz 0x001DDC55
        c.edi = 0x922E94u;  // 001DDC50 mov edi, 0x922E94
    }
    Push(c, 0x2AFA5406u);  // 001DDC55 push 0x2AFA5406
    c.ecx = c.edi;  // 001DDC5A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001DDC61);  // 001DDC5C call 0x0011DB70
    if (c.eax == 0) {  // 001DDC63 jnz 0x001DDC77
        c.eax = R32(0x922EB4u);  // 001DDC65 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001DDC6A push eax
        Push(c, 0x2AFA5406u);  // 001DDC6B push 0x2AFA5406
        c.ecx = c.edi;  // 001DDC70 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001DDC77);  // 001DDC72 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001DDC77 mov eax, [eax]
    if (c.eax > 0x7151174u) goto loc_001DDE65;  // 001DDC7E jnbe 0x001DDE65
    if (c.eax != 0x7151174u) {  // 001DDC84 jz 0x001DDDB8
        if (c.eax != 0x1894Du) {  // 001DDC8F jz 0x001DDD88
            if (c.eax != 0x3798B4u) goto loc_001DDE6C;  // 001DDC9A jnz 0x001DDE6C
            Push(c, 0x64u);  // 001DDCA0 push 0x64
            CallAt(c, R32(0x92222Cu), 0x001DDCA8);  // 001DDCA2 call [0x0092222C]
            c.esp = c.esp + 0x4u;  // 001DDCA8 add esp, 0x04
            c.ecx = 0u;  // 001DDCAB xor ecx, ecx
            if (c.ebp == 0x70B89A4u) {  // 001DDCB3 jnz 0x001DDD48
                SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x1Eu)) ? 1u : 0u);  // 001DDCBC setl cl
                if (c.ecx != 0) {  // 001DDCC1 jz 0x001DDCEC
                    c.ecx = R32(0x8CE9DCu);  // 001DDCC3 mov ecx, [0x008CE9DC]
                    Push(c, 0x0u);  // 001DDCC9 push 0x00
                    Push(c, 0x3F800000u);  // 001DDCCB push 0x3F800000
                    Push(c, 0x3DCCCCCDu);  // 001DDCD0 push 0x3DCCCCCD
                    Push(c, 0x3F800000u);  // 001DDCD5 push 0x3F800000
                    Push(c, c.ecx);  // 001DDCDA push ecx
                    Push(c, 0xCC615B7Eu);  // 001DDCDB push 0xCC615B7E
                    Push(c, c.esi);  // 001DDCE0 push esi
                    CallAt(c, R32(0x9225E0u), 0x001DDCE7);  // 001DDCE1 call [0x009225E0]
                    goto loc_001DDEAE;  // 001DDCE7 jmp 0x001DDEAE
                }
                c.edx = 0u;  // 001DDCEC xor edx, edx
                SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x3Cu)) ? 1u : 0u);  // 001DDCF1 setl dl
                Push(c, 0x3F800000u);  // 001DDCF4 push 0x3F800000
                Push(c, 0x3DCCCCCDu);  // 001DDCF9 push 0x3DCCCCCD
                c.ecx = c.esp + 0x30u;  // 001DDCFE lea ecx, [esp+0x30]
                W32(c.esp + 0x30u, 0xCC615B7Eu);  // 001DDD02 mov dword ptr [esp+0x30], 0xCC615B7E
                Push(c, 0x3F800000u);  // 001DDD0A push 0x3F800000
                c.eax = c.edx;  // 001DDD0F mov eax, edx
                ua = c.eax;
                c.edx = c.esp + 0x6Cu;  // 001DDD13 lea edx, [esp+0x6C]
                if (ua != 0) {  // 001DDD17 jz 0x001DDD2E
                    c.eax = R32(0x8CE9E8u);  // 001DDD19 mov eax, [0x008CE9E8]
                    Push(c, c.eax);  // 001DDD1E push eax
                    Push(c, c.ecx);  // 001DDD1F push ecx
                    Push(c, c.edx);  // 001DDD20 push edx
                    CallAt(c, 0x00181530, 0x001DDD26);  // 001DDD21 call 0x00181530
                    c.esp = c.esp + 0x18u;  // 001DDD26 add esp, 0x18
                    goto loc_001DDEB1;  // 001DDD29 jmp 0x001DDEB1
                }
                c.eax = R32(0x8CE9F4u);  // 001DDD2E mov eax, [0x008CE9F4]
                Push(c, c.eax);  // 001DDD33 push eax
                Push(c, c.ecx);  // 001DDD34 push ecx
                Push(c, c.edx);  // 001DDD35 push edx
                CallAt(c, 0x00181530, 0x001DDD3B);  // 001DDD36 call 0x00181530
                c.esp = c.esp + 0x18u;  // 001DDD3B add esp, 0x18
                c.ebx = 0x7151174u;  // 001DDD3E mov ebx, 0x7151174
                goto loc_001DDEB1;  // 001DDD43 jmp 0x001DDEB1
            }
            SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x28u)) ? 1u : 0u);  // 001DDD4B setl cl
            Push(c, 0x0u);  // 001DDD4E push 0x00
            Push(c, 0x3F800000u);  // 001DDD50 push 0x3F800000
            Push(c, 0x3DCCCCCDu);  // 001DDD55 push 0x3DCCCCCD
            Push(c, 0x3F800000u);  // 001DDD5A push 0x3F800000
            c.eax = c.ecx;  // 001DDD5F mov eax, ecx
            if (c.eax != 0) {  // 001DDD63 jz 0x001DDD7D
                c.edx = R32(0x8CEA24u);  // 001DDD65 mov edx, [0x008CEA24]
                Push(c, c.edx);  // 001DDD6B push edx
                Push(c, 0xCC615B7Eu);  // 001DDD6C push 0xCC615B7E
                Push(c, c.esi);  // 001DDD71 push esi
                CallAt(c, R32(0x9225E0u), 0x001DDD78);  // 001DDD72 call [0x009225E0]
                goto loc_001DDEAE;  // 001DDD78 jmp 0x001DDEAE
            }
            c.eax = R32(0x8CEA30u);  // 001DDD7D mov eax, [0x008CEA30]
            Push(c, c.eax);  // 001DDD82 push eax
            goto loc_001DDE9D;  // 001DDD83 jmp 0x001DDE9D
        }
        ua = c.ebp; ub = 0x70B89A4u;
        Push(c, 0x0u);  // 001DDD8E push 0x00
        Push(c, 0x3F800000u);  // 001DDD90 push 0x3F800000
        Push(c, 0x3E19999Au);  // 001DDD95 push 0x3E19999A
        Push(c, 0x3F800000u);  // 001DDD9A push 0x3F800000
        if (ua == ub) {  // 001DDD9F jnz 0x001DDDAC
            c.ecx = R32(0x8CD77Cu);  // 001DDDA1 mov ecx, [0x008CD77C]
            goto loc_001DDE9C;  // 001DDDA7 jmp 0x001DDE9C
        }
        c.edx = R32(0x8CD788u);  // 001DDDAC mov edx, [0x008CD788]
        Push(c, c.edx);  // 001DDDB2 push edx
        goto loc_001DDE52;  // 001DDDB3 jmp 0x001DDE52
    }
    Push(c, 0x64u);  // 001DDDB8 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001DDDC0);  // 001DDDBA call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001DDDC0 add esp, 0x04
    c.ecx = 0u;  // 001DDDC3 xor ecx, ecx
    ua = c.ebp; ub = 0x70B89A4u;
    Push(c, c.ecx);  // 001DDDCB push ecx
    Push(c, 0x3F800000u);  // 001DDDCC push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001DDDD1 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001DDDD6 push 0x3F800000
    if (ua == ub) {  // 001DDDDB jnz 0x001DDE2B
        SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x1Eu)) ? 1u : 0u);  // 001DDDE0 setl cl
        if (c.ecx != 0) {  // 001DDDE5 jz 0x001DDDFE
            c.eax = R32(0x8CEA0Cu);  // 001DDDE7 mov eax, [0x008CEA0C]
            Push(c, c.eax);  // 001DDDEC push eax
            Push(c, 0xCC615B7Eu);  // 001DDDED push 0xCC615B7E
            Push(c, c.esi);  // 001DDDF2 push esi
            CallAt(c, R32(0x9225E0u), 0x001DDDF9);  // 001DDDF3 call [0x009225E0]
            goto loc_001DDEAE;  // 001DDDF9 jmp 0x001DDEAE
        }
        c.ecx = 0u;  // 001DDDFE xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3Cu)) ? 1u : 0u);  // 001DDE03 setl cl
        c.eax = c.ecx;  // 001DDE06 mov eax, ecx
        if (c.eax != 0) {  // 001DDE0A jz 0x001DDE24
            c.edx = R32(0x8CEA18u);  // 001DDE0C mov edx, [0x008CEA18]
            Push(c, c.edx);  // 001DDE12 push edx
            Push(c, 0xCC615B7Eu);  // 001DDE13 push 0xCC615B7E
            Push(c, c.esi);  // 001DDE18 push esi
            CallAt(c, R32(0x9225E0u), 0x001DDE1F);  // 001DDE19 call [0x009225E0]
            goto loc_001DDEAE;  // 001DDE1F jmp 0x001DDEAE
        }
        c.eax = R32(0x8CEA00u);  // 001DDE24 mov eax, [0x008CEA00]
        goto loc_001DDE51;  // 001DDE29 jmp 0x001DDE51
    }
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x28u)) ? 1u : 0u);  // 001DDE2E setl cl
    c.eax = c.ecx;  // 001DDE31 mov eax, ecx
    if (c.eax != 0) {  // 001DDE35 jz 0x001DDE4C
        c.edx = R32(0x8CEA48u);  // 001DDE37 mov edx, [0x008CEA48]
        Push(c, c.edx);  // 001DDE3D push edx
        Push(c, 0xCC615B7Eu);  // 001DDE3E push 0xCC615B7E
        Push(c, c.esi);  // 001DDE43 push esi
        CallAt(c, R32(0x9225E0u), 0x001DDE4A);  // 001DDE44 call [0x009225E0]
        goto loc_001DDEAE;  // 001DDE4A jmp 0x001DDEAE
    }
    c.eax = R32(0x8CEA3Cu);  // 001DDE4C mov eax, [0x008CEA3C]
loc_001DDE51:
    Push(c, c.eax);  // 001DDE51 push eax
loc_001DDE52:
    Push(c, 0xCC615B7Eu);  // 001DDE52 push 0xCC615B7E
    Push(c, c.esi);  // 001DDE57 push esi
    CallAt(c, R32(0x9225E0u), 0x001DDE5E);  // 001DDE58 call [0x009225E0]
    c.ebx = 0x3798B4u;  // 001DDE5E mov ebx, 0x3798B4
    goto loc_001DDEAE;  // 001DDE63 jmp 0x001DDEAE
loc_001DDE65:
    if (c.eax == 0xC0B14485u) goto loc_001DDE85;  // 001DDE6A jz 0x001DDE85
loc_001DDE6C:
    Push(c, 0x826D54u);  // 001DDE6C push 0x826D54
    c.ecx = c.esp + 0x30u;  // 001DDE71 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x001DDE7A);  // 001DDE75 call 0x0011EB50
    c.ecx = c.esp + 0x2Cu;  // 001DDE7A lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D640, 0x001DDE83);  // 001DDE7E call 0x0011D640
    goto loc_001DDEB1;  // 001DDE83 jmp 0x001DDEB1
loc_001DDE85:
    c.ecx = R32(0x8CE9D0u);  // 001DDE85 mov ecx, [0x008CE9D0]
    Push(c, 0x0u);  // 001DDE8B push 0x00
    Push(c, 0x3F800000u);  // 001DDE8D push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001DDE92 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001DDE97 push 0x3F800000
loc_001DDE9C:
    Push(c, c.ecx);  // 001DDE9C push ecx
loc_001DDE9D:
    Push(c, 0xCC615B7Eu);  // 001DDE9D push 0xCC615B7E
    Push(c, c.esi);  // 001DDEA2 push esi
    CallAt(c, R32(0x9225E0u), 0x001DDEA9);  // 001DDEA3 call [0x009225E0]
    c.ebx = 0x7151174u;  // 001DDEA9 mov ebx, 0x7151174
loc_001DDEAE:
    c.esp = c.esp + 0x1Cu;  // 001DDEAE add esp, 0x1C
loc_001DDEB1:
    Push(c, c.ecx);  // 001DDEB1 push ecx
    c.ecx = c.esp;  // 001DDEB2 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DDEB4 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001DDEB8 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001DDEC2);  // 001DDEBD call 0x0011D5E0
    Push(c, 0x18DA00u);  // 001DDEC2 push 0x18DA00
    c.eax = 0xCC615B7Eu;  // 001DDEC7 mov eax, 0xCC615B7E
    Push(c, c.eax);  // 001DDECC push eax
    Push(c, c.ecx);  // 001DDECD push ecx
    c.eax = c.esp;  // 001DDECE mov eax, esp
    c.edx = c.esp + 0x40u;  // 001DDED0 lea edx, [esp+0x40]
    W32(c.esp + 0x38u, c.esp);  // 001DDED4 mov [esp+0x38], esp
    Push(c, c.edx);  // 001DDED8 push edx
    W32(c.eax, c.esi);  // 001DDED9 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001DDEE0);  // 001DDEDB call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001DDEE0 add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 001DDEE3 lea ecx, [esp+0x30]
    CallAt(c, 0x0011D640, 0x001DDEEC);  // 001DDEE7 call 0x0011D640
    Push(c, c.esi);  // 001DDEEC push esi
    CallAt(c, 0x0011DB20, 0x001DDEF2);  // 001DDEED call 0x0011DB20
    c.edi = c.eax;  // 001DDEF2 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001DDEF4 add esp, 0x04
    if (c.edi == 0) {  // 001DDEF9 jnz 0x001DDF00
        c.edi = 0x922E94u;  // 001DDEFB mov edi, 0x922E94
    }
    Push(c, 0x2AFA5406u);  // 001DDF00 push 0x2AFA5406
    c.ecx = c.edi;  // 001DDF05 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001DDF0C);  // 001DDF07 call 0x0011DB70
    if (c.eax == 0) {  // 001DDF0E jnz 0x001DDF22
        c.eax = R32(0x922EB4u);  // 001DDF10 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001DDF15 push eax
        Push(c, 0x2AFA5406u);  // 001DDF16 push 0x2AFA5406
        c.ecx = c.edi;  // 001DDF1B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001DDF22);  // 001DDF1D call 0x0011EA10
    }
    W32(c.eax, c.ebx);  // 001DDF22 mov [eax], ebx
    c.eax = c.esp + 0x4Cu;  // 001DDF24 lea eax, [esp+0x4C]
    Push(c, c.esi);  // 001DDF28 push esi
    Push(c, c.eax);  // 001DDF29 push eax
    CallAt(c, R32(0x922E00u), 0x001DDF30);  // 001DDF2A call [0x00922E00]
    c.eax = R32(c.eax);  // 001DDF30 mov eax, [eax]
    Push(c, c.eax);  // 001DDF32 push eax
    CallAt(c, R32(0x922210u), 0x001DDF39);  // 001DDF33 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 001DDF39 add esp, 0x0C
    if (c.eax != 0) goto loc_001DD980;  // 001DDF3E jnz 0x001DD980
loc_001DDF44:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x20u)));  // 001DDF44 mov al, byte ptr [esp+0x20]
    if ((c.eax & 0xFF) != 0) {  // 001DDF4A jz 0x001DDF76
        Push(c, c.ecx);  // 001DDF4C push ecx
        W32(c.esp + 0x64u, c.esp);  // 001DDF4D mov [esp+0x64], esp
        c.edi = c.esp;  // 001DDF51 mov edi, esp
        c.ecx = c.esp + 0x64u;  // 001DDF53 lea ecx, [esp+0x64]
        Push(c, c.esi);  // 001DDF57 push esi
        Push(c, c.ecx);  // 001DDF58 push ecx
        CallAt(c, R32(0x922E00u), 0x001DDF5F);  // 001DDF59 call [0x00922E00]
        c.edx = R32(c.eax);  // 001DDF5F mov edx, [eax]
        c.esp = c.esp + 0x4u;  // 001DDF61 add esp, 0x04
        c.eax = c.esp;  // 001DDF64 mov eax, esp
        W32(c.edi, c.edx);  // 001DDF66 mov [edi], edx
        W32(c.esp + 0x54u, c.esp);  // 001DDF68 mov [esp+0x54], esp
        W32(c.eax, c.esi);  // 001DDF6C mov [eax], esi
        CallAt(c, 0x001A1AA0, 0x001DDF73);  // 001DDF6E call 0x001A1AA0
        c.esp = c.esp + 0x8u;  // 001DDF73 add esp, 0x08
    }
    Push(c, 0xCu);  // 001DDF76 push 0x0C
    CallAt(c, R32(0x922928u), 0x001DDF7E);  // 001DDF78 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001DDF7E add esp, 0x04
    if (c.eax != 0) {  // 001DDF83 jz 0x001DDF97
        W32(c.eax, 0x7F5BA0u);  // 001DDF85 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1DCE30u);  // 001DDF8B mov dword ptr [eax+0x04], 0x1DCE30
        W32(c.eax + 0x8u, c.esi);  // 001DDF92 mov [eax+0x08], esi
        goto loc_001DDF99;  // 001DDF95 jmp 0x001DDF99
    }
    c.eax = 0u;  // 001DDF97 xor eax, eax
loc_001DDF99:
    Push(c, 0x0u);  // 001DDF99 push 0x00
    Push(c, c.eax);  // 001DDF9B push eax
    Push(c, c.esi);  // 001DDF9C push esi
    Push(c, 0x0u);  // 001DDF9D push 0x00
    Push(c, 0x0u);  // 001DDF9F push 0x00
    Push(c, 0x0u);  // 001DDFA1 push 0x00
    CallAt(c, R32(0x922168u), 0x001DDFA9);  // 001DDFA3 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 001DDFA9 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x001DDFB2);  // 001DDFAC call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 001DDFB4 jz 0x001DDFC0
        Push(c, 0x0u);  // 001DDFB6 push 0x00
        CallAt(c, 0x0011E540, 0x001DDFBD);  // 001DDFB8 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 001DDFBD add esp, 0x04
    }
    Push(c, 0x807E5A80u);  // 001DDFC0 push 0x807E5A80
    Push(c, c.esi);  // 001DDFC5 push esi
    CallAt(c, R32(0x9221A4u), 0x001DDFCC);  // 001DDFC6 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001DDFCC add esp, 0x08
    c.ecx = c.esp + 0x64u;  // 001DDFCF lea ecx, [esp+0x64]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 001DDFD3 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001DDFE0);  // 001DDFDB call 0x0011D640
    c.ecx = R32(c.esp + 0x50u);  // 001DDFE0 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 001DDFE4 pop edi
    c.esi = Pop(c);  // 001DDFE5 pop esi
    c.ebp = Pop(c);  // 001DDFE6 pop ebp
    W32(c.fs_base, c.ecx);  // 001DDFE7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001DDFEE pop ebx
    c.esp = c.esp + 0x4Cu;  // 001DDFEF add esp, 0x4C
    return Ret(c);  // 001DDFF2 ret
}

// BroScr_FriendlyUseMg42 (001B58E0): (an actor, a machine gun, its node) script thread: sends a friend to the gun, has him use it as long as he is within 32 units and the target within 1100, and notifies 'friendly_finished_using_mg42'
void BroScr_FriendlyUseMg42(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001B58E0 push 0xFFFFFFFF
    Push(c, 0x370E94u);  // 001B58E2 push 0x370E94
    c.eax = R32(c.fs_base);  // 001B58E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001B58ED push eax
    W32(c.fs_base, c.esp);  // 001B58EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 001B58F5 sub esp, 0x6C
    Push(c, c.ebx);  // 001B58F8 push ebx
    Push(c, c.ebp);  // 001B58F9 push ebp
    Push(c, c.esi);  // 001B58FA push esi
    c.esi = R32(c.esp + 0x88u);  // 001B58FB mov esi, [esp+0x88]
    Push(c, c.edi);  // 001B5902 push edi
    Push(c, 0x831F60u);  // 001B5903 push 0x831F60
    Push(c, c.ecx);  // 001B5908 push ecx
    c.eax = c.esp;  // 001B5909 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001B590B mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 001B590F mov [eax], esi
    CallAt(c, 0x0011D930, 0x001B5916);  // 001B5911 call 0x0011D930
    c.ebp = R32(c.esp + 0x98u);  // 001B5916 mov ebp, [esp+0x98]
    c.esp = c.esp + 0x8u;  // 001B591D add esp, 0x08
    Push(c, 0x825B18u);  // 001B5920 push 0x825B18
    Push(c, c.ecx);  // 001B5925 push ecx
    c.eax = c.esp;  // 001B5926 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001B5928 mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 001B592C mov [eax], ebp
    CallAt(c, 0x0011D930, 0x001B5933);  // 001B592E call 0x0011D930
    c.eax = R32(0x922EF8u);  // 001B5933 mov eax, [0x00922EF8]
    c.esp = c.esp + 0x8u;  // 001B5938 add esp, 0x08
    if (c.eax != 0) {  // 001B593D jz 0x001B5944
        c.eax = c.eax + 0x4u;  // 001B593F add eax, 0x04
        goto loc_001B5946;  // 001B5942 jmp 0x001B5946
    }
    c.eax = 0u;  // 001B5944 xor eax, eax
loc_001B5946:
    c.edi = R32(c.eax);  // 001B5946 mov edi, [eax]
    Push(c, 0x14u);  // 001B5948 push 0x14
    CallAt(c, R32(0x922928u), 0x001B5950);  // 001B594A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001B5950 add esp, 0x04
    if (c.eax != 0) {  // 001B5955 jz 0x001B596F
        W32(c.eax, 0x7F4A10u);  // 001B5957 mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x181DF0u);  // 001B595D mov dword ptr [eax+0x04], 0x181DF0
        W32(c.eax + 0x8u, c.edi);  // 001B5964 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 001B5967 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 001B596A mov [eax+0x10], ebp
        goto loc_001B5971;  // 001B596D jmp 0x001B5971
    }
    c.eax = 0u;  // 001B596F xor eax, eax
loc_001B5971:
    Push(c, 0x0u);  // 001B5971 push 0x00
    Push(c, c.eax);  // 001B5973 push eax
    Push(c, c.edi);  // 001B5974 push edi
    Push(c, 0x0u);  // 001B5975 push 0x00
    Push(c, 0x0u);  // 001B5977 push 0x00
    Push(c, 0x0u);  // 001B5979 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001B5981);  // 001B597B call [0x0092216C]
    Push(c, c.esi);  // 001B5981 push esi
    CallAt(c, R32(0x922DF0u), 0x001B5988);  // 001B5982 call [0x00922DF0]
    FstpF(c, c.esp + 0x30u);  // 001B5988 fstp [esp+0x30]
    Push(c, c.esi);  // 001B598C push esi
    CallAt(c, 0x0011DB20, 0x001B5992);  // 001B598D call 0x0011DB20
    c.edi = c.eax;  // 001B5992 mov edi, eax
    c.esp = c.esp + 0x20u;  // 001B5994 add esp, 0x20
    if (c.edi == 0) {  // 001B5999 jnz 0x001B59A0
        c.edi = 0x922E94u;  // 001B599B mov edi, 0x922E94
    }
    Push(c, 0xE223C6AAu);  // 001B59A0 push 0xE223C6AA
    c.ecx = c.edi;  // 001B59A5 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B59AC);  // 001B59A7 call 0x0011DB70
    if (c.eax == 0) {  // 001B59AE jnz 0x001B59CF
        LoadSS(c, 0, R32(0x922EACu));  // 001B59B0 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 001B59B8 movss [esp+0x10], xmm0
        c.eax = R32(c.esp + 0x10u);  // 001B59BE mov eax, [esp+0x10]
        Push(c, c.eax);  // 001B59C2 push eax
        Push(c, 0xE223C6AAu);  // 001B59C3 push 0xE223C6AA
        c.ecx = c.edi;  // 001B59C8 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B59CF);  // 001B59CA call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x14u);  // 001B59CF mov ecx, [esp+0x14]
    Push(c, 0x41E00000u);  // 001B59D3 push 0x41E00000
    Push(c, c.esi);  // 001B59D8 push esi
    W32(c.eax, c.ecx);  // 001B59D9 mov [eax], ecx
    CallAt(c, R32(0x922DF4u), 0x001B59E1);  // 001B59DB call [0x00922DF4]
    Push(c, 0xCu);  // 001B59E1 push 0x0C
    CallAt(c, R32(0x922928u), 0x001B59E9);  // 001B59E3 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 001B59E9 add esp, 0x0C
    if (c.eax != 0) {  // 001B59EE jz 0x001B5A02
        W32(c.eax, 0x7F5BA0u);  // 001B59F0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x19B0D0u);  // 001B59F6 mov dword ptr [eax+0x04], 0x19B0D0
        W32(c.eax + 0x8u, c.esi);  // 001B59FD mov [eax+0x08], esi
        goto loc_001B5A04;  // 001B5A00 jmp 0x001B5A04
    }
    c.eax = 0u;  // 001B5A02 xor eax, eax
loc_001B5A04:
    Push(c, 0x0u);  // 001B5A04 push 0x00
    Push(c, c.eax);  // 001B5A06 push eax
    Push(c, c.esi);  // 001B5A07 push esi
    Push(c, 0x0u);  // 001B5A08 push 0x00
    Push(c, 0x0u);  // 001B5A0A push 0x00
    Push(c, 0x0u);  // 001B5A0C push 0x00
    CallAt(c, R32(0x92216Cu), 0x001B5A14);  // 001B5A0E call [0x0092216C]
    c.edx = c.esp + 0xACu;  // 001B5A14 lea edx, [esp+0xAC]
    Push(c, c.edx);  // 001B5A1B push edx
    Push(c, c.esi);  // 001B5A1C push esi
    CallAt(c, R32(0x922688u), 0x001B5A23);  // 001B5A1D call [0x00922688]
    Push(c, c.esi);  // 001B5A23 push esi
    CallAt(c, R32(0x922D20u), 0x001B5A2A);  // 001B5A24 call [0x00922D20]
    Push(c, c.esi);  // 001B5A2A push esi
    c.ebx = c.eax;  // 001B5A2B mov ebx, eax
    CallAt(c, 0x0011DB20, 0x001B5A32);  // 001B5A2D call 0x0011DB20
    c.edi = c.eax;  // 001B5A32 mov edi, eax
    c.esp = c.esp + 0x28u;  // 001B5A34 add esp, 0x28
    if (c.edi == 0) {  // 001B5A39 jnz 0x001B5A40
        c.edi = 0x922E94u;  // 001B5A3B mov edi, 0x922E94
    }
    Push(c, 0xAC91E5FBu);  // 001B5A40 push 0xAC91E5FB
    c.ecx = c.edi;  // 001B5A45 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B5A4C);  // 001B5A47 call 0x0011DB70
    if (c.eax == 0) {  // 001B5A4E jnz 0x001B5A62
        c.eax = R32(0x922EC0u);  // 001B5A50 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B5A55 push eax
        Push(c, 0xAC91E5FBu);  // 001B5A56 push 0xAC91E5FB
        c.ecx = c.edi;  // 001B5A5B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B5A62);  // 001B5A5D call 0x0011EA10
    }
    Push(c, c.esi);  // 001B5A62 push esi
    W32(c.eax, c.ebx);  // 001B5A63 mov [eax], ebx
    CallAt(c, R32(0x922D08u), 0x001B5A6B);  // 001B5A65 call [0x00922D08]
    FstpF(c, c.esp + 0x18u);  // 001B5A6B fstp [esp+0x18]
    Push(c, c.esi);  // 001B5A6F push esi
    CallAt(c, 0x0011DB20, 0x001B5A75);  // 001B5A70 call 0x0011DB20
    c.edi = c.eax;  // 001B5A75 mov edi, eax
    c.esp = c.esp + 0x8u;  // 001B5A77 add esp, 0x08
    if (c.edi == 0) {  // 001B5A7C jnz 0x001B5A83
        c.edi = 0x922E94u;  // 001B5A7E mov edi, 0x922E94
    }
    Push(c, 0x62271501u);  // 001B5A83 push 0x62271501
    c.ecx = c.edi;  // 001B5A88 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B5A8F);  // 001B5A8A call 0x0011DB70
    c.ecx = c.eax;  // 001B5A8F mov ecx, eax
    if (c.ecx == 0) {  // 001B5A93 jnz 0x001B5AA9
        c.eax = R32(0x922EC0u);  // 001B5A95 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B5A9A push eax
        Push(c, 0x62271501u);  // 001B5A9B push 0x62271501
        c.ecx = c.edi;  // 001B5AA0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B5AA7);  // 001B5AA2 call 0x0011EA10
        c.ecx = c.eax;  // 001B5AA7 mov ecx, eax
    }
    c.eax = R32(c.esp + 0x14u);  // 001B5AA9 mov eax, [esp+0x14]
    W32(c.esp + 0x14u, c.eax);  // 001B5AAD mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 001B5AB1 movss xmm0, dword ptr [esp+0x14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001B5ABE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001B5AC2 jnp 0x001B5ACC
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001B5AC4 cvttss2si edx, xmm0
        W32(c.ecx, c.edx);  // 001B5AC8 mov [ecx], edx
        goto loc_001B5AD3;  // 001B5ACA jmp 0x001B5AD3
    }
    c.eax = R32(0x922EC0u);  // 001B5ACC mov eax, [0x00922EC0]
    W32(c.ecx, c.eax);  // 001B5AD1 mov [ecx], eax
loc_001B5AD3:
    Push(c, 0x0u);  // 001B5AD3 push 0x00
    Push(c, c.esi);  // 001B5AD5 push esi
    CallAt(c, R32(0x922D24u), 0x001B5ADC);  // 001B5AD6 call [0x00922D24]
    Push(c, 0x47435000u);  // 001B5ADC push 0x47435000
    Push(c, c.esi);  // 001B5AE1 push esi
    CallAt(c, R32(0x922D0Cu), 0x001B5AE8);  // 001B5AE2 call [0x00922D0C]
    c.esp = c.esp + 0x10u;  // 001B5AE8 add esp, 0x10
    c.eax = 0x32304Cu;  // 001B5AEB mov eax, 0x32304C
    Push(c, c.eax);  // 001B5AF0 push eax
    Push(c, c.ecx);  // 001B5AF1 push ecx
    c.eax = c.esp;  // 001B5AF2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001B5AF4 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 001B5AF8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x001B5AFF);  // 001B5AFA call 0x0011E570
    Push(c, c.esi);  // 001B5AFF push esi
    CallAt(c, 0x0011DB20, 0x001B5B05);  // 001B5B00 call 0x0011DB20
    c.edi = c.eax;  // 001B5B05 mov edi, eax
    c.esp = c.esp + 0xCu;  // 001B5B07 add esp, 0x0C
    if (c.edi == 0) {  // 001B5B0C jnz 0x001B5B13
        c.edi = 0x922E94u;  // 001B5B0E mov edi, 0x922E94
    }
    Push(c, 0xE223C6AAu);  // 001B5B13 push 0xE223C6AA
    c.ecx = c.edi;  // 001B5B18 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B5B1F);  // 001B5B1A call 0x0011DB70
    if (c.eax == 0) {  // 001B5B21 jnz 0x001B5B42
        LoadSS(c, 0, R32(0x922EACu));  // 001B5B23 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001B5B2B movss [esp+0x14], xmm0
        c.ecx = R32(c.esp + 0x14u);  // 001B5B31 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 001B5B35 push ecx
        Push(c, 0xE223C6AAu);  // 001B5B36 push 0xE223C6AA
        c.ecx = c.edi;  // 001B5B3B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B5B42);  // 001B5B3D call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 001B5B42 mov edx, [eax]
    c.eax = c.edx;  // 001B5B44 mov eax, edx
    Push(c, c.eax);  // 001B5B46 push eax
    Push(c, c.esi);  // 001B5B47 push esi
    W32(c.esp + 0x1Cu, c.edx);  // 001B5B48 mov [esp+0x1C], edx
    CallAt(c, R32(0x922DF4u), 0x001B5B52);  // 001B5B4C call [0x00922DF4]
    Push(c, c.esi);  // 001B5B52 push esi
    CallAt(c, R32(0x922DF0u), 0x001B5B59);  // 001B5B53 call [0x00922DF0]
    x87_push(c, double(F(0x83EEACu)));  // 001B5B59 fld [0x0083EEAC]
    c.esp = c.esp + 0xCu;  // 001B5B5F add esp, 0x0C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001B5B62 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001B5B64 fstp st0
    if (da > db) {  // 001B5B66 jbe 0x001B5B6F
        c.eax = 0x1u;  // 001B5B68 mov eax, 0x01
        goto loc_001B5B71;  // 001B5B6D jmp 0x001B5B71
    }
    c.eax = 0u;  // 001B5B6F xor eax, eax
loc_001B5B71:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001B5B71 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001B5B7C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001B5B80 jnp 0x001B5B91
        Push(c, 0x43C80000u);  // 001B5B82 push 0x43C80000
        Push(c, c.esi);  // 001B5B87 push esi
        CallAt(c, R32(0x922DF4u), 0x001B5B8E);  // 001B5B88 call [0x00922DF4]
        c.esp = c.esp + 0x8u;  // 001B5B8E add esp, 0x08
    }
    Push(c, c.esi);  // 001B5B91 push esi
    CallAt(c, 0x0011DB20, 0x001B5B97);  // 001B5B92 call 0x0011DB20
    c.edi = c.eax;  // 001B5B97 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B5B99 add esp, 0x04
    if (c.edi == 0) {  // 001B5B9E jnz 0x001B5BA5
        c.edi = 0x922E94u;  // 001B5BA0 mov edi, 0x922E94
    }
    Push(c, 0xAC91E5FBu);  // 001B5BA5 push 0xAC91E5FB
    c.ecx = c.edi;  // 001B5BAA mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B5BB1);  // 001B5BAC call 0x0011DB70
    if (c.eax == 0) {  // 001B5BB3 jnz 0x001B5BC7
        c.eax = R32(0x922EC0u);  // 001B5BB5 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B5BBA push eax
        Push(c, 0xAC91E5FBu);  // 001B5BBB push 0xAC91E5FB
        c.ecx = c.edi;  // 001B5BC0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B5BC7);  // 001B5BC2 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001B5BC7 mov eax, [eax]
    Push(c, c.eax);  // 001B5BC9 push eax
    Push(c, c.esi);  // 001B5BCA push esi
    CallAt(c, R32(0x922D24u), 0x001B5BD1);  // 001B5BCB call [0x00922D24]
    Push(c, c.esi);  // 001B5BD1 push esi
    CallAt(c, 0x0011DB20, 0x001B5BD7);  // 001B5BD2 call 0x0011DB20
    c.edi = c.eax;  // 001B5BD7 mov edi, eax
    c.esp = c.esp + 0xCu;  // 001B5BD9 add esp, 0x0C
    if (c.edi == 0) {  // 001B5BDE jnz 0x001B5BE5
        c.edi = 0x922E94u;  // 001B5BE0 mov edi, 0x922E94
    }
    Push(c, 0x62271501u);  // 001B5BE5 push 0x62271501
    c.ecx = c.edi;  // 001B5BEA mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B5BF1);  // 001B5BEC call 0x0011DB70
    if (c.eax == 0) {  // 001B5BF3 jnz 0x001B5C07
        c.eax = R32(0x922EC0u);  // 001B5BF5 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001B5BFA push eax
        Push(c, 0x62271501u);  // 001B5BFB push 0x62271501
        c.ecx = c.edi;  // 001B5C00 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B5C07);  // 001B5C02 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 001B5C07 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 001B5C09 mov [esp+0x14], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 001B5C0D fild [esp+0x14]
    FstpF(c, c.esp + 0x14u);  // 001B5C11 fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 001B5C15 mov edx, [esp+0x14]
    Push(c, c.edx);  // 001B5C19 push edx
    Push(c, c.esi);  // 001B5C1A push esi
    CallAt(c, R32(0x922D0Cu), 0x001B5C21);  // 001B5C1B call [0x00922D0C]
    Push(c, c.esi);  // 001B5C21 push esi
    CallAt(c, 0x0011DB20, 0x001B5C27);  // 001B5C22 call 0x0011DB20
    c.edi = c.eax;  // 001B5C27 mov edi, eax
    c.esp = c.esp + 0xCu;  // 001B5C29 add esp, 0x0C
    if (c.edi == 0) {  // 001B5C2E jnz 0x001B5C35
        c.edi = 0x922E94u;  // 001B5C30 mov edi, 0x922E94
    }
    Push(c, 0xE223C6AAu);  // 001B5C35 push 0xE223C6AA
    c.ecx = c.edi;  // 001B5C3A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B5C41);  // 001B5C3C call 0x0011DB70
    if (c.eax == 0) {  // 001B5C43 jnz 0x001B5C64
        LoadSS(c, 0, R32(0x922EACu));  // 001B5C45 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001B5C4D movss [esp+0x14], xmm0
        c.eax = R32(c.esp + 0x14u);  // 001B5C53 mov eax, [esp+0x14]
        Push(c, c.eax);  // 001B5C57 push eax
        Push(c, 0xE223C6AAu);  // 001B5C58 push 0xE223C6AA
        c.ecx = c.edi;  // 001B5C5D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B5C64);  // 001B5C5F call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 001B5C64 mov ecx, [eax]
    c.edx = c.ecx;  // 001B5C66 mov edx, ecx
    Push(c, c.edx);  // 001B5C68 push edx
    Push(c, c.esi);  // 001B5C69 push esi
    W32(c.esp + 0x1Cu, c.ecx);  // 001B5C6A mov [esp+0x1C], ecx
    CallAt(c, R32(0x922DF4u), 0x001B5C74);  // 001B5C6E call [0x00922DF4]
    c.eax = R32(c.esp + 0x9Cu);  // 001B5C74 mov eax, [esp+0x9C]
    Push(c, c.eax);  // 001B5C7B push eax
    c.ecx = c.esp + 0x64u;  // 001B5C7C lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 001B5C80 push ecx
    CallAt(c, R32(0x922AB8u), 0x001B5C87);  // 001B5C81 call [0x00922AB8]
    c.edx = R32(c.eax);  // 001B5C87 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 001B5C89 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x2Cu, c.edx);  // 001B5C91 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 001B5C95 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 001B5C98 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 001B5C9C mov edx, [eax+0x08]
    c.ecx = R32(0x9236DCu);  // 001B5C9F mov ecx, [0x009236DC]
    c.eax = c.esp + 0x38u;  // 001B5CA5 lea eax, [esp+0x38]
    Push(c, c.eax);  // 001B5CA9 push eax
    Push(c, c.ecx);  // 001B5CAA push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 001B5CAB mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001B5CAF movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001B5CB5 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001B5CBB movss [esp+0x48], xmm0
    CallAt(c, R32(0x922524u), 0x001B5CC7);  // 001B5CC1 call [0x00922524]
    c.edx = R32(c.esp + 0x40u);  // 001B5CC7 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 001B5CCB mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 001B5CCF mov ecx, [esp+0x48]
    W32(c.esp + 0x4Cu, c.edx);  // 001B5CD3 mov [esp+0x4C], edx
    c.edx = c.esp + 0x34u;  // 001B5CD7 lea edx, [esp+0x34]
    W32(c.esp + 0x50u, c.eax);  // 001B5CDB mov [esp+0x50], eax
    Push(c, c.edx);  // 001B5CDF push edx
    c.eax = c.esp + 0x50u;  // 001B5CE0 lea eax, [esp+0x50]
    Push(c, c.eax);  // 001B5CE4 push eax
    W32(c.esp + 0x5Cu, c.ecx);  // 001B5CE5 mov [esp+0x5C], ecx
    CallAt(c, R32(0x922268u), 0x001B5CEF);  // 001B5CE9 call [0x00922268]
    x87_push(c, double(F(0x83EEACu)));  // 001B5CEF fld [0x0083EEAC]
    c.esp = c.esp + 0x20u;  // 001B5CF5 add esp, 0x20
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001B5CF8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001B5CFA fstp st0
    if (da > db) {  // 001B5CFC jbe 0x001B5D18
        c.ecx = c.esp + 0x90u;  // 001B5CFE lea ecx, [esp+0x90]
        Push(c, 0x825B18u);  // 001B5D05 push 0x825B18
        Push(c, c.ecx);  // 001B5D0A push ecx
        CallAt(c, 0x0011D890, 0x001B5D10);  // 001B5D0B call 0x0011D890
        c.edx = R32(c.eax);  // 001B5D10 mov edx, [eax]
        Push(c, c.edx);  // 001B5D12 push edx
        goto loc_001B5FF7;  // 001B5D13 jmp 0x001B5FF7
    }
    Push(c, c.esi);  // 001B5D18 push esi
    CallAt(c, 0x0011DB20, 0x001B5D1E);  // 001B5D19 call 0x0011DB20
    c.edi = c.eax;  // 001B5D1E mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B5D20 add esp, 0x04
    if (c.edi == 0) {  // 001B5D25 jnz 0x001B5D2C
        c.edi = 0x922E94u;  // 001B5D27 mov edi, 0x922E94
    }
    Push(c, 0xAF6FD78Fu);  // 001B5D2C push 0xAF6FD78F
    c.ecx = c.edi;  // 001B5D31 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B5D38);  // 001B5D33 call 0x0011DB70
    if (c.eax == 0) {  // 001B5D3A jnz 0x001B5D49
        Push(c, c.eax);  // 001B5D3C push eax
        Push(c, 0xAF6FD78Fu);  // 001B5D3D push 0xAF6FD78F
        c.ecx = c.edi;  // 001B5D42 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B5D49);  // 001B5D44 call 0x0011EA10
    }
    Push(c, 0x10u);  // 001B5D49 push 0x10
    W32(c.eax, c.ebp);  // 001B5D4B mov [eax], ebp
    CallAt(c, R32(0x922928u), 0x001B5D53);  // 001B5D4D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001B5D53 add esp, 0x04
    if (c.eax != 0) {  // 001B5D58 jz 0x001B5D6F
        W32(c.eax, 0x7F4A28u);  // 001B5D5A mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x181E30u);  // 001B5D60 mov dword ptr [eax+0x04], 0x181E30
        W32(c.eax + 0x8u, c.esi);  // 001B5D67 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 001B5D6A mov [eax+0x0C], ebp
        goto loc_001B5D71;  // 001B5D6D jmp 0x001B5D71
    }
    c.eax = 0u;  // 001B5D6F xor eax, eax
loc_001B5D71:
    Push(c, 0x0u);  // 001B5D71 push 0x00
    Push(c, c.eax);  // 001B5D73 push eax
    Push(c, c.esi);  // 001B5D74 push esi
    Push(c, 0x0u);  // 001B5D75 push 0x00
    Push(c, 0x0u);  // 001B5D77 push 0x00
    Push(c, 0x0u);  // 001B5D79 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001B5D81);  // 001B5D7B call [0x0092216C]
    Push(c, 0x10u);  // 001B5D81 push 0x10
    CallAt(c, R32(0x922928u), 0x001B5D89);  // 001B5D83 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 001B5D89 add esp, 0x1C
    if (c.eax != 0) {  // 001B5D8E jz 0x001B5DA5
        W32(c.eax, 0x7F4A28u);  // 001B5D90 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x1A6FE0u);  // 001B5D96 mov dword ptr [eax+0x04], 0x1A6FE0
        W32(c.eax + 0x8u, c.esi);  // 001B5D9D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 001B5DA0 mov [eax+0x0C], ebp
        goto loc_001B5DA7;  // 001B5DA3 jmp 0x001B5DA7
    }
    c.eax = 0u;  // 001B5DA5 xor eax, eax
loc_001B5DA7:
    Push(c, 0x0u);  // 001B5DA7 push 0x00
    Push(c, c.eax);  // 001B5DA9 push eax
    Push(c, c.esi);  // 001B5DAA push esi
    Push(c, 0x0u);  // 001B5DAB push 0x00
    Push(c, 0x0u);  // 001B5DAD push 0x00
    Push(c, 0x0u);  // 001B5DAF push 0x00
    CallAt(c, R32(0x92216Cu), 0x001B5DB7);  // 001B5DB1 call [0x0092216C]
    Push(c, c.ebp);  // 001B5DB7 push ebp
    Push(c, c.esi);  // 001B5DB8 push esi
    CallAt(c, R32(0x92272Cu), 0x001B5DBF);  // 001B5DB9 call [0x0092272C]
    c.esp = c.esp + 0x20u;  // 001B5DBF add esp, 0x20
    c.eax = c.esp + 0x14u;  // 001B5DC2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 001B5DC6 push eax
    c.ecx = c.esp + 0x94u;  // 001B5DC7 lea ecx, [esp+0x94]
    CallAt(c, 0x00119E50, 0x001B5DD3);  // 001B5DCE call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 001B5DD6 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 001B5DDA setnz bl
    CallAt(c, 0x0011D640, 0x001B5DE2);  // 001B5DDD call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001B5E6D;  // 001B5DE4 jz 0x001B5E6D
    c.ecx = c.esp + 0x14u;  // 001B5DEA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 001B5DEE push ecx
    c.ecx = c.esp + 0x94u;  // 001B5DEF lea ecx, [esp+0x94]
    CallAt(c, 0x00119E50, 0x001B5DFB);  // 001B5DF6 call 0x00119E50
    Push(c, 0x0u);  // 001B5DFB push 0x00
    Push(c, 0x0u);  // 001B5DFD push 0x00
    Push(c, 0x0u);  // 001B5DFF push 0x00
    Push(c, 0xD786B4Cu);  // 001B5E01 push 0xD786B4C
    Push(c, c.eax);  // 001B5E06 push eax
    W32(c.esp + 0x98u, 0x0u);  // 001B5E07 mov dword ptr [esp+0x98], 0x00
    CallAt(c, R32(0x9221C4u), 0x001B5E18);  // 001B5E12 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 001B5E18 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 001B5E1B lea ecx, [esp+0x14]
    c.edi = c.eax;  // 001B5E1F mov edi, eax
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 001B5E21 mov dword ptr [esp+0x84], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001B5E31);  // 001B5E2C call 0x0011D640
    Push(c, c.edi);  // 001B5E31 push edi
    CallAt(c, R32(0x922214u), 0x001B5E38);  // 001B5E32 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001B5E38 add esp, 0x04
    if (c.eax == 0) goto loc_001B5E6D;  // 001B5E3D jz 0x001B5E6D
    c.edx = c.esp + 0x8Cu;  // 001B5E3F lea edx, [esp+0x8C]
    Push(c, c.edx);  // 001B5E46 push edx
    c.eax = c.esp + 0x94u;  // 001B5E47 lea eax, [esp+0x94]
    Push(c, c.eax);  // 001B5E4E push eax
    Push(c, c.ecx);  // 001B5E4F push ecx
    c.eax = c.esp;  // 001B5E50 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001B5E52 mov [esp+0x20], esp
    Push(c, 0x181F20u);  // 001B5E56 push 0x181F20
    Push(c, 0x0u);  // 001B5E5B push 0x00
    Push(c, 0x0u);  // 001B5E5D push 0x00
    Push(c, 0x0u);  // 001B5E5F push 0x00
    Push(c, 0x0u);  // 001B5E61 push 0x00
    W32(c.eax, c.edi);  // 001B5E63 mov [eax], edi
    CallAt(c, 0x0045A620, 0x001B5E6A);  // 001B5E65 call 0x0045A620
    c.esp = c.esp + 0x20u;  // 001B5E6A add esp, 0x20
loc_001B5E6D:
    c.ecx = R32(c.esp + 0x94u);  // 001B5E6D mov ecx, [esp+0x94]
    Push(c, c.ecx);  // 001B5E74 push ecx
    c.edx = c.esp + 0x50u;  // 001B5E75 lea edx, [esp+0x50]
    Push(c, c.edx);  // 001B5E79 push edx
    CallAt(c, R32(0x922AB8u), 0x001B5E80);  // 001B5E7A call [0x00922AB8]
    c.ecx = R32(c.eax);  // 001B5E80 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 001B5E82 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 001B5E86 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 001B5E89 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 001B5E8D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x60u;  // 001B5E90 lea ecx, [esp+0x60]
    Push(c, c.esi);  // 001B5E94 push esi
    Push(c, c.ecx);  // 001B5E95 push ecx
    W32(c.esp + 0x34u, c.eax);  // 001B5E96 mov [esp+0x34], eax
    CallAt(c, R32(0x922B20u), 0x001B5EA0);  // 001B5E9A call [0x00922B20]
    c.edx = R32(c.eax);  // 001B5EA0 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 001B5EA2 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 001B5EA6 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 001B5EA9 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 001B5EAD mov edx, [eax+0x08]
    c.eax = c.esp + 0x2Cu;  // 001B5EB0 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 001B5EB4 push eax
    c.ecx = c.esp + 0x3Cu;  // 001B5EB5 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001B5EB9 push ecx
    W32(c.esp + 0x48u, c.edx);  // 001B5EBA mov [esp+0x48], edx
    CallAt(c, R32(0x922268u), 0x001B5EC4);  // 001B5EBE call [0x00922268]
    x87_push(c, double(F(0x83EEACu)));  // 001B5EC4 fld [0x0083EEAC]
    c.esp = c.esp + 0x18u;  // 001B5ECA add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001B5ECD fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001B5ECF fstp st0
    if (!(da > db)) goto loc_001B5FE5;  // 001B5ED1 jbe 0x001B5FE5
loc_001B5ED7:
    Push(c, c.ebp);  // 001B5ED7 push ebp
    Push(c, c.esi);  // 001B5ED8 push esi
    CallAt(c, R32(0x92272Cu), 0x001B5EDF);  // 001B5ED9 call [0x0092272C]
    c.edx = c.esp + 0x98u;  // 001B5EDF lea edx, [esp+0x98]
    Push(c, c.esi);  // 001B5EE6 push esi
    Push(c, c.edx);  // 001B5EE7 push edx
    CallAt(c, R32(0x922DE8u), 0x001B5EEE);  // 001B5EE8 call [0x00922DE8]
    c.eax = R32(c.eax);  // 001B5EEE mov eax, [eax]
    c.esp = c.esp + 0x10u;  // 001B5EF0 add esp, 0x10
    if (c.eax == 0) goto loc_001B5F71;  // 001B5EF5 jz 0x001B5F71
    if (c.eax == 0xFFFFFFFFu) goto loc_001B5F71;  // 001B5EFA jz 0x001B5F71
    c.eax = c.esp + 0x8Cu;  // 001B5EFC lea eax, [esp+0x8C]
    Push(c, c.esi);  // 001B5F03 push esi
    Push(c, c.eax);  // 001B5F04 push eax
    CallAt(c, R32(0x922DE8u), 0x001B5F0B);  // 001B5F05 call [0x00922DE8]
    c.eax = R32(c.eax);  // 001B5F0B mov eax, [eax]
    Push(c, c.eax);  // 001B5F0D push eax
    c.ecx = c.esp + 0x70u;  // 001B5F0E lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 001B5F12 push ecx
    CallAt(c, R32(0x922AB8u), 0x001B5F19);  // 001B5F13 call [0x00922AB8]
    c.edx = R32(c.eax);  // 001B5F19 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 001B5F1B mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 001B5F1F mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 001B5F22 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 001B5F26 mov edx, [eax+0x08]
    c.eax = c.esp + 0x80u;  // 001B5F29 lea eax, [esp+0x80]
    Push(c, c.esi);  // 001B5F30 push esi
    Push(c, c.eax);  // 001B5F31 push eax
    W32(c.esp + 0x54u, c.edx);  // 001B5F32 mov [esp+0x54], edx
    CallAt(c, R32(0x922B20u), 0x001B5F3C);  // 001B5F36 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001B5F3C mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 001B5F3E mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 001B5F42 mov edx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 001B5F45 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 001B5F49 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x4Cu;  // 001B5F4C lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 001B5F50 push ecx
    c.edx = c.esp + 0x5Cu;  // 001B5F51 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 001B5F55 push edx
    W32(c.esp + 0x68u, c.eax);  // 001B5F56 mov [esp+0x68], eax
    CallAt(c, R32(0x922268u), 0x001B5F60);  // 001B5F5A call [0x00922268]
    x87_push(c, double(F(0x825D7Cu)));  // 001B5F60 fld [0x00825D7C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001B5F66 fxch st1
    c.esp = c.esp + 0x20u;  // 001B5F68 add esp, 0x20
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001B5F6B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001B5F6D fstp st0
    if (da > db) goto loc_001B5FE5;  // 001B5F6F jnbe 0x001B5FE5
loc_001B5F71:
    Push(c, 0x3F800000u);  // 001B5F71 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x001B5F7B);  // 001B5F76 call 0x0011E4F0
    c.eax = R32(c.esp + 0x98u);  // 001B5F7B mov eax, [esp+0x98]
    Push(c, c.eax);  // 001B5F82 push eax
    c.ecx = c.esp + 0x54u;  // 001B5F83 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 001B5F87 push ecx
    CallAt(c, R32(0x922AB8u), 0x001B5F8E);  // 001B5F88 call [0x00922AB8]
    c.edx = R32(c.eax);  // 001B5F8E mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 001B5F90 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 001B5F94 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 001B5F97 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 001B5F9B mov edx, [eax+0x08]
    c.eax = c.esp + 0x64u;  // 001B5F9E lea eax, [esp+0x64]
    Push(c, c.esi);  // 001B5FA2 push esi
    Push(c, c.eax);  // 001B5FA3 push eax
    W32(c.esp + 0x38u, c.edx);  // 001B5FA4 mov [esp+0x38], edx
    CallAt(c, R32(0x922B20u), 0x001B5FAE);  // 001B5FA8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001B5FAE mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 001B5FB0 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 001B5FB4 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 001B5FB7 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 001B5FBB mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 001B5FBE lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 001B5FC2 push ecx
    c.edx = c.esp + 0x40u;  // 001B5FC3 lea edx, [esp+0x40]
    Push(c, c.edx);  // 001B5FC7 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 001B5FC8 mov [esp+0x4C], eax
    CallAt(c, R32(0x922268u), 0x001B5FD2);  // 001B5FCC call [0x00922268]
    x87_push(c, double(F(0x83EEACu)));  // 001B5FD2 fld [0x0083EEAC]
    c.esp = c.esp + 0x1Cu;  // 001B5FD8 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001B5FDB fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001B5FDD fstp st0
    if (da > db) goto loc_001B5ED7;  // 001B5FDF jnbe 0x001B5ED7
loc_001B5FE5:
    c.eax = c.esp + 0x18u;  // 001B5FE5 lea eax, [esp+0x18]
    Push(c, 0x825B18u);  // 001B5FE9 push 0x825B18
    Push(c, c.eax);  // 001B5FEE push eax
    CallAt(c, 0x0011D890, 0x001B5FF4);  // 001B5FEF call 0x0011D890
    c.ecx = R32(c.eax);  // 001B5FF4 mov ecx, [eax]
    Push(c, c.ecx);  // 001B5FF6 push ecx
loc_001B5FF7:
    Push(c, c.ebp);  // 001B5FF7 push ebp
    CallAt(c, R32(0x9221A4u), 0x001B5FFE);  // 001B5FF8 call [0x009221A4]
    c.ecx = R32(c.esp + 0x8Cu);  // 001B5FFE mov ecx, [esp+0x8C]
    c.esp = c.esp + 0x10u;  // 001B6005 add esp, 0x10
    c.edi = Pop(c);  // 001B6008 pop edi
    c.esi = Pop(c);  // 001B6009 pop esi
    c.ebp = Pop(c);  // 001B600A pop ebp
    W32(c.fs_base, c.ecx);  // 001B600B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001B6012 pop ebx
    c.esp = c.esp + 0x78u;  // 001B6013 add esp, 0x78
    return Ret(c);  // 001B6016 ret
}

// BroScr_CornerCrouchRun2AlertRight (001D0970): the actor's arrival at a right corner in a crouch: the stop anim, the fields and pose set, a reload, then the anims for hiding, looking or staying alert, picked by chance, combat and suppression
void BroScr_CornerCrouchRun2AlertRight(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001D0970 push 0xFFFFFFFF
    Push(c, 0x371859u);  // 001D0972 push 0x371859
    c.eax = R32(c.fs_base);  // 001D0977 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001D097D push eax
    W32(c.fs_base, c.esp);  // 001D097E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001D0985 sub esp, 0x08
    Push(c, c.ebx);  // 001D0988 push ebx
    Push(c, c.esi);  // 001D0989 push esi
    Push(c, c.edi);  // 001D098A push edi
    Push(c, 0x83ADFCu);  // 001D098B push 0x83ADFC
    c.ecx = c.esp + 0x10u;  // 001D0990 lea ecx, [esp+0x10]
    SetLow8(c.ebx, 0u);  // 001D0994 xor bl, bl
    CallAt(c, 0x0011EB50, 0x001D099B);  // 001D0996 call 0x0011EB50
    c.eax = R32(c.esp + 0x28u);  // 001D099B mov eax, [esp+0x28]
    c.esi = R32(c.esp + 0x24u);  // 001D099F mov esi, [esp+0x24]
    W32(c.esp + 0x28u, c.eax);  // 001D09A3 mov [esp+0x28], eax
    x87_push(c, double(F(c.esp + 0x28u)));  // 001D09A7 fld [esp+0x28]
    { uint32_t ea = (uint32_t)(0x83EB60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D09AB fadd [0x0083EB60]
    Push(c, 0x0u);  // 001D09B1 push 0x00
    c.edx = c.esp + 0x10u;  // 001D09B3 lea edx, [esp+0x10]
    W32(c.esp + 0x20u, 0x0u);  // 001D09B7 mov dword ptr [esp+0x20], 0x00
    FstpF(c, c.esp + 0x2Cu);  // 001D09BF fstp [esp+0x2C]
    c.ecx = R32(c.esp + 0x2Cu);  // 001D09C3 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001D09C7 push ecx
    Push(c, c.edx);  // 001D09C8 push edx
    Push(c, c.esi);  // 001D09C9 push esi
    CallAt(c, R32(0x922740u), 0x001D09D0);  // 001D09CA call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D09D0 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 001D09D3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 001D09D7 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D09E4);  // 001D09DF call 0x0011D640
    Push(c, c.esi);  // 001D09E4 push esi
    CallAt(c, 0x0011DB20, 0x001D09EA);  // 001D09E5 call 0x0011DB20
    c.edi = c.eax;  // 001D09EA mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D09EC add esp, 0x04
    if (c.edi == 0) {  // 001D09F1 jnz 0x001D09F8
        c.edi = 0x922E94u;  // 001D09F3 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D09F8 push 0xCCEE5C1
    c.ecx = c.edi;  // 001D09FD mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D0A04);  // 001D09FF call 0x0011DB70
    if (c.eax == 0) {  // 001D0A06 jnz 0x001D0A1A
        c.eax = R32(0x922EB4u);  // 001D0A08 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D0A0D push eax
        Push(c, 0xCCEE5C1u);  // 001D0A0E push 0xCCEE5C1
        c.ecx = c.edi;  // 001D0A13 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D0A1A);  // 001D0A15 call 0x0011EA10
    }
    if (R32(c.eax) != 0x385D90u) {  // 001D0A20 jz 0x001D0AD8
        Push(c, c.ecx);  // 001D0A26 push ecx
        c.eax = c.esp;  // 001D0A27 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D0A29 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 001D0A2D mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D0A34);  // 001D0A2F call 0x00196C70
        c.eax = R32(c.eax);  // 001D0A34 mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001D0A36 mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D0A3C push 0x01
        c.ecx = c.eax;  // 001D0A3E mov ecx, eax
        Push(c, c.ecx);  // 001D0A40 push ecx
        Push(c, 0x3E800000u);  // 001D0A41 push 0x3E800000
        Push(c, 0x3F800000u);  // 001D0A46 push 0x3F800000
        Push(c, c.edx);  // 001D0A4B push edx
        W32(c.esp + 0x40u, c.eax);  // 001D0A4C mov [esp+0x40], eax
        c.eax = R32(0x8CDC80u);  // 001D0A50 mov eax, [0x008CDC80]
        Push(c, c.eax);  // 001D0A55 push eax
        Push(c, 0x9A7145F5u);  // 001D0A56 push 0x9A7145F5
        Push(c, c.esi);  // 001D0A5B push esi
        CallAt(c, R32(0x9225E4u), 0x001D0A62);  // 001D0A5C call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 001D0A62 add esp, 0x20
        c.ecx = c.esp;  // 001D0A65 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D0A67 mov [esp+0x2C], esp
        Push(c, 0x922E90u);  // 001D0A6B push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D0A75);  // 001D0A70 call 0x0011D5E0
        Push(c, 0x0u);  // 001D0A75 push 0x00
        c.eax = 0x9A7145F5u;  // 001D0A77 mov eax, 0x9A7145F5
        Push(c, c.eax);  // 001D0A7C push eax
        Push(c, c.ecx);  // 001D0A7D push ecx
        c.eax = c.esp;  // 001D0A7E mov eax, esp
        c.ecx = c.esp + 0x38u;  // 001D0A80 lea ecx, [esp+0x38]
        W32(c.esp + 0x1Cu, c.esp);  // 001D0A84 mov [esp+0x1C], esp
        Push(c, c.ecx);  // 001D0A88 push ecx
        W32(c.eax, c.esi);  // 001D0A89 mov [eax], esi
        CallAt(c, 0x001ADA20, 0x001D0A90);  // 001D0A8B call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 001D0A90 add esp, 0x14
        c.ecx = c.esp + 0x28u;  // 001D0A93 lea ecx, [esp+0x28]
        CallAt(c, 0x0011D640, 0x001D0A9C);  // 001D0A97 call 0x0011D640
        Push(c, c.ecx);  // 001D0A9C push ecx
        W32(c.esp + 0x2Cu, c.esp);  // 001D0A9D mov [esp+0x2C], esp
        c.eax = c.esp;  // 001D0AA1 mov eax, esp
        c.edx = c.esp + 0x2Cu;  // 001D0AA3 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 001D0AA7 push edx
        W32(c.eax, c.esi);  // 001D0AA8 mov [eax], esi
        CallAt(c, 0x001A1510, 0x001D0AAF);  // 001D0AAA call 0x001A1510
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D0AAF mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 001D0AB1 add esp, 0x08
        if ((c.ecx & 0xFF) == 0) {  // 001D0AB6 jnz 0x001D0AD6
            Push(c, c.ecx);  // 001D0AB8 push ecx
            c.eax = c.esp;  // 001D0AB9 mov eax, esp
            W32(c.esp + 0x2Cu, c.esp);  // 001D0ABB mov [esp+0x2C], esp
            Push(c, c.ecx);  // 001D0ABF push ecx
            W32(c.eax, 0x0u);  // 001D0AC0 mov dword ptr [eax], 0x00
            c.eax = c.esp;  // 001D0AC6 mov eax, esp
            W32(c.esp + 0x30u, c.esp);  // 001D0AC8 mov [esp+0x30], esp
            W32(c.eax, c.esi);  // 001D0ACC mov [eax], esi
            CallAt(c, 0x001A0DC0, 0x001D0AD3);  // 001D0ACE call 0x001A0DC0
            c.esp = c.esp + 0x8u;  // 001D0AD3 add esp, 0x08
        }
        SetLow8(c.ebx, 0x1u);  // 001D0AD6 mov bl, 0x01
    }
    Push(c, c.esi);  // 001D0AD8 push esi
    CallAt(c, 0x0011DB20, 0x001D0ADE);  // 001D0AD9 call 0x0011DB20
    c.edi = c.eax;  // 001D0ADE mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D0AE0 add esp, 0x04
    if (c.edi == 0) {  // 001D0AE5 jnz 0x001D0AEC
        c.edi = 0x922E94u;  // 001D0AE7 mov edi, 0x922E94
    }
    Push(c, 0xBFC60F36u);  // 001D0AEC push 0xBFC60F36
    c.ecx = c.edi;  // 001D0AF1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D0AF8);  // 001D0AF3 call 0x0011DB70
    if (c.eax == 0) {  // 001D0AFA jnz 0x001D0B0E
        c.eax = R32(0x922EB4u);  // 001D0AFC mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D0B01 push eax
        Push(c, 0xBFC60F36u);  // 001D0B02 push 0xBFC60F36
        c.ecx = c.edi;  // 001D0B07 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D0B0E);  // 001D0B09 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D0B0E push esi
    W32(c.eax, 0x61u);  // 001D0B0F mov dword ptr [eax], 0x61
    CallAt(c, 0x0011DB20, 0x001D0B1A);  // 001D0B15 call 0x0011DB20
    c.edi = c.eax;  // 001D0B1A mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D0B1C add esp, 0x04
    if (c.edi == 0) {  // 001D0B21 jnz 0x001D0B28
        c.edi = 0x922E94u;  // 001D0B23 mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001D0B28 push 0x175567A8
    c.ecx = c.edi;  // 001D0B2D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D0B34);  // 001D0B2F call 0x0011DB70
    if (c.eax == 0) {  // 001D0B36 jnz 0x001D0B4A
        c.eax = R32(0x922EB4u);  // 001D0B38 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D0B3D push eax
        Push(c, 0x175567A8u);  // 001D0B3E push 0x175567A8
        c.ecx = c.edi;  // 001D0B43 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D0B4A);  // 001D0B45 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D0B4A push esi
    W32(c.eax, 0xA1CB941Du);  // 001D0B4B mov dword ptr [eax], 0xA1CB941D
    CallAt(c, 0x0011DB20, 0x001D0B56);  // 001D0B51 call 0x0011DB20
    c.edi = c.eax;  // 001D0B56 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D0B58 add esp, 0x04
    if (c.edi == 0) {  // 001D0B5D jnz 0x001D0B64
        c.edi = 0x922E94u;  // 001D0B5F mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D0B64 push 0xCCEE5C1
    c.ecx = c.edi;  // 001D0B69 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D0B70);  // 001D0B6B call 0x0011DB70
    if (c.eax == 0) {  // 001D0B72 jnz 0x001D0B86
        c.eax = R32(0x922EB4u);  // 001D0B74 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D0B79 push eax
        Push(c, 0xCCEE5C1u);  // 001D0B7A push 0xCCEE5C1
        c.ecx = c.edi;  // 001D0B7F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D0B86);  // 001D0B81 call 0x0011EA10
    }
    Push(c, 0x3F000000u);  // 001D0B86 push 0x3F000000
    Push(c, c.esi);  // 001D0B8B push esi
    W32(c.eax, 0x385D90u);  // 001D0B8C mov dword ptr [eax], 0x385D90
    CallAt(c, R32(0x9226B4u), 0x001D0B98);  // 001D0B92 call [0x009226B4]
    Push(c, 0xC1165808u);  // 001D0B98 push 0xC1165808
    Push(c, c.esi);  // 001D0B9D push esi
    CallAt(c, R32(0x922DC4u), 0x001D0BA4);  // 001D0B9E call [0x00922DC4]
    c.eax = R32(0x8CF270u);  // 001D0BA4 mov eax, [0x008CF270]
    LoadSS(c, 0, R32(0x83EB24u));  // 001D0BA9 movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x10u;  // 001D0BB1 add esp, 0x10
    Push(c, c.eax);  // 001D0BB4 push eax
    Push(c, c.ecx);  // 001D0BB5 push ecx
    c.eax = c.esp;  // 001D0BB6 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001D0BB8 mov [esp+0x30], esp
    Push(c, c.ecx);  // 001D0BBC push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001D0BBD movss [eax], xmm0
    c.eax = c.esp;  // 001D0BC1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001D0BC3 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001D0BC7 mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001D0BCE);  // 001D0BC9 call 0x001C99F0
    Push(c, c.esi);  // 001D0BCE push esi
    CallAt(c, 0x0011DB20, 0x001D0BD4);  // 001D0BCF call 0x0011DB20
    c.edi = c.eax;  // 001D0BD4 mov edi, eax
    c.esp = c.esp + 0x10u;  // 001D0BD6 add esp, 0x10
    if (c.edi == 0) {  // 001D0BDB jnz 0x001D0BE2
        c.edi = 0x922E94u;  // 001D0BDD mov edi, 0x922E94
    }
    Push(c, 0x602384D4u);  // 001D0BE2 push 0x602384D4
    c.ecx = c.edi;  // 001D0BE7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D0BEE);  // 001D0BE9 call 0x0011DB70
    if (c.eax == 0) {  // 001D0BF0 jnz 0x001D0C0D
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001D0BF2 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.ecx & 0xFF)));  // 001D0BF8 mov byte ptr [esp+0x28], cl
        c.edx = R32(c.esp + 0x28u);  // 001D0BFC mov edx, [esp+0x28]
        Push(c, c.edx);  // 001D0C00 push edx
        Push(c, 0x602384D4u);  // 001D0C01 push 0x602384D4
        c.ecx = c.edi;  // 001D0C06 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D0C0D);  // 001D0C08 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_001D0CC3;  // 001D0C10 jz 0x001D0CC3
    Push(c, 0x64u);  // 001D0C16 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D0C1E);  // 001D0C18 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001D0C1E add esp, 0x04
    Push(c, c.ecx);  // 001D0C21 push ecx
    ua = c.eax; ub = 0x5Au;
    c.eax = c.esp;  // 001D0C25 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D0C27 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D0C2B mov [eax], esi
    if (int32_t(ua) < int32_t(ub)) {  // 001D0C2D jnl 0x001D0C58
        CallAt(c, 0x00196C70, 0x001D0C34);  // 001D0C2F call 0x00196C70
        c.eax = R32(c.eax);  // 001D0C34 mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001D0C36 mov edx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D0C3C push 0x01
        c.ecx = c.eax;  // 001D0C3E mov ecx, eax
        Push(c, c.ecx);  // 001D0C40 push ecx
        Push(c, 0x3DCCCCCDu);  // 001D0C41 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D0C46 push 0x3F800000
        W32(c.esp + 0x38u, c.eax);  // 001D0C4B mov [esp+0x38], eax
        c.eax = R32(0x8CD9B0u);  // 001D0C4F mov eax, [0x008CD9B0]
        Push(c, c.edx);  // 001D0C54 push edx
        Push(c, c.eax);  // 001D0C55 push eax
        goto loc_001D0C7F;  // 001D0C56 jmp 0x001D0C7F
    }
    CallAt(c, 0x00196C70, 0x001D0C5D);  // 001D0C58 call 0x00196C70
    c.ecx = R32(c.eax);  // 001D0C5D mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D0C5F mov eax, [0x008CD7DC]
    Push(c, 0x1u);  // 001D0C64 push 0x01
    c.edx = c.ecx;  // 001D0C66 mov edx, ecx
    Push(c, c.edx);  // 001D0C68 push edx
    Push(c, 0x3DCCCCCDu);  // 001D0C69 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D0C6E push 0x3F800000
    W32(c.esp + 0x38u, c.ecx);  // 001D0C73 mov [esp+0x38], ecx
    c.ecx = R32(0x8CD950u);  // 001D0C77 mov ecx, [0x008CD950]
    Push(c, c.eax);  // 001D0C7D push eax
    Push(c, c.ecx);  // 001D0C7E push ecx
loc_001D0C7F:
    Push(c, 0x9A7145F5u);  // 001D0C7F push 0x9A7145F5
    Push(c, c.esi);  // 001D0C84 push esi
    CallAt(c, R32(0x9225E4u), 0x001D0C8B);  // 001D0C85 call [0x009225E4]
    c.esp = c.esp + 0x24u;  // 001D0C8B add esp, 0x24
    Push(c, c.ecx);  // 001D0C8E push ecx
    c.ecx = c.esp;  // 001D0C8F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D0C91 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D0C95 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D0C9F);  // 001D0C9A call 0x0011D5E0
    Push(c, 0x0u);  // 001D0C9F push 0x00
    c.eax = 0x9A7145F5u;  // 001D0CA1 mov eax, 0x9A7145F5
    Push(c, c.eax);  // 001D0CA6 push eax
    Push(c, c.ecx);  // 001D0CA7 push ecx
    c.eax = c.esp;  // 001D0CA8 mov eax, esp
    c.edx = c.esp + 0x34u;  // 001D0CAA lea edx, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 001D0CAE mov [esp+0x38], esp
    Push(c, c.edx);  // 001D0CB2 push edx
    W32(c.eax, c.esi);  // 001D0CB3 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D0CBA);  // 001D0CB5 call 0x001ADA20
    c.ecx = c.esp + 0x38u;  // 001D0CBA lea ecx, [esp+0x38]
    goto loc_001D10B6;  // 001D0CBE jmp 0x001D10B6
loc_001D0CC3:
    Push(c, c.ecx);  // 001D0CC3 push ecx
    c.eax = c.esp;  // 001D0CC4 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D0CC6 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D0CCA mov [eax], esi
    c.eax = c.esp + 0x2Cu;  // 001D0CCC lea eax, [esp+0x2C]
    Push(c, c.eax);  // 001D0CD0 push eax
    CallAt(c, 0x001A1510, 0x001D0CD6);  // 001D0CD1 call 0x001A1510
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D0CD6 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001D0CD8 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 001D0CDD push ecx
    c.eax = c.esp;  // 001D0CDE mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D0CE0 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D0CE4 mov [eax], esi
    if (ua == 0) goto loc_001D0F1A;  // 001D0CE6 jz 0x001D0F1A
    CallAt(c, 0x00190070, 0x001D0CF1);  // 001D0CEC call 0x00190070
    c.ecx = R32(c.eax);  // 001D0CF1 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D0CF3 add esp, 0x04
    if (c.ecx != 0xC028584Cu) goto loc_001D0D85;  // 001D0CFC jnz 0x001D0D85
    if ((c.ebx & 0xFF) != 0) goto loc_001D0D85;  // 001D0D04 jnz 0x001D0D85
    Push(c, c.ecx);  // 001D0D06 push ecx
    c.eax = c.esp;  // 001D0D07 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D0D09 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D0D0D mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D0D14);  // 001D0D0F call 0x00196C70
    c.ecx = R32(c.eax);  // 001D0D14 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D0D16 mov eax, [0x008CD7DC]
    c.edx = c.ecx;  // 001D0D1B mov edx, ecx
    Push(c, c.edx);  // 001D0D1D push edx
    Push(c, 0x3DCCCCCDu);  // 001D0D1E push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D0D23 push 0x3F800000
    Push(c, c.eax);  // 001D0D28 push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 001D0D29 mov [esp+0x3C], ecx
    c.ecx = R32(0x8CD980u);  // 001D0D2D mov ecx, [0x008CD980]
    Push(c, c.ecx);  // 001D0D33 push ecx
    c.edx = c.esp + 0x24u;  // 001D0D34 lea edx, [esp+0x24]
    Push(c, c.edx);  // 001D0D38 push edx
    c.eax = c.esp + 0x40u;  // 001D0D39 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001D0D3D push eax
    W32(c.esp + 0x2Cu, 0x9B0142C5u);  // 001D0D3E mov dword ptr [esp+0x2C], 0x9B0142C5
    CallAt(c, 0x0011A460, 0x001D0D4B);  // 001D0D46 call 0x0011A460
    c.esp = c.esp + 0x1Cu;  // 001D0D4B add esp, 0x1C
    c.ecx = c.esp;  // 001D0D4E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D0D50 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D0D54 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D0D5E);  // 001D0D59 call 0x0011D5E0
    Push(c, 0x0u);  // 001D0D5E push 0x00
    c.eax = 0x9B0142C5u;  // 001D0D60 mov eax, 0x9B0142C5
    Push(c, c.eax);  // 001D0D65 push eax
    Push(c, c.ecx);  // 001D0D66 push ecx
    c.eax = c.esp;  // 001D0D67 mov eax, esp
    c.ecx = c.esp + 0x34u;  // 001D0D69 lea ecx, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 001D0D6D mov [esp+0x38], esp
    Push(c, c.ecx);  // 001D0D71 push ecx
    W32(c.eax, c.esi);  // 001D0D72 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D0D79);  // 001D0D74 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D0D79 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 001D0D7C lea ecx, [esp+0x24]
    CallAt(c, 0x0011D640, 0x001D0D85);  // 001D0D80 call 0x0011D640
loc_001D0D85:
    Push(c, c.ecx);  // 001D0D85 push ecx
    c.eax = c.esp;  // 001D0D86 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D0D88 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D0D8C mov [eax], esi
    CallAt(c, 0x00190070, 0x001D0D93);  // 001D0D8E call 0x00190070
    Push(c, 0x0u);  // 001D0D93 push 0x00
    Push(c, 0x3F800000u);  // 001D0D95 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001D0D9A push 0x3DCCCCCD
    W32(c.eax, 0x6279A34u);  // 001D0D9F mov dword ptr [eax], 0x6279A34
    c.edx = R32(0x8CD7DCu);  // 001D0DA5 mov edx, [0x008CD7DC]
    c.eax = R32(0x8CE3A0u);  // 001D0DAB mov eax, [0x008CE3A0]
    Push(c, 0x3F800000u);  // 001D0DB0 push 0x3F800000
    Push(c, c.edx);  // 001D0DB5 push edx
    Push(c, c.eax);  // 001D0DB6 push eax
    Push(c, 0x9A7145F5u);  // 001D0DB7 push 0x9A7145F5
    Push(c, c.esi);  // 001D0DBC push esi
    CallAt(c, R32(0x9225E4u), 0x001D0DC3);  // 001D0DBD call [0x009225E4]
    Push(c, 0x40800000u);  // 001D0DC3 push 0x40800000
    CallAt(c, R32(0x922230u), 0x001D0DCE);  // 001D0DC8 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D0DCE fadd [0x0083EBA8]
    FstpF(c, c.esp + 0x4Cu);  // 001D0DD4 fstp [esp+0x4C]
    c.ecx = R32(c.esp + 0x4Cu);  // 001D0DD8 mov ecx, [esp+0x4C]
    Push(c, c.ecx);  // 001D0DDC push ecx
    CallAt(c, 0x0011E4F0, 0x001D0DE2);  // 001D0DDD call 0x0011E4F0
    c.esp = c.esp + 0x28u;  // 001D0DE2 add esp, 0x28
    c.eax = c.esp;  // 001D0DE5 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D0DE7 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D0DEB mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D0DF2);  // 001D0DED call 0x00196C70
    c.edx = R32(c.eax);  // 001D0DF2 mov edx, [eax]
    c.ecx = R32(0x8CD7DCu);  // 001D0DF4 mov ecx, [0x008CD7DC]
    Push(c, 0x1u);  // 001D0DFA push 0x01
    c.eax = c.edx;  // 001D0DFC mov eax, edx
    Push(c, c.eax);  // 001D0DFE push eax
    Push(c, 0x3DCCCCCDu);  // 001D0DFF push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D0E04 push 0x3F800000
    Push(c, c.ecx);  // 001D0E09 push ecx
    W32(c.esp + 0x40u, c.edx);  // 001D0E0A mov [esp+0x40], edx
    c.edx = R32(0x8CDBA8u);  // 001D0E0E mov edx, [0x008CDBA8]
    Push(c, c.edx);  // 001D0E14 push edx
    Push(c, 0x80BD2428u);  // 001D0E15 push 0x80BD2428
    Push(c, c.esi);  // 001D0E1A push esi
    CallAt(c, R32(0x9225E4u), 0x001D0E21);  // 001D0E1B call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D0E21 add esp, 0x20
    c.ecx = c.esp;  // 001D0E24 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D0E26 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D0E2A push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D0E34);  // 001D0E2F call 0x0011D5E0
    Push(c, 0x0u);  // 001D0E34 push 0x00
    c.eax = 0x80BD2428u;  // 001D0E36 mov eax, 0x80BD2428
    Push(c, c.eax);  // 001D0E3B push eax
    Push(c, c.ecx);  // 001D0E3C push ecx
    c.eax = c.esp;  // 001D0E3D mov eax, esp
    W32(c.eax, c.esi);  // 001D0E3F mov [eax], esi
    c.eax = c.esp + 0x38u;  // 001D0E41 lea eax, [esp+0x38]
    W32(c.esp + 0x1Cu, c.esp);  // 001D0E45 mov [esp+0x1C], esp
    Push(c, c.eax);  // 001D0E49 push eax
    CallAt(c, 0x001ADA20, 0x001D0E4F);  // 001D0E4A call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D0E4F add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 001D0E52 lea ecx, [esp+0x28]
    CallAt(c, 0x0011D640, 0x001D0E5B);  // 001D0E56 call 0x0011D640
    c.ecx = R32(0x8CD7DCu);  // 001D0E5B mov ecx, [0x008CD7DC]
    c.edx = R32(0x8CDB60u);  // 001D0E61 mov edx, [0x008CDB60]
    Push(c, 0x1u);  // 001D0E67 push 0x01
    Push(c, 0x3F800000u);  // 001D0E69 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001D0E6E push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D0E73 push 0x3F800000
    Push(c, c.ecx);  // 001D0E78 push ecx
    Push(c, c.edx);  // 001D0E79 push edx
    Push(c, 0x80BD2428u);  // 001D0E7A push 0x80BD2428
    Push(c, c.esi);  // 001D0E7F push esi
    CallAt(c, R32(0x9225E4u), 0x001D0E86);  // 001D0E80 call [0x009225E4]
    Push(c, 0x3F800000u);  // 001D0E86 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x001D0E91);  // 001D0E8B call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001D0E91 fadd [0x0083EBA8]
    FstpF(c, c.esp + 0x48u);  // 001D0E97 fstp [esp+0x48]
    c.eax = R32(c.esp + 0x48u);  // 001D0E9B mov eax, [esp+0x48]
    Push(c, c.eax);  // 001D0E9F push eax
    CallAt(c, 0x0011E4F0, 0x001D0EA5);  // 001D0EA0 call 0x0011E4F0
    c.esp = c.esp + 0x24u;  // 001D0EA5 add esp, 0x24
    c.eax = c.esp;  // 001D0EA8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001D0EAA mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001D0EAE mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D0EB5);  // 001D0EB0 call 0x00196C70
    c.ecx = R32(c.eax);  // 001D0EB5 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001D0EB7 mov eax, [0x008CD7DC]
    Push(c, 0x1u);  // 001D0EBC push 0x01
    c.edx = c.ecx;  // 001D0EBE mov edx, ecx
    Push(c, c.edx);  // 001D0EC0 push edx
    Push(c, 0x3DCCCCCDu);  // 001D0EC1 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D0EC6 push 0x3F800000
    Push(c, c.eax);  // 001D0ECB push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 001D0ECC mov [esp+0x3C], ecx
    c.ecx = R32(0x8CDB18u);  // 001D0ED0 mov ecx, [0x008CDB18]
    Push(c, c.ecx);  // 001D0ED6 push ecx
    Push(c, 0x80BD2428u);  // 001D0ED7 push 0x80BD2428
    Push(c, c.esi);  // 001D0EDC push esi
    CallAt(c, R32(0x9225E4u), 0x001D0EE3);  // 001D0EDD call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D0EE3 add esp, 0x20
    c.ecx = c.esp;  // 001D0EE6 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D0EE8 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D0EEC push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D0EF6);  // 001D0EF1 call 0x0011D5E0
    Push(c, 0x0u);  // 001D0EF6 push 0x00
    c.eax = 0x80BD2428u;  // 001D0EF8 mov eax, 0x80BD2428
    Push(c, c.eax);  // 001D0EFD push eax
    Push(c, c.ecx);  // 001D0EFE push ecx
    c.eax = c.esp;  // 001D0EFF mov eax, esp
    c.edx = c.esp + 0x34u;  // 001D0F01 lea edx, [esp+0x34]
    W32(c.esp + 0x38u, c.esp);  // 001D0F05 mov [esp+0x38], esp
    Push(c, c.edx);  // 001D0F09 push edx
    W32(c.eax, c.esi);  // 001D0F0A mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D0F11);  // 001D0F0C call 0x001ADA20
    c.ecx = c.esp + 0x38u;  // 001D0F11 lea ecx, [esp+0x38]
    goto loc_001D10B6;  // 001D0F15 jmp 0x001D10B6
loc_001D0F1A:
    CallAt(c, 0x00190070, 0x001D0F1F);  // 001D0F1A call 0x00190070
    c.ecx = R32(c.eax);  // 001D0F1F mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001D0F21 add esp, 0x04
    if (c.ecx == 0xC028584Cu) {  // 001D0F2A jnz 0x001D0F34
        if ((c.ebx & 0xFF) == 0) goto loc_001D0FC1;  // 001D0F2E jz 0x001D0FC1
    }
    Push(c, c.ecx);  // 001D0F34 push ecx
    c.eax = c.esp;  // 001D0F35 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D0F37 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D0F3B mov [eax], esi
    CallAt(c, 0x00196C70, 0x001D0F42);  // 001D0F3D call 0x00196C70
    c.eax = R32(c.eax);  // 001D0F42 mov eax, [eax]
    c.edx = R32(0x8CD7DCu);  // 001D0F44 mov edx, [0x008CD7DC]
    Push(c, 0x1u);  // 001D0F4A push 0x01
    c.ecx = c.eax;  // 001D0F4C mov ecx, eax
    Push(c, c.ecx);  // 001D0F4E push ecx
    Push(c, 0x3DCCCCCDu);  // 001D0F4F push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D0F54 push 0x3F800000
    Push(c, c.edx);  // 001D0F59 push edx
    W32(c.esp + 0x40u, c.eax);  // 001D0F5A mov [esp+0x40], eax
    c.eax = R32(0x8CD968u);  // 001D0F5E mov eax, [0x008CD968]
    Push(c, c.eax);  // 001D0F63 push eax
    Push(c, 0x9B0142C5u);  // 001D0F64 push 0x9B0142C5
    Push(c, c.esi);  // 001D0F69 push esi
    CallAt(c, R32(0x9225E4u), 0x001D0F70);  // 001D0F6A call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 001D0F70 add esp, 0x20
    c.ecx = c.esp;  // 001D0F73 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D0F75 mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 001D0F79 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D0F83);  // 001D0F7E call 0x0011D5E0
    Push(c, 0x0u);  // 001D0F83 push 0x00
    c.eax = 0x9B0142C5u;  // 001D0F85 mov eax, 0x9B0142C5
    Push(c, c.eax);  // 001D0F8A push eax
    Push(c, c.ecx);  // 001D0F8B push ecx
    c.eax = c.esp;  // 001D0F8C mov eax, esp
    c.ecx = c.esp + 0x38u;  // 001D0F8E lea ecx, [esp+0x38]
    W32(c.esp + 0x1Cu, c.esp);  // 001D0F92 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 001D0F96 push ecx
    W32(c.eax, c.esi);  // 001D0F97 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D0F9E);  // 001D0F99 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001D0F9E add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 001D0FA1 lea ecx, [esp+0x28]
    CallAt(c, 0x0011D640, 0x001D0FAA);  // 001D0FA5 call 0x0011D640
    Push(c, c.ecx);  // 001D0FAA push ecx
    c.eax = c.esp;  // 001D0FAB mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D0FAD mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D0FB1 mov [eax], esi
    CallAt(c, 0x00190070, 0x001D0FB8);  // 001D0FB3 call 0x00190070
    c.esp = c.esp + 0x4u;  // 001D0FB8 add esp, 0x04
    W32(c.eax, 0xC028584Cu);  // 001D0FBB mov dword ptr [eax], 0xC028584C
loc_001D0FC1:
    Push(c, 0x64u);  // 001D0FC1 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D0FC9);  // 001D0FC3 call [0x0092222C]
    c.ecx = 0u;  // 001D0FC9 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001D0FCB add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3Cu)) ? 1u : 0u);  // 001D0FD1 setl cl
    if (c.ecx != 0) {  // 001D0FD6 jz 0x001D101A
        Push(c, c.ecx);  // 001D0FD8 push ecx
        c.eax = c.esp;  // 001D0FD9 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001D0FDB mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001D0FDF mov [eax], esi
        CallAt(c, 0x00196C70, 0x001D0FE6);  // 001D0FE1 call 0x00196C70
        c.edx = R32(c.eax);  // 001D0FE6 mov edx, [eax]
        c.ecx = R32(0x8CD7DCu);  // 001D0FE8 mov ecx, [0x008CD7DC]
        Push(c, 0x1u);  // 001D0FEE push 0x01
        c.eax = c.edx;  // 001D0FF0 mov eax, edx
        Push(c, c.eax);  // 001D0FF2 push eax
        Push(c, 0x3DCCCCCDu);  // 001D0FF3 push 0x3DCCCCCD
        Push(c, 0x3F800000u);  // 001D0FF8 push 0x3F800000
        Push(c, c.ecx);  // 001D0FFD push ecx
        W32(c.esp + 0x3Cu, c.edx);  // 001D0FFE mov [esp+0x3C], edx
        c.edx = R32(0x8CD9B0u);  // 001D1002 mov edx, [0x008CD9B0]
        Push(c, c.edx);  // 001D1008 push edx
        Push(c, 0x80BD2428u);  // 001D1009 push 0x80BD2428
        Push(c, c.esi);  // 001D100E push esi
        CallAt(c, R32(0x9225E4u), 0x001D1015);  // 001D100F call [0x009225E4]
        c.esp = c.esp + 0x24u;  // 001D1015 add esp, 0x24
        goto loc_001D1086;  // 001D1018 jmp 0x001D1086
    }
    c.ecx = 0u;  // 001D101A xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x5Au)) ? 1u : 0u);  // 001D101F setl cl
    c.eax = c.ecx;  // 001D1022 mov eax, ecx
    Push(c, c.ecx);  // 001D1024 push ecx
    ua = c.eax;
    c.eax = c.esp;  // 001D1027 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D1029 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001D102D mov [eax], esi
    if (ua != 0) {  // 001D102F jz 0x001D1044
        CallAt(c, 0x00196C70, 0x001D1036);  // 001D1031 call 0x00196C70
        c.edx = R32(c.eax);  // 001D1036 mov edx, [eax]
        W32(c.esp + 0x2Cu, c.edx);  // 001D1038 mov [esp+0x2C], edx
        c.edx = R32(0x8CD950u);  // 001D103C mov edx, [0x008CD950]
        goto loc_001D1055;  // 001D1042 jmp 0x001D1055
    }
    CallAt(c, 0x00196C70, 0x001D1049);  // 001D1044 call 0x00196C70
    c.edx = R32(c.eax);  // 001D1049 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 001D104B mov [esp+0x2C], edx
    c.edx = R32(0x8CD998u);  // 001D104F mov edx, [0x008CD998]
loc_001D1055:
    c.eax = R32(c.esp + 0x2Cu);  // 001D1055 mov eax, [esp+0x2C]
    c.ecx = R32(0x8CD7DCu);  // 001D1059 mov ecx, [0x008CD7DC]
    Push(c, c.eax);  // 001D105F push eax
    Push(c, 0x3DCCCCCDu);  // 001D1060 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001D1065 push 0x3F800000
    Push(c, c.ecx);  // 001D106A push ecx
    Push(c, c.edx);  // 001D106B push edx
    c.eax = c.esp + 0x24u;  // 001D106C lea eax, [esp+0x24]
    c.ecx = c.esp + 0x3Cu;  // 001D1070 lea ecx, [esp+0x3C]
    Push(c, c.eax);  // 001D1074 push eax
    Push(c, c.ecx);  // 001D1075 push ecx
    W32(c.esp + 0x2Cu, 0x80BD2428u);  // 001D1076 mov dword ptr [esp+0x2C], 0x80BD2428
    CallAt(c, 0x0011A460, 0x001D1083);  // 001D107E call 0x0011A460
    c.esp = c.esp + 0x20u;  // 001D1083 add esp, 0x20
loc_001D1086:
    Push(c, c.ecx);  // 001D1086 push ecx
    c.ecx = c.esp;  // 001D1087 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001D1089 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 001D108D push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001D1097);  // 001D1092 call 0x0011D5E0
    Push(c, 0x0u);  // 001D1097 push 0x00
    c.eax = 0x80BD2428u;  // 001D1099 mov eax, 0x80BD2428
    Push(c, c.eax);  // 001D109E push eax
    Push(c, c.ecx);  // 001D109F push ecx
    c.eax = c.esp;  // 001D10A0 mov eax, esp
    c.edx = c.esp + 0x20u;  // 001D10A2 lea edx, [esp+0x20]
    W32(c.esp + 0x34u, c.esp);  // 001D10A6 mov [esp+0x34], esp
    Push(c, c.edx);  // 001D10AA push edx
    W32(c.eax, c.esi);  // 001D10AB mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001D10B2);  // 001D10AD call 0x001ADA20
    c.ecx = c.esp + 0x24u;  // 001D10B2 lea ecx, [esp+0x24]
loc_001D10B6:
    c.esp = c.esp + 0x14u;  // 001D10B6 add esp, 0x14
    CallAt(c, 0x0011D640, 0x001D10BE);  // 001D10B9 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 001D10BE mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 001D10C2 pop edi
    c.esi = Pop(c);  // 001D10C3 pop esi
    W32(c.fs_base, c.ecx);  // 001D10C4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001D10CB pop ebx
    c.esp = c.esp + 0x14u;  // 001D10CC add esp, 0x14
    return Ret(c);  // 001D10CF ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(001BB930) { decomp::BroScr_WoundedWalk(ctx); }
DECOMP_FUNC(001B5280) { decomp::BroScr_GoToBalconyNode(ctx); }
DECOMP_FUNC(001C51A0) { decomp::BroScr_GrenadeThrowTriggers(ctx); }
DECOMP_FUNC(001B7E70) { decomp::BroScr_InitActorAnimFields(ctx); }
DECOMP_FUNC(001BC150) { decomp::BroScr_AddActorToHangarChain(ctx); }
DECOMP_FUNC(001B84A0) { decomp::BroScr_TurnToEnemy(ctx); }
DECOMP_FUNC(001D6A10) { decomp::Bro_cover_crouch__cover_crouch(ctx); }
DECOMP_FUNC(001B99C0) { decomp::BroScr_TurnToEnemy_2(ctx); }
DECOMP_FUNC(001CD420) { decomp::BroScr_ProneShootLoop(ctx); }
DECOMP_FUNC(001CE710) { decomp::BroScr_ProneShootLoop_2(ctx); }
DECOMP_FUNC(001C4A80) { decomp::BroLvl_oran_SetupEvent4Chains(ctx); }
DECOMP_FUNC(001DD8D0) { decomp::Bro_combat__MeleeCombat(ctx); }
DECOMP_FUNC(001B58E0) { decomp::BroScr_FriendlyUseMg42(ctx); }
DECOMP_FUNC(001D0970) { decomp::BroScr_CornerCrouchRun2AlertRight(ctx); }
