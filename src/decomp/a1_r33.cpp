// Agent 1, round 33: small functions from 0x160010 to 0x17A440, more of the first missions' script code: calls
// that fill a callee's missing arguments with the undefined values (0x922EA4..0x922EC0) or the level's values,
// effect origins ("script_origin" named "_fx_creation"), vehicle set ups, level checks and thread starts, and the
// script functor's constructor and run.
// Named from what the code does; a wrapper is named after the callee it fills in for.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) are indirect calls, as in the game.
//
#include <cmath>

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

}  // namespace

// Mission_Call15C390_Level (00160010): calls 0x15C390 with the argument and the level value 0x922E88
void Mission_Call15C390_Level(X86Context& c) {
    c.eax = R32(0x922E88u);  // 00160010 mov eax, [0x00922E88]
    Push(c, c.eax);  // 00160015 push eax
    Push(c, c.ecx);  // 00160016 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00160017 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0016001B mov eax, esp
    W32(c.eax, c.ecx);  // 0016001D mov [eax], ecx
    CallAt(c, 0x0015C390, 0x00160024);  // 0016001F call 0x0015C390
    c.esp = c.esp + 0x8u;  // 00160024 add esp, 0x08
    return Ret(c);  // 00160027 ret
}

// Mission_LevelCheck438C482F_Day (00160030): copies the level table at +0x57C and, when key 0x438C482F is missing (0x461120), calls 0x15D170 with "day"
void Mission_LevelCheck438C482F_Day(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 00160030 sub esp, 0x2C
    c.eax = R32(0x922EE0u);  // 00160033 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x57Cu;  // 00160038 add eax, 0x57C
    Push(c, c.eax);  // 0016003D push eax
    c.ecx = c.esp + 0x8u;  // 0016003E lea ecx, [esp+0x08]
    CallAt(c, 0x00460D40, 0x00160047);  // 00160042 call 0x00460D40
    c.ecx = c.esp + 0x4u;  // 00160047 lea ecx, [esp+0x04]
    CallAt(c, 0x0045EBE0, 0x00160050);  // 0016004B call 0x0045EBE0
    c.ecx = R32(0x922EE0u);  // 00160050 mov ecx, [0x00922EE0]
    c.eax = c.esp;  // 00160056 lea eax, [esp]
    Push(c, c.eax);  // 00160059 push eax
    c.ecx = c.ecx + 0x57Cu;  // 0016005A add ecx, 0x57C
    W32(c.esp + 0x4u, 0x438C482Fu);  // 00160060 mov dword ptr [esp+0x04], 0x438C482F
    CallAt(c, 0x00461120, 0x0016006D);  // 00160068 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 00160070 jnz 0x00160098
        Push(c, c.ecx);  // 00160072 push ecx
        c.ecx = c.esp;  // 00160073 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 00160075 mov [esp+0x04], esp
        Push(c, 0x7FF364u);  // 00160079 push 0x7FF364
        CallAt(c, 0x0011EB50, 0x00160083);  // 0016007E call 0x0011EB50
        Push(c, c.ecx);  // 00160083 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 00160084 mov ecx, [esp+0x38]
        c.eax = c.esp;  // 00160088 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 0016008A mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 0016008E mov [eax], ecx
        CallAt(c, 0x0015D170, 0x00160095);  // 00160090 call 0x0015D170
        c.esp = c.esp + 0x8u;  // 00160095 add esp, 0x08
    }
    c.esp = c.esp + 0x2Cu;  // 00160098 add esp, 0x2C
    return Ret(c);  // 0016009B ret
}

// Mission_LevelCheck438C482F_Day2 (001600A0): copies the level table at +0x57C and, when key 0x438C482F is missing (0x461120), calls 0x15D170 with "day"
void Mission_LevelCheck438C482F_Day2(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 001600A0 sub esp, 0x2C
    c.eax = R32(0x922EE0u);  // 001600A3 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x57Cu;  // 001600A8 add eax, 0x57C
    Push(c, c.eax);  // 001600AD push eax
    c.ecx = c.esp + 0x8u;  // 001600AE lea ecx, [esp+0x08]
    CallAt(c, 0x00460D40, 0x001600B7);  // 001600B2 call 0x00460D40
    c.ecx = c.esp + 0x4u;  // 001600B7 lea ecx, [esp+0x04]
    CallAt(c, 0x0045EBE0, 0x001600C0);  // 001600BB call 0x0045EBE0
    c.ecx = R32(0x922EE0u);  // 001600C0 mov ecx, [0x00922EE0]
    c.eax = c.esp;  // 001600C6 lea eax, [esp]
    Push(c, c.eax);  // 001600C9 push eax
    c.ecx = c.ecx + 0x57Cu;  // 001600CA add ecx, 0x57C
    W32(c.esp + 0x4u, 0x438C482Fu);  // 001600D0 mov dword ptr [esp+0x04], 0x438C482F
    CallAt(c, 0x00461120, 0x001600DD);  // 001600D8 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 001600E0 jnz 0x00160108
        Push(c, c.ecx);  // 001600E2 push ecx
        c.ecx = c.esp;  // 001600E3 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 001600E5 mov [esp+0x04], esp
        Push(c, 0x7FF364u);  // 001600E9 push 0x7FF364
        CallAt(c, 0x0011EB50, 0x001600F3);  // 001600EE call 0x0011EB50
        Push(c, c.ecx);  // 001600F3 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 001600F4 mov ecx, [esp+0x38]
        c.eax = c.esp;  // 001600F8 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 001600FA mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 001600FE mov [eax], ecx
        CallAt(c, 0x0015D170, 0x00160105);  // 00160100 call 0x0015D170
        c.esp = c.esp + 0x8u;  // 00160105 add esp, 0x08
    }
    c.esp = c.esp + 0x2Cu;  // 00160108 add esp, 0x2C
    return Ret(c);  // 0016010B ret
}

// Mission_LevelCheck438C482F_Day3 (00163980): copies the level table at +0x57C and, when key 0x438C482F is missing (0x461120), calls 0x15D170 with "day"
void Mission_LevelCheck438C482F_Day3(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 00163980 sub esp, 0x2C
    c.eax = R32(0x922EE0u);  // 00163983 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x57Cu;  // 00163988 add eax, 0x57C
    Push(c, c.eax);  // 0016398D push eax
    c.ecx = c.esp + 0x8u;  // 0016398E lea ecx, [esp+0x08]
    CallAt(c, 0x00460D40, 0x00163997);  // 00163992 call 0x00460D40
    c.ecx = c.esp + 0x4u;  // 00163997 lea ecx, [esp+0x04]
    CallAt(c, 0x0045EBE0, 0x001639A0);  // 0016399B call 0x0045EBE0
    c.ecx = R32(0x922EE0u);  // 001639A0 mov ecx, [0x00922EE0]
    c.eax = c.esp;  // 001639A6 lea eax, [esp]
    Push(c, c.eax);  // 001639A9 push eax
    c.ecx = c.ecx + 0x57Cu;  // 001639AA add ecx, 0x57C
    W32(c.esp + 0x4u, 0x438C482Fu);  // 001639B0 mov dword ptr [esp+0x04], 0x438C482F
    CallAt(c, 0x00461120, 0x001639BD);  // 001639B8 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 001639C0 jnz 0x001639E8
        Push(c, c.ecx);  // 001639C2 push ecx
        c.ecx = c.esp;  // 001639C3 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 001639C5 mov [esp+0x04], esp
        Push(c, 0x7FF364u);  // 001639C9 push 0x7FF364
        CallAt(c, 0x0011EB50, 0x001639D3);  // 001639CE call 0x0011EB50
        Push(c, c.ecx);  // 001639D3 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 001639D4 mov ecx, [esp+0x38]
        c.eax = c.esp;  // 001639D8 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 001639DA mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 001639DE mov [eax], ecx
        CallAt(c, 0x0015D170, 0x001639E5);  // 001639E0 call 0x0015D170
        c.esp = c.esp + 0x8u;  // 001639E5 add esp, 0x08
    }
    c.esp = c.esp + 0x2Cu;  // 001639E8 add esp, 0x2C
    return Ret(c);  // 001639EB ret
}

// Fx_CreateScriptOrigin15F380 (00164E20): spawns a "script_origin" (0x9222F0), names it "_fx_creation" (0x922B54) and passes it to 0x15F380
void Fx_CreateScriptOrigin15F380(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00164E20 push 0xFFFFFFFF
    Push(c, 0x36E322u);  // 00164E22 push 0x36E322
    c.eax = R32(c.fs_base);  // 00164E27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00164E2D push eax
    W32(c.fs_base, c.esp);  // 00164E2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00164E35 sub esp, 0x08
    Push(c, c.esi);  // 00164E38 push esi
    Push(c, 0x83AB88u);  // 00164E39 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 00164E3E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00164E47);  // 00164E42 call 0x0011EB50
    Push(c, 0x0u);  // 00164E47 push 0x00
    c.eax = c.esp + 0x28u;  // 00164E49 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00164E4D push eax
    c.ecx = c.esp + 0xCu;  // 00164E4E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00164E52 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 00164E53 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9222F0u), 0x00164E61);  // 00164E5B call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00164E61 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00164E64 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00164E68 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00164E6A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00164E77);  // 00164E72 call 0x0011D640
    Push(c, 0x825234u);  // 00164E77 push 0x825234
    c.ecx = c.esp + 0xCu;  // 00164E7C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00164E85);  // 00164E80 call 0x0011EB50
    Push(c, c.ecx);  // 00164E85 push ecx
    c.edx = c.esp + 0xCu;  // 00164E86 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00164E8A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00164E8C mov [esp+0x08], esp
    Push(c, c.edx);  // 00164E90 push edx
    W32(c.esp + 0x1Cu, 0x1u);  // 00164E91 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x00164E9E);  // 00164E99 call 0x0011D5E0
    Push(c, c.esi);  // 00164E9E push esi
    CallAt(c, R32(0x922B54u), 0x00164EA5);  // 00164E9F call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00164EA5 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00164EA8 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00164EAC mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00164EB9);  // 00164EB4 call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 00164EB9 mov eax, [esp+0x3C]
    c.edx = R32(c.esp + 0x30u);  // 00164EBD mov edx, [esp+0x30]
    Push(c, c.eax);  // 00164EC1 push eax
    c.eax = R32(c.esp + 0x38u);  // 00164EC2 mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00164EC6 sub esp, 0x0C
    c.ecx = c.esp;  // 00164EC9 mov ecx, esp
    W32(c.ecx, c.edx);  // 00164ECB mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 00164ECD mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 00164ED1 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 00164ED4 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x34u);  // 00164ED7 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 00164EDB mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00164EDF sub esp, 0x0C
    c.eax = c.esp;  // 00164EE2 mov eax, esp
    W32(c.eax, c.ecx);  // 00164EE4 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00164EE6 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00164EEA mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00164EED mov edx, [esp+0x3C]
    Push(c, c.edx);  // 00164EF1 push edx
    Push(c, c.ecx);  // 00164EF2 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00164EF3 mov [eax+0x08], ecx
    c.eax = c.esp;  // 00164EF6 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 00164EF8 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 00164EFC mov [eax], esi
    CallAt(c, 0x0015F380, 0x00164F03);  // 00164EFE call 0x0015F380
    c.ecx = R32(c.esp + 0x30u);  // 00164F03 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x24u;  // 00164F07 add esp, 0x24
    W32(c.fs_base, c.ecx);  // 00164F0A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00164F11 pop esi
    c.esp = c.esp + 0x14u;  // 00164F12 add esp, 0x14
    return Ret(c);  // 00164F15 ret
}

// Call15F380_Args_164F20 (00164F20): calls 0x15F380 with its arguments and the undefined float, the undefined vector
void Call15F380_Args_164F20(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 00164F20 sub esp, 0x1C
    LoadSS(c, 0, R32(0x922EACu));  // 00164F23 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 00164F2B movss [esp], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00164F30 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp);  // 00164F38 mov eax, [esp]
    Push(c, c.eax);  // 00164F3B push eax
    c.esp = c.esp - 0xCu;  // 00164F3C sub esp, 0x0C
    c.ecx = c.esp;  // 00164F3F mov ecx, esp
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00164F41 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 00164F47 mov edx, [esp+0x14]
    W32(c.ecx, c.edx);  // 00164F4B mov [ecx], edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00164F4D movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 00164F53 mov eax, [esp+0x18]
    W32(c.ecx + 0x4u, c.eax);  // 00164F57 mov [ecx+0x04], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00164F5A movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 00164F60 mov edx, [esp+0x1C]
    W32(c.ecx + 0x8u, c.edx);  // 00164F64 mov [ecx+0x08], edx
    c.esp = c.esp - 0xCu;  // 00164F67 sub esp, 0x0C
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00164F6A movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 00164F70 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 00164F74 mov eax, esp
    W32(c.eax, c.ecx);  // 00164F76 mov [eax], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00164F78 movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 00164F7E mov edx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 00164F82 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x40u);  // 00164F85 mov edx, [esp+0x40]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00164F89 movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 00164F8F mov ecx, [esp+0x34]
    Push(c, c.edx);  // 00164F93 push edx
    Push(c, c.ecx);  // 00164F94 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00164F95 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x44u);  // 00164F98 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 00164F9C mov eax, esp
    W32(c.eax, c.ecx);  // 00164F9E mov [eax], ecx
    CallAt(c, 0x0015F380, 0x00164FA5);  // 00164FA0 call 0x0015F380
    c.esp = c.esp + 0x40u;  // 00164FA5 add esp, 0x40
    return Ret(c);  // 00164FA8 ret
}

// Call15F380_Args_164FB0 (00164FB0): calls 0x15F380 with its arguments and the undefined float, the undefined vector
void Call15F380_Args_164FB0(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00164FB0 sub esp, 0x10
    LoadSS(c, 0, R32(0x922EACu));  // 00164FB3 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(c.esp + 0x1Cu);  // 00164FBB mov edx, [esp+0x1C]
    W32(c.esp, c.xmm[0].u[0]);  // 00164FBF movss [esp], xmm0
    c.eax = R32(c.esp);  // 00164FC4 mov eax, [esp]
    LoadSS(c, 0, R32(0x922EB8u));  // 00164FC7 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 00164FCF push eax
    c.eax = R32(c.esp + 0x24u);  // 00164FD0 mov eax, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 00164FD4 sub esp, 0x0C
    c.ecx = c.esp;  // 00164FD7 mov ecx, esp
    W32(c.ecx, c.edx);  // 00164FD9 mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 00164FDB mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.eax);  // 00164FDF mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 00164FE2 mov [ecx+0x08], edx
    c.esp = c.esp - 0xCu;  // 00164FE5 sub esp, 0x0C
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00164FE8 movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 00164FEE mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00164FF2 mov eax, esp
    W32(c.eax, c.ecx);  // 00164FF4 mov [eax], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00164FF6 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 00164FFC mov edx, [esp+0x24]
    W32(c.eax + 0x4u, c.edx);  // 00165000 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x34u);  // 00165003 mov edx, [esp+0x34]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00165007 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 0016500D mov ecx, [esp+0x28]
    Push(c, c.edx);  // 00165011 push edx
    Push(c, c.ecx);  // 00165012 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00165013 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x38u);  // 00165016 mov ecx, [esp+0x38]
    c.eax = c.esp;  // 0016501A mov eax, esp
    W32(c.eax, c.ecx);  // 0016501C mov [eax], ecx
    CallAt(c, 0x0015F380, 0x00165023);  // 0016501E call 0x0015F380
    c.esp = c.esp + 0x34u;  // 00165023 add esp, 0x34
    return Ret(c);  // 00165026 ret
}

// Call15F380_Args_165030 (00165030): calls 0x15F380 with its arguments and the undefined vector
void Call15F380_Args_165030(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00165030 sub esp, 0x0C
    c.eax = R32(c.esp + 0x24u);  // 00165033 mov eax, [esp+0x24]
    c.edx = R32(c.esp + 0x18u);  // 00165037 mov edx, [esp+0x18]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016503B movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 00165043 push eax
    c.eax = R32(c.esp + 0x20u);  // 00165044 mov eax, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 00165048 sub esp, 0x0C
    c.ecx = c.esp;  // 0016504B mov ecx, esp
    W32(c.ecx, c.edx);  // 0016504D mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 0016504F mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 00165053 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 00165056 mov [ecx+0x08], edx
    c.esp = c.esp - 0xCu;  // 00165059 sub esp, 0x0C
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0016505C movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00165062 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 00165066 mov eax, esp
    W32(c.eax, c.ecx);  // 00165068 mov [eax], ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0016506A movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 00165070 mov edx, [esp+0x20]
    W32(c.eax + 0x4u, c.edx);  // 00165074 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x30u);  // 00165077 mov edx, [esp+0x30]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0016507B movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 00165081 mov ecx, [esp+0x24]
    Push(c, c.edx);  // 00165085 push edx
    Push(c, c.ecx);  // 00165086 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00165087 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x34u);  // 0016508A mov ecx, [esp+0x34]
    c.eax = c.esp;  // 0016508E mov eax, esp
    W32(c.eax, c.ecx);  // 00165090 mov [eax], ecx
    CallAt(c, 0x0015F380, 0x00165097);  // 00165092 call 0x0015F380
    c.esp = c.esp + 0x30u;  // 00165097 add esp, 0x30
    return Ret(c);  // 0016509A ret
}

// Call15F380_EntOrigin (001650A0): calls 0x15F380 with the entity's origin (0x922B20), its arguments and the undefined vector
void Call15F380_EntOrigin(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 001650A0 sub esp, 0x18
    c.eax = R32(c.esp + 0x24u);  // 001650A3 mov eax, [esp+0x24]
    Push(c, c.eax);  // 001650A7 push eax
    c.ecx = c.esp + 0x10u;  // 001650A8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 001650AC push ecx
    CallAt(c, R32(0x922B20u), 0x001650B3);  // 001650AD call [0x00922B20]
    c.edx = R32(c.esp + 0x30u);  // 001650B3 mov edx, [esp+0x30]
    LoadSS(c, 0, R32(0x922EB8u));  // 001650B7 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 001650BF add esp, 0x08
    Push(c, c.edx);  // 001650C2 push edx
    c.edx = R32(c.eax);  // 001650C3 mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 001650C5 sub esp, 0x0C
    c.ecx = c.esp;  // 001650C8 mov ecx, esp
    W32(c.ecx, c.edx);  // 001650CA mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 001650CC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001650CF mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 001650D2 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 001650D5 mov [ecx+0x08], eax
    c.esp = c.esp - 0xCu;  // 001650D8 sub esp, 0x0C
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001650DB movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 001650E1 mov edx, [esp+0x1C]
    c.ecx = c.esp;  // 001650E5 mov ecx, esp
    W32(c.ecx, c.edx);  // 001650E7 mov [ecx], edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001650E9 movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 001650EF mov eax, [esp+0x20]
    W32(c.ecx + 0x4u, c.eax);  // 001650F3 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x3Cu);  // 001650F6 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 001650FA push eax
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001650FB movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 00165101 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 00165105 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00165106 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x40u);  // 00165109 mov ecx, [esp+0x40]
    c.eax = c.esp;  // 0016510D mov eax, esp
    W32(c.eax, c.ecx);  // 0016510F mov [eax], ecx
    CallAt(c, 0x0015F380, 0x00165116);  // 00165111 call 0x0015F380
    c.esp = c.esp + 0x3Cu;  // 00165116 add esp, 0x3C
    return Ret(c);  // 00165119 ret
}

