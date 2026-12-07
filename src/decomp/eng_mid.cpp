// Middle-sized engine functions: anim scripts, vector inserts, texture freeing, effect systems and their random
// ranges, physics constants and the collision world's layout.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Actor_ResetMoveState: an actor's movement state (esi) reset: its blocks and slots cleared and its vectors set from the constants 0x82e290 and 0x82e110
void Actor_ResetMoveState(X86Context& c) {
    Push(c, c.esi);  // 00026750 push esi
    Push(c, c.edi);  // 00026751 push edi
    c.edx = R32(0x82E290u);  // 00026752 mov edx, [0x0082E290]
    c.xmm[0] = X86Xmm{};  // 00026758 xorps xmm0, xmm0
    c.ecx = c.eax;  // 0002675B mov ecx, eax
    W32(c.ecx, c.edx);  // 0002675D mov [ecx], edx
    c.edx = R32(0x82E294u);  // 0002675F mov edx, [0x0082E294]
    W32(c.ecx + 0x4u, c.edx);  // 00026765 mov [ecx+0x04], edx
    c.edx = R32(0x82E298u);  // 00026768 mov edx, [0x0082E298]
    W32(c.ecx + 0x8u, c.edx);  // 0002676E mov [ecx+0x08], edx
    c.edx = R32(0x82E29Cu);  // 00026771 mov edx, [0x0082E29C]
    W32(c.ecx + 0xCu, c.edx);  // 00026777 mov [ecx+0x0C], edx
    c.edx = R32(0x82E110u);  // 0002677A mov edx, [0x0082E110]
    c.ecx = c.eax + 0x10u;  // 00026780 lea ecx, [eax+0x10]
    W32(c.ecx, c.edx);  // 00026783 mov [ecx], edx
    c.edx = R32(0x82E114u);  // 00026785 mov edx, [0x0082E114]
    W32(c.ecx + 0x4u, c.edx);  // 0002678B mov [ecx+0x04], edx
    c.edx = R32(0x82E118u);  // 0002678E mov edx, [0x0082E118]
    W32(c.ecx + 0x8u, c.edx);  // 00026794 mov [ecx+0x08], edx
    c.edx = R32(0x82E11Cu);  // 00026797 mov edx, [0x0082E11C]
    W32(c.ecx + 0xCu, c.edx);  // 0002679D mov [ecx+0x0C], edx
    c.ecx = 0u;  // 000267A0 xor ecx, ecx
    W32(c.eax + 0x20u, c.ecx);  // 000267A2 mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.ecx);  // 000267A5 mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.ecx);  // 000267A8 mov [eax+0x28], ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 000267AB mov [eax+0x2C], ecx
    W32(c.eax + 0x30u, c.ecx);  // 000267AE mov [eax+0x30], ecx
    W32(c.eax + 0x34u, c.ecx);  // 000267B1 mov [eax+0x34], ecx
    W32(c.eax + 0x38u, c.ecx);  // 000267B4 mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 000267B7 mov [eax+0x3C], ecx
    W32(c.eax + 0x40u, c.ecx);  // 000267BA mov [eax+0x40], ecx
    W32(c.eax + 0x44u, c.ecx);  // 000267BD mov [eax+0x44], ecx
    W32(c.eax + 0x48u, c.ecx);  // 000267C0 mov [eax+0x48], ecx
    W32(c.eax + 0x4Cu, c.xmm[0].u[0]);  // 000267C3 movss [eax+0x4C], xmm0
    W32(c.eax + 0x50u, c.ecx);  // 000267C8 mov [eax+0x50], ecx
    W32(c.eax + 0x54u, c.ecx);  // 000267CB mov [eax+0x54], ecx
    W32(c.eax + 0x58u, c.ecx);  // 000267CE mov [eax+0x58], ecx
    W32(c.eax + 0x5Cu, c.ecx);  // 000267D1 mov [eax+0x5C], ecx
    W32(c.eax + 0x60u, c.ecx);  // 000267D4 mov [eax+0x60], ecx
    W32(c.eax + 0x6Cu, c.xmm[0].u[0]);  // 000267D7 movss [eax+0x6C], xmm0
    W32(c.eax + 0x68u, c.xmm[0].u[0]);  // 000267DC movss [eax+0x68], xmm0
    W32(c.eax + 0x64u, c.xmm[0].u[0]);  // 000267E1 movss [eax+0x64], xmm0
    W32(c.eax + 0x70u, c.ecx);  // 000267E6 mov [eax+0x70], ecx
    W32(c.eax + 0x74u, c.xmm[0].u[0]);  // 000267E9 movss [eax+0x74], xmm0
    W32(c.eax + 0x78u, c.ecx);  // 000267EE mov [eax+0x78], ecx
    W32(c.eax + 0x7Cu, c.ecx);  // 000267F1 mov [eax+0x7C], ecx
    W32(c.eax + 0x80u, c.ecx);  // 000267F4 mov [eax+0x80], ecx
    W32(c.eax + 0x84u, c.ecx);  // 000267FA mov [eax+0x84], ecx
    W32(c.eax + 0x88u, c.xmm[0].u[0]);  // 00026800 movss [eax+0x88], xmm0
    W8(c.eax + 0x8Cu, uint8_t((c.ecx & 0xFF)));  // 00026808 mov byte ptr [eax+0x8C], cl
    W32(c.eax + 0x90u, c.ecx);  // 0002680E mov [eax+0x90], ecx
    W32(c.eax + 0x94u, c.ecx);  // 00026814 mov [eax+0x94], ecx
    W32(c.eax + 0x98u, c.ecx);  // 0002681A mov [eax+0x98], ecx
    W32(c.eax + 0xA4u, c.xmm[0].u[0]);  // 00026820 movss [eax+0xA4], xmm0
    W32(c.eax + 0xA0u, c.xmm[0].u[0]);  // 00026828 movss [eax+0xA0], xmm0
    W32(c.eax + 0x9Cu, c.xmm[0].u[0]);  // 00026830 movss [eax+0x9C], xmm0
    W32(c.eax + 0xA8u, c.ecx);  // 00026838 mov [eax+0xA8], ecx
    W32(c.eax + 0xACu, c.xmm[0].u[0]);  // 0002683E movss [eax+0xAC], xmm0
    W32(c.eax + 0xB0u, c.ecx);  // 00026846 mov [eax+0xB0], ecx
    W32(c.eax + 0xB4u, c.ecx);  // 0002684C mov [eax+0xB4], ecx
    W32(c.eax + 0xB8u, c.ecx);  // 00026852 mov [eax+0xB8], ecx
    W32(c.eax + 0xBCu, c.xmm[0].u[0]);  // 00026858 movss [eax+0xBC], xmm0
    W32(c.eax + 0xC0u, c.ecx);  // 00026860 mov [eax+0xC0], ecx
    W32(c.eax + 0xC4u, c.ecx);  // 00026866 mov [eax+0xC4], ecx
    W32(c.eax + 0xE8u, c.ecx);  // 0002686C mov [eax+0xE8], ecx
    W32(c.eax + 0xECu, c.ecx);  // 00026872 mov [eax+0xEC], ecx
    W32(c.eax + 0xF0u, c.ecx);  // 00026878 mov [eax+0xF0], ecx
    W32(c.eax + 0xF4u, c.ecx);  // 0002687E mov [eax+0xF4], ecx
    W32(c.eax + 0xF8u, c.ecx);  // 00026884 mov [eax+0xF8], ecx
    W32(c.eax + 0xFCu, c.ecx);  // 0002688A mov [eax+0xFC], ecx
    W32(c.eax + 0xC8u, c.ecx);  // 00026890 mov [eax+0xC8], ecx
    W32(c.eax + 0xD8u, c.ecx);  // 00026896 mov [eax+0xD8], ecx
    W32(c.eax + 0xCCu, c.ecx);  // 0002689C mov [eax+0xCC], ecx
    W32(c.eax + 0xDCu, c.ecx);  // 000268A2 mov [eax+0xDC], ecx
    W32(c.eax + 0xD0u, c.ecx);  // 000268A8 mov [eax+0xD0], ecx
    W32(c.eax + 0xE0u, c.ecx);  // 000268AE mov [eax+0xE0], ecx
    W32(c.eax + 0xD4u, c.ecx);  // 000268B4 mov [eax+0xD4], ecx
    W32(c.eax + 0xE4u, c.ecx);  // 000268BA mov [eax+0xE4], ecx
    W32(c.eax + 0x100u, c.ecx);  // 000268C0 mov [eax+0x100], ecx
    W32(c.eax + 0x104u, c.ecx);  // 000268C6 mov [eax+0x104], ecx
    W32(c.eax + 0x108u, c.ecx);  // 000268CC mov [eax+0x108], ecx
    W32(c.eax + 0x10Cu, c.ecx);  // 000268D2 mov [eax+0x10C], ecx
    c.edx = c.eax + 0x280u;  // 000268D8 lea edx, [eax+0x280]
    c.esi = 0x5Cu;  // 000268DE mov esi, 0x5C
loc_000268E3:
    W32(c.edx - 0x170u, c.ecx);  // 000268E3 mov [edx-0x170], ecx
    W32(c.edx, c.ecx);  // 000268E9 mov [edx], ecx
    c.edx = c.edx + 0x4u;  // 000268EB add edx, 0x04
    c.esi = c.esi - 1u;  // 000268EE dec esi
    if (c.esi != 0) goto loc_000268E3;  // 000268EF jnz 0x000268E3
    W32(c.eax + 0x3F0u, c.ecx);  // 000268F1 mov [eax+0x3F0], ecx
    W32(c.eax + 0x400u, c.ecx);  // 000268F7 mov [eax+0x400], ecx
    W32(c.eax + 0x3F4u, c.ecx);  // 000268FD mov [eax+0x3F4], ecx
    W32(c.eax + 0x404u, c.ecx);  // 00026903 mov [eax+0x404], ecx
    W32(c.eax + 0x400u, c.ecx);  // 00026909 mov [eax+0x400], ecx
    W32(c.eax + 0x404u, c.ecx);  // 0002690F mov [eax+0x404], ecx
    W32(c.eax + 0x408u, c.ecx);  // 00026915 mov [eax+0x408], ecx
    W32(c.eax + 0x40Cu, c.ecx);  // 0002691B mov [eax+0x40C], ecx
    W32(c.eax + 0x410u, c.ecx);  // 00026921 mov [eax+0x410], ecx
    W32(c.eax + 0x414u, c.ecx);  // 00026927 mov [eax+0x414], ecx
    W32(c.eax + 0x418u, c.ecx);  // 0002692D mov [eax+0x418], ecx
    W32(c.eax + 0x41Cu, c.ecx);  // 00026933 mov [eax+0x41C], ecx
    W32(c.eax + 0x410u, c.xmm[0].u[0]);  // 00026939 movss [eax+0x410], xmm0
    W32(c.eax + 0x40Cu, c.xmm[0].u[0]);  // 00026941 movss [eax+0x40C], xmm0
    W32(c.eax + 0x408u, c.xmm[0].u[0]);  // 00026949 movss [eax+0x408], xmm0
    W32(c.eax + 0x41Cu, c.xmm[0].u[0]);  // 00026951 movss [eax+0x41C], xmm0
    W32(c.eax + 0x418u, c.xmm[0].u[0]);  // 00026959 movss [eax+0x418], xmm0
    W32(c.eax + 0x414u, c.xmm[0].u[0]);  // 00026961 movss [eax+0x414], xmm0
    W32(c.eax + 0x420u, c.ecx);  // 00026969 mov [eax+0x420], ecx
    W32(c.eax + 0x424u, c.ecx);  // 0002696F mov [eax+0x424], ecx
    W32(c.eax + 0x42Cu, c.ecx);  // 00026975 mov [eax+0x42C], ecx
    W32(c.eax + 0x430u, c.xmm[0].u[0]);  // 0002697B movss [eax+0x430], xmm0
    W32(c.eax + 0x434u, c.xmm[0].u[0]);  // 00026983 movss [eax+0x434], xmm0
    W32(c.eax + 0x438u, c.xmm[0].u[0]);  // 0002698B movss [eax+0x438], xmm0
    W32(c.eax + 0x43Cu, c.xmm[0].u[0]);  // 00026993 movss [eax+0x43C], xmm0
    W32(c.eax + 0x440u, c.xmm[0].u[0]);  // 0002699B movss [eax+0x440], xmm0
    W32(c.eax + 0x444u, c.xmm[0].u[0]);  // 000269A3 movss [eax+0x444], xmm0
    W32(c.eax + 0x448u, c.xmm[0].u[0]);  // 000269AB movss [eax+0x448], xmm0
    W32(c.eax + 0x44Cu, c.xmm[0].u[0]);  // 000269B3 movss [eax+0x44C], xmm0
    W32(c.eax + 0x450u, c.xmm[0].u[0]);  // 000269BB movss [eax+0x450], xmm0
    W32(c.eax + 0x454u, c.xmm[0].u[0]);  // 000269C3 movss [eax+0x454], xmm0
    W32(c.eax + 0x458u, c.xmm[0].u[0]);  // 000269CB movss [eax+0x458], xmm0
    W32(c.eax + 0x45Cu, c.xmm[0].u[0]);  // 000269D3 movss [eax+0x45C], xmm0
    W32(c.eax + 0x460u, c.ecx);  // 000269DB mov [eax+0x460], ecx
    W32(c.eax + 0x464u, c.ecx);  // 000269E1 mov [eax+0x464], ecx
    W32(c.eax + 0x468u, c.ecx);  // 000269E7 mov [eax+0x468], ecx
    W32(c.eax + 0x474u, c.xmm[0].u[0]);  // 000269ED movss [eax+0x474], xmm0
    W32(c.eax + 0x470u, c.xmm[0].u[0]);  // 000269F5 movss [eax+0x470], xmm0
    W32(c.eax + 0x46Cu, c.xmm[0].u[0]);  // 000269FD movss [eax+0x46C], xmm0
    W32(c.eax + 0x478u, c.xmm[0].u[0]);  // 00026A05 movss [eax+0x478], xmm0
    W32(c.eax + 0x47Cu, c.ecx);  // 00026A0D mov [eax+0x47C], ecx
    W32(c.eax + 0x480u, c.ecx);  // 00026A13 mov [eax+0x480], ecx
    W32(c.eax + 0x484u, c.ecx);  // 00026A19 mov [eax+0x484], ecx
    c.edi = R32(0x82E290u);  // 00026A1F mov edi, [0x0082E290]
    c.edx = c.eax + 0x490u;  // 00026A25 lea edx, [eax+0x490]
    c.esi = c.edx;  // 00026A2B mov esi, edx
    W32(c.esi, c.edi);  // 00026A2D mov [esi], edi
    c.edi = R32(0x82E294u);  // 00026A2F mov edi, [0x0082E294]
    W32(c.esi + 0x4u, c.edi);  // 00026A35 mov [esi+0x04], edi
    c.edi = R32(0x82E298u);  // 00026A38 mov edi, [0x0082E298]
    W32(c.esi + 0x8u, c.edi);  // 00026A3E mov [esi+0x08], edi
    c.edi = R32(0x82E29Cu);  // 00026A41 mov edi, [0x0082E29C]
    W32(c.esi + 0xCu, c.edi);  // 00026A47 mov [esi+0x0C], edi
    c.edi = R32(0x82E110u);  // 00026A4A mov edi, [0x0082E110]
    c.esi = c.edx + 0x10u;  // 00026A50 lea esi, [edx+0x10]
    W32(c.esi, c.edi);  // 00026A53 mov [esi], edi
    c.edi = R32(0x82E114u);  // 00026A55 mov edi, [0x0082E114]
    W32(c.esi + 0x4u, c.edi);  // 00026A5B mov [esi+0x04], edi
    c.edi = R32(0x82E118u);  // 00026A5E mov edi, [0x0082E118]
    W32(c.esi + 0x8u, c.edi);  // 00026A64 mov [esi+0x08], edi
    c.edi = R32(0x82E11Cu);  // 00026A67 mov edi, [0x0082E11C]
    W32(c.esi + 0xCu, c.edi);  // 00026A6D mov [esi+0x0C], edi
    W32(c.edx + 0x20u, c.xmm[0].u[0]);  // 00026A70 movss [edx+0x20], xmm0
    W32(c.edx + 0x24u, c.ecx);  // 00026A75 mov [edx+0x24], ecx
    W32(c.edx + 0x28u, c.ecx);  // 00026A78 mov [edx+0x28], ecx
    W32(c.edx + 0x2Cu, c.ecx);  // 00026A7B mov [edx+0x2C], ecx
    W32(c.edx + 0x30u, c.ecx);  // 00026A7E mov [edx+0x30], ecx
    W32(c.edx + 0x34u, c.ecx);  // 00026A81 mov [edx+0x34], ecx
    W32(c.edx + 0x38u, c.ecx);  // 00026A84 mov [edx+0x38], ecx
    W8(c.edx + 0x3Cu, uint8_t((c.ecx & 0xFF)));  // 00026A87 mov byte ptr [edx+0x3C], cl
    W8(c.edx + 0x3Du, uint8_t((c.ecx & 0xFF)));  // 00026A8A mov byte ptr [edx+0x3D], cl
    W32(c.eax + 0x4D0u, c.ecx);  // 00026A8D mov [eax+0x4D0], ecx
    W32(c.eax + 0x4D4u, c.ecx);  // 00026A93 mov [eax+0x4D4], ecx
    W32(c.eax + 0x4D8u, c.xmm[0].u[0]);  // 00026A99 movss [eax+0x4D8], xmm0
    W32(c.eax + 0x4DCu, c.xmm[0].u[0]);  // 00026AA1 movss [eax+0x4DC], xmm0
    W32(c.eax + 0x4E0u, c.xmm[0].u[0]);  // 00026AA9 movss [eax+0x4E0], xmm0
    W32(c.eax + 0x4E4u, c.ecx);  // 00026AB1 mov [eax+0x4E4], ecx
    W32(c.eax + 0x4E8u, c.ecx);  // 00026AB7 mov [eax+0x4E8], ecx
    W32(c.eax + 0x4ECu, c.ecx);  // 00026ABD mov [eax+0x4EC], ecx
    W32(c.eax + 0x4F0u, c.xmm[0].u[0]);  // 00026AC3 movss [eax+0x4F0], xmm0
    W32(c.eax + 0x4F4u, c.ecx);  // 00026ACB mov [eax+0x4F4], ecx
    c.edi = Pop(c);  // 00026AD1 pop edi
    W32(c.eax + 0x4F8u, c.ecx);  // 00026AD2 mov [eax+0x4F8], ecx
    W32(c.eax + 0x4FCu, c.ecx);  // 00026AD8 mov [eax+0x4FC], ecx
    c.esi = Pop(c);  // 00026ADE pop esi
    return Ret(c);  // 00026ADF ret
}

