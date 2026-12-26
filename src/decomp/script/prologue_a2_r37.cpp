// script / PROLOGUE mission section, agent 2 round 37: prologue level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_prologue_SpawnVehicleDrone_Wait_Stuka_FlyBy_1 (0041DB80): calls BroLvl_prologue_SpawnVehicleDrone ("Stuka_FlyBy_1", "event3_stuka_path1"), Scr_Wait, BroLvl_prologue_SpawnVehicleDrone ("ARPL_StukaBy_New_3", "event3_stuka_path2"); sets to 1 the bytes +0x04, +0x04 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_SpawnVehicleDrone_Wait_Stuka_FlyBy_1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0041DB80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0041DB86 push 0xFFFFFFFF
    Push(c, 0x33B2D4u);  // 0041DB88 push 0x33B2D4
    Push(c, c.eax);  // 0041DB8D push eax
    c.eax = R32(0x921CBCu);  // 0041DB8E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 0041DB93 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0041DB9A sub esp, 0x10
    ua = c.eax;
    Push(c, c.esi);  // 0041DB9F push esi
    if (ua != 0) {  // 0041DBA0 jz 0x0041DBA7
        c.esi = c.eax + 0x4u;  // 0041DBA2 lea esi, [eax+0x04]
        goto loc_0041DBA9;  // 0041DBA5 jmp 0x0041DBA9
    }
    c.esi = 0u;  // 0041DBA7 xor esi, esi
loc_0041DBA9:
    LoadSS(c, 0, R32(0x83EBA8u));  // 0041DBA9 movss xmm0, dword ptr [0x0083EBA8]
    W8(c.esp + 0x4u, uint8_t(0x1u));  // 0041DBB1 mov byte ptr [esp+0x04], 0x01
    c.eax = R32(c.esp + 0x4u);  // 0041DBB6 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0041DBBA push eax
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 0041DBBB mov byte ptr [esp+0x08], 0x00
    c.ecx = R32(c.esp + 0x8u);  // 0041DBC0 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 0041DBC4 push ecx
    Push(c, c.ecx);  // 0041DBC5 push ecx
    W32(c.esp + 0x10u, c.esp);  // 0041DBC6 mov [esp+0x10], esp
    c.eax = c.esp;  // 0041DBCA mov eax, esp
    Push(c, c.ecx);  // 0041DBCC push ecx
    c.ecx = c.esp;  // 0041DBCD mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0041DBCF mov [esp+0x14], esp
    Push(c, 0x7F4F38u);  // 0041DBD3 push 0x7F4F38
    W32(c.eax, c.xmm[0].u[0]);  // 0041DBD8 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0041DBE1);  // 0041DBDC call 0x0011EB50
    Push(c, c.ecx);  // 0041DBE1 push ecx
    c.eax = c.esp;  // 0041DBE2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0041DBE4 mov [esp+0x1C], esp
    W32(c.eax, 0x2710u);  // 0041DBE8 mov dword ptr [eax], 0x2710
    c.edx = R32(0x922EA4u);  // 0041DBEE mov edx, [0x00922EA4]
    Push(c, c.edx);  // 0041DBF4 push edx
    Push(c, c.ecx);  // 0041DBF5 push ecx
    c.ecx = c.esp;  // 0041DBF6 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0041DBF8 mov [esp+0x24], esp
    Push(c, 0x7F4F24u);  // 0041DBFC push 0x7F4F24
    W32(c.esp + 0x3Cu, 0x0u);  // 0041DC01 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011EB50, 0x0041DC0E);  // 0041DC09 call 0x0011EB50
    c.eax = 0x229C91ACu;  // 0041DC0E mov eax, 0x229C91AC
    Push(c, c.eax);  // 0041DC13 push eax
    Push(c, c.ecx);  // 0041DC14 push ecx
    c.ecx = R32(c.esi);  // 0041DC15 mov ecx, [esi]
    c.eax = c.esp;  // 0041DC17 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0041DC19 lea edx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.esp);  // 0041DC1D mov [esp+0x2C], esp
    Push(c, c.edx);  // 0041DC21 push edx
    W32(c.eax, c.ecx);  // 0041DC22 mov [eax], ecx
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0041DC24 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0044E120, 0x0041DC31);  // 0041DC2C call 0x0044E120
    Push(c, 0x40C00000u);  // 0041DC31 push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x0041DC3B);  // 0041DC36 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 0041DC3B mov eax, [0x00921CBC]
    c.esp = c.esp + 0x2Cu;  // 0041DC40 add esp, 0x2C
    if (c.eax != 0) {  // 0041DC45 jz 0x0041DC4C
        c.esi = c.eax + 0x4u;  // 0041DC47 lea esi, [eax+0x04]
        goto loc_0041DC4E;  // 0041DC4A jmp 0x0041DC4E
    }
    c.esi = 0u;  // 0041DC4C xor esi, esi
loc_0041DC4E:
    LoadSS(c, 0, R32(0x83EB20u));  // 0041DC4E movss xmm0, dword ptr [0x0083EB20]
    W8(c.esp + 0x4u, uint8_t(0x1u));  // 0041DC56 mov byte ptr [esp+0x04], 0x01
    c.eax = R32(c.esp + 0x4u);  // 0041DC5B mov eax, [esp+0x04]
    Push(c, c.eax);  // 0041DC5F push eax
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 0041DC60 mov byte ptr [esp+0x08], 0x00
    c.ecx = R32(c.esp + 0x8u);  // 0041DC65 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 0041DC69 push ecx
    Push(c, c.ecx);  // 0041DC6A push ecx
    W32(c.esp + 0x18u, c.esp);  // 0041DC6B mov [esp+0x18], esp
    c.eax = c.esp;  // 0041DC6F mov eax, esp
    Push(c, c.ecx);  // 0041DC71 push ecx
    c.ecx = c.esp;  // 0041DC72 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0041DC74 mov [esp+0x1C], esp
    Push(c, 0x7F4F10u);  // 0041DC78 push 0x7F4F10
    W32(c.eax, c.xmm[0].u[0]);  // 0041DC7D movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0041DC86);  // 0041DC81 call 0x0011EB50
    Push(c, c.ecx);  // 0041DC86 push ecx
    c.eax = c.esp;  // 0041DC87 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0041DC89 mov [esp+0x1C], esp
    W32(c.eax, 0x2710u);  // 0041DC8D mov dword ptr [eax], 0x2710
    c.edx = R32(0x922EA4u);  // 0041DC93 mov edx, [0x00922EA4]
    Push(c, c.edx);  // 0041DC99 push edx
    Push(c, c.ecx);  // 0041DC9A push ecx
    c.ecx = c.esp;  // 0041DC9B mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0041DC9D mov [esp+0x24], esp
    Push(c, 0x7F4EFCu);  // 0041DCA1 push 0x7F4EFC
    W32(c.esp + 0x3Cu, 0x1u);  // 0041DCA6 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011EB50, 0x0041DCB3);  // 0041DCAE call 0x0011EB50
    c.eax = 0x229C91ACu;  // 0041DCB3 mov eax, 0x229C91AC
    Push(c, c.eax);  // 0041DCB8 push eax
    Push(c, c.ecx);  // 0041DCB9 push ecx
    c.ecx = R32(c.esi);  // 0041DCBA mov ecx, [esi]
    c.eax = c.esp;  // 0041DCBC mov eax, esp
    c.edx = c.esp + 0x34u;  // 0041DCBE lea edx, [esp+0x34]
    W32(c.esp + 0x30u, c.esp);  // 0041DCC2 mov [esp+0x30], esp
    Push(c, c.edx);  // 0041DCC6 push edx
    W32(c.eax, c.ecx);  // 0041DCC7 mov [eax], ecx
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0041DCC9 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0044E120, 0x0041DCD6);  // 0041DCD1 call 0x0044E120
    c.ecx = R32(c.esp + 0x3Cu);  // 0041DCD6 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x28u;  // 0041DCDA add esp, 0x28
    W32(c.fs_base, c.ecx);  // 0041DCDD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041DCE4 pop esi
    c.esp = c.esp + 0x1Cu;  // 0041DCE5 add esp, 0x1C
    return Ret(c);  // 0041DCE8 ret
}

