// script / TROINA mission section, agent 1 round 76: troina level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_troina_WaitTillLoop_6652F0 (006652F0): the texts next_node; calls Scr_EndOnString, Scr_WaitTill, BroScr_SetPoseMovement, Scr_Wait; the script interface's 0x922BA0, 0x922B20, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_troina_WaitTillLoop_6652F0(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 006652F0 sub esp, 0x30
    Push(c, c.ebx);  // 006652F3 push ebx
    Push(c, c.esi);  // 006652F4 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 006652F5 mov esi, [esp+0x3C]
    Push(c, c.edi);  // 006652F9 push edi
    Push(c, 0x813A60u);  // 006652FA push 0x813A60
    Push(c, c.ecx);  // 006652FF push ecx
    c.eax = c.esp;  // 00665300 mov eax, esp
    W32(c.eax, c.esi);  // 00665302 mov [eax], esi
    CallAt(c, 0x0011D930, 0x00665309);  // 00665304 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00665309 add esp, 0x08
    c.eax = 0x32304Cu;  // 0066530C mov eax, 0x32304C
    Push(c, c.eax);  // 00665311 push eax
    Push(c, c.ecx);  // 00665312 push ecx
    c.eax = c.esp;  // 00665313 mov eax, esp
    W32(c.eax, c.esi);  // 00665315 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0066531C);  // 00665317 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0066531C add esp, 0x08
    c.eax = 0x385D90u;  // 0066531F mov eax, 0x385D90
    Push(c, c.eax);  // 00665324 push eax
    c.ecx = 0xC1165808u;  // 00665325 mov ecx, 0xC1165808
    Push(c, c.ecx);  // 0066532A push ecx
    Push(c, c.ecx);  // 0066532B push ecx
    c.eax = c.esp;  // 0066532C mov eax, esp
    W32(c.eax, c.esi);  // 0066532E mov [eax], esi
    CallAt(c, 0x001A00C0, 0x00665335);  // 00665330 call 0x001A00C0
    c.ebx = R32(c.esp + 0x50u);  // 00665335 mov ebx, [esp+0x50]
    c.edi = 0xD8F46512u;  // 00665339 mov edi, 0xD8F46512
loc_0066533E:
    c.esp = c.esp + 0xCu;  // 0066533E add esp, 0x0C
    c.eax = c.esp + 0x24u;  // 00665341 lea eax, [esp+0x24]
    Push(c, c.esi);  // 00665345 push esi
    Push(c, c.eax);  // 00665346 push eax
    CallAt(c, R32(0x922BA0u), 0x0066534D);  // 00665347 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0066534D mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0066534F mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 00665353 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 00665356 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 0066535A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 0066535D lea ecx, [esp+0x38]
    Push(c, c.esi);  // 00665361 push esi
    Push(c, c.ecx);  // 00665362 push ecx
    W32(c.esp + 0x24u, c.eax);  // 00665363 mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x0066536D);  // 00665367 call [0x00922B20]
    c.edx = R32(c.eax);  // 0066536D mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0066536F mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00665373 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00665376 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0066537A mov edx, [eax+0x08]
    Push(c, c.ebx);  // 0066537D push ebx
    c.eax = c.esp + 0x20u;  // 0066537E lea eax, [esp+0x20]
    Push(c, c.eax);  // 00665382 push eax
    c.ecx = c.esp + 0x30u;  // 00665383 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00665387 push ecx
    Push(c, 0xD8F46512u);  // 00665388 push 0xD8F46512
    Push(c, c.esi);  // 0066538D push esi
    W32(c.esp + 0x44u, c.edx);  // 0066538E mov [esp+0x44], edx
    CallAt(c, R32(0x9224C0u), 0x00665398);  // 00665392 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00665398 add esp, 0x24
    Push(c, c.edi);  // 0066539B push edi
    Push(c, c.ecx);  // 0066539C push ecx
    c.eax = c.esp;  // 0066539D mov eax, esp
    W32(c.eax, c.esi);  // 0066539F mov [eax], esi
    CallAt(c, 0x0011E570, 0x006653A6);  // 006653A1 call 0x0011E570
    Push(c, 0x40C00000u);  // 006653A6 push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x006653B0);  // 006653AB call 0x0011E4F0
    goto loc_0066533E;  // 006653B0 jmp 0x0066533E
}

