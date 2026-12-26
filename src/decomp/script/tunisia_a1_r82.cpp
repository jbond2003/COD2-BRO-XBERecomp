// script / TUNISIA mission section, agent 1 round 82: tunisia level script functions (one per code shape; the functions of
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

// BroLvl_tunisia_P38Overflights_WaitFramesLoop_4B7DB0 (004B7DB0): the texts script_model, v_p-38_wrockets, P38_Over_1, P38_Over_3, P38_Over_2, movedone; calls ScriptString_FromText, ScriptString_Release, Scr_WaitFrames, ScrWait_NotifyName; the script interface's 0x92222C, 0x922B20, 0x9222F4, 0x922548, 0x922BA4, 0x9223AC, 0x922B24, 0x9221DC, 0x922230, 0x922794, 0x9227B4, 0x922540; a loop; an SEH frame
void BroLvl_tunisia_P38Overflights_WaitFramesLoop_4B7DB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004B7DB0 push 0xFFFFFFFF
    Push(c, 0x34396Au);  // 004B7DB2 push 0x34396A
    c.eax = R32(c.fs_base);  // 004B7DB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B7DBD push eax
    W32(c.fs_base, c.esp);  // 004B7DBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 004B7DC5 sub esp, 0x44
    LoadSS(c, 0, R32(0x922EB8u));  // 004B7DC8 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 004B7DD0 push ebx
    Push(c, c.ebp);  // 004B7DD1 push ebp
    Push(c, c.esi);  // 004B7DD2 push esi
    Push(c, c.edi);  // 004B7DD3 push edi
    Push(c, 0x1F4u);  // 004B7DD4 push 0x1F4
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004B7DD9 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004B7DDF movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004B7DE5 movss [esp+0x30], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004B7DEB movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004B7DF1 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004B7DF7 movss [esp+0x24], xmm0
    CallAt(c, R32(0x92222Cu), 0x004B7E03);  // 004B7DFD call [0x0092222C]
    c.eax = c.eax + 0x4B0u;  // 004B7E03 add eax, 0x4B0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004B7E08 cvtsi2ss xmm0, eax
    c.eax = R32(0x921D6Cu);  // 004B7E0C mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x6ECu);  // 004B7E11 mov ecx, [eax+0x6EC]
    Push(c, c.ecx);  // 004B7E17 push ecx
    c.edx = c.esp + 0x44u;  // 004B7E18 lea edx, [esp+0x44]
    Push(c, c.edx);  // 004B7E1C push edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004B7E1D movss [esp+0x20], xmm0
    CallAt(c, R32(0x922B20u), 0x004B7E29);  // 004B7E23 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B7E29 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004B7E2B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004B7E2E mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 004B7E31 mov [esp+0x3C], ecx
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 004B7E35 movss xmm2, dword ptr [esp+0x3C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x7F6A60u));  // 004B7E3B addss xmm2, [0x007F6A60]
    W32(c.esp + 0x44u, c.eax);  // 004B7E43 mov [esp+0x44], eax
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 004B7E47 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 004B7E4D addss xmm0, [esp+0x20]
    W32(c.esp + 0x40u, c.edx);  // 004B7E53 mov [esp+0x40], edx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 004B7E57 movss xmm1, dword ptr [esp+0x40]
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 004B7E5D movss [esp+0x3C], xmm2
    c.ecx = R32(c.esp + 0x3Cu);  // 004B7E63 mov ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 004B7E67 movss [esp+0x40], xmm1
    c.edx = R32(c.esp + 0x40u);  // 004B7E6D mov edx, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004B7E71 movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 004B7E77 mov eax, [esp+0x44]
    Push(c, 0x1F4u);  // 004B7E7B push 0x1F4
    W32(c.esp + 0x34u, c.ecx);  // 004B7E80 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 004B7E84 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 004B7E88 mov [esp+0x3C], eax
    CallAt(c, R32(0x92222Cu), 0x004B7E92);  // 004B7E8C call [0x0092222C]
    c.ecx = R32(0x921D6Cu);  // 004B7E92 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x6ECu);  // 004B7E98 mov edx, [ecx+0x6EC]
    c.eax = c.eax + 0x4B0u;  // 004B7E9E add eax, 0x4B0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004B7EA3 cvtsi2ss xmm0, eax
    Push(c, c.edx);  // 004B7EA7 push edx
    c.eax = c.esp + 0x50u;  // 004B7EA8 lea eax, [esp+0x50]
    Push(c, c.eax);  // 004B7EAC push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004B7EAD movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922B20u), 0x004B7EB9);  // 004B7EB3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B7EB9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004B7EBB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004B7EBE mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 004B7EC1 mov [esp+0x48], ecx
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 004B7EC5 movss xmm2, dword ptr [esp+0x48]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x7F6A60u);  // 004B7ECB subss xmm2, [0x007F6A60]
    W32(c.esp + 0x50u, c.eax);  // 004B7ED3 mov [esp+0x50], eax
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 004B7ED7 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 004B7EDD addss xmm0, [esp+0x2C]
    W32(c.esp + 0x4Cu, c.edx);  // 004B7EE3 mov [esp+0x4C], edx
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 004B7EE7 movss xmm1, dword ptr [esp+0x4C]
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 004B7EED movss [esp+0x48], xmm2
    c.ecx = R32(c.esp + 0x48u);  // 004B7EF3 mov ecx, [esp+0x48]
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 004B7EF7 movss [esp+0x4C], xmm1
    c.edx = R32(c.esp + 0x4Cu);  // 004B7EFD mov edx, [esp+0x4C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004B7F01 movss [esp+0x50], xmm0
    c.eax = R32(c.esp + 0x50u);  // 004B7F07 mov eax, [esp+0x50]
    Push(c, 0x5DCu);  // 004B7F0B push 0x5DC
    W32(c.esp + 0x34u, c.ecx);  // 004B7F10 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 004B7F14 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 004B7F18 mov [esp+0x3C], eax
    CallAt(c, R32(0x92222Cu), 0x004B7F22);  // 004B7F1C call [0x0092222C]
    c.eax = c.eax - 0x2EEu;  // 004B7F22 sub eax, 0x2EE
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004B7F27 cvtsi2ss xmm0, eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004B7F2B movss [esp+0x2C], xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x88u));  // 004B7F31 addss xmm0, [esp+0x88]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004B7F3A movss [esp+0x30], xmm0
    Push(c, 0x1F4u);  // 004B7F40 push 0x1F4
    CallAt(c, R32(0x92222Cu), 0x004B7F4B);  // 004B7F45 call [0x0092222C]
    c.ecx = R32(c.esp + 0x34u);  // 004B7F4B mov ecx, [esp+0x34]
    c.eax = c.eax - 0xFAu;  // 004B7F4F sub eax, 0xFA
    W32(c.esp + 0x34u, c.ecx);  // 004B7F54 mov [esp+0x34], ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004B7F58 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 004B7F5C addss xmm0, [esp+0x34]
    Push(c, 0x1F4u);  // 004B7F62 push 0x1F4
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004B7F67 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92222Cu), 0x004B7F73);  // 004B7F6D call [0x0092222C]
    LoadSS(c, 0, R32(c.esp + 0x90u));  // 004B7F73 movss xmm0, dword ptr [esp+0x90]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 004B7F7C subss xmm0, [esp+0x34]
    c.eax = c.eax + 0xFFFFFF06u;  // 004B7F82 add eax, 0xFFFFFF06
    c.esp = c.esp + 0x24u;  // 004B7F87 add esp, 0x24
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 004B7F8A cvtsi2ss xmm1, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 004B7F8E addss xmm0, xmm1
    Push(c, 0x83AB98u);  // 004B7F92 push 0x83AB98
    c.ecx = c.esp + 0x6Cu;  // 004B7F97 lea ecx, [esp+0x6C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004B7F9B movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x004B7FA6);  // 004B7FA1 call 0x0011EB50
    Push(c, 0x0u);  // 004B7FA6 push 0x00
    Push(c, 0x0u);  // 004B7FA8 push 0x00
    c.edx = c.esp + 0x2Cu;  // 004B7FAA lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004B7FAE push edx
    c.eax = c.esp + 0x74u;  // 004B7FAF lea eax, [esp+0x74]
    Push(c, c.eax);  // 004B7FB3 push eax
    W32(c.esp + 0x6Cu, 0x0u);  // 004B7FB4 mov dword ptr [esp+0x6C], 0x00
    CallAt(c, R32(0x9222F4u), 0x004B7FC2);  // 004B7FBC call [0x009222F4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004B7FC2 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 004B7FC5 add esp, 0x10
    c.ecx = c.esp + 0x68u;  // 004B7FC8 lea ecx, [esp+0x68]
    c.esi = c.eax;  // 004B7FCC mov esi, eax
    W32(c.esp + 0x5Cu, c.edi);  // 004B7FCE mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x004B7FD7);  // 004B7FD2 call 0x0011D640
    Push(c, 0x7FD130u);  // 004B7FD7 push 0x7FD130
    c.ecx = c.esp + 0x6Cu;  // 004B7FDC lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x004B7FE5);  // 004B7FE0 call 0x0011EB50
    c.ecx = R32(0x921D6Cu);  // 004B7FE5 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x898u);  // 004B7FEB mov eax, [ecx+0x898]
    Push(c, c.eax);  // 004B7FF1 push eax
    c.edx = c.esp + 0x6Cu;  // 004B7FF2 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 004B7FF6 push edx
    Push(c, c.esi);  // 004B7FF7 push esi
    W32(c.esp + 0x68u, 0x1u);  // 004B7FF8 mov dword ptr [esp+0x68], 0x01
    CallAt(c, R32(0x922548u), 0x004B8006);  // 004B8000 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004B8006 add esp, 0x0C
    c.ecx = c.esp + 0x68u;  // 004B8009 lea ecx, [esp+0x68]
    W32(c.esp + 0x5Cu, c.edi);  // 004B800D mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x004B8016);  // 004B8011 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 004B8016 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 004B8019 movss xmm1, dword ptr [0x0083EB60]
    c.esp = c.esp - 0xCu;  // 004B8021 sub esp, 0x0C
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004B8024 movss [esp+0x74], xmm0
    c.ecx = R32(c.esp + 0x74u);  // 004B802A mov ecx, [esp+0x74]
    c.eax = c.esp;  // 004B802E mov eax, esp
    W32(c.eax, c.ecx);  // 004B8030 mov [eax], ecx
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 004B8032 movss [esp+0x78], xmm1
    c.edx = R32(c.esp + 0x78u);  // 004B8038 mov edx, [esp+0x78]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004B803C movss [esp+0x7C], xmm0
    c.ecx = R32(c.esp + 0x7Cu);  // 004B8042 mov ecx, [esp+0x7C]
    W32(c.eax + 0x4u, c.edx);  // 004B8046 mov [eax+0x04], edx
    Push(c, c.esi);  // 004B8049 push esi
    W32(c.eax + 0x8u, c.ecx);  // 004B804A mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x004B8053);  // 004B804D call [0x00922BA4]
    Push(c, 0x0u);  // 004B8053 push 0x00
    CallAt(c, 0x0011E540, 0x004B805A);  // 004B8055 call 0x0011E540
    Push(c, 0x3E800000u);  // 004B805A push 0x3E800000
    Push(c, c.esi);  // 004B805F push esi
    CallAt(c, R32(0x9223ACu), 0x004B8066);  // 004B8060 call [0x009223AC]
    c.eax = R32(c.esp + 0x40u);  // 004B8066 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 004B806A mov ecx, [esp+0x44]
    c.esp = c.esp + 0x10u;  // 004B806E add esp, 0x10
    c.edx = c.esp;  // 004B8071 mov edx, esp
    W32(c.edx, c.eax);  // 004B8073 mov [edx], eax
    c.eax = R32(c.esp + 0x38u);  // 004B8075 mov eax, [esp+0x38]
    W32(c.edx + 0x4u, c.ecx);  // 004B8079 mov [edx+0x04], ecx
    Push(c, c.esi);  // 004B807C push esi
    W32(c.edx + 0x8u, c.eax);  // 004B807D mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x004B8086);  // 004B8080 call [0x00922B24]
    Push(c, 0x5u);  // 004B8086 push 0x05
    CallAt(c, R32(0x92222Cu), 0x004B808E);  // 004B8088 call [0x0092222C]
    c.ecx = R32(c.esp + 0x88u);  // 004B808E mov ecx, [esp+0x88]
    Push(c, 0x3u);  // 004B8095 push 0x03
    c.ebp = c.eax + c.ecx * 1;  // 004B8097 lea ebp, [eax+ecx*1]
    CallAt(c, R32(0x92222Cu), 0x004B80A0);  // 004B809A call [0x0092222C]
    c.esp = c.esp + 0x18u;  // 004B80A0 add esp, 0x18
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 004B80A3 sub eax, 0x00
    if (ua != ub) {  // 004B80A6 jz 0x004B8145
        c.eax = c.eax - 1u;  // 004B80AC dec eax
        if (c.eax != 0) {  // 004B80AD jz 0x004B8117
            c.eax = c.eax - 1u;  // 004B80AF dec eax
            if (c.eax != 0) {  // 004B80B0 jz 0x004B80E9
                Push(c, 0x7FD4F8u);  // 004B80B2 push 0x7FD4F8
                c.ecx = c.esp + 0x78u;  // 004B80B7 lea ecx, [esp+0x78]
                CallAt(c, 0x0011EB50, 0x004B80C0);  // 004B80BB call 0x0011EB50
                Push(c, 0x0u);  // 004B80C0 push 0x00
                Push(c, 0x0u);  // 004B80C2 push 0x00
                Push(c, 0x0u);  // 004B80C4 push 0x00
                c.edx = c.esp + 0x80u;  // 004B80C6 lea edx, [esp+0x80]
                Push(c, c.edx);  // 004B80CD push edx
                Push(c, c.esi);  // 004B80CE push esi
                W32(c.esp + 0x70u, 0x5u);  // 004B80CF mov dword ptr [esp+0x70], 0x05
                CallAt(c, R32(0x9221DCu), 0x004B80DD);  // 004B80D7 call [0x009221DC]
                c.ecx = c.esp + 0x88u;  // 004B80DD lea ecx, [esp+0x88]
                goto loc_004B8171;  // 004B80E4 jmp 0x004B8171
            }
            Push(c, 0x7FD4ECu);  // 004B80E9 push 0x7FD4EC
            c.ecx = c.esp + 0x6Cu;  // 004B80EE lea ecx, [esp+0x6C]
            CallAt(c, 0x0011EB50, 0x004B80F7);  // 004B80F2 call 0x0011EB50
            Push(c, 0x0u);  // 004B80F7 push 0x00
            Push(c, 0x0u);  // 004B80F9 push 0x00
            Push(c, 0x0u);  // 004B80FB push 0x00
            c.eax = c.esp + 0x74u;  // 004B80FD lea eax, [esp+0x74]
            Push(c, c.eax);  // 004B8101 push eax
            Push(c, c.esi);  // 004B8102 push esi
            W32(c.esp + 0x70u, 0x4u);  // 004B8103 mov dword ptr [esp+0x70], 0x04
            CallAt(c, R32(0x9221DCu), 0x004B8111);  // 004B810B call [0x009221DC]
            c.ecx = c.esp + 0x7Cu;  // 004B8111 lea ecx, [esp+0x7C]
            goto loc_004B8171;  // 004B8115 jmp 0x004B8171
        }
        Push(c, 0x7FD4E0u);  // 004B8117 push 0x7FD4E0
        c.ecx = c.esp + 0x14u;  // 004B811C lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x004B8125);  // 004B8120 call 0x0011EB50
        Push(c, 0x0u);  // 004B8125 push 0x00
        Push(c, 0x0u);  // 004B8127 push 0x00
        Push(c, 0x0u);  // 004B8129 push 0x00
        c.ecx = c.esp + 0x1Cu;  // 004B812B lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004B812F push ecx
        Push(c, c.esi);  // 004B8130 push esi
        W32(c.esp + 0x70u, 0x3u);  // 004B8131 mov dword ptr [esp+0x70], 0x03
        CallAt(c, R32(0x9221DCu), 0x004B813F);  // 004B8139 call [0x009221DC]
        c.ecx = c.esp + 0x24u;  // 004B813F lea ecx, [esp+0x24]
        goto loc_004B8171;  // 004B8143 jmp 0x004B8171
    }
    Push(c, 0x7FD4F8u);  // 004B8145 push 0x7FD4F8
    c.ecx = c.esp + 0x18u;  // 004B814A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004B8153);  // 004B814E call 0x0011EB50
    Push(c, 0x0u);  // 004B8153 push 0x00
    Push(c, 0x0u);  // 004B8155 push 0x00
    Push(c, 0x0u);  // 004B8157 push 0x00
    c.edx = c.esp + 0x20u;  // 004B8159 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004B815D push edx
    Push(c, c.esi);  // 004B815E push esi
    W32(c.esp + 0x70u, 0x2u);  // 004B815F mov dword ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9221DCu), 0x004B816D);  // 004B8167 call [0x009221DC]
    c.ecx = c.esp + 0x28u;  // 004B816D lea ecx, [esp+0x28]
loc_004B8171:
    c.esp = c.esp + 0x14u;  // 004B8171 add esp, 0x14
    W32(c.esp + 0x5Cu, c.edi);  // 004B8174 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x004B817D);  // 004B8178 call 0x0011D640
    LoadSS(c, 3, R32(0x83EBF8u));  // 004B817D movss xmm3, dword ptr [0x0083EBF8]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 004B8185 movss xmm0, dword ptr [esp+0x20]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 004B818B movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 004B8191 movss xmm2, dword ptr [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 004B8197 subss xmm0, [esp+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x28u);  // 004B819D subss xmm1, [esp+0x28]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x24u);  // 004B81A3 subss xmm2, [esp+0x24]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 004B81A9 mulss xmm2, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 004B81AD mulss xmm1, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 004B81B1 mulss xmm0, xmm3
    Push(c, 0x3Du);  // 004B81B5 push 0x3D
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 004B81B7 movss [esp+0x34], xmm2
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 004B81BD movss [esp+0x38], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004B81C3 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x92222Cu), 0x004B81CF);  // 004B81C9 call [0x0092222C]
    c.edi = c.eax;  // 004B81CF mov edi, eax
    c.eax = 0x66666667u;  // 004B81D1 mov eax, 0x66666667
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ebp); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 004B81D6 imul ebp
    c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 004B81D8 sar edx, 0x02
    c.eax = c.edx;  // 004B81DB mov eax, edx
    c.edi = c.edi - 0x1Eu;  // 004B81DD sub edi, 0x1E
    c.eax = c.eax >> 31u;  // 004B81E0 shr eax, 0x1F
    c.esp = c.esp + 0x4u;  // 004B81E3 add esp, 0x04
    c.eax = c.eax + c.edx;  // 004B81E6 add eax, edx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004B81E8 cvtsi2ss xmm0, eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004B81EC movss [esp+0x14], xmm0
    c.ebp = R32(c.esp + 0x14u);  // 004B81F2 mov ebp, [esp+0x14]
    W32(c.esp + 0x74u, c.edi);  // 004B81F6 mov [esp+0x74], edi
    SetLow8(c.ebx, 0x1u);  // 004B81FA mov bl, 0x01
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004B81FC movss [esp+0x10], xmm0
    W32(c.esp + 0x68u, 0xAu);  // 004B8202 mov dword ptr [esp+0x68], 0x0A
    c.ebx = c.ebx;  // 004B820A lea ebx, [ebx]
