// script / ORAN mission section, agent 2 round 40: oran level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_oran_EndOn_GetEntArray_event4_hanger4_door_open (0046DB50): calls the script interface's Scr_EndOn, the script interface's GScr_GetEntArray ("event4_hanger4_door_open"), the script interface's GScr_GetEntArray ("event4_hanger4_door_close"), the script interface's GScr_GetEntArray ("event4_hanger4_door_right"), the script interface's GScr_GetEntArray ("event4_hanger4_door_left"), the script interface's ScrEnt_GetOrigin (4 times), Scr_WaitTill, the script interface's GScr_MoveTo (2 times), Scr_WaitTill, the script interface's GScr_MoveTo (2 times); in an SEH frame, its script strings released
void BroLvl_oran_EndOn_GetEntArray_event4_hanger4_door_open(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0046DB50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0046DB56 push 0xFFFFFFFF
    Push(c, 0x33F82Fu);  // 0046DB58 push 0x33F82F
    Push(c, c.eax);  // 0046DB5D push eax
    c.eax = R32(0x921D04u);  // 0046DB5E mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 0046DB63 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0046DB6A sub esp, 0x40
    ua = c.eax;
    Push(c, c.ebx);  // 0046DB6F push ebx
    Push(c, c.ebp);  // 0046DB70 push ebp
    Push(c, c.esi);  // 0046DB71 push esi
    Push(c, c.edi);  // 0046DB72 push edi
    if (ua != 0) {  // 0046DB73 jz 0x0046DB7A
        c.eax = c.eax + 0x4u;  // 0046DB75 add eax, 0x04
        goto loc_0046DB7C;  // 0046DB78 jmp 0x0046DB7C
    }
    c.eax = 0u;  // 0046DB7A xor eax, eax
loc_0046DB7C:
    c.eax = R32(c.eax);  // 0046DB7C mov eax, [eax]
    Push(c, 0x281292D5u);  // 0046DB7E push 0x281292D5
    Push(c, c.eax);  // 0046DB83 push eax
    CallAt(c, R32(0x922188u), 0x0046DB8A);  // 0046DB84 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0046DB8A add esp, 0x08
    Push(c, 0x7F944Cu);  // 0046DB8D push 0x7F944C
    c.ecx = c.esp + 0x14u;  // 0046DB92 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046DB9B);  // 0046DB96 call 0x0011EB50
    Push(c, 0x0u);  // 0046DB9B push 0x00
    Push(c, 0x0u);  // 0046DB9D push 0x00
    Push(c, 0x0u);  // 0046DB9F push 0x00
    c.eax = c.esp + 0x1Cu;  // 0046DBA1 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0046DBA5 push 0xD786B4C
    Push(c, c.eax);  // 0046DBAA push eax
    W32(c.esp + 0x6Cu, 0x0u);  // 0046DBAB mov dword ptr [esp+0x6C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0046DBB9);  // 0046DBB3 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0046DBB9 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0046DBBC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046DBBF lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0046DBC3 mov esi, eax
    W32(c.esp + 0x58u, c.ebx);  // 0046DBC5 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x0046DBCE);  // 0046DBC9 call 0x0011D640
    Push(c, 0x7F9430u);  // 0046DBCE push 0x7F9430
    c.ecx = c.esp + 0x14u;  // 0046DBD3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046DBDC);  // 0046DBD7 call 0x0011EB50
    Push(c, 0x0u);  // 0046DBDC push 0x00
    Push(c, 0x0u);  // 0046DBDE push 0x00
    Push(c, 0x0u);  // 0046DBE0 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0046DBE2 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0046DBE6 push 0xD786B4C
    Push(c, c.ecx);  // 0046DBEB push ecx
    W32(c.esp + 0x6Cu, 0x1u);  // 0046DBEC mov dword ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0046DBFA);  // 0046DBF4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046DBFA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046DBFD lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0046DC01 mov edi, eax
    W32(c.esp + 0x58u, c.ebx);  // 0046DC03 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x0046DC0C);  // 0046DC07 call 0x0011D640
    Push(c, 0x7F9414u);  // 0046DC0C push 0x7F9414
    c.ecx = c.esp + 0x14u;  // 0046DC11 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046DC1A);  // 0046DC15 call 0x0011EB50
    Push(c, 0x0u);  // 0046DC1A push 0x00
    Push(c, 0x0u);  // 0046DC1C push 0x00
    Push(c, 0x0u);  // 0046DC1E push 0x00
    c.edx = c.esp + 0x1Cu;  // 0046DC20 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0046DC24 push 0xD786B4C
    Push(c, c.edx);  // 0046DC29 push edx
    W32(c.esp + 0x6Cu, 0x2u);  // 0046DC2A mov dword ptr [esp+0x6C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0046DC38);  // 0046DC32 call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 0046DC38 mov ecx, [0x00921D04]
    W32(c.ecx + 0x9B8u, c.eax);  // 0046DC3E mov [ecx+0x9B8], eax
    c.esp = c.esp + 0x14u;  // 0046DC44 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046DC47 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebx);  // 0046DC4B mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x0046DC54);  // 0046DC4F call 0x0011D640
    Push(c, 0x7F93F8u);  // 0046DC54 push 0x7F93F8
    c.ecx = c.esp + 0x14u;  // 0046DC59 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046DC62);  // 0046DC5D call 0x0011EB50
    Push(c, 0x0u);  // 0046DC62 push 0x00
    Push(c, 0x0u);  // 0046DC64 push 0x00
    Push(c, 0x0u);  // 0046DC66 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0046DC68 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0046DC6C push 0xD786B4C
    Push(c, c.edx);  // 0046DC71 push edx
    W32(c.esp + 0x6Cu, 0x3u);  // 0046DC72 mov dword ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x9221C4u), 0x0046DC80);  // 0046DC7A call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 0046DC80 mov ecx, [0x00921D04]
    W32(c.ecx + 0x9D4u, c.eax);  // 0046DC86 mov [ecx+0x9D4], eax
    c.esp = c.esp + 0x14u;  // 0046DC8C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046DC8F lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebx);  // 0046DC93 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x0046DC9C);  // 0046DC97 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 0046DC9C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0046DCA4 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0046DCAA movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0046DCB0 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0046DCB6 movss [esp+0x20], xmm0
    c.edx = R32(0x921D04u);  // 0046DCBC mov edx, [0x00921D04]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0046DCC2 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0046DCC8 movss [esp+0x28], xmm0
    c.eax = R32(c.edx + 0x9B8u);  // 0046DCCE mov eax, [edx+0x9B8]
    Push(c, c.eax);  // 0046DCD4 push eax
    c.ecx = c.esp + 0x30u;  // 0046DCD5 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0046DCD9 push ecx
    CallAt(c, R32(0x922B20u), 0x0046DCE0);  // 0046DCDA call [0x00922B20]
    c.edx = R32(0x921D04u);  // 0046DCE0 mov edx, [0x00921D04]
    c.ecx = R32(c.eax);  // 0046DCE6 mov ecx, [eax]
    c.edx = c.edx + 0x914u;  // 0046DCE8 add edx, 0x914
    W32(c.edx, c.ecx);  // 0046DCEE mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0046DCF0 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 0046DCF3 mov [edx+0x04], ecx
    c.eax = R32(c.eax + 0x8u);  // 0046DCF6 mov eax, [eax+0x08]
    W32(c.edx + 0x8u, c.eax);  // 0046DCF9 mov [edx+0x08], eax
    c.ecx = R32(0x921D04u);  // 0046DCFC mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x9B8u);  // 0046DD02 mov edx, [ecx+0x9B8]
    Push(c, c.edx);  // 0046DD08 push edx
    c.eax = c.esp + 0x44u;  // 0046DD09 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0046DD0D push eax
    CallAt(c, R32(0x922B20u), 0x0046DD14);  // 0046DD0E call [0x00922B20]
    c.ecx = R32(c.eax);  // 0046DD14 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0046DD16 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0046DD19 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 0046DD1C mov [esp+0x3C], ecx
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 0046DD20 movss xmm2, dword ptr [esp+0x3C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EF08u));  // 0046DD26 addss xmm2, [0x0083EF08]
    W32(c.esp + 0x40u, c.edx);  // 0046DD2E mov [esp+0x40], edx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 0046DD32 movss xmm1, dword ptr [esp+0x40]
    W32(c.esp + 0x44u, c.eax);  // 0046DD38 mov [esp+0x44], eax
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0046DD3C movss xmm0, dword ptr [esp+0x44]
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 0046DD42 movss [esp+0x3C], xmm2
    c.ecx = R32(c.esp + 0x3Cu);  // 0046DD48 mov ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0046DD4C movss [esp+0x40], xmm1
    c.edx = R32(c.esp + 0x40u);  // 0046DD52 mov edx, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0046DD56 movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 0046DD5C mov eax, [esp+0x44]
    W32(c.esp + 0x24u, c.ecx);  // 0046DD60 mov [esp+0x24], ecx
    c.ecx = R32(0x921D04u);  // 0046DD64 mov ecx, [0x00921D04]
    W32(c.esp + 0x2Cu, c.eax);  // 0046DD6A mov [esp+0x2C], eax
    W32(c.esp + 0x28u, c.edx);  // 0046DD6E mov [esp+0x28], edx
    c.edx = R32(c.ecx + 0x9D4u);  // 0046DD72 mov edx, [ecx+0x9D4]
    Push(c, c.edx);  // 0046DD78 push edx
    c.eax = c.esp + 0x4Cu;  // 0046DD79 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0046DD7D push eax
    CallAt(c, R32(0x922B20u), 0x0046DD84);  // 0046DD7E call [0x00922B20]
    c.ecx = R32(0x921D04u);  // 0046DD84 mov ecx, [0x00921D04]
    c.edx = R32(c.eax);  // 0046DD8A mov edx, [eax]
    c.ecx = c.ecx + 0x894u;  // 0046DD8C add ecx, 0x894
    W32(c.ecx, c.edx);  // 0046DD92 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0046DD94 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0046DD97 mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 0046DD9A mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 0046DD9D mov [ecx+0x08], eax
    c.ecx = R32(0x921D04u);  // 0046DDA0 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x9D4u);  // 0046DDA6 mov edx, [ecx+0x9D4]
    Push(c, c.edx);  // 0046DDAC push edx
    c.eax = c.esp + 0x60u;  // 0046DDAD lea eax, [esp+0x60]
    Push(c, c.eax);  // 0046DDB1 push eax
    CallAt(c, R32(0x922B20u), 0x0046DDB8);  // 0046DDB2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0046DDB8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0046DDBA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0046DDBD mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.ecx);  // 0046DDC0 mov [esp+0x4C], ecx
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 0046DDC4 movss xmm2, dword ptr [esp+0x4C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x83EF08u);  // 0046DDCA subss xmm2, [0x0083EF08]
    W32(c.esp + 0x50u, c.edx);  // 0046DDD2 mov [esp+0x50], edx
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0046DDD6 movss xmm1, dword ptr [esp+0x50]
    W32(c.esp + 0x54u, c.eax);  // 0046DDDC mov [esp+0x54], eax
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0046DDE0 movss xmm0, dword ptr [esp+0x54]
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 0046DDE6 movss [esp+0x4C], xmm2
    c.ecx = R32(c.esp + 0x4Cu);  // 0046DDEC mov ecx, [esp+0x4C]
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0046DDF0 movss [esp+0x50], xmm1
    c.edx = R32(c.esp + 0x50u);  // 0046DDF6 mov edx, [esp+0x50]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0046DDFA movss [esp+0x54], xmm0
    c.eax = R32(c.esp + 0x54u);  // 0046DE00 mov eax, [esp+0x54]
    c.esp = c.esp + 0x20u;  // 0046DE04 add esp, 0x20
    W32(c.esp + 0x20u, c.ecx);  // 0046DE07 mov [esp+0x20], ecx
    W32(c.esp + 0x24u, c.edx);  // 0046DE0B mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 0046DE0F mov [esp+0x28], eax
    c.ebx = 0xE2A210CFu;  // 0046DE13 mov ebx, 0xE2A210CF
    c.ebp = c.ebx;  // 0046DE18 mov ebp, ebx
    c.ebx = c.ebx;  // 0046DE1A lea ebx, [ebx]
loc_0046DE20:
    Push(c, c.ebx);  // 0046DE20 push ebx
    Push(c, c.ecx);  // 0046DE21 push ecx
    c.eax = c.esp;  // 0046DE22 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0046DE24 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0046DE28 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046DE2F);  // 0046DE2A call 0x0011E570
    c.ecx = R32(0x921D04u);  // 0046DE2F mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x9B8u);  // 0046DE35 mov eax, [ecx+0x9B8]
    Push(c, 0x0u);  // 0046DE3B push 0x00
    Push(c, 0x0u);  // 0046DE3D push 0x00
    Push(c, 0x3DCCCCCDu);  // 0046DE3F push 0x3DCCCCCD
    c.edx = c.esp + 0x28u;  // 0046DE44 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0046DE48 push edx
    Push(c, c.eax);  // 0046DE49 push eax
    CallAt(c, R32(0x922794u), 0x0046DE50);  // 0046DE4A call [0x00922794]
    c.eax = R32(0x921D04u);  // 0046DE50 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x9D4u);  // 0046DE55 mov eax, [eax+0x9D4]
    Push(c, 0x0u);  // 0046DE5B push 0x00
    Push(c, 0x0u);  // 0046DE5D push 0x00
    Push(c, 0x3DCCCCCDu);  // 0046DE5F push 0x3DCCCCCD
    c.ecx = c.esp + 0x48u;  // 0046DE64 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0046DE68 push ecx
    Push(c, c.eax);  // 0046DE69 push eax
    CallAt(c, R32(0x922794u), 0x0046DE70);  // 0046DE6A call [0x00922794]
    c.esp = c.esp + 0x30u;  // 0046DE70 add esp, 0x30
    Push(c, c.ebp);  // 0046DE73 push ebp
    Push(c, c.ecx);  // 0046DE74 push ecx
    c.eax = c.esp;  // 0046DE75 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0046DE77 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0046DE7B mov [eax], edi
    CallAt(c, 0x0011E570, 0x0046DE82);  // 0046DE7D call 0x0011E570
    c.eax = R32(0x921D04u);  // 0046DE82 mov eax, [0x00921D04]
    Push(c, 0x0u);  // 0046DE87 push 0x00
    Push(c, 0x0u);  // 0046DE89 push 0x00
    c.edx = c.eax + 0x914u;  // 0046DE8B lea edx, [eax+0x914]
    c.eax = R32(c.eax + 0x9B8u);  // 0046DE91 mov eax, [eax+0x9B8]
    Push(c, 0x3DCCCCCDu);  // 0046DE97 push 0x3DCCCCCD
    Push(c, c.edx);  // 0046DE9C push edx
    Push(c, c.eax);  // 0046DE9D push eax
    CallAt(c, R32(0x922794u), 0x0046DEA4);  // 0046DE9E call [0x00922794]
    c.eax = R32(0x921D04u);  // 0046DEA4 mov eax, [0x00921D04]
    c.edx = R32(c.eax + 0x9D4u);  // 0046DEA9 mov edx, [eax+0x9D4]
    Push(c, 0x0u);  // 0046DEAF push 0x00
    Push(c, 0x0u);  // 0046DEB1 push 0x00
    Push(c, 0x3DCCCCCDu);  // 0046DEB3 push 0x3DCCCCCD
    c.ecx = c.eax + 0x894u;  // 0046DEB8 lea ecx, [eax+0x894]
    Push(c, c.ecx);  // 0046DEBE push ecx
    Push(c, c.edx);  // 0046DEBF push edx
    CallAt(c, R32(0x922794u), 0x0046DEC6);  // 0046DEC0 call [0x00922794]
    c.esp = c.esp + 0x30u;  // 0046DEC6 add esp, 0x30
    goto loc_0046DE20;  // 0046DEC9 jmp 0x0046DE20
}

// BroLvl_oran_Mg2Destroyed (004717C0): calls the script interface's GScr_GetEntArray ("target_mg2_2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, BroScr_Exploder, the script interface's GScr_GetEntArray ("mg2_fx_forward"), the script interface's GScr_GetEntArray ("mg2_fx_bottom"), the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorNormalize, the script interface's Ent_PlaySoundWithNotify ("ridge_dust_d1000"), the script interface's GScr_PlaySound ("smk_mist_plume_md_black_f25"), the script interface's GScr_GetEntArray ("mg2_remnant"), Scr_Wait, the script interface's GScr_RotateTo, 0x46C3F0; in an SEH frame, its script strings released
void BroLvl_oran_Mg2Destroyed(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004717C0 push 0xFFFFFFFF
    Push(c, 0x33FD5Du);  // 004717C2 push 0x33FD5D
    c.eax = R32(c.fs_base);  // 004717C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004717CD push eax
    W32(c.fs_base, c.esp);  // 004717CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 004717D5 sub esp, 0x50
    Push(c, c.ebx);  // 004717D8 push ebx
    Push(c, c.ebp);  // 004717D9 push ebp
    Push(c, c.esi);  // 004717DA push esi
    Push(c, c.edi);  // 004717DB push edi
    Push(c, 0x7F9844u);  // 004717DC push 0x7F9844
    c.ecx = c.esp + 0x14u;  // 004717E1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004717EA);  // 004717E5 call 0x0011EB50
    Push(c, 0x0u);  // 004717EA push 0x00
    Push(c, 0x0u);  // 004717EC push 0x00
    Push(c, 0x0u);  // 004717EE push 0x00
    c.eax = c.esp + 0x1Cu;  // 004717F0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004717F4 push 0xD786B4C
    Push(c, c.eax);  // 004717F9 push eax
    W32(c.esp + 0x7Cu, 0x0u);  // 004717FA mov dword ptr [esp+0x7C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00471808);  // 00471802 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00471808 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0047180B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047180E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00471812 mov esi, eax
    W32(c.esp + 0x68u, c.edi);  // 00471814 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x0047181D);  // 00471818 call 0x0011D640
    LoadSS(c, 0, R32(0x83EBA8u));  // 0047181D movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00471825 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0047182B movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x18u);  // 00471833 push 0x18
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00471835 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x00471841);  // 0047183B call [0x00922928]
    c.ebp = R32(c.esp + 0x78u);  // 00471841 mov ebp, [esp+0x78]
    c.esp = c.esp + 0x4u;  // 00471845 add esp, 0x04
    if (c.eax != 0) {  // 0047184A jz 0x0047186F
        c.ecx = R32(c.esp + 0x10u);  // 0047184C mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 00471850 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A4Cu);  // 00471854 mov dword ptr [eax], 0x7F4A4C
        W32(c.eax + 0x4u, 0x46C200u);  // 0047185A mov dword ptr [eax+0x04], 0x46C200
        W32(c.eax + 0x8u, c.ebp);  // 00471861 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.esi);  // 00471864 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ecx);  // 00471867 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edx);  // 0047186A mov [eax+0x14], edx
        goto loc_00471871;  // 0047186D jmp 0x00471871
    }
    c.eax = 0u;  // 0047186F xor eax, eax
loc_00471871:
    Push(c, 0x0u);  // 00471871 push 0x00
    Push(c, c.eax);  // 00471873 push eax
    Push(c, c.ebp);  // 00471874 push ebp
    Push(c, 0x0u);  // 00471875 push 0x00
    Push(c, 0x0u);  // 00471877 push 0x00
    Push(c, 0x0u);  // 00471879 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00471881);  // 0047187B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00471881 add esp, 0x18
    c.eax = 0xAB7804BAu;  // 00471884 mov eax, 0xAB7804BA
    Push(c, c.eax);  // 00471889 push eax
    Push(c, c.ecx);  // 0047188A push ecx
    c.eax = c.esp;  // 0047188B mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 0047188D mov [esp+0x7C], esp
    W32(c.eax, c.ebp);  // 00471891 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x00471898);  // 00471893 call 0x0011E570
    c.ecx = R32(0x921D04u);  // 00471898 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0047189E add esp, 0x08
    if (c.ecx != 0) {  // 004718A3 jz 0x004718AA
        c.ecx = c.ecx + 0x4u;  // 004718A5 add ecx, 0x04
        goto loc_004718AC;  // 004718A8 jmp 0x004718AC
    }
    c.ecx = 0u;  // 004718AA xor ecx, ecx
