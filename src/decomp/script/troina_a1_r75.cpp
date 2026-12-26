// script / TROINA mission section, agent 1 round 75: troina level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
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

// BroLvl_troina_Event3SquadMg42s_WaitLoop_664FC0 (00664FC0): a piece of BroLvl_troina_Event3SquadMg42s (+0x310); the texts mg42_shoot; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922580, 0x9221DC; a loop; an SEH frame
void BroLvl_troina_Event3SquadMg42s_WaitLoop_664FC0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00664FC0 mov eax, fs:[0x00000000]
    c.xmm[0] = X86Xmm{};  // 00664FC6 xorps xmm0, xmm0
    Push(c, 0xFFFFFFFFu);  // 00664FC9 push 0xFFFFFFFF
    Push(c, 0x358DA6u);  // 00664FCB push 0x358DA6
    Push(c, c.eax);  // 00664FD0 push eax
    W32(c.fs_base, c.esp);  // 00664FD1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00664FD8 sub esp, 0x0C
loc_00664FDB:
    W32(c.esp, c.xmm[0].u[0]);  // 00664FDB movss [esp], xmm0
    c.eax = R32(c.esp);  // 00664FE0 mov eax, [esp]
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00664FE3 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x8u, c.eax);  // 00664FEB mov [esp+0x08], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x8u)) {  // 00664FF4 jbe 0x00664FFD
        c.eax = 0x1u;  // 00664FF6 mov eax, 0x01
        goto loc_00664FFF;  // 00664FFB jmp 0x00664FFF
    }
    c.eax = 0u;  // 00664FFD xor eax, eax
loc_00664FFF:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00664FFF cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0066500A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0066500E jnp 0x0066509E
        c.ecx = R32(0x921F4Cu);  // 00665014 mov ecx, [0x00921F4C]
        c.eax = R32(c.ecx + 0x968u);  // 0066501A mov eax, [ecx+0x968]
        Push(c, 0x0u);  // 00665020 push 0x00
        Push(c, c.eax);  // 00665022 push eax
        CallAt(c, R32(0x922580u), 0x00665029);  // 00665023 call [0x00922580]
        Push(c, 0x3DCCCCCDu);  // 00665029 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x00665033);  // 0066502E call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 00665033 add esp, 0x0C
        Push(c, 0x813A54u);  // 00665036 push 0x813A54
        c.ecx = c.esp + 0x8u;  // 0066503B lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00665044);  // 0066503F call 0x0011EB50
        c.edx = R32(0x921F4Cu);  // 00665044 mov edx, [0x00921F4C]
        c.eax = R32(c.edx + 0x968u);  // 0066504A mov eax, [edx+0x968]
        Push(c, 0x0u);  // 00665050 push 0x00
        Push(c, 0x0u);  // 00665052 push 0x00
        Push(c, 0x0u);  // 00665054 push 0x00
        c.ecx = c.esp + 0x10u;  // 00665056 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0066505A push ecx
        Push(c, c.eax);  // 0066505B push eax
        W32(c.esp + 0x28u, 0x0u);  // 0066505C mov dword ptr [esp+0x28], 0x00
        CallAt(c, R32(0x9221DCu), 0x0066506A);  // 00665064 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0066506A add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 0066506D lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00665071 mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0066507E);  // 00665079 call 0x0011D640
        Push(c, 0x3DCCCCCDu);  // 0066507E push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x00665088);  // 00665083 call 0x0011E4F0
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 00665088 movss xmm0, dword ptr [esp+0x04]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECA0u));  // 0066508E addss xmm0, [0x0083ECA0]
        c.esp = c.esp + 0x4u;  // 00665096 add esp, 0x04
        goto loc_00664FDB;  // 00665099 jmp 0x00664FDB
    }
    c.ecx = R32(c.esp + 0xCu);  // 0066509E mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006650A2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 006650A9 add esp, 0x18
    return Ret(c);  // 006650AC ret
}

