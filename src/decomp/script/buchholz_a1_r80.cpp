// script / BUCHHOLZ mission section, agent 1 round 80: buchholz level script functions (one per code shape; the functions of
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
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_buchholz_WaitTill_767F30 (00767F30): the texts ev2_chain0, chkpnt_event2; calls Scr_WaitTill, BroLvl_buchholz_SetEntFlag4000000, ScriptString_FromText, BroLvl_buchholz_SetSightFlagsLoop, BroLvl_buchholz_SentientsInArray, BroLvl_buchholz_StartThread_ent_f_b_PROLOGUE_Wait, Scr_WaitTillTimeout, ScriptString_Release; the script interface's 0x9221EC, 0x922A34, 0x922928, 0x92216C, 0x922820, 0x922824, 0x922828, 0x922E0C, 0x922D14, 0x922320; an SEH frame
void BroLvl_buchholz_WaitTill_767F30(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00767F30 push 0xFFFFFFFF
    Push(c, 0x368010u);  // 00767F32 push 0x368010
    c.eax = R32(c.fs_base);  // 00767F37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00767F3D push eax
    W32(c.fs_base, c.esp);  // 00767F3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00767F45 push ecx
    c.eax = R32(0x922078u);  // 00767F46 mov eax, [0x00922078]
    ua = c.eax;
    Push(c, c.esi);  // 00767F4D push esi
    if (ua != 0) {  // 00767F4E jz 0x00767F55
        c.ecx = c.eax + 0x4u;  // 00767F50 lea ecx, [eax+0x04]
        goto loc_00767F57;  // 00767F53 jmp 0x00767F57
    }
    c.ecx = 0u;  // 00767F55 xor ecx, ecx
loc_00767F57:
    c.eax = 0x5B1AF321u;  // 00767F57 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 00767F5C push eax
    Push(c, c.ecx);  // 00767F5D push ecx
    c.ecx = R32(c.ecx);  // 00767F5E mov ecx, [ecx]
    c.eax = c.esp;  // 00767F60 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00767F62 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00767F66 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00767F6D);  // 00767F68 call 0x0011E570
    CallAt(c, 0x00761D60, 0x00767F72);  // 00767F6D call 0x00761D60
    c.edx = R32(c.esp + 0x28u);  // 00767F72 mov edx, [esp+0x28]
    Push(c, c.edx);  // 00767F76 push edx
    CallAt(c, R32(0x9221ECu), 0x00767F7D);  // 00767F77 call [0x009221EC]
    c.eax = R32(c.esp + 0x30u);  // 00767F7D mov eax, [esp+0x30]
    Push(c, c.eax);  // 00767F81 push eax
    CallAt(c, R32(0x9221ECu), 0x00767F88);  // 00767F82 call [0x009221EC]
    c.ecx = R32(c.esp + 0x2Cu);  // 00767F88 mov ecx, [esp+0x2C]
    Push(c, 0x0u);  // 00767F8C push 0x00
    Push(c, 0xF95C2FCFu);  // 00767F8E push 0xF95C2FCF
    Push(c, c.ecx);  // 00767F93 push ecx
    CallAt(c, R32(0x922A34u), 0x00767F9A);  // 00767F94 call [0x00922A34]
    c.eax = R32(0x922078u);  // 00767F9A mov eax, [0x00922078]
    c.esp = c.esp + 0x1Cu;  // 00767F9F add esp, 0x1C
    if (c.eax != 0) {  // 00767FA4 jz 0x00767FAB
        c.ecx = c.eax + 0x4u;  // 00767FA6 lea ecx, [eax+0x04]
        goto loc_00767FAD;  // 00767FA9 jmp 0x00767FAD
    }
    c.ecx = 0u;  // 00767FAB xor ecx, ecx
loc_00767FAD:
    c.edx = R32(c.ecx);  // 00767FAD mov edx, [ecx]
    c.eax = 0xF95C2FCFu;  // 00767FAF mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 00767FB4 push eax
    Push(c, c.ecx);  // 00767FB5 push ecx
    c.eax = c.esp;  // 00767FB6 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00767FB8 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 00767FBC mov [eax], edx
    CallAt(c, 0x0011E570, 0x00767FC3);  // 00767FBE call 0x0011E570
    CallAt(c, 0x00761DD0, 0x00767FC8);  // 00767FC3 call 0x00761DD0
    c.esp = c.esp + 0x4u;  // 00767FC8 add esp, 0x04
    c.ecx = c.esp;  // 00767FCB mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00767FCD mov [esp+0x28], esp
    Push(c, 0x820920u);  // 00767FD1 push 0x820920
    CallAt(c, 0x0011EB50, 0x00767FDB);  // 00767FD6 call 0x0011EB50
    CallAt(c, 0x007669E0, 0x00767FE0);  // 00767FDB call 0x007669E0
    c.ecx = R32(0x92208Cu);  // 00767FE0 mov ecx, [0x0092208C]
    c.eax = c.esp;  // 00767FE6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00767FE8 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00767FEC mov [eax], ecx
    CallAt(c, 0x00767300, 0x00767FF3);  // 00767FEE call 0x00767300
    c.eax = R32(0x922078u);  // 00767FF3 mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 00767FF8 add esp, 0x04
    if (c.eax != 0) {  // 00767FFD jz 0x00768004
        c.ecx = c.eax + 0x4u;  // 00767FFF lea ecx, [eax+0x04]
        goto loc_00768006;  // 00768002 jmp 0x00768006
    }
    c.ecx = 0u;  // 00768004 xor ecx, ecx
loc_00768006:
    LoadSS(c, 0, R32(0x83EB24u));  // 00768006 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 0076800E push ecx
    c.eax = c.esp;  // 0076800F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00768011 mov [esp+0x28], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00768015 movss [eax], xmm0
    c.edx = R32(c.ecx);  // 00768019 mov edx, [ecx]
    Push(c, c.ecx);  // 0076801B push ecx
    c.eax = c.esp;  // 0076801C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0076801E mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 00768022 mov [eax], edx
    CallAt(c, 0x00765620, 0x00768029);  // 00768024 call 0x00765620
    c.eax = R32(0x922078u);  // 00768029 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0076802E add esp, 0x08
    if (c.eax != 0) {  // 00768033 jz 0x0076803A
        c.eax = c.eax + 0x4u;  // 00768035 add eax, 0x04
        goto loc_0076803C;  // 00768038 jmp 0x0076803C
    }
    c.eax = 0u;  // 0076803A xor eax, eax
loc_0076803C:
    c.esi = R32(c.eax);  // 0076803C mov esi, [eax]
    Push(c, 0xCu);  // 0076803E push 0x0C
    CallAt(c, R32(0x922928u), 0x00768046);  // 00768040 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00768046 add esp, 0x04
    if (c.eax != 0) {  // 0076804B jz 0x0076805F
        W32(c.eax, 0x7F5BA0u);  // 0076804D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x760540u);  // 00768053 mov dword ptr [eax+0x04], 0x760540
        W32(c.eax + 0x8u, c.esi);  // 0076805A mov [eax+0x08], esi
        goto loc_00768061;  // 0076805D jmp 0x00768061
    }
    c.eax = 0u;  // 0076805F xor eax, eax
loc_00768061:
    Push(c, 0x0u);  // 00768061 push 0x00
    Push(c, c.eax);  // 00768063 push eax
    Push(c, c.esi);  // 00768064 push esi
    Push(c, 0x0u);  // 00768065 push 0x00
    Push(c, 0x0u);  // 00768067 push 0x00
    Push(c, 0x0u);  // 00768069 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00768071);  // 0076806B call [0x0092216C]
    c.eax = R32(0x92208Cu);  // 00768071 mov eax, [0x0092208C]
    Push(c, 0x1u);  // 00768076 push 0x01
    Push(c, c.eax);  // 00768078 push eax
    CallAt(c, R32(0x922820u), 0x0076807F);  // 00768079 call [0x00922820]
    c.ecx = R32(0x92208Cu);  // 0076807F mov ecx, [0x0092208C]
    Push(c, 0x1u);  // 00768085 push 0x01
    Push(c, c.ecx);  // 00768087 push ecx
    CallAt(c, R32(0x922824u), 0x0076808E);  // 00768088 call [0x00922824]
    c.edx = R32(0x92208Cu);  // 0076808E mov edx, [0x0092208C]
    Push(c, 0x1u);  // 00768094 push 0x01
    Push(c, c.edx);  // 00768096 push edx
    CallAt(c, R32(0x922828u), 0x0076809D);  // 00768097 call [0x00922828]
    c.eax = R32(0x92208Cu);  // 0076809D mov eax, [0x0092208C]
    Push(c, 0x0u);  // 007680A2 push 0x00
    Push(c, c.eax);  // 007680A4 push eax
    CallAt(c, R32(0x922E0Cu), 0x007680AB);  // 007680A5 call [0x00922E0C]
    c.ecx = R32(0x922078u);  // 007680AB mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x868u);  // 007680B1 mov edx, [ecx+0x868]
    Push(c, 0x0u);  // 007680B7 push 0x00
    Push(c, c.edx);  // 007680B9 push edx
    CallAt(c, R32(0x922D14u), 0x007680C0);  // 007680BA call [0x00922D14]
    c.eax = R32(0x922078u);  // 007680C0 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x874u);  // 007680C5 mov ecx, [eax+0x874]
    c.esp = c.esp + 0x40u;  // 007680CB add esp, 0x40
    Push(c, 0x0u);  // 007680CE push 0x00
    Push(c, c.ecx);  // 007680D0 push ecx
    CallAt(c, R32(0x922D14u), 0x007680D7);  // 007680D1 call [0x00922D14]
    c.edx = R32(0x922078u);  // 007680D7 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x870u);  // 007680DD mov eax, [edx+0x870]
    Push(c, 0x0u);  // 007680E3 push 0x00
    Push(c, c.eax);  // 007680E5 push eax
    CallAt(c, R32(0x922D14u), 0x007680EC);  // 007680E6 call [0x00922D14]
    c.ecx = R32(0x922078u);  // 007680EC mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x8D0u);  // 007680F2 mov edx, [ecx+0x8D0]
    Push(c, 0x0u);  // 007680F8 push 0x00
    Push(c, c.edx);  // 007680FA push edx
    CallAt(c, R32(0x922D14u), 0x00768101);  // 007680FB call [0x00922D14]
    c.eax = R32(0x922078u);  // 00768101 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x930u);  // 00768106 mov ecx, [eax+0x930]
    Push(c, 0x0u);  // 0076810C push 0x00
    Push(c, c.ecx);  // 0076810E push ecx
    CallAt(c, R32(0x922D14u), 0x00768115);  // 0076810F call [0x00922D14]
    c.eax = R32(0x922078u);  // 00768115 mov eax, [0x00922078]
    c.esp = c.esp + 0x20u;  // 0076811A add esp, 0x20
    if (c.eax != 0) {  // 0076811F jz 0x00768126
        c.ecx = c.eax + 0x4u;  // 00768121 lea ecx, [eax+0x04]
        goto loc_00768128;  // 00768124 jmp 0x00768128
    }
    c.ecx = 0u;  // 00768126 xor ecx, ecx
loc_00768128:
    c.edx = R32(c.ecx);  // 00768128 mov edx, [ecx]
    c.eax = 0x88C7E941u;  // 0076812A mov eax, 0x88C7E941
    Push(c, 0x40400000u);  // 0076812F push 0x40400000
    Push(c, c.eax);  // 00768134 push eax
    Push(c, c.ecx);  // 00768135 push ecx
    c.eax = c.esp;  // 00768136 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00768138 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 0076813C mov [eax], edx
    CallAt(c, 0x0011E5E0, 0x00768143);  // 0076813E call 0x0011E5E0
    c.esp = c.esp + 0xCu;  // 00768143 add esp, 0x0C
    Push(c, 0x820910u);  // 00768146 push 0x820910
    c.ecx = c.esp + 0x24u;  // 0076814B lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00768154);  // 0076814F call 0x0011EB50
    c.eax = R32(c.esp + 0x20u);  // 00768154 mov eax, [esp+0x20]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 0076815A mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00768162 jz 0x00768169
        c.eax = c.eax + 0x6u;  // 00768164 add eax, 0x06
        goto loc_0076816B;  // 00768167 jmp 0x0076816B
    }
    c.eax = 0u;  // 00768169 xor eax, eax
loc_0076816B:
    Push(c, c.eax);  // 0076816B push eax
    CallAt(c, R32(0x922320u), 0x00768172);  // 0076816C call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00768172 add esp, 0x04
    c.ecx = c.esp + 0x20u;  // 00768175 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00768179 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00768186);  // 00768181 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00768186 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0076818A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00768191 pop esi
    c.esp = c.esp + 0x10u;  // 00768192 add esp, 0x10
    return Ret(c);  // 00768195 ret
}

// BroLvl_buchholz_Wait_768BD0 (00768BD0): the texts ev4_kill_player_dead_vehicles; calls DynArray_Resize, ScrField_h226a4d8b_BUCHHOLZ, ScrField_h226a4d8b_BUCHHOLZ_763D00, Scr_Wait, ScriptString_FromText, BroLvl_buchholz_GetEntArrayFirst, Scr_Free; the script interface's 0x922574, 0x9221EC, 0x922794, 0x9227A8, 0x9221A4, 0x922540; an SEH frame
void BroLvl_buchholz_Wait_768BD0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00768BD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00768BD6 push 0xFFFFFFFF
    Push(c, 0x36809Eu);  // 00768BD8 push 0x36809E
    Push(c, c.eax);  // 00768BDD push eax
    W32(c.fs_base, c.esp);  // 00768BDE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00768BE5 push ebx
    Push(c, c.ebp);  // 00768BE6 push ebp
    Push(c, c.esi);  // 00768BE7 push esi
    Push(c, c.edi);  // 00768BE8 push edi
    c.eax = R32(c.esp + 0x34u);  // 00768BE9 mov eax, [esp+0x34]
    ua = c.eax;
    c.ebx = 0x1u;  // 00768BEF mov ebx, 0x01
    W32(c.esp + 0x18u, c.ebx);  // 00768BF4 mov [esp+0x18], ebx
    if (int32_t(ua) == 0) {  // 00768BF8 jnbe 0x00768C06
        Push(c, 0x4u);  // 00768BFA push 0x04
        Push(c, c.ebx);  // 00768BFC push ebx
        c.ecx = c.esp + 0x34u;  // 00768BFD lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x00768C06);  // 00768C01 call 0x00015A90
    }
    c.ebp = R32(c.esp + 0x2Cu);  // 00768C06 mov ebp, [esp+0x2C]
    c.eax = R32(c.ebp);  // 00768C0A mov eax, [ebp]
    Push(c, c.eax);  // 00768C0D push eax
    CallAt(c, R32(0x922574u), 0x00768C14);  // 00768C0E call [0x00922574]
    c.eax = R32(c.esp + 0x38u);  // 00768C14 mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 00768C18 add esp, 0x04
    if (c.eax <= c.ebx) {  // 00768C1D jnbe 0x00768C30
        Push(c, 0x5u);  // 00768C1F push 0x05
        Push(c, 0x2u);  // 00768C21 push 0x02
        c.ecx = c.esp + 0x34u;  // 00768C23 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x00768C2C);  // 00768C27 call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 00768C2C mov ebp, [esp+0x2C]
    }
    c.eax = R32(c.ebp + 0x4u);  // 00768C30 mov eax, [ebp+0x04]
    Push(c, c.eax);  // 00768C33 push eax
    CallAt(c, R32(0x922574u), 0x00768C3A);  // 00768C34 call [0x00922574]
    c.eax = R32(c.esp + 0x3Cu);  // 00768C3A mov eax, [esp+0x3C]
    Push(c, c.eax);  // 00768C3E push eax
    CallAt(c, R32(0x9221ECu), 0x00768C45);  // 00768C3F call [0x009221EC]
    c.eax = R32(c.esp + 0x30u);  // 00768C45 mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 00768C49 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 00768C4E jnbe 0x00768C5C
        Push(c, 0x4u);  // 00768C50 push 0x04
        Push(c, c.ebx);  // 00768C52 push ebx
        c.ecx = c.esp + 0x28u;  // 00768C53 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00768C5C);  // 00768C57 call 0x00015A90
    }
    c.edi = R32(c.esp + 0x20u);  // 00768C5C mov edi, [esp+0x20]
    Push(c, c.ecx);  // 00768C60 push ecx
    c.ecx = R32(c.edi);  // 00768C61 mov ecx, [edi]
    c.eax = c.esp;  // 00768C63 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00768C65 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 00768C69 mov [eax], ecx
    CallAt(c, 0x00763630, 0x00768C70);  // 00768C6B call 0x00763630
    c.esi = c.eax;  // 00768C70 mov esi, eax
    c.eax = R32(c.esp + 0x2Cu);  // 00768C72 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00768C76 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 00768C7B jnbe 0x00768C8D
        Push(c, 0x4u);  // 00768C7D push 0x04
        Push(c, c.ebx);  // 00768C7F push ebx
        c.ecx = c.esp + 0x28u;  // 00768C80 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00768C89);  // 00768C84 call 0x00015A90
        c.edi = R32(c.esp + 0x20u);  // 00768C89 mov edi, [esp+0x20]
    }
    c.eax = R32(c.edi);  // 00768C8D mov eax, [edi]
    Push(c, 0x3F800000u);  // 00768C8F push 0x3F800000
    Push(c, 0x3F800000u);  // 00768C94 push 0x3F800000
    Push(c, 0x40000000u);  // 00768C99 push 0x40000000
    Push(c, c.esi);  // 00768C9E push esi
    Push(c, c.eax);  // 00768C9F push eax
    CallAt(c, R32(0x922794u), 0x00768CA6);  // 00768CA0 call [0x00922794]
    c.eax = R32(c.esp + 0x3Cu);  // 00768CA6 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x14u;  // 00768CAA add esp, 0x14
    if (int32_t(c.eax) == 0) {  // 00768CAF jnbe 0x00768CC1
        Push(c, 0x4u);  // 00768CB1 push 0x04
        Push(c, c.ebx);  // 00768CB3 push ebx
        c.ecx = c.esp + 0x28u;  // 00768CB4 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00768CBD);  // 00768CB8 call 0x00015A90
        c.edi = R32(c.esp + 0x20u);  // 00768CBD mov edi, [esp+0x20]
    }
    c.edx = R32(c.edi);  // 00768CC1 mov edx, [edi]
    Push(c, c.ecx);  // 00768CC3 push ecx
    c.eax = c.esp;  // 00768CC4 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00768CC6 mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 00768CCA mov [eax], edx
    CallAt(c, 0x00763D00, 0x00768CD1);  // 00768CCC call 0x00763D00
    c.esi = c.eax;  // 00768CD1 mov esi, eax
    c.eax = R32(c.esp + 0x2Cu);  // 00768CD3 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00768CD7 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 00768CDC jnbe 0x00768CEE
        Push(c, 0x4u);  // 00768CDE push 0x04
        Push(c, c.ebx);  // 00768CE0 push ebx
        c.ecx = c.esp + 0x28u;  // 00768CE1 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00768CEA);  // 00768CE5 call 0x00015A90
        c.edi = R32(c.esp + 0x20u);  // 00768CEA mov edi, [esp+0x20]
    }
    c.eax = R32(c.edi);  // 00768CEE mov eax, [edi]
    Push(c, 0x3F800000u);  // 00768CF0 push 0x3F800000
    Push(c, 0x3F800000u);  // 00768CF5 push 0x3F800000
    Push(c, 0x40000000u);  // 00768CFA push 0x40000000
    Push(c, c.esi);  // 00768CFF push esi
    Push(c, c.eax);  // 00768D00 push eax
    CallAt(c, R32(0x9227A8u), 0x00768D07);  // 00768D01 call [0x009227A8]
    c.eax = R32(c.esp + 0x3Cu);  // 00768D07 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x14u;  // 00768D0B add esp, 0x14
    if (c.eax <= c.ebx) {  // 00768D10 jnbe 0x00768D23
        Push(c, 0x5u);  // 00768D12 push 0x05
        Push(c, 0x2u);  // 00768D14 push 0x02
        c.ecx = c.esp + 0x28u;  // 00768D16 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00768D1F);  // 00768D1A call 0x00015A90
        c.edi = R32(c.esp + 0x20u);  // 00768D1F mov edi, [esp+0x20]
    }
    c.esi = c.edi + 0x4u;  // 00768D23 lea esi, [edi+0x04]
    Push(c, c.ecx);  // 00768D26 push ecx
    c.eax = c.esi;  // 00768D27 mov eax, esi
    c.eax = R32(c.eax);  // 00768D29 mov eax, [eax]
    c.ecx = c.esp;  // 00768D2B mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00768D2D mov [esp+0x3C], esp
    W32(c.ecx, c.eax);  // 00768D31 mov [ecx], eax
    CallAt(c, 0x00763630, 0x00768D38);  // 00768D33 call 0x00763630
    c.ebx = c.eax;  // 00768D38 mov ebx, eax
    c.eax = R32(c.esp + 0x2Cu);  // 00768D3A mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00768D3E add esp, 0x04
    if (c.eax <= 0x1u) {  // 00768D44 jnbe 0x00768D5A
        Push(c, 0x5u);  // 00768D46 push 0x05
        Push(c, 0x2u);  // 00768D48 push 0x02
        c.ecx = c.esp + 0x28u;  // 00768D4A lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00768D53);  // 00768D4E call 0x00015A90
        c.edi = R32(c.esp + 0x20u);  // 00768D53 mov edi, [esp+0x20]
        c.esi = c.edi + 0x4u;  // 00768D57 lea esi, [edi+0x04]
    }
    Push(c, 0x3F800000u);  // 00768D5A push 0x3F800000
    Push(c, 0x3F800000u);  // 00768D5F push 0x3F800000
    Push(c, 0x40000000u);  // 00768D64 push 0x40000000
    c.eax = c.esi;  // 00768D69 mov eax, esi
    c.eax = R32(c.eax);  // 00768D6B mov eax, [eax]
    Push(c, c.ebx);  // 00768D6D push ebx
    Push(c, c.eax);  // 00768D6E push eax
    CallAt(c, R32(0x922794u), 0x00768D75);  // 00768D6F call [0x00922794]
    c.eax = R32(c.esp + 0x3Cu);  // 00768D75 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x14u;  // 00768D79 add esp, 0x14
    if (c.eax <= 0x1u) {  // 00768D7F jnbe 0x00768D95
        Push(c, 0x5u);  // 00768D81 push 0x05
        Push(c, 0x2u);  // 00768D83 push 0x02
        c.ecx = c.esp + 0x28u;  // 00768D85 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00768D8E);  // 00768D89 call 0x00015A90
        c.edi = R32(c.esp + 0x20u);  // 00768D8E mov edi, [esp+0x20]
        c.esi = c.edi + 0x4u;  // 00768D92 lea esi, [edi+0x04]
    }
    Push(c, c.ecx);  // 00768D95 push ecx
    c.eax = c.esi;  // 00768D96 mov eax, esi
    c.edx = R32(c.eax);  // 00768D98 mov edx, [eax]
    c.ecx = c.esp;  // 00768D9A mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00768D9C mov [esp+0x3C], esp
    W32(c.ecx, c.edx);  // 00768DA0 mov [ecx], edx
    CallAt(c, 0x00763D00, 0x00768DA7);  // 00768DA2 call 0x00763D00
    c.ebx = c.eax;  // 00768DA7 mov ebx, eax
    c.eax = R32(c.esp + 0x2Cu);  // 00768DA9 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00768DAD add esp, 0x04
    if (c.eax <= 0x1u) {  // 00768DB3 jnbe 0x00768DC9
        Push(c, 0x5u);  // 00768DB5 push 0x05
        Push(c, 0x2u);  // 00768DB7 push 0x02
        c.ecx = c.esp + 0x28u;  // 00768DB9 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00768DC2);  // 00768DBD call 0x00015A90
        c.edi = R32(c.esp + 0x20u);  // 00768DC2 mov edi, [esp+0x20]
        c.esi = c.edi + 0x4u;  // 00768DC6 lea esi, [edi+0x04]
    }
    c.eax = R32(c.esi);  // 00768DC9 mov eax, [esi]
    Push(c, 0x3F800000u);  // 00768DCB push 0x3F800000
    Push(c, 0x3F800000u);  // 00768DD0 push 0x3F800000
    Push(c, 0x40000000u);  // 00768DD5 push 0x40000000
    Push(c, c.ebx);  // 00768DDA push ebx
    Push(c, c.eax);  // 00768DDB push eax
    CallAt(c, R32(0x9227A8u), 0x00768DE2);  // 00768DDC call [0x009227A8]
    Push(c, 0x40000000u);  // 00768DE2 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00768DEC);  // 00768DE7 call 0x0011E4F0
    c.eax = R32(0x922078u);  // 00768DEC mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00768DF1 add esp, 0x18
    if (c.eax != 0) {  // 00768DF6 jz 0x00768DFD
        c.eax = c.eax + 0x4u;  // 00768DF8 add eax, 0x04
        goto loc_00768DFF;  // 00768DFB jmp 0x00768DFF
    }
    c.eax = 0u;  // 00768DFD xor eax, eax