loc_004718AC:
    Push(c, c.ecx);  // 004718AC push ecx
    c.eax = c.esp;  // 004718AD mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 004718AF mov [esp+0x78], esp
    Push(c, c.ecx);  // 004718B3 push ecx
    W32(c.eax, 0x7Du);  // 004718B4 mov dword ptr [eax], 0x7D
    c.ecx = R32(c.ecx);  // 004718BA mov ecx, [ecx]
    c.eax = c.esp;  // 004718BC mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 004718BE mov [esp+0x7C], esp
    W32(c.eax, c.ecx);  // 004718C2 mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x004718C9);  // 004718C4 call 0x001A9BF0
    c.esp = c.esp + 0x8u;  // 004718C9 add esp, 0x08
    Push(c, 0x7F9834u);  // 004718CC push 0x7F9834
    c.ecx = c.esp + 0x78u;  // 004718D1 lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x004718DA);  // 004718D5 call 0x0011EB50
    Push(c, 0x0u);  // 004718DA push 0x00
    Push(c, 0x0u);  // 004718DC push 0x00
    Push(c, 0x0u);  // 004718DE push 0x00
    c.edx = c.esp + 0x80u;  // 004718E0 lea edx, [esp+0x80]
    Push(c, 0xD786B4Cu);  // 004718E7 push 0xD786B4C
    Push(c, c.edx);  // 004718EC push edx
    W32(c.esp + 0x7Cu, 0x1u);  // 004718ED mov dword ptr [esp+0x7C], 0x01
    CallAt(c, R32(0x9221C4u), 0x004718FB);  // 004718F5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004718FB add esp, 0x14
    c.ecx = c.esp + 0x74u;  // 004718FE lea ecx, [esp+0x74]
    c.ebx = c.eax;  // 00471902 mov ebx, eax
    W32(c.esp + 0x68u, c.edi);  // 00471904 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x0047190D);  // 00471908 call 0x0011D640
    Push(c, 0x7F9824u);  // 0047190D push 0x7F9824
    c.ecx = c.esp + 0x78u;  // 00471912 lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x0047191B);  // 00471916 call 0x0011EB50
    Push(c, 0x0u);  // 0047191B push 0x00
    Push(c, 0x0u);  // 0047191D push 0x00
    Push(c, 0x0u);  // 0047191F push 0x00
    c.eax = c.esp + 0x80u;  // 00471921 lea eax, [esp+0x80]
    Push(c, 0xD786B4Cu);  // 00471928 push 0xD786B4C
    Push(c, c.eax);  // 0047192D push eax
    W32(c.esp + 0x7Cu, 0x2u);  // 0047192E mov dword ptr [esp+0x7C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0047193C);  // 00471936 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0047193C add esp, 0x14
    c.ecx = c.esp + 0x74u;  // 0047193F lea ecx, [esp+0x74]
    c.esi = c.eax;  // 00471943 mov esi, eax
    W32(c.esp + 0x68u, c.edi);  // 00471945 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x0047194E);  // 00471949 call 0x0011D640
    c.ecx = c.esp + 0x48u;  // 0047194E lea ecx, [esp+0x48]
    Push(c, c.esi);  // 00471952 push esi
    Push(c, c.ecx);  // 00471953 push ecx
    CallAt(c, R32(0x922B20u), 0x0047195A);  // 00471954 call [0x00922B20]
    c.edx = R32(c.eax);  // 0047195A mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0047195C mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0047195F mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 00471963 mov edx, [eax+0x08]
    c.eax = c.esp + 0x5Cu;  // 00471966 lea eax, [esp+0x5C]
    Push(c, c.ebx);  // 0047196A push ebx
    Push(c, c.eax);  // 0047196B push eax
    W32(c.esp + 0x38u, c.ecx);  // 0047196C mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00471970 mov [esp+0x3C], edx
    CallAt(c, R32(0x922B20u), 0x0047197A);  // 00471974 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0047197A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0047197C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0047197F mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 00471982 mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00471986 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 0047198C subss xmm0, [esp+0x3C]
    W32(c.esp + 0x28u, c.ecx);  // 00471992 mov [esp+0x28], ecx
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 00471996 movss xmm2, dword ptr [esp+0x28]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x34u);  // 0047199C subss xmm2, [esp+0x34]
    W32(c.esp + 0x2Cu, c.edx);  // 004719A2 mov [esp+0x2C], edx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 004719A6 movss xmm1, dword ptr [esp+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 004719AC subss xmm1, [esp+0x38]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004719B2 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004719B8 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x40u;  // 004719C0 lea ecx, [esp+0x40]
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 004719C4 movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 004719CA movss [esp+0x44], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004719D0 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004719D6 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004719DC movss [esp+0x30], xmm0
    Push(c, c.ecx);  // 004719E2 push ecx
    c.edx = c.esp + 0x2Cu;  // 004719E3 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004719E7 push edx
    CallAt(c, R32(0x922280u), 0x004719EE);  // 004719E8 call [0x00922280]
    c.esp = c.esp + 0x18u;  // 004719EE add esp, 0x18
    Push(c, 0x7F9810u);  // 004719F1 push 0x7F9810
    c.ecx = c.esp + 0x78u;  // 004719F6 lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x004719FF);  // 004719FA call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 004719FF mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00471A03 mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 00471A07 mov edx, [esp+0x20]
    Push(c, 0x0u);  // 00471A0B push 0x00
    W32(c.esp + 0x34u, c.eax);  // 00471A0D mov [esp+0x34], eax
    Push(c, 0x0u);  // 00471A11 push 0x00
    c.eax = c.esp + 0x38u;  // 00471A13 lea eax, [esp+0x38]
    W32(c.esp + 0x3Cu, c.ecx);  // 00471A17 mov [esp+0x3C], ecx
    Push(c, c.eax);  // 00471A1B push eax
    c.ecx = c.esp + 0x80u;  // 00471A1C lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 00471A23 push ecx
    Push(c, c.esi);  // 00471A24 push esi
    W32(c.esp + 0x7Cu, 0x3u);  // 00471A25 mov dword ptr [esp+0x7C], 0x03
    W32(c.esp + 0x4Cu, c.edx);  // 00471A2D mov [esp+0x4C], edx
    CallAt(c, R32(0x9221E0u), 0x00471A37);  // 00471A31 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 00471A37 add esp, 0x14
    c.ecx = c.esp + 0x74u;  // 00471A3A lea ecx, [esp+0x74]
    W32(c.esp + 0x68u, c.edi);  // 00471A3E mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x00471A47);  // 00471A42 call 0x0011D640
    Push(c, 0x7F97F4u);  // 00471A47 push 0x7F97F4
    c.ecx = c.esp + 0x78u;  // 00471A4C lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x00471A55);  // 00471A50 call 0x0011EB50
    Push(c, 0x0u);  // 00471A55 push 0x00
    Push(c, 0x0u);  // 00471A57 push 0x00
    Push(c, 0x0u);  // 00471A59 push 0x00
    c.edx = c.esp + 0x80u;  // 00471A5B lea edx, [esp+0x80]
    Push(c, c.edx);  // 00471A62 push edx
    Push(c, c.esi);  // 00471A63 push esi
    W32(c.esp + 0x7Cu, 0x4u);  // 00471A64 mov dword ptr [esp+0x7C], 0x04
    CallAt(c, R32(0x9221DCu), 0x00471A72);  // 00471A6C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00471A72 add esp, 0x14
    c.ecx = c.esp + 0x74u;  // 00471A75 lea ecx, [esp+0x74]
    W32(c.esp + 0x68u, c.edi);  // 00471A79 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x00471A82);  // 00471A7D call 0x0011D640
    Push(c, 0x7F97E8u);  // 00471A82 push 0x7F97E8
    c.ecx = c.esp + 0x78u;  // 00471A87 lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x00471A90);  // 00471A8B call 0x0011EB50
    Push(c, 0x0u);  // 00471A90 push 0x00
    Push(c, 0x0u);  // 00471A92 push 0x00
    Push(c, 0x0u);  // 00471A94 push 0x00
    c.eax = c.esp + 0x80u;  // 00471A96 lea eax, [esp+0x80]
    Push(c, 0x93C97595u);  // 00471A9D push 0x93C97595
    Push(c, c.eax);  // 00471AA2 push eax
    W32(c.esp + 0x7Cu, 0x5u);  // 00471AA3 mov dword ptr [esp+0x7C], 0x05
    CallAt(c, R32(0x9221C4u), 0x00471AB1);  // 00471AAB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00471AB1 add esp, 0x14
    c.ecx = c.esp + 0x74u;  // 00471AB4 lea ecx, [esp+0x74]
    c.esi = c.eax;  // 00471AB8 mov esi, eax
    W32(c.esp + 0x68u, c.edi);  // 00471ABA mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x00471AC3);  // 00471ABE call 0x0011D640
    Push(c, 0x3F000000u);  // 00471AC3 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00471ACD);  // 00471AC8 call 0x0011E4F0
    LoadSS(c, 0, R32(0x7F97E4u));  // 00471ACD movss xmm0, dword ptr [0x007F97E4]
    Push(c, 0x0u);  // 00471AD5 push 0x00
    Push(c, 0x3F800000u);  // 00471AD7 push 0x3F800000
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00471ADC movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7F97E0u));  // 00471AE2 movss xmm0, dword ptr [0x007F97E0]
    Push(c, 0x3FA00000u);  // 00471AEA push 0x3FA00000
    c.ecx = c.esp + 0x4Cu;  // 00471AEF lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00471AF3 push ecx
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00471AF4 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x7F97DCu));  // 00471AFA movss xmm0, dword ptr [0x007F97DC]
    Push(c, c.esi);  // 00471B02 push esi
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00471B03 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x9227A8u), 0x00471B0F);  // 00471B09 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 00471B0F add esp, 0x14
    c.eax = c.esp;  // 00471B12 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 00471B14 mov [esp+0x78], esp
    W32(c.eax, c.ebp);  // 00471B18 mov [eax], ebp
    CallAt(c, 0x0046C3F0, 0x00471B1F);  // 00471B1A call 0x0046C3F0
    c.ecx = R32(c.esp + 0x64u);  // 00471B1F mov ecx, [esp+0x64]
    c.esp = c.esp + 0x4u;  // 00471B23 add esp, 0x04
    c.edi = Pop(c);  // 00471B26 pop edi
    c.esi = Pop(c);  // 00471B27 pop esi
    c.ebp = Pop(c);  // 00471B28 pop ebp
    W32(c.fs_base, c.ecx);  // 00471B29 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00471B30 pop ebx
    c.esp = c.esp + 0x5Cu;  // 00471B31 add esp, 0x5C
    return Ret(c);  // 00471B34 ret
}

// BroLvl_oran_TerminateThread_GetCurrentThreadHandle_targetname (004742A0): calls the script interface's Scr_TerminateThread, the script interface's Scr_GetCurrentThreadHandle, ScrString_CopyAppendInt ("targetname"), the script interface's GScr_GetNode, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, ScrString_CopyAppendInt ("targetname"), the script interface's GScr_GetNode, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, ScrString_CopyAppendInt ("targetname"), the script interface's GScr_GetNode, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, ScrString_CopyAppendInt ("targetname"), the script interface's GScr_GetNode, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode; in an SEH frame, its script strings released
void BroLvl_oran_TerminateThread_GetCurrentThreadHandle_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004742A0 push 0xFFFFFFFF
    Push(c, 0x340002u);  // 004742A2 push 0x340002
    c.eax = R32(c.fs_base);  // 004742A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004742AD push eax
    W32(c.fs_base, c.esp);  // 004742AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004742B5 sub esp, 0x0C
    Push(c, c.ebx);  // 004742B8 push ebx
    Push(c, c.ebp);  // 004742B9 push ebp
    Push(c, c.esi);  // 004742BA push esi
    Push(c, c.edi);  // 004742BB push edi
    c.eax = R32(0x921D04u);  // 004742BC mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x8ACu);  // 004742C1 mov eax, [eax+0x8AC]
    c.ebp = 0u;  // 004742C7 xor ebp, ebp
    ua = c.eax; ub = 0xFEFEFEFEu;
    W32(c.esp + 0x24u, c.ebp);  // 004742CE mov [esp+0x24], ebp
    if (ua != ub) {  // 004742D2 jz 0x004742DE
        Push(c, c.eax);  // 004742D4 push eax
        CallAt(c, R32(0x9221A0u), 0x004742DB);  // 004742D5 call [0x009221A0]
        c.esp = c.esp + 0x4u;  // 004742DB add esp, 0x04
    }
    CallAt(c, R32(0x92219Cu), 0x004742E4);  // 004742DE call [0x0092219C]
    c.ecx = R32(0x921D04u);  // 004742E4 mov ecx, [0x00921D04]
    W32(c.ecx + 0x8ACu, c.eax);  // 004742EA mov [ecx+0x8AC], eax
    Push(c, 0x82DDA8u);  // 004742F0 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004742F5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004742FE);  // 004742F9 call 0x0011EB50
    c.esi = R32(c.esp + 0x38u);  // 004742FE mov esi, [esp+0x38]
    Push(c, c.esi);  // 00474302 push esi
    c.edx = c.esp + 0x34u;  // 00474303 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00474307 push edx
    c.eax = c.esp + 0x20u;  // 00474308 lea eax, [esp+0x20]
    SetLow8(c.ebx, 0x1u);  // 0047430C mov bl, 0x01
    Push(c, c.eax);  // 0047430E push eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0047430F mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011B1C0, 0x00474318);  // 00474313 call 0x0011B1C0
    Push(c, c.ebp);  // 00474318 push ebp
    Push(c, c.ebp);  // 00474319 push ebp
    c.ecx = c.esp + 0x28u;  // 0047431A lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0047431E push ecx
    Push(c, c.eax);  // 0047431F push eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00474320 mov byte ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221CCu), 0x0047432B);  // 00474325 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 0047432B add esp, 0x1C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 00474331 mov [esp+0x10], eax
    if (ua == ub) {  // 00474335 jnz 0x0047433B
        W32(c.esp + 0x10u, c.ebp);  // 00474337 mov [esp+0x10], ebp
    }
    c.edi = R32(0x921D04u);  // 0047433B mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 00474341 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 00474347 add edi, 0x8C8
    if (c.esi >= c.eax) {  // 0047434F jb 0x00474360
        c.eax = c.esi + 0x4u;  // 00474351 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00474354 push eax
        c.ecx = c.esi + 0x1u;  // 00474355 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00474358 push ecx
        c.ecx = c.edi;  // 00474359 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00474360);  // 0047435B call 0x00015A90
    }
    c.edx = R32(c.edi);  // 00474360 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00474362 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00474365 mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 00474367 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0047436B push ecx
    Push(c, c.eax);  // 0047436C push eax
    CallAt(c, R32(0x922688u), 0x00474373);  // 0047436D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00474373 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00474376 lea ecx, [esp+0x18]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0047437A mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00474383);  // 0047437E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00474383 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 00474387 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x00474391);  // 0047438C call 0x0011D640
    c.edi = R32(c.esp + 0x34u);  // 00474391 mov edi, [esp+0x34]
    Push(c, c.edi);  // 00474395 push edi
    CallAt(c, 0x0011E4F0, 0x0047439B);  // 00474396 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0047439B add esp, 0x04
    Push(c, 0x82DDA8u);  // 0047439E push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004743A3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004743AC);  // 004743A7 call 0x0011EB50
    c.esi = R32(c.esp + 0x3Cu);  // 004743AC mov esi, [esp+0x3C]
    Push(c, c.esi);  // 004743B0 push esi
    c.edx = c.esp + 0x34u;  // 004743B1 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004743B5 push edx
    c.eax = c.esp + 0x20u;  // 004743B6 lea eax, [esp+0x20]
    SetLow8(c.ebx, 0x3u);  // 004743BA mov bl, 0x03
    Push(c, c.eax);  // 004743BC push eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004743BD mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011B1C0, 0x004743C6);  // 004743C1 call 0x0011B1C0
    Push(c, c.ebp);  // 004743C6 push ebp
    Push(c, c.ebp);  // 004743C7 push ebp
    c.ecx = c.esp + 0x28u;  // 004743C8 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004743CC push ecx
    Push(c, c.eax);  // 004743CD push eax
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 004743CE mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221CCu), 0x004743D9);  // 004743D3 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 004743D9 add esp, 0x1C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x38u, c.eax);  // 004743DF mov [esp+0x38], eax
    if (ua == ub) {  // 004743E3 jnz 0x004743E9
        W32(c.esp + 0x38u, c.ebp);  // 004743E5 mov [esp+0x38], ebp
    }
    c.ebp = R32(0x921D04u);  // 004743E9 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x8D0u);  // 004743EF mov eax, [ebp+0x8D0]
    c.ebp = c.ebp + 0x8C8u;  // 004743F5 add ebp, 0x8C8
    if (c.esi >= c.eax) {  // 004743FD jb 0x0047440E
        c.eax = c.esi + 0x4u;  // 004743FF lea eax, [esi+0x04]
        Push(c, c.eax);  // 00474402 push eax
        c.ecx = c.esi + 0x1u;  // 00474403 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00474406 push ecx
        c.ecx = c.ebp;  // 00474407 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0047440E);  // 00474409 call 0x00015A90
    }
    c.edx = R32(c.ebp);  // 0047440E mov edx, [ebp]
    c.eax = c.edx + c.esi * 4;  // 00474411 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00474414 mov eax, [eax]
    c.ecx = c.esp + 0x38u;  // 00474416 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0047441A push ecx
    Push(c, c.eax);  // 0047441B push eax
    CallAt(c, R32(0x922688u), 0x00474422);  // 0047441C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00474422 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00474425 lea ecx, [esp+0x18]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00474429 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00474432);  // 0047442D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00474432 lea ecx, [esp+0x14]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 00474436 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x00474440);  // 0047443B call 0x0011D640
    Push(c, c.edi);  // 00474440 push edi
    CallAt(c, 0x0011E4F0, 0x00474446);  // 00474441 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00474446 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00474449 push 0x82DDA8
    c.ecx = c.esp + 0x40u;  // 0047444E lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x00474457);  // 00474452 call 0x0011EB50
    c.esi = R32(c.esp + 0x40u);  // 00474457 mov esi, [esp+0x40]
    Push(c, c.esi);  // 0047445B push esi
    c.edx = c.esp + 0x34u;  // 0047445C lea edx, [esp+0x34]
    Push(c, c.edx);  // 00474460 push edx
    c.eax = c.esp + 0x20u;  // 00474461 lea eax, [esp+0x20]
    SetLow8(c.ebx, 0x5u);  // 00474465 mov bl, 0x05
    Push(c, c.eax);  // 00474467 push eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00474468 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011B1C0, 0x00474471);  // 0047446C call 0x0011B1C0
    Push(c, 0x0u);  // 00474471 push 0x00
    Push(c, 0x0u);  // 00474473 push 0x00
    c.ecx = c.esp + 0x50u;  // 00474475 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00474479 push ecx
    Push(c, c.eax);  // 0047447A push eax
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 0047447B mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9221CCu), 0x00474486);  // 00474480 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 00474486 add esp, 0x1C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x38u, c.eax);  // 0047448C mov [esp+0x38], eax
    if (ua == ub) {  // 00474490 jnz 0x0047449A
        W32(c.esp + 0x38u, 0x0u);  // 00474492 mov dword ptr [esp+0x38], 0x00
    }
    c.ebp = R32(0x921D04u);  // 0047449A mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x8D0u);  // 004744A0 mov eax, [ebp+0x8D0]
    c.ebp = c.ebp + 0x8C8u;  // 004744A6 add ebp, 0x8C8
    if (c.esi >= c.eax) {  // 004744AE jb 0x004744BF
        c.eax = c.esi + 0x4u;  // 004744B0 lea eax, [esi+0x04]
        Push(c, c.eax);  // 004744B3 push eax
        c.ecx = c.esi + 0x1u;  // 004744B4 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 004744B7 push ecx
        c.ecx = c.ebp;  // 004744B8 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004744BF);  // 004744BA call 0x00015A90
    }
    c.edx = R32(c.ebp);  // 004744BF mov edx, [ebp]
    c.eax = c.edx + c.esi * 4;  // 004744C2 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 004744C5 mov eax, [eax]
    c.ecx = c.esp + 0x38u;  // 004744C7 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004744CB push ecx
    Push(c, c.eax);  // 004744CC push eax
    CallAt(c, R32(0x922688u), 0x004744D3);  // 004744CD call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004744D3 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004744D6 lea ecx, [esp+0x18]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 004744DA mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x004744E3);  // 004744DE call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 004744E3 lea ecx, [esp+0x3C]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 004744E7 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x004744F1);  // 004744EC call 0x0011D640
    Push(c, c.edi);  // 004744F1 push edi
    CallAt(c, 0x0011E4F0, 0x004744F7);  // 004744F2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004744F7 add esp, 0x04
    Push(c, 0x82DDA8u);  // 004744FA push 0x82DDA8
    c.ecx = c.esp + 0x40u;  // 004744FF lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x00474508);  // 00474503 call 0x0011EB50
    c.esi = R32(c.esp + 0x44u);  // 00474508 mov esi, [esp+0x44]
    Push(c, c.esi);  // 0047450C push esi
    c.edx = c.esp + 0x34u;  // 0047450D lea edx, [esp+0x34]
    Push(c, c.edx);  // 00474511 push edx
    c.eax = c.esp + 0x48u;  // 00474512 lea eax, [esp+0x48]
    SetLow8(c.ebx, 0x7u);  // 00474516 mov bl, 0x07
    Push(c, c.eax);  // 00474518 push eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00474519 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011B1C0, 0x00474522);  // 0047451D call 0x0011B1C0
    Push(c, 0x0u);  // 00474522 push 0x00
    Push(c, 0x0u);  // 00474524 push 0x00
    c.ecx = c.esp + 0x50u;  // 00474526 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0047452A push ecx
    Push(c, c.eax);  // 0047452B push eax
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 0047452C mov byte ptr [esp+0x40], 0x08
    CallAt(c, R32(0x9221CCu), 0x00474537);  // 00474531 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 00474537 add esp, 0x1C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x38u, c.eax);  // 0047453D mov [esp+0x38], eax
    if (ua == ub) {  // 00474541 jnz 0x0047454B
        W32(c.esp + 0x38u, 0x0u);  // 00474543 mov dword ptr [esp+0x38], 0x00
    }
    c.edi = R32(0x921D04u);  // 0047454B mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 00474551 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 00474557 add edi, 0x8C8
    if (c.esi >= c.eax) {  // 0047455F jb 0x00474570
        c.eax = c.esi + 0x4u;  // 00474561 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00474564 push eax
        c.ecx = c.esi + 0x1u;  // 00474565 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00474568 push ecx
        c.ecx = c.edi;  // 00474569 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00474570);  // 0047456B call 0x00015A90
    }
    c.edx = R32(c.edi);  // 00474570 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00474572 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00474575 mov eax, [eax]
    c.ecx = c.esp + 0x38u;  // 00474577 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0047457B push ecx
    Push(c, c.eax);  // 0047457C push eax
    CallAt(c, R32(0x922688u), 0x00474583);  // 0047457D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00474583 add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 00474586 lea ecx, [esp+0x40]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0047458A mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00474593);  // 0047458E call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 00474593 lea ecx, [esp+0x3C]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 00474597 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x004745A1);  // 0047459C call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 004745A1 lea ecx, [esp+0x30]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004745A5 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004745B2);  // 004745AD call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 004745B2 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 004745B6 pop edi
    c.esi = Pop(c);  // 004745B7 pop esi
    c.ebp = Pop(c);  // 004745B8 pop ebp
    c.ebx = Pop(c);  // 004745B9 pop ebx
    W32(c.fs_base, c.ecx);  // 004745BA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 004745C1 add esp, 0x18
    return Ret(c);  // 004745C4 ret
}

// BroLvl_oran_RandomBoneHits (004775B0): calls Scr_EndOnString ("death"), the script interface's GScr_IsSentient, the script interface's GScr_IsAlive, the script interface's Scr_RandomFloat, Scr_Wait, DynArray_ReserveString_PROLOGUE, DynArray_ReserveString_PROLOGUE ("Bip01 R Thigh"), DynArray_ReserveString_PROLOGUE ("Bip01 Head"), DynArray_ReserveString_PROLOGUE ("Bip01 L Thigh"), DynArray_ReserveString_PROLOGUE ("Bip01 Pelvis"), DynArray_ReserveString_PROLOGUE ("Bip01 R Forearm"), the script interface's Scr_RandomInt ("Bip01 L Clavicle"), the script interface's Scr_RandomInt, DynArray_ReserveString_PROLOGUE, the script interface's GScr_GetTagOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomInt, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released
void BroLvl_oran_RandomBoneHits(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004775B0 push 0xFFFFFFFF
    Push(c, 0x34035Au);  // 004775B2 push 0x34035A
    c.eax = R32(c.fs_base);  // 004775B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004775BD push eax
    W32(c.fs_base, c.esp);  // 004775BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 004775C5 sub esp, 0x28
    Push(c, c.ebx);  // 004775C8 push ebx
    c.ebx = R32(c.esp + 0x3Cu);  // 004775C9 mov ebx, [esp+0x3C]
    Push(c, c.ebp);  // 004775CD push ebp
    Push(c, c.esi);  // 004775CE push esi
    Push(c, c.edi);  // 004775CF push edi
    Push(c, 0x831F60u);  // 004775D0 push 0x831F60
    Push(c, c.ecx);  // 004775D5 push ecx
    c.eax = c.esp;  // 004775D6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004775D8 mov [esp+0x18], esp
    W32(c.eax, c.ebx);  // 004775DC mov [eax], ebx
    CallAt(c, 0x0011D930, 0x004775E3);  // 004775DE call 0x0011D930
    Push(c, c.ebx);  // 004775E3 push ebx
    CallAt(c, R32(0x922220u), 0x004775EA);  // 004775E4 call [0x00922220]
    c.esp = c.esp + 0xCu;  // 004775EA add esp, 0x0C
    if (c.eax == 0) goto loc_0047789C;  // 004775EF jz 0x0047789C
    Push(c, c.ebx);  // 004775F5 push ebx
    CallAt(c, R32(0x922210u), 0x004775FC);  // 004775F6 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004775FC add esp, 0x04
    if (c.eax == 0) goto loc_0047789C;  // 00477601 jz 0x0047789C
    c.ecx = R32(c.esp + 0x50u);  // 00477607 mov ecx, [esp+0x50]
    W32(c.esp + 0x48u, c.ecx);  // 0047760B mov [esp+0x48], ecx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0047760F movss xmm0, dword ptr [esp+0x48]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0047761C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00477620 jnp 0x00477634
        Push(c, c.ecx);  // 00477622 push ecx
        CallAt(c, R32(0x922230u), 0x00477629);  // 00477623 call [0x00922230]
        FstpF(c, c.esp);  // 00477629 fstp [esp]
        CallAt(c, 0x0011E4F0, 0x00477631);  // 0047762C call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00477631 add esp, 0x04
    }
    c.ebp = 0u;  // 00477634 xor ebp, ebp
    W32(c.esp + 0x14u, c.ebp);  // 00477636 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 0047763A mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0047763E mov [esp+0x1C], ebp
    Push(c, 0x4u);  // 00477642 push 0x04
    Push(c, 0x1u);  // 00477644 push 0x01
    c.ecx = c.esp + 0x1Cu;  // 00477646 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.ebp);  // 0047764A mov [esp+0x48], ebp
    CallAt(c, 0x0045C2E0, 0x00477653);  // 0047764E call 0x0045C2E0
    c.edi = R32(c.esp + 0x14u);  // 00477653 mov edi, [esp+0x14]
    Push(c, 0x83C69Cu);  // 00477657 push 0x83C69C
    c.ecx = c.edi;  // 0047765C mov ecx, edi
    CallAt(c, 0x0011DD20, 0x00477663);  // 0047765E call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x1u) {  // 00477668 jnbe 0x0047767B
        Push(c, 0x5u);  // 0047766A push 0x05
        Push(c, 0x2u);  // 0047766C push 0x02
        c.ecx = c.esp + 0x1Cu;  // 0047766E lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00477677);  // 00477672 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 00477677 mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x4u;  // 0047767B lea ecx, [edi+0x04]
    Push(c, 0x83C714u);  // 0047767E push 0x83C714
    CallAt(c, 0x0011DD20, 0x00477688);  // 00477683 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x2u) {  // 0047768D jnbe 0x004776A0
        Push(c, 0x6u);  // 0047768F push 0x06
        Push(c, 0x3u);  // 00477691 push 0x03
        c.ecx = c.esp + 0x1Cu;  // 00477693 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0047769C);  // 00477697 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 0047769C mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x8u;  // 004776A0 lea ecx, [edi+0x08]
    Push(c, 0x83C6BCu);  // 004776A3 push 0x83C6BC
    CallAt(c, 0x0011DD20, 0x004776AD);  // 004776A8 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x3u) {  // 004776B2 jnbe 0x004776C5
        Push(c, 0x7u);  // 004776B4 push 0x07
        Push(c, 0x4u);  // 004776B6 push 0x04
        c.ecx = c.esp + 0x1Cu;  // 004776B8 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x004776C1);  // 004776BC call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 004776C1 mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0xCu;  // 004776C5 lea ecx, [edi+0x0C]
    Push(c, 0x832A30u);  // 004776C8 push 0x832A30
    CallAt(c, 0x0011DD20, 0x004776D2);  // 004776CD call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x4u) {  // 004776D7 jnbe 0x004776EA
        Push(c, 0x8u);  // 004776D9 push 0x08
        Push(c, 0x5u);  // 004776DB push 0x05
        c.ecx = c.esp + 0x1Cu;  // 004776DD lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x004776E6);  // 004776E1 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 004776E6 mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x10u;  // 004776EA lea ecx, [edi+0x10]
    Push(c, 0x83C6CCu);  // 004776ED push 0x83C6CC
    CallAt(c, 0x0011DD20, 0x004776F7);  // 004776F2 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x5u) {  // 004776FC jnbe 0x0047770F
        Push(c, 0x9u);  // 004776FE push 0x09
        Push(c, 0x6u);  // 00477700 push 0x06
        c.ecx = c.esp + 0x1Cu;  // 00477702 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0047770B);  // 00477706 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 0047770B mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x14u;  // 0047770F lea ecx, [edi+0x14]
    Push(c, 0x7F9D10u);  // 00477712 push 0x7F9D10
    CallAt(c, 0x0011DD20, 0x0047771C);  // 00477717 call 0x0011DD20
    Push(c, 0x5u);  // 0047771C push 0x05
    CallAt(c, R32(0x92222Cu), 0x00477724);  // 0047771E call [0x0092222C]
    c.eax = c.eax + 0x3u;  // 00477724 add eax, 0x03
    c.ecx = 0u;  // 00477727 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00477729 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0047772E setnle cl
    c.eax = c.ecx;  // 00477731 mov eax, ecx
    if (c.eax == c.ebp) goto loc_0047781A;  // 00477735 jz 0x0047781A
    goto loc_00477740;  // 0047773B jmp 0x00477740
