// renderer / ngl, agent 1 round 16: the renderer's point projection and unprojection and the animated texture list, drafted by tools/decomp/draft.py and reviewed line by
// line against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// helpers the drafts below use (in the file's anonymous namespace)
// st(i) of the x87 stack
inline double& ST_a1_r16(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a1_r16(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a1_r16(c, 0));
    x87_pop(c);
}
// nglProjectPoint (00062310): (out, point) a world point projected to the screen: the scene's matrices made current (nglUpdateScene), the point through the view and projection (0x90259C + 0x150 rows), divided by w and mapped to the viewport
void nglProjectPoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00062310 push ebp
    c.ebp = c.esp;  // 00062311 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00062313 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x5Cu;  // 00062316 sub esp, 0x5C
    Push(c, c.esi);  // 00062319 push esi
    Push(c, 0x0u);  // 0006231A push 0x00
    CallAt(c, 0x0005FC90, 0x00062321);  // 0006231C call 0x0005FC90
    c.ecx = R32(0x90259Cu);  // 00062321 mov ecx, [0x0090259C]
    c.eax = c.ecx + 0x150u;  // 00062327 lea eax, [ecx+0x150]
    c.edx = c.eax;  // 0006232D mov edx, eax
    c.esi = R32(c.edx);  // 0006232F mov esi, [edx]
    W32(c.esp + 0x14u, c.esi);  // 00062331 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x4u);  // 00062335 mov esi, [edx+0x04]
    W32(c.esp + 0x18u, c.esi);  // 00062338 mov [esp+0x18], esi
    c.esi = R32(c.edx + 0x8u);  // 0006233C mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0006233F mov edx, [edx+0x0C]
    W32(c.esp + 0x20u, c.edx);  // 00062342 mov [esp+0x20], edx
    W32(c.esp + 0x1Cu, c.esi);  // 00062346 mov [esp+0x1C], esi
    c.edx = c.eax + 0x10u;  // 0006234A lea edx, [eax+0x10]
    c.esi = R32(c.edx);  // 0006234D mov esi, [edx]
    W32(c.esp + 0x34u, c.esi);  // 0006234F mov [esp+0x34], esi
    c.esi = R32(c.edx + 0x4u);  // 00062353 mov esi, [edx+0x04]
    W32(c.esp + 0x38u, c.esi);  // 00062356 mov [esp+0x38], esi
    c.esi = R32(c.edx + 0x8u);  // 0006235A mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0006235D mov edx, [edx+0x0C]
    W32(c.esp + 0x40u, c.edx);  // 00062360 mov [esp+0x40], edx
    W32(c.esp + 0x3Cu, c.esi);  // 00062364 mov [esp+0x3C], esi
    c.edx = c.eax + 0x20u;  // 00062368 lea edx, [eax+0x20]
    c.esi = R32(c.edx);  // 0006236B mov esi, [edx]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006236D movaps xmm2, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 00062372 mov [esp+0x44], esi
    c.esi = R32(c.edx + 0x4u);  // 00062376 mov esi, [edx+0x04]
    W32(c.esp + 0x48u, c.esi);  // 00062379 mov [esp+0x48], esi
    c.esi = R32(c.edx + 0x8u);  // 0006237D mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00062380 mov edx, [edx+0x0C]
    W32(c.esp + 0x50u, c.edx);  // 00062383 mov [esp+0x50], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00062387 movaps xmm3, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0006238C add esp, 0x04
    c.eax = c.eax + 0x30u;  // 0006238F add eax, 0x30
    c.edx = R32(c.eax);  // 00062392 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 00062394 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x4u);  // 00062398 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0006239B mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 0006239F mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000623A2 mov eax, [eax+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000623A5 mov [esp+0x28], edx
    c.edx = R32(c.ebp + 0xCu);  // 000623A9 mov edx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000623AC movaps xmm0, [edx]
    c.xmm[1] = c.xmm[0];  // 000623AF movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000623B2 shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000623B6 mulps xmm2, xmm1
    W32(c.esp + 0x2Cu, c.eax);  // 000623B9 mov [esp+0x2C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000623BD movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000623C2 addps xmm1, xmm2
    W32(c.esp + 0x48u, c.esi);  // 000623C5 mov [esp+0x48], esi
    c.xmm[2] = c.xmm[0];  // 000623C9 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000623CC shufps xmm2, xmm0, 0x55
    c.eax = c.ecx + 0x10u;  // 000623D0 lea eax, [ecx+0x10]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000623D3 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000623D6 movaps xmm2, xmm0
    c.edx = c.eax;  // 000623D9 mov edx, eax
    c.esi = R32(c.edx);  // 000623DB mov esi, [edx]
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000623DD shufps xmm2, xmm0, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000623E1 movaps xmm0, [esp+0x40]
    W32(c.esp + 0x40u, c.esi);  // 000623E6 mov [esp+0x40], esi
    c.esi = R32(c.edx + 0x4u);  // 000623EA mov esi, [edx+0x04]
    W32(c.esp + 0x44u, c.esi);  // 000623ED mov [esp+0x44], esi
    c.esi = R32(c.edx + 0x8u);  // 000623F1 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000623F4 mov edx, [edx+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 000623F7 mov [esp+0x4C], edx
    W32(c.esp + 0x48u, c.esi);  // 000623FB mov [esp+0x48], esi
    c.edx = c.eax + 0x10u;  // 000623FF lea edx, [eax+0x10]
    c.esi = R32(c.edx);  // 00062402 mov esi, [edx]
    W32(c.esp + 0x20u, c.esi);  // 00062404 mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 00062408 mov esi, [edx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 0006240B mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 0006240F mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00062412 mov edx, [edx+0x0C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00062415 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00062418 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0006241B addps xmm1, xmm0
    W32(c.esp + 0x2Cu, c.edx);  // 0006241E mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00062422 movaps [esp+0x50], xmm1
    W32(c.esp + 0x28u, c.esi);  // 00062427 mov [esp+0x28], esi
    c.edx = c.eax + 0x20u;  // 0006242B lea edx, [eax+0x20]
    c.esi = R32(c.edx);  // 0006242E mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 00062430 mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 00062434 mov esi, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00062437 movaps xmm2, [esp+0x40]
    W32(c.esp + 0x14u, c.esi);  // 0006243C mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 00062440 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00062443 mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 00062446 mov [esp+0x1C], edx
    c.eax = c.eax + 0x30u;  // 0006244A add eax, 0x30
    c.edx = R32(c.eax);  // 0006244D mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0006244F mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x4u);  // 00062453 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00062456 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 0006245A mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0006245D mov eax, [eax+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 00062460 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 00062464 mov [esp+0x3C], eax
    W32(c.esp + 0x18u, c.esi);  // 00062468 mov [esp+0x18], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0006246C movaps xmm3, [esp+0x20]
    c.eax = c.ecx + 0x50u;  // 00062471 lea eax, [ecx+0x50]
    c.edx = c.eax;  // 00062474 mov edx, eax
    c.esi = R32(c.edx);  // 00062476 mov esi, [edx]
    W32(c.esp + 0x40u, c.esi);  // 00062478 mov [esp+0x40], esi
    c.esi = R32(c.edx + 0x4u);  // 0006247C mov esi, [edx+0x04]
    W32(c.esp + 0x44u, c.esi);  // 0006247F mov [esp+0x44], esi
    c.esi = R32(c.edx + 0x8u);  // 00062483 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00062486 mov edx, [edx+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 00062489 mov [esp+0x4C], edx
    c.edx = c.eax + 0x10u;  // 0006248D lea edx, [eax+0x10]
    W32(c.esp + 0x48u, c.esi);  // 00062490 mov [esp+0x48], esi
    c.esi = R32(c.edx);  // 00062494 mov esi, [edx]
    c.xmm[0] = c.xmm[1];  // 00062496 movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00062499 shufps xmm0, xmm1, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0006249D mulps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000624A0 movaps xmm0, [esp+0x30]
    W32(c.esp + 0x30u, c.esi);  // 000624A5 mov [esp+0x30], esi
    c.esi = R32(c.edx + 0x4u);  // 000624A9 mov esi, [edx+0x04]
    W32(c.esp + 0x34u, c.esi);  // 000624AC mov [esp+0x34], esi
    c.esi = R32(c.edx + 0x8u);  // 000624B0 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000624B3 mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.edx);  // 000624B6 mov [esp+0x3C], edx
    c.edx = c.eax + 0x20u;  // 000624BA lea edx, [eax+0x20]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000624BD addps xmm0, xmm2
    W32(c.esp + 0x38u, c.esi);  // 000624C0 mov [esp+0x38], esi
    c.esi = R32(c.edx);  // 000624C4 mov esi, [edx]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000624C6 movaps xmm4, [esp+0x30]
    W32(c.esp + 0x20u, c.esi);  // 000624CB mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 000624CF mov esi, [edx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 000624D2 mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 000624D6 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000624D9 mov edx, [edx+0x0C]
    c.xmm[2] = c.xmm[1];  // 000624DC movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000624DF shufps xmm2, xmm1, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000624E3 mulps xmm3, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000624E6 addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000624E9 movaps xmm3, [esp+0x10]
    c.eax = c.eax + 0x30u;  // 000624EE add eax, 0x30
    W32(c.esp + 0x2Cu, c.edx);  // 000624F1 mov [esp+0x2C], edx
    c.edx = R32(c.eax);  // 000624F5 mov edx, [eax]
    c.xmm[2] = c.xmm[1];  // 000624F7 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000624FA shufps xmm2, xmm1, 0xAA
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000624FE mulps xmm3, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00062501 addps xmm0, xmm3
    W32(c.esp + 0x10u, c.edx);  // 00062504 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 00062508 mov edx, [eax+0x04]
    c.xmm[2] = c.xmm[0];  // 0006250B movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0006250E shufps xmm2, xmm0, 0x00
    c.xmm[3] = c.xmm[2];  // 00062512 movaps xmm3, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00062515 movaps xmm2, [esp+0x40]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0006251A mulps xmm2, xmm3
    W32(c.esp + 0x14u, c.edx);  // 0006251D mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 00062521 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00062524 mov eax, [eax+0x0C]
    c.xmm[3] = c.xmm[0];  // 00062527 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0006252A shufps xmm3, xmm0, 0x55
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0006252E mulps xmm4, xmm3
    W32(c.esp + 0x28u, c.esi);  // 00062531 mov [esp+0x28], esi
    W32(c.esp + 0x18u, c.edx);  // 00062535 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 00062539 mov [esp+0x1C], eax
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0006253D addps xmm2, xmm4
    c.xmm[3] = c.xmm[0];  // 00062540 movaps xmm3, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00062543 movaps xmm4, [esp+0x20]
    c.edx = R32(c.ecx + 0x2F8u);  // 00062548 mov edx, [ecx+0x2F8]
    ua = uint32_t(R8(c.edx + 0x28u)); ub = 0x4u;
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 00062552 shufps xmm3, xmm0, 0xAA
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 00062556 mulps xmm4, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 00062559 addps xmm2, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0006255C movaps xmm4, [esp+0x10]
    c.xmm[3] = c.xmm[0];  // 00062561 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[3]; c.xmm[3].u[1] = a.u[3]; c.xmm[3].u[2] = b.u[3]; c.xmm[3].u[3] = b.u[3]; }  // 00062564 shufps xmm3, xmm0, 0xFF
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 00062568 mulps xmm4, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0006256B addps xmm2, xmm4
    c.xmm[3] = c.xmm[2];  // 0006256E movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[3]; c.xmm[3].u[3] = b.u[3]; }  // 00062571 shufps xmm3, xmm0, 0xFA
    { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[2]; }  // 00062575 shufps xmm2, xmm3, 0x84
    c.xmm[0] = c.xmm[2];  // 00062579 movaps xmm0, xmm2
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[3]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[3]; c.xmm[2].u[3] = b.u[3]; }  // 0006257C shufps xmm2, xmm0, 0xFF
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }  // 00062580 divps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00062583 movaps [esp+0x40], xmm0
    if ((ua & ub) != 0) {  // 00062588 jz 0x000625F5
        CallAt(c, 0x00064650, 0x0006258F);  // 0006258A call 0x00064650
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0006258F cvtsi2ss xmm0, eax
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00062593 movss [esp+0x08], xmm0
        CallAt(c, 0x00064640, 0x0006259E);  // 00062599 call 0x00064640
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006259E movaps xmm0, [esp+0x40]
        { uint32_t ea = (uint32_t)(0x7BC470u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000625A3 movaps xmm2, [0x007BC470]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000625AA mulps xmm0, xmm2
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000625AD addps xmm0, xmm2
        c.xmm[2] = X86Xmm{};  // 000625B0 xorps xmm2, xmm2
        c.xmm[1].f[0] = float(int32_t(c.eax));  // 000625B3 cvtsi2ss xmm1, eax
        c.eax = R32(c.ebp + 0x8u);  // 000625B7 mov eax, [ebp+0x08]
        W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 000625BA movss [esp+0x48], xmm2
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 000625C0 movss xmm2, dword ptr [esp+0x08]
        W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 000625C6 movss [esp+0x4C], xmm1
        W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 000625CC movss [esp+0x40], xmm1
        W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 000625D2 movss [esp+0x44], xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000625D8 movaps xmm1, [esp+0x40]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000625DD mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000625E0 movaps xmm1, [esp+0x50]
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[3]; c.xmm[1].u[3] = b.u[3]; }  // 000625E5 shufps xmm1, xmm0, 0xFA
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 000625E9 shufps xmm0, xmm1, 0x84
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000625ED movaps [eax], xmm0
        c.esi = Pop(c);  // 000625F0 pop esi
        c.esp = c.ebp;  // 000625F1 mov esp, ebp
        c.ebp = Pop(c);  // 000625F3 pop ebp
        return Ret(c);  // 000625F4 ret
    }
    c.ecx = R32(c.ecx + 0x2F8u);  // 000625F5 mov ecx, [ecx+0x2F8]
    c.eax = R32(c.ecx + 0x10u);  // 000625FB mov eax, [ecx+0x10]
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000625FE fild [ecx+0x10]
    if (int32_t(c.eax) < 0) {  // 00062603 jnl 0x0006260B
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r16(c, 0); ST_a1_r16(c, 0) = x87_prec(c, (d + s)); }  // 00062605 fadd [0x0083EB2C]
    }
    { uint32_t ea = (uint32_t)(0x7BC470u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006260B movaps xmm2, [0x007BC470]
    FstpF_a1_r16(c, c.esp + 0x8u);  // 00062612 fstp [esp+0x08]
    c.ecx = R32(c.ecx + 0x14u);  // 00062616 mov ecx, [ecx+0x14]
    ua = c.ecx;
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0006261B mulps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0006261E addps xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 00062621 movss xmm2, dword ptr [esp+0x08]
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 00062627 movss [esp+0x4C], xmm2
    LoadSS(c, 2, R32(0x83EAFCu));  // 0006262D movss xmm2, dword ptr [0x0083EAFC]
    W32(c.esp + 0xCu, c.ecx);  // 00062635 mov [esp+0x0C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00062639 fild [esp+0x0C]
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 0006263D movss [esp+0x48], xmm2
    if (int32_t(ua) < 0) {  // 00062643 jnl 0x0006264B
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r16(c, 0); ST_a1_r16(c, 0) = x87_prec(c, (d + s)); }  // 00062645 fadd [0x0083EB2C]
    }
    c.eax = R32(c.ebp + 0x8u);  // 0006264B mov eax, [ebp+0x08]
    FstpF_a1_r16(c, c.esp + 0xCu);  // 0006264E fstp [esp+0x0C]
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 00062652 movss xmm2, dword ptr [esp+0x0C]
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 00062658 movss [esp+0x44], xmm2
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 0006265E movss xmm2, dword ptr [esp+0x08]
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 00062664 movss [esp+0x40], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006266A movaps xmm2, [esp+0x40]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0006266F mulps xmm0, xmm2
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[3]; c.xmm[1].u[3] = b.u[3]; }  // 00062672 shufps xmm1, xmm0, 0xFA
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 00062676 shufps xmm0, xmm1, 0x84
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006267A movaps [eax], xmm0
    c.esi = Pop(c);  // 0006267D pop esi
    c.esp = c.ebp;  // 0006267E mov esp, ebp
    c.ebp = Pop(c);  // 00062680 pop ebp
    return Ret(c);  // 00062681 ret
}