loc_00768DFF:
    c.eax = R32(c.eax);  // 00768DFF mov eax, [eax]
    Push(c, 0xD658E5B3u);  // 00768E01 push 0xD658E5B3
    Push(c, c.eax);  // 00768E06 push eax
    CallAt(c, R32(0x9221A4u), 0x00768E0D);  // 00768E07 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 00768E0D add esp, 0x04
    c.ecx = c.esp;  // 00768E10 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00768E12 mov [esp+0x3C], esp
    Push(c, 0x820A1Cu);  // 00768E16 push 0x820A1C
    CallAt(c, 0x0011EB50, 0x00768E20);  // 00768E1B call 0x0011EB50
    c.eax = c.esp + 0x3Cu;  // 00768E20 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00768E24 push eax
    CallAt(c, 0x00764E40, 0x00768E2A);  // 00768E25 call 0x00764E40
    c.eax = R32(c.eax);  // 00768E2A mov eax, [eax]
    Push(c, c.eax);  // 00768E2C push eax
    CallAt(c, R32(0x922540u), 0x00768E33);  // 00768E2D call [0x00922540]
    c.esp = c.esp + 0xCu;  // 00768E33 add esp, 0x0C
    ua = c.edi;
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00768E38 mov byte ptr [esp+0x18], 0x00
    if (ua != 0) {  // 00768E3D jz 0x00768E48
        Push(c, c.edi);  // 00768E3F push edi
        CallAt(c, 0x002F5E10, 0x00768E45);  // 00768E40 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00768E45 add esp, 0x04
    }
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00768E4A mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 00768E52 jz 0x00768E5D
        Push(c, c.ebp);  // 00768E54 push ebp
        CallAt(c, 0x002F5E10, 0x00768E5A);  // 00768E55 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00768E5A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00768E5D mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00768E61 pop edi
    c.esi = Pop(c);  // 00768E62 pop esi
    c.ebp = Pop(c);  // 00768E63 pop ebp
    W32(c.fs_base, c.ecx);  // 00768E64 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00768E6B pop ebx
    c.esp = c.esp + 0xCu;  // 00768E6C add esp, 0x0C
    return Ret(c);  // 00768E6F ret
}

// BroLvl_buchholz_PanzerIVDeath_WaitTill_76A040 (0076A040): the texts panzerIV, _d1, explo_metal_rand, nokill, vehicle_explode; calls ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2B28, ScriptString_ConcatText, ScrField_Slot_D6EAFAD9, ScriptString_Assign, ScrField_Slot_D70ABFB1, ScriptString_SetText, Scr_EndOnString, Scr_WaitTillOutputEnt_ORAN, ScrField_IsSet_C54B0523, ScrField_Default_86550BE, ScrField_IsSet_2F68C7A5, ScrNative_GetField2F68C7A5, ScrField_IsSet_70C2E5BB, Scr_WaitTill, Scr_Wait, ScrField_Default_339844; the script interface's 0x9225F0, 0x922540, 0x9228D0, 0x9221DC, 0x922B20, 0x922444, 0x922890, 0x922B38, 0x922548, 0x9221A4, 0x922570, 0x9228B0; an SEH frame
void BroLvl_buchholz_PanzerIVDeath_WaitTill_76A040(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0076A040 push 0xFFFFFFFF
    Push(c, 0x368164u);  // 0076A042 push 0x368164
    c.eax = R32(c.fs_base);  // 0076A047 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076A04D push eax
    W32(c.fs_base, c.esp);  // 0076A04E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0076A055 sub esp, 0x20
    Push(c, c.esi);  // 0076A058 push esi
    Push(c, 0x7F499Cu);  // 0076A059 push 0x7F499C
    c.ecx = c.esp + 0x8u;  // 0076A05E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0076A067);  // 0076A062 call 0x0011EB50
    c.esi = R32(c.esp + 0x34u);  // 0076A067 mov esi, [esp+0x34]
    c.eax = c.esp + 0x4u;  // 0076A06B lea eax, [esp+0x04]
    Push(c, c.eax);  // 0076A06F push eax
    Push(c, c.esi);  // 0076A070 push esi
    W32(c.esp + 0x34u, 0x0u);  // 0076A071 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9225F0u), 0x0076A07F);  // 0076A079 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0076A07F add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0076A082 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0076A086 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076A093);  // 0076A08E call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0076A093 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0076A097 push ecx
    c.ecx = c.esp + 0x38u;  // 0076A098 lea ecx, [esp+0x38]
    CallAt(c, 0x00119DE0, 0x0076A0A1);  // 0076A09C call 0x00119DE0
    Push(c, 0x800180u);  // 0076A0A1 push 0x800180
    Push(c, c.eax);  // 0076A0A6 push eax
    c.edx = c.esp + 0xCu;  // 0076A0A7 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0076A0AB push edx
    W32(c.esp + 0x38u, 0x1u);  // 0076A0AC mov dword ptr [esp+0x38], 0x01
    CallAt(c, 0x0011EEC0, 0x0076A0B9);  // 0076A0B4 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 0076A0B9 add esp, 0x0C
    Push(c, c.eax);  // 0076A0BC push eax
    Push(c, c.ecx);  // 0076A0BD push ecx
    c.eax = c.esp;  // 0076A0BE mov eax, esp
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 0076A0C0 mov byte ptr [esp+0x34], 0x02
    W32(c.esp + 0x3Cu, c.esp);  // 0076A0C5 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0076A0C9 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x0076A0D0);  // 0076A0CB call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 0076A0D0 add esp, 0x04
    c.ecx = c.eax;  // 0076A0D3 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0076A0DA);  // 0076A0D5 call 0x0011D600
    c.ecx = c.esp + 0x4u;  // 0076A0DA lea ecx, [esp+0x04]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0076A0DE mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x0076A0E8);  // 0076A0E3 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0076A0E8 lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0076A0EC mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076A0F9);  // 0076A0F4 call 0x0011D640
    Push(c, 0x8007A8u);  // 0076A0F9 push 0x8007A8
    Push(c, c.ecx);  // 0076A0FE push ecx
    c.eax = c.esp;  // 0076A0FF mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0076A101 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0076A105 mov [eax], esi
    CallAt(c, 0x0012E570, 0x0076A10C);  // 0076A107 call 0x0012E570
    c.esp = c.esp + 0x4u;  // 0076A10C add esp, 0x04
    c.ecx = c.eax;  // 0076A10F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0076A116);  // 0076A111 call 0x0011DD20
    Push(c, 0x8007BCu);  // 0076A116 push 0x8007BC
    Push(c, c.ecx);  // 0076A11B push ecx
    c.eax = c.esp;  // 0076A11C mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0076A11E mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0076A122 mov [eax], esi
    CallAt(c, 0x0011D930, 0x0076A129);  // 0076A124 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0076A129 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 0076A12C lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0076A130 push ecx
    c.eax = 0x6730AE8u;  // 0076A131 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0076A136 push eax
    Push(c, c.ecx);  // 0076A137 push ecx
    c.eax = c.esp;  // 0076A138 mov eax, esp
    W32(c.esp + 0x40u, 0x0u);  // 0076A13A mov dword ptr [esp+0x40], 0x00
    W32(c.esp + 0x14u, c.esp);  // 0076A142 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0076A146 mov [eax], esi
    CallAt(c, 0x004B1590, 0x0076A14D);  // 0076A148 call 0x004B1590
    c.esp = c.esp + 0x8u;  // 0076A14D add esp, 0x08
    W32(c.esp + 0x38u, c.esp);  // 0076A150 mov [esp+0x38], esp
    c.eax = c.esp;  // 0076A154 mov eax, esp
    c.edx = c.esp + 0x38u;  // 0076A156 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0076A15A push edx
    W32(c.eax, c.esi);  // 0076A15B mov [eax], esi
    CallAt(c, 0x0012F0C0, 0x0076A162);  // 0076A15D call 0x0012F0C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0076A162 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0076A164 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0076A169 jz 0x0076A182
        Push(c, c.ecx);  // 0076A16B push ecx
        c.eax = c.esp;  // 0076A16C mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 0076A16E mov [esp+0x38], esp
        W32(c.eax, c.esi);  // 0076A172 mov [eax], esi
        CallAt(c, 0x0012EC70, 0x0076A179);  // 0076A174 call 0x0012EC70
        c.esp = c.esp + 0x4u;  // 0076A179 add esp, 0x04
        W32(c.eax, 0x0u);  // 0076A17C mov dword ptr [eax], 0x00
    }
    Push(c, c.ecx);  // 0076A182 push ecx
    c.eax = c.esp;  // 0076A183 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0076A185 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0076A189 mov [eax], esi
    c.eax = c.esp + 0x38u;  // 0076A18B lea eax, [esp+0x38]
    Push(c, c.eax);  // 0076A18F push eax
    CallAt(c, 0x0012D900, 0x0076A195);  // 0076A190 call 0x0012D900
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0076A195 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0076A197 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0076A19C jz 0x0076A1B8
        Push(c, c.ecx);  // 0076A19E push ecx
        c.eax = c.esp;  // 0076A19F mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 0076A1A1 mov [esp+0x38], esp
        W32(c.eax, c.esi);  // 0076A1A5 mov [eax], esi
        CallAt(c, 0x0012D8B0, 0x0076A1AC);  // 0076A1A7 call 0x0012D8B0
        c.eax = R32(c.eax);  // 0076A1AC mov eax, [eax]
        Push(c, c.eax);  // 0076A1AE push eax
        CallAt(c, R32(0x922540u), 0x0076A1B5);  // 0076A1AF call [0x00922540]
        c.esp = c.esp + 0x8u;  // 0076A1B5 add esp, 0x08
    }
    Push(c, c.esi);  // 0076A1B8 push esi
    CallAt(c, R32(0x9228D0u), 0x0076A1BF);  // 0076A1B9 call [0x009228D0]
    c.esp = c.esp + 0x4u;  // 0076A1BF add esp, 0x04
    Push(c, 0x7F4E40u);  // 0076A1C2 push 0x7F4E40
    c.ecx = c.esp + 0x38u;  // 0076A1C7 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0076A1D0);  // 0076A1CB call 0x0011EB50
    Push(c, 0x0u);  // 0076A1D0 push 0x00
    Push(c, 0x0u);  // 0076A1D2 push 0x00
    Push(c, 0x2C5B1495u);  // 0076A1D4 push 0x2C5B1495
    c.ecx = c.esp + 0x40u;  // 0076A1D9 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0076A1DD push ecx
    Push(c, c.esi);  // 0076A1DE push esi
    W32(c.esp + 0x40u, 0x3u);  // 0076A1DF mov dword ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221DCu), 0x0076A1ED);  // 0076A1E7 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0076A1ED add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 0076A1F0 lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0076A1F4 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076A201);  // 0076A1FC call 0x0011D640
    c.edx = c.esp + 0x18u;  // 0076A201 lea edx, [esp+0x18]
    Push(c, c.esi);  // 0076A205 push esi
    Push(c, c.edx);  // 0076A206 push edx
    CallAt(c, R32(0x922B20u), 0x0076A20D);  // 0076A207 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076A20D mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0076A20F mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0076A213 mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 0076A216 push 0x44834000
    c.ecx = c.esp + 0x18u;  // 0076A21B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0076A21F push ecx
    W32(c.esp + 0x20u, c.edx);  // 0076A220 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0076A224 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 0076A227 push 0x40400000
    Push(c, 0x3E800000u);  // 0076A22C push 0x3E800000
    W32(c.esp + 0x2Cu, c.eax);  // 0076A231 mov [esp+0x2C], eax
    CallAt(c, R32(0x922444u), 0x0076A23B);  // 0076A235 call [0x00922444]
    c.esp = c.esp + 0x14u;  // 0076A23B add esp, 0x14
    W32(c.esp + 0x38u, c.esp);  // 0076A23E mov [esp+0x38], esp
    c.eax = c.esp;  // 0076A242 mov eax, esp
    c.edx = c.esp + 0x38u;  // 0076A244 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0076A248 push edx
    W32(c.eax, c.esi);  // 0076A249 mov [eax], esi
    CallAt(c, 0x0012B3A0, 0x0076A250);  // 0076A24B call 0x0012B3A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0076A250 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0076A252 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0076A257 jnz 0x0076A26C
        Push(c, 0x41C80000u);  // 0076A259 push 0x41C80000
        Push(c, 0x0u);  // 0076A25E push 0x00
        Push(c, c.esi);  // 0076A260 push esi
        CallAt(c, R32(0x922890u), 0x0076A267);  // 0076A261 call [0x00922890]
        c.esp = c.esp + 0xCu;  // 0076A267 add esp, 0x0C
        goto loc_0076A2D5;  // 0076A26A jmp 0x0076A2D5
    }
    Push(c, c.esi);  // 0076A26C push esi
    CallAt(c, R32(0x922B38u), 0x0076A273);  // 0076A26D call [0x00922B38]
    x87_push(c, double(F(0x83ED78u)));  // 0076A273 fld [0x0083ED78]
    c.esp = c.esp + 0x4u;  // 0076A279 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0076A27C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0076A27E fstp st0
    if (da > db) {  // 0076A280 jbe 0x0076A289
        c.eax = 0x1u;  // 0076A282 mov eax, 0x01
        goto loc_0076A28B;  // 0076A287 jmp 0x0076A28B
    }
    c.eax = 0u;  // 0076A289 xor eax, eax
loc_0076A28B:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0076A28B cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0076A296 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0076A29A jnp 0x0076A2B0
        Push(c, 0x41C80000u);  // 0076A29C push 0x41C80000
        Push(c, 0x41000000u);  // 0076A2A1 push 0x41000000
        Push(c, c.esi);  // 0076A2A6 push esi
        CallAt(c, R32(0x922890u), 0x0076A2AD);  // 0076A2A7 call [0x00922890]
        c.esp = c.esp + 0xCu;  // 0076A2AD add esp, 0x0C
    }
    c.eax = 0x6B6FE7FAu;  // 0076A2B0 mov eax, 0x6B6FE7FA
    Push(c, c.eax);  // 0076A2B5 push eax
    Push(c, c.ecx);  // 0076A2B6 push ecx
    c.eax = c.esp;  // 0076A2B7 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0076A2B9 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0076A2BD mov [eax], esi
    CallAt(c, 0x0011E570, 0x0076A2C4);  // 0076A2BF call 0x0011E570
    Push(c, 0x41C80000u);  // 0076A2C4 push 0x41C80000
    Push(c, 0x0u);  // 0076A2C9 push 0x00
    Push(c, c.esi);  // 0076A2CB push esi
    CallAt(c, R32(0x922890u), 0x0076A2D2);  // 0076A2CC call [0x00922890]
    c.esp = c.esp + 0x14u;  // 0076A2D2 add esp, 0x14
loc_0076A2D5:
    Push(c, 0x3DCCCCCDu);  // 0076A2D5 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0076A2DF);  // 0076A2DA call 0x0011E4F0
    c.eax = c.esp;  // 0076A2DF mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0076A2E1 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0076A2E5 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x0076A2EC);  // 0076A2E7 call 0x0012CF80
    Push(c, 0x0u);  // 0076A2EC push 0x00
    Push(c, c.eax);  // 0076A2EE push eax
    Push(c, c.esi);  // 0076A2EF push esi
    CallAt(c, R32(0x922548u), 0x0076A2F6);  // 0076A2F0 call [0x00922548]
    Push(c, 0x3E99999Au);  // 0076A2F6 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x0076A300);  // 0076A2FB call 0x0011E4F0
    Push(c, 0x461C4000u);  // 0076A300 push 0x461C4000
    Push(c, 0x0u);  // 0076A305 push 0x00
    Push(c, c.esi);  // 0076A307 push esi
    CallAt(c, R32(0x922890u), 0x0076A30E);  // 0076A308 call [0x00922890]
    Push(c, 0x84785EA9u);  // 0076A30E push 0x84785EA9
    Push(c, c.esi);  // 0076A313 push esi
    CallAt(c, R32(0x9221A4u), 0x0076A31A);  // 0076A314 call [0x009221A4]
    Push(c, c.esi);  // 0076A31A push esi
    CallAt(c, R32(0x922570u), 0x0076A321);  // 0076A31B call [0x00922570]
    Push(c, c.esi);  // 0076A321 push esi
    CallAt(c, R32(0x9228B0u), 0x0076A328);  // 0076A322 call [0x009228B0]
    c.esp = c.esp + 0x2Cu;  // 0076A328 add esp, 0x2C
    c.eax = c.esp;  // 0076A32B mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0076A32D mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0076A331 mov [eax], esi
    CallAt(c, 0x0012C5A0, 0x0076A338);  // 0076A333 call 0x0012C5A0
    c.ecx = R32(c.esp + 0x28u);  // 0076A338 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 0076A33C add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 0076A33F mov byte ptr [eax], 0x01
    W32(c.fs_base, c.ecx);  // 0076A342 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076A349 pop esi
    c.esp = c.esp + 0x2Cu;  // 0076A34A add esp, 0x2C
    return Ret(c);  // 0076A34D ret
}

// BroLvl_buchholz_Ev3House2Guys_WaitLoop_76C4D0 (0076C4D0): the texts ev3_house2_guys, nogravity; calls ScriptString_FromText, BroLvl_buchholz_GetSpawnedEnts, DynArray_Resize, BroLvl_buchholz_ShermanFireAtTarget, ScrField_deathanim, ScriptString_Release, Scr_Wait, Scr_Free; the script interface's 0x922210, 0x92273C, 0x922B90, 0x922558, 0x922890; a loop; an SEH frame
void BroLvl_buchholz_Ev3House2Guys_WaitLoop_76C4D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0076C4D0 push 0xFFFFFFFF
    Push(c, 0x368401u);  // 0076C4D2 push 0x368401
    c.eax = R32(c.fs_base);  // 0076C4D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076C4DD push eax
    W32(c.fs_base, c.esp);  // 0076C4DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0076C4E5 sub esp, 0x20
    Push(c, c.ebx);  // 0076C4E8 push ebx
    Push(c, c.ebp);  // 0076C4E9 push ebp
    Push(c, c.esi);  // 0076C4EA push esi
    Push(c, c.edi);  // 0076C4EB push edi
    Push(c, c.ecx);  // 0076C4EC push ecx
    c.ecx = c.esp;  // 0076C4ED mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0076C4EF mov [esp+0x18], esp
    Push(c, 0x820C5Cu);  // 0076C4F3 push 0x820C5C
    CallAt(c, 0x0011EB50, 0x0076C4FD);  // 0076C4F8 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0076C4FD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0076C501 push eax
    CallAt(c, 0x0076B780, 0x0076C507);  // 0076C502 call 0x0076B780
    c.esp = c.esp + 0x8u;  // 0076C507 add esp, 0x08
    c.eax = R32(c.esp + 0x20u);  // 0076C50A mov eax, [esp+0x20]
    ua = c.eax;
    W32(c.esp + 0x38u, 0x0u);  // 0076C510 mov dword ptr [esp+0x38], 0x00
    if (int32_t(ua) == 0) {  // 0076C518 jnbe 0x0076C527
        Push(c, 0x4u);  // 0076C51A push 0x04
        Push(c, 0x1u);  // 0076C51C push 0x01
        c.ecx = c.esp + 0x20u;  // 0076C51E lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x0076C527);  // 0076C522 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x18u);  // 0076C527 mov ecx, [esp+0x18]
    c.eax = R32(c.ecx);  // 0076C52B mov eax, [ecx]
    Push(c, c.ecx);  // 0076C52D push ecx
    c.ecx = c.esp;  // 0076C52E mov ecx, esp
    W8(c.ecx, uint8_t(0x1u));  // 0076C530 mov byte ptr [ecx], 0x01
    W32(c.esp + 0x18u, c.esp);  // 0076C533 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0076C537 push ecx
    c.ecx = c.esp;  // 0076C538 mov ecx, esp
    W8(c.ecx, uint8_t(0x0u));  // 0076C53A mov byte ptr [ecx], 0x00
    W32(c.esp + 0x1Cu, c.esp);  // 0076C53D mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0076C541 push ecx
    c.ecx = c.esp;  // 0076C542 mov ecx, esp
    W8(c.ecx, uint8_t(0x0u));  // 0076C544 mov byte ptr [ecx], 0x00
    W32(c.esp + 0x20u, c.esp);  // 0076C547 mov [esp+0x20], esp
    Push(c, c.ecx);  // 0076C54B push ecx
    c.ecx = c.esp;  // 0076C54C mov ecx, esp
    W32(c.ecx, c.eax);  // 0076C54E mov [ecx], eax
    c.edx = R32(0x922078u);  // 0076C550 mov edx, [0x00922078]
    W32(c.esp + 0x24u, c.esp);  // 0076C556 mov [esp+0x24], esp
    Push(c, c.ecx);  // 0076C55A push ecx
    c.ecx = R32(c.edx + 0x878u);  // 0076C55B mov ecx, [edx+0x878]
    c.eax = c.esp;  // 0076C561 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0076C563 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0076C567 mov [eax], ecx
    CallAt(c, 0x00762230, 0x0076C56E);  // 0076C569 call 0x00762230
    c.eax = R32(c.esp + 0x34u);  // 0076C56E mov eax, [esp+0x34]
    c.ecx = 0u;  // 0076C572 xor ecx, ecx
    c.esp = c.esp + 0x14u;  // 0076C574 add esp, 0x14
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0076C579 setnle cl
    if (c.ecx == 0) goto loc_0076C708;  // 0076C57E jz 0x0076C708
    c.edi = 0u;  // 0076C584 xor edi, edi
    c.esi = 0x1u;  // 0076C586 mov esi, 0x01
    goto loc_0076C590;  // 0076C58B jmp 0x0076C590
loc_0076C590:
    c.ebp = c.esi - 0x1u;  // 0076C590 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 0076C595 jnb 0x0076C5A0
        c.edx = R32(c.esp + 0x18u);  // 0076C597 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 0076C59B lea eax, [edi+edx*1]
        goto loc_0076C5B5;  // 0076C59E jmp 0x0076C5B5
    }
    c.eax = c.esi + 0x3u;  // 0076C5A0 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0076C5A3 push eax
    Push(c, c.esi);  // 0076C5A4 push esi
    c.ecx = c.esp + 0x20u;  // 0076C5A5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0076C5AE);  // 0076C5A9 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 0076C5AE mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 0076C5B2 lea eax, [edi+ecx*1]