loc_00477740:
    c.edx = R32(c.esp + 0x1Cu);  // 00477740 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 00477744 push edx
    CallAt(c, R32(0x92222Cu), 0x0047774B);  // 00477745 call [0x0092222C]
    c.esi = c.eax;  // 0047774B mov esi, eax
    c.eax = R32(c.esp + 0x20u);  // 0047774D mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00477751 add esp, 0x04
    if (c.esi >= c.eax) {  // 00477756 jb 0x0047776D
        c.eax = c.esi + 0x4u;  // 00477758 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0047775B push eax
        c.ecx = c.esi + 0x1u;  // 0047775C lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0047775F push ecx
        c.ecx = c.esp + 0x1Cu;  // 00477760 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00477769);  // 00477764 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 00477769 mov edi, [esp+0x14]
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0047776D movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.edi + c.esi * 4;  // 00477775 lea eax, [edi+esi*4]
    Push(c, c.eax);  // 00477778 push eax
    c.edx = c.esp + 0x24u;  // 00477779 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0047777D push edx
    Push(c, c.ebx);  // 0047777E push ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0047777F movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00477785 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0047778B movss [esp+0x34], xmm0
    CallAt(c, R32(0x92261Cu), 0x00477797);  // 00477791 call [0x0092261C]
    Push(c, 0x18u);  // 00477797 push 0x18
    CallAt(c, R32(0x922928u), 0x0047779F);  // 00477799 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0047779F add esp, 0x10
    if (c.eax != 0) {  // 004777A4 jz 0x004777CF
        c.edx = R32(c.esp + 0x20u);  // 004777A6 mov edx, [esp+0x20]
        c.ecx = c.eax + 0xCu;  // 004777AA lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 004777AD mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x46D090u);  // 004777B3 mov dword ptr [eax+0x04], 0x46D090
        W32(c.eax + 0x8u, c.ebx);  // 004777BA mov [eax+0x08], ebx
        W32(c.ecx, c.edx);  // 004777BD mov [ecx], edx
        c.edx = R32(c.esp + 0x24u);  // 004777BF mov edx, [esp+0x24]
        W32(c.ecx + 0x4u, c.edx);  // 004777C3 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x28u);  // 004777C6 mov edx, [esp+0x28]
        W32(c.ecx + 0x8u, c.edx);  // 004777CA mov [ecx+0x08], edx
        goto loc_004777D1;  // 004777CD jmp 0x004777D1
    }
    c.eax = 0u;  // 004777CF xor eax, eax
loc_004777D1:
    Push(c, 0x0u);  // 004777D1 push 0x00
    Push(c, c.eax);  // 004777D3 push eax
    Push(c, c.ebx);  // 004777D4 push ebx
    Push(c, 0x0u);  // 004777D5 push 0x00
    Push(c, 0x0u);  // 004777D7 push 0x00
    Push(c, 0x0u);  // 004777D9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004777E1);  // 004777DB call [0x0092216C]
    Push(c, 0x3E800000u);  // 004777E1 push 0x3E800000
    CallAt(c, R32(0x922230u), 0x004777EC);  // 004777E6 call [0x00922230]
    FstpF(c, c.esp + 0x18u);  // 004777EC fstp [esp+0x18]
    c.esp = c.esp + 0x18u;  // 004777F0 add esp, 0x18
    CallAt(c, 0x0011E4F0, 0x004777F8);  // 004777F3 call 0x0011E4F0
    Push(c, 0x5u);  // 004777F8 push 0x05
    c.ebp = c.ebp + 1u;  // 004777FA inc ebp
    CallAt(c, R32(0x92222Cu), 0x00477801);  // 004777FB call [0x0092222C]
    c.eax = c.eax + 0x3u;  // 00477801 add eax, 0x03
    c.ecx = 0u;  // 00477804 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 00477806 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 0047780B setl cl
    c.eax = c.ecx;  // 0047780E mov eax, ecx
    if (c.eax != 0) goto loc_00477740;  // 00477812 jnz 0x00477740
    c.ebp = 0u;  // 00477818 xor ebp, ebp
loc_0047781A:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4Cu)));  // 0047781A mov al, byte ptr [esp+0x4C]
    if ((c.eax & 0xFF) != 0) {  // 00477820 jz 0x0047786C
        c.edx = c.esp + 0x2Cu;  // 00477822 lea edx, [esp+0x2C]
        Push(c, c.ebx);  // 00477826 push ebx
        Push(c, c.edx);  // 00477827 push edx
        CallAt(c, R32(0x922B20u), 0x0047782E);  // 00477828 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0047782E mov ecx, [eax]
        W32(c.esp + 0x28u, c.ecx);  // 00477830 mov [esp+0x28], ecx
        c.edx = R32(c.eax + 0x4u);  // 00477834 mov edx, [eax+0x04]
        W32(c.esp + 0x2Cu, c.edx);  // 00477837 mov [esp+0x2C], edx
        c.eax = R32(c.eax + 0x8u);  // 0047783B mov eax, [eax+0x08]
        Push(c, c.ebx);  // 0047783E push ebx
        W32(c.esp + 0x34u, c.eax);  // 0047783F mov [esp+0x34], eax
        CallAt(c, R32(0x922B90u), 0x00477849);  // 00477843 call [0x00922B90]
        c.eax = c.eax + 0x32u;  // 00477849 add eax, 0x32
        W32(c.esp + 0x54u, c.eax);  // 0047784C mov [esp+0x54], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x54u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00477850 fild [esp+0x54]
        c.ecx = c.esp + 0x2Cu;  // 00477854 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 00477858 push ecx
        FstpF(c, c.esp + 0x58u);  // 00477859 fstp [esp+0x58]
        c.edx = R32(c.esp + 0x58u);  // 0047785D mov edx, [esp+0x58]
        Push(c, c.edx);  // 00477861 push edx
        Push(c, c.ebx);  // 00477862 push ebx
        CallAt(c, R32(0x922558u), 0x00477869);  // 00477863 call [0x00922558]
        c.esp = c.esp + 0x18u;  // 00477869 add esp, 0x18
    }
    ua = c.edi; ub = c.ebp;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0047786E mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua == ub) goto loc_0047789C;  // 00477876 jz 0x0047789C
    c.eax = R32(c.esp + 0x1Cu);  // 00477878 mov eax, [esp+0x1C]
    c.ebx = c.edi + c.eax * 4;  // 0047787C lea ebx, [edi+eax*4]
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 00477881 mov esi, edi
    if (ua == ub) goto loc_00477893;  // 00477883 jz 0x00477893
loc_00477885:
    c.ecx = c.esi;  // 00477885 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0047788C);  // 00477887 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0047788C add esi, 0x04
    if (c.esi != c.ebx) goto loc_00477885;  // 00477891 jnz 0x00477885
loc_00477893:
    Push(c, c.edi);  // 00477893 push edi
    CallAt(c, 0x002F5E10, 0x00477899);  // 00477894 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00477899 add esp, 0x04
loc_0047789C:
    c.ecx = R32(c.esp + 0x38u);  // 0047789C mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 004778A0 pop edi
    c.esi = Pop(c);  // 004778A1 pop esi
    c.ebp = Pop(c);  // 004778A2 pop ebp
    W32(c.fs_base, c.ecx);  // 004778A3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004778AA pop ebx
    c.esp = c.esp + 0x34u;  // 004778AB add esp, 0x34
    return Ret(c);  // 004778AE ret
}

// BroLvl_oran_FlakvierlingGuys_2 (0047A250): calls Scr_Wait, Scr_GetEntArray ("flakvierling_guy_0"), DynArray_Resize, the script interface's GScr_IsAlive, Scr_GetEntArray ("flakvierling_guy_1"), DynArray_Resize, the script interface's GScr_IsAlive, the script interface's Scr_Call2FE3B0ByName (11 times), the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0xFFFFFFFF, 0x3FC00000, 0x17B537DE, 0x70BDA9B7, 0x70BDA9B6, 0x70BDA9B9, 0x70BDA9B8, 0x70BDA9BB, 0x70BDA9BA, 0x70BDA9BD, 0x70BDA9BC, 0x70BDA9BF, 0x9B9C2F68); sets to 1 the byte +0x44 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_FlakvierlingGuys_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0047A250 push 0xFFFFFFFF
    Push(c, 0x34063Fu);  // 0047A252 push 0x34063F
    c.eax = R32(c.fs_base);  // 0047A257 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047A25D push eax
    W32(c.fs_base, c.esp);  // 0047A25E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0047A265 sub esp, 0x1C
    Push(c, c.ebx);  // 0047A268 push ebx
    c.ebx = 0u;  // 0047A269 xor ebx, ebx
    Push(c, c.ebp);  // 0047A26B push ebp
    W32(c.esp + 0x10u, 0xAu);  // 0047A26C mov dword ptr [esp+0x10], 0x0A
    W32(c.esp + 0x18u, c.ebx);  // 0047A274 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0047A278 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0047A27C mov [esp+0x20], ebx
    c.ebp = 0x2D36ED4Eu;  // 0047A280 mov ebp, 0x2D36ED4E
    Push(c, c.esi);  // 0047A285 push esi
    W32(c.esp + 0x30u, c.ebx);  // 0047A286 mov [esp+0x30], ebx
    W32(c.esp + 0x18u, c.ebp);  // 0047A28A mov [esp+0x18], ebp
    Push(c, c.edi);  // 0047A28E push edi
loc_0047A290:
    Push(c, 0x3FC00000u);  // 0047A290 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0047A29A);  // 0047A295 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0047A29A add esp, 0x04
    Push(c, 0x7FA22Cu);  // 0047A29D push 0x7FA22C
    c.ecx = c.esp + 0x14u;  // 0047A2A2 lea ecx, [esp+0x14]
    c.edi = 0u;  // 0047A2A6 xor edi, edi
    CallAt(c, 0x0011EB50, 0x0047A2AD);  // 0047A2A8 call 0x0011EB50
    Push(c, c.ebx);  // 0047A2AD push ebx
    c.eax = c.esp + 0x24u;  // 0047A2AE lea eax, [esp+0x24]
    Push(c, c.eax);  // 0047A2B2 push eax
    c.ecx = c.esp + 0x18u;  // 0047A2B3 lea ecx, [esp+0x18]
    Push(c, c.ebp);  // 0047A2B7 push ebp
    Push(c, c.ecx);  // 0047A2B8 push ecx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0047A2B9 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x0047A2C3);  // 0047A2BE call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0047A2C3 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0047A2C6 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0047A2CA mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0047A2D3);  // 0047A2CE call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 0047A2D3 mov eax, [esp+0x28]
    c.ecx = 0u;  // 0047A2D7 xor ecx, ecx
    c.esi = 0u;  // 0047A2D9 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0047A2DD setnle cl
    if (c.ecx == c.ebx) goto loc_0047A321;  // 0047A2E2 jz 0x0047A321
loc_0047A2E4:
    if (c.esi >= c.eax) {  // 0047A2E6 jb 0x0047A2F9
        c.eax = c.esi + 0x1u;  // 0047A2E8 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0047A2EB lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0047A2EE push ecx
        Push(c, c.eax);  // 0047A2EF push eax
        c.ecx = c.esp + 0x28u;  // 0047A2F0 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0047A2F9);  // 0047A2F4 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x20u);  // 0047A2F9 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 0047A2FD lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0047A300 mov eax, [eax]
    Push(c, c.eax);  // 0047A302 push eax
    CallAt(c, R32(0x922210u), 0x0047A309);  // 0047A303 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0047A309 add esp, 0x04
    if (c.eax != 0) {  // 0047A30E jz 0x0047A311
        c.edi = c.edi + 1u;  // 0047A310 inc edi
    }
    c.eax = R32(c.esp + 0x28u);  // 0047A311 mov eax, [esp+0x28]
    c.esi = c.esi + 1u;  // 0047A315 inc esi
    c.ecx = 0u;  // 0047A316 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0047A31A setl cl
    if (c.ecx != c.ebx) goto loc_0047A2E4;  // 0047A31F jnz 0x0047A2E4
loc_0047A321:
    Push(c, 0x7FA218u);  // 0047A321 push 0x7FA218
    c.ecx = c.esp + 0x18u;  // 0047A326 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0047A32F);  // 0047A32A call 0x0011EB50
    c.ecx = R32(c.esp + 0x1Cu);  // 0047A32F mov ecx, [esp+0x1C]
    Push(c, c.ebx);  // 0047A333 push ebx
    c.eax = c.esp + 0x24u;  // 0047A334 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0047A338 push eax
    Push(c, c.ecx);  // 0047A339 push ecx
    c.edx = c.esp + 0x20u;  // 0047A33A lea edx, [esp+0x20]
    Push(c, c.edx);  // 0047A33E push edx
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0047A33F mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011F5D0, 0x0047A349);  // 0047A344 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0047A349 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0047A34C lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0047A350 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0047A359);  // 0047A354 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 0047A359 mov eax, [esp+0x28]
    c.ecx = 0u;  // 0047A35D xor ecx, ecx
    c.esi = 0u;  // 0047A35F xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0047A363 setnle cl
    if (c.ecx == c.ebx) goto loc_0047A3B6;  // 0047A368 jz 0x0047A3B6
    c.ebx = c.ebx;  // 0047A36A lea ebx, [ebx]
loc_0047A370:
    if (c.esi < c.eax) {  // 0047A372 jnb 0x0047A37D
        c.eax = R32(c.esp + 0x20u);  // 0047A374 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 0047A378 lea eax, [eax+esi*4]
        goto loc_0047A395;  // 0047A37B jmp 0x0047A395
    }
    c.eax = c.esi + 0x1u;  // 0047A37D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0047A380 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0047A383 push ecx
    Push(c, c.eax);  // 0047A384 push eax
    c.ecx = c.esp + 0x28u;  // 0047A385 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0047A38E);  // 0047A389 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0047A38E mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 0047A392 lea eax, [edx+esi*4]
loc_0047A395:
    c.eax = R32(c.eax);  // 0047A395 mov eax, [eax]
    Push(c, c.eax);  // 0047A397 push eax
    CallAt(c, R32(0x922210u), 0x0047A39E);  // 0047A398 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0047A39E add esp, 0x04
    if (c.eax != 0) {  // 0047A3A3 jz 0x0047A3A6
        c.edi = c.edi + 1u;  // 0047A3A5 inc edi
    }
    c.eax = R32(c.esp + 0x28u);  // 0047A3A6 mov eax, [esp+0x28]
    c.esi = c.esi + 1u;  // 0047A3AA inc esi
    c.ecx = 0u;  // 0047A3AB xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0047A3AF setl cl
    if (c.ecx != c.ebx) goto loc_0047A370;  // 0047A3B4 jnz 0x0047A370
loc_0047A3B6:
    if (c.edi == c.ebx) goto loc_0047A4CE;  // 0047A3B8 jz 0x0047A4CE
    if (c.edi == R32(c.esp + 0x18u)) goto loc_0047A290;  // 0047A3C2 jz 0x0047A290
    ua = c.edi; ub = 0xAu;
    W32(c.esp + 0x18u, c.edi);  // 0047A3CB mov [esp+0x18], edi
    if (ua > ub) goto loc_0047A4B8;  // 0047A3CF jnbe 0x0047A4B8
    switch (R32(c.edi * 4 + 0x47A51Cu)) {  // 0047A3D5 jmp [edi*4+0x47A51C]
    case 0x47A4B8u: goto loc_0047A4B8;
    case 0x47A4A2u: goto loc_0047A4A2;
    case 0x47A48Cu: goto loc_0047A48C;
    case 0x47A476u: goto loc_0047A476;
    case 0x47A460u: goto loc_0047A460;
    case 0x47A44Au: goto loc_0047A44A;
    case 0x47A434u: goto loc_0047A434;
    case 0x47A41Eu: goto loc_0047A41E;
    case 0x47A408u: goto loc_0047A408;
    case 0x47A3F2u: goto loc_0047A3F2;
    case 0x47A3DCu: goto loc_0047A3DC;
    default: return Jump(c, R32(c.edi * 4 + 0x47A51Cu));
    }
loc_0047A3DC:
    Push(c, c.ebx);  // 0047A3DC push ebx
    Push(c, 0x17B537DEu);  // 0047A3DD push 0x17B537DE
    Push(c, 0x4u);  // 0047A3E2 push 0x04
    CallAt(c, R32(0x9222C4u), 0x0047A3EA);  // 0047A3E4 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0047A3EA add esp, 0x0C
    goto loc_0047A290;  // 0047A3ED jmp 0x0047A290
loc_0047A3F2:
    Push(c, c.ebx);  // 0047A3F2 push ebx
    Push(c, 0x70BDA9B7u);  // 0047A3F3 push 0x70BDA9B7
    Push(c, 0x4u);  // 0047A3F8 push 0x04
    CallAt(c, R32(0x9222C4u), 0x0047A400);  // 0047A3FA call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0047A400 add esp, 0x0C
    goto loc_0047A290;  // 0047A403 jmp 0x0047A290
loc_0047A408:
    Push(c, c.ebx);  // 0047A408 push ebx
    Push(c, 0x70BDA9B6u);  // 0047A409 push 0x70BDA9B6
    Push(c, 0x4u);  // 0047A40E push 0x04
    CallAt(c, R32(0x9222C4u), 0x0047A416);  // 0047A410 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0047A416 add esp, 0x0C
    goto loc_0047A290;  // 0047A419 jmp 0x0047A290
loc_0047A41E:
    Push(c, c.ebx);  // 0047A41E push ebx
    Push(c, 0x70BDA9B9u);  // 0047A41F push 0x70BDA9B9
    Push(c, 0x4u);  // 0047A424 push 0x04
    CallAt(c, R32(0x9222C4u), 0x0047A42C);  // 0047A426 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0047A42C add esp, 0x0C
    goto loc_0047A290;  // 0047A42F jmp 0x0047A290
loc_0047A434:
    Push(c, c.ebx);  // 0047A434 push ebx
    Push(c, 0x70BDA9B8u);  // 0047A435 push 0x70BDA9B8
    Push(c, 0x4u);  // 0047A43A push 0x04
    CallAt(c, R32(0x9222C4u), 0x0047A442);  // 0047A43C call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0047A442 add esp, 0x0C
    goto loc_0047A290;  // 0047A445 jmp 0x0047A290
loc_0047A44A:
    Push(c, c.ebx);  // 0047A44A push ebx
    Push(c, 0x70BDA9BBu);  // 0047A44B push 0x70BDA9BB
    Push(c, 0x4u);  // 0047A450 push 0x04
    CallAt(c, R32(0x9222C4u), 0x0047A458);  // 0047A452 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0047A458 add esp, 0x0C
    goto loc_0047A290;  // 0047A45B jmp 0x0047A290
loc_0047A460:
    Push(c, c.ebx);  // 0047A460 push ebx
    Push(c, 0x70BDA9BAu);  // 0047A461 push 0x70BDA9BA
    Push(c, 0x4u);  // 0047A466 push 0x04
    CallAt(c, R32(0x9222C4u), 0x0047A46E);  // 0047A468 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0047A46E add esp, 0x0C
    goto loc_0047A290;  // 0047A471 jmp 0x0047A290
loc_0047A476:
    Push(c, c.ebx);  // 0047A476 push ebx
    Push(c, 0x70BDA9BDu);  // 0047A477 push 0x70BDA9BD
    Push(c, 0x4u);  // 0047A47C push 0x04
    CallAt(c, R32(0x9222C4u), 0x0047A484);  // 0047A47E call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0047A484 add esp, 0x0C
    goto loc_0047A290;  // 0047A487 jmp 0x0047A290
loc_0047A48C:
    Push(c, c.ebx);  // 0047A48C push ebx
    Push(c, 0x70BDA9BCu);  // 0047A48D push 0x70BDA9BC
    Push(c, 0x4u);  // 0047A492 push 0x04
    CallAt(c, R32(0x9222C4u), 0x0047A49A);  // 0047A494 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0047A49A add esp, 0x0C
    goto loc_0047A290;  // 0047A49D jmp 0x0047A290
loc_0047A4A2:
    Push(c, c.ebx);  // 0047A4A2 push ebx
    Push(c, 0x70BDA9BFu);  // 0047A4A3 push 0x70BDA9BF
    Push(c, 0x4u);  // 0047A4A8 push 0x04
    CallAt(c, R32(0x9222C4u), 0x0047A4B0);  // 0047A4AA call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0047A4B0 add esp, 0x0C
    goto loc_0047A290;  // 0047A4B3 jmp 0x0047A290
loc_0047A4B8:
    Push(c, c.ebx);  // 0047A4B8 push ebx
    Push(c, 0x9B9C2F68u);  // 0047A4B9 push 0x9B9C2F68
    Push(c, 0x4u);  // 0047A4BE push 0x04
    CallAt(c, R32(0x9222C4u), 0x0047A4C6);  // 0047A4C0 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0047A4C6 add esp, 0x0C
    goto loc_0047A290;  // 0047A4C9 jmp 0x0047A290
loc_0047A4CE:
    c.eax = R32(0x921D04u);  // 0047A4CE mov eax, [0x00921D04]
    ua = c.eax; ub = c.ebx;
    c.edi = Pop(c);  // 0047A4D5 pop edi
    c.esi = Pop(c);  // 0047A4D6 pop esi
    if (ua != ub) {  // 0047A4D7 jz 0x0047A4DE
        c.eax = c.eax + 0x4u;  // 0047A4D9 add eax, 0x04
        goto loc_0047A4E0;  // 0047A4DC jmp 0x0047A4E0
    }
    c.eax = 0u;  // 0047A4DE xor eax, eax
loc_0047A4E0:
    c.eax = R32(c.eax);  // 0047A4E0 mov eax, [eax]
    Push(c, 0xE8021F8u);  // 0047A4E2 push 0xE8021F8
    Push(c, c.eax);  // 0047A4E7 push eax
    CallAt(c, R32(0x9221A4u), 0x0047A4EE);  // 0047A4E8 call [0x009221A4]
    c.eax = R32(c.esp + 0x20u);  // 0047A4EE mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0047A4F2 add esp, 0x08
    c.ebp = Pop(c);  // 0047A4F5 pop ebp
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0047A4F8 mov dword ptr [esp+0x28], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0047A500 pop ebx
    if (ua != ub) {  // 0047A501 jz 0x0047A50C
        Push(c, c.eax);  // 0047A503 push eax
        CallAt(c, 0x002F5E10, 0x0047A509);  // 0047A504 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0047A509 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0047A50C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0047A510 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0047A517 add esp, 0x28
    return Ret(c);  // 0047A51A ret
}

