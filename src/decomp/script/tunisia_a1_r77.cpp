// script / TUNISIA mission section, agent 1 round 77: tunisia level script functions (one per code shape; the functions of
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

// BroLvl_tunisia_WaitLoop_4B77A0 (004B77A0): the texts death; calls Scr_EndOnString, ScrNative_VecScale, Scr_Wait; the script interface's 0x9228D0, 0x922BA0, 0x922290, 0x922B20, 0x9228C8; a loop
void BroLvl_tunisia_WaitLoop_4B77A0(X86Context& c) {
    c.esp = c.esp - 0x60u;  // 004B77A0 sub esp, 0x60
    LoadSS(c, 0, R32(0x922EB8u));  // 004B77A3 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 004B77AB push esi
    c.esi = R32(c.esp + 0x68u);  // 004B77AC mov esi, [esp+0x68]
    Push(c, c.edi);  // 004B77B0 push edi
    Push(c, 0x831F60u);  // 004B77B1 push 0x831F60
    Push(c, c.ecx);  // 004B77B6 push ecx
    c.eax = c.esp;  // 004B77B7 mov eax, esp
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004B77B9 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004B77BF movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004B77C5 movss [esp+0x18], xmm0
    W32(c.eax, c.esi);  // 004B77CB mov [eax], esi
    CallAt(c, 0x0011D930, 0x004B77D2);  // 004B77CD call 0x0011D930
    Push(c, c.esi);  // 004B77D2 push esi
    CallAt(c, R32(0x9228D0u), 0x004B77D9);  // 004B77D3 call [0x009228D0]
    c.esp = c.esp + 0xCu;  // 004B77D9 add esp, 0x0C
    c.edi = 0x8u;  // 004B77DC mov edi, 0x08
loc_004B77E1:
    c.eax = c.esp + 0x44u;  // 004B77E1 lea eax, [esp+0x44]
    Push(c, c.esi);  // 004B77E5 push esi
    Push(c, c.eax);  // 004B77E6 push eax
    CallAt(c, R32(0x922BA0u), 0x004B77ED);  // 004B77E7 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004B77ED mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 004B77EF movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x40u, c.ecx);  // 004B77F7 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 004B77FB mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 004B77FE mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 004B7802 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 004B7805 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004B7809 push ecx
    c.edx = c.esp + 0x20u;  // 004B780A lea edx, [esp+0x20]
    Push(c, c.edx);  // 004B780E push edx
    W32(c.esp + 0x50u, c.eax);  // 004B780F mov [esp+0x50], eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004B7813 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004B7819 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004B781F movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922290u), 0x004B782B);  // 004B7825 call [0x00922290]
    c.eax = R32(c.esp + 0x24u);  // 004B782B mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 004B782F mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 004B7833 mov edx, [esp+0x2C]
    LoadSS(c, 0, R32(0x7D17B4u));  // 004B7837 movss xmm0, dword ptr [0x007D17B4]
    W32(c.esp + 0x18u, c.eax);  // 004B783F mov [esp+0x18], eax
    c.esp = c.esp + 0xCu;  // 004B7843 add esp, 0x0C
    W32(c.esp + 0x10u, c.ecx);  // 004B7846 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 004B784A mov [esp+0x14], edx
    c.eax = c.esp;  // 004B784E mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 004B7850 movss [eax], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 004B7854 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x10u);  // 004B7858 mov edx, [esp+0x10]
    c.esp = c.esp - 0xCu;  // 004B785C sub esp, 0x0C
    c.eax = c.esp;  // 004B785F mov eax, esp
    W32(c.eax, c.ecx);  // 004B7861 mov [eax], ecx
    c.ecx = R32(c.esp + 0x20u);  // 004B7863 mov ecx, [esp+0x20]
    W32(c.eax + 0x4u, c.edx);  // 004B7867 mov [eax+0x04], edx
    c.edx = c.esp + 0x60u;  // 004B786A lea edx, [esp+0x60]
    Push(c, c.edx);  // 004B786E push edx
    W32(c.eax + 0x8u, c.ecx);  // 004B786F mov [eax+0x08], ecx
    CallAt(c, 0x00182270, 0x004B7877);  // 004B7872 call 0x00182270
    c.ecx = R32(c.eax);  // 004B7877 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 004B7879 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004B787D mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 004B7880 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 004B7884 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x70u;  // 004B7887 lea ecx, [esp+0x70]
    Push(c, c.esi);  // 004B788B push esi
    Push(c, c.ecx);  // 004B788C push ecx
    W32(c.esp + 0x2Cu, c.eax);  // 004B788D mov [esp+0x2C], eax
    CallAt(c, R32(0x922B20u), 0x004B7897);  // 004B7891 call [0x00922B20]
    c.edx = R32(c.eax);  // 004B7897 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 004B7899 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 004B789C mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x8u);  // 004B78A0 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 004B78A3 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 004B78A9 addss xmm0, [esp+0x24]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004B78AF movss [esp+0x48], xmm0
    c.eax = R32(c.esp + 0x48u);  // 004B78B5 mov eax, [esp+0x48]
    W32(c.esp + 0x40u, c.ecx);  // 004B78B9 mov [esp+0x40], ecx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 004B78BD movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 004B78C3 addss xmm0, [esp+0x28]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004B78C9 movss [esp+0x4C], xmm0
    c.ecx = R32(c.esp + 0x4Cu);  // 004B78CF mov ecx, [esp+0x4C]
    W32(c.esp + 0x44u, c.edx);  // 004B78D3 mov [esp+0x44], edx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 004B78D7 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 004B78DD addss xmm0, [esp+0x2C]
    W32(c.esp + 0x24u, c.eax);  // 004B78E3 mov [esp+0x24], eax
    c.eax = c.esp + 0x24u;  // 004B78E7 lea eax, [esp+0x24]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004B78EB movss [esp+0x50], xmm0
    c.edx = R32(c.esp + 0x50u);  // 004B78F1 mov edx, [esp+0x50]
    Push(c, c.eax);  // 004B78F5 push eax
    Push(c, c.esi);  // 004B78F6 push esi
    W32(c.esp + 0x30u, c.ecx);  // 004B78F7 mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 004B78FB mov [esp+0x34], edx
    CallAt(c, R32(0x9228C8u), 0x004B7905);  // 004B78FF call [0x009228C8]
    Push(c, 0x3F000000u);  // 004B7905 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004B790F);  // 004B790A call 0x0011E4F0
    c.esp = c.esp + 0x28u;  // 004B790F add esp, 0x28
    c.edi = c.edi - 1u;  // 004B7912 dec edi
    if (c.edi != 0) goto loc_004B77E1;  // 004B7913 jnz 0x004B77E1
    Push(c, c.esi);  // 004B7919 push esi
    CallAt(c, R32(0x9228D0u), 0x004B7920);  // 004B791A call [0x009228D0]
    c.esp = c.esp + 0x4u;  // 004B7920 add esp, 0x04
    c.edi = Pop(c);  // 004B7923 pop edi
    c.esi = Pop(c);  // 004B7924 pop esi
    c.esp = c.esp + 0x60u;  // 004B7925 add esp, 0x60
    return Ret(c);  // 004B7928 ret
}