// Fx_CreateScriptOrigin15F720 (00165120): spawns a "script_origin" (0x9222F0), names it "_fx_creation" (0x922B54) and passes it to 0x15F720
void Fx_CreateScriptOrigin15F720(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00165120 push 0xFFFFFFFF
    Push(c, 0x36E33Cu);  // 00165122 push 0x36E33C
    c.eax = R32(c.fs_base);  // 00165127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016512D push eax
    W32(c.fs_base, c.esp);  // 0016512E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00165135 sub esp, 0x08
    Push(c, c.esi);  // 00165138 push esi
    Push(c, 0x83AB88u);  // 00165139 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 0016513E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00165147);  // 00165142 call 0x0011EB50
    Push(c, 0x0u);  // 00165147 push 0x00
    c.eax = c.esp + 0x28u;  // 00165149 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0016514D push eax
    c.ecx = c.esp + 0xCu;  // 0016514E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00165152 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 00165153 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9222F0u), 0x00165161);  // 0016515B call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00165161 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00165164 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00165168 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0016516A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00165177);  // 00165172 call 0x0011D640
    Push(c, 0x825234u);  // 00165177 push 0x825234
    c.ecx = c.esp + 0xCu;  // 0016517C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00165185);  // 00165180 call 0x0011EB50
    Push(c, c.ecx);  // 00165185 push ecx
    c.edx = c.esp + 0xCu;  // 00165186 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0016518A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0016518C mov [esp+0x08], esp
    Push(c, c.edx);  // 00165190 push edx
    W32(c.esp + 0x1Cu, 0x1u);  // 00165191 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x0016519E);  // 00165199 call 0x0011D5E0
    Push(c, c.esi);  // 0016519E push esi
    CallAt(c, R32(0x922B54u), 0x001651A5);  // 0016519F call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 001651A5 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 001651A8 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 001651AC mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001651B9);  // 001651B4 call 0x0011D640
    c.eax = R32(c.esp + 0x48u);  // 001651B9 mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x44u);  // 001651BD mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x40u);  // 001651C1 mov edx, [esp+0x40]
    Push(c, c.eax);  // 001651C5 push eax
    c.eax = R32(c.esp + 0x40u);  // 001651C6 mov eax, [esp+0x40]
    Push(c, c.ecx);  // 001651CA push ecx
    Push(c, c.edx);  // 001651CB push edx
    c.edx = R32(c.esp + 0x3Cu);  // 001651CC mov edx, [esp+0x3C]
    Push(c, c.eax);  // 001651D0 push eax
    c.eax = R32(c.esp + 0x44u);  // 001651D1 mov eax, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 001651D5 sub esp, 0x0C
    c.ecx = c.esp;  // 001651D8 mov ecx, esp
    W32(c.ecx, c.edx);  // 001651DA mov [ecx], edx
    c.edx = R32(c.esp + 0x54u);  // 001651DC mov edx, [esp+0x54]
    W32(c.ecx + 0x4u, c.eax);  // 001651E0 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x3Cu);  // 001651E3 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 001651E7 push eax
    Push(c, c.ecx);  // 001651E8 push ecx
    c.eax = c.esp;  // 001651E9 mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 001651EB mov [ecx+0x08], edx
    W32(c.esp + 0x6Cu, c.esp);  // 001651EE mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 001651F2 mov [eax], esi
    CallAt(c, 0x0015F720, 0x001651F9);  // 001651F4 call 0x0015F720
    c.ecx = R32(c.esp + 0x30u);  // 001651F9 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x24u;  // 001651FD add esp, 0x24
    W32(c.fs_base, c.ecx);  // 00165200 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00165207 pop esi
    c.esp = c.esp + 0x14u;  // 00165208 add esp, 0x14
    return Ret(c);  // 0016520B ret
}

// Call15F720_Args_165210 (00165210): calls 0x15F720 with its arguments and the level value 0x922E88, the undefined float, the undefined int (0x922EB4), the undefined vector
void Call15F720_Args_165210(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 00165210 sub esp, 0x14
    LoadSS(c, 0, R32(0x922EACu));  // 00165213 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x922EB4u);  // 0016521B mov ecx, [0x00922EB4]
    W32(c.esp, c.xmm[0].u[0]);  // 00165221 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00165226 mov eax, [esp]
    Push(c, c.eax);  // 00165229 push eax
    c.eax = R32(0x922E88u);  // 0016522A mov eax, [0x00922E88]
    Push(c, c.ecx);  // 0016522F push ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00165230 movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 00165236 mov edx, [esp+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016523A movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00165242 push edx
    Push(c, c.eax);  // 00165243 push eax
    c.esp = c.esp - 0xCu;  // 00165244 sub esp, 0x0C
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00165247 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 0016524D mov edx, [esp+0x24]
    c.ecx = c.esp;  // 00165251 mov ecx, esp
    W32(c.ecx, c.edx);  // 00165253 mov [ecx], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00165255 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 0016525B mov eax, [esp+0x28]
    W32(c.ecx + 0x4u, c.eax);  // 0016525F mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x38u);  // 00165262 mov eax, [esp+0x38]
    Push(c, c.eax);  // 00165266 push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00165267 movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 0016526D mov edx, [esp+0x30]
    Push(c, c.ecx);  // 00165271 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00165272 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x3Cu);  // 00165275 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 00165279 mov eax, esp
    W32(c.eax, c.ecx);  // 0016527B mov [eax], ecx
    CallAt(c, 0x0015F720, 0x00165282);  // 0016527D call 0x0015F720
    c.esp = c.esp + 0x38u;  // 00165282 add esp, 0x38
    return Ret(c);  // 00165285 ret
}

// Call15F720_Args_165290 (00165290): calls 0x15F720 with its arguments and the undefined float, the undefined int (0x922EB4)
void Call15F720_Args_165290(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00165290 sub esp, 0x08
    LoadSS(c, 0, R32(0x922EACu));  // 00165293 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 0016529B movss [esp], xmm0
    c.eax = R32(c.esp);  // 001652A0 mov eax, [esp]
    Push(c, c.eax);  // 001652A3 push eax
    c.eax = R32(0x922EB4u);  // 001652A4 mov eax, [0x00922EB4]
    Push(c, c.eax);  // 001652A9 push eax
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 001652AA movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 001652B0 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 001652B4 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 001652B5 mov ecx, [esp+0x24]
    Push(c, c.eax);  // 001652B9 push eax
    c.eax = R32(c.esp + 0x24u);  // 001652BA mov eax, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 001652BE sub esp, 0x0C
    c.edx = c.esp;  // 001652C1 mov edx, esp
    W32(c.edx, c.eax);  // 001652C3 mov [edx], eax
    c.eax = R32(c.esp + 0x38u);  // 001652C5 mov eax, [esp+0x38]
    W32(c.edx + 0x4u, c.ecx);  // 001652C9 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 001652CC mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001652D0 push ecx
    W32(c.edx + 0x8u, c.eax);  // 001652D1 mov [edx+0x08], eax
    c.edx = R32(c.esp + 0x2Cu);  // 001652D4 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 001652D8 push ecx
    c.eax = c.esp;  // 001652D9 mov eax, esp
    W32(c.eax, c.edx);  // 001652DB mov [eax], edx
    CallAt(c, 0x0015F720, 0x001652E2);  // 001652DD call 0x0015F720
    c.esp = c.esp + 0x2Cu;  // 001652E2 add esp, 0x2C
    return Ret(c);  // 001652E5 ret
}

// Call15F720_Args_1652F0 (001652F0): calls 0x15F720 with its arguments and the undefined float, the undefined int (0x922EB4)
void Call15F720_Args_1652F0(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 001652F0 sub esp, 0x08
    LoadSS(c, 0, R32(0x922EACu));  // 001652F3 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x922EB4u);  // 001652FB mov ecx, [0x00922EB4]
    W32(c.esp, c.xmm[0].u[0]);  // 00165301 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00165306 mov eax, [esp]
    Push(c, c.eax);  // 00165309 push eax
    c.eax = R32(c.esp + 0x24u);  // 0016530A mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0016530E push ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0016530F movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 00165315 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 00165319 push edx
    c.edx = R32(c.esp + 0x20u);  // 0016531A mov edx, [esp+0x20]
    Push(c, c.eax);  // 0016531E push eax
    c.eax = R32(c.esp + 0x28u);  // 0016531F mov eax, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 00165323 sub esp, 0x0C
    c.ecx = c.esp;  // 00165326 mov ecx, esp
    W32(c.ecx, c.edx);  // 00165328 mov [ecx], edx
    c.edx = R32(c.esp + 0x38u);  // 0016532A mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 0016532E mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x2Cu);  // 00165331 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 00165335 push eax
    Push(c, c.ecx);  // 00165336 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00165337 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x30u);  // 0016533A mov ecx, [esp+0x30]
    c.eax = c.esp;  // 0016533E mov eax, esp
    W32(c.eax, c.ecx);  // 00165340 mov [eax], ecx
    CallAt(c, 0x0015F720, 0x00165347);  // 00165342 call 0x0015F720
    c.esp = c.esp + 0x2Cu;  // 00165347 add esp, 0x2C
    return Ret(c);  // 0016534A ret
}

// Call15F720_Args_165350 (00165350): calls 0x15F720 with its arguments and the undefined float, the undefined int (0x922EB4)
void Call15F720_Args_165350(X86Context& c) {
    Push(c, c.ecx);  // 00165350 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00165351 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x922EB4u);  // 00165359 mov ecx, [0x00922EB4]
    c.edx = R32(c.esp + 0x20u);  // 0016535F mov edx, [esp+0x20]
    W32(c.esp, c.xmm[0].u[0]);  // 00165363 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00165368 mov eax, [esp]
    Push(c, c.eax);  // 0016536B push eax
    c.eax = R32(c.esp + 0x20u);  // 0016536C mov eax, [esp+0x20]
    Push(c, c.ecx);  // 00165370 push ecx
    Push(c, c.edx);  // 00165371 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 00165372 mov edx, [esp+0x1C]
    Push(c, c.eax);  // 00165376 push eax
    c.eax = R32(c.esp + 0x24u);  // 00165377 mov eax, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 0016537B sub esp, 0x0C
    c.ecx = c.esp;  // 0016537E mov ecx, esp
    W32(c.ecx, c.edx);  // 00165380 mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 00165382 mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.eax);  // 00165386 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x28u);  // 00165389 mov eax, [esp+0x28]
    Push(c, c.eax);  // 0016538D push eax
    Push(c, c.ecx);  // 0016538E push ecx
    W32(c.ecx + 0x8u, c.edx);  // 0016538F mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x2Cu);  // 00165392 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 00165396 mov eax, esp
    W32(c.eax, c.ecx);  // 00165398 mov [eax], ecx
    CallAt(c, 0x0015F720, 0x0016539F);  // 0016539A call 0x0015F720
    c.esp = c.esp + 0x28u;  // 0016539F add esp, 0x28
    return Ret(c);  // 001653A2 ret
}

// Level_StartThread164750 (001660B0): starts 0x164750 as a script thread on the level (0x11A910)
void Level_StartThread164750(X86Context& c) {
    c.eax = R32(0x922EE0u);  // 001660B0 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 001660B7 jz 0x001660BE
        c.eax = c.eax + 0x4u;  // 001660B9 add eax, 0x04
        goto loc_001660C0;  // 001660BC jmp 0x001660C0
    }
    c.eax = 0u;  // 001660BE xor eax, eax
loc_001660C0:
    c.eax = R32(c.eax);  // 001660C0 mov eax, [eax]
    Push(c, c.ecx);  // 001660C2 push ecx
    c.ecx = c.esp;  // 001660C3 mov ecx, esp
    Push(c, 0x164750u);  // 001660C5 push 0x164750
    Push(c, 0x0u);  // 001660CA push 0x00
    Push(c, 0x0u);  // 001660CC push 0x00
    Push(c, 0x0u);  // 001660CE push 0x00
    Push(c, 0x0u);  // 001660D0 push 0x00
    W32(c.ecx, c.eax);  // 001660D2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x001660D9);  // 001660D4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 001660D9 add esp, 0x18
    return Ret(c);  // 001660DC ret
}

// Call164E20_Args_1660E0 (001660E0): calls 0x164E20 with its arguments and the undefined float, the undefined vector, the level (0x922EE0)
void Call164E20_Args_1660E0(X86Context& c) {
    c.eax = R32(0x922EE0u);  // 001660E0 mov eax, [0x00922EE0]
    c.esp = c.esp - 0x10u;  // 001660E5 sub esp, 0x10
    if (c.eax != 0) {  // 001660EA jz 0x001660F1
        c.eax = c.eax + 0x4u;  // 001660EC add eax, 0x04
        goto loc_001660F3;  // 001660EF jmp 0x001660F3
    }
    c.eax = 0u;  // 001660F1 xor eax, eax
loc_001660F3:
    LoadSS(c, 0, R32(0x922EACu));  // 001660F3 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 001660FB movss [esp], xmm0
    c.ecx = R32(c.esp);  // 00166100 mov ecx, [esp]
    LoadSS(c, 0, R32(0x922EB8u));  // 00166103 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 0016610B push ecx
    c.eax = R32(c.eax);  // 0016610C mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 0016610E sub esp, 0x0C
    c.edx = c.esp;  // 00166111 mov edx, esp
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00166113 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 00166119 mov ecx, [esp+0x14]
    W32(c.edx, c.ecx);  // 0016611D mov [edx], ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0016611F movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 00166125 mov ecx, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 00166129 mov [edx+0x04], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0016612C movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00166132 mov ecx, [esp+0x1C]
    W32(c.edx + 0x8u, c.ecx);  // 00166136 mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00166139 mov ecx, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 0016613D sub esp, 0x0C
    c.edx = c.esp;  // 00166140 mov edx, esp
    W32(c.edx, c.ecx);  // 00166142 mov [edx], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00166144 mov ecx, [esp+0x3C]
    W32(c.edx + 0x4u, c.ecx);  // 00166148 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x40u);  // 0016614B mov ecx, [esp+0x40]
    W32(c.edx + 0x8u, c.ecx);  // 0016614F mov [edx+0x08], ecx
    c.edx = R32(c.esp + 0x34u);  // 00166152 mov edx, [esp+0x34]
    Push(c, c.edx);  // 00166156 push edx
    Push(c, c.ecx);  // 00166157 push ecx
    c.ecx = c.esp;  // 00166158 mov ecx, esp
    W32(c.ecx, c.eax);  // 0016615A mov [ecx], eax
    CallAt(c, 0x00164E20, 0x00166161);  // 0016615C call 0x00164E20
    c.esp = c.esp + 0x34u;  // 00166161 add esp, 0x34
    return Ret(c);  // 00166164 ret
}

// Call164E20_Args_166170 (00166170): calls 0x164E20 with its arguments and the undefined float
void Call164E20_Args_166170(X86Context& c) {
    Push(c, c.ecx);  // 00166170 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00166171 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(c.esp + 0x1Cu);  // 00166179 mov edx, [esp+0x1C]
    W32(c.esp, c.xmm[0].u[0]);  // 0016617D movss [esp], xmm0
    c.eax = R32(c.esp);  // 00166182 mov eax, [esp]
    Push(c, c.eax);  // 00166185 push eax
    c.eax = R32(c.esp + 0x24u);  // 00166186 mov eax, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 0016618A sub esp, 0x0C
    c.ecx = c.esp;  // 0016618D mov ecx, esp
    W32(c.ecx, c.edx);  // 0016618F mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 00166191 mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.eax);  // 00166195 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 00166198 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x20u);  // 0016619B mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0016619F mov edx, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 001661A3 sub esp, 0x0C
    c.eax = c.esp;  // 001661A6 mov eax, esp
    W32(c.eax, c.ecx);  // 001661A8 mov [eax], ecx
    c.ecx = R32(c.esp + 0x34u);  // 001661AA mov ecx, [esp+0x34]
    W32(c.eax + 0x4u, c.edx);  // 001661AE mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x28u);  // 001661B1 mov edx, [esp+0x28]
    Push(c, c.edx);  // 001661B5 push edx
    Push(c, c.ecx);  // 001661B6 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 001661B7 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 001661BA mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 001661BE mov eax, esp
    W32(c.eax, c.ecx);  // 001661C0 mov [eax], ecx
    CallAt(c, 0x00164E20, 0x001661C7);  // 001661C2 call 0x00164E20
    c.esp = c.esp + 0x28u;  // 001661C7 add esp, 0x28
    return Ret(c);  // 001661CA ret
}