// BroLvl_oran_HalftrackDeath (0047A610): calls ScrField_Slot_CC2BACA1 ("vehicle_explode"), Scr_WaitTill, BroLvl_oran_EntFlag6E4EE086, ScrField_6E4EE086_ORAN, the script interface's GScr_Vehicle_SetSpeed, ScrField_Slot_CC2BACA1, the script interface's GScr_PlaySound, ScrCall_ScrEnt_GetModel, ScrCall_ScrEnt_GetModel ("v_m3a1_halftrack_troop_desert", "v_M3A1_Halftrack_troop_d1_desert"), the script interface's GScr_SetModel ("v_m3a1_halftrack_75mm", "v_M3A1_Halftrack_75mm_d1"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, ScrField_Slot_E2A39A33 (2 times), DynArray_Resize, the script interface's Scr_QueueNotify, ScrCall_ScrEnt_GetTargetname, ScrField_Slot_E2A39A33 ("convoy2"), DynArray_Resize, the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0x461C4000, 0x44960000, 0x40400000, 0x3E800000, 0x78DBE561); in an SEH frame, its script strings released
void BroLvl_oran_HalftrackDeath(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0047A610 push 0xFFFFFFFF
    Push(c, 0x340671u);  // 0047A612 push 0x340671
    c.eax = R32(c.fs_base);  // 0047A617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047A61D push eax
    W32(c.fs_base, c.esp);  // 0047A61E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0047A625 sub esp, 0x24
    Push(c, c.ebx);  // 0047A628 push ebx
    Push(c, c.ebp);  // 0047A629 push ebp
    Push(c, c.esi);  // 0047A62A push esi
    Push(c, c.edi);  // 0047A62B push edi
    c.edi = R32(c.esp + 0x44u);  // 0047A62C mov edi, [esp+0x44]
    Push(c, 0x7F4E40u);  // 0047A630 push 0x7F4E40
    Push(c, c.ecx);  // 0047A635 push ecx
    c.eax = c.esp;  // 0047A636 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0047A638 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0047A63C mov [eax], edi
    CallAt(c, 0x0012BC60, 0x0047A643);  // 0047A63E call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 0047A643 add esp, 0x04
    c.ecx = c.eax;  // 0047A646 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0047A64D);  // 0047A648 call 0x0011DD20
    c.eax = 0x6730AE8u;  // 0047A64D mov eax, 0x6730AE8
    Push(c, c.eax);  // 0047A652 push eax
    Push(c, c.ecx);  // 0047A653 push ecx
    c.eax = c.esp;  // 0047A654 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0047A656 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0047A65A mov [eax], edi
    CallAt(c, 0x0011E570, 0x0047A661);  // 0047A65C call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0047A661 add esp, 0x04
    c.eax = c.esp;  // 0047A664 mov eax, esp
    c.esi = c.esp + 0x17u;  // 0047A666 lea esi, [esp+0x17]
    W32(c.esp + 0x18u, c.esp);  // 0047A66A mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0047A66E mov [eax], edi
    CallAt(c, 0x004705B0, 0x0047A675);  // 0047A670 call 0x004705B0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0047A675 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0047A677 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 0047A67C jz 0x0047A695
        Push(c, c.ecx);  // 0047A67E push ecx
        c.eax = c.esp;  // 0047A67F mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0047A681 mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 0047A685 mov [eax], edi
        CallAt(c, 0x00470560, 0x0047A68C);  // 0047A687 call 0x00470560
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0047A68C mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 0047A68E add esp, 0x04
        if ((c.ecx & 0xFF) != 0) goto loc_0047A6A6;  // 0047A693 jnz 0x0047A6A6
    }
    Push(c, 0x461C4000u);  // 0047A695 push 0x461C4000
    Push(c, 0x0u);  // 0047A69A push 0x00
    Push(c, c.edi);  // 0047A69C push edi
    CallAt(c, R32(0x922890u), 0x0047A6A3);  // 0047A69D call [0x00922890]
    c.esp = c.esp + 0xCu;  // 0047A6A3 add esp, 0x0C
loc_0047A6A6:
    Push(c, c.ecx);  // 0047A6A6 push ecx
    c.eax = c.esp;  // 0047A6A7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0047A6A9 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0047A6AD mov [eax], edi
    CallAt(c, 0x0012BC60, 0x0047A6B4);  // 0047A6AF call 0x0012BC60
    c.ebp = 0u;  // 0047A6B4 xor ebp, ebp
    Push(c, c.ebp);  // 0047A6B6 push ebp
    Push(c, c.ebp);  // 0047A6B7 push ebp
    Push(c, c.ebp);  // 0047A6B8 push ebp
    Push(c, c.eax);  // 0047A6B9 push eax
    Push(c, c.edi);  // 0047A6BA push edi
    CallAt(c, R32(0x9221DCu), 0x0047A6C1);  // 0047A6BB call [0x009221DC]
    c.esp = c.esp + 0x18u;  // 0047A6C1 add esp, 0x18
    c.eax = c.esp + 0x14u;  // 0047A6C4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0047A6C8 push eax
    c.ecx = c.esp + 0x48u;  // 0047A6C9 lea ecx, [esp+0x48]
    CallAt(c, 0x00119DE0, 0x0047A6D2);  // 0047A6CD call 0x00119DE0
    Push(c, 0x7FA2C4u);  // 0047A6D2 push 0x7FA2C4
    Push(c, c.eax);  // 0047A6D7 push eax
    W32(c.esp + 0x44u, c.ebp);  // 0047A6D8 mov [esp+0x44], ebp
    CallAt(c, 0x0011D7C0, 0x0047A6E1);  // 0047A6DC call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0047A6E1 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0047A6E4 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0047A6E7 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0047A6EB mov bl, al
    W32(c.esp + 0x3Cu, c.esi);  // 0047A6ED mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0047A6F6);  // 0047A6F1 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0047A6F8 jz 0x0047A71E
        Push(c, 0x7FA2A0u);  // 0047A6FA push 0x7FA2A0
        c.ecx = c.esp + 0x18u;  // 0047A6FF lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0047A708);  // 0047A703 call 0x0011EB50
        c.ecx = R32(0x921D04u);  // 0047A708 mov ecx, [0x00921D04]
        c.eax = R32(c.ecx + 0x954u);  // 0047A70E mov eax, [ecx+0x954]
        W32(c.esp + 0x3Cu, 0x1u);  // 0047A714 mov dword ptr [esp+0x3C], 0x01
        goto loc_0047A777;  // 0047A71C jmp 0x0047A777
    }
    c.eax = c.esp + 0x14u;  // 0047A71E lea eax, [esp+0x14]
    Push(c, c.eax);  // 0047A722 push eax
    c.ecx = c.esp + 0x48u;  // 0047A723 lea ecx, [esp+0x48]
    CallAt(c, 0x00119DE0, 0x0047A72C);  // 0047A727 call 0x00119DE0
    Push(c, 0x7FA288u);  // 0047A72C push 0x7FA288
    Push(c, c.eax);  // 0047A731 push eax
    W32(c.esp + 0x44u, 0x2u);  // 0047A732 mov dword ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D7C0, 0x0047A73F);  // 0047A73A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0047A73F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0047A742 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0047A746 mov bl, al
    W32(c.esp + 0x3Cu, c.esi);  // 0047A748 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0047A751);  // 0047A74C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0047A794;  // 0047A753 jz 0x0047A794
    Push(c, 0x7FA26Cu);  // 0047A755 push 0x7FA26C
    c.ecx = c.esp + 0x18u;  // 0047A75A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0047A763);  // 0047A75E call 0x0011EB50
    c.ecx = R32(0x921D04u);  // 0047A763 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x988u);  // 0047A769 mov eax, [ecx+0x988]
    W32(c.esp + 0x3Cu, 0x3u);  // 0047A76F mov dword ptr [esp+0x3C], 0x03
loc_0047A777:
    Push(c, c.eax);  // 0047A777 push eax
    c.edx = c.esp + 0x18u;  // 0047A778 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0047A77C push edx
    Push(c, c.edi);  // 0047A77D push edi
    CallAt(c, R32(0x922548u), 0x0047A784);  // 0047A77E call [0x00922548]
    c.ecx = c.esp + 0x20u;  // 0047A784 lea ecx, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0047A788 add esp, 0x0C
    W32(c.esp + 0x3Cu, c.esi);  // 0047A78B mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0047A794);  // 0047A78F call 0x0011D640
loc_0047A794:
    c.eax = c.esp + 0x28u;  // 0047A794 lea eax, [esp+0x28]
    Push(c, c.edi);  // 0047A798 push edi
    Push(c, c.eax);  // 0047A799 push eax
    CallAt(c, R32(0x922B20u), 0x0047A7A0);  // 0047A79A call [0x00922B20]
    c.ecx = R32(c.eax);  // 0047A7A0 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0047A7A2 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047A7A6 mov edx, [eax+0x04]
    Push(c, 0x44960000u);  // 0047A7A9 push 0x44960000
    c.ecx = c.esp + 0x28u;  // 0047A7AE lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0047A7B2 push ecx
    W32(c.esp + 0x30u, c.edx);  // 0047A7B3 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0047A7B7 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 0047A7BA push 0x40400000
    Push(c, 0x3E800000u);  // 0047A7BF push 0x3E800000
    W32(c.esp + 0x3Cu, c.eax);  // 0047A7C4 mov [esp+0x3C], eax
    CallAt(c, R32(0x922444u), 0x0047A7CE);  // 0047A7C8 call [0x00922444]
    c.esp = c.esp + 0x18u;  // 0047A7CE add esp, 0x18
    c.esi = 0x1u;  // 0047A7D1 mov esi, 0x01
loc_0047A7D6:
    Push(c, c.ecx);  // 0047A7D6 push ecx
    c.eax = c.esp;  // 0047A7D7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0047A7D9 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0047A7DD mov [eax], edi
    CallAt(c, 0x00146C40, 0x0047A7E4);  // 0047A7DF call 0x00146C40
    c.eax = R32(c.eax + 0x8u);  // 0047A7E4 mov eax, [eax+0x08]
    c.ecx = 0u;  // 0047A7E7 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0047A7E9 add esp, 0x04
    c.edx = c.esi - 0x1u;  // 0047A7EC lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0047A7F1 setl cl
    c.eax = c.ecx;  // 0047A7F4 mov eax, ecx
    if (c.eax != 0) {  // 0047A7F8 jz 0x0047A8C0
        Push(c, c.ecx);  // 0047A7FE push ecx
        c.eax = c.esp;  // 0047A7FF mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0047A801 mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 0047A805 mov [eax], edi
        CallAt(c, 0x00146C40, 0x0047A80C);  // 0047A807 call 0x00146C40
        c.ebx = c.eax;  // 0047A80C mov ebx, eax
        c.ecx = R32(c.ebx + 0x8u);  // 0047A80E mov ecx, [ebx+0x08]
        c.eax = c.esi - 0x1u;  // 0047A811 lea eax, [esi-0x01]
        c.esp = c.esp + 0x4u;  // 0047A814 add esp, 0x04
        if (c.eax >= c.ecx) {  // 0047A819 jb 0x0047A827
            c.edx = c.esi + 0x3u;  // 0047A81B lea edx, [esi+0x03]
            Push(c, c.edx);  // 0047A81E push edx
            Push(c, c.esi);  // 0047A81F push esi
            c.ecx = c.ebx;  // 0047A820 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x0047A827);  // 0047A822 call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 0047A827 mov eax, [ebx]
        c.eax = c.eax + c.ebp;  // 0047A829 add eax, ebp
        c.eax = R32(c.eax);  // 0047A82B mov eax, [eax]
        Push(c, 0x78DBE561u);  // 0047A82D push 0x78DBE561
        Push(c, c.eax);  // 0047A832 push eax
        CallAt(c, R32(0x9221A4u), 0x0047A839);  // 0047A833 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0047A839 add esp, 0x08
        c.eax = c.esp + 0x18u;  // 0047A83C lea eax, [esp+0x18]
        Push(c, c.eax);  // 0047A840 push eax
        c.ecx = c.esp + 0x48u;  // 0047A841 lea ecx, [esp+0x48]
        CallAt(c, 0x00119EF0, 0x0047A84A);  // 0047A845 call 0x00119EF0
        Push(c, 0x7FA264u);  // 0047A84A push 0x7FA264
        Push(c, c.eax);  // 0047A84F push eax
        W32(c.esp + 0x44u, 0x4u);  // 0047A850 mov dword ptr [esp+0x44], 0x04
        CallAt(c, 0x0011D7C0, 0x0047A85D);  // 0047A858 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0047A85D add esp, 0x08
        SetLow8(c.ebx, (c.eax & 0xFF));  // 0047A860 mov bl, al
        SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 0047A862 neg bl
        SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // 0047A864 sbb bl, bl (the carry of neg bl: it was not 0)
        c.ecx = c.esp + 0x18u;  // 0047A866 lea ecx, [esp+0x18]
        SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 0047A86A inc bl
        W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0047A86C mov dword ptr [esp+0x3C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0047A879);  // 0047A874 call 0x0011D640
        if ((c.ebx & 0xFF) != 0) {  // 0047A87B jz 0x0047A8B7
            Push(c, c.ecx);  // 0047A87D push ecx
            c.eax = c.esp;  // 0047A87E mov eax, esp
            W32(c.esp + 0x18u, c.esp);  // 0047A880 mov [esp+0x18], esp
            W32(c.eax, c.edi);  // 0047A884 mov [eax], edi
            CallAt(c, 0x00146C40, 0x0047A88B);  // 0047A886 call 0x00146C40
            c.ebx = c.eax;  // 0047A88B mov ebx, eax
            c.ecx = R32(c.ebx + 0x8u);  // 0047A88D mov ecx, [ebx+0x08]
            c.eax = c.esi - 0x1u;  // 0047A890 lea eax, [esi-0x01]
            c.esp = c.esp + 0x4u;  // 0047A893 add esp, 0x04
            if (c.eax >= c.ecx) {  // 0047A898 jb 0x0047A8A6
                c.ecx = c.esi + 0x3u;  // 0047A89A lea ecx, [esi+0x03]
                Push(c, c.ecx);  // 0047A89D push ecx
                Push(c, c.esi);  // 0047A89E push esi
                c.ecx = c.ebx;  // 0047A89F mov ecx, ebx
                CallAt(c, 0x00015A90, 0x0047A8A6);  // 0047A8A1 call 0x00015A90
            }
            c.eax = R32(c.ebx);  // 0047A8A6 mov eax, [ebx]
            c.edx = R32(c.eax + c.ebp * 1);  // 0047A8A8 mov edx, [eax+ebp*1]
            c.eax = c.eax + c.ebp;  // 0047A8AB add eax, ebp
            Push(c, c.edx);  // 0047A8AD push edx
            CallAt(c, R32(0x922540u), 0x0047A8B4);  // 0047A8AE call [0x00922540]
            c.esp = c.esp + 0x4u;  // 0047A8B4 add esp, 0x04
        }
        c.esi = c.esi + 1u;  // 0047A8B7 inc esi
        c.ebp = c.ebp + 0x4u;  // 0047A8B8 add ebp, 0x04
        goto loc_0047A7D6;  // 0047A8BB jmp 0x0047A7D6
    }
    c.ecx = R32(c.esp + 0x34u);  // 0047A8C0 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0047A8C4 pop edi
    c.esi = Pop(c);  // 0047A8C5 pop esi
    c.ebp = Pop(c);  // 0047A8C6 pop ebp
    W32(c.fs_base, c.ecx);  // 0047A8C7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047A8CE pop ebx
    c.esp = c.esp + 0x30u;  // 0047A8CF add esp, 0x30
    return Ret(c);  // 0047A8D2 ret
}

// BroLvl_oran_StukaHit (0047B350): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetHealth, BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, ScrField_Default_E29137E5, the script interface's GScr_PlaySound ("plane_impact"), ScrIface_Jump9E8, ScriptKeyTable_Find, the script interface's ScrEnt_GetHealth, ScrIface_Jump9E8 ("fire_trail_stuka_l1"), ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_PlaySound, the script interface's GScr_PlaySound ("plane_hit"), the script interface's ScrEnt_GetHealth, the script interface's ScrEnt_SetHealth (2 times), the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_oran_StukaHit(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0047B350 push 0xFFFFFFFF
    Push(c, 0x340714u);  // 0047B352 push 0x340714
    c.eax = R32(c.fs_base);  // 0047B357 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047B35D push eax
    W32(c.fs_base, c.esp);  // 0047B35E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0047B365 sub esp, 0x28
    Push(c, c.ebp);  // 0047B368 push ebp
    Push(c, c.esi);  // 0047B369 push esi
    c.esi = R32(c.esp + 0x40u);  // 0047B36A mov esi, [esp+0x40]
    Push(c, c.edi);  // 0047B36E push edi
    Push(c, 0x6730AE8u);  // 0047B36F push 0x6730AE8
    Push(c, c.esi);  // 0047B374 push esi
    CallAt(c, R32(0x922188u), 0x0047B37B);  // 0047B375 call [0x00922188]
    Push(c, c.esi);  // 0047B37B push esi
    CallAt(c, R32(0x922B90u), 0x0047B382);  // 0047B37C call [0x00922B90]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0047B382 cvtsi2ss xmm0, eax
    c.eax = R32(0x922EC0u);  // 0047B386 mov eax, [0x00922EC0]
    c.esp = c.esp + 0xCu;  // 0047B38B add esp, 0x0C
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0047B38E movss [esp+0x1C], xmm0
    W32(c.esp + 0x44u, c.eax);  // 0047B394 mov [esp+0x44], eax
    W32(c.esp + 0xCu, 0x0u);  // 0047B398 mov dword ptr [esp+0x0C], 0x00
loc_0047B3A0:
    c.ecx = c.esp + 0xCu;  // 0047B3A0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0047B3A4 push ecx
    c.edx = c.esp + 0x48u;  // 0047B3A5 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0047B3A9 push edx
    c.eax = 0xCE270885u;  // 0047B3AA mov eax, 0xCE270885
    Push(c, c.eax);  // 0047B3AF push eax
    Push(c, c.ecx);  // 0047B3B0 push ecx
    c.eax = c.esp;  // 0047B3B1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0047B3B3 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0047B3B7 mov [eax], esi
    CallAt(c, 0x0045CF40, 0x0047B3BE);  // 0047B3B9 call 0x0045CF40
    c.esp = c.esp + 0xCu;  // 0047B3BE add esp, 0x0C
    c.eax = c.esp;  // 0047B3C1 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0047B3C3 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0047B3C7 mov [eax], esi
    CallAt(c, 0x0012EF10, 0x0047B3CE);  // 0047B3C9 call 0x0012EF10
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0047B3CE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0047B3D0 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0047B5A3;  // 0047B3D5 jz 0x0047B5A3
    c.eax = R32(c.esp + 0xCu);  // 0047B3DB mov eax, [esp+0x0C]
    if (c.eax == R32(0x921D1Cu)) goto loc_0047B575;  // 0047B3E5 jz 0x0047B575
    c.eax = R32(c.esp + 0x44u);  // 0047B3EB mov eax, [esp+0x44]
    if (c.eax != 0x32u) {  // 0047B3F2 jz 0x0047B404
        c.ecx = 0u;  // 0047B3F4 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x96u)) ? 1u : 0u);  // 0047B3FB setnle cl
        c.eax = c.ecx;  // 0047B3FE mov eax, ecx
        if (c.eax == 0) goto loc_0047B440;  // 0047B402 jz 0x0047B440
    }
    Push(c, 0x7FA318u);  // 0047B404 push 0x7FA318
    c.ecx = c.esp + 0x14u;  // 0047B409 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047B412);  // 0047B40D call 0x0011EB50
    Push(c, 0x0u);  // 0047B412 push 0x00
    Push(c, 0x0u);  // 0047B414 push 0x00
    Push(c, 0x0u);  // 0047B416 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0047B418 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0047B41C push edx
    Push(c, c.esi);  // 0047B41D push esi
    W32(c.esp + 0x50u, 0x0u);  // 0047B41E mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221DCu), 0x0047B42C);  // 0047B426 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0047B42C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047B42F lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0047B433 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047B440);  // 0047B43B call 0x0011D640
loc_0047B440:
    Push(c, c.esi);  // 0047B440 push esi
    CallAt(c, R32(0x922214u), 0x0047B447);  // 0047B441 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0047B447 add esp, 0x04
    if (c.eax == 0) goto loc_0047B484;  // 0047B44C jz 0x0047B484
    Push(c, c.esi);  // 0047B44E push esi
    CallAt(c, 0x0011DB20, 0x0047B454);  // 0047B44F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0047B454 add esp, 0x04
    if (c.eax == 0) goto loc_0047B484;  // 0047B459 jz 0x0047B484
    Push(c, 0x553B0140u);  // 0047B45B push 0x553B0140
    c.ecx = c.eax;  // 0047B460 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0047B467);  // 0047B462 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0047B469 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0047B46F jz 0x0047B475
        c.eax = R32(c.eax);  // 0047B471 mov eax, [eax]
        goto loc_0047B477;  // 0047B473 jmp 0x0047B477
    }
    c.eax = c.ecx;  // 0047B475 mov eax, ecx
loc_0047B477:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0047B479 setnz al
    if ((c.eax & 0xFF) != 0) goto loc_0047B5B4;  // 0047B47E jnz 0x0047B5B4
loc_0047B484:
    Push(c, c.esi);  // 0047B484 push esi
    CallAt(c, R32(0x922B90u), 0x0047B48B);  // 0047B485 call [0x00922B90]
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0047B48B movss xmm1, dword ptr [esp+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 0047B491 mulss xmm1, [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 0047B499 add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0047B49C cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0047B4A3 jbe 0x0047B4AC
        c.eax = 0x1u;  // 0047B4A5 mov eax, 0x01
        goto loc_0047B4AE;  // 0047B4AA jmp 0x0047B4AE
    }
    c.eax = 0u;  // 0047B4AC xor eax, eax
loc_0047B4AE:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0047B4AE cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0047B4B9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0047B5B4;  // 0047B4BD jnp 0x0047B5B4
    Push(c, 0x7FA304u);  // 0047B4C3 push 0x7FA304
    c.ecx = c.esp + 0x18u;  // 0047B4C8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0047B4D1);  // 0047B4CC call 0x0011EB50
    Push(c, c.esi);  // 0047B4D1 push esi
    W32(c.esp + 0x40u, 0x2u);  // 0047B4D2 mov dword ptr [esp+0x40], 0x02
    CallAt(c, 0x0011DB20, 0x0047B4DF);  // 0047B4DA call 0x0011DB20
    c.edi = c.eax;  // 0047B4DF mov edi, eax
    c.esp = c.esp + 0x4u;  // 0047B4E1 add esp, 0x04
    if (c.edi == 0) {  // 0047B4E6 jnz 0x0047B4ED
        c.edi = 0x922E94u;  // 0047B4E8 mov edi, 0x922E94
    }
    Push(c, 0x553B0140u);  // 0047B4ED push 0x553B0140
    c.ecx = c.edi;  // 0047B4F2 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0047B4F9);  // 0047B4F4 call 0x0011DB70
    c.ebp = c.eax;  // 0047B4F9 mov ebp, eax
    if (c.ebp == 0) {  // 0047B4FD jnz 0x0047B513
        c.eax = R32(0x922EC0u);  // 0047B4FF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0047B504 push eax
        Push(c, 0x553B0140u);  // 0047B505 push 0x553B0140
        c.ecx = c.edi;  // 0047B50A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0047B511);  // 0047B50C call 0x0011EA10
        c.ebp = c.eax;  // 0047B511 mov ebp, eax
    }
    Push(c, 0x0u);  // 0047B513 push 0x00
    Push(c, 0x0u);  // 0047B515 push 0x00
    Push(c, 0x0u);  // 0047B517 push 0x00
    c.eax = c.esp + 0x20u;  // 0047B519 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0047B51D push eax
    Push(c, c.esi);  // 0047B51E push esi
    CallAt(c, R32(0x9221DCu), 0x0047B525);  // 0047B51F call [0x009221DC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0047B525 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0047B528 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0047B52B lea ecx, [esp+0x14]
    W32(c.ebp, c.eax);  // 0047B52F mov [ebp], eax
    W32(c.esp + 0x3Cu, c.edi);  // 0047B532 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0047B53B);  // 0047B536 call 0x0011D640
    Push(c, 0x7FA2F8u);  // 0047B53B push 0x7FA2F8
    c.ecx = c.esp + 0x1Cu;  // 0047B540 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0047B549);  // 0047B544 call 0x0011EB50
    Push(c, 0x0u);  // 0047B549 push 0x00
    Push(c, 0x0u);  // 0047B54B push 0x00
    Push(c, 0x0u);  // 0047B54D push 0x00
    c.ecx = c.esp + 0x24u;  // 0047B54F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0047B553 push ecx
    Push(c, c.esi);  // 0047B554 push esi
    W32(c.esp + 0x50u, 0x3u);  // 0047B555 mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221DCu), 0x0047B563);  // 0047B55D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0047B563 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0047B566 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.edi);  // 0047B56A mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0047B573);  // 0047B56E call 0x0011D640
    goto loc_0047B5B4;  // 0047B573 jmp 0x0047B5B4
loc_0047B575:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x44u)));  // 0047B575 cvtsi2ss xmm0, [esp+0x44]
    Push(c, c.esi);  // 0047B57B push esi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0047B57C movss [esp+0x24], xmm0
    CallAt(c, R32(0x922B90u), 0x0047B588);  // 0047B582 call [0x00922B90]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0047B588 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0047B58C addss xmm0, [esp+0x24]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0047B592 cvttss2si edx, xmm0
    Push(c, c.edx);  // 0047B596 push edx
    Push(c, c.esi);  // 0047B597 push esi
    CallAt(c, R32(0x922B94u), 0x0047B59E);  // 0047B598 call [0x00922B94]
    c.esp = c.esp + 0xCu;  // 0047B59E add esp, 0x0C
    goto loc_0047B5B4;  // 0047B5A1 jmp 0x0047B5B4