// BroLvl_troina_e3_ev3_radio_damage_WaitTillLoop_665990 (00665990): a piece of Bro_troina_e3__ev3_radio_damage (+0x100); calls Scr_WaitTill, Scr_Wait; the script interface's 0x922188, 0x922B20, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_troina_e3_ev3_radio_damage_WaitTillLoop_665990(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F4Cu);  // 00665990 mov eax, [0x00921F4C]
    c.esp = c.esp - 0x18u;  // 00665995 sub esp, 0x18
    ua = c.eax;
    Push(c, c.ebx);  // 0066599A push ebx
    Push(c, c.esi);  // 0066599B push esi
    Push(c, c.edi);  // 0066599C push edi
    if (ua != 0) {  // 0066599D jz 0x006659A4
        c.eax = c.eax + 0x4u;  // 0066599F add eax, 0x04
        goto loc_006659A6;  // 006659A2 jmp 0x006659A6
    }
    c.eax = 0u;  // 006659A4 xor eax, eax
loc_006659A6:
    c.eax = R32(c.eax);  // 006659A6 mov eax, [eax]
    Push(c, 0x25C9C2BEu);  // 006659A8 push 0x25C9C2BE
    Push(c, c.eax);  // 006659AD push eax
    CallAt(c, R32(0x922188u), 0x006659B4);  // 006659AE call [0x00922188]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x38u)));  // 006659B4 mov al, byte ptr [esp+0x38]
    c.esi = R32(c.esp + 0x30u);  // 006659B8 mov esi, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 006659BC add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006659C1 jz 0x006659D6
        c.eax = 0x32304Cu;  // 006659C3 mov eax, 0x32304C
        Push(c, c.eax);  // 006659C8 push eax
        Push(c, c.ecx);  // 006659C9 push ecx
        c.eax = c.esp;  // 006659CA mov eax, esp
        W32(c.eax, c.esi);  // 006659CC mov [eax], esi
        CallAt(c, 0x0011E570, 0x006659D3);  // 006659CE call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006659D3 add esp, 0x08
    }
    Push(c, 0x40000000u);  // 006659D6 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006659E0);  // 006659DB call 0x0011E4F0
    c.ebx = R32(c.esp + 0x30u);  // 006659E0 mov ebx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 006659E4 add esp, 0x04
    c.edi = 0xD8F46512u;  // 006659E7 mov edi, 0xD8F46512
    c.esp = c.esp;  // 006659EC lea esp, [esp]
loc_006659F0:
    c.eax = c.esp + 0x18u;  // 006659F0 lea eax, [esp+0x18]
    Push(c, c.esi);  // 006659F4 push esi
    Push(c, c.eax);  // 006659F5 push eax
    CallAt(c, R32(0x922B20u), 0x006659FC);  // 006659F6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006659FC mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 006659FE mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 00665A02 mov edx, [eax+0x04]
    Push(c, c.ebx);  // 00665A05 push ebx
    W32(c.esp + 0x1Cu, c.edx);  // 00665A06 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 00665A0A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 00665A0D lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00665A11 push ecx
    c.edx = c.esp + 0x1Cu;  // 00665A12 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00665A16 push edx
    Push(c, 0xD8F46512u);  // 00665A17 push 0xD8F46512
    Push(c, c.esi);  // 00665A1C push esi
    W32(c.esp + 0x30u, c.eax);  // 00665A1D mov [esp+0x30], eax
    CallAt(c, R32(0x9224C0u), 0x00665A27);  // 00665A21 call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 00665A27 add esp, 0x1C
    Push(c, c.edi);  // 00665A2A push edi
    Push(c, c.ecx);  // 00665A2B push ecx
    c.eax = c.esp;  // 00665A2C mov eax, esp
    W32(c.eax, c.esi);  // 00665A2E mov [eax], esi
    CallAt(c, 0x0011E570, 0x00665A35);  // 00665A30 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00665A35 add esp, 0x08
    goto loc_006659F0;  // 00665A38 jmp 0x006659F0
}