// PtrVector_Insert: count copies of a value inserted into a pointer vector at a position (std::vector::insert): in place when it fits, else a new block of the grown size (0x42c10) with the old parts copied around the new ones and the old block freed, under its SEH frame
void PtrVector_Insert(X86Context& c) {
    Push(c, c.ebp);  // 00028C70 push ebp
    c.ebp = c.esp;  // 00028C71 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00028C73 push 0xFFFFFFFF
    Push(c, 0x372910u);  // 00028C75 push 0x372910
    c.eax = R32(c.fs_base);  // 00028C7A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00028C80 push eax
    W32(c.fs_base, c.esp);  // 00028C81 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00028C88 sub esp, 0x40
    Push(c, c.ebx);  // 00028C8B push ebx
    Push(c, c.esi);  // 00028C8C push esi
    Push(c, c.edi);  // 00028C8D push edi
    W32(c.ebp - 0x10u, c.esp);  // 00028C8E mov [ebp-0x10], esp
    c.ebx = c.ecx;  // 00028C91 mov ebx, ecx
    c.esi = c.edx;  // 00028C93 mov esi, edx
    c.eax = R32(c.ebp + 0xCu);  // 00028C95 mov eax, [ebp+0x0C]
    c.ecx = R32(c.eax);  // 00028C98 mov ecx, [eax]
    W32(c.ebp - 0x18u, c.ecx);  // 00028C9A mov [ebp-0x18], ecx
    c.ecx = R32(c.esi + 0x4u);  // 00028C9D mov ecx, [esi+0x04]
    if (c.ecx == 0) {  // 00028CA2 jnz 0x00028CA8
        c.eax = 0u;  // 00028CA4 xor eax, eax
        goto loc_00028CB0;  // 00028CA6 jmp 0x00028CB0
    }
    c.eax = R32(c.esi + 0xCu);  // 00028CA8 mov eax, [esi+0x0C]
    c.eax = c.eax - c.ecx;  // 00028CAB sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00028CAD sar eax, 0x02
loc_00028CB0:
    if (c.ebx == 0) goto loc_00028EBC;  // 00028CB2 jz 0x00028EBC
    if (c.ecx == 0) {  // 00028CBA jnz 0x00028CC0
        c.edx = 0u;  // 00028CBC xor edx, edx
        goto loc_00028CC8;  // 00028CBE jmp 0x00028CC8
    }
    c.edx = R32(c.esi + 0x8u);  // 00028CC0 mov edx, [esi+0x08]
    c.edx = c.edx - c.ecx;  // 00028CC3 sub edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 00028CC5 sar edx, 0x02
loc_00028CC8:
    c.edi = 0x3FFFFFFFu;  // 00028CC8 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.edx;  // 00028CCD sub edi, edx
    if (c.edi < c.ebx) {  // 00028CD1 jnb 0x00028CD8
        CallAt(c, 0x000156F0, 0x00028CD8);  // 00028CD3 call 0x000156F0
    }
    if (c.ecx == 0) {  // 00028CDA jnz 0x00028CE0
        c.edx = 0u;  // 00028CDC xor edx, edx
        goto loc_00028CE8;  // 00028CDE jmp 0x00028CE8
    }
    c.edx = R32(c.esi + 0x8u);  // 00028CE0 mov edx, [esi+0x08]
    c.edx = c.edx - c.ecx;  // 00028CE3 sub edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 00028CE5 sar edx, 0x02
loc_00028CE8:
    c.edx = c.edx + c.ebx;  // 00028CE8 add edx, ebx
    if (c.eax >= c.edx) goto loc_00028DED;  // 00028CEC jnb 0x00028DED
    c.edx = c.eax;  // 00028CF2 mov edx, eax
    c.edx = c.edx >> 1u;  // 00028CF4 shr edx, 0x01
    c.edi = 0x3FFFFFFFu;  // 00028CF6 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.edx;  // 00028CFB sub edi, edx
    if (c.edi < c.eax) {  // 00028CFF jnb 0x00028D05
        c.eax = 0u;  // 00028D01 xor eax, eax
        goto loc_00028D07;  // 00028D03 jmp 0x00028D07
    }
    c.eax = c.eax + c.edx;  // 00028D05 add eax, edx
loc_00028D07:
    if (c.ecx == 0) {  // 00028D09 jnz 0x00028D0F
        c.edx = 0u;  // 00028D0B xor edx, edx
        goto loc_00028D17;  // 00028D0D jmp 0x00028D17
    }
    c.edx = R32(c.esi + 0x8u);  // 00028D0F mov edx, [esi+0x08]
    c.edx = c.edx - c.ecx;  // 00028D12 sub edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 00028D14 sar edx, 0x02
loc_00028D17:
    c.edx = c.edx + c.ebx;  // 00028D17 add edx, ebx
    if (c.eax >= c.edx) goto loc_00028D2F;  // 00028D1B jnb 0x00028D2F
    if (c.ecx == 0) {  // 00028D1F jnz 0x00028D25
        c.eax = 0u;  // 00028D21 xor eax, eax
        goto loc_00028D2D;  // 00028D23 jmp 0x00028D2D
    }
    c.eax = R32(c.esi + 0x8u);  // 00028D25 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 00028D28 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00028D2A sar eax, 0x02
loc_00028D2D:
    c.eax = c.eax + c.ebx;  // 00028D2D add eax, ebx
loc_00028D2F:
    c.eax = c.eax << 2u;  // 00028D2F shl eax, 0x02
    W32(c.ebp - 0x28u, c.eax);  // 00028D32 mov [ebp-0x28], eax
    Push(c, c.eax);  // 00028D35 push eax
    CallAt(c, 0x00042C10, 0x00028D3B);  // 00028D36 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00028D3B add esp, 0x04
    W32(c.ebp - 0x20u, c.eax);  // 00028D3E mov [ebp-0x20], eax
    W32(c.ebp - 0x4u, 0x0u);  // 00028D41 mov dword ptr [ebp-0x04], 0x00
    c.edx = R32(c.ebp + 0x8u);  // 00028D48 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 00028D4B push edx
    Push(c, c.esi);  // 00028D4C push esi
    c.ecx = c.eax;  // 00028D4D mov ecx, eax
    c.edx = R32(c.esi + 0x4u);  // 00028D4F mov edx, [esi+0x04]
    CallAt(c, 0x0001B620, 0x00028D57);  // 00028D52 call 0x0001B620
    c.edi = c.eax;  // 00028D57 mov edi, eax
    W32(c.ebp - 0x24u, c.edi);  // 00028D59 mov [ebp-0x24], edi
    W32(c.ebp - 0x30u, c.edi);  // 00028D5C mov [ebp-0x30], edi
    c.eax = R32(c.ebp - 0x34u);  // 00028D5F mov eax, [ebp-0x34]
    W8(c.ebp - 0x11u, uint8_t((c.eax & 0xFF)));  // 00028D62 mov byte ptr [ebp-0x11], al
    Push(c, c.eax);  // 00028D65 push eax
    Push(c, c.ebx);  // 00028D66 push ebx
    Push(c, c.edi);  // 00028D67 push edi
    c.edx = c.ebp - 0x18u;  // 00028D68 lea edx, [ebp-0x18]
    CallAt(c, 0x0001B810, 0x00028D70);  // 00028D6B call 0x0001B810
    c.esp = c.esp + 0xCu;  // 00028D70 add esp, 0x0C
    c.edi = c.edi + c.ebx * 4;  // 00028D73 lea edi, [edi+ebx*4]
    W32(c.ebp - 0x24u, c.edi);  // 00028D76 mov [ebp-0x24], edi
    c.eax = R32(c.esi + 0x8u);  // 00028D79 mov eax, [esi+0x08]
    Push(c, c.eax);  // 00028D7C push eax
    Push(c, c.esi);  // 00028D7D push esi
    c.ecx = c.edi;  // 00028D7E mov ecx, edi
    c.edx = R32(c.ebp + 0x8u);  // 00028D80 mov edx, [ebp+0x08]
    CallAt(c, 0x0001B620, 0x00028D88);  // 00028D83 call 0x0001B620
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00028D88 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.ecx = R32(c.esi + 0x4u);  // 00028D8F mov ecx, [esi+0x04]
    if (c.ecx == 0) {  // 00028D94 jnz 0x00028D9A
        c.eax = 0u;  // 00028D96 xor eax, eax
        goto loc_00028DA2;  // 00028D98 jmp 0x00028DA2
    }
    c.eax = R32(c.esi + 0x8u);  // 00028D9A mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 00028D9D sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00028D9F sar eax, 0x02
loc_00028DA2:
    c.ebx = c.ebx + c.eax;  // 00028DA2 add ebx, eax
    if (c.ecx != 0) {  // 00028DA6 jz 0x00028DB1
        Push(c, c.ecx);  // 00028DA8 push ecx
        CallAt(c, 0x000428D0, 0x00028DAE);  // 00028DA9 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00028DAE add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x28u);  // 00028DB1 mov ecx, [ebp-0x28]
    c.eax = R32(c.ebp - 0x20u);  // 00028DB4 mov eax, [ebp-0x20]
    c.ecx = c.ecx + c.eax;  // 00028DB7 add ecx, eax
    W32(c.esi + 0xCu, c.ecx);  // 00028DB9 mov [esi+0x0C], ecx
    c.edx = c.eax + c.ebx * 4;  // 00028DBC lea edx, [eax+ebx*4]
    W32(c.esi + 0x8u, c.edx);  // 00028DBF mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.eax);  // 00028DC2 mov [esi+0x04], eax
    c.ecx = R32(c.ebp - 0xCu);  // 00028DC5 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00028DC8 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00028DCF pop edi
    c.esi = Pop(c);  // 00028DD0 pop esi
    c.ebx = Pop(c);  // 00028DD1 pop ebx
    c.esp = c.ebp;  // 00028DD2 mov esp, ebp
    c.ebp = Pop(c);  // 00028DD4 pop ebp
    return Ret(c, 0x8);  // 00028DD5 ret 0x08
loc_00028DED:
    c.edx = R32(c.esi + 0x8u);  // 00028DED mov edx, [esi+0x08]
    W32(c.ebp - 0x2Cu, c.edx);  // 00028DF0 mov [ebp-0x2C], edx
    c.ecx = c.edx;  // 00028DF3 mov ecx, edx
    c.edi = R32(c.ebp + 0x8u);  // 00028DF5 mov edi, [ebp+0x08]
    c.ecx = c.ecx - c.edi;  // 00028DF8 sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 00028DFA sar ecx, 0x02
    c.eax = c.ebx * 4;  // 00028DFD lea eax, [ebx*4]
    W32(c.ebp - 0x1Cu, c.eax);  // 00028E04 mov [ebp-0x1C], eax
    if (c.ecx >= c.ebx) goto loc_00028E84;  // 00028E09 jnb 0x00028E84
    c.eax = c.eax + c.edi;  // 00028E0B add eax, edi
    c.ecx = R32(c.ebp - 0x38u);  // 00028E0D mov ecx, [ebp-0x38]
    Push(c, c.ecx);  // 00028E10 push ecx
    Push(c, c.eax);  // 00028E11 push eax
    Push(c, c.edi);  // 00028E12 push edi
    CallAt(c, 0x0001B880, 0x00028E18);  // 00028E13 call 0x0001B880
    c.esp = c.esp + 0xCu;  // 00028E18 add esp, 0x0C
    W32(c.ebp - 0x4u, 0x2u);  // 00028E1B mov dword ptr [ebp-0x04], 0x02
    c.eax = R32(c.esi + 0x8u);  // 00028E22 mov eax, [esi+0x08]
    c.edx = c.eax;  // 00028E25 mov edx, eax
    c.edx = c.edx - c.edi;  // 00028E27 sub edx, edi
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 00028E29 sar edx, 0x02
    c.ebx = c.ebx - c.edx;  // 00028E2C sub ebx, edx
    W32(c.ebp - 0x3Cu, c.ebx);  // 00028E2E mov [ebp-0x3C], ebx
    W32(c.ebp - 0x40u, c.eax);  // 00028E31 mov [ebp-0x40], eax
    W32(c.ebp - 0x44u, c.eax);  // 00028E34 mov [ebp-0x44], eax
    c.ecx = R32(c.ebp - 0x48u);  // 00028E37 mov ecx, [ebp-0x48]
    W8(c.ebp - 0x12u, uint8_t((c.ecx & 0xFF)));  // 00028E3A mov byte ptr [ebp-0x12], cl
    Push(c, c.ecx);  // 00028E3D push ecx
    Push(c, c.ebx);  // 00028E3E push ebx
    Push(c, c.eax);  // 00028E3F push eax
    c.edx = c.ebp - 0x18u;  // 00028E40 lea edx, [ebp-0x18]
    CallAt(c, 0x0001B810, 0x00028E48);  // 00028E43 call 0x0001B810
    c.esp = c.esp + 0xCu;  // 00028E48 add esp, 0x0C
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00028E4B mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.eax = R32(c.ebp - 0x1Cu);  // 00028E52 mov eax, [ebp-0x1C]
    c.edx = R32(c.esi + 0x8u);  // 00028E55 mov edx, [esi+0x08]
    c.edx = c.edx + c.eax;  // 00028E58 add edx, eax
    W32(c.esi + 0x8u, c.edx);  // 00028E5A mov [esi+0x08], edx
    c.esi = c.edx;  // 00028E5D mov esi, edx
    c.esi = c.esi - c.eax;  // 00028E5F sub esi, eax
    if (c.edi == c.esi) goto loc_00028EBC;  // 00028E63 jz 0x00028EBC
loc_00028E65:
    c.eax = R32(c.ebp - 0x18u);  // 00028E65 mov eax, [ebp-0x18]
    W32(c.edi, c.eax);  // 00028E68 mov [edi], eax
    c.edi = c.edi + 0x4u;  // 00028E6A add edi, 0x04
    if (c.edi != c.esi) goto loc_00028E65;  // 00028E6F jnz 0x00028E65
    c.ecx = R32(c.ebp - 0xCu);  // 00028E71 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00028E74 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00028E7B pop edi
    c.esi = Pop(c);  // 00028E7C pop esi
    c.ebx = Pop(c);  // 00028E7D pop ebx
    c.esp = c.ebp;  // 00028E7E mov esp, ebp
    c.ebp = Pop(c);  // 00028E80 pop ebp
    return Ret(c, 0x8);  // 00028E81 ret 0x08
loc_00028E84:
    c.ebx = c.edx;  // 00028E84 mov ebx, edx
    c.ebx = c.ebx - c.eax;  // 00028E86 sub ebx, eax
    c.ecx = R32(c.ebp - 0x4Cu);  // 00028E88 mov ecx, [ebp-0x4C]
    Push(c, c.ecx);  // 00028E8B push ecx
    Push(c, c.edx);  // 00028E8C push edx
    Push(c, c.ebx);  // 00028E8D push ebx
    CallAt(c, 0x0001B880, 0x00028E93);  // 00028E8E call 0x0001B880
    c.esp = c.esp + 0xCu;  // 00028E93 add esp, 0x0C
    W32(c.esi + 0x8u, c.eax);  // 00028E96 mov [esi+0x08], eax
    c.eax = R32(c.ebp - 0x2Cu);  // 00028E99 mov eax, [ebp-0x2C]
    c.ecx = c.ebx;  // 00028E9C mov ecx, ebx
    c.edx = c.edi;  // 00028E9E mov edx, edi
    CallAt(c, 0x0001B640, 0x00028EA5);  // 00028EA0 call 0x0001B640
    c.edx = R32(c.ebp - 0x1Cu);  // 00028EA5 mov edx, [ebp-0x1C]
    c.eax = c.edx + c.edi * 1;  // 00028EA8 lea eax, [edx+edi*1]
    if (c.edi == c.eax) goto loc_00028EBC;  // 00028EAD jz 0x00028EBC
loc_00028EB0:
    c.ecx = R32(c.ebp - 0x18u);  // 00028EB0 mov ecx, [ebp-0x18]
    W32(c.edi, c.ecx);  // 00028EB3 mov [edi], ecx
    c.edi = c.edi + 0x4u;  // 00028EB5 add edi, 0x04
    if (c.edi != c.eax) goto loc_00028EB0;  // 00028EBA jnz 0x00028EB0
loc_00028EBC:
    c.ecx = R32(c.ebp - 0xCu);  // 00028EBC mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00028EBF mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00028EC6 pop edi
    c.esi = Pop(c);  // 00028EC7 pop esi
    c.ebx = Pop(c);  // 00028EC8 pop ebx
    c.esp = c.ebp;  // 00028EC9 mov esp, ebp
    c.ebp = Pop(c);  // 00028ECB pop ebp
    return Ret(c, 0x8);  // 00028ECC ret 0x08
}

// FxSystem_Update: an effect system's frame: its parameters swapped (0x94990), the time kept at 0x909998, its emitters updated and finished (0x9c7b0, 0x9c730), new emitters added (0x9f2d0) with their matrices (0x972c0)
void FxSystem_Update(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x20u;  // 00094C60 sub esp, 0x20
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 00094C63 movss xmm2, dword ptr [esp+0x24]
    c.xmm[1] = X86Xmm{};  // 00094C69 xorps xmm1, xmm1
    Push(c, c.esi);  // 00094C6C push esi
    c.esi = c.ecx;  // 00094C6D mov esi, ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x40u);  // 00094C6F subss xmm2, [esi+0x40]
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    c.xmm[0] = c.xmm[2];  // 00094C77 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x44u);  // 00094C7A subss xmm0, [esi+0x44]
    c.eax = 0x1u;  // 00094C7F mov eax, 0x01
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 00094C84 movss [esp+0x04], xmm2
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00094C8A movss [esp+0x10], xmm0
    W32(c.esp + 0xCu, c.eax);  // 00094C90 mov [esp+0x0C], eax
    if (fa > fb) goto loc_00094E09;  // 00094C94 jnbe 0x00094E09
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_00094E09;  // 00094C9D jnbe 0x00094E09
    Push(c, c.ebx);  // 00094CA3 push ebx
    Push(c, c.ebp);  // 00094CA4 push ebp
    c.ebp = 0u;  // 00094CA5 xor ebp, ebp
    if (int16_t(uint32_t(R16(c.esi + 0x62u))) > int16_t((c.ebp & 0xFFFF))) {  // 00094CAB jle 0x00094CB2
        CallAt(c, 0x00094990, 0x00094CB2);  // 00094CAD call 0x00094990
    }
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00094CB2 movss xmm0, dword ptr [esp+0x30]
    W32(0x909998u, c.xmm[0].u[0]);  // 00094CB8 movss [0x00909998], xmm0
    c.ebx = R32(c.esi + 0x54u);  // 00094CC0 mov ebx, [esi+0x54]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x5Au)))));  // 00094CC3 movsx eax, word ptr [esi+0x5A]
    c.ecx = c.ebx;  // 00094CC7 mov ecx, ebx
    c.eax = c.ecx + c.eax * 4;  // 00094CC9 lea eax, [ecx+eax*4]
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x30u, c.ebp);  // 00094CCE mov [esp+0x30], ebp
    W32(c.esp + 0x10u, c.ebx);  // 00094CD2 mov [esp+0x10], ebx
    W32(c.esp + 0x28u, c.eax);  // 00094CD6 mov [esp+0x28], eax
    if (ua == ub) goto loc_00094DEA;  // 00094CDA jz 0x00094DEA
    Push(c, c.edi);  // 00094CE0 push edi
loc_00094CE1:
    c.ecx = R32(c.esi + 0x48u);  // 00094CE1 mov ecx, [esi+0x48]
    c.edx = R32(c.ecx + 0x50u);  // 00094CE4 mov edx, [ecx+0x50]
    c.edi = R32(c.ebx);  // 00094CE7 mov edi, [ebx]
    ua = c.edi;
    LoadSS(c, 1, R32(c.edx + c.ebp * 1 + 0x8u));  // 00094CEB movss xmm1, dword ptr [edx+ebp*1+0x08]
    c.eax = c.edx + c.ebp * 1;  // 00094CF1 lea eax, [edx+ebp*1]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00094CF4 movss [esp+0x20], xmm1
    if (ua == 0) goto loc_00094E10;  // 00094CFA jz 0x00094E10
    SetLow16(c.ecx, uint32_t(R16(c.edi + 0xAEu)));  // 00094D00 mov cx, word ptr [edi+0xAE]
    SetLow8(c.edx, (c.ecx & 0xFF));  // 00094D07 mov dl, cl
    SetLow8(c.edx, (c.edx & 0xFF) >> 2u);  // 00094D09 shr dl, 0x02
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 00094D0F jz 0x00094D32
        c.ecx = R32(0x909F60u);  // 00094D11 mov ecx, [0x00909F60]
        Push(c, 0x0u);  // 00094D17 push 0x00
        Push(c, c.edi);  // 00094D19 push edi
        CallAt(c, 0x0009F350, 0x00094D1F);  // 00094D1A call 0x0009F350
        W32(c.ebx, 0x0u);  // 00094D1F mov dword ptr [ebx], 0x00
        W32(c.esp + 0x18u, 0x0u);  // 00094D25 mov dword ptr [esp+0x18], 0x00
        goto loc_00094DCA;  // 00094D2D jmp 0x00094DCA
    }
    c.eax = R32(c.eax + 0x10u);  // 00094D32 mov eax, [eax+0x10]
    if (c.eax != 0) {  // 00094D37 jz 0x00094D62
        W32(c.edi, c.eax);  // 00094D39 mov [edi], eax
        c.eax = R32(c.esp + 0x34u);  // 00094D3B mov eax, [esp+0x34]
        c.ecx = R32(c.esi + 0x48u);  // 00094D3F mov ecx, [esi+0x48]
        Push(c, c.eax);  // 00094D42 push eax
        CallAt(c, 0x000965A0, 0x00094D48);  // 00094D43 call 0x000965A0
        c.ecx = 0u;  // 00094D48 xor ecx, ecx
        SetLow8(c.ecx, (c.eax != 0) ? 1u : 0u);  // 00094D4C setnz cl
        c.edx = 0u;  // 00094D4F xor edx, edx
        SetLow16(c.edx, uint32_t(R16(c.edi + 0xAEu)));  // 00094D51 mov dx, word ptr [edi+0xAE]
        c.edx = c.edx & 0xFFFEu;  // 00094D58 and edx, 0xFFFE
        c.ecx = c.ecx | c.edx;  // 00094D5E or ecx, edx
        goto loc_00094D6E;  // 00094D60 jmp 0x00094D6E
    }
    W32(c.edi, 0x0u);  // 00094D62 mov dword ptr [edi], 0x00
    c.ecx = c.ecx & 0xFFFEu;  // 00094D68 and ecx, 0xFFFE