loc_004B8210:
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 004B8210 movss xmm0, dword ptr [esp+0x2C]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 004B8216 movss xmm1, dword ptr [esp+0x34]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 004B821C movss xmm2, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x38u));  // 004B8222 addss xmm0, [esp+0x38]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 004B8228 addss xmm1, [esp+0x28]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x30u));  // 004B822E addss xmm2, [esp+0x30]
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 004B8234 movss [esp+0x3C], xmm2
    c.ecx = R32(c.esp + 0x3Cu);  // 004B823A mov ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 004B823E movss [esp+0x40], xmm1
    c.edx = R32(c.esp + 0x40u);  // 004B8244 mov edx, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004B8248 movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 004B824E mov eax, [esp+0x44]
    Push(c, 0x43480000u);  // 004B8252 push 0x43480000
    W32(c.esp + 0x1Cu, c.ecx);  // 004B8257 mov [esp+0x1C], ecx
    W32(c.esp + 0x20u, c.edx);  // 004B825B mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 004B825F mov [esp+0x24], eax
    CallAt(c, R32(0x922230u), 0x004B8269);  // 004B8263 call [0x00922230]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004B8269 fadd [esp+0x1C]
    Push(c, 0x43480000u);  // 004B826D push 0x43480000
    { uint32_t ea = (uint32_t)(0x83EB90u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004B8272 fsub [0x0083EB90]
    FstpF(c, c.esp + 0x20u);  // 004B8278 fstp [esp+0x20]
    CallAt(c, R32(0x922230u), 0x004B8282);  // 004B827C call [0x00922230]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004B8282 fadd [esp+0x24]
    Push(c, 0x43480000u);  // 004B8286 push 0x43480000
    { uint32_t ea = (uint32_t)(0x83EB90u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004B828B fsub [0x0083EB90]
    FstpF(c, c.esp + 0x28u);  // 004B8291 fstp [esp+0x28]
    CallAt(c, R32(0x922230u), 0x004B829B);  // 004B8295 call [0x00922230]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B829B mov ecx, [esp+0x1C]
    Push(c, 0x0u);  // 004B829F push 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004B82A1 fadd [esp+0x30]
    Push(c, 0x0u);  // 004B82A5 push 0x00
    c.edx = c.ecx;  // 004B82A7 mov edx, ecx
    { uint32_t ea = (uint32_t)(0x83EB90u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004B82A9 fsub [0x0083EB90]
    Push(c, c.edx);  // 004B82AF push edx
    c.eax = c.esp + 0x30u;  // 004B82B0 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004B82B4 push eax
    Push(c, c.esi);  // 004B82B5 push esi
    FstpF(c, c.esp + 0x40u);  // 004B82B6 fstp [esp+0x40]
    W32(c.esp + 0x34u, c.ecx);  // 004B82BA mov [esp+0x34], ecx
    CallAt(c, R32(0x922794u), 0x004B82C4);  // 004B82BE call [0x00922794]
    { uint32_t ea = (uint32_t)(c.esp + 0x94u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004B82C4 fild [esp+0x94]
    Push(c, 0x0u);  // 004B82CB push 0x00
    Push(c, 0x0u);  // 004B82CD push 0x00
    FstpF(c, c.esp + 0x9Cu);  // 004B82CF fstp [esp+0x9C]
    c.ecx = R32(c.esp + 0x9Cu);  // 004B82D6 mov ecx, [esp+0x9C]
    Push(c, c.ebp);  // 004B82DD push ebp
    Push(c, c.ecx);  // 004B82DE push ecx
    Push(c, c.esi);  // 004B82DF push esi
    CallAt(c, R32(0x9227B4u), 0x004B82E6);  // 004B82E0 call [0x009227B4]
    c.esp = c.esp + 0x34u;  // 004B82E6 add esp, 0x34
    Push(c, 0x83AC7Cu);  // 004B82E9 push 0x83AC7C
    Push(c, c.ecx);  // 004B82EE push ecx
    c.eax = c.esp;  // 004B82EF mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 004B82F1 mov [esp+0x7C], esp
    W32(c.eax, c.esi);  // 004B82F5 mov [eax], esi
    CallAt(c, 0x0011E750, 0x004B82FC);  // 004B82F7 call 0x0011E750
    c.edx = c.esp + 0x50u;  // 004B82FC lea edx, [esp+0x50]
    Push(c, c.esi);  // 004B8300 push esi
    Push(c, c.edx);  // 004B8301 push edx
    CallAt(c, R32(0x922B20u), 0x004B8308);  // 004B8302 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B8308 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 004B830A mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 004B830E mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 004B8311 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 004B8315 mov eax, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 004B8318 add esp, 0x10
    ua = (c.ebx & 0xFF);
    W32(c.esp + 0x2Cu, c.eax);  // 004B831D mov [esp+0x2C], eax
    if (ua != 0) {  // 004B8321 jz 0x004B8329
        c.edi = 0u - c.edi;  // 004B8323 neg edi
        SetLow8(c.ebx, 0u);  // 004B8325 xor bl, bl
        goto loc_004B833B;  // 004B8327 jmp 0x004B833B
    }
    Push(c, 0x3Du);  // 004B8329 push 0x3D
    CallAt(c, R32(0x92222Cu), 0x004B8331);  // 004B832B call [0x0092222C]
    c.edi = c.eax;  // 004B8331 mov edi, eax
    c.esp = c.esp + 0x4u;  // 004B8333 add esp, 0x04
    c.edi = c.edi - 0x1Eu;  // 004B8336 sub edi, 0x1E
    SetLow8(c.ebx, 0x1u);  // 004B8339 mov bl, 0x01
loc_004B833B:
    c.eax = R32(c.esp + 0x68u);  // 004B833B mov eax, [esp+0x68]
    c.eax = c.eax - 1u;  // 004B833F dec eax
    ua = c.eax;
    W32(c.esp + 0x74u, c.edi);  // 004B8340 mov [esp+0x74], edi
    W32(c.esp + 0x68u, c.eax);  // 004B8344 mov [esp+0x68], eax
    if (ua != 0) goto loc_004B8210;  // 004B8348 jnz 0x004B8210
    Push(c, c.esi);  // 004B834E push esi
    CallAt(c, R32(0x922540u), 0x004B8355);  // 004B834F call [0x00922540]
    c.ecx = R32(c.esp + 0x58u);  // 004B8355 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x4u;  // 004B8359 add esp, 0x04
    c.edi = Pop(c);  // 004B835C pop edi
    c.esi = Pop(c);  // 004B835D pop esi
    c.ebp = Pop(c);  // 004B835E pop ebp
    W32(c.fs_base, c.ecx);  // 004B835F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B8366 pop ebx
    c.esp = c.esp + 0x50u;  // 004B8367 add esp, 0x50
    return Ret(c);  // 004B836A ret
}

// BroLvl_tunisia_WaitTill_4BBA00 (004BBA00): a piece of FUN_004bb960 (+0xA0); the texts TUN_E01LAA_DEL_Privateyou, TUN_E01LAB_TAN_Itsmyfaul, TUN_E01LAC_DEL_ThisistheU, TUN_E01LAD_TAN_Yessirsorr, TUN_E01L01_TA1_TheyveGotA, TUN_E01L02_TA2_LetsGetUpT, TUN_E01L03_TA1_WeHaveToKe, TUN_E01L04_TA2_KeepYourEy, TUN_E02L01_TA1_WatchThose, TUN_E02L02_TA2_ItsTooQuie; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, Scr_Wait, BroLvl_tunisia_WaitTill_4B48B0; the script interface's 0x92220C, 0x9221A4; an SEH frame
void BroLvl_tunisia_WaitTill_4BBA00(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004BBA00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004BBA06 push 0xFFFFFFFF
    Push(c, 0x343B02u);  // 004BBA08 push 0x343B02
    Push(c, c.eax);  // 004BBA0D push eax
    c.eax = R32(0x921D6Cu);  // 004BBA0E mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004BBA13 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004BBA1A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 004BBA1F push esi
    if (ua != 0) {  // 004BBA20 jz 0x004BBA27
        c.ecx = c.eax + 0x4u;  // 004BBA22 lea ecx, [eax+0x04]
        goto loc_004BBA29;  // 004BBA25 jmp 0x004BBA29
    }
    c.ecx = 0u;  // 004BBA27 xor ecx, ecx
loc_004BBA29:
    c.eax = 0xF973542Eu;  // 004BBA29 mov eax, 0xF973542E
    Push(c, c.eax);  // 004BBA2E push eax
    Push(c, c.ecx);  // 004BBA2F push ecx
    c.ecx = R32(c.ecx);  // 004BBA30 mov ecx, [ecx]
    c.eax = c.esp;  // 004BBA32 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004BBA34 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004BBA38 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BBA3F);  // 004BBA3A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004BBA3F add esp, 0x08
    Push(c, 0x7FDA18u);  // 004BBA42 push 0x7FDA18
    c.ecx = c.esp + 0x8u;  // 004BBA47 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004BBA50);  // 004BBA4B call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004BBA50 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004BBA55 push 0x00
    Push(c, 0x8AAB4BFu);  // 004BBA57 push 0x8AAB4BF
    c.edx = c.esp + 0xCu;  // 004BBA5C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004BBA60 push edx
    Push(c, c.eax);  // 004BBA61 push eax
    W32(c.esp + 0x24u, 0x0u);  // 004BBA62 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x004BBA70);  // 004BBA6A call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004BBA70 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 004BBA73 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004BBA76 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 004BBA7A mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x004BBA83);  // 004BBA7E call 0x0011D640
    c.eax = 0x8AAB4BFu;  // 004BBA83 mov eax, 0x8AAB4BF
    Push(c, c.eax);  // 004BBA88 push eax
    Push(c, c.ecx);  // 004BBA89 push ecx
    c.ecx = R32(0x921D88u);  // 004BBA8A mov ecx, [0x00921D88]
    c.eax = c.esp;  // 004BBA90 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004BBA92 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004BBA96 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BBA9D);  // 004BBA98 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004BBA9D add esp, 0x08
    Push(c, 0x7FD9FCu);  // 004BBAA0 push 0x7FD9FC
    c.ecx = c.esp + 0x8u;  // 004BBAA5 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004BBAAE);  // 004BBAA9 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004BBAAE mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004BBAB3 push 0x00
    Push(c, 0x24074319u);  // 004BBAB5 push 0x24074319
    c.edx = c.esp + 0xCu;  // 004BBABA lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004BBABE push edx
    Push(c, c.eax);  // 004BBABF push eax
    W32(c.esp + 0x24u, 0x1u);  // 004BBAC0 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x004BBACE);  // 004BBAC8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004BBACE add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004BBAD1 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 004BBAD5 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x004BBADE);  // 004BBAD9 call 0x0011D640
    c.eax = 0x24074319u;  // 004BBADE mov eax, 0x24074319
    Push(c, c.eax);  // 004BBAE3 push eax
    Push(c, c.ecx);  // 004BBAE4 push ecx
    c.ecx = R32(0x921D88u);  // 004BBAE5 mov ecx, [0x00921D88]
    c.eax = c.esp;  // 004BBAEB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004BBAED mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004BBAF1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BBAF8);  // 004BBAF3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004BBAF8 add esp, 0x08
    Push(c, 0x7FD9E0u);  // 004BBAFB push 0x7FD9E0
    c.ecx = c.esp + 0x8u;  // 004BBB00 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004BBB09);  // 004BBB04 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004BBB09 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004BBB0E push 0x00
    Push(c, 0x599E8C5u);  // 004BBB10 push 0x599E8C5
    c.edx = c.esp + 0xCu;  // 004BBB15 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004BBB19 push edx
    Push(c, c.eax);  // 004BBB1A push eax
    W32(c.esp + 0x24u, 0x2u);  // 004BBB1B mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x004BBB29);  // 004BBB23 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004BBB29 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004BBB2C lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 004BBB30 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x004BBB39);  // 004BBB34 call 0x0011D640
    c.eax = 0x599E8C5u;  // 004BBB39 mov eax, 0x599E8C5
    Push(c, c.eax);  // 004BBB3E push eax
    Push(c, c.ecx);  // 004BBB3F push ecx
    W32(c.esp + 0xCu, c.esp);  // 004BBB40 mov [esp+0x0C], esp
    c.eax = c.esp;  // 004BBB44 mov eax, esp
    c.ecx = R32(0x921D88u);  // 004BBB46 mov ecx, [0x00921D88]
    W32(c.eax, c.ecx);  // 004BBB4C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BBB53);  // 004BBB4E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004BBB53 add esp, 0x08
    Push(c, 0x7FD9C4u);  // 004BBB56 push 0x7FD9C4
    c.ecx = c.esp + 0x8u;  // 004BBB5B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004BBB64);  // 004BBB5F call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004BBB64 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004BBB69 push 0x00
    Push(c, 0x720F8ADFu);  // 004BBB6B push 0x720F8ADF
    c.edx = c.esp + 0xCu;  // 004BBB70 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004BBB74 push edx
    Push(c, c.eax);  // 004BBB75 push eax
    W32(c.esp + 0x24u, 0x3u);  // 004BBB76 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x92220Cu), 0x004BBB84);  // 004BBB7E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004BBB84 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004BBB87 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 004BBB8B mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x004BBB94);  // 004BBB8F call 0x0011D640
    c.eax = 0x720F8ADFu;  // 004BBB94 mov eax, 0x720F8ADF
    Push(c, c.eax);  // 004BBB99 push eax
    Push(c, c.ecx);  // 004BBB9A push ecx
    c.ecx = R32(0x921D88u);  // 004BBB9B mov ecx, [0x00921D88]
    c.eax = c.esp;  // 004BBBA1 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004BBBA3 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004BBBA7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BBBAE);  // 004BBBA9 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004BBBAE mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BBBB3 add esp, 0x08
    if (c.eax != 0) {  // 004BBBB8 jz 0x004BBBBF
        c.eax = c.eax + 0x4u;  // 004BBBBA add eax, 0x04
        goto loc_004BBBC1;  // 004BBBBD jmp 0x004BBBC1
    }
    c.eax = 0u;  // 004BBBBF xor eax, eax
loc_004BBBC1:
    c.eax = R32(c.eax);  // 004BBBC1 mov eax, [eax]
    Push(c, 0x5831570Du);  // 004BBBC3 push 0x5831570D
    Push(c, c.eax);  // 004BBBC8 push eax
    CallAt(c, R32(0x9221A4u), 0x004BBBCF);  // 004BBBC9 call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004BBBCF mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BBBD4 add esp, 0x08
    if (c.eax != 0) {  // 004BBBD9 jz 0x004BBBE0
        c.ecx = c.eax + 0x4u;  // 004BBBDB lea ecx, [eax+0x04]
        goto loc_004BBBE2;  // 004BBBDE jmp 0x004BBBE2
    }
    c.ecx = 0u;  // 004BBBE0 xor ecx, ecx
loc_004BBBE2:
    c.edx = R32(c.ecx);  // 004BBBE2 mov edx, [ecx]
    c.eax = 0x128FB533u;  // 004BBBE4 mov eax, 0x128FB533
    Push(c, c.eax);  // 004BBBE9 push eax
    Push(c, c.ecx);  // 004BBBEA push ecx
    c.eax = c.esp;  // 004BBBEB mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004BBBED mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004BBBF1 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004BBBF8);  // 004BBBF3 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004BBBF8 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BBBFD add esp, 0x08
    if (c.eax != 0) {  // 004BBC02 jz 0x004BBC09
        c.ecx = c.eax + 0x4u;  // 004BBC04 lea ecx, [eax+0x04]
        goto loc_004BBC0B;  // 004BBC07 jmp 0x004BBC0B
    }
    c.ecx = 0u;  // 004BBC09 xor ecx, ecx
loc_004BBC0B:
    c.eax = 0xEB28455Bu;  // 004BBC0B mov eax, 0xEB28455B
    Push(c, c.eax);  // 004BBC10 push eax
    Push(c, c.ecx);  // 004BBC11 push ecx
    c.ecx = R32(c.ecx);  // 004BBC12 mov ecx, [ecx]
    c.eax = c.esp;  // 004BBC14 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004BBC16 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004BBC1A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BBC21);  // 004BBC1C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004BBC21 add esp, 0x08
    Push(c, 0x7FD9A8u);  // 004BBC24 push 0x7FD9A8
    c.ecx = c.esp + 0x8u;  // 004BBC29 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004BBC32);  // 004BBC2D call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004BBC32 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004BBC37 push 0x00
    Push(c, 0xB215E12Fu);  // 004BBC39 push 0xB215E12F
    c.edx = c.esp + 0xCu;  // 004BBC3E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004BBC42 push edx
    Push(c, c.eax);  // 004BBC43 push eax
    W32(c.esp + 0x24u, 0x4u);  // 004BBC44 mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x92220Cu), 0x004BBC52);  // 004BBC4C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004BBC52 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004BBC55 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 004BBC59 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x004BBC62);  // 004BBC5D call 0x0011D640
    c.eax = 0xB215E12Fu;  // 004BBC62 mov eax, 0xB215E12F
    Push(c, c.eax);  // 004BBC67 push eax
    Push(c, c.ecx);  // 004BBC68 push ecx
    c.ecx = R32(0x921D88u);  // 004BBC69 mov ecx, [0x00921D88]
    c.eax = c.esp;  // 004BBC6F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004BBC71 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004BBC75 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BBC7C);  // 004BBC77 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004BBC7C add esp, 0x08
    Push(c, 0x7FD98Cu);  // 004BBC7F push 0x7FD98C
    c.ecx = c.esp + 0x8u;  // 004BBC84 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004BBC8D);  // 004BBC88 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004BBC8D mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004BBC92 push 0x00
    Push(c, 0xA6309C0Cu);  // 004BBC94 push 0xA6309C0C
    c.edx = c.esp + 0xCu;  // 004BBC99 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004BBC9D push edx
    Push(c, c.eax);  // 004BBC9E push eax
    W32(c.esp + 0x24u, 0x5u);  // 004BBC9F mov dword ptr [esp+0x24], 0x05
    CallAt(c, R32(0x92220Cu), 0x004BBCAD);  // 004BBCA7 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004BBCAD add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004BBCB0 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 004BBCB4 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x004BBCBD);  // 004BBCB8 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004BBCBD mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004BBCC4 jz 0x004BBCCB
        c.ecx = c.eax + 0x4u;  // 004BBCC6 lea ecx, [eax+0x04]
        goto loc_004BBCCD;  // 004BBCC9 jmp 0x004BBCCD
    }
    c.ecx = 0u;  // 004BBCCB xor ecx, ecx
loc_004BBCCD:
    c.eax = 0xAD36D16Du;  // 004BBCCD mov eax, 0xAD36D16D
    Push(c, c.eax);  // 004BBCD2 push eax
    Push(c, c.ecx);  // 004BBCD3 push ecx
    c.ecx = R32(c.ecx);  // 004BBCD4 mov ecx, [ecx]
    c.eax = c.esp;  // 004BBCD6 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004BBCD8 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004BBCDC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BBCE3);  // 004BBCDE call 0x0011E570
    Push(c, 0x40400000u);  // 004BBCE3 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004BBCED);  // 004BBCE8 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004BBCED add esp, 0x0C
    Push(c, 0x7FD970u);  // 004BBCF0 push 0x7FD970
    c.ecx = c.esp + 0x8u;  // 004BBCF5 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004BBCFE);  // 004BBCF9 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004BBCFE mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004BBD03 push 0x00
    Push(c, 0xDE99DC07u);  // 004BBD05 push 0xDE99DC07
    c.edx = c.esp + 0xCu;  // 004BBD0A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004BBD0E push edx
    Push(c, c.eax);  // 004BBD0F push eax
    W32(c.esp + 0x24u, 0x6u);  // 004BBD10 mov dword ptr [esp+0x24], 0x06
    CallAt(c, R32(0x92220Cu), 0x004BBD1E);  // 004BBD18 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004BBD1E add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004BBD21 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 004BBD25 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x004BBD2E);  // 004BBD29 call 0x0011D640
    c.eax = 0xDE99DC07u;  // 004BBD2E mov eax, 0xDE99DC07
    Push(c, c.eax);  // 004BBD33 push eax
    Push(c, c.ecx);  // 004BBD34 push ecx
    c.ecx = R32(0x921D88u);  // 004BBD35 mov ecx, [0x00921D88]
    c.eax = c.esp;  // 004BBD3B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004BBD3D mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004BBD41 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BBD48);  // 004BBD43 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004BBD48 add esp, 0x08
    Push(c, 0x7FD954u);  // 004BBD4B push 0x7FD954
    c.ecx = c.esp + 0x8u;  // 004BBD50 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004BBD59);  // 004BBD54 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004BBD59 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004BBD5E push 0x00
    Push(c, 0xCD88913Eu);  // 004BBD60 push 0xCD88913E
    c.edx = c.esp + 0xCu;  // 004BBD65 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004BBD69 push edx
    Push(c, c.eax);  // 004BBD6A push eax
    W32(c.esp + 0x24u, 0x7u);  // 004BBD6B mov dword ptr [esp+0x24], 0x07
    CallAt(c, R32(0x92220Cu), 0x004BBD79);  // 004BBD73 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004BBD79 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004BBD7C lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 004BBD80 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x004BBD89);  // 004BBD84 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004BBD89 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004BBD90 jz 0x004BBD97
        c.ecx = c.eax + 0x4u;  // 004BBD92 lea ecx, [eax+0x04]
        goto loc_004BBD99;  // 004BBD95 jmp 0x004BBD99
    }
    c.ecx = 0u;  // 004BBD97 xor ecx, ecx
loc_004BBD99:
    c.eax = 0x14849BA9u;  // 004BBD99 mov eax, 0x14849BA9
    Push(c, c.eax);  // 004BBD9E push eax
    Push(c, c.ecx);  // 004BBD9F push ecx
    c.ecx = R32(c.ecx);  // 004BBDA0 mov ecx, [ecx]
    c.eax = c.esp;  // 004BBDA2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004BBDA4 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004BBDA8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BBDAF);  // 004BBDAA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004BBDAF add esp, 0x08
    Push(c, 0x7FD938u);  // 004BBDB2 push 0x7FD938
    c.ecx = c.esp + 0x8u;  // 004BBDB7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004BBDC0);  // 004BBDBB call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004BBDC0 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004BBDC5 push 0x00
    Push(c, 0x57EAB892u);  // 004BBDC7 push 0x57EAB892
    c.edx = c.esp + 0xCu;  // 004BBDCC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004BBDD0 push edx
    Push(c, c.eax);  // 004BBDD1 push eax
    W32(c.esp + 0x24u, 0x8u);  // 004BBDD2 mov dword ptr [esp+0x24], 0x08
    CallAt(c, R32(0x92220Cu), 0x004BBDE0);  // 004BBDDA call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004BBDE0 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004BBDE3 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 004BBDE7 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x004BBDF0);  // 004BBDEB call 0x0011D640
    c.eax = 0x57EAB892u;  // 004BBDF0 mov eax, 0x57EAB892
    Push(c, c.eax);  // 004BBDF5 push eax
    Push(c, c.ecx);  // 004BBDF6 push ecx
    c.ecx = R32(0x921D88u);  // 004BBDF7 mov ecx, [0x00921D88]
    c.eax = c.esp;  // 004BBDFD mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004BBDFF mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004BBE03 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BBE0A);  // 004BBE05 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004BBE0A add esp, 0x08
    Push(c, 0x7FD91Cu);  // 004BBE0D push 0x7FD91C
    c.ecx = c.esp + 0xCu;  // 004BBE12 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004BBE1B);  // 004BBE16 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004BBE1B mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004BBE20 push 0x00
    Push(c, 0xE7BE60Cu);  // 004BBE22 push 0xE7BE60C
    c.edx = c.esp + 0x10u;  // 004BBE27 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004BBE2B push edx
    Push(c, c.eax);  // 004BBE2C push eax
    W32(c.esp + 0x24u, 0x9u);  // 004BBE2D mov dword ptr [esp+0x24], 0x09
    CallAt(c, R32(0x92220Cu), 0x004BBE3B);  // 004BBE35 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004BBE3B add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004BBE3E lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 004BBE42 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x004BBE4B);  // 004BBE46 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004BBE4B mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004BBE52 jz 0x004BBE59
        c.eax = c.eax + 0x4u;  // 004BBE54 add eax, 0x04
        goto loc_004BBE5B;  // 004BBE57 jmp 0x004BBE5B
    }
    c.eax = 0u;  // 004BBE59 xor eax, eax
loc_004BBE5B:
    c.edx = R32(c.eax);  // 004BBE5B mov edx, [eax]
    Push(c, c.ecx);  // 004BBE5D push ecx
    c.ecx = c.esp;  // 004BBE5E mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BBE60 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 004BBE64 mov [ecx], edx
    CallAt(c, 0x004B48B0, 0x004BBE6B);  // 004BBE66 call 0x004B48B0
    c.ecx = R32(c.esp + 0x10u);  // 004BBE6B mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 004BBE6F add esp, 0x04
    W32(c.fs_base, c.ecx);  // 004BBE72 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004BBE79 pop esi
    c.esp = c.esp + 0x14u;  // 004BBE7A add esp, 0x14
    return Ret(c);  // 004BBE7D ret
}

// BroLvl_tunisia_Event7Flak1_WaitLoop_4C41F0 (004C41F0): the texts targetname, dkramer_174, dkramer_179, dkramer_184, dkramer_177, dkramer_180, event7_flak1, stopthink; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize, Scr_Wait, Scr_HashName; the script interface's 0x9221D0, 0x922214, 0x922210, 0x92297C, 0x9221C4, 0x9221A4, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_tunisia_Event7Flak1_WaitLoop_4C41F0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004C41F0 push 0xFFFFFFFF
    Push(c, 0x3444BFu);  // 004C41F2 push 0x3444BF
    c.eax = R32(c.fs_base);  // 004C41F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C41FD push eax
    W32(c.fs_base, c.esp);  // 004C41FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004C4205 sub esp, 0x14
    Push(c, c.ebx);  // 004C4208 push ebx
    Push(c, c.ebp);  // 004C4209 push ebp
    Push(c, c.esi);  // 004C420A push esi
    Push(c, c.edi);  // 004C420B push edi
    Push(c, 0x82DDA8u);  // 004C420C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004C4211 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C421A);  // 004C4215 call 0x0011EB50
    Push(c, 0x7FE6ECu);  // 004C421A push 0x7FE6EC
    c.ecx = c.esp + 0x14u;  // 004C421F lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0x0u);  // 004C4223 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011EB50, 0x004C4230);  // 004C422B call 0x0011EB50
    Push(c, 0x0u);  // 004C4230 push 0x00
    Push(c, 0x0u);  // 004C4232 push 0x00
    c.eax = c.esp + 0x1Cu;  // 004C4234 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004C4238 push eax
    c.ecx = c.esp + 0x1Cu;  // 004C4239 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004C423D push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 004C423E mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221D0u), 0x004C4249);  // 004C4243 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004C4249 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004C424C lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 004C4250 mov ebp, eax
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 004C4252 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x004C425C);  // 004C4257 call 0x0011D640
    c.esi = c.esi | 0xFFFFFFFFu;  // 004C425C or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 004C425F lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.esi);  // 004C4263 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C426C);  // 004C4267 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C426C push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C4271 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C427A);  // 004C4275 call 0x0011EB50
    Push(c, 0x7FE6E0u);  // 004C427A push 0x7FE6E0
    c.ecx = c.esp + 0x18u;  // 004C427F lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0x2u);  // 004C4283 mov dword ptr [esp+0x30], 0x02
    CallAt(c, 0x0011EB50, 0x004C4290);  // 004C428B call 0x0011EB50
    Push(c, 0x0u);  // 004C4290 push 0x00
    Push(c, 0x0u);  // 004C4292 push 0x00
    c.edx = c.esp + 0x18u;  // 004C4294 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C4298 push edx
    c.eax = c.esp + 0x20u;  // 004C4299 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004C429D push eax
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 004C429E mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221D0u), 0x004C42A9);  // 004C42A3 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004C42A9 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004C42AC lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004C42B0 mov edi, eax
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 004C42B2 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D640, 0x004C42BC);  // 004C42B7 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C42BC lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 004C42C0 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C42C9);  // 004C42C4 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C42C9 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C42CE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C42D7);  // 004C42D2 call 0x0011EB50
    Push(c, 0x7FE6D4u);  // 004C42D7 push 0x7FE6D4
    c.ecx = c.esp + 0x18u;  // 004C42DC lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0x4u);  // 004C42E0 mov dword ptr [esp+0x30], 0x04
    CallAt(c, 0x0011EB50, 0x004C42ED);  // 004C42E8 call 0x0011EB50
    Push(c, 0x0u);  // 004C42ED push 0x00
    Push(c, 0x0u);  // 004C42EF push 0x00
    c.ecx = c.esp + 0x18u;  // 004C42F1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C42F5 push ecx
    c.edx = c.esp + 0x20u;  // 004C42F6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004C42FA push edx
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 004C42FB mov byte ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221D0u), 0x004C4306);  // 004C4300 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004C4306 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004C4309 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 004C430D mov [esp+0x20], eax
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 004C4311 mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D640, 0x004C431B);  // 004C4316 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C431B lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 004C431F mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C4328);  // 004C4323 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C4328 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C432D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C4336);  // 004C4331 call 0x0011EB50
    c.ebx = 0x6u;  // 004C4336 mov ebx, 0x06
    Push(c, 0x7FE6C8u);  // 004C433B push 0x7FE6C8
    c.ecx = c.esp + 0x18u;  // 004C4340 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 004C4344 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x004C434D);  // 004C4348 call 0x0011EB50
    Push(c, 0x0u);  // 004C434D push 0x00
    Push(c, 0x0u);  // 004C434F push 0x00
    c.eax = c.esp + 0x18u;  // 004C4351 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004C4355 push eax
    c.ecx = c.esp + 0x20u;  // 004C4356 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004C435A push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 004C435B mov byte ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9221D0u), 0x004C4366);  // 004C4360 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004C4366 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004C4369 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 004C436D mov [esp+0x18], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004C4371 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004C437A);  // 004C4375 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C437A lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 004C437E mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C4387);  // 004C4382 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C4387 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C438C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C4395);  // 004C4390 call 0x0011EB50
    c.ebx = 0x8u;  // 004C4395 mov ebx, 0x08
    Push(c, 0x7FE6BCu);  // 004C439A push 0x7FE6BC
    c.ecx = c.esp + 0x18u;  // 004C439F lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 004C43A3 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x004C43AC);  // 004C43A7 call 0x0011EB50
    Push(c, 0x0u);  // 004C43AC push 0x00
    Push(c, 0x0u);  // 004C43AE push 0x00
    c.edx = c.esp + 0x18u;  // 004C43B0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C43B4 push edx
    c.eax = c.esp + 0x20u;  // 004C43B5 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004C43B9 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x9u));  // 004C43BA mov byte ptr [esp+0x3C], 0x09
    CallAt(c, R32(0x9221D0u), 0x004C43C5);  // 004C43BF call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004C43C5 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004C43C8 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 004C43CC mov [esp+0x1C], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004C43D0 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004C43D9);  // 004C43D4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C43D9 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 004C43DD mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x004C43E6);  // 004C43E1 call 0x0011D640
    goto loc_004C43F0;  // 004C43E6 jmp 0x004C43F0