// BroLvl_troina_WaitFramesLoop_6665F8 (006665F8): a piece of FUN_006664a0 (+0x158); calls Scr_WaitFrames; the script interface's 0x922800, 0x922BA0, 0x9227FC; a loop; no return of its own (runs on or jumps on)
void BroLvl_troina_WaitFramesLoop_6665F8(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp;  // 006665F8 lea esp, [esp]
loc_00666600:
    c.eax = R32(0x921F4Cu);  // 00666600 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x7F8u);  // 00666605 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 0066660B push eax
    c.ecx = c.esp + 0x48u;  // 0066660C lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00666610 push ecx
    CallAt(c, R32(0x922800u), 0x00666617);  // 00666611 call [0x00922800]
    c.edx = R32(c.eax);  // 00666617 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 00666619 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 0066661D mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 00666620 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 00666624 mov edx, [eax+0x08]
    c.eax = R32(0x921F4Cu);  // 00666627 mov eax, [0x00921F4C]
    W32(c.esp + 0x18u, c.edx);  // 0066662C mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x7F8u);  // 00666630 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00666636 push ecx
    c.edx = c.esp + 0x44u;  // 00666637 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0066663B push edx
    CallAt(c, R32(0x922BA0u), 0x00666642);  // 0066663C call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 00666642 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 00666645 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 00666647 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EE38u));  // 0066664A movss xmm0, dword ptr [0x0083EE38]
    c.esp = c.esp + 0x10u;  // 00666652 add esp, 0x10
    W32(c.esp + 0x30u, c.edx);  // 00666655 mov [esp+0x30], edx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x30u);
    W32(c.esp + 0x2Cu, c.ecx);  // 0066665E mov [esp+0x2C], ecx
    W32(c.esp + 0x34u, c.eax);  // 00666662 mov [esp+0x34], eax
    if (!(fa > fb)) {  // 00666666 jnbe 0x006666AA
        c.ecx = R32(0x921F4Cu);  // 00666668 mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x7F8u);  // 0066666E mov edx, [ecx+0x7F8]
        Push(c, c.edx);  // 00666674 push edx
        c.eax = c.esp + 0x54u;  // 00666675 lea eax, [esp+0x54]
        Push(c, c.eax);  // 00666679 push eax
        CallAt(c, R32(0x922BA0u), 0x00666680);  // 0066667A call [0x00922BA0]
        c.edx = R32(c.eax + 0x4u);  // 00666680 mov edx, [eax+0x04]
        c.ecx = R32(c.eax);  // 00666683 mov ecx, [eax]
        c.eax = R32(c.eax + 0x8u);  // 00666685 mov eax, [eax+0x08]
        LoadSS(c, 0, R32(0x83EB64u));  // 00666688 movss xmm0, dword ptr [0x0083EB64]
        W32(c.esp + 0x2Cu, c.edx);  // 00666690 mov [esp+0x2C], edx
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00666694 movss xmm1, dword ptr [esp+0x2C]
        c.esp = c.esp + 0x8u;  // 0066669A add esp, 0x08
        fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
        W32(c.esp + 0x20u, c.ecx);  // 006666A0 mov [esp+0x20], ecx
        W32(c.esp + 0x28u, c.eax);  // 006666A4 mov [esp+0x28], eax
        if (!(fa > fb)) goto loc_006666CB;  // 006666A8 jbe 0x006666CB
    }
    c.edx = R32(0x921F4Cu);  // 006666AA mov edx, [0x00921F4C]
    c.ecx = c.esp + 0x8u;  // 006666B0 lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006666B4 movss [esp+0x0C], xmm0
    c.eax = R32(c.edx + 0x7F8u);  // 006666BA mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 006666C0 push ecx
    Push(c, c.eax);  // 006666C1 push eax
    CallAt(c, R32(0x9227FCu), 0x006666C8);  // 006666C2 call [0x009227FC]
    c.esp = c.esp + 0x8u;  // 006666C8 add esp, 0x08
loc_006666CB:
    Push(c, 0x0u);  // 006666CB push 0x00
    CallAt(c, 0x0011E540, 0x006666D2);  // 006666CD call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006666D2 add esp, 0x04
    goto loc_00666600;  // 006666D5 jmp 0x00666600
}