// BroLvl_troina_e3_ev3_radio_damage_WaitTill_665F80 (00665F80): a piece of Bro_troina_e3__ev3_radio_damage (+0x6F0); the texts event4_mortars_initial; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, Anim_FillUnsetFloats; the script interface's 0x9221C4; an SEH frame
void BroLvl_troina_e3_ev3_radio_damage_WaitTill_665F80(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00665F80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00665F86 push 0xFFFFFFFF
    Push(c, 0x358E42u);  // 00665F88 push 0x358E42
    Push(c, c.eax);  // 00665F8D push eax
    c.eax = R32(0x921F4Cu);  // 00665F8E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 00665F93 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00665F9A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 00665F9F push esi
    if (ua != 0) {  // 00665FA0 jz 0x00665FA7
        c.ecx = c.eax + 0x4u;  // 00665FA2 lea ecx, [eax+0x04]
        goto loc_00665FA9;  // 00665FA5 jmp 0x00665FA9
    }
    c.ecx = 0u;  // 00665FA7 xor ecx, ecx
loc_00665FA9:
    c.eax = 0xCB80C533u;  // 00665FA9 mov eax, 0xCB80C533
    Push(c, c.eax);  // 00665FAE push eax
    Push(c, c.ecx);  // 00665FAF push ecx
    c.ecx = R32(c.ecx);  // 00665FB0 mov ecx, [ecx]
    c.eax = c.esp;  // 00665FB2 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00665FB4 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00665FB8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00665FBF);  // 00665FBA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00665FBF add esp, 0x08
    Push(c, 0x813AB0u);  // 00665FC2 push 0x813AB0
    c.ecx = c.esp + 0x8u;  // 00665FC7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00665FD0);  // 00665FCB call 0x0011EB50
    Push(c, 0x0u);  // 00665FD0 push 0x00
    Push(c, 0x0u);  // 00665FD2 push 0x00
    Push(c, 0x0u);  // 00665FD4 push 0x00
    c.edx = c.esp + 0x10u;  // 00665FD6 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00665FDA push 0xD786B4C
    Push(c, c.edx);  // 00665FDF push edx
    W32(c.esp + 0x28u, 0x0u);  // 00665FE0 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00665FEE);  // 00665FE8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00665FEE add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00665FF1 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00665FF5 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00665FF7 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00666004);  // 00665FFF call 0x0011D640
    LoadSS(c, 0, R32(0x83EBECu));  // 00666004 movss xmm0, dword ptr [0x0083EBEC]
    LoadSS(c, 1, R32(0x83EC9Cu));  // 0066600C movss xmm1, dword ptr [0x0083EC9C]
    c.eax = 0xD4F7F8B4u;  // 00666014 mov eax, 0xD4F7F8B4
    Push(c, c.eax);  // 00666019 push eax
    Push(c, c.ecx);  // 0066601A push ecx
    c.eax = c.esp;  // 0066601B mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0066601D movss [eax], xmm0
    W32(c.esp + 0x10u, c.esp);  // 00666021 mov [esp+0x10], esp
    Push(c, c.ecx);  // 00666025 push ecx
    c.eax = c.esp;  // 00666026 mov eax, esp
    W32(c.eax, c.xmm[1].u[0]);  // 00666028 movss [eax], xmm1
    LoadSS(c, 1, R32(0x83EBF8u));  // 0066602C movss xmm1, dword ptr [0x0083EBF8]
    W32(c.esp + 0x14u, c.esp);  // 00666034 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00666038 push ecx
    c.eax = c.esp;  // 00666039 mov eax, esp
    W32(c.eax, c.xmm[1].u[0]);  // 0066603B movss [eax], xmm1
    W32(c.esp + 0x18u, c.esp);  // 0066603F mov [esp+0x18], esp
    Push(c, c.ecx);  // 00666043 push ecx
    c.eax = c.esp;  // 00666044 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00666046 movss [eax], xmm0
    W32(c.esp + 0x1Cu, c.esp);  // 0066604A mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0066604E push ecx
    c.eax = c.esp;  // 0066604F mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00666051 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EF08u));  // 00666055 movss xmm0, dword ptr [0x0083EF08]
    W32(c.esp + 0x20u, c.esp);  // 0066605D mov [esp+0x20], esp
    Push(c, c.ecx);  // 00666061 push ecx
    c.eax = c.esp;  // 00666062 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00666064 mov [esp+0x24], esp
    Push(c, c.ecx);  // 00666068 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00666069 movss [eax], xmm0
    c.eax = c.esp;  // 0066606D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0066606F mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00666073 mov [eax], esi
    CallAt(c, 0x0016FA40, 0x0066607A);  // 00666075 call 0x0016FA40
    c.ecx = R32(c.esp + 0x2Cu);  // 0066607A mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x20u;  // 0066607E add esp, 0x20
    W32(c.fs_base, c.ecx);  // 00666081 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00666088 pop esi
    c.esp = c.esp + 0x14u;  // 00666089 add esp, 0x14
    return Ret(c);  // 0066608C ret
}