// BroLvl_tunisia_DestroyObject_Wait_4B8740 (004B8740): the texts tunisia_utility::DestroyObject; calls Scr_HashName, ScrHandle_GetString2B48, ScriptString_Release, BroLvl_tunisia_PlayBarrelImpact, Scr_Wait, Scr_WaitFrames; the script interface's 0x9221C0, 0x9221C4, 0x922214, 0x922540, 0x922B20, 0x922428; an SEH frame
void BroLvl_tunisia_DestroyObject_Wait_4B8740(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004B8740 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004B8746 push 0xFFFFFFFF
    Push(c, 0x3439CAu);  // 004B8748 push 0x3439CA
    Push(c, c.eax);  // 004B874D push eax
    W32(c.fs_base, c.esp);  // 004B874E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004B8755 sub esp, 0x1C
    Push(c, c.ebx);  // 004B8758 push ebx
    Push(c, c.esi);  // 004B8759 push esi
    Push(c, c.edi);  // 004B875A push edi
    c.eax = c.esp + 0xCu;  // 004B875B lea eax, [esp+0x0C]
    Push(c, 0x7FD540u);  // 004B875F push 0x7FD540
    Push(c, c.eax);  // 004B8764 push eax
    CallAt(c, 0x0011D890, 0x004B876A);  // 004B8765 call 0x0011D890
    c.eax = R32(c.eax);  // 004B876A mov eax, [eax]
    c.esi = R32(c.esp + 0x40u);  // 004B876C mov esi, [esp+0x40]
    Push(c, c.eax);  // 004B8770 push eax
    Push(c, 0xE2A210CFu);  // 004B8771 push 0xE2A210CF
    Push(c, c.esi);  // 004B8776 push esi
    CallAt(c, R32(0x9221C0u), 0x004B877D);  // 004B8777 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 004B877D add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004B8780 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004B8784 push ecx
    c.ecx = c.esp + 0x3Cu;  // 004B8785 lea ecx, [esp+0x3C]
    CallAt(c, 0x00119E50, 0x004B878E);  // 004B8789 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 004B8791 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 004B8795 setz bl
    CallAt(c, 0x0011D640, 0x004B879D);  // 004B8798 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_004B8863;  // 004B879F jnz 0x004B8863
    c.edx = c.esp + 0xCu;  // 004B87A5 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004B87A9 push edx
    c.ecx = c.esp + 0x3Cu;  // 004B87AA lea ecx, [esp+0x3C]
    CallAt(c, 0x00119E50, 0x004B87B3);  // 004B87AE call 0x00119E50
    Push(c, 0x0u);  // 004B87B3 push 0x00
    Push(c, 0x0u);  // 004B87B5 push 0x00
    Push(c, 0x0u);  // 004B87B7 push 0x00
    Push(c, 0xD786B4Cu);  // 004B87B9 push 0xD786B4C
    Push(c, c.eax);  // 004B87BE push eax
    W32(c.esp + 0x44u, 0x0u);  // 004B87BF mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x004B87CD);  // 004B87C7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004B87CD add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004B87D0 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 004B87D4 mov edi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004B87D6 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B87E3);  // 004B87DE call 0x0011D640
    Push(c, c.edi);  // 004B87E3 push edi
    CallAt(c, R32(0x922214u), 0x004B87EA);  // 004B87E4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004B87EA add esp, 0x04
    if (c.eax == 0) goto loc_004B8863;  // 004B87EF jz 0x004B8863
    Push(c, c.ecx);  // 004B87F1 push ecx
    c.eax = c.esp;  // 004B87F2 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004B87F4 mov [esp+0x10], esp
    Push(c, c.eax);  // 004B87F8 push eax
    c.ecx = c.esp + 0x40u;  // 004B87F9 lea ecx, [esp+0x40]
    CallAt(c, 0x00119E50, 0x004B8802);  // 004B87FD call 0x00119E50
    CallAt(c, 0x004B8450, 0x004B8807);  // 004B8802 call 0x004B8450
    Push(c, 0x3E4CCCCDu);  // 004B8807 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004B8811);  // 004B880C call 0x0011E4F0
    Push(c, c.edi);  // 004B8811 push edi
    CallAt(c, R32(0x922540u), 0x004B8818);  // 004B8812 call [0x00922540]
    Push(c, 0x0u);  // 004B8818 push 0x00
    CallAt(c, 0x0011E540, 0x004B881F);  // 004B881A call 0x0011E540
    c.ecx = c.esp + 0x2Cu;  // 004B881F lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 004B8823 push esi
    Push(c, c.ecx);  // 004B8824 push ecx
    CallAt(c, R32(0x922B20u), 0x004B882B);  // 004B8825 call [0x00922B20]
    c.edx = R32(c.eax);  // 004B882B mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 004B882D mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 004B8831 mov ecx, [eax+0x04]
    Push(c, 0x42480000u);  // 004B8834 push 0x42480000
    W32(c.esp + 0x30u, c.ecx);  // 004B8839 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 004B883D mov edx, [eax+0x08]
    Push(c, 0x437A0000u);  // 004B8840 push 0x437A0000
    c.eax = c.esp + 0x30u;  // 004B8845 lea eax, [esp+0x30]
    Push(c, 0x43400000u);  // 004B8849 push 0x43400000
    Push(c, c.eax);  // 004B884E push eax
    W32(c.esp + 0x40u, c.edx);  // 004B884F mov [esp+0x40], edx
    CallAt(c, R32(0x922428u), 0x004B8859);  // 004B8853 call [0x00922428]
    Push(c, c.esi);  // 004B8859 push esi
    CallAt(c, R32(0x922540u), 0x004B8860);  // 004B885A call [0x00922540]
    c.esp = c.esp + 0x2Cu;  // 004B8860 add esp, 0x2C
loc_004B8863:
    c.ecx = R32(c.esp + 0x28u);  // 004B8863 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 004B8867 pop edi
    c.esi = Pop(c);  // 004B8868 pop esi
    W32(c.fs_base, c.ecx);  // 004B8869 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B8870 pop ebx
    c.esp = c.esp + 0x28u;  // 004B8871 add esp, 0x28
    return Ret(c);  // 004B8874 ret
}