// Call165120_Args_1661D0 (001661D0): calls 0x165120 with its arguments and the undefined float, the undefined int (0x922EB4), the undefined vector
void Call165120_Args_1661D0(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 001661D0 sub esp, 0x14
    LoadSS(c, 0, R32(0x922EACu));  // 001661D3 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 001661DB movss [esp], xmm0
    c.eax = R32(c.esp);  // 001661E0 mov eax, [esp]
    Push(c, c.eax);  // 001661E3 push eax
    c.eax = R32(0x922EB4u);  // 001661E4 mov eax, [0x00922EB4]
    Push(c, c.eax);  // 001661E9 push eax
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 001661EA movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 001661F0 mov ecx, [esp+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 001661F4 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 001661FC push ecx
    Push(c, c.eax);  // 001661FD push eax
    c.esp = c.esp - 0xCu;  // 001661FE sub esp, 0x0C
    c.edx = c.esp;  // 00166201 mov edx, esp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00166203 movss [esp+0x24], xmm0
    c.eax = R32(c.esp + 0x24u);  // 00166209 mov eax, [esp+0x24]
    W32(c.edx, c.eax);  // 0016620D mov [edx], eax
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0016620F movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 00166215 mov ecx, [esp+0x28]
    W32(c.edx + 0x4u, c.ecx);  // 00166219 mov [edx+0x04], ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0016621C movss [esp+0x2C], xmm0
    c.eax = R32(c.esp + 0x2Cu);  // 00166222 mov eax, [esp+0x2C]
    W32(c.edx + 0x8u, c.eax);  // 00166226 mov [edx+0x08], eax
    c.edx = R32(c.esp + 0x3Cu);  // 00166229 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 0016622D mov eax, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 00166231 sub esp, 0x0C
    c.ecx = c.esp;  // 00166234 mov ecx, esp
    W32(c.ecx, c.edx);  // 00166236 mov [ecx], edx
    c.edx = R32(c.esp + 0x50u);  // 00166238 mov edx, [esp+0x50]
    W32(c.ecx + 0x4u, c.eax);  // 0016623C mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x44u);  // 0016623F mov eax, [esp+0x44]
    Push(c, c.eax);  // 00166243 push eax
    Push(c, c.ecx);  // 00166244 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00166245 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x48u);  // 00166248 mov ecx, [esp+0x48]
    c.eax = c.esp;  // 0016624C mov eax, esp
    W32(c.eax, c.ecx);  // 0016624E mov [eax], ecx
    CallAt(c, 0x00165120, 0x00166255);  // 00166250 call 0x00165120
    c.esp = c.esp + 0x44u;  // 00166255 add esp, 0x44
    return Ret(c);  // 00166258 ret
}

// Call165120_Args_166260 (00166260): calls 0x165120 with its arguments and the undefined float, the undefined int (0x922EB4)
void Call165120_Args_166260(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00166260 sub esp, 0x08
    LoadSS(c, 0, R32(0x922EACu));  // 00166263 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 0016626B movss [esp], xmm0
    c.eax = R32(c.esp);  // 00166270 mov eax, [esp]
    Push(c, c.eax);  // 00166273 push eax
    c.eax = R32(0x922EB4u);  // 00166274 mov eax, [0x00922EB4]
    Push(c, c.eax);  // 00166279 push eax
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0016627A movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 00166280 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00166284 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 00166285 mov ecx, [esp+0x30]
    Push(c, c.eax);  // 00166289 push eax
    c.eax = R32(c.esp + 0x30u);  // 0016628A mov eax, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 0016628E sub esp, 0x0C
    c.edx = c.esp;  // 00166291 mov edx, esp
    W32(c.edx, c.eax);  // 00166293 mov [edx], eax
    c.eax = R32(c.esp + 0x44u);  // 00166295 mov eax, [esp+0x44]
    W32(c.edx + 0x4u, c.ecx);  // 00166299 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 0016629C mov [edx+0x08], eax
    c.edx = R32(c.esp + 0x30u);  // 0016629F mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 001662A3 mov eax, [esp+0x34]
    c.esp = c.esp - 0xCu;  // 001662A7 sub esp, 0x0C
    c.ecx = c.esp;  // 001662AA mov ecx, esp
    W32(c.ecx, c.edx);  // 001662AC mov [ecx], edx
    c.edx = R32(c.esp + 0x44u);  // 001662AE mov edx, [esp+0x44]
    W32(c.ecx + 0x4u, c.eax);  // 001662B2 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x38u);  // 001662B5 mov eax, [esp+0x38]
    Push(c, c.eax);  // 001662B9 push eax
    Push(c, c.ecx);  // 001662BA push ecx
    W32(c.ecx + 0x8u, c.edx);  // 001662BB mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x3Cu);  // 001662BE mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 001662C2 mov eax, esp
    W32(c.eax, c.ecx);  // 001662C4 mov [eax], ecx
    CallAt(c, 0x00165120, 0x001662CB);  // 001662C6 call 0x00165120
    c.esp = c.esp + 0x38u;  // 001662CB add esp, 0x38
    return Ret(c);  // 001662CE ret
}

// Call165120_Args_1662D0 (001662D0): calls 0x165120 with its arguments and the undefined float, the undefined int (0x922EB4)
void Call165120_Args_1662D0(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 001662D0 sub esp, 0x08
    LoadSS(c, 0, R32(0x922EACu));  // 001662D3 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x922EB4u);  // 001662DB mov ecx, [0x00922EB4]
    W32(c.esp, c.xmm[0].u[0]);  // 001662E1 movss [esp], xmm0
    c.eax = R32(c.esp);  // 001662E6 mov eax, [esp]
    Push(c, c.eax);  // 001662E9 push eax
    c.eax = R32(c.esp + 0x30u);  // 001662EA mov eax, [esp+0x30]
    Push(c, c.ecx);  // 001662EE push ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 001662EF movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 001662F5 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 001662F9 push edx
    c.edx = R32(c.esp + 0x2Cu);  // 001662FA mov edx, [esp+0x2C]
    Push(c, c.eax);  // 001662FE push eax
    c.eax = R32(c.esp + 0x34u);  // 001662FF mov eax, [esp+0x34]
    c.esp = c.esp - 0xCu;  // 00166303 sub esp, 0x0C
    c.ecx = c.esp;  // 00166306 mov ecx, esp
    W32(c.ecx, c.edx);  // 00166308 mov [ecx], edx
    c.edx = R32(c.esp + 0x44u);  // 0016630A mov edx, [esp+0x44]
    W32(c.ecx + 0x4u, c.eax);  // 0016630E mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 00166311 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x30u);  // 00166314 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00166318 mov edx, [esp+0x34]
    c.esp = c.esp - 0xCu;  // 0016631C sub esp, 0x0C
    c.eax = c.esp;  // 0016631F mov eax, esp
    W32(c.eax, c.ecx);  // 00166321 mov [eax], ecx
    c.ecx = R32(c.esp + 0x44u);  // 00166323 mov ecx, [esp+0x44]
    W32(c.eax + 0x4u, c.edx);  // 00166327 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 0016632A mov edx, [esp+0x38]
    Push(c, c.edx);  // 0016632E push edx
    Push(c, c.ecx);  // 0016632F push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00166330 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00166333 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 00166337 mov eax, esp
    W32(c.eax, c.ecx);  // 00166339 mov [eax], ecx
    CallAt(c, 0x00165120, 0x00166340);  // 0016633B call 0x00165120
    c.esp = c.esp + 0x38u;  // 00166340 add esp, 0x38
    return Ret(c);  // 00166343 ret
}

// Call165120_Args_166350 (00166350): calls 0x165120 with its arguments and the undefined float, the undefined int (0x922EB4), the undefined vector
void Call165120_Args_166350(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 00166350 sub esp, 0x14
    LoadSS(c, 0, R32(0x922EACu));  // 00166353 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x922EB4u);  // 0016635B mov ecx, [0x00922EB4]
    W32(c.esp, c.xmm[0].u[0]);  // 00166361 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00166366 mov eax, [esp]
    Push(c, c.eax);  // 00166369 push eax
    c.eax = R32(c.esp + 0x30u);  // 0016636A mov eax, [esp+0x30]
    Push(c, c.ecx);  // 0016636E push ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0016636F movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 00166375 mov edx, [esp+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00166379 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00166381 push edx
    Push(c, c.eax);  // 00166382 push eax
    c.esp = c.esp - 0xCu;  // 00166383 sub esp, 0x0C
    c.ecx = c.esp;  // 00166386 mov ecx, esp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00166388 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 0016638E mov edx, [esp+0x24]
    W32(c.ecx, c.edx);  // 00166392 mov [ecx], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00166394 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 0016639A mov eax, [esp+0x28]
    W32(c.ecx + 0x4u, c.eax);  // 0016639E mov [ecx+0x04], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001663A1 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 001663A7 mov edx, [esp+0x2C]
    W32(c.ecx + 0x8u, c.edx);  // 001663AB mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x3Cu);  // 001663AE mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 001663B2 mov edx, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 001663B6 sub esp, 0x0C
    c.eax = c.esp;  // 001663B9 mov eax, esp
    W32(c.eax, c.ecx);  // 001663BB mov [eax], ecx
    c.ecx = R32(c.esp + 0x50u);  // 001663BD mov ecx, [esp+0x50]
    W32(c.eax + 0x4u, c.edx);  // 001663C1 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x44u);  // 001663C4 mov edx, [esp+0x44]
    Push(c, c.edx);  // 001663C8 push edx
    Push(c, c.ecx);  // 001663C9 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 001663CA mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x48u);  // 001663CD mov ecx, [esp+0x48]
    c.eax = c.esp;  // 001663D1 mov eax, esp
    W32(c.eax, c.ecx);  // 001663D3 mov [eax], ecx
    CallAt(c, 0x00165120, 0x001663DA);  // 001663D5 call 0x00165120
    c.esp = c.esp + 0x44u;  // 001663DA add esp, 0x44
    return Ret(c);  // 001663DD ret
}

// Call165120_Args_1663E0 (001663E0): calls 0x165120 with its arguments and the undefined float, the undefined int (0x922EB4)
void Call165120_Args_1663E0(X86Context& c) {
    Push(c, c.ecx);  // 001663E0 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 001663E1 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x922EB4u);  // 001663E9 mov ecx, [0x00922EB4]
    c.edx = R32(c.esp + 0x2Cu);  // 001663EF mov edx, [esp+0x2C]
    W32(c.esp, c.xmm[0].u[0]);  // 001663F3 movss [esp], xmm0
    c.eax = R32(c.esp);  // 001663F8 mov eax, [esp]
    Push(c, c.eax);  // 001663FB push eax
    c.eax = R32(c.esp + 0x2Cu);  // 001663FC mov eax, [esp+0x2C]
    Push(c, c.ecx);  // 00166400 push ecx
    Push(c, c.edx);  // 00166401 push edx
    c.edx = R32(c.esp + 0x28u);  // 00166402 mov edx, [esp+0x28]
    Push(c, c.eax);  // 00166406 push eax
    c.eax = R32(c.esp + 0x30u);  // 00166407 mov eax, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 0016640B sub esp, 0x0C
    c.ecx = c.esp;  // 0016640E mov ecx, esp
    W32(c.ecx, c.edx);  // 00166410 mov [ecx], edx
    c.edx = R32(c.esp + 0x40u);  // 00166412 mov edx, [esp+0x40]
    W32(c.ecx + 0x4u, c.eax);  // 00166416 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 00166419 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x2Cu);  // 0016641C mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 00166420 mov edx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 00166424 sub esp, 0x0C
    c.eax = c.esp;  // 00166427 mov eax, esp
    W32(c.eax, c.ecx);  // 00166429 mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 0016642B mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 0016642F mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x34u);  // 00166432 mov edx, [esp+0x34]
    Push(c, c.edx);  // 00166436 push edx
    Push(c, c.ecx);  // 00166437 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00166438 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x38u);  // 0016643B mov ecx, [esp+0x38]
    c.eax = c.esp;  // 0016643F mov eax, esp
    W32(c.eax, c.ecx);  // 00166441 mov [eax], ecx
    CallAt(c, 0x00165120, 0x00166448);  // 00166443 call 0x00165120
    c.esp = c.esp + 0x34u;  // 00166448 add esp, 0x34
    return Ret(c);  // 0016644B ret
}

// Call1653B0_Args_166450 (00166450): calls 0x1653B0 with its arguments and the undefined float, the undefined int (0x922EB4), the undefined int
void Call1653B0_Args_166450(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00166450 sub esp, 0x10
    LoadSS(c, 0, R32(0x922EACu));  // 00166453 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 0016645B mov eax, [0x00922EB4]
    Push(c, c.eax);  // 00166460 push eax
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00166461 movss [esp+0x04], xmm0
    c.ecx = R32(c.esp + 0x4u);  // 00166467 mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 0016646B push ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0016646C movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 00166472 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 00166476 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00166477 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 0016647D mov eax, [esp+0x14]
    Push(c, c.eax);  // 00166481 push eax
    c.eax = R32(0x922EC0u);  // 00166482 mov eax, [0x00922EC0]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00166487 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 0016648D mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00166491 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00166492 mov ecx, [esp+0x34]
    Push(c, c.eax);  // 00166496 push eax
    Push(c, c.eax);  // 00166497 push eax
    c.eax = R32(c.esp + 0x38u);  // 00166498 mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 0016649C sub esp, 0x0C
    c.edx = c.esp;  // 0016649F mov edx, esp
    W32(c.edx, c.eax);  // 001664A1 mov [edx], eax
    c.eax = R32(c.esp + 0x4Cu);  // 001664A3 mov eax, [esp+0x4C]
    W32(c.edx + 0x4u, c.ecx);  // 001664A7 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x40u);  // 001664AA mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 001664AE push ecx
    W32(c.edx + 0x8u, c.eax);  // 001664AF mov [edx+0x08], eax
    c.edx = R32(c.esp + 0x40u);  // 001664B2 mov edx, [esp+0x40]
    Push(c, c.ecx);  // 001664B6 push ecx
    c.eax = c.esp;  // 001664B7 mov eax, esp
    W32(c.eax, c.edx);  // 001664B9 mov [eax], edx
    CallAt(c, 0x001653B0, 0x001664C0);  // 001664BB call 0x001653B0
    c.esp = c.esp + 0x40u;  // 001664C0 add esp, 0x40
    return Ret(c);  // 001664C3 ret
}

// Call1653B0_Args_1664D0 (001664D0): calls 0x1653B0 with its arguments and the undefined float, the undefined int (0x922EB4)
void Call1653B0_Args_1664D0(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 001664D0 sub esp, 0x10
    LoadSS(c, 0, R32(0x922EACu));  // 001664D3 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 001664DB mov eax, [0x00922EB4]
    Push(c, c.eax);  // 001664E0 push eax
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 001664E1 movss [esp+0x04], xmm0
    c.ecx = R32(c.esp + 0x4u);  // 001664E7 mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 001664EB push ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 001664EC movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 001664F2 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 001664F6 push edx
    c.edx = R32(c.esp + 0x38u);  // 001664F7 mov edx, [esp+0x38]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001664FB movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 00166501 mov eax, [esp+0x14]
    Push(c, c.eax);  // 00166505 push eax
    c.eax = R32(c.esp + 0x38u);  // 00166506 mov eax, [esp+0x38]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0016650A movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00166510 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00166514 push ecx
    Push(c, c.edx);  // 00166515 push edx
    c.edx = R32(c.esp + 0x34u);  // 00166516 mov edx, [esp+0x34]
    Push(c, c.eax);  // 0016651A push eax
    c.eax = R32(c.esp + 0x3Cu);  // 0016651B mov eax, [esp+0x3C]
    c.esp = c.esp - 0xCu;  // 0016651F sub esp, 0x0C
    c.ecx = c.esp;  // 00166522 mov ecx, esp
    W32(c.ecx, c.edx);  // 00166524 mov [ecx], edx
    c.edx = R32(c.esp + 0x4Cu);  // 00166526 mov edx, [esp+0x4C]
    W32(c.ecx + 0x4u, c.eax);  // 0016652A mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x40u);  // 0016652D mov eax, [esp+0x40]
    Push(c, c.eax);  // 00166531 push eax
    Push(c, c.ecx);  // 00166532 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00166533 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x44u);  // 00166536 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 0016653A mov eax, esp
    W32(c.eax, c.ecx);  // 0016653C mov [eax], ecx
    CallAt(c, 0x001653B0, 0x00166543);  // 0016653E call 0x001653B0
    c.esp = c.esp + 0x40u;  // 00166543 add esp, 0x40
    return Ret(c);  // 00166546 ret
}

// Call1653B0_Args_166550 (00166550): calls 0x1653B0 with its arguments and the undefined float, the undefined int (0x922EB4)
void Call1653B0_Args_166550(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00166550 sub esp, 0x08
    LoadSS(c, 0, R32(0x922EACu));  // 00166553 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(0x922EB4u);  // 0016655B mov eax, [0x00922EB4]
    Push(c, c.eax);  // 00166560 push eax
    c.eax = R32(c.esp + 0x30u);  // 00166561 mov eax, [esp+0x30]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00166565 movss [esp+0x04], xmm0
    c.ecx = R32(c.esp + 0x4u);  // 0016656B mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 0016656F push ecx
    c.ecx = R32(c.esp + 0x30u);  // 00166570 mov ecx, [esp+0x30]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00166574 movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 0016657A mov edx, [esp+0x0C]
    Push(c, c.edx);  // 0016657E push edx
    c.edx = R32(c.esp + 0x30u);  // 0016657F mov edx, [esp+0x30]
    Push(c, c.eax);  // 00166583 push eax
    c.eax = R32(c.esp + 0x30u);  // 00166584 mov eax, [esp+0x30]
    Push(c, c.ecx);  // 00166588 push ecx
    Push(c, c.edx);  // 00166589 push edx
    c.edx = R32(c.esp + 0x2Cu);  // 0016658A mov edx, [esp+0x2C]
    Push(c, c.eax);  // 0016658E push eax
    c.eax = R32(c.esp + 0x34u);  // 0016658F mov eax, [esp+0x34]
    c.esp = c.esp - 0xCu;  // 00166593 sub esp, 0x0C
    c.ecx = c.esp;  // 00166596 mov ecx, esp
    W32(c.ecx, c.edx);  // 00166598 mov [ecx], edx
    c.edx = R32(c.esp + 0x44u);  // 0016659A mov edx, [esp+0x44]
    W32(c.ecx + 0x4u, c.eax);  // 0016659E mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x38u);  // 001665A1 mov eax, [esp+0x38]
    Push(c, c.eax);  // 001665A5 push eax
    Push(c, c.ecx);  // 001665A6 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 001665A7 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x3Cu);  // 001665AA mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 001665AE mov eax, esp
    W32(c.eax, c.ecx);  // 001665B0 mov [eax], ecx
    CallAt(c, 0x001653B0, 0x001665B7);  // 001665B2 call 0x001653B0
    c.esp = c.esp + 0x38u;  // 001665B7 add esp, 0x38
    return Ret(c);  // 001665BA ret
}

// PanzerIV_Init4 (00167660): names the entity "panzerIV" (0x9225F0) and starts 0x1673C0 on it with the level value (0x45A7C0)
void PanzerIV_Init4(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00167660 push 0xFFFFFFFF
    Push(c, 0x36E4BEu);  // 00167662 push 0x36E4BE
    c.eax = R32(c.fs_base);  // 00167667 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016766D push eax
    W32(c.fs_base, c.esp);  // 0016766E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00167675 push ecx
    Push(c, c.esi);  // 00167676 push esi
    Push(c, 0x7F499Cu);  // 00167677 push 0x7F499C
    c.ecx = c.esp + 0x8u;  // 0016767C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00167685);  // 00167680 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 00167685 mov esi, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 00167689 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0016768D push eax
    Push(c, c.esi);  // 0016768E push esi
    W32(c.esp + 0x18u, 0x0u);  // 0016768F mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225F0u), 0x0016769D);  // 00167697 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0016769D add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 001676A0 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 001676A4 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001676B1);  // 001676AC call 0x0011D640
    Push(c, 0x922E90u);  // 001676B1 push 0x922E90
    Push(c, c.ecx);  // 001676B6 push ecx
    c.eax = c.esp;  // 001676B7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001676B9 mov [esp+0x20], esp
    Push(c, 0x1673C0u);  // 001676BD push 0x1673C0
    Push(c, 0x0u);  // 001676C2 push 0x00
    Push(c, 0x0u);  // 001676C4 push 0x00
    Push(c, 0x0u);  // 001676C6 push 0x00
    Push(c, 0x0u);  // 001676C8 push 0x00
    W32(c.eax, c.esi);  // 001676CA mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x001676D1);  // 001676CC call 0x0045A7C0
    c.ecx = R32(c.esp + 0x24u);  // 001676D1 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 001676D5 add esp, 0x1C
    W32(c.fs_base, c.ecx);  // 001676D8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001676DF pop esi
    c.esp = c.esp + 0x10u;  // 001676E0 add esp, 0x10
    return Ret(c);  // 001676E3 ret
}

// PanzerIV_Init5 (00168220): names the entity "panzerIV" (0x9225F0) and starts the functor thread 0x1679B0 (0x92216C)
void PanzerIV_Init5(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00168220 push 0xFFFFFFFF
    Push(c, 0x36E55Au);  // 00168222 push 0x36E55A
    c.eax = R32(c.fs_base);  // 00168227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016822D push eax
    W32(c.fs_base, c.esp);  // 0016822E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00168235 push ecx
    Push(c, c.esi);  // 00168236 push esi
    Push(c, 0x7F499Cu);  // 00168237 push 0x7F499C
    c.ecx = c.esp + 0x8u;  // 0016823C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00168245);  // 00168240 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 00168245 mov esi, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 00168249 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0016824D push eax
    Push(c, c.esi);  // 0016824E push esi
    W32(c.esp + 0x18u, 0x0u);  // 0016824F mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225F0u), 0x0016825D);  // 00168257 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0016825D add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00168260 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00168264 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00168271);  // 0016826C call 0x0011D640
    Push(c, 0xCu);  // 00168271 push 0x0C
    CallAt(c, R32(0x922928u), 0x00168279);  // 00168273 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00168279 add esp, 0x04
    if (c.eax != 0) {  // 0016827E jz 0x00168292
        W32(c.eax, 0x7F5BA0u);  // 00168280 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1679B0u);  // 00168286 mov dword ptr [eax+0x04], 0x1679B0
        W32(c.eax + 0x8u, c.esi);  // 0016828D mov [eax+0x08], esi
        goto loc_00168294;  // 00168290 jmp 0x00168294
    }
    c.eax = 0u;  // 00168292 xor eax, eax
loc_00168294:
    Push(c, 0x0u);  // 00168294 push 0x00
    Push(c, c.eax);  // 00168296 push eax
    Push(c, c.esi);  // 00168297 push esi
    Push(c, 0x0u);  // 00168298 push 0x00
    Push(c, 0x0u);  // 0016829A push 0x00
    Push(c, 0x0u);  // 0016829C push 0x00
    CallAt(c, R32(0x92216Cu), 0x001682A4);  // 0016829E call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 001682A4 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 001682A8 add esp, 0x18
    c.esi = Pop(c);  // 001682AB pop esi
    W32(c.fs_base, c.ecx);  // 001682AC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001682B3 add esp, 0x10
    return Ret(c);  // 001682B6 ret
}

// Level_TreeburstSetup (001682C0): sets the level's "treeburst" (key 0x8C1B319D, +0x238) and "artillery_treeburst" (key 0xF815B725, +0x604) names, runs Mission_OakAnimSetup (0x15D480) and starts 0x165960 on the level
void Level_TreeburstSetup(X86Context& c) {
    Push(c, c.ecx);  // 001682C0 push ecx
    c.ecx = R32(0x922EE0u);  // 001682C1 mov ecx, [0x00922EE0]
    Push(c, 0x7F4954u);  // 001682C7 push 0x7F4954
    c.eax = c.esp + 0x4u;  // 001682CC lea eax, [esp+0x04]
    Push(c, c.eax);  // 001682D0 push eax
    c.ecx = c.ecx + 0x238u;  // 001682D1 add ecx, 0x238
    W32(c.esp + 0x8u, 0x8C1B319Du);  // 001682D7 mov dword ptr [esp+0x08], 0x8C1B319D
    CallAt(c, 0x00461120, 0x001682E4);  // 001682DF call 0x00461120
    c.ecx = c.eax;  // 001682E4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001682EB);  // 001682E6 call 0x0011DD20
    Push(c, 0x8250A0u);  // 001682EB push 0x8250A0
    c.ecx = c.esp + 0x4u;  // 001682F0 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 001682F4 push ecx
    c.ecx = R32(0x922EE0u);  // 001682F5 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x604u;  // 001682FB add ecx, 0x604
    W32(c.esp + 0x8u, 0xF815B725u);  // 00168301 mov dword ptr [esp+0x08], 0xF815B725
    CallAt(c, 0x00461120, 0x0016830E);  // 00168309 call 0x00461120
    c.ecx = c.eax;  // 0016830E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00168315);  // 00168310 call 0x0011DD20
    CallAt(c, 0x0015D480, 0x0016831A);  // 00168315 call 0x0015D480
    c.eax = R32(0x922EE0u);  // 0016831A mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 00168321 jz 0x00168328
        c.eax = c.eax + 0x4u;  // 00168323 add eax, 0x04
        goto loc_0016832A;  // 00168326 jmp 0x0016832A
    }
    c.eax = 0u;  // 00168328 xor eax, eax
loc_0016832A:
    c.edx = R32(c.eax);  // 0016832A mov edx, [eax]
    Push(c, c.ecx);  // 0016832C push ecx
    c.ecx = c.esp;  // 0016832D mov ecx, esp
    Push(c, 0x165960u);  // 0016832F push 0x165960
    Push(c, 0x0u);  // 00168334 push 0x00
    Push(c, 0x0u);  // 00168336 push 0x00
    Push(c, 0x0u);  // 00168338 push 0x00
    Push(c, 0x0u);  // 0016833A push 0x00
    W32(c.ecx, c.edx);  // 0016833C mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00168343);  // 0016833E call 0x0011A910
    c.esp = c.esp + 0x1Cu;  // 00168343 add esp, 0x1C
    return Ret(c);  // 00168346 ret
}

