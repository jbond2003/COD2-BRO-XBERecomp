// script / EILEDORF mission section, agent 1 round 80: eiledorf level script functions (one per code shape; the functions of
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

// BroLvl_eiledorf_TanksPassedCorner_WaitTill_73E800 (0073E800): a piece of BroLvl_eilendorf_TanksPassedCorner (+0x4A0); the texts targetname, kelly_event4_moveup1, BAN_KEL_SMI_Keepyourhe, kelly_event4_moveup2, kelly_gate_spot; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x922188, 0x9221CC, 0x922688, 0x92220C, 0x922238; an SEH frame
void BroLvl_eiledorf_TanksPassedCorner_WaitTill_73E800(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0073E800 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0073E806 push 0xFFFFFFFF
    Push(c, 0x365616u);  // 0073E808 push 0x365616
    Push(c, c.eax);  // 0073E80D push eax
    c.eax = R32(0x922030u);  // 0073E80E mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 0073E813 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0073E81A sub esp, 0x18
    Push(c, c.esi);  // 0073E81D push esi
    Push(c, c.edi);  // 0073E81E push edi
    c.edi = 0u;  // 0073E81F xor edi, edi
    if (c.eax != c.edi) {  // 0073E823 jz 0x0073E82A
        c.eax = c.eax + 0x4u;  // 0073E825 add eax, 0x04
        goto loc_0073E82C;  // 0073E828 jmp 0x0073E82C
    }
    c.eax = 0u;  // 0073E82A xor eax, eax
loc_0073E82C:
    c.eax = R32(c.eax);  // 0073E82C mov eax, [eax]
    Push(c, 0x69A653DAu);  // 0073E82E push 0x69A653DA
    Push(c, c.eax);  // 0073E833 push eax
    CallAt(c, R32(0x922188u), 0x0073E83A);  // 0073E834 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0073E83A add esp, 0x08
    Push(c, 0x82DDA8u);  // 0073E83D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0073E842 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0073E84B);  // 0073E846 call 0x0011EB50
    Push(c, 0x81E0C4u);  // 0073E84B push 0x81E0C4
    c.ecx = c.esp + 0x10u;  // 0073E850 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 0073E854 mov [esp+0x2C], edi
    CallAt(c, 0x0011EB50, 0x0073E85D);  // 0073E858 call 0x0011EB50
    Push(c, c.edi);  // 0073E85D push edi
    Push(c, c.edi);  // 0073E85E push edi
    c.eax = c.esp + 0x18u;  // 0073E85F lea eax, [esp+0x18]
    Push(c, c.eax);  // 0073E863 push eax
    c.ecx = c.esp + 0x18u;  // 0073E864 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0073E868 push ecx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0073E869 mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221CCu), 0x0073E874);  // 0073E86E call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0073E874 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0073E877 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x8u, c.eax);  // 0073E87C mov [esp+0x08], eax
    if (ua == ub) {  // 0073E880 jnz 0x0073E886
        W32(c.esp + 0x8u, c.edi);  // 0073E882 mov [esp+0x08], edi
    }
    c.edx = R32(0x922030u);  // 0073E886 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 0073E88C mov eax, [edx+0x848]
    c.ecx = c.esp + 0x8u;  // 0073E892 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0073E896 push ecx
    Push(c, c.eax);  // 0073E897 push eax
    CallAt(c, R32(0x922688u), 0x0073E89E);  // 0073E898 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0073E89E add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0073E8A1 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0073E8A5 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x0073E8AF);  // 0073E8AA call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0073E8AF lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0073E8B3 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0073E8BC);  // 0073E8B7 call 0x0011D640
    c.edx = R32(0x922030u);  // 0073E8BC mov edx, [0x00922030]
    c.eax = 0x32304Cu;  // 0073E8C2 mov eax, 0x32304C
    Push(c, c.eax);  // 0073E8C7 push eax
    Push(c, c.ecx);  // 0073E8C8 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 0073E8C9 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 0073E8CF mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0073E8D1 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0073E8D5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0073E8DC);  // 0073E8D7 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0073E8DC add esp, 0x08
    Push(c, 0x81E0ACu);  // 0073E8DF push 0x81E0AC
    c.ecx = c.esp + 0x14u;  // 0073E8E4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0073E8ED);  // 0073E8E8 call 0x0011EB50
    c.edx = R32(0x922030u);  // 0073E8ED mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 0073E8F3 mov eax, [edx+0x848]
    Push(c, c.edi);  // 0073E8F9 push edi
    Push(c, c.edi);  // 0073E8FA push edi
    c.ecx = c.esp + 0x18u;  // 0073E8FB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0073E8FF push ecx
    Push(c, c.eax);  // 0073E900 push eax
    W32(c.esp + 0x38u, 0x2u);  // 0073E901 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x92220Cu), 0x0073E90F);  // 0073E909 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0073E90F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0073E912 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0073E916 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0073E91F);  // 0073E91A call 0x0011D640
    Push(c, 0x40A00000u);  // 0073E91F push 0x40A00000
    Push(c, 0x40400000u);  // 0073E924 push 0x40400000
    CallAt(c, R32(0x922238u), 0x0073E92F);  // 0073E929 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 0073E92F fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 0073E933 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x0073E93B);  // 0073E936 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0073E93B add esp, 0x04
    Push(c, 0x82DDA8u);  // 0073E93E push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0073E943 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0073E94C);  // 0073E947 call 0x0011EB50
    Push(c, 0x81E094u);  // 0073E94C push 0x81E094
    c.ecx = c.esp + 0x10u;  // 0073E951 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, 0x3u);  // 0073E955 mov dword ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011EB50, 0x0073E962);  // 0073E95D call 0x0011EB50
    Push(c, c.edi);  // 0073E962 push edi
    Push(c, c.edi);  // 0073E963 push edi
    c.edx = c.esp + 0x10u;  // 0073E964 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0073E968 push edx
    c.eax = c.esp + 0x18u;  // 0073E969 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0073E96D push eax
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 0073E96E mov byte ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221CCu), 0x0073E979);  // 0073E973 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0073E979 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 0073E97E mov [esp+0x10], eax
    if (ua == ub) {  // 0073E982 jnz 0x0073E988
        W32(c.esp + 0x10u, c.edi);  // 0073E984 mov [esp+0x10], edi
    }
    c.ecx = R32(0x922030u);  // 0073E988 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x848u);  // 0073E98E mov eax, [ecx+0x848]
    c.edx = c.esp + 0x10u;  // 0073E994 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0073E998 push edx
    Push(c, c.eax);  // 0073E999 push eax
    CallAt(c, R32(0x922688u), 0x0073E9A0);  // 0073E99A call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0073E9A0 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0073E9A3 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 0073E9A7 mov byte ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D640, 0x0073E9B1);  // 0073E9AC call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0073E9B1 lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.esi);  // 0073E9B5 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0073E9BE);  // 0073E9B9 call 0x0011D640
    c.eax = 0x32304Cu;  // 0073E9BE mov eax, 0x32304C
    Push(c, c.eax);  // 0073E9C3 push eax
    Push(c, c.ecx);  // 0073E9C4 push ecx
    c.ecx = R32(0x922030u);  // 0073E9C5 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x848u);  // 0073E9CB mov edx, [ecx+0x848]
    c.eax = c.esp;  // 0073E9D1 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0073E9D3 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0073E9D7 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0073E9DE);  // 0073E9D9 call 0x0011E570
    Push(c, 0x40A00000u);  // 0073E9DE push 0x40A00000
    Push(c, 0x40400000u);  // 0073E9E3 push 0x40400000
    CallAt(c, R32(0x922238u), 0x0073E9EE);  // 0073E9E8 call [0x00922238]
    FstpF(c, c.esp + 0xCu);  // 0073E9EE fstp [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 0073E9F2 add esp, 0x0C
    CallAt(c, 0x0011E4F0, 0x0073E9FA);  // 0073E9F5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0073E9FA add esp, 0x04
    Push(c, 0x82DDA8u);  // 0073E9FD push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0073EA02 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0073EA0B);  // 0073EA06 call 0x0011EB50
    Push(c, 0x81E084u);  // 0073EA0B push 0x81E084
    c.ecx = c.esp + 0x1Cu;  // 0073EA10 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, 0x5u);  // 0073EA14 mov dword ptr [esp+0x2C], 0x05
    CallAt(c, 0x0011EB50, 0x0073EA21);  // 0073EA1C call 0x0011EB50
    Push(c, c.edi);  // 0073EA21 push edi
    Push(c, c.edi);  // 0073EA22 push edi
    c.eax = c.esp + 0x24u;  // 0073EA23 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0073EA27 push eax
    c.ecx = c.esp + 0x24u;  // 0073EA28 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0073EA2C push ecx
    W8(c.esp + 0x38u, uint8_t(0x6u));  // 0073EA2D mov byte ptr [esp+0x38], 0x06
    CallAt(c, R32(0x9221CCu), 0x0073EA38);  // 0073EA32 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0073EA38 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 0073EA3D mov [esp+0x14], eax
    if (ua == ub) {  // 0073EA41 jnz 0x0073EA47
        W32(c.esp + 0x14u, c.edi);  // 0073EA43 mov [esp+0x14], edi
    }
    c.edx = R32(0x922030u);  // 0073EA47 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 0073EA4D mov eax, [edx+0x848]
    c.ecx = c.esp + 0x14u;  // 0073EA53 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0073EA57 push ecx
    Push(c, c.eax);  // 0073EA58 push eax
    CallAt(c, R32(0x922688u), 0x0073EA5F);  // 0073EA59 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0073EA5F add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0073EA62 lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t(0x5u));  // 0073EA66 mov byte ptr [esp+0x28], 0x05
    CallAt(c, 0x0011D640, 0x0073EA70);  // 0073EA6B call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0073EA70 lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.esi);  // 0073EA74 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0073EA7D);  // 0073EA78 call 0x0011D640
    c.edx = R32(0x922030u);  // 0073EA7D mov edx, [0x00922030]
    c.eax = 0x32304Cu;  // 0073EA83 mov eax, 0x32304C
    Push(c, c.eax);  // 0073EA88 push eax
    Push(c, c.ecx);  // 0073EA89 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 0073EA8A mov ecx, [edx+0x848]
    c.eax = c.esp;  // 0073EA90 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0073EA92 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0073EA96 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0073EA9D);  // 0073EA98 call 0x0011E570
    Push(c, 0x40A00000u);  // 0073EA9D push 0x40A00000
    Push(c, 0x40400000u);  // 0073EAA2 push 0x40400000
    CallAt(c, R32(0x922238u), 0x0073EAAD);  // 0073EAA7 call [0x00922238]
    FstpF(c, c.esp + 0xCu);  // 0073EAAD fstp [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 0073EAB1 add esp, 0x0C
    CallAt(c, 0x0011E4F0, 0x0073EAB9);  // 0073EAB4 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x24u);  // 0073EAB9 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0073EABD add esp, 0x04
    c.edi = Pop(c);  // 0073EAC0 pop edi
    W32(c.fs_base, c.ecx);  // 0073EAC1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073EAC8 pop esi
    c.esp = c.esp + 0x24u;  // 0073EAC9 add esp, 0x24
    return Ret(c);  // 0073EACC ret
}