loc_0047B5A3:
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x1Cu)));  // 0047B5A3 cvttss2si eax, [esp+0x1C]
    Push(c, c.eax);  // 0047B5A9 push eax
    Push(c, c.esi);  // 0047B5AA push esi
    CallAt(c, R32(0x922B94u), 0x0047B5B1);  // 0047B5AB call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 0047B5B1 add esp, 0x08
loc_0047B5B4:
    Push(c, c.esi);  // 0047B5B4 push esi
    CallAt(c, R32(0x922B90u), 0x0047B5BB);  // 0047B5B5 call [0x00922B90]
    c.ecx = R32(0x8C62A0u);  // 0047B5BB mov ecx, [0x008C62A0]
    c.esp = c.esp + 0x4u;  // 0047B5C1 add esp, 0x04
    if (int32_t(c.eax) < int32_t(c.ecx)) {  // 0047B5C6 jnl 0x0047B5F9
        c.xmm[0] = X86Xmm{};  // 0047B5C8 xorps xmm0, xmm0
        c.edx = c.esp + 0x28u;  // 0047B5CB lea edx, [esp+0x28]
        Push(c, c.edx);  // 0047B5CF push edx
        c.eax = c.ecx + c.ecx * 1;  // 0047B5D0 lea eax, [ecx+ecx*1]
        Push(c, c.ecx);  // 0047B5D3 push ecx
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0047B5D4 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0047B5DA movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0047B5E0 movss [esp+0x38], xmm0
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0047B5E6 cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 0047B5EA movss [esp], xmm0
        Push(c, c.esi);  // 0047B5EF push esi
        CallAt(c, R32(0x922558u), 0x0047B5F6);  // 0047B5F0 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 0047B5F6 add esp, 0x0C
    }
    Push(c, 0x3D4CCCCDu);  // 0047B5F9 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0047B603);  // 0047B5FE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0047B603 add esp, 0x04
    goto loc_0047B3A0;  // 0047B606 jmp 0x0047B3A0
}

// BroLvl_oran_Event4MgKillzone (004812D0): calls BroLvl_oran_Call ("ORA_E04L14_HAW_PrivateWeG"), BroLvl_oran_Call ("ORA_E04L15a_HAW_Usethosev"), the script interface's Scr_QueueNotify (2 times), Scr_GetEntArray ("event4_mg_killzone"), DynArray_Resize, ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, ScrField_manual_target, DynArray_Resize, the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (notify hashes 0xFFFFFFFF, 0xCE5FCFEF, 0x1BDC5C5B); sets to 1 the byte +0x38 of an object it holds (the level object for a notify); threads of BroLvl_oran_Event4GarageRun; in an SEH frame, its script strings released
void BroLvl_oran_Event4MgKillzone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004812D0 push 0xFFFFFFFF
    Push(c, 0x340C3Cu);  // 004812D2 push 0x340C3C
    c.eax = R32(c.fs_base);  // 004812D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004812DD push eax
    W32(c.fs_base, c.esp);  // 004812DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004812E5 sub esp, 0x14
    Push(c, c.ebx);  // 004812E8 push ebx
    Push(c, c.esi);  // 004812E9 push esi
    Push(c, c.edi);  // 004812EA push edi
    Push(c, c.ecx);  // 004812EB push ecx
    c.ecx = c.esp;  // 004812EC mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004812EE mov [esp+0x14], esp
    Push(c, 0x7FA69Cu);  // 004812F2 push 0x7FA69C
    CallAt(c, 0x0011EB50, 0x004812FC);  // 004812F7 call 0x0011EB50
    Push(c, c.ecx);  // 004812FC push ecx
    c.ecx = R32(0x921D04u);  // 004812FD mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 00481303 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 00481309 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048130B mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0048130F mov [eax], edx
    CallAt(c, 0x00470FE0, 0x00481316);  // 00481311 call 0x00470FE0
    c.esp = c.esp + 0x4u;  // 00481316 add esp, 0x04
    c.ecx = c.esp;  // 00481319 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0048131B mov [esp+0x14], esp
    Push(c, 0x7FA680u);  // 0048131F push 0x7FA680
    CallAt(c, 0x0011EB50, 0x00481329);  // 00481324 call 0x0011EB50
    Push(c, c.ecx);  // 00481329 push ecx
    c.ecx = R32(0x921D04u);  // 0048132A mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 00481330 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 00481336 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00481338 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0048133C mov [eax], edx
    CallAt(c, 0x00470FE0, 0x00481343);  // 0048133E call 0x00470FE0
    c.eax = R32(0x921D04u);  // 00481343 mov eax, [0x00921D04]
    c.ebx = 0u;  // 00481348 xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 0048134A add esp, 0x08
    if (c.eax != c.ebx) {  // 0048134F jz 0x00481356
        c.eax = c.eax + 0x4u;  // 00481351 add eax, 0x04
        goto loc_00481358;  // 00481354 jmp 0x00481358
    }
    c.eax = 0u;  // 00481356 xor eax, eax
loc_00481358:
    c.eax = R32(c.eax);  // 00481358 mov eax, [eax]
    Push(c, 0xCE5FCFEFu);  // 0048135A push 0xCE5FCFEF
    Push(c, c.eax);  // 0048135F push eax
    CallAt(c, R32(0x9221A4u), 0x00481366);  // 00481360 call [0x009221A4]
    c.eax = R32(0x921D04u);  // 00481366 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0048136B add esp, 0x08
    if (c.eax != c.ebx) {  // 00481370 jz 0x00481377
        c.eax = c.eax + 0x4u;  // 00481372 add eax, 0x04
        goto loc_00481379;  // 00481375 jmp 0x00481379
    }
    c.eax = 0u;  // 00481377 xor eax, eax
loc_00481379:
    c.eax = R32(c.eax);  // 00481379 mov eax, [eax]
    Push(c, 0x1BDC5C5Bu);  // 0048137B push 0x1BDC5C5B
    Push(c, c.eax);  // 00481380 push eax
    CallAt(c, R32(0x9221A4u), 0x00481387);  // 00481381 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00481387 add esp, 0x08
    W32(c.esp + 0x14u, c.ebx);  // 0048138A mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0048138E mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00481392 mov [esp+0x1C], ebx
    Push(c, 0x7FA66Cu);  // 00481396 push 0x7FA66C
    c.ecx = c.esp + 0x10u;  // 0048139B lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebx);  // 0048139F mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x004813A8);  // 004813A3 call 0x0011EB50
    Push(c, c.ebx);  // 004813A8 push ebx
    c.ecx = c.esp + 0x18u;  // 004813A9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004813AD push ecx
    c.eax = 0x2D36ED4Eu;  // 004813AE mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004813B3 push eax
    c.edx = c.esp + 0x18u;  // 004813B4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004813B8 push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 004813B9 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x004813C3);  // 004813BE call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004813C3 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004813C6 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 004813CA mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x004813D3);  // 004813CE call 0x0011D640
    if (R32(c.esp + 0x1Cu) <= c.ebx) {  // 004813D7 jnbe 0x004813E6
        Push(c, 0x4u);  // 004813D9 push 0x04
        Push(c, 0x1u);  // 004813DB push 0x01
        c.ecx = c.esp + 0x1Cu;  // 004813DD lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x004813E6);  // 004813E1 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x14u);  // 004813E6 mov ecx, [esp+0x14]
    c.eax = c.esp + 0xCu;  // 004813EA lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004813EE push eax
    CallAt(c, 0x00119E50, 0x004813F4);  // 004813EF call 0x00119E50
    Push(c, c.ebx);  // 004813F4 push ebx
    Push(c, c.ebx);  // 004813F5 push ebx
    Push(c, c.ebx);  // 004813F6 push ebx
    Push(c, 0xD786B4Cu);  // 004813F7 push 0xD786B4C
    Push(c, c.eax);  // 004813FC push eax
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 004813FD mov byte ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221C4u), 0x00481408);  // 00481402 call [0x009221C4]
    c.esi = c.eax;  // 00481408 mov esi, eax
    c.esp = c.esp + 0x14u;  // 0048140A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0048140D lea ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.esi);  // 00481411 mov [esp+0x10], esi
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00481415 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0048141E);  // 00481419 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0048141E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00481422 push ecx
    c.ecx = c.esp + 0x14u;  // 00481423 lea ecx, [esp+0x14]
    CallAt(c, 0x00119E50, 0x0048142C);  // 00481427 call 0x00119E50
    Push(c, c.ebx);  // 0048142C push ebx
    Push(c, c.ebx);  // 0048142D push ebx
    Push(c, c.ebx);  // 0048142E push ebx
    Push(c, 0xD786B4Cu);  // 0048142F push 0xD786B4C
    Push(c, c.eax);  // 00481434 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00481435 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221C4u), 0x00481440);  // 0048143A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00481440 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00481443 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00481447 mov edi, eax
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00481449 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00481452);  // 0048144D call 0x0011D640
    Push(c, c.ecx);  // 00481452 push ecx
    c.eax = c.esp;  // 00481453 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00481455 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00481459 mov [eax], esi
    CallAt(c, 0x00195E70, 0x00481460);  // 0048145B call 0x00195E70
    W32(c.eax, c.edi);  // 00481460 mov [eax], edi
    c.eax = R32(c.esp + 0x20u);  // 00481462 mov eax, [esp+0x20]
    c.ecx = 0u;  // 00481466 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00481468 add esp, 0x04
    c.esi = 0u;  // 0048146B xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0048146F setnle cl
    if (c.ecx == c.ebx) goto loc_004814AE;  // 00481474 jz 0x004814AE
loc_00481476:
    if (c.esi >= c.eax) {  // 00481478 jb 0x0048148B
        c.eax = c.esi + 0x1u;  // 0048147A lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0048147D lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00481480 push ecx
        Push(c, c.eax);  // 00481481 push eax
        c.ecx = c.esp + 0x1Cu;  // 00481482 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0048148B);  // 00481486 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 0048148B mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 0048148F lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00481492 mov eax, [eax]
    Push(c, c.eax);  // 00481494 push eax
    CallAt(c, R32(0x922540u), 0x0048149B);  // 00481495 call [0x00922540]
    c.eax = R32(c.esp + 0x20u);  // 0048149B mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0048149F add esp, 0x04
    c.esi = c.esi + 1u;  // 004814A2 inc esi
    c.ecx = 0u;  // 004814A3 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004814A7 setl cl
    if (c.ecx != c.ebx) goto loc_00481476;  // 004814AC jnz 0x00481476
loc_004814AE:
    c.eax = R32(0x921D04u);  // 004814AE mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 004814B5 jz 0x004814BC
        c.eax = c.eax + 0x4u;  // 004814B7 add eax, 0x04
        goto loc_004814BE;  // 004814BA jmp 0x004814BE
    }
    c.eax = 0u;  // 004814BC xor eax, eax
loc_004814BE:
    c.esi = R32(c.eax);  // 004814BE mov esi, [eax]
    Push(c, 0xCu);  // 004814C0 push 0x0C
    CallAt(c, R32(0x922928u), 0x004814C8);  // 004814C2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004814C8 add esp, 0x04
    if (c.eax != c.ebx) {  // 004814CD jz 0x004814E1
        W32(c.eax, 0x7F5BA0u);  // 004814CF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x478FC0u);  // 004814D5 mov dword ptr [eax+0x04], 0x478FC0
        W32(c.eax + 0x8u, c.esi);  // 004814DC mov [eax+0x08], esi
        goto loc_004814E3;  // 004814DF jmp 0x004814E3
    }
    c.eax = 0u;  // 004814E1 xor eax, eax
loc_004814E3:
    Push(c, c.ebx);  // 004814E3 push ebx
    Push(c, c.eax);  // 004814E4 push eax
    Push(c, c.esi);  // 004814E5 push esi
    Push(c, c.ebx);  // 004814E6 push ebx
    Push(c, c.ebx);  // 004814E7 push ebx
    Push(c, c.ebx);  // 004814E8 push ebx
    CallAt(c, R32(0x92216Cu), 0x004814EF);  // 004814E9 call [0x0092216C]
    c.eax = R32(c.esp + 0x2Cu);  // 004814EF mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 004814F3 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004814F8 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 00481500 jz 0x0048150B
        Push(c, c.eax);  // 00481502 push eax
        CallAt(c, 0x002F5E10, 0x00481508);  // 00481503 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00481508 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 0048150B mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0048150F pop edi
    c.esi = Pop(c);  // 00481510 pop esi
    W32(c.fs_base, c.ecx);  // 00481511 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00481518 pop ebx
    c.esp = c.esp + 0x20u;  // 00481519 add esp, 0x20
    return Ret(c);  // 0048151C ret
}

// BroLvl_oran_Event3HawkinsBrief (0049AFB0): calls Scr_Wait, the script interface's GScr_GetNode ("targetname", "event3_hawkins_brief_0"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrPathNode_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrPathNode_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the byte +0x90 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_Event3HawkinsBrief(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0049AFB0 push 0xFFFFFFFF
    Push(c, 0x341DF7u);  // 0049AFB2 push 0x341DF7
    c.eax = R32(c.fs_base);  // 0049AFB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0049AFBD push eax
    W32(c.fs_base, c.esp);  // 0049AFBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x70u;  // 0049AFC5 sub esp, 0x70
    Push(c, c.esi);  // 0049AFC8 push esi
    Push(c, c.edi);  // 0049AFC9 push edi
    Push(c, 0x3F800000u);  // 0049AFCA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0049AFD4);  // 0049AFCF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0049AFD4 add esp, 0x04
    Push(c, 0x82DDA8u);  // 0049AFD7 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0049AFDC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0049AFE5);  // 0049AFE0 call 0x0011EB50
    Push(c, 0x7FB608u);  // 0049AFE5 push 0x7FB608
    c.ecx = c.esp + 0xCu;  // 0049AFEA lea ecx, [esp+0x0C]
    W32(c.esp + 0x84u, 0x0u);  // 0049AFEE mov dword ptr [esp+0x84], 0x00
    CallAt(c, 0x0011EB50, 0x0049AFFE);  // 0049AFF9 call 0x0011EB50
    Push(c, 0x0u);  // 0049AFFE push 0x00
    Push(c, 0x0u);  // 0049B000 push 0x00
    c.eax = c.esp + 0x18u;  // 0049B002 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049B006 push eax
    c.ecx = c.esp + 0x14u;  // 0049B007 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0049B00B push ecx
    W8(c.esp + 0x90u, uint8_t(0x1u));  // 0049B00C mov byte ptr [esp+0x90], 0x01
    CallAt(c, R32(0x9221CCu), 0x0049B01A);  // 0049B014 call [0x009221CC]
    c.edi = c.eax;  // 0049B01A mov edi, eax
    c.esp = c.esp + 0x10u;  // 0049B01C add esp, 0x10
    if (c.edi == 0xFFFFFFFFu) {  // 0049B022 jnz 0x0049B026
        c.edi = 0u;  // 0049B024 xor edi, edi
    }
    c.ecx = c.esp + 0x8u;  // 0049B026 lea ecx, [esp+0x08]
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 0049B02A mov byte ptr [esp+0x80], 0x00
    CallAt(c, 0x0011D640, 0x0049B037);  // 0049B032 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0049B037 lea ecx, [esp+0x10]
    W32(c.esp + 0x80u, 0xFFFFFFFFu);  // 0049B03B mov dword ptr [esp+0x80], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049B04B);  // 0049B046 call 0x0011D640
    c.ecx = R32(0x921D04u);  // 0049B04B mov ecx, [0x00921D04]
    c.edx = c.esp + 0x10u;  // 0049B051 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0049B055 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049B056 add ecx, 0x19C
    W32(c.esp + 0xCu, 0xB9E77A2Du);  // 0049B05C mov dword ptr [esp+0x0C], 0xB9E77A2D
    W32(c.esp + 0x14u, 0x18F3A8CEu);  // 0049B064 mov dword ptr [esp+0x14], 0x18F3A8CE
    CallAt(c, 0x004641E0, 0x0049B071);  // 0049B06C call 0x004641E0
    c.esi = c.eax;  // 0049B071 mov esi, eax
    c.eax = c.esp + 0x8u;  // 0049B073 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0049B077 push eax
    c.ecx = c.esp + 0x14u;  // 0049B078 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0049B07C push ecx
    c.ecx = c.esi;  // 0049B07D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049B084);  // 0049B07F call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0049B084 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0049B087 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0049B08D jnz 0x0049B0B2
        c.edx = c.esp + 0x10u;  // 0049B08F lea edx, [esp+0x10]
        Push(c, c.edx);  // 0049B093 push edx
        c.eax = c.esp + 0xCu;  // 0049B094 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0049B098 push eax
        c.ecx = c.esi;  // 0049B099 mov ecx, esi
        W32(c.esp + 0x18u, 0xB9E77A2Du);  // 0049B09B mov dword ptr [esp+0x18], 0xB9E77A2D
        W32(c.esp + 0x1Cu, 0x0u);  // 0049B0A3 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x0049B0B0);  // 0049B0AB call 0x004608A0
        c.eax = R32(c.eax);  // 0049B0B0 mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 0049B0B2 mov esi, [eax+0x0C]
    c.ecx = c.esp + 0x10u;  // 0049B0B5 lea ecx, [esp+0x10]
    Push(c, c.edi);  // 0049B0B9 push edi
    Push(c, c.ecx);  // 0049B0BA push ecx
    CallAt(c, R32(0x922AC0u), 0x0049B0C1);  // 0049B0BB call [0x00922AC0]
    c.edx = R32(c.eax);  // 0049B0C1 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0049B0C3 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049B0C7 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0049B0CA mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049B0CE mov edx, [eax+0x08]
    c.eax = R32(0x921D04u);  // 0049B0D1 mov eax, [0x00921D04]
    W32(c.esp + 0x34u, c.edx);  // 0049B0D6 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x85Cu);  // 0049B0DA mov ecx, [eax+0x85C]
    Push(c, c.ecx);  // 0049B0E0 push ecx
    c.edx = c.esp + 0x60u;  // 0049B0E1 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0049B0E5 push edx
    CallAt(c, R32(0x922B20u), 0x0049B0EC);  // 0049B0E6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0049B0EC mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0049B0EE mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049B0F2 mov edx, [eax+0x04]
    c.ecx = R32(0x921D04u);  // 0049B0F5 mov ecx, [0x00921D04]
    W32(c.esp + 0x44u, c.edx);  // 0049B0FB mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0049B0FF mov eax, [eax+0x08]
    Push(c, c.esi);  // 0049B102 push esi
    W32(c.esp + 0x4Cu, c.eax);  // 0049B103 mov [esp+0x4C], eax
    c.eax = R32(c.ecx + 0x85Cu);  // 0049B107 mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x38u;  // 0049B10D lea edx, [esp+0x38]
    Push(c, c.edx);  // 0049B111 push edx
    c.ecx = c.esp + 0x48u;  // 0049B112 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0049B116 push ecx
    Push(c, 0x54E3B2B6u);  // 0049B117 push 0x54E3B2B6
    Push(c, c.eax);  // 0049B11C push eax
    CallAt(c, R32(0x9224C0u), 0x0049B123);  // 0049B11D call [0x009224C0]
    c.edx = R32(0x921D04u);  // 0049B123 mov edx, [0x00921D04]
    c.esp = c.esp + 0x24u;  // 0049B129 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0049B12C mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049B131 push eax
    Push(c, c.ecx);  // 0049B132 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0049B133 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0049B139 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0049B13B mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0049B13F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0049B146);  // 0049B141 call 0x0011E570
    c.ecx = R32(0x921D04u);  // 0049B146 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049B14C add esp, 0x08
    c.edx = c.esp + 0x10u;  // 0049B14F lea edx, [esp+0x10]
    Push(c, c.edx);  // 0049B153 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049B154 add ecx, 0x19C
    W32(c.esp + 0xCu, 0x4DC98FA7u);  // 0049B15A mov dword ptr [esp+0x0C], 0x4DC98FA7
    W32(c.esp + 0x14u, 0x18F3A8CEu);  // 0049B162 mov dword ptr [esp+0x14], 0x18F3A8CE
    CallAt(c, 0x004641E0, 0x0049B16F);  // 0049B16A call 0x004641E0
    c.esi = c.eax;  // 0049B16F mov esi, eax
    c.eax = c.esp + 0x8u;  // 0049B171 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0049B175 push eax
    c.ecx = c.esp + 0x14u;  // 0049B176 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0049B17A push ecx
    c.ecx = c.esi;  // 0049B17B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049B182);  // 0049B17D call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 0049B182 mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x10u);  // 0049B185 mov ecx, [esp+0x10]
    if (c.ecx == c.eax) {  // 0049B18B jnz 0x0049B1B0
        c.edx = c.esp + 0x10u;  // 0049B18D lea edx, [esp+0x10]
        Push(c, c.edx);  // 0049B191 push edx
        c.eax = c.esp + 0x20u;  // 0049B192 lea eax, [esp+0x20]
        Push(c, c.eax);  // 0049B196 push eax
        c.ecx = c.esi;  // 0049B197 mov ecx, esi
        W32(c.esp + 0x18u, 0x4DC98FA7u);  // 0049B199 mov dword ptr [esp+0x18], 0x4DC98FA7
        W32(c.esp + 0x1Cu, 0x0u);  // 0049B1A1 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x0049B1AE);  // 0049B1A9 call 0x004608A0
        c.ecx = R32(c.eax);  // 0049B1AE mov ecx, [eax]
    }
    c.esi = R32(c.ecx + 0xCu);  // 0049B1B0 mov esi, [ecx+0x0C]
    c.ecx = c.esp + 0x60u;  // 0049B1B3 lea ecx, [esp+0x60]
    Push(c, c.edi);  // 0049B1B7 push edi
    Push(c, c.ecx);  // 0049B1B8 push ecx
    CallAt(c, R32(0x922AC0u), 0x0049B1BF);  // 0049B1B9 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0049B1BF mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0049B1C1 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049B1C5 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0049B1C8 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049B1CC mov edx, [eax+0x08]
    c.eax = R32(0x921D04u);  // 0049B1CF mov eax, [0x00921D04]
    W32(c.esp + 0x4Cu, c.edx);  // 0049B1D4 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x85Cu);  // 0049B1D8 mov ecx, [eax+0x85C]
    Push(c, c.ecx);  // 0049B1DE push ecx
    c.edx = c.esp + 0x78u;  // 0049B1DF lea edx, [esp+0x78]
    Push(c, c.edx);  // 0049B1E3 push edx
    CallAt(c, R32(0x922B20u), 0x0049B1EA);  // 0049B1E4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0049B1EA mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0049B1EC mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049B1F0 mov edx, [eax+0x04]
    c.ecx = R32(0x921D04u);  // 0049B1F3 mov ecx, [0x00921D04]
    W32(c.esp + 0x5Cu, c.edx);  // 0049B1F9 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 0049B1FD mov eax, [eax+0x08]
    Push(c, c.esi);  // 0049B200 push esi
    W32(c.esp + 0x64u, c.eax);  // 0049B201 mov [esp+0x64], eax
    c.eax = R32(c.ecx + 0x85Cu);  // 0049B205 mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x50u;  // 0049B20B lea edx, [esp+0x50]
    Push(c, c.edx);  // 0049B20F push edx
    c.ecx = c.esp + 0x60u;  // 0049B210 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0049B214 push ecx
    Push(c, 0x54E3B2B6u);  // 0049B215 push 0x54E3B2B6
    Push(c, c.eax);  // 0049B21A push eax
    CallAt(c, R32(0x9224C0u), 0x0049B221);  // 0049B21B call [0x009224C0]
    c.edx = R32(0x921D04u);  // 0049B221 mov edx, [0x00921D04]
    c.esp = c.esp + 0x24u;  // 0049B227 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0049B22A mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049B22F push eax
    Push(c, c.ecx);  // 0049B230 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0049B231 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0049B237 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0049B239 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0049B23D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0049B244);  // 0049B23F call 0x0011E570
    c.ecx = R32(c.esp + 0x80u);  // 0049B244 mov ecx, [esp+0x80]
    c.esp = c.esp + 0x8u;  // 0049B24B add esp, 0x08
    c.edi = Pop(c);  // 0049B24E pop edi
    W32(c.fs_base, c.ecx);  // 0049B24F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0049B256 pop esi
    c.esp = c.esp + 0x7Cu;  // 0049B257 add esp, 0x7C
    return Ret(c);  // 0049B25A ret
}

