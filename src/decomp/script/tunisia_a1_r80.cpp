// script / TUNISIA mission section, agent 1 round 80: tunisia level script functions (one per code shape; the functions of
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

// BroLvl_tunisia_Event6FakePlane_WaitFrames_4B5530 (004B5530): the texts event6_fakeplane_start, event6_fakeplane_end, script_model, event6_vierling_planetarget, v_p-38_wrockets; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, Scr_WaitFrames, Scr_Wait; the script interface's 0x9221C4, 0x92222C, 0x922B20, 0x9222F4, 0x922B54, 0x922548, 0x922BA4, 0x9223AC, 0x922B24, 0x922794, 0x922540; an SEH frame
void BroLvl_tunisia_Event6FakePlane_WaitFrames_4B5530(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B5530 push 0xFFFFFFFF
    Push(c, 0x343682u);  // 004B5532 push 0x343682
    c.eax = R32(c.fs_base);  // 004B5537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B553D push eax
    W32(c.fs_base, c.esp);  // 004B553E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 004B5545 sub esp, 0x44
    LoadSS(c, 0, R32(0x922EB8u));  // 004B5548 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 004B5550 push ebx
    Push(c, c.ebp);  // 004B5551 push ebp
    Push(c, c.esi);  // 004B5552 push esi
    Push(c, c.edi);  // 004B5553 push edi
    Push(c, 0x7FD174u);  // 004B5554 push 0x7FD174
    c.ecx = c.esp + 0x14u;  // 004B5559 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004B555D movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004B5563 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004B5569 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004B556F movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004B5575 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004B557B movss [esp+0x30], xmm0
    CallAt(c, 0x0011EB50, 0x004B5586);  // 004B5581 call 0x0011EB50
    Push(c, 0x0u);  // 004B5586 push 0x00
    Push(c, 0x0u);  // 004B5588 push 0x00
    Push(c, 0x0u);  // 004B558A push 0x00
    c.eax = c.esp + 0x1Cu;  // 004B558C lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004B5590 push 0xD786B4C
    Push(c, c.eax);  // 004B5595 push eax
    W32(c.esp + 0x70u, 0x0u);  // 004B5596 mov dword ptr [esp+0x70], 0x00
    CallAt(c, R32(0x9221C4u), 0x004B55A4);  // 004B559E call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004B55A4 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004B55A7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004B55AA lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 004B55AE mov ebx, eax
    W32(c.esp + 0x5Cu, c.edi);  // 004B55B0 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x004B55B9);  // 004B55B4 call 0x0011D640
    Push(c, 0x7FD15Cu);  // 004B55B9 push 0x7FD15C
    c.ecx = c.esp + 0x14u;  // 004B55BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004B55C7);  // 004B55C2 call 0x0011EB50
    Push(c, 0x0u);  // 004B55C7 push 0x00
    Push(c, 0x0u);  // 004B55C9 push 0x00
    Push(c, 0x0u);  // 004B55CB push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004B55CD lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004B55D1 push 0xD786B4C
    Push(c, c.ecx);  // 004B55D6 push ecx
    W32(c.esp + 0x70u, 0x1u);  // 004B55D7 mov dword ptr [esp+0x70], 0x01
    CallAt(c, R32(0x9221C4u), 0x004B55E5);  // 004B55DF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004B55E5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004B55E8 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 004B55EC mov ebp, eax
    W32(c.esp + 0x5Cu, c.edi);  // 004B55EE mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x004B55F7);  // 004B55F2 call 0x0011D640
    Push(c, 0x12Cu);  // 004B55F7 push 0x12C
    CallAt(c, R32(0x92222Cu), 0x004B5602);  // 004B55FC call [0x0092222C]
    Push(c, 0xFAu);  // 004B5602 push 0xFA
    c.esi = c.eax;  // 004B5607 mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x004B560F);  // 004B5609 call [0x0092222C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004B560F cvtsi2ss xmm0, eax
    c.esi = 0u - c.esi;  // 004B5613 neg esi
    c.edx = c.esp + 0x50u;  // 004B5615 lea edx, [esp+0x50]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004B5619 movss [esp+0x18], xmm0
    Push(c, c.ebx);  // 004B561F push ebx
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 004B5620 cvtsi2ss xmm0, esi
    Push(c, c.edx);  // 004B5624 push edx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004B5625 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922B20u), 0x004B5631);  // 004B562B call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B5631 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004B5633 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004B5636 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.ecx);  // 004B5639 mov [esp+0x40], ecx
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 004B563D movss xmm2, dword ptr [esp+0x40]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x4Cu));  // 004B5643 addss xmm2, [esp+0x4C]
    W32(c.esp + 0x48u, c.eax);  // 004B5649 mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 004B564D movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 004B5653 addss xmm0, [esp+0x20]
    W32(c.esp + 0x44u, c.edx);  // 004B5659 mov [esp+0x44], edx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 004B565D movss xmm1, dword ptr [esp+0x44]
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 004B5663 movss [esp+0x40], xmm2
    c.ecx = R32(c.esp + 0x40u);  // 004B5669 mov ecx, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 004B566D movss [esp+0x44], xmm1
    c.edx = R32(c.esp + 0x44u);  // 004B5673 mov edx, [esp+0x44]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004B5677 movss [esp+0x48], xmm0
    c.eax = R32(c.esp + 0x48u);  // 004B567D mov eax, [esp+0x48]
    W32(c.esp + 0x28u, c.ecx);  // 004B5681 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 004B5685 mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.eax);  // 004B5689 mov [esp+0x30], eax
    Push(c, 0x96u);  // 004B568D push 0x96
    CallAt(c, R32(0x92222Cu), 0x004B5698);  // 004B5692 call [0x0092222C]
    Push(c, 0xFAu);  // 004B5698 push 0xFA
    c.esi = c.eax;  // 004B569D mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x004B56A5);  // 004B569F call [0x0092222C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004B56A5 cvtsi2ss xmm0, eax
    c.ecx = c.esp + 0x60u;  // 004B56A9 lea ecx, [esp+0x60]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004B56AD movss [esp+0x28], xmm0
    c.esi = c.esi + 0xFFFFFF6Au;  // 004B56B3 add esi, 0xFFFFFF6A
    Push(c, c.ebp);  // 004B56B9 push ebp
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 004B56BA cvtsi2ss xmm0, esi
    Push(c, c.ecx);  // 004B56BE push ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004B56BF movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922B20u), 0x004B56CB);  // 004B56C5 call [0x00922B20]
    c.edx = R32(c.eax);  // 004B56CB mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 004B56CD mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 004B56D0 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 004B56D4 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 004B56D7 movss xmm2, dword ptr [esp+0x50]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x5Cu));  // 004B56DD addss xmm2, [esp+0x5C]
    W32(c.esp + 0x54u, c.ecx);  // 004B56E3 mov [esp+0x54], ecx
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 004B56E7 movss xmm1, dword ptr [esp+0x54]
    W32(c.esp + 0x58u, c.edx);  // 004B56ED mov [esp+0x58], edx
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 004B56F1 movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 004B56F7 addss xmm0, [esp+0x30]
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 004B56FD movss [esp+0x54], xmm1
    c.ecx = R32(c.esp + 0x54u);  // 004B5703 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x20u;  // 004B5707 add esp, 0x20
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 004B570A movss [esp+0x30], xmm2
    c.eax = R32(c.esp + 0x30u);  // 004B5710 mov eax, [esp+0x30]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004B5714 movss [esp+0x38], xmm0
    c.edx = R32(c.esp + 0x38u);  // 004B571A mov edx, [esp+0x38]
    W32(c.esp + 0x28u, c.ecx);  // 004B571E mov [esp+0x28], ecx
    Push(c, 0x83AB98u);  // 004B5722 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 004B5727 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.eax);  // 004B572B mov [esp+0x28], eax
    W32(c.esp + 0x30u, c.edx);  // 004B572F mov [esp+0x30], edx
    CallAt(c, 0x0011EB50, 0x004B5738);  // 004B5733 call 0x0011EB50
    Push(c, 0x0u);  // 004B5738 push 0x00
    Push(c, 0x0u);  // 004B573A push 0x00
    c.eax = c.esp + 0x20u;  // 004B573C lea eax, [esp+0x20]
    Push(c, c.eax);  // 004B5740 push eax
    c.ecx = c.esp + 0x1Cu;  // 004B5741 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004B5745 push ecx
    W32(c.esp + 0x6Cu, 0x2u);  // 004B5746 mov dword ptr [esp+0x6C], 0x02
    CallAt(c, R32(0x9222F4u), 0x004B5754);  // 004B574E call [0x009222F4]
    c.esp = c.esp + 0x10u;  // 004B5754 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004B5757 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004B575B mov esi, eax
    W32(c.esp + 0x5Cu, c.edi);  // 004B575D mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x004B5766);  // 004B5761 call 0x0011D640
    Push(c, 0x7FD140u);  // 004B5766 push 0x7FD140
    c.ecx = c.esp + 0x14u;  // 004B576B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004B5774);  // 004B576F call 0x0011EB50
    Push(c, c.ecx);  // 004B5774 push ecx
    c.edx = c.esp + 0x14u;  // 004B5775 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 004B5779 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004B577B mov [esp+0x18], esp
    Push(c, c.edx);  // 004B577F push edx
    W32(c.esp + 0x64u, 0x3u);  // 004B5780 mov dword ptr [esp+0x64], 0x03
    CallAt(c, 0x0011D5E0, 0x004B578D);  // 004B5788 call 0x0011D5E0
    Push(c, c.esi);  // 004B578D push esi
    CallAt(c, R32(0x922B54u), 0x004B5794);  // 004B578E call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004B5794 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004B5797 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.edi);  // 004B579B mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x004B57A4);  // 004B579F call 0x0011D640
    Push(c, 0x7FD130u);  // 004B57A4 push 0x7FD130
    c.ecx = c.esp + 0x14u;  // 004B57A9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004B57B2);  // 004B57AD call 0x0011EB50
    c.eax = R32(0x921D6Cu);  // 004B57B2 mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x8B8u);  // 004B57B7 mov eax, [eax+0x8B8]
    Push(c, c.eax);  // 004B57BD push eax
    c.ecx = c.esp + 0x14u;  // 004B57BE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004B57C2 push ecx
    Push(c, c.esi);  // 004B57C3 push esi
    W32(c.esp + 0x68u, 0x4u);  // 004B57C4 mov dword ptr [esp+0x68], 0x04
    CallAt(c, R32(0x922548u), 0x004B57D2);  // 004B57CC call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004B57D2 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004B57D5 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.edi);  // 004B57D9 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x004B57E2);  // 004B57DD call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 004B57E2 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 004B57E5 movss xmm1, dword ptr [0x0083EB64]
    c.esp = c.esp - 0xCu;  // 004B57ED sub esp, 0x0C
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004B57F0 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 004B57F6 mov eax, [esp+0x3C]
    c.edx = c.esp;  // 004B57FA mov edx, esp
    W32(c.edx, c.eax);  // 004B57FC mov [edx], eax
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 004B57FE movss [esp+0x40], xmm1
    c.ecx = R32(c.esp + 0x40u);  // 004B5804 mov ecx, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004B5808 movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 004B580E mov eax, [esp+0x44]
    W32(c.edx + 0x4u, c.ecx);  // 004B5812 mov [edx+0x04], ecx
    Push(c, c.esi);  // 004B5815 push esi
    W32(c.edx + 0x8u, c.eax);  // 004B5816 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x004B581F);  // 004B5819 call [0x00922BA4]
    Push(c, 0x0u);  // 004B581F push 0x00
    CallAt(c, 0x0011E540, 0x004B5826);  // 004B5821 call 0x0011E540
    Push(c, 0x3E800000u);  // 004B5826 push 0x3E800000
    Push(c, c.esi);  // 004B582B push esi
    CallAt(c, R32(0x9223ACu), 0x004B5832);  // 004B582C call [0x009223AC]
    c.edx = R32(c.esp + 0x34u);  // 004B5832 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 004B5836 mov eax, [esp+0x38]
    c.esp = c.esp + 0x10u;  // 004B583A add esp, 0x10
    c.ecx = c.esp;  // 004B583D mov ecx, esp
    W32(c.ecx, c.edx);  // 004B583F mov [ecx], edx
    c.edx = R32(c.esp + 0x2Cu);  // 004B5841 mov edx, [esp+0x2C]
    W32(c.ecx + 0x4u, c.eax);  // 004B5845 mov [ecx+0x04], eax
    Push(c, c.esi);  // 004B5848 push esi
    W32(c.ecx + 0x8u, c.edx);  // 004B5849 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x004B5852);  // 004B584C call [0x00922B24]
    Push(c, 0x5u);  // 004B5852 push 0x05
    CallAt(c, R32(0x92222Cu), 0x004B585A);  // 004B5854 call [0x0092222C]
    c.eax = c.eax + R32(c.esp + 0x7Cu);  // 004B585A add eax, [esp+0x7C]
    W32(c.esp + 0x7Cu, c.eax);  // 004B585E mov [esp+0x7C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x7Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004B5862 fild [esp+0x7C]
    Push(c, 0x0u);  // 004B5866 push 0x00
    Push(c, 0x0u);  // 004B5868 push 0x00
    FstpF(c, c.esp + 0x84u);  // 004B586A fstp [esp+0x84]
    c.edi = R32(c.esp + 0x84u);  // 004B5871 mov edi, [esp+0x84]
    Push(c, c.edi);  // 004B5878 push edi
    c.eax = c.esp + 0x44u;  // 004B5879 lea eax, [esp+0x44]
    Push(c, c.eax);  // 004B587D push eax
    Push(c, c.esi);  // 004B587E push esi
    CallAt(c, R32(0x922794u), 0x004B5885);  // 004B587F call [0x00922794]
    Push(c, c.edi);  // 004B5885 push edi
    CallAt(c, 0x0011E4F0, 0x004B588B);  // 004B5886 call 0x0011E4F0
    Push(c, c.esi);  // 004B588B push esi
    CallAt(c, R32(0x922540u), 0x004B5892);  // 004B588C call [0x00922540]
    c.ecx = R32(c.esp + 0x84u);  // 004B5892 mov ecx, [esp+0x84]
    c.esp = c.esp + 0x30u;  // 004B5899 add esp, 0x30
    c.edi = Pop(c);  // 004B589C pop edi
    c.esi = Pop(c);  // 004B589D pop esi
    c.ebp = Pop(c);  // 004B589E pop ebp
    W32(c.fs_base, c.ecx);  // 004B589F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B58A6 pop ebx
    c.esp = c.esp + 0x50u;  // 004B58A7 add esp, 0x50
    return Ret(c);  // 004B58AA ret
}

// BroLvl_tunisia_StukaFlyby_Wait_4B7A70 (004B7A70): the texts script_model, stuka_flying, Stuka_By_Long; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x92222C, 0x922B20, 0x9222F4, 0x922548, 0x922BA4, 0x922B24, 0x922794, 0x9221DC, 0x922540; an SEH frame
void BroLvl_tunisia_StukaFlyby_Wait_4B7A70(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B7A70 push 0xFFFFFFFF
    Push(c, 0x343930u);  // 004B7A72 push 0x343930
    c.eax = R32(c.fs_base);  // 004B7A77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B7A7D push eax
    W32(c.fs_base, c.esp);  // 004B7A7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 004B7A85 sub esp, 0x44
    LoadSS(c, 0, R32(0x922EB8u));  // 004B7A88 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 004B7A90 push ebx
    Push(c, c.esi);  // 004B7A91 push esi
    Push(c, c.edi);  // 004B7A92 push edi
    Push(c, 0xBB8u);  // 004B7A93 push 0xBB8
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004B7A98 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004B7A9E movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004B7AA4 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004B7AAA movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004B7AB0 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004B7AB6 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92222Cu), 0x004B7AC2);  // 004B7ABC call [0x0092222C]
    Push(c, 0x1F4u);  // 004B7AC2 push 0x1F4
    c.esi = c.eax;  // 004B7AC7 mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x004B7ACF);  // 004B7AC9 call [0x0092222C]
    c.eax = c.eax + 0x4B0u;  // 004B7ACF add eax, 0x4B0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004B7AD4 cvtsi2ss xmm0, eax
    c.eax = R32(0x921D6Cu);  // 004B7AD8 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x6ECu);  // 004B7ADD mov ecx, [eax+0x6EC]
    Push(c, c.ecx);  // 004B7AE3 push ecx
    c.edx = c.esp + 0x50u;  // 004B7AE4 lea edx, [esp+0x50]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004B7AE8 movss [esp+0x18], xmm0
    c.esi = c.esi + 0xFFFFFA24u;  // 004B7AEE add esi, 0xFFFFFA24
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 004B7AF4 cvtsi2ss xmm0, esi
    Push(c, c.edx);  // 004B7AF8 push edx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004B7AF9 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922B20u), 0x004B7B05);  // 004B7AFF call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B7B05 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004B7B07 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004B7B0A mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 004B7B0D mov [esp+0x3C], ecx
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 004B7B11 movss xmm2, dword ptr [esp+0x3C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x7F6A60u);  // 004B7B17 subss xmm2, [0x007F6A60]
    W32(c.esp + 0x40u, c.edx);  // 004B7B1F mov [esp+0x40], edx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 004B7B23 movss xmm1, dword ptr [esp+0x40]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x4Cu));  // 004B7B29 addss xmm1, [esp+0x4C]
    W32(c.esp + 0x44u, c.eax);  // 004B7B2F mov [esp+0x44], eax
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 004B7B33 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 004B7B39 addss xmm0, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 004B7B3F movss [esp+0x3C], xmm2
    c.ecx = R32(c.esp + 0x3Cu);  // 004B7B45 mov ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 004B7B49 movss [esp+0x40], xmm1
    c.edx = R32(c.esp + 0x40u);  // 004B7B4F mov edx, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004B7B53 movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 004B7B59 mov eax, [esp+0x44]
    Push(c, 0xBB8u);  // 004B7B5D push 0xBB8
    W32(c.esp + 0x28u, c.ecx);  // 004B7B62 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 004B7B66 mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.eax);  // 004B7B6A mov [esp+0x30], eax
    CallAt(c, R32(0x92222Cu), 0x004B7B74);  // 004B7B6E call [0x0092222C]
    Push(c, 0x1F4u);  // 004B7B74 push 0x1F4
    c.esi = c.eax;  // 004B7B79 mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x004B7B81);  // 004B7B7B call [0x0092222C]
    c.ecx = R32(0x921D6Cu);  // 004B7B81 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x6ECu);  // 004B7B87 mov edx, [ecx+0x6EC]
    c.eax = c.eax + 0x4B0u;  // 004B7B8D add eax, 0x4B0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004B7B92 cvtsi2ss xmm0, eax
    Push(c, c.edx);  // 004B7B96 push edx
    c.eax = c.esp + 0x60u;  // 004B7B97 lea eax, [esp+0x60]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004B7B9B movss [esp+0x28], xmm0
    c.esi = c.esi + 0xFFFFFA24u;  // 004B7BA1 add esi, 0xFFFFFA24
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 004B7BA7 cvtsi2ss xmm0, esi
    Push(c, c.eax);  // 004B7BAB push eax
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004B7BAC movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922B20u), 0x004B7BB8);  // 004B7BB2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B7BB8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004B7BBA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004B7BBD mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.ecx);  // 004B7BC0 mov [esp+0x4C], ecx
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 004B7BC4 movss xmm2, dword ptr [esp+0x4C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x7F6A60u));  // 004B7BCA addss xmm2, [0x007F6A60]
    W32(c.esp + 0x50u, c.edx);  // 004B7BD2 mov [esp+0x50], edx
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 004B7BD6 movss xmm1, dword ptr [esp+0x50]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x5Cu));  // 004B7BDC addss xmm1, [esp+0x5C]
    W32(c.esp + 0x54u, c.eax);  // 004B7BE2 mov [esp+0x54], eax
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 004B7BE6 movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 004B7BEC addss xmm0, [esp+0x2C]
    c.esp = c.esp + 0x20u;  // 004B7BF2 add esp, 0x20
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 004B7BF5 movss [esp+0x2C], xmm2
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 004B7BFB movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004B7C01 movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 004B7C07 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 004B7C0B mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 004B7C0F mov eax, [esp+0x34]
    W32(c.esp + 0x20u, c.ecx);  // 004B7C13 mov [esp+0x20], ecx
    Push(c, 0x83AB98u);  // 004B7C17 push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 004B7C1C lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edx);  // 004B7C20 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 004B7C24 mov [esp+0x2C], eax
    CallAt(c, 0x0011EB50, 0x004B7C2D);  // 004B7C28 call 0x0011EB50
    Push(c, 0x0u);  // 004B7C2D push 0x00
    Push(c, 0x0u);  // 004B7C2F push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004B7C31 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004B7C35 push ecx
    c.edx = c.esp + 0x18u;  // 004B7C36 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004B7C3A push edx
    W32(c.esp + 0x68u, 0x0u);  // 004B7C3B mov dword ptr [esp+0x68], 0x00
    CallAt(c, R32(0x9222F4u), 0x004B7C49);  // 004B7C43 call [0x009222F4]
    c.esp = c.esp + 0x10u;  // 004B7C49 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004B7C4C lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004B7C50 mov esi, eax
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 004B7C52 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B7C5F);  // 004B7C5A call 0x0011D640
    Push(c, 0x7F8DB8u);  // 004B7C5F push 0x7F8DB8
    c.ecx = c.esp + 0x10u;  // 004B7C64 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004B7C6D);  // 004B7C68 call 0x0011EB50
    Push(c, 0x0u);  // 004B7C6D push 0x00
    c.eax = c.esp + 0x10u;  // 004B7C6F lea eax, [esp+0x10]
    Push(c, c.eax);  // 004B7C73 push eax
    Push(c, c.esi);  // 004B7C74 push esi
    W32(c.esp + 0x64u, 0x1u);  // 004B7C75 mov dword ptr [esp+0x64], 0x01
    CallAt(c, R32(0x922548u), 0x004B7C83);  // 004B7C7D call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004B7C83 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004B7C86 lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 004B7C8A mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B7C97);  // 004B7C92 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 004B7C97 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 004B7C9A sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004B7C9D movss [esp+0x38], xmm0
    c.edx = R32(c.esp + 0x38u);  // 004B7CA3 mov edx, [esp+0x38]
    c.ecx = c.esp;  // 004B7CA7 mov ecx, esp
    W32(c.ecx, c.edx);  // 004B7CA9 mov [ecx], edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004B7CAB movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 004B7CB1 mov eax, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004B7CB5 movss [esp+0x40], xmm0
    c.edx = R32(c.esp + 0x40u);  // 004B7CBB mov edx, [esp+0x40]
    W32(c.ecx + 0x4u, c.eax);  // 004B7CBF mov [ecx+0x04], eax
    Push(c, c.esi);  // 004B7CC2 push esi
    W32(c.ecx + 0x8u, c.edx);  // 004B7CC3 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x004B7CCC);  // 004B7CC6 call [0x00922BA4]
    c.ecx = R32(c.esp + 0x24u);  // 004B7CCC mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 004B7CD0 mov edx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 004B7CD4 add esp, 0x04
    c.eax = c.esp;  // 004B7CD7 mov eax, esp
    W32(c.eax, c.ecx);  // 004B7CD9 mov [eax], ecx
    c.ecx = R32(c.esp + 0x28u);  // 004B7CDB mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 004B7CDF mov [eax+0x04], edx
    Push(c, c.esi);  // 004B7CE2 push esi
    W32(c.eax + 0x8u, c.ecx);  // 004B7CE3 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x004B7CEC);  // 004B7CE6 call [0x00922B24]
    Push(c, 0x3u);  // 004B7CEC push 0x03
    CallAt(c, R32(0x92222Cu), 0x004B7CF4);  // 004B7CEE call [0x0092222C]
    c.edi = c.eax;  // 004B7CF4 mov edi, eax
    Push(c, 0x0u);  // 004B7CF6 push 0x00
    c.edi = c.edi + 0x17u;  // 004B7CF8 add edi, 0x17
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 004B7CFB cvtsi2ss xmm0, edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004B7CFF movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 004B7D05 mov edx, [esp+0x24]
    Push(c, 0x0u);  // 004B7D09 push 0x00
    Push(c, c.edx);  // 004B7D0B push edx
    c.eax = c.esp + 0x40u;  // 004B7D0C lea eax, [esp+0x40]
    c.xmm[1] = c.xmm[0];  // 004B7D10 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x7FD4DCu);  // 004B7D13 subss xmm1, [0x007FD4DC]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 004B7D1B mulss xmm1, [0x0083EB24]
    Push(c, c.eax);  // 004B7D23 push eax
    Push(c, c.esi);  // 004B7D24 push esi
    c.ebx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 004B7D25 cvttss2si ebx, xmm1
    CallAt(c, R32(0x922794u), 0x004B7D2F);  // 004B7D29 call [0x00922794]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 004B7D2F cvtsi2ss xmm0, ebx
    c.esp = c.esp + 0x24u;  // 004B7D33 add esp, 0x24
    W32(c.esp, c.xmm[0].u[0]);  // 004B7D36 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x004B7D40);  // 004B7D3B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004B7D40 add esp, 0x04
    Push(c, 0x7FD4CCu);  // 004B7D43 push 0x7FD4CC
    c.ecx = c.esp + 0x14u;  // 004B7D48 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004B7D51);  // 004B7D4C call 0x0011EB50
    Push(c, 0x0u);  // 004B7D51 push 0x00
    Push(c, 0x0u);  // 004B7D53 push 0x00
    Push(c, 0x0u);  // 004B7D55 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004B7D57 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004B7D5B push ecx
    Push(c, c.esi);  // 004B7D5C push esi
    W32(c.esp + 0x6Cu, 0x2u);  // 004B7D5D mov dword ptr [esp+0x6C], 0x02
    CallAt(c, R32(0x9221DCu), 0x004B7D6B);  // 004B7D65 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004B7D6B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004B7D6E lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 004B7D72 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B7D7F);  // 004B7D7A call 0x0011D640
    c.edi = c.edi - c.ebx;  // 004B7D7F sub edi, ebx
    Push(c, c.ecx);  // 004B7D81 push ecx
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 004B7D82 cvtsi2ss xmm0, edi
    W32(c.esp, c.xmm[0].u[0]);  // 004B7D86 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x004B7D90);  // 004B7D8B call 0x0011E4F0
    Push(c, c.esi);  // 004B7D90 push esi
    CallAt(c, R32(0x922540u), 0x004B7D97);  // 004B7D91 call [0x00922540]
    c.ecx = R32(c.esp + 0x58u);  // 004B7D97 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 004B7D9B add esp, 0x08
    c.edi = Pop(c);  // 004B7D9E pop edi
    c.esi = Pop(c);  // 004B7D9F pop esi
    W32(c.fs_base, c.ecx);  // 004B7DA0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B7DA7 pop ebx
    c.esp = c.esp + 0x50u;  // 004B7DA8 add esp, 0x50
    return Ret(c);  // 004B7DAB ret
}

// BroLvl_tunisia_Event6Vierling_WaitLoop_4BE1A0 (004BE1A0): the texts event6_vierling, event6_vierling_faketarget_1, event6_vierling_planetarget; calls Mission_Call157B40_Undef, Scr_Wait, ScriptString_FromText, ScriptString_Release, Mission_SpawnSetLevelName, BroScr_SetFlakAutomated, Ent_ShowOrHide, Scr_WaitFrames, BroLvl_tunisia_GetVierlingFakeTargets_2; the script interface's 0x9221C4, 0x922214, 0x922210, 0x922B94, 0x922188, 0x9224A0, 0x92222C, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_tunisia_Event6Vierling_WaitLoop_4BE1A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BE1A0 push 0xFFFFFFFF
    Push(c, 0x343D76u);  // 004BE1A2 push 0x343D76
    c.eax = R32(c.fs_base);  // 004BE1A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BE1AD push eax
    W32(c.fs_base, c.esp);  // 004BE1AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004BE1B5 push ecx
    Push(c, c.ebx);  // 004BE1B6 push ebx
    Push(c, c.ebp);  // 004BE1B7 push ebp
    Push(c, c.esi);  // 004BE1B8 push esi
    Push(c, c.edi);  // 004BE1B9 push edi
    CallAt(c, 0x00159D20, 0x004BE1BF);  // 004BE1BA call 0x00159D20
    Push(c, 0x3F000000u);  // 004BE1BF push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004BE1C9);  // 004BE1C4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004BE1C9 add esp, 0x04
    Push(c, 0x7FDE90u);  // 004BE1CC push 0x7FDE90
    c.ecx = c.esp + 0x14u;  // 004BE1D1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BE1DA);  // 004BE1D5 call 0x0011EB50
    Push(c, 0x0u);  // 004BE1DA push 0x00
    Push(c, 0x0u);  // 004BE1DC push 0x00
    Push(c, 0x0u);  // 004BE1DE push 0x00
    c.eax = c.esp + 0x1Cu;  // 004BE1E0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004BE1E4 push 0xD786B4C
    Push(c, c.eax);  // 004BE1E9 push eax
    W32(c.esp + 0x30u, 0x0u);  // 004BE1EA mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x004BE1F8);  // 004BE1F2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BE1F8 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004BE1FB lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004BE1FF mov esi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004BE201 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BE20E);  // 004BE209 call 0x0011D640
    Push(c, c.esi);  // 004BE20E push esi
    CallAt(c, R32(0x922214u), 0x004BE215);  // 004BE20F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BE215 add esp, 0x04
    if (c.eax == 0) goto loc_004BE28C;  // 004BE21A jz 0x004BE28C
    Push(c, c.esi);  // 004BE21C push esi
    CallAt(c, R32(0x922210u), 0x004BE223);  // 004BE21D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BE223 add esp, 0x04
    if (c.eax == 0) goto loc_004BE28C;  // 004BE228 jz 0x004BE28C
    Push(c, c.ecx);  // 004BE22A push ecx
    c.ecx = c.esp;  // 004BE22B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004BE22D mov [esp+0x14], esp
    Push(c, 0x7FD0D0u);  // 004BE231 push 0x7FD0D0
    CallAt(c, 0x0011EB50, 0x004BE23B);  // 004BE236 call 0x0011EB50
    Push(c, c.ecx);  // 004BE23B push ecx
    c.eax = c.esp;  // 004BE23C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004BE23E mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004BE242 mov [eax], esi
    CallAt(c, 0x00136900, 0x004BE249);  // 004BE244 call 0x00136900
    c.esp = c.esp + 0x4u;  // 004BE249 add esp, 0x04
    c.eax = c.esp;  // 004BE24C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004BE24E mov [esp+0x14], esp
    Push(c, c.ecx);  // 004BE252 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004BE253 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004BE256 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004BE258 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004BE25C mov [eax], esi
    CallAt(c, 0x0015AAE0, 0x004BE263);  // 004BE25E call 0x0015AAE0
    c.esp = c.esp + 0x4u;  // 004BE263 add esp, 0x04
    c.eax = c.esp;  // 004BE266 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004BE268 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004BE26C push ecx
    W8(c.eax, uint8_t(0x0u));  // 004BE26D mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 004BE270 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004BE272 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004BE276 mov [eax], esi
    CallAt(c, 0x00120580, 0x004BE27D);  // 004BE278 call 0x00120580
    Push(c, 0x1F4u);  // 004BE27D push 0x1F4
    Push(c, c.esi);  // 004BE282 push esi
    CallAt(c, R32(0x922B94u), 0x004BE289);  // 004BE283 call [0x00922B94]
    c.esp = c.esp + 0x10u;  // 004BE289 add esp, 0x10
loc_004BE28C:
    Push(c, 0x6730AE8u);  // 004BE28C push 0x6730AE8
    Push(c, c.esi);  // 004BE291 push esi
    CallAt(c, R32(0x922188u), 0x004BE298);  // 004BE292 call [0x00922188]
    c.eax = R32(0x921D6Cu);  // 004BE298 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BE29D add esp, 0x08
    if (c.eax != 0) {  // 004BE2A2 jz 0x004BE2A9
        c.eax = c.eax + 0x4u;  // 004BE2A4 add eax, 0x04
        goto loc_004BE2AB;  // 004BE2A7 jmp 0x004BE2AB
    }
    c.eax = 0u;  // 004BE2A9 xor eax, eax
loc_004BE2AB:
    c.eax = R32(c.eax);  // 004BE2AB mov eax, [eax]
    Push(c, 0xBCE58A2Cu);  // 004BE2AD push 0xBCE58A2C
    Push(c, c.eax);  // 004BE2B2 push eax
    CallAt(c, R32(0x922188u), 0x004BE2B9);  // 004BE2B3 call [0x00922188]
    c.ecx = R32(0x921D6Cu);  // 004BE2B9 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x8B8u);  // 004BE2BF mov eax, [ecx+0x8B8]
    Push(c, c.eax);  // 004BE2C5 push eax
    CallAt(c, R32(0x9224A0u), 0x004BE2CC);  // 004BE2C6 call [0x009224A0]
    c.eax = (c.eax & 0xFF);  // 004BE2CC movzx eax, al
    c.esp = c.esp + 0xCu;  // 004BE2CF add esp, 0x0C
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 004BE2D4 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_004BE466;  // 004BE2D9 jz 0x004BE466
    c.ebp = 0x5u;  // 004BE2DF mov ebp, 0x05
loc_004BE2E4:
    Push(c, 0x4u);  // 004BE2E4 push 0x04
    CallAt(c, R32(0x92222Cu), 0x004BE2EC);  // 004BE2E6 call [0x0092222C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004BE2EC cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 004BE2F0 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x004BE2FA);  // 004BE2F5 call 0x0011E4F0
    Push(c, 0x3u);  // 004BE2FA push 0x03
    CallAt(c, R32(0x92222Cu), 0x004BE302);  // 004BE2FC call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 004BE302 add esp, 0x08
    if (c.eax != 0) goto loc_004BE3FC;  // 004BE307 jnz 0x004BE3FC
    Push(c, 0x2u);  // 004BE30D push 0x02
    CallAt(c, R32(0x92222Cu), 0x004BE315);  // 004BE30F call [0x0092222C]
    c.ebx = c.eax;  // 004BE315 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 004BE317 add esp, 0x04
    c.ebx = c.ebx + 1u;  // 004BE31A inc ebx
    c.eax = 0u;  // 004BE31B xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 004BE31F setnle al
    if (c.eax == 0) goto loc_004BE37D;  // 004BE324 jz 0x004BE37D