// BroLvl_troina_Wait_6667B0 (006667B0): the texts targetname; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221CC, 0x922688, 0x922B90, 0x922558; an SEH frame
void BroLvl_troina_Wait_6667B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006667B0 push 0xFFFFFFFF
    Push(c, 0x358ED2u);  // 006667B2 push 0x358ED2
    c.eax = R32(c.fs_base);  // 006667B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006667BD push eax
    W32(c.fs_base, c.esp);  // 006667BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006667C5 sub esp, 0x14
    Push(c, c.esi);  // 006667C8 push esi
    Push(c, 0x3F800000u);  // 006667C9 push 0x3F800000
    W32(c.esp + 0x24u, 0x0u);  // 006667CE mov dword ptr [esp+0x24], 0x00
    W32(c.esp + 0xCu, 0x0u);  // 006667D6 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011E4F0, 0x006667E3);  // 006667DE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006667E3 add esp, 0x04
    Push(c, 0x82DDA8u);  // 006667E6 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 006667EB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006667F4);  // 006667EF call 0x0011EB50
    Push(c, 0x0u);  // 006667F4 push 0x00
    Push(c, 0x0u);  // 006667F6 push 0x00
    c.eax = c.esp + 0xCu;  // 006667F8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006667FC push eax
    c.ecx = c.esp + 0x44u;  // 006667FD lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00666801 push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00666802 mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221CCu), 0x0066680D);  // 00666807 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0066680D add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 00666813 jnz 0x00666817
        c.eax = 0u;  // 00666815 xor eax, eax
    }
    c.ecx = c.esp + 0x4u;  // 00666817 lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, c.eax);  // 0066681B mov [esp+0x08], eax
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0066681F mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00666829);  // 00666824 call 0x0011D640
    c.esi = R32(c.esp + 0x2Cu);  // 00666829 mov esi, [esp+0x2C]
    c.edx = c.esp + 0x8u;  // 0066682D lea edx, [esp+0x08]
    Push(c, c.edx);  // 00666831 push edx
    Push(c, c.esi);  // 00666832 push esi
    CallAt(c, R32(0x922688u), 0x00666839);  // 00666833 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00666839 add esp, 0x08
    c.eax = 0x32304Cu;  // 0066683C mov eax, 0x32304C
    Push(c, c.eax);  // 00666841 push eax
    Push(c, c.ecx);  // 00666842 push ecx
    c.eax = c.esp;  // 00666843 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00666845 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 00666849 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00666850);  // 0066684B call 0x0011E570
    c.xmm[0] = X86Xmm{};  // 00666850 xorps xmm0, xmm0
    Push(c, c.esi);  // 00666853 push esi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00666854 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0066685A movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00666860 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922B90u), 0x0066686C);  // 00666866 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 0066686C add eax, 0x64
    W32(c.esp + 0x38u, c.eax);  // 0066686F mov [esp+0x38], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00666873 fild [esp+0x38]
    c.eax = c.esp + 0x18u;  // 00666877 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0066687B push eax
    FstpF(c, c.esp + 0x3Cu);  // 0066687C fstp [esp+0x3C]
    c.ecx = R32(c.esp + 0x3Cu);  // 00666880 mov ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00666884 push ecx
    Push(c, c.esi);  // 00666885 push esi
    CallAt(c, R32(0x922558u), 0x0066688C);  // 00666886 call [0x00922558]
    c.esp = c.esp + 0x18u;  // 0066688C add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 0066688F lea ecx, [esp+0x38]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00666893 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006668A0);  // 0066689B call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006668A0 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 006668A4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006668AB pop esi
    c.esp = c.esp + 0x20u;  // 006668AC add esp, 0x20
    return Ret(c);  // 006668AF ret
}

// BroLvl_troina_WaitTillLoop_6668B0 (006668B0): a piece of FUN_006667b0 (+0x100); calls Scr_WaitTill; the script interface's 0x9224C8, 0x922BA0, 0x922B20, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_troina_WaitTillLoop_6668B0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F4Cu);  // 006668B0 mov eax, [0x00921F4C]
    c.esp = c.esp - 0x30u;  // 006668B5 sub esp, 0x30
    ua = c.eax;
    Push(c, c.esi);  // 006668BA push esi
    Push(c, c.edi);  // 006668BB push edi
    if (ua != 0) {  // 006668BC jz 0x006668C3
        c.ecx = c.eax + 0x4u;  // 006668BE lea ecx, [eax+0x04]
        goto loc_006668C5;  // 006668C1 jmp 0x006668C5
    }
    c.ecx = 0u;  // 006668C3 xor ecx, ecx
loc_006668C5:
    c.eax = 0x4C31008Bu;  // 006668C5 mov eax, 0x4C31008B
    Push(c, c.eax);  // 006668CA push eax
    Push(c, c.ecx);  // 006668CB push ecx
    c.ecx = R32(c.ecx);  // 006668CC mov ecx, [ecx]
    c.eax = c.esp;  // 006668CE mov eax, esp
    W32(c.eax, c.ecx);  // 006668D0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006668D7);  // 006668D2 call 0x0011E570
    c.edx = R32(0x921F4Cu);  // 006668D7 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x898u);  // 006668DD mov eax, [edx+0x898]
    Push(c, c.eax);  // 006668E3 push eax
    CallAt(c, R32(0x9224C8u), 0x006668EA);  // 006668E4 call [0x009224C8]
    c.esp = c.esp + 0xCu;  // 006668EA add esp, 0x0C
    c.edi = 0xD8F46512u;  // 006668ED mov edi, 0xD8F46512
loc_006668F2:
    c.eax = R32(0x921F4Cu);  // 006668F2 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x898u);  // 006668F7 mov ecx, [eax+0x898]
    c.esi = R32(0x8CA600u);  // 006668FD mov esi, [0x008CA600]
    Push(c, c.ecx);  // 00666903 push ecx
    c.edx = c.esp + 0x24u;  // 00666904 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00666908 push edx
    CallAt(c, R32(0x922BA0u), 0x0066690F);  // 00666909 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0066690F mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 00666911 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 00666915 mov edx, [eax+0x04]
    c.ecx = R32(0x921F4Cu);  // 00666918 mov ecx, [0x00921F4C]
    W32(c.esp + 0x14u, c.edx);  // 0066691E mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 00666922 mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.eax);  // 00666925 mov [esp+0x18], eax
    c.edx = R32(c.ecx + 0x898u);  // 00666929 mov edx, [ecx+0x898]
    Push(c, c.edx);  // 0066692F push edx
    c.eax = c.esp + 0x38u;  // 00666930 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00666934 push eax
    CallAt(c, R32(0x922B20u), 0x0066693B);  // 00666935 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0066693B mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0066693D mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00666941 mov edx, [eax+0x04]
    c.ecx = R32(0x921F4Cu);  // 00666944 mov ecx, [0x00921F4C]
    W32(c.esp + 0x28u, c.edx);  // 0066694A mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0066694E mov eax, [eax+0x08]
    Push(c, c.esi);  // 00666951 push esi
    W32(c.esp + 0x30u, c.eax);  // 00666952 mov [esp+0x30], eax
    c.eax = R32(c.ecx + 0x898u);  // 00666956 mov eax, [ecx+0x898]
    c.edx = c.esp + 0x1Cu;  // 0066695C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00666960 push edx
    c.ecx = c.esp + 0x2Cu;  // 00666961 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00666965 push ecx
    Push(c, 0xD8F46512u);  // 00666966 push 0xD8F46512
    Push(c, c.eax);  // 0066696B push eax
    CallAt(c, R32(0x9224C0u), 0x00666972);  // 0066696C call [0x009224C0]
    c.edx = R32(0x921F4Cu);  // 00666972 mov edx, [0x00921F4C]
    c.esp = c.esp + 0x24u;  // 00666978 add esp, 0x24
    Push(c, c.edi);  // 0066697B push edi
    Push(c, c.ecx);  // 0066697C push ecx
    c.ecx = R32(c.edx + 0x898u);  // 0066697D mov ecx, [edx+0x898]
    c.eax = c.esp;  // 00666983 mov eax, esp
    W32(c.eax, c.ecx);  // 00666985 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0066698C);  // 00666987 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0066698C add esp, 0x08
    goto loc_006668F2;  // 0066698F jmp 0x006668F2
}