// BroLvl_prologue_GetOrigin_Wait_script_origin (0041EC30): calls the script interface's ScrEnt_GetOrigin, Scr_Wait, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_PlaySound ("artillery_generic"), the script interface's Scr_QueueNotify, the script interface's GScr_Delete, Scr_WaitTill, Scr_Wait, the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0x3DCCCCCD, 0x75C3B1BC, 0x7AD8C8F5, 0x3F000000); in an SEH frame, its script strings released
void BroLvl_prologue_GetOrigin_Wait_script_origin(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 0041EC30 push 0xFFFFFFFF
    Push(c, 0x33B42Cu);  // 0041EC32 push 0x33B42C
    c.eax = R32(c.fs_base);  // 0041EC37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041EC3D push eax
    W32(c.fs_base, c.esp);  // 0041EC3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0041EC45 sub esp, 0x1C
    c.eax = R32(c.esp + 0x34u);  // 0041EC48 mov eax, [esp+0x34]
    Push(c, c.esi);  // 0041EC4C push esi
    Push(c, c.edi);  // 0041EC4D push edi
    c.edi = R32(c.esp + 0x38u);  // 0041EC4E mov edi, [esp+0x38]
    W32(c.esp + 0x3Cu, c.eax);  // 0041EC52 mov [esp+0x3C], eax
loc_0041EC56:
    c.ecx = c.esp + 0x18u;  // 0041EC56 lea ecx, [esp+0x18]
    Push(c, c.edi);  // 0041EC5A push edi
    Push(c, c.ecx);  // 0041EC5B push ecx
    CallAt(c, R32(0x922B20u), 0x0041EC62);  // 0041EC5C call [0x00922B20]
    c.edx = R32(c.eax);  // 0041EC62 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0041EC64 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0041EC67 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 0041EC6B mov edx, [eax+0x08]
    W32(c.esp + 0x1Cu, c.edx);  // 0041EC6E mov [esp+0x1C], edx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0041EC72 movss xmm0, dword ptr [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 0041EC78 add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x3Cu);
    W32(c.esp + 0x10u, c.ecx);  // 0041EC80 mov [esp+0x10], ecx
    if (fa > fb) {  // 0041EC84 jbe 0x0041EC8D
        c.eax = 0x1u;  // 0041EC86 mov eax, 0x01
        goto loc_0041EC8F;  // 0041EC8B jmp 0x0041EC8F
    }
    c.eax = 0u;  // 0041EC8D xor eax, eax
loc_0041EC8F:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0041EC8F cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0041EC9A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041EC9E jnp 0x0041ECAF
        Push(c, 0x3DCCCCCDu);  // 0041ECA0 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x0041ECAA);  // 0041ECA5 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0041ECAA add esp, 0x04
        goto loc_0041EC56;  // 0041ECAD jmp 0x0041EC56
    }
    Push(c, 0x83AB88u);  // 0041ECAF push 0x83AB88
    c.ecx = c.esp + 0x40u;  // 0041ECB4 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x0041ECBD);  // 0041ECB8 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 0041ECBD lea eax, [esp+0x18]
    Push(c, c.edi);  // 0041ECC1 push edi
    Push(c, c.eax);  // 0041ECC2 push eax
    W32(c.esp + 0x34u, 0x0u);  // 0041ECC3 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922B20u), 0x0041ECD1);  // 0041ECCB call [0x00922B20]
    c.ecx = R32(c.eax);  // 0041ECD1 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0041ECD3 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0041ECD7 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 0041ECDA mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 0041ECDE mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0041ECE1 push 0x00
    c.ecx = c.esp + 0x18u;  // 0041ECE3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0041ECE7 push ecx
    c.edx = c.esp + 0x4Cu;  // 0041ECE8 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0041ECEC push edx
    W32(c.esp + 0x28u, c.eax);  // 0041ECED mov [esp+0x28], eax
    CallAt(c, R32(0x9222F0u), 0x0041ECF7);  // 0041ECF1 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0041ECF7 add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 0041ECFA lea ecx, [esp+0x3C]
    c.esi = c.eax;  // 0041ECFE mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0041ED00 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041ED0D);  // 0041ED08 call 0x0011D640
    Push(c, 0x7F50F0u);  // 0041ED0D push 0x7F50F0
    c.ecx = c.esp + 0xCu;  // 0041ED12 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0041ED1B);  // 0041ED16 call 0x0011EB50
    Push(c, 0x0u);  // 0041ED1B push 0x00
    Push(c, 0x0u);  // 0041ED1D push 0x00
    Push(c, 0x75C3B1BCu);  // 0041ED1F push 0x75C3B1BC
    c.eax = c.esp + 0x14u;  // 0041ED24 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0041ED28 push eax
    Push(c, c.esi);  // 0041ED29 push esi
    W32(c.esp + 0x40u, 0x1u);  // 0041ED2A mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221DCu), 0x0041ED38);  // 0041ED32 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041ED38 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0041ED3B lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0041ED3F mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041ED4C);  // 0041ED47 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 0041ED4C mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0041ED53 jz 0x0041ED5A
        c.eax = c.eax + 0x4u;  // 0041ED55 add eax, 0x04
        goto loc_0041ED5C;  // 0041ED58 jmp 0x0041ED5C
    }
    c.eax = 0u;  // 0041ED5A xor eax, eax
loc_0041ED5C:
    c.eax = R32(c.eax);  // 0041ED5C mov eax, [eax]
    Push(c, 0x7AD8C8F5u);  // 0041ED5E push 0x7AD8C8F5
    Push(c, c.eax);  // 0041ED63 push eax
    CallAt(c, R32(0x9221A4u), 0x0041ED6A);  // 0041ED64 call [0x009221A4]
    Push(c, c.edi);  // 0041ED6A push edi
    CallAt(c, R32(0x922540u), 0x0041ED71);  // 0041ED6B call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0041ED71 add esp, 0x0C
    c.eax = 0x75C3B1BCu;  // 0041ED74 mov eax, 0x75C3B1BC
    Push(c, c.eax);  // 0041ED79 push eax
    Push(c, c.ecx);  // 0041ED7A push ecx
    c.eax = c.esp;  // 0041ED7B mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0041ED7D mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 0041ED81 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0041ED88);  // 0041ED83 call 0x0011E570
    Push(c, 0x3F000000u);  // 0041ED88 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0041ED92);  // 0041ED8D call 0x0011E4F0
    Push(c, c.esi);  // 0041ED92 push esi
    CallAt(c, R32(0x922540u), 0x0041ED99);  // 0041ED93 call [0x00922540]
    c.ecx = R32(c.esp + 0x34u);  // 0041ED99 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x10u;  // 0041ED9D add esp, 0x10
    c.edi = Pop(c);  // 0041EDA0 pop edi
    W32(c.fs_base, c.ecx);  // 0041EDA1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041EDA8 pop esi
    c.esp = c.esp + 0x28u;  // 0041EDA9 add esp, 0x28
    return Ret(c);  // 0041EDAC ret
}

