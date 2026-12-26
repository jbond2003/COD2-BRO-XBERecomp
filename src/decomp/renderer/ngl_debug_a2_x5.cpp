// renderer/ngl_debug: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// nglDebugMesh_AddBox (0006C2B0)
// nglDebugMesh_AddBox (size in eax, 16-byte aligned; writer in esi: [+4] its material, [+8] its vertex count; centre
// in edi): twice, with s = 1 and then s = 1 * -1, the faces y = s, x = s and z = s, each a strip of four
// (nglMeshBuilder_AddStrip(4, 12)) and its four corners centre + size/2 * signs (the w lane of each sign vector is
// its x lane, the face's s on the x = s face). Registers as the game leaves them: eax the last vertex, ecx the vertex
// count, edx the section's vertex base, xmm0-5 those of the last two corners
void nglDebugMesh_AddBox(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0006C2B0 push ebp
    c.ebp = c.esp;  // 0006C2B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0006C2B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x25Cu;  // 0006C2B6 sub esp, 0x25C
    LoadSS(c, 0, R32(0x83EB24u));  // 0006C2BC movss xmm0, dword ptr [0x0083EB24]
    c.xmm[1] = M128(c.eax);  // 0006C2C4 movaps xmm1, [eax]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0006C2C7 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 0006C2CB mulps xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0006C2CE movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 0006C2D6 push ebx
    M128(c.esp + 0x1D0u) = c.xmm[1];  // 0006C2D7 movaps [esp+0x1D0], xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0006C2DF movss [esp+0x0C], xmm0
    c.ebx = 0x2u;  // 0006C2E5 mov ebx, 0x02
    // 0006C2EA lea ebx, [ebx] (filler)
loc_0006C2F0:
    Push(c, 0xCu);  // 0006C2F0 push 0x0C
    Push(c, 0x4u);  // 0006C2F2 push 0x04
    CallAt(c, 0x0001D280, 0x0006C2F9);  // 0006C2F4 call 0x0001D280
    LoadSS(c, 1, R32(0x83EB20u));  // 0006C2F9 movss xmm1, dword ptr [0x0083EB20]
    LoadSS(c, 0, R32(0x83EB34u));  // 0006C301 movss xmm0, dword ptr [0x0083EB34]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0006C309 movss xmm2, dword ptr [esp+0x14]
    c.ecx = c.edi;  // 0006C30F mov ecx, edi
    c.edx = R32(c.ecx);  // 0006C311 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0006C313 mov eax, [ecx+0x04]
    W32(c.esp + 0xE8u, c.edx);  // 0006C316 mov [esp+0xE8], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006C31D mov edx, [ecx+0x08]
    W32(c.esp + 0xECu, c.eax);  // 0006C320 mov [esp+0xEC], eax
    c.eax = R32(c.ecx + 0xCu);  // 0006C327 mov eax, [ecx+0x0C]
    W32(c.esp + 0xF4u, c.eax);  // 0006C32A mov [esp+0xF4], eax
    c.eax = R32(c.esi + 0x4u);  // 0006C331 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0006C334 mov ecx, [eax+0x04]
    c.eax = R32(c.esi + 0x8u);  // 0006C337 mov eax, [esi+0x08]
    W32(c.esp + 0xF0u, c.edx);  // 0006C33A mov [esp+0xF0], edx
    c.edx = c.eax + c.eax * 2;  // 0006C341 lea edx, [eax+eax*2]
    c.eax = R32(c.ecx + 0x54u);  // 0006C344 mov eax, [ecx+0x54]
    c.eax = c.eax + c.edx * 4;  // 0006C347 lea eax, [eax+edx*4]
    c.eax = c.eax + R32(c.ecx + 0x44u);  // 0006C34A add eax, [ecx+0x44]
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 0006C34D movss [esp+0xE4], xmm0
    W32(c.esp + 0xE0u, c.xmm[1].u[0]);  // 0006C356 movss [esp+0xE0], xmm1
    W32(c.esp + 0xDCu, c.xmm[2].u[0]);  // 0006C35F movss [esp+0xDC], xmm2
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 0006C368 movss [esp+0xD8], xmm0
    c.xmm[3] = M128(c.esp + 0xD8u);  // 0006C371 movaps xmm3, [esp+0xD8]
    c.xmm[5] = c.xmm[3];  // 0006C379 movaps xmm5, xmm3
    c.xmm[3] = M128(c.esp + 0x1D8u);  // 0006C37C movaps xmm3, [esp+0x1D8]
    c.xmm[4] = c.xmm[3];  // 0006C384 movaps xmm4, xmm3
    MulPs(c.xmm[4], c.xmm[5]);  // 0006C387 mulps xmm4, xmm5
    c.xmm[5] = M128(c.esp + 0xE8u);  // 0006C38A movaps xmm5, [esp+0xE8]
    AddPs(c.xmm[5], c.xmm[4]);  // 0006C392 addps xmm5, xmm4
    M128(c.esp + 0x198u) = c.xmm[5];  // 0006C395 movaps [esp+0x198], xmm5
    LoadSS(c, 4, R32(c.esp + 0x198u));  // 0006C39D movss xmm4, dword ptr [esp+0x198]
    W32(c.eax, c.xmm[4].u[0]);  // 0006C3A6 movss [eax], xmm4
    LoadSS(c, 4, R32(c.esp + 0x19Cu));  // 0006C3AA movss xmm4, dword ptr [esp+0x19C]
    W32(c.eax + 0x4u, c.xmm[4].u[0]);  // 0006C3B3 movss [eax+0x04], xmm4
    LoadSS(c, 4, R32(c.esp + 0x1A0u));  // 0006C3B8 movss xmm4, dword ptr [esp+0x1A0]
    W32(c.eax + 0x8u, c.xmm[4].u[0]);  // 0006C3C1 movss [eax+0x08], xmm4
    c.eax = R32(c.esi + 0x8u);  // 0006C3C6 mov eax, [esi+0x08]
    c.eax = c.eax + 1u;  // 0006C3C9 inc eax
    W32(c.esi + 0x8u, c.eax);  // 0006C3CA mov [esi+0x08], eax
    c.ecx = c.edi;  // 0006C3CD mov ecx, edi
    c.edx = R32(c.ecx);  // 0006C3CF mov edx, [ecx]
    W32(c.esp + 0x108u, c.edx);  // 0006C3D1 mov [esp+0x108], edx
    c.edx = R32(c.ecx + 0x4u);  // 0006C3D8 mov edx, [ecx+0x04]
    W32(c.esp + 0x10Cu, c.edx);  // 0006C3DB mov [esp+0x10C], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006C3E2 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0006C3E5 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x114u, c.ecx);  // 0006C3E8 mov [esp+0x114], ecx
    c.ecx = R32(c.esi + 0x4u);  // 0006C3EF mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0006C3F2 mov ecx, [ecx+0x04]
    W32(c.esp + 0x110u, c.edx);  // 0006C3F5 mov [esp+0x110], edx
    c.edx = R32(c.ecx + 0x54u);  // 0006C3FC mov edx, [ecx+0x54]
    c.edx = c.edx + R32(c.ecx + 0x44u);  // 0006C3FF add edx, [ecx+0x44]
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0006C402 movss [esp+0x54], xmm1
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0006C408 movss [esp+0x50], xmm1
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 0006C40E movss [esp+0x4C], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0006C414 movss [esp+0x48], xmm1
    c.xmm[4] = M128(c.esp + 0x48u);  // 0006C41A movaps xmm4, [esp+0x48]
    c.xmm[5] = c.xmm[4];  // 0006C41F movaps xmm5, xmm4
    c.xmm[4] = c.xmm[3];  // 0006C422 movaps xmm4, xmm3
    MulPs(c.xmm[4], c.xmm[5]);  // 0006C425 mulps xmm4, xmm5
    c.xmm[5] = M128(c.esp + 0x108u);  // 0006C428 movaps xmm5, [esp+0x108]
    AddPs(c.xmm[5], c.xmm[4]);  // 0006C430 addps xmm5, xmm4
    c.eax = c.eax + c.eax * 2;  // 0006C433 lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 4;  // 0006C436 lea eax, [edx+eax*4]
    M128(c.esp + 0x208u) = c.xmm[5];  // 0006C439 movaps [esp+0x208], xmm5
    LoadSS(c, 4, R32(c.esp + 0x208u));  // 0006C441 movss xmm4, dword ptr [esp+0x208]
    W32(c.eax, c.xmm[4].u[0]);  // 0006C44A movss [eax], xmm4
    LoadSS(c, 4, R32(c.esp + 0x20Cu));  // 0006C44E movss xmm4, dword ptr [esp+0x20C]
    W32(c.eax + 0x4u, c.xmm[4].u[0]);  // 0006C457 movss [eax+0x04], xmm4
    LoadSS(c, 4, R32(c.esp + 0x210u));  // 0006C45C movss xmm4, dword ptr [esp+0x210]
    W32(c.eax + 0x8u, c.xmm[4].u[0]);  // 0006C465 movss [eax+0x08], xmm4
    c.edx = R32(c.esi + 0x8u);  // 0006C46A mov edx, [esi+0x08]
    c.edx = c.edx + 1u;  // 0006C46D inc edx
    W32(c.esi + 0x8u, c.edx);  // 0006C46E mov [esi+0x08], edx
    c.eax = c.edx;  // 0006C471 mov eax, edx
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0006C473 movss [esp+0x74], xmm0
    c.ecx = c.edi;  // 0006C479 mov ecx, edi
    c.edx = R32(c.ecx);  // 0006C47B mov edx, [ecx]
    W32(c.esp + 0x128u, c.edx);  // 0006C47D mov [esp+0x128], edx
    c.edx = R32(c.ecx + 0x4u);  // 0006C484 mov edx, [ecx+0x04]
    W32(c.esp + 0x12Cu, c.edx);  // 0006C487 mov [esp+0x12C], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006C48E mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0006C491 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x134u, c.ecx);  // 0006C494 mov [esp+0x134], ecx
    c.ecx = R32(c.esi + 0x4u);  // 0006C49B mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0006C49E mov ecx, [ecx+0x04]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0006C4A1 movss [esp+0x70], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0006C4A7 movss [esp+0x68], xmm0
    W32(c.esp + 0x130u, c.edx);  // 0006C4AD mov [esp+0x130], edx
    c.edx = R32(c.ecx + 0x54u);  // 0006C4B4 mov edx, [ecx+0x54]
    c.edx = c.edx + R32(c.ecx + 0x44u);  // 0006C4B7 add edx, [ecx+0x44]
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 0006C4BA movss [esp+0x6C], xmm2
    c.xmm[4] = M128(c.esp + 0x68u);  // 0006C4C0 movaps xmm4, [esp+0x68]
    c.xmm[5] = c.xmm[4];  // 0006C4C5 movaps xmm5, xmm4
    c.eax = c.eax + c.eax * 2;  // 0006C4C8 lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 4;  // 0006C4CB lea eax, [edx+eax*4]
    c.xmm[4] = c.xmm[3];  // 0006C4CE movaps xmm4, xmm3
    MulPs(c.xmm[4], c.xmm[5]);  // 0006C4D1 mulps xmm4, xmm5
    c.xmm[5] = M128(c.esp + 0x128u);  // 0006C4D4 movaps xmm5, [esp+0x128]
    AddPs(c.xmm[5], c.xmm[4]);  // 0006C4DC addps xmm5, xmm4
    M128(c.esp + 0x1C8u) = c.xmm[5];  // 0006C4DF movaps [esp+0x1C8], xmm5
    LoadSS(c, 4, R32(c.esp + 0x1C8u));  // 0006C4E7 movss xmm4, dword ptr [esp+0x1C8]
    W32(c.eax, c.xmm[4].u[0]);  // 0006C4F0 movss [eax], xmm4
    LoadSS(c, 4, R32(c.esp + 0x1CCu));  // 0006C4F4 movss xmm4, dword ptr [esp+0x1CC]
    W32(c.eax + 0x4u, c.xmm[4].u[0]);  // 0006C4FD movss [eax+0x04], xmm4
    LoadSS(c, 4, R32(c.esp + 0x1D0u));  // 0006C502 movss xmm4, dword ptr [esp+0x1D0]
    W32(c.eax + 0x8u, c.xmm[4].u[0]);  // 0006C50B movss [eax+0x08], xmm4
    c.ecx = R32(c.esi + 0x8u);  // 0006C510 mov ecx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0006C513 inc ecx
    W32(c.esi + 0x8u, c.ecx);  // 0006C514 mov [esi+0x08], ecx
    c.eax = c.ecx;  // 0006C517 mov eax, ecx
    c.ecx = c.edi;  // 0006C519 mov ecx, edi
    c.edx = R32(c.ecx);  // 0006C51B mov edx, [ecx]
    W32(c.esp + 0x148u, c.edx);  // 0006C51D mov [esp+0x148], edx
    c.edx = R32(c.ecx + 0x4u);  // 0006C524 mov edx, [ecx+0x04]
    W32(c.esp + 0x14Cu, c.edx);  // 0006C527 mov [esp+0x14C], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006C52E mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0006C531 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x154u, c.ecx);  // 0006C534 mov [esp+0x154], ecx
    c.ecx = R32(c.esi + 0x4u);  // 0006C53B mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0006C53E mov ecx, [ecx+0x04]
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0006C541 movss [esp+0x90], xmm0
    W32(c.esp + 0x150u, c.edx);  // 0006C54A mov [esp+0x150], edx
    c.edx = R32(c.ecx + 0x54u);  // 0006C551 mov edx, [ecx+0x54]
    c.edx = c.edx + R32(c.ecx + 0x44u);  // 0006C554 add edx, [ecx+0x44]
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 0006C557 movss [esp+0x94], xmm1
    W32(c.esp + 0x8Cu, c.xmm[2].u[0]);  // 0006C560 movss [esp+0x8C], xmm2
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 0006C569 movss [esp+0x88], xmm1
    c.xmm[0] = M128(c.esp + 0x88u);  // 0006C572 movaps xmm0, [esp+0x88]
    MulPs(c.xmm[3], c.xmm[0]);  // 0006C57A mulps xmm3, xmm0
    c.xmm[0] = M128(c.esp + 0x148u);  // 0006C57D movaps xmm0, [esp+0x148]
    AddPs(c.xmm[0], c.xmm[3]);  // 0006C585 addps xmm0, xmm3
    c.eax = c.eax + c.eax * 2;  // 0006C588 lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 4;  // 0006C58B lea eax, [edx+eax*4]
    M128(c.esp + 0x248u) = c.xmm[0];  // 0006C58E movaps [esp+0x248], xmm0
    LoadSS(c, 0, R32(c.esp + 0x248u));  // 0006C596 movss xmm0, dword ptr [esp+0x248]
    W32(c.eax, c.xmm[0].u[0]);  // 0006C59F movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24Cu));  // 0006C5A3 movss xmm0, dword ptr [esp+0x24C]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0006C5AC movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x250u));  // 0006C5B1 movss xmm0, dword ptr [esp+0x250]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0006C5BA movss [eax+0x08], xmm0
    c.eax = R32(c.esi + 0x8u);  // 0006C5BF mov eax, [esi+0x08]
    c.eax = c.eax + 1u;  // 0006C5C2 inc eax
    Push(c, 0xCu);  // 0006C5C3 push 0x0C
    Push(c, 0x4u);  // 0006C5C5 push 0x04
    W32(c.esi + 0x8u, c.eax);  // 0006C5C7 mov [esi+0x08], eax
    CallAt(c, 0x0001D280, 0x0006C5CF);  // 0006C5CA call 0x0001D280
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0006C5CF movss xmm0, dword ptr [esp+0x1C]
    LoadSS(c, 3, R32(0x83EB20u));  // 0006C5D5 movss xmm3, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(0x83EB34u));  // 0006C5DD movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0006C5E5 movss [esp+0xBC], xmm0
    W32(c.esp + 0xB8u, c.xmm[3].u[0]);  // 0006C5EE movss [esp+0xB8], xmm3
    W32(c.esp + 0xB4u, c.xmm[1].u[0]);  // 0006C5F7 movss [esp+0xB4], xmm1
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 0006C600 movss [esp+0xB0], xmm0
    c.xmm[2] = M128(c.esp + 0xB0u);  // 0006C609 movaps xmm2, [esp+0xB0]
    c.xmm[5] = c.xmm[2];  // 0006C611 movaps xmm5, xmm2
    c.xmm[2] = M128(c.esp + 0x1E0u);  // 0006C614 movaps xmm2, [esp+0x1E0]
    c.ecx = c.edi;  // 0006C61C mov ecx, edi
    c.edx = R32(c.ecx);  // 0006C61E mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0006C620 mov eax, [ecx+0x04]
    W32(c.esp + 0x170u, c.edx);  // 0006C623 mov [esp+0x170], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006C62A mov edx, [ecx+0x08]
    W32(c.esp + 0x174u, c.eax);  // 0006C62D mov [esp+0x174], eax
    c.eax = R32(c.ecx + 0xCu);  // 0006C634 mov eax, [ecx+0x0C]
    W32(c.esp + 0x17Cu, c.eax);  // 0006C637 mov [esp+0x17C], eax
    c.eax = R32(c.esi + 0x4u);  // 0006C63E mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0006C641 mov ecx, [eax+0x04]
    c.eax = R32(c.esi + 0x8u);  // 0006C644 mov eax, [esi+0x08]
    W32(c.esp + 0x178u, c.edx);  // 0006C647 mov [esp+0x178], edx
    c.edx = c.eax + c.eax * 2;  // 0006C64E lea edx, [eax+eax*2]
    c.eax = R32(c.ecx + 0x54u);  // 0006C651 mov eax, [ecx+0x54]
    c.eax = c.eax + c.edx * 4;  // 0006C654 lea eax, [eax+edx*4]
    c.eax = c.eax + R32(c.ecx + 0x44u);  // 0006C657 add eax, [ecx+0x44]
    c.xmm[4] = c.xmm[2];  // 0006C65A movaps xmm4, xmm2
    MulPs(c.xmm[4], c.xmm[5]);  // 0006C65D mulps xmm4, xmm5
    c.xmm[5] = M128(c.esp + 0x170u);  // 0006C660 movaps xmm5, [esp+0x170]
    AddPs(c.xmm[5], c.xmm[4]);  // 0006C668 addps xmm5, xmm4
    M128(c.esp + 0x1F0u) = c.xmm[5];  // 0006C66B movaps [esp+0x1F0], xmm5
    LoadSS(c, 4, R32(c.esp + 0x1F0u));  // 0006C673 movss xmm4, dword ptr [esp+0x1F0]
    W32(c.eax, c.xmm[4].u[0]);  // 0006C67C movss [eax], xmm4
    LoadSS(c, 4, R32(c.esp + 0x1F4u));  // 0006C680 movss xmm4, dword ptr [esp+0x1F4]
    W32(c.eax + 0x4u, c.xmm[4].u[0]);  // 0006C689 movss [eax+0x04], xmm4
    LoadSS(c, 4, R32(c.esp + 0x1F8u));  // 0006C68E movss xmm4, dword ptr [esp+0x1F8]
    W32(c.eax + 0x8u, c.xmm[4].u[0]);  // 0006C697 movss [eax+0x08], xmm4
    c.eax = R32(c.esi + 0x8u);  // 0006C69C mov eax, [esi+0x08]
    c.eax = c.eax + 1u;  // 0006C69F inc eax
    W32(c.esi + 0x8u, c.eax);  // 0006C6A0 mov [esi+0x08], eax
    c.ecx = c.edi;  // 0006C6A3 mov ecx, edi
    c.edx = R32(c.ecx);  // 0006C6A5 mov edx, [ecx]
    W32(c.esp + 0x190u, c.edx);  // 0006C6A7 mov [esp+0x190], edx
    c.edx = R32(c.ecx + 0x4u);  // 0006C6AE mov edx, [ecx+0x04]
    W32(c.esp + 0x194u, c.edx);  // 0006C6B1 mov [esp+0x194], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006C6B8 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0006C6BB mov ecx, [ecx+0x0C]
    W32(c.esp + 0x19Cu, c.ecx);  // 0006C6BE mov [esp+0x19C], ecx
    c.ecx = R32(c.esi + 0x4u);  // 0006C6C5 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0006C6C8 mov ecx, [ecx+0x04]
    W32(c.esp + 0x198u, c.edx);  // 0006C6CB mov [esp+0x198], edx
    c.edx = R32(c.ecx + 0x54u);  // 0006C6D2 mov edx, [ecx+0x54]
    c.edx = c.edx + R32(c.ecx + 0x44u);  // 0006C6D5 add edx, [ecx+0x44]
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 0006C6D8 movss [esp+0xDC], xmm0
    W32(c.esp + 0xD8u, c.xmm[3].u[0]);  // 0006C6E1 movss [esp+0xD8], xmm3
    W32(c.esp + 0xD4u, c.xmm[3].u[0]);  // 0006C6EA movss [esp+0xD4], xmm3
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 0006C6F3 movss [esp+0xD0], xmm0
    c.xmm[4] = M128(c.esp + 0xD0u);  // 0006C6FC movaps xmm4, [esp+0xD0]
    c.xmm[5] = c.xmm[4];  // 0006C704 movaps xmm5, xmm4
    c.xmm[4] = c.xmm[2];  // 0006C707 movaps xmm4, xmm2
    MulPs(c.xmm[4], c.xmm[5]);  // 0006C70A mulps xmm4, xmm5
    c.xmm[5] = M128(c.esp + 0x190u);  // 0006C70D movaps xmm5, [esp+0x190]
    AddPs(c.xmm[5], c.xmm[4]);  // 0006C715 addps xmm5, xmm4
    M128(c.esp + 0x230u) = c.xmm[5];  // 0006C718 movaps [esp+0x230], xmm5
    LoadSS(c, 4, R32(c.esp + 0x230u));  // 0006C720 movss xmm4, dword ptr [esp+0x230]
    c.eax = c.eax + c.eax * 2;  // 0006C729 lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 4;  // 0006C72C lea eax, [edx+eax*4]
    W32(c.eax, c.xmm[4].u[0]);  // 0006C72F movss [eax], xmm4
    LoadSS(c, 4, R32(c.esp + 0x234u));  // 0006C733 movss xmm4, dword ptr [esp+0x234]
    W32(c.eax + 0x4u, c.xmm[4].u[0]);  // 0006C73C movss [eax+0x04], xmm4
    LoadSS(c, 4, R32(c.esp + 0x238u));  // 0006C741 movss xmm4, dword ptr [esp+0x238]
    W32(c.eax + 0x8u, c.xmm[4].u[0]);  // 0006C74A movss [eax+0x08], xmm4
    c.edx = R32(c.esi + 0x8u);  // 0006C74F mov edx, [esi+0x08]
    c.edx = c.edx + 1u;  // 0006C752 inc edx
    W32(c.esi + 0x8u, c.edx);  // 0006C753 mov [esi+0x08], edx
    c.eax = c.edx;  // 0006C756 mov eax, edx
    c.ecx = c.edi;  // 0006C758 mov ecx, edi
    c.edx = R32(c.ecx);  // 0006C75A mov edx, [ecx]
    W32(c.esp + 0x14Cu, c.xmm[0].u[0]);  // 0006C75C movss [esp+0x14C], xmm0
    W32(c.esp + 0x148u, c.xmm[1].u[0]);  // 0006C765 movss [esp+0x148], xmm1
    W32(c.esp + 0x144u, c.xmm[1].u[0]);  // 0006C76E movss [esp+0x144], xmm1
    W32(c.esp + 0x140u, c.xmm[0].u[0]);  // 0006C777 movss [esp+0x140], xmm0
    c.xmm[4] = M128(c.esp + 0x140u);  // 0006C780 movaps xmm4, [esp+0x140]
    W32(c.esp + 0x100u, c.edx);  // 0006C788 mov [esp+0x100], edx
    c.edx = R32(c.ecx + 0x4u);  // 0006C78F mov edx, [ecx+0x04]
    c.xmm[5] = c.xmm[4];  // 0006C792 movaps xmm5, xmm4
    c.xmm[4] = c.xmm[2];  // 0006C795 movaps xmm4, xmm2
    W32(c.esp + 0x104u, c.edx);  // 0006C798 mov [esp+0x104], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006C79F mov edx, [ecx+0x08]
    MulPs(c.xmm[4], c.xmm[5]);  // 0006C7A2 mulps xmm4, xmm5
    c.ecx = R32(c.ecx + 0xCu);  // 0006C7A5 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x10Cu, c.ecx);  // 0006C7A8 mov [esp+0x10C], ecx
    c.ecx = R32(c.esi + 0x4u);  // 0006C7AF mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0006C7B2 mov ecx, [ecx+0x04]
    W32(c.esp + 0x108u, c.edx);  // 0006C7B5 mov [esp+0x108], edx
    c.edx = R32(c.ecx + 0x54u);  // 0006C7BC mov edx, [ecx+0x54]
    c.edx = c.edx + R32(c.ecx + 0x44u);  // 0006C7BF add edx, [ecx+0x44]
    c.xmm[5] = M128(c.esp + 0x100u);  // 0006C7C2 movaps xmm5, [esp+0x100]
    c.eax = c.eax + c.eax * 2;  // 0006C7CA lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 4;  // 0006C7CD lea eax, [edx+eax*4]
    AddPs(c.xmm[5], c.xmm[4]);  // 0006C7D0 addps xmm5, xmm4
    M128(c.esp + 0x1B0u) = c.xmm[5];  // 0006C7D3 movaps [esp+0x1B0], xmm5
    LoadSS(c, 4, R32(c.esp + 0x1B0u));  // 0006C7DB movss xmm4, dword ptr [esp+0x1B0]
    W32(c.eax, c.xmm[4].u[0]);  // 0006C7E4 movss [eax], xmm4
    LoadSS(c, 4, R32(c.esp + 0x1B4u));  // 0006C7E8 movss xmm4, dword ptr [esp+0x1B4]
    W32(c.eax + 0x4u, c.xmm[4].u[0]);  // 0006C7F1 movss [eax+0x04], xmm4
    LoadSS(c, 4, R32(c.esp + 0x1B8u));  // 0006C7F6 movss xmm4, dword ptr [esp+0x1B8]
    W32(c.eax + 0x8u, c.xmm[4].u[0]);  // 0006C7FF movss [eax+0x08], xmm4
    c.ecx = R32(c.esi + 0x8u);  // 0006C804 mov ecx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0006C807 inc ecx
    W32(c.esi + 0x8u, c.ecx);  // 0006C808 mov [esi+0x08], ecx
    c.eax = c.ecx;  // 0006C80B mov eax, ecx
    c.ecx = c.edi;  // 0006C80D mov ecx, edi
    c.edx = R32(c.ecx);  // 0006C80F mov edx, [ecx]
    W32(c.esp + 0x120u, c.edx);  // 0006C811 mov [esp+0x120], edx
    c.edx = R32(c.ecx + 0x4u);  // 0006C818 mov edx, [ecx+0x04]
    W32(c.esp + 0x124u, c.edx);  // 0006C81B mov [esp+0x124], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006C822 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0006C825 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x12Cu, c.ecx);  // 0006C828 mov [esp+0x12C], ecx
    c.ecx = R32(c.esi + 0x4u);  // 0006C82F mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0006C832 mov ecx, [ecx+0x04]
    W32(c.esp + 0x18Cu, c.xmm[0].u[0]);  // 0006C835 movss [esp+0x18C], xmm0
    W32(c.esp + 0x180u, c.xmm[0].u[0]);  // 0006C83E movss [esp+0x180], xmm0
    W32(c.esp + 0x128u, c.edx);  // 0006C847 mov [esp+0x128], edx
    c.edx = R32(c.ecx + 0x54u);  // 0006C84E mov edx, [ecx+0x54]
    c.edx = c.edx + R32(c.ecx + 0x44u);  // 0006C851 add edx, [ecx+0x44]
    W32(c.esp + 0x188u, c.xmm[1].u[0]);  // 0006C854 movss [esp+0x188], xmm1
    W32(c.esp + 0x184u, c.xmm[3].u[0]);  // 0006C85D movss [esp+0x184], xmm3
    c.xmm[0] = M128(c.esp + 0x180u);  // 0006C866 movaps xmm0, [esp+0x180]
    MulPs(c.xmm[2], c.xmm[0]);  // 0006C86E mulps xmm2, xmm0
    c.xmm[0] = M128(c.esp + 0x120u);  // 0006C871 movaps xmm0, [esp+0x120]
    AddPs(c.xmm[0], c.xmm[2]);  // 0006C879 addps xmm0, xmm2
    c.eax = c.eax + c.eax * 2;  // 0006C87C lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 4;  // 0006C87F lea eax, [edx+eax*4]
    M128(c.esp + 0x1C0u) = c.xmm[0];  // 0006C882 movaps [esp+0x1C0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1C0u));  // 0006C88A movss xmm0, dword ptr [esp+0x1C0]
    W32(c.eax, c.xmm[0].u[0]);  // 0006C893 movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1C4u));  // 0006C897 movss xmm0, dword ptr [esp+0x1C4]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0006C8A0 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1C8u));  // 0006C8A5 movss xmm0, dword ptr [esp+0x1C8]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0006C8AE movss [eax+0x08], xmm0
    c.eax = R32(c.esi + 0x8u);  // 0006C8B3 mov eax, [esi+0x08]
    c.eax = c.eax + 1u;  // 0006C8B6 inc eax
    Push(c, 0xCu);  // 0006C8B7 push 0x0C
    Push(c, 0x4u);  // 0006C8B9 push 0x04
    W32(c.esi + 0x8u, c.eax);  // 0006C8BB mov [esi+0x08], eax
    CallAt(c, 0x0001D280, 0x0006C8C3);  // 0006C8BE call 0x0001D280
    LoadSS(c, 0, R32(0x83EB34u));  // 0006C8C3 movss xmm0, dword ptr [0x0083EB34]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 0006C8CB movss xmm2, dword ptr [esp+0x24]
    LoadSS(c, 1, R32(0x83EB20u));  // 0006C8D1 movss xmm1, dword ptr [0x0083EB20]
    c.ecx = c.edi;  // 0006C8D9 mov ecx, edi
    c.edx = R32(c.ecx);  // 0006C8DB mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0006C8DD mov eax, [ecx+0x04]
    W32(c.esp + 0x174u, c.xmm[0].u[0]);  // 0006C8E0 movss [esp+0x174], xmm0
    W32(c.esp + 0x170u, c.xmm[2].u[0]);  // 0006C8E9 movss [esp+0x170], xmm2
    W32(c.esp + 0x16Cu, c.xmm[1].u[0]);  // 0006C8F2 movss [esp+0x16C], xmm1
    W32(c.esp + 0x168u, c.xmm[0].u[0]);  // 0006C8FB movss [esp+0x168], xmm0
    c.xmm[3] = M128(c.esp + 0x168u);  // 0006C904 movaps xmm3, [esp+0x168]
    W32(c.esp + 0x28u, c.edx);  // 0006C90C mov [esp+0x28], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006C910 mov edx, [ecx+0x08]
    c.xmm[5] = c.xmm[3];  // 0006C913 movaps xmm5, xmm3
    c.xmm[3] = M128(c.esp + 0x1E8u);  // 0006C916 movaps xmm3, [esp+0x1E8]
    W32(c.esp + 0x2Cu, c.eax);  // 0006C91E mov [esp+0x2C], eax
    c.eax = R32(c.ecx + 0xCu);  // 0006C922 mov eax, [ecx+0x0C]
    c.xmm[4] = c.xmm[3];  // 0006C925 movaps xmm4, xmm3
    MulPs(c.xmm[4], c.xmm[5]);  // 0006C928 mulps xmm4, xmm5
    W32(c.esp + 0x30u, c.edx);  // 0006C92B mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 0006C92F mov [esp+0x34], eax
    c.xmm[5] = M128(c.esp + 0x28u);  // 0006C933 movaps xmm5, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 0006C938 add esp, 0x18
    c.eax = R32(c.esi + 0x4u);  // 0006C93B mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0006C93E mov ecx, [eax+0x04]
    c.eax = R32(c.esi + 0x8u);  // 0006C941 mov eax, [esi+0x08]
    AddPs(c.xmm[5], c.xmm[4]);  // 0006C944 addps xmm5, xmm4
    c.edx = c.eax + c.eax * 2;  // 0006C947 lea edx, [eax+eax*2]
    c.eax = R32(c.ecx + 0x54u);  // 0006C94A mov eax, [ecx+0x54]
    c.eax = c.eax + c.edx * 4;  // 0006C94D lea eax, [eax+edx*4]
    c.eax = c.eax + R32(c.ecx + 0x44u);  // 0006C950 add eax, [ecx+0x44]
    M128(c.esp + 0x1F0u) = c.xmm[5];  // 0006C953 movaps [esp+0x1F0], xmm5
    LoadSS(c, 4, R32(c.esp + 0x1F0u));  // 0006C95B movss xmm4, dword ptr [esp+0x1F0]
    W32(c.eax, c.xmm[4].u[0]);  // 0006C964 movss [eax], xmm4
    LoadSS(c, 4, R32(c.esp + 0x1F4u));  // 0006C968 movss xmm4, dword ptr [esp+0x1F4]
    W32(c.eax + 0x4u, c.xmm[4].u[0]);  // 0006C971 movss [eax+0x04], xmm4
    LoadSS(c, 4, R32(c.esp + 0x1F8u));  // 0006C976 movss xmm4, dword ptr [esp+0x1F8]
    W32(c.eax + 0x8u, c.xmm[4].u[0]);  // 0006C97F movss [eax+0x08], xmm4
    c.ecx = R32(c.esi + 0x8u);  // 0006C984 mov ecx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0006C987 inc ecx
    W32(c.esi + 0x8u, c.ecx);  // 0006C988 mov [esi+0x08], ecx
    c.eax = c.ecx;  // 0006C98B mov eax, ecx
    c.ecx = c.edi;  // 0006C98D mov ecx, edi
    c.edx = R32(c.ecx);  // 0006C98F mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 0006C991 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 0006C995 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0006C998 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006C99C mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0006C99F mov ecx, [ecx+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0006C9A2 mov [esp+0x3C], ecx
    c.ecx = R32(c.esi + 0x4u);  // 0006C9A6 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0006C9A9 mov ecx, [ecx+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0006C9AC mov [esp+0x38], edx
    c.edx = R32(c.ecx + 0x54u);  // 0006C9B0 mov edx, [ecx+0x54]
    c.edx = c.edx + R32(c.ecx + 0x44u);  // 0006C9B3 add edx, [ecx+0x44]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0006C9B6 movss [esp+0x2C], xmm1
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0006C9BC movss [esp+0x28], xmm2
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0006C9C2 movss [esp+0x24], xmm1
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0006C9C8 movss [esp+0x20], xmm1
    c.xmm[4] = M128(c.esp + 0x20u);  // 0006C9CE movaps xmm4, [esp+0x20]
    c.xmm[5] = c.xmm[4];  // 0006C9D3 movaps xmm5, xmm4
    c.eax = c.eax + c.eax * 2;  // 0006C9D6 lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 4;  // 0006C9D9 lea eax, [edx+eax*4]
    c.xmm[4] = c.xmm[3];  // 0006C9DC movaps xmm4, xmm3
    MulPs(c.xmm[4], c.xmm[5]);  // 0006C9DF mulps xmm4, xmm5
    c.xmm[5] = M128(c.esp + 0x30u);  // 0006C9E2 movaps xmm5, [esp+0x30]
    AddPs(c.xmm[5], c.xmm[4]);  // 0006C9E7 addps xmm5, xmm4
    M128(c.esp + 0x210u) = c.xmm[5];  // 0006C9EA movaps [esp+0x210], xmm5
    LoadSS(c, 4, R32(c.esp + 0x210u));  // 0006C9F2 movss xmm4, dword ptr [esp+0x210]
    W32(c.eax, c.xmm[4].u[0]);  // 0006C9FB movss [eax], xmm4
    LoadSS(c, 4, R32(c.esp + 0x214u));  // 0006C9FF movss xmm4, dword ptr [esp+0x214]
    W32(c.eax + 0x4u, c.xmm[4].u[0]);  // 0006CA08 movss [eax+0x04], xmm4
    LoadSS(c, 4, R32(c.esp + 0x218u));  // 0006CA0D movss xmm4, dword ptr [esp+0x218]
    W32(c.eax + 0x8u, c.xmm[4].u[0]);  // 0006CA16 movss [eax+0x08], xmm4
    c.eax = R32(c.esi + 0x8u);  // 0006CA1B mov eax, [esi+0x08]
    c.eax = c.eax + 1u;  // 0006CA1E inc eax
    W32(c.esi + 0x8u, c.eax);  // 0006CA1F mov [esi+0x08], eax
    c.ecx = c.edi;  // 0006CA22 mov ecx, edi
    c.edx = R32(c.ecx);  // 0006CA24 mov edx, [ecx]
    W32(c.esp + 0x70u, c.edx);  // 0006CA26 mov [esp+0x70], edx
    c.edx = R32(c.ecx + 0x4u);  // 0006CA2A mov edx, [ecx+0x04]
    W32(c.esp + 0x74u, c.edx);  // 0006CA2D mov [esp+0x74], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006CA31 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0006CA34 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x7Cu, c.ecx);  // 0006CA37 mov [esp+0x7C], ecx
    c.ecx = R32(c.esi + 0x4u);  // 0006CA3B mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0006CA3E mov ecx, [ecx+0x04]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0006CA41 movss [esp+0x5C], xmm0
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 0006CA47 movss [esp+0x58], xmm2
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0006CA4D movss [esp+0x54], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0006CA53 movss [esp+0x50], xmm0
    c.xmm[4] = M128(c.esp + 0x50u);  // 0006CA59 movaps xmm4, [esp+0x50]
    W32(c.esp + 0x78u, c.edx);  // 0006CA5E mov [esp+0x78], edx
    c.edx = R32(c.ecx + 0x54u);  // 0006CA62 mov edx, [ecx+0x54]
    c.edx = c.edx + R32(c.ecx + 0x44u);  // 0006CA65 add edx, [ecx+0x44]
    c.xmm[5] = c.xmm[4];  // 0006CA68 movaps xmm5, xmm4
    c.xmm[4] = c.xmm[3];  // 0006CA6B movaps xmm4, xmm3
    MulPs(c.xmm[4], c.xmm[5]);  // 0006CA6E mulps xmm4, xmm5
    c.xmm[5] = M128(c.esp + 0x70u);  // 0006CA71 movaps xmm5, [esp+0x70]
    c.eax = c.eax + c.eax * 2;  // 0006CA76 lea eax, [eax+eax*2]
    AddPs(c.xmm[5], c.xmm[4]);  // 0006CA79 addps xmm5, xmm4
    M128(c.esp + 0x230u) = c.xmm[5];  // 0006CA7C movaps [esp+0x230], xmm5
    c.eax = c.edx + c.eax * 4;  // 0006CA84 lea eax, [edx+eax*4]
    LoadSS(c, 4, R32(c.esp + 0x230u));  // 0006CA87 movss xmm4, dword ptr [esp+0x230]
    W32(c.eax, c.xmm[4].u[0]);  // 0006CA90 movss [eax], xmm4
    LoadSS(c, 4, R32(c.esp + 0x234u));  // 0006CA94 movss xmm4, dword ptr [esp+0x234]
    W32(c.eax + 0x4u, c.xmm[4].u[0]);  // 0006CA9D movss [eax+0x04], xmm4
    LoadSS(c, 4, R32(c.esp + 0x238u));  // 0006CAA2 movss xmm4, dword ptr [esp+0x238]
    W32(c.eax + 0x8u, c.xmm[4].u[0]);  // 0006CAAB movss [eax+0x08], xmm4
    c.edx = R32(c.esi + 0x8u);  // 0006CAB0 mov edx, [esi+0x08]
    c.edx = c.edx + 1u;  // 0006CAB3 inc edx
    W32(c.esi + 0x8u, c.edx);  // 0006CAB4 mov [esi+0x08], edx
    c.eax = c.edx;  // 0006CAB7 mov eax, edx
    c.ecx = c.edi;  // 0006CAB9 mov ecx, edi
    c.edx = R32(c.ecx);  // 0006CABB mov edx, [ecx]
    W32(c.esp + 0xB0u, c.edx);  // 0006CABD mov [esp+0xB0], edx
    c.edx = R32(c.ecx + 0x4u);  // 0006CAC4 mov edx, [ecx+0x04]
    W32(c.esp + 0xB4u, c.edx);  // 0006CAC7 mov [esp+0xB4], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006CACE mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0006CAD1 mov ecx, [ecx+0x0C]
    W32(c.esp + 0xBCu, c.ecx);  // 0006CAD4 mov [esp+0xBC], ecx
    c.ecx = R32(c.esi + 0x4u);  // 0006CADB mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0006CADE mov ecx, [ecx+0x04]
    W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 0006CAE1 movss [esp+0x9C], xmm1
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 0006CAEA movss [esp+0x90], xmm1
    W32(c.esp + 0xB8u, c.edx);  // 0006CAF3 mov [esp+0xB8], edx
    c.edx = R32(c.ecx + 0x54u);  // 0006CAFA mov edx, [ecx+0x54]
    c.edx = c.edx + R32(c.ecx + 0x44u);  // 0006CAFD add edx, [ecx+0x44]
    W32(c.esp + 0x98u, c.xmm[2].u[0]);  // 0006CB00 movss [esp+0x98], xmm2
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0006CB09 movss [esp+0x94], xmm0
    c.xmm[1] = M128(c.esp + 0x90u);  // 0006CB12 movaps xmm1, [esp+0x90]
    MulPs(c.xmm[3], c.xmm[1]);  // 0006CB1A mulps xmm3, xmm1
    c.xmm[1] = M128(c.esp + 0xB0u);  // 0006CB1D movaps xmm1, [esp+0xB0]
    AddPs(c.xmm[1], c.xmm[3]);  // 0006CB25 addps xmm1, xmm3
    M128(c.esp + 0x250u) = c.xmm[1];  // 0006CB28 movaps [esp+0x250], xmm1
    LoadSS(c, 1, R32(c.esp + 0x250u));  // 0006CB30 movss xmm1, dword ptr [esp+0x250]
    c.eax = c.eax + c.eax * 2;  // 0006CB39 lea eax, [eax+eax*2]
    c.eax = c.edx + c.eax * 4;  // 0006CB3C lea eax, [edx+eax*4]
    W32(c.eax, c.xmm[1].u[0]);  // 0006CB3F movss [eax], xmm1
    LoadSS(c, 1, R32(c.esp + 0x254u));  // 0006CB43 movss xmm1, dword ptr [esp+0x254]
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 0006CB4C movss [eax+0x04], xmm1
    LoadSS(c, 1, R32(c.esp + 0x258u));  // 0006CB51 movss xmm1, dword ptr [esp+0x258]
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 0006CB5A movss [eax+0x08], xmm1
    c.ecx = R32(c.esi + 0x8u);  // 0006CB5F mov ecx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0006CB62 inc ecx
    c.ebx = c.ebx - 1u;  // 0006CB63 dec ebx
    ua = c.ebx;
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0006CB64 mulss xmm2, xmm0
    W32(c.esi + 0x8u, c.ecx);  // 0006CB68 mov [esi+0x08], ecx
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 0006CB6B movss [esp+0x0C], xmm2
    if (ua != 0) goto loc_0006C2F0;  // 0006CB71 jnz 0x0006C2F0
    c.ebx = Pop(c);  // 0006CB77 pop ebx
    c.esp = c.ebp;  // 0006CB78 mov esp, ebp
    c.ebp = Pop(c);  // 0006CB7A pop ebp
    return Ret(c);  // 0006CB7B ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0006C2B0) { decomp::exact::nglDebugMesh_AddBox(ctx); }
