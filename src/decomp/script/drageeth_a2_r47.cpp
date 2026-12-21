// script / DRAGEETH mission section, agent 2 round 47: drageeth level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_EndOn_QueueNotify_script_origin (007A37B0): calls the script interface's Scr_EndOn (2 times), the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_EndOn, BroLvl_drageeth_EntFlagD4D42A1D, ScrField_D4D42A1D_DRAGEETH, the script interface's Scr_QueueNotify, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_WaitTill, the script interface's Scr_RandomIntRange, BroLvl_drageeth_MuzzleFlashShot, Scr_Wait, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_Wait, BroLvl_dragons_teeth_Flak88Fire, the script interface's GScr_Vehicle_SetTurretTargetEnt, the script interface's GScr_Delete, Scr_WaitTill, the script interface's GScr_IsAlive (notify hashes 0xFFFFFFFF, 0xA79D83C5, 0xBC55CF1E, 0x3F800000, 0x40000000); in an SEH frame, its script strings released
void BroLvl_drageeth_EndOn_QueueNotify_script_origin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007A37B0 push 0xFFFFFFFF
    Push(c, 0x36ACE6u);  // 007A37B2 push 0x36ACE6
    c.eax = R32(c.fs_base);  // 007A37B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A37BD push eax
    W32(c.fs_base, c.esp);  // 007A37BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 007A37C5 sub esp, 0x44
    Push(c, c.ebx);  // 007A37C8 push ebx
    Push(c, c.ebp);  // 007A37C9 push ebp
    Push(c, c.esi);  // 007A37CA push esi
    Push(c, c.edi);  // 007A37CB push edi
    c.edi = R32(c.esp + 0x64u);  // 007A37CC mov edi, [esp+0x64]
    Push(c, 0x6730AE8u);  // 007A37D0 push 0x6730AE8
    Push(c, c.edi);  // 007A37D5 push edi
    CallAt(c, R32(0x922188u), 0x007A37DC);  // 007A37D6 call [0x00922188]
    Push(c, 0xA79D83C5u);  // 007A37DC push 0xA79D83C5
    Push(c, c.edi);  // 007A37E1 push edi
    CallAt(c, R32(0x922188u), 0x007A37E8);  // 007A37E2 call [0x00922188]
    Push(c, 0xBC55CF1Eu);  // 007A37E8 push 0xBC55CF1E
    Push(c, c.edi);  // 007A37ED push edi
    CallAt(c, R32(0x9221A4u), 0x007A37F4);  // 007A37EE call [0x009221A4]
    Push(c, 0x0u);  // 007A37F4 push 0x00
    CallAt(c, 0x0011E540, 0x007A37FB);  // 007A37F6 call 0x0011E540
    Push(c, 0xBC55CF1Eu);  // 007A37FB push 0xBC55CF1E
    Push(c, c.edi);  // 007A3800 push edi
    CallAt(c, R32(0x922188u), 0x007A3807);  // 007A3801 call [0x00922188]
    c.esp = c.esp + 0x20u;  // 007A3807 add esp, 0x20
    c.eax = c.esp;  // 007A380A mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 007A380C mov [esp+0x68], esp
    c.esi = c.esp + 0x68u;  // 007A3810 lea esi, [esp+0x68]
    W32(c.eax, c.edi);  // 007A3814 mov [eax], edi
    CallAt(c, 0x00794E80, 0x007A381B);  // 007A3816 call 0x00794E80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007A381B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 007A381D add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_007A384A;  // 007A3822 jz 0x007A384A
    Push(c, c.ecx);  // 007A3824 push ecx
    c.eax = c.esp;  // 007A3825 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 007A3827 mov [esp+0x68], esp
    W32(c.eax, c.edi);  // 007A382B mov [eax], edi
    CallAt(c, 0x00792780, 0x007A3832);  // 007A382D call 0x00792780
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007A3832 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 007A3834 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_007A384A;  // 007A3839 jz 0x007A384A
    Push(c, 0xA79D83C5u);  // 007A383B push 0xA79D83C5
    Push(c, c.edi);  // 007A3840 push edi
    CallAt(c, R32(0x9221A4u), 0x007A3847);  // 007A3841 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007A3847 add esp, 0x08
