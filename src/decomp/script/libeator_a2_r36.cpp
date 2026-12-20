// script / LIBEATOR mission section, agent 2 round 36: libeator level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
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

// BroLvl_libeator_GetOrigin_Spawn_script_origin (00567290): calls the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_LinkTo, the script interface's GScr_PlaySound ("Fighter_Explode"), Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_libeator_GetOrigin_Spawn_script_origin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00567290 push 0xFFFFFFFF
    Push(c, 0x34C01Au);  // 00567292 push 0x34C01A
    c.eax = R32(c.fs_base);  // 00567297 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056729D push eax
    W32(c.fs_base, c.esp);  // 0056729E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005672A5 sub esp, 0x20
    Push(c, c.esi);  // 005672A8 push esi
    Push(c, c.edi);  // 005672A9 push edi
    c.edi = R32(c.esp + 0x3Cu);  // 005672AA mov edi, [esp+0x3C]
    c.eax = c.esp + 0x1Cu;  // 005672AE lea eax, [esp+0x1C]
    Push(c, c.edi);  // 005672B2 push edi
    Push(c, c.eax);  // 005672B3 push eax
    CallAt(c, R32(0x922B20u), 0x005672BA);  // 005672B4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005672BA mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 005672BC mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 005672C0 mov edx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 005672C3 add esp, 0x08
    W32(c.esp + 0x14u, c.edx);  // 005672C6 mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 005672CA mov eax, [eax+0x08]
    Push(c, 0x83AB88u);  // 005672CD push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 005672D2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 005672D6 mov [esp+0x1C], eax
    CallAt(c, 0x0011EB50, 0x005672DF);  // 005672DA call 0x0011EB50
    Push(c, 0x0u);  // 005672DF push 0x00
    c.ecx = c.esp + 0x14u;  // 005672E1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005672E5 push ecx
    c.edx = c.esp + 0x10u;  // 005672E6 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005672EA push edx
    W32(c.esp + 0x3Cu, 0x0u);  // 005672EB mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9222F0u), 0x005672F9);  // 005672F3 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005672F9 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 005672FC lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00567300 mov esi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00567302 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056730F);  // 0056730A call 0x0011D640
    Push(c, c.edi);  // 0056730F push edi
    Push(c, c.esi);  // 00567310 push esi
    CallAt(c, R32(0x9224FCu), 0x00567317);  // 00567311 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 00567317 add esp, 0x08
    Push(c, 0x805400u);  // 0056731A push 0x805400
    c.ecx = c.esp + 0x10u;  // 0056731F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00567328);  // 00567323 call 0x0011EB50
    Push(c, 0x0u);  // 00567328 push 0x00
    Push(c, 0x0u);  // 0056732A push 0x00
    Push(c, 0x0u);  // 0056732C push 0x00
    c.eax = c.esp + 0x18u;  // 0056732E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00567332 push eax
    Push(c, c.esi);  // 00567333 push esi
    W32(c.esp + 0x44u, 0x1u);  // 00567334 mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221DCu), 0x00567342);  // 0056733C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00567342 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00567345 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00567349 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00567356);  // 00567351 call 0x0011D640
    Push(c, 0x40000000u);  // 00567356 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00567360);  // 0056735B call 0x0011E4F0
    Push(c, c.esi);  // 00567360 push esi
    CallAt(c, R32(0x922540u), 0x00567367);  // 00567361 call [0x00922540]
    c.ecx = R32(c.esp + 0x30u);  // 00567367 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 0056736B add esp, 0x08
    c.edi = Pop(c);  // 0056736E pop edi
    c.esi = Pop(c);  // 0056736F pop esi
    W32(c.fs_base, c.ecx);  // 00567370 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 00567377 add esp, 0x2C
    return Ret(c);  // 0056737A ret
}

// BroLvl_libeator_GetOrigin_Distance_update_objective (00568B70): calls the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, Scr_Wait, Scr_HashScriptString ("update_objective_"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3D4CCCCD); in an SEH frame, its script strings released
void BroLvl_libeator_GetOrigin_Distance_update_objective(X86Context& c) {
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 00568B70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00568B76 push 0xFFFFFFFF
    Push(c, 0x34C0F6u);  // 00568B78 push 0x34C0F6
    Push(c, c.eax);  // 00568B7D push eax
    W32(c.fs_base, c.esp);  // 00568B7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00568B85 sub esp, 0x38
    Push(c, c.esi);  // 00568B88 push esi
    c.esi = R32(c.esp + 0x50u);  // 00568B89 mov esi, [esp+0x50]
    c.ecx = c.ecx;  // 00568B8D lea ecx, [ecx]
loc_00568B90:
    c.eax = c.esp + 0x24u;  // 00568B90 lea eax, [esp+0x24]
    Push(c, c.esi);  // 00568B94 push esi
    Push(c, c.eax);  // 00568B95 push eax
    CallAt(c, R32(0x922B20u), 0x00568B9C);  // 00568B96 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00568B9C mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 00568B9E mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 00568BA2 mov edx, [eax+0x04]
    c.ecx = R32(0x921E68u);  // 00568BA5 mov ecx, [0x00921E68]
    W32(c.esp + 0x18u, c.edx);  // 00568BAB mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 00568BAF mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00568BB2 push ecx
    c.edx = c.esp + 0x3Cu;  // 00568BB3 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00568BB7 push edx
    W32(c.esp + 0x24u, c.eax);  // 00568BB8 mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x00568BC2);  // 00568BBC call [0x00922B20]
    c.ecx = R32(c.eax);  // 00568BC2 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00568BC4 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00568BC8 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00568BCB mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00568BCF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1Cu;  // 00568BD2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00568BD6 push ecx
    c.edx = c.esp + 0x2Cu;  // 00568BD7 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00568BDB push edx
    W32(c.esp + 0x38u, c.eax);  // 00568BDC mov [esp+0x38], eax
    CallAt(c, R32(0x922268u), 0x00568BE6);  // 00568BE0 call [0x00922268]
    x87_push(c, double(F(0x83EBE8u)));  // 00568BE6 fld [0x0083EBE8]
    c.esp = c.esp + 0x18u;  // 00568BEC add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00568BEF fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00568BF1 fstp st0
    if (da > db) {  // 00568BF3 jbe 0x00568BFC
        c.eax = 0x1u;  // 00568BF5 mov eax, 0x01
        goto loc_00568BFE;  // 00568BFA jmp 0x00568BFE
    }
    c.eax = 0u;  // 00568BFC xor eax, eax
loc_00568BFE:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00568BFE cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00568C09 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00568C0D jp 0x00568C21
        Push(c, 0x3D4CCCCDu);  // 00568C0F push 0x3D4CCCCD
        CallAt(c, 0x0011E4F0, 0x00568C19);  // 00568C14 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00568C19 add esp, 0x04
        goto loc_00568B90;  // 00568C1C jmp 0x00568B90
    }
    c.eax = R32(0x921E54u);  // 00568C21 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00568C28 jz 0x00568C2F
        c.esi = c.eax + 0x4u;  // 00568C2A lea esi, [eax+0x04]
        goto loc_00568C31;  // 00568C2D jmp 0x00568C31
    }
    c.esi = 0u;  // 00568C2F xor esi, esi
