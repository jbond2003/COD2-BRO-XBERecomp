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
#include "decomp/regs.h"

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
}  // namespace decomp

// the thread's entity (self) is the first stack argument; ecx is pushed as scratch
DECOMP_FUNC(0014D0A0) { decomp::BroScr_VehicleHealthThink(ctx); }