loc_007A384A:
    c.esi = R32(c.esp + 0x68u);  // 007A384A mov esi, [esp+0x68]
    c.xmm[0] = X86Xmm{};  // 007A384E xorps xmm0, xmm0
    c.eax = c.esp + 0x18u;  // 007A3851 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007A3855 push eax
    Push(c, c.esi);  // 007A3856 push esi
    Push(c, c.edi);  // 007A3857 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007A3858 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007A385E movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007A3864 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x9228CCu), 0x007A3870);  // 007A386A call [0x009228CC]
    c.xmm[0] = X86Xmm{};  // 007A3870 xorps xmm0, xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007A3873 movss [esp+0x28], xmm0
    c.ebx = R32(c.esp + 0x28u);  // 007A3879 mov ebx, [esp+0x28]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007A387D movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 007A3883 movss xmm0, dword ptr [0x0083ECD8]
    c.esp = c.esp + 0xCu;  // 007A388B add esp, 0x0C
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007A388E movss [esp+0x20], xmm0
loc_007A3894:
    c.eax = 0x3D70A110u;  // 007A3894 mov eax, 0x3D70A110
    Push(c, c.eax);  // 007A3899 push eax
    Push(c, c.ecx);  // 007A389A push ecx
    c.eax = c.esp;  // 007A389B mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 007A389D mov [esp+0x70], esp
    W32(c.eax, c.edi);  // 007A38A1 mov [eax], edi
    CallAt(c, 0x0011E570, 0x007A38A8);  // 007A38A3 call 0x0011E570
    Push(c, 0x32u);  // 007A38A8 push 0x32
    Push(c, 0x0u);  // 007A38AA push 0x00
    CallAt(c, R32(0x922234u), 0x007A38B2);  // 007A38AC call [0x00922234]
    c.esp = c.esp + 0x10u;  // 007A38B2 add esp, 0x10
    W32(c.esp + 0x68u, c.eax);  // 007A38B5 mov [esp+0x68], eax
    c.esp = c.esp;  // 007A38B9 lea esp, [esp]