loc_00568C31:
    c.eax = R32(c.esp + 0x54u);  // 00568C31 mov eax, [esp+0x54]
    Push(c, c.eax);  // 00568C35 push eax
    c.ecx = c.esp + 0x8u;  // 00568C36 lea ecx, [esp+0x08]
    Push(c, 0x805518u);  // 00568C3A push 0x805518
    Push(c, c.ecx);  // 00568C3F push ecx
    CallAt(c, 0x0011A7D0, 0x00568C45);  // 00568C40 call 0x0011A7D0
    Push(c, c.eax);  // 00568C45 push eax
    c.edx = c.esp + 0x18u;  // 00568C46 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00568C4A push edx
    W32(c.esp + 0x58u, 0x0u);  // 00568C4B mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D8B0, 0x00568C58);  // 00568C53 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00568C58 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00568C5A mov ecx, [esi]
    Push(c, c.eax);  // 00568C5C push eax
    Push(c, c.ecx);  // 00568C5D push ecx
    CallAt(c, R32(0x9221A4u), 0x00568C64);  // 00568C5E call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 00568C64 add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 00568C67 lea ecx, [esp+0x04]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00568C6B mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00568C78);  // 00568C73 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 00568C78 mov ecx, [esp+0x3C]
    c.esi = Pop(c);  // 00568C7C pop esi
    W32(c.fs_base, c.ecx);  // 00568C7D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x44u;  // 00568C84 add esp, 0x44
    return Ret(c);  // 00568C87 ret
}

// BroLvl_libeator_WaitTill_QueueNotify (0056DC70): calls Scr_WaitTill, the script interface's Scr_QueueNotify (2 times), BroLvl_liberator_SetBomberKeyFields_LIBEATOR, BroLvl_liberator_SetBomberKeyFields, the script interface's GScr_Delete (notify hashes 0x14D429BB, 0x25C2CCF0)
void BroLvl_libeator_WaitTill_QueueNotify(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E54u);  // 0056DC70 mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.esi);  // 0056DC77 push esi
    if (ua != 0) {  // 0056DC78 jz 0x0056DC7F
        c.ecx = c.eax + 0x4u;  // 0056DC7A lea ecx, [eax+0x04]
        goto loc_0056DC81;  // 0056DC7D jmp 0x0056DC81
    }
    c.ecx = 0u;  // 0056DC7F xor ecx, ecx
loc_0056DC81:
    c.eax = 0x1455B627u;  // 0056DC81 mov eax, 0x1455B627
    Push(c, c.eax);  // 0056DC86 push eax
    Push(c, c.ecx);  // 0056DC87 push ecx
    c.ecx = R32(c.ecx);  // 0056DC88 mov ecx, [ecx]
    c.eax = c.esp;  // 0056DC8A mov eax, esp
    W32(c.eax, c.ecx);  // 0056DC8C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0056DC93);  // 0056DC8E call 0x0011E570
    c.esi = R32(c.esp + 0x10u);  // 0056DC93 mov esi, [esp+0x10]
    Push(c, 0x14D429BBu);  // 0056DC97 push 0x14D429BB
    Push(c, c.esi);  // 0056DC9C push esi
    CallAt(c, R32(0x9221A4u), 0x0056DCA3);  // 0056DC9D call [0x009221A4]
    c.eax = R32(0x921E54u);  // 0056DCA3 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 0056DCA8 add esp, 0x10
    if (c.eax != 0) {  // 0056DCAD jz 0x0056DCB4
        c.eax = c.eax + 0x4u;  // 0056DCAF add eax, 0x04
        goto loc_0056DCB6;  // 0056DCB2 jmp 0x0056DCB6
    }
    c.eax = 0u;  // 0056DCB4 xor eax, eax
loc_0056DCB6:
    c.eax = R32(c.eax);  // 0056DCB6 mov eax, [eax]
    Push(c, 0x25C2CCF0u);  // 0056DCB8 push 0x25C2CCF0
    Push(c, c.eax);  // 0056DCBD push eax
    CallAt(c, R32(0x9221A4u), 0x0056DCC4);  // 0056DCBE call [0x009221A4]
    c.edx = R32(0x921E54u);  // 0056DCC4 mov edx, [0x00921E54]
    W8(c.edx + 0xC90u, uint8_t(0x0u));  // 0056DCCA mov byte ptr [edx+0xC90], 0x00
    c.eax = R32(0x921E54u);  // 0056DCD1 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0056DCD6 add esp, 0x08
    if (c.eax != 0) {  // 0056DCDB jz 0x0056DCE2
        c.ecx = c.eax + 0x4u;  // 0056DCDD lea ecx, [eax+0x04]
        goto loc_0056DCE4;  // 0056DCE0 jmp 0x0056DCE4
    }
    c.ecx = 0u;  // 0056DCE2 xor ecx, ecx
loc_0056DCE4:
    Push(c, c.ecx);  // 0056DCE4 push ecx
    c.eax = c.esp;  // 0056DCE5 mov eax, esp
    W32(c.eax, c.esi);  // 0056DCE7 mov [eax], esi
    Push(c, c.ecx);  // 0056DCE9 push ecx
    c.ecx = R32(c.ecx);  // 0056DCEA mov ecx, [ecx]
    c.eax = c.esp;  // 0056DCEC mov eax, esp
    W32(c.eax, c.ecx);  // 0056DCEE mov [eax], ecx
    CallAt(c, 0x0056DB50, 0x0056DCF5);  // 0056DCF0 call 0x0056DB50
    c.eax = R32(0x921E54u);  // 0056DCF5 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0056DCFA add esp, 0x08
    if (c.eax != 0) {  // 0056DCFF jz 0x0056DD06
        c.ecx = c.eax + 0x4u;  // 0056DD01 lea ecx, [eax+0x04]
        goto loc_0056DD08;  // 0056DD04 jmp 0x0056DD08
    }
    c.ecx = 0u;  // 0056DD06 xor ecx, ecx
loc_0056DD08:
    Push(c, c.ecx);  // 0056DD08 push ecx
    c.eax = c.esp;  // 0056DD09 mov eax, esp
    W32(c.eax, c.esi);  // 0056DD0B mov [eax], esi
    c.edx = R32(c.ecx);  // 0056DD0D mov edx, [ecx]
    Push(c, c.ecx);  // 0056DD0F push ecx
    c.eax = c.esp;  // 0056DD10 mov eax, esp
    W32(c.eax, c.edx);  // 0056DD12 mov [eax], edx
    CallAt(c, 0x0056DA30, 0x0056DD19);  // 0056DD14 call 0x0056DA30
    Push(c, c.esi);  // 0056DD19 push esi
    CallAt(c, R32(0x922540u), 0x0056DD20);  // 0056DD1A call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0056DD20 add esp, 0x0C
    c.esi = Pop(c);  // 0056DD23 pop esi
    return Ret(c);  // 0056DD24 ret
}