// BroLvl_prologue_GetNode_ScrSentient_GetFloat_18_targetname (0041FA70): calls the script interface's GScr_GetNode ("targetname"), the script interface's ScrSentient_GetFloat_18, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, ScrCall_ScrPathNode_GetTarget, ScrCall_ScrPathNode_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's ScrSentient_SetFloat_18; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_GetNode_ScrSentient_GetFloat_18_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0041FA70 push 0xFFFFFFFF
    Push(c, 0x33B4AEu);  // 0041FA72 push 0x33B4AE
    c.eax = R32(c.fs_base);  // 0041FA77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041FA7D push eax
    W32(c.fs_base, c.esp);  // 0041FA7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0041FA85 sub esp, 0x14
    Push(c, c.ebx);  // 0041FA88 push ebx
    Push(c, c.esi);  // 0041FA89 push esi
    Push(c, c.edi);  // 0041FA8A push edi
    Push(c, 0x82DDA8u);  // 0041FA8B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0041FA90 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, 0x0u);  // 0041FA94 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011EB50, 0x0041FAA1);  // 0041FA9C call 0x0011EB50
    Push(c, 0x0u);  // 0041FAA1 push 0x00
    Push(c, 0x0u);  // 0041FAA3 push 0x00
    c.eax = c.esp + 0x18u;  // 0041FAA5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0041FAA9 push eax
    c.ecx = c.esp + 0x40u;  // 0041FAAA lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0041FAAE push ecx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0041FAAF mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221CCu), 0x0041FABA);  // 0041FAB4 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0041FABA add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 0041FAC0 mov [esp+0x0C], eax
    if (ua == ub) {  // 0041FAC4 jnz 0x0041FACE
        W32(c.esp + 0xCu, 0x0u);  // 0041FAC6 mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0x10u;  // 0041FACE lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0041FAD2 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x0041FADC);  // 0041FAD7 call 0x0011D640
    c.esi = R32(c.esp + 0x30u);  // 0041FADC mov esi, [esp+0x30]
    Push(c, c.esi);  // 0041FAE0 push esi
    CallAt(c, R32(0x922DF0u), 0x0041FAE7);  // 0041FAE1 call [0x00922DF0]
    FstpF(c, c.esp + 0x1Cu);  // 0041FAE7 fstp [esp+0x1C]
    Push(c, 0x42000000u);  // 0041FAEB push 0x42000000
    Push(c, c.esi);  // 0041FAF0 push esi
    CallAt(c, R32(0x922DF4u), 0x0041FAF7);  // 0041FAF1 call [0x00922DF4]
    c.esp = c.esp + 0xCu;  // 0041FAF7 add esp, 0x0C
    c.edi = 0x32304Cu;  // 0041FAFA mov edi, 0x32304C
loc_0041FB00:
    c.edx = c.esp + 0xCu;  // 0041FB00 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0041FB04 push edx
    Push(c, c.esi);  // 0041FB05 push esi
    CallAt(c, R32(0x922688u), 0x0041FB0C);  // 0041FB06 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0041FB0C add esp, 0x08
    Push(c, c.edi);  // 0041FB0F push edi
    Push(c, c.ecx);  // 0041FB10 push ecx
    c.eax = c.esp;  // 0041FB11 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0041FB13 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0041FB17 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0041FB1E);  // 0041FB19 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0041FB1E add esp, 0x08
    c.eax = c.esp + 0x10u;  // 0041FB21 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0041FB25 push eax
    c.ecx = c.esp + 0x10u;  // 0041FB26 lea ecx, [esp+0x10]
    CallAt(c, 0x00119A80, 0x0041FB2F);  // 0041FB2A call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 0041FB32 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0041FB36 setnz bl
    CallAt(c, 0x0011D640, 0x0041FB3E);  // 0041FB39 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0041FB40 jz 0x0041FBA7
        Push(c, 0x82DDA8u);  // 0041FB42 push 0x82DDA8
        c.ecx = c.esp + 0x34u;  // 0041FB47 lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x0041FB50);  // 0041FB4B call 0x0011EB50
        c.ecx = c.esp + 0x14u;  // 0041FB50 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0041FB54 push ecx
        c.ecx = c.esp + 0x10u;  // 0041FB55 lea ecx, [esp+0x10]
        W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 0041FB59 mov byte ptr [esp+0x2C], 0x02
        CallAt(c, 0x00119A80, 0x0041FB63);  // 0041FB5E call 0x00119A80
        Push(c, 0x0u);  // 0041FB63 push 0x00
        Push(c, 0x0u);  // 0041FB65 push 0x00
        c.edx = c.esp + 0x38u;  // 0041FB67 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0041FB6B push edx
        Push(c, c.eax);  // 0041FB6C push eax
        W8(c.esp + 0x38u, uint8_t(0x3u));  // 0041FB6D mov byte ptr [esp+0x38], 0x03
        CallAt(c, R32(0x9221CCu), 0x0041FB78);  // 0041FB72 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 0041FB78 add esp, 0x10
        if (c.eax == 0xFFFFFFFFu) {  // 0041FB7E jnz 0x0041FB82
            c.eax = 0u;  // 0041FB80 xor eax, eax
        }
        c.ecx = c.esp + 0x14u;  // 0041FB82 lea ecx, [esp+0x14]
        W32(c.esp + 0xCu, c.eax);  // 0041FB86 mov [esp+0x0C], eax
        W8(c.esp + 0x28u, uint8_t(0x2u));  // 0041FB8A mov byte ptr [esp+0x28], 0x02
        CallAt(c, 0x0011D640, 0x0041FB94);  // 0041FB8F call 0x0011D640
        c.ecx = c.esp + 0x30u;  // 0041FB94 lea ecx, [esp+0x30]
        W8(c.esp + 0x28u, uint8_t(0x0u));  // 0041FB98 mov byte ptr [esp+0x28], 0x00
        CallAt(c, 0x0011D640, 0x0041FBA2);  // 0041FB9D call 0x0011D640
        goto loc_0041FB00;  // 0041FBA2 jmp 0x0041FB00
    }
    c.eax = R32(c.esp + 0x18u);  // 0041FBA7 mov eax, [esp+0x18]
    Push(c, c.eax);  // 0041FBAB push eax
    Push(c, c.esi);  // 0041FBAC push esi
    CallAt(c, R32(0x922DF4u), 0x0041FBB3);  // 0041FBAD call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 0041FBB3 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 0041FBB6 lea ecx, [esp+0x34]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0041FBBA mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041FBC7);  // 0041FBC2 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0041FBC7 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0041FBCB pop edi
    c.esi = Pop(c);  // 0041FBCC pop esi
    W32(c.fs_base, c.ecx);  // 0041FBCD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0041FBD4 pop ebx
    c.esp = c.esp + 0x20u;  // 0041FBD5 add esp, 0x20
    return Ret(c);  // 0041FBD8 ret
}

// BroLvl_prologue_EndOn_GetOrigin (00421B80): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, the script interface's GScr_DoDamage, the script interface's Scr_RandomFloat, Scr_Wait
void BroLvl_prologue_EndOn_GetOrigin(X86Context& c) {
    c.ecx = R32(c.esp + 0x18u);  // 00421B80 mov ecx, [esp+0x18]
    c.eax = R32(0x922EB4u);  // 00421B84 mov eax, [0x00922EB4]
    c.esp = c.esp - 0x24u;  // 00421B89 sub esp, 0x24
    if (c.ecx == c.eax) goto loc_00421BAD;  // 00421B8E jz 0x00421BAD
    c.eax = R32(0x921CBCu);  // 00421B90 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00421B97 jz 0x00421B9E
        c.eax = c.eax + 0x4u;  // 00421B99 add eax, 0x04
        goto loc_00421BA0;  // 00421B9C jmp 0x00421BA0
    }
    c.eax = 0u;  // 00421B9E xor eax, eax
loc_00421BA0:
    c.eax = R32(c.eax);  // 00421BA0 mov eax, [eax]
    Push(c, c.ecx);  // 00421BA2 push ecx
    Push(c, c.eax);  // 00421BA3 push eax
    CallAt(c, R32(0x922188u), 0x00421BAA);  // 00421BA4 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00421BAA add esp, 0x08