// BroLvl_eiledorf_TanksPassedCorner_WaitTill_73EAD0 (0073EAD0): a piece of BroLvl_eilendorf_TanksPassedCorner (+0x770); the texts targetname, smith_event4_moveup1, e6_guy_startpoint1, BAN_KEL_SMI_Keepyourhe, smith_gate_spot; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x922188, 0x9221CC, 0x922688, 0x922238, 0x92220C; an SEH frame
void BroLvl_eiledorf_TanksPassedCorner_WaitTill_73EAD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0073EAD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0073EAD6 push 0xFFFFFFFF
    Push(c, 0x365658u);  // 0073EAD8 push 0x365658
    Push(c, c.eax);  // 0073EADD push eax
    c.eax = R32(0x922030u);  // 0073EADE mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 0073EAE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0073EAEA sub esp, 0x18
    Push(c, c.esi);  // 0073EAED push esi
    Push(c, c.edi);  // 0073EAEE push edi
    c.edi = 0u;  // 0073EAEF xor edi, edi
    if (c.eax != c.edi) {  // 0073EAF3 jz 0x0073EAFA
        c.eax = c.eax + 0x4u;  // 0073EAF5 add eax, 0x04
        goto loc_0073EAFC;  // 0073EAF8 jmp 0x0073EAFC
    }
    c.eax = 0u;  // 0073EAFA xor eax, eax
loc_0073EAFC:
    c.eax = R32(c.eax);  // 0073EAFC mov eax, [eax]
    Push(c, 0x69A653DAu);  // 0073EAFE push 0x69A653DA
    Push(c, c.eax);  // 0073EB03 push eax
    CallAt(c, R32(0x922188u), 0x0073EB0A);  // 0073EB04 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0073EB0A add esp, 0x08
    Push(c, 0x82DDA8u);  // 0073EB0D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0073EB12 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0073EB1B);  // 0073EB16 call 0x0011EB50
    Push(c, 0x81E100u);  // 0073EB1B push 0x81E100
    c.ecx = c.esp + 0x10u;  // 0073EB20 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 0073EB24 mov [esp+0x2C], edi
    CallAt(c, 0x0011EB50, 0x0073EB2D);  // 0073EB28 call 0x0011EB50
    Push(c, c.edi);  // 0073EB2D push edi
    Push(c, c.edi);  // 0073EB2E push edi
    c.eax = c.esp + 0x18u;  // 0073EB2F lea eax, [esp+0x18]
    Push(c, c.eax);  // 0073EB33 push eax
    c.ecx = c.esp + 0x18u;  // 0073EB34 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0073EB38 push ecx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0073EB39 mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221CCu), 0x0073EB44);  // 0073EB3E call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0073EB44 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0073EB47 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x8u, c.eax);  // 0073EB4C mov [esp+0x08], eax
    if (ua == ub) {  // 0073EB50 jnz 0x0073EB56
        W32(c.esp + 0x8u, c.edi);  // 0073EB52 mov [esp+0x08], edi
    }
    c.edx = R32(0x922030u);  // 0073EB56 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 0073EB5C mov eax, [edx+0x908]
    c.ecx = c.esp + 0x8u;  // 0073EB62 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0073EB66 push ecx
    Push(c, c.eax);  // 0073EB67 push eax
    CallAt(c, R32(0x922688u), 0x0073EB6E);  // 0073EB68 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0073EB6E add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0073EB71 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0073EB75 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x0073EB7F);  // 0073EB7A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0073EB7F lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0073EB83 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0073EB8C);  // 0073EB87 call 0x0011D640
    c.edx = R32(0x922030u);  // 0073EB8C mov edx, [0x00922030]
    c.eax = 0x32304Cu;  // 0073EB92 mov eax, 0x32304C
    Push(c, c.eax);  // 0073EB97 push eax
    Push(c, c.ecx);  // 0073EB98 push ecx
    c.ecx = R32(c.edx + 0x908u);  // 0073EB99 mov ecx, [edx+0x908]
    c.eax = c.esp;  // 0073EB9F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0073EBA1 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0073EBA5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0073EBAC);  // 0073EBA7 call 0x0011E570
    Push(c, 0x40A00000u);  // 0073EBAC push 0x40A00000
    Push(c, 0x40400000u);  // 0073EBB1 push 0x40400000
    CallAt(c, R32(0x922238u), 0x0073EBBC);  // 0073EBB6 call [0x00922238]
    FstpF(c, c.esp + 0xCu);  // 0073EBBC fstp [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 0073EBC0 add esp, 0x0C
    CallAt(c, 0x0011E4F0, 0x0073EBC8);  // 0073EBC3 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0073EBC8 add esp, 0x04
    Push(c, 0x82DDA8u);  // 0073EBCB push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0073EBD0 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0073EBD9);  // 0073EBD4 call 0x0011EB50
    Push(c, 0x81E0ECu);  // 0073EBD9 push 0x81E0EC
    c.ecx = c.esp + 0x10u;  // 0073EBDE lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, 0x2u);  // 0073EBE2 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011EB50, 0x0073EBEF);  // 0073EBEA call 0x0011EB50
    Push(c, c.edi);  // 0073EBEF push edi
    Push(c, c.edi);  // 0073EBF0 push edi
    c.edx = c.esp + 0x10u;  // 0073EBF1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0073EBF5 push edx
    c.eax = c.esp + 0x18u;  // 0073EBF6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0073EBFA push eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0073EBFB mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221CCu), 0x0073EC06);  // 0073EC00 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0073EC06 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 0073EC0B mov [esp+0x10], eax
    if (ua == ub) {  // 0073EC0F jnz 0x0073EC15
        W32(c.esp + 0x10u, c.edi);  // 0073EC11 mov [esp+0x10], edi
    }
    c.ecx = R32(0x922030u);  // 0073EC15 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 0073EC1B mov eax, [ecx+0x908]
    c.edx = c.esp + 0x10u;  // 0073EC21 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0073EC25 push edx
    Push(c, c.eax);  // 0073EC26 push eax
    CallAt(c, R32(0x922688u), 0x0073EC2D);  // 0073EC27 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0073EC2D add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0073EC30 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 0073EC34 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D640, 0x0073EC3E);  // 0073EC39 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0073EC3E lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.esi);  // 0073EC42 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0073EC4B);  // 0073EC46 call 0x0011D640
    c.eax = 0x32304Cu;  // 0073EC4B mov eax, 0x32304C
    Push(c, c.eax);  // 0073EC50 push eax
    Push(c, c.ecx);  // 0073EC51 push ecx
    c.ecx = R32(0x922030u);  // 0073EC52 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x908u);  // 0073EC58 mov edx, [ecx+0x908]
    c.eax = c.esp;  // 0073EC5E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0073EC60 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0073EC64 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0073EC6B);  // 0073EC66 call 0x0011E570
    Push(c, 0x40A00000u);  // 0073EC6B push 0x40A00000
    Push(c, 0x40400000u);  // 0073EC70 push 0x40400000
    CallAt(c, R32(0x922238u), 0x0073EC7B);  // 0073EC75 call [0x00922238]
    FstpF(c, c.esp + 0xCu);  // 0073EC7B fstp [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 0073EC7F add esp, 0x0C
    CallAt(c, 0x0011E4F0, 0x0073EC87);  // 0073EC82 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0073EC87 add esp, 0x04
    Push(c, 0x81E0ACu);  // 0073EC8A push 0x81E0AC
    c.ecx = c.esp + 0x14u;  // 0073EC8F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0073EC98);  // 0073EC93 call 0x0011EB50
    c.eax = R32(0x922030u);  // 0073EC98 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x908u);  // 0073EC9D mov eax, [eax+0x908]
    Push(c, c.edi);  // 0073ECA3 push edi
    Push(c, c.edi);  // 0073ECA4 push edi
    c.ecx = c.esp + 0x18u;  // 0073ECA5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0073ECA9 push ecx
    Push(c, c.eax);  // 0073ECAA push eax
    W32(c.esp + 0x38u, 0x4u);  // 0073ECAB mov dword ptr [esp+0x38], 0x04
    CallAt(c, R32(0x92220Cu), 0x0073ECB9);  // 0073ECB3 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0073ECB9 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0073ECBC lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0073ECC0 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0073ECC9);  // 0073ECC4 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0073ECC9 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0073ECCE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0073ECD7);  // 0073ECD2 call 0x0011EB50
    Push(c, 0x81E0DCu);  // 0073ECD7 push 0x81E0DC
    c.ecx = c.esp + 0x1Cu;  // 0073ECDC lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, 0x5u);  // 0073ECE0 mov dword ptr [esp+0x2C], 0x05
    CallAt(c, 0x0011EB50, 0x0073ECED);  // 0073ECE8 call 0x0011EB50
    Push(c, c.edi);  // 0073ECED push edi
    Push(c, c.edi);  // 0073ECEE push edi
    c.edx = c.esp + 0x24u;  // 0073ECEF lea edx, [esp+0x24]
    Push(c, c.edx);  // 0073ECF3 push edx
    c.eax = c.esp + 0x24u;  // 0073ECF4 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0073ECF8 push eax
    W8(c.esp + 0x38u, uint8_t(0x6u));  // 0073ECF9 mov byte ptr [esp+0x38], 0x06
    CallAt(c, R32(0x9221CCu), 0x0073ED04);  // 0073ECFE call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0073ED04 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 0073ED09 mov [esp+0x14], eax
    if (ua == ub) {  // 0073ED0D jnz 0x0073ED13
        W32(c.esp + 0x14u, c.edi);  // 0073ED0F mov [esp+0x14], edi
    }
    c.ecx = R32(0x922030u);  // 0073ED13 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 0073ED19 mov eax, [ecx+0x908]
    c.edx = c.esp + 0x14u;  // 0073ED1F lea edx, [esp+0x14]
    Push(c, c.edx);  // 0073ED23 push edx
    Push(c, c.eax);  // 0073ED24 push eax
    CallAt(c, R32(0x922688u), 0x0073ED2B);  // 0073ED25 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0073ED2B add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0073ED2E lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t(0x5u));  // 0073ED32 mov byte ptr [esp+0x28], 0x05
    CallAt(c, 0x0011D640, 0x0073ED3C);  // 0073ED37 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0073ED3C lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.esi);  // 0073ED40 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0073ED49);  // 0073ED44 call 0x0011D640
    c.eax = 0x32304Cu;  // 0073ED49 mov eax, 0x32304C
    Push(c, c.eax);  // 0073ED4E push eax
    Push(c, c.ecx);  // 0073ED4F push ecx
    c.ecx = R32(0x922030u);  // 0073ED50 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x908u);  // 0073ED56 mov edx, [ecx+0x908]
    c.eax = c.esp;  // 0073ED5C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0073ED5E mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0073ED62 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0073ED69);  // 0073ED64 call 0x0011E570
    Push(c, 0x40A00000u);  // 0073ED69 push 0x40A00000
    Push(c, 0x40400000u);  // 0073ED6E push 0x40400000
    CallAt(c, R32(0x922238u), 0x0073ED79);  // 0073ED73 call [0x00922238]
    FstpF(c, c.esp + 0xCu);  // 0073ED79 fstp [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 0073ED7D add esp, 0x0C
    CallAt(c, 0x0011E4F0, 0x0073ED85);  // 0073ED80 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x24u);  // 0073ED85 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0073ED89 add esp, 0x04
    c.edi = Pop(c);  // 0073ED8C pop edi
    W32(c.fs_base, c.ecx);  // 0073ED8D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073ED94 pop esi
    c.esp = c.esp + 0x24u;  // 0073ED95 add esp, 0x24
    return Ret(c);  // 0073ED98 ret
}