loc_004BE326:
    c.eax = R32(0x921D6Cu);  // 004BE326 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004BE32D jz 0x004BE334
        c.eax = c.eax + 0x4u;  // 004BE32F add eax, 0x04
        goto loc_004BE336;  // 004BE332 jmp 0x004BE336
    }
    c.eax = 0u;  // 004BE334 xor eax, eax
loc_004BE336:
    c.edi = R32(c.eax);  // 004BE336 mov edi, [eax]
    Push(c, 0x10u);  // 004BE338 push 0x10
    CallAt(c, R32(0x922928u), 0x004BE340);  // 004BE33A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004BE340 add esp, 0x04
    if (c.eax != 0) {  // 004BE345 jz 0x004BE35C
        W32(c.eax, 0x7F4A1Cu);  // 004BE347 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4B5530u);  // 004BE34D mov dword ptr [eax+0x04], 0x4B5530
        W32(c.eax + 0x8u, c.edi);  // 004BE354 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 004BE357 mov [eax+0x0C], ebp
        goto loc_004BE35E;  // 004BE35A jmp 0x004BE35E
    }
    c.eax = 0u;  // 004BE35C xor eax, eax
loc_004BE35E:
    Push(c, 0x0u);  // 004BE35E push 0x00
    Push(c, c.eax);  // 004BE360 push eax
    Push(c, c.edi);  // 004BE361 push edi
    Push(c, 0x0u);  // 004BE362 push 0x00
    Push(c, 0x0u);  // 004BE364 push 0x00
    Push(c, 0x0u);  // 004BE366 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004BE36E);  // 004BE368 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004BE36E add esp, 0x18
    c.ebx = c.ebx - 1u;  // 004BE371 dec ebx
    c.eax = 0u;  // 004BE372 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 004BE376 setnle al
    if (c.eax != 0) goto loc_004BE326;  // 004BE37B jnz 0x004BE326
loc_004BE37D:
    Push(c, 0x0u);  // 004BE37D push 0x00
    CallAt(c, 0x0011E540, 0x004BE384);  // 004BE37F call 0x0011E540
    c.ecx = c.esp;  // 004BE384 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004BE386 mov [esp+0x14], esp
    Push(c, 0x7FD140u);  // 004BE38A push 0x7FD140
    CallAt(c, 0x0011EB50, 0x004BE394);  // 004BE38F call 0x0011EB50
    Push(c, c.ecx);  // 004BE394 push ecx
    c.eax = c.esp;  // 004BE395 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004BE397 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004BE39B mov [eax], esi
    CallAt(c, 0x00136900, 0x004BE3A2);  // 004BE39D call 0x00136900
    Push(c, 0x3FC00000u);  // 004BE3A2 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x004BE3AC);  // 004BE3A7 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004BE3AC add esp, 0x08
    c.eax = c.esp;  // 004BE3AF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004BE3B1 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004BE3B5 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004BE3B6 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004BE3B9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004BE3BB mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004BE3BF mov [eax], esi
    CallAt(c, 0x0015AAE0, 0x004BE3C6);  // 004BE3C1 call 0x0015AAE0
    Push(c, 0x40400000u);  // 004BE3C6 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004BE3D0);  // 004BE3CB call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004BE3D0 add esp, 0x08
    c.eax = c.esp;  // 004BE3D3 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004BE3D5 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004BE3D9 push ecx
    W8(c.eax, uint8_t(0x0u));  // 004BE3DA mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 004BE3DD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004BE3DF mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004BE3E3 mov [eax], esi
    CallAt(c, 0x0015AAE0, 0x004BE3EA);  // 004BE3E5 call 0x0015AAE0
    Push(c, 0x40000000u);  // 004BE3EA push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004BE3F4);  // 004BE3EF call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004BE3F4 add esp, 0x0C
    goto loc_004BE2E4;  // 004BE3F7 jmp 0x004BE2E4
loc_004BE3FC:
    Push(c, c.ecx);  // 004BE3FC push ecx
    c.edx = c.esp;  // 004BE3FD mov edx, esp
    W32(c.esp + 0x14u, c.esp);  // 004BE3FF mov [esp+0x14], esp
    Push(c, c.edx);  // 004BE403 push edx
    CallAt(c, 0x004B54D0, 0x004BE409);  // 004BE404 call 0x004B54D0
    c.eax = c.esp;  // 004BE409 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004BE40B mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004BE40F mov [eax], esi
    CallAt(c, 0x00136900, 0x004BE416);  // 004BE411 call 0x00136900
    Push(c, 0x3F000000u);  // 004BE416 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004BE420);  // 004BE41B call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004BE420 add esp, 0x08
    c.eax = c.esp;  // 004BE423 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004BE425 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004BE429 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004BE42A mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004BE42D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004BE42F mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004BE433 mov [eax], esi
    CallAt(c, 0x0015AAE0, 0x004BE43A);  // 004BE435 call 0x0015AAE0
    Push(c, 0x40000000u);  // 004BE43A push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004BE444);  // 004BE43F call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004BE444 add esp, 0x08
    c.eax = c.esp;  // 004BE447 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004BE449 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004BE44D push ecx
    W8(c.eax, uint8_t(0x0u));  // 004BE44E mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 004BE451 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004BE453 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004BE457 mov [eax], esi
    CallAt(c, 0x0015AAE0, 0x004BE45E);  // 004BE459 call 0x0015AAE0
    c.esp = c.esp + 0x8u;  // 004BE45E add esp, 0x08
    goto loc_004BE2E4;  // 004BE461 jmp 0x004BE2E4
loc_004BE466:
    c.ecx = R32(c.esp + 0x14u);  // 004BE466 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 004BE46A pop edi
    c.esi = Pop(c);  // 004BE46B pop esi
    c.ebp = Pop(c);  // 004BE46C pop ebp
    W32(c.fs_base, c.ecx);  // 004BE46D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004BE474 pop ebx
    c.esp = c.esp + 0x10u;  // 004BE475 add esp, 0x10
    return Ret(c);  // 004BE478 ret
}

// BroLvl_tunisia_KubelwagenDeath_RunOnLoop_4BEEA0 (004BEEA0): the texts v_kubelwagen_desert_d1, vehicle_explode; calls ScrField_Slot_D6EAFAD9, ScriptString_SetText, Scr_WaitTillOutputEnt_ORAN, ScrField_Slot_E2A39A33, DynArray_Resize, ScriptString_FromText, ScriptString_Release; the script interface's 0x922214, 0x92250C, 0x9221A4, 0x922540, 0x922B20, 0x922428, 0x922548, 0x9221DC, 0x922444, 0x922890, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_tunisia_KubelwagenDeath_RunOnLoop_4BEEA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BEEA0 push 0xFFFFFFFF
    Push(c, 0x343E4Au);  // 004BEEA2 push 0x343E4A
    c.eax = R32(c.fs_base);  // 004BEEA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BEEAD push eax
    W32(c.fs_base, c.esp);  // 004BEEAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 004BEEB5 sub esp, 0x28
    Push(c, c.ebx);  // 004BEEB8 push ebx
    Push(c, c.ebp);  // 004BEEB9 push ebp
    Push(c, c.esi);  // 004BEEBA push esi
    c.esi = R32(c.esp + 0x44u);  // 004BEEBB mov esi, [esp+0x44]
    Push(c, c.edi);  // 004BEEBF push edi
    Push(c, 0x7FDEC0u);  // 004BEEC0 push 0x7FDEC0
    Push(c, c.ecx);  // 004BEEC5 push ecx
    c.eax = c.esp;  // 004BEEC6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004BEEC8 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004BEECC mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004BEED3);  // 004BEECE call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 004BEED3 add esp, 0x04
    c.ecx = c.eax;  // 004BEED6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004BEEDD);  // 004BEED8 call 0x0011DD20
    c.ecx = c.esp + 0x48u;  // 004BEEDD lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 004BEEE1 push ecx
    c.eax = 0x6730AE8u;  // 004BEEE2 mov eax, 0x6730AE8
    Push(c, c.eax);  // 004BEEE7 push eax
    Push(c, c.ecx);  // 004BEEE8 push ecx
    c.eax = c.esp;  // 004BEEE9 mov eax, esp
    c.ebp = 0u;  // 004BEEEB xor ebp, ebp
    W32(c.esp + 0x54u, c.ebp);  // 004BEEED mov [esp+0x54], ebp
    W32(c.esp + 0x1Cu, c.esp);  // 004BEEF1 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004BEEF5 mov [eax], esi
    CallAt(c, 0x004B1590, 0x004BEEFC);  // 004BEEF7 call 0x004B1590
    c.esp = c.esp + 0xCu;  // 004BEEFC add esp, 0x0C
    c.edi = 0x1u;  // 004BEEFF mov edi, 0x01
loc_004BEF04:
    Push(c, c.ecx);  // 004BEF04 push ecx
    c.eax = c.esp;  // 004BEF05 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004BEF07 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 004BEF0B mov [eax], esi
    CallAt(c, 0x00146C40, 0x004BEF12);  // 004BEF0D call 0x00146C40
    c.eax = R32(c.eax + 0x8u);  // 004BEF12 mov eax, [eax+0x08]
    c.ecx = 0u;  // 004BEF15 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004BEF17 add esp, 0x04
    c.edx = c.edi - 0x1u;  // 004BEF1A lea edx, [edi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 004BEF1F setl cl
    c.eax = c.ecx;  // 004BEF22 mov eax, ecx
    if (c.eax != 0) {  // 004BEF26 jz 0x004BF024
        Push(c, c.ecx);  // 004BEF2C push ecx
        c.eax = c.esp;  // 004BEF2D mov eax, esp
        W32(c.esp + 0x4Cu, c.esp);  // 004BEF2F mov [esp+0x4C], esp
        W32(c.eax, c.esi);  // 004BEF33 mov [eax], esi
        CallAt(c, 0x00146C40, 0x004BEF3A);  // 004BEF35 call 0x00146C40
        c.ebx = c.eax;  // 004BEF3A mov ebx, eax
        c.ecx = R32(c.ebx + 0x8u);  // 004BEF3C mov ecx, [ebx+0x08]
        c.eax = c.edi - 0x1u;  // 004BEF3F lea eax, [edi-0x01]
        c.esp = c.esp + 0x4u;  // 004BEF42 add esp, 0x04
        if (c.eax >= c.ecx) {  // 004BEF47 jb 0x004BEF55
            c.edx = c.edi + 0x3u;  // 004BEF49 lea edx, [edi+0x03]
            Push(c, c.edx);  // 004BEF4C push edx
            Push(c, c.edi);  // 004BEF4D push edi
            c.ecx = c.ebx;  // 004BEF4E mov ecx, ebx
            CallAt(c, 0x00015A90, 0x004BEF55);  // 004BEF50 call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 004BEF55 mov eax, [ebx]
        c.eax = c.eax + c.ebp;  // 004BEF57 add eax, ebp
        c.eax = R32(c.eax);  // 004BEF59 mov eax, [eax]
        Push(c, c.eax);  // 004BEF5B push eax
        CallAt(c, R32(0x922214u), 0x004BEF62);  // 004BEF5C call [0x00922214]
        c.esp = c.esp + 0x4u;  // 004BEF62 add esp, 0x04
        if (c.eax != 0) {  // 004BEF67 jz 0x004BF01B
            Push(c, c.ecx);  // 004BEF6D push ecx
            c.eax = c.esp;  // 004BEF6E mov eax, esp
            W32(c.esp + 0x4Cu, c.esp);  // 004BEF70 mov [esp+0x4C], esp
            W32(c.eax, c.esi);  // 004BEF74 mov [eax], esi
            CallAt(c, 0x00146C40, 0x004BEF7B);  // 004BEF76 call 0x00146C40
            c.ebx = c.eax;  // 004BEF7B mov ebx, eax
            c.ecx = R32(c.ebx + 0x8u);  // 004BEF7D mov ecx, [ebx+0x08]
            c.eax = c.edi - 0x1u;  // 004BEF80 lea eax, [edi-0x01]
            c.esp = c.esp + 0x4u;  // 004BEF83 add esp, 0x04
            if (c.eax >= c.ecx) {  // 004BEF88 jb 0x004BEF96
                c.ecx = c.edi + 0x3u;  // 004BEF8A lea ecx, [edi+0x03]
                Push(c, c.ecx);  // 004BEF8D push ecx
                Push(c, c.edi);  // 004BEF8E push edi
                c.ecx = c.ebx;  // 004BEF8F mov ecx, ebx
                CallAt(c, 0x00015A90, 0x004BEF96);  // 004BEF91 call 0x00015A90
            }
            c.eax = R32(c.ebx);  // 004BEF96 mov eax, [ebx]
            c.edx = R32(c.eax + c.ebp * 1);  // 004BEF98 mov edx, [eax+ebp*1]
            c.eax = c.eax + c.ebp;  // 004BEF9B add eax, ebp
            Push(c, c.edx);  // 004BEF9D push edx
            CallAt(c, R32(0x92250Cu), 0x004BEFA4);  // 004BEF9E call [0x0092250C]
            c.eax = c.esp;  // 004BEFA4 mov eax, esp
            W32(c.esp + 0x4Cu, c.esp);  // 004BEFA6 mov [esp+0x4C], esp
            W32(c.eax, c.esi);  // 004BEFAA mov [eax], esi
            CallAt(c, 0x00146C40, 0x004BEFB1);  // 004BEFAC call 0x00146C40
            c.ebx = c.eax;  // 004BEFB1 mov ebx, eax
            c.ecx = R32(c.ebx + 0x8u);  // 004BEFB3 mov ecx, [ebx+0x08]
            c.eax = c.edi - 0x1u;  // 004BEFB6 lea eax, [edi-0x01]
            c.esp = c.esp + 0x4u;  // 004BEFB9 add esp, 0x04
            if (c.eax >= c.ecx) {  // 004BEFBE jb 0x004BEFCC
                c.eax = c.edi + 0x3u;  // 004BEFC0 lea eax, [edi+0x03]
                Push(c, c.eax);  // 004BEFC3 push eax
                Push(c, c.edi);  // 004BEFC4 push edi
                c.ecx = c.ebx;  // 004BEFC5 mov ecx, ebx
                CallAt(c, 0x00015A90, 0x004BEFCC);  // 004BEFC7 call 0x00015A90
            }
            c.eax = R32(c.ebx);  // 004BEFCC mov eax, [ebx]
            c.ecx = R32(c.eax + c.ebp * 1);  // 004BEFCE mov ecx, [eax+ebp*1]
            c.eax = c.eax + c.ebp;  // 004BEFD1 add eax, ebp
            Push(c, 0x4C0560CEu);  // 004BEFD3 push 0x4C0560CE
            Push(c, c.ecx);  // 004BEFD8 push ecx
            CallAt(c, R32(0x9221A4u), 0x004BEFDF);  // 004BEFD9 call [0x009221A4]
            c.esp = c.esp + 0x4u;  // 004BEFDF add esp, 0x04
            c.eax = c.esp;  // 004BEFE2 mov eax, esp
            W32(c.esp + 0x4Cu, c.esp);  // 004BEFE4 mov [esp+0x4C], esp
            W32(c.eax, c.esi);  // 004BEFE8 mov [eax], esi
            CallAt(c, 0x00146C40, 0x004BEFEF);  // 004BEFEA call 0x00146C40
            c.ebx = c.eax;  // 004BEFEF mov ebx, eax
            c.ecx = R32(c.ebx + 0x8u);  // 004BEFF1 mov ecx, [ebx+0x08]
            c.eax = c.edi - 0x1u;  // 004BEFF4 lea eax, [edi-0x01]
            c.esp = c.esp + 0x4u;  // 004BEFF7 add esp, 0x04
            if (c.eax >= c.ecx) {  // 004BEFFC jb 0x004BF00A
                c.edx = c.edi + 0x3u;  // 004BEFFE lea edx, [edi+0x03]
                Push(c, c.edx);  // 004BF001 push edx
                Push(c, c.edi);  // 004BF002 push edi
                c.ecx = c.ebx;  // 004BF003 mov ecx, ebx
                CallAt(c, 0x00015A90, 0x004BF00A);  // 004BF005 call 0x00015A90
            }
            c.ebx = R32(c.ebx);  // 004BF00A mov ebx, [ebx]
            c.eax = R32(c.ebx + c.ebp * 1);  // 004BF00C mov eax, [ebx+ebp*1]
            c.ebx = c.ebx + c.ebp;  // 004BF00F add ebx, ebp
            Push(c, c.eax);  // 004BF011 push eax
            CallAt(c, R32(0x922540u), 0x004BF018);  // 004BF012 call [0x00922540]
            c.esp = c.esp + 0x4u;  // 004BF018 add esp, 0x04
        }
        c.edi = c.edi + 1u;  // 004BF01B inc edi
        c.ebp = c.ebp + 0x4u;  // 004BF01C add ebp, 0x04
        goto loc_004BEF04;  // 004BF01F jmp 0x004BEF04
    }
    c.ecx = c.esp + 0x2Cu;  // 004BF024 lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 004BF028 push esi
    Push(c, c.ecx);  // 004BF029 push ecx
    CallAt(c, R32(0x922B20u), 0x004BF030);  // 004BF02A call [0x00922B20]
    c.edx = R32(c.eax);  // 004BF030 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 004BF032 mov ecx, [eax+0x04]
    Push(c, 0x43C80000u);  // 004BF035 push 0x43C80000
    W32(c.esp + 0x20u, c.edx);  // 004BF03A mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 004BF03E mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 004BF041 movss xmm2, dword ptr [esp+0x20]
    Push(c, 0x44480000u);  // 004BF047 push 0x44480000
    W32(c.esp + 0x2Cu, c.edx);  // 004BF04C mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 004BF050 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBE8u));  // 004BF056 addss xmm0, [0x0083EBE8]
    c.eax = c.esp + 0x30u;  // 004BF05E lea eax, [esp+0x30]
    W32(c.esp + 0x28u, c.ecx);  // 004BF062 mov [esp+0x28], ecx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 004BF066 movss xmm1, dword ptr [esp+0x28]
    Push(c, 0x43000000u);  // 004BF06C push 0x43000000
    Push(c, c.eax);  // 004BF071 push eax
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 004BF072 movss [esp+0x38], xmm2
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 004BF078 movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004BF07E movss [esp+0x40], xmm0
    CallAt(c, R32(0x922428u), 0x004BF08A);  // 004BF084 call [0x00922428]
    c.esp = c.esp + 0x14u;  // 004BF08A add esp, 0x14
    c.eax = c.esp;  // 004BF08D mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004BF08F mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 004BF093 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004BF09A);  // 004BF095 call 0x0012CF80
    Push(c, 0x0u);  // 004BF09A push 0x00
    Push(c, c.eax);  // 004BF09C push eax
    Push(c, c.esi);  // 004BF09D push esi
    CallAt(c, R32(0x922548u), 0x004BF0A4);  // 004BF09E call [0x00922548]
    c.esp = c.esp + 0x10u;  // 004BF0A4 add esp, 0x10
    Push(c, 0x7F4E40u);  // 004BF0A7 push 0x7F4E40
    c.ecx = c.esp + 0x4Cu;  // 004BF0AC lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x004BF0B5);  // 004BF0B0 call 0x0011EB50
    Push(c, 0x0u);  // 004BF0B5 push 0x00
    Push(c, 0x0u);  // 004BF0B7 push 0x00
    Push(c, 0x0u);  // 004BF0B9 push 0x00
    c.ecx = c.esp + 0x54u;  // 004BF0BB lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 004BF0BF push ecx
    Push(c, c.esi);  // 004BF0C0 push esi
    W32(c.esp + 0x54u, 0x0u);  // 004BF0C1 mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9221DCu), 0x004BF0CF);  // 004BF0C9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004BF0CF add esp, 0x14
    c.ecx = c.esp + 0x48u;  // 004BF0D2 lea ecx, [esp+0x48]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 004BF0D6 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BF0E3);  // 004BF0DE call 0x0011D640
    c.edx = c.esp + 0x2Cu;  // 004BF0E3 lea edx, [esp+0x2C]
    Push(c, c.esi);  // 004BF0E7 push esi
    Push(c, c.edx);  // 004BF0E8 push edx
    CallAt(c, R32(0x922B20u), 0x004BF0EF);  // 004BF0E9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004BF0EF mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 004BF0F1 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 004BF0F5 mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 004BF0F8 push 0x44834000
    c.ecx = c.esp + 0x2Cu;  // 004BF0FD lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004BF101 push ecx
    W32(c.esp + 0x34u, c.edx);  // 004BF102 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 004BF106 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 004BF109 push 0x40400000
    Push(c, 0x3E800000u);  // 004BF10E push 0x3E800000
    W32(c.esp + 0x40u, c.eax);  // 004BF113 mov [esp+0x40], eax
    CallAt(c, R32(0x922444u), 0x004BF11D);  // 004BF117 call [0x00922444]
    Push(c, 0x461C4000u);  // 004BF11D push 0x461C4000
    Push(c, 0x0u);  // 004BF122 push 0x00
    Push(c, c.esi);  // 004BF124 push esi
    CallAt(c, R32(0x922890u), 0x004BF12B);  // 004BF125 call [0x00922890]
    Push(c, 0xCu);  // 004BF12B push 0x0C
    CallAt(c, R32(0x922928u), 0x004BF133);  // 004BF12D call [0x00922928]
    c.esp = c.esp + 0x28u;  // 004BF133 add esp, 0x28
    if (c.eax != 0) {  // 004BF138 jz 0x004BF14C
        W32(c.eax, 0x7F5BA0u);  // 004BF13A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x13EBC0u);  // 004BF140 mov dword ptr [eax+0x04], 0x13EBC0
        W32(c.eax + 0x8u, c.esi);  // 004BF147 mov [eax+0x08], esi
        goto loc_004BF14E;  // 004BF14A jmp 0x004BF14E
    }
    c.eax = 0u;  // 004BF14C xor eax, eax
loc_004BF14E:
    Push(c, 0x0u);  // 004BF14E push 0x00
    Push(c, c.eax);  // 004BF150 push eax
    Push(c, c.esi);  // 004BF151 push esi
    Push(c, 0x0u);  // 004BF152 push 0x00
    Push(c, 0x0u);  // 004BF154 push 0x00
    Push(c, 0x0u);  // 004BF156 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004BF15E);  // 004BF158 call [0x0092216C]
    c.ecx = R32(c.esp + 0x50u);  // 004BF15E mov ecx, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 004BF162 add esp, 0x18
    c.edi = Pop(c);  // 004BF165 pop edi
    c.esi = Pop(c);  // 004BF166 pop esi
    c.ebp = Pop(c);  // 004BF167 pop ebp
    W32(c.fs_base, c.ecx);  // 004BF168 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004BF16F pop ebx
    c.esp = c.esp + 0x34u;  // 004BF170 add esp, 0x34
    return Ret(c);  // 004BF173 ret
}