// BroLvl_tunisia_WaitFramesLoop_4B8C70 (004B8C70): the texts r_zfar; calls ScrString_FromIntB, ScriptString_Release, Scr_WaitFrames; the script interface's 0x9222DC, 0x9222E4; a loop; an SEH frame
void BroLvl_tunisia_WaitFramesLoop_4B8C70(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004B8C70 push 0xFFFFFFFF
    Push(c, 0x343A30u);  // 004B8C72 push 0x343A30
    c.eax = R32(c.fs_base);  // 004B8C77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B8C7D push eax
    W32(c.fs_base, c.esp);  // 004B8C7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B8C85 push ecx
    Push(c, c.esi);  // 004B8C86 push esi
    Push(c, c.edi);  // 004B8C87 push edi
    Push(c, 0x83C34Cu);  // 004B8C88 push 0x83C34C
    CallAt(c, R32(0x9222DCu), 0x004B8C93);  // 004B8C8D call [0x009222DC]
    c.edi = R32(c.esp + 0x24u);  // 004B8C93 mov edi, [esp+0x24]
    c.esi = c.eax;  // 004B8C97 mov esi, eax
    c.eax = 0u;  // 004B8C99 xor eax, eax
    c.esp = c.esp + 0x4u;  // 004B8C9B add esp, 0x04
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 004B8CA0 setnle al
    if (c.eax == 0) goto loc_004B8D17;  // 004B8CA5 jz 0x004B8D17
    c.eax = 0u;  // 004B8CA7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 004B8CAB setl al
    if (c.eax == 0) goto loc_004B8D72;  // 004B8CB0 jz 0x004B8D72
loc_004B8CB6:
    Push(c, c.esi);  // 004B8CB6 push esi
    c.ecx = c.esp + 0x24u;  // 004B8CB7 lea ecx, [esp+0x24]
    CallAt(c, 0x0011DF90, 0x004B8CC0);  // 004B8CBB call 0x0011DF90
    c.eax = R32(c.eax);  // 004B8CC0 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 004B8CC4 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) {  // 004B8CCC jz 0x004B8CD3
        c.eax = c.eax + 0x6u;  // 004B8CCE add eax, 0x06
        goto loc_004B8CD5;  // 004B8CD1 jmp 0x004B8CD5
    }
    c.eax = 0u;  // 004B8CD3 xor eax, eax
loc_004B8CD5:
    Push(c, c.eax);  // 004B8CD5 push eax
    Push(c, 0x83C34Cu);  // 004B8CD6 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x004B8CE1);  // 004B8CDB call [0x009222E4]
    c.esp = c.esp + 0x8u;  // 004B8CE1 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004B8CE4 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B8CE8 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B8CF5);  // 004B8CF0 call 0x0011D640
    Push(c, 0x0u);  // 004B8CF5 push 0x00
    CallAt(c, 0x0011E540, 0x004B8CFC);  // 004B8CF7 call 0x0011E540
    c.esi = c.esi + 0x48u;  // 004B8CFC add esi, 0x48
    c.esp = c.esp + 0x4u;  // 004B8CFF add esp, 0x04
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_004B8CB6;  // 004B8D04 jl 0x004B8CB6
    c.edi = Pop(c);  // 004B8D06 pop edi
    c.esi = Pop(c);  // 004B8D07 pop esi
    c.ecx = R32(c.esp + 0x4u);  // 004B8D08 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004B8D0C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B8D13 add esp, 0x10
    return Ret(c);  // 004B8D16 ret
loc_004B8D17:
    c.eax = 0u;  // 004B8D17 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.edi)) ? 1u : 0u);  // 004B8D1B setnle al
    if (c.eax == 0) goto loc_004B8D72;  // 004B8D20 jz 0x004B8D72
loc_004B8D22:
    Push(c, c.esi);  // 004B8D22 push esi
    c.ecx = c.esp + 0xCu;  // 004B8D23 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011DF90, 0x004B8D2C);  // 004B8D27 call 0x0011DF90
    c.eax = R32(c.eax);  // 004B8D2C mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 004B8D30 mov dword ptr [esp+0x14], 0x01
    if (ua != 0) {  // 004B8D38 jz 0x004B8D3F
        c.eax = c.eax + 0x6u;  // 004B8D3A add eax, 0x06
        goto loc_004B8D41;  // 004B8D3D jmp 0x004B8D41
    }
    c.eax = 0u;  // 004B8D3F xor eax, eax
loc_004B8D41:
    Push(c, c.eax);  // 004B8D41 push eax
    Push(c, 0x83C34Cu);  // 004B8D42 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x004B8D4D);  // 004B8D47 call [0x009222E4]
    c.esp = c.esp + 0x8u;  // 004B8D4D add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004B8D50 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B8D54 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B8D61);  // 004B8D5C call 0x0011D640
    Push(c, 0x0u);  // 004B8D61 push 0x00
    CallAt(c, 0x0011E540, 0x004B8D68);  // 004B8D63 call 0x0011E540
    c.esi = c.esi - 0x48u;  // 004B8D68 sub esi, 0x48
    c.esp = c.esp + 0x4u;  // 004B8D6B add esp, 0x04
    if (int32_t(c.esi) > int32_t(c.edi)) goto loc_004B8D22;  // 004B8D70 jnle 0x004B8D22
loc_004B8D72:
    c.ecx = R32(c.esp + 0xCu);  // 004B8D72 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 004B8D76 pop edi
    c.esi = Pop(c);  // 004B8D77 pop esi
    W32(c.fs_base, c.ecx);  // 004B8D78 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B8D7F add esp, 0x10
    return Ret(c);  // 004B8D82 ret
}