// BroLvl_eiledorf_SetupFv3Triggers_WaitOnObject_740DE0 (00740DE0): the texts approaching_fv3, close_to_fv3, enter_right_bunker, post_right_branch, right_branch_approach, right_bunker_moveup, pgm254, CP396, entering_midbunker, leaving_midbunker; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C4, 0x922540; an SEH frame
void BroLvl_eiledorf_SetupFv3Triggers_WaitOnObject_740DE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00740DE0 push 0xFFFFFFFF
    Push(c, 0x365976u);  // 00740DE2 push 0x365976
    c.eax = R32(c.fs_base);  // 00740DE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00740DED push eax
    W32(c.fs_base, c.esp);  // 00740DEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00740DF5 sub esp, 0x08
    c.eax = R32(0x922030u);  // 00740DF8 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x990u);  // 00740DFD mov ecx, [eax+0x990]
    Push(c, c.esi);  // 00740E03 push esi
    Push(c, c.ecx);  // 00740E04 push ecx
    CallAt(c, 0x0011E780, 0x00740E0A);  // 00740E05 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 00740E0A add esp, 0x04
    Push(c, 0x81E81Cu);  // 00740E0D push 0x81E81C
    c.ecx = c.esp + 0x8u;  // 00740E12 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740E1B);  // 00740E16 call 0x0011EB50
    Push(c, 0x0u);  // 00740E1B push 0x00
    Push(c, 0x0u);  // 00740E1D push 0x00
    Push(c, 0x0u);  // 00740E1F push 0x00
    c.edx = c.esp + 0x10u;  // 00740E21 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740E25 push 0xD786B4C
    Push(c, c.edx);  // 00740E2A push edx
    W32(c.esp + 0x28u, 0x0u);  // 00740E2B mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00740E39);  // 00740E33 call [0x009221C4]
    Push(c, c.eax);  // 00740E39 push eax
    CallAt(c, R32(0x922540u), 0x00740E40);  // 00740E3A call [0x00922540]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00740E40 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 00740E43 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740E46 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740E4A mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740E53);  // 00740E4E call 0x0011D640
    Push(c, 0x81E80Cu);  // 00740E53 push 0x81E80C
    c.ecx = c.esp + 0x8u;  // 00740E58 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740E61);  // 00740E5C call 0x0011EB50
    Push(c, 0x0u);  // 00740E61 push 0x00
    Push(c, 0x0u);  // 00740E63 push 0x00
    Push(c, 0x0u);  // 00740E65 push 0x00
    c.eax = c.esp + 0x10u;  // 00740E67 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740E6B push 0xD786B4C
    Push(c, c.eax);  // 00740E70 push eax
    W32(c.esp + 0x28u, 0x1u);  // 00740E71 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x00740E7F);  // 00740E79 call [0x009221C4]
    Push(c, c.eax);  // 00740E7F push eax
    CallAt(c, R32(0x922540u), 0x00740E86);  // 00740E80 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740E86 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740E89 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740E8D mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740E96);  // 00740E91 call 0x0011D640
    Push(c, 0x81E7F8u);  // 00740E96 push 0x81E7F8
    c.ecx = c.esp + 0x8u;  // 00740E9B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740EA4);  // 00740E9F call 0x0011EB50
    Push(c, 0x0u);  // 00740EA4 push 0x00
    Push(c, 0x0u);  // 00740EA6 push 0x00
    Push(c, 0x0u);  // 00740EA8 push 0x00
    c.ecx = c.esp + 0x10u;  // 00740EAA lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740EAE push 0xD786B4C
    Push(c, c.ecx);  // 00740EB3 push ecx
    W32(c.esp + 0x28u, 0x2u);  // 00740EB4 mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221C4u), 0x00740EC2);  // 00740EBC call [0x009221C4]
    Push(c, c.eax);  // 00740EC2 push eax
    CallAt(c, R32(0x922540u), 0x00740EC9);  // 00740EC3 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740EC9 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740ECC lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740ED0 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740ED9);  // 00740ED4 call 0x0011D640
    Push(c, 0x81E7E4u);  // 00740ED9 push 0x81E7E4
    c.ecx = c.esp + 0x8u;  // 00740EDE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740EE7);  // 00740EE2 call 0x0011EB50
    Push(c, 0x0u);  // 00740EE7 push 0x00
    Push(c, 0x0u);  // 00740EE9 push 0x00
    Push(c, 0x0u);  // 00740EEB push 0x00
    c.edx = c.esp + 0x10u;  // 00740EED lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740EF1 push 0xD786B4C
    Push(c, c.edx);  // 00740EF6 push edx
    W32(c.esp + 0x28u, 0x3u);  // 00740EF7 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9221C4u), 0x00740F05);  // 00740EFF call [0x009221C4]
    Push(c, c.eax);  // 00740F05 push eax
    CallAt(c, R32(0x922540u), 0x00740F0C);  // 00740F06 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740F0C add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740F0F lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740F13 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740F1C);  // 00740F17 call 0x0011D640
    Push(c, 0x81E7CCu);  // 00740F1C push 0x81E7CC
    c.ecx = c.esp + 0x8u;  // 00740F21 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740F2A);  // 00740F25 call 0x0011EB50
    Push(c, 0x0u);  // 00740F2A push 0x00
    Push(c, 0x0u);  // 00740F2C push 0x00
    Push(c, 0x0u);  // 00740F2E push 0x00
    c.eax = c.esp + 0x10u;  // 00740F30 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740F34 push 0xD786B4C
    Push(c, c.eax);  // 00740F39 push eax
    W32(c.esp + 0x28u, 0x4u);  // 00740F3A mov dword ptr [esp+0x28], 0x04
    CallAt(c, R32(0x9221C4u), 0x00740F48);  // 00740F42 call [0x009221C4]
    Push(c, c.eax);  // 00740F48 push eax
    CallAt(c, R32(0x922540u), 0x00740F4F);  // 00740F49 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740F4F add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740F52 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740F56 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740F5F);  // 00740F5A call 0x0011D640
    Push(c, 0x81E7B8u);  // 00740F5F push 0x81E7B8
    c.ecx = c.esp + 0x8u;  // 00740F64 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740F6D);  // 00740F68 call 0x0011EB50
    Push(c, 0x0u);  // 00740F6D push 0x00
    Push(c, 0x0u);  // 00740F6F push 0x00
    Push(c, 0x0u);  // 00740F71 push 0x00
    c.ecx = c.esp + 0x10u;  // 00740F73 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740F77 push 0xD786B4C
    Push(c, c.ecx);  // 00740F7C push ecx
    W32(c.esp + 0x28u, 0x5u);  // 00740F7D mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x9221C4u), 0x00740F8B);  // 00740F85 call [0x009221C4]
    Push(c, c.eax);  // 00740F8B push eax
    CallAt(c, R32(0x922540u), 0x00740F92);  // 00740F8C call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740F92 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740F95 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740F99 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740FA2);  // 00740F9D call 0x0011D640
    Push(c, 0x81E7B0u);  // 00740FA2 push 0x81E7B0
    c.ecx = c.esp + 0x8u;  // 00740FA7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740FB0);  // 00740FAB call 0x0011EB50
    Push(c, 0x0u);  // 00740FB0 push 0x00
    Push(c, 0x0u);  // 00740FB2 push 0x00
    Push(c, 0x0u);  // 00740FB4 push 0x00
    c.edx = c.esp + 0x10u;  // 00740FB6 lea edx, [esp+0x10]
    Push(c, 0xEE2890D4u);  // 00740FBA push 0xEE2890D4
    Push(c, c.edx);  // 00740FBF push edx
    W32(c.esp + 0x28u, 0x6u);  // 00740FC0 mov dword ptr [esp+0x28], 0x06
    CallAt(c, R32(0x9221C4u), 0x00740FCE);  // 00740FC8 call [0x009221C4]
    Push(c, c.eax);  // 00740FCE push eax
    CallAt(c, R32(0x922540u), 0x00740FD5);  // 00740FCF call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740FD5 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740FD8 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740FDC mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740FE5);  // 00740FE0 call 0x0011D640
    Push(c, 0x81E7A8u);  // 00740FE5 push 0x81E7A8
    c.ecx = c.esp + 0x8u;  // 00740FEA lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740FF3);  // 00740FEE call 0x0011EB50
    Push(c, 0x0u);  // 00740FF3 push 0x00
    Push(c, 0x0u);  // 00740FF5 push 0x00
    Push(c, 0x0u);  // 00740FF7 push 0x00
    c.eax = c.esp + 0x10u;  // 00740FF9 lea eax, [esp+0x10]
    Push(c, 0xEE2890D4u);  // 00740FFD push 0xEE2890D4
    Push(c, c.eax);  // 00741002 push eax
    W32(c.esp + 0x28u, 0x7u);  // 00741003 mov dword ptr [esp+0x28], 0x07
    CallAt(c, R32(0x9221C4u), 0x00741011);  // 0074100B call [0x009221C4]
    Push(c, c.eax);  // 00741011 push eax
    CallAt(c, R32(0x922540u), 0x00741018);  // 00741012 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00741018 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0074101B lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0074101F mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00741028);  // 00741023 call 0x0011D640
    Push(c, 0x81E794u);  // 00741028 push 0x81E794
    c.ecx = c.esp + 0x8u;  // 0074102D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741036);  // 00741031 call 0x0011EB50
    Push(c, 0x0u);  // 00741036 push 0x00
    Push(c, 0x0u);  // 00741038 push 0x00
    Push(c, 0x0u);  // 0074103A push 0x00
    Push(c, 0xD786B4Cu);  // 0074103C push 0xD786B4C
    c.ecx = c.esp + 0x14u;  // 00741041 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0x8u);  // 00741045 mov dword ptr [esp+0x24], 0x08
    Push(c, c.ecx);  // 0074104D push ecx
    CallAt(c, R32(0x9221C4u), 0x00741054);  // 0074104E call [0x009221C4]
    Push(c, c.eax);  // 00741054 push eax
    CallAt(c, R32(0x922540u), 0x0074105B);  // 00741055 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0074105B add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0074105E lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00741062 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0074106B);  // 00741066 call 0x0011D640
    Push(c, 0x81E780u);  // 0074106B push 0x81E780
    c.ecx = c.esp + 0xCu;  // 00741070 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00741079);  // 00741074 call 0x0011EB50
    Push(c, 0x0u);  // 00741079 push 0x00
    Push(c, 0x0u);  // 0074107B push 0x00
    Push(c, 0x0u);  // 0074107D push 0x00
    c.edx = c.esp + 0x14u;  // 0074107F lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00741083 push 0xD786B4C
    Push(c, c.edx);  // 00741088 push edx
    W32(c.esp + 0x28u, 0x9u);  // 00741089 mov dword ptr [esp+0x28], 0x09
    CallAt(c, R32(0x9221C4u), 0x00741097);  // 00741091 call [0x009221C4]
    Push(c, c.eax);  // 00741097 push eax
    CallAt(c, R32(0x922540u), 0x0074109E);  // 00741098 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0074109E add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 007410A1 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 007410A5 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x007410AE);  // 007410A9 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 007410AE mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 007410B2 pop esi
    W32(c.fs_base, c.ecx);  // 007410B3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 007410BA add esp, 0x14
    return Ret(c);  // 007410BD ret
}