// BroLvl_tunisia_CrossroadsIntGoal_WaitTillLoop_4BFE69 (004BFE69): a piece of BroLvl_tunisia_CrossroadsIntGoal (+0x29); the texts targetname, crossroads_intgoal, dkramer_44; calls DynArray_Resize, Scr_WaitTill, ScriptString_FromText, ScriptString_Release; the script interface's 0x922214, 0x922210, 0x9221CC, 0x922618, 0x92268C; a loop
void BroLvl_tunisia_CrossroadsIntGoal_WaitTillLoop_4BFE69(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 004BFE69 lea esp, [esp]
loc_004BFE70:
    c.ebp = R32(0x921D6Cu);  // 004BFE70 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x864u);  // 004BFE76 mov eax, [ebp+0x864]
    c.ebp = c.ebp + 0x85Cu;  // 004BFE7C add ebp, 0x85C
    if (c.esi >= c.eax) {  // 004BFE84 jb 0x004BFE95
        c.eax = c.esi + 0x1u;  // 004BFE86 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 004BFE89 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 004BFE8C push ecx
        Push(c, c.eax);  // 004BFE8D push eax
        c.ecx = c.ebp;  // 004BFE8E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004BFE95);  // 004BFE90 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004BFE95 mov eax, [ebp]
    c.edi = c.esi * 4;  // 004BFE98 lea edi, [esi*4]
    c.edx = R32(c.eax + c.edi * 1);  // 004BFE9F mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004BFEA2 add eax, edi
    Push(c, c.edx);  // 004BFEA4 push edx
    CallAt(c, R32(0x922214u), 0x004BFEAB);  // 004BFEA5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BFEAB add esp, 0x04
    if (c.eax == 0) goto loc_004BFEF2;  // 004BFEB0 jz 0x004BFEF2
    c.ebp = R32(0x921D6Cu);  // 004BFEB2 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x864u);  // 004BFEB8 mov eax, [ebp+0x864]
    c.ebp = c.ebp + 0x85Cu;  // 004BFEBE add ebp, 0x85C
    if (c.esi >= c.eax) {  // 004BFEC6 jb 0x004BFED7
        c.eax = c.esi + 0x1u;  // 004BFEC8 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 004BFECB lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 004BFECE push ecx
        Push(c, c.eax);  // 004BFECF push eax
        c.ecx = c.ebp;  // 004BFED0 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004BFED7);  // 004BFED2 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004BFED7 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 004BFEDA add eax, edi
    c.eax = R32(c.eax);  // 004BFEDC mov eax, [eax]
    Push(c, c.eax);  // 004BFEDE push eax
    CallAt(c, R32(0x922210u), 0x004BFEE5);  // 004BFEDF call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BFEE5 add esp, 0x04
    if (c.eax == 0) goto loc_004BFEF2;  // 004BFEEA jz 0x004BFEF2
    W32(c.esp + 0x10u, c.esi);  // 004BFEEC mov [esp+0x10], esi
    c.ebx = c.esi;  // 004BFEF0 mov ebx, esi
loc_004BFEF2:
    c.esi = c.esi + 1u;  // 004BFEF2 inc esi
    c.eax = 0u;  // 004BFEF3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x5u)) ? 1u : 0u);  // 004BFEF8 setl al
    if (c.eax != 0) goto loc_004BFE70;  // 004BFEFD jnz 0x004BFE70
    c.esi = R32(0x921D6Cu);  // 004BFF03 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x864u);  // 004BFF09 mov eax, [esi+0x864]
    c.esi = c.esi + 0x85Cu;  // 004BFF0F add esi, 0x85C
    ua = c.ebx; ub = c.eax;
    c.edi = 0x32304Cu;  // 004BFF17 mov edi, 0x32304C
    if (ua >= ub) {  // 004BFF1C jb 0x004BFF2D
        c.eax = c.ebx + 0x4u;  // 004BFF1E lea eax, [ebx+0x04]
        Push(c, c.eax);  // 004BFF21 push eax
        c.ecx = c.ebx + 0x1u;  // 004BFF22 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 004BFF25 push ecx
        c.ecx = c.esi;  // 004BFF26 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BFF2D);  // 004BFF28 call 0x00015A90
    }
    c.edx = R32(c.esi);  // 004BFF2D mov edx, [esi]
    c.ecx = c.edx + c.ebx * 4;  // 004BFF2F lea ecx, [edx+ebx*4]
    Push(c, c.edi);  // 004BFF32 push edi
    Push(c, c.ecx);  // 004BFF33 push ecx
    c.ecx = R32(c.ecx);  // 004BFF34 mov ecx, [ecx]
    c.eax = c.esp;  // 004BFF36 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004BFF38 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004BFF3C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BFF43);  // 004BFF3E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004BFF43 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004BFF46 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004BFF4B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004BFF54);  // 004BFF4F call 0x0011EB50
    c.esi = 0u;  // 004BFF54 xor esi, esi
    Push(c, 0x7FDFDCu);  // 004BFF56 push 0x7FDFDC
    c.ecx = c.esp + 0x1Cu;  // 004BFF5B lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.esi);  // 004BFF5F mov [esp+0x34], esi
    CallAt(c, 0x0011EB50, 0x004BFF68);  // 004BFF63 call 0x0011EB50
    Push(c, c.esi);  // 004BFF68 push esi
    Push(c, c.esi);  // 004BFF69 push esi
    c.edx = c.esp + 0x24u;  // 004BFF6A lea edx, [esp+0x24]
    Push(c, c.edx);  // 004BFF6E push edx
    c.eax = c.esp + 0x24u;  // 004BFF6F lea eax, [esp+0x24]
    Push(c, c.eax);  // 004BFF73 push eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 004BFF74 mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221CCu), 0x004BFF7F);  // 004BFF79 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004BFF7F add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 004BFF85 mov [esp+0x14], eax
    if (ua == ub) {  // 004BFF89 jnz 0x004BFF8F
        W32(c.esp + 0x14u, c.esi);  // 004BFF8B mov [esp+0x14], esi
    }
    c.ecx = R32(0x921D6Cu);  // 004BFF8F mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x7F8u);  // 004BFF95 mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0x14u;  // 004BFF9B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004BFF9F push edx
    Push(c, c.eax);  // 004BFFA0 push eax
    CallAt(c, R32(0x922618u), 0x004BFFA7);  // 004BFFA1 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 004BFFA7 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004BFFAA lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 004BFFAE mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x004BFFB8);  // 004BFFB3 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004BFFB8 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004BFFBC mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BFFC9);  // 004BFFC4 call 0x0011D640
    c.edi = 0x8u;  // 004BFFC9 mov edi, 0x08
    c.esi = 0x3u;  // 004BFFCE mov esi, 0x03
loc_004BFFD3:
    c.ebp = R32(0x921D6Cu);  // 004BFFD3 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x864u);  // 004BFFD9 mov eax, [ebp+0x864]
    c.ebp = c.ebp + 0x85Cu;  // 004BFFDF add ebp, 0x85C
    c.ebx = c.esi - 0x1u;  // 004BFFE5 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 004BFFEA jb 0x004BFFF8
        c.eax = c.esi + 0x3u;  // 004BFFEC lea eax, [esi+0x03]
        Push(c, c.eax);  // 004BFFEF push eax
        Push(c, c.esi);  // 004BFFF0 push esi
        c.ecx = c.ebp;  // 004BFFF1 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004BFFF8);  // 004BFFF3 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004BFFF8 mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 004BFFFB mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004BFFFE add eax, edi
    Push(c, c.ecx);  // 004C0000 push ecx
    CallAt(c, R32(0x922214u), 0x004C0007);  // 004C0001 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C0007 add esp, 0x04
    if (c.eax == 0) goto loc_004C0089;  // 004C000C jz 0x004C0089
    c.ebp = R32(0x921D6Cu);  // 004C000E mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x864u);  // 004C0014 mov eax, [ebp+0x864]
    c.ebp = c.ebp + 0x85Cu;  // 004C001A add ebp, 0x85C
    if (c.ebx >= c.eax) {  // 004C0022 jb 0x004C0030
        c.edx = c.esi + 0x3u;  // 004C0024 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004C0027 push edx
        Push(c, c.esi);  // 004C0028 push esi
        c.ecx = c.ebp;  // 004C0029 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004C0030);  // 004C002B call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004C0030 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 004C0033 add eax, edi
    c.eax = R32(c.eax);  // 004C0035 mov eax, [eax]
    Push(c, c.eax);  // 004C0037 push eax
    CallAt(c, R32(0x922210u), 0x004C003E);  // 004C0038 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C003E add esp, 0x04
    if (c.eax == 0) goto loc_004C0089;  // 004C0043 jz 0x004C0089
    c.ebp = R32(0x921D6Cu);  // 004C0045 mov ebp, [0x00921D6C]
    c.eax = R32(c.ebp + 0x864u);  // 004C004B mov eax, [ebp+0x864]
    c.ebp = c.ebp + 0x85Cu;  // 004C0051 add ebp, 0x85C
    if (c.ebx >= c.eax) {  // 004C0059 jb 0x004C0067
        c.eax = c.esi + 0x3u;  // 004C005B lea eax, [esi+0x03]
        Push(c, c.eax);  // 004C005E push eax
        Push(c, c.esi);  // 004C005F push esi
        c.ecx = c.ebp;  // 004C0060 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004C0067);  // 004C0062 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004C0067 mov eax, [ebp]
    c.ecx = R32(0x921D6Cu);  // 004C006A mov ecx, [0x00921D6C]
    c.ecx = R32(c.ecx + 0x7F8u);  // 004C0070 mov ecx, [ecx+0x7F8]
    c.eax = c.eax + c.edi;  // 004C0076 add eax, edi
    c.eax = R32(c.eax);  // 004C0078 mov eax, [eax]
    Push(c, c.ecx);  // 004C007A push ecx
    Push(c, c.eax);  // 004C007B push eax
    CallAt(c, R32(0x92268Cu), 0x004C0082);  // 004C007C call [0x0092268C]
    c.esp = c.esp + 0x8u;  // 004C0082 add esp, 0x08
    W32(c.esp + 0x10u, c.ebx);  // 004C0085 mov [esp+0x10], ebx
loc_004C0089:
    c.esi = c.esi + 1u;  // 004C0089 inc esi
    c.eax = 0u;  // 004C008A xor eax, eax
    c.edi = c.edi + 0x4u;  // 004C008C add edi, 0x04
    c.edx = c.esi - 0x1u;  // 004C008F lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(0x5u)) ? 1u : 0u);  // 004C0095 setl al
    if (c.eax != 0) goto loc_004BFFD3;  // 004C009A jnz 0x004BFFD3
    c.esi = R32(0x921D6Cu);  // 004C00A0 mov esi, [0x00921D6C]
    c.edi = R32(c.esp + 0x10u);  // 004C00A6 mov edi, [esp+0x10]
    c.eax = R32(c.esi + 0x864u);  // 004C00AA mov eax, [esi+0x864]
    c.esi = c.esi + 0x85Cu;  // 004C00B0 add esi, 0x85C
    ua = c.edi; ub = c.eax;
    c.ebx = 0x32304Cu;  // 004C00B8 mov ebx, 0x32304C
    if (ua >= ub) {  // 004C00BD jb 0x004C00CE
        c.ecx = c.edi + 0x4u;  // 004C00BF lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 004C00C2 push ecx
        c.edx = c.edi + 0x1u;  // 004C00C3 lea edx, [edi+0x01]
        Push(c, c.edx);  // 004C00C6 push edx
        c.ecx = c.esi;  // 004C00C7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C00CE);  // 004C00C9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C00CE mov eax, [esi]
    c.ecx = c.eax + c.edi * 4;  // 004C00D0 lea ecx, [eax+edi*4]
    Push(c, c.ebx);  // 004C00D3 push ebx
    Push(c, c.ecx);  // 004C00D4 push ecx
    c.ecx = R32(c.ecx);  // 004C00D5 mov ecx, [ecx]
    c.eax = c.esp;  // 004C00D7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004C00D9 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004C00DD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004C00E4);  // 004C00DF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004C00E4 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004C00E7 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 004C00EC lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C00F5);  // 004C00F0 call 0x0011EB50
    Push(c, 0x7FDFD0u);  // 004C00F5 push 0x7FDFD0
    c.ecx = c.esp + 0x24u;  // 004C00FA lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, 0x2u);  // 004C00FE mov dword ptr [esp+0x34], 0x02
    CallAt(c, 0x0011EB50, 0x004C010B);  // 004C0106 call 0x0011EB50
    Push(c, 0x0u);  // 004C010B push 0x00
    Push(c, 0x0u);  // 004C010D push 0x00
    c.edx = c.esp + 0x2Cu;  // 004C010F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004C0113 push edx
    c.eax = c.esp + 0x2Cu;  // 004C0114 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004C0118 push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 004C0119 mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221CCu), 0x004C0124);  // 004C011E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004C0124 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 004C012A mov [esp+0x10], eax
    if (ua == ub) {  // 004C012E jnz 0x004C0138
        W32(c.esp + 0x10u, 0x0u);  // 004C0130 mov dword ptr [esp+0x10], 0x00
    }
    c.ecx = R32(0x921D6Cu);  // 004C0138 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x7F8u);  // 004C013E mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0x10u;  // 004C0144 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C0148 push edx
    Push(c, c.eax);  // 004C0149 push eax
    CallAt(c, R32(0x922618u), 0x004C0150);  // 004C014A call [0x00922618]
    c.esp = c.esp + 0x8u;  // 004C0150 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004C0153 lea ecx, [esp+0x20]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 004C0157 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x004C0161);  // 004C015C call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 004C0161 lea ecx, [esp+0x24]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004C0165 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C0172);  // 004C016D call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 004C0172 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 004C0176 pop edi
    c.esi = Pop(c);  // 004C0177 pop esi
    c.ebp = Pop(c);  // 004C0178 pop ebp
    W32(c.fs_base, c.ecx);  // 004C0179 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C0180 pop ebx
    c.esp = c.esp + 0x24u;  // 004C0181 add esp, 0x24
    return Ret(c);  // 004C0184 ret
}

// BroLvl_tunisia_Event2PanzerschreckGuys_2_WaitLoop_4C1190 (004C1190): the texts event2_panzerschreck_guy1, event2_panzerschreck_guy2, stopthink, event2_panzerschreck_guy3, done; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_HashName, Scr_WaitFrames, BroLvl_tunisia_Event2DkramerNodes; the script interface's 0x9221C4, 0x922214, 0x922210, 0x922B20, 0x9222CC, 0x9221A4, 0x922928, 0x922168, 0x92218C, 0x9222BC; a loop; an SEH frame
void BroLvl_tunisia_Event2PanzerschreckGuys_2_WaitLoop_4C1190(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004C1190 push 0xFFFFFFFF
    Push(c, 0x344069u);  // 004C1192 push 0x344069
    c.eax = R32(c.fs_base);  // 004C1197 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C119D push eax
    W32(c.fs_base, c.esp);  // 004C119E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004C11A5 sub esp, 0x20
    Push(c, c.esi);  // 004C11A8 push esi
    Push(c, c.edi);  // 004C11A9 push edi
    Push(c, 0x7FD900u);  // 004C11AA push 0x7FD900
    c.ecx = c.esp + 0xCu;  // 004C11AF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C11B8);  // 004C11B3 call 0x0011EB50
    Push(c, 0x0u);  // 004C11B8 push 0x00
    Push(c, 0x0u);  // 004C11BA push 0x00
    Push(c, 0x0u);  // 004C11BC push 0x00
    c.eax = c.esp + 0x14u;  // 004C11BE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004C11C2 push 0xD786B4C
    Push(c, c.eax);  // 004C11C7 push eax
    W32(c.esp + 0x44u, 0x0u);  // 004C11C8 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x004C11D6);  // 004C11D0 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004C11D6 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004C11D9 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004C11DC lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004C11E0 mov esi, eax
    W32(c.esp + 0x30u, c.edi);  // 004C11E2 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004C11EB);  // 004C11E6 call 0x0011D640
    Push(c, c.esi);  // 004C11EB push esi
    CallAt(c, R32(0x922214u), 0x004C11F2);  // 004C11EC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C11F2 add esp, 0x04
    if (c.eax == 0) goto loc_004C1253;  // 004C11F7 jz 0x004C1253
    c.esp = c.esp;  // 004C11F9 lea esp, [esp]
loc_004C1200:
    Push(c, c.esi);  // 004C1200 push esi
    CallAt(c, R32(0x922210u), 0x004C1207);  // 004C1201 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C1207 add esp, 0x04
    if (c.eax == 0) goto loc_004C1253;  // 004C120C jz 0x004C1253
    c.ecx = c.esp + 0x1Cu;  // 004C120E lea ecx, [esp+0x1C]
    Push(c, c.esi);  // 004C1212 push esi
    Push(c, c.ecx);  // 004C1213 push ecx
    CallAt(c, R32(0x922B20u), 0x004C121A);  // 004C1214 call [0x00922B20]
    c.edx = R32(c.eax);  // 004C121A mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 004C121C mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 004C1220 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 004C1223 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004C1227 mov edx, [eax+0x08]
    c.eax = c.esp + 0x18u;  // 004C122A lea eax, [esp+0x18]
    Push(c, c.eax);  // 004C122E push eax
    Push(c, 0x3u);  // 004C122F push 0x03
    W32(c.esp + 0x28u, c.edx);  // 004C1231 mov [esp+0x28], edx
    CallAt(c, R32(0x9222CCu), 0x004C123B);  // 004C1235 call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 004C123B push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C1245);  // 004C1240 call 0x0011E4F0
    Push(c, c.esi);  // 004C1245 push esi
    CallAt(c, R32(0x922214u), 0x004C124C);  // 004C1246 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004C124C add esp, 0x18
    if (c.eax != 0) goto loc_004C1200;  // 004C1251 jnz 0x004C1200
loc_004C1253:
    Push(c, 0x7FD8E4u);  // 004C1253 push 0x7FD8E4
    c.ecx = c.esp + 0xCu;  // 004C1258 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C1261);  // 004C125C call 0x0011EB50
    Push(c, 0x0u);  // 004C1261 push 0x00
    Push(c, 0x0u);  // 004C1263 push 0x00
    Push(c, 0x0u);  // 004C1265 push 0x00
    c.ecx = c.esp + 0x14u;  // 004C1267 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004C126B push 0xD786B4C
    Push(c, c.ecx);  // 004C1270 push ecx
    W32(c.esp + 0x44u, 0x1u);  // 004C1271 mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221C4u), 0x004C127F);  // 004C1279 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C127F add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004C1282 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004C1286 mov esi, eax
    W32(c.esp + 0x30u, c.edi);  // 004C1288 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004C1291);  // 004C128C call 0x0011D640
    Push(c, c.esi);  // 004C1291 push esi
    CallAt(c, R32(0x922214u), 0x004C1298);  // 004C1292 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C1298 add esp, 0x04
    if (c.eax == 0) goto loc_004C12F3;  // 004C129D jz 0x004C12F3
loc_004C12A0:
    Push(c, c.esi);  // 004C12A0 push esi
    CallAt(c, R32(0x922210u), 0x004C12A7);  // 004C12A1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C12A7 add esp, 0x04
    if (c.eax == 0) goto loc_004C12F3;  // 004C12AC jz 0x004C12F3
    c.edx = c.esp + 0x1Cu;  // 004C12AE lea edx, [esp+0x1C]
    Push(c, c.esi);  // 004C12B2 push esi
    Push(c, c.edx);  // 004C12B3 push edx
    CallAt(c, R32(0x922B20u), 0x004C12BA);  // 004C12B4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C12BA mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 004C12BC mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C12C0 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x18u;  // 004C12C3 lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.edx);  // 004C12C7 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 004C12CB mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C12CE push ecx
    Push(c, 0x3u);  // 004C12CF push 0x03
    W32(c.esp + 0x28u, c.eax);  // 004C12D1 mov [esp+0x28], eax
    CallAt(c, R32(0x9222CCu), 0x004C12DB);  // 004C12D5 call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 004C12DB push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C12E5);  // 004C12E0 call 0x0011E4F0
    Push(c, c.esi);  // 004C12E5 push esi
    CallAt(c, R32(0x922214u), 0x004C12EC);  // 004C12E6 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004C12EC add esp, 0x18
    if (c.eax != 0) goto loc_004C12A0;  // 004C12F1 jnz 0x004C12A0
loc_004C12F3:
    c.esi = R32(0x921D6Cu);  // 004C12F3 mov esi, [0x00921D6C]
    c.edx = c.esp + 0x8u;  // 004C12F9 lea edx, [esp+0x08]
    Push(c, 0x7FDFA0u);  // 004C12FD push 0x7FDFA0
    Push(c, c.edx);  // 004C1302 push edx
    c.esi = c.esi + 0x858u;  // 004C1303 add esi, 0x858
    CallAt(c, 0x0011D890, 0x004C130E);  // 004C1309 call 0x0011D890
    c.eax = R32(c.eax);  // 004C130E mov eax, [eax]
    c.esi = R32(c.esi);  // 004C1310 mov esi, [esi]
    Push(c, c.eax);  // 004C1312 push eax
    Push(c, c.esi);  // 004C1313 push esi
    CallAt(c, R32(0x9221A4u), 0x004C131A);  // 004C1314 call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004C131A mov eax, [0x00921D6C]
    c.esi = R32(c.eax + 0x858u);  // 004C131F mov esi, [eax+0x858]
    Push(c, 0xCu);  // 004C1325 push 0x0C
    CallAt(c, R32(0x922928u), 0x004C132D);  // 004C1327 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 004C132D add esp, 0x14
    if (c.eax != 0) {  // 004C1332 jz 0x004C1346
        W32(c.eax, 0x7F5BA0u);  // 004C1334 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B77A0u);  // 004C133A mov dword ptr [eax+0x04], 0x4B77A0
        W32(c.eax + 0x8u, c.esi);  // 004C1341 mov [eax+0x08], esi
        goto loc_004C1348;  // 004C1344 jmp 0x004C1348
    }
    c.eax = 0u;  // 004C1346 xor eax, eax
loc_004C1348:
    Push(c, 0x0u);  // 004C1348 push 0x00
    Push(c, c.eax);  // 004C134A push eax
    Push(c, c.esi);  // 004C134B push esi
    Push(c, 0x0u);  // 004C134C push 0x00
    Push(c, 0x0u);  // 004C134E push 0x00
    Push(c, 0x0u);  // 004C1350 push 0x00
    CallAt(c, R32(0x922168u), 0x004C1358);  // 004C1352 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 004C1358 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x004C1361);  // 004C135B call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 004C1363 jz 0x004C136F
        Push(c, 0x0u);  // 004C1365 push 0x00
        CallAt(c, 0x0011E540, 0x004C136C);  // 004C1367 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 004C136C add esp, 0x04
    }
    Push(c, 0x7FD8C8u);  // 004C136F push 0x7FD8C8
    c.ecx = c.esp + 0xCu;  // 004C1374 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C137D);  // 004C1378 call 0x0011EB50
    Push(c, 0x0u);  // 004C137D push 0x00
    Push(c, 0x0u);  // 004C137F push 0x00
    Push(c, 0x0u);  // 004C1381 push 0x00
    c.ecx = c.esp + 0x14u;  // 004C1383 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004C1387 push 0xD786B4C
    Push(c, c.ecx);  // 004C138C push ecx
    W32(c.esp + 0x44u, 0x2u);  // 004C138D mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x9221C4u), 0x004C139B);  // 004C1395 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C139B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004C139E lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004C13A2 mov esi, eax
    W32(c.esp + 0x30u, c.edi);  // 004C13A4 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004C13AD);  // 004C13A8 call 0x0011D640
    Push(c, c.esi);  // 004C13AD push esi
    CallAt(c, R32(0x922214u), 0x004C13B4);  // 004C13AE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C13B4 add esp, 0x04
    if (c.eax == 0) goto loc_004C1413;  // 004C13B9 jz 0x004C1413
    goto loc_004C13C0;  // 004C13BB jmp 0x004C13C0
loc_004C13C0:
    Push(c, c.esi);  // 004C13C0 push esi
    CallAt(c, R32(0x922210u), 0x004C13C7);  // 004C13C1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C13C7 add esp, 0x04
    if (c.eax == 0) goto loc_004C1413;  // 004C13CC jz 0x004C1413
    c.edx = c.esp + 0x1Cu;  // 004C13CE lea edx, [esp+0x1C]
    Push(c, c.esi);  // 004C13D2 push esi
    Push(c, c.edx);  // 004C13D3 push edx
    CallAt(c, R32(0x922B20u), 0x004C13DA);  // 004C13D4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C13DA mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 004C13DC mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C13E0 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x18u;  // 004C13E3 lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.edx);  // 004C13E7 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 004C13EB mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C13EE push ecx
    Push(c, 0x3u);  // 004C13EF push 0x03
    W32(c.esp + 0x28u, c.eax);  // 004C13F1 mov [esp+0x28], eax
    CallAt(c, R32(0x9222CCu), 0x004C13FB);  // 004C13F5 call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 004C13FB push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C1405);  // 004C1400 call 0x0011E4F0
    Push(c, c.esi);  // 004C1405 push esi
    CallAt(c, R32(0x922214u), 0x004C140C);  // 004C1406 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004C140C add esp, 0x18
    if (c.eax != 0) goto loc_004C13C0;  // 004C1411 jnz 0x004C13C0
loc_004C1413:
    CallAt(c, 0x004B4AA0, 0x004C1418);  // 004C1413 call 0x004B4AA0
    Push(c, 0x83AE34u);  // 004C1418 push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 004C141D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C1426);  // 004C1421 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 004C1426 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004C142A push edx
    Push(c, 0x3u);  // 004C142B push 0x03
    W32(c.esp + 0x38u, 0x3u);  // 004C142D mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9222BCu), 0x004C143B);  // 004C1435 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004C143B add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 004C143E lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.edi);  // 004C1442 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004C144B);  // 004C1446 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004C144B mov eax, [0x00921D6C]
    ua = c.eax;
    c.edi = Pop(c);  // 004C1452 pop edi
    c.esi = Pop(c);  // 004C1453 pop esi
    if (ua != 0) {  // 004C1454 jz 0x004C145B
        c.eax = c.eax + 0x4u;  // 004C1456 add eax, 0x04
        goto loc_004C145D;  // 004C1459 jmp 0x004C145D
    }
    c.eax = 0u;  // 004C145B xor eax, eax
loc_004C145D:
    c.eax = R32(c.eax);  // 004C145D mov eax, [eax]
    Push(c, 0x9718510Au);  // 004C145F push 0x9718510A
    Push(c, c.eax);  // 004C1464 push eax
    CallAt(c, R32(0x9221A4u), 0x004C146B);  // 004C1465 call [0x009221A4]
    c.ecx = R32(c.esp + 0x28u);  // 004C146B mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 004C146F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 004C1476 add esp, 0x34
    return Ret(c);  // 004C1479 ret
}

// BroLvl_tunisia_Event3AlliedCharge_Wait_4C1A10 (004C1A10): the texts event3_alliedcharge_sandvault_, targetname, event3_alliedcharge_destination_, event4_hide_, event4_infantry_destination_; calls ScriptString_FromText, ScriptString_Concat, BroLvl_tunisia_WaitTill_4BED20, ScriptString_Release, BroLvl_tunisia_WaitTill_GetNode_targetname, Scr_Wait, BroLvl_tunisia_Event3TankWait, Scr_WaitTill; the script interface's 0x9221A4; an SEH frame
void BroLvl_tunisia_Event3AlliedCharge_Wait_4C1A10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C1A10 push 0xFFFFFFFF
    Push(c, 0x34413Du);  // 004C1A12 push 0x34413D
    c.eax = R32(c.fs_base);  // 004C1A17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C1A1D push eax
    W32(c.fs_base, c.esp);  // 004C1A1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004C1A25 sub esp, 0x0C
    Push(c, c.ebx);  // 004C1A28 push ebx
    Push(c, c.esi);  // 004C1A29 push esi
    c.ebx = 0u;  // 004C1A2A xor ebx, ebx
    Push(c, 0x7FE1D4u);  // 004C1A2C push 0x7FE1D4
    c.ecx = c.esp + 0xCu;  // 004C1A31 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.ebx);  // 004C1A35 mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x004C1A3E);  // 004C1A39 call 0x0011EB50
    Push(c, c.ecx);  // 004C1A3E push ecx
    W32(c.esp + 0x10u, c.esp);  // 004C1A3F mov [esp+0x10], esp
    c.eax = c.esp;  // 004C1A43 mov eax, esp
    Push(c, c.ecx);  // 004C1A45 push ecx
    c.ecx = c.esp;  // 004C1A46 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004C1A48 mov [esp+0x14], esp
    Push(c, 0x82DDA8u);  // 004C1A4C push 0x82DDA8
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 004C1A51 mov byte ptr [esp+0x28], 0x01
    W32(c.eax, 0xAu);  // 004C1A56 mov dword ptr [eax], 0x0A
    CallAt(c, 0x0011EB50, 0x004C1A61);  // 004C1A5C call 0x0011EB50
    Push(c, c.ecx);  // 004C1A61 push ecx
    c.eax = c.esp;  // 004C1A62 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004C1A64 mov [esp+0x1C], esp
    c.ecx = c.esp + 0x34u;  // 004C1A68 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004C1A6C push ecx
    c.edx = c.esp + 0x18u;  // 004C1A6D lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C1A71 push edx
    Push(c, c.eax);  // 004C1A72 push eax
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 004C1A73 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011E340, 0x004C1A7D);  // 004C1A78 call 0x0011E340
    c.esi = R32(c.esp + 0x3Cu);  // 004C1A7D mov esi, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 004C1A81 add esp, 0x08
    c.eax = c.esp;  // 004C1A84 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004C1A86 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004C1A8A mov [eax], esi
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 004C1A8C mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x004BED20, 0x004C1A96);  // 004C1A91 call 0x004BED20
    c.esp = c.esp + 0x10u;  // 004C1A96 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C1A99 lea ecx, [esp+0x08]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004C1A9D mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x004C1AA6);  // 004C1AA1 call 0x0011D640
    Push(c, 0x7FE1B0u);  // 004C1AA6 push 0x7FE1B0
    c.ecx = c.esp + 0x28u;  // 004C1AAB lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C1AB4);  // 004C1AAF call 0x0011EB50
    Push(c, c.ecx);  // 004C1AB4 push ecx
    c.eax = c.esp;  // 004C1AB5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004C1AB7 mov [esp+0x14], esp
    c.ecx = c.esp + 0x2Cu;  // 004C1ABB lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004C1ABF push ecx
    c.edx = c.esp + 0x2Cu;  // 004C1AC0 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004C1AC4 push edx
    Push(c, c.eax);  // 004C1AC5 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 004C1AC6 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011E340, 0x004C1AD0);  // 004C1ACB call 0x0011E340
    c.esp = c.esp + 0x8u;  // 004C1AD0 add esp, 0x08
    c.eax = c.esp;  // 004C1AD3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004C1AD5 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004C1AD9 mov [eax], esi
    CallAt(c, 0x004B4D30, 0x004C1AE0);  // 004C1ADB call 0x004B4D30
    c.esp = c.esp + 0x8u;  // 004C1AE0 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 004C1AE3 lea ecx, [esp+0x24]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004C1AE7 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x004C1AF0);  // 004C1AEB call 0x0011D640
    Push(c, 0x40000000u);  // 004C1AF0 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004C1AFA);  // 004C1AF5 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004C1AFA mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004C1AFF add esp, 0x04
    if (c.eax != c.ebx) {  // 004C1B04 jz 0x004C1B0B
        c.eax = c.eax + 0x4u;  // 004C1B06 add eax, 0x04
        goto loc_004C1B0D;  // 004C1B09 jmp 0x004C1B0D
    }
    c.eax = 0u;  // 004C1B0B xor eax, eax
loc_004C1B0D:
    c.eax = R32(c.eax);  // 004C1B0D mov eax, [eax]
    Push(c, 0xC27EDF4Cu);  // 004C1B0F push 0xC27EDF4C
    Push(c, c.eax);  // 004C1B14 push eax
    CallAt(c, R32(0x9221A4u), 0x004C1B1B);  // 004C1B15 call [0x009221A4]
    Push(c, 0x40000000u);  // 004C1B1B push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004C1B25);  // 004C1B20 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004C1B25 mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004C1B2A add esp, 0x0C
    if (c.eax != c.ebx) {  // 004C1B2F jz 0x004C1B36
        c.eax = c.eax + 0x4u;  // 004C1B31 add eax, 0x04
        goto loc_004C1B38;  // 004C1B34 jmp 0x004C1B38
    }
    c.eax = 0u;  // 004C1B36 xor eax, eax
loc_004C1B38:
    c.eax = R32(c.eax);  // 004C1B38 mov eax, [eax]
    Push(c, 0x37672F24u);  // 004C1B3A push 0x37672F24
    Push(c, c.eax);  // 004C1B3F push eax
    CallAt(c, R32(0x9221A4u), 0x004C1B46);  // 004C1B40 call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004C1B46 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004C1B4B add esp, 0x08
    if (c.eax != c.ebx) {  // 004C1B50 jz 0x004C1B57
        c.eax = c.eax + 0x4u;  // 004C1B52 add eax, 0x04
        goto loc_004C1B59;  // 004C1B55 jmp 0x004C1B59
    }
    c.eax = 0u;  // 004C1B57 xor eax, eax
loc_004C1B59:
    c.eax = R32(c.eax);  // 004C1B59 mov eax, [eax]
    Push(c, 0x8B47DCE3u);  // 004C1B5B push 0x8B47DCE3
    Push(c, c.eax);  // 004C1B60 push eax
    CallAt(c, R32(0x9221A4u), 0x004C1B67);  // 004C1B61 call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004C1B67 mov eax, [0x00921D6C]
    c.edx = R32(c.eax + 0x900u);  // 004C1B6C mov edx, [eax+0x900]
    c.esp = c.esp + 0x8u;  // 004C1B72 add esp, 0x08
    c.edx = c.edx + 1u;  // 004C1B75 inc edx
    W32(c.eax + 0x900u, c.edx);  // 004C1B76 mov [eax+0x900], edx
    CallAt(c, 0x004BC0C0, 0x004C1B81);  // 004C1B7C call 0x004BC0C0
    c.eax = R32(0x921D6Cu);  // 004C1B81 mov eax, [0x00921D6C]
    if (uint32_t(R8(c.eax + 0x8A0u)) == (c.ebx & 0xFF)) {  // 004C1B8C jnz 0x004C1BA8
        c.eax = R32(c.eax + 0x4u);  // 004C1B8E mov eax, [eax+0x04]
        c.ecx = 0xF8CD4F95u;  // 004C1B91 mov ecx, 0xF8CD4F95
        Push(c, c.ecx);  // 004C1B96 push ecx
        Push(c, c.ecx);  // 004C1B97 push ecx
        c.ecx = c.esp;  // 004C1B98 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 004C1B9A mov [esp+0x2C], esp
        W32(c.ecx, c.eax);  // 004C1B9E mov [ecx], eax
        CallAt(c, 0x0011E570, 0x004C1BA5);  // 004C1BA0 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004C1BA5 add esp, 0x08
    }
    Push(c, 0x7FE1A0u);  // 004C1BA8 push 0x7FE1A0
    c.ecx = c.esp + 0x28u;  // 004C1BAD lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C1BB6);  // 004C1BB1 call 0x0011EB50
    Push(c, c.ecx);  // 004C1BB6 push ecx
    W32(c.esp + 0x14u, c.esp);  // 004C1BB7 mov [esp+0x14], esp
    c.eax = c.esp;  // 004C1BBB mov eax, esp
    Push(c, c.ecx);  // 004C1BBD push ecx
    c.ecx = c.esp;  // 004C1BBE mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004C1BC0 mov [esp+0x18], esp
    Push(c, 0x82DDA8u);  // 004C1BC4 push 0x82DDA8
    W8(c.esp + 0x28u, uint8_t(0x4u));  // 004C1BC9 mov byte ptr [esp+0x28], 0x04
    W32(c.eax, 0xAu);  // 004C1BCE mov dword ptr [eax], 0x0A
    CallAt(c, 0x0011EB50, 0x004C1BD9);  // 004C1BD4 call 0x0011EB50
    Push(c, c.ecx);  // 004C1BD9 push ecx
    c.ecx = c.esp;  // 004C1BDA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004C1BDC mov [esp+0x18], esp
    c.edx = c.esp + 0x34u;  // 004C1BE0 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004C1BE4 push edx
    c.eax = c.esp + 0x34u;  // 004C1BE5 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004C1BE9 push eax
    Push(c, c.ecx);  // 004C1BEA push ecx
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 004C1BEB mov byte ptr [esp+0x34], 0x05
    CallAt(c, 0x0011E340, 0x004C1BF5);  // 004C1BF0 call 0x0011E340
    c.esp = c.esp + 0x8u;  // 004C1BF5 add esp, 0x08
    c.eax = c.esp;  // 004C1BF8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004C1BFA mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004C1BFE mov [eax], esi
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 004C1C00 mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x004BED20, 0x004C1C0A);  // 004C1C05 call 0x004BED20
    c.esp = c.esp + 0x10u;  // 004C1C0A add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 004C1C0D lea ecx, [esp+0x24]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004C1C11 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x004C1C1A);  // 004C1C15 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004C1C1A mov eax, [0x00921D6C]
    if (uint32_t(R8(c.eax + 0x8C4u)) == (c.ebx & 0xFF)) {  // 004C1C25 jnz 0x004C1C41
        c.edx = R32(c.eax + 0x4u);  // 004C1C27 mov edx, [eax+0x04]
        c.ecx = 0xE8D1EA1Cu;  // 004C1C2A mov ecx, 0xE8D1EA1C
        Push(c, c.ecx);  // 004C1C2F push ecx
        Push(c, c.ecx);  // 004C1C30 push ecx
        c.ecx = c.esp;  // 004C1C31 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 004C1C33 mov [esp+0x2C], esp
        W32(c.ecx, c.edx);  // 004C1C37 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x004C1C3E);  // 004C1C39 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004C1C3E add esp, 0x08
    }
    Push(c, 0x7FE180u);  // 004C1C41 push 0x7FE180
    c.ecx = c.esp + 0x28u;  // 004C1C46 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C1C4F);  // 004C1C4A call 0x0011EB50
    Push(c, c.ecx);  // 004C1C4F push ecx
    W32(c.esp + 0x14u, c.esp);  // 004C1C50 mov [esp+0x14], esp
    c.eax = c.esp;  // 004C1C54 mov eax, esp
    Push(c, c.ecx);  // 004C1C56 push ecx
    c.ecx = c.esp;  // 004C1C57 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004C1C59 mov [esp+0x18], esp
    Push(c, 0x82DDA8u);  // 004C1C5D push 0x82DDA8
    W8(c.esp + 0x28u, uint8_t(0x6u));  // 004C1C62 mov byte ptr [esp+0x28], 0x06
    W32(c.eax, 0xAu);  // 004C1C67 mov dword ptr [eax], 0x0A
    CallAt(c, 0x0011EB50, 0x004C1C72);  // 004C1C6D call 0x0011EB50
    Push(c, c.ecx);  // 004C1C72 push ecx
    c.eax = c.esp;  // 004C1C73 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004C1C75 mov [esp+0x18], esp
    c.ecx = c.esp + 0x34u;  // 004C1C79 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004C1C7D push ecx
    c.edx = c.esp + 0x34u;  // 004C1C7E lea edx, [esp+0x34]
    Push(c, c.edx);  // 004C1C82 push edx
    Push(c, c.eax);  // 004C1C83 push eax
    W8(c.esp + 0x34u, uint8_t(0x7u));  // 004C1C84 mov byte ptr [esp+0x34], 0x07
    CallAt(c, 0x0011E340, 0x004C1C8E);  // 004C1C89 call 0x0011E340
    c.esp = c.esp + 0x8u;  // 004C1C8E add esp, 0x08
    c.eax = c.esp;  // 004C1C91 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004C1C93 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004C1C97 mov [eax], esi
    W8(c.esp + 0x2Cu, uint8_t(0x6u));  // 004C1C99 mov byte ptr [esp+0x2C], 0x06
    CallAt(c, 0x004BED20, 0x004C1CA3);  // 004C1C9E call 0x004BED20
    c.esp = c.esp + 0x10u;  // 004C1CA3 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 004C1CA6 lea ecx, [esp+0x24]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004C1CAA mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x004C1CB3);  // 004C1CAE call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 004C1CB3 lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004C1CB7 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C1CC4);  // 004C1CBF call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C1CC4 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 004C1CC8 pop esi
    W32(c.fs_base, c.ecx);  // 004C1CC9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C1CD0 pop ebx
    c.esp = c.esp + 0x18u;  // 004C1CD1 add esp, 0x18
    return Ret(c);  // 004C1CD4 ret
}

// BroLvl_tunisia_WaitLoop_4C3DD0 (004C3DD0): a piece of FUN_004c3d20 (+0xB0); the texts event7_flak1burst, event7_flak2burst, event7_flak3burst, event7_flak3; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, PtrVector_Assign_PROLOGUE_45C270, DynArray_Resize, Scr_Wait; the script interface's 0x922188, 0x9221C4, 0x92222C, 0x9221A4, 0x922B20, 0x922928, 0x92216C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitLoop_4C3DD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004C3DD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004C3DD6 push 0xFFFFFFFF
    Push(c, 0x344443u);  // 004C3DD8 push 0x344443
    Push(c, c.eax);  // 004C3DDD push eax
    c.eax = R32(0x921D6Cu);  // 004C3DDE mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004C3DE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 004C3DEA sub esp, 0x4C
    Push(c, c.ebx);  // 004C3DED push ebx
    Push(c, c.ebp);  // 004C3DEE push ebp
    Push(c, c.esi);  // 004C3DEF push esi
    Push(c, c.edi);  // 004C3DF0 push edi
    c.edi = 0u;  // 004C3DF1 xor edi, edi
    if (c.eax != c.edi) {  // 004C3DF5 jz 0x004C3DFC
        c.eax = c.eax + 0x4u;  // 004C3DF7 add eax, 0x04
        goto loc_004C3DFE;  // 004C3DFA jmp 0x004C3DFE
    }
    c.eax = 0u;  // 004C3DFC xor eax, eax
loc_004C3DFE:
    c.eax = R32(c.eax);  // 004C3DFE mov eax, [eax]
    Push(c, 0x98977C12u);  // 004C3E00 push 0x98977C12
    Push(c, c.eax);  // 004C3E05 push eax
    CallAt(c, R32(0x922188u), 0x004C3E0C);  // 004C3E06 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004C3E0C add esp, 0x08
    W32(c.esp + 0x2Cu, c.edi);  // 004C3E0F mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 004C3E13 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 004C3E17 mov [esp+0x34], edi
    Push(c, 0x7FE698u);  // 004C3E1B push 0x7FE698
    c.ecx = c.esp + 0x14u;  // 004C3E20 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 004C3E24 mov [esp+0x68], edi
    CallAt(c, 0x0011EB50, 0x004C3E2D);  // 004C3E28 call 0x0011EB50
    Push(c, c.edi);  // 004C3E2D push edi
    c.ecx = c.esp + 0x30u;  // 004C3E2E lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004C3E32 push ecx
    c.eax = 0x2D36ED4Eu;  // 004C3E33 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004C3E38 push eax
    c.edx = c.esp + 0x1Cu;  // 004C3E39 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004C3E3D push edx
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 004C3E3E mov byte ptr [esp+0x74], 0x01
    CallAt(c, 0x0011F5D0, 0x004C3E48);  // 004C3E43 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C3E48 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004C3E4B lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 004C3E4F mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x004C3E59);  // 004C3E54 call 0x0011D640
    W32(c.esp + 0x38u, c.edi);  // 004C3E59 mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 004C3E5D mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 004C3E61 mov [esp+0x40], edi
    Push(c, 0x7FE684u);  // 004C3E65 push 0x7FE684
    c.ecx = c.esp + 0x14u;  // 004C3E6A lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 004C3E6E mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011EB50, 0x004C3E78);  // 004C3E73 call 0x0011EB50
    Push(c, c.edi);  // 004C3E78 push edi
    c.ecx = c.esp + 0x3Cu;  // 004C3E79 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004C3E7D push ecx
    c.eax = 0x2D36ED4Eu;  // 004C3E7E mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004C3E83 push eax
    c.edx = c.esp + 0x1Cu;  // 004C3E84 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004C3E88 push edx
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 004C3E89 mov byte ptr [esp+0x74], 0x03
    CallAt(c, 0x0011F5D0, 0x004C3E93);  // 004C3E8E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C3E93 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004C3E96 lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 004C3E9A mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011D640, 0x004C3EA4);  // 004C3E9F call 0x0011D640
    W32(c.esp + 0x44u, c.edi);  // 004C3EA4 mov [esp+0x44], edi
    W32(c.esp + 0x48u, c.edi);  // 004C3EA8 mov [esp+0x48], edi
    W32(c.esp + 0x4Cu, c.edi);  // 004C3EAC mov [esp+0x4C], edi
    Push(c, 0x7FE670u);  // 004C3EB0 push 0x7FE670
    c.ecx = c.esp + 0x14u;  // 004C3EB5 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 004C3EB9 mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011EB50, 0x004C3EC3);  // 004C3EBE call 0x0011EB50
    Push(c, c.edi);  // 004C3EC3 push edi
    c.ecx = c.esp + 0x48u;  // 004C3EC4 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 004C3EC8 push ecx
    c.eax = 0x2D36ED4Eu;  // 004C3EC9 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004C3ECE push eax
    c.edx = c.esp + 0x1Cu;  // 004C3ECF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004C3ED3 push edx
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 004C3ED4 mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011F5D0, 0x004C3EDE);  // 004C3ED9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C3EDE add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004C3EE1 lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 004C3EE5 mov byte ptr [esp+0x64], 0x04
    CallAt(c, 0x0011D640, 0x004C3EEF);  // 004C3EEA call 0x0011D640
    Push(c, 0x7FE660u);  // 004C3EEF push 0x7FE660
    c.ecx = c.esp + 0x14u;  // 004C3EF4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C3EFD);  // 004C3EF8 call 0x0011EB50
    Push(c, 0x1u);  // 004C3EFD push 0x01
    Push(c, c.edi);  // 004C3EFF push edi
    Push(c, c.edi);  // 004C3F00 push edi
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 004C3F01 mov byte ptr [esp+0x70], 0x06
    Push(c, 0xD786B4Cu);  // 004C3F06 push 0xD786B4C
    c.eax = c.esp + 0x20u;  // 004C3F0B lea eax, [esp+0x20]
    Push(c, c.eax);  // 004C3F0F push eax
    CallAt(c, R32(0x9221C4u), 0x004C3F16);  // 004C3F10 call [0x009221C4]
    c.ebx = c.eax;  // 004C3F16 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 004C3F18 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C3F1B lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebx);  // 004C3F1F mov [esp+0x1C], ebx
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 004C3F23 mov byte ptr [esp+0x64], 0x04
    CallAt(c, 0x0011D640, 0x004C3F2D);  // 004C3F28 call 0x0011D640
    W32(c.esp + 0x20u, c.edi);  // 004C3F2D mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 004C3F31 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 004C3F35 mov [esp+0x28], edi
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 004C3F39 mov byte ptr [esp+0x64], 0x07
    c.edi = c.edi;  // 004C3F3E mov edi, edi