// BroLvl_troina_WaitTill_669290 (00669290): the texts targetname; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x922188, 0x9221CC, 0x922688, 0x922D14, 0x922DF4; an SEH frame
void BroLvl_troina_WaitTill_669290(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00669290 push 0xFFFFFFFF
    Push(c, 0x359142u);  // 00669292 push 0x359142
    c.eax = R32(c.fs_base);  // 00669297 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066929D push eax
    W32(c.fs_base, c.esp);  // 0066929E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006692A5 sub esp, 0x08
    Push(c, c.esi);  // 006692A8 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 006692A9 mov esi, [esp+0x1C]
    Push(c, 0x6730AE8u);  // 006692AD push 0x6730AE8
    Push(c, c.esi);  // 006692B2 push esi
    W32(c.esp + 0x1Cu, 0x0u);  // 006692B3 mov dword ptr [esp+0x1C], 0x00
    W32(c.esp + 0xCu, 0x0u);  // 006692BB mov dword ptr [esp+0x0C], 0x00
    CallAt(c, R32(0x922188u), 0x006692C9);  // 006692C3 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006692C9 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006692CC push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 006692D1 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006692DA);  // 006692D5 call 0x0011EB50
    Push(c, 0x0u);  // 006692DA push 0x00
    Push(c, 0x0u);  // 006692DC push 0x00
    c.eax = c.esp + 0x24u;  // 006692DE lea eax, [esp+0x24]
    Push(c, c.eax);  // 006692E2 push eax
    c.ecx = c.esp + 0x2Cu;  // 006692E3 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006692E7 push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 006692E8 mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221CCu), 0x006692F3);  // 006692ED call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006692F3 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 006692F9 jnz 0x006692FD
        c.eax = 0u;  // 006692FB xor eax, eax
    }
    c.ecx = c.esp + 0x1Cu;  // 006692FD lea ecx, [esp+0x1C]
    W32(c.esp + 0x4u, c.eax);  // 00669301 mov [esp+0x04], eax
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00669305 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0066930F);  // 0066930A call 0x0011D640
    c.eax = R32(c.esp + 0x4u);  // 0066930F mov eax, [esp+0x04]
    if (c.eax == 0) goto loc_0066932B;  // 00669315 jz 0x0066932B
    if (c.eax == 0xFFFFFFFFu) goto loc_0066932B;  // 0066931A jz 0x0066932B
    c.edx = c.esp + 0x4u;  // 0066931C lea edx, [esp+0x04]
    Push(c, c.edx);  // 00669320 push edx
    Push(c, c.esi);  // 00669321 push esi
    CallAt(c, R32(0x922688u), 0x00669328);  // 00669322 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00669328 add esp, 0x08
loc_0066932B:
    Push(c, 0x1u);  // 0066932B push 0x01
    Push(c, c.esi);  // 0066932D push esi
    CallAt(c, R32(0x922D14u), 0x00669334);  // 0066932E call [0x00922D14]
    Push(c, 0x41200000u);  // 00669334 push 0x41200000
    Push(c, c.esi);  // 00669339 push esi
    CallAt(c, R32(0x922DF4u), 0x00669340);  // 0066933A call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 00669340 add esp, 0x10
    c.eax = 0x32304Cu;  // 00669343 mov eax, 0x32304C
    Push(c, c.eax);  // 00669348 push eax
    Push(c, c.ecx);  // 00669349 push ecx
    c.eax = c.esp;  // 0066934A mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0066934C mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00669350 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00669357);  // 00669352 call 0x0011E570
    Push(c, 0x0u);  // 00669357 push 0x00
    Push(c, c.esi);  // 00669359 push esi
    CallAt(c, R32(0x922D14u), 0x00669360);  // 0066935A call [0x00922D14]
    c.esp = c.esp + 0x10u;  // 00669360 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 00669363 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00669367 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00669374);  // 0066936F call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00669374 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00669378 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0066937F pop esi
    c.esp = c.esp + 0x14u;  // 00669380 add esp, 0x14
    return Ret(c);  // 00669383 ret
}