// BroLvl_oran_EndOn_GetFloat_130c_trigger_looking_at_bloomfiel (0049C390): calls the script interface's Scr_EndOn, the script interface's ScrActor_GetFloat_130c, the script interface's ScrActor_SetFloat_130c, the script interface's ScrSentient_SetInt_30, Scr_WaitTill, the script interface's GScr_GetEntArray ("trigger_looking_at_bloomfield"), Scr_WaitTill, Scr_Wait, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, Scr_Wait, the script interface's GScr_GetEntArray ("hanger1_grenade_target"), the script interface's Scr_RandomInt, BroLvl_oran_Call_474FA0 ("SQD_BLO_ING_01_GetDownGre", "SQD_BLO_ING_04_GrenadeTak"), the script interface's ScrEnt_GetOrigin, Scr_StartThread_ent_vec_f_f_PROLOGUE; threads of BroScr_TryThrowGrenadeRightHand; in an SEH frame, its script strings released
void BroLvl_oran_EndOn_GetFloat_130c_trigger_looking_at_bloomfiel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0049C390 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0049C396 push 0xFFFFFFFF
    Push(c, 0x341EC7u);  // 0049C398 push 0x341EC7
    Push(c, c.eax);  // 0049C39D push eax
    c.eax = R32(0x921D04u);  // 0049C39E mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 0049C3A3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 0049C3AA sub esp, 0x44
    ua = c.eax;
    Push(c, c.esi);  // 0049C3AF push esi
    Push(c, c.edi);  // 0049C3B0 push edi
    if (ua != 0) {  // 0049C3B1 jz 0x0049C3B8
        c.eax = c.eax + 0x4u;  // 0049C3B3 add eax, 0x04
        goto loc_0049C3BA;  // 0049C3B6 jmp 0x0049C3BA
    }
    c.eax = 0u;  // 0049C3B8 xor eax, eax
loc_0049C3BA:
    c.eax = R32(c.eax);  // 0049C3BA mov eax, [eax]
    Push(c, 0xE5942EDCu);  // 0049C3BC push 0xE5942EDC
    Push(c, c.eax);  // 0049C3C1 push eax
    CallAt(c, R32(0x922188u), 0x0049C3C8);  // 0049C3C2 call [0x00922188]
    c.esi = R32(c.esp + 0x64u);  // 0049C3C8 mov esi, [esp+0x64]
    Push(c, c.esi);  // 0049C3CC push esi
    CallAt(c, R32(0x922D50u), 0x0049C3D3);  // 0049C3CD call [0x00922D50]
    FstpF(c, c.esp + 0x68u);  // 0049C3D3 fstp [esp+0x68]
    c.eax = R32(0x921D04u);  // 0049C3D7 mov eax, [0x00921D04]
    c.ecx = R32(c.esp + 0x68u);  // 0049C3DC mov ecx, [esp+0x68]
    Push(c, 0x0u);  // 0049C3E0 push 0x00
    Push(c, c.esi);  // 0049C3E2 push esi
    W32(c.eax + 0x970u, c.ecx);  // 0049C3E3 mov [eax+0x970], ecx
    CallAt(c, R32(0x922D54u), 0x0049C3EF);  // 0049C3E9 call [0x00922D54]
    Push(c, 0x1u);  // 0049C3EF push 0x01
    Push(c, c.esi);  // 0049C3F1 push esi
    CallAt(c, R32(0x922E0Cu), 0x0049C3F8);  // 0049C3F2 call [0x00922E0C]
    c.esp = c.esp + 0x1Cu;  // 0049C3F8 add esp, 0x1C
    c.eax = 0x32304Cu;  // 0049C3FB mov eax, 0x32304C
    Push(c, c.eax);  // 0049C400 push eax
    Push(c, c.ecx);  // 0049C401 push ecx
    c.eax = c.esp;  // 0049C402 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 0049C404 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 0049C408 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0049C40F);  // 0049C40A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049C40F add esp, 0x08
    Push(c, 0x7FB820u);  // 0049C412 push 0x7FB820
    c.ecx = c.esp + 0x60u;  // 0049C417 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x0049C420);  // 0049C41B call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0049C420 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0049C425 push eax
    Push(c, c.ecx);  // 0049C426 push ecx
    W32(c.esp + 0x10u, c.esp);  // 0049C427 mov [esp+0x10], esp
    c.edi = c.esp;  // 0049C42B mov edi, esp
    Push(c, 0x0u);  // 0049C42D push 0x00
    Push(c, 0x0u);  // 0049C42F push 0x00
    Push(c, 0x0u);  // 0049C431 push 0x00
    c.edx = c.esp + 0x70u;  // 0049C433 lea edx, [esp+0x70]
    Push(c, 0xD786B4Cu);  // 0049C437 push 0xD786B4C
    Push(c, c.edx);  // 0049C43C push edx
    W32(c.esp + 0x70u, 0x0u);  // 0049C43D mov dword ptr [esp+0x70], 0x00
    CallAt(c, R32(0x9221C4u), 0x0049C44B);  // 0049C445 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0049C44B add esp, 0x14
    W32(c.edi, c.eax);  // 0049C44E mov [edi], eax
    CallAt(c, 0x0011E570, 0x0049C455);  // 0049C450 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049C455 add esp, 0x08
    c.ecx = c.esp + 0x5Cu;  // 0049C458 lea ecx, [esp+0x5C]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0049C45C mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049C469);  // 0049C464 call 0x0011D640
    Push(c, 0x3F000000u);  // 0049C469 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0049C473);  // 0049C46E call 0x0011E4F0
    c.ecx = R32(0x921D04u);  // 0049C473 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 0049C479 add esp, 0x04
    c.eax = c.esp + 0x5Cu;  // 0049C47C lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0049C480 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049C481 add ecx, 0x19C
    W32(c.esp + 0xCu, 0xE82AA9A7u);  // 0049C487 mov dword ptr [esp+0x0C], 0xE82AA9A7
    W32(c.esp + 0x60u, 0x18F3A8CEu);  // 0049C48F mov dword ptr [esp+0x60], 0x18F3A8CE
    CallAt(c, 0x004641E0, 0x0049C49C);  // 0049C497 call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 0049C49C lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0049C4A0 push ecx
    c.edi = c.eax;  // 0049C4A1 mov edi, eax
    c.edx = c.esp + 0x60u;  // 0049C4A3 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0049C4A7 push edx
    c.ecx = c.edi;  // 0049C4A8 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0049C4AF);  // 0049C4AA call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0049C4AF mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x5Cu);  // 0049C4B2 mov eax, [esp+0x5C]
    if (c.eax == c.ecx) {  // 0049C4B8 jnz 0x0049C4DD
        c.eax = c.esp + 0x10u;  // 0049C4BA lea eax, [esp+0x10]
        Push(c, c.eax);  // 0049C4BE push eax
        c.ecx = c.esp + 0xCu;  // 0049C4BF lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0049C4C3 push ecx
        c.ecx = c.edi;  // 0049C4C4 mov ecx, edi
        W32(c.esp + 0x18u, 0xE82AA9A7u);  // 0049C4C6 mov dword ptr [esp+0x18], 0xE82AA9A7
        W32(c.esp + 0x1Cu, 0x0u);  // 0049C4CE mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x0049C4DB);  // 0049C4D6 call 0x004608A0
        c.eax = R32(c.eax);  // 0049C4DB mov eax, [eax]
    }
    c.edx = R32(0x921D04u);  // 0049C4DD mov edx, [0x00921D04]
    c.edi = R32(c.eax + 0xCu);  // 0049C4E3 mov edi, [eax+0x0C]
    c.eax = R32(c.edx + 0x850u);  // 0049C4E6 mov eax, [edx+0x850]
    Push(c, c.eax);  // 0049C4EC push eax
    c.ecx = c.esp + 0x14u;  // 0049C4ED lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0049C4F1 push ecx
    CallAt(c, R32(0x922BA0u), 0x0049C4F8);  // 0049C4F2 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0049C4F8 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 0049C4FA mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049C4FE mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0049C501 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049C505 mov edx, [eax+0x08]
    c.eax = R32(0x921D04u);  // 0049C508 mov eax, [0x00921D04]
    W32(c.esp + 0x2Cu, c.edx);  // 0049C50D mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x850u);  // 0049C511 mov ecx, [eax+0x850]
    Push(c, c.ecx);  // 0049C517 push ecx
    c.edx = c.esp + 0x40u;  // 0049C518 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0049C51C push edx
    CallAt(c, R32(0x922B20u), 0x0049C523);  // 0049C51D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0049C523 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0049C525 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049C529 mov edx, [eax+0x04]
    c.ecx = R32(0x921D04u);  // 0049C52C mov ecx, [0x00921D04]
    W32(c.esp + 0x3Cu, c.edx);  // 0049C532 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0049C536 mov eax, [eax+0x08]
    Push(c, c.edi);  // 0049C539 push edi
    W32(c.esp + 0x44u, c.eax);  // 0049C53A mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0x850u);  // 0049C53E mov eax, [ecx+0x850]
    c.edx = c.esp + 0x30u;  // 0049C544 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0049C548 push edx
    c.ecx = c.esp + 0x40u;  // 0049C549 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0049C54D push ecx
    Push(c, 0x54E3B2B6u);  // 0049C54E push 0x54E3B2B6
    Push(c, c.eax);  // 0049C553 push eax
    CallAt(c, R32(0x9224C0u), 0x0049C55A);  // 0049C554 call [0x009224C0]
    c.edx = R32(0x921D04u);  // 0049C55A mov edx, [0x00921D04]
    c.esp = c.esp + 0x24u;  // 0049C560 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0049C563 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049C568 push eax
    Push(c, c.ecx);  // 0049C569 push ecx
    c.ecx = R32(c.edx + 0x850u);  // 0049C56A mov ecx, [edx+0x850]
    c.eax = c.esp;  // 0049C570 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 0049C572 mov [esp+0x64], esp
    W32(c.eax, c.ecx);  // 0049C576 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0049C57D);  // 0049C578 call 0x0011E570
    Push(c, 0x3F800000u);  // 0049C57D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0049C587);  // 0049C582 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0049C587 add esp, 0x0C
    Push(c, 0x7FB808u);  // 0049C58A push 0x7FB808
    c.ecx = c.esp + 0x60u;  // 0049C58F lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x0049C598);  // 0049C593 call 0x0011EB50
    Push(c, 0x0u);  // 0049C598 push 0x00
    Push(c, 0x0u);  // 0049C59A push 0x00
    Push(c, 0x0u);  // 0049C59C push 0x00
    c.edx = c.esp + 0x68u;  // 0049C59E lea edx, [esp+0x68]
    Push(c, 0xD786B4Cu);  // 0049C5A2 push 0xD786B4C
    Push(c, c.edx);  // 0049C5A7 push edx
    W32(c.esp + 0x68u, 0x1u);  // 0049C5A8 mov dword ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221C4u), 0x0049C5B6);  // 0049C5B0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0049C5B6 add esp, 0x14
    c.ecx = c.esp + 0x5Cu;  // 0049C5B9 lea ecx, [esp+0x5C]
    c.edi = c.eax;  // 0049C5BD mov edi, eax
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0049C5BF mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049C5CC);  // 0049C5C7 call 0x0011D640
    Push(c, 0x64u);  // 0049C5CC push 0x64
    CallAt(c, R32(0x92222Cu), 0x0049C5D4);  // 0049C5CE call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0049C5D4 add esp, 0x04
    ua = c.eax; ub = 0x32u;
    Push(c, c.ecx);  // 0049C5DA push ecx
    W32(c.esp + 0x60u, c.esp);  // 0049C5DB mov [esp+0x60], esp
    c.ecx = c.esp;  // 0049C5DF mov ecx, esp
    if (int32_t(ua) < int32_t(ub)) {  // 0049C5E1 jnl 0x0049C5EA
        Push(c, 0x7F5B64u);  // 0049C5E3 push 0x7F5B64
        goto loc_0049C5EF;  // 0049C5E8 jmp 0x0049C5EF
    }
    Push(c, 0x7F5B14u);  // 0049C5EA push 0x7F5B14
loc_0049C5EF:
    CallAt(c, 0x0011EB50, 0x0049C5F4);  // 0049C5EF call 0x0011EB50
    Push(c, c.ecx);  // 0049C5F4 push ecx
    c.ecx = R32(0x921D04u);  // 0049C5F5 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 0049C5FB mov edx, [ecx+0x850]
    c.eax = c.esp;  // 0049C601 mov eax, esp
    W32(c.eax, c.edx);  // 0049C603 mov [eax], edx
    W32(c.esp + 0x64u, c.esp);  // 0049C605 mov [esp+0x64], esp
    CallAt(c, 0x00474FA0, 0x0049C60E);  // 0049C609 call 0x00474FA0
    LoadSS(c, 0, R32(0x83EBA8u));  // 0049C60E movss xmm0, dword ptr [0x0083EBA8]
    c.esp = c.esp + 0x8u;  // 0049C616 add esp, 0x08
    c.eax = c.esp + 0x40u;  // 0049C619 lea eax, [esp+0x40]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0049C61D movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0049C623 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.edi);  // 0049C62B push edi
    Push(c, c.eax);  // 0049C62C push eax
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0049C62D movss [esp+0x10], xmm0
    CallAt(c, R32(0x922B20u), 0x0049C639);  // 0049C633 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0049C639 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0049C63B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0049C63E mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0049C641 add esp, 0x08
    W32(c.esp + 0x28u, c.ecx);  // 0049C644 mov [esp+0x28], ecx
    c.ecx = c.esp + 0x5Cu;  // 0049C648 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0049C64C push ecx
    W32(c.esp + 0x30u, c.edx);  // 0049C64D mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 0049C651 mov [esp+0x34], eax
    c.edx = c.esp + 0xCu;  // 0049C655 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0049C659 push edx
    c.eax = c.esp + 0x30u;  // 0049C65A lea eax, [esp+0x30]
    Push(c, c.eax);  // 0049C65E push eax
    Push(c, c.ecx);  // 0049C65F push ecx
    c.eax = c.esp;  // 0049C660 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0049C662 mov [esp+0x20], esp
    Push(c, 0x1372B0u);  // 0049C666 push 0x1372B0
    Push(c, 0x0u);  // 0049C66B push 0x00
    Push(c, 0x0u);  // 0049C66D push 0x00
    Push(c, 0x0u);  // 0049C66F push 0x00
    Push(c, 0x0u);  // 0049C671 push 0x00
    W32(c.eax, c.esi);  // 0049C673 mov [eax], esi
    CallAt(c, 0x0045B440, 0x0049C67A);  // 0049C675 call 0x0045B440
    c.ecx = R32(c.esp + 0x70u);  // 0049C67A mov ecx, [esp+0x70]
    c.esp = c.esp + 0x24u;  // 0049C67E add esp, 0x24
    c.edi = Pop(c);  // 0049C681 pop edi
    W32(c.fs_base, c.ecx);  // 0049C682 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0049C689 pop esi
    c.esp = c.esp + 0x50u;  // 0049C68A add esp, 0x50
    return Ret(c);  // 0049C68D ret
}

// BroLvl_oran_NotifyFFFFFFFF (0049D730): calls the script interface's Scr_QueueNotify, the script interface's GScr_Unlink, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagAngles, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill (notify hashes 0xFFFFFFFF, 0x78DBE561, 0x54E3B2B6, 0xED32CEB0); in an SEH frame, its script strings released
void BroLvl_oran_NotifyFFFFFFFF(X86Context& c) {
    Push(c, c.ebp);  // 0049D730 push ebp
    c.ebp = c.esp;  // 0049D731 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0049D733 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 0049D736 push 0xFFFFFFFF
    Push(c, 0x341FA9u);  // 0049D738 push 0x341FA9
    c.eax = R32(c.fs_base);  // 0049D73D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0049D743 push eax
    W32(c.fs_base, c.esp);  // 0049D744 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x90u;  // 0049D74B sub esp, 0x90
    Push(c, c.ebx);  // 0049D751 push ebx
    Push(c, c.esi);  // 0049D752 push esi
    c.esi = R32(c.ebp + 0xCu);  // 0049D753 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0049D756 push edi
    Push(c, 0x78DBE561u);  // 0049D757 push 0x78DBE561
    Push(c, c.esi);  // 0049D75C push esi
    CallAt(c, R32(0x9221A4u), 0x0049D763);  // 0049D75D call [0x009221A4]
    Push(c, c.esi);  // 0049D763 push esi
    CallAt(c, R32(0x92250Cu), 0x0049D76A);  // 0049D764 call [0x0092250C]
    c.esp = c.esp + 0xCu;  // 0049D76A add esp, 0x0C
    c.eax = c.esp + 0x18u;  // 0049D76D lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049D771 push eax
    c.ecx = c.ebp + 0xCu;  // 0049D772 lea ecx, [ebp+0x0C]
    CallAt(c, 0x0011A170, 0x0049D77A);  // 0049D775 call 0x0011A170
    Push(c, c.eax);  // 0049D77A push eax
    c.ecx = c.esp + 0x20u;  // 0049D77B lea ecx, [esp+0x20]
    c.ebx = 0x7ABF9074u;  // 0049D77F mov ebx, 0x7ABF9074
    Push(c, c.ecx);  // 0049D784 push ecx
    W32(c.esp + 0xACu, 0x0u);  // 0049D785 mov dword ptr [esp+0xAC], 0x00
    W32(c.esp + 0x18u, c.ebx);  // 0049D790 mov [esp+0x18], ebx
    CallAt(c, 0x0011D8B0, 0x0049D799);  // 0049D794 call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049D799 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049D79F add esp, 0x08
    Push(c, c.eax);  // 0049D7A2 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049D7A3 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049D7AE);  // 0049D7A9 call 0x004641E0
    c.edi = c.eax;  // 0049D7AE mov edi, eax
    c.edx = c.esp + 0x10u;  // 0049D7B0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0049D7B4 push edx
    c.eax = c.esp + 0x18u;  // 0049D7B5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049D7B9 push eax
    c.ecx = c.edi;  // 0049D7BA mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0049D7C1);  // 0049D7BC call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0049D7C1 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0049D7C4 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0049D7CA jnz 0x0049D7EB
        c.ecx = c.esp + 0x38u;  // 0049D7CC lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0049D7D0 push ecx
        c.edx = c.esp + 0x44u;  // 0049D7D1 lea edx, [esp+0x44]
        Push(c, c.edx);  // 0049D7D5 push edx
        c.ecx = c.edi;  // 0049D7D6 mov ecx, edi
        W32(c.esp + 0x40u, c.ebx);  // 0049D7D8 mov [esp+0x40], ebx
        W32(c.esp + 0x44u, 0x0u);  // 0049D7DC mov dword ptr [esp+0x44], 0x00
        CallAt(c, 0x004608A0, 0x0049D7E9);  // 0049D7E4 call 0x004608A0
        c.eax = R32(c.eax);  // 0049D7E9 mov eax, [eax]
    }
    c.edi = R32(c.eax + 0xCu);  // 0049D7EB mov edi, [eax+0x0C]
    Push(c, c.ecx);  // 0049D7EE push ecx
    c.eax = c.esp;  // 0049D7EF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0049D7F1 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0049D7F5 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049D7FC);  // 0049D7F7 call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049D7FC movss xmm0, dword ptr [0x00922EB8]
    c.ebx = R32(c.ebp + 0x8u);  // 0049D804 mov ebx, [ebp+0x08]
    Push(c, c.eax);  // 0049D807 push eax
    c.eax = c.esp + 0x28u;  // 0049D808 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0049D80C push eax
    Push(c, c.ebx);  // 0049D80D push ebx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0049D80E movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0049D814 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0049D81A movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x0049D826);  // 0049D820 call [0x00922620]
    c.eax = R32(c.esp + 0x38u);  // 0049D826 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x30u);  // 0049D82A mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 0049D82E mov edx, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 0049D832 add esp, 0x0C
    W32(c.esp + 0x54u, c.eax);  // 0049D835 mov [esp+0x54], eax
    c.eax = c.esp;  // 0049D839 mov eax, esp
    W32(c.esp + 0x4Cu, c.ecx);  // 0049D83B mov [esp+0x4C], ecx
    W32(c.esp + 0x50u, c.edx);  // 0049D83F mov [esp+0x50], edx
    W32(c.esp + 0x14u, c.esp);  // 0049D843 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0049D847 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049D84E);  // 0049D849 call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049D84E movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049D856 push eax
    c.ecx = c.esp + 0x34u;  // 0049D857 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0049D85B push ecx
    Push(c, c.ebx);  // 0049D85C push ebx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0049D85D movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0049D863 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0049D869 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049D875);  // 0049D86F call [0x0092261C]
    c.edx = R32(c.esp + 0x3Cu);  // 0049D875 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 0049D879 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0049D87D mov ecx, [esp+0x44]
    Push(c, c.edi);  // 0049D881 push edi
    W32(c.esp + 0x80u, c.edx);  // 0049D882 mov [esp+0x80], edx
    c.edx = c.esp + 0x5Cu;  // 0049D889 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0049D88D push edx
    W32(c.esp + 0x88u, c.eax);  // 0049D88E mov [esp+0x88], eax
    c.eax = c.esp + 0x84u;  // 0049D895 lea eax, [esp+0x84]
    Push(c, c.eax);  // 0049D89C push eax
    Push(c, 0x54E3B2B6u);  // 0049D89D push 0x54E3B2B6
    Push(c, c.esi);  // 0049D8A2 push esi
    W32(c.esp + 0x98u, c.ecx);  // 0049D8A3 mov [esp+0x98], ecx
    CallAt(c, R32(0x9224C0u), 0x0049D8B0);  // 0049D8AA call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0049D8B0 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 0049D8B3 lea ecx, [esp+0x18]
    W32(c.esp + 0xA4u, 0xFFFFFFFFu);  // 0049D8B7 mov dword ptr [esp+0xA4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049D8C7);  // 0049D8C2 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0049D8C7 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049D8CC push eax
    Push(c, c.ecx);  // 0049D8CD push ecx
    c.eax = c.esp;  // 0049D8CE mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0049D8D0 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0049D8D4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0049D8DB);  // 0049D8D6 call 0x0011E570
    W32(c.esp + 0x20u, 0xED32CEB0u);  // 0049D8DB mov dword ptr [esp+0x20], 0xED32CEB0
    c.ebx = 0x54E3B2B6u;  // 0049D8E3 mov ebx, 0x54E3B2B6