// BroLvl_libeator_RandomFloat_PlaySound_ship_flakfire_dual (0056E670): calls the script interface's Scr_RandomFloat, the script interface's GScr_PlaySound ("ship_flakfire_dual", "ship_flakfire_quad"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_FreeSound; in an SEH frame, its script strings released
void BroLvl_libeator_RandomFloat_PlaySound_ship_flakfire_dual(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0056E670 push 0xFFFFFFFF
    Push(c, 0x34C321u);  // 0056E672 push 0x34C321
    c.eax = R32(c.fs_base);  // 0056E677 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056E67D push eax
    W32(c.fs_base, c.esp);  // 0056E67E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0056E685 push ecx
    Push(c, c.esi);  // 0056E686 push esi
    Push(c, c.edi);  // 0056E687 push edi
    Push(c, 0x3F800000u);  // 0056E688 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0056E693);  // 0056E68D call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 0056E693 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0056E699 fxch st1
    c.esp = c.esp + 0x4u;  // 0056E69B add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0056E69E fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0056E6A0 fstp st0
    c.ecx = c.esp + 0x8u;  // 0056E6A2 lea ecx, [esp+0x08]
    if (da >= db) {  // 0056E6A6 jb 0x0056E6C7
        Push(c, 0x805728u);  // 0056E6A8 push 0x805728
        CallAt(c, 0x0011EB50, 0x0056E6B2);  // 0056E6AD call 0x0011EB50
        Push(c, 0x0u);  // 0056E6B2 push 0x00
        Push(c, 0x0u);  // 0056E6B4 push 0x00
        Push(c, 0x0u);  // 0056E6B6 push 0x00
        c.eax = c.esp + 0x14u;  // 0056E6B8 lea eax, [esp+0x14]
        W32(c.esp + 0x20u, 0x0u);  // 0056E6BC mov dword ptr [esp+0x20], 0x00
        Push(c, c.eax);  // 0056E6C4 push eax
        goto loc_0056E6E4;  // 0056E6C5 jmp 0x0056E6E4
    }
    Push(c, 0x805714u);  // 0056E6C7 push 0x805714
    CallAt(c, 0x0011EB50, 0x0056E6D1);  // 0056E6CC call 0x0011EB50
    Push(c, 0x0u);  // 0056E6D1 push 0x00
    Push(c, 0x0u);  // 0056E6D3 push 0x00
    Push(c, 0x0u);  // 0056E6D5 push 0x00
    c.ecx = c.esp + 0x14u;  // 0056E6D7 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, 0x1u);  // 0056E6DB mov dword ptr [esp+0x20], 0x01
    Push(c, c.ecx);  // 0056E6E3 push ecx
loc_0056E6E4:
    c.esi = R32(c.esp + 0x2Cu);  // 0056E6E4 mov esi, [esp+0x2C]
    Push(c, c.esi);  // 0056E6E8 push esi
    CallAt(c, R32(0x9221DCu), 0x0056E6EF);  // 0056E6E9 call [0x009221DC]
    c.ecx = c.esp + 0x1Cu;  // 0056E6EF lea ecx, [esp+0x1C]
    c.esp = c.esp + 0x14u;  // 0056E6F3 add esp, 0x14
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0056E6F6 mov dword ptr [esp+0x14], 0xFFFFFFFF
    c.edi = c.eax;  // 0056E6FE mov edi, eax
    CallAt(c, 0x0011D640, 0x0056E705);  // 0056E700 call 0x0011D640
    Push(c, 0x10u);  // 0056E705 push 0x10
    CallAt(c, R32(0x922928u), 0x0056E70D);  // 0056E707 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0056E70D add esp, 0x04
    if (c.eax != 0) {  // 0056E712 jz 0x0056E729
        W32(c.eax, 0x7F4A1Cu);  // 0056E714 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x569C80u);  // 0056E71A mov dword ptr [eax+0x04], 0x569C80
        W32(c.eax + 0x8u, c.esi);  // 0056E721 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0056E724 mov [eax+0x0C], edi
        goto loc_0056E72B;  // 0056E727 jmp 0x0056E72B
    }
    c.eax = 0u;  // 0056E729 xor eax, eax
loc_0056E72B:
    Push(c, 0x0u);  // 0056E72B push 0x00
    Push(c, c.eax);  // 0056E72D push eax
    Push(c, c.esi);  // 0056E72E push esi
    Push(c, 0x0u);  // 0056E72F push 0x00
    Push(c, 0x0u);  // 0056E731 push 0x00
    Push(c, 0x0u);  // 0056E733 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0056E73B);  // 0056E735 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0056E73B add esp, 0x18
    c.eax = 0x5FE342DEu;  // 0056E73E mov eax, 0x5FE342DE
    Push(c, c.eax);  // 0056E743 push eax
    Push(c, c.ecx);  // 0056E744 push ecx
    c.eax = c.esp;  // 0056E745 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0056E747 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0056E74B mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056E752);  // 0056E74D call 0x0011E570
    Push(c, c.edi);  // 0056E752 push edi
    CallAt(c, R32(0x9221F4u), 0x0056E759);  // 0056E753 call [0x009221F4]
    c.ecx = R32(c.esp + 0x18u);  // 0056E759 mov ecx, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 0056E75D add esp, 0x0C
    c.edi = Pop(c);  // 0056E760 pop edi
    W32(c.fs_base, c.ecx);  // 0056E761 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0056E768 pop esi
    c.esp = c.esp + 0x10u;  // 0056E769 add esp, 0x10
    return Ret(c);  // 0056E76C ret
}