loc_00421BAD:
    c.eax = R32(c.esp + 0x38u);  // 00421BAD mov eax, [esp+0x38]
    W32(c.esp + 0x38u, c.eax);  // 00421BB1 mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00421BB5 movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.eax);  // 00421BBB mov [esp+0x3C], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 00421BBF mulss xmm0, [esp+0x3C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00421BC5 movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 00421BCB mov eax, [esp+0x38]
    W32(c.esp + 0x38u, c.eax);  // 00421BCF mov [esp+0x38], eax
    W32(c.esp + 0x4u, c.eax);  // 00421BD3 mov [esp+0x04], eax
    goto loc_00421BE0;  // 00421BD7 jmp 0x00421BE0
loc_00421BE0:
    c.eax = R32(0x921CD0u);  // 00421BE0 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00421BE5 push eax
    c.ecx = c.esp + 0x1Cu;  // 00421BE6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00421BEA push ecx
    CallAt(c, R32(0x922B20u), 0x00421BF1);  // 00421BEB call [0x00922B20]
    c.edx = R32(c.eax);  // 00421BF1 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 00421BF3 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 00421BF7 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 00421BFA mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 00421BFE mov edx, [eax+0x08]
    c.eax = c.esp + 0x14u;  // 00421C01 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00421C05 push eax
    c.ecx = c.esp + 0x38u;  // 00421C06 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00421C0A push ecx
    W32(c.esp + 0x24u, c.edx);  // 00421C0B mov [esp+0x24], edx
    CallAt(c, R32(0x92226Cu), 0x00421C15);  // 00421C0F call [0x0092226C]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00421C15 movss xmm0, dword ptr [esp+0x14]
    FstpF(c, c.esp + 0x10u);  // 00421C1B fstp [esp+0x10]
    c.edx = R32(c.esp + 0x10u);  // 00421C1F mov edx, [esp+0x10]
    c.esp = c.esp + 0x10u;  // 00421C23 add esp, 0x10
    W32(c.esp + 0x8u, c.edx);  // 00421C26 mov [esp+0x08], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x8u)) {  // 00421C2F jbe 0x00421C38
        c.eax = 0x1u;  // 00421C31 mov eax, 0x01
        goto loc_00421C3A;  // 00421C36 jmp 0x00421C3A
    }
    c.eax = 0u;  // 00421C38 xor eax, eax
loc_00421C3A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00421C3A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00421C45 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00421C49 jnp 0x00421CA2
        LoadSS(c, 0, R32(c.esp));  // 00421C4B movss xmm0, dword ptr [esp]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x38u);  // 00421C50 divss xmm0, [esp+0x38]
        LoadSS(c, 1, R32(0x83EB20u));  // 00421C56 movss xmm1, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00421C5E subss xmm1, xmm0
        W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 00421C62 movss [esp+0x3C], xmm1
        c.eax = R32(c.esp + 0x3Cu);  // 00421C68 mov eax, [esp+0x3C]
        c.ecx = c.esp + 0x2Cu;  // 00421C6C lea ecx, [esp+0x2C]
        W32(c.esp + 0x8u, c.eax);  // 00421C70 mov [esp+0x08], eax
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 00421C74 movss xmm0, dword ptr [esp+0x08]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC30u));  // 00421C7A mulss xmm0, [0x0083EC30]
        c.eax = R32(0x921CD0u);  // 00421C82 mov eax, [0x00921CD0]
        Push(c, c.ecx);  // 00421C87 push ecx
        Push(c, c.ecx);  // 00421C88 push ecx
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00421C89 cvttss2si edx, xmm0
        c.xmm[0].f[0] = float(int32_t(c.edx));  // 00421C8D cvtsi2ss xmm0, edx
        W32(c.esp, c.xmm[0].u[0]);  // 00421C91 movss [esp], xmm0
        Push(c, c.eax);  // 00421C96 push eax
        CallAt(c, R32(0x922558u), 0x00421C9D);  // 00421C97 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 00421C9D add esp, 0x0C
        goto loc_00421CB0;  // 00421CA0 jmp 0x00421CB0
    }
    LoadSS(c, 0, R32(0x83EB24u));  // 00421CA2 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00421CAA movss [esp+0x3C], xmm0
loc_00421CB0:
    Push(c, 0x3E800000u);  // 00421CB0 push 0x3E800000
    CallAt(c, R32(0x922230u), 0x00421CBB);  // 00421CB5 call [0x00922230]
    c.ecx = R32(c.esp + 0x40u);  // 00421CBB mov ecx, [esp+0x40]
    W32(c.esp + 0xCu, c.ecx);  // 00421CBF mov [esp+0x0C], ecx
    x87_push(c, double(F(c.esp + 0xCu)));  // 00421CC3 fld [esp+0x0C]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00421CC7 fadd st0, st1
    FstpF(c, c.esp);  // 00421CC9 fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00421CCC fstp st0
    CallAt(c, 0x0011E4F0, 0x00421CD3);  // 00421CCE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00421CD3 add esp, 0x04
    goto loc_00421BE0;  // 00421CD6 jmp 0x00421BE0
}

// BroLvl_prologue_DynArray_Shuffle_DynArray_Resize (004314E0): calls DynArray_Shuffle, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait, Scr_Free; in an SEH frame, its script strings released
void BroLvl_prologue_DynArray_Shuffle_DynArray_Resize(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004314E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004314E6 push 0xFFFFFFFF
    Push(c, 0x33C1B0u);  // 004314E8 push 0x33C1B0
    Push(c, c.eax);  // 004314ED push eax
    W32(c.fs_base, c.esp);  // 004314EE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 004314F5 push ebx
    Push(c, c.ebp);  // 004314F6 push ebp
    Push(c, c.esi);  // 004314F7 push esi
    Push(c, c.edi);  // 004314F8 push edi
    c.eax = c.esp + 0x24u;  // 004314F9 lea eax, [esp+0x24]
    c.edi = 0u;  // 004314FD xor edi, edi
    Push(c, c.eax);  // 004314FF push eax
    W32(c.esp + 0x1Cu, c.edi);  // 00431500 mov [esp+0x1C], edi
    CallAt(c, 0x001A95E0, 0x00431509);  // 00431504 call 0x001A95E0
    c.edx = R32(c.esp + 0x40u);  // 00431509 mov edx, [esp+0x40]
    c.eax = 0u;  // 0043150D xor eax, eax
    c.esp = c.esp + 0x4u;  // 0043150F add esp, 0x04
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.edi)) ? 1u : 0u);  // 00431514 setnle al
    if (c.eax == c.edi) goto loc_004315C5;  // 00431519 jz 0x004315C5
    c.ebx = R32(c.esp + 0x38u);  // 0043151F mov ebx, [esp+0x38]
    c.ebp = R32(c.esp + 0x34u);  // 00431523 mov ebp, [esp+0x34]
loc_00431527:
    if (c.edi < R32(c.esp + 0x2Cu)) {  // 0043152B jnb 0x00431536
        c.ecx = R32(c.esp + 0x24u);  // 0043152D mov ecx, [esp+0x24]
        c.eax = c.ecx + c.edi * 4;  // 00431531 lea eax, [ecx+edi*4]
        goto loc_0043154E;  // 00431534 jmp 0x0043154E
    }
    c.eax = c.edi + 0x1u;  // 00431536 lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 00431539 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0043153C push edx
    Push(c, c.eax);  // 0043153D push eax
    c.ecx = c.esp + 0x2Cu;  // 0043153E lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00431547);  // 00431542 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00431547 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi * 4;  // 0043154B lea eax, [eax+edi*4]