// BroLvl_eiledorf_BridgeShermans_WaitOnObject_7413F0 (007413F0): the texts bridge_sherman1, bridge_sherman2, bridge_sherman3, targetname, pgm13, pgm18, pgm32, vehicles/us/sherman/v_sherman_d1; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x9221C4, 0x9221D0, 0x92287C, 0x922880, 0x922890, 0x922548, 0x9221A4; an SEH frame
void BroLvl_eiledorf_BridgeShermans_WaitOnObject_7413F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007413F0 push 0xFFFFFFFF
    Push(c, 0x365A44u);  // 007413F2 push 0x365A44
    c.eax = R32(c.fs_base);  // 007413F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007413FD push eax
    W32(c.fs_base, c.esp);  // 007413FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00741405 sub esp, 0x10
    c.eax = R32(0x922030u);  // 00741408 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x94Cu);  // 0074140D mov ecx, [eax+0x94C]
    Push(c, c.ebx);  // 00741413 push ebx
    Push(c, c.ebp);  // 00741414 push ebp
    Push(c, c.esi);  // 00741415 push esi
    Push(c, c.edi);  // 00741416 push edi
    Push(c, c.ecx);  // 00741417 push ecx
    CallAt(c, 0x0011E780, 0x0074141D);  // 00741418 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 0074141D add esp, 0x04
    Push(c, 0x81E944u);  // 00741420 push 0x81E944
    c.ecx = c.esp + 0x14u;  // 00741425 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074142E);  // 00741429 call 0x0011EB50
    Push(c, 0x0u);  // 0074142E push 0x00
    Push(c, 0x0u);  // 00741430 push 0x00
    Push(c, 0x0u);  // 00741432 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00741434 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00741438 push 0xD786B4C
    Push(c, c.edx);  // 0074143D push edx
    W32(c.esp + 0x3Cu, 0x0u);  // 0074143E mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0074144C);  // 00741446 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0074144C or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0074144F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00741452 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00741456 mov esi, eax
    W32(c.esp + 0x28u, c.ebx);  // 00741458 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x00741461);  // 0074145C call 0x0011D640
    Push(c, 0x81E934u);  // 00741461 push 0x81E934
    c.ecx = c.esp + 0x14u;  // 00741466 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074146F);  // 0074146A call 0x0011EB50
    Push(c, 0x0u);  // 0074146F push 0x00
    Push(c, 0x0u);  // 00741471 push 0x00
    Push(c, 0x0u);  // 00741473 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00741475 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00741479 push 0xD786B4C
    Push(c, c.eax);  // 0074147E push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 0074147F mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0074148D);  // 00741487 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074148D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00741490 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00741494 mov edi, eax
    W32(c.esp + 0x28u, c.ebx);  // 00741496 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x0074149F);  // 0074149A call 0x0011D640
    Push(c, 0x81E924u);  // 0074149F push 0x81E924
    c.ecx = c.esp + 0x14u;  // 007414A4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007414AD);  // 007414A8 call 0x0011EB50
    Push(c, 0x0u);  // 007414AD push 0x00
    Push(c, 0x0u);  // 007414AF push 0x00
    Push(c, 0x0u);  // 007414B1 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 007414B3 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 007414B7 push 0xD786B4C
    Push(c, c.ecx);  // 007414BC push ecx
    W32(c.esp + 0x3Cu, 0x2u);  // 007414BD mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221C4u), 0x007414CB);  // 007414C5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007414CB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007414CE lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 007414D2 mov ebp, eax
    W32(c.esp + 0x28u, c.ebx);  // 007414D4 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x007414DD);  // 007414D8 call 0x0011D640
    Push(c, 0x82DDA8u);  // 007414DD push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 007414E2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007414EB);  // 007414E6 call 0x0011EB50
    Push(c, 0x81E91Cu);  // 007414EB push 0x81E91C
    c.ecx = c.esp + 0x14u;  // 007414F0 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, 0x3u);  // 007414F4 mov dword ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011EB50, 0x00741501);  // 007414FC call 0x0011EB50
    Push(c, 0x0u);  // 00741501 push 0x00
    Push(c, 0x0u);  // 00741503 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00741505 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00741509 push edx
    c.eax = c.esp + 0x1Cu;  // 0074150A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0074150E push eax
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 0074150F mov byte ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221D0u), 0x0074151A);  // 00741514 call [0x009221D0]
    c.ecx = c.esp + 0x2Cu;  // 0074151A lea ecx, [esp+0x2C]
    W32(c.esp + 0x2Cu, c.eax);  // 0074151E mov [esp+0x2C], eax
    Push(c, c.ecx);  // 00741522 push ecx
    Push(c, c.esi);  // 00741523 push esi
    CallAt(c, R32(0x92287Cu), 0x0074152A);  // 00741524 call [0x0092287C]
    c.esp = c.esp + 0x18u;  // 0074152A add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0074152D lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 00741531 mov byte ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D640, 0x0074153B);  // 00741536 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0074153B lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 0074153F mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x00741548);  // 00741543 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00741548 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074154D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00741556);  // 00741551 call 0x0011EB50
    Push(c, 0x81E010u);  // 00741556 push 0x81E010
    c.ecx = c.esp + 0x18u;  // 0074155B lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x5u);  // 0074155F mov dword ptr [esp+0x2C], 0x05
    CallAt(c, 0x0011EB50, 0x0074156C);  // 00741567 call 0x0011EB50
    Push(c, 0x0u);  // 0074156C push 0x00
    Push(c, 0x0u);  // 0074156E push 0x00
    c.edx = c.esp + 0x18u;  // 00741570 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00741574 push edx
    c.eax = c.esp + 0x20u;  // 00741575 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00741579 push eax
    W8(c.esp + 0x38u, uint8_t(0x6u));  // 0074157A mov byte ptr [esp+0x38], 0x06
    CallAt(c, R32(0x9221D0u), 0x00741585);  // 0074157F call [0x009221D0]
    c.ecx = c.esp + 0x2Cu;  // 00741585 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00741589 push ecx
    Push(c, c.edi);  // 0074158A push edi
    W32(c.esp + 0x34u, c.eax);  // 0074158B mov [esp+0x34], eax
    CallAt(c, R32(0x92287Cu), 0x00741595);  // 0074158F call [0x0092287C]
    c.esp = c.esp + 0x18u;  // 00741595 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00741598 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x5u));  // 0074159C mov byte ptr [esp+0x28], 0x05
    CallAt(c, 0x0011D640, 0x007415A6);  // 007415A1 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007415A6 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebx);  // 007415AA mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x007415B3);  // 007415AE call 0x0011D640
    Push(c, 0x82DDA8u);  // 007415B3 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007415B8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007415C1);  // 007415BC call 0x0011EB50
    Push(c, 0x81E914u);  // 007415C1 push 0x81E914
    c.ecx = c.esp + 0x18u;  // 007415C6 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x7u);  // 007415CA mov dword ptr [esp+0x2C], 0x07
    CallAt(c, 0x0011EB50, 0x007415D7);  // 007415D2 call 0x0011EB50
    Push(c, 0x0u);  // 007415D7 push 0x00
    Push(c, 0x0u);  // 007415D9 push 0x00
    c.edx = c.esp + 0x18u;  // 007415DB lea edx, [esp+0x18]
    Push(c, c.edx);  // 007415DF push edx
    c.eax = c.esp + 0x20u;  // 007415E0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007415E4 push eax
    W8(c.esp + 0x38u, uint8_t(0x8u));  // 007415E5 mov byte ptr [esp+0x38], 0x08
    CallAt(c, R32(0x9221D0u), 0x007415F0);  // 007415EA call [0x009221D0]
    c.ecx = c.esp + 0x2Cu;  // 007415F0 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 007415F4 push ecx
    Push(c, c.ebp);  // 007415F5 push ebp
    W32(c.esp + 0x34u, c.eax);  // 007415F6 mov [esp+0x34], eax
    CallAt(c, R32(0x92287Cu), 0x00741600);  // 007415FA call [0x0092287C]
    c.esp = c.esp + 0x18u;  // 00741600 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00741603 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x7u));  // 00741607 mov byte ptr [esp+0x28], 0x07
    CallAt(c, 0x0011D640, 0x00741611);  // 0074160C call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00741611 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebx);  // 00741615 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x0074161E);  // 00741619 call 0x0011D640
    Push(c, c.esi);  // 0074161E push esi
    CallAt(c, R32(0x922880u), 0x00741625);  // 0074161F call [0x00922880]
    Push(c, c.edi);  // 00741625 push edi
    CallAt(c, R32(0x922880u), 0x0074162C);  // 00741626 call [0x00922880]
    Push(c, c.ebp);  // 0074162C push ebp
    CallAt(c, R32(0x922880u), 0x00741633);  // 0074162D call [0x00922880]
    Push(c, 0x41A00000u);  // 00741633 push 0x41A00000
    Push(c, 0x41A00000u);  // 00741638 push 0x41A00000
    Push(c, c.esi);  // 0074163D push esi
    CallAt(c, R32(0x922890u), 0x00741644);  // 0074163E call [0x00922890]
    Push(c, 0x41A00000u);  // 00741644 push 0x41A00000
    Push(c, 0x41A00000u);  // 00741649 push 0x41A00000
    Push(c, c.edi);  // 0074164E push edi
    CallAt(c, R32(0x922890u), 0x00741655);  // 0074164F call [0x00922890]
    Push(c, 0x41A00000u);  // 00741655 push 0x41A00000
    Push(c, 0x41A00000u);  // 0074165A push 0x41A00000
    Push(c, c.ebp);  // 0074165F push ebp
    CallAt(c, R32(0x922890u), 0x00741666);  // 00741660 call [0x00922890]
    Push(c, 0x3F800000u);  // 00741666 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00741670);  // 0074166B call 0x0011E4F0
    c.esp = c.esp + 0x34u;  // 00741670 add esp, 0x34
    Push(c, 0x81E8F0u);  // 00741673 push 0x81E8F0
    c.ecx = c.esp + 0x18u;  // 00741678 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00741681);  // 0074167C call 0x0011EB50
    c.edx = R32(0x922030u);  // 00741681 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x94Cu);  // 00741687 mov eax, [edx+0x94C]
    Push(c, c.eax);  // 0074168D push eax
    c.eax = c.esp + 0x18u;  // 0074168E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00741692 push eax
    Push(c, c.esi);  // 00741693 push esi
    W32(c.esp + 0x34u, 0x9u);  // 00741694 mov dword ptr [esp+0x34], 0x09
    CallAt(c, R32(0x922548u), 0x007416A2);  // 0074169C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 007416A2 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 007416A5 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 007416A9 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x007416B2);  // 007416AD call 0x0011D640
    Push(c, 0x6730AE8u);  // 007416B2 push 0x6730AE8
    Push(c, c.esi);  // 007416B7 push esi
    CallAt(c, R32(0x9221A4u), 0x007416BE);  // 007416B8 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007416BE add esp, 0x08
    Push(c, 0x81E8F0u);  // 007416C1 push 0x81E8F0
    c.ecx = c.esp + 0x18u;  // 007416C6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007416CF);  // 007416CA call 0x0011EB50
    c.ecx = R32(0x922030u);  // 007416CF mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x94Cu);  // 007416D5 mov eax, [ecx+0x94C]
    Push(c, c.eax);  // 007416DB push eax
    c.edx = c.esp + 0x18u;  // 007416DC lea edx, [esp+0x18]
    Push(c, c.edx);  // 007416E0 push edx
    Push(c, c.edi);  // 007416E1 push edi
    W32(c.esp + 0x34u, 0xAu);  // 007416E2 mov dword ptr [esp+0x34], 0x0A
    CallAt(c, R32(0x922548u), 0x007416F0);  // 007416EA call [0x00922548]
    c.esp = c.esp + 0xCu;  // 007416F0 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 007416F3 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 007416F7 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x00741700);  // 007416FB call 0x0011D640
    Push(c, 0x6730AE8u);  // 00741700 push 0x6730AE8
    Push(c, c.esi);  // 00741705 push esi
    CallAt(c, R32(0x9221A4u), 0x0074170C);  // 00741706 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0074170C add esp, 0x08
    Push(c, 0x81E8F0u);  // 0074170F push 0x81E8F0
    c.ecx = c.esp + 0x1Cu;  // 00741714 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0074171D);  // 00741718 call 0x0011EB50
    c.eax = R32(0x922030u);  // 0074171D mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x94Cu);  // 00741722 mov eax, [eax+0x94C]
    Push(c, c.eax);  // 00741728 push eax
    c.ecx = c.esp + 0x1Cu;  // 00741729 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0074172D push ecx
    Push(c, c.ebp);  // 0074172E push ebp
    W32(c.esp + 0x34u, 0xBu);  // 0074172F mov dword ptr [esp+0x34], 0x0B
    CallAt(c, R32(0x922548u), 0x0074173D);  // 00741737 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0074173D add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 00741740 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.ebx);  // 00741744 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x0074174D);  // 00741748 call 0x0011D640
    Push(c, 0x6730AE8u);  // 0074174D push 0x6730AE8
    Push(c, c.esi);  // 00741752 push esi
    CallAt(c, R32(0x9221A4u), 0x00741759);  // 00741753 call [0x009221A4]
    c.ecx = R32(c.esp + 0x28u);  // 00741759 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0074175D add esp, 0x08
    c.edi = Pop(c);  // 00741760 pop edi
    c.esi = Pop(c);  // 00741761 pop esi
    c.ebp = Pop(c);  // 00741762 pop ebp
    c.ebx = Pop(c);  // 00741763 pop ebx
    W32(c.fs_base, c.ecx);  // 00741764 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0074176B add esp, 0x1C
    return Ret(c);  // 0074176E ret
}