loc_00094D6E:
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00094D6E movss xmm0, dword ptr [esp+0x10]
    W16(c.edi + 0xAEu, uint16_t((c.ecx & 0xFFFF)));  // 00094D74 mov word ptr [edi+0xAE], cx
    c.eax = R32(c.esi + 0x48u);  // 00094D7B mov eax, [esi+0x48]
    c.ecx = R32(c.eax + 0x50u);  // 00094D7E mov ecx, [eax+0x50]
    c.edx = R32(c.esi + 0x4Cu);  // 00094D81 mov edx, [esi+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + c.ebp * 1 + 0x4u);  // 00094D84 subss xmm0, [ecx+ebp*1+0x04]
    c.ebx = R32(c.ecx + c.ebp * 1 + 0x14u);  // 00094D8A mov ebx, [ecx+ebp*1+0x14]
    c.eax = c.ecx + c.ebp * 1;  // 00094D8E lea eax, [ecx+ebp*1]
    c.ecx = R32(c.esp + 0x1Cu);  // 00094D91 mov ecx, [esp+0x1C]
    c.edx = c.edx & 0x1u;  // 00094D95 and edx, 0x01
    Push(c, c.edx);  // 00094D98 push edx
    Push(c, c.ecx);  // 00094D99 push ecx
    Push(c, c.ecx);  // 00094D9A push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00094D9B movss [esp], xmm0
    Push(c, c.esi);  // 00094DA0 push esi
    Push(c, c.edi);  // 00094DA1 push edi
    c.ecx = c.ebx;  // 00094DA2 mov ecx, ebx
    CallAt(c, 0x0009C7B0, 0x00094DA9);  // 00094DA4 call 0x0009C7B0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00094DA9 movss xmm0, dword ptr [esp+0x10]
    if (c.xmm[0].f[0] >= F(c.esp + 0x20u)) {  // 00094DB4 jb 0x00094DC6
        Push(c, c.edi);  // 00094DB6 push edi
        Push(c, c.esi);  // 00094DB7 push esi
        c.ecx = c.ebx;  // 00094DB8 mov ecx, ebx
        CallAt(c, 0x0009C730, 0x00094DBF);  // 00094DBA call 0x0009C730
        W8(c.edi + 0xAEu, uint8_t(uint32_t(R8(c.edi + 0xAEu)) | 0x4u));  // 00094DBF or byte ptr [edi+0xAE], 0x04
    }
    c.ebx = R32(c.esp + 0x14u);  // 00094DC6 mov ebx, [esp+0x14]
loc_00094DCA:
    c.edi = R32(c.esp + 0x34u);  // 00094DCA mov edi, [esp+0x34]
    c.eax = R32(c.esp + 0x2Cu);  // 00094DCE mov eax, [esp+0x2C]
    c.ebx = c.ebx + 0x4u;  // 00094DD2 add ebx, 0x04
    c.edi = c.edi + 1u;  // 00094DD5 inc edi
    c.ebp = c.ebp + 0x3Cu;  // 00094DD6 add ebp, 0x3C
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x34u, c.edi);  // 00094DDB mov [esp+0x34], edi
    W32(c.esp + 0x14u, c.ebx);  // 00094DDF mov [esp+0x14], ebx
    if (ua != ub) goto loc_00094CE1;  // 00094DE3 jnz 0x00094CE1
    c.edi = Pop(c);  // 00094DE9 pop edi
loc_00094DEA:
    ua = uint32_t(R16(c.esi + 0x62u)); ub = 0x0u;
    c.ebp = Pop(c);  // 00094DEF pop ebp
    c.ebx = Pop(c);  // 00094DF0 pop ebx
    if (int16_t(ua) > int16_t(ub)) {  // 00094DF1 jle 0x00094DFA
        c.ecx = c.esi;  // 00094DF3 mov ecx, esi
        CallAt(c, 0x00094990, 0x00094DFA);  // 00094DF5 call 0x00094990
    }
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00094DFA movss xmm0, dword ptr [esp+0x04]
    c.eax = R32(c.esp + 0xCu);  // 00094E00 mov eax, [esp+0x0C]
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 00094E04 movss [esi+0x44], xmm0
loc_00094E09:
    c.esi = Pop(c);  // 00094E09 pop esi
    c.esp = c.esp + 0x20u;  // 00094E0A add esp, 0x20
    return Ret(c, 0x4);  // 00094E0D ret 0x04