loc_0043154E:
    c.esi = R32(c.eax);  // 0043154E mov esi, [eax]
    Push(c, 0x18u);  // 00431550 push 0x18
    CallAt(c, R32(0x922928u), 0x00431558);  // 00431552 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00431558 add esp, 0x04
    if (c.eax != 0) {  // 0043155D jz 0x00431580
        c.edx = R32(c.esp + 0x30u);  // 0043155F mov edx, [esp+0x30]
        c.ecx = c.eax + 0xCu;  // 00431563 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 00431566 mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x420E10u);  // 0043156C mov dword ptr [eax+0x04], 0x420E10
        W32(c.eax + 0x8u, c.esi);  // 00431573 mov [eax+0x08], esi
        W32(c.ecx, c.edx);  // 00431576 mov [ecx], edx
        W32(c.ecx + 0x4u, c.ebp);  // 00431578 mov [ecx+0x04], ebp
        W32(c.ecx + 0x8u, c.ebx);  // 0043157B mov [ecx+0x08], ebx
        goto loc_00431582;  // 0043157E jmp 0x00431582
    }
    c.eax = 0u;  // 00431580 xor eax, eax
loc_00431582:
    Push(c, 0x0u);  // 00431582 push 0x00
    Push(c, c.eax);  // 00431584 push eax
    Push(c, c.esi);  // 00431585 push esi
    Push(c, 0x0u);  // 00431586 push 0x00
    Push(c, 0x0u);  // 00431588 push 0x00
    Push(c, 0x0u);  // 0043158A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00431592);  // 0043158C call [0x0092216C]
    Push(c, 0x3E800000u);  // 00431592 push 0x3E800000
    CallAt(c, R32(0x922230u), 0x0043159D);  // 00431597 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0043159D fadd [0x0083EBF8]
    c.esp = c.esp + 0x18u;  // 004315A3 add esp, 0x18
    FstpF(c, c.esp);  // 004315A6 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004315AE);  // 004315A9 call 0x0011E4F0
    c.edx = R32(c.esp + 0x40u);  // 004315AE mov edx, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 004315B2 add esp, 0x04
    c.edi = c.edi + 1u;  // 004315B5 inc edi
    c.eax = 0u;  // 004315B6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 004315BA setl al
    if (c.eax != 0) goto loc_00431527;  // 004315BF jnz 0x00431527
loc_004315C5:
    c.eax = R32(c.esp + 0x24u);  // 004315C5 mov eax, [esp+0x24]
    ua = c.eax;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004315CB mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 004315D3 jz 0x004315DE
        Push(c, c.eax);  // 004315D5 push eax
        CallAt(c, 0x002F5E10, 0x004315DB);  // 004315D6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004315DB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004315DE mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004315E2 pop edi
    c.esi = Pop(c);  // 004315E3 pop esi
    c.ebp = Pop(c);  // 004315E4 pop ebp
    W32(c.fs_base, c.ecx);  // 004315E5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004315EC pop ebx
    c.esp = c.esp + 0xCu;  // 004315ED add esp, 0x0C
    return Ret(c);  // 004315F0 ret
}

// BroLvl_prologue_EndOn_FindZone_prologue_zone01 (00433AB0): calls the script interface's Scr_EndOn, the script interface's GScr_FindZone ("prologue_zone01"), the script interface's GScr_IsZoneLoaded, Scr_Wait, the script interface's GScr_IsZoneLoaded, the script interface's ScrIface_Alloc, AeThreadFunctor4_ent_vec_vec_vec_PROLOGUE_Ctor, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_prologue_EndOn_FindZone_prologue_zone01(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00433AB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00433AB6 push 0xFFFFFFFF
    Push(c, 0x33C3DCu);  // 00433AB8 push 0x33C3DC
    Push(c, c.eax);  // 00433ABD push eax
    c.eax = R32(0x921CBCu);  // 00433ABE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 00433AC3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00433ACA sub esp, 0x28
    ua = c.eax;
    Push(c, c.esi);  // 00433ACF push esi
    if (ua != 0) {  // 00433AD0 jz 0x00433AD7
        c.eax = c.eax + 0x4u;  // 00433AD2 add eax, 0x04
        goto loc_00433AD9;  // 00433AD5 jmp 0x00433AD9
    }
    c.eax = 0u;  // 00433AD7 xor eax, eax
loc_00433AD9:
    c.eax = R32(c.eax);  // 00433AD9 mov eax, [eax]
    Push(c, 0x9F4A548Au);  // 00433ADB push 0x9F4A548A
    Push(c, c.eax);  // 00433AE0 push eax
    CallAt(c, R32(0x922188u), 0x00433AE7);  // 00433AE1 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00433AE7 add esp, 0x08
    Push(c, 0x7F66E8u);  // 00433AEA push 0x7F66E8
    c.ecx = c.esp + 0x8u;  // 00433AEF lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00433AF8);  // 00433AF3 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00433AF8 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00433AFC push eax
    W32(c.esp + 0x38u, 0x0u);  // 00433AFD mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x922494u), 0x00433B0B);  // 00433B05 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 00433B0B add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 00433B0E lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00433B12 mov esi, eax
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00433B14 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00433B21);  // 00433B1C call 0x0011D640
    Push(c, c.esi);  // 00433B21 push esi
    CallAt(c, R32(0x9224A0u), 0x00433B28);  // 00433B22 call [0x009224A0]
    c.esp = c.esp + 0x4u;  // 00433B28 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00433B48;  // 00433B2D jz 0x00433B48
loc_00433B30:
    Push(c, 0x3F000000u);  // 00433B30 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00433B3A);  // 00433B35 call 0x0011E4F0
    Push(c, c.esi);  // 00433B3A push esi
    CallAt(c, R32(0x9224A0u), 0x00433B41);  // 00433B3B call [0x009224A0]
    c.esp = c.esp + 0x8u;  // 00433B41 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00433B30;  // 00433B46 jnz 0x00433B30
loc_00433B48:
    c.eax = R32(0x921CBCu);  // 00433B48 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00433B4F jz 0x00433B56
        c.eax = c.eax + 0x4u;  // 00433B51 add eax, 0x04
        goto loc_00433B58;  // 00433B54 jmp 0x00433B58
    }
    c.eax = 0u;  // 00433B56 xor eax, eax
loc_00433B58:
    LoadSS(c, 0, R32(0x7F66E4u));  // 00433B58 movss xmm0, dword ptr [0x007F66E4]
    LoadSS(c, 1, R32(0x7F66E0u));  // 00433B60 movss xmm1, dword ptr [0x007F66E0]
    c.esi = R32(c.eax);  // 00433B68 mov esi, [eax]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00433B6A movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x7F66DCu));  // 00433B70 movss xmm0, dword ptr [0x007F66DC]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00433B78 movss [esp+0x0C], xmm0
    c.xmm[0] = X86Xmm{};  // 00433B7E xorps xmm0, xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00433B81 movss [esp+0x10], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00433B87 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x7F66D8u));  // 00433B8D movss xmm0, dword ptr [0x007F66D8]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00433B95 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x7F66D4u));  // 00433B9B movss xmm0, dword ptr [0x007F66D4]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00433BA3 movss [esp+0x14], xmm1
    LoadSS(c, 1, R32(0x7F66D0u));  // 00433BA9 movss xmm1, dword ptr [0x007F66D0]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00433BB1 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7F66CCu));  // 00433BB7 movss xmm0, dword ptr [0x007F66CC]
    Push(c, 0x30u);  // 00433BBF push 0x30
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00433BC1 movss [esp+0x1C], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00433BC7 movss [esp+0x2C], xmm0
    W32(c.esp + 0x8u, c.esi);  // 00433BCD mov [esp+0x08], esi
    CallAt(c, R32(0x922928u), 0x00433BD7);  // 00433BD1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00433BD7 add esp, 0x04
    if (c.eax != 0) {  // 00433BDC jz 0x00433C00
        c.ecx = c.esp + 0x8u;  // 00433BDE lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00433BE2 push ecx
        c.edx = c.esp + 0x18u;  // 00433BE3 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00433BE7 push edx
        c.ecx = c.esp + 0x28u;  // 00433BE8 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 00433BEC push ecx
        c.edx = c.esp + 0x10u;  // 00433BED lea edx, [esp+0x10]
        Push(c, c.edx);  // 00433BF1 push edx
        Push(c, 0x42F940u);  // 00433BF2 push 0x42F940
        c.ecx = c.eax;  // 00433BF7 mov ecx, eax
        CallAt(c, 0x00459540, 0x00433BFE);  // 00433BF9 call 0x00459540
        goto loc_00433C02;  // 00433BFE jmp 0x00433C02
    }
    c.eax = 0u;  // 00433C00 xor eax, eax