// BroLvl_troina_Wait_667EC0 (00667EC0): the texts Stopwatch; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x92248C, 0x922A48, 0x922A50, 0x922A58, 0x922A60, 0x922900, 0x92291C; an SEH frame
void BroLvl_troina_Wait_667EC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00667EC0 push 0xFFFFFFFF
    Push(c, 0x359050u);  // 00667EC2 push 0x359050
    c.eax = R32(c.fs_base);  // 00667EC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00667ECD push eax
    W32(c.fs_base, c.esp);  // 00667ECE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00667ED5 sub esp, 0x0C
    c.eax = c.esp + 0x8u;  // 00667ED8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00667EDC push eax
    W32(c.esp + 0x4u, 0xFFFFFFFFu);  // 00667EDD mov dword ptr [esp+0x04], 0xFFFFFFFF
    CallAt(c, R32(0x92248Cu), 0x00667EEB);  // 00667EE5 call [0x0092248C]
    c.eax = R32(c.eax);  // 00667EEB mov eax, [eax]
    Push(c, 0x32u);  // 00667EED push 0x32
    Push(c, c.eax);  // 00667EEF push eax
    W32(c.esp + 0xCu, c.eax);  // 00667EF0 mov [esp+0x0C], eax
    CallAt(c, R32(0x922A48u), 0x00667EFA);  // 00667EF4 call [0x00922A48]
    c.ecx = R32(c.esp + 0xCu);  // 00667EFA mov ecx, [esp+0x0C]
    Push(c, 0xF0u);  // 00667EFE push 0xF0
    Push(c, c.ecx);  // 00667F03 push ecx
    CallAt(c, R32(0x922A50u), 0x00667F0A);  // 00667F04 call [0x00922A50]
    c.edx = R32(c.esp + 0x14u);  // 00667F0A mov edx, [esp+0x14]
    Push(c, 0x1u);  // 00667F0E push 0x01
    Push(c, c.edx);  // 00667F10 push edx
    CallAt(c, R32(0x922A58u), 0x00667F17);  // 00667F11 call [0x00922A58]
    c.eax = R32(c.esp + 0x1Cu);  // 00667F17 mov eax, [esp+0x1C]
    Push(c, 0x1u);  // 00667F1B push 0x01
    Push(c, c.eax);  // 00667F1D push eax
    CallAt(c, R32(0x922A60u), 0x00667F24);  // 00667F1E call [0x00922A60]
    c.esp = c.esp + 0x24u;  // 00667F24 add esp, 0x24
    Push(c, 0x7FFCA8u);  // 00667F27 push 0x7FFCA8
    c.ecx = c.esp + 0x8u;  // 00667F2C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00667F35);  // 00667F30 call 0x0011EB50
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x1Cu)));  // 00667F35 cvtsi2ss xmm0, [esp+0x1C]
    Push(c, 0x40u);  // 00667F3B push 0x40
    Push(c, 0x40u);  // 00667F3D push 0x40
    c.ecx = c.esp + 0xCu;  // 00667F3F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00667F43 push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00667F44 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 00667F4A mov edx, [esp+0x28]
    Push(c, 0x42700000u);  // 00667F4E push 0x42700000
    Push(c, c.edx);  // 00667F53 push edx
    c.eax = c.esp + 0x14u;  // 00667F54 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00667F58 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00667F59 mov dword ptr [esp+0x2C], 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00667F61 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922900u), 0x00667F6D);  // 00667F67 call [0x00922900]
    c.esp = c.esp + 0x18u;  // 00667F6D add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00667F70 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00667F74 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00667F81);  // 00667F7C call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00667F81 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00667F85 push ecx
    CallAt(c, 0x0011E4F0, 0x00667F8B);  // 00667F86 call 0x0011E4F0
    c.edx = c.esp + 0x4u;  // 00667F8B lea edx, [esp+0x04]
    Push(c, c.edx);  // 00667F8F push edx
    CallAt(c, R32(0x92291Cu), 0x00667F96);  // 00667F90 call [0x0092291C]
    c.ecx = R32(c.esp + 0x14u);  // 00667F96 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 00667F9A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 00667FA1 add esp, 0x20
    return Ret(c);  // 00667FA4 ret
}