loc_0076C5B5:
    c.eax = R32(c.eax);  // 0076C5B5 mov eax, [eax]
    Push(c, c.eax);  // 0076C5B7 push eax
    CallAt(c, R32(0x922210u), 0x0076C5BE);  // 0076C5B8 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0076C5BE add esp, 0x04
    if (c.eax == 0) goto loc_0076C6EE;  // 0076C5C3 jz 0x0076C6EE
    if (c.ebp < R32(c.esp + 0x20u)) {  // 0076C5CD jnb 0x0076C5D8
        c.edx = R32(c.esp + 0x18u);  // 0076C5CF mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 0076C5D3 lea eax, [edi+edx*1]
        goto loc_0076C5ED;  // 0076C5D6 jmp 0x0076C5ED
    }
    c.eax = c.esi + 0x3u;  // 0076C5D8 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0076C5DB push eax
    Push(c, c.esi);  // 0076C5DC push esi
    c.ecx = c.esp + 0x20u;  // 0076C5DD lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0076C5E6);  // 0076C5E1 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 0076C5E6 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 0076C5EA lea eax, [edi+ecx*1]
loc_0076C5ED:
    c.edx = R32(c.eax);  // 0076C5ED mov edx, [eax]
    Push(c, c.ecx);  // 0076C5EF push ecx
    c.ecx = c.esp;  // 0076C5F0 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0076C5F2 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0076C5F6 mov [ecx], edx
    CallAt(c, 0x001A3ED0, 0x0076C5FD);  // 0076C5F8 call 0x001A3ED0
    c.ecx = R32(0x8CE7B4u);  // 0076C5FD mov ecx, [0x008CE7B4]
    c.esp = c.esp + 0x4u;  // 0076C603 add esp, 0x04
    W32(c.eax, c.ecx);  // 0076C606 mov [eax], ecx
    Push(c, 0x83AC50u);  // 0076C608 push 0x83AC50
    c.ecx = c.esp + 0x14u;  // 0076C60D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0076C616);  // 0076C611 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0076C61A mov byte ptr [esp+0x38], 0x01
    if (ua < ub) {  // 0076C61F jnb 0x0076C62A
        c.edx = R32(c.esp + 0x18u);  // 0076C621 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 0076C625 lea eax, [edi+edx*1]
        goto loc_0076C63F;  // 0076C628 jmp 0x0076C63F
    }
    c.eax = c.esi + 0x3u;  // 0076C62A lea eax, [esi+0x03]
    Push(c, c.eax);  // 0076C62D push eax
    Push(c, c.esi);  // 0076C62E push esi
    c.ecx = c.esp + 0x20u;  // 0076C62F lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0076C638);  // 0076C633 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 0076C638 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 0076C63C lea eax, [edi+ecx*1]
loc_0076C63F:
    c.eax = R32(c.eax);  // 0076C63F mov eax, [eax]
    c.edx = c.esp + 0x10u;  // 0076C641 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0076C645 push edx
    Push(c, c.eax);  // 0076C646 push eax
    CallAt(c, R32(0x92273Cu), 0x0076C64D);  // 0076C647 call [0x0092273C]
    c.esp = c.esp + 0x8u;  // 0076C64D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0076C650 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0076C654 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x0076C65E);  // 0076C659 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0076C65E xorps xmm0, xmm0
    ua = c.ebp; ub = R32(c.esp + 0x20u);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0076C665 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0076C66B movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0076C671 movss [esp+0x2C], xmm0
    if (ua < ub) {  // 0076C677 jnb 0x0076C681
        c.eax = R32(c.esp + 0x18u);  // 0076C679 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 0076C67D add eax, edi
        goto loc_0076C696;  // 0076C67F jmp 0x0076C696
    }
    c.ecx = c.esi + 0x3u;  // 0076C681 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0076C684 push ecx
    Push(c, c.esi);  // 0076C685 push esi
    c.ecx = c.esp + 0x20u;  // 0076C686 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0076C68F);  // 0076C68A call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0076C68F mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 0076C693 lea eax, [edi+edx*1]
loc_0076C696:
    c.eax = R32(c.eax);  // 0076C696 mov eax, [eax]
    Push(c, c.eax);  // 0076C698 push eax
    CallAt(c, R32(0x922B90u), 0x0076C69F);  // 0076C699 call [0x00922B90]
    c.ebx = c.eax;  // 0076C69F mov ebx, eax
    c.eax = R32(c.esp + 0x24u);  // 0076C6A1 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0076C6A5 add esp, 0x04
    if (c.ebp < c.eax) {  // 0076C6AA jnb 0x0076C6B5
        c.ecx = R32(c.esp + 0x18u);  // 0076C6AC mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 0076C6B0 lea eax, [edi+ecx*1]
        goto loc_0076C6C9;  // 0076C6B3 jmp 0x0076C6C9
    }
    c.edx = c.esi + 0x3u;  // 0076C6B5 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0076C6B8 push edx
    Push(c, c.esi);  // 0076C6B9 push esi
    c.ecx = c.esp + 0x20u;  // 0076C6BA lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0076C6C3);  // 0076C6BE call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0076C6C3 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 0076C6C7 add eax, edi
loc_0076C6C9:
    c.eax = R32(c.eax);  // 0076C6C9 mov eax, [eax]
    c.ecx = c.ebx + c.ebx * 1;  // 0076C6CB lea ecx, [ebx+ebx*1]
    W32(c.esp + 0x14u, c.ecx);  // 0076C6CE mov [esp+0x14], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0076C6D2 fild [esp+0x14]
    c.edx = c.esp + 0x24u;  // 0076C6D6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0076C6DA push edx
    FstpF(c, c.esp + 0x18u);  // 0076C6DB fstp [esp+0x18]
    c.ecx = R32(c.esp + 0x18u);  // 0076C6DF mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 0076C6E3 push ecx
    Push(c, c.eax);  // 0076C6E4 push eax
    CallAt(c, R32(0x922558u), 0x0076C6EB);  // 0076C6E5 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 0076C6EB add esp, 0x0C
loc_0076C6EE:
    c.eax = R32(c.esp + 0x20u);  // 0076C6EE mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 0076C6F2 inc esi
    c.ecx = 0u;  // 0076C6F3 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 0076C6F5 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0076C6F8 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0076C6FD setl cl
    if (c.ecx != 0) goto loc_0076C590;  // 0076C702 jnz 0x0076C590
loc_0076C708:
    Push(c, 0x3DCCCCCDu);  // 0076C708 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0076C712);  // 0076C70D call 0x0011E4F0
    c.eax = R32(0x922078u);  // 0076C712 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x878u);  // 0076C717 mov eax, [eax+0x878]
    Push(c, 0x40400000u);  // 0076C71D push 0x40400000
    Push(c, 0x40400000u);  // 0076C722 push 0x40400000
    Push(c, c.eax);  // 0076C727 push eax
    CallAt(c, R32(0x922890u), 0x0076C72E);  // 0076C728 call [0x00922890]
    c.eax = R32(c.esp + 0x28u);  // 0076C72E mov eax, [esp+0x28]
    c.esi = R32(c.esp + 0x50u);  // 0076C732 mov esi, [esp+0x50]
    c.esp = c.esp + 0x10u;  // 0076C736 add esp, 0x10
    ua = c.eax;
    W32(c.esi, 0x0u);  // 0076C73B mov dword ptr [esi], 0x00
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0076C741 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != 0) {  // 0076C749 jz 0x0076C754
        Push(c, c.eax);  // 0076C74B push eax
        CallAt(c, 0x002F5E10, 0x0076C751);  // 0076C74C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076C751 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 0076C754 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0076C758 pop edi
    c.eax = c.esi;  // 0076C759 mov eax, esi
    c.esi = Pop(c);  // 0076C75B pop esi
    c.ebp = Pop(c);  // 0076C75C pop ebp
    W32(c.fs_base, c.ecx);  // 0076C75D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076C764 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0076C765 add esp, 0x2C
    return Ret(c);  // 0076C768 ret
}

// BroLvl_buchholz_WaitStunDone_WaitNotifyLoop_76D2A0 (0076D2A0): the texts stundone, allies; calls ScrField_IsSet_2F66B4D8, ScrField_Default_2F66B4D8, ScrWait_NotifyName, BroLvl_buchholz_Key4CED49F6CheckB, ScrField_Slot_4CED49F6, DynArray_Resize, ScrField_IsSet_484FD687, ScrVec_Call22B20, ScrIface_GetVec3_524, ScrField_Default_484FD687, Scr_Wait, ScrField_script_team, ScriptString_Equals, ScrIface_GetVec3_280; the script interface's 0x922214, 0x922B90, 0x922268; a loop
void BroLvl_buchholz_WaitStunDone_WaitNotifyLoop_76D2A0(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x44u;  // 0076D2A0 sub esp, 0x44
    Push(c, c.ebx);  // 0076D2A3 push ebx
    Push(c, c.esi);  // 0076D2A4 push esi
    c.esi = R32(c.esp + 0x54u);  // 0076D2A5 mov esi, [esp+0x54]
    Push(c, c.edi);  // 0076D2A9 push edi
    Push(c, c.ecx);  // 0076D2AA push ecx
    c.eax = c.esp;  // 0076D2AB mov eax, esp
    W32(c.eax, c.esi);  // 0076D2AD mov [eax], esi
    c.eax = c.esp + 0x13u;  // 0076D2AF lea eax, [esp+0x13]
    Push(c, c.eax);  // 0076D2B3 push eax
    CallAt(c, 0x0012E470, 0x0076D2B9);  // 0076D2B4 call 0x0012E470
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0076D2B9 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0076D2BB add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0076D2E8;  // 0076D2C0 jz 0x0076D2E8
    Push(c, c.ecx);  // 0076D2C2 push ecx
    c.eax = c.esp;  // 0076D2C3 mov eax, esp
    W32(c.eax, c.esi);  // 0076D2C5 mov [eax], esi
    CallAt(c, 0x0012E430, 0x0076D2CC);  // 0076D2C7 call 0x0012E430
    c.ecx = R32(c.eax);  // 0076D2CC mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0076D2CE add esp, 0x04
    if (c.ecx != 0x1u) goto loc_0076D2E8;  // 0076D2D4 jnz 0x0076D2E8
    Push(c, 0x820D2Cu);  // 0076D2D6 push 0x820D2C
    Push(c, c.ecx);  // 0076D2DB push ecx
    c.eax = c.esp;  // 0076D2DC mov eax, esp
    W32(c.eax, c.esi);  // 0076D2DE mov [eax], esi
    CallAt(c, 0x0011E750, 0x0076D2E5);  // 0076D2E0 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0076D2E5 add esp, 0x08
loc_0076D2E8:
    Push(c, c.ecx);  // 0076D2E8 push ecx
    c.eax = c.esp;  // 0076D2E9 mov eax, esp
    c.ecx = c.esp + 0x13u;  // 0076D2EB lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 0076D2EF push ecx
    W32(c.eax, c.esi);  // 0076D2F0 mov [eax], esi
    CallAt(c, 0x0076D140, 0x0076D2F7);  // 0076D2F2 call 0x0076D140
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0076D2F7 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0076D2F9 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0076D3B8;  // 0076D2FE jz 0x0076D3B8
    Push(c, c.ecx);  // 0076D304 push ecx
    c.eax = c.esp;  // 0076D305 mov eax, esp
    W32(c.eax, c.esi);  // 0076D307 mov [eax], esi
    CallAt(c, 0x00146B00, 0x0076D30E);  // 0076D309 call 0x00146B00
    c.edi = c.eax;  // 0076D30E mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 0076D310 mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 0076D313 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 0076D318 jnbe 0x0076D325
        Push(c, 0x4u);  // 0076D31A push 0x04
        Push(c, 0x1u);  // 0076D31C push 0x01
        c.ecx = c.edi;  // 0076D31E mov ecx, edi
        CallAt(c, 0x00015A90, 0x0076D325);  // 0076D320 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 0076D325 mov edi, [edi]
    c.edi = R32(c.edi);  // 0076D327 mov edi, [edi]
    Push(c, c.edi);  // 0076D329 push edi
    W32(c.esp + 0x60u, c.edi);  // 0076D32A mov [esp+0x60], edi
    CallAt(c, R32(0x922214u), 0x0076D334);  // 0076D32E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0076D334 add esp, 0x04
    if (c.eax == 0) goto loc_0076D3B8;  // 0076D339 jz 0x0076D3B8
    Push(c, c.edi);  // 0076D33B push edi
    CallAt(c, R32(0x922B90u), 0x0076D342);  // 0076D33C call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 0076D342 add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_0076D3B8;  // 0076D347 jle 0x0076D3B8
    Push(c, c.ecx);  // 0076D349 push ecx
    c.eax = c.esp;  // 0076D34A mov eax, esp
    c.edx = c.esp + 0x13u;  // 0076D34C lea edx, [esp+0x13]
    Push(c, c.edx);  // 0076D350 push edx
    W32(c.eax, c.esi);  // 0076D351 mov [eax], esi
    CallAt(c, 0x0012AB00, 0x0076D358);  // 0076D353 call 0x0012AB00
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0076D358 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0076D35A add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0076D3C6;  // 0076D35F jz 0x0076D3C6
    c.eax = c.esp + 0x2Cu;  // 0076D361 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0076D365 push eax
    c.ecx = c.esp + 0x5Cu;  // 0076D366 lea ecx, [esp+0x5C]
    CallAt(c, 0x00119DA0, 0x0076D36F);  // 0076D36A call 0x00119DA0
    c.ecx = c.esp + 0x20u;  // 0076D36F lea ecx, [esp+0x20]
    Push(c, 0x92208Cu);  // 0076D373 push 0x92208C
    Push(c, c.ecx);  // 0076D378 push ecx
    c.edi = c.eax;  // 0076D379 mov edi, eax
    CallAt(c, 0x0011BA30, 0x0076D380);  // 0076D37B call 0x0011BA30
    c.esp = c.esp + 0x4u;  // 0076D380 add esp, 0x04
    c.ebx = c.eax;  // 0076D383 mov ebx, eax
    c.eax = c.esp;  // 0076D385 mov eax, esp
    W32(c.eax, c.esi);  // 0076D387 mov [eax], esi
    CallAt(c, 0x0012AAC0, 0x0076D38E);  // 0076D389 call 0x0012AAC0
    c.edx = R32(c.eax);  // 0076D38E mov edx, [eax]
    Push(c, c.edi);  // 0076D390 push edi
    Push(c, c.ebx);  // 0076D391 push ebx
    W32(c.esp + 0x1Cu, c.edx);  // 0076D392 mov [esp+0x1C], edx
    CallAt(c, R32(0x922268u), 0x0076D39C);  // 0076D396 call [0x00922268]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0076D39C fild [esp+0x1C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0076D3A0 fxch st1
    c.esp = c.esp + 0xCu;  // 0076D3A2 add esp, 0x0C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0076D3A5 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0076D3A7 fstp st0
    if (!(da >= db)) goto loc_0076D3C6;  // 0076D3A9 jb 0x0076D3C6
    Push(c, 0x3F800000u);  // 0076D3AB push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0076D3B5);  // 0076D3B0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0076D3B5 add esp, 0x04
loc_0076D3B8:
    c.eax = R32(c.esp + 0x54u);  // 0076D3B8 mov eax, [esp+0x54]
    W8(c.eax, uint8_t(0x0u));  // 0076D3BC mov byte ptr [eax], 0x00
    c.edi = Pop(c);  // 0076D3BF pop edi
    c.esi = Pop(c);  // 0076D3C0 pop esi
    c.ebx = Pop(c);  // 0076D3C1 pop ebx
    c.esp = c.esp + 0x44u;  // 0076D3C2 add esp, 0x44
    return Ret(c);  // 0076D3C5 ret
loc_0076D3C6:
    Push(c, 0x832084u);  // 0076D3C6 push 0x832084
    Push(c, c.ecx);  // 0076D3CB push ecx
    c.eax = c.esp;  // 0076D3CC mov eax, esp
    W32(c.eax, c.esi);  // 0076D3CE mov [eax], esi
    CallAt(c, 0x001925B0, 0x0076D3D5);  // 0076D3D0 call 0x001925B0
    c.esp = c.esp + 0x4u;  // 0076D3D5 add esp, 0x04
    Push(c, c.eax);  // 0076D3D8 push eax
    CallAt(c, 0x0011D7C0, 0x0076D3DE);  // 0076D3D9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0076D3DE add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0076D3E3 jz 0x0076D4DF
        c.eax = c.esp + 0x20u;  // 0076D3E9 lea eax, [esp+0x20]
        Push(c, c.eax);  // 0076D3ED push eax
        c.ecx = c.esp + 0x5Cu;  // 0076D3EE lea ecx, [esp+0x5C]
        CallAt(c, 0x00119DA0, 0x0076D3F7);  // 0076D3F2 call 0x00119DA0
        c.ecx = c.esp + 0x38u;  // 0076D3F7 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0076D3FB push ecx
        c.ecx = 0x92208Cu;  // 0076D3FC mov ecx, 0x92208C
        c.esi = c.eax;  // 0076D401 mov esi, eax
        CallAt(c, 0x00119DA0, 0x0076D408);  // 0076D403 call 0x00119DA0
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 0076D408 movss xmm0, dword ptr [eax+0x08]
        LoadSS(c, 1, R32(c.eax + 0x4u));  // 0076D40D movss xmm1, dword ptr [eax+0x04]
        LoadSS(c, 2, R32(c.eax));  // 0076D412 movss xmm2, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x8u);  // 0076D416 subss xmm0, [esi+0x08]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);  // 0076D41B subss xmm1, [esi+0x04]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi);  // 0076D420 subss xmm2, [esi]
        c.edx = c.esp + 0x14u;  // 0076D424 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0076D428 push edx
        c.eax = c.esp + 0x30u;  // 0076D429 lea eax, [esp+0x30]
        Push(c, c.eax);  // 0076D42D push eax
        W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0076D42E movss [esp+0x1C], xmm2
        W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0076D434 movss [esp+0x20], xmm1
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0076D43A movss [esp+0x24], xmm0
        CallAt(c, 0x0011B340, 0x0076D445);  // 0076D440 call 0x0011B340
        c.esp = c.esp + 0x8u;  // 0076D445 add esp, 0x08
        c.ecx = c.esp + 0x44u;  // 0076D448 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 0076D44C push ecx
        c.ecx = c.esp + 0x5Cu;  // 0076D44D lea ecx, [esp+0x5C]
        CallAt(c, 0x00119DA0, 0x0076D456);  // 0076D451 call 0x00119DA0
        c.edx = c.esp + 0x38u;  // 0076D456 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0076D45A push edx
        c.ecx = c.esp + 0x60u;  // 0076D45B lea ecx, [esp+0x60]
        c.esi = c.eax;  // 0076D45F mov esi, eax
        CallAt(c, 0x00119DA0, 0x0076D466);  // 0076D461 call 0x00119DA0
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 0076D466 movss xmm0, dword ptr [eax+0x08]
        LoadSS(c, 1, R32(c.eax + 0x4u));  // 0076D46B movss xmm1, dword ptr [eax+0x04]
        LoadSS(c, 2, R32(c.eax));  // 0076D470 movss xmm2, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x8u);  // 0076D474 subss xmm0, [esi+0x08]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);  // 0076D479 subss xmm1, [esi+0x04]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi);  // 0076D47E subss xmm2, [esi]
        c.eax = c.esp + 0x14u;  // 0076D482 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0076D486 push eax
        c.ecx = c.esp + 0x24u;  // 0076D487 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0076D48B push ecx
        W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0076D48C movss [esp+0x1C], xmm2
        W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0076D492 movss [esp+0x20], xmm1
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0076D498 movss [esp+0x24], xmm0
        CallAt(c, 0x0011B340, 0x0076D4A3);  // 0076D49E call 0x0011B340
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 0076D4A3 movss xmm0, dword ptr [esp+0x30]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 0076D4A9 mulss xmm0, [esp+0x3C]
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0076D4AF movss xmm1, dword ptr [esp+0x2C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x38u));  // 0076D4B5 mulss xmm1, [esp+0x38]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0076D4BB addss xmm0, xmm1
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 0076D4BF movss xmm1, dword ptr [esp+0x28]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x34u));  // 0076D4C5 mulss xmm1, [esp+0x34]
        c.esp = c.esp + 0x8u;  // 0076D4CB add esp, 0x08
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0076D4CE addss xmm0, xmm1
        if (c.xmm[0].f[0] > F(0x83EC18u)) goto loc_0076D3B8;  // 0076D4D9 jnbe 0x0076D3B8
    }
    c.eax = R32(c.esp + 0x54u);  // 0076D4DF mov eax, [esp+0x54]
    c.edi = Pop(c);  // 0076D4E3 pop edi
    c.esi = Pop(c);  // 0076D4E4 pop esi
    W8(c.eax, uint8_t(0x1u));  // 0076D4E5 mov byte ptr [eax], 0x01
    c.ebx = Pop(c);  // 0076D4E8 pop ebx
    c.esp = c.esp + 0x44u;  // 0076D4E9 add esp, 0x44
    return Ret(c);  // 0076D4EC ret
}