// Mission_Call166620_TagGunhull (00168350): calls 0x166620 with the tag "tag_gunhull" and a string argument
void Mission_Call166620_TagGunhull(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00168350 push 0xFFFFFFFF
    Push(c, 0x36E574u);  // 00168352 push 0x36E574
    c.eax = R32(c.fs_base);  // 00168357 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016835D push eax
    W32(c.fs_base, c.esp);  // 0016835E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00168365 sub esp, 0x08
    Push(c, c.ecx);  // 00168368 push ecx
    c.ecx = c.esp;  // 00168369 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0016836B mov [esp+0x04], esp
    Push(c, 0x7F77F4u);  // 0016836F push 0x7F77F4
    W32(c.esp + 0x18u, 0x0u);  // 00168374 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x00168381);  // 0016837C call 0x0011EB50
    Push(c, c.ecx);  // 00168381 push ecx
    c.eax = c.esp + 0x24u;  // 00168382 lea eax, [esp+0x24]
    c.ecx = c.esp;  // 00168386 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00168388 mov [esp+0x0C], esp
    Push(c, c.eax);  // 0016838C push eax
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0016838D mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x00168397);  // 00168392 call 0x0011D5E0
    Push(c, c.ecx);  // 00168397 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 00168398 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 0016839C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0016839E mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 001683A2 mov [eax], ecx
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 001683A4 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x00166620, 0x001683AE);  // 001683A9 call 0x00166620
    c.esp = c.esp + 0xCu;  // 001683AE add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 001683B1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 001683B5 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001683C2);  // 001683BD call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 001683C2 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 001683C6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 001683CD add esp, 0x14
    return Ret(c);  // 001683D0 ret
}

// PanzerIV_Init7 (001683E0): names the entity "panzerIV" (0x9225F0) and starts 0x168350 on it with the level value (0x45A7C0)
void PanzerIV_Init7(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001683E0 push 0xFFFFFFFF
    Push(c, 0x36E586u);  // 001683E2 push 0x36E586
    c.eax = R32(c.fs_base);  // 001683E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001683ED push eax
    W32(c.fs_base, c.esp);  // 001683EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001683F5 push ecx
    Push(c, c.esi);  // 001683F6 push esi
    Push(c, 0x7F499Cu);  // 001683F7 push 0x7F499C
    c.ecx = c.esp + 0x8u;  // 001683FC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00168405);  // 00168400 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 00168405 mov esi, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 00168409 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0016840D push eax
    Push(c, c.esi);  // 0016840E push esi
    W32(c.esp + 0x18u, 0x0u);  // 0016840F mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225F0u), 0x0016841D);  // 00168417 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0016841D add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00168420 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00168424 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00168431);  // 0016842C call 0x0011D640
    Push(c, 0x922E90u);  // 00168431 push 0x922E90
    Push(c, c.ecx);  // 00168436 push ecx
    c.eax = c.esp;  // 00168437 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00168439 mov [esp+0x20], esp
    Push(c, 0x168350u);  // 0016843D push 0x168350
    Push(c, 0x0u);  // 00168442 push 0x00
    Push(c, 0x0u);  // 00168444 push 0x00
    Push(c, 0x0u);  // 00168446 push 0x00
    Push(c, 0x0u);  // 00168448 push 0x00
    W32(c.eax, c.esi);  // 0016844A mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x00168451);  // 0016844C call 0x0045A7C0
    c.ecx = R32(c.esp + 0x24u);  // 00168451 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 00168455 add esp, 0x1C
    W32(c.fs_base, c.ecx);  // 00168458 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0016845F pop esi
    c.esp = c.esp + 0x10u;  // 00168460 add esp, 0x10
    return Ret(c);  // 00168463 ret
}

// Mission_Call1676F0_TagGunhull (00168470): calls 0x1676F0 with the tag "tag_gunhull" and a string argument
void Mission_Call1676F0_TagGunhull(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00168470 push 0xFFFFFFFF
    Push(c, 0x36E5A0u);  // 00168472 push 0x36E5A0
    c.eax = R32(c.fs_base);  // 00168477 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016847D push eax
    W32(c.fs_base, c.esp);  // 0016847E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00168485 sub esp, 0x08
    Push(c, c.ecx);  // 00168488 push ecx
    c.ecx = c.esp;  // 00168489 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0016848B mov [esp+0x04], esp
    Push(c, 0x7F77F4u);  // 0016848F push 0x7F77F4
    W32(c.esp + 0x18u, 0x0u);  // 00168494 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x001684A1);  // 0016849C call 0x0011EB50
    Push(c, c.ecx);  // 001684A1 push ecx
    c.eax = c.esp + 0x24u;  // 001684A2 lea eax, [esp+0x24]
    c.ecx = c.esp;  // 001684A6 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 001684A8 mov [esp+0x0C], esp
    Push(c, c.eax);  // 001684AC push eax
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 001684AD mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x001684B7);  // 001684B2 call 0x0011D5E0
    Push(c, c.ecx);  // 001684B7 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 001684B8 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 001684BC mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 001684BE mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 001684C2 mov [eax], ecx
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 001684C4 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x001676F0, 0x001684CE);  // 001684C9 call 0x001676F0
    c.esp = c.esp + 0xCu;  // 001684CE add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 001684D1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 001684D5 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001684E2);  // 001684DD call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 001684E2 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 001684E6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 001684ED add esp, 0x14
    return Ret(c);  // 001684F0 ret
}

// PanzerIV_Init6 (00168500): names the entity "panzerIV" (0x9225F0) and starts 0x168470 on it with the level value (0x45A7C0)
void PanzerIV_Init6(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00168500 push 0xFFFFFFFF
    Push(c, 0x36E5B2u);  // 00168502 push 0x36E5B2
    c.eax = R32(c.fs_base);  // 00168507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016850D push eax
    W32(c.fs_base, c.esp);  // 0016850E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00168515 push ecx
    Push(c, c.esi);  // 00168516 push esi
    Push(c, 0x7F499Cu);  // 00168517 push 0x7F499C
    c.ecx = c.esp + 0x8u;  // 0016851C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00168525);  // 00168520 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 00168525 mov esi, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 00168529 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0016852D push eax
    Push(c, c.esi);  // 0016852E push esi
    W32(c.esp + 0x18u, 0x0u);  // 0016852F mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225F0u), 0x0016853D);  // 00168537 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0016853D add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00168540 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00168544 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00168551);  // 0016854C call 0x0011D640
    Push(c, 0x922E90u);  // 00168551 push 0x922E90
    Push(c, c.ecx);  // 00168556 push ecx
    c.eax = c.esp;  // 00168557 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00168559 mov [esp+0x20], esp
    Push(c, 0x168470u);  // 0016855D push 0x168470
    Push(c, 0x0u);  // 00168562 push 0x00
    Push(c, 0x0u);  // 00168564 push 0x00
    Push(c, 0x0u);  // 00168566 push 0x00
    Push(c, 0x0u);  // 00168568 push 0x00
    W32(c.eax, c.esi);  // 0016856A mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x00168571);  // 0016856C call 0x0045A7C0
    c.ecx = R32(c.esp + 0x24u);  // 00168571 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 00168575 add esp, 0x1C
    W32(c.fs_base, c.ecx);  // 00168578 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0016857F pop esi
    c.esp = c.esp + 0x10u;  // 00168580 add esp, 0x10
    return Ret(c);  // 00168583 ret
}

// Mission_OneElemArrayCall16CE40 (0016D0C0): builds a one-element script array of the argument (0x15A90) and passes it to 0x16CE40 with the other arguments, then frees it
void Mission_OneElemArrayCall16CE40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0016D0C0 push 0xFFFFFFFF
    Push(c, 0x36E869u);  // 0016D0C2 push 0x36E869
    c.eax = R32(c.fs_base);  // 0016D0C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016D0CD push eax
    W32(c.fs_base, c.esp);  // 0016D0CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0016D0D5 sub esp, 0x0C
    Push(c, c.ebx);  // 0016D0D8 push ebx
    Push(c, c.esi);  // 0016D0D9 push esi
    c.ebx = 0u;  // 0016D0DA xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0016D0DC mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 0016D0E0 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0016D0E4 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0016D0E8 mov [esp+0x10], ebx
    Push(c, 0x4u);  // 0016D0EC push 0x04
    Push(c, 0x1u);  // 0016D0EE push 0x01
    c.ecx = c.esp + 0x10u;  // 0016D0F0 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0016D0F4 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x0016D0FE);  // 0016D0F9 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0016D0FE mov eax, [esp+0x28]
    c.esi = R32(c.esp + 0x8u);  // 0016D102 mov esi, [esp+0x08]
    c.edx = R32(c.esp + 0x34u);  // 0016D106 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 0016D10A push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0016D10B mov ecx, [esp+0x3C]
    W32(c.esi, c.eax);  // 0016D10F mov [esi], eax
    c.eax = c.esp;  // 0016D111 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0016D113 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0016D117 push edx
    Push(c, c.ecx);  // 0016D118 push ecx
    W32(c.eax, c.ecx);  // 0016D119 mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 0016D11B lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 0016D11F mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0016D121 mov [esp+0x34], esp
    Push(c, c.eax);  // 0016D125 push eax
    CallAt(c, 0x0011D5E0, 0x0016D12B);  // 0016D126 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 0016D12B mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 0016D12F push ecx
    c.esp = c.esp - 0xCu;  // 0016D130 sub esp, 0x0C
    c.ecx = c.esp;  // 0016D133 mov ecx, esp
    c.edx = c.esp + 0x24u;  // 0016D135 lea edx, [esp+0x24]
    W32(c.esp + 0x54u, c.esp);  // 0016D139 mov [esp+0x54], esp
    Push(c, c.edx);  // 0016D13D push edx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0016D13E mov byte ptr [esp+0x3C], 0x02
    W32(c.ecx, c.ebx);  // 0016D143 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0016D145 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0016D148 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0016D150);  // 0016D14B call 0x0045C270
    Push(c, c.ecx);  // 0016D150 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 0016D151 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 0016D155 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0016D157 mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 0016D15B mov [eax], ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0016D15D mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0016CE40, 0x0016D167);  // 0016D162 call 0x0016CE40
    Push(c, c.esi);  // 0016D167 push esi
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0016D168 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x002F5E10, 0x0016D171);  // 0016D16C call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 0016D171 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 0016D174 lea ecx, [esp+0x30]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0016D178 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0016D185);  // 0016D180 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0016D185 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 0016D189 pop esi
    W32(c.fs_base, c.ecx);  // 0016D18A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0016D191 pop ebx
    c.esp = c.esp + 0x18u;  // 0016D192 add esp, 0x18
    return Ret(c);  // 0016D195 ret
}

// Mission_OneElemArrayCall16CF80 (0016D1A0): builds a one-element script array of the argument (0x15A90) and passes it to 0x16CF80 with the other arguments, then frees it
void Mission_OneElemArrayCall16CF80(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0016D1A0 push 0xFFFFFFFF
    Push(c, 0x36E88Bu);  // 0016D1A2 push 0x36E88B
    c.eax = R32(c.fs_base);  // 0016D1A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016D1AD push eax
    W32(c.fs_base, c.esp);  // 0016D1AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0016D1B5 sub esp, 0x0C
    Push(c, c.ebx);  // 0016D1B8 push ebx
    Push(c, c.esi);  // 0016D1B9 push esi
    c.ebx = 0u;  // 0016D1BA xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0016D1BC mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 0016D1C0 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0016D1C4 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0016D1C8 mov [esp+0x10], ebx
    Push(c, 0x4u);  // 0016D1CC push 0x04
    Push(c, 0x1u);  // 0016D1CE push 0x01
    c.ecx = c.esp + 0x10u;  // 0016D1D0 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0016D1D4 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x0016D1DE);  // 0016D1D9 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0016D1DE mov eax, [esp+0x28]
    c.esi = R32(c.esp + 0x8u);  // 0016D1E2 mov esi, [esp+0x08]
    c.edx = R32(c.esp + 0x34u);  // 0016D1E6 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 0016D1EA push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0016D1EB mov ecx, [esp+0x3C]
    W32(c.esi, c.eax);  // 0016D1EF mov [esi], eax
    c.eax = c.esp;  // 0016D1F1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0016D1F3 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0016D1F7 push ecx
    W32(c.eax, c.ecx);  // 0016D1F8 mov [eax], ecx
    c.eax = c.esp;  // 0016D1FA mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0016D1FC mov [esp+0x30], esp
    Push(c, c.ecx);  // 0016D200 push ecx
    W32(c.eax, c.edx);  // 0016D201 mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 0016D203 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 0016D207 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0016D209 mov [esp+0x34], esp
    Push(c, c.eax);  // 0016D20D push eax
    CallAt(c, 0x0011D5E0, 0x0016D213);  // 0016D20E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 0016D213 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 0016D217 push ecx
    c.esp = c.esp - 0xCu;  // 0016D218 sub esp, 0x0C
    c.ecx = c.esp;  // 0016D21B mov ecx, esp
    c.edx = c.esp + 0x24u;  // 0016D21D lea edx, [esp+0x24]
    W32(c.esp + 0x54u, c.esp);  // 0016D221 mov [esp+0x54], esp
    Push(c, c.edx);  // 0016D225 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0016D226 mov byte ptr [esp+0x3C], 0x02
    W32(c.ecx, c.ebx);  // 0016D22B mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0016D22D mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0016D230 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0016D238);  // 0016D233 call 0x0045C270
    Push(c, c.ecx);  // 0016D238 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 0016D239 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 0016D23D mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0016D23F mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 0016D243 mov [eax], ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0016D245 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0016CF80, 0x0016D24F);  // 0016D24A call 0x0016CF80
    Push(c, c.esi);  // 0016D24F push esi
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0016D250 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x002F5E10, 0x0016D259);  // 0016D254 call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 0016D259 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 0016D25C lea ecx, [esp+0x30]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0016D260 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0016D26D);  // 0016D268 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0016D26D mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 0016D271 pop esi
    W32(c.fs_base, c.ecx);  // 0016D272 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0016D279 pop ebx
    c.esp = c.esp + 0x18u;  // 0016D27A add esp, 0x18
    return Ret(c);  // 0016D27D ret
}

// Mission_Call169E50 (0016D390): forwards its arguments to 0x169E50 with the flag 0
void Mission_Call169E50(X86Context& c) {
    Push(c, c.ecx);  // 0016D390 push ecx
    c.eax = c.esp;  // 0016D391 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0016D393 mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0xCu);  // 0016D396 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0016D39A push eax
    Push(c, c.ecx);  // 0016D39B push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0016D39C mov ecx, [esp+0x10]
    c.eax = c.esp;  // 0016D3A0 mov eax, esp
    W32(c.eax, c.ecx);  // 0016D3A2 mov [eax], ecx
    CallAt(c, 0x00169E50, 0x0016D3A9);  // 0016D3A4 call 0x00169E50
    c.esp = c.esp + 0xCu;  // 0016D3A9 add esp, 0x0C
    return Ret(c);  // 0016D3AC ret
}

// Call16DAE0_Args_16F6B0 (0016F6B0): calls 0x16DAE0 with its arguments and the undefined vector, the undefined int (script values copied, 0x11D5E0)
void Call16DAE0_Args_16F6B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0016F6B0 push 0xFFFFFFFF
    Push(c, 0x36EA22u);  // 0016F6B2 push 0x36EA22
    c.eax = R32(c.fs_base);  // 0016F6B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016F6BD push eax
    W32(c.fs_base, c.esp);  // 0016F6BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0016F6C5 sub esp, 0x10
    LoadSS(c, 0, R32(0x922EB8u));  // 0016F6C8 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp - 0xCu;  // 0016F6D0 sub esp, 0x0C
    c.eax = c.esp;  // 0016F6D3 mov eax, esp
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0016F6D5 movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 0016F6DB mov ecx, [esp+0x10]
    W32(c.eax, c.ecx);  // 0016F6DF mov [eax], ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0016F6E1 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 0016F6E7 mov edx, [esp+0x14]
    W32(c.eax + 0x4u, c.edx);  // 0016F6EB mov [eax+0x04], edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0016F6EE movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 0016F6F4 mov ecx, [esp+0x18]
    W32(c.eax + 0x8u, c.ecx);  // 0016F6F8 mov [eax+0x08], ecx
    c.esp = c.esp - 0xCu;  // 0016F6FB sub esp, 0x0C
    c.edx = c.esp;  // 0016F6FE mov edx, esp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0016F700 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 0016F706 mov eax, [esp+0x1C]
    W32(c.edx, c.eax);  // 0016F70A mov [edx], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0016F70C movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 0016F712 mov ecx, [esp+0x20]
    W32(c.edx + 0x4u, c.ecx);  // 0016F716 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 0016F719 mov ecx, [0x00922EC0]
    Push(c, c.ecx);  // 0016F71F push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0016F720 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 0016F726 mov eax, [esp+0x28]
    Push(c, c.ecx);  // 0016F72A push ecx
    W32(c.edx + 0x8u, c.eax);  // 0016F72B mov [edx+0x08], eax
    c.edx = c.esp + 0x48u;  // 0016F72E lea edx, [esp+0x48]
    c.ecx = c.esp;  // 0016F732 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0016F734 mov [esp+0x20], esp
    Push(c, c.edx);  // 0016F738 push edx
    W32(c.esp + 0x3Cu, 0x0u);  // 0016F739 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D5E0, 0x0016F746);  // 0016F741 call 0x0011D5E0
    c.edx = R32(c.esp + 0x40u);  // 0016F746 mov edx, [esp+0x40]
    Push(c, c.ecx);  // 0016F74A push ecx
    c.ecx = R32(c.esp + 0x48u);  // 0016F74B mov ecx, [esp+0x48]
    c.eax = c.esp;  // 0016F74F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0016F751 mov [esp+0x24], esp
    Push(c, c.ecx);  // 0016F755 push ecx
    W32(c.eax, c.ecx);  // 0016F756 mov [eax], ecx
    c.eax = c.esp;  // 0016F758 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0016F75A mov [esp+0x4C], esp
    W32(c.eax, c.edx);  // 0016F75E mov [eax], edx
    CallAt(c, 0x0016DAE0, 0x0016F765);  // 0016F760 call 0x0016DAE0
    c.esp = c.esp + 0x28u;  // 0016F765 add esp, 0x28
    c.ecx = c.esp + 0x28u;  // 0016F768 lea ecx, [esp+0x28]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0016F76C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0016F779);  // 0016F774 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0016F779 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0016F77D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0016F784 add esp, 0x1C
    return Ret(c);  // 0016F787 ret
}