// BroLvl_troina_WaitLoop_668DC0 (00668DC0): a piece of FUN_00668a90 (+0x330); calls Scr_Wait; the script interface's 0x922188, 0x9221A4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_troina_WaitLoop_668DC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00668DC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00668DC6 push 0xFFFFFFFF
    Push(c, 0x359116u);  // 00668DC8 push 0x359116
    Push(c, c.eax);  // 00668DCD push eax
    W32(c.fs_base, c.esp);  // 00668DCE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00668DD5 push esi
    c.ecx = R32(c.esp + 0x38u);  // 00668DD6 mov ecx, [esp+0x38]
    ua = c.ecx; ub = R32(0x922EB4u);
    W32(c.esp + 0xCu, 0x0u);  // 00668DE0 mov dword ptr [esp+0x0C], 0x00
    if (ua == ub) goto loc_00668E07;  // 00668DE8 jz 0x00668E07
    c.eax = R32(0x921F4Cu);  // 00668DEA mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668DF1 jz 0x00668DF8
        c.eax = c.eax + 0x4u;  // 00668DF3 add eax, 0x04
        goto loc_00668DFA;  // 00668DF6 jmp 0x00668DFA
    }
    c.eax = 0u;  // 00668DF8 xor eax, eax
loc_00668DFA:
    c.eax = R32(c.eax);  // 00668DFA mov eax, [eax]
    Push(c, c.ecx);  // 00668DFC push ecx
    Push(c, c.eax);  // 00668DFD push eax
    CallAt(c, R32(0x922188u), 0x00668E04);  // 00668DFE call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00668E04 add esp, 0x08
loc_00668E07:
    c.esi = R32(c.esp + 0x34u);  // 00668E07 mov esi, [esp+0x34]
    if (c.esi == R32(0x922EB4u)) goto loc_00668E50;  // 00668E11 jz 0x00668E50
    c.eax = R32(0x921F4Cu);  // 00668E13 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668E1A jz 0x00668E21
        c.eax = c.eax + 0x4u;  // 00668E1C add eax, 0x04
        goto loc_00668E23;  // 00668E1F jmp 0x00668E23
    }
    c.eax = 0u;  // 00668E21 xor eax, eax
loc_00668E23:
    c.eax = R32(c.eax);  // 00668E23 mov eax, [eax]
    Push(c, c.esi);  // 00668E25 push esi
    Push(c, c.eax);  // 00668E26 push eax
    CallAt(c, R32(0x9221A4u), 0x00668E2D);  // 00668E27 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 00668E2D mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00668E32 add esp, 0x08
    if (c.eax != 0) {  // 00668E37 jz 0x00668E3E
        c.eax = c.eax + 0x4u;  // 00668E39 add eax, 0x04
        goto loc_00668E40;  // 00668E3C jmp 0x00668E40
    }
    c.eax = 0u;  // 00668E3E xor eax, eax
loc_00668E40:
    c.eax = R32(c.eax);  // 00668E40 mov eax, [eax]
    Push(c, c.esi);  // 00668E42 push esi
    Push(c, c.eax);  // 00668E43 push eax
    CallAt(c, R32(0x922188u), 0x00668E4A);  // 00668E44 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00668E4A add esp, 0x08
    c.ecx = c.ecx;  // 00668E4D lea ecx, [ecx]
loc_00668E50:
    Push(c, 0x0u);  // 00668E50 push 0x00
    CallAt(c, 0x0011E4F0, 0x00668E57);  // 00668E52 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00668E57 add esp, 0x04
    goto loc_00668E50;  // 00668E5A jmp 0x00668E50
}