// BroLvl_buchholz_WaitTill_76FC90 (0076FC90): a piece of FUN_0076f8c0 (+0x3D0); the texts soldier; calls ScrField_hasweapon, BroScr_PutGunInHand, ScrHandle_GetString2B48, ScriptString_Copy, BroLvl_buchholz_GetNodeByTargetname, BroLvl_buchholz_SetSightFlagsAndFloat18, Scr_WaitTill, DynArray_Resize, ScriptString_FromText, ScriptString_Release, Scr_StartThread_ent_arrent_str_i_f_f_b_BUCHHOLZ, ScrHandle_GetString2AA0, BroLvl_buchholz_GetEntArrayFirst, BroLvl_buchholz_StartEntFloatBoolThreadA, Scr_Free; the script interface's 0x922220, 0x922188, 0x922D14, 0x922E0C, 0x922C44, 0x922B88, 0x922710; an SEH frame
void BroLvl_buchholz_WaitTill_76FC90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0076FC90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0076FC96 push 0xFFFFFFFF
    Push(c, 0x3686E3u);  // 0076FC98 push 0x3686E3
    Push(c, c.eax);  // 0076FC9D push eax
    W32(c.fs_base, c.esp);  // 0076FC9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0076FCA5 sub esp, 0x20
    Push(c, c.ebx);  // 0076FCA8 push ebx
    Push(c, c.ebp);  // 0076FCA9 push ebp
    Push(c, c.esi);  // 0076FCAA push esi
    c.esi = R32(c.esp + 0x3Cu);  // 0076FCAB mov esi, [esp+0x3C]
    Push(c, c.edi);  // 0076FCAF push edi
    Push(c, c.esi);  // 0076FCB0 push esi
    CallAt(c, R32(0x922220u), 0x0076FCB7);  // 0076FCB1 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 0076FCB7 add esp, 0x04
    if (c.eax == 0) goto loc_0076FF4F;  // 0076FCBC jz 0x0076FF4F
    Push(c, 0x6730AE8u);  // 0076FCC2 push 0x6730AE8
    Push(c, c.esi);  // 0076FCC7 push esi
    CallAt(c, R32(0x922188u), 0x0076FCCE);  // 0076FCC8 call [0x00922188]
    Push(c, 0x1u);  // 0076FCCE push 0x01
    Push(c, c.esi);  // 0076FCD0 push esi
    CallAt(c, R32(0x922D14u), 0x0076FCD7);  // 0076FCD1 call [0x00922D14]
    Push(c, 0x1u);  // 0076FCD7 push 0x01
    Push(c, c.esi);  // 0076FCD9 push esi
    CallAt(c, R32(0x922E0Cu), 0x0076FCE0);  // 0076FCDA call [0x00922E0C]
    c.esp = c.esp + 0x14u;  // 0076FCE0 add esp, 0x14
    c.eax = c.esp;  // 0076FCE3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0076FCE5 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0076FCE9 mov [eax], esi
    CallAt(c, 0x001951F0, 0x0076FCF0);  // 0076FCEB call 0x001951F0
    c.edi = 0u;  // 0076FCF0 xor edi, edi
    W32(c.eax, c.edi);  // 0076FCF2 mov [eax], edi
    c.esp = c.esp + 0x4u;  // 0076FCF4 add esp, 0x04
    c.eax = 0x36B1A5u;  // 0076FCF7 mov eax, 0x36B1A5
    Push(c, c.eax);  // 0076FCFC push eax
    Push(c, c.ecx);  // 0076FCFD push ecx
    c.eax = c.esp;  // 0076FCFE mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0076FD00 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0076FD04 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x0076FD0B);  // 0076FD06 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 0076FD0B add esp, 0x08
    c.eax = c.esp + 0x1Cu;  // 0076FD0E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0076FD12 push eax
    c.ecx = c.esp + 0x44u;  // 0076FD13 lea ecx, [esp+0x44]
    CallAt(c, 0x00119E50, 0x0076FD1C);  // 0076FD17 call 0x00119E50
    Push(c, c.ecx);  // 0076FD1C push ecx
    c.edx = c.esp + 0x20u;  // 0076FD1D lea edx, [esp+0x20]
    c.ecx = c.esp;  // 0076FD21 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0076FD23 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0076FD27 push edx
    W32(c.esp + 0x40u, c.edi);  // 0076FD28 mov [esp+0x40], edi
    CallAt(c, 0x0011D5E0, 0x0076FD31);  // 0076FD2C call 0x0011D5E0
    c.eax = c.esp + 0x18u;  // 0076FD31 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0076FD35 push eax
    CallAt(c, 0x00764EB0, 0x0076FD3B);  // 0076FD36 call 0x00764EB0
    c.ecx = R32(c.esp + 0x1Cu);  // 0076FD3B mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 0076FD3F add esp, 0x08
    Push(c, c.ecx);  // 0076FD42 push ecx
    Push(c, c.ecx);  // 0076FD43 push ecx
    c.eax = c.esp;  // 0076FD44 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0076FD46 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0076FD4A mov [eax], esi
    CallAt(c, 0x00766BA0, 0x0076FD51);  // 0076FD4C call 0x00766BA0
    c.esp = c.esp + 0x8u;  // 0076FD51 add esp, 0x08
    c.eax = 0x32304Cu;  // 0076FD54 mov eax, 0x32304C
    Push(c, c.eax);  // 0076FD59 push eax
    Push(c, c.ecx);  // 0076FD5A push ecx
    c.eax = c.esp;  // 0076FD5B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0076FD5D mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0076FD61 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0076FD68);  // 0076FD63 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0076FD68 add esp, 0x08
    W32(c.esp + 0x24u, c.edi);  // 0076FD6B mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 0076FD6F mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 0076FD73 mov [esp+0x2C], edi
    Push(c, 0x4u);  // 0076FD77 push 0x04
    Push(c, 0x1u);  // 0076FD79 push 0x01
    c.ecx = c.esp + 0x2Cu;  // 0076FD7B lea ecx, [esp+0x2C]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0076FD7F mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x00015A90, 0x0076FD89);  // 0076FD84 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0076FD89 mov edx, [esp+0x24]
    Push(c, 0x7FA40Cu);  // 0076FD8D push 0x7FA40C
    c.ecx = c.esp + 0x1Cu;  // 0076FD92 lea ecx, [esp+0x1C]
    W32(c.edx, c.esi);  // 0076FD96 mov [edx], esi
    CallAt(c, 0x0011EB50, 0x0076FD9D);  // 0076FD98 call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = c.edi;
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 0076FDA1 mov byte ptr [esp+0x38], 0x02
    if (ua <= ub) {  // 0076FDA6 jnbe 0x0076FDB5
        Push(c, 0x4u);  // 0076FDA8 push 0x04
        Push(c, 0x1u);  // 0076FDAA push 0x01
        c.ecx = c.esp + 0x2Cu;  // 0076FDAC lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0076FDB5);  // 0076FDB0 call 0x00015A90
    }
    Push(c, c.ecx);  // 0076FDB5 push ecx
    c.eax = c.esp + 0x1Cu;  // 0076FDB6 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 0076FDBA mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0076FDBC mov [esp+0x24], esp
    Push(c, c.eax);  // 0076FDC0 push eax
    CallAt(c, 0x0011D5E0, 0x0076FDC6);  // 0076FDC1 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 0076FDC6 mov ecx, [esp+0x28]
    c.edx = R32(c.ecx);  // 0076FDCA mov edx, [ecx]
    Push(c, c.edx);  // 0076FDCC push edx
    CallAt(c, R32(0x922C44u), 0x0076FDD3);  // 0076FDCD call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0076FDD3 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0076FDD6 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0076FDDA mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x0076FDE4);  // 0076FDDF call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 0076FDE4 mov ecx, [esp+0x44]
    if (c.ecx == c.edi) goto loc_0076FE10;  // 0076FDEA jz 0x0076FE10
    c.eax = R32(0x922078u);  // 0076FDEC mov eax, [0x00922078]
    if (c.eax != c.edi) {  // 0076FDF3 jz 0x0076FDFA
        c.eax = c.eax + 0x4u;  // 0076FDF5 add eax, 0x04
        goto loc_0076FDFC;  // 0076FDF8 jmp 0x0076FDFC
    }
    c.eax = 0u;  // 0076FDFA xor eax, eax
loc_0076FDFC:
    c.eax = R32(c.eax);  // 0076FDFC mov eax, [eax]
    Push(c, c.ecx);  // 0076FDFE push ecx
    Push(c, c.ecx);  // 0076FDFF push ecx
    c.ecx = c.esp;  // 0076FE00 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0076FE02 mov [esp+0x28], esp
    W32(c.ecx, c.eax);  // 0076FE06 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x0076FE0D);  // 0076FE08 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0076FE0D add esp, 0x08
loc_0076FE10:
    c.eax = R32(0x922078u);  // 0076FE10 mov eax, [0x00922078]
    if (c.eax != c.edi) {  // 0076FE17 jz 0x0076FE1E
        c.ecx = c.eax + 0x4u;  // 0076FE19 lea ecx, [eax+0x04]
        goto loc_0076FE20;  // 0076FE1C jmp 0x0076FE20
    }
    c.ecx = 0u;  // 0076FE1E xor ecx, ecx
loc_0076FE20:
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0076FE20 mov dl, byte ptr [0x00922ED0]
    c.eax = c.esp + 0x13u;  // 0076FE26 lea eax, [esp+0x13]
    Push(c, c.eax);  // 0076FE2A push eax
    Push(c, 0x922E84u);  // 0076FE2B push 0x922E84
    W8(c.esp + 0x1Bu, uint8_t((c.edx & 0xFF)));  // 0076FE30 mov byte ptr [esp+0x1B], dl
    c.edx = c.esp + 0x1Cu;  // 0076FE34 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0076FE38 push edx
    Push(c, 0x922E90u);  // 0076FE39 push 0x922E90
    c.eax = c.esp + 0x28u;  // 0076FE3E lea eax, [esp+0x28]
    Push(c, c.eax);  // 0076FE42 push eax
    c.edx = c.esp + 0x38u;  // 0076FE43 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0076FE47 push edx
    Push(c, c.ecx);  // 0076FE48 push ecx
    c.ecx = R32(c.ecx);  // 0076FE49 mov ecx, [ecx]
    c.eax = c.esp;  // 0076FE4B mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0076FE4D mov [esp+0x3C], esp
    Push(c, 0x767770u);  // 0076FE51 push 0x767770
    Push(c, c.edi);  // 0076FE56 push edi
    Push(c, c.edi);  // 0076FE57 push edi
    Push(c, c.edi);  // 0076FE58 push edi
    Push(c, c.edi);  // 0076FE59 push edi
    W32(c.esp + 0x48u, 0x21271036u);  // 0076FE5A mov dword ptr [esp+0x48], 0x21271036
    W32(c.eax, c.ecx);  // 0076FE62 mov [eax], ecx
    CallAt(c, 0x0078B6D0, 0x0076FE69);  // 0076FE64 call 0x0078B6D0
    c.esp = c.esp + 0x2Cu;  // 0076FE69 add esp, 0x2C
    c.edx = c.esp;  // 0076FE6C mov edx, esp
    W32(c.esp + 0x24u, c.esp);  // 0076FE6E mov [esp+0x24], esp
    Push(c, c.edx);  // 0076FE72 push edx
    c.ecx = c.esp + 0x1Cu;  // 0076FE73 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119A80, 0x0076FE7C);  // 0076FE77 call 0x00119A80
    c.eax = c.esp + 0x1Cu;  // 0076FE7C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0076FE80 push eax
    CallAt(c, 0x00764E40, 0x0076FE86);  // 0076FE81 call 0x00764E40
    c.esp = c.esp + 0x4u;  // 0076FE86 add esp, 0x04
    c.ecx = c.esp;  // 0076FE89 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0076FE8B mov [esp+0x24], esp
    Push(c, c.ecx);  // 0076FE8F push ecx
    c.ecx = c.esp + 0x20u;  // 0076FE90 lea ecx, [esp+0x20]
    CallAt(c, 0x00119E50, 0x0076FE99);  // 0076FE94 call 0x00119E50
    c.edx = c.esp + 0x18u;  // 0076FE99 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0076FE9D push edx
    CallAt(c, 0x00764E40, 0x0076FEA3);  // 0076FE9E call 0x00764E40
    c.edi = R32(c.esp + 0x20u);  // 0076FEA3 mov edi, [esp+0x20]
    Push(c, c.edi);  // 0076FEA7 push edi
    CallAt(c, R32(0x922B88u), 0x0076FEAE);  // 0076FEA8 call [0x00922B88]
    c.ebx = R32(c.esp + 0x20u);  // 0076FEAE mov ebx, [esp+0x20]
    Push(c, c.ebx);  // 0076FEB2 push ebx
    c.ebp = c.eax;  // 0076FEB3 mov ebp, eax
    CallAt(c, R32(0x922B88u), 0x0076FEBB);  // 0076FEB5 call [0x00922B88]
    c.esp = c.esp + 0x10u;  // 0076FEBB add esp, 0x10
    Push(c, c.ebp);  // 0076FEBE push ebp
    Push(c, c.eax);  // 0076FEBF push eax
    Push(c, c.ecx);  // 0076FEC0 push ecx
    c.eax = c.esp;  // 0076FEC1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0076FEC3 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0076FEC7 push ecx
    W32(c.eax, c.edi);  // 0076FEC8 mov [eax], edi
    c.eax = c.esp;  // 0076FECA mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0076FECC mov [esp+0x30], esp
    W32(c.eax, c.ebx);  // 0076FED0 mov [eax], ebx
    CallAt(c, 0x007650D0, 0x0076FED7);  // 0076FED2 call 0x007650D0
    Push(c, 0x0u);  // 0076FED7 push 0x00
    Push(c, c.esi);  // 0076FED9 push esi
    CallAt(c, R32(0x922D14u), 0x0076FEE0);  // 0076FEDA call [0x00922D14]
    Push(c, 0x0u);  // 0076FEE0 push 0x00
    Push(c, c.esi);  // 0076FEE2 push esi
    CallAt(c, R32(0x922E0Cu), 0x0076FEE9);  // 0076FEE3 call [0x00922E0C]
    c.esp = c.esp + 0x1Cu;  // 0076FEE9 add esp, 0x1C
    c.eax = c.esp;  // 0076FEEC mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0076FEEE mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0076FEF2 mov [eax], esi
    CallAt(c, 0x001951F0, 0x0076FEF9);  // 0076FEF4 call 0x001951F0
    W32(c.eax, 0x1u);  // 0076FEF9 mov dword ptr [eax], 0x01
    c.esp = c.esp + 0x4u;  // 0076FEFF add esp, 0x04
    c.eax = 0x7151174u;  // 0076FF02 mov eax, 0x7151174
    Push(c, c.eax);  // 0076FF07 push eax
    Push(c, c.ecx);  // 0076FF08 push ecx
    c.eax = c.esp;  // 0076FF09 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0076FF0B mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0076FF0F mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x0076FF16);  // 0076FF11 call 0x001AD3F0
    Push(c, 0xC1165808u);  // 0076FF16 push 0xC1165808
    Push(c, 0xC1165808u);  // 0076FF1B push 0xC1165808
    Push(c, 0xC1165808u);  // 0076FF20 push 0xC1165808
    Push(c, c.esi);  // 0076FF25 push esi
    CallAt(c, R32(0x922710u), 0x0076FF2C);  // 0076FF26 call [0x00922710]
    c.eax = R32(c.esp + 0x3Cu);  // 0076FF2C mov eax, [esp+0x3C]
    Push(c, c.eax);  // 0076FF30 push eax
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 0076FF31 mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x002F5E10, 0x0076FF3B);  // 0076FF36 call 0x002F5E10
    c.esp = c.esp + 0x1Cu;  // 0076FF3B add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 0076FF3E lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0076FF42 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076FF4F);  // 0076FF4A call 0x0011D640
loc_0076FF4F:
    c.ecx = R32(c.esp + 0x30u);  // 0076FF4F mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0076FF53 pop edi
    c.esi = Pop(c);  // 0076FF54 pop esi
    c.ebp = Pop(c);  // 0076FF55 pop ebp
    W32(c.fs_base, c.ecx);  // 0076FF56 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076FF5D pop ebx
    c.esp = c.esp + 0x2Cu;  // 0076FF5E add esp, 0x2C
    return Ret(c);  // 0076FF61 ret
}

// BroLvl_buchholz_Ev3HouseCrash_WaitOnObjectLoop_7744A0 (007744A0): the texts buchholz_zone02, ev3_house_chunks, buchholz_building, ev3_house_player_clip, ev3_player_kill_under_house_trigger, BUC_House_crash; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, BroLvl_buchholz_CopyEntArrayByName, DynArray_Resize, BroLvl_buchholz_GetEntArrayFirst, BroScr_TriggerOff, Scr_WaitTill, PtrVector_Assign_PROLOGUE_45C270, BroLvl_buchholz_HouseCrashPlayerClip, Scr_Free; the script interface's 0x922494, 0x9225F0, 0x922568, 0x9221E4, 0x9221A4; a loop; an SEH frame
void BroLvl_buchholz_Ev3HouseCrash_WaitOnObjectLoop_7744A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007744A0 push 0xFFFFFFFF
    Push(c, 0x36898Fu);  // 007744A2 push 0x36898F
    c.eax = R32(c.fs_base);  // 007744A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007744AD push eax
    W32(c.fs_base, c.esp);  // 007744AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 007744B5 sub esp, 0x14
    Push(c, c.ebx);  // 007744B8 push ebx
    Push(c, c.ebp);  // 007744B9 push ebp
    Push(c, c.esi);  // 007744BA push esi
    Push(c, c.edi);  // 007744BB push edi
    Push(c, 0x820EB4u);  // 007744BC push 0x820EB4
    c.ecx = c.esp + 0x14u;  // 007744C1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007744CA);  // 007744C5 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 007744CA lea eax, [esp+0x10]
    c.ebp = 0u;  // 007744CE xor ebp, ebp
    Push(c, c.eax);  // 007744D0 push eax
    W32(c.esp + 0x30u, c.ebp);  // 007744D1 mov [esp+0x30], ebp
    CallAt(c, R32(0x922494u), 0x007744DB);  // 007744D5 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 007744DB add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 007744DE lea ecx, [esp+0x10]
    c.esi = c.eax;  // 007744E2 mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 007744E4 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007744F1);  // 007744EC call 0x0011D640
    Push(c, c.esi);  // 007744F1 push esi
    CallAt(c, 0x0011E780, 0x007744F7);  // 007744F2 call 0x0011E780
    c.ecx = c.esp;  // 007744F7 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007744F9 mov [esp+0x14], esp
    Push(c, 0x820EA0u);  // 007744FD push 0x820EA0
    CallAt(c, 0x0011EB50, 0x00774507);  // 00774502 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 00774507 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077450B push ecx
    CallAt(c, 0x0076F8C0, 0x00774511);  // 0077450C call 0x0076F8C0
    c.esp = c.esp + 0x8u;  // 00774511 add esp, 0x08
    c.eax = R32(c.esp + 0x20u);  // 00774514 mov eax, [esp+0x20]
    c.edx = 0u;  // 00774518 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0077451C setnle dl
    c.ebx = c.eax;  // 0077451F mov ebx, eax
    c.esi = 0x1u;  // 00774521 mov esi, 0x01
    W32(c.esp + 0x2Cu, c.esi);  // 00774526 mov [esp+0x2C], esi
    c.eax = c.edx;  // 0077452A mov eax, edx
    if (c.eax == c.ebp) goto loc_007745E2;  // 0077452E jz 0x007745E2
    c.edi = 0u;  // 00774534 xor edi, edi
    goto loc_00774540;  // 00774536 jmp 0x00774540
loc_00774540:
    Push(c, 0x82053Cu);  // 00774540 push 0x82053C
    c.ecx = c.esp + 0x14u;  // 00774545 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0077454E);  // 00774549 call 0x0011EB50
    c.eax = R32(c.esp + 0x20u);  // 0077454E mov eax, [esp+0x20]
    c.ebp = c.esi - 0x1u;  // 00774552 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.eax;
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00774557 mov byte ptr [esp+0x2C], 0x02
    if (ua < ub) {  // 0077455C jnb 0x00774566
        c.eax = R32(c.esp + 0x18u);  // 0077455E mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 00774562 add eax, edi
        goto loc_0077457B;  // 00774564 jmp 0x0077457B
    }
    c.ecx = c.esi + 0x3u;  // 00774566 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00774569 push ecx
    Push(c, c.esi);  // 0077456A push esi
    c.ecx = c.esp + 0x20u;  // 0077456B lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00774574);  // 0077456F call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00774574 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00774578 lea eax, [edi+edx*1]
loc_0077457B:
    c.eax = R32(c.eax);  // 0077457B mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 0077457D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00774581 push ecx
    Push(c, c.eax);  // 00774582 push eax
    CallAt(c, R32(0x9225F0u), 0x00774589);  // 00774583 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00774589 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0077458C lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00774590 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x0077459A);  // 00774595 call 0x0011D640
    if (c.ebp < R32(c.esp + 0x20u)) {  // 0077459E jnb 0x007745A9
        c.edx = R32(c.esp + 0x18u);  // 007745A0 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 007745A4 lea eax, [edi+edx*1]
        goto loc_007745BE;  // 007745A7 jmp 0x007745BE
    }
    c.eax = c.esi + 0x3u;  // 007745A9 lea eax, [esi+0x03]
    Push(c, c.eax);  // 007745AC push eax
    Push(c, c.esi);  // 007745AD push esi
    c.ecx = c.esp + 0x20u;  // 007745AE lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x007745B7);  // 007745B2 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 007745B7 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 007745BB lea eax, [edi+ecx*1]
