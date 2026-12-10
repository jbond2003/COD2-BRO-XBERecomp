// script / g_script: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/regs.h"
#include "decomp/decomp.h"
#include <cstdio>
#include <cmath>

// ---- from broscr_panzer.cpp ----
// BroScr_VehicleHealthThink (0x14D0A0, listed as BroScr_PanzerIVSetDifficultyHealth): the compiled-script thread every
// tank and Panzer IV init starts on the vehicle (self). It gives the vehicle's script fields their defaults when they
// are undefined, adds it to the level's vehicle list, spawns seven script_origin entities placed around it from its
// angles (the points other scripts aim at and hit), keeps them in two of its arrays, links them all to it, and starts
// the thread that deletes them once the vehicle is gone.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from), as the other script functions
// under an SEH frame: every register the game's code sets is set the same way, the frame and its EH state word are
// written as the game writes them, calls are made with the game's return addresses, and the branches are the game's.
// The adds, subtracts and multiplies keep the game's operand order (inline asm), so a NaN comes out as on the Xbox.
//
// Its script fields are named by key hash (not reversed yet): the defaults are h515816fa -0.927, ha22fa6ba 400,
// hbe149b8c 22, h8166d37c 240 and h35ee66af 1 (a size: the points are h35ee66af * 64, * 96 and * 84 units out).
namespace decomp {
namespace {

using namespace decomp::regs;

// addss / subss / mulss with the game's operand order: when both are NaN the first one's comes out, so the host
// compiler must not swap them
inline float Add(float a, float b) {
    __asm__("addss %1, %0" : "+x"(a) : "x"(b));
    return a;
}
inline float Sub(float a, float b) {
    __asm__("subss %1, %0" : "+x"(a) : "x"(b));
    return a;
}
inline float Mul(float a, float b) {
    __asm__("mulss %1, %0" : "+x"(a) : "x"(b));
    return a;
}

void BroScr_VehicleHealthThink(X86Context& c) {
    uint32_t ua = 0;
    // the SEH frame (the state word at [esp+0x6C] once the registers are pushed), then self from the first argument
    Push(c, 0xFFFFFFFFu);  // 0014D0A0 push 0xFFFFFFFF
    Push(c, 0x36CE73u);  // 0014D0A2 push 0x36CE73
    c.eax = R32(c.fs_base);  // 0014D0A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0014D0AD push eax
    W32(c.fs_base, c.esp);  // 0014D0AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 0014D0B5 sub esp, 0x54
    Push(c, c.ebx);  // 0014D0B8 push ebx
    Push(c, c.ebp);  // 0014D0B9 push ebp
    Push(c, c.esi);  // 0014D0BA push esi
    c.esi = R32(c.esp + 0x70u);  // 0014D0BB mov esi, [esp+0x70]
    Push(c, c.edi);  // 0014D0BF push edi
    // isdefined(self.h515816fa) or it is set to -0.927; then ha22fa6ba 400, hbe149b8c 22, h8166d37c 240 and
    // h35ee66af 1 the same way
    Push(c, c.ecx);  // 0014D0C0 push ecx
    c.eax = c.esp;  // 0014D0C1 mov eax, esp
    W32(c.eax, c.esi);  // 0014D0C3 mov [eax], esi
    c.eax = c.esp + 0x78u;  // 0014D0C5 lea eax, [esp+0x78]
    W32(c.esp + 0x28u, c.esp);  // 0014D0C9 mov [esp+0x28], esp
    Push(c, c.eax);  // 0014D0CD push eax
    CallAt(c, 0x0012E2F0, 0x0014D0D3);  // 0014D0CE call 0x0012E2F0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0014D0D3 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0014D0D5 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0014D0DA jnz 0x0014D0F9
        Push(c, c.ecx);  // 0014D0DC push ecx
        c.eax = c.esp;  // 0014D0DD mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0014D0DF mov [esp+0x78], esp
        W32(c.eax, c.esi);  // 0014D0E3 mov [eax], esi
        CallAt(c, 0x0012E2A0, 0x0014D0EA);  // 0014D0E5 call 0x0012E2A0
        LoadSS(c, 0, R32(0x824D30u));  // 0014D0EA movss xmm0, dword ptr [0x00824D30]
        c.esp = c.esp + 0x4u;  // 0014D0F2 add esp, 0x04
        W32(c.eax, c.xmm[0].u[0]);  // 0014D0F5 movss [eax], xmm0
    }
    Push(c, c.ecx);  // 0014D0F9 push ecx
    W32(c.esp + 0x78u, c.esp);  // 0014D0FA mov [esp+0x78], esp
    c.eax = c.esp;  // 0014D0FE mov eax, esp
    c.ecx = c.esp + 0x78u;  // 0014D100 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0014D104 push ecx
    W32(c.eax, c.esi);  // 0014D105 mov [eax], esi
    CallAt(c, 0x00129F20, 0x0014D10C);  // 0014D107 call 0x00129F20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0014D10C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0014D10E add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0014D113 jnz 0x0014D132
        Push(c, c.ecx);  // 0014D115 push ecx
        c.eax = c.esp;  // 0014D116 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0014D118 mov [esp+0x78], esp
        W32(c.eax, c.esi);  // 0014D11C mov [eax], esi
        CallAt(c, 0x00129ED0, 0x0014D123);  // 0014D11E call 0x00129ED0
        LoadSS(c, 0, R32(0x83F11Cu));  // 0014D123 movss xmm0, dword ptr [0x0083F11C]
        c.esp = c.esp + 0x4u;  // 0014D12B add esp, 0x04
        W32(c.eax, c.xmm[0].u[0]);  // 0014D12E movss [eax], xmm0
    }
    Push(c, c.ecx);  // 0014D132 push ecx
    W32(c.esp + 0x78u, c.esp);  // 0014D133 mov [esp+0x78], esp
    c.eax = c.esp;  // 0014D137 mov eax, esp
    c.edx = c.esp + 0x78u;  // 0014D139 lea edx, [esp+0x78]
    Push(c, c.edx);  // 0014D13D push edx
    W32(c.eax, c.esi);  // 0014D13E mov [eax], esi
    CallAt(c, 0x0012C1E0, 0x0014D145);  // 0014D140 call 0x0012C1E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0014D145 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0014D147 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0014D14C jnz 0x0014D16B
        Push(c, c.ecx);  // 0014D14E push ecx
        c.eax = c.esp;  // 0014D14F mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0014D151 mov [esp+0x78], esp
        W32(c.eax, c.esi);  // 0014D155 mov [eax], esi
        CallAt(c, 0x0012C190, 0x0014D15C);  // 0014D157 call 0x0012C190
        LoadSS(c, 0, R32(0x83EDD4u));  // 0014D15C movss xmm0, dword ptr [0x0083EDD4]
        c.esp = c.esp + 0x4u;  // 0014D164 add esp, 0x04
        W32(c.eax, c.xmm[0].u[0]);  // 0014D167 movss [eax], xmm0
    }
    Push(c, c.ecx);  // 0014D16B push ecx
    c.eax = c.esp;  // 0014D16C mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 0014D16E mov [esp+0x78], esp
    W32(c.eax, c.esi);  // 0014D172 mov [eax], esi
    c.eax = c.esp + 0x78u;  // 0014D174 lea eax, [esp+0x78]
    Push(c, c.eax);  // 0014D178 push eax
    CallAt(c, 0x00129C10, 0x0014D17E);  // 0014D179 call 0x00129C10
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0014D17E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0014D180 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0014D185 jnz 0x0014D1A4
        Push(c, c.ecx);  // 0014D187 push ecx
        c.eax = c.esp;  // 0014D188 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0014D18A mov [esp+0x78], esp
        W32(c.eax, c.esi);  // 0014D18E mov [eax], esi
        CallAt(c, 0x00129BC0, 0x0014D195);  // 0014D190 call 0x00129BC0
        LoadSS(c, 0, R32(0x83EED4u));  // 0014D195 movss xmm0, dword ptr [0x0083EED4]
        c.esp = c.esp + 0x4u;  // 0014D19D add esp, 0x04
        W32(c.eax, c.xmm[0].u[0]);  // 0014D1A0 movss [eax], xmm0
    }
    Push(c, c.ecx);  // 0014D1A4 push ecx
    W32(c.esp + 0x78u, c.esp);  // 0014D1A5 mov [esp+0x78], esp
    c.eax = c.esp;  // 0014D1A9 mov eax, esp
    c.ecx = c.esp + 0x78u;  // 0014D1AB lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0014D1AF push ecx
    W32(c.eax, c.esi);  // 0014D1B0 mov [eax], esi
    CallAt(c, 0x0012AA30, 0x0014D1B7);  // 0014D1B2 call 0x0012AA30
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0014D1B7 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0014D1B9 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0014D1BE jnz 0x0014D1DD
        Push(c, c.ecx);  // 0014D1C0 push ecx
        c.eax = c.esp;  // 0014D1C1 mov eax, esp
        W32(c.esp + 0x78u, c.esp);  // 0014D1C3 mov [esp+0x78], esp
        W32(c.eax, c.esi);  // 0014D1C7 mov [eax], esi
        CallAt(c, 0x0012A9E0, 0x0014D1CE);  // 0014D1C9 call 0x0012A9E0
        LoadSS(c, 0, R32(0x83EB20u));  // 0014D1CE movss xmm0, dword ptr [0x0083EB20]
        c.esp = c.esp + 0x4u;  // 0014D1D6 add esp, 0x04
        W32(c.eax, c.xmm[0].u[0]);  // 0014D1D9 movss [eax], xmm0
    }
    // self appended to the level's vehicle list (0x922EE0 + 0x4E0: data, capacity, count)
    c.eax = R32(0x922EE0u);  // 0014D1DD mov eax, [0x00922EE0]
    c.edi = R32(c.eax + 0x4E8u);  // 0014D1E2 mov edi, [eax+0x4E8]
    c.ebx = c.eax + 0x4E0u;  // 0014D1E8 lea ebx, [eax+0x4E0]
    if (c.edi >= R32(c.ebx + 0x8u)) {  // 0014D1F1 jb 0x0014D202
        c.eax = c.edi + 0x4u;  // 0014D1F3 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0014D1F6 push eax
        c.ecx = c.edi + 0x1u;  // 0014D1F7 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0014D1FA push ecx
        c.ecx = c.ebx;  // 0014D1FB mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0014D202);  // 0014D1FD call 0x00015A90
    }
    c.edx = R32(c.ebx);  // 0014D202 mov edx, [ebx]
    c.eax = c.edx + c.edi * 4;  // 0014D204 lea eax, [edx+edi*4]
    W32(c.eax, c.esi);  // 0014D207 mov [eax], esi
    // right = AnglesToRight(self.angles); offset = right * (self.h35ee66af * 64)
    c.eax = c.esp + 0x40u;  // 0014D209 lea eax, [esp+0x40]
    Push(c, c.esi);  // 0014D20D push esi
    Push(c, c.eax);  // 0014D20E push eax
    CallAt(c, R32(0x922BA0u), 0x0014D215);  // 0014D20F call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0014D215 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0014D217 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x54u, c.ecx);  // 0014D21F mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 0014D223 mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 0014D226 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 0014D22A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 0014D22D lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0014D231 push ecx
    c.edx = c.esp + 0x40u;  // 0014D232 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0014D236 push edx
    W32(c.esp + 0x64u, c.eax);  // 0014D237 mov [esp+0x64], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0014D23B movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0014D241 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0014D247 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92228Cu), 0x0014D253);  // 0014D24D call [0x0092228C]
    Push(c, c.esi);  // 0014D253 push esi
    CallAt(c, 0x0011DB20, 0x0014D259);  // 0014D254 call 0x0011DB20
    c.edi = c.eax;  // 0014D259 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0014D25B add esp, 0x14
    if (c.edi == 0) {  // 0014D260 jnz 0x0014D267
        c.edi = 0x922E94u;  // 0014D262 mov edi, 0x922E94
    }
    Push(c, 0x35EE66AFu);  // 0014D267 push 0x35EE66AF
    c.ecx = c.edi;  // 0014D26C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0014D273);  // 0014D26E call 0x0011DB70
    if (c.eax == 0) {  // 0014D275 jnz 0x0014D296
        LoadSS(c, 0, R32(0x922EACu));  // 0014D277 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0014D27F movss [esp+0x74], xmm0
        c.eax = R32(c.esp + 0x74u);  // 0014D285 mov eax, [esp+0x74]
        Push(c, c.eax);  // 0014D289 push eax
        Push(c, 0x35EE66AFu);  // 0014D28A push 0x35EE66AF
        c.ecx = c.edi;  // 0014D28F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0014D296);  // 0014D291 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0014D296 mov ecx, [eax]
    W32(c.esp + 0x74u, c.ecx);  // 0014D298 mov [esp+0x74], ecx
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 0014D29C movss xmm0, dword ptr [esp+0x74]
    c.xmm[0].f[0] = Mul(c.xmm[0].f[0], F(0x7E5BF0u));  // 0014D2A2 mulss xmm0, [0x007E5BF0]
    c.ecx = R32(c.esp + 0x34u);  // 0014D2AA mov ecx, [esp+0x34]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0014D2AE movss [esp+0x74], xmm0
    c.edx = R32(c.esp + 0x74u);  // 0014D2B4 mov edx, [esp+0x74]
    Push(c, c.edx);  // 0014D2B8 push edx
    c.edx = R32(c.esp + 0x3Cu);  // 0014D2B9 mov edx, [esp+0x3C]
    c.esp = c.esp - 0xCu;  // 0014D2BD sub esp, 0x0C
    c.eax = c.esp;  // 0014D2C0 mov eax, esp
    W32(c.eax, c.ecx);  // 0014D2C2 mov [eax], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 0014D2C4 mov ecx, [esp+0x4C]
    W32(c.eax + 0x4u, c.edx);  // 0014D2C8 mov [eax+0x04], edx
    c.edx = c.esp + 0x5Cu;  // 0014D2CB lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0014D2CF push edx
    W32(c.eax + 0x8u, c.ecx);  // 0014D2D0 mov [eax+0x08], ecx
    CallAt(c, 0x00182270, 0x0014D2D8);  // 0014D2D3 call 0x00182270
    c.ecx = R32(c.eax);  // 0014D2D8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014D2DA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0014D2DD mov eax, [eax+0x08]
    c.esp = c.esp + 0x14u;  // 0014D2E0 add esp, 0x14
    W32(c.esp + 0x28u, c.ecx);  // 0014D2E3 mov [esp+0x28], ecx
    // seven script_origin entities spawned at (1, 1, 1); the class name's script string released after each
    Push(c, 0x83AB88u);  // 0014D2E7 push 0x83AB88
    c.ecx = c.esp + 0x78u;  // 0014D2EC lea ecx, [esp+0x78]
    W32(c.esp + 0x30u, c.edx);  // 0014D2F0 mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 0014D2F4 mov [esp+0x34], eax
    CallAt(c, 0x0011EB50, 0x0014D2FD);  // 0014D2F8 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 0014D2FD movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 0014D305 push 0x00
    c.ecx = c.esp + 0x50u;  // 0014D307 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0014D30B push ecx
    c.edx = c.esp + 0x7Cu;  // 0014D30C lea edx, [esp+0x7C]
    Push(c, c.edx);  // 0014D310 push edx
    W32(c.esp + 0x78u, 0x0u);  // 0014D311 mov dword ptr [esp+0x78], 0x00
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0014D319 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0014D31F movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0014D325 movss [esp+0x60], xmm0
    CallAt(c, R32(0x9222F0u), 0x0014D331);  // 0014D32B call [0x009222F0]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0014D331 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 0014D334 add esp, 0x0C
    c.ecx = c.esp + 0x74u;  // 0014D337 lea ecx, [esp+0x74]
    c.edi = c.eax;  // 0014D33B mov edi, eax
    W32(c.esp + 0x6Cu, c.ebx);  // 0014D33D mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x0014D346);  // 0014D341 call 0x0011D640
    Push(c, 0x83AB88u);  // 0014D346 push 0x83AB88
    c.ecx = c.esp + 0x78u;  // 0014D34B lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x0014D354);  // 0014D34F call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 0014D354 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 0014D35C push 0x00
    c.eax = c.esp + 0x50u;  // 0014D35E lea eax, [esp+0x50]
    Push(c, c.eax);  // 0014D362 push eax
    c.ecx = c.esp + 0x7Cu;  // 0014D363 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0014D367 push ecx
    W32(c.esp + 0x78u, 0x1u);  // 0014D368 mov dword ptr [esp+0x78], 0x01
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0014D370 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0014D376 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0014D37C movss [esp+0x60], xmm0
    CallAt(c, R32(0x9222F0u), 0x0014D388);  // 0014D382 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0014D388 add esp, 0x0C
    c.ecx = c.esp + 0x74u;  // 0014D38B lea ecx, [esp+0x74]
    c.ebp = c.eax;  // 0014D38F mov ebp, eax
    W32(c.esp + 0x6Cu, c.ebx);  // 0014D391 mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x0014D39A);  // 0014D395 call 0x0011D640
    Push(c, 0x83AB88u);  // 0014D39A push 0x83AB88
    c.ecx = c.esp + 0x78u;  // 0014D39F lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x0014D3A8);  // 0014D3A3 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 0014D3A8 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 0014D3B0 push 0x00
    c.edx = c.esp + 0x50u;  // 0014D3B2 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0014D3B6 push edx
    c.eax = c.esp + 0x7Cu;  // 0014D3B7 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 0014D3BB push eax
    W32(c.esp + 0x78u, 0x2u);  // 0014D3BC mov dword ptr [esp+0x78], 0x02
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0014D3C4 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0014D3CA movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0014D3D0 movss [esp+0x60], xmm0
    CallAt(c, R32(0x9222F0u), 0x0014D3DC);  // 0014D3D6 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0014D3DC add esp, 0x0C
    c.ecx = c.esp + 0x74u;  // 0014D3DF lea ecx, [esp+0x74]
    W32(c.esp + 0x10u, c.eax);  // 0014D3E3 mov [esp+0x10], eax
    W32(c.esp + 0x6Cu, c.ebx);  // 0014D3E7 mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x0014D3F0);  // 0014D3EB call 0x0011D640
    Push(c, 0x83AB88u);  // 0014D3F0 push 0x83AB88
    c.ecx = c.esp + 0x78u;  // 0014D3F5 lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x0014D3FE);  // 0014D3F9 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 0014D3FE movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 0014D406 push 0x00
    c.ecx = c.esp + 0x50u;  // 0014D408 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0014D40C push ecx
    c.edx = c.esp + 0x7Cu;  // 0014D40D lea edx, [esp+0x7C]
    Push(c, c.edx);  // 0014D411 push edx
    W32(c.esp + 0x78u, 0x3u);  // 0014D412 mov dword ptr [esp+0x78], 0x03
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0014D41A movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0014D420 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0014D426 movss [esp+0x60], xmm0
    CallAt(c, R32(0x9222F0u), 0x0014D432);  // 0014D42C call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0014D432 add esp, 0x0C
    c.ecx = c.esp + 0x74u;  // 0014D435 lea ecx, [esp+0x74]
    W32(c.esp + 0x14u, c.eax);  // 0014D439 mov [esp+0x14], eax
    W32(c.esp + 0x6Cu, c.ebx);  // 0014D43D mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x0014D446);  // 0014D441 call 0x0011D640
    Push(c, 0x83AB88u);  // 0014D446 push 0x83AB88
    c.ecx = c.esp + 0x78u;  // 0014D44B lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x0014D454);  // 0014D44F call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 0014D454 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 0014D45C push 0x00
    c.eax = c.esp + 0x50u;  // 0014D45E lea eax, [esp+0x50]
    Push(c, c.eax);  // 0014D462 push eax
    c.ecx = c.esp + 0x7Cu;  // 0014D463 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0014D467 push ecx
    W32(c.esp + 0x78u, 0x4u);  // 0014D468 mov dword ptr [esp+0x78], 0x04
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0014D470 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0014D476 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0014D47C movss [esp+0x60], xmm0
    CallAt(c, R32(0x9222F0u), 0x0014D488);  // 0014D482 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0014D488 add esp, 0x0C
    c.ecx = c.esp + 0x74u;  // 0014D48B lea ecx, [esp+0x74]
    W32(c.esp + 0x18u, c.eax);  // 0014D48F mov [esp+0x18], eax
    W32(c.esp + 0x6Cu, c.ebx);  // 0014D493 mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x0014D49C);  // 0014D497 call 0x0011D640
    Push(c, 0x83AB88u);  // 0014D49C push 0x83AB88
    c.ecx = c.esp + 0x78u;  // 0014D4A1 lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x0014D4AA);  // 0014D4A5 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 0014D4AA movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 0014D4B2 push 0x00
    c.edx = c.esp + 0x50u;  // 0014D4B4 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0014D4B8 push edx
    c.eax = c.esp + 0x7Cu;  // 0014D4B9 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 0014D4BD push eax
    W32(c.esp + 0x78u, 0x5u);  // 0014D4BE mov dword ptr [esp+0x78], 0x05
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0014D4C6 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0014D4CC movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0014D4D2 movss [esp+0x60], xmm0
    CallAt(c, R32(0x9222F0u), 0x0014D4DE);  // 0014D4D8 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0014D4DE add esp, 0x0C
    c.ecx = c.esp + 0x74u;  // 0014D4E1 lea ecx, [esp+0x74]
    W32(c.esp + 0x1Cu, c.eax);  // 0014D4E5 mov [esp+0x1C], eax
    W32(c.esp + 0x6Cu, c.ebx);  // 0014D4E9 mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x0014D4F2);  // 0014D4ED call 0x0011D640
    Push(c, 0x83AB88u);  // 0014D4F2 push 0x83AB88
    c.ecx = c.esp + 0x78u;  // 0014D4F7 lea ecx, [esp+0x78]
    CallAt(c, 0x0011EB50, 0x0014D500);  // 0014D4FB call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 0014D500 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 0014D508 push 0x00
    c.ecx = c.esp + 0x50u;  // 0014D50A lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0014D50E push ecx
    c.edx = c.esp + 0x7Cu;  // 0014D50F lea edx, [esp+0x7C]
    Push(c, c.edx);  // 0014D513 push edx
    W32(c.esp + 0x78u, 0x6u);  // 0014D514 mov dword ptr [esp+0x78], 0x06
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0014D51C movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0014D522 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0014D528 movss [esp+0x60], xmm0
    CallAt(c, R32(0x9222F0u), 0x0014D534);  // 0014D52E call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0014D534 add esp, 0x0C
    c.ecx = c.esp + 0x74u;  // 0014D537 lea ecx, [esp+0x74]
    W32(c.esp + 0x20u, c.eax);  // 0014D53B mov [esp+0x20], eax
    W32(c.esp + 0x6Cu, c.ebx);  // 0014D53F mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x0014D548);  // 0014D543 call 0x0011D640
    // the first two moved to self.origin + offset and self.origin - offset
    c.eax = c.esp + 0x4Cu;  // 0014D548 lea eax, [esp+0x4C]
    Push(c, c.esi);  // 0014D54C push esi
    Push(c, c.eax);  // 0014D54D push eax
    CallAt(c, R32(0x922B20u), 0x0014D554);  // 0014D54E call [0x00922B20]
    c.ecx = R32(c.eax);  // 0014D554 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014D556 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0014D559 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 0014D55C mov [esp+0x3C], ecx
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 0014D560 movss xmm2, dword ptr [esp+0x3C]
    c.xmm[2].f[0] = Add(c.xmm[2].f[0], F(c.esp + 0x30u));  // 0014D566 addss xmm2, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 0014D56C mov [esp+0x40], edx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 0014D570 movss xmm1, dword ptr [esp+0x40]
    c.xmm[1].f[0] = Add(c.xmm[1].f[0], F(c.esp + 0x34u));  // 0014D576 addss xmm1, [esp+0x34]
    Push(c, c.ecx);  // 0014D57C push ecx
    W32(c.esp + 0x48u, c.eax);  // 0014D57D mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0014D581 movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = Add(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 0014D587 addss xmm0, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0014D58D movss [esp+0x40], xmm2
    c.edx = R32(c.esp + 0x40u);  // 0014D593 mov edx, [esp+0x40]
    c.ecx = c.esp;  // 0014D597 mov ecx, esp
    W32(c.ecx, c.edx);  // 0014D599 mov [ecx], edx
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0014D59B movss [esp+0x44], xmm1
    c.eax = R32(c.esp + 0x44u);  // 0014D5A1 mov eax, [esp+0x44]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0014D5A5 movss [esp+0x48], xmm0
    c.edx = R32(c.esp + 0x48u);  // 0014D5AB mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 0014D5AF mov [ecx+0x04], eax
    Push(c, c.edi);  // 0014D5B2 push edi
    W32(c.ecx + 0x8u, c.edx);  // 0014D5B3 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0014D5BC);  // 0014D5B6 call [0x00922B24]
    c.eax = c.esp + 0x5Cu;  // 0014D5BC lea eax, [esp+0x5C]
    Push(c, c.esi);  // 0014D5C0 push esi
    Push(c, c.eax);  // 0014D5C1 push eax
    CallAt(c, R32(0x922B20u), 0x0014D5C8);  // 0014D5C2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0014D5C8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014D5CA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0014D5CD mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.ecx);  // 0014D5D0 mov [esp+0x4C], ecx
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 0014D5D4 movss xmm2, dword ptr [esp+0x4C]
    c.xmm[2].f[0] = Sub(c.xmm[2].f[0], F(c.esp + 0x40u));  // 0014D5DA subss xmm2, [esp+0x40]
    W32(c.esp + 0x50u, c.edx);  // 0014D5E0 mov [esp+0x50], edx
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0014D5E4 movss xmm1, dword ptr [esp+0x50]
    c.xmm[1].f[0] = Sub(c.xmm[1].f[0], F(c.esp + 0x44u));  // 0014D5EA subss xmm1, [esp+0x44]
    W32(c.esp + 0x54u, c.eax);  // 0014D5F0 mov [esp+0x54], eax
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0014D5F4 movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = Sub(c.xmm[0].f[0], F(c.esp + 0x48u));  // 0014D5FA subss xmm0, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 0014D600 add esp, 0x0C
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0014D603 movss [esp+0x40], xmm2
    c.edx = R32(c.esp + 0x40u);  // 0014D609 mov edx, [esp+0x40]
    c.ecx = c.esp;  // 0014D60D mov ecx, esp
    W32(c.ecx, c.edx);  // 0014D60F mov [ecx], edx
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0014D611 movss [esp+0x44], xmm1
    c.eax = R32(c.esp + 0x44u);  // 0014D617 mov eax, [esp+0x44]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0014D61B movss [esp+0x48], xmm0
    c.edx = R32(c.esp + 0x48u);  // 0014D621 mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 0014D625 mov [ecx+0x04], eax
    Push(c, c.ebp);  // 0014D628 push ebp
    W32(c.ecx + 0x8u, c.edx);  // 0014D629 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0014D632);  // 0014D62C call [0x00922B24]
    // forward = AnglesToForward(self.angles); then three vectors scaled by h35ee66af * 96, * 84 and * 84
    c.eax = c.esp + 0x50u;  // 0014D632 lea eax, [esp+0x50]
    Push(c, c.esi);  // 0014D636 push esi
    Push(c, c.eax);  // 0014D637 push eax
    CallAt(c, R32(0x922BA0u), 0x0014D63E);  // 0014D638 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0014D63E mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0014D640 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x64u, c.ecx);  // 0014D648 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 0014D64C mov edx, [eax+0x04]
    W32(c.esp + 0x68u, c.edx);  // 0014D64F mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 0014D653 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x64u;  // 0014D656 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0014D65A push ecx
    c.edx = c.esp + 0x50u;  // 0014D65B lea edx, [esp+0x50]
    Push(c, c.edx);  // 0014D65F push edx
    W32(c.esp + 0x74u, c.eax);  // 0014D660 mov [esp+0x74], eax
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0014D664 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0014D66A movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0014D670 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922290u), 0x0014D67C);  // 0014D676 call [0x00922290]
    Push(c, c.esi);  // 0014D67C push esi
    CallAt(c, 0x0011DB20, 0x0014D682);  // 0014D67D call 0x0011DB20
    c.ebx = c.eax;  // 0014D682 mov ebx, eax
    c.esp = c.esp + 0x24u;  // 0014D684 add esp, 0x24
    if (c.ebx == 0) {  // 0014D689 jnz 0x0014D690
        c.ebx = 0x922E94u;  // 0014D68B mov ebx, 0x922E94
    }
    Push(c, 0x35EE66AFu);  // 0014D690 push 0x35EE66AF
    c.ecx = c.ebx;  // 0014D695 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x0014D69C);  // 0014D697 call 0x0011DB70
    if (c.eax == 0) {  // 0014D69E jnz 0x0014D6BF
        LoadSS(c, 0, R32(0x922EACu));  // 0014D6A0 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0014D6A8 movss [esp+0x74], xmm0
        c.eax = R32(c.esp + 0x74u);  // 0014D6AE mov eax, [esp+0x74]
        Push(c, c.eax);  // 0014D6B2 push eax
        Push(c, 0x35EE66AFu);  // 0014D6B3 push 0x35EE66AF
        c.ecx = c.ebx;  // 0014D6B8 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0014D6BF);  // 0014D6BA call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0014D6BF mov ecx, [eax]
    c.ebx = R32(c.esp + 0x34u);  // 0014D6C1 mov ebx, [esp+0x34]
    W32(c.esp + 0x74u, c.ecx);  // 0014D6C5 mov [esp+0x74], ecx
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 0014D6C9 movss xmm0, dword ptr [esp+0x74]
    c.xmm[0].f[0] = Mul(c.xmm[0].f[0], F(0x7E5BF4u));  // 0014D6CF mulss xmm0, [0x007E5BF4]
    c.ecx = R32(c.esp + 0x38u);  // 0014D6D7 mov ecx, [esp+0x38]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0014D6DB movss [esp+0x74], xmm0
    c.edx = R32(c.esp + 0x74u);  // 0014D6E1 mov edx, [esp+0x74]
    Push(c, c.edx);  // 0014D6E5 push edx
    c.edx = R32(c.esp + 0x40u);  // 0014D6E6 mov edx, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 0014D6EA sub esp, 0x0C
    c.eax = c.esp;  // 0014D6ED mov eax, esp
    W32(c.eax, c.ebx);  // 0014D6EF mov [eax], ebx
    W32(c.eax + 0x4u, c.ecx);  // 0014D6F1 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.edx);  // 0014D6F4 mov [eax+0x08], edx
    c.eax = c.esp + 0x5Cu;  // 0014D6F7 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0014D6FB push eax
    CallAt(c, 0x00182270, 0x0014D701);  // 0014D6FC call 0x00182270
    c.ecx = R32(c.eax);  // 0014D701 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014D703 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0014D706 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0014D709 push esi
    W32(c.esp + 0x40u, c.ecx);  // 0014D70A mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 0014D70E mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 0014D712 mov [esp+0x48], eax
    CallAt(c, 0x0011DB20, 0x0014D71B);  // 0014D716 call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 0014D71B add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x74u, c.eax);  // 0014D720 mov [esp+0x74], eax
    if (ua == 0) {  // 0014D724 jnz 0x0014D72E
        W32(c.esp + 0x74u, 0x922E94u);  // 0014D726 mov dword ptr [esp+0x74], 0x922E94
    }
    c.ecx = R32(c.esp + 0x74u);  // 0014D72E mov ecx, [esp+0x74]
    Push(c, 0x35EE66AFu);  // 0014D732 push 0x35EE66AF
    CallAt(c, 0x0011DB70, 0x0014D73C);  // 0014D737 call 0x0011DB70
    if (c.eax == 0) {  // 0014D73E jnz 0x0014D761
        LoadSS(c, 0, R32(0x922EACu));  // 0014D740 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0014D748 movss [esp+0x24], xmm0
        c.ecx = R32(c.esp + 0x24u);  // 0014D74E mov ecx, [esp+0x24]
        Push(c, c.ecx);  // 0014D752 push ecx
        c.ecx = R32(c.esp + 0x78u);  // 0014D753 mov ecx, [esp+0x78]
        Push(c, 0x35EE66AFu);  // 0014D757 push 0x35EE66AF
        CallAt(c, 0x0011EA10, 0x0014D761);  // 0014D75C call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0014D761 mov edx, [eax]
    W32(c.esp + 0x74u, c.edx);  // 0014D763 mov [esp+0x74], edx
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 0014D767 movss xmm0, dword ptr [esp+0x74]
    c.xmm[0].f[0] = Mul(c.xmm[0].f[0], F(0x824D2Cu));  // 0014D76D mulss xmm0, [0x00824D2C]
    c.edx = R32(c.esp + 0x38u);  // 0014D775 mov edx, [esp+0x38]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0014D779 movss [esp+0x74], xmm0
    c.eax = R32(c.esp + 0x74u);  // 0014D77F mov eax, [esp+0x74]
    Push(c, c.eax);  // 0014D783 push eax
    c.eax = R32(c.esp + 0x40u);  // 0014D784 mov eax, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 0014D788 sub esp, 0x0C
    c.ecx = c.esp;  // 0014D78B mov ecx, esp
    W32(c.ecx, c.ebx);  // 0014D78D mov [ecx], ebx
    W32(c.ecx + 0x4u, c.edx);  // 0014D78F mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 0014D792 mov [ecx+0x08], eax
    c.ecx = c.esp + 0x5Cu;  // 0014D795 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0014D799 push ecx
    CallAt(c, 0x00182270, 0x0014D79F);  // 0014D79A call 0x00182270
    c.edx = R32(c.eax);  // 0014D79F mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0014D7A1 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 0014D7A4 mov [esp+0x54], edx
    c.edx = R32(c.eax + 0x8u);  // 0014D7A8 mov edx, [eax+0x08]
    Push(c, c.esi);  // 0014D7AB push esi
    W32(c.esp + 0x5Cu, c.ecx);  // 0014D7AC mov [esp+0x5C], ecx
    W32(c.esp + 0x60u, c.edx);  // 0014D7B0 mov [esp+0x60], edx
    CallAt(c, 0x0011DB20, 0x0014D7B9);  // 0014D7B4 call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 0014D7B9 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x74u, c.eax);  // 0014D7BE mov [esp+0x74], eax
    if (ua == 0) {  // 0014D7C2 jnz 0x0014D7CC
        W32(c.esp + 0x74u, 0x922E94u);  // 0014D7C4 mov dword ptr [esp+0x74], 0x922E94
    }
    c.ecx = R32(c.esp + 0x74u);  // 0014D7CC mov ecx, [esp+0x74]
    Push(c, 0x35EE66AFu);  // 0014D7D0 push 0x35EE66AF
    CallAt(c, 0x0011DB70, 0x0014D7DA);  // 0014D7D5 call 0x0011DB70
    if (c.eax == 0) {  // 0014D7DC jnz 0x0014D7FF
        LoadSS(c, 0, R32(0x922EACu));  // 0014D7DE movss xmm0, dword ptr [0x00922EAC]
        c.ecx = R32(c.esp + 0x74u);  // 0014D7E6 mov ecx, [esp+0x74]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0014D7EA movss [esp+0x24], xmm0
        c.eax = R32(c.esp + 0x24u);  // 0014D7F0 mov eax, [esp+0x24]
        Push(c, c.eax);  // 0014D7F4 push eax
        Push(c, 0x35EE66AFu);  // 0014D7F5 push 0x35EE66AF
        CallAt(c, 0x0011EA10, 0x0014D7FF);  // 0014D7FA call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0014D7FF mov ecx, [eax]
    W32(c.esp + 0x74u, c.ecx);  // 0014D801 mov [esp+0x74], ecx
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 0014D805 movss xmm0, dword ptr [esp+0x74]
    c.xmm[0].f[0] = Mul(c.xmm[0].f[0], F(0x824D2Cu));  // 0014D80B mulss xmm0, [0x00824D2C]
    c.ecx = R32(c.esp + 0x38u);  // 0014D813 mov ecx, [esp+0x38]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0014D817 movss [esp+0x74], xmm0
    c.edx = R32(c.esp + 0x74u);  // 0014D81D mov edx, [esp+0x74]
    Push(c, c.edx);  // 0014D821 push edx
    c.edx = R32(c.esp + 0x40u);  // 0014D822 mov edx, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 0014D826 sub esp, 0x0C
    c.eax = c.esp;  // 0014D829 mov eax, esp
    W32(c.eax, c.ebx);  // 0014D82B mov [eax], ebx
    W32(c.eax + 0x4u, c.ecx);  // 0014D82D mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.edx);  // 0014D830 mov [eax+0x08], edx
    c.eax = c.esp + 0x68u;  // 0014D833 lea eax, [esp+0x68]
    Push(c, c.eax);  // 0014D837 push eax
    CallAt(c, 0x00182270, 0x0014D83D);  // 0014D838 call 0x00182270
    c.ecx = R32(c.eax);  // 0014D83D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014D83F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0014D842 mov eax, [eax+0x08]
    W32(c.esp + 0x60u, c.ecx);  // 0014D845 mov [esp+0x60], ecx
    c.ecx = c.esp + 0x6Cu;  // 0014D849 lea ecx, [esp+0x6C]
    Push(c, c.esi);  // 0014D84D push esi
    Push(c, c.ecx);  // 0014D84E push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 0014D84F mov [esp+0x6C], edx
    W32(c.esp + 0x70u, c.eax);  // 0014D853 mov [esp+0x70], eax
    CallAt(c, R32(0x922B20u), 0x0014D85D);  // 0014D857 call [0x00922B20]
    c.edx = R32(c.eax);  // 0014D85D mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0014D85F mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 0014D862 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 0014D866 mov edx, [eax+0x08]
    // the other five placed around self.origin from the right and forward vectors (and 2 * the first scaled one)
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 0014D869 movss xmm2, dword ptr [esp+0x50]
    c.xmm[2].f[0] = Add(c.xmm[2].f[0], F(c.esp + 0x5Cu));  // 0014D86F addss xmm2, [esp+0x5C]
    W32(c.esp + 0x54u, c.ecx);  // 0014D875 mov [esp+0x54], ecx
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0014D879 movss xmm1, dword ptr [esp+0x54]
    c.xmm[1].f[0] = Add(c.xmm[1].f[0], F(c.esp + 0x60u));  // 0014D87F addss xmm1, [esp+0x60]
    c.esp = c.esp + 0x10u;  // 0014D885 add esp, 0x10
    W32(c.esp + 0x48u, c.edx);  // 0014D888 mov [esp+0x48], edx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0014D88C movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = Add(c.xmm[0].f[0], F(c.esp + 0x54u));  // 0014D892 addss xmm0, [esp+0x54]
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 0014D898 movss [esp+0x4C], xmm2
    c.ecx = R32(c.esp + 0x4Cu);  // 0014D89E mov ecx, [esp+0x4C]
    c.eax = c.esp;  // 0014D8A2 mov eax, esp
    W32(c.eax, c.ecx);  // 0014D8A4 mov [eax], ecx
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0014D8A6 movss [esp+0x50], xmm1
    c.edx = R32(c.esp + 0x50u);  // 0014D8AC mov edx, [esp+0x50]
    W32(c.eax + 0x4u, c.edx);  // 0014D8B0 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x28u);  // 0014D8B3 mov edx, [esp+0x28]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0014D8B7 movss [esp+0x54], xmm0
    c.ecx = R32(c.esp + 0x54u);  // 0014D8BD mov ecx, [esp+0x54]
    Push(c, c.edx);  // 0014D8C1 push edx
    W32(c.eax + 0x8u, c.ecx);  // 0014D8C2 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x0014D8CB);  // 0014D8C5 call [0x00922B24]
    c.eax = c.esp + 0x68u;  // 0014D8CB lea eax, [esp+0x68]
    Push(c, c.esi);  // 0014D8CF push esi
    Push(c, c.eax);  // 0014D8D0 push eax
    CallAt(c, R32(0x922B20u), 0x0014D8D7);  // 0014D8D1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0014D8D7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014D8D9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0014D8DC mov eax, [eax+0x08]
    W32(c.esp + 0x58u, c.ecx);  // 0014D8DF mov [esp+0x58], ecx
    LoadSS(c, 2, R32(c.esp + 0x58u));  // 0014D8E3 movss xmm2, dword ptr [esp+0x58]
    c.xmm[2].f[0] = Sub(c.xmm[2].f[0], F(c.esp + 0x64u));  // 0014D8E9 subss xmm2, [esp+0x64]
    W32(c.esp + 0x5Cu, c.edx);  // 0014D8EF mov [esp+0x5C], edx
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 0014D8F3 movss xmm1, dword ptr [esp+0x5C]
    c.xmm[1].f[0] = Sub(c.xmm[1].f[0], F(c.esp + 0x68u));  // 0014D8F9 subss xmm1, [esp+0x68]
    W32(c.esp + 0x60u, c.eax);  // 0014D8FF mov [esp+0x60], eax
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0014D903 movss xmm0, dword ptr [esp+0x60]
    c.xmm[0].f[0] = Sub(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 0014D909 subss xmm0, [esp+0x6C]
    c.esp = c.esp + 0xCu;  // 0014D90F add esp, 0x0C
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 0014D912 movss [esp+0x58], xmm2
    c.edx = R32(c.esp + 0x58u);  // 0014D918 mov edx, [esp+0x58]
    c.ecx = c.esp;  // 0014D91C mov ecx, esp
    W32(c.ecx, c.edx);  // 0014D91E mov [ecx], edx
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 0014D920 movss [esp+0x5C], xmm1
    c.eax = R32(c.esp + 0x5Cu);  // 0014D926 mov eax, [esp+0x5C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0014D92A movss [esp+0x60], xmm0
    c.edx = R32(c.esp + 0x60u);  // 0014D930 mov edx, [esp+0x60]
    W32(c.ecx + 0x4u, c.eax);  // 0014D934 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x2Cu);  // 0014D937 mov eax, [esp+0x2C]
    W32(c.ecx + 0x8u, c.edx);  // 0014D93B mov [ecx+0x08], edx
    Push(c, c.eax);  // 0014D93E push eax
    CallAt(c, R32(0x922B24u), 0x0014D945);  // 0014D93F call [0x00922B24]
    c.ecx = c.esp + 0x68u;  // 0014D945 lea ecx, [esp+0x68]
    Push(c, c.edi);  // 0014D949 push edi
    Push(c, c.ecx);  // 0014D94A push ecx
    CallAt(c, R32(0x922B20u), 0x0014D951);  // 0014D94B call [0x00922B20]
    c.edx = R32(c.eax);  // 0014D951 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0014D953 mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 0014D956 mov [esp+0x64], edx
    c.edx = R32(c.eax + 0x8u);  // 0014D95A mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 0014D95D movss xmm2, dword ptr [esp+0x64]
    c.xmm[2].f[0] = Add(c.xmm[2].f[0], F(c.esp + 0x40u));  // 0014D963 addss xmm2, [esp+0x40]
    W32(c.esp + 0x68u, c.ecx);  // 0014D969 mov [esp+0x68], ecx
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 0014D96D movss xmm1, dword ptr [esp+0x68]
    c.xmm[1].f[0] = Add(c.xmm[1].f[0], F(c.esp + 0x44u));  // 0014D973 addss xmm1, [esp+0x44]
    W32(c.esp + 0x6Cu, c.edx);  // 0014D979 mov [esp+0x6C], edx
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 0014D97D movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = Add(c.xmm[0].f[0], F(c.esp + 0x48u));  // 0014D983 addss xmm0, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 0014D989 add esp, 0x0C
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 0014D98C movss [esp+0x58], xmm2
    c.ecx = R32(c.esp + 0x58u);  // 0014D992 mov ecx, [esp+0x58]
    c.eax = c.esp;  // 0014D996 mov eax, esp
    W32(c.eax, c.ecx);  // 0014D998 mov [eax], ecx
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 0014D99A movss [esp+0x5C], xmm1
    c.edx = R32(c.esp + 0x5Cu);  // 0014D9A0 mov edx, [esp+0x5C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0014D9A4 movss [esp+0x60], xmm0
    c.ecx = R32(c.esp + 0x60u);  // 0014D9AA mov ecx, [esp+0x60]
    W32(c.eax + 0x4u, c.edx);  // 0014D9AE mov [eax+0x04], edx
    Push(c, c.edi);  // 0014D9B1 push edi
    W32(c.eax + 0x8u, c.ecx);  // 0014D9B2 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x0014D9BB);  // 0014D9B5 call [0x00922B24]
    c.edx = c.esp + 0x68u;  // 0014D9BB lea edx, [esp+0x68]
    Push(c, c.ebp);  // 0014D9BF push ebp
    Push(c, c.edx);  // 0014D9C0 push edx
    CallAt(c, R32(0x922B20u), 0x0014D9C7);  // 0014D9C1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0014D9C7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014D9C9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0014D9CC mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 0014D9CF mov [esp+0x64], ecx
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 0014D9D3 movss xmm2, dword ptr [esp+0x64]
    c.xmm[2].f[0] = Add(c.xmm[2].f[0], F(c.esp + 0x40u));  // 0014D9D9 addss xmm2, [esp+0x40]
    W32(c.esp + 0x68u, c.edx);  // 0014D9DF mov [esp+0x68], edx
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 0014D9E3 movss xmm1, dword ptr [esp+0x68]
    c.xmm[1].f[0] = Add(c.xmm[1].f[0], F(c.esp + 0x44u));  // 0014D9E9 addss xmm1, [esp+0x44]
    W32(c.esp + 0x6Cu, c.eax);  // 0014D9EF mov [esp+0x6C], eax
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 0014D9F3 movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = Add(c.xmm[0].f[0], F(c.esp + 0x48u));  // 0014D9F9 addss xmm0, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 0014D9FF add esp, 0x0C
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 0014DA02 movss [esp+0x58], xmm2
    c.edx = R32(c.esp + 0x58u);  // 0014DA08 mov edx, [esp+0x58]
    c.ecx = c.esp;  // 0014DA0C mov ecx, esp
    W32(c.ecx, c.edx);  // 0014DA0E mov [ecx], edx
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 0014DA10 movss [esp+0x5C], xmm1
    c.eax = R32(c.esp + 0x5Cu);  // 0014DA16 mov eax, [esp+0x5C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0014DA1A movss [esp+0x60], xmm0
    c.edx = R32(c.esp + 0x60u);  // 0014DA20 mov edx, [esp+0x60]
    W32(c.ecx + 0x4u, c.eax);  // 0014DA24 mov [ecx+0x04], eax
    Push(c, c.ebp);  // 0014DA27 push ebp
    W32(c.ecx + 0x8u, c.edx);  // 0014DA28 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0014DA31);  // 0014DA2B call [0x00922B24]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0014DA31 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = R32(c.esp + 0x38u);  // 0014DA39 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 0014DA3D mov edx, [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 0014DA41 add esp, 0x0C
    c.eax = c.esp;  // 0014DA44 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 0014DA46 mov [esp+0x78], esp
    W32(c.eax, c.xmm[0].u[0]);  // 0014DA4A movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 0014DA4E sub esp, 0x0C
    c.eax = c.esp;  // 0014DA51 mov eax, esp
    W32(c.eax, c.ecx);  // 0014DA53 mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 0014DA55 mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 0014DA59 mov [eax+0x04], edx
    c.edx = c.esp + 0x68u;  // 0014DA5C lea edx, [esp+0x68]
    Push(c, c.edx);  // 0014DA60 push edx
    W32(c.eax + 0x8u, c.ecx);  // 0014DA61 mov [eax+0x08], ecx
    CallAt(c, 0x00182270, 0x0014DA69);  // 0014DA64 call 0x00182270
    c.ecx = R32(c.eax);  // 0014DA69 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014DA6B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0014DA6E mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 0014DA71 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0014DA75 mov [esp+0x4C], edx
    c.ecx = c.esp + 0x6Cu;  // 0014DA79 lea ecx, [esp+0x6C]
    Push(c, c.edi);  // 0014DA7D push edi
    Push(c, c.ecx);  // 0014DA7E push ecx
    W32(c.esp + 0x58u, c.eax);  // 0014DA7F mov [esp+0x58], eax
    CallAt(c, R32(0x922B20u), 0x0014DA89);  // 0014DA83 call [0x00922B20]
    c.edx = R32(c.eax);  // 0014DA89 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0014DA8B mov ecx, [eax+0x04]
    W32(c.esp + 0x68u, c.edx);  // 0014DA8E mov [esp+0x68], edx
    c.edx = R32(c.eax + 0x8u);  // 0014DA92 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x68u));  // 0014DA95 movss xmm2, dword ptr [esp+0x68]
    c.xmm[2].f[0] = Sub(c.xmm[2].f[0], F(c.esp + 0x50u));  // 0014DA9B subss xmm2, [esp+0x50]
    W32(c.esp + 0x6Cu, c.ecx);  // 0014DAA1 mov [esp+0x6C], ecx
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 0014DAA5 movss xmm1, dword ptr [esp+0x6C]
    c.xmm[1].f[0] = Sub(c.xmm[1].f[0], F(c.esp + 0x54u));  // 0014DAAB subss xmm1, [esp+0x54]
    W32(c.esp + 0x70u, c.edx);  // 0014DAB1 mov [esp+0x70], edx
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0014DAB5 movss xmm0, dword ptr [esp+0x70]
    c.xmm[0].f[0] = Sub(c.xmm[0].f[0], F(c.esp + 0x58u));  // 0014DABB subss xmm0, [esp+0x58]
    c.esp = c.esp + 0x10u;  // 0014DAC1 add esp, 0x10
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 0014DAC4 movss [esp+0x58], xmm2
    c.ecx = R32(c.esp + 0x58u);  // 0014DACA mov ecx, [esp+0x58]
    c.eax = c.esp;  // 0014DACE mov eax, esp
    W32(c.eax, c.ecx);  // 0014DAD0 mov [eax], ecx
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 0014DAD2 movss [esp+0x5C], xmm1
    c.edx = R32(c.esp + 0x5Cu);  // 0014DAD8 mov edx, [esp+0x5C]
    W32(c.eax + 0x4u, c.edx);  // 0014DADC mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0014DADF mov edx, [esp+0x1C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0014DAE3 movss [esp+0x60], xmm0
    c.ecx = R32(c.esp + 0x60u);  // 0014DAE9 mov ecx, [esp+0x60]
    Push(c, c.edx);  // 0014DAED push edx
    W32(c.eax + 0x8u, c.ecx);  // 0014DAEE mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x0014DAF7);  // 0014DAF1 call [0x00922B24]
    c.eax = c.esp + 0x68u;  // 0014DAF7 lea eax, [esp+0x68]
    Push(c, c.ebp);  // 0014DAFB push ebp
    Push(c, c.eax);  // 0014DAFC push eax
    CallAt(c, R32(0x922B20u), 0x0014DB03);  // 0014DAFD call [0x00922B20]
    c.ecx = R32(c.eax);  // 0014DB03 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014DB05 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0014DB08 mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 0014DB0B mov [esp+0x64], ecx
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 0014DB0F movss xmm2, dword ptr [esp+0x64]
    c.xmm[2].f[0] = Sub(c.xmm[2].f[0], F(c.esp + 0x4Cu));  // 0014DB15 subss xmm2, [esp+0x4C]
    W32(c.esp + 0x68u, c.edx);  // 0014DB1B mov [esp+0x68], edx
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 0014DB1F movss xmm1, dword ptr [esp+0x68]
    c.xmm[1].f[0] = Sub(c.xmm[1].f[0], F(c.esp + 0x50u));  // 0014DB25 subss xmm1, [esp+0x50]
    W32(c.esp + 0x6Cu, c.eax);  // 0014DB2B mov [esp+0x6C], eax
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 0014DB2F movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = Sub(c.xmm[0].f[0], F(c.esp + 0x54u));  // 0014DB35 subss xmm0, [esp+0x54]
    c.esp = c.esp + 0xCu;  // 0014DB3B add esp, 0x0C
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 0014DB3E movss [esp+0x58], xmm2
    c.edx = R32(c.esp + 0x58u);  // 0014DB44 mov edx, [esp+0x58]
    c.ecx = c.esp;  // 0014DB48 mov ecx, esp
    W32(c.ecx, c.edx);  // 0014DB4A mov [ecx], edx
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 0014DB4C movss [esp+0x5C], xmm1
    c.eax = R32(c.esp + 0x5Cu);  // 0014DB52 mov eax, [esp+0x5C]
    W32(c.ecx + 0x4u, c.eax);  // 0014DB56 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0014DB59 mov eax, [esp+0x20]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0014DB5D movss [esp+0x60], xmm0
    c.edx = R32(c.esp + 0x60u);  // 0014DB63 mov edx, [esp+0x60]
    Push(c, c.eax);  // 0014DB67 push eax
    W32(c.ecx + 0x8u, c.edx);  // 0014DB68 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0014DB71);  // 0014DB6B call [0x00922B24]
    c.ecx = c.esp + 0x68u;  // 0014DB71 lea ecx, [esp+0x68]
    Push(c, c.esi);  // 0014DB75 push esi
    Push(c, c.ecx);  // 0014DB76 push ecx
    CallAt(c, R32(0x922B20u), 0x0014DB7D);  // 0014DB77 call [0x00922B20]
    c.edx = R32(c.eax);  // 0014DB7D mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0014DB7F mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 0014DB82 mov [esp+0x64], edx
    c.edx = R32(c.eax + 0x8u);  // 0014DB86 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 0014DB89 movss xmm2, dword ptr [esp+0x64]
    c.xmm[2].f[0] = Add(c.xmm[2].f[0], F(c.esp + 0x40u));  // 0014DB8F addss xmm2, [esp+0x40]
    W32(c.esp + 0x68u, c.ecx);  // 0014DB95 mov [esp+0x68], ecx
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 0014DB99 movss xmm1, dword ptr [esp+0x68]
    c.xmm[1].f[0] = Add(c.xmm[1].f[0], F(c.esp + 0x44u));  // 0014DB9F addss xmm1, [esp+0x44]
    W32(c.esp + 0x6Cu, c.edx);  // 0014DBA5 mov [esp+0x6C], edx
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 0014DBA9 movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = Add(c.xmm[0].f[0], F(c.esp + 0x48u));  // 0014DBAF addss xmm0, [esp+0x48]
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 0014DBB5 movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 0014DBBB movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0014DBC1 movss [esp+0x6C], xmm0
    c.esp = c.esp + 0xCu;  // 0014DBC7 add esp, 0x0C
    c.ecx = R32(c.esp + 0x58u);  // 0014DBCA mov ecx, [esp+0x58]
    c.edx = R32(c.esp + 0x5Cu);  // 0014DBCE mov edx, [esp+0x5C]
    c.eax = c.esp;  // 0014DBD2 mov eax, esp
    W32(c.eax, c.ecx);  // 0014DBD4 mov [eax], ecx
    c.ecx = R32(c.esp + 0x60u);  // 0014DBD6 mov ecx, [esp+0x60]
    W32(c.eax + 0x4u, c.edx);  // 0014DBDA mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x24u);  // 0014DBDD mov edx, [esp+0x24]
    Push(c, c.edx);  // 0014DBE1 push edx
    W32(c.eax + 0x8u, c.ecx);  // 0014DBE2 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x0014DBEB);  // 0014DBE5 call [0x00922B24]
    // the first five into self's array 0x9ECCE58A, the last two into its array 0xB0996BDC (each made if missing),
    // the seventh's handle in self.hCC043125
    Push(c, c.esi);  // 0014DBEB push esi
    CallAt(c, 0x0011DB20, 0x0014DBF1);  // 0014DBEC call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 0014DBF1 add esp, 0x14
    if (c.eax == 0) {  // 0014DBF6 jnz 0x0014DBFD
        c.eax = 0x922E94u;  // 0014DBF8 mov eax, 0x922E94
    }
    Push(c, 0x9ECCE58Au);  // 0014DBFD push 0x9ECCE58A
    c.ecx = c.eax;  // 0014DC02 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014DC09);  // 0014DC04 call 0x0045CD50
    c.ebx = c.eax;  // 0014DC09 mov ebx, eax
    c.eax = R32(c.ebx + 0x8u);  // 0014DC0B mov eax, [ebx+0x08]
    if (int32_t(c.eax) == 0) {  // 0014DC10 jnbe 0x0014DC1D
        Push(c, 0x4u);  // 0014DC12 push 0x04
        Push(c, 0x1u);  // 0014DC14 push 0x01
        c.ecx = c.ebx;  // 0014DC16 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0014DC1D);  // 0014DC18 call 0x00015A90
    }
    c.ebx = R32(c.ebx);  // 0014DC1D mov ebx, [ebx]
    Push(c, c.esi);  // 0014DC1F push esi
    W32(c.ebx, c.edi);  // 0014DC20 mov [ebx], edi
    CallAt(c, 0x0011DB20, 0x0014DC27);  // 0014DC22 call 0x0011DB20
    c.ebx = 0u;  // 0014DC27 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0014DC29 add esp, 0x04
    if (c.eax == c.ebx) {  // 0014DC2E jnz 0x0014DC35
        c.eax = 0x922E94u;  // 0014DC30 mov eax, 0x922E94
    }
    Push(c, 0x9ECCE58Au);  // 0014DC35 push 0x9ECCE58A
    c.ecx = c.eax;  // 0014DC3A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014DC41);  // 0014DC3C call 0x0045CD50
    c.edi = c.eax;  // 0014DC41 mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x1u) {  // 0014DC47 jnbe 0x0014DC54
        Push(c, 0x5u);  // 0014DC49 push 0x05
        Push(c, 0x2u);  // 0014DC4B push 0x02
        c.ecx = c.edi;  // 0014DC4D mov ecx, edi
        CallAt(c, 0x00015A90, 0x0014DC54);  // 0014DC4F call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0014DC54 mov eax, [edi]
    c.eax = c.eax + 0x4u;  // 0014DC56 add eax, 0x04
    Push(c, c.esi);  // 0014DC59 push esi
    W32(c.eax, c.ebp);  // 0014DC5A mov [eax], ebp
    CallAt(c, 0x0011DB20, 0x0014DC61);  // 0014DC5C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014DC61 add esp, 0x04
    if (c.eax == c.ebx) {  // 0014DC66 jnz 0x0014DC6D
        c.eax = 0x922E94u;  // 0014DC68 mov eax, 0x922E94
    }
    Push(c, 0x9ECCE58Au);  // 0014DC6D push 0x9ECCE58A
    c.ecx = c.eax;  // 0014DC72 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014DC79);  // 0014DC74 call 0x0045CD50
    c.edi = c.eax;  // 0014DC79 mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x2u) {  // 0014DC7F jnbe 0x0014DC8C
        Push(c, 0x6u);  // 0014DC81 push 0x06
        Push(c, 0x3u);  // 0014DC83 push 0x03
        c.ecx = c.edi;  // 0014DC85 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0014DC8C);  // 0014DC87 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0014DC8C mov eax, [edi]
    c.ecx = R32(c.esp + 0x10u);  // 0014DC8E mov ecx, [esp+0x10]
    c.eax = c.eax + 0x8u;  // 0014DC92 add eax, 0x08
    Push(c, c.esi);  // 0014DC95 push esi
    W32(c.eax, c.ecx);  // 0014DC96 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x0014DC9D);  // 0014DC98 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014DC9D add esp, 0x04
    if (c.eax == c.ebx) {  // 0014DCA2 jnz 0x0014DCA9
        c.eax = 0x922E94u;  // 0014DCA4 mov eax, 0x922E94
    }
    Push(c, 0x9ECCE58Au);  // 0014DCA9 push 0x9ECCE58A
    c.ecx = c.eax;  // 0014DCAE mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014DCB5);  // 0014DCB0 call 0x0045CD50
    c.edi = c.eax;  // 0014DCB5 mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x3u) {  // 0014DCBB jnbe 0x0014DCC8
        Push(c, 0x7u);  // 0014DCBD push 0x07
        Push(c, 0x4u);  // 0014DCBF push 0x04
        c.ecx = c.edi;  // 0014DCC1 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0014DCC8);  // 0014DCC3 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0014DCC8 mov eax, [edi]
    c.edx = R32(c.esp + 0x14u);  // 0014DCCA mov edx, [esp+0x14]
    c.eax = c.eax + 0xCu;  // 0014DCCE add eax, 0x0C
    Push(c, c.esi);  // 0014DCD1 push esi
    W32(c.eax, c.edx);  // 0014DCD2 mov [eax], edx
    CallAt(c, 0x0011DB20, 0x0014DCD9);  // 0014DCD4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014DCD9 add esp, 0x04
    if (c.eax == c.ebx) {  // 0014DCDE jnz 0x0014DCE5
        c.eax = 0x922E94u;  // 0014DCE0 mov eax, 0x922E94
    }
    Push(c, 0x9ECCE58Au);  // 0014DCE5 push 0x9ECCE58A
    c.ecx = c.eax;  // 0014DCEA mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014DCF1);  // 0014DCEC call 0x0045CD50
    c.edi = c.eax;  // 0014DCF1 mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x4u) {  // 0014DCF7 jnbe 0x0014DD04
        Push(c, 0x8u);  // 0014DCF9 push 0x08
        Push(c, 0x5u);  // 0014DCFB push 0x05
        c.ecx = c.edi;  // 0014DCFD mov ecx, edi
        CallAt(c, 0x00015A90, 0x0014DD04);  // 0014DCFF call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0014DD04 mov eax, [edi]
    c.ebp = R32(c.esp + 0x18u);  // 0014DD06 mov ebp, [esp+0x18]
    c.eax = c.eax + 0x10u;  // 0014DD0A add eax, 0x10
    Push(c, c.esi);  // 0014DD0D push esi
    W32(c.eax, c.ebp);  // 0014DD0E mov [eax], ebp
    CallAt(c, 0x0011DB20, 0x0014DD15);  // 0014DD10 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014DD15 add esp, 0x04
    if (c.eax == c.ebx) {  // 0014DD1A jnz 0x0014DD21
        c.eax = 0x922E94u;  // 0014DD1C mov eax, 0x922E94
    }
    Push(c, 0xB0996BDCu);  // 0014DD21 push 0xB0996BDC
    c.ecx = c.eax;  // 0014DD26 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014DD2D);  // 0014DD28 call 0x0045CD50
    c.edi = c.eax;  // 0014DD2D mov edi, eax
    if (R32(c.edi + 0x8u) <= c.ebx) {  // 0014DD32 jnbe 0x0014DD3F
        Push(c, 0x4u);  // 0014DD34 push 0x04
        Push(c, 0x1u);  // 0014DD36 push 0x01
        c.ecx = c.edi;  // 0014DD38 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0014DD3F);  // 0014DD3A call 0x00015A90
    }
    c.edi = R32(c.edi);  // 0014DD3F mov edi, [edi]
    c.eax = R32(c.esp + 0x1Cu);  // 0014DD41 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 0014DD45 push esi
    W32(c.edi, c.eax);  // 0014DD46 mov [edi], eax
    CallAt(c, 0x0011DB20, 0x0014DD4D);  // 0014DD48 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014DD4D add esp, 0x04
    if (c.eax == c.ebx) {  // 0014DD52 jnz 0x0014DD59
        c.eax = 0x922E94u;  // 0014DD54 mov eax, 0x922E94
    }
    Push(c, 0xB0996BDCu);  // 0014DD59 push 0xB0996BDC
    c.ecx = c.eax;  // 0014DD5E mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014DD65);  // 0014DD60 call 0x0045CD50
    c.edi = c.eax;  // 0014DD65 mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x1u) {  // 0014DD6B jnbe 0x0014DD78
        Push(c, 0x5u);  // 0014DD6D push 0x05
        Push(c, 0x2u);  // 0014DD6F push 0x02
        c.ecx = c.edi;  // 0014DD71 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0014DD78);  // 0014DD73 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0014DD78 mov eax, [edi]
    c.ecx = R32(c.esp + 0x20u);  // 0014DD7A mov ecx, [esp+0x20]
    c.eax = c.eax + 0x4u;  // 0014DD7E add eax, 0x04
    Push(c, c.esi);  // 0014DD81 push esi
    W32(c.eax, c.ecx);  // 0014DD82 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x0014DD89);  // 0014DD84 call 0x0011DB20
    c.edi = c.eax;  // 0014DD89 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0014DD8B add esp, 0x04
    if (c.edi == c.ebx) {  // 0014DD90 jnz 0x0014DD97
        c.edi = 0x922E94u;  // 0014DD92 mov edi, 0x922E94
    }
    Push(c, 0xCC043125u);  // 0014DD97 push 0xCC043125
    c.ecx = c.edi;  // 0014DD9C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0014DDA3);  // 0014DD9E call 0x0011DB70
    if (c.eax == c.ebx) {  // 0014DDA5 jnz 0x0014DDB4
        Push(c, c.ebx);  // 0014DDA7 push ebx
        Push(c, 0xCC043125u);  // 0014DDA8 push 0xCC043125
        c.ecx = c.edi;  // 0014DDAD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0014DDB4);  // 0014DDAF call 0x0011EA10
    }
    W32(c.eax, c.ebp);  // 0014DDB4 mov [eax], ebp
    // every entity of array 0xB0996BDC, then of array 0x9ECCE58A, linked to self (an array missing is made empty;
    // an index past the count grows the array first)
    c.ebp = 0u;  // 0014DDB6 xor ebp, ebp
loc_0014DDB8:
    Push(c, c.esi);  // 0014DDB8 push esi
    CallAt(c, 0x0011DB20, 0x0014DDBE);  // 0014DDB9 call 0x0011DB20
    c.edi = c.eax;  // 0014DDBE mov edi, eax
    c.esp = c.esp + 0x4u;  // 0014DDC0 add esp, 0x04
    if (c.edi == c.ebx) {  // 0014DDC5 jnz 0x0014DDCC
        c.edi = 0x922E94u;  // 0014DDC7 mov edi, 0x922E94
    }
    Push(c, 0xB0996BDCu);  // 0014DDCC push 0xB0996BDC
    c.ecx = c.edi;  // 0014DDD1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0014DDD8);  // 0014DDD3 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0014DDDA jnz 0x0014DE10
        W32(c.esp + 0x4Cu, c.ebx);  // 0014DDDC mov [esp+0x4C], ebx
        W32(c.esp + 0x50u, c.ebx);  // 0014DDE0 mov [esp+0x50], ebx
        W32(c.esp + 0x54u, c.ebx);  // 0014DDE4 mov [esp+0x54], ebx
        c.edx = c.esp + 0x4Cu;  // 0014DDE8 lea edx, [esp+0x4C]
        Push(c, c.edx);  // 0014DDEC push edx
        Push(c, 0xB0996BDCu);  // 0014DDED push 0xB0996BDC
        c.ecx = c.edi;  // 0014DDF2 mov ecx, edi
        W32(c.esp + 0x74u, 0x7u);  // 0014DDF4 mov dword ptr [esp+0x74], 0x07
        CallAt(c, 0x0045CC80, 0x0014DE01);  // 0014DDFC call 0x0045CC80
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0014DE01 mov dword ptr [esp+0x6C], 0xFFFFFFFF
        c.esp = c.esp;  // 0014DE09 lea esp, [esp]
    }
    c.eax = R32(c.eax);  // 0014DE10 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 0014DE12 mov eax, [eax+0x08]
    c.ecx = 0u;  // 0014DE15 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 0014DE19 setl cl
    c.eax = c.ecx;  // 0014DE1C mov eax, ecx
    if (c.eax != c.ebx) {  // 0014DE20 jz 0x0014DEBD
        Push(c, c.esi);  // 0014DE26 push esi
        CallAt(c, 0x0011DB20, 0x0014DE2C);  // 0014DE27 call 0x0011DB20
        c.edi = c.eax;  // 0014DE2C mov edi, eax
        c.esp = c.esp + 0x4u;  // 0014DE2E add esp, 0x04
        if (c.edi == c.ebx) {  // 0014DE33 jnz 0x0014DE3A
            c.edi = 0x922E94u;  // 0014DE35 mov edi, 0x922E94
        }
        Push(c, 0xB0996BDCu);  // 0014DE3A push 0xB0996BDC
        c.ecx = c.edi;  // 0014DE3F mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0014DE46);  // 0014DE41 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0014DE48 jnz 0x0014DE77
            W32(c.esp + 0x40u, c.ebx);  // 0014DE4A mov [esp+0x40], ebx
            W32(c.esp + 0x44u, c.ebx);  // 0014DE4E mov [esp+0x44], ebx
            W32(c.esp + 0x48u, c.ebx);  // 0014DE52 mov [esp+0x48], ebx
            c.edx = c.esp + 0x40u;  // 0014DE56 lea edx, [esp+0x40]
            Push(c, c.edx);  // 0014DE5A push edx
            Push(c, 0xB0996BDCu);  // 0014DE5B push 0xB0996BDC
            c.ecx = c.edi;  // 0014DE60 mov ecx, edi
            W32(c.esp + 0x74u, 0x8u);  // 0014DE62 mov dword ptr [esp+0x74], 0x08
            CallAt(c, 0x0045CC80, 0x0014DE6F);  // 0014DE6A call 0x0045CC80
            W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0014DE6F mov dword ptr [esp+0x6C], 0xFFFFFFFF
        }
        c.edi = R32(c.eax);  // 0014DE77 mov edi, [eax]
        if (c.ebp < R32(c.edi + 0x8u)) {  // 0014DE7C jnb 0x0014DE96
            c.eax = R32(c.edi);  // 0014DE7E mov eax, [edi]
            c.eax = c.eax + c.ebp * 4;  // 0014DE80 lea eax, [eax+ebp*4]
            c.eax = R32(c.eax);  // 0014DE83 mov eax, [eax]
            Push(c, c.esi);  // 0014DE85 push esi
            Push(c, c.eax);  // 0014DE86 push eax
            CallAt(c, R32(0x9224FCu), 0x0014DE8D);  // 0014DE87 call [0x009224FC]
            c.esp = c.esp + 0x8u;  // 0014DE8D add esp, 0x08
            c.ebp = c.ebp + 1u;  // 0014DE90 inc ebp
            goto loc_0014DDB8;  // 0014DE91 jmp 0x0014DDB8
        }
        c.eax = c.ebp + 0x1u;  // 0014DE96 lea eax, [ebp+0x01]
        c.ecx = c.eax + 0x3u;  // 0014DE99 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0014DE9C push ecx
        Push(c, c.eax);  // 0014DE9D push eax
        c.ecx = c.edi;  // 0014DE9E mov ecx, edi
        CallAt(c, 0x00015A90, 0x0014DEA5);  // 0014DEA0 call 0x00015A90
        c.edx = R32(c.edi);  // 0014DEA5 mov edx, [edi]
        c.eax = c.edx + c.ebp * 4;  // 0014DEA7 lea eax, [edx+ebp*4]
        c.eax = R32(c.eax);  // 0014DEAA mov eax, [eax]
        Push(c, c.esi);  // 0014DEAC push esi
        Push(c, c.eax);  // 0014DEAD push eax
        CallAt(c, R32(0x9224FCu), 0x0014DEB4);  // 0014DEAE call [0x009224FC]
        c.esp = c.esp + 0x8u;  // 0014DEB4 add esp, 0x08
        c.ebp = c.ebp + 1u;  // 0014DEB7 inc ebp
        goto loc_0014DDB8;  // 0014DEB8 jmp 0x0014DDB8
    }
    c.ebp = 0u;  // 0014DEBD xor ebp, ebp
loc_0014DEC0:
    Push(c, c.esi);  // 0014DEC0 push esi
    CallAt(c, 0x0011DB20, 0x0014DEC6);  // 0014DEC1 call 0x0011DB20
    c.edi = c.eax;  // 0014DEC6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0014DEC8 add esp, 0x04
    if (c.edi == c.ebx) {  // 0014DECD jnz 0x0014DED4
        c.edi = 0x922E94u;  // 0014DECF mov edi, 0x922E94
    }
    Push(c, 0x9ECCE58Au);  // 0014DED4 push 0x9ECCE58A
    c.ecx = c.edi;  // 0014DED9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0014DEE0);  // 0014DEDB call 0x0011DB70
    if (c.eax == c.ebx) {  // 0014DEE2 jnz 0x0014DF11
        W32(c.esp + 0x4Cu, c.ebx);  // 0014DEE4 mov [esp+0x4C], ebx
        W32(c.esp + 0x50u, c.ebx);  // 0014DEE8 mov [esp+0x50], ebx
        W32(c.esp + 0x54u, c.ebx);  // 0014DEEC mov [esp+0x54], ebx
        c.ecx = c.esp + 0x4Cu;  // 0014DEF0 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 0014DEF4 push ecx
        Push(c, 0x9ECCE58Au);  // 0014DEF5 push 0x9ECCE58A
        c.ecx = c.edi;  // 0014DEFA mov ecx, edi
        W32(c.esp + 0x74u, 0x9u);  // 0014DEFC mov dword ptr [esp+0x74], 0x09
        CallAt(c, 0x0045CC80, 0x0014DF09);  // 0014DF04 call 0x0045CC80
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0014DF09 mov dword ptr [esp+0x6C], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 0014DF11 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 0014DF13 mov eax, [eax+0x08]
    c.edx = 0u;  // 0014DF16 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 0014DF1A setl dl
    c.eax = c.edx;  // 0014DF1D mov eax, edx
    if (c.eax != c.ebx) {  // 0014DF21 jz 0x0014DFBF
        Push(c, c.esi);  // 0014DF27 push esi
        CallAt(c, 0x0011DB20, 0x0014DF2D);  // 0014DF28 call 0x0011DB20
        c.edi = c.eax;  // 0014DF2D mov edi, eax
        c.esp = c.esp + 0x4u;  // 0014DF2F add esp, 0x04
        if (c.edi == c.ebx) {  // 0014DF34 jnz 0x0014DF3B
            c.edi = 0x922E94u;  // 0014DF36 mov edi, 0x922E94
        }
        Push(c, 0x9ECCE58Au);  // 0014DF3B push 0x9ECCE58A
        c.ecx = c.edi;  // 0014DF40 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0014DF47);  // 0014DF42 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0014DF49 jnz 0x0014DF78
            W32(c.esp + 0x40u, c.ebx);  // 0014DF4B mov [esp+0x40], ebx
            W32(c.esp + 0x44u, c.ebx);  // 0014DF4F mov [esp+0x44], ebx
            W32(c.esp + 0x48u, c.ebx);  // 0014DF53 mov [esp+0x48], ebx
            c.eax = c.esp + 0x40u;  // 0014DF57 lea eax, [esp+0x40]
            Push(c, c.eax);  // 0014DF5B push eax
            Push(c, 0x9ECCE58Au);  // 0014DF5C push 0x9ECCE58A
            c.ecx = c.edi;  // 0014DF61 mov ecx, edi
            W32(c.esp + 0x74u, 0xAu);  // 0014DF63 mov dword ptr [esp+0x74], 0x0A
            CallAt(c, 0x0045CC80, 0x0014DF70);  // 0014DF6B call 0x0045CC80
            W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0014DF70 mov dword ptr [esp+0x6C], 0xFFFFFFFF
        }
        c.edi = R32(c.eax);  // 0014DF78 mov edi, [eax]
        if (c.ebp < R32(c.edi + 0x8u)) {  // 0014DF7D jnb 0x0014DF97
            c.ecx = R32(c.edi);  // 0014DF7F mov ecx, [edi]
            c.eax = c.ecx + c.ebp * 4;  // 0014DF81 lea eax, [ecx+ebp*4]
            c.ecx = R32(c.eax);  // 0014DF84 mov ecx, [eax]
            Push(c, c.esi);  // 0014DF86 push esi
            Push(c, c.ecx);  // 0014DF87 push ecx
            CallAt(c, R32(0x9224FCu), 0x0014DF8E);  // 0014DF88 call [0x009224FC]
            c.esp = c.esp + 0x8u;  // 0014DF8E add esp, 0x08
            c.ebp = c.ebp + 1u;  // 0014DF91 inc ebp
            goto loc_0014DEC0;  // 0014DF92 jmp 0x0014DEC0
        }
        c.eax = c.ebp + 0x1u;  // 0014DF97 lea eax, [ebp+0x01]
        c.edx = c.eax + 0x3u;  // 0014DF9A lea edx, [eax+0x03]
        Push(c, c.edx);  // 0014DF9D push edx
        Push(c, c.eax);  // 0014DF9E push eax
        c.ecx = c.edi;  // 0014DF9F mov ecx, edi
        CallAt(c, 0x00015A90, 0x0014DFA6);  // 0014DFA1 call 0x00015A90
        c.eax = R32(c.edi);  // 0014DFA6 mov eax, [edi]
        c.ecx = R32(c.eax + c.ebp * 4);  // 0014DFA8 mov ecx, [eax+ebp*4]
        c.eax = c.eax + c.ebp * 4;  // 0014DFAB lea eax, [eax+ebp*4]
        Push(c, c.esi);  // 0014DFAE push esi
        Push(c, c.ecx);  // 0014DFAF push ecx
        CallAt(c, R32(0x9224FCu), 0x0014DFB6);  // 0014DFB0 call [0x009224FC]
        c.esp = c.esp + 0x8u;  // 0014DFB6 add esp, 0x08
        c.ebp = c.ebp + 1u;  // 0014DFB9 inc ebp
        goto loc_0014DEC0;  // 0014DFBA jmp 0x0014DEC0
    }
    // the thread 0x14CE80 (BroScr_DeleteArraysOnVehicleRemoved) started on self through a functor (vtable 0x7F4A28)
    c.eax = R32(0x922EE0u);  // 0014DFBF mov eax, [0x00922EE0]
    if (c.eax != c.ebx) {  // 0014DFC6 jz 0x0014DFCD
        c.eax = c.eax + 0x4u;  // 0014DFC8 add eax, 0x04
        goto loc_0014DFCF;  // 0014DFCB jmp 0x0014DFCF
    }
    c.eax = 0u;  // 0014DFCD xor eax, eax
loc_0014DFCF:
    c.edi = R32(c.eax);  // 0014DFCF mov edi, [eax]
    Push(c, 0x10u);  // 0014DFD1 push 0x10
    CallAt(c, R32(0x922928u), 0x0014DFD9);  // 0014DFD3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0014DFD9 add esp, 0x04
    if (c.eax != c.ebx) {  // 0014DFDE jz 0x0014DFF5
        W32(c.eax, 0x7F4A28u);  // 0014DFE0 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x14CE80u);  // 0014DFE6 mov dword ptr [eax+0x04], 0x14CE80
        W32(c.eax + 0x8u, c.edi);  // 0014DFED mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0014DFF0 mov [eax+0x0C], esi
        goto loc_0014DFF7;  // 0014DFF3 jmp 0x0014DFF7
    }
    c.eax = 0u;  // 0014DFF5 xor eax, eax
loc_0014DFF7:
    Push(c, c.ebx);  // 0014DFF7 push ebx
    Push(c, c.eax);  // 0014DFF8 push eax
    Push(c, c.edi);  // 0014DFF9 push edi
    Push(c, c.ebx);  // 0014DFFA push ebx
    Push(c, c.ebx);  // 0014DFFB push ebx
    Push(c, c.ebx);  // 0014DFFC push ebx
    CallAt(c, R32(0x92216Cu), 0x0014E003);  // 0014DFFD call [0x0092216C]
    // the SEH frame popped; eax, ecx and edx as the game leaves them
    c.ecx = R32(c.esp + 0x7Cu);  // 0014E003 mov ecx, [esp+0x7C]
    c.esp = c.esp + 0x18u;  // 0014E007 add esp, 0x18
    c.edi = Pop(c);  // 0014E00A pop edi
    c.esi = Pop(c);  // 0014E00B pop esi
    c.ebp = Pop(c);  // 0014E00C pop ebp
    W32(c.fs_base, c.ecx);  // 0014E00D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0014E014 pop ebx
    c.esp = c.esp + 0x60u;  // 0014E015 add esp, 0x60
    return Ret(c);  // 0014E018 ret
}
}  // namespace
}  // namespace

// the thread's entity (self) is the first stack argument; ecx is pushed as scratch
DECOMP_FUNC(0014D0A0) { decomp::BroScr_VehicleHealthThink(ctx); }

// ---- from eng_small3.cpp ----
// Small engine and game functions (a1, third batch): float helpers through the engine's function table, animation
// names, entity weapons and UI text tokens.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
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

// Float_CallAsBits: the float function at [0x9229dc] called on the argument, its x87 result returned as float bits in eax
void Float_CallAsBits(X86Context& c) {
    Push(c, c.ecx);  // 0011DA40 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0011DA41 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0011DA45 push eax
    CallAt(c, R32(0x9229DCu), 0x0011DA4C);  // 0011DA46 call [0x009229DC]
    FstpF(c, c.esp + 0x4u);  // 0011DA4C fstp [esp+0x04]
    c.eax = R32(c.esp + 0x4u);  // 0011DA50 mov eax, [esp+0x04]
    c.esp = c.esp + 0x8u;  // 0011DA54 add esp, 0x08
    return Ret(c);  // 0011DA57 ret
}

// Anim_GetFloatOrDefault: a float of the object in the second argument: looked up through 0x184230; when it names a value (not 0 or -1) the vector [0x922ac0] gives for it and its second component stored in the first argument, else the x87 result of [0x922d00] on the object stored there
void Anim_GetFloatOrDefault(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00184310 sub esp, 0x18
    Push(c, c.esi);  // 00184313 push esi
    c.esi = R32(c.esp + 0x24u);  // 00184314 mov esi, [esp+0x24]
    Push(c, c.ecx);  // 00184318 push ecx
    c.eax = c.esp;  // 00184319 mov eax, esp
    W32(c.eax, c.esi);  // 0018431B mov [eax], esi
    c.eax = c.esp + 0x28u;  // 0018431D lea eax, [esp+0x28]
    Push(c, c.eax);  // 00184321 push eax
    CallAt(c, 0x00184230, 0x00184327);  // 00184322 call 0x00184230
    c.eax = R32(c.esp + 0x2Cu);  // 00184327 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 0018432B add esp, 0x08
    if (c.eax == 0) goto loc_0018436D;  // 00184330 jz 0x0018436D
    if (c.eax == 0xFFFFFFFFu) goto loc_0018436D;  // 00184335 jz 0x0018436D
    Push(c, c.eax);  // 00184337 push eax
    c.ecx = c.esp + 0x14u;  // 00184338 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0018433C push ecx
    CallAt(c, R32(0x922AC0u), 0x00184343);  // 0018433D call [0x00922AC0]
    c.edx = R32(c.eax);  // 00184343 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00184345 mov ecx, [eax+0x04]
    W32(c.esp + 0xCu, c.edx);  // 00184348 mov [esp+0x0C], edx
    c.edx = R32(c.eax + 0x8u);  // 0018434C mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x28u);  // 0018434F mov eax, [esp+0x28]
    W32(c.esp + 0x10u, c.ecx);  // 00184353 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00184357 movss xmm0, dword ptr [esp+0x10]
    c.esp = c.esp + 0x8u;  // 0018435D add esp, 0x08
    W32(c.esp + 0xCu, c.edx);  // 00184360 mov [esp+0x0C], edx
    W32(c.eax, c.xmm[0].u[0]);  // 00184364 movss [eax], xmm0
    c.esi = Pop(c);  // 00184368 pop esi
    c.esp = c.esp + 0x18u;  // 00184369 add esp, 0x18
    return Ret(c);  // 0018436C ret
loc_0018436D:
    Push(c, c.esi);  // 0018436D push esi
    CallAt(c, R32(0x922D00u), 0x00184374);  // 0018436E call [0x00922D00]
    c.eax = R32(c.esp + 0x24u);  // 00184374 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00184378 add esp, 0x04
    FstpF(c, c.eax);  // 0018437B fstp [eax]
    c.esi = Pop(c);  // 0018437D pop esi
    c.esp = c.esp + 0x18u;  // 0018437E add esp, 0x18
    return Ret(c);  // 00184381 ret
}

// Anim_GetFloat_807116C4: the float named by the hash 0x807116c4 of the object in the second argument (through [0x922988]) stored in the first
void Anim_GetFloat_807116C4(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0018B540 mov eax, [esp+0x08]
    Push(c, 0x807116C4u);  // 0018B544 push 0x807116C4
    Push(c, c.eax);  // 0018B549 push eax
    CallAt(c, R32(0x922988u), 0x0018B550);  // 0018B54A call [0x00922988]
    c.eax = R32(c.esp + 0xCu);  // 0018B550 mov eax, [esp+0x0C]
    FstpF(c, c.eax);  // 0018B554 fstp [eax]
    c.esp = c.esp + 0x8u;  // 0018B556 add esp, 0x08
    return Ret(c);  // 0018B559 ret
}

// Anim_DrawDebugAxes: between [0x9224b0](5) and [0x9224b4](5): the object's float (through [0x922744]) and 0x184640 for it, then [0x9225dc] drawn with each of the four or six values of the second argument's frame, in the colours at +0x13c..+0x150 of [0x922efc], width 1
void Anim_DrawDebugAxes(X86Context& c) {
    Push(c, c.esi);  // 0018DF30 push esi
    Push(c, c.edi);  // 0018DF31 push edi
    Push(c, 0x5u);  // 0018DF32 push 0x05
    CallAt(c, R32(0x9224B0u), 0x0018DF3A);  // 0018DF34 call [0x009224B0]
    c.esi = R32(c.esp + 0x10u);  // 0018DF3A mov esi, [esp+0x10]
    Push(c, c.esi);  // 0018DF3E push esi
    CallAt(c, R32(0x922744u), 0x0018DF45);  // 0018DF3F call [0x00922744]
    FstpF(c, c.esp + 0x14u);  // 0018DF45 fstp [esp+0x14]
    c.eax = R32(c.esp + 0x14u);  // 0018DF49 mov eax, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 0018DF4D add esp, 0x08
    Push(c, c.eax);  // 0018DF50 push eax
    Push(c, c.ecx);  // 0018DF51 push ecx
    c.eax = c.esp;  // 0018DF52 mov eax, esp
    W32(c.eax, c.esi);  // 0018DF54 mov [eax], esi
    CallAt(c, 0x00184640, 0x0018DF5B);  // 0018DF56 call 0x00184640
    c.ecx = R32(0x922EFCu);  // 0018DF5B mov ecx, [0x00922EFC]
    c.edi = R32(c.esp + 0x30u);  // 0018DF61 mov edi, [esp+0x30]
    c.edx = R32(c.ecx + 0x140u);  // 0018DF65 mov edx, [ecx+0x140]
    c.eax = R32(c.esp + 0x18u);  // 0018DF6B mov eax, [esp+0x18]
    Push(c, 0x0u);  // 0018DF6F push 0x00
    Push(c, 0x3F800000u);  // 0018DF71 push 0x3F800000
    Push(c, c.edi);  // 0018DF76 push edi
    Push(c, c.edx);  // 0018DF77 push edx
    Push(c, c.eax);  // 0018DF78 push eax
    Push(c, c.esi);  // 0018DF79 push esi
    CallAt(c, R32(0x9225DCu), 0x0018DF80);  // 0018DF7A call [0x009225DC]
    c.ecx = R32(0x922EFCu);  // 0018DF80 mov ecx, [0x00922EFC]
    c.edx = R32(c.ecx + 0x13Cu);  // 0018DF86 mov edx, [ecx+0x13C]
    c.eax = R32(c.esp + 0x34u);  // 0018DF8C mov eax, [esp+0x34]
    Push(c, 0x0u);  // 0018DF90 push 0x00
    Push(c, 0x3F800000u);  // 0018DF92 push 0x3F800000
    Push(c, c.edi);  // 0018DF97 push edi
    Push(c, c.edx);  // 0018DF98 push edx
    Push(c, c.eax);  // 0018DF99 push eax
    Push(c, c.esi);  // 0018DF9A push esi
    CallAt(c, R32(0x9225DCu), 0x0018DFA1);  // 0018DF9B call [0x009225DC]
    c.ecx = R32(0x922EFCu);  // 0018DFA1 mov ecx, [0x00922EFC]
    c.edx = R32(c.ecx + 0x148u);  // 0018DFA7 mov edx, [ecx+0x148]
    c.eax = R32(c.esp + 0x54u);  // 0018DFAD mov eax, [esp+0x54]
    Push(c, 0x0u);  // 0018DFB1 push 0x00
    Push(c, 0x3F800000u);  // 0018DFB3 push 0x3F800000
    Push(c, c.edi);  // 0018DFB8 push edi
    Push(c, c.edx);  // 0018DFB9 push edx
    Push(c, c.eax);  // 0018DFBA push eax
    Push(c, c.esi);  // 0018DFBB push esi
    CallAt(c, R32(0x9225DCu), 0x0018DFC2);  // 0018DFBC call [0x009225DC]
    c.ecx = R32(0x922EFCu);  // 0018DFC2 mov ecx, [0x00922EFC]
    c.edx = R32(c.ecx + 0x144u);  // 0018DFC8 mov edx, [ecx+0x144]
    c.eax = R32(c.esp + 0x68u);  // 0018DFCE mov eax, [esp+0x68]
    c.esp = c.esp + 0x50u;  // 0018DFD2 add esp, 0x50
    Push(c, 0x0u);  // 0018DFD5 push 0x00
    Push(c, 0x3F800000u);  // 0018DFD7 push 0x3F800000
    Push(c, c.edi);  // 0018DFDC push edi
    Push(c, c.edx);  // 0018DFDD push edx
    Push(c, c.eax);  // 0018DFDE push eax
    Push(c, c.esi);  // 0018DFDF push esi
    CallAt(c, R32(0x9225DCu), 0x0018DFE6);  // 0018DFE0 call [0x009225DC]
    c.eax = R32(c.esp + 0x38u);  // 0018DFE6 mov eax, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 0018DFEA add esp, 0x18
    if (c.eax != 0) {  // 0018DFEF jz 0x0018E011
        c.ecx = R32(0x922EFCu);  // 0018DFF1 mov ecx, [0x00922EFC]
        c.edx = R32(c.ecx + 0x14Cu);  // 0018DFF7 mov edx, [ecx+0x14C]
        Push(c, 0x0u);  // 0018DFFD push 0x00
        Push(c, 0x3F800000u);  // 0018DFFF push 0x3F800000
        Push(c, c.edi);  // 0018E004 push edi
        Push(c, c.edx);  // 0018E005 push edx
        Push(c, c.eax);  // 0018E006 push eax
        Push(c, c.esi);  // 0018E007 push esi
        CallAt(c, R32(0x9225DCu), 0x0018E00E);  // 0018E008 call [0x009225DC]
        c.esp = c.esp + 0x18u;  // 0018E00E add esp, 0x18
    }
    c.eax = R32(c.esp + 0x24u);  // 0018E011 mov eax, [esp+0x24]
    if (c.eax != 0) {  // 0018E017 jz 0x0018E039
        c.ecx = R32(0x922EFCu);  // 0018E019 mov ecx, [0x00922EFC]
        c.edx = R32(c.ecx + 0x150u);  // 0018E01F mov edx, [ecx+0x150]
        Push(c, 0x0u);  // 0018E025 push 0x00
        Push(c, 0x3F800000u);  // 0018E027 push 0x3F800000
        Push(c, c.edi);  // 0018E02C push edi
        Push(c, c.edx);  // 0018E02D push edx
        Push(c, c.eax);  // 0018E02E push eax
        Push(c, c.esi);  // 0018E02F push esi
        CallAt(c, R32(0x9225DCu), 0x0018E036);  // 0018E030 call [0x009225DC]
        c.esp = c.esp + 0x18u;  // 0018E036 add esp, 0x18
    }
    Push(c, 0x5u);  // 0018E039 push 0x05
    CallAt(c, R32(0x9224B4u), 0x0018E041);  // 0018E03B call [0x009224B4]
    c.esp = c.esp + 0x4u;  // 0018E041 add esp, 0x04
    c.edi = Pop(c);  // 0018E044 pop edi
    c.esi = Pop(c);  // 0018E045 pop esi
    return Ret(c);  // 0018E046 ret
}

// G_EntityRefillWeaponAmmo: an entity handle (index low 12 bits below 0x540, serial above, table 0x97a968) to its entity; with a client (+0x23c), the weapon its name (the string the second argument points to, from its 7th character, through 0x292fe0 and 0x2acb00) names, readied (0x2b5690) and, when the weapon def (0x95f4d8 table) +0x590 is above the client's count for it (+0x110 by the def's +0x598), the difference added through 0x24e7a0 (with whether the client's weapon bit +0x3f0 is clear)
void G_EntityRefillWeaponAmmo(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FCDA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCDA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCDA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCE7F;  // 002FCDB0 jnl 0x002FCE7F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCDB6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCDBD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCE7F;  // 002FCDC2 jnz 0x002FCE7F
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCDC8 mov eax, [eax*8+0x97A968]
    ua = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 002FCDD1 mov [esp+0x04], eax
    if (ua == 0) goto loc_002FCE7F;  // 002FCDD5 jz 0x002FCE7F
    Push(c, c.ebp);  // 002FCDDB push ebp
    c.ebp = R32(c.eax + 0x23Cu);  // 002FCDDC mov ebp, [eax+0x23C]
    if (c.ebp == 0) goto loc_002FCE7E;  // 002FCDE4 jz 0x002FCE7E
    c.eax = R32(c.esp + 0xCu);  // 002FCDEA mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 002FCDEE mov eax, [eax]
    ua = c.eax;
    Push(c, c.esi);  // 002FCDF2 push esi
    if (ua == 0) goto loc_002FCE0F;  // 002FCDF3 jz 0x002FCE0F
    c.edx = c.eax + 0x6u;  // 002FCDF5 lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FCE0F;  // 002FCDFA jz 0x002FCE0F
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FCE0F;  // 002FCDFF jz 0x002FCE0F
    CallAt(c, 0x00292FE0, 0x002FCE06);  // 002FCE01 call 0x00292FE0
    c.esi = c.eax;  // 002FCE06 mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FCE0D);  // 002FCE08 call 0x002ACB00
    goto loc_002FCE11;  // 002FCE0D jmp 0x002FCE11
loc_002FCE0F:
    SetLow8(c.eax, 0u);  // 002FCE0F xor al, al
loc_002FCE11:
    Push(c, c.ebx);  // 002FCE11 push ebx
    c.ebx = (c.eax & 0xFF);  // 002FCE12 movzx ebx, al
    Push(c, c.edi);  // 002FCE15 push edi
    c.ecx = c.ebx;  // 002FCE16 mov ecx, ebx
    c.ecx = c.ecx & 0x1Fu;  // 002FCE18 and ecx, 0x1F
    c.edi = 0x1u;  // 002FCE1B mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 002FCE20 shl edi, cl
    c.ecx = c.ebx;  // 002FCE22 mov ecx, ebx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002FCE24 sar ecx, 0x05
    c.edi = c.edi & R32(c.ebp + c.ecx * 4 + 0x3F0u);  // 002FCE27 and edi, [ebp+ecx*4+0x3F0]
    c.edi = 0u - c.edi;  // 002FCE2E neg edi
    c.edi = (c.edi != 0u) ? 0xFFFFFFFFu : 0u;  // 002FCE30 sbb edi, edi (the carry of 002FCE2E neg edi)
    c.eax = c.ebx;  // 002FCE32 mov eax, ebx
    c.esi = c.ebp;  // 002FCE34 mov esi, ebp
    c.edi = 0u - c.edi;  // 002FCE36 neg edi
    CallAt(c, 0x002B5690, 0x002FCE3D);  // 002FCE38 call 0x002B5690
    c.edx = R32(0x95F4D8u);  // 002FCE3D mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ebx * 4);  // 002FCE43 mov eax, [edx+ebx*4]
    c.ecx = R32(c.eax + 0x598u);  // 002FCE46 mov ecx, [eax+0x598]
    c.esi = R32(c.esp + 0x14u);  // 002FCE4C mov esi, [esp+0x14]
    c.edx = R32(c.esi + 0x23Cu);  // 002FCE50 mov edx, [esi+0x23C]
    c.eax = R32(c.eax + 0x590u);  // 002FCE56 mov eax, [eax+0x590]
    c.eax = c.eax - R32(c.edx + c.ecx * 4 + 0x110u);  // 002FCE5C sub eax, [edx+ecx*4+0x110]
    if (int32_t(c.eax) > 0) {  // 002FCE65 jle 0x002FCE7B
        c.ecx = 0u;  // 002FCE67 xor ecx, ecx
        SetLow8(c.ecx, (c.edi == 0) ? 1u : 0u);  // 002FCE6B setz cl
        Push(c, c.ecx);  // 002FCE6E push ecx
        Push(c, c.eax);  // 002FCE6F push eax
        Push(c, c.ebx);  // 002FCE70 push ebx
        c.eax = c.esi;  // 002FCE71 mov eax, esi
        CallAt(c, 0x0024E7A0, 0x002FCE78);  // 002FCE73 call 0x0024E7A0
        c.esp = c.esp + 0xCu;  // 002FCE78 add esp, 0x0C
    }
    c.edi = Pop(c);  // 002FCE7B pop edi
    c.ebx = Pop(c);  // 002FCE7C pop ebx
    c.esi = Pop(c);  // 002FCE7D pop esi
loc_002FCE7E:
    c.ebp = Pop(c);  // 002FCE7E pop ebp
loc_002FCE7F:
    return Ret(c);  // 002FCE7F ret
}

// Anim_PickStanceAlias: one of three hashed stance names (0x70b89a4, 0x738b1a5, 0xc1165808) for the object in the first argument, starting from the one wanted (the second, or the object's own through [0x922dc0] when it is 0 or the default [0x922eb4]), the first one the object has (through [0x922714]) written to the third argument
void Anim_PickStanceAlias(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 001A1DD0 mov eax, [0x00922EB4]
    Push(c, c.esi);  // 001A1DD5 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A1DD6 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 001A1DDA push edi
    c.edi = R32(c.esp + 0x14u);  // 001A1DDB mov edi, [esp+0x14]
    if (c.edi != c.eax) {  // 001A1DE1 jz 0x001A1DE7
        if (c.edi != 0) goto loc_001A1DF3;  // 001A1DE5 jnz 0x001A1DF3
    }
    Push(c, c.esi);  // 001A1DE7 push esi
    CallAt(c, R32(0x922DC0u), 0x001A1DEE);  // 001A1DE8 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001A1DEE add esp, 0x04
    c.edi = c.eax;  // 001A1DF1 mov edi, eax
loc_001A1DF3:
    Push(c, c.ecx);  // 001A1DF3 push ecx
    c.eax = c.esp;  // 001A1DF4 mov eax, esp
    W32(c.eax, c.esi);  // 001A1DF6 mov [eax], esi
    c.eax = c.esp + 0x18u;  // 001A1DF8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001A1DFC push eax
    CallAt(c, 0x0019D3D0, 0x001A1E02);  // 001A1DFD call 0x0019D3D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001A1E02 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001A1E04 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_001A1EDA;  // 001A1E09 jnz 0x001A1EDA
    if (c.edi == 0x70B89A4u) goto loc_001A1EDA;  // 001A1E15 jz 0x001A1EDA
    if (c.edi != 0x738B1A5u) {  // 001A1E21 jz 0x001A1E7E
        if (c.edi != 0xC1165808u) goto loc_001A1EED;  // 001A1E29 jnz 0x001A1EED
        Push(c, c.edi);  // 001A1E2F push edi
        Push(c, c.esi);  // 001A1E30 push esi
        CallAt(c, R32(0x922714u), 0x001A1E37);  // 001A1E31 call [0x00922714]
        c.esp = c.esp + 0x8u;  // 001A1E37 add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_001A1F0E;  // 001A1E3C jnz 0x001A1F0E
        Push(c, 0x70B89A4u);  // 001A1E42 push 0x70B89A4
        Push(c, c.esi);  // 001A1E47 push esi
        CallAt(c, R32(0x922714u), 0x001A1E4E);  // 001A1E48 call [0x00922714]
        c.esp = c.esp + 0x8u;  // 001A1E4E add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_001A1EED;  // 001A1E53 jnz 0x001A1EED
        Push(c, 0x738B1A5u);  // 001A1E59 push 0x738B1A5
        Push(c, c.esi);  // 001A1E5E push esi
        CallAt(c, R32(0x922714u), 0x001A1E65);  // 001A1E5F call [0x00922714]
        c.esp = c.esp + 0x8u;  // 001A1E65 add esp, 0x08
        SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 001A1E68 neg al
        c.eax = ((c.eax & 0xFFu) != 0u) ? 0xFFFFFFFFu : 0u;  // 001A1E6A sbb eax, eax (the carry of 001A1E68 neg al)
        c.eax = c.eax & 0x4622599Du;  // 001A1E6C and eax, 0x4622599D
        c.eax = c.eax + c.edi;  // 001A1E71 add eax, edi
        c.ecx = c.eax;  // 001A1E73 mov ecx, eax
        c.eax = R32(c.esp + 0xCu);  // 001A1E75 mov eax, [esp+0x0C]
        W32(c.eax, c.ecx);  // 001A1E79 mov [eax], ecx
        c.edi = Pop(c);  // 001A1E7B pop edi
        c.esi = Pop(c);  // 001A1E7C pop esi
        return Ret(c);  // 001A1E7D ret
    }
    Push(c, 0x738B1A5u);  // 001A1E7E push 0x738B1A5
    Push(c, c.esi);  // 001A1E83 push esi
    CallAt(c, R32(0x922714u), 0x001A1E8A);  // 001A1E84 call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001A1E8A add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001A1E8F jz 0x001A1E9F
        c.eax = R32(c.esp + 0xCu);  // 001A1E91 mov eax, [esp+0x0C]
        c.ecx = 0x738B1A5u;  // 001A1E95 mov ecx, 0x738B1A5
        W32(c.eax, c.ecx);  // 001A1E9A mov [eax], ecx
        c.edi = Pop(c);  // 001A1E9C pop edi
        c.esi = Pop(c);  // 001A1E9D pop esi
        return Ret(c);  // 001A1E9E ret
    }
    Push(c, 0xC1165808u);  // 001A1E9F push 0xC1165808
    Push(c, c.esi);  // 001A1EA4 push esi
    CallAt(c, R32(0x922714u), 0x001A1EAB);  // 001A1EA5 call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001A1EAB add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001A1F0E;  // 001A1EB0 jnz 0x001A1F0E
    Push(c, 0x70B89A4u);  // 001A1EB2 push 0x70B89A4
    Push(c, c.esi);  // 001A1EB7 push esi
    CallAt(c, R32(0x922714u), 0x001A1EBE);  // 001A1EB8 call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001A1EBE add esp, 0x08
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 001A1EC1 neg al
    c.eax = ((c.eax & 0xFFu) != 0u) ? 0xFFFFFFFFu : 0u;  // 001A1EC3 sbb eax, eax (the carry of 001A1EC1 neg al)
    c.eax = c.eax & 0xFFD2D7FFu;  // 001A1EC5 and eax, 0xFFD2D7FF
    c.eax = c.eax + 0x738B1A5u;  // 001A1ECA add eax, 0x738B1A5
    c.ecx = c.eax;  // 001A1ECF mov ecx, eax
    c.eax = R32(c.esp + 0xCu);  // 001A1ED1 mov eax, [esp+0x0C]
    W32(c.eax, c.ecx);  // 001A1ED5 mov [eax], ecx
    c.edi = Pop(c);  // 001A1ED7 pop edi
    c.esi = Pop(c);  // 001A1ED8 pop esi
    return Ret(c);  // 001A1ED9 ret
loc_001A1EDA:
    Push(c, 0x70B89A4u);  // 001A1EDA push 0x70B89A4
    Push(c, c.esi);  // 001A1EDF push esi
    CallAt(c, R32(0x922714u), 0x001A1EE6);  // 001A1EE0 call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001A1EE6 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001A1EFB;  // 001A1EEB jz 0x001A1EFB
loc_001A1EED:
    c.eax = R32(c.esp + 0xCu);  // 001A1EED mov eax, [esp+0x0C]
    c.ecx = 0x70B89A4u;  // 001A1EF1 mov ecx, 0x70B89A4
    W32(c.eax, c.ecx);  // 001A1EF6 mov [eax], ecx
    c.edi = Pop(c);  // 001A1EF8 pop edi
    c.esi = Pop(c);  // 001A1EF9 pop esi
    return Ret(c);  // 001A1EFA ret
loc_001A1EFB:
    Push(c, 0xC1165808u);  // 001A1EFB push 0xC1165808
    Push(c, c.esi);  // 001A1F00 push esi
    CallAt(c, R32(0x922714u), 0x001A1F07);  // 001A1F01 call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001A1F07 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001A1F1C;  // 001A1F0C jz 0x001A1F1C
loc_001A1F0E:
    c.eax = R32(c.esp + 0xCu);  // 001A1F0E mov eax, [esp+0x0C]
    c.ecx = 0xC1165808u;  // 001A1F12 mov ecx, 0xC1165808
    W32(c.eax, c.ecx);  // 001A1F17 mov [eax], ecx
    c.edi = Pop(c);  // 001A1F19 pop edi
    c.esi = Pop(c);  // 001A1F1A pop esi
    return Ret(c);  // 001A1F1B ret
loc_001A1F1C:
    Push(c, 0x738B1A5u);  // 001A1F1C push 0x738B1A5
    Push(c, c.esi);  // 001A1F21 push esi
    CallAt(c, R32(0x922714u), 0x001A1F28);  // 001A1F22 call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001A1F28 add esp, 0x08
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 001A1F2B neg al
    c.edi = Pop(c);  // 001A1F2D pop edi
    c.esi = Pop(c);  // 001A1F2E pop esi
    c.eax = ((c.eax & 0xFFu) != 0u) ? 0xFFFFFFFFu : 0u;  // 001A1F2F sbb eax, eax (the carry of 001A1F2B neg al)
    c.eax = c.eax & 0x2D2801u;  // 001A1F31 and eax, 0x2D2801
    c.eax = c.eax + 0x70B89A4u;  // 001A1F36 add eax, 0x70B89A4
    c.ecx = c.eax;  // 001A1F3B mov ecx, eax
    c.eax = R32(c.esp + 0x4u);  // 001A1F3D mov eax, [esp+0x04]
    W32(c.eax, c.ecx);  // 001A1F41 mov [eax], ecx
    return Ret(c);  // 001A1F43 ret
}

// G_EntityGetClientFloat: an entity handle's client's value (0x1fab40 on its +0x3c0) on the x87 stack, or the constant at 0x83eafc for a bad handle or an entity without a client
void G_EntityGetClientFloat(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8DA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8DA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8DA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8DD5;  // 002F8DB0 jnl 0x002F8DD5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8DB2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8DB9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8DD5;  // 002F8DBE jnz 0x002F8DD5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8DC0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8DD5;  // 002F8DC9 jz 0x002F8DD5
    c.eax = R32(c.eax + 0x240u);  // 002F8DCB mov eax, [eax+0x240]
    if (c.eax != 0) goto loc_002F8DDC;  // 002F8DD3 jnz 0x002F8DDC
loc_002F8DD5:
    x87_push(c, double(F(0x83EAFCu)));  // 002F8DD5 fld [0x0083EAFC]
    return Ret(c);  // 002F8DDB ret
loc_002F8DDC:
    c.ecx = c.eax + 0x3C0u;  // 002F8DDC lea ecx, [eax+0x3C0]
    CallAt(c, 0x001FAB40, 0x002F8DE7);  // 002F8DE2 call 0x001FAB40
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002F8DE7 movss [esp+0x04], xmm0
    x87_push(c, double(F(c.esp + 0x4u)));  // 002F8DED fld [esp+0x04]
    return Ret(c);  // 002F8DF1 ret
}

// UITextBase_UpdateWave: the text element's update (0x315e70) and, with flag 8 at +0x5c, its wave advanced: the phase (+0x14 block +4) plus the time given and the offset (+8) set to sin(phase / period(+0xc) * [0x83edac]) * [0x83eb24]
void UITextBase_UpdateWave(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00321280 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00321284 push esi
    Push(c, c.eax);  // 00321285 push eax
    c.esi = c.ecx;  // 00321286 mov esi, ecx
    CallAt(c, 0x00315E70, 0x0032128D);  // 00321288 call 0x00315E70
    if ((uint32_t(R8(c.esi + 0x5Cu)) & 0x8u) != 0) {  // 00321291 jz 0x003212C4
        c.eax = R32(c.esi + 0x14u);  // 00321293 mov eax, [esi+0x14]
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 00321296 movss xmm0, dword ptr [esp+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x4u);  // 0032129C addss xmm0, [eax+0x04]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003212A1 movss [esp+0x08], xmm0
        x87_push(c, double(F(c.esp + 0x8u)));  // 003212A7 fld [esp+0x08]
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 003212AB movss [eax+0x04], xmm0
        { uint32_t ea = (uint32_t)(c.eax + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 003212B0 fdiv [eax+0x0C]
        { uint32_t ea = (uint32_t)(0x83EDACu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003212B3 fmul [0x0083EDAC]
        { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 003212B9 fsin
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003212BB fmul [0x0083EB24]
        FstpF(c, c.eax + 0x8u);  // 003212C1 fstp [eax+0x08]
    }
    c.esi = Pop(c);  // 003212C4 pop esi
    return Ret(c, 0x4);  // 003212C5 ret 0x04
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(0011DA40) { Float_CallAsBits(ctx); }
DECOMP_FUNC(00184310) { Anim_GetFloatOrDefault(ctx); }
DECOMP_FUNC(0018B540) { Anim_GetFloat_807116C4(ctx); }
DECOMP_FUNC(0018DF30) { Anim_DrawDebugAxes(ctx); }
DECOMP_FUNC(001A1DD0) { Anim_PickStanceAlias(ctx); }
DECOMP_FUNC(002F8DA0) { G_EntityGetClientFloat(ctx); }
DECOMP_FUNC(002FCDA0) { G_EntityRefillWeaponAmmo(ctx); }
DECOMP_FUNC(00321280) { UITextBase_UpdateWave(ctx); }

// ---- from fe_small.cpp ----
// Small methods of the front end's and the HUD's C++ objects (elements, texts, menu items, menus, dialogs, HUD
// components): getters and setters of single fields, the forwarding of a call to an owned object's vtable, alignment
// and focus setters, and a few wrappers that pass their arguments on.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction: every register the game's code sets is set the same way, pushes land where the
// game's do, calls are made at the game's stack depth with its return addresses, and tail jumps stay tail jumps (the
// callee returns straight to the caller). The objects are thiscall (ecx); a few of the game's helpers take the object
// in esi, eax or edi.
namespace decomp {
namespace {

uint32_t R32_fe_small(uint32_t a) { return kernel::R32(a); }
void W32_fe_small(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8_fe_small(uint32_t a) { return kernel::G<uint8_t>(a); }
void W8_fe_small(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }
float RF(uint32_t a) { return kernel::G<float>(a); }
void SetLow8_fe_small(uint32_t& r, uint8_t v) { r = (r & 0xFFFFFF00u) | v; }

void Push_fe_small(X86Context& c, uint32_t v) {
    c.esp -= 4;
    W32_fe_small(c.esp, v);
}
uint32_t Pop_fe_small(X86Context& c) {
    const uint32_t v = R32_fe_small(c.esp);
    c.esp += 4;
    return v;
}

// a call: the return address pushed, the function run; esp as the callee leaves it
void CallAt_fe_small(X86Context& c, uint32_t fn, uint32_t ret) {
    Push_fe_small(c, ret);
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, fn);
}

// a tail jump: the function run on the caller's return address (it returns straight to the caller)
void Jump_fe_small(X86Context& c, uint32_t fn) {
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, fn);
}

// movss from memory: the low lane loaded, the others cleared
void LoadSS_fe_small(X86Context& c, int x, uint32_t a) {
    c.xmm[x].u[0] = R32_fe_small(a);
    c.xmm[x].u[1] = c.xmm[x].u[2] = c.xmm[x].u[3] = 0;
}

// comiss a, b: true when a > b (ordered), as jbe falls through
bool Above(float a, float b) { return !(a != a || b != b) && a > b; }
// true when a < b or unordered (jb taken)
bool BelowOrUnordered(float a, float b) { return a != a || b != b || a < b; }

// a word field in eax
void GetWordField(X86Context& c, uint32_t off) {
    c.eax = R32_fe_small(c.ecx + off);
    c.esp += 4;
}

// a byte field in al
void GetByteField(X86Context& c, uint32_t off) {
    SetLow8_fe_small(c.eax, R8_fe_small(c.ecx + off));
    c.esp += 4;
}

// a byte field set from the argument's low byte (al; ret 4)
void SetByteField(X86Context& c, uint32_t off) {
    SetLow8_fe_small(c.eax, R8_fe_small(c.esp + 4));
    W8_fe_small(c.ecx + off, uint8_t(c.eax));
    c.esp += 8;
}

// UIMenuItem_Forward: the item's element (+0x10) gets the call, its vtable slot by a tail jump
void UIMenuItem_Forward(X86Context& c, uint32_t slot) {
    c.ecx = R32_fe_small(c.ecx + 0x10);
    c.eax = R32_fe_small(c.ecx);
    Jump_fe_small(c, R32_fe_small(c.eax + slot));
}

// UIMenuItem_SetVisible (on): the byte +0x14 set, then vtable +0x94 (ret 4)
void UIMenuItem_SetByteAndRefresh(X86Context& c, uint32_t off, uint32_t ret) {
    SetLow8_fe_small(c.eax, R8_fe_small(c.esp + 4));
    c.edx = R32_fe_small(c.ecx);
    W8_fe_small(c.ecx + off, uint8_t(c.eax));
    CallAt_fe_small(c, R32_fe_small(c.edx + 0x94), ret);
    c.esp += 8;
}

// UIMenuItem_GetBounds (out): the element (+0x10)'s vtable +0xb4 with out; eax out (ret 4)
void UIMenuItem_GetBounds(X86Context& c) {
    c.ecx = R32_fe_small(c.ecx + 0x10);
    c.eax = R32_fe_small(c.ecx);
    Push_fe_small(c, c.esi);
    c.esi = R32_fe_small(c.esp + 8);
    Push_fe_small(c, c.esi);
    CallAt_fe_small(c, R32_fe_small(c.eax + 0xB4), 0x00011E41);
    c.eax = c.esi;
    c.esi = Pop_fe_small(c);
    c.esp += 8;
}

// vtable +0x40 called (on the caller's argument; ret 4)
void UIMenuItem_Call40(X86Context& c) {
    c.eax = R32_fe_small(c.ecx);
    CallAt_fe_small(c, R32_fe_small(c.eax + 0x40), 0x00011EE5);
    c.esp += 8;
}

// HudCompHint_SetVisible (on, time): the hint's element (+8, edi) shown or hidden (0x3216e0: bl on, xmm0 time)
void HudCompHint_SetVisible(X86Context& c) {
    Push_fe_small(c, c.edi);
    c.edi = R32_fe_small(c.ecx + 8);
    if (c.edi != 0) {
        LoadSS_fe_small(c, 0, c.esp + 0xC);
        Push_fe_small(c, c.ebx);
        SetLow8_fe_small(c.ebx, R8_fe_small(c.esp + 0xC));
        CallAt_fe_small(c, 0x003216E0, 0x00012138);
        c.ebx = Pop_fe_small(c);
    }
    c.edi = Pop_fe_small(c);
    c.esp += 0xC;
}

// DifficultyMenu's call of 0x32d800 (eax the argument, esi the menu; ret 4)
void DifficultyMenu_Call(X86Context& c) {
    c.eax = R32_fe_small(c.esp + 4);
    Push_fe_small(c, c.esi);
    c.esi = c.ecx;
    CallAt_fe_small(c, 0x0032D800, 0x00012F1C);
    c.esi = Pop_fe_small(c);
    c.esp += 8;
}

// HandleTable256_CopyNext (dst): dst's +0xc set to this one's
void HandleTable_CopyC(X86Context& c) {
    c.eax = R32_fe_small(c.ecx + 0xC);
    c.ecx = R32_fe_small(c.esp + 4);
    W32_fe_small(c.ecx + 0xC, c.eax);
    c.esp += 8;
}

// the script string +0xc of the argument set from this one's (ScriptString_Copy; ret 4)
void HandleTable_CopyString(X86Context& c) {
    c.ecx += 0xC;
    Push_fe_small(c, c.ecx);
    c.ecx = R32_fe_small(c.esp + 8);
    c.ecx += 0xC;
    CallAt_fe_small(c, 0x0011D600, 0x00014B80);
    c.esp += 8;
}

// ---- 0x300000: HUD elements, menus and dialogs ----

// NameMap_Insert: 0x2d5ad0 with the map 0x95f4e0 in eax (a tail jump)
void NameMap_InsertGlobal(X86Context& c) {
    c.eax = R32_fe_small(0x0095F4E0);
    Jump_fe_small(c, 0x002D5AD0);
}

// HudElem_SetShaderTimer (a0..a4): 0x302fb0 with (0, a1, a2, a3, a4), ecx a0
void HudElem_SetShaderTimer(X86Context& c) {
    c.eax = R32_fe_small(c.esp + 0x14);
    c.ecx = R32_fe_small(c.esp + 0x10);
    c.edx = R32_fe_small(c.esp + 0x0C);
    Push_fe_small(c, c.eax);
    c.eax = R32_fe_small(c.esp + 0x0C);
    Push_fe_small(c, c.ecx);
    c.ecx = R32_fe_small(c.esp + 0x0C);
    Push_fe_small(c, c.edx);
    Push_fe_small(c, c.eax);
    Push_fe_small(c, 0);
    CallAt_fe_small(c, 0x00302FB0, 0x003039FF);
    c.esp += 0x14;
    c.esp += 4;
}

// HudElem_SetText (a0..a3): 0x268e60 with (a0, s, s, a2, a3, a1, 0, 0x17), s the string table's (+8 of 0x95f534),
// with 0x98600c holding 0x986010 for the call
void HudElem_SetTextFromTable(X86Context& c) {
    c.eax = R32_fe_small(0x00986010);
    c.ecx = R32_fe_small(0x0095F534);
    c.edx = R32_fe_small(c.esp + 8);
    Push_fe_small(c, 0x17);
    Push_fe_small(c, 0);
    Push_fe_small(c, c.edx);
    c.edx = R32_fe_small(c.esp + 0x18);
    W32_fe_small(0x0098600C, c.eax);
    c.eax = R32_fe_small(c.ecx + 8);
    c.ecx = R32_fe_small(c.esp + 0x1C);
    Push_fe_small(c, c.ecx);
    Push_fe_small(c, c.edx);
    Push_fe_small(c, c.eax);
    Push_fe_small(c, c.eax);
    c.eax = R32_fe_small(c.esp + 0x20);
    Push_fe_small(c, c.eax);
    CallAt_fe_small(c, 0x00268E60, 0x00307002);
    c.esp += 0x20;
    W32_fe_small(0x0098600C, 0);
    c.esp += 4;
}

// the two texts of a split play time (esi +0x40, +0x44) set to the empty string 0x82dfeb (their vtable +0x78)
void FE_ClearSplitTimes(X86Context& c) {
    c.ecx = R32_fe_small(c.esi + 0x40);
    c.eax = R32_fe_small(c.ecx);
    Push_fe_small(c, 0x0082DFEB);
    CallAt_fe_small(c, R32_fe_small(c.eax + 0x78), 0x0030CFBD);
    c.ecx = R32_fe_small(c.esi + 0x44);
    c.edx = R32_fe_small(c.ecx);
    Push_fe_small(c, 0x0082DFEB);
    CallAt_fe_small(c, R32_fe_small(c.edx + 0x78), 0x0030CFCA);
    c.esp += 4;
}

// an empty method
void Nop(X86Context& c) { c.esp += 4; }

// UIMenu_SetSelectable (on, arg): the byte +0x15 set, vtable +0x94, then when it is set vtable +0x98 with arg (ret 8)
void UIMenu_SetActive(X86Context& c) {
    SetLow8_fe_small(c.eax, R8_fe_small(c.esp + 4));
    Push_fe_small(c, c.esi);
    c.esi = c.ecx;
    c.edx = R32_fe_small(c.esi);
    W8_fe_small(c.esi + 0x15, uint8_t(c.eax));
    CallAt_fe_small(c, R32_fe_small(c.edx + 0x94), 0x0030F0C2);
    SetLow8_fe_small(c.eax, R8_fe_small(c.esi + 0x15));
    if (uint8_t(c.eax) != 0) {
        c.ecx = R32_fe_small(c.esp + 0xC);
        c.eax = R32_fe_small(c.esi);
        Push_fe_small(c, c.ecx);
        c.ecx = c.esi;
        CallAt_fe_small(c, R32_fe_small(c.eax + 0x98), 0x0030F0D8);
    }
    c.esi = Pop_fe_small(c);
    c.esp += 0xC;
}

// HudManager_UpdateFade: when +0x60 is above 0x83eb34 and there is a component at +0x3c, its vtable +0x3c (a tail jump)
void HudManager_UpdateFade(X86Context& c) {
    LoadSS_fe_small(c, 0, c.ecx + 0x60);
    if (Above(c.xmm[0].f[0], RF(0x0083EB34))) {
        c.eax = R32_fe_small(c.ecx + 0x3C);
        if (c.eax != 0) {
            c.ecx = c.eax;
            c.eax = R32_fe_small(c.ecx);
            Jump_fe_small(c, R32_fe_small(c.eax + 0x3C));
            return;
        }
    }
    c.esp += 4;
}

// InGameScreens_UpdateCurrent: the current screen (+0xc, an index into +4)'s vtable +0x28 by a tail jump, when >= 0
void InGameScreens_UpdateCurrent(X86Context& c) {
    c.eax = R32_fe_small(c.ecx + 0xC);
    if (int32_t(c.eax) >= 0) {
        c.ecx = R32_fe_small(c.ecx + 4);
        c.ecx = R32_fe_small(c.ecx + c.eax * 4);
        c.edx = R32_fe_small(c.ecx);
        Jump_fe_small(c, R32_fe_small(c.edx + 0x28));
        return;
    }
    c.esp += 4;
}

// a menu's direction input (?, dir): when bit 7 of +0x2a is set and dir is 4, 8, 0x10 or 0x20, the direction is kept
// (+0x32) and the repeat delay +0x1c set from 0x83066c (ret 8)
void Menu_SetDirection(X86Context& c) {
    c.eax = uint32_t(R8_fe_small(c.ecx + 0x2A)) >> 7;
    if ((c.eax & 1) != 0) {
        c.eax = R32_fe_small(c.esp + 8);
        if (c.eax == 4 || c.eax == 8 || c.eax == 0x10 || c.eax == 0x20) {
            LoadSS_fe_small(c, 0, 0x0083066C);
            W8_fe_small(c.ecx + 0x32, uint8_t(c.eax));
            W32_fe_small(c.ecx + 0x1C, c.xmm[0].u[0]);
        }
    }
    c.esp += 0xC;
}

// the same, with the time 0x8ddaa8 stored at off first
void Menu_SetDirectionTimed(X86Context& c, uint32_t off) {
    LoadSS_fe_small(c, 0, 0x008DDAA8);
    c.eax = R8_fe_small(c.ecx + 0x2A);
    W32_fe_small(c.ecx + off, c.xmm[0].u[0]);
    c.eax >>= 7;
    if ((c.eax & 1) != 0) {
        c.eax = R32_fe_small(c.esp + 8);
        if (c.eax == 4 || c.eax == 8 || c.eax == 0x10 || c.eax == 0x20) {
            LoadSS_fe_small(c, 0, 0x0083066C);
            W8_fe_small(c.ecx + 0x32, uint8_t(c.eax));
            W32_fe_small(c.ecx + 0x1C, c.xmm[0].u[0]);
        }
    }
    c.esp += 0xC;
}

// GameplayMenu's: only when it has a list (+0x38)
void GameplayMenu_SetDirection(X86Context& c) {
    c.eax = R32_fe_small(c.ecx + 0x38);
    if (c.eax != 0) {
        Menu_SetDirectionTimed(c, 0x40);
        return;
    }
    c.esp += 0xC;
}

// a word (a1) with its top byte replaced by a2's low byte, stored to a0 (the word built in a1's slot; ret 0xc)
void PackWordTopByte(X86Context& c) {
    c.eax = R32_fe_small(c.esp + 8);
    SetLow8_fe_small(c.ecx, R8_fe_small(c.esp + 0xC));
    W32_fe_small(c.esp + 8, c.eax);
    c.eax = R32_fe_small(c.esp + 4);
    W8_fe_small(c.esp + 0xB, uint8_t(c.ecx));
    c.edx = R32_fe_small(c.esp + 8);
    W32_fe_small(c.eax, c.edx);
    c.esp += 0x10;
}

// UI_SetFont (font; esi the text): with a font object (+0x30) whose +0xc is not negative, its vtable +0x10 gets the
// font, +0x4e is set and the text (+0x2c) gets it too when its kind (+0xc) is 7; else +0x4e is cleared and the text
// gets it by a tail jump
void UI_SetFont(X86Context& c) {
    c.ecx = R32_fe_small(c.esi + 0x30);
    if (c.ecx != 0) {
        c.eax = R32_fe_small(c.ecx + 0xC);
        if (int32_t(c.eax) >= 0) {
            c.eax = R32_fe_small(c.ecx);
            Push_fe_small(c, c.edi);
            c.edi = R32_fe_small(c.esp + 8);
            Push_fe_small(c, c.edi);
            CallAt_fe_small(c, R32_fe_small(c.eax + 0x10), 0x00315539);
            c.ecx = R32_fe_small(c.esi + 0x2C);
            W8_fe_small(c.esi + 0x4E, 1);
            if (R32_fe_small(c.ecx + 0xC) == 7) {
                c.edx = R32_fe_small(c.ecx);
                Push_fe_small(c, c.edi);
                CallAt_fe_small(c, R32_fe_small(c.edx + 0x10), 0x0031554C);
            }
            c.edi = Pop_fe_small(c);
            c.esp += 8;
            return;
        }
    }
    c.ecx = R32_fe_small(c.esi + 0x2C);
    W8_fe_small(c.esi + 0x4E, 0);
    c.eax = R32_fe_small(c.ecx);
    Jump_fe_small(c, R32_fe_small(c.eax + 0x10));
}

// a HUD component's parts (the offsets in turn) shown or hidden by 0x3166a0 (edx the part, al on, xmm0 the time from
// xmm3; ret 8)
void HudComp_ShowParts(X86Context& c, std::initializer_list<uint32_t> offs, std::initializer_list<uint32_t> rets) {
    LoadSS_fe_small(c, 3, c.esp + 8);
    Push_fe_small(c, c.ebx);
    SetLow8_fe_small(c.ebx, R8_fe_small(c.esp + 8));
    Push_fe_small(c, c.esi);
    c.esi = c.ecx;
    const uint32_t* r = rets.begin();
    bool first = true;
    for (uint32_t off : offs) {
        c.edx = R32_fe_small(c.esi + off);
        SetLow8_fe_small(c.eax, uint8_t(c.ebx));
        if (first) c.xmm[0] = c.xmm[3];
        first = false;
        CallAt_fe_small(c, 0x003166A0, *r++);
    }
    c.esi = Pop_fe_small(c);
    c.ebx = Pop_fe_small(c);
    c.esp += 0xC;
}

// HudCompTankHealth_SetVisible (on, time): its bar (+0xc) shown or hidden by 0x3166a0, then its icon (+8) faded by
// vtable +0x5c (0.405, 0.54; a tail jump on the caller's argument slots) when shown, else its alpha set to 0.54
// (vtable +0x60)
void HudCompTankHealth_SetVisible(X86Context& c) {
    LoadSS_fe_small(c, 0, c.esp + 8);
    Push_fe_small(c, c.ebx);
    SetLow8_fe_small(c.ebx, R8_fe_small(c.esp + 8));
    Push_fe_small(c, c.esi);
    c.esi = c.ecx;
    c.edx = R32_fe_small(c.esi + 0xC);
    SetLow8_fe_small(c.eax, uint8_t(c.ebx));
    CallAt_fe_small(c, 0x003166A0, 0x00318AF8);
    const bool on = uint8_t(c.ebx) != 0;
    c.ecx = R32_fe_small(c.esi + 8);
    if (on) {
        c.eax = R32_fe_small(c.ecx);
        c.esi = Pop_fe_small(c);
        c.ebx = Pop_fe_small(c);
        W32_fe_small(c.esp + 8, 0x3F0A3D71);
        W32_fe_small(c.esp + 4, 0x3ECF5C2A);
        Jump_fe_small(c, R32_fe_small(c.eax + 0x5C));
        return;
    }
    c.edx = R32_fe_small(c.ecx);
    Push_fe_small(c, 0x3F0A3D71);
    CallAt_fe_small(c, R32_fe_small(c.edx + 0x60), 0x00318B20);
    c.esi = Pop_fe_small(c);
    c.ebx = Pop_fe_small(c);
    c.esp += 0xC;
}

// HudCompTankShells_Setup (menu): its three elements found by name (0x321650, eax the menu) into +8, +0xc, +0x10,
// and +0x14 the second's vtable +0xb0 (on the x87 stack, stored as a float) (ret 4)
void HudCompTankShells_Setup(X86Context& c) {
    Push_fe_small(c, c.esi);
    Push_fe_small(c, c.edi);
    c.edi = R32_fe_small(c.esp + 0xC);
    Push_fe_small(c, 0x0082DDCC);
    c.eax = c.edi;
    c.esi = c.ecx;
    CallAt_fe_small(c, 0x00321650, 0x003242F4);
    W32_fe_small(c.esi + 8, c.eax);
    Push_fe_small(c, 0x0082DDBC);
    c.eax = c.edi;
    CallAt_fe_small(c, 0x00321650, 0x00324303);
    W32_fe_small(c.esi + 0xC, c.eax);
    Push_fe_small(c, 0x0082DDB4);
    c.eax = c.edi;
    CallAt_fe_small(c, 0x00321650, 0x00324312);
    c.ecx = R32_fe_small(c.esi + 0xC);
    W32_fe_small(c.esi + 0x10, c.eax);
    c.eax = R32_fe_small(c.ecx);
    CallAt_fe_small(c, R32_fe_small(c.eax + 0xB0), 0x00324320);
    kernel::G<float>(c.esi + 0x14) = float(c.st[c.top]);
    x87_pop(c);
    c.edi = Pop_fe_small(c);
    c.esi = Pop_fe_small(c);
    c.esp += 8;
}

// PauseMenu_Select (i): when the HUD's fade (+0x40 of 0x95f900's +0x1c) is at least 0x83eafc and i is below the
// count (+0x34), the handler +0x38[i] runs (eax i) and, when it returns true, the pause menu closes (0x31f6e0, eax
// 0x95f900) (ret 4)
void PauseMenu_Select(X86Context& c) {
    c.eax = R32_fe_small(0x0095F900);
    c.edx = R32_fe_small(c.eax + 0x1C);
    LoadSS_fe_small(c, 0, c.edx + 0x40);
    if (!BelowOrUnordered(c.xmm[0].f[0], RF(0x0083EAFC))) {
        c.eax = R32_fe_small(c.esp + 4);
        if (int32_t(c.eax) < int32_t(R32_fe_small(c.ecx + 0x34))) {
            CallAt_fe_small(c, R32_fe_small(c.ecx + c.eax * 4 + 0x38), 0x00329FC3);
            if (uint8_t(c.eax) != 0) {
                c.eax = R32_fe_small(0x0095F900);
                CallAt_fe_small(c, 0x0031F6E0, 0x00329FD1);
            }
        }
    }
    c.esp += 8;
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00011C00) { UIMenuItem_Forward(ctx, 0x3C); }
DECOMP_FUNC(00011C10) { UIMenuItem_Forward(ctx, 0x04); }
DECOMP_FUNC(00011C40) { GetByteField(ctx, 0x16); }
DECOMP_FUNC(00011C60) { UIMenuItem_Forward(ctx, 0x7C); }
DECOMP_FUNC(00011C70) { UIMenuItem_Forward(ctx, 0x6C); }
DECOMP_FUNC(00011CC0) { UIMenuItem_Forward(ctx, 0x78); }
DECOMP_FUNC(00011D30) { UIMenuItem_Forward(ctx, 0x54); }
DECOMP_FUNC(00011D60) { UIMenuItem_SetByteAndRefresh(ctx, 0x14, 0x00011D6F); }
DECOMP_FUNC(00011D80) { UIMenuItem_Forward(ctx, 0x60); }
DECOMP_FUNC(00011DD0) { UIMenuItem_Forward(ctx, 0xC8); }
DECOMP_FUNC(00011DE0) { UIMenuItem_Forward(ctx, 0xCC); }
DECOMP_FUNC(00011E00) { UIMenuItem_Forward(ctx, 0xA4); }
DECOMP_FUNC(00011E30) { UIMenuItem_GetBounds(ctx); }
DECOMP_FUNC(00011EC0) { SetByteField(ctx, 0x30); }
DECOMP_FUNC(00011EE0) { UIMenuItem_Call40(ctx); }
DECOMP_FUNC(00011F10) { SetByteField(ctx, 0x33); }
DECOMP_FUNC(00011F20) { GetByteField(ctx, 0x33); }
DECOMP_FUNC(00011F30) { GetWordField(ctx, 0x08); }
DECOMP_FUNC(00011F70) { SetByteField(ctx, 0x1A); }
DECOMP_FUNC(00011F80) { GetByteField(ctx, 0x1A); }
DECOMP_FUNC(00011FB0) { GetByteField(ctx, 0x04); }
DECOMP_FUNC(00012120) { HudCompHint_SetVisible(ctx); }
DECOMP_FUNC(00012F10) { DifficultyMenu_Call(ctx); }
DECOMP_FUNC(000148A0) { HandleTable_CopyC(ctx); }
DECOMP_FUNC(00014B70) { HandleTable_CopyString(ctx); }
DECOMP_FUNC(00301640) { NameMap_InsertGlobal(ctx); }
DECOMP_FUNC(003039E0) { HudElem_SetShaderTimer(ctx); }
DECOMP_FUNC(00306FD0) { HudElem_SetTextFromTable(ctx); }
DECOMP_FUNC(0030CFB0) { FE_ClearSplitTimes(ctx); }
DECOMP_FUNC(0030E770) { Nop(ctx); }
DECOMP_FUNC(0030F090) { UIMenuItem_SetByteAndRefresh(ctx, 0x16, 0x0030F09F); }
DECOMP_FUNC(0030F0B0) { UIMenu_SetActive(ctx); }
DECOMP_FUNC(00311AB0) { HudManager_UpdateFade(ctx); }
DECOMP_FUNC(00313D10) { InGameScreens_UpdateCurrent(ctx); }
DECOMP_FUNC(00314AE0) { Menu_SetDirection(ctx); }
DECOMP_FUNC(00315310) { PackWordTopByte(ctx); }
DECOMP_FUNC(00315520) { UI_SetFont(ctx); }
DECOMP_FUNC(003184A0) { HudComp_ShowParts(ctx, {0x08, 0x0C}, {0x003184BB, 0x003184C5}); }
DECOMP_FUNC(00318590) {
    HudComp_ShowParts(ctx, {0x08, 0x0C, 0x10, 0x14, 0x18}, {0x003185AB, 0x003185B5, 0x003185BF, 0x003185C9, 0x003185D3});
}
DECOMP_FUNC(00318810) { HudComp_ShowParts(ctx, {0x0C, 0x08}, {0x0031882B, 0x00318835}); }
DECOMP_FUNC(00318AE0) { HudCompTankHealth_SetVisible(ctx); }
DECOMP_FUNC(0031ED00) { Menu_SetDirectionTimed(ctx, 0x40); }
DECOMP_FUNC(0031EDC0) { GameplayMenu_SetDirection(ctx); }
DECOMP_FUNC(0031F8B0) { Menu_SetDirectionTimed(ctx, 0x38); }
DECOMP_FUNC(003242E0) { HudCompTankShells_Setup(ctx); }
DECOMP_FUNC(00329FA0) { PauseMenu_Select(ctx); }

// ---- from g_ents_small.cpp ----
// Small game entity and renderer command helpers: trigger touch and use callbacks passed on, damage forwarded to an
// owner, artillery and hurt thinks, turret idle and use checks, anim tree handles, string table and screenshot
// commands, fog values set by script, and a few renderer entry points passed on.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// floats from the stack arguments into globals (GScr_SetFogColor, GScr_SetFogDistances)
void ArgsToGlobals(X86Context& c, std::initializer_list<uint32_t> dsts) {
    uint32_t i = 0;
    for (const uint32_t d : dsts) {
        LoadSS(c, 0, R32(c.esp + 4 + i++ * 4));
        W32(d, c.xmm[0].u[0]);
    }
    Ret(c);
}

// UseList_CompareScore (a, b): their scores' (+4) difference, truncated to an integer
void UseList_CompareScore(X86Context& c) {
    c.eax = R32(c.esp + 4);
    LoadSS(c, 0, R32(c.eax + 4));
    c.ecx = R32(c.esp + 8);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 4);
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    Ret(c);
}

// G_EndGame: command 5 sent with its text (0x2938f0)
void G_EndGame(X86Context& c) {
    Push(c, 0x0083B39C);
    Push(c, 5);
    CallAt(c, 0x002938F0, 0x0024ACBC);
    c.esp += 8;
    Ret(c);
}
}  // namespace
}  // namespace
// GScr_SetFogColor (r, g, b), GScr_SetFogDistances (start, end)
DECOMP_FUNC(00236A20) { decomp::ArgsToGlobals(ctx, {0x008DB10C, 0x008DB110, 0x008DB114}); }
DECOMP_FUNC(00236A70) { decomp::ArgsToGlobals(ctx, {0x0095F698, 0x008DB104}); }
DECOMP_FUNC(00248AA0) { decomp::UseList_CompareScore(ctx); }
DECOMP_FUNC(0024ACB0) { decomp::G_EndGame(ctx); }

// ---- from g_loop_small4.cpp ----
// Small actor, ragdoll, renderer, game entity, path node, localisation and module helpers with loops or calls through tables in 0x200000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_loop_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// SaveRegisteredItems (00250010): the registered items written to their config string
void SaveRegisteredItems(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x104u;
    Push(c, c.esi);
    c.edx = 0u;
    c.eax = 0u;
    Push(c, c.edi);
    W32(0x986004u, 0x0u);
    c.ecx = 0u;
    c.esi = 0x950230u;
    c.ecx = c.ecx;
loc_00250030:
    if (R32(c.esi) != 0x0u) {
        c.edi = 0x1u;
        c.edi = c.edi << (c.ecx & 31);
        c.eax = c.eax + c.edi;
    }
    c.ecx = c.ecx + 1u;
    if (c.ecx == 0x4u) {
        SetLow8(c.ecx, (int32_t(c.eax) >= int32_t(0xAu)) ? 1u : 0u);
        SetLow8(c.ecx, (c.ecx & 0xFF) - 1u);
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0xD9u);
        SetLow8(c.ecx, (c.ecx & 0xFF) + 0x57u);
        SetLow8(c.ecx, (c.ecx & 0xFF) + (c.eax & 0xFF));
        W8(c.esp + c.edx * 1 + 0x8u, uint8_t((c.ecx & 0xFF)));
        c.edx = c.edx + 1u;
        c.eax = 0u;
        c.ecx = 0u;
    }
    c.esi = c.esi + 0x4u;
    if (int32_t(c.esi) < int32_t(0x950450u)) goto loc_00250030;
    ua = c.ecx;
    c.edi = Pop(c);
    c.esi = Pop(c);
    if (ua != 0) {
        SetLow8(c.ecx, (int32_t(c.eax) >= int32_t(0xAu)) ? 1u : 0u);
        SetLow8(c.ecx, (c.ecx & 0xFF) - 1u);
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0xD9u);
        SetLow8(c.ecx, (c.ecx & 0xFF) + 0x57u);
        SetLow8(c.ecx, (c.ecx & 0xFF) + (c.eax & 0xFF));
        W8(c.esp + c.edx * 1, uint8_t((c.ecx & 0xFF)));
        c.edx = c.edx + 1u;
    }
    W8(c.esp + c.edx * 1, uint8_t(0x0u));
    c.edx = c.esp;
    Push(c, c.edx);
    Push(c, 0x8u);
    CallAt(c, 0x002BFD80, 0x00250091);
    c.esp = c.esp + 0x10Cu;
    return Ret(c);
}

// ClientImpacts (00250BF0): the entities the client ran into touched and notified (in: ECX)
void ClientImpacts(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.ebx);
    c.ebx = 0u;
    ua = c.eax;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x10u);
    if (int32_t(ua) <= 0) goto loc_00250CC7;
    Push(c, c.esi);
    Push(c, c.edi);
loc_00250C07:
    c.edx = R32(c.esp + 0x20u);
    c.eax = 0u;
    if (int32_t(c.ebx) <= 0) goto loc_00250C1E;
    c.ecx = R32(c.edx + c.ebx * 4);
loc_00250C14:
    if (R32(c.edx + c.eax * 4) == c.ecx) goto loc_00250C1E;
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_00250C14;
loc_00250C1E:
    if (c.eax != c.ebx) goto loc_00250CB8;
    c.ecx = R32(c.edx + c.ebx * 4);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.esi = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00250C4E;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_00250C4E;
    c.esi = R32(c.eax * 8 + 0x97A968u);
loc_00250C4E:
    c.edx = R32(0x97A814u);
    c.eax = R32(c.esi + 0x224u);
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    Push(c, c.edx);
    c.edi = c.ebp;
    W32(c.esp + 0x18u, c.eax);
    CallAt(c, 0x000265A0, 0x00250C6B);
    c.edx = R32(0x97A814u);
    c.eax = R32(c.ebp + 0x224u);
    c.ecx = c.esp + 0x10u;
    Push(c, c.ecx);
    Push(c, c.edx);
    c.edi = c.esi;
    W32(c.esp + 0x18u, c.eax);
    CallAt(c, 0x000265A0, 0x00250C88);
    c.eax = R32(c.ebp + 0x338u);
    if (c.eax != 0) {
        Push(c, 0x1u);
        Push(c, c.esi);
        Push(c, c.ebp);
        CallAt(c, R32(c.eax * 4 + 0x8DA814u), 0x00250C9D);
        c.esp = c.esp + 0xCu;
    }
    c.eax = R32(c.esi + 0x338u);
    if (c.eax == 0) goto loc_00250CB8;
    Push(c, 0x1u);
    Push(c, c.ebp);
    Push(c, c.esi);
    CallAt(c, R32(c.eax * 4 + 0x8DA814u), 0x00250CB5);
    c.esp = c.esp + 0xCu;
loc_00250CB8:
    c.eax = R32(c.esp + 0x1Cu);
    c.ebx = c.ebx + 1u;
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00250C07;
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_00250CC7:
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// GScr_SetEntFlag4000000 (002CEAD0): the entity flag 0x4000000 set and its anim tree nodes cleared
void GScr_SetEntFlag4000000(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002CEB4B;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_002CEB4B;
    Push(c, c.esi);
    c.esi = R32(c.eax * 8 + 0x97A968u);
    if (c.esi == 0) goto loc_002CEB4A;
    c.edx = R32(c.esi + 0x2A4u);
    c.eax = R32(c.esi + 0x22Cu);
    c.edx = c.edx | 0x4000000u;
    ua = c.eax;
    W32(c.esi + 0x2A4u, c.edx);
    if (ua == 0) goto loc_002CEB4A;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x2Eu)));
    Push(c, c.edi);
    c.edi = 0u;
    if (int8_t((c.ecx & 0xFF)) == 0) goto loc_002CEB49;
loc_002CEB22:
    c.eax = R32(c.esi + 0x22Cu);
    c.eax = R32(c.eax + c.edi * 4);
    if (c.eax != 0) {
        Push(c, 0x0u);
        Push(c, c.eax);
        CallAt(c, 0x002C3AE0, 0x002CEB37);
        c.esp = c.esp + 0x8u;
    }
    c.ecx = R32(c.esi + 0x22Cu);
    c.edx = uint32_t(R8(c.ecx + 0x2Eu));
    c.edi = c.edi + 1u;
    if (int32_t(c.edi) < int32_t(c.edx)) goto loc_002CEB22;
loc_002CEB49:
    c.edi = Pop(c);
loc_002CEB4A:
    c.esi = Pop(c);
loc_002CEB4B:
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00250010) { decomp::SaveRegisteredItems(ctx); }
DECOMP_FUNC(00250BF0) { decomp::ClientImpacts(ctx); }
DECOMP_FUNC(002CEAD0) { decomp::GScr_SetEntFlag4000000(ctx); }

// ---- from g_script.cpp ----
// The server game's script entity helpers: an entity's script object, the spawn functions that only free the entity,
// an entity's think and outright kill, the trigger pairs of a frame, the script-string fields' hashes, clearing an
// entity's references, the level script modules, the move direction of angles and an entity's matrix.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// an xmm register as a movss or movaps leaves it
void SetXmm(uint32_t i, uint32_t a, uint32_t b = 0, uint32_t c = 0, uint32_t d = 0) {
    X86Xmm& x = t_ctx->xmm[i];
    x.u[0] = a, x.u[1] = b, x.u[2] = c, x.u[3] = d;
}

constexpr uint32_t kSinCos = 0x000110F0;      // SinCos(eax sin, ecx cos, radians)
constexpr uint32_t kHashName = 0x00292FE0;    // the game's lower-case name hash (edx name)
constexpr uint32_t kStricmp = 0x001F1443;     // _stricmp
constexpr uint32_t kTriggerCount = 0x0098706C;  // this frame's trigger pairs (256 at most), 16 bytes each
constexpr uint32_t kTriggers = 0x0098606C;

// a word pushed on the guest stack (the game's push), kept until the scope ends
class Pushed {
public:
    explicit Pushed(uint32_t value) {
        t_ctx->esp -= 4;
        title_global<uint32_t>(t_ctx->esp) = value;
    }
    ~Pushed() { t_ctx->esp += 4; }
    Pushed(const Pushed&) = delete;
    Pushed& operator=(const Pushed&) = delete;
};

// the guest stack lowered by size for the life of the scope (the game's sub esp); base() is its lowest word
class Frame {
public:
    explicit Frame(uint32_t size) : entry_(t_ctx->esp) { t_ctx->esp -= size; base_ = t_ctx->esp; }
    ~Frame() { t_ctx->esp = entry_; }
    Frame(const Frame&) = delete;
    Frame& operator=(const Frame&) = delete;
    uint32_t base() const { return base_; }

private:
    uint32_t entry_, base_;
};
}  // namespace

// the entity's script object (0x0011db20 of its first word), or the empty key table 0x00922e94 when it has none
uint32_t Scr_GetEntObjectOrEmpty(uint32_t entity) {
    const uint32_t object = Call(0x0011DB20, {at<uint32_t>(entity, 0)});
    return object != 0 ? object : 0x00922E94;
}

// a spawn function that frees the entity (G_FreeEntity, 0x002be420)
uint32_t SP_FreeEntity(uint32_t ent) { return Call(0x002BE420, {ent, 0}); }

// kills the entity through its die callback (+0x344, table 0x008da88c): health + 1 damage from the world entity, at
// its origin (+0x140), direction {0, 0, 1}, its health then -1; the direction in the game's frame
void G_KillEntityOutright(uint32_t ent) {
    X86Context& ctx = *t_ctx;
    const uint32_t die = at<uint32_t>(ent, 0x344);
    if (die == 0) return;
    Frame frame(0x0C);
    const uint32_t dir = frame.base();
    Pushed esi(ctx.esi);
    Pushed edi(ctx.edi);
    const uint32_t health = at<uint32_t>(ent, 0x350);
    const uint32_t damage = health + 1;
    at<uint32_t>(ent, 0x350) = health - damage;
    const uint32_t world = at<uint32_t>(title_global<uint32_t>(0x0095F534), 4);
    title_global<float>(dir) = 0.0f;
    title_global<float>(dir + 4) = 0.0f;
    title_global<float>(dir + 8) = g(0x0083EB20);
    SetXmm(0, title_global<uint32_t>(0x0083EB20));
    CallRegs(title_global<uint32_t>(0x008DA88C + die * 4),
             {{&X86Context::eax, world}, {&X86Context::ecx, ent}, {&X86Context::edx, damage}, {&X86Context::esi, die},
              {&X86Context::edi, ent + 0x140}},
             {ent, world, world, damage, 0, 0, ent + 0x140, dir, 0});
}

// records the trigger pair (self, other: their numbers +0x224 and +0xc4 words) for this frame, once; with 256 pairs
// already, notifies the self entity "trigger" (0x0097a818) with other at once (G_NotifyWithEntity, edi self)
void G_Trigger(uint32_t self, uint32_t other) {
    X86Context& ctx = *t_ctx;
    const int32_t count = title_global<int32_t>(kTriggerCount);
    for (int32_t i = 0; i < count; i++) {
        const uint32_t pair = kTriggers + uint32_t(i) * 16;
        if (title_global<uint32_t>(pair) == at<uint32_t>(self, 0x224) && title_global<uint32_t>(pair + 4) == at<uint32_t>(other, 0x224))
            return;
    }
    if (count == 0x100) {
        Frame local(4);
        Pushed ebx(ctx.ebx);
        Pushed ebp(ctx.ebp);
        Pushed esi(ctx.esi);
        Pushed edi(ctx.edi);
        title_global<uint32_t>(local.base()) = at<uint32_t>(other, 0x224);
        CallReg(&X86Context::edi, self, 0x000265A0, {title_global<uint32_t>(0x0097A818), local.base()});
        return;
    }
    const uint32_t pair = kTriggers + uint32_t(count) * 16;
    title_global<int32_t>(kTriggerCount) = count + 1;
    title_global<uint32_t>(pair) = at<uint32_t>(self, 0x224);
    title_global<uint32_t>(pair + 4) = at<uint32_t>(other, 0x224);
    title_global<uint32_t>(pair + 8) = at<uint32_t>(self, 0xC4);
    title_global<uint32_t>(pair + 0x0C) = at<uint32_t>(other, 0xC4);
}

// the six script-string fields' name hashes (each hash in the word after it, its text at the string + 6); the last
// in eax
uint32_t G_UpdateEntityStringHashes(uint32_t ent) {
    static constexpr uint32_t kFields[6] = {0x25C, 0x274, 0x264, 0x26C, 0x27C, 0x284};
    uint32_t hash = 0;
    for (uint32_t field : kFields) {
        const uint32_t string = at<uint32_t>(ent, field);
        hash = CallReg(&X86Context::edx, string != 0 ? string + 6 : 0, kHashName, {});
        at<uint32_t>(ent, field + 4) = hash;
    }
    return hash;
}

// clears references to the entity: the actors' (0x00985380, 0x84 bytes each up to 0x2940: +8 and +0xc, and +0x4c
// against its +0x244), the 32 clients' of 0x00985384 (+0x7c8 / +0x7cc while +0x1360 is not negative), 0x00985370's
// +0x5f4, the vehicles' (Vehicle_ClearEntityRefs) and the 32 entity numbers at 0x00985e30
void G_ClearEntityReferences(uint32_t ent) {
    if (title_global<uint32_t>(0x00985380) != 0) {
        for (uint32_t off = 0; off < 0x2940; off += 0x84) {
            if (at<uint32_t>(title_global<uint32_t>(0x00985380), off + 8) == ent)
                at<uint32_t>(title_global<uint32_t>(0x00985380), off + 8) = 0;
            if (at<uint32_t>(title_global<uint32_t>(0x00985380), off + 0x0C) == ent)
                at<uint32_t>(title_global<uint32_t>(0x00985380), off + 0x0C) = 0;
            if (at<uint32_t>(title_global<uint32_t>(0x00985380), off + 0x4C) == at<uint32_t>(ent, 0x244))
                at<uint32_t>(title_global<uint32_t>(0x00985380), off + 0x4C) = 0;
        }
    }
    for (uint32_t slot = 0x00985384; slot < 0x00985404; slot += 4) {
        const uint32_t client = title_global<uint32_t>(slot);
        if (client == 0 || at<int32_t>(client, 0x1360) < 0 || at<uint32_t>(client, 0x7CC) != ent) continue;
        at<uint32_t>(client, 0x7C8) = 0;
        at<uint32_t>(client, 0x7CC) = 0;
    }
    const uint32_t p = title_global<uint32_t>(0x00985370);
    if (p != 0 && at<uint32_t>(p, 0x5F4) == ent) at<uint32_t>(p, 0x5F4) = 0;
    CallReg(&X86Context::edx, ent, 0x0024BC00, {});
    for (uint32_t i = 0; i < 0x20; i++) {
        if (title_global<uint32_t>(0x00985E30 + i * 4) == at<uint32_t>(ent, 0x224)) title_global<uint32_t>(0x00985E30 + i * 4) = 0;
    }
}

// the level script module entry for a level name (_stricmp against each level's name), 0 when none
uint32_t G_FindLevelScriptModule(uint32_t name) {
    static constexpr uint32_t kModules[15][2] = {
        {0x008325D0, 0x004588D0}, {0x0082BC60, 0x004AF780}, {0x0082BC58, 0x004E8F30}, {0x0082BC48, 0x0052B580},
        {0x0082BC3C, 0x00564950}, {0x0082CC0C, 0x005B3DC0}, {0x0082BC34, 0x00601E40}, {0x0082BC28, 0x0065F680},
        {0x0082BC20, 0x00690340}, {0x0082BCC0, 0x006D04E0}, {0x0082BCB8, 0x00739560}, {0x0082BCAC, 0x0075E7C0},
        {0x0082BCA0, 0x0078A010}, {0x0082BC90, 0x007A8AE0}, {0, 0}};
    for (uint32_t i = 0; kModules[i][0] != 0; i++) {
        if (Call(kStricmp, {name, kModules[i][0]}) == 0) return kModules[i][1];
    }
    return 0;
}

// the move direction of the angles: straight up (0x008feefc) and down (0x008feee4) angles give their fixed
// directions, others the forward vector of pitch and yaw (cos p cos y, cos p sin y, -sin p); the angles then cleared.
// The sines and cosines land in the game's own stack places.
void G_SetMovedir(uint32_t angles, uint32_t movedir) {
    X86Context& ctx = *t_ctx;
    const auto equals = [&](uint32_t v) {
        return at<float>(angles, 0) == g(v) && at<float>(angles, 4) == g(v + 4) && at<float>(angles, 8) == g(v + 8);
    };
    const auto fixed = [&](uint32_t v) {
        for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(movedir, i) = title_global<uint32_t>(v + i);
        at<float>(angles, 8) = 0.0f;
        at<float>(angles, 4) = 0.0f;
        at<float>(angles, 0) = 0.0f;
        SetXmm(0, title_global<uint32_t>(v + 8));
        SetXmm(3, 0);
    };
    if (equals(0x008FEEFC)) return fixed(0x008FEEF0);
    if (equals(0x008FEEE4)) return fixed(0x008FEED8);
    Frame locals(0x10);
    const uint32_t l = locals.base();
    Pushed radians(ctx.ecx);
    title_global<float>(ctx.esp) = at<float>(angles, 4) * g(0x0083EDD8);
    CallRegs(kSinCos, {{&X86Context::eax, l + 8}, {&X86Context::ecx, l + 4}}, {});
    title_global<float>(ctx.esp) = at<float>(angles, 0) * g(0x0083EDD8);
    CallRegs(kSinCos, {{&X86Context::eax, l + 0x0C}, {&X86Context::ecx, l}}, {});
    const float cp = g(l);
    at<float>(movedir, 0) = cp * g(l + 4);
    at<float>(movedir, 4) = cp * g(l + 8);
    at<float>(movedir, 8) = 0.0f - g(l + 0x0C);
    SetXmm(0, at<uint32_t>(movedir, 4));
    SetXmm(1, at<uint32_t>(movedir, 0));
    SetXmm(2, at<uint32_t>(movedir, 8));
    SetXmm(3, 0);
    at<float>(angles, 8) = 0.0f;
    at<float>(angles, 4) = 0.0f;
    at<float>(angles, 0) = 0.0f;
}

// the entity's 4x4 matrix (+0x160: forward, -right, up, origin, each row's fourth word its first) from its angles
// (+0x150, AngleVectors in the game's aligned frame), copied to out; out in eax
uint32_t G_GetEntityMatrix(uint32_t ent, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, entry_ebp = ctx.ebp;
    ctx.esp -= 4;
    title_global<uint32_t>(ctx.esp) = ctx.ebp;
    ctx.ebp = ctx.esp;
    ctx.esp = (ctx.esp & ~15u) - 0x44;
    ctx.esp -= 4;
    title_global<uint32_t>(ctx.esp) = ctx.ebx;
    ctx.esp -= 4;
    title_global<uint32_t>(ctx.esp) = ctx.esi;
    ctx.esp -= 4;
    title_global<uint32_t>(ctx.esp) = ctx.edi;
    const uint32_t s = ctx.esp;
    const uint32_t forward = s + 0x2C, right = s + 0x10, up = s + 0x44;
    CallRegs(0x002A2AF0, {{&X86Context::esi, up}, {&X86Context::edi, right}, {&X86Context::eax, forward},
                          {&X86Context::ecx, ent + 0x150}},
             {ent + 0x150, forward});
    const float r0 = 0.0f - g(right), r2 = 0.0f - g(right + 8), r1 = 0.0f - g(right + 4);
    const uint32_t rows[4][4] = {
        {title_global<uint32_t>(forward), title_global<uint32_t>(forward + 4), title_global<uint32_t>(forward + 8), title_global<uint32_t>(forward)},
        {Bits(r0), Bits(r1), Bits(r2), Bits(r0)},
        {title_global<uint32_t>(up), title_global<uint32_t>(up + 4), title_global<uint32_t>(up + 8), title_global<uint32_t>(up)},
        {at<uint32_t>(ent, 0x140), at<uint32_t>(ent, 0x144), at<uint32_t>(ent, 0x148), at<uint32_t>(ent, 0x140)}};
    for (uint32_t r = 0; r < 4; r++)
        for (uint32_t c = 0; c < 4; c++) at<uint32_t>(ent, 0x160 + r * 16 + c * 4) = rows[r][c];
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(out, i) = at<uint32_t>(ent, 0x160 + i);
    SetXmm(0, rows[3][0], rows[3][1], rows[3][2], rows[3][3]);
    SetXmm(1, rows[3][2]);
    SetXmm(2, rows[3][1]);
    SetXmm(3, rows[0][0], rows[0][1], rows[0][2], rows[0][3]);
    SetXmm(4, rows[0][1]);
    ctx.esp = entry;
    ctx.ebp = entry_ebp;
    return out;
}
}  // namespace

// the entity in ecx; the object in eax
DECOMP_FUNC(0011C170) {
    ctx.eax = decomp::Scr_GetEntObjectOrEmpty(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// SP_corona, SP_misc_model, SP_light and SP_info_null: the entity on the stack, freed
DECOMP_FUNC(0024FDD0) {
    ctx.eax = decomp::SP_FreeEntity(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024FDE0) {
    ctx.eax = decomp::SP_FreeEntity(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024FDF0) {
    ctx.eax = decomp::SP_FreeEntity(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024FE00) {
    ctx.eax = decomp::SP_FreeEntity(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the entity in ecx
DECOMP_FUNC(00225B30) {
    decomp::G_KillEntityOutright(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// self in eax, other on the stack
DECOMP_FUNC(00250CF0) {
    decomp::G_Trigger(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the entity in esi; the last hash in eax
DECOMP_FUNC(002FB310) {
    ctx.eax = decomp::G_UpdateEntityStringHashes(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the entity in edx
DECOMP_FUNC(002B7780) {
    decomp::G_ClearEntityReferences(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the name in esi; the module in eax
DECOMP_FUNC(002F54C0) {
    ctx.eax = decomp::G_FindLevelScriptModule(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the angles in esi, the move direction in edi
DECOMP_FUNC(002D70A0) {
    decomp::G_SetMovedir(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the entity and out on the stack (the function pops them); out in eax
DECOMP_FUNC(002DE120) {
    ctx.eax = decomp::G_GetEntityMatrix(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// ---- from g_small4.cpp ----
// Small ragdoll, memory pool, game entity, trigger, turret and command helpers in 0x225000-0x26FFFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// GScr_EmptyStub174 (00234AD0): an empty script function
void GScr_EmptyStub174(X86Context& c) {
    return Ret(c);
}

// GScr_EmptyStub173 (00234AE0): an empty script function
void GScr_EmptyStub173(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00234AD0) { decomp::GScr_EmptyStub174(ctx); }
DECOMP_FUNC(00234AE0) { decomp::GScr_EmptyStub173(ctx); }

// ---- from game_mid.cpp ----
// Middle-sized game and front-end functions: weapons, dialogue, waits, spawns and orientation of entities, the
// entity method table, HUD layout and scaling, text lines and wrapping, pictures and panels.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// Ent_GiveWeapon: a weapon given to an entity by name (0x292fe0, 0x2acb00): an error for an unknown name or a full inventory, the old one in its slot removed (0x2b5530) and the new one given (0x2b5690)
void Ent_GiveWeapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002F76C0 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 002F76C1 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 002F76C5 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F76C7 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7897;  // 002F76D1 jnl 0x002F7897
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F76D7 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F76DE shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7897;  // 002F76E3 jnz 0x002F7897
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F76E9 mov eax, [eax*8+0x97A968]
    Push(c, c.ebp);  // 002F76F0 push ebp
    c.ebp = 0u;  // 002F76F1 xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0xCu, c.eax);  // 002F76F5 mov [esp+0x0C], eax
    if (ua == ub) goto loc_002F7896;  // 002F76F9 jz 0x002F7896
    if (R32(c.eax + 0x23Cu) == c.ebp) goto loc_002F7896;  // 002F7705 jz 0x002F7896
    Push(c, c.ebx);  // 002F770B push ebx
    c.ebx = R32(c.esp + 0x14u);  // 002F770C mov ebx, [esp+0x14]
    c.eax = R32(c.ebx);  // 002F7710 mov eax, [ebx]
    ua = c.eax; ub = c.ebp;
    Push(c, c.edi);  // 002F7714 push edi
    W32(c.esp + 0xCu, c.ebp);  // 002F7715 mov [esp+0x0C], ebp
    if (ua != ub) {  // 002F7719 jz 0x002F7720
        c.edi = c.eax + 0x6u;  // 002F771B lea edi, [eax+0x06]
        goto loc_002F7722;  // 002F771E jmp 0x002F7722
    }
    c.edi = 0u;  // 002F7720 xor edi, edi
loc_002F7722:
    Push(c, c.esi);  // 002F7722 push esi
    c.esi = 0u;  // 002F7723 xor esi, esi
loc_002F7725:
    c.eax = R32(c.esi * 4 + 0x8D23A8u);  // 002F7725 mov eax, [esi*4+0x8D23A8]
    Push(c, c.eax);  // 002F772C push eax
    Push(c, c.edi);  // 002F772D push edi
    CallAt(c, 0x001F1443, 0x002F7733);  // 002F772E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F7733 add esp, 0x08
    if (c.eax != 0) {  // 002F7738 jz 0x002F7742
        c.esi = c.esi + 1u;  // 002F773A inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002F7725;  // 002F773E jl 0x002F7725
        goto loc_002F7748;  // 002F7740 jmp 0x002F7748
    }
    ua = c.esi;
    c.ebp = c.esi;  // 002F7744 mov ebp, esi
    if (ua != 0) goto loc_002F7763;  // 002F7746 jnz 0x002F7763
loc_002F7748:
    c.eax = R32(c.ebx);  // 002F7748 mov eax, [ebx]
    if (c.eax != 0) {  // 002F774C jz 0x002F7753
        c.eax = c.eax + 0x6u;  // 002F774E add eax, 0x06
        goto loc_002F7755;  // 002F7751 jmp 0x002F7755
    }
    c.eax = 0u;  // 002F7753 xor eax, eax
loc_002F7755:
    Push(c, c.eax);  // 002F7755 push eax
    Push(c, 0x831CB0u);  // 002F7756 push 0x831CB0
    CallAt(c, 0x002A93D0, 0x002F7760);  // 002F775B call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F7760 add esp, 0x08
loc_002F7763:
    c.ebx = R32(c.esp + 0x20u);  // 002F7763 mov ebx, [esp+0x20]
    c.edi = R32(c.ebx);  // 002F7767 mov edi, [ebx]
    if (c.edi == 0) goto loc_002F77B2;  // 002F776B jz 0x002F77B2
    c.eax = c.edi + 0x6u;  // 002F776D lea eax, [edi+0x06]
    if (c.eax == 0) goto loc_002F7792;  // 002F7772 jz 0x002F7792
    Push(c, 0x1869Fu);  // 002F7774 push 0x1869F
    Push(c, 0x832430u);  // 002F7779 push 0x832430
    Push(c, c.eax);  // 002F777E push eax
    CallAt(c, 0x000441C0, 0x002F7784);  // 002F777F call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002F7784 add esp, 0x0C
    if (c.eax != 0) goto loc_002F7792;  // 002F7789 jnz 0x002F7792
    c.esi = 0u;  // 002F778B xor esi, esi
    goto loc_002F7826;  // 002F778D jmp 0x002F7826
loc_002F7792:
    c.edi = R32(c.ebx);  // 002F7792 mov edi, [ebx]
    if (c.edi == 0) goto loc_002F77B2;  // 002F7796 jz 0x002F77B2
    c.edx = c.edi + 0x6u;  // 002F7798 lea edx, [edi+0x06]
    if (c.edx == 0) goto loc_002F77B2;  // 002F779D jz 0x002F77B2
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002F77B2;  // 002F77A2 jz 0x002F77B2
    CallAt(c, 0x00292FE0, 0x002F77A9);  // 002F77A4 call 0x00292FE0
    c.esi = c.eax;  // 002F77A9 mov esi, eax
    CallAt(c, 0x002ACB00, 0x002F77B0);  // 002F77AB call 0x002ACB00
    goto loc_002F77B4;  // 002F77B0 jmp 0x002F77B4
loc_002F77B2:
    SetLow8(c.eax, 0u);  // 002F77B2 xor al, al
loc_002F77B4:
    c.esi = (c.eax & 0xFF);  // 002F77B4 movzx esi, al
    if (c.esi != 0) goto loc_002F77D4;  // 002F77B9 jnz 0x002F77D4
    if (c.edi != 0) {  // 002F77BD jz 0x002F77C4
        c.eax = c.edi + 0x6u;  // 002F77BF lea eax, [edi+0x06]
        goto loc_002F77C6;  // 002F77C2 jmp 0x002F77C6
    }
    c.eax = 0u;  // 002F77C4 xor eax, eax
loc_002F77C6:
    Push(c, c.eax);  // 002F77C6 push eax
    Push(c, 0x831C9Cu);  // 002F77C7 push 0x831C9C
    CallAt(c, 0x002A93D0, 0x002F77D1);  // 002F77CC call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F77D1 add esp, 0x08
loc_002F77D4:
    c.ecx = R32(0x95F4D8u);  // 002F77D4 mov ecx, [0x0095F4D8]
    c.eax = R32(c.ecx + c.esi * 4);  // 002F77DA mov eax, [ecx+esi*4]
    c.eax = R32(c.eax + 0x9Cu);  // 002F77DD mov eax, [eax+0x9C]
    if (c.eax == c.ebp) goto loc_002F7826;  // 002F77E5 jz 0x002F7826
    if (c.eax != 0x1u) {  // 002F77EA jz 0x002F77F1
        if (c.eax != 0x2u) goto loc_002F77FB;  // 002F77EF jnz 0x002F77FB
    }
    if (c.ebp == 0x1u) goto loc_002F7826;  // 002F77F4 jz 0x002F7826
    if (c.ebp == 0x2u) goto loc_002F7826;  // 002F77F9 jz 0x002F7826
loc_002F77FB:
    c.ecx = R32(c.ebx);  // 002F77FB mov ecx, [ebx]
    ua = c.ecx;
    c.edx = R32(c.ebp * 4 + 0x8D23A8u);  // 002F77FF mov edx, [ebp*4+0x8D23A8]
    c.eax = R32(c.eax * 4 + 0x8D23A8u);  // 002F7806 mov eax, [eax*4+0x8D23A8]
    if (ua != 0) {  // 002F780D jz 0x002F7814
        c.ecx = c.ecx + 0x6u;  // 002F780F add ecx, 0x06
        goto loc_002F7816;  // 002F7812 jmp 0x002F7816
    }
    c.ecx = 0u;  // 002F7814 xor ecx, ecx
loc_002F7816:
    Push(c, c.edx);  // 002F7816 push edx
    Push(c, c.eax);  // 002F7817 push eax
    Push(c, c.ecx);  // 002F7818 push ecx
    Push(c, 0x831C60u);  // 002F7819 push 0x831C60
    CallAt(c, 0x002A93D0, 0x002F7823);  // 002F781E call 0x002A93D0
    c.esp = c.esp + 0x10u;  // 002F7823 add esp, 0x10
loc_002F7826:
    c.edi = R32(c.esp + 0x18u);  // 002F7826 mov edi, [esp+0x18]
    c.ecx = R32(c.edi + 0x23Cu);  // 002F782A mov ecx, [edi+0x23C]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + c.ebp * 1 + 0x3F8u)))));  // 002F7830 movsx eax, byte ptr [ecx+ebp*1+0x3F8]
    if (c.eax != 0) {  // 002F783A jz 0x002F7841
        CallAt(c, 0x002B5530, 0x002F7841);  // 002F783C call 0x002B5530
    }
    if (c.esi == 0) goto loc_002F7893;  // 002F7843 jz 0x002F7893
    if (c.ebp == 0x2u) {  // 002F7848 jnz 0x002F785F
        c.edx = R32(c.edi + 0x23Cu);  // 002F784A mov edx, [edi+0x23C]
        SetLow8(c.eax, uint32_t(R8(c.edx + 0x3F9u)));  // 002F7850 mov al, byte ptr [edx+0x3F9]
        ua = (c.eax & 0xFF);
        c.ebx = 0x1u;  // 002F7858 mov ebx, 0x01
        if (ua == 0) goto loc_002F7863;  // 002F785D jz 0x002F7863
    }
    c.ebx = R32(c.esp + 0x10u);  // 002F785F mov ebx, [esp+0x10]
loc_002F7863:
    c.eax = c.esi;  // 002F7863 mov eax, esi
    c.esi = R32(c.edi + 0x23Cu);  // 002F7865 mov esi, [edi+0x23C]
    CallAt(c, 0x002B5690, 0x002F7870);  // 002F786B call 0x002B5690
    if (c.ebx == 0) goto loc_002F7893;  // 002F7872 jz 0x002F7893
    c.eax = R32(c.edi + 0x23Cu);  // 002F7874 mov eax, [edi+0x23C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x3F9u)));  // 002F787A mov cl, byte ptr [eax+0x3F9]
    W8(c.eax + 0x3FAu, uint8_t((c.ecx & 0xFF)));  // 002F7880 mov byte ptr [eax+0x3FA], cl
    c.edx = R32(c.edi + 0x23Cu);  // 002F7886 mov edx, [edi+0x23C]
    W8(c.edx + 0x3F9u, uint8_t(0x0u));  // 002F788C mov byte ptr [edx+0x3F9], 0x00
loc_002F7893:
    c.esi = Pop(c);  // 002F7893 pop esi
    c.edi = Pop(c);  // 002F7894 pop edi
    c.ebx = Pop(c);  // 002F7895 pop ebx
loc_002F7896:
    c.ebp = Pop(c);  // 002F7896 pop ebp
loc_002F7897:
    c.ecx = Pop(c);  // 002F7897 pop ecx
    return Ret(c);  // 002F7898 ret
}

// Ent_PlayDialogue: an entity's dialogue line started (0x32f650 for its subtitle) with its sound (0x2c30a0, 0x13890) and its notifies sent (0x2b75c0)
void Ent_PlayDialogue(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00300390 push ebp
    c.ebp = c.esp;  // 00300391 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00300393 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 00300396 sub esp, 0x24
    Push(c, c.ebx);  // 00300399 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 0030039A mov ebx, [ebp+0x0C]
    c.eax = R32(c.ebx);  // 0030039D mov eax, [ebx]
    ua = c.eax;
    Push(c, c.esi);  // 003003A1 push esi
    Push(c, c.edi);  // 003003A2 push edi
    if (ua != 0) {  // 003003A3 jz 0x003003AA
        c.eax = c.eax + 0x6u;  // 003003A5 add eax, 0x06
        goto loc_003003AC;  // 003003A8 jmp 0x003003AC
    }
    c.eax = 0u;  // 003003AA xor eax, eax
loc_003003AC:
    Push(c, 0x0u);  // 003003AC push 0x00
    CallAt(c, 0x0032F650, 0x003003B3);  // 003003AE call 0x0032F650
    c.edi = R32(c.ebp + 0x8u);  // 003003B3 mov edi, [ebp+0x08]
    c.eax = c.edi;  // 003003B6 mov eax, edi
    c.eax = c.eax & 0xFFFu;  // 003003B8 and eax, 0xFFF
    c.esp = c.esp + 0x4u;  // 003003BD add esp, 0x04
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003003E2;  // 003003C5 jnl 0x003003E2
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003003C7 mov edx, [eax*8+0x97A96C]
    c.ecx = c.edi;  // 003003CE mov ecx, edi
    c.ecx = c.ecx >> 12u;  // 003003D0 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003003E2;  // 003003D5 jnz 0x003003E2
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 003003D7 mov esi, [eax*8+0x97A968]
    if (c.esi != 0) goto loc_00300401;  // 003003E0 jnz 0x00300401
loc_003003E2:
    c.edx = R32(c.ebp + 0x10u);  // 003003E2 mov edx, [ebp+0x10]
    Push(c, c.ecx);  // 003003E5 push ecx
    c.eax = c.esp;  // 003003E6 mov eax, esp
    W32(c.eax, c.edx);  // 003003E8 mov [eax], edx
    c.eax = R32(0x95F534u);  // 003003EA mov eax, [0x0095F534]
    c.esi = R32(c.eax + 0x8u);  // 003003EF mov esi, [eax+0x08]
    CallAt(c, 0x002B75C0, 0x003003F7);  // 003003F2 call 0x002B75C0
    c.eax = c.eax | 0xFFFFFFFFu;  // 003003F7 or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 003003FA pop edi
    c.esi = Pop(c);  // 003003FB pop esi
    c.ebx = Pop(c);  // 003003FC pop ebx
    c.esp = c.ebp;  // 003003FD mov esp, ebp
    c.ebp = Pop(c);  // 003003FF pop ebp
    return Ret(c);  // 00300400 ret
loc_00300401:
    c.eax = R32(c.ebx);  // 00300401 mov eax, [ebx]
    if (c.eax == 0) goto loc_0030043E;  // 00300405 jz 0x0030043E
    c.eax = c.eax + 0x6u;  // 00300407 add eax, 0x06
    if (c.eax == 0) goto loc_0030043E;  // 0030040A jz 0x0030043E
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0030043E;  // 0030040F jz 0x0030043E
    c.ecx = R32(c.esi + 0x3C4u);  // 00300411 mov ecx, [esi+0x3C4]
    if (c.ecx == 0) goto loc_00300430;  // 00300419 jz 0x00300430
    SetLow8(c.ecx, uint32_t(R8(0x95F4B4u)));  // 0030041B mov cl, byte ptr [0x0095F4B4]
    if ((c.ecx & 0xFF) != 0) goto loc_00300430;  // 00300423 jnz 0x00300430
    SetLow8(c.ecx, uint32_t(R8(c.ebp + 0x14u)));  // 00300425 mov cl, byte ptr [ebp+0x14]
    if ((c.ecx & 0xFF) == 0) goto loc_003004DE;  // 0030042A jz 0x003004DE
loc_00300430:
    Push(c, c.eax);  // 00300430 push eax
    CallAt(c, 0x000C5810, 0x00300436);  // 00300431 call 0x000C5810
    c.esp = c.esp + 0x4u;  // 00300436 add esp, 0x04
    if (c.eax != 0xFFFFFFFFu) goto loc_00300455;  // 0030043C jnz 0x00300455
loc_0030043E:
    Push(c, c.ecx);  // 0030043E push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 0030043F mov ecx, [ebp+0x10]
    c.eax = c.esp;  // 00300442 mov eax, esp
    W32(c.eax, c.ecx);  // 00300444 mov [eax], ecx
    CallAt(c, 0x002B75C0, 0x0030044B);  // 00300446 call 0x002B75C0
    c.eax = c.eax | 0xFFFFFFFFu;  // 0030044B or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 0030044E pop edi
    c.esi = Pop(c);  // 0030044F pop esi
    c.ebx = Pop(c);  // 00300450 pop ebx
    c.esp = c.ebp;  // 00300451 mov esp, ebp
    c.ebp = Pop(c);  // 00300453 pop ebp
    return Ret(c);  // 00300454 ret
loc_00300455:
    c.edx = c.esi + 0x140u;  // 00300455 lea edx, [esi+0x140]
    c.ecx = R32(c.edx);  // 0030045B mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 0030045D mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00300461 mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00300464 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00300468 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0030046B mov edx, [edx+0x0C]
    Push(c, 0xBF800000u);  // 0030046E push 0xBF800000
    W32(c.esp + 0x2Cu, c.ecx);  // 00300473 mov [esp+0x2C], ecx
    c.ecx = R32(0x82E110u);  // 00300477 mov ecx, [0x0082E110]
    Push(c, 0xBF800000u);  // 0030047D push 0xBF800000
    Push(c, 0xBF800000u);  // 00300482 push 0xBF800000
    W32(c.esp + 0x38u, c.edx);  // 00300487 mov [esp+0x38], edx
    c.edx = R32(0x82E114u);  // 0030048B mov edx, [0x0082E114]
    W32(c.esp + 0x1Cu, c.ecx);  // 00300491 mov [esp+0x1C], ecx
    c.ecx = R32(0x82E118u);  // 00300495 mov ecx, [0x0082E118]
    Push(c, 0xBF800000u);  // 0030049B push 0xBF800000
    W32(c.esp + 0x24u, c.edx);  // 003004A0 mov [esp+0x24], edx
    c.edx = R32(0x82E11Cu);  // 003004A4 mov edx, [0x0082E11C]
    W32(c.esp + 0x28u, c.ecx);  // 003004AA mov [esp+0x28], ecx
    c.ecx = c.esp + 0x20u;  // 003004AE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 003004B2 push ecx
    W32(c.esp + 0x30u, c.edx);  // 003004B3 mov [esp+0x30], edx
    c.edx = c.esp + 0x34u;  // 003004B7 lea edx, [esp+0x34]
    Push(c, c.edx);  // 003004BB push edx
    Push(c, 0x0u);  // 003004BC push 0x00
    Push(c, 0x1u);  // 003004BE push 0x01
    Push(c, c.edi);  // 003004C0 push edi
    c.ecx = c.esp + 0x30u;  // 003004C1 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 003004C5 push ecx
    c.ecx = R32(0x95F4C4u);  // 003004C6 mov ecx, [0x0095F4C4]
    CallAt(c, 0x002C30A0, 0x003004D1);  // 003004CC call 0x002C30A0
    c.eax = c.esp + 0xCu;  // 003004D1 lea eax, [esp+0x0C]
    CallAt(c, 0x00013890, 0x003004DA);  // 003004D5 call 0x00013890
    if (c.eax != 0) goto loc_003004F5;  // 003004DC jnz 0x003004F5
loc_003004DE:
    c.edx = R32(c.ebp + 0x10u);  // 003004DE mov edx, [ebp+0x10]
    Push(c, c.ecx);  // 003004E1 push ecx
    c.eax = c.esp;  // 003004E2 mov eax, esp
    W32(c.eax, c.edx);  // 003004E4 mov [eax], edx
    CallAt(c, 0x002B75C0, 0x003004EB);  // 003004E6 call 0x002B75C0
    c.eax = c.eax | 0xFFFFFFFFu;  // 003004EB or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 003004EE pop edi
    c.esi = Pop(c);  // 003004EF pop esi
    c.ebx = Pop(c);  // 003004F0 pop ebx
    c.esp = c.ebp;  // 003004F1 mov esp, ebp
    c.ebp = Pop(c);  // 003004F3 pop ebp
    return Ret(c);  // 003004F4 ret
loc_003004F5:
    c.eax = c.esp + 0xCu;  // 003004F5 lea eax, [esp+0x0C]
    CallAt(c, 0x00013890, 0x003004FE);  // 003004F9 call 0x00013890
    if (c.eax == 0) goto loc_00300515;  // 00300500 jz 0x00300515
    c.esi = R32(c.ebp + 0x10u);  // 00300502 mov esi, [ebp+0x10]
    if (c.esi == 0) goto loc_00300515;  // 00300507 jz 0x00300515
    c.eax = c.esp + 0xCu;  // 00300509 lea eax, [esp+0x0C]
    CallAt(c, 0x00013890, 0x00300512);  // 0030050D call 0x00013890
    W32(c.eax + 0x2Cu, c.esi);  // 00300512 mov [eax+0x2C], esi
loc_00300515:
    c.edi = Pop(c);  // 00300515 pop edi
    c.esi = Pop(c);  // 00300516 pop esi
    c.eax = 0x1u;  // 00300517 mov eax, 0x01
    c.ebx = Pop(c);  // 0030051C pop ebx
    c.esp = c.ebp;  // 0030051D mov esp, ebp
    c.ebp = Pop(c);  // 0030051F pop ebp
    return Ret(c);  // 00300520 ret
}

// Ent_SetActorOrientation: an actor's orientation set from a named mode (0x292fe0) and the vectors given (0x204850) clamped by 0x83ebd8 and 0x83ebd4
void Ent_SetActorOrientation(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00300BF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00300BF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00300BF6 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 00300BFB sub esp, 0x0C
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00300E15;  // 00300C03 jnl 0x00300E15
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00300C09 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00300C10 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00300E15;  // 00300C15 jnz 0x00300E15
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00300C1B mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00300E15;  // 00300C24 jz 0x00300E15
    Push(c, c.esi);  // 00300C2A push esi
    c.esi = R32(c.eax + 0x240u);  // 00300C2B mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_00300E14;  // 00300C33 jz 0x00300E14
    c.eax = R32(c.esp + 0x18u);  // 00300C39 mov eax, [esp+0x18]
    c.eax = R32(c.eax);  // 00300C3D mov eax, [eax]
    if (c.eax != 0) {  // 00300C41 jz 0x00300C48
        c.edx = c.eax + 0x6u;  // 00300C43 lea edx, [eax+0x06]
        goto loc_00300C4A;  // 00300C46 jmp 0x00300C4A
    }
    c.edx = 0u;  // 00300C48 xor edx, edx
loc_00300C4A:
    CallAt(c, 0x00292FE0, 0x00300C4F);  // 00300C4A call 0x00292FE0
    c.xmm[0] = X86Xmm{};  // 00300C4F xorps xmm0, xmm0
    W32(c.esi + 0x150u, c.xmm[0].u[0]);  // 00300C52 movss [esi+0x150], xmm0
    if (c.eax == R32(0x97A6ACu)) {  // 00300C60 jnz 0x00300CCB
        LoadSS(c, 1, R32(0x83EBD8u));  // 00300C62 movss xmm1, dword ptr [0x0083EBD8]
        LoadSS(c, 2, R32(0x83EBD4u));  // 00300C6A movss xmm2, dword ptr [0x0083EBD4]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00300C72 mulss xmm0, xmm1
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00300C76 cvttss2si ecx, xmm0
        c.ecx = c.ecx & 0xFFFFu;  // 00300C7A and ecx, 0xFFFF
        W32(c.esi + 0x140u, 0x1u);  // 00300C80 mov dword ptr [esi+0x140], 0x01
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00300C8A cvtsi2ss xmm0, ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 00300C8E mulss xmm0, xmm2
        W32(c.esi + 0x144u, c.xmm[0].u[0]);  // 00300C92 movss [esi+0x144], xmm0
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00300C9A movss xmm0, dword ptr [esp+0x1C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00300CA0 mulss xmm0, xmm1
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00300CA4 cvttss2si edx, xmm0
        c.edx = c.edx & 0xFFFFu;  // 00300CA8 and edx, 0xFFFF
        c.xmm[0].f[0] = float(int32_t(c.edx));  // 00300CAE cvtsi2ss xmm0, edx
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 00300CB2 mulss xmm0, xmm2
        W32(c.esi + 0x148u, c.xmm[0].u[0]);  // 00300CB6 movss [esi+0x148], xmm0
        W32(c.esi + 0x14Cu, c.xmm[0].u[0]);  // 00300CBE movss [esi+0x14C], xmm0
        c.esi = Pop(c);  // 00300CC6 pop esi
        c.esp = c.esp + 0xCu;  // 00300CC7 add esp, 0x0C
        return Ret(c);  // 00300CCA ret
    }
    if (c.eax == R32(0x97A6B0u)) {  // 00300CD1 jnz 0x00300CEE
        c.eax = R32(c.esi + 0x154u);  // 00300CD3 mov eax, [esi+0x154]
        W32(c.esi + 0x140u, 0x1u);  // 00300CD9 mov dword ptr [esi+0x140], 0x01
        W32(c.esi + 0x14Cu, c.eax);  // 00300CE3 mov [esi+0x14C], eax
        c.esi = Pop(c);  // 00300CE9 pop esi
        c.esp = c.esp + 0xCu;  // 00300CEA add esp, 0x0C
        return Ret(c);  // 00300CED ret
    }
    ua = c.eax; ub = R32(0x97A6B8u);
    Push(c, c.ebx);  // 00300CF4 push ebx
    if (ua == ub) {  // 00300CF5 jnz 0x00300D14
        c.ebx = c.esi + 0x140u;  // 00300CF7 lea ebx, [esi+0x140]
        c.esi = R32(c.esp + 0x24u);  // 00300CFD mov esi, [esp+0x24]
        Push(c, 0x0u);  // 00300D01 push 0x00
        W32(c.ebx, 0x1u);  // 00300D03 mov dword ptr [ebx], 0x01
        CallAt(c, 0x00204850, 0x00300D0E);  // 00300D09 call 0x00204850
        c.ebx = Pop(c);  // 00300D0E pop ebx
        c.esi = Pop(c);  // 00300D0F pop esi
        c.esp = c.esp + 0xCu;  // 00300D10 add esp, 0x0C
        return Ret(c);  // 00300D13 ret
    }
    if (c.eax == R32(0x97A6BCu)) {  // 00300D1A jnz 0x00300D2C
        c.ebx = Pop(c);  // 00300D1C pop ebx
        W32(c.esi + 0x140u, 0x3u);  // 00300D1D mov dword ptr [esi+0x140], 0x03
        c.esi = Pop(c);  // 00300D27 pop esi
        c.esp = c.esp + 0xCu;  // 00300D28 add esp, 0x0C
        return Ret(c);  // 00300D2B ret
    }
    if (c.eax == R32(0x97A6C0u)) {  // 00300D32 jnz 0x00300D44
        c.ebx = Pop(c);  // 00300D34 pop ebx
        W32(c.esi + 0x140u, 0x4u);  // 00300D35 mov dword ptr [esi+0x140], 0x04
        c.esi = Pop(c);  // 00300D3F pop esi
        c.esp = c.esp + 0xCu;  // 00300D40 add esp, 0x0C
        return Ret(c);  // 00300D43 ret
    }
    if (c.eax == R32(0x97A6C4u)) {  // 00300D4A jnz 0x00300D6A
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 00300D4C movss xmm0, dword ptr [esp+0x20]
        c.ebx = Pop(c);  // 00300D52 pop ebx
        W32(c.esi + 0x140u, 0x3u);  // 00300D53 mov dword ptr [esi+0x140], 0x03
        W32(c.esi + 0x150u, c.xmm[0].u[0]);  // 00300D5D movss [esi+0x150], xmm0
        c.esi = Pop(c);  // 00300D65 pop esi
        c.esp = c.esp + 0xCu;  // 00300D66 add esp, 0x0C
        return Ret(c);  // 00300D69 ret
    }
    if (c.eax == R32(0x97A6C8u)) {  // 00300D70 jnz 0x00300D82
        c.ebx = Pop(c);  // 00300D72 pop ebx
        W32(c.esi + 0x140u, 0x5u);  // 00300D73 mov dword ptr [esi+0x140], 0x05
        c.esi = Pop(c);  // 00300D7D pop esi
        c.esp = c.esp + 0xCu;  // 00300D7E add esp, 0x0C
        return Ret(c);  // 00300D81 ret
    }
    if (c.eax == R32(0x97A6CCu)) {  // 00300D88 jnz 0x00300D9A
        c.ebx = Pop(c);  // 00300D8A pop ebx
        W32(c.esi + 0x140u, 0x2u);  // 00300D8B mov dword ptr [esi+0x140], 0x02
        c.esi = Pop(c);  // 00300D95 pop esi
        c.esp = c.esp + 0xCu;  // 00300D96 add esp, 0x0C
        return Ret(c);  // 00300D99 ret
    }
    if (c.eax == R32(0x97A6D0u)) {  // 00300DA0 jnz 0x00300E01
        c.eax = R32(c.esp + 0x24u);  // 00300DA2 mov eax, [esp+0x24]
        W32(c.esi + 0x140u, 0x1u);  // 00300DA6 mov dword ptr [esi+0x140], 0x01
        LoadSS(c, 0, R32(c.eax));  // 00300DB0 movss xmm0, dword ptr [eax]
        c.ebx = c.esi + 0x140u;  // 00300DB4 lea ebx, [esi+0x140]
        c.esi = R32(c.esi);  // 00300DBA mov esi, [esi]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x140u);  // 00300DBC subss xmm0, [esi+0x140]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00300DC4 movss [esp+0x08], xmm0
        LoadSS(c, 0, R32(c.eax + 0x4u));  // 00300DCA movss xmm0, dword ptr [eax+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x144u);  // 00300DCF subss xmm0, [esi+0x144]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00300DD7 movss [esp+0x0C], xmm0
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 00300DDD movss xmm0, dword ptr [eax+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x148u);  // 00300DE2 subss xmm0, [esi+0x148]
        Push(c, 0x0u);  // 00300DEA push 0x00
        c.esi = c.esp + 0xCu;  // 00300DEC lea esi, [esp+0x0C]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00300DF0 movss [esp+0x14], xmm0
        CallAt(c, 0x00204850, 0x00300DFB);  // 00300DF6 call 0x00204850
        c.ebx = Pop(c);  // 00300DFB pop ebx
        c.esi = Pop(c);  // 00300DFC pop esi
        c.esp = c.esp + 0xCu;  // 00300DFD add esp, 0x0C
        return Ret(c);  // 00300E00 ret
    }
    if (c.eax == R32(0x97A6B4u)) {  // 00300E07 jnz 0x00300E13
        W32(c.esi + 0x140u, 0x0u);  // 00300E09 mov dword ptr [esi+0x140], 0x00
    }
    c.ebx = Pop(c);  // 00300E13 pop ebx
loc_00300E14:
    c.esi = Pop(c);  // 00300E14 pop esi
loc_00300E15:
    c.esp = c.esp + 0xCu;  // 00300E15 add esp, 0x0C
    return Ret(c);  // 00300E18 ret
}

// Ent_SpawnAtTag: an entity spawned at a tag of another (0x23aea0, 0x2e3780) with its model and links set (0x249160, 0x255220, 0x26a3c0)
void Ent_SpawnAtTag(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00307090 push ebp
    c.ebp = c.esp;  // 00307091 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00307093 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 00307096 sub esp, 0x54
    c.ecx = R32(c.ebp + 0x8u);  // 00307099 mov ecx, [ebp+0x08]
    Push(c, c.ebx);  // 0030709C push ebx
    c.eax = c.ecx;  // 0030709D mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0030709F and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 003070A9 push esi
    Push(c, c.edi);  // 003070AA push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0030723D;  // 003070AB jnl 0x0030723D
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003070B1 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003070B8 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030723D;  // 003070BD jnz 0x0030723D
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003070C3 mov eax, [eax*8+0x97A968]
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 003070CC mov [esp+0x14], eax
    if (ua == 0) goto loc_0030723D;  // 003070D0 jz 0x0030723D
    c.ecx = R32(c.ebp + 0xCu);  // 003070D6 mov ecx, [ebp+0x0C]
    c.edi = R32(c.ecx);  // 003070D9 mov edi, [ecx]
    if (c.edi == 0xFFFFFFFFu) goto loc_0030723D;  // 003070DE jz 0x0030723D
    c.esi = R32(c.eax + 0x248u);  // 003070E4 mov esi, [eax+0x248]
    if (c.esi == 0) goto loc_0030723D;  // 003070EC jz 0x0030723D
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x178u)))));  // 003070F2 movsx edx, word ptr [esi+0x178]
    c.ecx = R32(c.edx * 4 + 0x950A28u);  // 003070F9 mov ecx, [edx*4+0x950A28]
    W32(c.esp + 0x1Cu, c.ecx);  // 00307100 mov [esp+0x1C], ecx
    ua = uint32_t(R8(c.eax + 0x297u)); ub = 0x2u;
    c.ebx = c.esi + 0xC0u;  // 0030710B lea ebx, [esi+0xC0]
    if (ua == ub) {  // 00307111 jnz 0x00307120
        Push(c, 0x8319F4u);  // 00307113 push 0x8319F4
        CallAt(c, 0x002A93D0, 0x0030711D);  // 00307118 call 0x002A93D0
        c.esp = c.esp + 0x4u;  // 0030711D add esp, 0x04
    }
    c.ecx = c.edi;  // 00307120 mov ecx, edi
    c.edi = c.esi;  // 00307122 mov edi, esi
    CallAt(c, 0x00249160, 0x00307129);  // 00307124 call 0x00249160
    c.edx = R32(c.esi + 0x14u);  // 00307129 mov edx, [esi+0x14]
    W32(c.ebx, c.edx);  // 0030712C mov [ebx], edx
    c.eax = R32(c.esi + 0x18u);  // 0030712E mov eax, [esi+0x18]
    W32(c.ebx + 0x4u, c.eax);  // 00307131 mov [ebx+0x04], eax
    c.ecx = R32(c.esi + 0x1Cu);  // 00307134 mov ecx, [esi+0x1C]
    W32(c.ebx + 0x8u, c.ecx);  // 00307137 mov [ebx+0x08], ecx
    c.edx = R32(c.esi + 0x20u);  // 0030713A mov edx, [esi+0x20]
    W32(c.ebx + 0x20u, c.edx);  // 0030713D mov [ebx+0x20], edx
    c.eax = R32(c.esi + 0x24u);  // 00307140 mov eax, [esi+0x24]
    c.edi = c.ebx + 0x20u;  // 00307143 lea edi, [ebx+0x20]
    W32(c.ebx + 0x24u, c.eax);  // 00307146 mov [ebx+0x24], eax
    c.ecx = R32(c.esi + 0x28u);  // 00307149 mov ecx, [esi+0x28]
    c.eax = R32(c.esp + 0x14u);  // 0030714C mov eax, [esp+0x14]
    Push(c, c.edi);  // 00307150 push edi
    Push(c, c.ebx);  // 00307151 push ebx
    W32(c.ebx + 0x28u, c.ecx);  // 00307152 mov [ebx+0x28], ecx
    CallAt(c, 0x00255220, 0x0030715A);  // 00307155 call 0x00255220
    c.edx = R32(c.ebx);  // 0030715A mov edx, [ebx]
    W32(c.ebx + 0x10u, c.edx);  // 0030715C mov [ebx+0x10], edx
    c.eax = R32(c.ebx + 0x4u);  // 0030715F mov eax, [ebx+0x04]
    W32(c.ebx + 0x14u, c.eax);  // 00307162 mov [ebx+0x14], eax
    c.ecx = R32(c.ebx + 0x8u);  // 00307165 mov ecx, [ebx+0x08]
    W32(c.ebx + 0x18u, c.ecx);  // 00307168 mov [ebx+0x18], ecx
    c.edx = R32(c.edi);  // 0030716B mov edx, [edi]
    W32(c.ebx + 0x30u, c.edx);  // 0030716D mov [ebx+0x30], edx
    c.eax = R32(c.ebx + 0x24u);  // 00307170 mov eax, [ebx+0x24]
    W32(c.ebx + 0x34u, c.eax);  // 00307173 mov [ebx+0x34], eax
    c.ecx = R32(c.ebx + 0x28u);  // 00307176 mov ecx, [ebx+0x28]
    c.edx = c.ebx + 0x78u;  // 00307179 lea edx, [ebx+0x78]
    c.esp = c.esp + 0x8u;  // 0030717C add esp, 0x08
    W32(c.ebx + 0x38u, c.ecx);  // 0030717F mov [ebx+0x38], ecx
    c.edi = 0x9886F8u;  // 00307182 mov edi, 0x9886F8
    W32(c.esp + 0x18u, c.edx);  // 00307187 mov [esp+0x18], edx
    goto loc_00307190;  // 0030718B jmp 0x00307190
loc_00307190:
    c.eax = R32(c.esp + 0x14u);  // 00307190 mov eax, [esp+0x14]
    c.eax = R32(c.eax + 0x22Cu);  // 00307194 mov eax, [eax+0x22C]
    if (c.eax == 0) goto loc_003071CA;  // 0030719C jz 0x003071CA
    c.esi = R32(c.edi);  // 0030719E mov esi, [edi]
    CallAt(c, 0x0023AEA0, 0x003071A5);  // 003071A0 call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_003071CA;  // 003071A7 jl 0x003071CA
    c.edx = R32(c.esp + 0x14u);  // 003071A9 mov edx, [esp+0x14]
    c.ecx = c.esp + 0x20u;  // 003071AD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 003071B1 push ecx
    Push(c, c.eax);  // 003071B2 push eax
    Push(c, c.edx);  // 003071B3 push edx
    CallAt(c, 0x002E3780, 0x003071B9);  // 003071B4 call 0x002E3780
    c.eax = R32(c.esp + 0x24u);  // 003071B9 mov eax, [esp+0x24]
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 003071BD movss xmm0, dword ptr [esp+0x64]
    c.esp = c.esp + 0xCu;  // 003071C3 add esp, 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 003071C6 movss [eax], xmm0
loc_003071CA:
    c.ecx = R32(c.esp + 0x18u);  // 003071CA mov ecx, [esp+0x18]
    c.edi = c.edi + 0x4u;  // 003071CE add edi, 0x04
    c.ecx = c.ecx + 0x4u;  // 003071D1 add ecx, 0x04
    ua = c.edi; ub = 0x988710u;
    W32(c.esp + 0x18u, c.ecx);  // 003071DA mov [esp+0x18], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_00307190;  // 003071DE jl 0x00307190
    c.ecx = R32(c.esp + 0x1Cu);  // 003071E0 mov ecx, [esp+0x1C]
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x20u)));  // 003071E4 mov ax, word ptr [ecx+0x20]
    if ((c.eax & 0xFFFF) != 0x1u) {  // 003071EC jz 0x003071F4
        if ((c.eax & 0xFFFF) != 0x2u) goto loc_0030720A;  // 003071F2 jnz 0x0030720A
    }
    c.edx = R32(0x8DDA9Cu);  // 003071F4 mov edx, [0x008DDA9C]
    c.eax = R32(c.esp + 0x14u);  // 003071FA mov eax, [esp+0x14]
    Push(c, c.edx);  // 003071FE push edx
    Push(c, 0x0u);  // 003071FF push 0x00
    Push(c, c.eax);  // 00307201 push eax
    CallAt(c, 0x0026A3C0, 0x00307207);  // 00307202 call 0x0026A3C0
    c.esp = c.esp + 0xCu;  // 00307207 add esp, 0x0C
loc_0030720A:
    c.eax = R32(c.esp + 0x14u);  // 0030720A mov eax, [esp+0x14]
    c.esi = c.ebx + 0x20u;  // 0030720E lea esi, [ebx+0x20]
    Push(c, c.esi);  // 00307211 push esi
    Push(c, c.ebx);  // 00307212 push ebx
    CallAt(c, 0x00255220, 0x00307218);  // 00307213 call 0x00255220
    c.ecx = R32(c.ebx);  // 00307218 mov ecx, [ebx]
    W32(c.ebx + 0x10u, c.ecx);  // 0030721A mov [ebx+0x10], ecx
    c.edx = R32(c.ebx + 0x4u);  // 0030721D mov edx, [ebx+0x04]
    W32(c.ebx + 0x14u, c.edx);  // 00307220 mov [ebx+0x14], edx
    c.eax = R32(c.ebx + 0x8u);  // 00307223 mov eax, [ebx+0x08]
    W32(c.ebx + 0x18u, c.eax);  // 00307226 mov [ebx+0x18], eax
    c.ecx = R32(c.esi);  // 00307229 mov ecx, [esi]
    W32(c.ebx + 0x30u, c.ecx);  // 0030722B mov [ebx+0x30], ecx
    c.edx = R32(c.ebx + 0x24u);  // 0030722E mov edx, [ebx+0x24]
    W32(c.ebx + 0x34u, c.edx);  // 00307231 mov [ebx+0x34], edx
    c.eax = R32(c.ebx + 0x28u);  // 00307234 mov eax, [ebx+0x28]
    c.esp = c.esp + 0x8u;  // 00307237 add esp, 0x08
    W32(c.ebx + 0x38u, c.eax);  // 0030723A mov [ebx+0x38], eax
loc_0030723D:
    c.edi = Pop(c);  // 0030723D pop edi
    c.esi = Pop(c);  // 0030723E pop esi
    c.ebx = Pop(c);  // 0030723F pop ebx
    c.esp = c.ebp;  // 00307240 mov esp, ebp
    c.ebp = Pop(c);  // 00307242 pop ebp
    return Ret(c);  // 00307243 ret
}

// G_SpawnFromList: entities spawned from the level's spawn list: each one made (0x2d6ba0), matched by field (0x2f5cb0, 0x3075d0, 0x307550), and the rest freed through the entity bit set (0x14ca0, 0x14730, 0x14bd0, 0x95f49c+0x80c)
void G_SpawnFromList(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00307D40 push ebp
    c.ebp = c.esp;  // 00307D41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00307D43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x524u;  // 00307D46 sub esp, 0x524
    c.eax = R32(c.ebp + 0x8u);  // 00307D4C mov eax, [ebp+0x08]
    c.eax = R32(c.eax);  // 00307D4F mov eax, [eax]
    ua = c.eax;
    Push(c, c.ebx);  // 00307D53 push ebx
    Push(c, c.esi);  // 00307D54 push esi
    Push(c, c.edi);  // 00307D55 push edi
    if (ua != 0) {  // 00307D56 jz 0x00307D5D
        c.edx = c.eax + 0x6u;  // 00307D58 lea edx, [eax+0x06]
        goto loc_00307D5F;  // 00307D5B jmp 0x00307D5F
    }
    c.edx = 0u;  // 00307D5D xor edx, edx
loc_00307D5F:
    CallAt(c, 0x00292FE0, 0x00307D64);  // 00307D5F call 0x00292FE0
    c.esi = c.eax;  // 00307D64 mov esi, eax
    c.eax = R32(c.ebp + 0xCu);  // 00307D66 mov eax, [ebp+0x0C]
    if (c.eax == 0xD786B4Cu) {  // 00307D6E jnz 0x00307DA6
        Push(c, 0xFFFFFFFFu);  // 00307D70 push 0xFFFFFFFF
        c.eax = c.esp + 0xD4u;  // 00307D72 lea eax, [esp+0xD4]
        CallAt(c, 0x002D6BA0, 0x00307D7E);  // 00307D79 call 0x002D6BA0
        c.edi = R32(c.ebp + 0x10u);  // 00307D7E mov edi, [ebp+0x10]
        Push(c, c.esi);  // 00307D81 push esi
        Push(c, 0x268u);  // 00307D82 push 0x268
        CallAt(c, 0x002F5CB0, 0x00307D8C);  // 00307D87 call 0x002F5CB0
        c.esp = c.esp + 0x8u;  // 00307D8C add esp, 0x08
        c.ecx = c.esp + 0xD0u;  // 00307D8F lea ecx, [esp+0xD0]
        c.esi = c.eax;  // 00307D96 mov esi, eax
        CallAt(c, 0x002EDA30, 0x00307D9D);  // 00307D98 call 0x002EDA30
        c.eax = c.esi;  // 00307D9D mov eax, esi
        c.edi = Pop(c);  // 00307D9F pop edi
        c.esi = Pop(c);  // 00307DA0 pop esi
        c.ebx = Pop(c);  // 00307DA1 pop ebx
        c.esp = c.ebp;  // 00307DA2 mov esp, ebp
        c.ebp = Pop(c);  // 00307DA4 pop ebp
        return Ret(c);  // 00307DA5 ret
    }
    if (c.eax == 0xEE2890D4u) {  // 00307DAB jnz 0x00307DC4
        c.ecx = R32(c.ebp + 0x14u);  // 00307DAD mov ecx, [ebp+0x14]
        c.edi = R32(c.ebp + 0x10u);  // 00307DB0 mov edi, [ebp+0x10]
        Push(c, c.ecx);  // 00307DB3 push ecx
        Push(c, c.esi);  // 00307DB4 push esi
        CallAt(c, 0x00307650, 0x00307DBA);  // 00307DB5 call 0x00307650
        c.esp = c.esp + 0x8u;  // 00307DBA add esp, 0x08
        c.edi = Pop(c);  // 00307DBD pop edi
        c.esi = Pop(c);  // 00307DBE pop esi
        c.ebx = Pop(c);  // 00307DBF pop ebx
        c.esp = c.ebp;  // 00307DC0 mov esp, ebp
        c.ebp = Pop(c);  // 00307DC2 pop ebp
        return Ret(c);  // 00307DC3 ret
    }
    if (c.eax == 0xA106E9BDu) {  // 00307DC9 jnz 0x00307DE2
        c.edx = R32(c.ebp + 0x14u);  // 00307DCB mov edx, [ebp+0x14]
        c.edi = R32(c.ebp + 0x10u);  // 00307DCE mov edi, [ebp+0x10]
        Push(c, c.edx);  // 00307DD1 push edx
        Push(c, c.esi);  // 00307DD2 push esi
        CallAt(c, 0x003075D0, 0x00307DD8);  // 00307DD3 call 0x003075D0
        c.esp = c.esp + 0x8u;  // 00307DD8 add esp, 0x08
        c.edi = Pop(c);  // 00307DDB pop edi
        c.esi = Pop(c);  // 00307DDC pop esi
        c.ebx = Pop(c);  // 00307DDD pop ebx
        c.esp = c.ebp;  // 00307DDE mov esp, ebp
        c.ebp = Pop(c);  // 00307DE0 pop ebp
        return Ret(c);  // 00307DE1 ret
    }
    if (c.eax == 0x2D36ED4Eu) {  // 00307DE7 jnz 0x00307E00
        c.eax = R32(c.ebp + 0x14u);  // 00307DE9 mov eax, [ebp+0x14]
        c.edi = R32(c.ebp + 0x10u);  // 00307DEC mov edi, [ebp+0x10]
        Push(c, c.eax);  // 00307DEF push eax
        Push(c, c.esi);  // 00307DF0 push esi
        CallAt(c, 0x00307550, 0x00307DF6);  // 00307DF1 call 0x00307550
        c.esp = c.esp + 0x8u;  // 00307DF6 add esp, 0x08
        c.edi = Pop(c);  // 00307DF9 pop edi
        c.esi = Pop(c);  // 00307DFA pop esi
        c.ebx = Pop(c);  // 00307DFB pop ebx
        c.esp = c.ebp;  // 00307DFC mov esp, ebp
        c.ebp = Pop(c);  // 00307DFE pop ebp
        return Ret(c);  // 00307DFF ret
    }
    if (c.eax == 0x93C97595u) {  // 00307E05 jnz 0x00307E1E
        c.ecx = R32(c.ebp + 0x14u);  // 00307E07 mov ecx, [ebp+0x14]
        c.edi = R32(c.ebp + 0x10u);  // 00307E0A mov edi, [ebp+0x10]
        Push(c, c.ecx);  // 00307E0D push ecx
        Push(c, c.esi);  // 00307E0E push esi
        CallAt(c, 0x00307590, 0x00307E14);  // 00307E0F call 0x00307590
        c.esp = c.esp + 0x8u;  // 00307E14 add esp, 0x08
        c.edi = Pop(c);  // 00307E17 pop edi
        c.esi = Pop(c);  // 00307E18 pop esi
        c.ebx = Pop(c);  // 00307E19 pop ebx
        c.esp = c.ebp;  // 00307E1A mov esp, ebp
        c.ebp = Pop(c);  // 00307E1C pop ebp
        return Ret(c);  // 00307E1D ret
    }
    c.eax = c.esp + 0x28u;  // 00307E1E lea eax, [esp+0x28]
    c.edx = 0x97A8C0u;  // 00307E22 mov edx, 0x97A8C0
    c.edi = 0u;  // 00307E27 xor edi, edi
    CallAt(c, 0x00014CA0, 0x00307E2E);  // 00307E29 call 0x00014CA0
    c.esi = c.esp + 0x18u;  // 00307E2E lea esi, [esp+0x18]
    c.eax = c.esp + 0x28u;  // 00307E32 lea eax, [esp+0x28]
    CallAt(c, 0x00014730, 0x00307E3B);  // 00307E36 call 0x00014730
    c.ebx = R32(c.ebp + 0x10u);  // 00307E3B mov ebx, [ebp+0x10]
    c.edi = c.edi;  // 00307E3E mov edi, edi
loc_00307E40:
    c.eax = R32(c.esp + 0x24u);  // 00307E40 mov eax, [esp+0x24]
    if (c.eax == 0xFFFFFFFFu) {  // 00307E47 jnz 0x00307E4F
        if (R32(c.esp + 0x20u) == c.eax) goto loc_00307EC3;  // 00307E4D jz 0x00307EC3
    }
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00307E4F mov esi, [eax*8+0x97A968]
    c.ecx = R32(c.esi + 0x428u);  // 00307E56 mov ecx, [esi+0x428]
    if (c.ecx == 0) goto loc_00307E97;  // 00307E5E jz 0x00307E97
    c.edx = R32(c.ebp + 0x8u);  // 00307E60 mov edx, [ebp+0x08]
    c.eax = R32(c.edx);  // 00307E63 mov eax, [edx]
    if (c.eax != 0) {  // 00307E67 jz 0x00307E6E
        c.eax = c.eax + 0x6u;  // 00307E69 add eax, 0x06
        goto loc_00307E70;  // 00307E6C jmp 0x00307E70
    }
    c.eax = 0u;  // 00307E6E xor eax, eax
loc_00307E70:
    Push(c, c.eax);  // 00307E70 push eax
    c.eax = R32(c.ebp + 0xCu);  // 00307E71 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 00307E74 push eax
    Push(c, c.ecx);  // 00307E75 push ecx
    c.ecx = R32(0x95F49Cu);  // 00307E76 mov ecx, [0x0095F49C]
    CallAt(c, R32(c.ecx + 0x80Cu), 0x00307E82);  // 00307E7C call [ecx+0x80C]
    c.esp = c.esp + 0xCu;  // 00307E82 add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_00307E97;  // 00307E87 jz 0x00307E97
    if (c.ebx == 0) goto loc_00307EA2;  // 00307E8B jz 0x00307EA2
    c.edx = R32(c.esi + 0x224u);  // 00307E8D mov edx, [esi+0x224]
    W32(c.ebx + c.edi * 4, c.edx);  // 00307E93 mov [ebx+edi*4], edx
    c.edi = c.edi + 1u;  // 00307E96 inc edi
loc_00307E97:
    c.edx = c.esp + 0x18u;  // 00307E97 lea edx, [esp+0x18]
    CallAt(c, 0x00014BD0, 0x00307EA0);  // 00307E9B call 0x00014BD0
    goto loc_00307E40;  // 00307EA0 jmp 0x00307E40
loc_00307EA2:
    c.eax = R32(c.esi + 0x248u);  // 00307EA2 mov eax, [esi+0x248]
    if (c.eax != 0) {  // 00307EAA jz 0x00307EB6
        W32(c.eax + 0x200u, 0x1u);  // 00307EAC mov dword ptr [eax+0x200], 0x01
    }
    c.eax = R32(c.esi + 0x224u);  // 00307EB6 mov eax, [esi+0x224]
    c.edi = Pop(c);  // 00307EBC pop edi
    c.esi = Pop(c);  // 00307EBD pop esi
    c.ebx = Pop(c);  // 00307EBE pop ebx
    c.esp = c.ebp;  // 00307EBF mov esp, ebp
    c.ebp = Pop(c);  // 00307EC1 pop ebp
    return Ret(c);  // 00307EC2 ret
loc_00307EC3:
    c.eax = c.edi;  // 00307EC3 mov eax, edi
    c.edi = Pop(c);  // 00307EC5 pop edi
    c.esi = Pop(c);  // 00307EC6 pop esi
    c.ebx = Pop(c);  // 00307EC7 pop ebx
    c.esp = c.ebp;  // 00307EC8 mov esp, ebp
    c.ebp = Pop(c);  // 00307ECA pop ebp
    return Ret(c);  // 00307ECB ret
}

// HudManager_SetWidescreen: the HUD's elements laid out again for the screen width: each element's hide and show methods (+0x10, +0xc) called in turn
void HudManager_SetWidescreen(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x8D9D48u);  // 00311940 mov eax, [0x008D9D48]
    ua = c.eax;
    Push(c, c.esi);  // 00311947 push esi
    c.esi = c.ecx;  // 00311948 mov esi, ecx
    if (ua == 0) goto loc_00311AA5;  // 0031194A jz 0x00311AA5
    Push(c, 0x0u);  // 00311950 push 0x00
    CallAt(c, 0x00062FC0, 0x00311957);  // 00311952 call 0x00062FC0
    Push(c, 0x3u);  // 00311957 push 0x03
    CallAt(c, 0x0005E430, 0x0031195E);  // 00311959 call 0x0005E430
    c.eax = R32(c.esi + 0x4u);  // 0031195E mov eax, [esi+0x04]
    c.esp = c.esp + 0x8u;  // 00311961 add esp, 0x08
    if (c.eax == 0) goto loc_0031197B;  // 00311966 jz 0x0031197B
    c.ecx = c.eax;  // 00311968 mov ecx, eax
    c.eax = R32(c.ecx);  // 0031196A mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x0031196F);  // 0031196C call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_0031197B;  // 00311971 jz 0x0031197B
    c.ecx = R32(c.esi + 0x4u);  // 00311973 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx);  // 00311976 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x0031197B);  // 00311978 call [edx+0x0C]
loc_0031197B:
    c.eax = R32(c.esi + 0x8u);  // 0031197B mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_00311995;  // 00311980 jz 0x00311995
    c.ecx = c.eax;  // 00311982 mov ecx, eax
    c.eax = R32(c.ecx);  // 00311984 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x00311989);  // 00311986 call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_00311995;  // 0031198B jz 0x00311995
    c.ecx = R32(c.esi + 0x8u);  // 0031198D mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 00311990 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x00311995);  // 00311992 call [edx+0x0C]
loc_00311995:
    c.eax = R32(c.esi + 0xCu);  // 00311995 mov eax, [esi+0x0C]
    if (c.eax == 0) goto loc_003119AF;  // 0031199A jz 0x003119AF
    c.ecx = c.eax;  // 0031199C mov ecx, eax
    c.eax = R32(c.ecx);  // 0031199E mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x003119A3);  // 003119A0 call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_003119AF;  // 003119A5 jz 0x003119AF
    c.ecx = R32(c.esi + 0xCu);  // 003119A7 mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 003119AA mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x003119AF);  // 003119AC call [edx+0x0C]
loc_003119AF:
    c.eax = R32(c.esi + 0x10u);  // 003119AF mov eax, [esi+0x10]
    if (c.eax == 0) goto loc_003119C9;  // 003119B4 jz 0x003119C9
    c.ecx = c.eax;  // 003119B6 mov ecx, eax
    c.eax = R32(c.ecx);  // 003119B8 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x003119BD);  // 003119BA call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_003119C9;  // 003119BF jz 0x003119C9
    c.ecx = R32(c.esi + 0x10u);  // 003119C1 mov ecx, [esi+0x10]
    c.edx = R32(c.ecx);  // 003119C4 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x003119C9);  // 003119C6 call [edx+0x0C]
loc_003119C9:
    c.eax = R32(c.esi + 0x14u);  // 003119C9 mov eax, [esi+0x14]
    if (c.eax == 0) goto loc_003119E3;  // 003119CE jz 0x003119E3
    c.ecx = c.eax;  // 003119D0 mov ecx, eax
    c.eax = R32(c.ecx);  // 003119D2 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x003119D7);  // 003119D4 call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_003119E3;  // 003119D9 jz 0x003119E3
    c.ecx = R32(c.esi + 0x14u);  // 003119DB mov ecx, [esi+0x14]
    c.edx = R32(c.ecx);  // 003119DE mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x003119E3);  // 003119E0 call [edx+0x0C]
loc_003119E3:
    c.eax = R32(c.esi + 0x18u);  // 003119E3 mov eax, [esi+0x18]
    if (c.eax == 0) goto loc_003119FD;  // 003119E8 jz 0x003119FD
    c.ecx = c.eax;  // 003119EA mov ecx, eax
    c.eax = R32(c.ecx);  // 003119EC mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x003119F1);  // 003119EE call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_003119FD;  // 003119F3 jz 0x003119FD
    c.ecx = R32(c.esi + 0x18u);  // 003119F5 mov ecx, [esi+0x18]
    c.edx = R32(c.ecx);  // 003119F8 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x003119FD);  // 003119FA call [edx+0x0C]
loc_003119FD:
    c.eax = R32(c.esi + 0x30u);  // 003119FD mov eax, [esi+0x30]
    if (c.eax == 0) goto loc_00311A17;  // 00311A02 jz 0x00311A17
    c.ecx = c.eax;  // 00311A04 mov ecx, eax
    c.eax = R32(c.ecx);  // 00311A06 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x00311A0B);  // 00311A08 call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_00311A17;  // 00311A0D jz 0x00311A17
    c.ecx = R32(c.esi + 0x30u);  // 00311A0F mov ecx, [esi+0x30]
    c.edx = R32(c.ecx);  // 00311A12 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x00311A17);  // 00311A14 call [edx+0x0C]
loc_00311A17:
    c.eax = R32(c.esi + 0x38u);  // 00311A17 mov eax, [esi+0x38]
    if (c.eax == 0) goto loc_00311A31;  // 00311A1C jz 0x00311A31
    c.ecx = c.eax;  // 00311A1E mov ecx, eax
    c.eax = R32(c.ecx);  // 00311A20 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x00311A25);  // 00311A22 call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_00311A31;  // 00311A27 jz 0x00311A31
    c.ecx = R32(c.esi + 0x38u);  // 00311A29 mov ecx, [esi+0x38]
    c.edx = R32(c.ecx);  // 00311A2C mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x00311A31);  // 00311A2E call [edx+0x0C]
loc_00311A31:
    c.eax = R32(c.esi + 0x34u);  // 00311A31 mov eax, [esi+0x34]
    if (c.eax == 0) goto loc_00311A4B;  // 00311A36 jz 0x00311A4B
    c.ecx = c.eax;  // 00311A38 mov ecx, eax
    c.eax = R32(c.ecx);  // 00311A3A mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x00311A3F);  // 00311A3C call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_00311A4B;  // 00311A41 jz 0x00311A4B
    c.ecx = R32(c.esi + 0x34u);  // 00311A43 mov ecx, [esi+0x34]
    c.edx = R32(c.ecx);  // 00311A46 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x00311A4B);  // 00311A48 call [edx+0x0C]
loc_00311A4B:
    if (R32(c.esi + 0x5Cu) == 0x1u) {  // 00311A4F jnz 0x00311A59
        c.ecx = R32(c.esi + 0x24u);  // 00311A51 mov ecx, [esi+0x24]
        c.eax = R32(c.ecx);  // 00311A54 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0xCu), 0x00311A59);  // 00311A56 call [eax+0x0C]
    }
    if (R32(c.esi + 0x5Cu) == 0x2u) {  // 00311A5D jnz 0x00311A6F
        c.ecx = R32(c.esi + 0x1Cu);  // 00311A5F mov ecx, [esi+0x1C]
        c.edx = R32(c.ecx);  // 00311A62 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0xCu), 0x00311A67);  // 00311A64 call [edx+0x0C]
        c.ecx = R32(c.esi + 0x20u);  // 00311A67 mov ecx, [esi+0x20]
        c.eax = R32(c.ecx);  // 00311A6A mov eax, [ecx]
        CallAt(c, R32(c.eax + 0xCu), 0x00311A6F);  // 00311A6C call [eax+0x0C]
    }
    if (R32(c.esi + 0x5Cu) != 0x3u) goto loc_00311A91;  // 00311A73 jnz 0x00311A91
    c.eax = R32(c.esi + 0x28u);  // 00311A75 mov eax, [esi+0x28]
    if (c.eax != 0) {  // 00311A7A jz 0x00311A83
        c.ecx = c.eax;  // 00311A7C mov ecx, eax
        c.edx = R32(c.ecx);  // 00311A7E mov edx, [ecx]
        CallAt(c, R32(c.edx + 0xCu), 0x00311A83);  // 00311A80 call [edx+0x0C]
    }
    c.eax = R32(c.esi + 0x2Cu);  // 00311A83 mov eax, [esi+0x2C]
    if (c.eax == 0) goto loc_00311A91;  // 00311A88 jz 0x00311A91
    c.ecx = c.eax;  // 00311A8A mov ecx, eax
    c.eax = R32(c.ecx);  // 00311A8C mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xCu), 0x00311A91);  // 00311A8E call [eax+0x0C]
loc_00311A91:
    c.eax = R32(c.esi + 0x40u);  // 00311A91 mov eax, [esi+0x40]
    if (c.eax != 0) {  // 00311A96 jz 0x00311A9F
        c.ecx = c.eax;  // 00311A98 mov ecx, eax
        c.edx = R32(c.ecx);  // 00311A9A mov edx, [ecx]
        CallAt(c, R32(c.edx + 0xCu), 0x00311A9F);  // 00311A9C call [edx+0x0C]
    }
    c.esi = Pop(c);  // 00311A9F pop esi
    return Jump(c, 0x0005E730);  // 00311AA0 jmp 0x0005E730
loc_00311AA5:
    c.esi = Pop(c);  // 00311AA5 pop esi
    return Ret(c);  // 00311AA6 ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(002F76C0) { Ent_GiveWeapon(ctx); }
DECOMP_FUNC(00300390) { Ent_PlayDialogue(ctx); }
DECOMP_FUNC(00300BF0) { Ent_SetActorOrientation(ctx); }
DECOMP_FUNC(00307090) { Ent_SpawnAtTag(ctx); }
DECOMP_FUNC(00307D40) { G_SpawnFromList(ctx); }
DECOMP_FUNC(00311940) { HudManager_SetWidescreen(ctx); }

// ---- from game_small.cpp ----
// Small game functions: server set-up, entity script methods (look targets, turning, sounds, spawning), HUD
// elements, rumble, and front-end menus, dialogs and movie streams.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// Scr_TeamFromString: the team number of the script string (esi) written to edi (0..5 by name); false and 0 for an unknown name
void Scr_TeamFromString(X86Context& c) {
    Push(c, c.esi);  // 002F4A50 push esi
    Push(c, 0x984B08u);  // 002F4A51 push 0x984B08
    CallAt(c, 0x0011D820, 0x002F4A5B);  // 002F4A56 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002F4A5B add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 002F4A60 jz 0x002F4A6B
        W32(c.edi, 0x0u);  // 002F4A62 mov dword ptr [edi], 0x00
        SetLow8(c.eax, 0x1u);  // 002F4A68 mov al, 0x01
        return Ret(c);  // 002F4A6A ret
    }
    Push(c, c.esi);  // 002F4A6B push esi
    Push(c, 0x984AC4u);  // 002F4A6C push 0x984AC4
    CallAt(c, 0x0011D820, 0x002F4A76);  // 002F4A71 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002F4A76 add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 002F4A7B jz 0x002F4A86
        W32(c.edi, 0x1u);  // 002F4A7D mov dword ptr [edi], 0x01
        SetLow8(c.eax, 0x1u);  // 002F4A83 mov al, 0x01
        return Ret(c);  // 002F4A85 ret
    }
    Push(c, c.esi);  // 002F4A86 push esi
    Push(c, 0x984B74u);  // 002F4A87 push 0x984B74
    CallAt(c, 0x0011D820, 0x002F4A91);  // 002F4A8C call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002F4A91 add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 002F4A96 jz 0x002F4AA1
        W32(c.edi, 0x2u);  // 002F4A98 mov dword ptr [edi], 0x02
        SetLow8(c.eax, 0x1u);  // 002F4A9E mov al, 0x01
        return Ret(c);  // 002F4AA0 ret
    }
    Push(c, c.esi);  // 002F4AA1 push esi
    Push(c, 0x984B04u);  // 002F4AA2 push 0x984B04
    CallAt(c, 0x0011D820, 0x002F4AAC);  // 002F4AA7 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002F4AAC add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 002F4AB1 jz 0x002F4ABC
        W32(c.edi, 0x3u);  // 002F4AB3 mov dword ptr [edi], 0x03
        SetLow8(c.eax, 0x1u);  // 002F4AB9 mov al, 0x01
        return Ret(c);  // 002F4ABB ret
    }
    Push(c, c.esi);  // 002F4ABC push esi
    Push(c, 0x984AE0u);  // 002F4ABD push 0x984AE0
    CallAt(c, 0x0011D820, 0x002F4AC7);  // 002F4AC2 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002F4AC7 add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 002F4ACC jz 0x002F4AD7
        W32(c.edi, 0x4u);  // 002F4ACE mov dword ptr [edi], 0x04
        SetLow8(c.eax, 0x1u);  // 002F4AD4 mov al, 0x01
        return Ret(c);  // 002F4AD6 ret
    }
    Push(c, c.esi);  // 002F4AD7 push esi
    Push(c, 0x984B48u);  // 002F4AD8 push 0x984B48
    CallAt(c, 0x0011D820, 0x002F4AE2);  // 002F4ADD call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002F4AE2 add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 002F4AE7 jz 0x002F4AF2
        W32(c.edi, 0x5u);  // 002F4AE9 mov dword ptr [edi], 0x05
        SetLow8(c.eax, 0x1u);  // 002F4AEF mov al, 0x01
        return Ret(c);  // 002F4AF1 ret
    }
    W32(c.edi, 0x0u);  // 002F4AF2 mov dword ptr [edi], 0x00
    SetLow8(c.eax, (0u));  // 002F4AF8 xor al, al
    return Ret(c);  // 002F4AFA ret
}

// SetFlag95F91F_IfZero: the flag 0x95f91f set to whether the argument byte is 0
void SetFlag95F91F_IfZero(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 002F5140 mov al, [esp+0x04]
    // test al, al
    SetLow8(c.eax, (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) == 0) ? 1u : 0u);  // 002F5146 setz al
    W8(0x95F91Fu, uint8_t((c.eax & 0xFF)));  // 002F5149 mov [0x0095F91F], al
    return Ret(c);  // 002F514E ret
}

// HudElem_SetDefaultScale: the float at +0x34 of the HUD element set to 0x82eed0 when there is one
void HudElem_SetDefaultScale(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F60F0 mov eax, [esp+0x04]
    // test eax, eax
    if (c.eax != 0) {  // 002F60F6 jz 0x002F6105
        LoadSS(c, 0, R32(0x82EED0u));  // 002F60F8 movss xmm0, dword ptr [0x0082EED0]
        W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 002F6100 movss [eax+0x34], xmm0
    }
    return Ret(c);  // 002F6105 ret
}

// GScr_ClearLookTarget: entity method: the look target of the entity's actor (+0x248) cleared, for a valid handle
void GScr_ClearLookTarget(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6950 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6954 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6956 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 002F6960 jnl 0x002F69C6
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6962 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 002F6969 shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 002F696E jnz 0x002F69C6
            return Ret(c);  // 002F69C6 ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6970 mov eax, [eax*8+0x97A968]
        c.ecx = 0u;  // 002F6977 xor ecx, ecx
        // cmp eax, ecx
        if (c.eax == c.ecx) {  // 002F697B jz 0x002F69C6
            return Ret(c);  // 002F69C6 ret
        }
        c.eax = R32(c.eax + 0x248u);  // 002F697D mov eax, [eax+0x248]
        // cmp eax, ecx
        if (c.eax == c.ecx) {  // 002F6985 jz 0x002F69C6
            return Ret(c);  // 002F69C6 ret
        }
        c.xmm[0] = X86Xmm{};  // 002F6987 xorps xmm0, xmm0
        W32(c.eax + 0x1C8u, c.ecx);  // 002F698A mov [eax+0x1C8], ecx
        W32(c.eax + 0x1CCu, c.ecx);  // 002F6990 mov [eax+0x1CC], ecx
        W32(c.eax + 0x1D0u, c.xmm[0].u[0]);  // 002F6996 movss [eax+0x1D0], xmm0
        W32(c.eax + 0x1D4u, c.xmm[0].u[0]);  // 002F699E movss [eax+0x1D4], xmm0
        W32(c.eax + 0x1D8u, c.xmm[0].u[0]);  // 002F69A6 movss [eax+0x1D8], xmm0
        W32(c.eax + 0x1DCu, c.xmm[0].u[0]);  // 002F69AE movss [eax+0x1DC], xmm0
        W32(c.eax + 0x1E0u, c.xmm[0].u[0]);  // 002F69B6 movss [eax+0x1E0], xmm0
        W32(c.eax + 0x1E4u, c.xmm[0].u[0]);  // 002F69BE movss [eax+0x1E4], xmm0
    }
    return Ret(c);  // 002F69C6 ret
}

// GScr_SetLookAtPoint: entity method: the actor's look target set to the point (an error when the actor cannot look)
void GScr_SetLookAtPoint(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6AC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6AC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6AC6 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 002F6AD0 jnl 0x002F6B69
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6AD6 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 002F6ADD shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 002F6AE2 jnz 0x002F6B69
            return Ret(c);  // 002F6B69 ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6AE8 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 002F6AF1 jz 0x002F6B69
            return Ret(c);  // 002F6B69 ret
        }
        Push(c, c.esi);  // 002F6AF3 push esi
        c.esi = R32(c.eax + 0x248u);  // 002F6AF4 mov esi, [eax+0x248]
        // test esi, esi
        if (c.esi != 0) {  // 002F6AFC jz 0x002F6B68
            c.xmm[1].f[0] = float(int32_t(R32(c.eax + 0x350u)));  // 002F6AFE cvtsi2ss xmm1, [eax+0x350]
            c.xmm[0] = X86Xmm{};  // 002F6B06 xorps xmm0, xmm0
            // comiss xmm0, xmm1
            if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {  // 002F6B0C jb 0x002F6B1E
                Push(c, 0x831938u);  // 002F6B0E push 0x831938
                CallAt(c, 0x002A93D0, 0x002F6B18);  // 002F6B13 call 0x002A93D0
                c.xmm[0] = X86Xmm{};  // 002F6B18 xorps xmm0, xmm0
                c.esp = c.esp + 0x4u;  // 002F6B1B add esp, 0x04
            }
            c.eax = R32(c.esp + 0xCu);  // 002F6B1E mov eax, [esp+0x0C]
            W32(c.esi + 0x1C8u, 0x1u);  // 002F6B22 mov dword ptr [esi+0x1C8], 0x01
            W32(c.esi + 0x1CCu, 0x0u);  // 002F6B2C mov dword ptr [esi+0x1CC], 0x00
            c.ecx = R32(c.eax);  // 002F6B36 mov ecx, [eax]
            W32(c.esi + 0x1D0u, c.ecx);  // 002F6B38 mov [esi+0x1D0], ecx
            c.edx = R32(c.eax + 0x4u);  // 002F6B3E mov edx, [eax+0x04]
            W32(c.esi + 0x1D4u, c.edx);  // 002F6B41 mov [esi+0x1D4], edx
            c.eax = R32(c.eax + 0x8u);  // 002F6B47 mov eax, [eax+0x08]
            W32(c.esi + 0x1D8u, c.eax);  // 002F6B4A mov [esi+0x1D8], eax
            W32(c.esi + 0x1DCu, c.xmm[0].u[0]);  // 002F6B50 movss [esi+0x1DC], xmm0
            W32(c.esi + 0x1E0u, c.xmm[0].u[0]);  // 002F6B58 movss [esi+0x1E0], xmm0
            W32(c.esi + 0x1E4u, c.xmm[0].u[0]);  // 002F6B60 movss [esi+0x1E4], xmm0
        }
        c.esi = Pop(c);  // 002F6B68 pop esi
    }
    return Ret(c);  // 002F6B69 ret
}

// GScr_ClearAimFlag: entity method: the word +0x200 of the entity's actor cleared, for a valid handle
void GScr_ClearAimFlag(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6CF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6CF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6CF6 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 002F6D00 jnl 0x002F6D2F
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6D02 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 002F6D09 shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 002F6D0E jnz 0x002F6D2F
            return Ret(c);  // 002F6D2F ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6D10 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 002F6D19 jz 0x002F6D2F
            return Ret(c);  // 002F6D2F ret
        }
        c.eax = R32(c.eax + 0x248u);  // 002F6D1B mov eax, [eax+0x248]
        // test eax, eax
        if (c.eax == 0) {  // 002F6D23 jz 0x002F6D2F
            return Ret(c);  // 002F6D2F ret
        }
        W32(c.eax + 0x200u, 0x0u);  // 002F6D25 mov dword ptr [eax+0x200], 0x00
    }
    return Ret(c);  // 002F6D2F ret
}

// GScr_SetTurnSpeed: entity method: the actor's turn speed set from the argument (scaled by 0x83ee64), mode 2 (an error when it has no actor)
void GScr_SetTurnSpeed(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6F40 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6F44 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6F46 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 002F6F50 jnl 0x002F6FAD
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6F52 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 002F6F59 shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 002F6F5E jnz 0x002F6FAD
            return Ret(c);  // 002F6FAD ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6F60 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 002F6F69 jz 0x002F6FAD
            return Ret(c);  // 002F6FAD ret
        }
        Push(c, c.esi);  // 002F6F6B push esi
        c.esi = R32(c.eax + 0x248u);  // 002F6F6C mov esi, [eax+0x248]
        // test esi, esi
        if (c.esi != 0) {  // 002F6F74 jz 0x002F6FAC
            // cmp byte ptr [eax+0x297], 0x02
            if ((uint32_t(R8(c.eax + 0x297u)) & 0xFFu) == (0x2u & 0xFFu)) {  // 002F6F7D jnz 0x002F6F8C
                Push(c, 0x8319F4u);  // 002F6F7F push 0x8319F4
                CallAt(c, 0x002A93D0, 0x002F6F89);  // 002F6F84 call 0x002A93D0
                c.esp = c.esp + 0x4u;  // 002F6F89 add esp, 0x04
            }
            LoadSS(c, 0, R32(c.esp + 0xCu));  // 002F6F8C movss xmm0, dword ptr [esp+0x0C]
            c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE64u);  // 002F6F92 mulss xmm0, [0x0083EE64]
            W32(c.esi + 0x1B0u, 0x2u);  // 002F6F9A mov dword ptr [esi+0x1B0], 0x02
            W32(c.esi + 0x1B8u, c.xmm[0].u[0]);  // 002F6FA4 movss [esi+0x1B8], xmm0
        }
        c.esi = Pop(c);  // 002F6FAC pop esi
    }
    return Ret(c);  // 002F6FAD ret
}

// GScr_SetTurnRange: entity method: the actor's turn range set from the two arguments (scaled by 0x83ee64), mode 2
void GScr_SetTurnRange(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6FB0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6FB4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6FB6 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 002F6FC0 jnl 0x002F7033
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6FC2 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 002F6FC9 shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 002F6FCE jnz 0x002F7033
            return Ret(c);  // 002F7033 ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6FD0 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 002F6FD9 jz 0x002F7033
            return Ret(c);  // 002F7033 ret
        }
        Push(c, c.esi);  // 002F6FDB push esi
        c.esi = R32(c.eax + 0x248u);  // 002F6FDC mov esi, [eax+0x248]
        // test esi, esi
        if (c.esi != 0) {  // 002F6FE4 jz 0x002F7032
            // cmp byte ptr [eax+0x297], 0x02
            if ((uint32_t(R8(c.eax + 0x297u)) & 0xFFu) == (0x2u & 0xFFu)) {  // 002F6FED jnz 0x002F6FFC
                Push(c, 0x8319F4u);  // 002F6FEF push 0x8319F4
                CallAt(c, 0x002A93D0, 0x002F6FF9);  // 002F6FF4 call 0x002A93D0
                c.esp = c.esp + 0x4u;  // 002F6FF9 add esp, 0x04
            }
            LoadSS(c, 0, R32(0x83EE64u));  // 002F6FFC movss xmm0, dword ptr [0x0083EE64]
            LoadSS(c, 1, R32(c.esp + 0xCu));  // 002F7004 movss xmm1, dword ptr [esp+0x0C]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002F700A mulss xmm1, xmm0
            W32(c.esi + 0x1B4u, c.xmm[1].u[0]);  // 002F700E movss [esi+0x1B4], xmm1
            LoadSS(c, 1, R32(c.esp + 0x10u));  // 002F7016 movss xmm1, dword ptr [esp+0x10]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002F701C mulss xmm1, xmm0
            W32(c.esi + 0x1B0u, 0x1u);  // 002F7020 mov dword ptr [esi+0x1B0], 0x01
            W32(c.esi + 0x1B8u, c.xmm[1].u[0]);  // 002F702A movss [esi+0x1B8], xmm1
        }
        c.esi = Pop(c);  // 002F7032 pop esi
    }
    return Ret(c);  // 002F7033 ret
}

// GScr_GetEntityScriptObject: the script object (+0x224) of the entity the handle names; 0 for a bad handle
void GScr_GetEntityScriptObject(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9AD0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9AD4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9AD6 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 002F9AE0 jnl 0x002F9AFB
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9AE2 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 002F9AE9 shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 002F9AEE jnz 0x002F9AFB
            c.eax = 0u;  // 002F9AFB xor eax, eax
            return Ret(c);  // 002F9AFD ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9AF0 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax != 0) {  // 002F9AF9 jnz 0x002F9AFE
            c.eax = R32(c.eax + 0x224u);  // 002F9AFE mov eax, [eax+0x224]
            return Ret(c);  // 002F9B04 ret
        }
    }
    c.eax = 0u;  // 002F9AFB xor eax, eax
    return Ret(c);  // 002F9AFD ret
    c.eax = R32(c.eax + 0x224u);  // 002F9AFE mov eax, [eax+0x224]
    return Ret(c);  // 002F9B04 ret
}

// Entity_SetOriginReset: the entity's origin set to the vector (also kept at +0x150), its velocity and angular speed cleared
void Entity_SetOriginReset(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FB160 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0xCu);  // 002FB164 mov ecx, [esp+0x0C]
    c.edx = R32(c.ecx);  // 002FB168 mov edx, [ecx]
    c.xmm[0] = X86Xmm{};  // 002FB16A xorps xmm0, xmm0
    W32(c.eax + 0x44u, c.edx);  // 002FB16D mov [eax+0x44], edx
    c.edx = R32(c.ecx + 0x4u);  // 002FB170 mov edx, [ecx+0x04]
    W32(c.eax + 0x48u, c.edx);  // 002FB173 mov [eax+0x48], edx
    c.edx = R32(c.ecx + 0x8u);  // 002FB176 mov edx, [ecx+0x08]
    W32(c.eax + 0x4Cu, c.edx);  // 002FB179 mov [eax+0x4C], edx
    c.edx = 0u;  // 002FB17C xor edx, edx
    W32(c.eax + 0x38u, c.edx);  // 002FB17E mov [eax+0x38], edx
    W32(c.eax + 0x3Cu, c.edx);  // 002FB181 mov [eax+0x3C], edx
    W32(c.eax + 0x40u, c.edx);  // 002FB184 mov [eax+0x40], edx
    W32(c.eax + 0x58u, c.xmm[0].u[0]);  // 002FB187 movss [eax+0x58], xmm0
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 002FB18C movss [eax+0x54], xmm0
    W32(c.eax + 0x50u, c.xmm[0].u[0]);  // 002FB191 movss [eax+0x50], xmm0
    c.edx = R32(c.ecx);  // 002FB196 mov edx, [ecx]
    W32(c.eax + 0x150u, c.edx);  // 002FB198 mov [eax+0x150], edx
    c.edx = R32(c.ecx + 0x4u);  // 002FB19E mov edx, [ecx+0x04]
    W32(c.eax + 0x154u, c.edx);  // 002FB1A1 mov [eax+0x154], edx
    c.ecx = R32(c.ecx + 0x8u);  // 002FB1A7 mov ecx, [ecx+0x08]
    W32(c.eax + 0x158u, c.ecx);  // 002FB1AA mov [eax+0x158], ecx
    return Ret(c);  // 002FB1B0 ret
}

// GScr_SetAnimTreeFlags: entity method: the anim tree's flags word (+0x4a of +0x244) set from the argument and passed on (0x200a00) when it has a tree
void GScr_SetAnimTreeFlags(X86Context& c) {
    uint32_t flags_a = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FD420 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FD424 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FD426 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 002FD430 jnl 0x002FD481
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FD432 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 002FD439 shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 002FD43E jnz 0x002FD481
            return Ret(c);  // 002FD481 ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FD440 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 002FD449 jz 0x002FD481
            return Ret(c);  // 002FD481 ret
        }
        c.ecx = R32(c.eax + 0x244u);  // 002FD44B mov ecx, [eax+0x244]
        // test ecx, ecx
        if (c.ecx == 0) {  // 002FD453 jz 0x002FD481
            return Ret(c);  // 002FD481 ret
        }
        c.edx = R32(c.esp + 0x8u);  // 002FD455 mov edx, [esp+0x08]
        SetLow16(c.edx, uint32_t(R16(c.edx)));  // 002FD459 mov dx, [edx]
        W16(c.ecx + 0x4Au, uint16_t((c.edx & 0xFFFF)));  // 002FD45C mov [ecx+0x4A], dx
        c.ecx = R32(c.eax + 0x23Cu);  // 002FD460 mov ecx, [eax+0x23C]
        flags_a = c.ecx;  // 002FD466 test ecx, ecx
        W16(c.esp + 0x4u, uint16_t((c.edx & 0xFFFF)));  // 002FD468 mov [esp+0x04], dx
        if (flags_a != 0) {  // 002FD46D jnz 0x002FD481
            return Ret(c);  // 002FD481 ret
        }
        c.ecx = R32(c.esp + 0x4u);  // 002FD46F mov ecx, [esp+0x04]
        Push(c, c.ebx);  // 002FD473 push ebx
        c.ebx = R32(c.eax + 0x244u);  // 002FD474 mov ebx, [eax+0x244]
        Push(c, c.ecx);  // 002FD47A push ecx
        CallAt(c, 0x00200A00, 0x002FD480);  // 002FD47B call 0x00200A00
        c.ebx = Pop(c);  // 002FD480 pop ebx
    }
    return Ret(c);  // 002FD481 ret
}

// Vehicle_DrawCountWarning: the warning text drawn when the active vehicle list (0x95f4a4) is not complete
void Vehicle_DrawCountWarning(X86Context& c) {
    c.ecx = R32(0x95F4A4u);  // 002FD6E0 mov ecx, [0x0095F4A4]
    c.esp = c.esp - 0x10u;  // 002FD6E6 sub esp, 0x10
    // test ecx, ecx
    if (c.ecx != 0) {  // 002FD6EB jz 0x002FD735
        CallAt(c, 0x000445D0, 0x002FD6F2);  // 002FD6ED call 0x000445D0
        // test al, al
        if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) == 0) {  // 002FD6F4 jz 0x002FD735
            c.esp = c.esp + 0x10u;  // 002FD735 add esp, 0x10
            return Ret(c);  // 002FD738 ret
        }
        LoadSS(c, 0, R32(0x83EB20u));  // 002FD6F6 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[1] = X86Xmm{};  // 002FD6FE xorps xmm1, xmm1
        Push(c, 0x3F800000u);  // 002FD701 push 0x3F800000
        Push(c, 0x0u);  // 002FD706 push 0x00
        Push(c, 0x14u);  // 002FD708 push 0x14
        Push(c, 0x14u);  // 002FD70A push 0x14
        Push(c, 0x83234Cu);  // 002FD70C push 0x83234C
        c.eax = c.esp + 0x14u;  // 002FD711 lea eax, [esp+0x14]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002FD715 movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002FD71B movss [esp+0x18], xmm1
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 002FD721 movss [esp+0x1C], xmm1
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002FD727 movss [esp+0x20], xmm0
        CallAt(c, 0x0023BF30, 0x002FD732);  // 002FD72D call 0x0023BF30
        c.esp = c.esp + 0x14u;  // 002FD732 add esp, 0x14
    }
    c.esp = c.esp + 0x10u;  // 002FD735 add esp, 0x10
    return Ret(c);  // 002FD738 ret
}

// Scr_FreeStrings: the script string table (0x95f4cc in esi) freed (0x2c8bc0)
void Scr_FreeStrings(X86Context& c) {
    Push(c, c.esi);  // 002FF840 push esi
    c.esi = R32(0x95F4CCu);  // 002FF841 mov esi, [0x0095F4CC]
    CallAt(c, 0x002C8BC0, 0x002FF84C);  // 002FF847 call 0x002C8BC0
    c.esi = Pop(c);  // 002FF84C pop esi
    return Ret(c);  // 002FF84D ret
}

// GScr_StopSoundOnEntity: entity method: the entity's sound stopped (0x2cf330), its sound object made when missing
void GScr_StopSoundOnEntity(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.ecx = R32(c.esp + 0x4u);  // 003019B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003019B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003019B6 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 003019C0 jnl 0x00301A47
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003019C6 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 003019CD shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 003019D2 jnz 0x00301A47
            return Ret(c);  // 00301A47 ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 003019D4 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 003019DD jz 0x00301A47
            return Ret(c);  // 00301A47 ret
        }
        c.ecx = uint32_t(R8(c.eax));  // 003019DF movzx ecx, byte ptr [eax]
        flags_a = c.ecx; c.ecx = c.ecx - 0xBu; flags_b = 0xBu;  // 003019E2 sub ecx, 0x0B
        Push(c, c.esi);  // 003019E5 push esi
        if (flags_a == flags_b) {  // 003019E6 jnz 0x00301A14
            c.esi = R32(c.eax + 0x240u);  // 003019E8 mov esi, [eax+0x240]
            c.eax = R32(c.esi);  // 003019EE mov eax, [esi]
            c.ecx = R32(c.eax + 0x254u);  // 003019F0 mov ecx, [eax+0x254]
            // test ecx, ecx
            if (c.ecx == 0) {  // 003019F8 jnz 0x00301A12
                c.ecx = R32(0x987A90u);  // 003019FA mov ecx, [0x00987A90]
                Push(c, c.ecx);  // 00301A00 push ecx
                Push(c, c.eax);  // 00301A01 push eax
                CallAt(c, 0x002C4A00, 0x00301A07);  // 00301A02 call 0x002C4A00
                c.edx = R32(c.esi);  // 00301A07 mov edx, [esi]
                c.esp = c.esp + 0x8u;  // 00301A09 add esp, 0x08
                W32(c.edx + 0x254u, c.eax);  // 00301A0C mov [edx+0x254], eax
            }
            c.eax = R32(c.esi);  // 00301A12 mov eax, [esi]
        }
        c.ecx = uint32_t(R8(c.esp + 0x20u));  // 00301A14 movzx ecx, byte ptr [esp+0x20]
        c.esi = R32(c.eax + 0x254u);  // 00301A19 mov esi, [eax+0x254]
        c.edx = R32(c.esp + 0x1Cu);  // 00301A1F mov edx, [esp+0x1C]
        c.eax = R32(c.esp + 0x18u);  // 00301A23 mov eax, [esp+0x18]
        Push(c, c.ecx);  // 00301A27 push ecx
        c.ecx = R32(c.esp + 0x18u);  // 00301A28 mov ecx, [esp+0x18]
        Push(c, 0x0u);  // 00301A2C push 0x00
        Push(c, 0x0u);  // 00301A2E push 0x00
        Push(c, c.edx);  // 00301A30 push edx
        c.edx = uint32_t(R16(c.esp + 0x20u));  // 00301A31 movzx edx, word ptr [esp+0x20]
        Push(c, c.eax);  // 00301A36 push eax
        c.eax = uint32_t(R16(c.esp + 0x20u));  // 00301A37 movzx eax, word ptr [esp+0x20]
        Push(c, c.ecx);  // 00301A3C push ecx
        Push(c, c.edx);  // 00301A3D push edx
        CallAt(c, 0x002CF330, 0x00301A43);  // 00301A3E call 0x002CF330
        c.esp = c.esp + 0x1Cu;  // 00301A43 add esp, 0x1C
        c.esi = Pop(c);  // 00301A46 pop esi
    }
    return Ret(c);  // 00301A47 ret
}

// GScr_PlaySoundAtVolume: entity method: a sound played at the entity's position, the volume clamped at 0x83eb4c
void GScr_PlaySoundAtVolume(X86Context& c) {
    float flags_fa = 0;
    float flags_fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00301A50 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00301A54 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301A56 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 00301A60 jnl 0x00301AE6
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301A66 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 00301A6D shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 00301A72 jnz 0x00301AE6
            return Ret(c);  // 00301AE6 ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 00301A74 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 00301A7D jz 0x00301AE6
            return Ret(c);  // 00301AE6 ret
        }
        Push(c, c.edi);  // 00301A7F push edi
        c.edi = R32(c.esp + 0xCu);  // 00301A80 mov edi, [esp+0x0C]
        // cmp edi, 0xFFFFFFFF
        if (c.edi != 0xFFFFFFFFu) {  // 00301A87 jz 0x00301AE5
            Push(c, c.ebx);  // 00301A89 push ebx
            Push(c, c.esi);  // 00301A8A push esi
            CallAt(c, 0x00252BD0, 0x00301A90);  // 00301A8B call 0x00252BD0
            LoadSS(c, 2, R32(c.esp + 0x18u));  // 00301A90 movss xmm2, dword ptr [esp+0x18]
            LoadSS(c, 0, R32(0x83EB4Cu));  // 00301A96 movss xmm0, dword ptr [0x0083EB4C]
            flags_fa = c.xmm[0].f[0]; flags_fb = c.xmm[2].f[0];  // 00301A9E comiss xmm0, xmm2
            c.esi = c.eax;  // 00301AA1 mov esi, eax
            W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00301AA3 movss [esp+0x10], xmm2
            c.edi = (c.edi & 0xFFFF);  // 00301AA9 movzx edi, di
            if (flags_fa > flags_fb) {  // 00301AAC jbe 0x00301AB7
                c.xmm[2] = X86Xmm{};  // 00301AAE xorps xmm2, xmm2
                W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00301AB1 movss [esp+0x10], xmm2
            }
            c.ebx = R32(c.esp + 0x1Cu);  // 00301AB7 mov ebx, [esp+0x1C]
            Push(c, c.ebx);  // 00301ABB push ebx
            Push(c, c.edi);  // 00301ABC push edi
            Push(c, c.esi);  // 00301ABD push esi
            CallAt(c, 0x002C3BD0, 0x00301AC3);  // 00301ABE call 0x002C3BD0
            c.eax = uint32_t(R8(c.esp + 0x30u));  // 00301AC3 movzx eax, byte ptr [esp+0x30]
            c.ecx = R32(c.esp + 0x2Cu);  // 00301AC8 mov ecx, [esp+0x2C]
            c.edx = R32(c.esp + 0x1Cu);  // 00301ACC mov edx, [esp+0x1C]
            Push(c, c.eax);  // 00301AD0 push eax
            Push(c, 0x0u);  // 00301AD1 push 0x00
            Push(c, 0x0u);  // 00301AD3 push 0x00
            Push(c, c.ecx);  // 00301AD5 push ecx
            Push(c, c.ebx);  // 00301AD6 push ebx
            Push(c, c.edx);  // 00301AD7 push edx
            Push(c, c.esi);  // 00301AD8 push esi
            c.eax = c.edi;  // 00301AD9 mov eax, edi
            CallAt(c, 0x002CF090, 0x00301AE0);  // 00301ADB call 0x002CF090
            c.esp = c.esp + 0x28u;  // 00301AE0 add esp, 0x28
            c.esi = Pop(c);  // 00301AE3 pop esi
            c.ebx = Pop(c);  // 00301AE4 pop ebx
        }
        c.edi = Pop(c);  // 00301AE5 pop edi
    }
    return Ret(c);  // 00301AE6 ret
}

// Rumble_Start: a rumble of the client's slot set up from its name, length and strength (errors for negative values)
void Rumble_Start(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.eax = R32(c.esp + 0x4u);  // 00301C80 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00301C84 push esi
    c.esi = R32(c.eax);  // 00301C85 mov esi, [eax]
    Push(c, c.edi);  // 00301C87 push edi
    c.edi = 0u;  // 00301C88 xor edi, edi
    // cmp esi, edi
    if (int32_t(c.esi) >= int32_t(c.edi)) {  // 00301C8C jl 0x00301D1E
        // cmp esi, 0x10
        if (c.esi >= 0x10u) {  // 00301C95 jnb 0x00301D1E
            c.edi = Pop(c);  // 00301D1E pop edi
            c.esi = Pop(c);  // 00301D1F pop esi
            return Ret(c);  // 00301D20 ret
        }
        c.ecx = R32(c.esp + 0x10u);  // 00301C9B mov ecx, [esp+0x10]
        c.esi = uint32_t(int32_t(c.esi) * int32_t(0x7Cu));  // 00301C9F imul esi, esi, 0x7C
        c.eax = R32(c.ecx);  // 00301CA2 mov eax, [ecx]
        c.esi = c.esi + 0x94CC88u;  // 00301CA4 add esi, 0x94CC88
        // cmp eax, edi
        if (c.eax != c.edi) {  // 00301CAC jz 0x00301CB3
            c.edx = c.eax + 0x6u;  // 00301CAE lea edx, [eax+0x06]
        } else {
            c.edx = 0u;  // 00301CB3 xor edx, edx
        }
        Push(c, c.ebx);  // 00301CB5 push ebx
        Push(c, c.ebp);  // 00301CB6 push ebp
        CallAt(c, 0x0023EC30, 0x00301CBC);  // 00301CB7 call 0x0023EC30
        c.ebx = R32(c.esp + 0x1Cu);  // 00301CBC mov ebx, [esp+0x1C]
        flags_a = c.ebx; flags_b = c.edi;  // 00301CC0 cmp ebx, edi
        W32(c.esp + 0x14u, c.eax);  // 00301CC2 mov [esp+0x14], eax
        if (int32_t(flags_a) < int32_t(flags_b)) {  // 00301CC6 jnl 0x00301CD6
            Push(c, c.ebx);  // 00301CC8 push ebx
            Push(c, 0x8323E4u);  // 00301CC9 push 0x8323E4
            CallAt(c, 0x002A93D0, 0x00301CD3);  // 00301CCE call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 00301CD3 add esp, 0x08
        }
        c.ebp = R32(c.esp + 0x20u);  // 00301CD6 mov ebp, [esp+0x20]
        // cmp ebp, edi
        if (int32_t(c.ebp) < int32_t(c.edi)) {  // 00301CDC jnl 0x00301CEC
            Push(c, c.ebp);  // 00301CDE push ebp
            Push(c, 0x8323D4u);  // 00301CDF push 0x8323D4
            CallAt(c, 0x002A93D0, 0x00301CE9);  // 00301CE4 call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 00301CE9 add esp, 0x08
        }
        c.edx = R32(c.esp + 0x14u);  // 00301CEC mov edx, [esp+0x14]
        c.xmm[0] = X86Xmm{};  // 00301CF0 xorps xmm0, xmm0
        W32(c.esi + 0x34u, c.ebp);  // 00301CF3 mov [esi+0x34], ebp
        c.ebp = Pop(c);  // 00301CF6 pop ebp
        W32(c.esi + 0x30u, c.ebx);  // 00301CF7 mov [esi+0x30], ebx
        W32(c.esi + 0x3Cu, c.edi);  // 00301CFA mov [esi+0x3C], edi
        W32(c.esi + 0x40u, c.edi);  // 00301CFD mov [esi+0x40], edi
        W32(c.esi + 0x44u, c.edi);  // 00301D00 mov [esi+0x44], edi
        W32(c.esi + 0x48u, c.edi);  // 00301D03 mov [esi+0x48], edi
        W32(c.esi + 0x5Cu, c.edi);  // 00301D06 mov [esi+0x5C], edi
        W32(c.esi + 0x60u, c.edi);  // 00301D09 mov [esi+0x60], edi
        W32(c.esi + 0x64u, c.xmm[0].u[0]);  // 00301D0C movss [esi+0x64], xmm0
        W32(c.esi + 0x68u, c.edi);  // 00301D11 mov [esi+0x68], edi
        W32(c.esi, 0x3u);  // 00301D14 mov dword ptr [esi], 0x03
        W32(c.esi + 0x38u, c.edx);  // 00301D1A mov [esi+0x38], edx
        c.ebx = Pop(c);  // 00301D1D pop ebx
    }
    c.edi = Pop(c);  // 00301D1E pop edi
    c.esi = Pop(c);  // 00301D1F pop esi
    return Ret(c);  // 00301D20 ret
}

// GScr_GetModelName: entity method: the entity's model name, or an error when it has none
void GScr_GetModelName(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00304500 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00304504 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00304506 and eax, 0xFFF
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 00304510 jnl 0x0030456F
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00304512 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 00304519 shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 0030451E jnz 0x0030456F
            return Ret(c);  // 0030456F ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 00304520 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 00304529 jz 0x0030456F
            return Ret(c);  // 0030456F ret
        }
        c.ecx = R32(c.eax + 0x2A4u);  // 0030452B mov ecx, [eax+0x2A4]
        // test ch, 0x10
        if (int8_t((((c.ecx >> 8) & 0xFF) & 0x10u)) == 0) {  // 00304534 jnz 0x00304563
            c.eax = R32(c.eax + 0x25Cu);  // 00304536 mov eax, [eax+0x25C]
            // test eax, eax
            if (c.eax != 0) {  // 0030453E jz 0x00304552
                c.eax = c.eax + 0x6u;  // 00304540 add eax, 0x06
                Push(c, c.eax);  // 00304543 push eax
                Push(c, 0x8320E4u);  // 00304544 push 0x8320E4
                CallAt(c, 0x002A93D0, 0x0030454E);  // 00304549 call 0x002A93D0
                c.esp = c.esp + 0x8u;  // 0030454E add esp, 0x08
                return Ret(c);  // 00304551 ret
            }
            c.eax = 0u;  // 00304552 xor eax, eax
            Push(c, c.eax);  // 00304554 push eax
            Push(c, 0x8320E4u);  // 00304555 push 0x8320E4
            CallAt(c, 0x002A93D0, 0x0030455F);  // 0030455A call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 0030455F add esp, 0x08
            return Ret(c);  // 00304562 ret
        }
        Push(c, c.eax);  // 00304563 push eax
        c.eax = R32(0x95F4F4u);  // 00304564 mov eax, [0x0095F4F4]
        Push(c, c.eax);  // 00304569 push eax
        CallAt(c, 0x002E8EF0, 0x0030456F);  // 0030456A call 0x002E8EF0
    }
    return Ret(c);  // 0030456F ret
}

// GScr_GetTagOrigin: entity method: the position of the entity's anim tree (0x2066e0) written to the argument
void GScr_GetTagOrigin(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 003050B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003050B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003050B6 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 003050BB sub esp, 0x0C
    // cmp eax, 0x540
    if (int32_t(c.eax) < int32_t(0x540u)) {  // 003050C3 jnl 0x00305107
        c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003050C5 mov edx, [eax*8+0x97A96C]
        c.ecx = c.ecx >> 0xCu;  // 003050CC shr ecx, 0x0C
        // cmp ecx, edx
        if (c.ecx != c.edx) {  // 003050D1 jnz 0x00305107
            c.esp = c.esp + 0xCu;  // 00305107 add esp, 0x0C
            return Ret(c);  // 0030510A ret
        }
        c.eax = R32(c.eax * 8 + 0x97A968u);  // 003050D3 mov eax, [eax*8+0x97A968]
        // test eax, eax
        if (c.eax == 0) {  // 003050DC jz 0x00305107
            c.esp = c.esp + 0xCu;  // 00305107 add esp, 0x0C
            return Ret(c);  // 0030510A ret
        }
        c.eax = R32(c.eax + 0x244u);  // 003050DE mov eax, [eax+0x244]
        // test eax, eax
        if (c.eax == 0) {  // 003050E6 jz 0x00305107
            c.esp = c.esp + 0xCu;  // 00305107 add esp, 0x0C
            return Ret(c);  // 0030510A ret
        }
        c.ecx = c.esp;  // 003050E8 lea ecx, [esp]
        CallAt(c, 0x002066E0, 0x003050F0);  // 003050EB call 0x002066E0
        c.ecx = R32(c.esp);  // 003050F0 mov ecx, [esp]
        c.eax = R32(c.esp + 0x14u);  // 003050F3 mov eax, [esp+0x14]
        c.edx = R32(c.esp + 0x4u);  // 003050F7 mov edx, [esp+0x04]
        W32(c.eax, c.ecx);  // 003050FB mov [eax], ecx
        c.ecx = R32(c.esp + 0x8u);  // 003050FD mov ecx, [esp+0x08]
        W32(c.eax + 0x4u, c.edx);  // 00305101 mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.ecx);  // 00305104 mov [eax+0x08], ecx
    }
    c.esp = c.esp + 0xCu;  // 00305107 add esp, 0x0C
    return Ret(c);  // 0030510A ret
}

// Spawn_EntityAtPoint: an entity spawned from the class name at the point, its script object returned
void Spawn_EntityAtPoint(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00305330 mov eax, [esp+0x10]
    // test eax, eax
    if (c.eax == 0) {  // 00305336 jnz 0x0030533D
        c.eax = c.eax | 0xFFFFFFFFu;  // 00305338 or eax, 0xFFFFFFFF
    } else {
        c.eax = R32(c.eax + 0x28u);  // 0030533D mov eax, [eax+0x28]
    }
    Push(c, c.esi);  // 00305340 push esi
    Push(c, c.edi);  // 00305341 push edi
    CallAt(c, 0x002D7030, 0x00305347);  // 00305342 call 0x002D7030
    c.esi = c.eax;  // 00305347 mov esi, eax
    c.eax = R32(c.esp + 0xCu);  // 00305349 mov eax, [esp+0x0C]
    c.edi = c.esi + 0x25Cu;  // 0030534D lea edi, [esi+0x25C]
    Push(c, c.eax);  // 00305353 push eax
    c.ecx = c.edi;  // 00305354 mov ecx, edi
    CallAt(c, 0x0011D600, 0x0030535B);  // 00305356 call 0x0011D600
    c.edi = R32(c.edi);  // 0030535B mov edi, [edi]
    // test edi, edi
    if (c.edi != 0) {  // 0030535F jz 0x00305366
        c.edx = c.edi + 0x6u;  // 00305361 lea edx, [edi+0x06]
    } else {
        c.edx = 0u;  // 00305366 xor edx, edx
    }
    CallAt(c, 0x00292FE0, 0x0030536D);  // 00305368 call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 0030536D mov [esi+0x260], eax
    c.eax = R32(c.esp + 0x10u);  // 00305373 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 00305377 mov ecx, [eax]
    W32(c.esi + 0x140u, c.ecx);  // 00305379 mov [esi+0x140], ecx
    c.edx = R32(c.eax + 0x4u);  // 0030537F mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x14u);  // 00305382 mov ecx, [esp+0x14]
    W32(c.esi + 0x144u, c.edx);  // 00305386 mov [esi+0x144], edx
    c.eax = R32(c.eax + 0x8u);  // 0030538C mov eax, [eax+0x08]
    W32(c.esi + 0x148u, c.eax);  // 0030538F mov [esi+0x148], eax
    c.eax = R32(c.ecx);  // 00305395 mov eax, [ecx]
    // test eax, eax
    if (c.eax != 0) {  // 00305399 jz 0x003053A0
        c.eax = c.eax + 0x6u;  // 0030539B add eax, 0x06
    } else {
        c.eax = 0u;  // 003053A0 xor eax, eax
    }
    Push(c, c.eax);  // 003053A2 push eax
    CallAt(c, 0x0025E9B0, 0x003053A8);  // 003053A3 call 0x0025E9B0
    c.esp = c.esp + 0x4u;  // 003053A8 add esp, 0x04
    CallAt(c, 0x002FB310, 0x003053B0);  // 003053AB call 0x002FB310
    c.eax = R32(c.esi + 0x224u);  // 003053B0 mov eax, [esi+0x224]
    c.edi = Pop(c);  // 003053B6 pop edi
    c.esi = Pop(c);  // 003053B7 pop esi
    return Ret(c);  // 003053B8 ret
}

// Spawn_EntityAtPointAngles: an entity spawned with an origin, angles and a target name, its script object returned
void Spawn_EntityAtPointAngles(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 00306030 mov eax, [esp+0x18]
    // test eax, eax
    if (c.eax != 0) {  // 00306036 jz 0x0030603D
        c.eax = R32(c.eax + 0x28u);  // 00306038 mov eax, [eax+0x28]
    } else {
        c.eax = c.eax | 0xFFFFFFFFu;  // 0030603D or eax, 0xFFFFFFFF
    }
    Push(c, c.esi);  // 00306040 push esi
    Push(c, c.edi);  // 00306041 push edi
    CallAt(c, 0x002D7030, 0x00306047);  // 00306042 call 0x002D7030
    c.esi = c.eax;  // 00306047 mov esi, eax
    c.edi = c.esi + 0x25Cu;  // 00306049 lea edi, [esi+0x25C]
    Push(c, 0x984C00u);  // 0030604F push 0x984C00
    c.ecx = c.edi;  // 00306054 mov ecx, edi
    CallAt(c, 0x0011D600, 0x0030605B);  // 00306056 call 0x0011D600
    c.edi = R32(c.edi);  // 0030605B mov edi, [edi]
    // test edi, edi
    if (c.edi != 0) {  // 0030605F jz 0x00306066
        c.edx = c.edi + 0x6u;  // 00306061 lea edx, [edi+0x06]
    } else {
        c.edx = 0u;  // 00306066 xor edx, edx
    }
    CallAt(c, 0x00292FE0, 0x0030606D);  // 00306068 call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 0030606D mov [esi+0x260], eax
    c.eax = R32(c.esp + 0xCu);  // 00306073 mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 00306077 mov eax, [eax]
    // test eax, eax
    if (c.eax != 0) {  // 0030607B jz 0x00306082
        c.ecx = c.eax + 0x6u;  // 0030607D lea ecx, [eax+0x06]
    } else {
        c.ecx = 0u;  // 00306082 xor ecx, ecx
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00306084 or eax, 0xFFFFFFFF
    c.edx = c.esi;  // 00306087 mov edx, esi
    CallAt(c, 0x002D7C60, 0x0030608E);  // 00306089 call 0x002D7C60
    c.eax = R32(c.esi + 0x258u);  // 0030608E mov eax, [esi+0x258]
    // test eax, eax
    if (c.eax == 0) {  // 00306096 jnz 0x003060A8
        Push(c, 0x0u);  // 00306098 push 0x00
        Push(c, c.esi);  // 0030609A push esi
        CallAt(c, 0x002BE420, 0x003060A0);  // 0030609B call 0x002BE420
        c.esp = c.esp + 0x8u;  // 003060A0 add esp, 0x08
        c.edi = Pop(c);  // 003060A3 pop edi
        c.eax = 0u;  // 003060A4 xor eax, eax
        c.esi = Pop(c);  // 003060A6 pop esi
        return Ret(c);  // 003060A7 ret
    }
    c.ecx = R32(c.esp + 0x10u);  // 003060A8 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 003060AC push ecx
    c.ecx = c.esi + 0x264u;  // 003060AD lea ecx, [esi+0x264]
    CallAt(c, 0x0011D600, 0x003060B8);  // 003060B3 call 0x0011D600
    c.eax = R32(c.esp + 0x18u);  // 003060B8 mov eax, [esp+0x18]
    c.edx = R32(c.eax);  // 003060BC mov edx, [eax]
    W32(c.esi + 0x140u, c.edx);  // 003060BE mov [esi+0x140], edx
    c.ecx = R32(c.eax + 0x4u);  // 003060C4 mov ecx, [eax+0x04]
    W32(c.esi + 0x144u, c.ecx);  // 003060C7 mov [esi+0x144], ecx
    c.edx = R32(c.eax + 0x8u);  // 003060CD mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 003060D0 mov eax, [esp+0x1C]
    W32(c.esi + 0x148u, c.edx);  // 003060D4 mov [esi+0x148], edx
    c.ecx = R32(c.eax);  // 003060DA mov ecx, [eax]
    W32(c.esi + 0x150u, c.ecx);  // 003060DC mov [esi+0x150], ecx
    c.edx = R32(c.eax + 0x4u);  // 003060E2 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x14u);  // 003060E5 mov ecx, [esp+0x14]
    W32(c.esi + 0x154u, c.edx);  // 003060E9 mov [esi+0x154], edx
    c.eax = R32(c.eax + 0x8u);  // 003060EF mov eax, [eax+0x08]
    W32(c.esi + 0x158u, c.eax);  // 003060F2 mov [esi+0x158], eax
    c.eax = R32(c.ecx);  // 003060F8 mov eax, [ecx]
    // test eax, eax
    if (c.eax != 0) {  // 003060FC jz 0x00306103
        c.eax = c.eax + 0x6u;  // 003060FE add eax, 0x06
    } else {
        c.eax = 0u;  // 00306103 xor eax, eax
    }
    Push(c, 0x0u);  // 00306105 push 0x00
    Push(c, c.eax);  // 00306107 push eax
    c.eax = c.esi;  // 00306108 mov eax, esi
    CallAt(c, 0x00260330, 0x0030610F);  // 0030610A call 0x00260330
    c.esp = c.esp + 0x8u;  // 0030610F add esp, 0x08
    CallAt(c, 0x002FB310, 0x00306117);  // 00306112 call 0x002FB310
    c.eax = R32(c.esi + 0x224u);  // 00306117 mov eax, [esi+0x224]
    c.edi = Pop(c);  // 0030611D pop edi
    c.esi = Pop(c);  // 0030611E pop esi
    return Ret(c);  // 0030611F ret
}

// Spawn_ItemAtPoint: an item spawned from the class name at the point, its script object returned; an error and 0 when spawning fails
void Spawn_ItemAtPoint(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 003061E0 mov eax, [esp+0x0C]
    // test eax, eax
    if (c.eax == 0) {  // 003061E6 jnz 0x003061ED
        c.eax = c.eax | 0xFFFFFFFFu;  // 003061E8 or eax, 0xFFFFFFFF
    } else {
        c.eax = R32(c.eax + 0x28u);  // 003061ED mov eax, [eax+0x28]
    }
    Push(c, c.ebx);  // 003061F0 push ebx
    Push(c, c.esi);  // 003061F1 push esi
    Push(c, c.edi);  // 003061F2 push edi
    CallAt(c, 0x002D7030, 0x003061F8);  // 003061F3 call 0x002D7030
    c.ebx = R32(c.esp + 0x10u);  // 003061F8 mov ebx, [esp+0x10]
    c.edi = c.eax;  // 003061FC mov edi, eax
    c.esi = c.edi + 0x25Cu;  // 003061FE lea esi, [edi+0x25C]
    Push(c, c.ebx);  // 00306204 push ebx
    c.ecx = c.esi;  // 00306205 mov ecx, esi
    CallAt(c, 0x0011D600, 0x0030620C);  // 00306207 call 0x0011D600
    c.esi = R32(c.esi);  // 0030620C mov esi, [esi]
    // test esi, esi
    if (c.esi != 0) {  // 00306210 jz 0x00306217
        c.edx = c.esi + 0x6u;  // 00306212 lea edx, [esi+0x06]
    } else {
        c.edx = 0u;  // 00306217 xor edx, edx
    }
    CallAt(c, 0x00292FE0, 0x0030621E);  // 00306219 call 0x00292FE0
    W32(c.edi + 0x260u, c.eax);  // 0030621E mov [edi+0x260], eax
    c.eax = R32(c.esp + 0x14u);  // 00306224 mov eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 00306228 mov ecx, [eax]
    W32(c.edi + 0x140u, c.ecx);  // 0030622A mov [edi+0x140], ecx
    c.edx = R32(c.eax + 0x4u);  // 00306230 mov edx, [eax+0x04]
    W32(c.edi + 0x144u, c.edx);  // 00306233 mov [edi+0x144], edx
    c.eax = R32(c.eax + 0x8u);  // 00306239 mov eax, [eax+0x08]
    W32(c.edi + 0x148u, c.eax);  // 0030623C mov [edi+0x148], eax
    W32(c.edi + 0x2A0u, 0x0u);  // 00306242 mov dword ptr [edi+0x2A0], 0x00
    CallAt(c, 0x00260220, 0x00306251);  // 0030624C call 0x00260220
    // test eax, eax
    if (c.eax != 0) {  // 00306253 jz 0x0030625F
        c.eax = R32(c.edi + 0x224u);  // 00306255 mov eax, [edi+0x224]
        c.edi = Pop(c);  // 0030625B pop edi
        c.esi = Pop(c);  // 0030625C pop esi
        c.ebx = Pop(c);  // 0030625D pop ebx
        return Ret(c);  // 0030625E ret
    }
    c.eax = R32(c.ebx);  // 0030625F mov eax, [ebx]
    // test eax, eax
    if (c.eax != 0) {  // 00306263 jz 0x0030627C
        c.eax = c.eax + 0x6u;  // 00306265 add eax, 0x06
        Push(c, c.eax);  // 00306268 push eax
        Push(c, 0x832598u);  // 00306269 push 0x832598
        CallAt(c, 0x002A93D0, 0x00306273);  // 0030626E call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 00306273 add esp, 0x08
        c.edi = Pop(c);  // 00306276 pop edi
        c.esi = Pop(c);  // 00306277 pop esi
        c.eax = 0u;  // 00306278 xor eax, eax
        c.ebx = Pop(c);  // 0030627A pop ebx
        return Ret(c);  // 0030627B ret
    }
    c.eax = 0u;  // 0030627C xor eax, eax
    Push(c, c.eax);  // 0030627E push eax
    Push(c, 0x832598u);  // 0030627F push 0x832598
    CallAt(c, 0x002A93D0, 0x00306289);  // 00306284 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 00306289 add esp, 0x08
    c.edi = Pop(c);  // 0030628C pop edi
    c.esi = Pop(c);  // 0030628D pop esi
    c.eax = 0u;  // 0030628E xor eax, eax
    c.ebx = Pop(c);  // 00306290 pop ebx
    return Ret(c);  // 00306291 ret
}

// Scr_CallWithEmptyString: an empty script string passed with the two arguments to 0x308cc0, the result returned
void Scr_CallWithEmptyString(X86Context& c) {
    Push(c, c.ecx);  // 00308FB0 push ecx
    Push(c, c.esi);  // 00308FB1 push esi
    Push(c, 0x0u);  // 00308FB2 push 0x00
    c.ecx = c.esp + 0x8u;  // 00308FB4 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x00308FBD);  // 00308FB8 call 0x0011D5D0
    c.eax = R32(c.esp + 0x10u);  // 00308FBD mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00308FC1 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00308FC5 push eax
    c.ecx = c.esp + 0x8u;  // 00308FC6 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00308FCA push ecx
    Push(c, c.edx);  // 00308FCB push edx
    CallAt(c, 0x00308CC0, 0x00308FD1);  // 00308FCC call 0x00308CC0
    c.esp = c.esp + 0xCu;  // 00308FD1 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00308FD4 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00308FD8 mov esi, eax
    CallAt(c, 0x0011D640, 0x00308FDF);  // 00308FDA call 0x0011D640
    c.eax = c.esi;  // 00308FDF mov eax, esi
    c.esi = Pop(c);  // 00308FE1 pop esi
    c.ecx = Pop(c);  // 00308FE2 pop ecx
    return Ret(c);  // 00308FE3 ret
}

// FE_SplitPlayTime_Advance: the front end's flow step: the next state set on the current screen, or the screen popped
void FE_SplitPlayTime_Advance(X86Context& c) {
    c.ecx = R32(0x95F8F8u);  // 0030D1E0 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx + 0x4u);  // 0030D1E6 mov eax, [ecx+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 0030D1E9 mov eax, [eax+0x3C]
    Push(c, c.esi);  // 0030D1EC push esi
    c.esi = R32(c.eax + 0x48u);  // 0030D1ED mov esi, [eax+0x48]
    c.edx = 0u;  // 0030D1F0 xor edx, edx
    // cmp esi, edx
    if (c.esi == c.edx) {  // 0030D1F4 jnz 0x0030D201
        W32(c.eax + 0x48u, 0x1u);  // 0030D1F6 mov dword ptr [eax+0x48], 0x01
        SetLow8(c.eax, 0x1u);  // 0030D1FD mov al, 0x01
        c.esi = Pop(c);  // 0030D1FF pop esi
        return Ret(c);  // 0030D200 ret
    }
    c.eax = R32(c.eax + 0x4Cu);  // 0030D201 mov eax, [eax+0x4C]
    // cmp eax, 0x01
    if (c.eax != 0x1u) {  // 0030D207 jz 0x0030D22A
        // cmp eax, 0x03
        if (c.eax == 0x3u) {  // 0030D20C jz 0x0030D22A
            W8(0x95F91Au, uint8_t((c.edx & 0xFF)));  // 0030D22A mov [0x0095F91A], dl
            c.edx = R32(c.ecx);  // 0030D230 mov edx, [ecx]
            Push(c, 0x1u);  // 0030D232 push 0x01
            CallAt(c, R32(c.edx + 0xCu), 0x0030D237);  // 0030D234 call [edx+0x0C]
            SetLow8(c.eax, 0x1u);  // 0030D237 mov al, 0x01
            c.esi = Pop(c);  // 0030D239 pop esi
            return Ret(c);  // 0030D23A ret
        }
        W8(0x95F91Au, uint8_t((c.edx & 0xFF)));  // 0030D20E mov [0x0095F91A], dl
        c.eax = R32(c.ecx + 0x4u);  // 0030D214 mov eax, [ecx+0x04]
        c.eax = R32(c.eax + 0x3Cu);  // 0030D217 mov eax, [eax+0x3C]
        // cmp [eax+0x5C], edx
        if (R32(c.eax + 0x5Cu) != c.edx) {  // 0030D21D jnz 0x0030D230
            c.edx = R32(c.ecx);  // 0030D230 mov edx, [ecx]
            Push(c, 0x1u);  // 0030D232 push 0x01
            CallAt(c, R32(c.edx + 0xCu), 0x0030D237);  // 0030D234 call [edx+0x0C]
            SetLow8(c.eax, 0x1u);  // 0030D237 mov al, 0x01
            c.esi = Pop(c);  // 0030D239 pop esi
            return Ret(c);  // 0030D23A ret
        }
        c.eax = R32(c.ecx);  // 0030D21F mov eax, [ecx]
        Push(c, 0x2u);  // 0030D221 push 0x02
        CallAt(c, R32(c.eax + 0xCu), 0x0030D226);  // 0030D223 call [eax+0x0C]
        SetLow8(c.eax, 0x1u);  // 0030D226 mov al, 0x01
        c.esi = Pop(c);  // 0030D228 pop esi
        return Ret(c);  // 0030D229 ret
    }
    W8(0x95F91Au, uint8_t((c.edx & 0xFF)));  // 0030D22A mov [0x0095F91A], dl
    c.edx = R32(c.ecx);  // 0030D230 mov edx, [ecx]
    Push(c, 0x1u);  // 0030D232 push 0x01
    CallAt(c, R32(c.edx + 0xCu), 0x0030D237);  // 0030D234 call [edx+0x0C]
    SetLow8(c.eax, 0x1u);  // 0030D237 mov al, 0x01
    c.esi = Pop(c);  // 0030D239 pop esi
    return Ret(c);  // 0030D23A ret
}

// ControllerConfigMenu_SetTexts: the controller config menu's two texts set, its state reset and every item refreshed (ret 8)
void ControllerConfigMenu_SetTexts(X86Context& c) {
    Push(c, c.esi);  // 0030E6F0 push esi
    c.eax = c.esp + 0xCu;  // 0030E6F1 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0030E6F5 push eax
    c.ecx = c.edi + 0x50u;  // 0030E6F6 lea ecx, [edi+0x50]
    CallAt(c, 0x0011D600, 0x0030E6FE);  // 0030E6F9 call 0x0011D600
    c.ecx = c.esp + 0x8u;  // 0030E6FE lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0030E702 push ecx
    c.ecx = c.edi + 0x4Cu;  // 0030E703 lea ecx, [edi+0x4C]
    CallAt(c, 0x0011D600, 0x0030E70B);  // 0030E706 call 0x0011D600
    LoadSS(c, 0, R32(0x83EB34u));  // 0030E70B movss xmm0, dword ptr [0x0083EB34]
    c.eax = 0u;  // 0030E713 xor eax, eax
    W32(c.edi + 0x34u, c.eax);  // 0030E715 mov [edi+0x34], eax
    W32(c.edi + 0x44u, c.eax);  // 0030E718 mov [edi+0x44], eax
    W32(c.edi + 0x48u, c.eax);  // 0030E71B mov [edi+0x48], eax
    W32(c.edi + 0x54u, c.xmm[0].u[0]);  // 0030E71E movss [edi+0x54], xmm0
    W8(c.edi + 0x59u, uint8_t((c.eax & 0xFF)));  // 0030E723 mov [edi+0x59], al
    c.esi = 0u;  // 0030E726 xor esi, esi
    do {
        c.edx = R32(c.edi + 0x4u);  // 0030E728 mov edx, [edi+0x04]
        c.ecx = R32(c.esi + c.edx * 1);  // 0030E72B mov ecx, [esi+edx*1]
        c.eax = R32(c.ecx);  // 0030E72E mov eax, [ecx]
        Push(c, 0x1u);  // 0030E730 push 0x01
        CallAt(c, R32(c.eax + 0x20u), 0x0030E735);  // 0030E732 call [eax+0x20]
        c.esi = c.esi + 0x4u;  // 0030E735 add esi, 0x04
        // cmp esi, 0x0C
    } while (int32_t(c.esi) < int32_t(0xCu));  // 0030E73B jl 0x0030E728
    c.ecx = c.esp + 0x8u;  // 0030E73D lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x0030E746);  // 0030E741 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0030E746 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x0030E74F);  // 0030E74A call 0x0011D640
    c.esi = Pop(c);  // 0030E74F pop esi
    return Ret(c, 0x8);  // 0030E750 ret 0x08
}

// DialogMgr_DrawOverlay: the front end's overlay step for a dialog (eax): a sound played or the result kept and the dialog closed
void DialogMgr_DrawOverlay(X86Context& c) {
    uint32_t flags_a = 0;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x3Cu)));  // 00314550 mov cl, [eax+0x3C]
    // test cl, cl
    if (int8_t(((c.ecx & 0xFF) & (c.ecx & 0xFF))) == 0) {  // 00314555 jnz 0x003145B2
        SetLow8(c.ecx, uint32_t(R8(0x8DD1CFu)));  // 00314557 mov cl, [0x008DD1CF]
        c.eax = 0x1u;  // 0031455D mov eax, 0x01
        // cmp cl, al
        if (((c.ecx & 0xFF) & 0xFFu) == ((c.eax & 0xFF) & 0xFFu)) {  // 00314564 jnz 0x00314583
            SetLow8(c.ecx, uint32_t(R8(0x8DCE30u)));  // 00314566 mov cl, [0x008DCE30]
            flags_a = (c.ecx & 0xFF);  // 0031456C test cl, cl
            c.ecx = R32(0x95F8F8u);  // 0031456E mov ecx, [0x0095F8F8]
            c.edx = R32(c.ecx);  // 00314574 mov edx, [ecx]
            if (flags_a == 0) {  // 00314576 jnz 0x0031457E
                Push(c, 0xEu);  // 00314578 push 0x0E
                CallAt(c, R32(c.edx + 0xCu), 0x0031457D);  // 0031457A call [edx+0x0C]
                return Ret(c);  // 0031457D ret
            }
            Push(c, c.eax);  // 0031457E push eax
            CallAt(c, R32(c.edx + 0xCu), 0x00314582);  // 0031457F call [edx+0x0C]
            return Ret(c);  // 00314582 ret
        }
        c.ecx = R32(0x95F8F8u);  // 00314583 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 00314589 mov edx, [ecx+0x04]
        c.ecx = R32(c.edx + 0x3Cu);  // 0031458C mov ecx, [edx+0x3C]
        W8(c.ecx + 0x94u, uint8_t(0x0u));  // 0031458F mov byte ptr [ecx+0x94], 0x00
        c.edx = R32(0x95F8F8u);  // 00314596 mov edx, [0x0095F8F8]
        c.ecx = R32(c.edx + 0x4u);  // 0031459C mov ecx, [edx+0x04]
        c.edx = R32(c.ecx + 0x3Cu);  // 0031459F mov edx, [ecx+0x3C]
        W32(c.edx + 0x4Cu, c.eax);  // 003145A2 mov [edx+0x4C], eax
        c.ecx = R32(0x95F8F8u);  // 003145A5 mov ecx, [0x0095F8F8]
        c.eax = R32(c.ecx);  // 003145AB mov eax, [ecx]
        Push(c, 0xFu);  // 003145AD push 0x0F
        CallAt(c, R32(c.eax + 0xCu), 0x003145B2);  // 003145AF call [eax+0x0C]
    }
    return Ret(c);  // 003145B2 ret
}

// DialogMgr_DrawIfActive: the dialog's child (+0x34) drawn when the dialog is shown and the front end is not paused
void DialogMgr_DrawIfActive(X86Context& c) {
    // cmp byte ptr [0x0095F91B], 0x01
    if ((uint32_t(R8(0x95F91Bu)) & 0xFFu) == (0x1u & 0xFFu)) {  // 003145C7 jnz 0x003145E0
        SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 003145C9 mov al, [0x0095F91E]
        // test al, al
        if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 003145D0 jnz 0x003145E0
            return Ret(c);  // 003145E0 ret
        }
        Push(c, c.esi);  // 003145D2 push esi
        c.esi = R32(c.ecx + 0x34u);  // 003145D3 mov esi, [ecx+0x34]
        // test esi, esi
        if (c.esi != 0) {  // 003145D8 jz 0x003145DF
            CallAt(c, 0x00310010, 0x003145DF);  // 003145DA call 0x00310010
        }
        c.esi = Pop(c);  // 003145DF pop esi
    }
    return Ret(c);  // 003145E0 ret
}

// UIMenu_AddItem: a menu item (0x18 bytes) made and put in the slot of the argument, 0 when the allocation fails (ret 0xc)
void UIMenu_AddItem(X86Context& c) {
    Push(c, c.ebx);  // 003151C0 push ebx
    Push(c, 0x18u);  // 003151C1 push 0x18
    c.ebx = c.ecx;  // 003151C3 mov ebx, ecx
    CallAt(c, 0x00042C10, 0x003151CA);  // 003151C5 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 003151CA add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 003151CF jz 0x003151F5
        c.ecx = R32(c.esp + 0x10u);  // 003151D1 mov ecx, [esp+0x10]
        Push(c, c.esi);  // 003151D5 push esi
        Push(c, c.edi);  // 003151D6 push edi
        c.edi = R32(c.esp + 0x14u);  // 003151D7 mov edi, [esp+0x14]
        Push(c, c.ecx);  // 003151DB push ecx
        c.ecx = c.ebx;  // 003151DC mov ecx, ebx
        c.esi = c.eax;  // 003151DE mov esi, eax
        CallAt(c, 0x00011BA0, 0x003151E5);  // 003151E0 call 0x00011BA0
        c.edx = R32(c.ebx + 0x4u);  // 003151E5 mov edx, [ebx+0x04]
        c.ecx = R32(c.esp + 0x10u);  // 003151E8 mov ecx, [esp+0x10]
        c.edi = Pop(c);  // 003151EC pop edi
        c.esi = Pop(c);  // 003151ED pop esi
        W32(c.edx + c.ecx * 4, c.eax);  // 003151EE mov [edx+ecx*4], eax
        c.ebx = Pop(c);  // 003151F1 pop ebx
        return Ret(c, 0xC);  // 003151F2 ret 0x0C
    }
    c.edx = R32(c.ebx + 0x4u);  // 003151F5 mov edx, [ebx+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 003151F8 mov ecx, [esp+0x08]
    c.eax = 0u;  // 003151FC xor eax, eax
    W32(c.edx + c.ecx * 4, c.eax);  // 003151FE mov [edx+ecx*4], eax
    c.ebx = Pop(c);  // 00315201 pop ebx
    return Ret(c, 0xC);  // 00315202 ret 0x0C
}

// Stream_ReadVec3BE: three big-endian floats read from the stream (ecx: position, eax: base) into edi
void Stream_ReadVec3BE(X86Context& c) {
    Push(c, c.ecx);  // 00316480 push ecx
    c.edx = 0u;  // 00316481 xor edx, edx
    Push(c, c.ebx);  // 00316483 push ebx
    Push(c, c.esi);  // 00316484 push esi
    c.esi = R32(c.ecx);  // 00316485 mov esi, [ecx]
    SetHigh8(c.edx, uint32_t(R8(c.esi + c.eax * 1 + 0x3u)));  // 00316487 mov dh, [esi+eax*1+0x03]
    c.ebx = uint32_t(R8(c.esi + c.eax * 1 + 0x1u));  // 0031648B movzx ebx, byte ptr [esi+eax*1+0x01]
    c.esi = c.esi + 0x4u;  // 00316490 add esi, 0x04
    SetLow8(c.edx, uint32_t(R8(c.esi + c.eax * 1 - 0x2u)));  // 00316493 mov dl, [esi+eax*1-0x02]
    c.edx = c.edx << 0x8u;  // 00316497 shl edx, 0x08
    c.edx = c.edx | c.ebx;  // 0031649A or edx, ebx
    c.ebx = uint32_t(R8(c.esi + c.eax * 1 - 0x4u));  // 0031649C movzx ebx, byte ptr [esi+eax*1-0x04]
    c.edx = c.edx << 0x8u;  // 003164A1 shl edx, 0x08
    c.edx = c.edx | c.ebx;  // 003164A4 or edx, ebx
    W32(c.esp + 0x8u, c.edx);  // 003164A6 mov [esp+0x08], edx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 003164AA movss xmm0, dword ptr [esp+0x08]
    W32(c.ecx, c.esi);  // 003164B0 mov [ecx], esi
    W32(c.edi, c.xmm[0].u[0]);  // 003164B2 movss [edi], xmm0
    c.esi = R32(c.ecx);  // 003164B6 mov esi, [ecx]
    c.ebx = uint32_t(R8(c.esi + c.eax * 1 + 0x1u));  // 003164B8 movzx ebx, byte ptr [esi+eax*1+0x01]
    c.edx = 0u;  // 003164BD xor edx, edx
    SetHigh8(c.edx, uint32_t(R8(c.esi + c.eax * 1 + 0x3u)));  // 003164BF mov dh, [esi+eax*1+0x03]
    c.esi = c.esi + 0x4u;  // 003164C3 add esi, 0x04
    SetLow8(c.edx, uint32_t(R8(c.esi + c.eax * 1 - 0x2u)));  // 003164C6 mov dl, [esi+eax*1-0x02]
    c.edx = c.edx << 0x8u;  // 003164CA shl edx, 0x08
    c.edx = c.edx | c.ebx;  // 003164CD or edx, ebx
    c.ebx = uint32_t(R8(c.esi + c.eax * 1 - 0x4u));  // 003164CF movzx ebx, byte ptr [esi+eax*1-0x04]
    c.edx = c.edx << 0x8u;  // 003164D4 shl edx, 0x08
    c.edx = c.edx | c.ebx;  // 003164D7 or edx, ebx
    W32(c.esp + 0x8u, c.edx);  // 003164D9 mov [esp+0x08], edx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 003164DD movss xmm0, dword ptr [esp+0x08]
    W32(c.ecx, c.esi);  // 003164E3 mov [ecx], esi
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 003164E5 movss [edi+0x04], xmm0
    c.esi = R32(c.ecx);  // 003164EA mov esi, [ecx]
    c.ebx = uint32_t(R8(c.esi + c.eax * 1 + 0x1u));  // 003164EC movzx ebx, byte ptr [esi+eax*1+0x01]
    c.edx = 0u;  // 003164F1 xor edx, edx
    SetHigh8(c.edx, uint32_t(R8(c.esi + c.eax * 1 + 0x3u)));  // 003164F3 mov dh, [esi+eax*1+0x03]
    SetLow8(c.edx, uint32_t(R8(c.esi + c.eax * 1 + 0x2u)));  // 003164F7 mov dl, [esi+eax*1+0x02]
    c.eax = uint32_t(R8(c.esi + c.eax * 1));  // 003164FB movzx eax, byte ptr [esi+eax*1]
    c.edx = c.edx << 0x8u;  // 003164FF shl edx, 0x08
    c.edx = c.edx | c.ebx;  // 00316502 or edx, ebx
    c.edx = c.edx << 0x8u;  // 00316504 shl edx, 0x08
    c.edx = c.edx | c.eax;  // 00316507 or edx, eax
    c.esi = c.esi + 0x4u;  // 00316509 add esi, 0x04
    W32(c.ecx, c.esi);  // 0031650C mov [ecx], esi
    W32(c.esp + 0x8u, c.edx);  // 0031650E mov [esp+0x08], edx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00316512 movss xmm0, dword ptr [esp+0x08]
    c.esi = Pop(c);  // 00316518 pop esi
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 00316519 movss [edi+0x08], xmm0
    c.ebx = Pop(c);  // 0031651E pop ebx
    c.ecx = Pop(c);  // 0031651F pop ecx
    return Ret(c);  // 00316520 ret
}

// Stream_ReadString: a counted string read from the stream in place: its bytes moved down two and ended with zeros; the string's address returned
void Stream_ReadString(X86Context& c) {
    uint32_t flags_a = 0;
    c.edx = 0u;  // 00316530 xor edx, edx
    Push(c, c.esi);  // 00316532 push esi
    c.esi = R32(c.eax);  // 00316533 mov esi, [eax]
    SetHigh8(c.edx, uint32_t(R8(c.esi + c.ecx * 1 + 0x1u)));  // 00316535 mov dh, [esi+ecx*1+0x01]
    Push(c, c.edi);  // 00316539 push edi
    c.edi = c.esi + 0x2u;  // 0031653A lea edi, [esi+0x02]
    SetLow8(c.edx, uint32_t(R8(c.esi + c.ecx * 1)));  // 0031653D mov dl, [esi+ecx*1]
    W32(c.eax, c.edi);  // 00316540 mov [eax], edi
    c.edx = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));  // 00316542 movsx edx, dx
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 00316547 jle 0x00316563
        Push(c, c.ebp);  // 00316549 push ebp
        c.ebp = c.edx;  // 0031654A mov ebp, edx
        // lea esp, [esp]: no change
        do {
            c.edx = R32(c.eax);  // 00316550 mov edx, [eax]
            c.esi = c.edx + c.ecx * 1;  // 00316552 lea esi, [edx+ecx*1]
            SetLow8(c.edx, uint32_t(R8(c.esi)));  // 00316555 mov dl, [esi]
            W8(c.esi - 0x2u, uint8_t((c.edx & 0xFF)));  // 00316557 mov [esi-0x02], dl
            c.esi = R32(c.eax);  // 0031655A mov esi, [eax]
            c.esi = c.esi + 1u;  // 0031655C inc esi
            c.ebp = c.ebp - 1u; flags_a = c.ebp;  // 0031655D dec ebp
            W32(c.eax, c.esi);  // 0031655E mov [eax], esi
        } while (flags_a != 0);  // 00316560 jnz 0x00316550
        c.ebp = Pop(c);  // 00316562 pop ebp
    }
    c.edx = R32(c.eax);  // 00316563 mov edx, [eax]
    W8(c.edx + c.ecx * 1 - 0x2u, uint8_t(0x0u));  // 00316565 mov byte ptr [edx+ecx*1-0x02], 0x00
    c.eax = R32(c.eax);  // 0031656A mov eax, [eax]
    W8(c.eax + c.ecx * 1 - 0x1u, uint8_t(0x0u));  // 0031656C mov byte ptr [eax+ecx*1-0x01], 0x00
    c.eax = c.edi + c.ecx * 1 - 0x2u;  // 00316571 lea eax, [edi+ecx*1-0x02]
    c.edi = Pop(c);  // 00316575 pop edi
    c.esi = Pop(c);  // 00316576 pop esi
    return Ret(c);  // 00316577 ret
}

// HudCompAmmo_Update: the ammo HUD's four texts updated (0x3166a0) and two of them redrawn (ret 8)
void HudCompAmmo_Update(X86Context& c) {
    LoadSS(c, 3, R32(c.esp + 0x8u));  // 00319310 movss xmm3, dword ptr [esp+0x08]
    Push(c, c.ebx);  // 00319316 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 00319317 mov bl, [esp+0x08]
    Push(c, c.esi);  // 0031931B push esi
    c.esi = c.ecx;  // 0031931C mov esi, ecx
    c.edx = R32(c.esi + 0x8u);  // 0031931E mov edx, [esi+0x08]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00319321 mov al, bl
    c.xmm[0] = c.xmm[3];  // 00319323 movaps xmm0, xmm3
    CallAt(c, 0x003166A0, 0x0031932B);  // 00319326 call 0x003166A0
    c.edx = R32(c.esi + 0xCu);  // 0031932B mov edx, [esi+0x0C]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 0031932E mov al, bl
    CallAt(c, 0x003166A0, 0x00319335);  // 00319330 call 0x003166A0
    c.edx = R32(c.esi + 0x10u);  // 00319335 mov edx, [esi+0x10]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00319338 mov al, bl
    CallAt(c, 0x003166A0, 0x0031933F);  // 0031933A call 0x003166A0
    c.edx = R32(c.esi + 0x14u);  // 0031933F mov edx, [esi+0x14]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00319342 mov al, bl
    CallAt(c, 0x003166A0, 0x00319349);  // 00319344 call 0x003166A0
    c.ecx = R32(c.esi + 0x8u);  // 00319349 mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 0031934C mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xC4u), 0x00319354);  // 0031934E call [eax+0xC4]
    c.ecx = R32(c.esi + 0x14u);  // 00319354 mov ecx, [esi+0x14]
    c.edx = R32(c.ecx);  // 00319357 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xC4u), 0x0031935F);  // 00319359 call [edx+0xC4]
    c.esi = Pop(c);  // 0031935F pop esi
    c.ebx = Pop(c);  // 00319360 pop ebx
    return Ret(c, 0x8);  // 00319361 ret 0x08
}

// CreateProfileMenu_Draw: the create profile menu's children drawn and the movie frame shown when one plays
void CreateProfileMenu_Draw(X86Context& c) {
    uint32_t flags_a = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 0031B6B0 mov al, [0x0095F91E]
    flags_a = (c.eax & 0xFF);  // 0031B6B5 test al, al
    Push(c, c.edi);  // 0031B6B7 push edi
    c.edi = c.ecx;  // 0031B6B8 mov edi, ecx
    if (flags_a == 0) {  // 0031B6BA jnz 0x0031B6EF
        Push(c, c.esi);  // 0031B6BC push esi
        c.esi = R32(c.edi + 0x34u);  // 0031B6BD mov esi, [edi+0x34]
        // test esi, esi
        if (c.esi != 0) {  // 0031B6C2 jz 0x0031B6C9
            CallAt(c, 0x00310010, 0x0031B6C9);  // 0031B6C4 call 0x00310010
        }
        c.eax = R32(c.edi + 0x38u);  // 0031B6C9 mov eax, [edi+0x38]
        flags_a = c.eax;  // 0031B6CC test eax, eax
        c.esi = Pop(c);  // 0031B6CE pop esi
        if (flags_a != 0) {  // 0031B6CF jz 0x0031B6D8
            c.ecx = c.eax;  // 0031B6D1 mov ecx, eax
            c.eax = R32(c.ecx);  // 0031B6D3 mov eax, [ecx]
            CallAt(c, R32(c.eax + 0x3Cu), 0x0031B6D8);  // 0031B6D5 call [eax+0x3C]
        }
        c.ecx = c.edi;  // 0031B6D8 mov ecx, edi
        CallAt(c, 0x00314C30, 0x0031B6DF);  // 0031B6DA call 0x00314C30
        c.ecx = R32(c.edi + 0x3Cu);  // 0031B6DF mov ecx, [edi+0x3C]
        c.edx = R32(c.ecx);  // 0031B6E2 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x44u), 0x0031B6E7);  // 0031B6E4 call [edx+0x44]
        c.ecx = R32(c.edi + 0x40u);  // 0031B6E7 mov ecx, [edi+0x40]
        c.eax = R32(c.ecx);  // 0031B6EA mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x44u), 0x0031B6EF);  // 0031B6EC call [eax+0x44]
    }
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031B6EF mov al, [0x0095F916]
    flags_a = (c.eax & 0xFF);  // 0031B6F4 test al, al
    c.edi = Pop(c);  // 0031B6F6 pop edi
    if (flags_a == 0) {  // 0031B6F7 jnz 0x0031B728
        c.ecx = R32(0x95F454u);  // 0031B6F9 mov ecx, [0x0095F454]
        // test ecx, ecx
        if (c.ecx == 0) {  // 0031B701 jz 0x0031B728
            return Ret(c);  // 0031B728 ret
        }
        c.edx = R32(c.ecx);  // 0031B703 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x8u), 0x0031B708);  // 0031B705 call [edx+0x08]
        CallAt(c, 0x0030FCA0, 0x0031B70D);  // 0031B708 call 0x0030FCA0
        c.ecx = R32(0x95F454u);  // 0031B70D mov ecx, [0x0095F454]
        CallAt(c, 0x000CF100, 0x0031B718);  // 0031B713 call 0x000CF100
        c.ecx = R32(0x95F458u);  // 0031B718 mov ecx, [0x0095F458]
        Push(c, c.ecx);  // 0031B71E push ecx
        W32(c.ecx + 0x60u, c.eax);  // 0031B71F mov [ecx+0x60], eax
        CallAt(c, 0x0005E270, 0x0031B727);  // 0031B722 call 0x0005E270
        c.ecx = Pop(c);  // 0031B727 pop ecx
    }
    return Ret(c);  // 0031B728 ret
}

// DialogMgr_OnButtonUp: a dialog's button release handled: the button's flash started on its own side (ret 8)
void DialogMgr_OnButtonUp(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.eax = R32(0x95F8F8u);  // 0031F7F0 mov eax, [0x0095F8F8]
    Push(c, c.esi);  // 0031F7F5 push esi
    c.esi = c.ecx;  // 0031F7F6 mov esi, ecx
    c.ecx = 0u;  // 0031F7F8 xor ecx, ecx
    flags_a = c.eax; flags_b = c.ecx;  // 0031F7FA cmp eax, ecx
    Push(c, c.edi);  // 0031F7FC push edi
    if (flags_a != flags_b) {  // 0031F7FD jz 0x0031F80A
        c.eax = R32(c.eax + 0x4u);  // 0031F7FF mov eax, [eax+0x04]
        c.edx = R32(c.eax + 0x3Cu);  // 0031F802 mov edx, [eax+0x3C]
        W8(c.edx + 0x35u, uint8_t((c.ecx & 0xFF)));  // 0031F805 mov [edx+0x35], cl
    } else {
        c.eax = R32(0x95F8FCu);  // 0031F80A mov eax, [0x0095F8FC]
        c.edx = R32(c.eax + 0x4u);  // 0031F80F mov edx, [eax+0x04]
        c.eax = R32(c.edx + 0x1Cu);  // 0031F812 mov eax, [edx+0x1C]
        W8(c.eax + 0x34u, uint8_t((c.ecx & 0xFF)));  // 0031F815 mov [eax+0x34], cl
    }
    c.edi = R32(c.esp + 0xCu);  // 0031F818 mov edi, [esp+0x0C]
    // cmp edi, 0x02
    if (c.edi != 0x2u) {  // 0031F81F jz 0x0031F884
        c.ecx = R32(c.esp + 0x10u);  // 0031F821 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 0031F825 push ecx
        Push(c, c.edi);  // 0031F826 push edi
        c.ecx = c.esi;  // 0031F827 mov ecx, esi
        CallAt(c, 0x0030EC70, 0x0031F82E);  // 0031F829 call 0x0030EC70
        // cmp edi, 0x04
        if (c.edi == 0x4u) {  // 0031F831 jnz 0x0031F85B
            c.ecx = R32(c.esi + 0x1Cu);  // 0031F833 mov ecx, [esi+0x1C]
            SetLow8(c.eax, uint32_t(R8(c.ecx + 0x44u)));  // 0031F836 mov al, [ecx+0x44]
            c.edx = 0u;  // 0031F839 xor edx, edx
            SetLow8(c.edx, (c.eax & 0xFF));  // 0031F83B mov dl, al
            c.edx = c.edx >> 0x2u;  // 0031F83D shr edx, 0x02
            // test dl, 0x01
            if (int8_t(((c.edx & 0xFF) & 0x1u)) == 0) {  // 0031F843 jz 0x0031F884
                c.edi = Pop(c);  // 0031F884 pop edi
                c.esi = Pop(c);  // 0031F885 pop esi
                return Ret(c, 0x8);  // 0031F886 ret 0x08
            }
            SetLow8(c.eax, ((c.eax & 0xFF) | 0x1u));  // 0031F845 or al, 0x01
            W8(c.ecx + 0x44u, uint8_t((c.eax & 0xFF)));  // 0031F847 mov [ecx+0x44], al
            c.ecx = R32(c.ecx);  // 0031F84A mov ecx, [ecx]
            c.eax = R32(c.ecx);  // 0031F84C mov eax, [ecx]
            Push(c, 0x3F800000u);  // 0031F84E push 0x3F800000
            CallAt(c, R32(c.eax + 0x78u), 0x0031F856);  // 0031F853 call [eax+0x78]
            c.edi = Pop(c);  // 0031F856 pop edi
            c.esi = Pop(c);  // 0031F857 pop esi
            return Ret(c, 0x8);  // 0031F858 ret 0x08
        }
        // cmp edi, 0x08
        if (c.edi != 0x8u) {  // 0031F85E jnz 0x0031F884
            c.edi = Pop(c);  // 0031F884 pop edi
            c.esi = Pop(c);  // 0031F885 pop esi
            return Ret(c, 0x8);  // 0031F886 ret 0x08
        }
        c.ecx = R32(c.esi + 0x1Cu);  // 0031F860 mov ecx, [esi+0x1C]
        SetLow8(c.eax, uint32_t(R8(c.ecx + 0x44u)));  // 0031F863 mov al, [ecx+0x44]
        c.edx = 0u;  // 0031F866 xor edx, edx
        SetLow8(c.edx, (c.eax & 0xFF));  // 0031F868 mov dl, al
        c.edx = c.edx >> 0x2u;  // 0031F86A shr edx, 0x02
        // test dl, 0x01
        if (int8_t(((c.edx & 0xFF) & 0x1u)) == 0) {  // 0031F870 jz 0x0031F884
            c.edi = Pop(c);  // 0031F884 pop edi
            c.esi = Pop(c);  // 0031F885 pop esi
            return Ret(c, 0x8);  // 0031F886 ret 0x08
        }
        SetLow8(c.eax, ((c.eax & 0xFF) | 0x2u));  // 0031F872 or al, 0x02
        W8(c.ecx + 0x44u, uint8_t((c.eax & 0xFF)));  // 0031F874 mov [ecx+0x44], al
        c.ecx = R32(c.ecx + 0x4u);  // 0031F877 mov ecx, [ecx+0x04]
        c.eax = R32(c.ecx);  // 0031F87A mov eax, [ecx]
        Push(c, 0x3F800000u);  // 0031F87C push 0x3F800000
        CallAt(c, R32(c.eax + 0x78u), 0x0031F884);  // 0031F881 call [eax+0x78]
    }
    c.edi = Pop(c);  // 0031F884 pop edi
    c.esi = Pop(c);  // 0031F885 pop esi
    return Ret(c, 0x8);  // 0031F886 ret 0x08
}

// DialogMgr_ResetAndStop: the dialog's state reset (+0x38 from 0x8ddaa8) and the movie stopped
void DialogMgr_ResetAndStop(X86Context& c) {
    c.eax = 0u;  // 0031F900 xor eax, eax
    W32(c.ecx + 0x40u, c.eax);  // 0031F902 mov [ecx+0x40], eax
    LoadSS(c, 0, R32(0x8DDAA8u));  // 0031F905 movss xmm0, dword ptr [0x008DDAA8]
    Push(c, 0x1u);  // 0031F90D push 0x01
    W32(c.ecx + 0x38u, c.xmm[0].u[0]);  // 0031F90F movss [ecx+0x38], xmm0
    W8(c.ecx + 0x3Cu, uint8_t((c.eax & 0xFF)));  // 0031F914 mov [ecx+0x3C], al
    CallAt(c, 0x00316320, 0x0031F91C);  // 0031F917 call 0x00316320
    c.ecx = Pop(c);  // 0031F91C pop ecx
    return Ret(c);  // 0031F91D ret
}

// HudCompAmmo_Setup: the ammo HUD's seven texts found by name in the layout (0x321650) (ret 4)
void HudCompAmmo_Setup(X86Context& c) {
    Push(c, c.esi);  // 00324640 push esi
    Push(c, c.edi);  // 00324641 push edi
    c.edi = R32(c.esp + 0xCu);  // 00324642 mov edi, [esp+0x0C]
    Push(c, 0x82DF98u);  // 00324646 push 0x82DF98
    c.eax = c.edi;  // 0032464B mov eax, edi
    c.esi = c.ecx;  // 0032464D mov esi, ecx
    CallAt(c, 0x00321650, 0x00324654);  // 0032464F call 0x00321650
    W32(c.esi + 0x8u, c.eax);  // 00324654 mov [esi+0x08], eax
    Push(c, 0x82DF84u);  // 00324657 push 0x82DF84
    c.eax = c.edi;  // 0032465C mov eax, edi
    CallAt(c, 0x00321650, 0x00324663);  // 0032465E call 0x00321650
    W32(c.esi + 0xCu, c.eax);  // 00324663 mov [esi+0x0C], eax
    Push(c, 0x82DF74u);  // 00324666 push 0x82DF74
    c.eax = c.edi;  // 0032466B mov eax, edi
    CallAt(c, 0x00321650, 0x00324672);  // 0032466D call 0x00321650
    W32(c.esi + 0x10u, c.eax);  // 00324672 mov [esi+0x10], eax
    Push(c, 0x82DF60u);  // 00324675 push 0x82DF60
    c.eax = c.edi;  // 0032467A mov eax, edi
    CallAt(c, 0x00321650, 0x00324681);  // 0032467C call 0x00321650
    W32(c.esi + 0x14u, c.eax);  // 00324681 mov [esi+0x14], eax
    Push(c, 0x82DF50u);  // 00324684 push 0x82DF50
    c.eax = c.edi;  // 00324689 mov eax, edi
    CallAt(c, 0x00321650, 0x00324690);  // 0032468B call 0x00321650
    W32(c.esi + 0x18u, c.eax);  // 00324690 mov [esi+0x18], eax
    Push(c, 0x82DF3Cu);  // 00324693 push 0x82DF3C
    c.eax = c.edi;  // 00324698 mov eax, edi
    CallAt(c, 0x00321650, 0x0032469F);  // 0032469A call 0x00321650
    W32(c.esi + 0x1Cu, c.eax);  // 0032469F mov [esi+0x1C], eax
    Push(c, 0x82DF2Cu);  // 003246A2 push 0x82DF2C
    c.eax = c.edi;  // 003246A7 mov eax, edi
    CallAt(c, 0x00321650, 0x003246AE);  // 003246A9 call 0x00321650
    c.edi = Pop(c);  // 003246AE pop edi
    W32(c.esi + 0x20u, c.eax);  // 003246AF mov [esi+0x20], eax
    c.esi = Pop(c);  // 003246B2 pop esi
    return Ret(c, 0x4);  // 003246B3 ret 0x04
}

// Panel_ReadTextDesc: a text panel's description read from the stream: colour, string, font and three flags (ret 4)
void Panel_ReadTextDesc(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.ebx);  // 0032C0B0 push ebx
    c.ebx = c.eax;  // 0032C0B1 mov ebx, eax
    c.eax = R32(c.edi);  // 0032C0B3 mov eax, [edi]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 + 0x2u)));  // 0032C0B5 mov cl, [eax+ebx*1+0x02]
    SetLow8(c.edx, uint32_t(R8(c.eax + c.ebx * 1 + 0x1u)));  // 0032C0B9 mov dl, [eax+ebx*1+0x01]
    c.eax = c.eax + 0x4u;  // 0032C0BD add eax, 0x04
    Push(c, c.ebp);  // 0032C0C0 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0032C0C1 mov ebp, [esp+0x0C]
    W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0032C0C5 mov [esp+0x0C], cl
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 - 0x4u)));  // 0032C0C9 mov cl, [eax+ebx*1-0x04]
    W8(c.esp + 0xDu, uint8_t((c.edx & 0xFF)));  // 0032C0CD mov [esp+0x0D], dl
    SetLow8(c.edx, uint32_t(R8(c.eax + c.ebx * 1 - 0x1u)));  // 0032C0D1 mov dl, [eax+ebx*1-0x01]
    W32(c.edi, c.eax);  // 0032C0D5 mov [edi], eax
    W8(c.esp + 0xEu, uint8_t((c.ecx & 0xFF)));  // 0032C0D7 mov [esp+0x0E], cl
    W8(c.esp + 0xFu, uint8_t((c.edx & 0xFF)));  // 0032C0DB mov [esp+0x0F], dl
    c.eax = R32(c.esp + 0xCu);  // 0032C0DF mov eax, [esp+0x0C]
    W32(c.ebp + 0x8u, c.eax);  // 0032C0E3 mov [ebp+0x08], eax
    c.eax = R32(c.edi);  // 0032C0E6 mov eax, [edi]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1)));  // 0032C0E8 mov cl, [eax+ebx*1]
    c.eax = c.eax + 1u;  // 0032C0EB inc eax
    flags_a = (c.ecx & 0xFF);  // 0032C0EC test cl, cl
    W32(c.edi, c.eax);  // 0032C0EE mov [edi], eax
    SetLow8(c.eax, (flags_a != 0) ? 1u : 0u);  // 0032C0F0 setnz al
    flags_a = (c.eax & 0xFF);  // 0032C0F3 test al, al
    W8(c.ebp + 0xCu, uint8_t((c.eax & 0xFF)));  // 0032C0F5 mov [ebp+0x0C], al
    if (flags_a != 0) {  // 0032C0F8 jz 0x0032C142
        Push(c, c.esi);  // 0032C0FA push esi
        c.eax = c.edi;  // 0032C0FB mov eax, edi
        c.ecx = c.ebx;  // 0032C0FD mov ecx, ebx
        CallAt(c, 0x00316530, 0x0032C104);  // 0032C0FF call 0x00316530
        c.esi = c.eax;  // 0032C104 mov esi, eax
        W32(c.ebp + 0x4u, c.eax);  // 0032C106 mov [ebp+0x04], eax
        CallAt(c, 0x00322B30, 0x0032C10E);  // 0032C109 call 0x00322B30
        W32(c.ebp, c.eax);  // 0032C10E mov [ebp], eax
        c.eax = R32(c.edi);  // 0032C111 mov eax, [edi]
        SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1)));  // 0032C113 mov cl, [eax+ebx*1]
        c.eax = c.eax + 1u;  // 0032C116 inc eax
        W32(c.edi, c.eax);  // 0032C117 mov [edi], eax
        // test cl, cl
        SetLow8(c.ecx, (int8_t(((c.ecx & 0xFF) & (c.ecx & 0xFF))) != 0) ? 1u : 0u);  // 0032C11B setnz cl
        W8(c.ebp + 0xDu, uint8_t((c.ecx & 0xFF)));  // 0032C11E mov [ebp+0x0D], cl
        c.eax = R32(c.edi);  // 0032C121 mov eax, [edi]
        SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1)));  // 0032C123 mov cl, [eax+ebx*1]
        c.eax = c.eax + 1u;  // 0032C126 inc eax
        W32(c.edi, c.eax);  // 0032C127 mov [edi], eax
        // test cl, cl
        SetLow8(c.edx, (int8_t(((c.ecx & 0xFF) & (c.ecx & 0xFF))) != 0) ? 1u : 0u);  // 0032C12B setnz dl
        W8(c.ebp + 0xEu, uint8_t((c.edx & 0xFF)));  // 0032C12E mov [ebp+0x0E], dl
        c.eax = R32(c.edi);  // 0032C131 mov eax, [edi]
        SetLow8(c.ebx, uint32_t(R8(c.eax + c.ebx * 1)));  // 0032C133 mov bl, [eax+ebx*1]
        c.eax = c.eax + 1u;  // 0032C136 inc eax
        W32(c.edi, c.eax);  // 0032C137 mov [edi], eax
        // test bl, bl
        SetLow8(c.eax, (int8_t(((c.ebx & 0xFF) & (c.ebx & 0xFF))) != 0) ? 1u : 0u);  // 0032C13B setnz al
        W8(c.ebp + 0xFu, uint8_t((c.eax & 0xFF)));  // 0032C13E mov [ebp+0x0F], al
        c.esi = Pop(c);  // 0032C141 pop esi
    }
    c.ebp = Pop(c);  // 0032C142 pop ebp
    c.ebx = Pop(c);  // 0032C143 pop ebx
    return Ret(c, 0x4);  // 0032C144 ret 0x04
}

// UIMenu_AddSoundItem: a sound menu item (0x18 bytes) made and put in the slot of the argument, 0 when the allocation fails (ret 8)
void UIMenu_AddSoundItem(X86Context& c) {
    Push(c, c.esi);  // 0032E9B0 push esi
    Push(c, c.edi);  // 0032E9B1 push edi
    Push(c, 0x18u);  // 0032E9B2 push 0x18
    c.esi = c.ecx;  // 0032E9B4 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0032E9BB);  // 0032E9B6 call 0x00042C10
    c.edi = c.eax;  // 0032E9BB mov edi, eax
    c.esp = c.esp + 0x4u;  // 0032E9BD add esp, 0x04
    // test edi, edi
    if (c.edi != 0) {  // 0032E9C2 jz 0x0032E9E5
        c.eax = R32(c.esp + 0x10u);  // 0032E9C4 mov eax, [esp+0x10]
        Push(c, 0x1u);  // 0032E9C8 push 0x01
        Push(c, c.esi);  // 0032E9CA push esi
        Push(c, c.eax);  // 0032E9CB push eax
        c.eax = 0x8u;  // 0032E9CC mov eax, 0x08
        CallAt(c, 0x0032A7E0, 0x0032E9D6);  // 0032E9D1 call 0x0032A7E0
        c.ecx = R32(c.esi + 0x4u);  // 0032E9D6 mov ecx, [esi+0x04]
        c.edx = R32(c.esp + 0xCu);  // 0032E9D9 mov edx, [esp+0x0C]
        c.edi = Pop(c);  // 0032E9DD pop edi
        W32(c.ecx + c.edx * 4, c.eax);  // 0032E9DE mov [ecx+edx*4], eax
        c.esi = Pop(c);  // 0032E9E1 pop esi
        return Ret(c, 0x8);  // 0032E9E2 ret 0x08
    }
    c.ecx = R32(c.esi + 0x4u);  // 0032E9E5 mov ecx, [esi+0x04]
    c.edx = R32(c.esp + 0xCu);  // 0032E9E8 mov edx, [esp+0x0C]
    c.eax = 0u;  // 0032E9EC xor eax, eax
    c.edi = Pop(c);  // 0032E9EE pop edi
    W32(c.ecx + c.edx * 4, c.eax);  // 0032E9EF mov [ecx+edx*4], eax
    c.esi = Pop(c);  // 0032E9F2 pop esi
    return Ret(c, 0x8);  // 0032E9F3 ret 0x08
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(002F4A50) { Scr_TeamFromString(ctx); }
DECOMP_FUNC(002F5140) { SetFlag95F91F_IfZero(ctx); }
DECOMP_FUNC(002F60F0) { HudElem_SetDefaultScale(ctx); }
DECOMP_FUNC(002F6950) { GScr_ClearLookTarget(ctx); }
DECOMP_FUNC(002F6AC0) { GScr_SetLookAtPoint(ctx); }
DECOMP_FUNC(002F6CF0) { GScr_ClearAimFlag(ctx); }
DECOMP_FUNC(002F6F40) { GScr_SetTurnSpeed(ctx); }
DECOMP_FUNC(002F6FB0) { GScr_SetTurnRange(ctx); }
DECOMP_FUNC(002F9AD0) { GScr_GetEntityScriptObject(ctx); }
DECOMP_FUNC(002FB160) { Entity_SetOriginReset(ctx); }
DECOMP_FUNC(002FD420) { GScr_SetAnimTreeFlags(ctx); }
DECOMP_FUNC(002FD6E0) { Vehicle_DrawCountWarning(ctx); }
DECOMP_FUNC(002FF840) { Scr_FreeStrings(ctx); }
DECOMP_FUNC(003019B0) { GScr_StopSoundOnEntity(ctx); }
DECOMP_FUNC(00301A50) { GScr_PlaySoundAtVolume(ctx); }
DECOMP_FUNC(00301C80) { Rumble_Start(ctx); }
DECOMP_FUNC(00304500) { GScr_GetModelName(ctx); }
DECOMP_FUNC(003050B0) { GScr_GetTagOrigin(ctx); }
DECOMP_FUNC(00305330) { Spawn_EntityAtPoint(ctx); }
DECOMP_FUNC(00306030) { Spawn_EntityAtPointAngles(ctx); }
DECOMP_FUNC(003061E0) { Spawn_ItemAtPoint(ctx); }
DECOMP_FUNC(00308FB0) { Scr_CallWithEmptyString(ctx); }
DECOMP_FUNC(0030D1E0) { FE_SplitPlayTime_Advance(ctx); }
DECOMP_FUNC(0030E6F0) { ControllerConfigMenu_SetTexts(ctx); }
DECOMP_FUNC(00314550) { DialogMgr_DrawOverlay(ctx); }
DECOMP_FUNC(003145C0) { DialogMgr_DrawIfActive(ctx); }
DECOMP_FUNC(003151C0) { UIMenu_AddItem(ctx); }
DECOMP_FUNC(00316480) { Stream_ReadVec3BE(ctx); }
DECOMP_FUNC(00316530) { Stream_ReadString(ctx); }
DECOMP_FUNC(00319310) { HudCompAmmo_Update(ctx); }
DECOMP_FUNC(0031B6B0) { CreateProfileMenu_Draw(ctx); }
DECOMP_FUNC(0031F7F0) { DialogMgr_OnButtonUp(ctx); }
DECOMP_FUNC(0031F900) { DialogMgr_ResetAndStop(ctx); }
DECOMP_FUNC(00324640) { HudCompAmmo_Setup(ctx); }
DECOMP_FUNC(0032C0B0) { Panel_ReadTextDesc(ctx); }
DECOMP_FUNC(0032E9B0) { UIMenu_AddSoundItem(ctx); }

// ---- from game_small2.cpp ----
// Small game functions, second batch: the server frame, weapons and inventory script methods, movers, links, models,
// sounds and anim trees of entities, script waits and threads, the script heaps.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// AnimJob_IsDone: whether an anim job (ecx) has ended: its entity's context (0x95f638 slot +0x38, +0xdc) or its flag +0x18; when done its result +0x10 is returned and +0xc set (ret 4)
void AnimJob_IsDone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x18u);  // 002F6450 mov edx, [ecx+0x18]
    ua = c.edx; ub = 0x1u;
    Push(c, c.esi);  // 002F6456 push esi
    c.esi = R32(0x95F638u);  // 002F6457 mov esi, [0x0095F638]
    if (ua != ub) goto loc_002F6483;  // 002F645D jnz 0x002F6483
    c.eax = R32(c.ecx + 0x14u);  // 002F645F mov eax, [ecx+0x14]
    c.eax = R32(c.eax + 0x28u);  // 002F6462 mov eax, [eax+0x28]
    if (c.eax == 0xFFFFFFFFu) goto loc_002F6483;  // 002F6468 jz 0x002F6483
    c.eax = R32(c.esi + c.eax * 4 + 0x38u);  // 002F646A mov eax, [esi+eax*4+0x38]
    if (c.eax == 0) goto loc_002F6483;  // 002F6470 jz 0x002F6483
    Push(c, c.edi);  // 002F6472 push edi
    c.edi = R32(c.eax + 0xDCu);  // 002F6473 mov edi, [eax+0xDC]
    SetLow8(c.eax, (c.edi == 0) ? 1u : 0u);  // 002F647B setz al
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 002F6480 pop edi
    if (ua != 0) goto loc_002F64A8;  // 002F6481 jnz 0x002F64A8
loc_002F6483:
    if (c.edx != 0) goto loc_002F64B3;  // 002F6485 jnz 0x002F64B3
    c.edx = R32(c.ecx + 0x14u);  // 002F6487 mov edx, [ecx+0x14]
    c.eax = R32(c.edx + 0x28u);  // 002F648A mov eax, [edx+0x28]
    if (c.eax == 0xFFFFFFFFu) goto loc_002F64A8;  // 002F6490 jz 0x002F64A8
    c.eax = R32(c.esi + c.eax * 4 + 0x38u);  // 002F6492 mov eax, [esi+eax*4+0x38]
    if (c.eax == 0) goto loc_002F64A8;  // 002F6498 jz 0x002F64A8
    SetLow8(c.eax, (R32(c.eax + 0xDCu) == 0x3u) ? 1u : 0u);  // 002F64A1 setz al
    if ((c.eax & 0xFF) == 0) goto loc_002F64B3;  // 002F64A6 jz 0x002F64B3
loc_002F64A8:
    c.eax = R32(c.ecx + 0x10u);  // 002F64A8 mov eax, [ecx+0x10]
    W8(c.ecx + 0xCu, uint8_t(0x1u));  // 002F64AB mov byte ptr [ecx+0x0C], 0x01
    c.esi = Pop(c);  // 002F64AF pop esi
    return Ret(c, 0x4);  // 002F64B0 ret 0x04
loc_002F64B3:
    c.eax = 0u;  // 002F64B3 xor eax, eax
    c.esi = Pop(c);  // 002F64B5 pop esi
    return Ret(c, 0x4);  // 002F64B6 ret 0x04
}

// SmallHeap_Create: the small-block heap (sizes 0x100 of 0x40, 0x4b0 bytes) made (0x3c bytes, 0x44770) and kept at 0x95f490
void SmallHeap_Create(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xC4u;  // 002F67A0 sub esp, 0xC4
    Push(c, c.edi);  // 002F67A6 push edi
    c.edi = 0u;  // 002F67A7 xor edi, edi
    W32(c.esp + 0x4u, c.edi);  // 002F67A9 mov [esp+0x04], edi
    c.eax = c.esp + 0x10u;  // 002F67AD lea eax, [esp+0x10]
    c.ecx = 0x10u;  // 002F67B1 mov ecx, 0x10
    c.edx = 0x4u;  // 002F67B6 mov edx, 0x04
    goto loc_002F67C0;  // 002F67BB jmp 0x002F67C0
loc_002F67C0:
    W32(c.eax - 0x8u, c.edi);  // 002F67C0 mov [eax-0x08], edi
    W32(c.eax - 0x4u, c.edx);  // 002F67C3 mov [eax-0x04], edx
    W32(c.eax, c.edi);  // 002F67C6 mov [eax], edi
    c.eax = c.eax + 0xCu;  // 002F67C8 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 002F67CB dec ecx
    if (c.ecx != 0) goto loc_002F67C0;  // 002F67CC jnz 0x002F67C0
    c.eax = R32(c.esp + 0x4u);  // 002F67CE mov eax, [esp+0x04]
    ua = c.eax; ub = 0x10u;
    Push(c, c.esi);  // 002F67D5 push esi
    c.ecx = 0x100u;  // 002F67D6 mov ecx, 0x100
    c.edx = 0x40u;  // 002F67DB mov edx, 0x40
    c.esi = 0x4B0u;  // 002F67E0 mov esi, 0x4B0
    if (int32_t(ua) < int32_t(ub)) {  // 002F67E5 jnl 0x002F67FA
        c.eax = c.eax + c.eax * 2;  // 002F67E7 lea eax, [eax+eax*2]
        c.eax = c.esp + c.eax * 4 + 0xCu;  // 002F67EA lea eax, [esp+eax*4+0x0C]
        W32(c.eax, c.ecx);  // 002F67EE mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 002F67F0 mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.esi);  // 002F67F3 mov [eax+0x08], esi
        W32(c.esp + 0x8u, R32(c.esp + 0x8u) + 1u);  // 002F67F6 inc [esp+0x08]
    }
    Push(c, 0x3Cu);  // 002F67FA push 0x3C
    CallAt(c, 0x00042C10, 0x002F6801);  // 002F67FC call 0x00042C10
    c.esp = c.esp + 0x4u;  // 002F6801 add esp, 0x04
    ua = c.eax; ub = c.edi;
    c.esi = Pop(c);  // 002F6806 pop esi
    if (ua != ub) {  // 002F6807 jz 0x002F6825
        Push(c, c.edi);  // 002F6809 push edi
        Push(c, 0x1u);  // 002F680A push 0x01
        c.ecx = c.esp + 0xCu;  // 002F680C lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 002F6810 push ecx
        c.ecx = c.eax;  // 002F6811 mov ecx, eax
        CallAt(c, 0x00044770, 0x002F6818);  // 002F6813 call 0x00044770
        W32(0x95F490u, c.eax);  // 002F6818 mov [0x0095F490], eax
        c.edi = Pop(c);  // 002F681D pop edi
        c.esp = c.esp + 0xC4u;  // 002F681E add esp, 0xC4
        return Ret(c);  // 002F6824 ret
    }
    W32(0x95F490u, c.edi);  // 002F6825 mov [0x0095F490], edi
    c.edi = Pop(c);  // 002F682B pop edi
    c.esp = c.esp + 0xC4u;  // 002F682C add esp, 0xC4
    return Ret(c);  // 002F6832 ret
}

// Ent_SetLookTarget: an entity's look target (handle checked in the table 0x97a968): its actor (+0x248) gets the flag +0x1c8, the target's number +0x1cc and the offset vector (zero when the argument's is zero); an error when the actor has no head (+0x350)
void Ent_SetLookTarget(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F69D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F69D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F69D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6ABE;  // 002F69E0 jnl 0x002F6ABE
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F69E6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F69ED shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6ABE;  // 002F69F2 jnz 0x002F6ABE
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F69F8 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6ABE;  // 002F6A01 jz 0x002F6ABE
    Push(c, c.esi);  // 002F6A07 push esi
    c.esi = R32(c.eax + 0x248u);  // 002F6A08 mov esi, [eax+0x248]
    if (c.esi == 0) goto loc_002F6ABD;  // 002F6A10 jz 0x002F6ABD
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x350u)));  // 002F6A16 cvtsi2ss xmm0, [eax+0x350]
    c.xmm[1] = X86Xmm{};  // 002F6A1E xorps xmm1, xmm1
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 002F6A24 jb 0x002F6A33
        Push(c, 0x831938u);  // 002F6A26 push 0x831938
        CallAt(c, 0x002A93D0, 0x002F6A30);  // 002F6A2B call 0x002A93D0
        c.esp = c.esp + 0x4u;  // 002F6A30 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCu);  // 002F6A33 mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 002F6A37 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6A39 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6ABD;  // 002F6A43 jnl 0x002F6ABD
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6A45 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6A4C shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6ABD;  // 002F6A51 jnz 0x002F6ABD
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6A53 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6ABD;  // 002F6A5C jz 0x002F6ABD
    Push(c, c.edi);  // 002F6A5E push edi
    c.edi = R32(c.esp + 0x14u);  // 002F6A5F mov edi, [esp+0x14]
    W32(c.esi + 0x1C8u, 0x1u);  // 002F6A63 mov dword ptr [esi+0x1C8], 0x01
    c.eax = R32(c.eax + 0x224u);  // 002F6A6D mov eax, [eax+0x224]
    c.ecx = c.edi;  // 002F6A73 mov ecx, edi
    W32(c.esi + 0x1CCu, c.eax);  // 002F6A75 mov [esi+0x1CC], eax
    CallAt(c, 0x00013E30, 0x002F6A80);  // 002F6A7B call 0x00013E30
    if ((c.eax & 0xFF) != 0) {  // 002F6A82 jz 0x002F6AA1
        c.eax = R32(c.edi);  // 002F6A84 mov eax, [edi]
        W32(c.esi + 0x1DCu, c.eax);  // 002F6A86 mov [esi+0x1DC], eax
        c.ecx = R32(c.edi + 0x4u);  // 002F6A8C mov ecx, [edi+0x04]
        W32(c.esi + 0x1E0u, c.ecx);  // 002F6A8F mov [esi+0x1E0], ecx
        c.edx = R32(c.edi + 0x8u);  // 002F6A95 mov edx, [edi+0x08]
        c.edi = Pop(c);  // 002F6A98 pop edi
        W32(c.esi + 0x1E4u, c.edx);  // 002F6A99 mov [esi+0x1E4], edx
        c.esi = Pop(c);  // 002F6A9F pop esi
        return Ret(c);  // 002F6AA0 ret
    }
    c.xmm[0] = X86Xmm{};  // 002F6AA1 xorps xmm0, xmm0
    W32(c.esi + 0x1DCu, c.xmm[0].u[0]);  // 002F6AA4 movss [esi+0x1DC], xmm0
    W32(c.esi + 0x1E0u, c.xmm[0].u[0]);  // 002F6AAC movss [esi+0x1E0], xmm0
    W32(c.esi + 0x1E4u, c.xmm[0].u[0]);  // 002F6AB4 movss [esi+0x1E4], xmm0
    c.edi = Pop(c);  // 002F6ABC pop edi
loc_002F6ABD:
    c.esi = Pop(c);  // 002F6ABD pop esi
loc_002F6ABE:
    return Ret(c);  // 002F6ABE ret
}

// Ent_GetWeaponAmmo: the ammo of a weapon (by name, 0x1f1443 against the names at 0x8d23a8) of an entity's inventory (+0x23c): its clip count (+0x280) by the weapon's slot (0x95f4d8 +0x5a0); 0 for a bad entity or weapon
void Ent_GetWeaponAmmo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F73C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F73C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F73C6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 002F73D0 push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F7487;  // 002F73D1 jnl 0x002F7487
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F73D7 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F73DE shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7487;  // 002F73E3 jnz 0x002F7487
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002F73E9 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002F7487;  // 002F73F2 jz 0x002F7487
    c.eax = R32(c.ebx + 0x23Cu);  // 002F73F8 mov eax, [ebx+0x23C]
    if (c.eax == 0) goto loc_002F7487;  // 002F7400 jz 0x002F7487
    Push(c, c.ebp);  // 002F7406 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002F7407 mov ebp, [esp+0x10]
    c.eax = R32(c.ebp);  // 002F740B mov eax, [ebp]
    ua = c.eax;
    Push(c, c.esi);  // 002F7410 push esi
    Push(c, c.edi);  // 002F7411 push edi
    if (ua != 0) {  // 002F7412 jz 0x002F7419
        c.edi = c.eax + 0x6u;  // 002F7414 lea edi, [eax+0x06]
        goto loc_002F741B;  // 002F7417 jmp 0x002F741B
    }
    c.edi = 0u;  // 002F7419 xor edi, edi
loc_002F741B:
    c.esi = 0u;  // 002F741B xor esi, esi
    c.ecx = c.ecx;  // 002F741D lea ecx, [ecx]
loc_002F7420:
    c.eax = R32(c.esi * 4 + 0x8D23A8u);  // 002F7420 mov eax, [esi*4+0x8D23A8]
    Push(c, c.eax);  // 002F7427 push eax
    Push(c, c.edi);  // 002F7428 push edi
    CallAt(c, 0x001F1443, 0x002F742E);  // 002F7429 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F742E add esp, 0x08
    if (c.eax != 0) {  // 002F7433 jz 0x002F743F
        c.esi = c.esi + 1u;  // 002F7435 inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002F7420;  // 002F7439 jl 0x002F7420
        c.esi = 0u;  // 002F743B xor esi, esi
        goto loc_002F7443;  // 002F743D jmp 0x002F7443
    }
    if (c.esi != 0) goto loc_002F745F;  // 002F7441 jnz 0x002F745F
loc_002F7443:
    c.eax = R32(c.ebp);  // 002F7443 mov eax, [ebp]
    if (c.eax != 0) {  // 002F7448 jz 0x002F744F
        c.eax = c.eax + 0x6u;  // 002F744A add eax, 0x06
        goto loc_002F7451;  // 002F744D jmp 0x002F7451
    }
    c.eax = 0u;  // 002F744F xor eax, eax
loc_002F7451:
    Push(c, c.eax);  // 002F7451 push eax
    Push(c, 0x831CB0u);  // 002F7452 push 0x831CB0
    CallAt(c, 0x002A93D0, 0x002F745C);  // 002F7457 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F745C add esp, 0x08
loc_002F745F:
    c.ecx = R32(c.ebx + 0x23Cu);  // 002F745F mov ecx, [ebx+0x23C]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + c.esi * 1 + 0x3F8u)))));  // 002F7465 movsx eax, byte ptr [ecx+esi*1+0x3F8]
    ua = c.eax;
    c.edi = Pop(c);  // 002F746F pop edi
    c.esi = Pop(c);  // 002F7470 pop esi
    c.ebp = Pop(c);  // 002F7471 pop ebp
    if (ua == 0) goto loc_002F7487;  // 002F7472 jz 0x002F7487
    c.edx = R32(0x95F4D8u);  // 002F7474 mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.eax * 4);  // 002F747A mov eax, [edx+eax*4]
    c.eax = R32(c.eax + 0x5A0u);  // 002F747D mov eax, [eax+0x5A0]
    if (c.eax != 0) goto loc_002F748B;  // 002F7485 jnz 0x002F748B
loc_002F7487:
    c.eax = 0u;  // 002F7487 xor eax, eax
    c.ebx = Pop(c);  // 002F7489 pop ebx
    return Ret(c);  // 002F748A ret
loc_002F748B:
    c.eax = R32(c.ecx + c.eax * 4 + 0x280u);  // 002F748B mov eax, [ecx+eax*4+0x280]
    c.ebx = Pop(c);  // 002F7492 pop ebx
    return Ret(c);  // 002F7493 ret
}

// Ent_SetWeaponAmmo: the clip (+0x280, at most 0x935338) or reserve (+0x110, at most 0x929818) ammo of a named weapon of an entity's inventory set, clamped at 0
void Ent_SetWeaponAmmo(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F74A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F74A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F74A6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F75D9;  // 002F74B0 jnl 0x002F75D9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F74B6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F74BD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F75D9;  // 002F74C2 jnz 0x002F75D9
    Push(c, c.ebx);  // 002F74C8 push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002F74C9 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002F75D8;  // 002F74D2 jz 0x002F75D8
    c.eax = R32(c.ebx + 0x23Cu);  // 002F74D8 mov eax, [ebx+0x23C]
    if (c.eax == 0) goto loc_002F75D8;  // 002F74E0 jz 0x002F75D8
    Push(c, c.ebp);  // 002F74E6 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002F74E7 mov ebp, [esp+0x10]
    c.eax = R32(c.ebp);  // 002F74EB mov eax, [ebp]
    ua = c.eax;
    Push(c, c.esi);  // 002F74F0 push esi
    Push(c, c.edi);  // 002F74F1 push edi
    if (ua != 0) {  // 002F74F2 jz 0x002F74F9
        c.edi = c.eax + 0x6u;  // 002F74F4 lea edi, [eax+0x06]
        goto loc_002F74FB;  // 002F74F7 jmp 0x002F74FB
    }
    c.edi = 0u;  // 002F74F9 xor edi, edi
loc_002F74FB:
    c.esi = 0u;  // 002F74FB xor esi, esi
    c.ecx = c.ecx;  // 002F74FD lea ecx, [ecx]
loc_002F7500:
    c.eax = R32(c.esi * 4 + 0x8D23A8u);  // 002F7500 mov eax, [esi*4+0x8D23A8]
    Push(c, c.eax);  // 002F7507 push eax
    Push(c, c.edi);  // 002F7508 push edi
    CallAt(c, 0x001F1443, 0x002F750E);  // 002F7509 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F750E add esp, 0x08
    if (c.eax != 0) {  // 002F7513 jz 0x002F751F
        c.esi = c.esi + 1u;  // 002F7515 inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002F7500;  // 002F7519 jl 0x002F7500
        c.esi = 0u;  // 002F751B xor esi, esi
        goto loc_002F7523;  // 002F751D jmp 0x002F7523
    }
    if (c.esi != 0) goto loc_002F753F;  // 002F7521 jnz 0x002F753F
loc_002F7523:
    c.eax = R32(c.ebp);  // 002F7523 mov eax, [ebp]
    if (c.eax != 0) {  // 002F7528 jz 0x002F752F
        c.eax = c.eax + 0x6u;  // 002F752A add eax, 0x06
        goto loc_002F7531;  // 002F752D jmp 0x002F7531
    }
    c.eax = 0u;  // 002F752F xor eax, eax
loc_002F7531:
    Push(c, c.eax);  // 002F7531 push eax
    Push(c, 0x831CB0u);  // 002F7532 push 0x831CB0
    CallAt(c, 0x002A93D0, 0x002F753C);  // 002F7537 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F753C add esp, 0x08
loc_002F753F:
    c.edi = R32(c.ebx + 0x23Cu);  // 002F753F mov edi, [ebx+0x23C]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + c.esi * 1 + 0x3F8u)))));  // 002F7545 movsx eax, byte ptr [edi+esi*1+0x3F8]
    if (c.eax == 0) goto loc_002F75D5;  // 002F754F jz 0x002F75D5
    c.ecx = R32(0x95F4D8u);  // 002F7555 mov ecx, [0x0095F4D8]
    c.eax = R32(c.ecx + c.eax * 4);  // 002F755B mov eax, [ecx+eax*4]
    c.ecx = R32(c.eax + 0x6ECu);  // 002F755E mov ecx, [eax+0x6EC]
    if (c.ecx != 0) {  // 002F7566 jz 0x002F75A1
        c.ecx = R32(c.eax + 0x5A0u);  // 002F7568 mov ecx, [eax+0x5A0]
        if (c.ecx == 0) goto loc_002F75D5;  // 002F7570 jz 0x002F75D5
        c.eax = R32(c.esp + 0x1Cu);  // 002F7572 mov eax, [esp+0x1C]
        if (int32_t(c.eax) < 0) {  // 002F7578 jnl 0x002F7588
            c.eax = 0u;  // 002F757A xor eax, eax
            W32(c.edi + c.ecx * 4 + 0x280u, c.eax);  // 002F757C mov [edi+ecx*4+0x280], eax
            c.edi = Pop(c);  // 002F7583 pop edi
            c.esi = Pop(c);  // 002F7584 pop esi
            c.ebp = Pop(c);  // 002F7585 pop ebp
            c.ebx = Pop(c);  // 002F7586 pop ebx
            return Ret(c);  // 002F7587 ret
        }
        c.edx = R32(c.ecx * 4 + 0x935338u);  // 002F7588 mov edx, [ecx*4+0x935338]
        if (int32_t(c.eax) > int32_t(c.edx)) {  // 002F7591 jle 0x002F7595
            c.eax = c.edx;  // 002F7593 mov eax, edx
        }
        W32(c.edi + c.ecx * 4 + 0x280u, c.eax);  // 002F7595 mov [edi+ecx*4+0x280], eax
        c.edi = Pop(c);  // 002F759C pop edi
        c.esi = Pop(c);  // 002F759D pop esi
        c.ebp = Pop(c);  // 002F759E pop ebp
        c.ebx = Pop(c);  // 002F759F pop ebx
        return Ret(c);  // 002F75A0 ret
    }
    c.ecx = R32(c.eax + 0x598u);  // 002F75A1 mov ecx, [eax+0x598]
    if (c.ecx == 0) goto loc_002F75D5;  // 002F75A9 jz 0x002F75D5
    c.eax = R32(c.esp + 0x1Cu);  // 002F75AB mov eax, [esp+0x1C]
    if (int32_t(c.eax) < 0) {  // 002F75B1 jnl 0x002F75C1
        c.eax = 0u;  // 002F75B3 xor eax, eax
        W32(c.edi + c.ecx * 4 + 0x110u, c.eax);  // 002F75B5 mov [edi+ecx*4+0x110], eax
        c.edi = Pop(c);  // 002F75BC pop edi
        c.esi = Pop(c);  // 002F75BD pop esi
        c.ebp = Pop(c);  // 002F75BE pop ebp
        c.ebx = Pop(c);  // 002F75BF pop ebx
        return Ret(c);  // 002F75C0 ret
    }
    c.edx = R32(c.ecx * 4 + 0x929818u);  // 002F75C1 mov edx, [ecx*4+0x929818]
    if (int32_t(c.eax) > int32_t(c.edx)) {  // 002F75CA jle 0x002F75CE
        c.eax = c.edx;  // 002F75CC mov eax, edx
    }
    W32(c.edi + c.ecx * 4 + 0x110u, c.eax);  // 002F75CE mov [edi+ecx*4+0x110], eax
loc_002F75D5:
    c.edi = Pop(c);  // 002F75D5 pop edi
    c.esi = Pop(c);  // 002F75D6 pop esi
    c.ebp = Pop(c);  // 002F75D7 pop ebp
loc_002F75D8:
    c.ebx = Pop(c);  // 002F75D8 pop ebx
loc_002F75D9:
    return Ret(c);  // 002F75D9 ret
}

// Ent_GetWeaponAmmoAny: the clip (+0x280) or reserve (+0x110) ammo of a named weapon of an entity's inventory, by whether the weapon uses a clip (+0x6ec)
void Ent_GetWeaponAmmoAny(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F75E0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F75E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F75E6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 002F75F0 push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F7689;  // 002F75F1 jnl 0x002F7689
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F75F7 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F75FE shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7689;  // 002F7603 jnz 0x002F7689
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002F7609 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002F7689;  // 002F7612 jz 0x002F7689
    c.eax = R32(c.ebx + 0x23Cu);  // 002F7614 mov eax, [ebx+0x23C]
    if (c.eax == 0) goto loc_002F7689;  // 002F761C jz 0x002F7689
    Push(c, c.ebp);  // 002F761E push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002F761F mov ebp, [esp+0x10]
    c.eax = R32(c.ebp);  // 002F7623 mov eax, [ebp]
    ua = c.eax;
    Push(c, c.esi);  // 002F7628 push esi
    Push(c, c.edi);  // 002F7629 push edi
    if (ua != 0) {  // 002F762A jz 0x002F7631
        c.edi = c.eax + 0x6u;  // 002F762C lea edi, [eax+0x06]
        goto loc_002F7633;  // 002F762F jmp 0x002F7633
    }
    c.edi = 0u;  // 002F7631 xor edi, edi
loc_002F7633:
    c.esi = 0u;  // 002F7633 xor esi, esi
loc_002F7635:
    c.eax = R32(c.esi * 4 + 0x8D23A8u);  // 002F7635 mov eax, [esi*4+0x8D23A8]
    Push(c, c.eax);  // 002F763C push eax
    Push(c, c.edi);  // 002F763D push edi
    CallAt(c, 0x001F1443, 0x002F7643);  // 002F763E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F7643 add esp, 0x08
    if (c.eax != 0) {  // 002F7648 jz 0x002F7654
        c.esi = c.esi + 1u;  // 002F764A inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002F7635;  // 002F764E jl 0x002F7635
        c.esi = 0u;  // 002F7650 xor esi, esi
        goto loc_002F7658;  // 002F7652 jmp 0x002F7658
    }
    if (c.esi != 0) goto loc_002F7674;  // 002F7656 jnz 0x002F7674
loc_002F7658:
    c.eax = R32(c.ebp);  // 002F7658 mov eax, [ebp]
    if (c.eax != 0) {  // 002F765D jz 0x002F7664
        c.eax = c.eax + 0x6u;  // 002F765F add eax, 0x06
        goto loc_002F7666;  // 002F7662 jmp 0x002F7666
    }
    c.eax = 0u;  // 002F7664 xor eax, eax
loc_002F7666:
    Push(c, c.eax);  // 002F7666 push eax
    Push(c, 0x831CB0u);  // 002F7667 push 0x831CB0
    CallAt(c, 0x002A93D0, 0x002F7671);  // 002F766C call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F7671 add esp, 0x08
loc_002F7674:
    c.ecx = R32(c.ebx + 0x23Cu);  // 002F7674 mov ecx, [ebx+0x23C]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + c.esi * 1 + 0x3F8u)))));  // 002F767A movsx eax, byte ptr [ecx+esi*1+0x3F8]
    ua = c.eax;
    c.edi = Pop(c);  // 002F7684 pop edi
    c.esi = Pop(c);  // 002F7685 pop esi
    c.ebp = Pop(c);  // 002F7686 pop ebp
    if (ua != 0) goto loc_002F768D;  // 002F7687 jnz 0x002F768D
loc_002F7689:
    c.eax = 0u;  // 002F7689 xor eax, eax
    c.ebx = Pop(c);  // 002F768B pop ebx
    return Ret(c);  // 002F768C ret
loc_002F768D:
    c.edx = R32(0x95F4D8u);  // 002F768D mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.eax * 4);  // 002F7693 mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x6ECu);  // 002F7696 mov edx, [eax+0x6EC]
    if (c.edx != 0) {  // 002F769E jz 0x002F76AF
        c.eax = R32(c.eax + 0x5A0u);  // 002F76A0 mov eax, [eax+0x5A0]
        c.eax = R32(c.ecx + c.eax * 4 + 0x280u);  // 002F76A6 mov eax, [ecx+eax*4+0x280]
        c.ebx = Pop(c);  // 002F76AD pop ebx
        return Ret(c);  // 002F76AE ret
    }
    c.edx = R32(c.eax + 0x598u);  // 002F76AF mov edx, [eax+0x598]
    c.eax = R32(c.ecx + c.edx * 4 + 0x110u);  // 002F76B5 mov eax, [ecx+edx*4+0x110]
    c.ebx = Pop(c);  // 002F76BC pop ebx
    return Ret(c);  // 002F76BD ret
}

// Ent_GetWeaponName: the script string of a named weapon of an entity's inventory written to the second argument, the empty string (0x984cb0) when it has none
void Ent_GetWeaponName(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F78A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F78A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F78A6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F797B;  // 002F78B0 jnl 0x002F797B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F78B6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F78BD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F797B;  // 002F78C2 jnz 0x002F797B
    Push(c, c.ebx);  // 002F78C8 push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002F78C9 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002F797A;  // 002F78D2 jz 0x002F797A
    c.eax = R32(c.ebx + 0x23Cu);  // 002F78D8 mov eax, [ebx+0x23C]
    if (c.eax == 0) goto loc_002F797A;  // 002F78E0 jz 0x002F797A
    Push(c, c.ebp);  // 002F78E6 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002F78E7 mov ebp, [esp+0x10]
    c.eax = R32(c.ebp);  // 002F78EB mov eax, [ebp]
    ua = c.eax;
    Push(c, c.esi);  // 002F78F0 push esi
    Push(c, c.edi);  // 002F78F1 push edi
    if (ua != 0) {  // 002F78F2 jz 0x002F78F9
        c.edi = c.eax + 0x6u;  // 002F78F4 lea edi, [eax+0x06]
        goto loc_002F78FB;  // 002F78F7 jmp 0x002F78FB
    }
    c.edi = 0u;  // 002F78F9 xor edi, edi
loc_002F78FB:
    c.esi = 0u;  // 002F78FB xor esi, esi
    c.ecx = c.ecx;  // 002F78FD lea ecx, [ecx]
loc_002F7900:
    c.eax = R32(c.esi * 4 + 0x8D23A8u);  // 002F7900 mov eax, [esi*4+0x8D23A8]
    Push(c, c.eax);  // 002F7907 push eax
    Push(c, c.edi);  // 002F7908 push edi
    CallAt(c, 0x001F1443, 0x002F790E);  // 002F7909 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F790E add esp, 0x08
    if (c.eax != 0) {  // 002F7913 jz 0x002F791F
        c.esi = c.esi + 1u;  // 002F7915 inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002F7900;  // 002F7919 jl 0x002F7900
        c.esi = 0u;  // 002F791B xor esi, esi
        goto loc_002F7923;  // 002F791D jmp 0x002F7923
    }
    if (c.esi != 0) goto loc_002F793F;  // 002F7921 jnz 0x002F793F
loc_002F7923:
    c.eax = R32(c.ebp);  // 002F7923 mov eax, [ebp]
    if (c.eax != 0) {  // 002F7928 jz 0x002F792F
        c.eax = c.eax + 0x6u;  // 002F792A add eax, 0x06
        goto loc_002F7931;  // 002F792D jmp 0x002F7931
    }
    c.eax = 0u;  // 002F792F xor eax, eax
loc_002F7931:
    Push(c, c.eax);  // 002F7931 push eax
    Push(c, 0x831CB0u);  // 002F7932 push 0x831CB0
    CallAt(c, 0x002A93D0, 0x002F793C);  // 002F7937 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F793C add esp, 0x08
loc_002F793F:
    c.ecx = R32(c.ebx + 0x23Cu);  // 002F793F mov ecx, [ebx+0x23C]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + c.esi * 1 + 0x3F8u)))));  // 002F7945 movsx eax, byte ptr [ecx+esi*1+0x3F8]
    ua = c.eax;
    c.edi = Pop(c);  // 002F794F pop edi
    c.esi = Pop(c);  // 002F7950 pop esi
    c.ebp = Pop(c);  // 002F7951 pop ebp
    if (ua == 0) {  // 002F7952 jnz 0x002F7964
        c.ecx = R32(c.esp + 0x10u);  // 002F7954 mov ecx, [esp+0x10]
        Push(c, 0x984CB0u);  // 002F7958 push 0x984CB0
        CallAt(c, 0x0011D600, 0x002F7962);  // 002F795D call 0x0011D600
        c.ebx = Pop(c);  // 002F7962 pop ebx
        return Ret(c);  // 002F7963 ret
    }
    c.edx = R32(0x95F4D8u);  // 002F7964 mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.eax * 4);  // 002F796A mov eax, [edx+eax*4]
    c.ecx = R32(c.eax + 0x8u);  // 002F796D mov ecx, [eax+0x08]
    Push(c, c.ecx);  // 002F7970 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 002F7971 mov ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x002F797A);  // 002F7975 call 0x0011DD20
loc_002F797A:
    c.ebx = Pop(c);  // 002F797A pop ebx
loc_002F797B:
    return Ret(c);  // 002F797B ret
}

// Ent_GetWeaponTotalAmmo: whether an entity holds a weapon (by name hash, 0x292fe0, 0x2acb00, in its bit mask): its clip plus reserve ammo written to the third argument
void Ent_GetWeaponTotalAmmo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F8160 mov ecx, [esp+0x04]
    Push(c, c.ebx);  // 002F8164 push ebx
    c.eax = c.ecx;  // 002F8165 mov eax, ecx
    Push(c, c.ebp);  // 002F8167 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 002F8168 mov ebp, [esp+0x14]
    c.eax = c.eax & 0xFFFu;  // 002F816C and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002F8176 push edi
    W32(c.ebp, 0x0u);  // 002F8177 mov dword ptr [ebp], 0x00
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F81A3;  // 002F817E jnl 0x002F81A3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8180 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8187 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F81A3;  // 002F818C jnz 0x002F81A3
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002F818E mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_002F81A3;  // 002F8197 jz 0x002F81A3
    c.ebx = R32(c.edi + 0x23Cu);  // 002F8199 mov ebx, [edi+0x23C]
    if (c.ebx != 0) goto loc_002F81A9;  // 002F81A1 jnz 0x002F81A9
loc_002F81A3:
    c.edi = Pop(c);  // 002F81A3 pop edi
    c.ebp = Pop(c);  // 002F81A4 pop ebp
    SetLow8(c.eax, 0u);  // 002F81A5 xor al, al
    c.ebx = Pop(c);  // 002F81A7 pop ebx
    return Ret(c);  // 002F81A8 ret
loc_002F81A9:
    c.eax = R32(c.esp + 0x14u);  // 002F81A9 mov eax, [esp+0x14]
    c.eax = R32(c.eax);  // 002F81AD mov eax, [eax]
    ua = c.eax;
    Push(c, c.esi);  // 002F81B1 push esi
    if (ua == 0) goto loc_002F81CE;  // 002F81B2 jz 0x002F81CE
    c.edx = c.eax + 0x6u;  // 002F81B4 lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002F81CE;  // 002F81B9 jz 0x002F81CE
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002F81CE;  // 002F81BE jz 0x002F81CE
    CallAt(c, 0x00292FE0, 0x002F81C5);  // 002F81C0 call 0x00292FE0
    c.esi = c.eax;  // 002F81C5 mov esi, eax
    CallAt(c, 0x002ACB00, 0x002F81CC);  // 002F81C7 call 0x002ACB00
    goto loc_002F81D0;  // 002F81CC jmp 0x002F81D0
loc_002F81CE:
    SetLow8(c.eax, 0u);  // 002F81CE xor al, al
loc_002F81D0:
    c.eax = (c.eax & 0xFF);  // 002F81D0 movzx eax, al
    c.ecx = c.eax;  // 002F81D3 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002F81D5 and ecx, 0x1F
    c.edx = 0x1u;  // 002F81D8 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002F81DD shl edx, cl
    c.ecx = c.eax;  // 002F81DF mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002F81E1 sar ecx, 0x05
    if ((R32(c.ebx + c.ecx * 4 + 0x3F0u) & c.edx) == 0) {  // 002F81EB jnz 0x002F81F4
        c.esi = Pop(c);  // 002F81ED pop esi
        c.edi = Pop(c);  // 002F81EE pop edi
        c.ebp = Pop(c);  // 002F81EF pop ebp
        SetLow8(c.eax, 0u);  // 002F81F0 xor al, al
        c.ebx = Pop(c);  // 002F81F2 pop ebx
        return Ret(c);  // 002F81F3 ret
    }
    c.edx = R32(0x95F4D8u);  // 002F81F4 mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.eax * 4);  // 002F81FA mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x5A0u);  // 002F81FD mov edx, [eax+0x5A0]
    c.ecx = R32(c.edi + 0x23Cu);  // 002F8203 mov ecx, [edi+0x23C]
    c.eax = R32(c.eax + 0x598u);  // 002F8209 mov eax, [eax+0x598]
    c.esi = R32(c.ecx + c.eax * 4 + 0x110u);  // 002F820F mov esi, [ecx+eax*4+0x110]
    c.edx = R32(c.ecx + c.edx * 4 + 0x280u);  // 002F8216 mov edx, [ecx+edx*4+0x280]
    c.edx = c.edx + c.esi;  // 002F821D add edx, esi
    c.esi = Pop(c);  // 002F821F pop esi
    c.edi = Pop(c);  // 002F8220 pop edi
    W32(c.ebp, c.edx);  // 002F8221 mov [ebp], edx
    c.ebp = Pop(c);  // 002F8224 pop ebp
    SetLow8(c.eax, 0x1u);  // 002F8225 mov al, 0x01
    c.ebx = Pop(c);  // 002F8227 pop ebx
    return Ret(c);  // 002F8228 ret
}

// Ent_ClearWeapons: every weapon of an entity's inventory (0x95f4d4 of them) loses its ammo and is taken out of its slot (0x2b5530); +0x80 cleared
void Ent_ClearWeapons(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F82A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F82A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F82A6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8352;  // 002F82B0 jnl 0x002F8352
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F82B6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F82BD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8352;  // 002F82C2 jnz 0x002F8352
    Push(c, c.edi);  // 002F82C8 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002F82C9 mov edi, [eax*8+0x97A968]
    c.eax = 0u;  // 002F82D0 xor eax, eax
    if (c.edi == c.eax) goto loc_002F8351;  // 002F82D4 jz 0x002F8351
    c.ecx = R32(c.edi + 0x23Cu);  // 002F82D6 mov ecx, [edi+0x23C]
    if (c.ecx == c.eax) goto loc_002F8351;  // 002F82DE jz 0x002F8351
    Push(c, c.ebp);  // 002F82E0 push ebp
    c.ebp = R32(0x95F4D4u);  // 002F82E1 mov ebp, [0x0095F4D4]
    Push(c, c.esi);  // 002F82E7 push esi
    c.esi = 0x1u;  // 002F82E8 mov esi, 0x01
    ua = c.ebp; ub = c.esi;
    W32(c.ecx + 0x80u, c.eax);  // 002F82EF mov [ecx+0x80], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002F834F;  // 002F82F5 jl 0x002F834F
    Push(c, c.ebx);  // 002F82F7 push ebx
    c.ebx = R32(0x95F4D8u);  // 002F82F8 mov ebx, [0x0095F4D8]
    goto loc_002F8310;  // 002F82FE jmp 0x002F8310
loc_002F8300:
    c.eax = 0u;  // 002F8300 xor eax, eax
    goto loc_002F8310;  // 002F8302 jmp 0x002F8310
loc_002F8310:
    c.ecx = R32(c.ebx + c.esi * 4);  // 002F8310 mov ecx, [ebx+esi*4]
    c.edx = R32(c.ecx + 0x598u);  // 002F8313 mov edx, [ecx+0x598]
    c.ecx = R32(c.edi + 0x23Cu);  // 002F8319 mov ecx, [edi+0x23C]
    W32(c.ecx + c.edx * 4 + 0x110u, c.eax);  // 002F831F mov [ecx+edx*4+0x110], eax
    c.edx = R32(c.ebx + c.esi * 4);  // 002F8326 mov edx, [ebx+esi*4]
    c.ecx = R32(c.edx + 0x5A0u);  // 002F8329 mov ecx, [edx+0x5A0]
    c.edx = R32(c.edi + 0x23Cu);  // 002F832F mov edx, [edi+0x23C]
    W32(c.edx + c.ecx * 4 + 0x280u, c.eax);  // 002F8335 mov [edx+ecx*4+0x280], eax
    c.ecx = R32(c.edi + 0x23Cu);  // 002F833C mov ecx, [edi+0x23C]
    c.eax = c.esi;  // 002F8342 mov eax, esi
    CallAt(c, 0x002B5530, 0x002F8349);  // 002F8344 call 0x002B5530
    c.esi = c.esi + 1u;  // 002F8349 inc esi
    if (int32_t(c.esi) <= int32_t(c.ebp)) goto loc_002F8300;  // 002F834C jle 0x002F8300
    c.ebx = Pop(c);  // 002F834E pop ebx
loc_002F834F:
    c.esi = Pop(c);  // 002F834F pop esi
    c.ebp = Pop(c);  // 002F8350 pop ebp
loc_002F8351:
    c.edi = Pop(c);  // 002F8351 pop edi
loc_002F8352:
    return Ret(c);  // 002F8352 ret
}

// Ent_HasAnyWeaponSlot: whether any of an entity's inventory slots (+0xa4 .. +0xbc count) is not empty
void Ent_HasAnyWeaponSlot(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8E00 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8E04 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8E06 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8E35;  // 002F8E10 jnl 0x002F8E35
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8E12 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8E19 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8E35;  // 002F8E1E jnz 0x002F8E35
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8E20 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8E35;  // 002F8E29 jz 0x002F8E35
    c.ecx = R32(c.eax + 0x240u);  // 002F8E2B mov ecx, [eax+0x240]
    if (c.ecx != 0) goto loc_002F8E38;  // 002F8E33 jnz 0x002F8E38
loc_002F8E35:
    c.eax = 0u;  // 002F8E35 xor eax, eax
    return Ret(c);  // 002F8E37 ret
loc_002F8E38:
    c.edx = R32(c.ecx + 0xBCu);  // 002F8E38 mov edx, [ecx+0xBC]
    c.eax = 0u;  // 002F8E3E xor eax, eax
    if (int32_t(c.edx) < 0) goto loc_002F8E5D;  // 002F8E42 jl 0x002F8E5D
    c.ecx = c.ecx + 0xA4u;  // 002F8E44 add ecx, 0xA4
    c.ebx = c.ebx;  // 002F8E4A lea ebx, [ebx]
loc_002F8E50:
    if (R32(c.ecx) == 0x9u) goto loc_002F8E60;  // 002F8E53 jz 0x002F8E60
    c.eax = c.eax + 1u;  // 002F8E55 inc eax
    c.ecx = c.ecx + 0x4u;  // 002F8E56 add ecx, 0x04
    if (int32_t(c.eax) <= int32_t(c.edx)) goto loc_002F8E50;  // 002F8E5B jle 0x002F8E50
loc_002F8E5D:
    c.eax = 0u;  // 002F8E5D xor eax, eax
    return Ret(c);  // 002F8E5F ret
loc_002F8E60:
    c.eax = 0x1u;  // 002F8E60 mov eax, 0x01
    return Ret(c);  // 002F8E65 ret
}

// Ent_PopActorState: an entity's actor state popped (0x2000e0) when it has an inventory with a state (+0xbc) and the setting 0x94cbb4 allows
void Ent_PopActorState(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8E70 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8E74 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8E76 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8EC4;  // 002F8E80 jnl 0x002F8EC4
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8E82 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8E89 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8EC4;  // 002F8E8E jnz 0x002F8EC4
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8E90 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8EC4;  // 002F8E99 jz 0x002F8EC4
    c.eax = R32(c.eax + 0x240u);  // 002F8E9B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F8EC4;  // 002F8EA3 jz 0x002F8EC4
    c.ecx = R32(0x94CBB4u);  // 002F8EA5 mov ecx, [0x0094CBB4]
    if (int32_t(c.ecx) > 0) goto loc_002F8EC4;  // 002F8EAD jnle 0x002F8EC4
    c.ecx = R32(c.eax + 0xBCu);  // 002F8EAF mov ecx, [eax+0xBC]
    if (R32(c.eax + c.ecx * 4 + 0xA4u) != 0x9u) goto loc_002F8EC4;  // 002F8EBD jnz 0x002F8EC4
    return Jump(c, 0x002000E0);  // 002F8EBF jmp 0x002000E0
loc_002F8EC4:
    return Ret(c);  // 002F8EC4 ret
}

// Ent_SetActorAlertMode: an entity's actor (+0x24c) set to mode 1 or 2 by the name given (0x83208c, 0x832084); errors for an entity with no actor or a bad name
void Ent_SetActorAlertMode(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA2C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA2C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA2C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA360;  // 002FA2D0 jnl 0x002FA360
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA2D6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA2DD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA360;  // 002FA2E2 jnz 0x002FA360
    Push(c, c.esi);  // 002FA2E4 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FA2E5 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_002FA35F;  // 002FA2EE jz 0x002FA35F
    c.eax = R32(c.esi + 0x24Cu);  // 002FA2F0 mov eax, [esi+0x24C]
    if (c.eax == 0) {  // 002FA2F8 jnz 0x002FA32D
        c.eax = R32(c.esi + 0x25Cu);  // 002FA2FA mov eax, [esi+0x25C]
        if (c.eax != 0) {  // 002FA302 jz 0x002FA319
            c.eax = c.eax + 0x6u;  // 002FA304 add eax, 0x06
            c.esi = Pop(c);  // 002FA307 pop esi
            W32(c.esp + 0x8u, c.eax);  // 002FA308 mov [esp+0x08], eax
            W32(c.esp + 0x4u, 0x832094u);  // 002FA30C mov dword ptr [esp+0x04], 0x832094
            return Jump(c, 0x002A93D0);  // 002FA314 jmp 0x002A93D0
        }
        c.eax = 0u;  // 002FA319 xor eax, eax
        c.esi = Pop(c);  // 002FA31B pop esi
        W32(c.esp + 0x8u, c.eax);  // 002FA31C mov [esp+0x08], eax
        W32(c.esp + 0x4u, 0x832094u);  // 002FA320 mov dword ptr [esp+0x04], 0x832094
        return Jump(c, 0x002A93D0);  // 002FA328 jmp 0x002A93D0
    }
    Push(c, c.edi);  // 002FA32D push edi
    c.edi = R32(c.esp + 0x10u);  // 002FA32E mov edi, [esp+0x10]
    c.eax = R32(c.edi);  // 002FA332 mov eax, [edi]
    if (c.eax != 0) {  // 002FA336 jz 0x002FA33D
        c.eax = c.eax + 0x6u;  // 002FA338 add eax, 0x06
        goto loc_002FA33F;  // 002FA33B jmp 0x002FA33F
    }
    c.eax = 0u;  // 002FA33D xor eax, eax
loc_002FA33F:
    Push(c, 0x83208Cu);  // 002FA33F push 0x83208C
    Push(c, c.eax);  // 002FA344 push eax
    CallAt(c, 0x001F1443, 0x002FA34A);  // 002FA345 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002FA34A add esp, 0x08
    if (c.eax != 0) goto loc_002FA361;  // 002FA34F jnz 0x002FA361
    c.eax = R32(c.esi + 0x24Cu);  // 002FA351 mov eax, [esi+0x24C]
    W32(c.eax + 0x64u, 0x1u);  // 002FA357 mov dword ptr [eax+0x64], 0x01
    c.edi = Pop(c);  // 002FA35E pop edi
loc_002FA35F:
    c.esi = Pop(c);  // 002FA35F pop esi
loc_002FA360:
    return Ret(c);  // 002FA360 ret
loc_002FA361:
    c.eax = R32(c.edi);  // 002FA361 mov eax, [edi]
    if (c.eax != 0) {  // 002FA365 jz 0x002FA36C
        c.eax = c.eax + 0x6u;  // 002FA367 add eax, 0x06
        goto loc_002FA36E;  // 002FA36A jmp 0x002FA36E
    }
    c.eax = 0u;  // 002FA36C xor eax, eax
loc_002FA36E:
    Push(c, 0x832084u);  // 002FA36E push 0x832084
    Push(c, c.eax);  // 002FA373 push eax
    CallAt(c, 0x001F1443, 0x002FA379);  // 002FA374 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002FA379 add esp, 0x08
    if (c.eax == 0) {  // 002FA37E jnz 0x002FA390
        c.ecx = R32(c.esi + 0x24Cu);  // 002FA380 mov ecx, [esi+0x24C]
        c.edi = Pop(c);  // 002FA386 pop edi
        W32(c.ecx + 0x64u, 0x2u);  // 002FA387 mov dword ptr [ecx+0x64], 0x02
        c.esi = Pop(c);  // 002FA38E pop esi
        return Ret(c);  // 002FA38F ret
    }
    c.edx = R32(c.edi);  // 002FA390 mov edx, [edi]
    c.edi = Pop(c);  // 002FA392 pop edi
    c.esi = Pop(c);  // 002FA393 pop esi
    W32(c.esp + 0x8u, c.edx);  // 002FA394 mov [esp+0x08], edx
    W32(c.esp + 0x4u, 0x832050u);  // 002FA398 mov dword ptr [esp+0x04], 0x832050
    return Jump(c, 0x002A93D0);  // 002FA3A0 jmp 0x002A93D0
}

// Ent_SetActorFlags: the two low bits of the actor's word +2 set by the mode argument (both, none, only bit 0, only bit 1); an error for an entity with no actor
void Ent_SetActorFlags(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA580 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA584 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA586 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA646;  // 002FA590 jnl 0x002FA646
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA596 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA59D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA646;  // 002FA5A2 jnz 0x002FA646
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA5A8 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA646;  // 002FA5B1 jz 0x002FA646
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA5B7 mov ecx, [eax+0x24C]
    if (c.ecx == 0) {  // 002FA5BF jnz 0x002FA5F2
        c.eax = R32(c.eax + 0x25Cu);  // 002FA5C1 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FA5C9 jz 0x002FA5DF
            c.eax = c.eax + 0x6u;  // 002FA5CB add eax, 0x06
            W32(c.esp + 0x8u, c.eax);  // 002FA5CE mov [esp+0x08], eax
            W32(c.esp + 0x4u, 0x832094u);  // 002FA5D2 mov dword ptr [esp+0x04], 0x832094
            return Jump(c, 0x002A93D0);  // 002FA5DA jmp 0x002A93D0
        }
        c.eax = 0u;  // 002FA5DF xor eax, eax
        W32(c.esp + 0x8u, c.eax);  // 002FA5E1 mov [esp+0x08], eax
        W32(c.esp + 0x4u, 0x832094u);  // 002FA5E5 mov dword ptr [esp+0x04], 0x832094
        return Jump(c, 0x002A93D0);  // 002FA5ED jmp 0x002A93D0
    }
    c.eax = R32(c.esp + 0x8u);  // 002FA5F2 mov eax, [esp+0x08]
    if (c.eax == R32(0x97A850u)) {  // 002FA5FC jnz 0x002FA603
        W8(c.ecx + 0x2u, uint8_t(uint32_t(R8(c.ecx + 0x2u)) | 0x3u));  // 002FA5FE or byte ptr [ecx+0x02], 0x03
        return Ret(c);  // 002FA602 ret
    }
    if (c.eax == R32(0x97A858u)) {  // 002FA609 jnz 0x002FA610
        W8(c.ecx + 0x2u, uint8_t(uint32_t(R8(c.ecx + 0x2u)) & 0xFCu));  // 002FA60B and byte ptr [ecx+0x02], 0xFC
        return Ret(c);  // 002FA60F ret
    }
    if (c.eax == R32(0x97A85Cu)) {  // 002FA616 jnz 0x002FA62B
        c.eax = 0u;  // 002FA618 xor eax, eax
        SetLow16(c.eax, uint32_t(R16(c.ecx + 0x2u)));  // 002FA61A mov ax, word ptr [ecx+0x02]
        c.eax = c.eax & 0xFFFDu;  // 002FA61E and eax, 0xFFFD
        c.eax = c.eax | 0x1u;  // 002FA623 or eax, 0x01
        W16(c.ecx + 0x2u, uint16_t((c.eax & 0xFFFF)));  // 002FA626 mov word ptr [ecx+0x02], ax
        return Ret(c);  // 002FA62A ret
    }
    if (c.eax != R32(0x97A854u)) goto loc_002FA646;  // 002FA631 jnz 0x002FA646
    c.edx = 0u;  // 002FA633 xor edx, edx
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x2u)));  // 002FA635 mov dx, word ptr [ecx+0x02]
    c.edx = c.edx & 0xFFFEu;  // 002FA639 and edx, 0xFFFE
    c.edx = c.edx | 0x2u;  // 002FA63F or edx, 0x02
    W16(c.ecx + 0x2u, uint16_t((c.edx & 0xFFFF)));  // 002FA642 mov word ptr [ecx+0x02], dx
loc_002FA646:
    return Ret(c);  // 002FA646 ret
}

// ScrWaitList_Clear: a wait list's queued waits marked done (bits 0x40 and 8 of +0x10), its nodes erased and freed (0x1b5c0) and the list emptied (ret 4)
void ScrWaitList_Clear(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 002FC2A0 sub esp, 0x08
    Push(c, c.ebx);  // 002FC2A3 push ebx
    Push(c, c.ebp);  // 002FC2A4 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 002FC2A5 mov ebp, [esp+0x14]
    Push(c, c.esi);  // 002FC2A9 push esi
    c.esi = R32(c.ebp + 0x4u);  // 002FC2AA mov esi, [ebp+0x04]
    ua = c.esi;
    Push(c, c.edi);  // 002FC2AF push edi
    if (ua != 0) {  // 002FC2B0 jz 0x002FC2B6
        c.ecx = R32(c.esi);  // 002FC2B2 mov ecx, [esi]
        goto loc_002FC2B8;  // 002FC2B4 jmp 0x002FC2B8
    }
    c.ecx = 0u;  // 002FC2B6 xor ecx, ecx
loc_002FC2B8:
    c.eax = c.ebp + 0x8u;  // 002FC2B8 lea eax, [ebp+0x08]
    if (c.esi == c.eax) goto loc_002FC2F1;  // 002FC2BD jz 0x002FC2F1
    if (c.ecx == 0) goto loc_002FC2F1;  // 002FC2C1 jz 0x002FC2F1
    c.ebx = 0x40u;  // 002FC2C3 mov ebx, 0x40
    c.edi = 0x8u;  // 002FC2C8 mov edi, 0x08
    c.ecx = c.ecx;  // 002FC2CD lea ecx, [ecx]
loc_002FC2D0:
    ua = c.ecx;
    c.eax = c.esi;  // 002FC2D2 mov eax, esi
    c.edx = c.ecx;  // 002FC2D4 mov edx, ecx
    if (ua != 0) {  // 002FC2D6 jz 0x002FC2DC
        c.esi = c.ecx;  // 002FC2D8 mov esi, ecx
        c.ecx = R32(c.ecx);  // 002FC2DA mov ecx, [ecx]
    }
    W32(c.esp + 0x14u, c.edx);  // 002FC2DC mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x10u);  // 002FC2E0 mov edx, [eax+0x10]
    c.edx = c.edx | c.ebx;  // 002FC2E3 or edx, ebx
    W32(c.eax + 0x10u, c.edx);  // 002FC2E5 mov [eax+0x10], edx
    c.edx = c.edx | c.edi;  // 002FC2E8 or edx, edi
    ua = c.ecx;
    W32(c.eax + 0x10u, c.edx);  // 002FC2EC mov [eax+0x10], edx
    if (ua != 0) goto loc_002FC2D0;  // 002FC2EF jnz 0x002FC2D0
loc_002FC2F1:
    c.eax = R32(c.ebp + 0x24u);  // 002FC2F1 mov eax, [ebp+0x24]
    c.esi = c.ebp + 0x24u;  // 002FC2F4 lea esi, [ebp+0x24]
    c.edx = 0u;  // 002FC2F7 xor edx, edx
    ua = c.eax;
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 002FC2FB mov byte ptr [esp+0x1C], 0x00
    c.edi = c.ebp + 0x28u;  // 002FC300 lea edi, [ebp+0x28]
    if (ua != 0) {  // 002FC303 jz 0x002FC309
        c.ecx = R32(c.eax);  // 002FC305 mov ecx, [eax]
        goto loc_002FC30B;  // 002FC307 jmp 0x002FC30B
    }
    c.ecx = 0u;  // 002FC309 xor ecx, ecx
loc_002FC30B:
    if (c.eax == c.edi) {  // 002FC30D jnz 0x002FC313
        c.ecx = 0u;  // 002FC30F xor ecx, ecx
        c.eax = 0u;  // 002FC311 xor eax, eax
    }
    c.ebx = R32(c.esp + 0x1Cu);  // 002FC313 mov ebx, [esp+0x1C]
    Push(c, c.ebx);  // 002FC317 push ebx
    Push(c, c.edx);  // 002FC318 push edx
    Push(c, c.edi);  // 002FC319 push edi
    Push(c, c.ecx);  // 002FC31A push ecx
    Push(c, c.eax);  // 002FC31B push eax
    CallAt(c, 0x0001B5C0, 0x002FC321);  // 002FC31C call 0x0001B5C0
    c.esp = c.esp + 0x14u;  // 002FC321 add esp, 0x14
    W32(c.esi, c.edi);  // 002FC324 mov [esi], edi
    c.edi = Pop(c);  // 002FC326 pop edi
    W32(c.ebp + 0x2Cu, c.esi);  // 002FC327 mov [ebp+0x2C], esi
    c.esi = Pop(c);  // 002FC32A pop esi
    W32(c.ebp + 0x20u, 0x0u);  // 002FC32B mov dword ptr [ebp+0x20], 0x00
    c.ebp = Pop(c);  // 002FC332 pop ebp
    c.ebx = Pop(c);  // 002FC333 pop ebx
    c.esp = c.esp + 0x8u;  // 002FC334 add esp, 0x08
    return Ret(c, 0x4);  // 002FC337 ret 0x04
}

// Ent_SetActorStateName: an entity's actor state name (+0xc8) set from the argument, or from the state table (0x2f6320) when none is given; the actor's state pushed (0x202770) first when it has a state
void Ent_SetActorStateName(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FD100 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FD104 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FD106 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FD1D5;  // 002FD110 jnl 0x002FD1D5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FD116 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FD11D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FD1D5;  // 002FD122 jnz 0x002FD1D5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FD128 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FD1D5;  // 002FD131 jz 0x002FD1D5
    Push(c, c.esi);  // 002FD137 push esi
    c.esi = R32(c.eax + 0x240u);  // 002FD138 mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_002FD1D4;  // 002FD140 jz 0x002FD1D4
    c.eax = R32(0x94CBB4u);  // 002FD146 mov eax, [0x0094CBB4]
    if (int32_t(c.eax) > 0) goto loc_002FD1D4;  // 002FD14D jnle 0x002FD1D4
    c.ecx = R32(c.esi + 0xBCu);  // 002FD153 mov ecx, [esi+0xBC]
    c.eax = 0u;  // 002FD159 xor eax, eax
    ua = c.ecx;
    Push(c, c.edi);  // 002FD15D push edi
    if (int32_t(ua) < 0) goto loc_002FD194;  // 002FD15E jl 0x002FD194
    c.edx = c.esi + 0xA4u;  // 002FD160 lea edx, [esi+0xA4]
loc_002FD166:
    if (R32(c.edx) != 0x9u) {  // 002FD169 jz 0x002FD175
        c.eax = c.eax + 1u;  // 002FD16B inc eax
        c.edx = c.edx + 0x4u;  // 002FD16C add edx, 0x04
        if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_002FD166;  // 002FD171 jle 0x002FD166
        goto loc_002FD194;  // 002FD173 jmp 0x002FD194
    }
    c.eax = R32(c.esi + 0xC8u);  // 002FD175 mov eax, [esi+0xC8]
    if (c.eax != 0) {  // 002FD17D jz 0x002FD184
        c.eax = c.eax + 0x6u;  // 002FD17F add eax, 0x06
        goto loc_002FD186;  // 002FD182 jmp 0x002FD186
    }
    c.eax = 0u;  // 002FD184 xor eax, eax
loc_002FD186:
    Push(c, c.eax);  // 002FD186 push eax
    Push(c, 0x831DD0u);  // 002FD187 push 0x831DD0
    CallAt(c, 0x002A93D0, 0x002FD191);  // 002FD18C call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FD191 add esp, 0x08
loc_002FD194:
    c.edi = 0x9u;  // 002FD194 mov edi, 0x09
    CallAt(c, 0x00202770, 0x002FD19E);  // 002FD199 call 0x00202770
    c.eax = R32(c.esp + 0x10u);  // 002FD19E mov eax, [esp+0x10]
    ua = c.eax;
    c.edi = Pop(c);  // 002FD1A4 pop edi
    if (ua != 0) {  // 002FD1A5 jz 0x002FD1B5
        Push(c, c.eax);  // 002FD1A7 push eax
        c.ecx = c.esi + 0xC8u;  // 002FD1A8 lea ecx, [esi+0xC8]
        CallAt(c, 0x0011D600, 0x002FD1B3);  // 002FD1AE call 0x0011D600
        c.esi = Pop(c);  // 002FD1B3 pop esi
        return Ret(c);  // 002FD1B4 ret
    }
    c.eax = R32(c.esi + 0x250u);  // 002FD1B5 mov eax, [esi+0x250]
    c.ecx = uint32_t(R16(c.eax + 0x4u));  // 002FD1BB movzx ecx, word ptr [eax+0x04]
    Push(c, c.ecx);  // 002FD1BF push ecx
    CallAt(c, 0x002F6320, 0x002FD1C5);  // 002FD1C0 call 0x002F6320
    c.esp = c.esp + 0x4u;  // 002FD1C5 add esp, 0x04
    Push(c, c.eax);  // 002FD1C8 push eax
    c.ecx = c.esi + 0xC8u;  // 002FD1C9 lea ecx, [esi+0xC8]
    CallAt(c, 0x0011DD20, 0x002FD1D4);  // 002FD1CF call 0x0011DD20
loc_002FD1D4:
    c.esi = Pop(c);  // 002FD1D4 pop esi
loc_002FD1D5:
    return Ret(c);  // 002FD1D5 ret
}

// Scr_GetTeamEntities: a script array (first argument) filled with the entity numbers (+0x224) of every actor of a team (0x2f5250 from the name; all teams when empty)
void Scr_GetTeamEntities(X86Context& c) {
    Push(c, c.ebx);  // 002FD9B0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 002FD9B1 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 002FD9B5 push esi
    Push(c, c.edi);  // 002FD9B6 push edi
    Push(c, 0x0u);  // 002FD9B7 push 0x00
    Push(c, 0x0u);  // 002FD9B9 push 0x00
    c.ecx = c.ebx;  // 002FD9BB mov ecx, ebx
    CallAt(c, 0x00015A90, 0x002FD9C2);  // 002FD9BD call 0x00015A90
    c.esi = R32(c.esp + 0x14u);  // 002FD9C2 mov esi, [esp+0x14]
    c.eax = R32(c.esi);  // 002FD9C6 mov eax, [esi]
    if (c.eax == 0) goto loc_002FD9F6;  // 002FD9CA jz 0x002FD9F6
    c.eax = c.eax + 0x6u;  // 002FD9CC add eax, 0x06
    if (c.eax == 0) goto loc_002FD9F6;  // 002FD9CF jz 0x002FD9F6
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002FD9F6;  // 002FD9D4 jz 0x002FD9F6
    Push(c, 0x83258Cu);  // 002FD9D6 push 0x83258C
    c.ecx = c.esp + 0x18u;  // 002FD9DB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x002FD9E4);  // 002FD9DF call 0x0011EB50
    CallAt(c, 0x002F5250, 0x002FD9E9);  // 002FD9E4 call 0x002F5250
    c.ecx = c.esp + 0x14u;  // 002FD9E9 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 002FD9ED mov esi, eax
    CallAt(c, 0x0011D640, 0x002FD9F4);  // 002FD9EF call 0x0011D640
    goto loc_002FD9FB;  // 002FD9F4 jmp 0x002FD9FB
loc_002FD9F6:
    c.esi = 0xEu;  // 002FD9F6 mov esi, 0x0E
loc_002FD9FB:
    CallAt(c, 0x001FC0C0, 0x002FDA00);  // 002FD9FB call 0x001FC0C0
    c.edi = c.eax;  // 002FDA00 mov edi, eax
    if (c.edi == 0) goto loc_002FDA59;  // 002FDA04 jz 0x002FDA59
    c.eax = R32(c.edi);  // 002FDA06 mov eax, [edi]
    if (c.eax == 0) goto loc_002FDA59;  // 002FDA0A jz 0x002FDA59
    c.eax = R32(c.eax + 0x224u);  // 002FDA0C mov eax, [eax+0x224]
    c.ecx = c.esp + 0x14u;  // 002FDA12 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002FDA16 push ecx
    c.ecx = c.ebx;  // 002FDA17 mov ecx, ebx
    W32(c.esp + 0x18u, c.eax);  // 002FDA19 mov [esp+0x18], eax
    CallAt(c, 0x00015B50, 0x002FDA22);  // 002FDA1D call 0x00015B50
    c.eax = c.edi;  // 002FDA22 mov eax, edi
    CallAt(c, 0x001FC060, 0x002FDA29);  // 002FDA24 call 0x001FC060
    c.edi = c.eax;  // 002FDA29 mov edi, eax
    if (c.edi == 0) goto loc_002FDA59;  // 002FDA2D jz 0x002FDA59
loc_002FDA30:
    c.eax = R32(c.edi);  // 002FDA30 mov eax, [edi]
    if (c.eax == 0) goto loc_002FDA59;  // 002FDA34 jz 0x002FDA59
    c.edx = R32(c.eax + 0x224u);  // 002FDA36 mov edx, [eax+0x224]
    c.eax = c.esp + 0x14u;  // 002FDA3C lea eax, [esp+0x14]
    Push(c, c.eax);  // 002FDA40 push eax
    c.ecx = c.ebx;  // 002FDA41 mov ecx, ebx
    W32(c.esp + 0x18u, c.edx);  // 002FDA43 mov [esp+0x18], edx
    CallAt(c, 0x00015B50, 0x002FDA4C);  // 002FDA47 call 0x00015B50
    c.eax = c.edi;  // 002FDA4C mov eax, edi
    CallAt(c, 0x001FC060, 0x002FDA53);  // 002FDA4E call 0x001FC060
    c.edi = c.eax;  // 002FDA53 mov edi, eax
    if (c.edi != 0) goto loc_002FDA30;  // 002FDA57 jnz 0x002FDA30
loc_002FDA59:
    c.edi = Pop(c);  // 002FDA59 pop edi
    c.esi = Pop(c);  // 002FDA5A pop esi
    c.ebx = Pop(c);  // 002FDA5B pop ebx
    return Ret(c);  // 002FDA5C ret
}

// G_SetObjectiveStrings: the 16 objective strings (0x964d20) written into the server's info string (0x2b8f50, 0x2aff40) and sent as config strings (0x2bfd80); the level's mode name reset (0x2fc920); an error for a bad index
void G_SetObjectiveStrings(X86Context& c) {
    c.esp = c.esp - 0x104u;  // 002FE250 sub esp, 0x104
    Push(c, c.ebx);  // 002FE256 push ebx
    c.ebx = R32(c.esp + 0x10Cu);  // 002FE257 mov ebx, [esp+0x10C]
    if (int32_t(c.ebx) < 0) goto loc_002FE38D;  // 002FE260 jl 0x002FE38D
    if (int32_t(c.ebx) >= int32_t(0x10u)) goto loc_002FE38D;  // 002FE269 jnl 0x002FE38D
    Push(c, c.ebp);  // 002FE26F push ebp
    Push(c, c.esi);  // 002FE270 push esi
    Push(c, c.edi);  // 002FE271 push edi
    c.esi = 0x10u;  // 002FE272 mov esi, 0x10
    c.ebp = 0x964D20u;  // 002FE277 mov ebp, 0x964D20
    c.esp = c.esp;  // 002FE27C lea esp, [esp]
loc_002FE280:
    if (int32_t(c.esi) >= 0) {  // 002FE282 jl 0x002FE28C
        if (int32_t(c.esi) < int32_t(0x400u)) goto loc_002FE29C;  // 002FE28A jl 0x002FE29C
    }
    Push(c, c.esi);  // 002FE28C push esi
    Push(c, 0x832D34u);  // 002FE28D push 0x832D34
    Push(c, 0x1u);  // 002FE292 push 0x01
    CallAt(c, 0x002938F0, 0x002FE299);  // 002FE294 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002FE299 add esp, 0x0C
loc_002FE29C:
    c.eax = R32(c.ebp);  // 002FE29C mov eax, [ebp]
    if (c.eax != 0) {  // 002FE2A1 jz 0x002FE2A8
        c.eax = c.eax + 0x6u;  // 002FE2A3 add eax, 0x06
        goto loc_002FE2AA;  // 002FE2A6 jmp 0x002FE2AA
    }
    c.eax = 0u;  // 002FE2A8 xor eax, eax
loc_002FE2AA:
    Push(c, 0xFFu);  // 002FE2AA push 0xFF
    Push(c, c.eax);  // 002FE2AF push eax
    c.eax = c.esp + 0x1Cu;  // 002FE2B0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 002FE2B4 push eax
    CallAt(c, 0x001EED80, 0x002FE2BA);  // 002FE2B5 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002FE2BA add esp, 0x0C
    c.edi = 0x831B30u;  // 002FE2BD mov edi, 0x831B30
    c.ecx = c.esp + 0x14u;  // 002FE2C2 lea ecx, [esp+0x14]
    W8(c.esp + 0x113u, uint8_t(0x0u));  // 002FE2C6 mov byte ptr [esp+0x113], 0x00
    CallAt(c, 0x002B8F50, 0x002FE2D3);  // 002FE2CE call 0x002B8F50
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 002FE2D6 jnz 0x002FE2DC
        c.eax = 0u;  // 002FE2D8 xor eax, eax
        goto loc_002FE2E5;  // 002FE2DA jmp 0x002FE2E5
    }
    Push(c, c.eax);  // 002FE2DC push eax
    CallAt(c, 0x001EEB81, 0x002FE2E2);  // 002FE2DD call 0x001EEB81
    c.esp = c.esp + 0x4u;  // 002FE2E2 add esp, 0x04
loc_002FE2E5:
    c.ecx = c.esi - 0x10u;  // 002FE2E5 lea ecx, [esi-0x10]
    if (c.ecx == c.ebx) {  // 002FE2EA jnz 0x002FE317
        if (c.eax == 0x4u) goto loc_002FE345;  // 002FE2EF jz 0x002FE345
        Push(c, 0x4u);  // 002FE2F1 push 0x04
        Push(c, 0x82DED4u);  // 002FE2F3 push 0x82DED4
        CallAt(c, 0x002A93D0, 0x002FE2FD);  // 002FE2F8 call 0x002A93D0
        c.edx = c.esp + 0x1Cu;  // 002FE2FD lea edx, [esp+0x1C]
        Push(c, c.edx);  // 002FE301 push edx
        c.ecx = 0x831B30u;  // 002FE302 mov ecx, 0x831B30
        CallAt(c, 0x002AFF40, 0x002FE30C);  // 002FE307 call 0x002AFF40
        c.eax = c.esp + 0x20u;  // 002FE30C lea eax, [esp+0x20]
        Push(c, c.eax);  // 002FE310 push eax
        c.ecx = c.ebx + 0x10u;  // 002FE311 lea ecx, [ebx+0x10]
        Push(c, c.ecx);  // 002FE314 push ecx
        goto loc_002FE33D;  // 002FE315 jmp 0x002FE33D
    }
    if (c.eax != 0x4u) goto loc_002FE345;  // 002FE31A jnz 0x002FE345
    Push(c, 0x1u);  // 002FE31C push 0x01
    Push(c, 0x82DED4u);  // 002FE31E push 0x82DED4
    CallAt(c, 0x002A93D0, 0x002FE328);  // 002FE323 call 0x002A93D0
    c.edx = c.esp + 0x1Cu;  // 002FE328 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002FE32C push edx
    c.ecx = 0x831B30u;  // 002FE32D mov ecx, 0x831B30
    CallAt(c, 0x002AFF40, 0x002FE337);  // 002FE332 call 0x002AFF40
    c.eax = c.esp + 0x20u;  // 002FE337 lea eax, [esp+0x20]
    Push(c, c.eax);  // 002FE33B push eax
    Push(c, c.esi);  // 002FE33C push esi
loc_002FE33D:
    CallAt(c, 0x002BFD80, 0x002FE342);  // 002FE33D call 0x002BFD80
    c.esp = c.esp + 0x14u;  // 002FE342 add esp, 0x14
loc_002FE345:
    c.ebp = c.ebp + 0x4u;  // 002FE345 add ebp, 0x04
    c.esi = c.esi + 1u;  // 002FE348 inc esi
    c.ecx = c.esi - 0x10u;  // 002FE349 lea ecx, [esi-0x10]
    if (int32_t(c.ecx) < int32_t(0x10u)) goto loc_002FE280;  // 002FE34F jl 0x002FE280
    Push(c, 0x0u);  // 002FE355 push 0x00
    c.ecx = c.esp + 0x14u;  // 002FE357 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x002FE360);  // 002FE35B call 0x0011D5D0
    Push(c, 0x984AE0u);  // 002FE360 push 0x984AE0
    c.ecx = c.esp + 0x14u;  // 002FE365 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D600, 0x002FE36E);  // 002FE369 call 0x0011D600
    Push(c, c.ebx);  // 002FE36E push ebx
    c.esi = c.esp + 0x14u;  // 002FE36F lea esi, [esp+0x14]
    CallAt(c, 0x002FC920, 0x002FE378);  // 002FE373 call 0x002FC920
    c.esp = c.esp + 0x4u;  // 002FE378 add esp, 0x04
    c.ecx = c.esi;  // 002FE37B mov ecx, esi
    CallAt(c, 0x0011D640, 0x002FE382);  // 002FE37D call 0x0011D640
    c.edi = Pop(c);  // 002FE382 pop edi
    c.esi = Pop(c);  // 002FE383 pop esi
    c.ebp = Pop(c);  // 002FE384 pop ebp
    c.ebx = Pop(c);  // 002FE385 pop ebx
    c.esp = c.esp + 0x104u;  // 002FE386 add esp, 0x104
    return Ret(c);  // 002FE38C ret
loc_002FE38D:
    Push(c, 0xFu);  // 002FE38D push 0x0F
    Push(c, c.ebx);  // 002FE38F push ebx
    Push(c, 0x831B38u);  // 002FE390 push 0x831B38
    CallAt(c, 0x002A93D0, 0x002FE39A);  // 002FE395 call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002FE39A add esp, 0x0C
    c.ebx = Pop(c);  // 002FE39D pop ebx
    c.esp = c.esp + 0x104u;  // 002FE39E add esp, 0x104
    return Ret(c);  // 002FE3A4 ret
}

// Scr_PlaySoundAlias: a sound alias looked up (0x2984f0, its second or third name) and played on the entity (0x2fe6f0)
void Scr_PlaySoundAlias(X86Context& c) {
    Push(c, c.ecx);  // 002FEAF0 push ecx
    c.eax = R32(c.esp + 0x10u);  // 002FEAF1 mov eax, [esp+0x10]
    Push(c, c.esi);  // 002FEAF5 push esi
    Push(c, c.eax);  // 002FEAF6 push eax
    c.eax = R32(0x95F5D8u);  // 002FEAF7 mov eax, [0x0095F5D8]
    c.esi = 0u;  // 002FEAFC xor esi, esi
    CallAt(c, 0x002984F0, 0x002FEB03);  // 002FEAFE call 0x002984F0
    if (c.eax == 0) goto loc_002FEB11;  // 002FEB05 jz 0x002FEB11
    c.esi = R32(c.eax + 0x8u);  // 002FEB07 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_002FEB11;  // 002FEB0C jnz 0x002FEB11
    c.esi = R32(c.eax + 0xCu);  // 002FEB0E mov esi, [eax+0x0C]
loc_002FEB11:
    Push(c, c.esi);  // 002FEB11 push esi
    c.ecx = c.esp + 0x8u;  // 002FEB12 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x002FEB1B);  // 002FEB16 call 0x0011EB50
    c.ecx = R32(c.esp + 0x18u);  // 002FEB1B mov ecx, [esp+0x18]
    c.eax = R32(c.esp + 0x10u);  // 002FEB1F mov eax, [esp+0x10]
    Push(c, c.ecx);  // 002FEB23 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 002FEB24 mov ecx, [esp+0x10]
    c.edx = c.esp + 0x8u;  // 002FEB28 lea edx, [esp+0x08]
    Push(c, c.edx);  // 002FEB2C push edx
    Push(c, c.eax);  // 002FEB2D push eax
    Push(c, c.ecx);  // 002FEB2E push ecx
    CallAt(c, 0x002FE6F0, 0x002FEB34);  // 002FEB2F call 0x002FE6F0
    c.esp = c.esp + 0x10u;  // 002FEB34 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 002FEB37 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FEB40);  // 002FEB3B call 0x0011D640
    c.esi = Pop(c);  // 002FEB40 pop esi
    c.ecx = Pop(c);  // 002FEB41 pop ecx
    return Ret(c);  // 002FEB42 ret
}

// Cvar_SetQuoted: a cvar set (0x29c2d0, 0x29c030) to the formatted argument with its quotes turned into apostrophes
void Cvar_SetQuoted(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 002FF8D0 mov eax, [esp+0x08]
    c.esp = c.esp - 0x800u;  // 002FF8D4 sub esp, 0x800
    Push(c, c.eax);  // 002FF8DA push eax
    c.ecx = c.esp + 0x4u;  // 002FF8DB lea ecx, [esp+0x04]
    Push(c, 0x8325B8u);  // 002FF8DF push 0x8325B8
    Push(c, c.ecx);  // 002FF8E4 push ecx
    CallAt(c, 0x001EE901, 0x002FF8EA);  // 002FF8E5 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 002FF8EA add esp, 0x0C
    c.ecx = 0u;  // 002FF8ED xor ecx, ecx
loc_002FF8F0:
    SetLow8(c.eax, uint32_t(R8(c.esp + c.ecx * 1)));  // 002FF8F0 mov al, byte ptr [esp+ecx*1]
    if ((c.eax & 0xFF) != 0) {  // 002FF8F5 jz 0x002FF913
        ua = (c.eax & 0xFF); ub = 0x22u;
        W8(c.esp + c.ecx * 1 + 0x400u, uint8_t((c.eax & 0xFF)));  // 002FF8F9 mov byte ptr [esp+ecx*1+0x400], al
        if (ua == ub) {  // 002FF900 jnz 0x002FF90A
            W8(c.esp + c.ecx * 1 + 0x400u, uint8_t(0x27u));  // 002FF902 mov byte ptr [esp+ecx*1+0x400], 0x27
        }
        c.ecx = c.ecx + 1u;  // 002FF90A inc ecx
        if (int32_t(c.ecx) < int32_t(0x400u)) goto loc_002FF8F0;  // 002FF911 jl 0x002FF8F0
    }
    Push(c, c.esi);  // 002FF913 push esi
    c.esi = R32(c.esp + 0x808u);  // 002FF914 mov esi, [esp+0x808]
    Push(c, 0x1000u);  // 002FF91B push 0x1000
    c.edx = c.esp + 0x8u;  // 002FF920 lea edx, [esp+0x08]
    Push(c, c.edx);  // 002FF924 push edx
    Push(c, c.esi);  // 002FF925 push esi
    CallAt(c, 0x0029C2D0, 0x002FF92B);  // 002FF926 call 0x0029C2D0
    Push(c, 0x1u);  // 002FF92B push 0x01
    c.eax = c.esp + 0x14u;  // 002FF92D lea eax, [esp+0x14]
    Push(c, c.eax);  // 002FF931 push eax
    Push(c, c.esi);  // 002FF932 push esi
    CallAt(c, 0x0029C030, 0x002FF938);  // 002FF933 call 0x0029C030
    c.esp = c.esp + 0x18u;  // 002FF938 add esp, 0x18
    c.esi = Pop(c);  // 002FF93B pop esi
    c.esp = c.esp + 0x800u;  // 002FF93C add esp, 0x800
    return Ret(c);  // 002FF942 ret
}

// Ent_SelectWeapon: an entity's weapon selected (0x2cde20) by name (0x292fe0, 0x2acb00) when it holds it; an error for an unknown name
void Ent_SelectWeapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FFC00 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FFC04 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FFC06 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002FFC10 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002FFC36;  // 002FFC11 jnl 0x002FFC36
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FFC13 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FFC1A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FFC36;  // 002FFC1F jnz 0x002FFC36
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002FFC21 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_002FFC36;  // 002FFC2A jz 0x002FFC36
    c.eax = R32(c.edi + 0x23Cu);  // 002FFC2C mov eax, [edi+0x23C]
    if (c.eax != 0) goto loc_002FFC3A;  // 002FFC34 jnz 0x002FFC3A
loc_002FFC36:
    SetLow8(c.eax, 0u);  // 002FFC36 xor al, al
    c.edi = Pop(c);  // 002FFC38 pop edi
    return Ret(c);  // 002FFC39 ret
loc_002FFC3A:
    Push(c, c.ebx);  // 002FFC3A push ebx
    c.ebx = R32(c.esp + 0x10u);  // 002FFC3B mov ebx, [esp+0x10]
    c.eax = R32(c.ebx);  // 002FFC3F mov eax, [ebx]
    ua = c.eax;
    Push(c, c.esi);  // 002FFC43 push esi
    if (ua == 0) goto loc_002FFC60;  // 002FFC44 jz 0x002FFC60
    c.edx = c.eax + 0x6u;  // 002FFC46 lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FFC60;  // 002FFC4B jz 0x002FFC60
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FFC60;  // 002FFC50 jz 0x002FFC60
    CallAt(c, 0x00292FE0, 0x002FFC57);  // 002FFC52 call 0x00292FE0
    c.esi = c.eax;  // 002FFC57 mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FFC5E);  // 002FFC59 call 0x002ACB00
    goto loc_002FFC62;  // 002FFC5E jmp 0x002FFC62
loc_002FFC60:
    SetLow8(c.eax, 0u);  // 002FFC60 xor al, al
loc_002FFC62:
    c.esi = (c.eax & 0xFF);  // 002FFC62 movzx esi, al
    if (c.esi == 0) {  // 002FFC67 jnz 0x002FFC79
        c.eax = R32(c.ebx);  // 002FFC69 mov eax, [ebx]
        Push(c, c.eax);  // 002FFC6B push eax
        Push(c, 0x831D94u);  // 002FFC6C push 0x831D94
        CallAt(c, 0x002A93D0, 0x002FFC76);  // 002FFC71 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FFC76 add esp, 0x08
    }
    c.ecx = c.esi;  // 002FFC79 mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 002FFC7B and ecx, 0x1F
    c.edx = 0x1u;  // 002FFC7E mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002FFC83 shl edx, cl
    c.ecx = R32(c.edi + 0x23Cu);  // 002FFC85 mov ecx, [edi+0x23C]
    c.eax = c.esi;  // 002FFC8B mov eax, esi
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 002FFC8D sar eax, 0x05
    if ((R32(c.ecx + c.eax * 4 + 0x3F0u) & c.edx) != 0) {  // 002FFC97 jz 0x002FFCA4
        CallAt(c, 0x002CDE20, 0x002FFC9E);  // 002FFC99 call 0x002CDE20
        c.esi = Pop(c);  // 002FFC9E pop esi
        c.ebx = Pop(c);  // 002FFC9F pop ebx
        SetLow8(c.eax, 0x1u);  // 002FFCA0 mov al, 0x01
        c.edi = Pop(c);  // 002FFCA2 pop edi
        return Ret(c);  // 002FFCA3 ret
    }
    c.esi = Pop(c);  // 002FFCA4 pop esi
    c.ebx = Pop(c);  // 002FFCA5 pop ebx
    SetLow8(c.eax, 0u);  // 002FFCA6 xor al, al
    c.edi = Pop(c);  // 002FFCA8 pop edi
    return Ret(c);  // 002FFCA9 ret
}

// Ent_PlayVehicleSound: a vehicle entity's sound (made from 0x987a90 when it has none, 0x2c4a00) played (0x2c3e60) with the volume argument clamped at 0x83eb4c
void Ent_PlayVehicleSound(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00301AF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00301AF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301AF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00301B9B;  // 00301B00 jnl 0x00301B9B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301B06 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00301B0D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00301B9B;  // 00301B12 jnz 0x00301B9B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00301B18 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00301B9B;  // 00301B21 jz 0x00301B9B
    c.ecx = uint32_t(R8(c.eax));  // 00301B23 movzx ecx, byte ptr [eax]
    ua = c.ecx; ub = 0xBu;
    c.ecx = c.ecx - 0xBu;  // 00301B26 sub ecx, 0x0B
    if (ua == ub) {  // 00301B29 jnz 0x00301B59
        Push(c, c.esi);  // 00301B2B push esi
        c.esi = R32(c.eax + 0x240u);  // 00301B2C mov esi, [eax+0x240]
        c.eax = R32(c.esi);  // 00301B32 mov eax, [esi]
        c.ecx = R32(c.eax + 0x254u);  // 00301B34 mov ecx, [eax+0x254]
        if (c.ecx == 0) {  // 00301B3C jnz 0x00301B56
            c.ecx = R32(0x987A90u);  // 00301B3E mov ecx, [0x00987A90]
            Push(c, c.ecx);  // 00301B44 push ecx
            Push(c, c.eax);  // 00301B45 push eax
            CallAt(c, 0x002C4A00, 0x00301B4B);  // 00301B46 call 0x002C4A00
            c.edx = R32(c.esi);  // 00301B4B mov edx, [esi]
            c.esp = c.esp + 0x8u;  // 00301B4D add esp, 0x08
            W32(c.edx + 0x254u, c.eax);  // 00301B50 mov [edx+0x254], eax
        }
        c.eax = R32(c.esi);  // 00301B56 mov eax, [esi]
        c.esi = Pop(c);  // 00301B58 pop esi
    }
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00301B59 movss xmm0, dword ptr [esp+0x0C]
    LoadSS(c, 1, R32(0x83EB4Cu));  // 00301B5F movss xmm1, dword ptr [0x0083EB4C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.eax = R32(c.eax + 0x254u);  // 00301B6A mov eax, [eax+0x254]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00301B70 movss [esp+0x04], xmm0
    if (fa > fb) {  // 00301B76 jbe 0x00301B81
        c.xmm[0] = X86Xmm{};  // 00301B78 xorps xmm0, xmm0
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00301B7B movss [esp+0x04], xmm0
    }
    c.edx = uint32_t(R16(c.esp + 0x8u));  // 00301B81 movzx edx, word ptr [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 00301B86 mov ecx, [esp+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 00301B8A mov [esp+0x0C], ecx
    W32(c.esp + 0x8u, c.edx);  // 00301B8E mov [esp+0x08], edx
    W32(c.esp + 0x4u, c.eax);  // 00301B92 mov [esp+0x04], eax
    return Jump(c, 0x002C3E60);  // 00301B96 jmp 0x002C3E60
loc_00301B9B:
    return Ret(c);  // 00301B9B ret
}

// Ent_SetHeadModel: an entity's head model (+0x23c +0x98) set from the model name (0x241f40, the model list of its client or the level)
void Ent_SetHeadModel(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00301EE0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00301EE4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301EE6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00301F5E;  // 00301EF0 jnl 0x00301F5E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301EF2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00301EF9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00301F5E;  // 00301EFE jnz 0x00301F5E
    Push(c, c.esi);  // 00301F00 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00301F01 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00301F5D;  // 00301F0A jz 0x00301F5D
    c.eax = R32(c.esi + 0x23Cu);  // 00301F0C mov eax, [esi+0x23C]
    if (c.eax == 0) goto loc_00301F5D;  // 00301F14 jz 0x00301F5D
    c.eax = R32(c.esp + 0xCu);  // 00301F16 mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 00301F1A mov eax, [eax]
    if (c.eax != 0) {  // 00301F1E jz 0x00301F25
        c.eax = c.eax + 0x6u;  // 00301F20 add eax, 0x06
        goto loc_00301F27;  // 00301F23 jmp 0x00301F27
    }
    c.eax = 0u;  // 00301F25 xor eax, eax
loc_00301F27:
    c.ecx = R32(c.esi + 0x220u);  // 00301F27 mov ecx, [esi+0x220]
    if (c.ecx == 0xFFFFFFFFu) {  // 00301F30 jnz 0x00301F3B
        c.ecx = R32(0x95F638u);  // 00301F32 mov ecx, [0x0095F638]
        c.ecx = R32(c.ecx + 0x34u);  // 00301F38 mov ecx, [ecx+0x34]
    }
    Push(c, c.ecx);  // 00301F3B push ecx
    c.ecx = R32(0x95F6ACu);  // 00301F3C mov ecx, [0x0095F6AC]
    c.edx = c.esp + 0xCu;  // 00301F42 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00301F46 push edx
    Push(c, c.ecx);  // 00301F47 push ecx
    CallAt(c, 0x00241F40, 0x00301F4D);  // 00301F48 call 0x00241F40
    c.edx = R32(c.esi + 0x23Cu);  // 00301F4D mov edx, [esi+0x23C]
    c.eax = R32(c.esp + 0x8u);  // 00301F53 mov eax, [esp+0x08]
    W32(c.edx + 0x98u, c.eax);  // 00301F57 mov [edx+0x98], eax
loc_00301F5D:
    c.esi = Pop(c);  // 00301F5D pop esi
loc_00301F5E:
    return Ret(c);  // 00301F5E ret
}

// Ent_RotateTo: a mover entity's rotation set up (0x3027a0) toward its angles plus the argument's, each wrapped (0x2974a0); an error when it is not a mover
void Ent_RotateTo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00302D60 push ebp
    c.ebp = c.esp;  // 00302D61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00302D63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 00302D66 sub esp, 0x18
    c.ecx = R32(c.ebp + 0x8u);  // 00302D69 mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 00302D6C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00302D6E and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00302D78 push esi
    Push(c, c.edi);  // 00302D79 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00302E52;  // 00302D7A jnl 0x00302E52
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302D80 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00302D87 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00302E52;  // 00302D8C jnz 0x00302E52
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00302D92 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00302E52;  // 00302D9B jz 0x00302E52
    c.eax = R32(c.esi + 0x260u);  // 00302DA1 mov eax, [esi+0x260]
    if (c.eax == R32(0x97A784u)) goto loc_00302DD2;  // 00302DAD jz 0x00302DD2
    if (c.eax == R32(0x97A788u)) goto loc_00302DD2;  // 00302DB5 jz 0x00302DD2
    if (c.eax == R32(0x97A78Cu)) goto loc_00302DD2;  // 00302DBD jz 0x00302DD2
    Push(c, 0x831E60u);  // 00302DBF push 0x831E60
    CallAt(c, 0x002A93D0, 0x00302DC9);  // 00302DC4 call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 00302DC9 add esp, 0x04
    c.edi = Pop(c);  // 00302DCC pop edi
    c.esi = Pop(c);  // 00302DCD pop esi
    c.esp = c.ebp;  // 00302DCE mov esp, ebp
    c.ebp = Pop(c);  // 00302DD0 pop ebp
    return Ret(c);  // 00302DD1 ret
loc_00302DD2:
    if ((uint32_t(R8(c.esi + 0x2A4u)) & 0x10u) != 0) goto loc_00302E52;  // 00302DD9 jnz 0x00302E52
    c.eax = R32(c.esi + 0x150u);  // 00302DDB mov eax, [esi+0x150]
    c.edi = R32(c.ebp + 0xCu);  // 00302DE1 mov edi, [ebp+0x0C]
    c.ecx = R32(c.edi);  // 00302DE4 mov ecx, [edi]
    Push(c, c.eax);  // 00302DE6 push eax
    Push(c, c.ecx);  // 00302DE7 push ecx
    CallAt(c, 0x002974A0, 0x00302DED);  // 00302DE8 call 0x002974A0
    c.edx = R32(c.esi + 0x154u);  // 00302DED mov edx, [esi+0x154]
    c.eax = R32(c.edi + 0x4u);  // 00302DF3 mov eax, [edi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x150u);  // 00302DF6 addss xmm0, [esi+0x150]
    Push(c, c.edx);  // 00302DFE push edx
    Push(c, c.eax);  // 00302DFF push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00302E00 movss [esp+0x20], xmm0
    CallAt(c, 0x002974A0, 0x00302E0B);  // 00302E06 call 0x002974A0
    c.ecx = R32(c.esi + 0x158u);  // 00302E0B mov ecx, [esi+0x158]
    c.edx = R32(c.edi + 0x8u);  // 00302E11 mov edx, [edi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x154u);  // 00302E14 addss xmm0, [esi+0x154]
    Push(c, c.ecx);  // 00302E1C push ecx
    Push(c, c.edx);  // 00302E1D push edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00302E1E movss [esp+0x2C], xmm0
    CallAt(c, 0x002974A0, 0x00302E29);  // 00302E24 call 0x002974A0
    c.eax = R32(c.ebp + 0x18u);  // 00302E29 mov eax, [ebp+0x18]
    c.ecx = R32(c.ebp + 0x14u);  // 00302E2C mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x10u);  // 00302E2F mov edx, [ebp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x158u);  // 00302E32 addss xmm0, [esi+0x158]
    Push(c, c.eax);  // 00302E3A push eax
    Push(c, c.ecx);  // 00302E3B push ecx
    Push(c, c.edx);  // 00302E3C push edx
    c.eax = c.esp + 0x34u;  // 00302E3D lea eax, [esp+0x34]
    Push(c, c.eax);  // 00302E41 push eax
    c.eax = c.esi;  // 00302E42 mov eax, esi
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00302E44 movss [esp+0x40], xmm0
    CallAt(c, 0x003027A0, 0x00302E4F);  // 00302E4A call 0x003027A0
    c.esp = c.esp + 0x28u;  // 00302E4F add esp, 0x28
loc_00302E52:
    c.edi = Pop(c);  // 00302E52 pop edi
    c.esi = Pop(c);  // 00302E53 pop esi
    c.esp = c.ebp;  // 00302E54 mov esp, ebp
    c.ebp = Pop(c);  // 00302E56 pop ebp
    return Ret(c);  // 00302E57 ret
}

// Ent_FadeOver: a mover entity's fade started (0x302800); an error when it is not a mover
void Ent_FadeOver(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00302E60 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00302E64 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00302E66 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00302ED2;  // 00302E70 jnl 0x00302ED2
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302E72 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00302E79 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00302ED2;  // 00302E7E jnz 0x00302ED2
    Push(c, c.esi);  // 00302E80 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00302E81 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00302ED1;  // 00302E8A jz 0x00302ED1
    c.eax = R32(c.esi + 0x260u);  // 00302E8C mov eax, [esi+0x260]
    if (c.eax == R32(0x97A784u)) goto loc_00302EB9;  // 00302E98 jz 0x00302EB9
    if (c.eax == R32(0x97A788u)) goto loc_00302EB9;  // 00302EA0 jz 0x00302EB9
    if (c.eax == R32(0x97A78Cu)) goto loc_00302EB9;  // 00302EA8 jz 0x00302EB9
    Push(c, 0x831E60u);  // 00302EAA push 0x831E60
    CallAt(c, 0x002A93D0, 0x00302EB4);  // 00302EAF call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 00302EB4 add esp, 0x04
    c.esi = Pop(c);  // 00302EB7 pop esi
    return Ret(c);  // 00302EB8 ret
loc_00302EB9:
    if ((uint32_t(R8(c.esi + 0x2A4u)) & 0x10u) != 0) goto loc_00302ED1;  // 00302EC0 jnz 0x00302ED1
    c.eax = R32(c.esp + 0xCu);  // 00302EC2 mov eax, [esp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00302EC6 movss xmm0, dword ptr [esp+0x10]
    CallAt(c, 0x00302800, 0x00302ED1);  // 00302ECC call 0x00302800
loc_00302ED1:
    c.esi = Pop(c);  // 00302ED1 pop esi
loc_00302ED2:
    return Ret(c);  // 00302ED2 ret
}

// Ent_RotateAxis: a mover entity's rotation about one axis (the first argument's index) by the angle given set up (0x3027a0); an error when it is not a mover
void Ent_RotateAxis(X86Context& c) {
    Push(c, c.ebp);  // 00302FB0 push ebp
    c.ebp = c.esp;  // 00302FB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00302FB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00302FB6 sub esp, 0x10
    c.eax = c.ecx;  // 00302FB9 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00302FBB and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303079;  // 00302FC5 jnl 0x00303079
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302FCB mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00302FD2 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00303079;  // 00302FD7 jnz 0x00303079
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00302FDD mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00303079;  // 00302FE6 jz 0x00303079
    c.ecx = R32(c.eax + 0x260u);  // 00302FEC mov ecx, [eax+0x260]
    if (c.ecx == R32(0x97A784u)) goto loc_0030301B;  // 00302FF8 jz 0x0030301B
    if (c.ecx == R32(0x97A788u)) goto loc_0030301B;  // 00303000 jz 0x0030301B
    if (c.ecx == R32(0x97A78Cu)) goto loc_0030301B;  // 00303008 jz 0x0030301B
    Push(c, 0x831E60u);  // 0030300A push 0x831E60
    CallAt(c, 0x002A93D0, 0x00303014);  // 0030300F call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 00303014 add esp, 0x04
    c.esp = c.ebp;  // 00303017 mov esp, ebp
    c.ebp = Pop(c);  // 00303019 pop ebp
    return Ret(c);  // 0030301A ret
loc_0030301B:
    if ((uint32_t(R8(c.eax + 0x2A4u)) & 0x10u) != 0) goto loc_00303079;  // 00303022 jnz 0x00303079
    LoadSS(c, 0, R32(c.eax + 0x150u));  // 00303024 movss xmm0, dword ptr [eax+0x150]
    c.ecx = R32(c.ebp + 0x8u);  // 0030302C mov ecx, [ebp+0x08]
    c.edx = R32(c.ebp + 0x14u);  // 0030302F mov edx, [ebp+0x14]
    W32(c.esp, c.xmm[0].u[0]);  // 00303032 movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x154u));  // 00303037 movss xmm0, dword ptr [eax+0x154]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0030303F movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x158u));  // 00303045 movss xmm0, dword ptr [eax+0x158]
    c.ecx = c.esp + c.ecx * 4;  // 0030304D lea ecx, [esp+ecx*4]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00303050 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 00303056 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebp + 0xCu);  // 0030305A addss xmm0, [ebp+0x0C]
    W32(c.ecx, c.xmm[0].u[0]);  // 0030305F movss [ecx], xmm0
    c.ecx = R32(c.ebp + 0x18u);  // 00303063 mov ecx, [ebp+0x18]
    Push(c, c.ecx);  // 00303066 push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 00303067 mov ecx, [ebp+0x10]
    Push(c, c.edx);  // 0030306A push edx
    Push(c, c.ecx);  // 0030306B push ecx
    c.edx = c.esp + 0xCu;  // 0030306C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00303070 push edx
    CallAt(c, 0x003027A0, 0x00303076);  // 00303071 call 0x003027A0
    c.esp = c.esp + 0x10u;  // 00303076 add esp, 0x10
loc_00303079:
    c.esp = c.ebp;  // 00303079 mov esp, ebp
    c.ebp = Pop(c);  // 0030307B pop ebp
    return Ret(c);  // 0030307C ret
}

// Ent_LinkTo: an entity linked to another (0x2df740, 0x2e3f10), with the class name used in the error message
void Ent_LinkTo(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00303330 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00303334 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303336 and eax, 0xFFF
    c.esp = c.esp - 0x100u;  // 0030333B sub esp, 0x100
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003033F4;  // 00303346 jnl 0x003033F4
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0030334C mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00303353 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003033F4;  // 00303358 jnz 0x003033F4
    Push(c, c.esi);  // 0030335E push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0030335F mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_003033F3;  // 00303368 jz 0x003033F3
    c.ecx = R32(c.esp + 0x10Cu);  // 0030336E mov ecx, [esp+0x10C]
    c.eax = c.ecx;  // 00303375 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303377 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003033F3;  // 00303381 jnl 0x003033F3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00303383 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030338A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003033F3;  // 0030338F jnz 0x003033F3
    Push(c, c.edi);  // 00303391 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 00303392 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_003033F2;  // 0030339B jz 0x003033F2
    c.eax = R32(c.esi + 0x2A4u);  // 0030339D mov eax, [esi+0x2A4]
    if (int8_t(((c.eax >> 8) & 0xFF)) < 0) goto loc_003033D1;  // 003033A5 js 0x003033D1
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 003033A7 mov al, byte ptr [esi]
    if ((c.eax & 0xFF) < 0x11u) {  // 003033AB jnb 0x003033B9
        c.eax = (c.eax & 0xFF);  // 003033AD movzx eax, al
        c.eax = R32(c.eax * 4 + 0x8D5090u);  // 003033B0 mov eax, [eax*4+0x8D5090]
        goto loc_003033BE;  // 003033B7 jmp 0x003033BE
    }
    c.eax = 0x832838u;  // 003033B9 mov eax, 0x832838
loc_003033BE:
    Push(c, c.eax);  // 003033BE push eax
    c.ecx = c.esp + 0xCu;  // 003033BF lea ecx, [esp+0x0C]
    Push(c, 0x832284u);  // 003033C3 push 0x832284
    Push(c, c.ecx);  // 003033C8 push ecx
    CallAt(c, 0x001EE901, 0x003033CE);  // 003033C9 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 003033CE add esp, 0x0C
loc_003033D1:
    Push(c, 0x0u);  // 003033D1 push 0x00
    Push(c, 0x82DFEBu);  // 003033D3 push 0x82DFEB
    Push(c, c.esi);  // 003033D8 push esi
    c.eax = c.edi;  // 003033D9 mov eax, edi
    CallAt(c, 0x002DF740, 0x003033E0);  // 003033DB call 0x002DF740
    c.esp = c.esp + 0xCu;  // 003033E0 add esp, 0x0C
    if (c.eax == 0) goto loc_003033F2;  // 003033E5 jz 0x003033F2
    Push(c, 0x0u);  // 003033E7 push 0x00
    Push(c, c.esi);  // 003033E9 push esi
    CallAt(c, 0x002E3F10, 0x003033EF);  // 003033EA call 0x002E3F10
    c.esp = c.esp + 0x8u;  // 003033EF add esp, 0x08
loc_003033F2:
    c.edi = Pop(c);  // 003033F2 pop edi
loc_003033F3:
    c.esi = Pop(c);  // 003033F3 pop esi
loc_003033F4:
    c.esp = c.esp + 0x100u;  // 003033F4 add esp, 0x100
    return Ret(c);  // 003033FA ret
}

// Ent_LinkToTag: an entity linked to another's tag (0x2e44b0, 0x2b8420), with the class name used in the error message
void Ent_LinkToTag(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 003034E0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003034E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003034E6 and eax, 0xFFF
    c.esp = c.esp - 0x100u;  // 003034EB sub esp, 0x100
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003035F4;  // 003034F6 jnl 0x003035F4
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003034FC mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00303503 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003035F4;  // 00303508 jnz 0x003035F4
    Push(c, c.esi);  // 0030350E push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0030350F mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_003035F3;  // 00303518 jz 0x003035F3
    c.ecx = R32(c.esp + 0x10Cu);  // 0030351E mov ecx, [esp+0x10C]
    c.eax = c.ecx;  // 00303525 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303527 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003035F3;  // 00303531 jnl 0x003035F3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00303537 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030353E shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003035F3;  // 00303543 jnz 0x003035F3
    Push(c, c.ebx);  // 00303549 push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 0030354A mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_003035F2;  // 00303553 jz 0x003035F2
    c.eax = R32(c.esi + 0x2A4u);  // 00303559 mov eax, [esi+0x2A4]
    if (int8_t(((c.eax >> 8) & 0xFF)) < 0) goto loc_0030358D;  // 00303561 js 0x0030358D
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 00303563 mov al, byte ptr [esi]
    if ((c.eax & 0xFF) < 0x11u) {  // 00303567 jnb 0x00303575
        c.eax = (c.eax & 0xFF);  // 00303569 movzx eax, al
        c.eax = R32(c.eax * 4 + 0x8D5090u);  // 0030356C mov eax, [eax*4+0x8D5090]
        goto loc_0030357A;  // 00303573 jmp 0x0030357A
    }
    c.eax = 0x832838u;  // 00303575 mov eax, 0x832838
loc_0030357A:
    Push(c, c.eax);  // 0030357A push eax
    c.ecx = c.esp + 0xCu;  // 0030357B lea ecx, [esp+0x0C]
    Push(c, 0x832284u);  // 0030357F push 0x832284
    Push(c, c.ecx);  // 00303584 push ecx
    CallAt(c, 0x001EE901, 0x0030358A);  // 00303585 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0030358A add esp, 0x0C
loc_0030358D:
    Push(c, c.edi);  // 0030358D push edi
    c.edi = R32(c.esp + 0x118u);  // 0030358E mov edi, [esp+0x118]
    c.eax = R32(c.edi);  // 00303595 mov eax, [edi]
    if (c.eax != 0) {  // 00303599 jz 0x003035A0
        c.ecx = c.eax + 0x6u;  // 0030359B lea ecx, [eax+0x06]
        goto loc_003035A2;  // 0030359E jmp 0x003035A2
    }
    c.ecx = 0u;  // 003035A0 xor ecx, ecx
loc_003035A2:
    c.edx = R32(c.esp + 0x120u);  // 003035A2 mov edx, [esp+0x120]
    c.eax = R32(c.esp + 0x11Cu);  // 003035A9 mov eax, [esp+0x11C]
    Push(c, c.edx);  // 003035B0 push edx
    Push(c, c.eax);  // 003035B1 push eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x12Cu)));  // 003035B2 mov al, byte ptr [esp+0x12C]
    Push(c, c.ebx);  // 003035B9 push ebx
    c.edx = c.esi;  // 003035BA mov edx, esi
    CallAt(c, 0x002E44B0, 0x003035C1);  // 003035BC call 0x002E44B0
    c.esp = c.esp + 0xCu;  // 003035C1 add esp, 0x0C
    if (c.eax != 0) goto loc_003035F1;  // 003035C6 jnz 0x003035F1
    c.eax = R32(c.ebx + 0x22Cu);  // 003035C8 mov eax, [ebx+0x22C]
    if (c.eax == 0) goto loc_003035F1;  // 003035D0 jz 0x003035F1
    c.edi = R32(c.edi);  // 003035D2 mov edi, [edi]
    if (c.edi != 0) {  // 003035D6 jz 0x003035DD
        c.edx = c.edi + 0x6u;  // 003035D8 lea edx, [edi+0x06]
        goto loc_003035DF;  // 003035DB jmp 0x003035DF
    }
    c.edx = 0u;  // 003035DD xor edx, edx
loc_003035DF:
    CallAt(c, 0x00292FE0, 0x003035E4);  // 003035DF call 0x00292FE0
    if (c.edi == 0) goto loc_003035F1;  // 003035E6 jz 0x003035F1
    c.esi = c.eax;  // 003035E8 mov esi, eax
    c.eax = c.ebx;  // 003035EA mov eax, ebx
    CallAt(c, 0x002B8420, 0x003035F1);  // 003035EC call 0x002B8420
loc_003035F1:
    c.edi = Pop(c);  // 003035F1 pop edi
loc_003035F2:
    c.ebx = Pop(c);  // 003035F2 pop ebx
loc_003035F3:
    c.esi = Pop(c);  // 003035F3 pop esi
loc_003035F4:
    c.esp = c.esp + 0x100u;  // 003035F4 add esp, 0x100
    return Ret(c);  // 003035FA ret
}

// Ent_SetModel: an entity's model set (0x2d7c60) from a name and model list (the argument's, the entity's client's or the level's), its link and bounds updated (0x2e8be0, 0x2d7fe0)
void Ent_SetModel(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00304570 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00304574 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00304576 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003045E0;  // 00304580 jnl 0x003045E0
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00304582 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00304589 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003045E0;  // 0030458E jnz 0x003045E0
    Push(c, c.edi);  // 00304590 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 00304591 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_003045DF;  // 0030459A jz 0x003045DF
    c.eax = R32(c.esp + 0xCu);  // 0030459C mov eax, [esp+0x0C]
    c.ecx = R32(c.eax);  // 003045A0 mov ecx, [eax]
    if (c.ecx == 0) goto loc_003045DF;  // 003045A4 jz 0x003045DF
    c.eax = R32(c.esp + 0x10u);  // 003045A6 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 003045AC jz 0x003045B3
        c.eax = R32(c.eax + 0x28u);  // 003045AE mov eax, [eax+0x28]
        goto loc_003045C7;  // 003045B1 jmp 0x003045C7
    }
    c.eax = R32(c.edi + 0x220u);  // 003045B3 mov eax, [edi+0x220]
    if (c.eax != 0xFFFFFFFFu) goto loc_003045C7;  // 003045BC jnz 0x003045C7
    c.edx = R32(0x95F638u);  // 003045BE mov edx, [0x0095F638]
    c.eax = R32(c.edx + 0x34u);  // 003045C4 mov eax, [edx+0x34]
loc_003045C7:
    c.ecx = c.ecx + 0x6u;  // 003045C7 add ecx, 0x06
    c.edx = c.edi;  // 003045CA mov edx, edi
    CallAt(c, 0x002D7C60, 0x003045D1);  // 003045CC call 0x002D7C60
    Push(c, c.edi);  // 003045D1 push edi
    CallAt(c, 0x002E8BE0, 0x003045D7);  // 003045D2 call 0x002E8BE0
    c.esp = c.esp + 0x4u;  // 003045D7 add esp, 0x04
    CallAt(c, 0x002D7FE0, 0x003045DF);  // 003045DA call 0x002D7FE0
loc_003045DF:
    c.edi = Pop(c);  // 003045DF pop edi
loc_003045E0:
    return Ret(c);  // 003045E0 ret
}

// Ent_UseAnimTree: an entity's anim tree set (0x25df60) from a named tree (0x2f5790); an error when the entity already has one
void Ent_UseAnimTree(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00304F50 mov eax, [esp+0x08]
    c.edx = R32(c.eax);  // 00304F54 mov edx, [eax]
    if (c.edx == 0) goto loc_00304FE3;  // 00304F58 jz 0x00304FE3
    c.eax = uint32_t(R16(c.edx + 0x2u));  // 00304F5E movzx eax, word ptr [edx+0x02]
    if (c.eax == 0) goto loc_00304FE3;  // 00304F64 jz 0x00304FE3
    c.ecx = R32(c.esp + 0x4u);  // 00304F66 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00304F6A mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00304F6C and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00304FE3;  // 00304F76 jnl 0x00304FE3
    Push(c, c.esi);  // 00304F78 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00304F79 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00304F80 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_00304FE2;  // 00304F85 jnz 0x00304FE2
    Push(c, c.edi);  // 00304F87 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 00304F88 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_00304FE1;  // 00304F91 jz 0x00304FE1
    c.edx = c.edx + 0x6u;  // 00304F93 add edx, 0x06
    Push(c, c.edx);  // 00304F96 push edx
    CallAt(c, 0x002F5790, 0x00304F9C);  // 00304F97 call 0x002F5790
    c.esi = c.eax;  // 00304F9C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00304F9E add esp, 0x04
    if (c.esi == 0) goto loc_00304FE1;  // 00304FA3 jz 0x00304FE1
    c.eax = R32(c.esi + 0x4u);  // 00304FA5 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_00304FE1;  // 00304FAA jz 0x00304FE1
    c.eax = c.edi;  // 00304FAC mov eax, edi
    CallAt(c, 0x002C9780, 0x00304FB3);  // 00304FAE call 0x002C9780
    if (c.eax == R32(c.edi + 0x254u)) goto loc_00304FDA;  // 00304FB9 jz 0x00304FDA
    c.eax = R32(c.edi + 0x25Cu);  // 00304FBB mov eax, [edi+0x25C]
    if (c.eax != 0) {  // 00304FC3 jz 0x00304FCA
        c.eax = c.eax + 0x6u;  // 00304FC5 add eax, 0x06
        goto loc_00304FCC;  // 00304FC8 jmp 0x00304FCC
    }
    c.eax = 0u;  // 00304FCA xor eax, eax
loc_00304FCC:
    Push(c, c.eax);  // 00304FCC push eax
    Push(c, 0x831F78u);  // 00304FCD push 0x831F78
    CallAt(c, 0x002A93D0, 0x00304FD7);  // 00304FD2 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 00304FD7 add esp, 0x08
loc_00304FDA:
    c.eax = c.esi;  // 00304FDA mov eax, esi
    CallAt(c, 0x0025DF60, 0x00304FE1);  // 00304FDC call 0x0025DF60
loc_00304FE1:
    c.edi = Pop(c);  // 00304FE1 pop edi
loc_00304FE2:
    c.esi = Pop(c);  // 00304FE2 pop esi
loc_00304FE3:
    return Ret(c);  // 00304FE3 ret
}

// Ent_SetAnimRate: an anim of an entity's tree by name set (0x2e9230, 0x2e9370) in the model list (the argument's, its client's or the level's)
void Ent_SetAnimRate(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 003051C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003051C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003051C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00305270;  // 003051D0 jnl 0x00305270
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003051D6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003051DD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00305270;  // 003051E2 jnz 0x00305270
    Push(c, c.edi);  // 003051E8 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 003051E9 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_0030526F;  // 003051F2 jz 0x0030526F
    c.eax = R32(c.esp + 0x18u);  // 003051F4 mov eax, [esp+0x18]
    ua = c.eax;
    Push(c, c.ebp);  // 003051FA push ebp
    if (ua != 0) {  // 003051FB jz 0x00305202
        c.ebp = R32(c.eax + 0x28u);  // 003051FD mov ebp, [eax+0x28]
        goto loc_00305219;  // 00305200 jmp 0x00305219
    }
    c.eax = R32(c.edi + 0x220u);  // 00305202 mov eax, [edi+0x220]
    if (c.eax != 0xFFFFFFFFu) {  // 0030520B jz 0x00305211
        c.ebp = c.eax;  // 0030520D mov ebp, eax
        goto loc_00305219;  // 0030520F jmp 0x00305219
    }
    c.eax = R32(0x95F638u);  // 00305211 mov eax, [0x0095F638]
    c.ebp = R32(c.eax + 0x34u);  // 00305216 mov ebp, [eax+0x34]
loc_00305219:
    Push(c, c.ebx);  // 00305219 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0030521A mov ebx, [esp+0x14]
    c.ecx = R32(c.ebx);  // 0030521E mov ecx, [ebx]
    if (c.ecx == 0) goto loc_0030526D;  // 00305222 jz 0x0030526D
    Push(c, c.esi);  // 00305224 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00305225 mov esi, [esp+0x1C]
    c.eax = R32(c.esi);  // 00305229 mov eax, [esi]
    if (c.eax == 0) goto loc_0030526C;  // 0030522D jz 0x0030526C
    c.eax = c.eax + 0x6u;  // 0030522F add eax, 0x06
    Push(c, c.eax);  // 00305232 push eax
    c.ecx = c.ecx + 0x6u;  // 00305233 add ecx, 0x06
    Push(c, c.ecx);  // 00305236 push ecx
    Push(c, c.edi);  // 00305237 push edi
    CallAt(c, 0x002E9230, 0x0030523D);  // 00305238 call 0x002E9230
    c.eax = R32(c.esi);  // 0030523D mov eax, [esi]
    c.esp = c.esp + 0xCu;  // 0030523F add esp, 0x0C
    if (c.eax != 0) {  // 00305244 jz 0x0030524B
        c.ecx = c.eax + 0x6u;  // 00305246 lea ecx, [eax+0x06]
        goto loc_0030524D;  // 00305249 jmp 0x0030524D
    }
    c.ecx = 0u;  // 0030524B xor ecx, ecx
loc_0030524D:
    c.eax = R32(c.ebx);  // 0030524D mov eax, [ebx]
    if (c.eax != 0) {  // 00305251 jz 0x00305258
        c.eax = c.eax + 0x6u;  // 00305253 add eax, 0x06
        goto loc_0030525A;  // 00305256 jmp 0x0030525A
    }
    c.eax = 0u;  // 00305258 xor eax, eax
loc_0030525A:
    c.edx = uint32_t(R8(c.esp + 0x20u));  // 0030525A movzx edx, byte ptr [esp+0x20]
    Push(c, c.edx);  // 0030525F push edx
    Push(c, c.ecx);  // 00305260 push ecx
    Push(c, c.eax);  // 00305261 push eax
    c.ecx = c.ebp;  // 00305262 mov ecx, ebp
    CallAt(c, 0x002E9370, 0x00305269);  // 00305264 call 0x002E9370
    c.esp = c.esp + 0xCu;  // 00305269 add esp, 0x0C
loc_0030526C:
    c.esi = Pop(c);  // 0030526C pop esi
loc_0030526D:
    c.ebx = Pop(c);  // 0030526D pop ebx
    c.ebp = Pop(c);  // 0030526E pop ebp
loc_0030526F:
    c.edi = Pop(c);  // 0030526F pop edi
loc_00305270:
    return Ret(c);  // 00305270 ret
}

// Ent_PlaySound: a sound played on an entity (0x2a6990, looping off), its done notify set (0x2be3e0) when asked; -1 for a bad entity or name
void Ent_PlaySound(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 00305DE0 push edi
    c.edi = R32(c.esp + 0xCu);  // 00305DE1 mov edi, [esp+0x0C]
    c.eax = R32(c.edi);  // 00305DE5 mov eax, [edi]
    if (c.eax == 0) goto loc_00305DF5;  // 00305DE9 jz 0x00305DF5
    c.eax = c.eax + 0x6u;  // 00305DEB add eax, 0x06
    if (c.eax == 0) goto loc_00305DF5;  // 00305DEE jz 0x00305DF5
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00305DFA;  // 00305DF3 jnz 0x00305DFA
loc_00305DF5:
    c.eax = c.eax | 0xFFFFFFFFu;  // 00305DF5 or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 00305DF8 pop edi
    return Ret(c);  // 00305DF9 ret
loc_00305DFA:
    c.ecx = R32(c.esp + 0x8u);  // 00305DFA mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00305DFE mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00305E00 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00305E0A push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00305E5B;  // 00305E0B jnl 0x00305E5B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00305E0D mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305E14 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00305E5B;  // 00305E19 jnz 0x00305E5B
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00305E1B mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00305E5B;  // 00305E24 jz 0x00305E5B
    Push(c, c.ebx);  // 00305E26 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00305E27 mov ebx, [esp+0x18]
    if (c.ebx != 0) {  // 00305E2D jz 0x00305E36
        c.eax = c.esi;  // 00305E2F mov eax, esi
        CallAt(c, 0x002BE3E0, 0x00305E36);  // 00305E31 call 0x002BE3E0
    }
    c.eax = R32(c.edi);  // 00305E36 mov eax, [edi]
    ua = c.eax;
    c.ebx = Pop(c);  // 00305E3A pop ebx
    if (ua != 0) {  // 00305E3B jz 0x00305E42
        c.eax = c.eax + 0x6u;  // 00305E3D add eax, 0x06
        goto loc_00305E44;  // 00305E40 jmp 0x00305E44
    }
    c.eax = 0u;  // 00305E42 xor eax, eax
loc_00305E44:
    c.ecx = R32(c.esp + 0x1Cu);  // 00305E44 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00305E48 push ecx
    Push(c, 0xFFFFFFFFu);  // 00305E49 push 0xFFFFFFFF
    Push(c, 0x1u);  // 00305E4B push 0x01
    Push(c, c.eax);  // 00305E4D push eax
    c.ecx = c.esi;  // 00305E4E mov ecx, esi
    CallAt(c, 0x002A6990, 0x00305E55);  // 00305E50 call 0x002A6990
    c.esp = c.esp + 0x10u;  // 00305E55 add esp, 0x10
    c.esi = Pop(c);  // 00305E58 pop esi
    c.edi = Pop(c);  // 00305E59 pop edi
    return Ret(c);  // 00305E5A ret
loc_00305E5B:
    c.esi = Pop(c);  // 00305E5B pop esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 00305E5C or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 00305E5F pop edi
    return Ret(c);  // 00305E60 ret
}

// Ent_PlayLoopSound: the same with looping on for an entity with sound (+0x3c4)
void Ent_PlayLoopSound(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 00305F00 push edi
    c.edi = R32(c.esp + 0xCu);  // 00305F01 mov edi, [esp+0x0C]
    c.eax = R32(c.edi);  // 00305F05 mov eax, [edi]
    if (c.eax == 0) goto loc_00305F15;  // 00305F09 jz 0x00305F15
    c.eax = c.eax + 0x6u;  // 00305F0B add eax, 0x06
    if (c.eax == 0) goto loc_00305F15;  // 00305F0E jz 0x00305F15
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00305F1A;  // 00305F13 jnz 0x00305F1A
loc_00305F15:
    c.eax = c.eax | 0xFFFFFFFFu;  // 00305F15 or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 00305F18 pop edi
    return Ret(c);  // 00305F19 ret
loc_00305F1A:
    c.ecx = R32(c.esp + 0x8u);  // 00305F1A mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00305F1E mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00305F20 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00305F2A push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00305F85;  // 00305F2B jnl 0x00305F85
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00305F2D mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305F34 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00305F85;  // 00305F39 jnz 0x00305F85
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00305F3B mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00305F85;  // 00305F44 jz 0x00305F85
    c.eax = R32(c.esi + 0x3C4u);  // 00305F46 mov eax, [esi+0x3C4]
    if (c.eax != 0) goto loc_00305F85;  // 00305F4E jnz 0x00305F85
    Push(c, c.ebx);  // 00305F50 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00305F51 mov ebx, [esp+0x18]
    if (c.ebx != 0) {  // 00305F57 jz 0x00305F60
        c.eax = c.esi;  // 00305F59 mov eax, esi
        CallAt(c, 0x002BE3E0, 0x00305F60);  // 00305F5B call 0x002BE3E0
    }
    c.eax = R32(c.edi);  // 00305F60 mov eax, [edi]
    ua = c.eax;
    c.ebx = Pop(c);  // 00305F64 pop ebx
    if (ua != 0) {  // 00305F65 jz 0x00305F6C
        c.eax = c.eax + 0x6u;  // 00305F67 add eax, 0x06
        goto loc_00305F6E;  // 00305F6A jmp 0x00305F6E
    }
    c.eax = 0u;  // 00305F6C xor eax, eax
loc_00305F6E:
    c.ecx = R32(c.esp + 0x1Cu);  // 00305F6E mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00305F72 push ecx
    Push(c, 0xFFFFFFFFu);  // 00305F73 push 0xFFFFFFFF
    Push(c, 0x0u);  // 00305F75 push 0x00
    Push(c, c.eax);  // 00305F77 push eax
    c.ecx = c.esi;  // 00305F78 mov ecx, esi
    CallAt(c, 0x002A6990, 0x00305F7F);  // 00305F7A call 0x002A6990
    c.esp = c.esp + 0x10u;  // 00305F7F add esp, 0x10
    c.esi = Pop(c);  // 00305F82 pop esi
    c.edi = Pop(c);  // 00305F83 pop edi
    return Ret(c);  // 00305F84 ret
loc_00305F85:
    c.esi = Pop(c);  // 00305F85 pop esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 00305F86 or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 00305F89 pop edi
    return Ret(c);  // 00305F8A ret
}

// Ent_BecomeCorpse: an actor entity turned into a corpse: its actor freed (0x26a230), its class set to 0xf and class name to 0x984c04 (hash +0x260), the string hashes updated (0x2fb310) and the death notify sent (0x2b75c0)
void Ent_BecomeCorpse(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00307010 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00307014 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307016 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030708B;  // 00307020 jnl 0x0030708B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307022 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307029 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030708B;  // 0030702E jnz 0x0030708B
    Push(c, c.esi);  // 00307030 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00307031 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_0030708A;  // 0030703A jz 0x0030708A
    c.eax = R32(c.esi + 0x248u);  // 0030703C mov eax, [esi+0x248]
    if (c.eax == 0) goto loc_0030708A;  // 00307044 jz 0x0030708A
    Push(c, c.edi);  // 00307046 push edi
    CallAt(c, 0x0026A230, 0x0030704C);  // 00307047 call 0x0026A230
    c.edi = c.esi + 0x25Cu;  // 0030704C lea edi, [esi+0x25C]
    Push(c, 0x984C04u);  // 00307052 push 0x984C04
    c.ecx = c.edi;  // 00307057 mov ecx, edi
    W8(c.esi, uint8_t(0xFu));  // 00307059 mov byte ptr [esi], 0x0F
    CallAt(c, 0x0011D600, 0x00307061);  // 0030705C call 0x0011D600
    c.edi = R32(c.edi);  // 00307061 mov edi, [edi]
    if (c.edi != 0) {  // 00307065 jz 0x0030706C
        c.edx = c.edi + 0x6u;  // 00307067 lea edx, [edi+0x06]
        goto loc_0030706E;  // 0030706A jmp 0x0030706E
    }
    c.edx = 0u;  // 0030706C xor edx, edx
loc_0030706E:
    CallAt(c, 0x00292FE0, 0x00307073);  // 0030706E call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 00307073 mov [esi+0x260], eax
    CallAt(c, 0x002FB310, 0x0030707E);  // 00307079 call 0x002FB310
    c.eax = R32(0x97A684u);  // 0030707E mov eax, [0x0097A684]
    Push(c, c.eax);  // 00307083 push eax
    CallAt(c, 0x002B75C0, 0x00307089);  // 00307084 call 0x002B75C0
    c.edi = Pop(c);  // 00307089 pop edi
loc_0030708A:
    c.esi = Pop(c);  // 0030708A pop esi
loc_0030708B:
    return Ret(c);  // 0030708B ret
}

// Ent_AttachTurret: an actor's turret (+0x244) set to another entity (0x210c00) with the user kept at 0x95f704 during the call, its yaw speed (+0x20) set from 0x83eb34
void Ent_AttachTurret(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00307C10 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00307C14 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307C16 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00307C98;  // 00307C20 jnl 0x00307C98
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307C22 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307C29 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00307C98;  // 00307C2E jnz 0x00307C98
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00307C30 mov edx, [eax*8+0x97A968]
    if (c.edx == 0) goto loc_00307C98;  // 00307C39 jz 0x00307C98
    Push(c, c.esi);  // 00307C3B push esi
    c.esi = R32(c.edx + 0x244u);  // 00307C3C mov esi, [edx+0x244]
    if (c.esi == 0) goto loc_00307C97;  // 00307C44 jz 0x00307C97
    c.ecx = R32(c.esp + 0xCu);  // 00307C46 mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 00307C4A mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307C4C and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00307C97;  // 00307C56 jnl 0x00307C97
    Push(c, c.edi);  // 00307C58 push edi
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 00307C59 mov edi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307C60 shr ecx, 0x0C
    ua = c.ecx; ub = c.edi;
    c.edi = Pop(c);  // 00307C65 pop edi
    if (ua != ub) goto loc_00307C97;  // 00307C66 jnz 0x00307C97
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00307C68 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00307C97;  // 00307C71 jz 0x00307C97
    Push(c, c.eax);  // 00307C73 push eax
    Push(c, c.esi);  // 00307C74 push esi
    W32(0x95F704u, c.edx);  // 00307C75 mov [0x0095F704], edx
    CallAt(c, 0x00210C00, 0x00307C80);  // 00307C7B call 0x00210C00
    LoadSS(c, 0, R32(0x83EB34u));  // 00307C80 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 00307C88 movss [esi+0x20], xmm0
    W32(0x95F704u, 0x0u);  // 00307C8D mov dword ptr [0x0095F704], 0x00
loc_00307C97:
    c.esi = Pop(c);  // 00307C97 pop esi
loc_00307C98:
    return Ret(c);  // 00307C98 ret
}

// AnimTree_ResetJobs: an anim tree's jobs reset: the generation 0x8d9d38 advanced, +0x34 cleared and each job of its context (0x95f638) restarted (0x292c20) until one is busy
void AnimTree_ResetJobs(X86Context& c) {
    Push(c, c.esi);  // 00307FA0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00307FA1 mov esi, [esp+0x08]
    if (c.esi == 0) goto loc_00308008;  // 00307FA7 jz 0x00308008
    c.eax = R32(0x8D9D38u);  // 00307FA9 mov eax, [0x008D9D38]
    c.xmm[0] = X86Xmm{};  // 00307FAE xorps xmm0, xmm0
    c.ecx = R32(c.esi + 0x28u);  // 00307FB1 mov ecx, [esi+0x28]
    c.eax = c.eax + 1u;  // 00307FB4 inc eax
    Push(c, c.edi);  // 00307FB5 push edi
    W32(0x8D9D38u, c.eax);  // 00307FB6 mov [0x008D9D38], eax
    c.eax = R32(0x95F638u);  // 00307FBB mov eax, [0x0095F638]
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 00307FC0 movss [esi+0x34], xmm0
    c.edi = 0u;  // 00307FC5 xor edi, edi
loc_00307FC7:
    if (c.ecx == 0xFFFFFFFFu) goto loc_00307FE3;  // 00307FCA jz 0x00307FE3
    c.ecx = R32(c.eax + c.ecx * 4 + 0x38u);  // 00307FCC mov ecx, [eax+ecx*4+0x38]
    if (c.ecx == 0) goto loc_00307FE3;  // 00307FD2 jz 0x00307FE3
    c.edx = R32(c.ecx + 0xDCu);  // 00307FD4 mov edx, [ecx+0xDC]
    SetLow8(c.ecx, (c.edx == 0) ? 1u : 0u);  // 00307FDC setz cl
    if ((c.ecx & 0xFF) != 0) goto loc_00308007;  // 00307FE1 jnz 0x00308007
loc_00307FE3:
    CallAt(c, 0x00292C20, 0x00307FE8);  // 00307FE3 call 0x00292C20
    c.eax = R32(0x95F638u);  // 00307FE8 mov eax, [0x0095F638]
    c.ecx = R32(c.esi + 0x28u);  // 00307FED mov ecx, [esi+0x28]
    if (R32(c.eax + 0x20u) == c.ecx) {  // 00307FF3 jnz 0x00307FFC
        c.edx = R32(c.eax + 0x10u);  // 00307FF5 mov edx, [eax+0x10]
        if (c.edx == 0) goto loc_00307FC7;  // 00307FFA jz 0x00307FC7
    }
    c.edx = c.edi;  // 00307FFC mov edx, edi
    c.edi = c.edi + 1u;  // 00307FFE inc edi
    if (int32_t(c.edx) <= int32_t(0x2710u)) goto loc_00307FC7;  // 00308005 jle 0x00307FC7
loc_00308007:
    c.edi = Pop(c);  // 00308007 pop edi
loc_00308008:
    c.esi = Pop(c);  // 00308008 pop esi
    return Ret(c);  // 00308009 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(002F6450) { AnimJob_IsDone(ctx); }
DECOMP_FUNC(002F67A0) { SmallHeap_Create(ctx); }
DECOMP_FUNC(002F69D0) { Ent_SetLookTarget(ctx); }
DECOMP_FUNC(002F73C0) { Ent_GetWeaponAmmo(ctx); }
DECOMP_FUNC(002F74A0) { Ent_SetWeaponAmmo(ctx); }
DECOMP_FUNC(002F75E0) { Ent_GetWeaponAmmoAny(ctx); }
DECOMP_FUNC(002F78A0) { Ent_GetWeaponName(ctx); }
DECOMP_FUNC(002F8160) { Ent_GetWeaponTotalAmmo(ctx); }
DECOMP_FUNC(002F82A0) { Ent_ClearWeapons(ctx); }
DECOMP_FUNC(002F8E00) { Ent_HasAnyWeaponSlot(ctx); }
DECOMP_FUNC(002F8E70) { Ent_PopActorState(ctx); }
DECOMP_FUNC(002FA2C0) { Ent_SetActorAlertMode(ctx); }
DECOMP_FUNC(002FA580) { Ent_SetActorFlags(ctx); }
DECOMP_FUNC(002FC2A0) { ScrWaitList_Clear(ctx); }
DECOMP_FUNC(002FD100) { Ent_SetActorStateName(ctx); }
DECOMP_FUNC(002FD9B0) { Scr_GetTeamEntities(ctx); }
DECOMP_FUNC(002FE250) { G_SetObjectiveStrings(ctx); }
DECOMP_FUNC(002FEAF0) { Scr_PlaySoundAlias(ctx); }
DECOMP_FUNC(002FF8D0) { Cvar_SetQuoted(ctx); }
DECOMP_FUNC(002FFC00) { Ent_SelectWeapon(ctx); }
DECOMP_FUNC(00301AF0) { Ent_PlayVehicleSound(ctx); }
DECOMP_FUNC(00301EE0) { Ent_SetHeadModel(ctx); }
DECOMP_FUNC(00302D60) { Ent_RotateTo(ctx); }
DECOMP_FUNC(00302E60) { Ent_FadeOver(ctx); }
DECOMP_FUNC(00302FB0) { Ent_RotateAxis(ctx); }
DECOMP_FUNC(00303330) { Ent_LinkTo(ctx); }
DECOMP_FUNC(003034E0) { Ent_LinkToTag(ctx); }
DECOMP_FUNC(00304570) { Ent_SetModel(ctx); }
DECOMP_FUNC(00304F50) { Ent_UseAnimTree(ctx); }
DECOMP_FUNC(003051C0) { Ent_SetAnimRate(ctx); }
DECOMP_FUNC(00305DE0) { Ent_PlaySound(ctx); }
DECOMP_FUNC(00305F00) { Ent_PlayLoopSound(ctx); }
DECOMP_FUNC(00307010) { Ent_BecomeCorpse(ctx); }
DECOMP_FUNC(00307C10) { Ent_AttachTurret(ctx); }
DECOMP_FUNC(00307FA0) { AnimTree_ResetJobs(ctx); }

// ---- from game_ui_small.cpp ----
// Small game script builtins (entities, actors, hud elements) and UI text and hud component functions (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;
// repe cmpsb: bytes compared while equal and ecx is not 0; z is 0 when the last pair was equal (kept when ecx was 0)
inline void RepeCmpsb(X86Context& c, uint32_t& z) {
    const int32_t d = c.df ? -1 : 1;
    while (c.ecx) {
        const uint8_t x = R8(c.esi), y = R8(c.edi);
        c.esi += d;
        c.edi += d;
        c.ecx--;
        z = x == y ? 0u : 1u;
        if (z) break;
    }
}
// ucomiss a, b then lahf: ah from the compare's flags (zf 0x40, pf 4, cf 1; bit 1 is always set, sf and af clear)
inline void UcomissLahf(X86Context& c, float a, float b) {
    const bool un = a != a || b != b;
    SetHigh8(c.eax, ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u));
}

// GScr_EntityPlayAnimNotify: an entity handle (index low 12 bits below 0x540, serial above, table 0x97a968) with a script argument: its anim slot (0x252bd0), the actor's state set first (0x201af0, 0x202770) when it has an actor (+0x240), the anim (or the default one from 0x24b860 when none was named), whether the notify (third argument) is 0x984af8 (0x11d820), all passed to 0x26d680
void GScr_EntityPlayAnimNotify(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00307460 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 00307461 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00307465 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307467 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00307541;  // 00307471 jnl 0x00307541
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307477 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030747E shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00307541;  // 00307483 jnz 0x00307541
    Push(c, c.ebx);  // 00307489 push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 0030748A mov ebx, [eax*8+0x97A968]
    Push(c, c.edi);  // 00307491 push edi
    c.edi = 0u;  // 00307492 xor edi, edi
    if (c.ebx == c.edi) goto loc_0030753F;  // 00307496 jz 0x0030753F
    if (R32(c.esp + 0x20u) == c.edi) goto loc_0030753F;  // 003074A0 jz 0x0030753F
    c.eax = R32(c.esp + 0x24u);  // 003074A6 mov eax, [esp+0x24]
    c.eax = R32(c.eax);  // 003074AA mov eax, [eax]
    ua = c.eax; ub = c.edi;
    Push(c, c.ebp);  // 003074AE push ebp
    W16(c.esp + 0x16u, uint16_t((c.edi & 0xFFFF)));  // 003074AF mov word ptr [esp+0x16], di
    W16(c.esp + 0x14u, uint16_t((c.edi & 0xFFFF)));  // 003074B4 mov word ptr [esp+0x14], di
    if (ua == ub) goto loc_003074CD;  // 003074B9 jz 0x003074CD
    c.eax = uint32_t(R16(c.eax + 0x2u));  // 003074BB movzx eax, word ptr [eax+0x02]
    if (c.eax <= c.edi) goto loc_003074CD;  // 003074C1 jbe 0x003074CD
    c.ebp = R32(c.esp + 0x2Cu);  // 003074C3 mov ebp, [esp+0x2C]
    W32(c.esp + 0x14u, c.ebp);  // 003074C7 mov [esp+0x14], ebp
    goto loc_003074D1;  // 003074CB jmp 0x003074D1
loc_003074CD:
    c.ebp = R32(c.esp + 0x14u);  // 003074CD mov ebp, [esp+0x14]
loc_003074D1:
    Push(c, c.esi);  // 003074D1 push esi
    c.esi = R32(c.ebx + 0x240u);  // 003074D2 mov esi, [ebx+0x240]
    c.eax = c.ebx;  // 003074D8 mov eax, ebx
    CallAt(c, 0x00252BD0, 0x003074DF);  // 003074DA call 0x00252BD0
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 003074E1 mov [esp+0x10], eax
    if (ua != ub) {  // 003074E5 jz 0x003074F6
        CallAt(c, 0x00201AF0, 0x003074EC);  // 003074E7 call 0x00201AF0
        c.edi = 0xAu;  // 003074EC mov edi, 0x0A
        CallAt(c, 0x00202770, 0x003074F6);  // 003074F1 call 0x00202770
    }
    ua = uint32_t(R16(c.esp + 0x1Au)); ub = 0x0u;
    c.esi = Pop(c);  // 003074FC pop esi
    if (ua == ub) {  // 003074FD jnz 0x0030750A
        c.eax = R32(c.esp + 0xCu);  // 003074FF mov eax, [esp+0x0C]
        CallAt(c, 0x0024B860, 0x00307508);  // 00307503 call 0x0024B860
        c.ebp = c.eax;  // 00307508 mov ebp, eax
    }
    c.ecx = R32(c.esp + 0x28u);  // 0030750A mov ecx, [esp+0x28]
    Push(c, 0x984AF8u);  // 0030750E push 0x984AF8
    Push(c, c.ecx);  // 00307513 push ecx
    CallAt(c, 0x0011D820, 0x00307519);  // 00307514 call 0x0011D820
    c.edx = R32(c.esp + 0x20u);  // 00307519 mov edx, [esp+0x20]
    c.ecx = R32(c.esp + 0x28u);  // 0030751D mov ecx, [esp+0x28]
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00307521 neg al
    c.eax = ((c.eax & 0xFFu) != 0u) ? 0xFFFFFFFFu : 0u;  // 00307523 sbb eax, eax (the carry of 00307521 neg al)
    c.eax = 0u - c.eax;  // 00307525 neg eax
    Push(c, c.eax);  // 00307527 push eax
    c.eax = R32(c.esp + 0x30u);  // 00307528 mov eax, [esp+0x30]
    Push(c, c.edx);  // 0030752C push edx
    c.edx = R32(c.esp + 0x2Cu);  // 0030752D mov edx, [esp+0x2C]
    Push(c, c.ebp);  // 00307531 push ebp
    Push(c, c.eax);  // 00307532 push eax
    Push(c, c.ecx);  // 00307533 push ecx
    Push(c, c.edx);  // 00307534 push edx
    Push(c, c.ebx);  // 00307535 push ebx
    CallAt(c, 0x0026D680, 0x0030753B);  // 00307536 call 0x0026D680
    c.esp = c.esp + 0x24u;  // 0030753B add esp, 0x24
    c.ebp = Pop(c);  // 0030753E pop ebp
loc_0030753F:
    c.edi = Pop(c);  // 0030753F pop edi
    c.ebx = Pop(c);  // 00307540 pop ebx
loc_00307541:
    c.ecx = Pop(c);  // 00307541 pop ecx
    return Ret(c);  // 00307542 ret
}

// GScr_SetWeaponClipAmmo: an entity handle's client's ammo for a weapon: the weapon name (the string the second argument points to, from its 7th character) matched against the seven names at 0x8d23a8 (0x1f1443) or an error (0x2a93d0) when none is; the client's clip slot (+0x3f8) for it, and when that weapon has a clip (+0x5a0), the count given (0 when negative, at most the clip's size at 0x935338) stored at +0x280
void GScr_SetWeaponClipAmmo(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F72D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F72D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F72D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F73B7;  // 002F72E0 jnl 0x002F73B7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F72E6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F72ED shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F73B7;  // 002F72F2 jnz 0x002F73B7
    Push(c, c.ebx);  // 002F72F8 push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002F72F9 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002F73B6;  // 002F7302 jz 0x002F73B6
    c.eax = R32(c.ebx + 0x23Cu);  // 002F7308 mov eax, [ebx+0x23C]
    if (c.eax == 0) goto loc_002F73B6;  // 002F7310 jz 0x002F73B6
    Push(c, c.ebp);  // 002F7316 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002F7317 mov ebp, [esp+0x10]
    c.eax = R32(c.ebp);  // 002F731B mov eax, [ebp]
    ua = c.eax;
    Push(c, c.esi);  // 002F7320 push esi
    Push(c, c.edi);  // 002F7321 push edi
    if (ua != 0) {  // 002F7322 jz 0x002F7329
        c.edi = c.eax + 0x6u;  // 002F7324 lea edi, [eax+0x06]
        goto loc_002F732B;  // 002F7327 jmp 0x002F732B
    }
    c.edi = 0u;  // 002F7329 xor edi, edi
loc_002F732B:
    c.esi = 0u;  // 002F732B xor esi, esi
    c.ecx = c.ecx;  // 002F732D lea ecx, [ecx]
loc_002F7330:
    c.eax = R32(c.esi * 4 + 0x8D23A8u);  // 002F7330 mov eax, [esi*4+0x8D23A8]
    Push(c, c.eax);  // 002F7337 push eax
    Push(c, c.edi);  // 002F7338 push edi
    CallAt(c, 0x001F1443, 0x002F733E);  // 002F7339 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F733E add esp, 0x08
    if (c.eax != 0) {  // 002F7343 jz 0x002F734F
        c.esi = c.esi + 1u;  // 002F7345 inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002F7330;  // 002F7349 jl 0x002F7330
        c.edi = 0u;  // 002F734B xor edi, edi
        goto loc_002F7355;  // 002F734D jmp 0x002F7355
    }
    ua = c.esi;
    c.edi = c.esi;  // 002F7351 mov edi, esi
    if (ua != 0) goto loc_002F7371;  // 002F7353 jnz 0x002F7371
loc_002F7355:
    c.eax = R32(c.ebp);  // 002F7355 mov eax, [ebp]
    if (c.eax != 0) {  // 002F735A jz 0x002F7361
        c.eax = c.eax + 0x6u;  // 002F735C add eax, 0x06
        goto loc_002F7363;  // 002F735F jmp 0x002F7363
    }
    c.eax = 0u;  // 002F7361 xor eax, eax
loc_002F7363:
    Push(c, c.eax);  // 002F7363 push eax
    Push(c, 0x831CB0u);  // 002F7364 push 0x831CB0
    CallAt(c, 0x002A93D0, 0x002F736E);  // 002F7369 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F736E add esp, 0x08
loc_002F7371:
    c.esi = R32(c.ebx + 0x23Cu);  // 002F7371 mov esi, [ebx+0x23C]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + c.edi * 1 + 0x3F8u)))));  // 002F7377 movsx eax, byte ptr [esi+edi*1+0x3F8]
    if (c.eax == 0) goto loc_002F73B3;  // 002F7381 jz 0x002F73B3
    c.ecx = R32(0x95F4D8u);  // 002F7383 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002F7389 mov edx, [ecx+eax*4]
    c.ecx = R32(c.edx + 0x5A0u);  // 002F738C mov ecx, [edx+0x5A0]
    if (c.ecx == 0) goto loc_002F73B3;  // 002F7394 jz 0x002F73B3
    c.eax = R32(c.esp + 0x1Cu);  // 002F7396 mov eax, [esp+0x1C]
    if (int32_t(c.eax) < 0) {  // 002F739C jnl 0x002F73A0
        c.eax = 0u;  // 002F739E xor eax, eax
    }
    c.edx = R32(c.ecx * 4 + 0x935338u);  // 002F73A0 mov edx, [ecx*4+0x935338]
    if (int32_t(c.eax) > int32_t(c.edx)) c.eax = c.edx;  // 002F73A7 cmp eax, edx / 002F73A9 cmovnle eax, edx
    W32(c.esi + c.ecx * 4 + 0x280u, c.eax);  // 002F73AC mov [esi+ecx*4+0x280], eax
loc_002F73B3:
    c.edi = Pop(c);  // 002F73B3 pop edi
    c.esi = Pop(c);  // 002F73B4 pop esi
    c.ebp = Pop(c);  // 002F73B5 pop ebp
loc_002F73B6:
    c.ebx = Pop(c);  // 002F73B6 pop ebx
loc_002F73B7:
    return Ret(c);  // 002F73B7 ret
}

// GScr_IsTargetVisibleToTeam: whether an entity handle's actor (+0x240) sees the target team in the second argument: 0x97a7e8, 0x97a674 or 0x97a764 (bits 4, 2, 1 of the sight flags, refused when the actor's +0x46 already has them; any other name an error 0x2a93d0), the visible set from 0x1fe710 when it has a target (+0x740), else from 0x2a9f90 when its node (0x14480, 0x2b9f90) is within the two distances at 0x83100c and 0x83eb6c; true when the actor's +0x244 mask (or the set itself) meets the wanted bits
void GScr_IsTargetVisibleToTeam(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FCF80 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCF84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCF86 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002FCF90 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002FD00B;  // 002FCF91 jnl 0x002FD00B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCF93 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCF9A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FD00B;  // 002FCF9F jnz 0x002FD00B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCFA1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FD00B;  // 002FCFAA jz 0x002FD00B
    c.esi = R32(c.eax + 0x240u);  // 002FCFAC mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_002FD00B;  // 002FCFB4 jz 0x002FD00B
    c.eax = R32(c.esp + 0xCu);  // 002FCFB6 mov eax, [esp+0x0C]
    ua = c.eax; ub = R32(0x97A7E8u);
    W32(c.esp + 0x8u, 0x0u);  // 002FCFC0 mov dword ptr [esp+0x08], 0x00
    if (ua == ub) {  // 002FCFC8 jnz 0x002FCFDD
        c.eax = R32(c.esi + 0x4u);  // 002FCFCA mov eax, [esi+0x04]
        if ((uint32_t(R8(c.eax + 0x46u)) & 0x4u) != 0) goto loc_002FD00B;  // 002FCFD1 jnz 0x002FD00B
        W32(c.esp + 0x8u, 0x1u);  // 002FCFD3 mov dword ptr [esp+0x08], 0x01
        goto loc_002FD026;  // 002FCFDB jmp 0x002FD026
    }
    if (c.eax == R32(0x97A674u)) {  // 002FCFE3 jnz 0x002FCFFA
        c.ecx = R32(c.esi + 0x4u);  // 002FCFE5 mov ecx, [esi+0x04]
        SetLow8(c.edx, uint32_t(R8(c.ecx + 0x46u)));  // 002FCFE8 mov dl, byte ptr [ecx+0x46]
        c.eax = 0x2u;  // 002FCFEB mov eax, 0x02
        if (((c.eax & 0xFF) & (c.edx & 0xFF)) != 0) goto loc_002FD00B;  // 002FCFF2 jnz 0x002FD00B
        W32(c.esp + 0x8u, c.eax);  // 002FCFF4 mov [esp+0x08], eax
        goto loc_002FD026;  // 002FCFF8 jmp 0x002FD026
    }
    if (c.eax != R32(0x97A764u)) goto loc_002FD019;  // 002FD000 jnz 0x002FD019
    c.edx = R32(c.esi + 0x4u);  // 002FD002 mov edx, [esi+0x04]
    if ((uint32_t(R8(c.edx + 0x46u)) & 0x1u) == 0) goto loc_002FD00F;  // 002FD009 jz 0x002FD00F
loc_002FD00B:
    SetLow8(c.eax, 0u);  // 002FD00B xor al, al
    c.esi = Pop(c);  // 002FD00D pop esi
    return Ret(c);  // 002FD00E ret
loc_002FD00F:
    W32(c.esp + 0x8u, 0x4u);  // 002FD00F mov dword ptr [esp+0x08], 0x04
    goto loc_002FD026;  // 002FD017 jmp 0x002FD026
loc_002FD019:
    Push(c, 0x831DA8u);  // 002FD019 push 0x831DA8
    CallAt(c, 0x002A93D0, 0x002FD023);  // 002FD01E call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 002FD023 add esp, 0x04
loc_002FD026:
    ua = uint32_t(R16(c.esi + 0x740u)); ub = 0x0u;
    Push(c, c.ebp);  // 002FD02E push ebp
    c.ebp = 0x7u;  // 002FD02F mov ebp, 0x07
    if (int16_t(ua) > int16_t(ub)) {  // 002FD034 jle 0x002FD048
        c.edx = c.esi + 0x3C0u;  // 002FD036 lea edx, [esi+0x3C0]
        CallAt(c, 0x001FE710, 0x002FD041);  // 002FD03C call 0x001FE710
        c.ebp = c.eax;  // 002FD041 mov ebp, eax
        goto loc_002FD0D8;  // 002FD043 jmp 0x002FD0D8
    }
    Push(c, c.edi);  // 002FD048 push edi
    c.edi = R32(c.esi + 0x4u);  // 002FD049 mov edi, [esi+0x04]
    c.edi = c.edi + 0x48u;  // 002FD04C add edi, 0x48
    c.eax = c.edi;  // 002FD04F mov eax, edi
    CallAt(c, 0x00014480, 0x002FD056);  // 002FD051 call 0x00014480
    if ((c.eax & 0xFF) == 0) goto loc_002FD0D7;  // 002FD058 jz 0x002FD0D7
    Push(c, c.ebx);  // 002FD05A push ebx
    c.ebx = R32(c.esi);  // 002FD05B mov ebx, [esi]
    c.eax = c.edi;  // 002FD05D mov eax, edi
    CallAt(c, 0x002B9F90, 0x002FD064);  // 002FD05F call 0x002B9F90
    LoadSS(c, 0, R32(c.eax + 0x44u));  // 002FD064 movss xmm0, dword ptr [eax+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x140u);  // 002FD069 subss xmm0, [ebx+0x140]
    c.eax = c.edi;  // 002FD071 mov eax, edi
    CallAt(c, 0x002B9F90, 0x002FD078);  // 002FD073 call 0x002B9F90
    LoadSS(c, 1, R32(c.eax + 0x48u));  // 002FD078 movss xmm1, dword ptr [eax+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x144u);  // 002FD07D subss xmm1, [ebx+0x144]
    c.eax = c.edi;  // 002FD085 mov eax, edi
    CallAt(c, 0x002B9F90, 0x002FD08C);  // 002FD087 call 0x002B9F90
    LoadSS(c, 2, R32(c.eax + 0x4Cu));  // 002FD08C movss xmm2, dword ptr [eax+0x4C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx + 0x148u);  // 002FD091 subss xmm2, [ebx+0x148]
    c.xmm[3] = c.xmm[1];  // 002FD099 movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 002FD09C mulss xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 002FD0A0 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002FD0A3 mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83100Cu));  // 002FD0A7 movss xmm0, dword ptr [0x0083100C]
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 002FD0AF addss xmm3, xmm1
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    c.ebx = Pop(c);  // 002FD0B6 pop ebx
    if (!(fa > fb)) goto loc_002FD0D7;  // 002FD0B7 jbe 0x002FD0D7
    LoadSS(c, 1, R32(0x83EB6Cu));  // 002FD0B9 movss xmm1, dword ptr [0x0083EB6C]
    c.xmm[0] = c.xmm[2];  // 002FD0C1 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002FD0C4 mulss xmm0, xmm2
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002FD0D7;  // 002FD0CB jbe 0x002FD0D7
    c.ecx = R32(c.esi + 0x4u);  // 002FD0CD mov ecx, [esi+0x04]
    CallAt(c, 0x002A9F90, 0x002FD0D5);  // 002FD0D0 call 0x002A9F90
    c.ebp = c.eax;  // 002FD0D5 mov ebp, eax
loc_002FD0D7:
    c.edi = Pop(c);  // 002FD0D7 pop edi
loc_002FD0D8:
    c.esi = R32(c.esi + 0x244u);  // 002FD0D8 mov esi, [esi+0x244]
    c.ecx = R32(c.esp + 0xCu);  // 002FD0DE mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 002FD0E2 mov eax, esi
    c.eax = c.eax & c.ebp;  // 002FD0E4 and eax, ebp
    if (c.eax == 0) c.eax = c.esi;  // 002FD0E6 cmovz eax, esi (zf of the and)
    c.ebp = Pop(c);  // 002FD0E9 pop ebp
    SetLow8(c.eax, ((c.ecx & c.eax) != 0) ? 1u : 0u);  // 002FD0EC setnz al
    c.esi = Pop(c);  // 002FD0EF pop esi
    return Ret(c);  // 002FD0F0 ret
}

// GScr_GetEntArrayByTeamMask: the script array (first argument) filled with the entities of class 0xc (the list at 0x97d370, count 0x97d36c) whose team bit (+0x3b4) is in the mask the name in the second argument gives (0x2f5250, string 0x832578 kept with 0x11eb50 and released with 0x11d640), at most 0x200, through 0x15a90, 0x15a10 and 0x15b50
void GScr_GetEntArrayByTeamMask(X86Context& c) {
    Push(c, c.ebp);  // 002FF680 push ebp
    c.ebp = c.esp;  // 002FF681 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002FF683 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x814u;  // 002FF686 sub esp, 0x814
    Push(c, c.ebx);  // 002FF68C push ebx
    Push(c, c.esi);  // 002FF68D push esi
    Push(c, c.edi);  // 002FF68E push edi
    Push(c, 0x832578u);  // 002FF68F push 0x832578
    c.ecx = c.esp + 0x18u;  // 002FF694 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x002FF69D);  // 002FF698 call 0x0011EB50
    c.esi = R32(c.ebp + 0xCu);  // 002FF69D mov esi, [ebp+0x0C]
    CallAt(c, 0x002F5250, 0x002FF6A5);  // 002FF6A0 call 0x002F5250
    c.ecx = c.esp + 0x14u;  // 002FF6A5 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 002FF6A9 mov [esp+0x10], eax
    CallAt(c, 0x0011D640, 0x002FF6B2);  // 002FF6AD call 0x0011D640
    c.eax = 0u;  // 002FF6B2 xor eax, eax
    W32(c.esp + 0x18u, 0x0u);  // 002FF6B4 mov dword ptr [esp+0x18], 0x00
    c.ecx = 0x200u;  // 002FF6BC mov ecx, 0x200
    c.edi = c.esp + 0x1Cu;  // 002FF6C1 lea edi, [esp+0x1C]
    x86_rep_stos(c, kernel::g_base, 4);  // 002FF6C5 rep stosd
    c.edi = R32(0x97D36Cu);  // 002FF6C7 mov edi, [0x0097D36C]
    c.ebx = R32(c.esp + 0x18u);  // 002FF6CD mov ebx, [esp+0x18]
    c.edx = 0x97D370u;  // 002FF6D1 mov edx, 0x97D370
    c.edi = c.edi * 4 + 0x97D370u;  // 002FF6D6 lea edi, [edi*4+0x97D370]
    if (c.edi == c.edx) goto loc_002FF723;  // 002FF6DF jz 0x002FF723
loc_002FF6E1:
    c.eax = R32(c.edx);  // 002FF6E1 mov eax, [edx]
    if (c.eax == 0) goto loc_002FF71C;  // 002FF6E5 jz 0x002FF71C
    if (uint32_t(R8(c.eax)) != 0xCu) goto loc_002FF71C;  // 002FF6EA jnz 0x002FF71C
    c.ecx = R32(c.eax + 0x3B4u);  // 002FF6EC mov ecx, [eax+0x3B4]
    c.esi = 0x1u;  // 002FF6F2 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 002FF6F7 shl esi, cl
    c.ecx = R32(c.esp + 0x10u);  // 002FF6F9 mov ecx, [esp+0x10]
    if ((c.ecx & c.esi) == 0) goto loc_002FF71C;  // 002FF6FF jz 0x002FF71C
    if (int32_t(c.ebx) >= int32_t(0x200u)) goto loc_002FF71C;  // 002FF707 jnl 0x002FF71C
    c.eax = R32(c.eax + 0x224u);  // 002FF709 mov eax, [eax+0x224]
    W32(c.esp + c.ebx * 4 + 0x1Cu, c.eax);  // 002FF70F mov [esp+ebx*4+0x1C], eax
    c.ebx = R32(c.esp + 0x18u);  // 002FF713 mov ebx, [esp+0x18]
    c.ebx = c.ebx + 1u;  // 002FF717 inc ebx
    W32(c.esp + 0x18u, c.ebx);  // 002FF718 mov [esp+0x18], ebx
loc_002FF71C:
    c.edx = c.edx + 0x4u;  // 002FF71C add edx, 0x04
    if (c.edx != c.edi) goto loc_002FF6E1;  // 002FF721 jnz 0x002FF6E1
loc_002FF723:
    c.edi = R32(c.ebp + 0x8u);  // 002FF723 mov edi, [ebp+0x08]
    Push(c, 0x0u);  // 002FF726 push 0x00
    Push(c, 0x0u);  // 002FF728 push 0x00
    c.ecx = c.edi;  // 002FF72A mov ecx, edi
    CallAt(c, 0x00015A90, 0x002FF731);  // 002FF72C call 0x00015A90
    Push(c, c.ebx);  // 002FF731 push ebx
    c.ecx = c.edi;  // 002FF732 mov ecx, edi
    CallAt(c, 0x00015A10, 0x002FF739);  // 002FF734 call 0x00015A10
    c.esi = c.esp + 0x1Cu;  // 002FF739 lea esi, [esp+0x1C]
    c.ebx = c.esp + c.ebx * 4 + 0x1Cu;  // 002FF73D lea ebx, [esp+ebx*4+0x1C]
    c.ecx = c.esi;  // 002FF741 mov ecx, esi
    if (c.ecx == c.ebx) goto loc_002FF756;  // 002FF745 jz 0x002FF756
loc_002FF747:
    Push(c, c.esi);  // 002FF747 push esi
    c.ecx = c.edi;  // 002FF748 mov ecx, edi
    CallAt(c, 0x00015B50, 0x002FF74F);  // 002FF74A call 0x00015B50
    c.esi = c.esi + 0x4u;  // 002FF74F add esi, 0x04
    if (c.esi != c.ebx) goto loc_002FF747;  // 002FF754 jnz 0x002FF747
loc_002FF756:
    c.edi = Pop(c);  // 002FF756 pop edi
    c.esi = Pop(c);  // 002FF757 pop esi
    c.ebx = Pop(c);  // 002FF758 pop ebx
    c.esp = c.ebp;  // 002FF759 mov esp, ebp
    c.ebp = Pop(c);  // 002FF75B pop ebp
    return Ret(c);  // 002FF75C ret
}

// GScr_SetObjectiveState: the player's (0x24d700 of 0x97a75c) objective state: unless its +0x2a4 bit 1 is set, 0x2518a0 and the flags 0x985eb8 = 0, 0x985ebc = 1, then the string at 0x985ec0 set (0x11dd20) to the name given when it is not "objective_" (0x8324b8, 10 bytes) and 0x29d5f0 knows it, to 0x832484 when it does not, or to 0x8324a4
void GScr_SetObjectiveState(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x97A75Cu);  // 00300630 mov eax, [0x0097A75C]
    Push(c, c.esi);  // 00300635 push esi
    Push(c, c.edi);  // 00300636 push edi
    Push(c, c.eax);  // 00300637 push eax
    c.edi = 0x260u;  // 00300638 mov edi, 0x260
    c.esi = 0x97A8C0u;  // 0030063D mov esi, 0x97A8C0
    CallAt(c, 0x0024D700, 0x00300647);  // 00300642 call 0x0024D700
    if (c.eax == 0) goto loc_003006C1;  // 00300649 jz 0x003006C1
    if ((uint32_t(R8(c.eax + 0x2A4u)) & 0x1u) != 0) goto loc_003006C1;  // 00300652 jnz 0x003006C1
    CallAt(c, 0x002518A0, 0x00300659);  // 00300654 call 0x002518A0
    c.ecx = R32(c.esp + 0xCu);  // 00300659 mov ecx, [esp+0x0C]
    W32(0x985EB8u, 0x0u);  // 0030065D mov dword ptr [0x00985EB8], 0x00
    W32(0x985EBCu, 0x1u);  // 00300667 mov dword ptr [0x00985EBC], 0x01
    c.eax = R32(c.ecx);  // 00300671 mov eax, [ecx]
    if (c.eax == 0) goto loc_003006B2;  // 00300675 jz 0x003006B2
    c.eax = c.eax + 0x6u;  // 00300677 add eax, 0x06
    c.edi = 0x8324B8u;  // 0030067A mov edi, 0x8324B8
    c.esi = c.eax;  // 0030067F mov esi, eax
    c.ecx = 0xAu;  // 00300681 mov ecx, 0x0A
    c.edx = 0u;  // 00300686 xor edx, edx
    ua = c.edx;
    RepeCmpsb(c, ua);  // 00300688 repe cmpsb
    if (ua == 0) goto loc_003006B2;  // 0030068A jz 0x003006B2
    c.esi = c.eax;  // 0030068C mov esi, eax
    CallAt(c, 0x0029D5F0, 0x00300693);  // 0030068E call 0x0029D5F0
    ua = c.eax;
    c.ecx = 0x985EC0u;  // 00300695 mov ecx, 0x985EC0
    if (ua != 0) {  // 0030069A jz 0x003006A5
        Push(c, c.eax);  // 0030069C push eax
        CallAt(c, 0x0011DD20, 0x003006A2);  // 0030069D call 0x0011DD20
        c.edi = Pop(c);  // 003006A2 pop edi
        c.esi = Pop(c);  // 003006A3 pop esi
        return Ret(c);  // 003006A4 ret
    }
    Push(c, 0x832484u);  // 003006A5 push 0x832484
    CallAt(c, 0x0011DD20, 0x003006AF);  // 003006AA call 0x0011DD20
    c.edi = Pop(c);  // 003006AF pop edi
    c.esi = Pop(c);  // 003006B0 pop esi
    return Ret(c);  // 003006B1 ret
loc_003006B2:
    Push(c, 0x8324A4u);  // 003006B2 push 0x8324A4
    c.ecx = 0x985EC0u;  // 003006B7 mov ecx, 0x985EC0
    CallAt(c, 0x0011DD20, 0x003006C1);  // 003006BC call 0x0011DD20
loc_003006C1:
    c.edi = Pop(c);  // 003006C1 pop edi
    c.esi = Pop(c);  // 003006C2 pop esi
    return Ret(c);  // 003006C3 ret
}

// GScr_GetAnimTime: the float at +0x38 of the anim entry a 32-bit anim handle names (the tree at 0x95f524: high 16 bits the tree, low 16 the entry, each 0 when out of range, entries 0x38 bytes) after 0x2bfb90 loads it when its +0x24 is 0, or the constant at 0x83eb20 without one, on the x87 stack
void GScr_GetAnimTime(X86Context& c) {
    c.eax = R32(0x95F524u);  // 002FEFF0 mov eax, [0x0095F524]
    c.edx = R32(c.eax + 0x4u);  // 002FEFF5 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 002FEFF8 mov ecx, [esp+0x08]
    c.eax = R32(c.edx);  // 002FEFFC mov eax, [edx]
    c.ecx = c.ecx >> 16u;  // 002FEFFE shr ecx, 0x10
    if (c.ecx >= c.eax) {  // 002FF003 jb 0x002FF007
        c.ecx = 0u;  // 002FF005 xor ecx, ecx
    }
    c.edx = R32(c.edx + 0x4u);  // 002FF007 mov edx, [edx+0x04]
    c.eax = uint32_t(R16(c.esp + 0x8u));  // 002FF00A movzx eax, word ptr [esp+0x08]
    c.ecx = c.ecx + c.ecx * 2;  // 002FF00F lea ecx, [ecx+ecx*2]
    c.ecx = c.edx + c.ecx * 4 + 0x4u;  // 002FF012 lea ecx, [edx+ecx*4+0x04]
    if (c.eax >= R32(c.ecx)) {  // 002FF018 jb 0x002FF01C
        c.eax = 0u;  // 002FF01A xor eax, eax
    }
    c.edx = R32(c.ecx + 0x4u);  // 002FF01C mov edx, [ecx+0x04]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));  // 002FF01F imul eax, eax, 0x38
    c.eax = c.eax + c.edx;  // 002FF022 add eax, edx
    Push(c, c.edi);  // 002FF024 push edi
    c.edi = c.eax;  // 002FF025 mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 002FF027 mov eax, [edi+0x24]
    if (c.eax == 0) {  // 002FF02C jnz 0x002FF033
        CallAt(c, 0x002BFB90, 0x002FF033);  // 002FF02E call 0x002BFB90
    }
    c.edi = R32(c.edi + 0x24u);  // 002FF033 mov edi, [edi+0x24]
    if (c.edi != 0) {  // 002FF038 jz 0x002FF04B
        LoadSS(c, 0, R32(c.edi + 0x38u));  // 002FF03A movss xmm0, dword ptr [edi+0x38]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FF03F movss [esp+0x0C], xmm0
        x87_push(c, double(F(c.esp + 0xCu)));  // 002FF045 fld [esp+0x0C]
        c.edi = Pop(c);  // 002FF049 pop edi
        return Ret(c);  // 002FF04A ret
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002FF04B movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FF053 movss [esp+0x0C], xmm0
    x87_push(c, double(F(c.esp + 0xCu)));  // 002FF059 fld [esp+0x0C]
    c.edi = Pop(c);  // 002FF05D pop edi
    return Ret(c);  // 002FF05E ret
}

// GScr_SetActorGoalNode: an entity handle's actor (+0x244) given the node a 16-bit node handle in the second argument names (pool 0x95f4f4 through 0x145d0): its origin (+0x44..+0x4c) as the goal (0x203550) and, with node flag 0x80 (+0x2d), its radius (+0x50, 0x1fc2b0); the cached path 0x95f704 cleared
void GScr_SetActorGoalNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002FFE40 push ebp
    c.ebp = c.esp;  // 002FFE41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002FFE43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 002FFE46 sub esp, 0x18
    c.ecx = R32(c.ebp + 0x8u);  // 002FFE49 mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 002FFE4C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FFE4E and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002FFE58 push esi
    Push(c, c.edi);  // 002FFE59 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002FFF0A;  // 002FFE5A jnl 0x002FFF0A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FFE60 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FFE67 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FFF0A;  // 002FFE6C jnz 0x002FFF0A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FFE72 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FFF0A;  // 002FFE7B jz 0x002FFF0A
    c.edi = R32(c.eax + 0x244u);  // 002FFE81 mov edi, [eax+0x244]
    if (c.edi == 0) goto loc_002FFF0A;  // 002FFE89 jz 0x002FFF0A
    c.eax = R32(c.ebp + 0xCu);  // 002FFE8B mov eax, [ebp+0x0C]
    c.eax = R32(c.eax);  // 002FFE8E mov eax, [eax]
    if (c.eax == 0) goto loc_002FFF0A;  // 002FFE92 jz 0x002FFF0A
    if (c.eax == 0xFFFFFFFFu) goto loc_002FFF0A;  // 002FFE97 jz 0x002FFF0A
    c.edx = R32(0x95F4F4u);  // 002FFE99 mov edx, [0x0095F4F4]
    W16(c.esp + 0xEu, uint16_t((c.eax & 0xFFFF)));  // 002FFE9F mov word ptr [esp+0x0E], ax
    c.eax = c.esp + 0xEu;  // 002FFEA4 lea eax, [esp+0x0E]
    CallAt(c, 0x000145D0, 0x002FFEAD);  // 002FFEA8 call 0x000145D0
    c.esi = c.eax;  // 002FFEAD mov esi, eax
    if (c.esi == 0) goto loc_002FFF0A;  // 002FFEB1 jz 0x002FFF0A
    LoadSS(c, 1, R32(c.esi + 0x4Cu));  // 002FFEB3 movss xmm1, dword ptr [esi+0x4C]
    LoadSS(c, 0, R32(c.esi + 0x44u));  // 002FFEB8 movss xmm0, dword ptr [esi+0x44]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002FFEBD movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esi + 0x48u));  // 002FFEC3 movss xmm1, dword ptr [esi+0x48]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002FFEC8 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002FFECE movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002FFED4 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002FFEDA movaps xmm0, [esp+0x10]
    Push(c, c.edi);  // 002FFEDF push edi
    c.ecx = c.esp + 0x14u;  // 002FFEE0 lea ecx, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002FFEE4 movaps [esp+0x14], xmm0
    CallAt(c, 0x00203550, 0x002FFEEE);  // 002FFEE9 call 0x00203550
    if ((uint32_t(R8(c.esi + 0x2Du)) & 0x80u) != 0) {  // 002FFEF2 jz 0x002FFF00
        LoadSS(c, 0, R32(c.esi + 0x50u));  // 002FFEF4 movss xmm0, dword ptr [esi+0x50]
        c.eax = c.edi;  // 002FFEF9 mov eax, edi
        CallAt(c, 0x001FC2B0, 0x002FFF00);  // 002FFEFB call 0x001FC2B0
    }
    W32(0x95F704u, 0x0u);  // 002FFF00 mov dword ptr [0x0095F704], 0x00
loc_002FFF0A:
    c.edi = Pop(c);  // 002FFF0A pop edi
    c.esi = Pop(c);  // 002FFF0B pop esi
    c.esp = c.ebp;  // 002FFF0C mov esp, ebp
    c.ebp = Pop(c);  // 002FFF0E pop ebp
    return Ret(c);  // 002FFF0F ret
}

// GScr_SetActorGoalPos: an entity handle's actor (+0x244) given the point in the second argument as its goal (0x203550); the cached path 0x95f704 cleared
void GScr_SetActorGoalPos(X86Context& c) {
    Push(c, c.ebp);  // 002FFF10 push ebp
    c.ebp = c.esp;  // 002FFF11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002FFF13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 002FFF16 sub esp, 0x10
    c.ecx = R32(c.ebp + 0x8u);  // 002FFF19 mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 002FFF1C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FFF1E and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FFF92;  // 002FFF28 jnl 0x002FFF92
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FFF2A mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FFF31 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FFF92;  // 002FFF36 jnz 0x002FFF92
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FFF38 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FFF92;  // 002FFF41 jz 0x002FFF92
    c.ecx = R32(c.eax + 0x244u);  // 002FFF43 mov ecx, [eax+0x244]
    if (c.ecx == 0) goto loc_002FFF92;  // 002FFF4B jz 0x002FFF92
    c.eax = R32(c.ebp + 0xCu);  // 002FFF4D mov eax, [ebp+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 002FFF50 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax));  // 002FFF55 movss xmm0, dword ptr [eax]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 002FFF59 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002FFF5F movss xmm1, dword ptr [eax+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FFF64 movss [esp+0x0C], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002FFF6A movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 002FFF70 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002FFF75 movaps xmm0, [esp]
    Push(c, c.ecx);  // 002FFF79 push ecx
    c.ecx = c.esp + 0x4u;  // 002FFF7A lea ecx, [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002FFF7E movaps [esp+0x04], xmm0
    CallAt(c, 0x00203550, 0x002FFF88);  // 002FFF83 call 0x00203550
    W32(0x95F704u, 0x0u);  // 002FFF88 mov dword ptr [0x0095F704], 0x00
loc_002FFF92:
    c.esp = c.ebp;  // 002FFF92 mov esp, ebp
    c.ebp = Pop(c);  // 002FFF94 pop ebp
    return Ret(c);  // 002FFF95 ret
}

// GScr_HudElemMoveOverTime: an entity handle whose class (+0x260) is one of the three hud classes (0x97a784..0x97a78c; else an error 0x2a93d0), unless its +0x2a4 bit 0x10 is set: 0x302740 called with the point in the second argument and the three arguments after it
void GScr_HudElemMoveOverTime(X86Context& c) {
    Push(c, c.ebp);  // 00302C90 push ebp
    c.ebp = c.esp;  // 00302C91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00302C93 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00302C96 sub esp, 0x10
    c.ecx = R32(c.ebp + 0x8u);  // 00302C99 mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 00302C9C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00302C9E and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00302D53;  // 00302CA8 jnl 0x00302D53
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302CAE mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00302CB5 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00302D53;  // 00302CBA jnz 0x00302D53
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00302CC0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00302D53;  // 00302CC9 jz 0x00302D53
    c.ecx = R32(c.eax + 0x260u);  // 00302CCF mov ecx, [eax+0x260]
    if (c.ecx == R32(0x97A784u)) goto loc_00302CFE;  // 00302CDB jz 0x00302CFE
    if (c.ecx == R32(0x97A788u)) goto loc_00302CFE;  // 00302CE3 jz 0x00302CFE
    if (c.ecx == R32(0x97A78Cu)) goto loc_00302CFE;  // 00302CEB jz 0x00302CFE
    Push(c, 0x831E60u);  // 00302CED push 0x831E60
    CallAt(c, 0x002A93D0, 0x00302CF7);  // 00302CF2 call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 00302CF7 add esp, 0x04
    c.esp = c.ebp;  // 00302CFA mov esp, ebp
    c.ebp = Pop(c);  // 00302CFC pop ebp
    return Ret(c);  // 00302CFD ret
loc_00302CFE:
    if ((uint32_t(R8(c.eax + 0x2A4u)) & 0x10u) != 0) goto loc_00302D53;  // 00302D05 jnz 0x00302D53
    c.ecx = R32(c.ebp + 0xCu);  // 00302D07 mov ecx, [ebp+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 00302D0A movss xmm1, dword ptr [ecx+0x08]
    LoadSS(c, 0, R32(c.ecx));  // 00302D0F movss xmm0, dword ptr [ecx]
    c.edx = R32(c.ebp + 0x14u);  // 00302D13 mov edx, [ebp+0x14]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00302D16 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00302D1C movss xmm1, dword ptr [ecx+0x04]
    c.ecx = R32(c.ebp + 0x18u);  // 00302D21 mov ecx, [ebp+0x18]
    Push(c, c.ecx);  // 00302D24 push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 00302D25 mov ecx, [ebp+0x10]
    Push(c, c.edx);  // 00302D28 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00302D29 movss [esp+0x14], xmm0
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00302D2F movss [esp+0x0C], xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00302D35 movss [esp+0x08], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00302D3B movaps xmm0, [esp+0x08]
    Push(c, c.ecx);  // 00302D40 push ecx
    c.edx = c.esp + 0xCu;  // 00302D41 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00302D45 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00302D46 movaps [esp+0x10], xmm0
    CallAt(c, 0x00302740, 0x00302D50);  // 00302D4B call 0x00302740
    c.esp = c.esp + 0x10u;  // 00302D50 add esp, 0x10
loc_00302D53:
    c.esp = c.ebp;  // 00302D53 mov esp, ebp
    c.ebp = Pop(c);  // 00302D55 pop ebp
    return Ret(c);  // 00302D56 ret
}

// GScr_HudElemScaleOverTime: an entity handle whose class (+0x260) is one of the three hud classes (0x97a784..0x97a78c; else an error 0x2a93d0), unless its +0x2a4 bit 0x10 is set: 0x302870 called with the point in the second argument and the three arguments after it
void GScr_HudElemScaleOverTime(X86Context& c) {
    Push(c, c.ebp);  // 00302EE0 push ebp
    c.ebp = c.esp;  // 00302EE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00302EE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00302EE6 sub esp, 0x10
    c.ecx = R32(c.ebp + 0x8u);  // 00302EE9 mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 00302EEC mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00302EEE and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00302FA3;  // 00302EF8 jnl 0x00302FA3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302EFE mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00302F05 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00302FA3;  // 00302F0A jnz 0x00302FA3
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00302F10 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00302FA3;  // 00302F19 jz 0x00302FA3
    c.ecx = R32(c.eax + 0x260u);  // 00302F1F mov ecx, [eax+0x260]
    if (c.ecx == R32(0x97A784u)) goto loc_00302F4E;  // 00302F2B jz 0x00302F4E
    if (c.ecx == R32(0x97A788u)) goto loc_00302F4E;  // 00302F33 jz 0x00302F4E
    if (c.ecx == R32(0x97A78Cu)) goto loc_00302F4E;  // 00302F3B jz 0x00302F4E
    Push(c, 0x831E60u);  // 00302F3D push 0x831E60
    CallAt(c, 0x002A93D0, 0x00302F47);  // 00302F42 call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 00302F47 add esp, 0x04
    c.esp = c.ebp;  // 00302F4A mov esp, ebp
    c.ebp = Pop(c);  // 00302F4C pop ebp
    return Ret(c);  // 00302F4D ret
loc_00302F4E:
    if ((uint32_t(R8(c.eax + 0x2A4u)) & 0x10u) != 0) goto loc_00302FA3;  // 00302F55 jnz 0x00302FA3
    c.ecx = R32(c.ebp + 0xCu);  // 00302F57 mov ecx, [ebp+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 00302F5A movss xmm1, dword ptr [ecx+0x08]
    LoadSS(c, 0, R32(c.ecx));  // 00302F5F movss xmm0, dword ptr [ecx]
    c.edx = R32(c.ebp + 0x14u);  // 00302F63 mov edx, [ebp+0x14]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00302F66 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00302F6C movss xmm1, dword ptr [ecx+0x04]
    c.ecx = R32(c.ebp + 0x18u);  // 00302F71 mov ecx, [ebp+0x18]
    Push(c, c.ecx);  // 00302F74 push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 00302F75 mov ecx, [ebp+0x10]
    Push(c, c.edx);  // 00302F78 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00302F79 movss [esp+0x14], xmm0
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00302F7F movss [esp+0x0C], xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00302F85 movss [esp+0x08], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00302F8B movaps xmm0, [esp+0x08]
    Push(c, c.ecx);  // 00302F90 push ecx
    c.edx = c.esp + 0xCu;  // 00302F91 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00302F95 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00302F96 movaps [esp+0x10], xmm0
    CallAt(c, 0x00302870, 0x00302FA0);  // 00302F9B call 0x00302870
    c.esp = c.esp + 0x10u;  // 00302FA0 add esp, 0x10
loc_00302FA3:
    c.esp = c.ebp;  // 00302FA3 mov esp, ebp
    c.ebp = Pop(c);  // 00302FA5 pop ebp
    return Ret(c);  // 00302FA6 ret
}

// GScr_GetNodeTypeAt: the node nearest the point in the three arguments (0x23cc80): its entry in the current level's node table (0x95f640, 0 when out of range) and that entry's +0x2c block's +0x24 returned; for none (-1), 0x28e550 with the +0x34 of 0x95f638
void GScr_GetNodeTypeAt(X86Context& c) {
    Push(c, c.ebp);  // 002FF500 push ebp
    c.ebp = c.esp;  // 002FF501 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002FF503 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 002FF506 sub esp, 0x10
    LoadSS(c, 1, R32(c.ebp + 0x10u));  // 002FF509 movss xmm1, dword ptr [ebp+0x10]
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 002FF50E movss xmm0, dword ptr [ebp+0x08]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 002FF513 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.ebp + 0xCu));  // 002FF519 movss xmm1, dword ptr [ebp+0x0C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FF51E movss [esp+0x0C], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002FF524 movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 002FF52A movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002FF52F movaps xmm0, [esp]
    c.edx = c.esp;  // 002FF533 lea edx, [esp]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002FF536 movaps [esp], xmm0
    CallAt(c, 0x0023CC80, 0x002FF53F);  // 002FF53A call 0x0023CC80
    if (c.eax == 0xFFFFFFFFu) {  // 002FF542 jnz 0x002FF557
        c.ecx = R32(0x95F638u);  // 002FF544 mov ecx, [0x0095F638]
        c.eax = R32(c.ecx + 0x34u);  // 002FF54A mov eax, [ecx+0x34]
        Push(c, c.eax);  // 002FF54D push eax
        CallAt(c, 0x0028E550, 0x002FF553);  // 002FF54E call 0x0028E550
        c.esp = c.ebp;  // 002FF553 mov esp, ebp
        c.ebp = Pop(c);  // 002FF555 pop ebp
        return Ret(c);  // 002FF556 ret
    }
    c.ecx = R32(0x95F640u);  // 002FF557 mov ecx, [0x0095F640]
    c.edx = R32(c.ecx + 0x1CCu);  // 002FF55D mov edx, [ecx+0x1CC]
    c.ecx = R32(c.ecx + c.edx * 4 + 0x4u);  // 002FF563 mov ecx, [ecx+edx*4+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 002FF567 mov edx, [ecx+0x1C]
    c.ecx = c.ecx + 0x1Cu;  // 002FF56A add ecx, 0x1C
    if (c.eax >= c.edx) {  // 002FF56F jb 0x002FF573
        c.eax = 0u;  // 002FF571 xor eax, eax
    }
    c.ecx = R32(c.ecx + 0x4u);  // 002FF573 mov ecx, [ecx+0x04]
    c.edx = R32(c.ecx + c.eax * 4);  // 002FF576 mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x2Cu);  // 002FF579 mov eax, [edx+0x2C]
    c.eax = R32(c.eax + 0x24u);  // 002FF57C mov eax, [eax+0x24]
    c.esp = c.ebp;  // 002FF57F mov esp, ebp
    c.ebp = Pop(c);  // 002FF581 pop ebp
    return Ret(c);  // 002FF582 ret
}

// HudCompAmmo_UpdateGrenades: the ammo component's grenade count: hidden (+0x18 = 1) unless shown (+4) and the hud is on (0x972610 bit 0x100000 clear, 0x971aa8 set) with a weapon (0x97294c); the count (0x27a240, at most 999) kept at +0x14 and, by the weapon's class name (+0x578: "frag" or "smoke" kinds at 0x82de94 and 0x82de7c), one of its two icons shown (their +0x7c method) and +0x1c set; the count printed with 0x82de78 (0x1ee901) into its text (+0x10, +0x78 method)
void HudCompAmmo_UpdateGrenades(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0032CD60 push ecx
    Push(c, c.ebp);  // 0032CD61 push ebp
    c.ebp = c.ecx;  // 0032CD62 mov ebp, ecx
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x4u)));  // 0032CD64 mov al, byte ptr [ebp+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_0032CE59;  // 0032CD69 jz 0x0032CE59
    if ((R32(0x972610u) & 0x100000u) != 0) goto loc_0032CE69;  // 0032CD79 jnz 0x0032CE69
    c.eax = R32(0x971AA8u);  // 0032CD7F mov eax, [0x00971AA8]
    if (c.eax == 0) goto loc_0032CE69;  // 0032CD86 jz 0x0032CE69
    Push(c, c.esi);  // 0032CD8C push esi
    c.esi = uint32_t(int32_t(int8_t(uint32_t(R8(0x97294Cu)))));  // 0032CD8D movsx esi, byte ptr [0x0097294C]
    if (c.esi == 0) {  // 0032CD96 jnz 0x0032CDA2
        c.esi = Pop(c);  // 0032CD98 pop esi
        W8(c.ebp + 0x18u, uint8_t(0x1u));  // 0032CD99 mov byte ptr [ebp+0x18], 0x01
        c.ebp = Pop(c);  // 0032CD9D pop ebp
        c.ecx = Pop(c);  // 0032CD9E pop ecx
        return Ret(c, 0x4);  // 0032CD9F ret 0x04
    }
    CallAt(c, 0x0027A240, 0x0032CDA7);  // 0032CDA2 call 0x0027A240
    ua = c.eax; ub = 0x3E7u;
    W32(c.ebp + 0x14u, c.eax);  // 0032CDAC mov [ebp+0x14], eax
    if (int32_t(ua) > int32_t(ub)) {  // 0032CDAF jle 0x0032CDB8
        W32(c.ebp + 0x14u, 0x3E7u);  // 0032CDB1 mov dword ptr [ebp+0x14], 0x3E7
    }
    c.eax = R32(0x95F4D8u);  // 0032CDB8 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.esi * 4);  // 0032CDBD mov eax, [eax+esi*4]
    c.eax = R32(c.eax + 0x578u);  // 0032CDC0 mov eax, [eax+0x578]
    Push(c, c.edi);  // 0032CDC6 push edi
    c.edi = 0x82DE94u;  // 0032CDC7 mov edi, 0x82DE94
    c.esi = c.eax;  // 0032CDCC mov esi, eax
    c.ecx = 0x13u;  // 0032CDCE mov ecx, 0x13
    c.edx = 0u;  // 0032CDD3 xor edx, edx
    ua = c.edx;
    RepeCmpsb(c, ua);  // 0032CDD5 repe cmpsb
    if (ua == 0) {  // 0032CDD7 jnz 0x0032CDF9
        c.ecx = R32(c.ebp + 0x8u);  // 0032CDD9 mov ecx, [ebp+0x08]
        c.eax = R32(c.ecx);  // 0032CDDC mov eax, [ecx]
        Push(c, 0x3F800000u);  // 0032CDDE push 0x3F800000
        CallAt(c, R32(c.eax + 0x7Cu), 0x0032CDE6);  // 0032CDE3 call [eax+0x7C]
        c.ecx = R32(c.ebp + 0xCu);  // 0032CDE6 mov ecx, [ebp+0x0C]
        c.edx = R32(c.ecx);  // 0032CDE9 mov edx, [ecx]
        Push(c, 0x0u);  // 0032CDEB push 0x00
        CallAt(c, R32(c.edx + 0x7Cu), 0x0032CDF0);  // 0032CDED call [edx+0x7C]
        W32(c.ebp + 0x1Cu, 0x0u);  // 0032CDF0 mov dword ptr [ebp+0x1C], 0x00
        goto loc_0032CE28;  // 0032CDF7 jmp 0x0032CE28
    }
    c.esi = c.eax;  // 0032CDF9 mov esi, eax
    c.edi = 0x82DE7Cu;  // 0032CDFB mov edi, 0x82DE7C
    c.ecx = 0x18u;  // 0032CE00 mov ecx, 0x18
    c.eax = 0u;  // 0032CE05 xor eax, eax
    ua = c.eax;
    RepeCmpsb(c, ua);  // 0032CE07 repe cmpsb
    if (ua != 0) goto loc_0032CE5E;  // 0032CE09 jnz 0x0032CE5E
    c.ecx = R32(c.ebp + 0x8u);  // 0032CE0B mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx);  // 0032CE0E mov edx, [ecx]
    Push(c, c.eax);  // 0032CE10 push eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x0032CE14);  // 0032CE11 call [edx+0x7C]
    c.ecx = R32(c.ebp + 0xCu);  // 0032CE14 mov ecx, [ebp+0x0C]
    c.eax = R32(c.ecx);  // 0032CE17 mov eax, [ecx]
    Push(c, 0x3F800000u);  // 0032CE19 push 0x3F800000
    CallAt(c, R32(c.eax + 0x7Cu), 0x0032CE21);  // 0032CE1E call [eax+0x7C]
    W32(c.ebp + 0x1Cu, 0x1u);  // 0032CE21 mov dword ptr [ebp+0x1C], 0x01
loc_0032CE28:
    c.ecx = R32(c.ebp + 0x14u);  // 0032CE28 mov ecx, [ebp+0x14]
    Push(c, c.ecx);  // 0032CE2B push ecx
    c.edx = c.esp + 0x10u;  // 0032CE2C lea edx, [esp+0x10]
    Push(c, 0x82DE78u);  // 0032CE30 push 0x82DE78
    Push(c, c.edx);  // 0032CE35 push edx
    CallAt(c, 0x001EE901, 0x0032CE3B);  // 0032CE36 call 0x001EE901
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 0032CE3B mov al, byte ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 0032CE3F add esp, 0x0C
    if ((c.eax & 0xFF) != 0) {  // 0032CE44 jz 0x0032CE53
        c.ecx = R32(c.ebp + 0x10u);  // 0032CE46 mov ecx, [ebp+0x10]
        c.eax = R32(c.ecx);  // 0032CE49 mov eax, [ecx]
        c.edx = c.esp + 0xCu;  // 0032CE4B lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0032CE4F push edx
        CallAt(c, R32(c.eax + 0x78u), 0x0032CE53);  // 0032CE50 call [eax+0x78]
    }
    c.edi = Pop(c);  // 0032CE53 pop edi
    W8(c.ebp + 0x18u, uint8_t(0x0u));  // 0032CE54 mov byte ptr [ebp+0x18], 0x00
    c.esi = Pop(c);  // 0032CE58 pop esi
loc_0032CE59:
    c.ebp = Pop(c);  // 0032CE59 pop ebp
    c.ecx = Pop(c);  // 0032CE5A pop ecx
    return Ret(c, 0x4);  // 0032CE5B ret 0x04
loc_0032CE5E:
    c.edi = Pop(c);  // 0032CE5E pop edi
    c.esi = Pop(c);  // 0032CE5F pop esi
    W8(c.ebp + 0x18u, uint8_t(0x1u));  // 0032CE60 mov byte ptr [ebp+0x18], 0x01
    c.ebp = Pop(c);  // 0032CE64 pop ebp
    c.ecx = Pop(c);  // 0032CE65 pop ecx
    return Ret(c, 0x4);  // 0032CE66 ret 0x04
loc_0032CE69:
    W8(c.ebp + 0x18u, uint8_t(0x1u));  // 0032CE69 mov byte ptr [ebp+0x18], 0x01
    c.ebp = Pop(c);  // 0032CE6D pop ebp
    c.ecx = Pop(c);  // 0032CE6E pop ecx
    return Ret(c, 0x4);  // 0032CE6F ret 0x04
}

// HudCompCompass_SetPoints: the compass's points: a count from the value given (+0x3c) and the 4 markers' (+0xc..) shown (1.0) or hidden (0) through their +0x78 method by whether they are within the count, then the needle positions updated
void HudCompCompass_SetPoints(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 003185E0 push ecx
    Push(c, c.esi);  // 003185E1 push esi
    c.esi = c.ecx;  // 003185E2 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 003185E4 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_0031871C;  // 003185E9 jz 0x0031871C
    c.eax = R32(c.esi + 0x8u);  // 003185EF mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_0031871C;  // 003185F4 jz 0x0031871C
    Push(c, c.edi);  // 003185FA push edi
    Push(c, 0x82DD9Cu);  // 003185FB push 0x82DD9C
    c.ecx = c.esp + 0xCu;  // 00318600 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00318609);  // 00318604 call 0x0011EB50
    c.eax = R32(0x95F8C8u);  // 00318609 mov eax, [0x0095F8C8]
    c.edx = R32(0x95F49Cu);  // 0031860E mov edx, [0x0095F49C]
    Push(c, 0x0u);  // 00318614 push 0x00
    Push(c, 0x0u);  // 00318616 push 0x00
    Push(c, 0x0u);  // 00318618 push 0x00
    Push(c, c.eax);  // 0031861A push eax
    c.ecx = c.esp + 0x18u;  // 0031861B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0031861F push ecx
    CallAt(c, R32(c.edx + 0x84u), 0x00318626);  // 00318620 call [edx+0x84]
    c.esp = c.esp + 0x14u;  // 00318626 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00318629 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 0031862D mov edi, eax
    CallAt(c, 0x0011D640, 0x00318634);  // 0031862F call 0x0011D640
    if (c.edi == 0) goto loc_0031871B;  // 00318636 jz 0x0031871B
    c.eax = c.esp + 0x8u;  // 0031863C lea eax, [esp+0x08]
    W32(c.esp + 0x8u, c.edi);  // 00318640 mov [esp+0x08], edi
    CallAt(c, 0x00013860, 0x00318649);  // 00318644 call 0x00013860
    if (c.eax == 0) goto loc_0031871B;  // 0031864B jz 0x0031871B
    c.edx = R32(c.eax + 0x248u);  // 00318651 mov edx, [eax+0x248]
    ua = c.edx;
    W32(c.esp + 0x8u, c.edx);  // 00318659 mov [esp+0x08], edx
    if (ua == 0) goto loc_0031871B;  // 0031865D jz 0x0031871B
    c.eax = uint32_t(R8(c.eax + 0x3u));  // 00318663 movzx eax, byte ptr [eax+0x03]
    c.edi = R32(0x95F4D8u);  // 00318667 mov edi, [0x0095F4D8]
    c.eax = R32(c.edi + c.eax * 4);  // 0031866D mov eax, [edi+eax*4]
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x5DCu)));  // 00318670 cvtsi2ss xmm0, [eax+0x5DC]
    c.ecx = R32(c.esi + 0x3Cu);  // 00318678 mov ecx, [esi+0x3C]
    W32(c.esi + 0x40u, 0xFFFFFFFFu);  // 0031867B mov dword ptr [esi+0x40], 0xFFFFFFFF
    c.eax = R32(c.edx + 0x180u);  // 00318682 mov eax, [edx+0x180]
    ua = c.eax;
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0031868A cvtsi2ss xmm1, ecx
    Push(c, c.ebp);  // 0031868E push ebp
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0031868F divss xmm0, xmm1
    c.ebp = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00318693 cvttss2si ebp, xmm0
    if (int32_t(ua) > 0) {  // 00318697 jle 0x003186A2
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00318699 cdq
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ebp; if (!d) x86_trap(c, 0x31869A, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x31869A, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x31869A, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0031869A idiv ebp
        c.ecx = c.ecx - c.eax;  // 0031869C sub ecx, eax
        c.ecx = c.ecx - 1u;  // 0031869E dec ecx
        W32(c.esi + 0x40u, c.ecx);  // 0031869F mov [esi+0x40], ecx
    }
    c.eax = R32(c.esi + 0x40u);  // 003186A2 mov eax, [esi+0x40]
    if (int32_t(c.eax) < 0) goto loc_0031871A;  // 003186A7 jl 0x0031871A
    Push(c, c.ebx);  // 003186A9 push ebx
    c.edi = 0u;  // 003186AA xor edi, edi
    c.ebx = c.esi + 0xCu;  // 003186AC lea ebx, [esi+0x0C]
loc_003186B0:
    ua = c.edi; ub = R32(c.esi + 0x40u);  // 003186B0 cmp edi, [esi+0x40]
    if (int32_t(ua) > int32_t(ub)) {  // 003186B3 jle 0x003186C4
        c.ecx = R32(c.ebx);  // 003186B5 mov ecx, [ebx]
        c.edx = R32(c.ecx);  // 003186B7 mov edx, [ecx]
        Push(c, 0x3F800000u);  // 003186B9 push 0x3F800000
        CallAt(c, R32(c.edx + 0x78u), 0x003186C1);  // 003186BE call [edx+0x78]
        ua = c.edi; ub = R32(c.esi + 0x40u);  // 003186C1 cmp edi, [esi+0x40]
    }
    if (int32_t(ua) >= int32_t(ub)) goto loc_003186CF;  // 003186C4 jnl 0x003186CF
    c.ecx = R32(c.ebx);  // 003186C6 mov ecx, [ebx]
    c.eax = R32(c.ecx);  // 003186C8 mov eax, [ecx]
    Push(c, 0x0u);  // 003186CA push 0x00
    CallAt(c, R32(c.eax + 0x78u), 0x003186CF);  // 003186CC call [eax+0x78]
loc_003186CF:
    c.edi = c.edi + 1u;  // 003186CF inc edi
    c.ebx = c.ebx + 0x4u;  // 003186D0 add ebx, 0x04
    if (int32_t(c.edi) < int32_t(0x4u)) goto loc_003186B0;  // 003186D6 jl 0x003186B0
    c.eax = R32(c.esi + 0x40u);  // 003186D8 mov eax, [esi+0x40]
    c.edx = R32(c.esi + 0x3Cu);  // 003186DB mov edx, [esi+0x3C]
    c.ecx = c.eax;  // 003186DE mov ecx, eax
    c.ecx = c.ecx - c.edx;  // 003186E0 sub ecx, edx
    c.edx = R32(c.esp + 0x10u);  // 003186E2 mov edx, [esp+0x10]
    c.edi = R32(c.edx + 0x180u);  // 003186E6 mov edi, [edx+0x180]
    c.ecx = c.ecx + 1u;  // 003186EC inc ecx
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(c.ebp));  // 003186ED imul ecx, ebp
    c.ecx = c.ecx + c.edi;  // 003186F0 add ecx, edi
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 003186F2 cvtsi2ss xmm0, ecx
    c.xmm[1].f[0] = float(int32_t(c.ebp));  // 003186F6 cvtsi2ss xmm1, ebp
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 003186FA divss xmm0, xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 003186FE movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 00318704 mov ecx, [esp+0x10]
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 00318708 movss [esi+0x44], xmm0
    c.eax = R32(c.esi + c.eax * 4 + 0xCu);  // 0031870D mov eax, [esi+eax*4+0x0C]
    c.edx = R32(c.eax);  // 00318711 mov edx, [eax]
    Push(c, c.ecx);  // 00318713 push ecx
    c.ecx = c.eax;  // 00318714 mov ecx, eax
    CallAt(c, R32(c.edx + 0x78u), 0x00318719);  // 00318716 call [edx+0x78]
    c.ebx = Pop(c);  // 00318719 pop ebx
loc_0031871A:
    c.ebp = Pop(c);  // 0031871A pop ebp
loc_0031871B:
    c.edi = Pop(c);  // 0031871B pop edi
loc_0031871C:
    c.esi = Pop(c);  // 0031871C pop esi
    c.ecx = Pop(c);  // 0031871D pop ecx
    return Ret(c, 0x4);  // 0031871E ret 0x04
}

// GScr_GetAnimLength: the length of an anim (the second argument's 16-bit index into the entity's tree at +0x254, built with 0x2c4a00 from 0x987a90 for an actor's tree when missing) from the anim table 0x965d00 (0x30 bytes each), 0 for no anim or the constant at 0x83eafc for a bad entity handle, on the x87 stack
void GScr_GetAnimLength(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00301860 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00301864 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301866 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030188B;  // 00301870 jnl 0x0030188B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301872 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00301879 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030188B;  // 0030187E jnz 0x0030188B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00301880 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_00301892;  // 00301889 jnz 0x00301892
loc_0030188B:
    x87_push(c, double(F(0x83EAFCu)));  // 0030188B fld [0x0083EAFC]
    return Ret(c);  // 00301891 ret
loc_00301892:
    c.ecx = uint32_t(R8(c.eax));  // 00301892 movzx ecx, byte ptr [eax]
    ua = c.ecx; ub = 0xBu;
    c.ecx = c.ecx - 0xBu;  // 00301895 sub ecx, 0x0B
    if (ua == ub) {  // 00301898 jnz 0x003018C8
        Push(c, c.esi);  // 0030189A push esi
        c.esi = R32(c.eax + 0x240u);  // 0030189B mov esi, [eax+0x240]
        c.eax = R32(c.esi);  // 003018A1 mov eax, [esi]
        c.ecx = R32(c.eax + 0x254u);  // 003018A3 mov ecx, [eax+0x254]
        if (c.ecx == 0) {  // 003018AB jnz 0x003018C5
            c.ecx = R32(0x987A90u);  // 003018AD mov ecx, [0x00987A90]
            Push(c, c.ecx);  // 003018B3 push ecx
            Push(c, c.eax);  // 003018B4 push eax
            CallAt(c, 0x002C4A00, 0x003018BA);  // 003018B5 call 0x002C4A00
            c.edx = R32(c.esi);  // 003018BA mov edx, [esi]
            c.esp = c.esp + 0x8u;  // 003018BC add esp, 0x08
            W32(c.edx + 0x254u, c.eax);  // 003018BF mov [edx+0x254], eax
        }
        c.eax = R32(c.esi);  // 003018C5 mov eax, [esi]
        c.esi = Pop(c);  // 003018C7 pop esi
    }
    c.ecx = uint32_t(R16(c.esp + 0x8u));  // 003018C8 movzx ecx, word ptr [esp+0x08]
    c.eax = R32(c.eax + 0x254u);  // 003018CD mov eax, [eax+0x254]
    SetLow16(c.eax, uint32_t(R16(c.eax + c.ecx * 2 + 0x18u)));  // 003018D3 mov ax, word ptr [eax+ecx*2+0x18]
    if ((c.eax & 0xFFFF) != 0) {  // 003018DB jz 0x003018F9
        c.eax = (c.eax & 0xFFFF);  // 003018DD movzx eax, ax
        c.ecx = c.eax + c.eax * 2;  // 003018E0 lea ecx, [eax+eax*2]
        c.ecx = c.ecx << 4u;  // 003018E3 shl ecx, 0x04
        LoadSS(c, 0, R32(c.ecx + 0x965D00u));  // 003018E6 movss xmm0, dword ptr [ecx+0x965D00]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003018EE movss [esp+0x04], xmm0
        x87_push(c, double(F(c.esp + 0x4u)));  // 003018F4 fld [esp+0x04]
        return Ret(c);  // 003018F8 ret
    }
    c.xmm[0] = X86Xmm{};  // 003018F9 xorps xmm0, xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003018FC movss [esp+0x04], xmm0
    x87_push(c, double(F(c.esp + 0x4u)));  // 00301902 fld [esp+0x04]
    return Ret(c);  // 00301906 ret
}

// GScr_GetActorSpeed: an entity handle's actor's speed on the x87 stack: through 0x2a1830 and 0x2974a0 of its +0x154 with its moving velocity (+0x75c, +0x760, when it has a target +0x740) or its own velocity (+0x2a0) when that is above the constant at 0x83eb20 squared, else 0; the constant at 0x83eafc for a bad handle
void GScr_GetActorSpeed(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FFD40 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FFD44 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FFD46 and eax, 0xFFF
    c.esp = c.esp - 0x8u;  // 002FFD4B sub esp, 0x08
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FFD78;  // 002FFD53 jnl 0x002FFD78
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FFD55 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FFD5C shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FFD78;  // 002FFD61 jnz 0x002FFD78
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FFD63 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FFD78;  // 002FFD6C jz 0x002FFD78
    c.eax = R32(c.eax + 0x240u);  // 002FFD6E mov eax, [eax+0x240]
    if (c.eax != 0) goto loc_002FFD82;  // 002FFD76 jnz 0x002FFD82
loc_002FFD78:
    x87_push(c, double(F(0x83EAFCu)));  // 002FFD78 fld [0x0083EAFC]
    c.esp = c.esp + 0x8u;  // 002FFD7E add esp, 0x08
    return Ret(c);  // 002FFD81 ret
loc_002FFD82:
    if (int16_t(uint32_t(R16(c.eax + 0x740u))) > int16_t(0x0u)) {  // 002FFD8A jle 0x002FFDB6
        LoadSS(c, 0, R32(c.eax + 0x75Cu));  // 002FFD8C movss xmm0, dword ptr [eax+0x75C]
        W32(c.esp, c.xmm[0].u[0]);  // 002FFD94 movss [esp], xmm0
        LoadSS(c, 0, R32(c.eax + 0x760u));  // 002FFD99 movss xmm0, dword ptr [eax+0x760]
        c.eax = R32(c.eax);  // 002FFDA1 mov eax, [eax]
        c.ecx = R32(c.eax + 0x154u);  // 002FFDA3 mov ecx, [eax+0x154]
        Push(c, c.ecx);  // 002FFDA9 push ecx
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002FFDAA movss [esp+0x08], xmm0
        c.ecx = c.esp + 0x4u;  // 002FFDB0 lea ecx, [esp+0x04]
        goto loc_002FFE03;  // 002FFDB4 jmp 0x002FFE03
    }
    LoadSS(c, 2, R32(c.eax + 0x2A0u));  // 002FFDB6 movss xmm2, dword ptr [eax+0x2A0]
    LoadSS(c, 1, R32(c.eax + 0x2A4u));  // 002FFDBE movss xmm1, dword ptr [eax+0x2A4]
    LoadSS(c, 0, R32(c.eax + 0x2A8u));  // 002FFDC6 movss xmm0, dword ptr [eax+0x2A8]
    c.ecx = c.eax + 0x2A0u;  // 002FFDCE lea ecx, [eax+0x2A0]
    c.xmm[3] = c.xmm[2];  // 002FFDD4 movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002FFDD7 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002FFDDB movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002FFDDE mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002FFDE2 movaps xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 002FFDE5 addss xmm3, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002FFDE9 mulss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 002FFDED addss xmm3, xmm1
    if (!(c.xmm[3].f[0] > F(0x83EB20u))) goto loc_002FFE24;  // 002FFDF8 jbe 0x002FFE24
    c.edx = R32(c.eax);  // 002FFDFA mov edx, [eax]
    c.eax = R32(c.edx + 0x154u);  // 002FFDFC mov eax, [edx+0x154]
    Push(c, c.eax);  // 002FFE02 push eax
loc_002FFE03:
    CallAt(c, 0x002A1830, 0x002FFE08);  // 002FFE03 call 0x002A1830
    Push(c, c.ecx);  // 002FFE08 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 002FFE09 movss [esp], xmm0
    CallAt(c, 0x002974A0, 0x002FFE13);  // 002FFE0E call 0x002974A0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002FFE13 movss [esp+0x14], xmm0
    x87_push(c, double(F(c.esp + 0x14u)));  // 002FFE19 fld [esp+0x14]
    c.esp = c.esp + 0x8u;  // 002FFE1D add esp, 0x08
    c.esp = c.esp + 0x8u;  // 002FFE20 add esp, 0x08
    return Ret(c);  // 002FFE23 ret
loc_002FFE24:
    c.xmm[0] = X86Xmm{};  // 002FFE24 xorps xmm0, xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FFE27 movss [esp+0x0C], xmm0
    x87_push(c, double(F(c.esp + 0xCu)));  // 002FFE2D fld [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 002FFE31 add esp, 0x08
    return Ret(c);  // 002FFE34 ret
}

// Anim_SetBlendWeights: an object's blend weights: the time given (0 when it equals [0x922eac] as an unordered compare says) and the two named values 0xccee5c1 and 0xfeddbea of the object's anim info (0x11db20, 0x11db70, created with 0x11ea10 when missing), each set unless it already holds 0x1c6ce
void Anim_SetBlendWeights(X86Context& c) {
    Push(c, c.ecx);  // 001ABB70 push ecx
    c.eax = R32(c.esp + 0x10u);  // 001ABB71 mov eax, [esp+0x10]
    W32(c.esp, c.eax);  // 001ABB75 mov [esp], eax
    LoadSS(c, 0, R32(c.esp));  // 001ABB78 movss xmm0, dword ptr [esp]
    UcomissLahf(c, c.xmm[0].f[0], F(0x922EACu));  // 001ABB7D ucomiss xmm0, [0x00922EAC] / 001ABB84 lahf
    Push(c, c.esi);  // 001ABB88 push esi
    Push(c, c.edi);  // 001ABB89 push edi
    if (((c.eax >> 8) & 0x44u) != 0x40u) goto loc_001ABB95;  // 001ABB85 test ah, 0x44 / 001ABB8A jp 0x001ABB95
    c.xmm[0] = X86Xmm{};  // 001ABB8C xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001ABB8F movss [esp+0x18], xmm0
loc_001ABB95:
    c.edi = R32(c.esp + 0x14u);  // 001ABB95 mov edi, [esp+0x14]
    Push(c, c.edi);  // 001ABB99 push edi
    CallAt(c, 0x0011DB20, 0x001ABB9F);  // 001ABB9A call 0x0011DB20
    c.esi = c.eax;  // 001ABB9F mov esi, eax
    c.esp = c.esp + 0x4u;  // 001ABBA1 add esp, 0x04
    if (c.esi == 0) {  // 001ABBA6 jnz 0x001ABBAD
        c.esi = 0x922E94u;  // 001ABBA8 mov esi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001ABBAD push 0xCCEE5C1
    c.ecx = c.esi;  // 001ABBB2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001ABBB9);  // 001ABBB4 call 0x0011DB70
    if (c.eax == 0) {  // 001ABBBB jnz 0x001ABBCF
        c.eax = R32(0x922EB4u);  // 001ABBBD mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001ABBC2 push eax
        Push(c, 0xCCEE5C1u);  // 001ABBC3 push 0xCCEE5C1
        c.ecx = c.esi;  // 001ABBC8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001ABBCF);  // 001ABBCA call 0x0011EA10
    }
    if (R32(c.eax) == 0x1C6CEu) goto loc_001ABC63;  // 001ABBD5 jz 0x001ABC63
    Push(c, c.edi);  // 001ABBDB push edi
    CallAt(c, 0x0011DB20, 0x001ABBE1);  // 001ABBDC call 0x0011DB20
    c.esi = c.eax;  // 001ABBE1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001ABBE3 add esp, 0x04
    if (c.esi == 0) {  // 001ABBE8 jnz 0x001ABBEF
        c.esi = 0x922E94u;  // 001ABBEA mov esi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001ABBEF push 0xFEDDBEA
    c.ecx = c.esi;  // 001ABBF4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001ABBFB);  // 001ABBF6 call 0x0011DB70
    if (c.eax == 0) {  // 001ABBFD jnz 0x001ABC11
        c.eax = R32(0x922EC0u);  // 001ABBFF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001ABC04 push eax
        Push(c, 0xFEDDBEAu);  // 001ABC05 push 0xFEDDBEA
        c.ecx = c.esi;  // 001ABC0A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001ABC11);  // 001ABC0C call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 001ABC11 mov esi, [eax]
    Push(c, c.edi);  // 001ABC13 push edi
    CallAt(c, R32(0x922D30u), 0x001ABC1A);  // 001ABC14 call [0x00922D30]
    c.esp = c.esp + 0x4u;  // 001ABC1A add esp, 0x04
    if (c.eax == 0x36B1A5u) {  // 001ABC22 jnz 0x001ABC28
        c.eax = 0u;  // 001ABC24 xor eax, eax
        goto loc_001ABC3E;  // 001ABC26 jmp 0x001ABC3E
    }
    Push(c, c.ecx);  // 001ABC28 push ecx
    c.eax = c.esp;  // 001ABC29 mov eax, esp
    c.ecx = c.esp + 0x18u;  // 001ABC2B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 001ABC2F push ecx
    W32(c.eax, c.edi);  // 001ABC30 mov [eax], edi
    CallAt(c, 0x001A11C0, 0x001ABC37);  // 001ABC32 call 0x001A11C0
    c.eax = R32(c.esp + 0x1Cu);  // 001ABC37 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 001ABC3B add esp, 0x08
loc_001ABC3E:
    c.edx = R32(c.esp + 0x18u);  // 001ABC3E mov edx, [esp+0x18]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001ABC42 cvtsi2ss xmm0, eax
    W32(c.esp + 0x18u, c.edx);  // 001ABC46 mov [esp+0x18], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);  // 001ABC4A mulss xmm0, [esp+0x18]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001ABC50 cvttss2si eax, xmm0
    if (int32_t(c.esi) > int32_t(c.eax)) goto loc_001ABC63;  // 001ABC56 jnle 0x001ABC63
    c.eax = R32(c.esp + 0x10u);  // 001ABC58 mov eax, [esp+0x10]
    W8(c.eax, uint8_t(0x1u));  // 001ABC5C mov byte ptr [eax], 0x01
    c.edi = Pop(c);  // 001ABC5F pop edi
    c.esi = Pop(c);  // 001ABC60 pop esi
    c.ecx = Pop(c);  // 001ABC61 pop ecx
    return Ret(c);  // 001ABC62 ret
loc_001ABC63:
    c.eax = R32(c.esp + 0x10u);  // 001ABC63 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 001ABC67 pop edi
    W8(c.eax, uint8_t(0x0u));  // 001ABC68 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001ABC6B pop esi
    c.ecx = Pop(c);  // 001ABC6C pop ecx
    return Ret(c);  // 001ABC6D ret
}

// GScr_EntityGiveWeapon: an entity handle's client (+0x240) given the weapon the name in the second argument names (0x292fe0, 0x2acb00), refused for names over 99999 characters (0x441c0 with 0x832430); its slot and the weapon's fire time compared with the client's (+0x140) and the weapon's ammo set
void GScr_EntityGiveWeapon(X86Context& c) {
    float fa = 0, fb = 0;
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 00306B60 sub esp, 0x0C
    Push(c, c.esi);  // 00306B63 push esi
    c.esi = R32(c.esp + 0x18u);  // 00306B64 mov esi, [esp+0x18]
    c.eax = R32(c.esi);  // 00306B68 mov eax, [esi]
    if (c.eax == 0) goto loc_00306B8F;  // 00306B6C jz 0x00306B8F
    c.eax = c.eax + 0x6u;  // 00306B6E add eax, 0x06
    if (c.eax == 0) goto loc_00306B8F;  // 00306B71 jz 0x00306B8F
    Push(c, 0x1869Fu);  // 00306B73 push 0x1869F
    Push(c, 0x832430u);  // 00306B78 push 0x832430
    Push(c, c.eax);  // 00306B7D push eax
    CallAt(c, 0x000441C0, 0x00306B83);  // 00306B7E call 0x000441C0
    c.esp = c.esp + 0xCu;  // 00306B83 add esp, 0x0C
    if (c.eax != 0) goto loc_00306B8F;  // 00306B88 jnz 0x00306B8F
    c.esi = Pop(c);  // 00306B8A pop esi
    c.esp = c.esp + 0xCu;  // 00306B8B add esp, 0x0C
    return Ret(c);  // 00306B8E ret
loc_00306B8F:
    c.ecx = R32(c.esp + 0x14u);  // 00306B8F mov ecx, [esp+0x14]
    c.eax = c.ecx;  // 00306B93 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00306B95 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 00306B9F push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_00306BC5;  // 00306BA0 jnl 0x00306BC5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00306BA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00306BA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00306BC5;  // 00306BAE jnz 0x00306BC5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00306BB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00306BC5;  // 00306BB9 jz 0x00306BC5
    c.ebx = R32(c.eax + 0x240u);  // 00306BBB mov ebx, [eax+0x240]
    if (c.ebx != 0) goto loc_00306BCD;  // 00306BC3 jnz 0x00306BCD
loc_00306BC5:
    c.ebx = Pop(c);  // 00306BC5 pop ebx
    c.eax = 0u;  // 00306BC6 xor eax, eax
    c.esi = Pop(c);  // 00306BC8 pop esi
    c.esp = c.esp + 0xCu;  // 00306BC9 add esp, 0x0C
    return Ret(c);  // 00306BCC ret
loc_00306BCD:
    Push(c, c.edi);  // 00306BCD push edi
    c.edi = R32(c.esi);  // 00306BCE mov edi, [esi]
    if (c.edi == 0) goto loc_00306BEE;  // 00306BD2 jz 0x00306BEE
    c.edx = c.edi + 0x6u;  // 00306BD4 lea edx, [edi+0x06]
    if (c.edx == 0) goto loc_00306BEE;  // 00306BD9 jz 0x00306BEE
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_00306BEE;  // 00306BDE jz 0x00306BEE
    CallAt(c, 0x00292FE0, 0x00306BE5);  // 00306BE0 call 0x00292FE0
    c.esi = c.eax;  // 00306BE5 mov esi, eax
    CallAt(c, 0x002ACB00, 0x00306BEC);  // 00306BE7 call 0x002ACB00
    goto loc_00306BF0;  // 00306BEC jmp 0x00306BF0
loc_00306BEE:
    SetLow8(c.eax, 0u);  // 00306BEE xor al, al
loc_00306BF0:
    c.esi = (c.eax & 0xFF);  // 00306BF0 movzx esi, al
    if (c.esi != 0) goto loc_00306C10;  // 00306BF5 jnz 0x00306C10
    if (c.edi != 0) {  // 00306BF9 jz 0x00306C00
        c.eax = c.edi + 0x6u;  // 00306BFB lea eax, [edi+0x06]
        goto loc_00306C02;  // 00306BFE jmp 0x00306C02
    }
    c.eax = 0u;  // 00306C00 xor eax, eax
loc_00306C02:
    Push(c, c.eax);  // 00306C02 push eax
    Push(c, 0x831E38u);  // 00306C03 push 0x831E38
    CallAt(c, 0x002A93D0, 0x00306C0D);  // 00306C08 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 00306C0D add esp, 0x08
loc_00306C10:
    c.eax = R32(c.esp + 0x24u);  // 00306C10 mov eax, [esp+0x24]
    if (c.eax == R32(0x97A714u)) {  // 00306C1A jnz 0x00306C23
        c.eax = 0x831E28u;  // 00306C1C mov eax, 0x831E28
        goto loc_00306C39;  // 00306C21 jmp 0x00306C39
    }
    c.edi = R32(0x97A774u);  // 00306C23 mov edi, [0x0097A774]
    c.ecx = 0u;  // 00306C29 xor ecx, ecx
    SetLow8(c.ecx, (c.eax != c.edi) ? 1u : 0u);  // 00306C2D setnz cl
    c.ecx = c.ecx - 1u;  // 00306C30 dec ecx
    c.ecx = c.ecx & 0x831E14u;  // 00306C31 and ecx, 0x831E14
    c.eax = c.ecx;  // 00306C37 mov eax, ecx
loc_00306C39:
    c.edi = R32(c.ebx);  // 00306C39 mov edi, [ebx]
    Push(c, c.eax);  // 00306C3B push eax
    Push(c, c.esi);  // 00306C3C push esi
    CallAt(c, 0x00268350, 0x00306C42);  // 00306C3D call 0x00268350
    c.xmm[0] = X86Xmm{};  // 00306C42 xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00306C45 movss xmm1, dword ptr [esp+0x30]
    c.esp = c.esp + 0x8u;  // 00306C4B add esp, 0x08
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];  // 00306C4E ucomiss xmm1, xmm0
    c.edi = c.eax;  // 00306C51 mov edi, eax
    UcomissLahf(c, fa, fb);  // 00306C53 lahf
    if (((c.eax >> 8) & 0x44u) == 0x40u) goto loc_00306D1F;  // 00306C54 test ah, 0x44 / 00306C57 jnp 0x00306D1F
    c.eax = R32(c.ebx);  // 00306C5D mov eax, [ebx]
    LoadSS(c, 1, R32(c.eax + 0x140u));  // 00306C5F movss xmm1, dword ptr [eax+0x140]
    LoadSS(c, 3, R32(c.edi + 0x140u));  // 00306C67 movss xmm3, dword ptr [edi+0x140]
    LoadSS(c, 2, R32(c.eax + 0x144u));  // 00306C6F movss xmm2, dword ptr [eax+0x144]
    LoadSS(c, 0, R32(c.eax + 0xF8u));  // 00306C77 movss xmm0, dword ptr [eax+0xF8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0xE8u);  // 00306C7F subss xmm0, [eax+0xE8]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 00306C87 mulss xmm0, [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x148u);  // 00306C8F addss xmm0, [eax+0x148]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 00306C97 subss xmm3, xmm1
    LoadSS(c, 1, R32(c.edi + 0x144u));  // 00306C9B movss xmm1, dword ptr [edi+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00306CA3 subss xmm1, xmm2
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00306CA7 movss [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.edi + 0x148u));  // 00306CAD movss xmm1, dword ptr [edi+0x148]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00306CB5 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EBA8u);  // 00306CB9 addss xmm1, [0x0083EBA8]
    c.esi = c.esp + 0xCu;  // 00306CC1 lea esi, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 00306CC5 movss [esp+0x0C], xmm3
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00306CCB movss [esp+0x14], xmm1
    CallAt(c, 0x00297770, 0x00306CD6);  // 00306CD1 call 0x00297770
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00306CD6 movss xmm0, dword ptr [esp+0x28]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00306CDC movss xmm1, dword ptr [esp+0x0C]
    c.eax = R32(c.edi + 0x224u);  // 00306CE2 mov eax, [edi+0x224]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00306CE8 mulss xmm1, xmm0
    W32(c.edi + 0x2Cu, c.xmm[1].u[0]);  // 00306CEC movss [edi+0x2C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00306CF1 movss xmm1, dword ptr [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00306CF7 mulss xmm1, xmm0
    W32(c.edi + 0x30u, c.xmm[1].u[0]);  // 00306CFB movss [edi+0x30], xmm1
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00306D00 movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00306D06 mulss xmm1, xmm0
    W32(c.edi + 0x34u, c.xmm[1].u[0]);  // 00306D0A movss [edi+0x34], xmm1
    c.edx = R32(0x98540Cu);  // 00306D0F mov edx, [0x0098540C]
    W32(c.edi + 0x18u, c.edx);  // 00306D15 mov [edi+0x18], edx
    c.edi = Pop(c);  // 00306D18 pop edi
    c.ebx = Pop(c);  // 00306D19 pop ebx
    c.esi = Pop(c);  // 00306D1A pop esi
    c.esp = c.esp + 0xCu;  // 00306D1B add esp, 0x0C
    return Ret(c);  // 00306D1E ret
loc_00306D1F:
    W32(c.edi + 0x34u, c.xmm[0].u[0]);  // 00306D1F movss [edi+0x34], xmm0
    W32(c.edi + 0x30u, c.xmm[0].u[0]);  // 00306D24 movss [edi+0x30], xmm0
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);  // 00306D29 movss [edi+0x2C], xmm0
    c.eax = R32(0x98540Cu);  // 00306D2E mov eax, [0x0098540C]
    W32(c.edi + 0x18u, c.eax);  // 00306D33 mov [edi+0x18], eax
    c.eax = R32(c.edi + 0x224u);  // 00306D36 mov eax, [edi+0x224]
    c.edi = Pop(c);  // 00306D3C pop edi
    c.ebx = Pop(c);  // 00306D3D pop ebx
    c.esi = Pop(c);  // 00306D3E pop esi
    c.esp = c.esp + 0xCu;  // 00306D3F add esp, 0x0C
    return Ret(c);  // 00306D42 ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(001ABB70) { Anim_SetBlendWeights(ctx); }
DECOMP_FUNC(002F72D0) { GScr_SetWeaponClipAmmo(ctx); }
DECOMP_FUNC(002FCF80) { GScr_IsTargetVisibleToTeam(ctx); }
DECOMP_FUNC(002FEFF0) { GScr_GetAnimTime(ctx); }
DECOMP_FUNC(002FF500) { GScr_GetNodeTypeAt(ctx); }
DECOMP_FUNC(002FF680) { GScr_GetEntArrayByTeamMask(ctx); }
DECOMP_FUNC(002FFD40) { GScr_GetActorSpeed(ctx); }
DECOMP_FUNC(002FFE40) { GScr_SetActorGoalNode(ctx); }
DECOMP_FUNC(002FFF10) { GScr_SetActorGoalPos(ctx); }
DECOMP_FUNC(00300630) { GScr_SetObjectiveState(ctx); }
DECOMP_FUNC(00301860) { GScr_GetAnimLength(ctx); }
DECOMP_FUNC(00302C90) { GScr_HudElemMoveOverTime(ctx); }
DECOMP_FUNC(00302EE0) { GScr_HudElemScaleOverTime(ctx); }
DECOMP_FUNC(00306B60) { GScr_EntityGiveWeapon(ctx); }
DECOMP_FUNC(00307460) { GScr_EntityPlayAnimNotify(ctx); }
DECOMP_FUNC(003185E0) { HudCompCompass_SetPoints(ctx); }
DECOMP_FUNC(0032CD60) { HudCompAmmo_UpdateGrenades(ctx); }

// ---- from lahf_large.cpp ----
// Larger free functions with ucomiss/fucomip + lahf + test ah + jp compares: the script mover's trajectory setup,
// the effects system's view, the renderer's scene start, an effects draw, the subtitles, the anim parameter
// defaults and a script box test (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's. x87 arithmetic is the game's own, at its precision (x87_prec), one operation a line.
namespace decomp {
namespace {
using namespace regs;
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

// Anim_FillUnsetFloats: the anim parameters passed: each float equal to the unset value [0x922EAC] replaced by its default from the table at [0x922EE0] + 0x65C on (0x4B2AC0 lookups), then passed on
void Anim_FillUnsetFloats(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 0016FA40 sub esp, 0x1C
    Push(c, c.ebx);  // 0016FA43 push ebx
    Push(c, c.ebp);  // 0016FA44 push ebp
    c.ebp = R32(c.esp + 0x2Cu);  // 0016FA45 mov ebp, [esp+0x2C]
    W32(c.esp + 0x8u, c.ebp);  // 0016FA49 mov [esp+0x08], ebp
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0016FA4D movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0016FA5A lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 0016FA5E push esi
    Push(c, c.edi);  // 0016FA5F push edi
    if (EvenParity(ua & ub)) goto loc_0016FABD;  // 0016FA60 jp 0x0016FABD
    c.ecx = R32(0x922EE0u);  // 0016FA62 mov ecx, [0x00922EE0]
    c.eax = c.esp + 0x4Cu;  // 0016FA68 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0016FA6C push eax
    c.ecx = c.ecx + 0x65Cu;  // 0016FA6D add ecx, 0x65C
    CallAt(c, 0x004B2AC0, 0x0016FA78);  // 0016FA73 call 0x004B2AC0
    c.ecx = R32(c.eax);  // 0016FA78 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 0016FA7A mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0016FA7E movss xmm0, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0016FA8B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0016FA8F jnp 0x0016FAAB
        c.ecx = R32(0x922EE0u);  // 0016FA91 mov ecx, [0x00922EE0]
        c.edx = c.esp + 0x4Cu;  // 0016FA97 lea edx, [esp+0x4C]
        Push(c, c.edx);  // 0016FA9B push edx
        c.ecx = c.ecx + 0x65Cu;  // 0016FA9C add ecx, 0x65C
        CallAt(c, 0x004B2AC0, 0x0016FAA7);  // 0016FAA2 call 0x004B2AC0
        c.ebp = R32(c.eax);  // 0016FAA7 mov ebp, [eax]
        goto loc_0016FABD;  // 0016FAA9 jmp 0x0016FABD
    }
    LoadSS(c, 0, R32(0x83ED04u));  // 0016FAAB movss xmm0, dword ptr [0x0083ED04]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0016FAB3 movss [esp+0x34], xmm0
    c.ebp = R32(c.esp + 0x34u);  // 0016FAB9 mov ebp, [esp+0x34]
loc_0016FABD:
    c.ebx = R32(c.esp + 0x38u);  // 0016FABD mov ebx, [esp+0x38]
    W32(c.esp + 0x34u, c.ebx);  // 0016FAC1 mov [esp+0x34], ebx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0016FAC5 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0016FAD2 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016FB33;  // 0016FAD6 jp 0x0016FB33
    c.ecx = R32(0x922EE0u);  // 0016FAD8 mov ecx, [0x00922EE0]
    c.eax = c.esp + 0x4Cu;  // 0016FADE lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0016FAE2 push eax
    c.ecx = c.ecx + 0x690u;  // 0016FAE3 add ecx, 0x690
    CallAt(c, 0x004B2AC0, 0x0016FAEE);  // 0016FAE9 call 0x004B2AC0
    c.ecx = R32(c.eax);  // 0016FAEE mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0016FAF0 mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0016FAF4 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0016FB01 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0016FB05 jnp 0x0016FB21
        c.ecx = R32(0x922EE0u);  // 0016FB07 mov ecx, [0x00922EE0]
        c.edx = c.esp + 0x4Cu;  // 0016FB0D lea edx, [esp+0x4C]
        Push(c, c.edx);  // 0016FB11 push edx
        c.ecx = c.ecx + 0x690u;  // 0016FB12 add ecx, 0x690
        CallAt(c, 0x004B2AC0, 0x0016FB1D);  // 0016FB18 call 0x004B2AC0
        c.ebx = R32(c.eax);  // 0016FB1D mov ebx, [eax]
        goto loc_0016FB33;  // 0016FB1F jmp 0x0016FB33
    }
    LoadSS(c, 0, R32(0x83F11Cu));  // 0016FB21 movss xmm0, dword ptr [0x0083F11C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0016FB29 movss [esp+0x38], xmm0
    c.ebx = R32(c.esp + 0x38u);  // 0016FB2F mov ebx, [esp+0x38]
loc_0016FB33:
    c.edi = R32(c.esp + 0x3Cu);  // 0016FB33 mov edi, [esp+0x3C]
    W32(c.esp + 0x34u, c.edi);  // 0016FB37 mov [esp+0x34], edi
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0016FB3B movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0016FB48 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016FBA9;  // 0016FB4C jp 0x0016FBA9
    c.ecx = R32(0x922EE0u);  // 0016FB4E mov ecx, [0x00922EE0]
    c.eax = c.esp + 0x4Cu;  // 0016FB54 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0016FB58 push eax
    c.ecx = c.ecx + 0x7A0u;  // 0016FB59 add ecx, 0x7A0
    CallAt(c, 0x004B2AC0, 0x0016FB64);  // 0016FB5F call 0x004B2AC0
    c.ecx = R32(c.eax);  // 0016FB64 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0016FB66 mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0016FB6A movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0016FB77 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0016FB7B jnp 0x0016FB97
        c.ecx = R32(0x922EE0u);  // 0016FB7D mov ecx, [0x00922EE0]
        c.edx = c.esp + 0x4Cu;  // 0016FB83 lea edx, [esp+0x4C]
        Push(c, c.edx);  // 0016FB87 push edx
        c.ecx = c.ecx + 0x7A0u;  // 0016FB88 add ecx, 0x7A0
        CallAt(c, 0x004B2AC0, 0x0016FB93);  // 0016FB8E call 0x004B2AC0
        c.edi = R32(c.eax);  // 0016FB93 mov edi, [eax]
        goto loc_0016FBA9;  // 0016FB95 jmp 0x0016FBA9
    }
    LoadSS(c, 0, R32(0x83EBC4u));  // 0016FB97 movss xmm0, dword ptr [0x0083EBC4]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0016FB9F movss [esp+0x3C], xmm0
    c.edi = R32(c.esp + 0x3Cu);  // 0016FBA5 mov edi, [esp+0x3C]
loc_0016FBA9:
    c.esi = R32(c.esp + 0x30u);  // 0016FBA9 mov esi, [esp+0x30]
    c.eax = c.esp + 0x20u;  // 0016FBAD lea eax, [esp+0x20]
    Push(c, c.esi);  // 0016FBB1 push esi
    Push(c, c.eax);  // 0016FBB2 push eax
    CallAt(c, R32(0x922B20u), 0x0016FBB9);  // 0016FBB3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0016FBB9 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0016FBBB mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0016FBBF mov edx, [eax+0x04]
    Push(c, c.edi);  // 0016FBC2 push edi
    Push(c, c.ebx);  // 0016FBC3 push ebx
    W32(c.esp + 0x28u, c.edx);  // 0016FBC4 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0016FBC8 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 0016FBCB lea ecx, [esp+0x24]
    Push(c, c.ebp);  // 0016FBCF push ebp
    Push(c, c.ecx);  // 0016FBD0 push ecx
    W32(c.esp + 0x34u, c.eax);  // 0016FBD1 mov [esp+0x34], eax
    CallAt(c, R32(0x922428u), 0x0016FBDB);  // 0016FBD5 call [0x00922428]
    c.edx = c.esp + 0x38u;  // 0016FBDB lea edx, [esp+0x38]
    Push(c, c.esi);  // 0016FBDF push esi
    Push(c, c.edx);  // 0016FBE0 push edx
    CallAt(c, R32(0x922B20u), 0x0016FBE7);  // 0016FBE1 call [0x00922B20]
    c.ecx = R32(c.esp + 0x6Cu);  // 0016FBE7 mov ecx, [esp+0x6C]
    c.edx = R32(c.esp + 0x68u);  // 0016FBEB mov edx, [esp+0x68]
    c.esp = c.esp + 0x20u;  // 0016FBEF add esp, 0x20
    Push(c, c.ecx);  // 0016FBF2 push ecx
    c.ecx = R32(c.esp + 0x48u);  // 0016FBF3 mov ecx, [esp+0x48]
    Push(c, c.edx);  // 0016FBF7 push edx
    c.edx = R32(c.esp + 0x48u);  // 0016FBF8 mov edx, [esp+0x48]
    Push(c, c.ecx);  // 0016FBFC push ecx
    Push(c, c.edx);  // 0016FBFD push edx
    c.edx = R32(c.eax);  // 0016FBFE mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 0016FC00 sub esp, 0x0C
    c.ecx = c.esp;  // 0016FC03 mov ecx, esp
    W32(c.ecx, c.edx);  // 0016FC05 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0016FC07 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0016FC0A mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0016FC0D mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0016FC10 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0016FC11 mov [ecx+0x08], eax
    c.eax = c.esp;  // 0016FC14 mov eax, esp
    W32(c.eax, c.esi);  // 0016FC16 mov [eax], esi
    CallAt(c, 0x0016E760, 0x0016FC1D);  // 0016FC18 call 0x0016E760
    c.esp = c.esp + 0x20u;  // 0016FC1D add esp, 0x20
    c.edi = Pop(c);  // 0016FC20 pop edi
    c.esi = Pop(c);  // 0016FC21 pop esi
    c.ebp = Pop(c);  // 0016FC22 pop ebp
    c.ebx = Pop(c);  // 0016FC23 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0016FC24 add esp, 0x1C
    return Ret(c);  // 0016FC27 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(0016FA40) { Anim_FillUnsetFloats(ctx); }

// ---- from lahf_small.cpp ----
// Small free functions with ucomiss/lahf/test ah/jp compares: anim angle helpers, a particle action, script
// builtins and a UI panel scale (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// Fx_VectorAt10IsZero: 1 when the three floats at ecx+0x10, +0x14 and +0x18 are all 0 (ordered compare: a NaN counts as not 0), else 0
void Fx_VectorAt10IsZero(X86Context& c) {
    uint32_t fl = 0;
    c.xmm[0] = X86Xmm{};  // 0009E660 xorps xmm0, xmm0
    fl = LahfOf(c.xmm[0].f[0], F(c.ecx + 0x10u));  // 0009E663 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_0009E687;  // jp (test ah, 0x44)
    fl = LahfOf(c.xmm[0].f[0], F(c.ecx + 0x14u));  // 0009E66D ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_0009E687;  // jp (test ah, 0x44)
    fl = LahfOf(c.xmm[0].f[0], F(c.ecx + 0x18u));  // 0009E677 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_0009E687;  // jp (test ah, 0x44)
    c.eax = 0x1u;  // 0009E681 mov eax, 0x01
    return Ret(c);  // 0009E686 ret
loc_0009E687:
    c.eax = 0u;  // 0009E687 xor eax, eax
    return Ret(c);  // 0009E689 ret
}

// Anim_HasFloat_807116C4: the byte at the first argument: 1 when the object in the second (not -1) has the float named by the hash 0x807116c4 (through [0x922988]) different from the unset value [0x922eac], else 0
void Anim_HasFloat_807116C4(X86Context& c) {
    uint32_t fl = 0;
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x8u);  // 00198BF0 mov eax, [esp+0x08]
    if (c.eax != 0xFFFFFFFFu) {  // 00198BF7 jz 0x00198C2B
        Push(c, 0x807116C4u);  // 00198BF9 push 0x807116C4
        Push(c, c.eax);  // 00198BFE push eax
        CallAt(c, R32(0x922988u), 0x00198C05);  // 00198BFF call [0x00922988]
        x87_push(c, double(F(0x922EACu)));  // 00198C05 fld [0x00922EAC]
        c.esp = c.esp + 0x8u;  // 00198C0B add esp, 0x08
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00198C0E fxch st1
        { double a = ST(c, 0), b = ST(c, 1); fl = LahfOf(a, b); x87_pop(c); }  // 00198C10 fucomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00198C12 fstp st0
        SetHigh8(c.eax, fl);  // lahf
        if (!EvenParity(fl & 0x44u)) goto loc_00198C2B;  // jnp (test ah, 0x44)
        c.eax = 0x1u;  // 00198C1A mov eax, 0x01
        ua = c.eax;
        c.eax = R32(c.esp + 0x4u);  // 00198C21 mov eax, [esp+0x04]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00198C25 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198C28 mov byte ptr [eax], cl
        return Ret(c);  // 00198C2A ret
    }
loc_00198C2B:
    c.eax = 0u;  // 00198C2B xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x4u);  // 00198C2F mov eax, [esp+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00198C33 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198C36 mov byte ptr [eax], cl
    return Ret(c);  // 00198C38 ret
}

// Anim_WrapAngleDegrees: an angle (second argument) truncated to whole degrees mod 360; when the flag byte (third argument) is set, above 180 it has 360 taken off; stored at the first argument (the raw remainder's bits when the flag is 0)
void Anim_WrapAngleDegrees(X86Context& c) {
    uint32_t fl = 0;
    uint32_t ua = 0;
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x8u)));  // 001844A0 cvttss2si eax, [esp+0x08]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001844A6 cdq
    c.ecx = 0x168u;  // 001844A7 mov ecx, 0x168
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1844AC, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1844AC, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1844AC, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001844AC idiv ecx
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 001844AE mov al, byte ptr [esp+0x0C]
    ua = (c.eax & 0xFF);
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 001844B4 cvtsi2ss xmm0, edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 001844B8 movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 001844BE mov ecx, [esp+0x08]
    if (ua == 0) goto loc_0018450A;  // 001844C2 jz 0x0018450A
    W32(c.esp + 0xCu, c.ecx);  // 001844C4 mov [esp+0x0C], ecx
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 001844C8 movss xmm1, dword ptr [esp+0x0C]
    if (c.xmm[1].f[0] > F(0x83EB60u)) {  // 001844D5 jbe 0x001844DE
        c.eax = 0x1u;  // 001844D7 mov eax, 0x01
        goto loc_001844E0;  // 001844DC jmp 0x001844E0
    }
    c.eax = 0u;  // 001844DE xor eax, eax
loc_001844E0:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 001844E0 cvtsi2ss xmm1, eax
    fl = LahfOf(c.xmm[1].f[0], F(0x83EAFCu));  // 001844E4 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    c.eax = R32(c.esp + 0x4u);  // 001844EF mov eax, [esp+0x04]
    if (!EvenParity(fl & 0x44u)) goto loc_0018450E;  // jnp (test ah, 0x44)
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 001844F5 subss xmm0, [0x0083EBCC]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 001844FD movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 00184503 mov edx, [esp+0x08]
    W32(c.eax, c.edx);  // 00184507 mov [eax], edx
    return Ret(c);  // 00184509 ret
loc_0018450A:
    c.eax = R32(c.esp + 0x4u);  // 0018450A mov eax, [esp+0x04]
loc_0018450E:
    W32(c.eax, c.ecx);  // 0018450E mov [eax], ecx
    return Ret(c);  // 00184510 ret
}

// Anim_IsFieldBeyondDistance: the byte at the first argument: 1 when the current object's +0x198 ([0x922efc]) is above the float the object in the second argument gives (through [0x922690]), 500 when that is the unset value [0x922eac]
void Anim_IsFieldBeyondDistance(X86Context& c) {
    uint32_t fl = 0;
    Push(c, c.ecx);  // 0019D3D0 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0019D3D1 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0019D3D5 push eax
    CallAt(c, R32(0x922690u), 0x0019D3DC);  // 0019D3D6 call [0x00922690]
    FstpF(c, c.esp + 0x10u);  // 0019D3DC fstp [esp+0x10]
    c.ecx = R32(c.esp + 0x10u);  // 0019D3E0 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0019D3E4 add esp, 0x04
    W32(c.esp, c.ecx);  // 0019D3E7 mov [esp], ecx
    LoadSS(c, 0, R32(c.esp));  // 0019D3EA movss xmm0, dword ptr [esp]
    fl = LahfOf(c.xmm[0].f[0], F(0x922EACu));  // 0019D3EF ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_0019D40A;  // jp (test ah, 0x44)
    LoadSS(c, 0, R32(0x83EBECu));  // 0019D3FC movss xmm0, dword ptr [0x0083EBEC]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0019D404 movss [esp+0x0C], xmm0
loc_0019D40A:
    c.edx = R32(0x922EFCu);  // 0019D40A mov edx, [0x00922EFC]
    c.eax = R32(c.edx + 0x198u);  // 0019D410 mov eax, [edx+0x198]
    c.ecx = R32(c.esp + 0xCu);  // 0019D416 mov ecx, [esp+0x0C]
    W32(c.esp, c.eax);  // 0019D41A mov [esp], eax
    LoadSS(c, 0, R32(c.esp));  // 0019D41D movss xmm0, dword ptr [esp]
    W32(c.esp + 0xCu, c.ecx);  // 0019D422 mov [esp+0x0C], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0xCu)) {  // 0019D42B jbe 0x0019D434
        c.eax = 0x1u;  // 0019D42D mov eax, 0x01
        goto loc_0019D436;  // 0019D432 jmp 0x0019D436
    }
    c.eax = 0u;  // 0019D434 xor eax, eax
loc_0019D436:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0019D436 cvtsi2ss xmm0, eax
    fl = LahfOf(c.xmm[0].f[0], F(0x83EAFCu));  // 0019D43A ucomiss
    SetHigh8(c.eax, fl);  // lahf
    c.eax = R32(c.esp + 0x8u);  // 0019D445 mov eax, [esp+0x08]
    if (!EvenParity(fl & 0x44u)) goto loc_0019D451;  // jnp (test ah, 0x44)
    SetLow8(c.ecx, 0x1u);  // 0019D44B mov cl, 0x01
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019D44D mov byte ptr [eax], cl
    c.ecx = Pop(c);  // 0019D44F pop ecx
    return Ret(c);  // 0019D450 ret
loc_0019D451:
    SetLow8(c.ecx, 0u);  // 0019D451 xor cl, cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019D453 mov byte ptr [eax], cl
    c.ecx = Pop(c);  // 0019D455 pop ecx
    return Ret(c);  // 0019D456 ret
}

// Anim_SplitAngleIntoAxes: an angle (second argument, mod 360 in whole degrees, above 180 less 360) turned into two values through [0x92223c]; each one's positive part and negated negative part stored in the current object's ([0x922efc]) +0x13c/+0x140 and +0x148/+0x144
void Anim_SplitAngleIntoAxes(X86Context& c) {
    uint32_t fl = 0;
    Push(c, c.ecx);  // 00184520 push ecx
    c.eax = R32(c.esp + 0xCu);  // 00184521 mov eax, [esp+0x0C]
    W32(c.esp + 0xCu, c.eax);  // 00184525 mov [esp+0x0C], eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0xCu)));  // 00184529 cvttss2si eax, [esp+0x0C]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0018452F cdq
    c.ecx = 0x168u;  // 00184530 mov ecx, 0x168
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x184535, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x184535, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x184535, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00184535 idiv ecx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00184537 cvtsi2ss xmm0, edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0018453B movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 00184541 mov edx, [esp+0x0C]
    W32(c.esp, c.edx);  // 00184545 mov [esp], edx
    LoadSS(c, 1, R32(c.esp));  // 00184548 movss xmm1, dword ptr [esp]
    if (c.xmm[1].f[0] > F(0x83EB60u)) {  // 00184554 jbe 0x0018455D
        c.eax = 0x1u;  // 00184556 mov eax, 0x01
        goto loc_0018455F;  // 0018455B jmp 0x0018455F
    }
    c.eax = 0u;  // 0018455D xor eax, eax
loc_0018455F:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0018455F cvtsi2ss xmm1, eax
    fl = LahfOf(c.xmm[1].f[0], F(0x83EAFCu));  // 00184563 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_0018457E;  // jnp (test ah, 0x44)
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 00184570 subss xmm0, [0x0083EBCC]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00184578 movss [esp+0x0C], xmm0
loc_0018457E:
    c.edx = R32(c.esp + 0xCu);  // 0018457E mov edx, [esp+0x0C]
    c.eax = c.esp + 0xCu;  // 00184582 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00184586 push eax
    c.ecx = c.esp + 0x4u;  // 00184587 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0018458B push ecx
    Push(c, c.edx);  // 0018458C push edx
    CallAt(c, R32(0x92223Cu), 0x00184593);  // 0018458D call [0x0092223C]
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00184593 movss xmm1, dword ptr [esp+0x18]
    c.xmm[0] = X86Xmm{};  // 00184599 xorps xmm0, xmm0
    LoadSS(c, 2, R32(0x83EB34u));  // 0018459C movss xmm2, dword ptr [0x0083EB34]
    c.esp = c.esp + 0xCu;  // 001845A4 add esp, 0x0C
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001845AA jbe 0x001845C9
        c.eax = R32(0x922EFCu);  // 001845AC mov eax, [0x00922EFC]
        W32(c.eax + 0x13Cu, c.xmm[1].u[0]);  // 001845B1 movss [eax+0x13C], xmm1
        c.ecx = R32(0x922EFCu);  // 001845B9 mov ecx, [0x00922EFC]
        W32(c.ecx + 0x140u, c.xmm[0].u[0]);  // 001845BF movss [ecx+0x140], xmm0
        goto loc_001845E8;  // 001845C7 jmp 0x001845E8
    }
    c.edx = R32(0x922EFCu);  // 001845C9 mov edx, [0x00922EFC]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 001845CF mulss xmm1, xmm2
    W32(c.edx + 0x140u, c.xmm[1].u[0]);  // 001845D3 movss [edx+0x140], xmm1
    c.eax = R32(0x922EFCu);  // 001845DB mov eax, [0x00922EFC]
    W32(c.eax + 0x13Cu, c.xmm[0].u[0]);  // 001845E0 movss [eax+0x13C], xmm0
loc_001845E8:
    LoadSS(c, 1, R32(c.esp));  // 001845E8 movss xmm1, dword ptr [esp]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001845F0 jbe 0x00184610
        c.ecx = R32(0x922EFCu);  // 001845F2 mov ecx, [0x00922EFC]
        W32(c.ecx + 0x148u, c.xmm[1].u[0]);  // 001845F8 movss [ecx+0x148], xmm1
        c.edx = R32(0x922EFCu);  // 00184600 mov edx, [0x00922EFC]
        W32(c.edx + 0x144u, c.xmm[0].u[0]);  // 00184606 movss [edx+0x144], xmm0
        c.ecx = Pop(c);  // 0018460E pop ecx
        return Ret(c);  // 0018460F ret
    }
    c.eax = R32(0x922EFCu);  // 00184610 mov eax, [0x00922EFC]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00184615 mulss xmm1, xmm2
    W32(c.eax + 0x144u, c.xmm[1].u[0]);  // 00184619 movss [eax+0x144], xmm1
    c.ecx = R32(0x922EFCu);  // 00184621 mov ecx, [0x00922EFC]
    W32(c.ecx + 0x148u, c.xmm[0].u[0]);  // 00184627 movss [ecx+0x148], xmm0
    c.ecx = Pop(c);  // 0018462F pop ecx
    return Ret(c);  // 00184630 ret
}

// Anim_AngleToDirectionHash: an angle (second argument, mod 360 in whole degrees) turned into one of four direction hashes stored at the first argument: below 45 or above 315 0x658b1b4, below 135 0x3798b4, below 225 0x30880b, else 0x7151174
void Anim_AngleToDirectionHash(X86Context& c) {
    uint32_t fl = 0;
    c.eax = R32(c.esp + 0x8u);  // 00184A20 mov eax, [esp+0x08]
    W32(c.esp + 0x8u, c.eax);  // 00184A24 mov [esp+0x08], eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x8u)));  // 00184A28 cvttss2si eax, [esp+0x08]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00184A2E cdq
    c.ecx = 0x168u;  // 00184A2F mov ecx, 0x168
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x184A34, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x184A34, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x184A34, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00184A34 idiv ecx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00184A36 cvtsi2ss xmm0, edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00184A3A movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 00184A40 mov ecx, [esp+0x08]
    LoadSS(c, 0, R32(0x83EF1Cu));  // 00184A44 movss xmm0, dword ptr [0x0083EF1C]
    W32(c.esp + 0x8u, c.ecx);  // 00184A4C mov [esp+0x08], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x8u)) {  // 00184A55 jbe 0x00184A5E
        c.eax = 0x1u;  // 00184A57 mov eax, 0x01
        goto loc_00184A60;  // 00184A5C jmp 0x00184A60
    }
    c.eax = 0u;  // 00184A5E xor eax, eax
loc_00184A60:
    c.xmm[0] = X86Xmm{};  // 00184A60 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00184A63 cvtsi2ss xmm1, eax
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00184A67 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_00184B0C;  // jp (test ah, 0x44)
    W32(c.esp + 0x8u, c.ecx);  // 00184A74 mov [esp+0x08], ecx
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 00184A78 movss xmm1, dword ptr [esp+0x08]
    if (c.xmm[1].f[0] > F(0x83EFACu)) {  // 00184A85 jbe 0x00184A8E
        c.eax = 0x1u;  // 00184A87 mov eax, 0x01
        goto loc_00184A90;  // 00184A8C jmp 0x00184A90
    }
    c.eax = 0u;  // 00184A8E xor eax, eax
loc_00184A90:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00184A90 cvtsi2ss xmm1, eax
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00184A94 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_00184B0C;  // jp (test ah, 0x44)
    LoadSS(c, 1, R32(0x83EF30u));  // 00184A9D movss xmm1, dword ptr [0x0083EF30]
    W32(c.esp + 0x8u, c.ecx);  // 00184AA5 mov [esp+0x08], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x8u)) {  // 00184AAE jbe 0x00184AB7
        c.eax = 0x1u;  // 00184AB0 mov eax, 0x01
        goto loc_00184AB9;  // 00184AB5 jmp 0x00184AB9
    }
    c.eax = 0u;  // 00184AB7 xor eax, eax
loc_00184AB9:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00184AB9 cvtsi2ss xmm1, eax
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00184ABD ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_00184AD1;  // jnp (test ah, 0x44)
    c.eax = R32(c.esp + 0x4u);  // 00184AC6 mov eax, [esp+0x04]
    W32(c.eax, 0x3798B4u);  // 00184ACA mov dword ptr [eax], 0x3798B4
    return Ret(c);  // 00184AD0 ret
loc_00184AD1:
    LoadSS(c, 1, R32(0x83F1D0u));  // 00184AD1 movss xmm1, dword ptr [0x0083F1D0]
    W32(c.esp + 0x8u, c.ecx);  // 00184AD9 mov [esp+0x08], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x8u)) {  // 00184AE2 jbe 0x00184AEB
        c.eax = 0x1u;  // 00184AE4 mov eax, 0x01
        goto loc_00184AED;  // 00184AE9 jmp 0x00184AED
    }
    c.eax = 0u;  // 00184AEB xor eax, eax
loc_00184AED:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00184AED cvtsi2ss xmm1, eax
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00184AF1 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    c.eax = R32(c.esp + 0x4u);  // 00184AF8 mov eax, [esp+0x04]
    if (!EvenParity(fl & 0x44u)) goto loc_00184B05;  // jnp (test ah, 0x44)
    W32(c.eax, 0x30880Bu);  // 00184AFE mov dword ptr [eax], 0x30880B
    return Ret(c);  // 00184B04 ret
loc_00184B05:
    W32(c.eax, 0x7151174u);  // 00184B05 mov dword ptr [eax], 0x7151174
    return Ret(c);  // 00184B0B ret
loc_00184B0C:
    c.eax = R32(c.esp + 0x4u);  // 00184B0C mov eax, [esp+0x04]
    W32(c.eax, 0x658B1B4u);  // 00184B10 mov dword ptr [eax], 0x658B1B4
    return Ret(c);  // 00184B16 ret
}

// Anim_YawDeltaToTarget: the absolute difference between the object's angle (the second word of the vector [0x922ba0] gives) and the one 0x1a18c0 gives for it, in whole degrees mod 360 with above 180 less 360, stored at the first argument
void Anim_YawDeltaToTarget(X86Context& c) {
    uint32_t fl = 0;
    c.esp = c.esp - 0x1Cu;  // 001A1CE0 sub esp, 0x1C
    Push(c, c.esi);  // 001A1CE3 push esi
    c.esi = R32(c.esp + 0x28u);  // 001A1CE4 mov esi, [esp+0x28]
    c.eax = c.esp + 0x14u;  // 001A1CE8 lea eax, [esp+0x14]
    Push(c, c.esi);  // 001A1CEC push esi
    Push(c, c.eax);  // 001A1CED push eax
    CallAt(c, R32(0x922BA0u), 0x001A1CF4);  // 001A1CEE call [0x00922BA0]
    c.ecx = R32(c.eax);  // 001A1CF4 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001A1CF6 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001A1CF9 mov eax, [eax+0x08]
    W32(c.esp + 0x10u, c.ecx);  // 001A1CFC mov [esp+0x10], ecx
    c.esp = c.esp + 0x4u;  // 001A1D00 add esp, 0x04
    W32(c.esp + 0x14u, c.eax);  // 001A1D03 mov [esp+0x14], eax
    c.eax = c.esp;  // 001A1D07 mov eax, esp
    c.ecx = c.esp + 0x2Cu;  // 001A1D09 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001A1D0D push ecx
    W32(c.esp + 0x14u, c.edx);  // 001A1D0E mov [esp+0x14], edx
    W32(c.eax, c.esi);  // 001A1D12 mov [eax], esi
    CallAt(c, 0x001A18C0, 0x001A1D19);  // 001A1D14 call 0x001A18C0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 001A1D19 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);  // 001A1D1F subss xmm0, [eax]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001A1D23 cvttss2si eax, xmm0
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001A1D27 cdq
    c.ecx = 0x168u;  // 001A1D28 mov ecx, 0x168
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1A1D2D, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1A1D2D, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1A1D2D, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001A1D2D idiv ecx
    c.esp = c.esp + 0x8u;  // 001A1D2F add esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 001A1D32 cvtsi2ss xmm0, edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001A1D36 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 001A1D3C mov ecx, [esp+0x28]
    W32(c.esp + 0x4u, c.ecx);  // 001A1D40 mov [esp+0x04], ecx
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 001A1D44 movss xmm1, dword ptr [esp+0x04]
    if (c.xmm[1].f[0] > F(0x83EB60u)) {  // 001A1D51 jbe 0x001A1D5A
        c.eax = 0x1u;  // 001A1D53 mov eax, 0x01
        goto loc_001A1D5C;  // 001A1D58 jmp 0x001A1D5C
    }
    c.eax = 0u;  // 001A1D5A xor eax, eax
loc_001A1D5C:
    c.xmm[1] = X86Xmm{};  // 001A1D5C xorps xmm1, xmm1
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 001A1D5F cvtsi2ss xmm2, eax
    fl = LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001A1D63 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_001A1D7E;  // jnp (test ah, 0x44)
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 001A1D6C subss xmm0, [0x0083EBCC]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001A1D74 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 001A1D7A mov ecx, [esp+0x28]
loc_001A1D7E:
    W32(c.esp + 0x28u, c.ecx);  // 001A1D7E mov [esp+0x28], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x28u)) {  // 001A1D87 jbe 0x001A1D90
        c.eax = 0x1u;  // 001A1D89 mov eax, 0x01
        goto loc_001A1D92;  // 001A1D8E jmp 0x001A1D92
    }
    c.eax = 0u;  // 001A1D90 xor eax, eax
loc_001A1D92:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001A1D92 cvtsi2ss xmm0, eax
    fl = LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001A1D96 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    c.eax = R32(c.esp + 0x24u);  // 001A1D9D mov eax, [esp+0x24]
    if (!EvenParity(fl & 0x44u)) goto loc_001A1DC6;  // jnp (test ah, 0x44)
    W32(c.esp + 0x28u, c.ecx);  // 001A1DA3 mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 001A1DA7 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB34u);  // 001A1DAD mulss xmm0, [0x0083EB34]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001A1DB5 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 001A1DBB mov edx, [esp+0x28]
    W32(c.eax, c.edx);  // 001A1DBF mov [eax], edx
    c.esi = Pop(c);  // 001A1DC1 pop esi
    c.esp = c.esp + 0x1Cu;  // 001A1DC2 add esp, 0x1C
    return Ret(c);  // 001A1DC5 ret
loc_001A1DC6:
    W32(c.eax, c.ecx);  // 001A1DC6 mov [eax], ecx
    c.esi = Pop(c);  // 001A1DC8 pop esi
    c.esp = c.esp + 0x1Cu;  // 001A1DC9 add esp, 0x1C
    return Ret(c);  // 001A1DCC ret
}

// GScr_EntityPushFromPoint: an entity handle pushed away from a point: the direction from the point to the entity's origin (+0x140..+0x148), normalised (length through 0x33acf4, left as is when 0), given with the other three arguments (the last times 17.6) to 0x25a400
void GScr_EntityPushFromPoint(X86Context& c) {
    uint32_t fl = 0;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00302A80 push ebp
    c.ebp = c.esp;  // 00302A81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00302A83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 00302A86 sub esp, 0x1C
    c.ecx = R32(c.ebp + 0x8u);  // 00302A89 mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 00302A8C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00302A8E and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00302A98 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00302BCF;  // 00302A99 jnl 0x00302BCF
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302A9F mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00302AA6 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00302BCF;  // 00302AAB jnz 0x00302BCF
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00302AB1 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00302BCF;  // 00302ABA jz 0x00302BCF
    c.eax = R32(c.ebp + 0xCu);  // 00302AC0 mov eax, [ebp+0x0C]
    LoadSS(c, 0, R32(c.ebp + 0x18u));  // 00302AC3 movss xmm0, dword ptr [ebp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE64u);  // 00302AC8 mulss xmm0, [0x0083EE64]
    LoadSS(c, 2, R32(c.esi + 0x148u));  // 00302AD0 movss xmm2, dword ptr [esi+0x148]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x8u);  // 00302AD8 subss xmm2, [eax+0x08]
    LoadSS(c, 1, R32(c.esi + 0x144u));  // 00302ADD movss xmm1, dword ptr [esi+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);  // 00302AE5 subss xmm1, [eax+0x04]
    c.xmm[3] = c.xmm[2];  // 00302AEA movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 00302AED mulss xmm3, xmm2
    W32(c.ebp + 0x18u, c.xmm[0].u[0]);  // 00302AF1 movss [ebp+0x18], xmm0
    LoadSS(c, 0, R32(c.esi + 0x140u));  // 00302AF6 movss xmm0, dword ptr [esi+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);  // 00302AFE subss xmm0, [eax]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00302B02 movss [esp+0x18], xmm2
    c.xmm[2] = c.xmm[1];  // 00302B08 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00302B0B mulss xmm2, xmm1
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00302B0F movss [esp+0x14], xmm1
    c.xmm[1] = c.xmm[0];  // 00302B15 movaps xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 00302B18 addss xmm3, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00302B1C mulss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 00302B20 addss xmm3, xmm1
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 00302B24 movss [esp+0x0C], xmm3
    x87_push(c, double(F(c.esp + 0xCu)));  // 00302B2A fld [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00302B2E movss [esp+0x10], xmm0
    CallAt(c, 0x0033ACF4, 0x00302B39);  // 00302B34 call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 00302B39 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00302B3D fld [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 00302B41 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EAFCu)));  // 00302B45 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00302B4B fld [esp+0x0C]
    { double a = ST(c, 0), b = ST(c, 1); fl = LahfOf(a, b); x87_pop(c); }  // 00302B4F fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00302B51 fstp st0
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_00302B81;  // jnp (test ah, 0x44)
    LoadSS(c, 0, R32(0x83EB20u));  // 00302B59 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xCu);  // 00302B61 divss xmm0, [esp+0x0C]
    c.xmm[1] = c.xmm[0];  // 00302B67 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x10u);  // 00302B6A mulss xmm1, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 00302B70 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x14u);  // 00302B73 mulss xmm2, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);  // 00302B79 mulss xmm0, [esp+0x18]
    goto loc_00302B93;  // 00302B7F jmp 0x00302B93
loc_00302B81:
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 00302B81 movss xmm2, dword ptr [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00302B87 movss xmm0, dword ptr [esp+0x18]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00302B8D movss xmm1, dword ptr [esp+0x10]
loc_00302B93:
    c.eax = R32(c.ebp + 0x18u);  // 00302B93 mov eax, [ebp+0x18]
    c.ecx = R32(c.ebp + 0x14u);  // 00302B96 mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x10u);  // 00302B99 mov edx, [ebp+0x10]
    Push(c, c.eax);  // 00302B9C push eax
    Push(c, c.ecx);  // 00302B9D push ecx
    Push(c, c.edx);  // 00302B9E push edx
    c.eax = c.esp + 0x1Cu;  // 00302B9F lea eax, [esp+0x1C]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00302BA3 movss [esp+0x28], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00302BA9 movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 00302BAF movss [esp+0x20], xmm2
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00302BB5 movss [esp+0x1C], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00302BBB movaps xmm0, [esp+0x1C]
    Push(c, c.eax);  // 00302BC0 push eax
    Push(c, c.esi);  // 00302BC1 push esi
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00302BC2 movaps [esp+0x24], xmm0
    CallAt(c, 0x0025A400, 0x00302BCC);  // 00302BC7 call 0x0025A400
    c.esp = c.esp + 0x14u;  // 00302BCC add esp, 0x14
loc_00302BCF:
    c.esi = Pop(c);  // 00302BCF pop esi
    c.esp = c.ebp;  // 00302BD0 mov esp, ebp
    c.ebp = Pop(c);  // 00302BD2 pop ebp
    return Ret(c);  // 00302BD3 ret
}

// UIPanel_ScaleItemsAbout: a panel's items scaled about a point (first two arguments) by x and y factors (a 0 factor becomes 0.01, both divided by the panel's current scale +0x34/+0x38 when the flag byte is set): each item's three corners (+0x40.., +0x54.., +0x68.., +0x7c..), the panel's scale and its +0x2c child's +0x18/+0x1c (ret 0x14)
void UIPanel_ScaleItemsAbout(X86Context& c) {
    uint32_t fl = 0;
    uint32_t ua = 0;
    LoadSS(c, 3, R32(c.esp + 0xCu));  // 00316B70 movss xmm3, dword ptr [esp+0x0C]
    c.xmm[0] = X86Xmm{};  // 00316B76 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB94u));  // 00316B79 movss xmm1, dword ptr [0x0083EB94]
    fl = LahfOf(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00316B81 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_00316B8D;  // jp (test ah, 0x44)
    c.xmm[3] = c.xmm[1];  // 00316B8A movaps xmm3, xmm1
loc_00316B8D:
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00316B8D movss xmm2, dword ptr [esp+0x10]
    fl = LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00316B93 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_00316B9F;  // jp (test ah, 0x44)
    c.xmm[2] = c.xmm[1];  // 00316B9C movaps xmm2, xmm1
loc_00316B9F:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));  // 00316B9F mov al, byte ptr [esp+0x14]
    if ((c.eax & 0xFF) != 0) {  // 00316BA5 jz 0x00316BB1
        c.xmm[3].f[0] = c.xmm[3].f[0] / F(c.ecx + 0x34u);  // 00316BA7 divss xmm3, [ecx+0x34]
        c.xmm[2].f[0] = c.xmm[2].f[0] / F(c.ecx + 0x38u);  // 00316BAC divss xmm2, [ecx+0x38]
    }
    c.eax = R32(c.ecx + 0x28u);  // 00316BB1 mov eax, [ecx+0x28]
    c.edx = 0u;  // 00316BB4 xor edx, edx
    if (int32_t(c.eax) == 0) goto loc_00316C98;  // 00316BB8 jbe 0x00316C98
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00316BBE movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00316BC4 movss xmm1, dword ptr [esp+0x04]
    c.ebx = c.ebx;  // 00316BCA lea ebx, [ebx]
loc_00316BD0:
    c.eax = R32(c.ecx + 0x20u);  // 00316BD0 mov eax, [ecx+0x20]
    c.eax = R32(c.eax + c.edx * 4);  // 00316BD3 mov eax, [eax+edx*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 00316BD6 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00316BDB subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 00316BDF mulss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];  // 00316BE3 addss xmm4, xmm1
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 00316BE7 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x44u));  // 00316BEC movss xmm4, dword ptr [eax+0x44]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00316BF1 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 00316BF5 mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00316BF9 addss xmm4, xmm0
    W32(c.eax + 0x44u, c.xmm[4].u[0]);  // 00316BFD movss [eax+0x44], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 00316C02 movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00316C07 subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 00316C0B mulss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];  // 00316C0F addss xmm4, xmm1
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 00316C13 movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x58u));  // 00316C18 movss xmm4, dword ptr [eax+0x58]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00316C1D subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 00316C21 mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00316C25 addss xmm4, xmm0
    W32(c.eax + 0x58u, c.xmm[4].u[0]);  // 00316C29 movss [eax+0x58], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 00316C2E movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00316C33 subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 00316C37 mulss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];  // 00316C3B addss xmm4, xmm1
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 00316C3F movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x6Cu));  // 00316C44 movss xmm4, dword ptr [eax+0x6C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00316C49 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 00316C4D mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00316C51 addss xmm4, xmm0
    W32(c.eax + 0x6Cu, c.xmm[4].u[0]);  // 00316C55 movss [eax+0x6C], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 00316C5A movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00316C5F subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 00316C63 mulss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];  // 00316C67 addss xmm4, xmm1
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 00316C6B movss [eax+0x7C], xmm4
    LoadSS(c, 4, R32(c.eax + 0x80u));  // 00316C70 movss xmm4, dword ptr [eax+0x80]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00316C78 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 00316C7C mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00316C80 addss xmm4, xmm0
    W32(c.eax + 0x80u, c.xmm[4].u[0]);  // 00316C84 movss [eax+0x80], xmm4
    c.eax = R32(c.ecx + 0x28u);  // 00316C8C mov eax, [ecx+0x28]
    c.edx = c.edx + 1u;  // 00316C8F inc edx
    if (c.edx < c.eax) goto loc_00316BD0;  // 00316C92 jb 0x00316BD0
loc_00316C98:
    LoadSS(c, 0, R32(c.ecx + 0x34u));  // 00316C98 movss xmm0, dword ptr [ecx+0x34]
    c.eax = R32(c.ecx + 0x2Cu);  // 00316C9D mov eax, [ecx+0x2C]
    ua = c.eax;
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00316CA2 mulss xmm0, xmm3
    W32(c.ecx + 0x34u, c.xmm[0].u[0]);  // 00316CA6 movss [ecx+0x34], xmm0
    c.xmm[0] = c.xmm[2];  // 00316CAB movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x38u);  // 00316CAE mulss xmm0, [ecx+0x38]
    W32(c.ecx + 0x38u, c.xmm[0].u[0]);  // 00316CB3 movss [ecx+0x38], xmm0
    if (ua != 0) {  // 00316CB8 jz 0x00316CD9
        LoadSS(c, 0, R32(c.eax + 0x18u));  // 00316CBA movss xmm0, dword ptr [eax+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00316CBF mulss xmm0, xmm3
        W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 00316CC3 movss [eax+0x18], xmm0
        c.ecx = R32(c.ecx + 0x2Cu);  // 00316CC8 mov ecx, [ecx+0x2C]
        LoadSS(c, 0, R32(c.ecx + 0x1Cu));  // 00316CCB movss xmm0, dword ptr [ecx+0x1C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 00316CD0 mulss xmm0, xmm2
        W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 00316CD4 movss [ecx+0x1C], xmm0
    }
    return Ret(c, 0x14);  // 00316CD9 ret 0x14
}

// GScr_EntityDamageFromPoint: an entity handle damaged from a point (the vector in the arguments): the direction from it to the entity (the client's origin through +0x23c, else +0x140..+0x148) normalised (0 when its length is 0), and 0x250340 called with the entity, the direction, the damage (truncated), mode 0x1b, flags 2 and -1
void GScr_EntityDamageFromPoint(X86Context& c) {
    uint32_t fl = 0;
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FF1A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FF1A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FF1A6 and eax, 0xFFF
    c.esp = c.esp - 0x18u;  // 002FF1AB sub esp, 0x18
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FF30A;  // 002FF1B3 jnl 0x002FF30A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FF1B9 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FF1C0 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FF30A;  // 002FF1C5 jnz 0x002FF30A
    Push(c, c.esi);  // 002FF1CB push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FF1CC mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_002FF309;  // 002FF1D5 jz 0x002FF309
    c.eax = R32(c.esp + 0x28u);  // 002FF1DB mov eax, [esp+0x28]
    LoadSS(c, 1, R32(c.eax));  // 002FF1DF movss xmm1, dword ptr [eax]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 002FF1E3 movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 002FF1E8 movss xmm3, dword ptr [eax+0x08]
    c.eax = R32(c.esi + 0x23Cu);  // 002FF1ED mov eax, [esi+0x23C]
    ua = c.eax;
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002FF1F5 movss [esp+0x10], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002FF1FB movss [esp+0x14], xmm2
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002FF201 movss [esp+0x18], xmm3
    if (ua != 0) {  // 002FF207 jz 0x002FF22D
        LoadSS(c, 0, R32(c.eax));  // 002FF209 movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002FF20D subss xmm0, xmm1
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002FF211 movss [esp+0x04], xmm0
        LoadSS(c, 0, R32(c.eax + 0x4u));  // 002FF217 movss xmm0, dword ptr [eax+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002FF21C subss xmm0, xmm2
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002FF220 movss [esp+0x08], xmm0
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 002FF226 movss xmm0, dword ptr [eax+0x08]
        goto loc_002FF259;  // 002FF22B jmp 0x002FF259
    }
    LoadSS(c, 0, R32(c.esi + 0x140u));  // 002FF22D movss xmm0, dword ptr [esi+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002FF235 subss xmm0, xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002FF239 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.esi + 0x144u));  // 002FF23F movss xmm0, dword ptr [esi+0x144]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002FF247 subss xmm0, xmm2
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002FF24B movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.esi + 0x148u));  // 002FF251 movss xmm0, dword ptr [esi+0x148]
loc_002FF259:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002FF259 subss xmm0, xmm3
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FF25D movss [esp+0x0C], xmm0
    x87_push(c, double(F(c.esp + 0xCu)));  // 002FF263 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002FF267 fmul [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002FF26B fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002FF26F fmul [esp+0x08]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 002FF273 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x4u)));  // 002FF275 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002FF279 fmul [esp+0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 002FF27D faddp st1, st0
    FstpF(c, c.esp + 0x20u);  // 002FF27F fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002FF283 fld [esp+0x20]
    CallAt(c, 0x0033ACF4, 0x002FF28C);  // 002FF287 call 0x0033ACF4
    FstpF(c, c.esp + 0x20u);  // 002FF28C fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002FF290 fld [esp+0x20]
    FstpF(c, c.esp + 0x20u);  // 002FF294 fstp [esp+0x20]
    x87_push(c, double(F(0x83EAFCu)));  // 002FF298 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002FF29E fld [esp+0x20]
    { double a = ST(c, 0), b = ST(c, 1); fl = LahfOf(a, b); x87_pop(c); }  // 002FF2A2 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002FF2A4 fstp st0
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_002FF30E;  // jnp (test ah, 0x44)
    LoadSS(c, 0, R32(0x83EB20u));  // 002FF2AC movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x20u);  // 002FF2B4 divss xmm0, [esp+0x20]
    c.xmm[1] = c.xmm[0];  // 002FF2BA movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x4u);  // 002FF2BD mulss xmm1, [esp+0x04]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002FF2C3 movss [esp+0x04], xmm1
    c.xmm[1] = c.xmm[0];  // 002FF2C9 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x8u);  // 002FF2CC mulss xmm1, [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);  // 002FF2D2 mulss xmm0, [esp+0x0C]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 002FF2D8 movss [esp+0x08], xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FF2DE movss [esp+0x0C], xmm0
    c.eax = c.esp + 0x4u;  // 002FF2E4 lea eax, [esp+0x04]
loc_002FF2E8:
    c.ecx = uint32_t(sse_cvtt(F(c.esp + 0x24u)));  // 002FF2E8 cvttss2si ecx, [esp+0x24]
    Push(c, 0xFFFFFFFFu);  // 002FF2EE push 0xFFFFFFFF
    Push(c, 0x2u);  // 002FF2F0 push 0x02
    Push(c, 0x1Bu);  // 002FF2F2 push 0x1B
    Push(c, 0x0u);  // 002FF2F4 push 0x00
    Push(c, c.ecx);  // 002FF2F6 push ecx
    Push(c, c.eax);  // 002FF2F7 push eax
    Push(c, 0x0u);  // 002FF2F8 push 0x00
    Push(c, 0x0u);  // 002FF2FA push 0x00
    Push(c, c.esi);  // 002FF2FC push esi
    c.eax = c.esp + 0x34u;  // 002FF2FD lea eax, [esp+0x34]
    CallAt(c, 0x00250340, 0x002FF306);  // 002FF301 call 0x00250340
    c.esp = c.esp + 0x24u;  // 002FF306 add esp, 0x24
loc_002FF309:
    c.esi = Pop(c);  // 002FF309 pop esi
loc_002FF30A:
    c.esp = c.esp + 0x18u;  // 002FF30A add esp, 0x18
    return Ret(c);  // 002FF30D ret
loc_002FF30E:
    c.eax = 0u;  // 002FF30E xor eax, eax
    goto loc_002FF2E8;  // 002FF310 jmp 0x002FF2E8
}

// ScrNative_ApproachField_7355C08: a script native on an object: unless 0x12bbd0 says it is set, a vector field through [0x922ba0] copied and [0x922230] called with 5; then the object's float 0x7355c08 (0 when it has none, through 0x11db70 / 0x11ea10): below 80 it is raised by 40 times the argument through 0x12bb80, held to 80
void ScrNative_ApproachField_7355C08(X86Context& c) {
    uint32_t fl = 0;
    c.esp = c.esp - 0x1Cu;  // 00132DA0 sub esp, 0x1C
    Push(c, c.esi);  // 00132DA3 push esi
    c.esi = R32(c.esp + 0x24u);  // 00132DA4 mov esi, [esp+0x24]
    Push(c, c.edi);  // 00132DA8 push edi
    Push(c, 0x831F60u);  // 00132DA9 push 0x831F60
    Push(c, c.ecx);  // 00132DAE push ecx
    c.eax = c.esp;  // 00132DAF mov eax, esp
    W32(c.eax, c.esi);  // 00132DB1 mov [eax], esi
    CallAt(c, 0x0011D930, 0x00132DB8);  // 00132DB3 call 0x0011D930
    c.esp = c.esp + 0x4u;  // 00132DB8 add esp, 0x04
    c.eax = c.esp;  // 00132DBB mov eax, esp
    W32(c.eax, c.esi);  // 00132DBD mov [eax], esi
    c.eax = c.esp + 0x2Cu;  // 00132DBF lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00132DC3 push eax
    CallAt(c, 0x0012BBD0, 0x00132DC9);  // 00132DC4 call 0x0012BBD0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00132DC9 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00132DCB add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00132DD0 jnz 0x00132E18
        c.ecx = c.esp + 0x18u;  // 00132DD2 lea ecx, [esp+0x18]
        Push(c, c.esi);  // 00132DD6 push esi
        Push(c, c.ecx);  // 00132DD7 push ecx
        CallAt(c, R32(0x922BA0u), 0x00132DDE);  // 00132DD8 call [0x00922BA0]
        c.edx = R32(c.eax);  // 00132DDE mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 00132DE0 mov ecx, [eax+0x04]
        W32(c.esp + 0x14u, c.edx);  // 00132DE3 mov [esp+0x14], edx
        c.edx = R32(c.eax + 0x8u);  // 00132DE7 mov edx, [eax+0x08]
        c.esp = c.esp + 0x4u;  // 00132DEA add esp, 0x04
        c.eax = c.esp;  // 00132DED mov eax, esp
        W32(c.esp + 0x14u, c.ecx);  // 00132DEF mov [esp+0x14], ecx
        W32(c.esp + 0x18u, c.edx);  // 00132DF3 mov [esp+0x18], edx
        W32(c.eax, c.esi);  // 00132DF7 mov [eax], esi
        CallAt(c, 0x0012BB80, 0x00132DFE);  // 00132DF9 call 0x0012BB80
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 00132DFE movss xmm0, dword ptr [esp+0x10]
        Push(c, 0x40A00000u);  // 00132E04 push 0x40A00000
        W32(c.eax, c.xmm[0].u[0]);  // 00132E09 movss [eax], xmm0
        CallAt(c, R32(0x922230u), 0x00132E13);  // 00132E0D call [0x00922230]
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00132E13 fstp st0
        c.esp = c.esp + 0x8u;  // 00132E15 add esp, 0x08
    }
    Push(c, c.esi);  // 00132E18 push esi
    CallAt(c, 0x0011DB20, 0x00132E1E);  // 00132E19 call 0x0011DB20
    c.edi = c.eax;  // 00132E1E mov edi, eax
    c.esp = c.esp + 0x4u;  // 00132E20 add esp, 0x04
    if (c.edi == 0) {  // 00132E25 jnz 0x00132E2C
        c.edi = 0x922E94u;  // 00132E27 mov edi, 0x922E94
    }
    Push(c, 0x7355C08u);  // 00132E2C push 0x7355C08
    c.ecx = c.edi;  // 00132E31 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00132E38);  // 00132E33 call 0x0011DB70
    if (c.eax == 0) {  // 00132E3A jnz 0x00132E5B
        LoadSS(c, 0, R32(0x922EACu));  // 00132E3C movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00132E44 movss [esp+0x28], xmm0
        c.eax = R32(c.esp + 0x28u);  // 00132E4A mov eax, [esp+0x28]
        Push(c, c.eax);  // 00132E4E push eax
        Push(c, 0x7355C08u);  // 00132E4F push 0x7355C08
        c.ecx = c.edi;  // 00132E54 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00132E5B);  // 00132E56 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 00132E5B mov ecx, [eax]
    LoadSS(c, 0, R32(0x83EE48u));  // 00132E5D movss xmm0, dword ptr [0x0083EE48]
    W32(c.esp + 0x28u, c.ecx);  // 00132E65 mov [esp+0x28], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x28u)) {  // 00132E6E jbe 0x00132E77
        c.eax = 0x1u;  // 00132E70 mov eax, 0x01
        goto loc_00132E79;  // 00132E75 jmp 0x00132E79
    }
    c.eax = 0u;  // 00132E77 xor eax, eax
loc_00132E79:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00132E79 cvtsi2ss xmm0, eax
    fl = LahfOf(c.xmm[0].f[0], F(0x83EAFCu));  // 00132E7D ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_00132F37;  // jnp (test ah, 0x44)
    c.edx = R32(c.esp + 0x2Cu);  // 00132E8E mov edx, [esp+0x2C]
    W32(c.esp + 0x28u, c.edx);  // 00132E92 mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00132E96 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC84u);  // 00132E9C mulss xmm0, [0x0083EC84]
    Push(c, c.ecx);  // 00132EA4 push ecx
    c.eax = c.esp;  // 00132EA5 mov eax, esp
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00132EA7 movss [esp+0x2C], xmm0
    W32(c.eax, c.esi);  // 00132EAD mov [eax], esi
    CallAt(c, 0x0012BB80, 0x00132EB4);  // 00132EAF call 0x0012BB80
    c.ecx = R32(c.esp + 0x2Cu);  // 00132EB4 mov ecx, [esp+0x2C]
    c.edx = R32(c.eax);  // 00132EB8 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00132EBA mov [esp+0x2C], ecx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00132EBE movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0xCu, c.edx);  // 00132EC4 mov [esp+0x0C], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0xCu);  // 00132EC8 addss xmm0, [esp+0x0C]
    c.eax = c.esp;  // 00132ECE mov eax, esp
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00132ED0 movss [esp+0x2C], xmm0
    W32(c.eax, c.esi);  // 00132ED6 mov [eax], esi
    CallAt(c, 0x0012BB80, 0x00132EDD);  // 00132ED8 call 0x0012BB80
    c.ecx = R32(c.esp + 0x2Cu);  // 00132EDD mov ecx, [esp+0x2C]
    W32(c.eax, c.ecx);  // 00132EE1 mov [eax], ecx
    c.eax = c.esp;  // 00132EE3 mov eax, esp
    W32(c.eax, c.esi);  // 00132EE5 mov [eax], esi
    CallAt(c, 0x0012BB80, 0x00132EEC);  // 00132EE7 call 0x0012BB80
    c.edx = R32(c.eax);  // 00132EEC mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 00132EEE mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00132EF2 movss xmm0, dword ptr [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00132EF8 add esp, 0x04
    if (c.xmm[0].f[0] > F(0x83EE48u)) {  // 00132F02 jbe 0x00132F0B
        c.eax = 0x1u;  // 00132F04 mov eax, 0x01
        goto loc_00132F0D;  // 00132F09 jmp 0x00132F0D
    }
    c.eax = 0u;  // 00132F0B xor eax, eax
loc_00132F0D:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00132F0D cvtsi2ss xmm0, eax
    fl = LahfOf(c.xmm[0].f[0], F(0x83EAFCu));  // 00132F11 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_00132F37;  // jnp (test ah, 0x44)
    Push(c, c.ecx);  // 00132F1E push ecx
    c.eax = c.esp;  // 00132F1F mov eax, esp
    W32(c.eax, c.esi);  // 00132F21 mov [eax], esi
    CallAt(c, 0x0012BB80, 0x00132F28);  // 00132F23 call 0x0012BB80
    LoadSS(c, 0, R32(0x83EE48u));  // 00132F28 movss xmm0, dword ptr [0x0083EE48]
    c.esp = c.esp + 0x4u;  // 00132F30 add esp, 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 00132F33 movss [eax], xmm0
loc_00132F37:
    c.edi = Pop(c);  // 00132F37 pop edi
    c.esi = Pop(c);  // 00132F38 pop esi
    c.esp = c.esp + 0x1Cu;  // 00132F39 add esp, 0x1C
    return Ret(c);  // 00132F3C ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(0009E660) { Fx_VectorAt10IsZero(ctx); }
DECOMP_FUNC(00132DA0) { ScrNative_ApproachField_7355C08(ctx); }
DECOMP_FUNC(001844A0) { Anim_WrapAngleDegrees(ctx); }
DECOMP_FUNC(00184520) { Anim_SplitAngleIntoAxes(ctx); }
DECOMP_FUNC(00184A20) { Anim_AngleToDirectionHash(ctx); }
DECOMP_FUNC(00198BF0) { Anim_HasFloat_807116C4(ctx); }
DECOMP_FUNC(0019D3D0) { Anim_IsFieldBeyondDistance(ctx); }
DECOMP_FUNC(001A1CE0) { Anim_YawDeltaToTarget(ctx); }
DECOMP_FUNC(002FF1A0) { GScr_EntityDamageFromPoint(ctx); }
DECOMP_FUNC(00302A80) { GScr_EntityPushFromPoint(ctx); }
DECOMP_FUNC(00316B70) { UIPanel_ScaleItemsAbout(ctx); }

// ---- from mixed_small6.cpp ----
// Small free functions of the engine (ngl matrices and lights, particle actions, bounds), game script builtins, hud
// components and the CRT qsort (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// GScr_SetDvarTimer: a timer slot (the first argument's index into 0x94cc88, 0x7c bytes each) set from the time in seconds given: an error (0x2a93d0 with 0x8323c0 or 0x8323ac) when not above 0 or above the constant at 0x83eb3c, then +0x20 its +0x1c, +0x24 the level time (0x98540c) and +0x28 the time times 1000 (0x83eb9c) plus 0.5 (0x83eb24), truncated
void GScr_SetDvarTimer(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5F90 mov eax, [esp+0x04]
    c.xmm[1] = X86Xmm{};  // 002F5F94 xorps xmm1, xmm1
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F5F97 movss xmm0, dword ptr [esp+0x08]
    Push(c, c.esi);  // 002F5F9D push esi
    c.esi = R32(c.eax);  // 002F5F9E mov esi, [eax]
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x7Cu));  // 002F5FA0 imul esi, esi, 0x7C
    c.esi = c.esi + 0x94CC88u;  // 002F5FA3 add esi, 0x94CC88
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 002F5FAC jb 0x002F5FBF
        x87_push(c, double(F(c.esp + 0xCu)));  // 002F5FAE fld [esp+0x0C]
        c.esp = c.esp - 0x8u;  // 002F5FB2 sub esp, 0x08
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002F5FB5 fstp [esp]
        Push(c, 0x8323C0u);  // 002F5FB8 push 0x8323C0
        goto loc_002F5FD7;  // 002F5FBD jmp 0x002F5FD7
    }
    if (!(c.xmm[0].f[0] > F(0x83EB3Cu))) goto loc_002F5FE5;  // 002F5FC6 jbe 0x002F5FE5
    x87_push(c, double(F(c.esp + 0xCu)));  // 002F5FC8 fld [esp+0x0C]
    c.esp = c.esp - 0x8u;  // 002F5FCC sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002F5FCF fstp [esp]
    Push(c, 0x8323ACu);  // 002F5FD2 push 0x8323AC
loc_002F5FD7:
    CallAt(c, 0x002A93D0, 0x002F5FDC);  // 002F5FD7 call 0x002A93D0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002F5FDC movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 002F5FE2 add esp, 0x0C
loc_002F5FE5:
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 002F5FE5 mulss xmm0, [0x0083EB9C]
    c.eax = R32(c.esi + 0x1Cu);  // 002F5FED mov eax, [esi+0x1C]
    c.ecx = R32(0x98540Cu);  // 002F5FF0 mov ecx, [0x0098540C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);  // 002F5FF6 addss xmm0, [0x0083EB24]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002F5FFE cvttss2si edx, xmm0
    W32(c.esi + 0x24u, c.ecx);  // 002F6002 mov [esi+0x24], ecx
    W32(c.esi + 0x28u, c.edx);  // 002F6005 mov [esi+0x28], edx
    W32(c.esi + 0x20u, c.eax);  // 002F6008 mov [esi+0x20], eax
    c.esi = Pop(c);  // 002F600B pop esi
    return Ret(c);  // 002F600C ret
}

// InGameScreens_LayoutOverlay: the dialog overlay's layout for the button count given: its buttons' sizes (+0xc4 method) and the overlay's height set (+0x7c method, 320 wide) from the count, with the line spacing constants at 0x83ecb0, 0x83edc0 and 0x83edb8 (x87)
void InGameScreens_LayoutOverlay(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00313E40 sub esp, 0x08
    ua = (c.eax & 0xFF);
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x44u)));  // 00313E45 mov al, byte ptr [esi+0x44]
    if (ua != 0) {  // 00313E48 jz 0x00313E4E
        SetLow8(c.eax, (c.eax & 0xFF) | 0x10u);  // 00313E4A or al, 0x10
        goto loc_00313E50;  // 00313E4C jmp 0x00313E50
    }
    SetLow8(c.eax, (c.eax & 0xFF) & 0xEFu);  // 00313E4E and al, 0xEF
loc_00313E50:
    W8(c.esi + 0x44u, uint8_t((c.eax & 0xFF)));  // 00313E50 mov byte ptr [esi+0x44], al
    c.eax = 0u;  // 00313E53 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x44u)));  // 00313E55 mov al, byte ptr [esi+0x44]
    c.eax = c.eax >> 2u;  // 00313E58 shr eax, 0x02
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 00313E5D jnz 0x00313F11
        c.ecx = R32(c.esi + 0x28u);  // 00313E63 mov ecx, [esi+0x28]
        c.edx = R32(c.ecx);  // 00313E66 mov edx, [ecx]
        Push(c, c.ebx);  // 00313E68 push ebx
        Push(c, c.ebp);  // 00313E69 push ebp
        Push(c, c.edi);  // 00313E6A push edi
        c.edi = 0u;  // 00313E6B xor edi, edi
        CallAt(c, R32(c.edx + 0xC4u), 0x00313E73);  // 00313E6D call [edx+0xC4]
        if (int32_t(c.eax) > 0) {  // 00313E75 jle 0x00313E85
            c.ecx = R32(c.esi + 0x28u);  // 00313E77 mov ecx, [esi+0x28]
            c.eax = R32(c.ecx);  // 00313E7A mov eax, [ecx]
            CallAt(c, R32(c.eax + 0xC4u), 0x00313E82);  // 00313E7C call [eax+0xC4]
            c.edi = c.eax;  // 00313E82 mov edi, eax
            c.edi = c.edi + 1u;  // 00313E84 inc edi
        }
        c.ecx = R32(c.esi + 0x2Cu);  // 00313E85 mov ecx, [esi+0x2C]
        c.edx = R32(c.ecx);  // 00313E88 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0xC4u), 0x00313E90);  // 00313E8A call [edx+0xC4]
        c.ecx = R32(c.esi + 0x28u);  // 00313E90 mov ecx, [esi+0x28]
        c.ebp = c.eax;  // 00313E93 mov ebp, eax
        c.eax = R32(c.ecx);  // 00313E95 mov eax, [ecx]
        c.ebx = 0u;  // 00313E97 xor ebx, ebx
        CallAt(c, R32(c.eax + 0xC4u), 0x00313E9F);  // 00313E99 call [eax+0xC4]
        if (int32_t(c.eax) > 0) {  // 00313EA1 jle 0x00313EB1
            c.ecx = R32(c.esi + 0x28u);  // 00313EA3 mov ecx, [esi+0x28]
            c.edx = R32(c.ecx);  // 00313EA6 mov edx, [ecx]
            CallAt(c, R32(c.edx + 0xC4u), 0x00313EAE);  // 00313EA8 call [edx+0xC4]
            c.ebx = c.eax;  // 00313EAE mov ebx, eax
            c.ebx = c.ebx + 1u;  // 00313EB0 inc ebx
        }
        c.eax = R32(c.esp + 0x18u);  // 00313EB1 mov eax, [esp+0x18]
        c.ecx = R32(c.esi + 0x2Cu);  // 00313EB5 mov ecx, [esi+0x2C]
        c.ebp = c.ebp + c.ebx;  // 00313EB8 add ebp, ebx
        c.ebp = c.ebp + c.eax;  // 00313EBA add ebp, eax
        c.eax = R32(c.ecx);  // 00313EBC mov eax, [ecx]
        W32(c.esp + 0x18u, c.ebp);  // 00313EBE mov [esp+0x18], ebp
        { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00313EC2 fild [esp+0x18]
        c.edx = c.edi + c.edi * 4 + 0x3Cu;  // 00313EC6 lea edx, [edi+edi*4+0x3C]
        c.edx = c.edx << 2u;  // 00313ECA shl edx, 0x02
        W32(c.esp + 0x18u, c.edx);  // 00313ECD mov [esp+0x18], edx
        { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00313ED1 fadd [0x0083ECB0]
        Push(c, c.ecx);  // 00313ED7 push ecx
        { uint32_t ea = (uint32_t)(0x83EDC0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00313ED8 fmul [0x0083EDC0]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); }  // 00313EDE fst [esp+0x10]
        { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00313EE2 fild [esp+0x1C]
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (s - d)); x87_pop(c); }  // 00313EE6 fsubrp st1, st0
        FstpF(c, c.esp);  // 00313EE8 fstp [esp]
        Push(c, 0x43A00000u);  // 00313EEB push 0x43A00000
        CallAt(c, R32(c.eax + 0x7Cu), 0x00313EF3);  // 00313EF0 call [eax+0x7C]
        { uint32_t ea = (uint32_t)(0x83EDB8u); x87_push(c, kernel::G<double>(ea)); }  // 00313EF3 fld [0x0083EDB8]
        c.ecx = R32(c.esi + 0x28u);  // 00313EF9 mov ecx, [esi+0x28]
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00313EFC fsub [esp+0x0C]
        c.eax = R32(c.ecx);  // 00313F00 mov eax, [ecx]
        Push(c, c.ecx);  // 00313F02 push ecx
        FstpF(c, c.esp);  // 00313F03 fstp [esp]
        Push(c, 0x43A00000u);  // 00313F06 push 0x43A00000
        CallAt(c, R32(c.eax + 0x7Cu), 0x00313F0E);  // 00313F0B call [eax+0x7C]
        c.edi = Pop(c);  // 00313F0E pop edi
        c.ebp = Pop(c);  // 00313F0F pop ebp
        c.ebx = Pop(c);  // 00313F10 pop ebx
    }
    c.esp = c.esp + 0x8u;  // 00313F11 add esp, 0x08
    return Ret(c, 0x4);  // 00313F14 ret 0x04
}

// Bounds_AddPoint4: an aligned 4-lane point (ecx) added to the bounds at eax (mins +0, maxs +0x10): each lane below the minimum or above the maximum moved out to it (packed compares and shuffles; lane 3 kept)
void Bounds_AddPoint4(X86Context& c) {
    Push(c, c.ebp);  // 00029380 push ebp
    c.ebp = c.esp;  // 00029381 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00029383 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00029386 sub esp, 0x10
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00029389 movaps xmm1, [eax]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002938C movaps xmm0, [ecx]
    c.xmm[2] = c.xmm[1];  // 0002938F movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00029392 movaps [esp], xmm0
    { c.xmm[2].u[0] = sse_cmp(c.xmm[2].f[0], c.xmm[0].f[0], 2); }  // 00029396 cmpss xmm2, xmm0, 0x02
    W32(c.esp, c.xmm[2].u[0]);  // 0002939B movss [esp], xmm2
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000293A0 movaps xmm2, [esp]
    { c.edx = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 000293A4 movmskps edx, xmm2
    SetLow8(c.edx, (c.edx & 0xFF) ^ 0xFFu);  // 000293A7 xor dl, 0xFF
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 000293AD jz 0x000293BA
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000293AF shufps xmm0, xmm1, 0x50
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[3]; }  // 000293B3 shufps xmm0, xmm1, 0xE8
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000293B7 movaps [eax], xmm0
    }
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000293BA movaps xmm1, [ecx]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000293BD movaps xmm0, [eax]
    c.xmm[2] = c.xmm[1];  // 000293C0 movaps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 000293C3 cmpps xmm2, xmm0, 0x01
    { c.edx = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 000293C7 movmskps edx, xmm2
    if (((c.edx & 0xFF) & 0x2u) != 0) {  // 000293CD jz 0x000293DD
        c.xmm[2] = c.xmm[0];  // 000293CF movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000293D2 shufps xmm2, xmm1, 0x50
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000293D6 shufps xmm2, xmm0, 0xE8
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000293DA movaps [eax], xmm2
    }
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000293DD movaps xmm1, [ecx]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000293E0 movaps xmm0, [eax]
    c.xmm[2] = c.xmm[1];  // 000293E3 movaps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 000293E6 cmpps xmm2, xmm0, 0x01
    { c.edx = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 000293EA movmskps edx, xmm2
    if (((c.edx & 0xFF) & 0x4u) != 0) {  // 000293F0 jz 0x000293FD
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[3]; c.xmm[1].u[3] = b.u[3]; }  // 000293F2 shufps xmm1, xmm0, 0xFA
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 000293F6 shufps xmm0, xmm1, 0x84
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000293FA movaps [eax], xmm0
    }
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000293FD movaps xmm1, [eax+0x10]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00029401 movaps xmm0, [ecx]
    c.xmm[2] = c.xmm[0];  // 00029404 movaps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00029407 movaps [esp], xmm1
    { c.xmm[2].u[0] = sse_cmp(c.xmm[2].f[0], c.xmm[1].f[0], 2); }  // 0002940B cmpss xmm2, xmm1, 0x02
    W32(c.esp, c.xmm[2].u[0]);  // 00029410 movss [esp], xmm2
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00029415 movaps xmm1, [esp]
    { c.edx = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 00029419 movmskps edx, xmm1
    SetLow8(c.edx, (c.edx & 0xFF) ^ 0xFFu);  // 0002941C xor dl, 0xFF
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 00029422 jz 0x00029434
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00029424 movaps xmm1, [eax+0x10]
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 00029428 shufps xmm0, xmm1, 0x50
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[3]; }  // 0002942C shufps xmm0, xmm1, 0xE8
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00029430 movaps [eax+0x10], xmm0
    }
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00029434 movaps xmm1, [ecx]
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00029437 movaps xmm0, [eax+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 0002943B cmpps xmm0, xmm1, 0x01
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 0002943F movmskps edx, xmm0
    if (((c.edx & 0xFF) & 0x2u) != 0) {  // 00029445 jz 0x0002945A
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00029447 movaps xmm0, [eax+0x10]
        c.xmm[2] = c.xmm[0];  // 0002944B movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0002944E shufps xmm2, xmm1, 0x50
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 00029452 shufps xmm2, xmm0, 0xE8
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00029456 movaps [eax+0x10], xmm2
    }
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0002945A movaps xmm1, [ecx]
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002945D movaps xmm0, [eax+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 00029461 cmpps xmm0, xmm1, 0x01
    { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 00029465 movmskps ecx, xmm0
    if (((c.ecx & 0xFF) & 0x4u) != 0) {  // 0002946B jz 0x0002947D
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002946D movaps xmm0, [eax+0x10]
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[3]; c.xmm[1].u[3] = b.u[3]; }  // 00029471 shufps xmm1, xmm0, 0xFA
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 00029475 shufps xmm0, xmm1, 0x84
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00029479 movaps [eax+0x10], xmm0
    }
    c.esp = c.ebp;  // 0002947D mov esp, ebp
    c.ebp = Pop(c);  // 0002947F pop ebp
    return Ret(c);  // 00029480 ret
}

// GScr_SetEntityHealthFraction: an entity handle's health from a fraction: above the constant at 0x83eb20 it is clamped to it; not above 0 an error (0x2a93d0, 0x832168, the value as a double, the +0x224 name and the classname +0x264 or 0x832314); then +0x350 = max(1, trunc(max health * fraction + 0.5)), the max health being the client's +0x580 or the entity's +0x354; an error (0x832110) instead when that is not above 0
void GScr_SetEntityHealthFraction(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA830 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA834 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA836 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA958;  // 002FA840 jnl 0x002FA958
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA846 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA84D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA958;  // 002FA852 jnz 0x002FA958
    Push(c, c.esi);  // 002FA858 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FA859 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_002FA957;  // 002FA862 jz 0x002FA957
    LoadSS(c, 1, R32(0x83EB20u));  // 002FA868 movss xmm1, dword ptr [0x0083EB20]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002FA870 movss xmm0, dword ptr [esp+0x0C]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002FA879 jbe 0x002FA883
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002FA87B movss [esp+0x0C], xmm1
        goto loc_002FA8D1;  // 002FA881 jmp 0x002FA8D1
    }
    c.xmm[1] = X86Xmm{};  // 002FA883 xorps xmm1, xmm1
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_002FA8D7;  // 002FA889 jb 0x002FA8D7
    c.eax = R32(c.esi + 0x264u);  // 002FA88B mov eax, [esi+0x264]
    if (c.eax == 0) goto loc_002FA8AD;  // 002FA893 jz 0x002FA8AD
    c.eax = c.eax + 0x6u;  // 002FA895 add eax, 0x06
    if (c.eax == 0) goto loc_002FA8AD;  // 002FA898 jz 0x002FA8AD
    c.eax = R32(c.esi + 0x264u);  // 002FA89A mov eax, [esi+0x264]
    if (c.eax != 0) {  // 002FA8A2 jz 0x002FA8A9
        c.eax = c.eax + 0x6u;  // 002FA8A4 add eax, 0x06
        goto loc_002FA8B2;  // 002FA8A7 jmp 0x002FA8B2
    }
    c.eax = 0u;  // 002FA8A9 xor eax, eax
    goto loc_002FA8B2;  // 002FA8AB jmp 0x002FA8B2
loc_002FA8AD:
    c.eax = 0x832314u;  // 002FA8AD mov eax, 0x832314
loc_002FA8B2:
    c.ecx = R32(c.esi + 0x224u);  // 002FA8B2 mov ecx, [esi+0x224]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002FA8B8 fld [esp+0x0C]
    Push(c, c.eax);  // 002FA8BC push eax
    Push(c, c.ecx);  // 002FA8BD push ecx
    c.esp = c.esp - 0x8u;  // 002FA8BE sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002FA8C1 fstp [esp]
    Push(c, 0x832168u);  // 002FA8C4 push 0x832168
    CallAt(c, 0x002A93D0, 0x002FA8CE);  // 002FA8C9 call 0x002A93D0
    c.esp = c.esp + 0x14u;  // 002FA8CE add esp, 0x14
loc_002FA8D1:
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002FA8D1 movss xmm0, dword ptr [esp+0x0C]
loc_002FA8D7:
    c.eax = R32(c.esi + 0x23Cu);  // 002FA8D7 mov eax, [esi+0x23C]
    if (c.eax != 0) {  // 002FA8DF jz 0x002FA8EB
        c.xmm[1].f[0] = float(int32_t(R32(c.eax + 0x580u)));  // 002FA8E1 cvtsi2ss xmm1, [eax+0x580]
        goto loc_002FA8F9;  // 002FA8E9 jmp 0x002FA8F9
    }
    c.eax = R32(c.esi + 0x354u);  // 002FA8EB mov eax, [esi+0x354]
    if (int32_t(c.eax) <= 0) goto loc_002FA91B;  // 002FA8F3 jle 0x002FA91B
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 002FA8F5 cvtsi2ss xmm1, eax
loc_002FA8F9:
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002FA8F9 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EB24u);  // 002FA8FD addss xmm1, [0x0083EB24]
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002FA905 cvttss2si eax, xmm1
    if (int32_t(c.eax) < int32_t(0x1u)) {  // 002FA90C jnl 0x002FA913
        c.eax = 0x1u;  // 002FA90E mov eax, 0x01
    }
    W32(c.esi + 0x350u, c.eax);  // 002FA913 mov [esi+0x350], eax
    c.esi = Pop(c);  // 002FA919 pop esi
    return Ret(c);  // 002FA91A ret
loc_002FA91B:
    c.eax = R32(c.esi + 0x264u);  // 002FA91B mov eax, [esi+0x264]
    if (c.eax == 0) goto loc_002FA93D;  // 002FA923 jz 0x002FA93D
    c.eax = c.eax + 0x6u;  // 002FA925 add eax, 0x06
    if (c.eax == 0) goto loc_002FA93D;  // 002FA928 jz 0x002FA93D
    c.eax = R32(c.esi + 0x264u);  // 002FA92A mov eax, [esi+0x264]
    if (c.eax != 0) {  // 002FA932 jz 0x002FA939
        c.eax = c.eax + 0x6u;  // 002FA934 add eax, 0x06
        goto loc_002FA942;  // 002FA937 jmp 0x002FA942
    }
    c.eax = 0u;  // 002FA939 xor eax, eax
    goto loc_002FA942;  // 002FA93B jmp 0x002FA942
loc_002FA93D:
    c.eax = 0x832314u;  // 002FA93D mov eax, 0x832314
loc_002FA942:
    c.esi = R32(c.esi + 0x224u);  // 002FA942 mov esi, [esi+0x224]
    Push(c, c.eax);  // 002FA948 push eax
    Push(c, c.esi);  // 002FA949 push esi
    Push(c, 0x832110u);  // 002FA94A push 0x832110
    CallAt(c, 0x002A93D0, 0x002FA954);  // 002FA94F call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002FA954 add esp, 0x0C
loc_002FA957:
    c.esi = Pop(c);  // 002FA957 pop esi
loc_002FA958:
    return Ret(c);  // 002FA958 ret
}

// GScr_GetActorThreatBias: an entity handle's actor (+0x244): a float from its team's bias bits (the team's bit through 0x1fa570 and 0x1fa510 over the three other teams) on the x87 stack; the constant at 0x83eafc for a bad handle or no actor
void GScr_GetActorThreatBias(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F9080 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9084 mov eax, ecx
    c.esp = c.esp - 0x14u;  // 002F9086 sub esp, 0x14
    c.eax = c.eax & 0xFFFu;  // 002F9089 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 002F9093 push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F90B1;  // 002F9094 jnl 0x002F90B1
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9096 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F909D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F90B1;  // 002F90A2 jnz 0x002F90B1
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F90A4 mov eax, [eax*8+0x97A968]
    c.ebx = 0u;  // 002F90AB xor ebx, ebx
    if (c.eax != c.ebx) goto loc_002F90BC;  // 002F90AF jnz 0x002F90BC
loc_002F90B1:
    x87_push(c, double(F(0x83EAFCu)));  // 002F90B1 fld [0x0083EAFC]
    c.ebx = Pop(c);  // 002F90B7 pop ebx
    c.esp = c.esp + 0x14u;  // 002F90B8 add esp, 0x14
    return Ret(c);  // 002F90BB ret
loc_002F90BC:
    Push(c, c.edi);  // 002F90BC push edi
    c.edi = R32(c.eax + 0x244u);  // 002F90BD mov edi, [eax+0x244]
    if (c.edi == c.ebx) {  // 002F90C5 jnz 0x002F90D3
        x87_push(c, double(F(0x83EAFCu)));  // 002F90C7 fld [0x0083EAFC]
        c.edi = Pop(c);  // 002F90CD pop edi
        c.ebx = Pop(c);  // 002F90CE pop ebx
        c.esp = c.esp + 0x14u;  // 002F90CF add esp, 0x14
        return Ret(c);  // 002F90D2 ret
    }
    c.eax = R32(c.edi + 0x4u);  // 002F90D3 mov eax, [edi+0x04]
    Push(c, c.ebp);  // 002F90D6 push ebp
    Push(c, c.esi);  // 002F90D7 push esi
    c.esi = 0x1u;  // 002F90D8 mov esi, 0x01
    W32(c.esp + 0x18u, c.esi);  // 002F90DD mov [esp+0x18], esi
    W32(c.esp + 0x10u, c.ebx);  // 002F90E1 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, 0x2u);  // 002F90E5 mov dword ptr [esp+0x14], 0x02
    W32(c.esp + 0x1Cu, c.ebx);  // 002F90ED mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 002F90F1 mov [esp+0x20], ebx
    c.ebp = R32(c.esp + c.eax * 4 + 0x10u);  // 002F90F5 mov ebp, [esp+eax*4+0x10]
    c.ecx = c.ebp;  // 002F90F9 mov ecx, ebp
    c.esi = c.esi << (c.ecx & 31);  // 002F90FB shl esi, cl
    CallAt(c, 0x001FA570, 0x002F9102);  // 002F90FD call 0x001FA570
    if (c.eax == 0) {  // 002F9104 jnz 0x002F9114
        x87_push(c, double(F(0x83EE84u)));  // 002F9106 fld [0x0083EE84]
        c.esi = Pop(c);  // 002F910C pop esi
        c.ebp = Pop(c);  // 002F910D pop ebp
        c.edi = Pop(c);  // 002F910E pop edi
        c.ebx = Pop(c);  // 002F910F pop ebx
        c.esp = c.esp + 0x14u;  // 002F9110 add esp, 0x14
        return Ret(c);  // 002F9113 ret
    }
    ua = c.ebp; ub = c.ebx;
    LoadSS(c, 4, R32(0x83EE84u));  // 002F9116 movss xmm4, dword ptr [0x0083EE84]
    W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 002F911E movss [esp+0x28], xmm4
    if (ua == ub) {  // 002F9124 jnz 0x002F9134
        x87_push(c, double(F(0x83EAFCu)));  // 002F9126 fld [0x0083EAFC]
        c.esi = Pop(c);  // 002F912C pop esi
        c.ebp = Pop(c);  // 002F912D pop ebp
        c.edi = Pop(c);  // 002F912E pop edi
        c.ebx = Pop(c);  // 002F912F pop ebx
        c.esp = c.esp + 0x14u;  // 002F9130 add esp, 0x14
        return Ret(c);  // 002F9133 ret
    }
    c.edi = R32(c.edi);  // 002F9134 mov edi, [edi]
    LoadSS(c, 5, R32(c.edi + 0x140u));  // 002F9136 movss xmm5, dword ptr [edi+0x140]
    LoadSS(c, 6, R32(c.edi + 0x144u));  // 002F913E movss xmm6, dword ptr [edi+0x144]
    LoadSS(c, 7, R32(c.edi + 0x148u));  // 002F9146 movss xmm7, dword ptr [edi+0x148]
    CallAt(c, 0x001FA570, 0x002F9153);  // 002F914E call 0x001FA570
    c.ebp = c.eax;  // 002F9153 mov ebp, eax
    if (c.ebp == c.ebx) goto loc_002F9206;  // 002F9157 jz 0x002F9206
    c.ebx = R32(c.edi + 0x240u);  // 002F915D mov ebx, [edi+0x240]
loc_002F9163:
    c.eax = R32(0x985378u);  // 002F9163 mov eax, [0x00985378]
    c.ecx = c.ebp;  // 002F9168 mov ecx, ebp
    c.ecx = c.ecx - c.eax;  // 002F916A sub ecx, eax
    c.eax = 0x2AAAAAABu;  // 002F916C mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002F9171 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 002F9173 sar edx, 0x04
    c.eax = c.edx;  // 002F9176 mov eax, edx
    c.eax = c.eax >> 31u;  // 002F9178 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 002F917B add eax, edx
    c.ecx = c.eax + c.eax * 4;  // 002F917D lea ecx, [eax+eax*4]
    c.ecx = c.ecx << 4u;  // 002F9180 shl ecx, 0x04
    c.eax = R32(c.ecx + c.ebx * 1 + 0x868u);  // 002F9183 mov eax, [ecx+ebx*1+0x868]
    if (int32_t(c.eax) <= 0) goto loc_002F91ED;  // 002F918C jle 0x002F91ED
    c.eax = R32(c.ebp);  // 002F918E mov eax, [ebp]
    if ((uint32_t(R8(c.eax + 0x2A4u)) & 0x2u) != 0) goto loc_002F91ED;  // 002F9198 jnz 0x002F91ED
    c.ecx = R32(c.ebp + 0x30u);  // 002F919A mov ecx, [ebp+0x30]
    if (c.ecx != 0) goto loc_002F91ED;  // 002F919F jnz 0x002F91ED
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 002F91A1 movss xmm0, dword ptr [eax+0x140]
    LoadSS(c, 2, R32(c.eax + 0x148u));  // 002F91A9 movss xmm2, dword ptr [eax+0x148]
    LoadSS(c, 1, R32(c.eax + 0x144u));  // 002F91B1 movss xmm1, dword ptr [eax+0x144]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 002F91B9 subss xmm0, xmm5
    c.xmm[3] = c.xmm[0];  // 002F91BD movaps xmm3, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[6].f[0];  // 002F91C0 subss xmm1, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[7].f[0];  // 002F91C4 subss xmm2, xmm7
    c.xmm[0] = c.xmm[2];  // 002F91C8 movaps xmm0, xmm2
    c.xmm[2] = c.xmm[1];  // 002F91CB movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002F91CE mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 002F91D2 mulss xmm0, xmm0
    c.xmm[1] = c.xmm[3];  // 002F91D6 movaps xmm1, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002F91D9 addss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 002F91DD mulss xmm1, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002F91E1 addss xmm0, xmm1
    if (!(c.xmm[4].f[0] > c.xmm[0].f[0])) goto loc_002F91ED;  // 002F91E8 jbe 0x002F91ED
    c.xmm[4] = c.xmm[0];  // 002F91EA movaps xmm4, xmm0
loc_002F91ED:
    c.edi = c.esi;  // 002F91ED mov edi, esi
    c.eax = c.ebp;  // 002F91EF mov eax, ebp
    CallAt(c, 0x001FA510, 0x002F91F6);  // 002F91F1 call 0x001FA510
    c.ebp = c.eax;  // 002F91F6 mov ebp, eax
    if (c.ebp != 0) goto loc_002F9163;  // 002F91FA jnz 0x002F9163
    W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 002F9200 movss [esp+0x28], xmm4
loc_002F9206:
    x87_push(c, double(F(c.esp + 0x28u)));  // 002F9206 fld [esp+0x28]
    c.esi = Pop(c);  // 002F920A pop esi
    c.ebp = Pop(c);  // 002F920B pop ebp
    c.edi = Pop(c);  // 002F920C pop edi
    c.ebx = Pop(c);  // 002F920D pop ebx
    c.esp = c.esp + 0x14u;  // 002F920E add esp, 0x14
    return Ret(c);  // 002F9211 ret
}

// GScr_EntityPlayFx: an entity handle's effect from the script arguments (0x11d5d0, 0x11d600 with 0x9655a4): the three tag names 0x831f70, 0x831f68, 0x831f60 looked up (0x2c39a0), the time scaled (0x83eb9c, 0x83eb24, truncated) and the effect started (0x2770f0); an error (0x2a93d0) for a bad tag; the script string released (0x11d640)
void GScr_EntityPlayFx(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00300160 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00300164 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00300166 and eax, 0xFFF
    c.esp = c.esp - 0x8u;  // 0030016B sub esp, 0x08
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030030F;  // 00300173 jnl 0x0030030F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00300179 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00300180 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030030F;  // 00300185 jnz 0x0030030F
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0030018B mov eax, [eax*8+0x97A968]
    ua = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 00300194 mov [esp+0x04], eax
    if (ua == 0) goto loc_0030030F;  // 00300198 jz 0x0030030F
    Push(c, c.ebp);  // 0030019E push ebp
    Push(c, c.esi);  // 0030019F push esi
    Push(c, c.edi);  // 003001A0 push edi
    Push(c, 0x0u);  // 003001A1 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 003001A3 lea ecx, [esp+0x1C]
    c.ebp = 0x1u;  // 003001A7 mov ebp, 0x01
    CallAt(c, 0x0011D5D0, 0x003001B1);  // 003001AC call 0x0011D5D0
    Push(c, 0x9655A4u);  // 003001B1 push 0x9655A4
    c.ecx = c.esp + 0x1Cu;  // 003001B6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D600, 0x003001BF);  // 003001BA call 0x0011D600
    c.eax = R32(c.esp + 0x18u);  // 003001BF mov eax, [esp+0x18]
    if (c.eax == 0) goto loc_003001D1;  // 003001C5 jz 0x003001D1
    c.eax = c.eax + 0x6u;  // 003001C7 add eax, 0x06
    if (c.eax == 0) goto loc_003001D1;  // 003001CA jz 0x003001D1
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00300214;  // 003001CF jnz 0x00300214
loc_003001D1:
    Push(c, c.ebx);  // 003001D1 push ebx
    Push(c, 0x0u);  // 003001D2 push 0x00
    Push(c, 0x1u);  // 003001D4 push 0x01
    Push(c, 0x230u);  // 003001D6 push 0x230
    Push(c, 0x831F70u);  // 003001DB push 0x831F70
    c.ebx = 0x2u;  // 003001E0 mov ebx, 0x02
    CallAt(c, 0x002C39A0, 0x003001EA);  // 003001E5 call 0x002C39A0
    Push(c, 0x0u);  // 003001EA push 0x00
    Push(c, 0x1u);  // 003001EC push 0x01
    Push(c, 0x230u);  // 003001EE push 0x230
    Push(c, 0x831F68u);  // 003001F3 push 0x831F68
    CallAt(c, 0x002C39A0, 0x003001FD);  // 003001F8 call 0x002C39A0
    Push(c, 0x0u);  // 003001FD push 0x00
    Push(c, 0x1u);  // 003001FF push 0x01
    Push(c, 0x230u);  // 00300201 push 0x230
    Push(c, 0x831F60u);  // 00300206 push 0x831F60
    CallAt(c, 0x002C39A0, 0x00300210);  // 0030020B call 0x002C39A0
    c.esp = c.esp + 0x30u;  // 00300210 add esp, 0x30
    c.ebx = Pop(c);  // 00300213 pop ebx
loc_00300214:
    c.eax = R32(c.esp + 0x1Cu);  // 00300214 mov eax, [esp+0x1C]
    c.eax = R32(c.eax);  // 00300218 mov eax, [eax]
    if (c.eax != 0) {  // 0030021C jz 0x00300223
        c.esi = c.eax + 0x6u;  // 0030021E lea esi, [eax+0x06]
        goto loc_00300225;  // 00300221 jmp 0x00300225
    }
    c.esi = 0u;  // 00300223 xor esi, esi
loc_00300225:
    c.edi = 0x831F70u;  // 00300225 mov edi, 0x831F70
    c.ecx = 0x8u;  // 0030022A mov ecx, 0x08
    c.edx = 0u;  // 0030022F xor edx, edx
    ua = c.edx;
    RepeCmpsb(c, ua);  // 00300231 repe cmpsb
    if (ua == 0) {  // 00300233 jnz 0x0030023C
        c.ebp = 0x1u;  // 00300235 mov ebp, 0x01
        goto loc_0030027E;  // 0030023A jmp 0x0030027E
    }
    if (c.eax != 0) {  // 0030023E jz 0x00300245
        c.esi = c.eax + 0x6u;  // 00300240 lea esi, [eax+0x06]
        goto loc_00300247;  // 00300243 jmp 0x00300247
    }
    c.esi = 0u;  // 00300245 xor esi, esi
loc_00300247:
    c.edi = 0x831F68u;  // 00300247 mov edi, 0x831F68
    c.ecx = 0x5u;  // 0030024C mov ecx, 0x05
    c.edx = 0u;  // 00300251 xor edx, edx
    ua = c.edx;
    RepeCmpsb(c, ua);  // 00300253 repe cmpsb
    if (ua == 0) {  // 00300255 jnz 0x0030025E
        c.ebp = 0x2u;  // 00300257 mov ebp, 0x02
        goto loc_0030027E;  // 0030025C jmp 0x0030027E
    }
    if (c.eax != 0) {  // 00300260 jz 0x00300267
        c.esi = c.eax + 0x6u;  // 00300262 lea esi, [eax+0x06]
        goto loc_00300269;  // 00300265 jmp 0x00300269
    }
    c.esi = 0u;  // 00300267 xor esi, esi
loc_00300269:
    c.edi = 0x831F60u;  // 00300269 mov edi, 0x831F60
    c.ecx = 0x6u;  // 0030026E mov ecx, 0x06
    c.eax = 0u;  // 00300273 xor eax, eax
    ua = c.eax;
    RepeCmpsb(c, ua);  // 00300275 repe cmpsb
    if (ua != 0) goto loc_0030027E;  // 00300277 jnz 0x0030027E
    c.ebp = 0x3u;  // 00300279 mov ebp, 0x03
loc_0030027E:
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0030027E movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 00300284 mulss xmm0, [0x0083EB9C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);  // 0030028C addss xmm0, [0x0083EB24]
    c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00300294 cvttss2si edi, xmm0
    ua = c.edi;
    W32(c.esp + 0xCu, c.edi);  // 0030029A mov [esp+0x0C], edi
    if (int32_t(ua) >= 0) {  // 0030029E jl 0x003002A8
        if (int32_t(c.edi) <= int32_t(0xEA60u)) goto loc_003002C5;  // 003002A6 jle 0x003002C5
    }
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 003002A8 fild [esp+0x0C]
    c.esp = c.esp - 0x8u;  // 003002AC sub esp, 0x08
    { uint32_t ea = (uint32_t)(0x83EB4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003002AF fmul [0x0083EB4C]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 003002B5 fstp [esp]
    Push(c, 0x831F38u);  // 003002B8 push 0x831F38
    CallAt(c, 0x002A93D0, 0x003002C2);  // 003002BD call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 003002C2 add esp, 0x0C
loc_003002C5:
    c.esi = c.ebp;  // 003002C5 mov esi, ebp
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x7Cu));  // 003002C7 imul esi, esi, 0x7C
    c.esi = c.esi + 0x975B44u;  // 003002CA add esi, 0x975B44
    CallAt(c, 0x002770F0, 0x003002D5);  // 003002D0 call 0x002770F0
    c.eax = R32(c.esp + 0x10u);  // 003002D5 mov eax, [esp+0x10]
    c.ecx = R32(c.eax + 0x23Cu);  // 003002D9 mov ecx, [eax+0x23C]
    W32(c.ecx + 0x4F4u, c.ebp);  // 003002DF mov [ecx+0x4F4], ebp
    c.edx = R32(c.eax + 0x23Cu);  // 003002E5 mov edx, [eax+0x23C]
    c.ecx = R32(0x98540Cu);  // 003002EB mov ecx, [0x0098540C]
    W32(c.edx + 0x4F8u, c.ecx);  // 003002F1 mov [edx+0x4F8], ecx
    c.edx = R32(c.eax + 0x23Cu);  // 003002F7 mov edx, [eax+0x23C]
    c.ecx = c.esp + 0x18u;  // 003002FD lea ecx, [esp+0x18]
    W32(c.edx + 0x4FCu, c.edi);  // 00300301 mov [edx+0x4FC], edi
    CallAt(c, 0x0011D640, 0x0030030C);  // 00300307 call 0x0011D640
    c.edi = Pop(c);  // 0030030C pop edi
    c.esi = Pop(c);  // 0030030D pop esi
    c.ebp = Pop(c);  // 0030030E pop ebp
loc_0030030F:
    c.esp = c.esp + 0x8u;  // 0030030F add esp, 0x08
    return Ret(c);  // 00300312 ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(00029380) { Bounds_AddPoint4(ctx); }
DECOMP_FUNC(002F5F90) { GScr_SetDvarTimer(ctx); }
DECOMP_FUNC(002F9080) { GScr_GetActorThreatBias(ctx); }
DECOMP_FUNC(002FA830) { GScr_SetEntityHealthFraction(ctx); }
DECOMP_FUNC(00300160) { GScr_EntityPlayFx(ctx); }
DECOMP_FUNC(00313E40) { InGameScreens_LayoutOverlay(ctx); }

// ---- from scr_builtins.cpp ----
// Small script-side functions: the field setters and getters the script's builtins call (a value clamped into a
// structure, an entity's flags through its handle), the waits that count down, a script object's text kept in a
// chain of 0xfc-byte blocks, and the script variable bookkeeping around them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {

uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

uint32_t R32_scr_builtins(uint32_t a) { return kernel::R32(a); }
void W32_scr_builtins(uint32_t a, uint32_t v) { kernel::W32(a, v); }
}  // namespace

// ScrWait_TickFrames (ecx the wait; one argument, popped): one frame less to wait (+0x14); at 0 or below the wait is
// done (+0x0c set) and 2 is returned, else 0
void ScrWait_TickFrames(X86Context& c) {
    c.eax = R32_scr_builtins(c.ecx + 0x14) - 1;
    W32_scr_builtins(c.ecx + 0x14, c.eax);
    if (int32_t(c.eax) > 0) {
        c.eax = 0;
    } else {
        kernel::G<uint8_t>(c.ecx + 0x0C) = 1;
        c.eax = 2;
    }
    c.esp += 8;
}

// ScrField_Compare (a, b, c): 0x2b9a30 (stdcall, a and c; eax 1 when a's or b's first word is 0, else 0)
void ScrField_Compare(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.edx = R32_scr_builtins(esp0 + 4);
    const uint32_t first = R32_scr_builtins(c.edx);
    c.eax = 0;
    c.ecx = R32_scr_builtins(esp0 + 8);
    W32_scr_builtins(esp0 - 4, c.esi);
    const uint32_t esi0 = c.esi;
    if (first == 0 || R32_scr_builtins(c.ecx) == 0) c.eax = 1;
    c.esi = R32_scr_builtins(esp0 + 0x0C);
    c.esp = esp0 - 4;
    Raw(0x002B9A30, {c.edx, c.esi}, 0x002FAF36);
    c.esi = esi0;
    c.esp = esp0;
}

// ScrField_GetIndexOrDefault (out): 0x2f6160's value, or 0x8dda38's when it gives -1
void ScrField_GetIndexOrDefault(X86Context& c) {
    Raw(0x002F6160, {}, 0x002FB605);
    c.ecx = c.eax;
    c.eax = R32_scr_builtins(c.esp + 4);
    if (c.ecx == 0xFFFFFFFFu) c.ecx = R32_scr_builtins(0x008DDA38);
    W32_scr_builtins(c.eax, c.ecx);
}

// ScrString_FromConfigName (out string, name): the out string (0x11eb50, ecx the string) made from the entry 0x2984f0
// finds by name in the table at 0x95f5d8: its +0x08 text, or +0x0c when that is empty, or none. Returns the string
void ScrString_FromConfigName(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi;
    W32_scr_builtins(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    c.eax = R32_scr_builtins(esp0 + 8);
    const uint32_t name = c.eax;
    c.eax = R32_scr_builtins(0x0095F5D8);
    c.esi = 0;
    Raw(0x002984F0, {name}, 0x002FD752);
    if (c.eax != 0) {
        c.esi = R32_scr_builtins(c.eax + 8);
        if (c.esi == 0) c.esi = R32_scr_builtins(c.eax + 0x0C);
    }
    const uint32_t text = c.esi;
    c.esi = R32_scr_builtins(esp0 + 4);
    c.ecx = c.esi;
    Raw(0x0011EB50, {text}, 0x002FD76C);
    c.eax = c.esi;
    c.esi = esi0;
    c.esp = esp0;
}

// the level's name map (0x95f4e0 +0x350): the node 0x14e40 finds for the key (the argument's address in ecx, the
// result's slot in eax), made by 0x14ed0 when there is none. Returns the node
uint32_t NameMapNode(X86Context& c, uint32_t s, uint32_t esp0, uint32_t ret1, uint32_t ret2, bool* made = nullptr) {
    c.esi = R32_scr_builtins(0x0095F4E0) + 0x350;
    c.ecx = esp0 + 4;
    c.eax = s + 4;
    Raw(0x00014E40, {}, ret1);
    c.eax = R32_scr_builtins(s + 4);
    if (c.eax != R32_scr_builtins(c.esi + 8)) return c.eax;
    c.eax = R32_scr_builtins(esp0 + 4);
    c.ecx = s + 4;
    c.edx = s + 0x0C;
    W32_scr_builtins(s + 4, c.eax);
    W32_scr_builtins(s + 8, 0);
    Raw(0x00014ED0, {c.edx, c.ecx}, ret2);
    if (made) *made = true;
    c.eax = R32_scr_builtins(c.eax);
    return c.eax;
}

// NameMap_Get (key): the value (+0x0c) of the key's node in the level's name map, made when there is none
void NameMap_Get(X86Context& c) {
    const uint32_t esp0 = c.esp, s = esp0 - 0x14, esi0 = c.esi;
    W32_scr_builtins(s, c.esi);
    c.esp = s;
    const uint32_t node = NameMapNode(c, s, esp0, 0x003000AD, 0x003000D5);
    c.eax = R32_scr_builtins(node + 0x0C);
    c.esi = esi0;
    c.esp = esp0;
}

// NameMap_Set (key, value): the value set in the key's node of the level's name map, made when there is none
void NameMap_Set(X86Context& c) {
    const uint32_t esp0 = c.esp, s = esp0 - 0x14, esi0 = c.esi;
    W32_scr_builtins(s, c.esi);
    c.esp = s;
    bool made = false;
    const uint32_t node = NameMapNode(c, s, esp0, 0x003000FD, 0x00300125, &made);
    if (made) {
        c.ecx = R32_scr_builtins(esp0 + 8);
        W32_scr_builtins(node + 0x0C, c.ecx);
    } else {
        c.edx = R32_scr_builtins(esp0 + 8);
        W32_scr_builtins(node + 0x0C, c.edx);
    }
    c.esi = esi0;
    c.esp = esp0;
}
}  // namespace
DECOMP_FUNC(002F5620) {
    decomp::ScrWait_TickFrames(ctx);
}
DECOMP_FUNC(002FAF10) {
    decomp::ScrField_Compare(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FB600) {
    decomp::ScrField_GetIndexOrDefault(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FD740) {
    decomp::ScrString_FromConfigName(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00300090) {
    decomp::NameMap_Get(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(003000E0) {
    decomp::NameMap_Set(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from scr_eh_small.cpp ----
// Small script functions with C++ exception frames: script strings got through the script imports, call records,
// key tables and key array maps, entity script fields and spawns. Each keeps the game's SEH frame (fs:[0]).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// ScrHandle_GetString2AA0: the script string the import 0x0922aa0 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2AA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119A80 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119A82 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119A87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119A8D push eax
    W32(c.fs_base, c.esp);  // 00119A8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119A95 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119A98 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119A9F mov eax, [ecx]
    Push(c, c.esi);  // 00119AA1 push esi
    Push(c, c.eax);  // 00119AA2 push eax
    c.ecx = c.esp + 0xCu;  // 00119AA3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119AA7 push ecx
    CallAt(c, R32(0x922AA0u), 0x00119AAE);  // 00119AA8 call [0x00922AA0]
    c.esp = c.esp + 0x8u;  // 00119AAE add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119AB1 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119AB5 push eax
    c.ecx = c.esi;  // 00119AB6 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119AB8 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119AC5);  // 00119AC0 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00119AC5 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119AC9 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119AD1 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119ADB);  // 00119AD6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119ADB mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119ADF mov eax, esi
    c.esi = Pop(c);  // 00119AE1 pop esi
    W32(c.fs_base, c.ecx);  // 00119AE2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119AE9 add esp, 0x14
    return Ret(c, 0x4);  // 00119AEC ret 0x04
}

// ScrHandle_GetString2AE0: the script string the import 0x0922ae0 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2AE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119B70 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119B72 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119B77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119B7D push eax
    W32(c.fs_base, c.esp);  // 00119B7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119B85 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119B88 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119B8F mov eax, [ecx]
    Push(c, c.esi);  // 00119B91 push esi
    Push(c, c.eax);  // 00119B92 push eax
    c.ecx = c.esp + 0xCu;  // 00119B93 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119B97 push ecx
    CallAt(c, R32(0x922AE0u), 0x00119B9E);  // 00119B98 call [0x00922AE0]
    c.esp = c.esp + 0x8u;  // 00119B9E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119BA1 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119BA5 push eax
    c.ecx = c.esi;  // 00119BA6 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119BA8 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119BB5);  // 00119BB0 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00119BB5 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119BB9 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119BC1 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119BCB);  // 00119BC6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119BCB mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119BCF mov eax, esi
    c.esi = Pop(c);  // 00119BD1 pop esi
    W32(c.fs_base, c.ecx);  // 00119BD2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119BD9 add esp, 0x14
    return Ret(c, 0x4);  // 00119BDC ret 0x04
}

// ScrHandle_GetString2AE8: the script string the import 0x0922ae8 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2AE8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119BE0 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119BE2 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119BE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119BED push eax
    W32(c.fs_base, c.esp);  // 00119BEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119BF5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119BF8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119BFF mov eax, [ecx]
    Push(c, c.esi);  // 00119C01 push esi
    Push(c, c.eax);  // 00119C02 push eax
    c.ecx = c.esp + 0xCu;  // 00119C03 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119C07 push ecx
    CallAt(c, R32(0x922AE8u), 0x00119C0E);  // 00119C08 call [0x00922AE8]
    c.esp = c.esp + 0x8u;  // 00119C0E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119C11 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119C15 push eax
    c.ecx = c.esi;  // 00119C16 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119C18 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119C25);  // 00119C20 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00119C25 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119C29 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119C31 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119C3B);  // 00119C36 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119C3B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119C3F mov eax, esi
    c.esi = Pop(c);  // 00119C41 pop esi
    W32(c.fs_base, c.ecx);  // 00119C42 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119C49 add esp, 0x14
    return Ret(c, 0x4);  // 00119C4C ret 0x04
}

// ScrHandle_GetString2B10: the script string the import 0x0922b10 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2B10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119C90 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119C92 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119C97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119C9D push eax
    W32(c.fs_base, c.esp);  // 00119C9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119CA5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119CA8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119CAF mov eax, [ecx]
    Push(c, c.esi);  // 00119CB1 push esi
    Push(c, c.eax);  // 00119CB2 push eax
    c.ecx = c.esp + 0xCu;  // 00119CB3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119CB7 push ecx
    CallAt(c, R32(0x922B10u), 0x00119CBE);  // 00119CB8 call [0x00922B10]
    c.esp = c.esp + 0x8u;  // 00119CBE add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119CC1 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119CC5 push eax
    c.ecx = c.esi;  // 00119CC6 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119CC8 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119CD5);  // 00119CD0 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00119CD5 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119CD9 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119CE1 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119CEB);  // 00119CE6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119CEB mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119CEF mov eax, esi
    c.esi = Pop(c);  // 00119CF1 pop esi
    W32(c.fs_base, c.ecx);  // 00119CF2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119CF9 add esp, 0x14
    return Ret(c, 0x4);  // 00119CFC ret 0x04
}

// ScrHandle_GetString2B28: the script string the import 0x0922b28 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2B28(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119DE0 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119DE2 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119DE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119DED push eax
    W32(c.fs_base, c.esp);  // 00119DEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119DF5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119DF8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119DFF mov eax, [ecx]
    Push(c, c.esi);  // 00119E01 push esi
    Push(c, c.eax);  // 00119E02 push eax
    c.ecx = c.esp + 0xCu;  // 00119E03 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119E07 push ecx
    CallAt(c, R32(0x922B28u), 0x00119E0E);  // 00119E08 call [0x00922B28]
    c.esp = c.esp + 0x8u;  // 00119E0E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119E11 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119E15 push eax
    c.ecx = c.esi;  // 00119E16 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119E18 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119E25);  // 00119E20 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00119E25 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119E29 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119E31 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119E3B);  // 00119E36 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119E3B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119E3F mov eax, esi
    c.esi = Pop(c);  // 00119E41 pop esi
    W32(c.fs_base, c.ecx);  // 00119E42 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119E49 add esp, 0x14
    return Ret(c, 0x4);  // 00119E4C ret 0x04
}

// ScrHandle_GetString2B48: the script string the import 0x0922b48 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2B48(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119E50 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119E52 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119E57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119E5D push eax
    W32(c.fs_base, c.esp);  // 00119E5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119E65 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119E68 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119E6F mov eax, [ecx]
    Push(c, c.esi);  // 00119E71 push esi
    Push(c, c.eax);  // 00119E72 push eax
    c.ecx = c.esp + 0xCu;  // 00119E73 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119E77 push ecx
    CallAt(c, R32(0x922B48u), 0x00119E7E);  // 00119E78 call [0x00922B48]
    c.esp = c.esp + 0x8u;  // 00119E7E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119E81 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119E85 push eax
    c.ecx = c.esi;  // 00119E86 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119E88 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119E95);  // 00119E90 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00119E95 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119E99 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119EA1 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119EAB);  // 00119EA6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119EAB mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119EAF mov eax, esi
    c.esi = Pop(c);  // 00119EB1 pop esi
    W32(c.fs_base, c.ecx);  // 00119EB2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119EB9 add esp, 0x14
    return Ret(c, 0x4);  // 00119EBC ret 0x04
}

// ScrHandle_GetString2B50: the script string the import 0x0922b50 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2B50(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00119EF0 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 00119EF2 push 0x33B011
    c.eax = R32(c.fs_base);  // 00119EF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00119EFD push eax
    W32(c.fs_base, c.esp);  // 00119EFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00119F05 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00119F08 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 00119F0F mov eax, [ecx]
    Push(c, c.esi);  // 00119F11 push esi
    Push(c, c.eax);  // 00119F12 push eax
    c.ecx = c.esp + 0xCu;  // 00119F13 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00119F17 push ecx
    CallAt(c, R32(0x922B50u), 0x00119F1E);  // 00119F18 call [0x00922B50]
    c.esp = c.esp + 0x8u;  // 00119F1E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00119F21 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00119F25 push eax
    c.ecx = c.esi;  // 00119F26 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00119F28 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00119F35);  // 00119F30 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00119F35 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00119F39 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00119F41 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00119F4B);  // 00119F46 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00119F4B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00119F4F mov eax, esi
    c.esi = Pop(c);  // 00119F51 pop esi
    W32(c.fs_base, c.ecx);  // 00119F52 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00119F59 add esp, 0x14
    return Ret(c, 0x4);  // 00119F5C ret 0x04
}

// ScrHandle_GetString2C18: the script string the import 0x0922c18 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2C18(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011A030 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 0011A032 push 0x33B011
    c.eax = R32(c.fs_base);  // 0011A037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A03D push eax
    W32(c.fs_base, c.esp);  // 0011A03E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011A045 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011A048 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011A04F mov eax, [ecx]
    Push(c, c.esi);  // 0011A051 push esi
    Push(c, c.eax);  // 0011A052 push eax
    c.ecx = c.esp + 0xCu;  // 0011A053 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011A057 push ecx
    CallAt(c, R32(0x922C18u), 0x0011A05E);  // 0011A058 call [0x00922C18]
    c.esp = c.esp + 0x8u;  // 0011A05E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011A061 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011A065 push eax
    c.ecx = c.esi;  // 0011A066 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011A068 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011A075);  // 0011A070 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0011A075 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011A079 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011A081 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011A08B);  // 0011A086 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011A08B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011A08F mov eax, esi
    c.esi = Pop(c);  // 0011A091 pop esi
    W32(c.fs_base, c.ecx);  // 0011A092 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011A099 add esp, 0x14
    return Ret(c, 0x4);  // 0011A09C ret 0x04
}

// ScrHandle_GetString2C28: the script string the import 0x0922c28 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2C28(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011A0D0 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 0011A0D2 push 0x33B011
    c.eax = R32(c.fs_base);  // 0011A0D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A0DD push eax
    W32(c.fs_base, c.esp);  // 0011A0DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011A0E5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011A0E8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011A0EF mov eax, [ecx]
    Push(c, c.esi);  // 0011A0F1 push esi
    Push(c, c.eax);  // 0011A0F2 push eax
    c.ecx = c.esp + 0xCu;  // 0011A0F3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011A0F7 push ecx
    CallAt(c, R32(0x922C28u), 0x0011A0FE);  // 0011A0F8 call [0x00922C28]
    c.esp = c.esp + 0x8u;  // 0011A0FE add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011A101 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011A105 push eax
    c.ecx = c.esi;  // 0011A106 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011A108 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011A115);  // 0011A110 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0011A115 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011A119 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011A121 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011A12B);  // 0011A126 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011A12B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011A12F mov eax, esi
    c.esi = Pop(c);  // 0011A131 pop esi
    W32(c.fs_base, c.ecx);  // 0011A132 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011A139 add esp, 0x14
    return Ret(c, 0x4);  // 0011A13C ret 0x04
}

// ScrHandle_GetString2C40: the script string the import 0x0922c40 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2C40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011A170 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 0011A172 push 0x33B011
    c.eax = R32(c.fs_base);  // 0011A177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A17D push eax
    W32(c.fs_base, c.esp);  // 0011A17E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011A185 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011A188 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011A18F mov eax, [ecx]
    Push(c, c.esi);  // 0011A191 push esi
    Push(c, c.eax);  // 0011A192 push eax
    c.ecx = c.esp + 0xCu;  // 0011A193 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011A197 push ecx
    CallAt(c, R32(0x922C40u), 0x0011A19E);  // 0011A198 call [0x00922C40]
    c.esp = c.esp + 0x8u;  // 0011A19E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011A1A1 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011A1A5 push eax
    c.ecx = c.esi;  // 0011A1A6 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011A1A8 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011A1B5);  // 0011A1B0 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0011A1B5 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011A1B9 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011A1C1 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011A1CB);  // 0011A1C6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011A1CB mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011A1CF mov eax, esi
    c.esi = Pop(c);  // 0011A1D1 pop esi
    W32(c.fs_base, c.ecx);  // 0011A1D2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011A1D9 add esp, 0x14
    return Ret(c, 0x4);  // 0011A1DC ret 0x04
}

// ScrValue_GetString267C: the script string the import 0x92267c gives for the second argument, copied into the result (first argument); the result returned
void ScrValue_GetString267C(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011A560 push 0xFFFFFFFF
    Push(c, 0x33B011u);  // 0011A562 push 0x33B011
    c.eax = R32(c.fs_base);  // 0011A567 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A56D push eax
    W32(c.fs_base, c.esp);  // 0011A56E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011A575 sub esp, 0x08
    c.eax = R32(c.esp + 0x1Cu);  // 0011A578 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 0011A57C push esi
    Push(c, c.eax);  // 0011A57D push eax
    c.ecx = c.esp + 0xCu;  // 0011A57E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011A582 push ecx
    W32(c.esp + 0xCu, 0x0u);  // 0011A583 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, R32(0x92267Cu), 0x0011A591);  // 0011A58B call [0x0092267C]
    c.esp = c.esp + 0x8u;  // 0011A591 add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011A594 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011A598 push eax
    c.ecx = c.esi;  // 0011A599 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011A59B mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011A5A8);  // 0011A5A3 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0011A5A8 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011A5AC mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011A5B4 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011A5BE);  // 0011A5B9 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011A5BE mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011A5C2 mov eax, esi
    c.esi = Pop(c);  // 0011A5C4 pop esi
    W32(c.fs_base, c.ecx);  // 0011A5C5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011A5CC add esp, 0x14
    return Ret(c);  // 0011A5CF ret
}

// ScrValue_GetString22D8: the script string filled by the import 0x9222d8 for the second argument, copied into the result (first argument); the result returned
void ScrValue_GetString22D8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011A6B0 push 0xFFFFFFFF
    Push(c, 0x33DD41u);  // 0011A6B2 push 0x33DD41
    c.eax = R32(c.fs_base);  // 0011A6B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A6BD push eax
    W32(c.fs_base, c.esp);  // 0011A6BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011A6C5 sub esp, 0x08
    Push(c, c.esi);  // 0011A6C8 push esi
    Push(c, 0x0u);  // 0011A6C9 push 0x00
    c.ecx = c.esp + 0x8u;  // 0011A6CB lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, 0x0u);  // 0011A6CF mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D5D0, 0x0011A6DC);  // 0011A6D7 call 0x0011D5D0
    c.eax = R32(c.esp + 0x20u);  // 0011A6DC mov eax, [esp+0x20]
    Push(c, c.eax);  // 0011A6E0 push eax
    c.ecx = c.esp + 0x8u;  // 0011A6E1 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0011A6E5 push ecx
    W32(c.esp + 0x1Cu, 0x1u);  // 0011A6E6 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x9222D8u), 0x0011A6F4);  // 0011A6EE call [0x009222D8]
    c.esi = R32(c.esp + 0x24u);  // 0011A6F4 mov esi, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0011A6F8 add esp, 0x08
    c.edx = c.esp + 0x4u;  // 0011A6FB lea edx, [esp+0x04]
    Push(c, c.edx);  // 0011A6FF push edx
    c.ecx = c.esi;  // 0011A700 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0011A707);  // 0011A702 call 0x0011D5E0
    c.ecx = c.esp + 0x4u;  // 0011A707 lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, 0x1u);  // 0011A70B mov dword ptr [esp+0x08], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011A713 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011A71D);  // 0011A718 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011A71D mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011A721 mov eax, esi
    c.esi = Pop(c);  // 0011A723 pop esi
    W32(c.fs_base, c.ecx);  // 0011A724 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011A72B add esp, 0x14
    return Ret(c);  // 0011A72E ret
}

// ScrLevel_Dtor: the script level object (vtable 0x7f5f4c) destroyed: its script strings (+0x194, +0x160, +0x114, +0xa4, +0x98, +0x64, +0x10) released and its block +0x130 freed, under its SEH frame
void ScrLevel_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011A9B0 push 0xFFFFFFFF
    Push(c, 0x33DFDCu);  // 0011A9B2 push 0x33DFDC
    c.eax = R32(c.fs_base);  // 0011A9B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011A9BD push eax
    W32(c.fs_base, c.esp);  // 0011A9BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011A9C5 push ecx
    Push(c, c.esi);  // 0011A9C6 push esi
    c.esi = c.ecx;  // 0011A9C7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011A9C9 mov [esp+0x04], esi
    W32(c.esi, 0x7F5F4Cu);  // 0011A9CD mov dword ptr [esi], 0x7F5F4C
    c.ecx = c.esi + 0x194u;  // 0011A9D3 lea ecx, [esi+0x194]
    W32(c.esp + 0x10u, 0x6u);  // 0011A9D9 mov dword ptr [esp+0x10], 0x06
    CallAt(c, 0x0011D640, 0x0011A9E6);  // 0011A9E1 call 0x0011D640
    c.ecx = c.esi + 0x160u;  // 0011A9E6 lea ecx, [esi+0x160]
    W8(c.esp + 0x10u, uint8_t(0x5u));  // 0011A9EC mov byte ptr [esp+0x10], 0x05
    CallAt(c, 0x0011D640, 0x0011A9F6);  // 0011A9F1 call 0x0011D640
    c.eax = R32(c.esi + 0x130u);  // 0011A9F6 mov eax, [esi+0x130]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x4u));  // 0011A9FE mov byte ptr [esp+0x10], 0x04
    if (ua != 0) {  // 0011AA03 jz 0x0011AA0E
        Push(c, c.eax);  // 0011AA05 push eax
        CallAt(c, 0x002F5E10, 0x0011AA0B);  // 0011AA06 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AA0B add esp, 0x04
    }
    c.ecx = c.esi + 0x114u;  // 0011AA0E lea ecx, [esi+0x114]
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011AA14 mov byte ptr [esp+0x10], 0x03
    CallAt(c, 0x0011D640, 0x0011AA1E);  // 0011AA19 call 0x0011D640
    c.ecx = c.esi + 0xA4u;  // 0011AA1E lea ecx, [esi+0xA4]
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011AA24 mov byte ptr [esp+0x10], 0x02
    CallAt(c, 0x0011D640, 0x0011AA2E);  // 0011AA29 call 0x0011D640
    c.ecx = c.esi + 0x98u;  // 0011AA2E lea ecx, [esi+0x98]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011AA34 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0011AA3E);  // 0011AA39 call 0x0011D640
    c.ecx = c.esi + 0x64u;  // 0011AA3E lea ecx, [esi+0x64]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011AA41 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0011AA4B);  // 0011AA46 call 0x0011D640
    c.ecx = c.esi + 0x10u;  // 0011AA4B lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011AA4E mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0011AA5B);  // 0011AA56 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0011AA5B mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011AA5F pop esi
    W32(c.fs_base, c.ecx);  // 0011AA60 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011AA67 add esp, 0x10
    return Ret(c);  // 0011AA6A ret
}

// ScrSystem_Dtor: the script system object (vtable 0x7f8b08) destroyed: its member +0x898 (0x45ec50) and blocks +0x880, +0x874 freed, then the base (0x11ad40), under its SEH frame
void ScrSystem_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011B130 push 0xFFFFFFFF
    Push(c, 0x33F1C4u);  // 0011B132 push 0x33F1C4
    c.eax = R32(c.fs_base);  // 0011B137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011B13D push eax
    W32(c.fs_base, c.esp);  // 0011B13E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011B145 push ecx
    Push(c, c.esi);  // 0011B146 push esi
    c.esi = c.ecx;  // 0011B147 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011B149 mov [esp+0x04], esi
    W32(c.esi, 0x7F8B08u);  // 0011B14D mov dword ptr [esi], 0x7F8B08
    c.ecx = c.esi + 0x898u;  // 0011B153 lea ecx, [esi+0x898]
    W32(c.esp + 0x10u, 0x2u);  // 0011B159 mov dword ptr [esp+0x10], 0x02
    CallAt(c, 0x0045EC50, 0x0011B166);  // 0011B161 call 0x0045EC50
    c.eax = R32(c.esi + 0x880u);  // 0011B166 mov eax, [esi+0x880]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011B16E mov byte ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0011B173 jz 0x0011B17E
        Push(c, c.eax);  // 0011B175 push eax
        CallAt(c, 0x002F5E10, 0x0011B17B);  // 0011B176 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B17B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x874u);  // 0011B17E mov eax, [esi+0x874]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011B186 mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 0011B18B jz 0x0011B196
        Push(c, c.eax);  // 0011B18D push eax
        CallAt(c, 0x002F5E10, 0x0011B193);  // 0011B18E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B193 add esp, 0x04
    }
    c.ecx = c.esi;  // 0011B196 mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011B198 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AD40, 0x0011B1A5);  // 0011B1A0 call 0x0011AD40
    c.ecx = R32(c.esp + 0x8u);  // 0011B1A5 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011B1A9 pop esi
    W32(c.fs_base, c.ecx);  // 0011B1AA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011B1B1 add esp, 0x10
    return Ret(c);  // 0011B1B4 ret
}

// ScrHandle_GetString2DC8: the script string the import 0x0922dc8 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2DC8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011B2D0 push 0xFFFFFFFF
    Push(c, 0x343101u);  // 0011B2D2 push 0x343101
    c.eax = R32(c.fs_base);  // 0011B2D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011B2DD push eax
    W32(c.fs_base, c.esp);  // 0011B2DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011B2E5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011B2E8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011B2EF mov eax, [ecx]
    Push(c, c.esi);  // 0011B2F1 push esi
    Push(c, c.eax);  // 0011B2F2 push eax
    c.ecx = c.esp + 0xCu;  // 0011B2F3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011B2F7 push ecx
    CallAt(c, R32(0x922DC8u), 0x0011B2FE);  // 0011B2F8 call [0x00922DC8]
    c.esp = c.esp + 0x8u;  // 0011B2FE add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011B301 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011B305 push eax
    c.ecx = c.esi;  // 0011B306 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011B308 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011B315);  // 0011B310 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0011B315 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011B319 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011B321 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011B32B);  // 0011B326 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011B32B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011B32F mov eax, esi
    c.esi = Pop(c);  // 0011B331 pop esi
    W32(c.fs_base, c.ecx);  // 0011B332 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011B339 add esp, 0x14
    return Ret(c, 0x4);  // 0011B33C ret 0x04
}

// ScrHandle_GetString2D28: the script string the import 0x0922d28 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2D28(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011CAE0 push 0xFFFFFFFF
    Push(c, 0x3586C1u);  // 0011CAE2 push 0x3586C1
    c.eax = R32(c.fs_base);  // 0011CAE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011CAED push eax
    W32(c.fs_base, c.esp);  // 0011CAEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0011CAF5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 0011CAF8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0011CAFF mov eax, [ecx]
    Push(c, c.esi);  // 0011CB01 push esi
    Push(c, c.eax);  // 0011CB02 push eax
    c.ecx = c.esp + 0xCu;  // 0011CB03 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0011CB07 push ecx
    CallAt(c, R32(0x922D28u), 0x0011CB0E);  // 0011CB08 call [0x00922D28]
    c.esp = c.esp + 0x8u;  // 0011CB0E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 0011CB11 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0011CB15 push eax
    c.ecx = c.esi;  // 0011CB16 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0011CB18 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0011CB25);  // 0011CB20 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0011CB25 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0011CB29 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011CB31 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0011CB3B);  // 0011CB36 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0011CB3B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011CB3F mov eax, esi
    c.esi = Pop(c);  // 0011CB41 pop esi
    W32(c.fs_base, c.ecx);  // 0011CB42 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0011CB49 add esp, 0x14
    return Ret(c, 0x4);  // 0011CB4C ret 0x04
}

// Scr_RegisterLevelVars: three level variables registered (import 0x9222e4) and the level's name set (import 0x922818) from the string 0x83b300
void Scr_RegisterLevelVars(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00121270 push 0xFFFFFFFF
    Push(c, 0x36B298u);  // 00121272 push 0x36B298
    c.eax = R32(c.fs_base);  // 00121277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0012127D push eax
    W32(c.fs_base, c.esp);  // 0012127E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00121285 push ecx
    Push(c, 0x8236F4u);  // 00121286 push 0x8236F4
    Push(c, 0x838E68u);  // 0012128B push 0x838E68
    CallAt(c, R32(0x9222E4u), 0x00121296);  // 00121290 call [0x009222E4]
    Push(c, 0x8236C4u);  // 00121296 push 0x8236C4
    Push(c, 0x838E34u);  // 0012129B push 0x838E34
    CallAt(c, R32(0x9222E4u), 0x001212A6);  // 001212A0 call [0x009222E4]
    Push(c, 0x8236B8u);  // 001212A6 push 0x8236B8
    Push(c, 0x832FB4u);  // 001212AB push 0x832FB4
    CallAt(c, R32(0x9222E4u), 0x001212B6);  // 001212B0 call [0x009222E4]
    c.esp = c.esp + 0x18u;  // 001212B6 add esp, 0x18
    Push(c, 0x83B300u);  // 001212B9 push 0x83B300
    c.ecx = c.esp + 0x4u;  // 001212BE lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x001212C7);  // 001212C2 call 0x0011EB50
    c.ecx = R32(0x922EECu);  // 001212C7 mov ecx, [0x00922EEC]
    c.eax = c.esp;  // 001212CD lea eax, [esp]
    Push(c, c.eax);  // 001212D0 push eax
    Push(c, c.ecx);  // 001212D1 push ecx
    W32(c.esp + 0x14u, 0x0u);  // 001212D2 mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922818u), 0x001212E0);  // 001212DA call [0x00922818]
    c.esp = c.esp + 0x8u;  // 001212E0 add esp, 0x08
    c.ecx = c.esp;  // 001212E3 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 001212E6 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001212F3);  // 001212EE call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 001212F3 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 001212F7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001212FE add esp, 0x10
    return Ret(c);  // 00121301 ret
}

// Scr_TraceDown: a trace from the point given straight down (the z offset from 0x83eeac and 0x83ec28) through the import 0x922414; the hit position written to the first argument
void Scr_TraceDown(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00121420 push 0xFFFFFFFF
    Push(c, 0x36B2AAu);  // 00121422 push 0x36B2AA
    c.eax = R32(c.fs_base);  // 00121427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0012142D push eax
    W32(c.fs_base, c.esp);  // 0012142E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00121435 sub esp, 0x3C
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 00121438 movss xmm0, dword ptr [esp+0x5C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EEACu);  // 0012143E addss xmm0, [0x0083EEAC]
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 00121446 movss xmm1, dword ptr [esp+0x58]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EC28u);  // 0012144C subss xmm0, [0x0083EC28]
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 00121454 movss xmm2, dword ptr [esp+0x54]
    Push(c, c.esi);  // 0012145A push esi
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0012145B movss [esp+0x08], xmm1
    c.ecx = R32(c.esp + 0x8u);  // 00121461 mov ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00121465 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0012146B movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0xCu);  // 00121473 mov edx, [esp+0x0C]
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 00121477 movss [esp+0x04], xmm2
    c.eax = R32(c.esp + 0x4u);  // 0012147D mov eax, [esp+0x04]
    c.esi = 0u;  // 00121481 xor esi, esi
    W32(c.esp + 0x14u, c.ecx);  // 00121483 mov [esp+0x14], ecx
    Push(c, c.esi);  // 00121487 push esi
    c.ecx = c.esp + 0x40u;  // 00121488 lea ecx, [esp+0x40]
    W32(c.esp + 0x14u, c.eax);  // 0012148C mov [esp+0x14], eax
    W32(c.esp + 0x1Cu, c.edx);  // 00121490 mov [esp+0x1C], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00121494 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0012149A movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001214A0 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.esi);  // 001214A6 mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 001214AA movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001214B0 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001214B6 movss [esp+0x3C], xmm0
    CallAt(c, 0x0011D5D0, 0x001214C1);  // 001214BC call 0x0011D5D0
    Push(c, c.esi);  // 001214C1 push esi
    Push(c, c.esi);  // 001214C2 push esi
    c.eax = c.esp + 0x18u;  // 001214C3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001214C7 push eax
    c.ecx = c.esp + 0x64u;  // 001214C8 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 001214CC push ecx
    c.edx = c.esp + 0x2Cu;  // 001214CD lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001214D1 push edx
    W32(c.esp + 0x5Cu, c.esi);  // 001214D2 mov [esp+0x5C], esi
    CallAt(c, R32(0x922414u), 0x001214DC);  // 001214D6 call [0x00922414]
    c.esi = R32(c.esp + 0x64u);  // 001214DC mov esi, [esp+0x64]
    c.ecx = R32(c.esp + 0x34u);  // 001214E0 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 001214E4 mov edx, [esp+0x38]
    c.eax = c.esi;  // 001214E8 mov eax, esi
    W32(c.eax, c.ecx);  // 001214EA mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 001214EC mov ecx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 001214F0 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 001214F3 mov [eax+0x08], ecx
    c.esp = c.esp + 0x14u;  // 001214F6 add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 001214F9 lea ecx, [esp+0x3C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 001214FD mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0012150A);  // 00121505 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 0012150A mov ecx, [esp+0x40]
    c.eax = c.esi;  // 0012150E mov eax, esi
    c.esi = Pop(c);  // 00121510 pop esi
    W32(c.fs_base, c.ecx);  // 00121511 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x48u;  // 00121518 add esp, 0x48
    return Ret(c);  // 0012151B ret
}

// Scr_SetArgFlags: the strings of the argument key 0xd786b4c gathered (0x11f5d0) and each entity among them given the flag 0x78b19de2 (import 0x9221a4)
void Scr_SetArgFlags(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00135ED0 push 0xFFFFFFFF
    Push(c, 0x36BB78u);  // 00135ED2 push 0x36BB78
    c.eax = R32(c.fs_base);  // 00135ED7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00135EDD push eax
    W32(c.fs_base, c.esp);  // 00135EDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00135EE5 sub esp, 0x0C
    Push(c, c.ebx);  // 00135EE8 push ebx
    Push(c, c.esi);  // 00135EE9 push esi
    c.ebx = 0u;  // 00135EEA xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00135EEC mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 00135EF0 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00135EF4 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00135EF8 mov [esp+0x10], ebx
    Push(c, c.ebx);  // 00135EFC push ebx
    c.ecx = c.esp + 0xCu;  // 00135EFD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00135F01 push ecx
    c.eax = 0xD786B4Cu;  // 00135F02 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00135F07 push eax
    c.edx = c.esp + 0x34u;  // 00135F08 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00135F0C push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00135F0D mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x00135F17);  // 00135F12 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x20u);  // 00135F17 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00135F1B xor eax, eax
    c.esp = c.esp + 0x10u;  // 00135F1D add esp, 0x10
    c.esi = 0u;  // 00135F20 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00135F24 setnle al
    if (c.eax == c.ebx) goto loc_00135F76;  // 00135F29 jz 0x00135F76
    goto loc_00135F30;  // 00135F2B jmp 0x00135F30
loc_00135F30:
    if (c.esi < c.ecx) {  // 00135F32 jnb 0x00135F3D
        c.eax = R32(c.esp + 0x8u);  // 00135F34 mov eax, [esp+0x08]
        c.eax = c.eax + c.esi * 4;  // 00135F38 lea eax, [eax+esi*4]
        goto loc_00135F55;  // 00135F3B jmp 0x00135F55
    }
    c.eax = c.esi + 0x1u;  // 00135F3D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00135F40 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00135F43 push ecx
    Push(c, c.eax);  // 00135F44 push eax
    c.ecx = c.esp + 0x10u;  // 00135F45 lea ecx, [esp+0x10]
    CallAt(c, 0x00015A90, 0x00135F4E);  // 00135F49 call 0x00015A90
    c.edx = R32(c.esp + 0x8u);  // 00135F4E mov edx, [esp+0x08]
    c.eax = c.edx + c.esi * 4;  // 00135F52 lea eax, [edx+esi*4]
loc_00135F55:
    c.eax = R32(c.eax);  // 00135F55 mov eax, [eax]
    Push(c, 0x78B19DE2u);  // 00135F57 push 0x78B19DE2
    Push(c, c.eax);  // 00135F5C push eax
    CallAt(c, R32(0x9221A4u), 0x00135F63);  // 00135F5D call [0x009221A4]
    c.ecx = R32(c.esp + 0x18u);  // 00135F63 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 00135F67 add esp, 0x08
    c.esi = c.esi + 1u;  // 00135F6A inc esi
    c.eax = 0u;  // 00135F6B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00135F6F setl al
    if (c.eax != c.ebx) goto loc_00135F30;  // 00135F74 jnz 0x00135F30
loc_00135F76:
    c.eax = R32(c.esp + 0x8u);  // 00135F76 mov eax, [esp+0x08]
    c.esi = Pop(c);  // 00135F7A pop esi
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00135F7B mov byte ptr [esp+0x18], bl
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);  // 00135F81 pop ebx
    if (ua != ub) {  // 00135F82 jz 0x00135F8D
        Push(c, c.eax);  // 00135F84 push eax
        CallAt(c, 0x002F5E10, 0x00135F8A);  // 00135F85 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00135F8A add esp, 0x04
    }
    c.ecx = c.esp + 0x20u;  // 00135F8D lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00135F91 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00135F9E);  // 00135F99 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00135F9E mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00135FA2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00135FA9 add esp, 0x18
    return Ret(c);  // 00135FAC ret
}

// Scr_CountArgMatches: the strings of the argument key 0xa106e9bd gathered (0x11f5d0) and each compared (0x119ef0, 0x11d7c0) with 0x824734
void Scr_CountArgMatches(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00138A40 push 0xFFFFFFFF
    Push(c, 0x36BE94u);  // 00138A42 push 0x36BE94
    c.eax = R32(c.fs_base);  // 00138A47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00138A4D push eax
    W32(c.fs_base, c.esp);  // 00138A4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00138A55 sub esp, 0x14
    Push(c, c.ebx);  // 00138A58 push ebx
    Push(c, c.ebp);  // 00138A59 push ebp
    Push(c, c.esi);  // 00138A5A push esi
    Push(c, c.edi);  // 00138A5B push edi
    c.edi = 0u;  // 00138A5C xor edi, edi
    W32(c.esp + 0x18u, c.edi);  // 00138A5E mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 00138A62 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 00138A66 mov [esp+0x20], edi
    Push(c, 0x82473Cu);  // 00138A6A push 0x82473C
    c.ecx = c.esp + 0x14u;  // 00138A6F lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.edi);  // 00138A73 mov [esp+0x30], edi
    CallAt(c, 0x0011EB50, 0x00138A7C);  // 00138A77 call 0x0011EB50
    Push(c, c.edi);  // 00138A7C push edi
    c.ecx = c.esp + 0x1Cu;  // 00138A7D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00138A81 push ecx
    c.eax = 0xA106E9BDu;  // 00138A82 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 00138A87 push eax
    c.edx = c.esp + 0x1Cu;  // 00138A88 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00138A8C push edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00138A8D mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011F5D0, 0x00138A97);  // 00138A92 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00138A97 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00138A9A lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00138A9E mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00138AA8);  // 00138AA3 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00138AA8 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00138AAC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00138AB0 setnle al
    if (c.eax == c.edi) goto loc_00138B6D;  // 00138AB5 jz 0x00138B6D
    c.esi = 0x1u;  // 00138ABB mov esi, 0x01
loc_00138AC0:
    c.ebp = c.esi - 0x1u;  // 00138AC0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00138AC5 jnb 0x00138AD0
        c.eax = R32(c.esp + 0x18u);  // 00138AC7 mov eax, [esp+0x18]
        c.ecx = c.edi + c.eax * 1;  // 00138ACB lea ecx, [edi+eax*1]
        goto loc_00138AE5;  // 00138ACE jmp 0x00138AE5
    }
    c.ecx = c.esi + 0x3u;  // 00138AD0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00138AD3 push ecx
    Push(c, c.esi);  // 00138AD4 push esi
    c.ecx = c.esp + 0x20u;  // 00138AD5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00138ADE);  // 00138AD9 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00138ADE mov edx, [esp+0x18]
    c.ecx = c.edi + c.edx * 1;  // 00138AE2 lea ecx, [edi+edx*1]
loc_00138AE5:
    c.eax = c.esp + 0x10u;  // 00138AE5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00138AE9 push eax
    CallAt(c, 0x00119EF0, 0x00138AEF);  // 00138AEA call 0x00119EF0
    Push(c, 0x824734u);  // 00138AEF push 0x824734
    Push(c, c.eax);  // 00138AF4 push eax
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00138AF5 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D7C0, 0x00138AFF);  // 00138AFA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00138AFF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00138B02 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00138B06 mov bl, al
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00138B08 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00138B12);  // 00138B0D call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00138B51;  // 00138B14 jz 0x00138B51
    if (c.ebp < R32(c.esp + 0x20u)) {  // 00138B1A jnb 0x00138B25
        c.ecx = R32(c.esp + 0x18u);  // 00138B1C mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 00138B20 lea eax, [edi+ecx*1]
        goto loc_00138B39;  // 00138B23 jmp 0x00138B39
    }
    c.edx = c.esi + 0x3u;  // 00138B25 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00138B28 push edx
    Push(c, c.esi);  // 00138B29 push esi
    c.ecx = c.esp + 0x20u;  // 00138B2A lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00138B33);  // 00138B2E call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00138B33 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 00138B37 add eax, edi
loc_00138B39:
    c.edx = R32(c.eax);  // 00138B39 mov edx, [eax]
    c.eax = R32(c.esp + 0x34u);  // 00138B3B mov eax, [esp+0x34]
    Push(c, c.ecx);  // 00138B3F push ecx
    c.ecx = c.esp;  // 00138B40 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00138B42 mov [esp+0x18], esp
    Push(c, c.eax);  // 00138B46 push eax
    W32(c.ecx, c.edx);  // 00138B47 mov [ecx], edx
    CallAt(c, 0x001A8840, 0x00138B4E);  // 00138B49 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 00138B4E add esp, 0x08
loc_00138B51:
    c.ecx = R32(c.esp + 0x20u);  // 00138B51 mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 00138B55 inc esi
    c.eax = 0u;  // 00138B56 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00138B58 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00138B5B lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00138B60 setl al
    if (c.eax != 0) goto loc_00138AC0;  // 00138B65 jnz 0x00138AC0
    c.edi = 0u;  // 00138B6B xor edi, edi
loc_00138B6D:
    c.eax = R32(c.esp + 0x18u);  // 00138B6D mov eax, [esp+0x18]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00138B73 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 00138B7B jz 0x00138B86
        Push(c, c.eax);  // 00138B7D push eax
        CallAt(c, 0x002F5E10, 0x00138B83);  // 00138B7E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00138B83 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 00138B86 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00138B8A pop edi
    c.esi = Pop(c);  // 00138B8B pop esi
    c.ebp = Pop(c);  // 00138B8C pop ebp
    W32(c.fs_base, c.ecx);  // 00138B8D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00138B94 pop ebx
    c.esp = c.esp + 0x20u;  // 00138B95 add esp, 0x20
    return Ret(c);  // 00138B98 ret
}

// Scr_GetArgIntPair: the strings of the argument key 0xd786b4c gathered (0x11f5d0) and the first two read as integers (0x1292b0, 0x12df40) into the import 0x9221f4
void Scr_GetArgIntPair(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0013DDF0 push 0xFFFFFFFF
    Push(c, 0x36C36Cu);  // 0013DDF2 push 0x36C36C
    c.eax = R32(c.fs_base);  // 0013DDF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013DDFD push eax
    W32(c.fs_base, c.esp);  // 0013DDFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0013DE05 sub esp, 0x10
    Push(c, c.ebx);  // 0013DE08 push ebx
    c.ebx = 0u;  // 0013DE09 xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0013DE0B mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 0013DE0F mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0013DE13 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0013DE17 mov [esp+0x10], ebx
    Push(c, c.ebx);  // 0013DE1B push ebx
    c.ecx = c.esp + 0xCu;  // 0013DE1C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0013DE20 push ecx
    c.eax = 0xD786B4Cu;  // 0013DE21 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0013DE26 push eax
    c.edx = c.esp + 0x34u;  // 0013DE27 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0013DE2B push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0013DE2C mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x0013DE36);  // 0013DE31 call 0x0011F5D0
    c.eax = R32(c.esp + 0x1Cu);  // 0013DE36 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 0013DE3A add esp, 0x10
    if (c.eax == c.ebx) goto loc_0013DEE6;  // 0013DE3F jz 0x0013DEE6
    c.eax = R32(c.esp + 0x10u);  // 0013DE45 mov eax, [esp+0x10]
    if (int32_t(c.eax) < int32_t(0x1u)) goto loc_0013DEE6;  // 0013DE4C jl 0x0013DEE6
    if (c.eax <= c.ebx) {  // 0013DE54 jnbe 0x0013DE63
        Push(c, 0x4u);  // 0013DE56 push 0x04
        Push(c, 0x1u);  // 0013DE58 push 0x01
        c.ecx = c.esp + 0x10u;  // 0013DE5A lea ecx, [esp+0x10]
        CallAt(c, 0x00015A90, 0x0013DE63);  // 0013DE5E call 0x00015A90
    }
    Push(c, c.ecx);  // 0013DE63 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0013DE64 mov ecx, [esp+0x0C]
    c.edx = R32(c.ecx);  // 0013DE68 mov edx, [ecx]
    c.eax = c.esp;  // 0013DE6A mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0013DE6C mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 0013DE70 mov [eax], edx
    CallAt(c, 0x001292B0, 0x0013DE77);  // 0013DE72 call 0x001292B0
    c.ecx = R32(c.eax);  // 0013DE77 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0013DE79 add esp, 0x04
    if (c.ecx != c.ebx) {  // 0013DE7E jz 0x0013DEB5
        if (R32(c.esp + 0x10u) <= c.ebx) {  // 0013DE84 jnbe 0x0013DE93
            Push(c, 0x4u);  // 0013DE86 push 0x04
            Push(c, 0x1u);  // 0013DE88 push 0x01
            c.ecx = c.esp + 0x10u;  // 0013DE8A lea ecx, [esp+0x10]
            CallAt(c, 0x00015A90, 0x0013DE93);  // 0013DE8E call 0x00015A90
        }
        Push(c, c.ecx);  // 0013DE93 push ecx
        c.ecx = R32(c.esp + 0xCu);  // 0013DE94 mov ecx, [esp+0x0C]
        c.edx = R32(c.ecx);  // 0013DE98 mov edx, [ecx]
        c.eax = c.esp;  // 0013DE9A mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 0013DE9C mov [esp+0x08], esp
        W32(c.eax, c.edx);  // 0013DEA0 mov [eax], edx
        CallAt(c, 0x0012DF40, 0x0013DEA7);  // 0013DEA2 call 0x0012DF40
        c.eax = R32(c.eax);  // 0013DEA7 mov eax, [eax]
        Push(c, c.eax);  // 0013DEA9 push eax
        CallAt(c, R32(0x9221F4u), 0x0013DEB0);  // 0013DEAA call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 0013DEB0 add esp, 0x08
        goto loc_0013DEE6;  // 0013DEB3 jmp 0x0013DEE6
    }
    c.eax = R32(0x922EE0u);  // 0013DEB5 mov eax, [0x00922EE0]
    if (c.eax != c.ebx) {  // 0013DEBC jz 0x0013DEC3
        c.eax = c.eax + 0x4u;  // 0013DEBE add eax, 0x04
        goto loc_0013DEC5;  // 0013DEC1 jmp 0x0013DEC5
    }
    c.eax = 0u;  // 0013DEC3 xor eax, eax
loc_0013DEC5:
    c.edx = R32(c.eax);  // 0013DEC5 mov edx, [eax]
    c.ecx = c.esp + 0x28u;  // 0013DEC7 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0013DECB push ecx
    Push(c, c.ecx);  // 0013DECC push ecx
    c.ecx = c.esp;  // 0013DECD mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0013DECF mov [esp+0x0C], esp
    Push(c, 0x135ED0u);  // 0013DED3 push 0x135ED0
    Push(c, c.ebx);  // 0013DED8 push ebx
    Push(c, c.ebx);  // 0013DED9 push ebx
    Push(c, c.ebx);  // 0013DEDA push ebx
    Push(c, c.ebx);  // 0013DEDB push ebx
    W32(c.ecx, c.edx);  // 0013DEDC mov [ecx], edx
    CallAt(c, 0x0045A7C0, 0x0013DEE3);  // 0013DEDE call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0013DEE3 add esp, 0x1C
loc_0013DEE6:
    c.eax = R32(c.esp + 0x8u);  // 0013DEE6 mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 0013DEEC mov byte ptr [esp+0x1C], bl
    if (ua != ub) {  // 0013DEF0 jz 0x0013DEFB
        Push(c, c.eax);  // 0013DEF2 push eax
        CallAt(c, 0x002F5E10, 0x0013DEF8);  // 0013DEF3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013DEF8 add esp, 0x04
    }
    c.ecx = c.esp + 0x28u;  // 0013DEFB lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0013DEFF mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013DF0C);  // 0013DF07 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0013DF0C mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0013DF10 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0013DF17 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0013DF18 add esp, 0x1C
    return Ret(c);  // 0013DF1B ret
}

// ScrEnt_TrackPlayer: an entity's player-tracking field (0x146b30) checked against the player (0x922ee0 +0x6ec): its key table entry 0x4ced49f6 read, grown and updated
void ScrEnt_TrackPlayer(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0014E8C0 push 0xFFFFFFFF
    Push(c, 0x36CE85u);  // 0014E8C2 push 0x36CE85
    c.eax = R32(c.fs_base);  // 0014E8C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0014E8CD push eax
    W32(c.fs_base, c.esp);  // 0014E8CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0014E8D5 push ecx
    Push(c, c.esi);  // 0014E8D6 push esi
    Push(c, c.edi);  // 0014E8D7 push edi
    c.edi = R32(c.esp + 0x20u);  // 0014E8D8 mov edi, [esp+0x20]
    Push(c, c.ecx);  // 0014E8DC push ecx
    c.eax = c.esp;  // 0014E8DD mov eax, esp
    W32(c.eax, c.edi);  // 0014E8DF mov [eax], edi
    c.eax = c.esp + 0x24u;  // 0014E8E1 lea eax, [esp+0x24]
    W32(c.esp + 0xCu, c.esp);  // 0014E8E5 mov [esp+0x0C], esp
    Push(c, c.eax);  // 0014E8E9 push eax
    CallAt(c, 0x00146B30, 0x0014E8EF);  // 0014E8EA call 0x00146B30
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0014E8EF mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0014E8F1 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0014EA30;  // 0014E8F6 jz 0x0014EA30
    c.ecx = R32(0x922EE0u);  // 0014E8FC mov ecx, [0x00922EE0]
    c.edx = R32(c.ecx + 0x6ECu);  // 0014E902 mov edx, [ecx+0x6EC]
    Push(c, c.edx);  // 0014E908 push edx
    CallAt(c, R32(0x922214u), 0x0014E90F);  // 0014E909 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0014E90F add esp, 0x04
    if (c.eax == 0) goto loc_0014EA18;  // 0014E914 jz 0x0014EA18
    Push(c, c.edi);  // 0014E91A push edi
    CallAt(c, 0x0011DB20, 0x0014E920);  // 0014E91B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014E920 add esp, 0x04
    if (c.eax == 0) {  // 0014E925 jnz 0x0014E92C
        c.eax = 0x922E94u;  // 0014E927 mov eax, 0x922E94
    }
    Push(c, 0x4CED49F6u);  // 0014E92C push 0x4CED49F6
    c.ecx = c.eax;  // 0014E931 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014E938);  // 0014E933 call 0x0045CD50
    c.esi = c.eax;  // 0014E938 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0014E93A mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0014E93F jnbe 0x0014E94C
        Push(c, 0x4u);  // 0014E941 push 0x04
        Push(c, 0x1u);  // 0014E943 push 0x01
        c.ecx = c.esi;  // 0014E945 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0014E94C);  // 0014E947 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0014E94C mov esi, [esi]
    c.eax = R32(0x922EE0u);  // 0014E94E mov eax, [0x00922EE0]
    c.esi = R32(c.esi);  // 0014E953 mov esi, [esi]
    if (c.esi != R32(c.eax + 0x6ECu)) goto loc_0014EA18;  // 0014E95B jnz 0x0014EA18
    Push(c, c.edi);  // 0014E961 push edi
    CallAt(c, 0x0011DB20, 0x0014E967);  // 0014E962 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014E967 add esp, 0x04
    if (c.eax == 0) {  // 0014E96C jnz 0x0014E973
        c.eax = 0x922E94u;  // 0014E96E mov eax, 0x922E94
    }
    Push(c, 0x4CED49F6u);  // 0014E973 push 0x4CED49F6
    c.ecx = c.eax;  // 0014E978 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014E97F);  // 0014E97A call 0x0045CD50
    c.esp = c.esp - 0xCu;  // 0014E97F sub esp, 0x0C
    c.ecx = c.esp;  // 0014E982 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0014E984 mov [esp+0x2C], esp
    Push(c, c.eax);  // 0014E988 push eax
    W32(c.ecx, 0x0u);  // 0014E989 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 0014E98F mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 0014E996 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x0014E9A2);  // 0014E99D call 0x0045C270
    Push(c, c.edi);  // 0014E9A2 push edi
    W32(c.esp + 0x24u, 0x0u);  // 0014E9A3 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011DB20, 0x0014E9B0);  // 0014E9AB call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014E9B0 add esp, 0x04
    if (c.eax == 0) {  // 0014E9B5 jnz 0x0014E9BC
        c.eax = 0x922E94u;  // 0014E9B7 mov eax, 0x922E94
    }
    Push(c, 0x4CED49F6u);  // 0014E9BC push 0x4CED49F6
    c.ecx = c.eax;  // 0014E9C1 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014E9C8);  // 0014E9C3 call 0x0045CD50
    c.esi = c.eax;  // 0014E9C8 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0014E9CA mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0014E9CF jnbe 0x0014E9DC
        Push(c, 0x4u);  // 0014E9D1 push 0x04
        Push(c, 0x1u);  // 0014E9D3 push 0x01
        c.ecx = c.esi;  // 0014E9D5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0014E9DC);  // 0014E9D7 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0014E9DC mov esi, [esi]
    Push(c, c.ecx);  // 0014E9DE push ecx
    c.ecx = R32(c.esi);  // 0014E9DF mov ecx, [esi]
    c.eax = c.esp;  // 0014E9E1 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0014E9E3 mov [esp+0x18], esp
    Push(c, c.edi);  // 0014E9E7 push edi
    W32(c.eax, c.ecx);  // 0014E9E8 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x0014E9EF);  // 0014E9EA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014E9EF add esp, 0x04
    if (c.eax == 0) {  // 0014E9F4 jnz 0x0014E9FB
        c.eax = 0x922E94u;  // 0014E9F6 mov eax, 0x922E94
    }
    Push(c, 0x4CED49F6u);  // 0014E9FB push 0x4CED49F6
    c.ecx = c.eax;  // 0014EA00 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014EA07);  // 0014EA02 call 0x0045CD50
    Push(c, c.eax);  // 0014EA07 push eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0014EA08 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0013EF90, 0x0014EA15);  // 0014EA10 call 0x0013EF90
    c.esp = c.esp + 0x14u;  // 0014EA15 add esp, 0x14
loc_0014EA18:
    c.eax = R32(c.esp + 0x1Cu);  // 0014EA18 mov eax, [esp+0x1C]
    W8(c.eax, uint8_t(0x1u));  // 0014EA1C mov byte ptr [eax], 0x01
    c.ecx = R32(c.esp + 0xCu);  // 0014EA1F mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0014EA23 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0014EA2A pop edi
    c.esi = Pop(c);  // 0014EA2B pop esi
    c.esp = c.esp + 0x10u;  // 0014EA2C add esp, 0x10
    return Ret(c);  // 0014EA2F ret
loc_0014EA30:
    c.eax = R32(c.esp + 0x1Cu);  // 0014EA30 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0xCu);  // 0014EA34 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0014EA38 pop edi
    W8(c.eax, uint8_t(0x0u));  // 0014EA39 mov byte ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 0014EA3C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0014EA43 pop esi
    c.esp = c.esp + 0x10u;  // 0014EA44 add esp, 0x10
    return Ret(c);  // 0014EA47 ret
}

// Scr_SetMenuStrings: the level's menu strings (0x922ee0+0x57c) set by key (0x461120) to 0x824f9c, after a check of the argument's name against 0x7ff364
void Scr_SetMenuStrings(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0015D170 push 0xFFFFFFFF
    Push(c, 0x36DB5Fu);  // 0015D172 push 0x36DB5F
    c.eax = R32(c.fs_base);  // 0015D177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015D17D push eax
    W32(c.fs_base, c.esp);  // 0015D17E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0015D185 push ecx
    c.eax = R32(c.esp + 0x18u);  // 0015D186 mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0015D18C mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0015D194 jz 0x0015D1A8
        c.eax = c.esp + 0x18u;  // 0015D196 lea eax, [esp+0x18]
        Push(c, 0x7FF364u);  // 0015D19A push 0x7FF364
        Push(c, c.eax);  // 0015D19F push eax
        CallAt(c, 0x0011D7C0, 0x0015D1A5);  // 0015D1A0 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0015D1A5 add esp, 0x08
    }
    c.ecx = c.esp;  // 0015D1A8 lea ecx, [esp]
    Push(c, 0x824F9Cu);  // 0015D1AB push 0x824F9C
    Push(c, c.ecx);  // 0015D1B0 push ecx
    c.ecx = R32(0x922EE0u);  // 0015D1B1 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x57Cu;  // 0015D1B7 add ecx, 0x57C
    W32(c.esp + 0x8u, 0xE2162FB5u);  // 0015D1BD mov dword ptr [esp+0x08], 0xE2162FB5
    CallAt(c, 0x00461120, 0x0015D1CA);  // 0015D1C5 call 0x00461120
    c.ecx = c.eax;  // 0015D1CA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0015D1D1);  // 0015D1CC call 0x0011DD20
    c.ecx = R32(0x922EE0u);  // 0015D1D1 mov ecx, [0x00922EE0]
    c.edx = c.esp;  // 0015D1D7 lea edx, [esp]
    Push(c, 0x824F9Cu);  // 0015D1DA push 0x824F9C
    c.ecx = c.ecx + 0x57Cu;  // 0015D1DF add ecx, 0x57C
    Push(c, c.edx);  // 0015D1E5 push edx
    W32(c.esp + 0x8u, 0x438C482Fu);  // 0015D1E6 mov dword ptr [esp+0x08], 0x438C482F
    CallAt(c, 0x00461120, 0x0015D1F3);  // 0015D1EE call 0x00461120
    c.ecx = c.eax;  // 0015D1F3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0015D1FA);  // 0015D1F5 call 0x0011DD20
    c.ecx = R32(0x922EE0u);  // 0015D1FA mov ecx, [0x00922EE0]
    c.eax = c.esp;  // 0015D200 lea eax, [esp]
    Push(c, 0x824F9Cu);  // 0015D203 push 0x824F9C
    Push(c, c.eax);  // 0015D208 push eax
    c.ecx = c.ecx + 0x57Cu;  // 0015D209 add ecx, 0x57C
    W32(c.esp + 0x8u, 0xE21D8C25u);  // 0015D20F mov dword ptr [esp+0x08], 0xE21D8C25
    CallAt(c, 0x00461120, 0x0015D21C);  // 0015D217 call 0x00461120
    c.ecx = c.eax;  // 0015D21C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0015D223);  // 0015D21E call 0x0011DD20
    c.ecx = c.esp;  // 0015D223 lea ecx, [esp]
    Push(c, 0x824F9Cu);  // 0015D226 push 0x824F9C
    Push(c, c.ecx);  // 0015D22B push ecx
    c.ecx = R32(0x922EE0u);  // 0015D22C mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x57Cu;  // 0015D232 add ecx, 0x57C
    W32(c.esp + 0x8u, 0xE216961Au);  // 0015D238 mov dword ptr [esp+0x08], 0xE216961A
    CallAt(c, 0x00461120, 0x0015D245);  // 0015D240 call 0x00461120
    c.ecx = c.eax;  // 0015D245 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0015D24C);  // 0015D247 call 0x0011DD20
    c.ecx = R32(0x922EE0u);  // 0015D24C mov ecx, [0x00922EE0]
    c.edx = c.esp;  // 0015D252 lea edx, [esp]
    Push(c, 0x824F9Cu);  // 0015D255 push 0x824F9C
    c.ecx = c.ecx + 0x57Cu;  // 0015D25A add ecx, 0x57C
    Push(c, c.edx);  // 0015D260 push edx
    W32(c.esp + 0x8u, 0xE2161386u);  // 0015D261 mov dword ptr [esp+0x08], 0xE2161386
    CallAt(c, 0x00461120, 0x0015D26E);  // 0015D269 call 0x00461120
    c.ecx = c.eax;  // 0015D26E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0015D275);  // 0015D270 call 0x0011DD20
    c.ecx = R32(0x922EE0u);  // 0015D275 mov ecx, [0x00922EE0]
    c.eax = c.esp;  // 0015D27B lea eax, [esp]
    Push(c, 0x824F9Cu);  // 0015D27E push 0x824F9C
    c.ecx = c.ecx + 0x57Cu;  // 0015D283 add ecx, 0x57C
    Push(c, c.eax);  // 0015D289 push eax
    W32(c.esp + 0x8u, 0x8F10D935u);  // 0015D28A mov dword ptr [esp+0x08], 0x8F10D935
    CallAt(c, 0x00461120, 0x0015D297);  // 0015D292 call 0x00461120
    c.ecx = c.eax;  // 0015D297 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0015D29E);  // 0015D299 call 0x0011DD20
    c.ecx = c.esp + 0x18u;  // 0015D29E lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0015D2A2 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0015D2AF);  // 0015D2AA call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0015D2AF mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0015D2B3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0015D2BA add esp, 0x10
    return Ret(c);  // 0015D2BD ret
}

// Scr_SpawnFromArgs: an entity spawned (import 0x9222f0) of the class 0x83ab88 with the arguments shifted down for the next call
void Scr_SpawnFromArgs(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001653B0 push 0xFFFFFFFF
    Push(c, 0x36E34Eu);  // 001653B2 push 0x36E34E
    c.eax = R32(c.fs_base);  // 001653B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001653BD push eax
    W32(c.fs_base, c.esp);  // 001653BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001653C5 push ecx
    Push(c, c.esi);  // 001653C6 push esi
    Push(c, 0x83AB88u);  // 001653C7 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 001653CC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x001653D5);  // 001653D0 call 0x0011EB50
    Push(c, 0x0u);  // 001653D5 push 0x00
    c.eax = c.esp + 0x24u;  // 001653D7 lea eax, [esp+0x24]
    Push(c, c.eax);  // 001653DB push eax
    c.ecx = c.esp + 0xCu;  // 001653DC lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 001653E0 push ecx
    W32(c.esp + 0x1Cu, 0x0u);  // 001653E1 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x9222F0u), 0x001653EF);  // 001653E9 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 001653EF add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 001653F2 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 001653F6 mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 001653F8 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00165405);  // 00165400 call 0x0011D640
    c.edx = R32(c.esp + 0x44u);  // 00165405 mov edx, [esp+0x44]
    c.ecx = R32(c.esp + 0x3Cu);  // 00165409 mov ecx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 0016540D mov eax, [esp+0x40]
    W32(c.esp + 0x44u, c.edx);  // 00165411 mov [esp+0x44], edx
    c.edx = R32(c.esp + 0x38u);  // 00165415 mov edx, [esp+0x38]
    W32(c.esp + 0x40u, c.eax);  // 00165419 mov [esp+0x40], eax
    c.eax = R32(c.esp + 0x34u);  // 0016541D mov eax, [esp+0x34]
    W32(c.esp + 0x3Cu, c.ecx);  // 00165421 mov [esp+0x3C], ecx
    c.ecx = R32(c.esp + 0x30u);  // 00165425 mov ecx, [esp+0x30]
    W32(c.esp + 0x38u, c.edx);  // 00165429 mov [esp+0x38], edx
    c.edx = R32(c.esp + 0x2Cu);  // 0016542D mov edx, [esp+0x2C]
    W32(c.esp + 0x34u, c.eax);  // 00165431 mov [esp+0x34], eax
    c.eax = R32(c.esp + 0x1Cu);  // 00165435 mov eax, [esp+0x1C]
    W32(c.esp + 0x30u, c.ecx);  // 00165439 mov [esp+0x30], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0016543D mov [esp+0x2C], edx
    c.ecx = c.esp + 0x44u;  // 00165441 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00165445 push ecx
    W32(c.esp + 0x20u, c.eax);  // 00165446 mov [esp+0x20], eax
    c.edx = c.esp + 0x44u;  // 0016544A lea edx, [esp+0x44]
    Push(c, c.edx);  // 0016544E push edx
    c.eax = c.esp + 0x44u;  // 0016544F lea eax, [esp+0x44]
    Push(c, c.eax);  // 00165453 push eax
    c.ecx = c.esp + 0x44u;  // 00165454 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00165458 push ecx
    c.edx = c.esp + 0x44u;  // 00165459 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0016545D push edx
    c.eax = c.esp + 0x44u;  // 0016545E lea eax, [esp+0x44]
    Push(c, c.eax);  // 00165462 push eax
    c.ecx = c.esp + 0x44u;  // 00165463 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00165467 push ecx
    c.edx = c.esp + 0x38u;  // 00165468 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0016546C push edx
    Push(c, c.ecx);  // 0016546D push ecx
    c.eax = c.esp;  // 0016546E mov eax, esp
    Push(c, 0x15BDE0u);  // 00165470 push 0x15BDE0
    Push(c, 0x0u);  // 00165475 push 0x00
    Push(c, 0x0u);  // 00165477 push 0x00
    Push(c, 0x0u);  // 00165479 push 0x00
    Push(c, 0x0u);  // 0016547B push 0x00
    W32(c.eax, c.esi);  // 0016547D mov [eax], esi
    CallAt(c, 0x0017B0C0, 0x00165484);  // 0016547F call 0x0017B0C0
    c.ecx = R32(c.esp + 0x40u);  // 00165484 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x38u;  // 00165488 add esp, 0x38
    W32(c.fs_base, c.ecx);  // 0016548B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00165492 pop esi
    c.esp = c.esp + 0x10u;  // 00165493 add esp, 0x10
    return Ret(c);  // 00165496 ret
}

// ScrCallRecord_Init: a script call record (vtable 0x82447c) set up from the four arguments: function, a word, a script string copy and a vector (ret 0x10)
void ScrCallRecord_Init(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017A650 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017A652 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017A657 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017A65D push eax
    W32(c.fs_base, c.esp);  // 0017A65E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017A665 push ecx
    Push(c, c.esi);  // 0017A666 push esi
    c.esi = c.ecx;  // 0017A667 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017A669 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0017A66D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017A671 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0017A675 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0017A678 mov eax, [esp+0x20]
    W32(c.esi, 0x82447Cu);  // 0017A67C mov dword ptr [esi], 0x82447C
    c.edx = R32(c.ecx);  // 0017A682 mov edx, [ecx]
    Push(c, c.eax);  // 0017A684 push eax
    c.ecx = c.esi + 0xCu;  // 0017A685 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0017A688 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0017A690 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x0017A698);  // 0017A693 call 0x0011D5E0
    c.edx = R32(c.esp + 0x24u);  // 0017A698 mov edx, [esp+0x24]
    c.eax = R32(c.edx);  // 0017A69C mov eax, [edx]
    c.ecx = c.esi + 0x10u;  // 0017A69E lea ecx, [esi+0x10]
    W32(c.ecx, c.eax);  // 0017A6A1 mov [ecx], eax
    c.eax = R32(c.edx + 0x4u);  // 0017A6A3 mov eax, [edx+0x04]
    W32(c.ecx + 0x4u, c.eax);  // 0017A6A6 mov [ecx+0x04], eax
    c.edx = R32(c.edx + 0x8u);  // 0017A6A9 mov edx, [edx+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0017A6AC mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x8u);  // 0017A6AF mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0017A6B3 mov eax, esi
    c.esi = Pop(c);  // 0017A6B5 pop esi
    W32(c.fs_base, c.ecx);  // 0017A6B6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017A6BD add esp, 0x10
    return Ret(c, 0x10);  // 0017A6C0 ret 0x10
}

// ScrCallRecord_Dtor: a call record's script string (+0xc) released and the base vtable 0x7f48d4 set, under its SEH frame
void ScrCallRecord_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017B780 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017B782 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017B787 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B78D push eax
    W32(c.fs_base, c.esp);  // 0017B78E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B795 push ecx
    Push(c, c.esi);  // 0017B796 push esi
    c.esi = c.ecx;  // 0017B797 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017B799 mov [esp+0x04], esi
    c.ecx = c.esi + 0xCu;  // 0017B79D lea ecx, [esi+0x0C]
    W32(c.esp + 0x10u, 0x0u);  // 0017B7A0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0017B7AD);  // 0017B7A8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0017B7AD mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017B7B1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017B7B7 pop esi
    W32(c.fs_base, c.ecx);  // 0017B7B8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017B7BF add esp, 0x10
    return Ret(c);  // 0017B7C2 ret
}

// PtrVector_FillConstruct: a pointer vector reserved (0x17dd80) for the count given and filled with a value (0x17c180), under its SEH frame (ret 8)
void PtrVector_FillConstruct(X86Context& c) {
    Push(c, c.ebp);  // 0017E090 push ebp
    c.ebp = c.esp;  // 0017E091 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017E093 push 0xFFFFFFFF
    Push(c, 0x36F5F0u);  // 0017E095 push 0x36F5F0
    c.eax = R32(c.fs_base);  // 0017E09A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017E0A0 push eax
    W32(c.fs_base, c.esp);  // 0017E0A1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0017E0A8 sub esp, 0x08
    Push(c, c.ebx);  // 0017E0AB push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0017E0AC mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0017E0AF push esi
    Push(c, c.edi);  // 0017E0B0 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017E0B1 mov [ebp-0x10], esp
    c.esi = c.ecx;  // 0017E0B4 mov esi, ecx
    Push(c, c.ebx);  // 0017E0B6 push ebx
    W32(c.ebp - 0x14u, c.esi);  // 0017E0B7 mov [ebp-0x14], esi
    CallAt(c, 0x0017DD80, 0x0017E0BF);  // 0017E0BA call 0x0017DD80
    if ((c.eax & 0xFF) != 0) {  // 0017E0C1 jz 0x0017E0E6
        c.eax = R32(c.ebp + 0x8u);  // 0017E0C3 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0017E0C6 mov ecx, [ebp+0x0C]
        c.edi = R32(c.esi + 0x4u);  // 0017E0C9 mov edi, [esi+0x04]
        Push(c, c.eax);  // 0017E0CC push eax
        Push(c, c.esi);  // 0017E0CD push esi
        Push(c, c.ecx);  // 0017E0CE push ecx
        Push(c, c.ebx);  // 0017E0CF push ebx
        Push(c, c.edi);  // 0017E0D0 push edi
        W32(c.ebp - 0x4u, 0x0u);  // 0017E0D1 mov dword ptr [ebp-0x04], 0x00
        CallAt(c, 0x0017C180, 0x0017E0DD);  // 0017E0D8 call 0x0017C180
        c.edx = c.edi + c.ebx * 4;  // 0017E0DD lea edx, [edi+ebx*4]
        c.esp = c.esp + 0x14u;  // 0017E0E0 add esp, 0x14
        W32(c.esi + 0x8u, c.edx);  // 0017E0E3 mov [esi+0x08], edx
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017E0E6 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E0E9 pop edi
    c.esi = Pop(c);  // 0017E0EA pop esi
    W32(c.fs_base, c.ecx);  // 0017E0EB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E0F2 pop ebx
    c.esp = c.ebp;  // 0017E0F3 mov esp, ebp
    c.ebp = Pop(c);  // 0017E0F5 pop ebp
    return Ret(c, 0x8);  // 0017E0F6 ret 0x08
}

// KeyArrayList_InsertRange: the nodes of a list range inserted in turn before a position: each a new node (0x78aec0) linked in and the size grown (0x78bd30) (ret 0x10)
void KeyArrayList_InsertRange(X86Context& c) {
    Push(c, c.ebp);  // 0017E2C0 push ebp
    c.ebp = c.esp;  // 0017E2C1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017E2C3 push 0xFFFFFFFF
    Push(c, 0x36F630u);  // 0017E2C5 push 0x36F630
    c.eax = R32(c.fs_base);  // 0017E2CA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017E2D0 push eax
    W32(c.fs_base, c.esp);  // 0017E2D1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017E2D8 sub esp, 0x0C
    Push(c, c.ebx);  // 0017E2DB push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0017E2DC mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0017E2DF push esi
    c.esi = R32(c.ebp + 0xCu);  // 0017E2E0 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0017E2E3 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017E2E4 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 0017E2E7 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 0017E2EA mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0017E2ED mov dword ptr [ebp-0x04], 0x00
loc_0017E2F4:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 0017E2F7 jz 0x0017E353
        c.ecx = R32(c.ebp - 0x14u);  // 0017E2F9 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 0017E2FC lea eax, [esi+0x08]
        Push(c, c.eax);  // 0017E2FF push eax
        c.eax = R32(c.ebx + 0x4u);  // 0017E300 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0017E303 push eax
        Push(c, c.ebx);  // 0017E304 push ebx
        CallAt(c, 0x0078AEC0, 0x0017E30A);  // 0017E305 call 0x0078AEC0
        c.ecx = R32(c.ebp - 0x14u);  // 0017E30A mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 0017E30D push 0x01
        c.edi = c.eax;  // 0017E30F mov edi, eax
        CallAt(c, 0x0078BD30, 0x0017E316);  // 0017E311 call 0x0078BD30
        W32(c.ebx + 0x4u, c.edi);  // 0017E316 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 0017E319 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 0017E31C mov [ecx], edi
        c.esi = R32(c.esi);  // 0017E31E mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 0017E320 mov [ebp+0x0C], esi
        goto loc_0017E2F4;  // 0017E323 jmp 0x0017E2F4
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017E353 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E356 pop edi
    c.esi = Pop(c);  // 0017E357 pop esi
    W32(c.fs_base, c.ecx);  // 0017E358 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E35F pop ebx
    c.esp = c.ebp;  // 0017E360 mov esp, ebp
    c.ebp = Pop(c);  // 0017E362 pop ebp
    return Ret(c, 0x10);  // 0017E363 ret 0x10
}

// KeyArrayList_InsertRange2: the same as KeyArrayList_InsertRange with nodes from 0x17f320 and the size grown by 0x17d5e0 (ret 0x10)
void KeyArrayList_InsertRange2(X86Context& c) {
    Push(c, c.ebp);  // 0017F4E0 push ebp
    c.ebp = c.esp;  // 0017F4E1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017F4E3 push 0xFFFFFFFF
    Push(c, 0x36F760u);  // 0017F4E5 push 0x36F760
    c.eax = R32(c.fs_base);  // 0017F4EA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017F4F0 push eax
    W32(c.fs_base, c.esp);  // 0017F4F1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017F4F8 sub esp, 0x0C
    Push(c, c.ebx);  // 0017F4FB push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0017F4FC mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0017F4FF push esi
    c.esi = R32(c.ebp + 0xCu);  // 0017F500 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0017F503 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017F504 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 0017F507 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 0017F50A mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0017F50D mov dword ptr [ebp-0x04], 0x00
loc_0017F514:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 0017F517 jz 0x0017F573
        c.ecx = R32(c.ebp - 0x14u);  // 0017F519 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 0017F51C lea eax, [esi+0x08]
        Push(c, c.eax);  // 0017F51F push eax
        c.eax = R32(c.ebx + 0x4u);  // 0017F520 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0017F523 push eax
        Push(c, c.ebx);  // 0017F524 push ebx
        CallAt(c, 0x0017F320, 0x0017F52A);  // 0017F525 call 0x0017F320
        c.ecx = R32(c.ebp - 0x14u);  // 0017F52A mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 0017F52D push 0x01
        c.edi = c.eax;  // 0017F52F mov edi, eax
        CallAt(c, 0x0017D5E0, 0x0017F536);  // 0017F531 call 0x0017D5E0
        W32(c.ebx + 0x4u, c.edi);  // 0017F536 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 0017F539 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 0017F53C mov [ecx], edi
        c.esi = R32(c.esi);  // 0017F53E mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 0017F540 mov [ebp+0x0C], esi
        goto loc_0017F514;  // 0017F543 jmp 0x0017F514
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017F573 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017F576 pop edi
    c.esi = Pop(c);  // 0017F577 pop esi
    W32(c.fs_base, c.ecx);  // 0017F578 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017F57F pop ebx
    c.esp = c.ebp;  // 0017F580 mov esp, ebp
    c.ebp = Pop(c);  // 0017F582 pop ebp
    return Ret(c, 0x10);  // 0017F583 ret 0x10
}

// KeyArrayList_InsertRange3: the same as KeyArrayList_InsertRange with nodes from 0x17f610 and the size grown by 0x17d8d0 (ret 0x10)
void KeyArrayList_InsertRange3(X86Context& c) {
    Push(c, c.ebp);  // 0017F860 push ebp
    c.ebp = c.esp;  // 0017F861 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017F863 push 0xFFFFFFFF
    Push(c, 0x36F7E0u);  // 0017F865 push 0x36F7E0
    c.eax = R32(c.fs_base);  // 0017F86A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017F870 push eax
    W32(c.fs_base, c.esp);  // 0017F871 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017F878 sub esp, 0x0C
    Push(c, c.ebx);  // 0017F87B push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0017F87C mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0017F87F push esi
    c.esi = R32(c.ebp + 0xCu);  // 0017F880 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0017F883 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017F884 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 0017F887 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 0017F88A mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0017F88D mov dword ptr [ebp-0x04], 0x00
loc_0017F894:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 0017F897 jz 0x0017F8F3
        c.ecx = R32(c.ebp - 0x14u);  // 0017F899 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 0017F89C lea eax, [esi+0x08]
        Push(c, c.eax);  // 0017F89F push eax
        c.eax = R32(c.ebx + 0x4u);  // 0017F8A0 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0017F8A3 push eax
        Push(c, c.ebx);  // 0017F8A4 push ebx
        CallAt(c, 0x0017F610, 0x0017F8AA);  // 0017F8A5 call 0x0017F610
        c.ecx = R32(c.ebp - 0x14u);  // 0017F8AA mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 0017F8AD push 0x01
        c.edi = c.eax;  // 0017F8AF mov edi, eax
        CallAt(c, 0x0017D8D0, 0x0017F8B6);  // 0017F8B1 call 0x0017D8D0
        W32(c.ebx + 0x4u, c.edi);  // 0017F8B6 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 0017F8B9 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 0017F8BC mov [ecx], edi
        c.esi = R32(c.esi);  // 0017F8BE mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 0017F8C0 mov [ebp+0x0C], esi
        goto loc_0017F894;  // 0017F8C3 jmp 0x0017F894
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017F8F3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017F8F6 pop edi
    c.esi = Pop(c);  // 0017F8F7 pop esi
    W32(c.fs_base, c.ecx);  // 0017F8F8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017F8FF pop ebx
    c.esp = c.ebp;  // 0017F900 mov esp, ebp
    c.ebp = Pop(c);  // 0017F902 pop ebp
    return Ret(c, 0x10);  // 0017F903 ret 0x10
}

// ScrHandle_GetString2AD8: the script string the import 0x0922ad8 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2AD8(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001811E0 push 0xFFFFFFFF
    Push(c, 0x36F9C1u);  // 001811E2 push 0x36F9C1
    c.eax = R32(c.fs_base);  // 001811E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001811ED push eax
    W32(c.fs_base, c.esp);  // 001811EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001811F5 sub esp, 0x08
    W32(c.esp, 0x0u);  // 001811F8 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 001811FF mov eax, [ecx]
    Push(c, c.esi);  // 00181201 push esi
    Push(c, c.eax);  // 00181202 push eax
    c.ecx = c.esp + 0xCu;  // 00181203 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00181207 push ecx
    CallAt(c, R32(0x922AD8u), 0x0018120E);  // 00181208 call [0x00922AD8]
    c.esp = c.esp + 0x8u;  // 0018120E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00181211 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00181215 push eax
    c.ecx = c.esi;  // 00181216 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00181218 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00181225);  // 00181220 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00181225 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00181229 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00181231 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0018123B);  // 00181236 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0018123B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0018123F mov eax, esi
    c.esi = Pop(c);  // 00181241 pop esi
    W32(c.fs_base, c.ecx);  // 00181242 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00181249 add esp, 0x14
    return Ret(c, 0x4);  // 0018124C ret 0x04
}

// ScrHandle_GetField976440: the script string the import 0x922978 gives for the handle at ecx and the key 0x976440c4, copied into the result (first argument) (ret 4)
void ScrHandle_GetField976440(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001813D0 push 0xFFFFFFFF
    Push(c, 0x36F9C1u);  // 001813D2 push 0x36F9C1
    c.eax = R32(c.fs_base);  // 001813D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001813DD push eax
    W32(c.fs_base, c.esp);  // 001813DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001813E5 sub esp, 0x08
    Push(c, c.esi);  // 001813E8 push esi
    W32(c.esp + 0x4u, 0x0u);  // 001813E9 mov dword ptr [esp+0x04], 0x00
    c.eax = R32(c.ecx);  // 001813F1 mov eax, [ecx]
    Push(c, 0x976440C4u);  // 001813F3 push 0x976440C4
    Push(c, c.eax);  // 001813F8 push eax
    c.ecx = c.esp + 0x10u;  // 001813F9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 001813FD push ecx
    CallAt(c, R32(0x922978u), 0x00181404);  // 001813FE call [0x00922978]
    c.esp = c.esp + 0xCu;  // 00181404 add esp, 0x0C
    c.esi = R32(c.esp + 0x1Cu);  // 00181407 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 0018140B push eax
    c.ecx = c.esi;  // 0018140C mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 0018140E mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x0018141B);  // 00181416 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0018141B lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 0018141F mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00181427 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00181431);  // 0018142C call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00181431 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00181435 mov eax, esi
    c.esi = Pop(c);  // 00181437 pop esi
    W32(c.fs_base, c.ecx);  // 00181438 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0018143F add esp, 0x14
    return Ret(c, 0x4);  // 00181442 ret 0x04
}

// ScrHandle_GetString2D40: the script string the import 0x0922d40 gives for the handle at ecx, copied into the result (first argument) and the temporary released; the result returned (ret 4)
void ScrHandle_GetString2D40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00181450 push 0xFFFFFFFF
    Push(c, 0x36F9C1u);  // 00181452 push 0x36F9C1
    c.eax = R32(c.fs_base);  // 00181457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0018145D push eax
    W32(c.fs_base, c.esp);  // 0018145E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00181465 sub esp, 0x08
    W32(c.esp, 0x0u);  // 00181468 mov dword ptr [esp], 0x00
    c.eax = R32(c.ecx);  // 0018146F mov eax, [ecx]
    Push(c, c.esi);  // 00181471 push esi
    Push(c, c.eax);  // 00181472 push eax
    c.ecx = c.esp + 0xCu;  // 00181473 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00181477 push ecx
    CallAt(c, R32(0x922D40u), 0x0018147E);  // 00181478 call [0x00922D40]
    c.esp = c.esp + 0x8u;  // 0018147E add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 00181481 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00181485 push eax
    c.ecx = c.esi;  // 00181486 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 00181488 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x00181495);  // 00181490 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 00181495 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 00181499 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 001814A1 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x001814AB);  // 001814A6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 001814AB mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 001814AF mov eax, esi
    c.esi = Pop(c);  // 001814B1 pop esi
    W32(c.fs_base, c.ecx);  // 001814B2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 001814B9 add esp, 0x14
    return Ret(c, 0x4);  // 001814BC ret 0x04
}

// ScrValue_GetString23E4: the script string the import 0x9223e4 gives for the second argument, copied into the result (first argument); the result returned
void ScrValue_GetString23E4(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001815A0 push 0xFFFFFFFF
    Push(c, 0x36F9C1u);  // 001815A2 push 0x36F9C1
    c.eax = R32(c.fs_base);  // 001815A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001815AD push eax
    W32(c.fs_base, c.esp);  // 001815AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001815B5 sub esp, 0x08
    c.eax = R32(c.esp + 0x1Cu);  // 001815B8 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 001815BC push esi
    Push(c, c.eax);  // 001815BD push eax
    c.ecx = c.esp + 0xCu;  // 001815BE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 001815C2 push ecx
    W32(c.esp + 0xCu, 0x0u);  // 001815C3 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, R32(0x9223E4u), 0x001815D1);  // 001815CB call [0x009223E4]
    c.esp = c.esp + 0x8u;  // 001815D1 add esp, 0x08
    c.esi = R32(c.esp + 0x1Cu);  // 001815D4 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 001815D8 push eax
    c.ecx = c.esi;  // 001815D9 mov ecx, esi
    W32(c.esp + 0x18u, 0x1u);  // 001815DB mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x001815E8);  // 001815E3 call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 001815E8 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, 0x1u);  // 001815EC mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 001815F4 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x001815FE);  // 001815F9 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 001815FE mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00181602 mov eax, esi
    c.esi = Pop(c);  // 00181604 pop esi
    W32(c.fs_base, c.ecx);  // 00181605 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0018160C add esp, 0x14
    return Ret(c);  // 0018160F ret
}

// ScrEnt_SetStringIfValid: for a valid entity with a string field set (0x18ecb0), the field set (import 0x9221dc) to the string 0x825d80
void ScrEnt_SetStringIfValid(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0019B390 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0019B396 push 0xFFFFFFFF
    Push(c, 0x36FDDDu);  // 0019B398 push 0x36FDDD
    Push(c, c.eax);  // 0019B39D push eax
    W32(c.fs_base, c.esp);  // 0019B39E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0019B3A5 sub esp, 0x0C
    Push(c, c.esi);  // 0019B3A8 push esi
    Push(c, c.edi);  // 0019B3A9 push edi
    c.edi = R32(c.esp + 0x24u);  // 0019B3AA mov edi, [esp+0x24]
    Push(c, c.edi);  // 0019B3AE push edi
    CallAt(c, R32(0x922210u), 0x0019B3B5);  // 0019B3AF call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0019B3B5 add esp, 0x04
    if (c.eax != 0) goto loc_0019B426;  // 0019B3BA jnz 0x0019B426
    c.esi = R32(c.esp + 0x2Cu);  // 0019B3BC mov esi, [esp+0x2C]
    Push(c, c.esi);  // 0019B3C0 push esi
    CallAt(c, R32(0x922214u), 0x0019B3C7);  // 0019B3C1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019B3C7 add esp, 0x04
    if (c.eax == 0) goto loc_0019B426;  // 0019B3CC jz 0x0019B426
    Push(c, c.ecx);  // 0019B3CE push ecx
    c.eax = c.esp;  // 0019B3CF mov eax, esp
    W32(c.eax, c.esi);  // 0019B3D1 mov [eax], esi
    c.eax = c.esp + 0xFu;  // 0019B3D3 lea eax, [esp+0x0F]
    W32(c.esp + 0x14u, c.esp);  // 0019B3D7 mov [esp+0x14], esp
    Push(c, c.eax);  // 0019B3DB push eax
    CallAt(c, 0x0018ECB0, 0x0019B3E1);  // 0019B3DC call 0x0018ECB0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0019B3E1 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0019B3E3 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0019B426;  // 0019B3E8 jz 0x0019B426
    Push(c, 0x825D80u);  // 0019B3EA push 0x825D80
    c.ecx = c.esp + 0x10u;  // 0019B3EF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0019B3F8);  // 0019B3F3 call 0x0011EB50
    Push(c, 0x0u);  // 0019B3F8 push 0x00
    Push(c, 0x0u);  // 0019B3FA push 0x00
    Push(c, 0x0u);  // 0019B3FC push 0x00
    c.ecx = c.esp + 0x18u;  // 0019B3FE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0019B402 push ecx
    Push(c, c.edi);  // 0019B403 push edi
    W32(c.esp + 0x30u, 0x0u);  // 0019B404 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221DCu), 0x0019B412);  // 0019B40C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0019B412 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0019B415 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0019B419 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0019B426);  // 0019B421 call 0x0011D640
loc_0019B426:
    c.ecx = R32(c.esp + 0x14u);  // 0019B426 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0019B42A pop edi
    W32(c.fs_base, c.ecx);  // 0019B42B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0019B432 pop esi
    c.esp = c.esp + 0x18u;  // 0019B433 add esp, 0x18
    return Ret(c);  // 0019B436 ret
}

// EntTable_AddEntry: an entry of three script strings (0x11d8b0) and two words pushed on the entity table at 0x922efc+0x130 (0x1e48f0)
void EntTable_AddEntry(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001A0EA0 push 0xFFFFFFFF
    Push(c, 0x36FFF0u);  // 001A0EA2 push 0x36FFF0
    c.eax = R32(c.fs_base);  // 001A0EA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001A0EAD push eax
    W32(c.fs_base, c.esp);  // 001A0EAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 001A0EB5 sub esp, 0x1C
    c.eax = c.esp + 0x30u;  // 001A0EB8 lea eax, [esp+0x30]
    Push(c, c.eax);  // 001A0EBC push eax
    c.ecx = c.esp + 0x4u;  // 001A0EBD lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 001A0EC1 push ecx
    W32(c.esp + 0x2Cu, 0x2u);  // 001A0EC2 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D8B0, 0x001A0ECF);  // 001A0ECA call 0x0011D8B0
    c.edx = R32(c.eax);  // 001A0ECF mov edx, [eax]
    c.eax = c.esp + 0x3Cu;  // 001A0ED1 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 001A0ED5 push eax
    c.ecx = c.esp + 0xCu;  // 001A0ED6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 001A0EDA push ecx
    W32(c.esp + 0x14u, c.edx);  // 001A0EDB mov [esp+0x14], edx
    CallAt(c, 0x0011D8B0, 0x001A0EE4);  // 001A0EDF call 0x0011D8B0
    c.edx = R32(c.eax);  // 001A0EE4 mov edx, [eax]
    c.eax = c.esp + 0x48u;  // 001A0EE6 lea eax, [esp+0x48]
    Push(c, c.eax);  // 001A0EEA push eax
    c.ecx = c.esp + 0x14u;  // 001A0EEB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 001A0EEF push ecx
    W32(c.esp + 0x20u, c.edx);  // 001A0EF0 mov [esp+0x20], edx
    CallAt(c, 0x0011D8B0, 0x001A0EF9);  // 001A0EF4 call 0x0011D8B0
    c.edx = R32(c.eax);  // 001A0EF9 mov edx, [eax]
    c.eax = R32(c.esp + 0x54u);  // 001A0EFB mov eax, [esp+0x54]
    c.ecx = R32(c.esp + 0x58u);  // 001A0EFF mov ecx, [esp+0x58]
    W32(c.esp + 0x2Cu, c.ecx);  // 001A0F03 mov [esp+0x2C], ecx
    c.ecx = R32(0x922EFCu);  // 001A0F07 mov ecx, [0x00922EFC]
    W32(c.esp + 0x28u, c.eax);  // 001A0F0D mov [esp+0x28], eax
    c.esp = c.esp + 0x18u;  // 001A0F11 add esp, 0x18
    W32(c.esp + 0xCu, c.edx);  // 001A0F14 mov [esp+0x0C], edx
    c.edx = R32(c.esp + 0x44u);  // 001A0F18 mov edx, [esp+0x44]
    c.eax = c.esp + 0x4u;  // 001A0F1C lea eax, [esp+0x04]
    Push(c, c.eax);  // 001A0F20 push eax
    c.ecx = c.ecx + 0x130u;  // 001A0F21 add ecx, 0x130
    W32(c.esp + 0x1Cu, c.edx);  // 001A0F27 mov [esp+0x1C], edx
    CallAt(c, 0x001E48F0, 0x001A0F30);  // 001A0F2B call 0x001E48F0
    c.ecx = c.esp + 0x30u;  // 001A0F30 lea ecx, [esp+0x30]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 001A0F34 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D640, 0x001A0F3E);  // 001A0F39 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 001A0F3E lea ecx, [esp+0x34]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 001A0F42 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x001A0F4C);  // 001A0F47 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 001A0F4C lea ecx, [esp+0x38]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 001A0F50 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001A0F5D);  // 001A0F58 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 001A0F5D mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 001A0F61 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 001A0F68 add esp, 0x28
    return Ret(c);  // 001A0F6B ret
}

// ScrEnt_InitFields: an entity's fields set up in turn from the strings 0x825f5c, 0x825f38, 0x825f1c, 0x825f08 and its table entry (0x1a11c0), under its SEH frame
void ScrEnt_InitFields(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001A2CD0 push 0xFFFFFFFF
    Push(c, 0x370044u);  // 001A2CD2 push 0x370044
    c.eax = R32(c.fs_base);  // 001A2CD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001A2CDD push eax
    W32(c.fs_base, c.esp);  // 001A2CDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 001A2CE5 sub esp, 0x20
    Push(c, c.ebx);  // 001A2CE8 push ebx
    Push(c, c.ebp);  // 001A2CE9 push ebp
    Push(c, c.esi);  // 001A2CEA push esi
    Push(c, c.edi);  // 001A2CEB push edi
    Push(c, 0x825F5Cu);  // 001A2CEC push 0x825F5C
    c.ecx = c.esp + 0x28u;  // 001A2CF1 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x001A2CFA);  // 001A2CF5 call 0x0011EB50
    c.esi = R32(c.esp + 0x40u);  // 001A2CFA mov esi, [esp+0x40]
    Push(c, c.esi);  // 001A2CFE push esi
    W32(c.esp + 0x3Cu, 0x0u);  // 001A2CFF mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x922D30u), 0x001A2D0D);  // 001A2D07 call [0x00922D30]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 001A2D0D or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 001A2D10 add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 001A2D13 lea ecx, [esp+0x24]
    W32(c.esp + 0x38u, c.ebx);  // 001A2D17 mov [esp+0x38], ebx
    CallAt(c, 0x0011D640, 0x001A2D20);  // 001A2D1B call 0x0011D640
    Push(c, 0x825F38u);  // 001A2D20 push 0x825F38
    c.ecx = c.esp + 0x28u;  // 001A2D25 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x001A2D2E);  // 001A2D29 call 0x0011EB50
    Push(c, c.ecx);  // 001A2D2E push ecx
    c.eax = c.esp;  // 001A2D2F mov eax, esp
    W32(c.eax, c.esi);  // 001A2D31 mov [eax], esi
    c.eax = c.esp + 0x44u;  // 001A2D33 lea eax, [esp+0x44]
    W32(c.esp + 0x30u, c.esp);  // 001A2D37 mov [esp+0x30], esp
    Push(c, c.eax);  // 001A2D3B push eax
    W32(c.esp + 0x40u, 0x1u);  // 001A2D3C mov dword ptr [esp+0x40], 0x01
    CallAt(c, 0x0018E090, 0x001A2D49);  // 001A2D44 call 0x0018E090
    c.esp = c.esp + 0x8u;  // 001A2D49 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 001A2D4C lea ecx, [esp+0x24]
    W32(c.esp + 0x38u, c.ebx);  // 001A2D50 mov [esp+0x38], ebx
    CallAt(c, 0x0011D640, 0x001A2D59);  // 001A2D54 call 0x0011D640
    Push(c, 0x825F1Cu);  // 001A2D59 push 0x825F1C
    c.ecx = c.esp + 0x44u;  // 001A2D5E lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x001A2D67);  // 001A2D62 call 0x0011EB50
    Push(c, c.ecx);  // 001A2D67 push ecx
    c.eax = c.esp;  // 001A2D68 mov eax, esp
    c.ecx = c.esp + 0x28u;  // 001A2D6A lea ecx, [esp+0x28]
    W32(c.esp + 0x30u, c.esp);  // 001A2D6E mov [esp+0x30], esp
    Push(c, c.ecx);  // 001A2D72 push ecx
    W32(c.esp + 0x40u, 0x2u);  // 001A2D73 mov dword ptr [esp+0x40], 0x02
    W32(c.eax, c.esi);  // 001A2D7B mov [eax], esi
    CallAt(c, 0x001A11C0, 0x001A2D82);  // 001A2D7D call 0x001A11C0
    c.esp = c.esp + 0x8u;  // 001A2D82 add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 001A2D85 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.ebx);  // 001A2D89 mov [esp+0x38], ebx
    CallAt(c, 0x0011D640, 0x001A2D92);  // 001A2D8D call 0x0011D640
    Push(c, c.ecx);  // 001A2D92 push ecx
    W32(c.esp + 0x44u, c.esp);  // 001A2D93 mov [esp+0x44], esp
    c.eax = c.esp;  // 001A2D97 mov eax, esp
    c.edx = c.esp + 0x44u;  // 001A2D99 lea edx, [esp+0x44]
    Push(c, c.edx);  // 001A2D9D push edx
    W32(c.eax, c.esi);  // 001A2D9E mov [eax], esi
    CallAt(c, 0x001A11C0, 0x001A2DA5);  // 001A2DA0 call 0x001A11C0
    Push(c, c.esi);  // 001A2DA5 push esi
    c.ebp = c.eax;  // 001A2DA6 mov ebp, eax
    CallAt(c, 0x0011DB20, 0x001A2DAD);  // 001A2DA8 call 0x0011DB20
    c.edi = c.eax;  // 001A2DAD mov edi, eax
    c.esp = c.esp + 0xCu;  // 001A2DAF add esp, 0x0C
    if (c.edi == 0) {  // 001A2DB4 jnz 0x001A2DBB
        c.edi = 0x922E94u;  // 001A2DB6 mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001A2DBB push 0xFEDDBEA
    c.ecx = c.edi;  // 001A2DC0 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001A2DC7);  // 001A2DC2 call 0x0011DB70
    if (c.eax == 0) {  // 001A2DC9 jnz 0x001A2DDD
        c.eax = R32(0x922EC0u);  // 001A2DCB mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A2DD0 push eax
        Push(c, 0xFEDDBEAu);  // 001A2DD1 push 0xFEDDBEA
        c.ecx = c.edi;  // 001A2DD6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001A2DDD);  // 001A2DD8 call 0x0011EA10
    }
    c.ecx = R32(c.ebp);  // 001A2DDD mov ecx, [ebp]
    W32(c.eax, c.ecx);  // 001A2DE0 mov [eax], ecx
    Push(c, 0x825F08u);  // 001A2DE2 push 0x825F08
    c.ecx = c.esp + 0x2Cu;  // 001A2DE7 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x001A2DF0);  // 001A2DEB call 0x0011EB50
    Push(c, c.ecx);  // 001A2DF0 push ecx
    c.eax = c.esp;  // 001A2DF1 mov eax, esp
    c.edx = c.esp + 0x27u;  // 001A2DF3 lea edx, [esp+0x27]
    W32(c.esp + 0x44u, c.esp);  // 001A2DF7 mov [esp+0x44], esp
    Push(c, c.edx);  // 001A2DFB push edx
    W32(c.esp + 0x40u, 0x3u);  // 001A2DFC mov dword ptr [esp+0x40], 0x03
    W32(c.eax, c.esi);  // 001A2E04 mov [eax], esi
    CallAt(c, 0x00190610, 0x001A2E0B);  // 001A2E06 call 0x00190610
    c.esp = c.esp + 0x8u;  // 001A2E0B add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 001A2E0E lea ecx, [esp+0x28]
    W32(c.esp + 0x38u, c.ebx);  // 001A2E12 mov [esp+0x38], ebx
    CallAt(c, 0x0011D640, 0x001A2E1B);  // 001A2E16 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 001A2E1B mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 001A2E1F pop edi
    c.esi = Pop(c);  // 001A2E20 pop esi
    c.ebp = Pop(c);  // 001A2E21 pop ebp
    W32(c.fs_base, c.ecx);  // 001A2E22 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001A2E29 pop ebx
    c.esp = c.esp + 0x2Cu;  // 001A2E2A add esp, 0x2C
    return Ret(c);  // 001A2E2D ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00119A80) { ScrHandle_GetString2AA0(ctx); }
DECOMP_FUNC(00119B70) { ScrHandle_GetString2AE0(ctx); }
DECOMP_FUNC(00119BE0) { ScrHandle_GetString2AE8(ctx); }
DECOMP_FUNC(00119C90) { ScrHandle_GetString2B10(ctx); }
DECOMP_FUNC(00119DE0) { ScrHandle_GetString2B28(ctx); }
DECOMP_FUNC(00119E50) { ScrHandle_GetString2B48(ctx); }
DECOMP_FUNC(00119EF0) { ScrHandle_GetString2B50(ctx); }
DECOMP_FUNC(0011A030) { ScrHandle_GetString2C18(ctx); }
DECOMP_FUNC(0011A0D0) { ScrHandle_GetString2C28(ctx); }
DECOMP_FUNC(0011A170) { ScrHandle_GetString2C40(ctx); }
DECOMP_FUNC(0011A560) { ScrValue_GetString267C(ctx); }
DECOMP_FUNC(0011A6B0) { ScrValue_GetString22D8(ctx); }
DECOMP_FUNC(0011A9B0) { ScrLevel_Dtor(ctx); }
DECOMP_FUNC(0011B130) { ScrSystem_Dtor(ctx); }
DECOMP_FUNC(0011B2D0) { ScrHandle_GetString2DC8(ctx); }
DECOMP_FUNC(0011CAE0) { ScrHandle_GetString2D28(ctx); }
DECOMP_FUNC(00121270) { Scr_RegisterLevelVars(ctx); }
DECOMP_FUNC(00121420) { Scr_TraceDown(ctx); }
DECOMP_FUNC(00135ED0) { Scr_SetArgFlags(ctx); }
DECOMP_FUNC(00138A40) { Scr_CountArgMatches(ctx); }
DECOMP_FUNC(0013DDF0) { Scr_GetArgIntPair(ctx); }
DECOMP_FUNC(0014E8C0) { ScrEnt_TrackPlayer(ctx); }
DECOMP_FUNC(0015D170) { Scr_SetMenuStrings(ctx); }
DECOMP_FUNC(001653B0) { Scr_SpawnFromArgs(ctx); }
DECOMP_FUNC(0017A650) { ScrCallRecord_Init(ctx); }
DECOMP_FUNC(0017B780) { ScrCallRecord_Dtor(ctx); }
DECOMP_FUNC(0017E090) { PtrVector_FillConstruct(ctx); }
DECOMP_FUNC(0017E2C0) { KeyArrayList_InsertRange(ctx); }
DECOMP_FUNC(0017F4E0) { KeyArrayList_InsertRange2(ctx); }
DECOMP_FUNC(0017F860) { KeyArrayList_InsertRange3(ctx); }
DECOMP_FUNC(001811E0) { ScrHandle_GetString2AD8(ctx); }
DECOMP_FUNC(001813D0) { ScrHandle_GetField976440(ctx); }
DECOMP_FUNC(00181450) { ScrHandle_GetString2D40(ctx); }
DECOMP_FUNC(001815A0) { ScrValue_GetString23E4(ctx); }
DECOMP_FUNC(0019B390) { ScrEnt_SetStringIfValid(ctx); }
DECOMP_FUNC(001A0EA0) { EntTable_AddEntry(ctx); }
DECOMP_FUNC(001A2CD0) { ScrEnt_InitFields(ctx); }

// ---- from scr_ent_api.cpp ----
// Game script interface functions for entities by handle (agent 1, round 23), part 2: script entities, turrets
// (+0x24c: arcs, speeds, range, target, flags), flags of entities (+0x10, +0x2a4), launches, view kicks, stances,
// health fractions, centers, attachments, targetnames and the link-to switch, from the table the game's script
// interface fills at 0x302xxx-0x30bxxx.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Level_AddListEntry (002F9410): a value added to one of two lists of the object at [0x95f8f0]+0x24: 0 and 1 to +0xa0 (count +0xe4, at most 3), others to +0xac (count +0xe8, at most 12); the count goes up either way
void Level_AddListEntry(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 002F9410 mov edx, [esp+0x04]
    ua = c.edx;
    c.eax = R32(0x95F8F0u);  // 002F9416 mov eax, [0x0095F8F0]
    c.eax = R32(c.eax + 0x24u);  // 002F941B mov eax, [eax+0x24]
    if (ua == 0) goto loc_002F943F;  // 002F941E jz 0x002F943F
    if (c.edx == 0x1u) goto loc_002F943F;  // 002F9423 jz 0x002F943F
    c.ecx = R32(c.eax + 0xE8u);  // 002F9425 mov ecx, [eax+0xE8]
    c.ecx = c.ecx + 1u;  // 002F942B inc ecx
    ua = c.ecx; ub = 0xCu;
    W32(c.eax + 0xE8u, c.ecx);  // 002F942F mov [eax+0xE8], ecx
    if (int32_t(ua) > int32_t(ub)) goto loc_002F9458;  // 002F9435 jnle 0x002F9458
    W32(c.eax + c.ecx * 4 + 0xACu, c.edx);  // 002F9437 mov [eax+ecx*4+0xAC], edx
    return Ret(c);  // 002F943E ret
loc_002F943F:
    c.ecx = R32(c.eax + 0xE4u);  // 002F943F mov ecx, [eax+0xE4]
    c.ecx = c.ecx + 1u;  // 002F9445 inc ecx
    ua = c.ecx; ub = 0x3u;
    W32(c.eax + 0xE4u, c.ecx);  // 002F9449 mov [eax+0xE4], ecx
    if (int32_t(ua) > int32_t(ub)) goto loc_002F9458;  // 002F944F jnle 0x002F9458
    W32(c.eax + c.ecx * 4 + 0xA0u, c.edx);  // 002F9451 mov [eax+ecx*4+0xA0], edx
loc_002F9458:
    return Ret(c);  // 002F9458 ret
}

// Client_ViewKick (002F9BF0): an entity handle, damage and a point: its client's kick +0x5d4 = (health +0x354 * damage + 50) / 100 (va message when negative), its direction +0x5d8..+0x5e0 the client origin minus the point
void Client_ViewKick(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9BF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9BF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9BF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9CC5;  // 002F9C00 jnl 0x002F9CC5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9C06 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9C0D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9CC5;  // 002F9C12 jnz 0x002F9CC5
    Push(c, c.esi);  // 002F9C18 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002F9C19 mov esi, [eax*8+0x97A968]
    if (c.esi != 0) {  // 002F9C22 jz 0x002F9CC4
        c.ecx = R32(c.esi + 0x354u);  // 002F9C28 mov ecx, [esi+0x354]
        c.ecx = uint32_t(int32_t(c.ecx) * int32_t(R32(c.esp + 0xCu)));  // 002F9C2E imul ecx, [esp+0x0C]
        c.ecx = c.ecx + 0x32u;  // 002F9C33 add ecx, 0x32
        c.eax = 0x51EB851Fu;  // 002F9C36 mov eax, 0x51EB851F
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002F9C3B imul ecx
        c.ecx = R32(c.esi + 0x23Cu);  // 002F9C3D mov ecx, [esi+0x23C]
        c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 002F9C43 sar edx, 0x05
        c.eax = c.edx;  // 002F9C46 mov eax, edx
        c.eax = c.eax >> 31u;  // 002F9C48 shr eax, 0x1F
        c.eax = c.eax + c.edx;  // 002F9C4B add eax, edx
        W32(c.ecx + 0x5D4u, c.eax);  // 002F9C4D mov [ecx+0x5D4], eax
        c.edx = R32(c.esi + 0x23Cu);  // 002F9C53 mov edx, [esi+0x23C]
        c.eax = R32(c.edx + 0x5D4u);  // 002F9C59 mov eax, [edx+0x5D4]
        if (int32_t(c.eax) < 0) {  // 002F9C61 jnl 0x002F9C7A
            { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002F9C63 fild [esp+0x0C]
            c.esp = c.esp - 0x8u;  // 002F9C67 sub esp, 0x08
            { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002F9C6A fstp [esp]
            Push(c, 0x831F1Cu);  // 002F9C6D push 0x831F1C
            CallAt(c, 0x002A93D0, 0x002F9C77);  // 002F9C72 call 0x002A93D0
            c.esp = c.esp + 0xCu;  // 002F9C77 add esp, 0x0C
        }
        c.eax = R32(c.esi + 0x23Cu);  // 002F9C7A mov eax, [esi+0x23C]
        LoadSS(c, 0, R32(c.eax));  // 002F9C80 movss xmm0, dword ptr [eax]
        c.ecx = R32(c.esp + 0x10u);  // 002F9C84 mov ecx, [esp+0x10]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx);  // 002F9C88 subss xmm0, [ecx]
        W32(c.eax + 0x5D8u, c.xmm[0].u[0]);  // 002F9C8C movss [eax+0x5D8], xmm0
        c.eax = R32(c.esi + 0x23Cu);  // 002F9C94 mov eax, [esi+0x23C]
        LoadSS(c, 0, R32(c.eax + 0x4u));  // 002F9C9A movss xmm0, dword ptr [eax+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x4u);  // 002F9C9F subss xmm0, [ecx+0x04]
        W32(c.eax + 0x5DCu, c.xmm[0].u[0]);  // 002F9CA4 movss [eax+0x5DC], xmm0
        c.esi = R32(c.esi + 0x23Cu);  // 002F9CAC mov esi, [esi+0x23C]
        LoadSS(c, 0, R32(c.esi + 0x8u));  // 002F9CB2 movss xmm0, dword ptr [esi+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);  // 002F9CB7 subss xmm0, [ecx+0x08]
        W32(c.esi + 0x5E0u, c.xmm[0].u[0]);  // 002F9CBC movss [esi+0x5E0], xmm0
    }
    c.esi = Pop(c);  // 002F9CC4 pop esi
loc_002F9CC5:
    return Ret(c);  // 002F9CC5 ret
}

// Client_ClearKickAngles (002F9CD0): an entity handle: its client's +0x4f4..+0x4fc zeroed
void Client_ClearKickAngles(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9CD0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9CD4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9CD6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9D21;  // 002F9CE0 jnl 0x002F9D21
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9CE2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9CE9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9D21;  // 002F9CEE jnz 0x002F9D21
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9CF0 mov eax, [eax*8+0x97A968]
    c.ecx = 0u;  // 002F9CF7 xor ecx, ecx
    if (c.eax == c.ecx) goto loc_002F9D21;  // 002F9CFB jz 0x002F9D21
    c.edx = R32(c.eax + 0x23Cu);  // 002F9CFD mov edx, [eax+0x23C]
    W32(c.edx + 0x4F4u, c.ecx);  // 002F9D03 mov [edx+0x4F4], ecx
    c.edx = R32(c.eax + 0x23Cu);  // 002F9D09 mov edx, [eax+0x23C]
    W32(c.edx + 0x4F8u, c.ecx);  // 002F9D0F mov [edx+0x4F8], ecx
    c.eax = R32(c.eax + 0x23Cu);  // 002F9D15 mov eax, [eax+0x23C]
    W32(c.eax + 0x4FCu, c.ecx);  // 002F9D1B mov [eax+0x4FC], ecx
loc_002F9D21:
    return Ret(c);  // 002F9D21 ret
}

// Client_GetStance (002F9D90): an entity handle: its client's stance (+0x2c bit 0, bit 1, else) as one of three script strings (0x984bd4, 0x984ae4, 0x984c2c) into the out string (0x11d600)
void Client_GetStance(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9D90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9D94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9D96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9DFC;  // 002F9DA0 jnl 0x002F9DFC
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9DA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9DA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9DFC;  // 002F9DAE jnz 0x002F9DFC
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9DB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9DFC;  // 002F9DB9 jz 0x002F9DFC
    c.eax = R32(c.eax + 0x23Cu);  // 002F9DBB mov eax, [eax+0x23C]
    if (c.eax == 0) goto loc_002F9DFC;  // 002F9DC3 jz 0x002F9DFC
    c.eax = R32(c.eax + 0x2Cu);  // 002F9DC5 mov eax, [eax+0x2C]
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 002F9DCA jz 0x002F9DDB
        c.ecx = R32(c.esp + 0x8u);  // 002F9DCC mov ecx, [esp+0x08]
        Push(c, 0x984BD4u);  // 002F9DD0 push 0x984BD4
        CallAt(c, 0x0011D600, 0x002F9DDA);  // 002F9DD5 call 0x0011D600
        return Ret(c);  // 002F9DDA ret
    }
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 002F9DDD jz 0x002F9DEE
        c.ecx = R32(c.esp + 0x8u);  // 002F9DDF mov ecx, [esp+0x08]
        Push(c, 0x984AE4u);  // 002F9DE3 push 0x984AE4
        CallAt(c, 0x0011D600, 0x002F9DED);  // 002F9DE8 call 0x0011D600
        return Ret(c);  // 002F9DED ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 002F9DEE mov ecx, [esp+0x08]
    Push(c, 0x984C2Cu);  // 002F9DF2 push 0x984C2C
    CallAt(c, 0x0011D600, 0x002F9DFC);  // 002F9DF7 call 0x0011D600
loc_002F9DFC:
    return Ret(c);  // 002F9DFC ret
}
}  // namespace
DECOMP_FUNC(002F9410) { decomp::Level_AddListEntry(ctx); }
DECOMP_FUNC(002F9BF0) { decomp::Client_ViewKick(ctx); }
DECOMP_FUNC(002F9CD0) { decomp::Client_ClearKickAngles(ctx); }
DECOMP_FUNC(002F9D90) { decomp::Client_GetStance(ctx); }

// ---- from scr_game_api.cpp ----
// Game script interface functions (agent 1, round 23): the server's load commands, the functions the game's script
// interface table (filled at 0x302xxx-0x30bxxx) points to for entities by handle (vehicles +0x248, clients +0x23c,
// actors +0x240: flags, speeds, goals, weapons and buttons), hud elements' timed moves, values and timers, the game's
// alloc and free, persistent values, the pad stick and two small event constructors.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// GameApi_GetPadStick (002F4C20): the stick of the pad (0x8d50d8, or pad 0 when -1) read (IN_PadCreate, IN_PadGetStick) into two out floats (stack 2 and 3), each scaled by 1/127 (0x83ec60); zero first
void GameApi_GetPadStick(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.xmm[0] = X86Xmm{};  // 002F4C20 xorps xmm0, xmm0
    c.eax = R32(0x8D50D8u);  // 002F4C23 mov eax, [0x008D50D8]
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 002F4C2B push esi
    c.esi = R32(c.esp + 0xCu);  // 002F4C2C mov esi, [esp+0x0C]
    Push(c, c.edi);  // 002F4C30 push edi
    c.edi = R32(c.esp + 0x14u);  // 002F4C31 mov edi, [esp+0x14]
    W32(c.esi, c.xmm[0].u[0]);  // 002F4C35 movss [esi], xmm0
    W32(c.edi, c.xmm[0].u[0]);  // 002F4C39 movss [edi], xmm0
    if (ua != ub) {  // 002F4C3D jz 0x002F4C51
        c.ecx = c.esp + 0x14u;  // 002F4C3F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 002F4C43 push ecx
        c.ecx = R32(c.esp + 0x10u);  // 002F4C44 mov ecx, [esp+0x10]
        c.edx = c.esp + 0x14u;  // 002F4C48 lea edx, [esp+0x14]
        Push(c, c.edx);  // 002F4C4C push edx
        Push(c, c.ecx);  // 002F4C4D push ecx
        Push(c, c.eax);  // 002F4C4E push eax
        goto loc_002F4C62;  // 002F4C4F jmp 0x002F4C62
    }
    c.ecx = R32(c.esp + 0xCu);  // 002F4C51 mov ecx, [esp+0x0C]
    c.edx = c.esp + 0x14u;  // 002F4C55 lea edx, [esp+0x14]
    Push(c, c.edx);  // 002F4C59 push edx
    c.eax = c.esp + 0x14u;  // 002F4C5A lea eax, [esp+0x14]
    Push(c, c.eax);  // 002F4C5E push eax
    Push(c, c.ecx);  // 002F4C5F push ecx
    Push(c, 0x0u);  // 002F4C60 push 0x00
loc_002F4C62:
    CallAt(c, 0x00055E40, 0x002F4C67);  // 002F4C62 call 0x00055E40
    c.ecx = c.eax;  // 002F4C67 mov ecx, eax
    CallAt(c, 0x000569C0, 0x002F4C6E);  // 002F4C69 call 0x000569C0
    LoadSS(c, 0, R32(0x83EC60u));  // 002F4C6E movss xmm0, dword ptr [0x0083EC60]
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x10u)));  // 002F4C76 cvtsi2ss xmm1, [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002F4C7C mulss xmm1, xmm0
    W32(c.esi, c.xmm[1].u[0]);  // 002F4C80 movss [esi], xmm1
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x14u)));  // 002F4C84 cvtsi2ss xmm1, [esp+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002F4C8A mulss xmm1, xmm0
    W32(c.edi, c.xmm[1].u[0]);  // 002F4C8E movss [edi], xmm1
    c.edi = Pop(c);  // 002F4C92 pop edi
    c.esi = Pop(c);  // 002F4C93 pop esi
    return Ret(c);  // 002F4C94 ret
}

// GameApi_GetWeaponName (002F4DD0): a weapon's name (its def from 0x95f4d8 by the index at arg0+arg1, +8) set into the script string (stack 3, ScriptString_SetText); nothing for no def
void GameApi_GetWeaponName(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002F4DD0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002F4DD4 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx + c.eax * 1);  // 002F4DD8 mov edx, [ecx+eax*1]
    c.eax = R32(0x95F4D8u);  // 002F4DDB mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.edx * 4);  // 002F4DE0 mov eax, [eax+edx*4]
    if (c.eax != 0) {  // 002F4DE5 jz 0x002F4DF4
        c.ecx = R32(c.eax + 0x8u);  // 002F4DE7 mov ecx, [eax+0x08]
        Push(c, c.ecx);  // 002F4DEA push ecx
        c.ecx = R32(c.esp + 0x10u);  // 002F4DEB mov ecx, [esp+0x10]
        CallAt(c, 0x0011DD20, 0x002F4DF4);  // 002F4DEF call 0x0011DD20
    }
    return Ret(c);  // 002F4DF4 ret
}

// Obj_SetRangeAtLeast4 (002F4E20): eax the value, ecx the object: the value raised to at least 4 (0x83100c) stored at [ecx+4]+0x18 and its square at +0x1c
void Obj_SetRangeAtLeast4(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(c.eax));  // 002F4E20 movss xmm0, dword ptr [eax]
    LoadSS(c, 1, R32(0x83100Cu));  // 002F4E24 movss xmm1, dword ptr [0x0083100C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.eax = R32(c.ecx + 0x4u);  // 002F4E2F mov eax, [ecx+0x04]
    if (fa > fb) {  // 002F4E32 jbe 0x002F4E37
        c.xmm[0] = c.xmm[1];  // 002F4E34 movaps xmm0, xmm1
    }
    c.xmm[1] = c.xmm[0];  // 002F4E37 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002F4E3A mulss xmm1, xmm0
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002F4E3E movss [eax+0x18], xmm0
    W32(c.eax + 0x1Cu, c.xmm[1].u[0]);  // 002F4E43 movss [eax+0x1C], xmm1
    return Ret(c);  // 002F4E48 ret
}

// GameApi_Free (002F5440): a block freed: into the small heap (0x95f4a4) when it owns it, else the main heap (0x95f4a0)
void GameApi_Free(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F4A4u);  // 002F5440 mov ecx, [0x0095F4A4]
    Push(c, c.esi);  // 002F5446 push esi
    c.esi = R32(c.esp + 0x8u);  // 002F5447 mov esi, [esp+0x08]
    Push(c, c.esi);  // 002F544B push esi
    CallAt(c, 0x00044960, 0x002F5451);  // 002F544C call 0x00044960
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 002F5453 push esi
    if (ua != 0) {  // 002F5454 jz 0x002F5463
        c.ecx = R32(0x95F4A4u);  // 002F5456 mov ecx, [0x0095F4A4]
        CallAt(c, 0x00044910, 0x002F5461);  // 002F545C call 0x00044910
        c.esi = Pop(c);  // 002F5461 pop esi
        return Ret(c);  // 002F5462 ret
    }
    c.ecx = R32(0x95F4A0u);  // 002F5463 mov ecx, [0x0095F4A0]
    CallAt(c, 0x00042E30, 0x002F546E);  // 002F5469 call 0x00042E30
    c.esi = Pop(c);  // 002F546E pop esi
    return Ret(c);  // 002F546F ret
}

// GameApi_SetPersistentVector (002F5960): a persistent value (Persistent_SetValue, ebx 3) set from a vector (stack 2) under a name (stack 1)
void GameApi_SetPersistentVector(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 002F5960 sub esp, 0x0C
    c.eax = R32(c.esp + 0x14u);  // 002F5963 mov eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 002F5967 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002F5969 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 002F596C mov eax, [eax+0x08]
    W32(c.esp, c.ecx);  // 002F596F mov [esp], ecx
    Push(c, c.ebx);  // 002F5972 push ebx
    c.ecx = c.esp + 0x4u;  // 002F5973 lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, c.edx);  // 002F5977 mov [esp+0x08], edx
    c.edx = R32(c.esp + 0x14u);  // 002F597B mov edx, [esp+0x14]
    Push(c, c.ecx);  // 002F597F push ecx
    c.ecx = R32(0x95F4E0u);  // 002F5980 mov ecx, [0x0095F4E0]
    c.ebx = 0x3u;  // 002F5986 mov ebx, 0x03
    W32(c.esp + 0x10u, c.eax);  // 002F598B mov [esp+0x10], eax
    CallAt(c, 0x002B49A0, 0x002F5994);  // 002F598F call 0x002B49A0
    c.ebx = Pop(c);  // 002F5994 pop ebx
    c.esp = c.esp + 0xCu;  // 002F5995 add esp, 0x0C
    return Ret(c);  // 002F5998 ret
}

// GameApi_SetPersistentInt (002F59A0): a persistent value (Persistent_SetValue, ebx 1) set from a word (stack 2) under a name (stack 1)
void GameApi_SetPersistentInt(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002F59A0 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 002F59A4 mov edx, [esp+0x04]
    Push(c, c.ebx);  // 002F59A8 push ebx
    c.ecx = c.esp + 0xCu;  // 002F59A9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002F59AD push ecx
    c.ecx = R32(0x95F4E0u);  // 002F59AE mov ecx, [0x0095F4E0]
    c.ebx = 0x1u;  // 002F59B4 mov ebx, 0x01
    W32(c.esp + 0x10u, c.eax);  // 002F59B9 mov [esp+0x10], eax
    CallAt(c, 0x002B49A0, 0x002F59C2);  // 002F59BD call 0x002B49A0
    c.ebx = Pop(c);  // 002F59C2 pop ebx
    return Ret(c);  // 002F59C3 ret
}

// GameApi_HandleIsSet (002F5C50): 1 when a handle is neither 0 nor -1
void GameApi_HandleIsSet(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5C50 mov eax, [esp+0x04]
    if (c.eax == 0) goto loc_002F5C66;  // 002F5C56 jz 0x002F5C66
    if (c.eax == 0xFFFFFFFFu) goto loc_002F5C66;  // 002F5C5B jz 0x002F5C66
    c.eax = 0x1u;  // 002F5C5D mov eax, 0x01
    c.eax = (c.eax & 0xFF);  // 002F5C62 movzx eax, al
    return Ret(c);  // 002F5C65 ret
loc_002F5C66:
    c.eax = 0u;  // 002F5C66 xor eax, eax
    c.eax = (c.eax & 0xFF);  // 002F5C68 movzx eax, al
    return Ret(c);  // 002F5C6B ret
}

// GameApi_Alloc (002F62D0): a block allocated: from the small heap (0x95f4a4) when the size fits its largest class, else (or when that fails) the main heap (0x95f4a0); int3 when both fail
void GameApi_Alloc(X86Context& c) {
    c.ecx = R32(0x95F4A4u);  // 002F62D0 mov ecx, [0x0095F4A4]
    c.eax = R32(c.ecx + 0x24u);  // 002F62D6 mov eax, [ecx+0x24]
    c.eax = c.eax - 1u;  // 002F62D9 dec eax
    c.edx = 0u;  // 002F62DA xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 002F62DE setle dl
    Push(c, c.esi);  // 002F62E1 push esi
    c.esi = R32(c.esp + 0x8u);  // 002F62E2 mov esi, [esp+0x08]
    c.edx = c.edx - 1u;  // 002F62E6 dec edx
    c.eax = c.eax & c.edx;  // 002F62E7 and eax, edx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2 + 0x28u)))));  // 002F62E9 movsx eax, word ptr [ecx+eax*2+0x28]
    if (c.esi <= c.eax) {  // 002F62F0 jnbe 0x002F62FE
        Push(c, 0x0u);  // 002F62F2 push 0x00
        Push(c, c.esi);  // 002F62F4 push esi
        CallAt(c, 0x00044850, 0x002F62FA);  // 002F62F5 call 0x00044850
        if (c.eax != 0) goto loc_002F6314;  // 002F62FC jnz 0x002F6314
    }
    c.ecx = R32(c.esp + 0xCu);  // 002F62FE mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002F6302 push ecx
    c.ecx = R32(0x95F4A0u);  // 002F6303 mov ecx, [0x0095F4A0]
    Push(c, c.esi);  // 002F6309 push esi
    CallAt(c, 0x00042DE0, 0x002F630F);  // 002F630A call 0x00042DE0
    if (c.eax != 0) goto loc_002F6314;  // 002F6311 jnz 0x002F6314
    x86_trap(c, 0x2F6313, "int3");  // 002F6313 int3
loc_002F6314:
    c.esi = Pop(c);  // 002F6314 pop esi
    return Ret(c);  // 002F6315 ret
}

// EventA_Construct (002F64C0): eax the object: vtable 0x83181c, +4, +8, +0xc zeroed, +0x10 2, +0x14 the argument, +0x18 edx
void EventA_Construct(X86Context& c) {
    c.ecx = 0u;  // 002F64C0 xor ecx, ecx
    W32(c.eax + 0x4u, c.ecx);  // 002F64C2 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 002F64C5 mov [eax+0x08], ecx
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 002F64C8 mov byte ptr [eax+0x0C], cl
    c.ecx = R32(c.esp + 0x4u);  // 002F64CB mov ecx, [esp+0x04]
    W32(c.eax + 0x10u, 0x2u);  // 002F64CF mov dword ptr [eax+0x10], 0x02
    W32(c.eax, 0x83181Cu);  // 002F64D6 mov dword ptr [eax], 0x83181C
    W32(c.eax + 0x14u, c.ecx);  // 002F64DC mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.edx);  // 002F64DF mov [eax+0x18], edx
    return Ret(c, 0x4);  // 002F64E2 ret 0x04
}

// EventB_Construct (002F64F0): eax the object: vtable 0x83182c, +4, +8, +0xc zeroed, +0x10..+0x18 the arguments, +0x1c xmm0
void EventB_Construct(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 002F64F0 mov edx, [esp+0x04]
    c.ecx = 0u;  // 002F64F4 xor ecx, ecx
    W32(c.eax + 0x4u, c.ecx);  // 002F64F6 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 002F64F9 mov [eax+0x08], ecx
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 002F64FC mov byte ptr [eax+0x0C], cl
    c.ecx = R32(c.esp + 0xCu);  // 002F64FF mov ecx, [esp+0x0C]
    W32(c.eax + 0x10u, c.ecx);  // 002F6503 mov [eax+0x10], ecx
    c.ecx = R32(c.esp + 0x8u);  // 002F6506 mov ecx, [esp+0x08]
    W32(c.eax, 0x83182Cu);  // 002F650A mov dword ptr [eax], 0x83182C
    W32(c.eax + 0x14u, c.edx);  // 002F6510 mov [eax+0x14], edx
    W32(c.eax + 0x18u, c.ecx);  // 002F6513 mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 002F6516 movss [eax+0x1C], xmm0
    return Ret(c, 0xC);  // 002F651B ret 0x0C
}

// HandleTable_Lookup (002F6520): eax a record: the pointer for its handle (+8: index in the low byte, serial above) from the table 0x8dd228, 0 when stale
void HandleTable_Lookup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0x8u);  // 002F6520 mov edx, [eax+0x08]
    c.ecx = c.edx;  // 002F6523 mov ecx, edx
    c.ecx = c.ecx & 0xFFu;  // 002F6525 and ecx, 0xFF
    c.eax = 0u;  // 002F652B xor eax, eax
    if (int32_t(c.ecx) >= int32_t(0x100u)) goto loc_002F654C;  // 002F6533 jnl 0x002F654C
    Push(c, c.esi);  // 002F6535 push esi
    c.esi = R32(c.ecx * 8 + 0x8DD22Cu);  // 002F6536 mov esi, [ecx*8+0x8DD22C]
    c.edx = c.edx >> 8u;  // 002F653D shr edx, 0x08
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 002F6542 pop esi
    if (ua != ub) goto loc_002F654C;  // 002F6543 jnz 0x002F654C
    c.eax = R32(c.ecx * 8 + 0x8DD228u);  // 002F6545 mov eax, [ecx*8+0x8DD228]
loc_002F654C:
    return Ret(c);  // 002F654C ret
}

// ScrLists_Init (002F6570): esi the object: its three list heads (+0, +0x14, +0x24) emptied, the handle table at +0x30 set up (HandleTable256_Init), +0x854..+0x85c zeroed
void ScrLists_Init(X86Context& c) {
    Push(c, c.edi);  // 002F6570 push edi
    c.edi = 0u;  // 002F6571 xor edi, edi
    W32(c.esi + 0x8u, c.edi);  // 002F6573 mov [esi+0x08], edi
    W32(c.esi, c.edi);  // 002F6576 mov [esi], edi
    c.eax = c.esi + 0x8u;  // 002F6578 lea eax, [esi+0x08]
    W32(c.esi + 0x4u, c.eax);  // 002F657B mov [esi+0x04], eax
    c.ecx = c.esi + 0x4u;  // 002F657E lea ecx, [esi+0x04]
    W32(c.esi + 0xCu, c.ecx);  // 002F6581 mov [esi+0x0C], ecx
    W32(c.esi + 0x18u, c.edi);  // 002F6584 mov [esi+0x18], edi
    c.eax = c.esi + 0x18u;  // 002F6587 lea eax, [esi+0x18]
    W32(c.esi + 0x14u, c.eax);  // 002F658A mov [esi+0x14], eax
    c.ecx = c.esi + 0x14u;  // 002F658D lea ecx, [esi+0x14]
    W32(c.esi + 0x1Cu, c.ecx);  // 002F6590 mov [esi+0x1C], ecx
    W32(c.esi + 0x10u, c.edi);  // 002F6593 mov [esi+0x10], edi
    c.eax = c.esi + 0x28u;  // 002F6596 lea eax, [esi+0x28]
    c.ecx = c.esi + 0x24u;  // 002F6599 lea ecx, [esi+0x24]
    W32(c.ecx, c.eax);  // 002F659C mov [ecx], eax
    W32(c.eax, c.edi);  // 002F659E mov [eax], edi
    c.eax = c.esi + 0x30u;  // 002F65A0 lea eax, [esi+0x30]
    W32(c.esi + 0x20u, c.edi);  // 002F65A3 mov [esi+0x20], edi
    W32(c.esi + 0x2Cu, c.ecx);  // 002F65A6 mov [esi+0x2C], ecx
    CallAt(c, 0x00014780, 0x002F65AE);  // 002F65A9 call 0x00014780
    W32(c.esi + 0x854u, c.edi);  // 002F65AE mov [esi+0x854], edi
    W32(c.esi + 0x858u, c.edi);  // 002F65B4 mov [esi+0x858], edi
    W32(c.esi + 0x85Cu, c.edi);  // 002F65BA mov [esi+0x85C], edi
    c.eax = c.esi;  // 002F65C0 mov eax, esi
    c.edi = Pop(c);  // 002F65C2 pop edi
    return Ret(c);  // 002F65C3 ret
}

// GameApi_GetOwnerEntity (002F6D70): an entity handle: the live entity of its owner handle (+0x1a0), else 0
void GameApi_GetOwnerEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F6D70 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6D74 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6D76 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6DCE;  // 002F6D80 jnl 0x002F6DCE
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6D82 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6D89 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6DCE;  // 002F6D8E jnz 0x002F6DCE
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6D90 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6DCE;  // 002F6D99 jz 0x002F6DCE
    c.eax = R32(c.eax + 0x1A0u);  // 002F6D9B mov eax, [eax+0x1A0]
    c.ecx = c.eax;  // 002F6DA1 mov ecx, eax
    c.ecx = c.ecx & 0xFFFu;  // 002F6DA3 and ecx, 0xFFF
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_002F6DCE;  // 002F6DAF jnl 0x002F6DCE
    Push(c, c.esi);  // 002F6DB1 push esi
    c.esi = R32(c.ecx * 8 + 0x97A96Cu);  // 002F6DB2 mov esi, [ecx*8+0x97A96C]
    c.edx = c.eax;  // 002F6DB9 mov edx, eax
    c.edx = c.edx >> 12u;  // 002F6DBB shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 002F6DC0 pop esi
    if (ua != ub) goto loc_002F6DCE;  // 002F6DC1 jnz 0x002F6DCE
    c.edx = R32(c.ecx * 8 + 0x97A968u);  // 002F6DC3 mov edx, [ecx*8+0x97A968]
    if (c.edx != 0) goto loc_002F6DD0;  // 002F6DCC jnz 0x002F6DD0
loc_002F6DCE:
    c.eax = 0u;  // 002F6DCE xor eax, eax
loc_002F6DD0:
    return Ret(c);  // 002F6DD0 ret
}

// Client_SetNoInput (002F7980): an entity handle: its client's (+0x23c) +0x630 set to (byte argument == 0)
void Client_SetNoInput(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7980 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7984 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7986 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F79C6;  // 002F7990 jnl 0x002F79C6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7992 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7999 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F79C6;  // 002F799E jnz 0x002F79C6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F79A0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F79C6;  // 002F79A9 jz 0x002F79C6
    c.eax = R32(c.eax + 0x23Cu);  // 002F79AB mov eax, [eax+0x23C]
    if (c.eax == 0) goto loc_002F79C6;  // 002F79B3 jz 0x002F79C6
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x8u)));  // 002F79B5 mov dl, byte ptr [esp+0x08]
    c.ecx = 0u;  // 002F79B9 xor ecx, ecx
    SetLow8(c.ecx, ((c.edx & 0xFF) == 0) ? 1u : 0u);  // 002F79BD setz cl
    W32(c.eax + 0x630u, c.ecx);  // 002F79C0 mov [eax+0x630], ecx
loc_002F79C6:
    return Ret(c);  // 002F79C6 ret
}

// Client_IsLinkedTo (002F79D0): two entity handles: true when the first one's client (+0x23c) +0x5f4 is the second's entity
void Client_IsLinkedTo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F79D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F79D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F79D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7A05;  // 002F79E0 jnl 0x002F7A05
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F79E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F79E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7A05;  // 002F79EE jnz 0x002F7A05
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F79F0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7A05;  // 002F79F9 jz 0x002F7A05
    c.edx = R32(c.eax + 0x23Cu);  // 002F79FB mov edx, [eax+0x23C]
    if (c.edx != 0) goto loc_002F7A08;  // 002F7A03 jnz 0x002F7A08
loc_002F7A05:
    SetLow8(c.eax, 0u);  // 002F7A05 xor al, al
    return Ret(c);  // 002F7A07 ret
loc_002F7A08:
    c.ecx = R32(c.esp + 0x8u);  // 002F7A08 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 002F7A0C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7A0E and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002F7A18 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F7A34;  // 002F7A19 jnl 0x002F7A34
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 002F7A1B mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7A22 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_002F7A34;  // 002F7A27 jnz 0x002F7A34
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7A29 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_002F7A38;  // 002F7A32 jnz 0x002F7A38
loc_002F7A34:
    SetLow8(c.eax, 0u);  // 002F7A34 xor al, al
    c.esi = Pop(c);  // 002F7A36 pop esi
    return Ret(c);  // 002F7A37 ret
loc_002F7A38:
    c.esi = R32(c.edx + 0x5F4u);  // 002F7A38 mov esi, [edx+0x5F4]
    c.ecx = 0u;  // 002F7A3E xor ecx, ecx
    SetLow8(c.ecx, (c.esi == c.eax) ? 1u : 0u);  // 002F7A42 setz cl
    SetLow8(c.eax, (c.ecx & 0xFF));  // 002F7A45 mov al, cl
    c.esi = Pop(c);  // 002F7A47 pop esi
    return Ret(c);  // 002F7A48 ret
}

// Client_SetFlag800000 (002F7AA0): an entity handle: its client's +0x2c bit 0x800000 cleared for a true byte argument, set for false
void Client_SetFlag800000(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F7AA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7AA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7AA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7AF9;  // 002F7AB0 jnl 0x002F7AF9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7AB2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7AB9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7AF9;  // 002F7ABE jnz 0x002F7AF9
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7AC0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7AF9;  // 002F7AC9 jz 0x002F7AF9
    c.ecx = R32(c.eax + 0x23Cu);  // 002F7ACB mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_002F7AF9;  // 002F7AD3 jz 0x002F7AF9
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 002F7AD5 mov cl, byte ptr [esp+0x08]
    c.eax = R32(c.eax + 0x23Cu);  // 002F7AD9 mov eax, [eax+0x23C]
    ua = (c.ecx & 0xFF);
    c.ecx = R32(c.eax + 0x2Cu);  // 002F7AE1 mov ecx, [eax+0x2C]
    if (ua != 0) {  // 002F7AE4 jz 0x002F7AF0
        c.ecx = c.ecx & 0xFF7FFFFFu;  // 002F7AE6 and ecx, 0xFF7FFFFF
        W32(c.eax + 0x2Cu, c.ecx);  // 002F7AEC mov [eax+0x2C], ecx
        return Ret(c);  // 002F7AEF ret
    }
    c.ecx = c.ecx | 0x800000u;  // 002F7AF0 or ecx, 0x800000
    W32(c.eax + 0x2Cu, c.ecx);  // 002F7AF6 mov [eax+0x2C], ecx
loc_002F7AF9:
    return Ret(c);  // 002F7AF9 ret
}

// Client_SetFlag400000 (002F7B00): an entity handle: its client's +0x2c bit 0x400000 cleared for a true byte argument, set for false
void Client_SetFlag400000(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F7B00 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7B04 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7B06 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7B59;  // 002F7B10 jnl 0x002F7B59
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7B12 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7B19 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7B59;  // 002F7B1E jnz 0x002F7B59
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7B20 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7B59;  // 002F7B29 jz 0x002F7B59
    c.ecx = R32(c.eax + 0x23Cu);  // 002F7B2B mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_002F7B59;  // 002F7B33 jz 0x002F7B59
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 002F7B35 mov cl, byte ptr [esp+0x08]
    c.eax = R32(c.eax + 0x23Cu);  // 002F7B39 mov eax, [eax+0x23C]
    ua = (c.ecx & 0xFF);
    c.ecx = R32(c.eax + 0x2Cu);  // 002F7B41 mov ecx, [eax+0x2C]
    if (ua != 0) {  // 002F7B44 jz 0x002F7B50
        c.ecx = c.ecx & 0xFFBFFFFFu;  // 002F7B46 and ecx, 0xFFBFFFFF
        W32(c.eax + 0x2Cu, c.ecx);  // 002F7B4C mov [eax+0x2C], ecx
        return Ret(c);  // 002F7B4F ret
    }
    c.ecx = c.ecx | 0x400000u;  // 002F7B50 or ecx, 0x400000
    W32(c.eax + 0x2Cu, c.ecx);  // 002F7B56 mov [eax+0x2C], ecx
loc_002F7B59:
    return Ret(c);  // 002F7B59 ret
}

// Client_GetFlag20 (002F7CE0): an entity handle: its client's +0x2c bit 5 (0 without a client)
void Client_GetFlag20(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7CE0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7CE4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7CE6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7D15;  // 002F7CF0 jnl 0x002F7D15
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7CF2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7CF9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7D15;  // 002F7CFE jnz 0x002F7D15
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7D00 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7D15;  // 002F7D09 jz 0x002F7D15
    c.eax = R32(c.eax + 0x23Cu);  // 002F7D0B mov eax, [eax+0x23C]
    if (c.eax != 0) goto loc_002F7D18;  // 002F7D13 jnz 0x002F7D18
loc_002F7D15:
    c.eax = 0u;  // 002F7D15 xor eax, eax
    return Ret(c);  // 002F7D17 ret
loc_002F7D18:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x2Cu)))));  // 002F7D18 movsx eax, byte ptr [eax+0x2C]
    c.eax = c.eax & 0x20u;  // 002F7D1C and eax, 0x20
    c.eax = c.eax >> 5u;  // 002F7D1F shr eax, 0x05
    return Ret(c);  // 002F7D22 ret
}

// Client_GetButton20 (002F7D30): an entity handle: its client's +0x594 bit 5
void Client_GetButton20(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7D30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7D34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7D36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7D65;  // 002F7D40 jnl 0x002F7D65
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7D42 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7D49 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7D65;  // 002F7D4E jnz 0x002F7D65
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7D50 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7D65;  // 002F7D59 jz 0x002F7D65
    c.eax = R32(c.eax + 0x23Cu);  // 002F7D5B mov eax, [eax+0x23C]
    if (c.eax != 0) goto loc_002F7D68;  // 002F7D63 jnz 0x002F7D68
loc_002F7D65:
    c.eax = 0u;  // 002F7D65 xor eax, eax
    return Ret(c);  // 002F7D67 ret
loc_002F7D68:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x594u)))));  // 002F7D68 movsx eax, byte ptr [eax+0x594]
    c.eax = c.eax & 0x20u;  // 002F7D6F and eax, 0x20
    c.eax = c.eax >> 5u;  // 002F7D72 shr eax, 0x05
    return Ret(c);  // 002F7D75 ret
}

// Client_GetButton1 (002F7D80): an entity handle: its client's +0x594 bit 0
void Client_GetButton1(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7D80 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7D84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7D86 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7DB5;  // 002F7D90 jnl 0x002F7DB5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7D92 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7D99 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7DB5;  // 002F7D9E jnz 0x002F7DB5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7DA0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7DB5;  // 002F7DA9 jz 0x002F7DB5
    c.eax = R32(c.eax + 0x23Cu);  // 002F7DAB mov eax, [eax+0x23C]
    if (c.eax != 0) goto loc_002F7DB8;  // 002F7DB3 jnz 0x002F7DB8
loc_002F7DB5:
    c.eax = 0u;  // 002F7DB5 xor eax, eax
    return Ret(c);  // 002F7DB7 ret
loc_002F7DB8:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x594u)))));  // 002F7DB8 movsx eax, byte ptr [eax+0x594]
    c.eax = c.eax & 0x1u;  // 002F7DBF and eax, 0x01
    return Ret(c);  // 002F7DC2 ret
}

// Client_GetButton40 (002F7DD0): an entity handle: its client's +0x594 bit 6
void Client_GetButton40(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7DD0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7DD4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7DD6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7E05;  // 002F7DE0 jnl 0x002F7E05
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7DE2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7DE9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7E05;  // 002F7DEE jnz 0x002F7E05
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7DF0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7E05;  // 002F7DF9 jz 0x002F7E05
    c.eax = R32(c.eax + 0x23Cu);  // 002F7DFB mov eax, [eax+0x23C]
    if (c.eax != 0) goto loc_002F7E08;  // 002F7E03 jnz 0x002F7E08
loc_002F7E05:
    c.eax = 0u;  // 002F7E05 xor eax, eax
    return Ret(c);  // 002F7E07 ret
loc_002F7E08:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x594u)))));  // 002F7E08 movsx eax, byte ptr [eax+0x594]
    c.eax = c.eax & 0x40u;  // 002F7E0F and eax, 0x40
    c.eax = c.eax >> 6u;  // 002F7E12 shr eax, 0x06
    return Ret(c);  // 002F7E15 ret
}

// Client_GetVelocity (002F7E20): an entity handle (stack 2): its client's vector +0x9c..+0xa4 into the out vector (stack 1), else the vector at 0x922eb8 three times
void Client_GetVelocity(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 002F7E20 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 002F7E24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7E26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7E55;  // 002F7E30 jnl 0x002F7E55
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7E32 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7E39 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7E55;  // 002F7E3E jnz 0x002F7E55
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7E40 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7E55;  // 002F7E49 jz 0x002F7E55
    c.ecx = R32(c.eax + 0x23Cu);  // 002F7E4B mov ecx, [eax+0x23C]
    if (c.ecx != 0) goto loc_002F7E70;  // 002F7E53 jnz 0x002F7E70
loc_002F7E55:
    c.eax = R32(c.esp + 0x4u);  // 002F7E55 mov eax, [esp+0x04]
    LoadSS(c, 0, R32(0x922EB8u));  // 002F7E59 movss xmm0, dword ptr [0x00922EB8]
    W32(c.eax, c.xmm[0].u[0]);  // 002F7E61 movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002F7E65 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002F7E6A movss [eax+0x08], xmm0
    return Ret(c);  // 002F7E6F ret
loc_002F7E70:
    c.edx = R32(c.ecx + 0x9Cu);  // 002F7E70 mov edx, [ecx+0x9C]
    c.eax = R32(c.esp + 0x4u);  // 002F7E76 mov eax, [esp+0x04]
    W32(c.eax, c.edx);  // 002F7E7A mov [eax], edx
    c.edx = R32(c.ecx + 0xA0u);  // 002F7E7C mov edx, [ecx+0xA0]
    W32(c.eax + 0x4u, c.edx);  // 002F7E82 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0xA4u);  // 002F7E85 mov ecx, [ecx+0xA4]
    W32(c.eax + 0x8u, c.ecx);  // 002F7E8B mov [eax+0x08], ecx
    return Ret(c);  // 002F7E8E ret
}

// Client_SetOrigin (002F7E90): an entity handle: its client's +0x10..+0x18 set from the vector argument
void Client_SetOrigin(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F7E90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F7E94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F7E96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7EEA;  // 002F7EA0 jnl 0x002F7EEA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F7EA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F7EA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7EEA;  // 002F7EAE jnz 0x002F7EEA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F7EB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F7EEA;  // 002F7EB9 jz 0x002F7EEA
    c.ecx = R32(c.eax + 0x23Cu);  // 002F7EBB mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_002F7EEA;  // 002F7EC3 jz 0x002F7EEA
    c.edx = c.ecx;  // 002F7EC5 mov edx, ecx
    c.ecx = R32(c.esp + 0x8u);  // 002F7EC7 mov ecx, [esp+0x08]
    Push(c, c.esi);  // 002F7ECB push esi
    c.esi = R32(c.ecx);  // 002F7ECC mov esi, [ecx]
    W32(c.edx + 0x10u, c.esi);  // 002F7ECE mov [edx+0x10], esi
    c.esi = R32(c.ecx + 0x4u);  // 002F7ED1 mov esi, [ecx+0x04]
    c.edx = R32(c.eax + 0x23Cu);  // 002F7ED4 mov edx, [eax+0x23C]
    W32(c.edx + 0x14u, c.esi);  // 002F7EDA mov [edx+0x14], esi
    c.eax = R32(c.eax + 0x23Cu);  // 002F7EDD mov eax, [eax+0x23C]
    c.ecx = R32(c.ecx + 0x8u);  // 002F7EE3 mov ecx, [ecx+0x08]
    W32(c.eax + 0x18u, c.ecx);  // 002F7EE6 mov [eax+0x18], ecx
    c.esi = Pop(c);  // 002F7EE9 pop esi
loc_002F7EEA:
    return Ret(c);  // 002F7EEA ret
}

// Client_GetAmmoFraction (002F8000): an entity handle and a weapon name: the client's ammo of that weapon over its clip size (x87), 1 (0x83eb20) when it lacks the weapon or the clip is under 1, 0 (0x83eafc) without a client or for no ammo
void Client_GetAmmoFraction(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002F8000 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 002F8001 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 002F8005 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8007 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002F8011 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F80B2;  // 002F8012 jnl 0x002F80B2
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8018 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F801F shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F80B2;  // 002F8024 jnz 0x002F80B2
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F802A mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F80B2;  // 002F8033 jz 0x002F80B2
    c.edi = R32(c.eax + 0x23Cu);  // 002F8035 mov edi, [eax+0x23C]
    if (c.edi == 0) goto loc_002F80B2;  // 002F803D jz 0x002F80B2
    c.eax = R32(c.esp + 0x10u);  // 002F803F mov eax, [esp+0x10]
    c.eax = R32(c.eax);  // 002F8043 mov eax, [eax]
    ua = c.eax;
    Push(c, c.esi);  // 002F8047 push esi
    if (ua == 0) goto loc_002F8064;  // 002F8048 jz 0x002F8064
    c.edx = c.eax + 0x6u;  // 002F804A lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002F8064;  // 002F804F jz 0x002F8064
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002F8064;  // 002F8054 jz 0x002F8064
    CallAt(c, 0x00292FE0, 0x002F805B);  // 002F8056 call 0x00292FE0
    c.esi = c.eax;  // 002F805B mov esi, eax
    CallAt(c, 0x002ACB00, 0x002F8062);  // 002F805D call 0x002ACB00
    goto loc_002F8066;  // 002F8062 jmp 0x002F8066
loc_002F8064:
    SetLow8(c.eax, 0u);  // 002F8064 xor al, al
loc_002F8066:
    c.eax = (c.eax & 0xFF);  // 002F8066 movzx eax, al
    c.ecx = c.eax;  // 002F8069 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002F806B and ecx, 0x1F
    c.edx = 0x1u;  // 002F806E mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002F8073 shl edx, cl
    c.ecx = c.eax;  // 002F8075 mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002F8077 sar ecx, 0x05
    ua = R32(c.edi + c.ecx * 4 + 0x3F0u); ub = c.edx;
    c.esi = Pop(c);  // 002F8081 pop esi
    if ((ua & ub) == 0) goto loc_002F80C5;  // 002F8082 jz 0x002F80C5
    c.edx = R32(0x95F4D8u);  // 002F8084 mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.eax * 4);  // 002F808A mov eax, [edx+eax*4]
    c.ecx = R32(c.eax + 0x590u);  // 002F808D mov ecx, [eax+0x590]
    ua = c.ecx; ub = 0x1u;
    W32(c.esp + 0x4u, c.ecx);  // 002F8096 mov [esp+0x04], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_002F80C5;  // 002F809A jl 0x002F80C5
    c.eax = R32(c.eax + 0x598u);  // 002F809C mov eax, [eax+0x598]
    c.eax = R32(c.edi + c.eax * 4 + 0x110u);  // 002F80A2 mov eax, [edi+eax*4+0x110]
    ua = c.eax; ub = 0x1u;
    W32(c.esp + 0xCu, c.eax);  // 002F80AC mov [esp+0x0C], eax
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F80BB;  // 002F80B0 jnl 0x002F80BB
loc_002F80B2:
    x87_push(c, double(F(0x83EAFCu)));  // 002F80B2 fld [0x0083EAFC]
    c.edi = Pop(c);  // 002F80B8 pop edi
    c.ecx = Pop(c);  // 002F80B9 pop ecx
    return Ret(c);  // 002F80BA ret
loc_002F80BB:
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002F80BB fild [esp+0x0C]
    c.edi = Pop(c);  // 002F80BF pop edi
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 002F80C0 fidiv [esp]
    c.ecx = Pop(c);  // 002F80C3 pop ecx
    return Ret(c);  // 002F80C4 ret
loc_002F80C5:
    x87_push(c, double(F(0x83EB20u)));  // 002F80C5 fld [0x0083EB20]
    c.edi = Pop(c);  // 002F80CB pop edi
    c.ecx = Pop(c);  // 002F80CC pop ecx
    return Ret(c);  // 002F80CD ret
}

// Client_HasWeapon (002F80D0): an entity handle and a weapon name: true when the client's weapon bits (+0x3f0) hold the weapon (Com_HashKeyNoCase, BG_FindWeaponIndexForHash)
void Client_HasWeapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F80D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F80D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F80D6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002F80E0 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F8106;  // 002F80E1 jnl 0x002F8106
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F80E3 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F80EA shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8106;  // 002F80EF jnz 0x002F8106
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F80F1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8106;  // 002F80FA jz 0x002F8106
    c.edi = R32(c.eax + 0x23Cu);  // 002F80FC mov edi, [eax+0x23C]
    if (c.edi != 0) goto loc_002F810A;  // 002F8104 jnz 0x002F810A
loc_002F8106:
    SetLow8(c.eax, 0u);  // 002F8106 xor al, al
    c.edi = Pop(c);  // 002F8108 pop edi
    return Ret(c);  // 002F8109 ret
loc_002F810A:
    c.eax = R32(c.esp + 0xCu);  // 002F810A mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 002F810E mov eax, [eax]
    if (c.eax == 0) goto loc_002F8130;  // 002F8112 jz 0x002F8130
    c.edx = c.eax + 0x6u;  // 002F8114 lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002F8130;  // 002F8119 jz 0x002F8130
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002F8130;  // 002F811E jz 0x002F8130
    Push(c, c.esi);  // 002F8120 push esi
    CallAt(c, 0x00292FE0, 0x002F8126);  // 002F8121 call 0x00292FE0
    c.esi = c.eax;  // 002F8126 mov esi, eax
    CallAt(c, 0x002ACB00, 0x002F812D);  // 002F8128 call 0x002ACB00
    c.esi = Pop(c);  // 002F812D pop esi
    goto loc_002F8132;  // 002F812E jmp 0x002F8132
loc_002F8130:
    SetLow8(c.eax, 0u);  // 002F8130 xor al, al
loc_002F8132:
    c.eax = (c.eax & 0xFF);  // 002F8132 movzx eax, al
    c.ecx = c.eax;  // 002F8135 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002F8137 and ecx, 0x1F
    c.edx = 0x1u;  // 002F813A mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002F813F shl edx, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 002F8141 sar eax, 0x05
    c.ecx = R32(c.edi + c.eax * 4 + 0x3F0u);  // 002F8144 mov ecx, [edi+eax*4+0x3F0]
    c.edi = Pop(c);  // 002F814B pop edi
    SetLow8(c.eax, ((c.ecx & c.edx) != 0) ? 1u : 0u);  // 002F814E setnz al
    return Ret(c);  // 002F8151 ret
}

// Client_GetCurrentWeaponName (002F8230): an entity handle: the name of its client's weapon (+0x80) into the script string (stack 2), or "none"
void Client_GetCurrentWeaponName(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8230 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8234 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8236 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8294;  // 002F8240 jnl 0x002F8294
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8242 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8249 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8294;  // 002F824E jnz 0x002F8294
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8250 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8294;  // 002F8259 jz 0x002F8294
    c.eax = R32(c.eax + 0x23Cu);  // 002F825B mov eax, [eax+0x23C]
    if (c.eax == 0) goto loc_002F8294;  // 002F8263 jz 0x002F8294
    c.eax = R32(c.eax + 0x80u);  // 002F8265 mov eax, [eax+0x80]
    if (int32_t(c.eax) > 0) {  // 002F826D jle 0x002F8286
        c.ecx = R32(0x95F4D8u);  // 002F826F mov ecx, [0x0095F4D8]
        c.edx = R32(c.ecx + c.eax * 4);  // 002F8275 mov edx, [ecx+eax*4]
        c.eax = R32(c.edx + 0x8u);  // 002F8278 mov eax, [edx+0x08]
        c.ecx = R32(c.esp + 0x8u);  // 002F827B mov ecx, [esp+0x08]
        Push(c, c.eax);  // 002F827F push eax
        CallAt(c, 0x0011DD20, 0x002F8285);  // 002F8280 call 0x0011DD20
        return Ret(c);  // 002F8285 ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 002F8286 mov ecx, [esp+0x08]
    Push(c, 0x832430u);  // 002F828A push 0x832430
    CallAt(c, 0x0011DD20, 0x002F8294);  // 002F828F call 0x0011DD20
loc_002F8294:
    return Ret(c);  // 002F8294 ret
}

// Client_TakeWeapon (002F8360): an entity handle and a weapon name: the client's ammo and clip of the weapon zeroed and the weapon removed (BG_RemoveWeaponFromSlot, jumped to)
void Client_TakeWeapon(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F8360 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8364 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8366 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8410;  // 002F8370 jnl 0x002F8410
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8376 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F837D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8410;  // 002F8382 jnz 0x002F8410
    Push(c, c.edi);  // 002F8388 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002F8389 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_002F840F;  // 002F8392 jz 0x002F840F
    c.eax = R32(c.edi + 0x23Cu);  // 002F8394 mov eax, [edi+0x23C]
    if (c.eax == 0) goto loc_002F840F;  // 002F839C jz 0x002F840F
    c.eax = R32(c.esp + 0xCu);  // 002F839E mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 002F83A2 mov eax, [eax]
    ua = c.eax;
    Push(c, c.esi);  // 002F83A6 push esi
    if (ua == 0) goto loc_002F83C3;  // 002F83A7 jz 0x002F83C3
    c.edx = c.eax + 0x6u;  // 002F83A9 lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002F83C3;  // 002F83AE jz 0x002F83C3
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002F83C3;  // 002F83B3 jz 0x002F83C3
    CallAt(c, 0x00292FE0, 0x002F83BA);  // 002F83B5 call 0x00292FE0
    c.esi = c.eax;  // 002F83BA mov esi, eax
    CallAt(c, 0x002ACB00, 0x002F83C1);  // 002F83BC call 0x002ACB00
    goto loc_002F83C5;  // 002F83C1 jmp 0x002F83C5
loc_002F83C3:
    SetLow8(c.eax, 0u);  // 002F83C3 xor al, al
loc_002F83C5:
    c.ecx = R32(0x95F4D8u);  // 002F83C5 mov ecx, [0x0095F4D8]
    c.esi = R32(c.edi + 0x23Cu);  // 002F83CB mov esi, [edi+0x23C]
    c.eax = (c.eax & 0xFF);  // 002F83D1 movzx eax, al
    c.edx = R32(c.ecx + c.eax * 4);  // 002F83D4 mov edx, [ecx+eax*4]
    c.edx = R32(c.edx + 0x598u);  // 002F83D7 mov edx, [edx+0x598]
    W32(c.esi + c.edx * 4 + 0x110u, 0x0u);  // 002F83DD mov dword ptr [esi+edx*4+0x110], 0x00
    c.ecx = R32(c.ecx + c.eax * 4);  // 002F83E8 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx + 0x5A0u);  // 002F83EB mov edx, [ecx+0x5A0]
    c.ecx = R32(c.edi + 0x23Cu);  // 002F83F1 mov ecx, [edi+0x23C]
    W32(c.ecx + c.edx * 4 + 0x280u, 0x0u);  // 002F83F7 mov dword ptr [ecx+edx*4+0x280], 0x00
    c.ecx = R32(c.edi + 0x23Cu);  // 002F8402 mov ecx, [edi+0x23C]
    c.esi = Pop(c);  // 002F8408 pop esi
    c.edi = Pop(c);  // 002F8409 pop edi
    return Jump(c, 0x002B5530);  // 002F840A jmp 0x002B5530
loc_002F840F:
    c.edi = Pop(c);  // 002F840F pop edi
loc_002F8410:
    return Ret(c);  // 002F8410 ret
}
}  // namespace
DECOMP_FUNC(002F4C20) { decomp::GameApi_GetPadStick(ctx); }
DECOMP_FUNC(002F4DD0) { decomp::GameApi_GetWeaponName(ctx); }
DECOMP_FUNC(002F4E20) { decomp::Obj_SetRangeAtLeast4(ctx); }
DECOMP_FUNC(002F5440) { decomp::GameApi_Free(ctx); }
DECOMP_FUNC(002F5960) { decomp::GameApi_SetPersistentVector(ctx); }
DECOMP_FUNC(002F59A0) { decomp::GameApi_SetPersistentInt(ctx); }
DECOMP_FUNC(002F5C50) { decomp::GameApi_HandleIsSet(ctx); }
DECOMP_FUNC(002F62D0) { decomp::GameApi_Alloc(ctx); }
DECOMP_FUNC(002F64C0) { decomp::EventA_Construct(ctx); }
DECOMP_FUNC(002F64F0) { decomp::EventB_Construct(ctx); }
DECOMP_FUNC(002F6520) { decomp::HandleTable_Lookup(ctx); }
DECOMP_FUNC(002F6570) { decomp::ScrLists_Init(ctx); }
DECOMP_FUNC(002F6D70) { decomp::GameApi_GetOwnerEntity(ctx); }
DECOMP_FUNC(002F7980) { decomp::Client_SetNoInput(ctx); }
DECOMP_FUNC(002F79D0) { decomp::Client_IsLinkedTo(ctx); }
DECOMP_FUNC(002F7AA0) { decomp::Client_SetFlag800000(ctx); }
DECOMP_FUNC(002F7B00) { decomp::Client_SetFlag400000(ctx); }
DECOMP_FUNC(002F7CE0) { decomp::Client_GetFlag20(ctx); }
DECOMP_FUNC(002F7D30) { decomp::Client_GetButton20(ctx); }
DECOMP_FUNC(002F7D80) { decomp::Client_GetButton1(ctx); }
DECOMP_FUNC(002F7DD0) { decomp::Client_GetButton40(ctx); }
DECOMP_FUNC(002F7E20) { decomp::Client_GetVelocity(ctx); }
DECOMP_FUNC(002F7E90) { decomp::Client_SetOrigin(ctx); }
DECOMP_FUNC(002F8000) { decomp::Client_GetAmmoFraction(ctx); }
DECOMP_FUNC(002F80D0) { decomp::Client_HasWeapon(ctx); }
DECOMP_FUNC(002F8230) { decomp::Client_GetCurrentWeaponName(ctx); }
DECOMP_FUNC(002F8360) { decomp::Client_TakeWeapon(ctx); }

// ---- from scr_handles.cpp ----
// Script builtins and helpers that work on an entity by its handle (the low 12 bits index the handle table 0x97a968,
// {entity, serial} for 0x540 entities, the bits above must match the serial): an actor part check, a byte of the
// entity's render entity, the angles and origin of a tag, the actor's script flags and anim slot, and a few script
// side helpers around them (a string argument passed on as an empty script string, the music call, the anim tree
// update of every BRO function, two entity searches by field, the BRO import slots).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {
constexpr uint32_t kImports = 0x0095F49C;  // the BRO game import table (pointer)

uint32_t R32_scr_handles(uint32_t a) { return kernel::R32(a); }
void W32_scr_handles(uint32_t a, uint32_t v) { kernel::W32(a, v); }
}  // namespace

// BroScr_SetImports2: fifteen script builtin slots of the BRO import table (+0x15c ... +0x194) filled, the table
// pointer re-read for each in eax, ecx, edx turn
void BroScr_SetImports2(X86Context& c) {
    static const uint32_t kFns[15] = {0x002FEF50, 0x002FEEA0, 0x002FEC10, 0x002FEB50, 0x002FE6F0,
                                      0x002FEE50, 0x002FEAF0, 0x002FC8A0, 0x002FE5E0, 0x002FFB70,
                                      0x00300BA0, 0x002FFB50, 0x002FC7F0, 0x002FE250, 0x002FC710};
    uint32_t X86Context::*const regs[3] = {&X86Context::eax, &X86Context::ecx, &X86Context::edx};
    for (uint32_t i = 0; i < 15; i++) {
        uint32_t& r = c.*regs[i % 3];
        r = R32_scr_handles(kImports);
        W32_scr_handles(r + 0x15C + i * 4, kFns[i]);
    }
}
}  // namespace
DECOMP_FUNC(00301DF0) {
    decomp::BroScr_SetImports2(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from scr_mid.cpp ----
// Middle-sized script functions: the script system's destructors and registrations, entity field updates for
// tracking, sounds, vehicles and turrets, key array maps, and the CRT's strcat and strstr.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// ScrLevelData_Dtor: a script level data object (vtable 0x7f8af8) destroyed: its maps, arrays and script strings released in turn, under its SEH frame
void ScrLevelData_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011AB50 push 0xFFFFFFFF
    Push(c, 0x33EEC7u);  // 0011AB52 push 0x33EEC7
    c.eax = R32(c.fs_base);  // 0011AB57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011AB5D push eax
    W32(c.fs_base, c.esp);  // 0011AB5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011AB65 push ecx
    Push(c, c.esi);  // 0011AB66 push esi
    c.esi = c.ecx;  // 0011AB67 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011AB69 mov [esp+0x04], esi
    W32(c.esi, 0x7F8AF8u);  // 0011AB6D mov dword ptr [esi], 0x7F8AF8
    c.ecx = c.esi + 0x1D8u;  // 0011AB73 lea ecx, [esi+0x1D8]
    W32(c.esp + 0x10u, 0x11u);  // 0011AB79 mov dword ptr [esp+0x10], 0x11
    CallAt(c, 0x00461B50, 0x0011AB86);  // 0011AB81 call 0x00461B50
    c.ecx = c.esi + 0x1C8u;  // 0011AB86 lea ecx, [esi+0x1C8]
    W8(c.esp + 0x10u, uint8_t(0x10u));  // 0011AB8C mov byte ptr [esp+0x10], 0x10
    CallAt(c, 0x0011D640, 0x0011AB96);  // 0011AB91 call 0x0011D640
    c.ecx = c.esi + 0x1C4u;  // 0011AB96 lea ecx, [esi+0x1C4]
    W8(c.esp + 0x10u, uint8_t(0xFu));  // 0011AB9C mov byte ptr [esp+0x10], 0x0F
    CallAt(c, 0x0011D640, 0x0011ABA6);  // 0011ABA1 call 0x0011D640
    c.ecx = c.esi + 0x19Cu;  // 0011ABA6 lea ecx, [esi+0x19C]
    W8(c.esp + 0x10u, uint8_t(0xEu));  // 0011ABAC mov byte ptr [esp+0x10], 0x0E
    CallAt(c, 0x00461B50, 0x0011ABB6);  // 0011ABB1 call 0x00461B50
    c.ecx = c.esi + 0x160u;  // 0011ABB6 lea ecx, [esi+0x160]
    W8(c.esp + 0x10u, uint8_t(0xDu));  // 0011ABBC mov byte ptr [esp+0x10], 0x0D
    CallAt(c, 0x00465720, 0x0011ABC6);  // 0011ABC1 call 0x00465720
    c.ecx = c.esi + 0x124u;  // 0011ABC6 lea ecx, [esi+0x124]
    W8(c.esp + 0x10u, uint8_t(0xCu));  // 0011ABCC mov byte ptr [esp+0x10], 0x0C
    CallAt(c, 0x00461AE0, 0x0011ABD6);  // 0011ABD1 call 0x00461AE0
    c.ecx = c.esi + 0xFCu;  // 0011ABD6 lea ecx, [esi+0xFC]
    W8(c.esp + 0x10u, uint8_t(0xBu));  // 0011ABDC mov byte ptr [esp+0x10], 0x0B
    CallAt(c, 0x0045EC50, 0x0011ABE6);  // 0011ABE1 call 0x0045EC50
    c.eax = R32(c.esi + 0xE4u);  // 0011ABE6 mov eax, [esi+0xE4]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0xAu));  // 0011ABEE mov byte ptr [esp+0x10], 0x0A
    if (ua != 0) {  // 0011ABF3 jz 0x0011ABFE
        Push(c, c.eax);  // 0011ABF5 push eax
        CallAt(c, 0x002F5E10, 0x0011ABFB);  // 0011ABF6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011ABFB add esp, 0x04
    }
    c.eax = R32(c.esi + 0xD0u);  // 0011ABFE mov eax, [esi+0xD0]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x9u));  // 0011AC06 mov byte ptr [esp+0x10], 0x09
    if (ua != 0) {  // 0011AC0B jz 0x0011AC16
        Push(c, c.eax);  // 0011AC0D push eax
        CallAt(c, 0x002F5E10, 0x0011AC13);  // 0011AC0E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AC13 add esp, 0x04
    }
    c.ecx = c.esi + 0xA4u;  // 0011AC16 lea ecx, [esi+0xA4]
    W8(c.esp + 0x10u, uint8_t(0x8u));  // 0011AC1C mov byte ptr [esp+0x10], 0x08
    CallAt(c, 0x00460F10, 0x0011AC26);  // 0011AC21 call 0x00460F10
    c.eax = R32(c.esi + 0x98u);  // 0011AC26 mov eax, [esi+0x98]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x7u));  // 0011AC2E mov byte ptr [esp+0x10], 0x07
    if (ua != 0) {  // 0011AC33 jz 0x0011AC3E
        Push(c, c.eax);  // 0011AC35 push eax
        CallAt(c, 0x002F5E10, 0x0011AC3B);  // 0011AC36 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AC3B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x8Cu);  // 0011AC3E mov eax, [esi+0x8C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x6u));  // 0011AC46 mov byte ptr [esp+0x10], 0x06
    if (ua != 0) {  // 0011AC4B jz 0x0011AC56
        Push(c, c.eax);  // 0011AC4D push eax
        CallAt(c, 0x002F5E10, 0x0011AC53);  // 0011AC4E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AC53 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x78u);  // 0011AC56 mov eax, [esi+0x78]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x5u));  // 0011AC5B mov byte ptr [esp+0x10], 0x05
    if (ua != 0) {  // 0011AC60 jz 0x0011AC6B
        Push(c, c.eax);  // 0011AC62 push eax
        CallAt(c, 0x002F5E10, 0x0011AC68);  // 0011AC63 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AC68 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x6Cu);  // 0011AC6B mov eax, [esi+0x6C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x4u));  // 0011AC70 mov byte ptr [esp+0x10], 0x04
    if (ua != 0) {  // 0011AC75 jz 0x0011AC80
        Push(c, c.eax);  // 0011AC77 push eax
        CallAt(c, 0x002F5E10, 0x0011AC7D);  // 0011AC78 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AC7D add esp, 0x04
    }
    c.ecx = c.esi + 0x64u;  // 0011AC80 lea ecx, [esi+0x64]
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011AC83 mov byte ptr [esp+0x10], 0x03
    CallAt(c, 0x0011D640, 0x0011AC8D);  // 0011AC88 call 0x0011D640
    c.eax = R32(c.esi + 0x50u);  // 0011AC8D mov eax, [esi+0x50]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011AC92 mov byte ptr [esp+0x10], 0x02
    if (ua != 0) {  // 0011AC97 jz 0x0011ACA2
        Push(c, c.eax);  // 0011AC99 push eax
        CallAt(c, 0x002F5E10, 0x0011AC9F);  // 0011AC9A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AC9F add esp, 0x04
    }
    Push(c, c.edi);  // 0011ACA2 push edi
    c.ecx = c.esi + 0x28u;  // 0011ACA3 lea ecx, [esi+0x28]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0011ACA6 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0045EBE0, 0x0011ACB0);  // 0011ACAB call 0x0045EBE0
    c.edi = R32(c.esi + 0x18u);  // 0011ACB0 mov edi, [esi+0x18]
    ua = c.edi;
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0011ACB5 mov byte ptr [esp+0x14], 0x00
    if (ua == 0) goto loc_0011ACE2;  // 0011ACBA jz 0x0011ACE2
    c.eax = R32(c.esi + 0x20u);  // 0011ACBC mov eax, [esi+0x20]
    Push(c, c.ebx);  // 0011ACBF push ebx
    c.ebx = c.edi + c.eax * 4;  // 0011ACC0 lea ebx, [edi+eax*4]
    if (c.edi == c.ebx) goto loc_0011ACD5;  // 0011ACC5 jz 0x0011ACD5
loc_0011ACC7:
    c.ecx = c.edi;  // 0011ACC7 mov ecx, edi
    CallAt(c, 0x0011D640, 0x0011ACCE);  // 0011ACC9 call 0x0011D640
    c.edi = c.edi + 0x4u;  // 0011ACCE add edi, 0x04
    if (c.edi != c.ebx) goto loc_0011ACC7;  // 0011ACD3 jnz 0x0011ACC7
loc_0011ACD5:
    c.ecx = R32(c.esi + 0x18u);  // 0011ACD5 mov ecx, [esi+0x18]
    Push(c, c.ecx);  // 0011ACD8 push ecx
    CallAt(c, 0x002F5E10, 0x0011ACDE);  // 0011ACD9 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011ACDE add esp, 0x04
    c.ebx = Pop(c);  // 0011ACE1 pop ebx
loc_0011ACE2:
    c.esi = R32(c.esi + 0xCu);  // 0011ACE2 mov esi, [esi+0x0C]
    ua = c.esi;
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0011ACE7 mov dword ptr [esp+0x14], 0xFFFFFFFF
    c.edi = Pop(c);  // 0011ACEF pop edi
    if (ua != 0) {  // 0011ACF0 jz 0x0011ACFB
        Push(c, c.esi);  // 0011ACF2 push esi
        CallAt(c, 0x002F5E10, 0x0011ACF8);  // 0011ACF3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011ACF8 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 0011ACFB mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011ACFF pop esi
    W32(c.fs_base, c.ecx);  // 0011AD00 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011AD07 add esp, 0x10
    return Ret(c);  // 0011AD0A ret
}

// ScrSystemBase_Dtor: the script system's base (vtable 0x7f8b00) destroyed: its maps, arrays and script strings released in turn, under its SEH frame
void ScrSystemBase_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011AD40 push 0xFFFFFFFF
    Push(c, 0x33F188u);  // 0011AD42 push 0x33F188
    c.eax = R32(c.fs_base);  // 0011AD47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011AD4D push eax
    W32(c.fs_base, c.esp);  // 0011AD4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011AD55 push ecx
    Push(c, c.esi);  // 0011AD56 push esi
    c.esi = c.ecx;  // 0011AD57 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0011AD59 mov [esp+0x04], esi
    W32(c.esi, 0x7F8B00u);  // 0011AD5D mov dword ptr [esi], 0x7F8B00
    c.ecx = c.esi + 0x814u;  // 0011AD63 lea ecx, [esi+0x814]
    W32(c.esp + 0x10u, 0x30u);  // 0011AD69 mov dword ptr [esp+0x10], 0x30
    CallAt(c, 0x00461BC0, 0x0011AD76);  // 0011AD71 call 0x00461BC0
    c.ecx = c.esi + 0x810u;  // 0011AD76 lea ecx, [esi+0x810]
    W8(c.esp + 0x10u, uint8_t(0x2Fu));  // 0011AD7C mov byte ptr [esp+0x10], 0x2F
    CallAt(c, 0x0011D640, 0x0011AD86);  // 0011AD81 call 0x0011D640
    c.eax = R32(c.esi + 0x7FCu);  // 0011AD86 mov eax, [esi+0x7FC]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x2Eu));  // 0011AD8E mov byte ptr [esp+0x10], 0x2E
    if (ua != 0) {  // 0011AD93 jz 0x0011AD9E
        Push(c, c.eax);  // 0011AD95 push eax
        CallAt(c, 0x002F5E10, 0x0011AD9B);  // 0011AD96 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AD9B add esp, 0x04
    }
    c.ecx = c.esi + 0x7C8u;  // 0011AD9E lea ecx, [esi+0x7C8]
    W8(c.esp + 0x10u, uint8_t(0x2Du));  // 0011ADA4 mov byte ptr [esp+0x10], 0x2D
    CallAt(c, 0x0045EC50, 0x0011ADAE);  // 0011ADA9 call 0x0045EC50
    c.ecx = c.esi + 0x7A0u;  // 0011ADAE lea ecx, [esi+0x7A0]
    W8(c.esp + 0x10u, uint8_t(0x2Cu));  // 0011ADB4 mov byte ptr [esp+0x10], 0x2C
    CallAt(c, 0x0045EC50, 0x0011ADBE);  // 0011ADB9 call 0x0045EC50
    c.eax = R32(c.esi + 0x790u);  // 0011ADBE mov eax, [esi+0x790]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x2Bu));  // 0011ADC6 mov byte ptr [esp+0x10], 0x2B
    if (ua != 0) {  // 0011ADCB jz 0x0011ADD6
        Push(c, c.eax);  // 0011ADCD push eax
        CallAt(c, 0x002F5E10, 0x0011ADD3);  // 0011ADCE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011ADD3 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x784u);  // 0011ADD6 mov eax, [esi+0x784]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x2Au));  // 0011ADDE mov byte ptr [esp+0x10], 0x2A
    if (ua != 0) {  // 0011ADE3 jz 0x0011ADEE
        Push(c, c.eax);  // 0011ADE5 push eax
        CallAt(c, 0x002F5E10, 0x0011ADEB);  // 0011ADE6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011ADEB add esp, 0x04
    }
    c.eax = R32(c.esi + 0x770u);  // 0011ADEE mov eax, [esi+0x770]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x29u));  // 0011ADF6 mov byte ptr [esp+0x10], 0x29
    if (ua != 0) {  // 0011ADFB jz 0x0011AE06
        Push(c, c.eax);  // 0011ADFD push eax
        CallAt(c, 0x002F5E10, 0x0011AE03);  // 0011ADFE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AE03 add esp, 0x04
    }
    c.ecx = c.esi + 0x744u;  // 0011AE06 lea ecx, [esi+0x744]
    W8(c.esp + 0x10u, uint8_t(0x28u));  // 0011AE0C mov byte ptr [esp+0x10], 0x28
    CallAt(c, 0x00463200, 0x0011AE16);  // 0011AE11 call 0x00463200
    c.ecx = c.esi + 0x71Cu;  // 0011AE16 lea ecx, [esi+0x71C]
    W8(c.esp + 0x10u, uint8_t(0x27u));  // 0011AE1C mov byte ptr [esp+0x10], 0x27
    CallAt(c, 0x0045EC50, 0x0011AE26);  // 0011AE21 call 0x0045EC50
    c.ecx = c.esi + 0x6F0u;  // 0011AE26 lea ecx, [esi+0x6F0]
    W8(c.esp + 0x10u, uint8_t(0x26u));  // 0011AE2C mov byte ptr [esp+0x10], 0x26
    CallAt(c, 0x00465830, 0x0011AE36);  // 0011AE31 call 0x00465830
    c.ecx = c.esi + 0x6E8u;  // 0011AE36 lea ecx, [esi+0x6E8]
    W8(c.esp + 0x10u, uint8_t(0x25u));  // 0011AE3C mov byte ptr [esp+0x10], 0x25
    CallAt(c, 0x0011D640, 0x0011AE46);  // 0011AE41 call 0x0011D640
    c.ecx = c.esi + 0x6BCu;  // 0011AE46 lea ecx, [esi+0x6BC]
    W8(c.esp + 0x10u, uint8_t(0x24u));  // 0011AE4C mov byte ptr [esp+0x10], 0x24
    CallAt(c, 0x0045EBE0, 0x0011AE56);  // 0011AE51 call 0x0045EBE0
    c.ecx = c.esi + 0x6B8u;  // 0011AE56 lea ecx, [esi+0x6B8]
    W8(c.esp + 0x10u, uint8_t(0x23u));  // 0011AE5C mov byte ptr [esp+0x10], 0x23
    CallAt(c, 0x0011D640, 0x0011AE66);  // 0011AE61 call 0x0011D640
    c.ecx = c.esi + 0x690u;  // 0011AE66 lea ecx, [esi+0x690]
    W8(c.esp + 0x10u, uint8_t(0x22u));  // 0011AE6C mov byte ptr [esp+0x10], 0x22
    CallAt(c, 0x0045EC50, 0x0011AE76);  // 0011AE71 call 0x0045EC50
    c.eax = R32(c.esi + 0x684u);  // 0011AE76 mov eax, [esi+0x684]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x21u));  // 0011AE7E mov byte ptr [esp+0x10], 0x21
    if (ua != 0) {  // 0011AE83 jz 0x0011AE8E
        Push(c, c.eax);  // 0011AE85 push eax
        CallAt(c, 0x002F5E10, 0x0011AE8B);  // 0011AE86 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AE8B add esp, 0x04
    }
    c.ecx = c.esi + 0x65Cu;  // 0011AE8E lea ecx, [esi+0x65C]
    W8(c.esp + 0x10u, uint8_t(0x20u));  // 0011AE94 mov byte ptr [esp+0x10], 0x20
    CallAt(c, 0x0045EC50, 0x0011AE9E);  // 0011AE99 call 0x0045EC50
    c.ecx = c.esi + 0x634u;  // 0011AE9E lea ecx, [esi+0x634]
    W8(c.esp + 0x10u, uint8_t(0x1Fu));  // 0011AEA4 mov byte ptr [esp+0x10], 0x1F
    CallAt(c, 0x00464B70, 0x0011AEAE);  // 0011AEA9 call 0x00464B70
    c.ecx = c.esi + 0x604u;  // 0011AEAE lea ecx, [esi+0x604]
    W8(c.esp + 0x10u, uint8_t(0x1Eu));  // 0011AEB4 mov byte ptr [esp+0x10], 0x1E
    CallAt(c, 0x0045EBE0, 0x0011AEBE);  // 0011AEB9 call 0x0045EBE0
    c.ecx = c.esi + 0x5DCu;  // 0011AEBE lea ecx, [esi+0x5DC]
    W8(c.esp + 0x10u, uint8_t(0x1Du));  // 0011AEC4 mov byte ptr [esp+0x10], 0x1D
    CallAt(c, 0x00464B00, 0x0011AECE);  // 0011AEC9 call 0x00464B00
    c.ecx = c.esi + 0x5B0u;  // 0011AECE lea ecx, [esi+0x5B0]
    W8(c.esp + 0x10u, uint8_t(0x1Cu));  // 0011AED4 mov byte ptr [esp+0x10], 0x1C
    CallAt(c, 0x00463200, 0x0011AEDE);  // 0011AED9 call 0x00463200
    c.ecx = c.esi + 0x57Cu;  // 0011AEDE lea ecx, [esi+0x57C]
    W8(c.esp + 0x10u, uint8_t(0x1Bu));  // 0011AEE4 mov byte ptr [esp+0x10], 0x1B
    CallAt(c, 0x0045EBE0, 0x0011AEEE);  // 0011AEE9 call 0x0045EBE0
    c.ecx = c.esi + 0x554u;  // 0011AEEE lea ecx, [esi+0x554]
    W8(c.esp + 0x10u, uint8_t(0x1Au));  // 0011AEF4 mov byte ptr [esp+0x10], 0x1A
    CallAt(c, 0x0045EC50, 0x0011AEFE);  // 0011AEF9 call 0x0045EC50
    c.eax = R32(c.esi + 0x548u);  // 0011AEFE mov eax, [esi+0x548]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x19u));  // 0011AF06 mov byte ptr [esp+0x10], 0x19
    if (ua != 0) {  // 0011AF0B jz 0x0011AF16
        Push(c, c.eax);  // 0011AF0D push eax
        CallAt(c, 0x002F5E10, 0x0011AF13);  // 0011AF0E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AF13 add esp, 0x04
    }
    c.ecx = c.esi + 0x51Cu;  // 0011AF16 lea ecx, [esi+0x51C]
    W8(c.esp + 0x10u, uint8_t(0x18u));  // 0011AF1C mov byte ptr [esp+0x10], 0x18
    CallAt(c, 0x0045EC50, 0x0011AF26);  // 0011AF21 call 0x0045EC50
    c.eax = R32(c.esi + 0x50Cu);  // 0011AF26 mov eax, [esi+0x50C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x17u));  // 0011AF2E mov byte ptr [esp+0x10], 0x17
    if (ua != 0) {  // 0011AF33 jz 0x0011AF3E
        Push(c, c.eax);  // 0011AF35 push eax
        CallAt(c, 0x002F5E10, 0x0011AF3B);  // 0011AF36 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AF3B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x4F8u);  // 0011AF3E mov eax, [esi+0x4F8]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x16u));  // 0011AF46 mov byte ptr [esp+0x10], 0x16
    if (ua != 0) {  // 0011AF4B jz 0x0011AF56
        Push(c, c.eax);  // 0011AF4D push eax
        CallAt(c, 0x002F5E10, 0x0011AF53);  // 0011AF4E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AF53 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x4ECu);  // 0011AF56 mov eax, [esi+0x4EC]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x15u));  // 0011AF5E mov byte ptr [esp+0x10], 0x15
    if (ua != 0) {  // 0011AF63 jz 0x0011AF6E
        Push(c, c.eax);  // 0011AF65 push eax
        CallAt(c, 0x002F5E10, 0x0011AF6B);  // 0011AF66 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AF6B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x4E0u);  // 0011AF6E mov eax, [esi+0x4E0]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x14u));  // 0011AF76 mov byte ptr [esp+0x10], 0x14
    if (ua != 0) {  // 0011AF7B jz 0x0011AF86
        Push(c, c.eax);  // 0011AF7D push eax
        CallAt(c, 0x002F5E10, 0x0011AF83);  // 0011AF7E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011AF83 add esp, 0x04
    }
    c.ecx = c.esi + 0x4B4u;  // 0011AF86 lea ecx, [esi+0x4B4]
    W8(c.esp + 0x10u, uint8_t(0x13u));  // 0011AF8C mov byte ptr [esp+0x10], 0x13
    CallAt(c, 0x0045EC50, 0x0011AF96);  // 0011AF91 call 0x0045EC50
    c.ecx = c.esi + 0x4B0u;  // 0011AF96 lea ecx, [esi+0x4B0]
    W8(c.esp + 0x10u, uint8_t(0x12u));  // 0011AF9C mov byte ptr [esp+0x10], 0x12
    CallAt(c, 0x0011D640, 0x0011AFA6);  // 0011AFA1 call 0x0011D640
    c.ecx = c.esi + 0x488u;  // 0011AFA6 lea ecx, [esi+0x488]
    W8(c.esp + 0x10u, uint8_t(0x11u));  // 0011AFAC mov byte ptr [esp+0x10], 0x11
    CallAt(c, 0x0045EBE0, 0x0011AFB6);  // 0011AFB1 call 0x0045EBE0
    c.ecx = c.esi + 0x480u;  // 0011AFB6 lea ecx, [esi+0x480]
    W8(c.esp + 0x10u, uint8_t(0x10u));  // 0011AFBC mov byte ptr [esp+0x10], 0x10
    CallAt(c, 0x0011D640, 0x0011AFC6);  // 0011AFC1 call 0x0011D640
    c.ecx = c.esi + 0x458u;  // 0011AFC6 lea ecx, [esi+0x458]
    W8(c.esp + 0x10u, uint8_t(0xFu));  // 0011AFCC mov byte ptr [esp+0x10], 0x0F
    CallAt(c, 0x0045EBE0, 0x0011AFD6);  // 0011AFD1 call 0x0045EBE0
    c.ecx = c.esi + 0x430u;  // 0011AFD6 lea ecx, [esi+0x430]
    W8(c.esp + 0x10u, uint8_t(0xEu));  // 0011AFDC mov byte ptr [esp+0x10], 0x0E
    CallAt(c, 0x0045EC50, 0x0011AFE6);  // 0011AFE1 call 0x0045EC50
    c.ecx = c.esi + 0x408u;  // 0011AFE6 lea ecx, [esi+0x408]
    W8(c.esp + 0x10u, uint8_t(0xDu));  // 0011AFEC mov byte ptr [esp+0x10], 0x0D
    CallAt(c, 0x00462320, 0x0011AFF6);  // 0011AFF1 call 0x00462320
    c.ecx = c.esi + 0x3E0u;  // 0011AFF6 lea ecx, [esi+0x3E0]
    W8(c.esp + 0x10u, uint8_t(0xCu));  // 0011AFFC mov byte ptr [esp+0x10], 0x0C
    CallAt(c, 0x0045EC50, 0x0011B006);  // 0011B001 call 0x0045EC50
    c.ecx = c.esi + 0x3B4u;  // 0011B006 lea ecx, [esi+0x3B4]
    W8(c.esp + 0x10u, uint8_t(0xBu));  // 0011B00C mov byte ptr [esp+0x10], 0x0B
    CallAt(c, 0x0045EC50, 0x0011B016);  // 0011B011 call 0x0045EC50
    c.ecx = c.esi + 0x388u;  // 0011B016 lea ecx, [esi+0x388]
    W8(c.esp + 0x10u, uint8_t(0xAu));  // 0011B01C mov byte ptr [esp+0x10], 0x0A
    CallAt(c, 0x0045EBE0, 0x0011B026);  // 0011B021 call 0x0045EBE0
    c.ecx = c.esi + 0x35Cu;  // 0011B026 lea ecx, [esi+0x35C]
    W8(c.esp + 0x10u, uint8_t(0x9u));  // 0011B02C mov byte ptr [esp+0x10], 0x09
    CallAt(c, 0x0045EC50, 0x0011B036);  // 0011B031 call 0x0045EC50
    c.ecx = c.esi + 0x358u;  // 0011B036 lea ecx, [esi+0x358]
    W8(c.esp + 0x10u, uint8_t(0x8u));  // 0011B03C mov byte ptr [esp+0x10], 0x08
    CallAt(c, 0x0011D640, 0x0011B046);  // 0011B041 call 0x0011D640
    c.ecx = c.esi + 0x32Cu;  // 0011B046 lea ecx, [esi+0x32C]
    W8(c.esp + 0x10u, uint8_t(0x7u));  // 0011B04C mov byte ptr [esp+0x10], 0x07
    CallAt(c, 0x0045EC50, 0x0011B056);  // 0011B051 call 0x0045EC50
    c.ecx = c.esi + 0x2E8u;  // 0011B056 lea ecx, [esi+0x2E8]
    W8(c.esp + 0x10u, uint8_t(0x6u));  // 0011B05C mov byte ptr [esp+0x10], 0x06
    CallAt(c, 0x0045EC50, 0x0011B066);  // 0011B061 call 0x0045EC50
    c.eax = R32(c.esi + 0x2D4u);  // 0011B066 mov eax, [esi+0x2D4]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x5u));  // 0011B06E mov byte ptr [esp+0x10], 0x05
    if (ua != 0) {  // 0011B073 jz 0x0011B07E
        Push(c, c.eax);  // 0011B075 push eax
        CallAt(c, 0x002F5E10, 0x0011B07B);  // 0011B076 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011B07B add esp, 0x04
    }
    c.ecx = c.esi + 0x2A8u;  // 0011B07E lea ecx, [esi+0x2A8]
    W8(c.esp + 0x10u, uint8_t(0x4u));  // 0011B084 mov byte ptr [esp+0x10], 0x04
    CallAt(c, 0x004652A0, 0x0011B08E);  // 0011B089 call 0x004652A0
    c.ecx = c.esi + 0x274u;  // 0011B08E lea ecx, [esi+0x274]
    W8(c.esp + 0x10u, uint8_t(0x3u));  // 0011B094 mov byte ptr [esp+0x10], 0x03
    CallAt(c, 0x00461BC0, 0x0011B09E);  // 0011B099 call 0x00461BC0
    c.ecx = c.esi + 0x264u;  // 0011B09E lea ecx, [esi+0x264]
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0011B0A4 mov byte ptr [esp+0x10], 0x02
    CallAt(c, 0x0011D640, 0x0011B0AE);  // 0011B0A9 call 0x0011D640
    c.ecx = c.esi + 0x238u;  // 0011B0AE lea ecx, [esi+0x238]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0011B0B4 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0045EBE0, 0x0011B0BE);  // 0011B0B9 call 0x0045EBE0
    c.ecx = c.esi + 0x208u;  // 0011B0BE lea ecx, [esi+0x208]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0011B0C4 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0045EC50, 0x0011B0CE);  // 0011B0C9 call 0x0045EC50
    c.ecx = c.esi;  // 0011B0CE mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011B0D0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011AB50, 0x0011B0DD);  // 0011B0D8 call 0x0011AB50
    c.ecx = R32(c.esp + 0x8u);  // 0011B0DD mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011B0E1 pop esi
    W32(c.fs_base, c.ecx);  // 0011B0E2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011B0E9 add esp, 0x10
    return Ret(c);  // 0011B0EC ret
}

// Scr_RegisterGlobals: the script globals registered (import 0x9222e4: names and defaults from 0x837c3c..0x83c35c) and the level's set-up imports run, under its SEH frame
void Scr_RegisterGlobals(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00120B80 push 0xFFFFFFFF
    Push(c, 0x36B226u);  // 00120B82 push 0x36B226
    c.eax = R32(c.fs_base);  // 00120B87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00120B8D push eax
    W32(c.fs_base, c.esp);  // 00120B8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00120B95 sub esp, 0x08
    Push(c, c.ebx);  // 00120B98 push ebx
    Push(c, c.esi);  // 00120B99 push esi
    Push(c, 0x82E058u);  // 00120B9A push 0x82E058
    Push(c, 0x837C3Cu);  // 00120B9F push 0x837C3C
    CallAt(c, R32(0x9222E4u), 0x00120BAA);  // 00120BA4 call [0x009222E4]
    Push(c, 0x82E058u);  // 00120BAA push 0x82E058
    Push(c, 0x8235B0u);  // 00120BAF push 0x8235B0
    CallAt(c, R32(0x9222E4u), 0x00120BBA);  // 00120BB4 call [0x009222E4]
    Push(c, 0x82E058u);  // 00120BBA push 0x82E058
    Push(c, 0x8235A4u);  // 00120BBF push 0x8235A4
    CallAt(c, R32(0x9222E4u), 0x00120BCA);  // 00120BC4 call [0x009222E4]
    Push(c, 0x82E058u);  // 00120BCA push 0x82E058
    Push(c, 0x82358Cu);  // 00120BCF push 0x82358C
    CallAt(c, R32(0x9222E4u), 0x00120BDA);  // 00120BD4 call [0x009222E4]
    Push(c, 0x832C8Cu);  // 00120BDA push 0x832C8C
    Push(c, 0x823580u);  // 00120BDF push 0x823580
    CallAt(c, R32(0x9222E4u), 0x00120BEA);  // 00120BE4 call [0x009222E4]
    Push(c, 0x82357Cu);  // 00120BEA push 0x82357C
    Push(c, 0x82356Cu);  // 00120BEF push 0x82356C
    CallAt(c, R32(0x9222E4u), 0x00120BFA);  // 00120BF4 call [0x009222E4]
    Push(c, 0x82E098u);  // 00120BFA push 0x82E098
    Push(c, 0x8351CCu);  // 00120BFF push 0x8351CC
    CallAt(c, R32(0x9222E4u), 0x00120C0A);  // 00120C04 call [0x009222E4]
    Push(c, 0x8392B4u);  // 00120C0A push 0x8392B4
    Push(c, 0x8392B8u);  // 00120C0F push 0x8392B8
    CallAt(c, R32(0x9222E4u), 0x00120C1A);  // 00120C14 call [0x009222E4]
    c.esp = c.esp + 0x40u;  // 00120C1A add esp, 0x40
    Push(c, 0x83B608u);  // 00120C1D push 0x83B608
    Push(c, 0x83B60Cu);  // 00120C22 push 0x83B60C
    CallAt(c, R32(0x9222E4u), 0x00120C2D);  // 00120C27 call [0x009222E4]
    Push(c, 0x83C354u);  // 00120C2D push 0x83C354
    Push(c, 0x83C34Cu);  // 00120C32 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x00120C3D);  // 00120C37 call [0x009222E4]
    Push(c, 0x80D8E4u);  // 00120C3D push 0x80D8E4
    Push(c, 0x83C35Cu);  // 00120C42 push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x00120C4D);  // 00120C47 call [0x009222E4]
    Push(c, 0x1u);  // 00120C4D push 0x01
    CallAt(c, R32(0x9228E4u), 0x00120C55);  // 00120C4F call [0x009228E4]
    Push(c, 0x833668u);  // 00120C55 push 0x833668
    Push(c, 0x83365Cu);  // 00120C5A push 0x83365C
    CallAt(c, R32(0x9222E4u), 0x00120C65);  // 00120C5F call [0x009222E4]
    c.eax = c.esp + 0x2Cu;  // 00120C65 lea eax, [esp+0x2C]
    Push(c, 0x82C0E0u);  // 00120C69 push 0x82C0E0
    Push(c, c.eax);  // 00120C6E push eax
    CallAt(c, 0x0011A6B0, 0x00120C74);  // 00120C6F call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00120C74 push 0x82DFEB
    Push(c, c.eax);  // 00120C79 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 00120C7A mov dword ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D7C0, 0x00120C87);  // 00120C82 call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 00120C87 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x34u;  // 00120C8A add esp, 0x34
    c.ecx = c.esp + 0x8u;  // 00120C8D lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00120C91 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00120C93 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00120C9C);  // 00120C97 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00120C9E jz 0x00120CB3
        Push(c, 0x82C0E0u);  // 00120CA0 push 0x82C0E0
        Push(c, 0x82C0E0u);  // 00120CA5 push 0x82C0E0
        CallAt(c, R32(0x9222E4u), 0x00120CB0);  // 00120CAA call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00120CB0 add esp, 0x08
    }
    c.ecx = c.esp + 0x8u;  // 00120CB3 lea ecx, [esp+0x08]
    Push(c, 0x7F4CCCu);  // 00120CB7 push 0x7F4CCC
    Push(c, c.ecx);  // 00120CBC push ecx
    CallAt(c, 0x0011A6B0, 0x00120CC2);  // 00120CBD call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00120CC2 push 0x82DFEB
    Push(c, c.eax);  // 00120CC7 push eax
    W32(c.esp + 0x28u, 0x1u);  // 00120CC8 mov dword ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D7C0, 0x00120CD5);  // 00120CD0 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00120CD5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00120CD8 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00120CDC mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00120CDE mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00120CE7);  // 00120CE2 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00120CE9 jz 0x00120CFE
        Push(c, 0x82E098u);  // 00120CEB push 0x82E098
        Push(c, 0x7F4CCCu);  // 00120CF0 push 0x7F4CCC
        CallAt(c, R32(0x9222E4u), 0x00120CFB);  // 00120CF5 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00120CFB add esp, 0x08
    }
    c.edx = c.esp + 0x8u;  // 00120CFE lea edx, [esp+0x08]
    Push(c, 0x823564u);  // 00120D02 push 0x823564
    Push(c, c.edx);  // 00120D07 push edx
    CallAt(c, 0x0011A6B0, 0x00120D0D);  // 00120D08 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00120D0D push 0x82DFEB
    Push(c, c.eax);  // 00120D12 push eax
    W32(c.esp + 0x28u, 0x2u);  // 00120D13 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D7C0, 0x00120D20);  // 00120D1B call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00120D20 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00120D23 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00120D27 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00120D29 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00120D32);  // 00120D2D call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00120D34 jz 0x00120D49
        Push(c, 0x82E098u);  // 00120D36 push 0x82E098
        Push(c, 0x823564u);  // 00120D3B push 0x823564
        CallAt(c, R32(0x9222E4u), 0x00120D46);  // 00120D40 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00120D46 add esp, 0x08
    }
    c.eax = c.esp + 0x8u;  // 00120D49 lea eax, [esp+0x08]
    Push(c, 0x82355Cu);  // 00120D4D push 0x82355C
    Push(c, c.eax);  // 00120D52 push eax
    CallAt(c, 0x0011A6B0, 0x00120D58);  // 00120D53 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00120D58 push 0x82DFEB
    Push(c, c.eax);  // 00120D5D push eax
    W32(c.esp + 0x28u, 0x3u);  // 00120D5E mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D7C0, 0x00120D6B);  // 00120D66 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00120D6B add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00120D6E lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00120D72 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00120D74 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00120D7D);  // 00120D78 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00120D7F jz 0x00120D94
        Push(c, 0x82E098u);  // 00120D81 push 0x82E098
        Push(c, 0x82355Cu);  // 00120D86 push 0x82355C
        CallAt(c, R32(0x9222E4u), 0x00120D91);  // 00120D8B call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00120D91 add esp, 0x08
    }
    c.ecx = c.esp + 0x8u;  // 00120D94 lea ecx, [esp+0x08]
    Push(c, 0x823550u);  // 00120D98 push 0x823550
    Push(c, c.ecx);  // 00120D9D push ecx
    CallAt(c, 0x0011A6B0, 0x00120DA3);  // 00120D9E call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00120DA3 push 0x82DFEB
    Push(c, c.eax);  // 00120DA8 push eax
    W32(c.esp + 0x28u, 0x4u);  // 00120DA9 mov dword ptr [esp+0x28], 0x04
    CallAt(c, 0x0011D7C0, 0x00120DB6);  // 00120DB1 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00120DB6 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00120DB9 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00120DBD mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00120DBF mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00120DC8);  // 00120DC3 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00120DCA jz 0x00120DDF
        Push(c, 0x82E098u);  // 00120DCC push 0x82E098
        Push(c, 0x823550u);  // 00120DD1 push 0x823550
        CallAt(c, R32(0x9222E4u), 0x00120DDC);  // 00120DD6 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00120DDC add esp, 0x08
    }
    c.edx = c.esp + 0xCu;  // 00120DDF lea edx, [esp+0x0C]
    Push(c, 0x818B94u);  // 00120DE3 push 0x818B94
    Push(c, c.edx);  // 00120DE8 push edx
    CallAt(c, 0x0011A6B0, 0x00120DEE);  // 00120DE9 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00120DEE push 0x82DFEB
    Push(c, c.eax);  // 00120DF3 push eax
    W32(c.esp + 0x28u, 0x5u);  // 00120DF4 mov dword ptr [esp+0x28], 0x05
    CallAt(c, 0x0011D7C0, 0x00120E01);  // 00120DFC call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00120E01 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00120E04 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00120E08 mov bl, al
    W32(c.esp + 0x18u, c.esi);  // 00120E0A mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00120E13);  // 00120E0E call 0x0011D640
    c.esi = Pop(c);  // 00120E13 pop esi
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00120E16 pop ebx
    if (ua != 0) {  // 00120E17 jz 0x00120E2C
        Push(c, 0x82E098u);  // 00120E19 push 0x82E098
        Push(c, 0x818B94u);  // 00120E1E push 0x818B94
        CallAt(c, R32(0x9222E4u), 0x00120E29);  // 00120E23 call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00120E29 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x8u);  // 00120E2C mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00120E30 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00120E37 add esp, 0x14
    return Ret(c);  // 00120E3A ret
}

// Scr_Dispatch18B090: the native 0x18b090 called with the script arguments and its result passed back
void Scr_Dispatch18B090(X86Context& c) {
    Push(c, c.ebx);  // 00124AB0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00124AB1 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 00124AB5 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00124AB6 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00124ABA push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00124ABB mov esi, [esp+0x1C]
    Push(c, c.edi);  // 00124ABF push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00124AC0 mov edi, [esp+0x1C]
    Push(c, c.esi);  // 00124AC4 push esi
    Push(c, c.edi);  // 00124AC5 push edi
    Push(c, c.ebx);  // 00124AC6 push ebx
    Push(c, c.ebp);  // 00124AC7 push ebp
    CallAt(c, 0x0018B090, 0x00124ACD);  // 00124AC8 call 0x0018B090
    c.esp = c.esp + 0x10u;  // 00124ACD add esp, 0x10
    if (c.eax != 0) {  // 00124AD2 jz 0x00124ADE
        c.edi = Pop(c);  // 00124AD4 pop edi
        c.esi = Pop(c);  // 00124AD5 pop esi
        c.ebp = Pop(c);  // 00124AD6 pop ebp
        c.eax = 0x1u;  // 00124AD7 mov eax, 0x01
        c.ebx = Pop(c);  // 00124ADC pop ebx
        return Ret(c);  // 00124ADD ret
    }
    if (c.ebp <= 0x9B9346CEu) {  // 00124AE4 jnbe 0x00124B59
        if (c.ebp != 0x9B9346CEu) {  // 00124AE6 jz 0x00124B4A
            if (c.ebp <= 0x3B8FE918u) {  // 00124AEE jnbe 0x00124B33
                if (c.ebp != 0x3B8FE918u) {  // 00124AF0 jz 0x00124B24
                    if (c.ebp != 0x70BD901u) {  // 00124AF8 jz 0x00124B15
                        if (c.ebp != 0x1EBFDDC7u) goto loc_00124BA8;  // 00124B00 jnz 0x00124BA8
                        c.ecx = c.edi;  // 00124B06 mov ecx, edi
                        c.edi = Pop(c);  // 00124B08 pop edi
                        c.edx = c.esi;  // 00124B09 mov edx, esi
                        c.esi = Pop(c);  // 00124B0B pop esi
                        c.ebp = Pop(c);  // 00124B0C pop ebp
                        c.eax = c.ebx;  // 00124B0D mov eax, ebx
                        c.ebx = Pop(c);  // 00124B0F pop ebx
                        return Jump(c, 0x00124A30);  // 00124B10 jmp 0x00124A30
                    }
                    c.eax = c.edi;  // 00124B15 mov eax, edi
                    c.edi = Pop(c);  // 00124B17 pop edi
                    c.edx = c.esi;  // 00124B18 mov edx, esi
                    c.esi = Pop(c);  // 00124B1A pop esi
                    c.ebp = Pop(c);  // 00124B1B pop ebp
                    c.ecx = c.ebx;  // 00124B1C mov ecx, ebx
                    c.ebx = Pop(c);  // 00124B1E pop ebx
                    return Jump(c, 0x001249B0);  // 00124B1F jmp 0x001249B0
                }
                c.ecx = c.edi;  // 00124B24 mov ecx, edi
                c.edi = Pop(c);  // 00124B26 pop edi
                c.edx = c.esi;  // 00124B27 mov edx, esi
                c.esi = Pop(c);  // 00124B29 pop esi
                c.ebp = Pop(c);  // 00124B2A pop ebp
                c.eax = c.ebx;  // 00124B2B mov eax, ebx
                c.ebx = Pop(c);  // 00124B2D pop ebx
                return Jump(c, 0x001240A0);  // 00124B2E jmp 0x001240A0
            }
            if (c.ebp != 0x8C1B319Du) goto loc_00124BA8;  // 00124B39 jnz 0x00124BA8
            c.eax = c.edi;  // 00124B3B mov eax, edi
            c.edi = Pop(c);  // 00124B3D pop edi
            c.edx = c.esi;  // 00124B3E mov edx, esi
            c.esi = Pop(c);  // 00124B40 pop esi
            c.ebp = Pop(c);  // 00124B41 pop ebp
            c.ecx = c.ebx;  // 00124B42 mov ecx, ebx
            c.ebx = Pop(c);  // 00124B44 pop ebx
            return Jump(c, 0x00124720);  // 00124B45 jmp 0x00124720
        }
        c.eax = c.edi;  // 00124B4A mov eax, edi
        c.edi = Pop(c);  // 00124B4C pop edi
        c.edx = c.esi;  // 00124B4D mov edx, esi
        c.esi = Pop(c);  // 00124B4F pop esi
        c.ebp = Pop(c);  // 00124B50 pop ebp
        c.ecx = c.ebx;  // 00124B51 mov ecx, ebx
        c.ebx = Pop(c);  // 00124B53 pop ebx
        return Jump(c, 0x00124960);  // 00124B54 jmp 0x00124960
    }
    if (c.ebp <= 0xCAF12B38u) {  // 00124B5F jnbe 0x00124BA0
        if (c.ebp != 0xCAF12B38u) {  // 00124B61 jz 0x00124B91
            if (c.ebp != 0xBFABE10Du) {  // 00124B69 jz 0x00124B82
                if (c.ebp != 0xBFFBF36Au) goto loc_00124BA8;  // 00124B71 jnz 0x00124BA8
                c.eax = c.edi;  // 00124B73 mov eax, edi
                c.edi = Pop(c);  // 00124B75 pop edi
                c.edx = c.esi;  // 00124B76 mov edx, esi
                c.esi = Pop(c);  // 00124B78 pop esi
                c.ebp = Pop(c);  // 00124B79 pop ebp
                c.ecx = c.ebx;  // 00124B7A mov ecx, ebx
                c.ebx = Pop(c);  // 00124B7C pop ebx
                return Jump(c, 0x00123FC0);  // 00124B7D jmp 0x00123FC0
            }
            c.eax = c.edi;  // 00124B82 mov eax, edi
            c.edi = Pop(c);  // 00124B84 pop edi
            c.edx = c.esi;  // 00124B85 mov edx, esi
            c.esi = Pop(c);  // 00124B87 pop esi
            c.ebp = Pop(c);  // 00124B88 pop ebp
            c.ecx = c.ebx;  // 00124B89 mov ecx, ebx
            c.ebx = Pop(c);  // 00124B8B pop ebx
            return Jump(c, 0x00124030);  // 00124B8C jmp 0x00124030
        }
        c.eax = c.edi;  // 00124B91 mov eax, edi
        c.edi = Pop(c);  // 00124B93 pop edi
        c.edx = c.esi;  // 00124B94 mov edx, esi
        c.esi = Pop(c);  // 00124B96 pop esi
        c.ebp = Pop(c);  // 00124B97 pop ebp
        c.ecx = c.ebx;  // 00124B98 mov ecx, ebx
        c.ebx = Pop(c);  // 00124B9A pop ebx
        return Jump(c, 0x00124790);  // 00124B9B jmp 0x00124790
    }
    if (c.ebp == 0xDFA4EC83u) goto loc_00124BAF;  // 00124BA6 jz 0x00124BAF
loc_00124BA8:
    c.edi = Pop(c);  // 00124BA8 pop edi
    c.esi = Pop(c);  // 00124BA9 pop esi
    c.ebp = Pop(c);  // 00124BAA pop ebp
    c.eax = 0u;  // 00124BAB xor eax, eax
    c.ebx = Pop(c);  // 00124BAD pop ebx
    return Ret(c);  // 00124BAE ret
loc_00124BAF:
    c.eax = c.edi;  // 00124BAF mov eax, edi
    c.edi = Pop(c);  // 00124BB1 pop edi
    c.edx = c.esi;  // 00124BB2 mov edx, esi
    c.esi = Pop(c);  // 00124BB4 pop esi
    c.ebp = Pop(c);  // 00124BB5 pop ebp
    c.ecx = c.ebx;  // 00124BB6 mov ecx, ebx
    c.ebx = Pop(c);  // 00124BB8 pop ebx
    return Jump(c, 0x00124A00);  // 00124BB9 jmp 0x00124A00
}

// ScrEnt_UpdateField30B1: an entity's string field 0x30b1c2 (0x1469f0) read and, by its int fields (0x129250, 0x129210), the entity list grown and updated (import 0x922540)
void ScrEnt_UpdateField30B1(X86Context& c) {
    Push(c, c.ecx);  // 0014B780 push ecx
    Push(c, c.ebx);  // 0014B781 push ebx
    Push(c, c.ebp);  // 0014B782 push ebp
    Push(c, c.esi);  // 0014B783 push esi
    c.esi = R32(c.esp + 0x14u);  // 0014B784 mov esi, [esp+0x14]
    Push(c, c.edi);  // 0014B788 push edi
    Push(c, c.ecx);  // 0014B789 push ecx
    c.eax = c.esp;  // 0014B78A mov eax, esp
    W32(c.eax, c.esi);  // 0014B78C mov [eax], esi
    c.eax = c.esp + 0x17u;  // 0014B78E lea eax, [esp+0x17]
    Push(c, c.eax);  // 0014B792 push eax
    CallAt(c, 0x001469F0, 0x0014B798);  // 0014B793 call 0x001469F0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0014B798 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0014B79A add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0014B92D;  // 0014B79F jz 0x0014B92D
    Push(c, c.esi);  // 0014B7A5 push esi
    CallAt(c, 0x0011DB20, 0x0014B7AB);  // 0014B7A6 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014B7AB add esp, 0x04
    if (c.eax == 0) {  // 0014B7B0 jnz 0x0014B7B7
        c.eax = 0x922E94u;  // 0014B7B2 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B7B7 push 0x30B1C2
    c.ecx = c.eax;  // 0014B7BC mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B7C3);  // 0014B7BE call 0x0045CD50
    c.ecx = R32(c.eax + 0x8u);  // 0014B7C3 mov ecx, [eax+0x08]
    if (int32_t(c.ecx) <= 0) goto loc_0014B92D;  // 0014B7C8 jle 0x0014B92D
    c.ebp = 0u;  // 0014B7CE xor ebp, ebp
    c.edi = 0x1u;  // 0014B7D0 mov edi, 0x01
loc_0014B7D5:
    Push(c, c.esi);  // 0014B7D5 push esi
    CallAt(c, 0x0011DB20, 0x0014B7DB);  // 0014B7D6 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014B7DB add esp, 0x04
    if (c.eax == 0) {  // 0014B7E0 jnz 0x0014B7E7
        c.eax = 0x922E94u;  // 0014B7E2 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B7E7 push 0x30B1C2
    c.ecx = c.eax;  // 0014B7EC mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B7F3);  // 0014B7EE call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 0014B7F3 mov eax, [eax+0x08]
    c.edx = 0u;  // 0014B7F6 xor edx, edx
    c.ecx = c.edi - 0x1u;  // 0014B7F8 lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0014B7FD setl dl
    c.eax = c.edx;  // 0014B800 mov eax, edx
    if (c.eax == 0) goto loc_0014B92D;  // 0014B804 jz 0x0014B92D
    Push(c, c.esi);  // 0014B80A push esi
    CallAt(c, 0x0011DB20, 0x0014B810);  // 0014B80B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014B810 add esp, 0x04
    if (c.eax == 0) {  // 0014B815 jnz 0x0014B81C
        c.eax = 0x922E94u;  // 0014B817 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B81C push 0x30B1C2
    c.ecx = c.eax;  // 0014B821 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B828);  // 0014B823 call 0x0045CD50
    c.esi = c.eax;  // 0014B828 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0014B82A mov eax, [esi+0x08]
    c.ebx = c.edi - 0x1u;  // 0014B82D lea ebx, [edi-0x01]
    if (c.ebx >= c.eax) {  // 0014B832 jb 0x0014B840
        c.eax = c.edi + 0x3u;  // 0014B834 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0014B837 push eax
        Push(c, c.edi);  // 0014B838 push edi
        c.ecx = c.esi;  // 0014B839 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0014B840);  // 0014B83B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0014B840 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 0014B842 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0014B845 add eax, ebp
    Push(c, c.ecx);  // 0014B847 push ecx
    CallAt(c, R32(0x922214u), 0x0014B84E);  // 0014B848 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0014B84E add esp, 0x04
    if (c.eax == 0) goto loc_0014B920;  // 0014B853 jz 0x0014B920
    c.edx = R32(c.esp + 0x18u);  // 0014B859 mov edx, [esp+0x18]
    Push(c, c.edx);  // 0014B85D push edx
    CallAt(c, 0x0011DB20, 0x0014B863);  // 0014B85E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014B863 add esp, 0x04
    if (c.eax == 0) {  // 0014B868 jnz 0x0014B86F
        c.eax = 0x922E94u;  // 0014B86A mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B86F push 0x30B1C2
    c.ecx = c.eax;  // 0014B874 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B87B);  // 0014B876 call 0x0045CD50
    c.esi = c.eax;  // 0014B87B mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 0014B880 jb 0x0014B88E
        c.eax = c.edi + 0x3u;  // 0014B882 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0014B885 push eax
        Push(c, c.edi);  // 0014B886 push edi
        c.ecx = c.esi;  // 0014B887 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0014B88E);  // 0014B889 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0014B88E mov eax, [esi]
    c.edx = R32(c.eax + c.ebp * 1);  // 0014B890 mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0014B893 add eax, ebp
    Push(c, c.ecx);  // 0014B895 push ecx
    c.ecx = c.esp;  // 0014B896 mov ecx, esp
    c.eax = c.esp + 0x17u;  // 0014B898 lea eax, [esp+0x17]
    Push(c, c.eax);  // 0014B89C push eax
    W32(c.ecx, c.edx);  // 0014B89D mov [ecx], edx
    CallAt(c, 0x00129250, 0x0014B8A4);  // 0014B89F call 0x00129250
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0014B8A4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0014B8A6 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0014B920;  // 0014B8AB jz 0x0014B920
    c.ecx = R32(c.esp + 0x18u);  // 0014B8AD mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 0014B8B1 push ecx
    CallAt(c, 0x0011DB20, 0x0014B8B7);  // 0014B8B2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014B8B7 add esp, 0x04
    if (c.eax == 0) {  // 0014B8BC jnz 0x0014B8C3
        c.eax = 0x922E94u;  // 0014B8BE mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B8C3 push 0x30B1C2
    c.ecx = c.eax;  // 0014B8C8 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B8CF);  // 0014B8CA call 0x0045CD50
    c.esi = c.eax;  // 0014B8CF mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 0014B8D4 jb 0x0014B8E2
        c.edx = c.edi + 0x3u;  // 0014B8D6 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0014B8D9 push edx
        Push(c, c.edi);  // 0014B8DA push edi
        c.ecx = c.esi;  // 0014B8DB mov ecx, esi
        CallAt(c, 0x00015A90, 0x0014B8E2);  // 0014B8DD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0014B8E2 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 0014B8E4 add eax, ebp
    c.eax = R32(c.eax);  // 0014B8E6 mov eax, [eax]
    Push(c, c.ecx);  // 0014B8E8 push ecx
    c.ecx = c.esp;  // 0014B8E9 mov ecx, esp
    W32(c.ecx, c.eax);  // 0014B8EB mov [ecx], eax
    CallAt(c, 0x00129210, 0x0014B8F2);  // 0014B8ED call 0x00129210
    c.ecx = R32(c.eax);  // 0014B8F2 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0014B8F4 add esp, 0x04
    if (c.ecx != 0) goto loc_0014B920;  // 0014B8F9 jnz 0x0014B920
    Push(c, c.ebx);  // 0014B8FB push ebx
    Push(c, c.ecx);  // 0014B8FC push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0014B8FD mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0014B901 mov eax, esp
    W32(c.eax, c.ecx);  // 0014B903 mov [eax], ecx
    CallAt(c, 0x001469C0, 0x0014B90A);  // 0014B905 call 0x001469C0
    c.esp = c.esp + 0x4u;  // 0014B90A add esp, 0x04
    c.ecx = c.eax;  // 0014B90D mov ecx, eax
    CallAt(c, 0x0045CB70, 0x0014B914);  // 0014B90F call 0x0045CB70
    c.edx = R32(c.eax);  // 0014B914 mov edx, [eax]
    Push(c, c.edx);  // 0014B916 push edx
    CallAt(c, R32(0x922540u), 0x0014B91D);  // 0014B917 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0014B91D add esp, 0x04
loc_0014B920:
    c.esi = R32(c.esp + 0x18u);  // 0014B920 mov esi, [esp+0x18]
    c.edi = c.edi + 1u;  // 0014B924 inc edi
    c.ebp = c.ebp + 0x4u;  // 0014B925 add ebp, 0x04
    goto loc_0014B7D5;  // 0014B928 jmp 0x0014B7D5
loc_0014B92D:
    c.edi = Pop(c);  // 0014B92D pop edi
    c.esi = Pop(c);  // 0014B92E pop esi
    c.ebp = Pop(c);  // 0014B92F pop ebp
    c.ebx = Pop(c);  // 0014B930 pop ebx
    c.ecx = Pop(c);  // 0014B931 pop ecx
    return Ret(c);  // 0014B932 ret
}

// PtrVector_InsertN2: the same for the second vector kind (0x45eb70, 0x45d6e0, 0x45e5d0)
void PtrVector_InsertN2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0017DE40 push ebp
    c.ebp = c.esp;  // 0017DE41 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017DE43 push 0xFFFFFFFF
    Push(c, 0x36F5E0u);  // 0017DE45 push 0x36F5E0
    c.eax = R32(c.fs_base);  // 0017DE4A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017DE50 push eax
    W32(c.fs_base, c.esp);  // 0017DE51 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017DE58 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 0017DE5B mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 0017DE5E push ebx
    Push(c, c.esi);  // 0017DE5F push esi
    c.esi = c.ecx;  // 0017DE60 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 0017DE62 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 0017DE67 mov ecx, [eax]
    Push(c, c.edi);  // 0017DE69 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017DE6A mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 0017DE6D mov [ebp+0x10], ecx
    if (ua == 0) {  // 0017DE70 jnz 0x0017DE76
        c.eax = 0u;  // 0017DE72 xor eax, eax
        goto loc_0017DE7E;  // 0017DE74 jmp 0x0017DE7E
    }
    c.eax = R32(c.esi + 0xCu);  // 0017DE76 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 0017DE79 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DE7B sar eax, 0x02
loc_0017DE7E:
    c.ebx = R32(c.ebp + 0xCu);  // 0017DE7E mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_0017E073;  // 0017DE83 jz 0x0017E073
    if (c.edx == 0) {  // 0017DE8B jnz 0x0017DE91
        c.ecx = 0u;  // 0017DE8D xor ecx, ecx
        goto loc_0017DE99;  // 0017DE8F jmp 0x0017DE99
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017DE91 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017DE94 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017DE96 sar ecx, 0x02
loc_0017DE99:
    c.edi = 0x3FFFFFFFu;  // 0017DE99 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0017DE9E sub edi, ecx
    if (c.edi < c.ebx) {  // 0017DEA2 jnb 0x0017DEAB
        c.ecx = c.esi;  // 0017DEA4 mov ecx, esi
        CallAt(c, 0x0045EB70, 0x0017DEAB);  // 0017DEA6 call 0x0045EB70
    }
    if (c.edx == 0) {  // 0017DEAD jnz 0x0017DEB3
        c.ecx = 0u;  // 0017DEAF xor ecx, ecx
        goto loc_0017DEBB;  // 0017DEB1 jmp 0x0017DEBB
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017DEB3 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017DEB6 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017DEB8 sar ecx, 0x02
loc_0017DEBB:
    c.ecx = c.ecx + c.ebx;  // 0017DEBB add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0017DFC6;  // 0017DEBF jnb 0x0017DFC6
    c.ecx = c.eax;  // 0017DEC5 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 0017DEC7 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 0017DEC9 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0017DECE sub edi, ecx
    if (c.edi < c.eax) {  // 0017DED2 jnb 0x0017DED8
        c.eax = 0u;  // 0017DED4 xor eax, eax
        goto loc_0017DEDA;  // 0017DED6 jmp 0x0017DEDA
    }
    c.eax = c.eax + c.ecx;  // 0017DED8 add eax, ecx
loc_0017DEDA:
    if (c.edx == 0) {  // 0017DEDC jnz 0x0017DEE2
        c.ecx = 0u;  // 0017DEDE xor ecx, ecx
        goto loc_0017DEEA;  // 0017DEE0 jmp 0x0017DEEA
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017DEE2 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017DEE5 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017DEE7 sar ecx, 0x02
loc_0017DEEA:
    c.ecx = c.ecx + c.ebx;  // 0017DEEA add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0017DF02;  // 0017DEEE jnb 0x0017DF02
    if (c.edx == 0) {  // 0017DEF2 jnz 0x0017DEF8
        c.eax = 0u;  // 0017DEF4 xor eax, eax
        goto loc_0017DF00;  // 0017DEF6 jmp 0x0017DF00
    }
    c.eax = R32(c.esi + 0x8u);  // 0017DEF8 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 0017DEFB sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DEFD sar eax, 0x02
loc_0017DF00:
    c.eax = c.eax + c.ebx;  // 0017DF00 add eax, ebx
loc_0017DF02:
    c.eax = c.eax << 2u;  // 0017DF02 shl eax, 0x02
    Push(c, 0x4u);  // 0017DF05 push 0x04
    Push(c, c.eax);  // 0017DF07 push eax
    W32(c.ebp - 0x14u, c.eax);  // 0017DF08 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x0017DF10);  // 0017DF0B call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 0017DF10 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 0017DF13 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 0017DF16 push edx
    c.edi = c.eax;  // 0017DF17 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 0017DF19 mov eax, [esi+0x04]
    Push(c, c.esi);  // 0017DF1C push esi
    Push(c, c.edi);  // 0017DF1D push edi
    Push(c, c.ecx);  // 0017DF1E push ecx
    Push(c, c.eax);  // 0017DF1F push eax
    W32(c.ebp - 0x18u, c.edi);  // 0017DF20 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 0017DF23 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0017BBB0, 0x0017DF2F);  // 0017DF2A call 0x0017BBB0
    c.edx = R32(c.ebp + 0x8u);  // 0017DF2F mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 0017DF32 add esp, 0x1C
    Push(c, c.edx);  // 0017DF35 push edx
    Push(c, c.esi);  // 0017DF36 push esi
    c.ecx = c.ebp + 0x10u;  // 0017DF37 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017DF3A push ecx
    Push(c, c.ebx);  // 0017DF3B push ebx
    Push(c, c.eax);  // 0017DF3C push eax
    W32(c.ebp + 0xCu, c.eax);  // 0017DF3D mov [ebp+0x0C], eax
    CallAt(c, 0x0045D6E0, 0x0017DF45);  // 0017DF40 call 0x0045D6E0
    c.edx = R32(c.ebp + 0xCu);  // 0017DF45 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 0017DF48 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0017DF4B add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 0017DF4E lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 0017DF51 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017DF54 push edx
    Push(c, c.esi);  // 0017DF55 push esi
    Push(c, c.eax);  // 0017DF56 push eax
    c.eax = R32(c.ebp + 0x8u);  // 0017DF57 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 0017DF5A push ecx
    Push(c, c.eax);  // 0017DF5B push eax
    CallAt(c, 0x0017BBB0, 0x0017DF61);  // 0017DF5C call 0x0017BBB0
    c.ecx = R32(c.esi + 0x4u);  // 0017DF61 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0017DF64 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0017DF69 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 0017DF70 jnz 0x0017DF76
        c.eax = 0u;  // 0017DF72 xor eax, eax
        goto loc_0017DF7E;  // 0017DF74 jmp 0x0017DF7E
    }
    c.eax = R32(c.esi + 0x8u);  // 0017DF76 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 0017DF79 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DF7B sar eax, 0x02
loc_0017DF7E:
    c.ebx = c.ebx + c.eax;  // 0017DF7E add ebx, eax
    if (c.ecx != 0) {  // 0017DF82 jz 0x0017DF8D
        Push(c, c.ecx);  // 0017DF84 push ecx
        CallAt(c, 0x002F5E10, 0x0017DF8A);  // 0017DF85 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017DF8A add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 0017DF8D mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 0017DF90 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 0017DF92 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 0017DF95 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 0017DF98 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 0017DF9B mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 0017DF9E mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0017DFA1 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0017DFA8 pop edi
    c.esi = Pop(c);  // 0017DFA9 pop esi
    c.ebx = Pop(c);  // 0017DFAA pop ebx
    c.esp = c.ebp;  // 0017DFAB mov esp, ebp
    c.ebp = Pop(c);  // 0017DFAD pop ebp
    return Ret(c, 0xC);  // 0017DFAE ret 0x0C
loc_0017DFC6:
    c.eax = R32(c.esi + 0x8u);  // 0017DFC6 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0017DFC9 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0017DFCC mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0017DFCE sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017DFD0 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0017DFD5 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0017DFDC mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0017DFDF mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017DFE2 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0017DFE3 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0017DFE6 push esi
    if (ua < ub) {  // 0017DFE7 jnb 0x0017E046
        c.ecx = c.ecx + c.edi;  // 0017DFE9 add ecx, edi
        Push(c, c.ecx);  // 0017DFEB push ecx
        Push(c, c.eax);  // 0017DFEC push eax
        Push(c, c.edi);  // 0017DFED push edi
        CallAt(c, 0x0017BBB0, 0x0017DFF3);  // 0017DFEE call 0x0017BBB0
        c.eax = R32(c.esi + 0x8u);  // 0017DFF3 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0017DFF6 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0017DFF8 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0017DFFB sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0017DFFD lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0017E000 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0017E001 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0017E004 sub ebx, edx
        Push(c, c.ebx);  // 0017E006 push ebx
        Push(c, c.eax);  // 0017E007 push eax
        c.ecx = c.esi;  // 0017E008 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0017E00A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0017E016);  // 0017E011 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0017E016 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0017E019 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0017E01C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0017E01E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0017E021 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0017E024 mov esi, ebx
        Push(c, c.ecx);  // 0017E026 push ecx
        c.esi = c.esi - c.eax;  // 0017E027 sub esi, eax
        Push(c, c.esi);  // 0017E029 push esi
        Push(c, c.edi);  // 0017E02A push edi
        CallAt(c, 0x0017B630, 0x0017E030);  // 0017E02B call 0x0017B630
        c.esp = c.esp + 0xCu;  // 0017E030 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0017E033 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0017E036 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0017E03D pop edi
        c.esi = Pop(c);  // 0017E03E pop esi
        c.ebx = Pop(c);  // 0017E03F pop ebx
        c.esp = c.ebp;  // 0017E040 mov esp, ebp
        c.ebp = Pop(c);  // 0017E042 pop ebp
        return Ret(c, 0xC);  // 0017E043 ret 0x0C
    }
    Push(c, c.eax);  // 0017E046 push eax
    c.ebx = c.eax;  // 0017E047 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0017E049 sub ebx, ecx
    Push(c, c.eax);  // 0017E04B push eax
    Push(c, c.ebx);  // 0017E04C push ebx
    CallAt(c, 0x0017BBB0, 0x0017E052);  // 0017E04D call 0x0017BBB0
    W32(c.esi + 0x8u, c.eax);  // 0017E052 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0017E055 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017E058 push eax
    Push(c, c.ebx);  // 0017E059 push ebx
    Push(c, c.edi);  // 0017E05A push edi
    CallAt(c, 0x0017B650, 0x0017E060);  // 0017E05B call 0x0017B650
    c.edx = R32(c.ebp + 0x8u);  // 0017E060 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0017E063 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017E066 push ecx
    c.edx = c.edx + c.edi;  // 0017E067 add edx, edi
    Push(c, c.edx);  // 0017E069 push edx
    Push(c, c.edi);  // 0017E06A push edi
    CallAt(c, 0x0017B630, 0x0017E070);  // 0017E06B call 0x0017B630
    c.esp = c.esp + 0x2Cu;  // 0017E070 add esp, 0x2C
loc_0017E073:
    c.ecx = R32(c.ebp - 0xCu);  // 0017E073 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E076 pop edi
    c.esi = Pop(c);  // 0017E077 pop esi
    W32(c.fs_base, c.ecx);  // 0017E078 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E07F pop ebx
    c.esp = c.ebp;  // 0017E080 mov esp, ebp
    c.ebp = Pop(c);  // 0017E082 pop ebp
    return Ret(c, 0xC);  // 0017E083 ret 0x0C
}

// ScrEnt_UpdateTimers: an entity's timers (0x1814c0, 0x11a860) updated from the game time (import 0x9223c4) and its key 0x900ed884 (0x198130)
void ScrEnt_UpdateTimers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 001A1290 mov eax, [esp+0x08]
    ua = c.eax; ub = 0x1894Du;
    Push(c, c.ebx);  // 001A1299 push ebx
    Push(c, c.esi);  // 001A129A push esi
    Push(c, c.edi);  // 001A129B push edi
    if (ua == ub) goto loc_001A141F;  // 001A129C jz 0x001A141F
    if (c.eax == 0xC0C70454u) goto loc_001A141F;  // 001A12A7 jz 0x001A141F
    if (c.eax == 0x705B194u) goto loc_001A141F;  // 001A12B2 jz 0x001A141F
    if (c.eax == 0x3124FE8Fu) goto loc_001A141F;  // 001A12BD jz 0x001A141F
    if (c.eax == 0xA1CB941Du) goto loc_001A141F;  // 001A12C8 jz 0x001A141F
    if (c.eax == 0x38B92491u) goto loc_001A141F;  // 001A12D3 jz 0x001A141F
    if (c.eax == 0x38948440u) goto loc_001A141F;  // 001A12DE jz 0x001A141F
    if (c.eax == 0x388A1C90u) goto loc_001A141F;  // 001A12E9 jz 0x001A141F
    if (c.eax == 0x2AA2FDB3u) goto loc_001A141F;  // 001A12F4 jz 0x001A141F
    if (c.eax == 0xD8651488u) goto loc_001A141F;  // 001A12FF jz 0x001A141F
    if (c.eax == 0x812B5B15u) goto loc_001A141F;  // 001A130A jz 0x001A141F
    if (c.eax == 0xD8562C89u) goto loc_001A141F;  // 001A1315 jz 0x001A141F
    if (c.eax == 0x9C8414FCu) goto loc_001A141F;  // 001A1320 jz 0x001A141F
    if (c.eax == 0x91649867u) goto loc_001A141F;  // 001A132B jz 0x001A141F
    if (c.eax == 0x689C5825u) goto loc_001A141F;  // 001A1336 jz 0x001A141F
    if (c.eax == 0x1C6CEu) goto loc_001A14BD;  // 001A1341 jz 0x001A14BD
    if (c.eax == 0x385D90u) goto loc_001A14BD;  // 001A134C jz 0x001A14BD
    if (c.eax == 0x3A09EBu) goto loc_001A14BD;  // 001A1357 jz 0x001A14BD
    if (c.eax == 0x35A8E5u) goto loc_001A14BD;  // 001A1362 jz 0x001A14BD
    if (c.eax == 0x39894Eu) goto loc_001A14BD;  // 001A136D jz 0x001A14BD
    if (c.eax == 0x6730AE8u) goto loc_001A14BD;  // 001A1378 jz 0x001A14BD
    if (c.eax == 0x22A9DF44u) goto loc_001A14BD;  // 001A1383 jz 0x001A14BD
    if (c.eax == 0x353554u) goto loc_001A14BD;  // 001A138E jz 0x001A14BD
    if (c.eax == 0xEF68C4D4u) goto loc_001A14BD;  // 001A1399 jz 0x001A14BD
    if (c.eax == 0xFE429DC3u) goto loc_001A14BD;  // 001A13A4 jz 0x001A14BD
    c.eax = c.esp + 0x14u;  // 001A13AA lea eax, [esp+0x14]
    Push(c, c.eax);  // 001A13AE push eax
    c.ecx = c.esp + 0x14u;  // 001A13AF lea ecx, [esp+0x14]
    CallAt(c, 0x001814C0, 0x001A13B8);  // 001A13B3 call 0x001814C0
    Push(c, c.eax);  // 001A13B8 push eax
    CallAt(c, 0x0011A860, 0x001A13BE);  // 001A13B9 call 0x0011A860
    c.esp = c.esp + 0x4u;  // 001A13BE add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_001A14BD;  // 001A13C3 jz 0x001A14BD
    c.ecx = R32(0x922EFCu);  // 001A13C9 mov ecx, [0x00922EFC]
    c.esi = R32(c.ecx + 0x8u);  // 001A13CF mov esi, [ecx+0x08]
    CallAt(c, R32(0x9223C4u), 0x001A13D8);  // 001A13D2 call [0x009223C4]
    c.edx = R32(0x922EFCu);  // 001A13D8 mov edx, [0x00922EFC]
    c.ecx = R32(c.edx + 0x18Cu);  // 001A13DE mov ecx, [edx+0x18C]
    Push(c, c.esi);  // 001A13E4 push esi
    c.edi = c.ecx + c.eax * 1;  // 001A13E5 lea edi, [ecx+eax*1]
    CallAt(c, R32(0x92222Cu), 0x001A13EE);  // 001A13E8 call [0x0092222C]
    c.esi = c.eax;  // 001A13EE mov esi, eax
    c.esi = c.esi + c.edi;  // 001A13F0 add esi, edi
    c.edi = R32(c.esp + 0x14u);  // 001A13F2 mov edi, [esp+0x14]
    c.eax = c.esp;  // 001A13F6 mov eax, esp
    W32(c.eax, c.edi);  // 001A13F8 mov [eax], edi
    CallAt(c, 0x00198130, 0x001A13FF);  // 001A13FA call 0x00198130
    c.ecx = R32(c.eax);  // 001A13FF mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001A1401 add esp, 0x04
    if (int32_t(c.esi) <= int32_t(c.ecx)) goto loc_001A14BD;  // 001A1406 jle 0x001A14BD
    Push(c, c.ecx);  // 001A140C push ecx
    c.eax = c.esp;  // 001A140D mov eax, esp
    W32(c.eax, c.edi);  // 001A140F mov [eax], edi
    CallAt(c, 0x00198130, 0x001A1416);  // 001A1411 call 0x00198130
    c.esp = c.esp + 0x4u;  // 001A1416 add esp, 0x04
    W32(c.eax, c.esi);  // 001A1419 mov [eax], esi
    c.edi = Pop(c);  // 001A141B pop edi
    c.esi = Pop(c);  // 001A141C pop esi
    c.ebx = Pop(c);  // 001A141D pop ebx
    return Ret(c);  // 001A141E ret
loc_001A141F:
    c.eax = R32(0x922EFCu);  // 001A141F mov eax, [0x00922EFC]
    c.esi = R32(c.eax + 0x8u);  // 001A1424 mov esi, [eax+0x08]
    CallAt(c, R32(0x9223C4u), 0x001A142D);  // 001A1427 call [0x009223C4]
    c.ecx = R32(0x922EFCu);  // 001A142D mov ecx, [0x00922EFC]
    c.ecx = R32(c.ecx + 0x18Cu);  // 001A1433 mov ecx, [ecx+0x18C]
    Push(c, c.esi);  // 001A1439 push esi
    c.ebx = c.ecx + c.eax * 1;  // 001A143A lea ebx, [ecx+eax*1]
    CallAt(c, R32(0x92222Cu), 0x001A1443);  // 001A143D call [0x0092222C]
    c.edi = c.eax;  // 001A1443 mov edi, eax
    c.edi = c.edi + c.ebx;  // 001A1445 add edi, ebx
    c.ebx = R32(c.esp + 0x14u);  // 001A1447 mov ebx, [esp+0x14]
    Push(c, c.ebx);  // 001A144B push ebx
    CallAt(c, 0x0011DB20, 0x001A1451);  // 001A144C call 0x0011DB20
    c.esi = c.eax;  // 001A1451 mov esi, eax
    c.esp = c.esp + 0x8u;  // 001A1453 add esp, 0x08
    if (c.esi == 0) {  // 001A1458 jnz 0x001A145F
        c.esi = 0x922E94u;  // 001A145A mov esi, 0x922E94
    }
    Push(c, 0x900ED884u);  // 001A145F push 0x900ED884
    c.ecx = c.esi;  // 001A1464 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A146B);  // 001A1466 call 0x0011DB70
    if (c.eax == 0) {  // 001A146D jnz 0x001A1481
        c.eax = R32(0x922EC0u);  // 001A146F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A1474 push eax
        Push(c, 0x900ED884u);  // 001A1475 push 0x900ED884
        c.ecx = c.esi;  // 001A147A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A1481);  // 001A147C call 0x0011EA10
    }
    if (int32_t(c.edi) <= int32_t(R32(c.eax))) goto loc_001A14BD;  // 001A1483 jle 0x001A14BD
    Push(c, c.ebx);  // 001A1485 push ebx
    CallAt(c, 0x0011DB20, 0x001A148B);  // 001A1486 call 0x0011DB20
    c.esi = c.eax;  // 001A148B mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A148D add esp, 0x04
    if (c.esi == 0) {  // 001A1492 jnz 0x001A1499
        c.esi = 0x922E94u;  // 001A1494 mov esi, 0x922E94
    }
    Push(c, 0x900ED884u);  // 001A1499 push 0x900ED884
    c.ecx = c.esi;  // 001A149E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A14A5);  // 001A14A0 call 0x0011DB70
    if (c.eax == 0) {  // 001A14A7 jnz 0x001A14BB
        c.eax = R32(0x922EC0u);  // 001A14A9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001A14AE push eax
        Push(c, 0x900ED884u);  // 001A14AF push 0x900ED884
        c.ecx = c.esi;  // 001A14B4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A14BB);  // 001A14B6 call 0x0011EA10
    }
    W32(c.eax, c.edi);  // 001A14BB mov [eax], edi
loc_001A14BD:
    c.edi = Pop(c);  // 001A14BD pop edi
    c.esi = Pop(c);  // 001A14BE pop esi
    c.ebx = Pop(c);  // 001A14BF pop ebx
    return Ret(c);  // 001A14C0 ret
}

// ScrEnt_UpdateVehicleSpeed: an entity's vehicle speed updated: its move target (0x1a1600, 0x1a1680) and fields (0x1814e0, 0x119da0) read and its engine sound 0x8389c0 played (import 0x92261c), under its SEH frame
void ScrEnt_UpdateVehicleSpeed(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 001B2990 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001B2996 push 0xFFFFFFFF
    Push(c, 0x370CF4u);  // 001B2998 push 0x370CF4
    Push(c, c.eax);  // 001B299D push eax
    W32(c.fs_base, c.esp);  // 001B299E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 001B29A5 sub esp, 0x50
    Push(c, c.esi);  // 001B29A8 push esi
    c.esi = R32(c.esp + 0x68u);  // 001B29A9 mov esi, [esp+0x68]
    Push(c, c.edi);  // 001B29AD push edi
    c.eax = c.esp + 0xCu;  // 001B29AE lea eax, [esp+0x0C]
    Push(c, c.esi);  // 001B29B2 push esi
    Push(c, c.eax);  // 001B29B3 push eax
    CallAt(c, R32(0x922E00u), 0x001B29BA);  // 001B29B4 call [0x00922E00]
    c.eax = R32(c.eax);  // 001B29BA mov eax, [eax]
    Push(c, c.eax);  // 001B29BC push eax
    CallAt(c, R32(0x922214u), 0x001B29C3);  // 001B29BD call [0x00922214]
    c.edi = R32(c.esp + 0x88u);  // 001B29C3 mov edi, [esp+0x88]
    c.esp = c.esp + 0xCu;  // 001B29CA add esp, 0x0C
    if (c.eax == 0) {  // 001B29CF jnz 0x001B29E3
        Push(c, c.edi);  // 001B29D1 push edi
        CallAt(c, R32(0x922214u), 0x001B29D8);  // 001B29D2 call [0x00922214]
        c.esp = c.esp + 0x4u;  // 001B29D8 add esp, 0x04
        if (c.eax == 0) goto loc_001B2C15;  // 001B29DD jz 0x001B2C15
    }
    Push(c, c.ecx);  // 001B29E3 push ecx
    c.eax = c.esp;  // 001B29E4 mov eax, esp
    c.ecx = c.esp + 0xFu;  // 001B29E6 lea ecx, [esp+0x0F]
    W32(c.esp + 0x10u, c.esp);  // 001B29EA mov [esp+0x10], esp
    Push(c, c.ecx);  // 001B29EE push ecx
    W32(c.eax, c.esi);  // 001B29EF mov [eax], esi
    CallAt(c, 0x001A1600, 0x001B29F6);  // 001B29F1 call 0x001A1600
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001B29F6 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001B29F8 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001B2C15;  // 001B29FD jz 0x001B2C15
    LoadSS(c, 0, R32(0x922EB8u));  // 001B2A03 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 001B2A0B push edi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001B2A0C movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001B2A12 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001B2A18 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001B2A1E movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001B2A24 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001B2A2A movss [esp+0x28], xmm0
    CallAt(c, R32(0x922214u), 0x001B2A36);  // 001B2A30 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001B2A36 add esp, 0x04
    if (c.eax != 0) {  // 001B2A3B jz 0x001B2A8F
        Push(c, c.edi);  // 001B2A3D push edi
        CallAt(c, R32(0x922220u), 0x001B2A44);  // 001B2A3E call [0x00922220]
        c.esp = c.esp + 0x4u;  // 001B2A44 add esp, 0x04
        if (c.eax != 0) {  // 001B2A49 jz 0x001B2A5C
            c.edx = c.esp + 0x7Cu;  // 001B2A4B lea edx, [esp+0x7C]
            Push(c, c.edx);  // 001B2A4F push edx
            c.eax = c.esp + 0x44u;  // 001B2A50 lea eax, [esp+0x44]
            Push(c, c.eax);  // 001B2A54 push eax
            CallAt(c, 0x001814E0, 0x001B2A5A);  // 001B2A55 call 0x001814E0
            goto loc_001B2AA2;  // 001B2A5A jmp 0x001B2AA2
        }
        c.ecx = c.esp + 0x40u;  // 001B2A5C lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 001B2A60 push ecx
        c.ecx = c.esp + 0x80u;  // 001B2A61 lea ecx, [esp+0x80]
        CallAt(c, 0x00119DA0, 0x001B2A6D);  // 001B2A68 call 0x00119DA0
        c.ecx = R32(c.eax);  // 001B2A6D mov ecx, [eax]
        W32(c.esp + 0x10u, c.ecx);  // 001B2A6F mov [esp+0x10], ecx
        c.edx = R32(c.eax + 0x4u);  // 001B2A73 mov edx, [eax+0x04]
        W32(c.esp + 0x14u, c.edx);  // 001B2A76 mov [esp+0x14], edx
        c.eax = R32(c.eax + 0x8u);  // 001B2A7A mov eax, [eax+0x08]
        W32(c.esp + 0x18u, c.eax);  // 001B2A7D mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, c.ecx);  // 001B2A81 mov [esp+0x1C], ecx
        W32(c.esp + 0x20u, c.edx);  // 001B2A85 mov [esp+0x20], edx
        W32(c.esp + 0x24u, c.eax);  // 001B2A89 mov [esp+0x24], eax
        goto loc_001B2AE5;  // 001B2A8D jmp 0x001B2AE5
    }
    Push(c, c.ecx);  // 001B2A8F push ecx
    c.eax = c.esp;  // 001B2A90 mov eax, esp
    c.edx = c.esp + 0x44u;  // 001B2A92 lea edx, [esp+0x44]
    W32(c.esp + 0x10u, c.esp);  // 001B2A96 mov [esp+0x10], esp
    Push(c, c.edx);  // 001B2A9A push edx
    W32(c.eax, c.esi);  // 001B2A9B mov [eax], esi
    CallAt(c, 0x001A1680, 0x001B2AA2);  // 001B2A9D call 0x001A1680
loc_001B2AA2:
    c.ecx = R32(c.eax);  // 001B2AA2 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 001B2AA4 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 001B2AA8 mov edx, [eax+0x04]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 001B2AAB movss xmm0, dword ptr [esp+0x18]
    W32(c.esp + 0x1Cu, c.edx);  // 001B2AB1 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 001B2AB5 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001B2AB8 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 001B2ABE movss xmm0, dword ptr [esp+0x1C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001B2AC4 movss [esp+0x28], xmm0
    W32(c.esp + 0x20u, c.eax);  // 001B2ACA mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001B2ACE movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB5Cu);  // 001B2AD4 subss xmm0, [0x0083EB5C]
    c.esp = c.esp + 0x8u;  // 001B2ADC add esp, 0x08
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001B2ADF movss [esp+0x24], xmm0
loc_001B2AE5:
    LoadSS(c, 0, R32(0x922EB8u));  // 001B2AE5 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x8389C0u);  // 001B2AED push 0x8389C0
    c.ecx = c.esp + 0x10u;  // 001B2AF2 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001B2AF6 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001B2AFC movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001B2B02 movss [esp+0x40], xmm0
    CallAt(c, 0x0011EB50, 0x001B2B0D);  // 001B2B08 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 001B2B0D movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0xCu;  // 001B2B15 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 001B2B19 push ecx
    c.edx = c.esp + 0x2Cu;  // 001B2B1A lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001B2B1E push edx
    Push(c, c.esi);  // 001B2B1F push esi
    W32(c.esp + 0x6Cu, 0x0u);  // 001B2B20 mov dword ptr [esp+0x6C], 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 001B2B28 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001B2B2E movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001B2B34 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x92261Cu), 0x001B2B40);  // 001B2B3A call [0x0092261C]
    c.ecx = R32(c.esp + 0x38u);  // 001B2B40 mov ecx, [esp+0x38]
    c.eax = R32(c.esp + 0x34u);  // 001B2B44 mov eax, [esp+0x34]
    c.edx = R32(c.esp + 0x3Cu);  // 001B2B48 mov edx, [esp+0x3C]
    W32(c.esp + 0x50u, c.ecx);  // 001B2B4C mov [esp+0x50], ecx
    c.esp = c.esp + 0xCu;  // 001B2B50 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 001B2B53 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.eax);  // 001B2B57 mov [esp+0x40], eax
    W32(c.esp + 0x48u, c.edx);  // 001B2B5B mov [esp+0x48], edx
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 001B2B5F mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001B2B6C);  // 001B2B67 call 0x0011D640
    c.eax = R32(c.esp + 0x80u);  // 001B2B6C mov eax, [esp+0x80]
    if (c.eax != R32(0x922EC0u)) {  // 001B2B79 jz 0x001B2B83
        if (c.eax == 0) goto loc_001B2C2D;  // 001B2B7D jz 0x001B2C2D
    }
    c.eax = c.esp + 0x6Cu;  // 001B2B83 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 001B2B87 push eax
    c.ecx = c.esp + 0x50u;  // 001B2B88 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 001B2B8C push ecx
    CallAt(c, 0x001814E0, 0x001B2B92);  // 001B2B8D call 0x001814E0
    c.edx = R32(c.eax);  // 001B2B92 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 001B2B94 mov ecx, [eax+0x04]
    LoadSS(c, 3, R32(c.esp + 0x78u));  // 001B2B97 movss xmm3, dword ptr [esp+0x78]
    W32(c.esp + 0x30u, c.edx);  // 001B2B9D mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 001B2BA1 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 001B2BA4 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 001B2BAA subss xmm0, [esp+0x48]
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];  // 001B2BB0 addss xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 001B2BB4 movss xmm0, dword ptr [esp+0x7C]
    W32(c.esp + 0x34u, c.ecx);  // 001B2BBA mov [esp+0x34], ecx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 001B2BBE movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x4Cu);  // 001B2BC4 subss xmm1, [esp+0x4C]
    c.eax = c.esp + 0x3Cu;  // 001B2BCA lea eax, [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 001B2BCE addss xmm0, xmm1
    Push(c, c.eax);  // 001B2BD2 push eax
    c.ecx = c.esp + 0x1Cu;  // 001B2BD3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.edx);  // 001B2BD7 mov [esp+0x3C], edx
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 001B2BDB movss xmm2, dword ptr [esp+0x3C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x54u);  // 001B2BE1 subss xmm2, [esp+0x54]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001B2BE7 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 001B2BED movss xmm0, dword ptr [esp+0x84]
    Push(c, c.ecx);  // 001B2BF6 push ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 001B2BF7 addss xmm0, xmm2
    Push(c, c.esi);  // 001B2BFB push esi
    W32(c.esp + 0x48u, c.xmm[3].u[0]);  // 001B2BFC movss [esp+0x48], xmm3
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001B2C02 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9226D0u), 0x001B2C0E);  // 001B2C08 call [0x009226D0]
    c.esp = c.esp + 0x14u;  // 001B2C0E add esp, 0x14
    if (c.eax != 0) goto loc_001B2C2D;  // 001B2C13 jnz 0x001B2C2D
loc_001B2C15:
    c.eax = R32(c.esp + 0x68u);  // 001B2C15 mov eax, [esp+0x68]
    W8(c.eax, uint8_t(0x0u));  // 001B2C19 mov byte ptr [eax], 0x00
    c.ecx = R32(c.esp + 0x58u);  // 001B2C1C mov ecx, [esp+0x58]
    W32(c.fs_base, c.ecx);  // 001B2C20 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 001B2C27 pop edi
    c.esi = Pop(c);  // 001B2C28 pop esi
    c.esp = c.esp + 0x5Cu;  // 001B2C29 add esp, 0x5C
    return Ret(c);  // 001B2C2C ret
loc_001B2C2D:
    c.edx = c.esp + 0x70u;  // 001B2C2D lea edx, [esp+0x70]
    Push(c, c.edx);  // 001B2C31 push edx
    c.eax = c.esp + 0x14u;  // 001B2C32 lea eax, [esp+0x14]
    Push(c, c.eax);  // 001B2C36 push eax
    Push(c, c.esi);  // 001B2C37 push esi
    CallAt(c, R32(0x9226D0u), 0x001B2C3E);  // 001B2C38 call [0x009226D0]
    c.esp = c.esp + 0xCu;  // 001B2C3E add esp, 0x0C
    if (c.eax == 0) {  // 001B2C43 jnz 0x001B2C5D
        c.ecx = c.esp + 0x70u;  // 001B2C45 lea ecx, [esp+0x70]
        Push(c, c.ecx);  // 001B2C49 push ecx
        c.edx = c.esp + 0x20u;  // 001B2C4A lea edx, [esp+0x20]
        Push(c, c.edx);  // 001B2C4E push edx
        Push(c, c.esi);  // 001B2C4F push esi
        CallAt(c, R32(0x9226D0u), 0x001B2C56);  // 001B2C50 call [0x009226D0]
        c.esp = c.esp + 0xCu;  // 001B2C56 add esp, 0x0C
        if (c.eax == 0) goto loc_001B2C62;  // 001B2C5B jz 0x001B2C62
    }
    c.eax = 0x1u;  // 001B2C5D mov eax, 0x01
loc_001B2C62:
    ua = c.eax;
    c.eax = R32(c.esp + 0x68u);  // 001B2C64 mov eax, [esp+0x68]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001B2C68 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001B2C6B mov byte ptr [eax], cl
    c.ecx = R32(c.esp + 0x58u);  // 001B2C6D mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 001B2C71 pop edi
    W32(c.fs_base, c.ecx);  // 001B2C72 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001B2C79 pop esi
    c.esp = c.esp + 0x5Cu;  // 001B2C7A add esp, 0x5C
    return Ret(c);  // 001B2C7D ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(0011AB50) { ScrLevelData_Dtor(ctx); }
DECOMP_FUNC(0011AD40) { ScrSystemBase_Dtor(ctx); }
DECOMP_FUNC(00120B80) { Scr_RegisterGlobals(ctx); }
DECOMP_FUNC(00124AB0) { Scr_Dispatch18B090(ctx); }
DECOMP_FUNC(0014B780) { ScrEnt_UpdateField30B1(ctx); }
DECOMP_FUNC(0017DE40) { PtrVector_InsertN2(ctx); }
DECOMP_FUNC(001A1290) { ScrEnt_UpdateTimers(ctx); }
DECOMP_FUNC(001B2990) { ScrEnt_UpdateVehicleSpeed(ctx); }

// ---- from scr_native_small.cpp ----
// Small functions of the level scripts compiled to native code (0x120000-0x1E0000): field getters and setters by
// hash, threads started on objects, argument forwarders, and the vector and list helpers they share. They reach the
// script VM through its table of imports (0x922xxx).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code. The script functions have no names of their own: each is named for what
// it does.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// ScrNative_DirectionToTarget: script code: the vector from the second argument to the third normalised (0x922284) and set as the result of the object (field 0xf9ed2681 checked first)
void ScrNative_DirectionToTarget(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 00120220 sub esp, 0x30
    Push(c, c.esi);  // 00120223 push esi
    c.esi = R32(c.esp + 0x38u);  // 00120224 mov esi, [esp+0x38]
    Push(c, 0xF9ED2681u);  // 00120228 push 0xF9ED2681
    Push(c, c.esi);  // 0012022D push esi
    CallAt(c, R32(0x922188u), 0x00120234);  // 0012022E call [0x00922188]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00120234 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 0012023A subss xmm0, [esp+0x44]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00120240 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 00120246 movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 0012024C subss xmm0, [esp+0x48]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00120252 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 00120258 movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4Cu);  // 0012025E subss xmm0, [esp+0x4C]
    c.eax = c.esp + 0xCu;  // 00120264 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00120268 push eax
    c.ecx = c.esp + 0x54u;  // 00120269 lea ecx, [esp+0x54]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0012026D movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00120273 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 0012027B push ecx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0012027C movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00120282 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00120288 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922284u), 0x00120294);  // 0012028E call [0x00922284]
    c.edx = R32(c.esp + 0x58u);  // 00120294 mov edx, [esp+0x58]
    c.eax = R32(c.esp + 0x5Cu);  // 00120298 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 0012029C mov ecx, [esp+0x60]
    W32(c.esp + 0x4Cu, c.edx);  // 001202A0 mov [esp+0x4C], edx
    c.edx = c.esp + 0x2Cu;  // 001202A4 lea edx, [esp+0x2C]
    Push(c, c.esi);  // 001202A8 push esi
    Push(c, c.edx);  // 001202A9 push edx
    W32(c.esp + 0x58u, c.eax);  // 001202AA mov [esp+0x58], eax
    W32(c.esp + 0x5Cu, c.ecx);  // 001202AE mov [esp+0x5C], ecx
    CallAt(c, R32(0x922BA0u), 0x001202B8);  // 001202B2 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 001202B8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001202BA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001202BD mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 001202C0 mov [esp+0x1C], ecx
    c.ecx = c.esp + 0x40u;  // 001202C4 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 001202C8 push esi
    Push(c, c.ecx);  // 001202C9 push ecx
    W32(c.esp + 0x28u, c.edx);  // 001202CA mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 001202CE mov [esp+0x2C], eax
    CallAt(c, R32(0x922BA0u), 0x001202D8);  // 001202D2 call [0x00922BA0]
    c.edx = R32(c.eax);  // 001202D8 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 001202DA mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 001202DD push 0x00
    W32(c.esp + 0x6Cu, c.edx);  // 001202DF mov [esp+0x6C], edx
    c.edx = R32(c.eax + 0x8u);  // 001202E3 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x78u);  // 001202E6 mov eax, [esp+0x78]
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 001202EA movss xmm0, dword ptr [esp+0x6C]
    Push(c, 0x0u);  // 001202F0 push 0x00
    W32(c.esp + 0x74u, c.ecx);  // 001202F2 mov [esp+0x74], ecx
    Push(c, c.eax);  // 001202F6 push eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001202F7 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 001202FD movss xmm0, dword ptr [esp+0x6C]
    c.ecx = c.esp + 0x3Cu;  // 00120303 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00120307 push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00120308 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0012030E movss xmm0, dword ptr [esp+0x3C]
    Push(c, c.esi);  // 00120314 push esi
    W32(c.esp + 0x84u, c.edx);  // 00120315 mov [esp+0x84], edx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0012031C movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9227A8u), 0x00120328);  // 00120322 call [0x009227A8]
    c.esp = c.esp + 0x34u;  // 00120328 add esp, 0x34
    c.esi = Pop(c);  // 0012032B pop esi
    c.esp = c.esp + 0x30u;  // 0012032C add esp, 0x30
    return Ret(c);  // 0012032F ret
}

// ScrNative_RegisterSoundAliases: script code: a table of 0x26 sound alias names built on the stack and registered
void ScrNative_RegisterSoundAliases(X86Context& c) {
    c.esp = c.esp - 0x98u;  // 00121ED0 sub esp, 0x98
    Push(c, 0x26u);  // 00121ED6 push 0x26
    W32(c.esp + 0x4u, 0x823CE8u);  // 00121ED8 mov dword ptr [esp+0x04], 0x823CE8
    W32(c.esp + 0x8u, 0x823CC4u);  // 00121EE0 mov dword ptr [esp+0x08], 0x823CC4
    W32(c.esp + 0xCu, 0x823C98u);  // 00121EE8 mov dword ptr [esp+0x0C], 0x823C98
    W32(c.esp + 0x10u, 0x823C74u);  // 00121EF0 mov dword ptr [esp+0x10], 0x823C74
    W32(c.esp + 0x14u, 0x823C50u);  // 00121EF8 mov dword ptr [esp+0x14], 0x823C50
    W32(c.esp + 0x18u, 0x823C2Cu);  // 00121F00 mov dword ptr [esp+0x18], 0x823C2C
    W32(c.esp + 0x1Cu, 0x823C00u);  // 00121F08 mov dword ptr [esp+0x1C], 0x823C00
    W32(c.esp + 0x20u, 0x823BD8u);  // 00121F10 mov dword ptr [esp+0x20], 0x823BD8
    W32(c.esp + 0x24u, 0x823BB4u);  // 00121F18 mov dword ptr [esp+0x24], 0x823BB4
    W32(c.esp + 0x28u, 0x823B8Cu);  // 00121F20 mov dword ptr [esp+0x28], 0x823B8C
    W32(c.esp + 0x2Cu, 0x823B68u);  // 00121F28 mov dword ptr [esp+0x2C], 0x823B68
    W32(c.esp + 0x30u, 0x823B44u);  // 00121F30 mov dword ptr [esp+0x30], 0x823B44
    W32(c.esp + 0x34u, 0x823B1Cu);  // 00121F38 mov dword ptr [esp+0x34], 0x823B1C
    W32(c.esp + 0x38u, 0x823AF8u);  // 00121F40 mov dword ptr [esp+0x38], 0x823AF8
    W32(c.esp + 0x3Cu, 0x823ACCu);  // 00121F48 mov dword ptr [esp+0x3C], 0x823ACC
    W32(c.esp + 0x40u, 0x823AA4u);  // 00121F50 mov dword ptr [esp+0x40], 0x823AA4
    W32(c.esp + 0x44u, 0x823A7Cu);  // 00121F58 mov dword ptr [esp+0x44], 0x823A7C
    W32(c.esp + 0x48u, 0x823A54u);  // 00121F60 mov dword ptr [esp+0x48], 0x823A54
    W32(c.esp + 0x4Cu, 0x823A30u);  // 00121F68 mov dword ptr [esp+0x4C], 0x823A30
    W32(c.esp + 0x50u, 0x823A08u);  // 00121F70 mov dword ptr [esp+0x50], 0x823A08
    W32(c.esp + 0x54u, 0x8239E0u);  // 00121F78 mov dword ptr [esp+0x54], 0x8239E0
    W32(c.esp + 0x58u, 0x8239BCu);  // 00121F80 mov dword ptr [esp+0x58], 0x8239BC
    W32(c.esp + 0x5Cu, 0x823994u);  // 00121F88 mov dword ptr [esp+0x5C], 0x823994
    W32(c.esp + 0x60u, 0x823970u);  // 00121F90 mov dword ptr [esp+0x60], 0x823970
    W32(c.esp + 0x64u, 0x823948u);  // 00121F98 mov dword ptr [esp+0x64], 0x823948
    W32(c.esp + 0x68u, 0x823920u);  // 00121FA0 mov dword ptr [esp+0x68], 0x823920
    W32(c.esp + 0x6Cu, 0x8238FCu);  // 00121FA8 mov dword ptr [esp+0x6C], 0x8238FC
    W32(c.esp + 0x70u, 0x8238D4u);  // 00121FB0 mov dword ptr [esp+0x70], 0x8238D4
    W32(c.esp + 0x74u, 0x8238B0u);  // 00121FB8 mov dword ptr [esp+0x74], 0x8238B0
    W32(c.esp + 0x78u, 0x823888u);  // 00121FC0 mov dword ptr [esp+0x78], 0x823888
    W32(c.esp + 0x7Cu, 0x823860u);  // 00121FC8 mov dword ptr [esp+0x7C], 0x823860
    W32(c.esp + 0x80u, 0x823838u);  // 00121FD0 mov dword ptr [esp+0x80], 0x823838
    W32(c.esp + 0x84u, 0x823814u);  // 00121FDB mov dword ptr [esp+0x84], 0x823814
    W32(c.esp + 0x88u, 0x8237ECu);  // 00121FE6 mov dword ptr [esp+0x88], 0x8237EC
    W32(c.esp + 0x8Cu, 0x8237C4u);  // 00121FF1 mov dword ptr [esp+0x8C], 0x8237C4
    W32(c.esp + 0x90u, 0x82379Cu);  // 00121FFC mov dword ptr [esp+0x90], 0x82379C
    W32(c.esp + 0x94u, 0x823774u);  // 00122007 mov dword ptr [esp+0x94], 0x823774
    W32(c.esp + 0x98u, 0x823748u);  // 00122012 mov dword ptr [esp+0x98], 0x823748
    CallAt(c, R32(0x92222Cu), 0x00122023);  // 0012201D call [0x0092222C]
    c.eax = R32(c.esp + c.eax * 4 + 0x4u);  // 00122023 mov eax, [esp+eax*4+0x04]
    Push(c, c.eax);  // 00122027 push eax
    Push(c, 0x823738u);  // 00122028 push 0x823738
    CallAt(c, R32(0x9222E4u), 0x00122033);  // 0012202D call [0x009222E4]
    c.esp = c.esp + 0xA4u;  // 00122033 add esp, 0xA4
    return Ret(c);  // 00122039 ret
}

// ScrNative_FieldSwitch3A: script code: one of three fields (0x8cd1ac, 0x8cd194, 0x8cd1a0) by the hash in the argument read (eax given) or written (edx); 0 for another hash
void ScrNative_FieldSwitch3A(X86Context& c) {
    // cmp ecx, 0x2C80A44C
    if (c.ecx != 0x2C80A44Cu) {  // 00123FC6 jz 0x00124011
        // cmp ecx, 0x5280AA6D
        if (c.ecx != 0x5280AA6Du) {  // 00123FCE jz 0x00123FF6
            // cmp ecx, 0xB0051262
            if (c.ecx != 0xB0051262u) {  // 00123FD6 jz 0x00123FDB
                c.eax = 0u;  // 00123FD8 xor eax, eax
                return Ret(c);  // 00123FDA ret
            }
            // test eax, eax
            if (c.eax != 0) {  // 00123FDD jz 0x00123FED
                c.ecx = R32(0x8CD1ACu);  // 00123FDF mov ecx, [0x008CD1AC]
                W32(c.eax, c.ecx);  // 00123FE5 mov [eax], ecx
                c.eax = R32(0x8CD1ACu);  // 00123FE7 mov eax, [0x008CD1AC]
                return Ret(c);  // 00123FEC ret
            }
            W32(0x8CD1ACu, c.edx);  // 00123FED mov [0x008CD1AC], edx
            c.eax = c.edx;  // 00123FF3 mov eax, edx
            return Ret(c);  // 00123FF5 ret
        }
        // test eax, eax
        if (c.eax != 0) {  // 00123FF8 jz 0x00124008
            c.edx = R32(0x8CD194u);  // 00123FFA mov edx, [0x008CD194]
            W32(c.eax, c.edx);  // 00124000 mov [eax], edx
            c.eax = R32(0x8CD194u);  // 00124002 mov eax, [0x008CD194]
            return Ret(c);  // 00124007 ret
        }
        W32(0x8CD194u, c.edx);  // 00124008 mov [0x008CD194], edx
        c.eax = c.edx;  // 0012400E mov eax, edx
        return Ret(c);  // 00124010 ret
    }
    // test eax, eax
    if (c.eax != 0) {  // 00124013 jz 0x00124023
        c.ecx = R32(0x8CD1A0u);  // 00124015 mov ecx, [0x008CD1A0]
        W32(c.eax, c.ecx);  // 0012401B mov [eax], ecx
        c.eax = R32(0x8CD1A0u);  // 0012401D mov eax, [0x008CD1A0]
        return Ret(c);  // 00124022 ret
    }
    W32(0x8CD1A0u, c.edx);  // 00124023 mov [0x008CD1A0], edx
    c.eax = c.edx;  // 00124029 mov eax, edx
    return Ret(c);  // 0012402B ret
}

// ScrNative_FieldSwitch3B: script code: one of three fields (0x8cd1c4, 0x8cd1d0, 0x8cd1b8) by the hash read or written; 0 for another hash
void ScrNative_FieldSwitch3B(X86Context& c) {
    // cmp ecx, 0x38B194
    if (c.ecx != 0x38B194u) {  // 00124036 jz 0x00124081
        // cmp ecx, 0xFEF4D22C
        if (c.ecx != 0xFEF4D22Cu) {  // 0012403E jz 0x00124066
            // cmp ecx, 0xFEF4D22F
            if (c.ecx != 0xFEF4D22Fu) {  // 00124046 jz 0x0012404B
                c.eax = 0u;  // 00124048 xor eax, eax
                return Ret(c);  // 0012404A ret
            }
            // test eax, eax
            if (c.eax != 0) {  // 0012404D jz 0x0012405D
                c.ecx = R32(0x8CD1C4u);  // 0012404F mov ecx, [0x008CD1C4]
                W32(c.eax, c.ecx);  // 00124055 mov [eax], ecx
                c.eax = R32(0x8CD1C4u);  // 00124057 mov eax, [0x008CD1C4]
                return Ret(c);  // 0012405C ret
            }
            W32(0x8CD1C4u, c.edx);  // 0012405D mov [0x008CD1C4], edx
            c.eax = c.edx;  // 00124063 mov eax, edx
            return Ret(c);  // 00124065 ret
        }
        // test eax, eax
        if (c.eax != 0) {  // 00124068 jz 0x00124078
            c.edx = R32(0x8CD1D0u);  // 0012406A mov edx, [0x008CD1D0]
            W32(c.eax, c.edx);  // 00124070 mov [eax], edx
            c.eax = R32(0x8CD1D0u);  // 00124072 mov eax, [0x008CD1D0]
            return Ret(c);  // 00124077 ret
        }
        W32(0x8CD1D0u, c.edx);  // 00124078 mov [0x008CD1D0], edx
        c.eax = c.edx;  // 0012407E mov eax, edx
        return Ret(c);  // 00124080 ret
    }
    // test eax, eax
    if (c.eax != 0) {  // 00124083 jz 0x00124093
        c.ecx = R32(0x8CD1B8u);  // 00124085 mov ecx, [0x008CD1B8]
        W32(c.eax, c.ecx);  // 0012408B mov [eax], ecx
        c.eax = R32(0x8CD1B8u);  // 0012408D mov eax, [0x008CD1B8]
        return Ret(c);  // 00124092 ret
    }
    W32(0x8CD1B8u, c.edx);  // 00124093 mov [0x008CD1B8], edx
    c.eax = c.edx;  // 00124099 mov eax, edx
    return Ret(c);  // 0012409B ret
}

// ScrNative_FieldSwitch2A: script code: one of two fields (0x8cd4b8, 0x8cd4ac) by the hash read or written; 0 for another hash
void ScrNative_FieldSwitch2A(X86Context& c) {
    // cmp ecx, 0x4D1B31EA
    if (c.ecx != 0x4D1B31EAu) {  // 00124966 jz 0x0012498E
        // cmp ecx, 0x98F58CA8
        if (c.ecx != 0x98F58CA8u) {  // 0012496E jz 0x00124973
            c.eax = 0u;  // 00124970 xor eax, eax
            return Ret(c);  // 00124972 ret
        }
        // test eax, eax
        if (c.eax != 0) {  // 00124975 jz 0x00124985
            c.ecx = R32(0x8CD4B8u);  // 00124977 mov ecx, [0x008CD4B8]
            W32(c.eax, c.ecx);  // 0012497D mov [eax], ecx
            c.eax = R32(0x8CD4B8u);  // 0012497F mov eax, [0x008CD4B8]
            return Ret(c);  // 00124984 ret
        }
        W32(0x8CD4B8u, c.edx);  // 00124985 mov [0x008CD4B8], edx
        c.eax = c.edx;  // 0012498B mov eax, edx
        return Ret(c);  // 0012498D ret
    }
    // test eax, eax
    if (c.eax != 0) {  // 00124990 jz 0x001249A0
        c.edx = R32(0x8CD4ACu);  // 00124992 mov edx, [0x008CD4AC]
        W32(c.eax, c.edx);  // 00124998 mov [eax], edx
        c.eax = R32(0x8CD4ACu);  // 0012499A mov eax, [0x008CD4AC]
        return Ret(c);  // 0012499F ret
    }
    W32(0x8CD4ACu, c.edx);  // 001249A0 mov [0x008CD4AC], edx
    c.eax = c.edx;  // 001249A6 mov eax, edx
    return Ret(c);  // 001249A8 ret
}

// ScrNative_FieldSwitch2B: script code: one of two fields (0x8cd4d0, 0x8cd4c4) by the hash read or written; 0 for another hash
void ScrNative_FieldSwitch2B(X86Context& c) {
    // cmp ecx, 0x7C7A5B7
    if (c.ecx != 0x7C7A5B7u) {  // 001249B6 jz 0x001249DE
        // cmp ecx, 0xCF5A3344
        if (c.ecx != 0xCF5A3344u) {  // 001249BE jz 0x001249C3
            c.eax = 0u;  // 001249C0 xor eax, eax
            return Ret(c);  // 001249C2 ret
        }
        // test eax, eax
        if (c.eax != 0) {  // 001249C5 jz 0x001249D5
            c.ecx = R32(0x8CD4D0u);  // 001249C7 mov ecx, [0x008CD4D0]
            W32(c.eax, c.ecx);  // 001249CD mov [eax], ecx
            c.eax = R32(0x8CD4D0u);  // 001249CF mov eax, [0x008CD4D0]
            return Ret(c);  // 001249D4 ret
        }
        W32(0x8CD4D0u, c.edx);  // 001249D5 mov [0x008CD4D0], edx
        c.eax = c.edx;  // 001249DB mov eax, edx
        return Ret(c);  // 001249DD ret
    }
    // test eax, eax
    if (c.eax != 0) {  // 001249E0 jz 0x001249F0
        c.edx = R32(0x8CD4C4u);  // 001249E2 mov edx, [0x008CD4C4]
        W32(c.eax, c.edx);  // 001249E8 mov [eax], edx
        c.eax = R32(0x8CD4C4u);  // 001249EA mov eax, [0x008CD4C4]
        return Ret(c);  // 001249EF ret
    }
    W32(0x8CD4C4u, c.edx);  // 001249F0 mov [0x008CD4C4], edx
    c.eax = c.edx;  // 001249F6 mov eax, edx
    return Ret(c);  // 001249F8 ret
}

// ScrNative_FieldSwitch3C: script code: one of three fields (0x8cd500, 0x8cd4f4, 0x8cd4e8) by the hash in eax read (ecx given) or written (edx); 0 for another hash
void ScrNative_FieldSwitch3C(X86Context& c) {
    uint32_t flags_a = 0;
    flags_a = c.eax; c.eax = c.eax - 0x38B194u;  // 00124A30 sub eax, 0x38B194
    if (flags_a != 0x38B194u) {  // 00124A35 jz 0x00124A79
        flags_a = c.eax; c.eax = c.eax - 0xA903F19u;  // 00124A37 sub eax, 0xA903F19
        if (flags_a != 0xA903F19u) {  // 00124A3C jz 0x00124A5E
            c.eax = c.eax - 1u;  // 00124A3E dec eax
            if (c.eax != 0) {  // 00124A3F jz 0x00124A44
                c.eax = 0u;  // 00124A41 xor eax, eax
                return Ret(c);  // 00124A43 ret
            }
            // test ecx, ecx
            if (c.ecx != 0) {  // 00124A46 jz 0x00124A55
                c.eax = R32(0x8CD500u);  // 00124A48 mov eax, [0x008CD500]
                W32(c.ecx, c.eax);  // 00124A4D mov [ecx], eax
                c.eax = R32(0x8CD500u);  // 00124A4F mov eax, [0x008CD500]
                return Ret(c);  // 00124A54 ret
            }
            W32(0x8CD500u, c.edx);  // 00124A55 mov [0x008CD500], edx
            c.eax = c.edx;  // 00124A5B mov eax, edx
            return Ret(c);  // 00124A5D ret
        }
        // test ecx, ecx
        if (c.ecx != 0) {  // 00124A60 jz 0x00124A70
            c.edx = R32(0x8CD4F4u);  // 00124A62 mov edx, [0x008CD4F4]
            W32(c.ecx, c.edx);  // 00124A68 mov [ecx], edx
            c.eax = R32(0x8CD4F4u);  // 00124A6A mov eax, [0x008CD4F4]
            return Ret(c);  // 00124A6F ret
        }
        W32(0x8CD4F4u, c.edx);  // 00124A70 mov [0x008CD4F4], edx
        c.eax = c.edx;  // 00124A76 mov eax, edx
        return Ret(c);  // 00124A78 ret
    }
    // test ecx, ecx
    if (c.ecx != 0) {  // 00124A7B jz 0x00124A8A
        c.eax = R32(0x8CD4E8u);  // 00124A7D mov eax, [0x008CD4E8]
        W32(c.ecx, c.eax);  // 00124A82 mov [ecx], eax
        c.eax = R32(0x8CD4E8u);  // 00124A84 mov eax, [0x008CD4E8]
        return Ret(c);  // 00124A89 ret
    }
    W32(0x8CD4E8u, c.edx);  // 00124A8A mov [0x008CD4E8], edx
    c.eax = c.edx;  // 00124A90 mov eax, edx
    return Ret(c);  // 00124A92 ret
}

// ScrNative_BothTrue: script code: true when both calls of 0x18b0e0 answer true
void ScrNative_BothTrue(X86Context& c) {
    CallAt(c, 0x0018B0E0, 0x00124BD5);  // 00124BD0 call 0x0018B0E0
    CallAt(c, 0x0018B0E0, 0x00124BDA);  // 00124BD5 call 0x0018B0E0
    // test al, al
    SetLow8(c.eax, (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) ? 1u : 0u);  // 00124BDC setnz al
    return Ret(c);  // 00124BDF ret
}

// ScrNative_GetVecField6FF72745: script code: the first word of the vector field 0x6ff72745 of the object (the default object when it has none), made with a zero vector when missing
void ScrNative_GetVecField6FF72745(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A500 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 0012A504 sub esp, 0x0C
    Push(c, c.esi);  // 0012A507 push esi
    Push(c, c.eax);  // 0012A508 push eax
    CallAt(c, 0x0011DB20, 0x0012A50E);  // 0012A509 call 0x0011DB20
    c.esi = c.eax;  // 0012A50E mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A510 add esp, 0x04
    // test esi, esi
    if (c.esi == 0) {  // 0012A515 jnz 0x0012A51C
        c.esi = 0x922E94u;  // 0012A517 mov esi, 0x922E94
    }
    Push(c, 0x6FF72745u);  // 0012A51C push 0x6FF72745
    c.ecx = c.esi;  // 0012A521 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A528);  // 0012A523 call 0x0011DB70
    // test eax, eax
    if (c.eax == 0) {  // 0012A52A jnz 0x0012A557
        LoadSS(c, 0, R32(0x922EB8u));  // 0012A52C movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 0012A534 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012A538 push ecx
        Push(c, 0x6FF72745u);  // 0012A539 push 0x6FF72745
        c.ecx = c.esi;  // 0012A53E mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0012A540 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0012A546 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0012A54C movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x0012A557);  // 0012A552 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 0012A557 mov eax, [eax]
    c.esi = Pop(c);  // 0012A559 pop esi
    c.esp = c.esp + 0xCu;  // 0012A55A add esp, 0x0C
    return Ret(c);  // 0012A55D ret
}

// ScrNative_GetVecFieldE2E8D8A5: script code: the first word of the vector field 0xe2e8d8a5 of the object (the default object when it has none), made with a zero vector when missing
void ScrNative_GetVecFieldE2E8D8A5(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012BCF0 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 0012BCF4 sub esp, 0x0C
    Push(c, c.esi);  // 0012BCF7 push esi
    Push(c, c.eax);  // 0012BCF8 push eax
    CallAt(c, 0x0011DB20, 0x0012BCFE);  // 0012BCF9 call 0x0011DB20
    c.esi = c.eax;  // 0012BCFE mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012BD00 add esp, 0x04
    // test esi, esi
    if (c.esi == 0) {  // 0012BD05 jnz 0x0012BD0C
        c.esi = 0x922E94u;  // 0012BD07 mov esi, 0x922E94
    }
    Push(c, 0xE2E8D8A5u);  // 0012BD0C push 0xE2E8D8A5
    c.ecx = c.esi;  // 0012BD11 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012BD18);  // 0012BD13 call 0x0011DB70
    // test eax, eax
    if (c.eax == 0) {  // 0012BD1A jnz 0x0012BD47
        LoadSS(c, 0, R32(0x922EB8u));  // 0012BD1C movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 0012BD24 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012BD28 push ecx
        Push(c, 0xE2E8D8A5u);  // 0012BD29 push 0xE2E8D8A5
        c.ecx = c.esi;  // 0012BD2E mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0012BD30 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0012BD36 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0012BD3C movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x0012BD47);  // 0012BD42 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 0012BD47 mov eax, [eax]
    c.esi = Pop(c);  // 0012BD49 pop esi
    c.esp = c.esp + 0xCu;  // 0012BD4A add esp, 0x0C
    return Ret(c);  // 0012BD4D ret
}

// ScrNative_GetField2F68C7A5: script code: the field 0x2f68c7a5 of the object (the default object when it has none), made with 0 when missing
void ScrNative_GetField2F68C7A5(X86Context& c) {
    Push(c, c.ecx);  // 0012D8B0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D8B1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D8B5 push esi
    Push(c, c.eax);  // 0012D8B6 push eax
    CallAt(c, 0x0011DB20, 0x0012D8BC);  // 0012D8B7 call 0x0011DB20
    c.esi = c.eax;  // 0012D8BC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D8BE add esp, 0x04
    // test esi, esi
    if (c.esi == 0) {  // 0012D8C3 jnz 0x0012D8CA
        c.esi = 0x922E94u;  // 0012D8C5 mov esi, 0x922E94
    }
    Push(c, 0x2F68C7A5u);  // 0012D8CA push 0x2F68C7A5
    c.ecx = c.esi;  // 0012D8CF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D8D6);  // 0012D8D1 call 0x0011DB70
    // test eax, eax
    if (c.eax == 0) {  // 0012D8D8 jnz 0x0012D8EF
        c.ecx = c.esp + 0x4u;  // 0012D8DA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012D8DE push ecx
        Push(c, 0x2F68C7A5u);  // 0012D8DF push 0x2F68C7A5
        c.ecx = c.esi;  // 0012D8E4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012D8E6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012D8EF);  // 0012D8EA call 0x00458E10
    }
    c.esi = Pop(c);  // 0012D8EF pop esi
    c.ecx = Pop(c);  // 0012D8F0 pop ecx
    return Ret(c);  // 0012D8F1 ret
}

// ScrNative_CallWithString3EB0: script code: a script string of the argument passed with the object to 0x133eb0, then the object released (0x922540); the result word written out
void ScrNative_CallWithString3EB0(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00133FC0 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 00133FC4 push esi
    Push(c, c.eax);  // 00133FC5 push eax
    Push(c, c.ecx);  // 00133FC6 push ecx
    c.ecx = c.esp;  // 00133FC7 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00133FC9 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00133FCD push ecx
    c.ecx = c.esp + 0x18u;  // 00133FCE lea ecx, [esp+0x18]
    CallAt(c, 0x00119EF0, 0x00133FD7);  // 00133FD2 call 0x00119EF0
    c.esi = R32(c.esp + 0x14u);  // 00133FD7 mov esi, [esp+0x14]
    Push(c, c.ecx);  // 00133FDB push ecx
    c.eax = c.esp;  // 00133FDC mov eax, esp
    c.edx = c.esp + 0x18u;  // 00133FDE lea edx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.esp);  // 00133FE2 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00133FE6 push edx
    W32(c.eax, c.esi);  // 00133FE7 mov [eax], esi
    CallAt(c, 0x00133EB0, 0x00133FEE);  // 00133FE9 call 0x00133EB0
    Push(c, c.esi);  // 00133FEE push esi
    CallAt(c, R32(0x922540u), 0x00133FF5);  // 00133FEF call [0x00922540]
    c.eax = R32(c.esp + 0x1Cu);  // 00133FF5 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 00133FF9 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 00133FFD add esp, 0x14
    W32(c.eax, c.ecx);  // 00134000 mov [eax], ecx
    c.esi = Pop(c);  // 00134002 pop esi
    return Ret(c);  // 00134003 ret
}

// ScrNative_CallWithString4010: script code: the same with 0x134010
void ScrNative_CallWithString4010(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00134100 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 00134104 push esi
    Push(c, c.eax);  // 00134105 push eax
    Push(c, c.ecx);  // 00134106 push ecx
    c.ecx = c.esp;  // 00134107 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00134109 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0013410D push ecx
    c.ecx = c.esp + 0x18u;  // 0013410E lea ecx, [esp+0x18]
    CallAt(c, 0x00119EF0, 0x00134117);  // 00134112 call 0x00119EF0
    c.esi = R32(c.esp + 0x14u);  // 00134117 mov esi, [esp+0x14]
    Push(c, c.ecx);  // 0013411B push ecx
    c.eax = c.esp;  // 0013411C mov eax, esp
    c.edx = c.esp + 0x18u;  // 0013411E lea edx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.esp);  // 00134122 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00134126 push edx
    W32(c.eax, c.esi);  // 00134127 mov [eax], esi
    CallAt(c, 0x00134010, 0x0013412E);  // 00134129 call 0x00134010
    Push(c, c.esi);  // 0013412E push esi
    CallAt(c, R32(0x922540u), 0x00134135);  // 0013412F call [0x00922540]
    c.eax = R32(c.esp + 0x1Cu);  // 00134135 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 00134139 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 0013413D add esp, 0x14
    W32(c.eax, c.ecx);  // 00134140 mov [eax], ecx
    c.esi = Pop(c);  // 00134142 pop esi
    return Ret(c);  // 00134143 ret
}

// ScrNative_Call4AAA0Empty: script code: an empty script string and the arguments passed on to 0x14aaa0
void ScrNative_Call4AAA0Empty(X86Context& c) {
    Push(c, c.ecx);  // 001522E0 push ecx
    Push(c, c.ecx);  // 001522E1 push ecx
    c.ecx = c.esp;  // 001522E2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 001522E4 mov [esp+0x04], esp
    Push(c, 0x0u);  // 001522E8 push 0x00
    CallAt(c, 0x0011D5D0, 0x001522EF);  // 001522EA call 0x0011D5D0
    c.eax = R32(c.esp + 0x10u);  // 001522EF mov eax, [esp+0x10]
    Push(c, c.eax);  // 001522F3 push eax
    Push(c, c.ecx);  // 001522F4 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 001522F5 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 001522F9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001522FB mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 001522FF mov [eax], ecx
    CallAt(c, 0x0014AAA0, 0x00152306);  // 00152301 call 0x0014AAA0
    c.esp = c.esp + 0x10u;  // 00152306 add esp, 0x10
    return Ret(c);  // 00152309 ret
}

// ScrNative_StartDelayedThread: script code: when the object is not active, its timer set to a random 500..1499 ms and the thread 0x14d0a0 started on it
void ScrNative_StartDelayedThread(X86Context& c) {
    Push(c, c.esi);  // 00152550 push esi
    c.esi = R32(c.esp + 0x8u);  // 00152551 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00152555 push esi
    CallAt(c, R32(0x922B90u), 0x0015255C);  // 00152556 call [0x00922B90]
    c.ecx = R32(0x922EC0u);  // 0015255C mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 00152562 add esp, 0x04
    // cmp eax, ecx
    if (c.eax == c.ecx) {  // 00152567 jnz 0x00152584
        Push(c, 0x3E8u);  // 00152569 push 0x3E8
        CallAt(c, R32(0x92222Cu), 0x00152574);  // 0015256E call [0x0092222C]
        c.eax = c.eax + 0x1F4u;  // 00152574 add eax, 0x1F4
        Push(c, c.eax);  // 00152579 push eax
        Push(c, c.esi);  // 0015257A push esi
        CallAt(c, R32(0x922B94u), 0x00152581);  // 0015257B call [0x00922B94]
        c.esp = c.esp + 0xCu;  // 00152581 add esp, 0x0C
    }
    Push(c, c.ecx);  // 00152584 push ecx
    c.eax = c.esp;  // 00152585 mov eax, esp
    Push(c, 0x14D0A0u);  // 00152587 push 0x14D0A0
    Push(c, 0x0u);  // 0015258C push 0x00
    Push(c, 0x0u);  // 0015258E push 0x00
    Push(c, 0x0u);  // 00152590 push 0x00
    Push(c, 0x0u);  // 00152592 push 0x00
    W32(c.eax, c.esi);  // 00152594 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0015259B);  // 00152596 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0015259B add esp, 0x18
    c.esi = Pop(c);  // 0015259E pop esi
    return Ret(c);  // 0015259F ret
}

// ScrNative_Call653B0: script code: the arguments (a vector among them) and the undefined value passed on to 0x1653b0
void ScrNative_Call653B0(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 001665C0 mov eax, [0x00922EB4]
    c.ecx = R32(c.esp + 0x2Cu);  // 001665C5 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 001665C9 mov edx, [esp+0x28]
    Push(c, c.eax);  // 001665CD push eax
    c.eax = R32(c.esp + 0x28u);  // 001665CE mov eax, [esp+0x28]
    Push(c, c.ecx);  // 001665D2 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 001665D3 mov ecx, [esp+0x28]
    Push(c, c.edx);  // 001665D7 push edx
    c.edx = R32(c.esp + 0x28u);  // 001665D8 mov edx, [esp+0x28]
    Push(c, c.eax);  // 001665DC push eax
    c.eax = R32(c.esp + 0x28u);  // 001665DD mov eax, [esp+0x28]
    Push(c, c.ecx);  // 001665E1 push ecx
    Push(c, c.edx);  // 001665E2 push edx
    c.edx = R32(c.esp + 0x24u);  // 001665E3 mov edx, [esp+0x24]
    Push(c, c.eax);  // 001665E7 push eax
    c.eax = R32(c.esp + 0x2Cu);  // 001665E8 mov eax, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 001665EC sub esp, 0x0C
    c.ecx = c.esp;  // 001665EF mov ecx, esp
    W32(c.ecx, c.edx);  // 001665F1 mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 001665F3 mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 001665F7 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x30u);  // 001665FA mov eax, [esp+0x30]
    Push(c, c.eax);  // 001665FE push eax
    Push(c, c.ecx);  // 001665FF push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00166600 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x34u);  // 00166603 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00166607 mov eax, esp
    W32(c.eax, c.ecx);  // 00166609 mov [eax], ecx
    CallAt(c, 0x001653B0, 0x00166610);  // 0016660B call 0x001653B0
    c.esp = c.esp + 0x30u;  // 00166610 add esp, 0x30
    return Ret(c);  // 00166613 ret
}

// ScrThunk_Call3: script code: the callback at +4 called with the three words at +8, +0xc/+0x10 and +0x14/+0x18
void ScrThunk_Call3(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 0017A370 mov eax, [ecx+0x18]
    c.edx = R32(c.ecx + 0x14u);  // 0017A373 mov edx, [ecx+0x14]
    Push(c, c.eax);  // 0017A376 push eax
    Push(c, c.ecx);  // 0017A377 push ecx
    c.eax = c.esp;  // 0017A378 mov eax, esp
    W32(c.eax, c.edx);  // 0017A37A mov [eax], edx
    c.eax = R32(c.ecx + 0x10u);  // 0017A37C mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 0017A37F mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0017A382 push eax
    Push(c, c.ecx);  // 0017A383 push ecx
    c.eax = c.esp;  // 0017A384 mov eax, esp
    W32(c.eax, c.edx);  // 0017A386 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0017A388 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0017A38B push ecx
    c.eax = c.esp;  // 0017A38C mov eax, esp
    W32(c.eax, c.edx);  // 0017A38E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0017A393);  // 0017A390 call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0017A393 add esp, 0x14
    return Ret(c);  // 0017A396 ret
}

// ScrThunk_Call9: script code: the callback at +4 called with the nine words at +8..+0x28
void ScrThunk_Call9(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 0017A620 mov eax, [ecx+0x28]
    c.edx = R32(c.ecx + 0x24u);  // 0017A623 mov edx, [ecx+0x24]
    Push(c, c.eax);  // 0017A626 push eax
    c.eax = R32(c.ecx + 0x20u);  // 0017A627 mov eax, [ecx+0x20]
    Push(c, c.edx);  // 0017A62A push edx
    c.edx = R32(c.ecx + 0x1Cu);  // 0017A62B mov edx, [ecx+0x1C]
    Push(c, c.eax);  // 0017A62E push eax
    c.eax = R32(c.ecx + 0x18u);  // 0017A62F mov eax, [ecx+0x18]
    Push(c, c.edx);  // 0017A632 push edx
    c.edx = R32(c.ecx + 0x14u);  // 0017A633 mov edx, [ecx+0x14]
    Push(c, c.eax);  // 0017A636 push eax
    c.eax = R32(c.ecx + 0x10u);  // 0017A637 mov eax, [ecx+0x10]
    Push(c, c.edx);  // 0017A63A push edx
    c.edx = R32(c.ecx + 0xCu);  // 0017A63B mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0017A63E push eax
    Push(c, c.edx);  // 0017A63F push edx
    c.edx = R32(c.ecx + 0x8u);  // 0017A640 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0017A643 push ecx
    c.eax = c.esp;  // 0017A644 mov eax, esp
    W32(c.eax, c.edx);  // 0017A646 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0017A64B);  // 0017A648 call [ecx+0x04]
    c.esp = c.esp + 0x24u;  // 0017A64B add esp, 0x24
    return Ret(c);  // 0017A64E ret
}

// ScrThunk_CallStringVec: script code: the callback at +4 called with the word at +8, a copy of the string at +0xc and the vector at +0x10
void ScrThunk_CallStringVec(X86Context& c) {
    Push(c, c.ecx);  // 0017A6D0 push ecx
    Push(c, c.esi);  // 0017A6D1 push esi
    c.esi = c.ecx;  // 0017A6D2 mov esi, ecx
    c.esp = c.esp - 0xCu;  // 0017A6D4 sub esp, 0x0C
    c.eax = c.esi + 0x10u;  // 0017A6D7 lea eax, [esi+0x10]
    c.edx = R32(c.eax);  // 0017A6DA mov edx, [eax]
    c.ecx = c.esp;  // 0017A6DC mov ecx, esp
    W32(c.ecx, c.edx);  // 0017A6DE mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0017A6E0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0017A6E3 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0017A6E6 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0017A6E9 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0017A6EA mov [ecx+0x08], eax
    c.edx = c.esi + 0xCu;  // 0017A6ED lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0017A6F0 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0017A6F2 mov [esp+0x14], esp
    Push(c, c.edx);  // 0017A6F6 push edx
    CallAt(c, 0x0011D5E0, 0x0017A6FC);  // 0017A6F7 call 0x0011D5E0
    Push(c, c.ecx);  // 0017A6FC push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0017A6FD mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0017A700 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0017A702 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0017A706 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0017A70B);  // 0017A708 call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0017A70B add esp, 0x14
    c.esi = Pop(c);  // 0017A70E pop esi
    c.ecx = Pop(c);  // 0017A70F pop ecx
    return Ret(c);  // 0017A710 ret
}

// ScrThunk_Call7: script code: the callback at +4 called with the seven words at +8..+0x20
void ScrThunk_Call7(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 0017A840 mov eax, [ecx+0x20]
    c.edx = R32(c.ecx + 0x1Cu);  // 0017A843 mov edx, [ecx+0x1C]
    Push(c, c.eax);  // 0017A846 push eax
    c.eax = R32(c.ecx + 0x18u);  // 0017A847 mov eax, [ecx+0x18]
    Push(c, c.edx);  // 0017A84A push edx
    c.edx = R32(c.ecx + 0x14u);  // 0017A84B mov edx, [ecx+0x14]
    Push(c, c.eax);  // 0017A84E push eax
    c.eax = R32(c.ecx + 0x10u);  // 0017A84F mov eax, [ecx+0x10]
    Push(c, c.edx);  // 0017A852 push edx
    c.edx = R32(c.ecx + 0xCu);  // 0017A853 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0017A856 push eax
    Push(c, c.ecx);  // 0017A857 push ecx
    c.eax = c.esp;  // 0017A858 mov eax, esp
    W32(c.eax, c.edx);  // 0017A85A mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0017A85C mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0017A85F push ecx
    c.eax = c.esp;  // 0017A860 mov eax, esp
    W32(c.eax, c.edx);  // 0017A862 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0017A867);  // 0017A864 call [ecx+0x04]
    c.esp = c.esp + 0x1Cu;  // 0017A867 add esp, 0x1C
    return Ret(c);  // 0017A86A ret
}

// ScrThread_DeletingDtor: script code: a thread object destroyed (0x17b780) and freed (0x92292c) when bit 0 of the argument is set (ret 4)
void ScrThread_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0017B760 push esi
    c.esi = c.ecx;  // 0017B761 mov esi, ecx
    CallAt(c, 0x0017B780, 0x0017B768);  // 0017B763 call 0x0017B780
    // test byte ptr [esp+0x08], 0x01
    if (int8_t((uint32_t(R8(c.esp + 0x8u)) & 0x1u)) != 0) {  // 0017B76D jz 0x0017B779
        Push(c, c.esi);  // 0017B76F push esi
        CallAt(c, R32(0x92292Cu), 0x0017B776);  // 0017B770 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0017B776 add esp, 0x04
    }
    c.eax = c.esi;  // 0017B779 mov eax, esi
    c.esi = Pop(c);  // 0017B77B pop esi
    return Ret(c, 0x4);  // 0017B77C ret 0x04
}

// PtrVector_Reserve: a vector of words made empty and given room for N words (0x2fb3d0); false for N 0 (ret 4)
void PtrVector_Reserve(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.eax = R32(c.esp + 0x4u);  // 0017DD80 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0017DD84 push esi
    c.esi = c.ecx;  // 0017DD85 mov esi, ecx
    c.ecx = 0u;  // 0017DD87 xor ecx, ecx
    flags_a = c.eax; flags_b = c.ecx;  // 0017DD89 cmp eax, ecx
    W32(c.esi + 0x4u, c.ecx);  // 0017DD8B mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.ecx);  // 0017DD8E mov [esi+0x08], ecx
    W32(c.esi + 0xCu, c.ecx);  // 0017DD91 mov [esi+0x0C], ecx
    if (flags_a == flags_b) {  // 0017DD94 jnz 0x0017DD9C
        SetLow8(c.eax, (0u));  // 0017DD96 xor al, al
        c.esi = Pop(c);  // 0017DD98 pop esi
        return Ret(c, 0x4);  // 0017DD99 ret 0x04
    }
    // cmp eax, 0x3FFFFFFF
    if (c.eax > 0x3FFFFFFFu) {  // 0017DDA1 jbe 0x0017DDAA
        c.ecx = c.esi;  // 0017DDA3 mov ecx, esi
        CallAt(c, 0x0017CE30, 0x0017DDAA);  // 0017DDA5 call 0x0017CE30
    }
    Push(c, c.edi);  // 0017DDAA push edi
    c.edi = c.eax * 4;  // 0017DDAB lea edi, [eax*4]
    Push(c, 0x4u);  // 0017DDB2 push 0x04
    Push(c, c.edi);  // 0017DDB4 push edi
    CallAt(c, 0x002FB3D0, 0x0017DDBA);  // 0017DDB5 call 0x002FB3D0
    c.edi = c.edi + c.eax;  // 0017DDBA add edi, eax
    c.esp = c.esp + 0x8u;  // 0017DDBC add esp, 0x08
    W32(c.esi + 0xCu, c.edi);  // 0017DDBF mov [esi+0x0C], edi
    W32(c.esi + 0x4u, c.eax);  // 0017DDC2 mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.eax);  // 0017DDC5 mov [esi+0x08], eax
    c.edi = Pop(c);  // 0017DDC8 pop edi
    SetLow8(c.eax, 0x1u);  // 0017DDC9 mov al, 0x01
    c.esi = Pop(c);  // 0017DDCB pop esi
    return Ret(c, 0x4);  // 0017DDCC ret 0x04
}

// PtrVector_Resize: a vector of words resized to N: grown with the fill value (0x17d970) or cut down (ret 8)
void PtrVector_Resize(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.edx = R32(c.ecx + 0x4u);  // 0017DDD0 mov edx, [ecx+0x04]
    // test edx, edx
    if (c.edx == 0) {  // 0017DDD5 jnz 0x0017DDDB
        c.eax = 0u;  // 0017DDD7 xor eax, eax
    } else {
        c.eax = R32(c.ecx + 0x8u);  // 0017DDDB mov eax, [ecx+0x08]
        flags_a = c.eax; c.eax = c.eax - c.edx;  // 0017DDDE sub eax, edx
        c.eax = uint32_t(int32_t(c.eax) >> 0x2u);  // 0017DDE0 sar eax, 0x02
    }
    Push(c, c.esi);  // 0017DDE3 push esi
    c.esi = R32(c.esp + 0x8u);  // 0017DDE4 mov esi, [esp+0x08]
    flags_a = c.eax; flags_b = c.esi;  // 0017DDE8 cmp eax, esi
    Push(c, c.edi);  // 0017DDEA push edi
    if (flags_a < flags_b) {  // 0017DDEB jnb 0x0017DE13
        // test edx, edx
        if (c.edx == 0) {  // 0017DDEF jnz 0x0017DDF5
            c.eax = 0u;  // 0017DDF1 xor eax, eax
        } else {
            c.eax = R32(c.ecx + 0x8u);  // 0017DDF5 mov eax, [ecx+0x08]
            flags_a = c.eax; c.eax = c.eax - c.edx;  // 0017DDF8 sub eax, edx
            c.eax = uint32_t(int32_t(c.eax) >> 0x2u);  // 0017DDFA sar eax, 0x02
        }
        c.edx = R32(c.ecx + 0x8u);  // 0017DDFD mov edx, [ecx+0x08]
        c.edi = c.esp + 0x10u;  // 0017DE00 lea edi, [esp+0x10]
        Push(c, c.edi);  // 0017DE04 push edi
        flags_a = c.esi; c.esi = c.esi - c.eax;  // 0017DE05 sub esi, eax
        Push(c, c.esi);  // 0017DE07 push esi
        Push(c, c.edx);  // 0017DE08 push edx
        CallAt(c, 0x0017D970, 0x0017DE0E);  // 0017DE09 call 0x0017D970
        c.edi = Pop(c);  // 0017DE0E pop edi
        c.esi = Pop(c);  // 0017DE0F pop esi
        return Ret(c, 0x8);  // 0017DE10 ret 0x08
    }
    // test edx, edx
    if (c.edx != 0) {  // 0017DE15 jz 0x0017DE34
        c.edi = R32(c.ecx + 0x8u);  // 0017DE17 mov edi, [ecx+0x08]
        c.eax = c.edi;  // 0017DE1A mov eax, edi
        flags_a = c.eax; c.eax = c.eax - c.edx;  // 0017DE1C sub eax, edx
        c.eax = uint32_t(int32_t(c.eax) >> 0x2u);  // 0017DE1E sar eax, 0x02
        // cmp esi, eax
        if (c.esi >= c.eax) {  // 0017DE23 jnb 0x0017DE34
            c.edi = Pop(c);  // 0017DE34 pop edi
            c.esi = Pop(c);  // 0017DE35 pop esi
            return Ret(c, 0x8);  // 0017DE36 ret 0x08
        }
        c.eax = c.edx + c.esi * 4;  // 0017DE25 lea eax, [edx+esi*4]
        Push(c, c.edi);  // 0017DE28 push edi
        Push(c, c.eax);  // 0017DE29 push eax
        c.eax = c.esp + 0x14u;  // 0017DE2A lea eax, [esp+0x14]
        Push(c, c.eax);  // 0017DE2E push eax
        CallAt(c, 0x0017CD50, 0x0017DE34);  // 0017DE2F call 0x0017CD50
    }
    c.edi = Pop(c);  // 0017DE34 pop edi
    c.esi = Pop(c);  // 0017DE35 pop esi
    return Ret(c, 0x8);  // 0017DE36 ret 0x08
}

// PtrVector_Resize2: the same for another vector type (grown with 0x17de40) (ret 8)
void PtrVector_Resize2(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.edx = R32(c.ecx + 0x4u);  // 0017E370 mov edx, [ecx+0x04]
    // test edx, edx
    if (c.edx == 0) {  // 0017E375 jnz 0x0017E37B
        c.eax = 0u;  // 0017E377 xor eax, eax
    } else {
        c.eax = R32(c.ecx + 0x8u);  // 0017E37B mov eax, [ecx+0x08]
        flags_a = c.eax; c.eax = c.eax - c.edx;  // 0017E37E sub eax, edx
        c.eax = uint32_t(int32_t(c.eax) >> 0x2u);  // 0017E380 sar eax, 0x02
    }
    Push(c, c.esi);  // 0017E383 push esi
    c.esi = R32(c.esp + 0x8u);  // 0017E384 mov esi, [esp+0x08]
    flags_a = c.eax; flags_b = c.esi;  // 0017E388 cmp eax, esi
    Push(c, c.edi);  // 0017E38A push edi
    if (flags_a < flags_b) {  // 0017E38B jnb 0x0017E3B3
        // test edx, edx
        if (c.edx == 0) {  // 0017E38F jnz 0x0017E395
            c.eax = 0u;  // 0017E391 xor eax, eax
        } else {
            c.eax = R32(c.ecx + 0x8u);  // 0017E395 mov eax, [ecx+0x08]
            flags_a = c.eax; c.eax = c.eax - c.edx;  // 0017E398 sub eax, edx
            c.eax = uint32_t(int32_t(c.eax) >> 0x2u);  // 0017E39A sar eax, 0x02
        }
        c.edx = R32(c.ecx + 0x8u);  // 0017E39D mov edx, [ecx+0x08]
        c.edi = c.esp + 0x10u;  // 0017E3A0 lea edi, [esp+0x10]
        Push(c, c.edi);  // 0017E3A4 push edi
        flags_a = c.esi; c.esi = c.esi - c.eax;  // 0017E3A5 sub esi, eax
        Push(c, c.esi);  // 0017E3A7 push esi
        Push(c, c.edx);  // 0017E3A8 push edx
        CallAt(c, 0x0017DE40, 0x0017E3AE);  // 0017E3A9 call 0x0017DE40
        c.edi = Pop(c);  // 0017E3AE pop edi
        c.esi = Pop(c);  // 0017E3AF pop esi
        return Ret(c, 0x8);  // 0017E3B0 ret 0x08
    }
    // test edx, edx
    if (c.edx != 0) {  // 0017E3B5 jz 0x0017E3D4
        c.edi = R32(c.ecx + 0x8u);  // 0017E3B7 mov edi, [ecx+0x08]
        c.eax = c.edi;  // 0017E3BA mov eax, edi
        flags_a = c.eax; c.eax = c.eax - c.edx;  // 0017E3BC sub eax, edx
        c.eax = uint32_t(int32_t(c.eax) >> 0x2u);  // 0017E3BE sar eax, 0x02
        // cmp esi, eax
        if (c.esi >= c.eax) {  // 0017E3C3 jnb 0x0017E3D4
            c.edi = Pop(c);  // 0017E3D4 pop edi
            c.esi = Pop(c);  // 0017E3D5 pop esi
            return Ret(c, 0x8);  // 0017E3D6 ret 0x08
        }
        c.eax = c.edx + c.esi * 4;  // 0017E3C5 lea eax, [edx+esi*4]
        Push(c, c.edi);  // 0017E3C8 push edi
        Push(c, c.eax);  // 0017E3C9 push eax
        c.eax = c.esp + 0x14u;  // 0017E3CA lea eax, [esp+0x14]
        Push(c, c.eax);  // 0017E3CE push eax
        CallAt(c, 0x0017CD50, 0x0017E3D4);  // 0017E3CF call 0x0017CD50
    }
    c.edi = Pop(c);  // 0017E3D4 pop edi
    c.esi = Pop(c);  // 0017E3D5 pop esi
    return Ret(c, 0x8);  // 0017E3D6 ret 0x08
}

// ScrNative_CallImport225E0: script code: the arguments passed on to the script import at 0x9225e0
void ScrNative_CallImport225E0(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 00181530 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 00181534 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00181538 mov edx, [esp+0x10]
    Push(c, 0x0u);  // 0018153C push 0x00
    Push(c, c.eax);  // 0018153E push eax
    c.eax = R32(c.esp + 0x14u);  // 0018153F mov eax, [esp+0x14]
    Push(c, c.ecx);  // 00181543 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00181544 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 00181548 push edx
    c.edx = R32(c.ecx);  // 00181549 mov edx, [ecx]
    Push(c, c.eax);  // 0018154B push eax
    c.eax = R32(c.esp + 0x18u);  // 0018154C mov eax, [esp+0x18]
    c.ecx = R32(c.eax);  // 00181550 mov ecx, [eax]
    Push(c, c.edx);  // 00181552 push edx
    Push(c, c.ecx);  // 00181553 push ecx
    CallAt(c, R32(0x9225E0u), 0x0018155A);  // 00181554 call [0x009225E0]
    c.esp = c.esp + 0x1Cu;  // 0018155A add esp, 0x1C
    return Ret(c);  // 0018155D ret
}

// ScrNative_ResetPlayerState: script code: the player object's fields reset (+0x88 to 10, the rest cleared)
void ScrNative_ResetPlayerState(X86Context& c) {
    c.eax = R32(0x922EF8u);  // 00181B10 mov eax, [0x00922EF8]
    W32(c.eax + 0x88u, 0xAu);  // 00181B15 mov dword ptr [eax+0x88], 0x0A
    c.ecx = R32(0x922EF8u);  // 00181B1F mov ecx, [0x00922EF8]
    c.eax = 0u;  // 00181B25 xor eax, eax
    W32(c.ecx + 0x200u, c.eax);  // 00181B27 mov [ecx+0x200], eax
    c.edx = R32(0x922EF8u);  // 00181B2D mov edx, [0x00922EF8]
    W32(c.edx + 0xE0u, c.eax);  // 00181B33 mov [edx+0xE0], eax
    c.ecx = R32(0x922EF8u);  // 00181B39 mov ecx, [0x00922EF8]
    W32(c.ecx + 0x198u, c.eax);  // 00181B3F mov [ecx+0x198], eax
    c.edx = R32(0x922EF8u);  // 00181B45 mov edx, [0x00922EF8]
    W32(c.edx + 0xDCu, c.eax);  // 00181B4B mov [edx+0xDC], eax
    c.ecx = R32(0x922EF8u);  // 00181B51 mov ecx, [0x00922EF8]
    W32(c.ecx + 0xF4u, c.eax);  // 00181B57 mov [ecx+0xF4], eax
    c.edx = R32(0x922EF8u);  // 00181B5D mov edx, [0x00922EF8]
    W8(c.edx + 0xF0u, uint8_t((c.eax & 0xFF)));  // 00181B63 mov [edx+0xF0], al
    return Ret(c);  // 00181B69 ret
}

// ScrNative_VecScale: a vector scaled by a float, each part one multiply, written to the first argument
void ScrNative_VecScale(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 00182270 mov eax, [esp+0x14]
    W32(c.esp + 0x14u, c.eax);  // 00182274 mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00182278 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x8u);  // 0018227E mulss xmm0, [esp+0x08]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00182284 movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 0018228A mov edx, [esp+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0018228E mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00182292 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);  // 00182298 mulss xmm0, [esp+0x0C]
    W32(c.esp + 0x14u, c.eax);  // 0018229E mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x4u);  // 001822A2 mov eax, [esp+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 001822A6 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 001822AC movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x10u);  // 001822B2 mulss xmm0, [esp+0x10]
    c.ecx = c.eax;  // 001822B8 mov ecx, eax
    W32(c.ecx, c.edx);  // 001822BA mov [ecx], edx
    c.edx = R32(c.esp + 0xCu);  // 001822BC mov edx, [esp+0x0C]
    W32(c.ecx + 0x4u, c.edx);  // 001822C0 mov [ecx+0x04], edx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 001822C3 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 001822C9 mov edx, [esp+0x10]
    W32(c.ecx + 0x8u, c.edx);  // 001822CD mov [ecx+0x08], edx
    return Ret(c);  // 001822D0 ret
}

// ScrString_InitUndefined: the first argument set to the undefined string and the string argument released
void ScrString_InitUndefined(X86Context& c) {
    c.eax = R32(0x922EA8u);  // 00183710 mov eax, [0x00922EA8]
    Push(c, c.esi);  // 00183715 push esi
    c.esi = R32(c.esp + 0x8u);  // 00183716 mov esi, [esp+0x08]
    c.ecx = c.esp + 0x10u;  // 0018371A lea ecx, [esp+0x10]
    W32(c.esi, c.eax);  // 0018371E mov [esi], eax
    CallAt(c, 0x0011D640, 0x00183725);  // 00183720 call 0x0011D640
    c.eax = c.esi;  // 00183725 mov eax, esi
    c.esi = Pop(c);  // 00183727 pop esi
    return Ret(c);  // 00183728 ret
}

// ScrNative_CheckType6730AE8: script code: the object checked for the type 0x6730ae8 (0x922188)
void ScrNative_CheckType6730AE8(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001838C0 mov eax, [esp+0x04]
    Push(c, 0x6730AE8u);  // 001838C4 push 0x6730AE8
    Push(c, c.eax);  // 001838C9 push eax
    CallAt(c, R32(0x922188u), 0x001838D0);  // 001838CA call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001838D0 add esp, 0x08
    return Ret(c);  // 001838D3 ret
}

// ScrValue_InitFromArg: a script value (first argument) set from the second (0x1813d0); the first returned
void ScrValue_InitFromArg(X86Context& c) {
    Push(c, c.ecx);  // 0018B650 push ecx
    Push(c, c.esi);  // 0018B651 push esi
    c.esi = R32(c.esp + 0xCu);  // 0018B652 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0018B656 push esi
    c.ecx = c.esp + 0x14u;  // 0018B657 lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0x0u);  // 0018B65B mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x001813D0, 0x0018B668);  // 0018B663 call 0x001813D0
    c.eax = c.esi;  // 0018B668 mov eax, esi
    c.esi = Pop(c);  // 0018B66A pop esi
    c.ecx = Pop(c);  // 0018B66B pop ecx
    return Ret(c);  // 0018B66C ret
}

// ScrNative_IsInList: script code: true when the object (0x922d30) is in the player's list (+0x130, +0x138 entries of 0x18 bytes)
void ScrNative_IsInList(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.eax = R32(c.esp + 0x8u);  // 0018E090 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0018E094 push esi
    Push(c, c.eax);  // 0018E095 push eax
    CallAt(c, R32(0x922D30u), 0x0018E09C);  // 0018E096 call [0x00922D30]
    c.ecx = R32(0x922EB4u);  // 0018E09C mov ecx, [0x00922EB4]
    c.esp = c.esp + 0x4u;  // 0018E0A2 add esp, 0x04
    // cmp eax, ecx
    if (c.eax != c.ecx) {  // 0018E0A7 jz 0x0018E0E2
        c.edx = R32(0x922EFCu);  // 0018E0A9 mov edx, [0x00922EFC]
        c.ecx = R32(c.edx + 0x130u);  // 0018E0AF mov ecx, [edx+0x130]
        c.esi = R32(c.edx + 0x138u);  // 0018E0B5 mov esi, [edx+0x138]
        Push(c, c.edi);  // 0018E0BB push edi
        c.edi = c.ecx;  // 0018E0BC mov edi, ecx
        c.esi = c.esi + c.esi * 2;  // 0018E0BE lea esi, [esi+esi*2]
        c.esi = c.edi + c.esi * 8;  // 0018E0C1 lea esi, [edi+esi*8]
        flags_a = c.ecx; flags_b = c.esi;  // 0018E0C4 cmp ecx, esi
        c.edi = Pop(c);  // 0018E0C6 pop edi
        if (flags_a == flags_b) {  // 0018E0C7 jz 0x0018E0E2
            c.eax = R32(c.esp + 0x8u);  // 0018E0E2 mov eax, [esp+0x08]
            W8(c.eax, uint8_t(0x0u));  // 0018E0E6 mov byte ptr [eax], 0x00
            c.esi = Pop(c);  // 0018E0E9 pop esi
            return Ret(c);  // 0018E0EA ret
        }
        c.esi = R32(c.edx + 0x138u);  // 0018E0C9 mov esi, [edx+0x138]
        c.esi = c.esi + c.esi * 2;  // 0018E0CF lea esi, [esi+esi*2]
        c.edx = c.ecx;  // 0018E0D2 mov edx, ecx
        c.edx = c.edx + c.esi * 8;  // 0018E0D4 lea edx, [edx+esi*8]
        do {
            // cmp [ecx], eax
            if (R32(c.ecx) == c.eax) {  // 0018E0D9 jz 0x0018E0EB
                c.eax = R32(c.esp + 0x8u);  // 0018E0EB mov eax, [esp+0x08]
                W8(c.eax, uint8_t(0x1u));  // 0018E0EF mov byte ptr [eax], 0x01
                c.esi = Pop(c);  // 0018E0F2 pop esi
                return Ret(c);  // 0018E0F3 ret
            }
            c.ecx = c.ecx + 0x18u;  // 0018E0DB add ecx, 0x18
            // cmp ecx, edx
        } while (c.ecx != c.edx);  // 0018E0E0 jnz 0x0018E0D7
    }
    c.eax = R32(c.esp + 0x8u);  // 0018E0E2 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0018E0E6 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018E0E9 pop esi
    return Ret(c);  // 0018E0EA ret
    c.eax = R32(c.esp + 0x8u);  // 0018E0EB mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x1u));  // 0018E0EF mov byte ptr [eax], 0x01
    c.esi = Pop(c);  // 0018E0F2 pop esi
    return Ret(c);  // 0018E0F3 ret
}

// ScrNative_FlagFromArgs: script code: the result flag set from two tests of the arguments
void ScrNative_FlagFromArgs(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0018E280 mov eax, [esp+0x08]
    // cmp eax, [esp+0x0C]
    if (c.eax != R32(c.esp + 0xCu)) {  // 0018E288 jz 0x0018E29E
        // cmp eax, [esp+0x10]
        if (c.eax == R32(c.esp + 0x10u)) {  // 0018E28E jz 0x0018E29E
            c.eax = R32(c.esp + 0x4u);  // 0018E29E mov eax, [esp+0x04]
            W8(c.eax, uint8_t(0x1u));  // 0018E2A2 mov byte ptr [eax], 0x01
            return Ret(c);  // 0018E2A5 ret
        }
        // cmp eax, [esp+0x14]
        if (c.eax == R32(c.esp + 0x14u)) {  // 0018E294 jz 0x0018E29E
            c.eax = R32(c.esp + 0x4u);  // 0018E29E mov eax, [esp+0x04]
            W8(c.eax, uint8_t(0x1u));  // 0018E2A2 mov byte ptr [eax], 0x01
            return Ret(c);  // 0018E2A5 ret
        }
        c.eax = R32(c.esp + 0x4u);  // 0018E296 mov eax, [esp+0x04]
        W8(c.eax, uint8_t(0x0u));  // 0018E29A mov byte ptr [eax], 0x00
        return Ret(c);  // 0018E29D ret
    }
    c.eax = R32(c.esp + 0x4u);  // 0018E29E mov eax, [esp+0x04]
    W8(c.eax, uint8_t(0x1u));  // 0018E2A2 mov byte ptr [eax], 0x01
    return Ret(c);  // 0018E2A5 ret
}

// ScrNative_IsNotType: script code: the result flag set false when the object is missing or of the type 0xec070be6, true otherwise
void ScrNative_IsNotType(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x8u);  // 00198BA0 mov eax, [esp+0x08]
    // test eax, eax
    if (c.eax != 0) {  // 00198BA6 jz 0x00198BD7
        // cmp eax, 0xFFFFFFFF
        if (c.eax == 0xFFFFFFFFu) {  // 00198BAB jz 0x00198BD7
            c.eax = 0u;  // 00198BD7 xor eax, eax
            flags_a = c.eax;  // 00198BD9 test eax, eax
            c.eax = R32(c.esp + 0x4u);  // 00198BDB mov eax, [esp+0x04]
            SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 00198BDF setnz cl
            W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198BE2 mov [eax], cl
            return Ret(c);  // 00198BE4 ret
        }
        Push(c, 0xEC070BE6u);  // 00198BAD push 0xEC070BE6
        Push(c, c.eax);  // 00198BB2 push eax
        CallAt(c, R32(0x922960u), 0x00198BB9);  // 00198BB3 call [0x00922960]
        c.ecx = R32(0x922EC0u);  // 00198BB9 mov ecx, [0x00922EC0]
        c.esp = c.esp + 0x8u;  // 00198BBF add esp, 0x08
        // cmp eax, ecx
        if (c.eax == c.ecx) {  // 00198BC4 jz 0x00198BD7
            c.eax = 0u;  // 00198BD7 xor eax, eax
            flags_a = c.eax;  // 00198BD9 test eax, eax
            c.eax = R32(c.esp + 0x4u);  // 00198BDB mov eax, [esp+0x04]
            SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 00198BDF setnz cl
            W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198BE2 mov [eax], cl
            return Ret(c);  // 00198BE4 ret
        }
        c.eax = 0x1u;  // 00198BC6 mov eax, 0x01
        flags_a = c.eax;  // 00198BCB test eax, eax
        c.eax = R32(c.esp + 0x4u);  // 00198BCD mov eax, [esp+0x04]
        SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 00198BD1 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198BD4 mov [eax], cl
        return Ret(c);  // 00198BD6 ret
    }
    c.eax = 0u;  // 00198BD7 xor eax, eax
    flags_a = c.eax;  // 00198BD9 test eax, eax
    c.eax = R32(c.esp + 0x4u);  // 00198BDB mov eax, [esp+0x04]
    SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 00198BDF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198BE2 mov [eax], cl
    return Ret(c);  // 00198BE4 ret
}

// ScrNative_HasFlag80044F23: script code: the result flag set from the object's flag 0x80044f23
void ScrNative_HasFlag80044F23(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x8u);  // 00198F00 mov eax, [esp+0x08]
    // cmp eax, 0xFFFFFFFF
    if (c.eax != 0xFFFFFFFFu) {  // 00198F07 jz 0x00198F35
        Push(c, 0x80044F23u);  // 00198F09 push 0x80044F23
        Push(c, c.eax);  // 00198F0E push eax
        c.eax = c.esp + 0x10u;  // 00198F0F lea eax, [esp+0x10]
        Push(c, c.eax);  // 00198F13 push eax
        CallAt(c, R32(0x922990u), 0x00198F1A);  // 00198F14 call [0x00922990]
        c.ecx = R32(c.eax);  // 00198F1A mov ecx, [eax]
        c.esp = c.esp + 0xCu;  // 00198F1C add esp, 0x0C
        // cmp ecx, 0xFFFFFFFF
        if (c.ecx == 0xFFFFFFFFu) {  // 00198F22 jz 0x00198F35
            c.eax = 0u;  // 00198F35 xor eax, eax
            flags_a = c.eax;  // 00198F37 test eax, eax
            c.eax = R32(c.esp + 0x4u);  // 00198F39 mov eax, [esp+0x04]
            SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 00198F3D setnz cl
            W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198F40 mov [eax], cl
            return Ret(c);  // 00198F42 ret
        }
        c.eax = 0x1u;  // 00198F24 mov eax, 0x01
        flags_a = c.eax;  // 00198F29 test eax, eax
        c.eax = R32(c.esp + 0x4u);  // 00198F2B mov eax, [esp+0x04]
        SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 00198F2F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198F32 mov [eax], cl
        return Ret(c);  // 00198F34 ret
    }
    c.eax = 0u;  // 00198F35 xor eax, eax
    flags_a = c.eax;  // 00198F37 test eax, eax
    c.eax = R32(c.esp + 0x4u);  // 00198F39 mov eax, [esp+0x04]
    SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 00198F3D setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198F40 mov [eax], cl
    return Ret(c);  // 00198F42 ret
}

// ScrNative_ResetCounters: script code: when the object is idle, its counter fields reset and it is put back on the list at +0x98
void ScrNative_ResetCounters(X86Context& c) {
    Push(c, c.esi);  // 0019E050 push esi
    Push(c, c.edi);  // 0019E051 push edi
    c.edi = R32(c.esp + 0xCu);  // 0019E052 mov edi, [esp+0x0C]
    Push(c, c.ecx);  // 0019E056 push ecx
    c.eax = c.esp;  // 0019E057 mov eax, esp
    W32(c.eax, c.edi);  // 0019E059 mov [eax], edi
    c.eax = c.esp + 0x10u;  // 0019E05B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0019E05F push eax
    CallAt(c, 0x0018FAB0, 0x0019E065);  // 0019E060 call 0x0018FAB0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0019E065 mov al, [eax]
    c.esp = c.esp + 0x8u;  // 0019E067 add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) == 0) {  // 0019E06C jnz 0x0019E11C
        Push(c, c.edi);  // 0019E072 push edi
        CallAt(c, 0x0011DB20, 0x0019E078);  // 0019E073 call 0x0011DB20
        c.esi = c.eax;  // 0019E078 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0019E07A add esp, 0x04
        // test esi, esi
        if (c.esi == 0) {  // 0019E07F jnz 0x0019E086
            c.esi = 0x922E94u;  // 0019E081 mov esi, 0x922E94
        }
        Push(c, 0x3375C37u);  // 0019E086 push 0x3375C37
        c.ecx = c.esi;  // 0019E08B mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0019E092);  // 0019E08D call 0x0011DB70
        // test eax, eax
        if (c.eax == 0) {  // 0019E094 jnz 0x0019E0A8
            c.eax = R32(0x922EC0u);  // 0019E096 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0019E09B push eax
            Push(c, 0x3375C37u);  // 0019E09C push 0x3375C37
            c.ecx = c.esi;  // 0019E0A1 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0019E0A8);  // 0019E0A3 call 0x0011EA10
        }
        W32(c.eax, 0x0u);  // 0019E0A8 mov dword ptr [eax], 0x00
        c.ecx = R32(0x922EFCu);  // 0019E0AE mov ecx, [0x00922EFC]
        c.ecx = c.ecx + 0x98u;  // 0019E0B4 add ecx, 0x98
        Push(c, c.ecx);  // 0019E0BA push ecx
        Push(c, c.edi);  // 0019E0BB push edi
        CallAt(c, 0x0011DB20, 0x0019E0C1);  // 0019E0BC call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019E0C1 add esp, 0x04
        // test eax, eax
        if (c.eax == 0) {  // 0019E0C6 jnz 0x0019E0CD
            c.eax = 0x922E94u;  // 0019E0C8 mov eax, 0x922E94
        }
        Push(c, 0xF8CB7452u);  // 0019E0CD push 0xF8CB7452
        c.ecx = c.eax;  // 0019E0D2 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x0019E0D9);  // 0019E0D4 call 0x00458DA0
        c.ecx = c.eax;  // 0019E0D9 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0019E0E0);  // 0019E0DB call 0x0011D600
        Push(c, c.edi);  // 0019E0E0 push edi
        CallAt(c, 0x0011DB20, 0x0019E0E6);  // 0019E0E1 call 0x0011DB20
        c.esi = c.eax;  // 0019E0E6 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0019E0E8 add esp, 0x04
        // test esi, esi
        if (c.esi == 0) {  // 0019E0ED jnz 0x0019E0F4
            c.esi = 0x922E94u;  // 0019E0EF mov esi, 0x922E94
        }
        Push(c, 0x257ACBA4u);  // 0019E0F4 push 0x257ACBA4
        c.ecx = c.esi;  // 0019E0F9 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0019E100);  // 0019E0FB call 0x0011DB70
        // test eax, eax
        if (c.eax == 0) {  // 0019E102 jnz 0x0019E116
            c.eax = R32(0x922EC0u);  // 0019E104 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0019E109 push eax
            Push(c, 0x257ACBA4u);  // 0019E10A push 0x257ACBA4
            c.ecx = c.esi;  // 0019E10F mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0019E116);  // 0019E111 call 0x0011EA10
        }
        W32(c.eax, 0x0u);  // 0019E116 mov dword ptr [eax], 0x00
    }
    c.edi = Pop(c);  // 0019E11C pop edi
    c.esi = Pop(c);  // 0019E11D pop esi
    return Ret(c);  // 0019E11E ret
}

// ScrNative_TestField2861269A: script code: the result flag set from the field 0x2861269a of the object, when 0x195230 allows it
void ScrNative_TestField2861269A(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.esi);  // 001A1600 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A1601 mov esi, [esp+0x0C]
    Push(c, c.ecx);  // 001A1605 push ecx
    c.eax = c.esp;  // 001A1606 mov eax, esp
    W32(c.eax, c.esi);  // 001A1608 mov [eax], esi
    c.eax = c.esp + 0x10u;  // 001A160A lea eax, [esp+0x10]
    Push(c, c.eax);  // 001A160E push eax
    CallAt(c, 0x00195230, 0x001A1614);  // 001A160F call 0x00195230
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001A1614 mov cl, [eax]
    c.esp = c.esp + 0x8u;  // 001A1616 add esp, 0x08
    // test cl, cl
    if (int8_t(((c.ecx & 0xFF) & (c.ecx & 0xFF))) != 0) {  // 001A161B jz 0x001A1667
        Push(c, c.esi);  // 001A161D push esi
        CallAt(c, 0x0011DB20, 0x001A1623);  // 001A161E call 0x0011DB20
        c.esi = c.eax;  // 001A1623 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001A1625 add esp, 0x04
        // test esi, esi
        if (c.esi == 0) {  // 001A162A jnz 0x001A1631
            c.esi = 0x922E94u;  // 001A162C mov esi, 0x922E94
        }
        Push(c, 0x2861269Au);  // 001A1631 push 0x2861269A
        c.ecx = c.esi;  // 001A1636 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001A163D);  // 001A1638 call 0x0011DB70
        // test eax, eax
        if (c.eax == 0) {  // 001A163F jnz 0x001A1653
            c.eax = R32(0x922EC0u);  // 001A1641 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001A1646 push eax
            Push(c, 0x2861269Au);  // 001A1647 push 0x2861269A
            c.ecx = c.esi;  // 001A164C mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001A1653);  // 001A164E call 0x0011EA10
        }
        // cmp dword ptr [eax], 0x00
        if (R32(c.eax) != 0x0u) {  // 001A1656 jnz 0x001A1667
            c.eax = 0x1u;  // 001A1667 mov eax, 0x01
            flags_a = c.eax;  // 001A166C test eax, eax
            c.eax = R32(c.esp + 0x8u);  // 001A166E mov eax, [esp+0x08]
            SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 001A1672 setnz cl
            W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A1675 mov [eax], cl
            c.esi = Pop(c);  // 001A1677 pop esi
            return Ret(c);  // 001A1678 ret
        }
        c.eax = 0u;  // 001A1658 xor eax, eax
        flags_a = c.eax;  // 001A165A test eax, eax
        c.eax = R32(c.esp + 0x8u);  // 001A165C mov eax, [esp+0x08]
        SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 001A1660 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A1663 mov [eax], cl
        c.esi = Pop(c);  // 001A1665 pop esi
        return Ret(c);  // 001A1666 ret
    }
    c.eax = 0x1u;  // 001A1667 mov eax, 0x01
    flags_a = c.eax;  // 001A166C test eax, eax
    c.eax = R32(c.esp + 0x8u);  // 001A166E mov eax, [esp+0x08]
    SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 001A1672 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A1675 mov [eax], cl
    c.esi = Pop(c);  // 001A1677 pop esi
    return Ret(c);  // 001A1678 ret
}

// ScrNative_DistanceToTarget: script code: the vector from the object's origin to the target, its length set as the result
void ScrNative_DistanceToTarget(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 001A18C0 sub esp, 0x30
    Push(c, c.esi);  // 001A18C3 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 001A18C4 mov esi, [esp+0x3C]
    Push(c, c.ecx);  // 001A18C8 push ecx
    c.eax = c.esp;  // 001A18C9 mov eax, esp
    W32(c.eax, c.esi);  // 001A18CB mov [eax], esi
    c.eax = c.esp + 0x20u;  // 001A18CD lea eax, [esp+0x20]
    Push(c, c.eax);  // 001A18D1 push eax
    CallAt(c, 0x001A1680, 0x001A18D7);  // 001A18D2 call 0x001A1680
    LoadSS(c, 0, R32(0x922EB8u));  // 001A18D7 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x30u;  // 001A18DF lea ecx, [esp+0x30]
    Push(c, c.esi);  // 001A18E3 push esi
    Push(c, c.ecx);  // 001A18E4 push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001A18E5 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001A18EB movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001A18F1 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922B20u), 0x001A18FD);  // 001A18F7 call [0x00922B20]
    c.edx = R32(c.eax);  // 001A18FD mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 001A18FF mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001A1902 movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x20u, c.edx);  // 001A1908 mov [esp+0x20], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 001A190C subss xmm0, [esp+0x20]
    c.edx = R32(c.eax + 0x8u);  // 001A1912 mov edx, [eax+0x08]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001A1915 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 001A191B movss xmm0, dword ptr [esp+0x30]
    W32(c.esp + 0x24u, c.ecx);  // 001A1921 mov [esp+0x24], ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 001A1925 subss xmm0, [esp+0x24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001A192B movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 001A1931 movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x28u, c.edx);  // 001A1937 mov [esp+0x28], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 001A193B subss xmm0, [esp+0x28]
    c.eax = c.esp + 0x14u;  // 001A1941 lea eax, [esp+0x14]
    Push(c, c.eax);  // 001A1945 push eax
    c.ecx = c.esp + 0x24u;  // 001A1946 lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001A194A movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 001A1950 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 001A1958 push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001A1959 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001A195F movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 001A1965 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922284u), 0x001A1971);  // 001A196B call [0x00922284]
    c.eax = R32(c.esp + 0x2Cu);  // 001A1971 mov eax, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 001A1975 mov edx, [esp+0x28]
    c.ecx = R32(c.esp + 0x30u);  // 001A1979 mov ecx, [esp+0x30]
    W32(c.esp + 0x38u, c.eax);  // 001A197D mov [esp+0x38], eax
    c.eax = R32(c.esp + 0x50u);  // 001A1981 mov eax, [esp+0x50]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 001A1985 movss xmm0, dword ptr [esp+0x38]
    c.esp = c.esp + 0x18u;  // 001A198B add esp, 0x18
    W32(c.esp + 0x1Cu, c.edx);  // 001A198E mov [esp+0x1C], edx
    W32(c.esp + 0x24u, c.ecx);  // 001A1992 mov [esp+0x24], ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001A1996 movss [eax], xmm0
    c.esi = Pop(c);  // 001A199A pop esi
    c.esp = c.esp + 0x30u;  // 001A199B add esp, 0x30
    return Ret(c);  // 001A199E ret
}

// ScrNative_ResetTimerField: script code: the object's record 0x12993a44 reset: its time cleared, the current time kept and its string released
void ScrNative_ResetTimerField(X86Context& c) {
    Push(c, c.esi);  // 001ACB60 push esi
    Push(c, c.edi);  // 001ACB61 push edi
    c.edi = R32(c.esp + 0xCu);  // 001ACB62 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 001ACB66 push edi
    CallAt(c, 0x0011DB20, 0x001ACB6C);  // 001ACB67 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001ACB6C add esp, 0x04
    // test eax, eax
    if (c.eax == 0) {  // 001ACB71 jnz 0x001ACB78
        c.eax = 0x922E94u;  // 001ACB73 mov eax, 0x922E94
    }
    Push(c, 0x12993A44u);  // 001ACB78 push 0x12993A44
    c.ecx = c.eax;  // 001ACB7D mov ecx, eax
    CallAt(c, 0x001E4A20, 0x001ACB84);  // 001ACB7F call 0x001E4A20
    W32(c.eax, 0x0u);  // 001ACB84 mov dword ptr [eax], 0x00
    c.esi = R32(0x922EC0u);  // 001ACB8A mov esi, [0x00922EC0]
    Push(c, c.edi);  // 001ACB90 push edi
    CallAt(c, 0x0011DB20, 0x001ACB96);  // 001ACB91 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001ACB96 add esp, 0x04
    // test eax, eax
    if (c.eax == 0) {  // 001ACB9B jnz 0x001ACBA2
        c.eax = 0x922E94u;  // 001ACB9D mov eax, 0x922E94
    }
    Push(c, 0x12993A44u);  // 001ACBA2 push 0x12993A44
    c.ecx = c.eax;  // 001ACBA7 mov ecx, eax
    CallAt(c, 0x001E4A20, 0x001ACBAE);  // 001ACBA9 call 0x001E4A20
    Push(c, c.edi);  // 001ACBAE push edi
    W32(c.eax + 0x1Cu, c.esi);  // 001ACBAF mov [eax+0x1C], esi
    CallAt(c, 0x0011DB20, 0x001ACBB7);  // 001ACBB2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001ACBB7 add esp, 0x04
    // test eax, eax
    if (c.eax == 0) {  // 001ACBBC jnz 0x001ACBC3
        c.eax = 0x922E94u;  // 001ACBBE mov eax, 0x922E94
    }
    Push(c, 0x12993A44u);  // 001ACBC3 push 0x12993A44
    c.ecx = c.eax;  // 001ACBC8 mov ecx, eax
    CallAt(c, 0x001E4A20, 0x001ACBCF);  // 001ACBCA call 0x001E4A20
    c.esi = c.eax;  // 001ACBCF mov esi, eax
    c.ecx = R32(c.esi + 0x20u);  // 001ACBD1 mov ecx, [esi+0x20]
    c.esi = c.esi + 0x20u;  // 001ACBD4 add esi, 0x20
    // test ecx, ecx
    if (c.ecx != 0) {  // 001ACBD9 jz 0x001ACBE6
        CallAt(c, 0x0011D5B0, 0x001ACBE0);  // 001ACBDB call 0x0011D5B0
        W32(c.esi, 0x0u);  // 001ACBE0 mov dword ptr [esi], 0x00
    }
    c.esi = R32(0x922EC0u);  // 001ACBE6 mov esi, [0x00922EC0]
    Push(c, c.edi);  // 001ACBEC push edi
    CallAt(c, 0x0011DB20, 0x001ACBF2);  // 001ACBED call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001ACBF2 add esp, 0x04
    // test eax, eax
    if (c.eax == 0) {  // 001ACBF7 jnz 0x001ACBFE
        c.eax = 0x922E94u;  // 001ACBF9 mov eax, 0x922E94
    }
    Push(c, 0x12993A44u);  // 001ACBFE push 0x12993A44
    c.ecx = c.eax;  // 001ACC03 mov ecx, eax
    CallAt(c, 0x001E4A20, 0x001ACC0A);  // 001ACC05 call 0x001E4A20
    c.edi = Pop(c);  // 001ACC0A pop edi
    W32(c.eax + 0x24u, c.esi);  // 001ACC0B mov [eax+0x24], esi
    c.esi = Pop(c);  // 001ACC0E pop esi
    return Ret(c);  // 001ACC0F ret
}

// ScrNative_UpdateCounter1DE0C645: script code: the counter field 0x1de0c645 of the object read and updated
void ScrNative_UpdateCounter1DE0C645(X86Context& c) {
    Push(c, c.ebx);  // 001B4DA0 push ebx
    Push(c, c.esi);  // 001B4DA1 push esi
    Push(c, c.edi);  // 001B4DA2 push edi
    c.edi = R32(c.esp + 0x10u);  // 001B4DA3 mov edi, [esp+0x10]
    Push(c, c.edi);  // 001B4DA7 push edi
    CallAt(c, R32(0x9224E0u), 0x001B4DAE);  // 001B4DA8 call [0x009224E0]
    Push(c, c.edi);  // 001B4DAE push edi
    CallAt(c, 0x0011DB20, 0x001B4DB4);  // 001B4DAF call 0x0011DB20
    c.esi = c.eax;  // 001B4DB4 mov esi, eax
    c.esp = c.esp + 0x8u;  // 001B4DB6 add esp, 0x08
    // test esi, esi
    if (c.esi == 0) {  // 001B4DBB jnz 0x001B4DC2
        c.esi = 0x922E94u;  // 001B4DBD mov esi, 0x922E94
    }
    Push(c, 0x1DE0C645u);  // 001B4DC2 push 0x1DE0C645
    c.ecx = c.esi;  // 001B4DC7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B4DCE);  // 001B4DC9 call 0x0011DB70
    // test eax, eax
    if (c.eax == 0) {  // 001B4DD0 jnz 0x001B4DE4
        c.eax = R32(0x922EB4u);  // 001B4DD2 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B4DD7 push eax
        Push(c, 0x1DE0C645u);  // 001B4DD8 push 0x1DE0C645
        c.ecx = c.esi;  // 001B4DDD mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B4DE4);  // 001B4DDF call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 001B4DE4 mov ebx, [eax]
    // cmp ebx, [0x00922EB4]
    if (c.ebx != R32(0x922EB4u)) {  // 001B4DEC jz 0x001B4E38
        Push(c, c.edi);  // 001B4DEE push edi
        CallAt(c, 0x0011DB20, 0x001B4DF4);  // 001B4DEF call 0x0011DB20
        c.esi = c.eax;  // 001B4DF4 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001B4DF6 add esp, 0x04
        // test esi, esi
        if (c.esi == 0) {  // 001B4DFB jnz 0x001B4E02
            c.esi = 0x922E94u;  // 001B4DFD mov esi, 0x922E94
        }
        Push(c, 0x1DE0C645u);  // 001B4E02 push 0x1DE0C645
        c.ecx = c.esi;  // 001B4E07 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001B4E0E);  // 001B4E09 call 0x0011DB70
        // test eax, eax
        if (c.eax == 0) {  // 001B4E10 jnz 0x001B4E24
            c.eax = R32(0x922EB4u);  // 001B4E12 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 001B4E17 push eax
            Push(c, 0x1DE0C645u);  // 001B4E18 push 0x1DE0C645
            c.ecx = c.esi;  // 001B4E1D mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001B4E24);  // 001B4E1F call 0x0011EA10
        }
        Push(c, c.ebx);  // 001B4E24 push ebx
        W32(c.eax, 0x36B1A5u);  // 001B4E25 mov dword ptr [eax], 0x36B1A5
        Push(c, c.ecx);  // 001B4E2B push ecx
        c.eax = c.esp;  // 001B4E2C mov eax, esp
        W32(c.eax, c.edi);  // 001B4E2E mov [eax], edi
        CallAt(c, 0x001AD3F0, 0x001B4E35);  // 001B4E30 call 0x001AD3F0
        c.esp = c.esp + 0x8u;  // 001B4E35 add esp, 0x08
    }
    c.edi = Pop(c);  // 001B4E38 pop edi
    c.esi = Pop(c);  // 001B4E39 pop esi
    c.ebx = Pop(c);  // 001B4E3A pop ebx
    return Ret(c);  // 001B4E3B ret
}

// ScrNative_SetPlayerCallbacks: script code: nine callbacks put in the level object's table (+0x168..+0x188)
void ScrNative_SetPlayerCallbacks(X86Context& c) {
    c.eax = R32(0x922EFCu);  // 001DAB60 mov eax, [0x00922EFC]
    W32(c.eax + 0x168u, 0x1C8920u);  // 001DAB65 mov dword ptr [eax+0x168], 0x1C8920
    c.ecx = R32(0x922EFCu);  // 001DAB6F mov ecx, [0x00922EFC]
    W32(c.ecx + 0x16Cu, 0x1C8AD0u);  // 001DAB75 mov dword ptr [ecx+0x16C], 0x1C8AD0
    c.edx = R32(0x922EFCu);  // 001DAB7F mov edx, [0x00922EFC]
    W32(c.edx + 0x170u, 0x1C8C40u);  // 001DAB85 mov dword ptr [edx+0x170], 0x1C8C40
    c.eax = R32(0x922EFCu);  // 001DAB8F mov eax, [0x00922EFC]
    W32(c.eax + 0x174u, 0x1C8DB0u);  // 001DAB94 mov dword ptr [eax+0x174], 0x1C8DB0
    c.ecx = R32(0x922EFCu);  // 001DAB9E mov ecx, [0x00922EFC]
    W32(c.ecx + 0x178u, 0x1C8F50u);  // 001DABA4 mov dword ptr [ecx+0x178], 0x1C8F50
    c.edx = R32(0x922EFCu);  // 001DABAE mov edx, [0x00922EFC]
    W32(c.edx + 0x17Cu, 0x1C90C0u);  // 001DABB4 mov dword ptr [edx+0x17C], 0x1C90C0
    c.eax = R32(0x922EFCu);  // 001DABBE mov eax, [0x00922EFC]
    W32(c.eax + 0x180u, 0x1C9210u);  // 001DABC3 mov dword ptr [eax+0x180], 0x1C9210
    c.ecx = R32(0x922EFCu);  // 001DABCD mov ecx, [0x00922EFC]
    W32(c.ecx + 0x184u, 0x1CEDF0u);  // 001DABD3 mov dword ptr [ecx+0x184], 0x1CEDF0
    c.edx = R32(0x922EFCu);  // 001DABDD mov edx, [0x00922EFC]
    W32(c.edx + 0x188u, 0x1CEE10u);  // 001DABE3 mov dword ptr [edx+0x188], 0x1CEE10
    return Ret(c);  // 001DABED ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(00120220) { ScrNative_DirectionToTarget(ctx); }
DECOMP_FUNC(00121ED0) { ScrNative_RegisterSoundAliases(ctx); }
DECOMP_FUNC(00123FC0) { ScrNative_FieldSwitch3A(ctx); }
DECOMP_FUNC(00124030) { ScrNative_FieldSwitch3B(ctx); }
DECOMP_FUNC(00124960) { ScrNative_FieldSwitch2A(ctx); }
DECOMP_FUNC(001249B0) { ScrNative_FieldSwitch2B(ctx); }
DECOMP_FUNC(00124A30) { ScrNative_FieldSwitch3C(ctx); }
DECOMP_FUNC(00124BD0) { ScrNative_BothTrue(ctx); }
DECOMP_FUNC(0012A500) { ScrNative_GetVecField6FF72745(ctx); }
DECOMP_FUNC(0012BCF0) { ScrNative_GetVecFieldE2E8D8A5(ctx); }
DECOMP_FUNC(0012D8B0) { ScrNative_GetField2F68C7A5(ctx); }
DECOMP_FUNC(00133FC0) { ScrNative_CallWithString3EB0(ctx); }
DECOMP_FUNC(00134100) { ScrNative_CallWithString4010(ctx); }
DECOMP_FUNC(001522E0) { ScrNative_Call4AAA0Empty(ctx); }
DECOMP_FUNC(00152550) { ScrNative_StartDelayedThread(ctx); }
DECOMP_FUNC(001665C0) { ScrNative_Call653B0(ctx); }
DECOMP_FUNC(0017A370) { ScrThunk_Call3(ctx); }
DECOMP_FUNC(0017A620) { ScrThunk_Call9(ctx); }
DECOMP_FUNC(0017A6D0) { ScrThunk_CallStringVec(ctx); }
DECOMP_FUNC(0017A840) { ScrThunk_Call7(ctx); }
DECOMP_FUNC(0017B760) { ScrThread_DeletingDtor(ctx); }
DECOMP_FUNC(0017DD80) { PtrVector_Reserve(ctx); }
DECOMP_FUNC(0017DDD0) { PtrVector_Resize(ctx); }
DECOMP_FUNC(0017E370) { PtrVector_Resize2(ctx); }
DECOMP_FUNC(00181530) { ScrNative_CallImport225E0(ctx); }
DECOMP_FUNC(00181B10) { ScrNative_ResetPlayerState(ctx); }
DECOMP_FUNC(00182270) { ScrNative_VecScale(ctx); }
DECOMP_FUNC(00183710) { ScrString_InitUndefined(ctx); }
DECOMP_FUNC(001838C0) { ScrNative_CheckType6730AE8(ctx); }
DECOMP_FUNC(0018B650) { ScrValue_InitFromArg(ctx); }
DECOMP_FUNC(0018E090) { ScrNative_IsInList(ctx); }
DECOMP_FUNC(0018E280) { ScrNative_FlagFromArgs(ctx); }
DECOMP_FUNC(00198BA0) { ScrNative_IsNotType(ctx); }
DECOMP_FUNC(00198F00) { ScrNative_HasFlag80044F23(ctx); }
DECOMP_FUNC(0019E050) { ScrNative_ResetCounters(ctx); }
DECOMP_FUNC(001A1600) { ScrNative_TestField2861269A(ctx); }
DECOMP_FUNC(001A18C0) { ScrNative_DistanceToTarget(ctx); }
DECOMP_FUNC(001ACB60) { ScrNative_ResetTimerField(ctx); }
DECOMP_FUNC(001B4DA0) { ScrNative_UpdateCounter1DE0C645(ctx); }
DECOMP_FUNC(001DAB60) { ScrNative_SetPlayerCallbacks(ctx); }

// ---- from scr_regs.cpp ----
// Script-side helpers written register for register: field getters that hand a team's, a class's or a state's name
// to a script string, a free name slot filled with a name's hash, the script entity pool's allocation, a signed
// name hash, an anim tree lookup by name, the scripted entities' handle tests (an entity's script object, its
// sentient, its vehicle), the notify waits' checks and their list walks, a script string's field index, the game type
// and weapon name getters, small calls with a global in a register, a level sound alias, a string table lookup, a
// wait's constructor, the script threads' creation and the scripted anim calls.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them, pushes land where
// the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {

uint32_t Raw_scr_regs(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

uint32_t R32_scr_regs(uint32_t a) { return kernel::R32(a); }
void W32_scr_regs(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8_scr_regs(uint32_t a) { return kernel::G<uint8_t>(a); }
uint32_t SetLow(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }
constexpr uint32_t kScrStringSet = 0x0011D600;   // a script string set from a text holder (ecx the string; popped)
constexpr uint32_t kScrStringSetText = 0x0011DD20;  // a script string set from a text (ecx the string; popped)
constexpr uint32_t kPoolAlloc = 0x00044850;      // a block from a pool (ecx the pool; size, flags; popped)

// ScrEnt_Alloc (size): a block from the script entities' pool (0x947700)
void ScrEnt_Alloc(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_regs(esp0 + 4);
    c.ecx = R32_scr_regs(0x00947700);
    Raw_scr_regs(kPoolAlloc, {c.eax, 0}, 0x002F5432);
}

// String_HashNoCaseSigned (text): rotate-left-5 xor hash with the characters taken signed, upper case folded by the
// C library's isupper/tolower
void String_HashNoCaseSigned(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    W32_scr_regs(esp0 - 4, c.esi);
    c.esi = R32_scr_regs(esp0 + 4);
    c.eax = SetLow(c.eax, R8_scr_regs(c.esi));
    W32_scr_regs(esp0 - 8, c.edi);
    c.edi = 0;
    c.esp = esp0 - 8;
    if (c.eax & 0xFF) {
        do {
            c.eax = uint32_t(int32_t(int8_t(R8_scr_regs(c.esi))));
            Raw_scr_regs(0x001EEF49, {c.eax}, 0x002F5489);
            if (c.eax != 0) {
                c.ecx = uint32_t(int32_t(int8_t(R8_scr_regs(c.esi))));
                Raw_scr_regs(0x001EED48, {c.ecx}, 0x002F5499);
            } else {
                c.eax = SetLow(c.eax, R8_scr_regs(c.esi));
            }
            c.edx = c.edi >> 27;
            c.edi <<= 5;
            c.edx |= c.edi;
            c.eax = uint32_t(int32_t(int8_t(uint8_t(c.eax))));
            c.edx ^= c.eax;
            c.eax = SetLow(c.eax, R8_scr_regs(c.esi + 1));
            c.esi++;
            c.edi = c.edx;
        } while (c.eax & 0xFF);
    }
    c.eax = c.edi;
    c.edi = edi0, c.esi = esi0;
    c.esp = esp0;
}

// Objective_ClearSlot (index holder): a non-negative objective's state word (0x94cc88, 0x7c each) cleared
void Objective_ClearSlot(X86Context& c) {
    c.eax = R32_scr_regs(R32_scr_regs(c.esp + 4));
    if (int32_t(c.eax) < 0) return;
    c.eax *= 0x7C;
    W32_scr_regs(c.eax + 0x0094CC88, 0);
}

// ScrField_SetName (entity, _, value holder): the script string at off set from the holder, and its name index
// (0x292fe0 of the text past its 6-byte header, or of none) stored next to it
void ScrField_SetNameAt(X86Context& c, uint32_t off, uint32_t ret1, uint32_t ret2, uint32_t ret3) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    W32_scr_regs(esp0 - 4, c.esi);
    c.esi = R32_scr_regs(esp0 + 0x0C);
    W32_scr_regs(esp0 - 8, c.edi);
    c.edi = R32_scr_regs(esp0 + 4);
    c.esp = esp0 - 8;
    c.ecx = c.edi + off;
    Raw_scr_regs(kScrStringSet, {c.esi}, ret1);
    c.eax = R32_scr_regs(c.esi);
    if (c.eax != 0) {
        c.edx = c.eax + 6;
        Raw_scr_regs(0x00292FE0, {}, ret2);
    } else {
        c.edx = 0;
        Raw_scr_regs(0x00292FE0, {}, ret3);
    }
    W32_scr_regs(c.edi + off + 4, c.eax);
    c.edi = edi0, c.esi = esi0;
    c.esp = esp0;
}

// ScrField_SetHealth (entity, _, value holder): a value of 0 or less warned about (0x2a93d0 with the entity's number
// +0x224 and its name +0x264); the health and max health (+0x350, +0x354) set when the health is above 0 or the max
// is 0
void ScrField_SetHealth(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    c.eax = R32_scr_regs(esp0 + 0x0C);
    W32_scr_regs(esp0 - 4, c.esi);
    c.esi = R32_scr_regs(esp0 + 4);
    W32_scr_regs(esp0 - 8, c.edi);
    c.esp = esp0 - 8;
    c.edi = R32_scr_regs(c.eax);
    if (int32_t(c.edi) <= 0) {
        c.eax = R32_scr_regs(c.esi + 0x264);
        if (c.eax == 0 || c.eax + 6 == 0) {
            c.eax = 0x00832314;
        } else {
            c.eax = R32_scr_regs(c.esi + 0x264);
            c.eax = c.eax != 0 ? c.eax + 6 : 0;
        }
        c.ecx = R32_scr_regs(c.esi + 0x224);
        Raw_scr_regs(0x002A93D0, {0x008322C8, c.edi, c.ecx, c.eax}, 0x002FB20A);
    }
    c.eax = R32_scr_regs(c.esi + 0x350);
    bool set = int32_t(c.eax) > 0;
    if (!set) {
        c.eax = R32_scr_regs(c.esi + 0x354);
        set = c.eax == 0;
    }
    if (set) {
        W32_scr_regs(c.esi + 0x354, c.edi);
        W32_scr_regs(c.esi + 0x350, c.edi);
    }
    c.edi = edi0, c.esi = esi0;
    c.esp = esp0;
}


// ScrField_GetGameType (_, string): the game type's (0x950b3c) name (0x8d20d0 table) as the string
void ScrField_GetGameType(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_regs(0x00950B3C);
    c.ecx = R32_scr_regs(c.eax * 4 + 0x008D20D0);
    const uint32_t text = c.ecx;
    c.ecx = R32_scr_regs(esp0 + 4);
    Raw_scr_regs(kScrStringSetText, {text}, 0x002F52C6);
}

// ScrList_Call (value): 0x29b620 with the list 0x95f5b4 in esi
void ScrList_Call(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    c.eax = R32_scr_regs(esp0 + 4);
    W32_scr_regs(esp0 - 4, c.esi);
    c.esi = R32_scr_regs(0x0095F5B4);
    c.esp = esp0 - 4;
    Raw_scr_regs(0x0029B620, {c.eax}, 0x002FF3D1);
    c.esi = esi0;
    c.esp = esp0;
}

// Level_ScrCall (value in eax): 0x2cd750 (1) with the level (0x95f4e0) in ebx
void Level_ScrCall(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx;
    c.eax = R32_scr_regs(esp0 + 4);
    W32_scr_regs(esp0 - 4, c.ebx);
    c.ebx = R32_scr_regs(0x0095F4E0);
    c.esp = esp0 - 4;
    Raw_scr_regs(0x002CD750, {1}, 0x00300152);
    c.ebx = ebx0;
    c.esp = esp0;
}

// ScrField_GetWeaponName (string, weapon id): the weapon def (0x95f4d8, 0x95f4d4 the last index) whose id (+4)
// matches; its name (+0x57c) set into the string, or 0x82dfeb when none. The game keeps only the index's low byte,
// so the first def counts as none. Returns the string
void ScrField_GetWeaponName(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    c.ecx = R32_scr_regs(0x0095F4D4);
    W32_scr_regs(esp0 - 4, c.esi);
    c.esi = R32_scr_regs(0x0095F4D8);
    c.eax = 0;
    W32_scr_regs(esp0 - 8, c.edi);
    c.esp = esp0 - 8;
    bool found = false;
    if (int32_t(c.ecx) >= 0) {
        c.edx = R32_scr_regs(esp0 + 8);
        do {
            c.edi = R32_scr_regs(c.esi + c.eax * 4);
            if (c.edx == R32_scr_regs(c.edi + 4)) {
                found = true;
                break;
            }
            c.eax++;
        } while (int32_t(c.eax) <= int32_t(c.ecx));
    }
    if (!found) c.eax = SetLow(c.eax, 0);
    c.eax &= 0xFF;
    if (c.eax == 0) {
        c.esi = R32_scr_regs(esp0 + 4);
        c.ecx = c.esi;
        Raw_scr_regs(0x0011EB50, {0x0082DFEB}, 0x002FBB0E);
    } else {
        c.eax = R32_scr_regs(c.esi + c.eax * 4);
        c.ecx = R32_scr_regs(c.eax + 0x57C);
        c.esi = R32_scr_regs(esp0 + 4);
        const uint32_t text = c.ecx;
        c.ecx = c.esi;
        Raw_scr_regs(0x0011EB50, {text}, 0x002FBB28);
    }
    c.edi = edi0;
    c.eax = c.esi;
    c.esi = esi0;
    c.esp = esp0;
}
}  // namespace
}  // namespace
DECOMP_FUNC(002F5420) {
    decomp::ScrEnt_Alloc(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F5470) {
    decomp::String_HashNoCaseSigned(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F5E40) {
    decomp::Objective_ClearSlot(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FB0E0) {
    decomp::ScrField_SetNameAt(ctx, 0x264, 0x002FB0F6, 0x002FB104, 0x002FB114);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FB120) {
    decomp::ScrField_SetNameAt(ctx, 0x274, 0x002FB136, 0x002FB144, 0x002FB154);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FB1C0) {
    decomp::ScrField_SetHealth(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F52B0) {
    decomp::ScrField_GetGameType(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FF3C0) {
    decomp::ScrList_Call(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00300140) {
    decomp::Level_ScrCall(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002FBAD0) {
    decomp::ScrField_GetWeaponName(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from scr_small.cpp ----
// Small script side helpers: the BRO script function table cleared, the game import slots the script code fills, an
// object's zone check, flags and a word of an entity's +0x23c part set by handle, a script camera shake, and two
// calls passed on with their arguments rearranged.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {
constexpr uint32_t kImport = 0x0095F49C;   // the game import table (pointer)
constexpr uint32_t kZoneStack = 0x0095F638;  // the streaming's zone context: its zones from +0x38

uint32_t R32_scr_small(uint32_t a) { return kernel::R32(a); }
void W32_scr_small(uint32_t a, uint32_t v) { kernel::W32(a, v); }

uint32_t Raw_scr_small(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32_scr_small(c.esp, *--p);
    }
    c.esp -= 4;
    W32_scr_small(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}
}  // namespace

// Obj_ZoneIdle (object): in al, whether the object has a zone (+0x28, -1 none) that is loaded (the zone context's
// +0x38 list) with nothing at its +0xdc; the rest of eax and ecx as the game leaves them
void Obj_ZoneIdle(X86Context& c) {
    c.eax = R32_scr_small(c.esp + 4);
    if (c.eax != 0) {
        c.eax = R32_scr_small(c.eax + 0x28);
        if (c.eax != 0xFFFFFFFFu) {
            c.ecx = R32_scr_small(kZoneStack);
            c.eax = R32_scr_small(c.ecx + c.eax * 4 + 0x38);
            if (c.eax != 0) {
                c.ecx = R32_scr_small(c.eax + 0xDC);
                c.eax = (c.eax & 0xFFFFFF00u) | (c.ecx == 0 ? 1u : 0u);
                return;
            }
        }
    }
    c.eax &= 0xFFFFFF00u;
}

// BroScr_ShakeCamera (scale, seconds, origin, radius): CG_StartShakeCamera (0x27fe10: origin in eax, scale in xmm0;
// the milliseconds, seconds * 1000 + 0.5 truncated, and the radius on the stack)
void BroScr_ShakeCamera(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_scr_small(esp0 + 0x10);
    c.xmm[0].u[0] = R32_scr_small(esp0 + 8);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    c.xmm[0].f[0] = c.xmm[0].f[0] * g(0x0083EB9C);
    c.xmm[0].f[0] = c.xmm[0].f[0] + g(0x0083EB24);
    const uint32_t radius = c.eax;
    c.eax = R32_scr_small(esp0 + 0x0C);
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.xmm[0].u[0] = R32_scr_small(esp0 + 4);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    Raw_scr_small(0x0027FE10, {c.ecx, radius}, 0x0030234F);
}

// BroScr_SetImports: the script code's functions put in the game import table's slots +0x654 ... +0x680
void BroScr_SetImports(X86Context& c) {
    static const uint32_t fns[12] = {0x00302EE0, 0x00303A70, 0x00303A40, 0x00303A10, 0x00302E60, 0x00302D60,
                                     0x003039E0, 0x003039B0, 0x00303980, 0x00302C90, 0x003026C0, 0x00302640};
    uint32_t X86Context::* const regs[3] = {&X86Context::eax, &X86Context::ecx, &X86Context::edx};
    for (uint32_t i = 0; i < 12; i++) {
        c.*regs[i % 3] = R32_scr_small(kImport);
        W32_scr_small(c.*regs[i % 3] + 0x654 + i * 4, fns[i]);
    }
}
}  // namespace
DECOMP_FUNC(002F6130) {
    decomp::Obj_ZoneIdle(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00302320) {
    decomp::BroScr_ShakeCamera(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00303BB0) {
    decomp::BroScr_SetImports(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from scr_small2.cpp ----
// Small script functions, second batch: key tables, entity fields read by the script natives, script arrays, actor
// alertness threads and script call records.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// Scr_NotifyEntityString: an entity's two script fields cleared (import 0x922188) and a thread started on it with the string at 0x922e90 (0x1ada20)
void Scr_NotifyEntityString(X86Context& c) {
    Push(c, c.esi);  // 0011FB90 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011FB91 mov esi, [esp+0x08]
    Push(c, 0x3621F548u);  // 0011FB95 push 0x3621F548
    Push(c, c.esi);  // 0011FB9A push esi
    CallAt(c, R32(0x922188u), 0x0011FBA1);  // 0011FB9B call [0x00922188]
    Push(c, 0x6730AE8u);  // 0011FBA1 push 0x6730AE8
    Push(c, c.esi);  // 0011FBA6 push esi
    CallAt(c, R32(0x922188u), 0x0011FBAD);  // 0011FBA7 call [0x00922188]
    c.esp = c.esp + 0xCu;  // 0011FBAD add esp, 0x0C
    c.ecx = c.esp;  // 0011FBB0 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0011FBB2 mov [esp+0x0C], esp
    Push(c, 0x922E90u);  // 0011FBB6 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0011FBC0);  // 0011FBBB call 0x0011D5E0
    c.eax = R32(c.esp + 0x10u);  // 0011FBC0 mov eax, [esp+0x10]
    Push(c, 0x0u);  // 0011FBC4 push 0x00
    Push(c, c.eax);  // 0011FBC6 push eax
    Push(c, c.ecx);  // 0011FBC7 push ecx
    c.eax = c.esp;  // 0011FBC8 mov eax, esp
    c.ecx = c.esp + 0x18u;  // 0011FBCA lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.esp);  // 0011FBCE mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0011FBD2 push ecx
    W32(c.eax, c.esi);  // 0011FBD3 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x0011FBDA);  // 0011FBD5 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 0011FBDA add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0011FBDD lea ecx, [esp+0x08]
    c.esi = Pop(c);  // 0011FBE1 pop esi
    return Jump(c, 0x0011D640);  // 0011FBE2 jmp 0x0011D640
}

// ScrEnt_GetIntFieldOrDefault: an entity's integer field (0x195230/0x1951f0) or, through the entity table (0x922efc +0x130, 0x18-byte entries), the value at +4 of its entry; 0x36b1a5 when there is none
void ScrEnt_GetIntFieldOrDefault(X86Context& c) {
    Push(c, c.ecx);  // 001A0F70 push ecx
    Push(c, c.esi);  // 001A0F71 push esi
    c.esi = R32(c.esp + 0x10u);  // 001A0F72 mov esi, [esp+0x10]
    Push(c, c.edi);  // 001A0F76 push edi
    Push(c, c.esi);  // 001A0F77 push esi
    CallAt(c, R32(0x922D30u), 0x001A0F7E);  // 001A0F78 call [0x00922D30]
    c.ecx = R32(0x922EB4u);  // 001A0F7E mov ecx, [0x00922EB4]
    c.esp = c.esp + 0x4u;  // 001A0F84 add esp, 0x04
    if (c.eax == c.ecx) goto loc_001A102E;  // 001A0F89 jz 0x001A102E
    Push(c, c.esi);  // 001A0F8F push esi
    CallAt(c, R32(0x922D30u), 0x001A0F96);  // 001A0F90 call [0x00922D30]
    Push(c, c.eax);  // 001A0F96 push eax
    CallAt(c, R32(0x9223E0u), 0x001A0F9D);  // 001A0F97 call [0x009223E0]
    c.edi = c.eax;  // 001A0F9D mov edi, eax
    c.esp = c.esp + 0x4u;  // 001A0F9F add esp, 0x04
    c.eax = c.esp;  // 001A0FA2 mov eax, esp
    W32(c.eax, c.esi);  // 001A0FA4 mov [eax], esi
    c.eax = c.esp + 0xFu;  // 001A0FA6 lea eax, [esp+0x0F]
    Push(c, c.eax);  // 001A0FAA push eax
    CallAt(c, 0x00195230, 0x001A0FB0);  // 001A0FAB call 0x00195230
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001A0FB0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001A0FB2 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001A0FB7 jz 0x001A0FCC
        Push(c, c.ecx);  // 001A0FB9 push ecx
        c.eax = c.esp;  // 001A0FBA mov eax, esp
        W32(c.eax, c.esi);  // 001A0FBC mov [eax], esi
        CallAt(c, 0x001951F0, 0x001A0FC3);  // 001A0FBE call 0x001951F0
        c.ecx = R32(c.eax);  // 001A0FC3 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001A0FC5 add esp, 0x04
        if (c.ecx == 0) goto loc_001A102E;  // 001A0FCA jz 0x001A102E
    }
    if (c.edi == 0x36B1A5u) goto loc_001A102E;  // 001A0FD2 jz 0x001A102E
    Push(c, c.esi);  // 001A0FD4 push esi
    CallAt(c, R32(0x922D30u), 0x001A0FDB);  // 001A0FD5 call [0x00922D30]
    c.esi = R32(0x922EFCu);  // 001A0FDB mov esi, [0x00922EFC]
    c.edx = R32(c.esi + 0x138u);  // 001A0FE1 mov edx, [esi+0x138]
    c.ecx = R32(c.esi + 0x130u);  // 001A0FE7 mov ecx, [esi+0x130]
    c.edx = c.edx + c.edx * 2;  // 001A0FED lea edx, [edx+edx*2]
    c.edx = c.ecx + c.edx * 8;  // 001A0FF0 lea edx, [ecx+edx*8]
    c.esp = c.esp + 0x4u;  // 001A0FF3 add esp, 0x04
    if (c.ecx == c.edx) goto loc_001A100B;  // 001A0FF8 jz 0x001A100B
    c.ebx = c.ebx;  // 001A0FFA lea ebx, [ebx]
loc_001A1000:
    if (R32(c.ecx) == c.eax) goto loc_001A100B;  // 001A1002 jz 0x001A100B
    c.ecx = c.ecx + 0x18u;  // 001A1004 add ecx, 0x18
    if (c.ecx != c.edx) goto loc_001A1000;  // 001A1009 jnz 0x001A1000
loc_001A100B:
    c.eax = R32(c.esi + 0x138u);  // 001A100B mov eax, [esi+0x138]
    c.edx = R32(c.esi + 0x130u);  // 001A1011 mov edx, [esi+0x130]
    c.eax = c.eax + c.eax * 2;  // 001A1017 lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 8;  // 001A101A lea eax, [edx+eax*8]
    if (c.ecx == c.eax) goto loc_001A102E;  // 001A101F jz 0x001A102E
    c.ecx = R32(c.ecx + 0x4u);  // 001A1021 mov ecx, [ecx+0x04]
    c.eax = R32(c.esp + 0x10u);  // 001A1024 mov eax, [esp+0x10]
    W32(c.eax, c.ecx);  // 001A1028 mov [eax], ecx
    c.edi = Pop(c);  // 001A102A pop edi
    c.esi = Pop(c);  // 001A102B pop esi
    c.ecx = Pop(c);  // 001A102C pop ecx
    return Ret(c);  // 001A102D ret
loc_001A102E:
    c.eax = R32(c.esp + 0x10u);  // 001A102E mov eax, [esp+0x10]
    c.edi = Pop(c);  // 001A1032 pop edi
    W32(c.eax, 0x36B1A5u);  // 001A1033 mov dword ptr [eax], 0x36B1A5
    c.esi = Pop(c);  // 001A1039 pop esi
    c.ecx = Pop(c);  // 001A103A pop ecx
    return Ret(c);  // 001A103B ret
}

// ScrEnt_GetTableWord8: the word at +8 of the entity's entry in the table at 0x922efc +0x130 (0x18-byte entries); 0x36b1a5 when there is none
void ScrEnt_GetTableWord8(X86Context& c) {
    Push(c, c.esi);  // 001A1040 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A1041 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A1045 push esi
    CallAt(c, R32(0x922D30u), 0x001A104C);  // 001A1046 call [0x00922D30]
    c.ecx = R32(0x922EB4u);  // 001A104C mov ecx, [0x00922EB4]
    c.esp = c.esp + 0x4u;  // 001A1052 add esp, 0x04
    if (c.eax == c.ecx) goto loc_001A10AC;  // 001A1057 jz 0x001A10AC
    Push(c, c.esi);  // 001A1059 push esi
    CallAt(c, R32(0x922D30u), 0x001A1060);  // 001A105A call [0x00922D30]
    c.esi = R32(0x922EFCu);  // 001A1060 mov esi, [0x00922EFC]
    c.edx = R32(c.esi + 0x138u);  // 001A1066 mov edx, [esi+0x138]
    c.ecx = R32(c.esi + 0x130u);  // 001A106C mov ecx, [esi+0x130]
    c.edx = c.edx + c.edx * 2;  // 001A1072 lea edx, [edx+edx*2]
    c.edx = c.ecx + c.edx * 8;  // 001A1075 lea edx, [ecx+edx*8]
    c.esp = c.esp + 0x4u;  // 001A1078 add esp, 0x04
    if (c.ecx == c.edx) goto loc_001A108B;  // 001A107D jz 0x001A108B
loc_001A1080:
    if (R32(c.ecx) == c.eax) goto loc_001A108B;  // 001A1082 jz 0x001A108B
    c.ecx = c.ecx + 0x18u;  // 001A1084 add ecx, 0x18
    if (c.ecx != c.edx) goto loc_001A1080;  // 001A1089 jnz 0x001A1080
loc_001A108B:
    c.eax = R32(c.esi + 0x138u);  // 001A108B mov eax, [esi+0x138]
    c.edx = R32(c.esi + 0x130u);  // 001A1091 mov edx, [esi+0x130]
    c.eax = c.eax + c.eax * 2;  // 001A1097 lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 8;  // 001A109A lea eax, [edx+eax*8]
    if (c.ecx == c.eax) goto loc_001A10AC;  // 001A109F jz 0x001A10AC
    c.ecx = R32(c.ecx + 0x8u);  // 001A10A1 mov ecx, [ecx+0x08]
    c.eax = R32(c.esp + 0x8u);  // 001A10A4 mov eax, [esp+0x08]
    W32(c.eax, c.ecx);  // 001A10A8 mov [eax], ecx
    c.esi = Pop(c);  // 001A10AA pop esi
    return Ret(c);  // 001A10AB ret
loc_001A10AC:
    c.eax = R32(c.esp + 0x8u);  // 001A10AC mov eax, [esp+0x08]
    W32(c.eax, 0x36B1A5u);  // 001A10B0 mov dword ptr [eax], 0x36B1A5
    c.esi = Pop(c);  // 001A10B6 pop esi
    return Ret(c);  // 001A10B7 ret
}

// ScrEnt_GetTableWord14: the word at +0x14 of the entity's entry in the same table; 0 when there is none
void ScrEnt_GetTableWord14(X86Context& c) {
    Push(c, c.esi);  // 001A11C0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A11C1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A11C5 push esi
    CallAt(c, R32(0x922D30u), 0x001A11CC);  // 001A11C6 call [0x00922D30]
    c.ecx = R32(0x922EB4u);  // 001A11CC mov ecx, [0x00922EB4]
    c.esp = c.esp + 0x4u;  // 001A11D2 add esp, 0x04
    if (c.eax == c.ecx) goto loc_001A122C;  // 001A11D7 jz 0x001A122C
    Push(c, c.esi);  // 001A11D9 push esi
    CallAt(c, R32(0x922D30u), 0x001A11E0);  // 001A11DA call [0x00922D30]
    c.esi = R32(0x922EFCu);  // 001A11E0 mov esi, [0x00922EFC]
    c.edx = R32(c.esi + 0x138u);  // 001A11E6 mov edx, [esi+0x138]
    c.ecx = R32(c.esi + 0x130u);  // 001A11EC mov ecx, [esi+0x130]
    c.edx = c.edx + c.edx * 2;  // 001A11F2 lea edx, [edx+edx*2]
    c.edx = c.ecx + c.edx * 8;  // 001A11F5 lea edx, [ecx+edx*8]
    c.esp = c.esp + 0x4u;  // 001A11F8 add esp, 0x04
    if (c.ecx == c.edx) goto loc_001A120B;  // 001A11FD jz 0x001A120B
loc_001A1200:
    if (R32(c.ecx) == c.eax) goto loc_001A120B;  // 001A1202 jz 0x001A120B
    c.ecx = c.ecx + 0x18u;  // 001A1204 add ecx, 0x18
    if (c.ecx != c.edx) goto loc_001A1200;  // 001A1209 jnz 0x001A1200
loc_001A120B:
    c.eax = R32(c.esi + 0x138u);  // 001A120B mov eax, [esi+0x138]
    c.edx = R32(c.esi + 0x130u);  // 001A1211 mov edx, [esi+0x130]
    c.eax = c.eax + c.eax * 2;  // 001A1217 lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 8;  // 001A121A lea eax, [edx+eax*8]
    if (c.ecx == c.eax) goto loc_001A122C;  // 001A121F jz 0x001A122C
    c.ecx = R32(c.ecx + 0x14u);  // 001A1221 mov ecx, [ecx+0x14]
    c.eax = R32(c.esp + 0x8u);  // 001A1224 mov eax, [esp+0x08]
    W32(c.eax, c.ecx);  // 001A1228 mov [eax], ecx
    c.esi = Pop(c);  // 001A122A pop esi
    return Ret(c);  // 001A122B ret
loc_001A122C:
    c.eax = R32(c.esp + 0x8u);  // 001A122C mov eax, [esp+0x08]
    W32(c.eax, 0x0u);  // 001A1230 mov dword ptr [eax], 0x00
    c.esi = Pop(c);  // 001A1236 pop esi
    return Ret(c);  // 001A1237 ret
}

// Scr_MarkEntityArray: the script array of the current level object (0x922ef8+0xa4) pushed (0x15b50) and walked: each valid entity (import 0x922214) gets its field 0xd66dcf8c (made with 0x922ec0 when missing) set to 1 when it is the one named, else 0; the array grown zeroed (0x15a90) where an index passes its end
void Scr_MarkEntityArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 001E0880 push ecx
    Push(c, c.ebx);  // 001E0881 push ebx
    Push(c, c.ebp);  // 001E0882 push ebp
    Push(c, c.esi);  // 001E0883 push esi
    Push(c, c.edi);  // 001E0884 push edi
    c.eax = c.esp + 0x18u;  // 001E0885 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001E0889 push eax
    c.ecx = c.esp + 0x20u;  // 001E088A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 001E088E push ecx
    c.ecx = R32(0x922EF8u);  // 001E088F mov ecx, [0x00922EF8]
    c.ecx = c.ecx + 0xA4u;  // 001E0895 add ecx, 0xA4
    CallAt(c, 0x001E6C50, 0x001E08A0);  // 001E089B call 0x001E6C50
    c.ecx = c.eax;  // 001E08A0 mov ecx, eax
    CallAt(c, 0x00015B50, 0x001E08A7);  // 001E08A2 call 0x00015B50
    c.ecx = R32(0x922EF8u);  // 001E08A7 mov ecx, [0x00922EF8]
    c.edx = c.esp + 0x1Cu;  // 001E08AD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001E08B1 push edx
    c.ecx = c.ecx + 0xA4u;  // 001E08B2 add ecx, 0xA4
    CallAt(c, 0x001E6C50, 0x001E08BD);  // 001E08B8 call 0x001E6C50
    c.esi = c.eax;  // 001E08BD mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 001E08BF mov eax, [esi+0x08]
    Push(c, c.eax);  // 001E08C2 push eax
    CallAt(c, R32(0x92222Cu), 0x001E08C9);  // 001E08C3 call [0x0092222C]
    W32(c.esp + 0x14u, c.eax);  // 001E08C9 mov [esp+0x14], eax
    c.eax = R32(c.esi + 0x8u);  // 001E08CD mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 001E08D0 add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_001E09D4;  // 001E08D5 jle 0x001E09D4
    c.ebp = 0u;  // 001E08DB xor ebp, ebp
    c.ebx = 0x1u;  // 001E08DD mov ebx, 0x01
loc_001E08E2:
    c.edi = c.ebx - 0x1u;  // 001E08E2 lea edi, [ebx-0x01]
    if (c.edi >= c.eax) {  // 001E08E7 jb 0x001E08F5
        c.eax = c.ebx + 0x3u;  // 001E08E9 lea eax, [ebx+0x03]
        Push(c, c.eax);  // 001E08EC push eax
        Push(c, c.ebx);  // 001E08ED push ebx
        c.ecx = c.esi;  // 001E08EE mov ecx, esi
        CallAt(c, 0x00015A90, 0x001E08F5);  // 001E08F0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001E08F5 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 001E08F7 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 001E08FA add eax, ebp
    Push(c, c.ecx);  // 001E08FC push ecx
    CallAt(c, R32(0x922214u), 0x001E0903);  // 001E08FD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001E0903 add esp, 0x04
    if (c.eax == 0) goto loc_001E09C2;  // 001E0908 jz 0x001E09C2
    c.eax = R32(c.esp + 0x10u);  // 001E090E mov eax, [esp+0x10]
    c.edx = c.ebx - 0x1u;  // 001E0912 lea edx, [ebx-0x01]
    ua = c.eax; ub = c.edx;
    c.eax = R32(c.esi + 0x8u);  // 001E0917 mov eax, [esi+0x08]
    if (ua == ub) {  // 001E091A jnz 0x001E0970
        if (c.edi >= c.eax) {  // 001E091E jb 0x001E092C
            c.eax = c.ebx + 0x3u;  // 001E0920 lea eax, [ebx+0x03]
            Push(c, c.eax);  // 001E0923 push eax
            Push(c, c.ebx);  // 001E0924 push ebx
            c.ecx = c.esi;  // 001E0925 mov ecx, esi
            CallAt(c, 0x00015A90, 0x001E092C);  // 001E0927 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 001E092C mov eax, [esi]
        c.eax = c.eax + c.ebp;  // 001E092E add eax, ebp
        c.eax = R32(c.eax);  // 001E0930 mov eax, [eax]
        Push(c, c.eax);  // 001E0932 push eax
        CallAt(c, 0x0011DB20, 0x001E0938);  // 001E0933 call 0x0011DB20
        c.edi = c.eax;  // 001E0938 mov edi, eax
        c.esp = c.esp + 0x4u;  // 001E093A add esp, 0x04
        if (c.edi == 0) {  // 001E093F jnz 0x001E0946
            c.edi = 0x922E94u;  // 001E0941 mov edi, 0x922E94
        }
        Push(c, 0xD66DCF8Cu);  // 001E0946 push 0xD66DCF8C
        c.ecx = c.edi;  // 001E094B mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001E0952);  // 001E094D call 0x0011DB70
        if (c.eax == 0) {  // 001E0954 jnz 0x001E0968
            c.eax = R32(0x922EC0u);  // 001E0956 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001E095B push eax
            Push(c, 0xD66DCF8Cu);  // 001E095C push 0xD66DCF8C
            c.ecx = c.edi;  // 001E0961 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001E0968);  // 001E0963 call 0x0011EA10
        }
        W32(c.eax, 0x1u);  // 001E0968 mov dword ptr [eax], 0x01
        goto loc_001E09C2;  // 001E096E jmp 0x001E09C2
    }
    if (c.edi >= c.eax) {  // 001E0972 jb 0x001E0980
        c.ecx = c.ebx + 0x3u;  // 001E0974 lea ecx, [ebx+0x03]
        Push(c, c.ecx);  // 001E0977 push ecx
        Push(c, c.ebx);  // 001E0978 push ebx
        c.ecx = c.esi;  // 001E0979 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001E0980);  // 001E097B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001E0980 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 001E0982 add eax, ebp
    c.eax = R32(c.eax);  // 001E0984 mov eax, [eax]
    Push(c, c.eax);  // 001E0986 push eax
    CallAt(c, 0x0011DB20, 0x001E098C);  // 001E0987 call 0x0011DB20
    c.edi = c.eax;  // 001E098C mov edi, eax
    c.esp = c.esp + 0x4u;  // 001E098E add esp, 0x04
    if (c.edi == 0) {  // 001E0993 jnz 0x001E099A
        c.edi = 0x922E94u;  // 001E0995 mov edi, 0x922E94
    }
    Push(c, 0xD66DCF8Cu);  // 001E099A push 0xD66DCF8C
    c.ecx = c.edi;  // 001E099F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001E09A6);  // 001E09A1 call 0x0011DB70
    if (c.eax == 0) {  // 001E09A8 jnz 0x001E09BC
        c.eax = R32(0x922EC0u);  // 001E09AA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001E09AF push eax
        Push(c, 0xD66DCF8Cu);  // 001E09B0 push 0xD66DCF8C
        c.ecx = c.edi;  // 001E09B5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001E09BC);  // 001E09B7 call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 001E09BC mov dword ptr [eax], 0x00
loc_001E09C2:
    c.eax = R32(c.esi + 0x8u);  // 001E09C2 mov eax, [esi+0x08]
    c.ebx = c.ebx + 1u;  // 001E09C5 inc ebx
    c.edx = c.ebx - 0x1u;  // 001E09C6 lea edx, [ebx-0x01]
    c.ebp = c.ebp + 0x4u;  // 001E09C9 add ebp, 0x04
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_001E08E2;  // 001E09CE jl 0x001E08E2
loc_001E09D4:
    c.edi = Pop(c);  // 001E09D4 pop edi
    c.esi = Pop(c);  // 001E09D5 pop esi
    c.ebp = Pop(c);  // 001E09D6 pop ebp
    c.ebx = Pop(c);  // 001E09D7 pop ebx
    c.ecx = Pop(c);  // 001E09D8 pop ecx
    return Ret(c);  // 001E09D9 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(0011FB90) { Scr_NotifyEntityString(ctx); }
DECOMP_FUNC(001A0F70) { ScrEnt_GetIntFieldOrDefault(ctx); }
DECOMP_FUNC(001A1040) { ScrEnt_GetTableWord8(ctx); }
DECOMP_FUNC(001A11C0) { ScrEnt_GetTableWord14(ctx); }
DECOMP_FUNC(001E0880) { Scr_MarkEntityArray(ctx); }

// ---- from sv_cm_small3.cpp ----
// Small server, collision, script, model and sound helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/sv_cm_small3.h).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// GScr_ClearEntFlag4000000 (002B74C0): clears flag 0x4000000 of the handle's entity's +0x2a4.
void GScr_ClearEntFlag4000000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002B74F5;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_002B74F5;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax == 0) goto loc_002B74F5;
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFBFFFFFFu);
loc_002B74F5:
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002B74C0) { decomp::GScr_ClearEntFlag4000000(ctx); }

// ---- from tiny.cpp ----
// Tiny functions the game calls from many places: empty functions, constant results (type ids, the effect actions'
// four-character ids), this returned, single stores, and thunks that jump to another function
// (ScriptString_Release, SndVoice_Free, Com_HashKeyNoCase, FX_StopEffectById).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from); a jump stays a jump (the callee
// returns to the caller).
namespace decomp {
namespace {
using namespace regs;

// TitleMenu_DeletingDtorThunk: the title menu object passed on in eax to 0x314550 (ret 4)
void TitleMenu_DeletingDtorThunk(X86Context& c) {
    c.eax = c.ecx;  // 00012280 mov eax, ecx
    CallAt(c, 0x00314550, 0x00012287);  // 00012282 call 0x00314550
    Ret(c, 0x4);  // 00012287 ret 0x04
}

// Return_This: this (ecx) returned in eax
void Return_This(X86Context& c) {
    c.eax = c.ecx;  // 0001B920 mov eax, ecx
    Ret(c);  // 0001B922 ret
}

// Nop_0001B9A0: an empty function
void Nop_0001B9A0(X86Context& c) {
    Ret(c);  // 0001B9A0 ret
}

// CM_TriMesh_GetType: the collision tri-mesh's type id, 8
void CM_TriMesh_GetType(X86Context& c) {
    c.eax = 0x8u;  // 0001BEE0 mov eax, 0x08
    Ret(c);  // 0001BEE5 ret
}

// CM_Mesh_GetType: the collision mesh's type id, 9
void CM_Mesh_GetType(X86Context& c) {
    c.eax = 0x9u;  // 0001C0F0 mov eax, 0x09
    Ret(c);  // 0001C0F5 ret
}

// LocEntry_GetEmpty: the address of an empty entry (0x933e3c)
void LocEntry_GetEmpty(X86Context& c) {
    c.eax = 0x933E3Cu;  // 0001DB40 mov eax, 0x933E3C
    Ret(c);  // 0001DB45 ret
}

// Return_Zero_0001DB50: 0 in eax
void Return_Zero_0001DB50(X86Context& c) {
    c.eax = 0u;  // 0001DB50 xor eax, eax
    Ret(c);  // 0001DB52 ret
}

// Nop_Ret14: an empty function that pops 0x14 bytes of arguments
void Nop_Ret14(X86Context& c) {
    Ret(c, 0x14);  // 0001DB60 ret 0x14
}

// AnimTreeManager_ReleaseName: the script string at +4 released (a jump to ScriptString_Release)
void AnimTreeManager_ReleaseName(X86Context& c) {
    c.ecx = c.ecx + 0x4u;  // 0001EC00 add ecx, 0x04
    Jump(c, 0x0011D640);  // 0001EC03 jmp 0x0011D640
}

// Nop_00086CE0: an empty function
void Nop_00086CE0(X86Context& c) {
    Ret(c);  // 00086CE0 ret
}

// Nop_Ret0C: an empty function that pops 0xc bytes of arguments
void Nop_Ret0C(X86Context& c) {
    Ret(c, 0xC);  // 000229F0 ret 0x0C
}

// Nop_Ret08: an empty function that pops 8 bytes of arguments
void Nop_Ret08(X86Context& c) {
    Ret(c, 0x8);  // 00022BB0 ret 0x08
}

// Return_True_Ret4: al 1, popping one argument
void Return_True_Ret4(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 000253A0 mov al, 0x01
    Ret(c, 0x4);  // 000253A2 ret 0x04
}

// aps_GetTypeId_A4880: an effect action's four-character type id ('SrcA')
void aps_GetTypeId_A4880(X86Context& c) {
    c.eax = 0x53726341u;  // 000A4880 mov eax, 0x53726341
    Ret(c);  // 000A4885 ret
}

// aps_GetTypeId_A4890: an effect action's four-character type id ('Brst')
void aps_GetTypeId_A4890(X86Context& c) {
    c.eax = 0x42727374u;  // 000A4890 mov eax, 0x42727374
    Ret(c);  // 000A4895 ret
}

// aps_GetTypeId_A48A0: an effect action's four-character type id ('RSpn')
void aps_GetTypeId_A48A0(X86Context& c) {
    c.eax = 0x5253706Eu;  // 000A48A0 mov eax, 0x5253706E
    Ret(c);  // 000A48A5 ret
}

// aps_GetTypeId_A48B0: an effect action's four-character type id ('Life')
void aps_GetTypeId_A48B0(X86Context& c) {
    c.eax = 0x4C696665u;  // 000A48B0 mov eax, 0x4C696665
    Ret(c);  // 000A48B5 ret
}

// aps_GetTypeId_A48C0: an effect action's four-character type id ('AlFd')
void aps_GetTypeId_A48C0(X86Context& c) {
    c.eax = 0x416C4664u;  // 000A48C0 mov eax, 0x416C4664
    Ret(c);  // 000A48C5 ret
}

// aps_GetTypeId_A48D0: an effect action's four-character type id ('AFIO')
void aps_GetTypeId_A48D0(X86Context& c) {
    c.eax = 0x4146494Fu;  // 000A48D0 mov eax, 0x4146494F
    Ret(c);  // 000A48D5 ret
}

// aps_GetTypeId_A48E0: an effect action's four-character type id ('RFIO')
void aps_GetTypeId_A48E0(X86Context& c) {
    c.eax = 0x5246494Fu;  // 000A48E0 mov eax, 0x5246494F
    Ret(c);  // 000A48E5 ret
}

// aps_GetTypeId_A48F0: an effect action's four-character type id ('LnSc')
void aps_GetTypeId_A48F0(X86Context& c) {
    c.eax = 0x4C6E5363u;  // 000A48F0 mov eax, 0x4C6E5363
    Ret(c);  // 000A48F5 ret
}

// aps_GetTypeId_A4910: an effect action's four-character type id ('LScW')
void aps_GetTypeId_A4910(X86Context& c) {
    c.eax = 0x4C536357u;  // 000A4910 mov eax, 0x4C536357
    Ret(c);  // 000A4915 ret
}

// aps_GetTypeId_A4930: an effect action's four-character type id ('LScH')
void aps_GetTypeId_A4930(X86Context& c) {
    c.eax = 0x4C536348u;  // 000A4930 mov eax, 0x4C536348
    Ret(c);  // 000A4935 ret
}

// aps_GetTypeId_A4950: an effect action's four-character type id ('Move')
void aps_GetTypeId_A4950(X86Context& c) {
    c.eax = 0x4D6F7665u;  // 000A4950 mov eax, 0x4D6F7665
    Ret(c);  // 000A4955 ret
}

// aps_GetTypeId_A4960: an effect action's four-character type id ('OMov')
void aps_GetTypeId_A4960(X86Context& c) {
    c.eax = 0x4F4D6F76u;  // 000A4960 mov eax, 0x4F4D6F76
    Ret(c);  // 000A4965 ret
}

// aps_GetTypeId_A49A0: an effect action's four-character type id ('Forc')
void aps_GetTypeId_A49A0(X86Context& c) {
    c.eax = 0x466F7263u;  // 000A49A0 mov eax, 0x466F7263
    Ret(c);  // 000A49A5 ret
}

// aps_GetTypeId_A49B0: an effect action's four-character type id ('ClSh')
void aps_GetTypeId_A49B0(X86Context& c) {
    c.eax = 0x436C5368u;  // 000A49B0 mov eax, 0x436C5368
    Ret(c);  // 000A49B5 ret
}

// aps_GetTypeId_A49C0: an effect action's four-character type id ('VlDr')
void aps_GetTypeId_A49C0(X86Context& c) {
    c.eax = 0x566C4472u;  // 000A49C0 mov eax, 0x566C4472
    Ret(c);  // 000A49C5 ret
}

// aps_GetTypeId_A49D0: an effect action's four-character type id ('AVDr')
void aps_GetTypeId_A49D0(X86Context& c) {
    c.eax = 0x41564472u;  // 000A49D0 mov eax, 0x41564472
    Ret(c);  // 000A49D5 ret
}

// aps_GetTypeId_A4A00: an effect action's four-character type id ('UVFr')
void aps_GetTypeId_A4A00(X86Context& c) {
    c.eax = 0x55564672u;  // 000A4A00 mov eax, 0x55564672
    Ret(c);  // 000A4A05 ret
}

// aps_GetTypeId_A4A10: an effect action's four-character type id ('AngT')
void aps_GetTypeId_A4A10(X86Context& c) {
    c.eax = 0x416E6754u;  // 000A4A10 mov eax, 0x416E6754
    Ret(c);  // 000A4A15 ret
}

// aps_GetTypeId_A4A90: an effect action's four-character type id ('SpAc')
void aps_GetTypeId_A4A90(X86Context& c) {
    c.eax = 0x53704163u;  // 000A4A90 mov eax, 0x53704163
    Ret(c);  // 000A4A95 ret
}

// aps_GetTypeId_A4AB0: an effect action's four-character type id ('Traj')
void aps_GetTypeId_A4AB0(X86Context& c) {
    c.eax = 0x5472616Au;  // 000A4AB0 mov eax, 0x5472616A
    Ret(c);  // 000A4AB5 ret
}

// CM_QuadTree_SetFloat2C: a float argument stored at +0x2c of the object at 0x90a87c
void CM_QuadTree_SetFloat2C(X86Context& c) {
    c.eax = R32(0x90A87Cu);  // 000B4130 mov eax, [0x0090A87C]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000B4135 movss xmm0, dword ptr [esp+0x04]
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);  // 000B413B movss [eax+0x2C], xmm0
    Ret(c);  // 000B4140 ret
}

// CM_QuadTree_SetWord0C: a word argument stored at +0xc of the object at 0x90a87c
void CM_QuadTree_SetWord0C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000B4160 mov eax, [esp+0x04]
    c.ecx = R32(0x90A87Cu);  // 000B4164 mov ecx, [0x0090A87C]
    W32(c.ecx + 0xCu, c.eax);  // 000B416A mov [ecx+0x0C], eax
    Ret(c);  // 000B416D ret
}

// Return_Zero_Ret4: 0 in eax, popping one argument
void Return_Zero_Ret4(X86Context& c) {
    c.eax = 0u;  // 000D2FE0 xor eax, eax
    Ret(c, 0x4);  // 000D2FE2 ret 0x04
}

// Scr_ReleaseName20: the script string at +0x20 released (a jump to ScriptString_Release)
void Scr_ReleaseName20(X86Context& c) {
    c.ecx = c.ecx + 0x20u;  // 0011A850 add ecx, 0x20
    Jump(c, 0x0011D640);  // 0011A853 jmp 0x0011D640
}

// Scr_ObjectDtor: the vtable 0x7f5f9c put back, then a jump to the base destructor 0x11a9b0
void Scr_ObjectDtor(X86Context& c) {
    W32(c.ecx, 0x7F5F9Cu);  // 0011CCA0 mov dword ptr [ecx], 0x7F5F9C
    Jump(c, 0x0011A9B0);  // 0011CCA6 jmp 0x0011A9B0
}

// Nop_0011FF70: an empty function
void Nop_0011FF70(X86Context& c) {
    Ret(c);  // 0011FF70 ret
}

// Nop_00181C80: an empty function
void Nop_00181C80(X86Context& c) {
    Ret(c);  // 00181C80 ret
}

// Return_Zero_001836E0: 0 in eax
void Return_Zero_001836E0(X86Context& c) {
    c.eax = 0u;  // 001836E0 xor eax, eax
    Ret(c);  // 001836E2 ret
}

// Nop_001837F0: an empty function
void Nop_001837F0(X86Context& c) {
    Ret(c);  // 001837F0 ret
}

// Return_True: al 1
void Return_True(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 0018B0E0 mov al, 0x01
    Ret(c);  // 0018B0E2 ret
}

// Return_This_00042E50: this (ecx) returned in eax
void Return_This_00042E50(X86Context& c) {
    c.eax = c.ecx;  // 00042E50 mov eax, ecx
    Ret(c);  // 00042E52 ret
}

// nglAdvanceShaderTime: an empty function
void nglAdvanceShaderTime(X86Context& c) {
    Ret(c);  // 00045690 ret
}

// cdRiver_GetConstants: the address of its constants (0x9020e8)
void cdRiver_GetConstants(X86Context& c) {
    c.eax = 0x9020E8u;  // 0004E920 mov eax, 0x9020E8
    Ret(c);  // 0004E925 ret
}

// cdRiver_GetValue1: the value -0x58
void cdRiver_GetValue1(X86Context& c) {
    c.eax = 0xFFFFFFA8u;  // 0004E960 mov eax, 0xFFFFFFA8
    Ret(c);  // 0004E965 ret
}

// cdRiver_GetValue2: the value -0x5a
void cdRiver_GetValue2(X86Context& c) {
    c.eax = 0xFFFFFFA6u;  // 0004E970 mov eax, 0xFFFFFFA6
    Ret(c);  // 0004E975 ret
}

// nglMaterial_LoadThreeTexturesThunk: nglMaterial_LoadThreeTexturesAndOptional on the argument (ret 4)
void nglMaterial_LoadThreeTexturesThunk(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0004EA90 mov ecx, [esp+0x04]
    CallAt(c, 0x0004EAA0, 0x0004EA99);  // 0004EA94 call 0x0004EAA0
    Ret(c, 0x4);  // 0004EA99 ret 0x04
}

// nglMaterial_ReleaseThreeTexturesThunk: nglMaterial_ReleaseThreeTexturesAndOptional on the argument (ret 4)
void nglMaterial_ReleaseThreeTexturesThunk(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0004EB00 mov ecx, [esp+0x04]
    CallAt(c, 0x0004EB10, 0x0004EB09);  // 0004EB04 call 0x0004EB10
    Ret(c, 0x4);  // 0004EB09 ret 0x04
}

// Com_HashKeyNoCaseThunk: the argument in edx, then a jump to Com_HashKeyNoCase
void Com_HashKeyNoCaseThunk(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 002F5120 mov edx, [esp+0x04]
    Jump(c, 0x00292FE0);  // 002F5124 jmp 0x00292FE0
}

// Nop_002F5130: an empty function
void Nop_002F5130(X86Context& c) {
    Ret(c);  // 002F5130 ret
}

// Nop_002F5190: an empty function
void Nop_002F5190(X86Context& c) {
    Ret(c);  // 002F5190 ret
}

// Nop_002F51A0: an empty function
void Nop_002F51A0(X86Context& c) {
    Ret(c);  // 002F51A0 ret
}

// G_GetLevelTime: level.time (0x98540c)
void G_GetLevelTime(X86Context& c) {
    c.eax = R32(0x98540Cu);  // 002F52D0 mov eax, [0x0098540C]
    Ret(c);  // 002F52D5 ret
}

// HudElem_GetDefaultFloat: the float at 0x8ddaa0 on the x87 stack
void HudElem_GetDefaultFloat(X86Context& c) {
    x87_push(c, double(F(0x008DDAA0)));  // 002F61F0 fld [0x008DDAA0]
    Ret(c);  // 002F61F6 ret
}

// FX_StopEffectByIdThunk: the argument in eax and the effects system (0x95f5b4) in ecx, then a jump to FX_StopEffectById
void FX_StopEffectByIdThunk(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FAEF0 mov eax, [esp+0x04]
    c.ecx = R32(0x95F5B4u);  // 002FAEF4 mov ecx, [0x0095F5B4]
    Jump(c, 0x00296AB0);  // 002FAEFA jmp 0x00296AB0
}

// G_GetSecondClientValue: +0x224 of the second entry of the game globals (0x95f534)
void G_GetSecondClientValue(X86Context& c) {
    c.eax = R32(0x95F534u);  // 002FB290 mov eax, [0x0095F534]
    c.ecx = R32(c.eax + 0x4u);  // 002FB295 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x224u);  // 002FB298 mov eax, [ecx+0x224]
    Ret(c);  // 002FB29E ret
}

// G_GetThirdClientValue: +0x224 of the third entry of the game globals (0x95f534)
void G_GetThirdClientValue(X86Context& c) {
    c.eax = R32(0x95F534u);  // 002FB2A0 mov eax, [0x0095F534]
    c.ecx = R32(c.eax + 0x8u);  // 002FB2A5 mov ecx, [eax+0x08]
    c.eax = R32(c.ecx + 0x224u);  // 002FB2A8 mov eax, [ecx+0x224]
    Ret(c);  // 002FB2AE ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(00012280) { TitleMenu_DeletingDtorThunk(ctx); }
DECOMP_FUNC(0001B920) { Return_This(ctx); }
DECOMP_FUNC(0001B9A0) { Nop_0001B9A0(ctx); }
DECOMP_FUNC(0001BEE0) { CM_TriMesh_GetType(ctx); }
DECOMP_FUNC(0001C0F0) { CM_Mesh_GetType(ctx); }
DECOMP_FUNC(0001DB40) { LocEntry_GetEmpty(ctx); }
DECOMP_FUNC(0001DB50) { Return_Zero_0001DB50(ctx); }
DECOMP_FUNC(0001DB60) { Nop_Ret14(ctx); }
DECOMP_FUNC(0001EC00) { AnimTreeManager_ReleaseName(ctx); }
DECOMP_FUNC(00086CE0) { Nop_00086CE0(ctx); }
DECOMP_FUNC(000229F0) { Nop_Ret0C(ctx); }
DECOMP_FUNC(00022BB0) { Nop_Ret08(ctx); }
DECOMP_FUNC(000253A0) { Return_True_Ret4(ctx); }
DECOMP_FUNC(000A4880) { aps_GetTypeId_A4880(ctx); }
DECOMP_FUNC(000A4890) { aps_GetTypeId_A4890(ctx); }
DECOMP_FUNC(000A48A0) { aps_GetTypeId_A48A0(ctx); }
DECOMP_FUNC(000A48B0) { aps_GetTypeId_A48B0(ctx); }
DECOMP_FUNC(000A48C0) { aps_GetTypeId_A48C0(ctx); }
DECOMP_FUNC(000A48D0) { aps_GetTypeId_A48D0(ctx); }
DECOMP_FUNC(000A48E0) { aps_GetTypeId_A48E0(ctx); }
DECOMP_FUNC(000A48F0) { aps_GetTypeId_A48F0(ctx); }
DECOMP_FUNC(000A4910) { aps_GetTypeId_A4910(ctx); }
DECOMP_FUNC(000A4930) { aps_GetTypeId_A4930(ctx); }
DECOMP_FUNC(000A4950) { aps_GetTypeId_A4950(ctx); }
DECOMP_FUNC(000A4960) { aps_GetTypeId_A4960(ctx); }
DECOMP_FUNC(000A49A0) { aps_GetTypeId_A49A0(ctx); }
DECOMP_FUNC(000A49B0) { aps_GetTypeId_A49B0(ctx); }
DECOMP_FUNC(000A49C0) { aps_GetTypeId_A49C0(ctx); }
DECOMP_FUNC(000A49D0) { aps_GetTypeId_A49D0(ctx); }
DECOMP_FUNC(000A4A00) { aps_GetTypeId_A4A00(ctx); }
DECOMP_FUNC(000A4A10) { aps_GetTypeId_A4A10(ctx); }
DECOMP_FUNC(000A4A90) { aps_GetTypeId_A4A90(ctx); }
DECOMP_FUNC(000A4AB0) { aps_GetTypeId_A4AB0(ctx); }
DECOMP_FUNC(000B4130) { CM_QuadTree_SetFloat2C(ctx); }
DECOMP_FUNC(000B4160) { CM_QuadTree_SetWord0C(ctx); }
DECOMP_FUNC(000D2FE0) { Return_Zero_Ret4(ctx); }
DECOMP_FUNC(0011A850) { Scr_ReleaseName20(ctx); }
DECOMP_FUNC(0011CCA0) { Scr_ObjectDtor(ctx); }
DECOMP_FUNC(0011FF70) { Nop_0011FF70(ctx); }
DECOMP_FUNC(00181C80) { Nop_00181C80(ctx); }
DECOMP_FUNC(001836E0) { Return_Zero_001836E0(ctx); }
DECOMP_FUNC(001837F0) { Nop_001837F0(ctx); }
DECOMP_FUNC(0018B0E0) { Return_True(ctx); }
DECOMP_FUNC(00042E50) { Return_This_00042E50(ctx); }
DECOMP_FUNC(00045690) { nglAdvanceShaderTime(ctx); }
DECOMP_FUNC(0004E920) { cdRiver_GetConstants(ctx); }
DECOMP_FUNC(0004E960) { cdRiver_GetValue1(ctx); }
DECOMP_FUNC(0004E970) { cdRiver_GetValue2(ctx); }
DECOMP_FUNC(0004EA90) { nglMaterial_LoadThreeTexturesThunk(ctx); }
DECOMP_FUNC(0004EB00) { nglMaterial_ReleaseThreeTexturesThunk(ctx); }
DECOMP_FUNC(002F5120) { Com_HashKeyNoCaseThunk(ctx); }
DECOMP_FUNC(002F5130) { Nop_002F5130(ctx); }
DECOMP_FUNC(002F5190) { Nop_002F5190(ctx); }
DECOMP_FUNC(002F51A0) { Nop_002F51A0(ctx); }
DECOMP_FUNC(002F52D0) { G_GetLevelTime(ctx); }
DECOMP_FUNC(002F61F0) { HudElem_GetDefaultFloat(ctx); }
DECOMP_FUNC(002FAEF0) { FX_StopEffectByIdThunk(ctx); }
DECOMP_FUNC(002FB290) { G_GetSecondClientValue(ctx); }
DECOMP_FUNC(002FB2A0) { G_GetThirdClientValue(ctx); }

// ---- from tr_main.cpp ----
// The renderer front end's small functions (the refexport table GetRefAPI fills at 0x0098f220): the scene and frame
// lists cleared, the far cull distance, the world map, entities put on the frame's lists, the stubs this build leaves
// empty, culling against the view and portals, levels of detail, the world's cells, fog, 2D pictures and text, and
// the cached and default lighting, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The frame's back end data (its pointer at 0x008db128) starts with two entity lists, each a count and a list head
// whose first node points back at the head: +0 the count of the scene's entities, +4..+0xc their head (+8 the first
// node, +0xc the last), +0x10 the count of the view model entities, +0x14..+0x1c their head. A reference entity is
// linked through the node 0x80 bytes before it: +0 the next, +4 the previous, +0xec a flag, +0xf0 its cell.
namespace decomp {

// R_SetFogColor: the fog's colour (0x008db10c..0x008db114) from three bytes as integers, each times 1/255
// (0x0083eb30)
void R_SetFogColor(int32_t r, int32_t g8, int32_t b) {
    const float scale = g(0x0083EB30);
    title_global<float>(0x008DB10C) = float(r) * scale;
    title_global<float>(0x008DB110) = float(g8) * scale;
    title_global<float>(0x008DB114) = float(b) * scale;
}
}  // namespace

// R_SetFogColor (r, g, b; cdecl): xmm0 the scale, xmm1 the last colour
DECOMP_FUNC(00238350) {
    using decomp::Arg;
    decomp::R_SetFogColor(int32_t(Arg(ctx, 0)), int32_t(Arg(ctx, 1)), int32_t(Arg(ctx, 2)));
    ctx.xmm[0].u[0] = decomp::title_global<uint32_t>(0x0083EB30);
    ctx.xmm[1].u[0] = decomp::title_global<uint32_t>(0x008DB114);
    decomp::ReturnCdecl(ctx);
}