loc_00094E10:
    ua = uint32_t(R8(c.esi + 0x4Cu)); ub = 0x1u;
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00094E14 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00094E19 movss [esp+0x24], xmm0
    if ((ua & ub) != 0) goto loc_00094DCA;  // 00094E1F jnz 0x00094DCA
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00094E21 movss xmm2, dword ptr [esp+0x10]
    if (!(c.xmm[2].f[0] >= c.xmm[0].f[0])) goto loc_00094DCA;  // 00094E2A jb 0x00094DCA
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_00094DCA;  // 00094E2F jbe 0x00094DCA
    c.edi = R32(c.ecx + 0x50u);  // 00094E31 mov edi, [ecx+0x50]
    c.edi = R32(c.edi + c.ebp * 1 + 0xCu);  // 00094E34 mov edi, [edi+ebp*1+0x0C]
    c.ecx = R32(c.ecx + 0x50u);  // 00094E38 mov ecx, [ecx+0x50]
    c.edx = R32(c.eax + 0x10u);  // 00094E3B mov edx, [eax+0x10]
    c.eax = R32(c.eax);  // 00094E3E mov eax, [eax]
    c.edi = c.edi >> 1u;  // 00094E40 shr edi, 0x01
    c.edi = c.edi & 0x1u;  // 00094E42 and edi, 0x01
    Push(c, c.edi);  // 00094E45 push edi
    c.ecx = c.ecx + c.ebp * 1 + 0x18u;  // 00094E46 lea ecx, [ecx+ebp*1+0x18]
    Push(c, c.ecx);  // 00094E4A push ecx
    c.ecx = R32(0x909F60u);  // 00094E4B mov ecx, [0x00909F60]
    Push(c, c.edx);  // 00094E51 push edx
    Push(c, c.eax);  // 00094E52 push eax
    CallAt(c, 0x0009F2D0, 0x00094E58);  // 00094E53 call 0x0009F2D0
    c.edi = c.eax;  // 00094E58 mov edi, eax
    if (c.edi == 0) goto loc_00094DCA;  // 00094E5C jz 0x00094DCA
    if ((uint32_t(R8(c.esi + 0x4Eu)) & 0x1u) == 0) goto loc_00094E86;  // 00094E66 jz 0x00094E86
    c.ecx = R32(c.edi);  // 00094E68 mov ecx, [edi]
    if (c.ecx == 0) goto loc_00094E86;  // 00094E6C jz 0x00094E86
    c.edx = R32(c.ecx);  // 00094E6E mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x10u), 0x00094E73);  // 00094E70 call [edx+0x10]
    if (c.eax != 0) goto loc_00094E86;  // 00094E75 jnz 0x00094E86
    c.ecx = R32(c.edi);  // 00094E77 mov ecx, [edi]
    if (c.ecx == 0) goto loc_00094E86;  // 00094E7B jz 0x00094E86
    c.eax = R32(c.ecx);  // 00094E7D mov eax, [ecx]
    c.edx = c.esi + 0x20u;  // 00094E7F lea edx, [esi+0x20]
    Push(c, c.edx);  // 00094E82 push edx
    CallAt(c, R32(c.eax + 0x14u), 0x00094E86);  // 00094E83 call [eax+0x14]
loc_00094E86:
    Push(c, c.esi);  // 00094E86 push esi
    c.ecx = c.edi;  // 00094E87 mov ecx, edi
    CallAt(c, 0x000972C0, 0x00094E8E);  // 00094E89 call 0x000972C0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00094E8E movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 00094E94 subss xmm0, [esp+0x24]
    W32(c.ebx, c.edi);  // 00094E9A mov [ebx], edi
    c.ecx = R32(c.esi + 0x4Cu);  // 00094E9C mov ecx, [esi+0x4C]
    c.eax = 0u;  // 00094E9F xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x4Cu)));  // 00094EA1 mov ax, word ptr [esi+0x4C]
    Push(c, 0x0u);  // 00094EA5 push 0x00
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00094EA7 movss [esp+0x2C], xmm0
    c.eax = c.eax & 0xFFFFFFFEu;  // 00094EAD and eax, 0xFFFFFFFE
    c.eax = c.eax + 0x2u;  // 00094EB0 add eax, 0x02
    c.eax = c.eax ^ c.ecx;  // 00094EB3 xor eax, ecx
    c.eax = c.eax & 0xFFFEu;  // 00094EB5 and eax, 0xFFFE
    c.ecx = c.ecx ^ c.eax;  // 00094EBA xor ecx, eax
    c.eax = R32(c.esp + 0x2Cu);  // 00094EBC mov eax, [esp+0x2C]
    W32(c.esi + 0x4Cu, c.ecx);  // 00094EC0 mov [esi+0x4C], ecx
    Push(c, c.eax);  // 00094EC3 push eax
    W32(c.edi + 0xB0u, c.xmm[0].u[0]);  // 00094EC4 movss [edi+0xB0], xmm0
    c.ecx = R32(c.esi + 0x48u);  // 00094ECC mov ecx, [esi+0x48]
    c.edx = R32(c.ecx + 0x50u);  // 00094ECF mov edx, [ecx+0x50]
    c.ecx = R32(c.edx + c.ebp * 1 + 0x14u);  // 00094ED2 mov ecx, [edx+ebp*1+0x14]
    Push(c, c.eax);  // 00094ED6 push eax
    Push(c, c.esi);  // 00094ED7 push esi
    Push(c, c.edi);  // 00094ED8 push edi
    CallAt(c, 0x0009C7B0, 0x00094EDE);  // 00094ED9 call 0x0009C7B0
    goto loc_00094DCA;  // 00094EDE jmp 0x00094DCA
}

// apsEffect_Init: an aps effect object set up: its matrix identity (0x1c140), its definition looked up (0x9d000) and its pointer and parameter arrays reserved and filled (0x95b10, 0x95bc0, 0x95a90, 0x95c70)
void apsEffect_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x8BB764u);  // 00095470 mov eax, [0x008BB764]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00095475 movss xmm0, dword ptr [esp+0x08]
    c.esp = c.esp - 0xCu;  // 0009547B sub esp, 0x0C
    Push(c, c.ebx);  // 0009547E push ebx
    Push(c, c.ebp);  // 0009547F push ebp
    Push(c, c.esi);  // 00095480 push esi
    c.esi = c.ecx;  // 00095481 mov esi, ecx
    c.ebp = R32(c.esi + 0x4Cu);  // 00095483 mov ebp, [esi+0x4C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00095486 mov ecx, [esp+0x1C]
    Push(c, c.edi);  // 0009548A push edi
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 0009548B movss [esi+0x40], xmm0
    c.xmm[0] = X86Xmm{};  // 00095490 xorps xmm0, xmm0
    c.ebp = c.ebp & 0xFFFF0000u;  // 00095493 and ebp, 0xFFFF0000
    W32(c.esi + 0x4Cu, c.ebp);  // 00095499 mov [esi+0x4C], ebp
    c.edi = 0u;  // 0009549C xor edi, edi
    Push(c, c.esi);  // 0009549E push esi
    W32(c.esi + 0x64u, c.eax);  // 0009549F mov [esi+0x64], eax
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 000954A2 movss [esi+0x44], xmm0
    W32(c.esi + 0x48u, c.ecx);  // 000954A7 mov [esi+0x48], ecx
    W16(c.esi + 0x4Eu, uint16_t((c.edi & 0xFFFF)));  // 000954AA mov word ptr [esi+0x4E], di
    CallAt(c, 0x0001C140, 0x000954B3);  // 000954AE call 0x0001C140
    c.eax = R32(c.esi + 0x48u);  // 000954B3 mov eax, [esi+0x48]
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x56u)))));  // 000954B6 movsx ebx, word ptr [eax+0x56]
    c.esp = c.esp + 0x4u;  // 000954BA add esp, 0x04
    if (c.ebx != c.edi) goto loc_00095530;  // 000954BF jnz 0x00095530
    c.edx = R32(0x909908u);  // 000954C1 mov edx, [0x00909908]
    c.eax = c.eax + 0x6Cu;  // 000954C7 add eax, 0x6C
    Push(c, c.eax);  // 000954CA push eax
    Push(c, 0x7C5008u);  // 000954CB push 0x7C5008
    Push(c, 0x1u);  // 000954D0 push 0x01
    Push(c, c.edx);  // 000954D2 push edx
    CallAt(c, 0x0009D000, 0x000954D8);  // 000954D3 call 0x0009D000
    c.esp = c.esp + 0x10u;  // 000954D8 add esp, 0x10
loc_000954DB:
    if (int32_t(c.ebx) <= int32_t(c.edi)) goto loc_000954F5;  // 000954DD jle 0x000954F5
    W32(c.esp + 0x24u, c.edi);  // 000954DF mov [esp+0x24], edi
    c.ebp = c.esi + 0x54u;  // 000954E3 lea ebp, [esi+0x54]
loc_000954E6:
    c.eax = c.esp + 0x24u;  // 000954E6 lea eax, [esp+0x24]
    Push(c, c.eax);  // 000954EA push eax
    c.ecx = c.ebp;  // 000954EB mov ecx, ebp
    CallAt(c, 0x00095B10, 0x000954F2);  // 000954ED call 0x00095B10
    c.ebx = c.ebx - 1u;  // 000954F2 dec ebx
    if (c.ebx != 0) goto loc_000954E6;  // 000954F3 jnz 0x000954E6
loc_000954F5:
    c.ecx = R32(c.esi + 0x48u);  // 000954F5 mov ecx, [esi+0x48]
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x5Eu)))));  // 000954F8 movsx ebx, word ptr [ecx+0x5E]
    if (c.ebx == c.edi) goto loc_000955AC;  // 000954FE jz 0x000955AC
    Push(c, c.ebx);  // 00095504 push ebx
    c.ecx = c.esi + 0x5Cu;  // 00095505 lea ecx, [esi+0x5C]
    CallAt(c, 0x00095BC0, 0x0009550D);  // 00095508 call 0x00095BC0
    if (c.eax != 0) goto loc_0009555C;  // 0009550F jnz 0x0009555C
    c.esi = R32(c.esi + 0x48u);  // 00095511 mov esi, [esi+0x48]
    c.eax = R32(c.esi + 0xBCu);  // 00095514 mov eax, [esi+0xBC]
    c.esi = c.esi + 0xACu;  // 0009551A add esi, 0xAC
    c.eax = c.eax + 1u;  // 00095520 inc eax
    c.edi = Pop(c);  // 00095521 pop edi
    W32(c.esi + 0x10u, c.eax);  // 00095522 mov [esi+0x10], eax
    c.esi = Pop(c);  // 00095525 pop esi
    c.ebp = Pop(c);  // 00095526 pop ebp
    c.eax = 0u;  // 00095527 xor eax, eax
    c.ebx = Pop(c);  // 00095529 pop ebx
    c.esp = c.esp + 0xCu;  // 0009552A add esp, 0x0C
    return Ret(c, 0x8);  // 0009552D ret 0x08
loc_00095530:
    Push(c, c.ebx);  // 00095530 push ebx
    c.ecx = c.esi + 0x54u;  // 00095531 lea ecx, [esi+0x54]
    CallAt(c, 0x00095A90, 0x00095539);  // 00095534 call 0x00095A90
    if (c.eax != 0) goto loc_000954DB;  // 0009553B jnz 0x000954DB
    c.esi = R32(c.esi + 0x48u);  // 0009553D mov esi, [esi+0x48]
    c.eax = R32(c.esi + 0xB8u);  // 00095540 mov eax, [esi+0xB8]
    c.esi = c.esi + 0xACu;  // 00095546 add esi, 0xAC
    c.eax = c.eax + 1u;  // 0009554C inc eax
    c.edi = Pop(c);  // 0009554D pop edi
    W32(c.esi + 0xCu, c.eax);  // 0009554E mov [esi+0x0C], eax
    c.esi = Pop(c);  // 00095551 pop esi
    c.ebp = Pop(c);  // 00095552 pop ebp
    c.eax = 0u;  // 00095553 xor eax, eax
    c.ebx = Pop(c);  // 00095555 pop ebx
    c.esp = c.esp + 0xCu;  // 00095556 add esp, 0x0C
    return Ret(c, 0x8);  // 00095559 ret 0x08
loc_0009555C:
    if (int32_t(c.ebx) <= int32_t(c.edi)) goto loc_000955AC;  // 0009555E jle 0x000955AC
    c.ebp = c.esi + 0x5Cu;  // 00095560 lea ebp, [esi+0x5C]
loc_00095563:
    c.ecx = R32(c.esi + 0x48u);  // 00095563 mov ecx, [esi+0x48]
    c.edx = R32(c.ecx + 0x58u);  // 00095566 mov edx, [ecx+0x58]
    c.ecx = R32(c.ecx + 0x50u);  // 00095569 mov ecx, [ecx+0x50]
    c.eax = c.edx + c.edi * 1;  // 0009556C lea eax, [edx+edi*1]
    c.edx = R32(c.eax + 0x20u);  // 0009556F mov edx, [eax+0x20]
    c.edx = uint32_t(int32_t(c.edx) * int32_t(0x3Cu));  // 00095572 imul edx, edx, 0x3C
    c.edx = R32(c.edx + c.ecx * 1 + 0x14u);  // 00095575 mov edx, [edx+ecx*1+0x14]
    c.ecx = R32(c.eax + 0x24u);  // 00095579 mov ecx, [eax+0x24]
    c.edx = R32(c.edx);  // 0009557C mov edx, [edx]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0009557E mov ecx, [edx+ecx*4]
    c.eax = R32(c.eax + 0x28u);  // 00095581 mov eax, [eax+0x28]
    W32(c.esp + 0x10u, c.ecx);  // 00095584 mov [esp+0x10], ecx
    c.ecx = R32(c.ecx + 0x4u);  // 00095588 mov ecx, [ecx+0x04]
    LoadSS(c, 0, R32(c.ecx + c.eax * 4));  // 0009558B movss xmm0, dword ptr [ecx+eax*4]
    c.edx = c.esp + 0x10u;  // 00095590 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00095594 push edx
    c.ecx = c.ebp;  // 00095595 mov ecx, ebp
    W32(c.esp + 0x18u, c.eax);  // 00095597 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0009559B movss [esp+0x1C], xmm0
    CallAt(c, 0x00095C70, 0x000955A6);  // 000955A1 call 0x00095C70
    c.edi = c.edi + 0x2Cu;  // 000955A6 add edi, 0x2C
    c.ebx = c.ebx - 1u;  // 000955A9 dec ebx
    if (c.ebx != 0) goto loc_00095563;  // 000955AA jnz 0x00095563
loc_000955AC:
    c.eax = R32(c.esi + 0x48u);  // 000955AC mov eax, [esi+0x48]
    c.ebp = R32(c.eax + 0xACu);  // 000955AF mov ebp, [eax+0xAC]
    c.eax = c.eax + 0xACu;  // 000955B5 add eax, 0xAC
    c.ebp = c.ebp + 1u;  // 000955BA inc ebp
    W32(c.eax, c.ebp);  // 000955BB mov [eax], ebp
    c.esi = R32(c.esi + 0x48u);  // 000955BD mov esi, [esi+0x48]
    c.edi = R32(c.esi + 0xACu);  // 000955C0 mov edi, [esi+0xAC]
    c.edx = R32(c.esi + 0xB0u);  // 000955C6 mov edx, [esi+0xB0]
    c.ecx = R32(c.esi + 0xB4u);  // 000955CC mov ecx, [esi+0xB4]
    c.esi = c.esi + 0xACu;  // 000955D2 add esi, 0xAC
    c.edi = c.edi + 1u;  // 000955D8 inc edi
    c.edx = c.edx + 1u;  // 000955D9 inc edx
    c.eax = c.edx;  // 000955DA mov eax, edx
    ua = c.eax; ub = c.ecx;
    W32(c.esi, c.edi);  // 000955DE mov [esi], edi
    W32(c.esi + 0x4u, c.edx);  // 000955E0 mov [esi+0x04], edx
    if (int32_t(ua) > int32_t(ub)) {  // 000955E3 jle 0x000955E8
        W32(c.esi + 0x8u, c.eax);  // 000955E5 mov [esi+0x08], eax
    }
    c.edi = Pop(c);  // 000955E8 pop edi
    c.esi = Pop(c);  // 000955E9 pop esi
    c.ebp = Pop(c);  // 000955EA pop ebp
    c.eax = 0x1u;  // 000955EB mov eax, 0x01
    c.ebx = Pop(c);  // 000955F0 pop ebx
    c.esp = c.esp + 0xCu;  // 000955F1 add esp, 0x0C
    return Ret(c, 0x8);  // 000955F4 ret 0x08
}