// BroLvl_eiledorf_RaftGuys_WaitLoop_744DE0 (00744DE0): a piece of BroLvl_eilendorf_RaftGuys (+0x1210); the texts outro_redshirt, Lt. Hubert, redshirt, outro_spawned_guy, targetname, outro_redshirt_spot; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, ScriptString_Copy, Scr_WaitTill; the script interface's 0x922188, 0x9221C4, 0x922520, 0x922214, 0x922D2C, 0x922DF4, 0x922B94, 0x922C44, 0x922B54, 0x9221CC, 0x922688, 0x9223A0, 0x9221A4; a loop; an SEH frame
void BroLvl_eiledorf_RaftGuys_WaitLoop_744DE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00744DE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00744DE6 push 0xFFFFFFFF
    Push(c, 0x365F02u);  // 00744DE8 push 0x365F02
    Push(c, c.eax);  // 00744DED push eax
    c.eax = R32(0x922030u);  // 00744DEE mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 00744DF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00744DFA sub esp, 0x14
    ua = c.eax;
    Push(c, c.esi);  // 00744DFF push esi
    Push(c, c.edi);  // 00744E00 push edi
    if (ua != 0) {  // 00744E01 jz 0x00744E08
        c.eax = c.eax + 0x4u;  // 00744E03 add eax, 0x04
        goto loc_00744E0A;  // 00744E06 jmp 0x00744E0A
    }
    c.eax = 0u;  // 00744E08 xor eax, eax
loc_00744E0A:
    c.eax = R32(c.eax);  // 00744E0A mov eax, [eax]
    Push(c, 0x81AFD3EEu);  // 00744E0C push 0x81AFD3EE
    Push(c, c.eax);  // 00744E11 push eax
    CallAt(c, R32(0x922188u), 0x00744E18);  // 00744E12 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00744E18 add esp, 0x08
    Push(c, 0x81EBC8u);  // 00744E1B push 0x81EBC8
    c.ecx = c.esp + 0xCu;  // 00744E20 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00744E29);  // 00744E24 call 0x0011EB50
    Push(c, 0x0u);  // 00744E29 push 0x00
    Push(c, 0x0u);  // 00744E2B push 0x00
    Push(c, 0x0u);  // 00744E2D push 0x00
    c.eax = c.esp + 0x14u;  // 00744E2F lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00744E33 push 0xD786B4C
    Push(c, c.eax);  // 00744E38 push eax
    W32(c.esp + 0x38u, 0x0u);  // 00744E39 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x00744E47);  // 00744E41 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00744E47 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00744E4A add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00744E4D lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00744E51 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 00744E53 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00744E5C);  // 00744E57 call 0x0011D640
    Push(c, 0x0u);  // 00744E5C push 0x00
    Push(c, c.esi);  // 00744E5E push esi
    CallAt(c, R32(0x922520u), 0x00744E65);  // 00744E5F call [0x00922520]
    c.ecx = R32(0x922030u);  // 00744E65 mov ecx, [0x00922030]
    W32(c.ecx + 0x974u, c.eax);  // 00744E6B mov [ecx+0x974], eax
    c.edx = R32(0x922030u);  // 00744E71 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x974u);  // 00744E77 mov eax, [edx+0x974]
    Push(c, c.eax);  // 00744E7D push eax
    CallAt(c, R32(0x922214u), 0x00744E84);  // 00744E7E call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00744E84 add esp, 0x0C
    if (c.eax != 0) goto loc_00744EC9;  // 00744E89 jnz 0x00744EC9
    goto loc_00744E90;  // 00744E8B jmp 0x00744E90
loc_00744E90:
    Push(c, 0x0u);  // 00744E90 push 0x00
    Push(c, c.esi);  // 00744E92 push esi
    CallAt(c, R32(0x922520u), 0x00744E99);  // 00744E93 call [0x00922520]
    c.ecx = R32(0x922030u);  // 00744E99 mov ecx, [0x00922030]
    Push(c, 0x3DCCCCCDu);  // 00744E9F push 0x3DCCCCCD
    W32(c.ecx + 0x974u, c.eax);  // 00744EA4 mov [ecx+0x974], eax
    CallAt(c, 0x0011E4F0, 0x00744EAF);  // 00744EAA call 0x0011E4F0
    c.edx = R32(0x922030u);  // 00744EAF mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x974u);  // 00744EB5 mov eax, [edx+0x974]
    Push(c, c.eax);  // 00744EBB push eax
    CallAt(c, R32(0x922214u), 0x00744EC2);  // 00744EBC call [0x00922214]
    c.esp = c.esp + 0x10u;  // 00744EC2 add esp, 0x10
    if (c.eax == 0) goto loc_00744E90;  // 00744EC7 jz 0x00744E90