// BroLvl_libeator_WaitTill_003768B8_IsDefined_LIBEATOR (0056EF70): calls Scr_WaitTill, ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, the script interface's GScr_Delete
void BroLvl_libeator_WaitTill_003768B8_IsDefined_LIBEATOR(X86Context& c) {
    Push(c, c.esi);  // 0056EF70 push esi
    Push(c, c.edi);  // 0056EF71 push edi
    c.edi = R32(c.esp + 0x10u);  // 0056EF72 mov edi, [esp+0x10]
    c.eax = 0xD8D2AA25u;  // 0056EF76 mov eax, 0xD8D2AA25
    Push(c, c.eax);  // 0056EF7B push eax
    Push(c, c.ecx);  // 0056EF7C push ecx
    c.eax = c.esp;  // 0056EF7D mov eax, esp
    W32(c.eax, c.edi);  // 0056EF7F mov [eax], edi
    CallAt(c, 0x0011E570, 0x0056EF86);  // 0056EF81 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0056EF86 add esp, 0x04
    c.eax = c.esp;  // 0056EF89 mov eax, esp
    c.esi = c.esp + 0x14u;  // 0056EF8B lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 0056EF8F mov [eax], edi
    CallAt(c, 0x0056AE40, 0x0056EF96);  // 0056EF91 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056EF96 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056EF98 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0056EF9D jz 0x0056EFE1
        Push(c, c.edi);  // 0056EF9F push edi
        CallAt(c, 0x0011DB20, 0x0056EFA5);  // 0056EFA0 call 0x0011DB20
        c.esi = c.eax;  // 0056EFA5 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056EFA7 add esp, 0x04
        if (c.esi == 0) {  // 0056EFAC jnz 0x0056EFB3
            c.esi = 0x922E94u;  // 0056EFAE mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 0056EFB3 push 0x3768B8
        c.ecx = c.esi;  // 0056EFB8 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056EFBF);  // 0056EFBA call 0x0011DB70
        if (c.eax == 0) {  // 0056EFC1 jnz 0x0056EFD5
            c.eax = R32(0x922EC0u);  // 0056EFC3 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056EFC8 push eax
            Push(c, 0x3768B8u);  // 0056EFC9 push 0x3768B8
            c.ecx = c.esi;  // 0056EFCE mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056EFD5);  // 0056EFD0 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0056EFD5 mov eax, [eax]
        Push(c, c.eax);  // 0056EFD7 push eax
        CallAt(c, R32(0x9221F4u), 0x0056EFDE);  // 0056EFD8 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056EFDE add esp, 0x04
    }
    c.edi = R32(c.esp + 0x14u);  // 0056EFE1 mov edi, [esp+0x14]
    Push(c, c.ecx);  // 0056EFE5 push ecx
    c.eax = c.esp;  // 0056EFE6 mov eax, esp
    c.esi = c.esp + 0x14u;  // 0056EFE8 lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 0056EFEC mov [eax], edi
    CallAt(c, 0x0056AE40, 0x0056EFF3);  // 0056EFEE call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056EFF3 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056EFF5 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0056EFFA jz 0x0056F03E
        Push(c, c.edi);  // 0056EFFC push edi
        CallAt(c, 0x0011DB20, 0x0056F002);  // 0056EFFD call 0x0011DB20
        c.esi = c.eax;  // 0056F002 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056F004 add esp, 0x04
        if (c.esi == 0) {  // 0056F009 jnz 0x0056F010
            c.esi = 0x922E94u;  // 0056F00B mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 0056F010 push 0x3768B8
        c.ecx = c.esi;  // 0056F015 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056F01C);  // 0056F017 call 0x0011DB70
        if (c.eax == 0) {  // 0056F01E jnz 0x0056F032
            c.eax = R32(0x922EC0u);  // 0056F020 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056F025 push eax
            Push(c, 0x3768B8u);  // 0056F026 push 0x3768B8
            c.ecx = c.esi;  // 0056F02B mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056F032);  // 0056F02D call 0x0011EA10
        }
        c.ecx = R32(c.eax);  // 0056F032 mov ecx, [eax]
        Push(c, c.ecx);  // 0056F034 push ecx
        CallAt(c, R32(0x9221F4u), 0x0056F03B);  // 0056F035 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056F03B add esp, 0x04
    }
    Push(c, c.edi);  // 0056F03E push edi
    CallAt(c, R32(0x922214u), 0x0056F045);  // 0056F03F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056F045 add esp, 0x04
    if (c.eax != 0) {  // 0056F04A jz 0x0056F056
        Push(c, c.edi);  // 0056F04C push edi
        CallAt(c, R32(0x922540u), 0x0056F053);  // 0056F04D call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0056F053 add esp, 0x04
    }
    c.edi = Pop(c);  // 0056F056 pop edi
    c.esi = Pop(c);  // 0056F057 pop esi
    return Ret(c);  // 0056F058 ret
}

// BroLvl_libeator_WaitTill_GetOrigin_script_origin (0057B060): calls Scr_WaitTill, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, Scr_StartThread_ent_i_f_LIBEATOR ("impact_bomb_water_ns"), BroLvl_liberator_SetEntityKeyFields, Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_libeator_WaitTill_GetOrigin_script_origin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0057B060 push 0xFFFFFFFF
    Push(c, 0x34C926u);  // 0057B062 push 0x34C926
    c.eax = R32(c.fs_base);  // 0057B067 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0057B06D push eax
    W32(c.fs_base, c.esp);  // 0057B06E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0057B075 sub esp, 0x1C
    Push(c, c.esi);  // 0057B078 push esi
    c.esi = R32(c.esp + 0x34u);  // 0057B079 mov esi, [esp+0x34]
    Push(c, c.edi);  // 0057B07D push edi
    c.eax = 0x80CECB27u;  // 0057B07E mov eax, 0x80CECB27
    Push(c, c.eax);  // 0057B083 push eax
    Push(c, c.ecx);  // 0057B084 push ecx
    c.eax = c.esp;  // 0057B085 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0057B087 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0057B08B mov [eax], esi
    CallAt(c, 0x0011E570, 0x0057B092);  // 0057B08D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0057B092 add esp, 0x08
    Push(c, 0x83AB88u);  // 0057B095 push 0x83AB88
    c.ecx = c.esp + 0x3Cu;  // 0057B09A lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0057B0A3);  // 0057B09E call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 0057B0A3 lea eax, [esp+0x18]
    Push(c, c.esi);  // 0057B0A7 push esi
    Push(c, c.eax);  // 0057B0A8 push eax
    W32(c.esp + 0x34u, 0x0u);  // 0057B0A9 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922B20u), 0x0057B0B7);  // 0057B0B1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057B0B7 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0057B0B9 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0057B0BD mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 0057B0C0 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 0057B0C4 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0057B0C7 push 0x00
    c.ecx = c.esp + 0x18u;  // 0057B0C9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0057B0CD push ecx
    c.edx = c.esp + 0x48u;  // 0057B0CE lea edx, [esp+0x48]
    Push(c, c.edx);  // 0057B0D2 push edx
    W32(c.esp + 0x28u, c.eax);  // 0057B0D3 mov [esp+0x28], eax
    CallAt(c, R32(0x9222F0u), 0x0057B0DD);  // 0057B0D7 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0057B0DD add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 0057B0E0 lea ecx, [esp+0x38]
    c.edi = c.eax;  // 0057B0E4 mov edi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0057B0E6 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0057B0F3);  // 0057B0EE call 0x0011D640
    Push(c, c.ecx);  // 0057B0F3 push ecx
    c.ecx = c.esp;  // 0057B0F4 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0057B0F6 mov [esp+0x3C], esp
    Push(c, 0x8057ACu);  // 0057B0FA push 0x8057AC
    CallAt(c, 0x0011EB50, 0x0057B104);  // 0057B0FF call 0x0011EB50
    Push(c, c.ecx);  // 0057B104 push ecx
    c.eax = c.esp;  // 0057B105 mov eax, esp
    W32(c.eax, c.edi);  // 0057B107 mov [eax], edi
    c.eax = c.esp + 0x40u;  // 0057B109 lea eax, [esp+0x40]
    W32(c.esp + 0x40u, c.esp);  // 0057B10D mov [esp+0x40], esp
    Push(c, c.eax);  // 0057B111 push eax
    CallAt(c, 0x0056F060, 0x0057B117);  // 0057B112 call 0x0056F060
    c.eax = R32(0x921E54u);  // 0057B117 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 0057B11C add esp, 0x0C
    if (c.eax != 0) {  // 0057B121 jz 0x0057B128
        c.ecx = c.eax + 0x4u;  // 0057B123 lea ecx, [eax+0x04]
        goto loc_0057B12A;  // 0057B126 jmp 0x0057B12A
    }
    c.ecx = 0u;  // 0057B128 xor ecx, ecx
loc_0057B12A:
    Push(c, c.ecx);  // 0057B12A push ecx
    c.eax = c.esp;  // 0057B12B mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0057B12D mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0057B131 push ecx
    W32(c.eax, c.esi);  // 0057B132 mov [eax], esi
    c.ecx = R32(c.ecx);  // 0057B134 mov ecx, [ecx]
    c.eax = c.esp;  // 0057B136 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0057B138 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 0057B13C mov [eax], ecx
    CallAt(c, 0x0056FFA0, 0x0057B143);  // 0057B13E call 0x0056FFA0
    Push(c, 0x3F800000u);  // 0057B143 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0057B14D);  // 0057B148 call 0x0011E4F0
    Push(c, c.edi);  // 0057B14D push edi
    CallAt(c, R32(0x922540u), 0x0057B154);  // 0057B14E call [0x00922540]
    c.ecx = R32(c.esp + 0x34u);  // 0057B154 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x10u;  // 0057B158 add esp, 0x10
    c.edi = Pop(c);  // 0057B15B pop edi
    W32(c.fs_base, c.ecx);  // 0057B15C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0057B163 pop esi
    c.esp = c.esp + 0x28u;  // 0057B164 add esp, 0x28
    return Ret(c);  // 0057B167 ret
}