loc_007745BE:
    c.eax = R32(c.eax);  // 007745BE mov eax, [eax]
    Push(c, c.eax);  // 007745C0 push eax
    CallAt(c, R32(0x922568u), 0x007745C7);  // 007745C1 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 007745C7 add esp, 0x04
    c.esi = c.esi + 1u;  // 007745CA inc esi
    c.eax = 0u;  // 007745CB xor eax, eax
    c.edi = c.edi + 0x4u;  // 007745CD add edi, 0x04
    c.edx = c.esi - 0x1u;  // 007745D0 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebx)) ? 1u : 0u);  // 007745D5 setl al
    if (c.eax != 0) goto loc_00774540;  // 007745DA jnz 0x00774540
    c.ebp = 0u;  // 007745E0 xor ebp, ebp
loc_007745E2:
    Push(c, c.ecx);  // 007745E2 push ecx
    c.ecx = c.esp;  // 007745E3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007745E5 mov [esp+0x14], esp
    Push(c, 0x820F84u);  // 007745E9 push 0x820F84
    CallAt(c, 0x0011EB50, 0x007745F3);  // 007745EE call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 007745F3 lea eax, [esp+0x14]
    Push(c, c.eax);  // 007745F7 push eax
    CallAt(c, 0x00764E40, 0x007745FD);  // 007745F8 call 0x00764E40
    c.ecx = R32(c.esp + 0x18u);  // 007745FD mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00774601 add esp, 0x04
    c.eax = c.esp;  // 00774604 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00774606 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0077460A mov [eax], ecx
    CallAt(c, 0x0019B830, 0x00774611);  // 0077460C call 0x0019B830
    c.ecx = c.esp;  // 00774611 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00774613 mov [esp+0x18], esp
    Push(c, 0x820ACCu);  // 00774617 push 0x820ACC
    CallAt(c, 0x0011EB50, 0x00774621);  // 0077461C call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00774621 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00774625 push edx
    CallAt(c, 0x00764E40, 0x0077462B);  // 00774626 call 0x00764E40
    c.ecx = R32(c.esp + 0x18u);  // 0077462B mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0077462F add esp, 0x04
    c.eax = c.esp;  // 00774632 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00774634 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00774638 mov [eax], ecx
    CallAt(c, 0x0019B830, 0x0077463F);  // 0077463A call 0x0019B830
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 0077463F mov al, byte ptr [esp+0x3C]
    c.esi = R32(0x922EC0u);  // 00774643 mov esi, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 00774649 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 0077464E jz 0x007746D6
        Push(c, 0x820FACu);  // 00774654 push 0x820FAC
        c.ecx = c.esp + 0x3Cu;  // 00774659 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x00774662);  // 0077465D call 0x0011EB50
        ua = R32(c.esp + 0x20u); ub = c.ebp;
        W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 00774666 mov byte ptr [esp+0x2C], 0x03
        if (ua <= ub) {  // 0077466B jnbe 0x0077467A
            Push(c, 0x4u);  // 0077466D push 0x04
            Push(c, 0x1u);  // 0077466F push 0x01
            c.ecx = c.esp + 0x20u;  // 00774671 lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x0077467A);  // 00774675 call 0x00015A90
        }
        c.edx = R32(c.esp + 0x18u);  // 0077467A mov edx, [esp+0x18]
        c.eax = R32(c.edx);  // 0077467E mov eax, [edx]
        Push(c, c.ebp);  // 00774680 push ebp
        Push(c, c.ebp);  // 00774681 push ebp
        Push(c, 0x25635B90u);  // 00774682 push 0x25635B90
        c.ecx = c.esp + 0x44u;  // 00774687 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 0077468B push ecx
        Push(c, c.eax);  // 0077468C push eax
        CallAt(c, R32(0x9221E4u), 0x00774693);  // 0077468D call [0x009221E4]
        c.esp = c.esp + 0x14u;  // 00774693 add esp, 0x14
        c.ecx = c.esp + 0x38u;  // 00774696 lea ecx, [esp+0x38]
        c.esi = c.eax;  // 0077469A mov esi, eax
        W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0077469C mov byte ptr [esp+0x2C], 0x01
        CallAt(c, 0x0011D640, 0x007746A6);  // 007746A1 call 0x0011D640
        ua = R32(c.esp + 0x20u); ub = c.ebp;
        c.edi = 0x25635B90u;  // 007746AA mov edi, 0x25635B90
        if (ua <= ub) {  // 007746AF jnbe 0x007746BE
            Push(c, 0x4u);  // 007746B1 push 0x04
            Push(c, 0x1u);  // 007746B3 push 0x01
            c.ecx = c.esp + 0x20u;  // 007746B5 lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x007746BE);  // 007746B9 call 0x00015A90
        }
        c.edx = R32(c.esp + 0x18u);  // 007746BE mov edx, [esp+0x18]
        Push(c, c.edi);  // 007746C2 push edi
        Push(c, c.ecx);  // 007746C3 push ecx
        c.ecx = R32(c.edx);  // 007746C4 mov ecx, [edx]
        c.eax = c.esp;  // 007746C6 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 007746C8 mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 007746CC mov [eax], ecx
        CallAt(c, 0x0011E570, 0x007746D3);  // 007746CE call 0x0011E570
        c.esp = c.esp + 0x8u;  // 007746D3 add esp, 0x08
    }
    c.eax = R32(0x922078u);  // 007746D6 mov eax, [0x00922078]
    if (c.eax != c.ebp) {  // 007746DD jz 0x007746E4
        c.eax = c.eax + 0x4u;  // 007746DF add eax, 0x04
        goto loc_007746E6;  // 007746E2 jmp 0x007746E6
    }
    c.eax = 0u;  // 007746E4 xor eax, eax
loc_007746E6:
    c.eax = R32(c.eax);  // 007746E6 mov eax, [eax]
    Push(c, 0xE72ED1FEu);  // 007746E8 push 0xE72ED1FE
    Push(c, c.eax);  // 007746ED push eax
    CallAt(c, R32(0x9221A4u), 0x007746F4);  // 007746EE call [0x009221A4]
    c.eax = R32(0x922078u);  // 007746F4 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 007746F9 add esp, 0x08
    if (c.eax != c.ebp) {  // 007746FE jz 0x00774705
        c.ecx = c.eax + 0x4u;  // 00774700 lea ecx, [eax+0x04]
        goto loc_00774707;  // 00774703 jmp 0x00774707
    }
    c.ecx = 0u;  // 00774705 xor ecx, ecx
loc_00774707:
    c.edx = R32(c.ecx);  // 00774707 mov edx, [ecx]
    c.eax = 0x4675ADu;  // 00774709 mov eax, 0x4675AD
    Push(c, c.eax);  // 0077470E push eax
    Push(c, c.ecx);  // 0077470F push ecx
    c.eax = c.esp;  // 00774710 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00774712 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00774716 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0077471D);  // 00774718 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0077471D add esp, 0x08
    Push(c, c.esi);  // 00774720 push esi
    Push(c, c.ebx);  // 00774721 push ebx
    c.esp = c.esp - 0xCu;  // 00774722 sub esp, 0x0C
    c.ecx = c.esp;  // 00774725 mov ecx, esp
    c.eax = c.esp + 0x2Cu;  // 00774727 lea eax, [esp+0x2C]
    W32(c.esp + 0x28u, c.esp);  // 0077472B mov [esp+0x28], esp
    Push(c, c.eax);  // 0077472F push eax
    W32(c.ecx, c.ebp);  // 00774730 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 00774732 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 00774735 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x0077473D);  // 00774738 call 0x0045C270
    CallAt(c, 0x00773860, 0x00774742);  // 0077473D call 0x00773860
    c.eax = R32(c.esp + 0x2Cu);  // 00774742 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x14u;  // 00774746 add esp, 0x14
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0077474B mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 00774753 jz 0x0077475E
        Push(c, c.eax);  // 00774755 push eax
        CallAt(c, 0x002F5E10, 0x0077475B);  // 00774756 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077475B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 0077475E mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00774762 pop edi
    c.esi = Pop(c);  // 00774763 pop esi
    c.ebp = Pop(c);  // 00774764 pop ebp
    W32(c.fs_base, c.ecx);  // 00774765 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077476C pop ebx
    c.esp = c.esp + 0x20u;  // 0077476D add esp, 0x20
    return Ret(c);  // 00774770 ret
}

// BroLvl_buchholz_WaitFramesLoop_77A330 (0077A330): calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitFrames, BroLvl_buchholz_EntFlagD4D42A1D, ScrField_D4D42A1D_BUCHHOLZ, Scr_WaitTill, ScriptString_Copy, BroLvl_buchholz_MuzzleFlashShot, Scr_Wait, BroLvl_buchholz_Flak88Fire, ScrVec_Call22B20; the script interface's 0x922188, 0x9221A4, 0x9228CC, 0x922210, 0x922B90, 0x922558; a loop
void BroLvl_buchholz_WaitFramesLoop_77A330(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0077A330 sub esp, 0x10
    Push(c, c.ebx);  // 0077A333 push ebx
    Push(c, c.ebp);  // 0077A334 push ebp
    Push(c, c.esi);  // 0077A335 push esi
    Push(c, c.edi);  // 0077A336 push edi
    c.edi = R32(c.esp + 0x24u);  // 0077A337 mov edi, [esp+0x24]
    Push(c, c.edi);  // 0077A33B push edi
    CallAt(c, 0x0011DB20, 0x0077A341);  // 0077A33C call 0x0011DB20
    c.esi = c.eax;  // 0077A341 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0077A343 add esp, 0x04
    if (c.esi == 0) {  // 0077A348 jnz 0x0077A34F
        c.esi = 0x922E94u;  // 0077A34A mov esi, 0x922E94
    }
    Push(c, 0xDC26B4C4u);  // 0077A34F push 0xDC26B4C4
    c.ecx = c.esi;  // 0077A354 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0077A35B);  // 0077A356 call 0x0011DB70
    if (c.eax == 0) {  // 0077A35D jnz 0x0077A379
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0077A35F mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x24u, uint8_t((c.eax & 0xFF)));  // 0077A364 mov byte ptr [esp+0x24], al
        c.ecx = R32(c.esp + 0x24u);  // 0077A368 mov ecx, [esp+0x24]
        Push(c, c.ecx);  // 0077A36C push ecx
        Push(c, 0xDC26B4C4u);  // 0077A36D push 0xDC26B4C4
        c.ecx = c.esi;  // 0077A372 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0077A379);  // 0077A374 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0077A583;  // 0077A37C jz 0x0077A583
    Push(c, 0x6730AE8u);  // 0077A382 push 0x6730AE8
    Push(c, c.edi);  // 0077A387 push edi
    CallAt(c, R32(0x922188u), 0x0077A38E);  // 0077A388 call [0x00922188]
    Push(c, 0xA79D83C5u);  // 0077A38E push 0xA79D83C5
    Push(c, c.edi);  // 0077A393 push edi
    CallAt(c, R32(0x922188u), 0x0077A39A);  // 0077A394 call [0x00922188]
    Push(c, 0xBC55CF1Eu);  // 0077A39A push 0xBC55CF1E
    Push(c, c.edi);  // 0077A39F push edi
    CallAt(c, R32(0x9221A4u), 0x0077A3A6);  // 0077A3A0 call [0x009221A4]
    Push(c, 0x0u);  // 0077A3A6 push 0x00
    CallAt(c, 0x0011E540, 0x0077A3AD);  // 0077A3A8 call 0x0011E540
    Push(c, 0xBC55CF1Eu);  // 0077A3AD push 0xBC55CF1E
    Push(c, c.edi);  // 0077A3B2 push edi
    CallAt(c, R32(0x922188u), 0x0077A3B9);  // 0077A3B3 call [0x00922188]
    c.esp = c.esp + 0x20u;  // 0077A3B9 add esp, 0x20
    c.eax = c.esp;  // 0077A3BC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0077A3BE mov [esp+0x28], esp
    c.esi = c.esp + 0x28u;  // 0077A3C2 lea esi, [esp+0x28]
    W32(c.eax, c.edi);  // 0077A3C6 mov [eax], edi
    CallAt(c, 0x00763580, 0x0077A3CD);  // 0077A3C8 call 0x00763580
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0077A3CD mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0077A3CF add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0077A3FC;  // 0077A3D4 jz 0x0077A3FC
    Push(c, c.ecx);  // 0077A3D6 push ecx
    c.eax = c.esp;  // 0077A3D7 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0077A3D9 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0077A3DD mov [eax], edi
    CallAt(c, 0x00763530, 0x0077A3E4);  // 0077A3DF call 0x00763530
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0077A3E4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0077A3E6 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0077A3FC;  // 0077A3EB jz 0x0077A3FC
    Push(c, 0xA79D83C5u);  // 0077A3ED push 0xA79D83C5
    Push(c, c.edi);  // 0077A3F2 push edi
    CallAt(c, R32(0x9221A4u), 0x0077A3F9);  // 0077A3F3 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0077A3F9 add esp, 0x08
loc_0077A3FC:
    c.xmm[0] = X86Xmm{};  // 0077A3FC xorps xmm0, xmm0
    c.esi = R32(c.esp + 0x28u);  // 0077A3FF mov esi, [esp+0x28]
    c.edx = c.esp + 0x14u;  // 0077A403 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077A407 push edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0077A408 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0077A40E movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 0077A414 movss xmm0, dword ptr [0x0083ECD8]
    Push(c, c.esi);  // 0077A41C push esi
    Push(c, c.edi);  // 0077A41D push edi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0077A41E movss [esp+0x28], xmm0
    CallAt(c, R32(0x9228CCu), 0x0077A42A);  // 0077A424 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 0077A42A add esp, 0x0C
    c.eax = 0x3D70A110u;  // 0077A42D mov eax, 0x3D70A110
    Push(c, c.eax);  // 0077A432 push eax
    Push(c, c.ecx);  // 0077A433 push ecx
    c.eax = c.esp;  // 0077A434 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0077A436 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 0077A43A mov [eax], edi
    CallAt(c, 0x0011E570, 0x0077A441);  // 0077A43C call 0x0011E570
    c.xmm[0] = X86Xmm{};  // 0077A441 xorps xmm0, xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0077A444 movss [esp+0x1C], xmm0
    c.ebp = R32(c.esp + 0x1Cu);  // 0077A44A mov ebp, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0077A44E movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 0077A454 movss xmm0, dword ptr [0x0083ECD8]
    c.ebx = R32(c.esp + 0x20u);  // 0077A45C mov ebx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0077A460 add esp, 0x08
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0077A463 movss [esp+0x1C], xmm0
    c.esp = c.esp;  // 0077A469 lea esp, [esp]
loc_0077A470:
    c.ecx = R32(c.esp + 0x1Cu);  // 0077A470 mov ecx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 0077A474 sub esp, 0x0C
    c.eax = c.esp;  // 0077A477 mov eax, esp
    W32(c.eax, c.ebp);  // 0077A479 mov [eax], ebp
    Push(c, c.ecx);  // 0077A47B push ecx
    W32(c.eax + 0x4u, c.ebx);  // 0077A47C mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ecx);  // 0077A47F mov [eax+0x08], ecx
    c.ecx = c.esp;  // 0077A482 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0077A484 mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 0077A488 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0077A492);  // 0077A48D call 0x0011D5E0
    Push(c, c.ecx);  // 0077A492 push ecx
    c.eax = c.esp;  // 0077A493 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0077A495 mov [esp+0x24], esp
    Push(c, c.ecx);  // 0077A499 push ecx
    W32(c.eax, c.esi);  // 0077A49A mov [eax], esi
    c.eax = c.esp;  // 0077A49C mov eax, esp
    c.edx = c.esp + 0x3Cu;  // 0077A49E lea edx, [esp+0x3C]
    W32(c.esp + 0x28u, c.esp);  // 0077A4A2 mov [esp+0x28], esp
    Push(c, c.edx);  // 0077A4A6 push edx
    W32(c.eax, c.edi);  // 0077A4A7 mov [eax], edi
    CallAt(c, 0x00761410, 0x0077A4AE);  // 0077A4A9 call 0x00761410
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0077A4AE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 0077A4B0 add esp, 0x1C
    if ((c.ecx & 0xFF) == 0) {  // 0077A4B5 jnz 0x0077A4C6
        Push(c, 0x3E4CCCCDu);  // 0077A4B7 push 0x3E4CCCCD
        CallAt(c, 0x0011E4F0, 0x0077A4C1);  // 0077A4BC call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0077A4C1 add esp, 0x04
        goto loc_0077A470;  // 0077A4C4 jmp 0x0077A470
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 0077A4C6 mov ecx, [esp+0x2C]
    if (c.ecx == R32(0x922EB4u)) goto loc_0077A4F6;  // 0077A4D0 jz 0x0077A4F6
    c.eax = R32(0x922078u);  // 0077A4D2 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077A4D9 jz 0x0077A4E0
        c.eax = c.eax + 0x4u;  // 0077A4DB add eax, 0x04
        goto loc_0077A4E2;  // 0077A4DE jmp 0x0077A4E2
    }
    c.eax = 0u;  // 0077A4E0 xor eax, eax
loc_0077A4E2:
    c.eax = R32(c.eax);  // 0077A4E2 mov eax, [eax]
    Push(c, c.ecx);  // 0077A4E4 push ecx
    Push(c, c.ecx);  // 0077A4E5 push ecx
    c.ecx = c.esp;  // 0077A4E6 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0077A4E8 mov [esp+0x2C], esp
    W32(c.ecx, c.eax);  // 0077A4EC mov [ecx], eax
    CallAt(c, 0x0011E570, 0x0077A4F3);  // 0077A4EE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0077A4F3 add esp, 0x08
loc_0077A4F6:
    Push(c, c.ecx);  // 0077A4F6 push ecx
    W32(c.esp + 0x28u, c.esp);  // 0077A4F7 mov [esp+0x28], esp
    c.eax = c.esp;  // 0077A4FB mov eax, esp
    Push(c, c.ecx);  // 0077A4FD push ecx
    W32(c.eax, c.esi);  // 0077A4FE mov [eax], esi
    c.eax = c.esp;  // 0077A500 mov eax, esp
    c.ecx = c.esp + 0x2Cu;  // 0077A502 lea ecx, [esp+0x2C]
    W32(c.esp + 0x2Cu, c.esp);  // 0077A506 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0077A50A push ecx
    W32(c.eax, c.edi);  // 0077A50B mov [eax], edi
    CallAt(c, 0x007798D0, 0x0077A512);  // 0077A50D call 0x007798D0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 0077A512 mov al, byte ptr [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 0077A516 add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_0077A55D;  // 0077A51B jz 0x0077A55D
    Push(c, c.esi);  // 0077A51D push esi
    CallAt(c, R32(0x922210u), 0x0077A524);  // 0077A51E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0077A524 add esp, 0x04
    if (c.eax == 0) goto loc_0077A55D;  // 0077A529 jz 0x0077A55D
    Push(c, c.esi);  // 0077A52B push esi
    CallAt(c, R32(0x922B90u), 0x0077A532);  // 0077A52C call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 0077A532 add esp, 0x04
    c.edx = c.esp + 0x14u;  // 0077A535 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077A539 push edx
    c.ecx = c.esp + 0x2Cu;  // 0077A53A lea ecx, [esp+0x2C]
    c.ebx = c.eax;  // 0077A53E mov ebx, eax
    CallAt(c, 0x00119DA0, 0x0077A545);  // 0077A540 call 0x00119DA0
    Push(c, c.eax);  // 0077A545 push eax
    c.eax = c.ebx + c.ebx * 1;  // 0077A546 lea eax, [ebx+ebx*1]
    Push(c, c.ecx);  // 0077A549 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0077A54A cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0077A54E movss [esp], xmm0
    Push(c, c.esi);  // 0077A553 push esi
    CallAt(c, R32(0x922558u), 0x0077A55A);  // 0077A554 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 0077A55A add esp, 0x0C
loc_0077A55D:
    Push(c, 0x2F89DFA3u);  // 0077A55D push 0x2F89DFA3
    Push(c, c.edi);  // 0077A562 push edi
    CallAt(c, R32(0x9221A4u), 0x0077A569);  // 0077A563 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0077A569 add esp, 0x08
    c.eax = 0x6EE43305u;  // 0077A56C mov eax, 0x6EE43305
    Push(c, c.eax);  // 0077A571 push eax
    Push(c, c.ecx);  // 0077A572 push ecx
    c.eax = c.esp;  // 0077A573 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0077A575 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 0077A579 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0077A580);  // 0077A57B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0077A580 add esp, 0x08
loc_0077A583:
    c.edi = Pop(c);  // 0077A583 pop edi
    c.esi = Pop(c);  // 0077A584 pop esi
    c.ebp = Pop(c);  // 0077A585 pop ebp
    c.ebx = Pop(c);  // 0077A586 pop ebx
    c.esp = c.esp + 0x10u;  // 0077A587 add esp, 0x10
    return Ret(c);  // 0077A58A ret
}