// FxRange_Random: random values in an effect range: the effect random seed (0x909f6c, times 0x3e39b193) turned into floats in [1,2) and scaled between the range's ends
void FxRange_Random(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00099340 push ecx
    LoadSS(c, 1, R32(0x83EB20u));  // 00099341 movss xmm1, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 00099349 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0009934A mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 0009934E push ebp
    Push(c, c.esi);  // 0009934F push esi
    c.esi = R32(c.esp + 0x18u);  // 00099350 mov esi, [esp+0x18]
    c.ebp = 0u;  // 00099354 xor ebp, ebp
    ua = c.ebx; ub = 0x4u;
    Push(c, c.edi);  // 00099359 push edi
    W32(c.esp + 0x10u, c.ecx);  // 0009935A mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_000994C8;  // 0009935E jl 0x000994C8
    c.edi = c.ebx - 0x4u;  // 00099364 lea edi, [ebx-0x04]
    c.edi = c.edi >> 2u;  // 00099367 shr edi, 0x02
    c.edi = c.edi + 1u;  // 0009936A inc edi
    c.eax = c.ecx + 0x14u;  // 0009936B lea eax, [ecx+0x14]
    c.ebp = c.edi * 4;  // 0009936E lea ebp, [edi*4]
loc_00099375:
    c.ecx = R32(0x909F6Cu);  // 00099375 mov ecx, [0x00909F6C]
    LoadSS(c, 2, R32(c.eax - 0x10u));  // 0009937B movss xmm2, dword ptr [eax-0x10]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x3E39B193u));  // 00099380 imul ecx, ecx, 0x3E39B193
    LoadSS(c, 0, R32(c.eax - 0x4u));  // 00099386 movss xmm0, dword ptr [eax-0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0009938B subss xmm0, xmm2
    c.edx = 0x3039u;  // 0009938F mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099394 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099396 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 0009939C mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 000993A2 shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 000993A5 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 000993AB mov [esp+0x1C], edx
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 000993AF movss xmm3, dword ptr [esp+0x1C]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 000993B5 subss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000993B9 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000993BD addss xmm0, xmm2
    W32(c.esi, c.xmm[0].u[0]);  // 000993C1 movss [esi], xmm0
    c.ecx = R32(0x909F6Cu);  // 000993C5 mov ecx, [0x00909F6C]
    LoadSS(c, 2, R32(c.eax - 0xCu));  // 000993CB movss xmm2, dword ptr [eax-0x0C]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x3E39B193u));  // 000993D0 imul ecx, ecx, 0x3E39B193
    LoadSS(c, 0, R32(c.eax));  // 000993D6 movss xmm0, dword ptr [eax]
    c.edx = 0x3039u;  // 000993DA mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 000993DF sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 000993E1 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 000993E7 mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 000993ED shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 000993F0 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 000993F6 mov [esp+0x1C], edx
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 000993FA movss xmm3, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00099400 subss xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 00099404 subss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00099408 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0009940C addss xmm0, xmm2
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00099410 movss [esi+0x04], xmm0
    c.ecx = R32(0x909F6Cu);  // 00099415 mov ecx, [0x00909F6C]
    LoadSS(c, 2, R32(c.eax - 0x8u));  // 0009941B movss xmm2, dword ptr [eax-0x08]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x3E39B193u));  // 00099420 imul ecx, ecx, 0x3E39B193
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00099426 movss xmm0, dword ptr [eax+0x04]
    c.edx = 0x3039u;  // 0009942B mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099430 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099432 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099438 mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 0009943E shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099441 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099447 mov [esp+0x1C], edx
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 0009944B movss xmm3, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00099451 subss xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 00099455 subss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00099459 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0009945D addss xmm0, xmm2
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00099461 movss [esi+0x08], xmm0
    c.ecx = R32(0x909F6Cu);  // 00099466 mov ecx, [0x00909F6C]
    LoadSS(c, 2, R32(c.eax - 0x4u));  // 0009946C movss xmm2, dword ptr [eax-0x04]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x3E39B193u));  // 00099471 imul ecx, ecx, 0x3E39B193
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00099477 movss xmm0, dword ptr [eax+0x08]
    c.edx = 0x3039u;  // 0009947C mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099481 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099483 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099489 mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 0009948F shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099492 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099498 mov [esp+0x1C], edx
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 0009949C movss xmm3, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000994A2 subss xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 000994A6 subss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000994AA mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000994AE addss xmm0, xmm2
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 000994B2 movss [esi+0x0C], xmm0
    c.esi = c.esi + 0x10u;  // 000994B7 add esi, 0x10
    c.eax = c.eax + 0x10u;  // 000994BA add eax, 0x10
    c.edi = c.edi - 1u;  // 000994BD dec edi
    if (c.edi != 0) goto loc_00099375;  // 000994BE jnz 0x00099375
    c.ecx = R32(c.esp + 0x10u);  // 000994C4 mov ecx, [esp+0x10]
loc_000994C8:
    if (int32_t(c.ebp) >= int32_t(c.ebx)) goto loc_00099535;  // 000994CA jnl 0x00099535
    c.ebx = c.ebx - c.ebp;  // 000994CC sub ebx, ebp
    c.ecx = c.ecx + c.ebp * 4 + 0x4u;  // 000994CE lea ecx, [ecx+ebp*4+0x04]
    c.edx = c.ebx;  // 000994D2 mov edx, ebx
    goto loc_000994E0;  // 000994D4 jmp 0x000994E0
loc_000994E0:
    c.edi = R32(0x909F6Cu);  // 000994E0 mov edi, [0x00909F6C]
    LoadSS(c, 2, R32(c.ecx));  // 000994E6 movss xmm2, dword ptr [ecx]
    c.edi = uint32_t(int32_t(c.edi) * int32_t(0x3E39B193u));  // 000994EA imul edi, edi, 0x3E39B193
    LoadSS(c, 0, R32(c.ecx + 0xCu));  // 000994F0 movss xmm0, dword ptr [ecx+0x0C]
    c.eax = 0x3039u;  // 000994F5 mov eax, 0x3039
    c.eax = c.eax - c.edi;  // 000994FA sub eax, edi
    c.eax = c.eax & 0x7FFFFFFFu;  // 000994FC and eax, 0x7FFFFFFF
    W32(0x909F6Cu, c.eax);  // 00099501 mov [0x00909F6C], eax
    c.eax = c.eax >> 8u;  // 00099506 shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 00099509 or eax, 0x3F800000
    W32(c.esp + 0x1Cu, c.eax);  // 0009950E mov [esp+0x1C], eax
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 00099512 movss xmm3, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00099518 subss xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 0009951C subss xmm3, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00099520 mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00099524 addss xmm0, xmm2
    W32(c.esi, c.xmm[0].u[0]);  // 00099528 movss [esi], xmm0
    c.esi = c.esi + 0x4u;  // 0009952C add esi, 0x04
    c.ecx = c.ecx + 0x4u;  // 0009952F add ecx, 0x04
    c.edx = c.edx - 1u;  // 00099532 dec edx
    if (c.edx != 0) goto loc_000994E0;  // 00099533 jnz 0x000994E0
loc_00099535:
    c.edi = Pop(c);  // 00099535 pop edi
    c.esi = Pop(c);  // 00099536 pop esi
    c.ebp = Pop(c);  // 00099537 pop ebp
    c.ebx = Pop(c);  // 00099538 pop ebx
    c.ecx = Pop(c);  // 00099539 pop ecx
    return Ret(c, 0x8);  // 0009953A ret 0x08
}

// FxVector_Random: a random vector of an effect: each component from the effect random seed (0x909f6c) between its minimum and maximum
void FxVector_Random(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000996B0 push ecx
    LoadSS(c, 0, R32(0x83EB20u));  // 000996B1 movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 4, R32(0x83EB24u));  // 000996B9 movss xmm4, dword ptr [0x0083EB24]
    LoadSS(c, 3, R32(0x83EBA8u));  // 000996C1 movss xmm3, dword ptr [0x0083EBA8]
    Push(c, c.ebx);  // 000996C9 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 000996CA mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 000996CE push ebp
    Push(c, c.esi);  // 000996CF push esi
    c.esi = R32(c.esp + 0x18u);  // 000996D0 mov esi, [esp+0x18]
    c.ebp = 0u;  // 000996D4 xor ebp, ebp
    ua = c.ebx; ub = 0x4u;
    Push(c, c.edi);  // 000996D9 push edi
    W32(c.esp + 0x10u, c.ecx);  // 000996DA mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_000998E9;  // 000996DE jl 0x000998E9
    c.edi = c.ebx - 0x4u;  // 000996E4 lea edi, [ebx-0x04]
    c.edi = c.edi >> 2u;  // 000996E7 shr edi, 0x02
    c.edi = c.edi + 1u;  // 000996EA inc edi
    c.eax = c.ecx + 0x8u;  // 000996EB lea eax, [ecx+0x08]
    c.ebp = c.edi * 4;  // 000996EE lea ebp, [edi*4]
    goto loc_00099700;  // 000996F5 jmp 0x00099700
loc_00099700:
    c.ecx = R32(0x909F6Cu);  // 00099700 mov ecx, [0x00909F6C]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x3E39B193u));  // 00099706 imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 0009970C mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099711 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099713 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099719 mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 0009971F shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099722 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099728 mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0009972C movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00099732 subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099739 jbe 0x0009974C
        c.xmm[1] = c.xmm[0];  // 0009973B movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0009973E subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099742 mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099746 mulss xmm1, xmm3
        goto loc_0009975F;  // 0009974A jmp 0x0009975F
    }
    c.xmm[1] = c.xmm[2];  // 0009974C movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0009974F subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099753 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099757 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0009975B addss xmm1, xmm0
loc_0009975F:
    LoadSS(c, 2, R32(c.eax));  // 0009975F movss xmm2, dword ptr [eax]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax - 0x4u);  // 00099763 subss xmm2, [eax-0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099768 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax - 0x4u);  // 0009976C addss xmm2, [eax-0x04]
    W32(c.esi, c.xmm[2].u[0]);  // 00099771 movss [esi], xmm2
    c.ecx = R32(0x909F6Cu);  // 00099775 mov ecx, [0x00909F6C]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x3E39B193u));  // 0009977B imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 00099781 mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099786 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099788 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 0009978E mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 00099794 shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099797 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 0009979D mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 000997A1 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 000997A7 subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 000997AE jbe 0x000997C1
        c.xmm[1] = c.xmm[0];  // 000997B0 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 000997B3 subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 000997B7 mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000997BB mulss xmm1, xmm3
        goto loc_000997D4;  // 000997BF jmp 0x000997D4
    }
    c.xmm[1] = c.xmm[2];  // 000997C1 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000997C4 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 000997C8 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000997CC mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 000997D0 addss xmm1, xmm0
loc_000997D4:
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 000997D4 movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax);  // 000997D9 subss xmm2, [eax]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 000997DD mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax);  // 000997E1 addss xmm2, [eax]
    W32(c.esi + 0x4u, c.xmm[2].u[0]);  // 000997E5 movss [esi+0x04], xmm2
    c.ecx = R32(0x909F6Cu);  // 000997EA mov ecx, [0x00909F6C]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x3E39B193u));  // 000997F0 imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 000997F6 mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 000997FB sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 000997FD and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099803 mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 00099809 shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 0009980C or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099812 mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00099816 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0009981C subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099823 jbe 0x00099836
        c.xmm[1] = c.xmm[0];  // 00099825 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00099828 subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0009982C mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099830 mulss xmm1, xmm3
        goto loc_00099849;  // 00099834 jmp 0x00099849
    }
    c.xmm[1] = c.xmm[2];  // 00099836 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00099839 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0009983D mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099841 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00099845 addss xmm1, xmm0
loc_00099849:
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 00099849 movss xmm2, dword ptr [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x4u);  // 0009984E subss xmm2, [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099853 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x4u);  // 00099857 addss xmm2, [eax+0x04]
    W32(c.esi + 0x8u, c.xmm[2].u[0]);  // 0009985C movss [esi+0x08], xmm2
    c.ecx = R32(0x909F6Cu);  // 00099861 mov ecx, [0x00909F6C]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x3E39B193u));  // 00099867 imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 0009986D mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099872 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099874 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 0009987A mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 00099880 shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099883 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099889 mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0009988D movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00099893 subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 0009989A jbe 0x000998AD
        c.xmm[1] = c.xmm[0];  // 0009989C movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0009989F subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 000998A3 mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000998A7 mulss xmm1, xmm3
        goto loc_000998C0;  // 000998AB jmp 0x000998C0
    }
    c.xmm[1] = c.xmm[2];  // 000998AD movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000998B0 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 000998B4 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000998B8 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 000998BC addss xmm1, xmm0
loc_000998C0:
    LoadSS(c, 2, R32(c.eax + 0xCu));  // 000998C0 movss xmm2, dword ptr [eax+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x8u);  // 000998C5 subss xmm2, [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 000998CA mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x8u);  // 000998CE addss xmm2, [eax+0x08]
    W32(c.esi + 0xCu, c.xmm[2].u[0]);  // 000998D3 movss [esi+0x0C], xmm2
    c.esi = c.esi + 0x10u;  // 000998D8 add esi, 0x10
    c.eax = c.eax + 0x10u;  // 000998DB add eax, 0x10
    c.edi = c.edi - 1u;  // 000998DE dec edi
    if (c.edi != 0) goto loc_00099700;  // 000998DF jnz 0x00099700
    c.ecx = R32(c.esp + 0x10u);  // 000998E5 mov ecx, [esp+0x10]
loc_000998E9:
    if (int32_t(c.ebp) >= int32_t(c.ebx)) goto loc_0009997A;  // 000998EB jnl 0x0009997A
    c.ebx = c.ebx - c.ebp;  // 000998F1 sub ebx, ebp
    c.ecx = c.ecx + c.ebp * 4 + 0x4u;  // 000998F3 lea ecx, [ecx+ebp*4+0x04]
    c.edx = c.ebx;  // 000998F7 mov edx, ebx
    c.esp = c.esp;  // 000998F9 lea esp, [esp]
loc_00099900:
    c.edi = R32(0x909F6Cu);  // 00099900 mov edi, [0x00909F6C]
    c.edi = uint32_t(int32_t(c.edi) * int32_t(0x3E39B193u));  // 00099906 imul edi, edi, 0x3E39B193
    c.eax = 0x3039u;  // 0009990C mov eax, 0x3039
    c.eax = c.eax - c.edi;  // 00099911 sub eax, edi
    c.eax = c.eax & 0x7FFFFFFFu;  // 00099913 and eax, 0x7FFFFFFF
    W32(0x909F6Cu, c.eax);  // 00099918 mov [0x00909F6C], eax
    c.eax = c.eax >> 8u;  // 0009991D shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 00099920 or eax, 0x3F800000
    W32(c.esp + 0x1Cu, c.eax);  // 00099925 mov [esp+0x1C], eax
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00099929 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0009992F subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099936 jbe 0x00099949
        c.xmm[1] = c.xmm[0];  // 00099938 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0009993B subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0009993F mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099943 mulss xmm1, xmm3
        goto loc_0009995C;  // 00099947 jmp 0x0009995C
    }
    c.xmm[1] = c.xmm[2];  // 00099949 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0009994C subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099950 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099954 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00099958 addss xmm1, xmm0
loc_0009995C:
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 0009995C movss xmm2, dword ptr [ecx+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx);  // 00099961 subss xmm2, [ecx]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099965 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.ecx);  // 00099969 addss xmm2, [ecx]
    W32(c.esi, c.xmm[2].u[0]);  // 0009996D movss [esi], xmm2
    c.esi = c.esi + 0x4u;  // 00099971 add esi, 0x04
    c.ecx = c.ecx + 0x4u;  // 00099974 add ecx, 0x04
    c.edx = c.edx - 1u;  // 00099977 dec edx
    if (c.edx != 0) goto loc_00099900;  // 00099978 jnz 0x00099900
loc_0009997A:
    c.edi = Pop(c);  // 0009997A pop edi
    c.esi = Pop(c);  // 0009997B pop esi
    c.ebp = Pop(c);  // 0009997C pop ebp
    c.ebx = Pop(c);  // 0009997D pop ebx
    c.ecx = Pop(c);  // 0009997E pop ecx
    return Ret(c, 0x8);  // 0009997F ret 0x08
}