// Call16DAE0_Args_16F790 (0016F790): calls 0x16DAE0 with its arguments and the undefined vector (script values copied, 0x11D5E0)
void Call16DAE0_Args_16F790(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0016F790 push 0xFFFFFFFF
    Push(c, 0x36EA34u);  // 0016F792 push 0x36EA34
    c.eax = R32(c.fs_base);  // 0016F797 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016F79D push eax
    W32(c.fs_base, c.esp);  // 0016F79E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0016F7A5 sub esp, 0x0C
    LoadSS(c, 0, R32(0x922EB8u));  // 0016F7A8 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp - 0xCu;  // 0016F7B0 sub esp, 0x0C
    c.eax = c.esp;  // 0016F7B3 mov eax, esp
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0016F7B5 movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 0016F7BB mov ecx, [esp+0x0C]
    W32(c.eax, c.ecx);  // 0016F7BF mov [eax], ecx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0016F7C1 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 0016F7C7 mov edx, [esp+0x10]
    W32(c.eax + 0x4u, c.edx);  // 0016F7CB mov [eax+0x04], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0016F7CE movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 0016F7D4 mov ecx, [esp+0x14]
    W32(c.eax + 0x8u, c.ecx);  // 0016F7D8 mov [eax+0x08], ecx
    c.esp = c.esp - 0xCu;  // 0016F7DB sub esp, 0x0C
    c.edx = c.esp;  // 0016F7DE mov edx, esp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0016F7E0 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 0016F7E6 mov eax, [esp+0x18]
    W32(c.edx, c.eax);  // 0016F7EA mov [edx], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0016F7EC movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 0016F7F2 mov ecx, [esp+0x1C]
    W32(c.edx + 0x4u, c.ecx);  // 0016F7F6 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x40u);  // 0016F7F9 mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 0016F7FD push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0016F7FE movss [esp+0x24], xmm0
    c.eax = R32(c.esp + 0x24u);  // 0016F804 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0016F808 push ecx
    W32(c.edx + 0x8u, c.eax);  // 0016F809 mov [edx+0x08], eax
    c.edx = c.esp + 0x44u;  // 0016F80C lea edx, [esp+0x44]
    c.ecx = c.esp;  // 0016F810 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0016F812 mov [esp+0x48], esp
    Push(c, c.edx);  // 0016F816 push edx
    W32(c.esp + 0x38u, 0x0u);  // 0016F817 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D5E0, 0x0016F824);  // 0016F81F call 0x0011D5E0
    c.edx = R32(c.esp + 0x3Cu);  // 0016F824 mov edx, [esp+0x3C]
    Push(c, c.ecx);  // 0016F828 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 0016F829 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 0016F82D mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0016F82F mov [esp+0x4C], esp
    Push(c, c.ecx);  // 0016F833 push ecx
    W32(c.eax, c.ecx);  // 0016F834 mov [eax], ecx
    c.eax = c.esp;  // 0016F836 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0016F838 mov [esp+0x50], esp
    W32(c.eax, c.edx);  // 0016F83C mov [eax], edx
    CallAt(c, 0x0016DAE0, 0x0016F843);  // 0016F83E call 0x0016DAE0
    c.esp = c.esp + 0x28u;  // 0016F843 add esp, 0x28
    c.ecx = c.esp + 0x24u;  // 0016F846 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0016F84A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0016F857);  // 0016F852 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0016F857 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0016F85B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0016F862 add esp, 0x18
    return Ret(c);  // 0016F865 ret
}

// Call16DAE0_Args_16F870 (0016F870): calls 0x16DAE0 with its arguments and the undefined int (script values copied, 0x11D5E0)
void Call16DAE0_Args_16F870(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0016F870 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0016F876 push 0xFFFFFFFF
    Push(c, 0x36EA46u);  // 0016F878 push 0x36EA46
    Push(c, c.eax);  // 0016F87D push eax
    W32(c.fs_base, c.esp);  // 0016F87E mov fs:[0x00000000], esp
    c.ecx = R32(c.esp + 0x28u);  // 0016F885 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 0016F889 mov edx, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 0016F88D sub esp, 0x0C
    c.eax = c.esp;  // 0016F890 mov eax, esp
    W32(c.eax, c.ecx);  // 0016F892 mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0016F894 mov ecx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 0016F898 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0016F89B mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x28u);  // 0016F89E mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 0016F8A2 mov ecx, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 0016F8A6 sub esp, 0x0C
    c.edx = c.esp;  // 0016F8A9 mov edx, esp
    W32(c.edx, c.eax);  // 0016F8AB mov [edx], eax
    c.eax = R32(c.esp + 0x3Cu);  // 0016F8AD mov eax, [esp+0x3C]
    W32(c.edx + 0x4u, c.ecx);  // 0016F8B1 mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 0016F8B4 mov ecx, [0x00922EC0]
    Push(c, c.ecx);  // 0016F8BA push ecx
    Push(c, c.ecx);  // 0016F8BB push ecx
    W32(c.edx + 0x8u, c.eax);  // 0016F8BC mov [edx+0x08], eax
    c.edx = c.esp + 0x38u;  // 0016F8BF lea edx, [esp+0x38]
    c.ecx = c.esp;  // 0016F8C3 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0016F8C5 mov [esp+0x48], esp
    Push(c, c.edx);  // 0016F8C9 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 0016F8CA mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x0016F8D7);  // 0016F8D2 call 0x0011D5E0
    c.edx = R32(c.esp + 0x30u);  // 0016F8D7 mov edx, [esp+0x30]
    Push(c, c.ecx);  // 0016F8DB push ecx
    c.ecx = R32(c.esp + 0x38u);  // 0016F8DC mov ecx, [esp+0x38]
    c.eax = c.esp;  // 0016F8E0 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0016F8E2 mov [esp+0x4C], esp
    Push(c, c.ecx);  // 0016F8E6 push ecx
    W32(c.eax, c.ecx);  // 0016F8E7 mov [eax], ecx
    c.eax = c.esp;  // 0016F8E9 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0016F8EB mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 0016F8EF mov [eax], edx
    CallAt(c, 0x0016DAE0, 0x0016F8F6);  // 0016F8F1 call 0x0016DAE0
    c.esp = c.esp + 0x28u;  // 0016F8F6 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 0016F8F9 lea ecx, [esp+0x18]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0016F8FD mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0016F90A);  // 0016F905 call 0x0011D640
    c.ecx = R32(c.esp);  // 0016F90A mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0016F90D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0016F914 add esp, 0x0C
    return Ret(c);  // 0016F917 ret
}

// Mission_Call15C390Then16FA40 (001705A0): calls 0x15C390 and, when the entity is valid (0x922214), passes its arguments on to 0x16FA40
void Mission_Call15C390Then16FA40(X86Context& c) {
    Push(c, c.esi);  // 001705A0 push esi
    c.esi = R32(c.esp + 0x8u);  // 001705A1 mov esi, [esp+0x08]
    Push(c, c.edi);  // 001705A5 push edi
    c.edi = R32(c.esp + 0x28u);  // 001705A6 mov edi, [esp+0x28]
    Push(c, c.edi);  // 001705AA push edi
    Push(c, c.ecx);  // 001705AB push ecx
    c.eax = c.esp;  // 001705AC mov eax, esp
    W32(c.eax, c.esi);  // 001705AE mov [eax], esi
    CallAt(c, 0x0015C390, 0x001705B5);  // 001705B0 call 0x0015C390
    Push(c, c.esi);  // 001705B5 push esi
    CallAt(c, R32(0x922214u), 0x001705BC);  // 001705B6 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 001705BC add esp, 0x0C
    if (c.eax != 0) {  // 001705C1 jz 0x001705EF
        c.eax = R32(c.esp + 0x24u);  // 001705C3 mov eax, [esp+0x24]
        c.ecx = R32(c.esp + 0x20u);  // 001705C7 mov ecx, [esp+0x20]
        c.edx = R32(c.esp + 0x1Cu);  // 001705CB mov edx, [esp+0x1C]
        Push(c, c.edi);  // 001705CF push edi
        Push(c, c.eax);  // 001705D0 push eax
        c.eax = R32(c.esp + 0x20u);  // 001705D1 mov eax, [esp+0x20]
        Push(c, c.ecx);  // 001705D5 push ecx
        c.ecx = R32(c.esp + 0x20u);  // 001705D6 mov ecx, [esp+0x20]
        Push(c, c.edx);  // 001705DA push edx
        c.edx = R32(c.esp + 0x20u);  // 001705DB mov edx, [esp+0x20]
        Push(c, c.eax);  // 001705DF push eax
        Push(c, c.ecx);  // 001705E0 push ecx
        Push(c, c.edx);  // 001705E1 push edx
        Push(c, c.ecx);  // 001705E2 push ecx
        c.eax = c.esp;  // 001705E3 mov eax, esp
        W32(c.eax, c.esi);  // 001705E5 mov [eax], esi
        CallAt(c, 0x0016FA40, 0x001705EC);  // 001705E7 call 0x0016FA40
        c.esp = c.esp + 0x20u;  // 001705EC add esp, 0x20
    }
    c.edi = Pop(c);  // 001705EF pop edi
    c.esi = Pop(c);  // 001705F0 pop esi
    return Ret(c);  // 001705F1 ret
}

// Call16FA40_Args_170600 (00170600): calls 0x16FA40 with its arguments and the undefined float
void Call16FA40_Args_170600(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00170600 sub esp, 0x18
    LoadSS(c, 0, R32(0x922EACu));  // 00170603 movss xmm0, dword ptr [0x00922EAC]
    c.eax = R32(c.esp + 0x20u);  // 0017060B mov eax, [esp+0x20]
    Push(c, c.eax);  // 0017060F push eax
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00170610 movss [esp+0x04], xmm0
    c.ecx = R32(c.esp + 0x4u);  // 00170616 mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 0017061A push ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0017061B movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 00170621 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 00170625 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00170626 movss [esp+0x14], xmm0
    c.eax = R32(c.esp + 0x14u);  // 0017062C mov eax, [esp+0x14]
    Push(c, c.eax);  // 00170630 push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00170631 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00170637 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0017063B push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0017063C movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 00170642 mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00170646 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 0017064C mov eax, [esp+0x28]
    Push(c, c.edx);  // 00170650 push edx
    Push(c, c.eax);  // 00170651 push eax
    Push(c, c.ecx);  // 00170652 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00170653 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 00170657 mov eax, esp
    W32(c.eax, c.ecx);  // 00170659 mov [eax], ecx
    CallAt(c, 0x0016FA40, 0x00170660);  // 0017065B call 0x0016FA40
    c.esp = c.esp + 0x38u;  // 00170660 add esp, 0x38
    return Ret(c);  // 00170663 ret
}

// Call16FC30_Args_170670 (00170670): calls 0x16FC30 with its arguments
void Call16FC30_Args_170670(X86Context& c) {
    c.edx = R32(c.esp + 0x18u);  // 00170670 mov edx, [esp+0x18]
    Push(c, c.ecx);  // 00170674 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00170675 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00170679 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 0017067B mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x24u);  // 0017067E mov eax, [esp+0x24]
    Push(c, c.eax);  // 00170682 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 00170683 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 00170687 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00170688 mov ecx, [esp+0x1C]
    Push(c, c.edx);  // 0017068C push edx
    c.edx = R32(c.esp + 0x1Cu);  // 0017068D mov edx, [esp+0x1C]
    Push(c, c.eax);  // 00170691 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 00170692 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 00170696 push ecx
    Push(c, c.edx);  // 00170697 push edx
    Push(c, c.eax);  // 00170698 push eax
    Push(c, c.ecx);  // 00170699 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0017069A mov ecx, [esp+0x28]
    c.eax = c.esp;  // 0017069E mov eax, esp
    W32(c.eax, c.ecx);  // 001706A0 mov [eax], ecx
    CallAt(c, 0x0016FC30, 0x001706A7);  // 001706A2 call 0x0016FC30
    c.esp = c.esp + 0x24u;  // 001706A7 add esp, 0x24
    return Ret(c);  // 001706AA ret
}

// Mission_Call15C390Then16FA40_Undef (00171450): calls 0x15C390 and, when the entity is valid (0x922214), passes its arguments and the undefined float on to 0x16FA40
void Mission_Call15C390Then16FA40_Undef(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00171450 sub esp, 0x18
    LoadSS(c, 0, R32(0x922EACu));  // 00171453 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.esi);  // 0017145B push esi
    c.esi = R32(c.esp + 0x20u);  // 0017145C mov esi, [esp+0x20]
    Push(c, c.edi);  // 00171460 push edi
    c.edi = R32(c.esp + 0x28u);  // 00171461 mov edi, [esp+0x28]
    Push(c, c.edi);  // 00171465 push edi
    Push(c, c.ecx);  // 00171466 push ecx
    c.eax = c.esp;  // 00171467 mov eax, esp
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00171469 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0017146F movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00171475 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0017147B movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00171481 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00171487 movss [esp+0x24], xmm0
    W32(c.eax, c.esi);  // 0017148D mov [eax], esi
    CallAt(c, 0x0015C390, 0x00171494);  // 0017148F call 0x0015C390
    Push(c, c.esi);  // 00171494 push esi
    CallAt(c, R32(0x922214u), 0x0017149B);  // 00171495 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0017149B add esp, 0x0C
    if (c.eax != 0) {  // 001714A0 jz 0x001714CE
        c.eax = R32(c.esp + 0x8u);  // 001714A2 mov eax, [esp+0x08]
        c.ecx = R32(c.esp + 0xCu);  // 001714A6 mov ecx, [esp+0x0C]
        c.edx = R32(c.esp + 0x10u);  // 001714AA mov edx, [esp+0x10]
        Push(c, c.edi);  // 001714AE push edi
        Push(c, c.eax);  // 001714AF push eax
        c.eax = R32(c.esp + 0x1Cu);  // 001714B0 mov eax, [esp+0x1C]
        Push(c, c.ecx);  // 001714B4 push ecx
        c.ecx = R32(c.esp + 0x24u);  // 001714B5 mov ecx, [esp+0x24]
        Push(c, c.edx);  // 001714B9 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 001714BA mov edx, [esp+0x2C]
        Push(c, c.eax);  // 001714BE push eax
        Push(c, c.ecx);  // 001714BF push ecx
        Push(c, c.edx);  // 001714C0 push edx
        Push(c, c.ecx);  // 001714C1 push ecx
        c.eax = c.esp;  // 001714C2 mov eax, esp
        W32(c.eax, c.esi);  // 001714C4 mov [eax], esi
        CallAt(c, 0x0016FA40, 0x001714CB);  // 001714C6 call 0x0016FA40
        c.esp = c.esp + 0x20u;  // 001714CB add esp, 0x20
    }
    c.edi = Pop(c);  // 001714CE pop edi
    c.esi = Pop(c);  // 001714CF pop esi
    c.esp = c.esp + 0x18u;  // 001714D0 add esp, 0x18
    return Ret(c);  // 001714D3 ret
}

// Ent_PlaceAndRun171450 (001714E0): sets the entity's origin (0x922B24), runs Ent_SetModelAndAdjustOrigin (0x128360) and then 0x171450
void Ent_PlaceAndRun171450(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 001714E0 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x10u);  // 001714E4 mov edx, [esp+0x10]
    Push(c, c.esi);  // 001714E8 push esi
    c.esi = R32(c.esp + 0x8u);  // 001714E9 mov esi, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 001714ED sub esp, 0x0C
    c.eax = c.esp;  // 001714F0 mov eax, esp
    W32(c.eax, c.ecx);  // 001714F2 mov [eax], ecx
    c.ecx = R32(c.esp + 0x24u);  // 001714F4 mov ecx, [esp+0x24]
    W32(c.eax + 0x4u, c.edx);  // 001714F8 mov [eax+0x04], edx
    Push(c, c.esi);  // 001714FB push esi
    W32(c.eax + 0x8u, c.ecx);  // 001714FC mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x00171505);  // 001714FF call [0x00922B24]
    c.esp = c.esp + 0xCu;  // 00171505 add esp, 0x0C
    c.eax = c.esp;  // 00171508 mov eax, esp
    W32(c.eax, c.esi);  // 0017150A mov [eax], esi
    CallAt(c, 0x00128360, 0x00171511);  // 0017150C call 0x00128360
    c.edx = R32(c.esp + 0x10u);  // 00171511 mov edx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00171515 add esp, 0x04
    Push(c, c.edx);  // 00171518 push edx
    Push(c, c.ecx);  // 00171519 push ecx
    c.eax = c.esp;  // 0017151A mov eax, esp
    W32(c.eax, c.esi);  // 0017151C mov [eax], esi
    CallAt(c, 0x00171450, 0x00171523);  // 0017151E call 0x00171450
    c.esp = c.esp + 0x8u;  // 00171523 add esp, 0x08
    c.esi = Pop(c);  // 00171526 pop esi
    return Ret(c);  // 00171527 ret
}

// Call16FC30_Args_171920 (00171920): calls 0x16FC30 with its arguments and the undefined float
void Call16FC30_Args_171920(X86Context& c) {
    Push(c, c.ecx);  // 00171920 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00171921 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(c.esp + 0x1Cu);  // 00171929 mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 0017192D push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0017192E mov ecx, [esp+0x24]
    c.eax = c.esp;  // 00171932 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00171934 mov byte ptr [eax], 0x01
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00171937 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0017193D mov eax, [esp+0x04]
    Push(c, c.eax);  // 00171941 push eax
    c.eax = R32(c.esp + 0x20u);  // 00171942 mov eax, [esp+0x20]
    Push(c, c.ecx);  // 00171946 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00171947 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0017194B push edx
    c.edx = R32(c.esp + 0x20u);  // 0017194C mov edx, [esp+0x20]
    Push(c, c.eax);  // 00171950 push eax
    c.eax = R32(c.esp + 0x20u);  // 00171951 mov eax, [esp+0x20]
    Push(c, c.ecx);  // 00171955 push ecx
    Push(c, c.edx);  // 00171956 push edx
    Push(c, c.eax);  // 00171957 push eax
    Push(c, c.ecx);  // 00171958 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00171959 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 0017195D mov eax, esp
    W32(c.eax, c.ecx);  // 0017195F mov [eax], ecx
    CallAt(c, 0x0016FC30, 0x00171966);  // 00171961 call 0x0016FC30
    c.esp = c.esp + 0x28u;  // 00171966 add esp, 0x28
    return Ret(c);  // 00171969 ret
}