loc_00433C02:
    Push(c, 0x0u);  // 00433C02 push 0x00
    Push(c, c.eax);  // 00433C04 push eax
    Push(c, c.esi);  // 00433C05 push esi
    Push(c, 0x0u);  // 00433C06 push 0x00
    Push(c, 0x0u);  // 00433C08 push 0x00
    Push(c, 0x0u);  // 00433C0A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00433C12);  // 00433C0C call [0x0092216C]
    c.ecx = R32(c.esp + 0x44u);  // 00433C12 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 00433C16 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00433C19 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00433C20 pop esi
    c.esp = c.esp + 0x34u;  // 00433C21 add esp, 0x34
    return Ret(c);  // 00433C24 ret
}

// BroLvl_prologue_StartThread_ent_str_str_i_str_str_PROLOGUE_WaitTill_event4_germans (00434E40): calls Scr_StartThread_ent_str_str_i_str_str_PROLOGUE ("event4_germans"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("event4_germans"), BroLvl_prologue_StartThreadsOnArgs ("event4_germans_ai"); threads of BroScr_SpawnerGroupManagerCall_3, BroScr_StopManagerEntsByName_3; in an SEH frame, its script strings released
void BroLvl_prologue_StartThread_ent_str_str_i_str_str_PROLOGUE_WaitTill_event4_germans(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00434E40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00434E46 push 0xFFFFFFFF
    Push(c, 0x33C52Au);  // 00434E48 push 0x33C52A
    Push(c, c.eax);  // 00434E4D push eax
    c.eax = R32(0x921CBCu);  // 00434E4E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 00434E53 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00434E5A sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 00434E5F push esi
    if (ua != 0) {  // 00434E60 jz 0x00434E67
        c.esi = c.eax + 0x4u;  // 00434E62 lea esi, [eax+0x04]
        goto loc_00434E69;  // 00434E65 jmp 0x00434E69
    }
    c.esi = 0u;  // 00434E67 xor esi, esi
loc_00434E69:
    Push(c, 0x7F6858u);  // 00434E69 push 0x7F6858
    c.ecx = c.esp + 0x8u;  // 00434E6E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00434E77);  // 00434E72 call 0x0011EB50
    Push(c, 0x922E90u);  // 00434E77 push 0x922E90
    Push(c, 0x922E90u);  // 00434E7C push 0x922E90
    Push(c, 0x922EBCu);  // 00434E81 push 0x922EBC
    Push(c, 0x922E90u);  // 00434E86 push 0x922E90
    Push(c, c.eax);  // 00434E8B push eax
    Push(c, c.ecx);  // 00434E8C push ecx
    c.ecx = R32(c.esi);  // 00434E8D mov ecx, [esi]
    c.eax = c.esp;  // 00434E8F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00434E91 mov [esp+0x24], esp
    Push(c, 0x159530u);  // 00434E95 push 0x159530
    Push(c, 0x0u);  // 00434E9A push 0x00
    Push(c, 0x0u);  // 00434E9C push 0x00
    Push(c, 0x0u);  // 00434E9E push 0x00
    Push(c, 0x0u);  // 00434EA0 push 0x00
    W32(c.esp + 0x44u, 0x0u);  // 00434EA2 mov dword ptr [esp+0x44], 0x00
    W32(c.eax, c.ecx);  // 00434EAA mov [eax], ecx
    CallAt(c, 0x0045AF50, 0x00434EB1);  // 00434EAC call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 00434EB1 add esp, 0x2C
    c.ecx = c.esp + 0x4u;  // 00434EB4 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00434EB8 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00434EC5);  // 00434EC0 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00434EC5 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00434ECC jz 0x00434ED3
        c.ecx = c.eax + 0x4u;  // 00434ECE lea ecx, [eax+0x04]
        goto loc_00434ED5;  // 00434ED1 jmp 0x00434ED5
    }
    c.ecx = 0u;  // 00434ED3 xor ecx, ecx
loc_00434ED5:
    c.edx = R32(c.ecx);  // 00434ED5 mov edx, [ecx]
    c.eax = 0xC9FE433Du;  // 00434ED7 mov eax, 0xC9FE433D
    Push(c, c.eax);  // 00434EDC push eax
    Push(c, c.ecx);  // 00434EDD push ecx
    c.eax = c.esp;  // 00434EDE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00434EE0 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00434EE4 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00434EEB);  // 00434EE6 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00434EEB mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00434EF0 add esp, 0x08
    if (c.eax != 0) {  // 00434EF5 jz 0x00434EFC
        c.esi = c.eax + 0x4u;  // 00434EF7 lea esi, [eax+0x04]
        goto loc_00434EFE;  // 00434EFA jmp 0x00434EFE
    }
    c.esi = 0u;  // 00434EFC xor esi, esi
loc_00434EFE:
    Push(c, 0x7F6858u);  // 00434EFE push 0x7F6858
    c.ecx = c.esp + 0xCu;  // 00434F03 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00434F0C);  // 00434F07 call 0x0011EB50
    Push(c, c.eax);  // 00434F0C push eax
    Push(c, c.ecx);  // 00434F0D push ecx
    c.ecx = R32(c.esi);  // 00434F0E mov ecx, [esi]
    c.eax = c.esp;  // 00434F10 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00434F12 mov [esp+0x14], esp
    Push(c, 0x13C0D0u);  // 00434F16 push 0x13C0D0
    Push(c, 0x0u);  // 00434F1B push 0x00
    Push(c, 0x0u);  // 00434F1D push 0x00
    Push(c, 0x0u);  // 00434F1F push 0x00
    Push(c, 0x0u);  // 00434F21 push 0x00
    W32(c.esp + 0x34u, 0x1u);  // 00434F23 mov dword ptr [esp+0x34], 0x01
    W32(c.eax, c.ecx);  // 00434F2B mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00434F32);  // 00434F2D call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00434F32 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 00434F35 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00434F39 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00434F46);  // 00434F41 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00434F46 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00434F4D jz 0x00434F54
        c.esi = c.eax + 0x4u;  // 00434F4F lea esi, [eax+0x04]
        goto loc_00434F56;  // 00434F52 jmp 0x00434F56
    }
    c.esi = 0u;  // 00434F54 xor esi, esi