// BroLvl_troina_WaitNotify_66AA20 (0066AA20): a piece of FUN_0066a8b0 (+0x170); the texts event1_sherman_blown_everyone_go, TRO_E01L08_BLO_EVERYONEOF; calls ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x92220C; an SEH frame
void BroLvl_troina_WaitNotify_66AA20(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0066AA20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0066AA26 push 0xFFFFFFFF
    Push(c, 0x359226u);  // 0066AA28 push 0x359226
    Push(c, c.eax);  // 0066AA2D push eax
    c.eax = R32(0x921F4Cu);  // 0066AA2E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 0066AA33 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0066AA3A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0066AA3F push esi
    if (ua != 0) {  // 0066AA40 jz 0x0066AA47
        c.ecx = c.eax + 0x4u;  // 0066AA42 lea ecx, [eax+0x04]
        goto loc_0066AA49;  // 0066AA45 jmp 0x0066AA49
    }
    c.ecx = 0u;  // 0066AA47 xor ecx, ecx
loc_0066AA49:
    Push(c, 0x813830u);  // 0066AA49 push 0x813830
    Push(c, c.ecx);  // 0066AA4E push ecx
    c.ecx = R32(c.ecx);  // 0066AA4F mov ecx, [ecx]
    c.eax = c.esp;  // 0066AA51 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0066AA53 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0066AA57 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0066AA5E);  // 0066AA59 call 0x0011E750
    c.eax = R32(0x921F4Cu);  // 0066AA5E mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0066AA63 add esp, 0x08
    if (c.eax != 0) {  // 0066AA68 jz 0x0066AA6F
        c.eax = c.eax + 0x4u;  // 0066AA6A add eax, 0x04
        goto loc_0066AA71;  // 0066AA6D jmp 0x0066AA71
    }
    c.eax = 0u;  // 0066AA6F xor eax, eax
loc_0066AA71:
    LoadSS(c, 0, R32(0x83EAF4u));  // 0066AA71 movss xmm0, dword ptr [0x0083EAF4]
    c.esi = R32(c.eax);  // 0066AA79 mov esi, [eax]
    Push(c, 0x14u);  // 0066AA7B push 0x14
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0066AA7D movss [esp+0x0C], xmm0
    CallAt(c, R32(0x922928u), 0x0066AA89);  // 0066AA83 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0066AA89 add esp, 0x04
    if (c.eax != 0) {  // 0066AA8E jz 0x0066AAB1
        c.edx = R32(c.esp + 0x8u);  // 0066AA90 mov edx, [esp+0x08]
        W32(c.eax, 0x8134D8u);  // 0066AA94 mov dword ptr [eax], 0x8134D8
        W32(c.eax + 0x4u, 0x141890u);  // 0066AA9A mov dword ptr [eax+0x04], 0x141890
        W32(c.eax + 0x8u, c.esi);  // 0066AAA1 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 0066AAA4 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0066AAA7 mov byte ptr [eax+0x10], 0x00
        W8(c.eax + 0x11u, uint8_t(0x0u));  // 0066AAAB mov byte ptr [eax+0x11], 0x00
        goto loc_0066AAB3;  // 0066AAAF jmp 0x0066AAB3
    }
    c.eax = 0u;  // 0066AAB1 xor eax, eax
loc_0066AAB3:
    Push(c, 0x0u);  // 0066AAB3 push 0x00
    Push(c, c.eax);  // 0066AAB5 push eax
    Push(c, c.esi);  // 0066AAB6 push esi
    Push(c, 0x0u);  // 0066AAB7 push 0x00
    Push(c, 0x0u);  // 0066AAB9 push 0x00
    Push(c, 0x0u);  // 0066AABB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0066AAC3);  // 0066AABD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0066AAC3 add esp, 0x18
    Push(c, 0x813CD4u);  // 0066AAC6 push 0x813CD4
    c.ecx = c.esp + 0x8u;  // 0066AACB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0066AAD4);  // 0066AACF call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0066AAD4 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x854u);  // 0066AAD9 mov eax, [eax+0x854]
    Push(c, 0x0u);  // 0066AADF push 0x00
    Push(c, 0x3A873F32u);  // 0066AAE1 push 0x3A873F32
    c.ecx = c.esp + 0xCu;  // 0066AAE6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0066AAEA push ecx
    Push(c, c.eax);  // 0066AAEB push eax
    W32(c.esp + 0x24u, 0x0u);  // 0066AAEC mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x0066AAFA);  // 0066AAF4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0066AAFA add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0066AAFD lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0066AB01 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066AB0E);  // 0066AB09 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0066AB0E mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0066AB12 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0066AB19 pop esi
    c.esp = c.esp + 0x14u;  // 0066AB1A add esp, 0x14
    return Ret(c);  // 0066AB1D ret
}