loc_00744EC9:
    Push(c, 0x81EBBCu);  // 00744EC9 push 0x81EBBC
    c.ecx = c.esp + 0xCu;  // 00744ECE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00744ED7);  // 00744ED2 call 0x0011EB50
    c.esi = R32(0x922030u);  // 00744ED7 mov esi, [0x00922030]
    Push(c, c.ecx);  // 00744EDD push ecx
    c.edx = c.esp + 0xCu;  // 00744EDE lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00744EE2 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00744EE4 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00744EE8 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 00744EE9 mov dword ptr [esp+0x2C], 0x01
    c.esi = c.esi + 0x974u;  // 00744EF1 add esi, 0x974
    CallAt(c, 0x0011D5E0, 0x00744EFC);  // 00744EF7 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00744EFC mov eax, [esi]
    Push(c, c.eax);  // 00744EFE push eax
    CallAt(c, R32(0x922D2Cu), 0x00744F05);  // 00744EFF call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 00744F05 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00744F08 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edi);  // 00744F0C mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00744F15);  // 00744F10 call 0x0011D640
    c.ecx = R32(0x922030u);  // 00744F15 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x974u);  // 00744F1B mov edx, [ecx+0x974]
    Push(c, 0x42000000u);  // 00744F21 push 0x42000000
    Push(c, c.edx);  // 00744F26 push edx
    CallAt(c, R32(0x922DF4u), 0x00744F2D);  // 00744F27 call [0x00922DF4]
    c.eax = R32(0x922030u);  // 00744F2D mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x974u);  // 00744F32 mov ecx, [eax+0x974]
    Push(c, 0x186A0u);  // 00744F38 push 0x186A0
    Push(c, c.ecx);  // 00744F3D push ecx
    CallAt(c, R32(0x922B94u), 0x00744F44);  // 00744F3E call [0x00922B94]
    c.esp = c.esp + 0x10u;  // 00744F44 add esp, 0x10
    Push(c, 0x80C900u);  // 00744F47 push 0x80C900
    c.ecx = c.esp + 0xCu;  // 00744F4C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00744F55);  // 00744F50 call 0x0011EB50
    c.esi = R32(0x922030u);  // 00744F55 mov esi, [0x00922030]
    Push(c, c.ecx);  // 00744F5B push ecx
    c.edx = c.esp + 0xCu;  // 00744F5C lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00744F60 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00744F62 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00744F66 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 00744F67 mov dword ptr [esp+0x2C], 0x02
    c.esi = c.esi + 0x974u;  // 00744F6F add esi, 0x974
    CallAt(c, 0x0011D5E0, 0x00744F7A);  // 00744F75 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00744F7A mov eax, [esi]
    Push(c, c.eax);  // 00744F7C push eax
    CallAt(c, R32(0x922C44u), 0x00744F83);  // 00744F7D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00744F83 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00744F86 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edi);  // 00744F8A mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00744F93);  // 00744F8E call 0x0011D640
    Push(c, 0x81EBA8u);  // 00744F93 push 0x81EBA8
    c.ecx = c.esp + 0xCu;  // 00744F98 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00744FA1);  // 00744F9C call 0x0011EB50
    c.esi = R32(0x922030u);  // 00744FA1 mov esi, [0x00922030]
    Push(c, c.ecx);  // 00744FA7 push ecx
    c.edx = c.esp + 0xCu;  // 00744FA8 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00744FAC mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00744FAE mov [esp+0x1C], esp
    Push(c, c.edx);  // 00744FB2 push edx
    W32(c.esp + 0x2Cu, 0x3u);  // 00744FB3 mov dword ptr [esp+0x2C], 0x03
    c.esi = c.esi + 0x974u;  // 00744FBB add esi, 0x974
    CallAt(c, 0x0011D5E0, 0x00744FC6);  // 00744FC1 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00744FC6 mov eax, [esi]
    Push(c, c.eax);  // 00744FC8 push eax
    CallAt(c, R32(0x922B54u), 0x00744FCF);  // 00744FC9 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00744FCF add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00744FD2 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edi);  // 00744FD6 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00744FDF);  // 00744FDA call 0x0011D640
    Push(c, 0x82DDA8u);  // 00744FDF push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00744FE4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00744FED);  // 00744FE8 call 0x0011EB50
    Push(c, 0x81EB94u);  // 00744FED push 0x81EB94
    c.ecx = c.esp + 0x14u;  // 00744FF2 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, 0x4u);  // 00744FF6 mov dword ptr [esp+0x28], 0x04
    CallAt(c, 0x0011EB50, 0x00745003);  // 00744FFE call 0x0011EB50
    W8(c.esp + 0x24u, uint8_t(0x5u));  // 00745003 mov byte ptr [esp+0x24], 0x05
    Push(c, 0x0u);  // 00745008 push 0x00
    Push(c, 0x0u);  // 0074500A push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0074500C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00745010 push ecx
    c.edx = c.esp + 0x1Cu;  // 00745011 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00745015 push edx
    CallAt(c, R32(0x9221CCu), 0x0074501C);  // 00745016 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074501C add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0xCu, c.eax);  // 00745021 mov [esp+0x0C], eax
    if (ua == ub) {  // 00745025 jnz 0x0074502F
        W32(c.esp + 0xCu, 0x0u);  // 00745027 mov dword ptr [esp+0x0C], 0x00
    }
    c.eax = R32(0x922030u);  // 0074502F mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x974u);  // 00745034 mov eax, [eax+0x974]
    c.ecx = c.esp + 0xCu;  // 0074503A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0074503E push ecx
    Push(c, c.eax);  // 0074503F push eax
    CallAt(c, R32(0x922688u), 0x00745046);  // 00745040 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00745046 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00745049 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x4u));  // 0074504D mov byte ptr [esp+0x24], 0x04
    CallAt(c, 0x0011D640, 0x00745057);  // 00745052 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00745057 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 0074505B mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00745064);  // 0074505F call 0x0011D640
    c.edx = R32(0x922030u);  // 00745064 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x974u);  // 0074506A mov eax, [edx+0x974]
    Push(c, 0x1u);  // 00745070 push 0x01
    Push(c, 0x1u);  // 00745072 push 0x01
    Push(c, 0x1u);  // 00745074 push 0x01
    Push(c, c.eax);  // 00745076 push eax
    CallAt(c, R32(0x9223A0u), 0x0074507D);  // 00745077 call [0x009223A0]
    c.esp = c.esp + 0x10u;  // 0074507D add esp, 0x10
    c.eax = 0x32304Cu;  // 00745080 mov eax, 0x32304C
    Push(c, c.eax);  // 00745085 push eax
    Push(c, c.ecx);  // 00745086 push ecx
    c.ecx = R32(0x922030u);  // 00745087 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x974u);  // 0074508D mov edx, [ecx+0x974]
    c.eax = c.esp;  // 00745093 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00745095 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00745099 mov [eax], edx
    CallAt(c, 0x0011E570, 0x007450A0);  // 0074509B call 0x0011E570
    c.eax = R32(0x922030u);  // 007450A0 mov eax, [0x00922030]
    W8(c.eax + 0x854u, uint8_t(0x1u));  // 007450A5 mov byte ptr [eax+0x854], 0x01
    c.ecx = R32(0x922030u);  // 007450AC mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x4u);  // 007450B2 mov edx, [ecx+0x04]
    Push(c, 0x6AC4AFB5u);  // 007450B5 push 0x6AC4AFB5
    Push(c, c.edx);  // 007450BA push edx
    CallAt(c, R32(0x9221A4u), 0x007450C1);  // 007450BB call [0x009221A4]
    c.ecx = R32(c.esp + 0x2Cu);  // 007450C1 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 007450C5 add esp, 0x10
    c.edi = Pop(c);  // 007450C8 pop edi
    W32(c.fs_base, c.ecx);  // 007450C9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007450D0 pop esi
    c.esp = c.esp + 0x20u;  // 007450D1 add esp, 0x20
    return Ret(c);  // 007450D4 ret
}

// BroLvl_eiledorf_Flakvierling3Bomb_WaitTill_74C4C0 (0074C4C0): the texts close_to_fv3, fv3_use_trig, fv3_bomb, plant_bomb, killed_vierling3, fv3_hurt; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroLvl_eiledorf_Wait_742AD0, Scr_HashName, BroLvl_eilendorf_FlakvierlingExplode; the script interface's 0x9221C4, 0x922214, 0x9221A4, 0x922540, 0x922544, 0x9221DC, 0x92255C, 0x922B20, 0x922B24; an SEH frame
void BroLvl_eiledorf_Flakvierling3Bomb_WaitTill_74C4C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0074C4C0 push 0xFFFFFFFF
    Push(c, 0x366770u);  // 0074C4C2 push 0x366770
    c.eax = R32(c.fs_base);  // 0074C4C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074C4CD push eax
    W32(c.fs_base, c.esp);  // 0074C4CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0074C4D5 sub esp, 0x28
    Push(c, c.ebx);  // 0074C4D8 push ebx
    Push(c, c.esi);  // 0074C4D9 push esi
    Push(c, c.edi);  // 0074C4DA push edi
    Push(c, 0x81E80Cu);  // 0074C4DB push 0x81E80C
    c.ecx = c.esp + 0x10u;  // 0074C4E0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074C4E9);  // 0074C4E4 call 0x0011EB50
    c.ebx = 0x1u;  // 0074C4E9 mov ebx, 0x01
    Push(c, c.ebx);  // 0074C4EE push ebx
    Push(c, 0x0u);  // 0074C4EF push 0x00
    Push(c, 0x0u);  // 0074C4F1 push 0x00
    c.eax = c.esp + 0x18u;  // 0074C4F3 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074C4F7 push 0xD786B4C
    Push(c, c.eax);  // 0074C4FC push eax
    W32(c.esp + 0x50u, 0x0u);  // 0074C4FD mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x0074C50B);  // 0074C505 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0074C50B or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0074C50E add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074C511 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0074C515 mov esi, eax
    W32(c.esp + 0x3Cu, c.edi);  // 0074C517 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0074C520);  // 0074C51B call 0x0011D640
    Push(c, c.esi);  // 0074C520 push esi
    CallAt(c, R32(0x922214u), 0x0074C527);  // 0074C521 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074C527 add esp, 0x04
    if (c.eax != 0) {  // 0074C52C jz 0x0074C545
        c.eax = 0xE2A210CFu;  // 0074C52E mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0074C533 push eax
        Push(c, c.ecx);  // 0074C534 push ecx
        c.eax = c.esp;  // 0074C535 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0074C537 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0074C53B mov [eax], esi
        CallAt(c, 0x0011E570, 0x0074C542);  // 0074C53D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0074C542 add esp, 0x08
    }
    c.ecx = R32(0x922030u);  // 0074C545 mov ecx, [0x00922030]
    W8(c.ecx + 0x93Eu, uint8_t((c.ebx & 0xFF)));  // 0074C54B mov byte ptr [ecx+0x93E], bl
    c.edx = R32(0x922030u);  // 0074C551 mov edx, [0x00922030]
    Push(c, 0x81F1D0u);  // 0074C557 push 0x81F1D0
    c.ecx = c.esp + 0x10u;  // 0074C55C lea ecx, [esp+0x10]
    W8(c.edx + 0x897u, uint8_t((c.ebx & 0xFF)));  // 0074C560 mov byte ptr [edx+0x897], bl
    CallAt(c, 0x0011EB50, 0x0074C56B);  // 0074C566 call 0x0011EB50
    Push(c, 0x0u);  // 0074C56B push 0x00
    Push(c, 0x0u);  // 0074C56D push 0x00
    Push(c, 0x0u);  // 0074C56F push 0x00
    c.eax = c.esp + 0x18u;  // 0074C571 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074C575 push 0xD786B4C
    Push(c, c.eax);  // 0074C57A push eax
    W32(c.esp + 0x50u, c.ebx);  // 0074C57B mov [esp+0x50], ebx
    CallAt(c, R32(0x9221C4u), 0x0074C585);  // 0074C57F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074C585 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074C588 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0074C58C mov esi, eax
    W32(c.esp + 0x3Cu, c.edi);  // 0074C58E mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0074C597);  // 0074C592 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0074C597 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0074C59C push eax
    Push(c, c.ecx);  // 0074C59D push ecx
    c.eax = c.esp;  // 0074C59E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0074C5A0 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0074C5A4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0074C5AB);  // 0074C5A6 call 0x0011E570
    c.eax = R32(0x922030u);  // 0074C5AB mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0074C5B0 add esp, 0x08
    if (c.eax != 0) {  // 0074C5B5 jz 0x0074C5BC
        c.eax = c.eax + 0x4u;  // 0074C5B7 add eax, 0x04
        goto loc_0074C5BE;  // 0074C5BA jmp 0x0074C5BE
    }
    c.eax = 0u;  // 0074C5BC xor eax, eax