// BroLvl_libeator_WaitTill_GetOrigin_script_origin_57C9E0 (0057C9E0): calls Scr_WaitTill, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_PlaySound ("impact_bomb_water_ns"), BroLvl_libeator_SetKeyTableEntries, Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_libeator_WaitTill_GetOrigin_script_origin_57C9E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0057C9E0 push 0xFFFFFFFF
    Push(c, 0x34C9D4u);  // 0057C9E2 push 0x34C9D4
    c.eax = R32(c.fs_base);  // 0057C9E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0057C9ED push eax
    W32(c.fs_base, c.esp);  // 0057C9EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0057C9F5 sub esp, 0x20
    Push(c, c.esi);  // 0057C9F8 push esi
    c.esi = R32(c.esp + 0x38u);  // 0057C9F9 mov esi, [esp+0x38]
    Push(c, c.edi);  // 0057C9FD push edi
    c.eax = 0x80CECB27u;  // 0057C9FE mov eax, 0x80CECB27
    Push(c, c.eax);  // 0057CA03 push eax
    Push(c, c.ecx);  // 0057CA04 push ecx
    c.eax = c.esp;  // 0057CA05 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0057CA07 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0057CA0B mov [eax], esi
    CallAt(c, 0x0011E570, 0x0057CA12);  // 0057CA0D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0057CA12 add esp, 0x08
    Push(c, 0x83AB88u);  // 0057CA15 push 0x83AB88
    c.ecx = c.esp + 0x40u;  // 0057CA1A lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x0057CA23);  // 0057CA1E call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0057CA23 lea eax, [esp+0x1C]
    Push(c, c.esi);  // 0057CA27 push esi
    Push(c, c.eax);  // 0057CA28 push eax
    W32(c.esp + 0x38u, 0x0u);  // 0057CA29 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x922B20u), 0x0057CA37);  // 0057CA31 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057CA37 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 0057CA39 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 0057CA3D mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 0057CA40 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 0057CA44 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0057CA47 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0057CA49 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0057CA4D push ecx
    c.edx = c.esp + 0x4Cu;  // 0057CA4E lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0057CA52 push edx
    W32(c.esp + 0x2Cu, c.eax);  // 0057CA53 mov [esp+0x2C], eax
    CallAt(c, R32(0x9222F0u), 0x0057CA5D);  // 0057CA57 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0057CA5D add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 0057CA60 lea ecx, [esp+0x3C]
    c.edi = c.eax;  // 0057CA64 mov edi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0057CA66 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0057CA73);  // 0057CA6E call 0x0011D640
    Push(c, 0x8057ACu);  // 0057CA73 push 0x8057AC
    c.ecx = c.esp + 0xCu;  // 0057CA78 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0057CA81);  // 0057CA7C call 0x0011EB50
    Push(c, 0x0u);  // 0057CA81 push 0x00
    Push(c, 0x0u);  // 0057CA83 push 0x00
    Push(c, 0x0u);  // 0057CA85 push 0x00
    c.eax = c.esp + 0x14u;  // 0057CA87 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0057CA8B push eax
    Push(c, c.edi);  // 0057CA8C push edi
    W32(c.esp + 0x44u, 0x1u);  // 0057CA8D mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221DCu), 0x0057CA9B);  // 0057CA95 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0057CA9B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0057CA9E lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0057CAA2 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0057CAAF);  // 0057CAAA call 0x0011D640
    c.eax = R32(0x921E54u);  // 0057CAAF mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0057CAB6 jz 0x0057CABD
        c.ecx = c.eax + 0x4u;  // 0057CAB8 lea ecx, [eax+0x04]
        goto loc_0057CABF;  // 0057CABB jmp 0x0057CABF
    }
    c.ecx = 0u;  // 0057CABD xor ecx, ecx
loc_0057CABF:
    Push(c, c.ecx);  // 0057CABF push ecx
    c.eax = c.esp;  // 0057CAC0 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0057CAC2 mov [esp+0x40], esp
    Push(c, c.ecx);  // 0057CAC6 push ecx
    W32(c.eax, c.esi);  // 0057CAC7 mov [eax], esi
    c.ecx = R32(c.ecx);  // 0057CAC9 mov ecx, [ecx]
    c.eax = c.esp;  // 0057CACB mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0057CACD mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 0057CAD1 mov [eax], ecx
    CallAt(c, 0x005711A0, 0x0057CAD8);  // 0057CAD3 call 0x005711A0
    Push(c, 0x3F800000u);  // 0057CAD8 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0057CAE2);  // 0057CADD call 0x0011E4F0
    Push(c, c.edi);  // 0057CAE2 push edi
    CallAt(c, R32(0x922540u), 0x0057CAE9);  // 0057CAE3 call [0x00922540]
    c.ecx = R32(c.esp + 0x38u);  // 0057CAE9 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x10u;  // 0057CAED add esp, 0x10
    c.edi = Pop(c);  // 0057CAF0 pop edi
    W32(c.fs_base, c.ecx);  // 0057CAF1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0057CAF8 pop esi
    c.esp = c.esp + 0x2Cu;  // 0057CAF9 add esp, 0x2C
    return Ret(c);  // 0057CAFC ret
}

// BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find_lib_plane_explode_sec_a (00592620): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_RandomFloat, Scr_StartThread_ent_i_f_LIBEATOR ("lib_plane_explode_sec_a", "lib_plane_explode_sec_b"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, BroLvl_liberator_Fw190Attack
void BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find_lib_plane_explode_sec_a(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.esi);  // 00592620 push esi
    Push(c, c.edi);  // 00592621 push edi
    c.edi = R32(c.esp + 0xCu);  // 00592622 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 00592626 push edi
    CallAt(c, 0x0011DB20, 0x0059262C);  // 00592627 call 0x0011DB20
    c.esi = c.eax;  // 0059262C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059262E add esp, 0x04
    if (c.esi == 0) {  // 00592633 jnz 0x0059263A
        c.esi = 0x922E94u;  // 00592635 mov esi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 0059263A push 0xA6289AC2
    c.ecx = c.esi;  // 0059263F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00592646);  // 00592641 call 0x0011DB70
    if (c.eax == 0) {  // 00592648 jnz 0x00592657
        Push(c, c.eax);  // 0059264A push eax
        Push(c, 0xA6289AC2u);  // 0059264B push 0xA6289AC2
        c.ecx = c.esi;  // 00592650 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00592657);  // 00592652 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 00592657 mov esi, [eax]
    Push(c, 0x3F800000u);  // 00592659 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00592664);  // 0059265E call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 00592664 fld [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 0059266A add esp, 0x04
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0059266D fxch st1
    Push(c, c.ecx);  // 0059266F push ecx
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00592670 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00592672 fstp st0
    W32(c.esp + 0x10u, c.esp);  // 00592674 mov [esp+0x10], esp
    c.ecx = c.esp;  // 00592678 mov ecx, esp
    if (da >= db) {  // 0059267A jb 0x00592696
        Push(c, 0x806228u);  // 0059267C push 0x806228
        CallAt(c, 0x0011EB50, 0x00592686);  // 00592681 call 0x0011EB50
        Push(c, c.ecx);  // 00592686 push ecx
        c.eax = c.esp;  // 00592687 mov eax, esp
        W32(c.eax, c.edi);  // 00592689 mov [eax], edi
        c.eax = c.esp + 0x14u;  // 0059268B lea eax, [esp+0x14]
        W32(c.esp + 0x14u, c.esp);  // 0059268F mov [esp+0x14], esp
        Push(c, c.eax);  // 00592693 push eax
        goto loc_005926AE;  // 00592694 jmp 0x005926AE
    }
    Push(c, 0x80618Cu);  // 00592696 push 0x80618C
    CallAt(c, 0x0011EB50, 0x005926A0);  // 0059269B call 0x0011EB50
    Push(c, c.ecx);  // 005926A0 push ecx
    c.eax = c.esp;  // 005926A1 mov eax, esp
    c.ecx = c.esp + 0x14u;  // 005926A3 lea ecx, [esp+0x14]
    W32(c.esp + 0x14u, c.esp);  // 005926A7 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005926AB mov [eax], edi
    Push(c, c.ecx);  // 005926AD push ecx
loc_005926AE:
    CallAt(c, 0x0056F060, 0x005926B3);  // 005926AE call 0x0056F060
    c.esp = c.esp + 0xCu;  // 005926B3 add esp, 0x0C
    Push(c, c.esi);  // 005926B6 push esi
    CallAt(c, 0x0011DB20, 0x005926BC);  // 005926B7 call 0x0011DB20
    c.esi = c.eax;  // 005926BC mov esi, eax
    c.esp = c.esp + 0x4u;  // 005926BE add esp, 0x04
    if (c.esi == 0) {  // 005926C3 jnz 0x005926CA
        c.esi = 0x922E94u;  // 005926C5 mov esi, 0x922E94
    }
    Push(c, 0xD8D2AA25u);  // 005926CA push 0xD8D2AA25
    c.ecx = c.esi;  // 005926CF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005926D6);  // 005926D1 call 0x0011DB70
    if (c.eax == 0) {  // 005926D8 jnz 0x005926F5
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005926DA mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.edx & 0xFF)));  // 005926E0 mov byte ptr [esp+0x0C], dl
        c.eax = R32(c.esp + 0xCu);  // 005926E4 mov eax, [esp+0x0C]
        Push(c, c.eax);  // 005926E8 push eax
        Push(c, 0xD8D2AA25u);  // 005926E9 push 0xD8D2AA25
        c.ecx = c.esi;  // 005926EE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005926F5);  // 005926F0 call 0x0011EA10
    }
    Push(c, 0x3F800000u);  // 005926F5 push 0x3F800000
    W8(c.eax, uint8_t(0x1u));  // 005926FA mov byte ptr [eax], 0x01
    CallAt(c, 0x0011E4F0, 0x00592702);  // 005926FD call 0x0011E4F0
    c.eax = c.esp;  // 00592702 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00592704 mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 00592708 mov [eax], edi
    CallAt(c, 0x00590EB0, 0x0059270F);  // 0059270A call 0x00590EB0
    c.esp = c.esp + 0x4u;  // 0059270F add esp, 0x04
    c.edi = Pop(c);  // 00592712 pop edi
    c.esi = Pop(c);  // 00592713 pop esi
    return Ret(c);  // 00592714 ret
}

// BroLvl_libeator_PlayDialogArray_StartThread_ent_ent_ent_KASSPASS (00599720): calls BroLvl_liberator_PlayDialogArray (5 times), Scr_StartThread_ent_ent_ent_KASSPASS, Scr_Wait
void BroLvl_libeator_PlayDialogArray_StartThread_ent_ent_ent_KASSPASS(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00599720 sub esp, 0x08
    c.edx = R32(0x921E68u);  // 00599723 mov edx, [0x00921E68]
    Push(c, c.esi);  // 00599729 push esi
    c.ecx = 0x4u;  // 0059972A mov ecx, 0x04
    Push(c, c.ecx);  // 0059972F push ecx
    c.esi = c.esp;  // 00599730 mov esi, esp
    c.eax = 0x3u;  // 00599732 mov eax, 0x03
    Push(c, c.eax);  // 00599737 push eax
    Push(c, c.ecx);  // 00599738 push ecx
    Push(c, c.ecx);  // 00599739 push ecx
    c.eax = c.esp;  // 0059973A mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 0059973C mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 0059973F mov [eax], edx
    CallAt(c, 0x00593690, 0x00599746);  // 00599741 call 0x00593690
    c.edx = R32(0x921E68u);  // 00599746 mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 0059974C add esp, 0x0C
    c.eax = 0x1u;  // 0059974F mov eax, 0x01
    c.esi = c.esp;  // 00599754 mov esi, esp
    Push(c, c.eax);  // 00599756 push eax
    c.ecx = 0x8u;  // 00599757 mov ecx, 0x08
    Push(c, c.ecx);  // 0059975C push ecx
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0059975D mov byte ptr [esi], al
    Push(c, c.ecx);  // 0059975F push ecx
    c.eax = c.esp;  // 00599760 mov eax, esp
    W32(c.eax, c.edx);  // 00599762 mov [eax], edx
    CallAt(c, 0x00593690, 0x00599769);  // 00599764 call 0x00593690
    c.edx = R32(0x921E68u);  // 00599769 mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 0059976F add esp, 0x0C
    c.esi = c.esp;  // 00599772 mov esi, esp
    c.eax = 0x2u;  // 00599774 mov eax, 0x02
    Push(c, c.eax);  // 00599779 push eax
    c.ecx = 0x8u;  // 0059977A mov ecx, 0x08
    Push(c, c.ecx);  // 0059977F push ecx
    Push(c, c.ecx);  // 00599780 push ecx
    c.eax = c.esp;  // 00599781 mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 00599783 mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 00599786 mov [eax], edx
    CallAt(c, 0x00593690, 0x0059978D);  // 00599788 call 0x00593690
    c.edx = R32(0x921E68u);  // 0059978D mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 00599793 add esp, 0x0C
    c.esi = c.esp;  // 00599796 mov esi, esp
    c.eax = 0xDu;  // 00599798 mov eax, 0x0D
    Push(c, c.eax);  // 0059979D push eax
    c.ecx = 0x8u;  // 0059979E mov ecx, 0x08
    Push(c, c.ecx);  // 005997A3 push ecx
    Push(c, c.ecx);  // 005997A4 push ecx
    c.eax = c.esp;  // 005997A5 mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 005997A7 mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 005997AA mov [eax], edx
    CallAt(c, 0x00593690, 0x005997B1);  // 005997AC call 0x00593690
    c.edx = R32(0x921E68u);  // 005997B1 mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 005997B7 add esp, 0x0C
    c.esi = c.esp;  // 005997BA mov esi, esp
    c.eax = 0xEu;  // 005997BC mov eax, 0x0E
    Push(c, c.eax);  // 005997C1 push eax
    c.ecx = 0x8u;  // 005997C2 mov ecx, 0x08
    Push(c, c.ecx);  // 005997C7 push ecx
    Push(c, c.ecx);  // 005997C8 push ecx
    c.eax = c.esp;  // 005997C9 mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 005997CB mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 005997CE mov [eax], edx
    CallAt(c, 0x00593690, 0x005997D5);  // 005997D0 call 0x00593690
    c.edx = R32(0x921E68u);  // 005997D5 mov edx, [0x00921E68]
    c.esp = c.esp + 0x10u;  // 005997DB add esp, 0x10
    c.eax = c.esp + 0x4u;  // 005997DE lea eax, [esp+0x04]
    Push(c, c.eax);  // 005997E2 push eax
    c.ecx = c.esp + 0xCu;  // 005997E3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005997E7 push ecx
    Push(c, c.ecx);  // 005997E8 push ecx
    c.eax = c.esp;  // 005997E9 mov eax, esp
    Push(c, 0x597C00u);  // 005997EB push 0x597C00
    Push(c, 0x0u);  // 005997F0 push 0x00
    Push(c, 0x0u);  // 005997F2 push 0x00
    Push(c, 0x0u);  // 005997F4 push 0x00
    Push(c, 0x0u);  // 005997F6 push 0x00
    W32(c.esp + 0x24u, 0xFu);  // 005997F8 mov dword ptr [esp+0x24], 0x0F
    W32(c.esp + 0x28u, 0x8u);  // 00599800 mov dword ptr [esp+0x28], 0x08
    W32(c.eax, c.edx);  // 00599808 mov [eax], edx
    CallAt(c, 0x0052CBD0, 0x0059980F);  // 0059980A call 0x0052CBD0
    Push(c, 0x3DCCCCCDu);  // 0059980F push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00599819);  // 00599814 call 0x0011E4F0
    c.esp = c.esp + 0x24u;  // 00599819 add esp, 0x24
    c.esi = Pop(c);  // 0059981C pop esi
    c.esp = c.esp + 0x8u;  // 0059981D add esp, 0x08
    return Ret(c);  // 00599820 ret
}