// nglUnprojectPoint (00062690): (out, screen point) a screen point (with depth) taken back to the world through the inverse of the scene's view-projection and viewport
void nglUnprojectPoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00062690 push ebp
    c.ebp = c.esp;  // 00062691 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00062693 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x50u;  // 00062696 sub esp, 0x50
    Push(c, 0x0u);  // 00062699 push 0x00
    CallAt(c, 0x0005FC90, 0x000626A0);  // 0006269B call 0x0005FC90
    c.ecx = R32(c.ebp + 0xCu);  // 000626A0 mov ecx, [ebp+0x0C]
    c.xmm[0] = X86Xmm{};  // 000626A3 xorps xmm0, xmm0
    c.eax = c.ecx;  // 000626A6 mov eax, ecx
    c.edx = R32(c.eax);  // 000626A8 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 000626AA mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x4u);  // 000626AE mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 000626B1 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x8u);  // 000626B5 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000626B8 mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 000626BB mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.eax);  // 000626BF mov [esp+0x20], eax
    c.edx = c.ecx;  // 000626C3 mov edx, ecx
    c.eax = R32(c.edx);  // 000626C5 mov eax, [edx]
    W32(c.esp + 0x24u, c.eax);  // 000626C7 mov [esp+0x24], eax
    c.eax = R32(c.edx + 0x4u);  // 000626CB mov eax, [edx+0x04]
    W32(c.esp + 0x28u, c.eax);  // 000626CE mov [esp+0x28], eax
    c.eax = R32(c.edx + 0x8u);  // 000626D2 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000626D5 mov edx, [edx+0x0C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 000626D8 movss [esp+0x40], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000626DE movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000626E4 movss xmm0, dword ptr [esp+0x18]
    W32(c.esp + 0x2Cu, c.eax);  // 000626EA mov [esp+0x2C], eax
    c.eax = R32(0x90259Cu);  // 000626EE mov eax, [0x0090259C]
    W32(c.esp + 0x30u, c.edx);  // 000626F3 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x300u);  // 000626F7 mov edx, [eax+0x300]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 000626FD movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00062703 movss xmm0, dword ptr [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00062709 add esp, 0x04
    ua = c.edx; ub = 0x1u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0006270F movss [esp+0x30], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00062715 movaps xmm1, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0006271A movaps [esp+0x20], xmm1
    if (ua == ub) {  // 0006271F jnz 0x00062755
        { uint32_t ea = (uint32_t)(c.ecx); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00062721 movaps xmm3, [ecx]
        { uint32_t ea = (uint32_t)(0x7BC420u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00062724 movaps xmm2, [0x007BC420]
        { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0006272B movaps xmm4, [eax+0x30]
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = a ^ b; } }  // 0006272F xorps xmm2, xmm3
        c.xmm[0] = c.xmm[2];  // 00062732 movaps xmm0, xmm2
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00062735 mulps xmm0, xmm4
        { uint32_t ea = (uint32_t)(c.eax + 0x40u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00062738 movaps xmm4, [eax+0x40]
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0006273C subps xmm0, xmm4
        { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[0]; }  // 0006273F shufps xmm0, xmm2, 0x22
        c.xmm[2] = c.xmm[3];  // 00062743 movaps xmm2, xmm3
        { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[0]; }  // 00062746 shufps xmm2, xmm3, 0x22
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[2]; }  // 0006274A shufps xmm2, xmm0, 0x88
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0006274E movaps [esp+0x40], xmm2
        goto loc_000627B2;  // 00062753 jmp 0x000627B2
    }
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00062755 movaps xmm2, [ecx]
    { uint32_t ea = (uint32_t)(0x7BC420u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00062758 movaps xmm0, [0x007BC420]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 0006275F xorps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00062762 movaps xmm2, [eax+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00062766 mulps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.eax + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00062769 movaps xmm2, [eax+0x40]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0006276D subps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00062770 movaps [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EB34u));  // 00062775 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0006277D movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 00062783 movss xmm0, dword ptr [esp+0x48]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00062789 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0006278F movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00062797 movss [esp+0x34], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0006279D movss [esp+0x30], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000627A3 movaps xmm0, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000627A8 movaps [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000627AD movaps xmm2, [esp+0x40]
loc_000627B2:
    c.ecx = R32(c.eax + 0x2F8u);  // 000627B2 mov ecx, [eax+0x2F8]
    if ((uint32_t(R8(c.ecx + 0x28u)) & 0x4u) != 0) {  // 000627BC jz 0x00062831
        CallAt(c, 0x00064650, 0x000627C3);  // 000627BE call 0x00064650
        LoadSS(c, 1, R32(0x83EB20u));  // 000627C3 movss xmm1, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 000627CB cvtsi2ss xmm0, eax
        W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 000627CF movss [esp+0x3C], xmm1
        W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 000627D5 movss [esp+0x38], xmm1
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 000627DB movss [esp+0x34], xmm0
        CallAt(c, 0x00064640, 0x000627E6);  // 000627E1 call 0x00064640
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000627E6 movaps xmm4, [esp+0x40]
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000627EB movaps xmm1, [esp+0x20]
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 000627F0 cvtsi2ss xmm0, eax
        c.eax = R32(0x90259Cu);  // 000627F4 mov eax, [0x0090259C]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000627F9 movss [esp+0x30], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000627FF movaps xmm2, [esp+0x30]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00062804 addps xmm1, xmm1
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = 1.0f / b; } }  // 00062807 rcpps xmm3, xmm2
        c.xmm[0] = c.xmm[4];  // 0006280A movaps xmm0, xmm4
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0006280D mulps xmm0, xmm1
        c.xmm[1] = c.xmm[3];  // 00062810 movaps xmm1, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00062813 mulps xmm1, xmm2
        { uint32_t ea = (uint32_t)(0x7BC450u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00062816 movaps xmm2, [0x007BC450]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 0006281D subps xmm2, xmm1
        c.xmm[1] = c.xmm[2];  // 00062820 movaps xmm1, xmm2
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00062823 mulps xmm1, xmm3
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00062826 mulps xmm0, xmm1
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 00062829 subps xmm0, xmm4
        goto loc_000628C5;  // 0006282C jmp 0x000628C5
    }
    c.ecx = R32(c.eax + 0x2F8u);  // 00062831 mov ecx, [eax+0x2F8]
    LoadSS(c, 0, R32(0x83EB20u));  // 00062837 movss xmm0, dword ptr [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.ecx + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0006283F fild [ecx+0x14]
    c.edx = R32(c.ecx + 0x14u);  // 00062842 mov edx, [ecx+0x14]
    ua = c.edx;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00062847 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0006284D movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00062855 movss [esp+0x38], xmm0
    if (int32_t(ua) < 0) {  // 0006285B jnl 0x00062863
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r16(c, 0); ST_a1_r16(c, 0) = x87_prec(c, (d + s)); }  // 0006285D fadd [0x0083EB2C]
    }
    c.ecx = R32(c.ecx + 0x10u);  // 00062863 mov ecx, [ecx+0x10]
    FstpF_a1_r16(c, c.esp + 0xCu);  // 00062866 fstp [esp+0x0C]
    ua = c.ecx;
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0006286C movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 00062872 mov [esp+0x0C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00062876 fild [esp+0x0C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0006287A movss [esp+0x34], xmm0
    if (int32_t(ua) < 0) {  // 00062880 jnl 0x00062888
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r16(c, 0); ST_a1_r16(c, 0) = x87_prec(c, (d + s)); }  // 00062882 fadd [0x0083EB2C]
    }
    FstpF_a1_r16(c, c.esp + 0xCu);  // 00062888 fstp [esp+0x0C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0006288C addps xmm1, xmm1
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0006288F movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00062895 movss [esp+0x30], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0006289B movaps xmm3, [esp+0x30]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = 1.0f / b; } }  // 000628A0 rcpps xmm4, xmm3
    c.xmm[0] = c.xmm[2];  // 000628A3 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000628A6 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[4];  // 000628A9 movaps xmm1, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000628AC mulps xmm1, xmm3
    { uint32_t ea = (uint32_t)(0x7BC450u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000628AF movaps xmm3, [0x007BC450]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 000628B6 subps xmm3, xmm1
    c.xmm[1] = c.xmm[3];  // 000628B9 movaps xmm1, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000628BC mulps xmm1, xmm4
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000628BF mulps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000628C2 subps xmm0, xmm2
loc_000628C5:
    c.eax = c.eax + 0x1D0u;  // 000628C5 add eax, 0x1D0
    c.edx = c.eax;  // 000628CA mov edx, eax
    c.ecx = R32(c.edx);  // 000628CC mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 000628CE mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000628D2 mov ecx, [edx+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 000628D5 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000628D9 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000628DC mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 000628DF mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 000628E3 mov [esp+0x3C], edx
    c.ecx = c.eax + 0x10u;  // 000628E7 lea ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 000628EA mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 000628EC mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 000628F0 mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 000628F3 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 000628F7 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000628FA mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 000628FD mov [esp+0x28], edx
    c.edx = c.eax + 0x20u;  // 00062901 lea edx, [eax+0x20]
    W32(c.esp + 0x2Cu, c.ecx);  // 00062904 mov [esp+0x2C], ecx
    c.ecx = R32(c.edx);  // 00062908 mov ecx, [edx]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0006290A movaps xmm3, [esp+0x20]
    W32(c.esp + 0x10u, c.ecx);  // 0006290F mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00062913 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 00062916 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0006291A mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0006291D mov edx, [edx+0x0C]
    c.xmm[1] = c.xmm[0];  // 00062920 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00062923 shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 00062927 movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0006292A movaps xmm1, [esp+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0006292F mulps xmm1, xmm2
    c.eax = c.eax + 0x30u;  // 00062932 add eax, 0x30
    W32(c.esp + 0x18u, c.ecx);  // 00062935 mov [esp+0x18], ecx
    c.ecx = R32(c.eax);  // 00062939 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0006293B mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 0006293F mov edx, [eax+0x04]
    c.xmm[2] = c.xmm[0];  // 00062942 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 00062945 shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00062949 mulps xmm3, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0006294C addps xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0006294F movaps xmm3, [esp+0x10]
    W32(c.esp + 0x40u, c.ecx);  // 00062954 mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00062958 mov ecx, [eax+0x08]
    c.xmm[2] = c.xmm[0];  // 0006295B movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0006295E shufps xmm2, xmm0, 0xAA
    W32(c.esp + 0x44u, c.edx);  // 00062962 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0xCu);  // 00062966 mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x8u);  // 00062969 mov eax, [ebp+0x08]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0006296C mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 0006296F movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[3]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[3]; c.xmm[2].u[3] = b.u[3]; }  // 00062972 shufps xmm2, xmm0, 0xFF
    W32(c.esp + 0x48u, c.ecx);  // 00062976 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0006297A mov [esp+0x4C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006297E movaps xmm0, [esp+0x40]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00062983 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00062986 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00062989 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0006298C movups [eax], xmm1
    c.esp = c.ebp;  // 0006298F mov esp, ebp
    c.ebp = Pop(c);  // 00062991 pop ebp
    return Ret(c);  // 00062992 ret
}

// nglLoadAnimatedTextureList (00063650): (texture, text, length) an animated texture's frame list read from its text, guarded against re-entry by 0x902704: a scratch list (0x93950, 0x1000 bytes); for each line, its first word (0x63B80) cut at its extension and made a texture name record (0x11060), its repeat count (the second word, atoi, at least 1), the frame's texture found in the texture manager (0x9025F0, slot 2; its reference count raised) or loaded (slot 7) and written count times into the list (at most 0x400 in all); the list copied into the texture (+0x4C count, +0x50 frames, +4 flags 0xF) and its width and height taken from the first frame; the scratch freed (0x939B0); returns whether any frame was read
void nglLoadAnimatedTextureList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x90u;  // 00063650 sub esp, 0x90
    Push(c, c.ebx);  // 00063656 push ebx
    Push(c, c.ebp);  // 00063657 push ebp
    c.ebp = 0u;  // 00063658 xor ebp, ebp
    Push(c, c.edi);  // 0006365A push edi
    Push(c, c.ebp);  // 0006365B push ebp
    Push(c, 0x4u);  // 0006365C push 0x04
    Push(c, 0x1000u);  // 0006365E push 0x1000
    W32(c.esp + 0x28u, c.ebp);  // 00063663 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00063667 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 0006366B mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 0006366F mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 00063673 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 00063677 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 0006367B mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 0006367F mov [esp+0x44], ebp
    CallAt(c, 0x00093950, 0x00063688);  // 00063683 call 0x00093950
    c.edi = c.eax;  // 00063688 mov edi, eax
    SetLow8(c.eax, uint32_t(R8(0x902704u)));  // 0006368A mov al, byte ptr [0x00902704]
    c.esp = c.esp + 0xCu;  // 0006368F add esp, 0x0C
    c.ebx = 0u;  // 00063692 xor ebx, ebx
    ua = (c.eax & 0xFF);
    W32(c.esp + 0xCu, c.edi);  // 00063696 mov [esp+0x0C], edi
    if (ua != 0) {  // 0006369A jz 0x000636A8
        c.edi = Pop(c);  // 0006369C pop edi
        c.ebp = Pop(c);  // 0006369D pop ebp
        SetLow8(c.eax, 0u);  // 0006369E xor al, al
        c.ebx = Pop(c);  // 000636A0 pop ebx
        c.esp = c.esp + 0x90u;  // 000636A1 add esp, 0x90
        return Ret(c);  // 000636A7 ret
    }
    c.ecx = R32(c.esp + 0xA8u);  // 000636A8 mov ecx, [esp+0xA8]
    ua = c.ecx; ub = c.ebp;
    c.eax = R32(c.esp + 0xA4u);  // 000636B1 mov eax, [esp+0xA4]
    W8(0x902704u, uint8_t(0x1u));  // 000636B8 mov byte ptr [0x00902704], 0x01
    W32(c.esp + 0x14u, c.eax);  // 000636BF mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.ecx);  // 000636C3 mov [esp+0x18], ecx
    W32(c.esp + 0x10u, c.eax);  // 000636C7 mov [esp+0x10], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_0006384C;  // 000636CB jle 0x0006384C
    Push(c, c.esi);  // 000636D1 push esi
loc_000636D2:
    Push(c, 0x1Fu);  // 000636D2 push 0x1F
    c.eax = c.esp + 0x44u;  // 000636D4 lea eax, [esp+0x44]
    Push(c, c.eax);  // 000636D8 push eax
    c.ecx = c.esp + 0x1Cu;  // 000636D9 lea ecx, [esp+0x1C]
    CallAt(c, 0x00063B80, 0x000636E2);  // 000636DD call 0x00063B80
    if (c.eax == 0) goto loc_000637C0;  // 000636E4 jz 0x000637C0
    c.ecx = c.esp + 0x40u;  // 000636EA lea ecx, [esp+0x40]
    Push(c, 0x2Eu);  // 000636EE push 0x2E
    Push(c, c.ecx);  // 000636F0 push ecx
    CallAt(c, 0x001EF5E0, 0x000636F6);  // 000636F1 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 000636F6 add esp, 0x08
    if (c.eax != c.ebp) {  // 000636FB jz 0x00063700
        W8(c.eax, uint8_t(0x0u));  // 000636FD mov byte ptr [eax], 0x00
    }
    c.edx = c.esp + 0x40u;  // 00063700 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00063704 push edx
    c.ecx = c.esp + 0x84u;  // 00063705 lea ecx, [esp+0x84]
    CallAt(c, 0x00011060, 0x00063711);  // 0006370C call 0x00011060
    c.ecx = R32(c.eax);  // 00063711 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00063713 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00063717 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0006371A mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x8u);  // 0006371E mov ecx, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 00063721 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0xCu);  // 00063725 mov edx, [eax+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 00063728 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x10u);  // 0006372C mov ecx, [eax+0x10]
    W32(c.esp + 0x30u, c.ecx);  // 0006372F mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x14u);  // 00063733 mov edx, [eax+0x14]
    W32(c.esp + 0x34u, c.edx);  // 00063736 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x18u);  // 0006373A mov ecx, [eax+0x18]
    W32(c.esp + 0x38u, c.ecx);  // 0006373D mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x1Cu);  // 00063741 mov edx, [eax+0x1C]
    Push(c, 0x20u);  // 00063744 push 0x20
    c.eax = c.esp + 0x64u;  // 00063746 lea eax, [esp+0x64]
    Push(c, c.eax);  // 0006374A push eax
    c.ecx = c.esp + 0x1Cu;  // 0006374B lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.edx);  // 0006374F mov [esp+0x44], edx
    c.esi = 0x1u;  // 00063753 mov esi, 0x01
    CallAt(c, 0x00063B80, 0x0006375D);  // 00063758 call 0x00063B80
    if (c.eax != 0) {  // 0006375F jz 0x0006377A
        c.ecx = c.esp + 0x60u;  // 00063761 lea ecx, [esp+0x60]
        Push(c, c.ecx);  // 00063765 push ecx
        CallAt(c, 0x001EEB81, 0x0006376B);  // 00063766 call 0x001EEB81
        c.edx = 0u;  // 0006376B xor edx, edx
        c.esp = c.esp + 0x4u;  // 0006376D add esp, 0x04
        SetLow8(c.edx, (int32_t(c.eax) <= int32_t(c.ebp)) ? 1u : 0u);  // 00063772 setle dl
        c.edx = c.edx - 1u;  // 00063775 dec edx
        c.edx = c.edx & c.eax;  // 00063776 and edx, eax
        c.esi = c.edx;  // 00063778 mov esi, edx
    }
    c.ebp = c.esi + c.ebx * 1;  // 0006377A lea ebp, [esi+ebx*1]
    if (int32_t(c.ebp) > int32_t(0x400u)) goto loc_000637F0;  // 00063783 jnle 0x000637F0
    c.ecx = R32(0x9025F0u);  // 00063785 mov ecx, [0x009025F0]
    c.eax = R32(c.ecx);  // 0006378B mov eax, [ecx]
    c.edx = c.esp + 0x20u;  // 0006378D lea edx, [esp+0x20]
    Push(c, c.edx);  // 00063791 push edx
    CallAt(c, R32(c.eax + 0x8u), 0x00063795);  // 00063792 call [eax+0x08]
    if (c.eax != 0) {  // 00063797 jz 0x0006379D
        W32(c.eax, R32(c.eax) + 1u);  // 00063799 inc [eax]
        goto loc_000637AD;  // 0006379B jmp 0x000637AD
    }
    c.ecx = R32(0x9025F0u);  // 0006379D mov ecx, [0x009025F0]
    c.eax = R32(c.ecx);  // 000637A3 mov eax, [ecx]
    c.edx = c.esp + 0x20u;  // 000637A5 lea edx, [esp+0x20]
    Push(c, c.edx);  // 000637A9 push edx
    CallAt(c, R32(c.eax + 0x1Cu), 0x000637AD);  // 000637AA call [eax+0x1C]
loc_000637AD:
    if (int32_t(c.esi) > 0) {  // 000637AF jle 0x000637BE
        c.edi = c.edi + c.ebx * 4;  // 000637B1 lea edi, [edi+ebx*4]
        c.ecx = c.esi;  // 000637B4 mov ecx, esi
        x86_rep_stos(c, kernel::g_base, 4);  // 000637B6 rep stosd
        c.edi = R32(c.esp + 0x10u);  // 000637B8 mov edi, [esp+0x10]
        c.ebx = c.ebp;  // 000637BC mov ebx, ebp
    }
    c.ebp = 0u;  // 000637BE xor ebp, ebp
loc_000637C0:
    c.eax = R32(c.esp + 0x14u);  // 000637C0 mov eax, [esp+0x14]
    c.esi = R32(c.esp + 0x18u);  // 000637C4 mov esi, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 000637C8 mov edx, [esp+0x1C]
    c.ecx = c.eax;  // 000637CC mov ecx, eax
    c.ecx = c.ecx - c.esi;  // 000637CE sub ecx, esi
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_000637DF;  // 000637D2 jnl 0x000637DF
loc_000637D4:
    if (uint32_t(R8(c.eax)) == 0xAu) goto loc_000637DF;  // 000637D7 jz 0x000637DF
    c.eax = c.eax + 1u;  // 000637D9 inc eax
    c.ecx = c.ecx + 1u;  // 000637DA inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_000637D4;  // 000637DD jl 0x000637D4
loc_000637DF:
    c.eax = c.eax + 1u;  // 000637DF inc eax
    W32(c.esp + 0x14u, c.eax);  // 000637E0 mov [esp+0x14], eax
    c.eax = c.eax - c.esi;  // 000637E4 sub eax, esi
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_000636D2;  // 000637E8 jl 0x000636D2
    goto loc_000637F2;  // 000637EE jmp 0x000637F2
loc_000637F0:
    c.ebp = 0u;  // 000637F0 xor ebp, ebp
loc_000637F2:
    if (c.ebx != c.ebp) {  // 000637F4 jz 0x0006384B
        c.ebp = R32(c.esp + 0xA4u);  // 000637F6 mov ebp, [esp+0xA4]
        Push(c, 0x0u);  // 000637FD push 0x00
        c.esi = c.ebx * 4;  // 000637FF lea esi, [ebx*4]
        Push(c, 0x4u);  // 00063806 push 0x04
        Push(c, c.esi);  // 00063808 push esi
        W32(c.ebp + 0x4u, 0xFu);  // 00063809 mov dword ptr [ebp+0x04], 0x0F
        W32(c.ebp + 0x4Cu, c.ebx);  // 00063810 mov [ebp+0x4C], ebx
        CallAt(c, 0x00093950, 0x00063818);  // 00063813 call 0x00093950
        W32(c.ebp + 0x50u, c.eax);  // 00063818 mov [ebp+0x50], eax
        c.ecx = c.esi;  // 0006381B mov ecx, esi
        c.esi = c.edi;  // 0006381D mov esi, edi
        c.edi = c.eax;  // 0006381F mov edi, eax
        c.eax = c.ecx;  // 00063821 mov eax, ecx
        c.ecx = c.ecx >> 2u;  // 00063823 shr ecx, 0x02
        x86_rep_movs(c, kernel::g_base, 4);  // 00063826 rep movsd
        c.ecx = c.eax;  // 00063828 mov ecx, eax
        c.ecx = c.ecx & 0x3u;  // 0006382A and ecx, 0x03
        x86_rep_movs(c, kernel::g_base, 1);  // 0006382D rep movsb
        c.eax = R32(c.ebp + 0x50u);  // 0006382F mov eax, [ebp+0x50]
        c.ecx = R32(c.eax);  // 00063832 mov ecx, [eax]
        c.edx = R32(c.ecx + 0x10u);  // 00063834 mov edx, [ecx+0x10]
        c.edi = R32(c.esp + 0x1Cu);  // 00063837 mov edi, [esp+0x1C]
        W32(c.ebp + 0x10u, c.edx);  // 0006383B mov [ebp+0x10], edx
        c.eax = R32(c.eax);  // 0006383E mov eax, [eax]
        c.ecx = R32(c.eax + 0x14u);  // 00063840 mov ecx, [eax+0x14]
        c.esp = c.esp + 0xCu;  // 00063843 add esp, 0x0C
        W32(c.ebp + 0x14u, c.ecx);  // 00063846 mov [ebp+0x14], ecx
        c.ebp = 0u;  // 00063849 xor ebp, ebp
    }
    c.esi = Pop(c);  // 0006384B pop esi
loc_0006384C:
    Push(c, c.edi);  // 0006384C push edi
    W8(0x902704u, uint8_t(0x0u));  // 0006384D mov byte ptr [0x00902704], 0x00
    CallAt(c, 0x000939B0, 0x00063859);  // 00063854 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 00063859 add esp, 0x04
    c.eax = 0u;  // 0006385C xor eax, eax
    ua = c.ebx; ub = c.ebp;
    c.edi = Pop(c);  // 00063860 pop edi
    c.ebp = Pop(c);  // 00063861 pop ebp
    SetLow8(c.eax, (ua != ub) ? 1u : 0u);  // 00063862 setnz al
    c.ebx = Pop(c);  // 00063865 pop ebx
    c.esp = c.esp + 0x90u;  // 00063866 add esp, 0x90
    return Ret(c);  // 0006386C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00062310) { decomp::nglProjectPoint(ctx); }
DECOMP_FUNC(00062690) { decomp::nglUnprojectPoint(ctx); }
DECOMP_FUNC(00063650) { decomp::nglLoadAnimatedTextureList(ctx); }