// BroLvl_tunisia__crossroads_DestroyBuilding_Wait_4BAFF0 (004BAFF0): the texts tunisia::crossroads_DestroyBuilding, crossroads_buildingdust, crossroads_rifle_roof_guy; calls Scr_HashName, ScriptString_FromText, BroLvl_tunisia_PlayBuildingExplodeSounds, Scr_Wait, BroScr_Exploder, ScriptString_Release, BroLvl_tunisia_RunOn_4B85E0; the script interface's 0x9221C0, 0x9221C4, 0x922214; an SEH frame
void BroLvl_tunisia__crossroads_DestroyBuilding_Wait_4BAFF0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BAFF0 push 0xFFFFFFFF
    Push(c, 0x343A42u);  // 004BAFF2 push 0x343A42
    c.eax = R32(c.fs_base);  // 004BAFF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BAFFD push eax
    W32(c.fs_base, c.esp);  // 004BAFFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004BB005 sub esp, 0x10
    Push(c, c.esi);  // 004BB008 push esi
    c.eax = c.esp + 0x4u;  // 004BB009 lea eax, [esp+0x04]
    Push(c, 0x7FD6B8u);  // 004BB00D push 0x7FD6B8
    Push(c, c.eax);  // 004BB012 push eax
    CallAt(c, 0x0011D890, 0x004BB018);  // 004BB013 call 0x0011D890
    c.eax = R32(c.eax);  // 004BB018 mov eax, [eax]
    c.ecx = R32(c.esp + 0x2Cu);  // 004BB01A mov ecx, [esp+0x2C]
    Push(c, c.eax);  // 004BB01E push eax
    Push(c, 0xE2A210CFu);  // 004BB01F push 0xE2A210CF
    Push(c, c.ecx);  // 004BB024 push ecx
    CallAt(c, R32(0x9221C0u), 0x004BB02B);  // 004BB025 call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 004BB02B add esp, 0x10
    c.ecx = c.esp;  // 004BB02E mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BB030 mov [esp+0x08], esp
    Push(c, 0x7FD6A0u);  // 004BB034 push 0x7FD6A0
    CallAt(c, 0x0011EB50, 0x004BB03E);  // 004BB039 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BB043);  // 004BB03E call 0x004B8370
    c.edx = R32(0x921D6Cu);  // 004BB043 mov edx, [0x00921D6C]
    c.esi = 0u;  // 004BB049 xor esi, esi
    Push(c, 0x3E4CCCCDu);  // 004BB04B push 0x3E4CCCCD
    W32(c.edx + 0x8D8u, c.esi);  // 004BB050 mov [edx+0x8D8], esi
    CallAt(c, 0x0011E4F0, 0x004BB05B);  // 004BB056 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004BB05B mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BB060 add esp, 0x08
    if (c.eax != c.esi) {  // 004BB065 jz 0x004BB06C
        c.ecx = c.eax + 0x4u;  // 004BB067 lea ecx, [eax+0x04]
        goto loc_004BB06E;  // 004BB06A jmp 0x004BB06E
    }
    c.ecx = 0u;  // 004BB06C xor ecx, ecx
loc_004BB06E:
    Push(c, c.ecx);  // 004BB06E push ecx
    c.eax = c.esp;  // 004BB06F mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004BB071 mov [esp+0x08], esp
    Push(c, c.ecx);  // 004BB075 push ecx
    W32(c.eax, 0x64u);  // 004BB076 mov dword ptr [eax], 0x64
    c.ecx = R32(c.ecx);  // 004BB07C mov ecx, [ecx]
    c.eax = c.esp;  // 004BB07E mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004BB080 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004BB084 mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x004BB08B);  // 004BB086 call 0x001A9BF0
    c.esp = c.esp + 0x8u;  // 004BB08B add esp, 0x08
    Push(c, 0x7FD684u);  // 004BB08E push 0x7FD684
    c.ecx = c.esp + 0x8u;  // 004BB093 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004BB09C);  // 004BB097 call 0x0011EB50
    Push(c, c.esi);  // 004BB09C push esi
    Push(c, c.esi);  // 004BB09D push esi
    Push(c, c.esi);  // 004BB09E push esi
    c.edx = c.esp + 0x10u;  // 004BB09F lea edx, [esp+0x10]
    Push(c, 0x2D36ED4Eu);  // 004BB0A3 push 0x2D36ED4E
    Push(c, c.edx);  // 004BB0A8 push edx
    W32(c.esp + 0x30u, c.esi);  // 004BB0A9 mov [esp+0x30], esi
    CallAt(c, R32(0x9221C4u), 0x004BB0B3);  // 004BB0AD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BB0B3 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004BB0B6 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004BB0BA mov esi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004BB0BC mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BB0C9);  // 004BB0C4 call 0x0011D640
    Push(c, c.esi);  // 004BB0C9 push esi
    CallAt(c, R32(0x922214u), 0x004BB0D0);  // 004BB0CA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BB0D0 add esp, 0x04
    if (c.eax != 0) {  // 004BB0D5 jz 0x004BB123
        LoadSS(c, 0, R32(0x83EB34u));  // 004BB0D7 movss xmm0, dword ptr [0x0083EB34]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 004BB0DF movss [esp+0x08], xmm0
        LoadSS(c, 0, R32(0x83ECA0u));  // 004BB0E5 movss xmm0, dword ptr [0x0083ECA0]
        c.ecx = R32(c.esp + 0x8u);  // 004BB0ED mov ecx, [esp+0x08]
        c.esp = c.esp - 0xCu;  // 004BB0F1 sub esp, 0x0C
        c.eax = c.esp;  // 004BB0F4 mov eax, esp
        W32(c.eax, c.ecx);  // 004BB0F6 mov [eax], ecx
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004BB0F8 movss [esp+0x18], xmm0
        c.edx = R32(c.esp + 0x18u);  // 004BB0FE mov edx, [esp+0x18]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004BB102 movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 004BB108 mov ecx, [esp+0x1C]
        W32(c.eax + 0x4u, c.edx);  // 004BB10C mov [eax+0x04], edx
        Push(c, c.ecx);  // 004BB10F push ecx
        W32(c.eax + 0x8u, c.ecx);  // 004BB110 mov [eax+0x08], ecx
        c.eax = c.esp;  // 004BB113 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004BB115 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 004BB119 mov [eax], esi
        CallAt(c, 0x004B85E0, 0x004BB120);  // 004BB11B call 0x004B85E0
        c.esp = c.esp + 0x10u;  // 004BB120 add esp, 0x10
    }
    c.ecx = R32(c.esp + 0x14u);  // 004BB123 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 004BB127 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004BB12E pop esi
    c.esp = c.esp + 0x1Cu;  // 004BB12F add esp, 0x1C
    return Ret(c);  // 004BB132 ret
}