// BroLvl_libeator_EndOn_GetTurretTarget (005AB580): calls the script interface's Scr_EndOn (3 times), the script interface's Scr_GetTurretTarget, Scr_StartThreadFunctor1, Scr_Wait
void BroLvl_libeator_EndOn_GetTurretTarget(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x921E54u);  // 005AB580 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005AB587 jz 0x005AB58E
        c.eax = c.eax + 0x4u;  // 005AB589 add eax, 0x04
        goto loc_005AB590;  // 005AB58C jmp 0x005AB590
    }
    c.eax = 0u;  // 005AB58E xor eax, eax
loc_005AB590:
    c.eax = R32(c.eax);  // 005AB590 mov eax, [eax]
    Push(c, 0x7D1E69EDu);  // 005AB592 push 0x7D1E69ED
    Push(c, c.eax);  // 005AB597 push eax
    CallAt(c, R32(0x922188u), 0x005AB59E);  // 005AB598 call [0x00922188]
    c.eax = R32(0x921E54u);  // 005AB59E mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005AB5A3 add esp, 0x08
    if (c.eax != 0) {  // 005AB5A8 jz 0x005AB5AF
        c.eax = c.eax + 0x4u;  // 005AB5AA add eax, 0x04
        goto loc_005AB5B1;  // 005AB5AD jmp 0x005AB5B1
    }
    c.eax = 0u;  // 005AB5AF xor eax, eax
loc_005AB5B1:
    c.eax = R32(c.eax);  // 005AB5B1 mov eax, [eax]
    Push(c, 0xC97ED3CCu);  // 005AB5B3 push 0xC97ED3CC
    Push(c, c.eax);  // 005AB5B8 push eax
    CallAt(c, R32(0x922188u), 0x005AB5BF);  // 005AB5B9 call [0x00922188]
    c.eax = R32(0x921E54u);  // 005AB5BF mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005AB5C4 add esp, 0x08
    if (c.eax != 0) {  // 005AB5C9 jz 0x005AB5D0
        c.eax = c.eax + 0x4u;  // 005AB5CB add eax, 0x04
        goto loc_005AB5D2;  // 005AB5CE jmp 0x005AB5D2
    }
    c.eax = 0u;  // 005AB5D0 xor eax, eax
loc_005AB5D2:
    c.eax = R32(c.eax);  // 005AB5D2 mov eax, [eax]
    Push(c, 0x4A16EA34u);  // 005AB5D4 push 0x4A16EA34
    Push(c, c.eax);  // 005AB5D9 push eax
    CallAt(c, R32(0x922188u), 0x005AB5E0);  // 005AB5DA call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005AB5E0 add esp, 0x08
loc_005AB5E3:
    c.eax = R32(0x921E54u);  // 005AB5E3 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xD7Cu);  // 005AB5E8 mov eax, [eax+0xD7C]
    Push(c, c.eax);  // 005AB5EE push eax
    CallAt(c, R32(0x922588u), 0x005AB5F5);  // 005AB5EF call [0x00922588]
    c.ecx = R32(0x921E68u);  // 005AB5F5 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 005AB5FB add esp, 0x04
    ua = c.eax; ub = c.ecx;
    c.eax = R32(0x921E54u);  // 005AB600 mov eax, [0x00921E54]
    if (ua != ub) {  // 005AB605 jz 0x005AB62C
        if (c.eax != 0) {  // 005AB609 jz 0x005AB61C
            c.ecx = c.eax + 0x4u;  // 005AB60B lea ecx, [eax+0x04]
            Push(c, c.ecx);  // 005AB60E push ecx
            c.ecx = R32(c.ecx);  // 005AB60F mov ecx, [ecx]
            c.eax = c.esp;  // 005AB611 mov eax, esp
            W32(c.eax, c.ecx);  // 005AB613 mov [eax], ecx
            Push(c, 0x5AB1A0u);  // 005AB615 push 0x5AB1A0
            goto loc_005AB643;  // 005AB61A jmp 0x005AB643
        }
        c.ecx = 0u;  // 005AB61C xor ecx, ecx
        Push(c, c.ecx);  // 005AB61E push ecx
        c.ecx = R32(c.ecx);  // 005AB61F mov ecx, [ecx]
        c.eax = c.esp;  // 005AB621 mov eax, esp
        W32(c.eax, c.ecx);  // 005AB623 mov [eax], ecx
        Push(c, 0x5AB1A0u);  // 005AB625 push 0x5AB1A0
        goto loc_005AB643;  // 005AB62A jmp 0x005AB643
    }
    if (c.eax != 0) {  // 005AB62E jz 0x005AB635
        c.ecx = c.eax + 0x4u;  // 005AB630 lea ecx, [eax+0x04]
        goto loc_005AB637;  // 005AB633 jmp 0x005AB637
    }
    c.ecx = 0u;  // 005AB635 xor ecx, ecx
loc_005AB637:
    c.edx = R32(c.ecx);  // 005AB637 mov edx, [ecx]
    Push(c, c.ecx);  // 005AB639 push ecx
    c.eax = c.esp;  // 005AB63A mov eax, esp
    W32(c.eax, c.edx);  // 005AB63C mov [eax], edx
    Push(c, 0x5AADD0u);  // 005AB63E push 0x5AADD0
loc_005AB643:
    Push(c, 0x0u);  // 005AB643 push 0x00
    Push(c, 0x0u);  // 005AB645 push 0x00
    Push(c, 0x0u);  // 005AB647 push 0x00
    Push(c, 0x0u);  // 005AB649 push 0x00
    CallAt(c, 0x0011A910, 0x005AB650);  // 005AB64B call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005AB650 add esp, 0x18
    Push(c, 0x41700000u);  // 005AB653 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x005AB65D);  // 005AB658 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005AB65D add esp, 0x04
    goto loc_005AB5E3;  // 005AB660 jmp 0x005AB5E3
}