loc_004C43F0:
    c.esi = R32(0x921D6Cu);  // 004C43F0 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x93Cu);  // 004C43F6 mov eax, [esi+0x93C]
    c.esi = c.esi + 0x934u;  // 004C43FC add esi, 0x934
    ua = c.eax;
    c.ebx = 0x1u;  // 004C4404 mov ebx, 0x01
    if (int32_t(ua) == 0) {  // 004C4409 jnbe 0x004C4415
        Push(c, 0x4u);  // 004C440B push 0x04
        Push(c, c.ebx);  // 004C440D push ebx
        c.ecx = c.esi;  // 004C440E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C4415);  // 004C4410 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C4415 mov esi, [esi]
    c.ecx = R32(c.esi);  // 004C4417 mov ecx, [esi]
    Push(c, c.ecx);  // 004C4419 push ecx
    CallAt(c, R32(0x922214u), 0x004C4420);  // 004C441A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C4420 add esp, 0x04
    if (c.eax == 0) goto loc_004C4468;  // 004C4425 jz 0x004C4468
    c.esi = R32(0x921D6Cu);  // 004C4427 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x93Cu);  // 004C442D mov eax, [esi+0x93C]
    c.esi = c.esi + 0x934u;  // 004C4433 add esi, 0x934
    if (int32_t(c.eax) == 0) {  // 004C443B jnbe 0x004C4447
        Push(c, 0x4u);  // 004C443D push 0x04
        Push(c, c.ebx);  // 004C443F push ebx
        c.ecx = c.esi;  // 004C4440 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C4447);  // 004C4442 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C4447 mov esi, [esi]
    c.esi = R32(c.esi);  // 004C4449 mov esi, [esi]
    Push(c, c.esi);  // 004C444B push esi
    CallAt(c, R32(0x922210u), 0x004C4452);  // 004C444C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C4452 add esp, 0x04
    if (c.eax == 0) goto loc_004C4468;  // 004C4457 jz 0x004C4468
    Push(c, 0x3F800000u);  // 004C4459 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004C4463);  // 004C445E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4463 add esp, 0x04
    goto loc_004C43F0;  // 004C4466 jmp 0x004C43F0
loc_004C4468:
    Push(c, 0x2u);  // 004C4468 push 0x02
    Push(c, 0x37FF641Au);  // 004C446A push 0x37FF641A
    Push(c, c.ebp);  // 004C446F push ebp
    CallAt(c, R32(0x92297Cu), 0x004C4476);  // 004C4470 call [0x0092297C]
    Push(c, 0x3E99999Au);  // 004C4476 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x004C4480);  // 004C447B call 0x0011E4F0
    Push(c, 0x2u);  // 004C4480 push 0x02
    Push(c, 0x37FF641Au);  // 004C4482 push 0x37FF641A
    Push(c, c.edi);  // 004C4487 push edi
    CallAt(c, R32(0x92297Cu), 0x004C448E);  // 004C4488 call [0x0092297C]
    c.esp = c.esp + 0x1Cu;  // 004C448E add esp, 0x1C
loc_004C4491:
    c.esi = R32(0x921D6Cu);  // 004C4491 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x93Cu);  // 004C4497 mov eax, [esi+0x93C]
    c.esi = c.esi + 0x934u;  // 004C449D add esi, 0x934
    if (c.eax <= c.ebx) {  // 004C44A5 jnbe 0x004C44B2
        Push(c, 0x5u);  // 004C44A7 push 0x05
        Push(c, 0x2u);  // 004C44A9 push 0x02
        c.ecx = c.esi;  // 004C44AB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C44B2);  // 004C44AD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C44B2 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 004C44B4 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004C44B7 add eax, 0x04
    Push(c, c.edx);  // 004C44BA push edx
    CallAt(c, R32(0x922214u), 0x004C44C1);  // 004C44BB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C44C1 add esp, 0x04
    if (c.eax == 0) goto loc_004C450D;  // 004C44C6 jz 0x004C450D
    c.esi = R32(0x921D6Cu);  // 004C44C8 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x93Cu);  // 004C44CE mov eax, [esi+0x93C]
    c.esi = c.esi + 0x934u;  // 004C44D4 add esi, 0x934
    if (c.eax <= c.ebx) {  // 004C44DC jnbe 0x004C44E9
        Push(c, 0x5u);  // 004C44DE push 0x05
        Push(c, 0x2u);  // 004C44E0 push 0x02
        c.ecx = c.esi;  // 004C44E2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C44E9);  // 004C44E4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C44E9 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004C44EB add eax, 0x04
    c.eax = R32(c.eax);  // 004C44EE mov eax, [eax]
    Push(c, c.eax);  // 004C44F0 push eax
    CallAt(c, R32(0x922210u), 0x004C44F7);  // 004C44F1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C44F7 add esp, 0x04
    if (c.eax == 0) goto loc_004C450D;  // 004C44FC jz 0x004C450D
    Push(c, 0x3F800000u);  // 004C44FE push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004C4508);  // 004C4503 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4508 add esp, 0x04
    goto loc_004C4491;  // 004C450B jmp 0x004C4491
loc_004C450D:
    c.eax = R32(0x921D6Cu);  // 004C450D mov eax, [0x00921D6C]
    Push(c, 0x7FE6ACu);  // 004C4512 push 0x7FE6AC
    c.ecx = c.esp + 0x18u;  // 004C4517 lea ecx, [esp+0x18]
    W32(c.eax + 0x8FCu, c.ebx);  // 004C451B mov [eax+0x8FC], ebx
    CallAt(c, 0x0011EB50, 0x004C4526);  // 004C4521 call 0x0011EB50
    Push(c, 0x0u);  // 004C4526 push 0x00
    Push(c, 0x0u);  // 004C4528 push 0x00
    Push(c, 0x0u);  // 004C452A push 0x00
    c.ecx = c.esp + 0x20u;  // 004C452C lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004C4530 push 0xD786B4C
    Push(c, c.ecx);  // 004C4535 push ecx
    W32(c.esp + 0x40u, 0xAu);  // 004C4536 mov dword ptr [esp+0x40], 0x0A
    CallAt(c, R32(0x9221C4u), 0x004C4544);  // 004C453E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C4544 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004C4547 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004C454B mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004C454D mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C455A);  // 004C4555 call 0x0011D640
    Push(c, c.esi);  // 004C455A push esi
    CallAt(c, R32(0x922214u), 0x004C4561);  // 004C455B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C4561 add esp, 0x04
    if (c.eax == 0) goto loc_004C458E;  // 004C4566 jz 0x004C458E
loc_004C4568:
    Push(c, c.esi);  // 004C4568 push esi
    CallAt(c, R32(0x922210u), 0x004C456F);  // 004C4569 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C456F add esp, 0x04
    if (c.eax == 0) goto loc_004C458E;  // 004C4574 jz 0x004C458E
    Push(c, 0x3F800000u);  // 004C4576 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004C4580);  // 004C457B call 0x0011E4F0
    Push(c, c.esi);  // 004C4580 push esi
    CallAt(c, R32(0x922214u), 0x004C4587);  // 004C4581 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 004C4587 add esp, 0x08
    if (c.eax != 0) goto loc_004C4568;  // 004C458C jnz 0x004C4568
loc_004C458E:
    c.edx = R32(c.esp + 0x18u);  // 004C458E mov edx, [esp+0x18]
    Push(c, 0x2u);  // 004C4592 push 0x02
    Push(c, 0x37FF641Au);  // 004C4594 push 0x37FF641A
    Push(c, c.edx);  // 004C4599 push edx
    CallAt(c, R32(0x92297Cu), 0x004C45A0);  // 004C459A call [0x0092297C]
    Push(c, 0x3E4CCCCDu);  // 004C45A0 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C45AA);  // 004C45A5 call 0x0011E4F0
    c.eax = R32(c.esp + 0x2Cu);  // 004C45AA mov eax, [esp+0x2C]
    Push(c, 0x2u);  // 004C45AE push 0x02
    Push(c, 0x37FF641Au);  // 004C45B0 push 0x37FF641A
    Push(c, c.eax);  // 004C45B5 push eax
    CallAt(c, R32(0x92297Cu), 0x004C45BC);  // 004C45B6 call [0x0092297C]
    Push(c, 0x3DCCCCCDu);  // 004C45BC push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004C45C6);  // 004C45C1 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x40u);  // 004C45C6 mov ecx, [esp+0x40]
    Push(c, 0x2u);  // 004C45CA push 0x02
    Push(c, 0x37FF641Au);  // 004C45CC push 0x37FF641A
    Push(c, c.ecx);  // 004C45D1 push ecx
    CallAt(c, R32(0x92297Cu), 0x004C45D8);  // 004C45D2 call [0x0092297C]
    c.eax = R32(0x921D6Cu);  // 004C45D8 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x914u);  // 004C45DD mov ecx, [eax+0x914]
    c.esp = c.esp + 0x2Cu;  // 004C45E3 add esp, 0x2C
    if (int32_t(c.ecx) <= 0) goto loc_004C471D;  // 004C45E8 jle 0x004C471D
    c.ebp = 0u;  // 004C45EE xor ebp, ebp
    c.edi = c.ebx;  // 004C45F0 mov edi, ebx
loc_004C45F2:
    c.esi = c.eax + 0x90Cu;  // 004C45F2 lea esi, [eax+0x90C]
    c.eax = R32(c.esi + 0x8u);  // 004C45F8 mov eax, [esi+0x08]
    c.ebx = c.edi - 0x1u;  // 004C45FB lea ebx, [edi-0x01]
    if (c.ebx >= c.eax) {  // 004C4600 jb 0x004C460E
        c.edx = c.edi + 0x3u;  // 004C4602 lea edx, [edi+0x03]
        Push(c, c.edx);  // 004C4605 push edx
        Push(c, c.edi);  // 004C4606 push edi
        c.ecx = c.esi;  // 004C4607 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C460E);  // 004C4609 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C460E mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 004C4610 add eax, ebp
    c.eax = R32(c.eax);  // 004C4612 mov eax, [eax]
    Push(c, c.eax);  // 004C4614 push eax
    CallAt(c, R32(0x922214u), 0x004C461B);  // 004C4615 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C461B add esp, 0x04
    if (c.eax == 0) goto loc_004C4703;  // 004C4620 jz 0x004C4703
    c.esi = R32(0x921D6Cu);  // 004C4626 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C462C mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C4632 add esi, 0x90C
    if (c.ebx >= c.eax) {  // 004C463A jb 0x004C4648
        c.ecx = c.edi + 0x3u;  // 004C463C lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 004C463F push ecx
        Push(c, c.edi);  // 004C4640 push edi
        c.ecx = c.esi;  // 004C4641 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C4648);  // 004C4643 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C4648 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 004C464A add eax, ebp
    c.eax = R32(c.eax);  // 004C464C mov eax, [eax]
    Push(c, c.eax);  // 004C464E push eax
    CallAt(c, R32(0x922210u), 0x004C4655);  // 004C464F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C4655 add esp, 0x04
    if (c.eax == 0) goto loc_004C4703;  // 004C465A jz 0x004C4703
    c.esi = R32(0x921D6Cu);  // 004C4660 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C4666 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C466C add esi, 0x90C
    if (c.ebx >= c.eax) {  // 004C4674 jb 0x004C4682
        c.edx = c.edi + 0x3u;  // 004C4676 lea edx, [edi+0x03]
        Push(c, c.edx);  // 004C4679 push edx
        Push(c, c.edi);  // 004C467A push edi
        c.ecx = c.esi;  // 004C467B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C4682);  // 004C467D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C4682 mov esi, [esi]
    c.eax = c.esp + 0x20u;  // 004C4684 lea eax, [esp+0x20]
    Push(c, 0x7FDFA0u);  // 004C4688 push 0x7FDFA0
    Push(c, c.eax);  // 004C468D push eax
    c.esi = c.esi + c.ebp;  // 004C468E add esi, ebp
    CallAt(c, 0x0011D890, 0x004C4695);  // 004C4690 call 0x0011D890
    c.ecx = R32(c.eax);  // 004C4695 mov ecx, [eax]
    c.edx = R32(c.esi);  // 004C4697 mov edx, [esi]
    Push(c, c.ecx);  // 004C4699 push ecx
    Push(c, c.edx);  // 004C469A push edx
    CallAt(c, R32(0x9221A4u), 0x004C46A1);  // 004C469B call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004C46A1 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C46A7 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C46AD add esi, 0x90C
    c.esp = c.esp + 0x10u;  // 004C46B3 add esp, 0x10
    if (c.ebx >= c.eax) {  // 004C46B8 jb 0x004C46C6
        c.eax = c.edi + 0x3u;  // 004C46BA lea eax, [edi+0x03]
        Push(c, c.eax);  // 004C46BD push eax
        Push(c, c.edi);  // 004C46BE push edi
        c.ecx = c.esi;  // 004C46BF mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C46C6);  // 004C46C1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C46C6 mov eax, [esi]
    c.esi = R32(c.eax + c.ebp * 1);  // 004C46C8 mov esi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004C46CB add eax, ebp
    Push(c, 0xCu);  // 004C46CD push 0x0C
    CallAt(c, R32(0x922928u), 0x004C46D5);  // 004C46CF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C46D5 add esp, 0x04
    if (c.eax != 0) {  // 004C46DA jz 0x004C46EE
        W32(c.eax, 0x7F5BA0u);  // 004C46DC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B77A0u);  // 004C46E2 mov dword ptr [eax+0x04], 0x4B77A0
        W32(c.eax + 0x8u, c.esi);  // 004C46E9 mov [eax+0x08], esi
        goto loc_004C46F0;  // 004C46EC jmp 0x004C46F0
    }
    c.eax = 0u;  // 004C46EE xor eax, eax
loc_004C46F0:
    Push(c, 0x0u);  // 004C46F0 push 0x00
    Push(c, c.eax);  // 004C46F2 push eax
    Push(c, c.esi);  // 004C46F3 push esi
    Push(c, 0x0u);  // 004C46F4 push 0x00
    Push(c, 0x0u);  // 004C46F6 push 0x00
    Push(c, 0x0u);  // 004C46F8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C4700);  // 004C46FA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004C4700 add esp, 0x18
loc_004C4703:
    c.eax = R32(0x921D6Cu);  // 004C4703 mov eax, [0x00921D6C]
    c.edx = R32(c.eax + 0x914u);  // 004C4708 mov edx, [eax+0x914]
    c.edi = c.edi + 1u;  // 004C470E inc edi
    c.ecx = c.edi - 0x1u;  // 004C470F lea ecx, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 004C4712 add ebp, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_004C45F2;  // 004C4717 jl 0x004C45F2
loc_004C471D:
    c.ecx = R32(c.esp + 0x24u);  // 004C471D mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 004C4721 pop edi
    c.esi = Pop(c);  // 004C4722 pop esi
    c.ebp = Pop(c);  // 004C4723 pop ebp
    c.ebx = Pop(c);  // 004C4724 pop ebx
    W32(c.fs_base, c.ecx);  // 004C4725 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 004C472C add esp, 0x20
    return Ret(c);  // 004C472F ret
}

// BroLvl_tunisia_Event7Panzers_WaitLoop_4D2ED5 (004D2ED5): a piece of BroLvl_tunisia_Event7Panzers (+0x2B5); the texts tunisia_utility::CommendPlayer; calls DynArray_Resize, ScrField_script_accuracy, ScrField_Default_9A652FCD, Scr_HashName, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArray, Scr_Wait; the script interface's 0x922214, 0x922210, 0x922928, 0x92216C, 0x9221BC, 0x922880; a loop
void BroLvl_tunisia_Event7Panzers_WaitLoop_4D2ED5(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 004D2ED5 lea esp, [esp]
    c.esp = c.esp;  // 004D2EDC lea esp, [esp]
loc_004D2EE0:
    c.eax = R32(c.edi + 0x93Cu);  // 004D2EE0 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004D2EE6 add edi, 0x934
    c.ebx = c.esi - 0x1u;  // 004D2EEC lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 004D2EF1 jb 0x004D2EFF
        c.edx = c.esi + 0x3u;  // 004D2EF3 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D2EF6 push edx
        Push(c, c.esi);  // 004D2EF7 push esi
        c.ecx = c.edi;  // 004D2EF8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D2EFF);  // 004D2EFA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D2EFF mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 004D2F01 add eax, ebp
    c.eax = R32(c.eax);  // 004D2F03 mov eax, [eax]
    Push(c, c.eax);  // 004D2F05 push eax
    CallAt(c, R32(0x922214u), 0x004D2F0C);  // 004D2F06 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D2F0C add esp, 0x04
    if (c.eax == 0) goto loc_004D30DE;  // 004D2F11 jz 0x004D30DE
    c.edi = R32(0x921D6Cu);  // 004D2F17 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004D2F1D mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004D2F23 add edi, 0x934
    if (c.ebx >= c.eax) {  // 004D2F2B jb 0x004D2F39
        c.ecx = c.esi + 0x3u;  // 004D2F2D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004D2F30 push ecx
        Push(c, c.esi);  // 004D2F31 push esi
        c.ecx = c.edi;  // 004D2F32 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D2F39);  // 004D2F34 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D2F39 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 004D2F3B add eax, ebp
    c.eax = R32(c.eax);  // 004D2F3D mov eax, [eax]
    Push(c, c.eax);  // 004D2F3F push eax
    CallAt(c, R32(0x922210u), 0x004D2F46);  // 004D2F40 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D2F46 add esp, 0x04
    if (c.eax == 0) goto loc_004D30DE;  // 004D2F4B jz 0x004D30DE
    c.edi = R32(0x921D6Cu);  // 004D2F51 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004D2F57 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004D2F5D add edi, 0x934
    if (c.ebx >= c.eax) {  // 004D2F65 jb 0x004D2F73
        c.edx = c.esi + 0x3u;  // 004D2F67 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D2F6A push edx
        Push(c, c.esi);  // 004D2F6B push esi
        c.ecx = c.edi;  // 004D2F6C mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D2F73);  // 004D2F6E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D2F73 mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 004D2F75 mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004D2F78 add eax, ebp
    Push(c, 0xCu);  // 004D2F7A push 0x0C
    CallAt(c, R32(0x922928u), 0x004D2F82);  // 004D2F7C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D2F82 add esp, 0x04
    if (c.eax != 0) {  // 004D2F87 jz 0x004D2F9B
        W32(c.eax, 0x7F5BA0u);  // 004D2F89 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CED00u);  // 004D2F8F mov dword ptr [eax+0x04], 0x4CED00
        W32(c.eax + 0x8u, c.edi);  // 004D2F96 mov [eax+0x08], edi
        goto loc_004D2F9D;  // 004D2F99 jmp 0x004D2F9D
    }
    c.eax = 0u;  // 004D2F9B xor eax, eax
loc_004D2F9D:
    Push(c, 0x0u);  // 004D2F9D push 0x00
    Push(c, c.eax);  // 004D2F9F push eax
    Push(c, c.edi);  // 004D2FA0 push edi
    Push(c, 0x0u);  // 004D2FA1 push 0x00
    Push(c, 0x0u);  // 004D2FA3 push 0x00
    Push(c, 0x0u);  // 004D2FA5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D2FAD);  // 004D2FA7 call [0x0092216C]
    c.edi = R32(0x921D6Cu);  // 004D2FAD mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004D2FB3 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004D2FB9 add edi, 0x934
    c.esp = c.esp + 0x18u;  // 004D2FBF add esp, 0x18
    if (c.ebx >= c.eax) {  // 004D2FC4 jb 0x004D2FD2
        c.eax = c.esi + 0x3u;  // 004D2FC6 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D2FC9 push eax
        Push(c, c.esi);  // 004D2FCA push esi
        c.ecx = c.edi;  // 004D2FCB mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D2FD2);  // 004D2FCD call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D2FD2 mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 004D2FD4 mov edx, [eax+ebp*1]
    Push(c, c.ecx);  // 004D2FD7 push ecx
    c.eax = c.eax + c.ebp;  // 004D2FD8 add eax, ebp
    c.ecx = c.esp;  // 004D2FDA mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D2FDC mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D2FE0 mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D2FE7);  // 004D2FE2 call 0x00192770
    LoadSS(c, 0, R32(0x83EB9Cu));  // 004D2FE7 movss xmm0, dword ptr [0x0083EB9C]
    W32(c.eax, c.xmm[0].u[0]);  // 004D2FEF movss [eax], xmm0
    c.edi = R32(0x921D6Cu);  // 004D2FF3 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004D2FF9 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004D2FFF add edi, 0x934
    c.esp = c.esp + 0x4u;  // 004D3005 add esp, 0x04
    if (c.ebx >= c.eax) {  // 004D300A jb 0x004D3018
        c.eax = c.esi + 0x3u;  // 004D300C lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D300F push eax
        Push(c, c.esi);  // 004D3010 push esi
        c.ecx = c.edi;  // 004D3011 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D3018);  // 004D3013 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D3018 mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 004D301A mov edx, [eax+ebp*1]
    Push(c, c.ecx);  // 004D301D push ecx
    c.eax = c.eax + c.ebp;  // 004D301E add eax, ebp
    c.ecx = c.esp;  // 004D3020 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D3022 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D3026 mov [ecx], edx
    CallAt(c, 0x001297F0, 0x004D302D);  // 004D3028 call 0x001297F0
    W32(c.eax, 0x1u);  // 004D302D mov dword ptr [eax], 0x01
    c.edi = R32(0x921D6Cu);  // 004D3033 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004D3039 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004D303F add edi, 0x934
    c.esp = c.esp + 0x4u;  // 004D3045 add esp, 0x04
    if (c.ebx >= c.eax) {  // 004D304A jb 0x004D3058
        c.eax = c.esi + 0x3u;  // 004D304C lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D304F push eax
        Push(c, c.esi);  // 004D3050 push esi
        c.ecx = c.edi;  // 004D3051 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D3058);  // 004D3053 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D3058 mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 004D305A mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004D305D add eax, ebp
    Push(c, 0xCu);  // 004D305F push 0x0C
    CallAt(c, R32(0x922928u), 0x004D3067);  // 004D3061 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D3067 add esp, 0x04
    if (c.eax != 0) {  // 004D306C jz 0x004D3080
        W32(c.eax, 0x7F5BA0u);  // 004D306E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D3074 mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.edi);  // 004D307B mov [eax+0x08], edi
        goto loc_004D3082;  // 004D307E jmp 0x004D3082
    }
    c.eax = 0u;  // 004D3080 xor eax, eax
loc_004D3082:
    Push(c, 0x0u);  // 004D3082 push 0x00
    Push(c, c.eax);  // 004D3084 push eax
    Push(c, c.edi);  // 004D3085 push edi
    Push(c, 0x0u);  // 004D3086 push 0x00
    Push(c, 0x0u);  // 004D3088 push 0x00
    Push(c, 0x0u);  // 004D308A push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D3092);  // 004D308C call [0x0092216C]
    c.edi = R32(0x921D6Cu);  // 004D3092 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004D3098 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004D309E add edi, 0x934
    c.esp = c.esp + 0x18u;  // 004D30A4 add esp, 0x18
    if (c.ebx >= c.eax) {  // 004D30A9 jb 0x004D30B7
        c.ecx = c.esi + 0x3u;  // 004D30AB lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004D30AE push ecx
        Push(c, c.esi);  // 004D30AF push esi
        c.ecx = c.edi;  // 004D30B0 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D30B7);  // 004D30B2 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004D30B7 mov edi, [edi]
    c.edx = c.esp + 0x14u;  // 004D30B9 lea edx, [esp+0x14]
    Push(c, 0x7FD610u);  // 004D30BD push 0x7FD610
    Push(c, c.edx);  // 004D30C2 push edx
    c.edi = c.edi + c.ebp;  // 004D30C3 add edi, ebp
    CallAt(c, 0x0011D890, 0x004D30CA);  // 004D30C5 call 0x0011D890
    c.eax = R32(c.eax);  // 004D30CA mov eax, [eax]
    c.edi = R32(c.edi);  // 004D30CC mov edi, [edi]
    Push(c, c.eax);  // 004D30CE push eax
    Push(c, 0x6730AE8u);  // 004D30CF push 0x6730AE8
    Push(c, c.edi);  // 004D30D4 push edi
    CallAt(c, R32(0x9221BCu), 0x004D30DB);  // 004D30D5 call [0x009221BC]
    c.esp = c.esp + 0x14u;  // 004D30DB add esp, 0x14
loc_004D30DE:
    c.edi = R32(0x921D6Cu);  // 004D30DE mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004D30E4 mov eax, [edi+0x93C]
    c.esi = c.esi + 1u;  // 004D30EA inc esi
    c.edx = 0u;  // 004D30EB xor edx, edx
    c.ebp = c.ebp + 0x4u;  // 004D30ED add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 004D30F0 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004D30F5 setl dl
    c.eax = c.edx;  // 004D30F8 mov eax, edx
    if (c.eax != 0) goto loc_004D2EE0;  // 004D30FC jnz 0x004D2EE0
    c.eax = R32(c.edi + 0x93Cu);  // 004D3102 mov eax, [edi+0x93C]
    c.esi = c.edi + 0x934u;  // 004D3108 lea esi, [edi+0x934]
    c.edi = 0u;  // 004D310E xor edi, edi
    if (c.eax <= c.edi) {  // 004D3112 jnbe 0x004D311F
        Push(c, 0x4u);  // 004D3114 push 0x04
        Push(c, 0x1u);  // 004D3116 push 0x01
        c.ecx = c.esi;  // 004D3118 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D311F);  // 004D311A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D311F mov esi, [esi]
    c.esi = R32(c.esi);  // 004D3121 mov esi, [esi]
    Push(c, c.esi);  // 004D3123 push esi
    CallAt(c, R32(0x922880u), 0x004D312A);  // 004D3124 call [0x00922880]
    c.esi = R32(0x921D6Cu);  // 004D312A mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x93Cu);  // 004D3130 mov eax, [esi+0x93C]
    c.esi = c.esi + 0x934u;  // 004D3136 add esi, 0x934
    c.esp = c.esp + 0x4u;  // 004D313C add esp, 0x04
    if (c.eax <= 0x1u) {  // 004D3142 jnbe 0x004D314F
        Push(c, 0x5u);  // 004D3144 push 0x05
        Push(c, 0x2u);  // 004D3146 push 0x02
        c.ecx = c.esi;  // 004D3148 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D314F);  // 004D314A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D314F mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D3151 add eax, 0x04
    c.eax = R32(c.eax);  // 004D3154 mov eax, [eax]
    Push(c, c.eax);  // 004D3156 push eax
    CallAt(c, R32(0x922880u), 0x004D315D);  // 004D3157 call [0x00922880]
    c.esp = c.esp + 0x4u;  // 004D315D add esp, 0x04
loc_004D3160:
    c.eax = R32(0x921D6Cu);  // 004D3160 mov eax, [0x00921D6C]
    c.esp = c.esp - 0xCu;  // 004D3165 sub esp, 0x0C
    c.ecx = c.esp;  // 004D3168 mov ecx, esp
    c.eax = c.eax + 0x934u;  // 004D316A add eax, 0x934
    W32(c.esp + 0x24u, c.esp);  // 004D316F mov [esp+0x24], esp
    Push(c, c.eax);  // 004D3173 push eax
    W32(c.ecx, c.edi);  // 004D3174 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 004D3176 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 004D3179 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x004D3181);  // 004D317C call 0x0045C270
    c.eax = c.esp + 0x28u;  // 004D3181 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004D3185 push eax
    CallAt(c, 0x004C6750, 0x004D318B);  // 004D3186 call 0x004C6750
    c.eax = R32(c.eax);  // 004D318B mov eax, [eax]
    c.ecx = 0u;  // 004D318D xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 004D318F add esp, 0x10
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 004D3194 setnle cl
    c.eax = c.ecx;  // 004D3197 mov eax, ecx
    if (c.eax == c.edi) goto loc_004D32F4;  // 004D319B jz 0x004D32F4
    c.eax = R32(0x921D6Cu);  // 004D31A1 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x93Cu);  // 004D31A6 mov ecx, [eax+0x93C]
    c.edx = 0u;  // 004D31AC xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 004D31B0 setnle dl
    c.ecx = c.edx;  // 004D31B3 mov ecx, edx
    if (c.ecx == c.edi) goto loc_004D32E0;  // 004D31B7 jz 0x004D32E0
    c.esi = 0x1u;  // 004D31BD mov esi, 0x01
loc_004D31C2:
    c.ebp = c.eax + 0x934u;  // 004D31C2 lea ebp, [eax+0x934]
    c.eax = R32(c.ebp + 0x8u);  // 004D31C8 mov eax, [ebp+0x08]
    c.ebx = c.esi - 0x1u;  // 004D31CB lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 004D31D0 jb 0x004D31DE
        c.eax = c.esi + 0x3u;  // 004D31D2 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D31D5 push eax
        Push(c, c.esi);  // 004D31D6 push esi
        c.ecx = c.ebp;  // 004D31D7 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D31DE);  // 004D31D9 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D31DE mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 004D31E1 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D31E4 add eax, edi
    Push(c, c.ecx);  // 004D31E6 push ecx
    CallAt(c, R32(0x922214u), 0x004D31ED);  // 004D31E7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D31ED add esp, 0x04
    if (c.eax == 0) goto loc_004D32C6;  // 004D31F2 jz 0x004D32C6
    c.ebp = R32(0x921D6Cu);  // 004D31F8 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x93Cu);  // 004D31FE mov eax, [ebp+0x93C]
    c.ebp = c.ebp + 0x934u;  // 004D3204 add ebp, 0x934
    if (c.ebx >= c.eax) {  // 004D320C jb 0x004D321A
        c.edx = c.esi + 0x3u;  // 004D320E lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D3211 push edx
        Push(c, c.esi);  // 004D3212 push esi
        c.ecx = c.ebp;  // 004D3213 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D321A);  // 004D3215 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D321A mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 004D321D add eax, edi
    c.eax = R32(c.eax);  // 004D321F mov eax, [eax]
    Push(c, c.eax);  // 004D3221 push eax
    CallAt(c, R32(0x922210u), 0x004D3228);  // 004D3222 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D3228 add esp, 0x04
    if (c.eax == 0) goto loc_004D32C6;  // 004D322D jz 0x004D32C6
    c.ebp = R32(0x921D6Cu);  // 004D3233 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x93Cu);  // 004D3239 mov eax, [ebp+0x93C]
    c.ebp = c.ebp + 0x934u;  // 004D323F add ebp, 0x934
    if (c.ebx >= c.eax) {  // 004D3247 jb 0x004D3255
        c.eax = c.esi + 0x3u;  // 004D3249 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D324C push eax
        Push(c, c.esi);  // 004D324D push esi
        c.ecx = c.ebp;  // 004D324E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D3255);  // 004D3250 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D3255 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 004D3258 mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 004D325B push ecx
    c.eax = c.eax + c.edi;  // 004D325C add eax, edi
    c.ecx = c.esp;  // 004D325E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D3260 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D3264 mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D326B);  // 004D3266 call 0x00192770
    c.eax = R32(c.eax);  // 004D326B mov eax, [eax]
    c.ebp = R32(0x921D6Cu);  // 004D326D mov ebp, [0x00921D6C]
    c.ebp = c.ebp + 0x934u;  // 004D3273 add ebp, 0x934
    W32(c.esp + 0x18u, c.eax);  // 004D3279 mov [esp+0x18], eax
    c.eax = R32(c.ebp + 0x8u);  // 004D327D mov eax, [ebp+0x08]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 004D3280 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB58u));  // 004D3286 mulss xmm0, [0x0083EB58]
    c.esp = c.esp + 0x4u;  // 004D328E add esp, 0x04
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004D3293 movss [esp+0x10], xmm0
    if (ua >= ub) {  // 004D3299 jb 0x004D32A7
        c.ecx = c.esi + 0x3u;  // 004D329B lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004D329E push ecx
        Push(c, c.esi);  // 004D329F push esi
        c.ecx = c.ebp;  // 004D32A0 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004D32A7);  // 004D32A2 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004D32A7 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 004D32AA mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 004D32AD push ecx
    c.eax = c.eax + c.edi;  // 004D32AE add eax, edi
    c.ecx = c.esp;  // 004D32B0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004D32B2 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 004D32B6 mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D32BD);  // 004D32B8 call 0x00192770
    c.ecx = R32(c.esp + 0x14u);  // 004D32BD mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 004D32C1 add esp, 0x04
    W32(c.eax, c.ecx);  // 004D32C4 mov [eax], ecx
loc_004D32C6:
    c.eax = R32(0x921D6Cu);  // 004D32C6 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x93Cu);  // 004D32CB mov ecx, [eax+0x93C]
    c.esi = c.esi + 1u;  // 004D32D1 inc esi
    c.edx = c.esi - 0x1u;  // 004D32D2 lea edx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 004D32D5 add edi, 0x04
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_004D31C2;  // 004D32DA jl 0x004D31C2
loc_004D32E0:
    Push(c, 0x40400000u);  // 004D32E0 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004D32EA);  // 004D32E5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004D32EA add esp, 0x04
    c.edi = 0u;  // 004D32ED xor edi, edi
    goto loc_004D3160;  // 004D32EF jmp 0x004D3160
loc_004D32F4:
    c.ecx = R32(c.esp + 0x20u);  // 004D32F4 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 004D32F8 pop edi
    c.esi = Pop(c);  // 004D32F9 pop esi
    c.ebp = Pop(c);  // 004D32FA pop ebp
    W32(c.fs_base, c.ecx);  // 004D32FB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D3302 pop ebx
    c.esp = c.esp + 0x1Cu;  // 004D3303 add esp, 0x1C
    return Ret(c);  // 004D3306 ret
}

// BroLvl_tunisia_WaitFramesLoop_4DC750 (004DC750): calls Scr_WaitFrames, BroScr_AppendIfValidEnt, DynArray_Resize, CRT_ftol2, Scr_WaitTill, ScriptString_Copy, BroLvl_tunisia_MuzzleFlashShot, Scr_Wait, FUN_004dc3f0; the script interface's 0x922188, 0x9221A4, 0x9221C4, 0x922214, 0x922210, 0x922B20, 0x922268, 0x9228CC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitFramesLoop_4DC750(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 004DC750 push 0xFFFFFFFF
    Push(c, 0x3456C0u);  // 004DC752 push 0x3456C0
    c.eax = R32(c.fs_base);  // 004DC757 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004DC75D push eax
    W32(c.fs_base, c.esp);  // 004DC75E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xA4u;  // 004DC765 sub esp, 0xA4
    Push(c, c.ebx);  // 004DC76B push ebx
    Push(c, c.ebp);  // 004DC76C push ebp
    Push(c, c.esi);  // 004DC76D push esi
    Push(c, c.edi);  // 004DC76E push edi
    c.ebx = R32(c.esp + 0xC4u);  // 004DC76F mov ebx, [esp+0xC4]
    Push(c, 0x6730AE8u);  // 004DC776 push 0x6730AE8
    c.edi = 0u;  // 004DC77B xor edi, edi
    Push(c, c.ebx);  // 004DC77D push ebx
    W32(c.esp + 0xC4u, c.edi);  // 004DC77E mov [esp+0xC4], edi
    CallAt(c, R32(0x922188u), 0x004DC78B);  // 004DC785 call [0x00922188]
    Push(c, 0xA79D83C5u);  // 004DC78B push 0xA79D83C5
    Push(c, c.ebx);  // 004DC790 push ebx
    CallAt(c, R32(0x922188u), 0x004DC797);  // 004DC791 call [0x00922188]
    Push(c, 0xBC55CF1Eu);  // 004DC797 push 0xBC55CF1E
    Push(c, c.ebx);  // 004DC79C push ebx
    CallAt(c, R32(0x9221A4u), 0x004DC7A3);  // 004DC79D call [0x009221A4]
    Push(c, c.edi);  // 004DC7A3 push edi
    CallAt(c, 0x0011E540, 0x004DC7A9);  // 004DC7A4 call 0x0011E540
    Push(c, 0xBC55CF1Eu);  // 004DC7A9 push 0xBC55CF1E
    Push(c, c.ebx);  // 004DC7AE push ebx
    CallAt(c, R32(0x922188u), 0x004DC7B5);  // 004DC7AF call [0x00922188]
    W32(c.esp + 0x3Cu, c.edi);  // 004DC7B5 mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 004DC7B9 mov [esp+0x40], edi
    W32(c.esp + 0x44u, c.edi);  // 004DC7BD mov [esp+0x44], edi
    c.ecx = R32(0x921D6Cu);  // 004DC7C1 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x6ECu);  // 004DC7C7 mov edx, [ecx+0x6EC]
    c.esp = c.esp + 0x20u;  // 004DC7CD add esp, 0x20
    c.eax = c.esp;  // 004DC7D0 mov eax, esp
    W32(c.eax, c.edx);  // 004DC7D2 mov [eax], edx
    c.eax = c.esp + 0x1Cu;  // 004DC7D4 lea eax, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.esp);  // 004DC7D8 mov [esp+0x2C], esp
    Push(c, c.eax);  // 004DC7DC push eax
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 004DC7DD mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x001A8840, 0x004DC7EA);  // 004DC7E5 call 0x001A8840
    c.esi = R32(0x921D6Cu);  // 004DC7EA mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004DC7F0 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004DC7F6 add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004DC7FC add esp, 0x08
    if (c.eax <= c.edi) {  // 004DC801 jnbe 0x004DC80E
        Push(c, 0x4u);  // 004DC803 push 0x04
        Push(c, 0x1u);  // 004DC805 push 0x01
        c.ecx = c.esi;  // 004DC807 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004DC80E);  // 004DC809 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004DC80E mov esi, [esi]
    Push(c, c.ecx);  // 004DC810 push ecx
    c.ecx = R32(c.esi);  // 004DC811 mov ecx, [esi]
    c.eax = c.esp;  // 004DC813 mov eax, esp
    c.edx = c.esp + 0x1Cu;  // 004DC815 lea edx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.esp);  // 004DC819 mov [esp+0x2C], esp
    Push(c, c.edx);  // 004DC81D push edx
    W32(c.eax, c.ecx);  // 004DC81E mov [eax], ecx
    CallAt(c, 0x001A8840, 0x004DC825);  // 004DC820 call 0x001A8840
    c.esi = R32(0x921D6Cu);  // 004DC825 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004DC82B mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004DC831 add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004DC837 add esp, 0x08
    if (c.eax <= 0x1u) {  // 004DC83D jnbe 0x004DC84A
        Push(c, 0x5u);  // 004DC83F push 0x05
        Push(c, 0x2u);  // 004DC841 push 0x02
        c.ecx = c.esi;  // 004DC843 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004DC84A);  // 004DC845 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004DC84A mov eax, [esi]
    Push(c, c.ecx);  // 004DC84C push ecx
    c.eax = c.eax + 0x4u;  // 004DC84D add eax, 0x04
    c.eax = R32(c.eax);  // 004DC850 mov eax, [eax]
    c.ecx = c.esp;  // 004DC852 mov ecx, esp
    W32(c.ecx, c.eax);  // 004DC854 mov [ecx], eax
    c.ecx = c.esp + 0x1Cu;  // 004DC856 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.esp);  // 004DC85A mov [esp+0x2C], esp
    Push(c, c.ecx);  // 004DC85E push ecx
    CallAt(c, 0x001A8840, 0x004DC864);  // 004DC85F call 0x001A8840
    c.esi = R32(0x921D6Cu);  // 004DC864 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004DC86A mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004DC870 add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004DC876 add esp, 0x08
    if (c.eax <= 0x2u) {  // 004DC87C jnbe 0x004DC889
        Push(c, 0x6u);  // 004DC87E push 0x06
        Push(c, 0x3u);  // 004DC880 push 0x03
        c.ecx = c.esi;  // 004DC882 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004DC889);  // 004DC884 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004DC889 mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 004DC88B mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004DC88E add eax, 0x08
    Push(c, c.ecx);  // 004DC891 push ecx
    c.ecx = c.esp;  // 004DC892 mov ecx, esp
    c.eax = c.esp + 0x1Cu;  // 004DC894 lea eax, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.esp);  // 004DC898 mov [esp+0x2C], esp
    Push(c, c.eax);  // 004DC89C push eax
    W32(c.ecx, c.edx);  // 004DC89D mov [ecx], edx
    CallAt(c, 0x001A8840, 0x004DC8A4);  // 004DC89F call 0x001A8840
    Push(c, c.edi);  // 004DC8A4 push edi
    Push(c, c.edi);  // 004DC8A5 push edi
    Push(c, c.edi);  // 004DC8A6 push edi
    c.ecx = c.esp + 0xDCu;  // 004DC8A7 lea ecx, [esp+0xDC]
    Push(c, 0xD786B4Cu);  // 004DC8AE push 0xD786B4C
    Push(c, c.ecx);  // 004DC8B3 push ecx
    CallAt(c, R32(0x9221C4u), 0x004DC8BA);  // 004DC8B4 call [0x009221C4]
    c.esi = c.eax;  // 004DC8BA mov esi, eax
    Push(c, c.esi);  // 004DC8BC push esi
    W32(c.esp + 0x48u, c.esi);  // 004DC8BD mov [esp+0x48], esi
    CallAt(c, R32(0x922214u), 0x004DC8C7);  // 004DC8C1 call [0x00922214]
    c.esp = c.esp + 0x20u;  // 004DC8C7 add esp, 0x20
    if (c.eax == 0) goto loc_004DC8E4;  // 004DC8CC jz 0x004DC8E4
    Push(c, c.ecx);  // 004DC8CE push ecx
    c.eax = c.esp;  // 004DC8CF mov eax, esp
    c.edx = c.esp + 0x1Cu;  // 004DC8D1 lea edx, [esp+0x1C]
    W32(c.esp + 0x14u, c.esp);  // 004DC8D5 mov [esp+0x14], esp
    Push(c, c.edx);  // 004DC8D9 push edx
    W32(c.eax, c.esi);  // 004DC8DA mov [eax], esi
    CallAt(c, 0x001A8840, 0x004DC8E1);  // 004DC8DC call 0x001A8840
loc_004DC8E1:
    c.esp = c.esp + 0x8u;  // 004DC8E1 add esp, 0x08
loc_004DC8E4:
    c.eax = R32(0x921D6Cu);  // 004DC8E4 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x858u);  // 004DC8E9 mov ecx, [eax+0x858]
    c.esi = R32(0x922E84u);  // 004DC8EF mov esi, [0x00922E84]
    Push(c, c.ecx);  // 004DC8F5 push ecx
    W32(c.esp + 0x28u, c.esi);  // 004DC8F6 mov [esp+0x28], esi
    W32(c.esp + 0x14u, 0xF42400u);  // 004DC8FA mov dword ptr [esp+0x14], 0xF42400
    CallAt(c, R32(0x922214u), 0x004DC908);  // 004DC902 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004DC908 add esp, 0x04
    if (c.eax == 0) goto loc_004DCB09;  // 004DC90D jz 0x004DCB09
    c.edx = R32(0x921D6Cu);  // 004DC913 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x858u);  // 004DC919 mov eax, [edx+0x858]
    Push(c, c.eax);  // 004DC91F push eax
    CallAt(c, R32(0x922210u), 0x004DC926);  // 004DC920 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004DC926 add esp, 0x04
    if (c.eax == 0) goto loc_004DCB09;  // 004DC92B jz 0x004DCB09
    c.ecx = R32(c.esp + 0x20u);  // 004DC931 mov ecx, [esp+0x20]
    c.eax = 0u;  // 004DC935 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 004DC939 setnle al
    if (c.eax == 0) goto loc_004DCB1C;  // 004DC93E jz 0x004DCB1C
    c.edi = 0u;  // 004DC944 xor edi, edi
    c.esi = 0x1u;  // 004DC946 mov esi, 0x01
    goto loc_004DC950;  // 004DC94B jmp 0x004DC950
loc_004DC950:
    c.ebp = c.esi - 0x1u;  // 004DC950 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 004DC955 jnb 0x004DC95F
        c.eax = R32(c.esp + 0x18u);  // 004DC957 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004DC95B add eax, edi
        goto loc_004DC974;  // 004DC95D jmp 0x004DC974
    }
    c.ecx = c.esi + 0x3u;  // 004DC95F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004DC962 push ecx
    Push(c, c.esi);  // 004DC963 push esi
    c.ecx = c.esp + 0x20u;  // 004DC964 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004DC96D);  // 004DC968 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004DC96D mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 004DC971 lea eax, [edi+edx*1]
loc_004DC974:
    c.eax = R32(c.eax);  // 004DC974 mov eax, [eax]
    Push(c, c.eax);  // 004DC976 push eax
    CallAt(c, R32(0x922210u), 0x004DC97D);  // 004DC977 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004DC97D add esp, 0x04
    if (c.eax == 0) goto loc_004DCAED;  // 004DC982 jz 0x004DCAED
    if (c.ebp < R32(c.esp + 0x20u)) {  // 004DC98C jnb 0x004DC996
        c.eax = R32(c.esp + 0x18u);  // 004DC98E mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004DC992 add eax, edi
        goto loc_004DC9AB;  // 004DC994 jmp 0x004DC9AB
    }
    c.ecx = c.esi + 0x3u;  // 004DC996 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004DC999 push ecx
    Push(c, c.esi);  // 004DC99A push esi
    c.ecx = c.esp + 0x20u;  // 004DC99B lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004DC9A4);  // 004DC99F call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004DC9A4 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 004DC9A8 lea eax, [edi+edx*1]
loc_004DC9AB:
    c.eax = R32(c.eax);  // 004DC9AB mov eax, [eax]
    Push(c, c.eax);  // 004DC9AD push eax
    c.ecx = c.esp + 0x88u;  // 004DC9AE lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 004DC9B5 push ecx
    CallAt(c, R32(0x922B20u), 0x004DC9BC);  // 004DC9B6 call [0x00922B20]
    c.edx = R32(c.eax);  // 004DC9BC mov edx, [eax]
    W32(c.esp + 0x68u, c.edx);  // 004DC9BE mov [esp+0x68], edx
    c.ecx = R32(c.eax + 0x4u);  // 004DC9C2 mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.ecx);  // 004DC9C5 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004DC9C9 mov edx, [eax+0x08]
    c.eax = c.esp + 0xA4u;  // 004DC9CC lea eax, [esp+0xA4]
    Push(c, c.ebx);  // 004DC9D3 push ebx
    Push(c, c.eax);  // 004DC9D4 push eax
    W32(c.esp + 0x78u, c.edx);  // 004DC9D5 mov [esp+0x78], edx
    CallAt(c, R32(0x922B20u), 0x004DC9DF);  // 004DC9D9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004DC9DF mov ecx, [eax]
    W32(c.esp + 0x88u, c.ecx);  // 004DC9E1 mov [esp+0x88], ecx
    c.edx = R32(c.eax + 0x4u);  // 004DC9E8 mov edx, [eax+0x04]
    W32(c.esp + 0x8Cu, c.edx);  // 004DC9EB mov [esp+0x8C], edx
    c.eax = R32(c.eax + 0x8u);  // 004DC9F2 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x70u;  // 004DC9F5 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 004DC9F9 push ecx
    c.edx = c.esp + 0x8Cu;  // 004DC9FA lea edx, [esp+0x8C]
    Push(c, c.edx);  // 004DCA01 push edx
    W32(c.esp + 0x98u, c.eax);  // 004DCA02 mov [esp+0x98], eax
    CallAt(c, R32(0x922268u), 0x004DCA0F);  // 004DCA09 call [0x00922268]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004DCA0F fild [esp+0x28]
    c.esp = c.esp + 0x18u;  // 004DCA13 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004DCA16 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004DCA18 fstp st0
    if (da > db) {  // 004DCA1A jbe 0x004DCA23
        c.eax = 0x1u;  // 004DCA1C mov eax, 0x01
        goto loc_004DCA25;  // 004DCA21 jmp 0x004DCA25
    }
    c.eax = 0u;  // 004DCA23 xor eax, eax
loc_004DCA25:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004DCA25 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004DCA30 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004DCAED;  // 004DCA34 jnp 0x004DCAED
    if (c.ebp < R32(c.esp + 0x20u)) {  // 004DCA3E jnb 0x004DCA48
        c.eax = R32(c.esp + 0x18u);  // 004DCA40 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004DCA44 add eax, edi
        goto loc_004DCA5D;  // 004DCA46 jmp 0x004DCA5D
    }
    c.ecx = c.esi + 0x3u;  // 004DCA48 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004DCA4B push ecx
    Push(c, c.esi);  // 004DCA4C push esi
    c.ecx = c.esp + 0x20u;  // 004DCA4D lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004DCA56);  // 004DCA51 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004DCA56 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 004DCA5A lea eax, [edi+edx*1]
loc_004DCA5D:
    c.eax = R32(c.eax);  // 004DCA5D mov eax, [eax]
    Push(c, c.eax);  // 004DCA5F push eax
    c.ecx = c.esp + 0x94u;  // 004DCA60 lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 004DCA67 push ecx
    CallAt(c, R32(0x922B20u), 0x004DCA6E);  // 004DCA68 call [0x00922B20]
    c.edx = R32(c.eax);  // 004DCA6E mov edx, [eax]
    W32(c.esp + 0x74u, c.edx);  // 004DCA70 mov [esp+0x74], edx
    c.ecx = R32(c.eax + 0x4u);  // 004DCA74 mov ecx, [eax+0x04]
    W32(c.esp + 0x78u, c.ecx);  // 004DCA77 mov [esp+0x78], ecx
    c.edx = R32(c.eax + 0x8u);  // 004DCA7B mov edx, [eax+0x08]
    c.eax = c.esp + 0xB0u;  // 004DCA7E lea eax, [esp+0xB0]
    Push(c, c.ebx);  // 004DCA85 push ebx
    Push(c, c.eax);  // 004DCA86 push eax
    W32(c.esp + 0x84u, c.edx);  // 004DCA87 mov [esp+0x84], edx
    CallAt(c, R32(0x922B20u), 0x004DCA94);  // 004DCA8E call [0x00922B20]
    c.ecx = R32(c.eax);  // 004DCA94 mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 004DCA96 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 004DCA9A mov edx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 004DCA9D mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 004DCAA1 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x7Cu;  // 004DCAA4 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 004DCAA8 push ecx
    c.edx = c.esp + 0x5Cu;  // 004DCAA9 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 004DCAAD push edx
    W32(c.esp + 0x68u, c.eax);  // 004DCAAE mov [esp+0x68], eax
    CallAt(c, R32(0x922268u), 0x004DCAB8);  // 004DCAB2 call [0x00922268]
    c.esp = c.esp + 0x18u;  // 004DCAB8 add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x004DCAC0);  // 004DCABB call 0x001F0BF4
    W32(c.esp + 0x10u, c.eax);  // 004DCAC0 mov [esp+0x10], eax
    if (c.ebp < R32(c.esp + 0x20u)) {  // 004DCAC8 jnb 0x004DCAD2
        c.eax = R32(c.esp + 0x18u);  // 004DCACA mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004DCACE add eax, edi
        goto loc_004DCAE7;  // 004DCAD0 jmp 0x004DCAE7
    }
    c.ecx = c.esi + 0x3u;  // 004DCAD2 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004DCAD5 push ecx
    Push(c, c.esi);  // 004DCAD6 push esi
    c.ecx = c.esp + 0x20u;  // 004DCAD7 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004DCAE0);  // 004DCADB call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004DCAE0 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 004DCAE4 lea eax, [edi+edx*1]
loc_004DCAE7:
    c.eax = R32(c.eax);  // 004DCAE7 mov eax, [eax]
    W32(c.esp + 0x24u, c.eax);  // 004DCAE9 mov [esp+0x24], eax
loc_004DCAED:
    c.ecx = R32(c.esp + 0x20u);  // 004DCAED mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 004DCAF1 inc esi
    c.eax = 0u;  // 004DCAF2 xor eax, eax
    c.edi = c.edi + 0x4u;  // 004DCAF4 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 004DCAF7 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 004DCAFC setl al
    if (c.eax != 0) goto loc_004DC950;  // 004DCB01 jnz 0x004DC950
    goto loc_004DCB18;  // 004DCB07 jmp 0x004DCB18
loc_004DCB09:
    c.eax = R32(0x921D6Cu);  // 004DCB09 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x6ECu);  // 004DCB0E mov ecx, [eax+0x6EC]
    W32(c.esp + 0x24u, c.ecx);  // 004DCB14 mov [esp+0x24], ecx
loc_004DCB18:
    c.esi = R32(c.esp + 0x24u);  // 004DCB18 mov esi, [esp+0x24]
loc_004DCB1C:
    c.xmm[0] = X86Xmm{};  // 004DCB1C xorps xmm0, xmm0
    c.edx = c.esp + 0x54u;  // 004DCB1F lea edx, [esp+0x54]
    Push(c, c.edx);  // 004DCB23 push edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004DCB24 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x83F238u));  // 004DCB2A movss xmm0, dword ptr [0x0083F238]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004DCB32 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 004DCB38 movss xmm0, dword ptr [0x007E5BF0]
    Push(c, c.esi);  // 004DCB40 push esi
    Push(c, c.ebx);  // 004DCB41 push ebx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004DCB42 movss [esp+0x68], xmm0
    CallAt(c, R32(0x9228CCu), 0x004DCB4E);  // 004DCB48 call [0x009228CC]
    Push(c, c.esi);  // 004DCB4E push esi
    CallAt(c, R32(0x922214u), 0x004DCB55);  // 004DCB4F call [0x00922214]
    c.esp = c.esp + 0x10u;  // 004DCB55 add esp, 0x10
    if (c.eax == 0) goto loc_004DCCF0;  // 004DCB5A jz 0x004DCCF0
    if (c.esi == R32(c.esp + 0x28u)) goto loc_004DCCF0;  // 004DCB64 jz 0x004DCCF0
    c.eax = 0x3D70A110u;  // 004DCB6A mov eax, 0x3D70A110
    Push(c, c.eax);  // 004DCB6F push eax
    Push(c, c.ecx);  // 004DCB70 push ecx
    c.eax = c.esp;  // 004DCB71 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004DCB73 mov [esp+0x18], esp
    W32(c.eax, c.ebx);  // 004DCB77 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x004DCB7E);  // 004DCB79 call 0x0011E570
    c.xmm[0] = X86Xmm{};  // 004DCB7E xorps xmm0, xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004DCB81 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83F238u));  // 004DCB87 movss xmm0, dword ptr [0x0083F238]
    c.edi = R32(c.esp + 0x44u);  // 004DCB8F mov edi, [esp+0x44]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004DCB93 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 004DCB99 movss xmm0, dword ptr [0x007E5BF0]
    c.esi = R32(c.esp + 0x48u);  // 004DCBA1 mov esi, [esp+0x48]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004DCBA5 movss [esp+0x4C], xmm0
    c.ebp = R32(c.esp + 0x4Cu);  // 004DCBAB mov ebp, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 004DCBAF add esp, 0x08
    W32(c.esp + 0x10u, 0x5u);  // 004DCBB2 mov dword ptr [esp+0x10], 0x05
    c.ebx = c.ebx;  // 004DCBBA lea ebx, [ebx]
loc_004DCBC0:
    c.esp = c.esp - 0xCu;  // 004DCBC0 sub esp, 0x0C
    c.eax = c.esp;  // 004DCBC3 mov eax, esp
    Push(c, c.ecx);  // 004DCBC5 push ecx
    W32(c.eax, c.edi);  // 004DCBC6 mov [eax], edi
    W32(c.eax + 0x4u, c.esi);  // 004DCBC8 mov [eax+0x04], esi
    c.ecx = c.esp;  // 004DCBCB mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004DCBCD mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 004DCBD1 push 0x922E90
    W32(c.eax + 0x8u, c.ebp);  // 004DCBD6 mov [eax+0x08], ebp
    CallAt(c, 0x0011D5E0, 0x004DCBDE);  // 004DCBD9 call 0x0011D5E0
    Push(c, c.ecx);  // 004DCBDE push ecx
    c.ecx = R32(c.esp + 0x38u);  // 004DCBDF mov ecx, [esp+0x38]
    c.eax = c.esp;  // 004DCBE3 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004DCBE5 mov [esp+0x28], esp
    Push(c, c.ecx);  // 004DCBE9 push ecx
    W32(c.eax, c.ecx);  // 004DCBEA mov [eax], ecx
    c.eax = c.esp;  // 004DCBEC mov eax, esp
    c.edx = c.esp + 0x47u;  // 004DCBEE lea edx, [esp+0x47]
    W32(c.esp + 0x2Cu, c.esp);  // 004DCBF2 mov [esp+0x2C], esp
    Push(c, c.edx);  // 004DCBF6 push edx
    W32(c.eax, c.ebx);  // 004DCBF7 mov [eax], ebx
    CallAt(c, 0x004B69F0, 0x004DCBFE);  // 004DCBF9 call 0x004B69F0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004DCBFE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 004DCC00 add esp, 0x1C
    if ((c.ecx & 0xFF) != 0) goto loc_004DCC2E;  // 004DCC05 jnz 0x004DCC2E
    c.edx = R32(c.esp + 0x10u);  // 004DCC07 mov edx, [esp+0x10]
    c.eax = 0u;  // 004DCC0B xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 004DCC0F setnle al
    if (c.eax == 0) goto loc_004DCC2E;  // 004DCC14 jz 0x004DCC2E
    Push(c, 0x3E4CCCCDu);  // 004DCC16 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004DCC20);  // 004DCC1B call 0x0011E4F0
    c.eax = R32(c.esp + 0x14u);  // 004DCC20 mov eax, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 004DCC24 add esp, 0x04
    c.eax = c.eax - 1u;  // 004DCC27 dec eax
    W32(c.esp + 0x10u, c.eax);  // 004DCC28 mov [esp+0x10], eax
    goto loc_004DCBC0;  // 004DCC2C jmp 0x004DCBC0
loc_004DCC2E:
    Push(c, 0x3E4CCCCDu);  // 004DCC2E push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004DCC38);  // 004DCC33 call 0x0011E4F0
    c.xmm[0] = X86Xmm{};  // 004DCC38 xorps xmm0, xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004DCC3B movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83F238u));  // 004DCC41 movss xmm0, dword ptr [0x0083F238]
    c.ecx = R32(c.esp + 0x34u);  // 004DCC49 mov ecx, [esp+0x34]
    c.esp = c.esp - 0x8u;  // 004DCC4D sub esp, 0x08
    c.eax = c.esp;  // 004DCC50 mov eax, esp
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004DCC52 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 004DCC58 movss xmm0, dword ptr [0x007E5BF0]
    c.edx = R32(c.esp + 0x40u);  // 004DCC60 mov edx, [esp+0x40]
    W32(c.eax, c.ecx);  // 004DCC64 mov [eax], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004DCC66 movss [esp+0x44], xmm0
    c.ecx = R32(c.esp + 0x44u);  // 004DCC6C mov ecx, [esp+0x44]
    Push(c, c.ecx);  // 004DCC70 push ecx
    W32(c.eax + 0x4u, c.edx);  // 004DCC71 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 004DCC74 mov [eax+0x08], ecx
    c.ecx = c.esp;  // 004DCC77 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004DCC79 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 004DCC7D push 0x922E90
    CallAt(c, 0x0011D5E0, 0x004DCC87);  // 004DCC82 call 0x0011D5E0
    c.edx = R32(c.esp + 0x34u);  // 004DCC87 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 004DCC8B push ecx
    c.eax = c.esp;  // 004DCC8C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004DCC8E mov [esp+0x28], esp
    Push(c, c.ecx);  // 004DCC92 push ecx
    W32(c.eax, c.edx);  // 004DCC93 mov [eax], edx
    c.eax = c.esp;  // 004DCC95 mov eax, esp
    W32(c.eax, c.ebx);  // 004DCC97 mov [eax], ebx
    c.eax = c.esp + 0x46u;  // 004DCC99 lea eax, [esp+0x46]
    W32(c.esp + 0x2Cu, c.esp);  // 004DCC9D mov [esp+0x2C], esp
    Push(c, c.eax);  // 004DCCA1 push eax
    CallAt(c, 0x004B69F0, 0x004DCCA7);  // 004DCCA2 call 0x004B69F0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004DCCA7 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 004DCCA9 add esp, 0x1C
    if ((c.ecx & 0xFF) == 0) goto loc_004DC8E4;  // 004DCCAE jz 0x004DC8E4
    Push(c, c.ecx);  // 004DCCB4 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 004DCCB5 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 004DCCB9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004DCCBB mov [esp+0x18], esp
    Push(c, c.ecx);  // 004DCCBF push ecx
    W32(c.eax, c.ecx);  // 004DCCC0 mov [eax], ecx
    c.eax = c.esp;  // 004DCCC2 mov eax, esp
    c.edx = c.esp + 0x35u;  // 004DCCC4 lea edx, [esp+0x35]
    W32(c.esp + 0x1Cu, c.esp);  // 004DCCC8 mov [esp+0x1C], esp
    Push(c, c.edx);  // 004DCCCC push edx
    W32(c.eax, c.ebx);  // 004DCCCD mov [eax], ebx
    CallAt(c, 0x004DC3F0, 0x004DCCD4);  // 004DCCCF call 0x004DC3F0
    c.esp = c.esp + 0xCu;  // 004DCCD4 add esp, 0x0C
    c.eax = 0x6EE43305u;  // 004DCCD7 mov eax, 0x6EE43305
    Push(c, c.eax);  // 004DCCDC push eax
    Push(c, c.ecx);  // 004DCCDD push ecx
    c.eax = c.esp;  // 004DCCDE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004DCCE0 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 004DCCE4 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x004DCCEB);  // 004DCCE6 call 0x0011E570
    goto loc_004DC8E1;  // 004DCCEB jmp 0x004DC8E1
loc_004DCCF0:
    Push(c, 0x3E4CCCCDu);  // 004DCCF0 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004DCCFA);  // 004DCCF5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004DCCFA add esp, 0x04
    goto loc_004DC8E4;  // 004DCCFD jmp 0x004DC8E4
}

// BroLvl_tunisia_Event7FlakBursts_WaitFrames_4DD640 (004DD640): the texts event7_flak1burst, event7_flak1_guys, event7_flak1, flak1_damagetrigger, tunisia3::FlakDamageTrigger, event7_flak2burst, event7_flak2_guys, event7_flak2, flak2_damagetrigger, event7_flak3burst, event7_flak3_guys, event7_flak3, flak3_damagetrigger; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_StartThread_ent_vec_vec_str_str_arrent_vec_TUNISIA, Scr_HashName, Scr_WaitFrames, Scr_Free; the script interface's 0x9221C4, 0x9221BC, 0x922928, 0x92216C; an SEH frame
void BroLvl_tunisia_Event7FlakBursts_WaitFrames_4DD640(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004DD640 push 0xFFFFFFFF
    Push(c, 0x345790u);  // 004DD642 push 0x345790
    c.eax = R32(c.fs_base);  // 004DD647 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004DD64D push eax
    W32(c.fs_base, c.esp);  // 004DD64E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 004DD655 sub esp, 0x3C
    Push(c, c.ebx);  // 004DD658 push ebx
    c.ebx = 0u;  // 004DD659 xor ebx, ebx
    Push(c, c.esi);  // 004DD65B push esi
    Push(c, c.edi);  // 004DD65C push edi
    W32(c.esp + 0x18u, c.ebx);  // 004DD65D mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 004DD661 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 004DD665 mov [esp+0x20], ebx
    Push(c, 0x7FE698u);  // 004DD669 push 0x7FE698
    c.ecx = c.esp + 0x10u;  // 004DD66E lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebx);  // 004DD672 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x004DD67B);  // 004DD676 call 0x0011EB50
    Push(c, c.ebx);  // 004DD67B push ebx
    c.ecx = c.esp + 0x1Cu;  // 004DD67C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004DD680 push ecx
    c.eax = 0x2D36ED4Eu;  // 004DD681 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004DD686 push eax
    c.edx = c.esp + 0x18u;  // 004DD687 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004DD68B push edx
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 004DD68C mov byte ptr [esp+0x60], 0x01
    CallAt(c, 0x0011F5D0, 0x004DD696);  // 004DD691 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004DD696 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004DD699 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004DD69D mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004DD6A6);  // 004DD6A1 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004DD6A6 mov eax, [0x00921D6C]
    if (c.eax != c.ebx) {  // 004DD6AD jz 0x004DD6B4
        c.edi = c.eax + 0x4u;  // 004DD6AF lea edi, [eax+0x04]
        goto loc_004DD6B6;  // 004DD6B2 jmp 0x004DD6B6
    }
    c.edi = 0u;  // 004DD6B4 xor edi, edi
loc_004DD6B6:
    Push(c, 0x7FF4B8u);  // 004DD6B6 push 0x7FF4B8
    c.ecx = c.esp + 0x14u;  // 004DD6BB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004DD6C4);  // 004DD6BF call 0x0011EB50
    c.esi = c.eax;  // 004DD6C4 mov esi, eax
    Push(c, 0x7FE6ACu);  // 004DD6C6 push 0x7FE6AC
    c.ecx = c.esp + 0x10u;  // 004DD6CB lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 004DD6CF mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011EB50, 0x004DD6D9);  // 004DD6D4 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EF08u));  // 004DD6D9 movss xmm0, dword ptr [0x0083EF08]
    LoadSS(c, 1, R32(0x83EB68u));  // 004DD6E1 movss xmm1, dword ptr [0x0083EB68]
    c.ecx = c.esp + 0x24u;  // 004DD6E9 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004DD6ED push ecx
    c.edx = c.esp + 0x1Cu;  // 004DD6EE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004DD6F2 push edx
    c.edx = R32(c.edi);  // 004DD6F3 mov edx, [edi]
    Push(c, c.esi);  // 004DD6F5 push esi
    Push(c, c.eax);  // 004DD6F6 push eax
    c.eax = c.esp + 0x40u;  // 004DD6F7 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004DD6FB push eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004DD6FC movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FF4B4u));  // 004DD702 movss xmm0, dword ptr [0x007FF4B4]
    c.ecx = c.esp + 0x50u;  // 004DD70A lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 004DD70E push ecx
    Push(c, c.ecx);  // 004DD70F push ecx
    c.eax = c.esp;  // 004DD710 mov eax, esp
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004DD712 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EB9Cu));  // 004DD718 movss xmm0, dword ptr [0x0083EB9C]
    W32(c.esp + 0x30u, c.esp);  // 004DD720 mov [esp+0x30], esp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004DD724 movss [esp+0x48], xmm0
    c.xmm[0] = X86Xmm{};  // 004DD72A xorps xmm0, xmm0
    Push(c, 0x4DD220u);  // 004DD72D push 0x4DD220
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004DD732 movss [esp+0x50], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004DD738 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x7FF4B0u));  // 004DD73E movss xmm0, dword ptr [0x007FF4B0]
    Push(c, c.ebx);  // 004DD746 push ebx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004DD747 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x7FF4ACu));  // 004DD74D movss xmm0, dword ptr [0x007FF4AC]
    Push(c, c.ebx);  // 004DD755 push ebx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004DD756 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x7FF4A8u));  // 004DD75C movss xmm0, dword ptr [0x007FF4A8]
    Push(c, c.ebx);  // 004DD764 push ebx
    Push(c, c.ebx);  // 004DD765 push ebx
    W8(c.esp + 0x80u, uint8_t(0x3u));  // 004DD766 mov byte ptr [esp+0x80], 0x03
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 004DD76E movss [esp+0x64], xmm1
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004DD774 movss [esp+0x74], xmm0
    W32(c.eax, c.edx);  // 004DD77A mov [eax], edx
    CallAt(c, 0x004E9A00, 0x004DD781);  // 004DD77C call 0x004E9A00
    c.esp = c.esp + 0x30u;  // 004DD781 add esp, 0x30
    c.ecx = c.esp + 0xCu;  // 004DD784 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 004DD788 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x004DD792);  // 004DD78D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004DD792 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004DD796 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004DD79F);  // 004DD79A call 0x0011D640
    Push(c, 0x7FF494u);  // 004DD79F push 0x7FF494
    c.ecx = c.esp + 0x10u;  // 004DD7A4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004DD7AD);  // 004DD7A8 call 0x0011EB50
    Push(c, c.ebx);  // 004DD7AD push ebx
    Push(c, c.ebx);  // 004DD7AE push ebx
    Push(c, c.ebx);  // 004DD7AF push ebx
    c.eax = c.esp + 0x18u;  // 004DD7B0 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004DD7B4 push 0xD786B4C
    Push(c, c.eax);  // 004DD7B9 push eax
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 004DD7BA mov byte ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221C4u), 0x004DD7C5);  // 004DD7BF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004DD7C5 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004DD7C8 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004DD7CC mov esi, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004DD7CE mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004DD7D7);  // 004DD7D2 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004DD7D7 lea ecx, [esp+0x14]
    Push(c, 0x7FF478u);  // 004DD7DB push 0x7FF478
    Push(c, c.ecx);  // 004DD7E0 push ecx
    CallAt(c, 0x0011D890, 0x004DD7E6);  // 004DD7E1 call 0x0011D890
    c.eax = R32(c.eax);  // 004DD7E6 mov eax, [eax]
    Push(c, c.eax);  // 004DD7E8 push eax
    Push(c, 0xE2A210CFu);  // 004DD7E9 push 0xE2A210CF
    Push(c, c.esi);  // 004DD7EE push esi
    CallAt(c, R32(0x9221BCu), 0x004DD7F5);  // 004DD7EF call [0x009221BC]
    c.esp = c.esp + 0x14u;  // 004DD7F5 add esp, 0x14
    Push(c, 0x7FE684u);  // 004DD7F8 push 0x7FE684
    c.ecx = c.esp + 0x10u;  // 004DD7FD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004DD806);  // 004DD801 call 0x0011EB50
    Push(c, c.ebx);  // 004DD806 push ebx
    c.edx = c.esp + 0x1Cu;  // 004DD807 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004DD80B push edx
    c.eax = 0x2D36ED4Eu;  // 004DD80C mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004DD811 push eax
    c.eax = c.esp + 0x18u;  // 004DD812 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004DD816 push eax
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 004DD817 mov byte ptr [esp+0x60], 0x05
    CallAt(c, 0x0011F5D0, 0x004DD821);  // 004DD81C call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004DD821 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004DD824 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004DD828 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004DD831);  // 004DD82C call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004DD831 mov eax, [0x00921D6C]
    if (c.eax != c.ebx) {  // 004DD838 jz 0x004DD83F
        c.edi = c.eax + 0x4u;  // 004DD83A lea edi, [eax+0x04]
        goto loc_004DD841;  // 004DD83D jmp 0x004DD841
    }
    c.edi = 0u;  // 004DD83F xor edi, edi
loc_004DD841:
    Push(c, 0x7FF464u);  // 004DD841 push 0x7FF464
    c.ecx = c.esp + 0x10u;  // 004DD846 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004DD84F);  // 004DD84A call 0x0011EB50
    c.esi = c.eax;  // 004DD84F mov esi, eax
    Push(c, 0x7FE8F8u);  // 004DD851 push 0x7FE8F8
    c.ecx = c.esp + 0x14u;  // 004DD856 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x6u));  // 004DD85A mov byte ptr [esp+0x54], 0x06
    CallAt(c, 0x0011EB50, 0x004DD864);  // 004DD85F call 0x0011EB50
    LoadSS(c, 0, R32(0x7FF460u));  // 004DD864 movss xmm0, dword ptr [0x007FF460]
    LoadSS(c, 1, R32(0x83EF00u));  // 004DD86C movss xmm1, dword ptr [0x0083EF00]
    c.ecx = c.esp + 0x3Cu;  // 004DD874 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004DD878 push ecx
    c.edx = c.esp + 0x1Cu;  // 004DD879 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004DD87D push edx
    c.edx = R32(c.edi);  // 004DD87E mov edx, [edi]
    Push(c, c.esi);  // 004DD880 push esi
    Push(c, c.eax);  // 004DD881 push eax
    c.eax = c.esp + 0x40u;  // 004DD882 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004DD886 push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004DD887 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x7FF45Cu));  // 004DD88D movss xmm0, dword ptr [0x007FF45C]
    c.ecx = c.esp + 0x38u;  // 004DD895 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004DD899 push ecx
    Push(c, c.ecx);  // 004DD89A push ecx
    c.eax = c.esp;  // 004DD89B mov eax, esp
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004DD89D movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x83EB9Cu));  // 004DD8A3 movss xmm0, dword ptr [0x0083EB9C]
    W32(c.esp + 0x30u, c.esp);  // 004DD8AB mov [esp+0x30], esp
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004DD8AF movss [esp+0x60], xmm0
    c.xmm[0] = X86Xmm{};  // 004DD8B5 xorps xmm0, xmm0
    Push(c, 0x4DD220u);  // 004DD8B8 push 0x4DD220
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004DD8BD movss [esp+0x50], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004DD8C3 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x7FF458u));  // 004DD8C9 movss xmm0, dword ptr [0x007FF458]
    Push(c, c.ebx);  // 004DD8D1 push ebx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004DD8D2 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7FF454u));  // 004DD8D8 movss xmm0, dword ptr [0x007FF454]
    Push(c, c.ebx);  // 004DD8E0 push ebx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004DD8E1 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x7FF450u));  // 004DD8E7 movss xmm0, dword ptr [0x007FF450]
    Push(c, c.ebx);  // 004DD8EF push ebx
    Push(c, c.ebx);  // 004DD8F0 push ebx
    W8(c.esp + 0x80u, uint8_t(0x7u));  // 004DD8F1 mov byte ptr [esp+0x80], 0x07
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 004DD8F9 movss [esp+0x64], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004DD8FF movss [esp+0x5C], xmm0
    W32(c.eax, c.edx);  // 004DD905 mov [eax], edx
    CallAt(c, 0x004E9A00, 0x004DD90C);  // 004DD907 call 0x004E9A00
    c.esp = c.esp + 0x30u;  // 004DD90C add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 004DD90F lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 004DD913 mov byte ptr [esp+0x50], 0x06
    CallAt(c, 0x0011D640, 0x004DD91D);  // 004DD918 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004DD91D lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004DD921 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004DD92A);  // 004DD925 call 0x0011D640
    Push(c, 0x7FF43Cu);  // 004DD92A push 0x7FF43C
    c.ecx = c.esp + 0x10u;  // 004DD92F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004DD938);  // 004DD933 call 0x0011EB50
    Push(c, c.ebx);  // 004DD938 push ebx
    Push(c, c.ebx);  // 004DD939 push ebx
    Push(c, c.ebx);  // 004DD93A push ebx
    c.eax = c.esp + 0x18u;  // 004DD93B lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004DD93F push 0xD786B4C
    Push(c, c.eax);  // 004DD944 push eax
    W8(c.esp + 0x64u, uint8_t(0x8u));  // 004DD945 mov byte ptr [esp+0x64], 0x08
    CallAt(c, R32(0x9221C4u), 0x004DD950);  // 004DD94A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004DD950 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004DD953 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004DD957 mov esi, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004DD959 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004DD962);  // 004DD95D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004DD962 lea ecx, [esp+0x14]
    Push(c, 0x7FF478u);  // 004DD966 push 0x7FF478
    Push(c, c.ecx);  // 004DD96B push ecx
    CallAt(c, 0x0011D890, 0x004DD971);  // 004DD96C call 0x0011D890
    c.eax = R32(c.eax);  // 004DD971 mov eax, [eax]
    Push(c, c.eax);  // 004DD973 push eax
    Push(c, 0xE2A210CFu);  // 004DD974 push 0xE2A210CF
    Push(c, c.esi);  // 004DD979 push esi
    CallAt(c, R32(0x9221BCu), 0x004DD980);  // 004DD97A call [0x009221BC]
    c.esp = c.esp + 0x14u;  // 004DD980 add esp, 0x14
    Push(c, 0x7FE670u);  // 004DD983 push 0x7FE670
    c.ecx = c.esp + 0x10u;  // 004DD988 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004DD991);  // 004DD98C call 0x0011EB50
    Push(c, c.ebx);  // 004DD991 push ebx
    c.edx = c.esp + 0x1Cu;  // 004DD992 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004DD996 push edx
    c.eax = 0x2D36ED4Eu;  // 004DD997 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004DD99C push eax
    c.eax = c.esp + 0x18u;  // 004DD99D lea eax, [esp+0x18]
    Push(c, c.eax);  // 004DD9A1 push eax
    W8(c.esp + 0x60u, uint8_t(0x9u));  // 004DD9A2 mov byte ptr [esp+0x60], 0x09
    CallAt(c, 0x0011F5D0, 0x004DD9AC);  // 004DD9A7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004DD9AC add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004DD9AF lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004DD9B3 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004DD9BC);  // 004DD9B7 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004DD9BC mov eax, [0x00921D6C]
    if (c.eax != c.ebx) {  // 004DD9C3 jz 0x004DD9CA
        c.edi = c.eax + 0x4u;  // 004DD9C5 lea edi, [eax+0x04]
        goto loc_004DD9CC;  // 004DD9C8 jmp 0x004DD9CC
    }
    c.edi = 0u;  // 004DD9CA xor edi, edi
loc_004DD9CC:
    Push(c, 0x7FF428u);  // 004DD9CC push 0x7FF428
    c.ecx = c.esp + 0x10u;  // 004DD9D1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004DD9DA);  // 004DD9D5 call 0x0011EB50
    c.esi = c.eax;  // 004DD9DA mov esi, eax
    Push(c, 0x7FE660u);  // 004DD9DC push 0x7FE660
    c.ecx = c.esp + 0x14u;  // 004DD9E1 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0xAu));  // 004DD9E5 mov byte ptr [esp+0x54], 0x0A
    CallAt(c, 0x0011EB50, 0x004DD9EF);  // 004DD9EA call 0x0011EB50
    LoadSS(c, 0, R32(0x83F154u));  // 004DD9EF movss xmm0, dword ptr [0x0083F154]
    LoadSS(c, 1, R32(0x83EB64u));  // 004DD9F7 movss xmm1, dword ptr [0x0083EB64]
    c.ecx = c.esp + 0x3Cu;  // 004DD9FF lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004DDA03 push ecx
    c.edx = c.esp + 0x1Cu;  // 004DDA04 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004DDA08 push edx
    c.edx = R32(c.edi);  // 004DDA09 mov edx, [edi]
    Push(c, c.esi);  // 004DDA0B push esi
    Push(c, c.eax);  // 004DDA0C push eax
    c.eax = c.esp + 0x40u;  // 004DDA0D lea eax, [esp+0x40]
    Push(c, c.eax);  // 004DDA11 push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004DDA12 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x7FF424u));  // 004DDA18 movss xmm0, dword ptr [0x007FF424]
    c.ecx = c.esp + 0x38u;  // 004DDA20 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004DDA24 push ecx
    Push(c, c.ecx);  // 004DDA25 push ecx
    c.eax = c.esp;  // 004DDA26 mov eax, esp
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004DDA28 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x7FF420u));  // 004DDA2E movss xmm0, dword ptr [0x007FF420]
    W32(c.esp + 0x30u, c.esp);  // 004DDA36 mov [esp+0x30], esp
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004DDA3A movss [esp+0x60], xmm0
    c.xmm[0] = X86Xmm{};  // 004DDA40 xorps xmm0, xmm0
    Push(c, 0x4C3B20u);  // 004DDA43 push 0x4C3B20
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004DDA48 movss [esp+0x50], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004DDA4E movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x7FF41Cu));  // 004DDA54 movss xmm0, dword ptr [0x007FF41C]
    Push(c, c.ebx);  // 004DDA5C push ebx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004DDA5D movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7FF418u));  // 004DDA63 movss xmm0, dword ptr [0x007FF418]
    Push(c, c.ebx);  // 004DDA6B push ebx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004DDA6C movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x83F17Cu));  // 004DDA72 movss xmm0, dword ptr [0x0083F17C]
    Push(c, c.ebx);  // 004DDA7A push ebx
    Push(c, c.ebx);  // 004DDA7B push ebx
    W8(c.esp + 0x80u, uint8_t(0xBu));  // 004DDA7C mov byte ptr [esp+0x80], 0x0B
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 004DDA84 movss [esp+0x64], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004DDA8A movss [esp+0x5C], xmm0
    W32(c.eax, c.edx);  // 004DDA90 mov [eax], edx
    CallAt(c, 0x004E9A00, 0x004DDA97);  // 004DDA92 call 0x004E9A00
    c.esp = c.esp + 0x30u;  // 004DDA97 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 004DDA9A lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0xAu));  // 004DDA9E mov byte ptr [esp+0x50], 0x0A
    CallAt(c, 0x0011D640, 0x004DDAA8);  // 004DDAA3 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004DDAA8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004DDAAC mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004DDAB5);  // 004DDAB0 call 0x0011D640
    Push(c, 0x7FF404u);  // 004DDAB5 push 0x7FF404
    c.ecx = c.esp + 0x10u;  // 004DDABA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004DDAC3);  // 004DDABE call 0x0011EB50
    Push(c, c.ebx);  // 004DDAC3 push ebx
    Push(c, c.ebx);  // 004DDAC4 push ebx
    Push(c, c.ebx);  // 004DDAC5 push ebx
    c.eax = c.esp + 0x18u;  // 004DDAC6 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004DDACA push 0xD786B4C
    Push(c, c.eax);  // 004DDACF push eax
    W8(c.esp + 0x64u, uint8_t(0xCu));  // 004DDAD0 mov byte ptr [esp+0x64], 0x0C
    CallAt(c, R32(0x9221C4u), 0x004DDADB);  // 004DDAD5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004DDADB add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004DDADE lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004DDAE2 mov esi, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004DDAE4 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004DDAED);  // 004DDAE8 call 0x0011D640
    Push(c, 0xCu);  // 004DDAED push 0x0C
    CallAt(c, R32(0x922928u), 0x004DDAF5);  // 004DDAEF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004DDAF5 add esp, 0x04
    if (c.eax != c.ebx) {  // 004DDAFA jz 0x004DDB0E
        W32(c.eax, 0x7F5BA0u);  // 004DDAFC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C40B0u);  // 004DDB02 mov dword ptr [eax+0x04], 0x4C40B0
        W32(c.eax + 0x8u, c.esi);  // 004DDB09 mov [eax+0x08], esi
        goto loc_004DDB10;  // 004DDB0C jmp 0x004DDB10
    }
    c.eax = 0u;  // 004DDB0E xor eax, eax
loc_004DDB10:
    Push(c, c.ebx);  // 004DDB10 push ebx
    Push(c, c.eax);  // 004DDB11 push eax
    Push(c, c.esi);  // 004DDB12 push esi
    Push(c, c.ebx);  // 004DDB13 push ebx
    Push(c, c.ebx);  // 004DDB14 push ebx
    Push(c, c.ebx);  // 004DDB15 push ebx
    CallAt(c, R32(0x92216Cu), 0x004DDB1C);  // 004DDB16 call [0x0092216C]
    Push(c, c.ebx);  // 004DDB1C push ebx
    CallAt(c, 0x0011E540, 0x004DDB22);  // 004DDB1D call 0x0011E540
    c.eax = R32(c.esp + 0x34u);  // 004DDB22 mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 004DDB26 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 004DDB2B mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 004DDB33 jz 0x004DDB3E
        Push(c, c.eax);  // 004DDB35 push eax
        CallAt(c, 0x002F5E10, 0x004DDB3B);  // 004DDB36 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004DDB3B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 004DDB3E mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 004DDB42 pop edi
    c.esi = Pop(c);  // 004DDB43 pop esi
    W32(c.fs_base, c.ecx);  // 004DDB44 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004DDB4B pop ebx
    c.esp = c.esp + 0x48u;  // 004DDB4C add esp, 0x48
    return Ret(c);  // 004DDB4F ret
}

// BroLvl_tunisia_Event3AlliedSacrifice_WaitNotifyLoop_4DDB50 (004DDB50): the texts event3_alliedinfantry_sacrifice, event3_flaksuicide1_spawner, event3_flaksuicide2_spawner, event3_alliedinfantry, event3_alliedinfantry_guy, _spawner_gmi::tanksquish, event3_mg42_dead; calls ScriptString_FromText, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, ScriptString_Copy, Scr_HashName, ScrWait_NotifyName, Scr_StartThread_ent_str_PROLOGUE, Scr_WaitTill, BroLvl_tunisia_StartThreadFunctor1_Wait, Scr_Free; the script interface's 0x9221C4, 0x922520, 0x922214, 0x922B54, 0x922C1C, 0x922D94, 0x922B94, 0x922C5C, 0x9221C0, 0x922928, 0x92216C, 0x922210; a loop; an SEH frame
void BroLvl_tunisia_Event3AlliedSacrifice_WaitNotifyLoop_4DDB50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004DDB50 push 0xFFFFFFFF
    Push(c, 0x3457F2u);  // 004DDB52 push 0x3457F2
    c.eax = R32(c.fs_base);  // 004DDB57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004DDB5D push eax
    W32(c.fs_base, c.esp);  // 004DDB5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 004DDB65 sub esp, 0x34
    Push(c, c.ebx);  // 004DDB68 push ebx
    Push(c, c.ebp);  // 004DDB69 push ebp
    c.ebx = 0u;  // 004DDB6A xor ebx, ebx
    Push(c, c.esi);  // 004DDB6C push esi
    Push(c, c.edi);  // 004DDB6D push edi
    W32(c.esp + 0x2Cu, c.ebx);  // 004DDB6E mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 004DDB72 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 004DDB76 mov [esp+0x34], ebx
    Push(c, 0x7FF550u);  // 004DDB7A push 0x7FF550
    c.ecx = c.esp + 0x14u;  // 004DDB7F lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.ebx);  // 004DDB83 mov [esp+0x50], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 004DDB87 mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 004DDB8B mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 004DDB8F mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x004DDB98);  // 004DDB93 call 0x0011EB50
    Push(c, c.ebx);  // 004DDB98 push ebx
    Push(c, c.ebx);  // 004DDB99 push ebx
    Push(c, c.ebx);  // 004DDB9A push ebx
    c.eax = c.esp + 0x1Cu;  // 004DDB9B lea eax, [esp+0x1C]
    Push(c, 0x2D36ED4Eu);  // 004DDB9F push 0x2D36ED4E
    Push(c, c.eax);  // 004DDBA4 push eax
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 004DDBA5 mov byte ptr [esp+0x60], 0x01
    CallAt(c, R32(0x9221C4u), 0x004DDBB0);  // 004DDBAA call [0x009221C4]
    Push(c, c.ebx);  // 004DDBB0 push ebx
    Push(c, c.eax);  // 004DDBB1 push eax
    CallAt(c, R32(0x922520u), 0x004DDBB8);  // 004DDBB2 call [0x00922520]
    c.esi = c.eax;  // 004DDBB8 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 004DDBBA add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 004DDBBD lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 004DDBC1 mov [esp+0x20], esi
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004DDBC5 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004DDBCE);  // 004DDBC9 call 0x0011D640
    Push(c, 0x7FF534u);  // 004DDBCE push 0x7FF534
    c.ecx = c.esp + 0x14u;  // 004DDBD3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004DDBDC);  // 004DDBD7 call 0x0011EB50
    Push(c, c.ebx);  // 004DDBDC push ebx
    Push(c, c.ebx);  // 004DDBDD push ebx
    Push(c, c.ebx);  // 004DDBDE push ebx
    c.ecx = c.esp + 0x1Cu;  // 004DDBDF lea ecx, [esp+0x1C]
    Push(c, 0x2D36ED4Eu);  // 004DDBE3 push 0x2D36ED4E
    Push(c, c.ecx);  // 004DDBE8 push ecx
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 004DDBE9 mov byte ptr [esp+0x60], 0x02
    CallAt(c, R32(0x9221C4u), 0x004DDBF4);  // 004DDBEE call [0x009221C4]
    Push(c, c.ebx);  // 004DDBF4 push ebx
    Push(c, c.eax);  // 004DDBF5 push eax
    CallAt(c, R32(0x922520u), 0x004DDBFC);  // 004DDBF6 call [0x00922520]
    c.edi = c.eax;  // 004DDBFC mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 004DDBFE add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 004DDC01 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.edi);  // 004DDC05 mov [esp+0x18], edi
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004DDC09 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004DDC12);  // 004DDC0D call 0x0011D640
    Push(c, 0x7FF518u);  // 004DDC12 push 0x7FF518
    c.ecx = c.esp + 0x14u;  // 004DDC17 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004DDC20);  // 004DDC1B call 0x0011EB50
    Push(c, c.ebx);  // 004DDC20 push ebx
    Push(c, c.ebx);  // 004DDC21 push ebx
    Push(c, c.ebx);  // 004DDC22 push ebx
    c.edx = c.esp + 0x1Cu;  // 004DDC23 lea edx, [esp+0x1C]
    Push(c, 0x2D36ED4Eu);  // 004DDC27 push 0x2D36ED4E
    Push(c, c.edx);  // 004DDC2C push edx
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 004DDC2D mov byte ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221C4u), 0x004DDC38);  // 004DDC32 call [0x009221C4]
    Push(c, c.ebx);  // 004DDC38 push ebx
    Push(c, c.eax);  // 004DDC39 push eax
    CallAt(c, R32(0x922520u), 0x004DDC40);  // 004DDC3A call [0x00922520]
    c.ebp = c.eax;  // 004DDC40 mov ebp, eax
    c.esp = c.esp + 0x1Cu;  // 004DDC42 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 004DDC45 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebp);  // 004DDC49 mov [esp+0x1C], ebp
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004DDC4D mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004DDC56);  // 004DDC51 call 0x0011D640
    Push(c, 0x7FE3BCu);  // 004DDC56 push 0x7FE3BC
    c.ecx = c.esp + 0x14u;  // 004DDC5B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004DDC64);  // 004DDC5F call 0x0011EB50
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 004DDC64 mov byte ptr [esp+0x4C], 0x04
    Push(c, c.ebx);  // 004DDC69 push ebx
    c.ecx = c.esp + 0x30u;  // 004DDC6A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004DDC6E push ecx
    c.eax = 0x2D36ED4Eu;  // 004DDC6F mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004DDC74 push eax
    c.edx = c.esp + 0x1Cu;  // 004DDC75 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004DDC79 push edx
    CallAt(c, 0x0011F5D0, 0x004DDC7F);  // 004DDC7A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004DDC7F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004DDC82 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004DDC86 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004DDC8F);  // 004DDC8A call 0x0011D640
    if (R32(c.esp + 0x30u) == c.ebx) goto loc_004DE03E;  // 004DDC93 jz 0x004DE03E
    Push(c, c.esi);  // 004DDC99 push esi
    CallAt(c, R32(0x922214u), 0x004DDCA0);  // 004DDC9A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004DDCA0 add esp, 0x04
    if (c.eax == 0) goto loc_004DE03E;  // 004DDCA5 jz 0x004DE03E
    Push(c, c.edi);  // 004DDCAB push edi
    CallAt(c, R32(0x922214u), 0x004DDCB2);  // 004DDCAC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004DDCB2 add esp, 0x04
    if (c.eax == 0) goto loc_004DE03E;  // 004DDCB7 jz 0x004DE03E
    Push(c, c.ebp);  // 004DDCBD push ebp
    CallAt(c, R32(0x922214u), 0x004DDCC4);  // 004DDCBE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004DDCC4 add esp, 0x04
    if (c.eax == 0) goto loc_004DE03E;  // 004DDCC9 jz 0x004DE03E
    c.ebp = 0u;  // 004DDCCF xor ebp, ebp