// BroLvl_buchholz_Event9P47Flyby_Wait_77A7A0 (0077A7A0): the texts targetname, p47_path_start, buchholz_vehicles, p47, v_p47, noturrets, P47_By_1, event9_flak1; calls ScriptString_FromText, ScriptString_Release, ScriptString_SetText, ScriptString_Copy, BroScr_PlaneSpawnWingTurrets_P47, Scr_Wait, BroLvl_buchholz_GetEntArrayFirst, Scr_StartThread_ent_ent_vec_LIBEATOR; the script interface's 0x9221D0, 0x922494, 0x922AF8, 0x922AF0, 0x9222FC, 0x922C2C, 0x92287C, 0x922880, 0x9221DC; an SEH frame
void BroLvl_buchholz_Event9P47Flyby_Wait_77A7A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0077A7A0 push 0xFFFFFFFF
    Push(c, 0x368CD2u);  // 0077A7A2 push 0x368CD2
    c.eax = R32(c.fs_base);  // 0077A7A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077A7AD push eax
    W32(c.fs_base, c.esp);  // 0077A7AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0077A7B5 sub esp, 0x40
    Push(c, c.esi);  // 0077A7B8 push esi
    Push(c, c.edi);  // 0077A7B9 push edi
    Push(c, 0x82DDA8u);  // 0077A7BA push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0077A7BF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0077A7C8);  // 0077A7C3 call 0x0011EB50
    Push(c, 0x8211BCu);  // 0077A7C8 push 0x8211BC
    c.ecx = c.esp + 0x10u;  // 0077A7CD lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0x0u);  // 0077A7D1 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011EB50, 0x0077A7DE);  // 0077A7D9 call 0x0011EB50
    Push(c, 0x0u);  // 0077A7DE push 0x00
    Push(c, 0x0u);  // 0077A7E0 push 0x00
    c.eax = c.esp + 0x18u;  // 0077A7E2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0077A7E6 push eax
    c.ecx = c.esp + 0x18u;  // 0077A7E7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0077A7EB push ecx
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 0077A7EC mov byte ptr [esp+0x60], 0x01
    CallAt(c, R32(0x9221D0u), 0x0077A7F7);  // 0077A7F1 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0077A7F7 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0077A7FA lea ecx, [esp+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 0077A7FE mov [esp+0x08], eax
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 0077A802 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x0077A80C);  // 0077A807 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 0077A80C or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 0077A80F lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 0077A813 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0077A81C);  // 0077A817 call 0x0011D640
    Push(c, 0x8211A8u);  // 0077A81C push 0x8211A8
    c.ecx = c.esp + 0x14u;  // 0077A821 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0077A82A);  // 0077A825 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0077A82A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0077A82E push edx
    W32(c.esp + 0x54u, 0x2u);  // 0077A82F mov dword ptr [esp+0x54], 0x02
    CallAt(c, R32(0x922494u), 0x0077A83D);  // 0077A837 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 0077A83D add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0077A840 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0077A844 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 0077A846 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0077A84F);  // 0077A84A call 0x0011D640
    c.ecx = R32(0x922078u);  // 0077A84F mov ecx, [0x00922078]
    Push(c, 0x8211A8u);  // 0077A855 push 0x8211A8
    c.ecx = c.ecx + 0x480u;  // 0077A85A add ecx, 0x480
    CallAt(c, 0x0011DD20, 0x0077A865);  // 0077A860 call 0x0011DD20
    Push(c, 0x7F82B4u);  // 0077A865 push 0x7F82B4
    c.ecx = c.esp + 0x18u;  // 0077A86A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0077A873);  // 0077A86E call 0x0011EB50
    Push(c, 0x7F82B4u);  // 0077A873 push 0x7F82B4
    c.ecx = c.esp + 0x10u;  // 0077A878 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0x3u);  // 0077A87C mov dword ptr [esp+0x54], 0x03
    CallAt(c, 0x0011EB50, 0x0077A889);  // 0077A884 call 0x0011EB50
    Push(c, 0x7F82ACu);  // 0077A889 push 0x7F82AC
    c.ecx = c.esp + 0x14u;  // 0077A88E lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 0077A892 mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011EB50, 0x0077A89C);  // 0077A897 call 0x0011EB50
    c.eax = R32(c.esp + 0x8u);  // 0077A89C mov eax, [esp+0x08]
    Push(c, c.eax);  // 0077A8A0 push eax
    c.ecx = c.esp + 0x34u;  // 0077A8A1 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0077A8A5 push ecx
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 0077A8A6 mov byte ptr [esp+0x58], 0x05
    CallAt(c, R32(0x922AF8u), 0x0077A8B1);  // 0077A8AB call [0x00922AF8]
    c.edx = R32(c.eax);  // 0077A8B1 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0077A8B3 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 0077A8B7 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0077A8BA mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 0077A8BE mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0077A8C1 mov eax, [esp+0x10]
    Push(c, c.eax);  // 0077A8C5 push eax
    c.ecx = c.esp + 0x48u;  // 0077A8C6 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0077A8CA push ecx
    W32(c.esp + 0x30u, c.edx);  // 0077A8CB mov [esp+0x30], edx
    CallAt(c, R32(0x922AF0u), 0x0077A8D5);  // 0077A8CF call [0x00922AF0]
    c.edx = R32(c.eax);  // 0077A8D5 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 0077A8D7 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0077A8DB mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0077A8DE mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 0077A8E2 mov edx, [eax+0x08]
    Push(c, c.esi);  // 0077A8E5 push esi
    c.eax = c.esp + 0x2Cu;  // 0077A8E6 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0077A8EA push eax
    c.ecx = c.esp + 0x3Cu;  // 0077A8EB lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0077A8EF push ecx
    W32(c.esp + 0x48u, c.edx);  // 0077A8F0 mov [esp+0x48], edx
    c.edx = c.esp + 0x30u;  // 0077A8F4 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0077A8F8 push edx
    c.eax = c.esp + 0x2Cu;  // 0077A8F9 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0077A8FD push eax
    c.ecx = c.esp + 0x34u;  // 0077A8FE lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0077A902 push ecx
    CallAt(c, R32(0x9222FCu), 0x0077A909);  // 0077A903 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 0077A909 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0077A90C lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0077A910 mov esi, eax
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 0077A912 mov byte ptr [esp+0x50], 0x04
    CallAt(c, 0x0011D640, 0x0077A91C);  // 0077A917 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0077A91C lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 0077A920 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x0077A92A);  // 0077A925 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0077A92A lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.edi);  // 0077A92E mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0077A937);  // 0077A932 call 0x0011D640
    Push(c, 0x7F60B4u);  // 0077A937 push 0x7F60B4
    c.ecx = c.esp + 0x18u;  // 0077A93C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0077A945);  // 0077A940 call 0x0011EB50
    Push(c, c.ecx);  // 0077A945 push ecx
    c.edx = c.esp + 0x18u;  // 0077A946 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0077A94A mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0077A94C mov [esp+0x14], esp
    Push(c, c.edx);  // 0077A950 push edx
    W32(c.esp + 0x58u, 0x6u);  // 0077A951 mov dword ptr [esp+0x58], 0x06
    CallAt(c, 0x0011D5E0, 0x0077A95E);  // 0077A959 call 0x0011D5E0
    Push(c, c.esi);  // 0077A95E push esi
    CallAt(c, R32(0x922C2Cu), 0x0077A965);  // 0077A95F call [0x00922C2C]
    c.esp = c.esp + 0x8u;  // 0077A965 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0077A968 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.edi);  // 0077A96C mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0077A975);  // 0077A970 call 0x0011D640
    Push(c, c.ecx);  // 0077A975 push ecx
    c.eax = c.esp;  // 0077A976 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0077A978 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0077A97C push ecx
    W32(c.eax, 0x0u);  // 0077A97D mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0077A983 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0077A985 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0077A989 mov [eax], esi
    CallAt(c, 0x00155E50, 0x0077A990);  // 0077A98B call 0x00155E50
    c.eax = c.esp + 0x10u;  // 0077A990 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077A994 push eax
    Push(c, c.esi);  // 0077A995 push esi
    CallAt(c, R32(0x92287Cu), 0x0077A99C);  // 0077A996 call [0x0092287C]
    Push(c, c.esi);  // 0077A99C push esi
    CallAt(c, R32(0x922880u), 0x0077A9A3);  // 0077A99D call [0x00922880]
    c.esp = c.esp + 0x14u;  // 0077A9A3 add esp, 0x14
    Push(c, 0x8141C0u);  // 0077A9A6 push 0x8141C0
    c.ecx = c.esp + 0x18u;  // 0077A9AB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0077A9B4);  // 0077A9AF call 0x0011EB50
    Push(c, 0x0u);  // 0077A9B4 push 0x00
    Push(c, 0x0u);  // 0077A9B6 push 0x00
    Push(c, 0x0u);  // 0077A9B8 push 0x00
    c.ecx = c.esp + 0x20u;  // 0077A9BA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0077A9BE push ecx
    Push(c, c.esi);  // 0077A9BF push esi
    W32(c.esp + 0x64u, 0x7u);  // 0077A9C0 mov dword ptr [esp+0x64], 0x07
    CallAt(c, R32(0x9221DCu), 0x0077A9CE);  // 0077A9C8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0077A9CE add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0077A9D1 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.edi);  // 0077A9D5 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0077A9DE);  // 0077A9D9 call 0x0011D640
    Push(c, 0x40A00000u);  // 0077A9DE push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0077A9E8);  // 0077A9E3 call 0x0011E4F0
    c.xmm[0] = X86Xmm{};  // 0077A9E8 xorps xmm0, xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0077A9EB movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0077A9F1 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83EB3Cu));  // 0077A9F7 movss xmm0, dword ptr [0x0083EB3C]
    c.esp = c.esp + 0x4u;  // 0077A9FF add esp, 0x04
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0077AA02 movss [esp+0x2C], xmm0
    c.eax = R32(0x922078u);  // 0077AA08 mov eax, [0x00922078]
    c.edx = c.esp + 0x24u;  // 0077AA0D lea edx, [esp+0x24]
    Push(c, c.edx);  // 0077AA11 push edx
    c.eax = c.eax + 0x6ECu;  // 0077AA12 add eax, 0x6EC
    Push(c, c.eax);  // 0077AA17 push eax
    Push(c, c.ecx);  // 0077AA18 push ecx
    W32(c.esp + 0x20u, c.esp);  // 0077AA19 mov [esp+0x20], esp
    c.esi = c.esp;  // 0077AA1D mov esi, esp
    Push(c, c.ecx);  // 0077AA1F push ecx
    c.ecx = c.esp;  // 0077AA20 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0077AA22 mov [esp+0x24], esp
    Push(c, 0x821198u);  // 0077AA26 push 0x821198
    CallAt(c, 0x0011EB50, 0x0077AA30);  // 0077AA2B call 0x0011EB50
    Push(c, c.esi);  // 0077AA30 push esi
    CallAt(c, 0x00764E40, 0x0077AA36);  // 0077AA31 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 0077AA36 add esp, 0x08
    Push(c, 0x77A050u);  // 0077AA39 push 0x77A050
    Push(c, 0x0u);  // 0077AA3E push 0x00
    Push(c, 0x0u);  // 0077AA40 push 0x00
    Push(c, 0x0u);  // 0077AA42 push 0x00
    Push(c, 0x0u);  // 0077AA44 push 0x00
    CallAt(c, 0x005B4860, 0x0077AA4B);  // 0077AA46 call 0x005B4860
    c.ecx = R32(c.esp + 0x68u);  // 0077AA4B mov ecx, [esp+0x68]
    c.esp = c.esp + 0x20u;  // 0077AA4F add esp, 0x20
    c.edi = Pop(c);  // 0077AA52 pop edi
    W32(c.fs_base, c.ecx);  // 0077AA53 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0077AA5A pop esi
    c.esp = c.esp + 0x4Cu;  // 0077AA5B add esp, 0x4C
    return Ret(c);  // 0077AA5E ret
}

// BroLvl_buchholz_SpawnPathFollowers_RunOnLoop_77E8F0 (0077E8F0): calls Scr_GetArgStrings, Scr_HashScriptString, ScrRecord_Construct, BroLvl_buchholz_HashMapFindRecord, HashMap_CopyFrom_BUCHHOLZ, BroLvl_buchholz_HashMapDeleteB, DynArray_Resize, BroLvl_buchholz_SpawnAndFollowPath, DynArray_PushBack, Scr_StartThread_ent_str_f_PROLOGUE, PtrVector_Assign_PROLOGUE_45C270, Scr_Free, ScriptString_Release; the script interface's 0x922214; a loop; an SEH frame
void BroLvl_buchholz_SpawnPathFollowers_RunOnLoop_77E8F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0077E8F0 push 0xFFFFFFFF
    Push(c, 0x368EDAu);  // 0077E8F2 push 0x368EDA
    c.eax = R32(c.fs_base);  // 0077E8F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077E8FD push eax
    W32(c.fs_base, c.esp);  // 0077E8FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x84u;  // 0077E905 sub esp, 0x84
    Push(c, c.ebx);  // 0077E90B push ebx
    Push(c, c.ebp);  // 0077E90C push ebp
    Push(c, c.esi);  // 0077E90D push esi
    c.ebx = 0u;  // 0077E90E xor ebx, ebx
    Push(c, c.edi);  // 0077E910 push edi
    W32(c.esp + 0x34u, c.ebx);  // 0077E911 mov [esp+0x34], ebx
    W32(c.esp + 0x9Cu, 0x1u);  // 0077E915 mov dword ptr [esp+0x9C], 0x01
    W32(c.esp + 0x18u, c.ebx);  // 0077E920 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0077E924 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0077E928 mov [esp+0x20], ebx
    Push(c, c.ebx);  // 0077E92C push ebx
    c.ecx = c.esp + 0x1Cu;  // 0077E92D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077E931 push ecx
    c.eax = 0x2D36ED4Eu;  // 0077E932 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0077E937 push eax
    c.edx = c.esp + 0xB4u;  // 0077E938 lea edx, [esp+0xB4]
    Push(c, c.edx);  // 0077E93F push edx
    W8(c.esp + 0xACu, uint8_t(0x2u));  // 0077E940 mov byte ptr [esp+0xAC], 0x02
    CallAt(c, 0x0011F5D0, 0x0077E94D);  // 0077E948 call 0x0011F5D0
    c.eax = c.esp + 0xB8u;  // 0077E94D lea eax, [esp+0xB8]
    Push(c, c.eax);  // 0077E954 push eax
    c.ecx = c.esp + 0x28u;  // 0077E955 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0077E959 push ecx
    CallAt(c, 0x0011D8B0, 0x0077E95F);  // 0077E95A call 0x0011D8B0
    c.edi = R32(c.esp + 0x38u);  // 0077E95F mov edi, [esp+0x38]
    c.ebp = R32(c.esp + 0xC4u);  // 0077E963 mov ebp, [esp+0xC4]
    c.eax = 0u;  // 0077E96A xor eax, eax
    c.esp = c.esp + 0x18u;  // 0077E96C add esp, 0x18
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 0077E971 setnle al
    if (c.eax != c.ebx) {  // 0077E976 jz 0x0077EA42
        c.ecx = c.esp + 0x38u;  // 0077E97C lea ecx, [esp+0x38]
        CallAt(c, 0x0011D2D0, 0x0077E985);  // 0077E980 call 0x0011D2D0
        c.ecx = R32(0x922078u);  // 0077E985 mov ecx, [0x00922078]
        c.edx = c.esp + 0x14u;  // 0077E98B lea edx, [esp+0x14]
        Push(c, c.edx);  // 0077E98F push edx
        c.ecx = c.ecx + 0x938u;  // 0077E990 add ecx, 0x938
        W8(c.esp + 0xA0u, uint8_t(0x3u));  // 0077E996 mov byte ptr [esp+0xA0], 0x03
        W32(c.esp + 0x44u, c.ebp);  // 0077E99E mov [esp+0x44], ebp
        CallAt(c, 0x0078E420, 0x0077E9A7);  // 0077E9A2 call 0x0078E420
        c.eax = c.eax + 0xCu;  // 0077E9A7 add eax, 0x0C
        c.ecx = c.esp + 0x44u;  // 0077E9AA lea ecx, [esp+0x44]
        if (c.ecx != c.eax) {  // 0077E9B0 jz 0x0077E9B8
            Push(c, c.eax);  // 0077E9B2 push eax
            CallAt(c, 0x0078C7A0, 0x0077E9B8);  // 0077E9B3 call 0x0078C7A0
        }
        c.ecx = R32(0x922078u);  // 0077E9B8 mov ecx, [0x00922078]
        c.edx = c.esp + 0x14u;  // 0077E9BE lea edx, [esp+0x14]
        Push(c, c.edx);  // 0077E9C2 push edx
        c.ecx = c.ecx + 0x938u;  // 0077E9C3 add ecx, 0x938
        CallAt(c, 0x0078E420, 0x0077E9CE);  // 0077E9C9 call 0x0078E420
        c.eax = c.eax + 0x34u;  // 0077E9CE add eax, 0x34
        c.ecx = c.esp + 0x6Cu;  // 0077E9D1 lea ecx, [esp+0x6C]
        if (c.ecx != c.eax) {  // 0077E9D7 jz 0x0077E9DF
            Push(c, c.eax);  // 0077E9D9 push eax
            CallAt(c, 0x0078C7A0, 0x0077E9DF);  // 0077E9DA call 0x0078C7A0
        }
        c.ecx = R32(0x922078u);  // 0077E9DF mov ecx, [0x00922078]
        c.edx = c.esp + 0x14u;  // 0077E9E5 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0077E9E9 push edx
        c.ecx = c.ecx + 0x938u;  // 0077E9EA add ecx, 0x938
        CallAt(c, 0x0078E420, 0x0077E9F5);  // 0077E9F0 call 0x0078E420
        c.esi = c.eax;  // 0077E9F5 mov esi, eax
        c.eax = R32(c.esp + 0x38u);  // 0077E9F7 mov eax, [esp+0x38]
        W32(c.esi, c.eax);  // 0077E9FB mov [esi], eax
        c.ecx = R32(c.esp + 0x3Cu);  // 0077E9FD mov ecx, [esp+0x3C]
        W32(c.esi + 0x4u, c.ecx);  // 0077EA01 mov [esi+0x04], ecx
        c.edx = R32(c.esp + 0x40u);  // 0077EA04 mov edx, [esp+0x40]
        c.ecx = c.esi + 0xCu;  // 0077EA08 lea ecx, [esi+0x0C]
        c.eax = c.esp + 0x44u;  // 0077EA0B lea eax, [esp+0x44]
        ua = c.ecx; ub = c.eax;
        W32(c.esi + 0x8u, c.edx);  // 0077EA11 mov [esi+0x08], edx
        if (ua != ub) {  // 0077EA14 jz 0x0077EA1E
            c.edx = c.eax;  // 0077EA16 mov edx, eax
            Push(c, c.edx);  // 0077EA18 push edx
            CallAt(c, 0x0078C7A0, 0x0077EA1E);  // 0077EA19 call 0x0078C7A0
        }
        c.ecx = c.esi + 0x34u;  // 0077EA1E lea ecx, [esi+0x34]
        c.eax = c.esp + 0x6Cu;  // 0077EA21 lea eax, [esp+0x6C]
        if (c.ecx != c.eax) {  // 0077EA27 jz 0x0077EA31
            c.edx = c.eax;  // 0077EA29 mov edx, eax
            Push(c, c.edx);  // 0077EA2B push edx
            CallAt(c, 0x0078C7A0, 0x0077EA31);  // 0077EA2C call 0x0078C7A0
        }
        c.ecx = c.esp + 0x38u;  // 0077EA31 lea ecx, [esp+0x38]
        W8(c.esp + 0x9Cu, uint8_t(0x2u));  // 0077EA35 mov byte ptr [esp+0x9C], 0x02
        CallAt(c, 0x0078C060, 0x0077EA42);  // 0077EA3D call 0x0078C060
    }
    W32(c.esp + 0x28u, c.ebx);  // 0077EA42 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0077EA46 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 0077EA4A mov [esp+0x30], ebx
    c.eax = 0u;  // 0077EA4E xor eax, eax
    c.esi = 0u;  // 0077EA50 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 0077EA54 setnle al
    W8(c.esp + 0x9Cu, uint8_t(0x4u));  // 0077EA57 mov byte ptr [esp+0x9C], 0x04
    if (c.eax == c.ebx) goto loc_0077EAD1;  // 0077EA61 jz 0x0077EAD1
loc_0077EA63:
    if (c.esi < R32(c.esp + 0x20u)) {  // 0077EA67 jnb 0x0077EA72
        c.eax = R32(c.esp + 0x18u);  // 0077EA69 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 0077EA6D lea eax, [eax+esi*4]
        goto loc_0077EA8A;  // 0077EA70 jmp 0x0077EA8A
    }
    c.eax = c.esi + 0x1u;  // 0077EA72 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0077EA75 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0077EA78 push ecx
    Push(c, c.eax);  // 0077EA79 push eax
    c.ecx = c.esp + 0x20u;  // 0077EA7A lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0077EA83);  // 0077EA7E call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0077EA83 mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 0077EA87 lea eax, [edx+esi*4]
loc_0077EA8A:
    c.eax = R32(c.eax);  // 0077EA8A mov eax, [eax]
    Push(c, c.ebp);  // 0077EA8C push ebp
    Push(c, c.ecx);  // 0077EA8D push ecx
    c.ecx = c.esp;  // 0077EA8E mov ecx, esp
    W32(c.ecx, c.eax);  // 0077EA90 mov [ecx], eax
    c.ecx = R32(c.esp + 0x1Cu);  // 0077EA92 mov ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.esp);  // 0077EA96 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0077EA9A push ecx
    c.edx = c.esp + 0x1Cu;  // 0077EA9B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0077EA9F push edx
    CallAt(c, 0x0077D970, 0x0077EAA5);  // 0077EAA0 call 0x0077D970
    c.eax = R32(c.esp + 0x20u);  // 0077EAA5 mov eax, [esp+0x20]
    Push(c, c.eax);  // 0077EAA9 push eax
    CallAt(c, R32(0x922214u), 0x0077EAB0);  // 0077EAAA call [0x00922214]
    c.esp = c.esp + 0x14u;  // 0077EAB0 add esp, 0x14
    if (c.eax != 0) {  // 0077EAB5 jz 0x0077EAC5
        c.ecx = c.esp + 0x10u;  // 0077EAB7 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0077EABB push ecx
        c.ecx = c.esp + 0x2Cu;  // 0077EABC lea ecx, [esp+0x2C]
        CallAt(c, 0x00015B50, 0x0077EAC5);  // 0077EAC0 call 0x00015B50
    }
    c.esi = c.esi + 1u;  // 0077EAC5 inc esi
    c.eax = 0u;  // 0077EAC6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 0077EACA setl al
    if (c.eax != c.ebx) goto loc_0077EA63;  // 0077EACF jnz 0x0077EA63
loc_0077EAD1:
    c.edx = R32(c.esp + 0xB0u);  // 0077EAD1 mov edx, [esp+0xB0]
    W32(c.esp + 0x10u, c.edx);  // 0077EAD8 mov [esp+0x10], edx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0077EADC movss xmm0, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0077EAE9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0077EB2B;  // 0077EAED jnp 0x0077EB2B
    c.eax = R32(0x922078u);  // 0077EAEF mov eax, [0x00922078]
    if (c.eax != c.ebx) {  // 0077EAF6 jz 0x0077EAFD
        c.eax = c.eax + 0x4u;  // 0077EAF8 add eax, 0x04
        goto loc_0077EAFF;  // 0077EAFB jmp 0x0077EAFF
    }
    c.eax = 0u;  // 0077EAFD xor eax, eax