// BroLvl_troina_Event2AxisGuys_WaitLoop_66FFED (0066FFED): a piece of BroLvl_troina_Event2AxisGuys (+0x45D); the texts event2_axis_3_guy; calls DynArray_Resize, ScriptString_FromText, ScriptString_Copy, ScriptString_Release, Scr_Wait, Scr_Free; the script interface's 0x922520, 0x922B54, 0x922D24, 0x922C5C, 0x92268C; a loop
void BroLvl_troina_Event2AxisGuys_WaitLoop_66FFED(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0066FFED lea ecx, [ecx]
loc_0066FFF0:
    if (c.ebp < c.ecx) {  // 0066FFF2 jnb 0x0066FFFD
        c.ecx = R32(c.esp + 0x18u);  // 0066FFF4 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.ebp * 4;  // 0066FFF8 lea eax, [ecx+ebp*4]
        goto loc_00670015;  // 0066FFFB jmp 0x00670015
    }
    c.eax = c.ebp + 0x1u;  // 0066FFFD lea eax, [ebp+0x01]
    c.edx = c.eax + 0x3u;  // 00670000 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00670003 push edx
    Push(c, c.eax);  // 00670004 push eax
    c.ecx = c.esp + 0x20u;  // 00670005 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0067000E);  // 00670009 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0067000E mov eax, [esp+0x18]
    c.eax = c.eax + c.ebp * 4;  // 00670012 lea eax, [eax+ebp*4]
loc_00670015:
    c.eax = R32(c.eax);  // 00670015 mov eax, [eax]
    Push(c, c.ebx);  // 00670017 push ebx
    Push(c, c.eax);  // 00670018 push eax
    CallAt(c, R32(0x922520u), 0x0067001F);  // 00670019 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0067001F add esp, 0x08
    Push(c, 0x813978u);  // 00670022 push 0x813978
    c.ecx = c.esp + 0x14u;  // 00670027 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0067002B mov edi, eax
    CallAt(c, 0x0011EB50, 0x00670032);  // 0067002D call 0x0011EB50
    Push(c, c.ecx);  // 00670032 push ecx
    c.edx = c.esp + 0x14u;  // 00670033 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00670037 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00670039 mov [esp+0x18], esp
    Push(c, c.edx);  // 0067003D push edx
    W8(c.esp + 0x34u, uint8_t(0x8u));  // 0067003E mov byte ptr [esp+0x34], 0x08
    CallAt(c, 0x0011D5E0, 0x00670048);  // 00670043 call 0x0011D5E0
    Push(c, c.edi);  // 00670048 push edi
    CallAt(c, R32(0x922B54u), 0x0067004F);  // 00670049 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0067004F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00670052 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00670056 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0067005F);  // 0067005A call 0x0011D640
    Push(c, c.ebx);  // 0067005F push ebx
    Push(c, c.edi);  // 00670060 push edi
    CallAt(c, R32(0x922D24u), 0x00670067);  // 00670061 call [0x00922D24]
    Push(c, 0x3F400000u);  // 00670067 push 0x3F400000
    Push(c, c.edi);  // 0067006C push edi
    CallAt(c, R32(0x922C5Cu), 0x00670073);  // 0067006D call [0x00922C5C]
    c.esp = c.esp + 0x10u;  // 00670073 add esp, 0x10
    c.esi = c.esi + 1u;  // 00670076 inc esi
    if (c.esi == 0x3u) {  // 0067007A jnz 0x00670094
        c.eax = R32(0x921F4Cu);  // 0067007C mov eax, [0x00921F4C]
        c.eax = R32(c.eax + 0x7F8u);  // 00670081 mov eax, [eax+0x7F8]
        Push(c, c.eax);  // 00670087 push eax
        Push(c, c.edi);  // 00670088 push edi
        c.esi = 0u;  // 00670089 xor esi, esi
        CallAt(c, R32(0x92268Cu), 0x00670091);  // 0067008B call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 00670091 add esp, 0x08
    }
    Push(c, 0x3DCCCCCDu);  // 00670094 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0067009E);  // 00670099 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x24u);  // 0067009E mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006700A2 add esp, 0x04
    c.ebp = c.ebp + 1u;  // 006700A5 inc ebp
    c.eax = 0u;  // 006700A6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.ecx)) ? 1u : 0u);  // 006700AA setl al
    if (c.eax != c.ebx) goto loc_0066FFF0;  // 006700AF jnz 0x0066FFF0
    c.eax = R32(c.esp + 0x18u);  // 006700B5 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006700BB mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 006700C3 jz 0x006700CE
        Push(c, c.eax);  // 006700C5 push eax
        CallAt(c, 0x002F5E10, 0x006700CB);  // 006700C6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006700CB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 006700CE mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 006700D2 pop edi
    c.esi = Pop(c);  // 006700D3 pop esi
    c.ebp = Pop(c);  // 006700D4 pop ebp
    W32(c.fs_base, c.ecx);  // 006700D5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006700DC pop ebx
    c.esp = c.esp + 0x20u;  // 006700DD add esp, 0x20
    return Ret(c);  // 006700E0 ret
}

// BroLvl_troina_RunOn_675420 (00675420): calls DynArray_Resize, ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReachEnt, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_oran_RunOn_473790, 0x00473790, of ORAN)
void BroLvl_troina_RunOn_675420(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00675420 push 0xFFFFFFFF
    Push(c, 0x359EBCu);  // 00675422 push 0x359EBC
    c.eax = R32(c.fs_base);  // 00675427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067542D push eax
    W32(c.fs_base, c.esp);  // 0067542E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00675435 sub esp, 0x0C
    Push(c, c.ebx);  // 00675438 push ebx
    Push(c, c.esi);  // 00675439 push esi
    Push(c, c.edi);  // 0067543A push edi
    c.ebx = 0u;  // 0067543B xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 0067543D mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00675441 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00675445 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00675449 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 0067544D push 0x04
    Push(c, 0x1u);  // 0067544F push 0x01
    c.ecx = c.esp + 0x14u;  // 00675451 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00675455 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x0067545F);  // 0067545A call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 0067545F mov esi, [esp+0x28]
    c.edi = R32(c.esp + 0xCu);  // 00675463 mov edi, [esp+0x0C]
    c.edx = R32(c.esp + 0x34u);  // 00675467 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 0067546B push ecx
    W32(c.edi, c.esi);  // 0067546C mov [edi], esi
    c.ecx = R32(0x922E84u);  // 0067546E mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00675474 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00675476 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0067547A push ecx
    W32(c.eax, c.ecx);  // 0067547B mov [eax], ecx
    c.eax = c.esp;  // 0067547D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067547F mov [esp+0x30], esp
    Push(c, c.ecx);  // 00675483 push ecx
    W32(c.eax, c.edx);  // 00675484 mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 00675486 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 0067548A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0067548C mov [esp+0x34], esp
    Push(c, c.eax);  // 00675490 push eax
    CallAt(c, 0x0011D5E0, 0x00675496);  // 00675491 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00675496 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 0067549A push ecx
    c.esp = c.esp - 0xCu;  // 0067549B sub esp, 0x0C
    c.ecx = c.esp;  // 0067549E mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006754A0 lea edx, [esp+0x28]
    W32(c.esp + 0x50u, c.esp);  // 006754A4 mov [esp+0x50], esp
    Push(c, c.edx);  // 006754A8 push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006754A9 mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 006754AE mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006754B0 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006754B3 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006754BB);  // 006754B6 call 0x0045C270
    Push(c, c.ecx);  // 006754BB push ecx
    c.eax = c.esp;  // 006754BC mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006754BE mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006754C2 mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006754C4 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CF80, 0x006754CE);  // 006754C9 call 0x0016CF80
    Push(c, c.edi);  // 006754CE push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006754CF mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x006754D8);  // 006754D3 call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 006754D8 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 006754DB lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006754DF mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006754EC);  // 006754E7 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006754EC mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 006754F0 pop edi
    c.esi = Pop(c);  // 006754F1 pop esi
    W32(c.fs_base, c.ecx);  // 006754F2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006754F9 pop ebx
    c.esp = c.esp + 0x18u;  // 006754FA add esp, 0x18
    return Ret(c);  // 006754FD ret
}

