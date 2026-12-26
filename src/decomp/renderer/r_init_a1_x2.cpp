// renderer/r_init: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// ResourceManager_Construct (0028EC30)
// ResourceManager_Construct: the manager (esi) put on the registry (when it has room for 20), its vtable 0x838300;
// its three sub-managers (+4, +0x10, +0x1c) made the current texture, mesh and font managers (0x9025f0, 0x902a84,
// 0x902a80), each keeping the one before; four more lists' heads (+0x28, +0x34, +0x40, +0x4c) pushed onto the lists
// at 0x909830, 0x909828, 0x90982c and 0x909838; +0x58 and the 0x63 words after it cleared. eax the manager
void ResourceManager_Construct(X86Context& c) {
    W32(c.esi, 0x838220u);  // 0028EC30 mov dword ptr [esi], 0x838220
    c.eax = R32(0x9719F8u);  // 0028EC36 mov eax, [0x009719F8]
    if (int32_t(c.eax) < int32_t(0x14u)) {  // 0028EC3E jnl 0x0028EC4D
        W32(c.eax * 4 + 0x9719FCu, c.esi);  // 0028EC40 mov [eax*4+0x9719FC], esi
        W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 0028EC47 inc [0x009719F8]
    }
    Push(c, c.ebx);  // 0028EC4D push ebx
    W32(c.esi, 0x838300u);  // 0028EC4E mov dword ptr [esi], 0x838300
    Push(c, c.edi);  // 0028EC54 push edi
    c.edi = c.esi + 0x4u;  // 0028EC55 lea edi, [esi+0x04]
    c.ebx = 0u;  // 0028EC58 xor ebx, ebx
    W32(c.edi, 0x83813Cu);  // 0028EC5A mov dword ptr [edi], 0x83813C
    W8(c.edi + 0x8u, uint8_t((c.ebx & 0xFF)));  // 0028EC60 mov byte ptr [edi+0x08], bl
    W8(c.edi + 0x9u, uint8_t(0x1u));  // 0028EC63 mov byte ptr [edi+0x09], 0x01
    W8(c.edi + 0xAu, uint8_t((c.ebx & 0xFF)));  // 0028EC67 mov byte ptr [edi+0x0A], bl
    CallAt(c, 0x000633C0, 0x0028EC6F);  // 0028EC6A call 0x000633C0
    Push(c, c.edi);  // 0028EC6F push edi
    W32(c.edi + 0x4u, c.eax);  // 0028EC70 mov [edi+0x04], eax
    CallAt(c, 0x000633B0, 0x0028EC78);  // 0028EC73 call 0x000633B0
    c.edi = c.esi + 0x10u;  // 0028EC78 lea edi, [esi+0x10]
    W32(c.edi, 0x838184u);  // 0028EC7B mov dword ptr [edi], 0x838184
    W8(c.edi + 0x8u, uint8_t((c.ebx & 0xFF)));  // 0028EC81 mov byte ptr [edi+0x08], bl
    W8(c.edi + 0x9u, uint8_t(0x1u));  // 0028EC84 mov byte ptr [edi+0x09], 0x01
    W8(c.edi + 0xAu, uint8_t((c.ebx & 0xFF)));  // 0028EC88 mov byte ptr [edi+0x0A], bl
    CallAt(c, 0x000673D0, 0x0028EC90);  // 0028EC8B call 0x000673D0
    Push(c, c.edi);  // 0028EC90 push edi
    W32(c.edi + 0x4u, c.eax);  // 0028EC91 mov [edi+0x04], eax
    CallAt(c, 0x000673C0, 0x0028EC99);  // 0028EC94 call 0x000673C0
    c.edi = c.esi + 0x1Cu;  // 0028EC99 lea edi, [esi+0x1C]
    W32(c.edi, 0x8382B8u);  // 0028EC9C mov dword ptr [edi], 0x8382B8
    W8(c.edi + 0x8u, uint8_t((c.ebx & 0xFF)));  // 0028ECA2 mov byte ptr [edi+0x08], bl
    W8(c.edi + 0x9u, uint8_t(0x1u));  // 0028ECA5 mov byte ptr [edi+0x09], 0x01
    W8(c.edi + 0xAu, uint8_t((c.ebx & 0xFF)));  // 0028ECA9 mov byte ptr [edi+0x0A], bl
    CallAt(c, 0x000673F0, 0x0028ECB1);  // 0028ECAC call 0x000673F0
    Push(c, c.edi);  // 0028ECB1 push edi
    W32(c.edi + 0x4u, c.eax);  // 0028ECB2 mov [edi+0x04], eax
    CallAt(c, 0x000673E0, 0x0028ECBA);  // 0028ECB5 call 0x000673E0
    c.ecx = R32(0x909830u);  // 0028ECBA mov ecx, [0x00909830]
    c.edx = R32(0x909828u);  // 0028ECC0 mov edx, [0x00909828]
    W32(c.esi + 0x2Cu, c.ecx);  // 0028ECC6 mov [esi+0x2C], ecx
    c.ecx = R32(0x90982Cu);  // 0028ECC9 mov ecx, [0x0090982C]
    W8(c.esi + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0028ECCF mov byte ptr [esi+0x30], bl
    W8(c.esi + 0x32u, uint8_t((c.ebx & 0xFF)));  // 0028ECD2 mov byte ptr [esi+0x32], bl
    W32(c.esi + 0x28u, 0x83824Cu);  // 0028ECD5 mov dword ptr [esi+0x28], 0x83824C
    W8(c.esi + 0x31u, uint8_t(0x1u));  // 0028ECDC mov byte ptr [esi+0x31], 0x01
    W8(c.esi + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0028ECE0 mov byte ptr [esi+0x3C], bl
    W8(c.esi + 0x3Eu, uint8_t((c.ebx & 0xFF)));  // 0028ECE3 mov byte ptr [esi+0x3E], bl
    W32(c.esi + 0x38u, c.edx);  // 0028ECE6 mov [esi+0x38], edx
    c.edx = R32(0x909838u);  // 0028ECE9 mov edx, [0x00909838]
    W32(c.esi + 0x34u, 0x838118u);  // 0028ECEF mov dword ptr [esi+0x34], 0x838118
    W8(c.esi + 0x3Du, uint8_t(0x1u));  // 0028ECF6 mov byte ptr [esi+0x3D], 0x01
    c.eax = c.esi + 0x28u;  // 0028ECFA lea eax, [esi+0x28]
    W32(0x909830u, c.eax);  // 0028ECFD mov [0x00909830], eax
    c.eax = c.esi + 0x34u;  // 0028ED02 lea eax, [esi+0x34]
    W8(c.esi + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0028ED05 mov byte ptr [esi+0x48], bl
    W8(c.esi + 0x4Au, uint8_t((c.ebx & 0xFF)));  // 0028ED08 mov byte ptr [esi+0x4A], bl
    W32(c.esi + 0x44u, c.ecx);  // 0028ED0B mov [esi+0x44], ecx
    W32(c.esi + 0x40u, 0x8382DCu);  // 0028ED0E mov dword ptr [esi+0x40], 0x8382DC
    W8(c.esi + 0x49u, uint8_t(0x1u));  // 0028ED15 mov byte ptr [esi+0x49], 0x01
    W32(0x909828u, c.eax);  // 0028ED19 mov [0x00909828], eax
    c.eax = c.esi + 0x40u;  // 0028ED1E lea eax, [esi+0x40]
    W32(0x90982Cu, c.eax);  // 0028ED21 mov [0x0090982C], eax
    c.eax = c.esi + 0x4Cu;  // 0028ED26 lea eax, [esi+0x4C]
    W8(c.eax + 0x8u, uint8_t((c.ebx & 0xFF)));  // 0028ED29 mov byte ptr [eax+0x08], bl
    W8(c.eax + 0xAu, uint8_t((c.ebx & 0xFF)));  // 0028ED2C mov byte ptr [eax+0x0A], bl
    W32(c.eax, 0x8381A8u);  // 0028ED2F mov dword ptr [eax], 0x8381A8
    W8(c.eax + 0x9u, uint8_t(0x1u));  // 0028ED35 mov byte ptr [eax+0x09], 0x01
    W32(c.eax + 0x4u, c.edx);  // 0028ED39 mov [eax+0x04], edx
    W32(0x909838u, c.eax);  // 0028ED3C mov [0x00909838], eax
    c.eax = 0u;  // 0028ED41 xor eax, eax
    c.esp = c.esp + 0xCu;  // 0028ED43 add esp, 0x0C
    W32(c.esi + 0x58u, c.ebx);  // 0028ED46 mov [esi+0x58], ebx
    c.edi = c.esi + 0x5Cu;  // 0028ED49 lea edi, [esi+0x5C]
    c.ecx = 0x63u;  // 0028ED4C mov ecx, 0x63
    x86_rep_stos(c, kernel::g_base, 4);  // 0028ED51 rep stosd
    c.edi = Pop(c);  // 0028ED53 pop edi
    c.eax = c.esi;  // 0028ED54 mov eax, esi
    c.ebx = Pop(c);  // 0028ED56 pop ebx
    return Ret(c);  // 0028ED57 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0028EC30) { decomp::exact::ResourceManager_Construct(ctx); }