// FxVector_Random2: the same for a second vector kind
void FxVector_Random2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000999B0 push ecx
    LoadSS(c, 0, R32(0x83EB20u));  // 000999B1 movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 4, R32(0x83EB24u));  // 000999B9 movss xmm4, dword ptr [0x0083EB24]
    LoadSS(c, 3, R32(0x83EBA8u));  // 000999C1 movss xmm3, dword ptr [0x0083EBA8]
    Push(c, c.ebx);  // 000999C9 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 000999CA mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 000999CE push ebp
    Push(c, c.esi);  // 000999CF push esi
    c.esi = R32(c.esp + 0x18u);  // 000999D0 mov esi, [esp+0x18]
    c.ebp = 0u;  // 000999D4 xor ebp, ebp
    ua = c.ebx; ub = 0x4u;
    Push(c, c.edi);  // 000999D9 push edi
    W32(c.esp + 0x10u, c.ecx);  // 000999DA mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_00099BEA;  // 000999DE jl 0x00099BEA
    c.edi = c.ebx - 0x4u;  // 000999E4 lea edi, [ebx-0x04]
    c.edi = c.edi >> 2u;  // 000999E7 shr edi, 0x02
    c.edi = c.edi + 1u;  // 000999EA inc edi
    c.eax = c.ecx + 0x4u;  // 000999EB lea eax, [ecx+0x04]
    c.ebp = c.edi * 4;  // 000999EE lea ebp, [edi*4]
    goto loc_00099A00;  // 000999F5 jmp 0x00099A00
loc_00099A00:
    c.ecx = R32(0x909F6Cu);  // 00099A00 mov ecx, [0x00909F6C]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x3E39B193u));  // 00099A06 imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 00099A0C mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099A11 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099A13 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099A19 mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 00099A1F shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099A22 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099A28 mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00099A2C movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00099A32 subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099A39 jbe 0x00099A4C
        c.xmm[1] = c.xmm[0];  // 00099A3B movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00099A3E subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099A42 mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099A46 mulss xmm1, xmm3
        goto loc_00099A5F;  // 00099A4A jmp 0x00099A5F
    }
    c.xmm[1] = c.xmm[2];  // 00099A4C movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00099A4F subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099A53 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099A57 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00099A5B addss xmm1, xmm0
loc_00099A5F:
    LoadSS(c, 2, R32(c.eax + 0xCu));  // 00099A5F movss xmm2, dword ptr [eax+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax);  // 00099A64 subss xmm2, [eax]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099A68 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax);  // 00099A6C addss xmm2, [eax]
    W32(c.esi, c.xmm[2].u[0]);  // 00099A70 movss [esi], xmm2
    c.ecx = R32(0x909F6Cu);  // 00099A74 mov ecx, [0x00909F6C]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x3E39B193u));  // 00099A7A imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 00099A80 mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099A85 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099A87 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099A8D mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 00099A93 shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099A96 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099A9C mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00099AA0 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00099AA6 subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099AAD jbe 0x00099AC0
        c.xmm[1] = c.xmm[0];  // 00099AAF movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00099AB2 subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099AB6 mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099ABA mulss xmm1, xmm3
        goto loc_00099AD3;  // 00099ABE jmp 0x00099AD3
    }
    c.xmm[1] = c.xmm[2];  // 00099AC0 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00099AC3 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099AC7 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099ACB mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00099ACF addss xmm1, xmm0
loc_00099AD3:
    LoadSS(c, 2, R32(c.eax + 0x10u));  // 00099AD3 movss xmm2, dword ptr [eax+0x10]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x4u);  // 00099AD8 subss xmm2, [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099ADD mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x4u);  // 00099AE1 addss xmm2, [eax+0x04]
    W32(c.esi + 0x4u, c.xmm[2].u[0]);  // 00099AE6 movss [esi+0x04], xmm2
    c.ecx = R32(0x909F6Cu);  // 00099AEB mov ecx, [0x00909F6C]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x3E39B193u));  // 00099AF1 imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 00099AF7 mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099AFC sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099AFE and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099B04 mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 00099B0A shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099B0D or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099B13 mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00099B17 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00099B1D subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099B24 jbe 0x00099B37
        c.xmm[1] = c.xmm[0];  // 00099B26 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00099B29 subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099B2D mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099B31 mulss xmm1, xmm3
        goto loc_00099B4A;  // 00099B35 jmp 0x00099B4A
    }
    c.xmm[1] = c.xmm[2];  // 00099B37 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00099B3A subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099B3E mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099B42 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00099B46 addss xmm1, xmm0
loc_00099B4A:
    LoadSS(c, 2, R32(c.eax + 0x14u));  // 00099B4A movss xmm2, dword ptr [eax+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x8u);  // 00099B4F subss xmm2, [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099B54 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x8u);  // 00099B58 addss xmm2, [eax+0x08]
    W32(c.esi + 0x8u, c.xmm[2].u[0]);  // 00099B5D movss [esi+0x08], xmm2
    c.ecx = R32(0x909F6Cu);  // 00099B62 mov ecx, [0x00909F6C]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x3E39B193u));  // 00099B68 imul ecx, ecx, 0x3E39B193
    c.edx = 0x3039u;  // 00099B6E mov edx, 0x3039
    c.edx = c.edx - c.ecx;  // 00099B73 sub edx, ecx
    c.edx = c.edx & 0x7FFFFFFFu;  // 00099B75 and edx, 0x7FFFFFFF
    W32(0x909F6Cu, c.edx);  // 00099B7B mov [0x00909F6C], edx
    c.edx = c.edx >> 8u;  // 00099B81 shr edx, 0x08
    c.edx = c.edx | 0x3F800000u;  // 00099B84 or edx, 0x3F800000
    W32(c.esp + 0x1Cu, c.edx);  // 00099B8A mov [esp+0x1C], edx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00099B8E movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00099B94 subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099B9B jbe 0x00099BAE
        c.xmm[1] = c.xmm[0];  // 00099B9D movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00099BA0 subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099BA4 mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099BA8 mulss xmm1, xmm3
        goto loc_00099BC1;  // 00099BAC jmp 0x00099BC1
    }
    c.xmm[1] = c.xmm[2];  // 00099BAE movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00099BB1 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099BB5 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099BB9 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00099BBD addss xmm1, xmm0
loc_00099BC1:
    LoadSS(c, 2, R32(c.eax + 0x18u));  // 00099BC1 movss xmm2, dword ptr [eax+0x18]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0xCu);  // 00099BC6 subss xmm2, [eax+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099BCB mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0xCu);  // 00099BCF addss xmm2, [eax+0x0C]
    W32(c.esi + 0xCu, c.xmm[2].u[0]);  // 00099BD4 movss [esi+0x0C], xmm2
    c.esi = c.esi + 0x10u;  // 00099BD9 add esi, 0x10
    c.eax = c.eax + 0x10u;  // 00099BDC add eax, 0x10
    c.edi = c.edi - 1u;  // 00099BDF dec edi
    if (c.edi != 0) goto loc_00099A00;  // 00099BE0 jnz 0x00099A00
    c.ecx = R32(c.esp + 0x10u);  // 00099BE6 mov ecx, [esp+0x10]
loc_00099BEA:
    if (int32_t(c.ebp) >= int32_t(c.ebx)) goto loc_00099C7A;  // 00099BEC jnl 0x00099C7A
    c.ebx = c.ebx - c.ebp;  // 00099BF2 sub ebx, ebp
    c.ecx = c.ecx + c.ebp * 4 + 0x4u;  // 00099BF4 lea ecx, [ecx+ebp*4+0x04]
    c.edx = c.ebx;  // 00099BF8 mov edx, ebx
    c.ebx = c.ebx;  // 00099BFA lea ebx, [ebx]
loc_00099C00:
    c.edi = R32(0x909F6Cu);  // 00099C00 mov edi, [0x00909F6C]
    c.edi = uint32_t(int32_t(c.edi) * int32_t(0x3E39B193u));  // 00099C06 imul edi, edi, 0x3E39B193
    c.eax = 0x3039u;  // 00099C0C mov eax, 0x3039
    c.eax = c.eax - c.edi;  // 00099C11 sub eax, edi
    c.eax = c.eax & 0x7FFFFFFFu;  // 00099C13 and eax, 0x7FFFFFFF
    W32(0x909F6Cu, c.eax);  // 00099C18 mov [0x00909F6C], eax
    c.eax = c.eax >> 8u;  // 00099C1D shr eax, 0x08
    c.eax = c.eax | 0x3F800000u;  // 00099C20 or eax, 0x3F800000
    W32(c.esp + 0x1Cu, c.eax);  // 00099C25 mov [esp+0x1C], eax
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00099C29 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00099C2F subss xmm2, xmm0
    if (c.xmm[4].f[0] > c.xmm[2].f[0]) {  // 00099C36 jbe 0x00099C49
        c.xmm[1] = c.xmm[0];  // 00099C38 movaps xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00099C3B subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099C3F mulss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099C43 mulss xmm1, xmm3
        goto loc_00099C5C;  // 00099C47 jmp 0x00099C5C
    }
    c.xmm[1] = c.xmm[2];  // 00099C49 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00099C4C subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00099C50 mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 00099C54 mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00099C58 addss xmm1, xmm0
loc_00099C5C:
    LoadSS(c, 2, R32(c.ecx + 0xCu));  // 00099C5C movss xmm2, dword ptr [ecx+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx);  // 00099C61 subss xmm2, [ecx]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00099C65 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.ecx);  // 00099C69 addss xmm2, [ecx]
    W32(c.esi, c.xmm[2].u[0]);  // 00099C6D movss [esi], xmm2
    c.esi = c.esi + 0x4u;  // 00099C71 add esi, 0x04
    c.ecx = c.ecx + 0x4u;  // 00099C74 add ecx, 0x04
    c.edx = c.edx - 1u;  // 00099C77 dec edx
    if (c.edx != 0) goto loc_00099C00;  // 00099C78 jnz 0x00099C00
loc_00099C7A:
    c.edi = Pop(c);  // 00099C7A pop edi
    c.esi = Pop(c);  // 00099C7B pop esi
    c.ebp = Pop(c);  // 00099C7C pop ebp
    c.ebx = Pop(c);  // 00099C7D pop ebx
    c.ecx = Pop(c);  // 00099C7E pop ecx
    return Ret(c, 0x8);  // 00099C7F ret 0x08
}