loc_004DDCD1:
    if (c.ebp < R32(c.esp + 0x34u)) {  // 004DDCD5 jnb 0x004DDCE0
        c.eax = R32(c.esp + 0x2Cu);  // 004DDCD7 mov eax, [esp+0x2C]
        c.eax = c.eax + c.ebp * 4;  // 004DDCDB lea eax, [eax+ebp*4]
        goto loc_004DDCF8;  // 004DDCDE jmp 0x004DDCF8
    }
    c.eax = c.ebp + 0x1u;  // 004DDCE0 lea eax, [ebp+0x01]
    c.ecx = c.eax + 0x3u;  // 004DDCE3 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004DDCE6 push ecx
    Push(c, c.eax);  // 004DDCE7 push eax
    c.ecx = c.esp + 0x34u;  // 004DDCE8 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x004DDCF1);  // 004DDCEC call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 004DDCF1 mov edx, [esp+0x2C]
    c.eax = c.edx + c.ebp * 4;  // 004DDCF5 lea eax, [edx+ebp*4]
loc_004DDCF8:
    c.eax = R32(c.eax);  // 004DDCF8 mov eax, [eax]
    Push(c, c.ebx);  // 004DDCFA push ebx
    Push(c, c.eax);  // 004DDCFB push eax
    c.edi = c.esp + c.ebp * 4 + 0x40u;  // 004DDCFC lea edi, [esp+ebp*4+0x40]
    CallAt(c, R32(0x922520u), 0x004DDD06);  // 004DDD00 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 004DDD06 add esp, 0x08
    Push(c, 0x7FF4FCu);  // 004DDD09 push 0x7FF4FC
    c.ecx = c.esp + 0x14u;  // 004DDD0E lea ecx, [esp+0x14]
    W32(c.edi, c.eax);  // 004DDD12 mov [edi], eax
    CallAt(c, 0x0011EB50, 0x004DDD19);  // 004DDD14 call 0x0011EB50
    Push(c, c.ecx);  // 004DDD19 push ecx
    c.eax = c.esp + 0x14u;  // 004DDD1A lea eax, [esp+0x14]
    c.ecx = c.esp;  // 004DDD1E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004DDD20 mov [esp+0x28], esp
    Push(c, c.eax);  // 004DDD24 push eax
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 004DDD25 mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011D5E0, 0x004DDD2F);  // 004DDD2A call 0x0011D5E0
    c.esi = R32(c.edi);  // 004DDD2F mov esi, [edi]
    Push(c, c.esi);  // 004DDD31 push esi
    CallAt(c, R32(0x922B54u), 0x004DDD38);  // 004DDD32 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004DDD38 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004DDD3B lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004DDD3F mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004DDD48);  // 004DDD43 call 0x0011D640
    Push(c, 0x7FE3BCu);  // 004DDD48 push 0x7FE3BC
    c.ecx = c.esp + 0x18u;  // 004DDD4D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004DDD56);  // 004DDD51 call 0x0011EB50
    Push(c, c.ecx);  // 004DDD56 push ecx
    c.edx = c.esp + 0x18u;  // 004DDD57 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 004DDD5B mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004DDD5D mov [esp+0x28], esp
    Push(c, c.edx);  // 004DDD61 push edx
    W8(c.esp + 0x54u, uint8_t(0x6u));  // 004DDD62 mov byte ptr [esp+0x54], 0x06
    CallAt(c, 0x0011D5E0, 0x004DDD6C);  // 004DDD67 call 0x0011D5E0
    Push(c, c.esi);  // 004DDD6C push esi
    CallAt(c, R32(0x922C1Cu), 0x004DDD73);  // 004DDD6D call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 004DDD73 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004DDD76 lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004DDD7A mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004DDD83);  // 004DDD7E call 0x0011D640
    Push(c, c.ebx);  // 004DDD83 push ebx
    Push(c, c.esi);  // 004DDD84 push esi
    CallAt(c, R32(0x922D94u), 0x004DDD8B);  // 004DDD85 call [0x00922D94]
    Push(c, 0x989680u);  // 004DDD8B push 0x989680
    Push(c, c.esi);  // 004DDD90 push esi
    CallAt(c, R32(0x922B94u), 0x004DDD97);  // 004DDD91 call [0x00922B94]
    Push(c, 0x3F666666u);  // 004DDD97 push 0x3F666666
    Push(c, c.esi);  // 004DDD9C push esi
    CallAt(c, R32(0x922C5Cu), 0x004DDDA3);  // 004DDD9D call [0x00922C5C]
    c.eax = c.esp + 0x40u;  // 004DDDA3 lea eax, [esp+0x40]
    Push(c, 0x7FF4E0u);  // 004DDDA7 push 0x7FF4E0
    Push(c, c.eax);  // 004DDDAC push eax
    CallAt(c, 0x0011D890, 0x004DDDB2);  // 004DDDAD call 0x0011D890
    c.eax = R32(c.eax);  // 004DDDB2 mov eax, [eax]
    Push(c, c.eax);  // 004DDDB4 push eax
    c.edi = c.esi;  // 004DDDB5 mov edi, esi
    Push(c, 0xCE270885u);  // 004DDDB7 push 0xCE270885
    Push(c, c.edi);  // 004DDDBC push edi
    CallAt(c, R32(0x9221C0u), 0x004DDDC3);  // 004DDDBD call [0x009221C0]
    c.esp = c.esp + 0x2Cu;  // 004DDDC3 add esp, 0x2C
    c.ebp = c.ebp + 1u;  // 004DDDC6 inc ebp
    c.eax = 0u;  // 004DDDC7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(0x3u)) ? 1u : 0u);  // 004DDDCC setl al
    if (c.eax != c.ebx) goto loc_004DDCD1;  // 004DDDD1 jnz 0x004DDCD1
    c.esi = R32(c.esp + 0x18u);  // 004DDDD7 mov esi, [esp+0x18]
    Push(c, 0x989680u);  // 004DDDDB push 0x989680
    Push(c, c.esi);  // 004DDDE0 push esi
    CallAt(c, R32(0x922B94u), 0x004DDDE7);  // 004DDDE1 call [0x00922B94]
    c.ebp = R32(c.esp + 0x24u);  // 004DDDE7 mov ebp, [esp+0x24]
    Push(c, 0x989680u);  // 004DDDEB push 0x989680
    Push(c, c.ebp);  // 004DDDF0 push ebp
    CallAt(c, R32(0x922B94u), 0x004DDDF7);  // 004DDDF1 call [0x00922B94]
    Push(c, c.ebx);  // 004DDDF7 push ebx
    Push(c, c.esi);  // 004DDDF8 push esi
    CallAt(c, R32(0x922D94u), 0x004DDDFF);  // 004DDDF9 call [0x00922D94]
    Push(c, c.ebx);  // 004DDDFF push ebx
    Push(c, c.ebp);  // 004DDE00 push ebp
    CallAt(c, R32(0x922D94u), 0x004DDE07);  // 004DDE01 call [0x00922D94]
    c.edi = R32(c.esp + 0x40u);  // 004DDE07 mov edi, [esp+0x40]
    Push(c, c.ebx);  // 004DDE0B push ebx
    Push(c, c.edi);  // 004DDE0C push edi
    CallAt(c, R32(0x922D94u), 0x004DDE13);  // 004DDE0D call [0x00922D94]
    Push(c, 0xCu);  // 004DDE13 push 0x0C
    CallAt(c, R32(0x922928u), 0x004DDE1B);  // 004DDE15 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 004DDE1B add esp, 0x2C
    if (c.eax != c.ebx) {  // 004DDE20 jz 0x004DDE34
        W32(c.eax, 0x7F5BA0u);  // 004DDE22 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C1CE0u);  // 004DDE28 mov dword ptr [eax+0x04], 0x4C1CE0
        W32(c.eax + 0x8u, c.edi);  // 004DDE2F mov [eax+0x08], edi
        goto loc_004DDE36;  // 004DDE32 jmp 0x004DDE36
    }
    c.eax = 0u;  // 004DDE34 xor eax, eax