loc_0074C5BE:
    c.eax = R32(c.eax);  // 0074C5BE mov eax, [eax]
    Push(c, 0xC5AEABD2u);  // 0074C5C0 push 0xC5AEABD2
    Push(c, c.eax);  // 0074C5C5 push eax
    CallAt(c, R32(0x9221A4u), 0x0074C5CC);  // 0074C5C6 call [0x009221A4]
    Push(c, c.esi);  // 0074C5CC push esi
    CallAt(c, R32(0x922540u), 0x0074C5D3);  // 0074C5CD call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0074C5D3 add esp, 0x0C
    Push(c, 0x81F1C4u);  // 0074C5D6 push 0x81F1C4
    c.ecx = c.esp + 0x10u;  // 0074C5DB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074C5E4);  // 0074C5DF call 0x0011EB50
    Push(c, 0x0u);  // 0074C5E4 push 0x00
    Push(c, 0x0u);  // 0074C5E6 push 0x00
    Push(c, 0x0u);  // 0074C5E8 push 0x00
    c.ecx = c.esp + 0x18u;  // 0074C5EA lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074C5EE push 0xD786B4C
    Push(c, c.ecx);  // 0074C5F3 push ecx
    W32(c.esp + 0x50u, 0x2u);  // 0074C5F4 mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221C4u), 0x0074C602);  // 0074C5FC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074C602 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074C605 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0074C609 mov esi, eax
    W32(c.esp + 0x3Cu, c.edi);  // 0074C60B mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0074C614);  // 0074C60F call 0x0011D640
    Push(c, 0x0u);  // 0074C614 push 0x00
    Push(c, c.esi);  // 0074C616 push esi
    CallAt(c, R32(0x922544u), 0x0074C61D);  // 0074C617 call [0x00922544]
    c.esp = c.esp + 0x8u;  // 0074C61D add esp, 0x08
    Push(c, 0x7FFCB4u);  // 0074C620 push 0x7FFCB4
    c.ecx = c.esp + 0x10u;  // 0074C625 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074C62E);  // 0074C629 call 0x0011EB50
    Push(c, 0x0u);  // 0074C62E push 0x00
    Push(c, 0x0u);  // 0074C630 push 0x00
    Push(c, 0x0u);  // 0074C632 push 0x00
    c.edx = c.esp + 0x18u;  // 0074C634 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074C638 push edx
    Push(c, c.esi);  // 0074C639 push esi
    W32(c.esp + 0x50u, 0x3u);  // 0074C63A mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221DCu), 0x0074C648);  // 0074C642 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074C648 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074C64B lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.edi);  // 0074C64F mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0074C658);  // 0074C653 call 0x0011D640
    Push(c, c.ecx);  // 0074C658 push ecx
    c.eax = c.esp;  // 0074C659 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0074C65B mov [esp+0x10], esp
    W32(c.eax, 0x8u);  // 0074C65F mov dword ptr [eax], 0x08
    CallAt(c, 0x00742AD0, 0x0074C66A);  // 0074C665 call 0x00742AD0
    Push(c, c.esi);  // 0074C66A push esi
    CallAt(c, R32(0x922540u), 0x0074C671);  // 0074C66B call [0x00922540]
    c.eax = R32(0x922030u);  // 0074C671 mov eax, [0x00922030]
    W8(c.eax + 0x89Cu, uint8_t((c.ebx & 0xFF)));  // 0074C676 mov byte ptr [eax+0x89C], bl
    c.eax = R32(0x922030u);  // 0074C67C mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0074C681 add esp, 0x08
    if (c.eax != 0) {  // 0074C686 jz 0x0074C68D
        c.esi = c.eax + 0x4u;  // 0074C688 lea esi, [eax+0x04]
        goto loc_0074C68F;  // 0074C68B jmp 0x0074C68F
    }
    c.esi = 0u;  // 0074C68D xor esi, esi
loc_0074C68F:
    c.ecx = c.esp + 0xCu;  // 0074C68F lea ecx, [esp+0x0C]
    Push(c, 0x81F1B0u);  // 0074C693 push 0x81F1B0
    Push(c, c.ecx);  // 0074C698 push ecx
    CallAt(c, 0x0011D890, 0x0074C69E);  // 0074C699 call 0x0011D890
    c.eax = R32(c.eax);  // 0074C69E mov eax, [eax]
    c.ecx = R32(c.esi);  // 0074C6A0 mov ecx, [esi]
    Push(c, c.eax);  // 0074C6A2 push eax
    Push(c, c.ecx);  // 0074C6A3 push ecx
    CallAt(c, R32(0x9221A4u), 0x0074C6AA);  // 0074C6A4 call [0x009221A4]
    c.edx = R32(0x922030u);  // 0074C6AA mov edx, [0x00922030]
    c.ecx = R32(c.edx + 0x98Cu);  // 0074C6B0 mov ecx, [edx+0x98C]
    c.esp = c.esp + 0xCu;  // 0074C6B6 add esp, 0x0C
    c.eax = c.esp;  // 0074C6B9 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0074C6BB mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0074C6BF mov [eax], ecx
    CallAt(c, 0x007478E0, 0x0074C6C6);  // 0074C6C1 call 0x007478E0
    c.edx = R32(0x922030u);  // 0074C6C6 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x98Cu);  // 0074C6CC mov eax, [edx+0x98C]
    Push(c, 0x0u);  // 0074C6D2 push 0x00
    Push(c, c.eax);  // 0074C6D4 push eax
    CallAt(c, R32(0x92255Cu), 0x0074C6DB);  // 0074C6D5 call [0x0092255C]
    c.esp = c.esp + 0xCu;  // 0074C6DB add esp, 0x0C
    Push(c, 0x81F1A4u);  // 0074C6DE push 0x81F1A4
    c.ecx = c.esp + 0x10u;  // 0074C6E3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074C6EC);  // 0074C6E7 call 0x0011EB50
    Push(c, 0x0u);  // 0074C6EC push 0x00
    Push(c, 0x0u);  // 0074C6EE push 0x00
    Push(c, 0x0u);  // 0074C6F0 push 0x00
    c.eax = c.esp + 0x18u;  // 0074C6F2 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074C6F6 push 0xD786B4C
    Push(c, c.eax);  // 0074C6FB push eax
    W32(c.esp + 0x50u, 0x4u);  // 0074C6FC mov dword ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9221C4u), 0x0074C70A);  // 0074C704 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074C70A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074C70D lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0074C711 mov esi, eax
    W32(c.esp + 0x3Cu, c.edi);  // 0074C713 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0074C71C);  // 0074C717 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0074C71C lea ecx, [esp+0x28]
    Push(c, c.esi);  // 0074C720 push esi
    Push(c, c.ecx);  // 0074C721 push ecx
    CallAt(c, R32(0x922B20u), 0x0074C728);  // 0074C722 call [0x00922B20]
    c.edx = R32(c.eax);  // 0074C728 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0074C72A mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 0074C72D mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x8u);  // 0074C731 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0074C734 movss xmm0, dword ptr [esp+0x18]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0074C73A movss [esp+0x24], xmm0
    Push(c, c.ecx);  // 0074C740 push ecx
    W32(c.esp + 0x20u, c.ecx);  // 0074C741 mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0074C745 movss xmm0, dword ptr [esp+0x20]
    c.ecx = R32(c.esp + 0x28u);  // 0074C74B mov ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0074C74F movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.edx);  // 0074C755 mov [esp+0x24], edx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0074C759 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECF4u));  // 0074C75F addss xmm0, [0x0083ECF4]
    c.edx = R32(c.esp + 0x2Cu);  // 0074C767 mov edx, [esp+0x2C]
    c.eax = c.esp;  // 0074C76B mov eax, esp
    W32(c.eax, c.ecx);  // 0074C76D mov [eax], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0074C76F movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 0074C775 mov ecx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 0074C779 mov [eax+0x04], edx
    Push(c, c.esi);  // 0074C77C push esi
    W32(c.eax + 0x8u, c.ecx);  // 0074C77D mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x0074C786);  // 0074C780 call [0x00922B24]
    c.ecx = R32(c.esp + 0x44u);  // 0074C786 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x10u;  // 0074C78A add esp, 0x10
    c.edi = Pop(c);  // 0074C78D pop edi
    c.esi = Pop(c);  // 0074C78E pop esi
    W32(c.fs_base, c.ecx);  // 0074C78F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074C796 pop ebx
    c.esp = c.esp + 0x34u;  // 0074C797 add esp, 0x34
    return Ret(c);  // 0074C79A ret
}

// BroLvl_eiledorf_WaitTillLoop_75A8C0 (0075A8C0): the texts done, trench1_spawner1; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, Scr_Free; the script interface's 0x9222BC, 0x922928, 0x92216C, 0x922520; a loop; an SEH frame
void BroLvl_eiledorf_WaitTillLoop_75A8C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0075A8C0 push 0xFFFFFFFF
    Push(c, 0x36759Au);  // 0075A8C2 push 0x36759A
    c.eax = R32(c.fs_base);  // 0075A8C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075A8CD push eax
    W32(c.fs_base, c.esp);  // 0075A8CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0075A8D5 sub esp, 0x10
    Push(c, c.ebx);  // 0075A8D8 push ebx
    c.ebx = 0u;  // 0075A8D9 xor ebx, ebx
    Push(c, c.esi);  // 0075A8DB push esi
    W32(c.esp + 0xCu, c.ebx);  // 0075A8DC mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0075A8E0 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0075A8E4 mov [esp+0x14], ebx
    c.ecx = R32(0x922030u);  // 0075A8E8 mov ecx, [0x00922030]
    ua = uint32_t(R8(c.ecx + 0x9A9u)); ub = (c.ebx & 0xFF);
    W32(c.esp + 0x20u, c.ebx);  // 0075A8F4 mov [esp+0x20], ebx
    if (ua == ub) {  // 0075A8F8 jnz 0x0075A914
        c.eax = 0xA2158348u;  // 0075A8FA mov eax, 0xA2158348
        Push(c, c.eax);  // 0075A8FF push eax
        Push(c, c.ecx);  // 0075A900 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0075A901 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 0075A904 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0075A906 mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 0075A90A mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0075A911);  // 0075A90C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0075A911 add esp, 0x08
    }
    Push(c, 0x83AE34u);  // 0075A914 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 0075A919 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0075A922);  // 0075A91D call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0075A922 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0075A926 push edx
    Push(c, 0x2u);  // 0075A927 push 0x02
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0075A929 mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9222BCu), 0x0075A934);  // 0075A92E call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0075A934 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0075A937 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0075A93B mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0075A944);  // 0075A93F call 0x0011D640
    c.eax = R32(0x922030u);  // 0075A944 mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0075A94B jz 0x0075A952
        c.eax = c.eax + 0x4u;  // 0075A94D add eax, 0x04
        goto loc_0075A954;  // 0075A950 jmp 0x0075A954
    }
    c.eax = 0u;  // 0075A952 xor eax, eax