// Phys_InitConstants: the physics constants set (0x8bd5d0, 0x8bd5d4 from 0x7ce2fc, 0x83f010) and the physics tables set up in turn (0xc0a00, 0xbb4f0, 0xb93d0, 0xb9500, 0xbe390, 0xb9430, 0xb9440)
void Phys_InitConstants(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    LoadSS(c, 0, R32(0x7CE2FCu));  // 000BE640 movss xmm0, dword ptr [0x007CE2FC]
    c.esp = c.esp - 0x8u;  // 000BE648 sub esp, 0x08
    Push(c, c.ebx);  // 000BE64B push ebx
    W32(0x8BD5D0u, c.xmm[0].u[0]);  // 000BE64C movss [0x008BD5D0], xmm0
    LoadSS(c, 0, R32(0x83F010u));  // 000BE654 movss xmm0, dword ptr [0x0083F010]
    Push(c, c.esi);  // 000BE65C push esi
    W32(0x8BD5D4u, c.xmm[0].u[0]);  // 000BE65D movss [0x008BD5D4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000BE665 movss xmm0, dword ptr [esp+0x14]
    c.esi = c.ecx;  // 000BE66B mov esi, ecx
    c.xmm[1] = c.xmm[0];  // 000BE66D movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esi + 0x10u);  // 000BE670 divss xmm1, [esi+0x10]
    c.ebx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 000BE675 cvttss2si ebx, xmm1
    ua = c.ebx; ub = 0x1u;
    Push(c, c.edi);  // 000BE67C push edi
    if (int32_t(ua) < int32_t(ub)) {  // 000BE67D jnl 0x000BE684
        c.ebx = 0x1u;  // 000BE67F mov ebx, 0x01
    }
    c.xmm[1].f[0] = float(int32_t(c.ebx));  // 000BE684 cvtsi2ss xmm1, ebx
    c.xmm[2] = c.xmm[0];  // 000BE688 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 000BE68B divss xmm2, xmm1
    if (c.xmm[2].f[0] > F(c.esi + 0x10u)) {  // 000BE693 jbe 0x000BE696
        c.ebx = c.ebx + 1u;  // 000BE695 inc ebx
    }
    c.edi = R32(c.esi + 0x1ECu);  // 000BE696 mov edi, [esi+0x1EC]
    c.eax = R32(c.esi + 0x1F8u);  // 000BE69C mov eax, [esi+0x1F8]
    c.ecx = c.edi;  // 000BE6A2 mov ecx, edi
    Push(c, c.ebp);  // 000BE6A4 push ebp
    c.ebp = c.ecx + c.eax * 4;  // 000BE6A5 lea ebp, [ecx+eax*4]
    ua = c.ebp; ub = c.edi;
    c.xmm[1].f[0] = float(int32_t(c.ebx));  // 000BE6AA cvtsi2ss xmm1, ebx
    c.xmm[2] = c.xmm[0];  // 000BE6AE movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 000BE6B1 divss xmm2, xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 000BE6B5 movss [esp+0x14], xmm2
    if (ua == ub) goto loc_000BE6DA;  // 000BE6BB jz 0x000BE6DA
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000BE6BD movss [esp+0x10], xmm0
loc_000BE6C3:
    c.eax = R32(c.edi);  // 000BE6C3 mov eax, [edi]
    c.edx = c.esp + 0x10u;  // 000BE6C5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 000BE6C9 push edx
    Push(c, c.eax);  // 000BE6CA push eax
    CallAt(c, 0x000C0A00, 0x000BE6D0);  // 000BE6CB call 0x000C0A00
    c.edi = c.edi + 0x4u;  // 000BE6D0 add edi, 0x04
    c.esp = c.esp + 0x8u;  // 000BE6D3 add esp, 0x08
    if (c.edi != c.ebp) goto loc_000BE6C3;  // 000BE6D8 jnz 0x000BE6C3
loc_000BE6DA:
    c.edi = R32(c.esi + 0x1D8u);  // 000BE6DA mov edi, [esi+0x1D8]
    c.ecx = R32(c.esi + 0x1E4u);  // 000BE6E0 mov ecx, [esi+0x1E4]
    c.edx = c.edi;  // 000BE6E6 mov edx, edi
    c.ebp = c.edx + c.ecx * 4;  // 000BE6E8 lea ebp, [edx+ecx*4]
    if (c.ebp == c.edi) goto loc_000BE72B;  // 000BE6ED jz 0x000BE72B
loc_000BE6F0:
    c.eax = R32(c.edi);  // 000BE6F0 mov eax, [edi]
    LoadSS(c, 0, R32(c.eax + 0x13Cu));  // 000BE6F2 movss xmm0, dword ptr [eax+0x13C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 000BE6FA mulss xmm0, [esp+0x1C]
    c.ecx = c.eax + 0xE0u;  // 000BE700 lea ecx, [eax+0xE0]
    Push(c, c.ecx);  // 000BE706 push ecx
    c.edx = c.eax + 0xD0u;  // 000BE707 lea edx, [eax+0xD0]
    Push(c, c.edx);  // 000BE70D push edx
    Push(c, c.ecx);  // 000BE70E push ecx
    c.ecx = R32(c.eax + 0x1B0u);  // 000BE70F mov ecx, [eax+0x1B0]
    W32(c.esp, c.xmm[0].u[0]);  // 000BE715 movss [esp], xmm0
    Push(c, c.ecx);  // 000BE71A push ecx
    Push(c, c.eax);  // 000BE71B push eax
    CallAt(c, 0x000BB4F0, 0x000BE721);  // 000BE71C call 0x000BB4F0
    c.edi = c.edi + 0x4u;  // 000BE721 add edi, 0x04
    c.esp = c.esp + 0x14u;  // 000BE724 add esp, 0x14
    if (c.edi != c.ebp) goto loc_000BE6F0;  // 000BE729 jnz 0x000BE6F0
loc_000BE72B:
    c.edi = R32(c.esi + 0x254u);  // 000BE72B mov edi, [esi+0x254]
    c.edx = R32(c.esi + 0x260u);  // 000BE731 mov edx, [esi+0x260]
    c.eax = c.edi;  // 000BE737 mov eax, edi
    c.ebp = c.eax + c.edx * 4;  // 000BE739 lea ebp, [eax+edx*4]
    if (c.ebp == c.edi) goto loc_000BE75F;  // 000BE73E jz 0x000BE75F
loc_000BE740:
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 000BE740 movss xmm0, dword ptr [esp+0x1C]
    c.ecx = c.esp + 0x10u;  // 000BE746 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 000BE74A push ecx
    c.ecx = R32(c.edi);  // 000BE74B mov ecx, [edi]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000BE74D movss [esp+0x14], xmm0
    CallAt(c, 0x000B93D0, 0x000BE758);  // 000BE753 call 0x000B93D0
    c.edi = c.edi + 0x4u;  // 000BE758 add edi, 0x04
    if (c.edi != c.ebp) goto loc_000BE740;  // 000BE75D jnz 0x000BE740
loc_000BE75F:
    c.edi = R32(c.esi + 0x2A4u);  // 000BE75F mov edi, [esi+0x2A4]
    c.edx = R32(c.esi + 0x2B0u);  // 000BE765 mov edx, [esi+0x2B0]
    c.eax = c.edi;  // 000BE76B mov eax, edi
    c.ebp = c.eax + c.edx * 4;  // 000BE76D lea ebp, [eax+edx*4]
    if (c.ebp == c.edi) goto loc_000BE793;  // 000BE772 jz 0x000BE793
loc_000BE774:
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 000BE774 movss xmm0, dword ptr [esp+0x1C]
    c.ecx = c.esp + 0x10u;  // 000BE77A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 000BE77E push ecx
    c.ecx = R32(c.edi);  // 000BE77F mov ecx, [edi]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000BE781 movss [esp+0x14], xmm0
    CallAt(c, 0x000B9500, 0x000BE78C);  // 000BE787 call 0x000B9500
    c.edi = c.edi + 0x4u;  // 000BE78C add edi, 0x04
    if (c.edi != c.ebp) goto loc_000BE774;  // 000BE791 jnz 0x000BE774
loc_000BE793:
    c.eax = 0u;  // 000BE793 xor eax, eax
    if (int32_t(c.ebx) <= 0) goto loc_000BE7B7;  // 000BE797 jle 0x000BE7B7
    c.ebp = R32(c.esp + 0x14u);  // 000BE799 mov ebp, [esp+0x14]
    c.ecx = c.ecx;  // 000BE79D lea ecx, [ecx]
loc_000BE7A0:
    c.edi = c.eax + 0x1u;  // 000BE7A0 lea edi, [eax+0x01]
    SetLow8(c.edx, (c.edi == c.ebx) ? 1u : 0u);  // 000BE7A5 setz dl
    c.ecx = c.esi;  // 000BE7A8 mov ecx, esi
    Push(c, c.edx);  // 000BE7AA push edx
    Push(c, c.ebp);  // 000BE7AB push ebp
    CallAt(c, 0x000BE390, 0x000BE7B1);  // 000BE7AC call 0x000BE390
    c.eax = c.edi;  // 000BE7B1 mov eax, edi
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_000BE7A0;  // 000BE7B5 jl 0x000BE7A0
loc_000BE7B7:
    c.eax = R32(c.esi + 0x1ECu);  // 000BE7B7 mov eax, [esi+0x1EC]
    c.ecx = R32(c.esi + 0x1F8u);  // 000BE7BD mov ecx, [esi+0x1F8]
    c.edx = c.eax;  // 000BE7C3 mov edx, eax
    c.edx = c.edx + c.ecx * 4;  // 000BE7C5 lea edx, [edx+ecx*4]
    ua = c.edx; ub = c.eax;
    c.ebp = Pop(c);  // 000BE7CA pop ebp
    if (ua == ub) goto loc_000BE82B;  // 000BE7CB jz 0x000BE82B
    c.ecx = c.ecx;  // 000BE7CD lea ecx, [ecx]
loc_000BE7D0:
    c.ecx = R32(c.eax);  // 000BE7D0 mov ecx, [eax]
    c.ebx = R32(0x7CE0C0u);  // 000BE7D2 mov ebx, [0x007CE0C0]
    c.edi = c.ecx + 0x110u;  // 000BE7D8 lea edi, [ecx+0x110]
    W32(c.edi, c.ebx);  // 000BE7DE mov [edi], ebx
    c.ebx = R32(0x7CE0C4u);  // 000BE7E0 mov ebx, [0x007CE0C4]
    W32(c.edi + 0x4u, c.ebx);  // 000BE7E6 mov [edi+0x04], ebx
    c.ebx = R32(0x7CE0C8u);  // 000BE7E9 mov ebx, [0x007CE0C8]
    W32(c.edi + 0x8u, c.ebx);  // 000BE7EF mov [edi+0x08], ebx
    c.ebx = R32(0x7CE0CCu);  // 000BE7F2 mov ebx, [0x007CE0CC]
    W32(c.edi + 0xCu, c.ebx);  // 000BE7F8 mov [edi+0x0C], ebx
    c.edi = R32(0x7CE0C0u);  // 000BE7FB mov edi, [0x007CE0C0]
    c.ecx = c.ecx + 0x120u;  // 000BE801 add ecx, 0x120
    W32(c.ecx, c.edi);  // 000BE807 mov [ecx], edi
    c.edi = R32(0x7CE0C4u);  // 000BE809 mov edi, [0x007CE0C4]
    W32(c.ecx + 0x4u, c.edi);  // 000BE80F mov [ecx+0x04], edi
    c.edi = R32(0x7CE0C8u);  // 000BE812 mov edi, [0x007CE0C8]
    W32(c.ecx + 0x8u, c.edi);  // 000BE818 mov [ecx+0x08], edi
    c.edi = R32(0x7CE0CCu);  // 000BE81B mov edi, [0x007CE0CC]
    c.eax = c.eax + 0x4u;  // 000BE821 add eax, 0x04
    ua = c.eax; ub = c.edx;
    W32(c.ecx + 0xCu, c.edi);  // 000BE826 mov [ecx+0x0C], edi
    if (ua != ub) goto loc_000BE7D0;  // 000BE829 jnz 0x000BE7D0
loc_000BE82B:
    c.edi = R32(c.esi + 0x254u);  // 000BE82B mov edi, [esi+0x254]
    c.eax = R32(c.esi + 0x260u);  // 000BE831 mov eax, [esi+0x260]
    c.ecx = c.edi;  // 000BE837 mov ecx, edi
    c.ebx = c.ecx + c.eax * 4;  // 000BE839 lea ebx, [ecx+eax*4]
    if (c.ebx == c.edi) goto loc_000BE85F;  // 000BE83E jz 0x000BE85F
loc_000BE840:
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000BE840 movss xmm0, dword ptr [esp+0x18]
    c.ecx = R32(c.edi);  // 000BE846 mov ecx, [edi]
    c.edx = c.esp + 0x10u;  // 000BE848 lea edx, [esp+0x10]
    Push(c, c.edx);  // 000BE84C push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000BE84D movss [esp+0x14], xmm0
    CallAt(c, 0x000B9430, 0x000BE858);  // 000BE853 call 0x000B9430
    c.edi = c.edi + 0x4u;  // 000BE858 add edi, 0x04
    if (c.edi != c.ebx) goto loc_000BE840;  // 000BE85D jnz 0x000BE840
loc_000BE85F:
    c.edi = R32(c.esi + 0x2A4u);  // 000BE85F mov edi, [esi+0x2A4]
    c.eax = R32(c.esi + 0x2B0u);  // 000BE865 mov eax, [esi+0x2B0]
    c.ecx = c.edi;  // 000BE86B mov ecx, edi
    c.esi = c.ecx + c.eax * 4;  // 000BE86D lea esi, [ecx+eax*4]
    if (c.esi == c.edi) goto loc_000BE893;  // 000BE872 jz 0x000BE893
loc_000BE874:
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000BE874 movss xmm0, dword ptr [esp+0x18]
    c.ecx = R32(c.edi);  // 000BE87A mov ecx, [edi]
    c.edx = c.esp + 0x10u;  // 000BE87C lea edx, [esp+0x10]
    Push(c, c.edx);  // 000BE880 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000BE881 movss [esp+0x14], xmm0
    CallAt(c, 0x000B9440, 0x000BE88C);  // 000BE887 call 0x000B9440
    c.edi = c.edi + 0x4u;  // 000BE88C add edi, 0x04
    if (c.edi != c.esi) goto loc_000BE874;  // 000BE891 jnz 0x000BE874
loc_000BE893:
    c.edi = Pop(c);  // 000BE893 pop edi
    c.esi = Pop(c);  // 000BE894 pop esi
    c.ebx = Pop(c);  // 000BE895 pop ebx
    c.esp = c.esp + 0x8u;  // 000BE896 add esp, 0x08
    return Ret(c, 0x4);  // 000BE899 ret 0x04
}

// CM_WorldLayout: a collision world laid out in a block: each table at its aligned offset (the sizes of CM_WorldSize), the physics world (0xbe8a0) and every pool initialised (0xc0360, 0xc03c0, 0xb5820, 0xb5880, 0xc0420, 0xb5900, 0xb5940, 0xc29e0, 0xc0480, 0xc04e0)
void CM_WorldLayout(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000BEB00 push esi
    c.esi = R32(c.esp + 0xCu);  // 000BEB01 mov esi, [esp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 000BEB05 mov ecx, [esi+0x08]
    c.edx = R32(c.esi + 0x4u);  // 000BEB08 mov edx, [esi+0x04]
    c.ecx = c.ecx + 0xFu;  // 000BEB0B add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000BEB0E and ecx, 0xFFFFFFF0
    c.eax = c.ecx + 0x300u;  // 000BEB11 lea eax, [ecx+0x300]
    ua = c.eax; ub = c.edx;
    Push(c, c.edi);  // 000BEB19 push edi
    if (ua > ub) goto loc_000BEB2C;  // 000BEB1A jnbe 0x000BEB2C
    ua = c.ecx;
    W32(c.esi + 0x8u, c.eax);  // 000BEB1E mov [esi+0x08], eax
    if (ua == 0) goto loc_000BEB2C;  // 000BEB21 jz 0x000BEB2C
    CallAt(c, 0x000BE8A0, 0x000BEB28);  // 000BEB23 call 0x000BE8A0
    c.edi = c.eax;  // 000BEB28 mov edi, eax
    goto loc_000BEB2E;  // 000BEB2A jmp 0x000BEB2E
loc_000BEB2C:
    c.edi = 0u;  // 000BEB2C xor edi, edi
loc_000BEB2E:
    Push(c, c.ebx);  // 000BEB2E push ebx
    c.ebx = R32(c.esp + 0x10u);  // 000BEB2F mov ebx, [esp+0x10]
    c.ecx = R32(c.ebx + 0xCu);  // 000BEB33 mov ecx, [ebx+0x0C]
    ua = c.ecx;
    Push(c, c.ebp);  // 000BEB38 push ebp
    if (int32_t(ua) <= 0) goto loc_000BEB6E;  // 000BEB39 jle 0x000BEB6E
    W32(c.edi + 0x1B4u, c.ecx);  // 000BEB3B mov [edi+0x1B4], ecx
    c.eax = R32(c.esi + 0x8u);  // 000BEB41 mov eax, [esi+0x08]
    c.edx = R32(c.esi + 0x4u);  // 000BEB44 mov edx, [esi+0x04]
    c.eax = c.eax + 0x3u;  // 000BEB47 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 000BEB4A and eax, 0xFFFFFFFC
    c.ecx = c.ecx + c.ecx * 2;  // 000BEB4D lea ecx, [ecx+ecx*2]
    c.ecx = c.eax + c.ecx * 8;  // 000BEB50 lea ecx, [eax+ecx*8]
    if (c.ecx <= c.edx) {  // 000BEB55 jnbe 0x000BEB5C
        W32(c.esi + 0x8u, c.ecx);  // 000BEB57 mov [esi+0x08], ecx
        goto loc_000BEB5E;  // 000BEB5A jmp 0x000BEB5E
    }
    c.eax = 0u;  // 000BEB5C xor eax, eax
loc_000BEB5E:
    W32(c.edi + 0x1B0u, c.eax);  // 000BEB5E mov [edi+0x1B0], eax
    W32(c.edi + 0x1B8u, 0x0u);  // 000BEB64 mov dword ptr [edi+0x1B8], 0x00
loc_000BEB6E:
    c.eax = R32(c.ebx);  // 000BEB6E mov eax, [ebx]
    if (int32_t(c.eax) <= 0) goto loc_000BEBA6;  // 000BEB72 jle 0x000BEBA6
    W32(c.edi + 0x1CCu, c.eax);  // 000BEB74 mov [edi+0x1CC], eax
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x3Cu));  // 000BEB7A imul eax, eax, 0x3C
    c.ecx = R32(c.esi + 0x8u);  // 000BEB7D mov ecx, [esi+0x08]
    c.edx = R32(c.esi + 0x4u);  // 000BEB80 mov edx, [esi+0x04]
    c.ecx = c.ecx + 0x3u;  // 000BEB83 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 000BEB86 and ecx, 0xFFFFFFFC
    c.eax = c.eax + c.ecx;  // 000BEB89 add eax, ecx
    if (c.eax <= c.edx) {  // 000BEB8D jnbe 0x000BEB94
        W32(c.esi + 0x8u, c.eax);  // 000BEB8F mov [esi+0x08], eax
        goto loc_000BEB96;  // 000BEB92 jmp 0x000BEB96
    }
    c.ecx = 0u;  // 000BEB94 xor ecx, ecx
loc_000BEB96:
    W32(c.edi + 0x1C8u, c.ecx);  // 000BEB96 mov [edi+0x1C8], ecx
    W32(c.edi + 0x1D0u, 0x0u);  // 000BEB9C mov dword ptr [edi+0x1D0], 0x00
loc_000BEBA6:
    c.edx = R32(c.ebx + 0x4u);  // 000BEBA6 mov edx, [ebx+0x04]
    Push(c, c.esi);  // 000BEBA9 push esi
    Push(c, c.edx);  // 000BEBAA push edx
    c.ecx = c.edi + 0x1D4u;  // 000BEBAB lea ecx, [edi+0x1D4]
    CallAt(c, 0x000C0360, 0x000BEBB6);  // 000BEBB1 call 0x000C0360
    c.eax = R32(c.ebx);  // 000BEBB6 mov eax, [ebx]
    Push(c, c.esi);  // 000BEBB8 push esi
    Push(c, c.eax);  // 000BEBB9 push eax
    c.ecx = c.edi + 0x1E8u;  // 000BEBBA lea ecx, [edi+0x1E8]
    CallAt(c, 0x000C03C0, 0x000BEBC5);  // 000BEBC0 call 0x000C03C0
    c.ecx = R32(c.ebx + 0xCu);  // 000BEBC5 mov ecx, [ebx+0x0C]
    ua = c.ecx;
    c.ebp = c.edi + 0x1FCu;  // 000BEBCA lea ebp, [edi+0x1FC]
    if (int32_t(ua) <= 0) goto loc_000BEC0C;  // 000BEBD0 jle 0x000BEC0C
    c.eax = c.ecx;  // 000BEBD2 mov eax, ecx
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));  // 000BEBD4 imul eax, eax, 0x38
    W32(c.ebp + 0xCu, c.ecx);  // 000BEBD7 mov [ebp+0x0C], ecx
    c.edx = R32(c.esi + 0x8u);  // 000BEBDA mov edx, [esi+0x08]
    c.edx = c.edx + 0x3u;  // 000BEBDD add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 000BEBE0 and edx, 0xFFFFFFFC
    c.eax = c.eax + c.edx;  // 000BEBE3 add eax, edx
    if (c.eax <= R32(c.esi + 0x4u)) {  // 000BEBE8 jnbe 0x000BEBEF
        W32(c.esi + 0x8u, c.eax);  // 000BEBEA mov [esi+0x08], eax
        goto loc_000BEBF1;  // 000BEBED jmp 0x000BEBF1
    }
    c.edx = 0u;  // 000BEBEF xor edx, edx