loc_004DDE36:
    Push(c, c.ebx);  // 004DDE36 push ebx
    Push(c, c.eax);  // 004DDE37 push eax
    Push(c, c.edi);  // 004DDE38 push edi
    Push(c, c.ebx);  // 004DDE39 push ebx
    Push(c, c.ebx);  // 004DDE3A push ebx
    Push(c, c.ebx);  // 004DDE3B push ebx
    CallAt(c, R32(0x92216Cu), 0x004DDE42);  // 004DDE3C call [0x0092216C]
    Push(c, 0xCu);  // 004DDE42 push 0x0C
    CallAt(c, R32(0x922928u), 0x004DDE4A);  // 004DDE44 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004DDE4A add esp, 0x1C
    if (c.eax != c.ebx) {  // 004DDE4F jz 0x004DDE63
        W32(c.eax, 0x7F5BA0u);  // 004DDE51 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4DD3C0u);  // 004DDE57 mov dword ptr [eax+0x04], 0x4DD3C0
        W32(c.eax + 0x8u, c.esi);  // 004DDE5E mov [eax+0x08], esi
        goto loc_004DDE65;  // 004DDE61 jmp 0x004DDE65
    }
    c.eax = 0u;  // 004DDE63 xor eax, eax
loc_004DDE65:
    Push(c, c.ebx);  // 004DDE65 push ebx
    Push(c, c.eax);  // 004DDE66 push eax
    Push(c, c.esi);  // 004DDE67 push esi
    Push(c, c.ebx);  // 004DDE68 push ebx
    Push(c, c.ebx);  // 004DDE69 push ebx
    Push(c, c.ebx);  // 004DDE6A push ebx
    CallAt(c, R32(0x92216Cu), 0x004DDE71);  // 004DDE6B call [0x0092216C]
    Push(c, 0xCu);  // 004DDE71 push 0x0C
    CallAt(c, R32(0x922928u), 0x004DDE79);  // 004DDE73 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004DDE79 add esp, 0x1C
    if (c.eax != c.ebx) {  // 004DDE7E jz 0x004DDE92
        W32(c.eax, 0x7F5BA0u);  // 004DDE80 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4BC9A0u);  // 004DDE86 mov dword ptr [eax+0x04], 0x4BC9A0
        W32(c.eax + 0x8u, c.ebp);  // 004DDE8D mov [eax+0x08], ebp
        goto loc_004DDE94;  // 004DDE90 jmp 0x004DDE94
    }
    c.eax = 0u;  // 004DDE92 xor eax, eax