loc_004C3F40:
    Push(c, 0x4u);  // 004C3F40 push 0x04
    CallAt(c, R32(0x92222Cu), 0x004C3F48);  // 004C3F42 call [0x0092222C]
    c.esi = c.eax;  // 004C3F48 mov esi, eax
    Push(c, 0x3u);  // 004C3F4A push 0x03
    c.esi = c.esi + 0x2u;  // 004C3F4C add esi, 0x02
    CallAt(c, R32(0x92222Cu), 0x004C3F55);  // 004C3F4F call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 004C3F55 add esp, 0x08
    c.eax = c.eax + 1u;  // 004C3F58 inc eax
    if (c.eax == 0x1u) {  // 004C3F5C jnz 0x004C3F73
        c.ecx = c.esp + 0x2Cu;  // 004C3F5E lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 004C3F62 push ecx
        c.ecx = c.esp + 0x24u;  // 004C3F63 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C270, 0x004C3F6C);  // 004C3F67 call 0x0045C270
        Push(c, 0xED15DCC0u);  // 004C3F6C push 0xED15DCC0
        goto loc_004C3F9C;  // 004C3F71 jmp 0x004C3F9C
    }
    ua = c.eax; ub = 0x2u;
    c.ecx = c.esp + 0x20u;  // 004C3F76 lea ecx, [esp+0x20]
    if (ua == ub) {  // 004C3F7A jnz 0x004C3F8D
        c.edx = c.esp + 0x38u;  // 004C3F7C lea edx, [esp+0x38]
        Push(c, c.edx);  // 004C3F80 push edx
        CallAt(c, 0x0045C270, 0x004C3F86);  // 004C3F81 call 0x0045C270
        Push(c, 0xED15DCC0u);  // 004C3F86 push 0xED15DCC0
        goto loc_004C3F9C;  // 004C3F8B jmp 0x004C3F9C
    }
    c.eax = c.esp + 0x44u;  // 004C3F8D lea eax, [esp+0x44]
    Push(c, c.eax);  // 004C3F91 push eax
    CallAt(c, 0x0045C270, 0x004C3F97);  // 004C3F92 call 0x0045C270
    Push(c, 0xFCAAC042u);  // 004C3F97 push 0xFCAAC042
loc_004C3F9C:
    Push(c, c.ebx);  // 004C3F9C push ebx
    CallAt(c, R32(0x9221A4u), 0x004C3FA3);  // 004C3F9D call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004C3FA3 add esp, 0x08
    if (int32_t(c.esi) <= int32_t(c.edi)) goto loc_004C408B;  // 004C3FA8 jle 0x004C408B
    W32(c.esp + 0x14u, c.esi);  // 004C3FAE mov [esp+0x14], esi
    goto loc_004C3FC0;  // 004C3FB2 jmp 0x004C3FC0
loc_004C3FB4:
    c.edi = 0u;  // 004C3FB4 xor edi, edi
    goto loc_004C3FC0;  // 004C3FB6 jmp 0x004C3FC0
loc_004C3FC0:
    c.ebx = R32(c.esp + 0x28u);  // 004C3FC0 mov ebx, [esp+0x28]
    Push(c, c.ebx);  // 004C3FC4 push ebx
    CallAt(c, R32(0x92222Cu), 0x004C3FCB);  // 004C3FC5 call [0x0092222C]
    Push(c, 0x6u);  // 004C3FCB push 0x06
    c.esi = c.eax;  // 004C3FCD mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x004C3FD5);  // 004C3FCF call [0x0092222C]
    c.eax = c.eax + 0x14u;  // 004C3FD5 add eax, 0x14
    W32(c.esp + 0x20u, c.eax);  // 004C3FD8 mov [esp+0x20], eax
    c.eax = R32(0x921D6Cu);  // 004C3FDC mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004C3FE1 add esp, 0x08
    if (c.eax != c.edi) {  // 004C3FE6 jz 0x004C3FF1
        c.eax = c.eax + 0x4u;  // 004C3FE8 add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 004C3FEB mov [esp+0x10], eax
        goto loc_004C3FF5;  // 004C3FEF jmp 0x004C3FF5
    }
    W32(c.esp + 0x10u, c.edi);  // 004C3FF1 mov [esp+0x10], edi
loc_004C3FF5:
    if (c.esi >= c.ebx) {  // 004C3FF7 jb 0x004C400A
        c.edx = c.esi + 0x4u;  // 004C3FF9 lea edx, [esi+0x04]
        Push(c, c.edx);  // 004C3FFC push edx
        c.eax = c.esi + 0x1u;  // 004C3FFD lea eax, [esi+0x01]
        Push(c, c.eax);  // 004C4000 push eax
        c.ecx = c.esp + 0x28u;  // 004C4001 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x004C400A);  // 004C4005 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x20u);  // 004C400A mov ecx, [esp+0x20]
    c.edx = R32(c.ecx + c.esi * 4);  // 004C400E mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 004C4011 lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 004C4014 push edx
    c.eax = c.esp + 0x54u;  // 004C4015 lea eax, [esp+0x54]
    Push(c, c.eax);  // 004C4019 push eax
    CallAt(c, R32(0x922B20u), 0x004C4020);  // 004C401A call [0x00922B20]
    c.ecx = R32(c.esp + 0x18u);  // 004C4020 mov ecx, [esp+0x18]
    c.edi = R32(c.eax);  // 004C4024 mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 004C4026 mov ebp, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 004C4029 mov ebx, [eax+0x08]
    c.esi = R32(c.ecx);  // 004C402C mov esi, [ecx]
    Push(c, 0x1Cu);  // 004C402E push 0x1C
    CallAt(c, R32(0x922928u), 0x004C4036);  // 004C4030 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004C4036 add esp, 0x0C
    if (c.eax != 0) {  // 004C403B jz 0x004C4061
        c.ecx = R32(c.esp + 0x18u);  // 004C403D mov ecx, [esp+0x18]
        c.edx = c.eax + 0xCu;  // 004C4041 lea edx, [eax+0x0C]
        W32(c.eax, 0x7F4B84u);  // 004C4044 mov dword ptr [eax], 0x7F4B84
        W32(c.eax + 0x4u, 0x4B7DB0u);  // 004C404A mov dword ptr [eax+0x04], 0x4B7DB0
        W32(c.eax + 0x8u, c.esi);  // 004C4051 mov [eax+0x08], esi
        W32(c.edx, c.edi);  // 004C4054 mov [edx], edi
        W32(c.edx + 0x4u, c.ebp);  // 004C4056 mov [edx+0x04], ebp
        W32(c.edx + 0x8u, c.ebx);  // 004C4059 mov [edx+0x08], ebx
        W32(c.eax + 0x18u, c.ecx);  // 004C405C mov [eax+0x18], ecx
        goto loc_004C4063;  // 004C405F jmp 0x004C4063
    }
    c.eax = 0u;  // 004C4061 xor eax, eax
loc_004C4063:
    Push(c, 0x0u);  // 004C4063 push 0x00
    Push(c, c.eax);  // 004C4065 push eax
    Push(c, c.esi);  // 004C4066 push esi
    Push(c, 0x0u);  // 004C4067 push 0x00
    Push(c, 0x0u);  // 004C4069 push 0x00
    Push(c, 0x0u);  // 004C406B push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C4073);  // 004C406D call [0x0092216C]
    c.eax = R32(c.esp + 0x2Cu);  // 004C4073 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 004C4077 add esp, 0x18
    c.eax = c.eax - 1u;  // 004C407A dec eax
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 004C407B mov [esp+0x14], eax
    if (ua != 0) goto loc_004C3FB4;  // 004C407F jnz 0x004C3FB4
    c.ebx = R32(c.esp + 0x1Cu);  // 004C4085 mov ebx, [esp+0x1C]
    c.edi = 0u;  // 004C4089 xor edi, edi
loc_004C408B:
    Push(c, 0x15u);  // 004C408B push 0x15
    CallAt(c, R32(0x92222Cu), 0x004C4093);  // 004C408D call [0x0092222C]
    c.eax = c.eax + 0xAu;  // 004C4093 add eax, 0x0A
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004C4096 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 004C409A movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x004C40A4);  // 004C409F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C40A4 add esp, 0x04
    goto loc_004C3F40;  // 004C40A7 jmp 0x004C3F40
}

// BroLvl_tunisia_RunOnLoop_4C5D40 (004C5D40): calls BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, ScrField_script_team_IsDefined, ScrField_script_team, ScriptString_EqualsString, ScrField_hefb05f93_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922B90, 0x922B94, 0x922214, 0x922B20, 0x922428; a loop
void BroLvl_tunisia_RunOnLoop_4C5D40(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 004C5D40 sub esp, 0x2C
    c.eax = R32(0x922EC0u);  // 004C5D43 mov eax, [0x00922EC0]
    Push(c, c.ebx);  // 004C5D48 push ebx
    Push(c, c.ebp);  // 004C5D49 push ebp
    Push(c, c.esi);  // 004C5D4A push esi
    Push(c, c.edi);  // 004C5D4B push edi
    c.edi = R32(c.esp + 0x40u);  // 004C5D4C mov edi, [esp+0x40]
    Push(c, c.edi);  // 004C5D50 push edi
    W32(c.esp + 0x18u, c.eax);  // 004C5D51 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, 0x0u);  // 004C5D55 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922B90u), 0x004C5D63);  // 004C5D5D call [0x00922B90]
    c.eax = c.eax + 0x61A8u;  // 004C5D63 add eax, 0x61A8
    Push(c, c.eax);  // 004C5D68 push eax
    Push(c, c.edi);  // 004C5D69 push edi
    CallAt(c, R32(0x922B94u), 0x004C5D70);  // 004C5D6A call [0x00922B94]
    Push(c, c.edi);  // 004C5D70 push edi
    CallAt(c, R32(0x922B90u), 0x004C5D77);  // 004C5D71 call [0x00922B90]
    Push(c, c.edi);  // 004C5D77 push edi
    c.ebx = c.eax;  // 004C5D78 mov ebx, eax
    CallAt(c, R32(0x922B90u), 0x004C5D80);  // 004C5D7A call [0x00922B90]
    c.ecx = 0u;  // 004C5D80 xor ecx, ecx
    c.esp = c.esp + 0x14u;  // 004C5D82 add esp, 0x14
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004C5D87 setnle cl
    c.eax = c.ecx;  // 004C5D8A mov eax, ecx
    if (c.eax == 0) goto loc_004C5F3D;  // 004C5D8E jz 0x004C5F3D
    c.ebp = 0xCE270885u;  // 004C5D94 mov ebp, 0xCE270885
    c.esp = c.esp;  // 004C5D99 lea esp, [esp]
loc_004C5DA0:
    c.edx = c.esp + 0x18u;  // 004C5DA0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C5DA4 push edx
    c.eax = c.esp + 0x18u;  // 004C5DA5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004C5DA9 push eax
    Push(c, c.ebp);  // 004C5DAA push ebp
    Push(c, c.ecx);  // 004C5DAB push ecx
    c.eax = c.esp;  // 004C5DAC mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004C5DAE mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 004C5DB2 mov [eax], edi
    CallAt(c, 0x0045CF40, 0x004C5DB9);  // 004C5DB4 call 0x0045CF40
    c.esi = R32(c.esp + 0x28u);  // 004C5DB9 mov esi, [esp+0x28]
    Push(c, c.esi);  // 004C5DBD push esi
    CallAt(c, R32(0x922214u), 0x004C5DC4);  // 004C5DBE call [0x00922214]
    c.esp = c.esp + 0x14u;  // 004C5DC4 add esp, 0x14
    if (c.eax == 0) goto loc_004C5F1A;  // 004C5DC9 jz 0x004C5F1A
    if (c.esi == c.edi) {  // 004C5DD1 jnz 0x004C5DE3
        Push(c, c.ebx);  // 004C5DD3 push ebx
        Push(c, c.edi);  // 004C5DD4 push edi
        CallAt(c, R32(0x922B94u), 0x004C5DDB);  // 004C5DD5 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 004C5DDB add esp, 0x08
        goto loc_004C5F1A;  // 004C5DDE jmp 0x004C5F1A
    }
    Push(c, c.ecx);  // 004C5DE3 push ecx
    c.eax = c.esp;  // 004C5DE4 mov eax, esp
    c.ecx = c.esp + 0x15u;  // 004C5DE6 lea ecx, [esp+0x15]
    W32(c.esp + 0x24u, c.esp);  // 004C5DEA mov [esp+0x24], esp
    Push(c, c.ecx);  // 004C5DEE push ecx
    W32(c.eax, c.esi);  // 004C5DEF mov [eax], esi
    CallAt(c, 0x001925E0, 0x004C5DF6);  // 004C5DF1 call 0x001925E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004C5DF6 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004C5DF8 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_004C5E5B;  // 004C5DFD jz 0x004C5E5B
    Push(c, c.ecx);  // 004C5DFF push ecx
    c.eax = c.esp;  // 004C5E00 mov eax, esp
    c.edx = c.esp + 0x16u;  // 004C5E02 lea edx, [esp+0x16]
    W32(c.esp + 0x24u, c.esp);  // 004C5E06 mov [esp+0x24], esp
    Push(c, c.edx);  // 004C5E0A push edx
    W32(c.eax, c.edi);  // 004C5E0B mov [eax], edi
    CallAt(c, 0x001925E0, 0x004C5E12);  // 004C5E0D call 0x001925E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004C5E12 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004C5E14 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_004C5E5B;  // 004C5E19 jz 0x004C5E5B
    Push(c, c.ecx);  // 004C5E1B push ecx
    c.eax = c.esp;  // 004C5E1C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004C5E1E mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 004C5E22 mov [eax], edi
    CallAt(c, 0x001925B0, 0x004C5E29);  // 004C5E24 call 0x001925B0
    c.esp = c.esp + 0x4u;  // 004C5E29 add esp, 0x04
    Push(c, c.eax);  // 004C5E2C push eax
    Push(c, c.ecx);  // 004C5E2D push ecx
    c.eax = c.esp;  // 004C5E2E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004C5E30 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004C5E34 mov [eax], esi
    CallAt(c, 0x001925B0, 0x004C5E3B);  // 004C5E36 call 0x001925B0
    c.esp = c.esp + 0x4u;  // 004C5E3B add esp, 0x04
    Push(c, c.eax);  // 004C5E3E push eax
    CallAt(c, 0x0011D820, 0x004C5E44);  // 004C5E3F call 0x0011D820
    c.esp = c.esp + 0x8u;  // 004C5E44 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004C5E5B;  // 004C5E49 jz 0x004C5E5B
    Push(c, c.ebx);  // 004C5E4B push ebx
    Push(c, c.edi);  // 004C5E4C push edi
    CallAt(c, R32(0x922B94u), 0x004C5E53);  // 004C5E4D call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 004C5E53 add esp, 0x08
    goto loc_004C5F1A;  // 004C5E56 jmp 0x004C5F1A
loc_004C5E5B:
    c.eax = R32(0x921D6Cu);  // 004C5E5B mov eax, [0x00921D6C]
    if (c.esi == R32(c.eax + 0x6ECu)) {  // 004C5E66 jnz 0x004C5E83
        c.ebx = c.ebx - R32(c.esp + 0x14u);  // 004C5E68 sub ebx, [esp+0x14]
        Push(c, c.ebx);  // 004C5E6C push ebx
        Push(c, c.edi);  // 004C5E6D push edi
        CallAt(c, R32(0x922B94u), 0x004C5E74);  // 004C5E6E call [0x00922B94]
        Push(c, c.edi);  // 004C5E74 push edi
        CallAt(c, R32(0x922B90u), 0x004C5E7B);  // 004C5E75 call [0x00922B90]
        c.esp = c.esp + 0xCu;  // 004C5E7B add esp, 0x0C
        goto loc_004C5F18;  // 004C5E7E jmp 0x004C5F18
    }
    Push(c, c.ecx);  // 004C5E83 push ecx
    c.eax = c.esp;  // 004C5E84 mov eax, esp
    c.esi = c.esp + 0x17u;  // 004C5E86 lea esi, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 004C5E8A mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 004C5E8E mov [eax], edi
    CallAt(c, 0x004BAC20, 0x004C5E95);  // 004C5E90 call 0x004BAC20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004C5E95 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004C5E97 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 004C5E9C jz 0x004C5F0E
        Push(c, c.edi);  // 004C5E9E push edi
        CallAt(c, 0x0011DB20, 0x004C5EA4);  // 004C5E9F call 0x0011DB20
        c.esi = c.eax;  // 004C5EA4 mov esi, eax
        c.esp = c.esp + 0x4u;  // 004C5EA6 add esp, 0x04
        if (c.esi == 0) {  // 004C5EAB jnz 0x004C5EB2
            c.esi = 0x922E94u;  // 004C5EAD mov esi, 0x922E94
        }
        Push(c, 0xEFB05F93u);  // 004C5EB2 push 0xEFB05F93
        c.ecx = c.esi;  // 004C5EB7 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x004C5EBE);  // 004C5EB9 call 0x0011DB70
        if (c.eax == 0) {  // 004C5EC0 jnz 0x004C5EE1
            LoadSS(c, 0, R32(0x922EACu));  // 004C5EC2 movss xmm0, dword ptr [0x00922EAC]
            W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004C5ECA movss [esp+0x1C], xmm0
            c.ecx = R32(c.esp + 0x1Cu);  // 004C5ED0 mov ecx, [esp+0x1C]
            Push(c, c.ecx);  // 004C5ED4 push ecx
            Push(c, 0xEFB05F93u);  // 004C5ED5 push 0xEFB05F93
            c.ecx = c.esi;  // 004C5EDA mov ecx, esi
            CallAt(c, 0x0011EA10, 0x004C5EE1);  // 004C5EDC call 0x0011EA10
        }
        LoadSS(c, 0, R32(0x83EB20u));  // 004C5EE1 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x14u)));  // 004C5EE9 cvtsi2ss xmm1, [esp+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);  // 004C5EEF subss xmm0, [eax]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 004C5EF3 mulss xmm0, xmm1
        c.xmm[1].f[0] = float(int32_t(c.ebx));  // 004C5EF7 cvtsi2ss xmm1, ebx
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 004C5EFB subss xmm1, xmm0
        c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 004C5EFF cvttss2si edx, xmm1
        Push(c, c.edx);  // 004C5F03 push edx
        Push(c, c.edi);  // 004C5F04 push edi
        CallAt(c, R32(0x922B94u), 0x004C5F0B);  // 004C5F05 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 004C5F0B add esp, 0x08
    }
    Push(c, c.edi);  // 004C5F0E push edi
    CallAt(c, R32(0x922B90u), 0x004C5F15);  // 004C5F0F call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004C5F15 add esp, 0x04
loc_004C5F18:
    c.ebx = c.eax;  // 004C5F18 mov ebx, eax
loc_004C5F1A:
    Push(c, c.edi);  // 004C5F1A push edi
    CallAt(c, R32(0x922B90u), 0x004C5F21);  // 004C5F1B call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004C5F21 add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x61A8u)) goto loc_004C5F3D;  // 004C5F29 jl 0x004C5F3D
    Push(c, c.edi);  // 004C5F2B push edi
    CallAt(c, R32(0x922B90u), 0x004C5F32);  // 004C5F2C call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004C5F32 add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_004C5DA0;  // 004C5F37 jnle 0x004C5DA0
loc_004C5F3D:
    c.eax = c.esp + 0x30u;  // 004C5F3D lea eax, [esp+0x30]
    Push(c, c.edi);  // 004C5F41 push edi
    Push(c, c.eax);  // 004C5F42 push eax
    CallAt(c, R32(0x922B20u), 0x004C5F49);  // 004C5F43 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C5F49 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004C5F4B mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C5F4F mov edx, [eax+0x04]
    Push(c, 0x46E29000u);  // 004C5F52 push 0x46E29000
    Push(c, 0x46EA6000u);  // 004C5F57 push 0x46EA6000
    W32(c.esp + 0x38u, c.edx);  // 004C5F5C mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 004C5F60 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 004C5F63 lea ecx, [esp+0x34]
    Push(c, 0x40000000u);  // 004C5F67 push 0x40000000
    Push(c, c.ecx);  // 004C5F6C push ecx
    W32(c.esp + 0x44u, c.eax);  // 004C5F6D mov [esp+0x44], eax
    CallAt(c, R32(0x922428u), 0x004C5F77);  // 004C5F71 call [0x00922428]
    c.esp = c.esp + 0x18u;  // 004C5F77 add esp, 0x18
    c.edi = Pop(c);  // 004C5F7A pop edi
    c.esi = Pop(c);  // 004C5F7B pop esi
    c.ebp = Pop(c);  // 004C5F7C pop ebp
    c.ebx = Pop(c);  // 004C5F7D pop ebx
    c.esp = c.esp + 0x2Cu;  // 004C5F7E add esp, 0x2C
    return Ret(c);  // 004C5F81 ret
}

// BroLvl_tunisia_SetupCrossroadsStart_WaitLoop_4CA12B (004CA12B): a piece of BroLvl_tunisia_SetupCrossroadsStart (+0x42B); the texts targetname, dkramer_73, stopthink; calls DynArray_Resize, Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_HashName, BroLvl_tunisia_Event2NoBacktrackOff_4C89C0, Scr_WaitFrames; the script interface's 0x922214, 0x922210, 0x922B20, 0x9222CC, 0x9221D0, 0x92297C, 0x9221A4, 0x922928, 0x92216C; a loop
void BroLvl_tunisia_SetupCrossroadsStart_WaitLoop_4CA12B(X86Context& c) {
    goto loc_004CA130;  // 004CA12B jmp 0x004CA130
loc_004CA130:
    c.esi = R32(0x921D6Cu);  // 004CA130 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004CA136 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004CA13C add esi, 0x84C
    if (c.eax <= c.ebx) {  // 004CA144 jnbe 0x004CA151
        Push(c, 0x5u);  // 004CA146 push 0x05
        Push(c, 0x2u);  // 004CA148 push 0x02
        c.ecx = c.esi;  // 004CA14A mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CA151);  // 004CA14C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004CA151 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 004CA153 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004CA156 add eax, 0x04
    Push(c, c.edx);  // 004CA159 push edx
    CallAt(c, R32(0x922214u), 0x004CA160);  // 004CA15A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CA160 add esp, 0x04
    if (c.eax == 0) goto loc_004CA208;  // 004CA165 jz 0x004CA208
    c.esi = R32(0x921D6Cu);  // 004CA16B mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004CA171 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004CA177 add esi, 0x84C
    if (c.eax <= c.ebx) {  // 004CA17F jnbe 0x004CA18C
        Push(c, 0x5u);  // 004CA181 push 0x05
        Push(c, 0x2u);  // 004CA183 push 0x02
        c.ecx = c.esi;  // 004CA185 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CA18C);  // 004CA187 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004CA18C mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004CA18E add eax, 0x04
    c.eax = R32(c.eax);  // 004CA191 mov eax, [eax]
    Push(c, c.eax);  // 004CA193 push eax
    CallAt(c, R32(0x922210u), 0x004CA19A);  // 004CA194 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CA19A add esp, 0x04
    if (c.eax == 0) goto loc_004CA208;  // 004CA19F jz 0x004CA208
    c.esi = R32(0x921D6Cu);  // 004CA1A1 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004CA1A7 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004CA1AD add esi, 0x84C
    if (c.eax <= c.ebx) {  // 004CA1B5 jnbe 0x004CA1C2
        Push(c, 0x5u);  // 004CA1B7 push 0x05
        Push(c, 0x2u);  // 004CA1B9 push 0x02
        c.ecx = c.esi;  // 004CA1BB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CA1C2);  // 004CA1BD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004CA1C2 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004CA1C4 add eax, 0x04
    c.eax = R32(c.eax);  // 004CA1C7 mov eax, [eax]
    Push(c, c.eax);  // 004CA1C9 push eax
    c.ecx = c.esp + 0x20u;  // 004CA1CA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004CA1CE push ecx
    CallAt(c, R32(0x922B20u), 0x004CA1D5);  // 004CA1CF call [0x00922B20]
    c.edx = R32(c.eax);  // 004CA1D5 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 004CA1D7 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 004CA1DB mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 004CA1DE mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004CA1E2 mov edx, [eax+0x08]
    c.eax = c.esp + 0x18u;  // 004CA1E5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004CA1E9 push eax
    Push(c, 0x4u);  // 004CA1EA push 0x04
    W32(c.esp + 0x28u, c.edx);  // 004CA1EC mov [esp+0x28], edx
    CallAt(c, R32(0x9222CCu), 0x004CA1F6);  // 004CA1F0 call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 004CA1F6 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004CA200);  // 004CA1FB call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004CA200 add esp, 0x14
    goto loc_004CA130;  // 004CA203 jmp 0x004CA130
loc_004CA208:
    Push(c, 0x82DDA8u);  // 004CA208 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004CA20D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004CA216);  // 004CA211 call 0x0011EB50
    Push(c, 0x7FE9B0u);  // 004CA216 push 0x7FE9B0
    c.ecx = c.esp + 0xCu;  // 004CA21B lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, 0x0u);  // 004CA21F mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EB50, 0x004CA22C);  // 004CA227 call 0x0011EB50
    Push(c, 0x0u);  // 004CA22C push 0x00
    Push(c, 0x0u);  // 004CA22E push 0x00
    c.ecx = c.esp + 0x14u;  // 004CA230 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004CA234 push ecx
    c.edx = c.esp + 0x14u;  // 004CA235 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004CA239 push edx
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 004CA23A mov byte ptr [esp+0x40], bl
    CallAt(c, R32(0x9221D0u), 0x004CA244);  // 004CA23E call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004CA244 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004CA247 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004CA24B mov esi, eax
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 004CA24D mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x004CA257);  // 004CA252 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004CA257 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004CA25B mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CA268);  // 004CA263 call 0x0011D640
    Push(c, c.ebx);  // 004CA268 push ebx
    Push(c, 0xFEFDB41Bu);  // 004CA269 push 0xFEFDB41B
    Push(c, c.esi);  // 004CA26E push esi
    CallAt(c, R32(0x92297Cu), 0x004CA275);  // 004CA26F call [0x0092297C]
    Push(c, 0x2u);  // 004CA275 push 0x02
    Push(c, 0x37FF641Au);  // 004CA277 push 0x37FF641A
    Push(c, c.esi);  // 004CA27C push esi
    CallAt(c, R32(0x92297Cu), 0x004CA283);  // 004CA27D call [0x0092297C]
    c.eax = R32(0x921D6Cu);  // 004CA283 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x858u);  // 004CA288 mov ecx, [eax+0x858]
    Push(c, c.ecx);  // 004CA28E push ecx
    CallAt(c, R32(0x922214u), 0x004CA295);  // 004CA28F call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 004CA295 add esp, 0x1C
    if (c.eax == 0) goto loc_004CA322;  // 004CA29A jz 0x004CA322
    c.edx = R32(0x921D6Cu);  // 004CA2A0 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x858u);  // 004CA2A6 mov eax, [edx+0x858]
    Push(c, c.eax);  // 004CA2AC push eax
    CallAt(c, R32(0x922210u), 0x004CA2B3);  // 004CA2AD call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CA2B3 add esp, 0x04
    if (c.eax == 0) goto loc_004CA322;  // 004CA2B8 jz 0x004CA322
    c.esi = R32(0x921D6Cu);  // 004CA2BA mov esi, [0x00921D6C]
    c.eax = c.esp + 0xCu;  // 004CA2C0 lea eax, [esp+0x0C]
    Push(c, 0x7FDFA0u);  // 004CA2C4 push 0x7FDFA0
    Push(c, c.eax);  // 004CA2C9 push eax
    c.esi = c.esi + 0x858u;  // 004CA2CA add esi, 0x858
    CallAt(c, 0x0011D890, 0x004CA2D5);  // 004CA2D0 call 0x0011D890
    c.ecx = R32(c.eax);  // 004CA2D5 mov ecx, [eax]
    c.edx = R32(c.esi);  // 004CA2D7 mov edx, [esi]
    Push(c, c.ecx);  // 004CA2D9 push ecx
    Push(c, c.edx);  // 004CA2DA push edx
    CallAt(c, R32(0x9221A4u), 0x004CA2E1);  // 004CA2DB call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004CA2E1 mov eax, [0x00921D6C]
    c.esi = R32(c.eax + 0x858u);  // 004CA2E6 mov esi, [eax+0x858]
    Push(c, 0xCu);  // 004CA2EC push 0x0C
    CallAt(c, R32(0x922928u), 0x004CA2F4);  // 004CA2EE call [0x00922928]
    c.esp = c.esp + 0x14u;  // 004CA2F4 add esp, 0x14
    if (c.eax != 0) {  // 004CA2F9 jz 0x004CA30D
        W32(c.eax, 0x7F5BA0u);  // 004CA2FB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B77A0u);  // 004CA301 mov dword ptr [eax+0x04], 0x4B77A0
        W32(c.eax + 0x8u, c.esi);  // 004CA308 mov [eax+0x08], esi
        goto loc_004CA30F;  // 004CA30B jmp 0x004CA30F
    }
    c.eax = 0u;  // 004CA30D xor eax, eax
loc_004CA30F:
    Push(c, 0x0u);  // 004CA30F push 0x00
    Push(c, c.eax);  // 004CA311 push eax
    Push(c, c.esi);  // 004CA312 push esi
    Push(c, 0x0u);  // 004CA313 push 0x00
    Push(c, 0x0u);  // 004CA315 push 0x00
    Push(c, 0x0u);  // 004CA317 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CA31F);  // 004CA319 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004CA31F add esp, 0x18
loc_004CA322:
    c.eax = R32(0x921D6Cu);  // 004CA322 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CA329 jz 0x004CA330
        c.eax = c.eax + 0x4u;  // 004CA32B add eax, 0x04
        goto loc_004CA332;  // 004CA32E jmp 0x004CA332
    }
    c.eax = 0u;  // 004CA330 xor eax, eax
loc_004CA332:
    c.ecx = R32(c.eax);  // 004CA332 mov ecx, [eax]
    Push(c, 0x4CE6BD5Bu);  // 004CA334 push 0x4CE6BD5B
    Push(c, c.ecx);  // 004CA339 push ecx
    CallAt(c, R32(0x9221A4u), 0x004CA340);  // 004CA33A call [0x009221A4]
    CallAt(c, 0x004C89C0, 0x004CA345);  // 004CA340 call 0x004C89C0
    Push(c, 0x0u);  // 004CA345 push 0x00
    CallAt(c, 0x0011E540, 0x004CA34C);  // 004CA347 call 0x0011E540
    c.eax = R32(0x921D6Cu);  // 004CA34C mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004CA351 add esp, 0x0C
    if (c.eax != 0) {  // 004CA356 jz 0x004CA35D
        c.eax = c.eax + 0x4u;  // 004CA358 add eax, 0x04
        goto loc_004CA35F;  // 004CA35B jmp 0x004CA35F
    }
    c.eax = 0u;  // 004CA35D xor eax, eax
loc_004CA35F:
    c.edx = R32(c.eax);  // 004CA35F mov edx, [eax]
    Push(c, 0x6A07CE36u);  // 004CA361 push 0x6A07CE36
    Push(c, c.edx);  // 004CA366 push edx
    CallAt(c, R32(0x9221A4u), 0x004CA36D);  // 004CA367 call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004CA36D mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004CA372 add esp, 0x08
    if (c.eax != 0) {  // 004CA377 jz 0x004CA37E
        c.eax = c.eax + 0x4u;  // 004CA379 add eax, 0x04
        goto loc_004CA380;  // 004CA37C jmp 0x004CA380
    }
    c.eax = 0u;  // 004CA37E xor eax, eax
loc_004CA380:
    c.esi = R32(c.eax);  // 004CA380 mov esi, [eax]
    Push(c, 0xCu);  // 004CA382 push 0x0C
    CallAt(c, R32(0x922928u), 0x004CA38A);  // 004CA384 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004CA38A add esp, 0x04
    if (c.eax != 0) {  // 004CA38F jz 0x004CA3A3
        W32(c.eax, 0x7F5BA0u);  // 004CA391 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4BB720u);  // 004CA397 mov dword ptr [eax+0x04], 0x4BB720
        W32(c.eax + 0x8u, c.esi);  // 004CA39E mov [eax+0x08], esi
        goto loc_004CA3A5;  // 004CA3A1 jmp 0x004CA3A5
    }
    c.eax = 0u;  // 004CA3A3 xor eax, eax
loc_004CA3A5:
    Push(c, 0x0u);  // 004CA3A5 push 0x00
    Push(c, c.eax);  // 004CA3A7 push eax
    Push(c, c.esi);  // 004CA3A8 push esi
    Push(c, 0x0u);  // 004CA3A9 push 0x00
    Push(c, 0x0u);  // 004CA3AB push 0x00
    Push(c, 0x0u);  // 004CA3AD push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CA3B5);  // 004CA3AF call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 004CA3B5 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 004CA3B9 add esp, 0x18
    c.esi = Pop(c);  // 004CA3BC pop esi
    c.ebx = Pop(c);  // 004CA3BD pop ebx
    W32(c.fs_base, c.ecx);  // 004CA3BE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 004CA3C5 add esp, 0x2C
    return Ret(c);  // 004CA3C8 ret
}

// BroLvl_tunisia_Event2PanzerschreckGuys_WaitLoop_4CC2B0 (004CC2B0): the texts stopthink, death, event2_panzerschreck_guy1, event2_panzerschreck_guy2; calls Scr_EndOnString, ScriptString_FromText, DynArray_Resize, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArrayAtPositions, BroLvl_tunisia_KeyArrayGoal, Scr_Wait; the script interface's 0x9221C4, 0x922214, 0x922210; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_tunisia_Event2PanzerschreckGuys_WaitLoop_4CC2B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004CC2B0 push 0xFFFFFFFF
    Push(c, 0x344C48u);  // 004CC2B2 push 0x344C48
    c.eax = R32(c.fs_base);  // 004CC2B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004CC2BD push eax
    W32(c.fs_base, c.esp);  // 004CC2BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 004CC2C5 sub esp, 0x2C
    Push(c, c.ebx);  // 004CC2C8 push ebx
    Push(c, c.ebp);  // 004CC2C9 push ebp
    Push(c, c.esi);  // 004CC2CA push esi
    Push(c, c.edi);  // 004CC2CB push edi
    c.edi = R32(c.esp + 0x4Cu);  // 004CC2CC mov edi, [esp+0x4C]
    Push(c, 0x7FDFA0u);  // 004CC2D0 push 0x7FDFA0
    Push(c, c.ecx);  // 004CC2D5 push ecx
    c.eax = c.esp;  // 004CC2D6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CC2D8 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004CC2DC mov [eax], edi
    CallAt(c, 0x0011D930, 0x004CC2E3);  // 004CC2DE call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004CC2E3 add esp, 0x08
    Push(c, 0x831F60u);  // 004CC2E6 push 0x831F60
    Push(c, c.ecx);  // 004CC2EB push ecx
    c.eax = c.esp;  // 004CC2EC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CC2EE mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004CC2F2 mov [eax], edi
    CallAt(c, 0x0011D930, 0x004CC2F9);  // 004CC2F4 call 0x0011D930
    c.ebx = 0u;  // 004CC2F9 xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 004CC2FB add esp, 0x08
    W32(c.esp + 0x18u, c.ebx);  // 004CC2FE mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 004CC302 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 004CC306 mov [esp+0x20], ebx
    Push(c, 0x7FD900u);  // 004CC30A push 0x7FD900
    c.ecx = c.esp + 0x14u;  // 004CC30F lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.ebx);  // 004CC313 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x004CC31C);  // 004CC317 call 0x0011EB50
    Push(c, c.ebx);  // 004CC31C push ebx
    Push(c, c.ebx);  // 004CC31D push ebx
    Push(c, c.ebx);  // 004CC31E push ebx
    c.eax = c.esp + 0x1Cu;  // 004CC31F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004CC323 push 0xD786B4C
    Push(c, c.eax);  // 004CC328 push eax
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 004CC329 mov byte ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221C4u), 0x004CC334);  // 004CC32E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004CC334 add esp, 0x14
    Push(c, 0x4u);  // 004CC337 push 0x04
    Push(c, 0x1u);  // 004CC339 push 0x01
    c.ecx = c.esp + 0x20u;  // 004CC33B lea ecx, [esp+0x20]
    c.esi = c.eax;  // 004CC33F mov esi, eax
    CallAt(c, 0x00015A90, 0x004CC346);  // 004CC341 call 0x00015A90
    c.ebp = R32(c.esp + 0x18u);  // 004CC346 mov ebp, [esp+0x18]
    c.ecx = c.esp + 0x10u;  // 004CC34A lea ecx, [esp+0x10]
    W32(c.ebp, c.esi);  // 004CC34E mov [ebp], esi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 004CC351 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x004CC35A);  // 004CC355 call 0x0011D640
    Push(c, 0x7FD8E4u);  // 004CC35A push 0x7FD8E4
    c.ecx = c.esp + 0x14u;  // 004CC35F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004CC368);  // 004CC363 call 0x0011EB50
    Push(c, c.ebx);  // 004CC368 push ebx
    Push(c, c.ebx);  // 004CC369 push ebx
    Push(c, c.ebx);  // 004CC36A push ebx
    c.ecx = c.esp + 0x1Cu;  // 004CC36B lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004CC36F push 0xD786B4C
    Push(c, c.ecx);  // 004CC374 push ecx
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 004CC375 mov byte ptr [esp+0x58], 0x02
    CallAt(c, R32(0x9221C4u), 0x004CC380);  // 004CC37A call [0x009221C4]
    c.esi = c.eax;  // 004CC380 mov esi, eax
    c.eax = R32(c.esp + 0x34u);  // 004CC382 mov eax, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 004CC386 add esp, 0x14
    if (c.eax <= 0x1u) {  // 004CC38C jnbe 0x004CC39F
        Push(c, 0x5u);  // 004CC38E push 0x05
        Push(c, 0x2u);  // 004CC390 push 0x02
        c.ecx = c.esp + 0x20u;  // 004CC392 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x004CC39B);  // 004CC396 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 004CC39B mov ebp, [esp+0x18]
    }
    c.ebp = c.ebp + 0x4u;  // 004CC39F add ebp, 0x04
    c.ecx = c.esp + 0x10u;  // 004CC3A2 lea ecx, [esp+0x10]
    W32(c.ebp, c.esi);  // 004CC3A6 mov [ebp], esi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 004CC3A9 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x004CC3B2);  // 004CC3AD call 0x0011D640