// BroLvl_piano_lupo_Wait_674C60_TROINA (00674C60): calls Scr_Wait, DynArray_Resize, ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_piano_lupo_Wait_626DD0, 0x00626DD0, of PIANLUPO)
void BroLvl_piano_lupo_Wait_674C60_TROINA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00674C60 push 0xFFFFFFFF
    Push(c, 0x359DD2u);  // 00674C62 push 0x359DD2
    c.eax = R32(c.fs_base);  // 00674C67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00674C6D push eax
    W32(c.fs_base, c.esp);  // 00674C6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00674C75 sub esp, 0x0C
    Push(c, c.ebx);  // 00674C78 push ebx
    Push(c, c.esi);  // 00674C79 push esi
    c.ecx = R32(c.esp + 0x38u);  // 00674C7A mov ecx, [esp+0x38]
    c.ebx = 0u;  // 00674C7E xor ebx, ebx
    W32(c.esp + 0x38u, c.ecx);  // 00674C80 mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00674C84 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00674C91 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x1Cu, c.ebx);  // 00674C95 mov [esp+0x1C], ebx
    if (EvenParity(ua & ub)) {  // 00674C99 jnp 0x00674CA4
        Push(c, c.ecx);  // 00674C9B push ecx
        CallAt(c, 0x0011E4F0, 0x00674CA1);  // 00674C9C call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00674CA1 add esp, 0x04
    }
    W32(c.esp + 0x8u, c.ebx);  // 00674CA4 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00674CA8 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00674CAC mov [esp+0x10], ebx
    Push(c, 0x4u);  // 00674CB0 push 0x04
    Push(c, 0x1u);  // 00674CB2 push 0x01
    c.ecx = c.esp + 0x10u;  // 00674CB4 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00674CB8 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x00674CC2);  // 00674CBD call 0x00015A90
    c.eax = R32(c.esp + 0x8u);  // 00674CC2 mov eax, [esp+0x08]
    c.esi = R32(c.esp + 0x24u);  // 00674CC6 mov esi, [esp+0x24]
    c.edx = R32(c.esp + 0x30u);  // 00674CCA mov edx, [esp+0x30]
    Push(c, c.ecx);  // 00674CCE push ecx
    W32(c.eax, c.esi);  // 00674CCF mov [eax], esi
    c.eax = c.esp;  // 00674CD1 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00674CD3 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 00674CD7 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00674CD8 mov ecx, [esp+0x3C]
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00674CDC mov byte ptr [eax], bl
    c.eax = c.esp;  // 00674CDE mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00674CE0 mov [esp+0x40], esp
    Push(c, c.edx);  // 00674CE4 push edx
    Push(c, c.ecx);  // 00674CE5 push ecx
    W32(c.eax, c.ecx);  // 00674CE6 mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 00674CE8 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00674CEC mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00674CEE mov [esp+0x48], esp
    Push(c, c.eax);  // 00674CF2 push eax
    CallAt(c, 0x0011D5E0, 0x00674CF8);  // 00674CF3 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00674CF8 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 00674CFC push ecx
    c.edx = c.esp + 0x1Cu;  // 00674CFD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00674D01 push edx
    Push(c, c.ecx);  // 00674D02 push ecx
    c.eax = c.esp;  // 00674D03 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00674D05 mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 00674D09 mov [eax], esi
    CallAt(c, 0x001784C0, 0x00674D10);  // 00674D0B call 0x001784C0
    c.eax = R32(c.esp + 0x24u);  // 00674D10 mov eax, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 00674D14 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00674D19 mov byte ptr [esp+0x1C], bl
    if (ua != ub) {  // 00674D1D jz 0x00674D28
        Push(c, c.eax);  // 00674D1F push eax
        CallAt(c, 0x002F5E10, 0x00674D25);  // 00674D20 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00674D25 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 00674D28 lea ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00674D2C mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00674D39);  // 00674D34 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00674D39 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 00674D3D pop esi
    W32(c.fs_base, c.ecx);  // 00674D3E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00674D45 pop ebx
    c.esp = c.esp + 0x18u;  // 00674D46 add esp, 0x18
    return Ret(c);  // 00674D49 ret
}