loc_004DDE94:
    Push(c, c.ebx);  // 004DDE94 push ebx
    Push(c, c.eax);  // 004DDE95 push eax
    Push(c, c.ebp);  // 004DDE96 push ebp
    Push(c, c.ebx);  // 004DDE97 push ebx
    Push(c, c.ebx);  // 004DDE98 push ebx
    Push(c, c.ebx);  // 004DDE99 push ebx
    CallAt(c, R32(0x92216Cu), 0x004DDEA0);  // 004DDE9A call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004DDEA0 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004DDEA5 add esp, 0x18
    if (c.eax != c.ebx) {  // 004DDEAA jz 0x004DDEB1
        c.ecx = c.eax + 0x4u;  // 004DDEAC lea ecx, [eax+0x04]
        goto loc_004DDEB3;  // 004DDEAF jmp 0x004DDEB3
    }
    c.ecx = 0u;  // 004DDEB1 xor ecx, ecx
loc_004DDEB3:
    Push(c, 0x7FF4CCu);  // 004DDEB3 push 0x7FF4CC
    Push(c, c.ecx);  // 004DDEB8 push ecx
    c.ecx = R32(c.ecx);  // 004DDEB9 mov ecx, [ecx]
    c.eax = c.esp;  // 004DDEBB mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004DDEBD mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 004DDEC1 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x004DDEC8);  // 004DDEC3 call 0x0011E750
    c.eax = R32(0x921D6Cu);  // 004DDEC8 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004DDECD add esp, 0x08
    if (c.eax != c.ebx) {  // 004DDED2 jz 0x004DDED9
        c.ecx = c.eax + 0x4u;  // 004DDED4 lea ecx, [eax+0x04]
        goto loc_004DDEDB;  // 004DDED7 jmp 0x004DDEDB
    }
    c.ecx = 0u;  // 004DDED9 xor ecx, ecx