loc_004CC3B2:
    c.edx = R32(c.esp + 0x20u);  // 004CC3B2 mov edx, [esp+0x20]
    c.eax = 0u;  // 004CC3B6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 004CC3BA setnle al
    if (c.eax == c.ebx) goto loc_004CC4E9;  // 004CC3BF jz 0x004CC4E9
    c.ebp = 0u;  // 004CC3C5 xor ebp, ebp
    c.esi = 0x1u;  // 004CC3C7 mov esi, 0x01
    c.esp = c.esp;  // 004CC3CC lea esp, [esp]
loc_004CC3D0:
    c.ecx = R32(c.esp + 0x20u);  // 004CC3D0 mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 004CC3D4 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 004CC3D9 jnb 0x004CC3E4
        c.edx = R32(c.esp + 0x18u);  // 004CC3DB mov edx, [esp+0x18]
        c.edi = c.edx + c.ebp * 1;  // 004CC3DF lea edi, [edx+ebp*1]
        goto loc_004CC3F9;  // 004CC3E2 jmp 0x004CC3F9
    }
    c.eax = c.esi + 0x3u;  // 004CC3E4 lea eax, [esi+0x03]
    Push(c, c.eax);  // 004CC3E7 push eax
    Push(c, c.esi);  // 004CC3E8 push esi
    c.ecx = c.esp + 0x20u;  // 004CC3E9 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004CC3F2);  // 004CC3ED call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 004CC3F2 mov ecx, [esp+0x18]
    c.edi = c.ecx + c.ebp * 1;  // 004CC3F6 lea edi, [ecx+ebp*1]
loc_004CC3F9:
    c.eax = c.edi;  // 004CC3F9 mov eax, edi
    c.edx = R32(c.eax);  // 004CC3FB mov edx, [eax]
    Push(c, c.edx);  // 004CC3FD push edx
    CallAt(c, R32(0x922214u), 0x004CC404);  // 004CC3FE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CC404 add esp, 0x04
    if (c.eax == 0) goto loc_004CC4CB;  // 004CC409 jz 0x004CC4CB
    c.ecx = R32(c.esp + 0x20u);  // 004CC40F mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 004CC413 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 004CC418 jb 0x004CC42F
        c.eax = c.esi + 0x3u;  // 004CC41A lea eax, [esi+0x03]
        Push(c, c.eax);  // 004CC41D push eax
        Push(c, c.esi);  // 004CC41E push esi
        c.ecx = c.esp + 0x20u;  // 004CC41F lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x004CC428);  // 004CC423 call 0x00015A90
        c.ecx = R32(c.esp + 0x18u);  // 004CC428 mov ecx, [esp+0x18]
        c.edi = c.ecx + c.ebp * 1;  // 004CC42C lea edi, [ecx+ebp*1]
    }
    c.eax = c.edi;  // 004CC42F mov eax, edi
    c.eax = R32(c.eax);  // 004CC431 mov eax, [eax]
    Push(c, c.eax);  // 004CC433 push eax
    CallAt(c, R32(0x922210u), 0x004CC43A);  // 004CC434 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CC43A add esp, 0x04
    if (c.eax == 0) goto loc_004CC4CB;  // 004CC43F jz 0x004CC4CB
    c.ecx = R32(c.esp + 0x20u);  // 004CC445 mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 004CC449 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 004CC44E jb 0x004CC465
        c.edx = c.esi + 0x3u;  // 004CC450 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CC453 push edx
        Push(c, c.esi);  // 004CC454 push esi
        c.ecx = c.esp + 0x20u;  // 004CC455 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x004CC45E);  // 004CC459 call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 004CC45E mov eax, [esp+0x18]
        c.edi = c.eax + c.ebp * 1;  // 004CC462 lea edi, [eax+ebp*1]
    }
    c.edx = R32(c.esp + 0x4Cu);  // 004CC465 mov edx, [esp+0x4C]
    Push(c, c.ecx);  // 004CC469 push ecx
    c.ecx = R32(c.edi);  // 004CC46A mov ecx, [edi]
    c.eax = c.esp;  // 004CC46C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004CC46E mov [esp+0x14], esp
    Push(c, c.edx);  // 004CC472 push edx
    W32(c.eax, c.ecx);  // 004CC473 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x004CC47A);  // 004CC475 call 0x0011DB20
    c.edi = c.eax;  // 004CC47A mov edi, eax
    c.esp = c.esp + 0x4u;  // 004CC47C add esp, 0x04
    if (c.edi == c.ebx) {  // 004CC481 jnz 0x004CC488
        c.edi = 0x922E94u;  // 004CC483 mov edi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CC488 push 0xB527D7F6
    c.ecx = c.edi;  // 004CC48D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004CC494);  // 004CC48F call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CC496 jnz 0x004CC4C0
        W32(c.esp + 0x28u, c.ebx);  // 004CC498 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 004CC49C mov [esp+0x2C], ebx
        W32(c.esp + 0x30u, c.ebx);  // 004CC4A0 mov [esp+0x30], ebx
        c.eax = c.esp + 0x28u;  // 004CC4A4 lea eax, [esp+0x28]
        Push(c, c.eax);  // 004CC4A8 push eax
        Push(c, 0xB527D7F6u);  // 004CC4A9 push 0xB527D7F6
        c.ecx = c.edi;  // 004CC4AE mov ecx, edi
        W8(c.esp + 0x50u, uint8_t(0x3u));  // 004CC4B0 mov byte ptr [esp+0x50], 0x03
        CallAt(c, 0x0045CC80, 0x004CC4BA);  // 004CC4B5 call 0x0045CC80
        W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 004CC4BA mov byte ptr [esp+0x48], bl
        c.edi = c.edi;  // 004CC4BE mov edi, edi
    }
    c.ecx = R32(c.eax);  // 004CC4C0 mov ecx, [eax]
    Push(c, c.ecx);  // 004CC4C2 push ecx
    CallAt(c, 0x001A8840, 0x004CC4C8);  // 004CC4C3 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004CC4C8 add esp, 0x08
loc_004CC4CB:
    c.edi = R32(c.esp + 0x20u);  // 004CC4CB mov edi, [esp+0x20]
    c.esi = c.esi + 1u;  // 004CC4CF inc esi
    c.eax = 0u;  // 004CC4D0 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 004CC4D2 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 004CC4D5 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 004CC4DA setl al
    if (c.eax != c.ebx) goto loc_004CC3D0;  // 004CC4DF jnz 0x004CC3D0
    c.edi = R32(c.esp + 0x4Cu);  // 004CC4E5 mov edi, [esp+0x4C]
loc_004CC4E9:
    Push(c, c.edi);  // 004CC4E9 push edi
    CallAt(c, 0x0011DB20, 0x004CC4EF);  // 004CC4EA call 0x0011DB20
    c.esi = c.eax;  // 004CC4EF mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CC4F1 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CC4F6 jnz 0x004CC4FD
        c.esi = 0x922E94u;  // 004CC4F8 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CC4FD push 0xB527D7F6
    c.ecx = c.esi;  // 004CC502 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CC509);  // 004CC504 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CC50B jnz 0x004CC533
        W32(c.esp + 0x30u, c.ebx);  // 004CC50D mov [esp+0x30], ebx
        W32(c.esp + 0x34u, c.ebx);  // 004CC511 mov [esp+0x34], ebx
        W32(c.esp + 0x38u, c.ebx);  // 004CC515 mov [esp+0x38], ebx
        c.eax = c.esp + 0x30u;  // 004CC519 lea eax, [esp+0x30]
        Push(c, c.eax);  // 004CC51D push eax
        Push(c, 0xB527D7F6u);  // 004CC51E push 0xB527D7F6
        c.ecx = c.esi;  // 004CC523 mov ecx, esi
        W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 004CC525 mov byte ptr [esp+0x4C], 0x04
        CallAt(c, 0x0045CC80, 0x004CC52F);  // 004CC52A call 0x0045CC80
        W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 004CC52F mov byte ptr [esp+0x44], bl
    }
    c.eax = R32(c.eax);  // 004CC533 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004CC535 sub esp, 0x0C
    c.ecx = c.esp;  // 004CC538 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004CC53A mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CC53E push eax
    W32(c.ecx, c.ebx);  // 004CC53F mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004CC541 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004CC544 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004CC54C);  // 004CC547 call 0x0045C270
    Push(c, c.ecx);  // 004CC54C push ecx
    c.eax = c.esp;  // 004CC54D mov eax, esp
    c.ecx = c.esp + 0x24u;  // 004CC54F lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 004CC553 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004CC557 push ecx
    W32(c.eax, c.edi);  // 004CC558 mov [eax], edi
    CallAt(c, 0x004C6850, 0x004CC55F);  // 004CC55A call 0x004C6850
    c.esi = R32(c.eax);  // 004CC55F mov esi, [eax]
    Push(c, c.esi);  // 004CC561 push esi
    CallAt(c, R32(0x922214u), 0x004CC568);  // 004CC562 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004CC568 add esp, 0x18
    if (c.eax != 0) {  // 004CC56D jz 0x004CC589
        Push(c, c.ecx);  // 004CC56F push ecx
        c.eax = c.esp;  // 004CC570 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004CC572 mov [esp+0x14], esp
        Push(c, c.ecx);  // 004CC576 push ecx
        W32(c.eax, c.esi);  // 004CC577 mov [eax], esi
        c.eax = c.esp;  // 004CC579 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004CC57B mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 004CC57F mov [eax], edi
        CallAt(c, 0x004CB4F0, 0x004CC586);  // 004CC581 call 0x004CB4F0
        c.esp = c.esp + 0x8u;  // 004CC586 add esp, 0x08
    }
    Push(c, 0x40A00000u);  // 004CC589 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004CC593);  // 004CC58E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CC593 add esp, 0x04
    goto loc_004CC3B2;  // 004CC596 jmp 0x004CC3B2
}

// BroLvl_tunisia_WaitLoop_4CC5A0 (004CC5A0): the texts stopthink, death; calls Scr_EndOnString, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArrayAtPositions, BroLvl_tunisia_KeyArrayGoal, Scr_Wait; the script interface's 0x922214, 0x922210; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitLoop_4CC5A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004CC5A0 push 0xFFFFFFFF
    Push(c, 0x344C62u);  // 004CC5A2 push 0x344C62
    c.eax = R32(c.fs_base);  // 004CC5A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004CC5AD push eax
    W32(c.fs_base, c.esp);  // 004CC5AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004CC5B5 sub esp, 0x20
    Push(c, c.ebx);  // 004CC5B8 push ebx
    Push(c, c.ebp);  // 004CC5B9 push ebp
    c.ebp = R32(c.esp + 0x38u);  // 004CC5BA mov ebp, [esp+0x38]
    Push(c, c.esi);  // 004CC5BE push esi
    Push(c, c.edi);  // 004CC5BF push edi
    Push(c, 0x7FDFA0u);  // 004CC5C0 push 0x7FDFA0
    Push(c, c.ecx);  // 004CC5C5 push ecx
    c.eax = c.esp;  // 004CC5C6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CC5C8 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 004CC5CC mov [eax], ebp
    CallAt(c, 0x0011D930, 0x004CC5D3);  // 004CC5CE call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004CC5D3 add esp, 0x08
    Push(c, 0x831F60u);  // 004CC5D6 push 0x831F60
    Push(c, c.ecx);  // 004CC5DB push ecx
    c.eax = c.esp;  // 004CC5DC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CC5DE mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 004CC5E2 mov [eax], ebp
    CallAt(c, 0x0011D930, 0x004CC5E9);  // 004CC5E4 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004CC5E9 add esp, 0x08
    c.esp = c.esp;  // 004CC5EC lea esp, [esp]
loc_004CC5F0:
    c.edi = R32(0x921D6Cu);  // 004CC5F0 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004CC5F6 mov eax, [edi+0x854]
    c.ecx = 0u;  // 004CC5FC xor ecx, ecx
    c.ebx = 0u;  // 004CC5FE xor ebx, ebx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004CC602 setnle cl
    c.eax = c.ecx;  // 004CC605 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004CC74E;  // 004CC609 jz 0x004CC74E
    c.esi = 0x1u;  // 004CC60F mov esi, 0x01
    goto loc_004CC620;  // 004CC614 jmp 0x004CC620