// BroLvl_piano_lupo_Wait_674F10_TROINA (00674F10): calls Scr_Wait, DynArray_Resize, ScriptString_Copy, BroScr_AnimSingleAtEnt, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_piano_lupo_Wait_627030, 0x00627030, of PIANLUPO)
void BroLvl_piano_lupo_Wait_674F10_TROINA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00674F10 push 0xFFFFFFFF
    Push(c, 0x359E10u);  // 00674F12 push 0x359E10
    c.eax = R32(c.fs_base);  // 00674F17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00674F1D push eax
    W32(c.fs_base, c.esp);  // 00674F1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00674F25 sub esp, 0x0C
    Push(c, c.ebx);  // 00674F28 push ebx
    Push(c, c.esi);  // 00674F29 push esi
    c.ecx = R32(c.esp + 0x38u);  // 00674F2A mov ecx, [esp+0x38]
    c.ebx = 0u;  // 00674F2E xor ebx, ebx
    W32(c.esp + 0x38u, c.ecx);  // 00674F30 mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00674F34 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00674F41 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x1Cu, c.ebx);  // 00674F45 mov [esp+0x1C], ebx
    if (EvenParity(ua & ub)) {  // 00674F49 jnp 0x00674F54
        Push(c, c.ecx);  // 00674F4B push ecx
        CallAt(c, 0x0011E4F0, 0x00674F51);  // 00674F4C call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00674F51 add esp, 0x04
    }
    W32(c.esp + 0x8u, c.ebx);  // 00674F54 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00674F58 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00674F5C mov [esp+0x10], ebx
    Push(c, 0x4u);  // 00674F60 push 0x04
    Push(c, 0x1u);  // 00674F62 push 0x01
    c.ecx = c.esp + 0x10u;  // 00674F64 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00674F68 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x00674F72);  // 00674F6D call 0x00015A90
    c.eax = R32(c.esp + 0x8u);  // 00674F72 mov eax, [esp+0x08]
    c.esi = R32(c.esp + 0x24u);  // 00674F76 mov esi, [esp+0x24]
    c.edx = R32(c.esp + 0x30u);  // 00674F7A mov edx, [esp+0x30]
    Push(c, c.ecx);  // 00674F7E push ecx
    W32(c.eax, c.esi);  // 00674F7F mov [eax], esi
    c.eax = c.esp;  // 00674F81 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00674F83 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 00674F87 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00674F88 mov ecx, [esp+0x3C]
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00674F8C mov byte ptr [eax], bl
    c.eax = c.esp;  // 00674F8E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00674F90 mov [esp+0x40], esp
    Push(c, c.ecx);  // 00674F94 push ecx
    W32(c.eax, c.ecx);  // 00674F95 mov [eax], ecx
    c.eax = c.esp;  // 00674F97 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00674F99 mov [esp+0x44], esp
    Push(c, c.ecx);  // 00674F9D push ecx
    W32(c.eax, c.edx);  // 00674F9E mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 00674FA0 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00674FA4 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00674FA6 mov [esp+0x48], esp
    Push(c, c.eax);  // 00674FAA push eax
    CallAt(c, 0x0011D5E0, 0x00674FB0);  // 00674FAB call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00674FB0 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 00674FB4 push ecx
    c.edx = c.esp + 0x1Cu;  // 00674FB5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00674FB9 push edx
    Push(c, c.ecx);  // 00674FBA push ecx
    c.eax = c.esp;  // 00674FBB mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00674FBD mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 00674FC1 mov [eax], esi
    CallAt(c, 0x00178710, 0x00674FC8);  // 00674FC3 call 0x00178710
    c.eax = R32(c.esp + 0x24u);  // 00674FC8 mov eax, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 00674FCC add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00674FD1 mov byte ptr [esp+0x1C], bl
    if (ua != ub) {  // 00674FD5 jz 0x00674FE0
        Push(c, c.eax);  // 00674FD7 push eax
        CallAt(c, 0x002F5E10, 0x00674FDD);  // 00674FD8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00674FDD add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 00674FE0 lea ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00674FE4 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00674FF1);  // 00674FEC call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00674FF1 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 00674FF5 pop esi
    W32(c.fs_base, c.ecx);  // 00674FF6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00674FFD pop ebx
    c.esp = c.esp + 0x18u;  // 00674FFE add esp, 0x18
    return Ret(c);  // 00675001 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006652F0) { decomp::BroLvl_troina_WaitTillLoop_6652F0(ctx); }
DECOMP_FUNC(00665F80) { decomp::BroLvl_troina_e3_ev3_radio_damage_WaitTill_665F80(ctx); }
DECOMP_FUNC(006667B0) { decomp::BroLvl_troina_Wait_6667B0(ctx); }
DECOMP_FUNC(006668B0) { decomp::BroLvl_troina_WaitTillLoop_6668B0(ctx); }
DECOMP_FUNC(00669290) { decomp::BroLvl_troina_WaitTill_669290(ctx); }
DECOMP_FUNC(0066AA20) { decomp::BroLvl_troina_WaitNotify_66AA20(ctx); }
DECOMP_FUNC(0066FFED) { decomp::BroLvl_troina_Event2AxisGuys_WaitLoop_66FFED(ctx); }
DECOMP_FUNC(00675420) { decomp::BroLvl_troina_RunOn_675420(ctx); }
DECOMP_FUNC(00674C60) { decomp::BroLvl_piano_lupo_Wait_674C60_TROINA(ctx); }
DECOMP_FUNC(00674F10) { decomp::BroLvl_piano_lupo_Wait_674F10_TROINA(ctx); }