loc_004DDEDB:
    c.edx = R32(c.ecx);  // 004DDEDB mov edx, [ecx]
    Push(c, 0x7FF4CCu);  // 004DDEDD push 0x7FF4CC
    Push(c, c.ecx);  // 004DDEE2 push ecx
    c.eax = c.esp;  // 004DDEE3 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004DDEE5 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004DDEE9 mov [eax], edx
    CallAt(c, 0x0011E750, 0x004DDEF0);  // 004DDEEB call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004DDEF0 add esp, 0x08
    Push(c, 0x416FCCu);  // 004DDEF3 push 0x416FCC
    c.ecx = c.esp + 0x24u;  // 004DDEF8 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004DDF01);  // 004DDEFC call 0x0011EB50
    Push(c, c.eax);  // 004DDF01 push eax
    Push(c, c.ecx);  // 004DDF02 push ecx
    c.ecx = R32(c.esp + 0x40u);  // 004DDF03 mov ecx, [esp+0x40]
    c.eax = c.esp;  // 004DDF07 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004DDF09 mov [esp+0x30], esp
    Push(c, 0x4C1A10u);  // 004DDF0D push 0x4C1A10
    Push(c, c.ebx);  // 004DDF12 push ebx
    Push(c, c.ebx);  // 004DDF13 push ebx
    Push(c, c.ebx);  // 004DDF14 push ebx
    Push(c, c.ebx);  // 004DDF15 push ebx
    W8(c.esp + 0x68u, uint8_t(0x7u));  // 004DDF16 mov byte ptr [esp+0x68], 0x07
    W32(c.eax, c.ecx);  // 004DDF1B mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x004DDF22);  // 004DDF1D call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 004DDF22 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004DDF25 lea ecx, [esp+0x20]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004DDF29 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004DDF32);  // 004DDF2D call 0x0011D640
    Push(c, 0x416FC8u);  // 004DDF32 push 0x416FC8
    c.ecx = c.esp + 0x24u;  // 004DDF37 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004DDF40);  // 004DDF3B call 0x0011EB50
    c.edx = R32(c.esp + 0x3Cu);  // 004DDF40 mov edx, [esp+0x3C]
    Push(c, c.eax);  // 004DDF44 push eax
    Push(c, c.ecx);  // 004DDF45 push ecx
    c.eax = c.esp;  // 004DDF46 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004DDF48 mov [esp+0x30], esp
    Push(c, 0x4C1A10u);  // 004DDF4C push 0x4C1A10
    Push(c, c.ebx);  // 004DDF51 push ebx
    Push(c, c.ebx);  // 004DDF52 push ebx
    Push(c, c.ebx);  // 004DDF53 push ebx
    Push(c, c.ebx);  // 004DDF54 push ebx
    W8(c.esp + 0x68u, uint8_t(0x8u));  // 004DDF55 mov byte ptr [esp+0x68], 0x08
    W32(c.eax, c.edx);  // 004DDF5A mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x004DDF61);  // 004DDF5C call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 004DDF61 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004DDF64 lea ecx, [esp+0x20]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004DDF68 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004DDF71);  // 004DDF6C call 0x0011D640
    Push(c, 0x416FC4u);  // 004DDF71 push 0x416FC4
    c.ecx = c.esp + 0x24u;  // 004DDF76 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004DDF7F);  // 004DDF7A call 0x0011EB50
    Push(c, c.eax);  // 004DDF7F push eax
    Push(c, c.ecx);  // 004DDF80 push ecx
    c.ecx = R32(c.esp + 0x48u);  // 004DDF81 mov ecx, [esp+0x48]
    c.eax = c.esp;  // 004DDF85 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004DDF87 mov [esp+0x30], esp
    Push(c, 0x4C1A10u);  // 004DDF8B push 0x4C1A10
    Push(c, c.ebx);  // 004DDF90 push ebx
    Push(c, c.ebx);  // 004DDF91 push ebx
    Push(c, c.ebx);  // 004DDF92 push ebx
    Push(c, c.ebx);  // 004DDF93 push ebx
    W8(c.esp + 0x68u, uint8_t(0x9u));  // 004DDF94 mov byte ptr [esp+0x68], 0x09
    W32(c.eax, c.ecx);  // 004DDF99 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x004DDFA0);  // 004DDF9B call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 004DDFA0 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004DDFA3 lea ecx, [esp+0x20]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004DDFA7 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004DDFB0);  // 004DDFAB call 0x0011D640
    Push(c, c.edi);  // 004DDFB0 push edi
    CallAt(c, R32(0x922210u), 0x004DDFB7);  // 004DDFB1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004DDFB7 add esp, 0x04
    if (c.eax != 0) {  // 004DDFBC jz 0x004DDFF9
        Push(c, 0x416FCCu);  // 004DDFBE push 0x416FCC
        c.ecx = c.esp + 0x24u;  // 004DDFC3 lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x004DDFCC);  // 004DDFC7 call 0x0011EB50
        Push(c, c.eax);  // 004DDFCC push eax
        Push(c, c.ecx);  // 004DDFCD push ecx
        c.eax = c.esp;  // 004DDFCE mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 004DDFD0 mov [esp+0x30], esp
        Push(c, 0x4C1A10u);  // 004DDFD4 push 0x4C1A10
        Push(c, c.ebx);  // 004DDFD9 push ebx
        Push(c, c.ebx);  // 004DDFDA push ebx
        Push(c, c.ebx);  // 004DDFDB push ebx
        Push(c, c.ebx);  // 004DDFDC push ebx
        W8(c.esp + 0x68u, uint8_t(0xAu));  // 004DDFDD mov byte ptr [esp+0x68], 0x0A
        W32(c.eax, c.edi);  // 004DDFE2 mov [eax], edi
        CallAt(c, 0x0045A7C0, 0x004DDFE9);  // 004DDFE4 call 0x0045A7C0
        c.esp = c.esp + 0x1Cu;  // 004DDFE9 add esp, 0x1C
        c.ecx = c.esp + 0x20u;  // 004DDFEC lea ecx, [esp+0x20]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004DDFF0 mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x004DDFF9);  // 004DDFF4 call 0x0011D640
    }
    c.eax = R32(0x921D6Cu);  // 004DDFF9 mov eax, [0x00921D6C]
    if (c.eax != c.ebx) {  // 004DE000 jz 0x004DE007
        c.ecx = c.eax + 0x4u;  // 004DE002 lea ecx, [eax+0x04]
        goto loc_004DE009;  // 004DE005 jmp 0x004DE009
    }
    c.ecx = 0u;  // 004DE007 xor ecx, ecx