loc_00434F56:
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00434F56 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ecx);  // 00434F5E push ecx
    c.eax = c.esp;  // 00434F5F mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00434F61 mov [esp+0x10], esp
    Push(c, c.ecx);  // 00434F65 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00434F66 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00434F6A movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x14u, c.esp);  // 00434F72 mov [esp+0x14], esp
    c.eax = c.esp;  // 00434F76 mov eax, esp
    Push(c, c.ecx);  // 00434F78 push ecx
    c.ecx = c.esp;  // 00434F79 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00434F7B mov [esp+0x18], esp
    Push(c, 0x7F6844u);  // 00434F7F push 0x7F6844
    W32(c.eax, c.xmm[0].u[0]);  // 00434F84 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00434F8D);  // 00434F88 call 0x0011EB50
    c.edx = R32(c.esi);  // 00434F8D mov edx, [esi]
    Push(c, c.ecx);  // 00434F8F push ecx
    c.eax = c.esp;  // 00434F90 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00434F92 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00434F96 mov [eax], edx
    CallAt(c, 0x004309B0, 0x00434F9D);  // 00434F98 call 0x004309B0
    c.ecx = R32(c.esp + 0x20u);  // 00434F9D mov ecx, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 00434FA1 add esp, 0x10
    W32(c.fs_base, c.ecx);  // 00434FA4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00434FAB pop esi
    c.esp = c.esp + 0x18u;  // 00434FAC add esp, 0x18
    return Ret(c);  // 00434FAF ret
}