// BroLvl_tunisia_RunOn_4BB590 (004BB590): the texts event2_mg42_guy, event2_mg42_friend; calls ScriptString_FromText, ScriptString_Release, BroLvl_tunisia_RunOn_4B84F0; the script interface's 0x9221C4, 0x922214, 0x922210; an SEH frame
void BroLvl_tunisia_RunOn_4BB590(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BB590 push 0xFFFFFFFF
    Push(c, 0x343A6Eu);  // 004BB592 push 0x343A6E
    c.eax = R32(c.fs_base);  // 004BB597 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BB59D push eax
    W32(c.fs_base, c.esp);  // 004BB59E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004BB5A5 sub esp, 0x10
    Push(c, c.esi);  // 004BB5A8 push esi
    Push(c, c.edi);  // 004BB5A9 push edi
    Push(c, 0x7FD87Cu);  // 004BB5AA push 0x7FD87C
    c.ecx = c.esp + 0xCu;  // 004BB5AF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004BB5B8);  // 004BB5B3 call 0x0011EB50
    Push(c, 0x0u);  // 004BB5B8 push 0x00
    Push(c, 0x0u);  // 004BB5BA push 0x00
    Push(c, 0x0u);  // 004BB5BC push 0x00
    c.eax = c.esp + 0x14u;  // 004BB5BE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004BB5C2 push 0xD786B4C
    Push(c, c.eax);  // 004BB5C7 push eax
    W32(c.esp + 0x34u, 0x0u);  // 004BB5C8 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x004BB5D6);  // 004BB5D0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BB5D6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004BB5D9 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004BB5DD mov esi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004BB5DF mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BB5EC);  // 004BB5E7 call 0x0011D640
    Push(c, 0x7FD868u);  // 004BB5EC push 0x7FD868
    c.ecx = c.esp + 0xCu;  // 004BB5F1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004BB5FA);  // 004BB5F5 call 0x0011EB50
    Push(c, 0x0u);  // 004BB5FA push 0x00
    Push(c, 0x0u);  // 004BB5FC push 0x00
    Push(c, 0x0u);  // 004BB5FE push 0x00
    c.ecx = c.esp + 0x14u;  // 004BB600 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004BB604 push 0xD786B4C
    Push(c, c.ecx);  // 004BB609 push ecx
    W32(c.esp + 0x34u, 0x1u);  // 004BB60A mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x004BB618);  // 004BB612 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BB618 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004BB61B lea ecx, [esp+0x08]
    c.edi = c.eax;  // 004BB61F mov edi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004BB621 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BB62E);  // 004BB629 call 0x0011D640
    Push(c, c.esi);  // 004BB62E push esi
    CallAt(c, R32(0x922214u), 0x004BB635);  // 004BB62F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BB635 add esp, 0x04
    if (c.eax == 0) goto loc_004BB69E;  // 004BB63A jz 0x004BB69E
    Push(c, c.esi);  // 004BB63C push esi
    CallAt(c, R32(0x922210u), 0x004BB643);  // 004BB63D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BB643 add esp, 0x04
    if (c.eax == 0) goto loc_004BB69E;  // 004BB648 jz 0x004BB69E
    LoadSS(c, 0, R32(0x7FD864u));  // 004BB64A movss xmm0, dword ptr [0x007FD864]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004BB652 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x7FD860u));  // 004BB658 movss xmm0, dword ptr [0x007FD860]
    c.eax = R32(c.esp + 0xCu);  // 004BB660 mov eax, [esp+0x0C]
    c.esp = c.esp - 0xCu;  // 004BB664 sub esp, 0x0C
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004BB667 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 004BB66D mov ecx, [esp+0x1C]
    LoadSS(c, 0, R32(0x7FD85Cu));  // 004BB671 movss xmm0, dword ptr [0x007FD85C]
    c.edx = c.esp;  // 004BB679 mov edx, esp
    W32(c.edx, c.eax);  // 004BB67B mov [edx], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004BB67D movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 004BB683 mov eax, [esp+0x20]
    W32(c.edx + 0x4u, c.ecx);  // 004BB687 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 004BB68A push ecx
    W32(c.edx + 0x8u, c.eax);  // 004BB68B mov [edx+0x08], eax
    c.eax = c.esp;  // 004BB68E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004BB690 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004BB694 mov [eax], esi
    CallAt(c, 0x004B84F0, 0x004BB69B);  // 004BB696 call 0x004B84F0
    c.esp = c.esp + 0x10u;  // 004BB69B add esp, 0x10
loc_004BB69E:
    Push(c, c.edi);  // 004BB69E push edi
    CallAt(c, R32(0x922214u), 0x004BB6A5);  // 004BB69F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BB6A5 add esp, 0x04
    if (c.eax == 0) goto loc_004BB70E;  // 004BB6AA jz 0x004BB70E
    Push(c, c.edi);  // 004BB6AC push edi
    CallAt(c, R32(0x922210u), 0x004BB6B3);  // 004BB6AD call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BB6B3 add esp, 0x04
    if (c.eax == 0) goto loc_004BB70E;  // 004BB6B8 jz 0x004BB70E
    LoadSS(c, 0, R32(0x7FD864u));  // 004BB6BA movss xmm0, dword ptr [0x007FD864]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004BB6C2 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x7FD860u));  // 004BB6C8 movss xmm0, dword ptr [0x007FD860]
    c.edx = R32(c.esp + 0xCu);  // 004BB6D0 mov edx, [esp+0x0C]
    c.esp = c.esp - 0xCu;  // 004BB6D4 sub esp, 0x0C
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004BB6D7 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 004BB6DD mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(0x7FD85Cu));  // 004BB6E1 movss xmm0, dword ptr [0x007FD85C]
    c.ecx = c.esp;  // 004BB6E9 mov ecx, esp
    W32(c.ecx, c.edx);  // 004BB6EB mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 004BB6ED mov [ecx+0x04], eax
    Push(c, c.ecx);  // 004BB6F0 push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004BB6F1 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 004BB6F7 mov edx, [esp+0x24]
    c.eax = c.esp;  // 004BB6FB mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 004BB6FD mov [ecx+0x08], edx
    W32(c.esp + 0x18u, c.esp);  // 004BB700 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004BB704 mov [eax], edi
    CallAt(c, 0x004B84F0, 0x004BB70B);  // 004BB706 call 0x004B84F0
    c.esp = c.esp + 0x10u;  // 004BB70B add esp, 0x10
loc_004BB70E:
    c.ecx = R32(c.esp + 0x18u);  // 004BB70E mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 004BB712 pop edi
    W32(c.fs_base, c.ecx);  // 004BB713 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004BB71A pop esi
    c.esp = c.esp + 0x1Cu;  // 004BB71B add esp, 0x1C
    return Ret(c);  // 004BB71E ret
}