loc_004CC620:
    c.eax = R32(c.edi + 0x854u);  // 004CC620 mov eax, [edi+0x854]
    c.edi = c.edi + 0x84Cu;  // 004CC626 add edi, 0x84C
    c.ebp = c.esi - 0x1u;  // 004CC62C lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004CC631 jb 0x004CC63F
        c.edx = c.esi + 0x3u;  // 004CC633 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CC636 push edx
        Push(c, c.esi);  // 004CC637 push esi
        c.ecx = c.edi;  // 004CC638 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CC63F);  // 004CC63A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CC63F mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CC641 add eax, ebx
    c.eax = R32(c.eax);  // 004CC643 mov eax, [eax]
    Push(c, c.eax);  // 004CC645 push eax
    CallAt(c, R32(0x922214u), 0x004CC64C);  // 004CC646 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CC64C add esp, 0x04
    if (c.eax == 0) goto loc_004CC722;  // 004CC651 jz 0x004CC722
    c.edi = R32(0x921D6Cu);  // 004CC657 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004CC65D mov eax, [edi+0x854]
    c.edi = c.edi + 0x84Cu;  // 004CC663 add edi, 0x84C
    if (c.ebp >= c.eax) {  // 004CC66B jb 0x004CC679
        c.ecx = c.esi + 0x3u;  // 004CC66D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004CC670 push ecx
        Push(c, c.esi);  // 004CC671 push esi
        c.ecx = c.edi;  // 004CC672 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CC679);  // 004CC674 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CC679 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CC67B add eax, ebx
    c.eax = R32(c.eax);  // 004CC67D mov eax, [eax]
    Push(c, c.eax);  // 004CC67F push eax
    CallAt(c, R32(0x922210u), 0x004CC686);  // 004CC680 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CC686 add esp, 0x04
    if (c.eax == 0) goto loc_004CC722;  // 004CC68B jz 0x004CC722
    c.edi = R32(0x921D6Cu);  // 004CC691 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004CC697 mov eax, [edi+0x854]
    c.edi = c.edi + 0x84Cu;  // 004CC69D add edi, 0x84C
    if (c.ebp >= c.eax) {  // 004CC6A5 jb 0x004CC6B3
        c.edx = c.esi + 0x3u;  // 004CC6A7 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CC6AA push edx
        Push(c, c.esi);  // 004CC6AB push esi
        c.ecx = c.edi;  // 004CC6AC mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CC6B3);  // 004CC6AE call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CC6B3 mov eax, [edi]
    Push(c, c.ecx);  // 004CC6B5 push ecx
    c.eax = c.eax + c.ebx;  // 004CC6B6 add eax, ebx
    c.eax = R32(c.eax);  // 004CC6B8 mov eax, [eax]
    c.ecx = c.esp;  // 004CC6BA mov ecx, esp
    W32(c.ecx, c.eax);  // 004CC6BC mov [ecx], eax
    c.ecx = R32(c.esp + 0x44u);  // 004CC6BE mov ecx, [esp+0x44]
    W32(c.esp + 0x14u, c.esp);  // 004CC6C2 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CC6C6 push ecx
    CallAt(c, 0x0011DB20, 0x004CC6CC);  // 004CC6C7 call 0x0011DB20
    c.edi = c.eax;  // 004CC6CC mov edi, eax
    c.ebp = 0u;  // 004CC6CE xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 004CC6D0 add esp, 0x04
    if (c.edi == c.ebp) {  // 004CC6D5 jnz 0x004CC6DC
        c.edi = 0x922E94u;  // 004CC6D7 mov edi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CC6DC push 0xB527D7F6
    c.ecx = c.edi;  // 004CC6E1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004CC6E8);  // 004CC6E3 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004CC6EA jnz 0x004CC715
        W32(c.esp + 0x1Cu, c.ebp);  // 004CC6EC mov [esp+0x1C], ebp
        W32(c.esp + 0x20u, c.ebp);  // 004CC6F0 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebp);  // 004CC6F4 mov [esp+0x24], ebp
        c.edx = c.esp + 0x1Cu;  // 004CC6F8 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004CC6FC push edx
        Push(c, 0xB527D7F6u);  // 004CC6FD push 0xB527D7F6
        c.ecx = c.edi;  // 004CC702 mov ecx, edi
        W32(c.esp + 0x44u, c.ebp);  // 004CC704 mov [esp+0x44], ebp
        CallAt(c, 0x0045CC80, 0x004CC70D);  // 004CC708 call 0x0045CC80
        W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004CC70D mov dword ptr [esp+0x3C], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CC715 mov eax, [eax]
    Push(c, c.eax);  // 004CC717 push eax
    CallAt(c, 0x001A8840, 0x004CC71D);  // 004CC718 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004CC71D add esp, 0x08
    goto loc_004CC724;  // 004CC720 jmp 0x004CC724
loc_004CC722:
    c.ebp = 0u;  // 004CC722 xor ebp, ebp
loc_004CC724:
    c.edi = R32(0x921D6Cu);  // 004CC724 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004CC72A mov eax, [edi+0x854]
    c.esi = c.esi + 1u;  // 004CC730 inc esi
    c.edx = 0u;  // 004CC731 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 004CC733 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 004CC736 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004CC73B setl dl
    c.eax = c.edx;  // 004CC73E mov eax, edx
    if (c.eax != c.ebp) goto loc_004CC620;  // 004CC742 jnz 0x004CC620
    c.ebp = R32(c.esp + 0x40u);  // 004CC748 mov ebp, [esp+0x40]
    c.ebx = 0u;  // 004CC74C xor ebx, ebx
loc_004CC74E:
    Push(c, c.ebp);  // 004CC74E push ebp
    CallAt(c, 0x0011DB20, 0x004CC754);  // 004CC74F call 0x0011DB20
    c.esi = c.eax;  // 004CC754 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CC756 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CC75B jnz 0x004CC762
        c.esi = 0x922E94u;  // 004CC75D mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CC762 push 0xB527D7F6
    c.ecx = c.esi;  // 004CC767 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CC76E);  // 004CC769 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CC770 jnz 0x004CC7A0
        W32(c.esp + 0x24u, c.ebx);  // 004CC772 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, c.ebx);  // 004CC776 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 004CC77A mov [esp+0x2C], ebx
        c.eax = c.esp + 0x24u;  // 004CC77E lea eax, [esp+0x24]
        Push(c, c.eax);  // 004CC782 push eax
        Push(c, 0xB527D7F6u);  // 004CC783 push 0xB527D7F6
        c.ecx = c.esi;  // 004CC788 mov ecx, esi
        W32(c.esp + 0x40u, 0x1u);  // 004CC78A mov dword ptr [esp+0x40], 0x01
        CallAt(c, 0x0045CC80, 0x004CC797);  // 004CC792 call 0x0045CC80
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CC797 mov dword ptr [esp+0x38], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CC7A0 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004CC7A2 sub esp, 0x0C
    c.ecx = c.esp;  // 004CC7A5 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004CC7A7 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CC7AB push eax
    W32(c.ecx, c.ebx);  // 004CC7AC mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004CC7AE mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004CC7B1 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004CC7B9);  // 004CC7B4 call 0x0045C270
    Push(c, c.ecx);  // 004CC7B9 push ecx
    c.eax = c.esp;  // 004CC7BA mov eax, esp
    c.ecx = c.esp + 0x24u;  // 004CC7BC lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 004CC7C0 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004CC7C4 push ecx
    W32(c.eax, c.ebp);  // 004CC7C5 mov [eax], ebp
    CallAt(c, 0x004C6850, 0x004CC7CC);  // 004CC7C7 call 0x004C6850
    c.esi = R32(c.eax);  // 004CC7CC mov esi, [eax]
    Push(c, c.esi);  // 004CC7CE push esi
    CallAt(c, R32(0x922214u), 0x004CC7D5);  // 004CC7CF call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004CC7D5 add esp, 0x18
    if (c.eax != 0) {  // 004CC7DA jz 0x004CC7F6
        Push(c, c.ecx);  // 004CC7DC push ecx
        c.eax = c.esp;  // 004CC7DD mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004CC7DF mov [esp+0x14], esp
        Push(c, c.ecx);  // 004CC7E3 push ecx
        W32(c.eax, c.esi);  // 004CC7E4 mov [eax], esi
        c.eax = c.esp;  // 004CC7E6 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004CC7E8 mov [esp+0x18], esp
        W32(c.eax, c.ebp);  // 004CC7EC mov [eax], ebp
        CallAt(c, 0x004CB4F0, 0x004CC7F3);  // 004CC7EE call 0x004CB4F0
        c.esp = c.esp + 0x8u;  // 004CC7F3 add esp, 0x08
    }
    Push(c, 0x40A00000u);  // 004CC7F6 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004CC800);  // 004CC7FB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CC800 add esp, 0x04
    goto loc_004CC5F0;  // 004CC803 jmp 0x004CC5F0
}

// BroLvl_tunisia_WaitLoop_4CE760 (004CE760): the texts stopthink, death; calls Scr_EndOnString, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArrayAtPositions, BroLvl_tunisia_KeyArrayGoal, Scr_Wait; the script interface's 0x922214, 0x922210; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitLoop_4CE760(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004CE760 push 0xFFFFFFFF
    Push(c, 0x344EDEu);  // 004CE762 push 0x344EDE
    c.eax = R32(c.fs_base);  // 004CE767 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004CE76D push eax
    W32(c.fs_base, c.esp);  // 004CE76E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004CE775 sub esp, 0x20
    Push(c, c.ebx);  // 004CE778 push ebx
    Push(c, c.ebp);  // 004CE779 push ebp
    c.ebp = R32(c.esp + 0x38u);  // 004CE77A mov ebp, [esp+0x38]
    Push(c, c.esi);  // 004CE77E push esi
    Push(c, c.edi);  // 004CE77F push edi
    Push(c, 0x7FDFA0u);  // 004CE780 push 0x7FDFA0
    Push(c, c.ecx);  // 004CE785 push ecx
    c.eax = c.esp;  // 004CE786 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CE788 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 004CE78C mov [eax], ebp
    CallAt(c, 0x0011D930, 0x004CE793);  // 004CE78E call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004CE793 add esp, 0x08
    Push(c, 0x831F60u);  // 004CE796 push 0x831F60
    Push(c, c.ecx);  // 004CE79B push ecx
    c.eax = c.esp;  // 004CE79C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CE79E mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 004CE7A2 mov [eax], ebp
    CallAt(c, 0x0011D930, 0x004CE7A9);  // 004CE7A4 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004CE7A9 add esp, 0x08
    c.esp = c.esp;  // 004CE7AC lea esp, [esp]
loc_004CE7B0:
    c.edi = R32(0x921D6Cu);  // 004CE7B0 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004CE7B6 mov eax, [edi+0x880]
    c.ecx = 0u;  // 004CE7BC xor ecx, ecx
    c.ebx = 0u;  // 004CE7BE xor ebx, ebx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004CE7C2 setnle cl
    c.eax = c.ecx;  // 004CE7C5 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004CE90E;  // 004CE7C9 jz 0x004CE90E
    c.esi = 0x1u;  // 004CE7CF mov esi, 0x01
    goto loc_004CE7E0;  // 004CE7D4 jmp 0x004CE7E0
loc_004CE7E0:
    c.eax = R32(c.edi + 0x880u);  // 004CE7E0 mov eax, [edi+0x880]
    c.edi = c.edi + 0x878u;  // 004CE7E6 add edi, 0x878
    c.ebp = c.esi - 0x1u;  // 004CE7EC lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004CE7F1 jb 0x004CE7FF
        c.edx = c.esi + 0x3u;  // 004CE7F3 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CE7F6 push edx
        Push(c, c.esi);  // 004CE7F7 push esi
        c.ecx = c.edi;  // 004CE7F8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CE7FF);  // 004CE7FA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CE7FF mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CE801 add eax, ebx
    c.eax = R32(c.eax);  // 004CE803 mov eax, [eax]
    Push(c, c.eax);  // 004CE805 push eax
    CallAt(c, R32(0x922214u), 0x004CE80C);  // 004CE806 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CE80C add esp, 0x04
    if (c.eax == 0) goto loc_004CE8E2;  // 004CE811 jz 0x004CE8E2
    c.edi = R32(0x921D6Cu);  // 004CE817 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004CE81D mov eax, [edi+0x880]
    c.edi = c.edi + 0x878u;  // 004CE823 add edi, 0x878
    if (c.ebp >= c.eax) {  // 004CE82B jb 0x004CE839
        c.ecx = c.esi + 0x3u;  // 004CE82D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004CE830 push ecx
        Push(c, c.esi);  // 004CE831 push esi
        c.ecx = c.edi;  // 004CE832 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CE839);  // 004CE834 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CE839 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CE83B add eax, ebx
    c.eax = R32(c.eax);  // 004CE83D mov eax, [eax]
    Push(c, c.eax);  // 004CE83F push eax
    CallAt(c, R32(0x922210u), 0x004CE846);  // 004CE840 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CE846 add esp, 0x04
    if (c.eax == 0) goto loc_004CE8E2;  // 004CE84B jz 0x004CE8E2
    c.edi = R32(0x921D6Cu);  // 004CE851 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004CE857 mov eax, [edi+0x880]
    c.edi = c.edi + 0x878u;  // 004CE85D add edi, 0x878
    if (c.ebp >= c.eax) {  // 004CE865 jb 0x004CE873
        c.edx = c.esi + 0x3u;  // 004CE867 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CE86A push edx
        Push(c, c.esi);  // 004CE86B push esi
        c.ecx = c.edi;  // 004CE86C mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CE873);  // 004CE86E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CE873 mov eax, [edi]
    Push(c, c.ecx);  // 004CE875 push ecx
    c.eax = c.eax + c.ebx;  // 004CE876 add eax, ebx
    c.eax = R32(c.eax);  // 004CE878 mov eax, [eax]
    c.ecx = c.esp;  // 004CE87A mov ecx, esp
    W32(c.ecx, c.eax);  // 004CE87C mov [ecx], eax
    c.ecx = R32(c.esp + 0x44u);  // 004CE87E mov ecx, [esp+0x44]
    W32(c.esp + 0x14u, c.esp);  // 004CE882 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CE886 push ecx
    CallAt(c, 0x0011DB20, 0x004CE88C);  // 004CE887 call 0x0011DB20
    c.edi = c.eax;  // 004CE88C mov edi, eax
    c.ebp = 0u;  // 004CE88E xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 004CE890 add esp, 0x04
    if (c.edi == c.ebp) {  // 004CE895 jnz 0x004CE89C
        c.edi = 0x922E94u;  // 004CE897 mov edi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CE89C push 0xB527D7F6
    c.ecx = c.edi;  // 004CE8A1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004CE8A8);  // 004CE8A3 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004CE8AA jnz 0x004CE8D5
        W32(c.esp + 0x1Cu, c.ebp);  // 004CE8AC mov [esp+0x1C], ebp
        W32(c.esp + 0x20u, c.ebp);  // 004CE8B0 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebp);  // 004CE8B4 mov [esp+0x24], ebp
        c.edx = c.esp + 0x1Cu;  // 004CE8B8 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004CE8BC push edx
        Push(c, 0xB527D7F6u);  // 004CE8BD push 0xB527D7F6
        c.ecx = c.edi;  // 004CE8C2 mov ecx, edi
        W32(c.esp + 0x44u, c.ebp);  // 004CE8C4 mov [esp+0x44], ebp
        CallAt(c, 0x0045CC80, 0x004CE8CD);  // 004CE8C8 call 0x0045CC80
        W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004CE8CD mov dword ptr [esp+0x3C], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CE8D5 mov eax, [eax]
    Push(c, c.eax);  // 004CE8D7 push eax
    CallAt(c, 0x001A8840, 0x004CE8DD);  // 004CE8D8 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004CE8DD add esp, 0x08
    goto loc_004CE8E4;  // 004CE8E0 jmp 0x004CE8E4
loc_004CE8E2:
    c.ebp = 0u;  // 004CE8E2 xor ebp, ebp
loc_004CE8E4:
    c.edi = R32(0x921D6Cu);  // 004CE8E4 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004CE8EA mov eax, [edi+0x880]
    c.esi = c.esi + 1u;  // 004CE8F0 inc esi
    c.edx = 0u;  // 004CE8F1 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 004CE8F3 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 004CE8F6 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004CE8FB setl dl
    c.eax = c.edx;  // 004CE8FE mov eax, edx
    if (c.eax != c.ebp) goto loc_004CE7E0;  // 004CE902 jnz 0x004CE7E0
    c.ebp = R32(c.esp + 0x40u);  // 004CE908 mov ebp, [esp+0x40]
    c.ebx = 0u;  // 004CE90C xor ebx, ebx
loc_004CE90E:
    Push(c, c.ebp);  // 004CE90E push ebp
    CallAt(c, 0x0011DB20, 0x004CE914);  // 004CE90F call 0x0011DB20
    c.esi = c.eax;  // 004CE914 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CE916 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CE91B jnz 0x004CE922
        c.esi = 0x922E94u;  // 004CE91D mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CE922 push 0xB527D7F6
    c.ecx = c.esi;  // 004CE927 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CE92E);  // 004CE929 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CE930 jnz 0x004CE960
        W32(c.esp + 0x24u, c.ebx);  // 004CE932 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, c.ebx);  // 004CE936 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 004CE93A mov [esp+0x2C], ebx
        c.eax = c.esp + 0x24u;  // 004CE93E lea eax, [esp+0x24]
        Push(c, c.eax);  // 004CE942 push eax
        Push(c, 0xB527D7F6u);  // 004CE943 push 0xB527D7F6
        c.ecx = c.esi;  // 004CE948 mov ecx, esi
        W32(c.esp + 0x40u, 0x1u);  // 004CE94A mov dword ptr [esp+0x40], 0x01
        CallAt(c, 0x0045CC80, 0x004CE957);  // 004CE952 call 0x0045CC80
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CE957 mov dword ptr [esp+0x38], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CE960 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004CE962 sub esp, 0x0C
    c.ecx = c.esp;  // 004CE965 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004CE967 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CE96B push eax
    W32(c.ecx, c.ebx);  // 004CE96C mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004CE96E mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004CE971 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004CE979);  // 004CE974 call 0x0045C270
    Push(c, c.ecx);  // 004CE979 push ecx
    c.eax = c.esp;  // 004CE97A mov eax, esp
    c.ecx = c.esp + 0x24u;  // 004CE97C lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 004CE980 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004CE984 push ecx
    W32(c.eax, c.ebp);  // 004CE985 mov [eax], ebp
    CallAt(c, 0x004C6850, 0x004CE98C);  // 004CE987 call 0x004C6850
    c.esi = R32(c.eax);  // 004CE98C mov esi, [eax]
    Push(c, c.esi);  // 004CE98E push esi
    CallAt(c, R32(0x922214u), 0x004CE995);  // 004CE98F call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004CE995 add esp, 0x18
    if (c.eax != 0) {  // 004CE99A jz 0x004CE9B6
        Push(c, c.ecx);  // 004CE99C push ecx
        c.eax = c.esp;  // 004CE99D mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004CE99F mov [esp+0x14], esp
        Push(c, c.ecx);  // 004CE9A3 push ecx
        W32(c.eax, c.esi);  // 004CE9A4 mov [eax], esi
        c.eax = c.esp;  // 004CE9A6 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004CE9A8 mov [esp+0x18], esp
        W32(c.eax, c.ebp);  // 004CE9AC mov [eax], ebp
        CallAt(c, 0x004CB4F0, 0x004CE9B3);  // 004CE9AE call 0x004CB4F0
        c.esp = c.esp + 0x8u;  // 004CE9B3 add esp, 0x08
    }
    Push(c, 0x40A00000u);  // 004CE9B6 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004CE9C0);  // 004CE9BB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CE9C0 add esp, 0x04
    goto loc_004CE7B0;  // 004CE9C3 jmp 0x004CE7B0
}

// BroLvl_tunisia_WaitTillLoop_4CED00 (004CED00): the texts stopthink, death; calls Scr_EndOnString, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArrayAtPositions, BroLvl_tunisia_KeyArrayGoal, Scr_WaitTill; the script interface's 0x9228C0, 0x922214, 0x922210; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitTillLoop_4CED00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004CED00 push 0xFFFFFFFF
    Push(c, 0x344F1Au);  // 004CED02 push 0x344F1A
    c.eax = R32(c.fs_base);  // 004CED07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004CED0D push eax
    W32(c.fs_base, c.esp);  // 004CED0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 004CED15 sub esp, 0x2C
    Push(c, c.ebx);  // 004CED18 push ebx
    Push(c, c.ebp);  // 004CED19 push ebp
    Push(c, c.esi);  // 004CED1A push esi
    Push(c, c.edi);  // 004CED1B push edi
    c.edi = R32(c.esp + 0x4Cu);  // 004CED1C mov edi, [esp+0x4C]
    Push(c, 0x7FDFA0u);  // 004CED20 push 0x7FDFA0
    Push(c, c.ecx);  // 004CED25 push ecx
    c.eax = c.esp;  // 004CED26 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CED28 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004CED2C mov [eax], edi
    CallAt(c, 0x0011D930, 0x004CED33);  // 004CED2E call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004CED33 add esp, 0x08
    Push(c, 0x831F60u);  // 004CED36 push 0x831F60
    Push(c, c.ecx);  // 004CED3B push ecx
    c.eax = c.esp;  // 004CED3C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CED3E mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004CED42 mov [eax], edi
    CallAt(c, 0x0011D930, 0x004CED49);  // 004CED44 call 0x0011D930
    Push(c, 0x1u);  // 004CED49 push 0x01
    Push(c, c.edi);  // 004CED4B push edi
    CallAt(c, R32(0x9228C0u), 0x004CED52);  // 004CED4C call [0x009228C0]
    c.esp = c.esp + 0x10u;  // 004CED52 add esp, 0x10
    goto loc_004CED60;  // 004CED55 jmp 0x004CED60
loc_004CED60:
    c.eax = R32(0x921D6Cu);  // 004CED60 mov eax, [0x00921D6C]
    c.esi = R32(c.eax + 0x914u);  // 004CED65 mov esi, [eax+0x914]
    c.ecx = 0u;  // 004CED6B xor ecx, ecx
    c.ebx = 0u;  // 004CED6D xor ebx, ebx
    SetLow8(c.ecx, (int32_t(c.esi) > int32_t(c.ebx)) ? 1u : 0u);  // 004CED71 setnle cl
    if (c.ecx == c.ebx) goto loc_004CEEAD;  // 004CED76 jz 0x004CEEAD
    c.esi = 0x1u;  // 004CED7C mov esi, 0x01
loc_004CED81:
    c.edi = c.eax + 0x90Cu;  // 004CED81 lea edi, [eax+0x90C]
    c.eax = R32(c.edi + 0x8u);  // 004CED87 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 004CED8A lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004CED8F jb 0x004CED9D
        c.eax = c.esi + 0x3u;  // 004CED91 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004CED94 push eax
        Push(c, c.esi);  // 004CED95 push esi
        c.ecx = c.edi;  // 004CED96 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CED9D);  // 004CED98 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CED9D mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 004CED9F mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004CEDA2 add eax, ebx
    Push(c, c.ecx);  // 004CEDA4 push ecx
    CallAt(c, R32(0x922214u), 0x004CEDAB);  // 004CEDA5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CEDAB add esp, 0x04
    if (c.eax == 0) goto loc_004CEE82;  // 004CEDB0 jz 0x004CEE82
    c.edi = R32(0x921D6Cu);  // 004CEDB6 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004CEDBC mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004CEDC2 add edi, 0x90C
    if (c.ebp >= c.eax) {  // 004CEDCA jb 0x004CEDD8
        c.edx = c.esi + 0x3u;  // 004CEDCC lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CEDCF push edx
        Push(c, c.esi);  // 004CEDD0 push esi
        c.ecx = c.edi;  // 004CEDD1 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CEDD8);  // 004CEDD3 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CEDD8 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CEDDA add eax, ebx
    c.eax = R32(c.eax);  // 004CEDDC mov eax, [eax]
    Push(c, c.eax);  // 004CEDDE push eax
    CallAt(c, R32(0x922210u), 0x004CEDE5);  // 004CEDDF call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CEDE5 add esp, 0x04
    if (c.eax == 0) goto loc_004CEE82;  // 004CEDEA jz 0x004CEE82
    c.edi = R32(0x921D6Cu);  // 004CEDF0 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004CEDF6 mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004CEDFC add edi, 0x90C
    if (c.ebp >= c.eax) {  // 004CEE04 jb 0x004CEE12
        c.eax = c.esi + 0x3u;  // 004CEE06 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004CEE09 push eax
        Push(c, c.esi);  // 004CEE0A push esi
        c.ecx = c.edi;  // 004CEE0B mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CEE12);  // 004CEE0D call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CEE12 mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 004CEE14 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004CEE17 add eax, ebx
    c.eax = R32(c.esp + 0x4Cu);  // 004CEE19 mov eax, [esp+0x4C]
    Push(c, c.ecx);  // 004CEE1D push ecx
    c.ecx = c.esp;  // 004CEE1E mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004CEE20 mov [esp+0x14], esp
    Push(c, c.eax);  // 004CEE24 push eax
    W32(c.ecx, c.edx);  // 004CEE25 mov [ecx], edx
    CallAt(c, 0x0011DB20, 0x004CEE2C);  // 004CEE27 call 0x0011DB20
    c.edi = c.eax;  // 004CEE2C mov edi, eax
    c.ebp = 0u;  // 004CEE2E xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 004CEE30 add esp, 0x04
    if (c.edi == c.ebp) {  // 004CEE35 jnz 0x004CEE3C
        c.edi = 0x922E94u;  // 004CEE37 mov edi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CEE3C push 0xB527D7F6
    c.ecx = c.edi;  // 004CEE41 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004CEE48);  // 004CEE43 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004CEE4A jnz 0x004CEE75
        W32(c.esp + 0x1Cu, c.ebp);  // 004CEE4C mov [esp+0x1C], ebp
        W32(c.esp + 0x20u, c.ebp);  // 004CEE50 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebp);  // 004CEE54 mov [esp+0x24], ebp
        c.ecx = c.esp + 0x1Cu;  // 004CEE58 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004CEE5C push ecx
        Push(c, 0xB527D7F6u);  // 004CEE5D push 0xB527D7F6
        c.ecx = c.edi;  // 004CEE62 mov ecx, edi
        W32(c.esp + 0x50u, c.ebp);  // 004CEE64 mov [esp+0x50], ebp
        CallAt(c, 0x0045CC80, 0x004CEE6D);  // 004CEE68 call 0x0045CC80
        W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 004CEE6D mov dword ptr [esp+0x48], 0xFFFFFFFF
    }
    c.edx = R32(c.eax);  // 004CEE75 mov edx, [eax]
    Push(c, c.edx);  // 004CEE77 push edx
    CallAt(c, 0x001A8840, 0x004CEE7D);  // 004CEE78 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004CEE7D add esp, 0x08
    goto loc_004CEE84;  // 004CEE80 jmp 0x004CEE84
loc_004CEE82:
    c.ebp = 0u;  // 004CEE82 xor ebp, ebp
loc_004CEE84:
    c.eax = R32(0x921D6Cu);  // 004CEE84 mov eax, [0x00921D6C]
    c.edi = R32(c.eax + 0x914u);  // 004CEE89 mov edi, [eax+0x914]
    c.esi = c.esi + 1u;  // 004CEE8F inc esi
    c.edx = 0u;  // 004CEE90 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 004CEE92 lea ecx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 004CEE95 add ebx, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.edi)) ? 1u : 0u);  // 004CEE9A setl dl
    c.ecx = c.edx;  // 004CEE9D mov ecx, edx
    if (c.ecx != c.ebp) goto loc_004CED81;  // 004CEEA1 jnz 0x004CED81
    c.edi = R32(c.esp + 0x4Cu);  // 004CEEA7 mov edi, [esp+0x4C]
    c.ebx = 0u;  // 004CEEAB xor ebx, ebx
loc_004CEEAD:
    c.eax = R32(c.eax + 0x6ECu);  // 004CEEAD mov eax, [eax+0x6EC]
    Push(c, c.ecx);  // 004CEEB3 push ecx
    c.ecx = c.esp;  // 004CEEB4 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004CEEB6 mov [esp+0x14], esp
    Push(c, c.edi);  // 004CEEBA push edi
    W32(c.ecx, c.eax);  // 004CEEBB mov [ecx], eax
    CallAt(c, 0x0011DB20, 0x004CEEC2);  // 004CEEBD call 0x0011DB20
    c.esi = c.eax;  // 004CEEC2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CEEC4 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CEEC9 jnz 0x004CEED0
        c.esi = 0x922E94u;  // 004CEECB mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CEED0 push 0xB527D7F6
    c.ecx = c.esi;  // 004CEED5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CEEDC);  // 004CEED7 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CEEDE jnz 0x004CEF10
        W32(c.esp + 0x28u, c.ebx);  // 004CEEE0 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 004CEEE4 mov [esp+0x2C], ebx
        W32(c.esp + 0x30u, c.ebx);  // 004CEEE8 mov [esp+0x30], ebx
        c.ecx = c.esp + 0x28u;  // 004CEEEC lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 004CEEF0 push ecx
        Push(c, 0xB527D7F6u);  // 004CEEF1 push 0xB527D7F6
        c.ecx = c.esi;  // 004CEEF6 mov ecx, esi
        W32(c.esp + 0x50u, 0x1u);  // 004CEEF8 mov dword ptr [esp+0x50], 0x01
        CallAt(c, 0x0045CC80, 0x004CEF05);  // 004CEF00 call 0x0045CC80
        W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 004CEF05 mov dword ptr [esp+0x48], 0xFFFFFFFF
        c.ecx = c.ecx;  // 004CEF0D lea ecx, [ecx]
    }
    c.edx = R32(c.eax);  // 004CEF10 mov edx, [eax]
    Push(c, c.edx);  // 004CEF12 push edx
    CallAt(c, 0x001A8840, 0x004CEF18);  // 004CEF13 call 0x001A8840
    Push(c, c.edi);  // 004CEF18 push edi
    CallAt(c, 0x0011DB20, 0x004CEF1E);  // 004CEF19 call 0x0011DB20
    c.esi = c.eax;  // 004CEF1E mov esi, eax
    c.esp = c.esp + 0xCu;  // 004CEF20 add esp, 0x0C
    if (c.esi == c.ebx) {  // 004CEF25 jnz 0x004CEF2C
        c.esi = 0x922E94u;  // 004CEF27 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CEF2C push 0xB527D7F6
    c.ecx = c.esi;  // 004CEF31 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CEF38);  // 004CEF33 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CEF3A jnz 0x004CEF70
        W32(c.esp + 0x30u, c.ebx);  // 004CEF3C mov [esp+0x30], ebx
        W32(c.esp + 0x34u, c.ebx);  // 004CEF40 mov [esp+0x34], ebx
        W32(c.esp + 0x38u, c.ebx);  // 004CEF44 mov [esp+0x38], ebx
        c.eax = c.esp + 0x30u;  // 004CEF48 lea eax, [esp+0x30]
        Push(c, c.eax);  // 004CEF4C push eax
        Push(c, 0xB527D7F6u);  // 004CEF4D push 0xB527D7F6
        c.ecx = c.esi;  // 004CEF52 mov ecx, esi
        W32(c.esp + 0x4Cu, 0x2u);  // 004CEF54 mov dword ptr [esp+0x4C], 0x02
        CallAt(c, 0x0045CC80, 0x004CEF61);  // 004CEF5C call 0x0045CC80
        W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 004CEF61 mov dword ptr [esp+0x44], 0xFFFFFFFF
        c.esp = c.esp;  // 004CEF69 lea esp, [esp]
    }
    c.eax = R32(c.eax);  // 004CEF70 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004CEF72 sub esp, 0x0C
    c.ecx = c.esp;  // 004CEF75 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004CEF77 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CEF7B push eax
    W32(c.ecx, c.ebx);  // 004CEF7C mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004CEF7E mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004CEF81 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004CEF89);  // 004CEF84 call 0x0045C270
    Push(c, c.ecx);  // 004CEF89 push ecx
    c.eax = c.esp;  // 004CEF8A mov eax, esp
    c.ecx = c.esp + 0x24u;  // 004CEF8C lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 004CEF90 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004CEF94 push ecx
    W32(c.eax, c.edi);  // 004CEF95 mov [eax], edi
    CallAt(c, 0x004C6850, 0x004CEF9C);  // 004CEF97 call 0x004C6850
    c.esi = R32(c.eax);  // 004CEF9C mov esi, [eax]
    Push(c, c.esi);  // 004CEF9E push esi
    CallAt(c, R32(0x922214u), 0x004CEFA5);  // 004CEF9F call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004CEFA5 add esp, 0x18
    if (c.eax != 0) {  // 004CEFAA jz 0x004CEFC6
        Push(c, c.ecx);  // 004CEFAC push ecx
        c.eax = c.esp;  // 004CEFAD mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004CEFAF mov [esp+0x14], esp
        Push(c, c.ecx);  // 004CEFB3 push ecx
        W32(c.eax, c.esi);  // 004CEFB4 mov [eax], esi
        c.eax = c.esp;  // 004CEFB6 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004CEFB8 mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 004CEFBC mov [eax], edi
        CallAt(c, 0x004CB4F0, 0x004CEFC3);  // 004CEFBE call 0x004CB4F0
        c.esp = c.esp + 0x8u;  // 004CEFC3 add esp, 0x08
    }
    c.eax = 0xD76D0BDu;  // 004CEFC6 mov eax, 0xD76D0BD
    Push(c, c.eax);  // 004CEFCB push eax
    Push(c, c.ecx);  // 004CEFCC push ecx
    c.eax = c.esp;  // 004CEFCD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CEFCF mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004CEFD3 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004CEFDA);  // 004CEFD5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004CEFDA add esp, 0x08
    goto loc_004CED60;  // 004CEFDD jmp 0x004CED60
}

// BroLvl_tunisia_WaitTillLoop_4D22D0 (004D22D0): a piece of FUN_004d2080 (+0x250); the texts TUN_ADDL16_TAN_Krautarmo; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, BroScr_AppendIfValidEnt; the script interface's 0x922188, 0x92220C, 0x922214, 0x922210, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_tunisia_WaitTillLoop_4D22D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004D22D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004D22D6 push 0xFFFFFFFF
    Push(c, 0x345188u);  // 004D22D8 push 0x345188
    Push(c, c.eax);  // 004D22DD push eax
    c.eax = R32(0x921D6Cu);  // 004D22DE mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004D22E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004D22EA sub esp, 0x08
    Push(c, c.ebx);  // 004D22ED push ebx
    Push(c, c.ebp);  // 004D22EE push ebp
    c.ebx = 0u;  // 004D22EF xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 004D22F3 push esi
    Push(c, c.edi);  // 004D22F4 push edi
    if (ua != ub) {  // 004D22F5 jz 0x004D22FC
        c.eax = c.eax + 0x4u;  // 004D22F7 add eax, 0x04
        goto loc_004D22FE;  // 004D22FA jmp 0x004D22FE
    }
    c.eax = 0u;  // 004D22FC xor eax, eax
loc_004D22FE:
    c.eax = R32(c.eax);  // 004D22FE mov eax, [eax]
    Push(c, 0x4918DD70u);  // 004D2300 push 0x4918DD70
    Push(c, c.eax);  // 004D2305 push eax
    CallAt(c, R32(0x922188u), 0x004D230C);  // 004D2306 call [0x00922188]
    c.ecx = R32(0x921D6Cu);  // 004D230C mov ecx, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D2312 add esp, 0x08
    if (c.ecx != c.ebx) {  // 004D2317 jz 0x004D231E
        c.ecx = c.ecx + 0x4u;  // 004D2319 add ecx, 0x04
        goto loc_004D2320;  // 004D231C jmp 0x004D2320
    }
    c.ecx = 0u;  // 004D231E xor ecx, ecx
loc_004D2320:
    c.eax = 0x7D50F385u;  // 004D2320 mov eax, 0x7D50F385
    Push(c, c.eax);  // 004D2325 push eax
    Push(c, c.ecx);  // 004D2326 push ecx
    c.ecx = R32(c.ecx);  // 004D2327 mov ecx, [ecx]
    c.eax = c.esp;  // 004D2329 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004D232B mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 004D232F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004D2336);  // 004D2331 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004D2336 add esp, 0x08
    Push(c, 0x7FEEDCu);  // 004D2339 push 0x7FEEDC
    c.ecx = c.esp + 0x14u;  // 004D233E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004D2347);  // 004D2342 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004D2347 mov eax, [0x00921D88]
    Push(c, c.ebx);  // 004D234C push ebx
    Push(c, c.ebx);  // 004D234D push ebx
    c.edx = c.esp + 0x18u;  // 004D234E lea edx, [esp+0x18]
    Push(c, c.edx);  // 004D2352 push edx
    Push(c, c.eax);  // 004D2353 push eax
    W32(c.esp + 0x30u, c.ebx);  // 004D2354 mov [esp+0x30], ebx
    CallAt(c, R32(0x92220Cu), 0x004D235E);  // 004D2358 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004D235E add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004D2361 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004D2365 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004D2372);  // 004D236D call 0x0011D640
    c.edi = 0x1u;  // 004D2372 mov edi, 0x01
    W32(c.esp + 0x10u, 0x3u);  // 004D2377 mov dword ptr [esp+0x10], 0x03
loc_004D2380:
    c.esi = R32(0x921D6Cu);  // 004D2380 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D2386 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D238C add esi, 0x90C
    c.ebp = c.edi - 0x1u;  // 004D2392 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 004D2397 jb 0x004D23A5
        c.ecx = c.edi + 0x3u;  // 004D2399 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 004D239C push ecx
        Push(c, c.edi);  // 004D239D push edi
        c.ecx = c.esi;  // 004D239E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D23A5);  // 004D23A0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D23A5 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 004D23A7 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004D23AA add eax, ebx
    Push(c, c.edx);  // 004D23AC push edx
    CallAt(c, R32(0x922214u), 0x004D23B3);  // 004D23AD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D23B3 add esp, 0x04
    if (c.eax == 0) goto loc_004D250D;  // 004D23B8 jz 0x004D250D
    c.esi = R32(0x921D6Cu);  // 004D23BE mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D23C4 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D23CA add esi, 0x90C
    if (c.ebp >= c.eax) {  // 004D23D2 jb 0x004D23E0
        c.eax = c.edi + 0x3u;  // 004D23D4 lea eax, [edi+0x03]
        Push(c, c.eax);  // 004D23D7 push eax
        Push(c, c.edi);  // 004D23D8 push edi
        c.ecx = c.esi;  // 004D23D9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D23E0);  // 004D23DB call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D23E0 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 004D23E2 add eax, ebx
    c.eax = R32(c.eax);  // 004D23E4 mov eax, [eax]
    Push(c, c.eax);  // 004D23E6 push eax
    CallAt(c, R32(0x922210u), 0x004D23ED);  // 004D23E7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D23ED add esp, 0x04
    if (c.eax == 0) goto loc_004D250D;  // 004D23F2 jz 0x004D250D
    c.esi = R32(0x921D6Cu);  // 004D23F8 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D23FE mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D2404 add esi, 0x90C
    if (c.ebp >= c.eax) {  // 004D240C jb 0x004D241A
        c.ecx = c.edi + 0x3u;  // 004D240E lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 004D2411 push ecx
        Push(c, c.edi);  // 004D2412 push edi
        c.ecx = c.esi;  // 004D2413 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D241A);  // 004D2415 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D241A mov eax, [esi]
    c.esi = R32(c.eax + c.ebx * 1);  // 004D241C mov esi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004D241F add eax, ebx
    Push(c, 0xCu);  // 004D2421 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D2429);  // 004D2423 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D2429 add esp, 0x04
    if (c.eax != 0) {  // 004D242E jz 0x004D2442
        W32(c.eax, 0x7F5BA0u);  // 004D2430 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D2436 mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.esi);  // 004D243D mov [eax+0x08], esi
        goto loc_004D2444;  // 004D2440 jmp 0x004D2444
    }
    c.eax = 0u;  // 004D2442 xor eax, eax
loc_004D2444:
    Push(c, 0x0u);  // 004D2444 push 0x00
    Push(c, c.eax);  // 004D2446 push eax
    Push(c, c.esi);  // 004D2447 push esi
    Push(c, 0x0u);  // 004D2448 push 0x00
    Push(c, 0x0u);  // 004D244A push 0x00
    Push(c, 0x0u);  // 004D244C push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D2454);  // 004D244E call [0x0092216C]
    c.edx = R32(c.esp + 0x40u);  // 004D2454 mov edx, [esp+0x40]
    c.esp = c.esp + 0x14u;  // 004D2458 add esp, 0x14
    c.eax = c.esp;  // 004D245B mov eax, esp
    W32(c.eax, c.edx);  // 004D245D mov [eax], edx
    c.esi = R32(0x921D6Cu);  // 004D245F mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D2465 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D246B add esi, 0x90C
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x18u, c.esp);  // 004D2473 mov [esp+0x18], esp
    if (ua >= ub) {  // 004D2477 jb 0x004D2485
        c.eax = c.edi + 0x3u;  // 004D2479 lea eax, [edi+0x03]
        Push(c, c.eax);  // 004D247C push eax
        Push(c, c.edi);  // 004D247D push edi
        c.ecx = c.esi;  // 004D247E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D2485);  // 004D2480 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D2485 mov esi, [esi]
    c.esi = c.esi + c.ebx;  // 004D2487 add esi, ebx
    c.esi = R32(c.esi);  // 004D2489 mov esi, [esi]
    Push(c, c.esi);  // 004D248B push esi
    CallAt(c, 0x0011DB20, 0x004D2491);  // 004D248C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004D2491 add esp, 0x04
    if (c.eax == 0) {  // 004D2496 jnz 0x004D249D
        c.eax = 0x922E94u;  // 004D2498 mov eax, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004D249D push 0xB527D7F6
    c.ecx = c.eax;  // 004D24A2 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004D24A9);  // 004D24A4 call 0x0045CD50
    Push(c, c.eax);  // 004D24A9 push eax
    CallAt(c, 0x001A8840, 0x004D24AF);  // 004D24AA call 0x001A8840
    c.ecx = R32(c.esp + 0x34u);  // 004D24AF mov ecx, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 004D24B3 add esp, 0x04
    c.eax = c.esp;  // 004D24B6 mov eax, esp
    W32(c.eax, c.ecx);  // 004D24B8 mov [eax], ecx
    c.esi = R32(0x921D6Cu);  // 004D24BA mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D24C0 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D24C6 add esi, 0x90C
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x18u, c.esp);  // 004D24CE mov [esp+0x18], esp
    if (ua >= ub) {  // 004D24D2 jb 0x004D24E0
        c.edx = c.edi + 0x3u;  // 004D24D4 lea edx, [edi+0x03]
        Push(c, c.edx);  // 004D24D7 push edx
        Push(c, c.edi);  // 004D24D8 push edi
        c.ecx = c.esi;  // 004D24D9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D24E0);  // 004D24DB call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D24E0 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 004D24E2 add eax, ebx
    c.eax = R32(c.eax);  // 004D24E4 mov eax, [eax]
    Push(c, c.eax);  // 004D24E6 push eax
    CallAt(c, 0x0011DB20, 0x004D24EC);  // 004D24E7 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004D24EC add esp, 0x04
    if (c.eax == 0) {  // 004D24F1 jnz 0x004D24F8
        c.eax = 0x922E94u;  // 004D24F3 mov eax, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004D24F8 push 0xB527D7F6
    c.ecx = c.eax;  // 004D24FD mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004D2504);  // 004D24FF call 0x0045CD50
    Push(c, c.eax);  // 004D2504 push eax
    CallAt(c, 0x001A8840, 0x004D250A);  // 004D2505 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004D250A add esp, 0x08
loc_004D250D:
    c.eax = R32(c.esp + 0x10u);  // 004D250D mov eax, [esp+0x10]
    c.edi = c.edi + 1u;  // 004D2511 inc edi
    c.ebx = c.ebx + 0x4u;  // 004D2512 add ebx, 0x04
    c.eax = c.eax - 1u;  // 004D2515 dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 004D2516 mov [esp+0x10], eax
    if (ua != 0) goto loc_004D2380;  // 004D251A jnz 0x004D2380
    c.ecx = R32(c.esp + 0x18u);  // 004D2520 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 004D2524 pop edi
    c.esi = Pop(c);  // 004D2525 pop esi
    c.ebp = Pop(c);  // 004D2526 pop ebp
    W32(c.fs_base, c.ecx);  // 004D2527 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D252E pop ebx
    c.esp = c.esp + 0x14u;  // 004D252F add esp, 0x14
    return Ret(c);  // 004D2532 ret
}

// BroLvl_tunisia_WaitFramesLoop_4D2540 (004D2540): a piece of FUN_004d2080 (+0x4C0); the texts stopthink; calls DynArray_Resize, Scr_HashName, Scr_WaitFrames, ScrField_Default_9A652FCD, Scr_AddThreadImport, ScrField_script_accuracy, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922214, 0x922210, 0x9221A4; a loop
void BroLvl_tunisia_WaitFramesLoop_4D2540(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921D6Cu);  // 004D2540 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x914u);  // 004D2545 mov ecx, [eax+0x914]
    c.esp = c.esp - 0x8u;  // 004D254B sub esp, 0x08
    ua = c.ecx;
    Push(c, c.ebx);  // 004D2550 push ebx
    Push(c, c.ebp);  // 004D2551 push ebp
    Push(c, c.esi);  // 004D2552 push esi
    Push(c, c.edi);  // 004D2553 push edi
    if (int32_t(ua) <= 0) goto loc_004D27AA;  // 004D2554 jle 0x004D27AA
    c.edi = 0u;  // 004D255A xor edi, edi
    c.esi = 0x1u;  // 004D255C mov esi, 0x01
loc_004D2561:
    c.ebx = c.eax + 0x90Cu;  // 004D2561 lea ebx, [eax+0x90C]
    c.eax = R32(c.ebx + 0x8u);  // 004D2567 mov eax, [ebx+0x08]
    c.ebp = c.esi - 0x1u;  // 004D256A lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004D256F jb 0x004D257D
        c.eax = c.esi + 0x3u;  // 004D2571 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D2574 push eax
        Push(c, c.esi);  // 004D2575 push esi
        c.ecx = c.ebx;  // 004D2576 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D257D);  // 004D2578 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D257D mov eax, [ebx]
    c.ecx = R32(c.eax + c.edi * 1);  // 004D257F mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D2582 add eax, edi
    Push(c, c.ecx);  // 004D2584 push ecx
    CallAt(c, R32(0x922214u), 0x004D258B);  // 004D2585 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D258B add esp, 0x04
    if (c.eax == 0) goto loc_004D2790;  // 004D2590 jz 0x004D2790
    c.ebx = R32(0x921D6Cu);  // 004D2596 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D259C mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D25A2 add ebx, 0x90C
    if (c.ebp >= c.eax) {  // 004D25AA jb 0x004D25B8
        c.edx = c.esi + 0x3u;  // 004D25AC lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D25AF push edx
        Push(c, c.esi);  // 004D25B0 push esi
        c.ecx = c.ebx;  // 004D25B1 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D25B8);  // 004D25B3 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D25B8 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 004D25BA add eax, edi
    c.eax = R32(c.eax);  // 004D25BC mov eax, [eax]
    Push(c, c.eax);  // 004D25BE push eax
    CallAt(c, R32(0x922210u), 0x004D25C5);  // 004D25BF call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D25C5 add esp, 0x04
    if (c.eax == 0) goto loc_004D2790;  // 004D25CA jz 0x004D2790
    c.ebx = R32(0x921D6Cu);  // 004D25D0 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D25D6 mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D25DC add ebx, 0x90C
    if (c.ebp >= c.eax) {  // 004D25E4 jb 0x004D25F2
        c.eax = c.esi + 0x3u;  // 004D25E6 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D25E9 push eax
        Push(c, c.esi);  // 004D25EA push esi
        c.ecx = c.ebx;  // 004D25EB mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D25F2);  // 004D25ED call 0x00015A90
    }
    c.ebx = R32(c.ebx);  // 004D25F2 mov ebx, [ebx]
    c.ecx = c.esp + 0x14u;  // 004D25F4 lea ecx, [esp+0x14]
    Push(c, 0x7FDFA0u);  // 004D25F8 push 0x7FDFA0
    Push(c, c.ecx);  // 004D25FD push ecx
    c.ebx = c.ebx + c.edi;  // 004D25FE add ebx, edi
    CallAt(c, 0x0011D890, 0x004D2605);  // 004D2600 call 0x0011D890
    c.edx = R32(c.eax);  // 004D2605 mov edx, [eax]
    c.eax = R32(c.ebx);  // 004D2607 mov eax, [ebx]
    Push(c, c.edx);  // 004D2609 push edx
    Push(c, c.eax);  // 004D260A push eax
    CallAt(c, R32(0x9221A4u), 0x004D2611);  // 004D260B call [0x009221A4]
    Push(c, 0x0u);  // 004D2611 push 0x00
    CallAt(c, 0x0011E540, 0x004D2618);  // 004D2613 call 0x0011E540
    c.ebx = R32(0x921D6Cu);  // 004D2618 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D261E mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D2624 add ebx, 0x90C
    c.esp = c.esp + 0x14u;  // 004D262A add esp, 0x14
    if (c.ebp >= c.eax) {  // 004D262F jb 0x004D263D
        c.ecx = c.esi + 0x3u;  // 004D2631 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004D2634 push ecx
        Push(c, c.esi);  // 004D2635 push esi
        c.ecx = c.ebx;  // 004D2636 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D263D);  // 004D2638 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D263D mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 004D263F mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D2642 add eax, edi
    Push(c, c.ecx);  // 004D2644 push ecx
    c.ecx = c.esp;  // 004D2645 mov ecx, esp
    W32(c.ecx, c.edx);  // 004D2647 mov [ecx], edx
    CallAt(c, 0x001297F0, 0x004D264E);  // 004D2649 call 0x001297F0
    W32(c.eax, 0x1u);  // 004D264E mov dword ptr [eax], 0x01
    c.ebx = R32(0x921D6Cu);  // 004D2654 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D265A mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D2660 add ebx, 0x90C
    c.esp = c.esp + 0x4u;  // 004D2666 add esp, 0x04
    if (c.ebp >= c.eax) {  // 004D266B jb 0x004D2679
        c.eax = c.esi + 0x3u;  // 004D266D lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D2670 push eax
        Push(c, c.esi);  // 004D2671 push esi
        c.ecx = c.ebx;  // 004D2672 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D2679);  // 004D2674 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D2679 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 004D267B mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 004D267E push ecx
    c.ecx = c.esp;  // 004D267F mov ecx, esp
    Push(c, 0x4CE4F0u);  // 004D2681 push 0x4CE4F0
    Push(c, 0x0u);  // 004D2686 push 0x00
    Push(c, 0x0u);  // 004D2688 push 0x00
    c.eax = c.eax + c.edi;  // 004D268A add eax, edi
    Push(c, 0x0u);  // 004D268C push 0x00
    Push(c, 0x0u);  // 004D268E push 0x00
    W32(c.ecx, c.edx);  // 004D2690 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x004D2697);  // 004D2692 call 0x0011A910
    c.ebx = R32(0x921D6Cu);  // 004D2697 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D269D mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D26A3 add ebx, 0x90C
    c.esp = c.esp + 0x18u;  // 004D26A9 add esp, 0x18
    if (c.ebp >= c.eax) {  // 004D26AE jb 0x004D26BC
        c.eax = c.esi + 0x3u;  // 004D26B0 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D26B3 push eax
        Push(c, c.esi);  // 004D26B4 push esi
        c.ecx = c.ebx;  // 004D26B5 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D26BC);  // 004D26B7 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D26BC mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 004D26BE mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D26C1 add eax, edi
    Push(c, c.ecx);  // 004D26C3 push ecx
    c.ecx = c.esp;  // 004D26C4 mov ecx, esp
    W32(c.ecx, c.edx);  // 004D26C6 mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D26CD);  // 004D26C8 call 0x00192770
    LoadSS(c, 0, R32(0x83F11Cu));  // 004D26CD movss xmm0, dword ptr [0x0083F11C]
    W32(c.eax, c.xmm[0].u[0]);  // 004D26D5 movss [eax], xmm0
    c.ebx = R32(0x921D6Cu);  // 004D26D9 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D26DF mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D26E5 add ebx, 0x90C
    c.esp = c.esp + 0x4u;  // 004D26EB add esp, 0x04
    if (c.ebp >= c.eax) {  // 004D26F0 jb 0x004D26FE
        c.eax = c.esi + 0x3u;  // 004D26F2 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D26F5 push eax
        Push(c, c.esi);  // 004D26F6 push esi
        c.ecx = c.ebx;  // 004D26F7 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D26FE);  // 004D26F9 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D26FE mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 004D2700 add eax, edi
    c.eax = R32(c.eax);  // 004D2702 mov eax, [eax]
    Push(c, c.eax);  // 004D2704 push eax
    CallAt(c, 0x0011DB20, 0x004D270A);  // 004D2705 call 0x0011DB20
    c.ebx = c.eax;  // 004D270A mov ebx, eax
    c.esp = c.esp + 0x4u;  // 004D270C add esp, 0x04
    if (c.ebx == 0) {  // 004D2711 jnz 0x004D2718
        c.ebx = 0x922E94u;  // 004D2713 mov ebx, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004D2718 push 0xEFB05F93
    c.ecx = c.ebx;  // 004D271D mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x004D2724);  // 004D271F call 0x0011DB70
    if (c.eax == 0) {  // 004D2726 jnz 0x004D2747
        LoadSS(c, 0, R32(0x922EACu));  // 004D2728 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004D2730 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 004D2736 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 004D273A push ecx
        Push(c, 0xEFB05F93u);  // 004D273B push 0xEFB05F93
        c.ecx = c.ebx;  // 004D2740 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x004D2747);  // 004D2742 call 0x0011EA10
    }
    c.xmm[0] = X86Xmm{};  // 004D2747 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 004D274A movss [eax], xmm0
    c.ebx = R32(0x921D6Cu);  // 004D274E mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D2754 mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D275A add ebx, 0x90C
    if (c.ebp >= c.eax) {  // 004D2762 jb 0x004D2770
        c.edx = c.esi + 0x3u;  // 004D2764 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D2767 push edx
        Push(c, c.esi);  // 004D2768 push esi
        c.ecx = c.ebx;  // 004D2769 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D2770);  // 004D276B call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D2770 mov eax, [ebx]
    Push(c, c.ecx);  // 004D2772 push ecx
    c.ecx = c.esp;  // 004D2773 mov ecx, esp
    Push(c, 0x4CEFF0u);  // 004D2775 push 0x4CEFF0
    Push(c, 0x0u);  // 004D277A push 0x00
    Push(c, 0x0u);  // 004D277C push 0x00
    c.eax = c.eax + c.edi;  // 004D277E add eax, edi
    c.eax = R32(c.eax);  // 004D2780 mov eax, [eax]
    Push(c, 0x0u);  // 004D2782 push 0x00
    Push(c, 0x0u);  // 004D2784 push 0x00
    W32(c.ecx, c.eax);  // 004D2786 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x004D278D);  // 004D2788 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004D278D add esp, 0x18
loc_004D2790:
    c.eax = R32(0x921D6Cu);  // 004D2790 mov eax, [0x00921D6C]
    c.edx = R32(c.eax + 0x914u);  // 004D2795 mov edx, [eax+0x914]
    c.esi = c.esi + 1u;  // 004D279B inc esi
    c.ecx = c.esi - 0x1u;  // 004D279C lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 004D279F add edi, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_004D2561;  // 004D27A4 jl 0x004D2561
loc_004D27AA:
    c.edi = Pop(c);  // 004D27AA pop edi
    c.esi = Pop(c);  // 004D27AB pop esi
    c.ebp = Pop(c);  // 004D27AC pop ebp
    c.ebx = Pop(c);  // 004D27AD pop ebx
    c.esp = c.esp + 0x8u;  // 004D27AE add esp, 0x08
    return Ret(c);  // 004D27B1 ret
}

// BroLvl_tunisia_Event6TankDriver_WaitTill_4D4540 (004D4540): the texts targetname, event6_tankdriver_node, event6, tunisia_utility::CommendPlayer; calls Scr_WaitTill, ScriptString_FromText, BroLvl_tunisia_WaitTill_4BED20, ScrIface_Jump9E8, ScriptKeyTable_GetArray, BroScr_AppendIfValidEnt, DynArray_Resize, ScriptString_Copy, ScriptString_Release, Scr_HashName; the script interface's 0x922188, 0x922B94, 0x922C1C, 0x922928, 0x92216C, 0x922880, 0x9221BC, 0x922540; an SEH frame
void BroLvl_tunisia_Event6TankDriver_WaitTill_4D4540(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004D4540 push 0xFFFFFFFF
    Push(c, 0x345280u);  // 004D4542 push 0x345280
    c.eax = R32(c.fs_base);  // 004D4547 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004D454D push eax
    W32(c.fs_base, c.esp);  // 004D454E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004D4555 push ecx
    Push(c, c.ebp);  // 004D4556 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 004D4557 mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 004D455B push esi
    Push(c, c.edi);  // 004D455C push edi
    Push(c, 0x6730AE8u);  // 004D455D push 0x6730AE8
    Push(c, c.ebp);  // 004D4562 push ebp
    CallAt(c, R32(0x922188u), 0x004D4569);  // 004D4563 call [0x00922188]
    c.eax = R32(0x921D6Cu);  // 004D4569 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004D456E add esp, 0x08
    if (c.eax != 0) {  // 004D4573 jz 0x004D457A
        c.ecx = c.eax + 0x4u;  // 004D4575 lea ecx, [eax+0x04]
        goto loc_004D457C;  // 004D4578 jmp 0x004D457C
    }
    c.ecx = 0u;  // 004D457A xor ecx, ecx
loc_004D457C:
    c.eax = 0x6E921C2Fu;  // 004D457C mov eax, 0x6E921C2F
    Push(c, c.eax);  // 004D4581 push eax
    Push(c, c.ecx);  // 004D4582 push ecx
    c.ecx = R32(c.ecx);  // 004D4583 mov ecx, [ecx]
    c.eax = c.esp;  // 004D4585 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004D4587 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 004D458B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004D4592);  // 004D458D call 0x0011E570
    Push(c, 0x64u);  // 004D4592 push 0x64
    Push(c, c.ebp);  // 004D4594 push ebp
    CallAt(c, R32(0x922B94u), 0x004D459B);  // 004D4595 call [0x00922B94]
    c.esp = c.esp + 0xCu;  // 004D459B add esp, 0x0C
    W32(c.esp + 0x28u, c.esp);  // 004D459E mov [esp+0x28], esp
    c.eax = c.esp;  // 004D45A2 mov eax, esp
    Push(c, c.ecx);  // 004D45A4 push ecx
    c.ecx = c.esp;  // 004D45A5 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004D45A7 mov [esp+0x2C], esp
    Push(c, 0x82DDA8u);  // 004D45AB push 0x82DDA8
    W32(c.eax, 0xAu);  // 004D45B0 mov dword ptr [eax], 0x0A
    CallAt(c, 0x0011EB50, 0x004D45BB);  // 004D45B6 call 0x0011EB50
    Push(c, c.ecx);  // 004D45BB push ecx
    c.ecx = c.esp;  // 004D45BC mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004D45BE mov [esp+0x18], esp
    Push(c, 0x7FF018u);  // 004D45C2 push 0x7FF018
    W32(c.esp + 0x28u, 0x0u);  // 004D45C7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x004D45D4);  // 004D45CF call 0x0011EB50
    Push(c, c.ecx);  // 004D45D4 push ecx
    c.eax = c.esp;  // 004D45D5 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004D45D7 mov [esp+0x34], esp
    W32(c.eax, c.ebp);  // 004D45DB mov [eax], ebp
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004D45DD mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x004BED20, 0x004D45EA);  // 004D45E5 call 0x004BED20
    c.edx = R32(0x921D6Cu);  // 004D45EA mov edx, [0x00921D6C]
    c.ecx = R32(c.edx + 0x6ECu);  // 004D45F0 mov ecx, [edx+0x6EC]
    c.esi = R32(c.esp + 0x38u);  // 004D45F6 mov esi, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 004D45FA add esp, 0x0C
    c.eax = c.esp;  // 004D45FD mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004D45FF mov [esp+0x28], esp
    Push(c, c.esi);  // 004D4603 push esi
    W32(c.eax, c.ecx);  // 004D4604 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x004D460B);  // 004D4606 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004D460B add esp, 0x04
    if (c.eax == 0) {  // 004D4610 jnz 0x004D4617
        c.eax = 0x922E94u;  // 004D4612 mov eax, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004D4617 push 0xB527D7F6
    c.ecx = c.eax;  // 004D461C mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004D4623);  // 004D461E call 0x0045CD50
    Push(c, c.eax);  // 004D4623 push eax
    CallAt(c, 0x001A8840, 0x004D4629);  // 004D4624 call 0x001A8840
    c.edi = R32(0x921D6Cu);  // 004D4629 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004D462F mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004D4635 add edi, 0x90C
    c.esp = c.esp + 0x8u;  // 004D463B add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 004D4640 jnbe 0x004D464D
        Push(c, 0x4u);  // 004D4642 push 0x04
        Push(c, 0x1u);  // 004D4644 push 0x01
        c.ecx = c.edi;  // 004D4646 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D464D);  // 004D4648 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004D464D mov edi, [edi]
    c.edx = R32(c.edi);  // 004D464F mov edx, [edi]
    Push(c, c.ecx);  // 004D4651 push ecx
    c.eax = c.esp;  // 004D4652 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004D4654 mov [esp+0x28], esp
    Push(c, c.esi);  // 004D4658 push esi
    W32(c.eax, c.edx);  // 004D4659 mov [eax], edx
    CallAt(c, 0x0011DB20, 0x004D4660);  // 004D465B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004D4660 add esp, 0x04
    if (c.eax == 0) {  // 004D4665 jnz 0x004D466C
        c.eax = 0x922E94u;  // 004D4667 mov eax, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004D466C push 0xB527D7F6
    c.ecx = c.eax;  // 004D4671 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004D4678);  // 004D4673 call 0x0045CD50
    Push(c, c.eax);  // 004D4678 push eax
    CallAt(c, 0x001A8840, 0x004D467E);  // 004D4679 call 0x001A8840
    c.edi = R32(0x921D6Cu);  // 004D467E mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004D4684 mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004D468A add edi, 0x90C
    c.esp = c.esp + 0x8u;  // 004D4690 add esp, 0x08
    if (c.eax <= 0x1u) {  // 004D4696 jnbe 0x004D46A3
        Push(c, 0x5u);  // 004D4698 push 0x05
        Push(c, 0x2u);  // 004D469A push 0x02
        c.ecx = c.edi;  // 004D469C mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D46A3);  // 004D469E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D46A3 mov eax, [edi]
    Push(c, c.ecx);  // 004D46A5 push ecx
    c.eax = c.eax + 0x4u;  // 004D46A6 add eax, 0x04
    c.eax = R32(c.eax);  // 004D46A9 mov eax, [eax]
    c.ecx = c.esp;  // 004D46AB mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004D46AD mov [esp+0x28], esp
    Push(c, c.esi);  // 004D46B1 push esi
    W32(c.ecx, c.eax);  // 004D46B2 mov [ecx], eax
    CallAt(c, 0x0011DB20, 0x004D46B9);  // 004D46B4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004D46B9 add esp, 0x04
    if (c.eax == 0) {  // 004D46BE jnz 0x004D46C5
        c.eax = 0x922E94u;  // 004D46C0 mov eax, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004D46C5 push 0xB527D7F6
    c.ecx = c.eax;  // 004D46CA mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004D46D1);  // 004D46CC call 0x0045CD50
    Push(c, c.eax);  // 004D46D1 push eax
    CallAt(c, 0x001A8840, 0x004D46D7);  // 004D46D2 call 0x001A8840
    c.edi = R32(0x921D6Cu);  // 004D46D7 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004D46DD mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004D46E3 add edi, 0x90C
    c.esp = c.esp + 0x8u;  // 004D46E9 add esp, 0x08
    if (c.eax <= 0x2u) {  // 004D46EF jnbe 0x004D46FC
        Push(c, 0x6u);  // 004D46F1 push 0x06
        Push(c, 0x3u);  // 004D46F3 push 0x03
        c.ecx = c.edi;  // 004D46F5 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004D46FC);  // 004D46F7 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004D46FC mov eax, [edi]
    c.edx = R32(c.eax + 0x8u);  // 004D46FE mov edx, [eax+0x08]
    Push(c, c.ecx);  // 004D4701 push ecx
    c.eax = c.eax + 0x8u;  // 004D4702 add eax, 0x08
    c.ecx = c.esp;  // 004D4705 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004D4707 mov [esp+0x28], esp
    Push(c, c.esi);  // 004D470B push esi
    W32(c.ecx, c.edx);  // 004D470C mov [ecx], edx
    CallAt(c, 0x0011DB20, 0x004D4713);  // 004D470E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004D4713 add esp, 0x04
    if (c.eax == 0) {  // 004D4718 jnz 0x004D471F
        c.eax = 0x922E94u;  // 004D471A mov eax, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004D471F push 0xB527D7F6
    c.ecx = c.eax;  // 004D4724 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004D472B);  // 004D4726 call 0x0045CD50
    Push(c, c.eax);  // 004D472B push eax
    CallAt(c, 0x001A8840, 0x004D4731);  // 004D472C call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004D4731 add esp, 0x08
    Push(c, 0x7FCF40u);  // 004D4734 push 0x7FCF40
    c.ecx = c.esp + 0x28u;  // 004D4739 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004D4742);  // 004D473D call 0x0011EB50
    Push(c, c.ecx);  // 004D4742 push ecx
    c.eax = c.esp + 0x28u;  // 004D4743 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 004D4747 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004D4749 mov [esp+0x2C], esp
    Push(c, c.eax);  // 004D474D push eax
    W32(c.esp + 0x20u, 0x1u);  // 004D474E mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x004D475B);  // 004D4756 call 0x0011D5E0
    Push(c, c.esi);  // 004D475B push esi
    CallAt(c, R32(0x922C1Cu), 0x004D4762);  // 004D475C call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 004D4762 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 004D4765 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004D4769 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004D4776);  // 004D4771 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004D4776 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004D477D jz 0x004D4784
        c.eax = c.eax + 0x4u;  // 004D477F add eax, 0x04
        goto loc_004D4786;  // 004D4782 jmp 0x004D4786
    }
    c.eax = 0u;  // 004D4784 xor eax, eax
loc_004D4786:
    c.edi = R32(c.eax);  // 004D4786 mov edi, [eax]
    Push(c, 0x14u);  // 004D4788 push 0x14
    CallAt(c, R32(0x922928u), 0x004D4790);  // 004D478A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D4790 add esp, 0x04
    if (c.eax != 0) {  // 004D4795 jz 0x004D47B7
        W32(c.eax, 0x7F4B90u);  // 004D4797 mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, 0x4B52D0u);  // 004D479D mov dword ptr [eax+0x04], 0x4B52D0
        W32(c.eax + 0x8u, c.edi);  // 004D47A4 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0xDA7C8C8Au);  // 004D47A7 mov dword ptr [eax+0x0C], 0xDA7C8C8A
        W32(c.eax + 0x10u, 0x3u);  // 004D47AE mov dword ptr [eax+0x10], 0x03
        goto loc_004D47B9;  // 004D47B5 jmp 0x004D47B9
    }
    c.eax = 0u;  // 004D47B7 xor eax, eax
loc_004D47B9:
    Push(c, 0x0u);  // 004D47B9 push 0x00
    Push(c, c.eax);  // 004D47BB push eax
    Push(c, c.edi);  // 004D47BC push edi
    Push(c, 0x0u);  // 004D47BD push 0x00
    Push(c, 0x0u);  // 004D47BF push 0x00
    Push(c, 0x0u);  // 004D47C1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D47C9);  // 004D47C3 call [0x0092216C]
    Push(c, 0x9C4u);  // 004D47C9 push 0x9C4
    Push(c, c.esi);  // 004D47CE push esi
    CallAt(c, R32(0x922B94u), 0x004D47D5);  // 004D47CF call [0x00922B94]
    Push(c, c.esi);  // 004D47D5 push esi
    CallAt(c, R32(0x922880u), 0x004D47DC);  // 004D47D6 call [0x00922880]
    c.ecx = c.esp + 0x48u;  // 004D47DC lea ecx, [esp+0x48]
    Push(c, 0x7FD610u);  // 004D47E0 push 0x7FD610
    Push(c, c.ecx);  // 004D47E5 push ecx
    CallAt(c, 0x0011D890, 0x004D47EB);  // 004D47E6 call 0x0011D890
    c.eax = R32(c.eax);  // 004D47EB mov eax, [eax]
    Push(c, c.eax);  // 004D47ED push eax
    Push(c, 0x6730AE8u);  // 004D47EE push 0x6730AE8
    Push(c, c.esi);  // 004D47F3 push esi
    CallAt(c, R32(0x9221BCu), 0x004D47FA);  // 004D47F4 call [0x009221BC]
    Push(c, 0xCu);  // 004D47FA push 0x0C
    CallAt(c, R32(0x922928u), 0x004D4802);  // 004D47FC call [0x00922928]
    c.esp = c.esp + 0x3Cu;  // 004D4802 add esp, 0x3C
    if (c.eax != 0) {  // 004D4807 jz 0x004D481B
        W32(c.eax, 0x7F5BA0u);  // 004D4809 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4D2080u);  // 004D480F mov dword ptr [eax+0x04], 0x4D2080
        W32(c.eax + 0x8u, c.esi);  // 004D4816 mov [eax+0x08], esi
        goto loc_004D481D;  // 004D4819 jmp 0x004D481D
    }
    c.eax = 0u;  // 004D481B xor eax, eax
loc_004D481D:
    Push(c, 0x0u);  // 004D481D push 0x00
    Push(c, c.eax);  // 004D481F push eax
    Push(c, c.esi);  // 004D4820 push esi
    Push(c, 0x0u);  // 004D4821 push 0x00
    Push(c, 0x0u);  // 004D4823 push 0x00
    Push(c, 0x0u);  // 004D4825 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D482D);  // 004D4827 call [0x0092216C]
    Push(c, c.ebp);  // 004D482D push ebp
    CallAt(c, R32(0x922540u), 0x004D4834);  // 004D482E call [0x00922540]
    c.ecx = R32(c.esp + 0x2Cu);  // 004D4834 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x1Cu;  // 004D4838 add esp, 0x1C
    c.edi = Pop(c);  // 004D483B pop edi
    c.esi = Pop(c);  // 004D483C pop esi
    W32(c.fs_base, c.ecx);  // 004D483D mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 004D4844 pop ebp
    c.esp = c.esp + 0x10u;  // 004D4845 add esp, 0x10
    return Ret(c);  // 004D4848 ret
}

// BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBBD0 (004DBBD0): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x2190); the texts end; calls ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_GetString, ScriptString_FromRep, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_Equals, ScriptString_Release; the script interface's 0x922188, 0x922620, 0x92261C, 0x9224C0, 0x922D7C, 0x9221A4; a loop; an SEH frame
void BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBBD0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004DBBD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004DBBD6 push 0xFFFFFFFF
    Push(c, 0x345655u);  // 004DBBD8 push 0x345655
    Push(c, c.eax);  // 004DBBDD push eax
    c.eax = R32(c.esp + 0x14u);  // 004DBBDE mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 004DBBE2 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 004DBBE9 sub esp, 0x38
    Push(c, c.ebx);  // 004DBBEC push ebx
    Push(c, c.esi);  // 004DBBED push esi
    Push(c, c.edi);  // 004DBBEE push edi
    Push(c, 0xA79D83C5u);  // 004DBBEF push 0xA79D83C5
    Push(c, c.eax);  // 004DBBF4 push eax
    CallAt(c, R32(0x922188u), 0x004DBBFB);  // 004DBBF5 call [0x00922188]
    c.esi = R32(c.esp + 0x5Cu);  // 004DBBFB mov esi, [esp+0x5C]
    Push(c, 0x6730AE8u);  // 004DBBFF push 0x6730AE8
    Push(c, c.esi);  // 004DBC04 push esi
    CallAt(c, R32(0x922188u), 0x004DBC0B);  // 004DBC05 call [0x00922188]
    Push(c, c.esi);  // 004DBC0B push esi
    CallAt(c, 0x0011DB20, 0x004DBC11);  // 004DBC0C call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 004DBC11 add esp, 0x14
    if (c.eax == 0) {  // 004DBC16 jnz 0x004DBC1D
        c.eax = 0x922E94u;  // 004DBC18 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 004DBC1D push 0xCBA2ABE2
    c.ecx = c.eax;  // 004DBC22 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x004DBC29);  // 004DBC24 call 0x004E9B30
    c.ecx = c.esp + 0x5Cu;  // 004DBC29 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 004DBC2D push ecx
    c.edi = c.eax;  // 004DBC2E mov edi, eax
    c.edx = c.esp + 0x58u;  // 004DBC30 lea edx, [esp+0x58]
    Push(c, c.edx);  // 004DBC34 push edx
    c.ecx = c.edi;  // 004DBC35 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x004DBC3C);  // 004DBC37 call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 004DBC3C mov eax, [edi+0x08]
    c.ebx = R32(c.esp + 0x54u);  // 004DBC3F mov ebx, [esp+0x54]
    if (c.ebx == c.eax) {  // 004DBC45 jnz 0x004DBC6A
        c.eax = R32(c.esp + 0x5Cu);  // 004DBC47 mov eax, [esp+0x5C]
        c.ecx = c.esp + 0x10u;  // 004DBC4B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004DBC4F push ecx
        c.edx = c.esp + 0x1Cu;  // 004DBC50 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004DBC54 push edx
        c.ecx = c.edi;  // 004DBC55 mov ecx, edi
        W32(c.esp + 0x18u, c.eax);  // 004DBC57 mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, 0x0u);  // 004DBC5B mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x004DBC68);  // 004DBC63 call 0x004608A0
        c.ebx = R32(c.eax);  // 004DBC68 mov ebx, [eax]
    }
    Push(c, c.esi);  // 004DBC6A push esi
    CallAt(c, 0x0011DB20, 0x004DBC70);  // 004DBC6B call 0x0011DB20
    c.edi = c.eax;  // 004DBC70 mov edi, eax
    c.esp = c.esp + 0x4u;  // 004DBC72 add esp, 0x04
    if (c.edi == 0) {  // 004DBC77 jnz 0x004DBC7E
        c.edi = 0x922E94u;  // 004DBC79 mov edi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 004DBC7E push 0x9AF3E4C4
    c.ecx = c.edi;  // 004DBC83 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004DBC8A);  // 004DBC85 call 0x0011DB70
    if (c.eax == 0) {  // 004DBC8C jnz 0x004DBC9B
        Push(c, c.eax);  // 004DBC8E push eax
        Push(c, 0x9AF3E4C4u);  // 004DBC8F push 0x9AF3E4C4
        c.ecx = c.edi;  // 004DBC94 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004DBC9B);  // 004DBC96 call 0x0011EA10
    }
    c.ecx = R32(c.ebx + 0xCu);  // 004DBC9B mov ecx, [ebx+0x0C]
    Push(c, c.esi);  // 004DBC9E push esi
    W32(c.eax, c.ecx);  // 004DBC9F mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x004DBCA6);  // 004DBCA1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004DBCA6 add esp, 0x04
    if (c.eax == 0) {  // 004DBCAB jnz 0x004DBCB2
        c.eax = 0x922E94u;  // 004DBCAD mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 004DBCB2 push 0x1B231515
    c.ecx = c.eax;  // 004DBCB7 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x004DBCBE);  // 004DBCB9 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 004DBCBE movss xmm0, dword ptr [0x00922EB8]
    c.ebx = R32(c.esp + 0x58u);  // 004DBCC6 mov ebx, [esp+0x58]
    Push(c, c.eax);  // 004DBCCA push eax
    c.edx = c.esp + 0x1Cu;  // 004DBCCB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004DBCCF push edx
    Push(c, c.ebx);  // 004DBCD0 push ebx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004DBCD1 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004DBCD7 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004DBCDD movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x004DBCE9);  // 004DBCE3 call [0x00922620]
    c.eax = R32(c.esp + 0x24u);  // 004DBCE9 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 004DBCED mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 004DBCF1 mov edx, [esp+0x2C]
    Push(c, c.esi);  // 004DBCF5 push esi
    W32(c.esp + 0x3Cu, c.eax);  // 004DBCF6 mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.ecx);  // 004DBCFA mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 004DBCFE mov [esp+0x44], edx
    CallAt(c, 0x0011DB20, 0x004DBD07);  // 004DBD02 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 004DBD07 add esp, 0x10
    if (c.eax == 0) {  // 004DBD0C jnz 0x004DBD13
        c.eax = 0x922E94u;  // 004DBD0E mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 004DBD13 push 0x1B231515
    c.ecx = c.eax;  // 004DBD18 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x004DBD1F);  // 004DBD1A call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 004DBD1F movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 004DBD27 push eax
    c.eax = c.esp + 0x1Cu;  // 004DBD28 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004DBD2C push eax
    Push(c, c.ebx);  // 004DBD2D push ebx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004DBD2E movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004DBD34 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004DBD3A movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x004DBD46);  // 004DBD40 call [0x0092261C]
    c.ecx = R32(c.esp + 0x24u);  // 004DBD46 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 004DBD4A mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 004DBD4E mov eax, [esp+0x2C]
    Push(c, c.esi);  // 004DBD52 push esi
    W32(c.esp + 0x48u, c.ecx);  // 004DBD53 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 004DBD57 mov [esp+0x4C], edx
    W32(c.esp + 0x50u, c.eax);  // 004DBD5B mov [esp+0x50], eax
    CallAt(c, 0x0011DB20, 0x004DBD64);  // 004DBD5F call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 004DBD64 add esp, 0x10
    if (c.eax == 0) {  // 004DBD69 jnz 0x004DBD70
        c.eax = 0x922E94u;  // 004DBD6B mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 004DBD70 push 0xCBA2ABE2
    c.ecx = c.eax;  // 004DBD75 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x004DBD7C);  // 004DBD77 call 0x004E9B30
    c.ecx = c.esp + 0x5Cu;  // 004DBD7C lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 004DBD80 push ecx
    c.edi = c.eax;  // 004DBD81 mov edi, eax
    c.edx = c.esp + 0x5Cu;  // 004DBD83 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 004DBD87 push edx
    c.ecx = c.edi;  // 004DBD88 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x004DBD8F);  // 004DBD8A call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 004DBD8F mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x58u);  // 004DBD92 mov eax, [esp+0x58]
    if (c.eax == c.ecx) {  // 004DBD98 jnz 0x004DBDBD
        c.eax = R32(c.esp + 0x5Cu);  // 004DBD9A mov eax, [esp+0x5C]
        c.ecx = c.esp + 0x10u;  // 004DBD9E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004DBDA2 push ecx
        c.edx = c.esp + 0x28u;  // 004DBDA3 lea edx, [esp+0x28]
        Push(c, c.edx);  // 004DBDA7 push edx
        c.ecx = c.edi;  // 004DBDA8 mov ecx, edi
        W32(c.esp + 0x18u, c.eax);  // 004DBDAA mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, 0x0u);  // 004DBDAE mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x004DBDBB);  // 004DBDB6 call 0x004608A0
        c.eax = R32(c.eax);  // 004DBDBB mov eax, [eax]
    }
    c.eax = R32(c.eax + 0xCu);  // 004DBDBD mov eax, [eax+0x0C]
    Push(c, c.eax);  // 004DBDC0 push eax
    c.eax = c.esp + 0x30u;  // 004DBDC1 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004DBDC5 push eax
    c.ecx = c.esp + 0x40u;  // 004DBDC6 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004DBDCA push ecx
    Push(c, 0x54E3B2B6u);  // 004DBDCB push 0x54E3B2B6
    Push(c, c.esi);  // 004DBDD0 push esi
    CallAt(c, R32(0x9224C0u), 0x004DBDD7);  // 004DBDD1 call [0x009224C0]
    Push(c, 0x1u);  // 004DBDD7 push 0x01
    Push(c, c.esi);  // 004DBDD9 push esi
    CallAt(c, R32(0x922D7Cu), 0x004DBDE0);  // 004DBDDA call [0x00922D7C]
    c.esp = c.esp + 0x1Cu;  // 004DBDE0 add esp, 0x1C
    Push(c, 0x0u);  // 004DBDE3 push 0x00
    c.ecx = c.esp + 0x10u;  // 004DBDE5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x004DBDEE);  // 004DBDE9 call 0x0011D5D0
    W32(c.esp + 0x4Cu, 0x0u);  // 004DBDEE mov dword ptr [esp+0x4C], 0x00
    c.edi = 0x54E3B2B6u;  // 004DBDF6 mov edi, 0x54E3B2B6
    goto loc_004DBE00;  // 004DBDFB jmp 0x004DBE00
loc_004DBE00:
    c.edx = c.esp + 0xCu;  // 004DBE00 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004DBE04 push edx
    Push(c, c.edi);  // 004DBE05 push edi
    Push(c, c.ecx);  // 004DBE06 push ecx
    c.eax = c.esp;  // 004DBE07 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 004DBE09 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 004DBE0D mov [eax], esi
    CallAt(c, 0x004B14F0, 0x004DBE14);  // 004DBE0F call 0x004B14F0
    c.eax = c.esp + 0x18u;  // 004DBE14 lea eax, [esp+0x18]
    Push(c, 0x832B28u);  // 004DBE18 push 0x832B28
    Push(c, c.eax);  // 004DBE1D push eax
    CallAt(c, 0x0011D7C0, 0x004DBE23);  // 004DBE1E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 004DBE23 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_004DBE00;  // 004DBE28 jz 0x004DBE00
    Push(c, 0x6EE43305u);  // 004DBE2A push 0x6EE43305
    Push(c, c.ebx);  // 004DBE2F push ebx
    CallAt(c, R32(0x9221A4u), 0x004DBE36);  // 004DBE30 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004DBE36 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 004DBE39 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 004DBE3D mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004DBE4A);  // 004DBE45 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 004DBE4A mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 004DBE4E pop edi
    c.esi = Pop(c);  // 004DBE4F pop esi
    W32(c.fs_base, c.ecx);  // 004DBE50 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004DBE57 pop ebx
    c.esp = c.esp + 0x44u;  // 004DBE58 add esp, 0x44
    return Ret(c);  // 004DBE5B ret
}

// BroLvl_tunisia_Event3FlakSuicide_WaitTill_4DD3C0 (004DD3C0): the texts event3_flak2_faketarget, targetname, event3_flaksuicide_node, JM6; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait, BroLvl_tunisia_WaitTill_4BED20, BroScr_Exploder, Scr_StartThread_ent_ent_TUNISIA, BroLvl_tunisia_RunOn_4B84F0; the script interface's 0x922188, 0x9221C4, 0x922214, 0x922210, 0x922540, 0x922928, 0x92216C, 0x922E0C, 0x9221A4, 0x922B20; an SEH frame
void BroLvl_tunisia_Event3FlakSuicide_WaitTill_4DD3C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004DD3C0 push 0xFFFFFFFF
    Push(c, 0x34571Eu);  // 004DD3C2 push 0x34571E
    c.eax = R32(c.fs_base);  // 004DD3C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004DD3CD push eax
    W32(c.fs_base, c.esp);  // 004DD3CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004DD3D5 sub esp, 0x10
    Push(c, c.ebx);  // 004DD3D8 push ebx
    Push(c, c.esi);  // 004DD3D9 push esi
    c.esi = R32(c.esp + 0x28u);  // 004DD3DA mov esi, [esp+0x28]
    Push(c, c.edi);  // 004DD3DE push edi
    Push(c, 0x6730AE8u);  // 004DD3DF push 0x6730AE8
    Push(c, c.esi);  // 004DD3E4 push esi
    CallAt(c, R32(0x922188u), 0x004DD3EB);  // 004DD3E5 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004DD3EB add esp, 0x08
    Push(c, 0x7FDB60u);  // 004DD3EE push 0x7FDB60
    c.ecx = c.esp + 0x30u;  // 004DD3F3 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x004DD3FC);  // 004DD3F7 call 0x0011EB50
    Push(c, 0x0u);  // 004DD3FC push 0x00
    Push(c, 0x0u);  // 004DD3FE push 0x00
    Push(c, 0x0u);  // 004DD400 push 0x00
    c.eax = c.esp + 0x38u;  // 004DD402 lea eax, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 004DD406 push 0xD786B4C
    Push(c, c.eax);  // 004DD40B push eax
    W32(c.esp + 0x38u, 0x0u);  // 004DD40C mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x004DD41A);  // 004DD414 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004DD41A or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004DD41D add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 004DD420 lea ecx, [esp+0x2C]
    c.ebx = c.eax;  // 004DD424 mov ebx, eax
    W32(c.esp + 0x24u, c.edi);  // 004DD426 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x004DD42F);  // 004DD42A call 0x0011D640
    Push(c, c.ebx);  // 004DD42F push ebx
    CallAt(c, R32(0x922214u), 0x004DD436);  // 004DD430 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004DD436 add esp, 0x04
    if (c.eax == 0) goto loc_004DD624;  // 004DD43B jz 0x004DD624
    c.eax = R32(0x921D6Cu);  // 004DD441 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004DD448 jz 0x004DD44F
        c.ecx = c.eax + 0x4u;  // 004DD44A lea ecx, [eax+0x04]
        goto loc_004DD451;  // 004DD44D jmp 0x004DD451
    }
    c.ecx = 0u;  // 004DD44F xor ecx, ecx
loc_004DD451:
    c.eax = 0x22C35715u;  // 004DD451 mov eax, 0x22C35715
    Push(c, c.eax);  // 004DD456 push eax
    Push(c, c.ecx);  // 004DD457 push ecx
    c.ecx = R32(c.ecx);  // 004DD458 mov ecx, [ecx]
    c.eax = c.esp;  // 004DD45A mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004DD45C mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 004DD460 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004DD467);  // 004DD462 call 0x0011E570
    c.edx = R32(0x921D6Cu);  // 004DD467 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8F4u);  // 004DD46D mov eax, [edx+0x8F4]
    Push(c, c.eax);  // 004DD473 push eax
    CallAt(c, R32(0x922210u), 0x004DD47A);  // 004DD474 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 004DD47A add esp, 0x0C
    if (c.eax == 0) {  // 004DD47F jnz 0x004DD49D
        Push(c, c.esi);  // 004DD481 push esi
        CallAt(c, R32(0x922540u), 0x004DD488);  // 004DD482 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004DD488 add esp, 0x04
        c.ecx = R32(c.esp + 0x1Cu);  // 004DD48B mov ecx, [esp+0x1C]
        W32(c.fs_base, c.ecx);  // 004DD48F mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 004DD496 pop edi
        c.esi = Pop(c);  // 004DD497 pop esi
        c.ebx = Pop(c);  // 004DD498 pop ebx
        c.esp = c.esp + 0x1Cu;  // 004DD499 add esp, 0x1C
        return Ret(c);  // 004DD49C ret
    }
    Push(c, 0x3FC00000u);  // 004DD49D push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x004DD4A7);  // 004DD4A2 call 0x0011E4F0
    Push(c, 0xCu);  // 004DD4A7 push 0x0C
    CallAt(c, R32(0x922928u), 0x004DD4AF);  // 004DD4A9 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 004DD4AF add esp, 0x08
    if (c.eax != 0) {  // 004DD4B4 jz 0x004DD4C8
        W32(c.eax, 0x7F5BA0u);  // 004DD4B6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4DD0D0u);  // 004DD4BC mov dword ptr [eax+0x04], 0x4DD0D0
        W32(c.eax + 0x8u, c.ebx);  // 004DD4C3 mov [eax+0x08], ebx
        goto loc_004DD4CA;  // 004DD4C6 jmp 0x004DD4CA
    }
    c.eax = 0u;  // 004DD4C8 xor eax, eax
loc_004DD4CA:
    Push(c, 0x0u);  // 004DD4CA push 0x00
    Push(c, c.eax);  // 004DD4CC push eax
    Push(c, c.ebx);  // 004DD4CD push ebx
    Push(c, 0x0u);  // 004DD4CE push 0x00
    Push(c, 0x0u);  // 004DD4D0 push 0x00
    Push(c, 0x0u);  // 004DD4D2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DD4DA);  // 004DD4D4 call [0x0092216C]
    Push(c, 0x1u);  // 004DD4DA push 0x01
    Push(c, c.esi);  // 004DD4DC push esi
    CallAt(c, R32(0x922E0Cu), 0x004DD4E3);  // 004DD4DD call [0x00922E0C]
    c.esp = c.esp + 0x1Cu;  // 004DD4E3 add esp, 0x1C
    W32(c.esp + 0x30u, c.esp);  // 004DD4E6 mov [esp+0x30], esp
    c.eax = c.esp;  // 004DD4EA mov eax, esp
    Push(c, c.ecx);  // 004DD4EC push ecx
    c.ecx = c.esp;  // 004DD4ED mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004DD4EF mov [esp+0x34], esp
    Push(c, 0x82DDA8u);  // 004DD4F3 push 0x82DDA8
    W32(c.eax, 0xAu);  // 004DD4F8 mov dword ptr [eax], 0x0A
    CallAt(c, 0x0011EB50, 0x004DD503);  // 004DD4FE call 0x0011EB50
    Push(c, c.ecx);  // 004DD503 push ecx
    c.ecx = c.esp;  // 004DD504 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004DD506 mov [esp+0x18], esp
    Push(c, 0x7FDB48u);  // 004DD50A push 0x7FDB48
    W32(c.esp + 0x34u, 0x1u);  // 004DD50F mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0011EB50, 0x004DD51C);  // 004DD517 call 0x0011EB50
    Push(c, c.ecx);  // 004DD51C push ecx
    c.eax = c.esp;  // 004DD51D mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004DD51F mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 004DD523 mov [eax], esi
    W32(c.esp + 0x34u, c.edi);  // 004DD525 mov [esp+0x34], edi
    CallAt(c, 0x004BED20, 0x004DD52E);  // 004DD529 call 0x004BED20
    c.eax = R32(0x921D6Cu);  // 004DD52E mov eax, [0x00921D6C]
    c.esp = c.esp + 0x10u;  // 004DD533 add esp, 0x10
    if (c.eax != 0) {  // 004DD538 jz 0x004DD53F
        c.eax = c.eax + 0x4u;  // 004DD53A add eax, 0x04
        goto loc_004DD541;  // 004DD53D jmp 0x004DD541
    }
    c.eax = 0u;  // 004DD53F xor eax, eax
loc_004DD541:
    c.eax = R32(c.eax);  // 004DD541 mov eax, [eax]
    Push(c, 0xC3EC9C1Au);  // 004DD543 push 0xC3EC9C1A
    Push(c, c.eax);  // 004DD548 push eax
    CallAt(c, R32(0x9221A4u), 0x004DD54F);  // 004DD549 call [0x009221A4]
    Push(c, 0x3E4CCCCDu);  // 004DD54F push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004DD559);  // 004DD554 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004DD559 mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004DD55E add esp, 0x0C
    if (c.eax != 0) {  // 004DD563 jz 0x004DD56A
        c.eax = c.eax + 0x4u;  // 004DD565 add eax, 0x04
        goto loc_004DD56C;  // 004DD568 jmp 0x004DD56C
    }
    c.eax = 0u;  // 004DD56A xor eax, eax
loc_004DD56C:
    c.edi = R32(c.eax);  // 004DD56C mov edi, [eax]
    Push(c, 0xCu);  // 004DD56E push 0x0C
    CallAt(c, R32(0x922928u), 0x004DD576);  // 004DD570 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004DD576 add esp, 0x04
    if (c.eax != 0) {  // 004DD57B jz 0x004DD58F
        W32(c.eax, 0x7F5BA0u);  // 004DD57D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B4DF0u);  // 004DD583 mov dword ptr [eax+0x04], 0x4B4DF0
        W32(c.eax + 0x8u, c.edi);  // 004DD58A mov [eax+0x08], edi
        goto loc_004DD591;  // 004DD58D jmp 0x004DD591
    }
    c.eax = 0u;  // 004DD58F xor eax, eax
loc_004DD591:
    Push(c, 0x0u);  // 004DD591 push 0x00
    Push(c, c.eax);  // 004DD593 push eax
    Push(c, c.edi);  // 004DD594 push edi
    Push(c, 0x0u);  // 004DD595 push 0x00
    Push(c, 0x0u);  // 004DD597 push 0x00
    Push(c, 0x0u);  // 004DD599 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004DD5A1);  // 004DD59B call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004DD5A1 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004DD5A6 add esp, 0x18
    if (c.eax != 0) {  // 004DD5AB jz 0x004DD5B2
        c.ecx = c.eax + 0x4u;  // 004DD5AD lea ecx, [eax+0x04]
        goto loc_004DD5B4;  // 004DD5B0 jmp 0x004DD5B4
    }
    c.ecx = 0u;  // 004DD5B2 xor ecx, ecx
loc_004DD5B4:
    Push(c, c.ecx);  // 004DD5B4 push ecx
    c.eax = c.esp;  // 004DD5B5 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004DD5B7 mov [esp+0x30], esp
    Push(c, c.ecx);  // 004DD5BB push ecx
    W32(c.eax, 0x12Fu);  // 004DD5BC mov dword ptr [eax], 0x12F
    c.ecx = R32(c.ecx);  // 004DD5C2 mov ecx, [ecx]
    c.eax = c.esp;  // 004DD5C4 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004DD5C6 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 004DD5CA mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x004DD5D1);  // 004DD5CC call 0x001A9BF0
    c.esp = c.esp + 0x4u;  // 004DD5D1 add esp, 0x04
    W32(c.esp + 0x30u, c.esp);  // 004DD5D4 mov [esp+0x30], esp
    c.eax = c.esp;  // 004DD5D8 mov eax, esp
    Push(c, c.ecx);  // 004DD5DA push ecx
    c.ecx = c.esp;  // 004DD5DB mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004DD5DD mov [esp+0x34], esp
    Push(c, 0x7FF400u);  // 004DD5E1 push 0x7FF400
    W32(c.eax, c.esi);  // 004DD5E6 mov [eax], esi
    CallAt(c, 0x0011EB50, 0x004DD5ED);  // 004DD5E8 call 0x0011EB50
    CallAt(c, 0x004BC8F0, 0x004DD5F2);  // 004DD5ED call 0x004BC8F0
    c.edx = c.esp + 0x18u;  // 004DD5F2 lea edx, [esp+0x18]
    Push(c, c.ebx);  // 004DD5F6 push ebx
    Push(c, c.edx);  // 004DD5F7 push edx
    CallAt(c, R32(0x922B20u), 0x004DD5FE);  // 004DD5F8 call [0x00922B20]
    c.edx = R32(c.eax);  // 004DD5FE mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 004DD600 add esp, 0x04
    c.ecx = c.esp;  // 004DD603 mov ecx, esp
    W32(c.ecx, c.edx);  // 004DD605 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 004DD607 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004DD60A mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 004DD60D mov [ecx+0x04], edx
    Push(c, c.ecx);  // 004DD610 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 004DD611 mov [ecx+0x08], eax
    c.eax = c.esp;  // 004DD614 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004DD616 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 004DD61A mov [eax], esi
    CallAt(c, 0x004B84F0, 0x004DD621);  // 004DD61C call 0x004B84F0
    c.esp = c.esp + 0x10u;  // 004DD621 add esp, 0x10
loc_004DD624:
    c.ecx = R32(c.esp + 0x1Cu);  // 004DD624 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 004DD628 pop edi
    c.esi = Pop(c);  // 004DD629 pop esi
    W32(c.fs_base, c.ecx);  // 004DD62A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004DD631 pop ebx
    c.esp = c.esp + 0x1Cu;  // 004DD632 add esp, 0x1C
    return Ret(c);  // 004DD635 ret
}

// BroLvl_tunisia_LevelScript_tunisia_InternalMain_RunOn_4E8AC0 (004E8AC0): the texts artist, cg_alttankcam, 8192, r_zfar, player_tank; calls Bro__load_gmi__main, Nop_0011FF70, BroLvl_tunisia_RegisterKeyE0710, BroLvl_tunisia_BuildHashMaps2_4E0AC0, BroLvl_tunisia_HalftrackDriverAnims, BroLvl_tunisia_HalftrackPassenger1Anims_4E2EE0, BroLvl_tunisia_HalftrackPassenger2Anims_4E3510, BroLvl_tunisia_HalftrackPassenger3Anims_4E3B40, BroLvl_tunisia_HalftrackPassenger4Anims_4E4170, BroLvl_tunisia_HalftrackPassenger5Anims_4E47A0, BroLvl_tunisia_RegisterHalftrackGunnerAnims, BroLvl_tunisia_LoadEventVehicleSets, BroLvl_tunisia_SetupTanks, BroLvl_tunisia_InitSkiptoCheckpoint, ScriptString_Equals, ScriptString_Copy, BroLvl_tunisia_HandleSkipto, BroLvl_tunisia_SkipToDropoff1_SkipToDropoff2, ScriptString_FromText, ScriptString_Release, PanzerIV_Init3, BroLvl_tunisia_Event2NoBacktrackOff, BroLvl_tunisia_SetupCrossroadsStart, BroLvl_tunisia_CrossroadsHalftrack; the script interface's 0x9222DC, 0x9222E4, 0x922A08, 0x922A10, 0x922A14, 0x922A18, 0x922A1C, 0x922A20, 0x922928, 0x92216C, 0x9221C4, 0x92252C; an SEH frame
void BroLvl_tunisia_LevelScript_tunisia_InternalMain_RunOn_4E8AC0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004E8AC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004E8AC6 push 0xFFFFFFFF
    Push(c, 0x345C1Cu);  // 004E8AC8 push 0x345C1C
    Push(c, c.eax);  // 004E8ACD push eax
    W32(c.fs_base, c.esp);  // 004E8ACE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004E8AD5 sub esp, 0x08
    Push(c, c.ebx);  // 004E8AD8 push ebx
    Push(c, c.esi);  // 004E8AD9 push esi
    Push(c, c.edi);  // 004E8ADA push edi
    Push(c, 0x7F4CC4u);  // 004E8ADB push 0x7F4CC4
    CallAt(c, R32(0x9222DCu), 0x004E8AE6);  // 004E8AE0 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 004E8AE6 add esp, 0x04
    if (c.eax == 0x1u) goto loc_004E8DC5;  // 004E8AEC jz 0x004E8DC5
    CallAt(c, 0x00148D10, 0x004E8AF7);  // 004E8AF2 call 0x00148D10
    CallAt(c, 0x0011FF70, 0x004E8AFC);  // 004E8AF7 call 0x0011FF70
    CallAt(c, 0x004E0710, 0x004E8B01);  // 004E8AFC call 0x004E0710
    CallAt(c, 0x004E0AC0, 0x004E8B06);  // 004E8B01 call 0x004E0AC0
    CallAt(c, 0x004E2AA0, 0x004E8B0B);  // 004E8B06 call 0x004E2AA0
    CallAt(c, 0x004E2EE0, 0x004E8B10);  // 004E8B0B call 0x004E2EE0
    CallAt(c, 0x004E3510, 0x004E8B15);  // 004E8B10 call 0x004E3510
    CallAt(c, 0x004E3B40, 0x004E8B1A);  // 004E8B15 call 0x004E3B40
    CallAt(c, 0x004E4170, 0x004E8B1F);  // 004E8B1A call 0x004E4170
    CallAt(c, 0x004E47A0, 0x004E8B24);  // 004E8B1F call 0x004E47A0
    CallAt(c, 0x004E4DD0, 0x004E8B29);  // 004E8B24 call 0x004E4DD0
    CallAt(c, 0x004B70A0, 0x004E8B2E);  // 004E8B29 call 0x004B70A0
    c.eax = R32(0x921D6Cu);  // 004E8B2E mov eax, [0x00921D6C]
    Push(c, 0x82E058u);  // 004E8B33 push 0x82E058
    c.ebx = 0u;  // 004E8B38 xor ebx, ebx
    Push(c, 0x7FF7C0u);  // 004E8B3A push 0x7FF7C0
    W8(c.eax + 0x920u, uint8_t((c.ebx & 0xFF)));  // 004E8B3F mov byte ptr [eax+0x920], bl
    CallAt(c, R32(0x9222E4u), 0x004E8B4B);  // 004E8B45 call [0x009222E4]
    Push(c, 0x83C354u);  // 004E8B4B push 0x83C354
    Push(c, 0x83C34Cu);  // 004E8B50 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x004E8B5B);  // 004E8B55 call [0x009222E4]
    Push(c, 0x45FA0000u);  // 004E8B5B push 0x45FA0000
    Push(c, 0x44160000u);  // 004E8B60 push 0x44160000
    CallAt(c, R32(0x922A08u), 0x004E8B6B);  // 004E8B65 call [0x00922A08]
    Push(c, 0x3EF8D4FEu);  // 004E8B6B push 0x3EF8D4FE
    Push(c, 0x3F028F5Cu);  // 004E8B70 push 0x3F028F5C
    Push(c, 0x3F039581u);  // 004E8B75 push 0x3F039581
    CallAt(c, R32(0x922A10u), 0x004E8B80);  // 004E8B7A call [0x00922A10]
    Push(c, 0x3F800000u);  // 004E8B80 push 0x3F800000
    CallAt(c, R32(0x922A14u), 0x004E8B8B);  // 004E8B85 call [0x00922A14]
    Push(c, 0x3F933333u);  // 004E8B8B push 0x3F933333
    CallAt(c, R32(0x922A18u), 0x004E8B96);  // 004E8B90 call [0x00922A18]
    Push(c, 0x3F666666u);  // 004E8B96 push 0x3F666666
    CallAt(c, R32(0x922A1Cu), 0x004E8BA1);  // 004E8B9B call [0x00922A1C]
    Push(c, 0x6u);  // 004E8BA1 push 0x06
    CallAt(c, R32(0x922A20u), 0x004E8BA9);  // 004E8BA3 call [0x00922A20]
    CallAt(c, 0x004CB970, 0x004E8BAE);  // 004E8BA9 call 0x004CB970
    c.ecx = c.esp + 0x40u;  // 004E8BAE lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004E8BB2 push ecx
    CallAt(c, 0x004B4420, 0x004E8BB8);  // 004E8BB3 call 0x004B4420
    c.edx = c.esp + 0x44u;  // 004E8BB8 lea edx, [esp+0x44]
    Push(c, 0x82DFEBu);  // 004E8BBC push 0x82DFEB
    Push(c, c.edx);  // 004E8BC1 push edx
    W32(c.esp + 0x5Cu, c.ebx);  // 004E8BC2 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D7C0, 0x004E8BCB);  // 004E8BC6 call 0x0011D7C0
    c.esp = c.esp + 0x40u;  // 004E8BCB add esp, 0x40
    if ((c.eax & 0xFF) == 0) {  // 004E8BD0 jnz 0x004E8BED
        Push(c, c.ecx);  // 004E8BD2 push ecx
        c.eax = c.esp + 0x10u;  // 004E8BD3 lea eax, [esp+0x10]
        c.ecx = c.esp;  // 004E8BD7 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 004E8BD9 mov [esp+0x14], esp
        Push(c, c.eax);  // 004E8BDD push eax
        CallAt(c, 0x0011D5E0, 0x004E8BE3);  // 004E8BDE call 0x0011D5E0
        CallAt(c, 0x004B4650, 0x004E8BE8);  // 004E8BE3 call 0x004B4650
        c.esp = c.esp + 0x4u;  // 004E8BE8 add esp, 0x04
        goto loc_004E8BF9;  // 004E8BEB jmp 0x004E8BF9
    }
    c.ecx = R32(0x921D6Cu);  // 004E8BED mov ecx, [0x00921D6C]
    W32(c.ecx + 0x8E8u, c.ebx);  // 004E8BF3 mov [ecx+0x8E8], ebx
loc_004E8BF9:
    c.eax = R32(0x921D6Cu);  // 004E8BF9 mov eax, [0x00921D6C]
    if (c.eax != c.ebx) {  // 004E8C00 jz 0x004E8C07
        c.eax = c.eax + 0x4u;  // 004E8C02 add eax, 0x04
        goto loc_004E8C09;  // 004E8C05 jmp 0x004E8C09
    }
    c.eax = 0u;  // 004E8C07 xor eax, eax
loc_004E8C09:
    c.esi = R32(c.eax);  // 004E8C09 mov esi, [eax]
    Push(c, 0xCu);  // 004E8C0B push 0x0C
    CallAt(c, R32(0x922928u), 0x004E8C13);  // 004E8C0D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E8C13 add esp, 0x04
    if (c.eax != c.ebx) {  // 004E8C18 jz 0x004E8C2C
        W32(c.eax, 0x7F5BA0u);  // 004E8C1A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CC810u);  // 004E8C20 mov dword ptr [eax+0x04], 0x4CC810
        W32(c.eax + 0x8u, c.esi);  // 004E8C27 mov [eax+0x08], esi
        goto loc_004E8C2E;  // 004E8C2A jmp 0x004E8C2E
    }
    c.eax = 0u;  // 004E8C2C xor eax, eax
loc_004E8C2E:
    Push(c, c.ebx);  // 004E8C2E push ebx
    Push(c, c.eax);  // 004E8C2F push eax
    Push(c, c.esi);  // 004E8C30 push esi
    Push(c, c.ebx);  // 004E8C31 push ebx
    Push(c, c.ebx);  // 004E8C32 push ebx
    Push(c, c.ebx);  // 004E8C33 push ebx
    CallAt(c, R32(0x92216Cu), 0x004E8C3A);  // 004E8C34 call [0x0092216C]
    c.edx = R32(0x921D6Cu);  // 004E8C3A mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x8E8u);  // 004E8C40 mov eax, [edx+0x8E8]
    c.ecx = 0u;  // 004E8C46 xor ecx, ecx
    c.esp = c.esp + 0x18u;  // 004E8C48 add esp, 0x18
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004E8C4D setnle cl
    c.eax = c.ecx;  // 004E8C50 mov eax, ecx
    if (c.eax != c.ebx) {  // 004E8C54 jz 0x004E8C60
        CallAt(c, 0x004DFED0, 0x004E8C5B);  // 004E8C56 call 0x004DFED0
        goto loc_004E8DB4;  // 004E8C5B jmp 0x004E8DB4
    }
    Push(c, 0x82DD9Cu);  // 004E8C60 push 0x82DD9C
    c.ecx = c.esp + 0x14u;  // 004E8C65 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004E8C6E);  // 004E8C69 call 0x0011EB50
    Push(c, c.ebx);  // 004E8C6E push ebx
    Push(c, c.ebx);  // 004E8C6F push ebx
    Push(c, c.ebx);  // 004E8C70 push ebx
    c.edx = c.esp + 0x1Cu;  // 004E8C71 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004E8C75 push 0xD786B4C
    Push(c, c.edx);  // 004E8C7A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004E8C7B mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x004E8C86);  // 004E8C80 call [0x009221C4]
    c.ecx = R32(0x921D6Cu);  // 004E8C86 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x6ECu, c.eax);  // 004E8C8C mov [ecx+0x6EC], eax
    c.esp = c.esp + 0x14u;  // 004E8C92 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004E8C95 lea ecx, [esp+0x10]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004E8C99 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x004E8CA2);  // 004E8C9D call 0x0011D640
    c.edx = R32(0x921D6Cu);  // 004E8CA2 mov edx, [0x00921D6C]
    Push(c, c.ecx);  // 004E8CA8 push ecx
    c.ecx = R32(c.edx + 0x6ECu);  // 004E8CA9 mov ecx, [edx+0x6EC]
    c.eax = c.esp;  // 004E8CAF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004E8CB1 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 004E8CB5 mov [eax], ecx
    CallAt(c, 0x001579D0, 0x004E8CBC);  // 004E8CB7 call 0x001579D0
    c.eax = R32(0x921D6Cu);  // 004E8CBC mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x7F8u);  // 004E8CC1 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x6ECu);  // 004E8CC7 mov eax, [eax+0x6EC]
    Push(c, c.ecx);  // 004E8CCD push ecx
    Push(c, c.eax);  // 004E8CCE push eax
    CallAt(c, R32(0x92252Cu), 0x004E8CD5);  // 004E8CCF call [0x0092252C]
    CallAt(c, 0x004C7360, 0x004E8CDA);  // 004E8CD5 call 0x004C7360
    c.eax = R32(0x921D6Cu);  // 004E8CDA mov eax, [0x00921D6C]
    c.esi = R32(c.eax + 0x7F8u);  // 004E8CDF mov esi, [eax+0x7F8]
    Push(c, 0x10u);  // 004E8CE5 push 0x10
    c.edi = c.eax + 0x6ECu;  // 004E8CE7 lea edi, [eax+0x6EC]
    CallAt(c, R32(0x922928u), 0x004E8CF3);  // 004E8CED call [0x00922928]
    c.esp = c.esp + 0x10u;  // 004E8CF3 add esp, 0x10
    if (c.eax != c.ebx) {  // 004E8CF8 jz 0x004E8D11
        W32(c.eax, 0x7F4A28u);  // 004E8CFA mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4BEA00u);  // 004E8D00 mov dword ptr [eax+0x04], 0x4BEA00
        W32(c.eax + 0x8u, c.esi);  // 004E8D07 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 004E8D0A mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 004E8D0C mov [eax+0x0C], edx
        goto loc_004E8D13;  // 004E8D0F jmp 0x004E8D13
    }
    c.eax = 0u;  // 004E8D11 xor eax, eax
loc_004E8D13:
    Push(c, c.ebx);  // 004E8D13 push ebx
    Push(c, c.eax);  // 004E8D14 push eax
    Push(c, c.esi);  // 004E8D15 push esi
    Push(c, c.ebx);  // 004E8D16 push ebx
    Push(c, c.ebx);  // 004E8D17 push ebx
    Push(c, c.ebx);  // 004E8D18 push ebx
    CallAt(c, R32(0x92216Cu), 0x004E8D1F);  // 004E8D19 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004E8D1F add esp, 0x18
    CallAt(c, 0x004C9D00, 0x004E8D27);  // 004E8D22 call 0x004C9D00
    c.eax = R32(0x921D6Cu);  // 004E8D27 mov eax, [0x00921D6C]
    if (c.eax != c.ebx) {  // 004E8D2E jz 0x004E8D35
        c.eax = c.eax + 0x4u;  // 004E8D30 add eax, 0x04
        goto loc_004E8D37;  // 004E8D33 jmp 0x004E8D37
    }
    c.eax = 0u;  // 004E8D35 xor eax, eax
loc_004E8D37:
    c.esi = R32(c.eax);  // 004E8D37 mov esi, [eax]
    Push(c, 0xCu);  // 004E8D39 push 0x0C
    CallAt(c, R32(0x922928u), 0x004E8D41);  // 004E8D3B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E8D41 add esp, 0x04
    if (c.eax != c.ebx) {  // 004E8D46 jz 0x004E8D5A
        W32(c.eax, 0x7F5BA0u);  // 004E8D48 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C74E0u);  // 004E8D4E mov dword ptr [eax+0x04], 0x4C74E0
        W32(c.eax + 0x8u, c.esi);  // 004E8D55 mov [eax+0x08], esi
        goto loc_004E8D5C;  // 004E8D58 jmp 0x004E8D5C
    }
    c.eax = 0u;  // 004E8D5A xor eax, eax
loc_004E8D5C:
    Push(c, c.ebx);  // 004E8D5C push ebx
    Push(c, c.eax);  // 004E8D5D push eax
    Push(c, c.esi);  // 004E8D5E push esi
    Push(c, c.ebx);  // 004E8D5F push ebx
    Push(c, c.ebx);  // 004E8D60 push ebx
    Push(c, c.ebx);  // 004E8D61 push ebx
    CallAt(c, R32(0x92216Cu), 0x004E8D68);  // 004E8D62 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004E8D68 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004E8D6D add esp, 0x18
    if (c.eax != c.ebx) {  // 004E8D72 jz 0x004E8D79
        c.eax = c.eax + 0x4u;  // 004E8D74 add eax, 0x04
        goto loc_004E8D7B;  // 004E8D77 jmp 0x004E8D7B
    }
    c.eax = 0u;  // 004E8D79 xor eax, eax
loc_004E8D7B:
    c.esi = R32(c.eax);  // 004E8D7B mov esi, [eax]
    Push(c, 0xCu);  // 004E8D7D push 0x0C
    CallAt(c, R32(0x922928u), 0x004E8D85);  // 004E8D7F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E8D85 add esp, 0x04
    if (c.eax != c.ebx) {  // 004E8D8A jz 0x004E8D9E
        W32(c.eax, 0x7F5BA0u);  // 004E8D8C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4BBA00u);  // 004E8D92 mov dword ptr [eax+0x04], 0x4BBA00
        W32(c.eax + 0x8u, c.esi);  // 004E8D99 mov [eax+0x08], esi
        goto loc_004E8DA0;  // 004E8D9C jmp 0x004E8DA0
    }
    c.eax = 0u;  // 004E8D9E xor eax, eax
loc_004E8DA0:
    Push(c, c.ebx);  // 004E8DA0 push ebx
    Push(c, c.eax);  // 004E8DA1 push eax
    Push(c, c.esi);  // 004E8DA2 push esi
    Push(c, c.ebx);  // 004E8DA3 push ebx
    Push(c, c.ebx);  // 004E8DA4 push ebx
    Push(c, c.ebx);  // 004E8DA5 push ebx
    CallAt(c, R32(0x92216Cu), 0x004E8DAC);  // 004E8DA6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004E8DAC add esp, 0x18
    CallAt(c, 0x004D67F0, 0x004E8DB4);  // 004E8DAF call 0x004D67F0
loc_004E8DB4:
    c.ecx = c.esp + 0xCu;  // 004E8DB4 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004E8DB8 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004E8DC5);  // 004E8DC0 call 0x0011D640
loc_004E8DC5:
    c.ecx = R32(c.esp + 0x14u);  // 004E8DC5 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 004E8DC9 pop edi
    c.esi = Pop(c);  // 004E8DCA pop esi
    W32(c.fs_base, c.ecx);  // 004E8DCB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004E8DD2 pop ebx
    c.esp = c.esp + 0x14u;  // 004E8DD3 add esp, 0x14
    return Ret(c);  // 004E8DD6 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B5530) { decomp::BroLvl_tunisia_Event6FakePlane_WaitFrames_4B5530(ctx); }
DECOMP_FUNC(004B7A70) { decomp::BroLvl_tunisia_StukaFlyby_Wait_4B7A70(ctx); }
DECOMP_FUNC(004BE1A0) { decomp::BroLvl_tunisia_Event6Vierling_WaitLoop_4BE1A0(ctx); }
DECOMP_FUNC(004BEEA0) { decomp::BroLvl_tunisia_KubelwagenDeath_RunOnLoop_4BEEA0(ctx); }
DECOMP_FUNC(004BFE69) { decomp::BroLvl_tunisia_CrossroadsIntGoal_WaitTillLoop_4BFE69(ctx); }
DECOMP_FUNC(004C1190) { decomp::BroLvl_tunisia_Event2PanzerschreckGuys_2_WaitLoop_4C1190(ctx); }
DECOMP_FUNC(004C1A10) { decomp::BroLvl_tunisia_Event3AlliedCharge_Wait_4C1A10(ctx); }
DECOMP_FUNC(004C3DD0) { decomp::BroLvl_tunisia_WaitLoop_4C3DD0(ctx); }
DECOMP_FUNC(004C5D40) { decomp::BroLvl_tunisia_RunOnLoop_4C5D40(ctx); }
DECOMP_FUNC(004CA12B) { decomp::BroLvl_tunisia_SetupCrossroadsStart_WaitLoop_4CA12B(ctx); }
DECOMP_FUNC(004CC2B0) { decomp::BroLvl_tunisia_Event2PanzerschreckGuys_WaitLoop_4CC2B0(ctx); }
DECOMP_FUNC(004CC5A0) { decomp::BroLvl_tunisia_WaitLoop_4CC5A0(ctx); }
DECOMP_FUNC(004CE760) { decomp::BroLvl_tunisia_WaitLoop_4CE760(ctx); }
DECOMP_FUNC(004CED00) { decomp::BroLvl_tunisia_WaitTillLoop_4CED00(ctx); }
DECOMP_FUNC(004D22D0) { decomp::BroLvl_tunisia_WaitTillLoop_4D22D0(ctx); }
DECOMP_FUNC(004D2540) { decomp::BroLvl_tunisia_WaitFramesLoop_4D2540(ctx); }
DECOMP_FUNC(004D4540) { decomp::BroLvl_tunisia_Event6TankDriver_WaitTill_4D4540(ctx); }
DECOMP_FUNC(004DBBD0) { decomp::BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBBD0(ctx); }
DECOMP_FUNC(004DD3C0) { decomp::BroLvl_tunisia_Event3FlakSuicide_WaitTill_4DD3C0(ctx); }
DECOMP_FUNC(004E8AC0) { decomp::BroLvl_tunisia_LevelScript_tunisia_InternalMain_RunOn_4E8AC0(ctx); }