// BroLvl_libeator_EndOn_WaitTill (005ABDE0): calls the script interface's Scr_EndOn, Scr_WaitTill, Scr_StartThreadFunctor1, Scr_WaitTill, Scr_StartThreadFunctor1
void BroLvl_libeator_EndOn_WaitTill(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E54u);  // 005ABDE0 mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.esi);  // 005ABDE7 push esi
    if (ua != 0) {  // 005ABDE8 jz 0x005ABDEF
        c.eax = c.eax + 0x4u;  // 005ABDEA add eax, 0x04
        goto loc_005ABDF1;  // 005ABDED jmp 0x005ABDF1
    }
    c.eax = 0u;  // 005ABDEF xor eax, eax
loc_005ABDF1:
    c.eax = R32(c.eax);  // 005ABDF1 mov eax, [eax]
    Push(c, 0x23BC8DBBu);  // 005ABDF3 push 0x23BC8DBB
    Push(c, c.eax);  // 005ABDF8 push eax
    CallAt(c, R32(0x922188u), 0x005ABDFF);  // 005ABDF9 call [0x00922188]
    c.eax = R32(0x921E54u);  // 005ABDFF mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x9C8u);  // 005ABE04 mov ecx, [eax+0x9C8]
    c.edx = 0u;  // 005ABE0A xor edx, edx
    c.esp = c.esp + 0x8u;  // 005ABE0C add esp, 0x08
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(0x5u)) ? 1u : 0u);  // 005ABE12 setl dl
    c.ecx = c.edx;  // 005ABE15 mov ecx, edx
    if (c.ecx == 0) goto loc_005ABE76;  // 005ABE19 jz 0x005ABE76
    c.esi = 0x37D9ECu;  // 005ABE1B mov esi, 0x37D9EC
loc_005ABE20:
    c.eax = R32(c.eax + 0x4u);  // 005ABE20 mov eax, [eax+0x04]
    Push(c, c.esi);  // 005ABE23 push esi
    Push(c, c.ecx);  // 005ABE24 push ecx
    c.ecx = c.esp;  // 005ABE25 mov ecx, esp
    W32(c.ecx, c.eax);  // 005ABE27 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x005ABE2E);  // 005ABE29 call 0x0011E570
    c.eax = R32(0x921E54u);  // 005ABE2E mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005ABE33 add esp, 0x08
    if (c.eax != 0) {  // 005ABE38 jz 0x005ABE3F
        c.ecx = c.eax + 0x4u;  // 005ABE3A lea ecx, [eax+0x04]
        goto loc_005ABE41;  // 005ABE3D jmp 0x005ABE41
    }
    c.ecx = 0u;  // 005ABE3F xor ecx, ecx
loc_005ABE41:
    Push(c, c.ecx);  // 005ABE41 push ecx
    c.ecx = R32(c.ecx);  // 005ABE42 mov ecx, [ecx]
    c.eax = c.esp;  // 005ABE44 mov eax, esp
    Push(c, 0x5AADD0u);  // 005ABE46 push 0x5AADD0
    Push(c, 0x0u);  // 005ABE4B push 0x00
    Push(c, 0x0u);  // 005ABE4D push 0x00
    Push(c, 0x0u);  // 005ABE4F push 0x00
    Push(c, 0x0u);  // 005ABE51 push 0x00
    W32(c.eax, c.ecx);  // 005ABE53 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005ABE5A);  // 005ABE55 call 0x0011A910
    c.eax = R32(0x921E54u);  // 005ABE5A mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x9C8u);  // 005ABE5F mov ecx, [eax+0x9C8]
    c.edx = 0u;  // 005ABE65 xor edx, edx
    c.esp = c.esp + 0x18u;  // 005ABE67 add esp, 0x18
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(0x5u)) ? 1u : 0u);  // 005ABE6D setl dl
    c.ecx = c.edx;  // 005ABE70 mov ecx, edx
    if (c.ecx != 0) goto loc_005ABE20;  // 005ABE74 jnz 0x005ABE20
loc_005ABE76:
    c.eax = R32(c.eax + 0x4u);  // 005ABE76 mov eax, [eax+0x04]
    c.ecx = 0x37D9ECu;  // 005ABE79 mov ecx, 0x37D9EC
    Push(c, c.ecx);  // 005ABE7E push ecx
    Push(c, c.ecx);  // 005ABE7F push ecx
    c.ecx = c.esp;  // 005ABE80 mov ecx, esp
    W32(c.ecx, c.eax);  // 005ABE82 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x005ABE89);  // 005ABE84 call 0x0011E570
    c.eax = R32(0x921E54u);  // 005ABE89 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005ABE8E add esp, 0x08
    if (c.eax != 0) {  // 005ABE93 jz 0x005ABE9A
        c.eax = c.eax + 0x4u;  // 005ABE95 add eax, 0x04
        goto loc_005ABE9C;  // 005ABE98 jmp 0x005ABE9C
    }
    c.eax = 0u;  // 005ABE9A xor eax, eax
loc_005ABE9C:
    c.edx = R32(c.eax);  // 005ABE9C mov edx, [eax]
    Push(c, c.ecx);  // 005ABE9E push ecx
    c.ecx = c.esp;  // 005ABE9F mov ecx, esp
    Push(c, 0x5AB1A0u);  // 005ABEA1 push 0x5AB1A0
    Push(c, 0x0u);  // 005ABEA6 push 0x00
    Push(c, 0x0u);  // 005ABEA8 push 0x00
    Push(c, 0x0u);  // 005ABEAA push 0x00
    Push(c, 0x0u);  // 005ABEAC push 0x00
    W32(c.ecx, c.edx);  // 005ABEAE mov [ecx], edx
    CallAt(c, 0x0011A910, 0x005ABEB5);  // 005ABEB0 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005ABEB5 add esp, 0x18
    c.esi = Pop(c);  // 005ABEB8 pop esi
    return Ret(c);  // 005ABEB9 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00567290) { decomp::BroLvl_libeator_GetOrigin_Spawn_script_origin(ctx); }
DECOMP_FUNC(00568B70) { decomp::BroLvl_libeator_GetOrigin_Distance_update_objective(ctx); }
DECOMP_FUNC(0056DC70) { decomp::BroLvl_libeator_WaitTill_QueueNotify(ctx); }
DECOMP_FUNC(0056E670) { decomp::BroLvl_libeator_RandomFloat_PlaySound_ship_flakfire_dual(ctx); }
DECOMP_FUNC(0056EF70) { decomp::BroLvl_libeator_WaitTill_003768B8_IsDefined_LIBEATOR(ctx); }
DECOMP_FUNC(0057B060) { decomp::BroLvl_libeator_WaitTill_GetOrigin_script_origin(ctx); }
DECOMP_FUNC(0057C9E0) { decomp::BroLvl_libeator_WaitTill_GetOrigin_script_origin_57C9E0(ctx); }
DECOMP_FUNC(00592620) { decomp::BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find_lib_plane_explode_sec_a(ctx); }
DECOMP_FUNC(00599720) { decomp::BroLvl_libeator_PlayDialogArray_StartThread_ent_ent_ent_KASSPASS(ctx); }
DECOMP_FUNC(005AB580) { decomp::BroLvl_libeator_EndOn_GetTurretTarget(ctx); }
DECOMP_FUNC(005ABDE0) { decomp::BroLvl_libeator_EndOn_WaitTill(ctx); }