// BroLvl_troina_WaitLoop_668E60 (00668E60): calls Scr_Wait; the script interface's 0x922188, 0x9221A4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_troina_WaitLoop_668E60(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00668E60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00668E66 push 0xFFFFFFFF
    Push(c, 0x359128u);  // 00668E68 push 0x359128
    Push(c, c.eax);  // 00668E6D push eax
    W32(c.fs_base, c.esp);  // 00668E6E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00668E75 push esi
    c.eax = R32(c.esp + 0x14u);  // 00668E76 mov eax, [esp+0x14]
    Push(c, 0x6730AE8u);  // 00668E7A push 0x6730AE8
    Push(c, c.eax);  // 00668E7F push eax
    W32(c.esp + 0x14u, 0x0u);  // 00668E80 mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922188u), 0x00668E8E);  // 00668E88 call [0x00922188]
    c.ecx = R32(c.esp + 0x40u);  // 00668E8E mov ecx, [esp+0x40]
    c.eax = R32(0x922EB4u);  // 00668E92 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 00668E97 add esp, 0x08
    if (c.ecx == c.eax) goto loc_00668EBB;  // 00668E9C jz 0x00668EBB
    c.eax = R32(0x921F4Cu);  // 00668E9E mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668EA5 jz 0x00668EAC
        c.eax = c.eax + 0x4u;  // 00668EA7 add eax, 0x04
        goto loc_00668EAE;  // 00668EAA jmp 0x00668EAE
    }
    c.eax = 0u;  // 00668EAC xor eax, eax
loc_00668EAE:
    c.eax = R32(c.eax);  // 00668EAE mov eax, [eax]
    Push(c, c.ecx);  // 00668EB0 push ecx
    Push(c, c.eax);  // 00668EB1 push eax
    CallAt(c, R32(0x922188u), 0x00668EB8);  // 00668EB2 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00668EB8 add esp, 0x08
loc_00668EBB:
    c.esi = R32(c.esp + 0x34u);  // 00668EBB mov esi, [esp+0x34]
    if (c.esi == R32(0x922EB4u)) goto loc_00668F01;  // 00668EC5 jz 0x00668F01
    c.eax = R32(0x921F4Cu);  // 00668EC7 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668ECE jz 0x00668ED5
        c.eax = c.eax + 0x4u;  // 00668ED0 add eax, 0x04
        goto loc_00668ED7;  // 00668ED3 jmp 0x00668ED7
    }
    c.eax = 0u;  // 00668ED5 xor eax, eax
loc_00668ED7:
    c.ecx = R32(c.eax);  // 00668ED7 mov ecx, [eax]
    Push(c, c.esi);  // 00668ED9 push esi
    Push(c, c.ecx);  // 00668EDA push ecx
    CallAt(c, R32(0x9221A4u), 0x00668EE1);  // 00668EDB call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 00668EE1 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00668EE6 add esp, 0x08
    if (c.eax != 0) {  // 00668EEB jz 0x00668EF2
        c.eax = c.eax + 0x4u;  // 00668EED add eax, 0x04
        goto loc_00668EF4;  // 00668EF0 jmp 0x00668EF4
    }
    c.eax = 0u;  // 00668EF2 xor eax, eax
loc_00668EF4:
    c.eax = R32(c.eax);  // 00668EF4 mov eax, [eax]
    Push(c, c.esi);  // 00668EF6 push esi
    Push(c, c.eax);  // 00668EF7 push eax
    CallAt(c, R32(0x922188u), 0x00668EFE);  // 00668EF8 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00668EFE add esp, 0x08
loc_00668F01:
    Push(c, 0x0u);  // 00668F01 push 0x00
    CallAt(c, 0x0011E4F0, 0x00668F08);  // 00668F03 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00668F08 add esp, 0x04
    goto loc_00668F01;  // 00668F0B jmp 0x00668F01
}

// BroLvl_troina_Event5Wave1a_WaitTillLoop_6787F0 (006787F0): a piece of BroLvl_troina_Event5Wave1a (+0x2C0); calls Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize; the script interface's 0x922540; a loop
void BroLvl_troina_Event5Wave1a_WaitTillLoop_6787F0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F4Cu);  // 006787F0 mov eax, [0x00921F4C]
    ua = c.eax;
    Push(c, c.ebx);  // 006787F7 push ebx
    Push(c, c.esi);  // 006787F8 push esi
    Push(c, c.edi);  // 006787F9 push edi
    if (ua != 0) {  // 006787FA jz 0x00678801
        c.ecx = c.eax + 0x4u;  // 006787FC lea ecx, [eax+0x04]
        goto loc_00678803;  // 006787FF jmp 0x00678803
    }
    c.ecx = 0u;  // 00678801 xor ecx, ecx