// BroLvl_tunisia__ThrowMG42_a_Wait_4BC600 (004BC600): the texts tunisia2::ThrowMG42_a, event3_mg42_1_guy, event3_gunner_dust; calls Scr_HashName, ScriptString_FromText, ScriptString_Release, Mission_Call128430_Undef, BroLvl_tunisia_PlayBuildingExplodeSounds, Scr_Wait, BroScr_Exploder; the script interface's 0x9221C0, 0x9221C4, 0x922214, 0x922210, 0x922280; an SEH frame
void BroLvl_tunisia__ThrowMG42_a_Wait_4BC600(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BC600 push 0xFFFFFFFF
    Push(c, 0x343B92u);  // 004BC602 push 0x343B92
    c.eax = R32(c.fs_base);  // 004BC607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BC60D push eax
    W32(c.fs_base, c.esp);  // 004BC60E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004BC615 sub esp, 0x1C
    Push(c, c.esi);  // 004BC618 push esi
    c.eax = c.esp + 0x4u;  // 004BC619 lea eax, [esp+0x04]
    Push(c, 0x7FDB10u);  // 004BC61D push 0x7FDB10
    Push(c, c.eax);  // 004BC622 push eax
    CallAt(c, 0x0011D890, 0x004BC628);  // 004BC623 call 0x0011D890
    c.eax = R32(c.eax);  // 004BC628 mov eax, [eax]
    c.ecx = R32(c.esp + 0x38u);  // 004BC62A mov ecx, [esp+0x38]
    Push(c, c.eax);  // 004BC62E push eax
    Push(c, 0xE2A210CFu);  // 004BC62F push 0xE2A210CF
    Push(c, c.ecx);  // 004BC634 push ecx
    CallAt(c, R32(0x9221C0u), 0x004BC63B);  // 004BC635 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 004BC63B add esp, 0x14
    Push(c, 0x7FDAFCu);  // 004BC63E push 0x7FDAFC
    c.ecx = c.esp + 0x8u;  // 004BC643 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004BC64C);  // 004BC647 call 0x0011EB50
    Push(c, 0x0u);  // 004BC64C push 0x00
    Push(c, 0x0u);  // 004BC64E push 0x00
    Push(c, 0x0u);  // 004BC650 push 0x00
    c.edx = c.esp + 0x10u;  // 004BC652 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004BC656 push 0xD786B4C
    Push(c, c.edx);  // 004BC65B push edx
    W32(c.esp + 0x3Cu, 0x0u);  // 004BC65C mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x004BC66A);  // 004BC664 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BC66A add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004BC66D lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004BC671 mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004BC673 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BC680);  // 004BC67B call 0x0011D640
    Push(c, c.esi);  // 004BC680 push esi
    CallAt(c, R32(0x922214u), 0x004BC687);  // 004BC681 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BC687 add esp, 0x04
    if (c.eax == 0) goto loc_004BC737;  // 004BC68C jz 0x004BC737
    Push(c, c.esi);  // 004BC692 push esi
    CallAt(c, R32(0x922210u), 0x004BC699);  // 004BC693 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BC699 add esp, 0x04
    if (c.eax == 0) goto loc_004BC737;  // 004BC69E jz 0x004BC737
    LoadSS(c, 0, R32(0x83EB34u));  // 004BC6A4 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 004BC6AC movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 004BC6B2 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004BC6BA movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 004BC6C0 movss xmm0, dword ptr [0x0083EC24]
    c.eax = c.esp + 0x8u;  // 004BC6C8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004BC6CC push eax
    c.ecx = c.esp + 0x18u;  // 004BC6CD lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004BC6D1 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004BC6D7 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 004BC6DF push ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004BC6E0 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004BC6E6 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004BC6EC movss [esp+0x24], xmm0
    CallAt(c, R32(0x922280u), 0x004BC6F8);  // 004BC6F2 call [0x00922280]
    LoadSS(c, 0, R32(0x83EBF0u));  // 004BC6F8 movss xmm0, dword ptr [0x0083EBF0]
    c.esp = c.esp + 0x4u;  // 004BC700 add esp, 0x04
    c.eax = c.esp;  // 004BC703 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 004BC705 movss [eax], xmm0
    c.eax = R32(c.esp + 0xCu);  // 004BC709 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x10u);  // 004BC70D mov ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.esp);  // 004BC711 mov [esp+0x08], esp
    c.esp = c.esp - 0xCu;  // 004BC715 sub esp, 0x0C
    c.edx = c.esp;  // 004BC718 mov edx, esp
    W32(c.edx, c.eax);  // 004BC71A mov [edx], eax
    c.eax = R32(c.esp + 0x20u);  // 004BC71C mov eax, [esp+0x20]
    W32(c.edx + 0x4u, c.ecx);  // 004BC720 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 004BC723 push ecx
    W32(c.edx + 0x8u, c.eax);  // 004BC724 mov [edx+0x08], eax
    c.eax = c.esp;  // 004BC727 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004BC729 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004BC72D mov [eax], esi
    CallAt(c, 0x00132B40, 0x004BC734);  // 004BC72F call 0x00132B40
    c.esp = c.esp + 0x14u;  // 004BC734 add esp, 0x14
loc_004BC737:
    Push(c, c.ecx);  // 004BC737 push ecx
    c.ecx = c.esp;  // 004BC738 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BC73A mov [esp+0x08], esp
    Push(c, 0x7FDAE8u);  // 004BC73E push 0x7FDAE8
    CallAt(c, 0x0011EB50, 0x004BC748);  // 004BC743 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BC74D);  // 004BC748 call 0x004B8370
    Push(c, 0x3E4CCCCDu);  // 004BC74D push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004BC757);  // 004BC752 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004BC757 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BC75C add esp, 0x08
    if (c.eax != 0) {  // 004BC761 jz 0x004BC768
        c.eax = c.eax + 0x4u;  // 004BC763 add eax, 0x04
        goto loc_004BC76A;  // 004BC766 jmp 0x004BC76A
    }
    c.eax = 0u;  // 004BC768 xor eax, eax
loc_004BC76A:
    Push(c, c.ecx);  // 004BC76A push ecx
    c.ecx = c.esp;  // 004BC76B mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BC76D mov [esp+0x08], esp
    W32(c.ecx, 0x131u);  // 004BC771 mov dword ptr [ecx], 0x131
    c.edx = R32(c.eax);  // 004BC777 mov edx, [eax]
    Push(c, c.ecx);  // 004BC779 push ecx
    c.ecx = c.esp;  // 004BC77A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004BC77C mov [esp+0x0C], esp
    W32(c.ecx, c.edx);  // 004BC780 mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x004BC787);  // 004BC782 call 0x001A9BF0
    c.ecx = R32(c.esp + 0x28u);  // 004BC787 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 004BC78B add esp, 0x08
    W32(c.fs_base, c.ecx);  // 004BC78E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004BC795 pop esi
    c.esp = c.esp + 0x28u;  // 004BC796 add esp, 0x28
    return Ret(c);  // 004BC799 ret
}