loc_0049D8E8:
    c.esp = c.esp + 0x8u;  // 0049D8E8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0049D8EB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0049D8EF push ecx
    c.ecx = c.ebp + 0xCu;  // 0049D8F0 lea ecx, [ebp+0x0C]
    CallAt(c, 0x0011A170, 0x0049D8F8);  // 0049D8F3 call 0x0011A170
    Push(c, c.eax);  // 0049D8F8 push eax
    c.edx = c.esp + 0x3Cu;  // 0049D8F9 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0049D8FD push edx
    W32(c.esp + 0xACu, 0x1u);  // 0049D8FE mov dword ptr [esp+0xAC], 0x01
    CallAt(c, 0x0011D8B0, 0x0049D90E);  // 0049D909 call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049D90E mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049D914 add esp, 0x08
    Push(c, c.eax);  // 0049D917 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049D918 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049D923);  // 0049D91E call 0x004641E0
    c.edi = c.eax;  // 0049D923 mov edi, eax
    c.eax = c.esp + 0x18u;  // 0049D925 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049D929 push eax
    c.ecx = c.esp + 0x14u;  // 0049D92A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0049D92E push ecx
    c.ecx = c.edi;  // 0049D92F mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0049D936);  // 0049D931 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0049D936 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0049D939 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0049D93F jnz 0x0049D968
        c.edx = c.esp + 0x40u;  // 0049D941 lea edx, [esp+0x40]
        Push(c, c.edx);  // 0049D945 push edx
        c.eax = c.esp + 0x7Cu;  // 0049D946 lea eax, [esp+0x7C]
        Push(c, c.eax);  // 0049D94A push eax
        c.ecx = c.edi;  // 0049D94B mov ecx, edi
        W32(c.esp + 0x48u, 0xED32CEB0u);  // 0049D94D mov dword ptr [esp+0x48], 0xED32CEB0
        W32(c.esp + 0x4Cu, 0x0u);  // 0049D955 mov dword ptr [esp+0x4C], 0x00
        CallAt(c, 0x004608A0, 0x0049D962);  // 0049D95D call 0x004608A0
        c.eax = R32(c.eax);  // 0049D962 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 0049D964 mov [esp+0x10], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0049D968 mov edi, [eax+0x0C]
    c.ecx = c.esp + 0x80u;  // 0049D96B lea ecx, [esp+0x80]
    Push(c, c.esi);  // 0049D972 push esi
    Push(c, c.ecx);  // 0049D973 push ecx
    CallAt(c, R32(0x922BA0u), 0x0049D97A);  // 0049D974 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0049D97A mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 0049D97C mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049D980 mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 0049D983 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049D987 mov edx, [eax+0x08]
    c.eax = c.esp + 0x94u;  // 0049D98A lea eax, [esp+0x94]
    Push(c, c.esi);  // 0049D991 push esi
    Push(c, c.eax);  // 0049D992 push eax
    W32(c.esp + 0x6Cu, c.edx);  // 0049D993 mov [esp+0x6C], edx
    CallAt(c, R32(0x922B20u), 0x0049D99D);  // 0049D997 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0049D99D mov ecx, [eax]
    W32(c.esp + 0x70u, c.ecx);  // 0049D99F mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049D9A3 mov edx, [eax+0x04]
    Push(c, c.edi);  // 0049D9A6 push edi
    W32(c.esp + 0x78u, c.edx);  // 0049D9A7 mov [esp+0x78], edx
    c.eax = R32(c.eax + 0x8u);  // 0049D9AB mov eax, [eax+0x08]
    c.ecx = c.esp + 0x68u;  // 0049D9AE lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0049D9B2 push ecx
    c.edx = c.esp + 0x78u;  // 0049D9B3 lea edx, [esp+0x78]
    Push(c, c.edx);  // 0049D9B7 push edx
    Push(c, 0x54E3B2B6u);  // 0049D9B8 push 0x54E3B2B6
    Push(c, c.esi);  // 0049D9BD push esi
    W32(c.esp + 0x8Cu, c.eax);  // 0049D9BE mov [esp+0x8C], eax
    CallAt(c, R32(0x9224C0u), 0x0049D9CB);  // 0049D9C5 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0049D9CB add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0049D9CE lea ecx, [esp+0x14]
    W32(c.esp + 0xA4u, 0xFFFFFFFFu);  // 0049D9D2 mov dword ptr [esp+0xA4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049D9E2);  // 0049D9DD call 0x0011D640
    Push(c, c.ebx);  // 0049D9E2 push ebx
    Push(c, c.ecx);  // 0049D9E3 push ecx
    c.eax = c.esp;  // 0049D9E4 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0049D9E6 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0049D9EA mov [eax], esi
    CallAt(c, 0x0011E570, 0x0049D9F1);  // 0049D9EC call 0x0011E570
    goto loc_0049D8E8;  // 0049D9F1 jmp 0x0049D8E8
}

// BroLvl_oran_SetEntFlag400_Slot_E2A39A33_tag_passenger (004A30D0): calls the script interface's GScr_SetEntFlag400, ScrField_Slot_E2A39A33, ScrField_Slot_E2A39A33 ("tag_passenger"), DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScrField_Slot_E2A39A33, the script interface's GScr_GetTagAngles ("tag_passenger", "tag_passenger"), the script interface's GScr_GetTagOrigin, the script interface's GScr_ActorTryTeleport, BroLvl_oran_UnloadPassenger_2, Scr_Wait, the script interface's Ent_ClearFlag400, Scr_Wait, ScrField_Slot_E2A39A33, DynArray_Resize, the script interface's GScr_Delete, ScrField_Slot_E2A39A33, PtrArray_EraseAt_ORAN; sets to 1 the byte +0x54 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_SetEntFlag400_Slot_E2A39A33_tag_passenger(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    c.eax = R32(c.fs_base);  // 004A30D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004A30D6 push 0xFFFFFFFF
    Push(c, 0x3424B3u);  // 004A30D8 push 0x3424B3
    Push(c, c.eax);  // 004A30DD push eax
    c.eax = R32(c.esp + 0x14u);  // 004A30DE mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 004A30E2 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 004A30E9 sub esp, 0x3C
    Push(c, c.ebx);  // 004A30EC push ebx
    Push(c, c.ebp);  // 004A30ED push ebp
    Push(c, c.esi);  // 004A30EE push esi
    Push(c, c.edi);  // 004A30EF push edi
    Push(c, c.eax);  // 004A30F0 push eax
    CallAt(c, R32(0x922568u), 0x004A30F7);  // 004A30F1 call [0x00922568]
    c.edi = R32(c.esp + 0x60u);  // 004A30F7 mov edi, [esp+0x60]
    c.esp = c.esp + 0x4u;  // 004A30FB add esp, 0x04
    c.esi = 0u;  // 004A30FE xor esi, esi
loc_004A3100:
    Push(c, c.ecx);  // 004A3100 push ecx
    c.eax = c.esp;  // 004A3101 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A3103 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 004A3107 mov [eax], edi
    CallAt(c, 0x00146C40, 0x004A310E);  // 004A3109 call 0x00146C40
    c.eax = R32(c.eax + 0x8u);  // 004A310E mov eax, [eax+0x08]
    c.ecx = 0u;  // 004A3111 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004A3113 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004A3118 setl cl
    c.eax = c.ecx;  // 004A311B mov eax, ecx
    if (c.eax == 0) goto loc_004A31C2;  // 004A311F jz 0x004A31C2
    c.edx = R32(c.esp + 0x64u);  // 004A3125 mov edx, [esp+0x64]
    Push(c, c.edx);  // 004A3129 push edx
    c.eax = c.esp + 0x60u;  // 004A312A lea eax, [esp+0x60]
    Push(c, 0x7F5C18u);  // 004A312E push 0x7F5C18
    Push(c, c.eax);  // 004A3133 push eax
    CallAt(c, 0x0011A7D0, 0x004A3139);  // 004A3134 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 004A3139 add esp, 0x0C
    Push(c, c.eax);  // 004A313C push eax
    Push(c, c.ecx);  // 004A313D push ecx
    c.eax = c.esp;  // 004A313E mov eax, esp
    W32(c.esp + 0x5Cu, 0x0u);  // 004A3140 mov dword ptr [esp+0x5C], 0x00
    W32(c.esp + 0x20u, c.esp);  // 004A3148 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 004A314C mov [eax], edi
    CallAt(c, 0x00146C40, 0x004A3153);  // 004A314E call 0x00146C40
    c.ebp = c.eax;  // 004A3153 mov ebp, eax
    c.eax = R32(c.ebp + 0x8u);  // 004A3155 mov eax, [ebp+0x08]
    c.esp = c.esp + 0x4u;  // 004A3158 add esp, 0x04
    if (c.esi < c.eax) {  // 004A315D jnb 0x004A3167
        c.ecx = R32(c.ebp);  // 004A315F mov ecx, [ebp]
        c.eax = c.ecx + c.esi * 4;  // 004A3162 lea eax, [ecx+esi*4]
        goto loc_004A317C;  // 004A3165 jmp 0x004A317C
    }
    c.eax = c.esi + 0x1u;  // 004A3167 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 004A316A lea edx, [eax+0x03]
    Push(c, c.edx);  // 004A316D push edx
    Push(c, c.eax);  // 004A316E push eax
    c.ecx = c.ebp;  // 004A316F mov ecx, ebp
    CallAt(c, 0x00015A90, 0x004A3176);  // 004A3171 call 0x00015A90
    c.eax = R32(c.ebp);  // 004A3176 mov eax, [ebp]
    c.eax = c.eax + c.esi * 4;  // 004A3179 lea eax, [eax+esi*4]
loc_004A317C:
    c.ecx = R32(c.eax);  // 004A317C mov ecx, [eax]
    Push(c, c.ecx);  // 004A317E push ecx
    CallAt(c, 0x0011DB20, 0x004A3184);  // 004A317F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004A3184 add esp, 0x04
    if (c.eax == 0) {  // 004A3189 jnz 0x004A3190
        c.eax = 0x922E94u;  // 004A318B mov eax, 0x922E94
    }
    Push(c, 0xD91E5C5Bu);  // 004A3190 push 0xD91E5C5B
    c.ecx = c.eax;  // 004A3195 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x004A319C);  // 004A3197 call 0x00458DA0
    Push(c, c.eax);  // 004A319C push eax
    CallAt(c, 0x0011D820, 0x004A31A2);  // 004A319D call 0x0011D820
    c.esp = c.esp + 0x8u;  // 004A31A2 add esp, 0x08
    c.ecx = c.esp + 0x5Cu;  // 004A31A5 lea ecx, [esp+0x5C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004A31A9 mov bl, al
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 004A31AB mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004A31B8);  // 004A31B3 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_004A31C2;  // 004A31BA jnz 0x004A31C2
    c.esi = c.esi + 1u;  // 004A31BC inc esi
    goto loc_004A3100;  // 004A31BD jmp 0x004A3100
loc_004A31C2:
    Push(c, c.ecx);  // 004A31C2 push ecx
    c.eax = c.esp;  // 004A31C3 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 004A31C5 mov [esp+0x60], esp
    W32(c.eax, c.edi);  // 004A31C9 mov [eax], edi
    CallAt(c, 0x00146C40, 0x004A31D0);  // 004A31CB call 0x00146C40
    c.ebx = R32(c.esp + 0x68u);  // 004A31D0 mov ebx, [esp+0x68]
    c.ecx = R32(c.eax + 0x8u);  // 004A31D4 mov ecx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 004A31D7 add esp, 0x04
    Push(c, c.ebx);  // 004A31DA push ebx
    c.edx = c.esp + 0x18u;  // 004A31DB lea edx, [esp+0x18]
    if (c.esi == c.ecx) c.esi = R32(0x922EBCu);  // 004A31DF cmp esi, ecx; 004A31E1 cmovz esi, [0x00922EBC]
    Push(c, 0x7F5C18u);  // 004A31E8 push 0x7F5C18
    Push(c, c.edx);  // 004A31ED push edx
    CallAt(c, 0x0011A7D0, 0x004A31F3);  // 004A31EE call 0x0011A7D0
    c.ebp = c.eax;  // 004A31F3 mov ebp, eax
    Push(c, c.ebx);  // 004A31F5 push ebx
    c.eax = c.esp + 0x20u;  // 004A31F6 lea eax, [esp+0x20]
    Push(c, 0x7F5C18u);  // 004A31FA push 0x7F5C18
    Push(c, c.eax);  // 004A31FF push eax
    W32(c.esp + 0x6Cu, 0x1u);  // 004A3200 mov dword ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011A7D0, 0x004A320D);  // 004A3208 call 0x0011A7D0
    c.ebx = c.eax;  // 004A320D mov ebx, eax
    LoadSS(c, 0, R32(0x922EB8u));  // 004A320F movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebp);  // 004A3217 push ebp
    c.ecx = c.esp + 0x38u;  // 004A3218 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004A321C push ecx
    Push(c, c.edi);  // 004A321D push edi
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 004A321E mov byte ptr [esp+0x78], 0x02
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004A3223 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004A3229 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004A322F movss [esp+0x48], xmm0
    CallAt(c, R32(0x922620u), 0x004A323B);  // 004A3235 call [0x00922620]
    c.edx = R32(c.esp + 0x40u);  // 004A323B mov edx, [esp+0x40]
    LoadSS(c, 0, R32(0x922EB8u));  // 004A323F movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x44u);  // 004A3247 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 004A324B mov ecx, [esp+0x48]
    W32(c.esp + 0x58u, c.edx);  // 004A324F mov [esp+0x58], edx
    Push(c, c.ebx);  // 004A3253 push ebx
    c.edx = c.esp + 0x50u;  // 004A3254 lea edx, [esp+0x50]
    Push(c, c.edx);  // 004A3258 push edx
    Push(c, c.edi);  // 004A3259 push edi
    W32(c.esp + 0x68u, c.eax);  // 004A325A mov [esp+0x68], eax
    W32(c.esp + 0x6Cu, c.ecx);  // 004A325E mov [esp+0x6C], ecx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004A3262 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004A3268 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004A326E movss [esp+0x60], xmm0
    CallAt(c, R32(0x92261Cu), 0x004A327A);  // 004A3274 call [0x0092261C]
    c.eax = R32(c.esp + 0x58u);  // 004A327A mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x5Cu);  // 004A327E mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 004A3282 mov edx, [esp+0x60]
    c.ebx = R32(c.esp + 0x90u);  // 004A3286 mov ebx, [esp+0x90]
    W32(c.esp + 0x70u, c.eax);  // 004A328D mov [esp+0x70], eax
    Push(c, 0x1u);  // 004A3291 push 0x01
    c.eax = c.esp + 0x68u;  // 004A3293 lea eax, [esp+0x68]
    W32(c.esp + 0x78u, c.ecx);  // 004A3297 mov [esp+0x78], ecx
    Push(c, c.eax);  // 004A329B push eax
    c.ecx = c.esp + 0x78u;  // 004A329C lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 004A32A0 push ecx
    Push(c, c.ebx);  // 004A32A1 push ebx
    W32(c.esp + 0x88u, c.edx);  // 004A32A2 mov [esp+0x88], edx
    CallAt(c, R32(0x9226F8u), 0x004A32AF);  // 004A32A9 call [0x009226F8]
    c.esp = c.esp + 0x40u;  // 004A32AF add esp, 0x40
    c.ecx = c.esp + 0x10u;  // 004A32B2 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 004A32B6 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x004A32C0);  // 004A32BB call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A32C0 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 004A32C4 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004A32D1);  // 004A32CC call 0x0011D640
    c.edx = R32(c.esp + 0x64u);  // 004A32D1 mov edx, [esp+0x64]
    Push(c, c.edx);  // 004A32D5 push edx
    Push(c, c.ecx);  // 004A32D6 push ecx
    c.eax = c.esp;  // 004A32D7 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 004A32D9 mov [esp+0x6C], esp
    Push(c, c.ecx);  // 004A32DD push ecx
    W32(c.eax, c.ebx);  // 004A32DE mov [eax], ebx
    c.eax = c.esp;  // 004A32E0 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 004A32E2 mov [esp+0x70], esp
    W32(c.eax, c.edi);  // 004A32E6 mov [eax], edi
    CallAt(c, 0x0049F4C0, 0x004A32ED);  // 004A32E8 call 0x0049F4C0
    Push(c, 0x3F000000u);  // 004A32ED push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A32F7);  // 004A32F2 call 0x0011E4F0
    Push(c, c.ebx);  // 004A32F7 push ebx
    CallAt(c, R32(0x922564u), 0x004A32FE);  // 004A32F8 call [0x00922564]
    Push(c, 0x3D4CCCCDu);  // 004A32FE push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004A3308);  // 004A3303 call 0x0011E4F0
    c.eax = R32(0x922EC0u);  // 004A3308 mov eax, [0x00922EC0]
    c.esp = c.esp + 0x18u;  // 004A330D add esp, 0x18
    if (c.esi == c.eax) goto loc_004A33A3;  // 004A3312 jz 0x004A33A3
    if (c.esi == 0) goto loc_004A33A3;  // 004A331A jz 0x004A33A3
    Push(c, c.ecx);  // 004A3320 push ecx
    c.eax = c.esp;  // 004A3321 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 004A3323 mov [esp+0x68], esp
    W32(c.eax, c.edi);  // 004A3327 mov [eax], edi
    CallAt(c, 0x00146C40, 0x004A332E);  // 004A3329 call 0x00146C40
    c.ebx = c.eax;  // 004A332E mov ebx, eax
    c.eax = R32(c.ebx + 0x8u);  // 004A3330 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x4u;  // 004A3333 add esp, 0x04
    if (c.esi >= c.eax) {  // 004A3338 jb 0x004A3349
        c.ecx = c.esi + 0x4u;  // 004A333A lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004A333D push ecx
        c.edx = c.esi + 0x1u;  // 004A333E lea edx, [esi+0x01]
        Push(c, c.edx);  // 004A3341 push edx
        c.ecx = c.ebx;  // 004A3342 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004A3349);  // 004A3344 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004A3349 mov eax, [ebx]
    c.ecx = R32(c.eax + c.esi * 4);  // 004A334B mov ecx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 004A334E lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 004A3351 push ecx
    CallAt(c, R32(0x922540u), 0x004A3358);  // 004A3352 call [0x00922540]
    c.eax = c.esp;  // 004A3358 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 004A335A mov [esp+0x68], esp
    W32(c.eax, c.edi);  // 004A335E mov [eax], edi
    CallAt(c, 0x00146C40, 0x004A3365);  // 004A3360 call 0x00146C40
    c.edi = R32(c.eax + 0x8u);  // 004A3365 mov edi, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 004A3368 add esp, 0x04
    if (c.esi >= c.edi) goto loc_004A33A3;  // 004A336D jnb 0x004A33A3
    c.edx = R32(c.eax);  // 004A336F mov edx, [eax]
    c.edi = c.edx + c.edi * 4;  // 004A3371 lea edi, [edx+edi*4]
    if (c.edx == c.edi) goto loc_004A33A3;  // 004A3376 jz 0x004A33A3
loc_004A3378:
    if (c.esi != 0) {  // 004A337A jz 0x004A3397
        c.edx = c.edx + 0x4u;  // 004A337C add edx, 0x04
        c.esi = c.esi - 1u;  // 004A337F dec esi
        if (c.edx != c.edi) goto loc_004A3378;  // 004A3382 jnz 0x004A3378
        c.ecx = R32(c.esp + 0x4Cu);  // 004A3384 mov ecx, [esp+0x4C]
        W32(c.fs_base, c.ecx);  // 004A3388 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 004A338F pop edi
        c.esi = Pop(c);  // 004A3390 pop esi
        c.ebp = Pop(c);  // 004A3391 pop ebp
        c.ebx = Pop(c);  // 004A3392 pop ebx
        c.esp = c.esp + 0x48u;  // 004A3393 add esp, 0x48
        return Ret(c);  // 004A3396 ret
    }
    if (c.edx == c.edi) goto loc_004A33A3;  // 004A3399 jz 0x004A33A3
    Push(c, c.edx);  // 004A339B push edx
    c.ecx = c.eax;  // 004A339C mov ecx, eax
    CallAt(c, 0x004AFB70, 0x004A33A3);  // 004A339E call 0x004AFB70
loc_004A33A3:
    c.ecx = R32(c.esp + 0x4Cu);  // 004A33A3 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 004A33A7 pop edi
    c.esi = Pop(c);  // 004A33A8 pop esi
    c.ebp = Pop(c);  // 004A33A9 pop ebp
    W32(c.fs_base, c.ecx);  // 004A33AA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A33B1 pop ebx
    c.esp = c.esp + 0x48u;  // 004A33B2 add esp, 0x48
    return Ret(c);  // 004A33B5 ret
}