loc_0075A954:
    c.esi = R32(c.eax);  // 0075A954 mov esi, [eax]
    Push(c, 0xCu);  // 0075A956 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075A95E);  // 0075A958 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075A95E add esp, 0x04
    if (c.eax != c.ebx) {  // 0075A963 jz 0x0075A977
        W32(c.eax, 0x7F5BA0u);  // 0075A965 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x752F40u);  // 0075A96B mov dword ptr [eax+0x04], 0x752F40
        W32(c.eax + 0x8u, c.esi);  // 0075A972 mov [eax+0x08], esi
        goto loc_0075A979;  // 0075A975 jmp 0x0075A979
    }
    c.eax = 0u;  // 0075A977 xor eax, eax
loc_0075A979:
    Push(c, c.ebx);  // 0075A979 push ebx
    Push(c, c.eax);  // 0075A97A push eax
    Push(c, c.esi);  // 0075A97B push esi
    Push(c, c.ebx);  // 0075A97C push ebx
    Push(c, c.ebx);  // 0075A97D push ebx
    Push(c, c.ebx);  // 0075A97E push ebx
    CallAt(c, R32(0x92216Cu), 0x0075A985);  // 0075A97F call [0x0092216C]
    c.eax = R32(0x922030u);  // 0075A985 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0075A98A add esp, 0x18
    if (c.eax != c.ebx) {  // 0075A98F jz 0x0075A996
        c.eax = c.eax + 0x4u;  // 0075A991 add eax, 0x04
        goto loc_0075A998;  // 0075A994 jmp 0x0075A998
    }
    c.eax = 0u;  // 0075A996 xor eax, eax
loc_0075A998:
    c.esi = R32(c.eax);  // 0075A998 mov esi, [eax]
    Push(c, 0xCu);  // 0075A99A push 0x0C
    CallAt(c, R32(0x922928u), 0x0075A9A2);  // 0075A99C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075A9A2 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075A9A7 jz 0x0075A9BB
        W32(c.eax, 0x7F5BA0u);  // 0075A9A9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x745920u);  // 0075A9AF mov dword ptr [eax+0x04], 0x745920
        W32(c.eax + 0x8u, c.esi);  // 0075A9B6 mov [eax+0x08], esi
        goto loc_0075A9BD;  // 0075A9B9 jmp 0x0075A9BD
    }
    c.eax = 0u;  // 0075A9BB xor eax, eax
loc_0075A9BD:
    Push(c, c.ebx);  // 0075A9BD push ebx
    Push(c, c.eax);  // 0075A9BE push eax
    Push(c, c.esi);  // 0075A9BF push esi
    Push(c, c.ebx);  // 0075A9C0 push ebx
    Push(c, c.ebx);  // 0075A9C1 push ebx
    Push(c, c.ebx);  // 0075A9C2 push ebx
    CallAt(c, R32(0x92216Cu), 0x0075A9C9);  // 0075A9C3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0075A9C9 add esp, 0x18
    Push(c, 0x8202FCu);  // 0075A9CC push 0x8202FC
    c.ecx = c.esp + 0xCu;  // 0075A9D1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0075A9DA);  // 0075A9D5 call 0x0011EB50
    Push(c, c.ebx);  // 0075A9DA push ebx
    c.ecx = c.esp + 0x10u;  // 0075A9DB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0075A9DF push ecx
    c.eax = 0xD786B4Cu;  // 0075A9E0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0075A9E5 push eax
    c.edx = c.esp + 0x14u;  // 0075A9E6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0075A9EA push edx
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0075A9EB mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011F5D0, 0x0075A9F5);  // 0075A9F0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0075A9F5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0075A9F8 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0075A9FC mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0075AA05);  // 0075AA00 call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 0075AA05 mov eax, [esp+0x14]
    c.ecx = 0u;  // 0075AA09 xor ecx, ecx
    c.esi = 0u;  // 0075AA0B xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0075AA0F setnle cl
    if (c.ecx == c.ebx) goto loc_0075AA58;  // 0075AA14 jz 0x0075AA58
loc_0075AA16:
    if (c.esi < c.eax) {  // 0075AA18 jnb 0x0075AA23
        c.eax = R32(c.esp + 0xCu);  // 0075AA1A mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 0075AA1E lea eax, [eax+esi*4]
        goto loc_0075AA3B;  // 0075AA21 jmp 0x0075AA3B
    }
    c.eax = c.esi + 0x1u;  // 0075AA23 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0075AA26 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0075AA29 push ecx
    Push(c, c.eax);  // 0075AA2A push eax
    c.ecx = c.esp + 0x14u;  // 0075AA2B lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x0075AA34);  // 0075AA2F call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 0075AA34 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 0075AA38 lea eax, [edx+esi*4]
loc_0075AA3B:
    c.eax = R32(c.eax);  // 0075AA3B mov eax, [eax]
    Push(c, c.ebx);  // 0075AA3D push ebx
    Push(c, c.eax);  // 0075AA3E push eax
    CallAt(c, R32(0x922520u), 0x0075AA45);  // 0075AA3F call [0x00922520]
    c.eax = R32(c.esp + 0x1Cu);  // 0075AA45 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 0075AA49 add esp, 0x08
    c.esi = c.esi + 1u;  // 0075AA4C inc esi
    c.ecx = 0u;  // 0075AA4D xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0075AA51 setl cl
    if (c.ecx != c.ebx) goto loc_0075AA16;  // 0075AA56 jnz 0x0075AA16
loc_0075AA58:
    c.eax = R32(0x922030u);  // 0075AA58 mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0075AA5F jz 0x0075AA66
        c.eax = c.eax + 0x4u;  // 0075AA61 add eax, 0x04
        goto loc_0075AA68;  // 0075AA64 jmp 0x0075AA68
    }
    c.eax = 0u;  // 0075AA66 xor eax, eax
loc_0075AA68:
    c.esi = R32(c.eax);  // 0075AA68 mov esi, [eax]
    Push(c, 0xCu);  // 0075AA6A push 0x0C
    CallAt(c, R32(0x922928u), 0x0075AA72);  // 0075AA6C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075AA72 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075AA77 jz 0x0075AA8B
        W32(c.eax, 0x7F5BA0u);  // 0075AA79 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74B450u);  // 0075AA7F mov dword ptr [eax+0x04], 0x74B450
        W32(c.eax + 0x8u, c.esi);  // 0075AA86 mov [eax+0x08], esi
        goto loc_0075AA8D;  // 0075AA89 jmp 0x0075AA8D
    }
    c.eax = 0u;  // 0075AA8B xor eax, eax
loc_0075AA8D:
    Push(c, c.ebx);  // 0075AA8D push ebx
    Push(c, c.eax);  // 0075AA8E push eax
    Push(c, c.esi);  // 0075AA8F push esi
    Push(c, c.ebx);  // 0075AA90 push ebx
    Push(c, c.ebx);  // 0075AA91 push ebx
    Push(c, c.ebx);  // 0075AA92 push ebx
    CallAt(c, R32(0x92216Cu), 0x0075AA99);  // 0075AA93 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0075AA99 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0075AA9E add esp, 0x18
    if (c.eax != c.ebx) {  // 0075AAA3 jz 0x0075AAAA
        c.eax = c.eax + 0x4u;  // 0075AAA5 add eax, 0x04
        goto loc_0075AAAC;  // 0075AAA8 jmp 0x0075AAAC
    }
    c.eax = 0u;  // 0075AAAA xor eax, eax
loc_0075AAAC:
    c.esi = R32(c.eax);  // 0075AAAC mov esi, [eax]
    Push(c, 0xCu);  // 0075AAAE push 0x0C
    CallAt(c, R32(0x922928u), 0x0075AAB6);  // 0075AAB0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075AAB6 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075AABB jz 0x0075AACF
        W32(c.eax, 0x7F5BA0u);  // 0075AABD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x75A020u);  // 0075AAC3 mov dword ptr [eax+0x04], 0x75A020
        W32(c.eax + 0x8u, c.esi);  // 0075AACA mov [eax+0x08], esi
        goto loc_0075AAD1;  // 0075AACD jmp 0x0075AAD1
    }
    c.eax = 0u;  // 0075AACF xor eax, eax
loc_0075AAD1:
    Push(c, c.ebx);  // 0075AAD1 push ebx
    Push(c, c.eax);  // 0075AAD2 push eax
    Push(c, c.esi);  // 0075AAD3 push esi
    Push(c, c.ebx);  // 0075AAD4 push ebx
    Push(c, c.ebx);  // 0075AAD5 push ebx
    Push(c, c.ebx);  // 0075AAD6 push ebx
    CallAt(c, R32(0x92216Cu), 0x0075AADD);  // 0075AAD7 call [0x0092216C]
    c.eax = R32(c.esp + 0x24u);  // 0075AADD mov eax, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 0075AAE1 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0075AAE6 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 0075AAEE jz 0x0075AAF9
        Push(c, c.eax);  // 0075AAF0 push eax
        CallAt(c, 0x002F5E10, 0x0075AAF6);  // 0075AAF1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0075AAF6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 0075AAF9 mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 0075AAFD pop esi
    W32(c.fs_base, c.ecx);  // 0075AAFE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0075AB05 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0075AB06 add esp, 0x1C
    return Ret(c);  // 0075AB09 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073E800) { decomp::BroLvl_eiledorf_TanksPassedCorner_WaitTill_73E800(ctx); }
DECOMP_FUNC(0073EAD0) { decomp::BroLvl_eiledorf_TanksPassedCorner_WaitTill_73EAD0(ctx); }
DECOMP_FUNC(00740DE0) { decomp::BroLvl_eiledorf_SetupFv3Triggers_WaitOnObject_740DE0(ctx); }
DECOMP_FUNC(007413F0) { decomp::BroLvl_eiledorf_BridgeShermans_WaitOnObject_7413F0(ctx); }
DECOMP_FUNC(00744DE0) { decomp::BroLvl_eiledorf_RaftGuys_WaitLoop_744DE0(ctx); }
DECOMP_FUNC(0074C4C0) { decomp::BroLvl_eiledorf_Flakvierling3Bomb_WaitTill_74C4C0(ctx); }
DECOMP_FUNC(0075A8C0) { decomp::BroLvl_eiledorf_WaitTillLoop_75A8C0(ctx); }