loc_00678803:
    c.eax = 0x31EEC940u;  // 00678803 mov eax, 0x31EEC940
    Push(c, c.eax);  // 00678808 push eax
    Push(c, c.ecx);  // 00678809 push ecx
    c.ecx = R32(c.ecx);  // 0067880A mov ecx, [ecx]
    c.eax = c.esp;  // 0067880C mov eax, esp
    W32(c.eax, c.ecx);  // 0067880E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00678815);  // 00678810 call 0x0011E570
    c.ebx = R32(c.esp + 0x18u);  // 00678815 mov ebx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 00678819 add esp, 0x08
    c.edi = 0u;  // 0067881C xor edi, edi
    c.edi = c.edi;  // 0067881E mov edi, edi
loc_00678820:
    Push(c, c.ebx);  // 00678820 push ebx
    CallAt(c, 0x0011DB20, 0x00678826);  // 00678821 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00678826 add esp, 0x04
    if (c.eax == 0) {  // 0067882B jnz 0x00678832
        c.eax = 0x922E94u;  // 0067882D mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 00678832 push 0x5E241A2A
    c.ecx = c.eax;  // 00678837 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0067883E);  // 00678839 call 0x0045CD50
    if (int32_t(c.edi) < int32_t(R32(c.eax + 0x8u))) {  // 00678841 jnl 0x0067888B
        Push(c, c.ebx);  // 00678843 push ebx
        CallAt(c, 0x0011DB20, 0x00678849);  // 00678844 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00678849 add esp, 0x04
        if (c.eax == 0) {  // 0067884E jnz 0x00678855
            c.eax = 0x922E94u;  // 00678850 mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 00678855 push 0x5E241A2A
        c.ecx = c.eax;  // 0067885A mov ecx, eax
        CallAt(c, 0x0045CD50, 0x00678861);  // 0067885C call 0x0045CD50
        c.esi = c.eax;  // 00678861 mov esi, eax
        if (c.edi >= R32(c.esi + 0x8u)) {  // 00678866 jb 0x00678877
            c.eax = c.edi + 0x1u;  // 00678868 lea eax, [edi+0x01]
            c.ecx = c.eax + 0x3u;  // 0067886B lea ecx, [eax+0x03]
            Push(c, c.ecx);  // 0067886E push ecx
            Push(c, c.eax);  // 0067886F push eax
            c.ecx = c.esi;  // 00678870 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00678877);  // 00678872 call 0x00015A90
        }
        c.edx = R32(c.esi);  // 00678877 mov edx, [esi]
        c.eax = c.edx + c.edi * 4;  // 00678879 lea eax, [edx+edi*4]
        c.eax = R32(c.eax);  // 0067887C mov eax, [eax]
        Push(c, c.eax);  // 0067887E push eax
        CallAt(c, R32(0x922540u), 0x00678885);  // 0067887F call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00678885 add esp, 0x04
        c.edi = c.edi + 1u;  // 00678888 inc edi
        goto loc_00678820;  // 00678889 jmp 0x00678820
    }
    c.edi = Pop(c);  // 0067888B pop edi
    c.esi = Pop(c);  // 0067888C pop esi
    c.ebx = Pop(c);  // 0067888D pop ebx
    return Ret(c);  // 0067888E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00664FC0) { decomp::BroLvl_troina_Event3SquadMg42s_WaitLoop_664FC0(ctx); }
DECOMP_FUNC(00665990) { decomp::BroLvl_troina_e3_ev3_radio_damage_WaitTillLoop_665990(ctx); }
DECOMP_FUNC(006665F8) { decomp::BroLvl_troina_WaitFramesLoop_6665F8(ctx); }
DECOMP_FUNC(00667EC0) { decomp::BroLvl_troina_Wait_667EC0(ctx); }
DECOMP_FUNC(00668DC0) { decomp::BroLvl_troina_WaitLoop_668DC0(ctx); }
DECOMP_FUNC(00668E60) { decomp::BroLvl_troina_WaitLoop_668E60(ctx); }
DECOMP_FUNC(006787F0) { decomp::BroLvl_troina_Event5Wave1a_WaitTillLoop_6787F0(ctx); }