// BroLvl_prologue_GetOrigin_SetOrigin (00436520): calls the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, the script interface's GScr_LinkTo, ScrIface_Jump9E8, BroLvl_prologue_KeyTable_GetArrayOrAdd, DynArray_Resize4_PROLOGUE, the script interface's GScr_StopSound, ScrIface_Jump9E8, BroLvl_prologue_KeyTable_GetArrayOrAdd, DynArray_Resize4_PROLOGUE, the script interface's GScr_StopSound, Scr_WaitTill, ScrIface_Jump9E8, BroLvl_prologue_KeyTable_GetArrayOrAdd, DynArray_Resize4_PROLOGUE, the script interface's GScr_StopSound
void BroLvl_prologue_GetOrigin_SetOrigin(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00436520 sub esp, 0x0C
    Push(c, c.esi);  // 00436523 push esi
    c.esi = R32(c.esp + 0x14u);  // 00436524 mov esi, [esp+0x14]
    Push(c, c.edi);  // 00436528 push edi
    c.eax = c.esp + 0x8u;  // 00436529 lea eax, [esp+0x08]
    Push(c, c.esi);  // 0043652D push esi
    Push(c, c.eax);  // 0043652E push eax
    CallAt(c, R32(0x922B20u), 0x00436535);  // 0043652F call [0x00922B20]
    c.edx = R32(c.eax);  // 00436535 mov edx, [eax]
    c.edi = R32(c.esp + 0x24u);  // 00436537 mov edi, [esp+0x24]
    Push(c, c.ecx);  // 0043653B push ecx
    c.ecx = c.esp;  // 0043653C mov ecx, esp
    W32(c.ecx, c.edx);  // 0043653E mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00436540 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00436543 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00436546 mov [ecx+0x04], edx
    Push(c, c.edi);  // 00436549 push edi
    W32(c.ecx + 0x8u, c.eax);  // 0043654A mov [ecx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x00436553);  // 0043654D call [0x00922B24]
    Push(c, c.esi);  // 00436553 push esi
    Push(c, c.edi);  // 00436554 push edi
    CallAt(c, R32(0x9224FCu), 0x0043655B);  // 00436555 call [0x009224FC]
    Push(c, c.edi);  // 0043655B push edi
    CallAt(c, 0x0011DB20, 0x00436561);  // 0043655C call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 00436561 add esp, 0x1C
    if (c.eax == 0) {  // 00436566 jnz 0x0043656D
        c.eax = 0x922E94u;  // 00436568 mov eax, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 0043656D push 0x78250ED9
    c.ecx = c.eax;  // 00436572 mov ecx, eax
    CallAt(c, 0x0045CC20, 0x00436579);  // 00436574 call 0x0045CC20
    c.esi = c.eax;  // 00436579 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0043657B mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00436580 jnbe 0x0043658D
        Push(c, 0x4u);  // 00436582 push 0x04
        Push(c, 0x1u);  // 00436584 push 0x01
        c.ecx = c.esi;  // 00436586 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0043658D);  // 00436588 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 0043658D mov esi, [esi]
    c.esi = R32(c.esi);  // 0043658F mov esi, [esi]
    Push(c, c.esi);  // 00436591 push esi
    CallAt(c, R32(0x9221ECu), 0x00436598);  // 00436592 call [0x009221EC]
    Push(c, c.edi);  // 00436598 push edi
    CallAt(c, 0x0011DB20, 0x0043659E);  // 00436599 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 0043659E add esp, 0x08
    if (c.eax == 0) {  // 004365A3 jnz 0x004365AA
        c.eax = 0x922E94u;  // 004365A5 mov eax, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 004365AA push 0x78250ED9
    c.ecx = c.eax;  // 004365AF mov ecx, eax
    CallAt(c, 0x0045CC20, 0x004365B6);  // 004365B1 call 0x0045CC20
    c.esi = c.eax;  // 004365B6 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 004365BC jnbe 0x004365C9
        Push(c, 0x5u);  // 004365BE push 0x05
        Push(c, 0x2u);  // 004365C0 push 0x02
        c.ecx = c.esi;  // 004365C2 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x004365C9);  // 004365C4 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 004365C9 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004365CB add eax, 0x04
    c.eax = R32(c.eax);  // 004365CE mov eax, [eax]
    Push(c, c.eax);  // 004365D0 push eax
    CallAt(c, R32(0x9221ECu), 0x004365D7);  // 004365D1 call [0x009221EC]
    c.eax = R32(0x921CBCu);  // 004365D7 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 004365DC add esp, 0x04
    if (c.eax != 0) {  // 004365E1 jz 0x004365E8
        c.ecx = c.eax + 0x4u;  // 004365E3 lea ecx, [eax+0x04]
        goto loc_004365EA;  // 004365E6 jmp 0x004365EA
    }
    c.ecx = 0u;  // 004365E8 xor ecx, ecx
loc_004365EA:
    c.eax = 0x7AD8C8F5u;  // 004365EA mov eax, 0x7AD8C8F5
    Push(c, c.eax);  // 004365EF push eax
    Push(c, c.ecx);  // 004365F0 push ecx
    c.ecx = R32(c.ecx);  // 004365F1 mov ecx, [ecx]
    c.eax = c.esp;  // 004365F3 mov eax, esp
    W32(c.eax, c.ecx);  // 004365F5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004365FC);  // 004365F7 call 0x0011E570
    Push(c, c.edi);  // 004365FC push edi
    CallAt(c, 0x0011DB20, 0x00436602);  // 004365FD call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 00436602 add esp, 0x0C
    if (c.eax == 0) {  // 00436607 jnz 0x0043660E
        c.eax = 0x922E94u;  // 00436609 mov eax, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 0043660E push 0x78250ED9
    c.ecx = c.eax;  // 00436613 mov ecx, eax
    CallAt(c, 0x0045CC20, 0x0043661A);  // 00436615 call 0x0045CC20
    c.esi = c.eax;  // 0043661A mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 00436620 jnbe 0x0043662D
        Push(c, 0x6u);  // 00436622 push 0x06
        Push(c, 0x3u);  // 00436624 push 0x03
        c.ecx = c.esi;  // 00436626 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0043662D);  // 00436628 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 0043662D mov esi, [esi]
    c.edx = R32(c.esi + 0x8u);  // 0043662F mov edx, [esi+0x08]
    c.esi = c.esi + 0x8u;  // 00436632 add esi, 0x08
    Push(c, c.edx);  // 00436635 push edx
    CallAt(c, R32(0x9221ECu), 0x0043663C);  // 00436636 call [0x009221EC]
    c.esp = c.esp + 0x4u;  // 0043663C add esp, 0x04
    c.edi = Pop(c);  // 0043663F pop edi
    c.esi = Pop(c);  // 00436640 pop esi
    c.esp = c.esp + 0xCu;  // 00436641 add esp, 0x0C
    return Ret(c);  // 00436644 ret
}

// BroLvl_prologue_Spawn_RandomIntRange_script_origin (00447B10): calls the script interface's GScr_Spawn ("script_origin"), the script interface's Scr_RandomIntRange (3 times), the script interface's ScrEnt_SetOrigin, the script interface's Scr_RandomFloat, Scr_Wait, StringMap_Index_PROLOGUE_461120, the script interface's GScr_PlaySound, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_prologue_Spawn_RandomIntRange_script_origin(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00447B10 push 0xFFFFFFFF
    Push(c, 0x33CFB2u);  // 00447B12 push 0x33CFB2
    c.eax = R32(c.fs_base);  // 00447B17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00447B1D push eax
    W32(c.fs_base, c.esp);  // 00447B1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00447B25 sub esp, 0x10
    Push(c, c.ebx);  // 00447B28 push ebx
    Push(c, c.ebp);  // 00447B29 push ebp
    Push(c, c.esi);  // 00447B2A push esi
    Push(c, c.edi);  // 00447B2B push edi
    Push(c, 0x83AB88u);  // 00447B2C push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00447B31 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00447B3A);  // 00447B35 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00447B3A xorps xmm0, xmm0
    Push(c, 0x0u);  // 00447B3D push 0x00
    c.eax = c.esp + 0x18u;  // 00447B3F lea eax, [esp+0x18]
    Push(c, c.eax);  // 00447B43 push eax
    c.ecx = c.esp + 0x18u;  // 00447B44 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00447B48 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 00447B49 mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00447B51 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00447B57 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00447B5D movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222F0u), 0x00447B69);  // 00447B63 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00447B69 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00447B6C lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00447B70 mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00447B72 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00447B7F);  // 00447B7A call 0x0011D640
    c.eax = R32(c.esp + 0x50u);  // 00447B7F mov eax, [esp+0x50]
    ua = c.eax;
    c.ebx = uint32_t(sse_cvtt(F(c.esp + 0x38u)));  // 00447B85 cvttss2si ebx, [esp+0x38]
    c.ebp = uint32_t(sse_cvtt(F(c.esp + 0x44u)));  // 00447B8B cvttss2si ebp, [esp+0x44]
    if (ua == 0) goto loc_00447C5D;  // 00447B91 jz 0x00447C5D
    c.edx = R32(c.esp + 0x54u);  // 00447B97 mov edx, [esp+0x54]
    W32(c.esp + 0x50u, c.edx);  // 00447B9B mov [esp+0x50], edx
loc_00447BA0:
    Push(c, c.ebp);  // 00447BA0 push ebp
    Push(c, c.ebx);  // 00447BA1 push ebx
    CallAt(c, R32(0x922234u), 0x00447BA8);  // 00447BA2 call [0x00922234]
    c.edi = c.eax;  // 00447BA8 mov edi, eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x50u)));  // 00447BAA cvttss2si eax, [esp+0x50]
    Push(c, c.eax);  // 00447BB0 push eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x48u)));  // 00447BB1 cvttss2si eax, [esp+0x48]
    Push(c, c.eax);  // 00447BB7 push eax
    CallAt(c, R32(0x922234u), 0x00447BBE);  // 00447BB8 call [0x00922234]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00447BBE cvtsi2ss xmm0, edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00447BC2 movss [esp+0x24], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00447BC8 cvtsi2ss xmm0, eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x5Cu)));  // 00447BCC cvttss2si eax, [esp+0x5C]
    Push(c, c.eax);  // 00447BD2 push eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x54u)));  // 00447BD3 cvttss2si eax, [esp+0x54]
    Push(c, c.eax);  // 00447BD9 push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00447BDA movss [esp+0x30], xmm0
    CallAt(c, R32(0x922234u), 0x00447BE6);  // 00447BE0 call [0x00922234]
    c.ecx = R32(c.esp + 0x2Cu);  // 00447BE6 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 00447BEA mov edx, [esp+0x30]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00447BEE cvtsi2ss xmm0, eax
    c.esp = c.esp + 0xCu;  // 00447BF2 add esp, 0x0C
    c.eax = c.esp;  // 00447BF5 mov eax, esp
    W32(c.eax, c.ecx);  // 00447BF7 mov [eax], ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00447BF9 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 00447BFF mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 00447C03 mov [eax+0x04], edx
    Push(c, c.esi);  // 00447C06 push esi
    W32(c.eax + 0x8u, c.ecx);  // 00447C07 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x00447C10);  // 00447C0A call [0x00922B24]
    c.edx = R32(c.esp + 0x68u);  // 00447C10 mov edx, [esp+0x68]
    Push(c, c.edx);  // 00447C14 push edx
    CallAt(c, R32(0x922230u), 0x00447C1B);  // 00447C15 call [0x00922230]
    x87_push(c, double(F(c.esp + 0x64u)));  // 00447C1B fld [esp+0x64]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00447C1F fadd st0, st1
    c.esp = c.esp + 0x10u;  // 00447C21 add esp, 0x10
    FstpF(c, c.esp);  // 00447C24 fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00447C27 fstp st0
    CallAt(c, 0x0011E4F0, 0x00447C2E);  // 00447C29 call 0x0011E4F0
    c.ecx = R32(0x921CBCu);  // 00447C2E mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 00447C34 add esp, 0x04
    c.eax = c.esp + 0x34u;  // 00447C37 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00447C3B push eax
    c.ecx = c.ecx + 0x57Cu;  // 00447C3C add ecx, 0x57C
    CallAt(c, 0x00461120, 0x00447C47);  // 00447C42 call 0x00461120
    Push(c, 0x0u);  // 00447C47 push 0x00
    Push(c, 0x0u);  // 00447C49 push 0x00
    Push(c, 0x0u);  // 00447C4B push 0x00
    Push(c, c.eax);  // 00447C4D push eax
    Push(c, c.esi);  // 00447C4E push esi
    CallAt(c, R32(0x9221DCu), 0x00447C55);  // 00447C4F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00447C55 add esp, 0x14
    goto loc_00447BA0;  // 00447C58 jmp 0x00447BA0
loc_00447C5D:
    Push(c, c.esi);  // 00447C5D push esi
    CallAt(c, R32(0x922540u), 0x00447C64);  // 00447C5E call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 00447C64 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00447C68 add esp, 0x04
    c.edi = Pop(c);  // 00447C6B pop edi
    c.esi = Pop(c);  // 00447C6C pop esi
    c.ebp = Pop(c);  // 00447C6D pop ebp
    W32(c.fs_base, c.ecx);  // 00447C6E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00447C75 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00447C76 add esp, 0x1C
    return Ret(c);  // 00447C79 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041DB80) { decomp::BroLvl_prologue_SpawnVehicleDrone_Wait_Stuka_FlyBy_1(ctx); }
DECOMP_FUNC(0041EC30) { decomp::BroLvl_prologue_GetOrigin_Wait_script_origin(ctx); }
DECOMP_FUNC(0041FA70) { decomp::BroLvl_prologue_GetNode_ScrSentient_GetFloat_18_targetname(ctx); }
DECOMP_FUNC(00421B80) { decomp::BroLvl_prologue_EndOn_GetOrigin(ctx); }
DECOMP_FUNC(004314E0) { decomp::BroLvl_prologue_DynArray_Shuffle_DynArray_Resize(ctx); }
DECOMP_FUNC(00433AB0) { decomp::BroLvl_prologue_EndOn_FindZone_prologue_zone01(ctx); }
DECOMP_FUNC(00434E40) { decomp::BroLvl_prologue_StartThread_ent_str_str_i_str_str_PROLOGUE_WaitTill_event4_germans(ctx); }
DECOMP_FUNC(00436520) { decomp::BroLvl_prologue_GetOrigin_SetOrigin(ctx); }
DECOMP_FUNC(00447B10) { decomp::BroLvl_prologue_Spawn_RandomIntRange_script_origin(ctx); }