// BroLvl_tunisia_RunOn_4BD3C0 (004BD3C0): the texts event6_truckguy; calls Bro_tunisia2__DestroyTruck, ScrHandle_GetString2B48, ScriptString_Release, ScriptString_FromText, Mission_Call128430_Undef; the script interface's 0x9221C4, 0x922214, 0x922210, 0x922280; an SEH frame
void BroLvl_tunisia_RunOn_4BD3C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BD3C0 push 0xFFFFFFFF
    Push(c, 0x343C60u);  // 004BD3C2 push 0x343C60
    c.eax = R32(c.fs_base);  // 004BD3C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BD3CD push eax
    W32(c.fs_base, c.esp);  // 004BD3CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004BD3D5 sub esp, 0x1C
    Push(c, c.esi);  // 004BD3D8 push esi
    Push(c, c.ecx);  // 004BD3D9 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 004BD3DA mov ecx, [esp+0x34]
    c.eax = c.esp;  // 004BD3DE mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004BD3E0 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 004BD3E4 mov [eax], ecx
    CallAt(c, 0x004B51A0, 0x004BD3EB);  // 004BD3E6 call 0x004B51A0
    c.esp = c.esp + 0x4u;  // 004BD3EB add esp, 0x04
    c.edx = c.esp + 0x4u;  // 004BD3EE lea edx, [esp+0x04]
    Push(c, c.edx);  // 004BD3F2 push edx
    c.ecx = c.esp + 0x34u;  // 004BD3F3 lea ecx, [esp+0x34]
    CallAt(c, 0x00119E50, 0x004BD3FC);  // 004BD3F7 call 0x00119E50
    Push(c, 0x0u);  // 004BD3FC push 0x00
    Push(c, 0x0u);  // 004BD3FE push 0x00
    Push(c, 0x0u);  // 004BD400 push 0x00
    Push(c, 0xD786B4Cu);  // 004BD402 push 0xD786B4C
    Push(c, c.eax);  // 004BD407 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 004BD408 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x004BD416);  // 004BD410 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BD416 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004BD419 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004BD41D mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BD42A);  // 004BD425 call 0x0011D640
    Push(c, 0x7FDD78u);  // 004BD42A push 0x7FDD78
    c.ecx = c.esp + 0x34u;  // 004BD42F lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x004BD438);  // 004BD433 call 0x0011EB50
    Push(c, 0x0u);  // 004BD438 push 0x00
    Push(c, 0x0u);  // 004BD43A push 0x00
    Push(c, 0x0u);  // 004BD43C push 0x00
    c.eax = c.esp + 0x3Cu;  // 004BD43E lea eax, [esp+0x3C]
    Push(c, 0xD786B4Cu);  // 004BD442 push 0xD786B4C
    Push(c, c.eax);  // 004BD447 push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 004BD448 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221C4u), 0x004BD456);  // 004BD450 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BD456 add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 004BD459 lea ecx, [esp+0x30]
    c.esi = c.eax;  // 004BD45D mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004BD45F mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BD46C);  // 004BD467 call 0x0011D640
    Push(c, c.esi);  // 004BD46C push esi
    CallAt(c, R32(0x922214u), 0x004BD473);  // 004BD46D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BD473 add esp, 0x04
    if (c.eax == 0) goto loc_004BD523;  // 004BD478 jz 0x004BD523
    Push(c, c.esi);  // 004BD47E push esi
    CallAt(c, R32(0x922210u), 0x004BD485);  // 004BD47F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BD485 add esp, 0x04
    if (c.eax == 0) goto loc_004BD523;  // 004BD48A jz 0x004BD523
    LoadSS(c, 0, R32(0x7FDD74u));  // 004BD490 movss xmm0, dword ptr [0x007FDD74]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 004BD498 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EB34u));  // 004BD49E movss xmm0, dword ptr [0x0083EB34]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004BD4A6 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 004BD4AC movss xmm0, dword ptr [0x0083EB24]
    c.ecx = c.esp + 0x8u;  // 004BD4B4 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004BD4B8 push ecx
    c.edx = c.esp + 0x18u;  // 004BD4B9 lea edx, [esp+0x18]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004BD4BD movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004BD4C3 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 004BD4CB push edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004BD4CC movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004BD4D2 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004BD4D8 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922280u), 0x004BD4E4);  // 004BD4DE call [0x00922280]
    LoadSS(c, 0, R32(0x83EF08u));  // 004BD4E4 movss xmm0, dword ptr [0x0083EF08]
    c.esp = c.esp + 0x4u;  // 004BD4EC add esp, 0x04
    c.eax = c.esp;  // 004BD4EF mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 004BD4F1 movss [eax], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 004BD4F5 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x10u);  // 004BD4F9 mov edx, [esp+0x10]
    W32(c.esp + 0x34u, c.esp);  // 004BD4FD mov [esp+0x34], esp
    c.esp = c.esp - 0xCu;  // 004BD501 sub esp, 0x0C
    c.eax = c.esp;  // 004BD504 mov eax, esp
    W32(c.eax, c.ecx);  // 004BD506 mov [eax], ecx
    c.ecx = R32(c.esp + 0x20u);  // 004BD508 mov ecx, [esp+0x20]
    W32(c.eax + 0x4u, c.edx);  // 004BD50C mov [eax+0x04], edx
    Push(c, c.ecx);  // 004BD50F push ecx
    W32(c.eax + 0x8u, c.ecx);  // 004BD510 mov [eax+0x08], ecx
    c.eax = c.esp;  // 004BD513 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 004BD515 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 004BD519 mov [eax], esi
    CallAt(c, 0x00132B40, 0x004BD520);  // 004BD51B call 0x00132B40
    c.esp = c.esp + 0x14u;  // 004BD520 add esp, 0x14
loc_004BD523:
    c.ecx = R32(c.esp + 0x20u);  // 004BD523 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 004BD527 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004BD52E pop esi
    c.esp = c.esp + 0x28u;  // 004BD52F add esp, 0x28
    return Ret(c);  // 004BD532 ret
}