loc_0077EAFF:
    c.eax = R32(c.eax);  // 0077EAFF mov eax, [eax]
    c.ecx = c.esp + 0xB0u;  // 0077EB01 lea ecx, [esp+0xB0]
    Push(c, c.ecx);  // 0077EB08 push ecx
    c.edx = c.esp + 0xACu;  // 0077EB09 lea edx, [esp+0xAC]
    Push(c, c.edx);  // 0077EB10 push edx
    Push(c, c.ecx);  // 0077EB11 push ecx
    c.ecx = c.esp;  // 0077EB12 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0077EB14 mov [esp+0x30], esp
    Push(c, 0x77DE70u);  // 0077EB18 push 0x77DE70
    Push(c, c.ebx);  // 0077EB1D push ebx
    Push(c, c.ebx);  // 0077EB1E push ebx
    Push(c, c.ebx);  // 0077EB1F push ebx
    Push(c, c.ebx);  // 0077EB20 push ebx
    W32(c.ecx, c.eax);  // 0077EB21 mov [ecx], eax
    CallAt(c, 0x0045AC20, 0x0077EB28);  // 0077EB23 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 0077EB28 add esp, 0x20
loc_0077EB2B:
    c.esi = R32(c.esp + 0xA4u);  // 0077EB2B mov esi, [esp+0xA4]
    c.ecx = c.esp + 0x28u;  // 0077EB32 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0077EB36 push ecx
    c.ecx = c.esi;  // 0077EB37 mov ecx, esi
    W32(c.esi, c.ebx);  // 0077EB39 mov [esi], ebx
    W32(c.esi + 0x4u, c.ebx);  // 0077EB3B mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.ebx);  // 0077EB3E mov [esi+0x08], ebx
    CallAt(c, 0x0045C270, 0x0077EB46);  // 0077EB41 call 0x0045C270
    c.eax = R32(c.esp + 0x28u);  // 0077EB46 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0x1u);  // 0077EB4C mov dword ptr [esp+0x34], 0x01
    W8(c.esp + 0x9Cu, uint8_t(0x2u));  // 0077EB54 mov byte ptr [esp+0x9C], 0x02
    if (ua != ub) {  // 0077EB5C jz 0x0077EB67
        Push(c, c.eax);  // 0077EB5E push eax
        CallAt(c, 0x002F5E10, 0x0077EB64);  // 0077EB5F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077EB64 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 0077EB67 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x9Cu, uint8_t(0x1u));  // 0077EB6D mov byte ptr [esp+0x9C], 0x01
    if (ua != ub) {  // 0077EB75 jz 0x0077EB80
        Push(c, c.eax);  // 0077EB77 push eax
        CallAt(c, 0x002F5E10, 0x0077EB7D);  // 0077EB78 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077EB7D add esp, 0x04
    }
    c.ecx = c.esp + 0xA8u;  // 0077EB80 lea ecx, [esp+0xA8]
    W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 0077EB87 mov byte ptr [esp+0x9C], bl
    CallAt(c, 0x0011D640, 0x0077EB93);  // 0077EB8E call 0x0011D640
    c.ecx = R32(c.esp + 0x94u);  // 0077EB93 mov ecx, [esp+0x94]
    c.edi = Pop(c);  // 0077EB9A pop edi
    c.eax = c.esi;  // 0077EB9B mov eax, esi
    c.esi = Pop(c);  // 0077EB9D pop esi
    c.ebp = Pop(c);  // 0077EB9E pop ebp
    W32(c.fs_base, c.ecx);  // 0077EB9F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0077EBA6 pop ebx
    c.esp = c.esp + 0x90u;  // 0077EBA7 add esp, 0x90
    return Ret(c);  // 0077EBAD ret
}

// BroLvl_buchholz_Event11Start_WaitTill_7816B0 (007816B0): a piece of BroLvl_buchholz_Event11Start (+0x1F0); the texts ev2_blow_mg42_target, lookat_event2_mg42_guy, ev2_blow_mg42_throw_target, Bip01 Neck; calls Scr_WaitTill, BroLvl_buchholz_RunOn_77FE90, Scr_Wait, ScriptString_FromText, BroLvl_buchholz_GetEntArrayFirst, Scr_WaitTillTimeout, BroLvl_buchholz_ShermanFireAtTarget, BroScr_Exploder, ScriptString_Release, Mission_Call128430_EntPos; the script interface's 0x92255C, 0x9228CC, 0x92261C, 0x922B20, 0x9221A4, 0x9228D0; an SEH frame
void BroLvl_buchholz_Event11Start_WaitTill_7816B0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007816B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007816B6 push 0xFFFFFFFF
    Push(c, 0x3690F9u);  // 007816B8 push 0x3690F9
    Push(c, c.eax);  // 007816BD push eax
    c.eax = R32(0x922078u);  // 007816BE mov eax, [0x00922078]
    W32(c.fs_base, c.esp);  // 007816C3 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x90Du)));  // 007816CA mov cl, byte ptr [eax+0x90D]
    c.esp = c.esp - 0x3Cu;  // 007816D0 sub esp, 0x3C
    ua = (c.ecx & 0xFF);
    Push(c, c.esi);  // 007816D5 push esi
    Push(c, c.edi);  // 007816D6 push edi
    if (ua == 0) {  // 007816D7 jnz 0x007816F8
        c.eax = R32(c.eax + 0x4u);  // 007816D9 mov eax, [eax+0x04]
        c.ecx = 0xABBC237Fu;  // 007816DC mov ecx, 0xABBC237F
        Push(c, c.ecx);  // 007816E1 push ecx
        Push(c, c.ecx);  // 007816E2 push ecx
        c.ecx = c.esp;  // 007816E3 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 007816E5 mov [esp+0x14], esp
        W32(c.ecx, c.eax);  // 007816E9 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x007816F0);  // 007816EB call 0x0011E570
        c.eax = R32(0x922078u);  // 007816F0 mov eax, [0x00922078]
        c.esp = c.esp + 0x8u;  // 007816F5 add esp, 0x08
    }
    if (c.eax != 0) {  // 007816FA jz 0x00781701
        c.ecx = c.eax + 0x4u;  // 007816FC lea ecx, [eax+0x04]
        goto loc_00781703;  // 007816FF jmp 0x00781703
    }
    c.ecx = 0u;  // 00781701 xor ecx, ecx
loc_00781703:
    Push(c, c.ecx);  // 00781703 push ecx
    c.ecx = R32(c.ecx);  // 00781704 mov ecx, [ecx]
    c.eax = c.esp;  // 00781706 mov eax, esp
    c.edx = c.esp + 0x10u;  // 00781708 lea edx, [esp+0x10]
    W32(c.esp + 0x10u, c.esp);  // 0078170C mov [esp+0x10], esp
    Push(c, c.edx);  // 00781710 push edx
    W32(c.eax, c.ecx);  // 00781711 mov [eax], ecx
    CallAt(c, 0x0077FE90, 0x00781718);  // 00781713 call 0x0077FE90
    c.esi = R32(c.esp + 0x14u);  // 00781718 mov esi, [esp+0x14]
    Push(c, 0x0u);  // 0078171C push 0x00
    Push(c, c.esi);  // 0078171E push esi
    CallAt(c, R32(0x92255Cu), 0x00781725);  // 0078171F call [0x0092255C]
    Push(c, 0x40800000u);  // 00781725 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0078172F);  // 0078172A call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 0078172F add esp, 0x10
    c.ecx = c.esp;  // 00781732 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00781734 mov [esp+0x10], esp
    Push(c, 0x821AA0u);  // 00781738 push 0x821AA0
    CallAt(c, 0x0011EB50, 0x00781742);  // 0078173D call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00781742 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00781746 push eax
    CallAt(c, 0x00764E40, 0x0078174C);  // 00781747 call 0x00764E40
    c.xmm[0] = X86Xmm{};  // 0078174C xorps xmm0, xmm0
    c.ecx = R32(0x922078u);  // 0078174F mov ecx, [0x00922078]
    c.edi = R32(c.esp + 0x14u);  // 00781755 mov edi, [esp+0x14]
    c.edx = c.esp + 0x34u;  // 00781759 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0078175D push edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0078175E movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00781764 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0078176A movss [esp+0x40], xmm0
    c.eax = R32(c.ecx + 0x878u);  // 00781770 mov eax, [ecx+0x878]
    Push(c, c.edi);  // 00781776 push edi
    Push(c, c.eax);  // 00781777 push eax
    CallAt(c, R32(0x9228CCu), 0x0078177E);  // 00781778 call [0x009228CC]
    Push(c, 0x40400000u);  // 0078177E push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00781788);  // 00781783 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00781788 add esp, 0x14
    c.ecx = c.esp;  // 0078178B mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0078178D mov [esp+0x10], esp
    Push(c, 0x821A88u);  // 00781791 push 0x821A88
    CallAt(c, 0x0011EB50, 0x0078179B);  // 00781796 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0078179B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0078179F push eax
    CallAt(c, 0x00764E40, 0x007817A5);  // 007817A0 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 007817A5 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 007817A8 mov eax, 0xE2A210CF
    Push(c, 0x40A00000u);  // 007817AD push 0x40A00000
    Push(c, c.eax);  // 007817B2 push eax
    Push(c, c.ecx);  // 007817B3 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 007817B4 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 007817B8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007817BA mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 007817BE mov [eax], ecx
    CallAt(c, 0x0011E5E0, 0x007817C5);  // 007817C0 call 0x0011E5E0
    c.esp = c.esp + 0x8u;  // 007817C5 add esp, 0x08
    c.eax = c.esp;  // 007817C8 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 007817CA mov byte ptr [eax], 0x00
    W32(c.esp + 0x14u, c.esp);  // 007817CD mov [esp+0x14], esp
    Push(c, c.ecx);  // 007817D1 push ecx
    c.eax = c.esp;  // 007817D2 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 007817D4 mov byte ptr [eax], 0x00
    W32(c.esp + 0x18u, c.esp);  // 007817D7 mov [esp+0x18], esp
    Push(c, c.ecx);  // 007817DB push ecx
    c.eax = c.esp;  // 007817DC mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 007817DE mov byte ptr [eax], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 007817E1 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 007817E5 push ecx
    c.eax = c.esp;  // 007817E6 mov eax, esp
    W32(c.eax, c.edi);  // 007817E8 mov [eax], edi
    c.edx = R32(0x922078u);  // 007817EA mov edx, [0x00922078]
    W32(c.esp + 0x20u, c.esp);  // 007817F0 mov [esp+0x20], esp
    Push(c, c.ecx);  // 007817F4 push ecx
    c.ecx = R32(c.edx + 0x878u);  // 007817F5 mov ecx, [edx+0x878]
    c.eax = c.esp;  // 007817FB mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007817FD mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00781801 mov [eax], ecx
    CallAt(c, 0x00762230, 0x00781808);  // 00781803 call 0x00762230
    c.eax = R32(0x922078u);  // 00781808 mov eax, [0x00922078]
    c.esp = c.esp + 0x14u;  // 0078180D add esp, 0x14
    if (c.eax != 0) {  // 00781812 jz 0x00781819
        c.ecx = c.eax + 0x4u;  // 00781814 lea ecx, [eax+0x04]
        goto loc_0078181B;  // 00781817 jmp 0x0078181B
    }
    c.ecx = 0u;  // 00781819 xor ecx, ecx
loc_0078181B:
    Push(c, c.ecx);  // 0078181B push ecx
    c.eax = c.esp;  // 0078181C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0078181E mov [esp+0x14], esp
    W32(c.eax, 0x1u);  // 00781822 mov dword ptr [eax], 0x01
    c.edx = R32(c.ecx);  // 00781828 mov edx, [ecx]
    Push(c, c.ecx);  // 0078182A push ecx
    c.eax = c.esp;  // 0078182B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0078182D mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00781831 mov [eax], edx
    CallAt(c, 0x001A9BF0, 0x00781838);  // 00781833 call 0x001A9BF0
    Push(c, 0x1u);  // 00781838 push 0x01
    Push(c, c.esi);  // 0078183A push esi
    CallAt(c, R32(0x92255Cu), 0x00781841);  // 0078183B call [0x0092255C]
    c.esp = c.esp + 0xCu;  // 00781841 add esp, 0x0C
    c.ecx = c.esp;  // 00781844 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00781846 mov [esp+0x14], esp
    Push(c, 0x821A6Cu);  // 0078184A push 0x821A6C
    CallAt(c, 0x0011EB50, 0x00781854);  // 0078184F call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00781854 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00781858 push eax
    CallAt(c, 0x00764E40, 0x0078185E);  // 00781859 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 0078185E add esp, 0x08
    Push(c, 0x7F645Cu);  // 00781861 push 0x7F645C
    c.ecx = c.esp + 0xCu;  // 00781866 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0078186F);  // 0078186A call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0078186F movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x8u;  // 00781877 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0078187B push ecx
    c.edx = c.esp + 0x18u;  // 0078187C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00781880 push edx
    Push(c, c.esi);  // 00781881 push esi
    W32(c.esp + 0x58u, 0x0u);  // 00781882 mov dword ptr [esp+0x58], 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0078188A movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00781890 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00781896 movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x007818A2);  // 0078189C call [0x0092261C]
    c.eax = R32(c.esp + 0x20u);  // 007818A2 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 007818A6 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 007818AA mov edx, [esp+0x28]
    W32(c.esp + 0x38u, c.eax);  // 007818AE mov [esp+0x38], eax
    c.eax = R32(c.esp + 0x18u);  // 007818B2 mov eax, [esp+0x18]
    W32(c.esp + 0x3Cu, c.ecx);  // 007818B6 mov [esp+0x3C], ecx
    Push(c, c.eax);  // 007818BA push eax
    c.ecx = c.esp + 0x48u;  // 007818BB lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 007818BF push ecx
    W32(c.esp + 0x48u, c.edx);  // 007818C0 mov [esp+0x48], edx
    CallAt(c, R32(0x922B20u), 0x007818CA);  // 007818C4 call [0x00922B20]
    c.edx = R32(c.eax);  // 007818CA mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 007818CC mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 007818CF mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 007818D3 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 007818D6 movss xmm2, dword ptr [esp+0x34]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x40u);  // 007818DC subss xmm2, [esp+0x40]
    W32(c.esp + 0x38u, c.ecx);  // 007818E2 mov [esp+0x38], ecx
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 007818E6 movss xmm1, dword ptr [esp+0x38]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x44u);  // 007818EC subss xmm1, [esp+0x44]
    W32(c.esp + 0x3Cu, c.edx);  // 007818F2 mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 007818F6 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 007818FC subss xmm0, [esp+0x48]
    c.esp = c.esp + 0x14u;  // 00781902 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00781905 lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 00781909 movss [esp+0x2C], xmm2
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0078190F movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00781915 movss [esp+0x34], xmm0
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0078191B mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00781928);  // 00781923 call 0x0011D640
    Push(c, c.ecx);  // 00781928 push ecx
    c.ecx = c.esp;  // 00781929 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0078192B mov [esp+0x14], esp
    Push(c, 0x7F645Cu);  // 0078192F push 0x7F645C
    CallAt(c, 0x0011EB50, 0x00781939);  // 00781934 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EBECu));  // 00781939 movss xmm0, dword ptr [0x0083EBEC]
    Push(c, c.ecx);  // 00781941 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00781942 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00781946 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00781948 mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 0078194C movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 00781950 sub esp, 0x0C
    c.eax = c.esp;  // 00781953 mov eax, esp
    W32(c.eax, c.ecx);  // 00781955 mov [eax], ecx
    c.edx = R32(c.esp + 0x44u);  // 00781957 mov edx, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0078195B mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 0078195F mov [eax+0x04], edx
    Push(c, c.ecx);  // 00781962 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00781963 mov [eax+0x08], ecx
    c.eax = c.esp;  // 00781966 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00781968 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0078196C mov [eax], esi
    CallAt(c, 0x00132BB0, 0x00781973);  // 0078196E call 0x00132BB0
    c.edx = R32(0x922078u);  // 00781973 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x918u);  // 00781979 mov eax, [edx+0x918]
    Push(c, 0x80FD56D5u);  // 0078197F push 0x80FD56D5
    Push(c, c.eax);  // 00781984 push eax
    CallAt(c, R32(0x9221A4u), 0x0078198B);  // 00781985 call [0x009221A4]
    c.ecx = R32(0x922078u);  // 0078198B mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x878u);  // 00781991 mov edx, [ecx+0x878]
    Push(c, c.edx);  // 00781997 push edx
    CallAt(c, R32(0x9228D0u), 0x0078199E);  // 00781998 call [0x009228D0]
    c.ecx = R32(c.esp + 0x68u);  // 0078199E mov ecx, [esp+0x68]
    c.esp = c.esp + 0x24u;  // 007819A2 add esp, 0x24
    c.edi = Pop(c);  // 007819A5 pop edi
    W32(c.fs_base, c.ecx);  // 007819A6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007819AD pop esi
    c.esp = c.esp + 0x48u;  // 007819AE add esp, 0x48
    return Ret(c);  // 007819B1 ret
}

// BroLvl_buchholz_Event3Flak1Bomb_WaitOnObject_782EE0 (00782EE0): the texts buchholz_zone03, event3_flak1, event3_flak1_bomb_trigger; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, BroLvl_buchholz_GetEntArrayFirst, BroLvl_buchholz_FlakGunCrew, Scr_WaitTill, BroLvl_buchholz_HashMapIndexFind; the script interface's 0x922494, 0x922B94, 0x922928, 0x92216C, 0x9225C0; an SEH frame
void BroLvl_buchholz_Event3Flak1Bomb_WaitOnObject_782EE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00782EE0 push 0xFFFFFFFF
    Push(c, 0x369217u);  // 00782EE2 push 0x369217
    c.eax = R32(c.fs_base);  // 00782EE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00782EED push eax
    W32(c.fs_base, c.esp);  // 00782EEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00782EF5 push ecx
    c.eax = R32(0x922078u);  // 00782EF6 mov eax, [0x00922078]
    W8(c.eax + 0x990u, uint8_t(0x0u));  // 00782EFB mov byte ptr [eax+0x990], 0x00
    c.ecx = R32(0x922078u);  // 00782F02 mov ecx, [0x00922078]
    Push(c, c.esi);  // 00782F08 push esi
    W8(c.ecx + 0x991u, uint8_t(0x0u));  // 00782F09 mov byte ptr [ecx+0x991], 0x00
    Push(c, 0x8209CCu);  // 00782F10 push 0x8209CC
    c.ecx = c.esp + 0x8u;  // 00782F15 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00782F1E);  // 00782F19 call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 00782F1E lea edx, [esp+0x04]
    Push(c, c.edx);  // 00782F22 push edx
    W32(c.esp + 0x14u, 0x0u);  // 00782F23 mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922494u), 0x00782F31);  // 00782F2B call [0x00922494]
    c.esp = c.esp + 0x4u;  // 00782F31 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 00782F34 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00782F38 mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00782F3A mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00782F47);  // 00782F42 call 0x0011D640
    Push(c, c.esi);  // 00782F47 push esi
    CallAt(c, 0x0011E780, 0x00782F4D);  // 00782F48 call 0x0011E780
    c.ecx = c.esp;  // 00782F4D mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00782F4F mov [esp+0x08], esp
    Push(c, 0x7FF624u);  // 00782F53 push 0x7FF624
    CallAt(c, 0x0011EB50, 0x00782F5D);  // 00782F58 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00782F5D lea eax, [esp+0x08]
    Push(c, c.eax);  // 00782F61 push eax
    CallAt(c, 0x00764E40, 0x00782F67);  // 00782F62 call 0x00764E40
    c.esi = R32(c.esp + 0xCu);  // 00782F67 mov esi, [esp+0x0C]
    Push(c, 0x3E8u);  // 00782F6B push 0x3E8
    Push(c, c.esi);  // 00782F70 push esi
    CallAt(c, R32(0x922B94u), 0x00782F77);  // 00782F71 call [0x00922B94]
    Push(c, 0x10u);  // 00782F77 push 0x10
    CallAt(c, R32(0x922928u), 0x00782F7F);  // 00782F79 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00782F7F add esp, 0x14
    if (c.eax != 0) {  // 00782F84 jz 0x00782FA1
        W32(c.eax, 0x7F4A1Cu);  // 00782F86 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x764030u);  // 00782F8C mov dword ptr [eax+0x04], 0x764030
        W32(c.eax + 0x8u, c.esi);  // 00782F93 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 00782F96 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 00782F9C mov [eax+0x0C], ecx
        goto loc_00782FA3;  // 00782F9F jmp 0x00782FA3
    }
    c.eax = 0u;  // 00782FA1 xor eax, eax
loc_00782FA3:
    Push(c, 0x0u);  // 00782FA3 push 0x00
    Push(c, c.eax);  // 00782FA5 push eax
    Push(c, c.esi);  // 00782FA6 push esi
    Push(c, 0x0u);  // 00782FA7 push 0x00
    Push(c, 0x0u);  // 00782FA9 push 0x00
    Push(c, 0x0u);  // 00782FAB push 0x00
    CallAt(c, R32(0x92216Cu), 0x00782FB3);  // 00782FAD call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00782FB3 add esp, 0x14
    c.eax = c.esp;  // 00782FB6 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 00782FB8 mov byte ptr [eax], 0x00
    c.edx = R32(0x922E88u);  // 00782FBB mov edx, [0x00922E88]
    W32(c.esp + 0x8u, c.esp);  // 00782FC1 mov [esp+0x08], esp
    Push(c, c.edx);  // 00782FC5 push edx
    Push(c, c.ecx);  // 00782FC6 push ecx
    c.eax = c.esp;  // 00782FC7 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00782FC9 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00782FCD mov [eax], esi
    CallAt(c, 0x00779540, 0x00782FD4);  // 00782FCF call 0x00779540
    Push(c, 0xCu);  // 00782FD4 push 0x0C
    CallAt(c, R32(0x922928u), 0x00782FDC);  // 00782FD6 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 00782FDC add esp, 0x10
    if (c.eax != 0) {  // 00782FE1 jz 0x00782FF5
        W32(c.eax, 0x7F5BA0u);  // 00782FE3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77A630u);  // 00782FE9 mov dword ptr [eax+0x04], 0x77A630
        W32(c.eax + 0x8u, c.esi);  // 00782FF0 mov [eax+0x08], esi
        goto loc_00782FF7;  // 00782FF3 jmp 0x00782FF7
    }
    c.eax = 0u;  // 00782FF5 xor eax, eax