// Call1706B0_Args_172440 (00172440): calls 0x1706B0 with its arguments and the value 0x922EA4, the undefined handle (script values copied, 0x11D5E0)
void Call1706B0_Args_172440(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00172440 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00172446 push 0xFFFFFFFF
    Push(c, 0x36EB77u);  // 00172448 push 0x36EB77
    Push(c, c.eax);  // 0017244D push eax
    W32(c.fs_base, c.esp);  // 0017244E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x1Cu);  // 00172455 mov eax, [esp+0x1C]
    c.ecx = R32(0x922EBCu);  // 00172459 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0017245F push eax
    c.eax = R32(0x922EA4u);  // 00172460 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 00172465 push eax
    Push(c, c.eax);  // 00172466 push eax
    Push(c, c.eax);  // 00172467 push eax
    Push(c, c.eax);  // 00172468 push eax
    Push(c, c.ecx);  // 00172469 push ecx
    Push(c, c.ecx);  // 0017246A push ecx
    c.edx = c.esp + 0x34u;  // 0017246B lea edx, [esp+0x34]
    c.ecx = c.esp;  // 0017246F mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00172471 mov [esp+0x38], esp
    Push(c, c.edx);  // 00172475 push edx
    W32(c.esp + 0x28u, 0x0u);  // 00172476 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D5E0, 0x00172483);  // 0017247E call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 00172483 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 00172487 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00172488 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 0017248C mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0017248E mov [esp+0x3C], esp
    Push(c, c.ecx);  // 00172492 push ecx
    W32(c.eax, c.ecx);  // 00172493 mov [eax], ecx
    c.eax = c.esp;  // 00172495 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00172497 mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 0017249B mov [eax], edx
    CallAt(c, 0x001706B0, 0x001724A2);  // 0017249D call 0x001706B0
    c.esp = c.esp + 0x24u;  // 001724A2 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 001724A5 lea ecx, [esp+0x18]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 001724A9 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001724B6);  // 001724B1 call 0x0011D640
    c.ecx = R32(c.esp);  // 001724B6 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 001724B9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 001724C0 add esp, 0x0C
    return Ret(c);  // 001724C3 ret
}

// Call1706B0_Args_172560 (00172560): calls 0x1706B0 with its arguments and the value 0x922EA4 (script values copied, 0x11D5E0)
void Call1706B0_Args_172560(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00172560 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00172566 push 0xFFFFFFFF
    Push(c, 0x36EB9Bu);  // 00172568 push 0x36EB9B
    Push(c, c.eax);  // 0017256D push eax
    W32(c.fs_base, c.esp);  // 0017256E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x20u);  // 00172575 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x1Cu);  // 00172579 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 0017257D push eax
    c.eax = R32(0x922EA4u);  // 0017257E mov eax, [0x00922EA4]
    Push(c, c.eax);  // 00172583 push eax
    Push(c, c.eax);  // 00172584 push eax
    Push(c, c.eax);  // 00172585 push eax
    Push(c, c.eax);  // 00172586 push eax
    Push(c, c.ecx);  // 00172587 push ecx
    Push(c, c.ecx);  // 00172588 push ecx
    c.edx = c.esp + 0x34u;  // 00172589 lea edx, [esp+0x34]
    c.ecx = c.esp;  // 0017258D mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0017258F mov [esp+0x3C], esp
    Push(c, c.edx);  // 00172593 push edx
    W32(c.esp + 0x28u, 0x0u);  // 00172594 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D5E0, 0x001725A1);  // 0017259C call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 001725A1 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 001725A5 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 001725A6 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 001725AA mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001725AC mov [esp+0x40], esp
    Push(c, c.ecx);  // 001725B0 push ecx
    W32(c.eax, c.ecx);  // 001725B1 mov [eax], ecx
    c.eax = c.esp;  // 001725B3 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001725B5 mov [esp+0x44], esp
    W32(c.eax, c.edx);  // 001725B9 mov [eax], edx
    CallAt(c, 0x001706B0, 0x001725C0);  // 001725BB call 0x001706B0
    c.esp = c.esp + 0x24u;  // 001725C0 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 001725C3 lea ecx, [esp+0x18]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 001725C7 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001725D4);  // 001725CF call 0x0011D640
    c.ecx = R32(c.esp);  // 001725D4 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 001725D7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 001725DE add esp, 0x0C
    return Ret(c);  // 001725E1 ret
}

// Call1706B0_Args_172680 (00172680): calls 0x1706B0 with its arguments and the value 0x922EA4 (script values copied, 0x11D5E0)
void Call1706B0_Args_172680(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00172680 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00172686 push 0xFFFFFFFF
    Push(c, 0x36EBBFu);  // 00172688 push 0x36EBBF
    Push(c, c.eax);  // 0017268D push eax
    W32(c.fs_base, c.esp);  // 0017268E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x28u);  // 00172695 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x24u);  // 00172699 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x20u);  // 0017269D mov edx, [esp+0x20]
    Push(c, c.eax);  // 001726A1 push eax
    c.eax = R32(0x922EA4u);  // 001726A2 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 001726A7 push eax
    Push(c, c.eax);  // 001726A8 push eax
    c.eax = R32(c.esp + 0x28u);  // 001726A9 mov eax, [esp+0x28]
    Push(c, c.ecx);  // 001726AD push ecx
    Push(c, c.edx);  // 001726AE push edx
    Push(c, c.eax);  // 001726AF push eax
    Push(c, c.ecx);  // 001726B0 push ecx
    c.edx = c.esp + 0x34u;  // 001726B1 lea edx, [esp+0x34]
    c.ecx = c.esp;  // 001726B5 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 001726B7 mov [esp+0x44], esp
    Push(c, c.edx);  // 001726BB push edx
    W32(c.esp + 0x28u, 0x0u);  // 001726BC mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D5E0, 0x001726C9);  // 001726C4 call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 001726C9 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 001726CD push ecx
    c.ecx = R32(c.esp + 0x34u);  // 001726CE mov ecx, [esp+0x34]
    c.eax = c.esp;  // 001726D2 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 001726D4 mov [esp+0x48], esp
    Push(c, c.ecx);  // 001726D8 push ecx
    W32(c.eax, c.ecx);  // 001726D9 mov [eax], ecx
    c.eax = c.esp;  // 001726DB mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001726DD mov [esp+0x4C], esp
    W32(c.eax, c.edx);  // 001726E1 mov [eax], edx
    CallAt(c, 0x001706B0, 0x001726E8);  // 001726E3 call 0x001706B0
    c.esp = c.esp + 0x24u;  // 001726E8 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 001726EB lea ecx, [esp+0x18]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 001726EF mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001726FC);  // 001726F7 call 0x0011D640
    c.ecx = R32(c.esp);  // 001726FC mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 001726FF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00172706 add esp, 0x0C
    return Ret(c);  // 00172709 ret
}

// Call174810_Args_1751B0 (001751B0): calls 0x174810 with its arguments and the undefined float (script values copied, 0x11D5E0)
void Call174810_Args_1751B0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 001751B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001751B6 push 0xFFFFFFFF
    Push(c, 0x36EF66u);  // 001751B8 push 0x36EF66
    Push(c, c.eax);  // 001751BD push eax
    W32(c.fs_base, c.esp);  // 001751BE mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x24u);  // 001751C5 mov eax, [esp+0x24]
    LoadSS(c, 0, R32(0x922EACu));  // 001751C9 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.eax);  // 001751D1 push eax
    c.eax = R32(c.esp + 0x24u);  // 001751D2 mov eax, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001751D6 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 001751DC mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 001751E0 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 001751E1 mov ecx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001751E5 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 001751EB mov edx, [esp+0x2C]
    Push(c, c.edx);  // 001751EF push edx
    Push(c, c.eax);  // 001751F0 push eax
    Push(c, c.ecx);  // 001751F1 push ecx
    Push(c, c.ecx);  // 001751F2 push ecx
    c.edx = c.esp + 0x30u;  // 001751F3 lea edx, [esp+0x30]
    c.ecx = c.esp;  // 001751F7 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001751F9 mov [esp+0x3C], esp
    Push(c, c.edx);  // 001751FD push edx
    W32(c.esp + 0x24u, 0x1u);  // 001751FE mov dword ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D5E0, 0x0017520B);  // 00175206 call 0x0011D5E0
    Push(c, c.ecx);  // 0017520B push ecx
    c.eax = c.esp + 0x30u;  // 0017520C lea eax, [esp+0x30]
    c.ecx = c.esp;  // 00175210 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00175212 mov [esp+0x3C], esp
    Push(c, c.eax);  // 00175216 push eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 00175217 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D5E0, 0x00175221);  // 0017521C call 0x0011D5E0
    Push(c, c.ecx);  // 00175221 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 00175222 mov ecx, [esp+0x30]
    c.eax = c.esp;  // 00175226 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00175228 mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 0017522C mov [eax], ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0017522E mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00174810, 0x00175238);  // 00175233 call 0x00174810
    c.esp = c.esp + 0x20u;  // 00175238 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 0017523B lea ecx, [esp+0x14]
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 0017523F mov byte ptr [esp+0x08], 0x00
    CallAt(c, 0x0011D640, 0x00175249);  // 00175244 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00175249 lea ecx, [esp+0x18]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0017524D mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0017525A);  // 00175255 call 0x0011D640
    c.ecx = R32(c.esp);  // 0017525A mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0017525D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00175264 add esp, 0x0C
    return Ret(c);  // 00175267 ret
}

// Call174D40_Args_175320 (00175320): calls 0x174D40 with its arguments and the undefined float, the undefined int (0x922EB4), the undefined int
void Call174D40_Args_175320(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00175320 sub esp, 0x08
    LoadSS(c, 0, R32(0x922EACu));  // 00175323 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(0x922EB4u);  // 0017532B mov edx, [0x00922EB4]
    W32(c.esp, c.xmm[0].u[0]);  // 00175331 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00175336 mov eax, [esp]
    Push(c, c.eax);  // 00175339 push eax
    c.eax = R32(0x922EC0u);  // 0017533A mov eax, [0x00922EC0]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0017533F movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 00175345 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00175349 push ecx
    Push(c, c.eax);  // 0017534A push eax
    Push(c, c.eax);  // 0017534B push eax
    Push(c, c.eax);  // 0017534C push eax
    Push(c, c.edx);  // 0017534D push edx
    c.edx = R32(c.esp + 0x24u);  // 0017534E mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00175352 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00175353 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 00175357 mov eax, esp
    W32(c.eax, c.ecx);  // 00175359 mov [eax], ecx
    Push(c, c.ecx);  // 0017535B push ecx
    c.eax = c.esp;  // 0017535C mov eax, esp
    W32(c.eax, c.edx);  // 0017535E mov [eax], edx
    CallAt(c, 0x00174D40, 0x00175365);  // 00175360 call 0x00174D40
    c.esp = c.esp + 0x28u;  // 00175365 add esp, 0x28
    return Ret(c);  // 00175368 ret
}

// Call174D40_Args_175370 (00175370): calls 0x174D40 with its arguments and the undefined float, the undefined int
void Call174D40_Args_175370(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00175370 sub esp, 0x08
    LoadSS(c, 0, R32(0x922EACu));  // 00175373 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(c.esp + 0x14u);  // 0017537B mov edx, [esp+0x14]
    W32(c.esp, c.xmm[0].u[0]);  // 0017537F movss [esp], xmm0
    c.eax = R32(c.esp);  // 00175384 mov eax, [esp]
    Push(c, c.eax);  // 00175387 push eax
    c.eax = R32(0x922EC0u);  // 00175388 mov eax, [0x00922EC0]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0017538D movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 00175393 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00175397 push ecx
    Push(c, c.eax);  // 00175398 push eax
    Push(c, c.eax);  // 00175399 push eax
    Push(c, c.eax);  // 0017539A push eax
    Push(c, c.edx);  // 0017539B push edx
    c.edx = R32(c.esp + 0x24u);  // 0017539C mov edx, [esp+0x24]
    Push(c, c.ecx);  // 001753A0 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 001753A1 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 001753A5 mov eax, esp
    W32(c.eax, c.ecx);  // 001753A7 mov [eax], ecx
    Push(c, c.ecx);  // 001753A9 push ecx
    c.eax = c.esp;  // 001753AA mov eax, esp
    W32(c.eax, c.edx);  // 001753AC mov [eax], edx
    CallAt(c, 0x00174D40, 0x001753B3);  // 001753AE call 0x00174D40
    c.esp = c.esp + 0x28u;  // 001753B3 add esp, 0x28
    return Ret(c);  // 001753B6 ret
}

// Call174D40_Args_1753C0 (001753C0): calls 0x174D40 with its arguments and the undefined float, the undefined int
void Call174D40_Args_1753C0(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 001753C0 sub esp, 0x08
    LoadSS(c, 0, R32(0x922EACu));  // 001753C3 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(c.esp + 0x18u);  // 001753CB mov edx, [esp+0x18]
    W32(c.esp, c.xmm[0].u[0]);  // 001753CF movss [esp], xmm0
    c.eax = R32(c.esp);  // 001753D4 mov eax, [esp]
    Push(c, c.eax);  // 001753D7 push eax
    c.eax = R32(0x922EC0u);  // 001753D8 mov eax, [0x00922EC0]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 001753DD movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 001753E3 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 001753E7 push ecx
    Push(c, c.eax);  // 001753E8 push eax
    Push(c, c.eax);  // 001753E9 push eax
    c.eax = R32(c.esp + 0x24u);  // 001753EA mov eax, [esp+0x24]
    Push(c, c.edx);  // 001753EE push edx
    c.edx = R32(c.esp + 0x20u);  // 001753EF mov edx, [esp+0x20]
    Push(c, c.eax);  // 001753F3 push eax
    Push(c, c.ecx);  // 001753F4 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 001753F5 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 001753F9 mov eax, esp
    W32(c.eax, c.ecx);  // 001753FB mov [eax], ecx
    Push(c, c.ecx);  // 001753FD push ecx
    c.eax = c.esp;  // 001753FE mov eax, esp
    W32(c.eax, c.edx);  // 00175400 mov [eax], edx
    CallAt(c, 0x00174D40, 0x00175407);  // 00175402 call 0x00174D40
    c.esp = c.esp + 0x28u;  // 00175407 add esp, 0x28
    return Ret(c);  // 0017540A ret
}

// Call174D40_Args_175410 (00175410): calls 0x174D40 with its arguments and the undefined float, the undefined int
void Call174D40_Args_175410(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00175410 sub esp, 0x08
    LoadSS(c, 0, R32(0x922EACu));  // 00175413 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(0x922EC0u);  // 0017541B mov edx, [0x00922EC0]
    W32(c.esp, c.xmm[0].u[0]);  // 00175421 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00175426 mov eax, [esp]
    Push(c, c.eax);  // 00175429 push eax
    c.eax = R32(c.esp + 0x20u);  // 0017542A mov eax, [esp+0x20]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0017542E movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 00175434 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00175438 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00175439 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0017543D push edx
    c.edx = R32(c.esp + 0x20u);  // 0017543E mov edx, [esp+0x20]
    Push(c, c.eax);  // 00175442 push eax
    Push(c, c.ecx);  // 00175443 push ecx
    Push(c, c.edx);  // 00175444 push edx
    c.edx = R32(c.esp + 0x24u);  // 00175445 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00175449 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0017544A mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 0017544E mov eax, esp
    W32(c.eax, c.ecx);  // 00175450 mov [eax], ecx
    Push(c, c.ecx);  // 00175452 push ecx
    c.eax = c.esp;  // 00175453 mov eax, esp
    W32(c.eax, c.edx);  // 00175455 mov [eax], edx
    CallAt(c, 0x00174D40, 0x0017545C);  // 00175457 call 0x00174D40
    c.esp = c.esp + 0x28u;  // 0017545C add esp, 0x28
    return Ret(c);  // 0017545F ret
}

// Call174D40_Args_175460 (00175460): calls 0x174D40 with its arguments and the undefined float
void Call174D40_Args_175460(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00175460 sub esp, 0x08
    LoadSS(c, 0, R32(0x922EACu));  // 00175463 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(c.esp + 0x20u);  // 0017546B mov edx, [esp+0x20]
    W32(c.esp, c.xmm[0].u[0]);  // 0017546F movss [esp], xmm0
    c.eax = R32(c.esp);  // 00175474 mov eax, [esp]
    Push(c, c.eax);  // 00175477 push eax
    c.eax = R32(c.esp + 0x20u);  // 00175478 mov eax, [esp+0x20]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0017547C movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 00175482 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00175486 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00175487 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0017548B push edx
    c.edx = R32(c.esp + 0x20u);  // 0017548C mov edx, [esp+0x20]
    Push(c, c.eax);  // 00175490 push eax
    Push(c, c.ecx);  // 00175491 push ecx
    Push(c, c.edx);  // 00175492 push edx
    c.edx = R32(c.esp + 0x24u);  // 00175493 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00175497 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00175498 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 0017549C mov eax, esp
    W32(c.eax, c.ecx);  // 0017549E mov [eax], ecx
    Push(c, c.ecx);  // 001754A0 push ecx
    c.eax = c.esp;  // 001754A1 mov eax, esp
    W32(c.eax, c.edx);  // 001754A3 mov [eax], edx
    CallAt(c, 0x00174D40, 0x001754AA);  // 001754A5 call 0x00174D40
    c.esp = c.esp + 0x28u;  // 001754AA add esp, 0x28
    return Ret(c);  // 001754AD ret
}

// Call178080_Args_178E70 (00178E70): calls 0x178080 with its arguments and the level value 0x922E84, the level value 0x922E88 (script values copied, 0x11D5E0)
void Call178080_Args_178E70(X86Context& c) {
    Push(c, c.ecx);  // 00178E70 push ecx
    Push(c, c.ecx);  // 00178E71 push ecx
    c.eax = c.esp;  // 00178E72 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 00178E74 mov [esp+0x04], esp
    Push(c, c.ecx);  // 00178E78 push ecx
    W8(c.eax, uint8_t(0x0u));  // 00178E79 mov byte ptr [eax], 0x00
    c.ecx = R32(0x922E84u);  // 00178E7C mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00178E82 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00178E84 mov [esp+0x08], esp
    Push(c, c.ecx);  // 00178E88 push ecx
    W32(c.eax, c.ecx);  // 00178E89 mov [eax], ecx
    c.edx = R32(0x922E84u);  // 00178E8B mov edx, [0x00922E84]
    c.eax = c.esp;  // 00178E91 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00178E93 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00178E97 mov [eax], edx
    c.eax = R32(0x922E88u);  // 00178E99 mov eax, [0x00922E88]
    Push(c, c.eax);  // 00178E9E push eax
    Push(c, c.ecx);  // 00178E9F push ecx
    c.ecx = c.esp;  // 00178EA0 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00178EA2 mov [esp+0x14], esp
    Push(c, 0x922E90u);  // 00178EA6 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00178EB0);  // 00178EAB call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 00178EB0 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x20u);  // 00178EB4 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 00178EB8 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 00178EBC push ecx
    Push(c, c.edx);  // 00178EBD push edx
    Push(c, c.eax);  // 00178EBE push eax
    CallAt(c, 0x00178080, 0x00178EC4);  // 00178EBF call 0x00178080
    c.esp = c.esp + 0x24u;  // 00178EC4 add esp, 0x24
    return Ret(c);  // 00178EC7 ret
}

// Call178080_Args_178ED0 (00178ED0): calls 0x178080 with its arguments and the level value 0x922E84, the level value 0x922E88 (script values copied, 0x11D5E0)
void Call178080_Args_178ED0(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00178ED0 mov eax, [esp+0x10]
    Push(c, c.eax);  // 00178ED4 push eax
    Push(c, c.ecx);  // 00178ED5 push ecx
    c.ecx = R32(0x922E84u);  // 00178ED6 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00178EDC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00178EDE mov [esp+0x18], esp
    Push(c, c.ecx);  // 00178EE2 push ecx
    W32(c.eax, c.ecx);  // 00178EE3 mov [eax], ecx
    c.edx = R32(0x922E84u);  // 00178EE5 mov edx, [0x00922E84]
    c.eax = c.esp;  // 00178EEB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00178EED mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00178EF1 mov [eax], edx
    c.eax = R32(0x922E88u);  // 00178EF3 mov eax, [0x00922E88]
    Push(c, c.eax);  // 00178EF8 push eax
    Push(c, c.ecx);  // 00178EF9 push ecx
    c.ecx = c.esp;  // 00178EFA mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00178EFC mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 00178F00 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00178F0A);  // 00178F05 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x20u);  // 00178F0A mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x1Cu);  // 00178F0E mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x18u);  // 00178F12 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 00178F16 push ecx
    Push(c, c.edx);  // 00178F17 push edx
    Push(c, c.eax);  // 00178F18 push eax
    CallAt(c, 0x00178080, 0x00178F1E);  // 00178F19 call 0x00178080
    c.esp = c.esp + 0x20u;  // 00178F1E add esp, 0x20
    return Ret(c);  // 00178F21 ret
}