// BroLvl_oran_ConvoyToAirfield (004A6EC0): calls BroLvl_oran_SpawnConvoyVehicle ("convoy", "v_m3a1_halftrack_troop_desert", "convoy", "v_m3a1_halftrack_troop_desert"), BroLvl_oran_FindAndCall47CDE0 ("convoy_move_to_airfield_end_", "convoy"), BroLvl_oran_AttachHalftrackCrew, Scr_Wait, the script interface's GScr_DisconnectPaths, BroLvl_oran_Slot_E2A39A33_DynArray_Resize ("tag_passenger2"), BroLvl_oran_Slot_E2A39A33_DynArray_Resize ("tag_passenger3"), BroLvl_oran_AttachHalftrackCrew; in an SEH frame, its script strings released
void BroLvl_oran_ConvoyToAirfield(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004A6EC0 push 0xFFFFFFFF
    Push(c, 0x342877u);  // 004A6EC2 push 0x342877
    c.eax = R32(c.fs_base);  // 004A6EC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A6ECD push eax
    W32(c.fs_base, c.esp);  // 004A6ECE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 004A6ED5 sub esp, 0x44
    Push(c, c.ebp);  // 004A6ED8 push ebp
    Push(c, c.esi);  // 004A6ED9 push esi
    Push(c, c.edi);  // 004A6EDA push edi
    W32(c.esp + 0xCu, 0x0u);  // 004A6EDB mov dword ptr [esp+0x0C], 0x00
    c.edi = 0x1u;  // 004A6EE3 mov edi, 0x01
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004A6EE8 or ebp, 0xFFFFFFFF
    goto loc_004A6EF0;  // 004A6EEB jmp 0x004A6EF0
loc_004A6EF0:
    ua = c.edi; ub = 0x1u;
    c.xmm[0] = X86Xmm{};  // 004A6EF3 xorps xmm0, xmm0
    Push(c, c.ecx);  // 004A6EF6 push ecx
    c.eax = c.esp;  // 004A6EF7 mov eax, esp
    if (ua == ub) {  // 004A6EF9 jnz 0x004A6F96
        W32(c.esp + 0x14u, c.esp);  // 004A6EFF mov [esp+0x14], esp
        c.esp = c.esp - 0xCu;  // 004A6F03 sub esp, 0x0C
        W8(c.eax, uint8_t(0x0u));  // 004A6F06 mov byte ptr [eax], 0x00
        c.eax = c.esp;  // 004A6F09 mov eax, esp
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004A6F0B movss [esp+0x30], xmm0
        c.ecx = R32(c.esp + 0x30u);  // 004A6F11 mov ecx, [esp+0x30]
        W32(c.eax, c.ecx);  // 004A6F15 mov [eax], ecx
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004A6F17 movss [esp+0x34], xmm0
        c.edx = R32(c.esp + 0x34u);  // 004A6F1D mov edx, [esp+0x34]
        W32(c.eax + 0x4u, c.edx);  // 004A6F21 mov [eax+0x04], edx
        c.esp = c.esp - 0xCu;  // 004A6F24 sub esp, 0x0C
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004A6F27 movss [esp+0x44], xmm0
        c.ecx = R32(c.esp + 0x44u);  // 004A6F2D mov ecx, [esp+0x44]
        W32(c.eax + 0x8u, c.ecx);  // 004A6F31 mov [eax+0x08], ecx
        c.edx = c.esp;  // 004A6F34 mov edx, esp
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004A6F36 movss [esp+0x48], xmm0
        c.eax = R32(c.esp + 0x48u);  // 004A6F3C mov eax, [esp+0x48]
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004A6F40 movss [esp+0x4C], xmm0
        c.ecx = R32(c.esp + 0x4Cu);  // 004A6F46 mov ecx, [esp+0x4C]
        Push(c, c.ecx);  // 004A6F4A push ecx
        W32(c.edx, c.eax);  // 004A6F4B mov [edx], eax
        W32(c.edx + 0x4u, c.ecx);  // 004A6F4D mov [edx+0x04], ecx
        c.ecx = c.esp;  // 004A6F50 mov ecx, esp
        W32(c.esp + 0x30u, c.esp);  // 004A6F52 mov [esp+0x30], esp
        Push(c, c.edi);  // 004A6F56 push edi
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004A6F57 movss [esp+0x58], xmm0
        c.eax = R32(c.esp + 0x58u);  // 004A6F5D mov eax, [esp+0x58]
        Push(c, 0x7FAA1Cu);  // 004A6F61 push 0x7FAA1C
        Push(c, c.ecx);  // 004A6F66 push ecx
        W32(c.edx + 0x8u, c.eax);  // 004A6F67 mov [edx+0x08], eax
        CallAt(c, 0x0011A7D0, 0x004A6F6F);  // 004A6F6A call 0x0011A7D0
        c.esp = c.esp + 0x8u;  // 004A6F6F add esp, 0x08
        c.ecx = c.esp;  // 004A6F72 mov ecx, esp
        W32(c.esp + 0x38u, c.esp);  // 004A6F74 mov [esp+0x38], esp
        Push(c, 0x7FA2C4u);  // 004A6F78 push 0x7FA2C4
        W32(c.esp + 0x80u, 0x0u);  // 004A6F7D mov dword ptr [esp+0x80], 0x00
        CallAt(c, 0x0011EB50, 0x004A6F8D);  // 004A6F88 call 0x0011EB50
        c.edx = c.esp + 0x3Cu;  // 004A6F8D lea edx, [esp+0x3C]
        goto loc_004A7028;  // 004A6F91 jmp 0x004A7028
    }
    W32(c.esp + 0x18u, c.esp);  // 004A6F96 mov [esp+0x18], esp
    c.esp = c.esp - 0xCu;  // 004A6F9A sub esp, 0x0C
    W8(c.eax, uint8_t(0x1u));  // 004A6F9D mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004A6FA0 mov eax, esp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004A6FA2 movss [esp+0x48], xmm0
    c.ecx = R32(c.esp + 0x48u);  // 004A6FA8 mov ecx, [esp+0x48]
    W32(c.eax, c.ecx);  // 004A6FAC mov [eax], ecx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004A6FAE movss [esp+0x4C], xmm0
    c.edx = R32(c.esp + 0x4Cu);  // 004A6FB4 mov edx, [esp+0x4C]
    W32(c.eax + 0x4u, c.edx);  // 004A6FB8 mov [eax+0x04], edx
    c.esp = c.esp - 0xCu;  // 004A6FBB sub esp, 0x0C
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004A6FBE movss [esp+0x5C], xmm0
    c.ecx = R32(c.esp + 0x5Cu);  // 004A6FC4 mov ecx, [esp+0x5C]
    W32(c.eax + 0x8u, c.ecx);  // 004A6FC8 mov [eax+0x08], ecx
    c.edx = c.esp;  // 004A6FCB mov edx, esp
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004A6FCD movss [esp+0x60], xmm0
    c.eax = R32(c.esp + 0x60u);  // 004A6FD3 mov eax, [esp+0x60]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004A6FD7 movss [esp+0x64], xmm0
    c.ecx = R32(c.esp + 0x64u);  // 004A6FDD mov ecx, [esp+0x64]
    Push(c, c.ecx);  // 004A6FE1 push ecx
    W32(c.edx, c.eax);  // 004A6FE2 mov [edx], eax
    W32(c.edx + 0x4u, c.ecx);  // 004A6FE4 mov [edx+0x04], ecx
    c.ecx = c.esp;  // 004A6FE7 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004A6FE9 mov [esp+0x34], esp
    Push(c, c.edi);  // 004A6FED push edi
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004A6FEE movss [esp+0x70], xmm0
    c.eax = R32(c.esp + 0x70u);  // 004A6FF4 mov eax, [esp+0x70]
    Push(c, 0x7FAA1Cu);  // 004A6FF8 push 0x7FAA1C
    Push(c, c.ecx);  // 004A6FFD push ecx
    W32(c.edx + 0x8u, c.eax);  // 004A6FFE mov [edx+0x08], eax
    CallAt(c, 0x0011A7D0, 0x004A7006);  // 004A7001 call 0x0011A7D0
    c.esp = c.esp + 0x8u;  // 004A7006 add esp, 0x08
    c.ecx = c.esp;  // 004A7009 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004A700B mov [esp+0x34], esp
    Push(c, 0x7FA2C4u);  // 004A700F push 0x7FA2C4
    W32(c.esp + 0x80u, 0x1u);  // 004A7014 mov dword ptr [esp+0x80], 0x01
    CallAt(c, 0x0011EB50, 0x004A7024);  // 004A701F call 0x0011EB50
    c.edx = c.esp + 0x40u;  // 004A7024 lea edx, [esp+0x40]
loc_004A7028:
    Push(c, c.edx);  // 004A7028 push edx
    W32(c.esp + 0x80u, c.ebp);  // 004A7029 mov [esp+0x80], ebp
    CallAt(c, 0x00489910, 0x004A7035);  // 004A7030 call 0x00489910
    c.esi = R32(c.eax);  // 004A7035 mov esi, [eax]
    c.esp = c.esp + 0x28u;  // 004A7037 add esp, 0x28
    Push(c, c.ecx);  // 004A703A push ecx
    c.eax = c.esp;  // 004A703B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A703D mov [esp+0x18], esp
    Push(c, c.edi);  // 004A7041 push edi
    Push(c, 0x7FC620u);  // 004A7042 push 0x7FC620
    Push(c, c.eax);  // 004A7047 push eax
    CallAt(c, 0x0011A7D0, 0x004A704D);  // 004A7048 call 0x0011A7D0
    c.esp = c.esp + 0x8u;  // 004A704D add esp, 0x08
    c.ecx = c.esp;  // 004A7050 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004A7052 mov [esp+0x18], esp
    Push(c, c.edi);  // 004A7056 push edi
    Push(c, 0x7FAA1Cu);  // 004A7057 push 0x7FAA1C
    Push(c, c.ecx);  // 004A705C push ecx
    W32(c.esp + 0x6Cu, 0x2u);  // 004A705D mov dword ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011A7D0, 0x004A706A);  // 004A7065 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 004A706A add esp, 0x0C
    W32(c.esp + 0x60u, c.ebp);  // 004A706D mov [esp+0x60], ebp
    CallAt(c, 0x00481F50, 0x004A7076);  // 004A7071 call 0x00481F50
    c.esp = c.esp + 0x8u;  // 004A7076 add esp, 0x08
    ua = c.edi; ub = 0x1u;
    Push(c, c.ecx);  // 004A707C push ecx
    c.eax = c.esp;  // 004A707D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A707F mov [esp+0x18], esp
    Push(c, c.ecx);  // 004A7083 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004A7084 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004A7087 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A7089 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004A708D push ecx
    if (ua != ub) goto loc_004A713C;  // 004A708E jnz 0x004A713C
    W32(c.eax, 0x0u);  // 004A7094 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 004A709A mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 004A709C mov byte ptr [eax], 0x00
loc_004A709F:
    W32(c.esp + 0x20u, c.esp);  // 004A709F mov [esp+0x20], esp
    Push(c, c.ecx);  // 004A70A3 push ecx
    c.eax = c.esp;  // 004A70A4 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004A70A6 mov [esp+0x24], esp
    Push(c, c.ecx);  // 004A70AA push ecx
    W8(c.eax, uint8_t(0x1u));  // 004A70AB mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004A70AE mov eax, esp
    W32(c.eax, c.esi);  // 004A70B0 mov [eax], esi
    W32(c.esp + 0x28u, c.esp);  // 004A70B2 mov [esp+0x28], esp
    CallAt(c, 0x004A6060, 0x004A70BB);  // 004A70B6 call 0x004A6060
loc_004A70BB:
    c.esp = c.esp + 0x14u;  // 004A70BB add esp, 0x14
    Push(c, 0x3F000000u);  // 004A70BE push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A70C8);  // 004A70C3 call 0x0011E4F0
    Push(c, c.esi);  // 004A70C8 push esi
    CallAt(c, R32(0x922570u), 0x004A70CF);  // 004A70C9 call [0x00922570]
    c.esp = c.esp + 0x8u;  // 004A70CF add esp, 0x08
    c.edi = c.edi + 1u;  // 004A70D2 inc edi
    c.eax = 0u;  // 004A70D3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x4u)) ? 1u : 0u);  // 004A70D8 setl al
    if (c.eax != 0) goto loc_004A6EF0;  // 004A70DD jnz 0x004A6EF0
    Push(c, c.ecx);  // 004A70E3 push ecx
    c.ecx = c.esp;  // 004A70E4 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A70E6 mov [esp+0x1C], esp
    Push(c, 0x7F5C08u);  // 004A70EA push 0x7F5C08
    CallAt(c, 0x0011EB50, 0x004A70F4);  // 004A70EF call 0x0011EB50
    c.esi = R32(c.esp + 0x10u);  // 004A70F4 mov esi, [esp+0x10]
    Push(c, c.ecx);  // 004A70F8 push ecx
    c.eax = c.esp;  // 004A70F9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A70FB mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004A70FF mov [eax], esi
    CallAt(c, 0x0047B180, 0x004A7106);  // 004A7101 call 0x0047B180
    c.esp = c.esp + 0x4u;  // 004A7106 add esp, 0x04
    c.ecx = c.esp;  // 004A7109 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A710B mov [esp+0x1C], esp
    Push(c, 0x7FC094u);  // 004A710F push 0x7FC094
    CallAt(c, 0x0011EB50, 0x004A7119);  // 004A7114 call 0x0011EB50
    Push(c, c.ecx);  // 004A7119 push ecx
    c.eax = c.esp;  // 004A711A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A711C mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004A7120 mov [eax], esi
    CallAt(c, 0x0047B180, 0x004A7127);  // 004A7122 call 0x0047B180
    c.ecx = R32(c.esp + 0x58u);  // 004A7127 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 004A712B add esp, 0x08
    c.edi = Pop(c);  // 004A712E pop edi
    c.esi = Pop(c);  // 004A712F pop esi
    W32(c.fs_base, c.ecx);  // 004A7130 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 004A7137 pop ebp
    c.esp = c.esp + 0x50u;  // 004A7138 add esp, 0x50
    return Ret(c);  // 004A713B ret
loc_004A713C:
    ua = c.edi; ub = 0x2u;
    W32(c.eax, 0x5u);  // 004A713F mov dword ptr [eax], 0x05
    c.eax = c.esp;  // 004A7145 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004A7147 mov byte ptr [eax], 0x01
    if (ua != ub) goto loc_004A709F;  // 004A714A jnz 0x004A709F
    W32(c.esp + 0x20u, c.esp);  // 004A7150 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004A7154 push ecx
    c.eax = c.esp;  // 004A7155 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004A7157 mov [esp+0x24], esp
    Push(c, c.ecx);  // 004A715B push ecx
    W8(c.eax, uint8_t(0x1u));  // 004A715C mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004A715F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004A7161 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004A7165 mov [eax], esi
    CallAt(c, 0x004A6060, 0x004A716C);  // 004A7167 call 0x004A6060
    W32(c.esp + 0x20u, c.esi);  // 004A716C mov [esp+0x20], esi
    goto loc_004A70BB;  // 004A7170 jmp 0x004A70BB
}

// BroLvl_oran_SpawnConvoyVehicle_FindAndCall47CDE0_convoy (004A6EED): calls BroLvl_oran_SpawnConvoyVehicle ("convoy", "v_m3a1_halftrack_troop_desert", "convoy", "v_m3a1_halftrack_troop_desert"), BroLvl_oran_FindAndCall47CDE0 ("convoy_move_to_airfield_end_", "convoy"), BroLvl_oran_AttachHalftrackCrew, Scr_Wait, the script interface's GScr_DisconnectPaths, BroLvl_oran_Slot_E2A39A33_DynArray_Resize ("tag_passenger2"), BroLvl_oran_Slot_E2A39A33_DynArray_Resize ("tag_passenger3"), BroLvl_oran_AttachHalftrackCrew; in an SEH frame, its script strings released
void BroLvl_oran_SpawnConvoyVehicle_FindAndCall47CDE0_convoy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 004A6EED lea ecx, [ecx]
loc_004A6EF0:
    ua = c.edi; ub = 0x1u;
    c.xmm[0] = X86Xmm{};  // 004A6EF3 xorps xmm0, xmm0
    Push(c, c.ecx);  // 004A6EF6 push ecx
    c.eax = c.esp;  // 004A6EF7 mov eax, esp
    if (ua == ub) {  // 004A6EF9 jnz 0x004A6F96
        W32(c.esp + 0x14u, c.esp);  // 004A6EFF mov [esp+0x14], esp
        c.esp = c.esp - 0xCu;  // 004A6F03 sub esp, 0x0C
        W8(c.eax, uint8_t(0x0u));  // 004A6F06 mov byte ptr [eax], 0x00
        c.eax = c.esp;  // 004A6F09 mov eax, esp
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004A6F0B movss [esp+0x30], xmm0
        c.ecx = R32(c.esp + 0x30u);  // 004A6F11 mov ecx, [esp+0x30]
        W32(c.eax, c.ecx);  // 004A6F15 mov [eax], ecx
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004A6F17 movss [esp+0x34], xmm0
        c.edx = R32(c.esp + 0x34u);  // 004A6F1D mov edx, [esp+0x34]
        W32(c.eax + 0x4u, c.edx);  // 004A6F21 mov [eax+0x04], edx
        c.esp = c.esp - 0xCu;  // 004A6F24 sub esp, 0x0C
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004A6F27 movss [esp+0x44], xmm0
        c.ecx = R32(c.esp + 0x44u);  // 004A6F2D mov ecx, [esp+0x44]
        W32(c.eax + 0x8u, c.ecx);  // 004A6F31 mov [eax+0x08], ecx
        c.edx = c.esp;  // 004A6F34 mov edx, esp
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004A6F36 movss [esp+0x48], xmm0
        c.eax = R32(c.esp + 0x48u);  // 004A6F3C mov eax, [esp+0x48]
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004A6F40 movss [esp+0x4C], xmm0
        c.ecx = R32(c.esp + 0x4Cu);  // 004A6F46 mov ecx, [esp+0x4C]
        Push(c, c.ecx);  // 004A6F4A push ecx
        W32(c.edx, c.eax);  // 004A6F4B mov [edx], eax
        W32(c.edx + 0x4u, c.ecx);  // 004A6F4D mov [edx+0x04], ecx
        c.ecx = c.esp;  // 004A6F50 mov ecx, esp
        W32(c.esp + 0x30u, c.esp);  // 004A6F52 mov [esp+0x30], esp
        Push(c, c.edi);  // 004A6F56 push edi
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004A6F57 movss [esp+0x58], xmm0
        c.eax = R32(c.esp + 0x58u);  // 004A6F5D mov eax, [esp+0x58]
        Push(c, 0x7FAA1Cu);  // 004A6F61 push 0x7FAA1C
        Push(c, c.ecx);  // 004A6F66 push ecx
        W32(c.edx + 0x8u, c.eax);  // 004A6F67 mov [edx+0x08], eax
        CallAt(c, 0x0011A7D0, 0x004A6F6F);  // 004A6F6A call 0x0011A7D0
        c.esp = c.esp + 0x8u;  // 004A6F6F add esp, 0x08
        c.ecx = c.esp;  // 004A6F72 mov ecx, esp
        W32(c.esp + 0x38u, c.esp);  // 004A6F74 mov [esp+0x38], esp
        Push(c, 0x7FA2C4u);  // 004A6F78 push 0x7FA2C4
        W32(c.esp + 0x80u, 0x0u);  // 004A6F7D mov dword ptr [esp+0x80], 0x00
        CallAt(c, 0x0011EB50, 0x004A6F8D);  // 004A6F88 call 0x0011EB50
        c.edx = c.esp + 0x3Cu;  // 004A6F8D lea edx, [esp+0x3C]
        goto loc_004A7028;  // 004A6F91 jmp 0x004A7028
    }
    W32(c.esp + 0x18u, c.esp);  // 004A6F96 mov [esp+0x18], esp
    c.esp = c.esp - 0xCu;  // 004A6F9A sub esp, 0x0C
    W8(c.eax, uint8_t(0x1u));  // 004A6F9D mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004A6FA0 mov eax, esp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004A6FA2 movss [esp+0x48], xmm0
    c.ecx = R32(c.esp + 0x48u);  // 004A6FA8 mov ecx, [esp+0x48]
    W32(c.eax, c.ecx);  // 004A6FAC mov [eax], ecx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004A6FAE movss [esp+0x4C], xmm0
    c.edx = R32(c.esp + 0x4Cu);  // 004A6FB4 mov edx, [esp+0x4C]
    W32(c.eax + 0x4u, c.edx);  // 004A6FB8 mov [eax+0x04], edx
    c.esp = c.esp - 0xCu;  // 004A6FBB sub esp, 0x0C
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004A6FBE movss [esp+0x5C], xmm0
    c.ecx = R32(c.esp + 0x5Cu);  // 004A6FC4 mov ecx, [esp+0x5C]
    W32(c.eax + 0x8u, c.ecx);  // 004A6FC8 mov [eax+0x08], ecx
    c.edx = c.esp;  // 004A6FCB mov edx, esp
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004A6FCD movss [esp+0x60], xmm0
    c.eax = R32(c.esp + 0x60u);  // 004A6FD3 mov eax, [esp+0x60]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004A6FD7 movss [esp+0x64], xmm0
    c.ecx = R32(c.esp + 0x64u);  // 004A6FDD mov ecx, [esp+0x64]
    Push(c, c.ecx);  // 004A6FE1 push ecx
    W32(c.edx, c.eax);  // 004A6FE2 mov [edx], eax
    W32(c.edx + 0x4u, c.ecx);  // 004A6FE4 mov [edx+0x04], ecx
    c.ecx = c.esp;  // 004A6FE7 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004A6FE9 mov [esp+0x34], esp
    Push(c, c.edi);  // 004A6FED push edi
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004A6FEE movss [esp+0x70], xmm0
    c.eax = R32(c.esp + 0x70u);  // 004A6FF4 mov eax, [esp+0x70]
    Push(c, 0x7FAA1Cu);  // 004A6FF8 push 0x7FAA1C
    Push(c, c.ecx);  // 004A6FFD push ecx
    W32(c.edx + 0x8u, c.eax);  // 004A6FFE mov [edx+0x08], eax
    CallAt(c, 0x0011A7D0, 0x004A7006);  // 004A7001 call 0x0011A7D0
    c.esp = c.esp + 0x8u;  // 004A7006 add esp, 0x08
    c.ecx = c.esp;  // 004A7009 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004A700B mov [esp+0x34], esp
    Push(c, 0x7FA2C4u);  // 004A700F push 0x7FA2C4
    W32(c.esp + 0x80u, 0x1u);  // 004A7014 mov dword ptr [esp+0x80], 0x01
    CallAt(c, 0x0011EB50, 0x004A7024);  // 004A701F call 0x0011EB50
    c.edx = c.esp + 0x40u;  // 004A7024 lea edx, [esp+0x40]
loc_004A7028:
    Push(c, c.edx);  // 004A7028 push edx
    W32(c.esp + 0x80u, c.ebp);  // 004A7029 mov [esp+0x80], ebp
    CallAt(c, 0x00489910, 0x004A7035);  // 004A7030 call 0x00489910
    c.esi = R32(c.eax);  // 004A7035 mov esi, [eax]
    c.esp = c.esp + 0x28u;  // 004A7037 add esp, 0x28
    Push(c, c.ecx);  // 004A703A push ecx
    c.eax = c.esp;  // 004A703B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A703D mov [esp+0x18], esp
    Push(c, c.edi);  // 004A7041 push edi
    Push(c, 0x7FC620u);  // 004A7042 push 0x7FC620
    Push(c, c.eax);  // 004A7047 push eax
    CallAt(c, 0x0011A7D0, 0x004A704D);  // 004A7048 call 0x0011A7D0
    c.esp = c.esp + 0x8u;  // 004A704D add esp, 0x08
    c.ecx = c.esp;  // 004A7050 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004A7052 mov [esp+0x18], esp
    Push(c, c.edi);  // 004A7056 push edi
    Push(c, 0x7FAA1Cu);  // 004A7057 push 0x7FAA1C
    Push(c, c.ecx);  // 004A705C push ecx
    W32(c.esp + 0x6Cu, 0x2u);  // 004A705D mov dword ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011A7D0, 0x004A706A);  // 004A7065 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 004A706A add esp, 0x0C
    W32(c.esp + 0x60u, c.ebp);  // 004A706D mov [esp+0x60], ebp
    CallAt(c, 0x00481F50, 0x004A7076);  // 004A7071 call 0x00481F50
    c.esp = c.esp + 0x8u;  // 004A7076 add esp, 0x08
    ua = c.edi; ub = 0x1u;
    Push(c, c.ecx);  // 004A707C push ecx
    c.eax = c.esp;  // 004A707D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A707F mov [esp+0x18], esp
    Push(c, c.ecx);  // 004A7083 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004A7084 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004A7087 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A7089 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004A708D push ecx
    if (ua != ub) goto loc_004A713C;  // 004A708E jnz 0x004A713C
    W32(c.eax, 0x0u);  // 004A7094 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 004A709A mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 004A709C mov byte ptr [eax], 0x00
loc_004A709F:
    W32(c.esp + 0x20u, c.esp);  // 004A709F mov [esp+0x20], esp
    Push(c, c.ecx);  // 004A70A3 push ecx
    c.eax = c.esp;  // 004A70A4 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004A70A6 mov [esp+0x24], esp
    Push(c, c.ecx);  // 004A70AA push ecx
    W8(c.eax, uint8_t(0x1u));  // 004A70AB mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004A70AE mov eax, esp
    W32(c.eax, c.esi);  // 004A70B0 mov [eax], esi
    W32(c.esp + 0x28u, c.esp);  // 004A70B2 mov [esp+0x28], esp
    CallAt(c, 0x004A6060, 0x004A70BB);  // 004A70B6 call 0x004A6060
loc_004A70BB:
    c.esp = c.esp + 0x14u;  // 004A70BB add esp, 0x14
    Push(c, 0x3F000000u);  // 004A70BE push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A70C8);  // 004A70C3 call 0x0011E4F0
    Push(c, c.esi);  // 004A70C8 push esi
    CallAt(c, R32(0x922570u), 0x004A70CF);  // 004A70C9 call [0x00922570]
    c.esp = c.esp + 0x8u;  // 004A70CF add esp, 0x08
    c.edi = c.edi + 1u;  // 004A70D2 inc edi
    c.eax = 0u;  // 004A70D3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x4u)) ? 1u : 0u);  // 004A70D8 setl al
    if (c.eax != 0) goto loc_004A6EF0;  // 004A70DD jnz 0x004A6EF0
    Push(c, c.ecx);  // 004A70E3 push ecx
    c.ecx = c.esp;  // 004A70E4 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A70E6 mov [esp+0x1C], esp
    Push(c, 0x7F5C08u);  // 004A70EA push 0x7F5C08
    CallAt(c, 0x0011EB50, 0x004A70F4);  // 004A70EF call 0x0011EB50
    c.esi = R32(c.esp + 0x10u);  // 004A70F4 mov esi, [esp+0x10]
    Push(c, c.ecx);  // 004A70F8 push ecx
    c.eax = c.esp;  // 004A70F9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A70FB mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004A70FF mov [eax], esi
    CallAt(c, 0x0047B180, 0x004A7106);  // 004A7101 call 0x0047B180
    c.esp = c.esp + 0x4u;  // 004A7106 add esp, 0x04
    c.ecx = c.esp;  // 004A7109 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A710B mov [esp+0x1C], esp
    Push(c, 0x7FC094u);  // 004A710F push 0x7FC094
    CallAt(c, 0x0011EB50, 0x004A7119);  // 004A7114 call 0x0011EB50
    Push(c, c.ecx);  // 004A7119 push ecx
    c.eax = c.esp;  // 004A711A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A711C mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004A7120 mov [eax], esi
    CallAt(c, 0x0047B180, 0x004A7127);  // 004A7122 call 0x0047B180
    c.ecx = R32(c.esp + 0x58u);  // 004A7127 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 004A712B add esp, 0x08
    c.edi = Pop(c);  // 004A712E pop edi
    c.esi = Pop(c);  // 004A712F pop esi
    W32(c.fs_base, c.ecx);  // 004A7130 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 004A7137 pop ebp
    c.esp = c.esp + 0x50u;  // 004A7138 add esp, 0x50
    return Ret(c);  // 004A713B ret
loc_004A713C:
    ua = c.edi; ub = 0x2u;
    W32(c.eax, 0x5u);  // 004A713F mov dword ptr [eax], 0x05
    c.eax = c.esp;  // 004A7145 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004A7147 mov byte ptr [eax], 0x01
    if (ua != ub) goto loc_004A709F;  // 004A714A jnz 0x004A709F
    W32(c.esp + 0x20u, c.esp);  // 004A7150 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004A7154 push ecx
    c.eax = c.esp;  // 004A7155 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004A7157 mov [esp+0x24], esp
    Push(c, c.ecx);  // 004A715B push ecx
    W8(c.eax, uint8_t(0x1u));  // 004A715C mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004A715F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004A7161 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004A7165 mov [eax], esi
    CallAt(c, 0x004A6060, 0x004A716C);  // 004A7167 call 0x004A6060
    W32(c.esp + 0x20u, c.esi);  // 004A716C mov [esp+0x20], esi
    goto loc_004A70BB;  // 004A7170 jmp 0x004A70BB
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0046DB50) { decomp::BroLvl_oran_EndOn_GetEntArray_event4_hanger4_door_open(ctx); }
DECOMP_FUNC(004717C0) { decomp::BroLvl_oran_Mg2Destroyed(ctx); }
DECOMP_FUNC(004742A0) { decomp::BroLvl_oran_TerminateThread_GetCurrentThreadHandle_targetname(ctx); }
DECOMP_FUNC(004775B0) { decomp::BroLvl_oran_RandomBoneHits(ctx); }
DECOMP_FUNC(0047A250) { decomp::BroLvl_oran_FlakvierlingGuys_2(ctx); }
DECOMP_FUNC(0047A610) { decomp::BroLvl_oran_HalftrackDeath(ctx); }
DECOMP_FUNC(0047B350) { decomp::BroLvl_oran_StukaHit(ctx); }
DECOMP_FUNC(004812D0) { decomp::BroLvl_oran_Event4MgKillzone(ctx); }
DECOMP_FUNC(0049AFB0) { decomp::BroLvl_oran_Event3HawkinsBrief(ctx); }
DECOMP_FUNC(0049C390) { decomp::BroLvl_oran_EndOn_GetFloat_130c_trigger_looking_at_bloomfiel(ctx); }
DECOMP_FUNC(0049D730) { decomp::BroLvl_oran_NotifyFFFFFFFF(ctx); }
DECOMP_FUNC(004A30D0) { decomp::BroLvl_oran_SetEntFlag400_Slot_E2A39A33_tag_passenger(ctx); }
DECOMP_FUNC(004A6EC0) { decomp::BroLvl_oran_ConvoyToAirfield(ctx); }
DECOMP_FUNC(004A6EED) { decomp::BroLvl_oran_SpawnConvoyVehicle_FindAndCall47CDE0_convoy(ctx); }