loc_00782FF7:
    Push(c, 0x0u);  // 00782FF7 push 0x00
    Push(c, c.eax);  // 00782FF9 push eax
    Push(c, c.esi);  // 00782FFA push esi
    Push(c, 0x0u);  // 00782FFB push 0x00
    Push(c, 0x0u);  // 00782FFD push 0x00
    Push(c, 0x0u);  // 00782FFF push 0x00
    CallAt(c, R32(0x92216Cu), 0x00783007);  // 00783001 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00783007 add esp, 0x14
    c.ecx = c.esp;  // 0078300A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0078300C mov [esp+0x08], esp
    Push(c, 0x820F68u);  // 00783010 push 0x820F68
    CallAt(c, 0x0011EB50, 0x0078301A);  // 00783015 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0078301A lea eax, [esp+0x08]
    Push(c, c.eax);  // 0078301E push eax
    CallAt(c, 0x00764E40, 0x00783024);  // 0078301F call 0x00764E40
    c.eax = R32(c.eax);  // 00783024 mov eax, [eax]
    Push(c, 0x424647FBu);  // 00783026 push 0x424647FB
    Push(c, c.eax);  // 0078302B push eax
    CallAt(c, R32(0x9225C0u), 0x00783032);  // 0078302C call [0x009225C0]
    Push(c, 0xCu);  // 00783032 push 0x0C
    CallAt(c, R32(0x922928u), 0x0078303A);  // 00783034 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0078303A add esp, 0x14
    if (c.eax != 0) {  // 0078303F jz 0x00783053
        W32(c.eax, 0x7F5BA0u);  // 00783041 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x773770u);  // 00783047 mov dword ptr [eax+0x04], 0x773770
        W32(c.eax + 0x8u, c.esi);  // 0078304E mov [eax+0x08], esi
        goto loc_00783055;  // 00783051 jmp 0x00783055
    }
    c.eax = 0u;  // 00783053 xor eax, eax
loc_00783055:
    Push(c, 0x0u);  // 00783055 push 0x00
    Push(c, c.eax);  // 00783057 push eax
    Push(c, c.esi);  // 00783058 push esi
    Push(c, 0x0u);  // 00783059 push 0x00
    Push(c, 0x0u);  // 0078305B push 0x00
    Push(c, 0x0u);  // 0078305D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00783065);  // 0078305F call [0x0092216C]
    c.ecx = R32(0x922078u);  // 00783065 mov ecx, [0x00922078]
    c.esi = R32(c.ecx + 0x918u);  // 0078306B mov esi, [ecx+0x918]
    Push(c, 0xCu);  // 00783071 push 0x0C
    CallAt(c, R32(0x922928u), 0x00783079);  // 00783073 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00783079 add esp, 0x1C
    if (c.eax != 0) {  // 0078307E jz 0x00783092
        W32(c.eax, 0x7F5BA0u);  // 00783080 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x764880u);  // 00783086 mov dword ptr [eax+0x04], 0x764880
        W32(c.eax + 0x8u, c.esi);  // 0078308D mov [eax+0x08], esi
        goto loc_00783094;  // 00783090 jmp 0x00783094
    }
    c.eax = 0u;  // 00783092 xor eax, eax
loc_00783094:
    Push(c, 0x0u);  // 00783094 push 0x00
    Push(c, c.eax);  // 00783096 push eax
    Push(c, c.esi);  // 00783097 push esi
    Push(c, 0x0u);  // 00783098 push 0x00
    Push(c, 0x0u);  // 0078309A push 0x00
    Push(c, 0x0u);  // 0078309C push 0x00
    CallAt(c, R32(0x92216Cu), 0x007830A4);  // 0078309E call [0x0092216C]
    c.edx = R32(0x922078u);  // 007830A4 mov edx, [0x00922078]
    c.esp = c.esp + 0x18u;  // 007830AA add esp, 0x18
    c.eax = 0x6730AE8u;  // 007830AD mov eax, 0x6730AE8
    Push(c, c.eax);  // 007830B2 push eax
    Push(c, c.ecx);  // 007830B3 push ecx
    c.ecx = R32(c.edx + 0x918u);  // 007830B4 mov ecx, [edx+0x918]
    c.eax = c.esp;  // 007830BA mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007830BC mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 007830C0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007830C7);  // 007830C2 call 0x0011E570
    c.eax = 0x4675ADu;  // 007830C7 mov eax, 0x4675AD
    Push(c, 0x769140u);  // 007830CC push 0x769140
    c.ecx = 0x23714522u;  // 007830D1 mov ecx, 0x23714522
    Push(c, c.eax);  // 007830D6 push eax
    Push(c, c.ecx);  // 007830D7 push ecx
    CallAt(c, 0x0077BAA0, 0x007830DD);  // 007830D8 call 0x0077BAA0
    c.eax = 0xF804E0FCu;  // 007830DD mov eax, 0xF804E0FC
    Push(c, 0x781C60u);  // 007830E2 push 0x781C60
    c.ecx = 0x23714521u;  // 007830E7 mov ecx, 0x23714521
    Push(c, c.eax);  // 007830EC push eax
    Push(c, c.ecx);  // 007830ED push ecx
    CallAt(c, 0x0077BAA0, 0x007830F3);  // 007830EE call 0x0077BAA0
    c.eax = R32(0x922078u);  // 007830F3 mov eax, [0x00922078]
    c.esp = c.esp + 0x20u;  // 007830F8 add esp, 0x20
    if (c.eax != 0) {  // 007830FD jz 0x00783104
        c.eax = c.eax + 0x4u;  // 007830FF add eax, 0x04
        goto loc_00783106;  // 00783102 jmp 0x00783106
    }
    c.eax = 0u;  // 00783104 xor eax, eax
loc_00783106:
    c.esi = R32(c.eax);  // 00783106 mov esi, [eax]
    Push(c, 0xCu);  // 00783108 push 0x0C
    CallAt(c, R32(0x922928u), 0x00783110);  // 0078310A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00783110 add esp, 0x04
    if (c.eax != 0) {  // 00783115 jz 0x00783129
        W32(c.eax, 0x7F5BA0u);  // 00783117 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77E3D0u);  // 0078311D mov dword ptr [eax+0x04], 0x77E3D0
        W32(c.eax + 0x8u, c.esi);  // 00783124 mov [eax+0x08], esi
        goto loc_0078312B;  // 00783127 jmp 0x0078312B
    }
    c.eax = 0u;  // 00783129 xor eax, eax
loc_0078312B:
    Push(c, 0x0u);  // 0078312B push 0x00
    Push(c, c.eax);  // 0078312D push eax
    Push(c, c.esi);  // 0078312E push esi
    Push(c, 0x0u);  // 0078312F push 0x00
    Push(c, 0x0u);  // 00783131 push 0x00
    Push(c, 0x0u);  // 00783133 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0078313B);  // 00783135 call [0x0092216C]
    c.eax = R32(0x922078u);  // 0078313B mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00783140 add esp, 0x18
    if (c.eax != 0) {  // 00783145 jz 0x0078314C
        c.eax = c.eax + 0x4u;  // 00783147 add eax, 0x04
        goto loc_0078314E;  // 0078314A jmp 0x0078314E
    }
    c.eax = 0u;  // 0078314C xor eax, eax
loc_0078314E:
    c.esi = R32(c.eax);  // 0078314E mov esi, [eax]
    Push(c, 0xCu);  // 00783150 push 0x0C
    CallAt(c, R32(0x922928u), 0x00783158);  // 00783152 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00783158 add esp, 0x04
    if (c.eax != 0) {  // 0078315D jz 0x00783171
        W32(c.eax, 0x7F5BA0u);  // 0078315F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77BD90u);  // 00783165 mov dword ptr [eax+0x04], 0x77BD90
        W32(c.eax + 0x8u, c.esi);  // 0078316C mov [eax+0x08], esi
        goto loc_00783173;  // 0078316F jmp 0x00783173
    }
    c.eax = 0u;  // 00783171 xor eax, eax
loc_00783173:
    Push(c, 0x0u);  // 00783173 push 0x00
    Push(c, c.eax);  // 00783175 push eax
    Push(c, c.esi);  // 00783176 push esi
    Push(c, 0x0u);  // 00783177 push 0x00
    Push(c, 0x0u);  // 00783179 push 0x00
    Push(c, 0x0u);  // 0078317B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00783183);  // 0078317D call [0x0092216C]
    c.eax = R32(0x922078u);  // 00783183 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00783188 add esp, 0x18
    if (c.eax != 0) {  // 0078318D jz 0x00783194
        c.eax = c.eax + 0x4u;  // 0078318F add eax, 0x04
        goto loc_00783196;  // 00783192 jmp 0x00783196
    }
    c.eax = 0u;  // 00783194 xor eax, eax
loc_00783196:
    c.esi = R32(c.eax);  // 00783196 mov esi, [eax]
    Push(c, 0xCu);  // 00783198 push 0x0C
    CallAt(c, R32(0x922928u), 0x007831A0);  // 0078319A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007831A0 add esp, 0x04
    if (c.eax != 0) {  // 007831A5 jz 0x007831B9
        W32(c.eax, 0x7F5BA0u);  // 007831A7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x773360u);  // 007831AD mov dword ptr [eax+0x04], 0x773360
        W32(c.eax + 0x8u, c.esi);  // 007831B4 mov [eax+0x08], esi
        goto loc_007831BB;  // 007831B7 jmp 0x007831BB
    }
    c.eax = 0u;  // 007831B9 xor eax, eax
loc_007831BB:
    Push(c, 0x0u);  // 007831BB push 0x00
    Push(c, c.eax);  // 007831BD push eax
    Push(c, c.esi);  // 007831BE push esi
    Push(c, 0x0u);  // 007831BF push 0x00
    Push(c, 0x0u);  // 007831C1 push 0x00
    Push(c, 0x0u);  // 007831C3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007831CB);  // 007831C5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 007831CB mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 007831CF add esp, 0x18
    W32(c.fs_base, c.ecx);  // 007831D2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007831D9 pop esi
    c.esp = c.esp + 0x10u;  // 007831DA add esp, 0x10
    return Ret(c);  // 007831DD ret
}

// BroLvl_buchholz_BroScr_SetWheelSmokeFxCall_BUCHHOLZ_2_RunOnLoop_778DD0 (00778DD0): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x2190); the texts end; calls ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_GetString, ScriptString_FromRep, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_Equals, ScriptString_Release; the script interface's 0x922188, 0x922620, 0x92261C, 0x9224C0, 0x922D7C, 0x9221A4; a loop; an SEH frame (the same code as BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBBD0, 0x004DBBD0, of TUNISIA)
void BroLvl_buchholz_BroScr_SetWheelSmokeFxCall_BUCHHOLZ_2_RunOnLoop_778DD0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00778DD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00778DD6 push 0xFFFFFFFF
    Push(c, 0x368B60u);  // 00778DD8 push 0x368B60
    Push(c, c.eax);  // 00778DDD push eax
    c.eax = R32(c.esp + 0x14u);  // 00778DDE mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 00778DE2 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00778DE9 sub esp, 0x38
    Push(c, c.ebx);  // 00778DEC push ebx
    Push(c, c.esi);  // 00778DED push esi
    Push(c, c.edi);  // 00778DEE push edi
    Push(c, 0xA79D83C5u);  // 00778DEF push 0xA79D83C5
    Push(c, c.eax);  // 00778DF4 push eax
    CallAt(c, R32(0x922188u), 0x00778DFB);  // 00778DF5 call [0x00922188]
    c.esi = R32(c.esp + 0x5Cu);  // 00778DFB mov esi, [esp+0x5C]
    Push(c, 0x6730AE8u);  // 00778DFF push 0x6730AE8
    Push(c, c.esi);  // 00778E04 push esi
    CallAt(c, R32(0x922188u), 0x00778E0B);  // 00778E05 call [0x00922188]
    Push(c, c.esi);  // 00778E0B push esi
    CallAt(c, 0x0011DB20, 0x00778E11);  // 00778E0C call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 00778E11 add esp, 0x14
    if (c.eax == 0) {  // 00778E16 jnz 0x00778E1D
        c.eax = 0x922E94u;  // 00778E18 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00778E1D push 0xCBA2ABE2
    c.ecx = c.eax;  // 00778E22 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00778E29);  // 00778E24 call 0x004E9B30
    c.ecx = c.esp + 0x5Cu;  // 00778E29 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00778E2D push ecx
    c.edi = c.eax;  // 00778E2E mov edi, eax
    c.edx = c.esp + 0x58u;  // 00778E30 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00778E34 push edx
    c.ecx = c.edi;  // 00778E35 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00778E3C);  // 00778E37 call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 00778E3C mov eax, [edi+0x08]
    c.ebx = R32(c.esp + 0x54u);  // 00778E3F mov ebx, [esp+0x54]
    if (c.ebx == c.eax) {  // 00778E45 jnz 0x00778E6A
        c.eax = R32(c.esp + 0x5Cu);  // 00778E47 mov eax, [esp+0x5C]
        c.ecx = c.esp + 0x10u;  // 00778E4B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00778E4F push ecx
        c.edx = c.esp + 0x1Cu;  // 00778E50 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00778E54 push edx
        c.ecx = c.edi;  // 00778E55 mov ecx, edi
        W32(c.esp + 0x18u, c.eax);  // 00778E57 mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, 0x0u);  // 00778E5B mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x00778E68);  // 00778E63 call 0x004608A0
        c.ebx = R32(c.eax);  // 00778E68 mov ebx, [eax]
    }
    Push(c, c.esi);  // 00778E6A push esi
    CallAt(c, 0x0011DB20, 0x00778E70);  // 00778E6B call 0x0011DB20
    c.edi = c.eax;  // 00778E70 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00778E72 add esp, 0x04
    if (c.edi == 0) {  // 00778E77 jnz 0x00778E7E
        c.edi = 0x922E94u;  // 00778E79 mov edi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 00778E7E push 0x9AF3E4C4
    c.ecx = c.edi;  // 00778E83 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00778E8A);  // 00778E85 call 0x0011DB70
    if (c.eax == 0) {  // 00778E8C jnz 0x00778E9B
        Push(c, c.eax);  // 00778E8E push eax
        Push(c, 0x9AF3E4C4u);  // 00778E8F push 0x9AF3E4C4
        c.ecx = c.edi;  // 00778E94 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00778E9B);  // 00778E96 call 0x0011EA10
    }
    c.ecx = R32(c.ebx + 0xCu);  // 00778E9B mov ecx, [ebx+0x0C]
    Push(c, c.esi);  // 00778E9E push esi
    W32(c.eax, c.ecx);  // 00778E9F mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x00778EA6);  // 00778EA1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00778EA6 add esp, 0x04
    if (c.eax == 0) {  // 00778EAB jnz 0x00778EB2
        c.eax = 0x922E94u;  // 00778EAD mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 00778EB2 push 0x1B231515
    c.ecx = c.eax;  // 00778EB7 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00778EBE);  // 00778EB9 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 00778EBE movss xmm0, dword ptr [0x00922EB8]
    c.ebx = R32(c.esp + 0x58u);  // 00778EC6 mov ebx, [esp+0x58]
    Push(c, c.eax);  // 00778ECA push eax
    c.edx = c.esp + 0x1Cu;  // 00778ECB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00778ECF push edx
    Push(c, c.ebx);  // 00778ED0 push ebx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00778ED1 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00778ED7 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00778EDD movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00778EE9);  // 00778EE3 call [0x00922620]
    c.eax = R32(c.esp + 0x24u);  // 00778EE9 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 00778EED mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 00778EF1 mov edx, [esp+0x2C]
    Push(c, c.esi);  // 00778EF5 push esi
    W32(c.esp + 0x3Cu, c.eax);  // 00778EF6 mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.ecx);  // 00778EFA mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 00778EFE mov [esp+0x44], edx
    CallAt(c, 0x0011DB20, 0x00778F07);  // 00778F02 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 00778F07 add esp, 0x10
    if (c.eax == 0) {  // 00778F0C jnz 0x00778F13
        c.eax = 0x922E94u;  // 00778F0E mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 00778F13 push 0x1B231515
    c.ecx = c.eax;  // 00778F18 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00778F1F);  // 00778F1A call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 00778F1F movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 00778F27 push eax
    c.eax = c.esp + 0x1Cu;  // 00778F28 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00778F2C push eax
    Push(c, c.ebx);  // 00778F2D push ebx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00778F2E movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00778F34 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00778F3A movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00778F46);  // 00778F40 call [0x0092261C]
    c.ecx = R32(c.esp + 0x24u);  // 00778F46 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00778F4A mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 00778F4E mov eax, [esp+0x2C]
    Push(c, c.esi);  // 00778F52 push esi
    W32(c.esp + 0x48u, c.ecx);  // 00778F53 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00778F57 mov [esp+0x4C], edx
    W32(c.esp + 0x50u, c.eax);  // 00778F5B mov [esp+0x50], eax
    CallAt(c, 0x0011DB20, 0x00778F64);  // 00778F5F call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 00778F64 add esp, 0x10
    if (c.eax == 0) {  // 00778F69 jnz 0x00778F70
        c.eax = 0x922E94u;  // 00778F6B mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00778F70 push 0xCBA2ABE2
    c.ecx = c.eax;  // 00778F75 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00778F7C);  // 00778F77 call 0x004E9B30
    c.ecx = c.esp + 0x5Cu;  // 00778F7C lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00778F80 push ecx
    c.edi = c.eax;  // 00778F81 mov edi, eax
    c.edx = c.esp + 0x5Cu;  // 00778F83 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00778F87 push edx
    c.ecx = c.edi;  // 00778F88 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00778F8F);  // 00778F8A call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00778F8F mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x58u);  // 00778F92 mov eax, [esp+0x58]
    if (c.eax == c.ecx) {  // 00778F98 jnz 0x00778FBD
        c.eax = R32(c.esp + 0x5Cu);  // 00778F9A mov eax, [esp+0x5C]
        c.ecx = c.esp + 0x10u;  // 00778F9E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00778FA2 push ecx
        c.edx = c.esp + 0x28u;  // 00778FA3 lea edx, [esp+0x28]
        Push(c, c.edx);  // 00778FA7 push edx
        c.ecx = c.edi;  // 00778FA8 mov ecx, edi
        W32(c.esp + 0x18u, c.eax);  // 00778FAA mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, 0x0u);  // 00778FAE mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x00778FBB);  // 00778FB6 call 0x004608A0
        c.eax = R32(c.eax);  // 00778FBB mov eax, [eax]
    }
    c.eax = R32(c.eax + 0xCu);  // 00778FBD mov eax, [eax+0x0C]
    Push(c, c.eax);  // 00778FC0 push eax
    c.eax = c.esp + 0x30u;  // 00778FC1 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00778FC5 push eax
    c.ecx = c.esp + 0x40u;  // 00778FC6 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00778FCA push ecx
    Push(c, 0x54E3B2B6u);  // 00778FCB push 0x54E3B2B6
    Push(c, c.esi);  // 00778FD0 push esi
    CallAt(c, R32(0x9224C0u), 0x00778FD7);  // 00778FD1 call [0x009224C0]
    Push(c, 0x1u);  // 00778FD7 push 0x01
    Push(c, c.esi);  // 00778FD9 push esi
    CallAt(c, R32(0x922D7Cu), 0x00778FE0);  // 00778FDA call [0x00922D7C]
    c.esp = c.esp + 0x1Cu;  // 00778FE0 add esp, 0x1C
    Push(c, 0x0u);  // 00778FE3 push 0x00
    c.ecx = c.esp + 0x10u;  // 00778FE5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x00778FEE);  // 00778FE9 call 0x0011D5D0
    W32(c.esp + 0x4Cu, 0x0u);  // 00778FEE mov dword ptr [esp+0x4C], 0x00
    c.edi = 0x54E3B2B6u;  // 00778FF6 mov edi, 0x54E3B2B6
    goto loc_00779000;  // 00778FFB jmp 0x00779000
loc_00779000:
    c.edx = c.esp + 0xCu;  // 00779000 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00779004 push edx
    Push(c, c.edi);  // 00779005 push edi
    Push(c, c.ecx);  // 00779006 push ecx
    c.eax = c.esp;  // 00779007 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 00779009 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 0077900D mov [eax], esi
    CallAt(c, 0x004B14F0, 0x00779014);  // 0077900F call 0x004B14F0
    c.eax = c.esp + 0x18u;  // 00779014 lea eax, [esp+0x18]
    Push(c, 0x832B28u);  // 00779018 push 0x832B28
    Push(c, c.eax);  // 0077901D push eax
    CallAt(c, 0x0011D7C0, 0x00779023);  // 0077901E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 00779023 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_00779000;  // 00779028 jz 0x00779000
    Push(c, 0x6EE43305u);  // 0077902A push 0x6EE43305
    Push(c, c.ebx);  // 0077902F push ebx
    CallAt(c, R32(0x9221A4u), 0x00779036);  // 00779030 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00779036 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00779039 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0077903D mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077904A);  // 00779045 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 0077904A mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 0077904E pop edi
    c.esi = Pop(c);  // 0077904F pop esi
    W32(c.fs_base, c.ecx);  // 00779050 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00779057 pop ebx
    c.esp = c.esp + 0x44u;  // 00779058 add esp, 0x44
    return Ret(c);  // 0077905B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00767F30) { decomp::BroLvl_buchholz_WaitTill_767F30(ctx); }
DECOMP_FUNC(00768BD0) { decomp::BroLvl_buchholz_Wait_768BD0(ctx); }
DECOMP_FUNC(0076A040) { decomp::BroLvl_buchholz_PanzerIVDeath_WaitTill_76A040(ctx); }
DECOMP_FUNC(0076C4D0) { decomp::BroLvl_buchholz_Ev3House2Guys_WaitLoop_76C4D0(ctx); }
DECOMP_FUNC(0076D2A0) { decomp::BroLvl_buchholz_WaitStunDone_WaitNotifyLoop_76D2A0(ctx); }
DECOMP_FUNC(0076FC90) { decomp::BroLvl_buchholz_WaitTill_76FC90(ctx); }
DECOMP_FUNC(007744A0) { decomp::BroLvl_buchholz_Ev3HouseCrash_WaitOnObjectLoop_7744A0(ctx); }
DECOMP_FUNC(0077A330) { decomp::BroLvl_buchholz_WaitFramesLoop_77A330(ctx); }
DECOMP_FUNC(0077A7A0) { decomp::BroLvl_buchholz_Event9P47Flyby_Wait_77A7A0(ctx); }
DECOMP_FUNC(0077E8F0) { decomp::BroLvl_buchholz_SpawnPathFollowers_RunOnLoop_77E8F0(ctx); }
DECOMP_FUNC(007816B0) { decomp::BroLvl_buchholz_Event11Start_WaitTill_7816B0(ctx); }
DECOMP_FUNC(00782EE0) { decomp::BroLvl_buchholz_Event3Flak1Bomb_WaitOnObject_782EE0(ctx); }
DECOMP_FUNC(00778DD0) { decomp::BroLvl_buchholz_BroScr_SetWheelSmokeFxCall_BUCHHOLZ_2_RunOnLoop_778DD0(ctx); }