loc_000BEBF1:
    c.eax = c.ecx + c.ecx * 2;  // 000BEBF1 lea eax, [ecx+ecx*2]
    c.eax = c.eax << 4u;  // 000BEBF4 shl eax, 0x04
    c.eax = c.eax + c.edx;  // 000BEBF7 add eax, edx
    c.ecx = c.eax + c.ecx * 4;  // 000BEBF9 lea ecx, [eax+ecx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 000BEBFC mov [ebp+0x08], ecx
    c.ecx = c.ebp;  // 000BEBFF mov ecx, ebp
    W32(c.ebp, c.edx);  // 000BEC01 mov [ebp], edx
    W32(c.ebp + 0x4u, c.eax);  // 000BEC04 mov [ebp+0x04], eax
    CallAt(c, 0x000B5820, 0x000BEC0C);  // 000BEC07 call 0x000B5820
loc_000BEC0C:
    c.eax = R32(c.ebx + 0x8u);  // 000BEC0C mov eax, [ebx+0x08]
    c.edx = 0u;  // 000BEC0F xor edx, edx
    if (int32_t(c.eax) <= int32_t(c.edx)) goto loc_000BEC43;  // 000BEC13 jle 0x000BEC43
    W32(c.edi + 0x214u, c.eax);  // 000BEC15 mov [edi+0x214], eax
    c.ecx = R32(c.esi + 0x8u);  // 000BEC1B mov ecx, [esi+0x08]
    c.ebp = R32(c.esi + 0x4u);  // 000BEC1E mov ebp, [esi+0x04]
    c.ecx = c.ecx + 0xFu;  // 000BEC21 add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000BEC24 and ecx, 0xFFFFFFF0
    c.eax = c.eax << 7u;  // 000BEC27 shl eax, 0x07
    c.eax = c.eax + c.ecx;  // 000BEC2A add eax, ecx
    if (c.eax <= c.ebp) {  // 000BEC2E jnbe 0x000BEC35
        W32(c.esi + 0x8u, c.eax);  // 000BEC30 mov [esi+0x08], eax
        goto loc_000BEC37;  // 000BEC33 jmp 0x000BEC37
    }
    c.ecx = 0u;  // 000BEC35 xor ecx, ecx
loc_000BEC37:
    W32(c.edi + 0x210u, c.ecx);  // 000BEC37 mov [edi+0x210], ecx
    W32(c.edi + 0x218u, c.edx);  // 000BEC3D mov [edi+0x218], edx
loc_000BEC43:
    c.eax = R32(c.ebx + 0x8u);  // 000BEC43 mov eax, [ebx+0x08]
    if (int32_t(c.eax) <= int32_t(c.edx)) goto loc_000BEC78;  // 000BEC48 jle 0x000BEC78
    W32(c.edi + 0x220u, c.eax);  // 000BEC4A mov [edi+0x220], eax
    c.ecx = R32(c.esi + 0x8u);  // 000BEC50 mov ecx, [esi+0x08]
    c.ebp = R32(c.esi + 0x4u);  // 000BEC53 mov ebp, [esi+0x04]
    c.ecx = c.ecx + 0xFu;  // 000BEC56 add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000BEC59 and ecx, 0xFFFFFFF0
    c.eax = c.eax << 7u;  // 000BEC5C shl eax, 0x07
    c.eax = c.eax + c.ecx;  // 000BEC5F add eax, ecx
    if (c.eax <= c.ebp) {  // 000BEC63 jnbe 0x000BEC6A
        W32(c.esi + 0x8u, c.eax);  // 000BEC65 mov [esi+0x08], eax
        goto loc_000BEC6C;  // 000BEC68 jmp 0x000BEC6C
    }
    c.ecx = 0u;  // 000BEC6A xor ecx, ecx
loc_000BEC6C:
    W32(c.edi + 0x21Cu, c.ecx);  // 000BEC6C mov [edi+0x21C], ecx
    W32(c.edi + 0x224u, c.edx);  // 000BEC72 mov [edi+0x224], edx
loc_000BEC78:
    c.ecx = R32(c.ebx + 0x10u);  // 000BEC78 mov ecx, [ebx+0x10]
    ua = c.ecx; ub = c.edx;
    c.ebp = c.edi + 0x228u;  // 000BEC7D lea ebp, [edi+0x228]
    if (int32_t(ua) <= int32_t(ub)) goto loc_000BECBF;  // 000BEC83 jle 0x000BECBF
    c.eax = c.ecx;  // 000BEC85 mov eax, ecx
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x58u));  // 000BEC87 imul eax, eax, 0x58
    W32(c.ebp + 0xCu, c.ecx);  // 000BEC8A mov [ebp+0x0C], ecx
    c.edx = R32(c.esi + 0x8u);  // 000BEC8D mov edx, [esi+0x08]
    c.edx = c.edx + 0xFu;  // 000BEC90 add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 000BEC93 and edx, 0xFFFFFFF0
    c.eax = c.eax + c.edx;  // 000BEC96 add eax, edx
    if (c.eax <= R32(c.esi + 0x4u)) {  // 000BEC9B jnbe 0x000BECA2
        W32(c.esi + 0x8u, c.eax);  // 000BEC9D mov [esi+0x08], eax
        goto loc_000BECA4;  // 000BECA0 jmp 0x000BECA4
    }
    c.edx = 0u;  // 000BECA2 xor edx, edx
loc_000BECA4:
    c.eax = c.ecx + c.ecx * 4;  // 000BECA4 lea eax, [ecx+ecx*4]
    c.eax = c.eax << 4u;  // 000BECA7 shl eax, 0x04
    c.eax = c.eax + c.edx;  // 000BECAA add eax, edx
    c.ecx = c.eax + c.ecx * 4;  // 000BECAC lea ecx, [eax+ecx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 000BECAF mov [ebp+0x08], ecx
    c.ecx = c.ebp;  // 000BECB2 mov ecx, ebp
    W32(c.ebp, c.edx);  // 000BECB4 mov [ebp], edx
    W32(c.ebp + 0x4u, c.eax);  // 000BECB7 mov [ebp+0x04], eax
    CallAt(c, 0x000B5880, 0x000BECBF);  // 000BECBA call 0x000B5880
loc_000BECBF:
    c.edx = R32(c.ebx + 0x14u);  // 000BECBF mov edx, [ebx+0x14]
    Push(c, c.esi);  // 000BECC2 push esi
    Push(c, c.edx);  // 000BECC3 push edx
    c.ecx = c.edi + 0x23Cu;  // 000BECC4 lea ecx, [edi+0x23C]
    CallAt(c, 0x000C0420, 0x000BECCF);  // 000BECCA call 0x000C0420
    c.ecx = R32(c.ebx + 0x18u);  // 000BECCF mov ecx, [ebx+0x18]
    ua = c.ecx;
    c.ebp = c.edi + 0x250u;  // 000BECD4 lea ebp, [edi+0x250]
    if (int32_t(ua) <= 0) goto loc_000BED16;  // 000BECDA jle 0x000BED16
    c.eax = c.ecx;  // 000BECDC mov eax, ecx
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x68u));  // 000BECDE imul eax, eax, 0x68
    W32(c.ebp + 0xCu, c.ecx);  // 000BECE1 mov [ebp+0x0C], ecx
    c.edx = R32(c.esi + 0x8u);  // 000BECE4 mov edx, [esi+0x08]
    c.edx = c.edx + 0xFu;  // 000BECE7 add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 000BECEA and edx, 0xFFFFFFF0
    c.eax = c.eax + c.edx;  // 000BECED add eax, edx
    if (c.eax <= R32(c.esi + 0x4u)) {  // 000BECF2 jnbe 0x000BECF9
        W32(c.esi + 0x8u, c.eax);  // 000BECF4 mov [esi+0x08], eax
        goto loc_000BECFB;  // 000BECF7 jmp 0x000BECFB
    }
    c.edx = 0u;  // 000BECF9 xor edx, edx
loc_000BECFB:
    c.eax = c.ecx + c.ecx * 2;  // 000BECFB lea eax, [ecx+ecx*2]
    c.eax = c.eax << 5u;  // 000BECFE shl eax, 0x05
    c.eax = c.eax + c.edx;  // 000BED01 add eax, edx
    c.ecx = c.eax + c.ecx * 4;  // 000BED03 lea ecx, [eax+ecx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 000BED06 mov [ebp+0x08], ecx
    c.ecx = c.ebp;  // 000BED09 mov ecx, ebp
    W32(c.ebp, c.edx);  // 000BED0B mov [ebp], edx
    W32(c.ebp + 0x4u, c.eax);  // 000BED0E mov [ebp+0x04], eax
    CallAt(c, 0x000B5900, 0x000BED16);  // 000BED11 call 0x000B5900
loc_000BED16:
    c.edx = R32(c.ebx + 0x1Cu);  // 000BED16 mov edx, [ebx+0x1C]
    ua = c.edx;
    c.ecx = c.edi + 0x264u;  // 000BED1B lea ecx, [edi+0x264]
    if (int32_t(ua) <= 0) goto loc_000BED58;  // 000BED21 jle 0x000BED58
    W32(c.ecx + 0xCu, c.edx);  // 000BED23 mov [ecx+0x0C], edx
    c.eax = R32(c.esi + 0x8u);  // 000BED26 mov eax, [esi+0x08]
    c.eax = c.eax + 0x3u;  // 000BED29 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 000BED2C and eax, 0xFFFFFFFC
    c.ebp = c.edx + c.edx * 2;  // 000BED2F lea ebp, [edx+edx*2]
    c.ebp = c.eax + c.ebp * 8;  // 000BED32 lea ebp, [eax+ebp*8]
    if (c.ebp <= R32(c.esi + 0x4u)) {  // 000BED38 jnbe 0x000BED3F
        W32(c.esi + 0x8u, c.ebp);  // 000BED3A mov [esi+0x08], ebp
        goto loc_000BED41;  // 000BED3D jmp 0x000BED41
    }
    c.eax = 0u;  // 000BED3F xor eax, eax
loc_000BED41:
    c.ebp = c.edx;  // 000BED41 mov ebp, edx
    c.ebp = c.ebp << 4u;  // 000BED43 shl ebp, 0x04
    W32(c.ecx, c.eax);  // 000BED46 mov [ecx], eax
    c.eax = c.eax + c.ebp;  // 000BED48 add eax, ebp
    c.edx = c.eax + c.edx * 4;  // 000BED4A lea edx, [eax+edx*4]
    W32(c.ecx + 0x4u, c.eax);  // 000BED4D mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 000BED50 mov [ecx+0x08], edx
    CallAt(c, 0x000B5940, 0x000BED58);  // 000BED53 call 0x000B5940
loc_000BED58:
    c.eax = R32(c.ebx + 0x20u);  // 000BED58 mov eax, [ebx+0x20]
    Push(c, c.esi);  // 000BED5B push esi
    Push(c, c.eax);  // 000BED5C push eax
    c.ecx = c.edi + 0x278u;  // 000BED5D lea ecx, [edi+0x278]
    CallAt(c, 0x000C29E0, 0x000BED68);  // 000BED63 call 0x000C29E0
    c.ecx = R32(c.ebx + 0x24u);  // 000BED68 mov ecx, [ebx+0x24]
    Push(c, c.esi);  // 000BED6B push esi
    Push(c, c.ecx);  // 000BED6C push ecx
    c.ecx = c.edi + 0x28Cu;  // 000BED6D lea ecx, [edi+0x28C]
    CallAt(c, 0x000C0480, 0x000BED78);  // 000BED73 call 0x000C0480
    c.edx = R32(c.ebx + 0x28u);  // 000BED78 mov edx, [ebx+0x28]
    Push(c, c.esi);  // 000BED7B push esi
    Push(c, c.edx);  // 000BED7C push edx
    c.ecx = c.edi + 0x2A0u;  // 000BED7D lea ecx, [edi+0x2A0]
    CallAt(c, 0x000C04E0, 0x000BED88);  // 000BED83 call 0x000C04E0
    c.eax = R32(c.ebx);  // 000BED88 mov eax, [ebx]
    c.ebx = R32(c.ebx + 0x2Cu);  // 000BED8A mov ebx, [ebx+0x2C]
    c.ecx = c.ebx + c.ebx * 4 + 0x5u;  // 000BED8D lea ecx, [ebx+ebx*4+0x05]
    c.ebx = R32(c.esi + 0x4u);  // 000BED91 mov ebx, [esi+0x04]
    c.eax = c.eax << 6u;  // 000BED94 shl eax, 0x06
    c.ecx = c.ecx << 5u;  // 000BED97 shl ecx, 0x05
    c.ecx = c.ecx + c.eax;  // 000BED9A add ecx, eax
    c.eax = R32(c.esi + 0x8u);  // 000BED9C mov eax, [esi+0x08]
    c.eax = c.eax + 0xFu;  // 000BED9F add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 000BEDA2 and eax, 0xFFFFFFF0
    c.edx = c.eax + c.ecx * 1;  // 000BEDA5 lea edx, [eax+ecx*1]
    c.ebp = Pop(c);  // 000BEDA8 pop ebp
    ua = c.edx; ub = c.ebx;
    c.ebx = Pop(c);  // 000BEDAB pop ebx
    if (ua <= ub) {  // 000BEDAC jnbe 0x000BEDB3
        W32(c.esi + 0x8u, c.edx);  // 000BEDAE mov [esi+0x08], edx
        goto loc_000BEDB5;  // 000BEDB1 jmp 0x000BEDB5
    }
    c.eax = 0u;  // 000BEDB3 xor eax, eax
loc_000BEDB5:
    c.ecx = c.ecx + c.eax;  // 000BEDB5 add ecx, eax
    W32(c.edi + 0x2B4u, c.eax);  // 000BEDB7 mov [edi+0x2B4], eax
    W32(c.edi + 0x2BCu, c.eax);  // 000BEDBD mov [edi+0x2BC], eax
    W32(c.edi + 0x2B8u, c.ecx);  // 000BEDC3 mov [edi+0x2B8], ecx
    c.eax = c.edi;  // 000BEDC9 mov eax, edi
    c.edi = Pop(c);  // 000BEDCB pop edi
    c.esi = Pop(c);  // 000BEDCC pop esi
    return Ret(c);  // 000BEDCD ret
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(00026750) { Actor_ResetMoveState(ctx); }
DECOMP_FUNC(00028C70) { PtrVector_Insert(ctx); }
DECOMP_FUNC(00094C60) { FxSystem_Update(ctx); }
DECOMP_FUNC(00095470) { apsEffect_Init(ctx); }
DECOMP_FUNC(00099340) { FxRange_Random(ctx); }
DECOMP_FUNC(000996B0) { FxVector_Random(ctx); }
DECOMP_FUNC(000999B0) { FxVector_Random2(ctx); }
DECOMP_FUNC(000BE640) { Phys_InitConstants(ctx); }
DECOMP_FUNC(000BEB00) { CM_WorldLayout(ctx); }