loc_007A38C0:
    c.edx = R32(c.esp + 0x18u);  // 007A38C0 mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x20u);  // 007A38C4 mov eax, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 007A38C8 sub esp, 0x0C
    c.ecx = c.esp;  // 007A38CB mov ecx, esp
    W32(c.ecx, c.edx);  // 007A38CD mov [ecx], edx
    W32(c.ecx + 0x4u, c.ebx);  // 007A38CF mov [ecx+0x04], ebx
    Push(c, c.ecx);  // 007A38D2 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 007A38D3 mov [ecx+0x08], eax
    c.ecx = c.esp;  // 007A38D6 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 007A38D8 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 007A38DC push 0x922E90
    CallAt(c, 0x0011D5E0, 0x007A38E6);  // 007A38E1 call 0x0011D5E0
    Push(c, c.ecx);  // 007A38E6 push ecx
    c.eax = c.esp;  // 007A38E7 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 007A38E9 mov [esp+0x28], esp
    Push(c, c.ecx);  // 007A38ED push ecx
    W32(c.eax, c.esi);  // 007A38EE mov [eax], esi
    c.eax = c.esp;  // 007A38F0 mov eax, esp
    c.ecx = c.esp + 0x7Cu;  // 007A38F2 lea ecx, [esp+0x7C]
    W32(c.esp + 0x2Cu, c.esp);  // 007A38F6 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 007A38FA push ecx
    W32(c.eax, c.edi);  // 007A38FB mov [eax], edi
    CallAt(c, 0x00793DA0, 0x007A3902);  // 007A38FD call 0x00793DA0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007A3902 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 007A3904 add esp, 0x1C
    if ((c.ecx & 0xFF) == 0) {  // 007A3909 jnz 0x007A391A
        Push(c, 0x3F800000u);  // 007A390B push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x007A3915);  // 007A3910 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 007A3915 add esp, 0x04
        goto loc_007A38C0;  // 007A3918 jmp 0x007A38C0
    }
    Push(c, 0x83AB88u);  // 007A391A push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 007A391F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007A3928);  // 007A3923 call 0x0011EB50
    c.edx = c.esp + 0x48u;  // 007A3928 lea edx, [esp+0x48]
    Push(c, c.esi);  // 007A392C push esi
    Push(c, c.edx);  // 007A392D push edx
    W32(c.esp + 0x64u, 0x0u);  // 007A392E mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x922B20u), 0x007A393C);  // 007A3936 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007A393C mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 007A393E mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 007A3942 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 007A3945 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 007A3949 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 007A394C push 0x00
    c.ecx = c.esp + 0x30u;  // 007A394E lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 007A3952 push ecx
    c.edx = c.esp + 0x20u;  // 007A3953 lea edx, [esp+0x20]
    Push(c, c.edx);  // 007A3957 push edx
    W32(c.esp + 0x40u, c.eax);  // 007A3958 mov [esp+0x40], eax
    CallAt(c, R32(0x9222F0u), 0x007A3962);  // 007A395C call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 007A3962 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007A3965 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 007A3969 mov ebp, eax
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 007A396B mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A3978);  // 007A3973 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 007A3978 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x68u)));  // 007A397B cvtsi2ss xmm1, [esp+0x68]
    c.eax = c.esp + 0x30u;  // 007A3981 lea eax, [esp+0x30]
    Push(c, c.eax);  // 007A3985 push eax
    Push(c, c.ebp);  // 007A3986 push ebp
    Push(c, c.edi);  // 007A3987 push edi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007A3988 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 007A398E movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 007A3994 movss [esp+0x44], xmm1
    CallAt(c, R32(0x9228CCu), 0x007A39A0);  // 007A399A call [0x009228CC]
    Push(c, 0x40000000u);  // 007A39A0 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x007A39AA);  // 007A39A5 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 007A39AA add esp, 0x0C
    c.eax = c.esp;  // 007A39AD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007A39AF mov [esp+0x18], esp
    Push(c, c.ecx);  // 007A39B3 push ecx
    W32(c.eax, c.ebp);  // 007A39B4 mov [eax], ebp
    c.eax = c.esp;  // 007A39B6 mov eax, esp
    c.ecx = c.esp + 0x70u;  // 007A39B8 lea ecx, [esp+0x70]
    W32(c.esp + 0x1Cu, c.esp);  // 007A39BC mov [esp+0x1C], esp
    Push(c, c.ecx);  // 007A39C0 push ecx
    W32(c.eax, c.edi);  // 007A39C1 mov [eax], edi
    CallAt(c, 0x007A33C0, 0x007A39C8);  // 007A39C3 call 0x007A33C0
    c.xmm[0] = X86Xmm{};  // 007A39C8 xorps xmm0, xmm0
    c.edx = c.esp + 0x48u;  // 007A39CB lea edx, [esp+0x48]
    Push(c, c.edx);  // 007A39CF push edx
    Push(c, c.esi);  // 007A39D0 push esi
    Push(c, c.edi);  // 007A39D1 push edi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 007A39D2 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 007A39D8 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 007A39DE movss [esp+0x5C], xmm0
    CallAt(c, R32(0x9228CCu), 0x007A39EA);  // 007A39E4 call [0x009228CC]
    Push(c, c.ebp);  // 007A39EA push ebp
    CallAt(c, R32(0x922540u), 0x007A39F1);  // 007A39EB call [0x00922540]
    c.esp = c.esp + 0x1Cu;  // 007A39F1 add esp, 0x1C
    c.eax = 0x6EE43305u;  // 007A39F4 mov eax, 0x6EE43305
    Push(c, c.eax);  // 007A39F9 push eax
    Push(c, c.ecx);  // 007A39FA push ecx
    c.eax = c.esp;  // 007A39FB mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 007A39FD mov [esp+0x70], esp
    W32(c.eax, c.edi);  // 007A3A01 mov [eax], edi
    CallAt(c, 0x0011E570, 0x007A3A08);  // 007A3A03 call 0x0011E570
    Push(c, c.esi);  // 007A3A08 push esi
    CallAt(c, R32(0x922210u), 0x007A3A0F);  // 007A3A09 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 007A3A0F add esp, 0x0C
    if (c.eax != 0) goto loc_007A3894;  // 007A3A14 jnz 0x007A3894
    c.ecx = R32(c.esp + 0x54u);  // 007A3A1A mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 007A3A1E pop edi
    c.esi = Pop(c);  // 007A3A1F pop esi
    c.ebp = Pop(c);  // 007A3A20 pop ebp
    W32(c.fs_base, c.ecx);  // 007A3A21 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007A3A28 pop ebx
    c.esp = c.esp + 0x50u;  // 007A3A29 add esp, 0x50
    return Ret(c);  // 007A3A2C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007A37B0) { decomp::BroLvl_drageeth_EndOn_QueueNotify_script_origin(ctx); }