// Call178080_Args_178F30 (00178F30): calls 0x178080 with its arguments and the level value 0x922E84, the level value 0x922E88 (script values copied, 0x11D5E0)
void Call178080_Args_178F30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00178F30 push 0xFFFFFFFF
    Push(c, 0x36F214u);  // 00178F32 push 0x36F214
    c.eax = R32(c.fs_base);  // 00178F37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00178F3D push eax
    W32(c.fs_base, c.esp);  // 00178F3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00178F45 push ecx
    Push(c, c.ecx);  // 00178F46 push ecx
    c.eax = c.esp;  // 00178F47 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 00178F49 mov [esp+0x04], esp
    Push(c, c.ecx);  // 00178F4D push ecx
    W8(c.eax, uint8_t(0x0u));  // 00178F4E mov byte ptr [eax], 0x00
    c.ecx = R32(0x922E84u);  // 00178F51 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00178F57 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00178F59 mov [esp+0x08], esp
    Push(c, c.ecx);  // 00178F5D push ecx
    W32(c.eax, c.ecx);  // 00178F5E mov [eax], ecx
    c.edx = R32(0x922E84u);  // 00178F60 mov edx, [0x00922E84]
    c.eax = c.esp;  // 00178F66 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00178F68 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00178F6C mov [eax], edx
    c.eax = R32(0x922E88u);  // 00178F6E mov eax, [0x00922E88]
    Push(c, c.eax);  // 00178F73 push eax
    Push(c, c.ecx);  // 00178F74 push ecx
    c.edx = c.esp + 0x34u;  // 00178F75 lea edx, [esp+0x34]
    c.ecx = c.esp;  // 00178F79 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00178F7B mov [esp+0x14], esp
    Push(c, c.edx);  // 00178F7F push edx
    W32(c.esp + 0x24u, 0x0u);  // 00178F80 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x00178F8D);  // 00178F88 call 0x0011D5E0
    c.eax = R32(c.esp + 0x30u);  // 00178F8D mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x2Cu);  // 00178F91 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 00178F95 mov edx, [esp+0x28]
    Push(c, c.eax);  // 00178F99 push eax
    Push(c, c.ecx);  // 00178F9A push ecx
    Push(c, c.edx);  // 00178F9B push edx
    CallAt(c, 0x00178080, 0x00178FA1);  // 00178F9C call 0x00178080
    c.esp = c.esp + 0x20u;  // 00178FA1 add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 00178FA4 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00178FA8 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00178FB5);  // 00178FB0 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00178FB5 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00178FB9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00178FC0 add esp, 0x10
    return Ret(c);  // 00178FC3 ret
}

// Call178080_Args_178FD0 (00178FD0): calls 0x178080 with its arguments and the level value 0x922E84 (script values copied, 0x11D5E0)
void Call178080_Args_178FD0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00178FD0 push 0xFFFFFFFF
    Push(c, 0x36F226u);  // 00178FD2 push 0x36F226
    c.eax = R32(c.fs_base);  // 00178FD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00178FDD push eax
    W32(c.fs_base, c.esp);  // 00178FDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00178FE5 push ecx
    Push(c, c.ecx);  // 00178FE6 push ecx
    c.eax = c.esp;  // 00178FE7 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 00178FE9 mov [esp+0x04], esp
    Push(c, c.ecx);  // 00178FED push ecx
    W8(c.eax, uint8_t(0x0u));  // 00178FEE mov byte ptr [eax], 0x00
    c.ecx = R32(0x922E84u);  // 00178FF1 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00178FF7 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00178FF9 mov [esp+0x08], esp
    Push(c, c.ecx);  // 00178FFD push ecx
    W32(c.eax, c.ecx);  // 00178FFE mov [eax], ecx
    c.edx = R32(0x922E84u);  // 00179000 mov edx, [0x00922E84]
    c.eax = c.esp;  // 00179006 mov eax, esp
    W32(c.eax, c.edx);  // 00179008 mov [eax], edx
    c.eax = R32(c.esp + 0x30u);  // 0017900A mov eax, [esp+0x30]
    W32(c.esp + 0xCu, c.esp);  // 0017900E mov [esp+0x0C], esp
    Push(c, c.eax);  // 00179012 push eax
    Push(c, c.ecx);  // 00179013 push ecx
    c.edx = c.esp + 0x34u;  // 00179014 lea edx, [esp+0x34]
    c.ecx = c.esp;  // 00179018 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0017901A mov [esp+0x38], esp
    Push(c, c.edx);  // 0017901E push edx
    W32(c.esp + 0x24u, 0x0u);  // 0017901F mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x0017902C);  // 00179027 call 0x0011D5E0
    c.eax = R32(c.esp + 0x30u);  // 0017902C mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x2Cu);  // 00179030 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 00179034 mov edx, [esp+0x28]
    Push(c, c.eax);  // 00179038 push eax
    Push(c, c.ecx);  // 00179039 push ecx
    Push(c, c.edx);  // 0017903A push edx
    CallAt(c, 0x00178080, 0x00179040);  // 0017903B call 0x00178080
    c.esp = c.esp + 0x20u;  // 00179040 add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 00179043 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00179047 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00179054);  // 0017904F call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00179054 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00179058 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017905F add esp, 0x10
    return Ret(c);  // 00179062 ret
}

// Call178080_Args_179070 (00179070): calls 0x178080 with its arguments and the level value 0x922E84 (script values copied, 0x11D5E0)
void Call178080_Args_179070(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00179070 push 0xFFFFFFFF
    Push(c, 0x36F238u);  // 00179072 push 0x36F238
    c.eax = R32(c.fs_base);  // 00179077 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017907D push eax
    W32(c.fs_base, c.esp);  // 0017907E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00179085 push ecx
    c.edx = R32(c.esp + 0x28u);  // 00179086 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0017908A push ecx
    c.eax = c.esp;  // 0017908B mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0017908D mov [esp+0x04], esp
    Push(c, c.ecx);  // 00179091 push ecx
    W8(c.eax, uint8_t(0x0u));  // 00179092 mov byte ptr [eax], 0x00
    c.ecx = R32(0x922E84u);  // 00179095 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 0017909B mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0017909D mov [esp+0x08], esp
    Push(c, c.ecx);  // 001790A1 push ecx
    W32(c.eax, c.ecx);  // 001790A2 mov [eax], ecx
    c.eax = c.esp;  // 001790A4 mov eax, esp
    W32(c.eax, c.edx);  // 001790A6 mov [eax], edx
    c.eax = R32(c.esp + 0x30u);  // 001790A8 mov eax, [esp+0x30]
    W32(c.esp + 0xCu, c.esp);  // 001790AC mov [esp+0x0C], esp
    Push(c, c.eax);  // 001790B0 push eax
    Push(c, c.ecx);  // 001790B1 push ecx
    c.edx = c.esp + 0x34u;  // 001790B2 lea edx, [esp+0x34]
    c.ecx = c.esp;  // 001790B6 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001790B8 mov [esp+0x3C], esp
    Push(c, c.edx);  // 001790BC push edx
    W32(c.esp + 0x24u, 0x0u);  // 001790BD mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x001790CA);  // 001790C5 call 0x0011D5E0
    c.eax = R32(c.esp + 0x30u);  // 001790CA mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x2Cu);  // 001790CE mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 001790D2 mov edx, [esp+0x28]
    Push(c, c.eax);  // 001790D6 push eax
    Push(c, c.ecx);  // 001790D7 push ecx
    Push(c, c.edx);  // 001790D8 push edx
    CallAt(c, 0x00178080, 0x001790DE);  // 001790D9 call 0x00178080
    c.esp = c.esp + 0x20u;  // 001790DE add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 001790E1 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 001790E5 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001790F2);  // 001790ED call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 001790F2 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 001790F6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001790FD add esp, 0x10
    return Ret(c);  // 00179100 ret
}

// Call178080_Args_179110 (00179110): calls 0x178080 with its arguments (script values copied, 0x11D5E0)
void Call178080_Args_179110(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00179110 push 0xFFFFFFFF
    Push(c, 0x36F24Au);  // 00179112 push 0x36F24A
    c.eax = R32(c.fs_base);  // 00179117 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017911D push eax
    W32(c.fs_base, c.esp);  // 0017911E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00179125 push ecx
    c.edx = R32(c.esp + 0x28u);  // 00179126 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0017912A push ecx
    c.eax = c.esp;  // 0017912B mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0017912D mov [esp+0x04], esp
    Push(c, c.ecx);  // 00179131 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00179132 mov ecx, [esp+0x34]
    W8(c.eax, uint8_t(0x0u));  // 00179136 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 00179139 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0017913B mov [esp+0x08], esp
    Push(c, c.ecx);  // 0017913F push ecx
    W32(c.eax, c.ecx);  // 00179140 mov [eax], ecx
    c.eax = c.esp;  // 00179142 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00179144 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 00179148 mov [eax], edx
    c.eax = R32(c.esp + 0x30u);  // 0017914A mov eax, [esp+0x30]
    Push(c, c.eax);  // 0017914E push eax
    Push(c, c.ecx);  // 0017914F push ecx
    c.edx = c.esp + 0x34u;  // 00179150 lea edx, [esp+0x34]
    c.ecx = c.esp;  // 00179154 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00179156 mov [esp+0x40], esp
    Push(c, c.edx);  // 0017915A push edx
    W32(c.esp + 0x24u, 0x0u);  // 0017915B mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x00179168);  // 00179163 call 0x0011D5E0
    c.eax = R32(c.esp + 0x30u);  // 00179168 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x2Cu);  // 0017916C mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 00179170 mov edx, [esp+0x28]
    Push(c, c.eax);  // 00179174 push eax
    Push(c, c.ecx);  // 00179175 push ecx
    Push(c, c.edx);  // 00179176 push edx
    CallAt(c, 0x00178080, 0x0017917C);  // 00179177 call 0x00178080
    c.esp = c.esp + 0x20u;  // 0017917C add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 0017917F lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00179183 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00179190);  // 0017918B call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00179190 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00179194 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017919B add esp, 0x10
    return Ret(c);  // 0017919E ret
}

// Call178280_Args_1791A0 (001791A0): calls 0x178280 with its arguments (script values copied, 0x11D5E0)
void Call178280_Args_1791A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001791A0 push 0xFFFFFFFF
    Push(c, 0x36F25Cu);  // 001791A2 push 0x36F25C
    c.eax = R32(c.fs_base);  // 001791A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001791AD push eax
    W32(c.fs_base, c.esp);  // 001791AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001791B5 push ecx
    Push(c, c.ecx);  // 001791B6 push ecx
    c.eax = c.esp;  // 001791B7 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 001791B9 mov [esp+0x04], esp
    Push(c, c.ecx);  // 001791BD push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 001791BE mov ecx, [esp+0x2C]
    W8(c.eax, uint8_t(0x0u));  // 001791C2 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 001791C5 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 001791C7 mov [esp+0x08], esp
    W32(c.eax, 0x0u);  // 001791CB mov dword ptr [eax], 0x00
    c.eax = R32(c.esp + 0x30u);  // 001791D1 mov eax, [esp+0x30]
    Push(c, c.eax);  // 001791D5 push eax
    Push(c, c.ecx);  // 001791D6 push ecx
    Push(c, c.ecx);  // 001791D7 push ecx
    c.edx = c.esp + 0x34u;  // 001791D8 lea edx, [esp+0x34]
    c.ecx = c.esp;  // 001791DC mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001791DE mov [esp+0x3C], esp
    Push(c, c.edx);  // 001791E2 push edx
    W32(c.esp + 0x24u, 0x0u);  // 001791E3 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x001791F0);  // 001791EB call 0x0011D5E0
    c.eax = R32(c.esp + 0x30u);  // 001791F0 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x2Cu);  // 001791F4 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 001791F8 mov edx, [esp+0x28]
    Push(c, c.eax);  // 001791FC push eax
    Push(c, c.ecx);  // 001791FD push ecx
    Push(c, c.edx);  // 001791FE push edx
    CallAt(c, 0x00178280, 0x00179204);  // 001791FF call 0x00178280
    c.esp = c.esp + 0x20u;  // 00179204 add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 00179207 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0017920B mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00179218);  // 00179213 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00179218 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0017921C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00179223 add esp, 0x10
    return Ret(c);  // 00179226 ret
}

// Call178280_Args_179230 (00179230): calls 0x178280 with its arguments (script values copied, 0x11D5E0)
void Call178280_Args_179230(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00179230 push 0xFFFFFFFF
    Push(c, 0x36F26Eu);  // 00179232 push 0x36F26E
    c.eax = R32(c.fs_base);  // 00179237 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017923D push eax
    W32(c.fs_base, c.esp);  // 0017923E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00179245 push ecx
    c.edx = R32(c.esp + 0x28u);  // 00179246 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0017924A push ecx
    c.eax = c.esp;  // 0017924B mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0017924D mov [esp+0x04], esp
    Push(c, c.ecx);  // 00179251 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00179252 mov ecx, [esp+0x34]
    W8(c.eax, uint8_t(0x0u));  // 00179256 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 00179259 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0017925B mov [esp+0x08], esp
    Push(c, c.edx);  // 0017925F push edx
    W32(c.eax, c.ecx);  // 00179260 mov [eax], ecx
    c.eax = R32(c.esp + 0x30u);  // 00179262 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00179266 push eax
    Push(c, c.ecx);  // 00179267 push ecx
    c.edx = c.esp + 0x34u;  // 00179268 lea edx, [esp+0x34]
    c.ecx = c.esp;  // 0017926C mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0017926E mov [esp+0x40], esp
    Push(c, c.edx);  // 00179272 push edx
    W32(c.esp + 0x24u, 0x0u);  // 00179273 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x00179280);  // 0017927B call 0x0011D5E0
    c.eax = R32(c.esp + 0x30u);  // 00179280 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x2Cu);  // 00179284 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 00179288 mov edx, [esp+0x28]
    Push(c, c.eax);  // 0017928C push eax
    Push(c, c.ecx);  // 0017928D push ecx
    Push(c, c.edx);  // 0017928E push edx
    CallAt(c, 0x00178280, 0x00179294);  // 0017928F call 0x00178280
    c.esp = c.esp + 0x20u;  // 00179294 add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 00179297 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0017929B mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001792A8);  // 001792A3 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 001792A8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 001792AC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001792B3 add esp, 0x10
    return Ret(c);  // 001792B6 ret
}

// Call1784C0_Args_1792C0 (001792C0): calls 0x1784C0 with its arguments
void Call1784C0_Args_1792C0(X86Context& c) {
    Push(c, c.ecx);  // 001792C0 push ecx
    Push(c, c.ecx);  // 001792C1 push ecx
    c.eax = c.esp;  // 001792C2 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 001792C4 mov [esp+0x04], esp
    Push(c, c.ecx);  // 001792C8 push ecx
    W8(c.eax, uint8_t(0x0u));  // 001792C9 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 001792CC mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 001792CE mov [esp+0x08], esp
    W32(c.eax, 0x0u);  // 001792D2 mov dword ptr [eax], 0x00
    c.eax = 0u;  // 001792D8 xor eax, eax
    Push(c, c.eax);  // 001792DA push eax
    Push(c, c.ecx);  // 001792DB push ecx
    c.ecx = c.esp;  // 001792DC mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 001792DE mov [esp+0x10], esp
    Push(c, c.eax);  // 001792E2 push eax
    CallAt(c, 0x0011D5D0, 0x001792E8);  // 001792E3 call 0x0011D5D0
    c.eax = R32(c.esp + 0x20u);  // 001792E8 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x1Cu);  // 001792EC mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x18u);  // 001792F0 mov edx, [esp+0x18]
    Push(c, c.eax);  // 001792F4 push eax
    Push(c, c.ecx);  // 001792F5 push ecx
    Push(c, c.ecx);  // 001792F6 push ecx
    c.eax = c.esp;  // 001792F7 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001792F9 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 001792FD mov [eax], edx
    CallAt(c, 0x001784C0, 0x00179304);  // 001792FF call 0x001784C0
    c.esp = c.esp + 0x20u;  // 00179304 add esp, 0x20
    return Ret(c);  // 00179307 ret
}

// Call1784C0_Args_179310 (00179310): calls 0x1784C0 with its arguments
void Call1784C0_Args_179310(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00179310 mov eax, [esp+0x10]
    Push(c, c.eax);  // 00179314 push eax
    Push(c, c.ecx);  // 00179315 push ecx
    c.eax = c.esp;  // 00179316 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00179318 mov [esp+0x18], esp
    W32(c.eax, 0x0u);  // 0017931C mov dword ptr [eax], 0x00
    c.eax = 0u;  // 00179322 xor eax, eax
    Push(c, c.eax);  // 00179324 push eax
    Push(c, c.ecx);  // 00179325 push ecx
    c.ecx = c.esp;  // 00179326 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00179328 mov [esp+0x20], esp
    Push(c, c.eax);  // 0017932C push eax
    CallAt(c, 0x0011D5D0, 0x00179332);  // 0017932D call 0x0011D5D0
    c.ecx = R32(c.esp + 0x1Cu);  // 00179332 mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x18u);  // 00179336 mov edx, [esp+0x18]
    Push(c, c.ecx);  // 0017933A push ecx
    Push(c, c.edx);  // 0017933B push edx
    Push(c, c.ecx);  // 0017933C push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0017933D mov ecx, [esp+0x20]
    c.edx = R32(c.ecx);  // 00179341 mov edx, [ecx]
    c.eax = c.esp;  // 00179343 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00179345 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 00179349 mov [eax], edx
    CallAt(c, 0x001784C0, 0x00179350);  // 0017934B call 0x001784C0
    c.esp = c.esp + 0x1Cu;  // 00179350 add esp, 0x1C
    return Ret(c);  // 00179353 ret
}

// Call1784C0_Args_179360 (00179360): calls 0x1784C0 with its arguments (script values copied, 0x11D5E0)
void Call1784C0_Args_179360(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00179360 push 0xFFFFFFFF
    Push(c, 0x36F280u);  // 00179362 push 0x36F280
    c.eax = R32(c.fs_base);  // 00179367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017936D push eax
    W32(c.fs_base, c.esp);  // 0017936E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00179375 push ecx
    Push(c, c.ecx);  // 00179376 push ecx
    c.eax = c.esp;  // 00179377 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 00179379 mov [esp+0x04], esp
    Push(c, c.ecx);  // 0017937D push ecx
    W8(c.eax, uint8_t(0x0u));  // 0017937E mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 00179381 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00179383 mov [esp+0x08], esp
    W32(c.eax, 0x0u);  // 00179387 mov dword ptr [eax], 0x00
    c.eax = 0u;  // 0017938D xor eax, eax
    Push(c, c.eax);  // 0017938F push eax
    Push(c, c.ecx);  // 00179390 push ecx
    c.eax = c.esp + 0x30u;  // 00179391 lea eax, [esp+0x30]
    c.ecx = c.esp;  // 00179395 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00179397 mov [esp+0x10], esp
    Push(c, c.eax);  // 0017939B push eax
    W32(c.esp + 0x20u, 0x0u);  // 0017939C mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x001793A9);  // 001793A4 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x2Cu);  // 001793A9 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 001793AD mov edx, [esp+0x28]
    Push(c, c.ecx);  // 001793B1 push ecx
    Push(c, c.edx);  // 001793B2 push edx
    Push(c, c.ecx);  // 001793B3 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 001793B4 mov ecx, [esp+0x30]
    c.eax = c.esp;  // 001793B8 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001793BA mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 001793BE mov [eax], ecx
    CallAt(c, 0x001784C0, 0x001793C5);  // 001793C0 call 0x001784C0
    c.esp = c.esp + 0x1Cu;  // 001793C5 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 001793C8 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 001793CC mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001793D9);  // 001793D4 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 001793D9 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 001793DD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001793E4 add esp, 0x10
    return Ret(c);  // 001793E7 ret
}