loc_004DE009:
    c.edx = R32(c.ecx);  // 004DE009 mov edx, [ecx]
    c.eax = 0xC27EDF4Cu;  // 004DE00B mov eax, 0xC27EDF4C
    Push(c, c.eax);  // 004DE010 push eax
    Push(c, c.ecx);  // 004DE011 push ecx
    c.eax = c.esp;  // 004DE012 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004DE014 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004DE018 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004DE01F);  // 004DE01A call 0x0011E570
    c.ecx = R32(0x921D6Cu);  // 004DE01F mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x8F4u);  // 004DE025 mov edx, [ecx+0x8F4]
    c.esp = c.esp + 0x4u;  // 004DE02B add esp, 0x04
    c.eax = c.esp;  // 004DE02E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004DE030 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 004DE034 mov [eax], edx
    CallAt(c, 0x004CAD00, 0x004DE03B);  // 004DE036 call 0x004CAD00
    c.esp = c.esp + 0x4u;  // 004DE03B add esp, 0x04
loc_004DE03E:
    c.eax = R32(c.esp + 0x2Cu);  // 004DE03E mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 004DE044 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 004DE04C jz 0x004DE057
        Push(c, c.eax);  // 004DE04E push eax
        CallAt(c, 0x002F5E10, 0x004DE054);  // 004DE04F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004DE054 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 004DE057 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 004DE05B pop edi
    c.esi = Pop(c);  // 004DE05C pop esi
    c.ebp = Pop(c);  // 004DE05D pop ebp
    W32(c.fs_base, c.ecx);  // 004DE05E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004DE065 pop ebx
    c.esp = c.esp + 0x40u;  // 004DE066 add esp, 0x40
    return Ret(c);  // 004DE069 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B7DB0) { decomp::BroLvl_tunisia_P38Overflights_WaitFramesLoop_4B7DB0(ctx); }
DECOMP_FUNC(004BBA00) { decomp::BroLvl_tunisia_WaitTill_4BBA00(ctx); }
DECOMP_FUNC(004C41F0) { decomp::BroLvl_tunisia_Event7Flak1_WaitLoop_4C41F0(ctx); }
DECOMP_FUNC(004D2ED5) { decomp::BroLvl_tunisia_Event7Panzers_WaitLoop_4D2ED5(ctx); }
DECOMP_FUNC(004DC750) { decomp::BroLvl_tunisia_WaitFramesLoop_4DC750(ctx); }
DECOMP_FUNC(004DD640) { decomp::BroLvl_tunisia_Event7FlakBursts_WaitFrames_4DD640(ctx); }
DECOMP_FUNC(004DDB50) { decomp::BroLvl_tunisia_Event3AlliedSacrifice_WaitNotifyLoop_4DDB50(ctx); }