// BroLvl_tunisia_WaitTill_4BED20 (004BED20): calls Scr_WaitTill, ScriptString_Release; the script interface's 0x922188, 0x922214, 0x922C8C, 0x922D24, 0x922D14, 0x922DF4, 0x9221CC, 0x922688; an SEH frame
void BroLvl_tunisia_WaitTill_4BED20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004BED20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004BED26 push 0xFFFFFFFF
    Push(c, 0x343E38u);  // 004BED28 push 0x343E38
    Push(c, c.eax);  // 004BED2D push eax
    W32(c.fs_base, c.esp);  // 004BED2E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004BED35 push esi
    c.esi = R32(c.esp + 0x14u);  // 004BED36 mov esi, [esp+0x14]
    Push(c, 0x6730AE8u);  // 004BED3A push 0x6730AE8
    Push(c, c.esi);  // 004BED3F push esi
    W32(c.esp + 0x14u, 0x1u);  // 004BED40 mov dword ptr [esp+0x14], 0x01
    CallAt(c, R32(0x922188u), 0x004BED4E);  // 004BED48 call [0x00922188]
    c.eax = R32(c.esp + 0x28u);  // 004BED4E mov eax, [esp+0x28]
    c.ecx = R32(0x922EC0u);  // 004BED52 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 004BED58 add esp, 0x08
    if (c.eax == c.ecx) {  // 004BED5D jnz 0x004BED67
        W32(c.esp + 0x20u, 0xAu);  // 004BED5F mov dword ptr [esp+0x20], 0x0A
    }
    Push(c, c.esi);  // 004BED67 push esi
    CallAt(c, R32(0x922214u), 0x004BED6E);  // 004BED68 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BED6E add esp, 0x04
    if (c.eax == 0) goto loc_004BEE29;  // 004BED73 jz 0x004BEE29
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004BED79 fild [esp+0x20]
    FstpF(c, c.esp + 0x20u);  // 004BED7D fstp [esp+0x20]
    c.ecx = R32(c.esp + 0x20u);  // 004BED81 mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 004BED85 push ecx
    Push(c, c.esi);  // 004BED86 push esi
    CallAt(c, R32(0x922C8Cu), 0x004BED8D);  // 004BED87 call [0x00922C8C]
    Push(c, 0x0u);  // 004BED8D push 0x00
    Push(c, c.esi);  // 004BED8F push esi
    CallAt(c, R32(0x922D24u), 0x004BED96);  // 004BED90 call [0x00922D24]
    Push(c, 0x1u);  // 004BED96 push 0x01
    Push(c, c.esi);  // 004BED98 push esi
    CallAt(c, R32(0x922D14u), 0x004BED9F);  // 004BED99 call [0x00922D14]
    Push(c, 0x42800000u);  // 004BED9F push 0x42800000
    Push(c, c.esi);  // 004BEDA4 push esi
    CallAt(c, R32(0x922DF4u), 0x004BEDAB);  // 004BEDA5 call [0x00922DF4]
    Push(c, 0x0u);  // 004BEDAB push 0x00
    Push(c, 0x0u);  // 004BEDAD push 0x00
    c.edx = c.esp + 0x44u;  // 004BEDAF lea edx, [esp+0x44]
    Push(c, c.edx);  // 004BEDB3 push edx
    c.eax = c.esp + 0x44u;  // 004BEDB4 lea eax, [esp+0x44]
    Push(c, c.eax);  // 004BEDB8 push eax
    CallAt(c, R32(0x9221CCu), 0x004BEDBF);  // 004BEDB9 call [0x009221CC]
    c.esp = c.esp + 0x30u;  // 004BEDBF add esp, 0x30
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 004BEDC5 mov [esp+0x20], eax
    if (ua == ub) {  // 004BEDC9 jnz 0x004BEDD5
        W32(c.esp + 0x20u, 0x0u);  // 004BEDCB mov dword ptr [esp+0x20], 0x00
        goto loc_004BEE29;  // 004BEDD3 jmp 0x004BEE29
    }
    if (c.eax == 0) goto loc_004BEE29;  // 004BEDD7 jz 0x004BEE29
    c.ecx = c.esp + 0x20u;  // 004BEDD9 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004BEDDD push ecx
    Push(c, c.esi);  // 004BEDDE push esi
    CallAt(c, R32(0x922688u), 0x004BEDE5);  // 004BEDDF call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004BEDE5 add esp, 0x08
    c.eax = 0x32304Cu;  // 004BEDE8 mov eax, 0x32304C
    Push(c, c.eax);  // 004BEDED push eax
    Push(c, c.ecx);  // 004BEDEE push ecx
    c.eax = c.esp;  // 004BEDEF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004BEDF1 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004BEDF5 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004BEDFC);  // 004BEDF7 call 0x0011E570
    Push(c, 0x4B095440u);  // 004BEDFC push 0x4B095440
    Push(c, c.esi);  // 004BEE01 push esi
    CallAt(c, R32(0x922C8Cu), 0x004BEE08);  // 004BEE02 call [0x00922C8C]
    Push(c, 0x1u);  // 004BEE08 push 0x01
    Push(c, c.esi);  // 004BEE0A push esi
    CallAt(c, R32(0x922D24u), 0x004BEE11);  // 004BEE0B call [0x00922D24]
    Push(c, 0x0u);  // 004BEE11 push 0x00
    Push(c, c.esi);  // 004BEE13 push esi
    CallAt(c, R32(0x922D14u), 0x004BEE1A);  // 004BEE14 call [0x00922D14]
    Push(c, 0x43000000u);  // 004BEE1A push 0x43000000
    Push(c, c.esi);  // 004BEE1F push esi
    CallAt(c, R32(0x922DF4u), 0x004BEE26);  // 004BEE20 call [0x00922DF4]
    c.esp = c.esp + 0x28u;  // 004BEE26 add esp, 0x28
loc_004BEE29:
    c.ecx = c.esp + 0x18u;  // 004BEE29 lea ecx, [esp+0x18]
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 004BEE2D mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x004BEE37);  // 004BEE32 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004BEE37 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004BEE3B mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BEE48);  // 004BEE43 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004BEE48 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004BEE4C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004BEE53 pop esi
    c.esp = c.esp + 0xCu;  // 004BEE54 add esp, 0x0C
    return Ret(c);  // 004BEE57 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B77A0) { decomp::BroLvl_tunisia_WaitLoop_4B77A0(ctx); }
DECOMP_FUNC(004B8740) { decomp::BroLvl_tunisia_DestroyObject_Wait_4B8740(ctx); }
DECOMP_FUNC(004B8C70) { decomp::BroLvl_tunisia_WaitFramesLoop_4B8C70(ctx); }
DECOMP_FUNC(004BAFF0) { decomp::BroLvl_tunisia__crossroads_DestroyBuilding_Wait_4BAFF0(ctx); }
DECOMP_FUNC(004BB590) { decomp::BroLvl_tunisia_RunOn_4BB590(ctx); }
DECOMP_FUNC(004BC600) { decomp::BroLvl_tunisia__ThrowMG42_a_Wait_4BC600(ctx); }
DECOMP_FUNC(004BD3C0) { decomp::BroLvl_tunisia_RunOn_4BD3C0(ctx); }
DECOMP_FUNC(004BED20) { decomp::BroLvl_tunisia_WaitTill_4BED20(ctx); }