// Call1784C0_Args_1793F0 (001793F0): calls 0x1784C0 with its arguments (script values copied, 0x11D5E0)
void Call1784C0_Args_1793F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001793F0 push 0xFFFFFFFF
    Push(c, 0x36F292u);  // 001793F2 push 0x36F292
    c.eax = R32(c.fs_base);  // 001793F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001793FD push eax
    W32(c.fs_base, c.esp);  // 001793FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00179405 push ecx
    Push(c, c.ecx);  // 00179406 push ecx
    c.eax = c.esp;  // 00179407 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 00179409 mov [esp+0x04], esp
    Push(c, c.ecx);  // 0017940D push ecx
    W8(c.eax, uint8_t(0x0u));  // 0017940E mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 00179411 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00179413 mov [esp+0x08], esp
    W32(c.eax, 0x0u);  // 00179417 mov dword ptr [eax], 0x00
    c.eax = R32(c.esp + 0x2Cu);  // 0017941D mov eax, [esp+0x2C]
    Push(c, c.eax);  // 00179421 push eax
    Push(c, c.ecx);  // 00179422 push ecx
    c.edx = c.esp + 0x30u;  // 00179423 lea edx, [esp+0x30]
    c.ecx = c.esp;  // 00179427 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00179429 mov [esp+0x34], esp
    Push(c, c.edx);  // 0017942D push edx
    W32(c.esp + 0x20u, 0x0u);  // 0017942E mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x0017943B);  // 00179436 call 0x0011D5E0
    c.eax = R32(c.esp + 0x2Cu);  // 0017943B mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x28u);  // 0017943F mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 00179443 mov edx, [esp+0x24]
    Push(c, c.eax);  // 00179447 push eax
    Push(c, c.ecx);  // 00179448 push ecx
    Push(c, c.ecx);  // 00179449 push ecx
    c.eax = c.esp;  // 0017944A mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0017944C mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 00179450 mov [eax], edx
    CallAt(c, 0x001784C0, 0x00179457);  // 00179452 call 0x001784C0
    c.esp = c.esp + 0x1Cu;  // 00179457 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 0017945A lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0017945E mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0017946B);  // 00179466 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0017946B mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0017946F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00179476 add esp, 0x10
    return Ret(c);  // 00179479 ret
}

// Call1784C0_Args_179480 (00179480): calls 0x1784C0 with its arguments (script values copied, 0x11D5E0)
void Call1784C0_Args_179480(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00179480 push 0xFFFFFFFF
    Push(c, 0x36F2A4u);  // 00179482 push 0x36F2A4
    c.eax = R32(c.fs_base);  // 00179487 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017948D push eax
    W32(c.fs_base, c.esp);  // 0017948E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00179495 push ecx
    c.edx = R32(c.esp + 0x24u);  // 00179496 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 0017949A push ecx
    c.eax = c.esp;  // 0017949B mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0017949D mov [esp+0x04], esp
    Push(c, c.ecx);  // 001794A1 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 001794A2 mov ecx, [esp+0x30]
    W8(c.eax, uint8_t(0x0u));  // 001794A6 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 001794A9 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 001794AB mov [esp+0x08], esp
    Push(c, c.edx);  // 001794AF push edx
    Push(c, c.ecx);  // 001794B0 push ecx
    W32(c.eax, c.ecx);  // 001794B1 mov [eax], ecx
    c.eax = c.esp + 0x30u;  // 001794B3 lea eax, [esp+0x30]
    c.ecx = c.esp;  // 001794B7 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 001794B9 mov [esp+0x38], esp
    Push(c, c.eax);  // 001794BD push eax
    W32(c.esp + 0x20u, 0x0u);  // 001794BE mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x001794CB);  // 001794C6 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x2Cu);  // 001794CB mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 001794CF mov edx, [esp+0x28]
    Push(c, c.ecx);  // 001794D3 push ecx
    Push(c, c.edx);  // 001794D4 push edx
    Push(c, c.ecx);  // 001794D5 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 001794D6 mov ecx, [esp+0x30]
    c.eax = c.esp;  // 001794DA mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001794DC mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 001794E0 mov [eax], ecx
    CallAt(c, 0x001784C0, 0x001794E7);  // 001794E2 call 0x001784C0
    c.esp = c.esp + 0x1Cu;  // 001794E7 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 001794EA lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 001794EE mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001794FB);  // 001794F6 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 001794FB mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 001794FF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00179506 add esp, 0x10
    return Ret(c);  // 00179509 ret
}

// Call178710_Args_179510 (00179510): calls 0x178710 with its arguments (script values copied, 0x11D5E0)
void Call178710_Args_179510(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00179510 push 0xFFFFFFFF
    Push(c, 0x36F2B6u);  // 00179512 push 0x36F2B6
    c.eax = R32(c.fs_base);  // 00179517 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017951D push eax
    W32(c.fs_base, c.esp);  // 0017951E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00179525 push ecx
    Push(c, c.ecx);  // 00179526 push ecx
    c.eax = c.esp;  // 00179527 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 00179529 mov [esp+0x04], esp
    Push(c, c.ecx);  // 0017952D push ecx
    W8(c.eax, uint8_t(0x0u));  // 0017952E mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 00179531 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00179533 mov [esp+0x08], esp
    Push(c, c.ecx);  // 00179537 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 00179538 mov ecx, [esp+0x30]
    W32(c.eax, 0x0u);  // 0017953C mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00179542 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00179544 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 00179548 push ecx
    W32(c.eax, c.ecx);  // 00179549 mov [eax], ecx
    c.edx = c.esp + 0x30u;  // 0017954B lea edx, [esp+0x30]
    c.ecx = c.esp;  // 0017954F mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00179551 mov [esp+0x34], esp
    Push(c, c.edx);  // 00179555 push edx
    W32(c.esp + 0x20u, 0x0u);  // 00179556 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x00179563);  // 0017955E call 0x0011D5E0
    c.eax = R32(c.esp + 0x2Cu);  // 00179563 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x28u);  // 00179567 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 0017956B mov edx, [esp+0x24]
    Push(c, c.eax);  // 0017956F push eax
    Push(c, c.ecx);  // 00179570 push ecx
    Push(c, c.ecx);  // 00179571 push ecx
    c.eax = c.esp;  // 00179572 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00179574 mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 00179578 mov [eax], edx
    CallAt(c, 0x00178710, 0x0017957F);  // 0017957A call 0x00178710
    c.esp = c.esp + 0x1Cu;  // 0017957F add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 00179582 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00179586 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00179593);  // 0017958E call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00179593 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00179597 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017959E add esp, 0x10
    return Ret(c);  // 001795A1 ret
}

// Call178710_Args_1795B0 (001795B0): calls 0x178710 with its arguments (script values copied, 0x11D5E0)
void Call178710_Args_1795B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001795B0 push 0xFFFFFFFF
    Push(c, 0x36F2C8u);  // 001795B2 push 0x36F2C8
    c.eax = R32(c.fs_base);  // 001795B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001795BD push eax
    W32(c.fs_base, c.esp);  // 001795BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001795C5 push ecx
    c.edx = R32(c.esp + 0x24u);  // 001795C6 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 001795CA push ecx
    c.eax = c.esp;  // 001795CB mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 001795CD mov [esp+0x04], esp
    Push(c, c.ecx);  // 001795D1 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 001795D2 mov ecx, [esp+0x30]
    W8(c.eax, uint8_t(0x0u));  // 001795D6 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 001795D9 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 001795DB mov [esp+0x08], esp
    Push(c, c.ecx);  // 001795DF push ecx
    W32(c.eax, c.ecx);  // 001795E0 mov [eax], ecx
    c.eax = c.esp;  // 001795E2 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001795E4 mov [esp+0x34], esp
    Push(c, c.ecx);  // 001795E8 push ecx
    W32(c.eax, c.edx);  // 001795E9 mov [eax], edx
    c.eax = c.esp + 0x30u;  // 001795EB lea eax, [esp+0x30]
    c.ecx = c.esp;  // 001795EF mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 001795F1 mov [esp+0x38], esp
    Push(c, c.eax);  // 001795F5 push eax
    W32(c.esp + 0x20u, 0x0u);  // 001795F6 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x00179603);  // 001795FE call 0x0011D5E0
    c.ecx = R32(c.esp + 0x2Cu);  // 00179603 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 00179607 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0017960B push ecx
    Push(c, c.edx);  // 0017960C push edx
    Push(c, c.ecx);  // 0017960D push ecx
    c.ecx = R32(c.esp + 0x30u);  // 0017960E mov ecx, [esp+0x30]
    c.eax = c.esp;  // 00179612 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00179614 mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 00179618 mov [eax], ecx
    CallAt(c, 0x00178710, 0x0017961F);  // 0017961A call 0x00178710
    c.esp = c.esp + 0x1Cu;  // 0017961F add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 00179622 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00179626 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00179633);  // 0017962E call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00179633 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00179637 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017963E add esp, 0x10
    return Ret(c);  // 00179641 ret
}

// ScrFunctor_Construct (0017A3C0): builds a script functor (vtable 0x824440): the function, two words, a script value and a vector
void ScrFunctor_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017A3C0 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017A3C2 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017A3C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017A3CD push eax
    W32(c.fs_base, c.esp);  // 0017A3CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017A3D5 push ecx
    Push(c, c.esi);  // 0017A3D6 push esi
    c.esi = c.ecx;  // 0017A3D7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017A3D9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0017A3DD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017A3E1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0017A3E5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0017A3E8 mov eax, [esp+0x20]
    W32(c.esi, 0x824440u);  // 0017A3EC mov dword ptr [esi], 0x824440
    c.edx = R32(c.ecx);  // 0017A3F2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0017A3F4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0017A3F7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0017A3F9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0017A3FD mov [esi+0x0C], ecx
    Push(c, c.edx);  // 0017A400 push edx
    c.ecx = c.esi + 0x10u;  // 0017A401 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 0017A404 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0017A411);  // 0017A40C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 0017A411 mov ecx, [esp+0x28]
    c.edx = R32(c.ecx);  // 0017A415 mov edx, [ecx]
    c.eax = c.esi + 0x14u;  // 0017A417 lea eax, [esi+0x14]
    W32(c.eax, c.edx);  // 0017A41A mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 0017A41C mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0017A41F mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 0017A422 mov ecx, [ecx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 0017A425 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0017A428 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0017A42C mov eax, esi
    c.esi = Pop(c);  // 0017A42E pop esi
    W32(c.fs_base, c.ecx);  // 0017A42F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017A436 add esp, 0x10
    return Ret(c, 0x14);  // 0017A439 ret 0x14
}

// ScrFunctor_Run (0017A440): calls the functor's function (+4) with its words (+8, +0xC), its script value (+0x10) and its vector (+0x14)
void ScrFunctor_Run(X86Context& c) {
    Push(c, c.ecx);  // 0017A440 push ecx
    Push(c, c.esi);  // 0017A441 push esi
    c.esi = c.ecx;  // 0017A442 mov esi, ecx
    c.esp = c.esp - 0xCu;  // 0017A444 sub esp, 0x0C
    c.eax = c.esi + 0x14u;  // 0017A447 lea eax, [esi+0x14]
    c.edx = R32(c.eax);  // 0017A44A mov edx, [eax]
    c.ecx = c.esp;  // 0017A44C mov ecx, esp
    W32(c.ecx, c.edx);  // 0017A44E mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0017A450 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0017A453 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0017A456 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0017A459 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0017A45A mov [ecx+0x08], eax
    c.edx = c.esi + 0x10u;  // 0017A45D lea edx, [esi+0x10]
    c.ecx = c.esp;  // 0017A460 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0017A462 mov [esp+0x14], esp
    Push(c, c.edx);  // 0017A466 push edx
    CallAt(c, 0x0011D5E0, 0x0017A46C);  // 0017A467 call 0x0011D5E0
    Push(c, c.ecx);  // 0017A46C push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0017A46D mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0017A470 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0017A472 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0017A476 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0017A478 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0017A47B push ecx
    c.eax = c.esp;  // 0017A47C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0017A47E mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0017A482 mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x0017A487);  // 0017A484 call [esi+0x04]
    c.esp = c.esp + 0x18u;  // 0017A487 add esp, 0x18
    c.esi = Pop(c);  // 0017A48A pop esi
    c.ecx = Pop(c);  // 0017A48B pop ecx
    return Ret(c);  // 0017A48C ret
}

}  // namespace decomp

DECOMP_FUNC(00160010) { decomp::Mission_Call15C390_Level(ctx); }
DECOMP_FUNC(00160030) { decomp::Mission_LevelCheck438C482F_Day(ctx); }
DECOMP_FUNC(001600A0) { decomp::Mission_LevelCheck438C482F_Day2(ctx); }
DECOMP_FUNC(00163980) { decomp::Mission_LevelCheck438C482F_Day3(ctx); }
DECOMP_FUNC(00164E20) { decomp::Fx_CreateScriptOrigin15F380(ctx); }
DECOMP_FUNC(00164F20) { decomp::Call15F380_Args_164F20(ctx); }
DECOMP_FUNC(00164FB0) { decomp::Call15F380_Args_164FB0(ctx); }
DECOMP_FUNC(00165030) { decomp::Call15F380_Args_165030(ctx); }
DECOMP_FUNC(001650A0) { decomp::Call15F380_EntOrigin(ctx); }
DECOMP_FUNC(00165120) { decomp::Fx_CreateScriptOrigin15F720(ctx); }
DECOMP_FUNC(00165210) { decomp::Call15F720_Args_165210(ctx); }
DECOMP_FUNC(00165290) { decomp::Call15F720_Args_165290(ctx); }
DECOMP_FUNC(001652F0) { decomp::Call15F720_Args_1652F0(ctx); }
DECOMP_FUNC(00165350) { decomp::Call15F720_Args_165350(ctx); }
DECOMP_FUNC(001660B0) { decomp::Level_StartThread164750(ctx); }
DECOMP_FUNC(001660E0) { decomp::Call164E20_Args_1660E0(ctx); }
DECOMP_FUNC(00166170) { decomp::Call164E20_Args_166170(ctx); }
DECOMP_FUNC(001661D0) { decomp::Call165120_Args_1661D0(ctx); }
DECOMP_FUNC(00166260) { decomp::Call165120_Args_166260(ctx); }
DECOMP_FUNC(001662D0) { decomp::Call165120_Args_1662D0(ctx); }
DECOMP_FUNC(00166350) { decomp::Call165120_Args_166350(ctx); }
DECOMP_FUNC(001663E0) { decomp::Call165120_Args_1663E0(ctx); }
DECOMP_FUNC(00166450) { decomp::Call1653B0_Args_166450(ctx); }
DECOMP_FUNC(001664D0) { decomp::Call1653B0_Args_1664D0(ctx); }
DECOMP_FUNC(00166550) { decomp::Call1653B0_Args_166550(ctx); }
DECOMP_FUNC(00167660) { decomp::PanzerIV_Init4(ctx); }
DECOMP_FUNC(00168220) { decomp::PanzerIV_Init5(ctx); }
DECOMP_FUNC(001682C0) { decomp::Level_TreeburstSetup(ctx); }
DECOMP_FUNC(00168350) { decomp::Mission_Call166620_TagGunhull(ctx); }
DECOMP_FUNC(001683E0) { decomp::PanzerIV_Init7(ctx); }
DECOMP_FUNC(00168470) { decomp::Mission_Call1676F0_TagGunhull(ctx); }
DECOMP_FUNC(00168500) { decomp::PanzerIV_Init6(ctx); }
DECOMP_FUNC(0016D0C0) { decomp::Mission_OneElemArrayCall16CE40(ctx); }
DECOMP_FUNC(0016D1A0) { decomp::Mission_OneElemArrayCall16CF80(ctx); }
DECOMP_FUNC(0016D390) { decomp::Mission_Call169E50(ctx); }
DECOMP_FUNC(0016F6B0) { decomp::Call16DAE0_Args_16F6B0(ctx); }
DECOMP_FUNC(0016F790) { decomp::Call16DAE0_Args_16F790(ctx); }
DECOMP_FUNC(0016F870) { decomp::Call16DAE0_Args_16F870(ctx); }
DECOMP_FUNC(001705A0) { decomp::Mission_Call15C390Then16FA40(ctx); }
DECOMP_FUNC(00170600) { decomp::Call16FA40_Args_170600(ctx); }
DECOMP_FUNC(00170670) { decomp::Call16FC30_Args_170670(ctx); }
DECOMP_FUNC(00171450) { decomp::Mission_Call15C390Then16FA40_Undef(ctx); }
DECOMP_FUNC(001714E0) { decomp::Ent_PlaceAndRun171450(ctx); }
DECOMP_FUNC(00171920) { decomp::Call16FC30_Args_171920(ctx); }
DECOMP_FUNC(00172440) { decomp::Call1706B0_Args_172440(ctx); }
DECOMP_FUNC(00172560) { decomp::Call1706B0_Args_172560(ctx); }
DECOMP_FUNC(00172680) { decomp::Call1706B0_Args_172680(ctx); }
DECOMP_FUNC(001751B0) { decomp::Call174810_Args_1751B0(ctx); }
DECOMP_FUNC(00175320) { decomp::Call174D40_Args_175320(ctx); }
DECOMP_FUNC(00175370) { decomp::Call174D40_Args_175370(ctx); }
DECOMP_FUNC(001753C0) { decomp::Call174D40_Args_1753C0(ctx); }
DECOMP_FUNC(00175410) { decomp::Call174D40_Args_175410(ctx); }
DECOMP_FUNC(00175460) { decomp::Call174D40_Args_175460(ctx); }
DECOMP_FUNC(00178E70) { decomp::Call178080_Args_178E70(ctx); }
DECOMP_FUNC(00178ED0) { decomp::Call178080_Args_178ED0(ctx); }
DECOMP_FUNC(00178F30) { decomp::Call178080_Args_178F30(ctx); }
DECOMP_FUNC(00178FD0) { decomp::Call178080_Args_178FD0(ctx); }
DECOMP_FUNC(00179070) { decomp::Call178080_Args_179070(ctx); }
DECOMP_FUNC(00179110) { decomp::Call178080_Args_179110(ctx); }
DECOMP_FUNC(001791A0) { decomp::Call178280_Args_1791A0(ctx); }
DECOMP_FUNC(00179230) { decomp::Call178280_Args_179230(ctx); }
DECOMP_FUNC(001792C0) { decomp::Call1784C0_Args_1792C0(ctx); }
DECOMP_FUNC(00179310) { decomp::Call1784C0_Args_179310(ctx); }
DECOMP_FUNC(00179360) { decomp::Call1784C0_Args_179360(ctx); }
DECOMP_FUNC(001793F0) { decomp::Call1784C0_Args_1793F0(ctx); }
DECOMP_FUNC(00179480) { decomp::Call1784C0_Args_179480(ctx); }
DECOMP_FUNC(00179510) { decomp::Call178710_Args_179510(ctx); }
DECOMP_FUNC(001795B0) { decomp::Call178710_Args_1795B0(ctx); }
DECOMP_FUNC(0017A3C0) { decomp::ScrFunctor_Construct(ctx); }
DECOMP_FUNC(0017A440) { decomp::ScrFunctor_Run(ctx); }
